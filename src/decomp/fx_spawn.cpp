// The particle system's effect spawning, decompiled: an effect made and placed (by a matrix or at a point), a
// particle group set up with its buffer, the timed spawn action that starts an effect at each particle whose timer
// runs out, a shake and rumble started from its description, a pointer vector resized and a pool added to a set.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;

constexpr uint32_t kEffectCount = 0x00909B8C;  // the effects spawned this frame (at most 0x78)
constexpr uint32_t kEffectList = 0x009099AC;   // their pointers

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


// ShakeRumble_Start (ecx the shake description: two channels of 0x20 bytes from +4, each {start, strength, hold,
// fade out, fade in, the sound name}): the manager's next id taken (its first word, counted on); each channel with a
// strength above 0x83eafc gets a record from the small heap (0x95f5c8, 0x30 bytes) set up by ShakeRumbleRecord_Init
// (0x24110: the record in esi, the fade out in xmm1, the name copied into its by-value slot by ScriptString_Copy
// 0x11d5e0), appended to the channel's list (the manager's +0x10 / +0x20: end node, count at -0xc). The id written to
// out and out answered. The calls run at the game's stack depth: the name's slot is the one the game pushes
uint32_t ShakeRumble_Start(uint32_t desc, uint32_t manager, uint32_t out, float falloff) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t id = at<uint32_t>(manager, 0);
    at<uint32_t>(manager, 0) = id + 1;
    kernel::W32(entry + 4, 2);  // the game counts the channels down in the manager's argument slot
    for (uint32_t channel = 0; channel < 2; channel++) {
        const uint32_t ch = desc + 0x14 + channel * 0x20;  // the game's edi: the channel's fade in
        const uint32_t list = manager + 0x10 + channel * 0x10;
        if (!(at<float>(ch, -0x0C) > g(0x0083EAFC))) {
            kernel::W32(entry + 4, 1 - channel);
            continue;
        }
        c.esp = entry - 20;  // push ecx, ebx, ebp, esi, edi
        const uint32_t record = CallRegs(0x00044850, {{kEcx, title_global<uint32_t>(0x0095F5C8)}}, {0x30, 0});
        if (record != 0) {
            c.esp = entry - 24;  // the name's by-value slot
            const uint32_t name = c.esp;
            CallRegs(0x0011D5E0, {{kEcx, name}}, {ch + 4});
            c.xmm[1].f[0] = at<float>(ch, -4);
            c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
            CallRegs(0x00024110, {{kEcx, Bits(falloff)}, {&X86Context::esi, record}},
                     {id, at<uint32_t>(ch, -0x10), Bits(falloff), at<uint32_t>(ch, -0x0C), at<uint32_t>(ch, -8),
                      at<uint32_t>(ch, 0)});
        }
        c.esp = entry;
        at<uint32_t>(record, 0) = list - 4;
        const uint32_t last = at<uint32_t>(list, 0);
        at<uint32_t>(record, 4) = last;
        at<uint32_t>(last, 0) = record;
        at<uint32_t>(list, 0) = record;
        at<uint32_t>(list, -0x0C) += 1;
        kernel::W32(entry + 4, 1 - channel);
    }
    c.esp = entry;
    at<uint32_t>(out, 0) = id;
    return out;
}


// the game's stack depth below the entry esp for the life of the scope (its pushes), so the calls run on the same
// stack addresses as in the game
struct Depth {
    uint32_t saved;
    explicit Depth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~Depth() { t_ctx->esp = saved; }
};

// the effects allocator 0x8bb760: its +4 allocates (size, alignment), its +8 frees; the vtable in edx
uint32_t FxAlloc(uint32_t size, uint32_t align) {
    const uint32_t allocator = title_global<uint32_t>(0x008BB760);
    const uint32_t vtable = at<uint32_t>(allocator, 0);
    return CallRegs(at<uint32_t>(vtable, 4), {{kEcx, allocator}, {kEdx, vtable}, {kEax, size}}, {size, align});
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

}  // namespace
}  // namespace decomp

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
