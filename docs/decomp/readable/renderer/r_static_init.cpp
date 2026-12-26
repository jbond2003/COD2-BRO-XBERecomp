// Reference only, not compiled: the readable versions of functions of src/decomp/renderer/r_static_init.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// a vector of four 32-bit lanes stored at `va`, and left in an xmm register as the game's code leaves it
void SetVec4(uint32_t va, const uint32_t (&lanes)[4]) {
    for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(va + i * 4) = lanes[i];
}

// the NAL config's pointer (0x008bb124) set to its defaults (0x0083760c)
void StaticInit_NalConfig() { title_global<uint32_t>(0x008BB124) = 0x0083760C; }

DECOMP_FUNC(00379DE0) {
    decomp::StaticInit_NalConfig();
    decomp::ReturnCdecl(ctx);
}

// the down vector (0, 0, the constant at 0x0083eb34, 0) at 0x009717e0; xmm0 the vector, xmm1 the constant
DECOMP_FUNC(003769E0) {
    const uint32_t c = decomp::title_global<uint32_t>(0x0083EB34);
    const uint32_t v[4] = {0, 0, c, 0};
    decomp::SetVec4(0x009717E0, v);
    decomp::SetXmm(ctx.xmm[0], v);
    decomp::SetXmm(ctx.xmm[1], {c, 0, 0, 0});
    decomp::ReturnCdecl(ctx);
}

// the multisample scale (the constant at 0x0083eb20 twice, then 0, 0) at 0x00903c70; xmm0 the vector
DECOMP_FUNC(003785E0) {
    const uint32_t c = decomp::title_global<uint32_t>(0x0083EB20);
    const uint32_t v[4] = {c, c, 0, 0};
    decomp::SetVec4(0x00903C70, v);
    decomp::SetXmm(ctx.xmm[0], v);
    decomp::ReturnCdecl(ctx);
}

// the particle bounds: the constant at 0x007c5000 in all four lanes at 0x00909ee0, and the same with the sign mask
// at 0x007c52d0 applied at 0x00909ef0; xmm0 and xmm1 the two
DECOMP_FUNC(00378D40) {
    const uint32_t c = decomp::title_global<uint32_t>(0x007C5000);
    const uint32_t v[4] = {c, c, c, c};
    uint32_t w[4];
    for (uint32_t i = 0; i < 4; i++) w[i] = c ^ decomp::title_global<uint32_t>(0x007C52D0 + i * 4);
    decomp::SetVec4(0x00909EE0, v);
    decomp::SetVec4(0x00909EF0, w);
    decomp::SetXmm(ctx.xmm[0], v);
    decomp::SetXmm(ctx.xmm[1], w);
    decomp::ReturnCdecl(ctx);
}
