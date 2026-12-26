// Reference only, not compiled: the readable versions of functions of src/decomp/script/g_script.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// true when a < b or unordered (jb taken)
bool BelowOrUnordered(float a, float b) { return a != a || b != b || a < b; }

// an empty method
void Nop(X86Context& c) { c.esp += 4; }

DECOMP_FUNC(00011F10) { SetByteField(ctx, 0x33); }

DECOMP_FUNC(00011F20) { GetByteField(ctx, 0x33); }

DECOMP_FUNC(00011F30) { GetWordField(ctx, 0x08); }

DECOMP_FUNC(00011F70) { SetByteField(ctx, 0x1A); }

DECOMP_FUNC(00011F80) { GetByteField(ctx, 0x1A); }

DECOMP_FUNC(00011FB0) { GetByteField(ctx, 0x04); }

DECOMP_FUNC(0030E770) { Nop(ctx); }

DECOMP_FUNC(0030F090) { UIMenuItem_SetByteAndRefresh(ctx, 0x16, 0x0030F09F); }

DECOMP_FUNC(0031F8B0) { Menu_SetDirectionTimed(ctx, 0x38); }

// the entity's script object (0x0011db20 of its first word), or the empty key table 0x00922e94 when it has none
uint32_t Scr_GetEntObjectOrEmpty(uint32_t entity) {
    const uint32_t object = Call(0x0011DB20, {at<uint32_t>(entity, 0)});
    return object != 0 ? object : 0x00922E94;
}

// a spawn function that frees the entity (G_FreeEntity, 0x002be420)
uint32_t SP_FreeEntity(uint32_t ent) { return Call(0x002BE420, {ent, 0}); }

// kills the entity through its die callback (+0x344, table 0x008da88c): health + 1 damage from the world entity, at
// its origin (+0x140), direction {0, 0, 1}, its health then -1; the direction in the game's frame
void G_KillEntityOutright(uint32_t ent) {
    X86Context& ctx = *t_ctx;
    const uint32_t die = at<uint32_t>(ent, 0x344);
    if (die == 0) return;
    Frame frame(0x0C);
    const uint32_t dir = frame.base();
    Pushed esi(ctx.esi);
    Pushed edi(ctx.edi);
    const uint32_t health = at<uint32_t>(ent, 0x350);
    const uint32_t damage = health + 1;
    at<uint32_t>(ent, 0x350) = health - damage;
    const uint32_t world = at<uint32_t>(title_global<uint32_t>(0x0095F534), 4);
    title_global<float>(dir) = 0.0f;
    title_global<float>(dir + 4) = 0.0f;
    title_global<float>(dir + 8) = g(0x0083EB20);
    SetXmm(0, title_global<uint32_t>(0x0083EB20));
    CallRegs(title_global<uint32_t>(0x008DA88C + die * 4),
             {{&X86Context::eax, world}, {&X86Context::ecx, ent}, {&X86Context::edx, damage}, {&X86Context::esi, die},
              {&X86Context::edi, ent + 0x140}},
             {ent, world, world, damage, 0, 0, ent + 0x140, dir, 0});
}

// records the trigger pair (self, other: their numbers +0x224 and +0xc4 words) for this frame, once; with 256 pairs
// already, notifies the self entity "trigger" (0x0097a818) with other at once (G_NotifyWithEntity, edi self)
void G_Trigger(uint32_t self, uint32_t other) {
    X86Context& ctx = *t_ctx;
    const int32_t count = title_global<int32_t>(kTriggerCount);
    for (int32_t i = 0; i < count; i++) {
        const uint32_t pair = kTriggers + uint32_t(i) * 16;
        if (title_global<uint32_t>(pair) == at<uint32_t>(self, 0x224) && title_global<uint32_t>(pair + 4) == at<uint32_t>(other, 0x224))
            return;
    }
    if (count == 0x100) {
        Frame local(4);
        Pushed ebx(ctx.ebx);
        Pushed ebp(ctx.ebp);
        Pushed esi(ctx.esi);
        Pushed edi(ctx.edi);
        title_global<uint32_t>(local.base()) = at<uint32_t>(other, 0x224);
        CallReg(&X86Context::edi, self, 0x000265A0, {title_global<uint32_t>(0x0097A818), local.base()});
        return;
    }
    const uint32_t pair = kTriggers + uint32_t(count) * 16;
    title_global<int32_t>(kTriggerCount) = count + 1;
    title_global<uint32_t>(pair) = at<uint32_t>(self, 0x224);
    title_global<uint32_t>(pair + 4) = at<uint32_t>(other, 0x224);
    title_global<uint32_t>(pair + 8) = at<uint32_t>(self, 0xC4);
    title_global<uint32_t>(pair + 0x0C) = at<uint32_t>(other, 0xC4);
}

