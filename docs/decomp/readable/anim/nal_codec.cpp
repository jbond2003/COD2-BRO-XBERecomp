// Reference only, not compiled: the readable versions of functions of src/decomp/anim/nal_codec.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// the strings (0x1c bytes) from first (eax) up to last (edi) each assigned from source (ebx); eax as the last
// assignment leaves it
uint32_t AnimStrings_FillFrom(uint32_t first, uint32_t last, uint32_t source) {
    uint32_t eax = first;
    for (uint32_t s = first; s != last; s += 0x1C)
        eax = CallRegs(0x00014CE0, {{&X86Context::ecx, s}, {&X86Context::esi, s}}, {source, 0, 0xFFFFFFFFu});
    return eax;
}

// copies the strings (0x1c bytes) of [first (ebx), last (eax)) backward to end at dest (ecx); the new start in eax
uint32_t AnimStrings_CopyBackward(uint32_t first, uint32_t last, uint32_t dest) {
    while (first != last) {
        last -= 0x1C;
        dest -= 0x1C;
        CallRegs(0x00014CE0, {{&X86Context::ecx, dest}, {&X86Context::esi, last}, {&X86Context::edi, dest}}, {last, 0, 0xFFFFFFFFu});
    }
    return dest;
}

// fixes up the stored offsets a loader (the argument: +0 the owner with its bit set at +0x54, +4 the block with
// its first bit +0x24 and count +0x28, +0xc the cursor) reaches: the cursor 4-aligned, then for each of the
// block's bits that is set the cursor follows its stored offset; eax ends at the block
uint32_t AnimLoader_SkipOffsets(uint32_t loader) {
    const uint32_t cursor = at<uint32_t>(loader, 0xC);
    at<uint32_t>(cursor, 0) = (at<uint32_t>(cursor, 0) + 3) & ~3u;
    uint32_t block = at<uint32_t>(loader, 4);
    for (int32_t i = 0; i < at<int32_t>(block, 0x28); i++) {
        const int32_t bit = at<int32_t>(block, 0x24) + i;
        const uint32_t word = at<uint32_t>(at<uint32_t>(at<uint32_t>(loader, 0), 0x54), uint32_t(bit / 32) * 4);
        if (word & (1u << (uint32_t(bit) & 0x1F))) {
            const uint32_t p = at<uint32_t>(cursor, 0);
            at<uint32_t>(cursor, 0) = at<uint32_t>(p, 0) + p;
        }
        block = at<uint32_t>(loader, 4);
    }
    return block;
}

