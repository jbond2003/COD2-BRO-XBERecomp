// The NAL animation library's math: 4x4 matrices from rows and the quaternion+translation transforms.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {

void AnimQuat_ToMatrix(uint32_t m, uint32_t quat);                         // anim_script.cpp
void AnimMatrix_TransformPoint(uint32_t out, uint32_t point, uint32_t m);  // anim_script.cpp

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
