// Reference only, not compiled: the readable versions of functions of src/decomp/effects/fx.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// CameraShake_SetDistanceScale (ebx the shake's origin or none; the shake and a range, ret 8): the shake's scale
// (+0x2c) is the global shake scale (0x964b80) over a distance: without an origin twice the scale (0x83eba8); else
// the camera's distance (the view matrix 0x62250's translation less the origin; the length by rsqrtss and one
// Newton step, a zero or NaN square kept as is) times the range, at least twice the scale; a distance of 0 gives the
// scale itself. Its frame is 16-aligned below the entry; answers the shake
uint32_t CameraShake_SetDistanceScale(uint32_t origin, uint32_t shake, float range) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t a = ((entry - 4) & ~15u) - 0x68;  // push ebp, the aligned frame
    ctx.esp = a - 8;                                 // push esi, edi
    const float scale = title_global<float>(0x00964B80);
    title_global<float>(a + 4) = scale;
    float d;
    if (origin == 0) {
        d = scale * g(0x0083EBA8);
    } else {
        const uint32_t view = Call(0x00062250, {});
        for (uint32_t k = 0; k < 0x40; k += 4) kernel::W32(a + 0x28 + k, at<uint32_t>(view, k));
        float v[3];
        for (uint32_t i = 0; i < 3; i++) {
            v[i] = title_global<float>(a + 0x58 + i * 4) - at<float>(origin, i * 4);
            v[i] = v[i] * v[i];
        }
        float square = v[0] + v[1];
        square = square + v[2];
        for (int i = 0; i < 4; i++) ctx.xmm[2].f[i] = v[1];  // xmm2 as the game leaves it (the y lane spread)
        const float zero = g(0x0082E680);
        float distance = square;
        if (!(square == zero || square != square || zero != zero)) {
            for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].u[i] = at<uint32_t>(0x0082E670, i * 4);
            const float y = 1.0f / std::sqrt(square);  // rsqrtss, exact as recompiled
            const float sy = square * y;
            const float syy = sy * y;
            float h = g(0x0082E660) - syy;
            h = h * sy;
            distance = h * g(0x0082E670);
            // xmm3 as the game leaves it: s y y, then the other lanes of the squared difference
            ctx.xmm[3].f[0] = syy;
            ctx.xmm[3].f[1] = v[1];
            ctx.xmm[3].f[2] = v[2];
            const float w = title_global<float>(a + 0x64) - at<float>(origin, 0x0C);
            ctx.xmm[3].f[3] = w * w;
        }
        d = distance * range;
        const float least = scale * g(0x0083EBA8);
        if (least > d) d = least;
    }
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0, ctx.xmm[1].u[i] = 0;
    const float zero = g(0x0083EAFC);
    if (d == zero) {  // ordered equal
        ctx.xmm[0].f[0] = g(0x0083EB20);
        at<float>(shake, 0x2C) = ctx.xmm[0].f[0];
        ctx.xmm[1].f[0] = scale * at<float>(shake, 0x2C);
    } else {
        ctx.xmm[0].f[0] = d;
        for (int i = 0; i < 4; i++) ctx.xmm[2].u[i] = 0;
        ctx.xmm[2].f[0] = g(0x0083EB20) / d;
        at<float>(shake, 0x2C) = ctx.xmm[2].f[0];
        ctx.xmm[1].f[0] = scale * ctx.xmm[2].f[0];
    }
    at<float>(shake, 0x2C) = ctx.xmm[1].f[0];
    ctx.esp = entry;
    return shake;
}

// the origin in ebx; the shake and the range (ret 8)
DECOMP_FUNC(002C94D0) {
    ctx.eax = decomp::CameraShake_SetDistanceScale(ctx.ebx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.esp += 4 + 8;
}

// the DObj handle of a weapon's model (cg_weaponInfo 0x00975fa8, 0xc4 bytes each: +0x00 the weapon's model data, its
// handle at +0x8c) into out; 0 for a weapon without one. ecx: the handle (the caller hands eax and ecx on as they are)
uint32_t WeaponModel_GetDObjHandle(uint32_t weapon, uint32_t out) {
    uint32_t handle = title_global<uint32_t>(0x00975FA8 + weapon * 0xC4);
    if (handle != 0) handle = at<uint32_t>(handle, 0x8C);
    title_global<uint32_t>(out) = handle;
    return handle;
}

// the weapon in ecx, out in eax
DECOMP_FUNC(00278E30) {
    ctx.ecx = decomp::WeaponModel_GetDObjHandle(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the effects' random number index (0x90993c) back to 0, or to the saved one (0x909f04)
void FxRandom_Reset() { title_global<uint32_t>(0x0090993C) = 0; }

void FxRandom_Restore() { title_global<uint32_t>(0x0090993C) = title_global<uint32_t>(0x00909F04); }

// a parameter block (ecx): value index of its array (+4) set
void FxParamBlock_Set(uint32_t block, uint32_t index, uint32_t value_bits) {
    at<uint32_t>(at<uint32_t>(block, 4) + index * 4, 0) = value_bits;
}

// whether emitter `index` of a system definition (ecx) is visible: bit 0 of its byte +0xc
uint32_t FxSystemDef_IsEmitterVisible(uint32_t definition, uint32_t index) {
    return at<uint8_t>(at<uint32_t>(definition, 0x50), index * 0x3C + 0xC) & 1;
}

// the global aps memory manager's (0x909f08) allocation and pool registration (thiscall, two arguments)
uint32_t apsAlloc(uint32_t a, uint32_t b) {
    return CallReg(&X86Context::ecx, title_global<uint32_t>(0x00909F08), 0x0009BBA0, {a, b});
}

uint32_t apsAddPool(uint32_t a, uint32_t b) {
    return CallReg(&X86Context::ecx, title_global<uint32_t>(0x00909F08), 0x0009BF50, {a, b});
}

// whether a component (eax) is delayed and its delay (+0x1c) is under 0x83eb4c (flag 1 of +0x2a); xmm0 left with
// the constant when the flag is set
uint32_t FxComponent_DelayDone(uint32_t component) {
    if ((at<uint8_t>(component, 0x2A) & 1) == 0) return 0;
    X86Xmm& x = t_ctx->xmm[0];
    x.f[0] = g(0x0083EB4C);
    x.u[1] = x.u[2] = x.u[3] = 0;
    return x.f[0] > at<float>(component, 0x1C) ? 1 : 0;
}

// a system's (ecx) bounds updated: 0x949e0 with a 32-byte aligned local for its result (the stack argument unused)
uint32_t FxSystem_UpdateBounds(uint32_t system) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, ebp = ctx.ebp;
    kernel::W32(entry - 4, ebp);
    ctx.ebp = entry - 4;
    ctx.esp = ((entry - 4) & ~15u) - 0x20;
    const uint32_t local = ctx.esp;
    const uint32_t r = CallRegs(0x000949E0, {{&X86Context::eax, local}, {&X86Context::ecx, system}}, {local});
    ctx.esp = entry;
    ctx.ebp = ebp;
    return r;
}

// a particle queued to be killed (a ring of 200 at 0x909ba0, next index 0x909ed4) when the emitter (ecx) has
// particles (+0xbc); the next index in eax, else 0
uint32_t FxEmitter_QueueParticleKill(uint32_t emitter, uint32_t particle) {
    if (at<uint32_t>(emitter, 0xBC) == 0) return 0;
    uint32_t i = title_global<uint32_t>(0x00909ED4);
    if (i == 0xC8) i = 0;
    title_global<uint32_t>(0x00909BA0 + i * 4) = particle;
    title_global<uint32_t>(0x00909ED4) = i + 1;
    return i + 1;
}

// a system's (ecx) emitter by name: the name made a 32-byte key in a local (0x11060), looked up in the system's
// definition (+0x48) by 0x964b0
uint32_t FxSystem_FindEmitterByName(uint32_t system, uint32_t name) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t definition = at<uint32_t>(system, 0x48);
    kernel::W32(entry - 0x24, ctx.esi);
    ctx.esp = entry - 0x24;
    const uint32_t key = CallRegs(0x00011060, {{&X86Context::eax, name}, {&X86Context::ecx, entry - 0x20},
                                               {&X86Context::esi, definition}},
                                  {name});
    const uint32_t r = CallRegs(0x000964B0, {{&X86Context::ecx, definition}, {&X86Context::esi, definition}}, {key});
    ctx.esp = entry;
    return r;
}

// the effects' draw buffers flipped (index 0x909f2c of two, the current one 0x909f18[i] into 0x909f3c, the counts
// 0x909f38 and 0x909f48 cleared); the buffer in eax
uint32_t FxBuffers_Flip() {
    int32_t i = title_global<int32_t>(0x00909F2C) + 1;
    title_global<int32_t>(0x00909F2C) = i;
    if (i >= 2) {
        i = 0;
        title_global<int32_t>(0x00909F2C) = 0;
    }
    const uint32_t buffer = title_global<uint32_t>(0x00909F18 + uint32_t(i) * 4);
    title_global<uint32_t>(0x00909F3C) = buffer;
    title_global<uint32_t>(0x00909F38) = 0;
    title_global<uint32_t>(0x00909F48) = 0;
    return buffer;
}

// an effect (esi) freed: its handle released (0x29560) and its slot put on the free list (0x988814, count 0x988810,
// at most 0xf0), the slot's first word the free count; the count in eax
void FX_FreeEffect(uint32_t effect) {
    X86Context& ctx = *t_ctx;
    if (effect == 0) return;
    CallReg(&X86Context::ecx, effect, 0x00029560, {});
    at<uint16_t>(effect, 0) = title_global<uint16_t>(0x00988810);
    const int32_t count = title_global<int32_t>(0x00988810);
    ctx.eax = uint32_t(count);
    if (count >= 0xF0) return;
    title_global<uint32_t>(0x00988814 + uint32_t(count) * 4) = at<uint32_t>(effect, 0);
    title_global<int32_t>(0x00988810) = count + 1;
}

// a component's (eax) entity: its handle (+0xc) checked against the entity table (0x97a968, 0x540 entries)
uint32_t FxComponent_GetEntity(uint32_t component) {
    const uint32_t handle = at<uint32_t>(component, 0xC);
    const uint32_t slot = handle & 0xFFF;
    if (slot >= 0x540) return 0;
    if ((handle >> 12) != title_global<uint32_t>(0x0097A96C + slot * 8)) return 0;
    return title_global<uint32_t>(0x0097A968 + slot * 8);
}

// whether there is room for a definition's particles (its count at +0x56): the pool 0x909994 not full and the
// particle pool's apsPool_HasRoom (ecx 0x909f60)
uint32_t FX_HasParticleRoom(uint32_t definition) {
    const uint32_t pool = title_global<uint32_t>(0x00909994);
    if (at<uint32_t>(pool, 8) == at<uint32_t>(pool, 0xC)) return 0;
    const uint32_t r = CallRegs(0x0009F220, {{&X86Context::ecx, title_global<uint32_t>(0x00909F60)},
                                             {&X86Context::edx, definition}},
                                {uint32_t(int32_t(at<int16_t>(definition, 0x56)))});
    return r != 0 ? 1 : 0;
}

// an emitter's (ecx) particles freed: its block (+0xbc) back to the allocator 0x8bb760 (its +8), its size (+0xc0)
// taken off the use count 0x909ec0; eax the block, or what the allocator left
uint32_t FxEmitter_FreeParticles(uint32_t emitter) {
    StackDepth push_esi(4);
    const uint32_t block = at<uint32_t>(emitter, 0xBC);
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    uint32_t r = block;
    if (block != 0)
        r = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 8),
                 {{&X86Context::eax, block}, {&X86Context::ecx, allocator}, {&X86Context::esi, emitter}}, {block});
    const uint32_t size = at<uint32_t>(emitter, 0xC0);
    if (size != 0) title_global<uint32_t>(0x00909EC0) -= size;
    return r;
}

// a shake/rumble description (eax) destroyed: its two names (+0x38, +0x18) freed (0x11d640, thiscall); eax as the
// last of those leaves it
uint32_t ShakeRumbleDesc_Destroy(uint32_t desc) {
    StackDepth pushes(8);  // esi, edi
    uint32_t r = 0;
    for (uint32_t i = 0; i < 2; i++) {
        const uint32_t name = desc + 0x38 - i * 0x20;
        r = CallRegs(0x0011D640, {{&X86Context::ecx, name}, {&X86Context::esi, name}, {&X86Context::edi, 2 - i}}, {});
    }
    return r;
}

// a memory pool's (ecx) slot table (+0x1c) freed unless it is the pool's own (+0x24), the slots cleared; eax the
// table, or what the allocator left
uint32_t apsMemoryPool_FreeSlots(uint32_t pool) {
    StackDepth push_esi(4);
    const uint32_t slots = at<uint32_t>(pool, 0x1C);
    uint32_t r = slots;
    if (slots != 0) {
        if (slots != pool + 0x24) {
            const uint32_t allocator = title_global<uint32_t>(0x008BB760);
            r = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 8),
                         {{&X86Context::eax, slots}, {&X86Context::ecx, allocator}, {&X86Context::esi, pool}}, {slots});
        }
        at<uint32_t>(pool, 0x1C) = 0;
    }
    at<uint32_t>(pool, 0x18) = 0;
    return r;
}

// a shake/rumble component (ecx) stopped: its shake (+0x60) ended (0x298ca0, eax 0x95f5c4) and its rumble (+0x64)
// let go; eax the rumble
uint32_t FxShakeRumbleComponent_Stop(uint32_t component) {
    StackDepth push_esi(4);
    const uint32_t shake = at<uint32_t>(component, 0x60);
    if (shake != 0) {
        CallRegs(0x00298CA0, {{&X86Context::eax, title_global<uint32_t>(0x0095F5C4)}, {&X86Context::esi, component}},
                 {shake});  // pops its argument
        at<uint32_t>(component, 0x60) = 0;
    }
    const uint32_t rumble = at<uint32_t>(component, 0x64);
    if (rumble != 0) {
        at<uint32_t>(rumble, 0x3C) = 0;
        at<uint32_t>(component, 0x64) = 0;
    }
    return rumble;
}

// whether a component's (ecx) owner is gone: its owner (+0x2c) not in use (+0xc), else when it follows its owner
// (bit 1 of +0x2a) FxComponent_OwnerGone (0x29b0b0); the answer in al, the rest of eax as the game leaves it
uint32_t FxComponentB_IsOwnerGone(uint32_t component) {
    X86Context& ctx = *t_ctx;
    const uint32_t owner = at<uint32_t>(component, 0x2C);
    const uint8_t used = at<uint8_t>(owner, 0xC);
    if (used == 0) {
        ctx.edx = (ctx.edx & ~0xFFu) | used;
        return (owner & ~0xFFu) | 1;
    }
    const uint8_t follows = uint8_t(at<uint8_t>(component, 0x2A) >> 1);
    ctx.edx = (ctx.edx & ~0xFFu) | follows;
    if ((follows & 1) == 0) return owner & ~0xFFu;
    const uint32_t r = CallRegs(0x0029B0B0, {{&X86Context::eax, owner}, {&X86Context::edx, ctx.edx}}, {});
    return (r & ~0xFFu) | ((r & 0xFF) != 0 ? 1 : 0);
}

// an item freed back to a memory pool (ecx): its slot (from the base +0x18, size +0x14) pushed on the free list
// (+0x20, the entries +0x1c of 8 bytes), the use count (+4) down; eax the slot
uint32_t apsMemoryPool_Free(uint32_t pool, uint32_t item) {
    if (item == 0) return 0;
    const int32_t slot = Wrap(item - at<uint32_t>(pool, 0x18)) / at<int32_t>(pool, 0x14);
    const uint32_t entry = at<uint32_t>(pool, 0x1C) + uint32_t(slot) * 8;
    at<uint16_t>(entry, 2) = at<uint16_t>(pool, 0x20);
    at<uint16_t>(pool, 0x20) = uint16_t(slot);
    at<uint32_t>(entry, 4) &= 0xFF000000u;
    at<uint8_t>(entry, 7) = 0;
    at<uint32_t>(pool, 4) -= 1;
    return uint32_t(slot);
}

// an effect stopped (marked for at once, flag 4 of +0x4e, when asked), its systems stopped (0x94ad0) and the effect
// given back to the effect pool (0x909994 + 8)
uint32_t FX_StopEffect(uint32_t effect, uint32_t immediate) {
    StackDepth push_esi(4);
    if (effect == 0) return t_ctx->eax;
    if (immediate != 0) at<uint16_t>(effect, 0x4E) |= 4;
    CallRegs(0x00094AD0, {{&X86Context::ecx, effect}, {&X86Context::esi, effect}}, {});
    return CallRegs(0x0009B770, {{&X86Context::ecx, title_global<uint32_t>(0x00909994) + 8}, {&X86Context::esi, effect}},
                    {effect});
}

// a block of `size` bytes from the allocator 0x8bb760 (its +4: size, alignment 4), with its tag (0x8bb764) and the
// effects flag (0x909948) set for the call, as the array allocations do
uint32_t ArrayAlloc(uint32_t size) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    const uint32_t tag = title_global<uint32_t>(0x008BB764), flag = title_global<uint32_t>(0x00909948);
    kernel::W32(entry - 4, ctx.esi);
    kernel::W32(entry - 8, ctx.edi);
    StackDepth pushes(8);
    title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
    title_global<uint32_t>(0x00909948) = 1;
    const uint32_t r = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 4),
                                {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator},
                                 {&X86Context::edx, size}, {&X86Context::esi, tag}, {&X86Context::edi, flag}},
                                {size, 4});
    title_global<uint32_t>(0x00909948) = flag;
    title_global<uint32_t>(0x008BB764) = tag;
    return r;
}

// an array of `count` pointers
uint32_t apsPtrArray_Alloc(uint32_t count) { return ArrayAlloc(count * 4); }

// an array of `count` 12-byte parameters
uint32_t apsParamArray_Alloc(uint32_t count) { return ArrayAlloc(count * 12); }

// an array (ecx: data, then two 16-bit counts) freed through the allocator's +8, tag and flag set for the call; eax
// as the allocator leaves it
void apsArray_Free(uint32_t array) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.esi);
    StackDepth push_esi(4);
    if (at<uint32_t>(array, 0) == 0) return;
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    const uint32_t flag = title_global<uint32_t>(0x00909948), tag = title_global<uint32_t>(0x008BB764);
    kernel::W32(entry - 8, ctx.ebx);
    kernel::W32(entry - 12, ctx.edi);
    StackDepth pushes(8);
    title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
    title_global<uint32_t>(0x00909948) = 1;
    const uint32_t data = at<uint32_t>(array, 0);
    ctx.eax = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 8),
                       {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator},
                        {&X86Context::edx, data}, {&X86Context::ebx, flag}, {&X86Context::esi, array},
                        {&X86Context::edi, tag}},
                       {data});
    title_global<uint32_t>(0x008BB764) = tag;
    title_global<uint32_t>(0x00909948) = flag;
    at<uint32_t>(array, 0) = 0;
    at<uint16_t>(array, 4) = 0;
    at<uint16_t>(array, 6) = 0;
}

// a box (ecx: mins, maxs as four lanes each) grown by r on every side; xmm0..2 as the game leaves them
void FxBox_Expand(uint32_t box, float r) {
    X86Context& ctx = *t_ctx;
    kernel::W32(ctx.esp - 4, ctx.ebp);
    for (uint32_t i = 0; i < 4; i++) {
        float v = at<float>(box, i * 4);
        v = v - r;
        at<float>(box, i * 4) = v;
    }
    for (uint32_t i = 0; i < 4; i++) {
        const float old = at<float>(box, 0x10 + i * 4);
        float v = r;
        v = v + old;
        at<float>(box, 0x10 + i * 4) = v;
        ctx.xmm[0].f[i] = r;
        ctx.xmm[1].f[i] = old;
        ctx.xmm[2].f[i] = v;
    }
}

// whether a component's (ecx) owner entity is gone: its handle (+0xc) no longer naming a live entity of the table
// 0x97a968, and the component not kept (bit 0 of +0x10); the answer in al, eax's other bits the handle's slot
uint32_t FxComponent_OwnerGone(uint32_t component) {
    X86Context& ctx = *t_ctx;
    const uint32_t handle = at<uint32_t>(component, 0xC);
    const uint32_t slot = handle & 0xFFF;
    uint32_t edx = handle;
    if (slot < 0x540) {
        edx = handle >> 12;
        if (edx == title_global<uint32_t>(0x0097A96C + slot * 8)) {
            edx = title_global<uint32_t>(0x0097A968 + slot * 8);
            if (edx != 0) {
                ctx.edx = edx;
                return slot & ~0xFFu;
            }
        }
    }
    const uint8_t kept = at<uint8_t>(component, 0x10);
    ctx.edx = (edx & ~0xFFu) | kept;
    return (slot & ~0xFFu) | ((kept & 1) ? 0u : 1u);
}

// a curve (ecx: scale +0, value +4, four keys of (time, value) from +8, in use +0x28) at time t, on the x87 stack:
// the value of the first key past t, else value times scale; 0x83eafc when not in use. eax the key, edx its address
void FxCurve_Evaluate(uint32_t curve, float t) {
    X86Context& ctx = *t_ctx;
    if (at<uint32_t>(curve, 0x28) == 0) {
        ctx.eax = 0;
        x87_push(ctx, double(g(0x0083EAFC)));
        return;
    }
    ctx.xmm[0].f[0] = t;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    uint32_t i = 0, key = curve + 8;
    for (; i < 4; i++, key += 8) {
        const float time = at<float>(key, 0);
        ctx.xmm[1].f[0] = time;
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
        if (time > t) {
            ctx.eax = i;
            ctx.edx = key;
            x87_push(ctx, double(at<float>(curve, 0xC + i * 8)));
            return;
        }
    }
    ctx.eax = i;
    ctx.edx = key;
    x87_push(ctx, double(at<float>(curve, 4)));
    X87_ST(0) = X87(X87_ST(0) * double(at<float>(curve, 0)));
}

// memory freed (edi, the tag in esi): back to the aps manager (0x9bea0), else the tag's pool (0x28bfc0, the
// pools 0x95f638 + 0x38, 0..0x62), else the general heap 0x95f6d8 (0x42e30); eax as the last call leaves it
uint32_t FxMem_Free(uint32_t memory, int32_t tag) {
    if (memory == 0) return t_ctx->eax;
    uint32_t r = CallRegs(0x0009BEA0, {{&X86Context::esi, uint32_t(tag)}, {&X86Context::edi, memory}}, {memory});
    if (r != 0) return r;
    if (tag != -1) {
        const uint32_t pools = title_global<uint32_t>(0x0095F638);
        const bool in_range = tag >= 0 && tag < 0x63;
        const uint32_t pool = in_range ? at<uint32_t>(pools, 0x38 + uint32_t(tag) * 4) : 0;
        r = CallRegs(0x0028BFC0, {{&X86Context::eax, in_range ? pools : 0}, {&X86Context::ecx, pool},
                                  {&X86Context::esi, uint32_t(tag)}, {&X86Context::edi, memory}},
                     {memory});  // pops its argument
        if ((r & 0xFF) != 0) return r;
    }
    return CallRegs(0x00042E30, {{&X86Context::eax, r}, {&X86Context::ecx, title_global<uint32_t>(0x0095F6D8)},
                                 {&X86Context::esi, uint32_t(tag)}, {&X86Context::edi, memory}},
                    {memory});
}

// memory allocated (size esi, alignment edi, the tag in ebx): from the aps manager (apsAlloc), else the tag's pool
// (0x28c0f0), else the general heap 0x95f6d8 (0x42de0)
uint32_t FxMem_Alloc(uint32_t size, uint32_t align, int32_t tag) {
    uint32_t r = Call(0x0009BE80, {size, align});
    if (r != 0) return r;
    if (tag != -1) {
        const uint32_t pools = title_global<uint32_t>(0x0095F638);
        const bool in_range = tag >= 0 && tag < 0x63;
        const uint32_t pool = in_range ? at<uint32_t>(pools, 0x38 + uint32_t(tag) * 4) : 0;
        r = CallRegs(0x0028C0F0, {{&X86Context::eax, in_range ? pools : 0}, {&X86Context::ecx, pool}}, {align, size});
        if (r != 0) return r;
    }
    return CallRegs(0x00042DE0, {{&X86Context::eax, r}, {&X86Context::ecx, title_global<uint32_t>(0x0095F6D8)}},
                    {size, align});
}

// an effect handle from the free list (0x988814, count 0x988810) over the effect array 0x95f6e4 (0x1c bytes each),
// cleared; 0 when there is none
uint32_t FX_AllocEffect() {
    const uint32_t base = title_global<uint32_t>(0x0095F6E4);
    if (base == 0 || title_global<uint32_t>(0x00988810) == 0) return 0;
    const uint32_t count = title_global<uint32_t>(0x00988810) - 1;
    title_global<uint32_t>(0x00988810) = count;
    const uint32_t effect = uint32_t(int32_t(title_global<int16_t>(0x00988816 + count * 4))) * 0x1C + base;
    if (effect == 0) return 0;
    at<uint32_t>(effect, 0x0C) = 0;
    at<uint32_t>(effect, 0x10) = 0;
    at<uint16_t>(effect, 0x16) = 0;
    at<uint32_t>(effect, 0x04) = 0;
    at<uint32_t>(effect, 0x08) = 0;
    at<uint32_t>(effect, 0x18) = 0xFFFFFFFF;
    return effect;
}

// whether an effect with serial `id` is in a list (esi: count, then the effects) and still playing (its +0 set or
// flag 2 of +0x50); the answer in al, eax's other bits as the game leaves them
uint32_t FX_IsEffectActive(uint32_t list, uint32_t id) {
    X86Context& ctx = *t_ctx;
    StackDepth push_ebx(4);
    const uint32_t count = at<uint32_t>(list, 0);
    for (uint32_t i = 0; i < count; i++) {
        ctx.edx = list + 4 + i * 4;
        if (at<uint32_t>(at<uint32_t>(list, 4 + i * 4), 0x4C) != id) continue;
        const uint32_t effect = at<uint32_t>(list, 4 + i * 4);
        ctx.ecx = at<uint32_t>(effect, 0x50) >> 1;
        if ((ctx.ecx & 1) != 0 || at<uint32_t>(effect, 0) != 0) return (effect & ~0xFFu) | 1;
        return effect & ~0xFFu;
    }
    ctx.ecx = count;
    return count & ~0xFFu;
}

// an effect played along a direction (eax): an axis built from it (0x29a430: edi the direction, esi and ebx the
// other two rows) and the effect played with it (0x23d5a0: eax the axis, ecx the second argument, the first on
// the stack)
uint32_t FX_PlayEffectAlongDir(uint32_t dir, uint32_t effect, uint32_t where) {
    const uint32_t entry = t_ctx->esp;
    StackDepth frame(0x30);  // 0x24 of locals, ebx, esi, edi
    const uint32_t axis = entry - 0x24;
    title_global<uint32_t>(entry - 0xC) = at<uint32_t>(dir, 0);
    title_global<uint32_t>(entry - 8) = at<uint32_t>(dir, 4);
    title_global<uint32_t>(entry - 4) = at<uint32_t>(dir, 8);
    CallRegs(0x0029A430, {{&X86Context::eax, dir}, {&X86Context::ebx, entry - 0x18}, {&X86Context::esi, axis},
                          {&X86Context::edi, entry - 0xC}},
             {});
    return CallRegs(0x0023D5A0, {{&X86Context::eax, axis}, {&X86Context::ecx, where}, {&X86Context::ebx, entry - 0x18},
                                 {&X86Context::esi, axis}, {&X86Context::edi, entry - 0xC}},
                    {effect});
}

// a system (esi) run ahead by `time` (its age +0x40 set back first) in steps of 0x83066c through 0x94c60; ecx
// left with the last step's time (the slot it was pushed from), eax, xmm0 and xmm1 as the game leaves them
void FxSystem_Prewarm(uint32_t system, float time) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ecx);
    StackDepth push_ecx(4);
    float age = at<float>(system, 0x40);
    age = age - time;
    at<float>(system, 0x40) = age;
    ctx.xmm[1].f[0] = time;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    if (!(time > 0.0f)) {
        ctx.ecx = title_global<uint32_t>(entry - 4);
        return;
    }
    float step = 0.0f;
    for (;;) {
        step = step + g(0x0083066C);
        title_global<float>(entry - 4) = step;
        float at_time = step;
        at_time = at_time + at<float>(system, 0x40);
        ctx.eax = CallReg(&X86Context::ecx, system, 0x00094C60, {Bits(at_time)});  // pops its argument
        if (!(time > title_global<float>(entry - 4))) break;
        step = title_global<float>(entry - 4);
    }
    ctx.xmm[0].f[0] = time;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.ecx = title_global<uint32_t>(entry - 4);
}

// a random value around `base` over 2^octaves (pow through the C library on the x87 stack, the game's own random
// seed 0x8d5a70): base / s + (base * s - base / s) * r / 32768; the second argument's slot reused for the
// intermediate values; the result in xmm0
float FX_RandomInOctaves(float base, float octaves, uint32_t octaves_slot) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, kernel::G<double>(0x0083ED38));
    x87_push(ctx, double(octaves));
    Call(0x001F1A6C, {});  // pow
    const float spread = float(X87_ST(0));
    x87_pop(ctx);
    const uint32_t seed = title_global<uint32_t>(0x008D5A70) * 0x343FDu + 0x269EC3u;
    title_global<uint32_t>(0x008D5A70) = seed;
    const uint32_t r = seed >> 17;
    double rd = double(int32_t(r));
    if (int32_t(r) < 0) rd = X87(rd + double(g(0x0083EB2C)));
    const float rf = float(rd);
    title_global<float>(octaves_slot) = rf;
    float hi = spread;
    hi = hi * base;
    float lo = base;
    lo = lo / spread;
    hi = hi - lo;
    hi = hi * rf;
    hi = hi / g(0x0083EBC8);
    hi = hi + lo;
    ctx.xmm[1].f[0] = lo;
    ctx.xmm[2].f[0] = spread;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    return hi;
}