// first in eax, last in edi, the source in ebx
DECOMP_FUNC(000232D0) {
    ctx.eax = decomp::AnimStrings_FillFrom(ctx.eax, ctx.edi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// first in ebx, last in eax, the destination's end in ecx; the new start in eax
DECOMP_FUNC(000232F0) {
    ctx.eax = decomp::AnimStrings_CopyBackward(ctx.ebx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the loader and three more arguments popped by the callee
DECOMP_FUNC(00022A00) {
    ctx.eax = decomp::AnimLoader_SkipOffsets(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 0x10;
}

// the loader and six more arguments popped by the callee
DECOMP_FUNC(00022A60) {
    ctx.eax = decomp::AnimLoader_SkipOffsets(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 0x1C;
}

// the iterator in esi, the set in eax
DECOMP_FUNC(00014730) {
    decomp::EntBits_IterBegin(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0001EE70) {
    decomp::HandleTable_Alloc(ctx, 0x00021480, 0x0001EE9A, 0x0001FA20, 0x0001EEC3, 0x44, 12);
    decomp::ReturnCdecl(ctx);
}

// the destination in eax, the source in edx
DECOMP_FUNC(00014CA0) {
    decomp::EntBits_Complement(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00022AC0) {
    decomp::NAL_CodNote_DecodeBlock(ctx);
    ctx.esp += 4 + 0x14;
}

// entered from 0x22ac0's fall through: edi, ebx and the three saved registers on the stack
DECOMP_FUNC(00022AD4) {
    decomp::CodNote_SkipChannels(ctx);
    ctx.esp += 4 + 0x14;
}

// NAL_PosOri_InitState: the state space of a position+orientation group: the cursor (second argument's slot)
// aligned to 16, then 0x20 per channel (the group's +0x28). The aligned cursor
uint32_t NAL_PosOri_InitState(uint32_t group, uint32_t slot) {
    const uint32_t aligned = (at<uint32_t>(slot, 0) + 0x0F) & ~0x0Fu;
    at<uint32_t>(slot, 0) = aligned;
    at<uint32_t>(slot, 0) = (at<uint32_t>(group, 0x28) << 5) + aligned;
    return aligned;
}

// NAL_Float4_AddTo: out (first argument) = in (second) + self (ecx), four floats
void NAL_Float4_AddTo(uint32_t self, uint32_t out, uint32_t in) {
    auto& x = t_ctx->xmm;
    for (int r = 0; r < 4; r++) {
        const uint32_t off = uint32_t(3 - r) * 4;
        x[r].f[0] = at<float>(in, off);
        ClearUpper(r);
        const float s = x[r].f[0] + at<float>(self, off);
        x[r].f[0] = s;
    }
    at<float>(out, 0x00) = x[3].f[0];
    at<float>(out, 0x04) = x[2].f[0];
    at<float>(out, 0x08) = x[1].f[0];
    at<float>(out, 0x0C) = x[0].f[0];
}

// NAL_SkipPrefixedStreams4: four length-prefixed byte streams skipped at the cursor (the argument's slot)
void NAL_SkipPrefixedStreams4(uint32_t slot) {
    for (int i = 0; i < 4; i++) {
        const uint32_t p = at<uint32_t>(slot, 0);
        at<uint32_t>(slot, 0) = p + at<uint8_t>(p, 0) + 1;
    }
}

// Quat_ToShort4: the quaternion (the argument, aligned) times [0x0083f258], truncated to four shorts at out (ecx)
void Quat_ToShort4(uint32_t out, uint32_t quat) {
    auto& x = t_ctx->xmm;
    const float scale = g(0x0083F258);
    for (int i = 0; i < 4; i++) x[0].f[i] = scale;
    for (int i = 0; i < 4; i++) {
        const float v = at<float>(quat, uint32_t(i) * 4) * x[0].f[i];
        x[1].f[i] = v;
    }
    for (int i = 0; i < 4; i++) at<uint16_t>(out, uint32_t(i) * 2) = uint16_t(sse_cvtt(x[1].f[i]));
}

// Short4_ToQuat: the four shorts (ecx) as floats times [0x007c2410] into out (the argument, unaligned)
void Short4_ToQuat(uint32_t shorts, uint32_t out) {
    auto& x = t_ctx->xmm;
    const float scale = g(0x007C2410);
    x[0].f[0] = scale;
    ClearUpper(0);
    for (int i = 0; i < 4; i++) x[1].f[i] = float(int32_t(int16_t(at<uint16_t>(shorts, uint32_t(i) * 2))));
    for (int i = 0; i < 4; i++) x[0].f[i] = scale;
    for (int i = 0; i < 4; i++) {
        const float v = x[1].f[i] * x[0].f[i];
        x[1].f[i] = v;
    }
    for (int i = 0; i < 4; i++) at<float>(out, uint32_t(i) * 4) = x[1].f[i];
}

// NAL_RleReader_ReadBytes: count (third argument) bytes from the RLE reader (ecx: {pointer, run left, value}; the
// stream {count, value} byte pairs) to dst (first), stride (second) apart. eax as the game leaves it
uint32_t NAL_RleReader_ReadBytes(uint32_t reader, uint32_t dst, uint32_t stride, uint32_t count) {
    uint32_t eax = count;
    for (uint32_t n = count; n != 0; n--, dst += stride) {
        if (at<uint8_t>(reader, 0x04) == 0) {
            const uint32_t p = at<uint32_t>(reader, 0);
            at<uint32_t>(reader, 0) = p + 1;
            at<uint8_t>(reader, 0x04) = at<uint8_t>(p, 0);
            at<uint8_t>(reader, 0x05) = at<uint8_t>(p + 1, 0);
            at<uint32_t>(reader, 0) = p + 2;
            eax = p + 2;
        }
        const uint8_t value = at<uint8_t>(reader, 0x05);
        eax = (eax & ~0xFFu) | value;
        at<uint8_t>(dst, 0) = value;
        at<uint8_t>(reader, 0x04) = uint8_t(at<uint8_t>(reader, 0x04) - 1);
    }
    return eax;
}

// NAL_Packed8_DequantizeFloat3 / NAL_Packed16_DequantizeFloat3: three signed bytes (or shorts) times the scale plus
// the bias (the parameters' +8 and +4) into out; xmm0-xmm7 as the game leaves them
void NAL_Packed8_DequantizeFloat3(uint32_t out, uint32_t bytes, uint32_t params, bool shorts) {
    auto& x = t_ctx->xmm;
    auto in = [&](uint32_t i) {
        return shorts ? int32_t(int16_t(at<uint16_t>(bytes, i * 2))) : int32_t(int8_t(at<uint8_t>(bytes, i)));
    };
    x[3].f[0] = at<float>(params, 8);
    ClearUpper(3);
    x[4].f[0] = at<float>(params, 4);
    ClearUpper(4);
    x[7].f[0] = float(in(0));
    x[1].f[0] = float(in(1));
    const float b2 = float(in(2));
    x[0] = x[3];
    x[0].f[0] = x[0].f[0] * x[7].f[0];
    x[0].f[0] = x[0].f[0] + x[4].f[0];
    x[5] = x[4];
    x[2].f[0] = b2;
    x[1].f[0] = x[1].f[0] * x[3].f[0];
    at<float>(out, 0) = x[0].f[0];
    x[1].f[0] = x[1].f[0] + x[5].f[0];
    x[6] = x[4];
    x[2].f[0] = x[2].f[0] * x[3].f[0];
    x[2].f[0] = x[2].f[0] + x[6].f[0];
    at<float>(out, 4) = x[1].f[0];
    at<float>(out, 8) = x[2].f[0];
}

// NAL_SignalCounter_SkipStatic: the context {anim, group, -, &count}: for each channel of the group (+0x28, from
// bit +0x24) whose bit is set in the anim's +0x54 bit table, the count up one. The group
uint32_t NAL_SignalCounter_SkipStatic(uint32_t context) {
    uint32_t group = at<uint32_t>(context, 0x04);
    const uint32_t count = at<uint32_t>(context, 0x0C);
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(group, 0x28)); i++) {
        const int32_t bit = int32_t(at<uint32_t>(group, 0x24) + i);
        const int32_t word = (bit + ((bit >> 31) & 0x1F)) >> 5;
        const uint32_t table = at<uint32_t>(at<uint32_t>(context, 0), 0x54);
        if (at<uint32_t>(table, uint32_t(word) * 4) & (1u << (uint32_t(bit) & 0x1F))) at<uint32_t>(count, 0) += 1;
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}

// Quat_ToByte3: the quaternion (the argument, aligned; negated through the sign mask [0x007c2100] when its w is
// below [0x0083eafc]) times [0x0083ed88], its x, y and z truncated to bytes at out (ecx)
void Quat_ToByte3(uint32_t out, uint32_t quat) {
    auto& x = t_ctx->xmm;
    uint32_t q[4];
    for (int i = 0; i < 4; i++) q[i] = at<uint32_t>(quat, uint32_t(i) * 4);
    x[0].f[0] = at<float>(quat, 0x0C);
    ClearUpper(0);
    if (!(x[0].f[0] >= g(0x0083EAFC))) {
        for (int i = 0; i < 4; i++) q[i] ^= title_global<uint32_t>(0x007C2100 + uint32_t(i) * 4);
    }
    const float scale = g(0x0083ED88);
    for (int i = 0; i < 4; i++) {
        x[0].f[i] = scale;
        const float v = std::bit_cast<float>(q[i]) * scale;
        x[1].f[i] = v;
    }
    for (int i = 0; i < 3; i++) at<uint8_t>(out, uint32_t(i)) = uint8_t(sse_cvtt(x[1].f[i]));
}

// NAL_EntropyReader_DecodeShorts: count (third argument) values decoded by the reader (ecx,
// NAL_EntropyReader_DecodeFloats into the floats at the seventh argument, with the fourth), each (value + bias) *
// scale (sixth, fifth) saturated to a short ([0x007c240c] and [0x0083f258]) at dst (first), stride (second) apart
uint32_t NAL_EntropyReader_DecodeShorts(uint32_t reader, uint32_t args) {
    auto& x = t_ctx->xmm;
    auto arg = [&](uint32_t i) { return at<uint32_t>(args, i * 4); };
    const uint32_t floats = arg(6), count = arg(2);
    uint32_t eax = CallRegs(0x0007CB10, {{&X86Context::ecx, reader}, {&X86Context::eax, floats}}, {floats, 4, count, arg(3)});
    if (count == 0) return eax;
    x[1].f[0] = at<float>(args, 0x14);
    ClearUpper(1);
    x[2].f[0] = at<float>(args, 0x10);
    ClearUpper(2);
    const uint32_t stride = arg(1);
    x[3].f[0] = g(0x007C240C);
    ClearUpper(3);
    x[4].f[0] = g(0x0083F258);
    ClearUpper(4);
    eax = arg(0);
    uint32_t src = floats;
    for (uint32_t n = count; n != 0; n--, src += 4, eax += stride) {
        x[0].f[0] = at<float>(src, 0);
        ClearUpper(0);
        const float s = x[0].f[0] + x[1].f[0];
        x[0].f[0] = s;
        const float m = x[0].f[0] * x[2].f[0];
        x[0].f[0] = m;
        if (x[3].f[0] > m) at<uint16_t>(eax, 0) = 0x8001;
        else if (m > x[4].f[0]) at<uint16_t>(eax, 0) = 0x7FFF;
        else at<uint16_t>(eax, 0) = uint16_t(sse_cvtt(m));
    }
    return eax;
}

// the channels of the context's group {anim, group, &stream A, &stream B} that the anim's bit table (+0x54, from
// bit +0x24 of the group) marks: each runs decode(channel A cursor) and stream A moves 12 bytes for every channel;
// the count (+0x28) read again each time. The channels gone through
template <typename Decode>
uint32_t ForMarkedChannels(uint32_t context, Decode decode) {
    int32_t i = 0;
    for (; i < int32_t(at<uint32_t>(at<uint32_t>(context, 4), 0x28)); i++) {
        const int32_t bit = int32_t(at<uint32_t>(at<uint32_t>(context, 4), 0x24) + uint32_t(i));
        const int32_t word = (bit + ((bit >> 31) & 31)) >> 5;  // the division by 32 rounding to zero
        if (at<uint32_t>(at<uint32_t>(at<uint32_t>(context, 0), 0x54), uint32_t(word) * 4) & (1u << (bit & 31))) decode();
        at<uint32_t>(at<uint32_t>(context, 8), 0) += 0x0C;
    }
    return uint32_t(i);
}

// a stream cursor in its slot aligned up to 4; the aligned cursor
uint32_t Align4(uint32_t slot) {
    at<uint32_t>(slot, 0) = (at<uint32_t>(slot, 0) + 3) & ~3u;
    return at<uint32_t>(slot, 0);
}

// NAL_Packed8EntropyFloat4_DecodeBlock: a block of the packed 8-bit entropy coded float4 channels of the context
// (first argument {anim, group, &stream A, &stream B}): stream B aligned to 4 is the block's base and moves 4, stream
// A aligned to 4 (its cursor before that kept); each marked channel decoded (0x00080590: the output (*second
// argument), the third to fifth arguments, the old A cursor, the base, the A and B cursors) and the output moved 4.
// The game's esp at the return address
uint32_t NAL_Packed8EntropyFloat4_DecodeBlock(uint32_t esp) {
    const uint32_t context = at<uint32_t>(esp, 4), out = at<uint32_t>(esp, 8);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    const uint32_t base = Align4(b);
    const uint32_t old_a = at<uint32_t>(a, 0);
    at<uint32_t>(b, 0) = base + 4;
    Align4(a);
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = esp - 0x1C;
    ForMarkedChannels(context, [&] {
        Call(0x00080590, {at<uint32_t>(out, 0), at<uint32_t>(esp, 0x0C), at<uint32_t>(esp, 0x10), at<uint32_t>(esp, 0x14), old_a,
                          base, at<uint32_t>(a, 0), at<uint32_t>(b, 0)});
        at<uint32_t>(out, 0) += 4;
    });
    t_ctx->esp = saved;
    return at<uint32_t>(context, 4);
}

// NAL_Packed16EntropyFloat3_DecodeFrames: the same for packed 16-bit entropy coded float3 channels, seven arguments:
// the outputs *second (aligned to 2, moved 6 a channel) and *third (aligned to 4, moved 0x30), the fourth to seventh
// passed on (0x0007ecd0); the second argument's slot keeps the base and the third's counts the channels
uint32_t NAL_Packed16EntropyFloat3_DecodeFrames(uint32_t esp) {
    const uint32_t context = at<uint32_t>(esp, 4), out = at<uint32_t>(esp, 8), frames = at<uint32_t>(esp, 0x0C);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    Align4(frames);
    at<uint32_t>(out, 0) = (at<uint32_t>(out, 0) + 1) & ~1u;
    const uint32_t base = Align4(b);
    const uint32_t old_a = at<uint32_t>(a, 0);
    at<uint32_t>(esp, 8) = base;
    at<uint32_t>(b, 0) = base + 4;
    Align4(a);
    at<uint32_t>(esp, 0x0C) = 0;  // the channel counter
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = esp - 0x18;
    at<uint32_t>(esp, 0x0C) = ForMarkedChannels(context, [&] {
        Call(0x0007ECD0, {at<uint32_t>(frames, 0), at<uint32_t>(out, 0), at<uint32_t>(esp, 0x10), at<uint32_t>(esp, 0x14),
                          at<uint32_t>(esp, 0x18), at<uint32_t>(esp, 0x1C), old_a, at<uint32_t>(esp, 8), at<uint32_t>(a, 0), at<uint32_t>(b, 0)});
        at<uint32_t>(frames, 0) += 0x30;
        at<uint32_t>(out, 0) += 6;
    });
    t_ctx->esp = saved;
    return at<uint32_t>(context, 4);
}

// rotation+translation (a quaternion and a vector, 0x20 bytes) operations of the game (QuatTrans_Inverse, _Concat, _Power), each writing out; out
uint32_t QtInverse(uint32_t src, uint32_t out) { return CallReg(&X86Context::ecx, src, 0x0008D730, {out}); }

uint32_t QtConcat(uint32_t out, uint32_t a, uint32_t b) { return Call(0x0001CAE0, {out, a, b}); }

uint32_t QtPower(uint32_t out, uint32_t src, uint32_t n) { return Call(0x0008D7E0, {out, src, n}); }

// NAL_Trajectory_AccumulateRoot (and its copy NAL_Trajectory_AccumulateRoot2): unless skipped (the eighth argument's
// byte), the root transform dst (first argument) becomes dst, times the loop transform (seventh) raised to wraps
// (third; its inverse for negative ones), times the inverse of current (second). Done in the game's 16-aligned frame
// (0x1c8 bytes, two saved registers; esp at the return address) with its temporaries where the game has them, and
// the words it leaves on the stack for a later call put there. eax as the game leaves it
uint32_t NAL_Trajectory_AccumulateRoot(uint32_t esp, uint32_t eax) {
    if (at<uint8_t>(esp, 0x20) != 0) return (eax & 0xFFFFFF00u) | at<uint8_t>(esp, 0x20);
    const uint32_t dst = at<uint32_t>(esp, 4), current = at<uint32_t>(esp, 8), loop = at<uint32_t>(esp, 0x1C);
    const int32_t wraps = at<int32_t>(esp, 0x0C);
    const uint32_t f = ((esp - 4) & ~15u) - 0x1C8 - 8;  // esp after the two pushes
    EspScope s;
    s.Set(f);
    uint32_t result;
    if (wraps == 0) {
        const uint32_t inv = QtInverse(current, f + 0x170);
        result = QtConcat(f + 0x1B0, dst, inv);
    } else if (wraps == 1) {
        const uint32_t inv = QtInverse(current, f + 0xB0);
        at<uint32_t>(f - 4, 0) = inv;
        s.Set(f - 4);
        const uint32_t moved = QtConcat(f + 0xF0, dst, loop);
        s.Set(f);
        result = QtConcat(f + 0x130, moved, inv);
    } else if (wraps > 0) {
        const uint32_t inv = QtInverse(current, f + 0x150);
        at<uint32_t>(f - 4, 0) = inv;
        s.Set(f - 4);
        const uint32_t power = QtPower(f + 0x50, loop, uint32_t(wraps));
        s.Set(f - 0x10);  // the power's arguments still on the stack
        const uint32_t moved = QtConcat(f + 0x110, dst, power);
        s.Set(f);
        result = QtConcat(f + 0x90, moved, inv);
    } else {
        const uint32_t inv = QtInverse(current, f + 0x190);
        at<uint32_t>(f - 4, 0) = inv;
        at<uint32_t>(f - 8, 0) = f + 0xD0;
        s.Set(f - 8);
        const uint32_t forward = QtPower(f + 0x10, loop, 0u - uint32_t(wraps));
        s.Set(f - 4);
        const uint32_t power = QtInverse(forward, f + 0xD0);
        const uint32_t moved = QtConcat(f + 0x30, dst, power);
        s.Set(f);
        result = QtConcat(f + 0x70, moved, inv);
    }
    for (uint32_t i = 0; i < 0x20; i += 4) at<uint32_t>(dst, i) = at<uint32_t>(result, i);
    return result;
}

// eight arguments (cdecl), eax as the caller left it
DECOMP_FUNC(0008D2D0) {
    ctx.eax = decomp::NAL_Trajectory_AccumulateRoot(ctx.esp, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the same code again
DECOMP_FUNC(0008D3F0) {
    ctx.eax = decomp::NAL_Trajectory_AccumulateRoot(ctx.esp, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// five arguments popped by the callee
DECOMP_FUNC(000804C0) {
    ctx.eax = decomp::NAL_Packed8EntropyFloat4_DecodeBlock(ctx.esp);
    ctx.esp += 0x18;
}

// seven arguments popped by the callee
DECOMP_FUNC(0007EBD0) {
    ctx.eax = decomp::NAL_Packed16EntropyFloat3_DecodeFrames(ctx.esp);
    ctx.esp += 0x20;
}

// type tag of the position+orientation class
DECOMP_FUNC(0007BE80) {
    ctx.eax = 0x00909824;
    decomp::ReturnCdecl(ctx);
}

// group and cursor slot popped by the callee
DECOMP_FUNC(00082920) {
    const uint32_t slot = decomp::Arg(ctx, 1);
    ctx.eax = decomp::NAL_PosOri_InitState(decomp::Arg(ctx, 0), slot);
    ctx.ecx = slot;
    ctx.edx = decomp::at<uint32_t>(slot, 0);
    ctx.esp += 4 + 8;
}

// self in ecx, out and in popped by the callee; out in eax
DECOMP_FUNC(00080BE0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::NAL_Float4_AddTo(ctx.ecx, out, decomp::Arg(ctx, 1));
    ctx.eax = out;
    ctx.esp += 4 + 8;
}

// NAL_Quat_Fixup: as NAL_Float3_Fixup, aligned to 16, 16 per channel
DECOMP_FUNC(00081C80) {
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x10);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 0x0C;
}

// NAL_PosOri_Fixup: as NAL_Float3_Fixup, aligned to 16, 0x20 per channel
DECOMP_FUNC(000829C0) {
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x20);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 0x0C;
}

// the cursor slot on the stack (cdecl); the slot in eax
DECOMP_FUNC(000809D0) {
    const uint32_t slot = decomp::Arg(ctx, 0);
    decomp::NAL_SkipPrefixedStreams4(slot);
    ctx.eax = slot;
    decomp::ReturnCdecl(ctx);
}

// out in ecx, the quaternion popped by the callee; out in eax
DECOMP_FUNC(000866E0) {
    const uint32_t out = ctx.ecx;
    decomp::Quat_ToShort4(out, decomp::Arg(ctx, 0));
    ctx.eax = out;
    ctx.esp += 4 + 4;
}

// NAL_Packed8Float1_SkipStatic: the context {-, group, &stream A} on the stack (cdecl): stream A aligned to 4, then
// 8 per channel ({bias, scale} records); &stream A in eax
DECOMP_FUNC(0007D650) {
    const uint32_t context = decomp::Arg(ctx, 0);
    ctx.eax = decomp::AlignAndStep(decomp::at<uint32_t>(context, 0x04), decomp::at<uint32_t>(context, 0x08), 4, 8);
    ctx.edx = context;
    decomp::ReturnCdecl(ctx);
}

// the shorts in ecx, out popped by the callee; out in eax
DECOMP_FUNC(000822B0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::Short4_ToQuat(ctx.ecx, out);
    ctx.eax = out;
    ctx.esp += 4 + 4;
}

// NAL_Int1_CopyState: the group, destination and source cursor slots on the stack (cdecl), one byte per channel;
// the byte count in eax
DECOMP_FUNC(0007C8E0) {
    ctx.eax = decomp::NAL_CopyChannelState(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 1, 1);
    decomp::ReturnCdecl(ctx);
}

// NAL_Float4_CopyChannels: as NAL_Int1_CopyState, cursors aligned to 4, 16 bytes per channel
DECOMP_FUNC(00080CB0) {
    ctx.eax = decomp::NAL_CopyChannelState(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 4, 0x10);
    decomp::ReturnCdecl(ctx);
}

// NAL_PosOri_CopyState: as NAL_Int1_CopyState, cursors aligned to 16, 0x20 bytes per channel
DECOMP_FUNC(00082960) {
    ctx.eax = decomp::NAL_CopyChannelState(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x10, 0x20);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16EntropyIKSpin_Fixup: as NAL_Int1_CopyState, cursors aligned to 16, 0x50 bytes per channel
DECOMP_FUNC(00083BB0) {
    ctx.eax = decomp::NAL_CopyChannelState(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x10, 0x50);
    decomp::ReturnCdecl(ctx);
}

// the reader in ecx, dst, stride and count popped by the callee
DECOMP_FUNC(0007C260) {
    ctx.eax = decomp::NAL_RleReader_ReadBytes(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x0C;
}

// out, the bytes and the parameters (fifth argument) on the stack (cdecl); eax and ecx the last two words written
DECOMP_FUNC(0007E9D0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::NAL_Packed8_DequantizeFloat3(out, decomp::Arg(ctx, 1), decomp::Arg(ctx, 4), false);
    ctx.eax = decomp::at<uint32_t>(out, 8);
    ctx.ecx = decomp::at<uint32_t>(out, 4);
    ctx.edx = out;
    decomp::ReturnCdecl(ctx);
}

// NAL_Float3_SkipFixedBlock: the context on the stack (cdecl): stream B aligned to 4 plus 4, stream A aligned to 4
// plus 12 per channel; &stream A in eax
DECOMP_FUNC(00080C60) {
    ctx.eax = decomp::SkipStaticAB(decomp::Arg(ctx, 0), 0x0C);
    ctx.ecx = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// NAL_Entropy_SkipStatic4: as NAL_Float3_SkipFixedBlock with 4 per channel, four arguments popped by the callee
DECOMP_FUNC(00081E60) {
    ctx.eax = decomp::SkipStaticAB(decomp::Arg(ctx, 0), 4);
    ctx.ecx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 0x10;
}

// the context on the stack (cdecl); the group in eax
DECOMP_FUNC(0007C570) {
    ctx.eax = decomp::NAL_SignalCounter_SkipStatic(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// out in ecx, the quaternion popped by the callee; out in eax
DECOMP_FUNC(00086010) {
    const uint32_t out = ctx.ecx;
    decomp::Quat_ToByte3(out, decomp::Arg(ctx, 0));
    ctx.eax = out;
    ctx.esp += 4 + 4;
}

// the reader in ecx, seven arguments popped by the callee
DECOMP_FUNC(0008D6B0) {
    ctx.eax = decomp::NAL_EntropyReader_DecodeShorts(ctx.ecx, ctx.esp + 4);
    ctx.esp += 4 + 0x1C;
}

// the channel classes' small slots: type tags and value sizes (no arguments)
DECOMP_FUNC(0007BE30) {
    ctx.eax = 0x00909820;  // type tag of the Float3 classes
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BE70) {
    ctx.eax = 0x00909826;  // type tag of the Float4 classes
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BE60) {
    ctx.eax = 4;  // alignment of the 4-aligned classes
    decomp::ReturnCdecl(ctx);
}

// the cursor helpers (stdcall, the cursor's slot; the slot in eax): moved by 8, 4 or 0x20, or aligned to 16 or 4
DECOMP_FUNC(0007D250) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::at<uint32_t>(ctx.eax, 0) += 8;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000829B0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::at<uint32_t>(ctx.eax, 0) += 0x20;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00082FE0) {
    ctx.eax = decomp::Arg(ctx, 0);
    ctx.ecx = (decomp::at<uint32_t>(ctx.eax, 0) + 0x0F) & ~0x0Fu;
    decomp::at<uint32_t>(ctx.eax, 0) = ctx.ecx;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000834B0) {
    ctx.eax = decomp::Arg(ctx, 0);
    ctx.ecx = (decomp::at<uint32_t>(ctx.eax, 0) + 3) & ~3u;
    decomp::at<uint32_t>(ctx.eax, 0) = ctx.ecx;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00081F00) {  // NAL_Quat_FreeState: aligned to 16, 16 per channel
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x10);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00082E80) {  // the loop twin of NAL_PosOri_InitState: aligned to 16, 0x20 per channel
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x20);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(000834D0) {  // NAL_Packed16EntropyIKSpin_Fixup: aligned to 16, 0x50 per channel, three arguments
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x50);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 0x0C;
}

DECOMP_FUNC(00083B60) {  // NAL_Packed16EntropyIKSpin_FreeState: aligned to 16, 0x50 per channel
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x50);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00081EE0) {  // NAL_Quat_InitState
    const uint32_t slot = decomp::Arg(ctx, 1);
    const uint32_t aligned = (decomp::at<uint32_t>(slot, 0) + 0x0F) & ~0x0Fu;
    decomp::at<uint32_t>(slot, 0) = aligned;
    ctx.edx = (decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0x28) << 4) + aligned;
    decomp::at<uint32_t>(slot, 0) = ctx.edx;
    ctx.eax = aligned;
    ctx.ecx = slot;
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00083CE0) {  // NAL_Packed16EntropyIKSpin_InitState
    const uint32_t slot = decomp::Arg(ctx, 1);
    const uint32_t aligned = (decomp::at<uint32_t>(slot, 0) + 0x0F) & ~0x0Fu;
    decomp::at<uint32_t>(slot, 0) = aligned;
    ctx.edx = ((decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0x28) * 5) << 4) + aligned;
    decomp::at<uint32_t>(slot, 0) = ctx.edx;
    ctx.eax = aligned;
    ctx.ecx = slot;
    ctx.esp += 4 + 8;
}

// the CopyState slot wrappers (stdcall, three arguments) around the cdecl bodies
DECOMP_FUNC(00082940) {
    ctx.eax = decomp::Call(0x00082960, {decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2)});
    ctx.esp += 4 + 0x0C;
}

DECOMP_FUNC(00083B90) {
    ctx.eax = decomp::Call(0x00083BB0, {decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2)});
    ctx.esp += 4 + 0x0C;
}

// NAL_SkipActiveChannelBlocks: stream B aligned to 4, then each active channel's block (its first word the size)
// skipped. The group
uint32_t NAL_SkipActiveChannelBlocks(uint32_t context) {
    const uint32_t b = at<uint32_t>(context, 0x0C);
    AlignSlot(b, 4);
    return ForActiveChannels(context, [&] {
        const uint32_t p = at<uint32_t>(b, 0);
        at<uint32_t>(b, 0) = at<uint32_t>(p, 0) + p;
    });
}

// the trajectory position+orientation SkipBlock: as NAL_SkipBlock (16, 16, 0x20, 0x20) with stream B
// aligned to 16 after the cursor and moved by 0x20 with it; the channel index kept in the context's argument slot
uint32_t NAL_PosOriB_SkipBlock(uint32_t context, uint32_t context_slot, uint32_t cursor, uint32_t stream,
                               uint32_t frames) {
    const uint32_t b = at<uint32_t>(context, 0x0C);
    AlignSlot(cursor, 0x10);
    AlignSlot(b, 0x10);
    at<uint32_t>(context_slot, 0) = 0;
    return ForActiveChannels(context, [&] {
        at<uint32_t>(stream, 0) = Align(at<uint32_t>(stream, 0), 0x10) + (frames << 5);
        at<uint32_t>(cursor, 0) += 0x20;
        at<uint32_t>(b, 0) += 0x20;
    }, [&] { at<uint32_t>(context_slot, 0) += 1; });
}

// the raw BeginBlock slots: the readers' cursor aligned to 4; per active channel the stream aligned to 4, the
// reader at the cursor (when not null) set to it, the stream moved over `frames` values of `size` bytes and the
// cursor on by 4. The group
uint32_t NAL_BeginBlock(uint32_t context, uint32_t readers, uint32_t stream, uint32_t frames, uint32_t size) {
    AlignSlot(readers, 4);
    return ForActiveChannels(context, [&] {
        const uint32_t s = Align(at<uint32_t>(stream, 0), 4);
        at<uint32_t>(stream, 0) = s;
        if (const uint32_t reader = at<uint32_t>(readers, 0)) at<uint32_t>(reader, 0) = s;
        at<uint32_t>(stream, 0) += frames * size;
        at<uint32_t>(readers, 0) += 4;
    });
}

// NAL_RLE8Int1_BeginBlock: the readers' cursor aligned to 4; per active channel the stream's run data ({length,
// bytes}, aligned to 4) given to the reader at the cursor (when not null; its run cleared), the stream moved past
// it and the cursor on by 8. The group
uint32_t NAL_RLE8Int1_BeginBlock(uint32_t context, uint32_t readers, uint32_t stream) {
    AlignSlot(readers, 4);
    return ForActiveChannels(context, [&] {
        uint32_t s = Align(at<uint32_t>(stream, 0), 4);
        at<uint32_t>(stream, 0) = s;
        const uint32_t reader = at<uint32_t>(readers, 0);
        const uint32_t length = at<uint32_t>(s, 0);
        s += 4;
        at<uint32_t>(stream, 0) = s;
        if (reader) {
            at<uint32_t>(reader, 0) = s;
            at<uint8_t>(reader, 4) = 0;
        }
        at<uint32_t>(stream, 0) += length;
        at<uint32_t>(readers, 0) += 8;
    });
}

// NAL_RLE8Int1_DecodeFrames: the readers' cursor aligned to 4; per active channel `count` bytes from its reader to
// the dst cursor, `stride` apart, the readers' cursor on by 8 and dst by one. The group
uint32_t NAL_RLE8Int1_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t count, uint32_t stride) {
    AlignSlot(readers, 4);
    return ForActiveChannels(context, [&] {
        NAL_RleReader_ReadBytes(at<uint32_t>(readers, 0), at<uint32_t>(dst, 0), stride, count);
        at<uint32_t>(readers, 0) += 8;
        at<uint32_t>(dst, 0) += 1;
    });
}

// NAL_RLE8Int1_SkipBlock / NAL_SignalCounter_SkipBlock: per active channel its run data ({length, bytes}, aligned to
// 4) skipped and the dst cursor on by one (and stream B, a slot read once, with it when given). The group
uint32_t NAL_RunData_SkipBlock(uint32_t context, uint32_t dst, uint32_t stream, uint32_t b) {
    return ForActiveChannels(context, [&] {
        const uint32_t s = Align(at<uint32_t>(stream, 0), 4);
        at<uint32_t>(stream, 0) = s;
        at<uint32_t>(stream, 0) = s + at<uint32_t>(s, 0) + 4;
        at<uint32_t>(dst, 0) += 1;
        if (b) at<uint32_t>(b, 0) += 1;
    });
}

// NAL_Packed8Float1_SkipBlock: stream A aligned to 4; per active channel the stream aligned to 4 plus `bytes`, the
// dst cursor on by one; stream A 8 per channel. The group
uint32_t NAL_Packed8Float1_SkipBlock(uint32_t context, uint32_t dst, uint32_t stream, uint32_t bytes) {
    const uint32_t a = at<uint32_t>(context, 0x08);
    AlignSlot(a, 4);
    return ForActiveChannels(context, [&] {
        at<uint32_t>(stream, 0) = Align(at<uint32_t>(stream, 0), 4) + bytes;
        at<uint32_t>(dst, 0) += 1;
    }, [&] { at<uint32_t>(a, 0) += 8; });
}

// NAL_Packed16EntropyIKSpin_ApplyStatic / ApplyWraps / SkipBlock (with a cursor): the static streams aligned (B +
// 4; the cursor aligned to 2 before them), the context's argument slot set to &stream B; per active channel the
// cursor on by 0x1a and stream B by one; stream A 0x14 per channel. The group
uint32_t NAL_Packed16EntropyIKSpin_SkipStatic(uint32_t context, uint32_t context_slot, uint32_t cursor) {
    if (cursor) {
        const uint32_t aligned = Align(at<uint32_t>(cursor, 0), 2);
        const uint32_t b = at<uint32_t>(context, 0x0C);
        const uint32_t a = at<uint32_t>(context, 0x08);
        at<uint32_t>(cursor, 0) = aligned;
        at<uint32_t>(b, 0) = Align(at<uint32_t>(b, 0), 4) + 4;
        AlignSlot(a, 4);
    } else {
        AlignStaticAB(context);
    }
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    at<uint32_t>(context_slot, 0) = b;
    return ForActiveChannels(context, [&] {
        if (cursor) at<uint32_t>(cursor, 0) += 0x1A;
        at<uint32_t>(at<uint32_t>(context_slot, 0), 0) += 1;
    }, [&] { at<uint32_t>(a, 0) += 0x14; });
}

// NAL_Packed16_DequantizeFloat4 / NAL_Packed8_DequantizeFloat4 (int16 here): four shorts times the scale plus the
// bias (the parameters' +8 and +4) into out; xmm0-xmm7 as the game leaves them
void NAL_Packed16_DequantizeFloat4(uint32_t out, uint32_t in, uint32_t params) {
    auto& x = t_ctx->xmm;
    auto s = [&](uint32_t i) { return float(int32_t(int16_t(at<uint16_t>(in, i * 2)))); };
    x[1].f[0] = at<float>(params, 8);
    ClearUpper(1);
    x[5].f[0] = at<float>(params, 4);
    ClearUpper(5);
    x[7].f[0] = s(0);
    x[2].f[0] = s(1);
    x[3].f[0] = s(2);
    const float s3 = s(3);
    x[0] = x[1];
    x[0].f[0] = x[0].f[0] * x[7].f[0];
    x[0].f[0] = x[0].f[0] + x[5].f[0];
    at<float>(out, 0) = x[0].f[0];
    x[6] = x[5];
    x[4].f[0] = s3;
    x[2].f[0] = x[2].f[0] * x[1].f[0];
    x[2].f[0] = x[2].f[0] + x[6].f[0];
    x[0] = x[5];
    x[3].f[0] = x[3].f[0] * x[1].f[0];
    at<float>(out, 4) = x[2].f[0];
    x[3].f[0] = x[3].f[0] + x[0].f[0];
    x[4].f[0] = x[4].f[0] * x[1].f[0];
    x[4].f[0] = x[4].f[0] + x[0].f[0];
    at<float>(out, 8) = x[3].f[0];
    at<float>(out, 0x0C) = x[4].f[0];
}

// NAL_Packed8_DequantizeFloat4: four signed bytes times the scale, plus the bias by NAL_Float4_AddTo, in the game's
// frame (frame: the bias at +0, the products at +0x10, the sum at +0x20) and copied to out
void NAL_Packed8_DequantizeFloat4(uint32_t frame, uint32_t out, uint32_t in, uint32_t params) {
    auto& x = t_ctx->xmm;
    auto b = [&](uint32_t i) { return float(int32_t(int8_t(at<uint8_t>(in, i)))); };
    x[0].f[0] = at<float>(params, 4);
    ClearUpper(0);
    x[4].f[0] = b(0);
    x[1].f[0] = b(1);
    x[2].f[0] = b(2);
    const float b3 = b(3);
    for (uint32_t i = 0; i < 4; i++) at<float>(frame, i * 4) = x[0].f[0];
    x[0].f[0] = at<float>(params, 8);
    ClearUpper(0);
    x[3].f[0] = b3;
    x[5] = x[0];
    x[5].f[0] = x[5].f[0] * x[4].f[0];
    x[1].f[0] = x[1].f[0] * x[0].f[0];
    x[2].f[0] = x[2].f[0] * x[0].f[0];
    x[3].f[0] = x[3].f[0] * x[0].f[0];
    at<float>(frame, 0x10) = x[5].f[0];
    at<float>(frame, 0x14) = x[1].f[0];
    at<float>(frame, 0x18) = x[2].f[0];
    at<float>(frame, 0x1C) = x[3].f[0];
    NAL_Float4_AddTo(frame + 0x10, frame + 0x20, frame);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(frame + 0x20, i * 4);
}

// NAL_Quat_Blend / NAL_Quat_BlendWeighted: count quaternions slerped (Quat_Slerp, into the 16-byte local at `tmp`)
// from a to b by t or (weighted) by the next float at the weights' cursor, into dst. The count's local counts
// down; eax as the game leaves it
uint32_t NAL_Quat_Blend(uint32_t count, uint32_t dst, uint32_t a, uint32_t b, uint32_t t, bool weighted, uint32_t weights,
                        uint32_t counter, uint32_t tmp, uint32_t call_esp) {
    if (int32_t(count) <= 0) return count;
    at<uint32_t>(counter, 0) = count;
    uint32_t eax = count;
    for (uint32_t i = 0; eax != 0; i += 0x10) {
        uint32_t w = t;
        if (weighted) {
            const uint32_t p = at<uint32_t>(weights, 0);
            w = at<uint32_t>(p, 0);
            at<uint32_t>(counter, 8) = w;
            at<uint32_t>(weights, 0) = p + 4;
        }
        t_ctx->esp = call_esp;
        const uint32_t r = Call(0x0001C3B0, {tmp, a + i, b + i, w});
        for (uint32_t k = 0; k < 0x10; k += 4) at<uint32_t>(dst + i, k) = at<uint32_t>(r, k);
        eax = at<uint32_t>(counter, 0) - 1;
        at<uint32_t>(counter, 0) = eax;
    }
    return eax;
}

// NAL_SkipActiveChannelBlocks: the context in edi
DECOMP_FUNC(00023390) {
    ctx.eax = decomp::NAL_SkipActiveChannelBlocks(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// its stdcall wrapper (six arguments, the context first)
DECOMP_FUNC(00022BA0) {
    ctx.eax = decomp::NAL_SkipActiveChannelBlocks(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 0x18;
}

// the stdcall slot wrappers (six arguments) around the cdecl bodies 0x83380 (NAL_EntropyTrajPosOri_ApplyWraps) and
// 0x83ae0 (NAL_Packed16EntropyIKSpin_ApplyWraps)
DECOMP_FUNC(00083350) {
    ctx.eax = decomp::Call(0x00083380, {decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                        decomp::Arg(ctx, 4), decomp::Arg(ctx, 5)});
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(00083AB0) {
    ctx.eax = decomp::Call(0x00083AE0, {decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                        decomp::Arg(ctx, 4), decomp::Arg(ctx, 5)});
    ctx.esp += 4 + 0x18;
}

// NAL_Float2_SkipFixedBlock: as NAL_Float3_SkipFixedBlock with 8 per channel
DECOMP_FUNC(000828D0) {
    ctx.eax = decomp::SkipStaticAB(decomp::Arg(ctx, 0), 8);
    ctx.ecx = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16_DequantizeFloat3: as 0x7e9d0 with shorts
DECOMP_FUNC(0007F440) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::NAL_Packed8_DequantizeFloat3(out, decomp::Arg(ctx, 1), decomp::Arg(ctx, 4), true);
    ctx.eax = decomp::at<uint32_t>(out, 8);
    ctx.ecx = decomp::at<uint32_t>(out, 4);
    ctx.edx = out;
    decomp::ReturnCdecl(ctx);
}

// NAL_Float1_CopyState / NAL_Float3_CopyState / the 16-byte one: as NAL_Int1_CopyState, cursors aligned to 4 (16)
DECOMP_FUNC(0007D1A0) {
    ctx.eax = decomp::NAL_CopyChannelState(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 4, 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00082030) {
    ctx.eax = decomp::NAL_CopyChannelState(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x10, 0x10);
    decomp::ReturnCdecl(ctx);
}

// its stdcall slot wrapper
DECOMP_FUNC(00081F30) {
    ctx.eax = decomp::Call(0x00082030, {decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2)});
    ctx.esp += 4 + 0x0C;
}

NAL_SKIP_CACHED(00082080, 1, 3)        // NAL_Packed8Quat_SkipCachedFrame
NAL_SKIP_CACHED(0007F4C0, 2, 6)        // NAL_Packed16 Float3 SkipCachedFrame
NAL_SKIP_CACHED(00081930, 2, 8)        // NAL_Packed16Quat_SkipCachedFrame
NAL_SKIP_CACHED(00083C00, 2, 0x1A)     // NAL_Packed16EntropyIKSpin_SkipCachedFrame
NAL_SKIP_CACHED(0007D1F0, 4, 4)        // NAL_EntropyFloat1_SkipCachedFrame
NAL_SKIP_CACHED(0007DB00, 4, 0x0C)     // NAL_Float3_SkipCachedFrame
NAL_SKIP_CACHED(0007F940, 4, 0x10)     // NAL_Float4_SkipCachedFrame
NAL_SKIP_CACHED(00081F50, 0x10, 0x10)  // NAL_Packed16_SkipCachedFrame
NAL_SKIP_CACHED(000832F0, 0x10, 0x20)  // NAL_PosOri_SkipCachedFrame
#define NAL_SKIP_BLOCK(addr, cursor_align, stream_align, size, step)                                              \

NAL_SKIP_BLOCK(0007D940, 4, 4, 0x0C, 0x0C)        // NAL_Float3_SkipBlock
NAL_SKIP_BLOCK(0007F760, 4, 4, 0x10, 0x10)        // NAL_Float4_SkipBlock
NAL_SKIP_BLOCK(00081B10, 0x10, 4, 0x10, 0x10)     // NAL_Quat_SkipBlock
NAL_SKIP_BLOCK(00082500, 0x10, 0x10, 0x20, 0x20)  // NAL_PositionOrientation_SkipBlock

// the trajectory position+orientation SkipBlock (stdcall: context, &cursor, &stream, frames)
DECOMP_FUNC(00082C30) {
    ctx.eax = decomp::NAL_PosOriB_SkipBlock(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                            decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// NAL_Float3_BeginBlock / NAL_Quat_BeginBlock (stdcall: context, &readers, &stream, frames)
DECOMP_FUNC(0007D730) {
    ctx.eax = decomp::NAL_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), 0x0C);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0007F550) {
    ctx.eax = decomp::NAL_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), 0x10);
    ctx.esp += 4 + 0x10;
}

// NAL_RLE8Int1_BeginBlock (stdcall: context, &readers, &stream, -)
DECOMP_FUNC(0007C5F0) {
    ctx.eax = decomp::NAL_RLE8Int1_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x10;
}

// NAL_RLE8Int1_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(0007C680) {
    ctx.eax = decomp::NAL_RLE8Int1_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                decomp::Arg(ctx, 5), decomp::Arg(ctx, 6));
    ctx.esp += 4 + 0x1C;
}

// NAL_RLE8Int1_SkipBlock / NAL_SignalCounter_SkipBlock (stdcall: context, &dst, &stream, -)
DECOMP_FUNC(0007C7A0) {
    ctx.eax = decomp::NAL_RunData_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0007C360) {
    const uint32_t context = decomp::Arg(ctx, 0);
    ctx.eax = decomp::NAL_RunData_SkipBlock(context, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::at<uint32_t>(context, 0x0C));
    ctx.esp += 4 + 0x10;
}

// NAL_Packed8Float1_SkipBlock (stdcall: context, &dst, &stream, bytes)
DECOMP_FUNC(0007D480) {
    ctx.eax = decomp::NAL_Packed8Float1_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// NAL_Packed8Quat_SkipBlock (stdcall: context, &cursor, &stream, -)
DECOMP_FUNC(00081FB0) {
    ctx.eax = decomp::NAL_QuatStream_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 1, 3);
    ctx.esp += 4 + 0x10;
}

// NAL_Packed16EntropyIKSpin_ApplyStatic (stdcall, four arguments), ApplyWraps (cdecl) and SkipBlock (stdcall:
// context, &cursor, -, -)
DECOMP_FUNC(00083A30) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_SkipStatic(decomp::Arg(ctx, 0), ctx.esp + 4, 0);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(00083AE0) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_SkipStatic(decomp::Arg(ctx, 0), ctx.esp + 4, 0);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00083690) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_SkipStatic(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 0x10;
}

// NAL_Packed8_DequantizeFloat4 (cdecl: out, in, -, -, record): the game's frame 0x30 bytes below the return
// address; eax, ecx and edx as it leaves them
DECOMP_FUNC(00080B30) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::NAL_Packed8_DequantizeFloat4(ctx.esp - 0x30, out, decomp::Arg(ctx, 1), decomp::Arg(ctx, 4));
    ctx.eax = decomp::at<uint32_t>(out, 0x0C);
    ctx.ecx = out;
    ctx.edx = decomp::at<uint32_t>(out, 8);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16_DequantizeFloat4 (cdecl: out, in, -, -, record)
DECOMP_FUNC(00081840) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::NAL_Packed16_DequantizeFloat4(out, decomp::Arg(ctx, 1), decomp::Arg(ctx, 4));
    ctx.eax = decomp::at<uint32_t>(out, 8);
    ctx.ecx = decomp::at<uint32_t>(out, 0x0C);
    ctx.edx = out;
    decomp::ReturnCdecl(ctx);
}

// NAL_Quat_Blend (stdcall: count, dst, a, b, t): the game's frame aligned to 16 below the saved ebp (the counter at
// +0x0c, the slerp's result at +0x10)
DECOMP_FUNC(0008C8E0) {
    const uint32_t esp = ctx.esp;
    const uint32_t frame = ((esp - 4) & ~0x0Fu) - 0x20;
    ctx.eax = decomp::NAL_Quat_Blend(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                     decomp::Arg(ctx, 4), false, 0, frame + 0x0C, frame + 0x10, frame);
    ctx.esp = esp + 4 + 0x14;
}

// NAL_Quat_BlendWeighted (stdcall: count, dst, a, b, &weights): the counter at +0x14, the weight at +0x1c, the
// slerp's result at +0x20
DECOMP_FUNC(0008C950) {
    const uint32_t esp = ctx.esp;
    const uint32_t frame = ((esp - 4) & ~0x0Fu) - 0x30;
    ctx.eax = decomp::NAL_Quat_Blend(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), 0, true,
                                     decomp::Arg(ctx, 4), frame + 0x14, frame + 0x20, frame);
    ctx.esp = esp + 4 + 0x14;
}

// NAL_EntropyFloat3_InitReaders / NAL_EntropyFloat4_InitReaders: `n` entropy readers (0x10 apart) set up at the
// stream's byte-length-prefixed component streams (each reader {data, 0, 0xff, run 0}; only a null address
// skipped); the four-reader one keeps the second and third lengths in the low byte of `length_slot`. The stream's
// slot
uint32_t NAL_Entropy_InitReaders(uint32_t readers, uint32_t stream, uint32_t n, uint32_t length_slot) {
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint8_t length = at<uint8_t>(p, 0);
        if (length_slot && (i == 1 || i == 2)) at<uint8_t>(length_slot, 0) = length;
        at<uint32_t>(stream, 0) = p + 1;
        if (const uint32_t r = readers + i * 0x10) {
            at<uint32_t>(r, 0) = p + 1;
            at<uint8_t>(r, 4) = 0;
            at<uint8_t>(r, 5) = 0xFF;
            at<uint16_t>(r, 6) = 0;
        }
        at<uint32_t>(stream, 0) += length;
    }
    return stream;
}

// NAL_SignalCounter_DecodeBlock: per active channel its RLE run data ({length, bytes}, aligned to 4) read by a
// reader in the game's frame (`reader`, its run cleared) into the dst cursor's byte column (count bytes, stride
// apart), the stream moved past it, dst and stream B (a slot read once) on by one. The channel index in the frame
// (`counter`). The group
uint32_t NAL_SignalCounter_DecodeBlock(uint32_t context, uint32_t dst, uint32_t stream, uint32_t count, uint32_t stride,
                                       uint32_t reader, uint32_t counter) {
    const uint32_t b = at<uint32_t>(context, 0x0C);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        uint32_t s = Align(at<uint32_t>(stream, 0), 4);
        at<uint32_t>(stream, 0) = s;
        const uint32_t length = at<uint32_t>(s, 0);
        const uint32_t d = at<uint32_t>(dst, 0);
        s += 4;
        at<uint32_t>(stream, 0) = s;
        at<uint32_t>(reader, 0) = s;
        at<uint8_t>(reader, 4) = 0;
        NAL_RleReader_ReadBytes(reader, d, stride, count);
        at<uint32_t>(stream, 0) += length;
        at<uint32_t>(dst, 0) += 1;
        at<uint32_t>(b, 0) += 1;
    }, [&] { at<uint32_t>(counter, 0) += 1; });
}

