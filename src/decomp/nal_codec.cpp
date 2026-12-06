// The NAL animation library's channel codecs: the channel classes' state, fixup and skip steps and the small
// value conversions they use.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

namespace {

// a cursor (in its slot) aligned up to `align`, then moved by `step` for each of the group's channels (+0x28, read
// again each time). The slot
uint32_t AlignAndStep(uint32_t group, uint32_t slot, uint32_t align, uint32_t step) {
    at<uint32_t>(slot, 0) = (at<uint32_t>(slot, 0) + align - 1) & ~(align - 1);
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(group, 0x28)); i++) at<uint32_t>(slot, 0) += step;
    return slot;
}

// the static data skip of the context {-, group, &stream A, &stream B}: B aligned to 4 plus 4, then A as
// AlignAndStep. &stream A
uint32_t SkipStaticAB(uint32_t context, uint32_t step) {
    const uint32_t b = at<uint32_t>(context, 0x0C);
    const uint32_t a = at<uint32_t>(context, 0x08);
    at<uint32_t>(b, 0) = ((at<uint32_t>(b, 0) + 3) & ~3u) + 4;
    return AlignAndStep(at<uint32_t>(context, 0x04), a, 4, step);
}

void ClearUpper(int r) { t_ctx->xmm[r].u[1] = t_ctx->xmm[r].u[2] = t_ctx->xmm[r].u[3] = 0; }

}  // namespace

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

// a channel state copy: the destination cursor (dst_slot) and then the source cursor (src_slot) aligned up to
// `align`, the group's (+0x28) channels times `size` bytes copied (dwords, then the rest), both cursors moved past
// them. The byte count
uint32_t NAL_CopyChannelState(uint32_t group, uint32_t dst_slot, uint32_t src_slot, uint32_t align, uint32_t size) {
    if (align > 1) {
        at<uint32_t>(dst_slot, 0) = (at<uint32_t>(dst_slot, 0) + align - 1) & ~(align - 1);
        at<uint32_t>(src_slot, 0) = (at<uint32_t>(src_slot, 0) + align - 1) & ~(align - 1);
    }
    const uint32_t n = at<uint32_t>(group, 0x28) * size;
    uint32_t src = at<uint32_t>(src_slot, 0), dst = at<uint32_t>(dst_slot, 0);
    for (uint32_t i = 0; i < n / 4; i++, src += 4, dst += 4) at<uint32_t>(dst, 0) = at<uint32_t>(src, 0);
    for (uint32_t i = 0; i < (n & 3); i++, src++, dst++) at<uint8_t>(dst, 0) = at<uint8_t>(src, 0);
    at<uint32_t>(dst_slot, 0) += n;
    at<uint32_t>(src_slot, 0) += n;
    return n;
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

// NAL_Packed16EntropyIKSpin_Blend: count (first argument) channels of 0x50 bytes blended by
// NAL_Packed16EntropyIKSpin_Lerp (eax the fourth argument's, ecx the third's, then the second's, t and 1 - t), the
// three cursors moving together; the count's slot counts down. eax as the game leaves it
uint32_t NAL_Packed16EntropyIKSpin_Blend(uint32_t args) {
    auto& x = t_ctx->xmm;
    uint32_t eax = at<uint32_t>(args, 0);
    x[0].f[0] = g(0x0083EB20);
    ClearUpper(0);
    const float rest = x[0].f[0] - at<float>(args, 0x10);
    x[0].f[0] = rest;
    if (int32_t(eax) <= 0) return eax;
    uint32_t a = at<uint32_t>(args, 4), b = at<uint32_t>(args, 8), c = at<uint32_t>(args, 0x0C);
    const uint32_t t = at<uint32_t>(args, 0x10);
    do {
        CallRegs(0x0008CC40, {{&X86Context::eax, c}, {&X86Context::ecx, b}}, {a, t, Bits(rest)});
        a += 0x50, b += 0x50, c += 0x50;
        eax = at<uint32_t>(args, 0) - 1;
        at<uint32_t>(args, 0) = eax;
    } while (eax != 0);
    return eax;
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

namespace {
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
}  // namespace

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

namespace {
// the stack pointer set for the calls in a scope (the game's own depth, words it left there for a later call)
struct EspScope {
    uint32_t saved;
    EspScope() : saved(t_ctx->esp) {}
    ~EspScope() { t_ctx->esp = saved; }
    void Set(uint32_t esp) { t_ctx->esp = esp; }
    EspScope(const EspScope&) = delete;
    EspScope& operator=(const EspScope&) = delete;
};

// rotation+translation (a quaternion and a vector, 0x20 bytes) operations of the game (QuatTrans_Inverse, _Concat, _Power), each writing out; out
uint32_t QtInverse(uint32_t src, uint32_t out) { return CallReg(&X86Context::ecx, src, 0x0008D730, {out}); }
uint32_t QtConcat(uint32_t out, uint32_t a, uint32_t b) { return Call(0x0001CAE0, {out, a, b}); }
uint32_t QtPower(uint32_t out, uint32_t src, uint32_t n) { return Call(0x0008D7E0, {out, src, n}); }
}  // namespace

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

}  // namespace decomp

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

// NAL_Float3_Fixup: group, cursor slot and one more popped; the cursor aligned to 4, then 12 per channel
DECOMP_FUNC(0007D700) {
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 4, 0x0C);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 0x0C;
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

// five arguments popped by the callee (the count's slot reused)
DECOMP_FUNC(0008D1E0) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_Blend(ctx.esp + 4);
    ctx.esp += 4 + 0x14;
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

DECOMP_FUNC(0007BE40) {
    ctx.eax = 0x0C;  // value size of the Float3 classes
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BE60) {
    ctx.eax = 4;  // alignment of the 4-aligned classes
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BE90) {
    ctx.eax = 0x20;  // value size of the position+orientation class
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BEC0) {
    ctx.eax = 0x10;  // value size (and alignment) of the 16-aligned classes
    decomp::ReturnCdecl(ctx);
}

// the cursor helpers (stdcall, the cursor's slot; the slot in eax): moved by 8, 4 or 0x20, or aligned to 16 or 4
DECOMP_FUNC(0007D250) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::at<uint32_t>(ctx.eax, 0) += 8;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0007DB60) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::at<uint32_t>(ctx.eax, 0) += 4;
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

// the FreeState / Fixup slots (stdcall: group, cursor slot[, -]): the cursor aligned, then stepped per channel;
// the slot in eax
DECOMP_FUNC(0007DAD0) {  // NAL_Float3_FreeState: aligned to 4, 12 per channel
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 4, 0x0C);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 8;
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

// the InitState slots (stdcall: group, cursor slot): the cursor aligned, then moved over the channels' state at
// once (the group's +0x28 times the size); eax the new cursor (12-byte Float3) or the aligned start
DECOMP_FUNC(0007DAB0) {  // NAL_Float3_InitState
    const uint32_t slot = decomp::Arg(ctx, 1);
    const uint32_t aligned = (decomp::at<uint32_t>(slot, 0) + 3) & ~3u;
    decomp::at<uint32_t>(slot, 0) = aligned;
    ctx.edx = decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0x28) * 3;
    ctx.eax = aligned + ctx.edx * 4;
    decomp::at<uint32_t>(slot, 0) = ctx.eax;
    ctx.ecx = slot;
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

