// Reference only, not compiled: the readable versions of functions of src/decomp/collision/phys.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

DECOMP_FUNC(0022FB30) {
    decomp::Ragdoll_FreePhysics(ctx, 0x0022FB42, 0x0022FB48, 0x0022FB58);
    decomp::Ret(ctx);
}

// Ragdoll_Free (esi ragdoll): its physics freed, then on into the pool's free (0x2afb0, ecx the pool 0x8dfde0)
DECOMP_FUNC(002348E0) {
    decomp::Ragdoll_FreePhysics(ctx, 0x002348F2, 0x002348F8, 0x00234908);
    ctx.eax = ctx.esi;
    ctx.ecx = 0x008DFDE0;
    decomp::Jump(ctx, 0x0002AFB0);
}

DECOMP_FUNC(0022A0B0) {
    decomp::Phys_UpdateAll(ctx);
    decomp::ReturnCdecl(ctx);
}
