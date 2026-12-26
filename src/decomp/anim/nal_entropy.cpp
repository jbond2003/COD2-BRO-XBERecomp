// anim / nal_entropy: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#undef NAL_ENTROPY_RAW

// ---- from nal_entropy.cpp ----
// The NAL animation library's entropy decoding modes.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// the modes that read nothing (cdecl: reader, dst, stride, count): count zeros at dst, stride bytes apart. 0
uint32_t NAL_EntropyZeros(uint32_t dst, uint32_t stride, uint32_t count) {
    for (uint32_t n = count; n != 0; n--, dst += stride) at<uint32_t>(dst, 0) = 0;
    return 0;
}

// NAL_EntropyMode3D: raw 32-bit values (cdecl: reader, dst, stride, count), 0x80000000 standing for a run of 8 zeros.
// Returns the zeros of a run that did not fit (8 - the count left), else 0
uint32_t NAL_EntropyMode3D(uint32_t reader, uint32_t dst, uint32_t stride, uint32_t count) {
    const uint32_t ptr = at<uint32_t>(reader, 0);
    uint32_t esi = ptr & ~3u;
    const uint32_t shift = uint32_t(at<uint8_t>(reader, 4)) + (ptr & 3) * 8;
    uint32_t edi = at<uint32_t>(esi, 0);
    uint32_t next = at<uint32_t>(esi, 4);
    esi += 8;
    edi >>= shift & 31;
    uint32_t edx = 32 - shift;
    uint32_t result = 0;
    while (count != 0) {
        uint32_t v;
        if (edx == 32) {
            v = edi;
            edi = 0;
            edx = 0;
        } else {
            v = (next << (edx & 31)) | edi;
            edi = (next >> 1) >> ((31 - edx) & 31);
            next = at<uint32_t>(esi, 0);
            esi += 4;
        }
        if (v == 0x80000000u) {
            const uint32_t n = count >= 8 ? 8 : count;
            for (uint32_t k = n; k != 0; k--, dst += stride) at<uint32_t>(dst, 0) = 0;
            if (count < 8) {
                result = 8 - count;
                break;
            }
            count -= 8;
        } else {
            at<uint32_t>(dst, 0) = v;
            dst += stride;
            count--;
        }
    }
    at<uint8_t>(reader, 4) = uint8_t(-uint8_t(edx)) & 7;
    at<uint32_t>(reader, 0) = ((32 - edx) >> 3) + esi - 8;
    return result;
}

// the raw modes (cdecl: reader, dst, stride, count; `esp` the entry esp): `width`-bit values minus half their range,
// 0 standing for a run of `run` zeros. The dst argument slot is the game's cursor and the count slot a run's counter.
// Returns the zeros of a run that did not fit (run - the count left), else 0
uint32_t NAL_EntropyRawBits(uint32_t esp, uint32_t width, uint32_t run) {
    const uint32_t reader = at<uint32_t>(esp, 4), stride = at<uint32_t>(esp, 0x0C);
    uint32_t count = at<uint32_t>(esp, 0x10);
    const uint32_t mask = (1u << width) - 1, bias = 1u << (width - 1);
    const uint32_t ptr = at<uint32_t>(reader, 0);
    uint32_t esi = ptr & ~3u;
    const uint32_t shift = uint32_t(at<uint8_t>(reader, 4)) + (ptr & 3) * 8;
    uint32_t next = at<uint32_t>(esi, 4);
    uint32_t edi = at<uint32_t>(esi, 0);
    esi += 8;
    edi >>= shift & 31;
    uint32_t edx = 32 - shift;
    uint32_t result = 0;
    while (count != 0) {
        uint32_t v;
        if (edx >= width) {
            v = edi & mask;
            edi >>= width;
            edx -= width;
        } else {
            v = ((next << (edx & 31)) | edi) & mask;
            next >>= (width - edx) & 31;
            esi += 4;
            edi = next;
            next = at<uint32_t>(esi - 4, 0);
            edx += 32 - width;
        }
        if (v == 0) {
            const uint32_t n = count >= run ? run : count;
            at<uint32_t>(esp, 0x10) = n;
            do {
                const uint32_t d = at<uint32_t>(esp, 8);
                at<uint32_t>(d, 0) = 0;
                at<uint32_t>(esp, 8) = d + at<uint32_t>(esp, 0x0C);
                at<uint32_t>(esp, 0x10) = at<uint32_t>(esp, 0x10) - 1;
            } while (at<uint32_t>(esp, 0x10) != 0);
            if (count < run) {
                result = run - count;
                break;
            }
            count -= run;
        } else {
            const uint32_t d = at<uint32_t>(esp, 8);
            at<uint32_t>(d, 0) = v - bias;
            at<uint32_t>(esp, 8) = d + stride;
            count--;
        }
    }
    at<uint8_t>(reader, 4) = uint8_t(-uint8_t(edx)) & 7;
    at<uint32_t>(reader, 0) = ((32 - edx) >> 3) + esi - 8;
    return result;
}
namespace {

// the prefix-coded modes' bit reader: the current word's unread bits, the next word, the word pointer and the bits
// left in the current word, as the game keeps them
struct ModeBits {
    uint32_t cur, next, esi, left;
    explicit ModeBits(uint32_t reader) {
        const uint32_t ptr = at<uint32_t>(reader, 0);
        const uint32_t shift = uint32_t(at<uint8_t>(reader, 4)) + (ptr & 3) * 8;
        esi = ptr & ~3u;
        cur = at<uint32_t>(esi, 0) >> (shift & 31);
        next = at<uint32_t>(esi, 4);
        esi += 8;
        left = 32 - shift;
    }
    uint32_t Peek(uint32_t k) const { return (left >= k ? cur : (next << (left & 31)) | cur) & ((1u << k) - 1); }
    void Take(uint32_t n) {
        if (left >= n) {
            cur >>= n;
            left -= n;
        } else {
            cur = next >> ((n - left) & 31);
            next = at<uint32_t>(esi, 0);
            esi += 4;
            left += 32 - n;
        }
    }
    void Finish(uint32_t reader) const {
        at<uint8_t>(reader, 4) = uint8_t(-uint8_t(left)) & 7;
        at<uint32_t>(reader, 0) = ((32 - left) >> 3) + esi - 8;
    }
};

// one code: a value, or a run of zeros (run > 0), and the bits it takes
struct Code {
    int32_t value;
    uint32_t run, bits;
};
}  // namespace

