// The effects system: effect definitions and systems, their emitters and particle pools, random numbers and the
// effects the game plays.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

// the game's stack depth for the life of the scope (its pushes, or a call's return address)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};

}  // namespace

// a system (ecx) told to stop: flag 1 of +0x4c
void FxSystem_Stop(uint32_t system) { at<uint32_t>(system, 0x4C) |= 1; }

// the effects' random number index (0x90993c) back to 0, or to the saved one (0x909f04)
void FxRandom_Reset() { title_global<uint32_t>(0x0090993C) = 0; }
void FxRandom_Restore() { title_global<uint32_t>(0x0090993C) = title_global<uint32_t>(0x00909F04); }

// a parameter block (ecx): value index of its array (+4) set
void FxParamBlock_Set(uint32_t block, uint32_t index, uint32_t value_bits) {
    at<uint32_t>(at<uint32_t>(block, 4) + index * 4, 0) = value_bits;
}

// an effect definition (ecx): the value (+8) of element `element` of its elements (+0x50, 0x3c bytes each)
void FxEffectDef_SetElementValue(uint32_t definition, uint32_t element, uint32_t value_bits) {
    at<uint32_t>(at<uint32_t>(definition, 0x50), element * 0x3C + 8) = value_bits;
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

// whether the particle pool (0x909f64) has room for `count` more: its capacity (+8) less its use (+0xc)
uint32_t apsPool_HasRoom(int32_t count) {
    const uint32_t pool = title_global<uint32_t>(0x00909F64);
    return Wrap(at<uint32_t>(pool, 8) - at<uint32_t>(pool, 0xC)) >= count ? 1 : 0;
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

// a source action (ecx): the particles to spawn this step, its rate (+4 → +8) times the time added to the fraction
// carried in the particle data (+0x80); xmm0 left with the new fraction and xmm1 with the count as a float
uint32_t apsActionSource_Count(uint32_t action, uint32_t data, float time) {
    X86Context& ctx = *t_ctx;
    float x = at<float>(at<uint32_t>(action, 4), 8);
    x = x * time;
    x = x + at<float>(data, 0x80);
    const int32_t n = sse_cvtt(x);
    const float whole = float(n);
    x = x - whole;
    at<float>(data, 0x80) = x;
    ctx.xmm[0].f[0] = x;
    ctx.xmm[1].f[0] = whole;
    return uint32_t(n);
}

// a burst action (ecx): its count (+4 → +8) once, the data's +0x80 then set to 0x83eb34; none when that is below 0
uint32_t apsActionBurst_Count(uint32_t action, uint32_t data) {
    X86Context& ctx = *t_ctx;
    if (0.0f > at<float>(data, 0x80)) {
        ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        return 0;
    }
    const float v = g(0x0083EB34);
    ctx.xmm[0].f[0] = v;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<float>(data, 0x80) = v;
    return uint32_t(sse_cvtt(at<float>(at<uint32_t>(action, 4), 8)));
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

// an effect instance (eax) set up for an owner (ecx), with the next serial number (0x95f5b8, never 0 in it)
void FxInstance_Init(uint32_t instance, uint32_t owner) {
    at<uint32_t>(instance, 0x44) = owner;
    const uint32_t serial = title_global<uint32_t>(0x0095F5B8) + 1;
    at<uint32_t>(instance, 0x4C) = serial;
    title_global<uint32_t>(0x0095F5B8) = serial;
    at<uint32_t>(instance, 0) = 0;
    at<uint32_t>(instance, 0x48) = 0;
    at<uint32_t>(instance, 0x50) = 0;
    at<uint32_t>(instance, 0x50) = 2;
    if (at<uint32_t>(instance, 0x4C) == 0) at<uint32_t>(instance, 0x4C) = 1;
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

// a linear scale action (ecx: its rate +4 → +8): the float at byte `offset` of each particle from `begin` to `end`
// (the stride the data's +0x88) raised by rate times the time; eax and ecx left at the end, xmm0 the step
void LinearScale(uint32_t action, uint32_t begin, uint32_t end, uint32_t data, float time, uint32_t offset_at) {
    X86Context& ctx = *t_ctx;
    float step = at<float>(at<uint32_t>(action, 4), 8);
    step = step * time;
    ctx.xmm[0].f[0] = step;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    const uint32_t offset = at<uint8_t>(data, offset_at);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    const uint32_t stop = offset + end;
    uint32_t p = begin + offset;
    for (; p != stop; p += stride) {
        float v = at<float>(p, 0);
        v = v + step;
        at<float>(p, 0) = v;
        ctx.xmm[1].f[0] = v;
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    }
    ctx.eax = p;
    ctx.ecx = stop;
    ctx.edx = stride;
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

// a component's (ecx) entity's origin (+0x140, four dwords) into out (eax); with no entity, from address 0x140
void FxComponent_GetEntityOrigin(uint32_t component, uint32_t out) {
    const uint32_t handle = at<uint32_t>(component, 0xC);
    const uint32_t slot = handle & 0xFFF;
    uint32_t entity = 0;
    if (slot < 0x540 && (handle >> 12) == title_global<uint32_t>(0x0097A96C + slot * 8))
        entity = title_global<uint32_t>(0x0097A968 + slot * 8);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(entity + 0x140, i);
    t_ctx->ecx = at<uint32_t>(entity + 0x140, 0xC);
    t_ctx->edx = out;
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

// a box's (ecx: mins, maxs as four lanes each) centre into out, through aligned locals as the game does
void FxBox_Center(uint32_t box, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t local = ((entry - 4) & ~15u) - 0x20;
    for (uint32_t i = 0; i < 0x20; i += 4) title_global<uint32_t>(local + i) = at<uint32_t>(box, i);
    const float half = g(0x0083EB24);
    for (uint32_t i = 0; i < 4; i++) {
        const float lo = title_global<float>(local + i * 4);
        float v = title_global<float>(local + 0x10 + i * 4);
        v = v + lo;
        v = v * half;
        at<float>(out, i * 4) = v;
        ctx.xmm[0].f[i] = v;
        ctx.xmm[1].f[i] = half;
    }
    ctx.eax = out;
    ctx.ecx = box + 0x10;
    ctx.edx = at<uint32_t>(box, 0x18);
}

// an exponential scale action (ecx: its rate +4 → +8): the float at byte `offset` of each particle from `begin` to
// `end` (the stride the data's +0x88) multiplied by e^(ln(rate) * time), taken as 1 + x + x*x/2 on the x87 stack as
// the game does; the factor is left in the data argument's slot
void ExpScale(uint32_t action, uint32_t begin, uint32_t end, uint32_t data, uint32_t data_slot, float time,
              uint32_t offset_at) {
    X86Context& ctx = *t_ctx;
    const double rate = double(at<float>(at<uint32_t>(action, 4), 8));
    const uint32_t offset = at<uint8_t>(data, offset_at);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    double x = 0.693147180559945309417 * std::log2(rate);  // fldln2, fyl2x
    x = X87(x * double(time));
    double f = X87(double(g(0x0083EB24)) * x);
    f = X87(f + double(g(0x0083EB20)));
    f = X87(f * x);
    f = X87(f + double(g(0x0083EB20)));
    title_global<float>(data_slot) = float(f);
    const uint32_t stop = offset + end;
    uint32_t p = begin + offset;
    ctx.eax = p;
    ctx.ecx = stop;
    ctx.edx = stride;
    if (p == stop) return;
    const float factor = title_global<float>(data_slot);
    ctx.xmm[0].f[0] = factor;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    for (; p != stop; p += stride) {
        float v = at<float>(p, 0);
        v = v * factor;
        at<float>(p, 0) = v;
        ctx.xmm[1].f[0] = v;
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    }
    ctx.eax = p;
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

// lahf after ucomiss with 0: SF 0, ZF, AF 0, PF, bit 1, CF
uint32_t LahfCompareZero(uint32_t eax, float v) {
    const bool unordered = v != v;
    const uint32_t zf = unordered || v == 0.0f, pf = unordered, cf = unordered || v < 0.0f;
    return (eax & 0xFFFF00FFu) | ((zf << 6 | pf << 2 | 2u | cf) << 8);
}

// a camera shake's (ecx) amplitudes set: the first (xmm0) into +0x18 and +0x28, the second (the stack) into +0x14 and
// +0x24, each only when it is not 0
void CameraShake_SetAmplitude(uint32_t shake, float a, float b) {
    X86Context& ctx = *t_ctx;
    if (!(a == 0.0f)) {
        at<float>(shake, 0x18) = a;
        at<float>(shake, 0x28) = a;
    }
    if (!(b == 0.0f)) {
        at<float>(shake, 0x14) = b;
        at<float>(shake, 0x24) = b;
    }
    ctx.eax = LahfCompareZero(ctx.eax, b);
    ctx.xmm[0].f[0] = b;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].u[0] = ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
}

// a command's placement (eax) set to the identity quaternion (0x82e290) twice and no owner (-1)
void FXCmd_InitPlacement(uint32_t placement) {
    for (uint32_t i = 0; i < 16; i += 4) {
        at<uint32_t>(placement, i) = title_global<uint32_t>(0x0082E290 + i);
        at<uint32_t>(placement, 0x10 + i) = title_global<uint32_t>(0x0082E290 + i);
    }
    at<uint32_t>(placement, 0x20) = 0xFFFFFFFF;
    t_ctx->ecx = placement + 0x10;
    t_ctx->edx = title_global<uint32_t>(0x0082E29C);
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

// a free camera-shake slot of a set (edx): the first of its five 0x40-byte slots (from +0xc) whose in-use flag
// (+0x3c) is clear, zeroed and marked in use; 0 when none is free
uint32_t CameraShake_AllocSlot(uint32_t set) {
    StackDepth push_edi(4);
    X86Context& ctx = *t_ctx;
    uint32_t i = 0;
    for (; i < 5; i++)
        if (at<uint32_t>(set, 0x48 + i * 0x40) == 0) break;
    if (i == 5) {
        ctx.ecx = set + 0x48 + 5 * 0x40;
        return 0;
    }
    const uint32_t slot = Wrap(i * 0x40 + set + 0xC);
    ctx.edx = slot;
    if (slot == 0) {
        ctx.ecx = set + 0x48 + i * 0x40;
        return 0;
    }
    for (uint32_t k = 0; k < 0x40; k += 4) at<uint32_t>(slot, k) = 0;
    at<uint32_t>(slot, 0) = 0;
    at<uint32_t>(slot, 0x3C) = 1;
    ctx.ecx = 0;
    return slot;
}

// an effect command record (ecx) constructed: counts and flags cleared, its placement (+0x1c0) set up, its name
// (+0x1fc, 0x11d5d0) emptied, its ids (+0x204, +0x208, +0x20e) none
uint32_t FXCmd_RecordCtor(uint32_t record) {
    StackDepth pushes(8);  // ebx, esi
    at<uint32_t>(record, 8) = 0;
    at<uint32_t>(record, 4) = 0;
    at<uint32_t>(record, 0) = 0;
    at<uint32_t>(record, 0x14) = 0;
    at<uint32_t>(record, 0x10) = 0;
    at<uint32_t>(record, 0xC) = 0;
    at<uint8_t>(record, 0x18) = 0;
    at<uint8_t>(record, 0xA8) = 0;
    at<uint8_t>(record, 0x134) = 0;
    FXCmd_InitPlacement(record + 0x1C0);
    at<uint32_t>(record, 0x1F0) = 0;
    CallRegs(0x0011D5D0, {{&X86Context::eax, record + 0x1C0}, {&X86Context::ecx, record + 0x1FC},
                          {&X86Context::ebx, 0}, {&X86Context::esi, record}},
             {0});
    at<uint16_t>(record, 0x20C) = 0;
    at<uint32_t>(record, 8) = 0;
    at<uint32_t>(record, 4) = 0;
    at<uint32_t>(record, 0) = 0;
    at<uint32_t>(record, 0x14) = 0;
    at<uint32_t>(record, 0x10) = 0;
    at<uint32_t>(record, 0xC) = 0;
    at<uint32_t>(record, 0x1F0) = 0;
    at<uint32_t>(record, 0x204) = 0xFFFFFFFF;
    at<uint16_t>(record, 0x20E) = 0xFFFF;
    at<uint32_t>(record, 0x208) = 0xFFFFFFFF;
    at<uint32_t>(record, 0x1F8) = 0;
    at<uint16_t>(record, 0x20C) = 0;
    at<uint32_t>(record, 0x200) = 0;
    return record;
}

// an effect command queue (esi) constructed: its counts cleared, its 64 records (from +0x920, 0x210 bytes each)
// constructed (0x23cf0) and its 32 pairs (from +0x8d2c) cleared
uint32_t FXCmdQueue_Ctor(uint32_t queue) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, ebp, edi
    at<uint32_t>(queue, 0) = 0;
    at<uint32_t>(queue, 0x804) = 0;
    at<uint32_t>(queue, 0x910) = 0;
    for (uint32_t i = 0; i < 0x40; i++) {
        const uint32_t record = queue + 0x920 + i * 0x210;
        CallRegs(0x00023CF0, {{&X86Context::ecx, record}, {&X86Context::edi, record}, {&X86Context::ebx, 0x40 - i},
                              {&X86Context::ebp, 0}},
                 {});
    }
    at<uint32_t>(queue, 0x8D20) = 0;
    at<uint32_t>(queue, 0x8D28) = 0;
    for (uint32_t i = 0; i < 0x20; i++) {
        at<uint32_t>(queue, 0x8D2C + i * 8) = 0;
        at<uint32_t>(queue, 0x8D30 + i * 8) = 0;
    }
    at<uint32_t>(queue, 0x8D24) = 0;
    ctx.ecx = 0;
    return queue;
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

// an angular drag action (ecx: its rate +4 → +8): the float at byte +0x99 of each particle from `begin` to `end`
// (the stride the data's +0x88) scaled by a cubic in minus rate times the time (0x7c90b8, 0x83eb24, 0x83eb20);
// eax and ecx left at the end, xmm0 the factor
void apsActionAngularDrag_Apply(uint32_t action, uint32_t begin, uint32_t end, uint32_t data, float time) {
    X86Context& ctx = *t_ctx;
    float x = at<float>(at<uint32_t>(action, 4), 8);
    x = x * time;
    const uint32_t offset = at<uint8_t>(data, 0x99);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    const float one = g(0x0083EB20);
    float m = 0.0f;
    m = m - x;
    float f = m * g(0x007C90B8);
    f = f + g(0x0083EB24);
    f = f * m;
    const uint32_t stop = offset + end;
    uint32_t p = begin + offset;
    f = f + one;
    f = f * m;
    f = f + one;
    ctx.xmm[0].f[0] = f;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].f[0] = m;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].f[0] = one;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    for (; p != stop; p += stride) {
        float v = at<float>(p, 0);
        v = v * f;
        at<float>(p, 0) = v;
        ctx.xmm[1].f[0] = v;
    }
    ctx.eax = p;
    ctx.ecx = stop;
    ctx.edx = stride;
}

// a position move action: the position (+0, three floats) of each particle from `begin` to `end` (the stride the
// data's +0x88) moved by its velocity (byte +0x97) times the time, four lanes at once with the fourth kept
void apsActionPositionMove_Apply(uint32_t begin, uint32_t end, uint32_t data, float time) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = (entry - 4) & ~15u;
    kernel::W32(entry - 4, ctx.ebp);
    kernel::W32(frame - 0x10, ctx.esi);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    uint32_t v = at<uint8_t>(data, 0x97) + begin;
    ctx.edx = stride;
    ctx.ecx = v;
    ctx.eax = begin;
    if (begin == end) return;
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x1 = ctx.xmm[1];
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].f[i] = time;
    uint32_t p = begin;
    for (; p != end; p += stride, v += stride) {
        for (uint32_t i = 0; i < 4; i++) {
            float a = at<float>(v, i * 4);
            a = a * time;
            x1.f[i] = a;
        }
        for (uint32_t i = 0; i < 4; i++) {
            float b = at<float>(p, i * 4);
            b = b + x1.f[i];
            x0.f[i] = b;
        }
        x1.f[0] = at<float>(p, 0xC);
        x1.u[1] = x1.u[2] = x1.u[3] = 0;
        for (uint32_t i = 0; i < 4; i++) at<float>(p, i * 4) = x0.f[i];
        at<float>(p, 0xC) = x1.f[0];
    }
    ctx.eax = p;
    ctx.ecx = v;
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

// an emitter's (ecx) origin set: the new one (16 bytes) at +0x40, the old one moved to +0x50, or the new one there
// too when +0x50 still holds the unset marker 0x7c5330 (its first three lanes equal)
uint32_t FxEmitter_SetOrigin(uint32_t emitter, uint32_t origin) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = (entry - 4) & ~15u;
    kernel::W32(entry - 4, ctx.ebp);
    kernel::W32(frame - 0x10, ctx.esi);
    X86Xmm& x0 = ctx.xmm[0];
    X86Xmm& x1 = ctx.xmm[1];
    uint32_t mask = 0;
    for (uint32_t i = 0; i < 4; i++) {
        x0.u[i] = title_global<uint32_t>(0x007C5330 + i * 4);
        const bool equal = at<float>(emitter, 0x50 + i * 4) == x0.f[i];
        x1.u[i] = equal ? 0xFFFFFFFFu : 0;
        if (equal) mask |= 1u << i;
    }
    const uint32_t from = (mask & 7) == 7 ? origin : emitter + 0x40;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(emitter, 0x50 + i) = at<uint32_t>(from, i);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(emitter, 0x40 + i) = at<uint32_t>(origin, i);
    ctx.ecx = emitter + 0x40;
    ctx.edx = at<uint32_t>(origin, 8);
    return at<uint32_t>(origin, 0xC);
}

// a memory pool's (ecx) slot `index`: its address (the pool's base +0x18 plus index times the slot size +0x14)
// when the slot's state (byte +7 of its 8-byte entry in the table +0x1c) is 1 (in use), else 0
uint32_t FxPool_SlotAddress(uint32_t pool, uint32_t index) {
    t_ctx->edx = index;
    if (at<uint8_t>(at<uint32_t>(pool, 0x1C) + index * 8, 7) != 1) return 0;
    return Wrap(at<uint32_t>(pool, 0x14) * index + at<uint32_t>(pool, 0x18));
}

// a memory pool (ecx) set up empty with a slot table (the argument); its free list (+0x20) and +0x10 none
void FxPool_Init(uint32_t pool, uint32_t table) {
    at<uint32_t>(pool, 0) = 0;
    at<uint32_t>(pool, 4) = 0;
    at<uint32_t>(pool, 8) = 0;
    at<uint32_t>(pool, 0x14) = 0;
    at<uint32_t>(pool, 0x18) = 0;
    at<uint32_t>(pool, 0xC) = 0x7FFFFFFF;
    at<uint32_t>(pool, 0x10) = 0xFFFFFFFF;
    at<uint32_t>(pool, 0x1C) = table;
    at<uint16_t>(pool, 0x20) = 0xFFFF;
    t_ctx->ecx = table;
    t_ctx->edx = 0xFFFFFFFF;
}

// a parameter list (eax) emptied: its values (+8, count +4) and its 18 fields from +0x208 cleared
void ParamList_Clear(uint32_t list) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    uint32_t i = 0;
    ctx.edx = at<uint32_t>(list, 4);
    if (at<uint32_t>(list, 4) != 0) {
        StackDepth push_edi(4);
        do {
            at<uint32_t>(list, 8 + i * 4) = 0;
            i++;
        } while (i < at<uint32_t>(list, 4));
        ctx.edx = list + 8 + i * 4;
    }
    ctx.ecx = i;
    at<uint32_t>(list, 4) = 0;
    for (uint32_t k = 0x208; k <= 0x24C; k += 4) at<uint32_t>(list, k) = 0;
}

// a parameter list (eax) set up empty (its table 0x8376c0)
void ParamList_Init(uint32_t list) {
    at<uint32_t>(list, 0) = 0x008376C0;
    at<uint32_t>(list, 4) = 0;
    for (uint32_t k = 0x208; k <= 0x24C; k += 4) at<uint32_t>(list, k) = 0;
    t_ctx->ecx = 0;
}

// a parameter set (ecx) destroyed: its table 0x8376b8, +0x45c and +0x258 cleared, its list (+8) emptied, given
// back its own table (0x8376c0) and emptied again; eax the list
uint32_t ParamSet_Destruct(uint32_t set) {
    const uint32_t list = set + 8;
    {
        StackDepth pushes(8);  // esi, edi
        at<uint32_t>(set, 0) = 0x008376B8;
        at<uint32_t>(set, 0x45C) = 0;
        {
            StackDepth call(4);
            ParamList_Clear(list);
        }
        at<uint8_t>(set, 0x258) = 0;
        at<uint32_t>(list, 0) = 0x008376C0;
    }
    ParamList_Clear(list);
    return list;
}

// a sound handle (at eax: index in the low 12 bits, serial above) resolved in the sound table (0x962860, 0x200
// entries of the sound and its serial); 0 when stale
uint32_t SoundHandle_Resolve(uint32_t at_handle) {
    X86Context& ctx = *t_ctx;
    const uint32_t handle = at<uint32_t>(at_handle, 0);
    const uint32_t index = handle & 0xFFF;
    ctx.ecx = index;
    ctx.edx = handle;
    if (int32_t(index) >= 0x200) return 0;
    ctx.edx = handle >> 12;
    if (handle >> 12 != title_global<uint32_t>(0x00962864 + index * 8)) return 0;
    return title_global<uint32_t>(0x00962860 + index * 8);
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

// a system definition's (ecx) emitter by its 32-byte key: the index of the first of its emitters (+0x58, 0x2c
// bytes each, count word +0x5e) whose first eight words match, else -1
uint32_t FxSystemDef_FindEmitterByHash(uint32_t definition, uint32_t key) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const int32_t count = at<int16_t>(definition, 0x5E);
    uint32_t entry = at<uint32_t>(definition, 0x58);
    for (int32_t i = 0; i < count; i++, entry += 0x2C) {
        uint32_t k = 0;
        while (k < 8 && at<uint32_t>(entry, k * 4) == at<uint32_t>(key, k * 4)) k++;
        ctx.ecx = k;
        ctx.edx = entry + k * 4;
        if (k == 8) return uint32_t(i);
    }
    return 0xFFFFFFFF;
}

// a parameter choice (edi: its values +0, its parameter list +4) for the parameter named by the word in bx: the
// list's entry (+0x20, count word +0x1e) with that name, and the value the choice picks in it (+8 of the entry,
// the choice's word for it); 0 when the name or the choice is missing
uint32_t ParamChoice_GetValue(uint32_t choice, uint16_t name) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // ebp, esi
    const uint32_t list = at<uint32_t>(choice, 4);
    const uint32_t count = at<uint16_t>(list, 0x1E);
    ctx.ecx = count;
    uint32_t i = 0;
    bool found = false;
    if (count != 0) {
        const uint32_t names = at<uint32_t>(list, 0x20);
        for (; i < count; i++) {
            ctx.edx = names + i * 4;
            if (at<uint16_t>(at<uint32_t>(names, i * 4), 0) == name) {
                found = true;
                break;
            }
        }
    }
    const int32_t index = found ? int32_t(int16_t(i)) : -1;
    if (index == -1) return 0;
    const int32_t pick = at<int16_t>(at<uint32_t>(choice, 0) + uint32_t(index) * 2, 0);
    ctx.ecx = uint32_t(pick);
    if (pick == -1) return 0;
    const uint32_t entry = at<uint32_t>(at<uint32_t>(list, 0x20), (uint32_t(index) & 0xFFFF) * 4);
    ctx.edx = entry;
    ctx.ecx = at<uint32_t>(entry, 8);
    return Wrap(ctx.ecx + (uint32_t(pick) & 0xFFFF) * 4);
}

// a spawn command (ebx) copied from another: its body and placement word for word, its name (+0x1fc) through the
// script string copy (0x11d600), then its ids
uint32_t FxSpawnCmd_Copy(uint32_t to, uint32_t from) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebp, esi, edi
    for (uint32_t i = 0; i < 0x6F * 4; i += 4) at<uint32_t>(to, i) = at<uint32_t>(from, i);
    for (uint32_t i = 0; i < 0xC * 4; i += 4) at<uint32_t>(to, 0x1C0 + i) = at<uint32_t>(from, 0x1C0 + i);
    at<uint32_t>(to, 0x1F0) = at<uint32_t>(from, 0x1F0);
    at<uint32_t>(to, 0x1F4) = at<uint32_t>(from, 0x1F4);
    at<uint32_t>(to, 0x1F8) = at<uint32_t>(from, 0x1F8);
    CallRegs(0x0011D600, {{&X86Context::eax, from + 0x1FC}, {&X86Context::ecx, to + 0x1FC},
                          {&X86Context::edx, at<uint32_t>(from, 0x1F8)}, {&X86Context::esi, from + 0x1F0},
                          {&X86Context::edi, to + 0x1F0}, {&X86Context::ebp, from}},
             {from + 0x1FC});
    at<uint32_t>(to, 0x200) = at<uint32_t>(from, 0x200);
    at<uint32_t>(to, 0x204) = at<uint32_t>(from, 0x204);
    at<uint32_t>(to, 0x208) = at<uint32_t>(from, 0x208);
    at<uint16_t>(to, 0x20C) = at<uint16_t>(from, 0x20C);
    at<uint16_t>(to, 0x20E) = at<uint16_t>(from, 0x20E);
    ctx.ecx = (at<uint32_t>(from, 0x200) & 0xFFFF0000u) | at<uint16_t>(from, 0x20C);
    ctx.edx = (at<uint32_t>(from, 0x204) & 0xFFFF0000u) | at<uint16_t>(from, 0x20E);
    return to;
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

// whether a system (ecx) is finished: when stopping (flag 1 of +0x4c), once its emitters (+0x54, count word +0x5a)
// hold no particles (+0xc0); then (or when not stopping) once its time (+0x44) has reached every element's start
// (+8 of each 0x3c-byte element of its definition +0x48: +0x50, count word +0x56)
uint32_t FxSystem_IsFinished(uint32_t system) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    if (at<uint8_t>(system, 0x4C) & 1) {
        const uint32_t begin = at<uint32_t>(system, 0x54);
        const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(system, 0x5A))) * 4;
        ctx.edx = uint32_t(int32_t(at<int16_t>(system, 0x5A)));
        if (begin == end) return 1;
        uint32_t particles = 0;
        for (uint32_t p = begin; p != end; p += 4) {
            ctx.edx = at<uint32_t>(p, 0);
            if (ctx.edx != 0) particles = Wrap(particles + at<uint32_t>(ctx.edx, 0xC0));
        }
        if (particles == 0) return 1;
    }
    const uint32_t definition = at<uint32_t>(system, 0x48);
    ctx.edx = definition;
    const int32_t count = at<int16_t>(definition, 0x56);
    if (count <= 0) return 1;
    uint32_t element = at<uint32_t>(definition, 0x50) + 8;
    const float time = at<float>(system, 0x44);
    for (int32_t i = 0; i < count; i++, element += 0x3C) {
        ctx.edx = element;
        const float start = at<float>(element, 0);
        ctx.xmm[0].f[0] = start;
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        if (start > time) return 0;
    }
    return 1;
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

// a view (ecx) reset: three rows of 0x7c4c00, 0x7c4c10 and 0x7c4bf0 scaled by 0x7c4bd0, then 0 and 0x83eb20
uint32_t FxView_Reset(uint32_t view) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t local = ((entry - 4) & ~15u) - 0x10;
    const float scale = g(0x007C4BD0);
    const uint32_t rows[3] = {0x007C4C00, 0x007C4C10, 0x007C4BF0};
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t i = 0; i < 4; i++) {
            float v = g(rows[r] + i * 4);
            v = v * scale;
            at<float>(view, r * 0x10 + i * 4) = v;
            if (r != 0) at<float>(local, i * 4) = v;
        }
    at<float>(view, 0x30) = 0.0f;
    const float one = g(0x0083EB20);
    at<float>(view, 0x34) = one;
    ctx.edx = at<uint32_t>(view, 0x2C);
    ctx.xmm[0].f[0] = one;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].f[i] = scale;
    return view + 0x20;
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

// the size of a box (ecx: min +0, max +0x10): half the length of max minus min (rsqrt as 1 / sqrt, refined once by
// 0x7c4df0 and 0x7c4e00; the squared length itself when it equals 0x7c4e10), returned on the x87 stack
void FxBox_Radius(uint32_t box) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t frame = (entry - 4) & ~15u;
    X86Xmm sq, r, x2;
    for (uint32_t i = 0; i < 4; i++) {
        float d = at<float>(box, 0x10 + i * 4);
        d = d - at<float>(box, i * 4);
        d = d * d;
        sq.f[i] = d;
    }
    for (uint32_t i = 0; i < 4; i++) x2.f[i] = sq.f[1];
    float len = sq.f[0];
    len = len + sq.f[1];
    len = len + sq.f[2];
    sq.f[0] = len;
    for (uint32_t i = 0; i < 4; i++) at<float>(frame - 0x20, i * 4) = sq.f[i];
    if (len == g(0x007C4E10) || len != len) {
        r = sq;
        ctx.eax = sq.u[3];
        ctx.ecx = sq.u[1];
        ctx.edx = sq.u[2];
    } else {
        float y = std::sqrt(len);
        y = 1.0f / y;
        float x0 = len * y;
        float x3 = x0 * y;
        float x1 = g(0x007C4DF0);
        x1 = x1 - x3;
        x1 = x1 * x0;
        for (uint32_t i = 1; i < 4; i++) r.u[i] = title_global<uint32_t>(0x007C4DF0 + i * 4);
        float v = x1 * g(0x007C4E00);
        r.f[0] = v;
        for (uint32_t i = 0; i < 4; i++) x2.u[i] = title_global<uint32_t>(0x007C4E00 + i * 4);
    }
    const float half = g(0x0083EB24);
    for (uint32_t i = 0; i < 4; i++) {
        float v = r.f[i];
        v = v * half;
        r.f[i] = v;
        at<float>(frame - 0x10, i * 4) = v;
        ctx.xmm[1].f[i] = half;
    }
    ctx.xmm[0] = r;
    ctx.xmm[2] = x2;
    x87_push(ctx, double(r.f[0]));
}

// a vector drag action (ecx: its rate +4 → +8): the three floats at byte `offset_at` of each particle from `begin`
// to `end` (the stride the data's +0x88) scaled by the same cubic as the angular drag, four lanes at once through a
// local with three kept
void VectorDrag(uint32_t action, uint32_t begin, uint32_t end, uint32_t data, float time, uint32_t offset_at) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t frame = (entry - 4) & ~15u;
    kernel::W32(frame - 0x1C, ctx.esi);
    kernel::W32(frame - 0x20, ctx.edi);
    float x = at<float>(at<uint32_t>(action, 4), 8);
    x = x * time;
    const uint32_t offset = at<uint8_t>(data, offset_at);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    const float one = g(0x0083EB20);
    float m = 0.0f;
    m = m - x;
    float f = m * g(0x007C90B8);
    f = f + g(0x0083EB24);
    f = f * m;
    const uint32_t stop = offset + end;
    uint32_t p = begin + offset;
    f = f + one;
    f = f * m;
    f = f + one;
    ctx.edx = stride;
    ctx.ecx = stop;
    X86Xmm& x0 = ctx.xmm[0];
    x0.f[0] = f;
    x0.u[1] = x0.u[2] = x0.u[3] = 0;
    ctx.xmm[1].f[0] = m;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].f[0] = one;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    if (p != stop) {
        ctx.xmm[1].u[0] = at<uint32_t>(frame - 4, 0);
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].f[i] = f;
        for (; p != stop; p += stride) {
            for (uint32_t i = 0; i < 4; i++) {
                float v = at<float>(p, i * 4);
                v = v * f;
                x0.f[i] = v;
                at<float>(frame - 0x10, i * 4) = v;
            }
            for (uint32_t i = 0; i < 3; i++) at<float>(p, i * 4) = x0.f[i];
        }
    }
    ctx.eax = p;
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

// a component's (edx) position into `out` (eax, 16 bytes): its parent's (+0x14) origin (+0x30), else its entity's
// (handle +0xc in the entity table 0x97a968) origin (+0x140) with x again in the fourth lane
uint32_t FxComponent_GetPosition(uint32_t component, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t frame = (entry - 4) & ~15u;
    kernel::W32(frame - 0x1C, ctx.esi);
    kernel::W32(frame - 0x20, ctx.edi);
    const uint32_t parent = at<uint32_t>(component, 0x14);
    if (parent != 0) {
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = at<uint32_t>(parent, 0x30 + i);
        ctx.ecx = at<uint32_t>(parent, 0x3C);
        ctx.edx = out;
        return out;
    }
    const uint32_t handle = at<uint32_t>(component, 0xC);
    const uint32_t slot = handle & 0xFFF;
    ctx.ecx = slot;
    ctx.edx = handle;
    uint32_t entity = 0;
    if (int32_t(slot) < 0x540) {
        ctx.edx = handle >> 12;
        if (handle >> 12 == title_global<uint32_t>(0x0097A96C + slot * 8))
            entity = title_global<uint32_t>(0x0097A968 + slot * 8);
    }
    const uint32_t x = at<uint32_t>(entity, 0x140), y = at<uint32_t>(entity, 0x144), z = at<uint32_t>(entity, 0x148);
    const uint32_t v[4] = {x, y, z, x};
    for (uint32_t i = 0; i < 4; i++) {
        at<uint32_t>(frame - 0x10, i * 4) = v[i];
        ctx.xmm[0].u[i] = v[i];
        at<uint32_t>(out, i * 4) = v[i];
    }
    ctx.xmm[1].u[0] = y;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].u[0] = z;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    return out;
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

// a system's (ecx) sort key (+0x50): the nearest of its emitters' depths (+0xb8, from 0x7c5004) truncated and held
// to 0..0xffffff in the low bits, its definition's priority (+0x68, made positive) in the top seven, and bit 24 set
// unless the system has flag 2 of +0x4e
uint32_t FxSystem_UpdateSortKey(uint32_t system) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    const uint32_t begin = at<uint32_t>(system, 0x54);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(system, 0x5A))) * 4;
    float nearest = g(0x007C5004);
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t emitter = at<uint32_t>(p, 0);
        if (emitter == 0) continue;
        const float depth = at<float>(emitter, 0xB8);
        ctx.xmm[0].f[0] = depth;
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        if (nearest > depth) nearest = depth;
    }
    ctx.xmm[1].f[0] = nearest;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    int32_t v = sse_cvtt(nearest);
    if (v < 0) v = 0;
    else if (v >= 0xFFFFFF) v = 0xFFFFFF;
    const uint32_t key = (at<uint32_t>(system, 0x50) & 0xFF000000u) | (uint32_t(v) & 0xFFFFFF);
    at<uint32_t>(system, 0x50) = key;
    const int32_t priority = int32_t(at<uint32_t>(at<uint32_t>(system, 0x48), 0x68));
    const uint32_t sign = uint32_t(priority >> 31);
    const uint32_t magnitude = Wrap((uint32_t(priority) ^ sign) - sign);
    const uint32_t flag = ~(uint32_t(int32_t(at<int16_t>(system, 0x4E))) << 23) & 0x1000000u;
    const uint32_t r = (((magnitude << 25) | (key & 0xFFFFFF)) & 0xFEFFFFFFu) | flag;
    at<uint32_t>(system, 0x50) = r;
    ctx.edx = flag;
    return r;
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