// a box's (ecx) bounding sphere into out (centre, then the radius at +0xc): FxBox_Center (0x95990) into an aligned
// local, FxBox_Radius (0x95d60) on the x87 stack
void FxBox_Sphere(uint32_t box, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, ebp = ctx.ebp;
    kernel::W32(entry - 4, ebp);
    ctx.ebp = entry - 4;
    const uint32_t base = ((entry - 4) & ~15u) - 0x1C - 4;
    kernel::W32(base, ctx.esi);
    ctx.esp = base;
    const uint32_t local = base + 0x10;
    const uint32_t centre = CallRegs(0x00095990, {{&X86Context::eax, local}, {&X86Context::esi, box}}, {local});
    uint32_t v[4];
    for (uint32_t i = 0; i < 4; i++) v[i] = at<uint32_t>(centre, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(local, i * 4) = v[i];
    CallRegs(0x00095D60, {{&X86Context::ecx, box}, {&X86Context::esi, box}}, {});
    at<float>(out, 0xC) = float(X87_ST(0));
    x87_pop(ctx);
    at<uint32_t>(out, 0) = at<uint32_t>(local, 0);
    at<uint32_t>(out, 4) = at<uint32_t>(local, 4);
    at<uint32_t>(out, 8) = at<uint32_t>(local, 8);
    ctx.xmm[0].u[0] = at<uint32_t>(local, 8);
    ctx.eax = out;
    ctx.esp = entry;
    ctx.ebp = ebp;
}

// an element list's (ecx) death effect (its +8 → +4 → +8) spawned (0x956e0) at a position (four floats copied to
// an aligned local) for a particle, with the effects owner 0x909998
uint32_t apsElementList_SpawnDeathEffect(uint32_t list, uint32_t particle, uint32_t position) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, ebp = ctx.ebp;
    kernel::W32(entry - 4, ebp);
    ctx.ebp = entry - 4;
    const uint32_t local = ((entry - 4) & ~15u) - 0x10;
    ctx.esp = local;
    uint32_t r = at<uint32_t>(list, 8);
    if (r != 0) {
        r = at<uint32_t>(at<uint32_t>(r, 4), 8);
        if (r != 0) {
            for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(local, i) = at<uint32_t>(position, i);
            for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = at<uint32_t>(local, i * 4);
            r = CallRegs(0x000956E0, {{&X86Context::eax, local}, {&X86Context::ecx, particle},
                                      {&X86Context::edx, title_global<uint32_t>(0x00909998)}},
                         {particle, local, r, title_global<uint32_t>(0x00909998)});
        }
    }
    ctx.esp = entry;
    ctx.ebp = ebp;
    return r;
}

// whether every component of an effect (ebx: count, then the components) is finished (their table's +0x28); the
// answer in al, eax's other bits as the game leaves them
uint32_t FX_EffectComponentsFinished(uint32_t list) {
    StackDepth pushes(8);  // esi, edi
    uint32_t eax = at<uint32_t>(list, 0);
    for (uint32_t i = 0; i < at<uint32_t>(list, 0); i++) {
        const uint32_t component = at<uint32_t>(list, 4 + i * 4);
        const uint32_t table = at<uint32_t>(component, 0);
        const uint32_t r = CallRegs(at<uint32_t>(table, 0x28), {{&X86Context::eax, table}, {&X86Context::ecx, component},
                                                                {&X86Context::esi, i}, {&X86Context::edi, list + 4 + i * 4}},
                                    {});
        if ((r & 0xFF) == 0) return r & ~0xFFu;
        eax = at<uint32_t>(list, 0);
    }
    return (eax & ~0xFFu) | 1;
}

// an array (ecx) resized to `count` elements of `size` bytes through the allocator's +0xc (data, bytes, alignment
// 4), tag and flag set for the call; 0 when it has no data. The array keeps its old pointer. (The two callers keep
// the size and the allocator's table in edx and ebx the other way round.)
uint32_t ArrayResize(uint32_t array, uint32_t count, uint32_t size) {
    X86Context& ctx = *t_ctx;
    if (at<uint32_t>(array, 0) == 0) return 0;
    const uint32_t entry = ctx.esp;
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    const uint32_t tag = title_global<uint32_t>(0x008BB764), flag = title_global<uint32_t>(0x00909948);
    kernel::W32(entry - 4, ctx.ebx);
    kernel::W32(entry - 8, ctx.esi);
    kernel::W32(entry - 12, ctx.edi);
    StackDepth pushes(12);
    title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
    title_global<uint32_t>(0x00909948) = 1;
    const uint32_t r = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 0xC),
                                {{&X86Context::eax, allocator}, {&X86Context::ecx, allocator},
                                 {&X86Context::edx, size == 4 ? at<uint32_t>(allocator, 0) : count * size},
                                 {&X86Context::ebx, size == 4 ? count * size : at<uint32_t>(allocator, 0)},
                                 {&X86Context::esi, tag}, {&X86Context::edi, flag}},
                                {at<uint32_t>(array, 0), count * size, 4});
    title_global<uint32_t>(0x00909948) = flag;
    title_global<uint32_t>(0x008BB764) = tag;
    return r;
}

// a memory pool's slot table: `count` 8-byte slots from the allocator (its +4, with the given alignment), each one's
// links set to none (0xffff) and its flags and owner cleared
uint32_t apsMemoryPool_AllocSlots(int32_t count, uint32_t align) {
    X86Context& ctx = *t_ctx;
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    StackDepth push_esi(4);
    const uint32_t table = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 4),
                                    {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator},
                                     {&X86Context::edx, uint32_t(count) * 8}, {&X86Context::esi, uint32_t(count)}},
                                    {uint32_t(count) * 8, align});
    if (count <= 0) return table;
    uint32_t p = table + 4;
    for (int32_t n = count; n != 0; n--, p += 8) {
        if (p - 4 == 0) continue;
        at<uint32_t>(p, 0) &= 0xFF000000u;
        at<uint16_t>(p - 4, 0) = 0xFFFF;
        at<uint16_t>(p - 2, 0) = 0xFFFF;
        at<uint8_t>(p + 3, 0) = 0;
    }
    ctx.ecx = p;
    ctx.edx = 0xFFFFFFFF;
    return table;
}

// a system's (ecx) saved parameters (+0x5c, 12-byte entries: block, index, value; count +0x62) swapped with their
// blocks' values through FxParamBlock_Set; ecx left with the last value (the slot it was pushed from), eax as the
// game leaves it
uint32_t FxSystem_SwapParams(uint32_t system) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ecx);
    StackDepth pushes(12);  // ecx (the local), esi, edi
    uint32_t eax = uint32_t(int32_t(at<int16_t>(system, 0x62))) * 3;
    const uint32_t begin = at<uint32_t>(system, 0x5C);
    const uint32_t end = begin + eax * 4;
    for (uint32_t e = begin; e != end; e += 0xC) {
        const uint32_t block = at<uint32_t>(e, 0);
        const uint32_t index = at<uint32_t>(e, 4);
        const uint32_t old = at<uint32_t>(at<uint32_t>(block, 4) + index * 4, 0);
        title_global<uint32_t>(entry - 4) = old;
        ctx.xmm[0].u[0] = old;
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        eax = CallRegs(0x0009C330, {{&X86Context::eax, index}, {&X86Context::ecx, block},
                                    {&X86Context::edx, at<uint32_t>(e, 8)}, {&X86Context::esi, e},
                                    {&X86Context::edi, end}},
                       {index, at<uint32_t>(e, 8)});  // pops its arguments
        at<uint32_t>(e, 8) = title_global<uint32_t>(entry - 4);
        ctx.xmm[0].u[0] = title_global<uint32_t>(entry - 4);
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    }
    ctx.ecx = title_global<uint32_t>(entry - 4);
    return eax;
}

// the global effect systems (0x9099ac, count 0x909b8c) drawn: the list prepared (0x95250 on 0x9099a8 with
// 0x95f6e0), the lights (0x6f7c0) set to 0.4 grey (0x6f8d0) and each system drawn with them (FxSystem_Draw); eax
// the count
uint32_t FX_DrawGlobalSystems() {
    StackDepth pushes(8);  // esi, edi
    CallReg(&X86Context::ecx, 0x009099A8, 0x00095250, {title_global<uint32_t>(0x0095F6E0)});  // pops its argument
    const uint32_t lights = Call(0x0006F7C0, {});
    CallReg(&X86Context::edi, lights, 0x0006F8D0, {0x3ECCCCCD, 0x3ECCCCCD, 0x3ECCCCCD});
    for (int32_t i = 0; i < title_global<int32_t>(0x00909B8C); i++)
        CallRegs(0x00094F60, {{&X86Context::ecx, title_global<uint32_t>(0x009099AC + uint32_t(i) * 4)},
                                  {&X86Context::esi, uint32_t(i)}, {&X86Context::edi, lights}},
                     {lights});  // pops its argument
    return title_global<uint32_t>(0x00909B8C);
}

// an effect handle (ecx) released: its effect (+4) stopped (FX_StopEffect), with its memory tag (+0x18) set and
// the random index kept around the stop when it has one; eax as the last call leaves it
uint32_t FX_ReleaseEffectHandle(uint32_t handle) {
    StackDepth push_esi(4);
    const uint32_t effect = at<uint32_t>(handle, 4);
    if (effect == 0) return t_ctx->eax;
    const uint32_t tag = at<uint32_t>(handle, 0x18);
    if (tag == 0xFFFFFFFF) {
        const uint32_t r = CallRegs(0x00095210, {{&X86Context::ecx, effect}, {&X86Context::esi, handle}}, {effect, 0});
        at<uint32_t>(handle, 4) = 0;
        return r;
    }
    title_global<uint32_t>(0x008BB764) = tag;
    title_global<uint32_t>(0x00909948) = 1;
    CallRegs(0x0009B9C0, {{&X86Context::eax, tag}, {&X86Context::ecx, effect}, {&X86Context::esi, handle}}, {});
    CallRegs(0x00095210, {{&X86Context::ecx, effect}, {&X86Context::esi, handle}}, {at<uint32_t>(handle, 4), 0});
    const uint32_t r = CallReg(&X86Context::esi, handle, 0x0009BEC0, {});
    at<uint32_t>(handle, 4) = 0;
    title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
    title_global<uint32_t>(0x00909948) = 0;
    return r;
}

// a system's (ecx) matrix set (0x95fd0 with its definition +0x48) and passed to each of its emitters (+0x54, count
// +0x5a) through FxEmitter_SetMatrix; eax as the last call leaves it
uint32_t FxSystem_SetMatrix(uint32_t system, uint32_t matrix) {
    StackDepth pushes(12);  // ebx, esi, edi
    uint32_t r = CallRegs(0x00095FD0, {{&X86Context::eax, matrix}, {&X86Context::ecx, at<uint32_t>(system, 0x48)},
                                       {&X86Context::edi, system}},
                          {system, at<uint32_t>(system, 0x48), matrix});
    const uint32_t begin = at<uint32_t>(system, 0x54);
    const uint32_t count = uint32_t(int32_t(at<int16_t>(system, 0x5A)));
    const uint32_t end = begin + count * 4;
    r = begin;
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t emitter = at<uint32_t>(p, 0);
        if (emitter == 0) continue;
        r = CallRegs(0x000972C0, {{&X86Context::eax, r}, {&X86Context::ecx, emitter}, {&X86Context::edx, count},
                                  {&X86Context::ebx, end}, {&X86Context::esi, p}, {&X86Context::edi, system}},
                     {system});  // pops its argument
    }
    t_ctx->edx = count;
    return r;
}

// a random spawn action (ecx: its generator +0xc → +0x40): the time left (the data's +0x80) run down by `time`, and
// one particle counted per interval the generator draws (its table +4: 1, the time slot) until it is above 0; the
// two argument slots reused for the running values, as the game does; the count in eax
uint32_t apsActionRandomSpawn_Count(uint32_t action, uint32_t data, uint32_t data_slot, uint32_t time_slot) {
    X86Context& ctx = *t_ctx;
    const uint32_t generator = at<uint32_t>(at<uint32_t>(action, 0xC), 0x40);
    StackDepth pushes(12);  // ebx, esi, edi
    float left = at<float>(data, 0x80);
    left = left - title_global<float>(time_slot);
    title_global<float>(data_slot) = left;
    ctx.xmm[1].u[0] = ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    uint32_t count = 0;
    if (!(0.0f < left || left != left)) {
        do {
            count++;
            CallRegs(at<uint32_t>(at<uint32_t>(generator, 0), 4),
                     {{&X86Context::eax, time_slot}, {&X86Context::ecx, generator}, {&X86Context::edx, at<uint32_t>(generator, 0)},
                      {&X86Context::ebx, data}, {&X86Context::esi, generator}, {&X86Context::edi, count}},
                     {1, time_slot});  // pops its arguments
            left = title_global<float>(time_slot);
            left = left + title_global<float>(data_slot);
            title_global<float>(data_slot) = left;
        } while (0.0f >= left);
    }
    ctx.xmm[0].f[0] = left;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<float>(data, 0x80) = left;
    return count;
}

// a sound component's (esi) destructor: its sound (+0x64, a handle of the table 0x962860) stopped (0x2c3400, edi
// the sound) while it is still live, the base class's table (0x837624) set and its +4 cleared
void FxSoundComponent_Dtor(uint32_t component) {
    X86Context& ctx = *t_ctx;
    const uint32_t handle = at<uint32_t>(component, 0x64);
    const uint32_t slot = handle & 0xFFF;
    at<uint32_t>(component, 0) = 0x00837674;
    ctx.eax = slot;
    ctx.ecx = handle;
    if (slot < 0x200) {
        StackDepth push_edi(4);
        ctx.edx = handle >> 12;
        if (ctx.edx == title_global<uint32_t>(0x00962864 + slot * 8) && title_global<uint32_t>(0x00962860 + slot * 8) != 0) {
            const uint32_t sound = title_global<uint32_t>(0x00962860 + slot * 8);  // the same lookup again
            ctx.eax = CallRegs(0x002C3400, {{&X86Context::eax, slot}, {&X86Context::ecx, handle >> 12},
                                            {&X86Context::edx, title_global<uint32_t>(0x00962864 + slot * 8)},
                                            {&X86Context::edi, sound}},
                               {});
        } else if (ctx.edx == title_global<uint32_t>(0x00962864 + slot * 8)) {
            ctx.eax = 0;
        }
    }
    at<uint32_t>(component, 0) = 0x00837624;
    at<uint32_t>(component, 4) = 0;
}

// the component freed to its pool (0x44910 on 0x95f5cc) when asked (bit 0 of the flags)
void FreeComponent(uint32_t component, uint32_t flags) {
    if (flags & 1) CallReg(&X86Context::ecx, title_global<uint32_t>(0x0095F5CC), 0x00044910, {component});
}

// a sound component's deleting destructor (ecx, the flags on the stack)
void FxSoundComponent_DeletingDtor(uint32_t component, uint32_t flags) {
    StackDepth push_esi(4);
    CallReg(&X86Context::esi, component, 0x0029EE30, {});
    FreeComponent(component, flags);
}

// a particle component's deleting destructor (ecx, the flags on the stack): its system (+0x2c → +4) told to stop,
// or the reference cleared when it has none
void FxParticleComponent_DeletingDtor(uint32_t component, uint32_t flags) {
    StackDepth push_esi(4);
    at<uint32_t>(component, 0) = 0x008375E0;
    const uint32_t owner = at<uint32_t>(component, 0x2C);
    if (owner != 0) {
        const uint32_t system = at<uint32_t>(owner, 4);
        if (system != 0)
            CallRegs(0x00094800, {{&X86Context::eax, system}, {&X86Context::ecx, system}, {&X86Context::esi, component}},
                     {});  // FxSystem_Stop
        else
            at<uint32_t>(component, 0x2C) = 0;
    }
    at<uint32_t>(component, 0) = 0x00837624;
    at<uint32_t>(component, 4) = 0;
    FreeComponent(component, flags);
}

// a shake/rumble component's deleting destructor (ecx, the flags on the stack): its shake ended and rumble let go
void FxShakeRumbleComponent_DeletingDtor(uint32_t component, uint32_t flags) {
    StackDepth pushes(8);  // esi, edi
    at<uint32_t>(component, 0) = 0x008376D0;
    const uint32_t shake = at<uint32_t>(component, 0x60);
    if (shake != 0) {
        CallRegs(0x00298CA0, {{&X86Context::eax, title_global<uint32_t>(0x0095F5C4)}, {&X86Context::esi, component},
                              {&X86Context::edi, 0}},
                 {shake});  // pops its argument
        at<uint32_t>(component, 0x60) = 0;
    }
    const uint32_t rumble = at<uint32_t>(component, 0x64);
    if (rumble != 0) {
        at<uint32_t>(rumble, 0x3C) = 0;
        at<uint32_t>(component, 0x64) = 0;
    }
    at<uint32_t>(component, 0) = 0x00837624;
    at<uint32_t>(component, 4) = 0;
    if (flags & 1)
        CallRegs(0x00044910, {{&X86Context::ecx, title_global<uint32_t>(0x0095F5CC)}, {&X86Context::edi, 0}}, {component});
}

// an entity's (eax) sound notification ended: its notify handle (+0x3c4) released (0x2b75c0) and cleared with +0x3c8
void Entity_EndSoundNotify(uint32_t entity) {
    StackDepth push_esi(4);
    if (entity == 0) return;
    const uint32_t notify = at<uint32_t>(entity, 0x3C4);
    t_ctx->eax = notify;
    if (notify == 0) return;
    t_ctx->eax = CallRegs(0x002B75C0, {{&X86Context::eax, notify}, {&X86Context::esi, entity}}, {notify});  // pops it
    at<uint32_t>(entity, 0x3C4) = 0;
    at<uint32_t>(entity, 0x3C8) = 0;
}

// a DObj handle (at eax) resolved through the table 0x981418 (0x540 entries); 0 when stale
uint32_t DObjHandle_Resolve(uint32_t at_handle) {
    const uint32_t handle = at<uint32_t>(at_handle, 0);
    const uint32_t slot = handle & 0xFFF;
    t_ctx->ecx = slot;
    t_ctx->edx = handle;
    if (slot >= 0x540) return 0;
    t_ctx->edx = handle >> 12;
    if ((handle >> 12) != title_global<uint32_t>(0x0098141C + slot * 8)) return 0;
    return title_global<uint32_t>(0x00981418 + slot * 8);
}

// a 32-byte string (esi) formatted (vsprintf 0x1eea95 with the caller's arguments), its length kept in its last byte
uint32_t FixedStr32_Format(uint32_t str, uint32_t format, uint32_t args) {
    at<uint8_t>(str, 0x1F) = 0;
    at<uint8_t>(str, 0) = 0;
    CallRegs(0x001EEA95, {{&X86Context::eax, args}, {&X86Context::ecx, format}}, {str, format, args});
    uint32_t n = 0;
    while (at<uint8_t>(str, n) != 0) n++;
    at<uint8_t>(str, 0x1F) = uint8_t(n);
    t_ctx->edx = str + 1;
    t_ctx->ecx &= ~0xFFu;
    return str;
}

// the effect lights (0x988714, count 0x98871c) each freed (0x428d0) and the list emptied (0x13970: ebx 0, esi the
// list)
uint32_t FX_FreeAllEffectLights() {
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t begin = title_global<uint32_t>(0x00988714);
    const uint32_t end = begin + title_global<uint32_t>(0x0098871C) * 4;
    for (uint32_t p = begin; p != end; p += 4)
        if (at<uint32_t>(p, 0) != 0)
            CallRegs(0x000428D0, {{&X86Context::eax, at<uint32_t>(p, 0)}, {&X86Context::esi, p}, {&X86Context::edi, end}},
                     {at<uint32_t>(p, 0)});
    return CallRegs(0x00013970, {{&X86Context::ebx, 0}, {&X86Context::esi, 0x00988714}, {&X86Context::edi, end}}, {});
}

// a shake/rumble description (esi) set up: its two names (+0x18, +0x38) emptied (0x11d5d0), flags cleared and its
// two ranges 0 to 0x83eb20; xmm0 0 and xmm1 the constant after
uint32_t ShakeRumbleDesc_Init(uint32_t desc) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // ebp, edi
    for (uint32_t i = 0; i < 2; i++) {
        const uint32_t name = desc + 0x18 + i * 0x20;
        CallRegs(0x0011D5D0, {{&X86Context::ecx, name}, {&X86Context::edi, name}, {&X86Context::ebp, 2 - i}}, {0});
    }
    const float one = g(0x0083EB20);
    at<uint8_t>(desc, 0) = 0;
    at<float>(desc, 4) = 0.0f;
    at<float>(desc, 8) = one;
    at<float>(desc, 0xC) = 0.0f;
    at<float>(desc, 0x10) = one;
    at<float>(desc, 0x14) = 0.0f;
    at<uint8_t>(desc, 0x1C) = 0;
    at<uint8_t>(desc, 0x20) = 0;
    at<float>(desc, 0x24) = 0.0f;
    at<float>(desc, 0x28) = one;
    at<float>(desc, 0x2C) = 0.0f;
    at<float>(desc, 0x30) = one;
    at<float>(desc, 0x34) = 0.0f;
    at<uint8_t>(desc, 0x3C) = 0;
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].f[0] = one;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    return desc;
}

// every system in a list (ecx: count +0x1e4, systems from +4) has its bounds updated (0x949e0, ret 4), with a
// 16-byte aligned local for the result; eax the count
uint32_t FxSystemList_UpdateBounds(uint32_t list) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, ebp = ctx.ebp;
    kernel::W32(entry - 4, ebp);
    const uint32_t frame = (entry - 4) & ~15u;
    kernel::W32(frame - 0x28, ctx.ebx);
    kernel::W32(frame - 0x2C, ctx.esi);
    kernel::W32(frame - 0x30, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = frame - 0x30;
    const uint32_t local = frame - 0x20;
    int32_t i = 0;
    uint32_t count = at<uint32_t>(list, 0x1E4);
    for (; i < int32_t(count); i++) {
        const uint32_t system = at<uint32_t>(list, 4 + i * 4);
        if (system != 0)
            CallRegs(0x000949E0, {{&X86Context::eax, local}, {&X86Context::ecx, system}, {&X86Context::ebx, list},
                                  {&X86Context::esi, list + 4 + i * 4}, {&X86Context::edi, uint32_t(i)}},
                     {local});
        count = at<uint32_t>(list, 0x1E4);
    }
    ctx.esp = entry;
    ctx.ebp = ebp;
    return count;
}

// `count` systems (0x70 bytes each) from the allocator (its +4, with the given alignment), each one's lists and
// counts cleared and its id (+0x64) none
uint32_t FxSystem_AllocArray(int32_t count, uint32_t align) {
    X86Context& ctx = *t_ctx;
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    StackDepth push_esi(4);
    const uint32_t array = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 4),
                                    {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator},
                                     {&X86Context::edx, uint32_t(count) * 0x70}, {&X86Context::esi, uint32_t(count)}},
                                    {uint32_t(count) * 0x70, align});
    ctx.edx = 0;
    if (count <= 0) return array;
    uint32_t p = array + 0x5A;
    for (int32_t n = count; n != 0; n--, p += 0x70) {
        if (p - 0x5A == 0) continue;
        at<uint32_t>(p - 0x12, 0) = 0;
        at<uint32_t>(p - 6, 0) = 0;
        at<uint16_t>(p - 2, 0) = 0;
        at<uint16_t>(p, 0) = 0;
        at<uint32_t>(p + 2, 0) = 0;
        at<uint16_t>(p + 6, 0) = 0;
        at<uint16_t>(p + 8, 0) = 0;
        at<uint32_t>(p + 0xA, 0) = 0xFFFFFFFF;
    }
    ctx.ecx = p;
    return array;
}

// the system pool (0x909994) made: 0x2c bytes from the allocator, its memory manager (+8) set up (0x9b6e0), `count`
// systems (0x95f20) at +0 and registered with the manager (0x9b9d0); eax what that leaves, 0 when out of memory
uint32_t FxSystemPool_Init(uint32_t count) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    kernel::W32(entry - 4, ctx.esi);
    StackDepth push_esi(4);
    const uint32_t pool = CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 4),
                                   {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator}},
                                   {0x2C, 0x10});
    if (pool == 0) return 0;
    kernel::W32(entry - 8, ctx.ebx);
    kernel::W32(entry - 12, ctx.edi);
    StackDepth pushes(8);  // ebx, edi
    const uint32_t manager = pool + 8;
    title_global<uint32_t>(0x00909994) = pool;
    CallRegs(0x0009B6E0, {{&X86Context::ecx, manager}, {&X86Context::esi, pool}, {&X86Context::edi, manager}}, {0});
    at<uint32_t>(pool, 4) = count;
    const uint32_t systems = CallRegs(0x00095F20, {{&X86Context::ebx, count}, {&X86Context::esi, pool},
                                                    {&X86Context::edi, manager}},
                                      {count, 0x10});
    at<uint32_t>(pool, 0) = systems;
    return CallRegs(0x0009B9D0, {{&X86Context::eax, systems}, {&X86Context::ecx, manager}, {&X86Context::ebx, count},
                                 {&X86Context::esi, pool}, {&X86Context::edi, manager}},
                    {count, 0x70, systems});
}

// the system pool (ecx) destroyed: its manager (+8) cleared (0x9ba60), every system (0x94ad0) destroyed, the array
// freed, the manager torn down (0x9bee0) and 0x909994 cleared; eax what the last call left
uint32_t FxSystemPool_Destroy(uint32_t pool) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebx);
    kernel::W32(entry - 8, ctx.ebp);
    kernel::W32(entry - 12, ctx.esi);
    StackDepth pushes(12);
    const uint32_t manager = pool + 8;
    CallRegs(0x0009BA60, {{&X86Context::ecx, manager}, {&X86Context::esi, pool}, {&X86Context::ebp, manager}}, {});
    const uint32_t systems = at<uint32_t>(pool, 0);
    const int32_t count = int32_t(at<uint32_t>(pool, 4));
    if (count > 0) {
        kernel::W32(entry - 16, ctx.edi);
        StackDepth push_edi(4);
        for (int32_t i = 0; i < count; i++) {
            const uint32_t system = systems + uint32_t(i) * 0x70;
            CallRegs(0x00094AD0, {{&X86Context::ecx, system}, {&X86Context::edi, system},
                                  {&X86Context::esi, uint32_t(count - i)}, {&X86Context::ebx, systems},
                                  {&X86Context::ebp, manager}},
                     {});
        }
    }
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 8),
             {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator},
              {&X86Context::ebx, systems}, {&X86Context::ebp, manager}, {&X86Context::esi, count > 0 ? 0 : uint32_t(count)}},
             {systems});
    const uint32_t r = CallRegs(0x0009BEE0, {{&X86Context::ecx, manager}, {&X86Context::ebx, systems},
                                             {&X86Context::ebp, manager}},
                                {});
    title_global<uint32_t>(0x00909994) = 0;
    return r;
}

// a system (ecx) drawn: each of its emitters (+0x54, count +0x5a) drawn (0x95e80, ret 4) with the argument, flag 2
// of +0x4e set when one says 1; eax as the last step leaves it
uint32_t FxSystem_Draw(uint32_t system, uint32_t arg) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, esi, edi
    uint32_t eax = uint32_t(at<uint16_t>(system, 0x4E)) & 0xFFFFFFFDu;
    at<uint16_t>(system, 0x4E) = uint16_t(eax);
    const uint32_t begin = at<uint32_t>(system, 0x54);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(system, 0x5A))) * 4;
    ctx.edx = begin;
    ctx.ecx = uint32_t(int32_t(at<int16_t>(system, 0x5A)));
    if (begin == end) return eax;
    StackDepth push_ebp(4);
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t emitter = at<uint32_t>(p, 0);
        ctx.ecx = emitter;
        if (emitter == 0) continue;
        eax = CallRegs(0x00095E80, {{&X86Context::ecx, emitter}, {&X86Context::esi, p}, {&X86Context::edi, system},
                                    {&X86Context::ebx, end}, {&X86Context::ebp, arg}},
                       {arg});
        if (eax == 1) {
            eax = (eax & 0xFFFF0000u) | uint16_t(at<uint16_t>(system, 0x4E) | 2);
            at<uint16_t>(system, 0x4E) = uint16_t(eax);
        }
    }
    return eax;
}