// NAL_Packed8Float1_DecodeBlock: stream A aligned to 4 (its slot left in the context's argument slot); per active
// channel `frames` bytes from the stream (aligned to 4 first) to the dst cursor's column, `stride` apart, and dst
// on by one; stream A 8 per channel. The group
uint32_t NAL_Packed8Float1_DecodeBlock(uint32_t context, uint32_t context_slot, uint32_t dst, uint32_t stream,
                                       uint32_t frames, uint32_t stride) {
    const uint32_t a = at<uint32_t>(context, 0x08);
    AlignSlot(a, 4);
    at<uint32_t>(context_slot, 0) = a;
    return ForActiveChannels(context, [&] {
        at<uint32_t>(stream, 0) = Align(at<uint32_t>(stream, 0), 4);
        uint32_t d = at<uint32_t>(dst, 0);
        for (int32_t n = int32_t(frames); n > 0; n--, d += stride) {
            at<uint8_t>(d, 0) = at<uint8_t>(at<uint32_t>(stream, 0), 0);
            at<uint32_t>(stream, 0) += 1;
        }
        at<uint32_t>(dst, 0) += 1;
    }, [&] { at<uint32_t>(at<uint32_t>(context_slot, 0), 0) += 8; });
}

// NAL_Packed8EntropyFloat4_SkipBlock / NAL_Packed16EntropyFloat4_SkipBlock / NAL_EntropyPosOri_SkipBlock: the
// cursor aligned (align 1: not at all), the static streams aligned (B + 4); per active channel four prefixed streams
// skipped at the stream cursor and the cursor on by `step`; stream A `a_step` per channel. The group
uint32_t NAL_EntropyStreams4_SkipBlock(uint32_t context, uint32_t cursor, uint32_t stream, uint32_t align, uint32_t step,
                                       uint32_t a_step) {
    if (align > 1) AlignSlot(cursor, align);
    const uint32_t a = AlignStaticAB(context);
    return ForActiveChannels(context, [&] {
        NAL_SkipPrefixedStreams4(stream);
        at<uint32_t>(cursor, 0) += step;
    }, [&] { at<uint32_t>(a, 0) += a_step; });
}

