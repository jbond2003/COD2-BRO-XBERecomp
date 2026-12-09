// qcommon / unzip: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"

// ---- from unzip.cpp ----
// The game's copy of zlib's minizip (unzip.c: the zip reader under the file system), decompiled: the small helpers.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// The zip file (unz_s): +0x7C the file being read (file_in_zip_read_info_s: +0x18 the uncompressed bytes read).
namespace decomp {
namespace {

constexpr uint32_t UNZ_PARAMERROR = 0xFFFFFF9A;  // -102

// an ASCII letter in upper case (the game compares signed chars, so bytes from 0x80 stay as they are)
int8_t ToUpper(int8_t c) { return c >= 'a' && c <= 'z' ? int8_t(c - 0x20) : c; }
}  // namespace

// minizip's unztell: how far into the open file the reading is (the bytes given out so far); UNZ_PARAMERROR without a
// file or an open file in it
uint32_t unztell(uint32_t file) {
    if (file == 0) return UNZ_PARAMERROR;
    const uint32_t info = at<uint32_t>(file, 0x7C);
    if (info == 0) return UNZ_PARAMERROR;
    return at<uint32_t>(info, 0x18);
}

// minizip's strcmpcasenosensitive_internal: two names compared without case: -1, 0 or 1. The game's loop takes its
// characters from b (edx) against a (eax): 1 when a ends first, -1 when b ends first or its character is the smaller.
// ecx: b's last character in its low byte (upper case), edx: past it
struct StrcmpResult {
    uint32_t eax, cl, edx;
};
StrcmpResult strcmpcasenosensitive_internal(uint32_t a, uint32_t b) {
    for (;;) {
        const int8_t cb = ToUpper(at<int8_t>(b, 0));
        const int8_t ca = ToUpper(at<int8_t>(a, 0));
        b++, a++;
        if (cb == 0) return {ca != 0 ? 0xFFFFFFFFu : 0u, uint8_t(cb), b};
        if (ca == 0) return {1, uint8_t(cb), b};
        if (cb < ca) return {0xFFFFFFFFu, uint8_t(cb), b};
        if (cb > ca) return {1, uint8_t(cb), b};
    }
}
}  // namespace

// cdecl: file
DECOMP_FUNC(00057810) {
    ctx.eax = decomp::unztell(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the names in eax and edx
DECOMP_FUNC(00056B80) {
    const decomp::StrcmpResult r = decomp::strcmpcasenosensitive_internal(ctx.eax, ctx.edx);
    ctx.eax = r.eax, ctx.ecx = (ctx.ecx & ~0xFFu) | r.cl, ctx.edx = r.edx;
    decomp::ReturnCdecl(ctx);
}