// lahf after ucomiss a, b: SF 0, ZF, AF 0, PF, bit 1, CF
uint32_t LahfCompare(uint32_t eax, float a, float b) {
    const bool unordered = a != a || b != b;
    const uint32_t zf = unordered || a == b, pf = unordered, cf = unordered || a < b;
    return (eax & 0xFFFF00FFu) | ((zf << 6 | pf << 2 | 2u | cf) << 8);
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

// a random number (0x1efcc0) reduced, keeping its sign, modulo 0x4000
int32_t RandMod4000(uint32_t edi, uint32_t esi) {
    uint32_t v = CallRegs(0x001EFCC0, {{&X86Context::edi, edi}, {&X86Context::esi, esi}}, {}) & 0x80003FFFu;
    if (int32_t(v) < 0) v = ((v - 1) | 0xFFFFC000u) + 1;
    return int32_t(v);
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

// an alpha fade-in-out action (ecx: its params +4 → +8 the fade-in point, +0xc the alpha, +0x10 the fade-out
// point): each particle's alpha (byte +0x90) from the fraction of its life (byte +0x96) its age (byte +0x95) is:
// rising to the alpha by the fade-in point, the alpha until the fade-out point, then falling to 0
void apsActionAlphaFadeInOut_Apply(uint32_t action, uint32_t begin, uint32_t end, uint32_t data) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const uint32_t params = at<uint32_t>(action, 4);
    const float alpha = at<float>(params, 0xC), in = at<float>(params, 8), out_point = at<float>(params, 0x10);
    float span = g(0x0083EB20);
    const uint32_t o95 = at<uint8_t>(data, 0x95), o96 = at<uint8_t>(data, 0x96), o90 = at<uint8_t>(data, 0x90);
    const uint32_t stride = at<uint32_t>(data, 0x88);
    span = span - out_point;
    float rise = alpha;
    float fall = alpha;
    rise = rise / in;
    fall = fall / span;
    X86Xmm& x0 = ctx.xmm[0];
    x0.f[0] = span;
    x0.u[1] = x0.u[2] = x0.u[3] = 0;
    ctx.eax = stride;
    ctx.edx = begin;
    if (begin == end) return;
    const uint32_t age_at = o95 - o96, out = o90 - o96;
    uint32_t c = o96 + begin, p = begin;
    for (;;) {
        const float age = at<float>(age_at + c, 0);
        const float life = at<float>(c, 0);
        float f = age;
        f = f / life;
        float v;
        if (in > f) {
            f = f * rise;
            v = f;
        } else if (out_point > f) {
            v = alpha;
        } else if (life > age) {
            v = g(0x0083EB20);
            v = v - f;
            v = v * fall;
        } else {
            v = 0.0f;
        }
        x0.f[0] = f;
        at<float>(out + c, 0) = v;
        ctx.xmm[1].f[0] = v;
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
        p += stride;
        c += stride;
        if (p == end) break;
    }
    ctx.edx = p;
    ctx.ecx = c;
}

// a move action: each particle from `begin` while below `end` (the stride the data's +0x88) moved by its velocity
// (byte +0x97) times the time, four lanes at once through a local with the fourth kept, and its angle (byte +0x92)
// turned by its spin (byte +0x99) times the time
void apsActionMove_Apply(uint32_t begin, uint32_t end, uint32_t data, float time) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u;
    kernel::W32(A - 0x28, ctx.ebx);
    kernel::W32(A - 0x2C, ctx.esi);
    kernel::W32(A - 0x30, ctx.edi);
    const uint32_t velocity = at<uint8_t>(data, 0x97), angle = at<uint8_t>(data, 0x92);
    const uint32_t stride = at<uint32_t>(data, 0x88), spin = at<uint8_t>(data, 0x99);
    kernel::W32(A - 0x18, velocity);
    kernel::W32(A - 0x14, spin);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].f[i] = time;
    ctx.xmm[3].f[0] = time;
    ctx.xmm[3].u[1] = ctx.xmm[3].u[2] = ctx.xmm[3].u[3] = 0;
    ctx.edx = angle;
    if (begin >= end) {
        ctx.eax = begin;
        ctx.ecx = end;
        return;
    }
    uint32_t p = begin;
    X86Xmm& x0 = ctx.xmm[0];
    do {
        X86Xmm old, step;
        for (uint32_t i = 0; i < 4; i++) {
            old.u[i] = at<uint32_t>(p, i * 4);
            kernel::W32(A - 0x10 + i * 4, old.u[i]);
        }
        for (uint32_t i = 0; i < 4; i++) {
            float v = at<float>(velocity + p, i * 4);
            v = v * time;
            step.f[i] = v;
        }
        for (uint32_t i = 0; i < 4; i++) {
            float v = old.f[i];
            v = v + step.f[i];
            x0.f[i] = v;
        }
        const uint32_t w = at<uint32_t>(p, 0xC);
        for (uint32_t i = 0; i < 4; i++) at<float>(p, i * 4) = x0.f[i];
        at<uint32_t>(p, 0xC) = w;
        for (uint32_t i = 0; i < 4; i++) at<float>(A - 0x10, i * 4) = x0.f[i];
        float a = at<float>(spin + p, 0);
        a = a * time;
        a = a + at<float>(angle + p, 0);
        at<float>(angle + p, 0) = a;
        x0.f[0] = a;
        x0.u[1] = x0.u[2] = x0.u[3] = 0;
        ctx.xmm[1].u[0] = w;
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
        p += stride;
    } while (p < end);
    ctx.eax = p + 0xC;
    ctx.ecx = p;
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

// a life action: each particle from `begin` to `end` (the stride the data's +0x88) whose age (byte +0x95) is past
// its life (byte +0x96) is killed (0x971d0), after spawning its death effects (0x9c9e0 on the spawner 0x909f10,
// with its spawn data, byte +0x91 when the data has flag 0x20 of +0x84) when the spawner has any (+8). The stride
// is kept in the data argument's own stack slot, and the life's offset in the first argument's.
uint32_t apsActionLife_Apply(uint32_t begin, uint32_t end, uint32_t data) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const uint32_t stride = at<uint32_t>(data, 0x88);
    const uint32_t o95 = at<uint8_t>(data, 0x95), o96 = at<uint8_t>(data, 0x96);
    kernel::W32(entry + 0xC, stride);
    const uint32_t spawn = (at<uint8_t>(data, 0x84) & 0x20) ? at<uint8_t>(data, 0x91) : 0;
    const bool spawner = at<uint32_t>(title_global<uint32_t>(0x00909F10), 8) != 0;
    ctx.ecx = stride;
    ctx.edx = o95;
    if (begin == end) return o96;
    const uint32_t age_at = o95 - o96;
    if (spawner) kernel::W32(entry + 4, age_at);
    uint32_t c = o96 + begin;
    for (uint32_t p = begin; p != end; p += stride, c += stride) {
        const float age = at<float>(age_at + c, 0);
        ctx.xmm[0].f[0] = age;
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        if (!(age > at<float>(c, 0))) continue;
        if (spawner)
            CallRegs(0x0009C9E0, {{&X86Context::eax, c + spawn - o96}, {&X86Context::ecx, title_global<uint32_t>(0x00909F10)},
                                  {&X86Context::edx, age_at}, {&X86Context::ebx, data},
                                  {&X86Context::ebp, spawn - o96}, {&X86Context::esi, p}, {&X86Context::edi, c}},
                     {c + spawn - o96, p});
        CallRegs(0x000971D0, {{&X86Context::ecx, data}, {&X86Context::ebx, data}, {&X86Context::ebp, age_at},
                              {&X86Context::esi, p}, {&X86Context::edi, c}},
                 {p});
    }
    return end;
}

// a random fade-in-out action (ecx: its params +4 → +8 the fade-in point, +0xc the fade-out point): like the
// alpha fade-in-out, with each particle's own alpha (byte +0x98)
void apsActionRandomFadeInOut_Apply(uint32_t action, uint32_t begin, uint32_t end, uint32_t data) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t params = at<uint32_t>(action, 4);
    const float in = at<float>(params, 8), out_point = at<float>(params, 0xC);
    const float one = g(0x0083EB20);
    kernel::W32(entry - 8, Bits(in));
    kernel::W32(entry - 4, Bits(out_point));
    kernel::W32(entry - 0xC, ctx.ebx);
    kernel::W32(entry - 0x10, ctx.ebp);
    kernel::W32(entry - 0x14, ctx.esi);
    kernel::W32(entry - 0x18, ctx.edi);
    const uint32_t o96 = at<uint8_t>(data, 0x96), o95 = at<uint8_t>(data, 0x95), o98 = at<uint8_t>(data, 0x98);
    const uint32_t o90 = at<uint8_t>(data, 0x90), stride = at<uint32_t>(data, 0x88);
    float span = one;
    span = span - out_point;
    float rise = one;
    rise = rise / in;
    float fall = one;
    fall = fall / span;
    X86Xmm& x0 = ctx.xmm[0];
    x0.f[0] = out_point;
    x0.u[1] = x0.u[2] = x0.u[3] = 0;
    ctx.eax = stride;
    ctx.ecx = end;
    if (begin == end) return;
    uint32_t c = o96 + begin;
    for (uint32_t p = begin; p != end; p += stride, c += stride) {
        const float age = at<float>(o95 - o96 + c, 0);
        const float life = at<float>(c, 0);
        const float alpha = at<float>(o98 - o96 + c, 0);
        float f = age;
        f = f / life;
        float v;
        if (std::bit_cast<float>(kernel::R32(entry - 8)) > f) {
            f = f * alpha;
            f = f * rise;
            v = f;
        } else if (std::bit_cast<float>(kernel::R32(entry - 4)) > f) {
            v = alpha;
        } else if (life > age) {
            v = one;
            v = v - f;
            v = v * alpha;
            v = v * fall;
        } else {
            v = 0.0f;
        }
        x0.f[0] = f;
        at<float>(o90 - o96 + c, 0) = v;
        ctx.ecx = c + stride;
    }
    ctx.edx = end;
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

// ---- effect loading (fx_load) ----

// an effect's flag (+0xc0) cleared or set
void FxEffect_SetFlagC0(uint32_t effect, uint32_t on) { at<uint32_t>(effect, 0xC0) = on; }

// the global pool set (0x909f08) released of a block (0x9bc50); eax what that leaves
uint32_t FxPools_ReleaseGlobal(uint32_t block) {
    const uint32_t pools = title_global<uint32_t>(0x00909F08);
    return CallRegs(0x0009BC50, {{&X86Context::eax, block}, {&X86Context::ecx, pools}}, {block});
}

// a parameter block's (ecx) slot (its array +0xc) set; eax the array, ecx the value, edx the index
void FxParamBlock_SetSlot(uint32_t block, uint32_t index, uint32_t value) {
    X86Context& ctx = *t_ctx;
    const uint32_t array = at<uint32_t>(block, 0xC);
    at<uint32_t>(array, index * 4) = value;
    ctx.eax = array;
    ctx.ecx = value;
    ctx.edx = index;
}

// a system's (ecx) parameter (its table +0x5c, 12 bytes each, the value at +8) set to a float; eax the index
// times 3, ecx the table, xmm0 the value
void FxSystem_SetParamFloat(uint32_t system, uint32_t index, uint32_t value) {
    X86Context& ctx = *t_ctx;
    const uint32_t table = at<uint32_t>(system, 0x5C);
    const uint32_t i3 = index * 3;
    ctx.xmm[0].u[0] = value;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(table, i3 * 4 + 8) = value;
    ctx.eax = i3;
    ctx.ecx = table;
}

// a vertex format (ecx: its bits +0) given more bits, and its layout worked out again (0xa07f0)
uint32_t FxVertexFormat_Add(uint32_t format, uint32_t bits) {
    const uint32_t v = at<uint32_t>(format, 0) | bits;
    at<uint32_t>(format, 0) = v;
    return CallRegs(0x000A07F0, {{&X86Context::eax, bits}, {&X86Context::ecx, format}, {&X86Context::edx, v}}, {});
}

// an element list (ecx) emptied: data, capacity and count words, and +8; eax the list, ecx 0
void FxElementList_Init(uint32_t list) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(list, 0) = 0;
    at<uint16_t>(list, 4) = 0;
    at<uint16_t>(list, 6) = 0;
    at<uint32_t>(list, 8) = 0;
    ctx.eax = list;
    ctx.ecx = 0;
}

// a vertex format (ecx) with no bits, its layout worked out (0xa07f0); eax the format
void FxVertexFormat_Init(uint32_t format) {
    StackDepth push_esi(4);
    at<uint32_t>(format, 0) = 0;
    CallRegs(0x000A07F0, {{&X86Context::ecx, format}, {&X86Context::esi, format}}, {});
}

// the simple shader's name: the string `out` given the text at 0x7c6718 (0x11060); eax `out`
void FxSimpleShader_GetName(uint32_t out) {
    StackDepth push_esi(4);
    CallRegs(0x00011060, {{&X86Context::ecx, out}, {&X86Context::esi, out}}, {0x007C6718});
}

// an effect's (ecx) matrix (+0, 16 values) copied from `matrix`; ecx 0
void FxEffect_SetMatrix(uint32_t effect, uint32_t matrix) {
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(effect, i) = at<uint32_t>(matrix, i);
    t_ctx->ecx = 0;
}

// an effect's (ecx) emitter table (+0x58) resized (0x96f00) and the most emitters any effect has (0x909b94) kept;
// eax what the resize leaves
uint32_t FxEffect_SetEmitterCount(uint32_t effect, uint32_t count) {
    StackDepth push_esi(4);
    const uint32_t r = CallRegs(0x00096F00, {{&X86Context::ecx, effect + 0x58}, {&X86Context::esi, count}}, {count});
    if (int32_t(count) > int32_t(title_global<uint32_t>(0x00909B94))) title_global<uint32_t>(0x00909B94) = count;
    return r;
}

// a constant (table 0x7c5af0, its value +4) made from 8 bytes of the allocator (0x8bb760, its table +4); 0 when
// out of memory. xmm0 the value when made
uint32_t FxConst_New(uint32_t value) {
    X86Context& ctx = *t_ctx;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t p = CallReg(&X86Context::ecx, alloc, at<uint32_t>(at<uint32_t>(alloc, 0), 4), {8, 4});
    if (p == 0) return 0;
    ctx.xmm[0].u[0] = value;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(p, 0) = 0x007C5AF0;
    at<uint32_t>(p, 4) = value;
    return p;
}

// three words from `src` + 4 copied to `out`; eax and edx `out`, ecx the last word
void FxVec3_FromWords1(uint32_t out, uint32_t src) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    at<uint32_t>(out, 0) = at<uint32_t>(src, 4);
    at<uint32_t>(out, 4) = at<uint32_t>(src, 8);
    ctx.ecx = at<uint32_t>(src, 0xC);
    at<uint32_t>(out, 8) = ctx.ecx;
    ctx.eax = ctx.edx = out;
}

// a system's (ecx) emitter parameter, on the x87 stack: its definition (+0x48) has the parameters (+0x58, 0x2c
// bytes each: stage +0x20, list +0x24, slot +0x28) and the stages (+0x50, 0x3c bytes each, the lists +0x14)
void FxSystem_GetEmitterParam(uint32_t system, uint32_t index) {
    X86Context& ctx = *t_ctx;
    const uint32_t def = at<uint32_t>(system, 0x48);
    const uint32_t param = index * 0x2C + at<uint32_t>(def, 0x58);
    const uint32_t stages = at<uint32_t>(def, 0x50);
    const uint32_t lists = at<uint32_t>(at<uint32_t>(param, 0x20) * 0x3C + stages, 0x14);
    const uint32_t entry = at<uint32_t>(at<uint32_t>(lists, 0), at<uint32_t>(param, 0x24) * 4);
    const uint32_t slot = at<uint32_t>(param, 0x28);
    const uint32_t values = at<uint32_t>(entry, 4);
    ctx.eax = values;
    ctx.ecx = entry;
    ctx.edx = slot;
    x87_push(ctx, double(at<float>(values, slot * 4)));
}

// a stage or emitter added to an effect (ecx): its array (stages +0x50, count +0x56; emitters +0x58, count +0x5e)
// grown by one (0x96df0 / 0x96f00), the most any effect has (0x909b90 / 0x909b94) kept; eax the new one's index
uint32_t FxEffect_AddEntry(uint32_t effect, uint32_t array, uint32_t resize, uint32_t most) {
    StackDepth pushes(8);  // esi, edi
    const uint32_t n = uint32_t(int32_t(at<int16_t>(effect, array + 6)));
    CallRegs(resize, {{&X86Context::eax, n + 1}, {&X86Context::ecx, effect + array}, {&X86Context::esi, effect},
                      {&X86Context::edi, n}},
             {n + 1});
    const uint32_t now = uint32_t(int32_t(at<int16_t>(effect, array + 6)));
    if (int32_t(now) > int32_t(title_global<uint32_t>(most))) title_global<uint32_t>(most) = now;
    return n;
}

// a systems block (ecx: +4) given back to the allocator (its table +8) and the current pool (0x909908) cleared;
// eax what the free leaves, or 0
uint32_t FxSystems_FreeBlock(uint32_t systems) {
    StackDepth push_esi(4);
    const uint32_t block = at<uint32_t>(systems, 4);
    uint32_t r = block;
    if (block != 0) {
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        r = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, block}, {&X86Context::ecx, alloc},
                                                                  {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                                  {&X86Context::esi, systems}},
                     {block});
        at<uint32_t>(systems, 4) = 0;
    }
    title_global<uint32_t>(0x00909908) = 0;
    return r;
}

// an op's draw: the op (ecx) kept in a local whose address is passed on in ecx to the op kind's draw; ecx what that
// local holds afterwards, eax what the draw leaves
uint32_t FxOp_Draw(uint32_t op, uint32_t draw) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, op);
    StackDepth push_ecx(4);
    const uint32_t r = CallRegs(draw, {{&X86Context::ecx, entry - 4}}, {});
    ctx.ecx = kernel::R32(entry - 4);
    return r;
}

// an op kind's shaders made: the vertex shader (0x761f0 into `vertex`, from the declaration `decl` and the program
// at `vertex_src`) and the pixel shader (0x76210 into `pixel`, from the program at `pixel_src`); the first call's
// arguments stay on the stack under the second's
uint32_t FxOp_InitShaders(uint32_t vertex, uint32_t decl, uint32_t vertex_src, uint32_t pixel, uint32_t pixel_src) {
    const uint32_t v = title_global<uint32_t>(vertex_src);
    const uint32_t r = CallRegs(0x000761F0, {{&X86Context::eax, v}}, {vertex, decl, v});
    StackDepth left(12);
    const uint32_t p = title_global<uint32_t>(pixel_src);
    return CallRegs(0x00076210, {{&X86Context::eax, r}, {&X86Context::ecx, p}}, {pixel, p});
}

// an action (ecx) destroyed (0x9c470) and, with flag 1, freed (0x11050); eax the action
void FxAction_DeletingDtor(uint32_t action, uint32_t flags) {
    StackDepth push_esi(4);
    CallRegs(0x0009C470, {{&X86Context::ecx, action}, {&X86Context::esi, action}}, {});
    if (flags & 1) CallRegs(0x00011050, {{&X86Context::esi, action}}, {action});
}

// the 0x31 op (ecx, table 0x7c6724) set up from a source's two words (+0 to +0x10, +4 to +0xc); eax the op, ecx and
// edx the words
void FxOp31_Init(uint32_t op, uint32_t src) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(op, 4) = 0;
    at<uint32_t>(op, 8) = 0;
    at<uint32_t>(op, 0) = 0x007C6724;
    ctx.edx = at<uint32_t>(src, 4);
    at<uint32_t>(op, 0xC) = ctx.edx;
    ctx.ecx = at<uint32_t>(src, 0);
    at<uint32_t>(op, 0x10) = ctx.ecx;
    at<uint32_t>(op, 4) = 0x31;
    ctx.eax = op;
}

// a quad op (ecx) set up by its base (0x9ef00 or the grid's 0x9ed10) from a source, then given its table and its
// kind (+4): `kind`, or `kind_alt` when the source's +0x24 is set; eax the op, ecx the source's +0x24
void FxOp_InitKind(uint32_t op, uint32_t src, uint32_t base, uint32_t table, uint32_t kind, uint32_t kind_alt) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    CallRegs(base, {{&X86Context::ecx, op}, {&X86Context::esi, op}, {&X86Context::edi, src}}, {src});
    at<uint32_t>(op, 0) = table;
    ctx.ecx = at<uint32_t>(src, 0x24);
    at<uint32_t>(op, 4) = ctx.ecx != 0 ? kind_alt : kind;
    ctx.eax = op;
}

// a vector op (ecx) given its table and a vector (three lanes to +0x10, the 16 bytes copied through the stack below
// esp first) and a float (+0x1c); eax the op, ecx the vector, edx the copy, xmm0 the float
void FxVectorOp_Init(uint32_t op, uint32_t vec, uint32_t value, uint32_t table) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    at<uint32_t>(op, 0) = table;
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(entry - 0x10 + i, at<uint32_t>(vec, i));
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(op, 0x10 + i) = kernel::R32(entry - 0x10 + i);
    ctx.xmm[0].u[0] = value;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(op, 0x1C) = value;
    ctx.eax = op;
    ctx.ecx = vec;
    ctx.edx = entry - 0x10;
}

// four lanes made from a source's +4, +8, +0xc and +4 again (through a 16-byte aligned local) into `out`; eax `out`,
// xmm0 the lanes, xmm1 the source's +8
void FxVec4_FromWords1(uint32_t out, uint32_t src) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, L = A - 0x10;
    const uint32_t w1 = at<uint32_t>(src, 4), w2 = at<uint32_t>(src, 8), w3 = at<uint32_t>(src, 0xC);
    kernel::W32(L + 8, w3);
    kernel::W32(L + 0xC, w1);
    kernel::W32(L + 4, w2);
    kernel::W32(L + 0, w1);
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = kernel::R32(L + i * 4);
        at<uint32_t>(out, i * 4) = ctx.xmm[0].u[i];
    }
    ctx.xmm[1].u[0] = w2;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.eax = out;
}

// a random number (seed 0x909f6c: 0x3039 - seed * 0x3e39b193, 31 bits) in [low, high), on the x87 stack: its top
// 23 bits as a float in [1, 2), less 1, times high - low, plus low; eax and ecx the float's bits
void FxRandom_Range(uint32_t low, uint32_t high) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t seed = (0x3039u - title_global<uint32_t>(0x00909F6C) * 0x3E39B193u) & 0x7FFFFFFFu;
    title_global<uint32_t>(0x00909F6C) = seed;
    const uint32_t bits = (seed >> 8) | 0x3F800000u;
    kernel::W32(entry - 4, bits);
    const double f = X87(double(std::bit_cast<float>(bits)) - double(g(0x0083EB20)));
    const double span = X87(double(std::bit_cast<float>(high)) - double(std::bit_cast<float>(low)));
    const double m = X87(f * span);
    x87_push(ctx, X87(m + double(std::bit_cast<float>(low))));
    ctx.eax = bits;
    ctx.ecx = bits;
}

// a range (table `table`, low +4, high +8) made from 12 bytes of the allocator (0x8bb760, its table +4), its two
// ends put in order; 0 when out of memory. xmm0 and xmm1 the two ends as given
uint32_t FxRange_New(uint32_t table, uint32_t a, uint32_t b) {
    X86Context& ctx = *t_ctx;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t p = CallReg(&X86Context::ecx, alloc, at<uint32_t>(at<uint32_t>(alloc, 0), 4), {12, 4});
    if (p == 0) return 0;
    ctx.xmm[0].u[0] = a;
    ctx.xmm[1].u[0] = b;
    for (int i = 1; i < 4; i++) ctx.xmm[0].u[i] = ctx.xmm[1].u[i] = 0;
    at<uint32_t>(p, 0) = table;
    at<uint32_t>(p, 4) = a;
    at<uint32_t>(p, 8) = b;
    if (std::bit_cast<float>(a) > std::bit_cast<float>(b)) {
        at<uint32_t>(p, 4) = b;
        at<uint32_t>(p, 8) = a;
    }
    return p;
}

// a stage's (ecx) vertex format (+0x18) collected: its actions' (list +0x14, 0x9c9b0), its renderer's (+0x10, its
// +4) and 0x600, each added through 0xa0860; eax what the last add leaves
uint32_t FxEffectStage_CollectFormat(uint32_t stage) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    const uint32_t format = stage + 0x18;
    uint32_t eax = ctx.eax;
    const uint32_t list = at<uint32_t>(stage, 0x14);
    if (list != 0)
        eax = CallRegs(0x0009C9B0, {{&X86Context::eax, format}, {&X86Context::ecx, list}, {&X86Context::esi, stage}},
                       {format});
    eax = at<uint32_t>(stage, 0x10);
    if (eax != 0)
        eax = CallRegs(0x000A0860, {{&X86Context::eax, eax}, {&X86Context::ecx, format}, {&X86Context::esi, stage}},
                       {at<uint32_t>(eax, 4)});
    return CallRegs(0x000A0860, {{&X86Context::eax, eax}, {&X86Context::ecx, format}, {&X86Context::esi, stage}}, {0x600});
}

// an op's (ecx) instance data (+0x70, +0x74, +0x78) set from three values, or all cleared when any is 0
void FxOp_SetInstances(uint32_t op, uint32_t a, uint32_t b, uint32_t c) {
    X86Context& ctx = *t_ctx;
    if (a != 0) {
        ctx.edx = b;
        if (b != 0) {
            ctx.eax = c;
            if (c != 0) {
                at<uint32_t>(op, 0x74) = a;
                at<uint32_t>(op, 0x70) = b;
                at<uint32_t>(op, 0x78) = c;
                return;
            }
        }
    }
    at<uint32_t>(op, 0x74) = 0;
    at<uint32_t>(op, 0x70) = 0;
    at<uint32_t>(op, 0x78) = 0;
}

// an action list's (ecx: actions +0, count word +6) vertex formats (each action's +0x18) added to `format`
// (0xa0860); eax what the last add leaves, or the count
uint32_t FxActionList_CollectFormat(uint32_t list, uint32_t format) {
    StackDepth pushes(8);  // esi, edi
    uint32_t eax = uint32_t(int32_t(at<int16_t>(list, 6)));
    const uint32_t begin = at<uint32_t>(list, 0), end = begin + eax * 4;
    if (begin == end) return eax;
    StackDepth push_ebx(4);
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t bits = at<uint32_t>(at<uint32_t>(p, 0), 0x18);
        eax = CallRegs(0x000A0860, {{&X86Context::eax, eax}, {&X86Context::ecx, format}, {&X86Context::edx, bits},
                                    {&X86Context::ebx, format}, {&X86Context::esi, p}, {&X86Context::edi, end}},
                       {bits});
    }
    return eax;
}

// a log (+0 its line count, at most 8; +4 its lines, 0x104 bytes each: a code then the text) given a line: the code
// and the text formatted (0x1eea95) from the format and the arguments after it; eax what the format leaves, or the
// line count when the log is full
uint32_t apsLog_Printf(uint32_t log, uint32_t code, uint32_t format, uint32_t args) {
    X86Context& ctx = *t_ctx;
    const uint32_t n = at<uint32_t>(log, 0);
    ctx.ecx = log;
    if (int32_t(n) >= 8) return n;
    at<uint32_t>(log, 0) = n + 1;
    const uint32_t off = n * 0x104;
    at<uint32_t>(at<uint32_t>(log, 4) + off, 0) = code;
    const uint32_t buffer = at<uint32_t>(log, 4) + off + 4;
    StackDepth push_esi(4);
    return CallRegs(0x001EEA95, {{&X86Context::eax, off}, {&X86Context::ecx, at<uint32_t>(log, 4)},
                                 {&X86Context::edx, buffer}, {&X86Context::esi, code}},
                    {buffer, format, args});
}

// `count` random values (0x99290) into `out`, the i-th between the range's (ecx) +4 + i*4 and the next value; eax
// as the last one leaves it
void FxRange_SampleN(uint32_t range, uint32_t count, uint32_t out) {
    X86Context& ctx = *t_ctx;
    StackDepth push_ebx(4);
    if (int32_t(count) <= 0) return;
    StackDepth pushes(8);  // esi, edi
    uint32_t p = range + 4;
    for (uint32_t i = count; i != 0; i--, p += 4, out += 4) {
        const uint32_t low = at<uint32_t>(p, 0), high = at<uint32_t>(p, 4);
        ctx.eax = CallRegs(0x00099290, {{&X86Context::eax, high}, {&X86Context::ecx, low}, {&X86Context::ebx, i},
                                        {&X86Context::esi, p}, {&X86Context::edi, out}},
                           {low, high});
        at<float>(out, 0) = float(X87_ST(0));
        x87_pop(ctx);
    }
}

// a stage's (ecx) renderer (+0x10: its destructor, table +0, with 0) and action list (+0x14: 0x9ca90) destroyed and
// given back to the allocator (its table +8); eax what the last call leaves
uint32_t FxEffectStage_Release(uint32_t stage) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    uint32_t eax = ctx.eax;
    const uint32_t renderer = at<uint32_t>(stage, 0x10);
    if (renderer != 0) {
        const uint32_t table = at<uint32_t>(renderer, 0);
        CallRegs(at<uint32_t>(table, 0), {{&X86Context::eax, table}, {&X86Context::ecx, renderer}, {&X86Context::esi, stage}},
                 {0});
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                       {{&X86Context::eax, at<uint32_t>(stage, 0x10)}, {&X86Context::ecx, alloc},
                        {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::esi, stage}},
                       {at<uint32_t>(stage, 0x10)});
    }
    const uint32_t list = at<uint32_t>(stage, 0x14);
    if (list != 0) {
        CallRegs(0x0009CA90, {{&X86Context::eax, eax}, {&X86Context::ecx, list}, {&X86Context::esi, stage}}, {});
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                       {{&X86Context::eax, at<uint32_t>(stage, 0x14)}, {&X86Context::ecx, alloc},
                        {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::esi, stage}},
                       {at<uint32_t>(stage, 0x14)});
    }
    return eax;
}

// a pool set (ecx) destroyed: cleared (0x9bff0), its array given back to the allocator with the allocator's flag
// (0x909948) off around it, and the global pool set (0x909f08) cleared; eax what the free leaves, or 0
uint32_t FxPools_Destroy(uint32_t set) {
    StackDepth pushes(8);  // esi, edi
    CallRegs(0x0009BFF0, {{&X86Context::ecx, set}, {&X86Context::esi, set}}, {});
    uint32_t eax = at<uint32_t>(set, 0);
    if (eax != 0) {
        StackDepth push_ebx(4);
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        title_global<uint32_t>(0x00909948) = 0;
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                       {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc},
                        {&X86Context::edx, at<uint32_t>(set, 0)}, {&X86Context::ebx, flag}, {&X86Context::esi, set},
                        {&X86Context::edi, 0}},
                       {at<uint32_t>(set, 0)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(set, 0) = 0;
        at<uint16_t>(set, 4) = 0;
        at<uint16_t>(set, 6) = 0;
    }
    title_global<uint32_t>(0x00909F08) = 0;
    return eax;
}

// an object's bounds (+0x60, four lanes) scaled by 0x83eaf4 into `out`, its fourth lane 1 (through a 16-byte aligned
// local); eax and ecx `out`, edx the 1's bits, xmm0 1, xmm1 the scaled lanes
void FxVec3_ScaledHalfExtent(uint32_t out, uint32_t src) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x10;
    const float k = g(0x0083EAF4);
    for (uint32_t i = 0; i < 4; i++) {
        float v = at<float>(src, 0x60 + i * 4);
        v = v * k;
        ctx.xmm[1].f[i] = v;
        kernel::W32(L + i * 4, std::bit_cast<uint32_t>(v));
    }
    const uint32_t one = std::bit_cast<uint32_t>(g(0x0083EB20));
    ctx.xmm[0].u[0] = one;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(out, i) = kernel::R32(L + i);
    kernel::W32(L + 0xC, one);
    at<uint32_t>(out, 0xC) = one;
    ctx.eax = ctx.ecx = out;
    ctx.edx = one;
}

// a node added to the scene (0x90259c): with the op's (ecx) +8 negative, to the list +0x304 (count +0x30c) with
// that negated as its +8; else to the list +0x308 (count +0x310) with the depth as its +8
void FxNode_AddToScene(uint32_t op, uint32_t node, uint32_t depth) {
    X86Context& ctx = *t_ctx;
    const int32_t key = int32_t(at<uint32_t>(op, 8));
    if (key < 0) {
        at<uint32_t>(node, 8) = 0u - uint32_t(key);
        ctx.edx = at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x304);
        at<uint32_t>(node, 4) = ctx.edx;
        at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x304) = node;
        at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x30C) += 1;
        ctx.eax = title_global<uint32_t>(0x0090259C);
        ctx.ecx = node;
        return;
    }
    ctx.xmm[0].u[0] = depth;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(node, 8) = depth;
    ctx.edx = at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x308);
    at<uint32_t>(node, 4) = ctx.edx;
    at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x308) = node;
    at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x310) += 1;
    ctx.eax = ctx.ecx = title_global<uint32_t>(0x0090259C);
}

// a vertex format's (ecx: bits +0) layout: each of its 0x1a parts present gets its offset (byte +8 + part, the sizes
// in 0x8bbbe0), the others 0; the size (+4) rounded up to 16; eax the format, ecx 0x1a, edx the size
void FxVertexFormat_Layout(uint32_t format) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    uint32_t offset = 0;
    for (uint32_t i = 0; i < 0x1A; i++) {
        if (at<uint32_t>(format, 0) & (1u << i)) {
            at<uint8_t>(format, 8 + i) = uint8_t(offset);
            offset += title_global<uint8_t>(0x008BBBE0 + i);
        } else {
            at<uint8_t>(format, 8 + i) = 0;
        }
    }
    offset = (offset + 0xF) & ~0xFu;
    at<uint32_t>(format, 4) = offset;
    ctx.eax = format;
    ctx.ecx = 0x1A;
    ctx.edx = offset;
}

// whether a value (always the first one) lies within a range's (ecx) lanes (lows from +4, highs `high` further),
// for up to `most` of `count` lanes; 1 or 0. edx the lane reached, xmm0 the last value read
uint32_t FxRange_WithinN(uint32_t range, uint32_t count, uint32_t value, int32_t most, uint32_t high) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    int32_t n = int32_t(count);
    if (n > most) n = most;
    ctx.edx = 0;
    if (n <= 0) return 1;
    ctx.ecx = value;
    auto load = [&](uint32_t bits) {
        ctx.xmm[0].u[0] = bits;
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    };
    for (int32_t i = 0; i < n; i++) {
        const uint32_t lo = range + 4 + uint32_t(i) * 4;
        load(at<uint32_t>(lo, 0));
        if (at<float>(lo, 0) > at<float>(value, 0)) return 0;
        load(at<uint32_t>(value, 0));
        if (at<float>(value, 0) > at<float>(lo + high, 0)) return 0;
        ctx.edx = uint32_t(i + 1);
    }
    return 1;
}

// a constant vector (table 0x7c5b08, its three values +4) made from 16 bytes of the allocator (0x8bb760, its table
// +4), the values copied through locals first; 0 when out of memory. xmm0 the third value when made
uint32_t FxConstVector_New(uint32_t v) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth locals(0xC);
    const uint32_t L = entry - 0xC;
    kernel::W32(L, at<uint32_t>(v, 0));
    kernel::W32(L + 4, at<uint32_t>(v, 4));
    kernel::W32(L + 8, at<uint32_t>(v, 8));
    ctx.xmm[0].u[0] = kernel::R32(L + 8);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::ecx, alloc}},
                                {0x10, 4});
    if (p == 0) return 0;
    ctx.xmm[0].u[0] = kernel::R32(L + 8);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(p, 0) = 0x007C5B08;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(p, 4 + i) = kernel::R32(L + i);
    return p;
}

// `count` systems (0xd0 bytes each) from the allocator (0x8bb760, its table +4) with an alignment, each one's bounds
// set up (0x97500); eax the block
uint32_t FxSystems_New(uint32_t count, uint32_t align) {
    StackDepth pushes(8);  // ebx, edi
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t block = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                                    {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc},
                                     {&X86Context::edx, count * 0xD0}, {&X86Context::edi, count}},
                                    {count * 0xD0, align});
    if (int32_t(count) <= 0) return block;
    StackDepth push_esi(4);
    uint32_t p = block;
    for (uint32_t i = count; i != 0; i--, p += 0xD0)
        if (p != 0) CallRegs(0x00097500, {{&X86Context::ecx, p}, {&X86Context::ebx, block}, {&X86Context::esi, p},
                                          {&X86Context::edi, i}},
                             {});
    return block;
}

// an array of `capacity` 16-byte entries from the allocator (its table +4, the allocator's flag 0x909948 off around
// it), the first `count` given kind 3 (+0) and 0 (+4); eax the array or 0, ecx and edx its used end
uint32_t FxArray16_New(uint32_t capacity, uint32_t count) {
    X86Context& ctx = *t_ctx;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t flag = title_global<uint32_t>(0x00909948);
    uint32_t p;
    {
        StackDepth push_esi(4);
        title_global<uint32_t>(0x00909948) = 0;
        p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                              {&X86Context::ecx, alloc},
                                                              {&X86Context::edx, capacity << 4},
                                                              {&X86Context::esi, flag}},
                     {capacity << 4, 4});
        title_global<uint32_t>(0x00909948) = flag;
    }
    if (p == 0) return 0;
    const uint32_t end = (count << 4) + p;
    uint32_t e = p;
    for (; e != end; e += 0x10)
        if (e != 0) {
            at<uint32_t>(e, 0) = 3;
            at<uint32_t>(e, 4) = 0;
        }
    ctx.ecx = e;
    ctx.edx = end;
    return p;
}

// whether a value (always the first one) equals a constant's (ecx) lanes from +4, for up to `most` of `count`
// lanes; 1 or 0. ecx the lane's address, edx its index, xmm0 the value
uint32_t FxConst_WithinN(uint32_t constant, uint32_t count, uint32_t value, int32_t most) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    int32_t n = int32_t(count);
    if (n > most) n = most;
    ctx.edx = 0;
    if (n <= 0) return 1;
    uint32_t c = constant + 4;
    for (int32_t i = 0; i < n; i++, c += 4) {
        ctx.ecx = c;
        ctx.xmm[0].u[0] = at<uint32_t>(value, 0);
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        if (!(at<float>(value, 0) == at<float>(c, 0))) return 0;
        ctx.edx = uint32_t(i + 1);
    }
    ctx.ecx = c;
    return 1;
}

// a pool set's (ecx: pools +0, count word +6) stats: each pool's read (0x9b830, into a local block) and the set's
// totals (+8 to +0x14) cleared; eax 0
void FxPools_ResetStats(uint32_t set) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth frame(0x48 + 12);  // the locals, then ebx, esi, edi
    const uint32_t begin = at<uint32_t>(set, 0);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(set, 6))) * 4;
    for (uint32_t p = begin; p != end; p += 4)
        CallRegs(0x0009B830, {{&X86Context::ecx, at<uint32_t>(p, 0)}, {&X86Context::ebx, end}, {&X86Context::esi, p},
                              {&X86Context::edi, set}},
                 {entry - 0x48});
    at<uint32_t>(set, 0x14) = 0;
    at<uint32_t>(set, 0xC) = 0;
    at<uint32_t>(set, 0x10) = 0;
    at<uint32_t>(set, 8) = 0;
    ctx.eax = 0;
}

// a segment op (ecx, table 0x7c9390) from two points: the first (+0x10) and the second less the first (+0x20);
// eax the op, ecx the second point, edx the op +0x10, xmm0 the first, xmm1 the difference
void FxSegmentOp_Init(uint32_t op, uint32_t a, uint32_t b) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u;
    kernel::W32(A - 0xC, ctx.esi);
    kernel::W32(A - 0x10, ctx.edi);
    at<uint32_t>(op, 0) = 0x007C9390;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(op, 0x10 + i) = at<uint32_t>(a, i);
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = at<uint32_t>(a, i * 4);
        float d = at<float>(b, i * 4);
        d = d - ctx.xmm[0].f[i];
        ctx.xmm[1].f[i] = d;
        at<float>(op, 0x20 + i * 4) = d;
    }
    ctx.eax = op;
    ctx.ecx = b;
    ctx.edx = op + 0x10;
}

