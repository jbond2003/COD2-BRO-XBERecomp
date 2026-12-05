// The NAL animation library's entropy decoding modes.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

// the modes that read nothing (cdecl: reader, dst, stride, count): count zeros at dst, stride bytes apart. 0
uint32_t NAL_EntropyZeros(uint32_t dst, uint32_t stride, uint32_t count) {
    for (uint32_t n = count; n != 0; n--, dst += stride) at<uint32_t>(dst, 0) = 0;
    return 0;
}

// NAL_EntropyReader_Decode: count values (words, stride bytes apart) to dst: the reader's pending zero run (+6)
// first, the rest from its mode's decoder (+5, the table at 0x008bb4a0; cdecl: reader, dst, stride, count), which
// returns the new zero run. eax as the game leaves it
uint32_t NAL_EntropyReader_Decode(uint32_t reader, uint32_t dst, uint32_t stride, uint32_t count) {
    uint32_t rest = count, eax = dst;
    const uint32_t run = at<uint16_t>(reader, 6);
    if (run != 0) {
        uint32_t n = run;
        if (count < run) {
            n = count;
            rest = 0;
            at<uint16_t>(reader, 6) = uint16_t(run - count);
        } else {
            rest = count - run;
            at<uint16_t>(reader, 6) = 0;
        }
        for (uint32_t k = n & 0xFFFF; k != 0; k--, eax += stride) at<uint32_t>(eax, 0) = 0;
    }
    if (rest != 0) {
        const uint32_t decoder = title_global<uint32_t>(0x008BB4A0 + uint32_t(at<uint8_t>(reader, 5)) * 4);
        eax = Call(decoder, {reader, eax, stride, rest});
        at<uint16_t>(reader, 6) = uint16_t(eax);
    }
    return eax;
}

