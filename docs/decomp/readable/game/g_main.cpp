// Reference only, not compiled: the readable versions of functions of src/decomp/game/g_main.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// releases an anim object (edi) with its slot index (esi): 0x0023cea0, then back to its pool (0x0028bfc0, the pool
// of slot esi below 0x63 at 0x0095f638 +0x38) or, when that refuses or there is no slot, freed; eax as the last
// call leaves it
uint32_t AnimObject_Release(uint32_t object, uint32_t slot, uint32_t eax) {
    if (object == 0) return eax;
    eax = CallRegs(0x0023CEA0, {{&X86Context::edi, object}, {&X86Context::esi, slot}}, {object});
    if (slot != 0xFFFFFFFFu) {
        const uint32_t pool = (int32_t(slot) >= 0 && int32_t(slot) < 0x63) ? at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x38 + slot * 4) : 0;
        eax = CallRegs(0x0028BFC0, {{&X86Context::ecx, pool}, {&X86Context::edi, object}, {&X86Context::esi, slot}}, {object});
        if (eax & 0xFF) return eax;
    }
    return CallRegs(kFree, {{&X86Context::edi, object}, {&X86Context::esi, slot}}, {object});
}

// the object in edi, its slot in esi
DECOMP_FUNC(000231B0) {
    ctx.eax = decomp::AnimObject_Release(ctx.edi, ctx.esi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the point in esi, the lean in xmm1; the yaw, the roll and the distance on the stack
DECOMP_FUNC(002D9CC0) {
    decomp::PM_LeanOffset(ctx.esi, ctx.xmm[1].f[0], decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// AxisMultiplyVec (002A8EE0): the vector at eax through the axis rows at ecx+0xC, +0x18, +0x24, into edx (in: ECX,
// EAX, EDX)
void AxisMultiplyVec(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x18u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x2Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x8u);
    LoadSS(c, 1, R32(c.ecx + 0x24u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.ecx + 0x28u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    return Ret(c);
}

// AxisInvTransformPoint (002A8F60): the point at edx less the origin at eax through the axis rows at eax+0xC, into
// ecx (in: EDX, EAX, ECX)
void AxisInvTransformPoint(X86Context& c) {
    LoadSS(c, 1, R32(c.edx + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);
    LoadSS(c, 2, R32(c.edx + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);
    LoadSS(c, 3, R32(c.eax + 0x14u));
    LoadSS(c, 4, R32(c.eax + 0x10u));
    LoadSS(c, 0, R32(c.edx));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0xCu));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x20u));
    LoadSS(c, 4, R32(c.eax + 0x1Cu));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    LoadSS(c, 4, R32(c.eax + 0x18u));
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[4].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 3, R32(c.eax + 0x2Cu));
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    LoadSS(c, 2, R32(c.eax + 0x28u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.eax + 0x24u));
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);
    return Ret(c);
}

// the same with an entity argument: the value {0x007f964c, 0, 0, *number}, and the handlers get the 16-byte argument
// {*number, 0, f, f} (f the script's 0x00922eb8) in the game's own frame
void G_NotifyWithEntity(uint32_t ent, uint32_t notify, uint32_t number) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp -= 0x10;
    const uint32_t arg = ctx.esp;
    uint32_t record = Method(kHeapAlloc, title_global<uint32_t>(kNotifyPool), {0x14, 0});
    if (record != 0) {
        uint32_t value = Method(kHeapAlloc, title_global<uint32_t>(kValuePool), {0x10, 0});
        if (value != 0) {
            at<uint32_t>(value, 4) = 0;
            at<uint32_t>(value, 8) = 0;
            at<uint32_t>(value, 0) = 0x007F964C;
            at<uint32_t>(value, 0x0C) = at<uint32_t>(number, 0);
        }
        at<uint32_t>(record, 0) = 0;
        at<uint32_t>(record, 4) = 0;
        at<uint32_t>(record, 8) = notify;
        at<uint32_t>(record, 0x0C) = at<uint32_t>(ent, 0x224);
        at<uint32_t>(record, 0x10) = value;
    }
    LinkNotify(record);
    const uint32_t f = title_global<uint32_t>(0x00922EB8);
    title_global<uint32_t>(arg + 8) = f;
    title_global<uint32_t>(arg + 0x0C) = f;
    title_global<uint32_t>(arg + 4) = 0;
    title_global<uint32_t>(arg) = at<uint32_t>(number, 0);
    X86Xmm& x = ctx.xmm[0];
    x.u[0] = f, x.u[1] = 0, x.u[2] = 0, x.u[3] = 0;  // the game's movss of f
    RunHandlers(ent, notify, arg);
    ctx.esp = entry;
}

// G_NotifyWithEntity on other's entity (edi) with ent's own number (+0x224) as the argument, in the game's frame
void G_NotifyWithOwnHandle(uint32_t ent, uint32_t notify) {
    X86Context& ctx = *t_ctx;
    Pushed number(at<uint32_t>(ent, 0x224));
    Call(0x000265A0, {notify, ctx.esp});
}

// G_EntityRunNotifyCallbacks: each of the block's six {notify, handler} pairs (+8) for the notify runs its handler
// (0x002f5d60: the value in eax, the handler in esi, the entity in ecx), then the parent block's (+0x38) with no
// value; whether any ran in al (the rest of eax as the game leaves it)
uint32_t G_EntityRunNotifyCallbacks(uint32_t block, uint32_t ent, uint32_t notify, uint32_t value) {
    uint8_t ran = 0;
    for (uint32_t i = 0; i < 6; i++) {
        const uint32_t pair = block + 0x0C + i * 8;
        if (at<uint32_t>(pair, uint32_t(-4)) != notify) continue;
        CallRegs(0x002F5D60, {{&X86Context::eax, value}, {&X86Context::ecx, ent}, {&X86Context::esi, at<uint32_t>(pair, 0)},
                              {&X86Context::edi, pair}, {&X86Context::ebp, ent}}, {});
        ran = 1;
    }
    const uint32_t parent = at<uint32_t>(block, 0x38);
    if (parent == 0) return ran;
    const uint32_t eax = CallRegs(0x002B6DE0, {{&X86Context::ecx, parent}, {&X86Context::ebp, ent}}, {ent, notify, 0});
    return (eax & ~0xFFu) | uint8_t(ran | uint8_t(eax));
}

