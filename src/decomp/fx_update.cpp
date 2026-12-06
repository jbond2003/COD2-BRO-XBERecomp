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

}  // namespace decomp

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
