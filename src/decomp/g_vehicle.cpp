// The server game's vehicles: the vehicle slots (0x0095f694, 0x340 bytes each, g_vehicleSlotCount a word at
// 0x00986000), the vehicle defs (0x00950a28, their count a word at 0x0095e228), the physics vehicles' frame, the
// vehicle turrets and the use callback.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "kernel/memory.h"

namespace decomp {
namespace {

constexpr uint32_t kHandleSlots = 0x0097A968;  // {entity, generation} for each of the 0x540 handle slots
constexpr uint32_t kVehicleCount = 0x00986000;  // a word: the vehicle slots
constexpr uint32_t kVehicles = 0x0095F694;     // a pointer to the vehicle slots
constexpr uint32_t kVehicleDefs = 0x00950A28;  // the vehicle defs' pointers
constexpr uint32_t kVehicleDefCount = 0x0095E228;  // a word
constexpr uint32_t kStricmp = 0x001F1443;      // _stricmp
constexpr uint32_t kRunThink = 0x0024AC50;     // G_RunThink(esi entity)
constexpr uint32_t kEmptyString = 0x0095F4DD;  // ""

// the entity a handle (a value) names, or 0
uint32_t HandleEnt(uint32_t value) {
    const uint32_t slot = value & 0xFFF;
    if (int32_t(slot) >= 0x540) return 0;
    if ((value >> 12) != title_global<uint32_t>(kHandleSlots + 4 + slot * 8)) return 0;
    return title_global<uint32_t>(kHandleSlots + slot * 8);
}

// a word pushed on the guest stack for the life of the scope (the game's push before a call)
class Pushed {
public:
    explicit Pushed(uint32_t value) {
        t_ctx->esp -= 4;
        title_global<uint32_t>(t_ctx->esp) = value;
    }
    ~Pushed() { t_ctx->esp += 4; }
    Pushed(const Pushed&) = delete;
    Pushed& operator=(const Pushed&) = delete;
};

// the game's aligned frame (push ebp; mov ebp, esp; and esp, -16; sub esp, size), built where the game builds it so
// the stack its callees see is the same; Push then adds the registers the game saves below it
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
        ctx.esp = base_ - size;
    }
    ~AlignedFrame() {
        t_ctx->esp = entry_esp_;
        t_ctx->ebp = entry_ebp_;
    }
    AlignedFrame(const AlignedFrame&) = delete;
    AlignedFrame& operator=(const AlignedFrame&) = delete;
    void Push(uint32_t value) {
        t_ctx->esp -= 4;
        title_global<uint32_t>(t_ctx->esp) = value;
    }
    uint32_t base() const { return base_; }

private:
    uint32_t entry_esp_ = 0, entry_ebp_ = 0, base_ = 0;
};

// whether an attacker's weapon (its byte +3 in bg_weaponDefs) is of class 1 or 2 (+0x94: bullets and grenades)
bool PushingWeapon(uint32_t attacker) {
    if (attacker == 0) return false;
    const uint8_t weapon = at<uint8_t>(attacker, 3);
    if (weapon == 0) return false;
    const uint32_t type = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F4D8), uint32_t(weapon) * 4), 0x94);
    return type == 2 || type == 1;
}

// Vehicle_ApplyPush(self, push, 1, 0, 0) with the push {x, y, z, x} 16-byte aligned at base - 0x10, as the pain and
// die callbacks build it
void PushFromDir(uint32_t self, uint32_t dir, uint32_t base) {
    const uint32_t x = at<uint32_t>(dir, 0), y = at<uint32_t>(dir, 4), z = at<uint32_t>(dir, 8);
    title_global<uint32_t>(base - 0x10) = x;
    title_global<uint32_t>(base - 0x0C) = y;
    title_global<uint32_t>(base - 0x08) = z;
    title_global<uint32_t>(base - 0x04) = x;
    Call(0x0025A400, {self, base - 0x10, 0x3F800000, 0, 0});
}


// an xmm register as a movss load (upper lanes zero) leaves it
void SetXmmScalar(uint32_t i, uint32_t bits) {
    X86Xmm& x = t_ctx->xmm[i];
    x.u[0] = bits, x.u[1] = 0, x.u[2] = 0, x.u[3] = 0;
}

// fmod through the game's C library (__CIfmod: x and y on the x87 stack, the result left there), as the game takes it
double CrtFmod(double x, double y) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    x87_push(ctx, y);
    Call(0x0033ACDA, {});
    const double result = X87_ST(0);
    x87_pop(ctx);
    return result;
}

// fmod(a - b, 360) as a float, into (-180, 180] by the game's compares
float AngleWrap360(float a, float b) {
    float v = float(CrtFmod(X87(double(a) - double(b)), title_global<double>(0x0083ED40)));
    if (v > g(0x0083EB60)) v = v - g(0x0083EBCC);
    if (g(0x0083EBD0) > v) v = v + g(0x0083EBCC);
    return v;
}
}  // namespace

// how many vehicle slots are in use (+0x170)
uint32_t Vehicle_CountActive() {
    uint32_t used = 0;
    const uint32_t count = title_global<uint16_t>(kVehicleCount);
    uint32_t vehicle = title_global<uint32_t>(kVehicles);
    for (uint32_t i = 0; i < count; i++, vehicle += 0x340) {
        if (at<uint32_t>(vehicle, 0x170) != 0) used++;
    }
    return used;
}

// the index of the vehicle def named name (_stricmp) in ax, -1 when none (or no name); eax is what the game leaves
// there: its upper half from before (or the last _stricmp)
uint32_t Vehicle_FindDefIndex(uint32_t name, uint32_t eax) {
    if (name == 0 || at<uint8_t>(name, 0) == 0) return eax | 0xFFFF;
    for (int16_t i = 0; i < title_global<int16_t>(kVehicleDefCount); i = int16_t(i + 1)) {
        eax = Call(kStricmp, {name, title_global<uint32_t>(kVehicleDefs + uint32_t(int32_t(i)) * 4)});
        if (eax == 0) return uint16_t(i);
    }
    return eax | 0xFFFF;
}

// frees the vehicle defs (Z_Free) and clears their count
void Vehicle_FreeDefs() {
    for (int32_t i = 0; i < int32_t(title_global<int16_t>(kVehicleDefCount)); i++)
        Call(0x000428D0, {title_global<uint32_t>(kVehicleDefs + uint32_t(i) * 4)});
    title_global<uint16_t>(kVehicleDefCount) = 0;
}

// a new weapon def at index (0x870 bytes, zeroed) in bg_weaponDefs: its index (+0), name hash of 0x0082dfeb (+4) and
// name (+8) "", and each string field (fields of 12 bytes: +4 offset, +8 type 0) set to ""; returns it
uint32_t BG_AllocWeaponDef(uint32_t index, uint32_t fields, int32_t count) {
    uint32_t def = Call(0x00042C10, {0x870});
    if (def != 0) {
        at<uint32_t>(def, 0xAC) = 0;
        at<uint32_t>(def, 0x1B0) = 0;
        at<uint32_t>(def, 0x2B4) = 0;
        at<uint32_t>(def, 0x3B8) = 0;
    }
    for (uint32_t i = 0; i < 0x870; i += 4) at<uint32_t>(def, i) = 0;
    at<uint32_t>(title_global<uint32_t>(0x0095F4D8), index * 4) = def;
    at<uint32_t>(def, 0) = index;
    at<uint32_t>(def, 8) = kEmptyString;
    at<uint32_t>(def, 4) = CallReg(&X86Context::edx, 0x0082DFEB, 0x00292FE0, {});
    for (int32_t i = 0; i < count; i++) {
        const uint32_t field = fields + uint32_t(i) * 12;
        if (at<uint32_t>(field, 8) == 0) at<uint32_t>(def, at<uint32_t>(field, 4)) = kEmptyString;
    }
    return def;
}

// each physics vehicle (list 0x008feb70, count 0x008feb9c): its pose (16 words at +0x170) copied to its entity
// (+0x154 -> +0x160), then the entity's physics frame (0x002ddf80, eax entity)
void Vehicle_PhysicsPreFrame() {
    const uint32_t count = title_global<uint32_t>(0x008FEB9C);
    for (uint32_t i = 0; i < count; i++) {
        const uint32_t record = title_global<uint32_t>(0x008FEB70 + i * 4);
        const uint32_t ent = at<uint32_t>(record, 0x154);
        for (uint32_t j = 0; j < 0x40; j += 4) at<uint32_t>(ent, 0x160 + j) = at<uint32_t>(record, 0x170 + j);
        CallReg(&X86Context::eax, at<uint32_t>(record, 0x154), 0x002DDF80, {});
    }
}

