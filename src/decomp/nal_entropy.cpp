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
