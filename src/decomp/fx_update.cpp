// The effects' per-frame upkeep, decompiled: an effect's components updated and the finished ones freed, the sound
// components over a limit dropped, and the finished effects' markers drawn and freed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A component list is a count followed by the components (each a C++ object of the game: vtable +0 its deleting
// destructor, +4 its update, +0x10 its stop, +0x18 "finished"); a component's +0xc is its entity's handle (an index in
// the low 12 bits into the 0x540-entry table 0x97A968, 8 bytes each: the entity, then the handle's serial).
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kHandles = 0x0097A968;  // the entity handle table (entity, serial)

// a method of a game object by its vtable slot (thiscall: the object in ecx)
uint32_t VCall(uint32_t object, uint32_t slot, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, at<uint32_t>(at<uint32_t>(object, 0), slot), args);
}

// a thiscall function (the object in ecx)
uint32_t VCallThis(uint32_t object, uint32_t fn, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, fn, args);
}

// the entity a handle names, or 0 when the handle is stale or out of range
uint32_t HandleEntity(uint32_t handle) {
    const int32_t index = int32_t(handle & 0xFFF);
    if (index >= 0x540 || (handle >> 12) != title_global<uint32_t>(kHandles + uint32_t(index) * 8 + 4)) return 0;
    return title_global<uint32_t>(kHandles + uint32_t(index) * 8);
}

// a list's component removed: deleted (vtable +0, 1) and the last one moved into its place
void RemoveComponent(uint32_t list, uint32_t index) {
    const uint32_t slot = list + 4 + index * 4;
    const uint32_t component = kernel::R32(slot);
    if (component != 0) VCall(component, 0, {1});
    kernel::W32(slot, kernel::R32(list + at<uint32_t>(list, 0) * 4));
    if (at<uint32_t>(list, 0) != 0) at<uint32_t>(list, 0)--;
}

}  // namespace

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

// FX_LimitSoundComponents: among the lists (a count, then component lists) the playing sound components (+0x2a bit
// 2) of one alias (+4) on one entity are counted; at the limit or over it the one of highest priority (+0x28, the
// first found on a tie) is stopped (+0x10) and removed. eax the count
uint32_t FX_LimitSoundComponents(uint32_t lists, uint32_t alias, uint32_t entity, int32_t limit) {
    uint32_t best = 0, best_list = 0, best_index = 0;
    int32_t best_priority = 0, found = 0;
    bool over = false;
    const uint32_t count = at<uint32_t>(lists, 0);
    for (uint32_t l = 0; l < count; l++) {
        const uint32_t list = at<uint32_t>(lists, 4 + l * 4);
        const uint32_t n = at<uint32_t>(list, 0);
        for (uint32_t k = 0; k < n; k++) {
            const uint32_t c = at<uint32_t>(list, 4 + k * 4);
            if (c == 0 || ((at<uint8_t>(c, 0x2A) >> 2) & 1) == 0) continue;
            if (entity != HandleEntity(at<uint32_t>(c, 0xC)) || alias != at<uint32_t>(c, 4)) continue;
            if (++found >= limit) over = true;
            const int32_t priority = at<int16_t>(c, 0x28);
            if (best != 0 && priority <= best_priority) continue;
            best = c;
            best_priority = priority;
            best_list = l;
            best_index = k;
        }
    }
    if (over) {
        VCall(best, 0x10);
        RemoveComponent(at<uint32_t>(lists, 4 + best_list * 4), best_index);
    }
    return uint32_t(found);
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

// FX_CollectTriggers: an effect's trigger objects gathered into list (a count, then at most 16): the trigger named
// name looked up (0x2BF80, its result written into the name's own argument slot) in the two trigger tables of
// 0x95F638 (+0x2c, +0x34, the second only when it finds another), then, with a prefix, in the table table under the
// name formatted from both (0x837A2C, into the game's 32-byte frame buffer); each found one's object (0x23640,
// 0x837A34) added
void FX_CollectTriggers(uint32_t list, uint32_t table, uint32_t prefix, uint32_t name) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t slot = entry + 0xC;  // the name's argument slot
    const auto lookup = [&](uint32_t tables, uint32_t key) {
        at<uint8_t>(slot, 0) = 0;
        const uint32_t set = title_global<uint32_t>(0x0095F5A8);
        CallReg(&X86Context::edx, tables, 0x0002BF80, {set, slot, key, kernel::R32(slot), 0});
        return kernel::R32(slot);
    };
    const auto add = [&](uint32_t found) {
        const uint32_t object = CallReg(&X86Context::esi, found, 0x00023640, {0x00837A34});
        if (object == 0 || at<int32_t>(list, 0) >= 0x10) return;
        at<uint32_t>(list, 4 + at<uint32_t>(list, 0) * 4) = object;
        at<uint32_t>(list, 0)++;
    };
    c.esp = entry - 0x28;  // the game's frame: 0x20 of locals, ebp and esi pushed
    const uint32_t first = lookup(at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x2C), name);
    if (first != 0) add(first);
    const uint32_t second = lookup(at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34), name);
    if (second != 0 && second != first) add(second);
    if (prefix != 0) {
        const uint32_t buffer = entry - 0x20;
        const uint32_t key = CallReg(&X86Context::esi, buffer, 0x000244F0, {0x00837A2C, prefix, name});
        const uint32_t third = lookup(table, key);
        if (third != 0) add(third);
    }
    c.esp = entry;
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

