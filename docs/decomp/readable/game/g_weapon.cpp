// Reference only, not compiled: the readable versions of functions of src/decomp/game/g_weapon.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// the end in esi, the axis and start in edi; the spread in degrees on the stack
DECOMP_FUNC(002D5BF0) {
    decomp::Bullet_RandomSpreadFixed(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// pass, attacker, start, end, damage, depth, bullet, a7, a8 on the stack
DECOMP_FUNC(0026FCB0) {
    decomp::Weapon_BulletTrace_r(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the attacker on the stack, the melee in eax
DECOMP_FUNC(00265C10) {
    decomp::Weapon_MeleeTrace(ctx.esp);
    decomp::ReturnCdecl(ctx);
}