// whether the player can use the turret: its def (+0x24c) allows it (flag 0x10 of byte +3), it is no vehicle
// (+0x297 0), it has a use target (+0x29c), the player is in its arc (0x00254bd0, esi turret, edi player) and the
// player's client is free (+0x3c 0) with +0x60 set
bool Turret_IsUsableBy(uint32_t player, uint32_t turret) {
    const uint32_t info = at<uint32_t>(turret, 0x24C);
    if (!(at<uint8_t>(info, 3) & 0x10)) return false;
    if (at<uint8_t>(turret, 0x297) != 0) return false;
    if (info == 0) return false;
    const uint32_t target = at<uint32_t>(turret, 0x29C);
    if (target == 0) return false;
    if (CallRegs(0x00254BD0, {{&X86Context::esi, turret}, {&X86Context::edi, player}, {&X86Context::eax, target}}, {}) == 0)
        return false;
    const uint32_t client = at<uint32_t>(player, 0x23C);
    if (at<uint32_t>(client, 0x3C) != 0) return false;
    return at<uint32_t>(client, 0x60) != 0;
}

// a vehicle used by other: a client in a vehicle (+0xc0 flag 0x100000) gets out (0x00260480), else in (0x0025bb60);
// both called on the game's stack (edi pushed)
void Vehicle_Use(uint32_t self, uint32_t other) {
    const uint32_t client = at<uint32_t>(other, 0x23C);
    if (client == 0) return;
    Pushed saved(t_ctx->edi);
    if (at<uint32_t>(client, 0xC0) & 0x100000)
        CallRegs(0x00260480, {{&X86Context::eax, client}, {&X86Context::edi, other}}, {});
    else
        CallRegs(0x0025BB60, {{&X86Context::eax, self}, {&X86Context::edi, other}}, {});
}

// a turret entity's use this frame: while its user (+0x1a0) is on a turret (+0x297 1) with health (+0x350), the
// turret's frame through 0x00271b60 (ebx the turret, the user its argument); returns false when the game goes on to
// G_ClientStopUsingTurret (0x0025b3f0, a jump, the turret in eax) instead
bool Player_UpdateTurretUse(uint32_t turret) {
    const uint32_t user = HandleEnt(at<uint32_t>(turret, 0x1A0));
    if (at<uint8_t>(user, 0x297) == 1 && at<int32_t>(user, 0x350) > 0) {
        Pushed ebx(t_ctx->ebx);
        Pushed esi(t_ctx->esi);
        CallRegs(0x00271B60, {{&X86Context::ebx, turret}, {&X86Context::eax, turret}, {&X86Context::esi, user}}, {user});
        return true;
    }
    return false;
}

// runs the think of every vehicle slot's entity (+0x170 handle) that is a vehicle (+0x297 2), with 0x0095f684 set
// meanwhile; G_RunThink gets the caller's ebx pushed as its stack word, as in the game
void G_RunPlayerVehicleThinks() {
    title_global<uint32_t>(0x0095F684) = 1;
    if (title_global<uint16_t>(kVehicleCount) == 0) {
        title_global<uint32_t>(0x0095F684) = 0;
        return;
    }
    for (int32_t i = 0; i < int32_t(title_global<uint16_t>(kVehicleCount)); i++) {
        const uint32_t handle = at<uint32_t>(title_global<uint32_t>(kVehicles), uint32_t(i) * 0x340 + 0x170);
        if (handle == 0) continue;
        const uint32_t ent = HandleEnt(handle);
        if (at<uint8_t>(ent, 0x297) != 2) continue;
        CallReg(&X86Context::esi, ent, kRunThink, {t_ctx->ebx});
    }
    title_global<uint32_t>(0x0095F684) = 0;
}

// a push on a vehicle entity (+0x248): the push against its forward and right axes (from its angles +0xe0) into
// +0x1e8 / +0x1ec (normalised unless 0), +0x1f0 = 1, +0x1f4 = 0, then scaled by its def's +0x54 / +0x58 and by
// scale (kept from 0 to 1, in its argument slot, slot); +0x1f8 = the entity's +0x2fc * a3, +0x1fc = a4
void Vehicle_ApplyPush(uint32_t ent, uint32_t dir, float scale, float a3, uint32_t a4, uint32_t slot) {
    const uint32_t v = at<uint32_t>(ent, 0x248);
    if (v == 0) return;
    const uint32_t def = title_global<uint32_t>(kVehicleDefs + uint32_t(int32_t(at<int16_t>(v, 0x178))) * 4);
    if (0.0f > scale) {
        scale = 0.0f;
        title_global<float>(slot) = scale;
    } else if (scale > g(0x0083EB20)) {
        scale = g(0x0083EB20);
        title_global<float>(slot) = scale;
    }
    GuestArray<float, 9> axes({});  // forward, right, up
    const uint32_t forward = axes.addr(), right = axes.addr() + 12;
    CallRegs(0x002A2AF0, {{&X86Context::edi, right}, {&X86Context::esi, axes.addr() + 24}}, {v + 0xE0, forward});
    const float dx = at<float>(dir, 0), dy = at<float>(dir, 4), dz = at<float>(dir, 8);
    float f = dz * g(forward + 8);
    const float fy = dy * g(forward + 4);
    f = f + fy;
    const float fx = dx * g(forward);
    f = f + fx;
    at<float>(v, 0x1E8) = f;
    const float rz = dz * (0.0f - g(right + 8));
    const float ry = dy * (0.0f - g(right + 4));
    const float rx = dx * (0.0f - g(right));
    float r = rz + ry;
    r = r + rx;
    at<float>(v, 0x1EC) = 0.0f - r;
    at<float>(v, 0x1F0) = g(0x0083EB20);
    at<float>(v, 0x1F4) = 0.0f;
    const float a = at<float>(v, 0x1E8), b = at<float>(v, 0x1EC);
    const float aa = a * a;
    const float bb = b * b;
    const float sum = aa + bb;
    X86Context& ctx = *t_ctx;
    x87_push(ctx, double(sum));
    Call(0x0033ACF4, {});
    const float length = float(X87_ST(0));
    x87_pop(ctx);
    if (!(double(length) == double(g(0x0083EAFC)))) {
        const float inverse = g(0x0083EB20) / length;
        at<float>(v, 0x1E8) = at<float>(v, 0x1E8) * inverse;
        at<float>(v, 0x1EC) = inverse * at<float>(v, 0x1EC);
    }
    float push = at<float>(def, 0x54) * at<float>(v, 0x1E8);
    at<float>(v, 0x1E8) = push * scale;
    push = at<float>(def, 0x58) * at<float>(v, 0x1EC);
    at<float>(v, 0x1EC) = push * scale;
    at<float>(v, 0x1F8) = at<float>(ent, 0x2FC) * a3;
    at<uint32_t>(v, 0x1FC) = a4;
}

// a vehicle's pain: bullets and grenades push it along the damage direction (arg 5)
void Vehicle_Pain(uint32_t self, uint32_t attacker, uint32_t dir) {
    AlignedFrame frame(0x10);
    if (!PushingWeapon(attacker)) return;
    PushFromDir(self, dir, frame.base());
}

// a vehicle's death: its +0x200 cleared, its effects stopped, its driver (+0x1a0) put out (0x00260480, edi the
// driver, esi the vehicle), and bullets and grenades push the wreck along the damage direction (arg 7)
void Vehicle_Die(uint32_t self, uint32_t attacker, uint32_t dir) {
    AlignedFrame frame(0x18);
    frame.Push(t_ctx->esi);
    at<uint32_t>(at<uint32_t>(self, 0x248), 0x200) = 0;
    frame.Push(t_ctx->edi);
    CallReg(&X86Context::eax, self, 0x002511C0, {});
    const uint32_t driver = at<uint32_t>(self, 0x1A0);
    if (driver != 0)
        CallRegs(0x00260480, {{&X86Context::eax, driver & 0xFFF}, {&X86Context::edi, HandleEnt(driver)}, {&X86Context::esi, self}}, {});
    if (!PushingWeapon(attacker)) return;
    PushFromDir(self, dir, frame.base());
}

