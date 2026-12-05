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