// the six script-string fields' name hashes (each hash in the word after it, its text at the string + 6); the last
// in eax
uint32_t G_UpdateEntityStringHashes(uint32_t ent) {
    static constexpr uint32_t kFields[6] = {0x25C, 0x274, 0x264, 0x26C, 0x27C, 0x284};
    uint32_t hash = 0;
    for (uint32_t field : kFields) {
        const uint32_t string = at<uint32_t>(ent, field);
        hash = CallReg(&X86Context::edx, string != 0 ? string + 6 : 0, kHashName, {});
        at<uint32_t>(ent, field + 4) = hash;
    }
    return hash;
}

// clears references to the entity: the actors' (0x00985380, 0x84 bytes each up to 0x2940: +8 and +0xc, and +0x4c
// against its +0x244), the 32 clients' of 0x00985384 (+0x7c8 / +0x7cc while +0x1360 is not negative), 0x00985370's
// +0x5f4, the vehicles' (Vehicle_ClearEntityRefs) and the 32 entity numbers at 0x00985e30
void G_ClearEntityReferences(uint32_t ent) {
    if (title_global<uint32_t>(0x00985380) != 0) {
        for (uint32_t off = 0; off < 0x2940; off += 0x84) {
            if (at<uint32_t>(title_global<uint32_t>(0x00985380), off + 8) == ent)
                at<uint32_t>(title_global<uint32_t>(0x00985380), off + 8) = 0;
            if (at<uint32_t>(title_global<uint32_t>(0x00985380), off + 0x0C) == ent)
                at<uint32_t>(title_global<uint32_t>(0x00985380), off + 0x0C) = 0;
            if (at<uint32_t>(title_global<uint32_t>(0x00985380), off + 0x4C) == at<uint32_t>(ent, 0x244))
                at<uint32_t>(title_global<uint32_t>(0x00985380), off + 0x4C) = 0;
        }
    }
    for (uint32_t slot = 0x00985384; slot < 0x00985404; slot += 4) {
        const uint32_t client = title_global<uint32_t>(slot);
        if (client == 0 || at<int32_t>(client, 0x1360) < 0 || at<uint32_t>(client, 0x7CC) != ent) continue;
        at<uint32_t>(client, 0x7C8) = 0;
        at<uint32_t>(client, 0x7CC) = 0;
    }
    const uint32_t p = title_global<uint32_t>(0x00985370);
    if (p != 0 && at<uint32_t>(p, 0x5F4) == ent) at<uint32_t>(p, 0x5F4) = 0;
    CallReg(&X86Context::edx, ent, 0x0024BC00, {});
    for (uint32_t i = 0; i < 0x20; i++) {
        if (title_global<uint32_t>(0x00985E30 + i * 4) == at<uint32_t>(ent, 0x224)) title_global<uint32_t>(0x00985E30 + i * 4) = 0;
    }
}

// the level script module entry for a level name (_stricmp against each level's name), 0 when none
uint32_t G_FindLevelScriptModule(uint32_t name) {
    static constexpr uint32_t kModules[15][2] = {
        {0x008325D0, 0x004588D0}, {0x0082BC60, 0x004AF780}, {0x0082BC58, 0x004E8F30}, {0x0082BC48, 0x0052B580},
        {0x0082BC3C, 0x00564950}, {0x0082CC0C, 0x005B3DC0}, {0x0082BC34, 0x00601E40}, {0x0082BC28, 0x0065F680},
        {0x0082BC20, 0x00690340}, {0x0082BCC0, 0x006D04E0}, {0x0082BCB8, 0x00739560}, {0x0082BCAC, 0x0075E7C0},
        {0x0082BCA0, 0x0078A010}, {0x0082BC90, 0x007A8AE0}, {0, 0}};
    for (uint32_t i = 0; kModules[i][0] != 0; i++) {
        if (Call(kStricmp, {name, kModules[i][0]}) == 0) return kModules[i][1];
    }
    return 0;
}