// the entropy BeginBlock slots: the readers' cursor aligned to 4, the static streams aligned (B + 4); per active
// channel the reader set at the readers' cursor set up at the stream (NAL_Entropy_InitReaders, `n` readers) and
// the cursor on by n * 0x10; stream A `a_step` per channel. The channel index in the readers' argument slot. The group
uint32_t NAL_Entropy_BeginBlock(uint32_t context, uint32_t readers, uint32_t stream, uint32_t n, uint32_t a_step,
                                uint32_t counter) {
    AlignSlot(readers, 4);
    AlignStaticAB(context);
    const uint32_t a = at<uint32_t>(context, 0x08);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        NAL_Entropy_InitReaders(at<uint32_t>(readers, 0), stream, n, 0);
        at<uint32_t>(readers, 0) += n * 0x10;
    }, [&] {
        at<uint32_t>(a, 0) += a_step;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_Packed16Quat_DecodeFrames / NAL_Packed8Quat_DecodeFrames: the readers' cursor aligned to 16, dst to 2 (the
// byte one: not at all), the static streams aligned (B + 4, its first float the scale; the Packed16 one leaves the
// start in dst's argument slot); the decoder NAL_QuatReader_DecodeFrames (DecodeByteFrames, dst on by 3); per active channel `count` quaternions decoded
// by the reader at the readers' cursor (NAL_QuatReader_DecodeFrames, scaled by stream A's value times B's scale,
// with the deltas) to dst, `stride` apart, the readers' cursor on by 0x40 and dst by 8; stream A 4 per channel. The
// channel index in the readers' argument slot. The group
uint32_t NAL_Packed16Quat_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t deltas, uint32_t count,
                                       uint32_t stride, uint32_t dst_slot, uint32_t counter, uint32_t dst_align = 2,
                                       uint32_t decoder = 0x00086280, uint32_t dst_step = 8) {
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    AlignSlot(readers, 0x10);
    if (dst_align > 1) AlignSlot(dst, dst_align);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    if (dst_slot) at<uint32_t>(dst_slot, 0) = scale;
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        auto& x = t_ctx->xmm;
        x[0].f[0] = at<float>(at<uint32_t>(a, 0), 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        const float v = x[0].f[0] * at<float>(dst_slot ? at<uint32_t>(dst_slot, 0) : scale, 0);
        x[0].f[0] = v;
        CallRegs(decoder, {{&X86Context::ecx, at<uint32_t>(readers, 0)}}, {at<uint32_t>(dst, 0), stride, count, Bits(v), deltas});
        at<uint32_t>(readers, 0) += 0x40;
        at<uint32_t>(dst, 0) += dst_step;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_EntropyPosOri_BeginBlock / NAL_EntropyTrajPosOri_BeginBlock / NAL_Packed16EntropyIKSpin_BeginBlock: the
// readers' cursor aligned to 16, the static streams aligned (B + 4, stream A's old cursor kept, then B aligned to
// `b_align`); per active channel the class's BeginChannel (the readers at the cursor, stream, frames, A's old cursor,
// B's aligned start, A, B), the cursor on by `step` and B by `b_step`; stream A `a_step` per channel. The channel
// index at `counter`. The group
uint32_t NAL_EntropyPosOri_BeginBlock(uint32_t context, uint32_t readers, uint32_t stream, uint32_t frames,
                                      uint32_t decoder, uint32_t step, uint32_t a_step, uint32_t b_align, uint32_t b_step,
                                      uint32_t counter) {
    AlignSlot(readers, 0x10);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    const uint32_t start = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = start;
    const uint32_t old_a = at<uint32_t>(a, 0);
    at<uint32_t>(b, 0) = start + 4;
    AlignSlot(a, 4);
    if (b_align > 1) AlignSlot(b, b_align);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        Call(decoder, {at<uint32_t>(readers, 0), stream, frames, old_a, start, at<uint32_t>(a, 0), at<uint32_t>(b, 0)});
        at<uint32_t>(readers, 0) += step;
        at<uint32_t>(b, 0) += b_step;
    }, [&] {
        at<uint32_t>(a, 0) += a_step;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_EntropyTrajPosOri_ApplyStatic: the static streams aligned (B + 4, then to 16); for each channel its offset
// (from the group's first channel) left in the context's argument slot; an active one with an offset (>= 0) gets
// the 0x20 bytes at B copied to the pose at it unless the flag is set; B on by 0x20 per active channel, stream A 8
// per channel. The group
uint32_t NAL_EntropyTrajPosOri_ApplyStatic(uint32_t context, uint32_t context_slot, uint32_t pose, uint8_t flag,
                                           uint32_t offsets) {
    const uint32_t a = at<uint32_t>(context, 0x08), b = at<uint32_t>(context, 0x0C);
    at<uint32_t>(b, 0) = Align(at<uint32_t>(b, 0), 4) + 4;
    AlignSlot(a, 4);
    AlignSlot(b, 0x10);
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        const uint32_t ch = at<uint32_t>(group, 0x24) + uint32_t(i);
        const uint32_t off = at<uint32_t>(offsets, ch * 4);
        at<uint32_t>(context_slot, 0) = off;
        if (int32_t(off) >= 0 && ChannelActive(context, ch) && flag == 0) CopyWords(off + pose, at<uint32_t>(b, 0), 0x20);
        if (ChannelActive(context, at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i))) at<uint32_t>(b, 0) += 0x20;
        at<uint32_t>(a, 0) += 8;
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}

// NAL_EntropyQuat_BeginBlock: the readers' cursor aligned to 16, the static streams aligned (B + 4, its first float
// the scale); per active channel the byte-length-prefixed stream given to the reader at the cursor (when not null:
// NAL_QuatReader_Init with frames, stream A's value times B's scale, the data and 0), the stream moved past it and
// the cursor on by 0x40; stream A 4 per channel. The channel index at `counter`. The group
uint32_t NAL_EntropyQuat_BeginBlock(uint32_t context, uint32_t readers, uint32_t stream, uint32_t frames, uint32_t counter) {
    AlignSlot(readers, 0x10);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        const uint32_t reader = at<uint32_t>(readers, 0);
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint8_t length = at<uint8_t>(p, 0);
        at<uint32_t>(stream, 0) = p + 1;
        if (reader) {
            auto& x = t_ctx->xmm;
            x[0].f[0] = at<float>(at<uint32_t>(a, 0), 0);
            x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
            const float v = x[0].f[0] * at<float>(scale, 0);
            x[0].f[0] = v;
            CallRegs(0x000843C0, {{&X86Context::ecx, reader}}, {frames, Bits(v), p + 1, 0});
        }
        at<uint32_t>(stream, 0) += length;
        at<uint32_t>(readers, 0) += 0x40;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_EntropyTrajPosOri_SkipBlock: the cursor aligned to 16, the static streams aligned (B + 4, then B to 16); per
// active channel four prefixed streams skipped at the stream cursor, the cursor and B on by 0x20; stream A 8 per
// channel. The channel index at `counter`. The group
uint32_t NAL_EntropyTrajPosOri_SkipBlock(uint32_t context, uint32_t cursor, uint32_t stream, uint32_t counter) {
    AlignSlot(cursor, 0x10);
    const uint32_t a = at<uint32_t>(context, 0x08), b = at<uint32_t>(context, 0x0C);
    at<uint32_t>(b, 0) = Align(at<uint32_t>(b, 0), 4) + 4;
    AlignSlot(a, 4);
    AlignSlot(b, 0x10);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        NAL_SkipPrefixedStreams4(stream);
        at<uint32_t>(cursor, 0) += 0x20;
        at<uint32_t>(b, 0) += 0x20;
    }, [&] {
        at<uint32_t>(a, 0) += 8;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_EntropyFloat1_Evaluate: the cursor aligned to 4, the static streams aligned (B + 4; stream A's slot left in
// the context's argument slot); for each channel with an offset (>= 0) the cached float (active: at the cursor, which
// moves on) or the default at that offset copied to the pose at it; an active channel without one only moves the
// cursor; stream A 4 per channel. The group
uint32_t NAL_EntropyFloat1_Evaluate(uint32_t context, uint32_t context_slot, uint32_t pose, uint32_t cursor,
                                    uint32_t defaults, uint32_t offsets) {
    const uint32_t aligned = Align(at<uint32_t>(cursor, 0), 4);
    const uint32_t a = at<uint32_t>(context, 0x08), b = at<uint32_t>(context, 0x0C);
    at<uint32_t>(cursor, 0) = aligned;
    at<uint32_t>(b, 0) = Align(at<uint32_t>(b, 0), 4) + 4;
    AlignSlot(a, 4);
    at<uint32_t>(context_slot, 0) = a;
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        if (int32_t(at<uint32_t>(offsets, (at<uint32_t>(group, 0x24) + uint32_t(i)) * 4)) >= 0) {
            const uint32_t ch = at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i);
            const uint32_t off = at<uint32_t>(offsets, ch * 4);
            if (ChannelActive(context, ch)) {
                at<uint32_t>(off + pose, 0) = at<uint32_t>(at<uint32_t>(cursor, 0), 0);
                at<uint32_t>(cursor, 0) += 4;
            } else {
                at<uint32_t>(off + pose, 0) = at<uint32_t>(off + defaults, 0);
            }
        } else if (ChannelActive(context, at<uint32_t>(group, 0x24) + uint32_t(i))) {
            at<uint32_t>(cursor, 0) += 4;
        }
        at<uint32_t>(at<uint32_t>(context_slot, 0), 0) += 4;
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}

// NAL_EntropyFloat3_InitReaders (cdecl: readers, &stream)
DECOMP_FUNC(0007EB40) {
    ctx.eax = decomp::NAL_Entropy_InitReaders(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 3, 0);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16EntropyIKSpin_DecodeBlock (stdcall: context, &data, -, -, -): as its SkipBlock
DECOMP_FUNC(00083600) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_SkipStatic(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 0x14;
}

// NAL_EntropyQuat_SkipBlock / NAL_Packed16Quat_SkipBlock (stdcall: context, &cursor, &stream, -)
DECOMP_FUNC(00081CB0) {
    ctx.eax = decomp::NAL_QuatStream_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x10, 0x10);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(000820E0) {
    ctx.eax = decomp::NAL_QuatStream_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 2, 8);
    ctx.esp += 4 + 0x10;
}

// NAL_SignalCounter_DecodeBlock (stdcall: context, &dst, &stream, count, stride): the reader at esp-8, the channel
// index at esp-0x0c (below the return address)
DECOMP_FUNC(0007C2B0) {
    ctx.eax = decomp::NAL_SignalCounter_DecodeBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                    decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), ctx.esp - 8, ctx.esp - 0x0C);
    ctx.esp += 4 + 0x14;
}

// NAL_Packed8Float1_DecodeBlock (stdcall: context, &dst, &stream, frames, stride)
DECOMP_FUNC(0007D3E0) {
    ctx.eax = decomp::NAL_Packed8Float1_DecodeBlock(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                    decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    ctx.esp += 4 + 0x14;
}

NAL_DECODE_BLOCK(0007D880, 4, 4, 0x0C)        // NAL_Float3_DecodeBlock
NAL_DECODE_BLOCK(00081A50, 0x10, 4, 0x10)     // NAL_Quat_DecodeBlock
NAL_DECODE_BLOCK(00082450, 0x10, 0x10, 0x20)  // NAL_PositionOrientation_DecodeBlock
#define NAL_DECODE_FRAMES(addr, dst_align, size)                                                                  \

NAL_DECODE_FRAMES(0007D7C0, 4, 0x0C)     // NAL_Float3_DecodeFrames
NAL_DECODE_FRAMES(00081990, 0x10, 0x10)  // NAL_Quat_DecodeFrames
NAL_DECODE_FRAMES(000823A0, 0x10, 0x20)  // NAL_PositionOrientation_DecodeFrames

// NAL_Packed8EntropyFloat4_SkipBlock / NAL_Packed16EntropyFloat4_SkipBlock / NAL_EntropyPosOri_SkipBlock (stdcall:
// context, &cursor, &stream, -)
DECOMP_FUNC(00080910) {
    ctx.eax = decomp::NAL_EntropyStreams4_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 1, 4, 0x0C);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(00081630) {
    ctx.eax = decomp::NAL_EntropyStreams4_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 2, 8, 0x0C);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0007FE20) {  // NAL_EntropyFloat4_SkipBlock
    ctx.eax = decomp::NAL_EntropyStreams4_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 4, 0x10, 4);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(00082680) {
    ctx.eax = decomp::NAL_EntropyStreams4_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x10, 0x20, 8);
    ctx.esp += 4 + 0x10;
}

// NAL_EntropyFloat4_InitReaders (cdecl: readers, &stream; the lengths in the second argument's low byte)
DECOMP_FUNC(00080D60) {
    ctx.eax = decomp::NAL_Entropy_InitReaders(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 4, ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyFloat1_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(0007CA40) {
    ctx.eax = decomp::NAL_EntropyFloat1_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 5), decomp::Arg(ctx, 6), ctx.esp + 0x0C, 4, 0x0007CB10,
                                                     0x10, 4);
    ctx.esp += 4 + 0x1C;
}

// NAL_Packed16Quat_DecodeFrames (stdcall: context, &dst, &readers, deltas, -, count, stride)
DECOMP_FUNC(000861B0) {
    ctx.eax = decomp::NAL_Packed16Quat_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                    decomp::Arg(ctx, 3), decomp::Arg(ctx, 5), decomp::Arg(ctx, 6),
                                                    ctx.esp + 8, ctx.esp + 0x0C);
    ctx.esp += 4 + 0x1C;
}

