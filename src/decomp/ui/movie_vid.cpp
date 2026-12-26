// ui / movie_vid: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"

// ---- from movie_vid.cpp ----
// The movie decoder's motion compensation: a block of 8 or 16 by `rows` bytes copied (put) or averaged into the frame
// (avg) from the reference frame at a whole, half horizontal (x), half vertical (y) or half diagonal (xy) position,
// with the MMX of the game's code (pavgb rounding up), decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Every one is cdecl (dst, src, stride, rows): dst and src step by the stride each row; rows is at least 1.
namespace decomp {
namespace {

constexpr uint32_t kOnes = 0x008C0200;  // the diagonal rounding's low bit mask (eight bytes)

// pavgb, psubusb: the bytes of two quadwords averaged rounding up, and subtracted at 0
uint64_t Avg8(uint64_t a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 8) r |= uint64_t((((a >> i) & 0xFF) + ((b >> i) & 0xFF) + 1) >> 1) << i;
    return r;
}
uint64_t SubUs8(uint64_t a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 8) {
        const uint64_t x = (a >> i) & 0xFF, y = (b >> i) & 0xFF;
        r |= (x > y ? x - y : 0) << i;
    }
    return r;
}

uint64_t Q(uint32_t addr) { return title_global<uint64_t>(addr); }

enum class Half { None, X, Y, XY };

// one 8-byte column of a row: the reference's bytes at src (x: averaged with src + 1; y: with src + stride; xy: the
// four averaged with the MPEG rounding fix), then averaged with dst's when `avg`; mm the MMX registers it leaves
uint64_t Column(uint32_t dst, uint32_t src, uint32_t stride, Half half, bool avg, uint64_t mm[6]) {
    uint64_t v;
    switch (half) {
    case Half::None: v = Q(src); break;
    case Half::X: v = Avg8(Q(src), Q(src + 1)); break;
    case Half::Y: v = Avg8(Q(src), Q(src + stride)); break;
    default: {
        const uint64_t a = Q(src), b = Q(src + 1), c = Q(src + stride), d = Q(src + stride + 1);
        const uint64_t ab = Avg8(a, b), cd = Avg8(c, d);
        uint64_t fix = (c ^ d) | (a ^ b);
        mm[5] = ab ^ cd;
        fix &= mm[5];
        fix &= Q(kOnes);
        mm[1] = b, mm[2] = cd, mm[3] = d, mm[4] = fix;
        v = SubUs8(Avg8(ab, cd), fix);
        break;
    }
    }
    if (avg) v = Avg8(v, Q(dst));
    return v;
}

// a block: each row's columns worked out and stored (the 16-wide whole, x and y ones load both columns before
// storing; the xy ones store each column as it is done). Returns the source past the last row; mm the MMX
// registers it leaves
uint32_t MovieVid_Mc(uint32_t dst, uint32_t src, uint32_t stride, uint32_t rows, uint32_t width, Half half, bool avg,
                     uint64_t mm[6]) {
    do {
        if (half == Half::XY) {
            for (uint32_t c = 0; c < width; c += 8) {
                mm[0] = Column(dst + c, src + c, stride, half, avg, mm);
                title_global<uint64_t>(dst + c) = mm[0];
            }
        } else {
            uint64_t v[2];
            for (uint32_t c = 0; c < width; c += 8) v[c / 8] = Column(dst + c, src + c, stride, half, avg, mm);
            for (uint32_t c = 0; c < width; c += 8) title_global<uint64_t>(dst + c) = v[c / 8];
            mm[0] = v[0];
            if (width == 16) mm[1] = v[1];
        }
        src += stride;
        dst += stride;
    } while (--rows);
    return src;
}
}  // namespace
}  // namespace
namespace {
// the cdecl wrapper of each: ecx the source past the last row, edx the stride, the MMX registers as the game's code
// leaves them
void Mc(X86Context& ctx, uint32_t width, decomp::Half half, bool avg) {
    using decomp::Arg;
    uint64_t mm[6];
    for (int i = 0; i < 6; i++) mm[i] = ctx.mm[i];
    const uint32_t stride = Arg(ctx, 2);
    ctx.ecx = decomp::MovieVid_Mc(Arg(ctx, 0), Arg(ctx, 1), stride, Arg(ctx, 3), width, half, avg, mm);
    ctx.edx = stride;
    const int used = half == decomp::Half::XY ? 6 : width == 16 ? 2 : 1;
    for (int i = 0; i < used; i++) ctx.mm[i] = mm[i];
    decomp::ReturnCdecl(ctx);
}
}  // namespace

using decomp::Half;
DECOMP_FUNC(000D03C0) { Mc(ctx, 16, Half::None, true); }  // MovieVid_McAvg16
DECOMP_FUNC(000D0400) { Mc(ctx, 8, Half::None, true); }   // MovieVid_McAvg8
DECOMP_FUNC(000D0430) { Mc(ctx, 16, Half::None, false); }  // MovieVid_McPut16
DECOMP_FUNC(000D0460) { Mc(ctx, 8, Half::None, false); }   // MovieVid_McPut8
DECOMP_FUNC(000D0490) { Mc(ctx, 16, Half::X, true); }      // MovieVid_McAvg16X
DECOMP_FUNC(000D04D0) { Mc(ctx, 8, Half::X, true); }       // MovieVid_McAvg8X
DECOMP_FUNC(000D0500) { Mc(ctx, 16, Half::X, false); }     // MovieVid_McPut16X
DECOMP_FUNC(000D0540) { Mc(ctx, 8, Half::X, false); }      // MovieVid_McPut8X
DECOMP_FUNC(000D0570) { Mc(ctx, 16, Half::Y, true); }      // MovieVid_McAvg16Y
DECOMP_FUNC(000D05B0) { Mc(ctx, 8, Half::Y, true); }       // MovieVid_McAvg8Y
DECOMP_FUNC(000D05E0) { Mc(ctx, 16, Half::Y, false); }     // MovieVid_McPut16Y
DECOMP_FUNC(000D0620) { Mc(ctx, 8, Half::Y, false); }      // MovieVid_McPut8Y
DECOMP_FUNC(000D0650) { Mc(ctx, 16, Half::XY, true); }     // MovieVid_McAvg16XY
DECOMP_FUNC(000D0700) { Mc(ctx, 8, Half::XY, true); }      // MovieVid_McAvg8XY
DECOMP_FUNC(000D0760) { Mc(ctx, 16, Half::XY, false); }    // MovieVid_McPut16XY
DECOMP_FUNC(000D0800) { Mc(ctx, 8, Half::XY, false); }     // MovieVid_McPut8XY
namespace decomp {
namespace {

constexpr uint32_t kIdct = 0x000CFB20;  // the inverse transform of a block in place (cdecl (block); eax untouched)

// packuswb, paddsw, paddusb, psubusb and the byte unpacks, on quadwords
uint8_t SatU8(int32_t v) { return uint8_t(v < 0 ? 0 : v > 255 ? 255 : v); }
int16_t Word(uint64_t q, int i) { return int16_t(q >> (i * 16)); }
uint64_t PackUs(uint64_t lo, uint64_t hi) {
    uint64_t r = 0;
    for (int i = 0; i < 4; i++) r |= uint64_t(SatU8(Word(lo, i))) << (i * 8);
    for (int i = 0; i < 4; i++) r |= uint64_t(SatU8(Word(hi, i))) << (32 + i * 8);
    return r;
}
uint64_t AddSw(uint64_t a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 4; i++) {
        int32_t v = int32_t(Word(a, i)) + Word(b, i);
        v = v < -32768 ? -32768 : v > 32767 ? 32767 : v;
        r |= uint64_t(uint16_t(v)) << (i * 16);
    }
    return r;
}
uint64_t AddUs8(uint64_t a, uint64_t b) {
    uint64_t r = 0;
    for (int i = 0; i < 64; i += 8) {
        const uint64_t v = ((a >> i) & 0xFF) + ((b >> i) & 0xFF);
        r |= (v > 255 ? 255 : v) << i;
    }
    return r;
}
// the low or high four bytes widened to words
uint64_t Widen(uint64_t q, bool high) {
    uint64_t r = 0;
    for (int i = 0; i < 4; i++) r |= ((q >> ((high ? 32 : 0) + i * 8)) & 0xFF) << (i * 16);
    return r;
}
}  // namespace

// a block's coefficients stored into the frame (each row's eight words packed to bytes, saturated); mm0 and mm1 as the
// game's code leaves them
void MovieVid_PutBlock(uint32_t coeffs, uint32_t dst, uint32_t stride, uint64_t mm[4]) {
    for (uint32_t r = 0; r < 8; r++) {
        mm[0] = Q(coeffs + r * 16 + 8);
        mm[1] = PackUs(Q(coeffs + r * 16), mm[0]);
        title_global<uint64_t>(dst + r * stride) = mm[1];
    }
}

// a block's coefficients added into the frame (each byte widened, the word added with signed saturation, packed back);
// mm0..mm3 as the game's code leaves them
void MovieVid_AddBlock(uint32_t dst, uint32_t coeffs, uint32_t stride, uint64_t mm[4]) {
    mm[0] = 0;
    for (uint32_t r = 0; r < 8; r++) {
        const uint32_t row = dst + r * stride;
        const uint64_t pixels = Q(row);
        mm[3] = AddSw(Widen(pixels, true), Q(coeffs + r * 16 + 8));
        mm[2] = Q(coeffs + r * 16);
        mm[1] = PackUs(AddSw(Widen(pixels, false), mm[2]), mm[3]);
        title_global<uint64_t>(row) = mm[1];
    }
}

