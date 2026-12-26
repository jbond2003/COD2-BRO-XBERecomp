// anim / nal_pose: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cmath>

// ---- from nal_pose.cpp ----
// The NAL animation library's pose code: the two-bone IK chain's matrices.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a packed SSE value, lane by lane as the game's mulps/addps/shufps compute it (the destination operand first)
struct Lanes {
    float v[4] = {};
};
Lanes Mul(const Lanes& a, const Lanes& b) {
    Lanes r;
    for (int i = 0; i < 4; i++) {
        const float x = a.v[i] * b.v[i];
        r.v[i] = x;
    }
    return r;
}
Lanes Add(const Lanes& a, const Lanes& b) {
    Lanes r;
    for (int i = 0; i < 4; i++) {
        const float x = a.v[i] + b.v[i];
        r.v[i] = x;
    }
    return r;
}
Lanes Splat(const Lanes& a, int lane) { return Lanes{{a.v[lane], a.v[lane], a.v[lane], a.v[lane]}}; }
void ToReg(int r, const Lanes& a) {
    for (int i = 0; i < 4; i++) t_ctx->xmm[r].f[i] = a.v[i];
}
}  // namespace

}  // namespace