// the entropy BeginBlock slots (stdcall: context, &readers, &stream, -)
DECOMP_FUNC(0007DB70) {  // NAL_EntropyFloat3_BeginBlock
    ctx.eax = decomp::NAL_Entropy_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 3, 4, ctx.esp + 8);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0007EA70) {  // NAL_Packed8EntropyFloat3_BeginBlock
    ctx.eax = decomp::NAL_Entropy_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 3, 0x0C, ctx.esp + 8);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0007F9A0) {  // NAL_EntropyFloat4_BeginBlock
    ctx.eax = decomp::NAL_Entropy_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 4, 4, ctx.esp + 8);
    ctx.esp += 4 + 0x10;
}

// NAL_EntropyQuat_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(000848A0) {
    ctx.eax = decomp::NAL_EntropyFloat1_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 5), decomp::Arg(ctx, 6), ctx.esp + 0x0C, 0x10,
                                                     0x00084970, 0x40, 0x10);
    ctx.esp += 4 + 0x1C;
}

NAL_ENTROPY_DECODE_BLOCK(0007E480, 1, 0x0007E550, 3, 0x0C, ctx.esp - 8)        // NAL_Packed8EntropyFloat3_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(0007DD80, 4, 0x0007DE50, 0x0C, 4, ctx.esp + 8)        // NAL_EntropyFloat3_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(0007EED0, 2, 0x0007EFA0, 6, 0x0C, ctx.esp + 8)        // NAL_Packed16EntropyFloat3_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(0007FBE0, 4, 0x0007FCB0, 0x10, 4, ctx.esp + 8)        // NAL_EntropyFloat4_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(000811C0, 2, 0x00081290, 8, 0x0C, ctx.esp + 8)        // NAL_Packed16EntropyFloat4_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(000853B0, 0x10, 0x00085480, 0x20, 8, ctx.esp + 8)     // NAL_EntropyPosOri_DecodeBlock

// NAL_EntropyTrajPosOri_SkipBlock (stdcall: context, &cursor, &stream, -); the index a local 8 below the return
// address
DECOMP_FUNC(00083000) {
    ctx.eax = decomp::NAL_EntropyTrajPosOri_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), ctx.esp - 8);
    ctx.esp += 4 + 0x10;
}

// NAL_EntropyPosOri_BeginBlock / NAL_EntropyTrajPosOri_BeginBlock (stdcall: context, &readers, stream, frames); the
// index in &readers' slot (the trajectory one: a local 8 below the return address)
DECOMP_FUNC(00085170) {
    ctx.eax = decomp::NAL_EntropyPosOri_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                                   0x000856E0, 0x70, 8, 1, 0, ctx.esp + 8);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(00085600) {
    ctx.eax = decomp::NAL_EntropyPosOri_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                                   0x000856E0, 0x70, 8, 0x10, 0x20, ctx.esp - 8);
    ctx.esp += 4 + 0x10;
}

// NAL_Packed16EntropyIKSpin_BeginBlock (stdcall: context, &readers, stream, frames); the index a local 8 below the
// return address
DECOMP_FUNC(00086850) {
    ctx.eax = decomp::NAL_EntropyPosOri_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                                   0x00086920, 0xC0, 0x14, 1, 1, ctx.esp - 8);
    ctx.esp += 4 + 0x10;
}