// a block with only its DC coefficient added into the frame: dc = (coefficient + 0x40) >> 7, added to every byte with
// unsigned saturation (a negative one subtracted). Returns dc; mm0..mm2 as the game's code leaves them
int32_t MovieVid_AddBlockDCOnly(uint32_t dst, uint32_t stride, uint32_t coeff, uint64_t mm[4]) {
    const int32_t dc = (int32_t(title_global<int16_t>(coeff)) + 0x40) >> 7;
    const uint64_t w = uint16_t(dc);
    const uint64_t splat = w | (w << 16) | (w << 32) | (w << 48);
    uint64_t minus = 0;  // the words 0 - dc, saturated (psubsw)
    for (int i = 0; i < 4; i++) {
        int32_t v = 0 - int32_t(Word(splat, i));
        v = v < -32768 ? -32768 : v > 32767 ? 32767 : v;
        minus |= uint64_t(uint16_t(v)) << (i * 16);
    }
    mm[0] = PackUs(splat, splat);
    mm[1] = PackUs(minus, minus);
    for (uint32_t r = 0; r < 8; r++) {
        const uint32_t row = dst + r * stride;
        mm[2] = SubUs8(AddUs8(Q(row), mm[0]), mm[1]);
        title_global<uint64_t>(row) = mm[2];
    }
    return dc;
}

// a block's inverse transform stored into the frame and the block cleared (its 128 bytes; the transform leaves eax,
// the block, as it is). Returns the block
uint32_t MovieVid_IdctPutBlock(uint32_t block, uint32_t dst, uint32_t stride, uint64_t mm[4]) {
    const uint32_t out = CallReg(&X86Context::eax, block, kIdct, {block});  // eax, which the transform does not touch
    for (int i = 0; i < 4; i++) mm[i] = t_ctx->mm[i];
    MovieVid_PutBlock(out, dst, stride, mm);
    mm[0] = 0;
    for (uint32_t i = 0; i < 0x80; i += 8) title_global<uint64_t>(out + i) = 0;
    return out;
}

// a block added into the frame and cleared: a block with only its DC coefficient (`count` 0x81 and the first
// coefficient's low byte's bits 4..6 not 4) added as such, any other transformed first. Returns whether DC only, dc
// in `dc`
bool MovieVid_IdctAddBlock(uint32_t count, uint32_t block, uint32_t dst, uint32_t stride, uint64_t mm[4], int32_t& dc) {
    bool dc_only = false;
    if (count == 0x81) {
        t_ctx->eax = (t_ctx->eax & ~0xFFu) | (at<uint8_t>(block, 0) & 0x70);
        dc_only = (at<uint8_t>(block, 0) & 0x70) != 0x40;
    }
    if (dc_only) {
        dc = MovieVid_AddBlockDCOnly(dst, stride, block, mm);
    } else {
        Call(kIdct, {block});
        for (int i = 0; i < 4; i++) mm[i] = t_ctx->mm[i];
        MovieVid_AddBlock(dst, block, stride, mm);
    }
    mm[0] = 0;
    for (uint32_t i = 0; i < 0x80; i += 8) title_global<uint64_t>(block + i) = 0;
    return dc_only;
}

// the next coded block pattern from the decoder's (ecx) bit reader: +0x14c the bit buffer (the next bits at its top),
// +0x150 the count of bits missing (above 0: two more bytes read from +0x140, each xor 0xa6, put in below the bits
// held), then a code looked up (a long code's table 0x007ceb80 by the top 9 bits, a short one's 0x007cea80 by the top
// 7; each entry the value and its length) and its bits taken. Returns the value; `length` the code's length
uint32_t MovieVid_ReadCodedBlockPattern(uint32_t d, uint32_t& length) {
    int32_t missing = at<int32_t>(d, 0x150);
    if (missing > 0) {
        const uint32_t p = at<uint32_t>(d, 0x140);
        const uint32_t bits = ((uint32_t(at<uint8_t>(p, 0) ^ 0xA6) << 8) | uint32_t(at<uint8_t>(p, 1) ^ 0xA6)) << (missing & 31);
        at<uint32_t>(d, 0x140) = p + 2;
        at<uint32_t>(d, 0x14C) |= bits;
        at<int32_t>(d, 0x150) = missing - 16;
    }
    const uint32_t buffer = at<uint32_t>(d, 0x14C);
    const uint32_t entry = buffer >= 0x20000000u ? 0x007CEA80 + (buffer >> 25) * 2 : 0x007CEB80 + (buffer >> 23) * 2;
    length = at<uint8_t>(entry, 1);
    at<uint32_t>(d, 0x14C) = buffer << (length & 31);
    at<uint32_t>(d, 0x150) = at<uint32_t>(d, 0x150) + length;
    return at<uint8_t>(entry, 0);
}

// the decoder's (ecx) quantizer tables for matrix `which` (0 or 1) worked out again when the scale type (+0x2246)
// differs from the one they were made for (+0x2244 + which): for each of the 32 quantizer scales (the table at
// 0x008bffd0 for the non-linear type, twice the scale otherwise) the matrix's 64 bytes (+0x98 + which * 0x40) times
// the scale, as words (+0x160 + which * 0x1000). Returns whether they were made
bool MovieVid_BuildQuantTables(uint32_t d, uint32_t which) {
    const uint8_t type = at<uint8_t>(d, 0x2246);
    if (at<uint8_t>(d + which, 0x2244) == type) return false;
    at<uint8_t>(d + which, 0x2244) = type;
    const uint32_t matrix = d + which * 0x40 + 0x98;
    uint32_t out = d + (which << 12) + 0x160;
    for (uint32_t scale = 0; scale < 0x20; scale++) {
        const uint32_t q = at<uint8_t>(d, 0x2246) ? title_global<uint32_t>(0x008BFFD0 + scale * 4) : scale * 2;
        for (uint32_t i = 0; i < 0x40; i++, out += 2) at<uint16_t>(out, 0) = uint16_t(at<uint8_t>(matrix, i) * q);
    }
    return true;
}

// MovieVid_PredictZeroMotion: a macroblock predicted with no motion: the motion's vectors (+0x20..+0x2c) cleared,
// then the macroblock's luma (16 rows) and both chroma planes (8 rows, half the offsets) copied from the reference
// planes (the motion's +0, +4, +8) by the motion-compensation table's first and fifth entries. The decoder: +0x21f4
// the macroblock's x, +0x2218 its y, +0x21f8 the luma stride, +0x21fc the chroma stride, +0x221c..+0x2224 the
// destination planes
void MovieVid_PredictZeroMotion(uint32_t d, uint32_t motion, uint32_t table) {
    at<uint32_t>(motion, 0x24) = 0;
    at<uint32_t>(motion, 0x20) = 0;
    at<uint32_t>(motion, 0x2C) = 0;
    at<uint32_t>(motion, 0x28) = 0;
    const uint32_t x = at<uint32_t>(d, 0x21F4), stride = at<uint32_t>(d, 0x21F8);
    Call(at<uint32_t>(table, 0), {at<uint32_t>(d, 0x221C) + x, at<uint32_t>(motion, 0) + at<uint32_t>(d, 0x2218) * stride + x, stride, 0x10});
    const uint32_t uv = at<uint32_t>(d, 0x21FC);
    const uint32_t hx = uint32_t(at<int32_t>(d, 0x21F4) >> 1);
    const uint32_t offset = uint32_t(at<int32_t>(d, 0x2218) >> 1) * uv + hx;
    Call(at<uint32_t>(table, 0x10), {at<uint32_t>(d, 0x2220) + hx, at<uint32_t>(motion, 4) + offset, uv, 8});
    const uint32_t uv2 = at<uint32_t>(d, 0x21FC);
    const uint32_t hx2 = uint32_t(at<int32_t>(d, 0x21F4) >> 1);
    Call(at<uint32_t>(table, 0x10), {at<uint32_t>(d, 0x2224) + hx2, at<uint32_t>(motion, 8) + offset, uv2, 8});
}

// A DC difference (MPEG-2 dct_dc_differential) from the decoder's bit reader: the size code looked up by the top five
// bits in `short_table` (a size of 0 takes `zero_bits` bits and gives 0; this path does not refill), else by the top
// `32 - long_shift` bits in `long_table` (its length plus `len_add`; the reader refilled after it), then `size` bits
// read as a signed difference (a leading 0 bit a negative one) and shifted up by the intra DC precision (+0x2234).
// Returns the difference; `ecx` as the game leaves it
int32_t MovieVid_ReadDCDiff(uint32_t d, uint32_t short_table, uint32_t zero_bits, uint32_t long_table,
                            uint32_t long_shift, uint32_t len_add, uint32_t& ecx) {
    const uint32_t buf = at<uint32_t>(d, 0x14C);
    uint32_t size;
    if (buf < 0xF8000000u) {
        const uint32_t e = short_table + (buf >> 27) * 2;
        size = at<uint8_t>(e, 0);
        if (size == 0) {
            at<uint32_t>(d, 0x150) += zero_bits;
            ecx = buf << zero_bits;
            at<uint32_t>(d, 0x14C) = ecx;
            return 0;
        }
        const uint32_t len = at<uint8_t>(e, 1);
        at<uint32_t>(d, 0x150) += len + size;
        at<uint32_t>(d, 0x14C) = buf << (len & 31);
    } else {
        const uint32_t e = long_table + (buf >> long_shift) * 2;
        size = at<uint8_t>(e, 0);
        const uint32_t len = at<uint8_t>(e, 1) + len_add;
        at<uint32_t>(d, 0x14C) = buf << (len & 31);
        const int32_t missing = at<int32_t>(d, 0x150) + int32_t(len);
        at<int32_t>(d, 0x150) = missing;
        if (missing > 0) {
            const uint32_t p = at<uint32_t>(d, 0x140);
            const uint32_t bits = ((uint32_t(at<uint8_t>(p, 0) ^ 0xA6) << 8) | uint32_t(at<uint8_t>(p, 1) ^ 0xA6)) << (missing & 31);
            at<uint32_t>(d, 0x140) = p + 2;
            at<uint32_t>(d, 0x14C) |= bits;
            at<int32_t>(d, 0x150) -= 16;
        }
        at<uint32_t>(d, 0x150) += size;
    }
    const uint32_t s = at<uint32_t>(d, 0x14C);
    const uint32_t down = (32 - size) & 31;
    const uint32_t fix = uint32_t(int32_t(~s) >> 31) >> down;
    const uint32_t v = s >> down;
    at<uint32_t>(d, 0x14C) = s << (size & 31);
    ecx = at<uint32_t>(d, 0x2234);
    return int32_t((v - fix) << (ecx & 31));
}