// NAL_EntropyMode01: one value per 2-bit code (cdecl: reader, dst, stride, count): a clear low bit is 0 (one bit
// read), else the code minus 2 (two bits read); bits come low first from the reader's words. The count and dst arg
// slots are the game's loop counters. Returns 0
uint32_t NAL_EntropyMode01(uint32_t esp) {
    const uint32_t reader = at<uint32_t>(esp, 4);
    const uint32_t ptr = at<uint32_t>(reader, 0);
    const uint32_t shift = uint32_t(at<uint8_t>(reader, 4)) + (ptr & 3) * 8;
    uint32_t esi = ptr & ~3u;
    uint32_t eax = at<uint32_t>(esi, 0) >> (shift & 31);
    esi += 4;
    uint32_t edx = 32 - shift;
    uint32_t edi = at<uint32_t>(esi, 0);
    esi += 4;
    const uint32_t count = at<uint32_t>(esp, 0x10);
    if (count != 0) {
        at<uint32_t>(esp, 4) = count;
        do {
            uint32_t ebx = edx >= 2 ? eax : (edi << (edx & 31)) | eax;
            ebx &= 3;
            if ((ebx & 1) == 0) {
                if (edx >= 1) {
                    eax >>= 1;
                    edx -= 1;
                } else {
                    eax = edi >> ((1 - edx) & 31);
                    edi = at<uint32_t>(esi, 0);
                    esi += 4;
                    edx += 0x1F;
                }
                at<uint32_t>(at<uint32_t>(esp, 8), 0) = 0;
            } else {
                if (edx >= 2) {
                    eax >>= 2;
                    edx -= 2;
                } else {
                    eax = edi >> ((2 - edx) & 31);
                    edi = at<uint32_t>(esi, 0);
                    esi += 4;
                    edx += 0x1E;
                }
                at<uint32_t>(at<uint32_t>(esp, 8), 0) = ebx - 2;
            }
            at<uint32_t>(esp, 8) = at<uint32_t>(esp, 8) + at<uint32_t>(esp, 0xC);
            at<uint32_t>(esp, 4) = at<uint32_t>(esp, 4) - 1;
        } while (at<uint32_t>(esp, 4) != 0);
    }
    at<uint8_t>(reader, 4) = uint8_t(-uint8_t(edx)) & 7;
    at<uint32_t>(reader, 0) = ((32 - edx) >> 3) + esi - 8;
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

// NAL_EntropyReader_DecodeFloats' header reader: the game's registers (cur edi, next esi, the word pointer ebp, the
// bits left in cur eax), each read as the game does it. Shifts are x86 shifts (count & 31)
struct HeaderBits {
    uint32_t cur, next, ptr, left;
    explicit HeaderBits(uint32_t reader) {
        const uint32_t p = at<uint32_t>(reader, 0);
        const uint32_t shift = uint32_t(at<uint8_t>(reader, 4)) + (p & 3) * 8;
        ptr = p & ~3u;
        cur = at<uint32_t>(ptr, 0) >> (shift & 31);
        next = at<uint32_t>(ptr, 4);
        ptr += 8;
        left = 32 - shift;
    }
    // n bits (n < 32)
    uint32_t Read(uint32_t n) {
        const uint32_t mask = (1u << n) - 1;
        if (left >= n) {
            const uint32_t v = cur & mask;
            cur >>= n;
            left -= n;
            return v;
        }
        const uint32_t v = ((next << (left & 31)) | cur) & mask;
        cur = next >> ((n - left) & 31);
        ptr += 4;
        next = at<uint32_t>(ptr - 4, 0);
        left += 32 - n;
        return v;
    }
    // 32 bits
    uint32_t Read32() {
        if (left == 32) {
            const uint32_t v = cur;
            cur = 0;
            left = 0;
            return v;
        }
        const uint32_t v = (next << (left & 31)) | cur;
        cur = (next >> 1) >> ((31 - left) & 31);
        ptr += 4;
        next = at<uint32_t>(ptr - 4, 0);
        return v;
    }
    // the last read, which only moves the pointer and the bits left
    void Skip(uint32_t n) {
        if (left >= n) left -= n;
        else ptr += 4, left += 32 - n;
    }
    uint32_t Peek(uint32_t n) const { return (left >= n ? cur : (next << (left & 31)) | cur) & ((1u << n) - 1); }
};

// NAL_EntropyReader_DecodeFloats (reader in ecx; stdcall: dst, stride, count, scale): count floats, stride bytes
// apart. A fresh reader (mode 0xff) reads its header: five bits of mode (+0x20 when the scale is negative, which is
// then negated in its slot), a base value (a flag bit, then 32 bits or 16 - 0x8000) kept at +8, and a delta to the
// second value at +0xc (with +0x20: the same form; else a 12-bit prefix code); the base is the first float and the
// second the next, or, for a count of 1, kept pending (mode | 0x80) for the next call. The rest are decoded as ints
// by NAL_EntropyReader_Decode and turned into second differences from +8 and +0xc, times the scale. The count slot
// counts what is left; eax as the game leaves it
uint32_t NAL_EntropyReader_DecodeFloats(uint32_t reader, uint32_t esp) {
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    uint32_t count = at<uint32_t>(esp, 0x0C);
    if (count == 0) return 0;
    const uint32_t dst = at<uint32_t>(esp, 4), stride = at<uint32_t>(esp, 8);
    uint32_t cur = dst;
    // the scale made positive in its slot; xmm1 the positive scale
    auto positive = [&]() {
        set(0, 0.0f);
        set(1, at<float>(esp, 0x10));
        if (x[0].f[0] > x[1].f[0]) {
            const float m = x[0].f[0] - x[1].f[0];
            x[0].f[0] = m;
            at<float>(esp, 0x10) = m;
            set(1, m);
            return true;
        }
        return false;
    };
    const uint8_t mode = at<uint8_t>(reader, 5);
    if ((mode & 0x80) == 0) {
        set(0, 0.0f);
        set(1, at<float>(esp, 0x10));
        if (x[0].f[0] > x[1].f[0]) {
            const float m = x[0].f[0] - x[1].f[0];
            x[0].f[0] = m;
            at<float>(esp, 0x10) = m;
        }
    } else if (mode != 0xFF) {
        positive();
        x[0].f[0] = float(int32_t(at<uint32_t>(reader, 0x0C)));
        const float v = x[0].f[0] * x[1].f[0];
        x[0].f[0] = v;
        at<float>(cur, 0) = v;
        at<uint8_t>(reader, 5) = mode & 0x7F;
        cur += stride;
        count--;
        at<uint32_t>(esp, 0x0C) = count;
        if (count == 0) return 0;
    } else {
        HeaderBits b(reader);
        uint8_t m = uint8_t(b.Read(5));
        at<uint8_t>(reader, 5) = m;
        set(0, 0.0f);
        set(1, at<float>(esp, 0x10));
        if (x[0].f[0] > x[1].f[0]) {
            m = uint8_t(m + 0x20);
            const float s = x[0].f[0] - x[1].f[0];
            x[0].f[0] = s;
            at<uint8_t>(reader, 5) = m;
            at<float>(esp, 0x10) = s;
            set(1, s);
        }
        uint32_t base;
        if (b.Read(1)) base = b.Read32();
        else base = b.Read(16) - 0x8000;
        at<uint32_t>(reader, 8) = base;
        uint32_t delta;
        if ((at<uint8_t>(reader, 5) & 0x20) != 0) {
            if (b.Read(1)) {
                if (b.left == 32) {
                    delta = b.cur;
                    b.left = 0;
                } else {
                    delta = (b.next << (b.left & 31)) | b.cur;
                    b.ptr += 4;
                }
            } else {
                delta = b.Peek(16) - 0x8000;
                b.Skip(16);
            }
        } else {
            const uint32_t c = b.Peek(12);
            if ((c & 0x1F) == 0) {
                const uint32_t sh = ((c >> 5) & 0x0F) + 0x11;
                int32_t t = int32_t(c) >> 9;
                if ((t & 4) == 0) t -= 7;
                delta = uint32_t(t) << (sh & 31);
                b.Skip(12);
            } else if ((c & 1) != 0) {
                const uint32_t sh = ((c >> 1) & 0x0F) + 1;
                int32_t t = int32_t((c >> 5) & 7);
                if ((t & 4) == 0) t -= 7;
                delta = uint32_t(t) << sh;
                b.Skip(8);
            } else {
                delta = ((c >> 1) & 0x0F) - 8;
                b.Skip(5);
            }
        }
        const uint32_t base2 = at<uint32_t>(reader, 8);
        at<uint32_t>(reader, 0x0C) = delta + base2;
        at<uint32_t>(reader, 0) = ((32 - b.left) >> 3) + b.ptr - 8;
        at<uint8_t>(reader, 4) = uint8_t(-uint8_t(b.left)) & 7;
        x[0].f[0] = float(int32_t(base2));
        const float v0 = x[0].f[0] * x[1].f[0];
        x[0].f[0] = v0;
        at<float>(cur, 0) = v0;
        if (count == 1) {
            const uint8_t pending = at<uint8_t>(reader, 5) | 0x80;
            at<uint8_t>(reader, 5) = pending;
            return pending;
        }
        x[0].f[0] = float(int32_t(at<uint32_t>(reader, 0x0C)));
        const float v1 = x[0].f[0] * x[1].f[0];
        x[0].f[0] = v1;
        cur += stride;
        at<float>(cur, 0) = v1;
        cur += stride;
        count -= 2;
        at<uint32_t>(esp, 0x0C) = count;
        if (count == 0) return 0;
    }
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = esp - 0x10;
    CallRegs(0x0007CEA0, {{&X86Context::ecx, reader}, {&X86Context::ebx, reader}, {&X86Context::esi, cur}, {&X86Context::edi, stride},
                          {&X86Context::eax, count}}, {cur, stride, count});
    t_ctx->esp = saved;
    uint32_t n = at<uint32_t>(esp, 0x0C), prev = at<uint32_t>(reader, 8), last = at<uint32_t>(reader, 0x0C), eax = 0;
    for (; n != 0; n--, cur += stride) {
        eax = last + last - prev + at<uint32_t>(cur, 0);
        x[0].f[0] = float(int32_t(eax));
        const float v = x[0].f[0] * at<float>(esp, 0x10);
        x[0].f[0] = v;
        at<float>(cur, 0) = v;
        prev = last;
        last = eax;
    }
    at<uint32_t>(reader, 8) = prev;
    at<uint32_t>(reader, 0x0C) = last;
    return eax;
}

// NAL_QuatReader_Init (reader in ecx; stdcall: frames, scale, data, bit offset; `esp` the entry esp): three 8-byte
// entropy readers at +0x10 (fresh: mode 0xff, no run), the first at the data and bit offset. Per reader a header:
// (the first two) a flag bit and 11 bits + 0x100 of stream length in bits; five bits of mode (+0x20 for a negative
// scale); a width index (2 bits, widths at 0x8bb490) and a sign-folded value, times |scale| and 0x83ec24, the
// quaternion component; then a delta at +0x28 (negative scale: the same form; else a 12-bit prefix code). The reader
// starts after its header; the next starts at the length (none: where frames - 2 values decoded through a scratch
// local end, the reader rewound). The quaternion (x, y, z, sqrt |1 - x^2 - y^2 - z^2| by rsqrtss and one Newton step)
// at +0, the first reader's mode | 0x80. The game's 16-byte aligned frame holds the components, lane 3 never
// written; xmm0..xmm4 as the game leaves them. Returns the reader
uint32_t NAL_QuatReader_Init(uint32_t r, uint32_t esp) {
    auto& x = t_ctx->xmm;
    const uint32_t frames = at<uint32_t>(esp, 4), data = at<uint32_t>(esp, 0x0C);
    const float scale = at<float>(esp, 8);
    const uint32_t aligned = (esp - 4) & ~0x0Fu;
    for (uint32_t k = 0; k < 3; k++) {
        at<uint8_t>(r, 0x15 + k * 8) = 0xFF;
        at<uint16_t>(r, 0x16 + k * 8) = 0;
    }
    at<uint32_t>(r, 0x10) = data;
    at<uint8_t>(r, 0x14) = at<uint8_t>(esp, 0x10);
    float v[3];
    for (uint32_t k = 0; k < 3; k++) {
        const uint32_t reader = r + 0x10 + k * 8, next = reader + 8;
        HeaderBits b(reader);
        uint32_t length = 0;
        if (k < 2 && b.Read(1)) length = b.Read(11) + 0x100;
        uint8_t mode = uint8_t(b.Read(5));
        at<uint8_t>(reader, 5) = mode;
        const bool negative = 0.0f > scale;
        float s = scale;
        if (negative) {
            mode = uint8_t(mode + 0x20);
            at<uint8_t>(reader, 5) = mode;
            s = 0.0f - scale;
        }
        const uint32_t width = title_global<uint32_t>(0x008BB490 + b.Read(2) * 4);
        const uint32_t raw = b.Read(width);
        const int32_t value = (raw & 1) ? -int32_t(raw >> 1) : int32_t(raw >> 1);
        const float m = s * g(0x0083EC24);
        x[3].f[0] = float(value);
        v[k] = m * x[3].f[0];
        uint32_t delta;
        if (negative) {
            const uint32_t w = title_global<uint32_t>(0x008BB490 + b.Read(2) * 4);
            const uint32_t d = b.Peek(w);
            b.Skip(w);
            delta = (d & 1) ? uint32_t(-int32_t(d >> 1)) : d >> 1;
        } else {
            const uint32_t c = b.Peek(12);
            if ((c & 0x1F) == 0) {
                const uint32_t sh = ((c >> 5) & 0x0F) + 9;
                int32_t t = int32_t(c) >> 9;
                if ((t & 4) == 0) t -= 7;
                delta = uint32_t(t) << sh;
                b.Skip(12);
            } else if ((c & 1) != 0) {
                const uint32_t sh = ((c >> 1) & 7) + 1;
                int32_t t = int32_t((c >> 4) & 7);
                if ((t & 4) == 0) t -= 7;
                delta = uint32_t(t) << sh;
                b.Skip(7);
            } else {
                delta = ((c >> 1) & 0x0F) - 8;
                b.Skip(5);
            }
        }
        at<uint32_t>(r, 0x28 + k * 4) = delta;
        const uint32_t start = ((32 - b.left) >> 3) + b.ptr - 8;
        const uint8_t bit = uint8_t(-uint8_t(b.left)) & 7;
        at<uint8_t>(reader, 4) = bit;
        at<uint32_t>(reader, 0) = start;
        if (length != 0) {
            uint32_t p = (length >> 3) + start;
            uint8_t o = uint8_t((length & 7) + bit);
            if (o >= 8) p++, o = uint8_t(o - 8);
            at<uint32_t>(next, 0) = p;
            at<uint8_t>(next, 4) = o;
        } else if (k < 2) {
            if (frames > 2) {
                const uint32_t saved = t_ctx->esp;
                t_ctx->esp = aligned - 0x50;
                CallRegs(0x0007CEA0, {{&X86Context::ecx, reader}, {&X86Context::eax, aligned - 0x24}, {&X86Context::ebx, next},
                                      {&X86Context::esi, reader}, {&X86Context::edi, start}, {&X86Context::ebp, esp - 4}},
                         {aligned - 0x24, 0, frames - 2});
                t_ctx->esp = saved;
            }
            const uint32_t p = at<uint32_t>(reader, 0);
            const uint8_t o = at<uint8_t>(reader, 4);
            at<uint32_t>(reader, 0) = start;
            at<uint8_t>(reader, 4) = bit;
            at<uint16_t>(reader, 6) = 0;
            at<uint32_t>(next, 0) = p;
            at<uint8_t>(next, 4) = o;
        }
    }
    // the components with the frame's lane 3
    const float V[3] = {v[0], v[1], v[2]};
    const float s0 = V[0] * V[0];
    const float s1 = V[1] * V[1];
    const float s2 = V[2] * V[2];
    const float sum = s0 + s1;
    const float sq = sum + s2;
    const float d = g(0x007C2190) - sq;
    const float a = std::bit_cast<float>(std::bit_cast<uint32_t>(d) & 0x7FFFFFFFu);
    float w = a;
    // the game's aligned locals: the components (lane 3 kept), then |1 - sum| and its square root's estimate
    const uint32_t lane3 = at<uint32_t>(aligned - 4, 0);
    for (uint32_t i = 0; i < 3; i++) at<float>(aligned - 0x10, i * 4) = V[i];
    auto local = [&](uint32_t at_, float lane0) {
        at<float>(at_, 0) = lane0;
        for (uint32_t i = 1; i < 4; i++) at<uint32_t>(at_, i * 4) = 0;
    };
    local(aligned - 0x20, a);
    if (!(a == 0.0f || a != a)) {
        // the game's sqrt by rsqrtss and one Newton step; the recompiled rsqrtss is exact, and so is this one
        const float rs = 1.0f / std::sqrt(a);
        local(aligned - 0x10, rs);
        const float ar = a * rs;
        const float arr = ar * rs;
        const float c = g(0x007C2140) - arr;
        const float m = c * ar;
        w = m * g(0x007C2150);
        for (int i = 0; i < 4; i++) x[3].f[i] = g(0x007C2150);
        x[4].f[0] = arr;
        x[4].u[1] = x[4].u[2] = x[4].u[3] = 0;
    } else {
        local(aligned - 0x30, a);
        local(aligned - 0x10, a);
        for (int i = 0; i < 4; i++) x[3].f[i] = s1;
    }
    for (int i = 0; i < 3; i++) x[2].f[i] = V[i];
    x[2].u[3] = lane3;
    x[1].f[0] = V[2], x[1].f[1] = V[0], x[1].f[2] = w, x[1].f[3] = w;
    x[0].f[0] = V[0], x[0].f[1] = V[1], x[0].f[2] = V[2], x[0].f[3] = w;
    for (uint32_t i = 0; i < 4; i++) at<float>(r, i * 4) = x[0].f[i];
    at<uint8_t>(r, 0x15) = at<uint8_t>(r, 0x15) | 0x80;
    return r;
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
V4 Add(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f(i) + b.f(i);
        r.set(i, x);
    }
    return r;
}
V4 Sub(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f(i) - b.f(i);
        r.set(i, x);
    }
    return r;
}
V4 Mul(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f(i) * b.f(i);
        r.set(i, x);
    }
    return r;
}
V4 Splat(const V4& a, int i) { return Shuf(a, a, uint32_t(i) * 0x55); }