// every system in a list (ecx) destroyed: flagged (4 of +0x4e), destroyed (0x94ad0) and handed back to the pool's
// manager (0x909994 +8, 0x9b770), its entry and the count cleared; eax the count as last read
uint32_t FxSystemList_DestroyAll(uint32_t list) {
    StackDepth pushes(8);  // ebx, ebp
    uint32_t count = at<uint32_t>(list, 0x1E4);
    if (int32_t(count) > 0) {
        StackDepth more(8);  // esi, edi
        for (int32_t i = 0; i < int32_t(count); i++) {
            const uint32_t slot = list + 4 + uint32_t(i) * 4;
            const uint32_t system = at<uint32_t>(slot, 0);
            if (system != 0) {
                at<uint16_t>(system, 0x4E) |= 4;
                CallRegs(0x00094AD0, {{&X86Context::ecx, system}, {&X86Context::esi, system}, {&X86Context::edi, slot},
                                      {&X86Context::ebx, uint32_t(i)}, {&X86Context::ebp, list}},
                         {});
                CallRegs(0x0009B770, {{&X86Context::ecx, title_global<uint32_t>(0x00909994) + 8},
                                      {&X86Context::esi, system}, {&X86Context::edi, slot},
                                      {&X86Context::ebx, uint32_t(i)}, {&X86Context::ebp, list}},
                         {system});
            }
            at<uint32_t>(slot, 0) = 0;
            count = at<uint32_t>(list, 0x1E4);
        }
    }
    at<uint32_t>(list, 0x1E4) = 0;
    return count;
}

// a UV frame action (ecx: its rate +4 → +0x10, range +8 to +0xc): the float at byte +0x94 of each particle from
// `begin` to `end` (the stride the data's +0x88) advanced by rate times the time and wrapped into the range
void apsActionUVFrame_Apply(uint32_t action, uint32_t begin, uint32_t end, uint32_t data, float time) {
    X86Context& ctx = *t_ctx;
    const uint32_t params = at<uint32_t>(action, 4);
    const uint32_t offset = at<uint8_t>(data, 0x94);
    float step = at<float>(params, 0x10);
    const float low = at<float>(params, 8);
    const float high = at<float>(params, 0xC);
    step = step * time;
    const uint32_t stride = at<uint32_t>(data, 0x88);
    const uint32_t stop = offset + end;
    uint32_t p = offset + begin;
    ctx.edx = end;
    ctx.xmm[1].f[0] = high;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].f[0] = low;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    ctx.xmm[3].f[0] = step;
    ctx.xmm[3].u[1] = ctx.xmm[3].u[2] = ctx.xmm[3].u[3] = 0;
    for (; p != stop; p += stride) {
        X86Xmm& x0 = ctx.xmm[0];
        float x = at<float>(p, 0);
        x0.u[1] = x0.u[2] = x0.u[3] = 0;
        x = x + step;
        if (x >= high) {
            x = x - high;
            x = x + low;
        }
        if (low > x) {
            float d = low;
            d = d - x;
            ctx.xmm[4].f[0] = d;
            ctx.xmm[4].u[1] = ctx.xmm[4].u[2] = ctx.xmm[4].u[3] = 0;
            x = high;
            x = x - d;
        }
        x0.f[0] = x;
        at<float>(p, 0) = x;
    }
    ctx.eax = p;
    ctx.ecx = stop;
}

// an effect played at a position (esi) with no direction: an identity axis (0x1c140) and the position made a
// matrix in a 16-byte aligned local, then 0x23c040(effect, matrix, 0, 0, -1, 0); eax what that leaves
uint32_t FX_PlayEffectAt(uint32_t effect, uint32_t position) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, ebp = ctx.ebp;
    kernel::W32(entry - 4, ebp);
    const uint32_t frame = (entry - 4) & ~15u;
    const uint32_t matrix = frame - 0x40;
    ctx.ebp = entry - 4;
    ctx.esp = frame - 0x50;
    CallRegs(0x0001C140, {{&X86Context::eax, matrix}}, {matrix});
    const float x = at<float>(position, 0), y = at<float>(position, 4), z = at<float>(position, 8);
    at<float>(frame - 0x44, 0) = x;
    at<float>(frame - 0x48, 0) = z;
    at<float>(frame - 0x4C, 0) = y;
    at<float>(frame - 0x50, 0) = x;
    at<float>(frame - 0x10, 0) = x;
    at<float>(frame - 0x0C, 0) = y;
    at<float>(frame - 0x08, 0) = z;
    at<float>(frame - 0x04, 0) = x;
    ctx.xmm[0].f[0] = x, ctx.xmm[0].f[1] = y, ctx.xmm[0].f[2] = z, ctx.xmm[0].f[3] = x;
    ctx.xmm[1].f[0] = z;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].f[0] = y;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    const uint32_t r = CallRegs(0x0023C040, {{&X86Context::eax, frame - 0x60}, {&X86Context::ecx, matrix},
                                             {&X86Context::edx, effect}},
                                {effect, matrix, 0, 0, 0xFFFFFFFF, 0});
    ctx.esp = entry;
    ctx.ebp = ebp;
    return r;
}

// a trigger table's (esi: entries +0x20 of 0x34 bytes, count +0x24) entry by name (strcmp 0x1f1443); 0 when none
uint32_t FXTriggerTable_Find(uint32_t table, uint32_t name) {
    StackDepth pushes(12);  // ebx, ebp, edi
    for (uint32_t i = 0; i < at<uint32_t>(table, 0x24); i++) {
        const uint32_t entry = at<uint32_t>(table, 0x20) + i * 0x34;
        if (CallRegs(0x001F1443, {{&X86Context::ebx, i * 0x34}, {&X86Context::ebp, name}, {&X86Context::edi, i}},
                     {entry, name}) == 0)
            return at<uint32_t>(table, 0x20) + i * 0x34;
    }
    return 0;
}

// an emitter taken out of a list (ecx: emitters +4, count word +0xa): released (0x971a0 with the argument) and its
// slot handed back to the particle pool's manager (0x909f64 +8, 0x9b770), the list's last emitter moved into its
// index (+0xac, then none), the count lowered; eax the count as a word less one
uint32_t FxEmitterList_Remove(uint32_t list, uint32_t emitter, uint32_t arg) {
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t index = uint32_t(int32_t(at<int16_t>(emitter, 0xAC)));
    CallRegs(0x000971A0, {{&X86Context::eax, arg}, {&X86Context::ecx, emitter}, {&X86Context::ebx, index},
                          {&X86Context::esi, list}, {&X86Context::edi, emitter}},
             {arg});
    CallRegs(0x0009B770, {{&X86Context::ecx, title_global<uint32_t>(0x00909F64) + 8}, {&X86Context::ebx, index},
                          {&X86Context::esi, list}, {&X86Context::edi, emitter}},
             {emitter});
    at<uint16_t>(emitter, 0xAC) = 0xFFFF;
    if (at<int16_t>(list, 0xA) > 1) {
        const uint32_t emitters = at<uint32_t>(list, 4);
        const uint32_t last = at<uint32_t>(emitters + uint32_t(int32_t(at<int16_t>(list, 0xA))) * 4 - 4, 0);
        at<uint32_t>(emitters + index * 4, 0) = last;
        at<uint16_t>(at<uint32_t>(at<uint32_t>(list, 4) + index * 4, 0), 0xAC) = uint16_t(index);
    }
    uint32_t eax = at<uint16_t>(list, 0xA);
    if (uint16_t(eax) != 0) {
        eax = eax - 1;
        at<uint16_t>(list, 0xA) = uint16_t(eax);
    }
    return eax;
}

// a rumble's (edx) two lists (+8 and +0x18, each a head and an end marker after it) searched for the entry with
// the id (+8); its scale (+0x10) set to xmm0. The walk stops before an entry with no next one.
uint32_t Rumble_SetScale(uint32_t rumble, uint32_t id, uint32_t scale_bits) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, esi, edi
    uint32_t list = rumble + 8, eax = 0, ecx = 0;
    for (uint32_t n = 0; n < 2; n++, list += 0x10) {
        ecx = at<uint32_t>(list, 0);
        eax = ecx != 0 ? at<uint32_t>(ecx, 0) : 0;
        if (ecx == list + 4 || eax == 0) continue;
        for (;;) {
            if (at<uint32_t>(ecx, 8) == id) {
                at<uint32_t>(ecx, 0x10) = scale_bits;
                break;
            }
            if (eax == 0) break;
            ecx = eax;
            eax = at<uint32_t>(eax, 0);
            if (eax == 0) break;
        }
    }
    ctx.ecx = ecx;
    ctx.edx = list;
    return eax;
}

// the first effect in a list (ecx: count +0, effects from +4) with the id (+0x4c, eax) stopped: each of its
// components (count +0, from +4) told to stop (its table's +0xc); eax the effect's component count as last read,
// or the list's count when none has the id
uint32_t FX_StopEffectById(uint32_t list, uint32_t id) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    const uint32_t count = at<uint32_t>(list, 0);
    uint32_t i = 0;
    for (; i < count; i++)
        if (at<uint32_t>(at<uint32_t>(list, 4 + i * 4), 0x4C) == id) break;
    ctx.ecx = count;
    if (i == count) {
        if (count != 0) ctx.edx = list + 4 + i * 4;
        return i;
    }
    StackDepth push_ebx(4);
    ctx.edx = list + 4 + i * 4;
    const uint32_t effect = at<uint32_t>(list, 4 + i * 4);
    uint32_t n = at<uint32_t>(effect, 0);
    for (uint32_t j = 0; j < n; j++) {
        const uint32_t component = at<uint32_t>(effect, 4 + j * 4);
        const uint32_t table = at<uint32_t>(component, 0);
        CallRegs(at<uint32_t>(table, 0xC), {{&X86Context::eax, table}, {&X86Context::ecx, component},
                                            {&X86Context::ebx, effect}, {&X86Context::esi, j},
                                            {&X86Context::edi, effect + 4 + j * 4}},
                 {});
        n = at<uint32_t>(effect, 0);
    }
    return n;
}

// a component list (esi: count +0, from +4) pruned: each component that says it is done (its table's +0x20) and
// is not kept (flag 1 of +0x10) deleted (its table's +0, flags 1) and replaced by the last one; eax the count
uint32_t FX_PruneComponents(uint32_t list) {
    StackDepth push_ebp(4);
    uint32_t count = at<uint32_t>(list, 0);
    if (count == 0) return 0;
    StackDepth push_edi(4);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t slot = list + 4 + i * 4;
        const uint32_t component = at<uint32_t>(slot, 0);
        const uint32_t table = at<uint32_t>(component, 0);
        const uint32_t done = CallRegs(at<uint32_t>(table, 0x20), {{&X86Context::eax, table},
                                                                   {&X86Context::ecx, component},
                                                                   {&X86Context::ebp, i}, {&X86Context::edi, slot}},
                                       {});
        if ((done & 0xFF) != 0 && (at<uint8_t>(at<uint32_t>(slot, 0), 0x10) & 1) == 0) {
            const uint32_t c = at<uint32_t>(slot, 0);
            if (c != 0)
                CallRegs(at<uint32_t>(at<uint32_t>(c, 0), 0), {{&X86Context::ecx, c},
                                                               {&X86Context::edx, at<uint32_t>(c, 0)},
                                                               {&X86Context::ebp, i}, {&X86Context::edi, slot}},
                         {1});
            at<uint32_t>(slot, 0) = at<uint32_t>(list, at<uint32_t>(list, 0) * 4);
            if (at<uint32_t>(list, 0) != 0) at<uint32_t>(list, 0) = at<uint32_t>(list, 0) - 1;
            i--;
        }
        count = at<uint32_t>(list, 0);
    }
    return count;
}

// every effect in a list (esi: count +0, from +4) with the id (+0x4c) freed: its components destroyed (0x296d10)
// and its memory back to the small heap 0x95f5bc (0x44910), replaced by the last one; eax the count
uint32_t FX_FreeEffectsById(uint32_t list, uint32_t id) {
    X86Context& ctx = *t_ctx;
    StackDepth push_ebp(4);
    uint32_t count = at<uint32_t>(list, 0);
    if (count == 0) return 0;
    StackDepth pushes(8);  // ebx, edi
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t slot = list + 4 + i * 4;
        const uint32_t effect = at<uint32_t>(slot, 0);
        if (at<uint32_t>(effect, 0x4C) == id) {
            if (effect != 0) {
                CallRegs(0x00296D10, {{&X86Context::eax, id}, {&X86Context::ebx, effect}, {&X86Context::ebp, i},
                                      {&X86Context::edi, slot}},
                         {effect});
                CallRegs(0x00044910, {{&X86Context::ecx, title_global<uint32_t>(0x0095F5BC)},
                                      {&X86Context::ebx, effect}, {&X86Context::ebp, i}, {&X86Context::edi, slot}},
                         {effect});
            }
            const uint32_t n = at<uint32_t>(list, 0);
            ctx.ecx = n;
            ctx.edx = at<uint32_t>(list, n * 4);
            at<uint32_t>(slot, 0) = ctx.edx;
            if (n != 0) at<uint32_t>(list, 0) = n - 1;
            i--;
        }
        count = at<uint32_t>(list, 0);
    }
    return count;
}

// an effect system made from a definition: a system from the pool (0x909994 +8, 0x9ba90) set up (0x95470); on
// failure a log line (0x9d000 on 0x909908) and 0, the system destroyed when the set-up failed
uint32_t apsEffect_Create(uint32_t definition, uint32_t arg) {
    StackDepth pushes(8);  // esi, edi
    const uint32_t system = CallRegs(0x0009BA90, {{&X86Context::ecx, title_global<uint32_t>(0x00909994) + 8}},
                                     {0x70});
    if (system == 0) {
        CallRegs(0x0009D000, {{&X86Context::edx, title_global<uint32_t>(0x00909908)}, {&X86Context::esi, 0}},
                 {title_global<uint32_t>(0x00909908), 1, 0x007C5030});
        return 0;
    }
    const uint32_t r = CallRegs(0x00095470, {{&X86Context::eax, arg}, {&X86Context::ecx, system},
                                             {&X86Context::esi, system}, {&X86Context::edi, definition}},
                                {definition, arg});
    if (r != 0) return system;
    CallRegs(0x0009D000, {{&X86Context::ecx, title_global<uint32_t>(0x00909908)}, {&X86Context::esi, system},
                          {&X86Context::edi, definition + 0x6C}},
             {title_global<uint32_t>(0x00909908), 1, 0x007C504C, definition + 0x6C});
    CallRegs(0x00094AD0, {{&X86Context::ecx, system}, {&X86Context::esi, system},
                          {&X86Context::edi, definition + 0x6C}},
             {});
    return 0;
}

// a pool set (ecx: pools +0, count word +6) cleared: each pool's slot table freed (unless its own) and the pool
// freed to the allocator, then the set's array resized to none (0x9c620)
uint32_t apsPoolSet_Clear(uint32_t set) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, set);
    kernel::W32(entry - 8, ctx.ebx);
    kernel::W32(entry - 12, ctx.ebp);
    kernel::W32(entry - 16, ctx.edi);
    StackDepth pushes(16);  // ecx, ebx, ebp, edi
    const uint32_t begin = at<uint32_t>(set, 0);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(set, 6))) * 4;
    if (begin != end) {
        kernel::W32(entry - 20, ctx.esi);
        StackDepth push_esi(4);
        for (uint32_t p = begin; p != end; p += 4) {
            const uint32_t pool = at<uint32_t>(p, 0);
            const uint32_t table = at<uint32_t>(pool, 0x1C);
            const uint32_t allocator = title_global<uint32_t>(0x008BB760);
            if (table != 0) {
                if (table != pool + 0x24)
                    CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 8),
                             {{&X86Context::eax, table}, {&X86Context::ecx, allocator},
                              {&X86Context::edx, at<uint32_t>(allocator, 0)}, {&X86Context::ebx, end},
                              {&X86Context::ebp, 0}, {&X86Context::esi, pool}, {&X86Context::edi, p}},
                             {table});
                at<uint32_t>(pool, 0x1C) = 0;
            }
            at<uint32_t>(pool, 0x18) = 0;
            CallRegs(at<uint32_t>(at<uint32_t>(allocator, 0), 8),
                     {{&X86Context::eax, at<uint32_t>(allocator, 0)}, {&X86Context::ecx, allocator},
                      {&X86Context::ebx, end}, {&X86Context::ebp, 0}, {&X86Context::esi, pool}, {&X86Context::edi, p}},
                     {pool});
        }
    }
    return CallRegs(0x0009C620, {{&X86Context::ecx, set}, {&X86Context::ebx, end}, {&X86Context::ebp, 0},
                                 {&X86Context::edi, end}},
                    {0});
}

// an element added to a list (ecx): by 0x9cb60, or 0x9f570 when the element has +0x14; an element whose type
// (its table's +4) is 'SpDe' becomes the list's +8 (by the second way only when +8 is empty). The element is
// passed by the address of the argument.
uint32_t apsElementList_Add(uint32_t list, uint32_t element, uint32_t at_element) {
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t type = CallRegs(at<uint32_t>(at<uint32_t>(element, 0), 4),
                                   {{&X86Context::eax, at<uint32_t>(element, 0)}, {&X86Context::ecx, element},
                                    {&X86Context::ebx, element}, {&X86Context::edi, list}},
                                   {});
    const uint32_t spawn = type == 0x53704465 ? element : 0;
    if (at<uint32_t>(element, 0x14) == 0) {
        const uint32_t r = CallRegs(0x0009CB60, {{&X86Context::eax, 0}, {&X86Context::ecx, list},
                                                 {&X86Context::ebx, element}, {&X86Context::esi, spawn},
                                                 {&X86Context::edi, list}},
                                    {at_element});
        if (spawn != 0) at<uint32_t>(list, 8) = spawn;
        return r;
    }
    uint32_t r = CallRegs(0x0009F570, {{&X86Context::eax, at<uint32_t>(element, 0x14)}, {&X86Context::ecx, list},
                                       {&X86Context::edx, at_element}, {&X86Context::ebx, element},
                                       {&X86Context::esi, spawn}, {&X86Context::edi, list}},
                          {at_element});
    if (spawn != 0) {
        r = at<uint32_t>(list, 8);
        if (r == 0) at<uint32_t>(list, 8) = spawn;
    }
    return r;
}

// a memory pool (ecx) set up for `count` slots of `size` bytes at `base`: its slot table (0x9c210, 4-aligned) made
// when it has none, the slots chained in order (the last one's next none) and the free list at 0; eax the table,
// or 0 for no slots
uint32_t apsMemoryPool_Init(uint32_t pool, uint32_t count, uint32_t size, uint32_t base) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    at<uint32_t>(pool, 0) = count;
    at<uint32_t>(pool, 0x14) = size;
    at<uint32_t>(pool, 0x18) = base;
    ctx.ecx = size;
    ctx.edx = base;
    if (count == 0) return 0;
    if (at<uint32_t>(pool, 0x1C) == 0)
        at<uint32_t>(pool, 0x1C) = CallRegs(0x0009C210, {{&X86Context::ecx, 0}, {&X86Context::esi, pool}}, {count, 4});
    int32_t i = 0;
    for (; i < int32_t(at<uint32_t>(pool, 0)); i++) {
        const uint32_t slot = at<uint32_t>(pool, 0x1C) + uint32_t(i) * 8;
        at<uint16_t>(slot, 0) = uint16_t(i);
        at<uint16_t>(at<uint32_t>(pool, 0x1C) + uint32_t(i) * 8, 2) = uint16_t(i + 1);
        at<uint32_t>(at<uint32_t>(pool, 0x1C) + uint32_t(i) * 8, 4) &= 0xFF000000u;
        at<uint8_t>(at<uint32_t>(pool, 0x1C) + uint32_t(i) * 8, 7) = 0;
    }
    const uint32_t n = at<uint32_t>(pool, 0);
    const uint32_t table = at<uint32_t>(pool, 0x1C);
    at<uint16_t>(table + n * 8 - 6, 0) = 0xFFFF;
    at<uint16_t>(pool, 0x20) = 0;
    ctx.ecx = n;
    ctx.edx = n;
    return table;
}

// an effect to evict for a new one (its priority +0x68): from the newest of the live effects (0x988804, count
// 0x98880c) back to the oldest (none when there is one), the first whose definition's priority (+0x50 >> 25) is
// above it and which may be evicted (bit 0x1000000); 0 when one of no higher priority comes first
uint32_t FX_FindEvictableEffect(uint32_t effect) {
    X86Context& ctx = *t_ctx;
    StackDepth push_ebx(4);
    const uint32_t count = title_global<uint32_t>(0x0098880C);
    const uint32_t begin = title_global<uint32_t>(0x00988804);
    if (count == 0) return 0;
    uint32_t p = begin + count * 4 - 4;
    ctx.edx = p;
    if (p == begin) return 0;
    StackDepth pushes(12);  // ebp, esi, edi
    const int32_t priority = int32_t(at<uint32_t>(effect, 0x68));
    for (;;) {
        const uint32_t live = at<uint32_t>(p, 0);
        const uint32_t def = at<uint32_t>(live, 4);
        ctx.ecx = def;
        if (def != 0) {
            const uint32_t flags = at<uint32_t>(def, 0x50);
            ctx.ecx = flags;
            ctx.edx = p;
            if (int32_t(flags >> 25) <= priority) return 0;
            if (flags & 0x1000000) return live;
        }
        ctx.ecx = p;
        p -= 4;
        ctx.edx = p;
        if (ctx.ecx == begin) return 0;
    }
}

// an effect's components (count +0, from +4) let go: those to be recycled (bit 3 of +0x10) told so (their table's
// +0x1c with 0x40000000) and kept in the recycle list of 0x95f5b4 (+0x808, count +0x804, at most 64), the others
// deleted (their table's +0, flags 1); eax the count
uint32_t FX_FreeEffectComponents(uint32_t effect) {
    StackDepth pushes(8);  // ebx, ebp
    uint32_t count = at<uint32_t>(effect, 0);
    if (count == 0) return 0;
    StackDepth more(8);  // esi, edi
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t component = at<uint32_t>(effect, 4 + i * 4);
        if ((at<uint32_t>(component, 0x10) >> 3) & 1) {
            const uint32_t recycle = title_global<uint32_t>(0x0095F5B4);
            const uint32_t table = at<uint32_t>(component, 0);
            CallRegs(at<uint32_t>(table, 0x1C), {{&X86Context::eax, (at<uint32_t>(component, 0x10) >> 3)},
                                                 {&X86Context::ecx, component}, {&X86Context::edx, table},
                                                 {&X86Context::ebx, effect + 4 + i * 4}, {&X86Context::ebp, i},
                                                 {&X86Context::esi, component}, {&X86Context::edi, recycle}},
                     {0x40000000});
            const int32_t n = int32_t(at<uint32_t>(recycle, 0x804));
            if (n < 0x40) {
                at<uint32_t>(recycle + uint32_t(n) * 4, 0x808) = component;
                at<uint32_t>(recycle, 0x804) += 1;
            }
        } else if (component != 0) {
            const uint32_t table = at<uint32_t>(component, 0);
            CallRegs(at<uint32_t>(table, 0), {{&X86Context::eax, table}, {&X86Context::ecx, component},
                                              {&X86Context::ebx, effect + 4 + i * 4}, {&X86Context::ebp, i},
                                              {&X86Context::esi, component}},
                     {1});
        }
        count = at<uint32_t>(effect, 0);
        t_ctx->ecx = effect;
    }
    return count;
}

// every effect handle (0x988ce8, count 0x988cf0) released (0x29560) and its slot put back on the free list
// (0x988814, count 0x988810, at most 240); both effect vectors emptied (0x13970) and freed (0x939b0), and cleared
uint32_t FX_ClearEffects() {
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const uint32_t begin = title_global<uint32_t>(0x00988CE8);
    const uint32_t end = begin + title_global<uint32_t>(0x00988CF0) * 4;
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t handle = at<uint32_t>(p, 0);
        if (handle == 0) continue;
        CallRegs(0x00029560, {{&X86Context::ecx, handle}, {&X86Context::ebx, end}, {&X86Context::ebp, 0},
                              {&X86Context::esi, handle}, {&X86Context::edi, p}},
                 {});
        at<uint16_t>(handle, 0) = uint16_t(title_global<uint32_t>(0x00988810));
        const int32_t n = int32_t(title_global<uint32_t>(0x00988810));
        if (n < 0xF0) {
            title_global<uint32_t>(0x00988814 + uint32_t(n) * 4) = at<uint32_t>(handle, 0);
            title_global<uint32_t>(0x00988810) += 1;
        }
    }
    CallRegs(0x00013970, {{&X86Context::ebx, 0}, {&X86Context::ebp, 0}, {&X86Context::esi, 0x00988CE8},
                          {&X86Context::edi, end}},
             {});
    CallRegs(0x00013970, {{&X86Context::ebx, 0}, {&X86Context::ebp, 0}, {&X86Context::esi, 0x00988804},
                          {&X86Context::edi, end}},
             {});
    const uint32_t handles = title_global<uint32_t>(0x00988CE8);
    if (handles != 0)
        CallRegs(0x000939B0, {{&X86Context::eax, handles}, {&X86Context::ebx, 0}, {&X86Context::ebp, 0},
                              {&X86Context::esi, 0x00988804}, {&X86Context::edi, end}},
                 {handles});
    const uint32_t live = title_global<uint32_t>(0x00988804);
    title_global<uint32_t>(0x00988CE8) = 0;
    title_global<uint32_t>(0x00988CEC) = 0;
    title_global<uint32_t>(0x00988CF0) = 0;
    uint32_t r = live;
    if (live != 0)
        r = CallRegs(0x000939B0, {{&X86Context::eax, live}, {&X86Context::ebx, 0}, {&X86Context::ebp, 0},
                                  {&X86Context::esi, 0x00988804}, {&X86Context::edi, end}},
                     {live});
    title_global<uint32_t>(0x00988804) = 0;
    title_global<uint32_t>(0x00988808) = 0;
    title_global<uint32_t>(0x0098880C) = 0;
    return r;
}

// every effect in a list (esi: count +0, from +4) freed (0x296d10, then the small heap 0x95f5bc), every recycled
// component (+0x808, count +0x804) deleted, then all effects cleared (0x23b6d0)
uint32_t FX_FreeAllEffects(uint32_t list) {
    if (at<uint32_t>(list, 0) != 0) {
        StackDepth push_edi(4);
        while (at<uint32_t>(list, 0) != 0) {
            const uint32_t effect = at<uint32_t>(list, 4);
            if (effect != 0) {
                CallRegs(0x00296D10, {{&X86Context::esi, list}, {&X86Context::edi, effect}}, {effect});
                CallRegs(0x00044910, {{&X86Context::ecx, title_global<uint32_t>(0x0095F5BC)},
                                      {&X86Context::esi, list}, {&X86Context::edi, effect}},
                         {effect});
            }
            at<uint32_t>(list, 4) = at<uint32_t>(list, at<uint32_t>(list, 0) * 4);
            if (at<uint32_t>(list, 0) != 0) at<uint32_t>(list, 0) -= 1;
        }
    }
    while (at<uint32_t>(list, 0x804) != 0) {
        const uint32_t component = at<uint32_t>(list, 0x808);
        if (component != 0) {
            const uint32_t table = at<uint32_t>(component, 0);
            CallRegs(at<uint32_t>(table, 0), {{&X86Context::ecx, component}, {&X86Context::edx, table},
                                              {&X86Context::esi, list}},
                     {1});
        }
        at<uint32_t>(list, 0x808) = at<uint32_t>(list, 0x804 + at<uint32_t>(list, 0x804) * 4);
        if (at<uint32_t>(list, 0x804) != 0) at<uint32_t>(list, 0x804) -= 1;
    }
    return CallRegs(0x0023B6D0, {{&X86Context::esi, list}}, {});
}

// a shake/rumble record (esi) set up from seven stack arguments (`args` their address): its id (the first), the
// second negated, three more, the fifth plus the fade (xmm1) and that plus the sixth, the fade itself, and its name
// (the seventh, a script string passed by value: copied with 0x11d5e0, let go with 0x11d640); +0x2c says whether
// the name is not empty
uint32_t ShakeRumbleRecord_Init(uint32_t record, uint32_t args, float fade) {
    X86Context& ctx = *t_ctx;
    StackDepth push_edi(4);
    float x = 0.0f;
    x = x - at<float>(args, 4);
    at<float>(record, 0xC) = x;
    at<float>(record, 0x10) = at<float>(args, 8);
    at<float>(record, 0x14) = at<float>(args, 0xC);
    float y = at<float>(args, 0x10);
    at<float>(record, 0x18) = y;
    y = y + fade;
    at<float>(record, 0x1C) = y;
    y = y + at<float>(args, 0x14);
    at<uint32_t>(record, 0) = 0;
    at<uint32_t>(record, 4) = 0;
    at<uint32_t>(record, 8) = at<uint32_t>(args, 0);
    at<float>(record, 0x20) = y;
    at<float>(record, 0x24) = fade;
    const uint32_t name = args + 0x18;
    CallRegs(0x0011D5E0, {{&X86Context::eax, at<uint32_t>(args, 0)}, {&X86Context::ecx, record + 0x28},
                          {&X86Context::edi, record + 0x28}},
             {name});
    const uint32_t str = at<uint32_t>(record, 0x28);
    const bool has = str != 0 && str + 6 != 0 && at<uint8_t>(str, 6) != 0;
    at<uint8_t>(record, 0x2C) = has ? 1 : 0;
    CallRegs(0x0011D640, {{&X86Context::ecx, name}, {&X86Context::edi, str}}, {});
    ctx.xmm[0].f[0] = y;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    return record;
}

// a parameter choice's (eax) flags: bits 1, 2, 4, 8 and 0x10 for parameters 0xd, 0xe, 0x12, 0x16 and 0x20 whose
// value (0x24940) is there and not 0
uint32_t ParamChoice_GetFlags(uint32_t choice) {
    StackDepth pushes(12);  // ebx, esi, edi
    const uint16_t names[5] = {0xD, 0xE, 0x12, 0x16, 0x20};
    uint32_t flags = 0;
    for (uint32_t i = 0; i < 5; i++) {
        const uint32_t value = CallRegs(0x00024940, {{&X86Context::ebx, names[i]}, {&X86Context::esi, flags},
                                                     {&X86Context::edi, choice}},
                                        {});
        if (value != 0 && at<uint32_t>(value, 0) != 0) flags |= 1u << i;
    }
    return flags;
}