// MovieVid_DecodeIntraBlock: an intra block (component `comp`: 0 luma, 1 and 2 chroma) of the decoder: the reader
// refilled, the DC difference added to the component's predictor (+0x21ec, words) and stored as the block's first
// coefficient (+0x154), the AC coefficients read (+0x158 the quantizer table; 0xcc250 with the alternate scan
// +0x223c set, else 0xcbf60, both thiscall), then the inverse transform put into the frame (MovieVid_IdctPutBlock)
void MovieVid_DecodeIntraBlock(uint32_t d, uint32_t comp, uint32_t dst, uint32_t stride) {
    const int32_t missing = at<int32_t>(d, 0x150);
    if (missing > 0) {
        const uint32_t p = at<uint32_t>(d, 0x140);
        const uint32_t bits = ((uint32_t(at<uint8_t>(p, 0) ^ 0xA6) << 8) | uint32_t(at<uint8_t>(p, 1) ^ 0xA6)) << (missing & 31);
        at<uint32_t>(d, 0x140) = p + 2;
        at<uint32_t>(d, 0x14C) |= bits;
        at<int32_t>(d, 0x150) = missing - 16;
    }
    uint32_t ecx = 0;
    const int32_t diff = comp == 0 ? MovieVid_ReadDCDiff(d, 0x007CEC00, 3, 0x007CE8C0, 23, 0, ecx)
                                   : MovieVid_ReadDCDiff(d, 0x007CEC40, 2, 0x007CE4C0, 22, 1, ecx);
    const uint32_t pred = d + 0x21EC + comp * 2;
    at<uint16_t>(pred, 0) = uint16_t(at<uint16_t>(pred, 0) + uint16_t(diff));
    at<uint16_t>(at<uint32_t>(d, 0x154), 0) = at<uint16_t>(pred, 0);
    CallReg(&X86Context::ecx, d, at<uint32_t>(d, 0x223C) ? 0x000CC250 : 0x000CBF60, {at<uint32_t>(d, 0x158)});
    Call(0x000D02C0, {at<uint32_t>(d, 0x154), dst, stride});
}
namespace {
// one bit taken from the decoder's bit reader, put at bit 5 (the DCT type)
uint32_t TakeDctType(uint32_t d) {
    const uint32_t buf = at<uint32_t>(d, 0x14C);
    at<uint32_t>(d, 0x14C) = buf << 1;
    at<uint32_t>(d, 0x150) += 1;
    return (buf >> 31) << 5;
}
// two bits taken, put at bits 6 and 7 (the motion type)
uint32_t TakeMotionType(uint32_t d) {
    const uint32_t buf = at<uint32_t>(d, 0x14C);
    at<uint32_t>(d, 0x14C) = buf << 2;
    at<uint32_t>(d, 0x150) += 2;
    return (buf >> 24) & 0xC0;
}
// a code looked up by the reader's top `32 - shift` bits in `table` (each entry the value and its length) and taken
uint32_t TakeCode(uint32_t d, uint32_t table, uint32_t shift) {
    const uint32_t buf = at<uint32_t>(d, 0x14C);
    const uint32_t e = table + (buf >> shift) * 2;
    at<uint32_t>(d, 0x14C) = buf << (at<uint8_t>(e, 1) & 31);
    at<uint32_t>(d, 0x150) += at<uint8_t>(e, 1);
    return at<uint8_t>(e, 0);
}
}  // namespace

// MovieVid_ReadMacroblockType: a macroblock's type for the picture type (+0x2164: 1 I, 2 P, 3 B; 0 for any other)
// from its table (0x007ce960, 0x007ce968, 0x007ce9a8), then, unless the frame-only flag (+0x2238) is set, the motion
// type (P with motion, B not intra) and the DCT type (I; P and B coded or intra). With the flag, P and B get bit 7
// (P only with motion). P types always get bit 3 (forward motion)
uint32_t MovieVid_ReadMacroblockType(uint32_t d) {
    const uint32_t type = at<uint32_t>(d, 0x2164);
    const bool frame_only = at<uint32_t>(d, 0x2238) != 0;
    if (type == 1) {
        uint32_t v = TakeCode(d, 0x007CE960, 31);
        if (!frame_only) v |= TakeDctType(d);
        return v;
    }
    if (type == 2) {
        uint32_t v = TakeCode(d, 0x007CE968, 27);
        if (frame_only) return (v & 8 ? v | 0x80 : v) | 8;
        if (v & 8) v |= TakeMotionType(d);
        if (v & 3) v |= TakeDctType(d);
        return v | 8;
    }
    if (type == 3) {
        uint32_t v = TakeCode(d, 0x007CE9A8, 26);
        if (frame_only) return v | 0x80;
        if (v & 1) return v | TakeDctType(d);
        v |= TakeMotionType(d);
        if (v & 3) v |= TakeDctType(d);
        return v;
    }
    return 0;
}

// MovieVid_PredictLastMotion: a macroblock predicted from the reference by the motion's vector (+0x20 x, +0x24 y,
// half pixels), the position clamped to the picture (+0x2208, +0x2214; a negative one to 0); the luma by the table's
// entry for its half-pixel bits, the chroma at half the vector (rounded toward 0) by entries 4..7
void MovieVid_PredictLastMotion(uint32_t d, uint32_t motion, uint32_t table) {
    int32_t mx = at<int32_t>(motion, 0x20), my = at<int32_t>(motion, 0x24);
    const int32_t x2 = at<int32_t>(d, 0x21F4) * 2, y2 = at<int32_t>(d, 0x2218) * 2;
    int32_t px = x2 + mx, py = my + y2;
    if (px > at<int32_t>(d, 0x2208)) {
        px = px < 0 ? 0 : at<int32_t>(d, 0x2208);
        mx = px - x2;
    }
    if (py > at<int32_t>(d, 0x2214)) {
        py = py < 0 ? 0 : at<int32_t>(d, 0x2214);
        my = py - y2;
    }
    const uint32_t stride = at<uint32_t>(d, 0x21F8);
    const uint32_t src = uint32_t(py >> 1) * stride + uint32_t(px >> 1) + at<uint32_t>(motion, 0);
    const uint32_t half = uint32_t(((py & 1) << 1) | (px & 1));
    Call(at<uint32_t>(table, half * 4), {at<uint32_t>(d, 0x221C) + at<uint32_t>(d, 0x21F4), src, stride, 0x10});
    const int32_t cx = mx / 2, cy = my / 2;
    const uint32_t uv = at<uint32_t>(d, 0x21FC);
    const uint32_t chalf = uint32_t(((cy & 1) << 1) | (cx & 1));
    const uint32_t offset = uint32_t((at<int32_t>(d, 0x2218) + cy) >> 1) * uv + uint32_t((at<int32_t>(d, 0x21F4) + cx) >> 1);
    const uint32_t fn = at<uint32_t>(table, 0x10 + chalf * 4);
    Call(fn, {at<uint32_t>(d, 0x2220) + uint32_t(at<int32_t>(d, 0x21F4) >> 1), at<uint32_t>(motion, 4) + offset, uv, 8});
    Call(fn, {at<uint32_t>(d, 0x2224) + uint32_t(at<int32_t>(d, 0x21F4) >> 1), at<uint32_t>(motion, 8) + offset,
              at<uint32_t>(d, 0x21FC), 8});
}

// MovieVid_PredictFrameMotion: a frame macroblock's motion read and predicted: the horizontal then vertical motion
// deltas (MovieVid_ReadMotionDelta 0xcea00, each with its f-code +0x30, +0x34; the bit reader refilled before each)
// added to the motion's vectors and wrapped to 5 + f-code bits (+0x20 and +0x28 x, +0x24 and +0x2c y), then the
// macroblock predicted from them as MovieVid_PredictLastMotion does. The motion argument's slot ends as the chroma's
// vertical vector, as the game's code leaves it
void MovieVid_PredictFrameMotion(uint32_t d, uint32_t slot, uint32_t table) {
    const uint32_t motion = at<uint32_t>(slot, 0);
    auto refill = [&] {
        const int32_t missing = at<int32_t>(d, 0x150);
        if (missing <= 0) return;
        const uint32_t p = at<uint32_t>(d, 0x140);
        const uint32_t bits = ((uint32_t(at<uint8_t>(p, 0) ^ 0xA6) << 8) | uint32_t(at<uint8_t>(p, 1) ^ 0xA6)) << (missing & 31);
        at<uint32_t>(d, 0x140) = p + 2;
        at<uint32_t>(d, 0x14C) |= bits;
        at<int32_t>(d, 0x150) = missing - 16;
    };
    auto vector = [&](uint32_t off) {
        refill();
        const uint32_t delta = CallReg(&X86Context::ecx, d, 0x000CEA00, {at<uint32_t>(motion, 0x30 + off)});
        const uint32_t shift = (0x1B - at<uint32_t>(motion, 0x30 + off)) & 31;
        const int32_t v = int32_t((delta + at<uint32_t>(motion, 0x20 + off)) << shift) >> shift;
        at<int32_t>(motion, 0x20 + off) = v;
        at<int32_t>(motion, 0x28 + off) = v;
        return v;
    };
    int32_t mx = vector(0);
    at<int32_t>(slot, 0) = mx;
    int32_t my = vector(4);
    const int32_t x2 = at<int32_t>(d, 0x21F4) * 2, y2 = at<int32_t>(d, 0x2218) * 2;
    int32_t px = x2 + mx, py = y2 + my;
    if (px > at<int32_t>(d, 0x2208)) {
        px = px < 0 ? 0 : at<int32_t>(d, 0x2208);
        mx = px - x2;
        at<int32_t>(slot, 0) = mx;
    }
    if (py > at<int32_t>(d, 0x2214)) {
        py = py < 0 ? 0 : at<int32_t>(d, 0x2214);
        my = py - y2;
    }
    const uint32_t stride = at<uint32_t>(d, 0x21F8);
    const uint32_t half = uint32_t(((py & 1) << 1) | (px & 1));
    const uint32_t src = uint32_t(py >> 1) * stride + uint32_t(px >> 1) + at<uint32_t>(motion, 0);
    Call(at<uint32_t>(table, half * 4), {at<uint32_t>(d, 0x221C) + at<uint32_t>(d, 0x21F4), src, stride, 0x10});
    const int32_t cx = at<int32_t>(slot, 0) / 2, cy = my / 2;
    at<int32_t>(slot, 0) = cy;
    const uint32_t uv = at<uint32_t>(d, 0x21FC);
    const uint32_t chalf = uint32_t(((cy & 1) << 1) | (cx & 1));
    const uint32_t offset = uint32_t((at<int32_t>(d, 0x2218) + cy) >> 1) * uv + uint32_t((cx + at<int32_t>(d, 0x21F4)) >> 1);
    const uint32_t fn = at<uint32_t>(table, 0x10 + chalf * 4);
    Call(fn, {uint32_t(at<int32_t>(d, 0x21F4) >> 1) + at<uint32_t>(d, 0x2220), at<uint32_t>(motion, 4) + offset, uv, 8});
    Call(fn, {uint32_t(at<int32_t>(d, 0x21F4) >> 1) + at<uint32_t>(d, 0x2224), at<uint32_t>(motion, 8) + offset,
              at<uint32_t>(d, 0x21FC), 8});
}


