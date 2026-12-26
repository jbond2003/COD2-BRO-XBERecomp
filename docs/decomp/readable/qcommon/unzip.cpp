// Reference only, not compiled: the readable versions of functions of src/decomp/qcommon/unzip.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// an ASCII letter in upper case (the game compares signed chars, so bytes from 0x80 stay as they are)
int8_t ToUpper(int8_t c) { return c >= 'a' && c <= 'z' ? int8_t(c - 0x20) : c; }

// minizip's unztell: how far into the open file the reading is (the bytes given out so far); UNZ_PARAMERROR without a
// file or an open file in it
uint32_t unztell(uint32_t file) {
    if (file == 0) return UNZ_PARAMERROR;
    const uint32_t info = at<uint32_t>(file, 0x7C);
    if (info == 0) return UNZ_PARAMERROR;
    return at<uint32_t>(info, 0x18);
}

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