// each vehicle's collision brush model: the script_vehicle_collmap named by its def (+0x258 -> +0x48) gives the
// entity its model (+6), it is linked (0x002d87a0) and its contents set (0x800000, 0xa00000 with spawnflag 1)
void Vehicle_InitBrushModels() {
    if (title_global<uint16_t>(kVehicleCount) == 0) return;
    Pushed edi(t_ctx->edi);
    Pushed esi(t_ctx->esi);
    int16_t i = 0;
    do {
        const uint32_t handle = at<uint32_t>(title_global<uint32_t>(kVehicles), uint32_t(int32_t(i)) * 0x340 + 0x170);
        if (handle != 0) {
            const uint32_t ent = Call(0x0024C330, {handle});
            Pushed arg(handle);
            const uint32_t collmap = Call(0x0024C2C0, {at<uint32_t>(at<uint32_t>(ent, 0x258), 0x48)});
            if (collmap != 0 && at<uint16_t>(collmap, 6) != 0) {
                at<uint16_t>(ent, 6) = at<uint16_t>(collmap, 6);
                CallReg(&X86Context::eax, ent, 0x002D87A0, {});
                at<uint32_t>(ent, 0x134) = 0x800000;
                if (at<uint8_t>(ent, 0x2A0) & 1) at<uint32_t>(ent, 0x134) = 0xA00000;
            }
        }
        i = int16_t(i + 1);
    } while (int32_t(i) < int32_t(title_global<uint16_t>(kVehicleCount)));
}

// the turret's user (+0x1a0) stops using it: a client through 0x0025b3f0 (eax the turret), an actor (+0x240)
// through 0x00205ef0 (esi the actor); then the turret is free (+0x297 0, its info byte and pointer +0x24c cleared)
void G_ReleaseTurretUser(uint32_t turret) {
    const uint32_t user = HandleEnt(at<uint32_t>(turret, 0x1A0));
    if (user != 0) {
        if (at<uint32_t>(user, 0x23C) != 0) {
            CallReg(&X86Context::eax, turret, 0x0025B3F0, {});
        } else if (at<uint32_t>(user, 0x240) != 0) {
            Pushed esi(t_ctx->esi);
            CallReg(&X86Context::esi, at<uint32_t>(user, 0x240), 0x00205EF0, {});
        }
    }
    const uint32_t info = at<uint32_t>(turret, 0x24C);
    at<uint8_t>(turret, 0x297) = 0;
    at<uint8_t>(info, 0) = 0;
    at<uint32_t>(turret, 0x24C) = 0;
}

// a vehicle's turret this frame: with a turret (+0x1a4), its trigger (+0x2fc) is the player driver's attack button
// (client +0x528 bit 1, off while +0x2c has 0x4000; off without a driver); the fire delay (+0x184) counts down by
// msec and at 0 fires (0x00270560) while triggered and not overheated (+0x19c)
void Vehicle_UpdateTurret(uint32_t ent, int32_t msec) {
    Pushed ebp(t_ctx->ebp);
    Pushed esi(t_ctx->esi);
    const uint32_t v = at<uint32_t>(ent, 0x248);
    if (at<uint32_t>(v, 0x1A4) == 0) return;
    const uint32_t handle = at<uint32_t>(ent, 0x1A0);
    if (handle == 0) {
        at<uint32_t>(v, 0x2FC) = 0;
    } else if (HandleEnt(handle) == at<uint32_t>(title_global<uint32_t>(0x0095F534), 4)) {
        const uint32_t driver = CallReg(&X86Context::eax, ent + 0x1A0, 0x00013860, {});
        at<uint32_t>(v, 0x2FC) = at<uint8_t>(at<uint32_t>(driver, 0x23C), 0x528) & 2;
        if (at<uint32_t>(at<uint32_t>(driver, 0x23C), 0x2C) & 0x4000) at<uint32_t>(v, 0x2FC) = 0;
    }
    const int32_t delay = Wrap(at<uint32_t>(v, 0x184) - uint32_t(msec));
    at<int32_t>(v, 0x184) = delay;
    if (delay > 0) return;
    at<uint32_t>(v, 0x184) = 0;
    if (at<uint32_t>(v, 0x2FC) == 0 || at<uint8_t>(v, 0x19C) != 0) return;
    Call(0x00270560, {ent});
}

// a vehicle's bone controller: the body's pitch and roll (+0x280, +0x288) on tag +0x2bc, the turret's yaw (+0x294)
// on tag +0x2c0 and pitch (+0x290) on tag +0x2c4 (DObj_SetControlTagAngles 0x002de420; tags below 0 skipped), the
// angles in the game's own stack places
void Vehicle_Controller(uint32_t self) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp -= 0x18;
    const uint32_t body = ctx.esp, turret = ctx.esp + 0x0C;
    ctx.esp -= 8;
    title_global<uint32_t>(ctx.esp + 4) = ctx.esi;
    title_global<uint32_t>(ctx.esp) = ctx.edi;
    const uint32_t v = at<uint32_t>(self, 0x248);
    title_global<float>(body) = at<float>(v, 0x280);
    title_global<float>(body + 4) = 0.0f;
    title_global<float>(body + 8) = at<float>(v, 0x288);
    const int32_t body_tag = at<int32_t>(v, 0x2BC);
    if (body_tag >= 0) Call(0x002DE420, {self, 0x0082EEC0, body, uint32_t(body_tag), 0});
    title_global<float>(body + 4) = at<float>(v, 0x294);
    title_global<float>(body) = 0.0f;
    title_global<float>(body + 8) = 0.0f;
    title_global<float>(turret) = at<float>(v, 0x290);
    title_global<float>(turret + 4) = 0.0f;
    title_global<float>(turret + 8) = 0.0f;
    const int32_t yaw_tag = at<int32_t>(v, 0x2C0);
    if (yaw_tag >= 0) Call(0x002DE420, {self, 0x0082EEC0, body, uint32_t(yaw_tag), 0});
    const int32_t pitch_tag = at<int32_t>(v, 0x2C4);
    if (pitch_tag >= 0) Call(0x002DE420, {self, 0x0082EEC0, turret, uint32_t(pitch_tag), 0});
    ctx.esp = entry;
}

// gives the player state the weapon and its alternates (+0x718 chain, until one it has): each registered
// (G_RegisterWeapon, precache), its bit set in +0x3f0 and the weapon's own bit cleared in +0x400, the weapon into a
// free slot by its slot type (the game's jump table); false when it has it or it is a turret or class 9
bool BG_GivePlayerWeapon(uint32_t ps, uint32_t weapon) {
    const uint32_t bit = 1u << (weapon & 31);
    const uint32_t word = uint32_t(int32_t(weapon) >> 5) * 4;
    if (at<uint32_t>(ps, 0x3F0 + word) & bit) return false;
    const uint32_t def = at<uint32_t>(title_global<uint32_t>(0x0095F4D8), weapon * 4);
    const uint32_t cls = at<uint32_t>(def, 0x98);
    if (cls == 7 || cls == 9) return false;
    CallReg(&X86Context::ecx, weapon, 0x0024ACC0, {1});
    at<uint32_t>(ps, 0x3F0 + word) |= bit;
    at<uint32_t>(ps, 0x400 + word) &= ~bit;
    const uint32_t type = at<uint32_t>(def, 0x9C);
    if (type - 1 <= 5) {
        if (title_global<uint32_t>(0x002B57D0 + (type - 1) * 4) == 0x002B571C) {
            if (at<uint8_t>(ps, 0x3F9) == 0) at<uint8_t>(ps, 0x3F9) = uint8_t(weapon);
            else if (at<uint8_t>(ps, 0x3FA) == 0) at<uint8_t>(ps, 0x3FA) = uint8_t(weapon);
        } else if (at<uint8_t>(ps, 0x3F8 + type) == 0) {
            at<uint8_t>(ps, 0x3F8 + type) = uint8_t(weapon);
        }
    }
    for (uint32_t alt = at<uint32_t>(def, 0x718); alt != 0;) {
        const uint32_t alt_bit = 1u << (alt & 31);
        const uint32_t alt_word = uint32_t(int32_t(alt) >> 5) * 4;
        if (at<uint32_t>(ps, 0x3F0 + alt_word) & alt_bit) break;
        CallReg(&X86Context::ecx, alt, 0x0024ACC0, {1});
        at<uint32_t>(ps, 0x3F0 + alt_word) |= alt_bit;
        at<uint32_t>(ps, 0x400 + word) &= ~bit;
        alt = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F4D8), alt * 4), 0x718);
    }
    return true;
}