// the prefix-coded modes (cdecl: reader, dst, stride, count; `esp` the entry esp): per code `decode(peek(k))` a
// value or a run of zeros. The game counts down in the reader's (`counter` 4) or the count's (0x10) argument slot
// (0: a register), left at the count still to do, and some keep dst in its slot. Returns the zeros of a run that did not fit, else 0
template <class D>
uint32_t NAL_EntropyPrefixMode(uint32_t esp, uint32_t k, uint32_t counter, bool dst_slot, D&& decode) {
    const uint32_t reader = at<uint32_t>(esp, 4), stride = at<uint32_t>(esp, 0x0C);
    uint32_t dst = at<uint32_t>(esp, 8), count = at<uint32_t>(esp, 0x10);
    const bool any = count != 0;
    ModeBits b(reader);
    uint32_t result = 0;
    while (count != 0) {
        const Code c = decode(b.Peek(k));
        b.Take(c.bits);
        if (c.run == 0) {
            at<int32_t>(dst, 0) = c.value;
            dst += stride;
            count--;
            continue;
        }
        const uint32_t n = count >= c.run ? c.run : count;
        for (uint32_t m = n; m != 0; m--, dst += stride) at<uint32_t>(dst, 0) = 0;
        if (count < c.run) {
            result = c.run - count;
            break;
        }
        count -= c.run;
    }
    if (any && counter) at<uint32_t>(esp, counter) = count;
    if (dst_slot) at<uint32_t>(esp, 8) = dst;
    b.Finish(reader);
    return result;
}
namespace {

// four SSE lanes, as the quaternion readers' movaps/shufps/mulps code keeps them
struct V4 {
    uint32_t u[4] = {0, 0, 0, 0};
    float f(int i) const { return std::bit_cast<float>(u[i]); }
    void set(int i, float v) { u[i] = std::bit_cast<uint32_t>(v); }
    static V4 Load(uint32_t addr) {
        V4 v;
        for (int i = 0; i < 4; i++) v.u[i] = at<uint32_t>(addr, uint32_t(i) * 4);
        return v;
    }
    static V4 Reg(int r) {
        V4 v;
        for (int i = 0; i < 4; i++) v.u[i] = t_ctx->xmm[r].u[i];
        return v;
    }
    void Store(uint32_t addr) const {
        for (int i = 0; i < 4; i++) at<uint32_t>(addr, uint32_t(i) * 4) = u[i];
    }
    void ToReg(int r) const {
        for (int i = 0; i < 4; i++) t_ctx->xmm[r].u[i] = u[i];
    }
};
V4 Shuf(const V4& d, const V4& s, uint32_t imm) {
    V4 r;
    r.u[0] = d.u[imm & 3];
    r.u[1] = d.u[(imm >> 2) & 3];
    r.u[2] = s.u[(imm >> 4) & 3];
    r.u[3] = s.u[(imm >> 6) & 3];
    return r;
}
V4 Splat(const V4& a, int i) { return Shuf(a, a, uint32_t(i) * 0x55); }
}  // namespace
}  // namespace