namespace decomp {

namespace {

uint32_t Align(uint32_t v, uint32_t a) { return (v + a - 1) & ~(a - 1); }
void AlignSlot(uint32_t slot, uint32_t a) { at<uint32_t>(slot, 0) = Align(at<uint32_t>(slot, 0), a); }

// the channels of the context's group ({clip, group, &stream A, &stream B}; the group's +0x28 count, read again
// after each channel): active() for each one whose bit (the group's +0x24 plus the index) is set in the clip's
// +0x54 bit table, then always(). The group
template <class A, class B>
uint32_t ForActiveChannels(uint32_t context, A&& active, B&& always) {
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        const int32_t bit = int32_t(at<uint32_t>(group, 0x24) + uint32_t(i));
        const int32_t word = (bit + ((bit >> 31) & 0x1F)) >> 5;
        const uint32_t table = at<uint32_t>(at<uint32_t>(context, 0), 0x54);
        if (at<uint32_t>(table, uint32_t(word) * 4) & (1u << (uint32_t(bit) & 0x1F))) active();
        always();
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}

template <class A>
uint32_t ForActiveChannels(uint32_t context, A&& active) {
    return ForActiveChannels(context, active, [] {});
}

// stream B (the context's +0x0c slot) aligned to 4 plus 4, stream A (+0x08) aligned to 4. Stream A's slot
uint32_t AlignStaticAB(uint32_t context) {
    const uint32_t b = at<uint32_t>(context, 0x0C);
    const uint32_t a = at<uint32_t>(context, 0x08);
    at<uint32_t>(b, 0) = Align(at<uint32_t>(b, 0), 4) + 4;
    AlignSlot(a, 4);
    return a;
}

}  // namespace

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

// the SkipCachedFrame slots: the cursor aligned (align 1: not at all), then moved by `step` per active channel.
// The group
uint32_t NAL_SkipCachedFrame(uint32_t context, uint32_t cursor, uint32_t align, uint32_t step) {
    if (align > 1) AlignSlot(cursor, align);
    return ForActiveChannels(context, [&] { at<uint32_t>(cursor, 0) += step; });
}

// the SkipBlock slots: the cursor aligned to `cursor_align`; per active channel the stream aligned to
// `stream_align` and moved over `frames` values of `size` bytes, then the cursor moved by `step`. The group
uint32_t NAL_SkipBlock(uint32_t context, uint32_t cursor, uint32_t stream, uint32_t frames, uint32_t cursor_align,
                       uint32_t stream_align, uint32_t size, uint32_t step) {
    AlignSlot(cursor, cursor_align);
    return ForActiveChannels(context, [&] {
        at<uint32_t>(stream, 0) = Align(at<uint32_t>(stream, 0), stream_align) + frames * size;
        at<uint32_t>(cursor, 0) += step;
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

// NAL_Packed8Quat_SkipBlock / NAL_EntropyQuat_SkipBlock / NAL_Packed16Quat_SkipBlock: the cursor aligned (align
// 1: not at all), the static streams aligned (B + 4); per active channel one byte-length-prefixed stream skipped at
// the stream cursor, the cursor on by `step`; stream A 4 per channel. The group
uint32_t NAL_QuatStream_SkipBlock(uint32_t context, uint32_t dst, uint32_t stream, uint32_t align, uint32_t step) {
    if (align > 1) AlignSlot(dst, align);
    const uint32_t a = AlignStaticAB(context);
    return ForActiveChannels(context, [&] {
        const uint32_t p = at<uint32_t>(stream, 0);
        at<uint32_t>(stream, 0) = at<uint8_t>(p, 0) + p + 1;
        at<uint32_t>(dst, 0) += step;
    }, [&] { at<uint32_t>(a, 0) += 4; });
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

}  // namespace decomp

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

DECOMP_FUNC(0007E140) {
    ctx.eax = decomp::NAL_CopyChannelState(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 4, 0x0C);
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

// the SkipCachedFrame slots (stdcall: context, &cursor): cursor alignment and bytes per active channel
#define NAL_SKIP_CACHED(addr, align, step)                                                         \
    DECOMP_FUNC(addr) {                                                                            \
        ctx.eax = decomp::NAL_SkipCachedFrame(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), align, step); \
        ctx.esp += 4 + 8;                                                                          \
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
#undef NAL_SKIP_CACHED

// the SkipBlock slots (stdcall: context, &cursor, &stream, frames)
#define NAL_SKIP_BLOCK(addr, cursor_align, stream_align, size, step)                                              \
    DECOMP_FUNC(addr) {                                                                                           \
        ctx.eax = decomp::NAL_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), \
                                        cursor_align, stream_align, size, step);                                  \
        ctx.esp += 4 + 0x10;                                                                                      \
    }
NAL_SKIP_BLOCK(0007D940, 4, 4, 0x0C, 0x0C)        // NAL_Float3_SkipBlock
NAL_SKIP_BLOCK(0007F760, 4, 4, 0x10, 0x10)        // NAL_Float4_SkipBlock
NAL_SKIP_BLOCK(00081B10, 0x10, 4, 0x10, 0x10)     // NAL_Quat_SkipBlock
NAL_SKIP_BLOCK(00082500, 0x10, 0x10, 0x20, 0x20)  // NAL_PositionOrientation_SkipBlock
#undef NAL_SKIP_BLOCK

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

namespace decomp {

namespace {

// whether channel `ch` of the context's clip is active (set in the clip's +0x54 bit table)
bool ChannelActive(uint32_t context, uint32_t ch) {
    const int32_t bit = int32_t(ch);
    const int32_t word = (bit + ((bit >> 31) & 0x1F)) >> 5;
    const uint32_t table = at<uint32_t>(at<uint32_t>(context, 0), 0x54);
    return (at<uint32_t>(table, uint32_t(word) * 4) & (1u << (ch & 0x1F))) != 0;
}

void CopyWords(uint32_t dst, uint32_t src, uint32_t size) {
    for (uint32_t k = 0; k < size; k += 4) at<uint32_t>(dst, k) = at<uint32_t>(src, k);
}

}  // namespace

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

// the raw DecodeBlock slots: the data cursor aligned to `data_align`; per active channel the stream aligned to
// `stream_align` and `frames` values of `size` bytes copied from it to the data cursor's column, `stride` apart,
// then the data cursor on by `size`. The channel index in the data cursor's argument slot. The group
uint32_t NAL_DecodeBlock(uint32_t context, uint32_t data, uint32_t stream, uint32_t frames, uint32_t stride,
                         uint32_t data_align, uint32_t stream_align, uint32_t size, uint32_t counter) {
    AlignSlot(data, data_align);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        at<uint32_t>(stream, 0) = Align(at<uint32_t>(stream, 0), stream_align);
        uint32_t d = at<uint32_t>(data, 0);
        for (int32_t n = int32_t(frames); n > 0; n--, d += stride) {
            CopyWords(d, at<uint32_t>(stream, 0), size);
            at<uint32_t>(stream, 0) += size;
        }
        at<uint32_t>(data, 0) += size;
    }, [&] { at<uint32_t>(counter, 0) += 1; });
}

// the raw DecodeFrames slots: the readers' cursor aligned to 4, dst to `dst_align`; per active channel `count`
// values of `size` bytes from its reader (a cursor at the readers' cursor) to the dst column, `stride` apart, the
// readers' cursor on by 4 and dst by `size`. The channel index in the readers' argument slot. The group
uint32_t NAL_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t count, uint32_t stride,
                          uint32_t dst_align, uint32_t size, uint32_t counter) {
    AlignSlot(readers, 4);
    AlignSlot(dst, dst_align);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        uint32_t d = at<uint32_t>(dst, 0);
        const uint32_t reader = at<uint32_t>(readers, 0);
        for (int32_t n = int32_t(count); n > 0; n--, d += stride) {
            CopyWords(d, at<uint32_t>(reader, 0), size);
            at<uint32_t>(reader, 0) += size;
        }
        at<uint32_t>(readers, 0) += 4;
        at<uint32_t>(dst, 0) += size;
    }, [&] { at<uint32_t>(counter, 0) += 1; });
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