// an effect pool (ecx: systems +0, count +4, its pool set +8) released: the set's tags cleared (0x9ba60), each
// system's stub called (0x97190), the systems given back to the allocator (its table +8), the set released (0x9bee0)
// and the global system pool (0x909f64) cleared; eax what the last call leaves
uint32_t FxEffectPool_Release(uint32_t pool) {
    StackDepth pushes(12);  // ebx, ebp, esi
    const uint32_t set = pool + 8;
    CallRegs(0x0009BA60, {{&X86Context::ecx, set}, {&X86Context::ebp, set}, {&X86Context::esi, pool}}, {});
    const uint32_t systems = at<uint32_t>(pool, 0);
    uint32_t n = at<uint32_t>(pool, 4);
    if (int32_t(n) > 0) {
        StackDepth push_edi(4);
        uint32_t s = systems;
        for (; n != 0; n--, s += 0xD0)
            CallRegs(0x00097190, {{&X86Context::ecx, s}, {&X86Context::ebx, systems}, {&X86Context::ebp, set},
                                  {&X86Context::esi, n}, {&X86Context::edi, s}},
                     {});
    }
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc},
                                                      {&X86Context::ebx, systems}, {&X86Context::ebp, set},
                                                      {&X86Context::esi, n}},
             {systems});
    const uint32_t r = CallRegs(0x0009BEE0, {{&X86Context::ecx, set}, {&X86Context::ebx, systems},
                                             {&X86Context::ebp, set}, {&X86Context::esi, n}},
                                {});
    title_global<uint32_t>(0x00909F64) = 0;
    return r;
}

// an effect's (ecx) name (+0x6c, 0x40 bytes) copied from a string and the rest zeroed; a name of 0x40 bytes or more
// is cut off unterminated
void FxEffect_SetName(uint32_t effect, uint32_t name) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    uint32_t i = 0;
    if (name != 0 && at<uint8_t>(name, 0) != 0) {
        for (;;) {
            if (int32_t(i) >= 0x40) {
                ctx.eax = i;
                ctx.edx = name;
                return;
            }
            const uint8_t c = at<uint8_t>(name, i);
            at<uint8_t>(effect, 0x6C + i) = c;
            const uint8_t next = at<uint8_t>(name, i + 1);
            ctx.ecx = (ctx.ecx & ~0xFFu) | next;
            i++;
            if (next == 0) break;
        }
        if (int32_t(i) >= 0x40) {
            ctx.eax = i;
            ctx.edx = name;
            return;
        }
    }
    for (uint32_t k = i; k < 0x40; k++) at<uint8_t>(effect, 0x6C + k) = 0;
    ctx.eax = 0;
    ctx.ecx = 0;
    ctx.edx = 0x40 - i;
}

// a system's (ecx) bounds made empty: +0x60 the largest float (0x7c5000) in each lane, +0x70 its negation (0x7c52d0),
// through a 16-byte aligned local; its vertex format (+0x84) set up (0xa0840); eax the system
void FxSystem_InitBounds(uint32_t system) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, L = A - 0x10;
    kernel::W32(A - 0x20, ctx.esi);
    const uint32_t big = std::bit_cast<uint32_t>(g(0x007C5000));
    for (uint32_t i = 0; i < 4; i++) {
        kernel::W32(L + i * 4, big);
        ctx.xmm[0].u[i] = big;
        at<uint32_t>(system, 0x60 + i * 4) = big;
    }
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[1].u[i] = title_global<uint32_t>(0x007C52D0 + i * 4) ^ big;
        kernel::W32(L + i * 4, ctx.xmm[1].u[i]);
        at<uint32_t>(system, 0x70 + i * 4) = ctx.xmm[1].u[i];
    }
    ctx.ebp = entry - 4;
    ctx.esp = A - 0x20;
    CallRegs(0x000A0840, {{&X86Context::eax, system + 0x70}, {&X86Context::ecx, system + 0x84},
                          {&X86Context::edx, ctx.xmm[1].u[3]}, {&X86Context::esi, system}},
             {});
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    ctx.eax = system;
}

// a shader constant (0x3e7440 on `base` + 0x60 with four values in a 16-byte aligned local) set from x, y, 0, 0
uint32_t FxShader_SetConstant(uint32_t base, float x, float y) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x10;
    kernel::W32(L, std::bit_cast<uint32_t>(x));
    kernel::W32(L + 4, std::bit_cast<uint32_t>(y));
    kernel::W32(L + 8, 0);
    kernel::W32(L + 0xC, 0);
    ctx.ebp = entry - 4;
    ctx.esp = L;
    const uint32_t r = CallRegs(0x003E7440, {{&X86Context::ecx, base + 0x60}, {&X86Context::edx, L}}, {});
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    return r;
}

void SetLane0(X86Xmm& x, float v) {
    x.f[0] = v;
    x.u[1] = x.u[2] = x.u[3] = 0;
}

// a fade constant: with s = ((1 - far alpha) - (1 - near alpha)) / (far - near, or 1 when that is 0), the constant
// (s, (1 - near alpha) - s * near, 0, 0)
uint32_t FxShader_SetFadeConstant(uint32_t base, float near, float far, float near_alpha, float far_alpha) {
    X86Context& ctx = *t_ctx;
    const float one = g(0x0083EB20);
    float span = far;
    span = span - near;
    SetLane0(ctx.xmm[3], 0.0f);
    SetLane0(ctx.xmm[4], one);
    SetLane0(ctx.xmm[5], near);
    float a = one;
    a = a - near_alpha;
    float b = one;
    b = b - far_alpha;
    if (span == 0.0f) span = one;
    SetLane0(ctx.xmm[2], span);
    b = b - a;
    b = b / span;
    const float s = b;
    b = b * near;
    a = a - b;
    SetLane0(ctx.xmm[0], a);
    SetLane0(ctx.xmm[1], b);
    return FxShader_SetConstant(base, s, a);
}

// a depth range constant: near and far scaled by 0x83f2a0, s = 1 / (far - near, or 1 when that is 0), the constant
// (s, 0 - s * near, 0, 0)
uint32_t FxShader_SetDepthRangeConstant(uint32_t base, float near, float far) {
    X86Context& ctx = *t_ctx;
    const float k = g(0x0083F2A0);
    float n = near;
    n = n * k;
    float f = far;
    f = f * k;
    f = f - n;
    SetLane0(ctx.xmm[2], 0.0f);
    if (f == 0.0f) f = g(0x0083EB20);
    float s = g(0x0083EB20);
    s = s / f;
    SetLane0(ctx.xmm[3], s);
    float m = s;
    m = m * n;
    float o = 0.0f;
    o = o - m;
    SetLane0(ctx.xmm[0], m);
    SetLane0(ctx.xmm[1], o);
    return FxShader_SetConstant(base, s, o);
}

// the 0x1d5 op (ecx, table 0x7c70a0) set up from a source: its +0x24 lanes to +0x10, two words (+0, +4) to +0x20,
// and seven half-words (+8 to +0x20, every 4 bytes) to +0x28; eax the op
void FxOp1d5_Init(uint32_t op, uint32_t src) {
    X86Context& ctx = *t_ctx;
    kernel::W32(ctx.esp - 4, ctx.ebp);
    at<uint32_t>(op, 0) = 0x007C70A0;
    at<uint32_t>(op, 4) = 0;
    at<uint32_t>(op, 8) = 0;
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = at<uint32_t>(src, 0x24 + i * 4);
        at<uint32_t>(op, 0x10 + i * 4) = ctx.xmm[0].u[i];
    }
    at<uint32_t>(op, 0x20) = at<uint32_t>(src, 0);
    ctx.edx = at<uint32_t>(src, 4);
    at<uint32_t>(op, 0x24) = ctx.edx;
    for (uint32_t i = 0; i < 6; i++) {
        const uint16_t w = at<uint16_t>(src, 8 + i * 4);
        ctx.edx = (ctx.edx & 0xFFFF0000u) | w;
        at<uint16_t>(op, 0x28 + i * 2) = w;
    }
    const uint16_t last = at<uint16_t>(src, 0x20);
    ctx.ecx = (src & 0xFFFF0000u) | last;
    at<uint16_t>(op, 0x34) = last;
    at<uint32_t>(op, 4) = 0x1D5;
    ctx.eax = op;
}

// an emitter set (ecx: block +4, its words +8, +0xa) destroyed: its emitters freed (0x9f3c0), the global system pool
// (0x909f64) released (0x9f660) and given back to the allocator (its table +8, with the pointer as it then is), the
// block given back with the allocator's flag (0x909948) off around it, and 0x909f60 cleared; eax what the last
// free leaves
uint32_t FxEmitters_Destroy(uint32_t set) {
    StackDepth pushes(8);  // esi, edi
    uint32_t eax = CallRegs(0x0009F3C0, {{&X86Context::ecx, set}, {&X86Context::esi, set}}, {});
    const uint32_t pool = title_global<uint32_t>(0x00909F64);
    if (pool != 0) {
        CallRegs(0x0009F660, {{&X86Context::ecx, pool}, {&X86Context::esi, set}, {&X86Context::edi, 0}}, {});
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        const uint32_t now = title_global<uint32_t>(0x00909F64);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                {&X86Context::ecx, alloc}, {&X86Context::edx, now},
                                                                {&X86Context::esi, set}, {&X86Context::edi, 0}},
                       {now});
    }
    if (at<uint32_t>(set, 4) != 0) {
        StackDepth push_ebx(4);
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        title_global<uint32_t>(0x00909948) = 0;
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                       {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc},
                        {&X86Context::edx, at<uint32_t>(set, 4)}, {&X86Context::ebx, flag}, {&X86Context::esi, set},
                        {&X86Context::edi, 0}},
                       {at<uint32_t>(set, 4)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(set, 4) = 0;
        at<uint16_t>(set, 8) = 0;
        at<uint16_t>(set, 0xA) = 0;
    }
    title_global<uint32_t>(0x00909F60) = 0;
    return eax;
}

// an effect's (ecx) emitter entry (its table +0x58, 0x2c bytes each) set: eight words from `name`, then three
// values (+0x20, +0x24, +0x28); eax the table, ecx the last value, edx the one before
void FxEffect_SetEmitterEntry(uint32_t effect, uint32_t index, uint32_t name, uint32_t a, uint32_t b, uint32_t c) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    const uint32_t off = index * 0x2C;
    const uint32_t e = at<uint32_t>(effect, 0x58) + off;
    for (uint32_t i = 0; i < 0x20; i += 4) at<uint32_t>(e, i) = at<uint32_t>(name, i);
    at<uint32_t>(at<uint32_t>(effect, 0x58) + off, 0x20) = a;
    at<uint32_t>(at<uint32_t>(effect, 0x58) + off, 0x24) = b;
    ctx.eax = at<uint32_t>(effect, 0x58);
    at<uint32_t>(ctx.eax + off, 0x28) = c;
    ctx.ecx = c;
    ctx.edx = b;
}

// an action (ecx, table 0x7c6220) set up: its two lists (+4, +0xc) filled (0x9c5a0) with `a` and `b` zeros (a local
// float 0, the slot of `a` cleared in between), +0x14 and +0x18 from `c` and `d`, and the first list's first two
// values 0x83ef2c and 0x7c5000; eax the action
void FxAction_Init(uint32_t action, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth pushes(12);  // ecx (the local), esi, edi
    const uint32_t local = entry - 4;
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(action, 0) = 0x007C6220;
    kernel::W32(local, 0);
    CallRegs(0x0009C5A0, {{&X86Context::eax, local}, {&X86Context::ecx, action + 4}, {&X86Context::esi, action},
                          {&X86Context::edi, action + 4}},
             {a, local});
    kernel::W32(entry + 4, 0);
    CallRegs(0x0009C5A0, {{&X86Context::eax, b}, {&X86Context::ecx, action + 0xC}, {&X86Context::edx, local},
                          {&X86Context::esi, action}, {&X86Context::edi, action + 4}},
             {b, local});
    at<uint32_t>(action, 0x14) = c;
    at<uint32_t>(action, 0x18) = d;
    const uint32_t list = at<uint32_t>(action, 4);
    at<uint32_t>(list, 0) = title_global<uint32_t>(0x0083EF2C);
    const uint32_t big = title_global<uint32_t>(0x007C5000);
    at<uint32_t>(at<uint32_t>(action, 4), 4) = big;
    ctx.xmm[0].u[0] = big;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.ecx = at<uint32_t>(action, 4);
    ctx.edx = d;
    ctx.eax = action;
}

// a point on a line domain (ecx: start +0x10, direction +0x20): the start plus the direction times a random number
// (seed 0x909f6c: 0x3039 - seed * 0x3e39b193, 31 bits; its top 23 bits as a float in [1, 2), less 1), four lanes
// through 16-byte aligned locals, into `out` with its fourth value kept; eax `out`
void FxLineDomain_Generate(uint32_t domain, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x20;
    const uint32_t seed = (0x3039u - title_global<uint32_t>(0x00909F6C) * 0x3E39B193u) & 0x7FFFFFFFu;
    title_global<uint32_t>(0x00909F6C) = seed;
    const uint32_t bits = (seed >> 8) | 0x3F800000u;
    kernel::W32(L + 0xC, bits);
    float f = std::bit_cast<float>(bits);
    f = f - g(0x0083EB20);
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].f[i] = f;
        kernel::W32(L + 0x10 + i * 4, at<uint32_t>(domain, 0x10 + i * 4));
    }
    X86Xmm sum;
    for (uint32_t i = 0; i < 4; i++) {
        float d = at<float>(domain, 0x20 + i * 4);
        d = d * f;
        float s = std::bit_cast<float>(kernel::R32(L + 0x10 + i * 4));
        s = s + d;
        sum.f[i] = s;
    }
    const uint32_t keep = at<uint32_t>(out, 0xC);
    for (uint32_t i = 0; i < 4; i++) at<float>(out, i * 4) = sum.f[i];
    at<uint32_t>(out, 0xC) = keep;
    ctx.xmm[0] = sum;
    ctx.xmm[1].u[0] = keep;
    ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.eax = out;
    ctx.ecx = at<uint32_t>(domain, 0x1C);
    ctx.edx = at<uint32_t>(domain, 0x14);
}

// the 0x53 quad op (ecx, table 0x7c8490) set up from a source: its +0x14 lanes to +0x20, +0 and +4 to +0x30, +0x28
// and +0x2c to +0x38, its +8 lanes (through a 16-byte aligned local) to +0x10, and its kind (+4) 0x53, or 0x853
// when the source's +0x24 is set; eax the op
void FxOp53_Init(uint32_t op, uint32_t src) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, L = A - 0x10;
    at<uint32_t>(op, 4) = 0;
    at<uint32_t>(op, 8) = 0;
    at<uint32_t>(op, 0) = 0x007C8490;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(op, 0x20 + i) = at<uint32_t>(src, 0x14 + i);
    at<uint32_t>(op, 0x30) = at<uint32_t>(src, 0);
    at<uint32_t>(op, 0x34) = at<uint32_t>(src, 4);
    at<uint32_t>(op, 0x38) = at<uint32_t>(src, 0x28);
    at<uint32_t>(op, 0x3C) = at<uint32_t>(src, 0x2C);
    kernel::W32(A - 0x20, ctx.edi);
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = at<uint32_t>(src, 8 + i * 4);
        kernel::W32(L + i * 4, ctx.xmm[0].u[i]);
    }
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(op, 0x10 + i) = kernel::R32(L + i);
    ctx.edx = 0x53;
    ctx.ecx = src;
    if (at<uint32_t>(src, 0x24) != 0) {
        ctx.ecx = 0x853;
        at<uint32_t>(op, 4) = 0x853;
    } else {
        at<uint32_t>(op, 4) = 0x53;
    }
    ctx.eax = op;
}

// the grid op (ecx, table 0x7c8220) set up as a 0x53 op (0x9ef00), then its columns (source +0x30) and cells less one
// (columns times rows +0x34) as floats (+0x40, +0x44), one over each (+0x48, +0x4c), its +8 lanes again to +0x10
// (through a 16-byte aligned local) and its kind 0x153, or 0x953 when the source's +0x24 is set; eax the op
void FxOpGrid_Init(uint32_t op, uint32_t src) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, L = A - 0x10;
    kernel::W32(A - 0x1C, ctx.esi);
    kernel::W32(A - 0x20, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = A - 0x20;
    CallRegs(0x0009EF00, {{&X86Context::ecx, op}, {&X86Context::esi, op}, {&X86Context::edi, src}}, {src});
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    at<uint32_t>(op, 0) = 0x007C8220;
    const int32_t cols = int32_t(at<uint32_t>(src, 0x30)), rows = int32_t(at<uint32_t>(src, 0x34));
    ctx.xmm[0].f[0] = float(cols);
    at<float>(op, 0x40) = ctx.xmm[0].f[0];
    const uint32_t cells = at<uint32_t>(src, 0x34) * at<uint32_t>(src, 0x30) - 1;
    ctx.xmm[0].f[0] = float(int32_t(cells));
    at<float>(op, 0x44) = ctx.xmm[0].f[0];
    ctx.xmm[1].f[0] = float(cols);
    const float one = g(0x0083EB20);
    float inv = one;
    inv = inv / ctx.xmm[1].f[0];
    ctx.xmm[2].f[0] = inv;
    ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    at<float>(op, 0x48) = inv;
    ctx.xmm[1].f[0] = float(rows);
    float inv2 = one;
    inv2 = inv2 / ctx.xmm[1].f[0];
    at<float>(op, 0x4C) = inv2;
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = at<uint32_t>(src, 8 + i * 4);
        kernel::W32(L + i * 4, ctx.xmm[0].u[i]);
    }
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(op, 0x10 + i) = kernel::R32(L + i);
    ctx.edx = kernel::R32(L + 8);
    ctx.ecx = at<uint32_t>(src, 0x24);
    at<uint32_t>(op, 4) = ctx.ecx != 0 ? 0x953 : 0x153;
    ctx.eax = op;
}

// a pool slot's (ecx: slot size +0x14, base +0x18, slot table +0x1c, 8 bytes each) tag (low 24 bits of +4) set for
// the slot holding `address`; 0 when the tag is above the slot size or already set, else the address
uint32_t FxPool_SetSlotTag(uint32_t pool, uint32_t address, uint32_t tag) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    const int32_t size = int32_t(at<uint32_t>(pool, 0x14));
    if (int32_t(tag) > size) return 0;
    StackDepth push_ebx(4);
    const int32_t delta = int32_t(address - at<uint32_t>(pool, 0x18));
    const int32_t index = delta / size;
    const uint32_t slot = at<uint32_t>(pool, 0x1C) + uint32_t(index) * 8;
    ctx.ecx = slot;
    const uint32_t old = at<uint32_t>(slot, 4);
    ctx.edx = uint32_t(int32_t(old << 8) >> 8);
    if (tag == ctx.edx) return 0;
    ctx.edx = ((old ^ tag) & 0xFFFFFF) ^ old;
    at<uint32_t>(slot, 4) = ctx.edx;
    return address;
}

// an effect's (ecx: stages +0x50, count word +0x56, 0x3c bytes each) stage sizes: each stage's vertex format (+0x18)
// collected as in FxEffectStage_CollectFormat, and the sum of each one's vertex size (+0x1c) times its count (+0)
// kept in +0x64; eax what the last add leaves
uint32_t FxEffect_ComputeStageSizes(uint32_t effect) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const uint32_t begin = at<uint32_t>(effect, 0x50);
    const uint32_t end = uint32_t(int32_t(at<int16_t>(effect, 0x56))) * 0x3C + begin;
    uint32_t total = 0, eax = ctx.eax;
    ctx.ecx = begin;
    for (uint32_t s = begin; s != end; s += 0x3C) {
        const uint32_t format = s + 0x18;
        const uint32_t list = at<uint32_t>(s, 0x14);
        if (list != 0)
            CallRegs(0x0009C9B0, {{&X86Context::eax, format}, {&X86Context::ecx, list}, {&X86Context::ebx, total},
                                  {&X86Context::ebp, effect}, {&X86Context::esi, s}, {&X86Context::edi, end}},
                     {format});
        eax = at<uint32_t>(s, 0x10);
        if (eax != 0)
            eax = CallRegs(0x000A0860, {{&X86Context::eax, eax}, {&X86Context::ecx, format}, {&X86Context::ebx, total},
                                        {&X86Context::ebp, effect}, {&X86Context::esi, s}, {&X86Context::edi, end}},
                           {at<uint32_t>(eax, 4)});
        eax = CallRegs(0x000A0860, {{&X86Context::eax, eax}, {&X86Context::ecx, format}, {&X86Context::ebx, total},
                                    {&X86Context::ebp, effect}, {&X86Context::esi, s}, {&X86Context::edi, end}},
                       {0x600});
        ctx.edx = at<uint32_t>(s, 0x1C) * at<uint32_t>(s, 0);
        total += ctx.edx;
    }
    at<uint32_t>(effect, 0x64) = total;
    return eax;
}

// a pointer array (ecx: data +0, capacity and count words +4, +6) made with `count` copies of a value: the data from
// the allocator (its table +4, the allocator's flag 0x909948 off around it); both words 0 when out of memory; eax
// the array
void FxPtrArray_InitFill(uint32_t array, uint32_t count, uint32_t value) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t flag = title_global<uint32_t>(0x00909948);
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    title_global<uint32_t>(0x00909948) = 0;
    const uint32_t p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                                {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc},
                                 {&X86Context::edx, count * 4}, {&X86Context::ebx, flag}, {&X86Context::esi, array},
                                 {&X86Context::edi, count}},
                                {count * 4, 4});
    title_global<uint32_t>(0x00909948) = flag;
    at<uint32_t>(array, 0) = p;
    if (p == 0) {
        at<uint16_t>(array, 6) = 0;
        at<uint16_t>(array, 4) = 0;
        return;
    }
    at<uint16_t>(array, 6) = uint16_t(count);
    at<uint16_t>(array, 4) = uint16_t(count);
    if (int16_t(count) <= 0) return;
    ctx.ecx = value;
    for (int32_t i = 0; i < int32_t(at<int16_t>(array, 6)); i++) {
        at<uint32_t>(at<uint32_t>(array, 0), uint32_t(i) * 4) = at<uint32_t>(value, 0);
        ctx.edx = uint32_t(int32_t(at<int16_t>(array, 6)));
    }
}

// an effect (ecx) set up: +0x40 the lanes of 0x7c50e0 (through locals) with 1 last, its stage and emitter arrays
// (+0x50, +0x58) and +0x64 cleared, +0x68 0x40, its matrix set up (0x1c140), its name set (0x96370) and +0xac to
// +0xc0 cleared; eax the effect
void FxEffect_Init(uint32_t effect, uint32_t name) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t L = entry - 0x10;
    StackDepth frame(0x18);  // the locals, esi, edi
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = title_global<uint32_t>(0x007C50E0 + i * 4);
        kernel::W32(L + i * 4, ctx.xmm[0].u[i]);
    }
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(effect, 0x40 + i) = kernel::R32(L + i);
    at<float>(effect, 0x4C) = g(0x0083EB20);
    ctx.xmm[0].f[0] = g(0x0083EB20);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(effect, 0x50) = 0;
    at<uint16_t>(effect, 0x54) = 0;
    at<uint16_t>(effect, 0x56) = 0;
    at<uint32_t>(effect, 0x58) = 0;
    at<uint16_t>(effect, 0x5C) = 0;
    at<uint16_t>(effect, 0x5E) = 0;
    at<uint32_t>(effect, 0x64) = 0;
    at<uint32_t>(effect, 0x68) = 0x40;
    CallRegs(0x0001C140, {{&X86Context::eax, L}, {&X86Context::esi, effect}, {&X86Context::edi, 0}}, {effect});
    CallRegs(0x00096370, {{&X86Context::ecx, effect}, {&X86Context::esi, effect}, {&X86Context::edi, 0}}, {name});
    for (uint32_t i = 0; i < 0x18; i += 4) at<uint32_t>(effect, 0xAC + i) = 0;
    ctx.eax = effect;
}

// a 0x31 op (0x14 bytes of the allocator, its table +4, aligned 16) made from a source record (the argument points to
// its address): the record's words gathered in a local block as the game's code leaves it (+0 the record's +0x14,
// +4 its +4, ...) and the op set up from it (0x9ccd0); 0 when out of memory
uint32_t FxRenderer_NewOp31(uint32_t source_ref) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t L = entry - 0x18;
    const uint32_t src = at<uint32_t>(source_ref, 0);
    kernel::W32(L + 0, at<uint32_t>(src, 0x14));
    kernel::W32(L + 4, at<uint32_t>(src, 4));
    kernel::W32(L + 8, at<uint32_t>(src, 0x10));
    kernel::W32(L + 0x10, at<uint32_t>(src, 0x18));
    kernel::W32(L + 0x14, at<uint32_t>(src, 0x1C));
    kernel::W32(entry - 0x1C, ctx.edi);
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    uint32_t p;
    {
        StackDepth frame(0x1C);  // the locals, edi
        p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                     {{&X86Context::eax, at<uint32_t>(src, 0x14)}, {&X86Context::ecx, alloc},
                      {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::edi, at<uint32_t>(src, 8)}},
                     {0x14, 0x10});
    }
    if (p == 0) return 0;
    StackDepth locals(0x18);
    return CallRegs(0x0009CCD0, {{&X86Context::eax, p}, {&X86Context::ecx, p}}, {L});
}

// an op's (ecx) colour (four floats at `at`) from a packed colour: each byte as a float divided by 255 (0x83eb8c),
// through a 16-byte aligned local; ecx the colour's address, eax and edx its last two values' bits, xmm0 and xmm2
// 255 in each lane, xmm1 the colour
void FxOp_SetColor(uint32_t op, uint32_t color, uint32_t offset) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x10;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L + i * 4, std::bit_cast<uint32_t>(float(int32_t((color >> (i * 8)) & 0xFF))));
    const float k = g(0x0083EB8C);
    for (uint32_t i = 0; i < 4; i++) {
        float v = std::bit_cast<float>(kernel::R32(L + i * 4));
        v = v / k;
        ctx.xmm[1].f[i] = v;
        ctx.xmm[0].f[i] = k;
        ctx.xmm[2].f[i] = k;
        kernel::W32(L + i * 4, std::bit_cast<uint32_t>(v));
    }
    const uint32_t dst = op + offset;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(dst, i) = kernel::R32(L + i);
    ctx.eax = kernel::R32(L + 8);
    ctx.edx = kernel::R32(L + 0xC);
    ctx.ecx = dst;
}

// the pool of a pool set (ecx: pools +0, count word +6) that holds `address` (base +0x18 set, the address at most
// (slots +0 - 1) times the slot size +0x14 past it) given the slot's tag (0x9b710); 0 when the address is 0 or no
// pool holds it
uint32_t FxPools_SetSlotTag(uint32_t set, uint32_t address, uint32_t tag) {
    X86Context& ctx = *t_ctx;
    StackDepth push_esi(4);
    if (address == 0) return 0;
    StackDepth pushes(8);  // ebx, edi
    const uint32_t begin = at<uint32_t>(set, 0);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(set, 6))) * 4;
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t pool = at<uint32_t>(p, 0);
        const uint32_t base = at<uint32_t>(pool, 0x18);
        ctx.ecx = base;
        ctx.edx = p;
        if (base == 0 || int32_t(address - base) < 0) continue;
        const uint32_t room = (at<uint32_t>(pool, 0) - 1) * at<uint32_t>(pool, 0x14) - address + base;
        if (int32_t(room) < 0) continue;
        return CallRegs(0x0009B710, {{&X86Context::eax, pool}, {&X86Context::ecx, pool}, {&X86Context::edx, p},
                                     {&X86Context::ebx, room}, {&X86Context::esi, address}, {&X86Context::edi, end}},
                        {address, tag});
    }
    return 0;
}

// an emitter set (ecx) set up for `count` emitters: made the current one (0x909f60), its count (+0) and its pointer
// vector (+4) reserved (0x9f4c0); the global system pool (0x2c bytes of the allocator, 0x909f64) made: its pool
// (+8) set up (0x9b6e0), `count` systems (0x9f1d0, aligned 16; +0, count +4) and their slots (0x9b9d0); eax the set
void FxEmitters_Init(uint32_t set, uint32_t count) {
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    title_global<uint32_t>(0x00909F60) = set;
    at<uint32_t>(set, 4) = 0;
    at<uint16_t>(set, 8) = 0;
    at<uint16_t>(set, 0xA) = 0;
    at<uint32_t>(set, 0) = count;
    CallRegs(0x0009F4C0, {{&X86Context::ecx, set + 4}, {&X86Context::ebx, count}, {&X86Context::ebp, 0},
                          {&X86Context::edi, set}},
             {count});
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t pool = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                                   {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc},
                                    {&X86Context::ebx, count}, {&X86Context::ebp, 0}, {&X86Context::edi, set}},
                                   {0x2C, 4});
    if (pool == 0) return;
    const uint32_t slots = pool + 8;
    title_global<uint32_t>(0x00909F64) = pool;
    CallRegs(0x0009B6E0, {{&X86Context::eax, pool}, {&X86Context::ecx, slots}, {&X86Context::ebx, count},
                          {&X86Context::ebp, slots}, {&X86Context::esi, pool}, {&X86Context::edi, set}},
             {0});
    at<uint32_t>(pool, 4) = count;
    const uint32_t systems = CallRegs(0x0009F1D0, {{&X86Context::ebx, count}, {&X86Context::ebp, slots},
                                                   {&X86Context::esi, pool}, {&X86Context::edi, set}},
                                      {count, 0x10});
    at<uint32_t>(pool, 0) = systems;
    CallRegs(0x0009B9D0, {{&X86Context::eax, systems}, {&X86Context::ecx, slots}, {&X86Context::ebx, count},
                          {&X86Context::ebp, slots}, {&X86Context::esi, pool}, {&X86Context::edi, set}},
             {count, 0xD0, systems});
}

// a pointer vector (ecx: data +0, words +4, +6) emptied: each object deleted (its table +0xc with 0) and given back
// to the allocator (its table +8), +8 cleared, the data given back with the allocator's flag (0x909948) off around
// it; eax 0
void apsPtrVector_DeleteAll(uint32_t vec) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const uint32_t begin = at<uint32_t>(vec, 0);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(vec, 6))) * 4;
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t obj = at<uint32_t>(p, 0);
        if (obj == 0) continue;
        const uint32_t table = at<uint32_t>(obj, 0);
        CallRegs(at<uint32_t>(table, 0xC), {{&X86Context::ecx, obj}, {&X86Context::edx, table}, {&X86Context::ebx, vec},
                                           {&X86Context::ebp, end}, {&X86Context::esi, obj}, {&X86Context::edi, p}},
                 {0});
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::ecx, alloc}, {&X86Context::ebx, vec},
                                                          {&X86Context::ebp, end}, {&X86Context::esi, obj},
                                                          {&X86Context::edi, p}},
                 {obj});
    }
    ctx.ecx = at<uint32_t>(vec, 0);
    at<uint32_t>(vec, 8) = 0;
    ctx.eax = 0;
    if (ctx.ecx == 0) return;
    const uint32_t flag = title_global<uint32_t>(0x00909948);
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    title_global<uint32_t>(0x00909948) = 0;
    CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(vec, 0)}, {&X86Context::ecx, alloc},
                                                      {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                      {&X86Context::ebx, vec}, {&X86Context::esi, flag}},
             {at<uint32_t>(vec, 0)});
    title_global<uint32_t>(0x00909948) = flag;
    at<uint32_t>(vec, 0) = 0;
    at<uint16_t>(vec, 4) = 0;
    at<uint16_t>(vec, 6) = 0;
    ctx.eax = 0;
}

// whether a point lies inside a sphere domain (ecx: centre +0x10, radius +0x1c): the centre less the point (the point
// with its first value again as the fourth, both through 16-byte aligned locals) squared and summed against the
// radius squared; with `axis` 1 or 2, a point whose centre-to-point difference along y or z is above 0 is outside.
// edx the centre's third value, xmm0 to xmm2 as the code leaves them
uint32_t FxSphereDomain_WithinAxis(uint32_t domain, uint32_t point, int axis) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, Lp = A - 0x20, Lc = A - 0x10;
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(Lc + i, at<uint32_t>(domain, 0x10 + i));
    kernel::W32(Lp + 8, at<uint32_t>(point, 8));
    kernel::W32(Lp + 0xC, at<uint32_t>(point, 0));
    kernel::W32(Lp + 4, at<uint32_t>(point, 4));
    kernel::W32(Lp + 0, at<uint32_t>(point, 0));
    ctx.edx = at<uint32_t>(domain, 0x18);
    X86Xmm d;
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[1].u[i] = kernel::R32(Lp + i * 4);
        float v = std::bit_cast<float>(kernel::R32(Lc + i * 4));
        v = v - ctx.xmm[1].f[i];
        d.f[i] = v;
    }
    if (axis != 0) {
        for (uint32_t i = 0; i < 4; i++) kernel::W32(Lc + i * 4, d.u[i]);
        ctx.xmm[1].f[0] = d.f[axis];
        ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
        if (d.f[axis] > g(0x0083EAFC)) {
            ctx.xmm[0] = d;
            return 0;
        }
    }
    for (uint32_t i = 0; i < 4; i++) {
        float v = d.f[i];
        v = v * v;
        d.f[i] = v;
    }
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].f[i] = d.f[1];
    float s = d.f[0];
    s = s + d.f[1];
    s = s + d.f[2];
    d.f[0] = s;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(Lc + i * 4, d.u[i]);
    const float r = at<float>(domain, 0x1C);
    float r2 = r;
    r2 = r2 * r;
    ctx.xmm[0].f[0] = r;
    ctx.xmm[1].f[0] = r2;
    for (uint32_t i = 1; i < 4; i++) ctx.xmm[0].u[i] = ctx.xmm[1].u[i] = 0;
    return r2 > s ? 1 : 0;
}

// an emitter table of `count` entries (0x2c bytes each) from the allocator (its table +4, the allocator's flag
// 0x909948 off around it), each entry cleared; 0 when out of memory, ecx and edx the end otherwise
uint32_t FxEmitterTable_New(uint32_t count) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t size = count * 0x2C;
    const uint32_t flag = title_global<uint32_t>(0x00909948);
    title_global<uint32_t>(0x00909948) = 0;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::ecx, alloc},
                                                                         {&X86Context::ebx, 0},
                                                                         {&X86Context::esi, size},
                                                                         {&X86Context::edi, flag}},
                                {size, 4});
    title_global<uint32_t>(0x00909948) = flag;
    if (p == 0) return 0;
    const uint32_t end = size + p;
    uint32_t e = p;
    for (; e != end; e += 0x2C)
        if (e != 0)
            for (uint32_t i = 0; i < 0x2C; i += 4) at<uint32_t>(e, i) = 0;
    ctx.ecx = e;
    ctx.edx = end;
    return p;
}

// an emitter set's (ecx: emitters +4, count word +0xa) emitters freed, from the first to the end as it was at the
// start: each one stopped (0x971a0 with 0), given back to the global system pool's (0x909f64) slots (0x9b770), its
// index (+0xac) set to -1, the last emitter moved into its index when more than one is left (with that index), and
// the count lowered; eax the end
uint32_t FxEmitters_FreeAll(uint32_t set) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth pushes(12);  // ecx (the local), ebp, edi
    const uint32_t begin = at<uint32_t>(set, 4);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(set, 0xA))) * 4;
    kernel::W32(entry - 4, end);
    if (begin == end) return end;
    StackDepth pushes2(8);  // ebx, esi
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t e = at<uint32_t>(p, 0);
        const uint32_t index = uint32_t(int32_t(at<int16_t>(e, 0xAC)));
        CallRegs(0x000971A0, {{&X86Context::ecx, e}, {&X86Context::ebx, index}, {&X86Context::ebp, p},
                              {&X86Context::esi, e}, {&X86Context::edi, set}},
                 {0});
        CallRegs(0x0009B770, {{&X86Context::ecx, title_global<uint32_t>(0x00909F64) + 8}, {&X86Context::ebx, index},
                              {&X86Context::ebp, p}, {&X86Context::esi, e}, {&X86Context::edi, set}},
                 {e});
        at<uint16_t>(e, 0xAC) = 0xFFFF;
        if (at<int16_t>(set, 0xA) > 1) {
            const uint32_t n = uint32_t(int32_t(at<int16_t>(set, 0xA)));
            ctx.edx = at<uint32_t>(at<uint32_t>(set, 4) + n * 4, uint32_t(-4));
            at<uint32_t>(at<uint32_t>(set, 4), index * 4) = ctx.edx;
            ctx.ecx = at<uint32_t>(at<uint32_t>(set, 4), index * 4);
            at<uint16_t>(ctx.ecx, 0xAC) = uint16_t(index);
        }
        const uint16_t c = at<uint16_t>(set, 0xA);
        if (c != 0) at<uint16_t>(set, 0xA) = uint16_t(c - 1);
    }
    return end;
}