// an effect's sort key: its definition's (+4) +0x50, or the largest (-1) without one
uint32_t EffectKey(uint32_t index) {
    const uint32_t def = at<uint32_t>(kernel::R32(title_global<uint32_t>(0x00988804) + index * 4), 4);
    return def != 0 ? at<uint32_t>(def, 0x50) : 0xFFFFFFFFu;
}

void SwapEffects(uint32_t a, uint32_t b) {
    const uint32_t list = title_global<uint32_t>(0x00988804);
    const uint32_t t = kernel::R32(list + a * 4);
    kernel::W32(list + a * 4, kernel::R32(list + b * 4));
    kernel::W32(list + b * 4, t);
}

// FX_SortEffects_r: the effects list 0x988804 from lo to hi (both included) quicksorted by key (unsigned), median of
// three to the place before hi; ranges of 4 or fewer left as they are (for the insertion pass after); the left part
// recursed, the right one looped
void FX_SortEffects_r(int32_t lo, int32_t hi) {
    while (hi - lo > 4) {
        const int32_t mid = (lo + hi) / 2;
        if (EffectKey(uint32_t(lo)) > EffectKey(uint32_t(mid))) SwapEffects(uint32_t(lo), uint32_t(mid));
        if (EffectKey(uint32_t(lo)) > EffectKey(uint32_t(hi))) SwapEffects(uint32_t(lo), uint32_t(hi));
        if (EffectKey(uint32_t(mid)) > EffectKey(uint32_t(hi))) SwapEffects(uint32_t(mid), uint32_t(hi));
        SwapEffects(uint32_t(mid), uint32_t(hi - 1));
        const uint32_t pivot = EffectKey(uint32_t(hi - 1));
        int32_t i = lo, j = hi - 1;
        for (;;) {
            do i++;
            while (EffectKey(uint32_t(i)) < pivot);
            do j--;
            while (EffectKey(uint32_t(j)) > pivot);
            if (j < i) break;
            SwapEffects(uint32_t(i), uint32_t(j));
        }
        SwapEffects(uint32_t(i), uint32_t(hi - 1));
        FX_SortEffects_r(lo, j);
        lo = i + 1;
    }
}

}  // namespace decomp

DECOMP_FUNC(00238390) {
    decomp::FX_SortEffects_r(int32_t(decomp::Arg(ctx, 0)), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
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