// NAL_EntropyTrajPosOri_ApplyStatic (stdcall: context, pose, flag, offsets)
DECOMP_FUNC(00083200) {
    ctx.eax = decomp::NAL_EntropyTrajPosOri_ApplyStatic(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1),
                                                        decomp::at<uint8_t>(ctx.esp + 0x0C, 0), decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// NAL_EntropyQuat_BeginBlock (stdcall: context, &readers, &stream, frames); the index a local 4 below the return
// address
DECOMP_FUNC(000842E0) {
    ctx.eax = decomp::NAL_EntropyQuat_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                                 ctx.esp - 4);
    ctx.esp += 4 + 0x10;
}

// NAL_EntropyFloat1_Evaluate (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(0007D0B0) {
    ctx.eax = decomp::NAL_EntropyFloat1_Evaluate(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                 decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    ctx.esp += 4 + 0x14;
}

// NAL_PositionOrientation_Evaluate (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(00082580) {
    ctx.eax = decomp::NAL_Raw_Evaluate(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                       decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), 0x10, 0x20);
    ctx.esp += 4 + 0x14;
}

// NAL_Float3_Evaluate (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(0007D9C0) {
    ctx.eax = decomp::NAL_Raw_Evaluate(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                       decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), 4, 0x0C);
    ctx.esp += 4 + 0x14;
}

// Byte3_ToQuat: x, y, z = the signed bytes (ecx) times [0x0083ec60], w = sqrt(|[0x007c2190] - x*x - y*y - z*z|)
// (exactly 1 when that is [0x007c2160]: the value itself, else through 1/sqrt and one Newton step with [0x007c2140]
// and [0x007c2150]), written aligned to out; `frame` is the game's 16-aligned frame (two vectors). xmm0-xmm4 as the
// game leaves them
void Byte3_ToQuat(uint32_t in, uint32_t out, uint32_t frame) {
    auto& x = t_ctx->xmm;
    const float b0 = float(int32_t(int8_t(at<uint8_t>(in, 0))));
    const float b2 = float(int32_t(int8_t(at<uint8_t>(in, 2))));
    x[0].f[0] = g(0x0083EC60);
    x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    x[1].f[0] = b0;
    const float b1 = float(int32_t(int8_t(at<uint8_t>(in, 1))));
    x[0] = Shufps(x[0], x[0], 0x00);
    x[2].f[0] = b2;
    at<float>(frame, 8) = x[2].f[0];
    at<float>(frame, 0x0C) = x[1].f[0];
    x[2].f[0] = b1;
    at<float>(frame, 4) = x[2].f[0];
    at<float>(frame, 0) = x[1].f[0];
    x[1] = Vec(frame);
    for (int i = 0; i < 4; i++) {
        const float v = x[1].f[i] * x[0].f[i];
        x[1].f[i] = v;
    }
    x[0] = x[1];
    for (int i = 0; i < 4; i++) {
        const float v = x[0].f[i] * x[1].f[i];
        x[0].f[i] = v;
    }
    x[2] = Shufps(x[0], x[0], 0xAA);
    x[3] = Shufps(x[0], x[0], 0x55);
    const float s1 = x[0].f[0] + x[3].f[0];
    x[0].f[0] = s1;
    const float s2 = x[0].f[0] + x[2].f[0];
    x[0].f[0] = s2;
    x[2] = Vec(0x007C2190);
    const float d = x[2].f[0] - x[0].f[0];
    x[2].f[0] = d;
    x[0] = Vec(0x007C2100);
    for (int i = 0; i < 4; i++) x[0].u[i] = ~x[0].u[i] & x[2].u[i];
    x[2] = Vec(0x007C2160);
    const bool equal = x[0].f[0] == x[2].f[0] || std::isnan(x[0].f[0]) || std::isnan(x[2].f[0]);
    for (int i = 0; i < 4; i++) at<uint32_t>(frame, uint32_t(i) * 4) = x[0].u[i];
    if (equal) {
        for (uint32_t k = 0; k < 0x10; k += 4) at<uint32_t>(frame + 0x10, k) = at<uint32_t>(frame, k);
        x[0] = Vec(frame + 0x10);
    } else {
        x[3] = Vec(0x007C2150);
        for (int i = 0; i < 4; i++) at<uint32_t>(frame + 0x10, uint32_t(i) * 4) = x[0].u[i];
        x[2].f[0] = 1.0f / std::sqrt(x[0].f[0]);
        at<float>(frame + 0x10, 0) = x[2].f[0];
        x[2] = Vec(frame + 0x10);
        const float m1 = x[0].f[0] * x[2].f[0];
        x[0].f[0] = m1;
        x[4] = x[0];
        const float m2 = x[4].f[0] * x[2].f[0];
        x[4].f[0] = m2;
        x[2] = Vec(0x007C2140);
        const float m3 = x[2].f[0] - x[4].f[0];
        x[2].f[0] = m3;
        const float m4 = x[2].f[0] * x[0].f[0];
        x[2].f[0] = m4;
        x[0] = x[2];
        const float m5 = x[0].f[0] * x[3].f[0];
        x[0].f[0] = m5;
    }
    x[2] = Shufps(x[1], x[0], 0x02);
    x[0] = Shufps(x[1], x[1], 0x10);
    x[0] = Shufps(x[0], x[2], 0x88);
    for (int i = 0; i < 4; i++) at<uint32_t>(out, uint32_t(i) * 4) = x[0].u[i];
}

// NAL_EntropyPosOri_BeginChannel: three entropy readers at r + 0x40 set up at the stream's first three prefixed
// streams, then the quaternion reader at r (when r is not null) at the fourth (NAL_QuatReader_Init: frames, the
// scale (*A + 4) * *B, the data, 0), the stream moved past it. eax as the game leaves it (the fourth length, or the
// stream when r is null)
uint32_t NAL_EntropyPosOri_BeginChannel(uint32_t r, uint32_t stream, uint32_t frames, uint32_t b_start, uint32_t a) {
    NAL_Entropy_InitReaders(r + 0x40, stream, 3, 0);
    const uint32_t p = at<uint32_t>(stream, 0);
    const uint8_t length = at<uint8_t>(p, 0);
    at<uint32_t>(stream, 0) = p + 1;
    if (r == 0) {
        at<uint32_t>(stream, 0) += length;
        return at<uint32_t>(stream, 0);
    }
    auto& x = t_ctx->xmm;
    x[0].f[0] = at<float>(a, 4);
    x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    const float v = x[0].f[0] * at<float>(b_start, 0);
    x[0].f[0] = v;
    CallRegs(0x000843C0, {{&X86Context::ecx, r}}, {frames, Bits(v), p + 1, 0});
    at<uint32_t>(stream, 0) += length;
    return length;
}