// a used turret's frame (0x0026ce50, then 0x00258a70 for the user): the user's client +0x464 = 1, the refire timer
// (word +4 of the turret info +0x24c) counts down by the frame time (0x008dda9c); when it runs out with the attack
// button held (client +0x594 bit 0) and the turret not overheated (info +0x7c), the heat (+0x78) and 0x0095f648
// grow by the weapon's fire time (+0x5dc) times +0x84c, the timer restarts and the turret fires (0x002712a0); eax and
// xmm0 lane 0 as the game leaves them
uint32_t Turret_UpdateFire(uint32_t turret, uint32_t user) {
    X86Context& ctx = *t_ctx;
    const uint32_t info = at<uint32_t>(turret, 0x24C);
    CallEax(0x0026CE50, turret, {user});
    CallRegs(0x00258A70, {{&X86Context::eax, user}, {&X86Context::esi, turret}}, {});
    const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(0x0095F4D8) + uint32_t(at<uint8_t>(turret, 3)) * 4);
    at<uint32_t>(at<uint32_t>(user, 0x23C), 0x464) = 1;
    at<uint16_t>(info, 4) = uint16_t(at<uint16_t>(info, 4) - title_global<uint16_t>(0x008DDA9C));
    if (at<int16_t>(info, 4) > 0) return def;
    at<uint16_t>(info, 4) = 0;
    const uint32_t client = at<uint32_t>(user, 0x23C);
    if (!(at<uint8_t>(client, 0x594) & 1)) return def;
    if (at<uint8_t>(info, 0x7C) != 0) return def;
    float heat = float(at<int32_t>(def, 0x5DC));
    heat = heat * at<float>(def, 0x84C);
    heat = heat * g(0x0083EB4C);
    heat = heat + at<float>(info, 0x78);
    at<float>(info, 0x78) = heat;
    float total = float(at<int32_t>(def, 0x5DC));
    total = total * at<float>(def, 0x84C);
    total = total * g(0x0083EB88);
    total = total + title_global<float>(0x0095F648);
    title_global<float>(0x0095F648) = total;
    ctx.xmm[0].f[0] = total;
    const uint16_t time = at<uint16_t>(def, 0x5DC);
    at<uint16_t>(info, 4) = time;
    return CallRegs(0x002712A0, {{&X86Context::eax, turret}, {&X86Context::ecx, client & ~0xFFu},
                                 {&X86Context::edx, time}, {&X86Context::esi, user}, {&X86Context::edi, info},
                                 {&X86Context::ebp, user}}, {});
}

// the used turret follows its user's view: each of pitch and yaw (the client's +0x9c against the turret's +0x150)
// is kept within the turret info's limits (+0x2c min, +0x34 max) and turns from the turret's angles (+0x90) by at
// most the frame's turn (0x008ddaa0 times 0x0083ed04); the client +0x464 = 1, +0x468 = the turret's number; flag
// 0x800 of the info's +2 moves to the entity's +0x10 bit 8; when held back the user's view is set back
// (0x0024ebf0); then 0x00288df0; eax as the game leaves it
uint32_t Turret_TrackUserView(uint32_t turret, uint32_t user) {
    const uint32_t info = at<uint32_t>(turret, 0x24C);
    at<uint32_t>(at<uint32_t>(user, 0x23C), 0x464) = 1;
    at<uint32_t>(at<uint32_t>(user, 0x23C), 0x468) = at<uint32_t>(turret, 0x224);
    float rate = g(0x008DDAA0);
    rate = rate * g(0x0083ED04);
    const uint32_t client = at<uint32_t>(user, 0x23C);
    bool held = false;
    float angles[2];
    for (uint32_t i = 0; i < 2; i++) {
        float a = AngleWrap360(at<float>(client, 0x9C + i * 4), at<float>(turret, 0x150 + i * 4));
        angles[i] = a;
        const float max = at<float>(info, 0x34 + i * 4), min = at<float>(info, 0x2C + i * 4);
        if (a > max) {
            angles[i] = max;
            held = true;
        } else if (min > a) {
            angles[i] = min;
            held = true;
        }
        const float current = at<float>(turret, 0x90 + i * 4);
        const float d = AngleWrap360(angles[i], current);
        const float size = std::bit_cast<float>(Bits(d) & 0x7FFFFFFFu);
        if (size > rate) {
            held = true;
            angles[i] = d > 0.0f ? rate + current : current - rate;
        }
    }
    at<float>(turret, 0x90) = angles[0];
    at<float>(turret, 0x94) = angles[1];
    at<float>(turret, 0x98) = 0.0f;
    SetXmmScalar(0, Bits(angles[0]));
    SetXmmScalar(1, Bits(angles[1]));
    SetXmmScalar(2, 0);
    uint32_t eax = at<uint16_t>(info, 2);
    if (eax & 0x800) {
        eax &= 0xF7FF;
        at<uint16_t>(info, 2) = uint16_t(eax);
        at<uint32_t>(turret, 0x10) ^= 8;
    }
    if (held) {
        const float pitch = at<float>(turret, 0x150) + angles[0];
        const float yaw = at<float>(turret, 0x154) + angles[1];
        GuestArray<float, 3> view({pitch, yaw, 0.0f});
        SetXmmScalar(0, Bits(yaw));
        SetXmmScalar(3, Bits(pitch));
        eax = CallRegs(0x0024EBF0, {{&X86Context::eax, view.addr()}, {&X86Context::edx, user}, {&X86Context::ecx, info},
                                    {&X86Context::edi, turret}}, {});
    }
    return CallRegs(0x00288DF0, {{&X86Context::eax, eax}, {&X86Context::edx, 1}, {&X86Context::ecx, info},
                                 {&X86Context::edi, turret}}, {});
}

// Vehicle_ApproachProportional: the value in xmm0 moved toward the goal in xmm3 by the difference times the
// frame time (stack 1, ms, times 0.001) times the rate (stack 0); xmm0 left alone when the difference is within
// 0.001 or the step is the longer. The step is left in the frame time's slot, the difference in ecx (the game's
// pop of its scratch slot), xmm1 and xmm2 as the game leaves them
void Vehicle_ApproachProportional(X86Context& c) {
    const uint32_t sp = c.esp;
    X86Xmm x1 = c.xmm[1];
    x1.f[0] = float(Wrap(at<uint32_t>(sp, 8)));
    x1.f[0] = x1.f[0] * g(0x0083EB4C);
    X86Xmm x2 = c.xmm[0];
    x2.f[0] = x2.f[0] - c.xmm[3].f[0];
    const float diff = x2.f[0];
    at<float>(sp - 4, 0) = diff;
    x1.f[0] = x1.f[0] * diff;
    x1.f[0] = x1.f[0] * at<float>(sp, 4);
    at<float>(sp, 8) = x1.f[0];
    c.xmm[1] = x1;
    c.xmm[2] = x2;
    c.ecx = Bits(diff);
    const double away = std::fabs(double(diff));
    if (!(away > double(g(0x0083EB88)))) return;
    if (std::fabs(double(x1.f[0])) > away) return;
    c.xmm[0] = x1;
    c.xmm[0].f[0] = x1.f[0] + c.xmm[3].f[0];
}

// Vehicle_ApproachAtRate: the value in xmm0 moved toward the goal in xmm3 by the rate (stack 0) times the frame
// time (0x008ddaa0); xmm0 left alone when the difference is within 0.001 or the step is the longer. xmm1 and xmm2
// as the game leaves them
void Vehicle_ApproachAtRate(X86Context& c) {
    const uint32_t sp = c.esp;
    X86Xmm x2{};
    X86Xmm x1 = c.xmm[0];
    x1.f[0] = x1.f[0] - c.xmm[3].f[0];
    const float diff = x1.f[0];
    at<float>(sp - 4, 0) = diff;
    if (diff > 0.0f) {
        x2.f[0] = g(0x008DDAA0);
        x2.f[0] = x2.f[0] * ArgF(c, 0);
    } else {
        x1 = X86Xmm{};
        x1.f[0] = g(0x008DDAA0);
        x1.f[0] = x1.f[0] * ArgF(c, 0);
        x2.f[0] = x2.f[0] - x1.f[0];
    }
    at<float>(sp - 8, 0) = x2.f[0];
    c.xmm[1] = x1;
    c.xmm[2] = x2;
    const double away = std::fabs(double(diff));
    if (!(away > double(g(0x0083EB88)))) return;
    if (std::fabs(double(x2.f[0])) > away) return;
    c.xmm[0] = x2;
    c.xmm[0].f[0] = x2.f[0] + c.xmm[3].f[0];
}