// an emitter added to a list (ecx): 0xd0 bytes from the particle pool's manager (0x909f64 +8, 0x9ba90), set up
// (0x97a10 with the four arguments), given the list's count as its index (+0xac) and pushed (0x9f570 on +4); when
// the set-up fails it is released (0x971a0) and its slot handed back; eax the emitter or 0
uint32_t FxEmitterList_Add(uint32_t list, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, list);
    kernel::W32(entry - 8, ctx.esi);
    kernel::W32(entry - 12, ctx.edi);
    StackDepth pushes(12);  // ecx, esi, edi
    const uint32_t emitter = CallRegs(0x0009BA90, {{&X86Context::ecx, title_global<uint32_t>(0x00909F64) + 8},
                                                   {&X86Context::edi, list}},
                                      {0xD0});
    kernel::W32(entry - 4, emitter);
    if (emitter == 0) return 0;
    const uint32_t r = CallRegs(0x00097A10, {{&X86Context::eax, a}, {&X86Context::ecx, emitter},
                                             {&X86Context::edx, b}, {&X86Context::esi, emitter},
                                             {&X86Context::edi, list}},
                                {a, b, c, d});
    if (r == 0) {
        CallRegs(0x000971A0, {{&X86Context::eax, 0}, {&X86Context::ecx, emitter}, {&X86Context::esi, emitter},
                              {&X86Context::edi, list}},
                 {0});
        CallRegs(0x0009B770, {{&X86Context::ecx, title_global<uint32_t>(0x00909F64) + 8},
                              {&X86Context::esi, emitter}, {&X86Context::edi, list}},
                 {emitter});
        return 0;
    }
    at<uint16_t>(emitter, 0xAC) = at<uint16_t>(list, 0xA);
    CallRegs(0x0009F570, {{&X86Context::ecx, list + 4}, {&X86Context::edx, entry - 4},
                          {&X86Context::esi, emitter}, {&X86Context::edi, list}},
             {entry - 4});
    return emitter;
}

// the fading components of a list (edi: +0x808, count +0x804) updated (their table's +4 with the argument) and,
// once faded out (flag 1 of +0x2a and the fade +0x1c under 0x83eb4c), deleted (their table's +0, flags 1) and
// replaced by the last one; eax the count
uint32_t FX_UpdateFadingComponents(uint32_t list, uint32_t arg) {
    X86Context& ctx = *t_ctx;
    StackDepth push_ebp(4);
    uint32_t count = at<uint32_t>(list, 0x804);
    if (count == 0) return 0;
    StackDepth pushes(8);  // ebx, esi
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t slot = list + 0x808 + i * 4;
        uint32_t component = at<uint32_t>(slot, 0);
        if (at<uint8_t>(component, 0x2A) & 1) {
            const uint32_t table = at<uint32_t>(component, 0);
            CallRegs(at<uint32_t>(table, 4), {{&X86Context::eax, table}, {&X86Context::ecx, component},
                                              {&X86Context::edx, arg}, {&X86Context::ebx, 1}, {&X86Context::ebp, i},
                                              {&X86Context::esi, slot}, {&X86Context::edi, list}},
                     {arg});
            component = at<uint32_t>(slot, 0);
            ctx.ecx = component;
            if (at<uint8_t>(component, 0x2A) & 1) {
                const float limit = g(0x0083EB4C);
                ctx.xmm[0].f[0] = limit;
                ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
                if (limit > at<float>(component, 0x1C)) {
                    if (component != 0)
                        CallRegs(at<uint32_t>(at<uint32_t>(component, 0), 0),
                                 {{&X86Context::eax, at<uint32_t>(component, 0)}, {&X86Context::ecx, component},
                                  {&X86Context::ebx, 1}, {&X86Context::ebp, i}, {&X86Context::esi, slot},
                                  {&X86Context::edi, list}},
                                 {1});
                    const uint32_t n = at<uint32_t>(list, 0x804);
                    ctx.ecx = n;
                    ctx.edx = at<uint32_t>(list + n * 4, 0x804);
                    at<uint32_t>(slot, 0) = ctx.edx;
                    if (at<uint32_t>(list, 0x804) != 0) at<uint32_t>(list, 0x804) -= 1;
                    i--;
                }
            }
        }
        count = at<uint32_t>(list, 0x804);
    }
    return count;
}

// a sound component's (ecx) parent set (+0x14): when its sound (handle +0x64) is live, the sound's parent (+0x28)
// set too and its voice (+0) moved to the parent's position (+0x30, 0xc4690)
uint32_t FxSoundComponent_SetParent(uint32_t component, uint32_t parent) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 0x10, ctx.esi);
    StackDepth frame(0x10);
    at<uint32_t>(component, 0x14) = parent;
    const uint32_t handle = at<uint32_t>(component, 0x64);
    const uint32_t slot = handle & 0xFFF;
    ctx.ecx = handle;
    if (int32_t(slot) >= 0x200) return slot;
    kernel::W32(entry - 0x14, ctx.edi);
    StackDepth push_edi(4);
    ctx.edx = handle >> 12;
    if (handle >> 12 != title_global<uint32_t>(0x00962864 + slot * 8)) return slot;
    if (title_global<uint32_t>(0x00962860 + slot * 8) == 0) return 0;
    uint32_t sound = 0;
    if (handle >> 12 == title_global<uint32_t>(0x00962864 + slot * 8)) sound = title_global<uint32_t>(0x00962860 + slot * 8);
    ctx.ecx = handle >> 12;
    at<uint32_t>(sound, 0x28) = parent;
    const uint32_t voice = at<uint32_t>(sound, 0);
    ctx.edx = voice;
    if (voice == 0xFFFFFFFF) return slot;
    const uint32_t position = entry - 0xC;
    at<uint32_t>(position, 0) = at<uint32_t>(parent, 0x30);
    at<uint32_t>(position, 4) = at<uint32_t>(parent, 0x34);
    at<uint32_t>(position, 8) = at<uint32_t>(parent, 0x38);
    ctx.xmm[0].u[0] = at<uint32_t>(parent, 0x38);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    return CallRegs(0x000C4690, {{&X86Context::eax, position}, {&X86Context::esi, parent}}, {voice, position});
}

// an emitter's (ecx) matrix (16 floats at +0x10) set from the argument, its old origin (+0x40) moved to +0x50, or
// the new one (+0x30 of the matrix) there too when +0x50 still holds the unset marker 0x7c5330
uint32_t FxEmitter_SetMatrix(uint32_t emitter, uint32_t matrix) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = (entry - 4) & ~15u;
    kernel::W32(entry - 4, ctx.ebp);
    kernel::W32(frame - 0xC, ctx.esi);
    kernel::W32(frame - 0x10, ctx.edi);
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x1 = ctx.xmm[1];
    uint32_t mask = 0;
    for (uint32_t i = 0; i < 4; i++) {
        x0.u[i] = title_global<uint32_t>(0x007C5330 + i * 4);
        const bool equal = at<float>(emitter, 0x50 + i * 4) == x0.f[i];
        x1.u[i] = equal ? 0xFFFFFFFFu : 0;
        if (equal) mask |= 1u << i;
    }
    const uint32_t from = (mask & 7) == 7 ? matrix + 0x30 : emitter + 0x40;
    const bool unset = (mask & 7) == 7;
    const uint32_t third = at<uint32_t>(from, 8), fourth = at<uint32_t>(from, 0xC);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(emitter, 0x50 + i) = at<uint32_t>(from, i);
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(emitter, 0x10 + i) = at<uint32_t>(matrix, i);
    ctx.ecx = 0;
    ctx.edx = unset ? fourth : third;
    return unset ? third : fourth;
}

// every effect in a list with the id (+0x4c) has each of its components called through their table (+0x14 with
// one argument, or +8 with two); the two locals keep the index and the place in the list; eax the list
uint32_t FX_CallComponentsById(uint32_t list, uint32_t id, uint32_t slot, uint32_t a, uint32_t b, bool two) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, 0);  // the index
    StackDepth locals(8);
    if (at<uint32_t>(list, 0) == 0) return list;
    kernel::W32(entry - 0xC, ctx.ebx);
    kernel::W32(entry - 0x10, ctx.ebp);
    kernel::W32(entry - 0x14, ctx.esi);
    kernel::W32(entry - 0x18, ctx.edi);
    StackDepth pushes(16);
    uint32_t i = 0, p = list + 4;
    kernel::W32(entry - 8, p);
    do {
        const uint32_t effect = at<uint32_t>(p, 0);
        if (at<uint32_t>(effect, 0x4C) == id) {
            for (uint32_t j = 0; j < at<uint32_t>(effect, 0); j++) {
                const uint32_t component = at<uint32_t>(effect, 4 + j * 4);
                const uint32_t table = at<uint32_t>(component, 0);
                if (two)
                    CallRegs(at<uint32_t>(table, slot), {{&X86Context::eax, a}, {&X86Context::ecx, component},
                                                         {&X86Context::edx, table}, {&X86Context::ebx, effect},
                                                         {&X86Context::ebp, b}, {&X86Context::esi, j},
                                                         {&X86Context::edi, effect + 4 + j * 4}},
                             {a, b});
                else
                    CallRegs(at<uint32_t>(table, slot), {{&X86Context::ecx, component}, {&X86Context::edx, table},
                                                         {&X86Context::ebx, effect}, {&X86Context::ebp, a},
                                                         {&X86Context::esi, j}, {&X86Context::edi, effect + 4 + j * 4}},
                             {a});
            }
        }
        i++;
        p += 4;
        kernel::W32(entry - 4, i);
        kernel::W32(entry - 8, p);
        ctx.ecx = i;
        ctx.edx = at<uint32_t>(list, 0);
    } while (i < at<uint32_t>(list, 0));
    return list;
}

// an emitter's (ecx) particles opened for an update: none (0) when it has no block (+0xbc); else the block and its
// end (count +0xc0 times the stride +0x88) given back and kept in 0x909ec8/0x909ecc with the time (0x909ed0), the
// bounds start (0x909ee0: 0x7c5000 four times, then that xor 0x7c52d0) and the kill queue (0x909ed4) reset
uint32_t FxEmitter_BeginParticles(uint32_t emitter, uint32_t out_begin, uint32_t out_end, uint32_t time_bits) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t frame = (entry - 4) & ~15u;
    kernel::W32(frame - 0x2C, ctx.esi);
    kernel::W32(frame - 0x30, ctx.edi);
    if (at<uint32_t>(emitter, 0xBC) == 0) return 0;
    title_global<uint32_t>(0x00909ED0) = time_bits;
    const uint32_t block = at<uint32_t>(emitter, 0xBC);
    at<uint32_t>(out_begin, 0) = block;
    title_global<uint32_t>(0x00909EC8) = block;
    const uint32_t end = Wrap(at<uint32_t>(emitter, 0xC0) * at<uint32_t>(emitter, 0x88) + at<uint32_t>(out_begin, 0));
    at<uint32_t>(out_end, 0) = end;
    const uint32_t c = title_global<uint32_t>(0x007C5000);
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t x = title_global<uint32_t>(0x007C52D0 + i * 4) ^ c;
        ctx.xmm[0].u[i] = c;
        ctx.xmm[1].u[i] = x;
        at<uint32_t>(frame - 0x20, i * 4) = c;
        at<uint32_t>(frame - 0x10, i * 4) = x;
        title_global<uint32_t>(0x00909EE0 + i * 4) = c;
        title_global<uint32_t>(0x00909EF0 + i * 4) = x;
    }
    title_global<uint32_t>(0x00909ECC) = end;
    title_global<uint32_t>(0x00909ED4) = 0;
    ctx.ecx = 0;
    ctx.edx = out_end;
    return 1;
}

// a trajectory action (ecx: its params +4 → +8, +0xc): each particle from `begin` to `end` (the stride the data's
// +0x88) moves along its trajectory. Its handle (byte +0xa3) is made by the callback 0x909940 when it has none
// (with the param +8; its speed, byte +0xa4, then +0xc), its distance (byte +0xa5) advanced by speed times the time,
// and 0xa2900 gives the distance it reached, the segment's length and the segment's two ends; the particle is
// killed (0x971d0) when that fails. Otherwise its position becomes the point that far along the segment and its
// angle (byte +0x92) the direction of the segment in the x/y plane: an arcsine from a polynomial (the square root
// one on the x87 for the larger half), folded into the quadrant and scaled by 0x909984.
void apsActionTrajectory_Apply(uint32_t action, uint32_t begin, uint32_t end, uint32_t data, float time) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u;
    const uint32_t S = A - 0xB0;
    kernel::W32(A - 0xA8, ctx.ebx);
    kernel::W32(A - 0xAC, ctx.esi);
    kernel::W32(A - 0xB0, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = S;
    const uint32_t callback = title_global<uint32_t>(0x00909940);
    const uint32_t scale_bits = title_global<uint32_t>(0x00909984);
    const uint32_t params = at<uint32_t>(action, 4);
    const uint32_t o92 = at<uint8_t>(data, 0x92), oA4 = at<uint8_t>(data, 0xA4), oA3 = at<uint8_t>(data, 0xA3);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    kernel::W32(S + 0x28, callback);
    kernel::W32(S + 0x30, action);
    kernel::W32(S + 0x20, scale_bits);
    kernel::W32(S + 0x24, stride);
    const uint32_t pa = at<uint32_t>(params, 8), pb = at<uint32_t>(params, 0xC);
    kernel::W32(S + 0x3C, pa);
    kernel::W32(S + 0x38, pb);
    kernel::W32(S + 0x10, begin);
    X86Xmm& x0 = ctx.xmm[0];
    auto scalar = [](X86Xmm& x, uint32_t bits) { x.u[0] = bits; x.u[1] = x.u[2] = x.u[3] = 0; };
    scalar(x0, pb);
    uint32_t eax = oA3;
    if (begin != end) {
        const uint32_t speed = oA4 - oA3, dist = Wrap(at<uint8_t>(data, 0xA5) - oA3);
        const uint32_t angle = o92 - oA3, w = 0xC - oA3;
        kernel::W32(S + 0x14, dist);
        kernel::W32(S + 0x2C, angle);
        kernel::W32(S + 0x34, w);
        uint32_t particle = begin, p = oA3 + begin;
        for (;;) {
            uint32_t h = at<uint32_t>(p, 0);
            kernel::W32(S + 0xC, h);
            bool go = h != 0;
            if (!go && callback != 0) {
                h = CallRegs(callback, {{&X86Context::eax, callback}, {&X86Context::ecx, stride},
                                        {&X86Context::edx, pa}, {&X86Context::ebx, speed}, {&X86Context::esi, p},
                                        {&X86Context::edi, data}},
                             {pa});
                scalar(x0, kernel::R32(S + 0x38));
                at<uint32_t>(p, 0) = h;
                kernel::W32(S + 0xC, h);
                at<uint32_t>(p + speed, 0) = x0.u[0];
                go = h != 0;
            }
            if (go) {
                float t = at<float>(p + speed, 0);
                t = t * time;
                t = t + at<float>(p + dist, 0);
                scalar(x0, Bits(t));
                scalar(ctx.xmm[7], 0);
                kernel::W32(S + 0x18, Bits(t));
                kernel::W32(S + 0x1C, ctx.xmm[7].u[0]);
                const uint32_t ok = CallRegs(0x000A2900, {{&X86Context::eax, S + 0x1C}, {&X86Context::ecx, action},
                                                          {&X86Context::edx, S + 0xC}, {&X86Context::ebx, speed},
                                                          {&X86Context::esi, p}, {&X86Context::edi, data}},
                                             {S + 0xC, S + 0x18, S + 0x1C, S + 0x70, S + 0x90});
                const float zero = ctx.xmm[7].f[0];
                if (ok == 0) {
                    at<uint32_t>(p, 0) = 0;
                    at<float>(p + dist, 0) = zero;
                    CallRegs(0x000971D0, {{&X86Context::eax, dist}, {&X86Context::ecx, data},
                                          {&X86Context::ebx, speed}, {&X86Context::esi, p}, {&X86Context::edi, data}},
                             {kernel::R32(S + 0x10)});
                } else {
                    const float reached = at<float>(S + 0x18, 0);
                    X86Xmm a, d, pos, u;
                    for (uint32_t i = 0; i < 4; i++) {
                        a.u[i] = kernel::R32(S + 0x70 + i * 4);
                        float v = at<float>(S + 0x90, i * 4);
                        v = v - a.f[i];
                        d.f[i] = v;
                        kernel::W32(S + 0x40 + i * 4, d.u[i]);
                    }
                    at<uint32_t>(p, 0) = kernel::R32(S + 0xC);
                    at<float>(p + dist, 0) = reached;
                    float q = reached;
                    q = q / at<float>(S + 0x1C, 0);
                    for (uint32_t i = 0; i < 4; i++) {
                        float v = d.f[i] * q;
                        v = a.f[i] + v;
                        pos.f[i] = v;
                    }
                    kernel::W32(S + 0x48, Bits(zero));
                    X86Xmm dd, sq;
                    for (uint32_t i = 0; i < 4; i++) {
                        dd.u[i] = kernel::R32(S + 0x40 + i * 4);
                        float v = dd.f[i];
                        v = v * v;
                        sq.f[i] = v;
                    }
                    float len = sq.f[0];
                    len = len + sq.f[1];
                    len = len + sq.f[2];
                    sq.f[0] = len;
                    for (uint32_t i = 0; i < 4; i++) kernel::W32(S + 0x80 + i * 4, sq.u[i]);
                    uint32_t from;
                    if (len == zero) {
                        from = 0x007C8C20;
                    } else {
                        X86Xmm wv;
                        for (uint32_t i = 0; i < 4; i++) wv.u[i] = ~title_global<uint32_t>(0x007C8BA0 + i * 4) & sq.u[i];
                        float y = std::sqrt(wv.f[0]);
                        y = 1.0f / y;
                        kernel::W32(S + 0x60, Bits(y));
                        for (uint32_t i = 1; i < 4; i++) kernel::W32(S + 0x60 + i * 4, wv.u[i]);
                        float x4 = y * y;
                        x4 = x4 * wv.f[0];
                        float x2 = g(0x007C8BE0);
                        x2 = x2 - x4;
                        x2 = x2 * y;
                        x2 = x2 * g(0x007C8BF0);
                        kernel::W32(S + 0xA0, Bits(x2));
                        for (uint32_t i = 1; i < 4; i++) kernel::W32(S + 0xA0 + i * 4, title_global<uint32_t>(0x007C8BE0 + i * 4));
                        from = S + 0xA0;
                    }
                    X86Xmm n;
                    for (uint32_t i = 0; i < 4; i++) {
                        n.u[i] = kernel::R32(from + i * 4);
                        kernel::W32(S + 0x50 + i * 4, n.u[i]);
                    }
                    for (uint32_t i = 0; i < 4; i++) {
                        float v = dd.f[i] * n.f[0];
                        u.f[i] = v;
                        kernel::W32(S + 0x40 + i * 4, u.u[i]);
                    }
                    const float ax = std::fabs(u.f[0]);
                    kernel::W32(S + 0xC, Bits(ax));
                    float r0;
                    if (g(0x0083EB24) > ax) {
                        const float x4 = ax;
                        float x3 = x4 * x4;
                        float x1 = x4 * x3;
                        float x2 = x3 * x1;
                        x1 = x1 * g(0x0083EE9C);
                        float y0 = x2;
                        x2 = x2 * g(0x0083EE98);
                        y0 = y0 * x3;
                        y0 = y0 * g(0x0083EE94);
                        y0 = y0 + x2;
                        y0 = y0 + x1;
                        y0 = y0 + x4;
                        r0 = y0;
                    } else {
                        double e = X87(double(g(0x0083EB20)) - double(ax));
                        e = X87(e * double(g(0x0083EB24)));
                        e = std::fabs(e);
                        e = X87(std::sqrt(e));
                        const float rt = float(e);
                        kernel::W32(S + 0xC, Bits(rt));
                        float x3 = rt;
                        float x4 = x3 * x3;
                        float x1 = x4 * x3;
                        x3 = x3 * g(0x0083EBA8);
                        float x2 = x1;
                        x1 = x1 * g(0x0083EE90);
                        x2 = x2 * x4;
                        float y0 = x2;
                        x2 = x2 * g(0x0083ED2C);
                        y0 = y0 * x4;
                        y0 = y0 * g(0x0083EE8C);
                        y0 = y0 - x2;
                        y0 = y0 - x1;
                        y0 = y0 - x3;
                        y0 = y0 + g(0x0083EE88);
                        r0 = y0;
                    }
                    float folded = r0;
                    if (zero > u.f[0]) {
                        folded = zero;
                        folded = folded - r0;
                    }
                    float ang = g(0x0083ED0C);
                    ang = ang - folded;
                    if (zero > u.f[1]) {
                        float v = g(0x0083EDAC);
                        v = v - ang;
                        ang = v;
                    }
                    ang = ang * at<float>(S + 0x20, 0);
                    if (zero > ang) ang = ang + g(0x0083EDAC);
                    at<float>(p + angle, 0) = ang;
                    const uint32_t keep = at<uint32_t>(p + w, 0);
                    for (uint32_t i = 0; i < 4; i++) at<float>(particle, i * 4) = pos.f[i];
                    at<uint32_t>(p + w, 0) = keep;
                    scalar(x0, keep);
                    ctx.xmm[5] = pos;
                }
            }
            particle += stride;
            p += stride;
            kernel::W32(S + 0x10, particle);
            if (particle == end) break;
        }
        eax = particle;
    }
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    ctx.eax = eax;
}

// the live effects (0x988804) rebuilt from the effect handles (0x988ce8, count 0x988cf0): emptied (0x13970), then
// every handle with a system (+4) pushed (0x138c0, through a local) and the list sorted (0x238390 over 0..count-1);
// the redo flag 0x95f6e8 cleared, eax what it was
uint32_t FX_SortEffects() {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ecx);
    kernel::W32(entry - 8, ctx.ebx);
    kernel::W32(entry - 12, ctx.ebp);
    kernel::W32(entry - 16, ctx.esi);
    kernel::W32(entry - 20, ctx.edi);
    {
        StackDepth pushes(20);  // ecx (the local), ebx, ebp, esi, edi
        const uint32_t begin = title_global<uint32_t>(0x00988CE8);
        const uint32_t end = begin + title_global<uint32_t>(0x00988CF0) * 4;
        CallRegs(0x00013970, {{&X86Context::ebx, 0}, {&X86Context::esi, 0x00988804}, {&X86Context::edi, begin},
                              {&X86Context::ebp, end}},
                 {});
        for (uint32_t p = begin; p != end; p += 4) {
            const uint32_t handle = at<uint32_t>(p, 0);
            kernel::W32(entry - 4, handle);
            if (handle == 0 || at<uint32_t>(handle, 4) == 0) continue;
            CallRegs(0x000138C0, {{&X86Context::eax, handle}, {&X86Context::ecx, entry - 4}, {&X86Context::ebx, 0},
                                  {&X86Context::esi, 0x00988804}, {&X86Context::edi, p}, {&X86Context::ebp, end}},
                     {entry - 4});
        }
    }
    StackDepth local(4);
    const uint32_t n = title_global<uint32_t>(0x0098880C);
    if (n != 0) CallRegs(0x00238390, {{&X86Context::eax, n - 1}}, {0, n - 1});
    const uint32_t redo = title_global<uint32_t>(0x0095F6E8);
    if (redo != 0) title_global<uint32_t>(0x0095F6E8) = 0;
    return redo;
}

// every system in a list (ecx: count +0x1e4, from +4) updated (0x94c60 with the time) with its memory tag (+0x64)
// set and the effects' random numbers reset around it; one that is done is destroyed (0x94ad0), handed back to the
// pool's manager and replaced by the last; eax the count
uint32_t FxSystemList_Update(uint32_t list, uint32_t time) {
    StackDepth pushes(8);  // ebx, esi
    uint32_t count = at<uint32_t>(list, 0x1E4);
    if (int32_t(count) <= 0) return count;
    StackDepth more(8);  // ebp, edi
    for (int32_t i = 0; i < int32_t(count); i++) {
        const uint32_t slot = list + 4 + uint32_t(i) * 4;
        const uint32_t system = at<uint32_t>(slot, 0);
        title_global<uint32_t>(0x008BB764) = at<uint32_t>(system, 0x64);
        title_global<uint32_t>(0x00909948) = 1;
        CallRegs(0x0009B9C0, {{&X86Context::ebx, uint32_t(i)}, {&X86Context::esi, list}, {&X86Context::ebp, slot},
                              {&X86Context::edi, system}},
                 {});
        const uint32_t alive = CallRegs(0x00094C60, {{&X86Context::ecx, system}, {&X86Context::ebx, uint32_t(i)},
                                                     {&X86Context::esi, list}, {&X86Context::ebp, slot},
                                                     {&X86Context::edi, system}},
                                        {time});
        if (alive == 0) {
            CallRegs(0x00094AD0, {{&X86Context::ecx, system}, {&X86Context::ebx, uint32_t(i)},
                                  {&X86Context::esi, list}, {&X86Context::ebp, slot}, {&X86Context::edi, system}},
                     {});
            CallRegs(0x0009B770, {{&X86Context::ecx, title_global<uint32_t>(0x00909994) + 8},
                                  {&X86Context::ebx, uint32_t(i)}, {&X86Context::esi, list},
                                  {&X86Context::ebp, slot}, {&X86Context::edi, system}},
                     {system});
            const uint32_t n = at<uint32_t>(list, 0x1E4) - 1;
            at<uint32_t>(list, 0x1E4) = n;
            if (uint32_t(i) != n) at<uint32_t>(slot, 0) = at<uint32_t>(list + n * 4, 4);
            i--;
        }
        CallRegs(0x0009BEC0, {{&X86Context::ebx, uint32_t(i)}, {&X86Context::esi, list},
                              {&X86Context::ebp, list + 4 + uint32_t(i) * 4}, {&X86Context::edi, system}},
                 {});
        title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
        title_global<uint32_t>(0x00909948) = 0;
        count = at<uint32_t>(list, 0x1E4);
    }
    return count;
}

// a slot from a memory pool (ecx): the head of its free list (+0x20; a log line through 0x9d000 and 0 when there
// is none) taken, marked in use with the owner's low 24 bits, the use counts (+4, peak +8) and the owner range
// (+0xc, +0x10) updated; eax its address (base +0x18 plus index times the size +0x14)
uint32_t apsMemoryPool_Alloc(uint32_t pool, uint32_t owner) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    const int32_t index = at<int16_t>(pool, 0x20);
    if (index == -1) {
        CallRegs(0x0009D000, {{&X86Context::eax, at<uint32_t>(pool, 0)}, {&X86Context::ecx, at<uint32_t>(pool, 0x14)},
                              {&X86Context::edx, title_global<uint32_t>(0x00909908)}, {&X86Context::esi, 0xFFFFFFFF}},
                 {title_global<uint32_t>(0x00909908), 1, 0x007C5F90, at<uint32_t>(pool, 0x14), at<uint32_t>(pool, 0)});
        return 0;
    }
    const uint32_t slot = at<uint32_t>(pool, 0x1C) + uint32_t(index) * 8;
    at<uint16_t>(pool, 0x20) = at<uint16_t>(slot, 2);
    const uint32_t old = at<uint32_t>(slot, 4);
    at<uint32_t>(slot, 4) = old ^ ((old ^ owner) & 0xFFFFFF);
    at<uint16_t>(slot, 2) = 0xFFFF;
    at<uint8_t>(slot, 7) = 1;
    const uint32_t used = at<uint32_t>(pool, 4) + 1;
    at<uint32_t>(pool, 4) = used;
    if (int32_t(used) > int32_t(at<uint32_t>(pool, 8))) at<uint32_t>(pool, 8) = used;
    if (int32_t(owner) < int32_t(at<uint32_t>(pool, 0xC))) at<uint32_t>(pool, 0xC) = owner;
    if (int32_t(at<uint32_t>(pool, 0x10)) < int32_t(owner)) at<uint32_t>(pool, 0x10) = owner;
    ctx.edx = at<uint32_t>(pool, 0x18);
    return Wrap(at<uint32_t>(pool, 0x14) * uint32_t(index) + at<uint32_t>(pool, 0x18));
}

// a pointer array (ecx: data +0, capacity word +4, count word +6) made to hold `capacity`: resized in place
// (0x95880), else a new block (0x95830) with the pointers copied and the old one freed (0x957d0); 0 when out of
// memory, else 1
uint32_t apsPtrArray_Reserve(uint32_t array, uint32_t capacity) {
    StackDepth pushes(8);  // ebp, esi
    if (int32_t(capacity) <= int32_t(at<int16_t>(array, 4))) return 1;
    StackDepth push_edi(4);
    const uint32_t count = uint32_t(int32_t(at<int16_t>(array, 6)));
    if (CallRegs(0x00095880, {{&X86Context::ecx, array}, {&X86Context::ebp, capacity}, {&X86Context::esi, array},
                              {&X86Context::edi, count}},
                 {capacity, count}) != 0) {
        at<uint16_t>(array, 4) = uint16_t(capacity);
        return 1;
    }
    StackDepth push_ebx(4);
    const uint32_t block = CallRegs(0x00095830, {{&X86Context::ecx, array}, {&X86Context::ebp, capacity},
                                                 {&X86Context::esi, array}, {&X86Context::edi, count}},
                                    {capacity, count});
    if (block == 0) return 0;
    for (int32_t i = 0; i < int32_t(count); i++) at<uint32_t>(block, uint32_t(i) * 4) = at<uint32_t>(at<uint32_t>(array, 0), uint32_t(i) * 4);
    CallRegs(0x000957D0, {{&X86Context::ecx, array}, {&X86Context::ebx, block}, {&X86Context::ebp, capacity},
                          {&X86Context::esi, array}, {&X86Context::edi, count}},
             {});
    at<uint32_t>(array, 0) = block;
    at<uint16_t>(array, 4) = uint16_t(capacity);
    at<uint16_t>(array, 6) = uint16_t(count);
    return 1;
}