// a stage table of `count` stages (0x3c bytes each) from the allocator (its table +4, the allocator's flag 0x909948
// off around it), each stage set up: +0 0xa, +4 0x83eb34, +8 the largest float (0x7c5000), +0xc 1, +0x10 and +0x14
// 0, its vertex format (+0x18) set up (0xa0840); eax the table or 0
uint32_t FxStageTable_New(uint32_t count) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    const uint32_t size = count * 0x3C;
    const uint32_t flag = title_global<uint32_t>(0x00909948);
    title_global<uint32_t>(0x00909948) = 0;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::ecx, alloc},
                                                                         {&X86Context::ebp, 0},
                                                                         {&X86Context::esi, size},
                                                                         {&X86Context::edi, flag}},
                                {size, 4});
    title_global<uint32_t>(0x00909948) = flag;
    if (p == 0) return 0;
    const uint32_t end = size + p;
    for (uint32_t e = p; e != end; e += 0x3C) {
        ctx.edx = e + 0x3C;
        if (e == 0) continue;
        at<float>(e, 4) = g(0x0083EB34);
        ctx.xmm[0].f[0] = g(0x007C5000);
        ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        at<uint32_t>(e, 0) = 0xA;
        at<float>(e, 8) = ctx.xmm[0].f[0];
        at<uint32_t>(e, 0xC) = 1;
        at<uint32_t>(e, 0x10) = 0;
        at<uint32_t>(e, 0x14) = 0;
        CallRegs(0x000A0840, {{&X86Context::ecx, e + 0x18}, {&X86Context::ebx, p}, {&X86Context::ebp, 0},
                              {&X86Context::esi, e + 8}, {&X86Context::edi, end}},
                 {});
    }
    ctx.edx = end;
    return p;
}

// a vector range (table `table`, lows +4, highs +0x10) made from 0x1c bytes of the allocator (its table +4) from
// two vectors (copied to locals first), each pair of values put in order; 0 when out of memory. xmm0 and xmm1 the
// last pair as given
uint32_t FxVectorRange_New(uint32_t table, uint32_t a, uint32_t b) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t L = entry - 0x18;
    for (uint32_t i = 0; i < 12; i += 4) {
        kernel::W32(L + i, at<uint32_t>(a, i));
        kernel::W32(L + 0xC + i, at<uint32_t>(b, i));
    }
    ctx.xmm[0].u[0] = at<uint32_t>(b, 8);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    uint32_t p;
    {
        StackDepth locals(0x18);
        p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                              {&X86Context::ecx, alloc}},
                     {0x1C, 4});
    }
    if (p == 0) return 0;
    at<uint32_t>(p, 0) = table;
    for (uint32_t k = 0; k < 3; k++) {
        const uint32_t x = kernel::R32(L + k * 4), y = kernel::R32(L + 0xC + k * 4);
        ctx.xmm[0].u[0] = x;
        ctx.xmm[1].u[0] = y;
        for (int i = 1; i < 4; i++) ctx.xmm[0].u[i] = ctx.xmm[1].u[i] = 0;
        at<uint32_t>(p, 4 + k * 4) = x;
        at<uint32_t>(p, 0x10 + k * 4) = y;
        if (std::bit_cast<float>(x) > std::bit_cast<float>(y)) {
            at<uint32_t>(p, 4 + k * 4) = y;
            at<uint32_t>(p, 0x10 + k * 4) = x;
        }
    }
    return p;
}

// an effect's (ecx: stages +0x50, count word +0x56) stage count set: when it shrinks (and there are stages), every
// stage's renderer (+0x10: its destructor, table +0, with 0) and action list (+0x14: 0x9ca90) destroyed and given
// back to the allocator (its table +8); the array resized (0x96df0), the most stages any effect has (0x909b90) kept,
// and the stage sizes worked out again (0x96630); eax what that leaves
uint32_t FxEffect_SetStageCount(uint32_t effect, uint32_t count) {
    StackDepth pushes(8);  // ebx, esi
    const int32_t n = int32_t(at<int16_t>(effect, 0x56));
    if (int32_t(count) < n && n > 0) {
        StackDepth pushes2(8);  // ebp, edi
        uint32_t off = 0;
        for (int32_t left = n; left != 0; left--, off += 0x3C) {
            const uint32_t stage = at<uint32_t>(effect, 0x50) + off;
            const uint32_t renderer = at<uint32_t>(stage, 0x10);
            if (renderer != 0) {
                const uint32_t table = at<uint32_t>(renderer, 0);
                CallRegs(at<uint32_t>(table, 0), {{&X86Context::eax, table}, {&X86Context::ecx, renderer},
                                                  {&X86Context::ebx, effect}, {&X86Context::ebp, uint32_t(left)},
                                                  {&X86Context::esi, stage}, {&X86Context::edi, off}},
                         {0});
                const uint32_t alloc = title_global<uint32_t>(0x008BB760);
                CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                         {{&X86Context::eax, at<uint32_t>(stage, 0x10)}, {&X86Context::ecx, alloc},
                          {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::ebx, effect},
                          {&X86Context::ebp, uint32_t(left)}, {&X86Context::esi, stage}, {&X86Context::edi, off}},
                         {at<uint32_t>(stage, 0x10)});
            }
            const uint32_t list = at<uint32_t>(stage, 0x14);
            if (list != 0) {
                CallRegs(0x0009CA90, {{&X86Context::ecx, list}, {&X86Context::ebx, effect},
                                      {&X86Context::ebp, uint32_t(left)}, {&X86Context::esi, stage},
                                      {&X86Context::edi, off}},
                         {});
                const uint32_t alloc = title_global<uint32_t>(0x008BB760);
                CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                         {{&X86Context::eax, at<uint32_t>(stage, 0x14)}, {&X86Context::ecx, alloc},
                          {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::ebx, effect},
                          {&X86Context::ebp, uint32_t(left)}, {&X86Context::esi, stage}, {&X86Context::edi, off}},
                         {at<uint32_t>(stage, 0x14)});
            }
        }
    }
    CallRegs(0x00096DF0, {{&X86Context::ecx, effect + 0x50}, {&X86Context::ebx, effect}, {&X86Context::esi, count}},
             {count});
    if (int32_t(count) > int32_t(title_global<uint32_t>(0x00909B90))) title_global<uint32_t>(0x00909B90) = count;
    return CallRegs(0x00096630, {{&X86Context::ecx, effect}, {&X86Context::ebx, effect}, {&X86Context::esi, count}}, {});
}

// a block given back to the pool of a pool set (ecx: pools +0, count word +6) that holds it (as in
// FxPools_SetSlotTag): its slot (index (address - base) / slot size) put at the head of the pool's free list
// (+0x20, the slot's word +2 the old head), its owner bits and in-use byte cleared and the use count (+4) lowered;
// 1, or 0 when the address is 0 or no pool holds it
uint32_t FxPools_Release(uint32_t set, uint32_t address) {
    X86Context& ctx = *t_ctx;
    if (address == 0) return 0;
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t begin = at<uint32_t>(set, 0);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(set, 6))) * 4;
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t pool = at<uint32_t>(p, 0);
        const uint32_t base = at<uint32_t>(pool, 0x18);
        ctx.ecx = pool;
        ctx.edx = p + 4;
        if (base == 0 || int32_t(address - base) < 0) continue;
        const uint32_t room = (at<uint32_t>(pool, 0) - 1) * at<uint32_t>(pool, 0x14) - address + base;
        if (int32_t(room) < 0) continue;
        const int32_t index = int32_t(address - at<uint32_t>(pool, 0x18)) / int32_t(at<uint32_t>(pool, 0x14));
        const uint32_t table = at<uint32_t>(pool, 0x1C);
        at<uint16_t>(table + uint32_t(index) * 8, 2) = at<uint16_t>(pool, 0x20);
        const uint32_t slot = table + uint32_t(index) * 8;
        at<uint16_t>(pool, 0x20) = uint16_t(index);
        at<uint32_t>(slot, 4) &= 0xFF000000u;
        at<uint8_t>(slot, 7) = 0;
        at<uint32_t>(pool, 4) -= 1;
        ctx.edx = slot;
        return 1;
    }
    ctx.edx = end;
    return 0;
}

// the particle library set up: the global pool set (0x1c bytes, 0x909f08: its array reserved for 10 (0x9f4c0) and
// resized to none (0x9c620), its totals cleared), the random state (4 bytes, table 0x7c5fc0, 0x909f04, also kept in
// 0x90993c), the emitter set (0xc bytes, 0x9f250 with the count 0x8bb864) and the system pool (0x951c0 with the
// count 0x8bb866); eax what the last leaves, ecx that count
uint32_t FX_InitParticleLibrary() {
    X86Context& ctx = *t_ctx;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    uint32_t p2;
    {
        StackDepth pushes(8);  // esi, edi
        const uint32_t set = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                                      {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc}}, {0x1C, 4});
        if (set != 0) {
            title_global<uint32_t>(0x00909F08) = set;
            at<uint32_t>(set, 0) = 0;
            at<uint16_t>(set, 4) = 0;
            at<uint16_t>(set, 6) = 0;
            CallRegs(0x0009F4C0, {{&X86Context::ecx, set}, {&X86Context::esi, set}, {&X86Context::edi, 0}}, {10});
            CallRegs(0x0009C620, {{&X86Context::ecx, set}, {&X86Context::esi, set}, {&X86Context::edi, 0}}, {0});
            at<uint32_t>(set, 0x18) = 0;
            at<uint32_t>(set, 0x14) = 0;
            at<uint32_t>(set, 0xC) = 0;
            at<uint32_t>(set, 0x10) = 0;
            at<uint32_t>(set, 8) = 0;
        }
        const uint32_t a2 = title_global<uint32_t>(0x008BB760);
        const uint32_t rnd = CallRegs(at<uint32_t>(at<uint32_t>(a2, 0), 4),
                                      {{&X86Context::ecx, a2}, {&X86Context::edx, at<uint32_t>(a2, 0)},
                                       {&X86Context::esi, set}, {&X86Context::edi, 0}},
                                      {4, 4});
        if (rnd != 0) {
            title_global<uint32_t>(0x00909F04) = rnd;
            at<uint32_t>(rnd, 0) = 0x007C5FC0;
        }
        title_global<uint32_t>(0x0090993C) = title_global<uint32_t>(0x00909F04);
        const uint32_t a3 = title_global<uint32_t>(0x008BB760);
        p2 = CallRegs(at<uint32_t>(at<uint32_t>(a3, 0), 4),
                      {{&X86Context::eax, title_global<uint32_t>(0x00909F04)}, {&X86Context::ecx, a3},
                       {&X86Context::edx, at<uint32_t>(a3, 0)}, {&X86Context::esi, set}, {&X86Context::edi, 0}},
                      {0xC, 4});
    }
    if (p2 != 0)
        CallRegs(0x0009F250, {{&X86Context::eax, p2}, {&X86Context::ecx, p2}},
                 {uint32_t(int32_t(title_global<int16_t>(0x008BB864)))});
    const uint32_t n = uint32_t(int32_t(title_global<int16_t>(0x008BB866)));
    const uint32_t r = CallRegs(0x000951C0, {{&X86Context::edx, n}}, {n});
    ctx.ecx = kernel::R32(ctx.esp - 4);
    ctx.edx = n;
    return r;
}

// a log (ecx) set up as the current one (0x909908): no lines (+0), its eight lines (0x104 bytes each, 0x820 bytes of
// the allocator, +4) each with code 0 and empty text; eax the log
void FxLog_Init(uint32_t log) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // ebx, esi
    title_global<uint32_t>(0x00909908) = log;
    at<uint32_t>(log, 0) = 0;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t lines = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                                    {{&X86Context::eax, at<uint32_t>(alloc, 0)}, {&X86Context::ecx, alloc},
                                     {&X86Context::ebx, 0}, {&X86Context::esi, log}},
                                    {0x820, 4});
    for (uint32_t k = 0; k < 8; k++) {
        const uint32_t e = lines + k * 0x104;
        ctx.ecx = e;
        if (e == 0) continue;
        at<uint32_t>(e, 0) = 0;
        at<uint8_t>(e, 4) = 0;
    }
    at<uint32_t>(log, 4) = lines;
    ctx.eax = log;
}

// an action's (ecx) pointer vector (+0xc, count word +0x12) compacted: its non-null entries pushed (0x9f570) onto a
// local vector, the vector emptied (0x9c620 with 0), the kept entries pushed back and the local's data given back to
// the allocator (its table +8, the allocator's flag 0x909948 off around it); eax what the last call leaves
uint32_t FxAction_Compact(uint32_t action) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t temp = entry - 8;
    StackDepth frame(8 + 16);  // the local vector, ebx, ebp, esi, edi
    const uint32_t vec = action + 0xC;
    const uint32_t begin = at<uint32_t>(action, 0xC);
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(action, 0x12))) * 4;
    uint32_t data = 0, eax = ctx.eax;
    kernel::W32(temp, 0);
    kernel::W32(temp + 4, 0);
    for (uint32_t p = begin; p != end; p += 4) {
        if (at<uint32_t>(p, 0) == 0) continue;
        eax = CallRegs(0x0009F570, {{&X86Context::ecx, temp}, {&X86Context::ebx, data}, {&X86Context::ebp, end},
                                    {&X86Context::esi, p}, {&X86Context::edi, vec}},
                       {p});
        data = kernel::R32(temp);
    }
    eax = CallRegs(0x0009C620, {{&X86Context::ecx, vec}, {&X86Context::ebx, data}, {&X86Context::ebp, end},
                                {&X86Context::esi, end}, {&X86Context::edi, vec}},
                   {0});
    const uint32_t kept = uint32_t(int32_t(int16_t(kernel::R32(temp + 4) >> 16)));
    const uint32_t kend = data + kept * 4;
    for (uint32_t p = data; p != kend; p += 4) {
        if (at<uint32_t>(p, 0) == 0) continue;
        eax = CallRegs(0x0009F570, {{&X86Context::ecx, vec}, {&X86Context::edx, kept}, {&X86Context::ebx, data},
                                    {&X86Context::ebp, kend}, {&X86Context::esi, p}, {&X86Context::edi, vec}},
                       {p});
    }
    if (data == 0) return eax;
    const uint32_t flag = title_global<uint32_t>(0x00909948);
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    title_global<uint32_t>(0x00909948) = 0;
    eax = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                            {&X86Context::ecx, alloc}, {&X86Context::ebx, data},
                                                            {&X86Context::ebp, kend}, {&X86Context::esi, flag},
                                                            {&X86Context::edi, vec}},
                   {data});
    title_global<uint32_t>(0x00909948) = flag;
    return eax;
}

// a pointer vector (ecx: data +0, capacity and count words +4, +6) given room for `capacity`: a new block from the
// allocator (its table +4, the allocator's flag 0x909948 off around it) with the pointers copied and the old block
// given back; 1, or 0 when out of memory
uint32_t apsPtrVector_Reserve(uint32_t vec, uint32_t capacity) {
    StackDepth push_esi(4);
    if (!(int32_t(capacity) > int32_t(at<int16_t>(vec, 4)))) return 1;
    StackDepth pushes(12);  // ebx, ebp, edi
    const int32_t count = int32_t(at<int16_t>(vec, 6));
    const uint32_t flag = title_global<uint32_t>(0x00909948);
    title_global<uint32_t>(0x00909948) = 0;
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t p = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4),
                                {{&X86Context::eax, capacity << 2}, {&X86Context::ecx, alloc},
                                 {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::ebx, uint32_t(count)},
                                 {&X86Context::ebp, flag}, {&X86Context::esi, vec}},
                                {capacity << 2, 4});
    title_global<uint32_t>(0x00909948) = flag;
    if (p == 0) return 0;
    for (int32_t i = 0; i < count; i++) at<uint32_t>(p, uint32_t(i) * 4) = at<uint32_t>(at<uint32_t>(vec, 0), uint32_t(i) * 4);
    if (at<uint32_t>(vec, 0) != 0) {
        const uint32_t f2 = title_global<uint32_t>(0x00909948);
        const uint32_t a2 = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        CallRegs(at<uint32_t>(at<uint32_t>(a2, 0), 8), {{&X86Context::eax, at<uint32_t>(a2, 0)}, {&X86Context::ecx, a2},
                                                       {&X86Context::edx, at<uint32_t>(vec, 0)},
                                                       {&X86Context::ebx, uint32_t(count)}, {&X86Context::ebp, f2},
                                                       {&X86Context::esi, vec}, {&X86Context::edi, p}},
                 {at<uint32_t>(vec, 0)});
        title_global<uint32_t>(0x00909948) = f2;
        at<uint32_t>(vec, 0) = 0;
        at<uint16_t>(vec, 4) = 0;
        at<uint16_t>(vec, 6) = 0;
    }
    at<uint16_t>(vec, 4) = uint16_t(capacity);
    at<uint32_t>(vec, 0) = p;
    at<uint16_t>(vec, 6) = uint16_t(count);
    return 1;
}

// a vector turned by a matrix's three rows (through 16-byte aligned locals): row 0 times x plus row 1 times y plus
// row 2 times z, its fourth lane replaced by the first of 0x7c6c70, into `out`; eax `out`, ecx and edx the third
// row's last two values
void FxMatrix_RotateVector(uint32_t out, uint32_t m, uint32_t v) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x30;
    for (uint32_t i = 0; i < 0x30; i += 4) kernel::W32(L + i, at<uint32_t>(m, i));
    X86Xmm r, y;
    const float vx = at<float>(v, 0), vy = at<float>(v, 4), vz = at<float>(v, 8);
    for (uint32_t i = 0; i < 4; i++) {
        float a = std::bit_cast<float>(kernel::R32(L + i * 4));
        a = a * vx;
        float b = std::bit_cast<float>(kernel::R32(L + 0x10 + i * 4));
        b = b * vy;
        float c = std::bit_cast<float>(kernel::R32(L + 0x20 + i * 4));
        c = c * vz;
        y.f[i] = b;
        a = a + b;
        a = a + c;
        r.f[i] = a;
    }
    const uint32_t c0 = title_global<uint32_t>(0x007C6C70);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = title_global<uint32_t>(0x007C6C70 + i * 4);
    ctx.xmm[2].u[0] = r.u[2];
    ctx.xmm[2].u[1] = r.u[2];
    ctx.xmm[2].u[2] = c0;
    ctx.xmm[2].u[3] = c0;
    ctx.xmm[3] = y;
    r.u[3] = c0;
    ctx.xmm[0] = r;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = r.u[i];
    ctx.eax = out;
    ctx.ecx = at<uint32_t>(m, 0x28);
    ctx.edx = at<uint32_t>(m, 0x2C);
}

// a stage of an effect (ecx: stages +0x50, 0x3c bytes each) set: its count (+0), two floats (+4, +8), flag 2 of +0xc
// from `flag`, its renderer (+0x10) and action list (+0x14), the old ones destroyed (the renderer's table +0 with 0,
// 0x9ca90) and given back to the allocator (its table +8); the stage sizes worked out again (0x96630)
uint32_t FxEffect_SetStage(uint32_t effect, uint32_t index, uint32_t count, uint32_t a, uint32_t b, uint32_t renderer,
                           uint32_t list, uint32_t flag) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(8);  // esi, edi
    const uint32_t off = index * 0x3C;
    at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 0) = count;
    at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 4) = a;
    ctx.xmm[0].u[0] = b;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 8) = b;
    const uint32_t s = at<uint32_t>(effect, 0x50) + off;
    at<uint32_t>(s, 0xC) = (flag != 0 ? 2u : 0u) | (at<uint32_t>(s, 0xC) & ~2u);
    const uint32_t old = at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 0x10);
    if (old != 0) {
        const uint32_t table = at<uint32_t>(old, 0);
        CallRegs(at<uint32_t>(table, 0), {{&X86Context::ecx, old}, {&X86Context::edx, table}, {&X86Context::esi, off},
                                          {&X86Context::edi, effect}},
                 {0});
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        const uint32_t r = at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 0x10);
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::ecx, alloc}, {&X86Context::edx, r},
                                                          {&X86Context::esi, off}, {&X86Context::edi, effect}},
                 {r});
    }
    at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 0x10) = renderer;
    const uint32_t stages = at<uint32_t>(effect, 0x50);
    if (at<uint32_t>(stages + off, 0x14) != 0) {
        CallRegs(0x0009CA90, {{&X86Context::eax, stages}, {&X86Context::ecx, at<uint32_t>(stages + off, 0x14)},
                              {&X86Context::edx, stages}, {&X86Context::esi, off}, {&X86Context::edi, effect}},
                 {});
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        const uint32_t l = at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 0x14);
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, l}, {&X86Context::ecx, alloc},
                                                          {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::esi, off}, {&X86Context::edi, effect}},
                 {l});
    }
    at<uint32_t>(at<uint32_t>(effect, 0x50) + off, 0x14) = list;
    return CallRegs(0x00096630, {{&X86Context::ecx, effect}, {&X86Context::esi, off}, {&X86Context::edi, effect}}, {});
}

// an effect definition (ecx) released: each stage's renderer and action list destroyed and given back (as in
// FxEffectStage_Release), then the emitter table (+0x58) and the stage table (+0x50) given back to the allocator
// with its flag (0x909948) off around each and cleared; eax what the last free leaves
uint32_t FxEffectDef_Release(uint32_t def) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth pushes(16);  // ecx (the local), ebp, esi, edi
    uint32_t eax = uint32_t(int32_t(at<int16_t>(def, 0x56)));
    if (int32_t(eax) > 0) {
        StackDepth push_ebx(4);
        kernel::W32(entry - 4, eax);
        for (uint32_t off = 0;; off += 0x3C) {
            const uint32_t stage = at<uint32_t>(def, 0x50) + off;
            const uint32_t renderer = at<uint32_t>(stage, 0x10);
            if (renderer != 0) {
                const uint32_t table = at<uint32_t>(renderer, 0);
                CallRegs(at<uint32_t>(table, 0), {{&X86Context::eax, table}, {&X86Context::ecx, renderer},
                                                  {&X86Context::ebx, off}, {&X86Context::ebp, 0},
                                                  {&X86Context::esi, stage}, {&X86Context::edi, def}},
                         {0});
                const uint32_t alloc = title_global<uint32_t>(0x008BB760);
                CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                         {{&X86Context::eax, at<uint32_t>(stage, 0x10)}, {&X86Context::ecx, alloc},
                          {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::ebx, off}, {&X86Context::ebp, 0},
                          {&X86Context::esi, stage}, {&X86Context::edi, def}},
                         {at<uint32_t>(stage, 0x10)});
            }
            const uint32_t list = at<uint32_t>(stage, 0x14);
            if (list != 0) {
                CallRegs(0x0009CA90, {{&X86Context::ecx, list}, {&X86Context::ebx, off}, {&X86Context::ebp, 0},
                                      {&X86Context::esi, stage}, {&X86Context::edi, def}},
                         {});
                const uint32_t alloc = title_global<uint32_t>(0x008BB760);
                CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8),
                         {{&X86Context::eax, at<uint32_t>(stage, 0x14)}, {&X86Context::ecx, alloc},
                          {&X86Context::edx, at<uint32_t>(alloc, 0)}, {&X86Context::ebx, off}, {&X86Context::ebp, 0},
                          {&X86Context::esi, stage}, {&X86Context::edi, def}},
                         {at<uint32_t>(stage, 0x14)});
            }
            eax = kernel::R32(entry - 4) - 1;
            kernel::W32(entry - 4, eax);
            if (eax == 0) break;
        }
    }
    for (uint32_t field : {0x58u, 0x50u}) {
        if (at<uint32_t>(def, field) == 0) continue;
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        eax = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(def, field)},
                                                                {&X86Context::ecx, alloc},
                                                                {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                                {&X86Context::ebp, 0}, {&X86Context::esi, flag},
                                                                {&X86Context::edi, def}},
                       {at<uint32_t>(def, field)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(def, field) = 0;
        at<uint16_t>(def, field + 4) = 0;
        at<uint16_t>(def, field + 6) = 0;
    }
    (void)ctx;
    return eax;
}

// an array of 16-byte entries (ecx: data +0, capacity and count words +4, +6) given room for `capacity`: a new array
// (0x29a40 with the count) with the entries copied and the old data given back to the allocator (its table +8, the
// allocator's flag 0x909948 off around it); 1, or 0 when out of memory. ecx the array when nothing was needed, else
// the count (kept in the slot of the pushed ecx)
uint32_t FxArray16_Reserve(uint32_t array, uint32_t capacity) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    StackDepth pushes(8);  // ecx (the local), esi
    kernel::W32(entry - 4, array);
    if (!(int32_t(capacity) > int32_t(at<int16_t>(array, 4)))) {
        ctx.ecx = kernel::R32(entry - 4);
        return 1;
    }
    StackDepth pushes2(8);  // ebx, edi
    const uint32_t count = uint32_t(int32_t(at<int16_t>(array, 6)));
    kernel::W32(entry - 4, count);
    const uint32_t p = CallRegs(0x00029A40, {{&X86Context::eax, capacity}, {&X86Context::ecx, array},
                                             {&X86Context::ebx, count}, {&X86Context::esi, array}},
                                {capacity, count});
    if (p == 0) {
        ctx.ecx = kernel::R32(entry - 4);
        return 0;
    }
    StackDepth push_ebp(4);
    for (uint32_t i = 0; int32_t(i) < int32_t(count); i++)
        for (uint32_t k = 0; k < 16; k += 4) at<uint32_t>(p, i * 16 + k) = at<uint32_t>(at<uint32_t>(array, 0), i * 16 + k);
    if (at<uint32_t>(array, 0) != 0) {
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(array, 0)},
                                                          {&X86Context::ecx, alloc},
                                                          {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::ebx, count}, {&X86Context::ebp, flag},
                                                          {&X86Context::esi, array}, {&X86Context::edi, p}},
                 {at<uint32_t>(array, 0)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(array, 0) = 0;
        at<uint16_t>(array, 4) = 0;
        at<uint16_t>(array, 6) = 0;
    }
    at<uint32_t>(array, 0) = p;
    at<uint16_t>(array, 6) = uint16_t(count);
    at<uint16_t>(array, 4) = uint16_t(capacity);
    ctx.ecx = kernel::R32(entry - 4);
    return 1;
}

// an effect's (ecx) view depth, on the x87 stack: its position (+0x50) through the view matrix (0x90259c, rows
// +0x150 to +0x180, through 16-byte aligned locals), the third lane; eax the view's +0x180, ecx and edx its +0x188
// and +0x18c, xmm0 to xmm3 as the code leaves them
void FxEffect_ViewDepth(uint32_t effect) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x50;
    const uint32_t view = title_global<uint32_t>(0x0090259C);
    for (uint32_t i = 0; i < 16; i += 4) {
        kernel::W32(L + i, at<uint32_t>(effect, 0x50 + i));
        kernel::W32(L + 0x10 + i, at<uint32_t>(view, 0x150 + i));
        kernel::W32(L + 0x30 + i, at<uint32_t>(view, 0x160 + i));
        kernel::W32(L + 0x40 + i, at<uint32_t>(view, 0x170 + i));
        kernel::W32(L + 0x20 + i, at<uint32_t>(view, 0x180 + i));
    }
    auto lane = [&](uint32_t base, uint32_t i) { return std::bit_cast<float>(kernel::R32(L + base + i * 4)); };
    const float px = lane(0, 0), py = lane(0, 1), pz = lane(0, 2);
    X86Xmm sum, b, c;
    for (uint32_t i = 0; i < 4; i++) {
        float a = lane(0x10, i);
        a = a * px;
        float s = lane(0x20, i);
        s = s + a;
        float y = lane(0x30, i);
        y = y * py;
        float z = lane(0x40, i);
        z = z * pz;
        s = s + y;
        s = s + z;
        sum.f[i] = s;
        b.f[i] = y;
        c.f[i] = z;
    }
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L + 0x40 + i * 4, sum.u[i]);
    ctx.xmm[0] = c;
    ctx.xmm[1] = sum;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].f[i] = pz;
    ctx.xmm[3] = b;
    ctx.eax = view + 0x180;
    ctx.ecx = at<uint32_t>(view, 0x188);
    ctx.edx = at<uint32_t>(view, 0x18C);
    x87_push(ctx, double(sum.f[2]));
}

// an op (ecx) added to the draw list: when its sphere (the fourth argument, copied to a 16-byte aligned local) is in
// view (0x29200 with its radius), a node (0x90 bytes from the frame's buffer 0x9025a8, aligned 16; table `node_table`,
// +0x7c 0, +0x80 the op) set up (0x9ef90, its depth on the x87 stack) and added to the scene (0x9e490); 1, 0 when out
// of view, 2 when the buffer gives no node
uint32_t FxOp_AddToList(uint32_t op, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t sphere, uint32_t a4, uint32_t a5,
                        uint32_t node_table) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, L = A - 0x10;
    kernel::W32(A - 0x18, ctx.ebx);
    kernel::W32(A - 0x1C, ctx.esi);
    kernel::W32(A - 0x20, ctx.edi);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L + i, at<uint32_t>(sphere, i));
    ctx.ebp = entry - 4;
    ctx.esp = A - 0x20;
    const uint32_t radius = at<uint32_t>(sphere, 0xC);
    const uint32_t seen = CallRegs(0x00029200, {{&X86Context::eax, radius}, {&X86Context::ecx, L},
                                                {&X86Context::edx, radius}, {&X86Context::ebx, sphere},
                                                {&X86Context::edi, op}},
                                   {L, radius});
    auto leave = [&](uint32_t r) {
        ctx.esp = entry;
        ctx.ebp = saved_ebp;
        return r;
    };
    if ((seen & 0xFF) == 0) return leave(0);
    const uint32_t node = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    ctx.edx = node + 0x90;
    title_global<uint32_t>(0x009025A8) = node + 0x90;
    if (node == 0) return leave(2);
    at<uint32_t>(node, 0x7C) = 0;
    at<uint32_t>(node, 0) = node_table;
    at<uint32_t>(node, 0x80) = op;
    const uint32_t r = CallRegs(0x0009EF90, {{&X86Context::eax, a1}, {&X86Context::ecx, op}, {&X86Context::edx, a2},
                                             {&X86Context::ebx, sphere}, {&X86Context::esi, node},
                                             {&X86Context::edi, op}},
                                {node, a0, a1, a2, sphere, a4, a5});
    const uint32_t depth = std::bit_cast<uint32_t>(float(X87_ST(0)));
    x87_pop(ctx);
    kernel::W32(A - 0x14, depth);
    CallRegs(0x0009E490, {{&X86Context::eax, r}, {&X86Context::ecx, op}, {&X86Context::edx, depth},
                          {&X86Context::ebx, sphere}, {&X86Context::esi, node}, {&X86Context::edi, op}},
             {node, depth});
    return leave(1);
}

// an action (ecx) destroyed: its table set to the base one (0x7c6220), each object of its pointer vector (+0xc,
// count word +0x12) destroyed (its table +0 with 0) and given back to the allocator (its table +8); the vector's data
// (+0xc) and then the data at +4 given back with the allocator's flag (0x909948) off around each, their words
// cleared. eax the last free's result, or the vector's end
uint32_t FxAction_Destroy(uint32_t action) {
    const uint32_t entry = t_ctx->esp;
    StackDepth pushes(20);  // ecx (the local), ebx, ebp, esi, edi
    const uint32_t begin = at<uint32_t>(action, 0xC);
    at<uint32_t>(action, 0) = 0x007C6220;
    const uint32_t end = begin + uint32_t(int32_t(at<int16_t>(action, 0x12))) * 4;
    kernel::W32(entry - 4, end);
    uint32_t eax = end;
    for (uint32_t p = begin; p != end; p += 4) {
        const uint32_t obj = at<uint32_t>(p, 0);
        if (obj == 0) continue;
        const uint32_t table = at<uint32_t>(obj, 0);
        CallRegs(at<uint32_t>(table, 0), {{&X86Context::eax, eax}, {&X86Context::ecx, obj}, {&X86Context::edx, table},
                                         {&X86Context::ebx, p}, {&X86Context::ebp, 0}, {&X86Context::esi, action},
                                         {&X86Context::edi, obj}},
                 {0});
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::ecx, alloc}, {&X86Context::ebx, p},
                                                          {&X86Context::ebp, 0}, {&X86Context::esi, action},
                                                          {&X86Context::edi, obj}},
                 {obj});
        eax = kernel::R32(entry - 4);
    }
    for (uint32_t off : {0xCu, 0x4u}) {
        if (at<uint32_t>(action, off) == 0) continue;
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        const uint32_t data = at<uint32_t>(action, off);
        eax = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, data}, {&X86Context::ecx, alloc},
                                                                 {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                                 {&X86Context::ebx, end}, {&X86Context::ebp, 0},
                                                                 {&X86Context::esi, action}, {&X86Context::edi, flag}},
                       {data});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(action, off) = 0;
        at<uint16_t>(action, off + 4) = 0;
        at<uint16_t>(action, off + 6) = 0;
    }
    return eax;
}

// the lights of a light set (cdecl `set`) that touch a sphere (x, y, z, radius) linked into the set's list (+0x20,
// the set itself ending it): the set's ring is walked through the link at index (int8)[0x8bb993]-1; a light of kind
// (+0x28) 1 is always linked, one of kind 0 (its point +0x2c: centre +0, radius +0x24) when its distance squared to
// the sphere's centre (through a 16-byte aligned local) is not above the sum of the radii squared. eax the set,
// xmm0 to xmm4 as the code leaves them
uint32_t FxLightSet_SelectObjectLights(uint32_t set, uint32_t sphere) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, L = A - 0x10;
    StackDepth frame(entry - (A - 0x20));
    const int32_t link = int32_t(int8_t(title_global<uint8_t>(0x008BB993))) - 1;
    at<uint32_t>(set, 0x20) = set;
    uint32_t node = at<uint32_t>(set + uint32_t(link) * 4, 0);
    kernel::W32(L + 0, at<uint32_t>(sphere, 0));
    kernel::W32(L + 4, at<uint32_t>(sphere, 4));
    kernel::W32(L + 8, at<uint32_t>(sphere, 8));
    ctx.xmm[0].u[0] = at<uint32_t>(sphere, 8);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    if (node == set) return set;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[2].u[i] = kernel::R32(L + i * 4);
    while (node != set) {
        const uint32_t kind = at<uint32_t>(node, 0x28);
        bool keep = kind == 1;
        if (kind == 0) {
            const uint32_t light = at<uint32_t>(node, 0x2C);
            float r = at<float>(light, 0x24);
            r = r + at<float>(sphere, 0xC);
            X86Xmm d;
            for (uint32_t i = 0; i < 4; i++) {
                float v = at<float>(light, i * 4);
                v = v - ctx.xmm[2].f[i];
                d.f[i] = v;
            }
            for (uint32_t i = 0; i < 4; i++) {
                float v = d.f[i];
                v = v * v;
                d.f[i] = v;
            }
            for (uint32_t i = 0; i < 4; i++) ctx.xmm[3].f[i] = d.f[2];
            for (uint32_t i = 0; i < 4; i++) ctx.xmm[4].f[i] = d.f[1];
            float s = d.f[0];
            s = s + d.f[1];
            s = s + d.f[2];
            d.f[0] = s;
            for (uint32_t i = 0; i < 4; i++) kernel::W32(L + i * 4, d.u[i]);
            float r2 = r;
            r2 = r2 * r;
            ctx.xmm[1].f[0] = r;
            ctx.xmm[0].f[0] = r2;
            for (uint32_t i = 1; i < 4; i++) ctx.xmm[0].u[i] = ctx.xmm[1].u[i] = 0;
            keep = r2 >= s;
        }
        if (keep) {
            at<uint32_t>(node, 0x20) = at<uint32_t>(set, 0x20);
            at<uint32_t>(set, 0x20) = node;
        }
        node = at<uint32_t>(node + uint32_t(link) * 4, 0);
    }
    return set;
}

// the particle buffers set up for `quads` quads (0x909f34): two vertex buffers (12-byte objects of the allocator, +0
// cleared, at 0x909f20; 0x66850 with quads*96 bytes and 0x208; their data +0 at 0x909f18), and an index buffer (a
// 4-byte object, 0x909f28) of quads*12 bytes (0x7a3a0) filled from its start (0x7a400 with 0) with 0, 1, 2, 2, 1, 3
// for each quad, +4 a quad. ecx the index buffer, eax past the last index
uint32_t FxParticleBuffers_Init(uint32_t quads) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(12);  // ebx, esi, edi
    const uint32_t bytes = quads * 96;
    title_global<uint32_t>(0x00909F34) = quads;
    for (uint32_t i = 0; i < 8; i += 4) {
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        uint32_t obj = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::ecx, alloc},
                                                                         {&X86Context::ebx, bytes},
                                                                         {&X86Context::esi, i},
                                                                         {&X86Context::edi, quads}},
                                {0xC, 4});
        if (obj != 0) at<uint32_t>(obj, 0) = 0;
        title_global<uint32_t>(0x00909F20 + i) = obj;
        CallRegs(0x00066850, {{&X86Context::eax, obj}, {&X86Context::ecx, obj}, {&X86Context::ebx, bytes},
                              {&X86Context::esi, i}, {&X86Context::edi, quads}},
                 {bytes, 0x208});
        title_global<uint32_t>(0x00909F18 + i) = at<uint32_t>(title_global<uint32_t>(0x00909F20 + i), 0);
    }
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t ib = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                          {&X86Context::ecx, alloc},
                                                                          {&X86Context::ebx, bytes},
                                                                          {&X86Context::esi, 8},
                                                                          {&X86Context::edi, quads}},
                                 {4, 4});
    if (ib != 0) at<uint32_t>(ib, 0) = 0;
    const uint32_t size = quads * 12;
    title_global<uint32_t>(0x00909F28) = ib;
    CallRegs(0x0007A3A0, {{&X86Context::eax, ib}, {&X86Context::ecx, ib}, {&X86Context::ebx, bytes},
                          {&X86Context::esi, size}, {&X86Context::edi, quads}},
             {size});
    uint32_t p = CallRegs(0x0007A400, {{&X86Context::ecx, title_global<uint32_t>(0x00909F28)},
                                       {&X86Context::ebx, bytes}, {&X86Context::esi, size},
                                       {&X86Context::edi, quads}},
                          {0, size});
    uint32_t v = 0;
    for (int32_t n = int32_t(quads); n > 0; n--, v += 4) {
        static const uint16_t order[6] = {0, 1, 2, 2, 1, 3};
        for (uint32_t k = 0; k < 6; k++, p += 2) at<uint16_t>(p, 0) = uint16_t(v + order[k]);
        ctx.edx = v + 3;
    }
    ctx.ecx = title_global<uint32_t>(0x00909F28);
    return p;
}