// Vehicle_GetBodyRock: with a rock amplitude (+0x1f0 of the vehicle record at +0x248) above 0, sin(phase +0x1f4
// in degrees) times the amplitude squared, times the direction (+0x1e8, +0x1ec), added to x and z of the angles in
// ecx (on the x87). eax is the record, xmm0 its amplitude
void Vehicle_GetBodyRock(X86Context& c) {
    const uint32_t rec = at<uint32_t>(c.eax, 0x248);
    c.eax = rec;
    const float amp = at<float>(rec, 0x1F0);
    SetXmmScalar(0, Bits(amp));
    if (!(amp > g(0x0083EAFC))) return;
    double s = X87(double(at<float>(rec, 0x1F4)) * double(g(0x0083ED00)));
    s = X87(s * double(g(0x0083ECFC)));
    s = std::sin(s);
    c.fsw &= ~0x400;
    s = X87(s * double(at<float>(rec, 0x1F0)));
    s = X87(s * double(at<float>(rec, 0x1F0)));
    const uint32_t out = c.ecx;
    double x = X87(s * double(at<float>(rec, 0x1E8)));
    x = X87(x + double(at<float>(out, 0)));
    at<float>(out, 0) = float(x);
    double z = X87(s * double(at<float>(rec, 0x1EC)));
    z = X87(z + double(at<float>(out, 8)));
    at<float>(out, 8) = float(z);
}

// Vehicle_HasDefType1: 1 when the entity is a vehicle (+0x248) whose def is of type 1; ecx the def's index and edx
// the def as the game leaves them
uint32_t Vehicle_HasDefType1(uint32_t ent) {
    X86Context& c = *t_ctx;
    const uint32_t rec = at<uint32_t>(ent, 0x248);
    if (!rec) return 0;
    c.ecx = uint32_t(int32_t(at<int16_t>(rec, 0x178)));
    c.edx = title_global<uint32_t>(kVehicleDefs + c.ecx * 4);
    return at<uint16_t>(c.edx, 0x20) == 1 ? 1 : 0;
}

// G_EntityWeaponRecordFlag: for an entity of type 2, 1 when its weapon record (+0x3b0, one of the 0x34-byte records
// from 0x0096bd10) has +0x24 equal to 1; the index found by the game's division by 0x34. ecx and edx as it leaves them
uint32_t G_EntityWeaponRecordFlag(uint32_t ent) {
    X86Context& c = *t_ctx;
    if (at<uint8_t>(ent, 0) != 2) return 0;
    const int32_t offset = Wrap(at<uint32_t>(ent, 0x3B0) - 0x0096BD10);
    const int32_t high = int32_t(uint64_t(int64_t(offset) * 0x4EC4EC4F) >> 32) >> 4;
    const uint32_t index = uint32_t(high) + (uint32_t(high) >> 31);
    c.ecx = index * 0x34;
    c.edx = title_global<uint32_t>(c.ecx + 0x0096BD34);
    return c.edx == 1 ? 1 : 0;
}

// G_CheckOtherClientField100: 1 when ent (+0x29c set) is not other, both are clients (+0x23c) and ent's client has
// +0x100 above 0; ecx and edx as the game leaves them
uint32_t G_CheckOtherClientField100(uint32_t ent, uint32_t other) {
    X86Context& c = *t_ctx;
    c.edx = at<uint32_t>(ent, 0x29C);
    if (!c.edx || ent == other) return 0;
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    if (!client) return 0;
    c.edx = at<uint32_t>(other, 0x23C);
    if (!c.edx) return 0;
    c.edx = at<uint32_t>(client, 0x100);
    c.ecx = int32_t(c.edx) > 0 ? 1 : 0;
    return c.ecx;
}

// Vehicle_TakesDamageFromMod: whether a vehicle takes damage from a means of death (1..0x1b, through the game's
// byte table at 0x0024868c into its jump table at 0x00248678): 1 for a mod outside them, 0 for those the table says,
// else 1 when the def's word +0x30, +0x34 or +0x38 is 0. ecx the def and edx as the game leaves them
uint32_t Vehicle_TakesDamageFromMod(uint32_t ent, uint32_t mod) {
    X86Context& c = *t_ctx;
    const uint32_t rec = at<uint32_t>(ent, 0x248);
    c.edx = uint32_t(int32_t(at<int16_t>(rec, 0x178)));
    c.ecx = title_global<uint32_t>(kVehicleDefs + c.edx * 4);
    const uint32_t i = mod - 1;
    if (i > 0x1A) return 1;
    const uint32_t target = title_global<uint32_t>(0x00248678 + uint32_t(title_global<uint8_t>(0x0024868C + i)) * 4);
    switch (target) {
    case 0x0024864C: c.edx = at<uint32_t>(c.ecx, 0x30); return c.edx == 0;
    case 0x00248657: c.edx = at<uint32_t>(c.ecx, 0x34); return c.edx == 0;
    case 0x00248662: c.edx = at<uint32_t>(c.ecx, 0x38); return c.edx == 0;
    case 0x0024866D: return 0;
    default: return 1;
    }
}

// VehPath_GetFlagBlend: how much of a path node's flag (0x30000000 of +0x3c) applies along the segment at edi (its
// node a short at +0, the fraction at +4) to the next node (the low 14 bits of +0x3c, signed): with no next node
// (bit 13) 1 when the node has the flag, else 0; 1 when both have it, the fraction when only the next has it (the
// node's two flag bits 0), 1 - fraction when only the node has it, else 0. In xmm0; eax, ecx, edx as the game leaves
void VehPath_GetFlagBlend(uint32_t seg) {
    X86Context& c = *t_ctx;
    constexpr uint32_t kNodes = 0x0095C228;
    const uint32_t node = title_global<uint32_t>(kNodes + uint32_t(int32_t(at<int16_t>(seg, 0))) * 4);
    c.eax = node;
    c.edx = at<uint32_t>(node, 0x3C);
    c.ecx = c.edx << 18;
    float result = 0.0f;
    uint32_t copied = 0;
    bool copy = false;
    if (int32_t(c.ecx) < 0) {
        if (c.edx & 0x30000000) result = g(0x0083EB20);
    } else {
        c.eax = at<uint32_t>(node, 0x3C);
        const int32_t next = int32_t(c.eax << 18) >> 18;
        c.ecx = title_global<uint32_t>(kNodes + uint32_t(next) * 4);
        const bool next_flag = (at<uint32_t>(c.ecx, 0x3C) & 0x30000000) != 0;
        if ((c.eax & 0x30000000) && next_flag) {
            result = g(0x0083EB20);
        } else {
            c.eax = uint32_t(int32_t(c.edx << 2) >> 30);
            if (c.eax == 0) {
                if (next_flag) copied = at<uint32_t>(seg, 4), copy = true;
            } else if (!next_flag) {
                result = g(0x0083EB20) - at<float>(seg, 4);
            }
        }
    }
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = result;
    if (copy) c.xmm[0].u[0] = copied;
}

// Player_GetViewOrigin: a player's eye position into out (edi): the origin (+0x140) raised by the client's view
// height (+0xac), moved by the lean (0x002d9cc0: the client's lean +0x4c in xmm1, its yaw +0xa0, 16 and 20 on the
// stack, the point at esi), then the client's view offset (+0x5c8). eax, ecx, edx end as the client
void Player_GetViewOrigin(uint32_t ent, uint32_t out) {
    X86Context& c = *t_ctx;
    at<uint32_t>(out, 0) = at<uint32_t>(ent, 0x140);
    at<uint32_t>(out, 4) = at<uint32_t>(ent, 0x144);
    at<uint32_t>(out, 8) = at<uint32_t>(ent, 0x148);
    uint32_t client = at<uint32_t>(ent, 0x23C);
    at<float>(out, 8) = at<float>(client, 0xAC) + at<float>(out, 8);
    // the point in the game's locals (below its sub esp, 0x0c), the call made at its esp (ebx and esi pushed)
    const uint32_t e = c.esp;
    const uint32_t v = e - 0xC;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(v, i) = at<uint32_t>(out, i);
    c.xmm[0] = X86Xmm{};
    c.xmm[0].u[0] = at<uint32_t>(out, 8);
    c.xmm[1] = X86Xmm{};
    c.xmm[1].u[0] = at<uint32_t>(client, 0x4C);
    at<uint32_t>(e - 0x10, 0) = c.ebx;
    at<uint32_t>(e - 0x14, 0) = c.esi;
    c.esp = e - 0x14;
    CallReg(&X86Context::esi, v, 0x002D9CC0, {at<uint32_t>(client, 0xA0), 0x41800000, 0x41A00000});
    c.esp = e;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(out, i) = at<uint32_t>(v, i);
    client = at<uint32_t>(ent, 0x23C);
    at<float>(out, 0) = at<float>(client, 0x5C8) + at<float>(out, 0);
    client = at<uint32_t>(ent, 0x23C);
    at<float>(out, 4) = at<float>(client, 0x5CC) + at<float>(out, 4);
    client = at<uint32_t>(ent, 0x23C);
    const float z = at<float>(client, 0x5D0) + at<float>(out, 8);
    c.xmm[0] = X86Xmm{};
    c.xmm[0].f[0] = z;
    at<float>(out, 8) = z;
    c.eax = c.ecx = c.edx = client;
}

