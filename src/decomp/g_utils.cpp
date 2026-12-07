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

// the game's aligned frame (push ebp; mov ebp, esp; and esp, -16; sub esp, size; push ebx; push esi), built where the
// game builds it so the stack the game's callees see is the same: base() is the aligned base, the locals below it
class AlignedFrame {
public:
    explicit AlignedFrame(uint32_t size) {
        X86Context& ctx = *t_ctx;
        entry_esp_ = ctx.esp;
        entry_ebp_ = ctx.ebp;
        ctx.esp -= 4;
        title_global<uint32_t>(ctx.esp) = ctx.ebp;
        ctx.ebp = ctx.esp;
        base_ = ctx.esp & ~15u;
        ctx.esp = base_ - size - 8;
        title_global<uint32_t>(ctx.esp + 4) = ctx.ebx;
        title_global<uint32_t>(ctx.esp) = ctx.esi;
    }
    ~AlignedFrame() {
        t_ctx->esp = entry_esp_;
        t_ctx->ebp = entry_ebp_;
    }
    AlignedFrame(const AlignedFrame&) = delete;
    AlignedFrame& operator=(const AlignedFrame&) = delete;
    uint32_t base() const { return base_; }

private:
    uint32_t entry_esp_ = 0, entry_ebp_ = 0, base_ = 0;
};