// NAL_EntropyFloat1_DecodeBlock: the data cursor aligned to 4, the static streams aligned (B + 4, its first float
// the scale, kept in the frame at -0x14); per active channel the prefixed stream read by an entropy reader in the
// game's frame (at -0x10: {data, 0, 0xff, run 0}, its previous values left as they are) through
// NAL_EntropyReader_DecodeFloats (frames floats to the data cursor, stride apart, scaled by stream A's value times
// B's scale), the stream moved past it and the data cursor on by 4; stream A 4 per channel. The channel index in
// &data's argument slot. `frame` is the game's esp at entry. The group
uint32_t NAL_EntropyFloat1_DecodeBlock(uint32_t context, uint32_t data, uint32_t stream, uint32_t frames, uint32_t stride,
                                       uint32_t frame, uint32_t counter) {
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    AlignSlot(data, 4);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(frame - 0x14, 0) = scale;
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    at<uint32_t>(counter, 0) = 0;
    const uint32_t reader = frame - 0x10;
    return ForActiveChannels(context, [&] {
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint8_t length = at<uint8_t>(p, 0);
        const uint32_t d = at<uint32_t>(data, 0);
        at<uint32_t>(stream, 0) = p + 1;
        auto& x = t_ctx->xmm;
        x[0].f[0] = at<float>(at<uint32_t>(a, 0), 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        at<uint32_t>(reader, 0) = p + 1;
        at<uint8_t>(reader, 4) = 0;
        at<uint16_t>(reader, 6) = 0;
        const float v = x[0].f[0] * at<float>(scale, 0);
        x[0].f[0] = v;
        at<uint8_t>(reader, 5) = 0xFF;
        const uint32_t esp = t_ctx->esp;
        t_ctx->esp = frame - 0x24;
        CallRegs(0x0007CB10, {{&X86Context::ecx, reader}}, {d, stride, frames, Bits(v)});
        t_ctx->esp = esp;
        at<uint32_t>(stream, 0) += length;
        at<uint32_t>(data, 0) += 4;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_PosOri_Blend / NAL_PosOri_BlendWeighted (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp):
// per 32-byte value the position a * (1 - t) + b * t, the quaternion Quat_Slerp(a, b, t) into the game's frame (16
// aligned) and copied; the a and b argument slots move on by 0x20, the weighted one takes t from *weights (on by 4).
// eax as the game leaves it
uint32_t NAL_PosOri_Blend(uint32_t esp, bool weighted) {
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    if (!weighted) {
        const float t0 = at<float>(esp, 0x14);
        const float omt0 = g(0x0083EB20) - t0;
        set(2, omt0);
        set(5, t0);
    }
    if (count <= 0) return uint32_t(count);
    const uint32_t frame = ((esp - 4) & ~0x0Fu) - 0x40;  // the game's esp after its pushes
    uint32_t dst = at<uint32_t>(esp, 8);
    for (int32_t n = count; n != 0; n--) {
        const uint32_t a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
        float t;
        if (weighted) {
            const uint32_t w = at<uint32_t>(esp, 0x14);
            const uint32_t p = at<uint32_t>(w, 0);
            t = at<float>(p, 0);
            at<uint32_t>(w, 0) = p + 4;
            const float omt = g(0x0083EB20) - t;
            const float px = at<float>(a, 0x10) * omt;
            const float qx = at<float>(b, 0x10) * t;
            const float py = at<float>(a, 0x14) * omt;
            const float pz = omt * at<float>(a, 0x18);
            const float qy = at<float>(b, 0x14) * t;
            const float x0 = px + qx;
            const float qz = t * at<float>(b, 0x18);
            const float y0 = py + qy;
            const float z0 = pz + qz;
            set(0, z0), set(1, qz), set(2, x0), set(3, y0), set(4, qx), set(5, qy);
            at<float>(dst, 0x10) = x0;
            at<float>(dst, 0x14) = y0;
            at<float>(dst, 0x18) = z0;
        } else {
            t = at<float>(esp, 0x14);
            const float omt = g(0x0083EB20) - t;
            const float px = at<float>(a, 0x10) * omt;
            const float qx = at<float>(b, 0x10) * t;
            const float py = at<float>(a, 0x14) * omt;
            const float pz = omt * at<float>(a, 0x18);
            const float qy = at<float>(b, 0x14) * t;
            const float qz = t * at<float>(b, 0x18);
            const float x0 = px + qx;
            const float y0 = py + qy;
            const float z0 = pz + qz;
            set(0, x0), set(1, y0), set(2, z0), set(3, qx), set(4, qy), set(5, qz);
            at<float>(dst, 0x10) = x0;
            at<float>(dst, 0x14) = y0;
            at<float>(dst, 0x18) = z0;
        }
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = frame;
        const uint32_t q = Call(0x0001C3B0, {frame + 0x30, a, b, Bits(t)});
        t_ctx->esp = saved;
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(dst, k * 4) = at<uint32_t>(q, k * 4);
        at<uint32_t>(esp, 0x0C) = a + 0x20;
        at<uint32_t>(esp, 0x10) = b + 0x20;
        dst += 0x20;
    }
    return 0;
}

// NAL_EntropyFloat3_DecodeChannelBlock (cdecl: dst, &stream, count, stride, -, block_scale, channel_scale, -; `esp`
// the entry esp): `n` components (dst + 4k, `stride` apart), each from a length-prefixed stream read by an entropy
// reader in the game's frame (k-th at esp - 0x10 * (n - k): {data, 0, 0xff, run 0}, its other bytes left as they are)
// through NAL_EntropyReader_DecodeFloats scaled by *block_scale * *channel_scale; each length kept in the low byte
// of &stream's argument slot. Returns the last length (the Float4 one: the stream)
uint32_t NAL_EntropyFloat3_DecodeChannelBlock(uint32_t esp, uint32_t n) {
    const uint32_t stream = at<uint32_t>(esp, 8);
    const uint32_t count = at<uint32_t>(esp, 0x0C), block = at<uint32_t>(esp, 0x18), channel = at<uint32_t>(esp, 0x1C);
    uint32_t length = 0;
    for (uint32_t k = 0; k < n; k++) {
        const uint32_t p = at<uint32_t>(stream, 0) + length;
        at<uint32_t>(stream, 0) = p;
        const uint8_t len = at<uint8_t>(p, 0);
        at<uint32_t>(stream, 0) = p + 1;
        auto& x = t_ctx->xmm;
        x[0].f[0] = at<float>(block, 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        const float v = x[0].f[0] * at<float>(channel, 0);
        x[0].f[0] = v;
        const uint32_t reader = esp - 0x10 * (n - k);
        at<uint32_t>(reader, 0) = p + 1;
        at<uint8_t>(esp, 8) = len;
        at<uint8_t>(reader, 4) = 0;
        at<uint8_t>(reader, 5) = 0xFF;
        at<uint16_t>(reader, 6) = 0;
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = esp - 0x10 * n - 0x10;
        CallRegs(0x0007CB10, {{&X86Context::ecx, reader}}, {at<uint32_t>(esp, 4) + k * 4, at<uint32_t>(esp, 0x10), count, Bits(v)});
        t_ctx->esp = saved;
        length = at<uint8_t>(esp, 8);
    }
    at<uint32_t>(stream, 0) += length;
    return n == 4 ? at<uint32_t>(stream, 0) : length;
}

// NAL_EntropyFloat3_DecodeFrames / NAL_EntropyFloat4_DecodeFrames: the readers' and dst cursors aligned to 4, the
// static streams aligned (B + 4, its first float the block scale); per active channel `n` components (dst + 4k)
// each decoded by its reader (the readers' cursor + 0x10k: NAL_EntropyReader_DecodeFloats, count floats `stride` apart, scaled by B's scale times stream
// A's value), the readers' cursor on by 0x10n and dst by 4n; stream A 4 per channel. The group
uint32_t NAL_EntropyFloat3_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t count, uint32_t stride,
                                        uint32_t n = 3) {
    AlignSlot(readers, 4);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    AlignSlot(dst, 4);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    return ForActiveChannels(context, [&] {
        const uint32_t va = at<uint32_t>(a, 0);
        const uint32_t d = at<uint32_t>(dst, 0);
        const uint32_t r = at<uint32_t>(readers, 0);
        auto& x = t_ctx->xmm;
        for (uint32_t k = 0; k < n; k++) {
            x[0].f[0] = at<float>(scale, 0);
            x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
            const float v = x[0].f[0] * at<float>(va, 0);
            x[0].f[0] = v;
            CallRegs(0x0007CB10, {{&X86Context::ecx, r + k * 0x10}}, {d + k * 4, stride, count, Bits(v)});
        }
        at<uint32_t>(readers, 0) += n * 0x10;
        at<uint32_t>(dst, 0) += n * 4;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
    });
}

// NAL_EntropyPosOri_DecodeFrames: the readers' and dst cursors aligned to 16, the static streams aligned (B + 4, its
// first float the block scale); per active channel the position (dst + 0x10/0x14/0x18) from the entropy readers at
// the readers' cursor + 0x40/0x50/0x60 (NAL_EntropyReader_DecodeFloats, scaled by B's scale times stream A's first
// value) and the quaternion (dst) from the quaternion reader at the cursor (NAL_QuatReader_DecodeFloatFrames, scaled
// by A's second value times B's scale), count values `stride` apart; the readers' cursor on by 0x70 and dst by 0x20;
// stream A 8 per channel. The trajectory one (NAL_EntropyTrajPosOri_DecodeFrames) then aligns B to 16 and moves it
// on by 0x20 per active channel. The group
uint32_t NAL_EntropyPosOri_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t count, uint32_t stride,
                                        bool traj = false) {
    AlignSlot(readers, 0x10);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    AlignSlot(dst, 0x10);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    if (traj) AlignSlot(b, 0x10);
    return ForActiveChannels(context, [&] {
        const uint32_t va = at<uint32_t>(a, 0);
        const uint32_t d = at<uint32_t>(dst, 0);
        const uint32_t r = at<uint32_t>(readers, 0);
        auto& x = t_ctx->xmm;
        for (uint32_t k = 0; k < 3; k++) {
            x[0].f[0] = at<float>(scale, 0);
            x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
            const float v = x[0].f[0] * at<float>(va, 0);
            x[0].f[0] = v;
            CallRegs(0x0007CB10, {{&X86Context::ecx, r + 0x40 + k * 0x10}}, {d + 0x10 + k * 4, stride, count, Bits(v)});
        }
        x[0].f[0] = at<float>(va, 4);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        const float q = x[0].f[0] * at<float>(scale, 0);
        x[0].f[0] = q;
        CallRegs(0x00084970, {{&X86Context::ecx, r}}, {d, stride, count, Bits(q)});
        at<uint32_t>(readers, 0) += 0x70;
        at<uint32_t>(dst, 0) += 0x20;
        if (traj) at<uint32_t>(b, 0) += 0x20;
    }, [&] {
        at<uint32_t>(a, 0) += 8;
    });
}

// NAL_EntropyPosOri_DecodeChannelBlock (cdecl: out, &stream, frames, stride, -, &block scale, ranges, -; `esp` the
// entry esp): the position (out + 0x10/0x14/0x18) from three length-prefixed streams, each read by an entropy
// reader in the game's frame (16 aligned below the saved ebp, 0x70/0x60/0x50 down: {data, 0, 0xff, run 0}, its other
// bytes left as they are) through NAL_EntropyReader_DecodeFloats scaled by *block scale * ranges[0]; then the
// quaternion (out) from the fourth by a quaternion reader there (0x40 down: NAL_QuatReader_Init and
// NAL_QuatReader_DecodeFloatFrames, ranges[1] * *block scale). Each length kept in the frame. Returns the last length
uint32_t NAL_EntropyPosOri_DecodeChannelBlock(uint32_t esp) {
    const uint32_t out = at<uint32_t>(esp, 4), stream = at<uint32_t>(esp, 8);
    const uint32_t frames = at<uint32_t>(esp, 0x0C), stride = at<uint32_t>(esp, 0x10);
    const uint32_t block = at<uint32_t>(esp, 0x18), ranges = at<uint32_t>(esp, 0x1C);
    const uint32_t frame = ((esp - 4) & ~0x0Fu) - 0x80;  // the game's esp after its pushes
    auto& x = t_ctx->xmm;
    auto set = [&](float v) {
        x[0].f[0] = v;
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    };
    // the callees see the game's registers (they save them in frames later calls read)
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = frame;
    uint32_t length = 0;
    for (uint32_t k = 0; k < 3; k++) {
        const uint32_t p = at<uint32_t>(stream, 0) + length;
        at<uint32_t>(stream, 0) = p;
        const uint8_t len = at<uint8_t>(p, 0);
        at<uint32_t>(stream, 0) = p + 1;
        set(at<float>(block, 0));
        const float v = x[0].f[0] * at<float>(ranges, 0);
        set(v);
        const uint32_t reader = frame + 0x10 + k * 0x10;
        at<uint8_t>(frame, 0x0F) = len;
        at<uint32_t>(reader, 0) = p + 1;
        at<uint8_t>(reader, 4) = 0;
        at<uint8_t>(reader, 5) = 0xFF;
        at<uint16_t>(reader, 6) = 0;
        CallRegs(0x0007CB10, {{&X86Context::ecx, reader}, {&X86Context::ebx, ranges}, {&X86Context::esi, stream}, {&X86Context::edi, block},
                  {&X86Context::ebp, esp - 4}}, {out + 0x10 + k * 4, stride, frames, Bits(v)});
        length = at<uint8_t>(frame, 0x0F);
    }
    const uint32_t p = at<uint32_t>(stream, 0) + length;
    at<uint32_t>(stream, 0) = p;
    const uint8_t len = at<uint8_t>(p, 0);
    at<uint32_t>(stream, 0) = p + 1;
    set(at<float>(ranges, 4));
    float v = x[0].f[0] * at<float>(block, 0);
    set(v);
    at<uint8_t>(frame, 0x0F) = len;
    CallRegs(0x000843C0, {{&X86Context::ecx, frame + 0x40}, {&X86Context::ebx, ranges}, {&X86Context::esi, stream}, {&X86Context::edi, block},
                  {&X86Context::ebp, esp - 4}}, {frames, Bits(v), p + 1, 0});
    set(at<float>(ranges, 4));
    v = x[0].f[0] * at<float>(block, 0);
    set(v);
    CallRegs(0x00084970, {{&X86Context::ecx, frame + 0x40}, {&X86Context::ebx, ranges}, {&X86Context::esi, stream}, {&X86Context::edi, block},
                  {&X86Context::ebp, esp - 4}}, {out, stride, frames, Bits(v)});
    t_ctx->esp = saved;
    length = at<uint8_t>(frame, 0x0F);
    at<uint32_t>(stream, 0) += length;
    return length;
}

// NAL_Packed16EntropyIKSpin_DecodeChannel (cdecl: readers, out, deltas, -, count, stride, -, &block scale, ranges,
// &flag): flag set: the quaternion (out + 8: NAL_QuatReader_DecodeFrames at the readers, scale ranges[4] * block)
// and three position words (out + 0x10/0x12/0x14: NAL_EntropyReader_DecodeShorts at readers + 0x80/0x90/0xa0, scale
// block * ranges[0], ranges[2] and ranges[1]); flag clear: two quaternions (out, out + 8: readers + 0/0x40). Both:
// the word at out + 0x16 from the next reader (+0xb0 / +0x80), scale ranges[3] * block, 5215.1 and 9.6e-5. eax as
// the game leaves it (the last decoder's)
uint32_t NAL_Packed16EntropyIKSpin_DecodeChannel(uint32_t readers, uint32_t out, uint32_t deltas, uint32_t count,
                                                 uint32_t stride, uint32_t block, uint32_t ranges, uint32_t flag) {
    auto& x = t_ctx->xmm;
    auto scale = [&](uint32_t first, uint32_t second) {
        x[0].f[0] = at<float>(first, 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        const float v = x[0].f[0] * at<float>(second, 0);
        x[0].f[0] = v;
        return Bits(v);
    };
    const bool set = at<uint8_t>(flag, 0) != 0;
    const uint32_t q = scale(ranges + 0x10, block);
    uint32_t last;
    if (set) {
        CallRegs(0x00086280, {{&X86Context::ecx, readers}}, {out + 8, stride, count, q, deltas});
        for (uint32_t k = 0; k < 3; k++) {
            const uint32_t r1 = at<uint32_t>(ranges, 4), r2 = at<uint32_t>(ranges, 8);
            const uint32_t v = scale(block, ranges);
            CallRegs(0x0008D6B0, {{&X86Context::ecx, readers + 0x80 + k * 0x10}}, {out + 0x10 + k * 2, stride, count, v, r2, r1, deltas});
        }
        last = readers + 0xB0;
    } else {
        CallRegs(0x00086280, {{&X86Context::ecx, readers}}, {out, stride, count, q, deltas});
        const uint32_t q2 = scale(ranges + 0x10, block);
        CallRegs(0x00086280, {{&X86Context::ecx, readers + 0x40}}, {out + 8, stride, count, q2, deltas});
        last = readers + 0x80;
    }
    const uint32_t w = scale(ranges + 0x0C, block);
    return CallRegs(0x0008D6B0, {{&X86Context::ecx, last}}, {out + 0x16, stride, count, w, 0x45A2F8E0, 0x38C910A4, deltas});
}

// NAL_Packed16EntropyIKSpin_BeginChannel (cdecl: reader, &stream, frames, -, &scale, block, &flag): byte-length-prefixed
// streams at the stream cursor, each length kept in the flag's argument slot. The first goes to NAL_QuatReader_Init
// (when the reader is not null: frames, the block's +0x10 times the scale, the data and 0); with the flag set, four
// entropy readers at +0x80..+0xB0 get the next four, else a second quaternion reader at +0x40 and one entropy reader
// at +0x80. The callees run at the game's esp. Returns the cursor
uint32_t NAL_Packed16EntropyIKSpin_BeginChannel(uint32_t esp, uint32_t ebp) {
    const uint32_t reader = at<uint32_t>(esp, 4), stream = at<uint32_t>(esp, 8), frames = at<uint32_t>(esp, 0x0C);
    const uint32_t scale = at<uint32_t>(esp, 0x14), block = at<uint32_t>(esp, 0x18);
    const bool flag = at<uint8_t>(at<uint32_t>(esp, 0x1C), 0) != 0;
    const uint32_t saved = t_ctx->esp;
    auto init = [&](uint32_t r, uint32_t data, uint32_t game_ebp) {
        auto& x = t_ctx->xmm;
        x[0].f[0] = at<float>(block, 0x10);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        const float v = x[0].f[0] * at<float>(scale, 0);
        x[0].f[0] = v;
        t_ctx->esp = esp - 0x10;
        CallRegs(0x000843C0, {{&X86Context::ecx, r}, {&X86Context::ebx, 0}, {&X86Context::esi, stream}, {&X86Context::edi, reader},
                              {&X86Context::ebp, game_ebp}}, {frames, Bits(v), data, 0});
        t_ctx->esp = saved;
    };
    // a length-prefixed stream: its length kept, the cursor past the length byte
    auto next = [&](bool keep) {
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint8_t length = at<uint8_t>(p, 0);
        if (keep) at<uint8_t>(esp, 0x1C) = length;
        at<uint32_t>(stream, 0) = p + 1;
        return length;
    };
    auto entropy = [&](uint32_t off) {
        const uint8_t length = next(false);
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint32_t r = reader + off;
        if (r != 0) {
            at<uint32_t>(r, 0) = p;
            at<uint8_t>(r, 4) = 0;
            at<uint8_t>(r, 5) = 0xFF;
            at<uint16_t>(r, 6) = 0;
        }
        at<uint32_t>(stream, 0) += length;
    };
    next(true);
    if (reader != 0) init(reader, at<uint32_t>(stream, 0), flag ? ebp : block);
    at<uint32_t>(stream, 0) += at<uint8_t>(esp, 0x1C);
    if (flag) {
        for (uint32_t off = 0x80; off <= 0xB0; off += 0x10) entropy(off);
    } else {
        next(true);
        if (reader + 0x40 != 0) init(reader + 0x40, at<uint32_t>(stream, 0), block);
        at<uint32_t>(stream, 0) += at<uint8_t>(esp, 0x1C);
        entropy(0x80);
    }
    return at<uint32_t>(stream, 0);
}

// NAL_Float1_Blend / NAL_Float1_BlendWeighted (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp): count
// floats a * (1 - t) + b * t (SSE) into dst, t from the weights' cursor (on by 4 per float) for the weighted one.
// From four on the game unrolls by four, its loop state in the argument slots. xmm0 1 - t (weighted: 1), xmm1 t
// (weighted: the last sum), then the last sum and term in xmm2 and xmm3 as the game leaves them. eax as the game
// leaves it
uint32_t NAL_Float1_Blend(uint32_t esp, bool weighted) {
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    const uint32_t dst = at<uint32_t>(esp, 8), a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
    const uint32_t weights = at<uint32_t>(esp, 0x14);
    float t = 0.0f, omt = 0.0f;
    set(0, g(0x0083EB20));
    if (!weighted) {
        t = at<float>(esp, 0x14);
        set(1, t);
        omt = x[0].f[0] - t;
        set(0, omt);
    }
    uint32_t passes = 0;
    if (count >= 4) {
        passes = ((uint32_t(count) - 4) >> 2) + 1;
        if (weighted) {
            at<uint32_t>(esp, 0x14) = dst - b;
            at<uint32_t>(esp, 0x0C) = a - dst;
            at<uint32_t>(esp, 0x10) = a - b;
        } else {
            at<uint32_t>(esp, 0x10) = a - dst;
        }
        at<uint32_t>(esp, 8) = passes * 4;
    }
    for (int32_t i = 0; i < count; i++) {
        const uint32_t o = uint32_t(i) * 4;
        const bool first = uint32_t(i) >= passes * 4 || (i & 3) == 0;
        float sum;
        if (weighted) {
            const uint32_t p = at<uint32_t>(weights, 0);
            const float wb = at<float>(p, 0) * at<float>(b + o, 0);
            const float omw = x[0].f[0] - at<float>(p, 0);
            const float wa = omw * at<float>(a + o, 0);
            sum = wa + wb;
            at<float>(dst + o, 0) = sum;
            at<uint32_t>(weights, 0) += 4;
            set(1, sum);
            set(2, wb);
        } else {
            const float bt = at<float>(b + o, 0) * t;
            const float at_ = omt * at<float>(a + o, 0);
            sum = bt + at_;
            at<float>(dst + o, 0) = sum;
            set(2, sum);
            set(3, first ? at_ : bt);
        }
    }
    if (weighted) return weights;
    return b + uint32_t(count > 0 ? count : 0) * 4;
}

// Byte3_ToQuat (in in ecx, out popped by the callee): the game's frame aligned to 16 below the saved ebp, 0x20 down
DECOMP_FUNC(00085060) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::Byte3_ToQuat(ctx.ecx, out, ((ctx.esp - 4) & ~0x0Fu) - 0x20);
    ctx.eax = out;
    ctx.esp += 4 + 4;
}

// NAL_Packed8Quat_DecodeFrames (stdcall: context, &dst, &readers, deltas, -, count, stride)
DECOMP_FUNC(00085AD0) {
    ctx.eax = decomp::NAL_Packed16Quat_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                    decomp::Arg(ctx, 3), decomp::Arg(ctx, 5), decomp::Arg(ctx, 6), 0,
                                                    ctx.esp + 0x0C, 1, 0x00085BA0, 3);
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyPosOri_BeginChannel (cdecl: readers, &stream, frames, -, &B start, A)
DECOMP_FUNC(000856E0) {
    ctx.eax = decomp::NAL_EntropyPosOri_BeginChannel(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 4), decomp::Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyTrajPosOri_DecodeBlock (stdcall: context, &data, stream, frames, stride); the index a local 8 below the
// return address
DECOMP_FUNC(00085930) {
    ctx.eax = decomp::NAL_Entropy_DecodeBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                              decomp::Arg(ctx, 4), 0x10, 0x00085480, 0x20, 8, ctx.esp - 8, 0x10, 0x20);
    ctx.esp += 4 + 0x14;
}

// NAL_EntropyFloat1_DecodeBlock (stdcall: context, &data, &stream, frames, stride)
DECOMP_FUNC(0007CF20) {
    ctx.eax = decomp::NAL_EntropyFloat1_DecodeBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                    decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), ctx.esp, ctx.esp + 8);
    ctx.esp += 4 + 0x14;
}

// NAL_Quat_Evaluate (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(00081B90) {
    ctx.eax = decomp::NAL_Raw_Evaluate(decomp::Arg(ctx, 0), 0, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                       decomp::Arg(ctx, 4), 0x10, 0x10);
    ctx.esp += 4 + 0x14;
}