// Player_GetViewOriginAndAxis: a player's view (out: the axis from the client's view angles +0x5c0, +0x5c4 and
// +0xa4 through AnglesToAxis 0x002a2af0, then the eye position from Player_GetViewOrigin at +0x24); the game's
// aligned frame keeps the angles where the eye position then goes. xmm0 the position's z, eax, ecx, edx the client
void Player_GetViewOriginAndAxis(uint32_t ent, uint32_t out) {
    X86Context& c = *t_ctx;
    AlignedFrame frame(0x14);
    const uint32_t a = frame.base();
    const uint32_t client = at<uint32_t>(ent, 0x23C);
    at<uint32_t>(a - 0x8, 0) = at<uint32_t>(client, 0xA4);
    at<uint32_t>(a - 0x10, 0) = at<uint32_t>(client, 0x5C0);
    at<uint32_t>(a - 0xC, 0) = at<uint32_t>(client, 0x5C4);
    at<uint32_t>(a - 0x18, 0) = c.ebx;
    at<uint32_t>(a - 0x1C, 0) = c.esi;
    at<uint32_t>(a - 0x20, 0) = c.edi;
    c.esp = a - 0x20;
    c.xmm[0] = X86Xmm{};
    c.xmm[0].u[0] = at<uint32_t>(client, 0x5C4);
    CallRegs(0x002A2AF0, {{&X86Context::eax, client}, {&X86Context::esi, out + 0x18}, {&X86Context::edi, out + 0xC},
                          {&X86Context::ecx, a - 0x10}}, {a - 0x10, out});
    CallRegs(0x00259090, {{&X86Context::esi, out + 0x18}, {&X86Context::edi, a - 0x10}}, {ent});
    at<uint32_t>(out, 0x24) = at<uint32_t>(a - 0x10, 0);
    at<uint32_t>(out, 0x28) = at<uint32_t>(a - 0xC, 0);
    at<uint32_t>(out, 0x2C) = at<uint32_t>(a - 0x8, 0);
    c.xmm[0] = X86Xmm{};
    c.xmm[0].u[0] = at<uint32_t>(a - 0x8, 0);
    c.eax = c.ecx = c.edx = at<uint32_t>(ent, 0x23C);
}