// NAL_EntropyMode1E: modes 0x1e, 0x1f, 0x3e and 0x3f, a copy of mode 0
DECOMP_FUNC(00093090) {
    ctx.eax = decomp::NAL_EntropyZeros(decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyMode3D: mode 0x3d
DECOMP_FUNC(00092F80) {
    ctx.eax = decomp::NAL_EntropyMode3D(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}
#define NAL_ENTROPY_RAW(addr, width, run)                                     \
    DECOMP_FUNC(addr) {                                                       \
        ctx.eax = decomp::NAL_EntropyRawBits(ctx.esp, width, run);            \
        decomp::ReturnCdecl(ctx);                                             \
    }
NAL_ENTROPY_RAW(0008FAF0, 2, 6)    // NAL_EntropyMode05
NAL_ENTROPY_RAW(00090300, 4, 4)    // NAL_EntropyMode0C
NAL_ENTROPY_RAW(00091E30, 5, 5)    // NAL_EntropyMode2F
NAL_ENTROPY_RAW(00092390, 6, 6)    // NAL_EntropyMode33
NAL_ENTROPY_RAW(000927A0, 7, 7)    // NAL_EntropyMode36
NAL_ENTROPY_RAW(000928C0, 8, 8)    // NAL_EntropyMode37
NAL_ENTROPY_RAW(000929E0, 9, 8)    // NAL_EntropyMode38
NAL_ENTROPY_RAW(00092B00, 10, 8)   // NAL_EntropyMode39
NAL_ENTROPY_RAW(00092C20, 11, 8)   // NAL_EntropyMode3A
NAL_ENTROPY_RAW(00092D40, 16, 8)   // NAL_EntropyMode3B
NAL_ENTROPY_RAW(00092E60, 24, 8)   // NAL_EntropyMode3C

DECOMP_FUNC(00092280) {  // NAL_EntropyMode32: two bits c != 0 c - 2; else five more bits, -17..-2 / +2..+17
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, true, [](uint32_t b) -> decomp::Code {
        if ((b & 3) != 0) return {int32_t(b & 3) - 2, 0, 2};
        const int32_t t = int32_t(b) >> 2;
        return {(t & 0x10) ? t - 14 : t - 17, 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00092660) {  // NAL_EntropyMode35: three bits c >= 3 c - 5; c = 2 then -3/+3; else five more bits, -35..-4 / +4..+35
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 8, 0x10, false, [](uint32_t b) -> decomp::Code {
        const int32_t c = int32_t(b & 7);
        if (c >= 3) return {c - 5, 0, 3};
        if ((b & 2) != 0) return {(b & 8) ? 3 : -3, 0, 4};
        const int32_t t = int32_t(b) >> 3;
        return {(b & 1) ? t + 4 : -4 - t, 0, 8};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00091F50) {  // NAL_EntropyMode30: 0 a run of 4; 01 a zero; 11 five more bits, -16..-1 / +1..+16
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return {0, 4, 1};
        if ((b & 2) == 0) return {0, 0, 2};
        const int32_t s = int32_t(b) >> 2;
        return {(s >> 4) + s - 0x10, 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000920D0) {  // NAL_EntropyMode31: 00 a run of 8; 10 a zero; 01 -1/+1; 11 five more bits, -17..-2 / +2..+17
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return (b & 2) ? decomp::Code{0, 0, 2} : decomp::Code{0, 8, 2};
        if ((b & 2) == 0) return {int32_t((b >> 1) & 2) - 1, 0, 3};
        const int32_t t = int32_t(b) >> 2;
        return {(t & 0x10) ? t - 14 : t - 17, 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000924B0) {  // NAL_EntropyMode34: 00 a run of 8; 10 a zero; 01 -1/+1; 11 six more bits, -33..-2 / +2..+33
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 8, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return (b & 2) ? decomp::Code{0, 0, 2} : decomp::Code{0, 8, 2};
        if ((b & 2) == 0) return {int32_t((b >> 1) & 2) - 1, 0, 3};
        const int32_t t = int32_t(b) >> 2;
        return {(t & 0x20) ? t - 30 : t - 33, 0, 8};
    });
    decomp::ReturnCdecl(ctx);
}