// a camera shake slot (esi) set up for a shake type (eax, looked up in 0x8d5138, 0x20 bytes each): two random
// phases (+0xc, +0x1c), both axes' kind 2, amplitude (+8 of the type) and frequency (+0xc), and its duration (+0x30)
// the argument, or the type's (+4) when that is 0x83eafc
uint32_t CameraShake_InitSlot(uint32_t slot, uint32_t type, float duration) {
    X86Context& ctx = *t_ctx;
    StackDepth push_edi(4);
    uint32_t entry = 0x008D5138;
    while (uint32_t(int32_t(at<int16_t>(entry, 0))) != type) entry += 0x20;
    at<float>(slot, 0xC) = float(RandMod4000(entry, slot));
    const float one = g(0x0083EB20);
    at<uint32_t>(slot, 0x10) = 2;
    at<float>(slot, 0x14) = one;
    at<float>(slot, 0x18) = one;
    at<uint32_t>(slot, 0x18) = at<uint32_t>(entry, 0xC);
    at<uint32_t>(slot, 0x14) = at<uint32_t>(entry, 8);
    const int32_t phase = RandMod4000(entry, slot);
    at<float>(slot, 0x1C) = float(phase);
    at<float>(slot, 0x24) = one;
    at<float>(slot, 0x28) = one;
    at<uint32_t>(slot, 0x20) = 2;
    ctx.ecx = at<uint32_t>(entry, 8);
    at<uint32_t>(slot, 0x24) = ctx.ecx;
    ctx.edx = at<uint32_t>(entry, 0xC);
    at<uint32_t>(slot, 0x28) = ctx.edx;
    ctx.xmm[0].f[0] = duration;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    const float unset = g(0x0083EAFC);
    if (duration == unset) {
        at<uint32_t>(slot, 0x30) = at<uint32_t>(entry, 4);
        return at<uint32_t>(entry, 4);
    }
    at<float>(slot, 0x30) = duration;
    return LahfCompare(uint32_t(phase), duration, unset);
}

// an alpha fade action (ecx: its params +4 → +8 the alpha, +0xc the fade-out point): each particle's alpha (byte
// +0x90) from its age (byte +0x95) and life (byte +0x96): full until the age passes life times the fade-out point,
// then falling to 0 at the end of its life
void apsActionAlphaFade_Apply(uint32_t action, uint32_t begin, uint32_t end, uint32_t data) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t params = at<uint32_t>(action, 4);
    const float alpha = at<float>(params, 8), point = at<float>(params, 0xC);
    const float one = g(0x0083EB20);
    kernel::W32(entry - 4, Bits(alpha));
    kernel::W32(entry - 8, ctx.ebx);
    kernel::W32(entry - 12, ctx.ebp);
    kernel::W32(entry - 16, ctx.esi);
    kernel::W32(entry - 20, ctx.edi);
    const uint32_t o95 = at<uint8_t>(data, 0x95), o96 = at<uint8_t>(data, 0x96), o90 = at<uint8_t>(data, 0x90);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    float span = one;
    span = span - point;
    float scale = alpha;
    scale = scale / span;
    X86Xmm& x0 = ctx.xmm[0];
    x0.f[0] = span;
    x0.u[1] = x0.u[2] = x0.u[3] = 0;
    ctx.xmm[3].f[0] = scale;
    ctx.xmm[4].f[0] = point;
    ctx.xmm[5].f[0] = one;
    ctx.eax = stride;
    ctx.edx = begin;
    if (begin == end) return;
    uint32_t c = o96 + begin;
    const uint32_t life = o95 - o96, out = o90 - o96;  // (life: the age, relative to the life)
    uint32_t p = begin;
    for (;;) {
        const float lifetime = at<float>(c, 0);
        float age = at<float>(life + c, 0);
        float t = lifetime * point;
        float v = 0.0f;
        if (t > age) {
            v = std::bit_cast<float>(kernel::R32(entry - 4));
        } else if (lifetime > age) {
            age = age / lifetime;
            v = one;
            v = v - age;
            v = v * scale;
        }
        x0.f[0] = v;
        at<float>(out + c, 0) = v;
        p += stride;
        c += stride;
        if (p == end) break;
    }
    ctx.edx = p;
    ctx.ecx = c;
}

// a spawn-on-death action (ecx: its params +4 → +8 the effect to spawn): on the step whose time is 0x7c90bc (the
// particles' last), each particle from `begin` to `end` spawns it (0x956e0 with the system 0x909998) at its
// position (copied to a 16-byte aligned local), with its spawn data (byte +0x91) when the data has flag 0x20 of
// +0x84
uint32_t apsActionSpawnOnDeath_Apply(uint32_t action, uint32_t begin, uint32_t end, uint32_t data, float time) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u;
    kernel::W32(A - 0x18, ctx.ebx);
    kernel::W32(A - 0x1C, ctx.esi);
    kernel::W32(A - 0x20, ctx.edi);
    const float last = g(0x007C90BC);
    ctx.xmm[0].f[0] = time;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.edx = data;
    if (!(time == last)) return LahfCompare(ctx.eax, time, last);
    const uint32_t effect = at<uint32_t>(at<uint32_t>(action, 4), 8);
    kernel::W32(A - 0x14, effect);
    if (effect == 0) return 0;
    const uint32_t stride = at<uint32_t>(data, 0x88);
    uint32_t extra = 0;
    if (at<uint8_t>(data, 0x84) & 0x20) extra = at<uint8_t>(data, 0x91) + begin;
    ctx.ecx = (ctx.ecx & ~0xFFu) | at<uint8_t>(data, 0x84);
    uint32_t r = effect;
    ctx.ebp = entry - 4;
    ctx.esp = A - 0x20;
    for (uint32_t p = begin; p != end;) {
        for (uint32_t i = 0; i < 4; i++) {
            ctx.xmm[0].u[i] = at<uint32_t>(p, i * 4);
            kernel::W32(A - 0x10 + i * 4, ctx.xmm[0].u[i]);
        }
        r = CallRegs(0x000956E0, {{&X86Context::eax, effect}, {&X86Context::ecx, title_global<uint32_t>(0x00909998)},
                                  {&X86Context::edx, A - 0x10}, {&X86Context::ebx, stride}, {&X86Context::esi, extra},
                                  {&X86Context::edi, p}},
                     {extra, A - 0x10, effect, title_global<uint32_t>(0x00909998)});
        p += stride;
        if (extra != 0) extra += stride;
    }
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    return r;
}

// a shake/rumble component's (esi) falloff for the player (0x95f534 → +4, its origin +0x140): 1 inside its near
// distance (+0x44) and when it has no live entity (handle +0xc) or no proper range, falling to 0 at its far
// distance (+0x48), and 0 beyond (both compared with the squared distance); the result in xmm0
void FxShakeRumble_GetFalloff(uint32_t component) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u;
    X86Xmm& x0 = ctx.xmm[0];
    const float one = g(0x0083EB20);
    auto full = [&] {
        x0.f[0] = one;
        x0.u[1] = x0.u[2] = x0.u[3] = 0;
    };
    const uint32_t handle = at<uint32_t>(component, 0xC);
    const uint32_t slot = handle & 0xFFF;
    ctx.eax = slot;
    ctx.ecx = handle;
    if (int32_t(slot) >= 0x540) return full();
    ctx.edx = title_global<uint32_t>(0x0097A96C + slot * 8);
    ctx.ecx = handle >> 12;
    if (handle >> 12 != ctx.edx) return full();
    ctx.ecx = title_global<uint32_t>(0x0097A968 + slot * 8);
    if (ctx.ecx == 0) return full();
    const float near = at<float>(component, 0x44);
    x0.u[0] = x0.u[1] = x0.u[2] = x0.u[3] = 0;
    if (!(near > 0.0f)) return full();
    if (!(at<float>(component, 0x48) > near)) return full();
    ctx.ebp = entry - 4;
    ctx.esp = A - 0x10;
    const uint32_t pos = CallRegs(0x0029AF30, {{&X86Context::eax, A - 0x10}, {&X86Context::ecx, component},
                                              {&X86Context::edx, ctx.edx}},
                                  {});
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    X86Xmm sq;
    const uint32_t player = at<uint32_t>(title_global<uint32_t>(0x0095F534), 4);
    for (uint32_t i = 0; i < 4; i++) {
        float d = at<float>(player, 0x140 + i * 4);
        d = d - at<float>(pos, i * 4);
        d = d * d;
        sq.f[i] = d;
    }
    float s = sq.f[0];
    s = s + sq.f[1];
    s = s + sq.f[2];
    sq.f[0] = s;
    for (uint32_t i = 0; i < 4; i++) at<float>(A - 0x10, i * 4) = sq.f[i];
    ctx.eax = title_global<uint32_t>(0x0095F534);
    ctx.ecx = player;
    if (at<float>(component, 0x44) > s) return full();
    const float far = at<float>(component, 0x48);
    if (!(far > s)) return;  // xmm0 as the position call left it (0)
    s = s - at<float>(component, 0x44);
    float range = far;
    range = range - at<float>(component, 0x44);
    s = s / range;
    float v = one;
    v = v - s;
    x0.f[0] = v;
    x0.u[1] = x0.u[2] = x0.u[3] = 0;
}

// an effect played with an axis (eax, three rows) at an origin (ecx): the rows and the origin made a 4x4 matrix in
// a 16-byte aligned local (each row's first value again in its fourth lane), then 0x23c040(effect, matrix, 0, 0,
// -1, 0); eax what that leaves
uint32_t FX_PlayEffectWithAxis(uint32_t effect, uint32_t axis, uint32_t origin) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u;
    const uint32_t matrix = A - 0x40;
    auto row = [&](uint32_t from, uint32_t to) {
        const uint32_t a = at<uint32_t>(from, 0), b = at<uint32_t>(from, 4), c = at<uint32_t>(from, 8);
        kernel::W32(A - 0x44, a);
        kernel::W32(A - 0x48, c);
        kernel::W32(A - 0x4C, b);
        kernel::W32(A - 0x50, a);
        kernel::W32(to, a);
        kernel::W32(to + 4, b);
        kernel::W32(to + 8, c);
        kernel::W32(to + 12, a);
    };
    row(axis, A - 0x40);
    row(axis + 0xC, A - 0x30);
    row(axis + 0x18, A - 0x20);
    row(origin, A - 0x10);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = kernel::R32(A - 0x10 + i * 4);
    ctx.xmm[1].u[0] = at<uint32_t>(origin, 8);
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].u[0] = at<uint32_t>(origin, 4);
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    ctx.ebp = entry - 4;
    ctx.esp = A - 0x50;
    const uint32_t r = CallRegs(0x0023C040, {{&X86Context::eax, matrix}, {&X86Context::ecx, effect}},
                                {effect, matrix, 0, 0, 0xFFFFFFFF, 0});
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    return r;
}

// every effect on an entity let go: its effect handles (0x988ce8 whose +0x18 is the entity) released (0x29560),
// put back on the free list and cleared, and its global systems (0x9099ac, count 0x909b8c, +0x64 the entity) freed
// (0x95210) with the random numbers reset around it and replaced by the last; eax the system count
uint32_t FX_KillEffectsOnEntity(uint32_t entity) {
    StackDepth pushes(8);  // esi, edi
    for (int32_t i = 0; i < int32_t(title_global<uint32_t>(0x00988CF0)); i++) {
        const uint32_t handle = at<uint32_t>(title_global<uint32_t>(0x00988CE8), uint32_t(i) * 4);
        if (handle == 0 || at<uint32_t>(handle, 0x18) != entity) continue;
        CallRegs(0x00029560, {{&X86Context::ecx, handle}, {&X86Context::esi, handle}, {&X86Context::edi, uint32_t(i)}},
                 {});
        at<uint16_t>(handle, 0) = uint16_t(title_global<uint32_t>(0x00988810));
        const int32_t n = int32_t(title_global<uint32_t>(0x00988810));
        if (n < 0xF0) {
            title_global<uint32_t>(0x00988814 + uint32_t(n) * 4) = at<uint32_t>(handle, 0);
            title_global<uint32_t>(0x00988810) += 1;
        }
        at<uint32_t>(title_global<uint32_t>(0x00988CE8), uint32_t(i) * 4) = 0;
    }
    uint32_t count = title_global<uint32_t>(0x00909B8C);
    for (int32_t i = 0; i < int32_t(count); i++) {
        const uint32_t system = title_global<uint32_t>(0x009099AC + uint32_t(i) * 4);
        if (at<uint32_t>(system, 0x64) != entity) continue;
        title_global<uint32_t>(0x008BB764) = entity;
        title_global<uint32_t>(0x00909948) = 1;
        CallRegs(0x0009B9C0, {{&X86Context::ecx, entity}, {&X86Context::esi, uint32_t(i)}, {&X86Context::edi, system}}, {});
        CallRegs(0x00095210, {{&X86Context::esi, uint32_t(i)}, {&X86Context::edi, system}}, {system, 1});
        CallRegs(0x0009BEC0, {{&X86Context::esi, uint32_t(i)}, {&X86Context::edi, system}}, {});
        const uint32_t n = title_global<uint32_t>(0x00909B8C) - 1;
        title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
        title_global<uint32_t>(0x00909948) = 0;
        title_global<uint32_t>(0x00909B8C) = n;
        count = n;
        if (uint32_t(i) != n) {
            title_global<uint32_t>(0x009099AC + uint32_t(i) * 4) = title_global<uint32_t>(0x009099AC + n * 4);
            count = title_global<uint32_t>(0x00909B8C);
        }
        i--;
    }
    return count;
}

// an emitter (ecx) drawn: 3 when it has no definition (+0), 2 when it has no particles (+0xc0) or is hidden (flag
// 1 of +0xae clear or flag 4 set); else its bounding sphere (0x95e20 on its bounds +0x60, into a 16-byte aligned
// local) and its definition's draw (its table's +4) with its block (+0xbc), count, render data (+0x84), the sphere,
// its matrix (+0x10, when flag 2) and the view. The matrix and the view are pushed once for both calls: the
// sphere call takes only its first argument off.
uint32_t FxEmitter_Draw(uint32_t emitter, uint32_t view) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u;
    kernel::W32(A - 0x28, ctx.ebx);
    kernel::W32(A - 0x2C, ctx.esi);
    kernel::W32(A - 0x30, ctx.edi);
    const uint32_t definition = at<uint32_t>(emitter, 0);
    kernel::W32(A - 0x14, definition);
    ctx.ecx = definition;
    if (definition == 0) return 3;
    const uint32_t count = at<uint32_t>(emitter, 0xC0);
    kernel::W32(A - 0x18, count);
    if (count == 0) return 2;
    const uint16_t flags = at<uint16_t>(emitter, 0xAE);
    if (!(flags & 1)) return 2;
    ctx.edx = (ctx.edx & ~0xFFu) | ((flags & 0xFF) >> 2);
    if ((flags >> 2) & 1) return 2;
    const uint32_t matrix = (flags & 2) ? emitter + 0x10 : 0;
    const uint32_t table = at<uint32_t>(definition, 0);
    const uint32_t block = at<uint32_t>(emitter, 0xBC);
    kernel::W32(A - 0x34, view);
    kernel::W32(A - 0x38, matrix);
    ctx.ebp = entry - 4;
    ctx.esp = A - 0x38;
    const uint32_t sphere = CallRegs(0x00095E20, {{&X86Context::eax, matrix}, {&X86Context::ecx, emitter + 0x60},
                                                  {&X86Context::edx, A - 0x10}, {&X86Context::ebx, table},
                                                  {&X86Context::esi, emitter}, {&X86Context::edi, block}},
                                     {A - 0x10});
    const uint32_t r = CallRegs(at<uint32_t>(table, 4), {{&X86Context::eax, count}, {&X86Context::ecx, definition},
                                                         {&X86Context::ebx, table}, {&X86Context::esi, emitter + 0x84},
                                                         {&X86Context::edi, block}},
                                {block, count, emitter + 0x84, sphere});
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    return r;
}

// an emitter's (ecx) particle update closed: its bounds (+0x60) taken from the running bounds (0x909ee0), moved
// into place (0x97910) when it has a matrix (flag 2 of +0xae), and the particles queued to be killed (0x909ba0,
// count 0x909ed4, the newest first) removed by moving the last live particle into each one's place, the counts
// (+0xc0 and 0x909ec0) lowered; eax 0 when it has no block (+0xbc)
uint32_t FxEmitter_EndParticles(uint32_t emitter) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    uint32_t eax = at<uint32_t>(emitter, 0xBC);
    if (eax == 0) return 0;
    {
        StackDepth push_ebx(4);
        for (uint32_t i = 0; i < 0x20; i += 4) at<uint32_t>(emitter, 0x60 + i) = title_global<uint32_t>(0x00909EE0 + i);
        ctx.ecx = 0;
        if (at<uint8_t>(emitter, 0xAE) & 2)
            eax = CallRegs(0x00097910, {{&X86Context::eax, eax}, {&X86Context::ecx, emitter}, {&X86Context::ebx, emitter}},
                           {});
    }
    // the compaction (0x97100, which has no function of its own)
    ctx.ecx = emitter;
    kernel::W32(entry - 4, emitter);
    const uint32_t n = title_global<uint32_t>(0x00909ED4);
    ctx.edx = n;
    if (n == 0) return eax;
    kernel::W32(entry - 8, ctx.ebx);
    kernel::W32(entry - 12, ctx.ebp);
    kernel::W32(entry - 16, ctx.esi);
    kernel::W32(entry - 20, ctx.edi);
    title_global<uint32_t>(0x00909ED4) = 0;
    const uint32_t count = at<uint32_t>(emitter, 0xC0);
    const uint32_t stride = at<uint32_t>(emitter, 0x88);
    at<uint32_t>(emitter, 0xC0) = count - n;
    title_global<uint32_t>(0x00909EC0) -= n;
    uint32_t last = Wrap((count - 1) * stride + at<uint32_t>(emitter, 0xBC));
    uint32_t queue = 0x00909B9C + n * 4;
    kernel::W32(entry - 4, n);
    for (uint32_t k = n; k != 0;) {
        const uint32_t dead = title_global<uint32_t>(queue);
        queue -= 4;
        if (last != dead) {
            for (uint32_t i = 0; i < stride; i++) at<uint8_t>(dead, i) = at<uint8_t>(last, i);
            ctx.edx = stride;
        }
        last -= stride;
        k--;
        kernel::W32(entry - 4, k);
    }
    title_global<uint32_t>(queue) = 0;
    ctx.ecx = 0;
    return last;
}

// an effect command of type 9 (eax, the name a script string in the argument slot): the effect started (0x2a5a40 with
// -1, the effects 0x95f5b4 in esi throughout), its flags set (bit 0 on, +0xc bit 0 off, kind 9 at +0x1b4; bit 9 on, +0xc bit 9 off), the argument kept at
// +0x128, the name 0x971908 copied into the argument slot, assigned to the effect's +0x1fc and released there, +0x208
// set to -1 and 0x298e90 called. eax as that leaves it
uint32_t FXCmd_Type9(uint32_t cmd) {
    X86Context& ctx = *t_ctx;
    const uint32_t slot = ctx.esp + 4;
    StackDepth push_esi(4);
    const uint32_t fx = title_global<uint32_t>(0x0095F5B4);
    using R = X86Context;
    CallRegs(0x002A5A40, {{&R::esi, fx}}, {cmd, 0xFFFFFFFFu});
    uint32_t e = at<uint32_t>(fx, 0x8D20);
    at<uint32_t>(e, 0) |= 1;
    at<uint32_t>(e, 0xC) &= ~1u;
    at<uint32_t>(e, 0x1B4) = 9;
    e = at<uint32_t>(fx, 0x8D20);
    at<uint32_t>(e, 0) |= 0x200;
    at<uint32_t>(e, 0xC) &= ~0x200u;
    at<uint32_t>(e, 0x128) = at<uint32_t>(slot, 0);
    CallRegs(0x0011D5E0, {{&R::ecx, slot}, {&R::esi, fx}}, {0x00971908});
    CallRegs(0x0011D600, {{&R::ecx, at<uint32_t>(fx, 0x8D20) + 0x1FC}, {&R::esi, fx}}, {slot});
    CallRegs(0x0011D640, {{&R::ecx, slot}, {&R::esi, fx}}, {});
    at<uint32_t>(at<uint32_t>(fx, 0x8D20), 0x208) = 0xFFFFFFFFu;
    return CallRegs(0x00298E90, {{&R::esi, fx}}, {});
}

// a vector through a 4x4 matrix's rotation rows (m: rows of four floats): row0 * x + row1 * y, then + row2 * z, all
// four lanes (v 16-byte aligned, out not). eax: out; ecx and edx: the third row's last two words; xmm0..xmm3 as the
// game's code leaves them
void Mat44_TransformVector(uint32_t out, uint32_t m, uint32_t v) {
    X86Context& ctx = *t_ctx;
    const X86Xmm r0 = PsLoad(m), r1 = PsLoad(m + 0x10), r2 = PsLoad(m + 0x20);
    const X86Xmm p = PsLoad(v);
    const X86Xmm x = PsMul(r0, PsSplat(p, 0));
    const X86Xmm y = PsMul(r1, PsSplat(p, 1));
    const X86Xmm zs = PsSplat(p, 2);
    X86Xmm sum = PsAdd(x, y);
    const X86Xmm z = PsMul(r2, zs);
    sum = PsAdd(sum, z);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = sum.u[i];
    ctx.xmm[0] = z, ctx.xmm[1] = sum, ctx.xmm[2] = zs, ctx.xmm[3] = y;
    ctx.eax = out, ctx.ecx = r2.u[2], ctx.edx = r2.u[3];
}

// a point through a 4x4 matrix (m: three rotation rows, then the origin): origin + row0 * x, then + row1 * y, then
// + row2 * z, all four lanes (out 16-byte aligned). eax: out; ecx and edx: the origin's second and third words;
// xmm0..xmm3 as the game's code leaves them
void Mat44_TransformPoint(uint32_t out, uint32_t m, uint32_t pt) {
    X86Context& ctx = *t_ctx;
    const X86Xmm p = PsLoad(pt);
    const X86Xmm r0 = PsLoad(m), r1 = PsLoad(m + 0x10), r2 = PsLoad(m + 0x20), r3 = PsLoad(m + 0x30);
    const X86Xmm x = PsMul(r0, PsSplat(p, 0));
    X86Xmm sum = PsAdd(r3, x);
    const X86Xmm y = PsMul(r1, PsSplat(p, 1));
    const X86Xmm zs = PsSplat(p, 2);
    sum = PsAdd(sum, y);
    const X86Xmm z = PsMul(r2, zs);
    sum = PsAdd(sum, z);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = sum.u[i];
    ctx.xmm[0] = z, ctx.xmm[1] = sum, ctx.xmm[2] = zs, ctx.xmm[3] = y;
    ctx.eax = out, ctx.ecx = r3.u[1], ctx.edx = r3.u[2];
}

// an emitter's bounds (+0x60 mins, +0x70 maxs) moved into the world: its eight corners (0x0009f880) each through the
// emitter's matrix (+0x10) by Mat44_TransformPoint and taken in by minps and maxps from empty bounds (0x007c5000, the
// maxs that with the signs flipped by 0x007c52d0). The game's 16-byte aligned frame below the return address (esp, at
// entry) holds the corners and each point, and eax is left at that point; xmm0..xmm3 as the code leaves them
void FxEmitter_TransformBounds(uint32_t emitter, uint32_t esp) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = ((esp - 4) & ~15u) - 0xC0;
    const uint32_t corners = frame + 0x40, point = frame + 0x10;
    const uint32_t bounds = emitter + 0x60;
    const uint32_t saved_esp = ctx.esp;
    ctx.esp = frame;
    Call(0x0009F880, {bounds, corners});
    ctx.esp = saved_esp;
    const uint32_t big = title_global<uint32_t>(0x007C5000);
    X86Xmm mins;
    for (uint32_t i = 0; i < 4; i++) mins.u[i] = big;
    X86Xmm maxs = PsXor(PsLoad(0x007C52D0), mins);
    for (uint32_t i = 0; i < 8; i++) {
        Mat44_TransformPoint(point, emitter + 0x10, corners + i * 0x10);
        const X86Xmm p = PsLoad(point);
        mins = PsMin(mins, p);
        maxs = PsMax(maxs, p);
        ctx.xmm[0] = p;
    }
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(bounds, i * 4) = mins.u[i];
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(bounds, 0x10 + i * 4) = maxs.u[i];
    ctx.xmm[1] = maxs;
    ctx.eax = point, ctx.ecx = 0;  // edx as the last Mat44_TransformPoint leaves it
}

// a unit quaternion (x, y, z, w into out) for a turn of angle about axis (16-byte aligned): the half angle (by
// 0x0083eb24) through apsSinCos, the axis times its first answer, w its second, then all four divided by their length
// on the x87 (z, y, x, w squares summed; 0x0083eb20 over the root). The game's aligned frame below the return
// address (esp, at entry) takes the answers. eax: out, ecx: the second answer's slot; xmm0..xmm6 as the code leaves them
void Quat_FromAxisAngle(uint32_t out, uint32_t axis, float angle, uint32_t esp) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = ((esp - 4) & ~15u) - 0x40;
    const float half = angle * g(0x0083EB24);
    apsSinCos(half, frame + 0x0C, frame + 0x08);
    const float w = at<float>(frame, 0x08);
    at<float>(out, 0x0C) = w;
    const X86Xmm a = PsLoad(axis);
    const X86Xmm sv = PsSplat(SsScalar(at<uint32_t>(frame, 0x0C)), 0);
    const X86Xmm p = PsMul(sv, a);
    at<float>(out, 0) = p.f[0];
    at<float>(out, 4) = p.f[1];
    const float x = p.f[0], y = p.f[1], z = p.f[2];
    double sum = X87(double(z) * double(z));
    sum = X87(sum + X87(double(y) * double(y)));
    sum = X87(sum + X87(double(x) * double(x)));
    sum = X87(sum + X87(double(w) * double(w)));
    const double root = X87(std::sqrt(sum));
    const double inverse = X87(double(g(0x0083EB20)) / root);
    at<float>(out, 0) = float(X87(double(x) * inverse));
    at<float>(out, 4) = float(X87(double(y) * inverse));
    at<float>(out, 8) = float(X87(double(z) * inverse));
    at<float>(out, 0x0C) = float(X87(inverse * double(w)));
    ctx.xmm[0] = p, ctx.xmm[1] = a, ctx.xmm[2] = p;
    ctx.eax = out, ctx.ecx = frame + 0x08;
}

// an emitter definition's action (this +0x08) run over an emitter's particles: the particle blocks walked from
// FxEmitter_BeginParticles (0x00097200, the time 0) to its end by 0x00097580, each block given to the action's first
// virtual (begin, end, data, the emitter, 0, 8888.89), then FxEmitter_EndParticles (0x000979d0). The game keeps the
// block in its second argument's slot and the end in its own frame below the return address (esp, at entry), and its
// calls are made from its own stack depths. eax: the last call's answer, or 0
uint32_t FxEmitterDef_Finish(uint32_t def, uint32_t data, uint32_t emitter, uint32_t esp) {
    X86Context& ctx = *t_ctx;
    if (at<uint32_t>(def, 0x08) == 0) return 0;
    const uint32_t block = esp + 8, end = esp - 4;
    const uint32_t saved_esp = ctx.esp;
    ctx.esp = esp - 0x0C;
    uint32_t r = CallReg(&X86Context::ecx, emitter, 0x00097200, {block, end, 0});
    if (r == 0) {
        ctx.esp = saved_esp;
        return 0;
    }
    if (title_global<uint32_t>(block) != title_global<uint32_t>(end)) {
        ctx.esp = esp - 0x14;
        do {
            const uint32_t action = at<uint32_t>(def, 0x08);
            CallReg(&X86Context::ecx, action, at<uint32_t>(action, 0),
                    {title_global<uint32_t>(block), title_global<uint32_t>(end), data, emitter, 0, 0x460AE38E});
            CallReg(&X86Context::ecx, emitter, 0x00097580, {block, end});
        } while (title_global<uint32_t>(block) != title_global<uint32_t>(end));
        ctx.esp = esp - 0x0C;
    }
    r = CallReg(&X86Context::ecx, emitter, 0x000979D0, {});
    ctx.esp = saved_esp;
    return r;
}

