// Reference only, not compiled: the readable versions of functions of src/decomp/game/g_client.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

void Fld(X86Context& c, uint32_t a) { x87_push(c, double(F(a))); }

// the player and the list on the stack
DECOMP_FUNC(00264060) {
    decomp::Player_GetUseList(ctx);
    decomp::ReturnCdecl(ctx);
}

// the client of a player entity (+0x23c) has the vehicle flag (0x100000 in +0xc0) without 0x400000, and the entity
// it rides (its handle at +0x1a0) is a vehicle (+0x248)
uint32_t RidingVehicle(uint32_t ent) {
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    if (!client) return 0;
    const uint32_t flags = at<uint32_t>(client, 0xC0);
    if (!(flags & 0x100000) || (flags & 0x400000)) return 0;
    return 1;
}

// the entity in ecx
DECOMP_FUNC(0024BAD0) {
    ctx.eax = decomp::G_ClientInVehicle(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the entity on the stack, out in edi
DECOMP_FUNC(00259090) {
    decomp::Player_GetViewOrigin(decomp::Arg(ctx, 0), ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the entity and out on the stack
DECOMP_FUNC(0025B780) {
    decomp::Player_GetViewOriginAndAxis(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// st(i) of the x87 stack
inline double& ST_a3_r8(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r8(c, 0));
    x87_pop(c);
}