// the entity in ecx; the object in eax
DECOMP_FUNC(0011C170) {
    ctx.eax = decomp::Scr_GetEntObjectOrEmpty(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// SP_corona, SP_misc_model, SP_light and SP_info_null: the entity on the stack, freed
DECOMP_FUNC(0024FDD0) {
    ctx.eax = decomp::SP_FreeEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024FDE0) {
    ctx.eax = decomp::SP_FreeEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024FDF0) {
    ctx.eax = decomp::SP_FreeEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024FE00) {
    ctx.eax = decomp::SP_FreeEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the entity in ecx
DECOMP_FUNC(00225B30) {
    decomp::G_KillEntityOutright(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// self in eax, other on the stack
DECOMP_FUNC(00250CF0) {
    decomp::G_Trigger(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the entity in esi; the last hash in eax
DECOMP_FUNC(002FB310) {
    ctx.eax = decomp::G_UpdateEntityStringHashes(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity in edx
DECOMP_FUNC(002B7780) {
    decomp::G_ClearEntityReferences(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the name in esi; the module in eax
DECOMP_FUNC(002F54C0) {
    ctx.eax = decomp::G_FindLevelScriptModule(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the angles in esi, the move direction in edi
DECOMP_FUNC(002D70A0) {
    decomp::G_SetMovedir(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the entity and out on the stack (the function pops them); out in eax
DECOMP_FUNC(002DE120) {
    ctx.eax = decomp::G_GetEntityMatrix(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// GScr_EmptyStub174 (00234AD0): an empty script function
void GScr_EmptyStub174(X86Context& c) {
    return Ret(c);
}

// GScr_EmptyStub173 (00234AE0): an empty script function
void GScr_EmptyStub173(X86Context& c) {
    return Ret(c);
}

DECOMP_FUNC(00234AD0) { decomp::GScr_EmptyStub174(ctx); }

DECOMP_FUNC(00234AE0) { decomp::GScr_EmptyStub173(ctx); }

DECOMP_FUNC(002FAF10) {
    decomp::ScrField_Compare(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002FB600) {
    decomp::ScrField_GetIndexOrDefault(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002FD740) {
    decomp::ScrString_FromConfigName(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002FB0E0) {
    decomp::ScrField_SetNameAt(ctx, 0x264, 0x002FB0F6, 0x002FB104, 0x002FB114);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002FB120) {
    decomp::ScrField_SetNameAt(ctx, 0x274, 0x002FB136, 0x002FB144, 0x002FB154);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002FB1C0) {
    decomp::ScrField_SetHealth(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002FF3C0) {
    decomp::ScrList_Call(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002FBAD0) {
    decomp::ScrField_GetWeaponName(ctx);
    decomp::ReturnCdecl(ctx);
}

// BroScr_SetImports: the script code's functions put in the game import table's slots +0x654 ... +0x680
void BroScr_SetImports(X86Context& c) {
    static const uint32_t fns[12] = {0x00302EE0, 0x00303A70, 0x00303A40, 0x00303A10, 0x00302E60, 0x00302D60,
                                     0x003039E0, 0x003039B0, 0x00303980, 0x00302C90, 0x003026C0, 0x00302640};
    uint32_t X86Context::* const regs[3] = {&X86Context::eax, &X86Context::ecx, &X86Context::edx};
    for (uint32_t i = 0; i < 12; i++) {
        c.*regs[i % 3] = R32_scr_small(kImport);
        W32_scr_small(c.*regs[i % 3] + 0x654 + i * 4, fns[i]);
    }
}

DECOMP_FUNC(00303BB0) {
    decomp::BroScr_SetImports(ctx);
    decomp::ReturnCdecl(ctx);
}

// R_SetFogColor: the fog's colour (0x008db10c..0x008db114) from three bytes as integers, each times 1/255
// (0x0083eb30)
void R_SetFogColor(int32_t r, int32_t g8, int32_t b) {
    const float scale = g(0x0083EB30);
    title_global<float>(0x008DB10C) = float(r) * scale;
    title_global<float>(0x008DB110) = float(g8) * scale;
    title_global<float>(0x008DB114) = float(b) * scale;
}

// R_SetFogColor (r, g, b; cdecl): xmm0 the scale, xmm1 the last colour
DECOMP_FUNC(00238350) {
    using decomp::Arg;
    decomp::R_SetFogColor(int32_t(Arg(ctx, 0)), int32_t(Arg(ctx, 1)), int32_t(Arg(ctx, 2)));
    ctx.xmm[0].u[0] = decomp::title_global<uint32_t>(0x0083EB30);
    ctx.xmm[1].u[0] = decomp::title_global<uint32_t>(0x008DB114);
    decomp::ReturnCdecl(ctx);
}

// st(i) of the x87 stack
inline double& ST_a1_r32(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a1_r32(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a1_r32(c, 0));
    x87_pop(c);
}

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a1_r32(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a1_r32(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// st(i) of the x87 stack
inline double& ST_a1_r33(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a1_r33(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a1_r33(c, 0));
    x87_pop(c);
}

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a1_r33(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a1_r33(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