// an effect file read from a stream (eax, ecx: set up in a local by 0x554b0, closed by 0x554e0) by FX_LoadEffectFile
// (with ebx and `name`); when that gives an effect, a slot is made for `name` (0x28eeb0, into a local) in the table
// of `owner` at +0x5c+ebx*4 (0x25150) and the effect stored in it. eax as the close leaves it
uint32_t FX_LoadEffectFromStream(uint32_t owner, uint32_t name) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t eax = ctx.eax, ecx = ctx.ecx, ebx = ctx.ebx;
    StackDepth frame(0x3C);  // 0x34 of locals, esi, edi
    const uint32_t stream = entry - 0x34, key = entry - 0x20;
    CallRegs(0x000554B0, {{&X86Context::ecx, stream}, {&X86Context::edi, name}}, {ecx, eax});
    const uint32_t effect = CallRegs(0x0023E6C0, {{&X86Context::eax, stream}, {&X86Context::edi, name}}, {name, ebx});
    uint32_t eax_left = 0;
    if (effect != 0) {
        CallRegs(0x0028EEB0, {{&X86Context::eax, name}, {&X86Context::esi, effect}, {&X86Context::edi, key}}, {});
        const uint32_t slot = CallRegs(0x00025150, {{&X86Context::eax, entry - 0x1C},
                                                     {&X86Context::ecx, kernel::R32(key)},
                                                     {&X86Context::edx, owner}, {&X86Context::esi, effect},
                                                     {&X86Context::edi, at<uint32_t>(owner + ebx * 4, 0x5C)}},
                                       {});
        at<uint32_t>(slot, 0) = effect;
        eax_left = slot;
    }
    return CallRegs(0x000554E0, {{&X86Context::eax, eax_left}, {&X86Context::ecx, stream}, {&X86Context::esi, effect}},
                    {});
}

// whether an effect definition's (ecx) stages can be reused for another's (`other`): each of its stages' sizes
// (+0x1c times +0, its stages +0x50 of 0x3c bytes, count word +0x56) put in a stack array (the stack probe 0x1f0fb0),
// and each stage of `other` given the smallest unused one not below its own size (below 0x40000000; the frame's
// argument slot holds the smallest so far), that one then marked used (-1). 1 when every stage found one, or when
// `other` is the definition itself
uint32_t FxEffectDef_CanReuseStages(uint32_t def, uint32_t other) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    if (other == def) return 1;
    const uint32_t size = (uint32_t(int32_t(at<int16_t>(def, 0x56))) * 4 + 3) & ~3u;
    const uint32_t below = entry - 0x18;  // ebp, 8 of locals, ebx, esi, edi
    kernel::W32(below - 4, 0x00096708);
    const uint32_t buf = below - size;
    if (size != 0) kernel::W32(buf - 4, 0x00096708);
    const uint32_t frame = entry - 4;
    {
        const uint32_t base = at<uint32_t>(def, 0x50);
        const uint32_t end = uint32_t(int32_t(at<int16_t>(def, 0x56))) * 0x3C + base;
        kernel::W32(frame - 8, buf);
        uint32_t d = buf;
        for (uint32_t s = base; s != end; s += 0x3C, d += 4) kernel::W32(d, at<uint32_t>(s, 0x1C) * at<uint32_t>(s, 0));
    }
    const int32_t n = int32_t(at<int16_t>(def, 0x56));
    const uint32_t base = at<uint32_t>(other, 0x50);
    const uint32_t end = uint32_t(int32_t(at<int16_t>(other, 0x56))) * 0x3C + base;
    kernel::W32(frame - 4, uint32_t(n));
    for (uint32_t s = base; s != end; s += 0x3C) {
        const int32_t need = int32_t(at<uint32_t>(s, 0x1C) * at<uint32_t>(s, 0));
        int32_t best = -1;
        kernel::W32(frame + 8, 0x40000000);
        if (n <= 0) return 0;
        for (int32_t i = 0; i < n; i++) {
            const int32_t v = int32_t(kernel::R32(buf + uint32_t(i) * 4));
            if (v < need || v >= int32_t(kernel::R32(frame + 8))) continue;
            kernel::W32(frame + 8, uint32_t(v));
            best = i;
        }
        if (best < 0) return 0;
        kernel::W32(buf + uint32_t(best) * 4, 0xFFFFFFFF);
    }
    return 1;
}

// a stage array (ecx: data +0 of 0x3c-byte stages, capacity word +4, count word +6) given `count` stages: within its
// capacity, the new stages set up as FxStageTable_New does; above it, a new table (0x96cd0) with the old stages
// copied in, the old data given back with the allocator's flag (0x909948) off around it, and the capacity set too.
// 1, or 0 when out of memory
uint32_t FxStageArray_Resize(uint32_t array, uint32_t count) {
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    if (int32_t(count) <= int32_t(at<int16_t>(array, 4))) {
        const int32_t old = int32_t(at<int16_t>(array, 6));
        if (int32_t(count) > old) {
            const uint32_t data = at<uint32_t>(array, 0);
            const uint32_t end = count * 0x3C + data;
            for (uint32_t e = uint32_t(old) * 0x3C + data; e != end; e += 0x3C) {
                if (e == 0) continue;
                at<float>(e, 4) = g(0x0083EB34);
                t_ctx->xmm[0].f[0] = g(0x007C5000);
                t_ctx->xmm[0].u[1] = t_ctx->xmm[0].u[2] = t_ctx->xmm[0].u[3] = 0;
                at<uint32_t>(e, 0) = 0xA;
                at<float>(e, 8) = t_ctx->xmm[0].f[0];
                at<uint32_t>(e, 0xC) = 1;
                at<uint32_t>(e, 0x10) = 0;
                at<uint32_t>(e, 0x14) = 0;
                CallRegs(0x000A0840, {{&X86Context::eax, 0}, {&X86Context::ecx, e + 0x18}, {&X86Context::ebx, array},
                                      {&X86Context::ebp, 1}, {&X86Context::esi, e}, {&X86Context::edi, end}},
                         {});
            }
        }
        at<uint16_t>(array, 6) = uint16_t(count);
        return 1;
    }
    const uint32_t table = CallRegs(0x00096CD0, {{&X86Context::eax, uint32_t(int32_t(at<int16_t>(array, 4)))},
                                                 {&X86Context::ecx, array}, {&X86Context::ebx, array},
                                                 {&X86Context::edi, count}},
                                    {count});
    if (table == 0) return 0;
    for (int32_t i = 0; i < int32_t(at<int16_t>(array, 6)); i++)
        for (uint32_t k = 0; k < 0x3C; k += 4)
            at<uint32_t>(table + uint32_t(i) * 0x3C, k) = at<uint32_t>(at<uint32_t>(array, 0) + uint32_t(i) * 0x3C, k);
    if (at<uint32_t>(array, 0) != 0) {
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(array, 0)},
                                                          {&X86Context::ecx, alloc},
                                                          {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::ebx, array}, {&X86Context::ebp, table},
                                                          {&X86Context::esi, flag}, {&X86Context::edi, count}},
                 {at<uint32_t>(array, 0)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(array, 0) = 0;
        at<uint16_t>(array, 4) = 0;
        at<uint16_t>(array, 6) = 0;
    }
    at<uint16_t>(array, 6) = uint16_t(count);
    at<uint16_t>(array, 4) = uint16_t(count);
    at<uint32_t>(array, 0) = table;
    return 1;
}

// four-lane SSE steps, one float operation per lane and statement
static X86Xmm PsLoad(uint32_t address) {
    X86Xmm r;
    for (uint32_t i = 0; i < 4; i++) r.u[i] = kernel::R32(address + i * 4);
    return r;
}
static X86Xmm PsSplat(const X86Xmm& a, uint32_t lane) {
    X86Xmm r;
    for (uint32_t i = 0; i < 4; i++) r.u[i] = a.u[lane];
    return r;
}
static X86Xmm PsAdd(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) {
        float v = a.f[i];
        v = v + b.f[i];
        a.f[i] = v;
    }
    return a;
}
static X86Xmm PsSub(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) {
        float v = a.f[i];
        v = v - b.f[i];
        a.f[i] = v;
    }
    return a;
}
static X86Xmm PsMul(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) {
        float v = a.f[i];
        v = v * b.f[i];
        a.f[i] = v;
    }
    return a;
}
static X86Xmm PsAndn(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) a.u[i] = ~a.u[i] & b.u[i];
    return a;
}
static X86Xmm PsXor(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) a.u[i] ^= b.u[i];
    return a;
}
static X86Xmm SsScalar(uint32_t bits) {
    X86Xmm r;
    r.u[0] = bits;
    r.u[1] = r.u[2] = r.u[3] = 0;
    return r;
}

// a point in a plane domain's frame (ecx: centre +0x10, axes +0x20 and +0x30) from two coordinates (lanes 0 and 1 of
// `uv`) into `out` with its fourth value kept; xmm0 to xmm2 as the code leaves them
static void FxDomain_PlanePoint(uint32_t domain, uint32_t out, const X86Xmm& uv, bool v_first) {
    X86Context& ctx = *t_ctx;
    const X86Xmm v = PsMul(PsLoad(domain + 0x30), PsSplat(uv, 1));
    const X86Xmm u = PsMul(PsLoad(domain + 0x20), PsSplat(uv, 0));
    X86Xmm p = PsAdd(PsLoad(domain + 0x10), u);
    p = PsAdd(p, v);
    const uint32_t keep = at<uint32_t>(out, 0xC);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(out + i * 4, p.u[i]);
    at<uint32_t>(out, 0xC) = keep;
    ctx.xmm[0] = SsScalar(keep);
    ctx.xmm[v_first ? 1 : 0] = v;
    ctx.xmm[v_first ? 0 : 1] = u;
    ctx.xmm[0] = SsScalar(keep);
    ctx.xmm[2] = p;
    ctx.eax = out;
}

// a point on a circle domain (ecx: centre +0x10, axes +0x20 and +0x30, radius +0x1c): an angle from a random number
// (seed 0x909f6c as FxLineDomain_Generate; its float through a 16-byte aligned local, less 1, times 0x83edac) plus
// the lane offsets 0x7c9290, the sine series of the code (0x7c90c0 to 0x7c9260, 0x8bbc80) on all four lanes, times
// the radius, lanes 0 and 1 along the two axes from the centre; into `out` with its fourth value kept. eax `out`
void FxCircleDomain_Generate(uint32_t domain, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t L = ((entry - 4) & ~15u) - 0x10;
    const uint32_t mul = title_global<uint32_t>(0x00909F6C) * 0x3E39B193u;
    const uint32_t seed = (0x3039u - mul) & 0x7FFFFFFFu;
    title_global<uint32_t>(0x00909F6C) = seed;
    const uint32_t bits = (seed >> 8) | 0x3F800000u;
    kernel::W32(L + 0xC, bits);
    float f = std::bit_cast<float>(bits);
    f = f - g(0x0083EB20);
    f = f * g(0x0083EDAC);
    X86Xmm x0 = SsScalar(std::bit_cast<uint32_t>(f));
    x0 = PsAdd(PsSplat(x0, 0), PsLoad(0x007C9290));
    const X86Xmm mask = PsLoad(0x007C90C0);
    X86Xmm x2 = PsAndn(mask, x0);
    X86Xmm x1 = PsXor(mask, x2);
    x1 = PsMul(x1, PsLoad(0x007C91F0));
    const X86Xmm magic = PsLoad(0x008BBC80);
    x2 = PsSub(x1, magic);
    x2 = PsAdd(x2, magic);
    x2 = PsSub(x2, x1);
    x2 = PsSub(x2, PsLoad(0x007C9200));
    X86Xmm x = PsAndn(mask, x2);
    x = PsSub(x, PsLoad(0x007C9210));
    const X86Xmm x_2 = PsMul(x, x);
    const X86Xmm x_4 = PsMul(x_2, x_2);
    X86Xmm x_3 = PsMul(x, x_2);
    X86Xmm x_5 = PsMul(x, x_4);
    X86Xmm s = PsMul(x_5, x_4);
    s = PsMul(s, PsLoad(0x007C9260));
    X86Xmm x_7 = PsMul(x_3, x_4);
    x_5 = PsMul(x_5, PsLoad(0x007C9240));
    x_7 = PsMul(x_7, PsLoad(0x007C9250));
    s = PsAdd(s, x_7);
    s = PsAdd(s, x_5);
    x_3 = PsMul(x_3, PsLoad(0x007C9230));
    x = PsMul(x, PsLoad(0x007C9220));
    s = PsAdd(s, x_3);
    s = PsAdd(s, x);
    const X86Xmm r = PsSplat(SsScalar(at<uint32_t>(domain, 0x1C)), 0);
    const X86Xmm uv = PsMul(s, r);
    ctx.xmm[3] = PsLoad(0x007C9240);
    ctx.xmm[4] = s;
    ctx.xmm[5] = PsLoad(0x007C9250);
    ctx.xmm[6] = x_7;
    FxDomain_PlanePoint(domain, out, uv, true);
    ctx.edx = mul;
}

// a point on a disc domain (ecx: centre +0x10, axes +0x20 and +0x30, radius +0x1c): up to 100 tries of two random
// numbers (seed 0x909f6c as FxLineDomain_Generate, stored once at the end) each giving a coordinate in [-r, r)
// (through a 16-byte aligned local starting as 0x7c9120), until one lies within the radius; along the two axes from
// the centre into `out` with its fourth value kept. eax `out`, edx the tries
void FxDiscDomain_Generate(uint32_t domain, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, V = A - 0x20, S = A - 0x10, W = A - 0x28, B = A - 0x24;
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, title_global<uint32_t>(0x007C9120 + i));
    kernel::W32(A - 0x30, ctx.esi);
    const float r = at<float>(domain, 0x1C);
    float lo = 0.0f;
    lo = lo - r;
    float w = r;
    w = w - lo;
    float r2 = r;
    r2 = r2 * r;
    kernel::W32(W, std::bit_cast<uint32_t>(w));
    const float one = g(0x0083EB20);
    uint32_t seed = title_global<uint32_t>(0x00909F6C);
    uint32_t tries = 0;
    X86Xmm vec, sq, x6, x7;
    for (;;) {
        const uint32_t s1 = (0x3039u - seed * 0x3E39B193u) & 0x7FFFFFFFu;
        const uint32_t s2 = (0x3039u - s1 * 0x3E39B193u) & 0x7FFFFFFFu;
        seed = s2;
        const uint32_t b1 = (s1 >> 8) | 0x3F800000u;
        kernel::W32(B, b1);
        float t = std::bit_cast<float>(b1);
        t = t - one;
        float x = r;
        x = x - lo;
        x = x * t;
        x = x + lo;
        kernel::W32(V, std::bit_cast<uint32_t>(x));
        const uint32_t b2 = (s2 >> 8) | 0x3F800000u;
        kernel::W32(B, b2);
        float t2 = std::bit_cast<float>(b2);
        t2 = t2 - one;
        float y = t2;
        y = y * std::bit_cast<float>(kernel::R32(W));
        y = y + lo;
        kernel::W32(V + 4, std::bit_cast<uint32_t>(y));
        vec = PsLoad(V);
        sq = PsMul(vec, vec);
        x6 = PsSplat(sq, 2);
        x7 = PsSplat(sq, 1);
        float d = sq.f[0];
        d = d + x7.f[0];
        d = d + x6.f[0];
        sq.f[0] = d;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(S + i * 4, sq.u[i]);
        if (r2 >= d) break;
        if (++tries >= 100) break;
    }
    title_global<uint32_t>(0x00909F6C) = seed;
    ctx.xmm[3] = SsScalar(std::bit_cast<uint32_t>(one));
    ctx.xmm[4] = SsScalar(std::bit_cast<uint32_t>(r2));
    ctx.xmm[5] = SsScalar(std::bit_cast<uint32_t>(r));
    ctx.xmm[6] = x6;
    ctx.xmm[7] = x7;
    FxDomain_PlanePoint(domain, out, vec, false);
    ctx.edx = tries;
}

// a point in a sphere domain (ecx: centre +0x10, radius +0x1c): up to `tries` tries of three random numbers (seed
// 0x909f6c as FxLineDomain_Generate, stored once at the end), x and one of y, z in [-r, r), the other (lane `half`)
// in [0, r), through a 16-byte aligned local (its fourth value what the stack holds), until one is not outside the
// radius (cmpss: a NaN distance ends the tries too); the centre added, into `out` with its fourth value kept. eax
// `out`, esi the tries, ecx and edx the centre's fourth and second values
static void FxSphereVolume_Generate(uint32_t domain, uint32_t out, uint32_t half, uint32_t tries_max) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, V = A - 0x20, S = A - 0x10, W = A - 0x28, B = A - 0x24;
    kernel::W32(A - 0x30, ctx.esi);
    const float r = at<float>(domain, 0x1C);
    const float one = g(0x0083EB20);
    float r2 = r;
    r2 = r2 * r;
    float lo = 0.0f;
    lo = lo - r;
    float w = r;
    w = w - lo;
    kernel::W32(W, std::bit_cast<uint32_t>(w));
    uint32_t seed = title_global<uint32_t>(0x00909F6C);
    uint32_t tries = 0;
    X86Xmm vec, x6, x7;
    for (;;) {
        const uint32_t s1 = (0x3039u - seed * 0x3E39B193u) & 0x7FFFFFFFu;
        const uint32_t s2 = (0x3039u - s1 * 0x3E39B193u) & 0x7FFFFFFFu;
        const uint32_t s3 = (0x3039u - s2 * 0x3E39B193u) & 0x7FFFFFFFu;
        seed = s3;
        const uint32_t b1 = (s1 >> 8) | 0x3F800000u, b2 = (s2 >> 8) | 0x3F800000u, b3 = (s3 >> 8) | 0x3F800000u;
        kernel::W32(B, b1);
        float t1 = std::bit_cast<float>(kernel::R32(B));
        t1 = t1 - one;
        float x = r;
        x = x - lo;
        x = x * t1;
        x = x + lo;
        kernel::W32(V, std::bit_cast<uint32_t>(x));
        const uint32_t bits[2] = {b2, b3};
        float c[2];
        for (uint32_t k = 0; k < 2; k++) {
            float t = std::bit_cast<float>(bits[k]);
            t = t - one;
            if (k + 1 == half) {
                t = t * r;
            } else {
                t = t * std::bit_cast<float>(kernel::R32(W));
                t = t + lo;
            }
            c[k] = t;
        }
        kernel::W32(B, b3);
        kernel::W32(V + 4, std::bit_cast<uint32_t>(c[0]));
        kernel::W32(V + 8, std::bit_cast<uint32_t>(c[1]));
        vec = PsLoad(V);
        X86Xmm sq = PsMul(vec, vec);
        x6 = PsSplat(sq, 2);
        x7 = PsSplat(sq, 1);
        float d = sq.f[0];
        d = d + x7.f[0];
        d = d + x6.f[0];
        sq.f[0] = d;
        x6 = PsSplat(SsScalar(std::bit_cast<uint32_t>(r2)), 0);
        x6.u[0] = r2 <= d ? 0xFFFFFFFFu : 0;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(S + i * 4, sq.u[i]);
        kernel::W32(S, x6.u[0]);
        if (!(r2 <= d)) break;
        if (++tries >= tries_max) break;
    }
    title_global<uint32_t>(0x00909F6C) = seed;
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, at<uint32_t>(domain, 0x10 + i));
    const X86Xmm p = PsAdd(vec, PsLoad(V));
    const uint32_t keep = at<uint32_t>(out, 0xC);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(out + i * 4, p.u[i]);
    at<uint32_t>(out, 0xC) = keep;
    ctx.xmm[0] = SsScalar(keep);
    ctx.xmm[1] = SsScalar(std::bit_cast<uint32_t>(r));
    ctx.xmm[2] = SsScalar(std::bit_cast<uint32_t>(one));
    ctx.xmm[3] = p;
    ctx.xmm[4] = PsSplat(SsScalar(std::bit_cast<uint32_t>(r2)), 0);
    ctx.xmm[5] = SsScalar(std::bit_cast<uint32_t>(lo));
    ctx.xmm[6] = x6;
    ctx.xmm[7] = x7;
    ctx.eax = out;
    ctx.ecx = at<uint32_t>(domain, 0x1C);
    ctx.edx = at<uint32_t>(domain, 0x14);
}

void FxSphereDomain_Generate(uint32_t domain, uint32_t out) { FxSphereVolume_Generate(domain, out, 2, 30); }
void FxZHemisphereDomain_Generate(uint32_t domain, uint32_t out) { FxSphereVolume_Generate(domain, out, 2, 100); }
void FxYHemisphereDomain_Generate(uint32_t domain, uint32_t out) { FxSphereVolume_Generate(domain, out, 1, 100); }

// a point on a sphere domain's surface (ecx: centre +0x10, radius +0x1c): three random numbers (seed 0x909f6c as
// FxLineDomain_Generate) each times 0x83eba8 less 1, through 16-byte aligned locals, made unit length by rsqrtss and
// one Newton step (0x7c90c0, 0x7c9100, 0x7c9110; 0x7c9140 when the length squared is 0), times the radius, the centre
// added; into `out` with its fourth value kept. eax `out`, xmm0 the point
void FxSphereSurfaceDomain_Generate(uint32_t domain, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, V = A - 0x20, T = A - 0x10, B = A - 0x24;
    const float one = g(0x0083EB20), scale = g(0x0083EBA8);
    uint32_t seed = title_global<uint32_t>(0x00909F6C);
    for (uint32_t k = 0; k < 3; k++) {
        seed = (0x3039u - seed * 0x3E39B193u) & 0x7FFFFFFFu;
        if (k == 2) title_global<uint32_t>(0x00909F6C) = seed;
        const uint32_t b = (seed >> 8) | 0x3F800000u;
        kernel::W32(B, b);
        float v = std::bit_cast<float>(b);
        v = v - one;
        v = v * scale;
        v = v - one;
        kernel::W32(V + k * 4, std::bit_cast<uint32_t>(v));
    }
    const float r = at<float>(domain, 0x1C);
    const X86Xmm vec = PsLoad(V);
    X86Xmm sq = PsMul(vec, vec);
    X86Xmm x2 = PsSplat(sq, 2);
    X86Xmm x4 = PsSplat(sq, 1);
    float d = sq.f[0];
    d = d + x4.f[0];
    d = d + x2.f[0];
    sq.f[0] = d;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(V + i * 4, sq.u[i]);
    uint32_t src = 0x007C9140;
    if (!(d == g(0x0083EAFC))) {
        x2 = PsAndn(PsLoad(0x007C90C0), sq);
        x4 = PsLoad(0x007C9110);
        for (uint32_t i = 0; i < 4; i++) kernel::W32(V + i * 4, x2.u[i]);
        float root = std::sqrt(x2.f[0]);
        float rs = 1.0f / root;
        kernel::W32(V, std::bit_cast<uint32_t>(rs));
        const X86Xmm x0 = PsLoad(V);
        X86Xmm x5 = x0;
        float e = x5.f[0];
        e = e * x0.f[0];
        e = e * x2.f[0];
        x5.f[0] = e;
        x2 = PsLoad(0x007C9100);
        float n = x2.f[0];
        n = n - e;
        n = n * x0.f[0];
        n = n * x4.f[0];
        x2.f[0] = n;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x2.u[i]);
        ctx.xmm[5] = x5;
        src = T;
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, kernel::R32(src + i));
    x2 = PsSplat(PsLoad(V), 0);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, at<uint32_t>(domain, 0x10 + i));
    X86Xmm x1 = PsMul(vec, x2);
    x1 = PsMul(x1, PsSplat(SsScalar(std::bit_cast<uint32_t>(r)), 0));
    const X86Xmm p = PsAdd(PsLoad(V), x1);
    const uint32_t keep = at<uint32_t>(out, 0xC);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(out + i * 4, p.u[i]);
    at<uint32_t>(out, 0xC) = keep;
    ctx.xmm[0] = p;
    ctx.xmm[1] = SsScalar(keep);
    ctx.xmm[2] = x2;
    ctx.xmm[3] = SsScalar(std::bit_cast<uint32_t>(r));
    ctx.xmm[4] = x4;
    ctx.eax = out;
    ctx.ecx = at<uint32_t>(domain, 0x18);
    ctx.edx = at<uint32_t>(domain, 0x1C);
}

// a 16-byte item (`item`) pushed on an array of them (ecx: data +0, capacity word +4, count word +6); a full array
// first moved to a new block (0x29a40 with the new capacity, the count +4 above 3 or +1, and the count +1; the
// items copied, a stack counter running down; the old block given back with the allocator's flag 0x909948 off
// around it). 1, or 0 when out of memory
uint32_t FxArray16_Push(uint32_t array, uint32_t item) {
    const uint32_t entry = t_ctx->esp;
    StackDepth frame(0xC);  // 8 of locals, esi
    const int16_t count16 = at<int16_t>(array, 6);
    if (count16 < at<int16_t>(array, 4)) {
        const uint32_t d = at<uint32_t>(array, 0) + uint32_t(int32_t(count16)) * 16;
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(d, i) = at<uint32_t>(item, i);
        at<uint16_t>(array, 6) = uint16_t(at<uint16_t>(array, 6) + 1);
        return 1;
    }
    StackDepth push_ebx(4);
    const int32_t count = count16;
    const uint32_t cap = count > 3 ? uint32_t(count + 4) : uint32_t(count + 1);
    kernel::W32(entry - 8, cap);
    StackDepth push_edi(4);
    const uint32_t data = CallRegs(0x00029A40, {{&X86Context::eax, cap}, {&X86Context::ecx, array},
                                                {&X86Context::edx, uint32_t(count + 1)},
                                                {&X86Context::ebx, uint32_t(count)}, {&X86Context::esi, array}},
                                   {cap, uint32_t(count + 1)});
    if (data == 0) return 0;
    StackDepth push_ebp(4);
    if (count > 0) {
        kernel::W32(entry - 4, uint32_t(count));
        for (uint32_t off = 0; kernel::R32(entry - 4) != 0; off += 16) {
            const uint32_t s = at<uint32_t>(array, 0) + off;
            for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(off + data, i) = at<uint32_t>(s, i);
            kernel::W32(entry - 4, kernel::R32(entry - 4) - 1);
        }
    }
    if (at<uint32_t>(array, 0) != 0) {
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        title_global<uint32_t>(0x00909948) = 0;
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(array, 0)},
                                                          {&X86Context::ecx, alloc},
                                                          {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::ebx, uint32_t(count)},
                                                          {&X86Context::ebp, flag}, {&X86Context::esi, array},
                                                          {&X86Context::edi, data}},
                 {at<uint32_t>(array, 0)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(array, 0) = 0;
        at<uint16_t>(array, 4) = 0;
        at<uint16_t>(array, 6) = 0;
    }
    at<uint16_t>(array, 6) = uint16_t(count);
    at<uint32_t>(array, 0) = data;
    at<uint16_t>(array, 4) = uint16_t(kernel::R32(entry - 8));
    const uint32_t d = uint32_t(int32_t(int16_t(count))) * 16 + data;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(d, i) = at<uint32_t>(item, i);
    at<uint16_t>(array, 6) = uint16_t(at<uint16_t>(array, 6) + 1);
    return 1;
}

// the inverse of a rigid 4x4 matrix (`m`: three axis rows, then the origin) into `out`: the 3x3 part transposed (by
// shufps, the fourth lanes of each new row repeating its third), and the new origin the transposed rows times the
// origin's x, y, z summed (z, y and x products; x + y, then + z), its signs flipped (0x7c8700), all through 16-byte
// aligned locals. eax `out`, xmm0 the unflipped origin
void FxMatrix_RigidInverse(uint32_t out, uint32_t m) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, E = A - 0xB0;
    kernel::W32(E + 4, ctx.esi);
    kernel::W32(E, ctx.edi);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(E + 0x30 + i, at<uint32_t>(m, i));
    const X86Xmm r0 = PsLoad(E + 0x30);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(E + 0x20 + i, at<uint32_t>(m, 0x10 + i));
    const X86Xmm r1 = PsLoad(E + 0x20);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(E + 0x10 + i, at<uint32_t>(m, 0x20 + i));
    const X86Xmm r2 = PsLoad(E + 0x10);
    X86Xmm cx, cy, cz;
    cx.u[0] = r0.u[0], cx.u[1] = r1.u[0], cx.u[2] = r2.u[0], cx.u[3] = r2.u[0];
    cy.u[0] = r0.u[1], cy.u[1] = r1.u[1], cy.u[2] = r2.u[1], cy.u[3] = r2.u[1];
    cz.u[0] = r0.u[2], cz.u[1] = r1.u[2], cz.u[2] = r2.u[2], cz.u[3] = r2.u[2];
    for (uint32_t i = 0; i < 4; i++) {
        kernel::W32(E + 0x10 + i * 4, cx.u[i]);
        kernel::W32(E + 0x40 + i * 4, cx.u[i]);
    }
    for (uint32_t i = 0; i < 4; i++) {
        kernel::W32(E + 0x30 + i * 4, cy.u[i]);
        kernel::W32(E + 0x50 + i * 4, cy.u[i]);
    }
    for (uint32_t i = 0; i < 4; i++) {
        kernel::W32(E + 0x20 + i * 4, cz.u[i]);
        kernel::W32(E + 0x60 + i * 4, cz.u[i]);
    }
    for (uint32_t i = 0; i < 0x30; i += 4) kernel::W32(E + 0x70 + i, kernel::R32(E + 0x40 + i));
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(E + 0x10 + i, at<uint32_t>(m, 0x30 + i));
    const X86Xmm t = PsLoad(E + 0x10);
    const X86Xmm z = PsMul(PsLoad(E + 0x90), PsSplat(t, 2));
    const X86Xmm y = PsMul(PsLoad(E + 0x80), PsSplat(t, 1));
    X86Xmm s = PsMul(PsLoad(E + 0x70), PsSplat(t, 0));
    s = PsAdd(s, y);
    s = PsAdd(s, z);
    const X86Xmm neg = PsXor(PsLoad(0x007C8700), s);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(E + 0xA0 + i * 4, neg.u[i]);
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(out, i) = kernel::R32(E + 0x70 + i);
    ctx.xmm[0] = s;
    ctx.xmm[1] = neg;
    ctx.xmm[2] = z;
    ctx.xmm[3] = y;
    ctx.xmm[4] = cx;
    ctx.eax = out;
    ctx.ecx = 0;
    ctx.edx = at<uint32_t>(m, 0x38);
}

// an emitter table (ecx: data +0 of 0x2c-byte entries, capacity word +4, count word +6) given `count` entries:
// within its capacity, the new entries cleared; above it, a new table (0x96d70) with the old entries copied in, the
// old data given back with the allocator's flag (0x909948) off around it, and the capacity set too. 1, or 0 when out
// of memory
uint32_t FxEmitterTable_Resize(uint32_t table, uint32_t count) {
    StackDepth pushes(16);  // ebx, ebp, esi, edi
    if (int32_t(count) <= int32_t(at<int16_t>(table, 4))) {
        const int32_t old = int32_t(at<int16_t>(table, 6));
        if (int32_t(count) > old) {
            const uint32_t data = at<uint32_t>(table, 0);
            const uint32_t end = count * 0x2C + data;
            for (uint32_t e = uint32_t(old) * 0x2C + data; e != end; e += 0x2C)
                if (e != 0)
                    for (uint32_t i = 0; i < 0x2C; i += 4) at<uint32_t>(e, i) = 0;
        }
        at<uint16_t>(table, 6) = uint16_t(count);
        return 1;
    }
    const uint32_t fresh = CallRegs(0x00096D70, {{&X86Context::eax, uint32_t(int32_t(at<int16_t>(table, 4)))},
                                                 {&X86Context::ecx, table}, {&X86Context::ebp, count},
                                                 {&X86Context::esi, table}},
                                    {count});
    if (fresh == 0) return 0;
    for (int32_t i = 0; i < int32_t(at<int16_t>(table, 6)); i++)
        for (uint32_t k = 0; k < 0x2C; k += 4)
            at<uint32_t>(fresh + uint32_t(i) * 0x2C, k) = at<uint32_t>(at<uint32_t>(table, 0) + uint32_t(i) * 0x2C, k);
    if (at<uint32_t>(table, 0) != 0) {
        const uint32_t flag = title_global<uint32_t>(0x00909948);
        const uint32_t alloc = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 8), {{&X86Context::eax, at<uint32_t>(table, 0)},
                                                          {&X86Context::ecx, alloc},
                                                          {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                          {&X86Context::ebx, fresh}, {&X86Context::ebp, count},
                                                          {&X86Context::esi, table}, {&X86Context::edi, flag}},
                 {at<uint32_t>(table, 0)});
        title_global<uint32_t>(0x00909948) = flag;
        at<uint32_t>(table, 0) = 0;
        at<uint16_t>(table, 4) = 0;
        at<uint16_t>(table, 6) = 0;
    }
    at<uint32_t>(table, 0) = fresh;
    at<uint16_t>(table, 6) = uint16_t(count);
    at<uint16_t>(table, 4) = uint16_t(count);
    return 1;
}

// a pool's (ecx: slots +0, used +4, +8, lowest +0xc, highest +0x10, slot size +0x14, slot list +0x1c) statistics
// into `stats` (0x48 bytes, cleared first; nothing more for a pool without slots): the counts and their percentages
// of the slots, the bytes used and in all, and the bytes wasted by the used slots (each 8-byte slot entry flagged 1
// in its fourth byte: the slot size less its 24-bit size; the argument slot counting down) and their percentages.
// eax the last percentage
uint32_t FxPool_GetStats(uint32_t pool, uint32_t stats) {
    const uint32_t entry = t_ctx->esp;
    StackDepth pushes(12);  // ebx, esi, edi
    for (uint32_t i = 0; i < 0x48; i += 4) at<uint32_t>(stats, i) = 0;
    const int32_t n = int32_t(at<uint32_t>(pool, 0));
    if (n == 0) return 0;
    StackDepth push_ebp(4);
    at<uint32_t>(stats, 0) = uint32_t(n);
    const int32_t used = int32_t(at<uint32_t>(pool, 4));
    at<uint32_t>(stats, 4) = uint32_t(used);
    at<uint32_t>(stats, 0x2C) = uint32_t(int32_t(uint32_t(used) * 100u) / n);
    const int32_t left = int32_t(at<uint32_t>(pool, 0) - at<uint32_t>(pool, 4));
    at<uint32_t>(stats, 8) = uint32_t(left);
    at<uint32_t>(stats, 0x30) = uint32_t(int32_t(uint32_t(left) * 100u) / n);
    const int32_t third = int32_t(at<uint32_t>(pool, 8));
    at<uint32_t>(stats, 0xC) = uint32_t(third);
    at<uint32_t>(stats, 0x34) = uint32_t(int32_t(uint32_t(third) * 100u) / n);
    at<uint32_t>(stats, 0x10) = at<uint32_t>(pool, 0x14);
    const uint32_t lowest = at<uint32_t>(pool, 0xC);
    at<uint32_t>(stats, 0x14) = lowest == 0x7FFFFFFFu ? 0 : lowest;
    const uint32_t highest = at<uint32_t>(pool, 0x10);
    at<uint32_t>(stats, 0x18) = highest == 0xFFFFFFFFu ? 0 : highest;
    const int32_t bytes_used = int32_t(at<uint32_t>(pool, 0x14) * at<uint32_t>(pool, 4));
    at<uint32_t>(stats, 0x20) = uint32_t(bytes_used);
    const int32_t bytes = int32_t(at<uint32_t>(pool, 0x14) * at<uint32_t>(pool, 0));
    const int32_t q = int32_t(uint32_t(bytes_used) * 100u) / bytes;
    at<uint32_t>(stats, 0x1C) = uint32_t(bytes);
    at<uint32_t>(stats, 0x38) = uint32_t(q);
    const int32_t q2 = int32_t(at<uint32_t>(stats, 0x24) * 100u) / bytes;
    at<uint32_t>(stats, 0x24) = uint32_t(bytes - bytes_used);
    at<uint32_t>(stats, 0x3C) = uint32_t(q2);
    uint32_t waste = 0;
    const int32_t count = int32_t(at<uint32_t>(pool, 0));
    if (count > 0) {
        uint32_t e = at<uint32_t>(pool, 0x1C) + 4;
        kernel::W32(entry + 4, uint32_t(count));
        for (;;) {
            if (at<uint8_t>(e, 3) == 1) waste += at<uint32_t>(pool, 0x14) - uint32_t(int32_t(at<uint32_t>(e, 0) << 8) >> 8);
            e += 8;
            const uint32_t c = kernel::R32(entry + 4) - 1;
            kernel::W32(entry + 4, c);
            if (c == 0) break;
        }
    }
    at<uint32_t>(stats, 0x28) = waste;
    if (bytes_used != 0) at<uint32_t>(stats, 0x40) = uint32_t(int32_t(waste * 100u) / bytes_used);
    else at<uint32_t>(stats, 0x40) = 0;
    const uint32_t last = uint32_t(int32_t(waste * 100u) / int32_t(at<uint32_t>(stats, 0x1C)));
    at<uint32_t>(stats, 0x44) = last;
    return last;
}