// DObj_GetOwnerPlacement: an entity's (eax) placement for its effects: with a pose (+0x88) its origin (+0x60) into
// origin (ecx) and an axis from its angles (+0x70) into axis (ebx): forward and up from AngleVectors (0x2a2af0: the
// angles and forward on the stack, right in edi, up in esi), the second row the right vector negated (0 - each);
// without one the refdef's origin and axis (0x972fd8, 0x972fe4)
void DObj_GetOwnerPlacement(uint32_t ent, uint32_t origin, uint32_t axis) {
    X86Context& ctx = *t_ctx;
    const uint32_t pose = at<uint32_t>(ent, 0x88);
    if (pose == 0) {
        for (uint32_t i = 0; i < 3; i++) at<uint32_t>(origin, i * 4) = title_global<uint32_t>(0x00972FD8 + i * 4);
        for (uint32_t i = 0; i < 9; i++) at<uint32_t>(axis, i * 4) = title_global<uint32_t>(0x00972FE4 + i * 4);
        ctx.xmm[0].u[0] = title_global<uint32_t>(0x00973004), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
        return;
    }
    at<uint32_t>(origin, 0) = at<uint32_t>(pose, 0x60);
    at<uint32_t>(origin, 4) = at<uint32_t>(pose, 0x64);
    at<uint32_t>(origin, 8) = at<uint32_t>(pose, 0x68);
    GuestArray<float, 3> right({});
    ctx.eax = CallRegs(0x002A2AF0, {{&X86Context::esi, axis + 0x18}, {&X86Context::edi, right.addr()}, {&X86Context::ecx, origin},
                                    {&X86Context::eax, pose + 0x70}},
                       {pose + 0x70, axis});
    const float r0 = at<float>(right.addr(), 0), r1 = at<float>(right.addr(), 4), r2 = at<float>(right.addr(), 8);
    at<float>(axis, 0x0C) = 0.0f - r0;
    at<float>(axis, 0x10) = 0.0f - r1;
    at<float>(axis, 0x14) = 0.0f - r2;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0, ctx.xmm[1].u[i] = 0;
    ctx.xmm[0].u[0] = Bits(0.0f - r2);
    ctx.xmm[1].u[0] = Bits(0.0f - r1);
}

// ZoneAliasList_NextVariant: the next variant of a name among the 99 zones of a list (eax, +4 on): the first zone
// whose hash table (0x231f0 with the zone's +8 and the key's address) finds the key gives an index (0 past +0x10) into
// its entries (+0x14); an entry with variants (+0 the count, +4 the values) gives its only value, or the next in turn
// (+8, wrapping), its value; 0 with none
uint32_t ZoneAliasList_NextVariant(uint32_t list, uint32_t key_addr) {
    for (uint32_t i = 0; i < 0x63; i++) {
        const uint32_t zone = at<uint32_t>(list, 4 + i * 4);
        if (zone == 0) continue;
        const uint32_t found = Call(0x000231F0, {zone + 8, key_addr});
        if (found == 0) continue;
        uint32_t index = at<uint32_t>(found, 0);
        if (index >= at<uint32_t>(zone, 0x10)) index = 0;
        const uint32_t entry = at<uint32_t>(at<uint32_t>(zone, 0x14), index * 4);
        if (entry == 0) continue;
        const uint32_t count = at<uint32_t>(entry, 0);
        if (count == 0) return 0;
        if (count == 1) return at<uint32_t>(at<uint32_t>(entry, 4), 0);
        uint32_t next = (at<uint32_t>(entry, 8) + 1) % count;
        at<uint32_t>(entry, 8) = next;
        if (next >= count) next = 0;
        return at<uint32_t>(at<uint32_t>(entry, 4), next * 4);
    }
    return 0;
}

DECOMP_FUNC(0009B9C0) {
    decomp::FxRandom_Reset();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009BEC0) {
    ctx.eax = decomp::title_global<uint32_t>(0x00909F04);
    decomp::FxRandom_Restore();
    decomp::ReturnCdecl(ctx);
}

// the block in ecx, the index and the value on the stack (ret 8); eax the array, ecx the index, xmm0 the value
DECOMP_FUNC(0009C330) {
    const uint32_t index = decomp::Arg(ctx, 0), value = decomp::Arg(ctx, 1);
    const uint32_t array = decomp::at<uint32_t>(ctx.ecx, 4);
    decomp::FxParamBlock_Set(ctx.ecx, index, value);
    ctx.eax = array;
    ctx.ecx = index;
    ctx.xmm[0].u[0] = value;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.esp += 4 + 8;
}