V4 Andn(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) r.u[i] = ~a.u[i] & b.u[i];
    return r;
}
// the scalar ops (lane 0; the rest of the destination kept)
V4 AddS(V4 a, const V4& b) {
    const float x = a.f(0) + b.f(0);
    a.set(0, x);
    return a;
}
V4 SubS(V4 a, const V4& b) {
    const float x = a.f(0) - b.f(0);
    a.set(0, x);
    return a;
}
V4 MulS(V4 a, const V4& b) {
    const float x = a.f(0) * b.f(0);
    a.set(0, x);
    return a;
}
// rsqrtss: the recompiled one is exact 1 / sqrt, and so is this one
V4 RsqrtS(V4 a, const V4& b) {
    const float x = 1.0f / std::sqrt(b.f(0));
    a.set(0, x);
    return a;
}
V4 CvtS(V4 a, uint32_t v) {
    a.set(0, float(int32_t(v)));
    return a;
}
// ucomiss: equal or unordered
bool EqS(const V4& a, const V4& b) { return !(a.f(0) < b.f(0) || a.f(0) > b.f(0)); }

}  // namespace

// the quaternion readers' rotation by a delta, every register as the game leaves it: the ints d0, d1, d2 (through
// the 16-byte local `local` as x, y, z, x) times the scale broadcast in x2; w = sqrt |1 - x^2 - y^2 - z^2| by
// rsqrtss and one Newton step (0 or NaN kept as is) through the locals `andn`, `copy` and `est`; then the
// quaternion at `from` times (x, y, z, w) by the game's shuffles into x1, stored at `to`. `ta` and `tb` are the
// temporaries the game uses
void QuatRotate(V4* x, uint32_t from, uint32_t to, uint32_t d0, uint32_t d1, uint32_t d2, uint32_t local, uint32_t andn,
                uint32_t copy, uint32_t est, int ta, int tb) {
    x[0] = CvtS(x[0], d0);
    x[1] = CvtS(x[1], d2);
    at<uint32_t>(local, 0x0C) = x[0].u[0];
    at<uint32_t>(local, 0) = x[0].u[0];
    at<uint32_t>(local, 8) = x[1].u[0];
    x[1] = CvtS(x[1], d1);
    at<uint32_t>(local, 4) = x[1].u[0];
    x[1] = V4::Load(local);
    x[1] = Mul(x[1], x[2]);
    x[0] = Mul(x[1], x[1]);
    x[2] = Shuf(x[0], x[0], 0xAA);
    x[3] = Shuf(x[0], x[0], 0x55);
    x[0] = AddS(x[0], x[3]);
    x[0] = AddS(x[0], x[2]);
    x[2] = V4::Load(0x007C2190);
    x[2] = SubS(x[2], x[0]);
    x[0] = Andn(V4::Load(0x007C2100), x[2]);
    x[2] = V4::Load(0x007C2160);
    x[0].Store(andn);
    if (EqS(x[0], x[2])) {
        x[0].Store(copy);
    } else {
        x[3] = V4::Load(0x007C2150);
        x[0].Store(est);
        x[2] = RsqrtS(x[2], x[0]);
        at<uint32_t>(est, 0) = x[2].u[0];
        x[2] = V4::Load(est);
        x[0] = MulS(x[0], x[2]);
        x[ta] = MulS(x[0], x[2]);
        x[2] = V4::Load(0x007C2140);
        x[2] = SubS(x[2], x[ta]);
        x[2] = MulS(x[2], x[0]);
        x[0] = MulS(x[2], x[3]);
        x[0].Store(copy);
    }
    x[2] = Shuf(x[1], x[0], 0x02);
    x[0] = Shuf(x[1], x[1], 0x10);
    x[1] = V4::Load(from);
    x[0] = Shuf(x[0], x[2], 0x88);
    x[2] = Mul(x[0], x[1]);
    x[3] = Shuf(x[2], x[2], 0x4E);
    x[3] = Add(x[3], x[2]);
    x[2] = Shuf(x[0], x[0], 0xC9);
    x[2] = Mul(x[2], x[1]);
    x[ta] = x[2];
    x[2] = Shuf(x[1], x[1], 0xC9);
    x[tb] = Mul(x[0], x[2]);
    x[2] = Sub(x[tb], x[ta]);
    x[ta] = V4::Load(0x008375D0);
    x[tb] = Shuf(x[3], x[3], 0x11);
    x[tb] = Add(x[tb], x[3]);
    x[3] = Shuf(x[2], x[2], 0xC9);
    x[2] = Shuf(x[1], x[1], 0xFF);
    x[tb] = Mul(x[tb], x[ta]);
    x[ta] = Mul(x[0], x[2]);
    x[2] = Shuf(x[0], x[0], 0xFF);
    x[1] = Mul(x[1], x[2]);
    x[1] = Add(x[1], x[ta]);
    x[1] = Add(x[1], x[3]);
    x[1] = Sub(x[1], x[tb]);
    x[1].Store(to);
}