// MovieVid_PredictFieldMotion: a frame macroblock predicted from two field vectors: for each field (the first one's
// vectors +0x20 x and +0x24 y, the second's +0x28 and +0x2c) the bit reader refilled and the field-select bit taken,
// the horizontal delta (MovieVid_ReadMotionDelta 0xcea00, f-code +0x30) added and wrapped to 5 + f-code bits, then
// (refilled again) the vertical delta (f-code +0x34) added to half the stored vector, which keeps twice the result. The
// position, in field lines vertically, is clamped to the picture (+0x2208, +0x220c; a negative one to 0); the field's
// eight luma rows come from the selected reference field (every other row: twice the stride) into its own rows (the
// second field one row down), the chroma's four rows at half the vector (rounded toward 0) likewise. The motion
// argument's slot ends as the second field's chroma x vector, as the game's code leaves it
void MovieVid_PredictFieldMotion(uint32_t d, uint32_t slot, uint32_t table) {
    const uint32_t motion = at<uint32_t>(slot, 0);
    auto refill = [&] {
        const int32_t missing = at<int32_t>(d, 0x150);
        if (missing <= 0) return;
        const uint32_t p = at<uint32_t>(d, 0x140);
        const uint32_t bits = ((uint32_t(at<uint8_t>(p, 0) ^ 0xA6) << 8) | uint32_t(at<uint8_t>(p, 1) ^ 0xA6)) << (missing & 31);
        at<uint32_t>(d, 0x140) = p + 2;
        at<uint32_t>(d, 0x14C) |= bits;
        at<int32_t>(d, 0x150) = missing - 16;
    };
    for (uint32_t field = 0; field < 2; field++) {
        const uint32_t off = field * 8;
        refill();
        const uint32_t held = at<uint32_t>(d, 0x14C);
        const uint32_t select = held >> 31;  // the reference field
        at<uint32_t>(d, 0x150) += 1;
        at<uint32_t>(d, 0x14C) = held << 1;
        const uint32_t dx = CallReg(&X86Context::ecx, d, 0x000CEA00, {at<uint32_t>(motion, 0x30)});
        const uint32_t shift = (0x1B - at<uint32_t>(motion, 0x30)) & 31;
        int32_t mx = int32_t((dx + at<uint32_t>(motion, 0x20 + off)) << shift) >> shift;
        at<int32_t>(motion, 0x20 + off) = mx;
        at<int32_t>(slot, 0) = mx;
        refill();
        const uint32_t dy = CallReg(&X86Context::ecx, d, 0x000CEA00, {at<uint32_t>(motion, 0x34)});
        int32_t my = int32_t(dy + uint32_t(at<int32_t>(motion, 0x24 + off) >> 1));
        at<uint32_t>(motion, 0x24 + off) = uint32_t(my) * 2;
        const uint32_t x2 = at<uint32_t>(d, 0x21F4) * 2;
        const int32_t y = at<int32_t>(d, 0x2218);
        int32_t px = int32_t(x2 + uint32_t(mx)), py = int32_t(uint32_t(y) + uint32_t(my));
        if (px > at<int32_t>(d, 0x2208)) {
            px = px < 0 ? 0 : at<int32_t>(d, 0x2208);
            mx = int32_t(uint32_t(px) - x2);
            at<int32_t>(slot, 0) = mx;
        }
        if (py > at<int32_t>(d, 0x220C)) {
            py = py < 0 ? 0 : at<int32_t>(d, 0x220C);
            my = int32_t(uint32_t(py) - at<uint32_t>(d, 0x2218));
        }
        const uint32_t stride = at<uint32_t>(d, 0x21F8);
        const uint32_t half = uint32_t(((py & 1) << 1) | (px & 1));
        const uint32_t src = ((uint32_t(py) & ~1u) + select) * stride + uint32_t(px >> 1) + at<uint32_t>(motion, 0);
        const uint32_t dst = at<uint32_t>(d, 0x221C) + at<uint32_t>(d, 0x21F4) + (field ? stride : 0);
        Call(at<uint32_t>(table, half * 4), {dst, src, stride * 2, 8});
        const int32_t cx = at<int32_t>(slot, 0) / 2, cy = my / 2;
        if (field) at<int32_t>(slot, 0) = cx;
        const uint32_t row = uint32_t(at<int32_t>(d, 0x2218) >> 1) + (uint32_t(cy) & ~1u) + select;
        const uint32_t uv = at<uint32_t>(d, 0x21FC);
        const uint32_t offset = row * uv + uint32_t(int32_t(uint32_t(cx) + at<uint32_t>(d, 0x21F4)) >> 1);
        const uint32_t chalf = uint32_t(((cy & 1) << 1) | (cx & 1));
        Call(at<uint32_t>(table, 0x10 + chalf * 4), {uint32_t(at<int32_t>(d, 0x21F4) >> 1) + (field ? uv : 0) + at<uint32_t>(d, 0x2220),
                                                     at<uint32_t>(motion, 4) + offset, uv * 2, 4});
        const uint32_t uv2 = at<uint32_t>(d, 0x21FC);
        Call(at<uint32_t>(table, 0x10 + chalf * 4), {uint32_t(at<int32_t>(d, 0x21F4) >> 1) + (field ? uv2 : 0) + at<uint32_t>(d, 0x2224),
                                                     at<uint32_t>(motion, 8) + offset, uv2 * 2, 4});
    }
}
namespace {
// the decoder's dual-prime differential vector component (MPEG-2 dmvector: 0, +1 or -1) from the top two bits of the
// bit reader, by the table at 0x007cea98 (each entry the value and its length), its bits taken
int32_t TakeDmv(uint32_t d) {
    const uint32_t buf = at<uint32_t>(d, 0x14C);
    const uint32_t e = 0x007CEA98 + (buf >> 30) * 2;
    at<uint32_t>(d, 0x14C) = buf << (at<uint8_t>(e, 1) & 31);
    at<uint32_t>(d, 0x150) += at<uint8_t>(e, 1);
    return at<int8_t>(e, 0);
}
// a position (twice the macroblock's x plus the vector, the macroblock's y plus the vector) clamped to the picture
// (+0x2208, +0x220c; a negative one to 0), the vector following it
void ClampDual(uint32_t d, int32_t& px, int32_t& vx, int32_t& py, int32_t& vy) {
    const uint32_t x2 = at<uint32_t>(d, 0x21F4) * 2;
    if (px > at<int32_t>(d, 0x2208)) {
        px = px < 0 ? 0 : at<int32_t>(d, 0x2208);
        vx = int32_t(uint32_t(px) - x2);
    }
    if (py > at<int32_t>(d, 0x220C)) {
        py = py < 0 ? 0 : at<int32_t>(d, 0x220C);
        vy = int32_t(uint32_t(py) - at<uint32_t>(d, 0x2218));
    }
}
}  // namespace

