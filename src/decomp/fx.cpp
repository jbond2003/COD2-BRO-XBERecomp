// The effects system: effect definitions and systems, their emitters and particle pools, random numbers and the
// effects the game plays.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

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

// an array of `count` pointers from the allocator 0x8bb760 (its +4: size, alignment 4), with its tag (0x8bb764)
// and the effects flag (0x909948) set for the call
uint32_t apsPtrArray_Alloc(uint32_t count) {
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
                                 {&X86Context::edx, count * 4}, {&X86Context::esi, tag}, {&X86Context::edi, flag}},
                                {count * 4, 4});
    title_global<uint32_t>(0x00909948) = flag;
    title_global<uint32_t>(0x008BB764) = tag;
    return r;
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