// G_DObjGetWorldTagMatrix: a bone's world matrix into out: the skeleton brought up to date (0x002d7210, edi the
// entity), the entity's axis from its angles (+0x150; forward, then the right negated, then up) and its origin
// (+0x140) as a matrix in the game's locals, times the bone's matrix (64 bytes a bone from +0x30 of the skeleton,
// past the dobj's root bones) through 0x00295060 (eax the local matrix, ecx the bone's, edx out). eax as it returns
uint32_t G_DObjGetWorldTagMatrix(uint32_t ent, uint32_t bone, uint32_t out) {
    X86Context& c = *t_ctx;
    const uint32_t e = c.esp;
    // sub esp, 0x3c, then ebx, ebp, esi and edi pushed
    at<uint32_t>(e - 0x40, 0) = c.ebx;
    at<uint32_t>(e - 0x44, 0) = c.ebp;
    at<uint32_t>(e - 0x48, 0) = c.esi;
    at<uint32_t>(e - 0x4C, 0) = c.edi;
    c.esp = e - 0x4C;
    CallReg(&X86Context::edi, ent, 0x002D7210, {});
    const uint32_t dobj = at<uint32_t>(ent, 0x22C);
    const uint32_t skel = at<uint32_t>(dobj, 0x20);
    const uint32_t base = skel ? (uint32_t(at<uint8_t>(dobj, 0x60)) << 6) + skel + 0x30 : 0;
    // the axis: forward at e-0x30, right at e-0x3c, up at e-0x18
    const uint32_t m = e - 0x30, right = e - 0x3C;
    CallRegs(0x002A2AF0, {{&X86Context::esi, e - 0x18}, {&X86Context::edi, right}, {&X86Context::ecx, m}},
             {ent + 0x150, m});
    at<float>(m, 0xC) = 0.0f - at<float>(right, 0);
    at<float>(m, 0x14) = 0.0f - at<float>(right, 8);
    const float ry = 0.0f - at<float>(right, 4);
    at<uint32_t>(m, 0x24) = at<uint32_t>(ent, 0x140);
    at<uint32_t>(m, 0x28) = at<uint32_t>(ent, 0x144);
    at<float>(m, 0x10) = ry;
    at<uint32_t>(m, 0x2C) = at<uint32_t>(ent, 0x148);
    c.xmm[0] = X86Xmm{};
    c.xmm[0].u[0] = at<uint32_t>(ent, 0x148);
    c.xmm[1] = X86Xmm{};
    c.xmm[1].f[0] = ry;
    const uint32_t eax = CallRegs(0x00295060, {{&X86Context::eax, m}, {&X86Context::ecx, (bone << 6) + base},
                                               {&X86Context::edx, out}}, {});
    c.esp = e;
    return eax;
}

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi and ebp kept)
uint32_t CallScratch(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

// the first set entry of a model part's level-of-detail list (+0x24): its index
uint32_t FirstLod(uint32_t part) {
    uint32_t k = 0;
    while (at<uint32_t>(part, 0x24 + k * 4) == 0) k++;
    return k;
}

// DObj_FindBoneIndex2: a bone's index in a model by name: each of the model's parts (their count a byte at +0x2e,
// pointers from +0x38) looked up by name (0x00029170: the part's bone names in esi, the name in ebx) in its first
// level of detail; the index in that part plus the bones of the parts before it, or -1. The game keeps the part
// pointer's place in the name's argument slot (name_slot); ecx and edx as the game leaves them
int32_t DObj_FindBoneIndex2(uint32_t model, uint32_t name, uint32_t name_slot) {
    X86Context& c = *t_ctx;
    c.edx = (c.edx & ~0xFFu) | at<uint8_t>(model, 0x2E);
    c.ecx = 0;
    if (at<uint8_t>(model, 0x2E) == 0) return -1;
    uint32_t total = 0;
    uint32_t slot = model + 0x38;
    title_global<uint32_t>(name_slot) = slot;
    for (int32_t i = 0;;) {
        const uint32_t part = at<uint32_t>(slot, 0);
        uint32_t k = FirstLod(part);
        c.ecx = at<uint32_t>(part, 0x24 + k * 4);
        if (k != 0) c.edx = c.ecx;
        const int32_t index = int32_t(CallScratch(0x00029170, {{&X86Context::ecx, c.ecx}, {&X86Context::esi, at<uint32_t>(c.ecx, 8)},
                                                               {&X86Context::ebx, name}, {&X86Context::edi, part + 0x24},
                                                               {&X86Context::ebp, part}, {&X86Context::eax, k}},
                                                  {}));
        if (index >= 0) {
            c.ecx = total;
            return int32_t(uint32_t(index) + total);
        }
        k = FirstLod(part);
        uint32_t bones = 0;
        if (at<uint32_t>(at<uint32_t>(part, 0x24 + k * 4), 8) != 0)
            bones = at<uint32_t>(at<uint32_t>(at<uint32_t>(part, 0x24 + FirstLod(part) * 4), 8), 0x10);
        total += bones;
        slot += 4;
        title_global<uint32_t>(name_slot) = slot;
        i++;
        c.ecx = model;
        c.edx = at<uint8_t>(model, 0x2E);
        if (i >= int32_t(c.edx)) return -1;
    }
}

// Vehicle_InitWheelTags: the vehicle's eight wheel bones (+0..+0x1c) found by the names at 0x008db414 in its model
// (the entity +0x440, its model +0x22c); for each found one the model's matrix of that wheel's number (0x00237cd0,
// 12 words then 4 more) kept as a 4x4 at +0x220 + wheel * 0x40, the game's copy shifting its rows by one word
void Vehicle_InitWheelTags(uint32_t veh) {
    for (uint32_t i = 0; i < 8; i++) {
        const uint32_t model = at<uint32_t>(at<uint32_t>(veh, 0x440), 0x22C);
        at<uint32_t>(veh, i * 4) = Call(0x0023A340, {model, title_global<uint32_t>(0x008DB414 + i * 4)});
    }
    for (uint32_t i = 0; i < 8; i++) {
        if (int32_t(at<uint32_t>(veh, i * 4)) < 0) continue;
        const uint32_t m = Call(0x00237CD0, {at<uint32_t>(at<uint32_t>(veh, 0x440), 0x22C), i});
        uint32_t w[9];
        for (uint32_t k = 0; k < 9; k++) w[k] = at<uint32_t>(m, k * 4);
        const uint32_t out = veh + 0x220 + i * 0x40;
        const uint32_t rows[12] = {w[0], w[1], w[2], w[3], w[3], w[4], w[5], w[6], w[6], w[7], w[8], w[0]};
        for (uint32_t k = 0; k < 12; k++) at<uint32_t>(out, k * 4) = rows[k];
        for (uint32_t k = 0; k < 4; k++) {
            t_ctx->xmm[0].u[k] = at<uint32_t>(m, 0x24 + k * 4);  // xmm0 as the game's copy leaves it
            at<uint32_t>(out, 0x30 + k * 4) = t_ctx->xmm[0].u[k];
        }
    }
}

// Turret_UpdateTargetAngles: a turret's angles (+0x90 pitch and yaw, +0x98 the pitch offset first added in) turned
// toward the target angles at most by its speeds a frame (the frame time 0x008ddaa0): with usespeed the weapon def's
// pitch and yaw speeds (+0x828, +0x82c; the pitch speed scaled by 0x0083ec9c past the pitch 0x0083eed0, else both by
// 0x0083eb24 unless the turret's owner +0xc has a record +0x244 without +0x30), else 0x0083ef08 for both; a turret with
// both flags 0x300 in +2 turns its pitch at least at 0x0083ebcc. The pitch offset is then taken back out of the turned
// pitch, within the pitch speed. When nothing was held back by a speed the turret is notified (0x0097a834) and 1
// returned, else 0. The game keeps the last difference in the entity's argument slot (ent_slot)
uint32_t Turret_UpdateTargetAngles(uint32_t ent, uint32_t target, bool usespeed, uint32_t ent_slot) {
    X86Context& c = *t_ctx;
    if (ent == 0 || at<uint32_t>(ent, 0x24C) == 0) return 0;
    const uint32_t turret = at<uint32_t>(ent, 0x24C);
    const uint32_t angles = ent + 0x90;
    const float pitch0 = at<float>(ent, 0x90);
    float x = pitch0 + at<float>(ent, 0x98);
    at<float>(angles, 0) = x;
    uint32_t done = 1;
    float speed[2];
    if (usespeed) {
        const uint32_t def = at<uint32_t>(title_global<uint32_t>(0x0095F4D8), uint32_t(at<uint8_t>(ent, 3)) * 4);
        x = at<float>(def, 0x828);
        speed[0] = x;
        speed[1] = at<float>(def, 0x82C);
        const float pitch = std::fabs(at<float>(angles, 0));
        if (pitch > g(0x0083EED0)) {
            x = x * g(0x0083EC9C);
            speed[0] = x;
        } else {
            const uint32_t owner = at<uint32_t>(turret, 0x0C);
            const uint32_t rec = owner ? at<uint32_t>(owner, 0x244) : 0;
            if (owner == 0 || (rec != 0 && at<uint32_t>(rec, 0x30) != 0)) {
                const float k = g(0x0083EB24);
                speed[1] = speed[1] * k;
                x = x * k;
                speed[0] = x;
            }
        }
    } else {
        x = g(0x0083EF08);
        speed[1] = x;
        speed[0] = x;
    }
    const uint16_t flags = at<uint16_t>(turret, 2);
    if ((flags & 0x200) && (flags & 0x100) && g(0x0083EBCC) > x) speed[0] = g(0x0083EBCC);
    for (uint32_t i = 0; i < 2; i++) {
        const float step = speed[i] * g(0x008DDAA0);
        speed[i] = step;
        float d = AngleWrap360(at<float>(target, i * 4), at<float>(angles, i * 4));
        if (d > step) {
            d = step;
            done = 0;
        } else if (0.0f - step > d) {
            d = 0.0f - step;
            done = 0;
        }
        at<float>(angles, i * 4) = d + at<float>(angles, i * 4);
    }
    const float pitch = at<float>(angles, 0);
    at<float>(ent, 0x98) = pitch;
    float d = float(CrtFmod(X87(double(pitch) - double(pitch0)), title_global<double>(0x0083ED40)));
    title_global<float>(ent_slot) = d;
    if (d > g(0x0083EB60)) d = d - g(0x0083EBCC);
    if (g(0x0083EBD0) > d) d = d + g(0x0083EBCC);
    uint32_t result = done;
    if (d > speed[0]) {
        result = 0;
        d = speed[0];
    } else if (0.0f - speed[0] > d) {
        result = 0;
        d = 0.0f - speed[0];
    }
    const float turned = d + pitch0;
    at<float>(angles, 0) = turned;
    const float offset = at<float>(ent, 0x98) - turned;
    at<float>(ent, 0x98) = offset;
    SetXmmScalar(0, Bits(turned));
    SetXmmScalar(1, Bits(offset));
    SetXmmScalar(2, Bits(speed[0]));
    if (result) CallReg(&X86Context::esi, ent, 0x002B75C0, {title_global<uint32_t>(0x0097A834)});
    return result;
}

// Com_HashKeyNoCase as the game inlines it: a name's lower-case hash (each character xored into the hash rotated left
// by 5)
uint32_t HashNoCase(uint32_t name) {
    uint32_t hash = 0;
    for (int8_t ch = at<int8_t>(name, 0); ch != 0; ch = at<int8_t>(++name, 0)) {
        if (ch >= 0x41 && ch <= 0x5A) ch = int8_t(ch + 0x20);
        hash = ((hash << 5) | (hash >> 27)) ^ uint32_t(int32_t(ch));
    }
    return hash;
}

constexpr uint32_t kTagOriginHash = 0x0098B83C;  // the hash of the name at 0x00832b04, made once (bit 1 of 0x0098b840)
constexpr uint32_t kTagOriginMade = 0x0098B840;

// a bone of a model by its name's hash (0x0023a440, the model in eax), -1 when there is no model or name, and 0 for a
// name not found that is the hash of 0x00832b04 (made the first time, Com_HashKeyNoCase 0x00292fe0)
int32_t BoneByHash(uint32_t model, uint32_t name) {
    if (model == 0) return -1;
    const int32_t index = name ? int32_t(CallEax(0x0023A440, model, {name})) : -1;
    if (!(title_global<uint32_t>(kTagOriginMade) & 1)) {
        title_global<uint32_t>(kTagOriginMade) |= 1;
        title_global<uint32_t>(kTagOriginHash) = HashNoCase(0x00832B04);
    }
    if (index < 0 && name == title_global<uint32_t>(kTagOriginHash)) return 0;
    return index;
}

// Vehicle_CacheTags: the bones of a vehicle's model (+0x22c) kept in its vehicle record (+0x248): seven by fixed
// names (+0x2b0..+0x2c8, their hashes made the first time and kept at 0x0098bc28 down to 0x0098bc10 with bits of
// 0x0098bc2c; 0x0023aea0 finds each), then four by the names at 0x009886e8 (+0x2cc) and six by those at 0x009886f8
// (+0x2dc); -1 for each when there is no model. Returns the last one
uint32_t Vehicle_CacheTags(uint32_t ent) {
    const uint32_t rec = at<uint32_t>(ent, 0x248);
    static constexpr uint32_t kNames[7] = {0x00838A54, 0x00839FE0, 0x00839FD4, 0x0083A0E0, 0x00838A48, 0x00838A28, 0x0083872C};
    uint32_t made = title_global<uint32_t>(0x0098BC2C);
    for (uint32_t i = 0; i < 7; i++) {
        const uint32_t hash = 0x0098BC28 - i * 4;
        if (!(made & (1u << i))) {
            made |= 1u << i;
            title_global<uint32_t>(0x0098BC2C) = made;
            title_global<uint32_t>(hash) = CallReg(&X86Context::edx, kNames[i], 0x00292FE0, {});
        }
        const uint32_t model = at<uint32_t>(ent, 0x22C);
        at<uint32_t>(rec, 0x2B0 + i * 4) = model ? CallRegs(0x0023AEA0, {{&X86Context::eax, model}, {&X86Context::esi, title_global<uint32_t>(hash)}}, {})
                                                 : 0xFFFFFFFFu;
    }
    uint32_t last = 0;
    for (uint32_t i = 0; i < 10; i++) {
        last = uint32_t(BoneByHash(at<uint32_t>(ent, 0x22C), title_global<uint32_t>(0x009886E8 + i * 4)));
        at<uint32_t>(rec, 0x2CC + i * 4) = last;
    }
    return last;
}

// BG_InitDefaultWeapon: weapon def 0 made (BG_AllocWeaponDef 0x002b5df0, index 0 in ebx, the fields at 0x008d2440)
// with the name 0x00832430 and its hash (made the first time: 0x0098bc4c, bit 1 of 0x0098bc50), the weapon count
// (0x0095f4d4) cleared, then the name at 0x00835620 passed to 0x00024820 with the callback 0x002bc7d0, as the game
// calls it: in the game's own frame, a local word made from ecx with its low byte cleared, passed both by address and
// by value, and the text as {text, length, callback} on the stack
uint32_t BG_InitDefaultWeapon() {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    struct Restore {
        X86Context& c;
        uint32_t esp;
        ~Restore() { c.esp = esp; }
    } restore{c, entry};
    const uint32_t local = entry - 4;
    title_global<uint32_t>(local) = c.ecx;
    c.esp = entry - 0x10;
    const uint32_t def = CallReg(&X86Context::ebx, 0, 0x002B5DF0, {0x008D2440, 0x10A});
    at<uint32_t>(def, 8) = 0x00832430;
    if (!(title_global<uint8_t>(0x0098BC50) & 1)) {
        title_global<uint32_t>(0x0098BC50) |= 1;
        title_global<uint32_t>(0x0098BC4C) = CallReg(&X86Context::edx, 0x00832430, 0x00292FE0, {});
    }
    at<uint32_t>(def, 4) = title_global<uint32_t>(0x0098BC4C);
    title_global<uint32_t>(0x0095F4D4) = 0;
    title_global<uint8_t>(local) = 0;
    constexpr uint32_t kText = 0x00835620;
    const uint32_t length = uint32_t(std::strlen(static_cast<const char*>(kernel::HostPtr(kText))));
    const uint32_t level = title_global<uint32_t>(0x0095F638);
    return CallRegs(0x00024820,
                    {{&X86Context::eax, title_global<uint32_t>(0x0095F5D4)}, {&X86Context::ecx, level},
                     {&X86Context::edx, at<uint32_t>(level, 0x34)}, {&X86Context::ebx, 0}, {&X86Context::esi, 0x002BC7D0},
                     {&X86Context::edi, kText + 1}},
                    {title_global<uint32_t>(0x0095F5D4), local, kText, length, 0x002BC7D0, title_global<uint32_t>(local)});
}

}  // namespace decomp