// NAL_QuatReader_DecodeFloatFrames (reader in ecx; stdcall: dst, stride, count, scale; `esp` the entry esp): count
// quaternions (4 floats) stride apart. The reader's pending frames first (mode bit 7: its quaternion as is; bit 6:
// rotated by its delta at +0x28 first; the mode + 0xc0 per frame); then its three entropy readers decode the frames'
// int deltas into dst itself (NAL_EntropyReader_Decode), each summed into +0x28..+0x30, made a unit quaternion
// (scaled by |scale|), multiplied with the running one and renormalized (rsqrtss and one Newton step), and stored.
// The game's 16-byte aligned locals and xmm0..xmm7 as it leaves them; eax as the game leaves it
uint32_t NAL_QuatReader_DecodeFloatFrames(uint32_t q, uint32_t esp, uint32_t eax) {
    V4 x[8];
    for (int i = 0; i < 8; i++) x[i] = V4::Reg(i);
    const uint32_t L = ((esp - 4) & ~0x0Fu) - 0x80;  // the game's esp after its pushes
    uint32_t dst = at<uint32_t>(esp, 4);
    const uint32_t stride = at<uint32_t>(esp, 8);
    uint32_t count = at<uint32_t>(esp, 0x0C);
    if (count == 0) return eax;
    auto out = [&] {
        for (int i = 0; i < 8; i++) x[i].ToReg(i);
    };
    x[0] = V4{};
    x[4] = V4{};
    x[4].u[0] = at<uint32_t>(esp, 0x10);
    if (x[0].f(0) > x[4].f(0)) {
        x[0] = SubS(x[0], x[4]);
        x[4] = x[0];
    }
    x[4] = Shuf(x[4], x[4], 0);
    x[4].Store(L + 0x60);
    if ((at<uint8_t>(q, 0x15) & 0xC0) != 0) {
        for (;;) {
            if ((at<uint8_t>(q, 0x15) & 0x40) != 0) {
                x[1] = Shuf(x[4], x[4], 0);
                x[2] = x[1];
                QuatRotate(x, q, q, at<uint32_t>(q, 0x28), at<uint32_t>(q, 0x2C), at<uint32_t>(q, 0x30), L + 0x30, L + 0x40,
                           L + 0x20, L + 0x50, 5, 6);
            }
            for (uint32_t i = 0; i < 4; i++) at<uint32_t>(dst, i * 4) = at<uint32_t>(q, i * 4);
            eax = at<uint32_t>(q, 8);
            const uint8_t mode = uint8_t(at<uint8_t>(q, 0x15) + 0xC0);
            dst += stride;
            eax = (eax & ~0xFFu) | 0xC0;
            count--;
            at<uint8_t>(q, 0x15) = mode;
            if (count == 0) {
                out();
                return eax;
            }
            if ((mode & 0xC0) == 0) break;
        }
    }
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = L;
    for (uint32_t k = 0; k < 3; k++)
        CallRegs(0x0007CEA0, {{&X86Context::ecx, q + 0x10 + k * 8}, {&X86Context::ebx, count}, {&X86Context::esi, q},
                              {&X86Context::edi, dst}, {&X86Context::ebp, esp - 4}}, {dst + k * 4, stride, count});
    t_ctx->esp = saved;
    uint32_t a1 = at<uint32_t>(q, 0x2C), a2 = at<uint32_t>(q, 0x30);
    x[2] = V4::Load(L + 0x60);
    uint32_t a0 = at<uint32_t>(q, 0x28);
    at<uint32_t>(L, 0x1C) = a1;
    at<uint32_t>(L, 0x14) = a2;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(L + 0x20, i * 4) = at<uint32_t>(q, i * 4);
    x[1] = V4::Load(L + 0x20);
    x[2] = Shuf(x[2], x[2], 0);
    x[2].Store(L + 0x70);
    at<uint32_t>(L, 0x18) = count;
    for (uint32_t n = count; n != 0; n--) {
        x[2] = V4::Load(L + 0x70);
        x[5] = V4::Load(0x007C2150);
        a0 += at<uint32_t>(dst, 0);
        a1 += at<uint32_t>(dst, 4);
        a2 += at<uint32_t>(dst, 8);
        x[3] = CvtS(x[3], a2);
        at<uint32_t>(L, 0x48) = x[3].u[0];
        x[0] = CvtS(x[0], a0);
        x[3] = CvtS(x[3], a1);
        at<uint32_t>(L, 0x44) = x[3].u[0];
        at<uint32_t>(L, 0x4C) = x[0].u[0];
        at<uint32_t>(L, 0x40) = x[0].u[0];
        x[0] = V4::Load(L + 0x40);
        x[0] = Mul(x[0], x[2]);
        x[2] = Mul(x[0], x[0]);
        x[3] = Shuf(x[2], x[2], 0xAA);
        x[4] = Shuf(x[2], x[2], 0x55);
        x[2] = AddS(x[2], x[4]);
        x[4] = V4::Load(0x007C2140);
        x[2] = AddS(x[2], x[3]);
        x[3] = V4::Load(0x007C2190);
        x[3] = SubS(x[3], x[2]);
        x[2] = Andn(V4::Load(0x007C2100), x[3]);
        x[3] = V4::Load(0x007C2160);
        at<uint32_t>(L, 0x14) = a2;
        x[2].Store(L + 0x50);
        if (EqS(x[2], x[3])) {
            x[2].Store(L + 0x30);
        } else {
            x[2].Store(L + 0x60);
            x[3] = RsqrtS(x[3], x[2]);
            at<uint32_t>(L, 0x60) = x[3].u[0];
            x[3] = V4::Load(L + 0x60);
            x[2] = MulS(x[2], x[3]);
            x[6] = MulS(x[2], x[3]);
            x[3] = SubS(x[4], x[6]);
            x[3] = MulS(x[3], x[2]);
            x[2] = MulS(x[3], x[5]);
            x[2].Store(L + 0x30);
        }
        x[3] = Shuf(x[0], x[2], 0x02);
        x[2] = Shuf(x[0], x[0], 0x10);
        x[0] = Shuf(x[2], x[3], 0x88);
        x[2] = Mul(x[0], x[1]);
        x[3] = Shuf(x[2], x[2], 0x4E);
        x[3] = Add(x[3], x[2]);
        x[2] = Shuf(x[0], x[0], 0xC9);
        x[2] = Mul(x[2], x[1]);
        x[6] = x[2];
        x[2] = Shuf(x[1], x[1], 0xC9);
        x[7] = Mul(x[0], x[2]);
        x[2] = Sub(x[7], x[6]);
        x[6] = V4::Load(0x008375D0);
        x[7] = Shuf(x[3], x[3], 0x11);
        x[7] = Add(x[7], x[3]);
        x[3] = Shuf(x[2], x[2], 0xC9);
        x[2] = Shuf(x[1], x[1], 0xFF);
        x[7] = Mul(x[7], x[6]);
        x[6] = Mul(x[0], x[2]);
        x[2] = Shuf(x[0], x[0], 0xFF);
        x[1] = Mul(x[1], x[2]);
        x[1] = Add(x[1], x[6]);
        x[0] = Add(x[1], x[3]);
        x[0] = Sub(x[0], x[7]);
        // renormalized
        x[1] = Mul(x[0], x[0]);
        x[2] = Shuf(x[1], x[1], 0x0E);
        x[1] = Add(x[1], x[2]);
        x[2] = Shuf(x[1], x[1], 0x01);
        x[1] = AddS(x[1], x[2]);
        x[1].Store(L + 0x60);
        x[2] = RsqrtS(x[2], x[1]);
        at<uint32_t>(L, 0x60) = x[2].u[0];
        x[2] = V4::Load(L + 0x60);
        x[3] = MulS(x[2], x[2]);
        x[3] = MulS(x[3], x[1]);
        x[4] = SubS(x[4], x[3]);
        x[4] = MulS(x[4], x[2]);
        x[1] = MulS(x[4], x[5]);
        x[2] = Shuf(x[1], x[1], 0);
        x[0] = Mul(x[0], x[2]);
        x[1] = x[0];
        x[1].Store(L + 0x20);
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(dst, i * 4) = x[1].u[i];
        dst += stride;
        at<uint32_t>(L, 0x18) = n - 1;
    }
    at<uint32_t>(q, 0x28) = a0;
    at<uint32_t>(q, 0x2C) = a1;
    at<uint32_t>(q, 0) = at<uint32_t>(L, 0x20);
    at<uint32_t>(q, 0x30) = at<uint32_t>(L, 0x14);
    at<uint32_t>(q, 4) = at<uint32_t>(L, 0x24);
    at<uint32_t>(q, 8) = at<uint32_t>(L, 0x28);
    at<uint32_t>(q, 0x0C) = at<uint32_t>(L, 0x2C);
    out();
    return at<uint32_t>(L, 0x24);
}

