// The server game's entity helpers: entity handles, setting an entity's origin and angles, trigger contents and the
// triggers' use and think functions, finding entities in lists, the entity's events, the client list of 0x00960074,
// traces, spawn vars, a few spawn functions, anim trees, weapon registration and the vehicles' references.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kSinCos = 0x000110F0;      // SinCos(eax sin, ecx cos, radians)
constexpr uint32_t kHandleSlots = 0x0097A968;  // {entity, generation} for each of the 0x540 handle slots
constexpr uint32_t kLevelTime = 0x0098540C;    // level.time
constexpr uint32_t kListCount = 0x00960070;    // the entity number list of G_SetEntityInList (32 at most)
constexpr uint32_t kList = 0x00960074;
constexpr uint32_t kInListFlag = 0x200000;     // in +0x2a4: the entity was put in that list
constexpr uint32_t kSvTrace = 0x002E9AF0;      // SV_Trace(results, mins, maxs, end, pass, mask, capsule, 0, 0, 0, 0), ebx start
constexpr uint32_t kAnimTreeCreate = 0x002C4A00; // AnimTree_Create(entity, tree)
constexpr uint32_t kAtol = 0x001EEB81;         // the C library's atol
constexpr uint32_t kAtof = 0x001EF056;         // atof (its double on the x87 stack)
constexpr uint32_t kStricmp = 0x001F1443;      // _stricmp
constexpr uint32_t kWeaponDefs = 0x0095F4D8;   // bg_weaponDefs: a pointer to the weapon defs' pointers
constexpr uint32_t kSpawnVarCount = 0x00985420;  // level.numSpawnVars, then {key, value} pairs
constexpr uint32_t kSpawnVars = 0x00985424;
constexpr uint32_t kEntities = 0x0097D370;     // the entity pointers (count at 0x0097d36c)
constexpr uint32_t kVehicleCount = 0x00986000;  // a word: the vehicle slots
constexpr uint32_t kVehicles = 0x0095F694;     // a pointer to the vehicle slots, 0x340 bytes each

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