// the entity a handle (a value, not its address) names, or 0
uint32_t HandleEnt(uint32_t value) {
    const uint32_t slot = value & 0xFFF;
    if (int32_t(slot) >= 0x540) return 0;
    if ((value >> 12) != title_global<uint32_t>(kHandleSlots + 4 + slot * 8)) return 0;
    return title_global<uint32_t>(kHandleSlots + slot * 8);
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
uint32_t G_Trace(uint32_t results, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t pass,
                 uint32_t mask) {
    return Trace(results, start, mins, maxs, end, pass, mask, 0);
}
uint32_t G_TraceCapsule(uint32_t results, uint32_t start, uint32_t mins, uint32_t maxs, uint32_t end, uint32_t pass,
                        uint32_t mask) {
    return Trace(results, start, mins, maxs, end, pass, mask, 1);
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

// the entity pool allocation shared by G_Spawn and G_TempEntity: the pool's alloc (0x0028c0f0, the pool in ecx)
// for the pool id (0..0x62 from the pool table at 0x0095f638 +0x38, else none), the global allocator (0x00042c50)
// when the id is -1 or that fails; then G_InitGentity (0x002d6ba0, the entity in eax, the id on the stack). 0 when
// neither gives memory. The spawn count (0x00985374) is left to the callers
uint32_t AllocGentity(uint32_t id, bool try_pool) {
    if (try_pool) {
        const uint32_t pools = title_global<uint32_t>(0x0095F638);
        const uint32_t pool = (Wrap(id) >= 0 && Wrap(id) < 0x63) ? at<uint32_t>(pools, 0x38 + id * 4) : 0;
        const uint32_t ent = CallRegs(0x0028C0F0, {{&X86Context::ecx, pool}, {&X86Context::esi, id}}, {0x10, 0x460});
        if (ent) return CallRegs(0x002D6BA0, {{&X86Context::eax, ent}, {&X86Context::esi, id}}, {id});
    }
    const uint32_t ent = CallRegs(0x00042C50, {{&X86Context::esi, id}}, {0x10, 0x460});
    if (!ent) return 0;
    return CallRegs(0x002D6BA0, {{&X86Context::eax, ent}, {&X86Context::esi, id}}, {id});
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

// G_TempEntity: an event entity (type 0x11 + event) at an origin from the default pool: the classname
// "tempEntity" (script string 0x00984c50 into +0x25c through 0x0011d600, its configstring index through
// 0x00292fe0 into +0x260), freed after the event (+0x1a4 1, +0x1a8 level.time), the trajectory base and current
// origin at the origin with no delta, then linked (0x002d7fe0, edi) and 0x002fb310. eax is the entity; xmm0-xmm2
// the origin, xmm3 0, as the game leaves them
uint32_t G_TempEntity(uint32_t origin, uint8_t event) {
    X86Context& c = *t_ctx;
    const uint32_t id = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34);
    const uint32_t ent = AllocGentity(id, id != 0xFFFFFFFF);
    title_global<uint32_t>(0x00985374) += 1;
    const uint8_t type = uint8_t(event + 0x11);
    const uint32_t ebx = (c.ebx & ~0xFFu) | type;
    at<uint8_t>(ent, 0) = type;
    CallRegs(0x0011D600, {{&X86Context::ecx, ent + 0x25C}, {&X86Context::ebx, ebx}, {&X86Context::esi, ent}}, {0x00984C50});
    const uint32_t name = at<uint32_t>(ent, 0x25C);
    const uint32_t index = CallRegs(0x00292FE0, {{&X86Context::edx, name ? name + 6 : 0}, {&X86Context::ebx, ebx},
                                                  {&X86Context::esi, ent}, {&X86Context::edi, name}}, {});
    at<uint32_t>(ent, 0x260) = index;
    at<uint32_t>(ent, 0x1A4) = 1;
    at<uint32_t>(ent, 0x1A8) = title_global<uint32_t>(kLevelTime);
    const float x = at<float>(origin, 0), y = at<float>(origin, 4), z = at<float>(origin, 8);
    at<float>(ent, 0x20) = x;
    at<float>(ent, 0x24) = y;
    at<float>(ent, 0x28) = z;
    at<uint32_t>(ent, 0x14) = 0;
    at<uint32_t>(ent, 0x18) = 0;
    at<uint32_t>(ent, 0x1C) = 0;
    at<float>(ent, 0x34) = 0.0f;
    at<float>(ent, 0x30) = 0.0f;
    at<float>(ent, 0x2C) = 0.0f;
    at<float>(ent, 0x140) = x;
    at<float>(ent, 0x144) = y;
    at<float>(ent, 0x148) = z;
    const float xs[4] = {x, y, z, 0.0f};
    for (uint32_t i = 0; i < 4; i++) {
        c.xmm[i] = X86Xmm{};
        c.xmm[i].f[0] = xs[i];
    }
    const uint32_t eax = CallRegs(0x002D7FE0, {{&X86Context::eax, origin}, {&X86Context::ebx, ebx}, {&X86Context::esi, ent},
                                                {&X86Context::edi, ent}}, {});
    CallRegs(0x002FB310, {{&X86Context::eax, eax}, {&X86Context::ebx, ebx}, {&X86Context::esi, ent}, {&X86Context::edi, ent}}, {});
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

// G_EntHandleToEnt as the game calls it (0x00013860, the handle's address in eax): the entity, with ecx and edx left
// as that function leaves them (ecx the slot, edx the handle's generation when the slot is in range)
uint32_t HandleToEntRegs(uint32_t handle) {
    X86Context& c = *t_ctx;
    c.edx = at<uint32_t>(handle, 0);
    c.ecx = c.edx & 0xFFF;
    const uint32_t ent = G_EntHandleToEnt(handle);
    if (int32_t(c.ecx) < 0x540) c.edx >>= 12;
    return ent;
}

// the vehicle def of a vehicle record (+0x178, a short index into the defs at 0x00950a28)
uint32_t VehicleDef(uint32_t rec) {
    return title_global<uint32_t>(0x00950A28 + uint32_t(int32_t(at<int16_t>(rec, 0x178))) * 4);
}

// the client of a player entity (+0x23c) has the vehicle flag (0x100000 in +0xc0) without 0x400000, and the entity
// it rides (its handle at +0x1a0) is a vehicle (+0x248)
uint32_t RidingVehicle(uint32_t ent) {
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    if (!client) return 0;
    const uint32_t flags = at<uint32_t>(client, 0xC0);
    if (!(flags & 0x100000) || (flags & 0x400000)) return 0;
    return 1;
}

// G_ClientInVehicle: 1 when the player rides a vehicle whose def is not of type 5 and has no open seat (+0x3c 0);
// ecx and edx as the game leaves them
uint32_t G_ClientInVehicle(uint32_t ent) {
    X86Context& c = *t_ctx;
    if (!RidingVehicle(ent)) return 0;
    if (at<uint32_t>(ent, 0x1A0) == 0) return 0;
    const uint32_t veh = HandleToEntRegs(ent + 0x1A0);
    const uint32_t rec = at<uint32_t>(veh, 0x248);
    if (!rec) return 0;
    const uint32_t def = VehicleDef(rec);
    if (at<uint16_t>(def, 0x20) == 5) return 0;
    c.ecx = at<uint32_t>(def, 0x3C);
    if (c.ecx) return 0;
    return 1;
}

// G_ClientInOpenVehicle: 1 when the player rides a vehicle whose def has an open seat (+0x3c set); ecx (the def) and
// edx (its +0x3c) as the game leaves them
uint32_t G_ClientInOpenVehicle(uint32_t ent) {
    X86Context& c = *t_ctx;
    if (!RidingVehicle(ent)) return 0;
    if (!HandleToEntRegs(ent + 0x1A0)) return 0;
    const uint32_t rec = at<uint32_t>(HandleToEntRegs(ent + 0x1A0), 0x248);
    if (!rec) return 0;
    c.ecx = VehicleDef(rec);
    c.edx = at<uint32_t>(c.ecx, 0x3C);
    return c.edx != 0 ? 1 : 0;
}

// G_VehicleCountRider: the vehicle record's rider count (+0x2fc of +0x248) up or down by one, unless the entity's
// rider handle (+0x1a0) names the player (0x0095f534 +4); returns the new count, or that pointer when skipped.
// ecx and edx as the game leaves them (the handle's generation, the entity it names)
uint32_t G_VehicleCountRider(uint32_t ent, uint32_t add) {
    X86Context& c = *t_ctx;
    c.ecx = at<uint32_t>(ent, 0x1A0);
    const uint32_t rec = at<uint32_t>(ent, 0x248);
    const uint32_t slot = c.ecx & 0xFFF;
    c.edx = 0;
    if (int32_t(slot) < 0x540) {
        const uint32_t gen = title_global<uint32_t>(kHandleSlots + 4 + slot * 8);
        c.ecx >>= 12;
        if (c.ecx == gen) c.edx = title_global<uint32_t>(kHandleSlots + slot * 8);
    }
    const uint32_t player = title_global<uint32_t>(0x0095F534);
    if (c.edx == at<uint32_t>(player, 4)) return player;
    uint32_t count = at<uint32_t>(rec, 0x2FC);
    count = add ? count + 1 : count - 1;
    at<uint32_t>(rec, 0x2FC) = count;
    return count;
}

// G_GetTouchTypeFlag: the contents flag an entity touches as: 8 for a vehicle, 0x400000 with no +0x244 record,
// 0x40000000 for a client, else by the record's type (+4) 1, 2, 3: 0x40000, 0x80000, 0x100000, other 0; edx as the
// game leaves it
uint32_t G_GetTouchTypeFlag(uint32_t ent) {
    X86Context& c = *t_ctx;
    if (at<uint32_t>(ent, 0x248)) return 8;
    const uint32_t rec = at<uint32_t>(ent, 0x244);
    if (!rec) return 0x400000;
    c.edx = at<uint32_t>(ent, 0x23C);
    if (c.edx) return 0x40000000;
    switch (at<uint32_t>(rec, 4)) {
    case 1: return 0x40000;
    case 2: return 0x80000;
    case 3: return 0x100000;
    default: return 0;
    }
}

// Vehicle_GetTankEntityNum: into out the entity number (+0x224) of the tank a vehicle slot (0x340 bytes each from
// 0x0098537c) holds: a def of type 2 with a crew (+0x190), its entity a live vehicle (+0x248, health +0x350 above 0)
// without a rider (+0x1a0 0); else 0. Returns out, ecx and edx as the game leaves them
uint32_t Vehicle_GetTankEntityNum(uint32_t index, uint32_t out) {
    X86Context& c = *t_ctx;
    const uint32_t slot = Wrap(index * 0x340 + title_global<uint32_t>(0x0098537C));
    const uint32_t ent = [&]() -> uint32_t {
        c.edx = at<uint32_t>(slot, 0x170);
        c.ecx = slot + 0x170;
        if (!c.edx) return 0;
        c.edx = VehicleDef(slot);
        if (at<uint16_t>(c.edx, 0x20) != 2) return 0;
        c.edx = at<uint32_t>(slot, 0x190);
        if (!c.edx) return 0;
        const uint32_t e = HandleToEntRegs(slot + 0x170);
        c.ecx = at<uint32_t>(e, 0x248);
        if (!c.ecx) return 0;
        c.ecx = at<uint32_t>(e, 0x350);
        if (int32_t(c.ecx) <= 0) return 0;
        c.ecx = at<uint32_t>(e, 0x1A0);
        if (c.ecx) return 0;
        return e;
    }();
    at<uint32_t>(out, 0) = ent ? at<uint32_t>(ent, 0x224) : 0;
    return out;
}

// G_DObjGetTagMatrixPtr: the address of an entity's bone matrix for a tag name (its index through 0x0023aea0, esi
// the name), after the skeleton is brought up to date (0x002d7210, edi the entity): 64 bytes a bone from +0x30 of the
// skeleton (+0x20 of the dobj +0x22c), past the dobj's root bones (+0x60), or the bone's offset alone without a
// skeleton; 0 with no dobj or no such tag. ecx as the game leaves it
uint32_t G_DObjGetTagMatrixPtr(uint32_t ent, uint32_t tag) {
    X86Context& c = *t_ctx;
    const uint32_t dobj = at<uint32_t>(ent, 0x22C);
    if (!dobj) return 0;
    const int32_t bone = int32_t(CallRegs(0x0023AEA0, {{&X86Context::eax, dobj}, {&X86Context::esi, tag}, {&X86Context::edi, ent}}, {}));
    if (bone < 0) return 0;
    CallRegs(0x002D7210, {{&X86Context::esi, uint32_t(bone)}, {&X86Context::edi, ent}}, {});
    const uint32_t d = at<uint32_t>(ent, 0x22C);
    c.ecx = at<uint32_t>(d, 0x20);
    const uint32_t base = c.ecx ? (uint32_t(at<uint8_t>(d, 0x60)) << 6) + c.ecx + 0x30 : 0;
    return (uint32_t(bone) << 6) + base;
}

// G_EntityArray_FindByStringField: the first entity pointer from begin to end (0 entries skipped) whose script
// string field (at offset ebx) is set, not empty and equal to name (0x0011d820); its place goes to out and out is
// returned. The game keeps the field's copy in out's own argument slot and releases it, then name (passed by value)
uint32_t G_EntityArray_FindByStringField(uint32_t field) {
    X86Context& c = *t_ctx;
    const uint32_t e = c.esp;  // the return address
    const uint32_t out = at<uint32_t>(e, 4);
    const uint32_t temp = e + 4, name = e + 8;
    const uint32_t end = at<uint32_t>(e, 0x10);
    c.esp = e - 0xC;  // ebp, esi and edi pushed
    CallReg(&X86Context::ecx, temp, 0x0011D5D0, {0});
    uint32_t p = at<uint32_t>(e, 0xC);
    for (; p != end; p += 4) {
        const uint32_t ent = at<uint32_t>(p, 0);
        if (!ent) continue;
        CallReg(&X86Context::ecx, temp, 0x0011D600, {ent + field});
        const uint32_t s = at<uint32_t>(temp, 0);
        if (!s || s + 6 == 0 || !at<uint8_t>(s, 6)) continue;
        if (Call(0x0011D820, {temp, name}) & 0xFF) break;
    }
    CallReg(&X86Context::ecx, temp, 0x0011D640, {});
    at<uint32_t>(out, 0) = p;
    CallReg(&X86Context::ecx, name, 0x0011D640, {});
    c.esp = e;
    return out;
}

// G_FindEntityByStringField: the entity of the list (esi: its count at +0x2aac, the pointers from +0x2ab0) whose
// script string field at offset (on the stack) equals the script string at name (edx), or 0. The game keeps the
// found place in its argument slot. ecx and edx end as the count and the list's end
uint32_t G_FindEntityByStringField(uint32_t list, uint32_t name, uint32_t field) {
    X86Context& c = *t_ctx;
    const uint32_t e = c.esp;
    const uint32_t begin = list + 0x2AB0;
    // the game's pushes: ebx, end, begin, then the name's copy (0x0011d5e0) in the next word
    at<uint32_t>(e - 4, 0) = c.ebx;
    at<uint32_t>(e - 8, 0) = Wrap(list + at<uint32_t>(list, 0x2AAC) * 4 + 0x2AB0);
    at<uint32_t>(e - 0xC, 0) = begin;
    at<uint32_t>(e - 0x10, 0) = begin;
    c.esp = e - 0x10;
    CallReg(&X86Context::ecx, e - 0x10, 0x0011D5E0, {name});
    // G_EntityArray_FindByStringField(out = the argument slot, name, begin, end), ebx the field
    c.esp = e - 0x14;
    at<uint32_t>(c.esp, 0) = e + 4;
    c.esp -= 4;
    const uint32_t saved_ebx = c.ebx;
    c.ebx = field;
    G_EntityArray_FindByStringField(field);
    c.ebx = saved_ebx;
    c.esp = e;
    c.ecx = at<uint32_t>(list, 0x2AAC);
    c.edx = Wrap(list + c.ecx * 4 + 0x2AB0);
    const uint32_t found = at<uint32_t>(e, 4);
    return found == c.edx ? 0 : at<uint32_t>(found, 0);
}

// G_AllocWorldEntity and G_AllocPlayerEntity: a new entity as G_Spawn makes it for the default pool, kept in the
// level's slot (edi +8 or +4); the player's only when that slot is empty. ecx is the spawn count when out of memory
uint32_t G_AllocLevelEntity(uint32_t slot) {
    X86Context& c = *t_ctx;
    const uint32_t ent = G_Spawn(0xFFFFFFFF);
    if (!ent) c.ecx = title_global<uint32_t>(0x00985374);
    at<uint32_t>(slot, 0) = ent;
    return ent;
}

// G_EntityRemoveNotifyCallback: clears the entry {+8 key, +0xc value} matching key and value in a chain of blocks
// (six entries each, the next block at +0x38); al 1 when found (eax's upper bytes the entry's address, ecx its index,
// edx its block), else eax 0
uint32_t G_EntityRemoveNotifyCallback(uint32_t block, uint32_t key, uint32_t value) {
    X86Context& c = *t_ctx;
    for (;;) {
        for (uint32_t i = 0; i < 6; i++) {
            if (at<uint32_t>(block, 8 + i * 8) == key && at<uint32_t>(block, 0xC + i * 8) == value) {
                at<uint32_t>(block, 0xC + i * 8) = 0;
                at<uint32_t>(block, 8 + i * 8) = 0;
                c.ecx = i, c.edx = block;
                return ((block + 0xC + i * 8) & ~0xFFu) | 1;
            }
        }
        c.ecx = 6, c.edx = block;
        block = at<uint32_t>(block, 0x38);
        if (!block) return 0;
    }
}

// G_EntityAddNotifyCallback: puts {key, value} in the first entry with no value of a chain of blocks (six entries
// each, the next at +0x38), adding a zeroed block of 0x3c bytes from the allocator at 0x0095f568 (0x00044850) when all
// are full; al 1 (ecx key, edx value), or 0 when the allocation fails
uint32_t G_EntityAddNotifyCallback(uint32_t block, uint32_t key, uint32_t value) {
    X86Context& c = *t_ctx;
    for (;;) {
        for (uint32_t i = 0; i < 6; i++) {
            if (at<uint32_t>(block, 0xC + i * 8) == 0) {
                c.ecx = key, c.edx = value;
                at<uint32_t>(block, 8 + i * 8) = key;
                at<uint32_t>(block, 0xC + i * 8) = value;
                return 1;
            }
        }
        if (!at<uint32_t>(block, 0x38)) {
            const uint32_t next = CallReg(&X86Context::ecx, title_global<uint32_t>(0x0095F568), 0x00044850, {0x3C, 0});
            if (next) {
                for (uint32_t o = 0; o < 0x3C; o += 4) at<uint32_t>(next, o) = 0;
                c.ecx = next + 0x3C, c.edx = 0;
            }
            at<uint32_t>(block, 0x38) = next;
            if (!next) return 0;
        }
        block = at<uint32_t>(block, 0x38);
    }
}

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

// G_FloatOnWater: an entity (esi) put on the water's surface: the height of the water at its x, y (0x00044ee0, on
// the x87 stack) plus its record's float offset (+0x250 +0xf8, a short), the trajectory base and current origin
// there with no delta. xmm0 0, xmm1 and xmm2 x and y, as the game leaves them; eax the water call's
uint32_t G_FloatOnWater(uint32_t ent) {
    X86Context& c = *t_ctx;
    const uint32_t x = at<uint32_t>(ent, 0x140), y = at<uint32_t>(ent, 0x144);
    const uint32_t rec = at<uint32_t>(ent, 0x250);
    const float offset = rec ? float(int32_t(at<int16_t>(rec, 0xF8))) : 0.0f;
    // the game's frame: the offset, x and y in its locals, then three arguments
    const uint32_t e = c.esp;
    c.esp = e - 0x10;
    at<float>(c.esp, 0) = offset;
    at<uint32_t>(c.esp, 4) = x;
    at<uint32_t>(c.esp, 8) = y;
    const uint32_t eax = Call(0x00044EE0, {0, x, y});
    c.esp = e;
    const float z = float(X87(c.st[c.top & 7] + double(offset)));
    x87_pop(c);
    c.xmm[0] = X86Xmm{};
    c.xmm[1] = X86Xmm{};
    c.xmm[2] = X86Xmm{};
    c.xmm[1].u[0] = x;
    c.xmm[2].u[0] = y;
    at<float>(ent, 0x28) = z;
    at<uint32_t>(ent, 0x20) = x;
    at<uint32_t>(ent, 0x24) = y;
    at<uint32_t>(ent, 0x14) = 0;
    at<uint32_t>(ent, 0x18) = 0;
    at<uint32_t>(ent, 0x1C) = 0;
    at<float>(ent, 0x34) = 0.0f;
    at<float>(ent, 0x30) = 0.0f;
    at<float>(ent, 0x2C) = 0.0f;
    at<uint32_t>(ent, 0x140) = x;
    at<uint32_t>(ent, 0x144) = y;
    at<float>(ent, 0x148) = z;
    return eax;
}

// G_EntityList_Init: an entity list (eax) cleared: its 0x2a words of bits all set for the 0x540 entities after
// clearing, each of the 0x540 {entity, generation} slots from +0xa8 to {0, 1}, the count at +0x2aa8 0. ecx and edx
// end as the game leaves them
void G_EntityList_Init(uint32_t list) {
    X86Context& c = *t_ctx;
    for (int32_t i = 0x28; i >= 0; i--) at<uint32_t>(list, 4 + uint32_t(i) * 4) = 0;
    for (uint32_t i = 0; i < 0x540; i++) {
        at<uint32_t>(list, 0xA8 + i * 8) = 0;
        at<uint32_t>(list, 0xAC + i * 8) = 1;
    }
    at<uint32_t>(list, 0x2AA8) = 0;
    for (uint32_t i = 0; i < 0x540; i++) {
        c.edx = i >> 5;
        c.ecx = at<uint32_t>(list, c.edx * 4) | (1u << (i & 31));
        at<uint32_t>(list, c.edx * 4) = c.ecx;
    }
}

// G_GetPlayerTurret: the turret a player uses: the entity its handle +0x1a0 names when the client has the vehicle
// flag (0x100000 in +0xc0) and that entity is a turret (0x200000 in +0x134), else 0; ecx the entity, edx as the
// handle call leaves it
uint32_t G_GetPlayerTurret(uint32_t ent) {
    X86Context& c = *t_ctx;
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    if (!client || !(at<uint32_t>(client, 0xC0) & 0x100000) || !at<uint32_t>(ent, 0x1A0)) return 0;
    c.ecx = HandleToEntRegs(ent + 0x1A0);
    return (at<uint32_t>(c.ecx, 0x134) & 0x200000) ? c.ecx : 0;
}

// G_ClientFreeHeldEntity: the entity a player holds (client +0x5f0) let go: its owner (+0x29c), flags (+0x134) and
// handle (+0x1a0) cleared, its next think the next level time with think 0x0c, the client's slot cleared. Returns it;
// ecx 0, edx the client when there was one
uint32_t G_ClientFreeHeldEntity(uint32_t ent) {
    X86Context& c = *t_ctx;
    const uint32_t held = at<uint32_t>(at<uint32_t>(ent, 0x23C), 0x5F0);
    c.ecx = 0;
    if (!held) return 0;
    at<uint32_t>(held, 0x29C) = 0;
    at<uint32_t>(held, 0x134) = 0;
    at<uint32_t>(held, 0x1A0) = 0;
    at<uint32_t>(held, 0x328) = title_global<uint32_t>(kLevelTime) + 1;
    at<uint32_t>(held, 0x32C) = 0x0C;
    c.edx = at<uint32_t>(ent, 0x23C);
    at<uint32_t>(c.edx, 0x5F0) = 0;
    return held;
}

// Fill_Clip: a weapon's clip (the def's clip index +0x5a0 into the player state's clips at +0x280, the clip size from
// 0x00935338) filled from its ammo (the def's ammo index +0x598, the ammo at +0x110), as much as there is; nothing
// for a weapon index outside 1..the weapon count (0x0095f4d4). eax, ecx, edx as the game leaves them
void Fill_Clip(uint32_t ps, uint32_t weapon) {
    X86Context& c = *t_ctx;
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(kWeaponDefs), weapon * 4);
    c.eax = def;
    c.ecx = weapon;
    c.edx = at<uint32_t>(def, 0x5A0);
    const uint32_t ammo = at<uint32_t>(def, 0x598);
    if (int32_t(weapon) <= 0 || int32_t(weapon) > title_global<int32_t>(0x0095F4D4)) return;
    const uint32_t clip = ps + 0x280 + c.edx * 4, store = ps + 0x110 + ammo * 4;
    c.eax = title_global<uint32_t>(0x00935338 + c.edx * 4) - at<uint32_t>(clip, 0);
    c.ecx = at<uint32_t>(store, 0);
    if (int32_t(c.eax) > int32_t(c.ecx)) c.eax = c.ecx;
    if (!c.eax) return;
    c.ecx -= c.eax;
    at<uint32_t>(store, 0) = c.ecx;
    at<uint32_t>(clip, 0) += c.eax;
}

// BodySink: a corpse's think: after 6500 ms from its time +0x2f0 it is unlinked (its link +0xd0 cleared, 0x002aacb0)
// and +0x294 cleared; until then it sinks one unit a frame (+0x28 less 1) and thinks again next level time. eax and
// ecx as the game leaves them on that path
void BodySink(uint32_t ent) {
    X86Context& c = *t_ctx;
    const uint32_t time = title_global<uint32_t>(kLevelTime);
    c.edx = at<uint32_t>(ent, 0x2F0);
    c.ecx = time - c.edx;
    if (int32_t(c.ecx) > 0x1964) {
        at<uint32_t>(ent, 0xD0) = 0;
        c.eax = CallRegs(0x002AACB0, {{&X86Context::eax, ent + 0xD0}, {&X86Context::esi, ent}}, {});
        at<uint8_t>(ent, 0x294) = 0;
        return;
    }
    const float z = at<float>(ent, 0x28) - g(0x0083EB20);
    c.eax = time + 1;
    at<uint32_t>(ent, 0x328) = c.eax;
    at<float>(ent, 0x28) = z;
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = z;
}

// a call into recompiled code with no stack arguments and the registers as they are, leaving eax, ecx and edx as the
// callee leaves them (ebx, esi, edi and ebp kept)
void CallScratch(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
}

// G_FreeFieldStrings: each string field (type 0x10) of a field table ({offset, type} pairs, ending at type 0) of the
// structure at base released (ScriptStringRep_Release 0x0011d5b0, the string in ecx) and cleared. eax ends 0, ecx
// and edx as the game leaves them
void G_FreeFieldStrings(uint32_t fields, uint32_t base) {
    X86Context& c = *t_ctx;
    for (uint32_t f = fields; at<uint32_t>(f, 4) != 0; f += 8) {
        if (at<uint32_t>(f, 4) != 0x10) continue;
        const uint32_t slot = at<uint32_t>(f, 0) + base;
        c.ecx = at<uint32_t>(slot, 0);
        if (c.ecx == 0) continue;
        CallScratch(0x0011D5B0);  // the string in ecx
        at<uint32_t>(slot, 0) = 0;
    }
}

// Com_HashKeyNoCase: a name's hash, lower case: each character (A-Z made a-z, signed) xored into the hash rotated left
// by 5; 0 for no name. ecx's low byte and edx as the game leaves them (the last character read, the name's end)
uint32_t Com_HashKeyNoCase(uint32_t name) {
    X86Context& c = *t_ctx;
    if (name == 0) return 0;
    uint32_t hash = 0;
    int8_t ch = at<int8_t>(name, 0);
    c.ecx = (c.ecx & ~0xFFu) | uint8_t(ch);
    if (ch == 0) return 0;
    for (;;) {
        if (ch >= 0x41 && ch <= 0x5A) ch = int8_t(ch + 0x20);
        hash = ((hash << 5) | (hash >> 27)) ^ uint32_t(int32_t(ch));
        ch = at<int8_t>(name, 1);
        name++;
        if (ch == 0) break;
    }
    c.ecx = c.ecx & ~0xFFu;
    c.edx = name;
    return hash;
}

constexpr uint32_t kSpawnVarCharCount = 0x00985624;  // level.numSpawnVarChars, then the characters (0x800)
constexpr uint32_t kSpawnVarChars = 0x00985628;

// G_AddSpawnVarToken: a spawn var's text copied after the others in level.spawnVarChars (G_Error 0x00248af0 when it
// does not fit); its copy is returned, ecx the old count and edx the new one
uint32_t G_AddSpawnVarToken(uint32_t text) {
    X86Context& c = *t_ctx;
    const uint32_t length = uint32_t(std::strlen(static_cast<const char*>(kernel::HostPtr(text))));
    if (int32_t(title_global<uint32_t>(kSpawnVarCharCount) + length + 1) > 0x800) Call(0x00248AF0, {0x00839D74});
    const uint32_t copy = title_global<uint32_t>(kSpawnVarCharCount) + kSpawnVarChars;
    for (uint32_t i = 0; i <= length; i++) at<uint8_t>(copy, i) = at<uint8_t>(text, i);
    c.ecx = title_global<uint32_t>(kSpawnVarCharCount);
    c.edx = c.ecx + length + 1;
    title_global<uint32_t>(kSpawnVarCharCount) = c.edx;
    return copy;
}

// Q_strncpySubLen: up to count characters of src from start copied into dest (stopping at src's end, and at max - 1
// characters from the start of src), dest ended with 0 and the copied count written to *length; nothing at all when
// start is not below max. Returns length (start when nothing was done); ecx as the game leaves it
uint32_t Q_strncpySubLen(uint32_t dest, uint32_t length, uint32_t src, int32_t start, int32_t count, int32_t max) {
    X86Context& c = *t_ctx;
    c.edx = uint32_t(max);
    if (start >= max) return uint32_t(start);
    c.ecx = uint32_t(count) + uint32_t(start);
    int32_t end = max - 1;
    if (end >= int32_t(c.ecx)) end = int32_t(c.ecx);
    uint32_t copied = 0;
    for (int32_t i = start; i < end; i++) {
        const uint8_t ch = at<uint8_t>(src, uint32_t(i));
        c.ecx = (c.ecx & ~0xFFu) | ch;
        if (ch == 0) break;
        at<uint8_t>(dest, uint32_t(i - start)) = ch;
        copied++;
    }
    c.edx = copied;
    at<uint32_t>(length, 0) = copied;
    at<uint8_t>(dest, copied) = 0;
    return length;
}

constexpr uint32_t kVaBuffer = 0x0092F148;   // va's format buffer (0x400)
constexpr uint32_t kVaStrings = 0x00927F60;  // the ring its results are kept in (0x400), the next place at 0x0098ad2c
constexpr uint32_t kVaNext = 0x0098AD2C;

// va: the format with the arguments (args: their address on the stack) printed (_vsnprintf 0x001efce2) into a buffer,
// an error (Com_Error 0x002938f0) when it does not fit, then copied into the next place of a ring of 0x400 characters
// (from its start when it would not fit before 0x3ff) and returned; ecx 0, edx the copy
uint32_t va(uint32_t format, uint32_t args) {
    X86Context& c = *t_ctx;
    const int32_t length = int32_t(Call(0x001EFCE2, {kVaBuffer, 0x400, format, args}));
    title_global<uint8_t>(kVaBuffer + 0x3FF) = 0;
    if (length < 0 || length >= 0x400) Call(0x002938F0, {1, 0x00833830});
    uint32_t next = title_global<uint32_t>(kVaNext);
    if (int32_t(next + uint32_t(length)) >= 0x3FF) next = 0;
    const uint32_t copy = kVaStrings + next;
    for (uint32_t i = 0; i <= uint32_t(length); i++) at<uint8_t>(copy, i) = at<uint8_t>(kVaBuffer, i);
    title_global<uint32_t>(kVaNext) = next + uint32_t(length) + 1;
    c.ecx = 0;
    c.edx = copy;
    return copy;
}

// a 16-byte SSE value of the game's
X86Xmm Xmm(uint32_t va) {
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = title_global<uint32_t>(va + i * 4);
    return v;
}

// FastSinCos: the sine and cosine of an angle (radians) at once, as the game's packed SSE code computes them: the four
// lanes {angle + c, angle, angle + c, angle} (c = 0x0083efe0, a quarter turn) reduced into one period by the rounding
// constant 0x008febd0 and the masks and constants from 0x0082e0b0, then a polynomial of odd powers to the ninth. Lane 0
// is the sine and lane 1 the cosine. xmm0 to xmm6 end as the game leaves them
void FastSinCos(uint32_t sine, uint32_t cosine, float angle) {
    X86Context& c = *t_ctx;
    const float quarter = g(0x0083EFE0);
    const X86Xmm mask = Xmm(0x0082E0B0), round = Xmm(0x008FEBD0);
    const X86Xmm k1 = Xmm(0x0082E1E0), k3 = Xmm(0x0082E1F0), k4 = Xmm(0x0082E200), p1 = Xmm(0x0082E210),
                 p3 = Xmm(0x0082E220), p5 = Xmm(0x0082E230), p7 = Xmm(0x0082E240), p9 = Xmm(0x0082E250);
    X86Xmm x, x2, x3, x4, x5, x7, r;
    for (int i = 0; i < 4; i++) {
        const float a = (i & 1) ? angle + 0.0f : angle + quarter;
        const uint32_t abs = ~mask.u[i] & std::bit_cast<uint32_t>(a);
        float v = std::bit_cast<float>(mask.u[i] ^ abs);
        v = v * k1.f[i];
        float t = v - round.f[i];
        t = t + round.f[i];
        t = t - v;
        t = t - k3.f[i];
        float y = std::bit_cast<float>(~mask.u[i] & std::bit_cast<uint32_t>(t));
        y = y - k4.f[i];
        x.f[i] = y;
        x2.f[i] = y * y;
        x4.f[i] = x2.f[i] * x2.f[i];
        x3.f[i] = y * x2.f[i];
        x5.f[i] = y * x4.f[i];
        float sum = x5.f[i] * x4.f[i];
        sum = sum * p9.f[i];
        x7.f[i] = x3.f[i] * x4.f[i];
        x7.f[i] = x7.f[i] * p7.f[i];
        sum = sum + x7.f[i];
        x5.f[i] = x5.f[i] * p5.f[i];
        sum = sum + x5.f[i];
        x3.f[i] = x3.f[i] * p3.f[i];
        sum = sum + x3.f[i];
        x.f[i] = x.f[i] * p1.f[i];
        sum = sum + x.f[i];
        r.f[i] = sum;
    }
    title_global<float>(sine) = r.f[0];
    title_global<float>(cosine) = r.f[1];
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = r.f[1];
    c.xmm[1] = p1;
    c.xmm[2] = p3;
    c.xmm[3] = p5;
    c.xmm[4] = r;
    c.xmm[5] = p7;
    c.xmm[6] = x7;
}

// a scalar in an xmm register (its other lanes 0)
X86Xmm Scalar(float f) {
    X86Xmm v{};
    v.f[0] = f;
    return v;
}

// AnglesToAxis (the game's AngleVectors): forward, right and up from pitch, yaw and roll (degrees, made radians by
// 0x0083edd8 on the x87): forward {cp*cy, cp*sy, -sp}, right and up with the sign constant 0x0083eb34. The game keeps
// each angle in its second argument's slot (arg2 here: the address of that slot) and the sines of pitch and roll in
// its argument slots; eax, ecx, edx and xmm0 to xmm7 end as the game leaves them (ecx is a local's address: entry
// esp - 4)
void AnglesToAxis(uint32_t angles, uint32_t forward, uint32_t right, uint32_t up, uint32_t arg0) {
    X86Context& c = *t_ctx;
    const uint32_t arg1 = arg0 + 4;
    const uint32_t local = arg0 - 0x14;  // the game's locals: sy, cy, cp, cr at entry esp - 0x10..-4
    const uint32_t sy = local, cy = local + 4, cp = local + 8, cr = local + 0x0C;
    const double scale = double(g(0x0083EDD8));
    title_global<float>(arg1) = float(X87(double(at<float>(angles, 4)) * scale));
    FastSinCos(sy, cy, title_global<float>(arg1));
    title_global<float>(arg1) = float(X87(double(at<float>(angles, 0)) * scale));
    FastSinCos(arg0, cp, title_global<float>(arg1));
    const float fsy = title_global<float>(sy), fcy = title_global<float>(cy), fcp = title_global<float>(cp);
    at<float>(forward, 4) = fcp * fsy;
    at<float>(forward, 0) = fcp * fcy;
    at<float>(forward, 8) = 0.0f - title_global<float>(arg0);
    const float roll = float(X87(double(at<float>(angles, 8)) * scale));
    title_global<float>(arg1) = roll;
    c.edx = Bits(roll);
    FastSinCos(arg1, cr, roll);
    const float sr = title_global<float>(arg1), sp = title_global<float>(arg0), fcr = title_global<float>(cr);
    const float sign = g(0x0083EB34);
    const float srsp = sr * sp;
    const float srspcy = srsp * fcy;
    const float crsy = fcr * fsy;
    at<float>(right, 0) = crsy - srspcy;
    const float srspsy = srsp * fsy;
    float t = fcr * fcy;
    t = t * sign;
    at<float>(right, 4) = t - srspsy;
    float rz = sr * fcp;
    rz = rz * sign;
    at<float>(right, 8) = rz;
    const float crsp = fcr * sp;
    const float crspcy = crsp * fcy;
    const float srsy = sr * fsy;
    const float crspsy = crsp * fsy;
    const float srcy = sr * fcy;
    const float u0 = crspcy + srsy;
    const float u1 = crspsy - srcy;
    const float u2 = fcr * fcp;
    at<float>(up, 0) = u0;
    at<float>(up, 4) = u1;
    at<float>(up, 8) = u2;
    c.eax = arg1;
    c.ecx = cr;
    c.xmm[0] = Scalar(u1);
    c.xmm[1] = Scalar(srcy);
    c.xmm[2] = Scalar(u2);
    c.xmm[3] = Scalar(fcy);
    c.xmm[4] = Scalar(fsy);
    c.xmm[5] = Scalar(fcp);
    c.xmm[6] = Scalar(u0);
    c.xmm[7] = Scalar(srsy);
}

// G_SetModel: an entity's model by name (0x00241f40, the name in eax: from the model list 0x0095f6ac at the index,
// else the entity's +0x220, else the level's default +0x34 of 0x0095f638) kept at +0x258. When the model's first
// part names its type (a virtual call of the part's object) as the string at 0x0098c394 (made the first time from
// 0x008329a0) and its info +0x1c is of kind 0xf, the entity's actor record (0x002be200, the entity in esi) gets a
// random variant 1..count-1 (+0x4c) at +0xee. The game's frame is built where the game builds it (locals at entry
// esp - 0x24); eax as the game leaves it
uint32_t G_SetModel(uint32_t ent, uint32_t name, uint32_t index) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    struct Restore {
        X86Context& c;
        uint32_t esp;
        ~Restore() { c.esp = esp; }
    } restore{c, entry};
    c.esp = entry - 0x30;
    const uint32_t out = c.esp + 0x0C, type = c.esp + 0x10;
    uint32_t eax = 1;
    if (!(title_global<uint8_t>(0x0098C3B4) & 1)) {
        title_global<uint32_t>(0x0098C3B4) |= 1;
        eax = CallReg(&X86Context::ecx, 0x0098C394, 0x00011060, {0x008329A0});
    }
    if (name == 0) return eax;
    if (index == 0xFFFFFFFFu) {
        index = at<uint32_t>(ent, 0x220);
        if (index == 0xFFFFFFFFu) index = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34);
    }
    CallEax(0x00241F40, name, {title_global<uint32_t>(0x0095F6AC), out, index});
    const uint32_t model = title_global<uint32_t>(out);
    if (model == 0) return 0;
    at<uint32_t>(ent, 0x258) = model;
    const uint32_t part = at<uint32_t>(at<uint32_t>(at<uint32_t>(model, 0x20), 0x2C), 0);
    if (part == 0) return 0;
    const uint32_t info = at<uint32_t>(at<uint32_t>(at<uint32_t>(part, 0x0C), 4), 4);
    const uint32_t obj = at<uint32_t>(info, 4);
    const uint32_t got = CallReg(&X86Context::ecx, obj, at<uint32_t>(at<uint32_t>(obj, 0), 4), {type});
    eax = CallReg(&X86Context::ecx, 0x0098C394, 0x0001B8F0, {got});
    if (uint8_t(eax) == 0) return eax;
    const uint32_t kind = at<uint32_t>(info, 0x1C);
    if (at<uint32_t>(kind, 4) != 0x0F) return eax;
    const uint32_t r = uint32_t(int32_t(Call(0x001EFCC0, {})) >> 2);
    const uint8_t variant = uint8_t(uint8_t(r % (at<uint32_t>(kind, 0x4C) - 1)) + 1);
    const uint32_t actor = CallReg(&X86Context::esi, ent, 0x002BE200, {});
    at<uint8_t>(actor, 0xEE) = variant;
    return actor;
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

// the entity in ecx
DECOMP_FUNC(0024BAD0) {
    ctx.eax = decomp::G_ClientInVehicle(ctx.ecx);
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

// the list in eax (kept)
DECOMP_FUNC(00028040) {
    decomp::G_EntityList_Init(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in ecx
DECOMP_FUNC(0024BB30) {
    ctx.eax = decomp::G_GetPlayerTurret(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the entity in edx
DECOMP_FUNC(0024D320) {
    ctx.eax = decomp::G_ClientFreeHeldEntity(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the player state in esi, the weapon in ecx
DECOMP_FUNC(0024CF70) {
    decomp::Fill_Clip(ctx.esi, ctx.ecx);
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

// the name in edx
DECOMP_FUNC(00292FE0) {
    ctx.eax = decomp::Com_HashKeyNoCase(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the text in eax
DECOMP_FUNC(00249C00) {
    ctx.eax = decomp::G_AddSpawnVarToken(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// dest, the length's address, src, start, count and max on the stack
DECOMP_FUNC(000443E0) {
    using decomp::Arg;
    ctx.eax = decomp::Q_strncpySubLen(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), int32_t(Arg(ctx, 3)), int32_t(Arg(ctx, 4)),
                                      int32_t(Arg(ctx, 5)));
    decomp::ReturnCdecl(ctx);
}

// the format, then its arguments, on the stack
DECOMP_FUNC(002A93D0) {
    ctx.eax = decomp::va(decomp::Arg(ctx, 0), ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

// the sine's address in eax, the cosine's in ecx, the angle on the stack
DECOMP_FUNC(000110F0) {
    decomp::FastSinCos(ctx.eax, ctx.ecx, decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the angles and forward on the stack, right in edi, up in esi
DECOMP_FUNC(002A2AF0) {
    decomp::AnglesToAxis(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.edi, ctx.esi, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}
// the index in eax (-1 for the entity's own), the name in ecx, the entity in edx
DECOMP_FUNC(002D7C60) {
    ctx.eax = decomp::G_SetModel(ctx.edx, ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}