// where NAL_QuatReader_DecodeFrames / DecodeByteFrames keep things on their 16-byte aligned frames (offsets from the
// game's esp after its pushes): the frame size, the quaternion's converter and its bytes, and per part (the pending
// frames, the decoded ones) the converter's object and the rotation's locals
struct QuatFramesLayout {
    uint32_t frame, convert, bytes;
    uint32_t p_this, p_local, p_andn, p_copy, p_est;
    uint32_t this_, local, andn, copy, est, quat, bcast, a0, a1, a2;
};

// NAL_QuatReader_DecodeFrames / DecodeByteFrames (reader in ecx; stdcall: dst, stride, count, scale, buffer; `esp` the
// entry esp): count quaternions converted (Quat_ToShort4: 8 bytes, Quat_ToByte3: 3) to dst, stride apart (dst kept
// in its argument slot). The reader's pending frames first (as NAL_QuatReader_DecodeFloatFrames, its quaternion
// rotated in place); then its three entropy readers decode the frames' int deltas into the buffer (12 bytes a frame),
// each summed into +0x28..+0x30, made a unit quaternion (scaled by |scale|) and multiplied with the running one (not
// renormalized), which is converted. The game's locals and xmm0..xmm7 as it leaves them; eax as the game leaves it
uint32_t NAL_QuatReader_DecodeFixedFrames(uint32_t q, uint32_t esp, uint32_t eax, const QuatFramesLayout& f) {
    V4 x[8];
    for (int i = 0; i < 8; i++) x[i] = V4::Reg(i);
    const uint32_t L = ((esp - 4) & ~0x0Fu) - f.frame;  // the game's esp after its pushes
    const uint32_t stride = at<uint32_t>(esp, 8);
    uint32_t count = at<uint32_t>(esp, 0x0C);
    if (count == 0) return eax;
    auto out = [&] {
        for (int i = 0; i < 8; i++) x[i].ToReg(i);
    };
    // the converter at the game's esp, its result copied to dst and dst moved on in its slot
    auto convert = [&](uint32_t object, uint32_t quat) {
        out();
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = L;
        const uint32_t r = CallRegs(f.convert, {{&X86Context::ecx, object}, {&X86Context::esi, q}}, {quat});
        t_ctx->esp = saved;
        for (int i = 0; i < 8; i++) x[i] = V4::Reg(i);
        const uint32_t dst = at<uint32_t>(esp, 4);
        if (f.bytes == 8) {
            at<uint32_t>(dst, 0) = at<uint32_t>(r, 0);
            eax = at<uint32_t>(r, 4);
            at<uint32_t>(dst, 4) = eax;
        } else {
            at<uint16_t>(dst, 0) = at<uint16_t>(r, 0);
            eax = (r & ~0xFFu) | at<uint8_t>(r, 2);
            at<uint8_t>(dst, 2) = at<uint8_t>(r, 2);
        }
        at<uint32_t>(esp, 4) = dst + stride;
    };
    x[0] = V4{};
    x[1] = V4{};
    x[1].u[0] = at<uint32_t>(esp, 0x10);
    if (x[0].f(0) > x[1].f(0)) {
        x[0] = SubS(x[0], x[1]);
        x[1] = x[0];
    }
    x[1] = Shuf(x[1], x[1], 0);
    x[1].Store(L + 0x70);
    if ((at<uint8_t>(q, 0x15) & 0xC0) != 0) {
        for (bool first = true;; first = false) {
            if (!first) x[1] = V4::Load(L + 0x70);
            if ((at<uint8_t>(q, 0x15) & 0x40) != 0) {
                x[2] = Shuf(x[1], x[1], 0);
                QuatRotate(x, q, q, at<uint32_t>(q, 0x28), at<uint32_t>(q, 0x2C), at<uint32_t>(q, 0x30), L + f.p_local,
                           L + f.p_andn, L + f.p_copy, L + f.p_est, 4, 5);
            }
            convert(L + f.p_this, q);
            const uint8_t mode = uint8_t(at<uint8_t>(q, 0x15) + 0xC0);
            count--;
            at<uint8_t>(q, 0x15) = mode;
            if (count == 0) {
                out();
                return eax;
            }
            if ((mode & 0xC0) == 0) break;
        }
    }
    uint32_t buffer = at<uint32_t>(esp, 0x14);
    {
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = L;
        for (uint32_t k = 0; k < 3; k++)
            CallRegs(0x0007CEA0, {{&X86Context::ecx, q + 0x10 + k * 8}, {&X86Context::ebx, count}, {&X86Context::esi, q},
                                  {&X86Context::edi, buffer}, {&X86Context::ebp, esp - 4}}, {buffer + k * 4, 0x0C, count});
        t_ctx->esp = saved;
    }
    uint32_t a1 = at<uint32_t>(q, 0x2C), a2 = at<uint32_t>(q, 0x30);
    x[2] = V4::Load(L + 0x70);
    uint32_t a0 = at<uint32_t>(q, 0x28);
    at<uint32_t>(L, f.a1) = a1;
    at<uint32_t>(L, f.a2) = a2;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(L + f.quat, i * 4) = at<uint32_t>(q, i * 4);
    x[2] = Shuf(x[2], x[2], 0);
    x[2].Store(L + f.bcast);
    for (uint32_t n = count; n != 0; n--) {
        if (n != count) x[2] = V4::Load(L + f.bcast);
        a0 += at<uint32_t>(buffer, 0);
        a1 = at<uint32_t>(L, f.a1) + at<uint32_t>(buffer, 4);
        a2 = at<uint32_t>(L, f.a2) + at<uint32_t>(buffer, 8);
        buffer += 0x0C;
        at<uint32_t>(L, f.a0) = a0;
        at<uint32_t>(L, f.a1) = a1;
        at<uint32_t>(L, f.a2) = a2;
        QuatRotate(x, L + f.quat, L + f.quat, a0, a1, a2, L + f.local, L + f.andn, L + f.copy, L + f.est, 4, 5);
        convert(L + f.this_, L + f.quat);
    }
    at<uint32_t>(q, 0x28) = at<uint32_t>(L, f.a0);
    at<uint32_t>(q, 0) = at<uint32_t>(L, f.quat);
    at<uint32_t>(q, 0x2C) = at<uint32_t>(L, f.a1);
    at<uint32_t>(q, 0x30) = at<uint32_t>(L, f.a2);
    at<uint32_t>(q, 4) = at<uint32_t>(L, f.quat + 4);
    at<uint32_t>(q, 8) = at<uint32_t>(L, f.quat + 8);
    at<uint32_t>(q, 0x0C) = at<uint32_t>(L, f.quat + 0x0C);
    out();
    return at<uint32_t>(L, f.quat + 8);
}

}  // namespace decomp

