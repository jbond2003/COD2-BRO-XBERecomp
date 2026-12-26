// Reference only, not compiled: the readable versions of functions of src/decomp/crt/crt.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// for a path with corners: out gets the corner count plus one and -2, and the answer is 1; else 0
uint32_t Path_GetCornerRange(uint32_t path, uint32_t out) {
    if (at<int16_t>(path, 0x380) == 0) return 0;
    at<int32_t>(out, 4) = -2;
    at<int32_t>(out, 0) = int32_t(at<int16_t>(path, 0x380)) + 1;
    return 1;
}

// clears +8 of the object when it is value; ecx as the game leaves it
uint32_t AI_ClearField8If(uint32_t object, uint32_t value) {
    const uint32_t ecx = at<uint32_t>(object, 8);
    if (ecx == value) at<uint32_t>(object, 8) = 0;
    return ecx;
}

// +8 of the object becomes +8 of other when its +4 is value, else 0
void AI_CopyField8If(uint32_t object, uint32_t value, uint32_t other) {
    at<uint32_t>(object, 8) = at<uint32_t>(object, 4) == value ? at<uint32_t>(other, 8) : 0;
}

// xmm0 times 0x0083eb38 as an integer from -500 to 1000; xmm0 as the game leaves it
uint32_t AI_ScaleToClampedInt(float value) {
    const float v = value * g(0x0083EB38);
    t_ctx->xmm[0].u[0] = Bits(v);  // mulss: the other lanes stay
    int32_t r = sse_cvtt(v);
    if (r < -500) return uint32_t(-500);
    if (r > 1000) r = 1000;
    return uint32_t(r);
}

// the path in eax; the flag in eax
DECOMP_FUNC(001FB000) {
    ctx.eax = decomp::Path_Flag10(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the path in ecx; the answer in eax
DECOMP_FUNC(001FB010) {
    ctx.eax = decomp::Path_PastFirstCorner(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the path in eax; the flag in eax
DECOMP_FUNC(001FB020) {
    ctx.eax = decomp::Path_Flag40(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the path in eax; the flag in eax
DECOMP_FUNC(001FB030) {
    ctx.eax = decomp::Path_Flag1(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the path in ecx; the answer in eax
DECOMP_FUNC(001FB040) {
    ctx.eax = decomp::Path_HasCorners(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the path in ecx, out in eax; the answer in eax
DECOMP_FUNC(001FB0B0) {
    const uint32_t out = ctx.eax;
    ctx.eax = decomp::Path_GetCornerRange(ctx.ecx, out);
    if (ctx.eax) ctx.ecx = decomp::at<uint32_t>(out, 0);
    decomp::ReturnCdecl(ctx);
}

// the index in eax; the entry in eax
DECOMP_FUNC(001FA500) {
    ctx.eax = decomp::AI_TableEntry8FF02C(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the object in eax, the value in edx
DECOMP_FUNC(001FA620) {
    ctx.ecx = decomp::AI_ClearField8If(ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the object in eax, the value in edx, the other on the stack
DECOMP_FUNC(001FA630) {
    const uint32_t ecx = decomp::at<uint32_t>(ctx.eax, 4);
    const bool same = ecx == ctx.edx;
    decomp::AI_CopyField8If(ctx.eax, ctx.edx, decomp::Arg(ctx, 0));
    ctx.ecx = same ? decomp::at<uint32_t>(ctx.eax, 8) : ecx;
    if (same) ctx.edx = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// the value in xmm0; the integer in eax
DECOMP_FUNC(001FA650) {
    ctx.eax = decomp::AI_ScaleToClampedInt(std::bit_cast<float>(ctx.xmm[0].u[0]));
    decomp::ReturnCdecl(ctx);
}