// MovieVid_PredictDualPrime: a frame macroblock predicted by dual prime: the bit reader refilled, the horizontal
// delta (MovieVid_ReadMotionDelta 0xcea00, f-code +0x30) added to the motion's x (+0x20) and wrapped to 5 + f-code
// bits (+0x20 and +0x28 keep it), refilled again, the differential x (TakeDmv), the vertical delta (f-code +0x34) added
// to half the stored y (+0x24 and +0x2c keep twice the result) and the differential y. The vectors are in field lines
// vertically; each position is clamped to the picture (+0x2208, +0x220c; a negative one to 0). First the top field's
// eight luma rows are put (the fixed put table 0x008c0208, every other row: twice the stride) from the bottom
// reference field at the vector scaled by 3/2 (rounded up for a positive one) plus the differential, the vertical one
// less 1, then the bottom field's rows from the top reference field at half the vector plus the differential (the
// vertical one plus 1); the chroma's four rows each at half its vector (rounded toward 0) likewise (entries 4..7).
// Then both fields are averaged (the table 0x008c0228) with the prediction from their own reference field at the
// vector itself, luma and chroma. The table argument is not read; the motion argument's slot ends as the last luma
// rows' offset into the reference, as the game's code leaves it
void MovieVid_PredictDualPrime(uint32_t d, uint32_t slot) {
    constexpr uint32_t kPut = 0x008C0208, kAvg = 0x008C0228;
    const uint32_t motion = at<uint32_t>(slot, 0);
    auto refill = [&] {
        const int32_t missing = at<int32_t>(d, 0x150);
        if (missing <= 0) return;
        const uint32_t p = at<uint32_t>(d, 0x140);
        const uint32_t bits = ((uint32_t(at<uint8_t>(p, 0) ^ 0xA6) << 8) | uint32_t(at<uint8_t>(p, 1) ^ 0xA6)) << (missing & 31);
        at<uint32_t>(d, 0x140) = p + 2;
        at<uint32_t>(d, 0x14C) |= bits;
        at<int32_t>(d, 0x150) = missing - 16;
    };
    refill();
    const uint32_t dx = CallReg(&X86Context::ecx, d, 0x000CEA00, {at<uint32_t>(motion, 0x30)});
    const uint32_t shift = (0x1B - at<uint32_t>(motion, 0x30)) & 31;
    int32_t mx = int32_t((dx + at<uint32_t>(motion, 0x20)) << shift) >> shift;
    at<int32_t>(motion, 0x20) = mx;
    at<int32_t>(motion, 0x28) = mx;
    refill();
    const int32_t dmvx = TakeDmv(d);
    const uint32_t dy = CallReg(&X86Context::ecx, d, 0x000CEA00, {at<uint32_t>(motion, 0x34)});
    int32_t my = int32_t(dy + uint32_t(at<int32_t>(motion, 0x24) >> 1));
    at<uint32_t>(motion, 0x24) = uint32_t(my) * 2;
    at<uint32_t>(motion, 0x2C) = uint32_t(my) * 2;
    const int32_t dmvy = TakeDmv(d);
    const uint32_t up_x = mx > 0, up_y = my > 0;

    // a field's chroma (both planes, four rows each) put at half the vector by the put table's entries 4..7: the top
    // field's (`odd_row`) from the bottom reference field, the bottom field's (one row down) from the top one
    auto chroma = [&](int32_t vx, int32_t vy, bool odd_row) {
        const int32_t cx = vx / 2, cy = vy / 2;
        const uint32_t chalf = uint32_t(((cy & 1) << 1) | (cx & 1));
        const uint32_t uv = at<uint32_t>(d, 0x21FC);
        const uint32_t row = uint32_t(at<int32_t>(d, 0x2218) >> 1) + (odd_row ? uint32_t(cy) | 1 : uint32_t(cy) & ~1u);
        const uint32_t offset = row * uv + uint32_t(int32_t(uint32_t(cx) + at<uint32_t>(d, 0x21F4)) >> 1);
        const uint32_t fn = at<uint32_t>(kPut, 0x10 + chalf * 4);
        Call(fn, {uint32_t(at<int32_t>(d, 0x21F4) >> 1) + (odd_row ? 0 : uv) + at<uint32_t>(d, 0x2220),
                  at<uint32_t>(motion, 4) + offset, uv * 2, 4});
        const uint32_t uv2 = at<uint32_t>(d, 0x21FC);
        Call(fn, {uint32_t(at<int32_t>(d, 0x21F4) >> 1) + (odd_row ? 0 : uv2) + at<uint32_t>(d, 0x2224),
                  at<uint32_t>(motion, 8) + offset, uv2 * 2, 4});
    };

    // the top field from the bottom reference field
    {
        int32_t vx = int32_t(dmvx + uint32_t(int32_t(up_x + uint32_t(mx) * 3) >> 1));
        int32_t vy = int32_t(uint32_t(int32_t(up_y + uint32_t(my) * 3) >> 1) + uint32_t(dmvy) - 1);
        int32_t px = int32_t(at<uint32_t>(d, 0x21F4) * 2 + uint32_t(vx)), py = int32_t(at<uint32_t>(d, 0x2218) + uint32_t(vy));
        ClampDual(d, px, vx, py, vy);
        const uint32_t stride = at<uint32_t>(d, 0x21F8);
        const uint32_t half = uint32_t(((py & 1) << 1) | (px & 1));
        const uint32_t src = (uint32_t(py) | 1) * stride + uint32_t(px >> 1) + at<uint32_t>(motion, 0);
        Call(at<uint32_t>(kPut, half * 4), {at<uint32_t>(d, 0x221C) + at<uint32_t>(d, 0x21F4), src, stride * 2, 8});
        chroma(vx, vy, true);
    }
    // the bottom field from the top reference field
    {
        int32_t vx = int32_t(uint32_t(int32_t(up_x + uint32_t(mx)) >> 1) + uint32_t(dmvx));
        int32_t vy = int32_t(uint32_t(int32_t(up_y + uint32_t(my)) >> 1) + uint32_t(dmvy) + 1);
        int32_t px = int32_t(at<uint32_t>(d, 0x21F4) * 2 + uint32_t(vx)), py = int32_t(at<uint32_t>(d, 0x2218) + uint32_t(vy));
        ClampDual(d, px, vx, py, vy);
        const uint32_t stride = at<uint32_t>(d, 0x21F8);
        const uint32_t half = uint32_t(((py & 1) << 1) | (px & 1));
        const uint32_t src = (uint32_t(py) & ~1u) * stride + uint32_t(px >> 1) + at<uint32_t>(motion, 0);
        Call(at<uint32_t>(kPut, half * 4), {stride + at<uint32_t>(d, 0x21F4) + at<uint32_t>(d, 0x221C), src, stride * 2, 8});
        chroma(vx, vy, false);
    }
    // both fields averaged with their own reference field's prediction at the vector
    int32_t px = int32_t(at<uint32_t>(d, 0x21F4) * 2 + uint32_t(mx)), py = int32_t(at<uint32_t>(d, 0x2218) + uint32_t(my));
    ClampDual(d, px, mx, py, my);
    const uint32_t stride = at<uint32_t>(d, 0x21F8);
    const uint32_t half = uint32_t(((py & 1) << 1) | (px & 1));
    const uint32_t row = (uint32_t(py) & ~1u) * stride + uint32_t(px >> 1);
    const uint32_t fn = at<uint32_t>(kAvg, half * 4);
    Call(fn, {at<uint32_t>(d, 0x221C) + at<uint32_t>(d, 0x21F4), at<uint32_t>(motion, 0) + row, stride * 2, 8});
    const uint32_t stride2 = at<uint32_t>(d, 0x21F8);
    Call(fn, {at<uint32_t>(d, 0x221C) + stride2 + at<uint32_t>(d, 0x21F4), at<uint32_t>(motion, 0) + stride2 + row,
              stride2 * 2, 8});
    const int32_t cx = mx / 2, cy = my / 2;
    const uint32_t chalf = uint32_t(((cy & 1) << 1) | (cx & 1));
    const uint32_t uv = at<uint32_t>(d, 0x21FC);
    const uint32_t offset = (uint32_t(at<int32_t>(d, 0x2218) >> 1) + (uint32_t(cy) & ~1u)) * uv +
                            uint32_t(int32_t(uint32_t(cx) + at<uint32_t>(d, 0x21F4)) >> 1);
    const uint32_t cfn = at<uint32_t>(kAvg, 0x10 + chalf * 4);
    for (uint32_t plane = 0; plane < 2; plane++) {
        const uint32_t dst = at<uint32_t>(d, 0x2220 + plane * 4), ref = at<uint32_t>(motion, 4 + plane * 4);
        const uint32_t uv0 = at<uint32_t>(d, 0x21FC);
        Call(cfn, {uint32_t(at<int32_t>(d, 0x21F4) >> 1) + dst, ref + offset, uv0 * 2, 4});
        const uint32_t uv1 = at<uint32_t>(d, 0x21FC);
        Call(cfn, {uint32_t(at<int32_t>(d, 0x21F4) >> 1) + uv1 + dst, ref + uv1 + offset, uv1 * 2, 4});
    }
    at<uint32_t>(slot, 0) = row;
}
}  // namespace
namespace {
void LoadMm(const X86Context& ctx, uint64_t mm[4]) { for (int i = 0; i < 4; i++) mm[i] = ctx.mm[i]; }
void StoreMm(X86Context& ctx, const uint64_t mm[4]) { for (int i = 0; i < 4; i++) ctx.mm[i] = mm[i]; }
}  // namespace

// MovieVid_PutBlock (eax the coefficients, ecx the frame, edx the stride): ecx the sixth row
DECOMP_FUNC(000CF8C0) {
    uint64_t mm[4];
    LoadMm(ctx, mm);
    decomp::MovieVid_PutBlock(ctx.eax, ctx.ecx, ctx.edx, mm);
    ctx.ecx += 6 * ctx.edx;
    StoreMm(ctx, mm);
    decomp::ReturnCdecl(ctx);
}

// MovieVid_AddBlock (eax the frame, ecx the coefficients, edx the stride): eax the last row
DECOMP_FUNC(000CF950) {
    uint64_t mm[4];
    LoadMm(ctx, mm);
    decomp::MovieVid_AddBlock(ctx.eax, ctx.ecx, ctx.edx, mm);
    ctx.eax += 7 * ctx.edx;
    StoreMm(ctx, mm);
    decomp::ReturnCdecl(ctx);
}

// MovieVid_AddBlockDCOnly (eax the frame, ecx the stride, edx the coefficient): eax the last row, edx dc
DECOMP_FUNC(000CFA70) {
    uint64_t mm[4];
    LoadMm(ctx, mm);
    ctx.edx = uint32_t(decomp::MovieVid_AddBlockDCOnly(ctx.eax, ctx.ecx, ctx.edx, mm));
    ctx.eax += 7 * ctx.ecx;
    StoreMm(ctx, mm);
    decomp::ReturnCdecl(ctx);
}

// MovieVid_IdctPutBlock (block, frame, stride; cdecl): eax the block, ecx the sixth row, edx the stride
DECOMP_FUNC(000D02C0) {
    using decomp::Arg;
    uint64_t mm[4];
    const uint32_t dst = Arg(ctx, 1), stride = Arg(ctx, 2);
    ctx.eax = decomp::MovieVid_IdctPutBlock(Arg(ctx, 0), dst, stride, mm);
    ctx.ecx = dst + 6 * stride, ctx.edx = stride;
    StoreMm(ctx, mm);
    decomp::ReturnCdecl(ctx);
}