// NAL_EntropyMode00: mode 0x00, only zeros
DECOMP_FUNC(0008F440) {
    ctx.eax = decomp::NAL_EntropyZeros(decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyMode1E: modes 0x1e, 0x1f, 0x3e and 0x3f, a copy of mode 0
DECOMP_FUNC(00093090) {
    ctx.eax = decomp::NAL_EntropyZeros(decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the reader in ecx, dst, stride and count popped by the callee
DECOMP_FUNC(0007CEA0) {
    ctx.eax = decomp::NAL_EntropyReader_Decode(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x0C;
}

// NAL_EntropyMode01: mode 0x01
DECOMP_FUNC(0008F460) {
    ctx.eax = decomp::NAL_EntropyMode01(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyMode3D: mode 0x3d
DECOMP_FUNC(00092F80) {
    ctx.eax = decomp::NAL_EntropyMode3D(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the raw modes: 2, 4, 5, ..., 11, 16 and 24-bit values (runs of 6, 4, 5, 6, 7 and then 8 zeros)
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
#undef NAL_ENTROPY_RAW

// the prefix-coded modes: their codes, low bit first
DECOMP_FUNC(0008F770) {  // NAL_EntropyMode03: 0 a run of 3; 01 a 0; x11 -1/+1
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 3, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return {0, 3, 1};
        if ((b & 2) == 0) return {0, 0, 2};
        return {int32_t(b >> 1) - 2, 0, 3};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0008F8F0) {  // NAL_EntropyMode04: 0 a run of 4; 01 a run of 2; 011 a 0; x111 -1/+1
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 4, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return {0, 4, 1};
        if ((b & 2) == 0) return {0, 2, 2};
        if ((b & 4) == 0) return {0, 0, 3};
        return {int32_t(b >> 2) - 2, 0, 4};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0008FC10) {  // NAL_EntropyMode06: 0 a 0; xx1 -2, -1, +1, +2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 3, 4, true, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return {0, 0, 1};
        const int32_t t = int32_t(b) >> 1;
        return {(t >> 1) + t - 2, 0, 3};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0008FD10) {  // NAL_EntropyMode07: two bits c != 0 c - 2; else three bits - 2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 3, 4, true, [](uint32_t b) -> decomp::Code {
        if ((b & 3) != 0) return {int32_t(b & 3) - 2, 0, 2};
        return {int32_t(b) - 2, 0, 3};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00090200) {  // NAL_EntropyMode0B: two bits c != 0 c - 2; else three more bits t, -5..-2 / +2..+5
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 5, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 3) != 0) return {int32_t(b & 3) - 2, 0, 2};
        const int32_t t = int32_t(b) >> 2;
        return {(t & 4) ? t - 2 : t - 5, 0, 5};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0008FDF0) {  // NAL_EntropyMode08: 0 a run of 4; 01 a run of 2; 011 a 0; xx111 -2, -1, +1, +2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 5, 0, true, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return {0, 4, 1};
        if ((b & 2) == 0) return {0, 2, 2};
        if ((b & 4) == 0) return {0, 0, 3};
        const int32_t t = int32_t(b) >> 3;
        return {(t >> 1) + t - 2, 0, 5};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00090420) {  // NAL_EntropyMode0D: three bits c >= 3 c - 5; c = 2 then -3/+3; else two more bits, -4..-7 / +4..+7
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 5, 0x10, false, [](uint32_t b) -> decomp::Code {
        const int32_t c = int32_t(b & 7);
        if (c >= 3) return {c - 5, 0, 3};
        if (c == 2) return {(b & 8) ? 3 : -3, 0, 4};
        const int32_t t = int32_t(b) >> 3;
        return {(b & 1) ? -4 - t : t + 4, 0, 5};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00090560) {  // NAL_EntropyMode0E: two bits c != 0 c - 2; 100 then -3, -2, +2, +3; else -7..-4 / +4..+7
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 6, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 3) != 0) return {int32_t(b & 3) - 2, 0, 2};
        if ((b & 4) == 0) {
            int32_t t = (int32_t(b) >> 3) & 3;
            if ((t & 2) == 0) t -= 3;
            return {t, 0, 5};
        }
        int32_t t = int32_t(b) >> 3;
        if ((t & 4) == 0) t -= 7;
        return {t, 0, 6};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00090690) {  // NAL_EntropyMode0F: 0000 a run of 4; xxx0 -3..+3; else -7..-4 / +4..+7, doubled by bit 1
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 5, 0, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) {
            if ((b & 0x0F) == 0) return {0, 4, 4};
            return {(int32_t(b & 0x0F) >> 1) - 4, 0, 4};
        }
        const uint32_t sh = (b >> 1) & 1;
        int32_t t = int32_t(b) >> 2;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 5};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00090800) {  // NAL_EntropyMode10: two bits c != 0 c - 2; 100 -3, -2, +2, +3; else -7..-4 / +4..+7, doubled by bit 3
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 3) != 0) return {int32_t(b & 3) - 2, 0, 2};
        if ((b & 4) == 0) {
            int32_t t = (int32_t(b) >> 3) & 3;
            if ((t & 2) == 0) t -= 3;
            return {t, 0, 5};
        }
        const uint32_t sh = (b >> 3) & 1;
        int32_t t = int32_t(b) >> 4;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00090940) {  // NAL_EntropyMode11: 00 a run of 8; 10 a 0; x01 -1/+1; xx011 -3, -2, +2, +3; else as mode 10
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return (b & 2) == 0 ? decomp::Code{0, 8, 2} : decomp::Code{0, 0, 2};
        if ((b & 2) == 0) return {int32_t((b >> 1) & 2) - 1, 0, 3};
        if ((b & 4) == 0) {
            int32_t t = (int32_t(b) >> 3) & 3;
            if ((t & 2) == 0) t -= 3;
            return {t, 0, 5};
        }
        const uint32_t sh = (b >> 3) & 1;
        int32_t t = int32_t(b) >> 4;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00090B40) {  // NAL_EntropyMode12: five bits, 0 a run of 5; else -4..+3, or -7..-4 / +4..+7 shifted by 0..2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 5, 0, false, [](uint32_t b) -> decomp::Code {
        if (b == 0) return {0, 5, 5};
        int32_t t = int32_t(b) >> 2;
        const uint32_t c = b & 3;
        if (c == 0) return {t - 4, 0, 5};
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << (c - 1)), 0, 5};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00090C70) {  // NAL_EntropyMode13: 0000 a run of 4; xxx0 -3..+3; else -7..-4 / +4..+7 shifted by 0..2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 6, 0x10, true, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) {
            if ((b & 0x0F) == 0) return {0, 4, 4};
            return {(int32_t(b & 0x0F) >> 1) - 4, 0, 4};
        }
        if ((b & 2) == 0) {
            int32_t t = (int32_t(b) >> 2) & 7;
            if ((t & 4) == 0) t -= 7;
            return {t, 0, 5};
        }
        const uint32_t sh = ((b >> 2) & 1) + 1;
        int32_t t = int32_t(b) >> 3;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 6};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00090E20) {  // NAL_EntropyMode14: three bits c >= 3 c - 5; c = 0 then -3/+3; else -7..-4 / +4..+7 shifted by 0..2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, true, [](uint32_t b) -> decomp::Code {
        const int32_t c = int32_t(b & 7);
        if (c >= 3) return {c - 5, 0, 3};
        if (c == 0) return {(b & 8) ? 3 : -3, 0, 4};
        uint32_t sh, bits;
        int32_t t;
        if (c == 1) {
            t = (int32_t(b) >> 3) & 7, sh = 0, bits = 6;
        } else {
            sh = ((b >> 3) & 1) + 1, t = int32_t(b) >> 4, bits = 7;
        }
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, bits};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00090FA0) {  // NAL_EntropyMode15: 00 a run of 8; 10 a 0; x01 -1/+1; xx0011 -3, -2, +2, +3; else shifted by 0..2
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return (b & 2) == 0 ? decomp::Code{0, 8, 2} : decomp::Code{0, 0, 2};
        if ((b & 2) == 0) return {int32_t((b >> 1) & 2) - 1, 0, 3};
        if ((b & 0x0C) == 0) {
            int32_t t = (int32_t(b) >> 4) & 3;
            if ((t & 2) == 0) t -= 3;
            return {t, 0, 6};
        }
        const uint32_t sh = ((b >> 2) & 3) - 1;
        int32_t t = int32_t(b) >> 4;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000911A0) {  // NAL_EntropyMode16: 0000 a run of 4; xxx0 -3..+3; else -7..-4 / +4..+7 shifted by 0..3
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 6, 0, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) {
            if ((b & 0x0F) == 0) return {0, 4, 4};
            return {(int32_t(b & 0x0F) >> 1) - 4, 0, 4};
        }
        const uint32_t sh = (b >> 1) & 3;
        int32_t t = int32_t(b) >> 3;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 6};
    });
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000914D0) {  // NAL_EntropyMode18: 00000 a run of 5; xxxx0 -7..+7; else -7..-4 / +4..+7 shifted by 1..4
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 6, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) {
            if ((b & 0x1F) == 0) return {0, 5, 5};
            return {(int32_t(b & 0x1F) >> 1) - 8, 0, 5};
        }
        const uint32_t sh = ((b >> 1) & 3) + 1;
        int32_t t = int32_t(b) >> 3;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 6};
    });
    decomp::ReturnCdecl(ctx);
}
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