// a node's (`node`) object lights: the light set's (`set`) lights touching the sphere (x, y, z, radius) selected
// (FxLightSet_SelectObjectLights), and for each of the first four in its list (+0x20, ending at the set or 0) a light
// made for the sphere's centre (0x70120, the centre through a 16-byte aligned local) and its direction (0x9e0c0 with
// `axis`) put in `out` with its signs flipped (0x7c6bf0), the light's colour (+0x10, +0x14, +0x18) in the columns of
// `lights` (+0, +0x10, +0x20 at the light's index); the slots left zeroed, and the set's ambient (+0x60) to
// `lights` +0x30. eax the ambient's third value
uint32_t FxNode_ComputeObjectLights(uint32_t out, uint32_t lights, uint32_t axis, uint32_t set, uint32_t sphere) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, E = A - 0x60, V = E + 0x20;
    kernel::W32(A - 0x58, ctx.ebx);
    kernel::W32(A - 0x5C, ctx.esi);
    kernel::W32(A - 0x60, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = E;
    CallRegs(0x0009D840, {{&X86Context::esi, sphere}, {&X86Context::edi, set}}, {set, sphere});
    kernel::W32(V, at<uint32_t>(sphere, 0));
    kernel::W32(V + 4, at<uint32_t>(sphere, 4));
    kernel::W32(V + 8, at<uint32_t>(sphere, 8));
    uint32_t node = at<uint32_t>(set, 0x20);
    kernel::W32(E + 0x18, node);
    uint32_t n = 0;
    if (node != 0) {
        kernel::W32(E + 0x1C, out);
        uint32_t column = lights + 0x20;
        uint32_t esi = sphere;
        while (node != set) {
            const uint32_t light = CallRegs(0x00070120, {{&X86Context::eax, E + 0x40}, {&X86Context::edx, V},
                                                         {&X86Context::ebx, n}, {&X86Context::esi, esi},
                                                         {&X86Context::edi, column}},
                                            {E + 0x40, node, V});
            esi = light;
            const uint32_t dir = CallRegs(0x0009E0C0, {{&X86Context::eax, light}, {&X86Context::ecx, axis}, {&X86Context::edx, E + 0x30},
                                                       {&X86Context::ebx, n}, {&X86Context::esi, light},
                                                       {&X86Context::edi, column}},
                                          {E + 0x30, axis, light});
            const X86Xmm d = PsLoad(dir);
            const X86Xmm flipped = PsXor(PsLoad(0x007C6BF0), d);
            const uint32_t o = kernel::R32(E + 0x1C);
            for (uint32_t i = 0; i < 4; i++) kernel::W32(o + i * 4, flipped.u[i]);
            ctx.xmm[0] = d;
            ctx.xmm[1] = flipped;
            at<uint32_t>(column, uint32_t(-0x20)) = at<uint32_t>(light, 0x10);
            at<uint32_t>(column, uint32_t(-0x10)) = at<uint32_t>(light, 0x14);
            at<uint32_t>(column, 0) = at<uint32_t>(light, 0x18);
            n++;
            column += 4;
            kernel::W32(E + 0x1C, o + 16);
            if (n == 4) break;
            node = at<uint32_t>(kernel::R32(E + 0x18), 0x20);
            kernel::W32(E + 0x18, node);
            if (node == 0) break;
        }
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, 0);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    if (int32_t(n) < 4) {
        for (uint32_t k = n; k < 4; k++) {
            for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out + k * 16, i) = kernel::R32(V + i);
            at<uint32_t>(lights, k * 4) = 0;
            at<uint32_t>(lights, 0x10 + k * 4) = 0;
            at<uint32_t>(lights, 0x20 + k * 4) = 0;
        }
        ctx.xmm[1] = SsScalar(0);
        ctx.xmm[2] = SsScalar(0);
    }
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(lights, 0x30 + i) = at<uint32_t>(set, 0x60 + i);
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    return at<uint32_t>(set, 0x68);
}

// a draw node (`node`) set up for an op (ecx): its texture (+0x70 `a`, +0x74 `b`, +0x78 `c`'s +4; all 0 unless all
// three are set), its sphere (+0x50 from `sphere`), its matrix (+0x10, from `matrix` or the identity 0x1c140), its
// colour (+0x60: the op's +0x20, times 0x9e420 of `scale` for an op of kind (+0x34) 3), and its flags (+0x7c) given 2
// for an op flagged 0x800 (+4), 1 when the op's table +0x10 says so, 8 for an op not of kind 1 or 2 whose sphere's
// far edge (radius plus the view depth, 0x9cf00, stored as a float in a local) lies beyond the scene's limit
// (0x90259c +0x388). The depth is left on the x87 stack; eax the flags
uint32_t FxOp_SetupNode(uint32_t op, uint32_t node, uint32_t a, uint32_t b, uint32_t c, uint32_t sphere,
                        uint32_t matrix, uint32_t scale) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, E = A - 0x30;
    kernel::W32(A - 0x28, ctx.ebx);
    kernel::W32(A - 0x2C, ctx.esi);
    kernel::W32(A - 0x30, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = E;
    const uint32_t c4 = at<uint32_t>(c, 4);
    kernel::W32(E + 0x18, op);
    if (b != 0 && a != 0 && c4 != 0) {
        at<uint32_t>(node, 0x74) = b;
        at<uint32_t>(node, 0x70) = a;
        at<uint32_t>(node, 0x78) = c4;
    } else {
        at<uint32_t>(node, 0x74) = 0;
        at<uint32_t>(node, 0x70) = 0;
        at<uint32_t>(node, 0x78) = 0;
    }
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(node, 0x50 + i) = at<uint32_t>(sphere, i);
    uint32_t esi = matrix, edi = 0;
    if (matrix != 0) {
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(node, 0x10 + i) = at<uint32_t>(matrix, i);
        esi = matrix + 0x40;
        edi = node + 0x50;
    } else {
        CallRegs(0x0001C140, {{&X86Context::eax, at<uint32_t>(sphere, 0xC)}, {&X86Context::ecx, node + 0x10},
                              {&X86Context::edx, op}, {&X86Context::ebx, node}, {&X86Context::esi, 0},
                              {&X86Context::edi, 0}},
                 {node + 0x10});
    }
    if (scale != 0 && at<uint32_t>(op, 0x34) == 3) {
        const uint32_t r = CallRegs(0x0009E420, {{&X86Context::eax, scale}, {&X86Context::edx, E + 0x20},
                                                 {&X86Context::ebx, node}, {&X86Context::esi, esi},
                                                 {&X86Context::edi, edi}},
                                    {E + 0x20, scale});
        const X86Xmm colour = PsLoad(op + 0x20);
        const X86Xmm v = PsMul(PsLoad(r), colour);
        for (uint32_t i = 0; i < 4; i++) kernel::W32(E + 0x20 + i * 4, v.u[i]);
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(node, 0x60 + i) = kernel::R32(E + 0x20 + i);
        ctx.xmm[0] = colour;
        ctx.xmm[1] = v;
    } else {
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(node, 0x60 + i) = at<uint32_t>(op, 0x20 + i);
    }
    uint32_t flags = 0;
    if (at<uint32_t>(op, 4) & 0x800) {
        flags = 2;
    } else {
        const uint32_t table = at<uint32_t>(op, 0);
        if (CallRegs(at<uint32_t>(table, 0x10), {{&X86Context::eax, table}, {&X86Context::ecx, op},
                                                 {&X86Context::edx, op}, {&X86Context::ebx, node},
                                                 {&X86Context::esi, 0}, {&X86Context::edi, edi}},
                     {}) != 0)
            flags = 1;
    }
    CallRegs(0x0009CF00, {{&X86Context::ecx, node}, {&X86Context::ebx, node}, {&X86Context::esi, flags},
                          {&X86Context::edi, edi}},
             {});
    const float depth = float(X87_ST(0));
    kernel::W32(E + 0x1C, std::bit_cast<uint32_t>(depth));
    const int32_t kind = int32_t(at<uint32_t>(op, 0x34));
    if (kind <= 0 || kind > 2) {
        float far = at<float>(sphere, 0xC);
        far = far + std::bit_cast<float>(kernel::R32(E + 0x1C));
        ctx.xmm[0] = SsScalar(std::bit_cast<uint32_t>(far));
        if (far > at<float>(title_global<uint32_t>(0x0090259C), 0x388)) flags |= 8;
    }
    const uint32_t r = at<uint32_t>(node, 0x7C) | flags;
    at<uint32_t>(node, 0x7C) = r;
    ctx.esp = entry;
    ctx.ebp = saved_ebp;
    return r;
}

// the 0x31 and 0x1d5 ops' AddToList: when the sphere (copied to a 16-byte aligned local) is in view (0x29200), a node
// (0x90 bytes from the frame's buffer 0x9025a8, aligned 16; table `table`, +0x7c 0, +0x80 the op) given its texture
// (0x9cc50 with `a1`, `a0` and `a2`'s +4), sphere (+0x50), matrix (+0x10, or the identity 0x1c140), its flags as
// FxOp_SetupNode does (8 when the sphere's far edge, the view depth 0x9cf00 plus the radius on the x87 stack, lies
// beyond the scene's limit), and put at the head of a scene list (0x90259c `list`, its count `list`+8). The 0x31 op
// (`own_depth`) needs a buffer (+0xc), keeps `a5` (or 0x902e40) at +0x84 and the depth (a float, also in a local) at
// +8; the 0x1d5 op gets the colour (+0x60) of FxOp_SetupNode from its +0x10, times 0x9e420 of `a5` for an op of kind
// (+0x24) 3, and -1 at +8. 1; 0 out of view, 2 without a buffer or node
static uint32_t FxOp_AddToSceneList(uint32_t op, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t sphere,
                                    uint32_t matrix, uint32_t a5, uint32_t table, uint32_t list, bool own_depth) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, E = A - 0x20, L = A - 0x10;
    kernel::W32(A - 0x18, ctx.ebx);
    kernel::W32(A - 0x1C, ctx.esi);
    kernel::W32(A - 0x20, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = E;
    auto leave = [&](uint32_t r) {
        ctx.esp = entry;
        ctx.ebp = saved_ebp;
        return r;
    };
    if (own_depth) {
        kernel::W32(E + 0xC, op);
        if (at<uint32_t>(op, 0xC) == 0) return leave(2);
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L + i, at<uint32_t>(sphere, i));
    if (!own_depth) kernel::W32(E + 0xC, op);
    const uint32_t radius = at<uint32_t>(sphere, 0xC);
    const uint32_t seen = CallRegs(0x00029200, {{&X86Context::eax, radius}, {&X86Context::ecx, L},
                                                {&X86Context::edx, radius}, {&X86Context::esi, sphere},
                                                {&X86Context::edi, op}},
                                   {L, radius});
    if ((seen & 0xFF) == 0) return leave(0);
    const uint32_t node = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = node + 0x90;
    if (node == 0) return leave(2);
    at<uint32_t>(node, 0x7C) = 0;
    at<uint32_t>(node, 0) = table;
    at<uint32_t>(node, 0x80) = op;
    CallRegs(0x0009CC50, {{&X86Context::eax, a1}, {&X86Context::ecx, node}, {&X86Context::edx, a0},
                          {&X86Context::ebx, node}, {&X86Context::esi, sphere}, {&X86Context::edi, op}},
             {a1, a0, at<uint32_t>(a2, 4)});
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(node, 0x50 + i) = at<uint32_t>(sphere, i);
    uint32_t esi = 0;
    if (matrix != 0) {
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(node, 0x10 + i) = at<uint32_t>(matrix, i);
        esi = matrix + 0x40;
    } else {
        CallRegs(0x0001C140, {{&X86Context::eax, at<uint32_t>(sphere, 0xC)}, {&X86Context::ecx, node + 0x10},
                              {&X86Context::edx, at<uint32_t>(sphere, 8)}, {&X86Context::ebx, node},
                              {&X86Context::esi, 0}, {&X86Context::edi, op}},
                 {node + 0x10});
    }
    if (own_depth) {
        at<uint32_t>(node, 0x84) = a5 != 0 ? a5 : title_global<uint32_t>(0x00902E40);
    } else if (a5 != 0 && at<uint32_t>(op, 0x24) == 3) {
        const uint32_t r = CallRegs(0x0009E420, {{&X86Context::eax, a5}, {&X86Context::edx, L},
                                                 {&X86Context::ebx, node}, {&X86Context::esi, esi},
                                                 {&X86Context::edi, op}},
                                    {L, a5});
        const X86Xmm colour = PsLoad(op + 0x10);
        const X86Xmm v = PsMul(PsLoad(r), colour);
        for (uint32_t i = 0; i < 4; i++) kernel::W32(L + i * 4, v.u[i]);
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(node, 0x60 + i) = kernel::R32(L + i);
        ctx.xmm[0] = colour;
        ctx.xmm[1] = v;
    } else {
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(node, 0x60 + i) = at<uint32_t>(op, 0x10 + i);
    }
    uint32_t flags = 0;
    if (at<uint32_t>(op, 4) & 0x800) {
        flags = 2;
    } else {
        const uint32_t t = at<uint32_t>(op, 0);
        if (CallRegs(at<uint32_t>(t, 0x10), {{&X86Context::eax, at<uint32_t>(op, 4)}, {&X86Context::ecx, op},
                                             {&X86Context::edx, t}, {&X86Context::ebx, node}, {&X86Context::esi, 0},
                                             {&X86Context::edi, op}},
                     {}) != 0)
            flags = 1;
    }
    CallRegs(0x0009CF00, {{&X86Context::ecx, node}, {&X86Context::ebx, node}, {&X86Context::esi, flags},
                          {&X86Context::edi, op}},
             {});
    const float depth = float(X87_ST(0));
    if (own_depth) kernel::W32(E + 0xC, std::bit_cast<uint32_t>(depth));
    X87_ST(0) = X87(X87_ST(0) + double(at<float>(sphere, 0xC)));
    const double far = X87_ST(0);
    const double limit = double(at<float>(title_global<uint32_t>(0x0090259C), 0x388));
    x87_pop(ctx);
    if (far > limit) flags |= 8;
    if (own_depth) {
        ctx.xmm[0] = SsScalar(std::bit_cast<uint32_t>(depth));
        at<float>(node, 8) = depth;
    } else {
        at<uint32_t>(node, 8) = 0xFFFFFFFF;
    }
    at<uint32_t>(node, 0x7C) = at<uint32_t>(node, 0x7C) | flags;
    const uint32_t scene = title_global<uint32_t>(0x0090259C);
    at<uint32_t>(node, 4) = at<uint32_t>(scene, list);
    at<uint32_t>(title_global<uint32_t>(0x0090259C), list) = node;
    const uint32_t s2 = title_global<uint32_t>(0x0090259C);
    at<uint32_t>(s2, list + 8) = at<uint32_t>(s2, list + 8) + 1;
    return leave(1);
}

uint32_t FxOp31_AddToList(uint32_t op, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t sphere, uint32_t matrix,
                          uint32_t a5) {
    return FxOp_AddToSceneList(op, a0, a1, a2, sphere, matrix, a5, 0x007C6740, 0x308, true);
}

uint32_t FxOp1d5_AddToList(uint32_t op, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t sphere, uint32_t matrix,
                           uint32_t a5) {
    return FxOp_AddToSceneList(op, a0, a1, a2, sphere, matrix, a5, 0x007C70BC, 0x304, false);
}

// the "Shmp" renderer (0x40 bytes of the allocator, aligned 16, set up by 0x9e1c0) from a parameter block
// (`params` +0: ten 16-byte rows): a description in locals (the rows' second values, then four 1s) filled by 0x991a0
// with the tenth row passed by value; the locals the compiler used for the copies keep the last row's values. eax
// the renderer, or 0
uint32_t FxRenderer_NewShrimp(uint32_t params) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t src = at<uint32_t>(params, 0);
    const uint32_t one = title_global<uint32_t>(0x0083EB20);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(entry - 0x10 + i, one);
    StackDepth frame(0x4C);  // 0x44 of locals, esi, edi
    for (uint32_t i = 0; i < 0x24; i += 4) kernel::W32(entry - 0x34 + i, 0);
    for (uint32_t k = 0; k < 9; k++) {
        const uint32_t row = src + k * 0x10;
        kernel::W32(entry - 0x44, at<uint32_t>(row, 0));
        kernel::W32(entry - 0x34 + k * 4, at<uint32_t>(row, 4));
        if (k != 0) kernel::W32(entry - 0x3C, at<uint32_t>(row - 0x10, 8));
        kernel::W32(entry - 0x38, at<uint32_t>(row, 0xC));
    }
    const uint32_t last = src + 0x90;
    kernel::W32(entry - 0x3C, at<uint32_t>(src + 0x80, 8));
    CallRegs(0x000991A0, {{&X86Context::eax, at<uint32_t>(last, 0xC)}, {&X86Context::ecx, entry - 0x34},
                          {&X86Context::edx, at<uint32_t>(last, 8)}, {&X86Context::esi, 0},
                          {&X86Context::edi, at<uint32_t>(src + 0x80, 8)}},
             {at<uint32_t>(last, 0), at<uint32_t>(last, 4), at<uint32_t>(last, 8), at<uint32_t>(last, 0xC)});
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t r = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::ecx, alloc},
                                                                         {&X86Context::edx, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::esi, 0},
                                                                         {&X86Context::edi, at<uint32_t>(src + 0x80, 8)}},
                                {0x40, 0x10});
    if (r == 0) return 0;
    return CallRegs(0x0009E1C0, {{&X86Context::eax, r}, {&X86Context::ecx, r}, {&X86Context::esi, 0},
                                 {&X86Context::edi, at<uint32_t>(src + 0x80, 8)}},
                    {entry - 0x34});
}

static X86Xmm PsShuffle(const X86Xmm& a, uint32_t i0, uint32_t i1, uint32_t i2, uint32_t i3) {
    X86Xmm r;
    r.u[0] = a.u[i0], r.u[1] = a.u[i1], r.u[2] = a.u[i2], r.u[3] = a.u[i3];
    return r;
}

// the billboard axes from the view direction (0x90259c +0x260): `forward` that direction, `right` its x and y swapped
// and signed (0x7c6de0) made unit length, scaled by 0x909984, `up` their cross product made unit length (unit
// lengths by rsqrtss and one Newton step, 0x7c6bf0, 0x7c6c30, 0x7c6c40; 0x7c6c70 for a zero length), all through
// 16-byte aligned locals. eax and edx the up axis' fourth and third values, xmm0 to xmm7 as the code leaves them
uint32_t FxCamera_BillboardAxes(uint32_t forward, uint32_t right, uint32_t up) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, V = A - 0x20, T = A - 0x10;
    kernel::W32(A - 0x28, ctx.ebx);
    kernel::W32(A - 0x2C, ctx.esi);
    kernel::W32(A - 0x30, ctx.edi);
    const uint32_t dir = title_global<uint32_t>(0x0090259C) + 0x260;
    uint32_t d[4];
    for (uint32_t i = 0; i < 4; i++) d[i] = at<uint32_t>(dir, i * 4);
    X86Xmm x0 = PsLoad(0x007C6DE0), x6 = SsScalar(0), x5 = PsLoad(0x007C6C30), x7 = ctx.xmm[7];
    for (uint32_t i = 0; i < 4; i++) kernel::W32(V + i * 4, d[i]);
    X86Xmm x2 = PsLoad(V);
    X86Xmm x1 = PsMul(PsShuffle(x2, 1, 0, 2, 3), x0);
    x0 = PsMul(x1, x1);
    X86Xmm x3 = PsSplat(x0, 2), x4 = PsSplat(x0, 1);
    float s = x0.f[0];
    s = s + x4.f[0];
    x4 = PsLoad(0x007C6BF0);
    s = s + x3.f[0];
    x0.f[0] = s;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x0.u[i]);
    x3 = SsScalar(kernel::R32(T));
    uint32_t src = 0x007C6C70;
    if (!(x3.f[0] == 0.0f)) {
        x3 = PsAndn(x4, x0);
        for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x3.u[i]);
        float root = std::sqrt(x3.f[0]);
        float rs = 1.0f / root;
        x0.f[0] = rs;
        kernel::W32(T, x0.u[0]);
        x0 = PsLoad(T);
        x7 = x0;
        float e = x7.f[0];
        e = e * x0.f[0];
        e = e * x3.f[0];
        x7.f[0] = e;
        x3 = x5;
        float n = x3.f[0];
        n = n - e;
        n = n * x0.f[0];
        n = n * g(0x007C6C40);
        x3.f[0] = n;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x3.u[i]);
        src = T;
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, kernel::R32(src + i));
    x0 = PsLoad(V);
    x3 = PsSplat(x0, 0);
    x1 = PsMul(x1, x3);
    x3 = PsShuffle(x2, 1, 2, 0, 3);
    x0 = PsMul(PsShuffle(x1, 1, 2, 0, 3), x2);
    x2 = PsMul(x1, x3);
    x2 = PsSub(x2, x0);
    x2 = PsShuffle(x2, 1, 2, 0, 3);
    x0 = PsMul(x2, x2);
    x3 = PsSplat(x0, 2);
    x7 = PsSplat(x0, 1);
    s = x0.f[0];
    s = s + x7.f[0];
    s = s + x3.f[0];
    x0.f[0] = s;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x0.u[i]);
    x3 = SsScalar(kernel::R32(T));
    src = 0x007C6C70;
    if (!(x3.f[0] == 0.0f)) {
        x4 = PsAndn(x4, x0);
        x0 = x4;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x0.u[i]);
        float root = std::sqrt(x0.f[0]);
        float rs = 1.0f / root;
        x3.f[0] = rs;
        kernel::W32(T, x3.u[0]);
        x3 = PsLoad(T);
        x4 = x3;
        float e = x4.f[0];
        e = e * x3.f[0];
        e = e * x0.f[0];
        x4.f[0] = e;
        float n = x5.f[0];
        n = n - e;
        n = n * x3.f[0];
        n = n * g(0x007C6C40);
        x5.f[0] = n;
        for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x5.u[i]);
        src = T;
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(V + i, kernel::R32(src + i));
    x0 = PsLoad(V);
    x3 = PsSplat(x0, 0);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(forward, i * 4) = d[i];
    x0 = PsSplat(SsScalar(title_global<uint32_t>(0x00909984)), 0);
    x1 = PsMul(x1, x0);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(V + i * 4, x1.u[i]);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(right, i) = kernel::R32(V + i);
    x2 = PsMul(x2, x3);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(T + i * 4, x2.u[i]);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(up, i) = kernel::R32(T + i);
    ctx.xmm[0] = x0;
    ctx.xmm[1] = x1;
    ctx.xmm[2] = x2;
    ctx.xmm[3] = x3;
    ctx.xmm[4] = x4;
    ctx.xmm[5] = x5;
    ctx.xmm[6] = x6;
    ctx.xmm[7] = x7;
    ctx.ecx = up;
    ctx.edx = kernel::R32(T + 8);
    return kernel::R32(T + 0xC);
}

// a renderer made from its four-character id (`id` +0, when given and not 0) or its name (`name`, compared byte by
// byte with each renderer's name, the terminator included, as repe cmpsb does), passing `params` on; 0 for an
// unknown one
uint32_t FX_CreateRenderer(uint32_t name, uint32_t id, uint32_t params) {
    StackDepth pushes(8);  // esi, edi
    auto make = [&](uint32_t fn) { return Call(fn, {params}); };
    if (id != 0) {
        const uint32_t four = at<uint32_t>(id, 0);
        switch (four) {
        case 0x52656374u: return make(0x0009A850);
        case 0x43526374u: return make(0x0009AB00);
        case 0x426C626Fu: return make(0x00099CE0);
        case 0x43426C62u: return make(0x0009A5A0);
        case 0x43555641u: return make(0x0009ADB0);
        case 0x55564152u: return make(0x00099F90);
        case 0x534D7368u: return make(0x000985D0);
        case 0x53686D70u: return make(0x00098650);
        case 0x55565265u: return make(0x0009B0A0);
        case 0x63555672u: return make(0x0009B390);
        case 0: break;
        default: return 0;
        }
    }
    auto same = [&](uint32_t text, uint32_t n) {
        for (uint32_t i = 0; i < n; i++)
            if (at<uint8_t>(name, i) != title_global<uint8_t>(text + i)) return false;
        return true;
    };
    if (same(0x007C5D24, 0x12)) return make(0x00099CE0);
    if (same(0x007C5D0C, 0x17)) return make(0x0009A5A0);
    if (same(0x007C5CF8, 0x12)) return make(0x0009A850);
    if (same(0x007C5CE0, 0x17)) return make(0x0009AB00);
    if (same(0x007C5CD4, 0x0C)) return make(0x00099F90);
    if (same(0x007C5CC0, 0x11)) return make(0x0009ADB0);
    if (same(0x007C5CA8, 0x15)) return make(0x0009B0A0);
    if (same(0x007C5C8C, 0x1A)) return make(0x0009B390);
    if (same(0x007C5C78, 0x13)) return make(0x000985D0);
    if (same(0x007C5C68, 0x0F)) return make(0x00098650);
    return 0;
}

// the unit-length step of the domain code: a squared length `s` (sum in lane 0, already stored) made into a factor
// by rsqrtss and one Newton step (sign mask 0x7c90c0, 0x7c9100, 0x7c9110) through 16-byte aligned locals: the
// absolute value and the root in `L1`, the factor in `L2`. Returns where the factor is read from (0x7c9140 for a
// zero length) and the steps' registers
struct FxUnitStep {
    uint32_t src;
    X86Xmm abs, rs, e, n;
};
static FxUnitStep FxDomain_UnitStep(const X86Xmm& s, uint32_t L1, uint32_t L2) {
    FxUnitStep u{};
    u.src = 0x007C9140;
    if (s.f[0] == 0.0f) return u;
    u.abs = PsAndn(PsLoad(0x007C90C0), s);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L1 + i * 4, u.abs.u[i]);
    X86Xmm r = s;
    float root = std::sqrt(u.abs.f[0]);
    float inv = 1.0f / root;
    r.f[0] = inv;
    kernel::W32(L1, r.u[0]);
    u.rs = PsLoad(L1);
    u.e = u.rs;
    float e = u.e.f[0];
    e = e * u.rs.f[0];
    e = e * u.abs.f[0];
    u.e.f[0] = e;
    u.n = PsLoad(0x007C9100);
    float n = u.n.f[0];
    n = n - e;
    n = n * u.rs.f[0];
    n = n * g(0x007C9110);
    u.n.f[0] = n;
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L2 + i * 4, u.n.u[i]);
    u.src = L2;
    return u;
}

// a squared length as the domain code takes it: the vector squared, lanes 1 and 2 added to lane 0
static X86Xmm FxDomain_LengthSq(const X86Xmm& v, X86Xmm& lane2, X86Xmm& lane1) {
    X86Xmm s = PsMul(v, v);
    lane2 = PsSplat(s, 2);
    lane1 = PsSplat(s, 1);
    float t = s.f[0];
    t = t + lane1.f[0];
    t = t + lane2.f[0];
    s.f[0] = t;
    return s;
}

// a disc or circle domain (ecx, table `table`) set up from a centre (+0x10), a normal and a radius (+0x1c): the
// normal made unit length, the first axis (+0x20) the normal's lanes swapped (0xc6) and signed (0x7c92b0), or, when
// that is shorter than 0x83eca0 squared, its x and y swapped and signed (0x7c92c0), made unit length; the second axis
// (+0x30) their cross product made unit length (as FxDomain_UnitStep), all through 16-byte aligned locals. eax the
// domain
static void FxPlaneDomain_Init(uint32_t domain, uint32_t centre, uint32_t normal, uint32_t radius, uint32_t table) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, L1 = A - 0x20, L2 = A - 0x10;
    kernel::W32(A - 0x30, ctx.esi);
    at<uint32_t>(domain, 0) = table;
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L1 + i, at<uint32_t>(centre, i));
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(domain, 0x10 + i) = kernel::R32(L1 + i);
    at<uint32_t>(domain, 0x1C) = radius;
    X86Xmm x0 = PsLoad(normal), x1, x2, x3, x5 = ctx.xmm[5], x6 = ctx.xmm[6];
    X86Xmm x4 = SsScalar(0);
    // the normal
    x1 = FxDomain_LengthSq(x0, x2, x3);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L1 + i * 4, x1.u[i]);
    FxUnitStep u = FxDomain_UnitStep(x1, L1, L2);
    if (u.src == L2) {
        x2 = u.n;
        x1 = u.rs;
        x5 = u.e;
        x3 = PsLoad(0x007C9110);
    } else {
        x2 = SsScalar(x1.u[0]);
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L1 + i, kernel::R32(u.src + i));
    x2 = PsSplat(PsLoad(L1), 0);
    x0 = PsMul(x0, x2);
    x2 = PsMul(PsShuffle(x0, 2, 1, 0, 3), PsLoad(0x007C92B0));
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L1 + i * 4, x2.u[i]);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(domain, 0x20 + i) = kernel::R32(L1 + i);
    // the first axis
    x1 = FxDomain_LengthSq(PsLoad(domain + 0x20), x2, x3);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L2 + i * 4, x1.u[i]);
    x1 = SsScalar(title_global<uint32_t>(0x0083ECA0));
    if (x1.f[0] > std::bit_cast<float>(kernel::R32(L2))) {
        x1 = PsLoad(0x007C92C0);
        x2 = PsMul(PsShuffle(x0, 1, 0, 2, 3), x1);
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(domain, 0x20 + i * 4) = x2.u[i];
    }
    x2 = PsLoad(domain + 0x20);
    x1 = FxDomain_LengthSq(x2, x3, x5);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L2 + i * 4, x1.u[i]);
    u = FxDomain_UnitStep(x1, L1, L2);
    if (u.src == L2) {
        x3 = u.n;
        x1 = u.rs;
        x6 = u.e;
        x5 = PsLoad(0x007C9110);
    } else {
        x3 = SsScalar(x1.u[0]);
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L1 + i, kernel::R32(u.src + i));
    x1 = PsLoad(L1);
    x3 = PsSplat(x1, 0);
    x2 = PsMul(x2, x3);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(domain, 0x20 + i * 4) = x2.u[i];
    // the second axis
    x1 = PsLoad(domain + 0x20);
    x2 = PsMul(PsShuffle(x0, 1, 2, 0, 3), x1);
    x3 = PsShuffle(x1, 1, 2, 0, 3);
    x0 = PsMul(x0, x3);
    x0 = PsSub(x0, x2);
    x1 = PsShuffle(x0, 1, 2, 0, 3);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L1 + i * 4, x1.u[i]);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(domain, 0x30 + i) = kernel::R32(L1 + i);
    x1 = PsLoad(domain + 0x30);
    x0 = FxDomain_LengthSq(x1, x2, x3);
    for (uint32_t i = 0; i < 4; i++) kernel::W32(L2 + i * 4, x0.u[i]);
    u = FxDomain_UnitStep(x0, L1, L2);
    if (u.src == L2) {
        x2 = u.n;
        x0 = u.rs;
        x4 = u.e;
        x3 = PsLoad(0x007C9110);
    } else {
        x2 = SsScalar(x0.u[0]);
    }
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L1 + i, kernel::R32(u.src + i));
    x0 = PsLoad(L1);
    x2 = PsSplat(x0, 0);
    x1 = PsMul(x1, x2);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(domain, 0x30 + i * 4) = x1.u[i];
    ctx.xmm[0] = x0;
    ctx.xmm[1] = x1;
    ctx.xmm[2] = x2;
    ctx.xmm[3] = x3;
    ctx.xmm[4] = x4;
    ctx.xmm[5] = x5;
    ctx.xmm[6] = x6;
    ctx.eax = domain;
}

void FxDiscDomain_Init(uint32_t domain, uint32_t centre, uint32_t normal, uint32_t radius) {
    FxPlaneDomain_Init(domain, centre, normal, radius, 0x007C93A8);
}
void FxCircleDomain_Init(uint32_t domain, uint32_t centre, uint32_t normal, uint32_t radius) {
    FxPlaneDomain_Init(domain, centre, normal, radius, 0x007C93C0);
}

// an axis frame from a direction (`dir`, 16-byte aligned): `forward` the direction made unit length, `right` the
// cross product with a helper axis (the forward's lanes turned (y, z, x) when its |z| is above 0x83f148, else
// 0x7c6cb0 times 0x7c6c80) made unit length and scaled by 0x909984, `up` their cross product made unit length (unit
// lengths by rsqrtss and one Newton step, 0x7c6bf0, 0x7c6c30, 0x7c6c40; 0x7c6c70 for a length squared equal to
// 0x83eafc), all through 16-byte aligned locals. eax `up`, xmm0 to xmm7 as the code leaves them
uint32_t FxAxis_Frame(uint32_t dir, uint32_t forward, uint32_t right, uint32_t up) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    kernel::W32(entry - 4, ctx.ebp);
    const uint32_t A = (entry - 4) & ~15u, P = A - 0x30, Q = A - 0x20, T = A - 0x10;
    const float zero = g(0x0083EAFC);
    X86Xmm x0, x1, x3, x4, x7 = ctx.xmm[7];
    X86Xmm x2 = PsLoad(dir), x5 = PsLoad(0x007C6BF0), x6 = PsLoad(0x007C6C30);
    auto store = [](uint32_t a, const X86Xmm& v) {
        for (uint32_t i = 0; i < 4; i++) kernel::W32(a + i * 4, v.u[i]);
    };
    auto copy = [](uint32_t to, uint32_t from) {
        for (uint32_t i = 0; i < 16; i += 4) kernel::W32(to + i, kernel::R32(from + i));
    };
    // the forward axis
    x0 = FxDomain_LengthSq(x2, x1, x3);
    store(T, x0);
    x1 = SsScalar(kernel::R32(T));
    uint32_t src = 0x007C6C70;
    if (!(x1.f[0] == zero)) {
        x1 = PsAndn(x5, x0);
        store(T, x1);
        float root = std::sqrt(x1.f[0]);
        float rs = 1.0f / root;
        x0.f[0] = rs;
        kernel::W32(T, x0.u[0]);
        x0 = PsLoad(T);
        x3 = x0;
        float e = x3.f[0];
        e = e * x0.f[0];
        e = e * x1.f[0];
        x3.f[0] = e;
        x1 = x6;
        float n = x1.f[0];
        n = n - e;
        n = n * x0.f[0];
        n = n * g(0x007C6C40);
        x1.f[0] = n;
        store(T, x1);
        src = T;
    }
    copy(P, src);
    x0 = PsLoad(P);
    x1 = PsSplat(x0, 0);
    x2 = PsMul(x2, x1);
    // the helper axis
    x0 = PsSplat(x2, 2);
    x1 = PsAndn(x5, x0);
    store(T, x1);
    x0 = SsScalar(kernel::R32(T));
    store(Q, x2);
    if (x0.f[0] > g(0x0083F148)) {
        x0 = PsShuffle(x2, 1, 2, 0, 0);
    } else {
        x1 = PsSplat(PsLoad(0x007C6C80), 0);
        x0 = PsMul(PsLoad(0x007C6CB0), x1);
    }
    // the right axis
    x3 = PsShuffle(x2, 1, 2, 0, 3);
    x4 = PsMul(x3, x0);
    x1 = PsShuffle(x0, 1, 2, 0, 3);
    x0 = PsMul(x2, x1);
    x1 = PsSub(x0, x4);
    x1 = PsShuffle(x1, 1, 2, 0, 3);
    x0 = FxDomain_LengthSq(x1, x4, x7);
    store(T, x0);
    x4 = SsScalar(kernel::R32(T));
    src = 0x007C6C70;
    if (!(x4.f[0] == zero)) {
        x4 = PsAndn(x5, x0);
        store(T, x4);
        float root = std::sqrt(x4.f[0]);
        float rs = 1.0f / root;
        x0.f[0] = rs;
        kernel::W32(T, x0.u[0]);
        x0 = PsLoad(T);
        x7 = x0;
        float e = x7.f[0];
        e = e * x0.f[0];
        e = e * x4.f[0];
        x7.f[0] = e;
        x4 = x6;
        float n = x4.f[0];
        n = n - e;
        n = n * x0.f[0];
        n = n * g(0x007C6C40);
        x4.f[0] = n;
        store(T, x4);
        src = T;
    }
    copy(P, src);
    x0 = PsLoad(P);
    x4 = PsSplat(x0, 0);
    x1 = PsMul(x1, x4);
    // the up axis
    x0 = PsMul(PsShuffle(x1, 1, 2, 0, 3), x2);
    x2 = PsMul(x1, x3);
    x2 = PsSub(x2, x0);
    x2 = PsShuffle(x2, 1, 2, 0, 3);
    x0 = FxDomain_LengthSq(x2, x3, x4);
    store(T, x0);
    x3 = SsScalar(kernel::R32(T));
    src = 0x007C6C70;
    if (!(x3.f[0] == zero)) {
        x5 = PsAndn(x5, x0);
        x0 = x5;
        store(T, x0);
        float root = std::sqrt(x0.f[0]);
        float rs = 1.0f / root;
        x3.f[0] = rs;
        kernel::W32(T, x3.u[0]);
        x3 = PsLoad(T);
        x4 = x3;
        float e = x4.f[0];
        e = e * x3.f[0];
        e = e * x0.f[0];
        x4.f[0] = e;
        float n = x6.f[0];
        n = n - e;
        n = n * x3.f[0];
        n = n * g(0x007C6C40);
        x6.f[0] = n;
        store(T, x6);
        src = T;
    }
    copy(P, src);
    x0 = PsLoad(P);
    x3 = PsSplat(x0, 0);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(forward, i) = kernel::R32(Q + i);
    x0 = PsSplat(SsScalar(title_global<uint32_t>(0x00909984)), 0);
    x1 = PsMul(x1, x0);
    store(P, x1);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(right, i) = kernel::R32(P + i);
    x2 = PsMul(x2, x3);
    store(T, x2);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(up, i) = kernel::R32(T + i);
    ctx.xmm[0] = x0;
    ctx.xmm[1] = x1;
    ctx.xmm[2] = x2;
    ctx.xmm[3] = x3;
    ctx.xmm[4] = x4;
    ctx.xmm[5] = x5;
    ctx.xmm[6] = x6;
    ctx.xmm[7] = x7;
    ctx.ecx = kernel::R32(T + 8);
    ctx.edx = kernel::R32(T + 0xC);
    return up;
}