// the definition in ecx, the index on the stack (ret 4); the answer in eax
DECOMP_FUNC(000965A0) {
    const uint32_t index = decomp::Arg(ctx, 0);
    const uint32_t elements = decomp::at<uint32_t>(ctx.ecx, 0x50);
    ctx.eax = decomp::FxSystemDef_IsEmitterVisible(ctx.ecx, index);
    ctx.ecx = elements;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0009BE80) {
    ctx.eax = decomp::apsAlloc(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009C050) {
    ctx.eax = decomp::apsAddPool(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the component in eax; the answer in eax
DECOMP_FUNC(00024200) {
    ctx.eax = decomp::FxComponent_DelayDone(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the system in ecx, an unused argument on the stack (ret 4)
DECOMP_FUNC(00094AB0) {
    ctx.eax = decomp::FxSystem_UpdateBounds(ctx.ecx);
    ctx.esp += 4 + 4;
}

// the emitter in ecx, the particle on the stack (ret 4)
DECOMP_FUNC(000971D0) {
    const uint32_t particle = decomp::Arg(ctx, 0);
    const bool has = decomp::at<uint32_t>(ctx.ecx, 0xBC) != 0;
    ctx.eax = decomp::FxEmitter_QueueParticleKill(ctx.ecx, particle);
    if (has) ctx.ecx = particle;
    ctx.esp += 4 + 4;
}

// the system in ecx, the name on the stack (ret 4); the emitter in eax
DECOMP_FUNC(00094810) {
    ctx.eax = decomp::FxSystem_FindEmitterByName(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0009D2F0) {
    ctx.eax = decomp::FxBuffers_Flip();
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// the effect in esi
DECOMP_FUNC(00238540) {
    decomp::FX_FreeEffect(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the component in eax; the entity in eax
DECOMP_FUNC(000241D0) {
    const uint32_t handle = decomp::at<uint32_t>(ctx.eax, 0xC);
    ctx.eax = decomp::FxComponent_GetEntity(ctx.eax);
    ctx.ecx = handle & 0xFFF;
    ctx.edx = ctx.ecx < 0x540 ? handle >> 12 : handle;
    decomp::ReturnCdecl(ctx);
}

// the definition on the stack; the answer in eax
DECOMP_FUNC(00094890) {
    ctx.eax = decomp::FX_HasParticleRoom(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the emitter in ecx, an unused argument on the stack (ret 4)
DECOMP_FUNC(000971A0) {
    ctx.eax = decomp::FxEmitter_FreeParticles(ctx.ecx);
    ctx.esp += 4 + 4;
}

// the description in eax
DECOMP_FUNC(00014710) {
    ctx.eax = decomp::ShakeRumbleDesc_Destroy(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the pool in ecx
DECOMP_FUNC(0009BEE0) {
    ctx.eax = decomp::apsMemoryPool_FreeSlots(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the component in ecx
DECOMP_FUNC(0029AE90) {
    ctx.eax = decomp::FxShakeRumbleComponent_Stop(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the component in ecx; the answer in al
DECOMP_FUNC(0029D620) {
    ctx.eax = decomp::FxComponentB_IsOwnerGone(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the pool in ecx, the item on the stack (ret 4)
DECOMP_FUNC(0009B770) {
    const uint32_t pool = ctx.ecx, item = decomp::Arg(ctx, 0);
    if (item != 0) {
        const uint32_t entries = decomp::at<uint32_t>(pool, 0x1C);
        ctx.eax = decomp::apsMemoryPool_Free(pool, item);
        ctx.edx = entries + ctx.eax * 8;
    } else {
        ctx.eax = 0;
    }
    ctx.esp += 4 + 4;
}

// the effect and whether at once on the stack
DECOMP_FUNC(00095210) {
    ctx.eax = decomp::FX_StopEffect(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the count and an unused argument on the stack (ret 8); the array in eax
DECOMP_FUNC(00095830) {
    ctx.eax = decomp::apsPtrArray_Alloc(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 8;
}

// the box in ecx, r on the stack (ret 4)
DECOMP_FUNC(00097B60) {
    decomp::FxBox_Expand(ctx.ecx, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the component in ecx; the answer in al
DECOMP_FUNC(0029B0B0) {
    ctx.eax = decomp::FxComponent_OwnerGone(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the curve in ecx, t on the stack (ret 4); the value on the x87 stack
DECOMP_FUNC(0009C6E0) {
    decomp::FxCurve_Evaluate(ctx.ecx, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A1190) {
    decomp::LinearScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 5), 0x8D);
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A1330) {
    decomp::LinearScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 5), 0x93);
    ctx.esp += 4 + 0x18;
}

// the count and an unused argument on the stack (ret 8); the array in eax
DECOMP_FUNC(000958E0) {
    ctx.eax = decomp::apsParamArray_Alloc(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 8;
}

// the array in ecx
DECOMP_FUNC(000957D0) {
    decomp::apsArray_Free(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the memory in edi, the tag in esi
DECOMP_FUNC(00236BA0) {
    ctx.eax = decomp::FxMem_Free(ctx.edi, int32_t(ctx.esi));
    decomp::ReturnCdecl(ctx);
}

// the size in esi, the alignment in edi, the tag in ebx; the memory in eax
DECOMP_FUNC(00236BF0) {
    ctx.eax = decomp::FxMem_Alloc(ctx.esi, ctx.edi, int32_t(ctx.ebx));
    decomp::ReturnCdecl(ctx);
}

// the effect in eax
DECOMP_FUNC(0023B970) {
    ctx.edx = decomp::title_global<uint32_t>(0x0095F6E4);
    ctx.eax = decomp::FX_AllocEffect();
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// the list in esi, the serial in edi; the answer in al
DECOMP_FUNC(00299150) {
    ctx.eax = decomp::FX_IsEffectActive(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the direction in eax, the effect and where on the stack
DECOMP_FUNC(0023E620) {
    ctx.eax = decomp::FX_PlayEffectAlongDir(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the system in esi, the time on the stack (ret 4)
DECOMP_FUNC(000240B0) {
    decomp::FxSystem_Prewarm(ctx.esi, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the base and the octaves on the stack; the result in xmm0
DECOMP_FUNC(002969A0) {
    const float r = decomp::FX_RandomInOctaves(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), ctx.esp + 8);
    ctx.eax = decomp::title_global<uint32_t>(0x008D5A70) >> 17;
    ctx.xmm[0].f[0] = r;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// the box in ecx, out on the stack (ret 4)
DECOMP_FUNC(00095E20) {
    decomp::FxBox_Sphere(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the list in ecx, the particle and the position on the stack (ret 8)
DECOMP_FUNC(0009C9E0) {
    ctx.eax = decomp::apsElementList_SpawnDeathEffect(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the components in ebx; the answer in al
DECOMP_FUNC(00293410) {
    ctx.eax = decomp::FX_EffectComponentsFinished(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the component in ecx, out in eax
DECOMP_FUNC(0029AF30) {
    decomp::FxComponent_GetEntityOrigin(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the array in ecx, the count and an unused argument on the stack (ret 8)
DECOMP_FUNC(00095880) {
    ctx.eax = decomp::ArrayResize(ctx.ecx, decomp::Arg(ctx, 0), 4);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(00095930) {
    ctx.eax = decomp::ArrayResize(ctx.ecx, decomp::Arg(ctx, 0), 12);
    ctx.esp += 4 + 8;
}

// the count and the alignment on the stack; the table in eax
DECOMP_FUNC(0009C210) {
    ctx.eax = decomp::apsMemoryPool_AllocSlots(int32_t(decomp::Arg(ctx, 0)), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the system in ecx
DECOMP_FUNC(00094990) {
    ctx.eax = decomp::FxSystem_SwapParams(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00236AE0) {
    ctx.eax = decomp::FX_DrawGlobalSystems();
    decomp::ReturnCdecl(ctx);
}

// the handle in ecx
DECOMP_FUNC(00029560) {
    ctx.eax = decomp::FX_ReleaseEffectHandle(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the system in ecx, the matrix on the stack (ret 4)
DECOMP_FUNC(00095600) {
    ctx.eax = decomp::FxSystem_SetMatrix(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A11E0) {
    decomp::ExpScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), ctx.esp + 0xC,
                     decomp::ArgF(ctx, 5), 0x8D);
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A12B0) {
    decomp::ExpScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), ctx.esp + 0xC,
                     decomp::ArgF(ctx, 5), 0x8E);
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A1380) {
    decomp::ExpScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), ctx.esp + 0xC,
                     decomp::ArgF(ctx, 5), 0x93);
    ctx.esp += 4 + 0x18;
}

// the action in ecx, the data and the time on the stack (ret 8); the count in eax
DECOMP_FUNC(000A0EC0) {
    ctx.eax = decomp::apsActionRandomSpawn_Count(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp + 4, ctx.esp + 8);
    ctx.esp += 4 + 8;
}

// the component in esi
DECOMP_FUNC(0029EE30) {
    decomp::FxSoundComponent_Dtor(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the component in ecx, the flags on the stack (ret 4); the component in eax
DECOMP_FUNC(00024320) {
    decomp::FxSoundComponent_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.eax = ctx.ecx;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00024350) {
    decomp::FxParticleComponent_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.eax = ctx.ecx;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(000243A0) {
    decomp::FxShakeRumbleComponent_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.eax = ctx.ecx;
    ctx.esp += 4 + 4;
}

// the entity in eax
DECOMP_FUNC(0029B7F0) {
    decomp::Entity_EndSoundNotify(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the handle's address in eax; the DObj in eax
DECOMP_FUNC(000244C0) {
    ctx.eax = decomp::DObjHandle_Resolve(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the string in esi, the format and its arguments on the stack; the string in eax
DECOMP_FUNC(000244F0) {
    ctx.eax = decomp::FixedStr32_Format(ctx.esi, decomp::Arg(ctx, 0), ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00236AA0) {
    ctx.eax = decomp::FX_FreeAllEffectLights();
    decomp::ReturnCdecl(ctx);
}

// the set in edx; the slot in eax
DECOMP_FUNC(002A7F70) {
    ctx.eax = decomp::CameraShake_AllocSlot(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the description in esi; the description in eax
DECOMP_FUNC(000146A0) {
    ctx.eax = decomp::ShakeRumbleDesc_Init(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the list in ecx
DECOMP_FUNC(00095060) {
    ctx.eax = decomp::FxSystemList_UpdateBounds(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the count and the alignment on the stack; the array in eax
DECOMP_FUNC(00095F20) {
    ctx.eax = decomp::FxSystem_AllocArray(int32_t(decomp::Arg(ctx, 0)), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the count on the stack
DECOMP_FUNC(000951C0) {
    ctx.eax = decomp::FxSystemPool_Init(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the pool in ecx
DECOMP_FUNC(00095F80) {
    ctx.eax = decomp::FxSystemPool_Destroy(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the system in ecx, the argument on the stack (ret 4)
DECOMP_FUNC(00094F60) {
    const uint32_t system = ctx.ecx;
    ctx.eax = decomp::FxSystem_Draw(system, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the list in ecx
DECOMP_FUNC(00095300) {
    ctx.eax = decomp::FxSystemList_DestroyAll(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A1580) {
    decomp::apsActionAngularDrag_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                       decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A1B60) {
    decomp::apsActionPositionMove_Apply(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                        decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A16B0) {
    decomp::apsActionUVFrame_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                   decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// the effect on the stack, the position in esi
DECOMP_FUNC(00241200) {
    ctx.eax = decomp::FX_PlayEffectAt(decomp::Arg(ctx, 0), ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the table in esi, the name on the stack (ret 4); the entry in eax
DECOMP_FUNC(00023640) {
    ctx.eax = decomp::FXTriggerTable_Find(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the list in ecx, the emitter and an argument on the stack (ret 8)
DECOMP_FUNC(0009F350) {
    const uint32_t emitter = decomp::Arg(ctx, 0), arg = decomp::Arg(ctx, 1);
    ctx.eax = decomp::FxEmitterList_Remove(ctx.ecx, emitter, arg);
    ctx.esp += 4 + 8;
}

// the rumble in edx, the id on the stack (ret 4), the scale in xmm0
DECOMP_FUNC(00298BA0) {
    ctx.eax = decomp::Rumble_SetScale(ctx.edx, decomp::Arg(ctx, 0), ctx.xmm[0].u[0]);
    ctx.esp += 4 + 4;
}

// the list in ecx, the id in eax
DECOMP_FUNC(00296AB0) {
    ctx.eax = decomp::FX_StopEffectById(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the list in esi
DECOMP_FUNC(00296C90) {
    ctx.eax = decomp::FX_PruneComponents(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the list in esi, the id on the stack (ret 4)
DECOMP_FUNC(0029B620) {
    ctx.eax = decomp::FX_FreeEffectsById(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the definition and an argument on the stack; the system in eax
DECOMP_FUNC(00095670) {
    ctx.eax = decomp::apsEffect_Create(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the set in ecx
DECOMP_FUNC(0009BFF0) {
    ctx.eax = decomp::apsPoolSet_Clear(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the list in ecx, the element on the stack (ret 4)
DECOMP_FUNC(0009CB00) {
    ctx.eax = decomp::apsElementList_Add(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// the pool in ecx; the count, slot size and base on the stack (ret 0xc); eax the table
DECOMP_FUNC(0009B9D0) {
    ctx.eax = decomp::apsMemoryPool_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}

// the effect on the stack; the one to evict in eax
DECOMP_FUNC(00236B40) {
    ctx.eax = decomp::FX_FindEvictableEffect(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the effect on the stack (ret 4)
DECOMP_FUNC(00296D10) {
    ctx.eax = decomp::FX_FreeEffectComponents(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0023B6D0) {
    ctx.eax = decomp::FX_ClearEffects();
    decomp::ReturnCdecl(ctx);
}

// the list in esi
DECOMP_FUNC(0029B860) {
    ctx.eax = decomp::FX_FreeAllEffects(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the record in esi, the fade in xmm1, seven arguments on the stack (the last a script string; ret 0x1c)
DECOMP_FUNC(00024110) {
    ctx.eax = decomp::ShakeRumbleRecord_Init(ctx.esi, ctx.esp + 4, ctx.xmm[1].f[0]);
    ctx.esp += 4 + 0x1C;
}

// the choice in eax; the flags in eax
DECOMP_FUNC(002990D0) {
    ctx.eax = decomp::ParamChoice_GetFlags(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the list in ecx, four arguments on the stack (ret 0x10); the emitter in eax
DECOMP_FUNC(0009F2D0) {
    ctx.eax = decomp::FxEmitterList_Add(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                        decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// the list in edi, the argument on the stack (ret 4)
DECOMP_FUNC(00296C00) {
    ctx.eax = decomp::FX_UpdateFadingComponents(ctx.edi, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the component in ecx, the parent on the stack (ret 4)
DECOMP_FUNC(0029B010) {
    ctx.eax = decomp::FxSoundComponent_SetParent(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the emitter in ecx, the matrix on the stack (ret 4)
DECOMP_FUNC(000972C0) {
    ctx.eax = decomp::FxEmitter_SetMatrix(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the list, the id and the value on the stack (ret 0xc): each matching effect's components' +0x14
DECOMP_FUNC(00296B00) {
    ctx.eax = decomp::FX_CallComponentsById(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x14, decomp::Arg(ctx, 2), 0,
                                            false);
    ctx.esp += 4 + 0xC;
}

DECOMP_FUNC(000A1600) {
    decomp::VectorDrag(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 5),
                       0x9A);
    ctx.esp += 4 + 0x18;
}

// the emitter in ecx; where the block and its end go and the time on the stack (ret 0xc)
DECOMP_FUNC(00097200) {
    ctx.eax = decomp::FxEmitter_BeginParticles(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}

// the component in edx, out in eax
DECOMP_FUNC(0029B0F0) {
    ctx.eax = decomp::FxComponent_GetPosition(ctx.edx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A2AA0) {
    decomp::apsActionTrajectory_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                      decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(0023C300) {
    ctx.eax = decomp::FX_SortEffects();
    decomp::ReturnCdecl(ctx);
}

// the system in ecx; the key in eax
DECOMP_FUNC(00094FC0) {
    ctx.eax = decomp::FxSystem_UpdateSortKey(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the list in ecx, the time on the stack (ret 4)
DECOMP_FUNC(00095250) {
    ctx.eax = decomp::FxSystemList_Update(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool in ecx, the owner on the stack (ret 4); the slot in eax
DECOMP_FUNC(0009BA90) {
    ctx.eax = decomp::apsMemoryPool_Alloc(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the array in ecx, the capacity on the stack (ret 4); 1 or 0 in eax
DECOMP_FUNC(00095A90) {
    ctx.eax = decomp::apsPtrArray_Reserve(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the slot in esi, the type in eax, the duration on the stack (ret 4)
DECOMP_FUNC(002AE780) {
    ctx.eax = decomp::CameraShake_InitSlot(ctx.esi, ctx.eax, decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A0F30) {
    decomp::apsActionAlphaFade_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A1850) {
    ctx.eax = decomp::apsActionSpawnOnDeath_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1),
                                                  decomp::Arg(ctx, 2), decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A0970) {
    ctx.eax = decomp::apsActionLife_Apply(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x18;
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A10A0) {
    decomp::apsActionRandomFadeInOut_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x18;
}

// the component in esi; the falloff in xmm0
DECOMP_FUNC(002A22D0) {
    decomp::FxShakeRumble_GetFalloff(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the effect on the stack, the axis in eax, the origin in ecx
DECOMP_FUNC(0023D5A0) {
    ctx.eax = decomp::FX_PlayEffectWithAxis(decomp::Arg(ctx, 0), ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the entity on the stack
DECOMP_FUNC(0023B5C0) {
    ctx.eax = decomp::FX_KillEffectsOnEntity(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the emitter in ecx, the view on the stack (ret 4)
DECOMP_FUNC(00095E80) {
    ctx.eax = decomp::FxEmitter_Draw(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the emitter in ecx
DECOMP_FUNC(000979D0) {
    ctx.eax = decomp::FxEmitter_EndParticles(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the op in ecx; six arguments, the fourth the sphere, on the stack (ret 0x18) (FxOpdd_AddToList)
DECOMP_FUNC(0009E560) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C7344);
    ctx.esp += 4 + 0x18;
}

// FxOp1dd_AddToList
DECOMP_FUNC(0009E6F0) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C75C4);
    ctx.esp += 4 + 0x18;
}

// FxOp9d5_AddToList
DECOMP_FUNC(0009E830) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C783C);
    ctx.esp += 4 + 0x18;
}

// FxOpd5_AddToList
DECOMP_FUNC(0009E970) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C7ABC);
    ctx.esp += 4 + 0x18;
}

// FxOp15b_AddToList
DECOMP_FUNC(0009EAB0) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C7D3C);
    ctx.esp += 4 + 0x18;
}

// FxOp5b_AddToList
DECOMP_FUNC(0009EBF0) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C7FBC);
    ctx.esp += 4 + 0x18;
}

// FxOpGrid_AddToList
DECOMP_FUNC(0009EDC0) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C75BC);
    ctx.esp += 4 + 0x18;
}

// FxOp53_AddToList
DECOMP_FUNC(0009F0F0) {
    ctx.eax = decomp::FxOp_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), 0x007C733C);
    ctx.esp += 4 + 0x18;
}

// the queue in eax
DECOMP_FUNC(002A5940) {
    ctx.eax = decomp::FX_FlushSpawnQueue(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the command in eax, the name (a script string) in the argument slot; cdecl
DECOMP_FUNC(002A5BB0) {
    ctx.eax = decomp::FXCmd_Type9(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// cdecl: out, m, v
DECOMP_FUNC(000A4D30) {
    decomp::Mat44_TransformVector(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// cdecl: out, m, point
DECOMP_FUNC(00097BA0) {
    decomp::Mat44_TransformPoint(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the emitter in ecx; its frame from the entry esp
DECOMP_FUNC(00097910) {
    decomp::FxEmitter_TransformBounds(ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// out in ecx, the axis and the angle on the stack (the callee removes them); its frame from the entry esp
DECOMP_FUNC(0009FE70) {
    decomp::Quat_FromAxisAngle(ctx.ecx, decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}

// the definition in ecx; the data and the emitter on the stack (the callee removes them); its frame from the entry esp
DECOMP_FUNC(0009C730) {
    ctx.eax = decomp::FxEmitterDef_Finish(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}

// the entity in eax, the origin in ecx, the axis in ebx
DECOMP_FUNC(00284A80) {
    decomp::DObj_GetOwnerPlacement(ctx.eax, ctx.ecx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the list in eax; the key on the stack, its slot's address passed on (ret 4)
DECOMP_FUNC(00299280) {
    ctx.eax = decomp::ZoneAliasList_NextVariant(ctx.eax, ctx.esp + 4);
    ctx.esp += 4 + 4;
}

// FxEmitter_AddParticle: the emitter in ecx, the particle on the stack (ret 4)
DECOMP_FUNC(00097810) {
    ctx.eax = decomp::FxEmitter_AddParticle(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 4 + 4;
}

// apsPath_FindSegment (cursor, distance, length, a, b): walking a path's points (x, y, z words, 12 bytes each, ended
// by an x of -1) from *cursor, the segment the distance falls in: each segment's length (the squared length, or
// itself when it equals 0x7c8c00 or is a NaN, else through 1 / sqrt refined once by 0x7c8be0 and 0x7c8bf0) taken off
// the distance until one is longer. Then the cursor left at its start, *length its length, *distance what is left,
// a and b its ends as (x, y, z, x). Returns 1, or 0 at the path's end; xmm0 the last length looked at
uint32_t apsPath_FindSegment(uint32_t cursor, uint32_t distance, uint32_t length, uint32_t a, uint32_t b) {
    X86Context& c = *t_ctx;
    uint32_t p = at<uint32_t>(cursor, 0);
    float left = at<float>(distance, 0);
    if (at<uint32_t>(p, 0) == 0xFFFFFFFFu) return 0;
    while (at<uint32_t>(p, 0xC) != 0xFFFFFFFFu) {
        const uint32_t pa[4] = {at<uint32_t>(p, 0), at<uint32_t>(p, 4), at<uint32_t>(p, 8), at<uint32_t>(p, 0)};
        const uint32_t pb[4] = {at<uint32_t>(p, 0xC), at<uint32_t>(p, 0x10), at<uint32_t>(p, 0x14), at<uint32_t>(p, 0xC)};
        float sq[3];
        for (uint32_t i = 0; i < 3; i++) {
            float d = std::bit_cast<float>(pb[i]) - std::bit_cast<float>(pa[i]);
            d = d * d;
            sq[i] = d;
        }
        float sum = sq[0] + sq[1];
        sum = sum + sq[2];
        float len;
        if (sum == g(0x007C8C00) || sum != sum) {
            len = sum;
        } else {
            const float y = 1.0f / std::sqrt(sum);
            const float x0 = sum * y;
            const float x3 = x0 * y;
            float x1 = g(0x007C8BE0) - x3;
            x1 = x1 * x0;
            x1 = x1 * g(0x007C8BF0);
            len = x1;
        }
        c.xmm[0].f[0] = len, c.xmm[0].u[1] = 0, c.xmm[0].u[2] = 0, c.xmm[0].u[3] = 0;
        if (len > left) {
            at<uint32_t>(cursor, 0) = p;
            at<float>(length, 0) = len;
            at<float>(distance, 0) = left;
            for (uint32_t i = 0; i < 4; i++) at<uint32_t>(a, i * 4) = pa[i];
            for (uint32_t i = 0; i < 4; i++) at<uint32_t>(b, i * 4) = pb[i];
            return 1;
        }
        p += 0xC;
        left = left - len;
    }
    return 0;
}

// apsPath_FindSegment: five arguments on the stack (ret 0x14)
DECOMP_FUNC(000A2900) {
    using decomp::Arg;
    ctx.eax = decomp::apsPath_FindSegment(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4));
    ctx.esp += 4 + 0x14;
}

// FxEmitter_UpdateVisibility (thiscall: the emitter): with no camera (0x90259c) the emitter marked culled (flag 8 of
// +0xae) at distance 0; else its bounds (+0x60) give a centre (0x95990, w set to z) and a radius (0x95d60, on the x87
// stack), the distance to the camera's position (+0x250: the length by rsqrtss and one Newton step, a zero or NaN
// square kept as is) less the radius, at least 0, kept at +0xb8, and the culled flag set by the camera's sphere test
// (0x29200 of the centre and the radius). Its frame is 16-aligned below the entry; answers the test's eax
uint32_t FxEmitter_UpdateVisibility(uint32_t emitter) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t camera = title_global<uint32_t>(0x0090259C);
    if (camera == 0) {
        for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
        at<uint8_t>(emitter, 0xAE) |= 8;
        at<uint32_t>(emitter, 0xB8) = 0;
        return ctx.eax;
    }
    const uint32_t s = (((entry - 4) & ~15u) - 0x34) - 12;  // push ebp, the aligned frame, push ebx, esi, edi
    ctx.esp = s;
    const uint32_t centre = s + 0x30, radius_local = s + 0x0C;
    const uint32_t bounds = emitter + 0x60;
    CallRegs(0x00095990, {{&X86Context::eax, centre}, {&X86Context::ecx, bounds}, {&X86Context::ebx, camera},
                          {&X86Context::esi, emitter}, {&X86Context::edi, bounds}}, {centre});
    at<uint32_t>(centre, 0x0C) = at<uint32_t>(centre, 8);
    CallRegs(0x00095D60, {{&X86Context::ecx, bounds}, {&X86Context::ebx, camera}, {&X86Context::esi, emitter},
                          {&X86Context::edi, bounds}}, {});
    const float radius = float(X87_ST(0));
    x87_pop(ctx);
    title_global<float>(radius_local) = radius;
    float d[3];
    for (uint32_t i = 0; i < 3; i++) {
        d[i] = at<float>(centre, i * 4) - at<float>(camera, 0x250 + i * 4);
        d[i] = d[i] * d[i];
    }
    float square = d[0] + d[1];
    square = square + d[2];
    const float zero = g(0x007C5330);
    float distance = square;
    if (!(square == zero || square != square || zero != zero)) {
        const float y = 1.0f / std::sqrt(square);  // rsqrtss, exact as recompiled
        const float sy = square * y;
        const float syy = sy * y;
        float h = g(0x007C5310) - syy;
        h = h * sy;
        distance = h * g(0x007C5320);
    }
    float out = distance - title_global<float>(radius_local);
    if (0.0f > out) out = 0.0f;
    at<float>(emitter, 0xB8) = out;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0, ctx.xmm[1].u[i] = 0;
    ctx.xmm[0].f[0] = out;
    const uint32_t r = std::bit_cast<uint32_t>(title_global<float>(radius_local));
    const uint32_t eax = CallRegs(0x00029200, {{&X86Context::eax, centre}, {&X86Context::edx, r}, {&X86Context::ebx, camera},
                                               {&X86Context::esi, emitter}, {&X86Context::edi, bounds}}, {centre, r});
    if (eax & 0xFF)
        at<uint8_t>(emitter, 0xAE) |= 8;
    else
        at<uint8_t>(emitter, 0xAE) &= 0xF7;
    ctx.esp = entry;
    return eax;
}

// thiscall: the emitter in ecx
DECOMP_FUNC(000973B0) {
    ctx.eax = decomp::FxEmitter_UpdateVisibility(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// a vector (lanes 0 to 2) taken into the emitter's frame: lane i is row i's ((r0 v0 + r1 v1) + r2 v2), the rows at
// the pool's +0x10, +0x20, +0x30
void ToEmitterFrame(uint32_t pool, float v[3]) {
    float out[3];
    for (uint32_t i = 0; i < 3; i++) {
        const uint32_t row = pool + 0x10 + i * 0x10;
        float a = at<float>(row, 0) * v[0];
        const float b = at<float>(row, 4) * v[1];
        const float c = at<float>(row, 8) * v[2];
        a = a + b;
        out[i] = a + c;
    }
    for (int i = 0; i < 3; i++) v[i] = out[i];
}

// apsActionMoveFixed_Apply: every particle moved by the definition's vector (+8, +0xc, +0x10), in the emitter's frame
// when its flag (+0x14) is set, times the time step
void apsActionMoveFixed_Apply(uint32_t action, uint32_t first, uint32_t end, uint32_t pool, float dt) {
    const uint32_t def = at<uint32_t>(action, 4);
    float v[3] = {at<float>(def, 8), at<float>(def, 0xC), at<float>(def, 0x10)};
    const uint32_t flag = at<uint32_t>(def, 0x14);
    uint32_t eax_none = flag;
    if (flag != 0) {
        ToEmitterFrame(pool, v);
        eax_none = at<uint32_t>(pool, 0x4C);
    }
    for (float& f : v) f = f * dt;
    AddToParticles(first, end, at<uint32_t>(pool, 0x88), v, eax_none);
}

// apsActionForce_Apply: every particle's velocity gets the definition's force (+8, +0xc, +0x10) times the time step,
// in the emitter's frame when its flag (+0x14) is set
void apsActionForce_Apply(uint32_t action, uint32_t first, uint32_t end, uint32_t pool, float dt) {
    const uint32_t def = at<uint32_t>(action, 4);
    float v[3] = {at<float>(def, 8), at<float>(def, 0xC), at<float>(def, 0x10)};
    for (float& f : v) f = f * dt;
    if (at<uint32_t>(def, 0x14) != 0) ToEmitterFrame(pool, v);
    const uint32_t off = at<uint8_t>(pool, 0x97);
    AddToParticles(first + off, end + off, at<uint32_t>(pool, 0x88), v, off);
}

// apsActionAngleToEmitter{X,Y,Z}_Apply: the angle of one of the emitter's axes (its matrix row at the pool's +0x10,
// +0x20 or +0x30) seen in the view: apsAtan2 of the row's dot products with the view's two axes (0x909960 and
// 0x909970, each ((x x' + y y') + z z')), plus 0x909980 - 0x83ed0c, times 0x909984, at the x87's precision, written
// to every particle's angle (the byte offset at the pool's +0x92). Nothing when both dot products are 0
void apsActionAngleToEmitter_Apply(uint32_t first, uint32_t end, uint32_t pool, uint32_t row) {
    X86Context& ctx = *t_ctx;
    const float offset = g(0x00909980) - g(0x0083ED0C);
    const float scale = g(0x00909984);
    float dot[2];
    for (uint32_t k = 0; k < 2; k++) {
        const uint32_t axis = 0x00909960 + k * 0x10;
        const float a = at<float>(pool, row) * g(axis);
        const float b = at<float>(pool, row + 4) * g(axis + 4);
        const float c = at<float>(pool, row + 8) * g(axis + 8);
        dot[k] = a + b;
        dot[k] = dot[k] + c;
    }
    if (dot[0] == 0.0f && dot[1] == 0.0f) return;
    Call(0x000A4AC0, {Bits(dot[0]), Bits(dot[1])});  // apsAtan2(y, x): the angle on the x87 stack
    double angle = X87_ST(0);
    x87_pop(ctx);
    angle = X87(angle + double(offset));
    angle = X87(angle * double(scale));
    const float value = float(angle);
    const uint32_t stride = at<uint32_t>(pool, 0x88);
    for (uint32_t p = first + at<uint8_t>(pool, 0x92); p < end; p += stride) at<float>(p, 0) = value;
}

// the scale that makes a vector of squared length sq unit length, as the game's SSE code has it: 0x7c8c20 (lane 0)
// when sq is 0, else rsqrtss of sq without its sign (and-not 0x7c8ba0) and one Newton step, (0x7c8be0 - r r a) r
// times 0x7c8bf0. A NaN square is not 0 and goes through the Newton step
float UnitScale(float sq) {
    if (sq == 0.0f) return g(0x007C8C20);
    const float a = std::bit_cast<float>(~title_global<uint32_t>(0x007C8BA0) & Bits(sq));
    const float r = 1.0f / std::sqrt(a);  // rsqrtss, exact as recompiled
    float e = r * r;
    e = e * a;
    float n = g(0x007C8BE0) - e;
    n = n * r;
    n = n * g(0x007C8BF0);
    return n;
}

// the three floats at p made unit length: the square ((x x + y y) + z z), each times UnitScale of it
void MakeUnit(uint32_t p) {
    float v[3] = {at<float>(p, 0), at<float>(p, 4), at<float>(p, 8)};
    float sq = v[0] * v[0];
    const float yy = v[1] * v[1];
    const float zz = v[2] * v[2];
    sq = sq + yy;
    sq = sq + zz;
    const float scale = UnitScale(sq);
    for (uint32_t i = 0; i < 3; i++) at<float>(p, i * 4) = v[i] * scale;
}

// the particle system's random number (seed 0x909f6c: 0x3039 - seed * 0x3e39b193, kept to 31 bits) as a float in
// [1, 2): its top 23 bits as the mantissa of 1
float ActionRandom() {
    uint32_t& seed = title_global<uint32_t>(0x00909F6C);
    const uint32_t r = (0x3039u - seed * 0x3E39B193u) & 0x7FFFFFFFu;
    seed = r;
    return std::bit_cast<float>((r >> 8) | 0x3F800000u);
}

// value clamped to [lo, hi]: lo when lo > value, else hi when value > hi (a NaN kept)
float Clamp(float value, float lo, float hi) {
    if (lo > value) return lo;
    if (value > hi) return hi;
    return value;
}

// the three floats at p set to v (the game's movups of four lanes with the fourth put back)
void StoreXyz(uint32_t p, const float v[3]) {
    for (uint32_t i = 0; i < 3; i++) at<float>(p, i * 4) = v[i];
}

// a particle generator (the emitter action's definition holds 16): its vtable slot 1 fills n floats at out (thiscall,
// ret 8), called at the game's esp (esp0)
void Generate(uint32_t gen, uint32_t n, uint32_t out) {
    CallReg(&X86Context::ecx, gen, at<uint32_t>(at<uint32_t>(gen, 0), 4), {n, out});
}

// one float from a generator into out, or fallback without one
float Generate1(uint32_t gen, uint32_t out, float fallback) {
    if (gen == 0) return fallback;
    Generate(gen, 1, out);
    return at<float>(out, 0);
}

// three floats from a generator into out (16 bytes), or the four words at 0x7c8c00 without one
void Generate3(uint32_t gen, uint32_t out) {
    if (gen != 0) {
        Generate(gen, 3, out);
        return;
    }
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = title_global<uint32_t>(0x007C8C00 + i * 4);
}

// the action in ecx; the first and end particles, the pool, two more and the time step on the stack (ret 0x18)
DECOMP_FUNC(000A1BC0) {
    decomp::apsActionColorShift_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A39F0) {
    decomp::apsActionMoveFixed_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A3BB0) {
    decomp::apsActionForce_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                 decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// the emitter's X, Y and Z axes: the first and end particles and the pool on the stack, three more unused (ret 0x18)
DECOMP_FUNC(000A1FA0) {
    decomp::apsActionAngleToEmitter_Apply(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x10);
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A20C0) {
    decomp::apsActionAngleToEmitter_Apply(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x20);
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A21E0) {
    decomp::apsActionAngleToEmitter_Apply(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x30);
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A2300) {
    decomp::apsActionFrenetMove_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                      decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// the emitters' action in ecx; the first and end particles, the pool, two more and the time step on the stack
// (ret 0x18); its frame from the entry esp
DECOMP_FUNC(000A2E40) {
    const uint32_t entry = ctx.esp;
    ctx.eax = decomp::apsActionEmitter_Apply(ctx.ecx, decomp::Arg(ctx, 2), decomp::Arg(ctx, 5), entry);
    ctx.esp = entry + 4 + 0x18;
}

// the capacity the arrays grow to from a count: one more up to 3, then four more
int32_t Grown(int32_t count) { return count > 3 ? count + 4 : count + 1; }

// apsPtrArray_PushBack: a pointer (read through value) added at the end, the array grown first when full (in place
// by 0x95880, else into a new block from 0x95830 with the old one freed by 0x957D0). eax 1, or 0 without data
uint32_t apsPtrArray_PushBack(uint32_t array, uint32_t value) {
    if (Count(array) >= Capacity(array)) {
        const int32_t count = Count(array);
        const int32_t capacity = Grown(count);
        if (This(array, 0x00095880, {uint32_t(capacity), uint32_t(count + 1)}) == 0) {
            const uint32_t data = This(array, 0x00095830, {uint32_t(capacity), uint32_t(count + 1)});
            if (data == 0) return 0;
            for (int32_t i = 0; i < count; i++)
                kernel::W32(data + uint32_t(i) * 4, at<uint32_t>(at<uint32_t>(array, 0), uint32_t(i) * 4));
            This(array, 0x000957D0);
            Count(array) = int16_t(count);
            at<uint32_t>(array, 0) = data;
            Capacity(array) = int16_t(capacity);
            kernel::W32(data + uint32_t(Count(array)) * 4, kernel::R32(value));
            Count(array)++;
            return 1;
        }
        Capacity(array) = int16_t(capacity);
    }
    const uint32_t data = at<uint32_t>(array, 0);
    if (data == 0) return 0;
    kernel::W32(data + uint32_t(int32_t(Count(array))) * 4, kernel::R32(value));
    Count(array)++;
    return 1;
}

// apsParamArray_Reserve: room for size parameters (12 bytes each): nothing when the capacity is enough, else grown
// in place (0x95930) or moved to a new block (0x958E0, the old one freed by 0x957D0). eax 1, or 0 when that fails
uint32_t apsParamArray_Reserve(uint32_t array, int32_t size) {
    if (size <= Capacity(array)) return 1;
    const int32_t count = Count(array);
    if (This(array, 0x00095930, {uint32_t(size), uint32_t(count)}) != 0) {
        Capacity(array) = int16_t(size);
        return 1;
    }
    const uint32_t data = This(array, 0x000958E0, {uint32_t(size), uint32_t(count)});
    if (data == 0) return 0;
    for (int32_t i = 0; i < count; i++) Copy12(data + uint32_t(i) * 12, at<uint32_t>(array, 0) + uint32_t(i) * 12);
    This(array, 0x000957D0);
    at<uint32_t>(array, 0) = data;
    Count(array) = int16_t(count);
    Capacity(array) = int16_t(size);
    return 1;
}

// apsParamArray_PushBack: a parameter (12 bytes, read through value) added at the end, the array grown first when
// full as apsPtrArray_PushBack does. eax 1, or 0 without data
uint32_t apsParamArray_PushBack(uint32_t array, uint32_t value) {
    uint32_t slot;
    if (Count(array) >= Capacity(array)) {
        const int32_t count = Count(array);
        const int32_t capacity = Grown(count);
        if (This(array, 0x00095930, {uint32_t(capacity), uint32_t(count + 1)}) == 0) {
            const uint32_t data = This(array, 0x000958E0, {uint32_t(capacity), uint32_t(count + 1)});
            if (data == 0) return 0;
            for (int32_t i = 0; i < count; i++)
                Copy12(data + uint32_t(i) * 12, at<uint32_t>(array, 0) + uint32_t(i) * 12);
            This(array, 0x000957D0);
            at<uint32_t>(array, 0) = data;
            Capacity(array) = int16_t(capacity);
            Count(array) = int16_t(count);
            slot = data + uint32_t(count) * 12;
            Copy12(slot, value);
            Count(array)++;
            return 1;
        }
        Capacity(array) = int16_t(capacity);
    }
    const uint32_t data = at<uint32_t>(array, 0);
    if (data == 0) return 0;
    slot = data + uint32_t(int32_t(Count(array))) * 12;
    Copy12(slot, value);
    Count(array)++;
    return 1;
}

// apsPoolSet_Alloc: a block of size (none for 0) from the pool set's pools (+0 the pools, +6 their count; a pool's
// +0x14 is its block size): the pool of exactly that size (a later one only while the chosen one has nothing free,
// its +0 equal to its +4), else the smallest larger one; the largest size asked kept in +0x18. The pool's allocation
// (0x9BA90) counted in +0x10 and +8 (bytes), a failure in +0x14 and +0xc. eax the block or 0
uint32_t apsPoolSet_Alloc(uint32_t set, int32_t size) {
    if (size == 0) return 0;
    if (size > at<int32_t>(set, 0x18)) at<int32_t>(set, 0x18) = size;
    const uint32_t first = at<uint32_t>(set, 0);
    const uint32_t end = first + uint32_t(int32_t(Count(set))) * 4;
    uint32_t best = 0;
    int32_t best_gap = 0x40000000;
    for (uint32_t p = first; p != end; p += 4) {
        const uint32_t pool = kernel::R32(p);
        const int32_t gap = Wrap(at<uint32_t>(pool, 0x14) - uint32_t(size));
        if (gap == 0) {
            if (best != 0 && at<uint32_t>(best, 0) != at<uint32_t>(best, 4)) continue;
            best = pool;
        } else {
            if (gap < 0 || gap >= best_gap) continue;
            best_gap = gap;
            best = pool;
        }
    }
    if (best == 0) return 0;
    const uint32_t block = This(best, 0x0009BA90, {uint32_t(size)});
    if (block == 0) {
        at<uint32_t>(set, 0x14)++;
        at<uint32_t>(set, 0xC) += uint32_t(size);
    } else {
        at<uint32_t>(set, 0x10)++;
        at<uint32_t>(set, 8) += uint32_t(size);
    }
    return block;
}

// apsPtrVector_PushFront: with room, the pointers are moved up one place and nothing else is done (the value is not
// stored and the count not changed, as in the game); when full, a new block of count + 1 pointers is made with the
// value first and the old ones after it, the old block freed. eax 1, or 0 when the allocation fails
uint32_t apsPtrVector_PushFront(uint32_t vector, uint32_t value) {
    const int16_t count16 = Count(vector);
    if (count16 < Capacity(vector)) {
        if (count16 > 0) {
            const uint32_t data = at<uint32_t>(vector, 0);
            for (uint32_t p = data + uint32_t(int32_t(count16)) * 4; p != at<uint32_t>(vector, 0); p -= 4)
                kernel::W32(p, kernel::R32(p - 4));
        }
        return 1;
    }
    const int32_t count = count16;
    const uint32_t data = Allocator(4, {uint32_t(count + 1) * 4, 4});
    if (data == 0) return 0;
    for (int32_t i = 0; i < Count(vector); i++)
        kernel::W32(data + 4 + uint32_t(i) * 4, at<uint32_t>(at<uint32_t>(vector, 0), uint32_t(i) * 4));
    if (at<uint32_t>(vector, 0) != 0) {
        Allocator(8, {at<uint32_t>(vector, 0)});
        at<uint32_t>(vector, 0) = 0;
        Capacity(vector) = 0;
        Count(vector) = 0;
    }
    Capacity(vector) = int16_t(count + 1);
    Count(vector) = int16_t(count);
    at<uint32_t>(vector, 0) = data;
    kernel::W32(data, kernel::R32(value));
    Count(vector)++;
    return 1;
}

// apsPtrVector_PushBack: a pointer (read through value) added at the end; when full the vector moves to a new block
// (one more pointer up to 3, then four more), the old block freed. eax 1, or 0 when the allocation fails
uint32_t apsPtrVector_PushBack(uint32_t vector, uint32_t value) {
    if (Count(vector) < Capacity(vector)) {
        kernel::W32(at<uint32_t>(vector, 0) + uint32_t(int32_t(Count(vector))) * 4, kernel::R32(value));
        Count(vector)++;
        return 1;
    }
    const int32_t count = Count(vector);
    const int32_t capacity = Grown(count);
    const uint32_t data = Allocator(4, {uint32_t(capacity) * 4, 4});
    if (data == 0) return 0;
    for (int32_t i = 0; i < count; i++)
        kernel::W32(data + uint32_t(i) * 4, at<uint32_t>(at<uint32_t>(vector, 0), uint32_t(i) * 4));
    if (at<uint32_t>(vector, 0) != 0) {
        Allocator(8, {at<uint32_t>(vector, 0)});
        at<uint32_t>(vector, 0) = 0;
        Capacity(vector) = 0;
        Count(vector) = 0;
    }
    Capacity(vector) = int16_t(capacity);
    Count(vector) = int16_t(count);
    at<uint32_t>(vector, 0) = data;
    kernel::W32(data + uint32_t(count) * 4, kernel::R32(value));
    Count(vector)++;
    return 1;
}

// each: the array in ecx, the value (a pointer) on the stack, ret 4
DECOMP_FUNC(00095B10) {
    ctx.eax = decomp::apsPtrArray_PushBack(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00095BC0) {
    ctx.eax = decomp::apsParamArray_Reserve(ctx.ecx, int32_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00095C70) {
    ctx.eax = decomp::apsParamArray_PushBack(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the set in ecx, the size and an unused word on the stack (ret 8)
DECOMP_FUNC(0009BBA0) {
    ctx.eax = decomp::apsPoolSet_Alloc(ctx.ecx, int32_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(0009CB60) {
    ctx.eax = decomp::apsPtrVector_PushFront(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0009F570) {
    ctx.eax = decomp::apsPtrVector_PushBack(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// Quat_RotateVector: the vector (three floats, in place) rotated by the quaternion q (x, y, z, w): q * (v, 0) * the
// conjugate of q, the conjugate's parts taken as 0 - each. The game leaves the second result (before its last sum) in
// its argument's slot (arg_slot). edx the quaternion's w bits
void Quat_RotateVector(uint32_t q, uint32_t vec, uint32_t arg_slot) {
    const float zero = 0.0f;
    const float q0 = at<float>(q, 0), q1 = at<float>(q, 4), q2 = at<float>(q, 8), q3 = at<float>(q, 0xC);
    const float v0 = at<float>(vec, 0), v1 = at<float>(vec, 4), v2 = at<float>(vec, 8);
    const float nq0 = zero - q0;
    const float nq2 = zero - q2;
    // the product q * (v, 0)
    float t = v2 * q1;
    float a = v0 * q3;
    a = a + t;
    t = q0 * zero;
    a = a + t;
    t = q2 * v1;
    a = a - t;
    float b = v1 * q3;
    t = q0 * v2;
    b = b - t;
    t = q2 * v0;
    b = b + t;
    t = q1 * zero;
    b = b + t;
    float c = q0 * v1;
    t = v2 * q3;
    c = c + t;
    const float nq1 = zero - q1;
    t = v0 * q1;
    c = c - t;
    t = q2 * zero;
    c = c + t;
    float d = q3 * zero;
    t = q0 * v0;
    d = d - t;
    t = v1 * q1;
    d = d - t;
    t = q2 * at<float>(vec, 8);
    d = d - t;
    // times the conjugate
    float x = b * nq2;
    t = q3 * a;
    x = x + t;
    t = d * nq0;
    x = x + t;
    t = c * nq1;
    x = x - t;
    float y = d * nq1;
    t = nq2 * a;
    float z = d * nq2;
    y = y - t;
    t = q3 * b;
    float u = b * nq0;
    y = y + t;
    float w = nq1 * a;
    z = z + w;
    z = z - u;
    float s = c * nq0;
    kernel::W32(arg_slot, Bits(y));
    float r = q3 * c;
    y = y + s;
    z = z + r;
    at<float>(vec, 0) = x;
    at<float>(vec, 4) = y;
    at<float>(vec, 8) = z;
    t_ctx->edx = Bits(q3);
}

// the arc tangent's polynomial on the reduced ratio r (below 0x83eb24: r + r^3 k9c + r^5 k98 + r^7 k94) or else on
// t = sqrt(|(1 - r) * 0x83eb24|) (0x83ee88 - (t k^a8 + t^3 k90 + t^5 k2c - t^7 k8c)); the half the game measures
// from 0x83ed0c (flip) has it subtracted from there. r_slot is the frame word the game keeps r and t in
float AtanPoly(float r, bool flip, uint32_t r_slot) {
    X86Context& c = *t_ctx;
    kernel::W32(r_slot, Bits(r));
    float x0, x1, x2, x3, x4;
    if (g(0x0083EB24) > r) {
        x4 = r;
        x3 = r * r;
        float r3 = x3 * r;
        x2 = r3;
        r3 = r3 * g(0x0083EE9C);
        x2 = x2 * x3;
        float r7 = x2;
        x2 = x2 * g(0x0083EE98);
        r7 = r7 * x3;
        r7 = r7 * g(0x0083EE94);
        r7 = r7 + x2;
        r7 = r7 + r3;
        r7 = r7 + r;
        if (flip) {
            x1 = r7;
            x0 = g(0x0083ED0C) - x1;
        } else {
            x1 = r3;
            x0 = r7;
        }
    } else {
        double d = X87(double(g(0x0083EB20)) - double(r));
        d = X87(d * double(g(0x0083EB24)));
        const float t = float(X87(std::sqrt(std::fabs(d))));
        kernel::W32(r_slot, Bits(t));
        x3 = t;
        x4 = t * t;
        float t3 = x4 * t;
        x3 = x3 * g(0x0083EBA8);
        x2 = t3;
        t3 = t3 * g(0x0083EE90);
        x2 = x2 * x4;
        float t7 = x2;
        x2 = x2 * g(0x0083ED2C);
        t7 = t7 * x4;
        t7 = t7 * g(0x0083EE8C);
        t7 = t7 - x2;
        t7 = t7 - t3;
        t7 = t7 - x3;
        t7 = t7 + g(0x0083EE88);
        if (flip) {
            x1 = t7;
            x0 = g(0x0083ED0C) - x1;
        } else {
            x1 = t3;
            x0 = t7;
        }
    }
    const float regs[5] = {x0, x1, x2, x3, x4};
    for (int i = 0; i < 5; i++) SetXmmScalar(i, regs[i]);
    (void)c;
    return x0;
}

// FX_AxesFromForward: two axes at right angles to a unit forward vector (edi): right (esi) is (f2, -f0, f1) with its
// part along forward taken out (r - (f . r) f), then normalized unless its length (__CIsqrt, as a float) is
// 0x83eafc exactly; up (ebx) is right x forward. Every value read from memory where the game reads it
void FX_AxesFromForward(uint32_t f, uint32_t r, uint32_t up) {
    X86Context& ctx = *t_ctx;
    at<float>(r, 4) = 0.0f - at<float>(f, 0);
    at<uint32_t>(r, 8) = at<uint32_t>(f, 4);
    at<uint32_t>(r, 0) = at<uint32_t>(f, 8);
    float d = at<float>(f, 0) * at<float>(r, 0);
    float t = at<float>(f, 8) * at<float>(r, 8);
    d = d + t;
    t = at<float>(r, 4) * at<float>(f, 4);
    d = d + t;
    const float neg = 0.0f - d;
    t = at<float>(f, 0) * neg;
    at<float>(r, 0) = t + at<float>(r, 0);
    t = at<float>(f, 4) * neg;
    at<float>(r, 4) = t + at<float>(r, 4);
    t = at<float>(f, 8) * neg;
    const float r2 = t + at<float>(r, 8);
    const float r0 = at<float>(r, 0), r1 = at<float>(r, 4);
    at<float>(r, 8) = r2;
    float sq = r2 * r2;
    t = r0 * r0;
    sq = sq + t;
    t = r1 * r1;
    sq = sq + t;
    x87_push(ctx, double(sq));
    Call(0x0033ACF4, {});  // __CIsqrt
    const float len = float(X87_ST(0));
    x87_pop(ctx);
    if (!(len == g(0x0083EAFC))) {
        const float inv = g(0x0083EB20) / len;
        at<float>(r, 0) = at<float>(r, 0) * inv;
        at<float>(r, 4) = at<float>(r, 4) * inv;
        at<float>(r, 8) = at<float>(r, 8) * inv;
    }
    float a = at<float>(r, 4) * at<float>(f, 8);
    float b = at<float>(r, 8) * at<float>(f, 4);
    at<float>(up, 0) = a - b;
    a = at<float>(r, 8) * at<float>(f, 0);
    b = at<float>(f, 8) * at<float>(r, 0);
    at<float>(up, 4) = a - b;
    a = at<float>(f, 4) * at<float>(r, 0);
    b = at<float>(r, 4) * at<float>(f, 0);
    at<float>(up, 8) = a - b;
}

// Quat_FromEuler: three angles to a quaternion: each made by Quat_FromAxisAngle (0x9fe70) about its axis (0x7c87b0,
// 0x7c87c0, 0x7c87d0, each times 0x7c8790 lane by lane), z first, then x, then y, all in the game's 16-aligned frame
// below the entry esp, at the game's esp for each call; then y * (x * z), every product and sum in the game's order
void Quat_FromEuler(uint32_t out, uint32_t x_angle, uint32_t y_angle, uint32_t z_angle) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = ((entry - 4) & ~15u) - 0x40;
    const float one = g(0x007C8790);
    // the quaternion about an axis (0x7c87d0 etc.) by an angle into the frame at q; the axis built at axis
    const auto about = [&](uint32_t q, uint32_t axis_const, uint32_t axis, uint32_t angle) {
        for (uint32_t i = 0; i < 4; i++) at<float>(axis, i * 4) = g(axis_const + i * 4) * one;
        ctx.esp = frame;
        CallReg(&X86Context::ecx, q, 0x0009FE70, {axis, angle});
    };
    for (uint32_t i = 0; i < 4; i++) at<float>(frame + 0x10, i * 4) = one;
    about(frame, 0x007C87D0, frame + 0x20, z_angle);
    about(frame + 0x20, 0x007C87B0, frame + 0x30, x_angle);
    about(frame + 0x10, 0x007C87C0, frame + 0x30, y_angle);
    ctx.esp = entry;
    float a[4], b[4], c[4];
    for (uint32_t i = 0; i < 4; i++) {
        a[i] = at<float>(frame, i * 4);         // z
        b[i] = at<float>(frame + 0x20, i * 4);  // x
        c[i] = at<float>(frame + 0x10, i * 4);  // y
    }
    float t0 = b[2] * a[1];
    float p = a[3] * b[0];
    t0 = t0 + p;
    p = b[3] * a[0];
    t0 = t0 + p;
    p = a[2] * b[1];
    t0 = t0 - p;
    float t1 = b[1] * a[3];
    p = b[2] * a[0];
    t1 = t1 - p;
    p = a[1] * b[3];
    t1 = t1 + p;
    p = a[2] * b[0];
    t1 = t1 + p;
    float t2 = b[2] * a[3];
    p = b[1] * a[0];
    t2 = t2 + p;
    p = a[1] * b[0];
    t2 = t2 - p;
    p = a[2] * b[3];
    t2 = t2 + p;
    float t3 = b[3] * a[3];
    p = b[0] * a[0];
    t3 = t3 - p;
    p = b[1] * a[1];
    t3 = t3 - p;
    p = b[2] * a[2];
    t3 = t3 - p;
    float r0 = c[2] * t1;
    p = c[3] * t0;
    r0 = r0 + p;
    p = t3 * c[0];
    r0 = r0 + p;
    p = c[1] * t2;
    r0 = r0 - p;
    float r1 = c[1] * t3;
    p = c[2] * t0;
    r1 = r1 - p;
    p = c[3] * t1;
    r1 = r1 + p;
    p = t2 * c[0];
    r1 = r1 + p;
    float r2 = c[2] * t3;
    p = c[1] * t0;
    r2 = r2 + p;
    p = t1 * c[0];
    r2 = r2 - p;
    p = c[3] * t2;
    r2 = r2 + p;
    float r3 = c[3] * t3;
    p = t0 * c[0];
    r3 = r3 - p;
    p = c[1] * t1;
    r3 = r3 - p;
    p = c[2] * t2;
    r3 = r3 - p;
    at<float>(frame + 0x2C, 0) = t3;
    at<float>(frame, 0) = r0;
    at<float>(frame, 4) = r1;
    at<float>(frame, 8) = r2;
    at<float>(frame, 0xC) = r3;
    at<float>(out, 0) = r0;
    at<float>(out, 4) = r1;
    at<float>(out, 8) = r2;
    at<float>(out, 0xC) = r3;
    ctx.eax = out;
    ctx.ecx = out;
}

// the quaternion in ecx, the vector on the stack (ret 4)
DECOMP_FUNC(0009F6C0) {
    const uint32_t vec = decomp::Arg(ctx, 0);
    decomp::Quat_RotateVector(ctx.ecx, vec, ctx.esp + 4);
    ctx.eax = vec;
    ctx.esp += 4 + 4;
}

// y and x on the stack; the result on the x87 stack
DECOMP_FUNC(000A4AC0) {
    decomp::apsAtan2(decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), ctx.esp + 8, ctx.esp - 0xC);
    decomp::ReturnCdecl(ctx);
}

// the list on the stack
DECOMP_FUNC(00298F50) {
    ctx.eax = decomp::ParamChoiceList_PickRandom(decomp::Arg(ctx, 0), ctx.esp - 0x8C);
    decomp::ReturnCdecl(ctx);
}

// forward in edi, right in esi, up in ebx
DECOMP_FUNC(0029A430) {
    decomp::FX_AxesFromForward(ctx.edi, ctx.esi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the quaternion out and the x, y and z angles on the stack; eax and ecx out
DECOMP_FUNC(000A00F0) {
    decomp::Quat_FromEuler(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// apsEffect_Spawn: unless 0x78 effects were spawned already, an effect of the template (a2, a3) made
// (apsEffect_Create 0x95670); when spawning is shut (0x9099a8) or the list is full it is marked dead (+0x4e bit 4),
// destroyed and given back to the pool (0x909994 + 8), and 0 is answered. Else it is listed and placed: its 64-byte
// matrix copied, multiplied by the given matrix and point (0x9fa80) when there is one, else only moved to the point
// (four words), then set (0x95600). Answers the effect
uint32_t apsEffect_Spawn(uint32_t matrix, uint32_t point, uint32_t def, uint32_t owner) {
    if (int32_t(title_global<uint32_t>(kEffectCount)) >= 0x78) return 0;
    const uint32_t effect = Call(0x00095670, {def, owner});
    if (effect == 0) return 0;
    if (title_global<uint32_t>(0x009099A8) != 0 || title_global<uint32_t>(kEffectCount) == 0x78) {
        at<uint16_t>(effect, 0x4E) = uint16_t(at<uint16_t>(effect, 0x4E) | 4);
        CallRegs(0x00094AD0, {{kEcx, effect}}, {});
        CallRegs(0x0009B770, {{kEcx, title_global<uint32_t>(0x00909994) + 8}}, {effect});
        return 0;
    }
    title_global<uint32_t>(kEffectList + title_global<uint32_t>(kEffectCount) * 4) = effect;
    title_global<uint32_t>(kEffectCount) += 1;
    GuestArray<uint32_t, 16> local({});
    for (uint32_t i = 0; i < 16; i++) at<uint32_t>(local.addr(), i * 4) = at<uint32_t>(effect, i * 4);
    if (matrix != 0) {
        Call(0x0009FA80, {local.addr(), matrix, point});
    } else {
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(local.addr(), 0x30 + i * 4) = at<uint32_t>(point, i * 4);
    }
    CallRegs(0x00095600, {{kEcx, effect}}, {local.addr()});
    return effect;
}

// apsGroup_Create (ecx the group): the renderer (a1) and the nine-word layout (a2, +0x84..: +0x88 the particle size)
// kept, the capacity (a0, +0xa8), counts and the bounds cleared, the bounds' min (+0x60) set to the big value
// 0x7c5000 in four lanes and the max (+0x70) to the same with the sign mask 0x7c52d0, the free index -1 (+0xac) and
// the flags 1, or 3 with a3 (+0xae); the particle buffer allocated (the allocator 0x8bb760, its +4: size times
// capacity, 0x80 aligned). Without memory an error is printed and 0 answered; else the matrix (+0x10) made identity,
// +0xb0..+0xb8 cleared and 1 answered
uint32_t apsGroup_Create(uint32_t group, uint32_t capacity, uint32_t renderer, uint32_t layout, uint32_t sorted) {
    at<uint32_t>(group, 0) = renderer;
    at<float>(group, 0x80) = 0.0f;
    for (uint32_t i = 0; i < 9; i++) at<uint32_t>(group, 0x84 + i * 4) = at<uint32_t>(layout, i * 4);
    at<uint32_t>(group, 0xA8) = capacity;
    at<uint32_t>(group, 0xC0) = 0;
    at<uint32_t>(group, 0xC4) = 0;
    at<float>(group, 0x58) = 0.0f;
    at<float>(group, 0x54) = 0.0f;
    at<float>(group, 0x50) = 0.0f;
    const uint32_t big = title_global<uint32_t>(0x007C5000);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(group, 0x60 + i * 4) = big;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(group, 0x70 + i * 4) = big ^ title_global<uint32_t>(0x007C52D0 + i * 4);
    const uint32_t size = at<uint32_t>(group, 0x88) * at<uint32_t>(group, 0xA8);
    at<uint16_t>(group, 0xAC) = 0xFFFF;
    at<uint16_t>(group, 0xAE) = uint16_t(sorted != 0 ? 3 : 1);
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    const uint32_t vtable = at<uint32_t>(allocator, 0);
    const uint32_t buffer =
        CallRegs(at<uint32_t>(vtable, 4), {{kEcx, allocator}, {kEdx, vtable}, {kEax, size}}, {size, 0x80});
    at<uint32_t>(group, 0xBC) = buffer;
    if (buffer == 0) {
        Call(0x0009D000, {title_global<uint32_t>(0x00909908), 1, 0x007C5520});
        return 0;
    }
    Call(0x0001C140, {group + 0x10});
    at<float>(group, 0xB0) = 0.0f;
    at<float>(group, 0xB4) = 0.0f;
    at<float>(group, 0xB8) = 0.0f;
    return 1;
}

// apsActionSpawnTimed_Apply (ecx the action, its definition at +4: +8 the period, +0xc the effect, +0x10 the first
// delay): for each particle from first to end (the pool's +0x88 the stride) its timer (the byte offset +0xa0) gets
// the first delay while its age (offset +0x95) is 0, then counts down by the time step; when it runs out it starts
// again (the period added, and at least the period) and the effect is spawned at the particle's position, with the
// particle's matrix (offset +0x91) when the pool has one (+0x84 bit 0x20)
void apsActionSpawnTimed_Apply(uint32_t action, uint32_t first, uint32_t end, uint32_t pool, float dt) {
    const uint32_t def = at<uint32_t>(action, 4);
    float period = at<float>(def, 8);
    const uint32_t effect = at<uint32_t>(def, 0x0C);
    if (effect == 0) return;
    const uint32_t stride = at<uint32_t>(pool, 0x88);
    uint32_t age = first + at<uint8_t>(pool, 0x95);
    uint32_t timer = first + at<uint8_t>(pool, 0xA0);
    uint32_t matrix = 0;
    if (at<uint8_t>(pool, 0x84) & 0x20) matrix = first + at<uint8_t>(pool, 0x91);
    for (uint32_t p = first; p != end;) {
        if (at<float>(age, 0) == 0.0f) at<float>(timer, 0) = at<float>(at<uint32_t>(action, 4), 0x10) + at<float>(timer, 0);
        float t = at<float>(timer, 0) - dt;
        at<float>(timer, 0) = t;
        if (0.0f >= t) {  // comiss: not when unordered
            t = t + period;
            at<float>(timer, 0) = t;
            if (0.0f >= t) at<float>(timer, 0) = period;
            GuestArray<uint32_t, 4> position({at<uint32_t>(p, 0), at<uint32_t>(p, 4), at<uint32_t>(p, 8), at<uint32_t>(p, 12)});
            Call(0x000956E0, {matrix, position.addr(), effect, title_global<uint32_t>(0x00909998)});
        }
        age += stride;
        p += stride;
        timer += stride;
        if (matrix != 0) matrix += stride;
    }
}

uint32_t FxFree(uint32_t block) {
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    const uint32_t vtable = at<uint32_t>(allocator, 0);
    return CallRegs(at<uint32_t>(vtable, 8), {{kEcx, allocator}, {kEdx, vtable}, {kEax, block}}, {block});
}

// apsPtrVector_Resize (ecx the vector: +0 its data, +4 its capacity, +6 its count, 16-bit): a size within the
// capacity only sets the count (the old count left in the argument's slot, as the game's code does); else a new
// block of that many pointers allocated with the allocation hook 0x909948 off for the call (0 answered without
// memory), the pointers copied over, the old block freed the same way, and the size made count and capacity
uint32_t apsPtrVector_Resize(uint32_t vec, uint32_t size) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    if (int32_t(size) <= int32_t(at<int16_t>(vec, 4))) {
        const int32_t old = at<int16_t>(vec, 6);
        at<uint16_t>(vec, 6) = uint16_t(size);
        kernel::W32(entry + 4, uint32_t(old));
        return 1;
    }
    Depth d(16);  // push ebp, esi, ebx, edi
    uint32_t hook = title_global<uint32_t>(0x00909948);
    title_global<uint32_t>(0x00909948) = 0;
    const uint32_t data = FxAlloc(size * 4, 4);
    title_global<uint32_t>(0x00909948) = hook;
    if (data == 0) return 0;
    for (int32_t i = 0; i < at<int16_t>(vec, 6); i++) at<uint32_t>(data, uint32_t(i) * 4) = at<uint32_t>(at<uint32_t>(vec, 0), uint32_t(i) * 4);
    if (at<uint32_t>(vec, 0) != 0) {
        hook = title_global<uint32_t>(0x00909948);
        title_global<uint32_t>(0x00909948) = 0;
        FxFree(at<uint32_t>(vec, 0));
        title_global<uint32_t>(0x00909948) = hook;
        at<uint32_t>(vec, 0) = 0;
        at<uint16_t>(vec, 4) = 0;
        at<uint16_t>(vec, 6) = 0;
    }
    at<uint32_t>(vec, 0) = data;
    at<uint16_t>(vec, 6) = uint16_t(size);
    at<uint16_t>(vec, 4) = uint16_t(size);
    return 1;
}

// apsPoolSet_AddPool (ecx the pool set; the item size and count, ret 8): nothing for an empty pool (0 answered); else
// one block (16 aligned) holding the pool's header (the size times 8 plus 0xa3, rounded to 0x80) and its items
// (rounded to 0x80): the header cleared (+0xc 0x7fffffff, +0x10 and the 16-bit +0x20 -1, +0x1c its free list at
// +0x24), the items laid out (0x9b9d0) and the pool added to the set's list (apsPtrVector_PushBack, through the
// argument's slot, where the game keeps the pool); 1 answered
uint32_t apsPoolSet_AddPool(uint32_t set, uint32_t item_size, uint32_t count) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t total = item_size * count;
    if (int32_t(total) <= 0) return 0;
    Depth d(16);  // push ebx, ebp, edi, esi
    const uint32_t header = (item_size * 8 + 0xA3) & 0xFFFFFF80u;
    const uint32_t pool = FxAlloc(((total + 0x7F) & 0xFFFFFF80u) + header, 0x10);
    if (pool == 0) return 0;
    at<uint32_t>(pool, 0x10) = 0xFFFFFFFFu;
    at<uint16_t>(pool, 0x20) = 0xFFFF;
    at<uint32_t>(pool, 0x1C) = pool + 0x24;
    at<uint32_t>(pool, 0) = 0;
    at<uint32_t>(pool, 4) = 0;
    at<uint32_t>(pool, 8) = 0;
    at<uint32_t>(pool, 0x0C) = 0x7FFFFFFF;
    at<uint32_t>(pool, 0x14) = 0;
    at<uint32_t>(pool, 0x18) = 0;
    kernel::W32(entry + 4, pool);
    CallRegs(0x0009B9D0, {{kEcx, pool}, {kEdx, count}, {kEax, pool}}, {item_size, count, pool + header});
    CallRegs(0x0009F570, {{kEcx, set}, {kEax, entry + 4}}, {entry + 4});
    return 1;
}

// cdecl: the matrix, the point, the template and its owner
DECOMP_FUNC(000956E0) {
    ctx.eax = decomp::apsEffect_Spawn(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the group in ecx; the capacity, the renderer, the layout and the sorted flag (ret 0x10)
DECOMP_FUNC(00097A10) {
    ctx.eax = decomp::apsGroup_Create(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                      decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// the action in ecx; the first and end particles, the pool, two unused, the time step (ret 0x18)
DECOMP_FUNC(000A1730) {
    decomp::apsActionSpawnTimed_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                      decomp::ArgF(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// the description in ecx; the manager, the id's out and the falloff (ret 0xc)
DECOMP_FUNC(0029B1F0) {
    ctx.eax = decomp::ShakeRumble_Start(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::ArgF(ctx, 2));
    ctx.esp += 4 + 0x0C;
}

// the vector in ecx, the size (ret 4)
DECOMP_FUNC(0009C620) {
    ctx.eax = decomp::apsPtrVector_Resize(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool set in ecx; the item size and count (ret 8)
DECOMP_FUNC(0009BF50) {
    ctx.eax = decomp::apsPoolSet_AddPool(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// a thiscall function (the object in ecx)
uint32_t VCallThis(uint32_t object, uint32_t fn, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, fn, args);
}

// FX_UpdateEffect: an effect's components updated with the time (nothing while +0x50 bit 1 is set; the list pruned
// first by 0x296C90 when bit 0 is). A finished component (+0x18) has its entity's notify (+0x3c4) sent and cleared
// (Scr_Notify 0x2B75C0, the entity in esi) and is removed; a slot whose component was removed by the update itself
// is done again
void FX_UpdateEffect(uint32_t fx, uint32_t time) {
    if ((at<uint32_t>(fx, 0x50) >> 1) & 1) return;
    if (at<uint8_t>(fx, 0x50) & 1) CallReg(&X86Context::esi, fx, 0x00296C90, {});
    uint32_t count = at<uint32_t>(fx, 0);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t slot = fx + 4 + i * 4;
        VCall(kernel::R32(slot), 4, {time});
        if (int32_t(count) > at<int32_t>(fx, 0)) {
            i--, count--;
            continue;
        }
        const uint32_t component = kernel::R32(slot);
        if ((VCall(component, 0x18) & 0xFF) == 0) continue;
        const uint32_t entity = HandleEntity(at<uint32_t>(component, 0xC));
        if (entity != 0 && at<uint32_t>(entity, 0x3C4) != 0) {
            CallReg(&X86Context::esi, entity, 0x002B75C0, {at<uint32_t>(entity, 0x3C4)});
            at<uint32_t>(entity, 0x3C4) = 0;
            at<uint32_t>(entity, 0x3C8) = 0;
        }
        RemoveComponent(fx, i);
        i--, count--;
    }
}

// FX_FreeFinishedEffects: each effect marker of the list 0x988714 (count 0x98871C) still marked (+0xc) drawn as a
// sphere of radius 2 at its position (0x6F9F0, colour 1, 0x83EB58, 0, 1) and unmarked; the others freed and taken
// out of the list, which is closed up
void FX_FreeFinishedEffects() {
    const uint32_t list = title_global<uint32_t>(0x00988714);
    const uint32_t end = list + title_global<uint32_t>(0x0098871C) * 4;
    bool removed = false;
    for (uint32_t p = list; p != end; p += 4) {
        const uint32_t marker = kernel::R32(p);
        if (at<uint8_t>(marker, 0xC) != 0) {
            const float one = g(0x0083EB20);
            GuestArray<float, 8> vectors({at<float>(marker, 0), at<float>(marker, 4), at<float>(marker, 8),
                                          at<float>(marker, 0), one, g(0x0083EB58), 0.0f, one});
            Call(0x0006F9F0, {0x40000000, vectors.addr(), title_global<uint32_t>(0x0095F6EC),
                              title_global<uint32_t>(0x008DB380), vectors.addr() + 16});
            at<uint8_t>(marker, 0xC) = 0;
        } else {
            kernel::W32(p, 0);
            Call(0x000428D0, {marker});
            removed = true;
        }
    }
    if (!removed) return;
    // std::remove of the empty slots, then the count cut to the slots kept
    const uint32_t first = title_global<uint32_t>(0x00988714);
    const uint32_t last = first + title_global<uint32_t>(0x0098871C) * 4;
    uint32_t out = first;
    for (uint32_t p = first; p != last; p += 4) {
        const uint32_t v = kernel::R32(p);
        if (v == 0) continue;
        if (out != p) kernel::W32(out, v);
        out += 4;
    }
    title_global<uint32_t>(0x0098871C) -= (last - out) / 4;
}

// the library allocator's free (0x8BB760 vtable +8) of an array's block, the allocation tag 0x909948 set to 1 and
// 0x8BB764 to -1 for the call; the array's data and its two 16-bit counts cleared
void FreeArray(uint32_t array) {
    const uint32_t saved_764 = title_global<uint32_t>(0x008BB764), saved_tag = title_global<uint32_t>(0x00909948);
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    title_global<uint32_t>(0x008BB764) = 0xFFFFFFFF;
    title_global<uint32_t>(0x00909948) = 1;
    VCall(allocator, 8, {at<uint32_t>(array, 0)});
    title_global<uint32_t>(0x00909948) = saved_tag;
    title_global<uint32_t>(0x008BB764) = saved_764;
    at<uint32_t>(array, 0) = 0;
    at<uint16_t>(array, 4) = 0;
    at<uint16_t>(array, 6) = 0;
}

// FxSystem_Destroy: each emitter of the system's list (+0x54, count +0x5a) released to the emitter pool 0x909F60
// (0x9F350, with the system's +0x4e bit 2), the two arrays (+0x5c, +0x54) freed, the owner's (+0x48) count +0xb0
// taken down (the inlined destructors then find both arrays already freed)
void FxSystem_Destroy(uint32_t system) {
    const uint32_t pool = title_global<uint32_t>(0x00909F60);
    const uint32_t first = at<uint32_t>(system, 0x54);
    const uint32_t end = first + uint32_t(int32_t(at<int16_t>(system, 0x5A))) * 4;
    const uint32_t flag = at<uint8_t>(system, 0x4E) & 4;
    for (uint32_t p = first; p != end; p += 4) {
        const uint32_t emitter = kernel::R32(p);
        if (emitter != 0) CallReg(&X86Context::ecx, pool, 0x0009F350, {emitter, flag});
    }
    if (at<uint32_t>(system, 0x5C) != 0) FreeArray(system + 0x5C);
    if (at<uint32_t>(system, 0x54) != 0) FreeArray(system + 0x54);
    const uint32_t owner = at<uint32_t>(system, 0x48);
    if (owner != 0) at<uint32_t>(owner, 0xB0)--;
}

// FxSoundComponent_Create: a sound component made in place from the template 0x96D8E8 (vtable 0x837674): the
// alias, handle, owner, volumes and pitch ranges, an optional offset (0x96D8FC, flag 0x40), the flags 0x10 and 8 from
// the template, 4 always; its sound looked up by name (0xC5810); the handle's entity (entity 0 when the handle is
// stale, as the game reads it) given the component's id (+4) in +0x3c8 when it has a notify (+0x3c4) and no id yet;
// then a first update (0x29D7C0). eax the component
uint32_t FxSoundComponent_Create(uint32_t self) {
    const uint32_t t = 0x0096D8E8;  // the template
    at<uint32_t>(self, 0xC) = 0;
    at<uint16_t>(self, 0x2A) = 0;
    at<uint32_t>(self, 0x20) = title_global<uint32_t>(t + 0xC);
    at<uint32_t>(self, 8) = title_global<uint32_t>(t);
    at<uint32_t>(self, 0xC) = title_global<uint32_t>(t + 4);
    at<uint32_t>(self, 0x10) = title_global<uint32_t>(t + 8);
    at<uint32_t>(self, 0x14) = 0;
    at<uint32_t>(self, 0x24) = 0;
    at<uint16_t>(self, 0x28) = 0;
    at<uint32_t>(self, 4) = 0;
    at<uint32_t>(self, 0) = 0x00837674;
    at<uint32_t>(self, 0x64) = 0;
    for (uint32_t k = 0; k < 5; k++) at<uint32_t>(self, 0x40 + k * 4) = title_global<uint32_t>(t + 0x1C + k * 4);
    at<uint32_t>(self, 0x54) = title_global<uint32_t>(t + 0x18);
    at<uint16_t>(self, 0x5C) = 0;
    at<uint32_t>(self, 0x60) = title_global<uint32_t>(t + 0x44);
    const uint32_t offset = title_global<uint32_t>(t + 0x14);
    if (offset != 0) {
        at<uint8_t>(self, 0x2A) |= 0x40;
        for (uint32_t k = 0; k < 16; k += 4) at<uint32_t>(self, 0x30 + k) = at<uint32_t>(offset, k);
    }
    if (title_global<uint32_t>(t + 0x34) != 0) at<uint8_t>(self, 0x2A) |= 0x10;
    if (title_global<uint8_t>(t + 0x38) != 0) at<uint8_t>(self, 0x2A) |= 8;
    at<uint8_t>(self, 0x2A) |= 4;
    at<uint16_t>(self, 0x5E) = title_global<uint16_t>(t + 0x30);
    at<uint32_t>(self, 4) = title_global<uint32_t>(t + 0x3C);
    at<uint32_t>(self, 0x68) = Call(0x000C5810, {title_global<uint32_t>(t + 0x10)});
    const uint32_t handle = title_global<uint32_t>(t + 4);
    if (at<uint32_t>(HandleEntity(handle), 0x3C4) != 0 && at<uint32_t>(HandleEntity(handle), 0x3C8) == 0)
        at<uint32_t>(HandleEntity(handle), 0x3C8) = at<uint32_t>(self, 4);
    VCallThis(self, 0x0029D7C0, {0});
    return self;
}

// the component in esi; eax the component
DECOMP_FUNC(0029DF60) {
    ctx.eax = decomp::FxSoundComponent_Create(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the system in ecx
DECOMP_FUNC(00094AD0) {
    decomp::FxSystem_Destroy(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the list in edi; the table, prefix and name on the stack (ret 0xc)
DECOMP_FUNC(0029E1C0) {
    decomp::FX_CollectTriggers(ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}

// the effect in ebx, the time on the stack (ret 4)
DECOMP_FUNC(0029B8F0) {
    decomp::FX_UpdateEffect(ctx.ebx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// ret 0x10
DECOMP_FUNC(0029B680) {
    ctx.eax = decomp::FX_LimitSoundComponents(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                              int32_t(decomp::Arg(ctx, 3)));
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0023B420) {
    decomp::FX_FreeFinishedEffects();
    decomp::ReturnCdecl(ctx);
}

// Vec2DistanceSquared2 (0029A590): the 2D squared distance of eax and ecx in xmm0 (a second copy) (in: EAX, ECX)
void Vec2DistanceSquared2(X86Context& c) {
    LoadSS(c, 2, R32(c.eax + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);
    LoadSS(c, 1, R32(c.eax));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);
    c.xmm[0] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    return Ret(c);
}

// FX_SortEffects_r (lo, hi; cdecl): eax as the game leaves it
DECOMP_FUNC(00238390) {
    using decomp::Arg;
    ctx.eax = decomp::FX_SortEffects_r(int32_t(Arg(ctx, 0)), int32_t(Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

// FX_PlayBoltedEffect: an effect played at an origin (eax), or at an entity's bone: the bolt (the origin then three
// axes, zero) filled in by FX_GetBoltMatrix (0x2463c0: edi the bolt; entity, bone) when there is an entity, nothing
// played when that fails; then the effect spawned (FX_SpawnEffect 0x23c040) with a matrix of the three axes and the
// origin, each row's w its x, the entity, owner and bone, and whether there is a bone (the low byte of the word the
// game pushes, its upper bytes eax's). Returns the effect, or 0
uint32_t FX_PlayBoltedEffect(uint32_t origin, uint32_t effect, uint32_t entity, uint32_t owner, uint32_t bone) {
    GuestArray<uint32_t, 12> bolt({});
    const uint32_t b = bolt.addr();
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(b, i * 4) = at<uint32_t>(origin, i * 4);
    for (uint32_t i = 3; i < 12; i++) at<float>(b, i * 4) = 0.0f;
    uint32_t eax = origin;
    if (entity) {
        eax = CallReg(&X86Context::edi, b, 0x002463C0, {entity, bone});
        if ((eax & 0xFF) == 0) return 0;
    }
    GuestArray<uint32_t, 16> matrix({});
    const uint32_t m = matrix.addr();
    const uint32_t rows[4] = {3, 6, 9, 0};  // the axes, then the origin
    for (uint32_t r = 0; r < 4; r++) {
        for (uint32_t i = 0; i < 3; i++) at<uint32_t>(m, r * 16 + i * 4) = at<uint32_t>(b, (rows[r] + i) * 4);
        at<uint32_t>(m, r * 16 + 12) = at<uint32_t>(b, rows[r] * 4);
    }
    const uint32_t has_bone = (eax & ~0xFFu) | (bone != 0 ? 1u : 0u);
    return Call(0x0023C040, {effect, m, entity, owner, bone, has_bone});
}

// FX_PlayBoltedEffect (eax the origin; effect, entity, owner, bone; cdecl): eax the effect or 0
DECOMP_FUNC(00247190) {
    using decomp::Arg;
    ctx.eax = decomp::FX_PlayBoltedEffect(ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// FX_GetEntityTagOrigin (out, handle; stdcall): eax and xmm0 as the game leaves them
DECOMP_FUNC(002462B0) {
    using decomp::Arg;
    ctx.eax = decomp::FX_GetEntityTagOrigin(Arg(ctx, 0), Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}

// FxSoundComponent_Resume (thiscall: the component): when the sound of its handle (+0x64) is paused (status 3) it is
// resumed (0xc3ff0 of its id), and with a pause count (+0x60) the effects' pause dropped (0x32f650 of 0)
uint32_t FxSoundComponent_Resume(uint32_t component, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp = entry - 8;  // push esi, edi
    const uint32_t handle = at<uint32_t>(component, 0x64);
    if (int32_t(handle & 0xFFF) >= 0x200) {
        ctx.esp = entry;
        return handle & 0xFFF;
    }
    const uint32_t entry0 = HandleEntry(handle);
    if (entry0 == 0) {
        ctx.esp = entry;
        return (handle >> 12) == title_global<uint32_t>((handle & 0xFFF) * 8 + 0x00962864) ? 0 : handle & 0xFFF;
    }
    const uint32_t id = at<uint32_t>(entry0, 0);
    if (id == 0xFFFFFFFFu) {
        ctx.esp = entry;
        return handle & 0xFFF;
    }
    eax = Call(kSoundStatus, {id});
    eax = (eax & ~0xFFu) | (eax == 3 ? 1u : 0u);
    if (eax & 0xFF) {
        const uint32_t again = HandleEntry(at<uint32_t>(component, 0x64));
        const uint32_t id2 = at<uint32_t>(again, 0);
        eax = at<uint32_t>(component, 0x64) & 0xFFF;
        if (id2 != 0xFFFFFFFFu) eax = Call(0x000C3FF0, {id2});
        eax = at<uint32_t>(component, 0x60);
        if (eax != 0) eax = CallRegs(0x0032F650, {{kEax, eax}}, {0});  // it sets only al on its early way out
    }
    ctx.esp = entry;
    return eax;
}

// thiscall: the component in ecx
DECOMP_FUNC(0029ED60) {
    ctx.eax = decomp::FxSoundComponent_Resume(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a3_r14(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r14(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// FX_ResetParticleSystemThunk1 (00234B10): a jump to FX_ResetParticleSystem
void FX_ResetParticleSystemThunk1(X86Context& c) {
    return Jump(c, 0x00094170);
}

// FX_FreeEffectListThunk (0023C2D0): a jump to FX_FreeEffectList
void FX_FreeEffectListThunk(X86Context& c) {
    return Jump(c, 0x0023B7B0);
}

// FX_Restart (0023C2E0): the effect pool set up again, the effects cleared, the particle system reset and the effect
// lights freed
void FX_Restart(X86Context& c) {
    CallAt(c, 0x0023B800, 0x0023C2E5);
    CallAt(c, 0x0023B6D0, 0x0023C2EA);
    CallAt(c, 0x00094170, 0x0023C2EF);
    return Jump(c, 0x00236AA0);
}

DECOMP_FUNC(00234B10) { decomp::FX_ResetParticleSystemThunk1(ctx); }

DECOMP_FUNC(0023C2D0) { decomp::FX_FreeEffectListThunk(ctx); }

DECOMP_FUNC(0023C2E0) { decomp::FX_Restart(ctx); }