// the enabled word of the entity's keyed list (+0x190: {count, entries of 12 bytes: +4 key, +8 enabled}) for key;
// returns what the game leaves in eax
uint32_t SetKeyEnabled(uint32_t ent, uint32_t key, uint32_t enabled) {
    const uint32_t list = at<uint32_t>(ent, 0x190);
    if (list == 0) return ent;
    const uint32_t count = at<uint32_t>(list, 0);
    for (uint32_t i = 0; i < count; i++) {
        if (at<uint32_t>(at<uint32_t>(list, 4), i * 12 + 4) != key) continue;
        const uint32_t index = i < at<uint32_t>(list, 0) ? i : 0;
        at<uint32_t>(at<uint32_t>(list, 4), index * 12 + 8) = enabled;
        return index * 3;
    }
    return count;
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

// an entity that stays where it is: its position trajectory stopped at its current origin (+0x140)
void StayInPlace(uint32_t ent) {
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(ent, 0x20 + i) = at<uint32_t>(ent, 0x140 + i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(ent, 0x14 + i) = 0;
    at<float>(ent, 0x34) = 0.0f;
    at<float>(ent, 0x30) = 0.0f;
    at<float>(ent, 0x2C) = 0.0f;
}

// SV_Trace from start to end with the bounds, as G_Trace and G_TraceCapsule call it: their saved ebx below the
// caller's frame, then the eleven arguments
void Trace(uint32_t results, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t pass, uint32_t mask,
           uint32_t capsule) {
    X86Context& ctx = *t_ctx;
    ctx.esp -= 4;
    title_global<uint32_t>(ctx.esp) = ctx.ebx;
    CallReg(&X86Context::ebx, start, kSvTrace, {results, mins, maxs, end, pass, mask, capsule, 0, 0, 0, 0});
    ctx.esp += 4;
}

}  // namespace

// the entity a handle names: its slot in the low 12 bits (below 0x540) and that slot's generation above; 0 when the
// slot is out of range or the entity there is a newer one
uint32_t G_EntHandleToEnt(uint32_t handle) {
    const uint32_t value = at<uint32_t>(handle, 0);
    const uint32_t slot = value & 0xFFF;
    if (int32_t(slot) >= 0x540) return 0;
    if ((value >> 12) != title_global<uint32_t>(kHandleSlots + 4 + slot * 8)) return 0;
    return title_global<uint32_t>(kHandleSlots + slot * 8);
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

// the enabled word of the entity's keyed list entry for key: cleared or set
uint32_t G_EntList190_Disable(uint32_t ent, uint32_t key) { return SetKeyEnabled(ent, key, 0); }
uint32_t G_EntList190_Enable(uint32_t ent, uint32_t key) { return SetKeyEnabled(ent, key, 1); }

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
void G_Trace(uint32_t results, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t pass, uint32_t mask) {
    Trace(results, start, mins, maxs, end, pass, mask, 0);
}
void G_TraceCapsule(uint32_t results, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t pass,
                    uint32_t mask) {
    Trace(results, start, mins, maxs, end, pass, mask, 1);
}

// the entities whose int field at offset is value: their numbers (+0x224) into out, and how many; with no out, the
// first one's number (its client, +0x248, marked at +0x200 first), or 0
uint32_t G_FindEntsByField(uint32_t out, uint32_t offset, uint32_t value) {
    const uint32_t count = title_global<uint32_t>(kEntities - 4);
    uint32_t found = 0;
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t ent = title_global<uint32_t>(kEntities + i * 4);
        if (ent == 0 || at<uint32_t>(ent, offset) != value) continue;
        if (out == 0) {
            const uint32_t client = at<uint32_t>(ent, 0x248);
            if (client != 0) at<uint32_t>(client, 0x200) = 1;
            return at<uint32_t>(ent, 0x224);
        }
        at<uint32_t>(out, found * 4) = at<uint32_t>(ent, 0x224);
        found++;
    }
    return found;
}

// marks a weapon registered (0x00950230), once: and for a weapon whose record (0x0096bd34, 0x34 bytes) says 1, its
// alternate weapons (+0x718 chain) too; 0x0098601c is set, and 0x00986004 with precache. Returns the game's eax.
uint32_t G_RegisterWeapon(uint32_t weapon, uint32_t precache) {
    if (title_global<uint32_t>(0x00950230 + weapon * 4) != 0) return title_global<uint32_t>(0x00950230 + weapon * 4);
    const uint32_t chained = title_global<uint32_t>(0x0096BD34 + weapon * 0x34);
    title_global<uint32_t>(0x0098601C) = 1;
    title_global<uint32_t>(0x00950230 + weapon * 4) = 1;
    if (chained == 1) {
        const uint32_t defs = title_global<uint32_t>(kWeaponDefs);
        uint32_t w = weapon;
        do {
            title_global<uint32_t>(0x00950230 + w * 4) = 1;
            w = at<uint32_t>(at<uint32_t>(defs, w * 4), 0x718);
        } while (w != 0 && w != weapon);
    }
    if (precache != 0) title_global<uint32_t>(0x00986004) = 1;
    return precache;
}

// info_notnull and info_notnull_big: the entity stays where it is
void SP_info_notnull(uint32_t ent) { StayInPlace(ent); }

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

// an entity's anim tree (+0x254); an actor's (type 0xb) is its actor's entity's (+0x240 -> +0), made the first time.
// Two copies of the same function exist in the game.
uint32_t G_GetEntAnimTree(uint32_t ent) {
    if (at<uint8_t>(ent, 0) != 0x0B) return at<uint32_t>(ent, 0x254);
    const uint32_t actor = at<uint32_t>(ent, 0x240);
    const uint32_t owner = at<uint32_t>(actor, 0);
    if (at<uint32_t>(owner, 0x254) == 0) {
        const uint32_t tree = Call(kAnimTreeCreate, {owner, title_global<uint32_t>(0x00987A90)});
        at<uint32_t>(at<uint32_t>(actor, 0), 0x254) = tree;
    }
    return at<uint32_t>(at<uint32_t>(actor, 0), 0x254);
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

// fills the empty places of an entity pointer list (+0x2aac count, +0x2ab0 pointers) with its last entries, each
// moved entity told its new index (+0x228)
void G_EntityList_Compact(uint32_t list) {
    if (at<int32_t>(list, 0x2AAC) <= 0) return;
    int32_t i = 0;
    do {
        if (at<uint32_t>(list, 0x2AB0 + uint32_t(i) * 4) == 0) {
            const uint32_t count = at<uint32_t>(list, 0x2AAC);
            if (count != 0) at<uint32_t>(list, 0x2AAC) = count - 1;
            const uint32_t last = at<uint32_t>(list, 0x2AB0 + at<uint32_t>(list, 0x2AAC) * 4);
            if (last != 0) {
                at<int32_t>(last, 0x228) = i;
                at<uint32_t>(list, 0x2AB0 + uint32_t(i) * 4) = last;
            } else {
                i--;  // the same place again, with the list one shorter
            }
        }
        i++;
    } while (i < at<int32_t>(list, 0x2AAC));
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

}  // namespace decomp

// the handle's address in eax; the entity in eax
DECOMP_FUNC(00013860) {
    ctx.edx = decomp::at<uint32_t>(ctx.eax, 0);
    ctx.ecx = ctx.edx & 0xFFF;
    ctx.eax = decomp::G_EntHandleToEnt(ctx.eax);
    if (int32_t(ctx.ecx) < 0x540) ctx.edx >>= 12;
    decomp::ReturnCdecl(ctx);
}

// the entity in eax (kept), the vector in ecx; ecx and edx end as the vector's last and middle words, xmm0 as 0
namespace {
void SetVectorRegs(X86Context& ctx, uint32_t v) {
    ctx.edx = decomp::at<uint32_t>(v, 4);
    ctx.ecx = decomp::at<uint32_t>(v, 8);
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
}
}  // namespace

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
    decomp::G_Trace(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), Arg(ctx, 5), Arg(ctx, 6));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002601A0) {
    using decomp::Arg;
    decomp::G_TraceCapsule(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), Arg(ctx, 5), Arg(ctx, 6));
    decomp::ReturnCdecl(ctx);
}

// out in edi, the offset and value on the stack; the answer in eax
DECOMP_FUNC(002F5CB0) {
    ctx.eax = decomp::G_FindEntsByField(ctx.edi, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the weapon in ecx, precache on the stack
DECOMP_FUNC(0024ACC0) {
    ctx.eax = decomp::G_RegisterWeapon(ctx.ecx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the entity on the stack (eax ends as it); ecx and edx as the game leaves them, xmm0 0
namespace {
void InfoNotnull(X86Context& ctx) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::SP_info_notnull(ctx.eax);
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 0x144);
    ctx.edx = decomp::at<uint32_t>(ctx.eax, 0x148);
    ctx.xmm[0].u[0] = ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
}
}  // namespace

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