// NAL_EntropyFloat3_SkipBlock: the cursor aligned to 4, the static streams aligned (B + 4); per active channel
// three prefixed streams skipped at the stream cursor and the cursor on by 0x0c; stream A 4 per channel. The
// channel index in the context's argument slot. The group
uint32_t NAL_EntropyFloat3_SkipBlock(uint32_t context, uint32_t context_slot, uint32_t cursor, uint32_t stream) {
    AlignSlot(cursor, 4);
    const uint32_t a = AlignStaticAB(context);
    at<uint32_t>(context_slot, 0) = 0;
    return ForActiveChannels(context, [&] {
        for (int k = 0; k < 3; k++) {
            const uint32_t p = at<uint32_t>(stream, 0);
            at<uint32_t>(stream, 0) = at<uint8_t>(p, 0) + p + 1;
        }
        at<uint32_t>(cursor, 0) += 0x0C;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
        at<uint32_t>(context_slot, 0) += 1;
    });
}

// NAL_EntropyFloat1_DecodeFrames / NAL_EntropyQuat_DecodeFrames: the readers' and dst cursors aligned to 4 (16), the static streams aligned (B + 4,
// its first float the scale); per active channel `count` floats decoded by the reader at the readers' cursor
// (`decoder`, NAL_EntropyReader_DecodeFloats or NAL_QuatReader_DecodeFloatFrames, scaled by stream A's value times
// B's scale) to dst, `stride` apart, the readers' and dst cursors on; stream A 4 per channel. The channel index in the readers' argument slot. The group
uint32_t NAL_EntropyFloat1_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t count,
                                        uint32_t stride, uint32_t counter, uint32_t align, uint32_t decoder,
                                        uint32_t reader_step, uint32_t dst_step) {
    AlignSlot(readers, align);
    AlignSlot(dst, align);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        auto& x = t_ctx->xmm;
        x[0].f[0] = at<float>(at<uint32_t>(a, 0), 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        const float v = x[0].f[0] * at<float>(scale, 0);
        x[0].f[0] = v;
        CallRegs(decoder, {{&X86Context::ecx, at<uint32_t>(readers, 0)}}, {at<uint32_t>(dst, 0), stride, count, Bits(v)});
        at<uint32_t>(readers, 0) += reader_step;
        at<uint32_t>(dst, 0) += dst_step;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
        at<uint32_t>(counter, 0) += 1;
    });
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

// NAL_Float3_Evaluate / NAL_Quat_Evaluate / NAL_PositionOrientation_Evaluate: the cursor aligned to `align`; for each channel with an
// offset (>= 0, from the group's first channel) the cached `size` bytes (active: at the cursor, which moves on) or
// the defaults' at that offset copied to the pose at it (defaults + offset left in the context's argument slot, when
// given); an
// active channel without one only moves the cursor. With `a_step`, the static streams aligned first (B + 4; stream
// A's slot left in `a_slot`, when given) and stream A on by a_step per channel; with `b_step` too, B then aligned
// to 16 and on by b_step per active channel. The channel index (+ 1 after each) at `counter`, when given. The group
uint32_t NAL_Raw_Evaluate(uint32_t context, uint32_t context_slot, uint32_t pose, uint32_t cursor, uint32_t defaults,
                          uint32_t offsets, uint32_t align, uint32_t size, uint32_t a_step = 0, uint32_t a_slot = 0,
                          uint32_t b_step = 0, uint32_t counter = 0) {
    AlignSlot(cursor, align);
    const uint32_t a = at<uint32_t>(context, 0x08), b = at<uint32_t>(context, 0x0C);
    if (a_step) {
        AlignStaticAB(context);
        if (a_slot) at<uint32_t>(a_slot, 0) = a;
        if (b_step) AlignSlot(b, 0x10);
    }
    if (counter) at<uint32_t>(counter, 0) = 0;
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        if (int32_t(at<uint32_t>(offsets, (at<uint32_t>(group, 0x24) + uint32_t(i)) * 4)) >= 0) {
            const uint32_t ch = at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i);
            const uint32_t off = at<uint32_t>(offsets, ch * 4);
            if (context_slot) at<uint32_t>(context_slot, 0) = defaults + off;
            if (ChannelActive(context, ch)) {
                CopyWords(off + pose, at<uint32_t>(cursor, 0), size);
                at<uint32_t>(cursor, 0) += size;
                if (b_step) at<uint32_t>(b, 0) += b_step;
            } else {
                CopyWords(off + pose, context_slot ? at<uint32_t>(context_slot, 0) : defaults + off, size);
            }
        } else if (ChannelActive(context, at<uint32_t>(group, 0x24) + uint32_t(i))) {
            at<uint32_t>(cursor, 0) += size;
            if (b_step) at<uint32_t>(b, 0) += b_step;
        }
        if (a_step) at<uint32_t>(a, 0) += a_step;
        if (counter) at<uint32_t>(counter, 0) = uint32_t(i + 1);
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}

// the entropy DecodeBlock slots: the data cursor aligned to `align` (1: not at all), the static streams aligned (B
// + 4; stream A's old cursor kept, then B aligned to `b_align`); per active channel the class's DecodeChannelBlock
// (data cursor, stream, frames, stride, A's old cursor, B's aligned start, A, B), the data cursor on by `data_step`
// and B by `b_step`; stream A `a_step` per
// channel. The channel index at `counter`. The group
uint32_t NAL_Entropy_DecodeBlock(uint32_t context, uint32_t data, uint32_t stream, uint32_t frames, uint32_t stride,
                                 uint32_t align, uint32_t decoder, uint32_t data_step, uint32_t a_step, uint32_t counter,
                                 uint32_t b_align = 1, uint32_t b_step = 0) {
    if (align > 1) AlignSlot(data, align);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    const uint32_t start = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = start;
    const uint32_t old_a = at<uint32_t>(a, 0);
    at<uint32_t>(b, 0) = start + 4;
    AlignSlot(a, 4);
    if (b_align > 1) AlignSlot(b, b_align);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        Call(decoder, {at<uint32_t>(data, 0), stream, frames, stride, old_a, start, at<uint32_t>(a, 0), at<uint32_t>(b, 0)});
        at<uint32_t>(data, 0) += data_step;
        at<uint32_t>(b, 0) += b_step;
    }, [&] {
        at<uint32_t>(a, 0) += a_step;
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

}  // namespace decomp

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

// the DecodeBlock slots (stdcall: context, &data, &stream, frames, stride); the index in &data's slot
#define NAL_DECODE_BLOCK(addr, data_align, stream_align, size)                                                    \
    DECOMP_FUNC(addr) {                                                                                           \
        ctx.eax = decomp::NAL_DecodeBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), \
                                          decomp::Arg(ctx, 4), data_align, stream_align, size, ctx.esp + 8);       \
        ctx.esp += 4 + 0x14;                                                                                      \
    }