// NAL_Packed8EntropyFloat3_DecodeFrames (stdcall: context, &dst, &readers, buffer, arg5, count, stride)
DECOMP_FUNC(0007E1A0) {
    ctx.eax = decomp::NAL_PackedEntropyFloat3_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                           decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                                           decomp::Arg(ctx, 6), ctx.esp + 0x0C, 0x0007E290, 3);
    ctx.esp += 4 + 0x1C;
}

// NAL_Packed8EntropyFloat4_DecodeFrames: the Float3 one with NAL_Packed8EntropyFloat4_DecodeChannelFrames, readers 0x40
DECOMP_FUNC(00080140) {
    ctx.eax = decomp::NAL_PackedEntropyFloat3_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                           decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                                           decomp::Arg(ctx, 6), ctx.esp + 0x0C, 0x00080230, 4, 0x40);
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyPosOri_Evaluate (stdcall: context, pose, &cursor, defaults, offsets); stream A's slot left in the
// context's argument slot
DECOMP_FUNC(00082750) {
    ctx.eax = decomp::NAL_Raw_Evaluate(decomp::Arg(ctx, 0), 0, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                       decomp::Arg(ctx, 4), 0x10, 0x20, 8, ctx.esp + 4);
    ctx.esp += 4 + 0x14;
}

// NAL_PosOri_Blend (stdcall: count, dst, a, b, t)
DECOMP_FUNC(0008C9E0) {
    ctx.eax = decomp::NAL_PosOri_Blend(ctx.esp, false);
    ctx.esp += 4 + 0x14;
}

// NAL_PosOri_BlendWeighted (stdcall: count, dst, a, b, &weights)
DECOMP_FUNC(0008CB10) {
    ctx.eax = decomp::NAL_PosOri_Blend(ctx.esp, true);
    ctx.esp += 4 + 0x14;
}

// NAL_TrajPosOri_ApplyWraps (cdecl: context, dst, current, wraps, skip, offsets)
DECOMP_FUNC(00082EE0) {
    ctx.eax = decomp::NAL_TrajPosOri_ApplyWraps(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyFloat3_DecodeChannelBlock (cdecl: dst, &stream, count, stride, -, block_scale, channel_scale, -)
DECOMP_FUNC(0007DE50) {
    ctx.eax = decomp::NAL_EntropyFloat3_DecodeChannelBlock(ctx.esp, 3);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16EntropyFloat4_DecodeFrames: the Float4 one with dst aligned to 2, the int16 decoder and dst 8 apart
DECOMP_FUNC(00080E20) {
    ctx.eax = decomp::NAL_PackedEntropyFloat3_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                           decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                                           decomp::Arg(ctx, 6), ctx.esp + 0x0C, 0x00080F20, 8, 0x40, 2,
                                                           ctx.esp + 8);
    ctx.esp += 4 + 0x1C;
}

// NAL_Packed16EntropyIKSpin_DecodeFrames (stdcall: context, &dst, &readers, deltas, -, count, stride)
DECOMP_FUNC(00083500) {
    ctx.eax = decomp::NAL_PackedEntropyFloat3_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                           decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                                           decomp::Arg(ctx, 6), ctx.esp + 0x0C, 0x0008D510, 0x1A, 0xC0, 2, 0,
                                                           0x10, 0x14, 1);
    ctx.esp += 4 + 0x1C;
}

// NAL_Packed8Quat_DecodeBlock (stdcall: context, &data, &stream, frames, stride)
DECOMP_FUNC(000860A0) {
    ctx.eax = decomp::NAL_PackedQuat_DecodeBlock(ctx.esp, 1, 0x00085BA0, 3);
    ctx.esp += 4 + 0x14;
}

// NAL_Packed16Quat_DecodeBlock (stdcall: context, &data, &stream, frames, stride)
DECOMP_FUNC(00086730) {
    ctx.eax = decomp::NAL_PackedQuat_DecodeBlock(ctx.esp, 2, 0x00086280, 8);
    ctx.esp += 4 + 0x14;
}

// NAL_EntropyTrajPosOri_Evaluate (stdcall: context, pose, &cursor, defaults, offsets); the index in the context's
// argument slot
DECOMP_FUNC(000830E0) {
    ctx.eax = decomp::NAL_Raw_Evaluate(decomp::Arg(ctx, 0), 0, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                       decomp::Arg(ctx, 4), 0x10, 0x20, 8, 0, 0x20, ctx.esp + 4);
    ctx.esp += 4 + 0x14;
}

// NAL_EntropyQuat_Evaluate (stdcall: context, pose, &cursor, defaults, offsets); defaults + offset left in the
// context's argument slot
DECOMP_FUNC(00081D40) {
    ctx.eax = decomp::NAL_Raw_Evaluate(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                       decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), 0x10, 0x10, 4);
    ctx.esp += 4 + 0x14;
}

// NAL_EntropyQuat_DecodeBlock (stdcall: context, &data, &stream, frames, stride)
DECOMP_FUNC(00084E10) {
    ctx.eax = decomp::NAL_PackedQuat_DecodeBlock(ctx.esp, 0x10, 0x00084970, 0x10, false);
    ctx.esp += 4 + 0x14;
}

// NAL_EntropyTrajPosOri_ApplyWraps (cdecl: context, dst, current, wraps, skip, offsets)
DECOMP_FUNC(00083380) {
    ctx.eax = decomp::NAL_TrajPosOri_ApplyWraps(ctx.esp, true);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed8Quat_Evaluate (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(00084F30) {
    ctx.eax = decomp::NAL_Packed8Quat_Evaluate(ctx.esp);
    ctx.esp += 4 + 0x14;
}

// the packed entropy Evaluate slots (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(0007E8A0) {  // NAL_Packed8EntropyFloat3_Evaluate
    ctx.eax = decomp::NAL_PackedEntropyFloat_Evaluate(ctx.esp, 1, 3, 0x0C, 0x0007E9D0);
    ctx.esp += 4 + 0x14;
}

DECOMP_FUNC(0007F310) {  // NAL_Packed16EntropyFloat3_Evaluate
    ctx.eax = decomp::NAL_PackedEntropyFloat_Evaluate(ctx.esp, 2, 6, 0x0C, 0x0007F440);
    ctx.esp += 4 + 0x14;
}

DECOMP_FUNC(00080A00) {  // NAL_Packed8EntropyFloat4_Evaluate
    ctx.eax = decomp::NAL_PackedEntropyFloat_Evaluate(ctx.esp, 1, 4, 0x10, 0x00080B30);
    ctx.esp += 4 + 0x14;
}

DECOMP_FUNC(00081700) {  // NAL_Packed16EntropyFloat4_Evaluate
    ctx.eax = decomp::NAL_PackedEntropyFloat_Evaluate(ctx.esp, 2, 8, 0x10, 0x00081840);
    ctx.esp += 4 + 0x14;
}

// NAL_Packed16Quat_Evaluate (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(00082170) {
    ctx.eax = decomp::NAL_Packed8Quat_Evaluate(ctx.esp, 2, 8, 0x000822B0);
    ctx.esp += 4 + 0x14;
}

// NAL_EntropyFloat3_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(0007DC40) {
    ctx.eax = decomp::NAL_EntropyFloat3_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 5), decomp::Arg(ctx, 6));
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyFloat4_DecodeChannelBlock (cdecl: dst, &stream, count, stride, -, block_scale, channel_scale, -)
DECOMP_FUNC(0007FCB0) {
    ctx.eax = decomp::NAL_EntropyFloat3_DecodeChannelBlock(ctx.esp, 4);
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyFloat4_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(0007FA70) {
    ctx.eax = decomp::NAL_EntropyFloat3_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 5), decomp::Arg(ctx, 6), 4);
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyPosOri_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(00085240) {
    ctx.eax = decomp::NAL_EntropyPosOri_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 5), decomp::Arg(ctx, 6));
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyTrajPosOri_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(000857B0) {
    ctx.eax = decomp::NAL_EntropyPosOri_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 5), decomp::Arg(ctx, 6), true);
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyPosOri_DecodeChannelBlock (cdecl: out, &stream, frames, stride, -, &block scale, ranges, -)
DECOMP_FUNC(00085480) {
    ctx.eax = decomp::NAL_EntropyPosOri_DecodeChannelBlock(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the packed entropy DecodeChannelFrames (cdecl: readers, out, buffer, -, count, stride, -, &block scale, ranges, -)
DECOMP_FUNC(0007E290) {  // NAL_Packed8EntropyFloat3_DecodeChannelFrames
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelFrames(ctx.esp, 3, false);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007ECD0) {  // NAL_Packed16EntropyFloat3_DecodeChannelFrames
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelFrames(ctx.esp, 3, true);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00080230) {  // NAL_Packed8EntropyFloat4_DecodeChannelFrames
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelFrames(ctx.esp, 4, false);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00080F20) {  // NAL_Packed16EntropyFloat4_DecodeChannelFrames
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelFrames(ctx.esp, 4, true);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16EntropyIKSpin_DecodeChannel (cdecl: readers, out, deltas, -, count, stride, -, &block scale, ranges, &flag)
DECOMP_FUNC(0008D510) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_DecodeChannel(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                              decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), decomp::Arg(ctx, 7),
                                                              decomp::Arg(ctx, 8), decomp::Arg(ctx, 9));
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16EntropyIKSpin_BeginChannel (cdecl: reader, &stream, frames, -, &scale, block, &flag)
DECOMP_FUNC(00086920) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_BeginChannel(ctx.esp, ctx.ebp);
    decomp::ReturnCdecl(ctx);
}

// NAL_Float3_Blend (stdcall: count, dst, a, b, t)
DECOMP_FUNC(0008BAB0) {
    ctx.eax = decomp::NAL_Float_Blend(ctx.esp, 3);
    ctx.esp += 4 + 0x14;
}

// NAL_Float4_Blend (stdcall: count, dst, a, b, t)
DECOMP_FUNC(0008C0C0) {
    ctx.eax = decomp::NAL_Float_Blend(ctx.esp, 4);
    ctx.esp += 4 + 0x14;
}

// NAL_Float3_BlendWeighted (stdcall: count, dst, a, b, &weights)
DECOMP_FUNC(0008BD80) {
    ctx.eax = decomp::NAL_Float_BlendWeighted(ctx.esp, 3);
    ctx.esp += 4 + 0x14;
}

// NAL_Float4_BlendWeighted (stdcall: count, dst, a, b, &weights)
DECOMP_FUNC(0008C4A0) {
    ctx.eax = decomp::NAL_Float_BlendWeighted(ctx.esp, 4);
    ctx.esp += 4 + 0x14;
}

// NAL_Packed8EntropyFloat3_DecodeChannelBlock (cdecl: out, &stream, count, stride, -, &scale, ranges)
DECOMP_FUNC(0007E550) {
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelBlock(ctx.esp, 3, 1);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed8EntropyFloat4_DecodeChannelBlock (cdecl: out, &stream, count, stride, -, &scale, ranges)
DECOMP_FUNC(00080590) {
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelBlock(ctx.esp, 4, 1);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16EntropyFloat4_DecodeChannelBlock (cdecl: out, &stream, count, stride, -, &scale, ranges)
DECOMP_FUNC(00081290) {
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelBlock(ctx.esp, 4, 2);
    decomp::ReturnCdecl(ctx);
}

// NAL_Float1_Blend (stdcall: count, dst, a, b, t)
DECOMP_FUNC(0008B830) {
    ctx.eax = decomp::NAL_Float1_Blend(ctx.esp, false);
    ctx.esp += 4 + 0x14;
}

// NAL_Float1_BlendWeighted (stdcall: count, dst, a, b, &weights)
DECOMP_FUNC(0008B950) {
    ctx.eax = decomp::NAL_Float1_Blend(ctx.esp, true);
    ctx.esp += 4 + 0x14;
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

// the reader in ecx, dst, stride and count popped by the callee
DECOMP_FUNC(0007CEA0) {
    ctx.eax = decomp::NAL_EntropyReader_Decode(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x0C;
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