// the answer in eax
DECOMP_FUNC(002FD650) {
    ctx.eax = decomp::Vehicle_CountActive();
    ctx.edx = 0;
    decomp::ReturnCdecl(ctx);
}

// the name in edi; the index in ax
DECOMP_FUNC(002487D0) {
    ctx.eax = decomp::Vehicle_FindDefIndex(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00249E70) {
    decomp::Vehicle_FreeDefs();
    decomp::ReturnCdecl(ctx);
}

// the index in ebx, the fields and their count on the stack; the def in eax
DECOMP_FUNC(002B5DF0) {
    ctx.eax = decomp::BG_AllocWeaponDef(ctx.ebx, decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002314C0) {
    decomp::Vehicle_PhysicsPreFrame();
    decomp::ReturnCdecl(ctx);
}

// the player in eax, the turret in ecx; the answer in eax
DECOMP_FUNC(00258A10) {
    ctx.eax = decomp::Turret_IsUsableBy(ctx.eax, ctx.ecx) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// self and other on the stack
DECOMP_FUNC(00266470) {
    decomp::Vehicle_Use(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the turret in eax; the game's jump to 0x0025b3f0 runs it in place of this function's own return
DECOMP_FUNC(00272360) {
    if (decomp::Player_UpdateTurretUse(ctx.eax)) {
        decomp::ReturnCdecl(ctx);
        return;
    }
    x86_icall(ctx, mem::Base(), 0x0025B3F0);
}

DECOMP_FUNC(0024BB70) {
    decomp::G_RunPlayerVehicleThinks();
    decomp::ReturnCdecl(ctx);
}

// ent, push, scale, a3 and a4 on the stack (scale's slot kept clamped)
DECOMP_FUNC(0025A400) {
    using decomp::Arg;
    decomp::Vehicle_ApplyPush(Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3), Arg(ctx, 4), ctx.esp + 12);
    decomp::ReturnCdecl(ctx);
}

// the pain callback's arguments on the stack: self, attacker, ..., the direction sixth
DECOMP_FUNC(0025B810) {
    decomp::Vehicle_Pain(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// the die callback's arguments on the stack: self, inflictor, attacker, ..., the direction eighth
DECOMP_FUNC(00266390) {
    decomp::Vehicle_Die(decomp::Arg(ctx, 0), decomp::Arg(ctx, 2), decomp::Arg(ctx, 7));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00259D60) {
    decomp::Vehicle_InitBrushModels();
    decomp::ReturnCdecl(ctx);
}

// the turret in edi
DECOMP_FUNC(0025CC60) {
    decomp::G_ReleaseTurretUser(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the entity and msec on the stack
DECOMP_FUNC(00270F90) {
    decomp::Vehicle_UpdateTurret(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

// self on the stack
DECOMP_FUNC(0025B950) {
    decomp::Vehicle_Controller(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the weapon in eax, the player state in esi; whether it was given in eax
DECOMP_FUNC(002B5690) {
    ctx.eax = decomp::BG_GivePlayerWeapon(ctx.esi, ctx.eax) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the turret in ebx, the user on the stack
DECOMP_FUNC(00271B60) {
    ctx.eax = decomp::Turret_UpdateFire(ctx.ebx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the turret in eax, the user on the stack
DECOMP_FUNC(0026CE50) {
    ctx.eax = decomp::Turret_TrackUserView(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the value in xmm0, the goal in xmm3; the rate and the frame time on the stack
DECOMP_FUNC(00249F00) {
    decomp::Vehicle_ApproachProportional(ctx);
    decomp::ReturnCdecl(ctx);
}

// the value in xmm0, the goal in xmm3; the rate on the stack
DECOMP_FUNC(00249F60) {
    decomp::Vehicle_ApproachAtRate(ctx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the angles in ecx
DECOMP_FUNC(00249EB0) {
    decomp::Vehicle_GetBodyRock(ctx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax
DECOMP_FUNC(00248850) {
    ctx.eax = decomp::Vehicle_HasDefType1(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00248E10) {
    ctx.eax = decomp::G_EntityWeaponRecordFlag(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the other in ecx
DECOMP_FUNC(00247AD0) {
    ctx.eax = decomp::G_CheckOtherClientField100(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the means of death on the stack
DECOMP_FUNC(00248620) {
    ctx.eax = decomp::Vehicle_TakesDamageFromMod(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the segment in edi
DECOMP_FUNC(00247D50) {
    decomp::VehPath_GetFlagBlend(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the entity on the stack, out in edi
DECOMP_FUNC(00259090) {
    decomp::Player_GetViewOrigin(decomp::Arg(ctx, 0), ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the entity and out on the stack
DECOMP_FUNC(0025B780) {
    decomp::Player_GetViewOriginAndAxis(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the entity, the bone and out on the stack
DECOMP_FUNC(002E3780) {
    using decomp::Arg;
    ctx.eax = decomp::G_DObjGetWorldTagMatrix(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// the model and the name on the stack (ret 8)
DECOMP_FUNC(0023A340) {
    ctx.eax = uint32_t(decomp::DObj_FindBoneIndex2(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 8));
    ctx.esp += 12;
}

// the vehicle on the stack (ret 4)
DECOMP_FUNC(00226720) {
    decomp::Vehicle_InitWheelTags(decomp::Arg(ctx, 0));
    ctx.eax = 8;
    ctx.esp += 8;
}
// the entity and the target angles on the stack, usespeed in edx
DECOMP_FUNC(0024E300) {
    ctx.eax = decomp::Turret_UpdateTargetAngles(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.edx != 0, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}
// the entity on the stack
DECOMP_FUNC(0024DC70) {
    ctx.eax = decomp::Vehicle_CacheTags(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002C2AA0) {
    ctx.eax = decomp::BG_InitDefaultWeapon();
    decomp::ReturnCdecl(ctx);
}