// the quad op renderers (0x40 bytes of the allocator, aligned 16, set up by `ctor`) and the grid op renderers (0x50
// bytes) from a parameter block (`params`: rows +0 of 16 bytes, count word +6): a description in locals of the rows'
// second values, the third and fourth of one row, four 1s and three slots for up to three optional rows (by the
// count: one row to the first slot; two to the last two; three or four to all three, a fourth row then given by value
// to 0x99100). The compiler's other copies go to locals no result reads. eax the renderer, or 0
static uint32_t FxRenderer_NewDescribed(uint32_t params, uint32_t ctor, bool grid) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t rows = at<uint32_t>(params, 0);
    auto y = [&](uint32_t k) { return at<uint32_t>(rows + k * 16, 4); };
    const uint32_t one = title_global<uint32_t>(0x0083EB20);
    const uint32_t D = grid ? entry - 0x38 : entry - 0x30;
    const uint32_t first = grid ? 5 : 3, axis_row = grid ? 4 : 2;
    StackDepth frame(grid ? 0x54 : 0x48);  // the locals, then esi and edi (and ebx first for a grid)
    kernel::W32(D + 0, y(0));
    kernel::W32(D + 4, y(1));
    for (uint32_t i = 0; i < 3; i++) kernel::W32(D + 8 + i * 4, at<uint32_t>(rows + axis_row * 16, 4 + i * 4));
    for (uint32_t i = 0; i < 4; i++) kernel::W32(D + 0x14 + i * 4, one);
    for (uint32_t i = 0; i < 3; i++) kernel::W32(D + 0x24 + i * 4, 0);
    if (grid) {
        kernel::W32(D + 0x30, y(2));
        kernel::W32(D + 0x34, y(3));
    }
    const uint32_t extra = uint32_t(int32_t(at<int16_t>(params, 6))) - (first + 1);
    X86Xmm x0 = SsScalar(0);
    for (uint32_t i = 1; i < 4; i++) x0.u[i] = 0;
    if (extra == 0) {
        kernel::W32(D + 0x24, y(first));
    } else if (extra == 1) {
        kernel::W32(D + 0x28, y(first));
        kernel::W32(D + 0x2C, y(first + 1));
        x0 = SsScalar(y(first + 1));
    } else if (extra <= 3) {
        kernel::W32(D + 0x24, y(first));
        kernel::W32(D + 0x28, y(first + 1));
        kernel::W32(D + 0x2C, y(first + 2));
        x0 = SsScalar(y(first + 2));
    }
    ctx.xmm[0] = x0;
    ctx.xmm[1] = SsScalar(one);
    if (extra == 3) {
        const uint32_t row = rows + (first + 3) * 16;
        CallRegs(0x00099100, {{&X86Context::eax, at<uint32_t>(row, 0xC)}, {&X86Context::ecx, D},
                              {&X86Context::edx, at<uint32_t>(row, 8)}},
                 {at<uint32_t>(row, 0), at<uint32_t>(row, 4), at<uint32_t>(row, 8), at<uint32_t>(row, 0xC)});
    }
    const uint32_t alloc = title_global<uint32_t>(0x008BB760);
    const uint32_t r = CallRegs(at<uint32_t>(at<uint32_t>(alloc, 0), 4), {{&X86Context::eax, at<uint32_t>(alloc, 0)},
                                                                         {&X86Context::ecx, alloc},
                                                                         {&X86Context::edx, at<uint32_t>(alloc, 0)}},
                                {grid ? 0x50u : 0x40u, 0x10});
    if (r == 0) return 0;
    return CallRegs(ctor, {{&X86Context::eax, r}, {&X86Context::ecx, r}}, {D});
}

uint32_t FxRenderer_NewOp53(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009EF00, false); }
uint32_t FxRenderer_NewOp5b(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009EBC0, false); }
uint32_t FxRenderer_NewOpd5(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009E940, false); }
uint32_t FxRenderer_NewOpdd(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009E530, false); }
uint32_t FxRenderer_NewOpGrid(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009ED10, true); }
uint32_t FxRenderer_NewOp15b(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009EA80, true); }
uint32_t FxRenderer_NewOp9d5(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009E800, true); }
uint32_t FxRenderer_NewOp1dd(uint32_t params) { return FxRenderer_NewDescribed(params, 0x0009E6C0, true); }

// a domain made from its four-character id (`id` +0, when given and not 0) or its name (`name`, compared byte by byte
// with each domain's name, the terminator included, as repe cmpsb does) and a parameter block (`params` +0: values
// +4.. and +0x14.., a radius +0x24): points, lines, boxes, planes, cylinders, discs, circles, spheres, hemispheres,
// sphere surfaces and uniform ranges (0x7c5ac0, its two values in order; 0x7c5af0, one value), their vectors built
// in the frame's 16-byte aligned locals (0x97c90, 0x990c0). eax the domain, or 0 (NULL, unknown, out of memory)
uint32_t FxDomain_Create(uint32_t name, uint32_t id, uint32_t params) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp, saved_ebp = ctx.ebp;
    kernel::W32(entry - 4, saved_ebp);
    const uint32_t A = (entry - 4) & ~15u, E = A - 0x110;
    kernel::W32(A - 0x10C, ctx.esi);
    kernel::W32(A - 0x110, ctx.edi);
    ctx.ebp = entry - 4;
    ctx.esp = E;
    auto leave = [&](uint32_t r) {
        ctx.esp = entry;
        ctx.ebp = saved_ebp;
        return r;
    };
    auto alloc = [&](uint32_t size, uint32_t align) {
        const uint32_t a = title_global<uint32_t>(0x008BB760);
        return CallRegs(at<uint32_t>(at<uint32_t>(a, 0), 4), {{&X86Context::eax, at<uint32_t>(a, 0)},
                                                             {&X86Context::ecx, a}},
                        {size, align});
    };
    enum Kind { kNone, kPoint1, kPoint3, kBox1, kBox3, kPlane1, kPlane3, kCyl, kUniRange, kUniValue, kDisc, kCircle,
                kSphere, kYHemi, kZHemi, kSurface, kLine };
    Kind kind = kNone;
    const uint32_t four = id != 0 ? at<uint32_t>(id, 0) : 0;
    if (four != 0) {
        switch (four) {
        case 0x31644275u: kind = kPoint1; break;
        case 0x33644275u: kind = kPoint3; break;
        case 0x31644278u: kind = kBox1; break;
        case 0x33644278u: kind = kBox3; break;
        case 0x31645074u: kind = kPlane1; break;
        case 0x33645074u: kind = kPlane3; break;
        case 0x52676242u: kind = kCyl; break;
        case 0x55764652u: kind = kUniRange; break;
        case 0x5576466Du: kind = kUniValue; break;
        case 0x44697363u: kind = kDisc; break;
        case 0x4372636Cu: kind = kCircle; break;
        case 0x53706865u: kind = kSphere; break;
        case 0x59485370u: kind = kYHemi; break;
        case 0x5A485370u: kind = kZHemi; break;
        case 0x53705375u: kind = kSurface; break;
        case 0x4C696E65u: kind = kLine; break;
        default: return leave(0);
        }
    } else {
        auto same = [&](uint32_t text, uint32_t n) {
            for (uint32_t i = 0; i < n; i++)
                if (at<uint8_t>(name, i) != title_global<uint8_t>(text + i)) return false;
            return true;
        };
        static const struct { uint32_t text, n; Kind kind; } names[] = {
            {0x007C5C4C, 0x0C, kNone},    {0x007C5C40, 0x0C, kBox1},     {0x007C5C34, 0x0C, kBox3},
            {0x007C5C24, 0x0D, kCyl},     {0x007C5C14, 0x0E, kUniRange}, {0x007C5C04, 0x0E, kPlane1},
            {0x007C5BF4, 0x0E, kPlane3},  {0x007C5BE8, 0x09, kUniValue}, {0x007C5BDC, 0x0B, kDisc},
            {0x007C5BCC, 0x0D, kCircle},  {0x007C5BBC, 0x0D, kSphere},   {0x007C5BA8, 0x12, kYHemi},
            {0x007C5B94, 0x12, kZHemi},   {0x007C5B80, 0x14, kSurface},  {0x007C5B70, 0x0D, kLine},
            {0x007C5B60, 0x0D, kPoint1},  {0x007C5B50, 0x0D, kPoint3},
        };
        for (const auto& n : names)
            if (same(n.text, n.n)) {
                kind = n.kind;
                break;
            }
    }
    if (kind == kNone) return leave(0);
    const uint32_t b = at<uint32_t>(params, 0);
    auto copy3 = [&](uint32_t out, uint32_t in) { return Call(0x00097C90, {out, in}); };
    auto vec4 = [&](uint32_t out, uint32_t in) { return Call(0x000990C0, {out, in}); };
    switch (kind) {
    case kPoint1: return leave(Call(0x0009A470, {at<uint32_t>(b, 4), at<uint32_t>(b, 0x14)}));
    case kBox1: return leave(Call(0x0009A2A0, {at<uint32_t>(b, 4), at<uint32_t>(b, 0x14)}));
    case kPlane1: return leave(Call(0x0009A3D0, {at<uint32_t>(b, 4)}));
    case kPoint3:
        for (uint32_t i = 0; i < 12; i += 4) {
            kernel::W32(E + 0x10 + i, at<uint32_t>(b, 0x14 + i));
            kernel::W32(E + 0x20 + i, at<uint32_t>(b, 4 + i));
        }
        return leave(Call(0x0009A4C0, {E + 0x20, E + 0x10}));
    case kPlane3: return leave(Call(0x0009A400, {copy3(E + 0x6C, b)}));
    case kBox3:
    case kCyl: {
        const bool box = kind == kBox3;
        const uint32_t r1 = copy3(box ? E + 0x78 : E + 0x54, b + 0x10);
        const uint32_t r2 = copy3(box ? E + 0x84 : E + 0x60, b);
        return leave(Call(0x0009A2F0, {r2, r1}));
    }
    case kDisc:
    case kCircle: {
        const bool disc = kind == kDisc;
        const uint32_t obj = alloc(0x40, 0x10);
        if (obj == 0) return leave(0);
        const uint32_t radius = at<uint32_t>(b, 0x24);
        const uint32_t r1 = vec4(disc ? E + 0xF0 : E + 0x90, b + 0x10);
        const uint32_t r2 = vec4(disc ? E + 0xD0 : E + 0xB0, b);
        return leave(CallRegs(disc ? 0x000A5A80 : 0x000A5F20, {{&X86Context::ecx, obj}, {&X86Context::esi, b},
                                                               {&X86Context::edi, obj}},
                              {r2, r1, radius}));
    }
    case kSphere:
    case kYHemi:
    case kZHemi:
    case kSurface: {
        const uint32_t local = kind == kSphere ? E + 0xC0 : kind == kYHemi ? E + 0x100 : kind == kZHemi ? E + 0xE0
                                                                                                       : E + 0xA0;
        const uint32_t init = kind == kSphere ? 0x000A4ED0 : kind == kYHemi ? 0x000A4FD0 : kind == kZHemi
                                                                                         ? 0x000A50E0
                                                                                         : 0x000A51F0;
        const uint32_t obj = alloc(0x20, 0x10);
        if (obj == 0) return leave(0);
        const uint32_t radius = at<uint32_t>(b, 0x14);
        const uint32_t r = vec4(local, b);
        return leave(CallRegs(init, {{&X86Context::ecx, obj}, {&X86Context::esi, obj}}, {r, radius}));
    }
    case kLine: {
        const uint32_t obj = alloc(0x30, 0x10);
        if (obj == 0) return leave(0);
        for (uint32_t i = 0; i < 3; i++) kernel::W32(E + 0x30 + i * 4, at<uint32_t>(b, 0x14 + i * 4));
        kernel::W32(E + 0x3C, at<uint32_t>(b, 0x14));
        for (uint32_t i = 0; i < 3; i++) kernel::W32(E + 0x40 + i * 4, at<uint32_t>(b, 4 + i * 4));
        kernel::W32(E + 0x4C, at<uint32_t>(b, 4));
        ctx.xmm[0] = PsLoad(E + 0x40);
        ctx.xmm[1] = SsScalar(at<uint32_t>(b, 8));
        return leave(CallRegs(0x000A52F0, {{&X86Context::ecx, obj}}, {E + 0x40, E + 0x30}));
    }
    case kUniRange:
    case kUniValue: {
        const bool range = kind == kUniRange;
        const float lo = float(int32_t(at<uint32_t>(b, 4)));
        kernel::W32(E + 0x10, std::bit_cast<uint32_t>(lo));
        float hi = 0.0f;
        if (range) {
            hi = float(int32_t(at<uint32_t>(b, 0x14)));
            kernel::W32(E + 0x14, std::bit_cast<uint32_t>(hi));
        }
        ctx.xmm[0].f[0] = range ? hi : lo;
        const uint32_t obj = alloc(range ? 0xC : 8, 4);
        if (obj == 0) return leave(0);
        ctx.xmm[0] = SsScalar(std::bit_cast<uint32_t>(lo));
        at<uint32_t>(obj, 0) = range ? 0x007C5AC0 : 0x007C5AF0;
        at<float>(obj, 4) = lo;
        if (range) {
            ctx.xmm[1] = SsScalar(std::bit_cast<uint32_t>(hi));
            at<float>(obj, 8) = hi;
            if (lo > hi) {
                at<float>(obj, 4) = hi;
                at<float>(obj, 8) = lo;
            }
        }
        return leave(obj);
    }
    default: return leave(0);
    }
}

// empty effect stubs (a lone ret)
void FxNop_97190() {}
void FxNop_9B960() {}

// the effect pools (0x909f08) cleared: a tail jump to 0x9bff0 with the pools in ecx
uint32_t FxPools_Clear() { return CallReg(&X86Context::ecx, title_global<uint32_t>(0x00909F08), 0x0009BFF0, {}); }

// an effect op's draw (ecx) passed on as a pointer to a local holding it (the op kind's own draw `fn`). eax as `fn`
// leaves it
uint32_t FxOp_DrawThroughLocal(uint32_t op, uint32_t fn) {
    StackDepth local(4);  // push ecx
    const uint32_t slot = t_ctx->esp;
    at<uint32_t>(slot, 0) = op;
    return CallReg(&X86Context::ecx, slot, fn, {});
}

// the queued effect spawns (eax: their count +0x910, 0x210 bytes each from +0x920) each spawned (0x2a5810, the queue in edi) and the
// queue emptied. eax: the count as last read
uint32_t FX_FlushSpawnQueue(uint32_t q) {
    StackDepth pushes(8);  // esi, edi
    uint32_t n = at<uint32_t>(q, 0x910);
    if (n != 0) {
        StackDepth push_ebx(4);
        for (uint32_t i = 0; i < n; i++) {
            const uint32_t entry = q + 0x920 + i * 0x210;
            CallRegs(0x002A5810, {{&X86Context::ebx, entry}, {&X86Context::esi, i}, {&X86Context::edi, q}}, {entry});
            n = at<uint32_t>(q, 0x910);
        }
    }
    at<uint32_t>(q, 0x910) = 0;
    return n;
}

// an effect command of type 2 at an origin (eax: the command, its 16 bytes at +0x20): a local of the origin and the
// default vector (0x82e290) and the argument (the entity) in an aligned ebp frame, given to 0x2a6ab0. eax and xmm0
// as that leaves them; stdcall
uint32_t FXCmd_Type2AtOrigin(uint32_t cmd, uint32_t arg) {
    X86Context& ctx = *t_ctx;
    const uint32_t E = ctx.esp;
    const uint32_t saved_ebp = ctx.ebp;
    const uint32_t F = E - 4;
    kernel::W32(F, saved_ebp);
    ctx.ebp = F;
    const uint32_t L = (F & ~15u) - 0x30;
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L + 0x10 + i, title_global<uint32_t>(0x0082E290 + i));
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = at<uint32_t>(cmd, 0x20 + i * 4);
    for (uint32_t i = 0; i < 16; i += 4) kernel::W32(L + i, ctx.xmm[0].u[i / 4]);
    kernel::W32(L + 0x20, arg);
    ctx.esp = L;
    const uint32_t eax = CallRegs(0x002A6AB0, {{&X86Context::eax, cmd}, {&X86Context::ecx, arg}, {&X86Context::edx, L}}, {L});
    ctx.esp = E;
    ctx.ebp = saved_ebp;
    return eax;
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

// a particle action (apsParseActions) by four-character id (*id, when id is set and the id nonzero) or, failing that,
// by class name: a 0x1c-byte object from the effect allocator (0x8bb760, its +4 with 0x1c and 4) made into the action
// (the constructor the game jumps to: FxAction_Init with four fixed words, then the vtable) and returned. 0 for an
// unknown id or name, or when the allocation fails
namespace {

struct FxActionKind {
    uint32_t id;    // the four-character id the effect files use
    uint32_t name;  // the class name the game compares (length with its terminator)
    uint32_t length;
    // the constructor the game jumps to: FxAction_Init (0x9c520) with these four words, then the action's vtable
    uint32_t floats, words, c, bits, vtable;
};

// in the order the game compares the names
constexpr FxActionKind kFxActions[] = {
    {0x53726341, 0x007C5AB0, 13, 0x3, 0x10, 0, 0x200, 0x007C8DF0},
    {0x42727374, 0x007C5AA4, 12, 0x3, 0x10, 0, 0x200, 0x007C8E08},
    {0x4C696665, 0x007C5A94, 15, 0x2, 0x0, 1, 0x600, 0x007C8E38},
    {0x416C4664, 0x007C5A84, 16, 0x4, 0x0, 1, 0x610, 0x007C8E4C},
    {0x4146494F, 0x007C5A6C, 21, 0x5, 0x0, 1, 0x610, 0x007C8E60},
    {0x5246494F, 0x007C5A50, 27, 0x4, 0x0, 1, 0x1610, 0x007C8E74},
    {0x4C6E5363, 0x007C5A3C, 18, 0x3, 0x0, 1, 0x2, 0x007C8E88},
    {0x45785363, 0x007C5A24, 23, 0x3, 0x0, 1, 0x2, 0x007C8E9C},
    {0x4C536357, 0x007C5A0C, 23, 0x3, 0x0, 1, 0x4, 0x007C8EB0},
    {0x45536357, 0x007C59F0, 28, 0x3, 0x0, 1, 0x4, 0x007C8EC4},
    {0x4C536348, 0x007C59D8, 24, 0x3, 0x0, 1, 0x80, 0x007C8ED8},
    {0x45536348, 0x007C59B8, 29, 0x3, 0x0, 1, 0x80, 0x007C8EEC},
    {0x50734D76, 0x007C59A4, 19, 0x2, 0x0, 1, 0x801, 0x007C8F28},
    {0x4F4D6F76, 0x007C5990, 17, 0x2, 0x0, 1, 0x4821, 0x007C8F14},
    {0x4D6F7665, 0x007C5984, 11, 0x2, 0x0, 1, 0x2840, 0x007C8F00},
    {0x4D467856, 0x007C5968, 26, 0x6, 0x0, 1, 0x1, 0x007C8F3C},
    {0x466F7263, 0x007C595C, 12, 0x6, 0x0, 1, 0x800, 0x007C8F50},
    {0x436C5368, 0x007C5948, 17, 0xA, 0x0, 1, 0x608, 0x007C8F64},
    {0x566C4472, 0x007C5934, 19, 0x3, 0x0, 1, 0x800, 0x007C8F78},
    {0x41564472, 0x007C5918, 26, 0x3, 0x0, 1, 0x2000, 0x007C8F8C},
    {0x56415644, 0x007C58F8, 32, 0x3, 0x0, 1, 0x4000, 0x007C8FA0},
    {0x57505266, 0x007C58DC, 27, 0x9, 0x0, 1, 0x801, 0x007C8FB4},
    {0x55564672, 0x007C58C8, 19, 0x5, 0x0, 1, 0x100, 0x007C8FC8},
    {0x416E6754, 0x007C58AC, 25, 0x2, 0x0, 1, 0x840, 0x007C8FDC},
    {0x41544558, 0x007C5890, 25, 0x2, 0x0, 1, 0x40, 0x007C8FF0},
    {0x41544559, 0x007C5874, 25, 0x2, 0x0, 1, 0x40, 0x007C9004},
    {0x4154455A, 0x007C5858, 25, 0x2, 0x0, 1, 0x40, 0x007C9018},
    {0x50417472, 0x007C5840, 21, 0x6, 0x0, 1, 0x801, 0x007C902C},
    {0x4C417472, 0x007C582C, 20, 0x9, 0x0, 1, 0x801, 0x007C9040},
    {0x444C4174, 0x007C5810, 25, 0x9, 0x0, 1, 0x801, 0x007C9054},
    {0x4B546175, 0x007C5800, 15, 0xB, 0x0, 1, 0xF8800, 0x007C9068},
    {0x53704163, 0x007C57F4, 12, 0x5, 0x0, 1, 0x500001, 0x007C907C},
    {0x53704465, 0x007C57E0, 19, 0x3, 0x0, 1, 0x200001, 0x007C9090},
    {0x5472616A, 0x007C57CC, 17, 0x4, 0x0, 1, 0x3800041, 0x007C90A4},
    {0x5253706E, 0x007C57B8, 18, 0x3, 0x11, 0, 0x200, 0x007C8E20},
};

// repe cmpsb over `length` bytes: equal when every byte is
bool FxNameIs(uint32_t name, uint32_t text, uint32_t length) {
    for (uint32_t i = 0; i < length; i++) {
        if (at<uint8_t>(name, i) != at<uint8_t>(text, i)) return false;
    }
    return true;
}

}  // namespace

uint32_t apsParseActions(uint32_t name, uint32_t id_ptr) {
    X86Context& ctx = *t_ctx;
    const uint32_t E = ctx.esp;
    kernel::W32(E - 4, ctx.esi);
    kernel::W32(E - 8, ctx.edi);
    const uint32_t id = id_ptr != 0 ? at<uint32_t>(id_ptr, 0) : 0;
    const FxActionKind* found = nullptr;
    for (const FxActionKind& kind : kFxActions) {
        if (id != 0 ? kind.id == id : FxNameIs(name, kind.name, kind.length)) {
            found = &kind;
            break;
        }
    }
    if (found == nullptr) return 0;
    uint32_t object = 0;
    {
        StackDepth pushes(8);
        const uint32_t allocator = title_global<uint32_t>(0x008BB760);
        object = CallReg(&X86Context::ecx, allocator, at<uint32_t>(at<uint32_t>(allocator, 0), 4), {0x1C, 4});
    }
    if (object == 0) return 0;
    // the constructor (reached by a jump, so at the caller's depth): esi pushed, FxAction_Init, the vtable
    kernel::W32(E - 4, ctx.esi);
    {
        StackDepth push_esi(4);
        CallRegs(0x0009C520, {{&X86Context::ecx, object}, {&X86Context::esi, object}},
                 {found->floats, found->words, found->c, found->bits});
    }
    at<uint32_t>(object, 0) = found->vtable;
    return object;
}

// an effect file (FX_LoadEffectFile; the stream in eax, the name and zone on the stack): the effect object (0xd0 bytes,
// 16-aligned, 0x96c20) with its matrix, three floats (+0x40..+0x48) and scale (+0x4c), from version 1.02 on (0x83f000)
// the particle limit (+0x68 its absolute value), then each stage (count, two floats, flag, renderer by id with its
// parameter list, actions by id with their values and domains), then each emitter (name, three words), and 0x96630.
// Returns the effect, or 0 (nothing freed) when an action value has an unknown type.
// Every local lives in the game's frame at the original's offsets (aligned ebp frame, 0x174 bytes, then ebx, esi and
// edi pushed): the parameter buffers keep what earlier parameters left in them, and the word handed to 0x290150 has
// three bytes of whatever its slot held.
uint32_t FX_LoadEffectFile(uint32_t stream, uint32_t name, uint32_t zone) {
    X86Context& ctx = *t_ctx;
    using R = X86Context;
    const uint32_t E = ctx.esp;
    const uint32_t saved_ebp = ctx.ebp, saved_ebx = ctx.ebx, saved_esi = ctx.esi, saved_edi = ctx.edi;
    const uint32_t F = E - 4;
    kernel::W32(F, saved_ebp);
    ctx.ebp = F;
    const uint32_t B = (F & ~15u) - 0x174 - 12;
    kernel::W32(B + 8, saved_ebx);
    kernel::W32(B + 4, saved_esi);
    kernel::W32(B, saved_edi);
    ctx.esp = B;
    ctx.edi = stream;
    ctx.ebx = 0;
    auto V = [B](uint32_t off) -> uint32_t& { return at<uint32_t>(B, off); };
    auto H = [B](uint32_t off) -> uint16_t& { return at<uint16_t>(B, off); };
    auto ReadInt = [&]() { return CallReg(&R::ecx, stream, 0x000557C0, {}); };
    auto ReadUInt = [&]() { return CallReg(&R::ecx, stream, 0x00055800, {}); };
    auto ReadFloat = [&]() {
        CallReg(&R::ecx, stream, 0x00055840, {});
        const uint32_t bits = Bits(float(X87_ST(0)));
        x87_pop(ctx);
        return bits;
    };
    auto SkipFloat = [&]() {
        CallReg(&R::ecx, stream, 0x00055840, {});
        x87_pop(ctx);
    };
    auto Finish = [&](uint32_t eax) {
        ctx.ebx = saved_ebx, ctx.esi = saved_esi, ctx.edi = saved_edi;
        ctx.esp = E;
        ctx.ebp = saved_ebp;
        return eax;
    };
    // an emitter's or a value's name: at most 0x7f characters into +0xb0, the length (word at len_off) kept as a byte
    // at +0x12f, then terminated
    auto ReadName = [&](uint32_t len_off) {
        at<uint8_t>(B, 0x12F) = 0;
        at<uint8_t>(B, 0xB0) = 0;
        CallReg(&R::ecx, stream, 0x00055880, {B + 0xB0, B + len_off, 0x7F});
        const uint8_t length = at<uint8_t>(B, len_off);
        at<uint8_t>(B, 0x12F) = length;
        at<uint8_t>(B, 0xB0 + length) = 0;
    };
    // a parameter list (+off: data, short capacity, short count) given back to the effect allocator, 0x909948 cleared
    // around the call (kept at +save)
    auto FreeList = [&](uint32_t off, uint32_t save) {
        const uint32_t data = V(off);
        if (data == 0) return;
        V(save) = title_global<uint32_t>(0x00909948);
        const uint32_t allocator = title_global<uint32_t>(0x008BB760);
        title_global<uint32_t>(0x00909948) = 0;
        CallReg(&R::ecx, allocator, at<uint32_t>(at<uint32_t>(allocator, 0), 8), {data});
        title_global<uint32_t>(0x00909948) = V(save);
        V(off) = 0;
        H(off + 4) = 0;
        H(off + 6) = 0;
    };

    const uint32_t memory = Call(0x00042C60, {0x10, 0xD0});
    V(0x28) = memory != 0 ? CallReg(&R::ecx, memory, 0x00096C20, {name}) : 0;
    ReadInt();
    V(0x2C) = ReadFloat();
    ctx.esi = B + 0x140;
    for (V(0x18) = 4; V(0x18) != 0; V(0x18)--) {
        for (V(0x1C) = 4; V(0x1C) != 0; V(0x1C)--) {
            V(ctx.esi - B) = ReadFloat();
            ctx.esi += 4;
        }
    }
    const uint32_t effect = V(0x28);
    ctx.esi = effect;
    CallReg(&R::ecx, effect, 0x00096400, {B + 0x140});
    V(0x20) = ReadFloat();
    V(0x30) = ReadFloat();
    V(0x24) = ReadFloat();
    at<uint32_t>(effect, 0x4C) = ReadFloat();
    const float version = std::bit_cast<float>(V(0x2C));
    ctx.xmm[0].u[0] = V(0x2C), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    at<uint32_t>(effect, 0x40) = V(0x20);
    at<uint32_t>(effect, 0x44) = V(0x30);
    at<uint32_t>(effect, 0x48) = V(0x24);
    V(0x58) = 0x40;
    if (version >= g(0x0083F000)) {
        const uint32_t limit = ReadInt();
        V(0x58) = limit;
        at<uint32_t>(effect, 0x68) = int32_t(limit) < 0 ? 0u - limit : limit;
    }
    V(0x20) = ReadInt();
    CallReg(&R::ecx, effect, 0x000968D0, {V(0x20)});
    V(0x30) = 0;
    for (; int32_t(V(0x30)) < int32_t(V(0x20)); V(0x30)++) {
        V(0x50) = ReadInt();
        V(0x48) = ReadFloat();
        V(0x54) = ReadFloat();
        V(0x4C) = ReadInt();
        V(0x78) = ReadUInt();
        SkipFloat();
        V(0x34) = 0;
        H(0x38) = 0;
        H(0x3A) = 0;
        const uint32_t parameters = ReadInt();
        ctx.esi = parameters;
        CallReg(&R::ecx, B + 0x34, 0x00029760, {parameters});
        if (int32_t(parameters) > 0) {
            ctx.esi = B + 0x130;
            for (V(0x1C) = parameters; V(0x1C) != 0; V(0x1C)--) {
                const uint32_t parameter = Call(0x00238570, {});
                CallReg(&R::ecx, B + 0x34, 0x00029820, {parameter});
            }
        }
        const uint32_t renderer = Call(0x00098EC0, {0, B + 0x78, B + 0x34});
        ctx.esi = renderer;
        at<uint32_t>(renderer, 8) = V(0x58);
        V(0x74) = renderer;
        FreeList(0x34, 0x24);
        const uint32_t list_memory = Call(0x00042C10, {0x0C});
        V(0x1C) = list_memory != 0 ? CallReg(&R::ecx, list_memory, 0x0009CA70, {}) : 0;
        V(0x64) = ReadInt();
        V(0x24) = 0;
        if (V(0x64) != 0) {
            do {
                V(0x60) = ReadUInt();
                SkipFloat();
                const uint32_t action = Call(0x00097CD0, {0, B + 0x60});
                ctx.esi = action;
                V(0x70) = action;
                V(0x44) = ReadInt();
                for (V(0x18) = 0; int32_t(V(0x18)) < int32_t(V(0x44)); V(0x18)++) {
                    const uint32_t type = ReadInt();
                    if (type == 0) {
                        V(0x2C) = ReadFloat();
                        CallReg(&R::ecx, action, 0x0009C330, {V(0x18), V(0x2C)});
                    } else if (type == 1) {
                        ReadName(0x6C);
                        CallReg(&R::ecx, B + 0x90, 0x00011060, {B + 0xB0});
                        at<uint8_t>(B, 0x7C) = 0;
                        const uint32_t found = CallReg(&R::ebx, B + 0x90, 0x00290150,
                                                       {title_global<uint32_t>(0x0095F630), zone, 0, V(0x7C)});
                        CallReg(&R::ecx, action, 0x0009C330, {V(0x18), found});
                    } else {
                        return Finish(0);
                    }
                }
                V(0x68) = ReadInt();
                for (V(0x18) = 0; int32_t(V(0x18)) < int32_t(V(0x68)); V(0x18)++) {
                    V(0x5C) = ReadUInt();
                    SkipFloat();
                    V(0x3C) = 0;
                    H(0x40) = 0;
                    H(0x42) = 0;
                    const uint32_t n = ReadInt();
                    if (int32_t(n) > 0) {
                        ctx.esi = B + 0x80;
                        for (V(0x2C) = n; V(0x2C) != 0; V(0x2C)--) {
                            Call(0x00238570, {});
                            CallReg(&R::ecx, B + 0x3C, 0x00029820, {B + 0x80});
                        }
                        ctx.esi = action;
                    }
                    const uint32_t domain = Call(0x00098820, {0, B + 0x5C, B + 0x3C});
                    CallReg(&R::ecx, action, 0x0009C350, {V(0x18), domain});
                    FreeList(0x3C, 0x44);
                }
                CallReg(&R::ecx, V(0x1C), 0x0009CB00, {action});
                V(0x24)++;
            } while (V(0x24) < V(0x64));
            ctx.esi = V(0x74);
        }
        CallReg(&R::ecx, effect, 0x00096AF0,
                {V(0x30), V(0x50), V(0x48), V(0x54), ctx.esi, V(0x1C), V(0x4C) != 0 ? 1u : 0u});
    }
    ctx.esi = effect;
    V(0x20) = ReadInt();
    CallReg(&R::ecx, effect, 0x00096BB0, {V(0x20)});
    for (uint32_t i = 0; int32_t(i) < int32_t(V(0x20)); i++) {
        ctx.esi = i;
        ReadName(0x50);
        V(0x4C) = ReadInt();
        V(0x54) = ReadInt();
        V(0x48) = ReadInt();
        CallReg(&R::ecx, B + 0x90, 0x00011060, {B + 0xB0});
        CallReg(&R::ecx, effect, 0x00096500, {i, B + 0x90, V(0x4C), V(0x54), V(0x48)});
    }
    ctx.esi = effect;
    CallReg(&R::ecx, effect, 0x00096630, {});
    return Finish(effect);
}