DECOMP_FUNC(000917D0) {  // NAL_EntropyMode1A: bit 0 clear, five bits: 0 a run of 5, else -8..+7; set, a shift and three bits, -7..-4 / +4..+7
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 7, 0x10, false, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) {
            if ((b & 0x1F) == 0) return {0, 5, 5};
            return {(int32_t(b & 0x1F) >> 1) - 8, 0, 5};
        }
        const uint32_t sh = ((b >> 1) & 7) + 1;
        int32_t t = int32_t(b) >> 4;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, 7};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00091CC0) {  // NAL_EntropyMode1D: five bits c: 2 a zero; 0/1 two more bits, -4..-1 / +1..+4; else a shift c - 3 and three bits
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 8, 0x10, false, [](uint32_t b) -> decomp::Code {
        const uint32_t c = b & 0x1F;
        if (c == 2) return {0, 0, 5};
        if (c < 2) {
            const int32_t t = int32_t((b >> 5) & 3);
            return {(b & 1) ? t + 1 : -1 - t, 0, 7};
        }
        int32_t t = int32_t(b) >> 5;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << (c - 3)), 0, 8};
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

DECOMP_FUNC(00091640) {  // NAL_EntropyMode19: three bits c < 2, five bits: 0 a run of 5, else +-(0..3); else a shift c - 2 and three bits
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 6, 0x10, false, [](uint32_t b) -> decomp::Code {
        const uint32_t c = b & 7;
        if (c < 2) {
            const int32_t v = int32_t(b & 0x1F);
            if (v == 0) return {0, 5, 5};
            return {(v & 1) ? v >> 3 : -(v >> 3), 0, 5};
        }
        int32_t t = int32_t(b) >> 3;
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << (c - 2)), 0, 6};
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