NAL_DECODE_BLOCK(0007D880, 4, 4, 0x0C)        // NAL_Float3_DecodeBlock
NAL_DECODE_BLOCK(00081A50, 0x10, 4, 0x10)     // NAL_Quat_DecodeBlock
NAL_DECODE_BLOCK(00082450, 0x10, 0x10, 0x20)  // NAL_PositionOrientation_DecodeBlock
#undef NAL_DECODE_BLOCK

// the DecodeFrames slots (stdcall: context, &dst, &readers, -, -, count, stride); the index in &readers' slot
#define NAL_DECODE_FRAMES(addr, dst_align, size)                                                                  \
    DECOMP_FUNC(addr) {                                                                                           \
        ctx.eax = decomp::NAL_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 5), \
                                           decomp::Arg(ctx, 6), dst_align, size, ctx.esp + 0x0C);                 \
        ctx.esp += 4 + 0x1C;                                                                                      \
    }
NAL_DECODE_FRAMES(0007D7C0, 4, 0x0C)     // NAL_Float3_DecodeFrames
NAL_DECODE_FRAMES(00081990, 0x10, 0x10)  // NAL_Quat_DecodeFrames
NAL_DECODE_FRAMES(000823A0, 0x10, 0x20)  // NAL_PositionOrientation_DecodeFrames
#undef NAL_DECODE_FRAMES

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

// NAL_EntropyFloat3_SkipBlock (stdcall: context, &cursor, &stream, -)
DECOMP_FUNC(0007DF70) {
    ctx.eax = decomp::NAL_EntropyFloat3_SkipBlock(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x10;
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

// the entropy DecodeBlock slots (stdcall: context, &data, stream, frames, stride); the channel index in &data's slot
// (Packed8EntropyFloat3: a local, 8 below the return address)
#define NAL_ENTROPY_DECODE_BLOCK(addr, align, decoder, data_step, a_step, counter)                                \
    DECOMP_FUNC(addr) {                                                                                           \
        ctx.eax = decomp::NAL_Entropy_DecodeBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),    \
                                                  decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), align, decoder, data_step, \
                                                  a_step, counter);                                               \
        ctx.esp += 4 + 0x14;                                                                                      \
    }
NAL_ENTROPY_DECODE_BLOCK(0007E480, 1, 0x0007E550, 3, 0x0C, ctx.esp - 8)        // NAL_Packed8EntropyFloat3_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(0007DD80, 4, 0x0007DE50, 0x0C, 4, ctx.esp + 8)        // NAL_EntropyFloat3_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(0007EED0, 2, 0x0007EFA0, 6, 0x0C, ctx.esp + 8)        // NAL_Packed16EntropyFloat3_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(0007FBE0, 4, 0x0007FCB0, 0x10, 4, ctx.esp + 8)        // NAL_EntropyFloat4_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(000811C0, 2, 0x00081290, 8, 0x0C, ctx.esp + 8)        // NAL_Packed16EntropyFloat4_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(000853B0, 0x10, 0x00085480, 0x20, 8, ctx.esp + 8)     // NAL_EntropyPosOri_DecodeBlock
#undef NAL_ENTROPY_DECODE_BLOCK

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

namespace decomp {

namespace {

// shufps: lanes 0-1 from a, 2-3 from b, by the two-bit fields of imm
X86Xmm Shufps(const X86Xmm& a, const X86Xmm& b, uint32_t imm) {
    X86Xmm r;
    r.u[0] = a.u[imm & 3];
    r.u[1] = a.u[(imm >> 2) & 3];
    r.u[2] = b.u[(imm >> 4) & 3];
    r.u[3] = b.u[(imm >> 6) & 3];
    return r;
}

X86Xmm Vec(uint32_t addr) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = at<uint32_t>(addr, uint32_t(i) * 4);
    return r;
}

}  // namespace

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

// NAL_Packed8EntropyFloat3_DecodeFrames: the readers' cursor aligned to 4, the static streams aligned (B + 4, its
// first float the block scale; stream A's unaligned start kept); per active channel NAL_Packed8EntropyFloat3_
// DecodeChannelFrames (`channel`: reader, dst, buffer, arg5, count, stride, A's start, block scale, A, B), the readers'
// cursor on by `reader_step` and dst by `dst_step`; stream A 12 per channel. The channel index in the readers' argument slot.
// The int16 ones align dst to `dst_align` first and keep the block scale in dst's argument slot; the IK spin one
// aligns the readers to 16, moves stream B on by `b_step` per active channel and A by `a_step`. The group
uint32_t NAL_PackedEntropyFloat3_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t buffer,
                                              uint32_t arg5, uint32_t count, uint32_t stride, uint32_t counter,
                                              uint32_t channel, uint32_t dst_step, uint32_t reader_step = 0x30,
                                              uint32_t dst_align = 1, uint32_t scale_slot = 0, uint32_t reader_align = 4,
                                              uint32_t a_step = 0x0C, uint32_t b_step = 0) {
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    AlignSlot(readers, reader_align);
    if (dst_align > 1) AlignSlot(dst, dst_align);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale;
    const uint32_t a_start = at<uint32_t>(a, 0);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    if (scale_slot) at<uint32_t>(scale_slot, 0) = scale;
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        Call(channel, {at<uint32_t>(readers, 0), at<uint32_t>(dst, 0), buffer, arg5, count, stride, a_start, scale,
                       at<uint32_t>(a, 0), at<uint32_t>(b, 0)});
        at<uint32_t>(readers, 0) += reader_step;
        at<uint32_t>(dst, 0) += dst_step;
        if (b_step) at<uint32_t>(b, 0) += b_step;
    }, [&] {
        at<uint32_t>(a, 0) += a_step;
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

// NAL_TrajPosOri_ApplyWraps (cdecl: context, dst, current, wraps, skip, offsets; `esp` the entry esp): stream B
// aligned to 16 (its and A's old cursors kept); per active channel with an offset (>= 0) NAL_Trajectory_
// AccumulateRoot2 (dst + offset, current + offset, wraps, A's start, B's start, A, B, skip), then B on by 0x20 per
// active channel. Stream A's slot left in the context's argument slot. The entropy one (NAL_EntropyTrajPosOri_
// ApplyWraps) first aligns the static streams (B + 4: its aligned start passed for B's; A's start before its
// alignment), calls NAL_Trajectory_AccumulateRoot and moves A on by 8 per channel. The group
uint32_t NAL_TrajPosOri_ApplyWraps(uint32_t esp, bool entropy = false) {
    const uint32_t context = at<uint32_t>(esp, 4);
    const uint32_t a = at<uint32_t>(context, 0x08), b = at<uint32_t>(context, 0x0C);
    uint32_t a_start, b_start;
    if (entropy) {
        b_start = Align(at<uint32_t>(b, 0), 4);
        at<uint32_t>(b, 0) = b_start;
        a_start = at<uint32_t>(a, 0);
        at<uint32_t>(b, 0) = b_start + 4;
        AlignSlot(a, 4);
        at<uint32_t>(esp, 4) = a;
    } else {
        at<uint32_t>(esp, 4) = a;
        a_start = at<uint32_t>(a, 0);
        b_start = at<uint32_t>(b, 0);
    }
    at<uint32_t>(b, 0) = Align(at<uint32_t>(b, 0), 0x10);
    at<uint32_t>(esp - 4, 0) = a_start;
    at<uint32_t>(esp - 8, 0) = b_start;
    const uint32_t offsets = at<uint32_t>(esp, 0x18);
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        const uint32_t ch = at<uint32_t>(group, 0x24) + uint32_t(i);
        if (int32_t(at<uint32_t>(offsets, ch * 4)) >= 0 && ChannelActive(context, ch)) {
            const uint32_t off = at<uint32_t>(offsets, (at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i)) * 4);
            // the game's esp (its frame's temporaries feed the callee's never-written w)
            const uint32_t saved = t_ctx->esp;
            t_ctx->esp = esp - 0x18;
            Call(entropy ? 0x0008D3F0 : 0x0008D2D0, {at<uint32_t>(esp, 8) + off, at<uint32_t>(esp, 0x0C) + off, at<uint32_t>(esp, 0x10), a_start,
                              b_start, at<uint32_t>(a, 0), at<uint32_t>(b, 0), at<uint32_t>(esp, 0x14)});
            t_ctx->esp = saved;
        }
        if (ChannelActive(context, at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i))) at<uint32_t>(b, 0) += 0x20;
        if (entropy) at<uint32_t>(a, 0) += 8;
        group = at<uint32_t>(context, 0x04);
    }
    return group;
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