// minps and maxps, lane by lane: the first operand where it is the smaller (larger), else the second (NaNs give the
// second)
static X86Xmm PsMin(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) a.u[i] = a.f[i] < b.f[i] ? a.u[i] : b.u[i];
    return a;
}
static X86Xmm PsMax(X86Xmm a, const X86Xmm& b) {
    for (uint32_t i = 0; i < 4; i++) a.u[i] = a.f[i] > b.f[i] ? a.u[i] : b.u[i];
    return a;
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

// an effect system's bounds (mins, then maxs, 32 bytes into out): every live emitter's (the system +0x54 its emitter
// pointers, +0x5a their count; an emitter live with +0xc0 set, its bounds at +0x60 and +0x70) taken in by minps and
// maxps from empty bounds (0x007c5000 in each lane, the maxs that with the signs flipped by 0x007c4db0). eax: past the
// last emitter pointer, edx: the end of them; xmm0 and xmm1: the maxs and mins
void FxSystem_GetBounds(uint32_t system, uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t big = title_global<uint32_t>(0x007C5000);
    X86Xmm mins;
    for (uint32_t i = 0; i < 4; i++) mins.u[i] = big;
    X86Xmm maxs = PsXor(PsLoad(0x007C4DB0), mins);
    const uint32_t first = at<uint32_t>(system, 0x54);
    const uint32_t end = first + uint32_t(int32_t(at<int16_t>(system, 0x5A))) * 4;
    for (uint32_t e = first; e != end; e += 4) {
        const uint32_t emitter = at<uint32_t>(e, 0);
        if (emitter == 0 || at<uint32_t>(emitter, 0xC0) == 0) continue;
        mins = PsMin(mins, PsLoad(emitter + 0x60));
        ctx.xmm[2] = PsLoad(emitter + 0x70);
        maxs = PsMax(maxs, ctx.xmm[2]);
    }
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = mins.u[i];
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, 0x10 + i * 4) = maxs.u[i];
    ctx.xmm[0] = maxs, ctx.xmm[1] = mins;
    ctx.eax = end, ctx.ecx = 0, ctx.edx = end;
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

// the sine and cosine of x together by the particle system's packed polynomial: lanes (x + c, x, x + c, x) with c a
// quarter turn (0x0083efe0) brought into range (sign mask 0x007c8700, scale 0x007c8830, the round-to-whole trick with
// 0x008bbbd0, offsets 0x007c8840 and 0x007c8850), then an odd polynomial (0x007c8860 ... 0x007c88a0) summed from the
// highest power down. Lane 0 into first, lane 1 into second. eax and ecx: the two out pointers; xmm0..xmm6 as the
// game's code leaves them
void apsSinCos(float x, uint32_t first, uint32_t second) {
    X86Context& ctx = *t_ctx;
    const uint32_t c = title_global<uint32_t>(0x0083EFE0);
    X86Xmm k;
    k.u[0] = c, k.u[1] = 0, k.u[2] = c, k.u[3] = 0;
    const X86Xmm round = PsLoad(0x008BBBD0);
    const X86Xmm c9 = PsLoad(0x007C88A0);
    X86Xmm xs;
    for (uint32_t i = 0; i < 4; i++) xs.f[i] = x;
    const X86Xmm a = PsAdd(xs, k);
    const X86Xmm mask = PsLoad(0x007C8700);
    const X86Xmm absa = PsAndn(mask, a);
    X86Xmm t = PsXor(mask, absa);
    t = PsMul(t, PsLoad(0x007C8830));
    X86Xmm r = PsSub(t, round);
    r = PsAdd(r, round);
    const X86Xmm off1 = PsLoad(0x007C8840);
    r = PsSub(r, t);
    const X86Xmm off2 = PsLoad(0x007C8850);
    r = PsSub(r, off1);
    X86Xmm v = PsAndn(mask, r);
    v = PsSub(v, off2);
    const X86Xmm v2 = PsMul(v, v);
    const X86Xmm v4 = PsMul(v2, v2);
    X86Xmm v3 = PsMul(v, v2);
    X86Xmm v5 = PsMul(v, v4);
    X86Xmm sum = PsMul(v5, v4);
    sum = PsMul(sum, c9);
    const X86Xmm c7 = PsLoad(0x007C8890);
    X86Xmm v7 = PsMul(v3, v4);
    const X86Xmm c5 = PsLoad(0x007C8880);
    v7 = PsMul(v7, c7);
    sum = PsAdd(sum, v7);
    v5 = PsMul(v5, c5);
    sum = PsAdd(sum, v5);
    const X86Xmm c3 = PsLoad(0x007C8870);
    v3 = PsMul(v3, c3);
    sum = PsAdd(sum, v3);
    const X86Xmm c1 = PsLoad(0x007C8860);
    v = PsMul(v, c1);
    sum = PsAdd(sum, v);
    at<uint32_t>(first, 0) = sum.u[0];
    at<uint32_t>(second, 0) = sum.u[1];
    ctx.xmm[0] = SsScalar(sum.u[1]);
    ctx.xmm[1] = c1, ctx.xmm[2] = c3, ctx.xmm[3] = c5, ctx.xmm[4] = sum, ctx.xmm[5] = c7, ctx.xmm[6] = v7;
    ctx.eax = first, ctx.ecx = second;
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
}  // namespace decomp

// the system in ecx
DECOMP_FUNC(00094800) {
    decomp::FxSystem_Stop(ctx.ecx);
    decomp::ReturnCdecl(ctx);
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

// the definition in ecx, the element and the value on the stack (ret 8)
DECOMP_FUNC(00096460) {
    const uint32_t element = decomp::Arg(ctx, 0), value = decomp::Arg(ctx, 1);
    const uint32_t elements = decomp::at<uint32_t>(ctx.ecx, 0x50);
    decomp::FxEffectDef_SetElementValue(ctx.ecx, element, value);
    ctx.eax = element * 0x3C;
    ctx.ecx = elements;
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

// the count on the stack (ret 4); the answer in eax
DECOMP_FUNC(0009F220) {
    const uint32_t pool = decomp::title_global<uint32_t>(0x00909F64);
    ctx.eax = decomp::apsPool_HasRoom(int32_t(decomp::Arg(ctx, 0)));
    ctx.ecx = decomp::at<uint32_t>(pool, 8) - decomp::at<uint32_t>(pool, 0xC);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 4;
}

// the system in ecx, an unused argument on the stack (ret 4)
DECOMP_FUNC(00094AB0) {
    ctx.eax = decomp::FxSystem_UpdateBounds(ctx.ecx);
    ctx.esp += 4 + 4;
}

// the action in ecx, the data and the time on the stack (ret 8); the count in eax
DECOMP_FUNC(000A0E50) {
    const uint32_t data = decomp::Arg(ctx, 0);
    const float time = decomp::ArgF(ctx, 1);
    ctx.eax = decomp::apsActionSource_Count(ctx.ecx, data, time);
    ctx.edx = data;
    ctx.esp += 4 + 8;
}

// the action in ecx, the data and the time on the stack (ret 8); the count in eax
DECOMP_FUNC(000A0E90) {
    const uint32_t data = decomp::Arg(ctx, 0);
    ctx.eax = decomp::apsActionBurst_Count(ctx.ecx, data);
    ctx.esp += 4 + 8;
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

// the instance in eax, the owner in ecx
DECOMP_FUNC(00296D80) {
    decomp::FxInstance_Init(ctx.eax, ctx.ecx);
    ctx.ecx = 2;
    ctx.edx = 0;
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

DECOMP_FUNC(000A1260) {
    decomp::LinearScale(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 5), 0x8E);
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

// the box in ecx, out on the stack (ret 4)
DECOMP_FUNC(00095990) {
    decomp::FxBox_Center(ctx.ecx, decomp::Arg(ctx, 0));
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

// the shake in ecx, the first amplitude in xmm0, the second on the stack (ret 4)
DECOMP_FUNC(002AE740) {
    decomp::CameraShake_SetAmplitude(ctx.ecx, ctx.xmm[0].f[0], decomp::ArgF(ctx, 0));
    ctx.esp += 4 + 4;
}

// the placement in eax
DECOMP_FUNC(00023A70) {
    decomp::FXCmd_InitPlacement(ctx.eax);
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

// the record in ecx; the record in eax
DECOMP_FUNC(00023CF0) {
    ctx.eax = decomp::FXCmd_RecordCtor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the queue in esi; the queue in eax
DECOMP_FUNC(0029FBD0) {
    ctx.eax = decomp::FXCmdQueue_Ctor(ctx.esi);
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

// the emitter in ecx, the origin on the stack (ret 4)
DECOMP_FUNC(00097340) {
    ctx.eax = decomp::FxEmitter_SetOrigin(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool in ecx, the index on the stack (ret 4); the slot in eax
DECOMP_FUNC(0009B810) {
    ctx.eax = decomp::FxPool_SlotAddress(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool in ecx, the table on the stack (ret 4); the pool in eax
DECOMP_FUNC(0009B6E0) {
    const uint32_t pool = ctx.ecx;
    decomp::FxPool_Init(pool, decomp::Arg(ctx, 0));
    ctx.eax = pool;
    ctx.esp += 4 + 4;
}

// the pool in ecx (the same code as 0x9bee0)
DECOMP_FUNC(0009BA60) {
    ctx.eax = decomp::apsMemoryPool_FreeSlots(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the list in eax, left there
DECOMP_FUNC(000237B0) {
    decomp::ParamList_Clear(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the set in ecx
DECOMP_FUNC(00023870) {
    ctx.eax = decomp::ParamSet_Destruct(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the list in eax, left there
DECOMP_FUNC(00023690) {
    decomp::ParamList_Init(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the handle's address in eax; the sound in eax
DECOMP_FUNC(00013890) {
    ctx.eax = decomp::SoundHandle_Resolve(ctx.eax);
    decomp::ReturnCdecl(ctx);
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

// the definition in ecx, the key on the stack (ret 4); the index in eax
DECOMP_FUNC(000964B0) {
    ctx.eax = decomp::FxSystemDef_FindEmitterByHash(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the choice in edi, the name in bx; the value's address in eax
DECOMP_FUNC(00024940) {
    ctx.eax = decomp::ParamChoice_GetValue(ctx.edi, uint16_t(ctx.ebx));
    decomp::ReturnCdecl(ctx);
}

// the command in ebx, the one copied on the stack (ret 4); the command in eax
DECOMP_FUNC(00024520) {
    ctx.eax = decomp::FxSpawnCmd_Copy(ctx.ebx, decomp::Arg(ctx, 0));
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

// the system in ecx; 1 when finished
DECOMP_FUNC(00094EF0) {
    ctx.eax = decomp::FxSystem_IsFinished(ctx.ecx);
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

// the view in ecx
DECOMP_FUNC(00094750) {
    ctx.eax = decomp::FxView_Reset(ctx.ecx);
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

// the list, the id and two values on the stack (ret 0x10): each matching effect's components' +8
DECOMP_FUNC(00296B80) {
    ctx.eax = decomp::FX_CallComponentsById(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 8, decomp::Arg(ctx, 2),
                                            decomp::Arg(ctx, 3), true);
    ctx.esp += 4 + 0x10;
}

// the box in ecx; the radius on the x87 stack
DECOMP_FUNC(00095D60) {
    decomp::FxBox_Radius(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A14D0) {
    decomp::VectorDrag(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 5),
                       0x97);
    ctx.esp += 4 + 0x18;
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

// the action in ecx; begin, end, the data, two unused and the time on the stack (ret 0x18)
DECOMP_FUNC(000A0FE0) {
    decomp::apsActionAlphaFadeInOut_Apply(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x18;
}

DECOMP_FUNC(000A1400) {
    decomp::apsActionMove_Apply(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::ArgF(ctx, 5));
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

// the effect in ecx
DECOMP_FUNC(00096420) {
    decomp::FxEffect_SetFlagC0(ctx.ecx, 0);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00096430) {
    decomp::FxEffect_SetFlagC0(ctx.ecx, 1);
    decomp::ReturnCdecl(ctx);
}

// the block on the stack
DECOMP_FUNC(0009BEA0) {
    ctx.eax = decomp::FxPools_ReleaseGlobal(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the block in ecx, the index and the value on the stack (ret 8)
DECOMP_FUNC(0009C350) {
    decomp::FxParamBlock_SetSlot(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the system in ecx, the index and the value on the stack (ret 8)
DECOMP_FUNC(00094920) {
    decomp::FxSystem_SetParamFloat(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the format in ecx, the bits on the stack (ret 4)
DECOMP_FUNC(000A0860) {
    ctx.eax = decomp::FxVertexFormat_Add(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the list in ecx
DECOMP_FUNC(0009CA70) {
    decomp::FxElementList_Init(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the format in ecx; eax the format
DECOMP_FUNC(000A0840) {
    const uint32_t format = ctx.ecx;
    decomp::FxVertexFormat_Init(format);
    ctx.eax = format;
    decomp::ReturnCdecl(ctx);
}

// the string on the stack (ret 4); eax the string
DECOMP_FUNC(0009CED0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::FxSimpleShader_GetName(out);
    ctx.eax = out;
    ctx.esp += 4 + 4;
}

// the effect in ecx, the matrix on the stack (ret 4)
DECOMP_FUNC(00096400) {
    decomp::FxEffect_SetMatrix(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the effect in ecx, the count on the stack (ret 4)
DECOMP_FUNC(00096BB0) {
    ctx.eax = decomp::FxEffect_SetEmitterCount(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the value on the stack
DECOMP_FUNC(0009A3D0) {
    ctx.eax = decomp::FxConst_New(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the output and the source on the stack
DECOMP_FUNC(00097C90) {
    decomp::FxVec3_FromWords1(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the system in ecx, the index on the stack (ret 4); the value on the x87 stack
DECOMP_FUNC(00094960) {
    decomp::FxSystem_GetEmitterParam(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the effect in ecx; eax the new stage's index
DECOMP_FUNC(00096960) {
    ctx.eax = decomp::FxEffect_AddEntry(ctx.ecx, 0x50, 0x00096DF0, 0x00909B90);
    decomp::ReturnCdecl(ctx);
}

// the effect in ecx; eax the new emitter's index
DECOMP_FUNC(00096BD0) {
    ctx.eax = decomp::FxEffect_AddEntry(ctx.ecx, 0x58, 0x00096F00, 0x00909B94);
    decomp::ReturnCdecl(ctx);
}

// the systems in ecx
DECOMP_FUNC(0009D0E0) {
    ctx.eax = decomp::FxSystems_FreeBlock(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the null query: eax 0 (ret 0xc)
DECOMP_FUNC(00094150) {
    ctx.eax = 0;
    ctx.esp += 4 + 0xC;
}

// settings stored from the stack: a word, three half-words (eax's low half), a word
DECOMP_FUNC(0009B680) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::title_global<uint32_t>(0x008BB860) = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009B690) {
    ctx.eax = (ctx.eax & 0xFFFF0000u) | (decomp::Arg(ctx, 0) & 0xFFFFu);
    decomp::title_global<uint16_t>(0x008BB864) = uint16_t(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009B6A0) {
    ctx.eax = (ctx.eax & 0xFFFF0000u) | (decomp::Arg(ctx, 0) & 0xFFFFu);
    decomp::title_global<uint16_t>(0x008BB866) = uint16_t(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009B6B0) {
    ctx.eax = (ctx.eax & 0xFFFF0000u) | (decomp::Arg(ctx, 0) & 0xFFFFu);
    decomp::title_global<uint16_t>(0x008BB868) = uint16_t(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009D5A0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::title_global<uint32_t>(0x008BB990) = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

// the op in ecx drawn through its kind's draw (FxOpGrid_Draw)
DECOMP_FUNC(000A8DA0) {
    ctx.eax = decomp::FxOp_Draw(ctx.ecx, 0x000A8DB0);
    decomp::ReturnCdecl(ctx);
}

// an op in ecx drawn (FxOp1dd_Draw)
DECOMP_FUNC(000A98A0) {
    ctx.eax = decomp::FxOp_Draw(ctx.ecx, 0x000A98B0);
    decomp::ReturnCdecl(ctx);
}

// an op in ecx drawn (FxOp9d5_Draw)
DECOMP_FUNC(000AA370) {
    ctx.eax = decomp::FxOp_Draw(ctx.ecx, 0x000AA380);
    decomp::ReturnCdecl(ctx);
}

// an op in ecx drawn (FxOp15b_Draw)
DECOMP_FUNC(000AB8E0) {
    ctx.eax = decomp::FxOp_Draw(ctx.ecx, 0x000AB8F0);
    decomp::ReturnCdecl(ctx);
}

// the FxOp31 shaders made
DECOMP_FUNC(0009CCA0) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909F7C, 0x008BBC90, 0x008BBEB4, 0x00909F84, 0x008BBFA8);
    decomp::ReturnCdecl(ctx);
}

// the FxOp1d5 shaders made
DECOMP_FUNC(0009E190) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909F8C, 0x008BBFE0, 0x008BC1C4, 0x00909F94, 0x008BC2B8);
    decomp::ReturnCdecl(ctx);
}

// the FxOpdd shaders made
DECOMP_FUNC(0009E500) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909FA0, 0x008BBFE0, 0x008BC3D4, 0x00909F9C, 0x008BC4C8);
    decomp::ReturnCdecl(ctx);
}

// the FxOp1dd shaders made
DECOMP_FUNC(0009E690) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909FB0, 0x008BBFE0, 0x008BC614, 0x00909FAC, 0x008BC708);
    decomp::ReturnCdecl(ctx);
}

// the FxOp9d5 shaders made
DECOMP_FUNC(0009E7D0) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909FBC, 0x008BBFE0, 0x008BC854, 0x00909FC4, 0x008BC948);
    decomp::ReturnCdecl(ctx);
}

// the FxOpd5 shaders made
DECOMP_FUNC(0009E910) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909FD0, 0x008BBFE0, 0x008BCA64, 0x00909FCC, 0x008BCB58);
    decomp::ReturnCdecl(ctx);
}

// the FxOp15b shaders made
DECOMP_FUNC(0009EA50) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909FE0, 0x008BBFE0, 0x008BCC74, 0x00909FDC, 0x008BCD68);
    decomp::ReturnCdecl(ctx);
}

// the FxOp5b shaders made
DECOMP_FUNC(0009EB90) {
    ctx.eax = decomp::FxOp_InitShaders(0x00909FF0, 0x008BBFE0, 0x008BCE84, 0x00909FEC, 0x008BCF78);
    decomp::ReturnCdecl(ctx);
}

// the FxOpGrid shaders made
DECOMP_FUNC(0009ECE0) {
    ctx.eax = decomp::FxOp_InitShaders(0x0090A000, 0x008BBFE0, 0x008BD094, 0x00909FFC, 0x008BD188);
    decomp::ReturnCdecl(ctx);
}

// the FxOp53 shaders made
DECOMP_FUNC(0009EED0) {
    ctx.eax = decomp::FxOp_InitShaders(0x0090A00C, 0x008BBFE0, 0x008BD274, 0x0090A014, 0x008BD368);
    decomp::ReturnCdecl(ctx);
}

// the action in ecx, the flags on the stack (ret 4); eax the action
DECOMP_FUNC(000A4D10) {
    const uint32_t action = ctx.ecx;
    decomp::FxAction_DeletingDtor(action, decomp::Arg(ctx, 0));
    ctx.eax = action;
    ctx.esp += 4 + 4;
}

// the op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009CCD0) {
    decomp::FxOp31_Init(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the FxOpdd op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009E530) {
    decomp::FxOp_InitKind(ctx.ecx, decomp::Arg(ctx, 0), 0x0009EF00, 0x007C7320, 0xDD, 0x8DD);
    ctx.esp += 4 + 4;
}

// the FxOp1dd op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009E6C0) {
    decomp::FxOp_InitKind(ctx.ecx, decomp::Arg(ctx, 0), 0x0009ED10, 0x007C75A0, 0x1DD, 0x9DD);
    ctx.esp += 4 + 4;
}

// the FxOp9d5 op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009E800) {
    decomp::FxOp_InitKind(ctx.ecx, decomp::Arg(ctx, 0), 0x0009ED10, 0x007C7820, 0x1D5, 0x9D5);
    ctx.esp += 4 + 4;
}

// the FxOpd5 op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009E940) {
    decomp::FxOp_InitKind(ctx.ecx, decomp::Arg(ctx, 0), 0x0009EF00, 0x007C7AA0, 0xD5, 0x8D5);
    ctx.esp += 4 + 4;
}

// the FxOp15b op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009EA80) {
    decomp::FxOp_InitKind(ctx.ecx, decomp::Arg(ctx, 0), 0x0009ED10, 0x007C7D20, 0x15B, 0x95B);
    ctx.esp += 4 + 4;
}

// the FxOp5b op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009EBC0) {
    decomp::FxOp_InitKind(ctx.ecx, decomp::Arg(ctx, 0), 0x0009EF00, 0x007C7FA0, 0x5B, 0x85B);
    ctx.esp += 4 + 4;
}

// the vector op in ecx, the vector and the float on the stack (ret 8)
DECOMP_FUNC(000A4ED0) {
    decomp::FxVectorOp_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x007C9330);
    ctx.esp += 4 + 8;
}

// the vector op in ecx, the vector and the float on the stack (ret 8)
DECOMP_FUNC(000A4FD0) {
    decomp::FxVectorOp_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x007C9348);
    ctx.esp += 4 + 8;
}

// the vector op in ecx, the vector and the float on the stack (ret 8)
DECOMP_FUNC(000A50E0) {
    decomp::FxVectorOp_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x007C9360);
    ctx.esp += 4 + 8;
}

// the vector op in ecx, the vector and the float on the stack (ret 8)
DECOMP_FUNC(000A51F0) {
    decomp::FxVectorOp_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x007C9378);
    ctx.esp += 4 + 8;
}

// the output and the source on the stack
DECOMP_FUNC(000990C0) {
    decomp::FxVec4_FromWords1(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// low and high on the stack; the number on the x87 stack
DECOMP_FUNC(00099290) {
    decomp::FxRandom_Range(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the two ends on the stack
DECOMP_FUNC(0009A2A0) {
    ctx.eax = decomp::FxRange_New(0x007C5AC0, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009A470) {
    ctx.eax = decomp::FxRange_New(0x007C5B20, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the stage in ecx
DECOMP_FUNC(000963C0) {
    ctx.eax = decomp::FxEffectStage_CollectFormat(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the op in ecx, three values on the stack (ret 0xc)
DECOMP_FUNC(0009CC50) {
    decomp::FxOp_SetInstances(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}

// the list in ecx, the format on the stack (ret 4)
DECOMP_FUNC(0009C9B0) {
    ctx.eax = decomp::FxActionList_CollectFormat(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the log, the code, the format and its arguments on the stack
DECOMP_FUNC(0009D000) {
    ctx.eax = decomp::apsLog_Printf(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), ctx.esp + 0x10);
    decomp::ReturnCdecl(ctx);
}

// the range in ecx, the count and the output on the stack (ret 8)
DECOMP_FUNC(00099250) {
    decomp::FxRange_SampleN(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the stage in ecx
DECOMP_FUNC(000967C0) {
    ctx.eax = decomp::FxEffectStage_Release(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the pool set in ecx
DECOMP_FUNC(0009C120) {
    ctx.eax = decomp::FxPools_Destroy(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the output and the object on the stack
DECOMP_FUNC(0009E420) {
    decomp::FxVec3_ScaledHalfExtent(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the op in ecx, the node and the depth on the stack (ret 8)
DECOMP_FUNC(0009E490) {
    decomp::FxNode_AddToScene(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the format in ecx
DECOMP_FUNC(000A07F0) {
    decomp::FxVertexFormat_Layout(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the range in ecx, the count and the value on the stack (ret 8); one lane
DECOMP_FUNC(000992E0) {
    ctx.eax = decomp::FxRange_WithinN(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 1, 4);
    ctx.esp += 4 + 8;
}

// the vector range in ecx, the count and the value on the stack (ret 8); three lanes
DECOMP_FUNC(00099C90) {
    ctx.eax = decomp::FxRange_WithinN(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 3, 0xC);
    ctx.esp += 4 + 8;
}

// the vector on the stack
DECOMP_FUNC(0009A400) {
    ctx.eax = decomp::FxConstVector_New(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the count and the alignment on the stack
DECOMP_FUNC(0009F1D0) {
    ctx.eax = decomp::FxSystems_New(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the capacity and the count on the stack (ret 8)
DECOMP_FUNC(00029A40) {
    ctx.eax = decomp::FxArray16_New(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the constant in ecx, the count and the value on the stack (ret 8); one lane
DECOMP_FUNC(00099560) {
    ctx.eax = decomp::FxConst_WithinN(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 1);
    ctx.esp += 4 + 8;
}

// the constant vector in ecx, the count and the value on the stack (ret 8); three lanes
DECOMP_FUNC(00099640) {
    ctx.eax = decomp::FxConst_WithinN(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 3);
    ctx.esp += 4 + 8;
}

// the global pool set's (0x909f08) stats reset: a jump into FxPools_ResetStats (0x9bd40, which has no function of
// its own)
DECOMP_FUNC(0009BD80) {
    ctx.ecx = decomp::title_global<uint32_t>(0x00909F08);
    decomp::FxPools_ResetStats(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the op in ecx, the two points on the stack (ret 8)
DECOMP_FUNC(000A52F0) {
    decomp::FxSegmentOp_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the pool in ecx
DECOMP_FUNC(0009F660) {
    ctx.eax = decomp::FxEffectPool_Release(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the effect in ecx, the name on the stack (ret 4)
DECOMP_FUNC(00096370) {
    decomp::FxEffect_SetName(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the system in ecx
DECOMP_FUNC(00097500) {
    decomp::FxSystem_InitBounds(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the base, the near and far distances and their alphas on the stack
DECOMP_FUNC(0009DB30) {
    ctx.eax = decomp::FxShader_SetFadeConstant(decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2),
                                               decomp::ArgF(ctx, 3), decomp::ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the base, the near and far depths on the stack
DECOMP_FUNC(0009DBB0) {
    ctx.eax = decomp::FxShader_SetDepthRangeConstant(decomp::Arg(ctx, 0), decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009E1C0) {
    decomp::FxOp1d5_Init(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the emitter set in ecx
DECOMP_FUNC(0009F450) {
    ctx.eax = decomp::FxEmitters_Destroy(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the effect in ecx; the index, the name and three values on the stack (ret 0x14)
DECOMP_FUNC(00096500) {
    decomp::FxEffect_SetEmitterEntry(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    ctx.esp += 4 + 0x14;
}

// the action in ecx, four values on the stack (ret 0x10)
DECOMP_FUNC(0009C520) {
    decomp::FxAction_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A5340) {
    decomp::FxLineDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009EF00) {
    decomp::FxOp53_Init(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the op in ecx, the source on the stack (ret 4)
DECOMP_FUNC(0009ED10) {
    decomp::FxOpGrid_Init(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool in ecx, the address and the tag on the stack (ret 8)
DECOMP_FUNC(0009B710) {
    ctx.eax = decomp::FxPool_SetSlotTag(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the effect in ecx
DECOMP_FUNC(00096630) {
    ctx.eax = decomp::FxEffect_ComputeStageSizes(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the array in ecx, the count and the value on the stack (ret 8); eax the array
DECOMP_FUNC(0009C5A0) {
    const uint32_t array = ctx.ecx;
    decomp::FxPtrArray_InitFill(array, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = array;
    ctx.esp += 4 + 8;
}

// the effect in ecx, the name on the stack (ret 4); eax the effect
DECOMP_FUNC(00096C20) {
    decomp::FxEffect_Init(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the source record's address on the stack
DECOMP_FUNC(000985D0) {
    ctx.eax = decomp::FxRenderer_NewOp31(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the op in ecx; an unused value, the colour and two unused values on the stack (ret 0x10)
DECOMP_FUNC(00099100) {
    decomp::FxOp_SetColor(ctx.ecx, decomp::Arg(ctx, 1), 0x14);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(000991A0) {
    decomp::FxOp_SetColor(ctx.ecx, decomp::Arg(ctx, 1), 0x24);
    ctx.esp += 4 + 0x10;
}

// the pool set in ecx, the address and the tag on the stack (ret 8)
DECOMP_FUNC(0009BCE0) {
    ctx.eax = decomp::FxPools_SetSlotTag(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the set in ecx, the count on the stack (ret 4); eax the set
DECOMP_FUNC(0009F250) {
    const uint32_t set = ctx.ecx;
    decomp::FxEmitters_Init(set, decomp::Arg(ctx, 0));
    ctx.eax = set;
    ctx.esp += 4 + 4;
}

// the vector in ecx
DECOMP_FUNC(0009CA90) {
    decomp::apsPtrVector_DeleteAll(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the domain in ecx; an unused value and the point on the stack (ret 8)
DECOMP_FUNC(000A4F20) {
    ctx.eax = decomp::FxSphereDomain_WithinAxis(ctx.ecx, decomp::Arg(ctx, 1), 0);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(000A5240) {
    ctx.eax = decomp::FxSphereDomain_WithinAxis(ctx.ecx, decomp::Arg(ctx, 1), 0);
    ctx.esp += 4 + 8;
}

// the y and z hemispheres
DECOMP_FUNC(000A5020) {
    ctx.eax = decomp::FxSphereDomain_WithinAxis(ctx.ecx, decomp::Arg(ctx, 1), 1);
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(000A5130) {
    ctx.eax = decomp::FxSphereDomain_WithinAxis(ctx.ecx, decomp::Arg(ctx, 1), 2);
    ctx.esp += 4 + 8;
}

// the count on the stack (ret 4)
DECOMP_FUNC(00096D70) {
    ctx.eax = decomp::FxEmitterTable_New(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the set in ecx
DECOMP_FUNC(0009F3C0) {
    ctx.eax = decomp::FxEmitters_FreeAll(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the count on the stack (ret 4)
DECOMP_FUNC(00096CD0) {
    ctx.eax = decomp::FxStageTable_New(decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the two vectors on the stack
DECOMP_FUNC(0009A2F0) {
    ctx.eax = decomp::FxVectorRange_New(0x007C5AD8, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009A4C0) {
    ctx.eax = decomp::FxVectorRange_New(0x007C5B38, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the effect in ecx, the count on the stack (ret 4)
DECOMP_FUNC(000968D0) {
    ctx.eax = decomp::FxEffect_SetStageCount(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool set in ecx, the address on the stack (ret 4)
DECOMP_FUNC(0009BC50) {
    ctx.eax = decomp::FxPools_Release(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// no arguments
DECOMP_FUNC(0009C070) {
    ctx.eax = decomp::FX_InitParticleLibrary();
    decomp::ReturnCdecl(ctx);
}

// the log in ecx
DECOMP_FUNC(0009D040) {
    decomp::FxLog_Init(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the action in ecx
DECOMP_FUNC(0009C3C0) {
    ctx.eax = decomp::FxAction_Compact(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the vector in ecx, the capacity on the stack (ret 4)
DECOMP_FUNC(0009F4C0) {
    ctx.eax = decomp::apsPtrVector_Reserve(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the output, the matrix and the vector on the stack
DECOMP_FUNC(0009E0C0) {
    decomp::FxMatrix_RotateVector(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the effect in ecx; the index, the count, two floats, the renderer, the action list and the flag on the stack
// (ret 0x1c)
DECOMP_FUNC(00096AF0) {
    ctx.eax = decomp::FxEffect_SetStage(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                        decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                        decomp::Arg(ctx, 6));
    ctx.esp += 4 + 0x1C;
}

// the definition in ecx
DECOMP_FUNC(00096800) {
    ctx.eax = decomp::FxEffectDef_Release(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the array in ecx, the capacity on the stack (ret 4)
DECOMP_FUNC(00029760) {
    ctx.eax = decomp::FxArray16_Reserve(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the effect in ecx; the depth on the x87 stack
DECOMP_FUNC(0009CF00) {
    decomp::FxEffect_ViewDepth(ctx.ecx);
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

// the action in ecx
DECOMP_FUNC(0009C470) {
    ctx.eax = decomp::FxAction_Destroy(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the light set and the sphere
DECOMP_FUNC(0009D840) {
    ctx.eax = decomp::FxLightSet_SelectObjectLights(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the quad count
DECOMP_FUNC(0009D110) {
    ctx.eax = decomp::FxParticleBuffers_Init(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the stream in eax and ecx, the index in ebx; the owner and the name on the stack (ret 8)
DECOMP_FUNC(00291140) {
    ctx.eax = decomp::FX_LoadEffectFromStream(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the definition in ecx, the other on the stack (ret 4)
DECOMP_FUNC(000966E0) {
    ctx.eax = decomp::FxEffectDef_CanReuseStages(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the array in ecx, the count on the stack (ret 4)
DECOMP_FUNC(00096DF0) {
    ctx.eax = decomp::FxStageArray_Resize(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A6250) {
    decomp::FxCircleDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A5DB0) {
    decomp::FxDiscDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A53D0) {
    decomp::FxSphereDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A5710) {
    decomp::FxZHemisphereDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A5570) {
    decomp::FxYHemisphereDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the domain in ecx; an unused value and the output on the stack (ret 8)
DECOMP_FUNC(000A58B0) {
    decomp::FxSphereSurfaceDomain_Generate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the array in ecx, the item on the stack (ret 4)
DECOMP_FUNC(00029820) {
    ctx.eax = decomp::FxArray16_Push(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// cdecl: the output and the matrix
DECOMP_FUNC(0009FF50) {
    decomp::FxMatrix_RigidInverse(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the table in ecx, the count on the stack (ret 4)
DECOMP_FUNC(00096F00) {
    ctx.eax = decomp::FxEmitterTable_Resize(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the pool in ecx, the output on the stack (ret 4)
DECOMP_FUNC(0009B830) {
    ctx.eax = decomp::FxPool_GetStats(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// cdecl: the output, the lights, the axis, the light set and the sphere
DECOMP_FUNC(0009DC30) {
    ctx.eax = decomp::FxNode_ComputeObjectLights(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                 decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the op in ecx; seven arguments on the stack (ret 0x1c); the depth left on the x87 stack
DECOMP_FUNC(0009EF90) {
    ctx.eax = decomp::FxOp_SetupNode(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                     decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                     decomp::Arg(ctx, 6));
    ctx.esp += 4 + 0x1C;
}

// the op in ecx; six arguments, the fourth the sphere, on the stack (ret 0x18)
DECOMP_FUNC(0009CD30) {
    ctx.eax = decomp::FxOp31_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                       decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// the op in ecx; six arguments, the fourth the sphere, on the stack (ret 0x18)
DECOMP_FUNC(0009E240) {
    ctx.eax = decomp::FxOp1d5_AddToList(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                        decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5));
    ctx.esp += 4 + 0x18;
}

// cdecl: the parameter block
DECOMP_FUNC(00098650) {
    ctx.eax = decomp::FxRenderer_NewShrimp(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the forward, right and up outputs
DECOMP_FUNC(0009D900) {
    ctx.eax = decomp::FxCamera_BillboardAxes(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the name, the id and the parameters
DECOMP_FUNC(00098EC0) {
    ctx.eax = decomp::FX_CreateRenderer(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the domain in ecx; the centre, the normal and the radius on the stack (ret 0xc)
DECOMP_FUNC(000A5A80) {
    decomp::FxDiscDomain_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}

// the domain in ecx; the centre, the normal and the radius on the stack (ret 0xc)
DECOMP_FUNC(000A5F20) {
    decomp::FxCircleDomain_Init(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0xC;
}

// cdecl: the direction and the forward, right and up outputs
DECOMP_FUNC(0009DDB0) {
    ctx.eax = decomp::FxAxis_Frame(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the parameter block (FxRenderer_NewOp53)
DECOMP_FUNC(00099CE0) {
    ctx.eax = decomp::FxRenderer_NewOp53(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOp5b
DECOMP_FUNC(0009A5A0) {
    ctx.eax = decomp::FxRenderer_NewOp5b(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOpd5
DECOMP_FUNC(0009A850) {
    ctx.eax = decomp::FxRenderer_NewOpd5(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOpdd
DECOMP_FUNC(0009AB00) {
    ctx.eax = decomp::FxRenderer_NewOpdd(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOpGrid
DECOMP_FUNC(00099F90) {
    ctx.eax = decomp::FxRenderer_NewOpGrid(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOp15b
DECOMP_FUNC(0009ADB0) {
    ctx.eax = decomp::FxRenderer_NewOp15b(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOp9d5
DECOMP_FUNC(0009B0A0) {
    ctx.eax = decomp::FxRenderer_NewOp9d5(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// FxRenderer_NewOp1dd
DECOMP_FUNC(0009B390) {
    ctx.eax = decomp::FxRenderer_NewOp1dd(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// cdecl: the name, the id and the parameters
DECOMP_FUNC(00098820) {
    ctx.eax = decomp::FxDomain_Create(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00097190) {
    decomp::FxNop_97190();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009B960) {
    decomp::FxNop_9B960();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0009C180) {
    ctx.eax = decomp::FxPools_Clear();
    decomp::ReturnCdecl(ctx);
}


// thiscall: the op in ecx
DECOMP_FUNC(000A7920) {
    ctx.eax = decomp::FxOp_DrawThroughLocal(ctx.ecx, 0x000A7930);
    decomp::ReturnCdecl(ctx);
}




// the queue in eax
DECOMP_FUNC(002A5940) {
    ctx.eax = decomp::FX_FlushSpawnQueue(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the command in eax, the entity (ret 4)
DECOMP_FUNC(002EC280) {
    ctx.eax = decomp::FXCmd_Type2AtOrigin(ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the command in eax, the name (a script string) in the argument slot; cdecl
DECOMP_FUNC(002A5BB0) {
    ctx.eax = decomp::FXCmd_Type9(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// cdecl: the name, then the id pointer
DECOMP_FUNC(00097CD0) {
    ctx.eax = decomp::apsParseActions(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the stream in eax, the name and the zone on the stack; cdecl
DECOMP_FUNC(0023E6C0) {
    ctx.eax = decomp::FX_LoadEffectFile(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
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

// the system in ecx, out on the stack; the callee removes it
DECOMP_FUNC(000949E0) {
    decomp::FxSystem_GetBounds(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the emitter in ecx; its frame from the entry esp
DECOMP_FUNC(00097910) {
    decomp::FxEmitter_TransformBounds(ctx.ecx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// cdecl: x, then the two out pointers
DECOMP_FUNC(000A06E0) {
    decomp::apsSinCos(decomp::ArgF(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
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

namespace decomp {

// FxEmitter_AddParticle: a particle (its size the emitter's stride +0x88) copied into the emitter's buffer (+0xbc) at
// its count (+0xc0) unless the buffer is missing or full (+0xa8, compared signed), as rep movsd then rep movsb; its
// point as a box (x, y, z, z twice) in the game's aligned frame (`e` the stack pointer at entry) grown by its size
// (the float at byte +0x8d of the emitter into the particle when flag 2 of +0x84 is set, else 1) by FxBox_Expand,
// taken into the emitter's bounds (+0x60, +0x70) by minps and maxps; the count and its high mark (+0xc4) and the live
// particles' count and high mark (0x00909ec0, 0x00909ec4) moved on. Returns eax as the game leaves it (the buffer, or
// the live count); ecx, edx, xmm0 and xmm1 as the game leaves them after a copy
uint32_t FxEmitter_AddParticle(uint32_t emitter, uint32_t particle, uint32_t e) {
    X86Context& c = *t_ctx;
    const uint32_t buf = at<uint32_t>(emitter, 0xBC);
    if (buf == 0) return 0;
    const uint32_t count = at<uint32_t>(emitter, 0xC0);
    if (int32_t(count) >= int32_t(at<uint32_t>(emitter, 0xA8))) return buf;
    const uint32_t stride = at<uint32_t>(emitter, 0x88);
    uint32_t dst = stride * count + at<uint32_t>(emitter, 0xBC), src = particle;
    for (uint32_t k = stride >> 2; k; k--, src += 4, dst += 4) at<uint32_t>(dst, 0) = at<uint32_t>(src, 0);
    for (uint32_t k = stride & 3; k; k--, src++, dst++) at<uint8_t>(dst, 0) = at<uint8_t>(src, 0);
    const uint32_t x = at<uint32_t>(particle, 0), y = at<uint32_t>(particle, 4), z = at<uint32_t>(particle, 8);
    const uint32_t box = ((e - 4) & ~15u) - 0x20;
    for (uint32_t half = 0; half < 0x20; half += 0x10) {
        at<uint32_t>(box, half) = x, at<uint32_t>(box, half + 4) = y;
        at<uint32_t>(box, half + 8) = z, at<uint32_t>(box, half + 0xC) = z;
    }
    const uint32_t size = (at<uint8_t>(emitter, 0x84) & 2) ? at<uint32_t>(particle + at<uint8_t>(emitter, 0x8D), 0)
                                                           : 0x3F800000u;
    const uint32_t saved = c.esp;
    c.esp = box - 0x10;
    CallReg(&X86Context::ecx, box, 0x00097B60, {size});
    c.esp = saved;
    const X86Xmm mins = PsLoad(box), maxs = PsLoad(box + 0x10);
    const X86Xmm lo = PsMin(PsLoad(emitter + 0x60), mins);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(emitter, 0x60 + i * 4) = lo.u[i];
    const X86Xmm hi = PsMax(PsLoad(emitter + 0x70), maxs);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(emitter, 0x70 + i * 4) = hi.u[i];
    c.xmm[0] = maxs, c.xmm[1] = hi;
    const uint32_t n = at<uint32_t>(emitter, 0xC0) + 1;
    c.ecx = at<uint32_t>(emitter, 0xC4);
    at<uint32_t>(emitter, 0xC0) = n;
    if (int32_t(n) > int32_t(c.ecx)) at<uint32_t>(emitter, 0xC4) = n;
    c.edx = n;
    const uint32_t live = title_global<uint32_t>(0x00909EC0) + 1;
    c.ecx = title_global<uint32_t>(0x00909EC4);
    title_global<uint32_t>(0x00909EC0) = live;
    if (int32_t(live) > int32_t(c.ecx)) title_global<uint32_t>(0x00909EC4) = live;
    return live;
}

}  // namespace decomp

// FxEmitter_AddParticle: the emitter in ecx, the particle on the stack (ret 4)
DECOMP_FUNC(00097810) {
    ctx.eax = decomp::FxEmitter_AddParticle(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 4 + 4;
}

namespace decomp {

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

}  // namespace decomp

// apsPath_FindSegment: five arguments on the stack (ret 0x14)
DECOMP_FUNC(000A2900) {
    using decomp::Arg;
    ctx.eax = decomp::apsPath_FindSegment(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4));
    ctx.esp += 4 + 0x14;
}

// An emitter's visibility.
namespace decomp {
namespace {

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

}  // namespace
}  // namespace decomp

// thiscall: the emitter in ecx
DECOMP_FUNC(000973B0) {
    ctx.eax = decomp::FxEmitter_UpdateVisibility(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