// MovieVid_IdctAddBlock (count, block, frame, stride; cdecl): eax the last row; DC only, ecx the stride and edx dc,
// otherwise ecx the block and edx the stride
DECOMP_FUNC(000D0330) {
    using decomp::Arg;
    uint64_t mm[4];
    LoadMm(ctx, mm);
    const uint32_t block = Arg(ctx, 1), dst = Arg(ctx, 2), stride = Arg(ctx, 3);
    int32_t dc = 0;
    const bool dc_only = decomp::MovieVid_IdctAddBlock(Arg(ctx, 0), block, dst, stride, mm, dc);
    ctx.eax = dst + 7 * stride;
    if (dc_only) ctx.ecx = stride, ctx.edx = uint32_t(dc);
    else ctx.ecx = block, ctx.edx = stride;
    StoreMm(ctx, mm);
    decomp::ReturnCdecl(ctx);
}

// MovieVid_ReadCodedBlockPattern (ecx the decoder): eax the value, ecx the count of missing bits, edx the length
DECOMP_FUNC(000CEB80) {
    const uint32_t d = ctx.ecx;
    uint32_t length = 0;
    ctx.eax = decomp::MovieVid_ReadCodedBlockPattern(d, length);
    ctx.ecx = decomp::at<uint32_t>(d, 0x150), ctx.edx = length;
    decomp::ReturnCdecl(ctx);
}

// MovieVid_BuildQuantTables (ecx the decoder, which; ret 4): made, eax 0x40 and edx past the tables; otherwise eax
// which and dl the scale type
DECOMP_FUNC(000CE7D0) {
    const uint32_t which = decomp::Arg(ctx, 0), d = ctx.ecx;
    if (decomp::MovieVid_BuildQuantTables(d, which)) {
        ctx.eax = 0x40, ctx.edx = d + (which << 12) + 0x160 + 0x1000;
    } else {
        ctx.eax = which, ctx.edx = (ctx.edx & ~0xFFu) | decomp::at<uint8_t>(d, 0x2246);
    }
    ctx.esp += 4 + 4;
}