// the entity in edi, the notify and a pointer to the other entity's number on the stack (the function pops them)
DECOMP_FUNC(000265A0) {
    decomp::G_NotifyWithEntity(ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// the entity in eax, the notified entity in edi, the notify on the stack
DECOMP_FUNC(0024F570) {
    decomp::G_NotifyWithOwnHandle(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the block in ecx, then the entity, the notify and the value on the stack (ret 0xc)
DECOMP_FUNC(002B6DE0) {
    ctx.eax = decomp::G_EntityRunNotifyCallbacks(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x0C;
}

// Q3's G_RunThink: unless +0x2a4 has 0x4000000, a think time (+0x328) that is due (above 0, not past level.time) is
// cleared and the think (+0x32c, table 0x008da788; G_Error when there is none) runs with the entity and word
void G_RunThink(uint32_t ent, uint32_t word) {
    if (at<uint32_t>(ent, 0x2A4) & 0x4000000) return;
    const int32_t time = at<int32_t>(ent, 0x328);
    if (time <= 0) return;
    if (time > title_global<int32_t>(kLevelTime)) return;
    const uint32_t think = at<uint32_t>(ent, 0x32C);
    at<uint32_t>(ent, 0x328) = 0;
    if (think == 0) Call(0x00248AF0, {0x0083B31C});
    const uint32_t index = at<uint32_t>(ent, 0x32C);
    CallRegs(title_global<uint32_t>(0x008DA788 + index * 4), {{&X86Context::eax, index}, {&X86Context::ecx, word}}, {ent, word});
}

// the entity in esi, the word it passes on on the stack
DECOMP_FUNC(0024AC50) {
    decomp::G_RunThink(ctx.esi, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// G_SetGravityBounds (0024D370): the half extents of 0x950638 (plus and minus) and the value 0x950880 into the
// bounds 0x984D00 and 0x97A8A0
void G_SetGravityBounds(X86Context& c) {
    LoadSS(c, 0, R32(0x950638u));
    c.xmm[1] = c.xmm[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB24u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB28u);
    W32(0x984D04u, c.xmm[0].u[0]);
    W32(0x984D00u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x950880u));
    W32(0x97A8A4u, c.xmm[1].u[0]);
    W32(0x97A8A0u, c.xmm[1].u[0]);
    W32(0x984D08u, c.xmm[0].u[0]);
    return Ret(c);
}

DECOMP_FUNC(0024D370) { decomp::G_SetGravityBounds(ctx); }

// a vector (3 words, copied as they are) into a trajectory: base and current value, the trajectory's delta and the
// three words before the base cleared
void SetTrajectory(uint32_t ent, uint32_t v, uint32_t base, uint32_t current) {
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(ent, base + i) = at<uint32_t>(v, i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(ent, base - 12 + i) = 0;
    at<float>(ent, base + 0x14) = 0.0f;
    at<float>(ent, base + 0x10) = 0.0f;
    at<float>(ent, base + 0x0C) = 0.0f;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(ent, current + i) = at<uint32_t>(v, i);
}

// the spawn var whose key (a script string) is key: its value text, or 0
uint32_t SpawnVar(uint32_t key) {
    const int32_t count = title_global<int32_t>(kSpawnVarCount);
    for (int32_t i = 0; i < count; i++) {
        if (title_global<uint32_t>(kSpawnVars + uint32_t(i) * 8) == key)
            return title_global<uint32_t>(kSpawnVars + 4 + uint32_t(i) * 8);
    }
    return 0;
}

// SV_Trace from start to end with the bounds, as G_Trace and G_TraceCapsule call it: their saved ebx below the
// caller's frame, then the eleven arguments
// (the trace runs with maxs in eax, mins in ecx and results in edx, as the game calls it; its eax is returned)
uint32_t Trace(uint32_t results, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t pass,
               uint32_t mask, uint32_t capsule) {
    X86Context& ctx = *t_ctx;
    ctx.esp -= 4;
    title_global<uint32_t>(ctx.esp) = ctx.ebx;
    const uint32_t eax = CallRegs(kSvTrace,
                                  {{&X86Context::eax, maxs}, {&X86Context::ecx, mins}, {&X86Context::edx, results},
                                   {&X86Context::ebx, start}},
                                  {results, mins, maxs, end, pass, mask, capsule, 0, 0, 0, 0});
    ctx.esp += 4;
    return eax;
}

// a tangent through the game's C library (__CItan), as the game's x87 code takes it
double CrtTan(double x) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    Call(0x0033AF10, {});
    const double result = X87_ST(0);
    x87_pop(ctx);
    return result;
}

// the entity's origin: its position trajectory (+0x20) stopped there, and its current origin (+0x140). Two copies of
// the same function exist in the game.
void G_SetOrigin(uint32_t ent, uint32_t origin) { SetTrajectory(ent, origin, 0x20, 0x140); }

// the entity's angles the same way: angle trajectory (+0x44) and current angles (+0x150)
void G_SetAngle(uint32_t ent, uint32_t angles) { SetTrajectory(ent, angles, 0x44, 0x150); }

// a trigger's contents (+0x134) from its spawnflags (+0x2a0): 0x40000000 unless flag 8, and the flags 1, 2, 4 and 0x10
// add their contents; returns the spawnflags (the game's ecx)
uint32_t G_TriggerContentsFromSpawnflags(uint32_t ent) {
    const uint32_t flags = at<uint32_t>(ent, 0x2A0);
    at<uint32_t>(ent, 0x134) = 0;
    if (!(flags & 0x08)) at<uint32_t>(ent, 0x134) = 0x40000000;
    if (flags & 0x01) at<uint32_t>(ent, 0x134) |= 0x40000;
    if (flags & 0x02) at<uint32_t>(ent, 0x134) |= 0x80000;
    if (flags & 0x04) at<uint32_t>(ent, 0x134) |= 0x100000;
    if (flags & 0x10) at<uint32_t>(ent, 0x134) |= 0x08;
    return flags;
}

// the first entity of a list (+0x2aac count, +0x2ab0 entity pointers, null ones skipped) whose int field at offset
// is value (a field of 0 never matches); 0 when none is
uint32_t G_FindEntityByIntField(uint32_t list, uint32_t offset, uint32_t value) {
    const uint32_t count = at<uint32_t>(list, 0x2AAC);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t ent = at<uint32_t>(list, 0x2AB0 + i * 4);
        if (ent == 0) continue;
        const uint32_t field = at<uint32_t>(ent, offset);
        if (field != 0 && field == value) return ent;
    }
    return 0;
}

// puts the entity's number (+0x224) in the list of 0x00960074 (on: once, marked by flag 0x200000 at +0x2a4; not
// added past 32 though marked) or takes it out (off: the last number moves into its place; the mark stays)
void G_SetEntityInList(uint32_t ent, bool on) {
    const uint32_t flags = at<uint32_t>(ent, 0x2A4);
    if (on && !(flags & kInListFlag)) {
        at<uint32_t>(ent, 0x2A4) = flags | kInListFlag;
        const int32_t count = title_global<int32_t>(kListCount);
        if (count < 0x20) {
            title_global<uint32_t>(kList + uint32_t(count) * 4) = at<uint32_t>(ent, 0x224);
            title_global<int32_t>(kListCount) = count + 1;
        }
        return;
    }
    if (!(at<uint32_t>(ent, 0x2A4) & kInListFlag) || on) return;
    const uint32_t number = at<uint32_t>(ent, 0x224);
    int32_t count = title_global<int32_t>(kListCount);
    for (int32_t i = 0; i < count; i++) {
        if (title_global<uint32_t>(kList + uint32_t(i) * 4) != number) continue;
        if (count != 0) {
            count--;
            title_global<int32_t>(kListCount) = count;
        }
        const uint32_t last = title_global<uint32_t>(kList + uint32_t(count) * 4);
        if (i != count) {
            title_global<uint32_t>(kList + uint32_t(i) * 4) = last;
            return;
        }
    }
}

// queues an event and its parameter (their low bytes): on the client's player state (+0x23c; 4 entries at +0xc8
// and +0xd8 by the sequence +0xc4) or on the entity itself (bytes at +0xb4 and +0xb8 by the sequence +0xb0); the
// event's time (+0x1a8) is the level time
void G_AddEvent(uint32_t ent, uint32_t event, uint32_t parm) {
    const uint8_t e = uint8_t(event), p = uint8_t(parm);
    if (at<uint32_t>(ent, 0x23C) != 0) {
        uint32_t ps = at<uint32_t>(ent, 0x23C);
        at<uint32_t>(ps, 0xC8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = e;
        ps = at<uint32_t>(ent, 0x23C);
        at<uint32_t>(ps, 0xD8 + (at<uint32_t>(ps, 0xC4) & 3) * 4) = p;
        ps = at<uint32_t>(ent, 0x23C);
        at<uint32_t>(ps, 0xC4) = at<uint32_t>(ps, 0xC4) + 1;
    } else {
        at<uint8_t>(ent, 0xB4 + (at<uint32_t>(ent, 0xB0) & 3)) = e;
        at<uint8_t>(ent, 0xB8 + (at<uint32_t>(ent, 0xB0) & 3)) = p;
        at<uint32_t>(ent, 0xB0) = at<uint32_t>(ent, 0xB0) + 1;
    }
    at<uint32_t>(ent, 0x1A8) = title_global<uint32_t>(kLevelTime);
}

// the flat forward vector of an entity's yaw (+0x154, degrees): out = (cos yaw, sin yaw, 0), nothing when out is 0
void Entity_YawToForward(uint32_t entity, uint32_t out) {
    const float radians = at<float>(at<uint32_t>(entity, 0), 0x154) * g(0x0083EDD8);
    GuestArray<float, 2> sc({});  // cos, sin
    CallRegs(kSinCos, {{&X86Context::eax, sc.addr() + 4}, {&X86Context::ecx, sc.addr()}}, {Bits(radians)});
    if (out == 0) return;
    at<float>(out, 0) = g(sc.addr());
    at<float>(out, 4) = g(sc.addr() + 4);
    at<float>(out, 8) = 0.0f;
}

// a trigger's think: its wait is over (+0x328 cleared)
void multi_wait(uint32_t ent) { at<uint32_t>(ent, 0x328) = 0; }

// a trace of a box (mins, maxs) from start to end, skipping pass, through the contents of mask; and the same with
// the box as a capsule
uint32_t G_Trace(uint32_t results, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t pass,
                 uint32_t mask) {
    return Trace(results, start, mins, maxs, end, pass, mask, 0);
}

uint32_t G_TraceCapsule(uint32_t results, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t pass,
                        uint32_t mask) {
    return Trace(results, start, mins, maxs, end, pass, mask, 1);
}

// sound_blend: type 8, no contents, stationary trajectories, flag 0x20 at +0xd4
void SP_sound_blend(uint32_t ent) {
    at<uint32_t>(ent, 0x134) = 0;
    at<uint32_t>(ent, 0x14) = 0;
    at<uint32_t>(ent, 0x38) = 0;
    at<uint8_t>(ent, 0x04) = 0;
    at<uint8_t>(ent, 0x05) = 0;
    const uint32_t flags = at<uint32_t>(ent, 0xD4);
    at<uint8_t>(ent, 0x00) = 8;
    at<float>(ent, 0xBC) = 0.0f;
    at<uint32_t>(ent, 0xD4) = flags | 0x20;
}

// script_vehicle_collmap: no contents, type 0x10
void SP_script_vehicle_collmap(uint32_t ent) {
    at<uint32_t>(ent, 0x134) = 0;
    at<uint8_t>(ent, 0x00) = 0x10;
}

// the spawn var key as an int (atol of its text) into out, else fallback; whether it was there
bool G_SpawnInt(uint32_t key, uint32_t out, uint32_t fallback) {
    const uint32_t text = SpawnVar(key);
    if (text == 0) {
        at<uint32_t>(out, 0) = fallback;
        return false;
    }
    at<uint32_t>(out, 0) = Call(kAtol, {text});
    return true;
}

// the spawn var key as a float (atof of its text, rounded to a float) into out, else fallback; whether it was there.
// value is what the game leaves in xmm0.
bool G_SpawnFloat(uint32_t key, float fallback, uint32_t out, float& value) {
    const uint32_t text = SpawnVar(key);
    if (text == 0) {
        value = fallback;
        at<float>(out, 0) = value;
        return false;
    }
    X86Context& ctx = *t_ctx;
    Call(kAtof, {text});
    value = float(X87_ST(0));
    x87_pop(ctx);
    at<float>(out, 0) = value;
    return true;
}

// clears every live vehicle slot's references to the entity's number (+0x204, +0x208, +0x1cc; live: +0x170 set)
void Vehicle_ClearEntityRefs(uint32_t ent) {
    uint32_t vehicle = title_global<uint32_t>(kVehicles);
    for (uint32_t i = 0; i < title_global<uint16_t>(kVehicleCount); i++, vehicle += 0x340) {
        if (at<uint32_t>(vehicle, 0x170) == 0) continue;
        if (at<uint32_t>(vehicle, 0x204) == at<uint32_t>(ent, 0x224)) at<uint32_t>(vehicle, 0x204) = 0;
        if (at<uint32_t>(vehicle, 0x208) == at<uint32_t>(ent, 0x224)) at<uint32_t>(vehicle, 0x208) = 0;
        if (at<uint32_t>(vehicle, 0x1CC) == at<uint32_t>(ent, 0x224)) at<uint32_t>(vehicle, 0x1CC) = 0;
    }
}

// the physics body (+8) of the record (list 0x008fccf0, count 0x008fcde4) whose entity (+4) is entity, or 0
uint32_t Phys_FindBodyForEntity(uint32_t entity) {
    const uint32_t count = title_global<uint32_t>(0x008FCDE4);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t record = title_global<uint32_t>(0x008FCCF0 + i * 4);
        if (at<uint32_t>(record, 4) == entity) return at<uint32_t>(record, 8);
    }
    return 0;
}

// trigger_hurt's use: turns the hurt on (3) or off (0) (+0x338); with a wait (+0x38c), the next think 50 ms on
// (+0x328, think 0xe at +0x32c) and the next use wait seconds from now (+0x384)
void hurt_use(uint32_t self) {
    const float wait = at<float>(self, 0x38C);
    at<uint32_t>(self, 0x338) = at<uint32_t>(self, 0x338) != 0 ? 0 : 3;
    if (wait == g(0x0083EAFC)) return;
    const int32_t time = title_global<int32_t>(kLevelTime);
    const float ms = wait * g(0x0083EB9C);
    at<uint32_t>(self, 0x328) = uint32_t(time) + 0x32;
    at<uint32_t>(self, 0x32C) = 0x0E;
    at<float>(self, 0x384) = ms + float(title_global<int32_t>(kLevelTime));
}

// trigger_use's use: once the level time passes +0x384, the next use wait (+0x38c) ms on, and unless other is a
// player (+0x23c), the spawnflags' bit 0 flipped
void Use_trigger_use(uint32_t self, uint32_t other) {
    const float now = float(title_global<int32_t>(kLevelTime));
    if (!(now > at<float>(self, 0x384))) return;
    at<float>(self, 0x384) = at<float>(self, 0x38C) + now;
    if (at<uint32_t>(other, 0x23C) != 0) return;
    at<uint32_t>(self, 0x2A0) ^= 1;
}

// the anim tree record (12 bytes, its name first) whose name is name (case ignored), in the table at 0x0095f524 -> +4
// ({count, records}; record 0 skipped); 0 when none is or name is 0
uint32_t G_FindAnimTreeByName(uint32_t name) {
    if (name == 0) return 0;
    const uint32_t table = at<uint32_t>(title_global<uint32_t>(0x0095F524), 4);
    for (uint32_t i = 1; i < at<uint32_t>(table, 0); i++) {
        const uint32_t index = i < at<uint32_t>(table, 0) ? i : 0;
        const uint32_t record = at<uint32_t>(table, 4) + index * 12;
        if (Call(kStricmp, {at<uint32_t>(record, 0), name}) == 0) return record;
    }
    return 0;
}

// a point trace (bounds {0, 0, 0, 1}, kept 16-byte aligned on the game's stack) from start to end through SV_Trace,
// with the two arguments a5 and a6 that tell it how to treat hit locations
uint32_t G_LocationalTrace(uint32_t results, uint32_t start, uint32_t end, uint32_t pass, uint32_t mask, uint32_t a5,
                           uint32_t a6) {
    AlignedFrame frame(0x28);
    const uint32_t a = frame.base();
    for (uint32_t i = 0; i < 16; i += 4) {
        title_global<uint32_t>(a - 0x20 + i) = title_global<uint32_t>(0x0082E290 + i);
        title_global<uint32_t>(a - 0x10 + i) = title_global<uint32_t>(0x0082E290 + i);
    }
    // the game's registers at the trace; its eax is returned
    return CallRegs(kSvTrace,
                    {{&X86Context::eax, a - 0x10}, {&X86Context::ecx, results}, {&X86Context::edx, a - 0x20},
                     {&X86Context::ebx, start}, {&X86Context::esi, title_global<uint32_t>(0x0082E29C)}},
                    {results, a - 0x10, a - 0x20, end, pass, mask, 0, 1, a5, 1, a6});
}

// the entity that blocks ent at origin: a trace of its box from origin to 16 above (as a capsule for type 1, past
// its owner +0x1a0 for type 3, else past itself) through its clip mask (+0x2a8, 0x11 when none), the entity hit
// when it starts solid; 0 when nothing does or the entity's contents are 0x4000000
uint32_t G_TestEntityPosition(uint32_t ent, uint32_t origin) {
    AlignedFrame frame(0x58);
    const uint32_t a = frame.base();
    const uint32_t results = a - 0x40, end = a - 0x50;
    title_global<uint32_t>(results + 0x30) = 0;
    uint32_t mask = at<uint32_t>(ent, 0x2A8);
    if (mask != 0) {
        if (at<uint32_t>(ent, 0x134) == 0x4000000) return 0;
    } else {
        mask = 0x11;
    }
    title_global<float>(end) = at<float>(origin, 0);
    title_global<float>(end + 4) = at<float>(origin, 4);
    title_global<float>(end + 8) = at<float>(origin, 8) + g(0x0083EBB8);
    const uint8_t type = at<uint8_t>(ent, 0);
    const uint32_t pass = type == 3 ? at<uint32_t>(ent, 0x1A0) : at<uint32_t>(ent, 0x224);
    const uint32_t capsule = type == 1 ? 1 : 0;
    CallReg(&X86Context::ebx, origin, kSvTrace, {results, ent + 0xE0, ent + 0xF0, end, pass, mask, capsule, 0, 0, 0, 0});
    if (title_global<uint8_t>(results + 0x3D) == 0) return 0;
    return HandleEnt(title_global<uint32_t>(results + 0x30));
}

// a missile's trace (G_LocationalTrace); when it starts solid: inside a surface with flag 0x800 it counts as no hit
// (fraction 1), otherwise fraction 0 and the 4 floats at +0x10 = start - end
void G_MissileTrace(uint32_t results, uint32_t start, uint32_t pass, uint32_t end, uint32_t mask, uint32_t a5) {
    {
        AlignedFrame frame(0x18);
        Call(0x002600C0, {results, start, end, pass, mask, a5, 0});
    }
    if (at<uint8_t>(results, 0x3D) == 0) return;
    if (at<uint32_t>(results, 0x28) & 0x800) {
        at<uint8_t>(results, 0x3D) = 0;
        at<float>(results, 0x20) = g(0x0083EB20);
        return;
    }
    at<float>(results, 0x20) = 0.0f;
    float d[4];
    for (uint32_t i = 0; i < 4; i++) d[i] = at<float>(start, i * 4) - at<float>(end, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<float>(results, 0x10 + i * 4) = d[i];
}

// a bullet's end point with random spread: out = start (+0x24) + forward * range + right * x + up * y, where (x, y)
// lies at a random angle and a random fraction of range * tan(spread degrees) from the centre (range 0x0083ee50 for
// weapon class 5, else 0x00830bd8). The game keeps the tangent, then the angle, then its cosine in spread's argument
// slot.
void Bullet_RandomSpread(uint32_t fire, uint32_t out, float spread, uint32_t slot) {
    const uint32_t weapon = at<uint32_t>(fire, 0x3C);
    const float range = at<uint32_t>(weapon, 0xA8) == 5 ? g(0x0083EE50) : g(0x00830BD8);
    double v = X87(double(spread) * double(g(0x0083ED00)));
    v = X87(v / double(g(0x0083EB60)));
    title_global<float>(slot) = float(CrtTan(v));
    const float radius = float(X87(double(g(slot)) * double(range)));
    float angle = float(int32_t(Call(0x001EFCC0, {}))) / g(0x0083EBC8);
    angle = angle * g(0x0083EBCC);
    title_global<float>(slot) = angle;
    const float frac = float(int32_t(Call(0x001EFCC0, {}))) / g(0x0083EBC8);
    float radians = angle * g(0x0083ED00);
    radians = radians / g(0x0083EB60);
    GuestArray<float, 1> sine({});
    CallRegs(kSinCos, {{&X86Context::eax, sine.addr()}, {&X86Context::ecx, slot}}, {Bits(radians)});
    float x = g(slot) * frac;
    float y = g(sine.addr()) * frac;
    x = x * radius;
    y = y * radius;
    for (uint32_t i = 0; i < 12; i += 4) {
        const float f = at<float>(fire, i) * range;
        at<float>(out, i) = f + at<float>(fire, 0x24 + i);
    }
    for (uint32_t i = 0; i < 12; i += 4) {
        const float r = at<float>(fire, 0x0C + i) * x;
        at<float>(out, i) = r + at<float>(out, i);
    }
    for (uint32_t i = 0; i < 12; i += 4) {
        const float u = at<float>(fire, 0x18 + i) * y;
        at<float>(out, i) = u + at<float>(out, i);
    }
}

// frees a vehicle entity's effects: 4 or 6 ids at +0x21c of its vehicle (+0x248; 4 when its def, by +0x178, has
// +0x20 = 1) and the one at +0x234, each set to -1
void Vehicle_StopEffects(uint32_t ent) {
    const uint32_t vehicle = at<uint32_t>(ent, 0x248);
    const uint32_t def = title_global<uint32_t>(0x00950A28 + uint32_t(int32_t(at<int16_t>(vehicle, 0x178))) * 4);
    const uint32_t count = at<uint16_t>(def, 0x20) != 1 ? 6 : 4;
    const auto stop = [](uint32_t slot) {
        const uint32_t id = title_global<uint32_t>(slot);
        if (id == 0xFFFFFFFFu) return;
        CallReg(&X86Context::esi, title_global<uint32_t>(0x0095F5B4), 0x0029B620, {id});
        title_global<uint32_t>(slot) = 0xFFFFFFFFu;
    };
    for (uint32_t i = 0; i < count; i++) stop(vehicle + 0x21C + i * 4);
    stop(vehicle + 0x234);
}

// each turret weapon's (class 7) anim script record (0x00987bf8, 16 bytes) cleared, and its function (+8) from the
// table of 0x34 {hash, function} at 0x00927170 by the hash of the weapon's script name (+0x864), 0 when not there
void G_InitTurretAnimScripts() {
    const int32_t last = title_global<int32_t>(0x0095F4D4);
    const uint32_t defs = title_global<uint32_t>(kWeaponDefs);
    for (int32_t i = 0; i <= last; i++) {
        const uint32_t def = at<uint32_t>(defs, uint32_t(i) * 4);
        if (at<uint32_t>(def, 0x98) != 7) continue;
        const uint32_t record = 0x00987BF8 + uint32_t(i) * 0x10;
        for (uint32_t j = 0; j < 16; j += 4) title_global<uint32_t>(record + j) = 0;
        const uint32_t name = at<uint32_t>(def, 0x864);
        if (at<uint8_t>(name, 0) == 0) continue;
        const uint32_t hash = CallRegs(0x00292FE0, {{&X86Context::eax, def}, {&X86Context::ecx, 0}, {&X86Context::edx, name}}, {});
        uint32_t function = 0;
        for (uint32_t j = 0; j < 0x34; j++) {
            if (title_global<uint32_t>(0x00927170 + j * 8) == hash) {
                function = title_global<uint32_t>(0x00927174 + j * 8);
                break;
            }
        }
        title_global<uint32_t>(record + 8) = function;
    }
}

// clears every vehicle slot's physics body (PhysBody_Clear) and in-use word (+0x170); 0x0098537c = the slots
void Vehicle_ResetPool() {
    if (title_global<uint16_t>(kVehicleCount) == 0) {
        title_global<uint32_t>(0x0098537C) = title_global<uint32_t>(kVehicles);
        return;
    }
    int16_t i = 0;
    do {
        const uint32_t offset = uint32_t(int32_t(i)) * 0x340;
        CallReg(&X86Context::edi, title_global<uint32_t>(kVehicles) + offset, 0x002492F0, {});
        at<uint32_t>(title_global<uint32_t>(kVehicles), offset + 0x170) = 0;
        i = int16_t(i + 1);
    } while (int32_t(i) < int32_t(title_global<uint16_t>(kVehicleCount)));
    title_global<uint32_t>(0x0098537C) = title_global<uint32_t>(kVehicles);
}

// the script_vehicle_collmap entity (classname +0x260 = 0x0097a798) whose targetname (+0x264, its text at +6) is name,
// case ignored; 0 when none is
uint32_t Vehicle_FindCollmap(uint32_t name) {
    const uint32_t count = title_global<uint32_t>(kEntities - 4);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t ent = title_global<uint32_t>(kEntities + i * 4);
        if (ent == 0 || at<uint32_t>(ent, 0x260) != title_global<uint32_t>(0x0097A798)) continue;
        const uint32_t target = at<uint32_t>(ent, 0x264);
        if (Call(kStricmp, {target != 0 ? target + 6 : 0, name}) == 0) return ent;
    }
    return 0;
}

// the script_vehicle entity a handle names (0 when none); the error texts are only formatted (va), as in the game
uint32_t Vehicle_FromEntityHandle(uint32_t handle) {
    const uint32_t ent = HandleEnt(handle);
    if (ent == 0) {
        Call(0x002A93D0, {0x0083A110});
        return 0;
    }
    if (at<uint32_t>(ent, 0x260) != title_global<uint32_t>(0x0097A790)) Call(0x002A93D0, {0x0083A158});
    if (at<uint32_t>(ent, 0x248) == 0) Call(0x002A93D0, {0x0083A130});
    return ent;
}

// the file name in path[0..size) after the last '/' or '\\' into dest (*length its length, at most 0xfffe); with
// strip set and a '.' after the first character, the part up to the last '.' through 0x000443e0 instead
void Path_BaseName(uint32_t dest, uint32_t length, uint32_t path, int32_t size, uint8_t strip) {
    int32_t slash = -1, dot = size;
    for (int32_t i = 0; i < size; i++) {
        const char c = at<char>(path, uint32_t(i));
        if (c == '\\' || c == '/') slash = i;
        else if (c == '.') dot = i;
    }
    if (strip != 0 && dot != 0) {
        Call(0x000443E0, {dest, length, path, uint32_t(slash + 1), uint32_t(dot - slash - 1), 0xFFFF});
        return;
    }
    const int32_t start = slash + 1;
    if (start >= 0xFFFF) return;
    int32_t end = size;
    if (end > 0xFFFE) end = 0xFFFE;
    int32_t n = 0;
    for (int32_t i = start; i < end; i++) {
        const char c = at<char>(path, uint32_t(i));
        if (c == 0) break;
        at<char>(dest, uint32_t(n)) = c;
        n++;
    }
    at<int32_t>(length, 0) = n;
    at<char>(dest, uint32_t(n)) = 0;
}

// G_InitGentity: a new entity (0x460 bytes, its memory as the allocator left it) set up for the pool id: the entity
// state cleared (0x002be2e0, eax the entity) and the block at +0xd0 (0x002ceb50), the id at +0x220, no number yet
// (+0x224 0, +0x228 -1), the fields cleared, the script strings (+0x25c ... +0x284 each with its hash after it,
// +0x2f8, +0x3b8 and the seven {word, string} pairs at +0x3d8) made empty (0x0011d5d0), the vector at +0x430 all
// [0x0082eed0] and the same xor 0x0082e0b0 at +0x440; then the string hashes (0x002fb310), the classname the one at
// 0x00984ba4 (0x0011d600) with its hash into +0x260 (0x00292fe0), +0x1a0 ... +0x2b0 and +0x12c cleared, +0x27c and
// +0x264 emptied (0x0011d660), +0x2fc [0x0083eb34], the hashes again and the entity given its number (0x0024f060, edi
// the entity list 0x0097a8c0). Returns the entity; xmm0 and xmm1 as the game leaves them
uint32_t G_InitGentity(uint32_t ent, uint32_t id) {
    X86Context& c = *t_ctx;
    CallRegs(0x002BE2E0, {{&X86Context::eax, ent}, {&X86Context::esi, ent}}, {});
    CallRegs(0x002CEB50, {{&X86Context::eax, ent + 0xD0}, {&X86Context::esi, ent}}, {});
    auto clear = [&](uint32_t from, uint32_t to) {  // the words from..to, both included
        for (uint32_t off = from; off <= to; off += 4) at<uint32_t>(ent, off) = 0;
    };
    auto empty = [&](uint32_t off) {  // a script string with no rep
        CallRegs(0x0011D5D0, {{&X86Context::ecx, ent + off}, {&X86Context::esi, ent}}, {0});
    };
    at<uint32_t>(ent, 0x220) = id;
    at<uint32_t>(ent, 0x224) = 0;
    at<uint32_t>(ent, 0x228) = 0xFFFFFFFF;
    clear(0x22C, 0x258);
    empty(0x25C);
    at<uint32_t>(ent, 0x260) = 0;
    empty(0x264);
    at<uint32_t>(ent, 0x268) = 0;
    empty(0x26C);
    at<uint32_t>(ent, 0x270) = 0;
    empty(0x274);
    at<uint32_t>(ent, 0x278) = 0;
    empty(0x27C);
    empty(0x284);
    at<uint32_t>(ent, 0x28C) = 0;
    at<uint32_t>(ent, 0x290) = 0xFFFFFFFF;
    at<uint8_t>(ent, 0x294) = 0;
    at<uint8_t>(ent, 0x295) = 0;
    at<uint8_t>(ent, 0x297) = 0;
    at<uint8_t>(ent, 0x298) = 0;
    at<uint8_t>(ent, 0x299) = 0;
    clear(0x29C, 0x2B0);
    at<uint32_t>(ent, 0x2F0) = 0;
    at<float>(ent, 0x2F4) = 0.0f;
    empty(0x2F8);
    at<float>(ent, 0x2FC) = 0.0f;
    at<float>(ent, 0x300) = 0.0f;
    clear(0x320, 0x380);
    at<float>(ent, 0x384) = 0.0f;
    at<float>(ent, 0x388) = 0.0f;
    at<float>(ent, 0x38C) = 0.0f;
    at<uint32_t>(ent, 0x3B0) = 0;
    at<uint32_t>(ent, 0x3B4) = 0;
    empty(0x3B8);
    clear(0x3BC, 0x3D4);
    for (uint32_t off = 0x3D8; off < 0x410; off += 8) {
        at<uint32_t>(ent, off) = 0;
        empty(off + 4);
    }
    at<uint16_t>(ent, 0x410) = 0;
    clear(0x414, 0x428);
    at<uint32_t>(ent, 0x450) = 0;
    at<uint32_t>(ent, 0x454) = 0;
    at<uint32_t>(ent, 0x458) = 0xFFFFFFFF;
    at<uint32_t>(ent, 0x260) = 0;
    at<uint32_t>(ent, 0x3C4) = 0;
    at<uint32_t>(ent, 0x3C8) = 0;
    const uint32_t one = title_global<uint32_t>(0x0082EED0);
    uint32_t negated[4];
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(ent, 0x430 + i * 4) = one;
    for (uint32_t i = 0; i < 4; i++) {
        negated[i] = at<uint32_t>(ent, 0x430 + i * 4) ^ title_global<uint32_t>(0x0082E0B0 + i * 4);
        at<uint32_t>(ent, 0x440 + i * 4) = negated[i];
    }
    for (uint32_t off : {0x2C0u, 0x2C4u, 0x2C8u, 0x2D0u, 0x2D4u, 0x2D8u, 0x2E0u, 0x2E4u, 0x2E8u,
                         0x310u, 0x314u, 0x318u, 0x390u, 0x394u, 0x398u, 0x3A0u, 0x3A4u, 0x3A8u})
        at<float>(ent, off) = 0.0f;
    CallReg(&X86Context::esi, ent, 0x002FB310, {});
    CallRegs(0x0011D600, {{&X86Context::ecx, ent + 0x25C}, {&X86Context::esi, ent}}, {0x00984BA4});
    const uint32_t name = at<uint32_t>(ent, 0x25C);
    at<uint32_t>(ent, 0x260) = CallRegs(0x00292FE0, {{&X86Context::edx, name ? name + 6 : 0}, {&X86Context::esi, ent},
                                                     {&X86Context::edi, name}}, {});
    at<uint32_t>(ent, 0x1A0) = 0;
    at<uint32_t>(ent, 0x2B0) = 0;
    at<uint32_t>(ent, 0x1A4) = 0;
    at<uint32_t>(ent, 0x1A8) = 0;
    at<uint32_t>(ent, 0x2A0) = 0;
    at<float>(ent, 0x12C) = 0.0f;
    CallRegs(0x0011D660, {{&X86Context::ecx, ent + 0x27C}, {&X86Context::esi, ent}}, {});
    CallRegs(0x0011D660, {{&X86Context::ecx, ent + 0x264}, {&X86Context::esi, ent}}, {});
    const float value = g(0x0083EB34);
    at<uint32_t>(ent, 0x424) = 0;
    at<uint32_t>(ent, 0x420) = 0;
    at<float>(ent, 0x2FC) = value;
    CallReg(&X86Context::esi, ent, 0x002FB310, {});
    CallRegs(0x0024F060, {{&X86Context::esi, ent}, {&X86Context::edi, 0x0097A8C0}}, {});
    c.xmm[0].u[0] = Bits(value);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    for (uint32_t i = 0; i < 4; i++) c.xmm[1].u[i] = negated[i];
    return ent;
}

// G_Spawn: a new entity from the pool id in eax (-1: the pool table's default at +0x34, the global allocator when
// that is -1 too), the spawn count bumped; 0 when out of memory
uint32_t G_Spawn(uint32_t id) {
    bool try_pool = true;
    if (id == 0xFFFFFFFF) {
        id = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34);
        if (id == 0xFFFFFFFF) try_pool = false;
    }
    const uint32_t ent = AllocGentity(id, try_pool);
    title_global<uint32_t>(0x00985374) += 1;
    return ent;
}

// G_FindConfigstringIndex: the index (from 1) of a name among the configstrings from start + 1 (0x00964ce0, script
// strings, their text at +6), compared without case, up to max (ebx); when it is missing and create is set, the
// first empty slot is given the name (0x002bfd80) and 0x0098601c set for the model and the 0xe0 ranges. 0 for no
// name, when it is missing and not created (the error text built through va and dropped), or when there is no room
uint32_t G_FindConfigstringIndex(uint32_t name, uint32_t start, int32_t max, uint32_t create, uint32_t error) {
    if (!name || !at<uint8_t>(name, 0)) return 0;
    int32_t i = 1;
    for (; i < max; i++) {
        const uint32_t cs = title_global<uint32_t>(0x00964CE0 + (start + uint32_t(i)) * 4);
        const uint32_t text = cs ? cs + 6 : 0;
        if (!at<uint8_t>(text, 0)) break;
        if (!Call(kStricmp, {text, name})) return uint32_t(i);
    }
    if (!create) {
        if (error) Call(0x002A93D0, {0x0083289C, error, name});
        return 0;
    }
    if (i == max) return 0;
    Call(0x002BFD80, {start + uint32_t(i), name});
    if (start == 0x20 || start == 0xE0) title_global<uint32_t>(0x0098601C) = 1;
    return uint32_t(i);
}

uint32_t RidingVehicle(uint32_t ent);

// G_EntityCallNotifyCallback: the script's notify call (0x0095f49c +0x880) for an entity (its number +0x224) with
// the callback record's words (+0, +0, +8, +0xc), or with 0, 0 and the empty value 0x00922eb8 twice when there is
// no record; esi is passed first, as the game has it
uint32_t G_EntityCallNotifyCallback(uint32_t rec, uint32_t ent, uint32_t esi) {
    const uint32_t fn = at<uint32_t>(title_global<uint32_t>(0x0095F49C), 0x880);
    const uint32_t num = at<uint32_t>(ent, 0x224);
    if (rec) {
        const uint32_t r0 = at<uint32_t>(rec, 0);
        return Call(fn, {esi, num, r0, r0, at<uint32_t>(rec, 8), at<uint32_t>(rec, 0xC)});
    }
    const uint32_t empty = title_global<uint32_t>(0x00922EB8);
    return Call(fn, {esi, num, 0, 0, empty, empty});
}

// the handle's address in eax; the entity in eax
DECOMP_FUNC(00013860) {
    ctx.edx = decomp::at<uint32_t>(ctx.eax, 0);
    ctx.ecx = ctx.edx & 0xFFF;
    ctx.eax = decomp::G_EntHandleToEnt(ctx.eax);
    if (int32_t(ctx.ecx) < 0x540) ctx.edx >>= 12;
    decomp::ReturnCdecl(ctx);
}

void SetVectorRegs(X86Context& ctx, uint32_t v) {
    ctx.edx = decomp::at<uint32_t>(v, 4);
    ctx.ecx = decomp::at<uint32_t>(v, 8);
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
}

DECOMP_FUNC(002B76E0) {
    const uint32_t v = ctx.ecx;
    decomp::G_SetOrigin(ctx.eax, v);
    SetVectorRegs(ctx, v);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B7730) {
    const uint32_t v = ctx.ecx;
    decomp::G_SetOrigin(ctx.eax, v);
    SetVectorRegs(ctx, v);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B7640) {
    const uint32_t v = ctx.ecx;
    decomp::G_SetAngle(ctx.eax, v);
    SetVectorRegs(ctx, v);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B7690) {
    const uint32_t v = ctx.ecx;
    decomp::G_SetAngle(ctx.eax, v);
    SetVectorRegs(ctx, v);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax (kept)
DECOMP_FUNC(002482F0) {
    ctx.ecx = decomp::G_TriggerContentsFromSpawnflags(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the list in esi, the field's offset in edi, the value on the stack (the function pops it); the entity in eax
DECOMP_FUNC(0024D700) {
    ctx.eax = decomp::G_FindEntityByIntField(ctx.esi, ctx.edi, decomp::Arg(ctx, 0));
    ctx.ecx = decomp::at<uint32_t>(ctx.esi, 0x2AAC);
    ctx.edx = ctx.esi + ctx.ecx * 4 + 0x2AB0;
    ctx.esp += 8;
}

// on in dl, the entity in ecx
DECOMP_FUNC(002B7500) {
    decomp::G_SetEntityInList(ctx.ecx, (ctx.edx & 0xFF) != 0);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the key in ebx
DECOMP_FUNC(002A8E40) {
    ctx.eax = decomp::G_EntList190_Disable(ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002A8E90) {
    ctx.eax = decomp::G_EntList190_Enable(ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax (kept), the event and its parameter on the stack
DECOMP_FUNC(002A80B0) {
    decomp::G_AddEvent(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the entity pointer's address in eax, out in esi
DECOMP_FUNC(00204DB0) {
    decomp::Entity_YawToForward(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity on the stack; returned in eax
DECOMP_FUNC(002482E0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::multi_wait(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the eleven arguments of G_Trace and G_TraceCapsule on the stack
DECOMP_FUNC(002601E0) {
    using decomp::Arg;
    ctx.eax = decomp::G_Trace(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), Arg(ctx, 5),
                              Arg(ctx, 6));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002601A0) {
    using decomp::Arg;
    ctx.eax = decomp::G_TraceCapsule(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), Arg(ctx, 5),
                                     Arg(ctx, 6));
    decomp::ReturnCdecl(ctx);
}

void InfoNotnull(X86Context& ctx) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::SP_info_notnull(ctx.eax);
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 0x144);
    ctx.edx = decomp::at<uint32_t>(ctx.eax, 0x148);
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
}

DECOMP_FUNC(0024E620) {
    InfoNotnull(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024E5B0) {
    InfoNotnull(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002489F0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::SP_sound_blend(ctx.eax);
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 0xD4);
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002485F0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::SP_script_vehicle_collmap(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the key in edx, out in edi, the fallback on the stack; whether it was there in eax
DECOMP_FUNC(00249D40) {
    ctx.eax = decomp::G_SpawnInt(ctx.edx, ctx.edi, decomp::Arg(ctx, 0)) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the key in edx, the fallback and out on the stack; whether it was there in eax, the value in xmm0
DECOMP_FUNC(00249DA0) {
    float value;
    ctx.eax = decomp::G_SpawnFloat(ctx.edx, decomp::ArgF(ctx, 0), decomp::Arg(ctx, 1), value) ? 1 : 0;
    ctx.xmm[0].f[0] = value;
    decomp::ReturnCdecl(ctx);
}

// the entity in eax; the tree in eax
DECOMP_FUNC(00252BD0) {
    ctx.eax = decomp::G_GetEntAnimTree(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C9780) {
    ctx.eax = decomp::G_GetEntAnimTree(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in edx
DECOMP_FUNC(0024BC00) {
    decomp::Vehicle_ClearEntityRefs(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the list in eax (kept)
DECOMP_FUNC(0024B140) {
    decomp::G_EntityList_Compact(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in edx; the body in eax
DECOMP_FUNC(002253B0) {
    ctx.eax = decomp::Phys_FindBodyForEntity(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// self on the stack
DECOMP_FUNC(00248270) {
    decomp::hurt_use(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// self and other on the stack
DECOMP_FUNC(002488D0) {
    decomp::Use_trigger_use(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the name on the stack; the record in eax
DECOMP_FUNC(002F5790) {
    ctx.eax = decomp::G_FindAnimTreeByName(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the seven arguments on the stack
DECOMP_FUNC(002600C0) {
    using decomp::Arg;
    ctx.eax = decomp::G_LocationalTrace(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), Arg(ctx, 5),
                                        Arg(ctx, 6));
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the origin on the stack; the blocking entity in eax
DECOMP_FUNC(00262BE0) {
    ctx.eax = decomp::G_TestEntityPosition(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// results, start and pass on the stack, the end in edi, the mask in ecx, G_LocationalTrace's sixth argument in eax
DECOMP_FUNC(00262CE0) {
    using decomp::Arg;
    decomp::G_MissileTrace(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.edi, ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the fire record in edi, the end point in esi, the spread on the stack
DECOMP_FUNC(00253CB0) {
    decomp::Bullet_RandomSpread(ctx.edi, ctx.esi, decomp::ArgF(ctx, 0), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax
DECOMP_FUNC(002511C0) {
    decomp::Vehicle_StopEffects(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024ABB0) {
    decomp::G_InitTurretAnimScripts();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024BC70) {
    decomp::Vehicle_ResetPool();
    decomp::ReturnCdecl(ctx);
}

// the name on the stack; the entity in eax
DECOMP_FUNC(0024C2C0) {
    ctx.eax = decomp::Vehicle_FindCollmap(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the handle on the stack; the entity in eax
DECOMP_FUNC(0024C330) {
    ctx.eax = decomp::Vehicle_FromEntityHandle(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// dest, length, path, size and strip on the stack
DECOMP_FUNC(00044500) {
    using decomp::Arg;
    decomp::Path_BaseName(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), int32_t(Arg(ctx, 3)), uint8_t(Arg(ctx, 4)));
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the pool id on the stack (ret 4)
DECOMP_FUNC(002D6BA0) {
    ctx.eax = decomp::G_InitGentity(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool id in eax
DECOMP_FUNC(002D7030) {
    ctx.eax = decomp::G_Spawn(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the origin and the event on the stack
DECOMP_FUNC(002DE2D0) {
    ctx.eax = decomp::G_TempEntity(decomp::Arg(ctx, 0), uint8_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

// the name, the start, create and the error text on the stack, the count in ebx
DECOMP_FUNC(002C39A0) {
    using decomp::Arg;
    ctx.eax = decomp::G_FindConfigstringIndex(Arg(ctx, 0), Arg(ctx, 1), int32_t(ctx.ebx), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024BA60) {
    ctx.eax = decomp::G_ClientInOpenVehicle(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, add on the stack
DECOMP_FUNC(0024BCE0) {
    ctx.eax = decomp::G_VehicleCountRider(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the entity in ecx
DECOMP_FUNC(00248EE0) {
    ctx.eax = decomp::G_GetTouchTypeFlag(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the slot index in eax, out in esi
DECOMP_FUNC(0024DAD0) {
    ctx.eax = decomp::Vehicle_GetTankEntityNum(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the tag name in ecx
DECOMP_FUNC(002E3720) {
    ctx.eax = decomp::G_DObjGetTagMatrixPtr(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// out, name, begin and end on the stack (the function pops them), the field's offset in ebx
DECOMP_FUNC(0024D630) {
    ctx.eax = decomp::G_EntityArray_FindByStringField(ctx.ebx);
    ctx.esp += 4 + 0x10;
}

// the list in esi, the name in edx, the field's offset on the stack (the function pops it)
DECOMP_FUNC(0024D6B0) {
    ctx.eax = decomp::G_FindEntityByStringField(ctx.esi, ctx.edx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the slot's base in edi
DECOMP_FUNC(002DDEA0) {
    ctx.eax = decomp::G_AllocLevelEntity(ctx.edi + 8);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002DDF10) {
    if (decomp::at<uint32_t>(ctx.edi, 4)) {
        ctx.eax = decomp::at<uint32_t>(ctx.edi, 4);
    } else {
        ctx.eax = decomp::G_AllocLevelEntity(ctx.edi + 4);
    }
    decomp::ReturnCdecl(ctx);
}

// the block in edx, the key and the value on the stack (the function pops them)
DECOMP_FUNC(002B6E50) {
    ctx.eax = decomp::G_EntityRemoveNotifyCallback(ctx.edx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// the block in eax, the key and the value on the stack (the function pops them)
DECOMP_FUNC(002B6EA0) {
    ctx.eax = decomp::G_EntityAddNotifyCallback(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// the record in eax, the entity in ecx, esi passed on
DECOMP_FUNC(002F5D60) {
    ctx.eax = decomp::G_EntityCallNotifyCallback(ctx.eax, ctx.ecx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity in esi
DECOMP_FUNC(0024E690) {
    ctx.eax = decomp::G_FloatOnWater(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity in ecx
DECOMP_FUNC(0024BB30) {
    ctx.eax = decomp::G_GetPlayerTurret(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the entity on the stack
DECOMP_FUNC(0024D4D0) {
    decomp::BodySink(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the field table in eax, the structure in ebx
DECOMP_FUNC(0024C5A0) {
    decomp::G_FreeFieldStrings(ctx.eax, ctx.ebx);
    ctx.eax = 0;
    decomp::ReturnCdecl(ctx);
}

// the text in eax
DECOMP_FUNC(00249C00) {
    ctx.eax = decomp::G_AddSpawnVarToken(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the index in eax (-1 for the entity's own), the name in ecx, the entity in edx
DECOMP_FUNC(002D7C60) {
    ctx.eax = decomp::G_SetModel(ctx.edx, ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity, the bone and out on the stack
DECOMP_FUNC(002E3780) {
    using decomp::Arg;
    ctx.eax = decomp::G_DObjGetWorldTagMatrix(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// HudElem_SetFloat (index, value): the float at off set, through xmm0
void HudElem_SetFloat(X86Context& c, uint32_t off) {
    if (!ElemInUse(c)) return;
    c.xmm[0].u[0] = kernel::R32(c.esp + 8);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    kernel::W32(c.eax + off, c.xmm[0].u[0]);
}

// the words at +4, +8, +0x14 and +0x18
DECOMP_FUNC(00015C50) {
    decomp::HudElem_SetWord(ctx, 0x04);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00015C90) {
    decomp::HudElem_SetWord(ctx, 0x08);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00015CD0) {
    decomp::HudElem_SetWord(ctx, 0x14);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00015D10) {
    decomp::HudElem_SetWord(ctx, 0x18);
    decomp::ReturnCdecl(ctx);
}

// +0x6c and the colour (+0xc)
DECOMP_FUNC(00015D50) {
    decomp::HudElem_SetFloat(ctx, 0x6C);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00015D90) {
    decomp::HudElem_SetFloat(ctx, 0x0C);
    decomp::ReturnCdecl(ctx);
}

// the byte at +0x1f
DECOMP_FUNC(00015DD0) {
    decomp::HudElem_SetByte(ctx, 0x1F);
    decomp::ReturnCdecl(ctx);
}

// the arguments on the stack
DECOMP_FUNC(002FADB0) {
    decomp::Ent_IsActor(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002FD490) {
    decomp::Ent_SetRefEntityByte(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00303C70) {
    decomp::Ent_GetTagAngles(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00303CC0) {
    decomp::Ent_GetTagOrigin(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00307550) {
    decomp::G_FindEntsByFieldScr(ctx, 0x278, 0x00307563, 0x00307576, 0x00307584);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003075D0) {
    decomp::G_FindEntsByFieldScr(ctx, 0x260, 0x003075E3, 0x003075F6, 0x00307604);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F9D30) {
    decomp::Ent_IsAiActive(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002FA1E0) {
    decomp::Ent_ClearAiFlag10(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00305150) {
    decomp::Ent_CallWithNames(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F5BB0) {
    decomp::ScrField_SetTarget(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F4FF0) {
    decomp::BroFuncs_Clear(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F7A50) {
    decomp::Ent_SetPartByte58C(ctx);
    decomp::ReturnCdecl(ctx);
}

// the part's flags 0x200000, 0x100000 and 0x80000
DECOMP_FUNC(002F7B60) {
    decomp::Ent_SetPartFlag(ctx, 0x200000);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F7BC0) {
    decomp::Ent_SetPartFlag(ctx, 0x100000);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002F7C20) {
    decomp::Ent_SetPartFlag(ctx, 0x80000);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00305110) {
    decomp::Ent_ByHandleThen(ctx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(003056A0) {
    decomp::Ent_CallWithZero(ctx);
    decomp::ReturnCdecl(ctx);
}

// G_EmptyUnused_2C0033 (002C0033): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2C0033(X86Context& c) {
    return Ret(c);
}

DECOMP_FUNC(002C0033) { decomp::G_EmptyUnused_2C0033(ctx); }