DECOMP_FUNC(00091310) {  // NAL_EntropyMode17: 0 four more bits, 0 a run of 5, else -8..+7; 01 three bits shifted 1; 11 three bits shifted 2 or 3
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 6, 0x10, true, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) {
            if ((b & 0x1F) == 0) return {0, 5, 5};
            return {(int32_t(b & 0x1F) >> 1) - 8, 0, 5};
        }
        uint32_t sh = 1, bits = 5;
        int32_t t = int32_t((b >> 2) & 7);
        if ((b & 2) != 0) {
            sh = ((b >> 2) & 1) + 2;
            t = int32_t(b) >> 3;
            bits = 6;
        }
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, bits};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00091940) {  // NAL_EntropyMode1B: three bits c < 2 as mode 19; 2..6 three bits shifted c - 2; 7 a shift 5..12 and three bits
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 9, 0x10, true, [](uint32_t b) -> decomp::Code {
        const uint32_t c = b & 7;
        if (c < 2) {
            const int32_t v = int32_t(b & 0x1F);
            if (v == 0) return {0, 5, 5};
            return {(v & 1) ? v >> 3 : -(v >> 3), 0, 5};
        }
        uint32_t sh = c - 2, bits = 6;
        int32_t t = int32_t((b >> 3) & 7);
        if (c == 7) {
            sh = ((b >> 3) & 7) + 5;
            t = int32_t(b) >> 6;
            bits = 9;
        }
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, bits};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00091B00) {  // NAL_EntropyMode1C: as mode 1B, with a four-bit shift 5..20 after 7
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 10, 0x10, true, [](uint32_t b) -> decomp::Code {
        const uint32_t c = b & 7;
        if (c < 2) {
            const int32_t v = int32_t(b & 0x1F);
            if (v == 0) return {0, 5, 5};
            return {(v & 1) ? v >> 3 : -(v >> 3), 0, 5};
        }
        uint32_t sh = c - 2, bits = 6;
        int32_t t = int32_t((b >> 3) & 7);
        if (c == 7) {
            sh = ((b >> 3) & 0x0F) + 5;
            t = int32_t(b) >> 7;
            bits = 10;
        }
        if ((t & 4) == 0) t -= 7;
        return {int32_t(uint32_t(t) << sh), 0, bits};
    });
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0008F560) {  // NAL_EntropyMode02: 0 a run of 7; 01 a run of 2; 011 a zero; 111 then one bit, -1/+1
    ctx.eax = decomp::NAL_EntropyPrefixMode(ctx.esp, 4, 0, true, [](uint32_t b) -> decomp::Code {
        if ((b & 1) == 0) return {0, 7, 1};
        if ((b & 2) == 0) return {0, 2, 2};
        if ((b & 4) == 0) return {0, 0, 3};
        return {int32_t(b >> 2) - 2, 0, 4};
    });
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyReader_DecodeFloats: the reader in ecx; dst, stride, count and scale popped by the callee
DECOMP_FUNC(0007CB10) {
    ctx.eax = decomp::NAL_EntropyReader_DecodeFloats(ctx.ecx, ctx.esp);
    ctx.esp += 4 + 0x10;
}

// NAL_QuatReader_Init: the reader in ecx; frames, scale, data and bit offset popped by the callee
DECOMP_FUNC(000843C0) {
    ctx.eax = decomp::NAL_QuatReader_Init(ctx.ecx, ctx.esp);
    ctx.esp += 4 + 0x10;
}

// NAL_QuatReader_DecodeFloatFrames: the reader in ecx; dst, stride, count and scale popped by the callee
DECOMP_FUNC(00084970) {
    ctx.eax = decomp::NAL_QuatReader_DecodeFloatFrames(ctx.ecx, ctx.esp, ctx.eax);
    ctx.esp += 4 + 0x10;
}

// NAL_QuatReader_DecodeFrames: the reader in ecx; dst, stride, count, scale and buffer popped by the callee
DECOMP_FUNC(00086280) {
    static const decomp::QuatFramesLayout f = {0x90, 0x000866E0, 8, 0x18, 0x40, 0x50, 0x20, 0x60,
                                               0x20, 0x50, 0x60, 0x40, 0x70, 0x30, 0x80, 0x18, 0x10, 0x14};
    ctx.eax = decomp::NAL_QuatReader_DecodeFixedFrames(ctx.ecx, ctx.esp, ctx.eax, f);
    ctx.esp += 4 + 0x14;
}

// NAL_QuatReader_DecodeByteFrames: the reader in ecx; dst, stride, count, scale and buffer popped by the callee
DECOMP_FUNC(00085BA0) {
    static const decomp::QuatFramesLayout f = {0x80, 0x00086010, 3, 0x0D, 0x40, 0x50, 0x30, 0x60,
                                               0x0D, 0x50, 0x40, 0x30, 0x70, 0x20, 0x60, 0x1C, 0x10, 0x14};
    ctx.eax = decomp::NAL_QuatReader_DecodeFixedFrames(ctx.ecx, ctx.esp, ctx.eax, f);
    ctx.esp += 4 + 0x14;
}
