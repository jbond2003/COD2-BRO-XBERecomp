// The NAL animation library's math: 4x4 matrices from rows, rigid inverses and the quaternion+translation transforms.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

void AnimQuat_ToMatrix(uint32_t m, uint32_t quat);                         // anim_script.cpp
void AnimMatrix_TransformPoint(uint32_t out, uint32_t point, uint32_t m);  // anim_script.cpp
void AnimTransform_Multiply(uint32_t out, uint32_t a, uint32_t b);         // anim_script.cpp

// Mat44_FromRows: the matrix (ecx) from four rows of 4 dwords
void Mat44_FromRows(uint32_t m, uint32_t r0, uint32_t r1, uint32_t r2, uint32_t r3) {
    const uint32_t rows[4] = {r0, r1, r2, r3};
    for (uint32_t r = 0; r < 4; r++)
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(m, r * 16 + i) = at<uint32_t>(rows[r], i);
}

// QuatTrans_Inverse: the inverse of a rotation (ecx: quaternion, 16-byte aligned) and translation (+0x10, 3 floats)
// into out: the conjugate (times the sign mask at 0x007c3460), and the negated translation turned by it
void QuatTrans_Inverse(uint32_t src, uint32_t out) {
    uint32_t q[4];
    for (uint32_t i = 0; i < 4; i++) {
        const float x = at<float>(src, i * 4) * title_global<float>(0x007C3460 + i * 4);
        q[i] = Bits(x);
    }
    GuestArray<uint32_t, 4> quat({q[0], q[1], q[2], q[3]});
    GuestArray<uint32_t, 16> matrix({});
    AnimQuat_ToMatrix(matrix.addr(), quat.addr());
    const float nx = 0.0f - at<float>(src, 0x10);
    const float ny = 0.0f - at<float>(src, 0x14);
    const float nz = 0.0f - at<float>(src, 0x18);
    GuestArray<uint32_t, 4> point({Bits(nx), Bits(ny), Bits(nz), 0});
    GuestArray<uint32_t, 4> moved({});
    AnimMatrix_TransformPoint(moved.addr(), point.addr(), matrix.addr());
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = q[i];
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(out, 0x10 + i * 4) = at<uint32_t>(moved.addr(), i * 4);
}

// Mat44_InverseRigid: the inverse of a rigid matrix (ecx: rotation rows, translation at +0x30) into out: the
// rotation transposed and the translation turned back and negated, the last column (0, 0, 0, 1); xmm0..xmm6 as
// the game leaves them
void Mat44_InverseRigid(uint32_t m, uint32_t out) {
    float r[12];
    for (uint32_t i = 0; i < 12; i++) r[i] = at<float>(m, (i / 3) * 0x10 + (i % 3) * 4);
    const float tx = at<float>(m, 0x30);
    const float ty = at<float>(m, 0x34);
    const float tz = at<float>(m, 0x38);
    float w[3];
    float s1 = 0, s2 = 0, s3 = 0;
    for (int k = 0; k < 3; k++) {
        // row k of the transposed rotation is column k: r[k], r[3 + k], r[6 + k]
        s1 = tz * r[k * 3 + 2];
        s3 = ty * r[k * 3 + 1];
        s1 = s1 + s3;
        s2 = tx * r[k * 3 + 0];
        s1 = s1 + s2;
        w[k] = 0.0f - s1;
    }
    const uint32_t one = title_global<uint32_t>(0x0083EB20);
    for (uint32_t k = 0; k < 3; k++) {
        for (uint32_t j = 0; j < 3; j++) at<float>(out, k * 0x10 + j * 4) = r[j * 3 + k];
        at<uint32_t>(out, k * 0x10 + 0x0C) = 0;
    }
    for (uint32_t k = 0; k < 3; k++) at<float>(out, 0x30 + k * 4) = w[k];
    at<uint32_t>(out, 0x3C) = one;
    auto set = [](int reg, float v) {
        for (int i = 0; i < 4; i++) t_ctx->xmm[reg].u[i] = 0;
        t_ctx->xmm[reg].u[0] = Bits(v);
    };
    set(0, w[2]), set(1, s1), set(2, s2), set(3, s3), set(4, r[6]), set(5, r[7]), set(6, r[8]);
}

// QuatTrans_Power: a rotation and translation (second argument: quaternion, then 3 floats at +0x10) composed with
// itself power (third argument) times by squaring, from the identity (0x00909850), into out (first argument)
void QuatTrans_Power(uint32_t out, uint32_t qt, uint32_t power) {
    GuestArray<uint32_t, 8> result({});
    GuestArray<uint32_t, 8> base({});
    GuestArray<uint32_t, 8> product({});
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(base.addr(), i) = at<uint32_t>(qt, i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(base.addr(), 0x10 + i) = at<uint32_t>(qt, 0x10 + i);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(result.addr(), i) = title_global<uint32_t>(0x00909850 + i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(result.addr(), 0x10 + i) = title_global<uint32_t>(0x00909860 + i);
    int32_t n = int32_t(power);
    while (n != 0) {
        if (n & 1) {
            AnimTransform_Multiply(product.addr(), result.addr(), base.addr());
            for (uint32_t i = 0; i < 32; i += 4) at<uint32_t>(result.addr(), i) = at<uint32_t>(product.addr(), i);
        }
        n >>= 1;
        AnimTransform_Multiply(product.addr(), base.addr(), base.addr());
        for (uint32_t i = 0; i < 32; i += 4) at<uint32_t>(base.addr(), i) = at<uint32_t>(product.addr(), i);
    }
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(result.addr(), i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(out, 0x10 + i) = at<uint32_t>(result.addr(), 0x10 + i);
    for (int i = 0; i < 4; i++) t_ctx->xmm[0].u[i] = 0;
    t_ctx->xmm[0].u[0] = at<uint32_t>(out, 0x18);
}

}  // namespace decomp

// out in ecx, the four rows popped by the callee; out in eax
DECOMP_FUNC(000260D0) {
    const uint32_t m = ctx.ecx;
    decomp::Mat44_FromRows(m, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.eax = m;
    ctx.ecx = decomp::at<uint32_t>(m, 0x3C);
    ctx.edx = decomp::at<uint32_t>(m, 0x38);
    ctx.esp += 4 + 0x10;
}

// the source in ecx, out popped by the callee; out in eax
DECOMP_FUNC(0008D730) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::QuatTrans_Inverse(ctx.ecx, out);
    ctx.eax = out;
    ctx.ecx = decomp::at<uint32_t>(out, 0x18);
    ctx.edx = decomp::at<uint32_t>(out, 0x14);
    ctx.esp += 8;
}

// the matrix in ecx, out popped by the callee; out in eax
DECOMP_FUNC(00086AE0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::Mat44_InverseRigid(ctx.ecx, out);
    ctx.eax = out;
    ctx.ecx = out + 0x30;
    ctx.edx = decomp::at<uint32_t>(out, 0x3C);
    ctx.esp += 8;
}

// out, the transform and the power on the stack; out in eax
DECOMP_FUNC(0008D7E0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::QuatTrans_Power(out, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.eax = out;
    ctx.ecx = out;
    ctx.edx = decomp::at<uint32_t>(out, 0x0C);
    decomp::ReturnCdecl(ctx);
}
