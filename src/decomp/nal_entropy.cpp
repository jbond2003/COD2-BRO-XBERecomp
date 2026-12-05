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