// NAL_Packed16Quat_DecodeBlock / NAL_Packed8Quat_DecodeBlock (stdcall: context, &data, &stream, frames, stride; `esp`
// the entry esp): the data cursor aligned to `dst_align` (1: not at all), the static streams aligned (B + 4, its first
// float the scale); per active channel a quaternion reader in the game's frame (16 aligned, 0x40 below the saved
// ebp) set up on the byte-length-prefixed stream (NAL_QuatReader_Init: frames, stream A's value times B's scale, the
// data, 0) and decoded to the data cursor (`decoder`: frames quaternions, stride apart, the same scale, the shared
// deltas at 0x00906820; NAL_EntropyQuat_DecodeBlock's float decoder takes none), the stream moved past it and the data cursor on by `dst_step`; stream A 4 per channel. The
// group
uint32_t NAL_PackedQuat_DecodeBlock(uint32_t esp, uint32_t dst_align, uint32_t decoder, uint32_t dst_step,
                                    bool deltas = true) {
    const uint32_t context = at<uint32_t>(esp, 4), data = at<uint32_t>(esp, 8), stream = at<uint32_t>(esp, 0x0C);
    const uint32_t frames = at<uint32_t>(esp, 0x10), stride = at<uint32_t>(esp, 0x14);
    const uint32_t frame = ((esp - 4) & ~0x0Fu) - 0x60;  // the game's esp after its pushes
    const uint32_t reader = frame + 0x20;
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    if (dst_align > 1) AlignSlot(data, dst_align);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    return ForActiveChannels(context, [&] {
        const uint32_t va = at<uint32_t>(a, 0);
        const uint32_t d = at<uint32_t>(data, 0);
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint8_t length = at<uint8_t>(p, 0);
        at<uint32_t>(stream, 0) = p + 1;
        auto& x = t_ctx->xmm;
        x[0].f[0] = at<float>(va, 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        float v = x[0].f[0] * at<float>(scale, 0);
        x[0].f[0] = v;
        at<uint32_t>(frame, 0x1C) = d;
        at<uint8_t>(frame, 0x13) = length;
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = frame;
        CallRegs(0x000843C0, {{&X86Context::ecx, reader}}, {frames, Bits(v), p + 1, 0});
        x[0].f[0] = at<float>(va, 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        v = x[0].f[0] * at<float>(scale, 0);
        x[0].f[0] = v;
        if (deltas) {
            CallRegs(decoder, {{&X86Context::ecx, reader}}, {at<uint32_t>(frame, 0x1C), stride, frames, Bits(v), 0x00906820});
        } else {
            CallRegs(decoder, {{&X86Context::ecx, reader}}, {at<uint32_t>(frame, 0x1C), stride, frames, Bits(v)});
        }
        t_ctx->esp = saved;
        at<uint32_t>(stream, 0) += at<uint8_t>(frame, 0x13);
        at<uint32_t>(data, 0) += dst_step;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
    });
}

// NAL_Packed8Quat_Evaluate / NAL_Packed16Quat_Evaluate (stdcall: context, pose, &cursor, defaults, offsets; `esp`
// the entry esp): the cursor aligned to `align` (1: not at all), the static streams aligned (B + 4); for each channel with an offset (>= 0) the cached three bytes at the cursor (active:
// `decoder`, Byte3_ToQuat or Short4_ToQuat, into the game's frame, 16 aligned, 0x10 below the saved ebp, the
// cursor on by `step`) or the default
// quaternion at that offset copied to the pose at it; an active channel without one only moves the cursor; stream A
// 4 per channel. The group
uint32_t NAL_Packed8Quat_Evaluate(uint32_t esp, uint32_t align = 1, uint32_t step = 3, uint32_t decoder = 0x00085060) {
    const uint32_t context = at<uint32_t>(esp, 4), pose = at<uint32_t>(esp, 8), cursor = at<uint32_t>(esp, 0x0C);
    const uint32_t defaults = at<uint32_t>(esp, 0x10), offsets = at<uint32_t>(esp, 0x14);
    const uint32_t frame = ((esp - 4) & ~0x0Fu) - 0x30;  // the game's esp after its pushes
    if (align > 1) AlignSlot(cursor, align);
    const uint32_t a = at<uint32_t>(context, 0x08);
    AlignStaticAB(context);
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        if (int32_t(at<uint32_t>(offsets, (at<uint32_t>(group, 0x24) + uint32_t(i)) * 4)) >= 0) {
            const uint32_t ch = at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i);
            const uint32_t off = at<uint32_t>(offsets, ch * 4);
            if (ChannelActive(context, ch)) {
                const uint32_t saved = t_ctx->esp;
                t_ctx->esp = frame;
                CallRegs(decoder, {{&X86Context::ecx, at<uint32_t>(cursor, 0)}}, {frame + 0x20});
                t_ctx->esp = saved;
                CopyWords(off + pose, frame + 0x20, 0x10);
                at<uint32_t>(cursor, 0) += step;
            } else {
                CopyWords(off + pose, defaults + off, 0x10);
            }
        } else if (ChannelActive(context, at<uint32_t>(group, 0x24) + uint32_t(i))) {
            at<uint32_t>(cursor, 0) += step;
        }
        at<uint32_t>(a, 0) += 4;
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}

// NAL_Packed8/16EntropyFloat3/4_Evaluate (stdcall: context, pose, &cursor, defaults, offsets; `esp` the entry esp):
// the cursor aligned to `align` (1: not at all), the static streams aligned (B + 4, its first float the block
// scale; stream A's start kept); for each channel with an offset (>= 0) the cached value at the cursor (active:
// `decoder` (pose + offset, cursor, A's start, block scale, A, B), the cursor on by `step`) or the `size`-byte
// default at that offset copied to the pose at it; an active channel without one only moves the cursor; stream A 12
// per channel. The channel index (+ 1 after each) in the context's argument slot. The group
uint32_t NAL_PackedEntropyFloat_Evaluate(uint32_t esp, uint32_t align, uint32_t step, uint32_t size, uint32_t decoder) {
    const uint32_t context = at<uint32_t>(esp, 4), pose = at<uint32_t>(esp, 8), cursor = at<uint32_t>(esp, 0x0C);
    const uint32_t defaults = at<uint32_t>(esp, 0x10), offsets = at<uint32_t>(esp, 0x14);
    if (align > 1) AlignSlot(cursor, align);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale;
    const uint32_t a_start = at<uint32_t>(a, 0);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    at<uint32_t>(esp, 4) = 0;
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        if (int32_t(at<uint32_t>(offsets, (at<uint32_t>(group, 0x24) + uint32_t(i)) * 4)) >= 0) {
            const uint32_t ch = at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i);
            const uint32_t off = at<uint32_t>(offsets, ch * 4);
            if (ChannelActive(context, ch)) {
                Call(decoder, {off + pose, at<uint32_t>(cursor, 0), a_start, scale, at<uint32_t>(a, 0), at<uint32_t>(b, 0)});
                at<uint32_t>(cursor, 0) += step;
            } else {
                CopyWords(off + pose, defaults + off, size);
            }
        } else if (ChannelActive(context, at<uint32_t>(group, 0x24) + uint32_t(i))) {
            at<uint32_t>(cursor, 0) += step;
        }
        at<uint32_t>(a, 0) += 0x0C;
        at<uint32_t>(esp, 4) = uint32_t(i + 1);
        group = at<uint32_t>(context, 0x04);
    }
    return group;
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