// MovieVid_PredictZeroMotion (ecx the decoder, motion, table; ret 8)
DECOMP_FUNC(000CD630) {
    decomp::MovieVid_PredictZeroMotion(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// MovieVid_ReadLumaDCDiff and MovieVid_ReadChromaDCDiff (ecx the decoder): eax the difference, edx the decoder
DECOMP_FUNC(000CEC20) {
    const uint32_t d = ctx.ecx;
    ctx.eax = uint32_t(decomp::MovieVid_ReadDCDiff(d, 0x007CEC00, 3, 0x007CE8C0, 23, 0, ctx.ecx));
    ctx.edx = d;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000CED80) {
    const uint32_t d = ctx.ecx;
    ctx.eax = uint32_t(decomp::MovieVid_ReadDCDiff(d, 0x007CEC40, 2, 0x007CE4C0, 22, 1, ctx.ecx));
    ctx.edx = d;
    decomp::ReturnCdecl(ctx);
}

// MovieVid_DecodeIntraBlock (ecx the decoder, comp, frame, stride; ret 0xc)
DECOMP_FUNC(000CEEF0) {
    using decomp::Arg;
    decomp::MovieVid_DecodeIntraBlock(ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}

// MovieVid_ReadMacroblockType (ecx the decoder): eax the type, edx the decoder
DECOMP_FUNC(000CE850) {
    const uint32_t d = ctx.ecx;
    ctx.eax = decomp::MovieVid_ReadMacroblockType(d);
    ctx.edx = d;
    decomp::ReturnCdecl(ctx);
}

// MovieVid_PredictLastMotion (ecx the decoder, motion, table; ret 8)
DECOMP_FUNC(000CD4F0) {
    decomp::MovieVid_PredictLastMotion(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// MovieVid_PredictFrameMotion (ecx the decoder; motion, table; ret 8)
DECOMP_FUNC(000CC840) {
    decomp::MovieVid_PredictFrameMotion(ctx.ecx, ctx.esp + 4, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// MovieVid_PredictFieldMotion (ecx the decoder; motion, table; ret 8)
DECOMP_FUNC(000CCA70) {
    decomp::MovieVid_PredictFieldMotion(ctx.ecx, ctx.esp + 4, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// MovieVid_PredictDualPrime (ecx the decoder; motion, table; ret 8)
DECOMP_FUNC(000CCEF0) {
    decomp::MovieVid_PredictDualPrime(ctx.ecx, ctx.esp + 4);
    ctx.esp += 4 + 8;
}
namespace decomp {
namespace {

// the decoder's bit reader (+0x140 the read position, +0x14c the bits held, the next at the top, +0x150 the count of
// bits missing): two more bytes, each xor 0xa6, put in below the bits held while bits are missing
struct BitReader {
    uint32_t p, bits;
    int32_t missing;
    void Refill() {
        if (missing <= 0) return;
        bits |= Word() << (missing & 31);
        p += 2;
        missing -= 16;
    }
    uint32_t Word() const { return (uint32_t(at<uint8_t>(p, 0) ^ 0xA6) << 8) | uint32_t(at<uint8_t>(p, 1) ^ 0xA6); }
};

// a level of 16 bits or more saturated the game's way
uint32_t Saturate(uint32_t v) {
    if (int32_t(v) != int32_t(int16_t(v))) v = (uint32_t(int32_t(v) >> 27) & ~0xFu) ^ 0x7FF0u;
    return v;
}

// the tables of codes (each entry three bytes: the run, the level, the length less one), by the top bits
struct CoeffTables {
    uint32_t first28;  // codes from 0x28000000 for the first coefficient (0: none, the next ones checked)
    uint32_t next28;   // codes from 0x28000000 after it (0: none)
    uint32_t from04;   // codes from 0x04000000, the escape among them (a run of 64 or more)
    uint32_t from02;   // codes from 0x02000000
    bool non_intra;    // the levels of a non-intra block: (2 * level + 1) * quantizer / 2
};

// MovieVid_Read*Coeffs: the block's (+0x154) coefficients until the end of block, each code's run stepping through
// the scan order (+0x2240, 64 bytes) and its level times the quantizer word of the coefficient (`quant`), an escape
// a run of six bits and a level of twelve; the levels' parity, from the block's first word (intra) or -1, flips the
// last word's bit 4. Returns the last run; `parity` the parity's bit 4, `bits` the bits held at the end
int32_t MovieVid_ReadCoeffs(uint32_t d, uint32_t quant, const CoeffTables& t, uint32_t end_bits, uint32_t& parity) {
    const uint32_t scan = at<uint32_t>(d, 0x2240), block = at<uint32_t>(d, 0x154);
    BitReader r{at<uint32_t>(d, 0x140), at<uint32_t>(d, 0x14C), at<int32_t>(d, 0x150)};
    int32_t run = t.non_intra ? -1 : 0;
    uint32_t sum = t.non_intra ? 0xFFFFFFFFu : ~uint32_t(int32_t(at<int16_t>(block, 0)));
    r.Refill();
    uint32_t t28 = t.first28 ? t.first28 : t.next28;
    for (;;) {
        uint32_t e = 0;
        if (t28 && r.bits >= 0x28000000u) {
            e = t28 + ((r.bits >> 27) - 5) * 3;
            run += at<uint8_t>(e, 0);
            if (run >= 0x40) break;
        } else if (r.bits >= 0x04000000u) {
            e = t.from04 + ((r.bits >> 24) - 4) * 3;
            run += at<uint8_t>(e, 0);
            if (run >= 0x40) {
                // an escape: the run in the six bits below the code, the level in the next twelve
                run = int32_t((r.bits >> 20) & 0x3F) + run - 0x40;
                if (run >= 0x40) break;
                const uint32_t i = at<uint8_t>(scan, uint32_t(run));
                r.missing += 12;
                r.bits <<= 12;
                r.Refill();
                const uint32_t q = at<uint16_t>(quant, i * 2);
                int32_t v;
                if (t.non_intra) {
                    const uint32_t level = uint32_t(int32_t(r.bits) >> 31) + uint32_t(int32_t(r.bits) >> 20);
                    v = int32_t((level * 2 + 1) * q);
                    v = ((v + (v < 0 ? 0x1F : 0)) >> 5) << 4;
                } else {
                    v = int32_t(q * uint32_t(int32_t(r.bits) >> 20));
                    v = ((v + (v < 0 ? 0xF : 0)) >> 4) << 4;
                }
                const uint32_t level = Saturate(uint32_t(v));
                at<uint16_t>(block, uint32_t(at<uint8_t>(scan, uint32_t(run))) * 2) = uint16_t(level);
                sum ^= level;
                r.bits <<= 12;
                r.missing += 12;
                r.Refill();
                t28 = t.next28;
                continue;
            }
        } else if (r.bits >= 0x02000000u) {
            e = t.from02 + ((r.bits >> 22) - 8) * 3;
            run += at<uint8_t>(e, 0);
            if (run >= 0x40) break;
        } else if (r.bits >= 0x00800000u) {
            e = 0x007CEDB0 + ((r.bits >> 19) - 16) * 3;
            run += at<uint8_t>(e, 0);
            if (run >= 0x40) break;
        } else if (r.bits >= 0x00200000u) {
            e = 0x007CED20 + ((r.bits >> 17) - 16) * 3;
            run += at<uint8_t>(e, 0);
            if (run >= 0x40) break;
        } else {
            // the longest codes: sixteen bits taken at once and two more bytes read in their place
            const uint32_t w = r.Word() << ((r.missing + 16) & 31);
            e = 0x007CECC0 + (r.bits >> 16) * 3;
            r.bits = (r.bits << 16) | w;
            run += at<uint8_t>(e, 0);
            r.p += 2;
            if (run >= 0x40) break;
        }
        const uint32_t i = at<uint8_t>(scan, uint32_t(run));
        const uint32_t length = at<uint8_t>(e, 2);
        r.bits <<= length & 31;
        r.missing += int32_t(length) + 1;
        const uint32_t q = at<uint16_t>(quant, i * 2);
        uint32_t v;
        if (t.non_intra) {
            v = (uint32_t(at<uint8_t>(e, 1)) * 2 + 1) * q;
            v ^= uint32_t(int32_t(r.bits) >> 26);
            v = uint32_t(int32_t(v) >> 1);
        } else {
            v = q * at<uint8_t>(e, 1);
            v ^= uint32_t(int32_t(r.bits) >> 27);
        }
        v = (v & ~0xFu) - (uint32_t(int32_t(r.bits) >> 31) << 4);  // the sign bit after the code
        const uint32_t level = Saturate(v);
        at<uint16_t>(block, i * 2) = uint16_t(level);
        sum ^= level;
        r.bits <<= 1;
        r.Refill();
        t28 = t.next28;
    }
    parity = sum & 0x10;
    at<uint16_t>(block, 0x7E) ^= uint16_t(parity);
    // the end of block code's bits
    r.bits <<= end_bits;
    r.missing += int32_t(end_bits);
    at<int32_t>(d, 0x150) = r.missing;
    at<uint32_t>(d, 0x140) = r.p;
    at<uint32_t>(d, 0x14C) = r.bits;
    return run;
}

constexpr CoeffTables kIntraB14{0x007CEEC8, 0x007CEEC8, 0x007CEE58, 0x007CEE40, false};
constexpr CoeffTables kIntraB15{0, 0, 0x007CEF90, 0x007CEF74, false};
constexpr CoeffTables kNonIntra{0x007CEF20, 0x007CEEC8, 0x007CEE58, 0x007CEE40, true};
}  // namespace
}  // namespace

// MovieVid_ReadIntraCoeffs (ecx the decoder, the quantizer words; ret 4): eax the decoder, ecx the parity bit, edx the
// bits held
DECOMP_FUNC(000CBF60) {
    const uint32_t d = ctx.ecx;
    uint32_t parity = 0;
    decomp::MovieVid_ReadCoeffs(d, decomp::Arg(ctx, 0), decomp::kIntraB14, 2, parity);
    ctx.eax = d, ctx.ecx = parity, ctx.edx = decomp::at<uint32_t>(d, 0x14C);
    ctx.esp += 4 + 4;
}

// MovieVid_ReadIntraCoeffsAlt (table B.15; ecx the decoder, the quantizer words; ret 4): eax the decoder, ecx the
// parity bit, edx the block
DECOMP_FUNC(000CC250) {
    const uint32_t d = ctx.ecx;
    uint32_t parity = 0;
    decomp::MovieVid_ReadCoeffs(d, decomp::Arg(ctx, 0), decomp::kIntraB15, 4, parity);
    ctx.eax = d, ctx.ecx = parity, ctx.edx = decomp::at<uint32_t>(d, 0x154);
    ctx.esp += 4 + 4;
}

// MovieVid_ReadNonIntraCoeffs (ecx the decoder, the quantizer words; ret 4): eax the last run, ecx the block, edx the
// decoder
DECOMP_FUNC(000CC510) {
    const uint32_t d = ctx.ecx;
    uint32_t parity = 0;
    ctx.eax = uint32_t(decomp::MovieVid_ReadCoeffs(d, decomp::Arg(ctx, 0), decomp::kNonIntra, 2, parity));
    ctx.ecx = decomp::at<uint32_t>(d, 0x154), ctx.edx = d;
    ctx.esp += 4 + 4;
}
namespace decomp {

// a movie file read finished (`file` the reader: +0x40 its state, +0x44 whether to copy, +0x14 the buffer (its +0x10
// the data), +0x18 the buffer's file offset, +0x28 the read's offset, +0x34 the copy's destination, +0x38 its room,
// +0x1c the bytes read): a read pending (1) is failed (5) on an error, else done (2) with its bytes, copied first
// when asked (as many as were read past the buffer's start, at most the room); a cancel pending (3) is cancelled
// (4). Returns what the game leaves in ecx and edx
void MovieFile_ReadDone(uint32_t file, uint32_t bytes, uint32_t error, uint32_t& ecx, uint32_t& edx) {
    const uint32_t state = at<uint32_t>(file, 0x40);
    if (state == 1) {
        if (error) {
            ecx = error;
            at<uint32_t>(file, 0x40) = 5;
            return;
        }
        if (!at<uint32_t>(file, 0x44)) {
            ecx = bytes;
            at<uint32_t>(file, 0x1C) = bytes;
            at<uint32_t>(file, 0x40) = 2;
            return;
        }
        const uint32_t skip = at<uint32_t>(file, 0x28) - at<uint32_t>(file, 0x18);
        uint32_t count = bytes - skip;
        if (count > at<uint32_t>(file, 0x38)) count = at<uint32_t>(file, 0x38);
        const uint32_t src = at<uint32_t>(at<uint32_t>(file, 0x14), 0x10) + skip, dst = at<uint32_t>(file, 0x34);
        uint32_t i = 0;
        for (; i < (count & ~3u); i += 4) at<uint32_t>(dst, i) = at<uint32_t>(src, i);
        for (; i < count; i++) at<uint8_t>(dst, i) = at<uint8_t>(src, i);
        ecx = 0, edx = count;
        at<uint32_t>(file, 0x1C) = count;
        at<uint32_t>(file, 0x40) = 2;
        return;
    }
    ecx = state - 3;
    if (state == 3) at<uint32_t>(file, 0x40) = 4;
}
}  // namespace

// MovieFile_ReadDone (file, bytes, error; cdecl): eax the file
DECOMP_FUNC(000CB9B0) {
    using decomp::Arg;
    const uint32_t file = Arg(ctx, 0);
    decomp::MovieFile_ReadDone(file, Arg(ctx, 1), Arg(ctx, 2), ctx.ecx, ctx.edx);
    ctx.eax = file;
    decomp::ReturnCdecl(ctx);
}

// the movie file's read callback (error, bytes, unused; stdcall) for the movie's file (0x00920844)
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void MovieFile_ReadDone(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000CBB50 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 000CBB54 mov ecx, [esp+0x08]
    c.edx = R32(0x920844u);  // 000CBB58 mov edx, [0x00920844]
    Push(c, c.eax);  // 000CBB5E push eax
    Push(c, c.ecx);  // 000CBB5F push ecx
    Push(c, c.edx);  // 000CBB60 push edx
    CallAt(c, 0x000CB9B0, 0x000CBB66);  // 000CBB61 call 0x000CB9B0
    c.esp = c.esp + 0xCu;  // 000CBB66 add esp, 0x0C
    return Ret(c, 0xC);  // 000CBB69 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(000CBB50) { decomp::exact::MovieFile_ReadDone(ctx); }
namespace decomp {
namespace {

constexpr uint32_t kMcPut = 0x008C0208;  // the motion-compensation table that stores the prediction
constexpr uint32_t kMcAvg = 0x008C0228;  // the one that averages it in (a backward prediction after a forward one)

// the bit reader refilled: two more bytes, each xor 0xa6, put in below the bits held while bits are missing
void RefillBits(uint32_t d) {
    const int32_t missing = at<int32_t>(d, 0x150);
    if (missing <= 0) return;
    const uint32_t p = at<uint32_t>(d, 0x140);
    const uint32_t bits = ((uint32_t(at<uint8_t>(p, 0) ^ 0xA6) << 8) | uint32_t(at<uint8_t>(p, 1) ^ 0xA6)) << (missing & 31);
    at<uint32_t>(d, 0x140) = p + 2;
    at<uint32_t>(d, 0x14C) |= bits;
    at<int32_t>(d, 0x150) = missing - 16;
}

// the quantizer scale (the top five bits of `bits`) taken: +0x158 the intra quantizer words, +0x15c the non-intra
void SetQuantScale(uint32_t d, uint32_t bits) {
    const uint32_t tables = d + (bits >> 27) * 0x80;
    at<uint32_t>(d, 0x158) = tables + 0x160;
    at<uint32_t>(d, 0x15C) = tables + 0x1160;
}

// the DC predictors of the three components (+0x21ec, +0x21ee, +0x21f0) reset to 0x4000
void ResetDCPredictors(uint32_t d) {
    at<uint16_t>(d, 0x21F0) = 0x4000;
    at<uint16_t>(d, 0x21EE) = 0x4000;
    at<uint16_t>(d, 0x21EC) = 0x4000;
}

// the motion vectors of both directions (the forward motion +0x2168's, the backward +0x21a0's, each at +0x20..+0x2c)
// cleared
void ClearMotionVectors(uint32_t d) {
    at<uint32_t>(d, 0x218C) = 0;
    at<uint32_t>(d, 0x2188) = 0;
    at<uint32_t>(d, 0x2194) = 0;
    at<uint32_t>(d, 0x2190) = 0;
    at<uint32_t>(d, 0x21C4) = 0;
    at<uint32_t>(d, 0x21C0) = 0;
    at<uint32_t>(d, 0x21CC) = 0;
    at<uint32_t>(d, 0x21C8) = 0;
}

// the next macroblock across (+0x21f4 the x, 16 more): at the picture's width (+0x4) the row's end, x back to 0, or,
// on the last row (the y +0x2218 at the limit +0x220c), the picture's end. Returns whether the picture ended
bool NextMacroblock(uint32_t d) {
    const uint32_t x = at<uint32_t>(d, 0x21F4) + 0x10;
    at<uint32_t>(d, 0x21F4) = x;
    if (x != at<uint32_t>(d, 0x4)) return false;
    if (at<int32_t>(d, 0x2218) >= at<int32_t>(d, 0x220C)) return true;
    at<uint32_t>(d, 0x21F4) = 0;
    return false;
}

// a macroblock's prediction in one direction (`motion`, the forward or backward motion) by its motion type: 0 no
// motion, 1 field, 2 frame, 3 dual prime, 4 the last vectors; the frame, field and dual-prime predictions get the
// motion and the table in two stack slots, as the game passes them
void PredictMotion(uint32_t d, uint32_t kind, uint32_t motion, uint32_t table) {
    switch (kind) {
    case 0: MovieVid_PredictZeroMotion(d, motion, table); break;
    case 1: { GuestArray<uint32_t, 2> slot({motion, table}); MovieVid_PredictFieldMotion(d, slot.addr(), table); break; }
    case 2: { GuestArray<uint32_t, 2> slot({motion, table}); MovieVid_PredictFrameMotion(d, slot.addr(), table); break; }
    case 3: { GuestArray<uint32_t, 2> slot({motion, table}); MovieVid_PredictDualPrime(d, slot.addr()); break; }
    case 4: MovieVid_PredictLastMotion(d, motion, table); break;
    }
}

// a non-intra block's coefficients read (the non-intra quantizer words +0x15c) and added into the frame at `dst`
void AddCodedBlock(uint32_t d, uint32_t dst, uint32_t stride) {
    uint32_t parity = 0;
    const int32_t count = MovieVid_ReadCoeffs(d, at<uint32_t>(d, 0x15C), kNonIntra, 2, parity);
    uint64_t mm[4];
    for (int i = 0; i < 4; i++) mm[i] = t_ctx->mm[i];
    int32_t dc = 0;
    MovieVid_IdctAddBlock(uint32_t(count), at<uint32_t>(d, 0x154), dst, stride, mm, dc);
    for (int i = 0; i < 4; i++) t_ctx->mm[i] = mm[i];
}

// a macroblock address increment from the bit reader (MPEG-2 table B.1, by the top bits in 0x007cf280 and
// 0x007cf290; each escape 33 more): the slice's first (`shift` 26, `skip` 1) has its first bit outside the tables,
// so they are read one bit lower and the entry's length is one more; a later one `shift` 27, `skip` 0. Returns false
// on a code that is not one; `inc` the increment
bool ReadAddressIncrement(uint32_t d, uint32_t shift, uint32_t skip, uint32_t& inc) {
    const uint32_t short_from = 0x08000000u << (shift - 26), long_from = 0x01800000u << (shift - 26);
    const uint32_t escape_mask = 0xFFF00000u << (shift - 26), escape = 0x00800000u << (shift - 26);
    uint32_t entry;
    for (;;) {
        const uint32_t buf = at<uint32_t>(d, 0x14C);
        if (buf >= short_from) {
            entry = 0x007CF280 + (buf >> shift) * 2;
            break;
        }
        if (buf >= long_from) {
            entry = 0x007CF290 + (buf >> (shift - 6)) * 2;
            break;
        }
        if ((buf & escape_mask) != escape) return false;
        inc += 33;
        at<int32_t>(d, 0x150) += 11;
        at<uint32_t>(d, 0x14C) = buf << 11;
        RefillBits(d);
    }
    const uint32_t length = at<uint8_t>(entry, 1) + skip;
    at<uint32_t>(d, 0x14C) <<= length & 31;
    at<uint32_t>(d, 0x150) += length;
    inc += at<uint8_t>(entry, 0);
    return true;
}
}  // namespace

// MovieVid_DecodeMacroblocks: a slice of the decoder's (ecx) picture: its first four bytes (+0x140, xor 0xa6) read
// into the bit reader, the DC predictors reset, the quantizer scale taken, the vectors
// cleared and the extra slice information skipped; the first macroblock address increment places it (+0x21f4 x,
// +0x2218 y, a row down per width +0x4). Then each macroblock: its type (MovieVid_ReadMacroblockType; 0x10 a new
// quantizer scale); intra (1) the vectors cleared and its six blocks decoded (MovieVid_DecodeIntraBlock: four luma
// in 8 by 8, by rows of the field (0x20) or of the frame, two chroma); otherwise its forward (8) and backward (4)
// predictions by the motion type (bits 6 and 7), the coded blocks (2) by their pattern added in, and the DC
// predictors reset. After each, the next across; the address increment's skipped macroblocks predicted as the last
// one (P pictures +0x2164 == 2 with no motion, others by the last vectors and directions). Returns 1 for a slice
// that does not start in the picture or whose first increment is not a code; 0 at the picture's end (+0x2230 set) or
// at a later increment that is not a code (the slice's end)
uint32_t MovieVid_DecodeMacroblocks(uint32_t d) {
    // the slice's start: the first 32 bits, the quantizer scale and the extra information's flags and bytes
    const uint32_t p = at<uint32_t>(d, 0x140);
    uint32_t bits = (uint32_t(at<uint8_t>(p, 0)) << 24) | (uint32_t(at<uint8_t>(p, 1)) << 16) |
                    (uint32_t(at<uint8_t>(p, 2)) << 8) | uint32_t(at<uint8_t>(p, 3));
    at<uint32_t>(d, 0x140) = p + 4;
    at<uint32_t>(d, 0x14C) = bits;
    ResetDCPredictors(d);
    bits ^= 0xA6A6A6A6u;
    ClearMotionVectors(d);
    at<uint32_t>(d, 0x14C) = bits << 5;
    at<int32_t>(d, 0x150) = -11;
    SetQuantScale(d, bits);
    while (int32_t(at<uint32_t>(d, 0x14C)) < 0) {
        at<int32_t>(d, 0x150) += 9;
        at<uint32_t>(d, 0x14C) <<= 9;
        RefillBits(d);
    }

    uint32_t inc = 0;
    if (!ReadAddressIncrement(d, 26, 1, inc)) return 1;
    at<uint32_t>(d, 0x21F4) = inc << 4;
    const uint32_t width = at<uint32_t>(d, 0x4);
    while (int32_t(at<uint32_t>(d, 0x21F4) - width) >= 0) {
        at<uint32_t>(d, 0x21F4) -= width;
        at<uint32_t>(d, 0x2218) += 0x10;
    }
    if (at<int32_t>(d, 0x2218) > at<int32_t>(d, 0x220C)) return 1;

    for (;;) {
        RefillBits(d);
        const uint32_t type = MovieVid_ReadMacroblockType(d);
        if (type & 0x10) {
            const uint32_t q = at<uint32_t>(d, 0x14C);
            at<uint32_t>(d, 0x14C) = q << 5;
            at<int32_t>(d, 0x150) += 5;
            SetQuantScale(d, q);
        }
        // the luma blocks' stride and the lower two's offset: by field rows (0x20) or by frame rows
        uint32_t stride = 0, down = 0;
        auto luma_rows = [&] {
            const uint32_t row = at<uint32_t>(d, 0x21F8);
            stride = type & 0x20 ? row * 2 : row;
            down = type & 0x20 ? row : row * 8;
        };
        if (type & 1) {
            ClearMotionVectors(d);
            luma_rows();
            const uint32_t x = at<uint32_t>(d, 0x21F4);
            const uint32_t dst = at<uint32_t>(d, 0x221C) + x;
            MovieVid_DecodeIntraBlock(d, 0, dst, stride);
            MovieVid_DecodeIntraBlock(d, 0, dst + 8, stride);
            MovieVid_DecodeIntraBlock(d, 0, dst + down, stride);
            MovieVid_DecodeIntraBlock(d, 0, dst + down + 8, stride);
            const uint32_t hx = uint32_t(int32_t(x) >> 1);
            MovieVid_DecodeIntraBlock(d, 1, at<uint32_t>(d, 0x2220) + hx, at<uint32_t>(d, 0x21FC));
            MovieVid_DecodeIntraBlock(d, 2, at<uint32_t>(d, 0x2224) + hx, at<uint32_t>(d, 0x21FC));
        } else {
            const uint32_t kind = uint32_t(int32_t(type) >> 6);
            if (kind <= 4) {
                if (type & 8) PredictMotion(d, kind, d + 0x2168, kMcPut);
                if (type & 4) PredictMotion(d, kind, d + 0x21A0, type & 8 ? kMcAvg : kMcPut);
            }
            if (type & 2) {
                luma_rows();
                uint32_t length = 0;
                const uint32_t pattern = MovieVid_ReadCodedBlockPattern(d, length);
                const uint32_t x = at<uint32_t>(d, 0x21F4);
                const uint32_t dst = at<uint32_t>(d, 0x221C) + x;
                if (pattern & 1) AddCodedBlock(d, dst, stride);
                if (pattern & 2) AddCodedBlock(d, dst + 8, stride);
                if (pattern & 4) AddCodedBlock(d, dst + down, stride);
                if (pattern & 8) AddCodedBlock(d, dst + down + 8, stride);
                const uint32_t hx = uint32_t(int32_t(x) >> 1);
                if (pattern & 0x10) AddCodedBlock(d, at<uint32_t>(d, 0x2220) + hx, at<uint32_t>(d, 0x21FC));
                if (pattern & 0x20) AddCodedBlock(d, at<uint32_t>(d, 0x2224) + hx, at<uint32_t>(d, 0x21FC));
            }
            ResetDCPredictors(d);
        }
        if (NextMacroblock(d)) break;

        // the next address increment: above 1, the macroblocks between are skipped
        RefillBits(d);
        uint32_t skipped = 0;
        if (!ReadAddressIncrement(d, 27, 0, skipped)) return 0;
        if (skipped == 0) continue;
        ResetDCPredictors(d);
        bool end = false;
        if (at<uint32_t>(d, 0x2164) == 2) {
            do {
                MovieVid_PredictZeroMotion(d, d + 0x2168, kMcPut);
                end = NextMacroblock(d);
            } while (!end && --skipped);
        } else {
            do {
                if (type & 8) MovieVid_PredictLastMotion(d, d + 0x2168, kMcPut);
                if (type & 4) MovieVid_PredictLastMotion(d, d + 0x21A0, type & 8 ? kMcAvg : kMcPut);
                end = NextMacroblock(d);
            } while (!end && --skipped);
        }
        if (end) break;
    }
    at<uint32_t>(d, 0x2230) = 1;
    return 0;
}
}  // namespace

// MovieVid_DecodeMacroblocks (ecx the decoder): eax 0 at the picture's or the slice's end, 1 for a bad slice start
DECOMP_FUNC(000CD6E0) {
    ctx.eax = decomp::MovieVid_DecodeMacroblocks(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