// NAL_Packed8/16EntropyFloat3/4_DecodeChannelFrames (cdecl: readers, out, buffer, -, count, stride, -, &block scale,
// ranges, -; `esp` the entry esp): per component k (`n` of them) count floats decoded to the buffer by the k-th
// entropy reader (NAL_EntropyReader_DecodeFloats, 4 apart, scale *block scale * ranges[0]), each then
// (v + ranges[1]) * ranges[2] clamped to the `wide` (int16) or int8 range and truncated to out + k (+ 2k), `stride`
// apart. The original keeps ranges[1], ranges[2] and the buffer cursor in its buffer, count and ranges argument
// slots; those writes are reproduced. eax as the game leaves it (the last decoder's)
uint32_t NAL_PackedEntropyFloat_DecodeChannelFrames(uint32_t esp, uint32_t n, bool wide) {
    const uint32_t readers = at<uint32_t>(esp, 4), out = at<uint32_t>(esp, 8), buffer = at<uint32_t>(esp, 0x0C);
    const uint32_t count = at<uint32_t>(esp, 0x14), block = at<uint32_t>(esp, 0x20), ranges = at<uint32_t>(esp, 0x24);
    const uint32_t elem = wide ? 2 : 1;
    const float lo = wide ? g(0x007C240C) : g(0x0083ED84), hi = wide ? g(0x0083F258) : g(0x0083ED88);
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    uint32_t eax = 0;
    for (uint32_t k = 0; k < n; k++) {
        const bool last = k == n - 1;
        const float r1 = at<float>(ranges, 4), r2 = at<float>(ranges, 8);
        uint32_t r1_at = 0, r2_at = 0;  // the slots the loop reads them from (0: the game's locals)
        if (k == 0) {
        } else if (!last) {
            at<float>(esp, 0x0C) = r1;
            at<float>(esp, 0x14) = r2;
            r1_at = esp + 0x0C, r2_at = esp + 0x14;
        } else {
            at<float>(esp, 0x24) = r1;
            at<float>(esp, 0x0C) = r2;
            r1_at = esp + 0x24, r2_at = esp + 0x0C;
        }
        set(0, at<float>(block, 0));
        const float v = x[0].f[0] * at<float>(ranges, 0);
        set(0, v);
        if (!last) at<uint32_t>(esp, 0x24) = buffer;
        eax = CallRegs(0x0007CB10, {{&X86Context::ecx, readers + k * 0x10}}, {buffer, 4, count, Bits(v)});
        uint32_t dst = out + k * elem;
        uint32_t cursor = buffer;
        for (uint32_t m = count; m != 0; m--) {
            const uint32_t src = last ? cursor : at<uint32_t>(esp, 0x24);
            const float add = r1_at ? at<float>(r1_at, 0) : r1;
            const float mul = r2_at ? at<float>(r2_at, 0) : r2;
            float s;
            if (last && n == 4) s = add + at<float>(src, 0);
            else s = at<float>(src, 0) + add;
            const float y = s * mul;
            set(0, y);
            set(1, lo);
            if (lo > y) {
                if (wide) at<uint16_t>(dst, 0) = 0x8001; else at<uint8_t>(dst, 0) = 0x81;
            } else if (y > hi) {
                if (wide) at<uint16_t>(dst, 0) = 0x7FFF; else at<uint8_t>(dst, 0) = 0x7F;
            } else {
                const int32_t t = sse_cvtt(y);
                if (wide) at<uint16_t>(dst, 0) = uint16_t(t); else at<uint8_t>(dst, 0) = uint8_t(t);
            }
            if (last) cursor += 4;
            else at<uint32_t>(esp, 0x24) = src + 4;
            dst += at<uint32_t>(esp, 0x18);
        }
    }
    return eax;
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

// NAL_Float3_Blend / NAL_Float4_Blend (stdcall: count, dst, a, b, t; `esp` the entry esp): count vectors of n floats
// a * (1 - t) + b * t into dst. From four on the game unrolls by four and keeps its loop state in the argument slots
// (dst on by four vectors a pass, the pass count down to 0, a - b, and the vectors done). xmm0 1 - t, xmm1 t, xmm2..
// the last vector's sums, then its b * t terms; eax as the game leaves it
uint32_t NAL_Float_Blend(uint32_t esp, uint32_t n) {
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    const uint32_t dst = at<uint32_t>(esp, 8), a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
    const float t = at<float>(esp, 0x14);
    set(0, g(0x0083EB20));
    set(1, t);
    const float omt = x[0].f[0] - t;
    set(0, omt);
    uint32_t eax = uint32_t(count);
    if (count >= 4) {
        const uint32_t passes = ((uint32_t(count) - 4) >> 2) + 1;
        at<uint32_t>(esp, 0x10) = a - b;
        at<uint32_t>(esp, 0x14) = passes * 4;
        at<uint32_t>(esp, 0x0C) = 0;  // the channel counter
        at<uint32_t>(esp, 8) = dst + passes * 0x10 * n;
        if (passes * 4 != uint32_t(count)) eax = 0;
    } else if (count > 0) {
        eax = 0;
    }
    for (int32_t i = 0; i < count; i++) {
        const uint32_t pa = a + uint32_t(i) * 4 * n, pb = b + uint32_t(i) * 4 * n, pd = dst + uint32_t(i) * 4 * n;
        float bt[4], r[4];
        for (uint32_t k = 0; k < n; k++) {
            bt[k] = at<float>(pb, k * 4) * t;
            const float p = at<float>(pa, k * 4) * omt;
            r[k] = p + bt[k];
        }
        for (uint32_t k = 0; k < n; k++) at<float>(pd, k * 4) = r[k];
        for (uint32_t k = 0; k < n; k++) set(2 + int(k), r[k]);
        set(2 + int(n), bt[0]);
        set(3 + int(n), bt[1]);
        if (n == 3) set(7, bt[2]);
    }
    return eax;
}

// NAL_Float3_BlendWeighted / NAL_Float4_BlendWeighted (stdcall: count, dst, a, b, &weights; `esp` the entry esp):
// count vectors of n floats a * (1 - w) + b * w into dst, w the float at the weights' cursor, which moves on by 4 per
// vector. From four on the game unrolls by four with its loop state in the argument slots. xmm0 1 - w, xmm1.. the
// last vector's sums, then its b * w terms (xmm5 1). eax the cursor after a vector outside the unrolled passes, else
// the count
uint32_t NAL_Float_BlendWeighted(uint32_t esp, uint32_t n) {
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    const uint32_t dst = at<uint32_t>(esp, 8), a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
    const uint32_t weights = at<uint32_t>(esp, 0x14);
    set(5, g(0x0083EB20));
    uint32_t eax = uint32_t(count), done = 0;
    if (count >= 4) {
        const uint32_t passes = ((uint32_t(count) - 4) >> 2) + 1;
        done = passes * 4;
        if (n == 3) {
            at<uint32_t>(esp, 8) = dst + passes * 0x30;
            at<uint32_t>(esp, 0x0C) = b + passes * 0x30;
            at<uint32_t>(esp, 0x10) = 0;
            at<uint32_t>(esp, 0x14) = a - b;
        } else {
            at<uint32_t>(esp, 8) = dst + 0x20 + passes * 0x40;
            at<uint32_t>(esp, 0x0C) = 0;  // the channel counter
            at<uint32_t>(esp, 0x10) = a - b;
            at<uint32_t>(esp, 0x14) = done;
        }
    } else if (n == 3) {
        at<uint32_t>(esp, 0x0C) = b;
    }
    for (int32_t i = 0; i < count; i++) {
        const uint32_t pa = a + uint32_t(i) * 4 * n, pb = b + uint32_t(i) * 4 * n, pd = dst + uint32_t(i) * 4 * n;
        const uint32_t p = at<uint32_t>(weights, 0);
        const float w = at<float>(p, 0);
        float bw[4], r[4];
        for (uint32_t k = 0; k < n; k++) bw[k] = at<float>(pb, k * 4) * w;
        const float omw = x[5].f[0] - at<float>(p, 0);
        for (uint32_t k = 0; k < n; k++) {
            const float q = at<float>(pa, k * 4) * omw;
            r[k] = q + bw[k];
        }
        for (uint32_t k = 0; k < n; k++) at<float>(pd, k * 4) = r[k];
        const uint32_t cursor = at<uint32_t>(weights, 0) + 4;
        at<uint32_t>(weights, 0) = cursor;
        if (uint32_t(i) >= done) eax = cursor;
        set(0, omw);
        for (uint32_t k = 0; k < n; k++) set(1 + int(k), r[k]);
        if (n == 3) {
            set(4, bw[0]), set(6, bw[1]), set(7, bw[2]);
        } else {
            set(6, bw[0]), set(7, bw[1]);
        }
    }
    return eax;
}

// NAL_Packed8EntropyFloat3/4_DecodeChannelBlock, NAL_Packed16EntropyFloat4_DecodeChannelBlock (cdecl: out, &stream,
// count, stride, -, &scale, ranges; `esp` the entry esp): per component a byte-length-prefixed entropy stream at the
// stream cursor, read by a reader on the game's frame (0x10 each, the last just below the entry esp) with
// NAL_EntropyReader_DecodeFloats (into the buffer at 0x906820, count values, scale times ranges[0]); each value
// (v + ranges[1]) * ranges[2] saturated to a byte or short (`width`) at out + component, stride apart. The game keeps
// the length in the &stream slot's low byte, the buffer cursor in the ranges slot (the out slot for the last
// component) and later components' bias and scale in the count and ranges slots. eax the cursor, or the last length
// for count 0
uint32_t NAL_PackedEntropyFloat_DecodeChannelBlock(uint32_t esp, uint32_t n, uint32_t width) {
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    const uint32_t out = at<uint32_t>(esp, 4), stream = at<uint32_t>(esp, 8), count = at<uint32_t>(esp, 0x0C);
    const uint32_t stride = at<uint32_t>(esp, 0x10), scale = at<uint32_t>(esp, 0x18), ranges = at<uint32_t>(esp, 0x1C);
    const uint32_t frame = 0x10 * n + 8;
    const uint32_t buffer = 0x00906820;
    const float lo = g(width == 1 ? 0x0083ED84 : 0x007C240C), hi = g(width == 1 ? 0x0083ED88 : 0x0083F258);
    const uint32_t saved = t_ctx->esp;
    for (uint32_t k = 0; k < n; k++) {
        const bool last = k + 1 == n;
        if (k != 0) at<uint32_t>(stream, 0) += at<uint8_t>(esp, 8);
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint8_t length = at<uint8_t>(p, 0);
        at<uint32_t>(stream, 0) = p + 1;
        // the bias and scale slots: locals for the first, then the count slot, the last in the ranges and count slots
        uint32_t bias_at = esp + 0x0C, scale_at = esp - frame + 4, cursor_at = esp + 0x1C;
        if (k == 0) bias_at = esp - frame;
        if (last) bias_at = esp + 0x1C, scale_at = esp + 0x0C, cursor_at = esp + 4;
        at<uint32_t>(bias_at, 0) = at<uint32_t>(ranges, 4);
        at<uint32_t>(scale_at, 0) = at<uint32_t>(ranges, 8);
        set(0, at<float>(scale, 0));
        const float s = x[0].f[0] * at<float>(ranges, 0);
        x[0].f[0] = s;
        at<uint8_t>(esp, 8) = length;
        const uint32_t reader = esp - 0x10 * (n - k);
        at<uint32_t>(reader, 0) = p + 1;
        at<uint8_t>(reader, 4) = 0;
        at<uint8_t>(reader, 5) = 0xFF;
        at<uint16_t>(reader, 6) = 0;
        at<uint32_t>(cursor_at, 0) = buffer;
        t_ctx->esp = esp - frame - 0x10;
        CallRegs(0x0007CB10, {{&X86Context::ecx, reader}, {&X86Context::eax, p + 1}, {&X86Context::ebx, out + k * width},
                              {&X86Context::ebp, count}, {&X86Context::esi, stream}, {&X86Context::edi, last ? 4 : ranges}},
                 {buffer, 4, count, Bits(s)});
        t_ctx->esp = saved;
        uint32_t dst = out + k * width;
        for (uint32_t m = count; m != 0; m--) {
            const uint32_t c = at<uint32_t>(cursor_at, 0);
            set(0, at<float>(c, 0));
            const float v = x[0].f[0] + at<float>(bias_at, 0);
            x[0].f[0] = v;
            const float w = x[0].f[0] * at<float>(scale_at, 0);
            x[0].f[0] = w;
            set(1, lo);
            if (width == 1) {
                if (lo > w) at<uint8_t>(dst, 0) = 0x81;
                else if (w > hi) at<uint8_t>(dst, 0) = 0x7F;
                else at<uint8_t>(dst, 0) = uint8_t(sse_cvtt(w));
            } else {
                if (lo > w) at<uint16_t>(dst, 0) = 0x8001;
                else if (w > hi) at<uint16_t>(dst, 0) = 0x7FFF;
                else at<uint16_t>(dst, 0) = uint16_t(sse_cvtt(w));
            }
            dst += stride;
            at<uint32_t>(cursor_at, 0) = c + 4;
        }
    }
    const uint8_t length = at<uint8_t>(esp, 8);
    at<uint32_t>(stream, 0) += length;
    return count != 0 ? at<uint32_t>(stream, 0) : length;
}

// the byte channel blends (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp): count bytes a * (1 - t)
// + b * t (x87, the byte loaded through the count's or dst's argument slot), plus 0.5 when rounded, to int by _ftol
// (at the game's esp, `pushes` below the entry) into dst. The weighted ones take t from the weights' cursor (on by 4
// per byte) and count down in the count's slot. The plain ones keep 1 - t (SSE) in xmm0 and a local. eax as the game
// leaves it
uint32_t NAL_Byte_Blend(uint32_t esp, uint32_t eax, bool weighted, bool round) {
    auto& x = t_ctx->xmm;
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    const uint32_t dst = at<uint32_t>(esp, 8), a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
    float omt = 0.0f;
    if (!weighted) {
        x[0].f[0] = g(0x0083EB20);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        omt = x[0].f[0] - at<float>(esp, 0x14);
        x[0].f[0] = omt;
        at<float>(esp - 4, 0) = omt;
    }
    if (count <= 0) return weighted ? uint32_t(count) : eax;
    const uint32_t slot = weighted ? 8 : 4;
    const uint32_t ftol_esp = esp - (weighted ? 0x10 : 0x14);
    for (int32_t i = 0; i < count; i++) {
        const uint32_t av = at<uint8_t>(a + uint32_t(i), 0), bv = at<uint8_t>(b + uint32_t(i), 0);
        double s;
        if (weighted) {
            const uint32_t w = at<uint32_t>(esp, 0x14);
            const uint32_t p = at<uint32_t>(w, 0);
            const double t = double(at<float>(p, 0));
            if (round) at<uint32_t>(w, 0) = p + 4;
            at<uint32_t>(esp, slot) = av;
            at<uint32_t>(esp, slot) = bv;
            const double omw = X87(double(g(0x0083EB20)) - t);
            const double pa = X87(double(av) * omw);
            const double pb = X87(double(bv) * t);
            s = X87(pa + pb);
        } else {
            at<uint32_t>(esp, slot) = av;
            const double pa = X87(double(av) * double(omt));
            at<uint32_t>(esp, slot) = bv;
            const double pb = X87(double(bv) * double(at<float>(esp, 0x14)));
            s = X87(pa + pb);
        }
        if (round) s = X87(s + double(g(0x0083EB24)));
        x87_push(*t_ctx, s);
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = ftol_esp;
        eax = Call(0x001F0BF4, {});  // _ftol
        t_ctx->esp = saved;
        at<uint8_t>(dst + uint32_t(i), 0) = uint8_t(eax);
        if (weighted) {
            if (!round) {
                const uint32_t w = at<uint32_t>(esp, 0x14);
                at<uint32_t>(w, 0) += 4;
            }
            eax = uint32_t(count - i - 1);
            at<uint32_t>(esp, 4) = eax;
        }
    }
    return eax;
}

// the byte channel's nearest blend (stdcall: count, dst, a, b, t): a for t < 0.5, else b (imul by 0 and 1, the sum
// truncated to a byte); t's slot counts down. xmm0 0.5; eax as the game leaves it
uint32_t NAL_Byte_BlendNearest(uint32_t esp) {
    auto& x = t_ctx->xmm;
    x[0].f[0] = g(0x0083EB24);
    x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    const uint8_t pick_b = x[0].f[0] > at<float>(esp, 0x14) ? 0 : 1;
    const uint8_t pick_a = uint8_t(1 - pick_b);
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    if (count <= 0) return uint32_t(count);
    const uint32_t dst = at<uint32_t>(esp, 8), a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
    for (int32_t i = 0; i < count; i++) {
        const uint8_t va = uint8_t(int8_t(at<uint8_t>(a + uint32_t(i), 0)) * int8_t(pick_a));
        const uint8_t vb = uint8_t(int8_t(at<uint8_t>(b + uint32_t(i), 0)) * int8_t(pick_b));
        at<uint8_t>(dst + uint32_t(i), 0) = uint8_t(va + vb);
        at<uint32_t>(esp, 0x14) = uint32_t(count - i - 1);
    }
    return 0;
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

// the byte channel's weighted nearest blend (stdcall: count, dst, a, b, &weights): per byte a for a weight < 0.5,
// else b, the weights' cursor on by 4. xmm0 0.5, xmm1 the last weight; eax dst's end
uint32_t NAL_Byte_BlendNearestWeighted(uint32_t esp) {
    auto& x = t_ctx->xmm;
    x[0].f[0] = g(0x0083EB24);
    x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    const uint32_t dst = at<uint32_t>(esp, 8), a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
    const uint32_t weights = at<uint32_t>(esp, 0x14);
    if (count >= 4) at<uint32_t>(esp, 8) = (((uint32_t(count) - 4) >> 2) + 1) * 4;
    for (int32_t i = 0; i < count; i++) {
        const uint32_t p = at<uint32_t>(weights, 0);
        x[1].f[0] = at<float>(p, 0);
        x[1].u[1] = x[1].u[2] = x[1].u[3] = 0;
        at<uint32_t>(weights, 0) = p + 4;
        const uint8_t v = x[0].f[0] > x[1].f[0] ? at<uint8_t>(a + uint32_t(i), 0) : at<uint8_t>(b + uint32_t(i), 0);
        at<uint8_t>(dst + uint32_t(i), 0) = v;
    }
    return dst + uint32_t(count > 0 ? count : 0);
}

}  // namespace decomp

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

// NAL_EntropyFloat3_Evaluate (stdcall: context, pose, &cursor, defaults, offsets); defaults + offset left in the
// context's argument slot
DECOMP_FUNC(0007E030) {
    ctx.eax = decomp::NAL_Raw_Evaluate(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                       decomp::Arg(ctx, 4), 4, 0x0C, 4);
    ctx.esp += 4 + 0x14;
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

// the byte channel blends (stdcall: count, dst, a, b, t or &weights)
DECOMP_FUNC(0008B500) {  // a * (1 - t) + b * t
    ctx.eax = decomp::NAL_Byte_Blend(ctx.esp, ctx.eax, false, false);
    ctx.esp += 4 + 0x14;
}
DECOMP_FUNC(0008B570) {  // weighted
    ctx.eax = decomp::NAL_Byte_Blend(ctx.esp, ctx.eax, true, false);
    ctx.esp += 4 + 0x14;
}
DECOMP_FUNC(0008B740) {  // rounded
    ctx.eax = decomp::NAL_Byte_Blend(ctx.esp, ctx.eax, false, true);
    ctx.esp += 4 + 0x14;
}
DECOMP_FUNC(0008B7B0) {  // weighted, rounded
    ctx.eax = decomp::NAL_Byte_Blend(ctx.esp, ctx.eax, true, true);
    ctx.esp += 4 + 0x14;
}
DECOMP_FUNC(0008B5E0) {  // nearest
    ctx.eax = decomp::NAL_Byte_BlendNearest(ctx.esp);
    ctx.esp += 4 + 0x14;
}

// NAL_AnimTrack_Sample (0x881c0, track in ecx) with flags 0 (stdcall: time, previous, dst, src, min level)
DECOMP_FUNC(0008B4A0) {
    ctx.eax = decomp::Call(0x000881C0, {decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                        decomp::Arg(ctx, 4), 0});
    ctx.esp += 4 + 0x14;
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

// the byte channel's weighted nearest blend (stdcall: count, dst, a, b, &weights)
DECOMP_FUNC(0008B650) {
    ctx.eax = decomp::NAL_Byte_BlendNearestWeighted(ctx.esp);
    ctx.esp += 4 + 0x14;
}
