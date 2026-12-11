// game / actor: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cmath>
#include <utility>
#include "decomp/regs.h"

// ---- from actor.cpp ----
// The AI soldiers (actors) and their sentients: the per-sentient records an actor keeps (positions, attack and
// last-known times), the state stack's transitions and a few state callbacks, the anim scripts to run, the path
// copies and lookahead, the actor and sentient lists by team and the path node handles.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kLevelTime = 0x0098540C;  // level.time
constexpr uint32_t kSentients = 0x00985378;  // a pointer to the sentients, 0x60 bytes each
constexpr uint32_t kActors = 0x00985384;     // the 32 actor pointers
constexpr uint32_t kPathNodeBlocks = 0x0095F4F4;
constexpr uint32_t kMergeTransitions = 0x001FD860;  // eax actor: merges the queued state transitions
constexpr uint32_t kSetClaimedNode = 0x00200960;    // Sentient_SetClaimedNode(sentient, node handle)
constexpr uint32_t kPathTrim = 0x001FEE70;          // the path (esi) trimmed against an origin (ebx), edi the actor

// a word pushed on the guest stack (the game's push), kept until the scope ends
class Pushed {
public:
    explicit Pushed(uint32_t value) {
        t_ctx->esp -= 4;
        title_global<uint32_t>(t_ctx->esp) = value;
    }
    ~Pushed() { t_ctx->esp += 4; }
    Pushed(const Pushed&) = delete;
    Pushed& operator=(const Pushed&) = delete;
    uint32_t addr() const { return addr_; }

private:
    uint32_t addr_ = t_ctx->esp - 4;
};

// an xmm register as a movss load (upper lanes zero) leaves it
void SetXmmScalar(uint32_t i, uint32_t bits) {
    X86Xmm& x = t_ctx->xmm[i];
    x.u[0] = bits, x.u[1] = 0, x.u[2] = 0, x.u[3] = 0;
}

// the actor's record of a sentient (0x50 bytes from +0x850, by the sentient's index)
uint32_t SentientRecord(uint32_t actor, uint32_t sentient) {
    const int32_t index = int32_t(sentient - title_global<uint32_t>(kSentients)) / 0x60;
    return actor + uint32_t(index) * 0x50 + 0x850;
}

// the state stack's transition queue (+0xa0 count, {kind, state} pairs from +0x38), merged
uint32_t QueueTransition(uint32_t actor, uint32_t kind, uint32_t state) {
    at<uint32_t>(actor, at<uint32_t>(actor, 0xA0) * 8 + 0x38) = kind;
    at<uint32_t>(actor, at<uint32_t>(actor, 0xA0) * 8 + 0x3C) = state;
    at<uint32_t>(actor, 0xA0) += 1;
    return CallReg(&X86Context::eax, actor, kMergeTransitions, {});
}

// the path trimmed against the actor's entity origin and emptied (+0x380 and +0x382 words of the path at +0x3c0),
// +0x7c4 cleared; what the trim left in eax
uint32_t ClearPath(uint32_t actor) {
    const uint32_t eax = CallRegs(kPathTrim, {{&X86Context::ebx, at<uint32_t>(actor, 0) + 0x140}, {&X86Context::esi, actor + 0x3C0},
                         {&X86Context::edi, actor}}, {});
    at<uint16_t>(actor, 0x740) = 0;
    at<uint16_t>(actor, 0x742) = 0;
    at<uint32_t>(actor, 0x7C4) = 0;
    return eax;
}

// the entity of a handle (index in the low 12 bits, the slot's use count above), 0 when stale
uint32_t HandleEnt(uint32_t handle) {
    const uint32_t index = handle & 0xFFF;
    if (int32_t(index) >= 0x540) return 0;
    if ((handle >> 12) != title_global<uint32_t>(0x0097A96C + index * 8)) return 0;
    return title_global<uint32_t>(0x0097A968 + index * 8);
}

// Sentient_SetClaimedNode(sentient, a word whose low half is the null node handle) from the game's pushed slot
uint32_t ReleaseClaimedNode(uint32_t actor) {
    Pushed slot(actor);
    title_global<uint16_t>(slot.addr()) = 0;
    const uint32_t value = title_global<uint32_t>(slot.addr());
    const uint32_t sentient = at<uint32_t>(actor, 4);
    return CallRegs(kSetClaimedNode, {{&X86Context::eax, value}, {&X86Context::ecx, sentient}}, {sentient, value});
}

// fmod through the game's C library (__CIfmod: x and y on the x87 stack, the result left there), as the game takes it
// (eax as the helper leaves it in *eax)
double CrtFmod(double x, double y, uint32_t* eax = nullptr) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    x87_push(ctx, y);
    const uint32_t r = Call(0x0033ACDA, {});
    if (eax) *eax = r;
    const double result = X87_ST(0);
    x87_pop(ctx);
    return result;
}

// a square root through the game's C library (__CIsqrt), as the game takes it
double CrtSqrt(double x, uint32_t* eax = nullptr) {
    X86Context& ctx = *t_ctx;
    x87_push(ctx, x);
    const uint32_t r = Call(0x0033ACF4, {});
    if (eax) *eax = r;
    const double result = X87_ST(0);
    x87_pop(ctx);
    return result;
}

// AngleDelta's wrap: fmod(a - b, 360) as a float, then into (-180, 180] by the game's compare
float AngleWrap(float a, float b, float& full, uint32_t* eax = nullptr, float* raw = nullptr) {
    const double d = X87(double(a) - double(b));
    float v = float(CrtFmod(d, title_global<double>(0x0083ED40), eax));
    if (raw) *raw = v;
    full = g(0x0083EBCC);
    if (v > g(0x0083EB60)) v = v - full;
    if (g(0x0083EBD0) > v) v = v + full;
    return v;
}
}  // namespace

// records where the sentient is now in the actor's record of it: the time (+0x18), the sentient entity's origin
// (+0x20), its byte +0x5a (+0x34) and word +0x58 (+0x30), and the actor entity's origin (+0x40); the record in eax
uint32_t Actor_RecordSentientPosition(uint32_t sentient, uint32_t actor) {
    const uint32_t record = SentientRecord(actor, sentient);
    at<uint32_t>(record, 0x18) = title_global<uint32_t>(kLevelTime);
    const uint32_t ent = at<uint32_t>(sentient, 0);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(record, 0x20 + i) = at<uint32_t>(ent, 0x140 + i);
    for (uint32_t i = 0; i < 3; i++) SetXmmScalar(i, at<uint32_t>(ent, 0x140 + i * 4));
    at<uint32_t>(record, 0x34) = at<uint8_t>(sentient, 0x5A);
    at<uint16_t>(record, 0x30) = at<uint16_t>(sentient, 0x58);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(record, 0x40 + i) = at<uint32_t>(at<uint32_t>(actor, 0), 0x140 + i);
    return record;
}

// the critical-section state's Start: +0xc4 = level time; 0
uint32_t Actor_CriticalSection_Start(uint32_t actor) {
    at<uint32_t>(actor, 0xC4) = title_global<uint32_t>(kLevelTime);
    return 0;
}

// the negotiation state's Start: +0x12c = 1, +0x268 = 2; 0
uint32_t Actor_Negotiation_Start(uint32_t actor) {
    at<uint32_t>(actor, 0x12C) = 1;
    at<uint32_t>(actor, 0x268) = 2;
    return 0;
}

// the grenade state resumes only while +0x1310 is 0
bool Actor_Grenade_Resume(uint32_t actor) { return at<uint32_t>(actor, 0x1310) == 0; }

// the path's lookahead distance (+0x3b4) is at most 0.001
bool Path_LookaheadAtMinimum(uint32_t path) {
    const float minimum = g(0x0083EB4C);
    SetXmmScalar(0, Bits(minimum));
    return minimum >= at<float>(path, 0x3B4);
}

// queues a pop transition (3), merges, drops the top state (+0xbc)
void Actor_PopState(uint32_t actor) {
    QueueTransition(actor, 3, 0);
    at<uint32_t>(actor, 0xBC) -= 1;
}

// the turret, noncombat and lmg states' Touch: a toucher with a sentient (+0x244) has its position recorded; eax
// as the game leaves it (the record, or as it came)
uint32_t Actor_StateTouch(uint32_t actor, uint32_t toucher, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    Pushed esi(ctx.esi);
    const uint32_t sentient = at<uint32_t>(toucher, 0x244);
    if (sentient == 0) return eax;
    return CallRegs(0x00200050, {{&X86Context::ecx, sentient}, {&X86Context::esi, actor}}, {});
}

// the sentient has a goal yaw (+0x20 is not -1)
bool Sentient_HasGoalYaw(uint32_t sentient) {
    const float yaw = at<float>(sentient, 0x20);
    SetXmmScalar(0, Bits(yaw));
    return !(yaw == g(0x0083EB34));
}

// a visibility record: {visible byte, value, time of the update, time last seen (only when visible)}
void Actor_SetSentientVisibility(uint32_t record, uint32_t visible, uint32_t value) {
    at<uint8_t>(record, 0) = uint8_t(visible);
    at<uint32_t>(record, 4) = value;
    at<uint32_t>(record, 8) = title_global<uint32_t>(kLevelTime);
    if (visible != 0) at<uint32_t>(record, 0x0C) = title_global<uint32_t>(kLevelTime);
}

// queues a set transition (1, state), merges, and puts the state in the top slot of the stack (+0xa4, top +0xbc)
void Actor_SetState(uint32_t actor, uint32_t state) {
    QueueTransition(actor, 1, state);
    at<uint32_t>(actor, at<uint32_t>(actor, 0xBC) * 4 + 0xA4) = state;
}

// the noncombat state's Finish: releases the sentient's claimed node
uint32_t Actor_Noncombat_Finish(uint32_t actor) { return ReleaseClaimedNode(actor); }

// the sentient's entity's current origin (+0x140) into out
void Sentient_GetOrigin(uint32_t out, uint32_t sentient) {
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(out, i) = at<uint32_t>(at<uint32_t>(sentient, 0), 0x140 + i);
}

// the team hostile to team ({0, 2, 1, 0, 0}[team], the table built in the game's frame)
uint32_t Sentient_EnemyTeam(uint32_t team) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp -= 0x14;
    const uint32_t table = ctx.esp;
    title_global<uint32_t>(table) = 0;
    title_global<uint32_t>(table + 0x0C) = 0;
    title_global<uint32_t>(table + 0x10) = 0;
    title_global<uint32_t>(table + 4) = 2;
    title_global<uint32_t>(table + 8) = 1;
    const uint32_t enemy = title_global<uint32_t>(table + team * 4);
    ctx.esp = entry;
    return enemy;
}

// an event: the sentient's position recorded unless the actor's entity has flag 0x10000000 (+0x2a4)
uint32_t Actor_EventNoticeSentient(uint32_t actor, uint32_t sentient) {
    X86Context& ctx = *t_ctx;
    Pushed esi(ctx.esi);
    const uint32_t ent = at<uint32_t>(actor, 0);
    if (ent != 0 && (at<uint32_t>(ent, 0x2A4) & 0x10000000)) return ent;
    return CallRegs(0x00200050, {{&X86Context::ecx, sentient}, {&X86Context::esi, actor}}, {});
}

// clears the enemy's (the sentient's +0x3c) last-known time in the actor's record of it
void Actor_ForgetEnemyLastKnownTime(uint32_t actor) {
    const uint32_t enemy = at<uint32_t>(at<uint32_t>(actor, 4), 0x3C);
    at<uint32_t>(SentientRecord(actor, enemy), 0x18) = 0;
}

// the animscripted state's Finish: unless the next state is 10, frees the script's memory (+0x3d4 of the actor's
// first word, Z_Free); eax as the game leaves it
uint32_t Actor_AnimScripted_Finish(uint32_t actor, uint32_t next, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    Pushed esi(ctx.esi);
    const uint32_t owner = at<uint32_t>(actor, 0);
    if (next == 10) return eax;
    eax = at<uint32_t>(owner, 0x3D4);
    if (eax == 0) return eax;
    eax = Call(0x000428D0, {eax});
    at<uint32_t>(owner, 0x3D4) = 0;
    return eax;
}

// clears the actor's path; 0
uint32_t Actor_ClearPath(uint32_t actor) {
    X86Context& ctx = *t_ctx;
    Pushed ebx(ctx.ebx);
    Pushed esi(ctx.esi);
    ClearPath(actor);
    return 0;
}

// an event: Actor_WasAttackedBy and the attacker's position, unless the actor's entity has flag 0x10000000
uint32_t Actor_EventAttacked(uint32_t actor, uint32_t attacker) {
    X86Context& ctx = *t_ctx;
    Pushed esi(ctx.esi);
    const uint32_t ent = at<uint32_t>(actor, 0);
    if (ent != 0 && (at<uint32_t>(ent, 0x2A4) & 0x10000000)) return ent;
    CallRegs(0x001FB3F0, {{&X86Context::eax, attacker}, {&X86Context::ecx, actor}, {&X86Context::esi, actor}}, {});
    return CallRegs(0x00200050, {{&X86Context::ecx, attacker}, {&X86Context::esi, actor}}, {});
}

// one of the four suppression slots (+0x12a8, 0x18 bytes) is set and its +0x14 is 0
bool Actor_HasPendingSentientSlot(uint32_t actor) {
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t slot = actor + 0x12BC + i * 0x18;
        if (at<uint32_t>(slot, uint32_t(-0x14)) != 0 && at<uint32_t>(slot, 0) == 0) return true;
    }
    return false;
}

// no look-at target: the look-at fields cleared, the limits 120 / 90 / 90
void Actor_ClearLookAt(uint32_t actor) {
    at<float>(actor, 0x1F4) = 0.0f;
    at<float>(actor, 0x1F0) = 0.0f;
    at<float>(actor, 0x1EC) = 0.0f;
    at<float>(actor, 0x1F8) = 0.0f;
    at<float>(actor, 0x1FC) = 0.0f;
    at<uint32_t>(actor, 0x200) = title_global<uint32_t>(0x0083EB68);
    at<uint32_t>(actor, 0x1E8) = 0;
    at<uint32_t>(actor, 0x208) = title_global<uint32_t>(0x0083EB64);
    at<uint32_t>(actor, 0x20C) = title_global<uint32_t>(0x0083EB64);
    at<uint32_t>(actor, 0x204) = 0;
    SetXmmScalar(0, title_global<uint32_t>(0x0083EB64));
}

// the state is on the actor's state stack (+0xa4, top +0xbc)
bool Actor_IsInState(uint32_t actor, uint32_t state) {
    const int32_t top = at<int32_t>(actor, 0xBC);
    if (top < 0) return false;
    for (int32_t i = 0; i <= top; i++) {
        if (at<uint32_t>(actor, 0xA4 + uint32_t(i) * 4) == state) return true;
    }
    return false;
}

// the anim script to run (+0x254): script within 200 ms of +0x798 (when set), else g_animScript_run (0x00987b98);
// mode 1 (+0x27c), +0x285 cleared
void Actor_AnimRun(uint32_t actor, uint32_t script) {
    const uint32_t since = at<uint32_t>(actor, 0x798);
    const bool recent = since != 0 && Wrap(since - title_global<uint32_t>(kLevelTime)) < 0xC8;
    at<uint32_t>(actor, 0x254) = recent ? script : 0x00987B98;
    at<uint32_t>(actor, 0x27C) = 1;
    at<uint8_t>(actor, 0x285) = 0;
}

// the actor's squad slot (int16 +0x1382) when squads are on (0x00986008), it is an actor (+0x240) in a squad
// (+0x137c) and its sentient's team is 2; -1 otherwise
uint32_t Actor_GetSquadSlot(uint32_t ent) {
    if (title_global<uint32_t>(0x00986008) == 0) return 0xFFFFFFFFu;
    const uint32_t actor = at<uint32_t>(ent, 0x240);
    if (actor == 0 || at<uint32_t>(actor, 0x137C) == 0) return 0xFFFFFFFFu;
    if (at<uint32_t>(at<uint32_t>(ent, 0x244), 4) != 2) return 0xFFFFFFFFu;
    return uint32_t(int32_t(at<int16_t>(actor, 0x1382)));
}

// shrinks the path's lookahead distance (+0x3b4): (d - a) * b by flag 2 of +0x3bc, at least 0.001; flags 1 and 2
// cleared
void Path_ShrinkLookaheadBy(uint32_t path) {
    const uint32_t flags = at<uint32_t>(path, 0x3BC);
    float d = at<float>(path, 0x3B4);
    if (flags & 2) {
        d = d - g(0x0083EB44);
        d = d * g(0x0083EB58);
    } else {
        d = d - g(0x0083EB54);
        d = d * g(0x0083EB50);
    }
    at<float>(path, 0x3B4) = d;
    const float minimum = g(0x0083EB4C);
    if (minimum > at<float>(path, 0x3B4)) at<float>(path, 0x3B4) = minimum;
    SetXmmScalar(0, Bits(minimum));
    at<uint32_t>(path, 0x3BC) = flags & ~3u;
}

// the cover state's Finish: +0x1364 = 0, +0x1368 = level time; unless the next state is 9, the claimed node is
// released; eax as the game leaves it
uint32_t Actor_Cover_Finish(uint32_t actor, uint32_t next) {
    at<uint8_t>(actor, 0x1364) = 0;
    at<uint32_t>(actor, 0x1368) = title_global<uint32_t>(kLevelTime);
    if (next == 9) return 0;
    return ReleaseClaimedNode(actor);
}

// the anim custom state's Start: the path cleared, +0x26c = 1; 0
uint32_t Actor_AnimCustom_Start(uint32_t actor) {
    X86Context& ctx = *t_ctx;
    Pushed ebx(ctx.ebx);
    Pushed esi(ctx.esi);
    Pushed edi(ctx.edi);
    ClearPath(actor);
    at<uint8_t>(actor, 0x26C) = 1;
    return 0;
}

// the anim scripted state's Start: the path cleared, the sentient's +0x5a cleared, +0x26c = 1; 0
uint32_t Actor_AnimScripted_Start(uint32_t actor) {
    X86Context& ctx = *t_ctx;
    Pushed ebx(ctx.ebx);
    Pushed esi(ctx.esi);
    Pushed edi(ctx.edi);
    CallRegs(kPathTrim, {{&X86Context::ebx, at<uint32_t>(actor, 0) + 0x140}, {&X86Context::esi, actor + 0x3C0},
                         {&X86Context::edi, actor}}, {});
    at<uint16_t>(actor, 0x740) = 0;
    at<uint16_t>(actor, 0x742) = 0;
    at<uint32_t>(actor, 0x7C4) = 0;
    at<uint8_t>(at<uint32_t>(actor, 4), 0x5A) = 0;
    at<uint8_t>(actor, 0x26C) = 1;
    return 0;
}

// the actor's entity's anim tree (+0x254), created on first use (AnimTree_Create with 0x00987a90)
uint32_t Actor_GetAnimTree(uint32_t actor) {
    const uint32_t ent = at<uint32_t>(actor, 0);
    if (at<uint32_t>(ent, 0x254) == 0)
        at<uint32_t>(at<uint32_t>(actor, 0), 0x254) = Call(0x002C4A00, {ent, title_global<uint32_t>(0x00987A90)});
    return at<uint32_t>(at<uint32_t>(actor, 0), 0x254);
}

// stores the yaw (xmm0) wrapped into [0, 360) at +0x20, the xmm registers as the game leaves them
void Sentient_SetGoalYaw(uint32_t sentient) {
    X86Context& ctx = *t_ctx;
    float yaw = ctx.xmm[0].f[0];
    const float full = g(0x0083EBCC);
    if (0.0f > yaw) {
        do {
            yaw = yaw + full;
        } while (0.0f > yaw);
        SetXmmScalar(1, 0);
        SetXmmScalar(2, Bits(full));
    } else {
        if (yaw >= full) {
            do {
                yaw = yaw - full;
            } while (yaw >= full);
        }
        SetXmmScalar(1, Bits(full));
    }
    ctx.xmm[0].f[0] = yaw;
    at<float>(sentient, 0x20) = yaw;
}

// every actor forgets the grenade as its grenade (+0x1310); the grenade's +0x378 cleared
void Actor_ForgetGrenade(uint32_t grenade) {
    X86Context& ctx = *t_ctx;
    Pushed ebx(ctx.ebx);
    Pushed esi(ctx.esi);
    for (uint32_t actor = CallReg(&X86Context::esi, 0xFFFFFFFFu, 0x001FC0C0, {}); actor != 0;
         actor = CallRegs(0x001FC060, {{&X86Context::eax, actor}, {&X86Context::esi, 0xFFFFFFFFu}}, {})) {
        if (at<uint32_t>(actor, 0x1310) == grenade) at<uint32_t>(actor, 0x1310) = 0;
    }
    at<uint32_t>(grenade, 0x378) = 0;
}

// records the attacker (+0x12a4) and the time in the actor's record of it (+0x14), unless the actor's entity has flag
// 0x10000000
void Actor_WasAttackedBy(uint32_t attacker, uint32_t actor) {
    const uint32_t ent = at<uint32_t>(actor, 0);
    if (ent != 0 && (at<uint32_t>(ent, 0x2A4) & 0x10000000)) return;
    at<uint32_t>(actor, 0x12A4) = attacker;
    at<uint32_t>(SentientRecord(actor, attacker), 0x14) = title_global<uint32_t>(kLevelTime);
}

// the path node of a 16-bit handle (block in the high 7 bits, from 1; node in the low 9) in a block table, 0 for
// none (0 or 0xffff) or a missing block
uint32_t PathNode_FromHandleInTable(uint32_t handle, uint32_t table) {
    const uint16_t h = at<uint16_t>(handle, 0);
    if (h == 0 || h == 0xFFFF) return 0;
    const uint32_t block = at<uint32_t>(table, uint32_t(uint16_t((h >> 9) - 1)) * 4 + 8);
    if (block == 0) return 0;
    return ((h & 0x1FFu) << 7) + at<uint32_t>(block, 0x10);
}

// clears the sentient bookkeeping (0x0095f420 = -1, the ten words after it 0) and every sentient's +0x5c to -1
void Sentient_ClearAll() {
    for (uint32_t a = 0x0095F424; a <= 0x0095F448; a += 4) title_global<uint32_t>(a) = 0;
    title_global<uint32_t>(0x0095F420) = 0xFFFFFFFFu;
    for (uint32_t off = 0; off < 0xC60; off += 0x60) at<uint32_t>(title_global<uint32_t>(kSentients), off + 0x5C) = 0xFFFFFFFFu;
}

// the first used actor (+0x1360 not negative) from slot first whose sentient's team (+4 of +4) is in the mask; 0
uint32_t Actor_FromSlotOfTeams(uint32_t first, uint32_t mask) {
    for (uint32_t slot = kActors + first * 4; slot < kActors + 0x80; slot += 4) {
        const uint32_t actor = title_global<uint32_t>(slot);
        if (actor == 0 || at<int32_t>(actor, 0x1360) < 0) continue;
        if (mask & (1u << (at<uint32_t>(at<uint32_t>(actor, 4), 4) & 31))) return actor;
    }
    return 0;
}

uint32_t Actor_FirstOfTeams(uint32_t mask) { return Actor_FromSlotOfTeams(0, mask); }

// the next one after the previous actor (by its index +0x1382)
uint32_t Actor_NextOfTeams(uint32_t previous, uint32_t mask) {
    const int32_t next = int32_t(at<int16_t>(previous, 0x1382)) + 1;
    if (next >= 0x20) return 0;
    return Actor_FromSlotOfTeams(uint32_t(next), mask);
}

// Actor_AnimRun when the actor is not moving (+0x1390), else the walk or run script by the speed (+0x2a0, +0x2a4)
// against 1 (0x00987bb8 / 0x00987be8, mode 7)
void Actor_AnimMoveRun(uint32_t actor, uint32_t script) {
    if (at<uint32_t>(actor, 0x1390) == 0) return Actor_AnimRun(actor, script);
    const float x = at<float>(actor, 0x2A0), y = at<float>(actor, 0x2A4);
    const float xx = x * x;
    const float yy = y * y;
    const float one = g(0x0083EB20);
    const float speed = xx + yy;
    at<uint32_t>(actor, 0x254) = one > speed ? 0x00987BB8 : 0x00987BE8;
    at<uint32_t>(actor, 0x27C) = 7;
    at<uint8_t>(actor, 0x285) = 0;
    SetXmmScalar(0, Bits(one));
    SetXmmScalar(1, Bits(yy));
    SetXmmScalar(2, Bits(speed));
}

// copies a path's points (int16 count at +0x382 of the 0x1c-byte points) and its 0x5c-byte tail (+0x380) from src to
// dst (the actor's path at +0x3c0, or the reverse)
void Path_Copy(uint32_t src, uint32_t dst) {
    const uint32_t size = uint32_t(int32_t(at<int16_t>(src, 0x382))) * 0x1C;
    for (uint32_t i = 0; i < size; i++) at<uint8_t>(dst, i) = at<uint8_t>(src, i);
    for (uint32_t i = 0; i < 0x5C; i += 4) at<uint32_t>(dst, 0x380 + i) = at<uint32_t>(src, 0x380 + i);
}

// sets the top state slot (+0x20 index of the slots at +8) and runs its Start (the state table 0x00830c28, 0x24
// bytes a state, ecx the actor), again with the state it returns, at most 13 times; +0x24 = level time when the top
// is slot 0
uint32_t Actor_StartState(uint32_t actor, uint32_t state) {
    X86Context& ctx = *t_ctx;
    if (at<uint32_t>(actor, 0x20) == 0) at<uint32_t>(actor, 0x24) = title_global<uint32_t>(kLevelTime);
    Pushed edi(ctx.edi);
    for (uint32_t i = 1; i <= 13; i++) {
        const uint32_t slot = actor + at<uint32_t>(actor, 0x20) * 4 + 8;
        const uint32_t old = title_global<uint32_t>(slot);
        title_global<uint32_t>(slot) = state;
        const uint32_t row = state * 9;
        state = CallRegs(title_global<uint32_t>(0x00830C28 + row * 4),
                         {{&X86Context::eax, row}, {&X86Context::ecx, actor}, {&X86Context::edx, old}, {&X86Context::edi, i}}, {});
        if (state == 0) break;
    }
    return state;
}

// the squared distance from the entity's origin to the node's (+0x44), as the game's x87 code computes it (the
// differences kept as floats)
double Actor_NodeDistanceSquared(uint32_t entity, uint32_t node) {
    const uint32_t origin = at<uint32_t>(entity, 0) + 0x140;
    float d[3];
    for (uint32_t i = 0; i < 3; i++) d[i] = float(X87(double(at<float>(origin, i * 4)) - double(at<float>(node, 0x44 + i * 4))));
    double sum = X87(double(d[2]) * double(d[2]));
    const double y = X87(double(d[1]) * double(d[1]));
    sum = X87(sum + y);
    const double x = X87(double(d[0]) * double(d[0]));
    return X87(sum + x);
}

// the 20 move history floats (+0x1398) and their count (+0x1394) cleared; xmm0 zeroed
void Actor_ClearMoveHistory(uint32_t actor) {
    for (uint32_t i = 0; i < 0x50; i += 4) at<float>(actor, 0x1398 + i) = 0.0f;
    at<uint32_t>(actor, 0x1394) = 0;
    X86Xmm& x = t_ctx->xmm[0];
    x.u[0] = 0, x.u[1] = 0, x.u[2] = 0, x.u[3] = 0;
}

// the suppression slots (+0x12a8, 0x18 bytes) of the sentient cleared (their +0, +4 and +0x14)
void Actor_ClearSentientSlots(uint32_t actor, uint32_t sentient) {
    for (uint32_t slot = actor + 0x12A8; slot < actor + 0x1308; slot += 0x18) {
        if (at<uint32_t>(slot, 4) != sentient) continue;
        at<uint32_t>(slot, 0) = 0;
        at<uint32_t>(slot, 4) = 0;
        at<uint32_t>(slot, 0x14) = 0;
    }
}

// the actor's turret (+0x136c) is in use by the actor's entity (the turret's owner handle +0x1a0); edx the owner
bool Actor_IsUsingTurret(uint32_t actor) {
    const uint32_t turret = at<uint32_t>(actor, 0x136C);
    if (turret == 0) return false;
    const uint32_t owner = HandleEnt(at<uint32_t>(turret, 0x1A0));
    t_ctx->edx = owner;
    return owner == at<uint32_t>(actor, 0);
}

// the pain state's Start: +0xc0 = level time, the path cleared, the pain script (0x00987b78, mode 4), +0x26c = 1; 0
uint32_t Actor_Pain_Start(uint32_t actor) {
    at<uint32_t>(actor, 0xC0) = title_global<uint32_t>(kLevelTime);
    ClearPath(actor);
    at<uint32_t>(actor, 0x254) = 0x00987B78;
    at<uint32_t>(actor, 0x27C) = 4;
    at<uint8_t>(actor, 0x285) = 0;
    at<uint8_t>(actor, 0x26C) = 1;
    return 0;
}

// the noncombat state's Start: the path cleared, +0x28 = 500, +0x2c = level time + 1, +0x34 = level time + 2000
// (first stored as + 501); 0
uint32_t Actor_Noncombat_Start(uint32_t actor) {
    ClearPath(actor);
    at<uint32_t>(actor, 0x28) = 0x1F4;
    at<uint32_t>(actor, 0x2C) = title_global<uint32_t>(kLevelTime) + 1;
    at<uint32_t>(actor, 0x34) = title_global<uint32_t>(kLevelTime) + 0x1F5;
    at<uint32_t>(actor, 0x34) = title_global<uint32_t>(kLevelTime) + 0x7D0;
    return 0;
}

// the anim script to reacquire with: an axis actor's saved script (+0x270, mode +0x274, 1 made 2), else
// 0x00987b88 (mode 2); +0x285 cleared
void Actor_AnimReacquire(uint32_t actor) {
    const uint32_t team = at<uint32_t>(at<uint32_t>(at<uint32_t>(actor, 0), 0x244), 4);
    if (team == 2 && at<uint32_t>(actor, 0x270) != 0) {
        at<uint32_t>(actor, 0x254) = at<uint32_t>(actor, 0x270);
        const uint32_t mode = at<uint32_t>(actor, 0x274);
        at<uint32_t>(actor, 0x27C) = mode == 1 ? 2 : mode;
    } else {
        at<uint32_t>(actor, 0x254) = 0x00987B88;
        at<uint32_t>(actor, 0x27C) = 2;
    }
    at<uint8_t>(actor, 0x285) = 0;
}

// every actor slot cleared, 0x0095ee0c = 0x00987a94 (returned), 0x0095f44c = -1
uint32_t Actor_ClearAll() {
    for (uint32_t slot = kActors; slot < kActors + 0x80; slot += 4) title_global<uint32_t>(slot) = 0;
    const uint32_t value = title_global<uint32_t>(0x00987A94);
    title_global<uint32_t>(0x0095EE0C) = value;
    title_global<uint32_t>(0x0095F44C) = 0xFFFFFFFFu;
    return value;
}

// the first used sentient (+0x5c not negative) from index first whose team (+4) is in the mask; 0
uint32_t Sentient_FromIndexOfTeams(int32_t first, uint32_t mask) {
    const uint32_t base = title_global<uint32_t>(kSentients);
    for (int32_t i = first; i < 0x21; i++) {
        const uint32_t sentient = base + uint32_t(i) * 0x60;
        if (at<int32_t>(sentient, 0x5C) < 0) continue;
        if (mask & (1u << (at<uint32_t>(sentient, 4) & 31))) return sentient;
    }
    return 0;
}

uint32_t Sentient_FirstOfTeams(uint32_t mask) { return Sentient_FromIndexOfTeams(0, mask); }

uint32_t Sentient_NextOfTeams(uint32_t previous, uint32_t mask) {
    const int32_t index = int32_t(previous - title_global<uint32_t>(kSentients)) / 0x60;
    return Sentient_FromIndexOfTeams(index + 1, mask);
}

// adds the entity to the move's touch list (0x0095f450: count +0x88, at most 32, entries +0x8c) once; eax the move
// (as it came for no entity)
uint32_t ActorMove_AddTouchEnt(uint32_t ent, uint32_t eax) {
    if (ent == 0) return eax;
    const uint32_t move = title_global<uint32_t>(0x0095F450);
    const int32_t count = at<int32_t>(move, 0x88);
    if (count == 0x20) return move;
    for (int32_t i = 0; i < count; i++) {
        if (at<uint32_t>(move, 0x8C + uint32_t(i) * 4) == ent) return move;
    }
    at<uint32_t>(move, 0x8C + uint32_t(count) * 4) = ent;
    at<uint32_t>(move, 0x88) += 1;
    return move;
}

// the bad place (32 of 0x28 bytes from 0x0098a574) with the name (a string compare), -1 for none
uint32_t BadPlace_FindByName(uint32_t name) {
    for (uint32_t i = 0; i < 0x20; i++) {
        if (Call(0x0011D820, {0x0098A574 + i * 0x28, name}) & 0xFF) return i;
    }
    return 0xFFFFFFFFu;
}

// the handle (a word at ptr) names a path node
bool PathNode_HandleIsValid(uint32_t handle) {
    return PathNode_FromHandleInTable(handle, title_global<uint32_t>(kPathNodeBlocks)) != 0;
}

// the state may be pushed: none of the five states its row of 0x00830e40 lists (from state 8) is on the stack
// above the bottom slot
bool Actor_IsStatePushAllowed(uint32_t actor, uint32_t state) {
    const int32_t top = at<int32_t>(actor, 0xBC);
    const uint32_t table = (state * 5 - 0x28) * 4 + 0x00830E40;
    for (int32_t i = 1; i <= top; i++) {
        const uint32_t on = at<uint32_t>(actor, 0xA4 + uint32_t(i) * 4);
        for (uint32_t k = 0; k < 5; k++) {
            if (on == title_global<uint32_t>(table + k * 4)) return false;
        }
    }
    return true;
}

// pushes the state when allowed (0x00200150 first, then a push transition, 2); whether it did
bool Actor_PushState(uint32_t actor, uint32_t state) {
    if (!Actor_IsStatePushAllowed(actor, state)) return false;
    CallRegs(0x00200150, {{&X86Context::ecx, state}, {&X86Context::eax, actor}}, {});
    QueueTransition(actor, 2, state);
    at<uint32_t>(actor, 0xBC) += 1;
    at<uint32_t>(actor, 0xA4 + at<uint32_t>(actor, 0xBC) * 4) = state;
    return true;
}

// runs every state slot's Finish (0x00830c2c) from the top down to slot 1, then empties the stack and the queue and
// sets the state; what the merge left in eax
uint32_t Actor_ForceState(uint32_t actor, uint32_t state) {
    while (at<int32_t>(actor, 0x20) > 0) {
        const uint32_t row = at<uint32_t>(actor, at<uint32_t>(actor, 0x20) * 4 + 8) * 9;
        CallRegs(title_global<uint32_t>(0x00830C2C + row * 4),
                 {{&X86Context::eax, row}, {&X86Context::ecx, actor}, {&X86Context::edx, state}}, {});
        at<uint32_t>(actor, 0x20) -= 1;
    }
    at<uint32_t>(actor, 0xA0) = 0;
    at<uint32_t>(actor, 0xBC) = 0;
    const uint32_t eax = QueueTransition(actor, 1, state);
    at<uint32_t>(actor, 0xA4 + at<uint32_t>(actor, 0xBC) * 4) = state;
    return eax;
}

// the suppression slot of the sentient, else the one with the earliest time (+0)
uint32_t Actor_FindSentientSlot(uint32_t actor, uint32_t sentient) {
    uint32_t best = 0, best_off = 0;
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t slot = actor + 0x12A8 + i * 0x18;
        if (at<uint32_t>(slot, 4) == sentient) return i;
        if (at<int32_t>(slot, 0) < at<int32_t>(actor, 0x12A8 + best_off)) best = i, best_off = i * 0x18;
    }
    return best;
}

// runs the actor's (by entity handle) current state's slot 5 callback (0x00830c3c) with 0x0095f704 set to its
// entity; eax as the game leaves it
uint32_t Actor_CallStateSlot5(uint32_t handle) {
    const uint32_t index = handle & 0xFFF;
    if (int32_t(index) >= 0x540) return index;
    if ((handle >> 12) != title_global<uint32_t>(0x0097A96C + index * 8)) return index;
    const uint32_t ent = title_global<uint32_t>(0x0097A968 + index * 8);
    if (ent == 0) return 0;
    const uint32_t actor = at<uint32_t>(ent, 0x240);
    if (actor == 0) return ent;
    title_global<uint32_t>(0x0095F704) = at<uint32_t>(actor, 0);
    const uint32_t top = at<uint32_t>(actor, 0x20);
    const uint32_t row = at<uint32_t>(actor, top * 4 + 8) * 9;
    const uint32_t eax = CallRegs(title_global<uint32_t>(0x00830C3C + row * 4),
                                  {{&X86Context::eax, row}, {&X86Context::ecx, actor}, {&X86Context::edx, top}}, {});
    title_global<uint32_t>(0x0095F704) = 0;
    return eax;
}

// a Touch: the actor's path is cleared when the toucher is the entity it is moving to (+0x39c) and that entity has
// +0x23c; eax as the game leaves it
uint32_t Actor_DefaultTouch(uint32_t actor, uint32_t other) {
    const uint32_t number = at<uint32_t>(other, 0x224);
    const uint32_t target = at<uint32_t>(actor, 0x39C);
    if (number != target) return number;
    const uint32_t ent = HandleEnt(target);
    const uint32_t value = at<uint32_t>(ent, 0x23C);
    if (value == 0) return 0;
    return ClearPath(actor);
}

// the cover state's NodeClaimRevoked: the claimed node released; a cover actor (top state 1) is set to cover again; 1
uint32_t Actor_Cover_NodeClaimRevoked(uint32_t actor) {
    ReleaseClaimedNode(actor);
    if (at<uint32_t>(actor, 0xA4 + at<uint32_t>(actor, 0xBC) * 4) == 1) {
        QueueTransition(actor, 1, 1);
        at<uint32_t>(actor, 0xA4 + at<uint32_t>(actor, 0xBC) * 4) = 1;
    }
    return 1;
}

// the exposed state's NodeClaimRevoked: the claimed node released, the path cleared; an exposed actor (bottom state
// 2) in substate 0xd3 (+0x28) starts to reacquire (mode 1); 1
uint32_t Actor_Exposed_NodeClaimRevoked(uint32_t actor) {
    ReleaseClaimedNode(actor);
    ClearPath(actor);
    if (at<uint32_t>(actor, 0xA4) == 2 && at<uint32_t>(actor, 0x28) == 0xD3) {
        CallRegs(0x00201380, {{&X86Context::eax, 1}, {&X86Context::ebx, at<uint32_t>(actor, 0) + 0x140},
                              {&X86Context::esi, actor}, {&X86Context::edi, actor}, {&X86Context::ebp, 0}}, {});
    }
    return 1;
}

// the cover state's Pain: an allied actor hurt by other than an ally marks its claimed node (+0x48) unusable for its
// team for 5 s; eax as the game leaves it
uint32_t Actor_Cover_Pain(uint32_t actor, uint32_t attacker) {
    const uint32_t sentient = at<uint32_t>(actor, 4);
    if (at<uint32_t>(sentient, 4) != 1) return sentient;
    const uint32_t by = at<uint32_t>(attacker, 0x244);
    if (by != 0 && at<uint32_t>(by, 4) == 1) return sentient;
    if (!PathNode_HandleIsValid(sentient + 0x48)) return 0;
    const uint32_t until = title_global<uint32_t>(kLevelTime) + 0x1388;
    const uint32_t s = at<uint32_t>(actor, 4);
    const uint32_t node = PathNode_FromHandleInTable(s + 0x48, title_global<uint32_t>(kPathNodeBlocks));
    at<uint32_t>(node, at<uint32_t>(s, 4) * 4 + 0x14) = until;
    return node;
}

// the sentient's claimed node (+0x48) becomes the handle (its low word): the old node is unclaimed (0x002ba1c0),
// the new one claimed (0x002ba360); eax as the game leaves it
uint32_t Sentient_SetClaimedNode(uint32_t sentient, uint32_t handle, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    const uint16_t word = uint16_t(handle);
    if (word == at<uint16_t>(sentient, 0x48)) return eax;
    const uint32_t slot = sentient + 0x48;
    const uint32_t blocks = title_global<uint32_t>(kPathNodeBlocks);
    const uint32_t edi = (ctx.edi & 0xFFFF0000u) | word;
    uint32_t node = PathNode_FromHandleInTable(slot, blocks);
    if (node != 0) {
        CallRegs(0x002BA1C0, {{&X86Context::eax, node}, {&X86Context::edx, node}, {&X86Context::ebx, sentient},
                              {&X86Context::esi, slot}, {&X86Context::edi, edi}}, {});
    }
    at<uint16_t>(slot, 0) = word;
    node = PathNode_FromHandleInTable(slot, title_global<uint32_t>(kPathNodeBlocks));
    if (node == 0) return 0;
    return CallRegs(0x002BA360, {{&X86Context::eax, sentient}, {&X86Context::ecx, node}, {&X86Context::ebx, sentient},
                                 {&X86Context::esi, slot}, {&X86Context::edi, edi}}, {});
}

// the path node is free for the sentient: not claimed by another (+4) within its time (+8), and no other axis
// sentient (team mask 4) has it as its goal node (+0x50)
bool PathNode_IsAvailableFor(uint32_t node, uint32_t sentient) {
    if (at<uint32_t>(node, 4) != sentient && int32_t(title_global<uint32_t>(kLevelTime)) <= at<int32_t>(node, 8))
        return false;
    for (uint32_t s = Sentient_FirstOfTeams(4); s != 0; s = Sentient_NextOfTeams(s, 4)) {
        if (s != sentient && at<uint16_t>(node, 0) == at<uint16_t>(s, 0x50)) return false;
    }
    return true;
}

// the sentient claims its goal node (+0x50) when it differs from the claimed one and is available; eax as the game
// leaves it
uint32_t Sentient_ClaimGoalNode(uint32_t sentient, uint32_t eax) {
    const uint16_t claimed = at<uint16_t>(sentient, 0x48);
    if (claimed == at<uint16_t>(sentient, 0x50)) return (eax & 0xFFFF0000u) | claimed;
    const uint32_t goal = sentient + 0x50;
    const uint32_t node = PathNode_FromHandleInTable(goal, title_global<uint32_t>(kPathNodeBlocks));
    if (node == 0) return 0;
    const uint32_t free = CallRegs(0x002B1240, {{&X86Context::eax, node}, {&X86Context::ebx, node}}, {sentient});
    if (free == 0) return 0;
    const uint32_t handle = at<uint16_t>(goal, 0);
    t_ctx->ecx = handle;
    return Call(kSetClaimedNode, {sentient, handle});
}

// whether the actor's cover at the node still holds against the threat (0x002038b0, which may change the node
// argument); +0x820 = the node argument when it does, else 0; 1
uint32_t Actor_UpdateCoverValidity(uint32_t actor, uint32_t threat, uint32_t node_arg) {
    const uint32_t ok = CallRegs(0x002038B0, {{&X86Context::eax, title_global<uint32_t>(node_arg)}, {&X86Context::edx, actor}},
                                 {threat, node_arg});
    at<uint32_t>(actor, 0x820) = ok != 0 ? title_global<uint32_t>(node_arg) : 0;
    return 1;
}

// the point the path looks ahead to: origin + the path's direction (+0x39c) times the lookahead distance (+0x3b0),
// capped at 0x0083eb3c; none for a path of one point or with flag 1 (+0x3bc)
bool Path_GetLookaheadPoint(uint32_t path, uint32_t out, uint32_t origin) {
    if (at<int16_t>(path, 0x380) <= 1 || (at<uint8_t>(path, 0x3BC) & 1)) return false;
    const float d = at<float>(path, 0x3B0);
    const float cap = g(0x0083EB3C);
    if (d > cap) {
        float x = at<float>(path, 0x39C) * cap;
        x = x + at<float>(origin, 0);
        at<float>(out, 0) = x;
        float y = at<float>(path, 0x3A0) * cap;
        y = y + at<float>(origin, 4);
        at<float>(out, 4) = y;
        SetXmmScalar(0, Bits(cap));
        SetXmmScalar(1, Bits(y));
    } else {
        float x = at<float>(path, 0x39C) * d;
        x = x + at<float>(origin, 0);
        at<float>(out, 0) = x;
        float y = at<float>(path, 0x3A0) * d;
        y = y + at<float>(origin, 4);
        at<float>(out, 4) = y;
        SetXmmScalar(0, Bits(y));
        SetXmmScalar(1, Bits(d));
    }
    return true;
}

// the path no longer leads to the goal: its end (+0x390) is farther than the distance (+ 1) from it, or it is a
// partial path (flag 4) with no more than a quarter of its points left
bool Path_IsStale(uint32_t path, uint32_t goal, float distance) {
    const float dz = at<float>(path, 0x398) - at<float>(goal, 8);
    const float dy = at<float>(path, 0x394) - at<float>(goal, 4);
    const float dx = at<float>(path, 0x390) - at<float>(goal, 0);
    const float zz = dz * dz;
    const float yy = dy * dy;
    const float xx = dx * dx;
    const float limit = distance + g(0x0083EB88);
    float sum = zz + yy;
    sum = sum + xx;
    SetXmmScalar(0, Bits(limit));
    SetXmmScalar(1, Bits(xx));
    SetXmmScalar(2, Bits(yy));
    SetXmmScalar(3, Bits(sum));
    if (sum > limit) return true;
    if (!(at<uint8_t>(path, 0x3BC) & 4)) return false;
    return int32_t(at<int16_t>(path, 0x380)) * 4 <= int32_t(at<int16_t>(path, 0x382));
}

// Actor_FindNearbyActor, then the script to run standing (mode 7): as given when not making way (+0x1390), else
// walk (0x00987be8) at a speed of at least 1; eax and ecx as the game leaves them
uint32_t Actor_AnimStationary(uint32_t actor, uint32_t script) {
    CallRegs(0x00202F10, {{&X86Context::eax, actor}, {&X86Context::ebx, actor}}, {});
    t_ctx->ecx = 0;
    uint32_t eax = at<uint32_t>(actor, 0x1390);
    if (eax != 0) {
        const float x = at<float>(actor, 0x2A0), y = at<float>(actor, 0x2A4);
        const float xx = x * x;
        const float yy = y * y;
        const float one = g(0x0083EB20);
        const float speed = xx + yy;
        SetXmmScalar(0, Bits(one));
        SetXmmScalar(1, Bits(yy));
        SetXmmScalar(2, Bits(speed));
        eax = one > speed ? script : 0x00987BE8;
        script = eax;
    }
    at<uint32_t>(actor, 0x254) = script;
    at<uint32_t>(actor, 0x27C) = 7;
    at<uint8_t>(actor, 0x285) = 0;
    return eax;
}

// the orientation from a direction (vectoangles, 0x002a0850): out +4 = the pitch, out +8 and +0xc = the yaw plus the
// offset, each through a 16-bit angle (ANGLE2SHORT and back); xmm0..xmm3 and eax, ecx as the game leaves them
void Actor_SetOrientFromDir(uint32_t out, uint32_t dir, float offset) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    ctx.esp -= 0x10;
    const uint32_t angles = entry - 0x0C;
    CallRegs(0x002A0850, {{&X86Context::edi, angles}, {&X86Context::esi, dir}}, {});
    ctx.esp = entry;
    const float k = g(0x0083EBD8);
    float yaw = at<float>(angles, 4) + offset;
    const float pitch_scaled = at<float>(angles, 0) * k;
    yaw = yaw * k;
    const uint32_t pitch_short = uint32_t(sse_cvtt(pitch_scaled)) & 0xFFFF;
    const float c = g(0x0083EBD4);
    const uint32_t yaw_short = uint32_t(sse_cvtt(yaw)) & 0xFFFF;
    float pitch_out = float(int32_t(pitch_short));
    float yaw_out = float(int32_t(yaw_short));
    yaw_out = yaw_out * c;
    pitch_out = pitch_out * c;
    at<float>(out, 4) = pitch_out;
    at<float>(out, 8) = yaw_out;
    at<float>(out, 0x0C) = yaw_out;
    SetXmmScalar(0, Bits(yaw_out));
    SetXmmScalar(1, Bits(k));
    SetXmmScalar(2, Bits(c));
    ctx.xmm[3].f[0] = pitch_out;
    ctx.eax = pitch_short;
    ctx.ecx = yaw_short;
}

// the desired angles (+0x100 pitch, +0x104 yaw) through 16-bit angles, then the turn toward them (0x002a2af0: the
// angles {pitch, yaw, 0}, +0x108; esi +0x120, edi +0x114); eax as the game leaves it
uint32_t Actor_SetDesiredAngles(uint32_t actor, float pitch, float yaw) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const float k = g(0x0083EBD8);
    const float c = g(0x0083EBD4);
    const float p_scaled = pitch * k;
    float p = float(int32_t(uint32_t(sse_cvtt(p_scaled)) & 0xFFFF));
    p = p * c;
    at<float>(actor, 0x100) = p;
    const float y_scaled = yaw * k;
    float y = float(int32_t(uint32_t(sse_cvtt(y_scaled)) & 0xFFFF));
    y = y * c;
    at<float>(actor, 0x104) = y;
    ctx.esp -= 0x0C;
    const uint32_t angles = ctx.esp;
    title_global<float>(angles) = p;
    title_global<float>(angles + 4) = y;
    title_global<float>(angles + 8) = 0.0f;
    ctx.esp -= 8;  // esi, edi
    X86Xmm& x0 = ctx.xmm[0];
    x0.u[0] = 0, x0.u[1] = 0, x0.u[2] = 0, x0.u[3] = 0;
    SetXmmScalar(1, Bits(k));
    SetXmmScalar(2, Bits(c));
    const uint32_t eax = CallRegs(0x002A2AF0, {{&X86Context::eax, angles}, {&X86Context::esi, actor + 0x120},
                                               {&X86Context::edi, actor + 0x114}}, {angles, actor + 0x108});
    ctx.esp = entry;
    return eax;
}

// the actor's defaults: the ranges and times its fields start with, states 5 in slot 0 and on the stack; xmm0 zeroed
void Actor_InitDefaults(uint32_t actor) {
    at<uint32_t>(actor, 0x828) = title_global<uint32_t>(0x0083EB94);
    at<uint32_t>(actor, 0x82C) = title_global<uint32_t>(0x0083ECEC);
    at<uint32_t>(actor, 0x824) = title_global<uint32_t>(0x0083EB24);
    at<uint32_t>(actor, 0x7A4) = title_global<uint32_t>(0x0083EBE8);
    at<uint32_t>(actor, 0x7B8) = title_global<uint32_t>(0x00830BF0);
    at<uint32_t>(actor, 0x7BC) = title_global<uint32_t>(0x0083EC84);
    at<uint32_t>(actor, 0x08) = 5;
    at<uint32_t>(actor, 0xA4) = 5;
    at<uint32_t>(actor, 0x130C) = title_global<uint32_t>(0x0083ECA4);
    at<uint32_t>(actor, 0x830) = 0x7D0;
    at<uint32_t>(actor, 0x268) = 2;
    at<uint32_t>(actor, 0x12C) = 1;
    at<uint32_t>(actor, 0x140) = 0;
    at<uint32_t>(actor, 0x7EC) = 0x4E20;
    at<uint32_t>(actor, 0x1308) = 0x1388;
    at<uint32_t>(actor, 0x7B0) = 0xFFFFFFFBu;
    at<uint32_t>(actor, 0x7B4) = 0xFFFFFFFFu;
    at<uint32_t>(actor, 0x15C) = 0;
    at<float>(actor, 0x158) = 0.0f;
    X86Xmm& x = t_ctx->xmm[0];
    x.u[0] = 0, x.u[1] = 0, x.u[2] = 0, x.u[3] = 0;
}

// a path node's constructor: its fields cleared, its four strings (+8..+0x14) constructed (0x0011d5d0, thiscall);
// xmm0 zeroed
void PathNode_Construct(uint32_t node) {
    X86Context& ctx = *t_ctx;
    Pushed edi(ctx.edi);
    at<uint32_t>(node, 0) = 0;
    at<uint16_t>(node, 4) = 0;
    for (uint32_t off = 8; off <= 0x14; off += 4)
        CallRegs(0x0011D5D0, {{&X86Context::ecx, node + off}, {&X86Context::edi, 0}}, {0});
    at<uint32_t>(node, 0x18) = 0;
    at<float>(node, 0x28) = 0.0f;
    at<float>(node, 0x2C) = 0.0f;
    for (uint32_t off = 0x30; off <= 0x3A; off += 2) at<uint16_t>(node, off) = 0;
    at<uint32_t>(node, 0x3C) = 0;
    at<float>(node, 0x24) = 0.0f;
    at<float>(node, 0x20) = 0.0f;
    at<float>(node, 0x1C) = 0.0f;
    X86Xmm& x = ctx.xmm[0];
    x.u[0] = 0, x.u[1] = 0, x.u[2] = 0, x.u[3] = 0;
}

// the bad places (32 of 0x28 bytes from 0x0098a570: +4 expiry time, +8 kind byte, +9 team byte, +0xc the area)
// whose time has come: an area kind (1) is taken out of the path nodes (0x002d0db0), the kind cleared and the name
// (+4, a script string) released (0x0011d660); eax as the game's loop leaves it
uint32_t G_ExpireBadPlaces(uint32_t eax) {
    X86Context& ctx = *t_ctx;
    Pushed esi(ctx.esi);
    Pushed edi(ctx.edi);
    for (uint32_t p = 0x0098A579; p < 0x0098A579 + 0x20 * 0x28; p += 0x28) {
        const uint8_t kind = title_global<uint8_t>(p - 1);
        eax = (eax & ~0xFFu) | kind;
        if (kind == 0) continue;
        eax = title_global<uint32_t>(kLevelTime);
        if (int32_t(eax) < title_global<int32_t>(p - 9)) continue;
        eax = uint32_t(kind) - 1;
        if (kind == 1)
            eax = Call(0x002D0DB0, {title_global<uint32_t>(kPathNodeBlocks), p + 3, title_global<uint8_t>(p), 0xFFFFFFFFu});
        title_global<uint8_t>(p - 1) = 0;
        eax = CallRegs(0x0011D660, {{&X86Context::eax, eax}, {&X86Context::ecx, p - 5}}, {});
    }
    return eax;
}

// the walk script (+0x254): script within 200 ms of +0x798 (when set), else g_animScript_walk (0x00987be8); mode 1
// (+0x27c), +0x285 cleared
void Actor_AnimWalk(uint32_t actor, uint32_t script) {
    const uint32_t since = at<uint32_t>(actor, 0x798);
    const bool recent = since != 0 && Wrap(since - title_global<uint32_t>(kLevelTime)) < 0xC8;
    at<uint32_t>(actor, 0x254) = recent ? script : 0x00987BE8;
    at<uint32_t>(actor, 0x27C) = 1;
    at<uint8_t>(actor, 0x285) = 0;
}

// Actor_AnimWalk when the actor is not moving (+0x1390), else as Actor_AnimMoveRun
void Actor_AnimMoveWalk(uint32_t actor, uint32_t script) {
    if (at<uint32_t>(actor, 0x1390) == 0) return Actor_AnimWalk(actor, script);
    Actor_AnimMoveRun(actor, script);
}

// collapses the queued state transitions (+0xa0 count, {kind, state} from +0x38) by the merge table (0x00830e00, 4
// by 4: the next to last kind, the last): -1 stops, 0 drops both, else the pair becomes one; with no state stack
// (+0x2d0) one is kept
void Actor_MergeStateTransitions(uint32_t actor) {
    if (at<int32_t>(actor, 0xA0) < 2) return;
    int32_t n;
    do {
        if (at<uint32_t>(actor, 0x2D0) == 0) {
            at<uint32_t>(actor, 0xA0) = 1;
            return;
        }
        n = at<int32_t>(actor, 0xA0);
        const uint32_t first = actor + uint32_t(n) * 8 + 0x28;  // the next to last
        const uint32_t merged =
            title_global<uint32_t>((at<uint32_t>(first, 0) * 4 + at<uint32_t>(first, 8)) * 4 + 0x00830E00);
        if (merged == 0xFFFFFFFFu) return;
        if (merged == 0) {
            n -= 2;
        } else {
            at<uint32_t>(first, 0) = merged;
            at<uint32_t>(first, 4) = at<uint32_t>(first, 0x0C);
            n = at<int32_t>(actor, 0xA0) - 1;
        }
        at<int32_t>(actor, 0xA0) = n;
    } while (n >= 2);
}

// removes every 0x18-byte row (count +0x78) whose first or second pointer points at the entity, the last row moved
// into its place; eax and edx as the game's last scan leaves them
void ActorBlockList_RemoveEntity(uint32_t list, uint32_t ent) {
    X86Context& ctx = *t_ctx;
    for (;;) {
        const int32_t n = at<int32_t>(list, 0x78);
        int32_t i = 0;
        uint32_t row = list;
        for (; i < n; i++, row += 0x18) {
            const uint32_t a = at<uint32_t>(row, 0), b = at<uint32_t>(row, 4);
            if ((a != 0 && at<uint32_t>(a, 0) == ent) || (b != 0 && at<uint32_t>(b, 0) == ent)) break;
        }
        if (i >= n) {
            ctx.eax = row;
            ctx.edx = uint32_t(i);
            return;
        }
        const uint32_t last = list + uint32_t(n) * 0x18 - 0x18;
        for (uint32_t k = 0; k < 0x18; k += 4) at<uint32_t>(row, k) = at<uint32_t>(last, k);
        at<uint32_t>(list, 0x78) -= 1;
    }
}

// the enemy's score by distance: (k - d)^2 * 0.00125 minus the ms since it was last seen (0 while visible), rounded
// toward zero; 0 beyond k (0x0083ecc8) or when the actor's entity has flag 0x10000000
uint32_t Actor_ScoreEnemyByDistance(uint32_t sentient, uint32_t actor, float distance) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = at<uint32_t>(actor, 0);
    if (ent != 0 && (at<uint32_t>(ent, 0x2A4) & 0x10000000)) return 0;
    const float range = g(0x0083ECC8);
    SetXmmScalar(0, Bits(range));
    if (distance >= range) return 0;
    const int32_t index = int32_t(sentient - title_global<uint32_t>(kSentients)) / 0x60;
    const uint32_t record = actor + uint32_t(index) * 0x50;
    const uint32_t since = at<uint8_t>(record, 0x850) ? 0 : title_global<uint32_t>(kLevelTime) - at<uint32_t>(record, 0x868);
    const float left = range - distance;
    float score = left * left;
    score = score * g(0x00831008);
    const float seen = float(int32_t(since));
    score = score - seen;
    score = score + g(0x0083EB24);
    SetXmmScalar(0, Bits(seen));
    SetXmmScalar(1, Bits(score));
    ctx.ecx = since;
    return uint32_t(sse_cvtt(score));
}

// the lmg state's Start: with an lmg (weapon def class 3, +0x98) in hand the substate becomes 0x2bc (unless it is
// 0x2be) with its times; 0, else the state to go to (2 with an enemy, +0x3c of the sentient, else 5)
uint32_t Actor_Lmg_Start(uint32_t actor) {
    if (actor != 0 && at<uint32_t>(actor, 0) != 0) {
        const uint32_t weapon = CallRegs(0x002ACB00, {{&X86Context::esi, at<uint32_t>(actor, 0xF0)}, {&X86Context::ecx, actor},
                                                      {&X86Context::edi, actor}}, {}) & 0xFF;
        const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(0x0095F4D8) + weapon * 4);
        if (def != 0 && at<uint32_t>(def, 0x98) == 3) {
            if (at<uint32_t>(actor, 0x28) != 0x2BE) {
                at<uint32_t>(actor, 0x28) = 0x2BC;
                at<uint32_t>(actor, 0x2C) = title_global<uint32_t>(kLevelTime) + 1;
                at<uint32_t>(actor, 0x34) = title_global<uint32_t>(kLevelTime) + 0x1F5;
            }
            return 0;
        }
    }
    return at<uint32_t>(at<uint32_t>(actor, 4), 0x3C) != 0 ? 2 : 5;
}

// adds the actor's move (+0x75c, +0x760, times 0x0083ebf8) to the current history slot (+0x1394, 8 bytes each from
// +0x1398), on every tenth frame advancing to a new slot (Actor_AdvanceMoveHistory) first; eax as the game leaves it
uint32_t Actor_RecordMoveHistory(uint32_t actor) {
    const int32_t frame = int32_t(title_global<uint32_t>(kLevelTime)) / title_global<int32_t>(0x008DDA9C);
    const float k = g(0x0083EBF8);
    uint32_t eax;
    float y;
    if (frame % 10 != 0) {
        const uint32_t x_at = actor + at<uint32_t>(actor, 0x1394) * 8 + 0x1398;
        float x = at<float>(actor, 0x75C) * k;
        x = x + title_global<float>(x_at);
        title_global<float>(x_at) = x;
        eax = actor + at<uint32_t>(actor, 0x1394) * 8 + 0x139C;
        y = at<float>(actor, 0x760) * k;
        y = y + title_global<float>(eax);
        title_global<float>(eax) = y;
    } else {
        eax = CallRegs(0x001FB8B0, {{&X86Context::eax, actor}, {&X86Context::ebx, actor}}, {});
        const float x = at<float>(actor, 0x75C) * k;
        at<float>(actor, at<uint32_t>(actor, 0x1394) * 8 + 0x1398) = x;
        y = at<float>(actor, 0x760) * k;
        at<float>(actor, at<uint32_t>(actor, 0x1394) * 8 + 0x139C) = y;
    }
    SetXmmScalar(0, Bits(k));
    SetXmmScalar(1, Bits(y));
    return eax;
}

// an event from the entity (by its number, +0x224) is worth noticing: it has a sentient the actor's record of which
// has a future +0x1c, or no +0x18 time, or one 2 s old or more
bool Actor_IsEventWorthNoticing(uint32_t ent, uint32_t actor) {
    const uint32_t from = HandleEnt(at<uint32_t>(ent, 0x224));
    if (from == 0) return false;
    const uint32_t record = SentientRecord(actor, at<uint32_t>(from, 0x244));
    const uint32_t time = title_global<uint32_t>(kLevelTime);
    if (at<int32_t>(record, 0x1C) > int32_t(time)) return true;
    const int32_t seen = at<int32_t>(record, 0x18);
    if (seen <= 0) return true;
    return Wrap(time - uint32_t(seen)) >= 0x7D0;
}

// the exposed state's reacquire: in mode 1 with the enemy's record (+0x86c) still in the future the actor goes to
// cover (set transition 1); then substate 0xca with its times; eax as the game leaves it
uint32_t Actor_Exposed_StartReacquire(uint32_t actor, uint32_t mode) {
    if (mode == 1) {
        const uint32_t enemy = at<uint32_t>(at<uint32_t>(actor, 4), 0x3C);
        if (at<int32_t>(SentientRecord(actor, enemy), 0x1C) > int32_t(title_global<uint32_t>(kLevelTime))) {
            QueueTransition(actor, 1, 1);
            at<uint32_t>(actor, 0xA4 + at<uint32_t>(actor, 0xBC) * 4) = 1;
        }
    }
    at<uint32_t>(actor, 0x28) = 0xCA;
    const uint32_t eax = title_global<uint32_t>(kLevelTime) + 1;
    at<uint32_t>(actor, 0x2C) = eax;
    at<uint32_t>(actor, 0x34) = title_global<uint32_t>(kLevelTime) + 0x1F5;
    return eax;
}

// the path is longer than the distance: a partial path (+0x386), or the distances left (+0x3b8, +0x3b0, the last
// leg +0x3c8 and each point's +0x14 back from point +0x388) add up past it; xmm0 and xmm2 as the game leaves them
bool Path_IsLongerThan(uint32_t path, float distance) {
    X86Context& ctx = *t_ctx;
    if (at<uint16_t>(path, 0x386) != 0) return true;
    float sum = at<float>(path, 0x3B8) + at<float>(path, 0x3B0);
    SetXmmScalar(0, Bits(sum));
    if (sum > distance) return true;
    const int16_t point = at<int16_t>(path, 0x388);
    if (point == 0) return false;
    int32_t i = int32_t(point) - 1;
    if (i == int32_t(at<int16_t>(path, 0x380)) - 2) {
        sum = at<float>(path, 0x3C8) + sum;
        SetXmmScalar(2, Bits(sum));
        SetXmmScalar(0, Bits(sum));
        if (sum > distance) return true;
        i--;
    }
    for (; i >= 0; i--) {
        sum = sum + at<float>(path, uint32_t(i) * 0x1C + 0x14);
        ctx.xmm[0].f[0] = sum;
        if (sum > distance) return true;
    }
    return false;
}

// a free sentient (+0x5c -1), else the oldest freed one (the largest negative +0x5c), cleared with +0x5c = level
// time; 0 when none
uint32_t Sentient_Alloc() {
    const uint32_t base = title_global<uint32_t>(kSentients);
    int32_t pick = -1;
    int32_t best = INT32_MIN;
    for (int32_t i = 0; i < 0x21; i++) {
        const int32_t v = at<int32_t>(base, uint32_t(i) * 0x60 + 0x5C);
        if (v == -1) {
            pick = i;
            break;
        }
        if (v < 0 && v > best) pick = i, best = v;
    }
    if (pick < 0) return 0;
    const uint32_t off = uint32_t(pick) * 0x60;
    for (uint32_t i = 0; i < 0x60; i += 4) at<uint32_t>(base, off + i) = 0;
    at<uint32_t>(title_global<uint32_t>(kSentients), off + 0x5C) = title_global<uint32_t>(kLevelTime);
    t_ctx->ecx = 0;
    return title_global<uint32_t>(kSentients) + off;
}

// an actor spawner's entity fields; +0x370 = 1 unless the spawner's class string (0x0098b5d0, made once from
// 0x0083ae84 by 0x00292fe0) is one of the classes listed at 0x00985424 (count 0x00985420); 1
uint32_t Actor_InitSpawner(uint32_t ent) {
    const uint8_t guard = title_global<uint8_t>(0x0098B5D4);
    at<uint32_t>(ent, 0x2A8) = 0;
    at<uint32_t>(ent, 0x134) = 0;
    at<uint32_t>(ent, 0xD4) = 1;
    at<uint8_t>(ent, 0) = 0x0C;
    at<uint32_t>(ent, 0x2F0) = 0xFFFFFFFFu;
    at<uint32_t>(ent, 0x3B4) = 0;
    uint32_t name;
    if (!(guard & 1)) {
        const uint32_t flags = title_global<uint32_t>(0x0098B5D4) | 1;
        title_global<uint32_t>(0x0098B5D4) = flags;
        name = CallRegs(0x00292FE0, {{&X86Context::eax, flags}, {&X86Context::edx, 0x0083AE84}, {&X86Context::ebx, 1},
                                     {&X86Context::edi, 0}, {&X86Context::esi, ent}}, {});
        title_global<uint32_t>(0x0098B5D0) = name;
    } else {
        name = title_global<uint32_t>(0x0098B5D0);
    }
    if (at<uint32_t>(ent, 0x370) == 0) {
        at<uint32_t>(ent, 0x370) = 1;
        const int32_t n = title_global<int32_t>(0x00985420);
        for (int32_t i = 0; i < n; i++) {
            if (title_global<uint32_t>(0x00985424 + uint32_t(i) * 8) == name) {
                at<uint32_t>(ent, 0x370) = 0;
                break;
            }
        }
    }
    return 1;
}

// the set suppression slots' planes: {+8, +0xc} into the pairs at pairs, +0x10 into dists; the count
uint32_t Actor_GetBoundaryPlanes(uint32_t actor, uint32_t pairs, uint32_t dists) {
    uint32_t n = 0;
    for (uint32_t slot = actor + 0x12A8; slot < actor + 0x1308; slot += 0x18) {
        if (at<uint32_t>(slot, 0) == 0) continue;
        at<uint32_t>(pairs, n * 8) = at<uint32_t>(slot, 8);
        at<uint32_t>(pairs, n * 8 + 4) = at<uint32_t>(slot, 0x0C);
        at<uint32_t>(dists, n * 4) = at<uint32_t>(slot, 0x10);
        n++;
    }
    return n;
}

// the exposed state's Finish: the claimed node (+0x48 of the sentient) is released, except when going to cover (1)
// from a cover node (type +0x28 in 2..12); eax as the game leaves it
uint32_t Actor_Exposed_Finish(uint32_t actor, uint32_t next) {
    const uint32_t sentient = at<uint32_t>(actor, 4);
    const uint32_t handle = sentient + 0x48;
    const uint32_t node = PathNode_FromHandleInTable(handle, title_global<uint32_t>(kPathNodeBlocks));
    if (node == 0) return handle;
    uint32_t eax = handle;
    if (next == 1) {
        eax = PathNode_FromHandleInTable(handle, title_global<uint32_t>(kPathNodeBlocks));
        if ((1u << (at<uint32_t>(eax, 0x28) & 31)) & 0x1FFC) return eax;
    }
    const uint32_t value = node & 0xFFFF0000u;
    return CallRegs(kSetClaimedNode, {{&X86Context::eax, eax}}, {sentient, value});
}

// a new actor (0x1400 bytes) from the spawner's pool (0x0028c0f0 on the spawner 0x0095f638 +0x38 of index, 0..98)
// or Z_Malloc (0x00042c50), cleared, put in the first free actor slot (its index +0x1382, else -1), +0x1360 = level
// time, Actor_InitDefaults; 0 when none
uint32_t Actor_Alloc(uint32_t index) {
    uint32_t actor = 0;
    if (index != 0xFFFFFFFFu) {
        const uint32_t pool = int32_t(index) >= 0 && int32_t(index) < 0x63
                                  ? at<uint32_t>(title_global<uint32_t>(0x0095F638), index * 4 + 0x38) : 0;
        actor = CallRegs(0x0028C0F0, {{&X86Context::ecx, pool}, {&X86Context::eax, pool}}, {0x10, 0x1400});
    }
    if (actor == 0) actor = Call(0x00042C50, {0x10, 0x1400});
    t_ctx->edx = actor;
    if (actor == 0) return 0;
    for (uint32_t i = 0; i < 0x1400; i += 4) at<uint32_t>(actor, i) = 0;
    at<uint16_t>(actor, 0x1382) = 0xFFFF;
    for (uint32_t i = 0; i < 0x20; i++) {
        if (title_global<uint32_t>(kActors + i * 4) != 0) continue;
        title_global<uint32_t>(kActors + i * 4) = actor;
        at<uint16_t>(actor, 0x1382) = uint16_t(i);
        break;
    }
    at<uint32_t>(actor, 0x1360) = title_global<uint32_t>(kLevelTime);
    Actor_InitDefaults(actor);
    t_ctx->ecx = 0;
    return actor;
}

// stops the actor's anim script: its callback (+0x250, +0xc) with the entity number, the script thread (+0x24c, a
// thread handle) flagged 0x4c and notified (0x0097a710), the handle cleared; eax as the game leaves it
uint32_t Actor_StopAnimScript(uint32_t actor) {
    uint32_t eax = at<uint32_t>(actor, 0x250);
    if (eax != 0 && at<uint32_t>(eax, 0x0C) != 0) {
        const uint32_t ent = at<uint32_t>(actor, 0);
        const uint32_t number = at<uint32_t>(ent, 0x224);
        CallRegs(at<uint32_t>(eax, 0x0C), {{&X86Context::eax, eax}, {&X86Context::ecx, ent}, {&X86Context::edx, number}}, {number});
    }
    const uint32_t handle = at<uint32_t>(actor, 0x24C);
    if (handle == 0) return 0;
    const uint32_t index = handle & 0xFF;
    if ((handle >> 8) == title_global<uint32_t>(0x008DD22C + index * 8)) {
        const uint32_t thread = title_global<uint32_t>(0x008DD228 + index * 8);
        if (thread != 0) at<uint32_t>(thread, 0x10) |= 0x4C;
    }
    eax = CallReg(&X86Context::esi, at<uint32_t>(actor, 0), 0x002B75C0, {title_global<uint32_t>(0x0097A710)});
    at<uint32_t>(actor, 0x24C) = 0;
    return eax;
}

// the actor's movement fields (+0x290..+0x3bf) cleared and set from its entity: the entity number, the mover flags
// 0x2820011, the player's number (0x0095f534 +8), the entity's bounds (+0xe0, +0xf0); eax and ecx as the game leaves
// them, xmm0 zeroed
void Actor_InitPhysics(uint32_t actor) {
    X86Context& ctx = *t_ctx;
    for (uint32_t i = 0; i < 0x130; i += 4) at<uint32_t>(actor, 0x290 + i) = 0;
    at<uint32_t>(actor, 0x2D4) = at<uint32_t>(at<uint32_t>(actor, 0), 0x224);
    at<uint32_t>(actor, 0x310) = 0x02820011;
    at<uint32_t>(actor, 0x2D8) = 0;
    at<uint32_t>(actor, 0x2E0) = 1;
    at<uint32_t>(actor, 0x2D0) = 1;
    at<uint32_t>(actor, 0x39C) = 0;
    at<uint32_t>(actor, 0x2B0) = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F534), 8), 0x224);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(actor, 0x2F0 + i) = at<uint32_t>(at<uint32_t>(actor, 0), 0xE0 + i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(actor, 0x300 + i) = at<uint32_t>(at<uint32_t>(actor, 0), 0xF0 + i);
    X86Xmm& x = ctx.xmm[0];
    x.u[0] = 0, x.u[1] = 0, x.u[2] = 0, x.u[3] = 0;
    ctx.ecx = at<uint32_t>(actor, 0);
    ctx.eax = at<uint32_t>(ctx.ecx, 0xF8);
}

// the actor's entity's sight vectors (+0x430 = 0x0082eed0 four times, +0x440 its sign flipped by the mask
// 0x0082e0b0) and its sentient records' +0x10 times (+0x860) cleared, +0x844 cleared; xmm0 and xmm1 as the game
// leaves them
uint32_t Actor_ResetSentientInfo(uint32_t actor) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = at<uint32_t>(actor, 0);
    const uint32_t v = title_global<uint32_t>(0x0082EED0);
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(ent, 0x430 + i) = v;
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = at<uint32_t>(ent, 0x430 + i * 4);
        ctx.xmm[1].u[i] = title_global<uint32_t>(0x0082E0B0 + i * 4) ^ ctx.xmm[0].u[i];
    }
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(ent, 0x440 + i * 4) = ctx.xmm[1].u[i];
    ctx.edx = ctx.xmm[1].u[3];
    at<uint32_t>(actor, 0x844) = 0;
    for (uint32_t i = 0; i < 0x21; i++) at<uint32_t>(actor, 0x860 + i * 0x50) = 0;
    ctx.ecx = 0;
    return actor + 0x860 + 0x21 * 0x50;
}

// the next set bit of an entity bit set iterator {bits, word left, word index (to 0x29, -1 when done), result}: the
// bit's number in +0xc and eax (-1 at the end)
uint32_t EntBits_IterNext(uint32_t it) {
    if (at<uint32_t>(it, 8) == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    if (at<uint32_t>(it, 4) == 0) {
        while (at<int32_t>(it, 8) < 0x29) {
            const uint32_t index = at<uint32_t>(it, 8) + 1;
            at<uint32_t>(it, 8) = index;
            at<uint32_t>(it, 4) = at<uint32_t>(at<uint32_t>(it, 0), index * 4);
            if (at<uint32_t>(it, 4) != 0) break;
        }
    }
    const uint32_t word = at<uint32_t>(it, 4);
    if (word == 0) {
        at<uint32_t>(it, 0x0C) = 0xFFFFFFFFu;
        at<uint32_t>(it, 8) = 0xFFFFFFFFu;
        return 0;
    }
    const uint32_t bit = uint32_t(__builtin_ctz(word));
    at<uint32_t>(it, 4) = word & ~(1u << bit);
    const uint32_t number = (at<uint32_t>(it, 8) << 5) + bit;
    at<uint32_t>(it, 0x0C) = number;
    return number;
}

// clears the +0x1c threat time of the actor's record of every sentient of the enemy team; eax as the game leaves it
uint32_t Actor_ClearSentientThreatTimes(uint32_t actor) {
    const uint32_t sentient = at<uint32_t>(actor, 4);
    const uint32_t enemy = Sentient_EnemyTeam(at<uint32_t>(sentient, 4));
    if (enemy == 0) return sentient;
    const uint32_t mask = 1u << (enemy & 31);
    uint32_t s = Sentient_FirstOfTeams(mask);
    while (s != 0) {
        at<uint32_t>(SentientRecord(actor, s), 0x1C) = 0;
        s = Sentient_NextOfTeams(s, mask);
    }
    return 0;
}

// pops every state from the first (above the bottom) that the state's row of 0x00830ea8 lists as blocking it
void Actor_PopBlockingStates(uint32_t actor, uint32_t state) {
    const uint32_t table = (state * 5 - 0x28) * 4 + 0x00830EA8;
    for (int32_t i = 1; i <= at<int32_t>(actor, 0xBC); i++) {
        const uint32_t on = at<uint32_t>(actor, 0xA4 + uint32_t(i) * 4);
        bool blocking = false;
        for (uint32_t k = 0; k < 5 && !blocking; k++) blocking = on == title_global<uint32_t>(table + k * 4);
        if (!blocking) continue;
        do {
            QueueTransition(actor, 3, 0);
            at<int32_t>(actor, 0xBC) -= 1;
        } while (i <= at<int32_t>(actor, 0xBC));
        return;
    }
}

// the actor is at its claimed node: flag +0x140, or within the height (0x0083eb6c, squared) and the radius
// (0x0083100c, squared) of the node's origin (+0x44)
bool Actor_IsAtClaimedNode(uint32_t actor) {
    if (at<uint32_t>(actor, 0x140) != 0) return true;
    const uint32_t node = PathNode_FromHandleInTable(at<uint32_t>(actor, 4) + 0x48, title_global<uint32_t>(kPathNodeBlocks));
    if (node == 0) return false;
    const uint32_t ent = at<uint32_t>(actor, 0);
    const float dz = at<float>(node, 0x4C) - at<float>(ent, 0x148);
    const float zz = dz * dz;
    const float height = g(0x0083EB6C);
    SetXmmScalar(0, Bits(height));
    SetXmmScalar(1, Bits(zz));
    if (!(height > zz)) return false;
    const float dy = at<float>(ent, 0x144) - at<float>(node, 0x48);
    const float dx = at<float>(ent, 0x140) - at<float>(node, 0x44);
    const float yy = dy * dy;
    const float xx = dx * dx;
    const float radius = g(0x0083100C);
    const float sum = yy + xx;
    SetXmmScalar(0, Bits(radius));
    SetXmmScalar(1, Bits(xx));
    SetXmmScalar(2, Bits(sum));
    return radius > sum;
}

// the link from the node (handle at handle, block table) to the other node (handle at other) is in the bad place
// (a byte per bad place from +4 of the 0xc-byte link); eax as the game leaves it
uint32_t PathNode_IsLinkInBadPlace(uint32_t handle, uint32_t table, uint32_t other, uint32_t badplace) {
    const uint32_t node = PathNode_FromHandleInTable(handle, table);
    const int32_t count = at<int16_t>(node, 0x62);
    if (count <= 0) return node & ~0xFFu;
    const uint32_t links = at<uint32_t>(node, 0x64);
    const uint16_t target = at<uint16_t>(other, 0);
    for (int32_t i = 0; i < count; i++) {
        const uint32_t link = links + uint32_t(i) * 0x0C;
        if (at<uint16_t>(link, 0) == target) return at<uint8_t>(link, 4 + badplace) != 0 ? 1 : 0;
    }
    return (links + uint32_t(count) * 0x0C) & ~0xFFu;
}

// bumps the pair's row of the block list (count +0x78, at most 5 rows of 0x18 bytes: the two entities, the time
// blocked +8 grown by the frame time 0x008ddaa0, the level time +0xc), adding it when missing; eax as the game leaves
// it
uint32_t ActorBlockList_Bump(uint32_t list, uint32_t a, uint32_t b, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    const float frame = g(0x008DDAA0);
    SetXmmScalar(0, Bits(frame));
    const int32_t n = at<int32_t>(list, 0x78);
    if (n > 0) eax = list;
    for (int32_t i = 0; i < at<int32_t>(list, 0x78); i++, eax += 0x18) {
        const uint32_t first = at<uint32_t>(eax, 0), second = at<uint32_t>(eax, 4);
        if ((first == a && second == b) || (second == a && first == b)) {
            const float t = at<float>(eax, 8) + frame;
            SetXmmScalar(1, Bits(t));
            at<float>(eax, 8) = t;
            at<uint32_t>(eax, 0x0C) = title_global<uint32_t>(kLevelTime);
            return eax;
        }
    }
    if (n >= 5) return eax;
    const uint32_t row = list + uint32_t(n) * 0x18;
    at<float>(row, 8) = 0.0f;
    at<uint32_t>(row, 0) = a;
    at<uint32_t>(row, 4) = b;
    at<uint32_t>(row, 0x0C) = title_global<uint32_t>(kLevelTime);
    at<uint16_t>(row, 0x10) = 0;
    at<uint32_t>(row, 0x14) = title_global<uint32_t>(0x0083EB68);
    at<uint16_t>(row, 0x12) = 0;
    at<uint32_t>(list, 0x78) += 1;
    SetXmmScalar(0, title_global<uint32_t>(0x0083EB68));
    ctx.edx = 0;
    return row;
}

// no sentient but the actor's enemies is within the weapon's grenade radius (+0x724 times 0x00830f60, squared) of
// the point; xmm0..xmm4 as the game leaves them
bool Actor_GrenadeTargetClear(uint32_t weapon, uint32_t point, uint32_t actor) {
    X86Context& ctx = *t_ctx;
    const uint32_t def = title_global<uint32_t>(title_global<uint32_t>(0x0095F4D8) + weapon * 4);
    float radius = float(at<int32_t>(def, 0x724));
    radius = radius * g(0x00830F60);
    ctx.xmm[4].f[0] = radius;
    const uint32_t enemy = Sentient_EnemyTeam(at<uint32_t>(at<uint32_t>(actor, 4), 4));
    const uint32_t mask = ~(1u << (enemy & 31));
    for (uint32_t s = Sentient_FirstOfTeams(mask); s != 0; s = Sentient_NextOfTeams(s, mask)) {
        const uint32_t ent = at<uint32_t>(s, 0);
        const float dx = at<float>(point, 0) - at<float>(ent, 0x140);
        const float dy = at<float>(point, 4) - at<float>(ent, 0x144);
        const float dz = at<float>(point, 8) - at<float>(ent, 0x148);
        const float zz = dz * dz;
        const float yy = dy * dy;
        float sum = zz + yy;
        const float xx = dx * dx;
        sum = sum + xx;
        SetXmmScalar(0, Bits(dx));
        SetXmmScalar(1, Bits(xx));
        SetXmmScalar(2, Bits(yy));
        SetXmmScalar(3, Bits(sum));
        if (radius >= sum) return false;
    }
    return true;
}

// the path crosses the bad place: some link between two of its points (from the end) is in it
bool Path_CrossesBadPlace(uint32_t path, uint32_t badplace) {
    const uint32_t blocks = title_global<uint32_t>(kPathNodeBlocks);
    for (int32_t i = int32_t(at<int16_t>(path, 0x380)) - 2; i >= 0; i--) {
        const uint32_t from = path + uint32_t(i) * 0x1C + 0x18, to = from + 0x1C;
        const uint16_t a = at<uint16_t>(from, 0), b = at<uint16_t>(to, 0);
        if (a == 0 || a == 0xFFFF || b == 0 || b == 0xFFFF) continue;
        if (PathNode_IsLinkInBadPlace(to, blocks, from, badplace) & 0xFF) return true;
    }
    return false;
}

// one node can see the other: the bit of the pair in the visibility table (+0x28) of the lower block (by the
// nodes' handles, block in the high 7 bits from 1)
bool PathNode_CanSee(uint32_t table, uint32_t handle, uint32_t other) {
    const uint16_t h1 = at<uint16_t>(handle, 0), h2 = at<uint16_t>(other, 0);
    const uint32_t b1 = uint16_t((h1 >> 9) - 1), n1 = h1 & 0x1FFu;
    const uint32_t b2 = uint16_t((h2 >> 9) - 1), n2 = h2 & 0x1FFu;
    uint32_t vis, bit;
    if (b1 < b2) {
        vis = at<uint32_t>(at<uint32_t>(at<uint32_t>(table, b1 * 4 + 8), 0x28), b2 * 8);
        bit = n1 * at<uint32_t>(at<uint32_t>(table, b2 * 4 + 8), 4) + n2;
    } else {
        vis = at<uint32_t>(at<uint32_t>(at<uint32_t>(table, b2 * 4 + 8), 0x28), b1 * 8);
        bit = n2 * at<uint32_t>(at<uint32_t>(table, b1 * 4 + 8), 4) + n1;
    }
    if (vis == 0) return false;
    return (at<uint8_t>(vis, uint32_t(int32_t(bit) >> 3)) & (1u << (bit & 7))) != 0;
}

// an event: the actor learns what another sentient knows of its enemy (+0x3c): a newer record of another actor is
// copied (0x00200400), a non-actor's enemy position recorded; eax as the game leaves it
uint32_t Actor_EventLearnFromActor(uint32_t actor, uint32_t sentient, uint32_t eax) {
    const uint32_t ent = at<uint32_t>(actor, 0);
    if (ent != 0 && (at<uint32_t>(ent, 0x2A4) & 0x10000000)) return eax;
    const uint32_t other = at<uint32_t>(at<uint32_t>(sentient, 0), 0x240);
    const uint32_t enemy = at<uint32_t>(sentient, 0x3C);
    if (other == 0) return CallRegs(0x00200050, {{&X86Context::ecx, enemy}, {&X86Context::esi, actor}}, {});
    const uint32_t off = uint32_t(int32_t(enemy - title_global<uint32_t>(kSentients)) / 0x60) * 0x50;
    if (at<int32_t>(actor, off + 0x868) >= at<int32_t>(other, off + 0x868)) return off;
    const uint32_t dst = actor + off + 0x850, src = other + off + 0x850;
    at<uint32_t>(dst, 0x14) = 0;
    at<uint32_t>(dst, 0x1C) = 0;
    for (uint32_t o : {0x18u, 0x20u, 0x24u, 0x28u, 0x34u}) at<uint32_t>(dst, o) = at<uint32_t>(src, o);
    at<uint16_t>(dst, 0x30) = at<uint16_t>(src, 0x30);
    for (uint32_t o : {0x40u, 0x44u, 0x48u}) at<uint32_t>(dst, o) = at<uint32_t>(src, o);
    return dst;
}
namespace {
// an angle plus a delta, through a 16-bit angle and back
float AngleStep(float angle, float delta, float k, float c) {
    float v = angle + delta;
    v = v * k;
    float r = float(int32_t(uint32_t(sse_cvtt(v)) & 0xFFFF));
    r = r * c;
    return r;
}
}  // namespace

// turns the actor by the deltas (xmm4 yaw, xmm5 pitch): its orientation pairs (+0x130/+0x138, +0x144/+0x14c), its
// entity's angles (+0x154, the others 0) and the desired angles (Actor_SetDesiredAngles); eax as the game leaves it
uint32_t Actor_RotateOrient(uint32_t actor) {
    X86Context& ctx = *t_ctx;
    const float dyaw = ctx.xmm[4].f[0], dpitch = ctx.xmm[5].f[0];
    const float k = g(0x0083EBD8), c = g(0x0083EBD4);
    const float y1 = AngleStep(at<float>(actor, 0x138), dyaw, k, c);
    const float p1 = AngleStep(at<float>(actor, 0x130), dpitch, k, c);
    at<float>(actor, 0x134) = y1;
    at<float>(actor, 0x138) = y1;
    at<float>(actor, 0x130) = p1;
    const float y2 = AngleStep(at<float>(actor, 0x14C), dyaw, k, c);
    const float p2 = AngleStep(at<float>(actor, 0x144), dpitch, k, c);
    at<float>(actor, 0x148) = y2;
    at<float>(actor, 0x14C) = y2;
    at<float>(actor, 0x144) = p2;
    const uint32_t ent = at<uint32_t>(actor, 0);
    const float y3 = AngleStep(at<float>(ent, 0x154), dyaw, k, c);
    at<float>(ent, 0x150) = 0.0f;
    at<float>(ent, 0x154) = y3;
    at<float>(ent, 0x158) = 0.0f;
    const float yaw = at<float>(actor, 0x104) + dyaw;
    const float pitch = at<float>(actor, 0x100) + dpitch;
    SetXmmScalar(0, Bits(pitch));
    X86Xmm& x1 = ctx.xmm[1];
    x1.u[0] = 0, x1.u[1] = 0, x1.u[2] = 0, x1.u[3] = 0;
    SetXmmScalar(2, Bits(k));
    SetXmmScalar(3, Bits(c));
    return CallRegs(0x002053B0, {{&X86Context::eax, actor}, {&X86Context::ecx, ent}}, {Bits(yaw)});
}

// the move's velocity (vel) against a plane's normal into out: on a walkable floor (normal z at least 0x0083ed28)
// a horizontal move is turned along the slope, else the velocity is clipped by the normal (the overbounce on the
// stack divides an outgoing part, multiplies an incoming one); xmm0..xmm3 as the game leaves them
void ActorMove_ProjectVelocity(uint32_t normal, uint32_t out, uint32_t vel, float overbounce) {
    X86Context& ctx = *t_ctx;
    const float n0 = at<float>(normal, 0), n1 = at<float>(normal, 4), n2 = at<float>(normal, 8);
    const float v0 = at<float>(vel, 0), v1 = at<float>(vel, 4), v2 = at<float>(vel, 8);
    if (n2 >= g(0x0083ED28)) {
        const float xx = v0 * v0;
        const float yy = v1 * v1;
        const float zz = v2 * v2;
        const float sum = xx + yy;
        SetXmmScalar(2, Bits(v2));
        SetXmmScalar(3, Bits(sum));
        if (sum >= zz) {
            const float a = v0 * n0;
            float z = 0.0f - a;
            const float b = n1 * v1;
            z = z - b;
            at<float>(out, 8) = z;
            at<float>(out, 0) = v0 * n2;
            const float y = v1 * n2;
            at<float>(out, 4) = y;
            SetXmmScalar(0, Bits(y));
            SetXmmScalar(1, Bits(z));
            return;
        }
    }
    float d = n1 * v1;
    const float a = v0 * n0;
    d = d + a;
    const float b = v2 * n2;
    d = d + b;
    if (0.0f > d) d = d * overbounce;
    else d = d / overbounce;
    float m = n0 * d;
    at<float>(out, 0) = v0 - m;
    m = n1 * d;
    const float y = v1 - m;
    at<float>(out, 4) = y;
    const float zd = d * n2;
    const float z = v2 - zd;
    at<float>(out, 8) = z;
    SetXmmScalar(0, Bits(zd));
    SetXmmScalar(1, Bits(z));
    SetXmmScalar(2, Bits(y));
    (void)ctx;
}

// the noncombat state's NodeClaimRevoked: an actor with a path (+0x740) that ends at the claimed node (+0x750 is
// the node's origin +0x44) clears it; the claimed node released; 1
uint32_t Actor_Noncombat_NodeClaimRevoked(uint32_t actor) {
    if (at<int16_t>(actor, 0x740) > 0) {
        const float x = at<float>(actor, 0x750), y = at<float>(actor, 0x754), z = at<float>(actor, 0x758);
        SetXmmScalar(0, Bits(x));
        SetXmmScalar(1, Bits(y));
        SetXmmScalar(2, Bits(z));
        const uint32_t handle = at<uint32_t>(actor, 4) + 0x48;
        const uint32_t blocks = title_global<uint32_t>(kPathNodeBlocks);
        if (x == at<float>(PathNode_FromHandleInTable(handle, blocks), 0x44) &&
            y == at<float>(PathNode_FromHandleInTable(handle, blocks), 0x48) &&
            z == at<float>(PathNode_FromHandleInTable(handle, blocks), 0x4C))
            Actor_ClearPath(actor);
    }
    ReleaseClaimedNode(actor);
    return 1;
}

// the sum of the ten move history slots (+0x1398, 8 bytes each) into out (z 0); xmm0 and edx as the game leaves them
void Actor_SumMoveHistory(uint32_t out, uint32_t actor) {
    X86Context& ctx = *t_ctx;
    at<float>(out, 4) = 0.0f;
    at<float>(out, 0) = 0.0f;
    at<float>(out, 8) = 0.0f;
    at<uint32_t>(out, 0) = at<uint32_t>(actor, 0x1398);
    at<uint32_t>(out, 4) = at<uint32_t>(actor, 0x139C);
    float x = at<float>(out, 0), y = at<float>(out, 4);
    for (uint32_t i = 1; i < 10; i++) {
        x = at<float>(actor, 0x1398 + i * 8) + x;
        at<float>(out, 0) = x;
        y = at<float>(actor, 0x139C + i * 8) + y;
        at<float>(out, 4) = y;
    }
    SetXmmScalar(0, Bits(y));
    ctx.edx = at<uint32_t>(actor, 0x139C);
}

// runs the queued state transitions (+0xa0, {kind, state} from +0x38): 1 sets (Finish of the top, then
// Actor_StartState), 2 pushes (Suspend, a new top, Actor_StartState), 3 pops (Finish, the slot below Resumes, and
// when that names a state, its Finish and Actor_StartState of it); then the queue emptied and the stack (+0xa4,
// top +0xbc) made the slots' copy; eax as the game leaves it
uint32_t Actor_ApplyStateTransitions(uint32_t actor) {
    X86Context& ctx = *t_ctx;
    Pushed ebp(ctx.ebp);
    Pushed esi(ctx.esi);
    auto slot = [&](uint32_t index) { return at<uint32_t>(actor, index * 4 + 8); };
    auto state_call = [&](uint32_t table, uint32_t row, std::initializer_list<RegArg> regs) {
        return CallRegs(title_global<uint32_t>(table + row * 4), regs, {});
    };
    if (at<int32_t>(actor, 0xA0) > 0) {
        Pushed ebx(ctx.ebx);
        Pushed edi(ctx.edi);
        uint32_t edi_now = ctx.edi;
        for (int32_t i = 0; i < at<int32_t>(actor, 0xA0); i++) {
            const uint32_t entry = actor + 0x3C + uint32_t(i) * 8;
            const uint32_t kind = at<uint32_t>(entry, uint32_t(-4));
            const RegArg ebx_r{&X86Context::ebx, entry}, ebp_r{&X86Context::ebp, uint32_t(i)}, esi_r{&X86Context::esi, actor};
            uint32_t start = 0, eax = 0;
            if (kind == 1) {
                const uint32_t row = slot(at<uint32_t>(actor, 0x20)) * 9;
                eax = state_call(0x00830C2C, row, {{&X86Context::eax, row}, {&X86Context::ecx, actor},
                                                   {&X86Context::edx, at<uint32_t>(entry, 0)}, ebx_r, ebp_r, esi_r,
                                                   {&X86Context::edi, edi_now}});
                start = at<uint32_t>(entry, 0);
            } else if (kind == 2) {
                const uint32_t row = slot(at<uint32_t>(actor, 0x20)) * 9;
                eax = state_call(0x00830C30, row, {{&X86Context::eax, row}, {&X86Context::ecx, actor},
                                                   {&X86Context::edx, at<uint32_t>(entry, 0)}, ebx_r, ebp_r, esi_r,
                                                   {&X86Context::edi, edi_now}});
                at<uint32_t>(actor, 0x20) += 1;
                start = at<uint32_t>(entry, 0);
            } else if (kind == 3) {
                uint32_t top = at<uint32_t>(actor, 0x20);
                edi_now = slot(top) * 9;
                state_call(0x00830C2C, edi_now, {{&X86Context::eax, top}, {&X86Context::ecx, actor},
                                                 {&X86Context::edx, at<uint32_t>(actor, top * 4 + 4)}, ebx_r, ebp_r,
                                                 esi_r, {&X86Context::edi, edi_now}});
                top = at<uint32_t>(actor, 0x20) - 1;
                at<uint32_t>(actor, 0x20) = top;
                const uint32_t row = slot(top) * 9;
                const uint32_t next = state_call(0x00830C34, row, {{&X86Context::eax, row}, {&X86Context::ecx, actor},
                                                                   {&X86Context::edx, at<uint32_t>(actor, top * 4 + 0x0C)},
                                                                   ebx_r, ebp_r, esi_r, {&X86Context::edi, edi_now}});
                edi_now = next;
                if (next == 0) continue;
                const uint32_t row2 = slot(at<uint32_t>(actor, 0x20)) * 9;
                eax = state_call(0x00830C2C, row2, {{&X86Context::eax, row2}, {&X86Context::ecx, actor},
                                                    {&X86Context::edx, next}, ebx_r, ebp_r, esi_r,
                                                    {&X86Context::edi, next}});
                start = next;
            } else {
                continue;
            }
            CallRegs(0x001FC020, {{&X86Context::eax, eax}, ebx_r, ebp_r, esi_r, {&X86Context::edi, edi_now}}, {start});
        }
    }
    const int32_t top = at<int32_t>(actor, 0x20);
    at<uint32_t>(actor, 0xA0) = 0;
    at<int32_t>(actor, 0xBC) = top;
    if (top < 0) return uint32_t(top);
    uint32_t eax = actor + 0xA4;
    for (int32_t i = 0; i <= at<int32_t>(actor, 0x20); i++, eax += 4) title_global<uint32_t>(eax) = title_global<uint32_t>(eax - 0x9C);
    return eax;
}

// the actor stands on its claimed node: within 0x0083eef8 (squared) of the node's origin (+0x44); xmm0..xmm3 as the
// game leaves them
bool Actor_IsOnClaimedNode(uint32_t actor) {
    const uint32_t handle = at<uint32_t>(actor, 4) + 0x48;
    const uint32_t blocks = title_global<uint32_t>(kPathNodeBlocks);
    const uint32_t ent = at<uint32_t>(actor, 0);
    const float dx = at<float>(ent, 0x140) - at<float>(PathNode_FromHandleInTable(handle, blocks), 0x44);
    const float dy = at<float>(ent, 0x144) - at<float>(PathNode_FromHandleInTable(handle, blocks), 0x48);
    const float dz = at<float>(ent, 0x148) - at<float>(PathNode_FromHandleInTable(handle, blocks), 0x4C);
    const float zz = dz * dz;
    const float yy = dy * dy;
    float sum = zz + yy;
    const float xx = dx * dx;
    sum = sum + xx;
    const float limit = g(0x0083EEF8);
    SetXmmScalar(0, Bits(limit));
    SetXmmScalar(1, Bits(dy));
    SetXmmScalar(2, Bits(dx));
    SetXmmScalar(3, Bits(sum));
    return limit > sum;
}

// the suppression slots (+0x12a8, 0x18 bytes) that are set (their time +0 positive) expire after 300 ms when marked
// (+0x14), else after the actor's +0x1308; each expiry clears the sentient's +0x5a
void Actor_ExpirePathPlanes(uint32_t actor) {
    for (uint32_t slot = actor + 0x12A8; slot < actor + 0x1308; slot += 0x18) {
        const int32_t t = at<int32_t>(slot, 0);
        if (t <= 0) continue;
        const int32_t d = Wrap(title_global<uint32_t>(kLevelTime) - uint32_t(t));
        const bool expired = (at<uint32_t>(slot, 0x14) != 0 && d >= 0x12C) || d >= at<int32_t>(actor, 0x1308);
        if (!expired) continue;
        at<uint32_t>(slot, 0) = 0;
        at<uint8_t>(at<uint32_t>(actor, 4), 0x5A) = 0;
    }
}

// the actor's frame of the state machine: the queued transitions applied, the make-way target (+0x1390) dropped when
// far (0x0083eefc) or when it is moving away within 0x0083ee3c (then mode 1), and the top state's Think
// (0x00830c38) run; eax as the Think leaves it
uint32_t Actor_ThinkStateMachine(uint32_t actor, uint32_t arg) {
    X86Context& ctx = *t_ctx;
    Pushed edi(ctx.edi);
    const uint32_t ent = at<uint32_t>(actor, 0);
    title_global<uint32_t>(0x0095F708) = ent;
    if (at<uint32_t>(actor, 0xA0) != 0)
        CallRegs(0x002001F0, {{&X86Context::eax, actor}, {&X86Context::edi, ent}}, {});
    const uint32_t other = at<uint32_t>(actor, 0x1390);
    if (other != 0) {
        const float dx = at<float>(other, 0x140) - at<float>(ent, 0x140);
        float dy = at<float>(other, 0x144) - at<float>(ent, 0x144);
        const float xx = dx * dx;
        dy = dy * dy;
        const float d = dy + xx;
        SetXmmScalar(0, Bits(d));
        SetXmmScalar(1, Bits(dx));
        SetXmmScalar(2, Bits(xx));
        if (d >= g(0x0083EEFC)) {
            const uint32_t o = at<uint32_t>(other, 0x240);
            if (o != 0 && at<uint32_t>(o, 0x1390) == ent) at<uint32_t>(o, 0x1390) = 0;
            at<uint32_t>(actor, 0x1390) = 0;
        } else if (d >= g(0x0083EE3C) && at<uint32_t>(actor, 0x7C8) == 0 &&
                   (at<uint32_t>(actor, 0x278) == 7 || at<uint32_t>(actor, 0x278) == 1) && at<int16_t>(actor, 0x740) > 0) {
            const float ex = at<float>(ent, 0x140) - at<float>(other, 0x140);
            const float ey = at<float>(ent, 0x144) - at<float>(other, 0x144);
            float dot = at<float>(actor, 0x760) * ey;
            const float px = at<float>(actor, 0x75C) * ex;
            dot = dot + px;
            SetXmmScalar(0, Bits(dot));
            SetXmmScalar(1, Bits(px));
            SetXmmScalar(2, Bits(ex));
            SetXmmScalar(3, Bits(ey));
            if (dot > g(0x0083EAFC)) {
                at<uint32_t>(actor, 0x27C) = 1;
                at<uint32_t>(actor, 0x1390) = 0;
            }
        }
    }
    const uint32_t row = at<uint32_t>(actor, at<uint32_t>(actor, 0x20) * 4 + 8) * 9;
    return CallRegs(title_global<uint32_t>(0x00830C38 + row * 4),
                    {{&X86Context::eax, row}, {&X86Context::ecx, actor}, {&X86Context::edx, arg}, {&X86Context::edi, ent}}, {});
}

// drops the first count points of the path (the 0x1c-byte points moved down by 0x001ef0c0, the point indexes
// +0x380..+0x388 lowered, not below 0), or with one point left keeps just the end (+0x3cc); the path's start
// (+0x390) refreshed, flag 4 cleared, +0x3d8 cleared; eax as the game leaves it, xmm0 zeroed
uint32_t Path_DropPassedPoints(uint32_t path, uint32_t count) {
    X86Context& ctx = *t_ctx;
    if (count == 0) return 0;
    const uint16_t n = uint16_t(count);
    at<uint16_t>(path, 0x380) = uint16_t(at<uint16_t>(path, 0x380) - n);
    at<uint16_t>(path, 0x382) = uint16_t(at<uint16_t>(path, 0x382) - n);
    const int16_t points = at<int16_t>(path, 0x380);
    const int16_t total = at<int16_t>(path, 0x382);
    if (at<int16_t>(path, 0x384) >= 0) {
        at<uint16_t>(path, 0x384) = uint16_t(at<uint16_t>(path, 0x384) - count);
        if (at<int16_t>(path, 0x384) < 0) at<uint16_t>(path, 0x384) = 0;
    }
    at<uint16_t>(path, 0x388) = uint16_t(at<uint16_t>(path, 0x388) - n);
    X86Xmm& x = ctx.xmm[0];
    x.u[0] = 0, x.u[1] = 0, x.u[2] = 0, x.u[3] = 0;
    if (at<int16_t>(path, 0x388) < 0) {
        at<uint16_t>(path, 0x388) = 0;
        at<float>(path, 0x3B8) = 0.0f;
    }
    at<uint16_t>(path, 0x386) = uint16_t(at<uint16_t>(path, 0x386) - n);
    if (at<int16_t>(path, 0x386) < 0) at<uint16_t>(path, 0x386) = 0;
    if (points > 1) {
        Call(0x001EF0C0, {path, count * 0x1C + path, uint32_t(int32_t(total) * 0x1C)});
    } else {
        for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(path, i) = at<uint32_t>(path, 0x3CC + i);
        at<uint16_t>(path, 0x382) = 1;
        at<float>(path, 0x3C8) = 0.0f;
        at<uint16_t>(path, 0x18) = 0;
        at<float>(path, 0x14) = 0.0f;
        at<float>(path, 0x0C) = 0.0f;
        at<float>(path, 0x10) = 0.0f;
    }
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(path, 0x390 + i) = at<uint32_t>(path, i);
    const uint32_t flags = at<uint32_t>(path, 0x3BC) & ~4u;
    at<uint32_t>(path, 0x3BC) = flags;
    at<uint32_t>(path, 0x3D8) = 0;
    ctx.ecx = at<uint32_t>(path, 8);
    ctx.edx = at<uint32_t>(path, 0);
    return flags;
}
namespace {
// the 2D distance between two points through the game's 0x00297800 (eax and ecx the points), as it leaves it on the
// x87 stack (a float)
double Vec2Distance(uint32_t a, uint32_t b) {
    X86Context& ctx = *t_ctx;
    CallRegs(0x00297800, {{&X86Context::eax, a}, {&X86Context::ecx, b}}, {});
    const double d = X87_ST(0);
    x87_pop(ctx);
    return d;
}
}  // namespace

// trims the path's end at the goal (a point, radius r in the xy plane, half height h along z; the height's stack
// slot is the game's scratch): 0 when the path's end (+0x3cc) is outside the goal; otherwise the last segment from
// the end back that leaves the goal is found, the fraction t where it enters the goal (the circle crossing, or the
// height crossing when that is later), and the points before it dropped (0x1fed20). A segment entered at its very
// end (t at least 0.995) or at the corner before the lookahead (+0x386) is dropped whole; otherwise point 0 moves to
// t along the segment, its length (+0x14) and the start (+0x390) follow, the lookahead distance (+0x3b8) shrinks by
// what was cut, and a two-point path whose start reaches the end in 2D becomes the end alone; 1 when kept
uint32_t Path_TrimAtGoal(uint32_t path, uint32_t goal, float radius, uint32_t height_slot) {
    const float r2 = radius * radius;
    const int16_t points = at<int16_t>(path, 0x380);
    if (points == 0) return 1;
    {
        const float dy = at<float>(goal, 4) - at<float>(path, 0x3D0);
        const float dx = at<float>(goal, 0) - at<float>(path, 0x3CC);
        const float dz = at<float>(goal, 8) - at<float>(path, 0x3D4);
        const float yy = dy * dy;
        const float xx = dx * dx;
        if (yy + xx > r2) return 0;
        const float h = at<float>(height_slot, 0);
        if (dz * dz > h * h) return 0;
    }
    const float h = at<float>(height_slot, 0);
    const float h2 = h * h;
    const float zero = 0.0f;
    int32_t i = int32_t(points) - 2;
    float ex, ey, ez, q;
    for (;; i--) {
        if (i < 0) return 1;
        const uint32_t pt = path + uint32_t(i) * 0x1C;
        ex = at<float>(goal, 0) - at<float>(pt, 0);
        ey = at<float>(goal, 4) - at<float>(pt, 4);
        ez = at<float>(goal, 8) - at<float>(pt, 8);
        const float yy = ey * ey;
        const float xx = ex * ex;
        q = (yy + xx) - r2;
        if (!(zero >= q)) break;  // a NaN too
        if (!(h2 >= ez * ez)) break;
    }
    const uint32_t pt = path + uint32_t(i) * 0x1C;
    float& slot = at<float>(height_slot, 0);
    float t;
    if (q > zero) {
        const float eps = g(0x0083EEF4);
        const float y = at<float>(pt, 0x10) * ey;
        const float x = at<float>(pt, 0x0C) * ex;
        const float proj = y + x;
        const float disc = proj * proj - q;
        slot = disc;
        if (zero > disc && disc > eps) slot = zero;
        const float s = float(X87(std::sqrt(double(slot))));
        const float inv = g(0x0083EB20) / at<float>(pt, 0x14);
        t = ((zero - proj) - s) * inv;
        slot = t;
        if (eps > t) {
            t = (s - proj) * inv;
            slot = t;
        }
    } else {
        slot = zero;
        t = zero;
    }
    float over = 0.0f;
    bool crosses = false;
    if (ez > h) {
        over = ez - h;
        crosses = true;
    } else if (zero - h > ez) {
        over = ez + h;
        crosses = true;
    }
    if (crosses) {
        const float f = over / (at<float>(pt, 0x24) - at<float>(pt, 8));
        if (f > t) {
            slot = f;
            t = f;
        }
    }
    if (g(0x0083EB88) >= t) {
        Path_DropPassedPoints(path, uint32_t(i));
        return 1;
    }
    if (at<int16_t>(path, 0x388) == i) {
        const float b = at<float>(path, 0x3B8) - at<float>(pt, 0x14) * t;
        at<float>(path, 0x3B8) = b;
        if (zero > b) at<float>(path, 0x3B8) = zero;
    }
    if (t >= g(0x0083EEF0) || int32_t(at<int16_t>(path, 0x386)) - 1 == i) {
        Path_DropPassedPoints(path, uint32_t(i + 1));
        return 1;
    }
    Path_DropPassedPoints(path, uint32_t(i));
    const int16_t left = at<int16_t>(path, 0x380);
    at<uint16_t>(path, 0x18) = 0;
    if (left <= 1) return 1;
    const float f = slot;
    const float ddx = at<float>(path, 0x1C) - at<float>(path, 0);
    const float ddy = at<float>(path, 0x20) - at<float>(path, 4);
    const float ddz = at<float>(path, 0x24) - at<float>(path, 8);
    const float nx = f * ddx + at<float>(path, 0);
    at<float>(path, 0) = nx;
    const float ny = f * ddy + at<float>(path, 4);
    const float nz = f * ddz + at<float>(path, 8);
    at<float>(path, 4) = ny;
    slot = nz;
    at<float>(path, 8) = nz;
    const double len = Vec2Distance(path + 0x1C, path);
    const float cut = float(X87(double(at<float>(path, 0x14)) - len));
    at<float>(path, 0x390) = nx;
    at<float>(path, 0x14) = float(len);
    at<float>(path, 0x394) = ny;
    at<float>(path, 0x398) = slot;
    at<uint32_t>(path, 0x3BC) &= ~4u;
    at<uint32_t>(path, 0x3D8) = 0;
    if (at<int16_t>(path, 0x388) == 0) {
        const float b = at<float>(path, 0x3B8) - cut;
        at<float>(path, 0x3B8) = b;
        if (zero > b) at<float>(path, 0x3B8) = zero;
    }
    if (left == 2) {
        const double d = Vec2Distance(path + 0x3CC, path);
        at<float>(path, 0x3C8) = float(d);
        if (d == double(g(0x0083EAFC))) {
            at<float>(path, 0x3D4) = slot;
            at<uint16_t>(path, 0x380) = 1;
            at<uint16_t>(path, 0x384) = 0;
            at<uint16_t>(path, 0x388) = 0;
            at<float>(path, 0x3B8) = 0.0f;
        }
    }
    return 1;
}

// the sentient's goal node (+0x50) becomes the handle (its low word): a goal that was the claimed node is released
// first (unless the actor is in cover, 1, or state 6); the new node's radius (+0x54, at least 0x0083100c, unless 0)
// and its square go to the entity's sentient (+0x18, +0x1c); eax as the game leaves it
uint32_t Sentient_SetGoalNode(uint32_t sentient, uint32_t handle_slot, uint32_t eax) {
    const uint16_t handle = at<uint16_t>(handle_slot, 0);
    const uint16_t goal = at<uint16_t>(sentient, 0x50);
    if (handle != goal) {
        eax = PathNode_HandleIsValid(sentient + 0x48) ? 1 : 0;
        if (eax != 0 && goal == at<uint16_t>(sentient, 0x48)) {
            const uint32_t actor = at<uint32_t>(at<uint32_t>(sentient, 0), 0x240);
            eax = actor;
            if (actor != 0) {
                eax = at<uint32_t>(actor, 0xA4);
                if (eax != 1 && eax != 6) {
                    at<uint16_t>(handle_slot, 0) = 0;
                    eax = Call(kSetClaimedNode, {sentient, at<uint32_t>(handle_slot, 0)});
                }
            }
        }
        at<uint16_t>(sentient, 0x50) = handle;
    }
    if (handle == 0 || handle == 0xFFFF) return eax;
    eax = at<uint32_t>(title_global<uint32_t>(kPathNodeBlocks), uint32_t(uint16_t((handle >> 9) - 1)) * 4 + 8);
    if (eax == 0) return 0;
    const uint32_t node = ((handle & 0x1FFu) << 7) + at<uint32_t>(eax, 0x10);
    if (node == 0) return eax;
    float r = at<float>(node, 0x54);
    SetXmmScalar(0, Bits(r));
    if (r == g(0x0083EAFC)) return (eax & 0xFFFF00FFu) | 0x4200;  // lahf: ZF set
    const float minimum = g(0x0083100C);
    const uint32_t s = at<uint32_t>(at<uint32_t>(sentient, 0), 0x244);
    if (minimum > r) r = minimum;
    const float rr = r * r;
    at<float>(s, 0x18) = r;
    at<float>(s, 0x1C) = rr;
    SetXmmScalar(0, Bits(r));
    SetXmmScalar(1, Bits(rr));
    return s;
}
namespace {
// the node a link handle (+0x58 or +0x5a of a node) names, 0 for a missing block; eax as the game's lookup leaves it
uint32_t LinkedNode(uint16_t handle) {
    const uint32_t block = at<uint32_t>(title_global<uint32_t>(kPathNodeBlocks), uint32_t(uint16_t((handle >> 9) - 1)) * 4 + 8);
    if (block == 0) return 0;
    return ((handle & 0x1FFu) << 7) + at<uint32_t>(block, 0x10);
}

// runs fn on the nodes linked by +0x58 and +0x5a (when set); eax as the game leaves it
template <typename Fn>
uint32_t ForLinkedNodes(uint32_t node, uint32_t eax, Fn fn) {
    for (uint32_t off : {0x58u, 0x5Au}) {
        const uint16_t h = at<uint16_t>(node, off);
        eax = (eax & 0xFFFF0000u) | h;
        if (h == 0 || h == 0xFFFF) return eax;
        eax = LinkedNode(h);
        fn(eax);
    }
    return eax;
}
}  // namespace

// a node claim lets go: +4 and +8 cleared; the linked nodes' claim counts (+0x26) drop, a node at 0 losing its time
uint32_t Sentient_ClearNodeClaim(uint32_t node, uint32_t eax) {
    at<uint32_t>(node, 4) = 0;
    at<uint32_t>(node, 8) = 0;
    return ForLinkedNodes(node, eax, [](uint32_t o) {
        at<uint16_t>(o, 0x26) = uint16_t(at<uint16_t>(o, 0x26) - 1);
        if (at<uint16_t>(o, 0x26) == 0) at<uint32_t>(o, 8) = 0;
    });
}

// a timed node claim: +8 = level time + 5 s; the linked nodes' claim counts (+0x26) drop, a node at 0 taking this
// node's claim (+4, +8)
uint32_t Sentient_ClaimNodeTimed(uint32_t node) {
    const uint32_t until = title_global<uint32_t>(kLevelTime) + 0x1388;
    at<uint32_t>(node, 8) = until;
    return ForLinkedNodes(node, until, [node](uint32_t o) {
        at<uint16_t>(o, 0x26) = uint16_t(at<uint16_t>(o, 0x26) - 1);
        if (at<uint16_t>(o, 0x26) == 0) {
            at<uint32_t>(o, 4) = at<uint32_t>(node, 4);
            at<uint32_t>(o, 8) = at<uint32_t>(node, 8);
        }
    });
}

// a node claimed for good by the sentient (+4, +8 = 0x7fffffff); the linked nodes' claim counts (+0x26) grow, their
// claims cleared to no one for good
uint32_t Sentient_ClaimNodeIndefinitely(uint32_t node, uint32_t sentient) {
    at<uint32_t>(node, 4) = sentient;
    at<uint32_t>(node, 8) = 0x7FFFFFFF;
    return ForLinkedNodes(node, sentient, [](uint32_t o) {
        at<uint16_t>(o, 0x26) = uint16_t(at<uint16_t>(o, 0x26) + 1);
        at<uint32_t>(o, 4) = 0;
        at<uint32_t>(o, 8) = 0x7FFFFFFF;
    });
}

// shrinks the path's lookahead distance (+0x3b4) by the turns of the points left (each point's |cross| of its
// direction with the way from the origin, times its length), at least 0x00830c1c; eax and xmm0..xmm3 as the game
// leaves them
uint32_t Path_ShrinkLookahead(uint32_t path, uint32_t origin, uint32_t eax) {
    const uint16_t a = at<uint16_t>(path, 0x380), b = at<uint16_t>(path, 0x382);
    if (a == b) return (eax & 0xFFFF0000u) | a;
    const int32_t i = int16_t(a);
    const uint32_t p = path + uint32_t(i - 2) * 0x1C;
    float dy = at<float>(p, 4) - at<float>(origin, 4);
    float dx = at<float>(p, 0) - at<float>(origin, 0);
    float cross = at<float>(p, 0x0C) * dy;
    float t = at<float>(p, 0x10) * dx;
    float sum = at<float>(p, 0x14) - at<float>(path, 0x3C8);
    cross = cross - t;
    sum = sum * std::bit_cast<float>(Bits(cross) & 0x7FFFFFFFu);
    SetXmmScalar(2, Bits(cross));
    const int32_t j = i - 1;
    eax = uint32_t(int32_t(int16_t(b)) - 1);
    if (j < int32_t(eax)) {
        uint32_t q = path + uint32_t(j) * 0x1C + 0x0C;
        for (int32_t n = int32_t(int16_t(b)) - j - 1; n != 0; n--) {
            const float ey = at<float>(q, uint32_t(-8)) - at<float>(origin, 4);
            const float ex = at<float>(q, uint32_t(-0x0C)) - at<float>(origin, 0);
            float c = at<float>(q, 0) * ey;
            const float u = at<float>(q, 4) * ex;
            c = c - u;
            float len = at<float>(q, 8) * std::bit_cast<float>(Bits(c) & 0x7FFFFFFFu);
            q += 0x1C;
            len = len + sum;
            sum = len;
            SetXmmScalar(2, Bits(u));
            SetXmmScalar(3, Bits(c));
        }
        eax = q;
    }
    const float d = at<float>(path, 0x3B4) - sum;
    const float minimum = g(0x00830C1C);
    at<float>(path, 0x3B4) = d;
    if (minimum > d) at<float>(path, 0x3B4) = minimum;
    SetXmmScalar(0, Bits(minimum));
    SetXmmScalar(1, Bits(d));
    return eax;
}

// how much the entity matters to the AI: 5000 for an actor whose name (after its last 0x0082d6e4 separator) is in
// the main characters list (0x008db468), +1000 for flag +0x7df, +1000 without +0x29c, +600 for an axis sentient,
// -1000 for its +0x5b, minus its +0x18 (truncated)
int32_t Actor_MainCharacterPriority(uint32_t ent) {
    if (ent == 0) return 0;
    int32_t priority = 0;
    const uint32_t actor = at<uint32_t>(ent, 0x240);
    if (actor != 0) {
        const uint32_t info = at<uint32_t>(actor, 0xEC);
        if (info != 0 && info + 6 != 0 && at<uint8_t>(info, 6) != 0) {
            uint32_t name = at<uint32_t>(actor, 0xEC) + 6;
            if (name != 0) {
                const uint32_t sep = Call(0x001EFB10, {name, 0x0082D6E4});
                if (sep != 0) name = sep + 1;
                for (uint32_t slot = 0x008DB468; title_global<uint32_t>(slot) != 0; slot += 4) {
                    if (Call(0x001F1443, {title_global<uint32_t>(slot), name}) == 0) {
                        priority = 0x1388;
                        break;
                    }
                }
            }
        }
        if (at<uint8_t>(at<uint32_t>(ent, 0x240), 0x7DF) != 0) priority += 0x3E8;
    }
    if (at<uint32_t>(ent, 0x29C) == 0) priority += 0x3E8;
    const uint32_t sentient = at<uint32_t>(ent, 0x244);
    if (sentient != 0) {
        if (at<uint32_t>(sentient, 4) == 2) priority += 0x258;
        if (at<uint8_t>(sentient, 0x5B) != 0) priority -= 0x3E8;
        priority = Wrap(uint32_t(priority) - uint32_t(sse_cvtt(at<float>(sentient, 0x18))));
    }
    return priority;
}

// the yaw is within the sentient's goal arc: no goal yaw (+0x20 is -1), or the yaw's difference from it within
// +-(+0x24); xmm0..xmm2 as the game leaves them
bool Sentient_IsYawInGoalArc(uint32_t sentient, uint32_t yaw_slot) {
    const float goal = at<float>(sentient, 0x20);
    SetXmmScalar(0, Bits(goal));
    if (goal == g(0x0083EB34)) return true;
    float full;
    float raw;
    const float v = AngleWrap(goal, title_global<float>(yaw_slot), full, nullptr, &raw);
    title_global<float>(yaw_slot) = raw;  // the game keeps fmod's answer in its argument's slot
    SetXmmScalar(0, Bits(v));
    SetXmmScalar(2, Bits(g(0x0083EBD0)));
    const float arc = at<float>(sentient, 0x24);
    const float low = 0.0f - arc;
    SetXmmScalar(1, Bits(low));
    if (!(v >= low)) return false;
    SetXmmScalar(1, Bits(arc));
    return arc >= v;
}

// turns the actor's entity toward its desired yaw (+0x14c on a node, else +0x138, kept at +0x154) by at most the
// turn rate (0x0083ec44, or 0x00830c08 while a timed turn of +0x19c/+0x1a0 runs) times the frame time; the yaw goes
// through a 16-bit angle; eax and xmm0..xmm3 as the game leaves them
uint32_t Actor_UpdateYaw(uint32_t actor, int32_t msec) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(actor, 0x154) = at<uint32_t>(actor, at<uint32_t>(actor, 0x140) != 0 ? 0x14C : 0x138);
    const uint32_t ent = at<uint32_t>(actor, 0);
    uint32_t eax;
    float full;
    float delta = AngleWrap(at<float>(actor, 0x154), at<float>(ent, 0x154), full, &eax);
    bool fast = true;
    const uint32_t start = at<uint32_t>(actor, 0x19C);
    if (start != 0) {
        eax = at<uint32_t>(actor, 0x198);
        if (eax == 0) {
            eax = at<uint32_t>(actor, 0x1A0);
            fast = false;
            if (int32_t(eax) < 0) {
                if (Wrap(start - eax) < int32_t(title_global<uint32_t>(kLevelTime))) {
                    at<uint32_t>(actor, 0x19C) = 0;
                    fast = true;
                }
            } else if (eax != 0) {
                eax = eax + start;
                if (int32_t(eax) < int32_t(title_global<uint32_t>(kLevelTime))) at<uint32_t>(actor, 0x1A0) = 0;
            }
        }
    }
    float rate = g(fast ? 0x0083EC44 : 0x00830C08);
    float step = float(msec);
    step = step * rate;
    if (delta > step) {
        delta = step;
    } else {
        rate = 0.0f - step;
        if (rate > delta) delta = rate;
    }
    float yaw = at<float>(ent, 0x154) + delta;
    yaw = yaw * g(0x0083EBD8);
    const uint32_t s = uint32_t(sse_cvtt(yaw)) & 0xFFFF;
    at<float>(ent, 0x150) = 0.0f;
    yaw = float(int32_t(s)) * g(0x0083EBD4);
    at<float>(ent, 0x154) = yaw;
    at<float>(ent, 0x158) = 0.0f;
    SetXmmScalar(0, Bits(yaw));
    SetXmmScalar(1, Bits(delta));
    SetXmmScalar(2, Bits(rate));
    X86Xmm& x3 = ctx.xmm[3];
    x3.u[0] = 0, x3.u[1] = 0, x3.u[2] = 0, x3.u[3] = 0;
    ctx.edx = s;
    return eax;
}

// the move history slot from the actor's move: by the frame's blend f (0x0083eb9c / frame time * the argument, less
// 0x0083ee28, over it) the old move (+0x75c) for f <= 0, the new one (+0x768) for f >= 1, else their blend scaled
// to unit length; then Actor_AdvanceMoveHistory; eax as that leaves it
uint32_t Actor_RecordMoveHistoryBlended(uint32_t actor, float frac) {
    X86Context& ctx = *t_ctx;
    float f = g(0x0083EB9C) / float(title_global<int32_t>(0x008DDA9C));
    const float k = g(0x0083EE28);
    f = f * frac;
    f = f - k;
    f = f / k;
    const uint32_t slot = actor + at<uint32_t>(actor, 0x1394) * 8;
    SetXmmScalar(0, Bits(f));
    X86Xmm& x1 = ctx.xmm[1];
    if (0.0f >= f) {
        x1.u[0] = 0, x1.u[1] = 0, x1.u[2] = 0, x1.u[3] = 0;
        at<uint32_t>(slot, 0x1398) = at<uint32_t>(actor, 0x75C);
        at<uint32_t>(slot, 0x139C) = at<uint32_t>(actor, 0x760);
    } else if (f >= g(0x0083EB20)) {
        x1.u[0] = 0, x1.u[1] = 0, x1.u[2] = 0, x1.u[3] = 0;
        SetXmmScalar(2, Bits(g(0x0083EB20)));
        at<uint32_t>(slot, 0x1398) = at<uint32_t>(actor, 0x768);
        at<uint32_t>(slot, 0x139C) = at<uint32_t>(actor, 0x76C);
    } else {
        const float a = at<float>(actor, 0x768) * f;
        const float rest = g(0x0083EB20) - f;
        const float b = at<float>(actor, 0x76C) * f;
        float x = at<float>(actor, 0x75C) * rest;
        x = x + a;
        float y = at<float>(actor, 0x760) * rest;
        y = y + b;
        const float yy = y * y;
        const float xx = x * x;
        const float sum = yy + xx;
        const float len = float(CrtSqrt(double(sum)));
        title_global<float>(ctx.esp + 4) = len;  // the game keeps the length in its argument's slot
        float ox = x, oy = y;
        if (!(len == g(0x0083EAFC))) {
            const float inv = g(0x0083EB20) / len;
            ox = inv * x;
            oy = inv * y;
        }
        at<float>(slot, 0x1398) = ox;
        at<float>(slot, 0x139C) = oy;
        SetXmmScalar(0, Bits(oy));
        SetXmmScalar(1, Bits(ox));
        SetXmmScalar(2, Bits(sum));
        SetXmmScalar(3, Bits(b));
    }
    return CallRegs(0x001FB8B0, {{&X86Context::eax, actor}, {&X86Context::ebx, actor}}, {});
}

// ages the move history: from the slot after the current one round to the one before it, each slot's move is
// scaled by c / (c + 1) for c = 1, 2, ...; the current slot (+0x1394) moves on by one (of 10); eax as the game
// leaves it
uint32_t Actor_AdvanceMoveHistory(uint32_t actor) {
    X86Context& ctx = *t_ctx;
    const int32_t current = at<int32_t>(actor, 0x1394);
    const float one = g(0x0083EB20);
    float c = one;
    float w = 0.0f, last_x = 0.0f, last_y = 0.0f;
    bool any = false;
    auto scale = [&](int32_t k) {
        w = c;
        c = c + one;
        w = w / c;
        last_x = at<float>(actor, 0x1398 + uint32_t(k) * 8) * w;
        at<float>(actor, 0x1398 + uint32_t(k) * 8) = last_x;
        last_y = at<float>(actor, 0x139C + uint32_t(k) * 8) * w;
        at<float>(actor, 0x139C + uint32_t(k) * 8) = last_y;
        any = true;
    };
    for (int32_t k = current + 1; k < 10; k++) scale(k);
    for (int32_t k = 0; k < current; k++) scale(k);
    SetXmmScalar(0, Bits(c));
    SetXmmScalar(1, Bits(one));
    if (any) {
        // the second loop's one-slot tail keeps the x product in xmm3 and the y product in xmm2
        if (current > 0 && current % 4 != 0) {
            SetXmmScalar(2, Bits(last_y));
            SetXmmScalar(3, Bits(last_x));
        } else {
            SetXmmScalar(2, Bits(w));
            SetXmmScalar(3, Bits(last_y));
        }
    }
    const int32_t next = current + 1;
    at<int32_t>(actor, 0x1394) = next % 10;
    ctx.ecx = 10;
    ctx.edx = uint32_t(next % 10);
    return uint32_t(next / 10);
}

// moves the path's current point (+0x3cc, the leg left +0x3c8) along toward the origin's projection on the path's
// direction (+0x39c): back to the last point still ahead (from point +0x380 - 2 down to +0x386), then onto its leg
// by the ratio of the two projections; the point indexes +0x380 and +0x384 follow
void Path_AdvanceAlong(uint32_t path, uint32_t origin) {
    X86Context& ctx = *t_ctx;
    int32_t i = int32_t(at<int16_t>(path, 0x380)) - 2;
    const int32_t first = at<int16_t>(path, 0x386);
    if (i < first) return;
    bool at_start = true;
    const float dx = at<float>(path, 0x39C), dy = at<float>(path, 0x3A0);
    float dot;
    uint32_t p;
    for (;;) {
        p = path + uint32_t(i) * 0x1C;
        float y = at<float>(p, 4) - at<float>(origin, 4);
        float x = at<float>(p, 0) - at<float>(origin, 0);
        y = y * dy;
        x = x * dx;
        dot = y + x;
        SetXmmScalar(0, Bits(dot));
        SetXmmScalar(1, Bits(x));
        X86Xmm& x2 = ctx.xmm[2];
        x2.u[0] = 0, x2.u[1] = 0, x2.u[2] = 0, x2.u[3] = 0;
        if (!(0.0f >= dot)) break;
        i--;
        at_start = false;
        if (i < at<int16_t>(path, 0x386)) return;
    }
    const uint32_t q = p + 0x1C;
    float ex = at_start ? at<float>(path, 0x3CC) : at<float>(q, 0);
    float ey = at_start ? at<float>(path, 0x3D0) : at<float>(q, 4);
    const float len = at_start ? at<float>(path, 0x3C8) : at<float>(p, 0x14);
    ex = ex - at<float>(origin, 0);
    ey = ey - at<float>(origin, 4);
    ex = ex * dx;
    ey = ey * dy;
    float dot2 = ey + ex;
    const float span = dot2 - dot;
    const float t = dot2 / span;
    const float along = t * len;
    SetXmmScalar(0, Bits(along));
    SetXmmScalar(1, Bits(t));
    SetXmmScalar(2, Bits(span));
    SetXmmScalar(3, Bits(len));
    if (along >= len) {
        if (i <= first) return;
        for (uint32_t k = 0; k < 12; k += 4) at<uint32_t>(path, 0x3CC + k) = at<uint32_t>(p, k);
        i--;
        at<uint32_t>(path, 0x3C8) = at<uint32_t>(path, uint32_t(i) * 0x1C + 0x14);
    } else {
        const uint32_t base = at_start ? path + 0x3CC : q;
        float v = at<float>(p, 0x0C) * along;
        v = v + at<float>(base, 0);
        at<float>(path, 0x3CC) = v;
        v = at<float>(p, 0x10) * along;
        v = v + at<float>(base, 4);
        at<float>(path, 0x3D0) = v;
        v = at<float>(p, 8) - at<float>(base, 8);
        v = v * t;
        v = v + at<float>(base, 8);
        float rest = at_start ? at<float>(path, 0x3C8) : at<float>(p, 0x14);
        at<float>(path, 0x3D4) = v;
        rest = rest - along;
        at<float>(path, 0x3C8) = rest;
        SetXmmScalar(1, Bits(rest));
        SetXmmScalar(2, Bits(v));
    }
    const uint16_t points = uint16_t(i + 2);
    if (at<int16_t>(path, 0x384) < 0) {
        at<uint16_t>(path, 0x380) = points;
        return;
    }
    at<uint16_t>(path, 0x384) = uint16_t(at<uint16_t>(path, 0x384) - at<uint16_t>(path, 0x380));
    at<uint16_t>(path, 0x384) = uint16_t(at<uint16_t>(path, 0x384) + points);
    at<uint16_t>(path, 0x380) = points;
    if (at<int16_t>(path, 0x384) < 0) at<uint16_t>(path, 0x384) = 0;
}

// finds another live actor (+0x1360 >= 0) whose entity is near this one's (height squared under 0x0083eb6c, ground
// distance squared under 0x0083ee3c) and keeps its entity at +0x1390; unless this actor's +0x250 is 0x00987bc8, or
// 0x00201d40 says otherwise, only one whose +0x39c entity has a sentient counts. Kept from before if +0x1390 is set.
// eax and xmm0..xmm2 as the game leaves them
uint32_t Actor_FindNearbyActor(uint32_t actor) {
    uint32_t eax = at<uint32_t>(actor, 0x1390);
    if (eax != 0) return eax;
    const uint32_t ent = at<uint32_t>(actor, 0);
    const float ox = at<float>(ent, 0x140), oy = at<float>(ent, 0x144), oz = at<float>(ent, 0x148);
    uint32_t any = at<uint32_t>(actor, 0x250) == 0x00987BC8u ? 1 : 0;
    eax = any;
    float x0 = oz, x1 = 0.0f, x2 = 0.0f;
    bool set0 = true, set1 = false, set2 = false;
    if (any == 0) {
        any = eax = CallRegs(0x00201D40, {{&X86Context::edx, actor}}, {});
        set0 = false;
    }
    for (uint32_t s = kActors; s < kActors + 0x80; s += 4) {
        const uint32_t other = title_global<uint32_t>(s);
        if (other == 0) continue;
        eax = at<uint32_t>(other, 0x1360);
        if (int32_t(eax) < 0 || other == actor) continue;
        eax = at<uint32_t>(at<uint32_t>(other, 4), 0);
        const float dz = oz - at<float>(eax, 0x148);
        const float zz = dz * dz;
        x0 = dz, x1 = zz, set0 = set1 = true;
        if (zz >= g(0x0083EB6C)) continue;
        const float dy = at<float>(eax, 0x144) - oy;
        const float dx = at<float>(eax, 0x140) - ox;
        const float yy = dy * dy;
        const float xx = dx * dx;
        const float sum = yy + xx;
        x0 = dx, x1 = xx, x2 = sum, set2 = true;
        if (sum >= g(0x0083EE3C)) continue;
        eax = any;
        if (eax != 0) {
            eax = other + 0x39C;
            if (at<uint32_t>(other, 0x39C) == 0) continue;
            eax = CallRegs(0x00013860, {{&X86Context::eax, other + 0x39C}}, {});
            if (at<uint32_t>(eax, 0x244) == 0) continue;
        }
        at<uint32_t>(actor, 0x1390) = at<uint32_t>(other, 0);
        break;
    }
    if (set0) SetXmmScalar(0, Bits(x0));
    if (set1) SetXmmScalar(1, Bits(x1));
    if (set2) SetXmmScalar(2, Bits(x2));
    return eax;
}

// notes that the sentient (the argument) is suppressing the actor (ecx) from the line through point (eax) and
// point (ebx): for an actor that counts suppressions (+0x1308 not 0), and unless the sentient's entity has no
// client and its team is not the one the actor's team is wary of (0 -> none, 1 -> 2, 2 -> 1), a slot of the
// actor's 4 (0x001fa950) gets the time (+0x12a8), the sentient (+0x12ac) and the line's plane facing away from the
// actor's entity (+0x12b0, d at +0x12b8). A teammate's (+0x12bc = 1) clears the actor's path when it has one and
// tells the AI events (0x002b75c0); an enemy's goes to 0x000265a0 with its entity's +0x224 in the argument's slot.
// xmm0..xmm5 as the game leaves them; eax as the last call leaves it (not a result: a notify the entity has
// callbacks for leaves a stack address there, which differs from the game's)
uint32_t Actor_RegisterSuppression(uint32_t actor, uint32_t from, uint32_t to, uint32_t sentient) {
    X86Context& ctx = *t_ctx;
    const float count = float(at<int32_t>(actor, 0x1308));
    ctx.xmm[0].u[0] = Bits(count);  // cvtsi2ss: the other lanes stay
    X86Xmm& x3 = ctx.xmm[3];
    x3.u[0] = 0, x3.u[1] = 0, x3.u[2] = 0, x3.u[3] = 0;
    if (count == 0.0f) return (from & 0xFFFF00FFu) | 0x4200u;
    if (at<uint32_t>(at<uint32_t>(sentient, 0), 0x23C) == 0) {
        static constexpr uint32_t kWary[5] = {0, 2, 1, 0, 0};
        const uint32_t team = at<uint32_t>(at<uint32_t>(actor, 4), 4);
        if (at<uint32_t>(sentient, 4) != kWary[team]) return team;
    }
    const uint32_t slot = CallRegs(0x001FA950, {{&X86Context::edi, actor}}, {sentient});
    at<uint8_t>(at<uint32_t>(actor, 4), 0x5A) = 0;
    const uint32_t rec = actor + slot * 0x18;
    at<uint32_t>(rec, 0x12A8) = title_global<uint32_t>(kLevelTime);
    at<uint32_t>(rec, 0x12AC) = sentient;
    float nx = at<float>(from, 4) - at<float>(to, 4);
    float ny = at<float>(to, 0) - at<float>(from, 0);
    const uint32_t ent = at<uint32_t>(actor, 0);
    const float ex = at<float>(ent, 0x140);
    const float a = at<float>(from, 0) * nx;
    float d = at<float>(from, 4) * ny;
    d = d + a;
    float side = at<float>(ent, 0x144) * ny;
    const float b = ex * nx;
    side = side + b;
    float x3v = 0.0f;
    if (side > d) {
        nx = 0.0f - nx;
        side = 0.0f - ny;
        x3v = 0.0f - d;
        ny = side;
        d = x3v;
    }
    at<float>(rec, 0x12B0) = nx;
    at<float>(rec, 0x12B4) = ny;
    at<float>(rec, 0x12B8) = d;
    SetXmmScalar(0, Bits(nx));
    SetXmmScalar(1, Bits(ny));
    SetXmmScalar(2, Bits(d));
    SetXmmScalar(3, Bits(x3v));
    SetXmmScalar(4, Bits(side));
    SetXmmScalar(5, Bits(b));
    if (at<uint32_t>(at<uint32_t>(actor, 4), 4) == at<uint32_t>(sentient, 4)) {
        at<uint32_t>(rec, 0x12BC) = 1;
        if (at<int16_t>(actor, 0x740) > 0)
            CallRegs(0x001FFDB0, {{&X86Context::edi, actor}, {&X86Context::esi, from}, {&X86Context::ebp, sentient}}, {});
        return CallRegs(0x002B75C0, {{&X86Context::esi, ent}, {&X86Context::edi, actor}, {&X86Context::ebp, sentient}},
                        {title_global<uint32_t>(0x0097A730)});
    }
    title_global<uint32_t>(ctx.esp + 4) = at<uint32_t>(at<uint32_t>(sentient, 0), 0x224);
    return CallRegs(0x000265A0, {{&X86Context::edi, ent}, {&X86Context::esi, from}, {&X86Context::ebp, sentient}},
                    {title_global<uint32_t>(0x0097A7F4), ctx.esp + 4});
}

// the node at the other end of the path's current negotiation: the node of the current corner (+0x386, 0x1c
// bytes each, handle at +0x18) has a name (+0x38, compared from its 7th byte); the first linked node of type 0x11
// whose target name (+0x30, also from its 7th byte) is the same; 0 for none
uint32_t Path_GetNegotiationEndNode(uint32_t path) {
    const uint32_t table = title_global<uint32_t>(kPathNodeBlocks);
    const uint32_t node = PathNode_FromHandleInTable(path + uint32_t(int32_t(at<int16_t>(path, 0x386)) * 0x1C) + 0x18, table);
    uint32_t name = at<uint32_t>(node, 0x38);
    if (name == 0) return 0;
    name += 6;
    if (name == 0) return 0;
    const int32_t count = at<int16_t>(node, 0x62);
    const uint32_t links = at<uint32_t>(node, 0x64);
    for (int32_t i = 0; i < count; i++) {
        const uint32_t other = PathNode_FromHandleInTable(links + uint32_t(i) * 0xC, title_global<uint32_t>(kPathNodeBlocks));
        if (other == 0 || at<uint32_t>(other, 0x28) != 0x11) continue;
        uint32_t target = at<uint32_t>(other, 0x30);
        if (target == 0) continue;
        target += 6;
        if (target == 0) continue;
        uint32_t p = name, q = target;
        while (at<uint8_t>(p, 0) == at<uint8_t>(q, 0) && at<uint8_t>(p, 0) != 0) p++, q++;
        if (at<uint8_t>(p, 0) == at<uint8_t>(q, 0)) return other;
    }
    return 0;
}

// adds to the path's trim (+0x3b4) how far the origin (ebx) lies off the path's last legs: from the next-to-last
// corner (+0x380 - 1, corners 0x1c bytes) on to +0x382, while the sum of each leg's sideways offset times its length
// (+0x14) stays within 0x0083ebc8, the sum at the corner nearest the origin, plus the last leg's offset times its
// length less +0x3c8. Nothing when the current corner (+0x386) is at or past the next-to-last. eax and xmm0..xmm2
// as the game leaves them
uint32_t Path_AccumulateTrim(uint32_t path, uint32_t origin) {
    const int32_t cur = at<int16_t>(path, 0x386);
    int32_t i = int32_t(at<int16_t>(path, 0x380)) - 1;
    if (i <= cur) return uint32_t(cur);
    const float ox = at<float>(origin, 0), oy = at<float>(origin, 4);
    float dx = float(X87(double(ox) - double(at<float>(path + uint32_t(i - 1) * 0x1C, 0))));
    float dy = float(X87(double(oy) - double(at<float>(path + uint32_t(i - 1) * 0x1C, 4))));
    float best = float(CrtSqrt(X87(X87(double(dy) * double(dy)) + X87(double(dx) * double(dx)))));
    float sum = 0.0f, best_sum = 0.0f;
    for (uint32_t corner = path + uint32_t(i) * 0x1C;;) {
        dx = float(X87(double(at<float>(corner, 0)) - double(ox)));
        dy = float(X87(double(at<float>(corner, 4)) - double(oy)));
        const float d = float(CrtSqrt(X87(X87(double(dy) * double(dy)) + X87(double(dx) * double(dx)))));
        if (!(best < d)) {
            best = d;
            best_sum = sum;
        }
        i++;
        if (i >= at<int16_t>(path, 0x382)) break;
        float side = at<float>(corner, 0xC) * dy;
        const float b = at<float>(corner, 0x10) * dx;
        side = side - b;
        float w = at<float>(corner, 0x14) * std::bit_cast<float>(Bits(side) & 0x7FFFFFFFu);
        w = w + sum;
        sum = w;
        if (!(g(0x0083EBC8) >= w)) break;
        corner += 0x1C;
    }
    const uint32_t last = path + uint32_t(int32_t(at<int16_t>(path, 0x380)) - 2) * 0x1C;
    const float ly = at<float>(last, 4) - oy;
    const float lx = at<float>(last, 0) - ox;
    float side = at<float>(last, 0xC) * ly;
    const float b = at<float>(last, 0x10) * lx;
    float w = at<float>(last, 0x14) - at<float>(path, 0x3C8);
    side = side - b;
    w = w * std::bit_cast<float>(Bits(side) & 0x7FFFFFFFu);
    w = w + best_sum;
    const float trim = at<float>(path, 0x3B4) + w;
    at<float>(path, 0x3B4) = trim;
    SetXmmScalar(0, Bits(w));
    SetXmmScalar(1, Bits(trim));
    SetXmmScalar(2, Bits(side));
    return last;
}
namespace {
// xmm registers a function leaves behind (lane 0 only, the rest cleared), set when it returns
struct XmmOut {
    float v[8] = {};
    bool set[8] = {};
    float& operator[](int i) { set[i] = true; return v[i]; }
    uint32_t Done(uint32_t eax) {
        for (int i = 0; i < 8; i++) if (set[i]) SetXmmScalar(uint32_t(i), Bits(v[i]));
        return eax;
    }
};
}  // namespace

// the point (esi) is within sqrt(xmm4) of the path (ecx): near the lookahead's end (the position eax plus the
// lookahead direction +0x39c times its length +0x3b0) and level with or behind it along the lookahead; near the
// current leg (+0x388, when the lookahead's leg length +0x3b8 is not 0); or near any leg before it (corner at +0,
// direction +0xc, length +0x14, 0x1c bytes each). xmm0..xmm3, xmm5 and xmm6 as the game leaves them
uint32_t Path_IsPointNearPath(uint32_t path, uint32_t pos, uint32_t point, float r2) {
    XmmOut x;
    const float px = at<float>(point, 0), py = at<float>(point, 4);
    const float dirx = at<float>(path, 0x39C), diry = at<float>(path, 0x3A0), len = at<float>(path, 0x3B0);
    x[0] = dirx * len;
    x[0] = x[0] + at<float>(pos, 0);
    x[1] = diry * len;
    x[1] = x[1] + at<float>(pos, 4);
    x[5] = 0.0f;
    x[3] = py - x[1];
    x[2] = px - x[0];
    x[1] = diry * x[2];
    x[0] = dirx * x[3];
    x[0] = x[0] - x[1];
    x[1] = x[0] * x[0];
    if (r2 > x[1]) {
        x[0] = diry * x[3];
        x[1] = dirx * x[2];
        x[0] = x[0] + x[1];
        if (0.0f > x[0]) {
            x[0] = x[3] * x[3];
            x[1] = x[2] * x[2];
            x[0] = x[0] + x[1];
            if (r2 > x[0]) return x.Done(1);
        } else {
            x[1] = len;
            if (x[1] >= x[0]) return x.Done(1);
            x[1] = at<float>(pos, 4) - py;
            x[0] = at<float>(pos, 0) - px;
            x[2] = x[1] * x[1];
            x[1] = x[0] * x[0];
            x[2] = x[2] + x[1];
            if (r2 > x[2]) return x.Done(1);
        }
    }
    x[3] = at<float>(path, 0x3B8);
    const int32_t current = at<int16_t>(path, 0x388);
    if (!(x[3] == 0.0f)) {
        const uint32_t e = path + uint32_t(current) * 0x1C;
        x[1] = px - at<float>(e, 0);
        x[2] = py - at<float>(e, 4);
        x[0] = at<float>(e, 0xC);
        x[6] = at<float>(e, 0x10);
        x[6] = x[6] * x[1];
        x[0] = x[0] * x[2];
        x[0] = x[0] - x[6];
        x[6] = x[0] * x[0];
        if (r2 > x[6]) {
            x[0] = at<float>(e, 0x10) * x[2];
            x[6] = at<float>(e, 0xC) * x[1];
            x[0] = x[0] + x[6];
            if (0.0f > x[0]) {
                x[0] = x[2] * x[2];
                x[2] = x[1] * x[1];
                x[0] = x[0] + x[2];
                if (r2 > x[0]) return x.Done(1);
            } else {
                if (x[3] >= x[0]) return x.Done(1);
                x[0] = at<float>(e, 0xC) * x[3];
                x[0] = x[0] + x[1];
                x[1] = at<float>(e, 0x10) * x[3];
                x[1] = x[1] + x[2];
                x[2] = x[1] * x[1];
                x[1] = x[0] * x[0];
                x[2] = x[2] + x[1];
                if (r2 > x[2]) return x.Done(1);
            }
        }
    }
    for (int32_t i = current - 1; i >= 0; i--) {
        const uint32_t c = path + uint32_t(i) * 0x1C;
        x[2] = px - at<float>(c, 0);
        x[3] = py - at<float>(c, 4);
        x[0] = at<float>(c, 0xC);
        x[1] = x[2] * at<float>(c, 0x10);
        x[0] = x[0] * x[3];
        x[0] = x[0] - x[1];
        x[1] = x[0] * x[0];
        if (x[1] >= r2) continue;
        x[0] = at<float>(c, 0xC);
        x[1] = x[3] * at<float>(c, 0x10);
        x[0] = x[0] * x[2];
        x[0] = x[0] + x[1];
        if (0.0f > x[0]) {
            x[0] = x[3] * x[3];
            x[1] = x[2] * x[2];
            x[0] = x[0] + x[1];
            if (r2 > x[0]) return x.Done(1);
            continue;
        }
        x[1] = at<float>(c, 0x14);
        if (x[1] >= x[0]) return x.Done(1);
        x[0] = at<float>(c, 0xC) * x[1];
        x[1] = x[1] * at<float>(c, 0x10);
        x[0] = x[0] + x[2];
        x[1] = x[1] + x[3];
        x[2] = x[1] * x[1];
        x[1] = x[0] * x[0];
        x[2] = x[2] + x[1];
        if (r2 > x[2]) return x.Done(1);
    }
    return x.Done(0);
}
namespace {
float Abs(float v) { return std::bit_cast<float>(Bits(v) & 0x7FFFFFFFu); }

// the end of Path_StepBack: the trim (+0x3b4) grows by the step (times 0x0083eb58 unless flag 2 of +0x3bc is
// set) when it is above 0, at most to 0x0083eb40
void AddTrim(uint32_t path, XmmOut& x, int step) {
    const int other = 1 - step;
    if (!(at<uint8_t>(path, 0x3BC) & 2)) x[step] = x[step] * g(0x0083EB58);
    x[other] = at<float>(path, 0x3B4) + x[step];
    x[step] = g(0x0083EB40);
    at<float>(path, 0x3B4) = x[other];
    if (x[other] > x[step]) at<float>(path, 0x3B4) = x[step];
}
}  // namespace

// steps the path's end back toward the origin (edi): walks the legs from the next-to-last corner (+0x380 - 1) on
// to +0x382, adding each leg's sideways offset from the origin times its length to the trim, until the trim
// reaches +0x3b4 times 0x0083ece0 (the end is then put that far along the leg), the leg turns away from the
// lookahead (+0x39c), or a corner lies more than sqrt(0x0083eb40) away (flag 0x20 of +0x3bc). The new end goes to
// +0x3cc, its leg's length to +0x3c8 and its count to +0x380, and the trim (+0x3b4) grows by what is left. eax (the
// path) and xmm0..xmm7 as the game leaves them
uint32_t Path_StepBack(uint32_t path, uint32_t origin) {
    XmmOut x;
    const float ox = at<float>(origin, 0), oy = at<float>(origin, 4);
    int32_t i = int32_t(at<int16_t>(path, 0x380)) - 1;
    x[6] = 0.0f;
    x[5] = at<float>(path, 0x3B4) * g(0x0083ECE0);
    uint32_t edx = path + uint32_t(i) * 0x1C;
    uint32_t ecx = edx - 0x1C;
    uint32_t ebx;
    x[1] = at<float>(edx, -0x18) - oy;
    x[2] = at<float>(edx, -0x10);
    x[0] = at<float>(edx, -0x1C) - ox;
    x[2] = x[2] * x[1];
    x[1] = at<float>(edx, -0x0C);
    x[1] = x[1] * x[0];
    x[2] = x[2] - x[1];
    x[1] = at<float>(path, 0x3C8);
    x[7] = Abs(x[2]);
    x[2] = at<float>(edx, 4) - oy;
    x[1] = x[1] * x[7];
    x[0] = x[6] - x[1];
    x[1] = at<float>(edx, 0) - ox;
    x[3] = x[2] * x[2];
    x[4] = x[1] * x[1];
    x[3] = x[3] + x[4];
    if (x[3] > g(0x0083EB40)) goto far;
    ebx = edx;
step:
    x[3] = x[2] * at<float>(path, 0x3A0);
    x[4] = x[1] * at<float>(path, 0x39C);
    x[3] = x[3] + x[4];
    if (!(x[3] > x[6])) goto turned;
    x[4] = at<float>(ecx, 0x14) * x[7];
    x[3] = x[4] + x[0];
    x[0] = x[3];
    if (x[0] >= x[5]) goto reached;
    i++;
    ebx += 0x1C;
    if (i >= at<int16_t>(path, 0x382)) goto last;
    x[3] = at<float>(edx, 0xC) * x[2];
    x[2] = at<float>(edx, 0x10) * x[1];
    x[1] = at<float>(ebx, 0) - ox;
    x[3] = x[3] - x[2];
    x[2] = at<float>(ebx, 4) - oy;
    ecx = edx;
    x[7] = Abs(x[3]);
    x[3] = x[2] * x[2];
    x[4] = x[1] * x[1];
    x[3] = x[3] + x[4];
    edx = ebx;
    if (!(x[3] > g(0x0083EB40))) goto step;
far:
    at<uint32_t>(path, 0x3BC) |= 0x20;
stop:
    at<uint32_t>(path, 0x3CC) = at<uint32_t>(ecx, 0);
    at<uint32_t>(path, 0x3D0) = at<uint32_t>(ecx, 4);
    at<uint32_t>(path, 0x3D4) = at<uint32_t>(ecx, 8);
    if (i <= int32_t(at<int16_t>(path, 0x386)) + 1) x[1] = x[6];
    else x[1] = at<float>(path + uint32_t(i) * 0x1C, -0x24);
    at<float>(path, 0x3C8) = x[1];
    x[1] = at<float>(ecx, 0x14) * x[7];
    x[1] = x[1] + x[0];
    at<int16_t>(path, 0x380) = int16_t(i);
    if (!(x[6] >= x[1])) AddTrim(path, x, 1);
    return x.Done(path);
reached:
    x[3] = x[0] - x[5];
    x[3] = x[3] / x[4];
    x[0] = x[0] - x[4];
    goto part;
last:
    at<uint32_t>(path, 0x3C8) = at<uint32_t>(ecx, 0x14);
    at<uint32_t>(path, 0x3CC) = at<uint32_t>(edx, 0);
    at<uint32_t>(path, 0x3D0) = at<uint32_t>(edx, 4);
    at<uint32_t>(path, 0x3D4) = at<uint32_t>(edx, 8);
    at<uint16_t>(path, 0x380) = at<uint16_t>(path, 0x382);
    if (!(x[6] >= x[0])) AddTrim(path, x, 0);
    return x.Done(path);
turned:
    x[2] = at<float>(ecx, 0);
    x[1] = at<float>(ecx, 4) - oy;
    x[2] = x[2] - ox;
    x[1] = x[1] * at<float>(path, 0x3A0);
    x[2] = x[2] * at<float>(path, 0x39C);
    x[1] = x[1] + x[2];
    if (!(x[1] > x[6])) goto stop;
    x[2] = x[3] - x[1];
    x[3] = x[3] / x[2];
part:
    x[2] = at<float>(ecx, 0x14) * x[3];
    if (!(x[2] >= at<float>(ecx, 0x14))) {
        x[1] = at<float>(ecx, 0x14) - x[2];
        at<float>(path, 0x3C8) = x[1];
        x[1] = x[1] * x[7];
        x[1] = x[1] + x[0];
        x[0] = x[1];
        x[1] = at<float>(ecx, 0xC) * x[2];
        x[1] = x[1] + at<float>(edx, 0);
        at<float>(path, 0x3CC) = x[1];
        x[1] = at<float>(ecx, 0x10) * x[2];
        x[1] = x[1] + at<float>(edx, 4);
        at<float>(path, 0x3D0) = x[1];
        x[1] = at<float>(ecx, 8) - at<float>(edx, 8);
        x[1] = x[1] * x[3];
        x[1] = x[1] + at<float>(edx, 8);
        at<float>(path, 0x3D4) = x[1];
    } else {
        i--;
        if (i <= at<int16_t>(path, 0x386)) return x.Done(path);
        at<uint32_t>(path, 0x3CC) = at<uint32_t>(ecx, 0);
        at<uint32_t>(path, 0x3D0) = at<uint32_t>(ecx, 4);
        at<uint32_t>(path, 0x3D4) = at<uint32_t>(ecx, 8);
        at<uint32_t>(path, 0x3C8) = at<uint32_t>(path + uint32_t(i) * 0x1C, -0x08);
    }
    i++;
    at<int16_t>(path, 0x380) = int16_t(i);
    if (!(x[6] >= x[0])) AddTrim(path, x, 0);
    return x.Done(path);
}
namespace {
// eax after a compare of a with b and lahf (ah: ZF, PF, bit 1, CF)
uint32_t LahfCompare(uint32_t eax, float a, float b) {
    const bool nan = a != a || b != b;
    const uint32_t ah = ((nan || a == b) ? 0x40u : 0u) | (nan ? 4u : 0u) | 2u | ((nan || a < b) ? 1u : 0u);
    return (eax & 0xFFFF00FFu) | (ah << 8);
}

// the end of Path_RefreshForwardLookahead: the lookahead direction (+0x3a8) to unit length unless its length is
// already 0x0083eafc; eax as the square root and the game's lahf leave it
uint32_t NormalizeLookahead(uint32_t path, XmmOut& x, bool last) {
    uint32_t eax;
    const float len = float(CrtSqrt(double(x[2]), &eax));
    const uint32_t r = LahfCompare(eax, len, g(0x0083EAFC));
    if (len == g(0x0083EAFC)) return r;
    x[0] = g(0x0083EB20) / len;
    x[1] = at<float>(path, 0x3A8) * x[0];
    if (last) {
        x[0] = x[0] * at<float>(path, 0x3AC);
        at<float>(path, 0x3A8) = x[1];
        at<float>(path, 0x3AC) = x[0];
        return r;
    }
    at<float>(path, 0x3A8) = x[1];
    x[1] = at<float>(path, 0x3AC) * x[0];
    at<float>(path, 0x3AC) = x[1];
    return r;
}
}  // namespace

// the path's forward lookahead direction (+0x3a8): the lookahead (+0x39c) itself for a path of one leg, flag 1 of
// +0x3bc, or an end (+0x3cc) ahead along it from the origin (ecx) moved on by the lookahead length (+0x3b0, at most
// 0x0083eb3c); otherwise toward the point on the legs behind, from the last corner ahead of that point back to the
// current one (+0x386), where the sideways offsets times the leg lengths add up to the trim (+0x3b4), as a unit
// vector. eax and xmm0..xmm7 as the game leaves them
uint32_t Path_RefreshForwardLookahead(uint32_t path, uint32_t origin) {
    XmmOut x;
    const int32_t n = at<int16_t>(path, 0x380);
    uint32_t eax;
    if (n <= 1 || (at<uint8_t>(path, 0x3BC) & 1)) {
        eax = at<uint32_t>(path, 0x39C);
        at<uint32_t>(path, 0x3A8) = eax;
        at<uint32_t>(path, 0x3AC) = at<uint32_t>(path, 0x3A0);
        return eax;
    }
    x[1] = at<float>(path, 0x3B0);
    x[0] = g(0x0083EB3C);
    if (x[1] > x[0]) {
        x[2] = at<float>(path, 0x39C) * x[0];
        x[3] = at<float>(path, 0x3A0);
        x[2] = x[2] + at<float>(origin, 0);
        x[3] = x[3] * x[0];
    } else {
        x[2] = at<float>(path, 0x3B0) * at<float>(path, 0x39C);
        x[3] = at<float>(path, 0x3B0);
        x[2] = x[2] + at<float>(origin, 0);
        x[3] = x[3] * at<float>(path, 0x3A0);
    }
    x[3] = x[3] + at<float>(origin, 4);
    x[6] = at<float>(path, 0x3CC) - x[2];
    x[5] = at<float>(path, 0x3D0) - x[3];
    x[4] = at<float>(path, 0x39C);
    x[7] = 0.0f;
    x[1] = x[6];
    x[0] = x[5] * at<float>(path, 0x3A0);
    x[4] = x[4] * x[1];
    x[4] = x[4] + x[0];
    if (x[4] > x[7]) {
        at<uint32_t>(path, 0x3A8) = at<uint32_t>(path, 0x39C);
        eax = at<uint32_t>(path, 0x3A0);
        at<uint32_t>(path, 0x3AC) = eax;
        return x.Done(eax);
    }
    const int32_t current = at<int16_t>(path, 0x386);
    int32_t i = n - 2;
    bool first = true;
    uint32_t c = path + uint32_t(i) * 0x1C;
    for (;; first = false) {
        if (i < current) {
            eax = at<uint32_t>(path, 0x39C);
            at<uint32_t>(path, 0x3A8) = eax;
            at<uint32_t>(path, 0x3AC) = at<uint32_t>(path, 0x3A0);
            return x.Done(eax);
        }
        x[1] = at<float>(c, 0) - x[2];
        x[0] = at<float>(c, 4) - x[3];
        x[4] = at<float>(path, 0x39C);
        x[0] = x[0] * at<float>(path, 0x3A0);
        x[4] = x[4] * x[1];
        x[4] = x[4] + x[0];
        if (!(x[7] >= x[4])) break;
        i--;
        c -= 0x1C;
    }
    if (first) {
        x[0] = at<float>(path, 0x3C8);
    } else {
        x[6] = at<float>(c, 0x1C) - x[2];
        x[5] = at<float>(c, 0x20) - x[3];
        x[0] = at<float>(c, 0x14);
    }
    x[5] = x[5] * at<float>(path, 0x3A0);
    x[1] = at<float>(path, 0x39C);
    x[7] = at<float>(c, 0xC);
    x[1] = x[1] * x[6];
    x[6] = at<float>(c, 4);
    x[1] = x[1] + x[5];
    x[5] = x[1];
    x[5] = x[5] - x[4];
    x[4] = at<float>(path, 0x3B4);
    x[1] = x[1] / x[5];
    x[5] = at<float>(c, 0);
    x[6] = x[6] - x[3];
    x[7] = x[7] * x[6];
    x[6] = at<float>(c, 0x10);
    x[5] = x[5] - x[2];
    x[6] = x[6] * x[5];
    x[7] = x[7] - x[6];
    x[1] = x[1] * x[0];
    x[0] = x[0] - x[1];
    x[1] = std::bit_cast<float>(Bits(x[7]) & 0x7FFFFFFFu);
    x[0] = x[0] * x[1];
    if (x[0] >= x[4]) {
        x[0] = x[0] - x[4];
        x[4] = at<float>(c, 0);
        x[0] = x[0] / x[1];
    } else {
        for (;;) {
            if (i <= current) {
                c = path + uint32_t(current) * 0x1C;
                x[0] = at<float>(c, 0) - x[2];
                at<float>(path, 0x3A8) = x[0];
                x[0] = at<float>(c, 4) - x[3];
                at<float>(path, 0x3AC) = x[0];
                x[1] = at<float>(path, 0x3A8);
                x[2] = x[1] * x[1];
                x[1] = x[0];
                x[1] = x[1] * x[0];
                x[2] = x[2] + x[1];
                return x.Done(NormalizeLookahead(path, x, true));
            }
            const uint32_t prev = c - 0x1C;
            x[5] = at<float>(prev, 0) - x[2];
            x[1] = at<float>(prev, 4) - x[3];
            x[6] = at<float>(prev, 0x10);
            x[1] = x[1] * at<float>(prev, 0xC);
            x[6] = x[6] * x[5];
            x[5] = at<float>(prev, 0x14);
            x[1] = x[1] - x[6];
            x[1] = std::bit_cast<float>(Bits(x[1]) & 0x7FFFFFFFu);
            x[5] = x[5] * x[1];
            x[5] = x[5] + x[0];
            i--;
            c = prev;
            x[0] = x[5];
            if (!(x[4] > x[0])) break;
        }
        x[0] = x[0] - x[4];
        x[4] = at<float>(c, 0);
        x[0] = x[0] / x[1];
    }
    x[1] = at<float>(c, 0xC) * x[0];
    x[4] = x[4] - x[1];
    x[4] = x[4] - x[2];
    at<float>(path, 0x3A8) = x[4];
    x[1] = at<float>(c, 0x10) * x[0];
    x[0] = at<float>(c, 4);
    x[0] = x[0] - x[1];
    x[1] = x[4];
    x[2] = x[1];
    x[0] = x[0] - x[3];
    x[2] = x[2] * x[1];
    x[1] = x[0];
    x[1] = x[1] * x[0];
    x[2] = x[2] + x[1];
    at<float>(path, 0x3AC) = x[0];
    return x.Done(NormalizeLookahead(path, x, false));
}
namespace {
// atan(t) for t in [0, 0x0083eb24] by the game's odd polynomial (t + c3 t^3 + c5 t^5 + c7 t^7)
void AtanSmall(XmmOut& x, float t) {
    x[2] = t * t;
    x[0] = x[2] * t;
    x[1] = x[0];
    x[0] = x[0] * g(0x0083EE9C);
    x[1] = x[1] * x[2];
    x[3] = x[1];
    x[1] = x[1] * g(0x0083EE98);
    x[3] = x[3] * x[2];
    x[3] = x[3] * g(0x0083EE94);
    x[1] = x[1] + x[3];
    x[0] = x[0] + x[1];
    x[0] = x[0] + t;
}

// the same above it, from s = sqrt(|(1 - t) * 0x0083eb24|), into xmm4
void AtanLarge(XmmOut& x, float t) {
    float u = float(X87(X87(double(g(0x0083EB20)) - double(t)) * double(g(0x0083EB24))));
    u = std::bit_cast<float>(Bits(u) & 0x7FFFFFFFu);
    const float s = float(CrtSqrt(double(u)));
    x[2] = s;
    x[3] = s * s;
    x[0] = x[3] * s;
    x[2] = x[2] * g(0x0083EBA8);
    x[1] = x[0];
    x[0] = x[0] * g(0x0083EE90);
    x[1] = x[1] * x[3];
    x[4] = x[1];
    x[1] = x[1] * g(0x0083ED2C);
    x[4] = x[4] * x[3];
    x[4] = x[4] * g(0x0083EE8C);
    x[4] = x[4] - x[1];
    x[4] = x[4] - x[0];
    x[4] = x[4] - x[2];
    x[4] = x[4] + g(0x0083EE88);
}

// by cover node type 2 to 11: the sentient record the check notes, the yaw arc's two ends and the distance squared
// within which any yaw is fine
struct CoverArc {
    uint32_t record, high, low, near;
};
constexpr CoverArc kCoverArcs[10] = {
    {0x00987B18, 0x0083EFAC, 0x0083EF1C, 0x0083EFA8}, {0x00987AD8, 0x0083EFAC, 0x0083EF1C, 0x0083EFA8},
    {0x00987AF8, 0x0083EFB4, 0x0083EE38, 0x0083EFB0}, {0x00987B08, 0x0083EFAC, 0x0083EE38, 0x0083EFA8},
    {0x00987AE8, 0x0083EFB4, 0x0083EF1C, 0x0083EFA8}, {0x00987B38, 0x0083EFAC, 0x0083EE38, 0x0083EFA8},
    {0x00987B28, 0x0083EFB4, 0x0083EF1C, 0x0083EFA8}, {0x00987AC8, 0x0083EFAC, 0x0083EF1C, 0x0083EFA8},
    {0x00987AA8, 0x0083EFAC, 0x0083EF1C, 0x0083EFA8}, {0x00987AB8, 0x0083EFB4, 0x0083EE38, 0x0083EFA8},
};
}  // namespace

// the cover node (eax, or the node of the actor's sentient +0x48) covers the actor (edx) against the enemy (the
// first argument, else the actor's +0x1310 at +0x2c0): the enemy is more than its type's near distance away and its
// yaw from the node, less the node's yaw (+0x50) as a 16-bit angle, is inside the type's arc. The type's record
// goes to *second argument when that is not 0; the arc's ends are kept in the argument slots (esp+8 the high end,
// esp+4 the low). eax and xmm0..xmm4 as the game leaves them
uint32_t Actor_IsCoverValidAgainst(uint32_t node, uint32_t actor, uint32_t enemy, uint32_t out, uint32_t args) {
    XmmOut x;
    uint32_t record = 0;
    uint32_t eax = 0;
    if (node == 0) node = PathNode_FromHandleInTable(at<uint32_t>(actor, 4) + 0x48, title_global<uint32_t>(kPathNodeBlocks));
    const uint32_t type = node ? at<uint32_t>(node, 0x28) - 2 : 10;
    if (type <= 9) {
        const CoverArc& arc = kCoverArcs[type];
        record = arc.record;
        const float high = g(arc.high), low = g(arc.low);
        title_global<float>(args + 4) = high;
        title_global<float>(args) = low;
        x[0] = low;
        x[2] = g(arc.near);
        uint32_t pos = 0;
        if (enemy != 0) pos = at<uint32_t>(enemy, 0) + 0x140;
        else if (at<uint32_t>(actor, 0x1310) != 0) pos = at<uint32_t>(actor, 0x1310) + 0x2C0;
        if (pos != 0) {
            const float dx = at<float>(pos, 0) - at<float>(node, 0x44);
            x[3] = at<float>(pos, 4) - at<float>(node, 0x48);
            x[4] = at<float>(pos, 8) - at<float>(node, 0x4C);
            const float dy = x[3];
            x[1] = dx * dx;
            x[3] = x[4] * x[4];
            x[0] = dy * dy;
            x[3] = x[3] + x[1];
            x[3] = x[3] + x[0];
            if (!(x[2] > x[3])) {
                const float ax = std::bit_cast<float>(Bits(dx) & 0x7FFFFFFFu);
                const float ay = std::bit_cast<float>(Bits(dy) & 0x7FFFFFFFu);
                const double sum = X87(double(ay) + double(ax));
                if (double(g(0x0083ED20)) == sum) {
                    x[0] = 0.0f;
                } else {
                    const float len = float(CrtSqrt(X87(double(x[1]) + double(x[0]))));
                    const float inv = float(X87(double(g(0x0083EB20)) / double(len)));
                    x[0] = ay;
                    x[1] = ax;
                    x[4] = inv;
                    if (ay > ax) {
                        x[4] = x[4] * ax;
                        const float t = x[4];
                        if (g(0x0083EB24) > t) {
                            AtanSmall(x, t);
                            x[4] = x[0];
                        } else {
                            AtanLarge(x, t);
                        }
                        x[0] = g(0x0083ED0C) - x[4];
                    } else {
                        x[4] = x[4] * ay;
                        const float t = x[4];
                        if (g(0x0083EB24) > t) {
                            AtanSmall(x, t);
                        } else {
                            AtanLarge(x, t);
                            x[0] = x[4];
                        }
                    }
                    x[1] = 0.0f;
                    if (0.0f > dx) {
                        x[2] = g(0x0083ED00) - x[0];
                        x[0] = x[2];
                    }
                    if (0.0f > dy) {
                        x[1] = 0.0f - x[0];
                        x[0] = x[1];
                    }
                }
                x[0] = x[0] * g(0x0083EFA4);
                x[0] = x[0] - at<float>(node, 0x50);
                x[0] = x[0] * g(0x0083EBD8);
                x[1] = high;
                x[2] = low;
                const uint32_t yaw = uint32_t(sse_cvtt(x[0])) & 0xFFFF;
                x[0] = float(int32_t(yaw));
                x[0] = x[0] * g(0x0083EBD4);
                if (high > low) eax = (high > x[0] && x[0] > low) ? 0 : 1;
                else eax = (high > x[0] || x[0] > low) ? 0 : 1;
            }
        }
    }
    if (out != 0) at<uint32_t>(out, 0) = record;
    return x.Done(eax);
}

// asks the other live actors (+0x1360 >= 0, not the one at +0x1390) standing within sqrt(0x0083ee3c) of the
// actor's goal point (+0x290) but not that close to the actor's own entity to move aside: each one's +0x1390 gets
// this actor's entity unless it already has one. 1 in eax when none was asked; xmm0..xmm3 as the game leaves them
uint32_t Actor_AskActorsToMoveAside(uint32_t actor) {
    const float k = g(0x0083EE3C);
    XmmOut x;
    x[0] = k;
    uint32_t eax = 1;
    const float gx = at<float>(actor, 0x290), gy = at<float>(actor, 0x294);
    for (uint32_t slot = kActors; slot < kActors + 0x80; slot += 4) {
        const uint32_t other = title_global<uint32_t>(slot);
        if (other == 0 || at<int32_t>(other, 0x1360) < 0 || other == actor) continue;
        const uint32_t ent = at<uint32_t>(other, 0);
        if (ent == at<uint32_t>(actor, 0x1390)) continue;
        float dy = at<float>(ent, 0x144) - gy;
        x[1] = at<float>(ent, 0x140) - gx;
        x[3] = dy * dy;
        x[2] = x[1] * x[1];
        x[3] = x[3] + x[2];
        if (x[3] >= k) continue;
        const uint32_t self = at<uint32_t>(actor, 0);
        dy = at<float>(ent, 0x144) - at<float>(self, 0x144);
        x[1] = at<float>(ent, 0x140) - at<float>(self, 0x140);
        x[3] = dy * dy;
        x[2] = x[1] * x[1];
        x[3] = x[3] + x[2];
        if (k > x[3]) continue;
        if (at<uint32_t>(other, 0x1390) == 0) at<uint32_t>(other, 0x1390) = self;
        eax = 0;
    }
    return x.Done(eax);
}

// empties the path: no corners (+0x380) and no end (+0x382)
void Path_Clear(uint32_t path) {
    at<uint16_t>(path, 0x380) = 0;
    at<uint16_t>(path, 0x382) = 0;
}

// the path's lookahead direction (+0x39c, 2 floats) into out
void Path_GetLookaheadDir(uint32_t path, uint32_t out) {
    at<uint32_t>(out, 0) = at<uint32_t>(path, 0x39C);
    at<uint32_t>(out, 4) = at<uint32_t>(path, 0x3A0);
}

// the path's +0x390 point (3 floats) into out
void Path_GetPoint390(uint32_t path, uint32_t out) {
    at<uint32_t>(out, 0) = at<uint32_t>(path, 0x390);
    at<uint32_t>(out, 4) = at<uint32_t>(path, 0x394);
    at<uint32_t>(out, 8) = at<uint32_t>(path, 0x398);
}

// clears the actor's +0x1e8 and takes value as its +0x200 when it is above 0x0083eb5c
void Actor_SetValue200(uint32_t actor, float value) {
    at<uint32_t>(actor, 0x1E8) = 0;
    if (value > g(0x0083EB5C)) at<float>(actor, 0x200) = value;
}

// sets +4 of the object to value when it differs
void Sentient_SetField4(uint32_t object, uint32_t value) {
    if (at<uint32_t>(object, 4) != value) at<uint32_t>(object, 4) = value;
}

// clears the sentient's goal yaw (+0x20) to 0x0083eb34; xmm0 as the game leaves it
void Sentient_ClearGoalYaw(uint32_t sentient) {
    const float v = g(0x0083EB34);
    SetXmmScalar(0, Bits(v));
    at<float>(sentient, 0x20) = v;
}

// the radius (xmm0, at least 0x0083100c) at +0x18 and its square at +0x1c; xmm0 and xmm1 as the game leaves them
void Sentient_SetRadius(uint32_t sentient) {
    X86Context& ctx = *t_ctx;
    const float minimum = g(0x0083100C);
    if (minimum > std::bit_cast<float>(ctx.xmm[0].u[0])) SetXmmScalar(0, Bits(minimum));
    const float r = std::bit_cast<float>(ctx.xmm[0].u[0]);
    ctx.xmm[1] = ctx.xmm[0];
    const float sq = r * r;
    ctx.xmm[1].u[0] = Bits(sq);
    at<float>(sentient, 0x18) = r;
    at<float>(sentient, 0x1C) = sq;
}

// clears the sentient's byte +0x5a
void Sentient_ClearByte5A(uint32_t sentient) { at<uint8_t>(sentient, 0x5A) = 0; }

// clears a node reference: the word +4, the dword +0 and the word +6
void AI_ClearNodeRef(uint32_t ref) {
    at<uint16_t>(ref, 4) = 0;
    at<uint32_t>(ref, 0) = 0;
    at<uint16_t>(ref, 6) = 0;
}

// the path (+0x3c0 of an actor) ends on a node (the word +0x18 of its last point) where the point before it has
// none, without flag 0x20 (+0x3bc) and with a lookahead (+0x3b4) above 0.001; and it was cut short (+0x380 count
// against +0x382) or its last point is not +0x3cc. xmm0 as the game leaves it
bool Path_EndsOnNewNode(uint32_t path) {
    const int16_t count = at<int16_t>(path, 0x380);
    if (int32_t(count) - 1 <= int32_t(at<int16_t>(path, 0x386))) return false;
    const uint32_t end = path + uint32_t(int32_t(count)) * 0x1C;  // just past the last point
    const uint16_t last = at<uint16_t>(end - 4, 0);
    if (last == 0 || last == 0xFFFF) return false;
    const uint16_t before = at<uint16_t>(end - 0x20, 0);
    if (before != 0 && before != 0xFFFF) return false;
    if (at<uint8_t>(path, 0x3BC) & 0x20) return false;
    const float minimum = g(0x0083EB4C);
    SetXmmScalar(0, Bits(minimum));
    if (minimum >= at<float>(path, 0x3B4)) return false;
    if (count != at<int16_t>(path, 0x382)) return true;
    for (uint32_t i = 0; i < 12; i += 4) {
        const float v = at<float>(path, 0x3CC + i);
        SetXmmScalar(0, Bits(v));
        if (!(v == at<float>(end - 0x1C, i))) return true;
    }
    return false;
}

// the leader the actor follows (+0x7c8, with its entity +0x7cc), in move modes 1 and 7 (+0x278) only: up the chain
// of leaders (+0x7c8) to the one that leads itself, kept while its time (+0x7c0, plus 0x008dda9c once the time at
// +0x328 of its entity has come) has not run out and it does not follow this actor's entity; else none
void Actor_UpdateFollowLeader(uint32_t actor) {
    const uint32_t mode = at<uint32_t>(actor, 0x278);
    if (mode == 1 || mode == 7) {
        if (at<uint32_t>(actor, 0x7C8) == actor) return;
        uint32_t lead = actor;
        for (;;) {
            lead = at<uint32_t>(lead, 0x7C8);
            if (lead == 0) break;
            if (at<uint32_t>(lead, 0x7C8) != lead) continue;
            uint32_t until = at<uint32_t>(lead, 0x7C0);
            const int32_t now = title_global<int32_t>(kLevelTime);
            if (now >= at<int32_t>(at<uint32_t>(lead, 0), 0x328)) until += title_global<uint32_t>(0x008DDA9C);
            if (now < Wrap(until) && at<uint32_t>(actor, 0) != at<uint32_t>(lead, 0x7CC)) {
                at<uint32_t>(actor, 0x7C8) = lead;
                at<uint32_t>(actor, 0x7CC) = at<uint32_t>(lead, 0x7CC);
                return;
            }
            break;
        }
    }
    at<uint32_t>(actor, 0x7C8) = 0;
    at<uint32_t>(actor, 0x7CC) = 0;
}

// the list (a count +4, a hit counter +6, 0x1c-byte entries from +8) has an entry at exactly the point a (+0xc) and
// within 0x0083eba8 of the point b (+0, each axis by the x87): its counter is counted up and the answer is 1
bool AI_PointList_CountMatch(uint32_t list, uint32_t a, uint32_t b) {
    for (int32_t i = 0; i < int32_t(at<int16_t>(list, 4)); i++) {
        const uint32_t e = list + 8 + uint32_t(i) * 0x1C;
        bool same = true;
        for (uint32_t k = 0; k < 12 && same; k += 4) {
            const float v = at<float>(a, k);
            SetXmmScalar(0, Bits(v));
            same = v == at<float>(e, 0x0C + k);
        }
        if (!same) continue;
        bool near = true;
        for (uint32_t k = 0; k < 12 && near; k += 4) {
            const double d = std::fabs(X87(double(at<float>(b, k)) - double(at<float>(e, k))));
            near = double(g(0x0083EBA8)) > d;
        }
        if (!near) continue;
        at<uint16_t>(list, 6) += 1;
        return true;
    }
    return false;
}

// the goal radius the actor keeps to (returned in xmm0): with an enemy (+0x3c of its sentient) outside state 5,
// the sentient's goal radius (+0x18; with +0x1390 set, 0x0083ee38 when not above it); else 0x0083eb24 when the
// entity it is sent to (+8) is a sentient not of the enemy team, its goal node (+0x50) is valid and +0x7de is 0;
// else the goal radius with mode 1, +0x79c otherwise. esp and esi are the game's at entry (the enemy-team table is
// read from the game's stack, as the game does); eax as the game leaves it
float Actor_GetGoalRadius(uint32_t actor, uint32_t mode, uint32_t esp, uint32_t esi, uint32_t& eax) {
    const uint32_t s = at<uint32_t>(actor, 4);
    eax = at<uint32_t>(s, 0x3C);
    if (eax != 0 && at<uint32_t>(actor, 0xA4) != 5) {
        eax = at<uint32_t>(actor, 0x1390);
        const float r = at<float>(s, 0x18);
        if (eax != 0) {
            const float minimum = g(0x0083EE38);
            SetXmmScalar(1, Bits(r));
            if (!(r > minimum)) return minimum;
        }
        return r;
    }
    eax = at<uint32_t>(s, 8);
    if (eax != 0) {
        eax = at<uint32_t>(eax, 0x244);
        if (eax != 0) {
            title_global<uint32_t>(esp - 0x18) = esi;
            const uint32_t table[5] = {0, 2, 1, 0, 0};
            for (uint32_t i = 0; i < 5; i++) title_global<uint32_t>(esp - 0x14 + i * 4) = table[i];
            const uint32_t team = at<uint32_t>(s, 4);
            if (at<uint32_t>(eax, 4) != title_global<uint32_t>(esp - 0x14 + team * 4)) {
                eax = PathNode_HandleIsValid(s + 0x50) ? 1 : 0;
                if (eax != 0) {
                    eax = (eax & 0xFFFFFF00u) | at<uint8_t>(actor, 0x7DE);
                    if ((eax & 0xFF) == 0) return g(0x0083EB24);
                }
            }
        }
    }
    if (mode == 1) return at<float>(s, 0x18);
    return at<float>(actor, 0x79C);
}

// the actor is at its goal: level with the sentient's goal (+0xc, the height difference squared at most
// 0x0083eb6c) and within the goal radius on the ground; and with a path (+0x740) that ends at the goal (+0x750),
// no longer than the goal radius (+0x18) times 0x0083eba8. eax goes to Actor_GetGoalRadius; esp, edi and esi are the
// game's at entry; xmm0 as the game leaves it
bool Actor_IsAtGoal(uint32_t actor, uint32_t eax, uint32_t esp, uint32_t edi, uint32_t esi) {
    // the game's pushes for its call of Actor_GetGoalRadius: edi, the mode, the return address
    title_global<uint32_t>(esp - 4) = edi;
    title_global<uint32_t>(esp - 8) = eax;
    title_global<uint32_t>(esp - 0xC) = 0x00203059;
    uint32_t unused;
    const float r = Actor_GetGoalRadius(actor, eax, esp - 0xC, esi, unused);
    SetXmmScalar(0, Bits(r));
    const uint32_t ent = at<uint32_t>(actor, 0), s = at<uint32_t>(actor, 4);
    const float dz = at<float>(ent, 0x148) - at<float>(s, 0x14);
    const float dx = at<float>(ent, 0x140) - at<float>(s, 0x0C);
    const float dy = at<float>(ent, 0x144) - at<float>(s, 0x10);
    if (dz * dz > g(0x0083EB6C)) return false;
    const float yy = dy * dy;
    const float xx = dx * dx;
    if (yy + xx > r * r) return false;
    if (at<int16_t>(actor, 0x740) <= 0) return true;
    for (uint32_t i = 0; i < 12; i += 4) {
        const float v = at<float>(actor, 0x750 + i);
        if (i == 0) SetXmmScalar(0, Bits(v));
        if (!(v == at<float>(s, 0x0C + i))) return true;
    }
    const float distance = at<float>(s, 0x18) * g(0x0083EBA8);
    SetXmmScalar(1, Bits(distance));
    return !Path_IsLongerThan(actor + 0x3C0, distance);
}

// the sentient's goal becomes the point (+0xc) and its goal yaw is cleared (+0x20 = -1): a new point drops the goal
// node (+0x50, with the claim it held) and +8, and its actor (entity +0x240) clears its path, +0x834, and notes
// whether it is at the goal already (+0x7df). esp is the game's at entry (its argument slot's low word is cleared,
// as the game does); eax as the game leaves it
uint32_t Sentient_SetGoalPoint(uint32_t point, uint32_t esp, uint32_t eax) {
    const uint32_t arg = esp + 4;
    const uint32_t s = title_global<uint32_t>(arg);
    at<float>(s, 0x20) = g(0x0083EB34);
    bool same = true;
    for (uint32_t i = 0; i < 12 && same; i += 4) {
        const float v = at<float>(point, i);
        SetXmmScalar(0, Bits(v));
        eax = LahfCompare(eax, v, at<float>(s, 0x0C + i));
        same = v == at<float>(s, 0x0C + i);
    }
    if (same) return eax;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(s, 0x0C + i) = at<uint32_t>(point, i);
    at<uint32_t>(s, 8) = 0;
    eax = at<uint32_t>(point, 8);
    title_global<uint16_t>(arg) = 0;
    {
        Pushed slot(title_global<uint32_t>(arg));
        eax = Sentient_SetGoalNode(s, slot.addr(), eax);
    }
    const uint32_t actor = at<uint32_t>(at<uint32_t>(s, 0), 0x240);
    if (actor == 0) return eax;
    ClearPath(actor);
    at<uint32_t>(actor, 0x834) = 0;
    // the game's pushes: ebx, ebp, edi, esi, the return address
    const X86Context& ctx = *t_ctx;
    const uint32_t pushed[5] = {ctx.ebx, ctx.ebp, ctx.edi, ctx.esi, 0x002035FB};
    for (uint32_t i = 0; i < 5; i++) title_global<uint32_t>(esp - 4 - i * 4) = pushed[i];
    const bool at_goal = Actor_IsAtGoal(actor, 1, esp - 0x14, actor, actor + 0x3C0);
    at<uint8_t>(actor, 0x7DF) = at_goal ? 1 : 0;
    return at_goal ? 1 : 0;
}

// the actor's entity is not on the node, the sentient's claimed node (+0x48), and is 0x0083ecf4 or more from it
// (squared, by the node's origin +0x44); xmm0 as the game leaves it
bool Actor_IsAwayFromNode(uint32_t actor, uint32_t node) {
    const uint32_t claimed = PathNode_FromHandleInTable(at<uint32_t>(actor, 4) + 0x48, title_global<uint32_t>(kPathNodeBlocks));
    if (node == claimed) return false;
    const uint32_t ent = at<uint32_t>(actor, 0);
    const float dz = at<float>(ent, 0x148) - at<float>(node, 0x4C);
    const float dy = at<float>(ent, 0x144) - at<float>(node, 0x48);
    const float dx = at<float>(ent, 0x140) - at<float>(node, 0x44);
    float d = dz * dz;
    const float yy = dy * dy;
    const float xx = dx * dx;
    const float limit = g(0x0083ECF4);
    SetXmmScalar(0, Bits(limit));
    d = d + yy;
    d = d + xx;
    SetXmmScalar(1, Bits(xx));
    SetXmmScalar(2, Bits(yy));
    SetXmmScalar(3, Bits(d));
    return !(limit > d);
}

// new look angles (xmm1, xmm2) for the controller at ecx, reached over the time given (seconds, on the stack): the
// current angles (+0x208, +0x20c) are what is left of the last change at its rates (+0x220, +0x224) for the time to
// its end (+0x21c), each kept in 0..0x0083eb60; the new ones stored, the end time is now plus the time in ms
// (0x0083ec74), and the rates are the differences times 0x0083eb4c over the time (0x0083ece4 for a time of 0).
// Nothing changes for the same angles. xmm0 to xmm5 and eax as the game leaves them
void AI_SetLookAnglesOverTime(uint32_t obj, float time) {
    X86Context& ctx = *t_ctx;
    const float a = ctx.xmm[1].f[0], b = ctx.xmm[2].f[0];
    uint32_t eax = ctx.eax;
    eax = LahfCompare(eax, a, at<float>(obj, 0x208));
    if (a == at<float>(obj, 0x208)) {
        eax = LahfCompare(eax, b, at<float>(obj, 0x20C));
        if (b == at<float>(obj, 0x20C)) {
            ctx.eax = eax;
            return;
        }
    }
    const uint32_t end = at<uint32_t>(obj, 0x21C);
    int32_t left = Wrap(end - title_global<uint32_t>(kLevelTime));
    if (left < 0) left = 0;
    const float zero = 0.0f, top = g(0x0083EB60);
    float t = float(left) * at<float>(obj, 0x220);
    float cur0 = at<float>(obj, 0x208) - t;
    if (zero > cur0) cur0 = zero;
    else if (cur0 > top) cur0 = top;
    at<float>(obj, 0x208) = a;
    const float d0 = a - cur0;
    left = Wrap(end - title_global<uint32_t>(kLevelTime));
    if (left < 0) left = 0;
    t = float(left) * at<float>(obj, 0x224);
    float cur1 = at<float>(obj, 0x20C) - t;
    if (zero > cur1) cur1 = zero;
    else if (cur1 > top) cur1 = top;
    at<float>(obj, 0x20C) = b;
    const float ms = time * g(0x0083EC74);
    eax = uint32_t(sse_cvtt(ms));
    at<uint32_t>(obj, 0x21C) = title_global<uint32_t>(kLevelTime) - eax;
    eax = LahfCompare(eax, time, zero);
    ctx.eax = eax;
    // xmm4 is a copy of xmm1 (all lanes) with the first difference in its first lane
    ctx.xmm[4] = ctx.xmm[1];
    ctx.xmm[4].f[0] = d0;
    SetXmmScalar(5, 0);
    SetXmmScalar(1, Bits(cur1));
    if (time == zero) {
        const float rate = g(0x0083ECE4);
        at<float>(obj, 0x220) = rate;
        at<float>(obj, 0x224) = rate;
        SetXmmScalar(3, Bits(time));
        SetXmmScalar(0, Bits(rate));
        return;
    }
    const float scale = g(0x0083EB4C) / time;
    const float r0 = scale * d0;
    float r1 = b - cur1;
    r1 = r1 * scale;
    SetXmmScalar(0, Bits(scale));
    SetXmmScalar(3, Bits(r0));
    ctx.xmm[2].f[0] = r1;
    at<float>(obj, 0x220) = r0;
    at<float>(obj, 0x224) = r1;
}

// the sentient's accuracy at a distance: an actor's (+0x2c of the sentient) times its weapon's falloff (the weapon
// of +0xf0 in the list at 0x0095f4d8, count 0x0095f4d4, the first when missing; 1 nearer than its +0x800, 0 past
// its +0x804, falling straight in between); for a sentient without an actor, the player's near and far accuracy
// (0x0094d6a8 at 0x0094cb10 and nearer, 0x0095c108 at 0x0095c1a0 and farther, straight in between) times
// 0x0083ece8. xmm1, xmm2 and eax as the game leaves them
float Sentient_AccuracyAtRange(uint32_t sentient, float d, uint32_t& eax) {
    eax = at<uint32_t>(sentient, 0);
    const uint32_t actor = at<uint32_t>(eax, 0x240);
    if (actor == 0) {
        const float near = g(0x0094CB10);
        SetXmmScalar(2, Bits(near));
        if (near > d) return g(0x0094D6A8) * g(0x0083ECE8);
        const float far = g(0x0095C1A0);
        SetXmmScalar(1, Bits(far));
        if (d > far) return g(0x0095C108) * g(0x0083ECE8);
        float x = d - near;
        const float span = far - near;
        x = x / span;
        const float lo = g(0x0094D6A8);
        const float range = g(0x0095C108) - lo;
        SetXmmScalar(1, Bits(lo));
        SetXmmScalar(2, Bits(range));
        x = x * range;
        x = x + lo;
        return x * g(0x0083ECE8);
    }
    const int32_t count = title_global<int32_t>(0x0095F4D4);
    const uint32_t list = title_global<uint32_t>(0x0095F4D8);
    uint32_t index = 0;
    if (count >= 0) {
        const uint32_t weapon = at<uint32_t>(actor, 0xF0);
        for (;; index++) {
            if (weapon == at<uint32_t>(at<uint32_t>(list, index * 4), 4)) break;
            if (!(int32_t(index + 1) <= count)) {
                index = (index + 1) & 0xFFFFFF00u;
                break;
            }
        }
    }
    eax = at<uint32_t>(list, (index & 0xFF) * 4);
    const float lo = at<float>(eax, 0x800);
    SetXmmScalar(1, Bits(lo));
    const float accuracy = at<float>(sentient, 0x2C);
    if (lo > d) {
        SetXmmScalar(1, Bits(g(0x0083EB20)));
        return accuracy * g(0x0083EB20);
    }
    if (d > at<float>(eax, 0x804)) {
        SetXmmScalar(1, 0);
        return accuracy * 0.0f;
    }
    float x = d - lo;
    const float span = at<float>(eax, 0x804) - lo;
    x = x / span;
    const float f = g(0x0083EB20) - x;
    SetXmmScalar(1, Bits(f));
    return accuracy * f;
}

// the actor's claimed node (the sentient's +0x48) was taken from it: each state on the stack at +8 (top index +0x20)
// from the top down runs its NodeClaimRevoked (0x00830c48 + state * 36; ecx the actor) until one returns nonzero;
// then a valid goal node (+0x50) is dropped (Sentient_SetGoalNode with the null handle). slot is the game's pushed
// ecx (scratch, the nodes found go there), which it pops back into ecx; eax as the game leaves it
uint32_t Actor_NodeClaimRevoked(uint32_t actor, uint32_t slot) {
    const uint32_t blocks = title_global<uint32_t>(kPathNodeBlocks);
    // the game's handle tests load the word into ax, so eax keeps the upper half of what it held
    uint32_t eax = at<uint32_t>(actor, 4) + 0x48;
    const uint16_t h = at<uint16_t>(eax, 0);
    eax = (eax & 0xFFFF0000u) | h;
    if (h != 0 && h != 0xFFFF) {
        const uint32_t block = at<uint32_t>(blocks, uint32_t(uint16_t((h >> 9) - 1)) * 4 + 8);
        if (block != 0) {
            eax = ((h & 0x1FFu) << 7) + at<uint32_t>(block, 0x10);
            title_global<uint32_t>(slot) = eax;
            if (eax != 0) {
                for (int32_t i = at<int32_t>(actor, 0x20); i >= 0; i--) {
                    const uint32_t state_slot = actor + uint32_t(i) * 4 + 8;
                    const uint32_t fn = title_global<uint32_t>(at<uint32_t>(state_slot, 0) * 36 + 0x00830C48);
                    eax = fn;
                    if (fn == 0) continue;
                    eax = CallRegs(fn, {{&X86Context::eax, fn}, {&X86Context::ecx, actor}, {&X86Context::ebx, actor},
                                        {&X86Context::esi, uint32_t(i)}, {&X86Context::edi, state_slot}}, {});
                    if (eax != 0) break;
                }
            }
        }
    }
    const uint32_t s = at<uint32_t>(actor, 4);
    const uint16_t goal = at<uint16_t>(s, 0x50);
    eax = (eax & 0xFFFF0000u) | goal;
    if (goal == 0 || goal == 0xFFFF) return eax;
    const uint32_t block = at<uint32_t>(title_global<uint32_t>(kPathNodeBlocks), uint32_t(uint16_t((goal >> 9) - 1)) * 4 + 8);
    if (block == 0) return eax;
    eax = ((goal & 0x1FFu) << 7) + at<uint32_t>(block, 0x10);
    title_global<uint32_t>(slot) = eax;
    if (eax == 0) return eax;
    title_global<uint16_t>(slot) = 0;
    const uint32_t value = title_global<uint32_t>(slot);
    Pushed arg(value);
    return Sentient_SetGoalNode(s, arg.addr(), value);
}

// a point offset from p (on the stack) in the frame facing from a to p on the ground: out = p + the offset (ebx)
// turned to the direction p - a (unit length unless its length is 0x0083eafc; the length goes to p's argument slot,
// as the game leaves it), z added as is; out2 (on the stack) = out moved toward a by 0x0083eb58 of the way. xmm0 to
// xmm3 as the game leaves them
void AI_OffsetInFacingFrame(uint32_t a, uint32_t offset, uint32_t out, uint32_t esp) {
    const uint32_t p = title_global<uint32_t>(esp + 4), out2 = title_global<uint32_t>(esp + 8);
    const float dy = at<float>(p, 4) - at<float>(a, 4);
    const float dx = at<float>(p, 0) - at<float>(a, 0);
    float sum = dy * dy;
    const float xx = dx * dx;
    sum = sum + xx;
    at<float>(esp + 4, 0) = sum;
    uint32_t eax;
    const float len = float(CrtSqrt(double(sum), &eax));
    at<float>(esp + 4, 0) = len;
    float fx = dx, fy = dy;
    if (!(len == g(0x0083EAFC))) {
        const float inv = g(0x0083EB20) / len;
        fx = inv * dx;
        fy = inv * dy;
    }
    float x = at<float>(offset, 0) * fx;
    x = x + at<float>(p, 0);
    const float t = at<float>(offset, 4) * fy;
    x = x - t;
    at<float>(out, 0) = x;
    float y = at<float>(offset, 4) * fx;
    const float u = at<float>(offset, 0) * fy;
    y = y + u;
    y = y + at<float>(p, 4);
    at<float>(out, 4) = y;
    const float z = at<float>(p, 8) + at<float>(offset, 8);
    at<float>(out, 8) = z;
    const float k = g(0x0083EB58);
    float mx = at<float>(a, 0) - at<float>(out, 0);
    float my = at<float>(a, 4) - y;
    float mz = at<float>(a, 8) - z;
    mx = mx * k;
    my = my * k;
    mz = mz * k;
    const float x3 = at<float>(out, 0) + mx;
    at<float>(out2, 0) = x3;
    at<float>(out2, 4) = at<float>(out, 4) + my;
    const float r = at<float>(out, 8) + mz;
    at<float>(out2, 8) = r;
    SetXmmScalar(0, Bits(r));
    SetXmmScalar(1, Bits(my));
    SetXmmScalar(2, Bits(mz));
    SetXmmScalar(3, Bits(x3));
    t_ctx->eax = out2;
}

// the actor is shot at by an entity (its owner handle +0x224 live, with a sentient +0x244) along the line from -> to:
// unless the actor's entity ignores attackers (flag 0x10000000 at +0x2a4), it notes the attacker and where it is
// (Actor_WasAttackedBy, Actor_RecordSentientPosition); with quiet 0, the line goes to Actor_RegisterSuppression when
// the actor has no enemy (sentient +0x3c) or its enemy is farther than 0x0083efa0 (squared). eax as the game leaves it
uint32_t Actor_ShotAt(uint32_t actor, uint32_t attacker, uint32_t from, uint32_t to, uint32_t quiet) {
    X86Context& ctx = *t_ctx;
    uint32_t eax = at<uint32_t>(actor, 0);
    if (eax != 0 && (at<uint32_t>(eax, 0x2A4) & 0x10000000)) return eax;
    const uint32_t handle = at<uint32_t>(attacker, 0x224);
    eax = handle & 0xFFF;
    if (HandleEnt(handle) == 0) return eax;
    const uint32_t sentient = at<uint32_t>(attacker, 0x244);
    if (sentient == 0) return 0;
    Actor_WasAttackedBy(sentient, actor);
    {
        const uint32_t esi = ctx.esi;
        ctx.esi = actor;
        Actor_RecordSentientPosition(at<uint32_t>(attacker, 0x244), actor);
        ctx.esi = esi;
    }
    if (quiet != 0) return quiet;
    const uint32_t s = at<uint32_t>(actor, 4);
    if (s != 0 && at<uint32_t>(s, 0x3C) != 0) {
        const uint32_t e = at<uint32_t>(at<uint32_t>(s, 0x3C), 0);
        const uint32_t me = at<uint32_t>(actor, 0);
        const float dy = at<float>(e, 0x144) - at<float>(me, 0x144);
        const float dx = at<float>(e, 0x140) - at<float>(me, 0x140);
        float d = at<float>(e, 0x148) - at<float>(me, 0x148);
        const float yy = dy * dy;
        d = d * d;
        d = d + yy;
        const float xx = dx * dx;
        d = d + xx;
        SetXmmScalar(0, Bits(d));
        SetXmmScalar(1, Bits(dx));
        SetXmmScalar(2, Bits(xx));
        SetXmmScalar(3, Bits(yy));
        if (!(d > g(0x0083EFA0))) return e + 0x140;
    }
    return CallRegs(0x00203610, {{&X86Context::eax, from}, {&X86Context::ebx, to}, {&X86Context::ecx, actor},
                                 {&X86Context::esi, actor}, {&X86Context::ebp, from}},
                    {at<uint32_t>(attacker, 0x244)});
}

// the stances allowed where the path ends (7 = all): the last point with a node (word +0x18) from the end (or the
// one before the end when the end is not +0x3cc) back to the current point (+0x386), else the last point's; its
// node's flags (+0x2c) take stand (1) off with 4, crouch (2) with 8, prone (4) with 0x10. 7 without a node at the
// end, 0 for a missing node. ecx and xmm0 as the game leaves them
uint32_t Path_AllowedStancesAtEnd(uint32_t path, uint32_t& ecx) {
    const int32_t last = int32_t(at<int16_t>(path, 0x380)) - 1;
    int32_t i = last;
    const uint32_t end = path + uint32_t(last) * 0x1C;
    bool same = true;
    for (uint32_t k = 0; k < 12 && same; k += 4) {
        const float v = at<float>(path, 0x3CC + k);
        SetXmmScalar(0, Bits(v));
        same = v == at<float>(end, k);
    }
    if (!same) i--;
    const int32_t current = at<int16_t>(path, 0x386);
    auto none = [&](int32_t n) {
        const uint16_t h = at<uint16_t>(path + uint32_t(n) * 0x1C, 0x18);
        return h == 0 || h == 0xFFFF;
    };
    while (i >= current && none(i)) i--;
    if (i < current) {
        i = last;
        ecx = uint32_t(i);
        if (none(i)) return 7;
    }
    ecx = uint32_t(i) * 0x1C;
    const uint32_t node = PathNode_FromHandleInTable(path + uint32_t(i) * 0x1C + 0x18, title_global<uint32_t>(kPathNodeBlocks));
    if (node == 0) return 0;
    const uint16_t flags = at<uint16_t>(node, 0x2C);
    uint32_t r = (flags & 4) ? 6 : 7;
    if (flags & 8) r &= ~2u;
    if (flags & 0x10) r &= ~4u;
    ecx = r;
    return r;
}

// the actor's linked objects released: the callback object (+0x250) told through its +0xc with the entity's owner
// handle (+0x224); the object of the handle +0x24c (table 0x008dd228, 8 bytes each, index in the low byte) flagged
// 8, 0x40 and 4 (+0x10) and the handle cleared; so are the objects of the entity's +0x230 list. eax as the game
// leaves it
uint32_t Actor_ReleaseLinkedObjects(uint32_t actor) {
    uint32_t eax = at<uint32_t>(actor, 0x250);
    if (eax != 0) {
        const uint32_t fn = at<uint32_t>(eax, 0x0C);
        if (fn != 0) {
            const uint32_t ent = at<uint32_t>(actor, 0);
            const uint32_t handle = at<uint32_t>(ent, 0x224);
            eax = CallRegs(fn, {{&X86Context::eax, eax}, {&X86Context::ecx, ent}, {&X86Context::edx, handle},
                                {&X86Context::esi, actor}}, {handle});
        }
    }
    eax = at<uint32_t>(actor, 0x24C);
    if (eax != 0) {
        const uint32_t index = eax & 0xFF;
        eax >>= 8;
        if (eax == title_global<uint32_t>(0x008DD22C + index * 8)) {
            const uint32_t obj = title_global<uint32_t>(0x008DD228 + index * 8);
            if (obj != 0) {
                const uint32_t flags = at<uint32_t>(obj, 0x10);
                at<uint32_t>(obj, 0x10) = flags | 8;
                at<uint32_t>(obj, 0x10) = flags | 0x48;
                eax = flags | 0x4C;
                at<uint32_t>(obj, 0x10) = eax;
            }
        }
        at<uint32_t>(actor, 0x24C) = 0;
    }
    const uint32_t list = at<uint32_t>(at<uint32_t>(actor, 0), 0x230);
    if (list == 0) return eax;
    // the game's tail jump into 0x0029aba0 (no function of its own here): each link of the list's chain (+0x20,
    // the next link at +0, ended by the list's own +0x24 or by a link with no next, which is left out) flags the
    // object of its handle (+8) the same way
    eax = at<uint32_t>(list, 0x20);
    uint32_t next = eax != 0 ? at<uint32_t>(eax, 0) : 0;
    if (eax == list + 0x24 || next == 0) return eax;
    for (;;) {
        const uint32_t handle = at<uint32_t>(eax, 8);
        const uint32_t index = handle & 0xFF;
        if ((handle >> 8) == title_global<uint32_t>(0x008DD22C + index * 8)) {
            const uint32_t obj = title_global<uint32_t>(0x008DD228 + index * 8);
            if (obj != 0) {
                const uint32_t flags = at<uint32_t>(obj, 0x10);
                at<uint32_t>(obj, 0x10) = flags | 8;
                at<uint32_t>(obj, 0x10) = flags | 0x48;
                at<uint32_t>(obj, 0x10) = flags | 0x4C;
            }
        }
        eax = next;
        next = at<uint32_t>(next, 0);
        if (next == 0) return eax;
    }
}

// adds the points a (+0) and b (+0xc) with the level time as a float (+0x18) to the list (a counter +0, a count +4,
// at most 15 entries of 0x1c bytes from +8): into the next free entry, or once full over the entry whose time is
// farthest from now (by the x87, the first of equals; each distance goes through the game's argument slot of a,
// which keeps the last). The counter is counted up. eax (the entry) and xmm0 as the game leaves them
uint32_t AI_PointList_Add(uint32_t list, uint32_t b, uint32_t esp) {
    const uint32_t a = title_global<uint32_t>(esp + 4);
    const uint16_t count = at<uint16_t>(list, 4);
    uint32_t entry;
    if (int16_t(count) < 15) {
        entry = uint32_t(int32_t(int16_t(count))) * 0x1C + list + 8;
        at<uint16_t>(list, 4) = uint16_t(count + 1);
    } else {
        const float now = float(title_global<int32_t>(kLevelTime));
        float best = 0.0f;
        uint32_t pick = 0;
        for (uint32_t i = 0; i < 15; i++) {
            const float d = float(std::fabs(X87(double(now) - double(at<float>(list + i * 0x1C, 0x20)))));
            title_global<float>(esp + 4) = d;
            if (d > best) {
                best = d;
                pick = i;
            }
        }
        SetXmmScalar(0, Bits(best));
        entry = pick * 0x1C + list + 8;
    }
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(entry, i) = at<uint32_t>(a, i);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(entry, 0x0C + i) = at<uint32_t>(b, i);
    const float t = float(title_global<int32_t>(kLevelTime));
    t_ctx->xmm[0].f[0] = t;
    at<float>(entry, 0x18) = t;
    at<uint32_t>(list, 0) += 1;
    return entry;
}

// a sentient goes away (esp is the game's at entry; the sentient is its argument): its enemy is cleared
// (0x002184f0), its claimed node (+0x48) released (0x002ba2a0) and cleared, 0x002b0600 told; its team (+4) becomes
// 4, the old one left in the argument slot (where the claimed node went before it). Every other sentient forgets
// it: its actor's record of it (0x001fd920), the sentient it is sent to (+8, whose entity's +0x244 is this one:
// this one's +8 when of the old team, else 0), its enemy (+0x3c). eax as the game leaves it
uint32_t Sentient_Remove(uint32_t esp) {
    X86Context& ctx = *t_ctx;
    const uint32_t s = title_global<uint32_t>(esp + 4);
    CallRegs(0x002184F0, {{&X86Context::ecx, s}, {&X86Context::edx, 0}}, {0});
    const uint32_t blocks = title_global<uint32_t>(kPathNodeBlocks);
    const uint16_t h = at<uint16_t>(s, 0x48);
    if (h != 0 && h != 0xFFFF) {
        const uint32_t block = at<uint32_t>(blocks, uint32_t(uint16_t((h >> 9) - 1)) * 4 + 8);
        if (block != 0) {
            const uint32_t node = ((h & 0x1FFu) << 7) + at<uint32_t>(block, 0x10);
            title_global<uint32_t>(esp + 4) = node;
            if (node != 0) {
                CallRegs(0x002BA2A0, {{&X86Context::eax, node}, {&X86Context::edx, node}, {&X86Context::ecx, block},
                                      {&X86Context::esi, blocks}, {&X86Context::ebp, s}}, {});
                at<uint16_t>(s, 0x48) = 0;
            }
        }
    }
    CallRegs(0x002B0600, {{&X86Context::ebx, s}, {&X86Context::esi, blocks}, {&X86Context::ebp, s}}, {blocks});
    const uint32_t old = at<uint32_t>(s, 4);
    title_global<uint32_t>(esp + 4) = old;
    at<uint32_t>(s, 4) = 4;
    uint32_t x = CallRegs(0x001FA570, {{&X86Context::esi, 0xFFFFFFFFu}, {&X86Context::ebx, s}, {&X86Context::ebp, s}}, {});
    uint32_t esi = 0xFFFFFFFFu;
    const uint32_t edi = ctx.edi;
    while (x != 0) {
        if (x != s) {
            const uint32_t ent = at<uint32_t>(x, 0);
            esi = at<uint32_t>(ent, 0x240);
            if (esi != 0)
                CallRegs(0x001FD920, {{&X86Context::ecx, ent}, {&X86Context::ebx, x}, {&X86Context::esi, esi},
                                      {&X86Context::edi, s}, {&X86Context::ebp, s}}, {});
            const uint32_t to = at<uint32_t>(x, 8);
            if (to != 0 && at<uint32_t>(to, 0x244) == s) at<uint32_t>(x, 8) = at<uint32_t>(x, 4) == old ? at<uint32_t>(s, 8) : 0;
            if (at<uint32_t>(x, 0x3C) == s) at<uint32_t>(x, 0x3C) = 0;
        }
        x = CallRegs(0x001FA510, {{&X86Context::eax, x}, {&X86Context::ebx, x}, {&X86Context::esi, esi},
                                  {&X86Context::edi, 0xFFFFFFFFu}, {&X86Context::ebp, s}}, {});
    }
    (void)edi;
    return 0;
}

// the path (esi) stays near the height of the point p (edi) ahead, looking along dir (2D, on the stack): 1 unless,
// with at least 300 ms since +0x3c0 and the path longer than 0x0083ebe8, a window set by how far dir turns from the
// lookahead direction (+0x39c; length 0x0083ecdc - k * 0x0083ecd8, height 0x0083eccc - k * 0x0083ecd0, time k *
// 0x0083ecd4 + 0x0083ebec, k = (dot + 1) * 0.5) is within the lookahead (+0x3b0) and its time, and the path's points
// inside that length along the lookahead (from the last back to the current +0x388; the lookahead end +0x3cc on the
// last leg, interpolated where the length runs out) leave the height. xmm0 as the game leaves it
bool Path_StaysLevelAhead(uint32_t path, uint32_t p, uint32_t dir) {
    const int32_t since = Wrap(title_global<uint32_t>(kLevelTime) - at<uint32_t>(path, 0x3C0));
    if (since < 0x12C) return true;
    if (!Path_IsLongerThan(path, g(0x0083EBE8))) return true;
    float k = at<float>(dir, 4) * at<float>(path, 0x3A0);
    const float kx = at<float>(path, 0x39C) * at<float>(dir, 0);
    k = k + kx;
    k = k + g(0x0083EB20);
    k = k * g(0x0083EB24);
    SetXmmScalar(0, Bits(k));
    const float lk = k * g(0x0083ECD8);
    const float len = g(0x0083ECDC) - lk;
    if (len > at<float>(path, 0x3B0)) return false;
    float t = k * g(0x0083ECD4);
    t = t + g(0x0083EBEC);
    if (float(since) >= t) return false;
    const int32_t last = int32_t(at<int16_t>(path, 0x380)) - 1;
    const float hk = k * g(0x0083ECD0);
    const int32_t current = at<int16_t>(path, 0x388);
    const float h = g(0x0083ECCC) - hk;
    float dz = at<float>(path, 0x3D4) - at<float>(p, 8);
    const float h2 = h * h;
    SetXmmScalar(0, Bits(dz));
    if (current == last) {
        dz = dz / at<float>(path, 0x3B0);
        dz = dz * len;
        dz = dz + at<float>(p, 8);
        dz = dz - at<float>(p, 8);
        SetXmmScalar(0, Bits(dz));
        return !(dz * dz > h2);
    }
    if (dz * dz > h2) return false;
    auto along = [&](int32_t i) {
        const uint32_t pt = path + uint32_t(i) * 0x1C;
        const float y = at<float>(pt, 4) - at<float>(p, 4);
        const float x = at<float>(pt, 0) - at<float>(p, 0);
        float a = at<float>(path, 0x3A0) * y;
        const float b = at<float>(path, 0x39C) * x;
        a = a + b;
        a = a - len;
        return std::pair<float, float>(a, x);
    };
    auto [prev, x0] = along(last);
    SetXmmScalar(0, Bits(x0));
    if (prev > 0.0f) return true;
    for (int32_t i = last - 1; i >= current; i--) {
        const float d = along(i).first;
        SetXmmScalar(0, Bits(d));
        const uint32_t pt = path + uint32_t(i) * 0x1C;
        if (d > 0.0f) {
            // the height where the length runs out, between this point and the next
            float z = at<float>(pt, 8) - at<float>(pt, 0x24);
            z = z * prev;
            const float span = prev - d;
            z = z / span;
            z = z + at<float>(pt, 0x24);
            z = z - at<float>(p, 8);
            const float zz = z * z;
            SetXmmScalar(0, Bits(zz));
            return !(zz > h2);
        }
        const float z = at<float>(pt, 8) - at<float>(p, 8);
        if (z * z > h2) return false;
        prev = d;
    }
    return true;
}

// the entity (an actor's or not) is put on a free path node (+4 is 0) near the node given: a free linked node
// (int16 count +0x62, 12-byte links from +0x64, the handle in each link's first word) of the node, else the walk
// goes on from its first linked node, at most 8 steps in all (counted at 0x0095f70c, which the caller zeroes). The
// entity's origins (+0x20, +0x140) become the node's (+0x44) and its +0x14 and +0x2c vectors 0; an actor's +0x2a0
// and +0x2c4 vectors are zeroed, its path cleared and +0x7df set to 0; its sentient's +0x5a byte cleared. 1 when
// placed; eax (only al is the answer) as the game leaves it
uint32_t Actor_MoveToFreeNodeNear(uint32_t ent, uint32_t node) {
    const uint32_t blocks = title_global<uint32_t>(kPathNodeBlocks);
    auto resolve = [&](uint32_t link) {
        const uint16_t h = at<uint16_t>(link, 0);
        if (h == 0 || h == 0xFFFF) return 0u;
        const uint32_t block = at<uint32_t>(blocks, uint32_t(uint16_t((h >> 9) - 1)) * 4 + 8);
        if (block == 0) return 0u;
        return ((h & 0x1FFu) << 7) + at<uint32_t>(block, 0x10);
    };
    if (title_global<int32_t>(0x0095F70C) > 8) return node & 0xFFFFFF00u;
    uint32_t found = 0;
    for (;;) {
        title_global<int32_t>(0x0095F70C) += 1;
        const int32_t n = at<int16_t>(node, 0x62);
        for (int32_t i = 0; i < n && found == 0; i++) {
            const uint32_t nb = resolve(at<uint32_t>(node, 0x64) + uint32_t(i) * 0x0C);
            if (nb != 0 && at<uint32_t>(nb, 4) == 0) found = nb;
        }
        if (found != 0) break;
        uint32_t next = 0;
        for (int32_t i = 0; i < n && next == 0; i++) next = resolve(at<uint32_t>(node, 0x64) + uint32_t(i) * 0x0C);
        if (next == 0) return node & 0xFFFFFF00u;
        node = next;
        if (title_global<int32_t>(0x0095F70C) > 8) return node & 0xFFFFFF00u;
    }
    const uint32_t o[3] = {at<uint32_t>(found, 0x44), at<uint32_t>(found, 0x48), at<uint32_t>(found, 0x4C)};
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(ent, 0x20 + i * 4) = o[i];
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(ent, 0x14 + i * 4) = 0;
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(ent, 0x2C + i * 4) = 0;
    for (uint32_t i = 0; i < 3; i++) at<uint32_t>(ent, 0x140 + i * 4) = o[i];
    SetXmmScalar(0, 0);
    for (uint32_t i = 0; i < 3; i++) SetXmmScalar(1 + i, o[i]);
    const uint32_t actor = at<uint32_t>(ent, 0x240);
    if (actor != 0) {
        for (uint32_t i = 0; i < 3; i++) at<uint32_t>(actor, 0x2A0 + i * 4) = 0;
        for (uint32_t i = 0; i < 3; i++) at<uint32_t>(actor, 0x2C4 + i * 4) = 0;
        ClearPath(actor);
        at<uint8_t>(at<uint32_t>(ent, 0x240), 0x7DF) = 0;
    }
    const uint32_t s = at<uint32_t>(ent, 0x244);
    if (s != 0) at<uint8_t>(s, 0x5A) = 0;
    return (s & 0xFFFFFF00u) | 1;
}
namespace {
// a vector to unit length unless its length (by __CIsqrt, as a float) is 0x0083eafc; eax as the game's lahf leaves it
uint32_t NormalizeBySqrt(float& x, float& y, float& z, float sum) {
    uint32_t eax;
    const float len = float(CrtSqrt(double(sum), &eax));
    eax = LahfCompare(eax, len, g(0x0083EAFC));
    if (len == g(0x0083EAFC)) return eax;
    const float inv = g(0x0083EB20) / len;
    x = inv * x;
    y = inv * y;
    z = inv * z;
    return eax;
}

// a random spread factor: (rand / 0x0083ebc8 * 0x0083eba8 - 0x0083eb20) * 0x0083ed78
float RandomSpread() {
    float k = float(int32_t(Call(0x001EFCC0, {})));
    k = k / g(0x0083EBC8);
    k = k * g(0x0083EBA8);
    k = k - g(0x0083EB20);
    return k * g(0x0083ED78);
}
}  // namespace

// a direction from the shooter's origin (+0x24) toward the target point, spread at random: the target moved along
// the side vector (the shooter's axis +0x18 crossed with the direction to the target, both to unit length) and along
// the axis by six rand() factors (x, y, z of each in turn), then the direction to it to unit length into out. xmm0
// to xmm4 and eax as the game leaves them
void AI_SpreadDirection(uint32_t target, uint32_t shooter, uint32_t out) {
    float dz = at<float>(target, 8) - at<float>(shooter, 0x2C);
    float dy = at<float>(target, 4) - at<float>(shooter, 0x28);
    float dx = at<float>(target, 0) - at<float>(shooter, 0x24);
    float sum = dz * dz;
    float yy = dy * dy;
    sum = sum + yy;
    float xx = dx * dx;
    sum = sum + xx;
    NormalizeBySqrt(dx, dy, dz, sum);
    const float ax = at<float>(shooter, 0x18), ay = at<float>(shooter, 0x1C), az = at<float>(shooter, 0x20);
    float t = ay * dz;
    float sx = az * dy;
    sx = sx - t;
    float sy = ax * dz;
    t = az * dx;
    sy = sy - t;
    float sz = ay * dx;
    t = ax * dy;
    sz = sz - t;
    sum = sz * sz;
    yy = sy * sy;
    sum = sum + yy;
    xx = sx * sx;
    sum = sum + xx;
    NormalizeBySqrt(sx, sy, sz, sum);
    float px = RandomSpread() * sx;
    px = px + at<float>(target, 0);
    float py = RandomSpread() * sy;
    py = py + at<float>(target, 4);
    float pz = RandomSpread() * sz;
    pz = pz + at<float>(target, 8);
    t = RandomSpread() * at<float>(shooter, 0x18);
    px = t + px;
    t = RandomSpread() * at<float>(shooter, 0x1C);
    py = t + py;
    const float k = RandomSpread();
    at<float>(out, 0) = px - at<float>(shooter, 0x24);
    t = k * at<float>(shooter, 0x20);
    pz = t + pz;
    const float ox = at<float>(out, 0);
    at<float>(out, 4) = py - at<float>(shooter, 0x28);
    const float oy = at<float>(out, 4);
    const float oz = pz - at<float>(shooter, 0x2C);
    at<float>(out, 8) = oz;
    sum = ox * ox;
    yy = oy * oy;
    sum = sum + yy;
    const float zz = oz * oz;
    sum = sum + zz;
    SetXmmScalar(2, Bits(yy));
    SetXmmScalar(3, Bits(sum));
    SetXmmScalar(4, Bits(dy));
    uint32_t eax;
    const float len = float(CrtSqrt(double(sum), &eax));
    t_ctx->eax = LahfCompare(eax, len, g(0x0083EAFC));
    if (len == g(0x0083EAFC)) {
        SetXmmScalar(0, Bits(oz));
        SetXmmScalar(1, Bits(zz));
        return;
    }
    const float inv = g(0x0083EB20) / len;
    at<float>(out, 0) = at<float>(out, 0) * inv;
    const float y = at<float>(out, 4) * inv;
    const float z = inv * at<float>(out, 8);
    at<float>(out, 4) = y;
    at<float>(out, 8) = z;
    SetXmmScalar(0, Bits(z));
    SetXmmScalar(1, Bits(y));
}

// a direction from the shooter's origin (+0x24) that misses the target point: the miss distance (0x008ff044, made
// once from 0x0098a554 as sqrt(2 r^2 * 0x0083ec9c) while it is 0x0083ee24) to one side (the side vector, the
// shooter's axis +0x18 crossed with the direction to the target, to unit length; the side picked by the game's own
// generator 0x008db488 against the double 0x0083ecb0), from the target pulled back by 1 + 0x00984d00 along the
// direction, and moved along the axis by a rand() factor; then to unit length into out. xmm0 to xmm6 and eax as the
// game leaves them
void AI_MissDirection(uint32_t target, uint32_t shooter, uint32_t out) {
    X86Context& ctx = *t_ctx;
    if (g(0x008FF044) == g(0x0083EE24)) {
        const double r = double(g(0x0098A554));
        double v = X87(r * r);
        v = X87(v + v);
        v = X87(v * double(g(0x0083EC9C)));
        title_global<float>(0x008FF044) = float(CrtSqrt(double(float(v))));
    }
    float dz = at<float>(target, 8) - at<float>(shooter, 0x2C);
    float dy = at<float>(target, 4) - at<float>(shooter, 0x28);
    float dx = at<float>(target, 0) - at<float>(shooter, 0x24);
    float sum = dz * dz;
    float t = dy * dy;
    sum = sum + t;
    t = dx * dx;
    sum = sum + t;
    NormalizeBySqrt(dx, dy, dz, sum);
    const float ax = at<float>(shooter, 0x18), ay = at<float>(shooter, 0x1C), az = at<float>(shooter, 0x20);
    float c0 = dy * az;
    t = dz * ay;
    c0 = c0 - t;
    float c1 = ax * dz;
    t = dx * az;
    c1 = c1 - t;
    float c2 = dx * ay;
    t = ax * dy;
    c2 = c2 - t;
    sum = c2 * c2;
    t = c1 * c1;
    sum = sum + t;
    t = c0 * c0;
    sum = sum + t;
    NormalizeBySqrt(c0, c1, c2, sum);
    const uint32_t seed = title_global<uint32_t>(0x008DB488) * 0x10DCDu + 1;
    title_global<uint32_t>(0x008DB488) = seed;
    const double q = X87(double(float(int32_t(seed & 0xFFFF))) / double(g(0x0083EB40)));
    const int32_t side = q > title_global<double>(0x0083ECB0) ? 1 : -1;
    float m = g(0x00984D00) + g(0x0083EB20);
    m = 0.0f - m;
    float px = m * dx;
    px = px + at<float>(target, 0);
    float py = m * dy;
    float pz = m * dz;
    py = py + at<float>(target, 4);
    pz = pz + at<float>(target, 8);
    float s = float(side);
    s = s * g(0x008FF044);
    c0 = c0 * s;
    c1 = c1 * s;
    c2 = c2 * s;
    c0 = c0 + px;
    c1 = c1 + py;
    c2 = c2 + pz;
    SetXmmScalar(4, Bits(c0));
    SetXmmScalar(5, Bits(c1));
    SetXmmScalar(6, Bits(c2));
    float k = float(int32_t(Call(0x001EFCC0, {})));
    k = k / g(0x0083EBC8);
    k = k * g(0x0083EBA8);
    k = k - g(0x0083EB20);
    k = k * g(0x0083ECCC);
    float ox = at<float>(shooter, 0x18) * k;
    ox = ox + c0;
    ox = ox - at<float>(shooter, 0x24);
    float oy = at<float>(shooter, 0x1C) * k;
    oy = oy + c1;
    float oz = at<float>(shooter, 0x20) * k;
    oz = oz + c2;
    at<float>(out, 0) = ox;
    oy = oy - at<float>(shooter, 0x28);
    at<float>(out, 4) = oy;
    oz = oz - at<float>(shooter, 0x2C);
    sum = ox * ox;
    const float yy = oy * oy;
    const float zz = oz * oz;
    sum = sum + yy;
    sum = sum + zz;
    at<float>(out, 8) = oz;
    SetXmmScalar(2, Bits(sum));
    SetXmmScalar(3, Bits(oz));
    uint32_t eax;
    const float len = float(CrtSqrt(double(sum), &eax));
    ctx.eax = LahfCompare(eax, len, g(0x0083EAFC));
    if (len == g(0x0083EAFC)) {
        SetXmmScalar(0, Bits(zz));
        SetXmmScalar(1, Bits(yy));
        return;
    }
    const float inv = g(0x0083EB20) / len;
    at<float>(out, 0) = at<float>(out, 0) * inv;
    at<float>(out, 4) = inv * at<float>(out, 4);
    const float z = at<float>(out, 8) * inv;
    at<float>(out, 8) = z;
    SetXmmScalar(0, Bits(inv));
    SetXmmScalar(1, Bits(z));
}
}  // namespace

using decomp::Arg;

// the sentient in ecx, the actor in esi; the record in eax
DECOMP_FUNC(00200050) {
    ctx.eax = decomp::Actor_RecordSentientPosition(ctx.ecx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx
DECOMP_FUNC(001FB460) {
    ctx.eax = decomp::Actor_CriticalSection_Start(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(001FC520) {
    ctx.eax = decomp::Actor_Negotiation_Start(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(001FB280) {
    ctx.eax = decomp::Actor_Grenade_Resume(ctx.ecx) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the path in eax
DECOMP_FUNC(001FAEC0) {
    ctx.eax = decomp::Path_LookaheadAtMinimum(ctx.eax) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the actor in eax (kept there)
DECOMP_FUNC(002000E0) {
    decomp::Actor_PopState(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Actor_Turret_Touch, Actor_Noncombat_Touch and Actor_Lmg_Touch: the actor in ecx, the toucher in edx
DECOMP_FUNC(00202A10) {
    ctx.eax = decomp::Actor_StateTouch(ctx.ecx, ctx.edx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00202A30) {
    ctx.eax = decomp::Actor_StateTouch(ctx.ecx, ctx.edx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00202A50) {
    ctx.eax = decomp::Actor_StateTouch(ctx.ecx, ctx.edx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the sentient in eax
DECOMP_FUNC(001FA5B0) {
    ctx.eax = decomp::Sentient_HasGoalYaw(ctx.eax) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the record in eax, visible in ecx (its low byte stored), the value in xmm0
DECOMP_FUNC(001FC210) {
    decomp::Actor_SetSentientVisibility(ctx.eax, ctx.ecx, ctx.xmm[0].u[0]);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax (kept there), the state in esi
DECOMP_FUNC(00200110) {
    decomp::Actor_SetState(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx, the next state in edx
DECOMP_FUNC(00200D90) {
    ctx.eax = decomp::Actor_Noncombat_Finish(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// out in eax, the sentient in ecx
DECOMP_FUNC(001FE040) {
    decomp::Sentient_GetOrigin(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the team on the stack; the enemy team in eax
DECOMP_FUNC(000123D0) {
    ctx.eax = decomp::Sentient_EnemyTeam(Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the actor in eax, the sentient on the stack (the function pops it)
DECOMP_FUNC(00202B60) {
    ctx.eax = decomp::Actor_EventNoticeSentient(ctx.eax, Arg(ctx, 0));
    ctx.esp += 8;
}

// the actor in esi
DECOMP_FUNC(001FA680) {
    decomp::Actor_ForgetEnemyLastKnownTime(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx, the next state in edx
DECOMP_FUNC(001FD320) {
    ctx.eax = decomp::Actor_AnimScripted_Finish(ctx.ecx, ctx.edx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the actor in edi; 0 in eax
DECOMP_FUNC(001FFDB0) {
    ctx.eax = decomp::Actor_ClearPath(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax, the attacker sentient in edi
DECOMP_FUNC(00202BA0) {
    ctx.eax = decomp::Actor_EventAttacked(ctx.eax, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax
DECOMP_FUNC(001FA7C0) {
    ctx.eax = decomp::Actor_HasPendingSentientSlot(ctx.eax) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(001FB1F0) {
    decomp::Actor_ClearLookAt(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the actor in edx, the state in esi
DECOMP_FUNC(001FBFB0) {
    ctx.eax = decomp::Actor_IsInState(ctx.edx, ctx.esi) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the actor in eax, the script on the stack (the function pops it)
DECOMP_FUNC(001FB640) {
    decomp::Actor_AnimRun(ctx.eax, Arg(ctx, 0));
    ctx.esp += 8;
}

// the entity in ecx; the slot in eax
DECOMP_FUNC(001FB860) {
    ctx.eax = decomp::Actor_GetSquadSlot(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the path in eax
DECOMP_FUNC(001FAEE0) {
    decomp::Path_ShrinkLookaheadBy(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx, the next state in edx
DECOMP_FUNC(002014F0) {
    ctx.eax = decomp::Actor_Cover_Finish(ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx; 0 in eax
DECOMP_FUNC(00201990) {
    ctx.eax = decomp::Actor_AnimCustom_Start(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002019D0) {
    ctx.eax = decomp::Actor_AnimScripted_Start(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the actor in esi; the tree in eax
DECOMP_FUNC(00204060) {
    ctx.eax = decomp::Actor_GetAnimTree(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the sentient in eax, the yaw in xmm0
DECOMP_FUNC(001FC2B0) {
    decomp::Sentient_SetGoalYaw(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the grenade entity in edi
DECOMP_FUNC(001FD260) {
    decomp::Actor_ForgetGrenade(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the attacker sentient in eax, the actor in ecx
DECOMP_FUNC(001FB3F0) {
    decomp::Actor_WasAttackedBy(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the handle pointer in eax, the block table in edx; the node in eax
DECOMP_FUNC(000145D0) {
    ctx.eax = decomp::PathNode_FromHandleInTable(ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// PathNode_FromHandle and PathNode_FromHandle2 (identical bodies): the handle pointer in eax, g_pathNodeBlocks
DECOMP_FUNC(002B9F90) {
    ctx.eax = decomp::PathNode_FromHandleInTable(ctx.eax, decomp::title_global<uint32_t>(decomp::kPathNodeBlocks));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002BA010) {
    ctx.eax = decomp::PathNode_FromHandleInTable(ctx.eax, decomp::title_global<uint32_t>(decomp::kPathNodeBlocks));
    decomp::ReturnCdecl(ctx);
}

// eax and ecx end as the game's loop leaves them
DECOMP_FUNC(001FA480) {
    decomp::Sentient_ClearAll();
    ctx.eax = 0xC60;
    ctx.ecx = 0xFFFFFFFFu;
    decomp::ReturnCdecl(ctx);
}

// the team mask in esi; the actor in eax
DECOMP_FUNC(001FC0C0) {
    ctx.eax = decomp::Actor_FirstOfTeams(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the previous actor in eax, the team mask in esi; the actor in eax
DECOMP_FUNC(001FC060) {
    ctx.eax = decomp::Actor_NextOfTeams(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax, the script on the stack (the function pops it)
DECOMP_FUNC(00201A10) {
    decomp::Actor_AnimMoveRun(ctx.eax, Arg(ctx, 0));
    ctx.esp += 8;
}

// Path_CopyToActor: the path in eax, the actor in edx
DECOMP_FUNC(001FBD60) {
    ctx.edx += 0x3C0;
    decomp::Path_Copy(ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// Path_CopyFromActor: the actor in eax, the path in edx; eax ends at the actor's path
DECOMP_FUNC(001FBDA0) {
    ctx.eax += 0x3C0;
    decomp::Path_Copy(ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the actor in esi, the state on the stack (the function pops it); the last Start's answer in eax
DECOMP_FUNC(001FC020) {
    ctx.eax = decomp::Actor_StartState(ctx.esi, Arg(ctx, 0));
    ctx.esp += 8;
}

// the entity pointer in ecx, the node in edx; the answer on the x87 stack
DECOMP_FUNC(001FD2B0) {
    const double d = decomp::Actor_NodeDistanceSquared(ctx.ecx, ctx.edx);
    ctx.eax = decomp::at<uint32_t>(ctx.ecx, 0) + 0x140;
    x87_push(ctx, d);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax (kept there)
DECOMP_FUNC(001FBC50) {
    decomp::Actor_ClearMoveHistory(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax, the sentient in edx; ecx ends 0
DECOMP_FUNC(001FA7F0) {
    decomp::Actor_ClearSentientSlots(ctx.eax, ctx.edx);
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// the actor in esi
DECOMP_FUNC(001FE0C0) {
    ctx.eax = decomp::Actor_IsUsingTurret(ctx.esi) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx
DECOMP_FUNC(00200C70) {
    ctx.eax = decomp::Actor_Pain_Start(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00200DB0) {
    ctx.eax = decomp::Actor_Noncombat_Start(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax (kept there)
DECOMP_FUNC(001FB5C0) {
    decomp::Actor_AnimReacquire(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(001FC130) {
    ctx.eax = decomp::Actor_ClearAll();
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// the team mask in esi
DECOMP_FUNC(001FA570) {
    ctx.eax = decomp::Sentient_FirstOfTeams(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the previous sentient in eax, the team mask in edi
DECOMP_FUNC(001FA510) {
    ctx.eax = decomp::Sentient_NextOfTeams(ctx.eax, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(001FE370) {
    ctx.eax = decomp::ActorMove_AddTouchEnt(Arg(ctx, 0), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the name in ebx
DECOMP_FUNC(001FB4E0) {
    ctx.eax = decomp::BadPlace_FindByName(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the handle pointer in eax
DECOMP_FUNC(00014480) {
    ctx.eax = decomp::PathNode_HandleIsValid(ctx.eax) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the state in eax, the actor in ecx
DECOMP_FUNC(001FBF10) {
    ctx.eax = decomp::Actor_IsStatePushAllowed(ctx.ecx, ctx.eax) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the actor in esi, the state in edi
DECOMP_FUNC(00202770) {
    ctx.eax = decomp::Actor_PushState(ctx.esi, ctx.edi) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002026F0) {
    ctx.eax = decomp::Actor_ForceState(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the actor in edi, the sentient on the stack (ret 4)
DECOMP_FUNC(001FA950) {
    ctx.eax = decomp::Actor_FindSentientSlot(ctx.edi, Arg(ctx, 0));
    ctx.esp += 8;
}

DECOMP_FUNC(002F9020) {
    ctx.eax = decomp::Actor_CallStateSlot5(Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx, the toucher in edx
DECOMP_FUNC(00201280) {
    ctx.eax = decomp::Actor_DefaultTouch(ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx
DECOMP_FUNC(00201430) {
    ctx.eax = decomp::Actor_Cover_NodeClaimRevoked(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00202AE0) {
    ctx.eax = decomp::Actor_Exposed_NodeClaimRevoked(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx, the attacker in edx, five stack arguments unused (ret 0x14)
DECOMP_FUNC(002014A0) {
    ctx.eax = decomp::Actor_Cover_Pain(ctx.ecx, ctx.edx);
    ctx.esp += 4 + 0x14;
}

// the sentient and the handle on the stack (ret 8)
DECOMP_FUNC(00200960) {
    ctx.eax = decomp::Sentient_SetClaimedNode(Arg(ctx, 0), Arg(ctx, 1), ctx.eax);
    ctx.esp += 4 + 8;
}

// the sentient in edi
DECOMP_FUNC(002009C0) {
    ctx.eax = decomp::Sentient_ClaimGoalNode(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the node in ebx, the sentient on the stack
DECOMP_FUNC(002B1240) {
    ctx.eax = decomp::PathNode_IsAvailableFor(ctx.ebx, Arg(ctx, 0)) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the actor in esi, the threat in ecx, the node on the stack (ret 4)
DECOMP_FUNC(00204610) {
    ctx.eax = decomp::Actor_UpdateCoverValidity(ctx.esi, ctx.ecx, ctx.esp + 4);
    ctx.esp += 8;
}

// the path in ecx, out in edx, the origin in esi
DECOMP_FUNC(001FABD0) {
    ctx.eax = decomp::Path_GetLookaheadPoint(ctx.ecx, ctx.edx, ctx.esi) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the path in eax, the goal in ecx, the distance on the stack (ret 4)
DECOMP_FUNC(001FCE60) {
    ctx.eax = decomp::Path_IsStale(ctx.eax, ctx.ecx, decomp::ArgF(ctx, 0)) ? 1 : 0;
    ctx.esp += 8;
}

// the actor in eax, the script in esi
DECOMP_FUNC(00203DE0) {
    ctx.eax = decomp::Actor_AnimStationary(ctx.eax, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the out angles in ebx, the direction in esi, the offset on the stack (ret 4)
DECOMP_FUNC(00204850) {
    decomp::Actor_SetOrientFromDir(ctx.ebx, ctx.esi, decomp::ArgF(ctx, 0));
    ctx.esp += 8;
}

// the actor in eax, the pitch in xmm0, the yaw on the stack (ret 4)
DECOMP_FUNC(002053B0) {
    ctx.eax = decomp::Actor_SetDesiredAngles(ctx.eax, ctx.xmm[0].f[0], decomp::ArgF(ctx, 0));
    ctx.esp += 8;
}

// the actor in eax (kept there); ecx ends 0
DECOMP_FUNC(001FD990) {
    decomp::Actor_InitDefaults(ctx.eax);
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// the node in esi, returned in eax
DECOMP_FUNC(0002BD50) {
    decomp::PathNode_Construct(ctx.esi);
    ctx.eax = ctx.esi;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00205A70) {
    ctx.eax = decomp::G_ExpireBadPlaces(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax (kept there), the script on the stack (ret 4)
DECOMP_FUNC(00201A80) {
    decomp::Actor_AnimMoveWalk(ctx.eax, Arg(ctx, 0));
    ctx.esp += 8;
}

// the actor in eax (kept there)
DECOMP_FUNC(001FD860) {
    decomp::Actor_MergeStateTransitions(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the list in esi, the entity in ebx
DECOMP_FUNC(001FB7F0) {
    decomp::ActorBlockList_RemoveEntity(ctx.esi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the sentient in eax, the actor in esi, the distance in xmm1
DECOMP_FUNC(001FC3F0) {
    ctx.eax = decomp::Actor_ScoreEnemyByDistance(ctx.eax, ctx.esi, ctx.xmm[1].f[0]);
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx
DECOMP_FUNC(001FD1F0) {
    ctx.eax = decomp::Actor_Lmg_Start(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax
DECOMP_FUNC(001FD5A0) {
    ctx.eax = decomp::Actor_RecordMoveHistory(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the actor on the stack (ret 4)
DECOMP_FUNC(001FE110) {
    ctx.eax = decomp::Actor_IsEventWorthNoticing(ctx.eax, Arg(ctx, 0)) ? 1 : 0;
    ctx.esp += 8;
}

// the mode in eax, the actor in esi
DECOMP_FUNC(00201380) {
    ctx.eax = decomp::Actor_Exposed_StartReacquire(ctx.esi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the path in ecx, the distance in xmm1
DECOMP_FUNC(001FAF40) {
    ctx.eax = decomp::Path_IsLongerThan(ctx.ecx, ctx.xmm[1].f[0]) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(001FC2F0) {
    ctx.eax = decomp::Sentient_Alloc();
    decomp::ReturnCdecl(ctx);
}

// the entity in esi
DECOMP_FUNC(001FC480) {
    ctx.eax = decomp::Actor_InitSpawner(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx, the plane pairs in edx, the distances in esi
DECOMP_FUNC(001FA6E0) {
    ctx.eax = decomp::Actor_GetBoundaryPlanes(ctx.ecx, ctx.edx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx, the next state in edx
DECOMP_FUNC(00201300) {
    ctx.eax = decomp::Actor_Exposed_Finish(ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the spawner index in eax
DECOMP_FUNC(00200360) {
    ctx.eax = decomp::Actor_Alloc(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the actor in edi
DECOMP_FUNC(00202C40) {
    ctx.eax = decomp::Actor_StopAnimScript(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the actor in edx
DECOMP_FUNC(001FFF80) {
    decomp::Actor_InitPhysics(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax
DECOMP_FUNC(00203130) {
    ctx.eax = decomp::Actor_ResetSentientInfo(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the iterator in edx
DECOMP_FUNC(00014BD0) {
    ctx.eax = decomp::EntBits_IterNext(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the actor on the stack (ret 4)
DECOMP_FUNC(001FC360) {
    ctx.eax = decomp::Actor_ClearSentientThreatTimes(Arg(ctx, 0));
    ctx.esp += 8;
}

// the actor in eax (kept there), the state in ecx
DECOMP_FUNC(00200150) {
    decomp::Actor_PopBlockingStates(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the actor in edx
DECOMP_FUNC(00201D40) {
    ctx.eax = decomp::Actor_IsAtClaimedNode(ctx.edx) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the handle pointer in eax, the block table in edx, the other handle pointer and the bad place on the stack (ret 8)
DECOMP_FUNC(002B96C0) {
    ctx.eax = decomp::PathNode_IsLinkInBadPlace(ctx.eax, ctx.edx, Arg(ctx, 0), Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the list in ecx, the first entity in ebx, the second on the stack (ret 4)
DECOMP_FUNC(001FD500) {
    ctx.eax = decomp::ActorBlockList_Bump(ctx.ecx, ctx.ebx, Arg(ctx, 0), ctx.eax);
    ctx.esp += 8;
}

// the weapon in ecx, the point in ebx, the actor on the stack (ret 4)
DECOMP_FUNC(001FF030) {
    ctx.eax = decomp::Actor_GrenadeTargetClear(ctx.ecx, ctx.ebx, Arg(ctx, 0)) ? 1 : 0;
    ctx.esp += 8;
}

// the path in eax, the bad place on the stack (ret 4)
DECOMP_FUNC(00200E20) {
    ctx.eax = decomp::Path_CrossesBadPlace(ctx.eax, Arg(ctx, 0)) ? 1 : 0;
    ctx.esp += 8;
}

// the block table in eax, the handle pointer in ecx, the other on the stack (ret 4)
DECOMP_FUNC(002B0D10) {
    ctx.eax = decomp::PathNode_CanSee(ctx.eax, ctx.ecx, Arg(ctx, 0)) ? 1 : 0;
    ctx.esp += 8;
}

// the actor in ecx, the other sentient in eax
DECOMP_FUNC(00202BD0) {
    ctx.eax = decomp::Actor_EventLearnFromActor(ctx.ecx, ctx.eax, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax, the yaw delta in xmm4, the pitch delta in xmm5
DECOMP_FUNC(00205930) {
    ctx.eax = decomp::Actor_RotateOrient(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the normal in ecx, out in edx, the velocity and the overbounce on the stack; the velocity in eax
DECOMP_FUNC(001FE270) {
    decomp::ActorMove_ProjectVelocity(ctx.ecx, ctx.edx, Arg(ctx, 0), decomp::ArgF(ctx, 1));
    ctx.eax = Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx
DECOMP_FUNC(00200CD0) {
    ctx.eax = decomp::Actor_Noncombat_NodeClaimRevoked(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// out in eax (kept there), the actor in ecx
DECOMP_FUNC(001FBAF0) {
    decomp::Actor_SumMoveHistory(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax
DECOMP_FUNC(002001F0) {
    ctx.eax = decomp::Actor_ApplyStateTransitions(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax
DECOMP_FUNC(00201520) {
    ctx.eax = decomp::Actor_IsOnClaimedNode(ctx.eax) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the actor in eax (kept there)
DECOMP_FUNC(001FA860) {
    decomp::Actor_ExpirePathPlanes(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the actor in esi, the Think's argument on the stack (ret 4)
DECOMP_FUNC(002025C0) {
    ctx.eax = decomp::Actor_ThinkStateMachine(ctx.esi, Arg(ctx, 0));
    ctx.esp += 8;
}

// the count in eax, the path in esi
DECOMP_FUNC(001FED20) {
    ctx.eax = decomp::Path_DropPassedPoints(ctx.esi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the path in eax, the goal in edx, its radius in xmm4, the half height on the stack (ret 4)
DECOMP_FUNC(00200E90) {
    ctx.eax = decomp::Path_TrimAtGoal(ctx.eax, ctx.edx, ctx.xmm[4].f[0], ctx.esp + 4);
    ctx.esp += 8;
}

// the sentient in ebx, the handle on the stack (ret 4; its low word is cleared when a claim is released)
DECOMP_FUNC(00200A00) {
    ctx.eax = decomp::Sentient_SetGoalNode(ctx.ebx, ctx.esp + 4, ctx.eax);
    ctx.esp += 8;
}

// the node in edx
DECOMP_FUNC(002BA2A0) {
    ctx.eax = decomp::Sentient_ClearNodeClaim(ctx.edx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the node in edx
DECOMP_FUNC(002BA1C0) {
    ctx.eax = decomp::Sentient_ClaimNodeTimed(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the node in ecx, the sentient in eax
DECOMP_FUNC(002BA360) {
    ctx.eax = decomp::Sentient_ClaimNodeIndefinitely(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the path in edx, the origin in ecx
DECOMP_FUNC(001FCEF0) {
    ctx.eax = decomp::Path_ShrinkLookahead(ctx.edx, ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(001FFAC0) {
    ctx.eax = uint32_t(decomp::Actor_MainCharacterPriority(Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// the sentient in esi, the yaw on the stack (ret 4; the slot gets the difference)
DECOMP_FUNC(001FDE90) {
    ctx.eax = decomp::Sentient_IsYawInGoalArc(ctx.esi, ctx.esp + 4) ? 1 : 0;
    ctx.esp += 8;
}

// the actor in eax, the frame time on the stack (ret 4)
DECOMP_FUNC(00201B90) {
    ctx.eax = decomp::Actor_UpdateYaw(ctx.eax, int32_t(Arg(ctx, 0)));
    ctx.esp += 8;
}

// the actor in eax, the blend on the stack (ret 4)
DECOMP_FUNC(001FFBA0) {
    ctx.eax = decomp::Actor_RecordMoveHistoryBlended(ctx.eax, decomp::ArgF(ctx, 0));
    ctx.esp += 8;
}

// the actor in ebx
DECOMP_FUNC(001FB8B0) {
    ctx.eax = decomp::Actor_AdvanceMoveHistory(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the path in eax (kept there), the origin in ebx
DECOMP_FUNC(001FAC60) {
    decomp::Path_AdvanceAlong(ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the actor in ebx; eax as the game leaves it
DECOMP_FUNC(00202F10) {
    ctx.eax = decomp::Actor_FindNearbyActor(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx, the line's points in eax and ebx; the sentient's argument popped by the callee
DECOMP_FUNC(00203610) {
    ctx.eax = decomp::Actor_RegisterSuppression(ctx.ecx, ctx.eax, ctx.ebx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the path in eax; the node in eax
DECOMP_FUNC(001FE3C0) {
    ctx.eax = decomp::Path_GetNegotiationEndNode(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the path in esi, the origin in ebx
DECOMP_FUNC(001FEE70) {
    ctx.eax = decomp::Path_AccumulateTrim(ctx.esi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the path in ecx, the position in eax, the point in esi, the distance squared in xmm4; the answer in eax
DECOMP_FUNC(001FCBF0) {
    ctx.eax = decomp::Path_IsPointNearPath(ctx.ecx, ctx.eax, ctx.esi, std::bit_cast<float>(ctx.xmm[4].u[0]));
    decomp::ReturnCdecl(ctx);
}

// the path in eax (kept there), the origin in edi
DECOMP_FUNC(001FC750) {
    ctx.eax = decomp::Path_StepBack(ctx.eax, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the path in esi, the origin in ecx
DECOMP_FUNC(001FE820) {
    ctx.eax = decomp::Path_RefreshForwardLookahead(ctx.esi, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the node in eax, the actor in edx; the enemy and the record's out pointer the arguments, popped by the callee
DECOMP_FUNC(002038B0) {
    ctx.eax = decomp::Actor_IsCoverValidAgainst(ctx.eax, ctx.edx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 4);
    ctx.esp += 12;
}

// the actor in ecx; the answer in eax
DECOMP_FUNC(00202010) {
    ctx.eax = decomp::Actor_AskActorsToMoveAside(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the path in eax; ecx 0
DECOMP_FUNC(001FB050) {
    decomp::Path_Clear(ctx.eax);
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// the path in ecx, out in eax
DECOMP_FUNC(001FAFC0) {
    decomp::Path_GetLookaheadDir(ctx.ecx, ctx.eax);
    ctx.edx = decomp::at<uint32_t>(ctx.eax, 0);
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 4);
    decomp::ReturnCdecl(ctx);
}

// the path in ecx, out in eax
DECOMP_FUNC(001FAFE0) {
    decomp::Path_GetPoint390(ctx.ecx, ctx.eax);
    ctx.edx = decomp::at<uint32_t>(ctx.eax, 4);
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 8);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax, the value in xmm0
DECOMP_FUNC(001FB0E0) {
    decomp::Actor_SetValue200(ctx.eax, std::bit_cast<float>(ctx.xmm[0].u[0]));
    decomp::ReturnCdecl(ctx);
}

// the object in ecx, the value in eax
DECOMP_FUNC(001FA4F0) {
    decomp::Sentient_SetField4(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the sentient in eax
DECOMP_FUNC(001FA5D0) {
    decomp::Sentient_ClearGoalYaw(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the sentient in eax, the radius in xmm0
DECOMP_FUNC(001FA5E0) {
    decomp::Sentient_SetRadius(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the sentient in eax
DECOMP_FUNC(001FA610) {
    decomp::Sentient_ClearByte5A(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the reference in eax; ecx 0
DECOMP_FUNC(001FAB30) {
    decomp::AI_ClearNodeRef(ctx.eax);
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// the path in ecx
DECOMP_FUNC(001FCB40) {
    ctx.eax = decomp::Path_EndsOnNewNode(ctx.ecx) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx
DECOMP_FUNC(001FD6F0) {
    decomp::Actor_UpdateFollowLeader(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the list in edi, the point a in edx, the point b on the stack (the function pops it)
DECOMP_FUNC(001FE670) {
    ctx.eax = decomp::AI_PointList_CountMatch(ctx.edi, ctx.edx, Arg(ctx, 0)) ? 1 : 0;
    ctx.esp += 8;
}

// the actor in edi, the mode on the stack (the function pops it); the radius in xmm0
DECOMP_FUNC(00201E90) {
    uint32_t eax = 0;
    const float r = decomp::Actor_GetGoalRadius(ctx.edi, Arg(ctx, 0), ctx.esp, ctx.esi, eax);
    decomp::SetXmmScalar(0, decomp::Bits(r));
    ctx.eax = eax;
    ctx.esp += 8;
}

// the actor in ecx, the mode in eax
DECOMP_FUNC(00203050) {
    ctx.eax = decomp::Actor_IsAtGoal(ctx.ecx, ctx.eax, ctx.esp, ctx.edi, ctx.esi) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the point in ecx, the sentient on the stack (the function pops it)
DECOMP_FUNC(00203550) {
    ctx.eax = decomp::Sentient_SetGoalPoint(ctx.ecx, ctx.esp, ctx.eax);
    ctx.esp += 8;
}

// the actor in ecx, the node in edx
DECOMP_FUNC(00201F60) {
    ctx.eax = decomp::Actor_IsAwayFromNode(ctx.ecx, ctx.edx) ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the controller in ecx, the angles in xmm1 and xmm2, the time on the stack
DECOMP_FUNC(001FD080) {
    decomp::AI_SetLookAnglesOverTime(ctx.ecx, decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the sentient in edi, the distance on the stack; the accuracy in xmm0
DECOMP_FUNC(001FD3D0) {
    uint32_t eax = 0;
    const float a = decomp::Sentient_AccuracyAtRange(ctx.edi, decomp::ArgF(ctx, 0), eax);
    decomp::SetXmmScalar(0, decomp::Bits(a));
    ctx.eax = eax;
    decomp::ReturnCdecl(ctx);
}

// the actor in eax; ecx as the game pops it from its scratch slot
DECOMP_FUNC(002027D0) {
    // the game's push ecx (its scratch slot) and push ebx
    const uint32_t slot = ctx.esp - 4;
    decomp::title_global<uint32_t>(slot) = ctx.ecx;
    decomp::title_global<uint32_t>(slot - 4) = ctx.ebx;
    ctx.esp -= 8;
    ctx.eax = decomp::Actor_NodeClaimRevoked(ctx.eax, slot);
    ctx.esp += 8;
    ctx.ecx = decomp::title_global<uint32_t>(slot);
    decomp::ReturnCdecl(ctx);
}

// a in edi, the offset in ebx, out in esi, p and out2 on the stack (the function pops them)
DECOMP_FUNC(001FF110) {
    decomp::AI_OffsetInFacingFrame(ctx.edi, ctx.ebx, ctx.esi, ctx.esp);
    ctx.esp += 12;
}

// the actor in ecx, the attacker entity in edi, the line's points in eax and on the stack, quiet on the stack (the
// function pops both)
DECOMP_FUNC(00203780) {
    ctx.eax = decomp::Actor_ShotAt(ctx.ecx, ctx.edi, Arg(ctx, 0), ctx.eax, Arg(ctx, 1));
    ctx.esp += 12;
}

// the path in edx; the stances in eax
DECOMP_FUNC(001FE710) {
    uint32_t ecx = ctx.ecx;
    ctx.eax = decomp::Path_AllowedStancesAtEnd(ctx.edx, ecx);
    ctx.ecx = ecx;
    decomp::ReturnCdecl(ctx);
}

// the actor in esi
DECOMP_FUNC(00201AF0) {
    ctx.eax = decomp::Actor_ReleaseLinkedObjects(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the list in esi, b in edi, a on the stack (the function pops it); the entry in eax
DECOMP_FUNC(001FE4F0) {
    ctx.eax = decomp::AI_PointList_Add(ctx.esi, ctx.edi, ctx.esp);
    ctx.esp += 8;
}

// the sentient on the stack
DECOMP_FUNC(00200B50) {
    ctx.eax = decomp::Sentient_Remove(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the path in esi, p in edi, dir on the stack (the function pops it)
DECOMP_FUNC(001FC540) {
    ctx.eax = decomp::Path_StaysLevelAhead(ctx.esi, ctx.edi, Arg(ctx, 0)) ? 1 : 0;
    ctx.esp += 8;
}

// the entity and the node on the stack; the answer in al
DECOMP_FUNC(00202CE0) {
    ctx.eax = decomp::Actor_MoveToFreeNodeNear(Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the target in ebx, the shooter in esi, out in edi
DECOMP_FUNC(001FF730) {
    decomp::AI_SpreadDirection(ctx.ebx, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the target in ebx, the shooter in esi, out in edi
DECOMP_FUNC(001FF3A0) {
    decomp::AI_MissDirection(ctx.ebx, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// ---- from actor_ai.cpp ----
// The AI soldiers' choices of path nodes: the cover node candidates around a point (filtered, scored and sorted),
// the score of a node by its type, the claims on it and its distance; the A* search over the path nodes into a path.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the path node of a handle (0 and 0xffff are none): block (handle >> 9) - 1, node (handle & 0x1ff), 0x80 bytes each
// from the block's +0x10; 0 when the block is missing
uint32_t PathNode(uint16_t handle) {
    if (handle == 0 || handle == 0xFFFF) return 0;
    const uint32_t block = at<uint32_t>(title_global<uint32_t>(kPathNodeBlocks), uint32_t(uint16_t((handle >> 9) - 1)) * 4 + 8);
    if (block == 0) return 0;
    return ((uint32_t(handle) & 0x1FF) << 7) + at<uint32_t>(block, 0x10);
}

// the actor's path (+0x3c0) trimmed against its entity's origin (0x1fee70) and emptied: no points (+0x380, +0x382
// words), +0x7c4 cleared
void ClearPath_actor_ai(uint32_t actor) {
    CallRegs(0x001FEE70, {{&X86Context::ebx, at<uint32_t>(actor, 0) + 0x140}, {&X86Context::esi, actor + 0x3C0},
             {&X86Context::edi, actor}}, {});
    at<uint16_t>(actor, 0x740) = 0;
    at<uint16_t>(actor, 0x742) = 0;
    at<uint32_t>(actor, 0x7C4) = 0;
}

constexpr uint32_t kPathSearchId = 0x00985FDC;  // the id of the latest path search (each node it reaches keeps it, +0x68)

// a call made where the game's code makes it: the game's esp (its arguments already pushed below it), the game's
// return address, the registers as they are in ctx; all of them as the callee leaves them
void GameCall(uint32_t esp, uint32_t ret, uint32_t fn) {
    X86Context& ctx = *t_ctx;
    ctx.esp = esp - 4;
    title_global<uint32_t>(ctx.esp) = ret;
    X86GuestFp guest_fp(ctx);
    x86_icall(ctx, kernel::g_base, fn);
}

// an xmm register as a movss load leaves it (upper lanes zero), then lane 0 plus b (addss)
void SetXmmSum(uint32_t i, float a, float b) {
    SetXmmScalar(i, Bits(a));
    t_ctx->xmm[i].f[0] = a + b;
}
}  // namespace

// the score of a cover node for the actor (lower is better): the node type's weight (types 2 to 11; any other is
// FLT_MAX), times 0.3 on the node the sentient has claimed and times 9 for each active boundary plane (+0x12a8, four
// of 0x18 bytes) the node is beyond, times the node's squared distance from the actor's cover origin (+0x1350) plus
// a penalty: 262144 while the node is held against the sentient's team, less twice its squared distance from the
// claimed node. The score on the x87 stack; eax and xmm0 as the game leaves them
double Actor_CoverNodeScore(uint32_t actor, uint32_t node, uint32_t& eax) {
    const uint32_t type = at<uint32_t>(node, 0x28) - 2;
    eax = type;
    if (type > 9) return double(g(0x0082EED0));
    static constexpr uint32_t kWeights[10] = {0x0083EB20, 0x0083EB20, 0x0083EB20, 0x0083EC44, 0x0083EC44,
                                              0x0083EB24, 0x0083EB24, 0x0083100C, 0x0083EC9C, 0x0083EBA8};
    float weight = g(kWeights[type]);
    const uint32_t sentient = at<uint32_t>(actor, 4);
    if (at<uint16_t>(sentient, 0x50) == at<uint16_t>(node, 0)) weight = weight * g(0x0083066C);
    for (uint32_t plane = 0x12A8; plane <= 0x12F0; plane += 0x18) {
        if (at<int32_t>(actor, plane) <= 0) continue;
        const float y = at<float>(node, 0x48) * at<float>(actor, plane + 0x0C);
        const float x = at<float>(node, 0x44) * at<float>(actor, plane + 0x08);
        const float d = y + x;
        if (d > at<float>(actor, plane + 0x10)) weight = weight * g(0x0083EEF8);
    }
    SetXmmScalar(0, Bits(weight));
    const int32_t held = at<int32_t>(node, at<uint32_t>(sentient, 4) * 4 + 0x14);
    float penalty = held > title_global<int32_t>(kLevelTime) ? g(0x00830F50) : 0.0f;
    const uint16_t claimed = at<uint16_t>(sentient, 0x50);
    eax = (uint32_t(held) & 0xFFFF0000u) | claimed;
    const uint32_t claimed_node = PathNode(claimed);
    const bool has_block = claimed != 0 && claimed != 0xFFFF &&
                           at<uint32_t>(title_global<uint32_t>(kPathNodeBlocks), uint32_t(uint16_t((claimed >> 9) - 1)) * 4 + 8) != 0;
    if (has_block) {
        eax = claimed_node;
        if (claimed_node != 0) {
            const float dx = at<float>(node, 0x44) - at<float>(claimed_node, 0x44);
            const float dy = at<float>(node, 0x48) - at<float>(claimed_node, 0x48);
            const float dz = at<float>(node, 0x4C) - at<float>(claimed_node, 0x4C);
            float sum = dz * dz;
            const float yy = dy * dy;
            sum = sum + yy;
            const float xx = dx * dx;
            sum = sum + xx;
            sum = sum * g(0x0083EBA8);
            penalty = penalty - sum;
            SetXmmScalar(0, Bits(xx));
        }
    }
    const double dx = X87(double(at<float>(node, 0x44)) - double(at<float>(actor, 0x1350)));
    const double dy = X87(double(at<float>(node, 0x48)) - double(at<float>(actor, 0x1354)));
    const double dz = X87(double(at<float>(node, 0x4C)) - double(at<float>(actor, 0x1358)));
    double sum = X87(dz * dz);
    sum = X87(sum + X87(dy * dy));
    sum = X87(sum + X87(dx * dx));
    sum = X87(sum + double(penalty));
    return X87(sum * double(weight));
}

// gathers the cover nodes near a point into the actor's candidates: the path node tree's query (origin, the two
// query arguments, up to 256 {node, score} pairs in a stack buffer, the query's mask in eax) keeps the nodes the
// filter callback accepts (when there is one) that are the sentient's own or free of claims against its team and
// in general; each kept node is scored by the score callback, the pairs sorted by score, and the first ten (at most)
// stored from the last to the first at +0x7f0, their count at +0x818. The callbacks take the actor in ecx and the
// node in edx; the buffer sits where the game's frame has it (the query keeps its address in a global)
uint32_t Actor_GatherCoverNodes(uint32_t actor, uint32_t mask, uint32_t origin, uint32_t a1, uint32_t a2, uint32_t filter,
                                uint32_t score) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = entry - 0x804;  // the kept count, then the buffer
    const uint32_t buf = frame + 4;
    ctx.esp = frame - 0x0C;                // the game's three pushes
    int32_t n = int32_t(CallRegs(0x002B1060, {{&X86Context::ecx, origin}, {&X86Context::edi, title_global<uint32_t>(kPathNodeBlocks)}},
                                 {a1, a2, buf, 0x100, mask}));
    int32_t kept = 0;
    auto take = [&](uint32_t pair) {
        const uint32_t node = at<uint32_t>(pair, 0);
        CallRegs(score, {{&X86Context::ecx, actor}, {&X86Context::edx, node}}, {});
        at<float>(pair, 4) = float(X87_ST(0));
        x87_pop(ctx);
        kept++;
    };
    auto drop = [&](uint32_t pair) {
        n--;
        at<uint32_t>(pair, 0) = at<uint32_t>(buf, uint32_t(n) * 8);
        at<uint32_t>(pair, 4) = at<uint32_t>(buf, uint32_t(n) * 8 + 4);
    };
    auto unclaimed = [&](uint32_t node) {
        const uint32_t sentient = at<uint32_t>(actor, 4);
        if (at<uint32_t>(node, 4) == sentient) return true;
        const int32_t now = title_global<int32_t>(kLevelTime);
        return now > at<int32_t>(node, at<uint32_t>(sentient, 4) * 4 + 8) && now > at<int32_t>(node, 8);
    };
    while (kept < n) {
        const uint32_t pair = buf + uint32_t(kept) * 8;
        const uint32_t node = at<uint32_t>(pair, 0);
        bool ok = true;
        if (filter != 0) ok = CallRegs(filter, {{&X86Context::ecx, actor}, {&X86Context::edx, node}}, {}) != 0;
        if (ok && unclaimed(node)) take(pair);
        else drop(pair);
    }
    uint32_t eax = Call(0x001EF880, {buf, uint32_t(n), 8, 0x001FBE60});  // qsort by the scores (0x1fbe60)
    uint32_t count = uint32_t(n);
    if (count > 10) count = 10;
    if (int32_t(count) > 0) {
        for (uint32_t i = 0; i < count; i++) at<uint32_t>(actor, 0x7F0 + i * 4) = at<uint32_t>(buf, (count - 1 - i) * 8);
        eax = actor + 0x7F0 + count * 4;
    }
    at<uint32_t>(actor, 0x818) = count;
    ctx.esp = entry;
    return eax;
}


// an angle through a short and back, as ANGLE2SHORT and SHORT2ANGLE do it: truncated, low 16 bits
float AngleThroughShort(float angle, uint32_t& bits) {
    const float scaled = angle * g(0x0083EBD8);
    bits = uint32_t(sse_cvtt(scaled)) & 0xFFFF;
    return float(int32_t(bits)) * g(0x0083EBD4);
}

// the entity's angles (+0x150) set to the yaw alone, through a short; xmm0 zero, xmm1 the yaw
void Actor_SetEntityYaw(uint32_t ent_ptr, float yaw) {
    X86Context& ctx = *t_ctx;
    const uint32_t ent = at<uint32_t>(ent_ptr, 0);
    uint32_t bits = 0;
    const float y = AngleThroughShort(yaw, bits);
    at<float>(ent, 0x150) = 0.0f;
    at<float>(ent, 0x154) = y;
    at<float>(ent, 0x158) = 0.0f;
    ctx.eax = ent;
    ctx.ecx = bits;
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.xmm[1].u[0] = Bits(y);
}

// angles +4 (a) and +8, +0xc (both b) through a short each
void Actor_SetAnglesThroughShort(uint32_t out, float a, float b) {
    X86Context& ctx = *t_ctx;
    uint32_t ecx = 0, edx = 0;
    const float qa = AngleThroughShort(a, ecx);
    at<float>(out, 4) = qa;
    const float qb = AngleThroughShort(b, edx);
    at<float>(out, 8) = qb;
    at<float>(out, 0x0C) = qb;
    ctx.ecx = ecx;
    ctx.edx = edx;
    SetXmmScalar(0, Bits(qb));
    SetXmmScalar(1, title_global<uint32_t>(0x0083EBD4));
    SetXmmScalar(2, Bits(b * g(0x0083EBD8)));
}

// the actor's path (+0x3c0, 0xf7 words) cleared, its lookahead (+0x3b4) back to the default, +0x38c of the path and
// +0x7c4 of the actor 0
void Actor_ResetPath(uint32_t actor) {
    X86Context& ctx = *t_ctx;
    const uint32_t path = actor + 0x3C0;
    for (uint32_t i = 0; i < 0xF7 * 4; i += 4) at<uint32_t>(path, i) = 0;
    at<uint32_t>(path, 0x3B4) = title_global<uint32_t>(0x0083EBC8);
    at<uint32_t>(path, 0x38C) = 0;
    at<uint32_t>(actor, 0x7C4) = 0;
    SetXmmScalar(0, title_global<uint32_t>(0x0083EBC8));
    ctx.eax = 0, ctx.ecx = 0, ctx.edx = path;
}

// the index of the entity's slot (by the entity's +0x224) in the 16 slots of 0x1c bytes at 0x9881c8, 0 when none;
// the slot (or the end) in end
uint32_t Actor_FindSlotIndex(uint32_t ent, uint32_t& end) {
    const uint32_t key = at<uint32_t>(ent, 0x224);
    uint32_t index = 0;
    for (end = 0x009881C8; end < 0x00988388; end += 0x1C, index++)
        if (title_global<uint32_t>(end) == key) return index;
    return 0;
}


// releases the claim of the actor's sentient on its node: Sentient_SetClaimedNode (0x200a00, the sentient in ebx)
// to the null handle, from the game's pushed slot (the actor in ecx with its low word cleared); its eax
uint32_t Actor_ReleaseNodeClaim(uint32_t actor) {
    Pushed slot(actor);
    title_global<uint16_t>(slot.addr()) = 0;
    const uint32_t value = title_global<uint32_t>(slot.addr());
    Pushed ebx(t_ctx->ebx);
    return CallRegs(0x00200A00, {{&X86Context::eax, value}, {&X86Context::ebx, at<uint32_t>(actor, 4)}}, {value});
}

// a new node (0x20 bytes, built by 0x2028a0 from a and b) appended to the list (a count, its sentinel at +8, the last
// node at +0xc): node {next = the sentinel, prev = the old last}; the node in eax
uint32_t List_AppendNew(uint32_t list, uint32_t a, uint32_t b, uint32_t& old_last) {
    uint32_t node = Call(0x00042C10, {0x20});
    if (node != 0) node = CallRegs(0x002028A0, {{&X86Context::ecx, b}, {&X86Context::edi, node}}, {a});
    at<uint32_t>(node, 0) = list + 8;
    old_last = at<uint32_t>(list, 0x0C);
    at<uint32_t>(node, 4) = old_last;
    at<uint32_t>(old_last, 0) = node;
    at<uint32_t>(list, 0x0C) = node;
    at<uint32_t>(list, 0) += 1;
    return node;
}

// the actor's path is dropped unless it still ends at the sentient's goal (0x200e90: the goal +0xc, its radius +0x18
// in xmm4, height 80); 0 when dropped, else what the check gave
uint32_t Actor_TrimPathAtGoal(uint32_t actor) {
    X86Context& ctx = *t_ctx;
    const uint32_t sentient = at<uint32_t>(actor, 4);
    SetXmmScalar(4, at<uint32_t>(sentient, 0x18));
    Pushed esi(ctx.esi);
    const uint32_t r = CallRegs(0x00200E90, {{&X86Context::eax, actor + 0x3C0}, {&X86Context::edx, sentient + 0x0C},
                                {&X86Context::esi, actor + 0x3C0}}, {0x42A00000});
    if (r != 0) return r;
    Pushed ebx(ctx.ebx);
    ClearPath_actor_ai(actor);
    return 0;
}

// every actor with a path whose path crosses the bad place of its sentient's team (0x200e20) has it dropped
void BadPlace_ClearCrossingPaths() {
    X86Context& ctx = *t_ctx;
    Pushed ebp(ctx.ebp), esi(ctx.esi), edi(ctx.edi);
    uint32_t actor = CallReg(&X86Context::esi, 0xFFFFFFFF, 0x001FC0C0, {});
    if (actor == 0) return;
    Pushed ebx(ctx.ebx);
    while (actor != 0) {
        if (at<int16_t>(actor, 0x740) > 0) {
            const uint32_t team = at<uint32_t>(at<uint32_t>(actor, 4), 4);
            if (CallRegs(0x00200E20, {{&X86Context::eax, actor + 0x3C0}, {&X86Context::esi, actor + 0x3C0}, {&X86Context::edi, actor}},
                         {team}) != 0) {
                ClearPath_actor_ai(actor);
            }
        }
        actor = CallRegs(0x001FC060, {{&X86Context::eax, actor}, {&X86Context::esi, 0xFFFFFFFF}, {&X86Context::edi, actor}}, {});
    }
}


// every corpse slot in use (the first word of the 0x1c-byte slots at 0x9881c8, as many as 0x985418 counts) has its
// entity freed (0x2be420, the entity of the handle or 0 when stale); eax the count as last read
uint32_t Actor_FreeAllCorpses() {
    X86Context& ctx = *t_ctx;
    Pushed esi(ctx.esi);
    uint32_t count = title_global<uint32_t>(0x00985418);
    if (int32_t(count) <= 0) return count;
    Pushed ebx(ctx.ebx), edi(ctx.edi);
    for (int32_t i = 0; i < int32_t(count); i++) {
        const uint32_t handle = title_global<uint32_t>(0x009881C8 + uint32_t(i) * 0x1C);
        if (handle != 0) {
            const uint32_t index = handle & 0xFFF;
            uint32_t ent = 0;
            if (int32_t(index) < 0x540 && (handle >> 12) == title_global<uint32_t>(0x0097A96C + index * 8))
                ent = title_global<uint32_t>(0x0097A968 + index * 8);
            CallRet(0x00203226, 0x002BE420, {ent, 0});  // the game's return address: bodies.cpp's BodyFreed logs it
        }
        count = title_global<uint32_t>(0x00985418);
    }
    return count;
}

// the sentient's nearest path node (+0x4a), found again once a frame (+0x4c the time) from its entity's origin: the
// node tree's search (0x2b0820) from the old node, the origin in the game's frame; with 0x986014 set the node is
// cleared. eax as the game leaves it
uint32_t Sentient_UpdateNearestNode(uint32_t sentient, uint32_t eax) {
    X86Context& ctx = *t_ctx;
    const uint8_t off = title_global<uint8_t>(0x00986014);
    eax = (eax & 0xFFFFFF00u) | off;
    if (off != 0) {
        at<uint16_t>(sentient, 0x4A) = 0;
        return eax;
    }
    const uint32_t now = title_global<uint32_t>(kLevelTime);
    if (at<uint32_t>(sentient, 0x4C) == now) return now;
    at<uint32_t>(sentient, 0x4C) = now;
    const uint32_t entry = ctx.esp;
    const uint32_t origin = entry - 0x0C;  // the game's frame
    const uint32_t ent = at<uint32_t>(sentient, 0);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(origin, i) = at<uint32_t>(ent, 0x140 + i);
    SetXmmScalar(0, at<uint32_t>(ent, 0x148));
    title_global<uint32_t>(origin - 4) = ctx.ebx;
    title_global<uint32_t>(origin - 8) = ctx.esi;
    ctx.esp = origin - 8;
    const uint32_t slot = sentient + 0x4A;
    const uint32_t old = CallRegs(0x002BA010, {{&X86Context::eax, slot}, {&X86Context::esi, slot}}, {});
    uint32_t found = CallRegs(0x002B0820, {{&X86Context::ebx, title_global<uint32_t>(kPathNodeBlocks)}, {&X86Context::ecx, origin},
                              {&X86Context::edx, old}, {&X86Context::esi, slot}}, {});
    if (found != 0) {
        const uint16_t node = at<uint16_t>(found, 0);
        at<uint16_t>(slot, 0) = node;
        found = (found & 0xFFFF0000u) | node;
    }
    ctx.esp = entry;
    return found;
}

// the actor forgets a sentient: its record's first word (+0x850, 0x50 bytes a sentient) cleared, its slots cleared
// (0x1fa7f0), the enemy (the sentient's +0x3c) dropped through 0x2184f0 when it is that one, and +0x12a0, +0x12a4
// cleared when they hold it; eax as the game leaves it
uint32_t Actor_ForgetSentient(uint32_t actor, uint32_t sentient) {
    const int32_t index = int32_t(sentient - title_global<uint32_t>(kSentients)) / 0x60;
    at<uint32_t>(actor + uint32_t(index) * 0x50, 0x850) = 0;
    uint32_t eax = CallRegs(0x001FA7F0, {{&X86Context::eax, actor}, {&X86Context::edx, sentient}}, {});
    const uint32_t own = at<uint32_t>(actor, 4);
    if (sentient == at<uint32_t>(own, 0x3C))
        eax = CallRegs(0x002184F0, {{&X86Context::ecx, own}, {&X86Context::edx, 0}}, {0});
    if (sentient == at<uint32_t>(actor, 0x12A0)) at<uint32_t>(actor, 0x12A0) = 0;
    if (sentient == at<uint32_t>(actor, 0x12A4)) at<uint32_t>(actor, 0x12A4) = 0;
    return eax;
}

// the sentient's velocity into out: its actor's (+0x2a0) or else its client's (+0x10 of the entity's +0x23c); ecx
// and edx as the game leaves them
void Sentient_GetVelocity(uint32_t sentient, uint32_t out, uint32_t& ecx, uint32_t& edx) {
    const uint32_t ent = at<uint32_t>(sentient, 0);
    const uint32_t actor = at<uint32_t>(ent, 0x240);
    const uint32_t from = actor != 0 ? actor + 0x2A0 : at<uint32_t>(ent, 0x23C) + 0x10;
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(out, i) = at<uint32_t>(from, i);
    edx = actor != 0 ? actor : at<uint32_t>(ent, 0x23C);
    ecx = at<uint32_t>(from, 8);
}


// damage that would kill the actor (at least the entity's health, +0x350) while +0xcc is 0 and the actor is in state
// 10 (from its stack, +0xa4 up to the top +0xbc, or by 0x1fbfb0 for state 12) only takes it to the damage's excess
// plus one, with +0xd0 set; 0 otherwise
int32_t Actor_LethalDamageExcess(uint32_t actor, int32_t damage) {
    X86Context& ctx = *t_ctx;
    const int32_t health = at<int32_t>(at<uint32_t>(actor, 0), 0x350);
    if (damage < health || at<uint32_t>(actor, 0xCC) != 0) return 0;
    bool found = false;
    uint32_t i = 0;
    if (at<int32_t>(actor, 0xBC) >= 0) {
        for (; int32_t(i) <= at<int32_t>(actor, 0xBC); i++)
            if (at<uint32_t>(actor, 0xA4 + i * 4) == 10) { found = true; break; }
    }
    if (!found) {
        Pushed esi(ctx.esi);
        found = CallRegs(0x001FBFB0, {{&X86Context::eax, i}, {&X86Context::edx, actor}, {&X86Context::esi, 0x0C}}, {}) != 0;
    }
    if (!found) return 0;
    at<uint32_t>(actor, 0xD0) = 1;
    return int32_t(uint32_t(damage) - uint32_t(health) + 1);
}

// another sentient (other) forgets a sentient being removed: its actor forgets it (0x1fd920), a held entity (+8)
// whose sentient it is passes to the sentient's (+8) when other's +4 is team, else is dropped, and its enemy (+0x3c)
// is cleared when it is that one; eax the held entity as it was
uint32_t Sentient_ForgetRemoved(uint32_t other, uint32_t sentient, uint32_t team) {
    X86Context& ctx = *t_ctx;
    Pushed esi(ctx.esi), edi(ctx.edi);
    const uint32_t actor = at<uint32_t>(at<uint32_t>(other, 0), 0x240);
    if (actor != 0) CallRegs(0x001FD920, {{&X86Context::esi, actor}, {&X86Context::edi, sentient}}, {});
    const uint32_t held = at<uint32_t>(other, 8);
    if (held != 0 && at<uint32_t>(held, 0x244) == sentient) {
        if (at<uint32_t>(other, 4) == team) at<uint32_t>(other, 8) = at<uint32_t>(sentient, 8);
        else at<uint32_t>(other, 8) = 0;
    }
    if (at<uint32_t>(other, 0x3C) == sentient) at<uint32_t>(other, 0x3C) = 0;
    return held;
}

// the actor ignores its enemy until now + msec (+0x1c of its record of the enemy) and forgets it (0x1fd920)
uint32_t Actor_IgnoreEnemyFor(uint32_t actor, uint32_t msec) {
    X86Context& ctx = *t_ctx;
    Pushed esi(ctx.esi), edi(ctx.edi);
    const uint32_t until = title_global<uint32_t>(kLevelTime) + msec;
    const uint32_t enemy = at<uint32_t>(at<uint32_t>(actor, 4), 0x3C);
    const int32_t index = int32_t(enemy - title_global<uint32_t>(kSentients)) / 0x60;
    at<uint32_t>(actor + uint32_t(index) * 0x50, 0x86C) = until;
    return CallRegs(0x001FD920, {{&X86Context::esi, actor}, {&X86Context::edi, at<uint32_t>(at<uint32_t>(actor, 4), 0x3C)}}, {});
}

// the actor of an entity handle (+0x240 of its entity), 0 when the handle is stale or the entity missing
uint32_t Actor_FromHandle(uint32_t handle, uint32_t& ecx, uint32_t& edx) {
    const uint32_t index = handle & 0xFFF;
    ecx = index;
    edx = handle;
    if (int32_t(index) >= 0x540) return 0;
    edx = handle >> 12;
    if (edx != title_global<uint32_t>(0x0097A96C + index * 8)) return 0;
    ecx = title_global<uint32_t>(0x0097A968 + index * 8);
    if (ecx == 0) return 0;
    return at<uint32_t>(ecx, 0x240);
}

// the global at 0x95f450 moves by its velocity: +0 += +0x34 (three floats); eax the object
uint32_t Global_AddVelocity() {
    const uint32_t p = title_global<uint32_t>(0x0095F450);
    for (uint32_t i = 0; i < 12; i += 4) {
        const float v = at<float>(p, 0x34 + i) + at<float>(p, i);
        at<float>(p, i) = v;
        SetXmmScalar(0, Bits(v));
    }
    return p;
}


// a path (0xf7 words) cleared, its lookahead (+0x3b4) back to the default and +0x38c 0
void Path_Reset(uint32_t path) {
    X86Context& ctx = *t_ctx;
    for (uint32_t i = 0; i < 0xF7 * 4; i += 4) at<uint32_t>(path, i) = 0;
    at<uint32_t>(path, 0x3B4) = title_global<uint32_t>(0x0083EBC8);
    at<uint32_t>(path, 0x38C) = 0;
    SetXmmScalar(0, title_global<uint32_t>(0x0083EBC8));
    ctx.eax = 0, ctx.ecx = 0;
}

// the index of a name in the 19 {name, value} pairs at 0x8fedb0 (Q_stricmpn, 99999 characters), 0 when none
uint32_t Actor_NameIndex(uint32_t name) {
    X86Context& ctx = *t_ctx;
    Pushed esi(ctx.esi);
    for (uint32_t i = 0; i < 0x13; i++) {
        const uint32_t entry = title_global<uint32_t>(0x008FEDB0 + i * 8);
        if (entry == 0 || name == 0) continue;
        if (Call(0x000441C0, {name, entry, 0x1869F}) == 0) return i;
    }
    return 0;
}

// the entity's next think (+0x254) is the one in ecx while its velocity (+0x2a0) is under 1 across, else 0x987be8;
// +0x27c = 7, byte +0x285 = 0; ecx as stored
uint32_t Actor_SetMoveThink(uint32_t ent, uint32_t ecx) {
    X86Context& ctx = *t_ctx;
    const float vx = at<float>(ent, 0x2A0), vy = at<float>(ent, 0x2A4);
    const float xx = vx * vx;
    const float yy = vy * vy;
    const float one = g(0x0083EB20);
    const float sum = xx + yy;
    SetXmmScalar(0, Bits(one));
    SetXmmScalar(1, Bits(yy));
    SetXmmScalar(2, Bits(sum));
    if (!(one > sum)) ecx = 0x00987BE8;
    at<uint32_t>(ent, 0x254) = ecx;
    at<uint32_t>(ent, 0x27C) = 7;
    at<uint8_t>(ent, 0x285) = 0;
    ctx.ecx = ecx;
    return ecx;
}

// a counter bumped (+0x28), +0x2c = the next millisecond and +0x34 = half a second on (0x1f5)
void Timer_Bump(uint32_t obj) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(obj, 0x28) += 1;
    ctx.ecx = title_global<uint32_t>(kLevelTime) + 1;
    at<uint32_t>(obj, 0x2C) = ctx.ecx;
    ctx.edx = title_global<uint32_t>(kLevelTime) + 0x1F5;
    at<uint32_t>(obj, 0x34) = ctx.edx;
}


// out = the 2D direction from b to a, made unit (1 / the x87 length as a float); the length on the x87 stack, ecx its
// float bits (the game's scratch slot)
double Vec2_DirectionTo(uint32_t out, uint32_t a, uint32_t b, uint32_t& ecx) {
    const float x = at<float>(a, 0) - at<float>(b, 0);
    at<float>(out, 0) = x;
    const double xx = X87(double(x) * double(x));
    const float y = at<float>(a, 4) - at<float>(b, 4);
    const double yy = X87(double(y) * double(y));
    at<float>(out, 4) = y;
    const double length = X87(std::sqrt(X87(xx + yy)));
    const float lf = float(length);
    ecx = Bits(lf);
    const float inv = g(0x0083EB20) / lf;
    at<float>(out, 0) = x * inv;
    const float uy = y * inv;
    at<float>(out, 4) = uy;
    SetXmmScalar(0, Bits(inv));
    SetXmmScalar(1, Bits(uy));
    return length;
}

// the actor's weapon (+0xf0, its index by 0x2acb00) is of class 3 (+0x98 of the def); 0 without an actor or entity
uint32_t Actor_WeaponIsClass3(uint32_t actor) {
    X86Context& ctx = *t_ctx;
    if (actor == 0 || at<uint32_t>(actor, 0) == 0) return 0;
    uint32_t index;
    {
        Pushed esi(ctx.esi);
        index = CallRegs(0x002ACB00, {{&X86Context::eax, actor}, {&X86Context::esi, at<uint32_t>(actor, 0xF0)}}, {}) & 0xFF;
        ctx.ecx = title_global<uint32_t>(0x0095F4D8);
    }
    const uint32_t def = at<uint32_t>(ctx.ecx, index * 4);
    return def != 0 && at<uint32_t>(def, 0x98) == 3 ? 1 : 0;
}

// the slot (0x8dd228, 8 bytes each: the object and its use count) of the entity's handle (+0x24c: slot in the low
// byte, the count above), 0 when stale; ecx and edx as the game leaves them
uint32_t Entity_HandleObject(uint32_t ent, uint32_t& ecx, uint32_t& edx) {
    const uint32_t handle = at<uint32_t>(ent, 0x24C);
    const uint32_t index = handle & 0xFF;
    ecx = handle >> 8;
    edx = title_global<uint32_t>(0x008DD22C + index * 8);
    if (ecx != edx) return 0;
    return title_global<uint32_t>(0x008DD228 + index * 8);
}

// Path_FindPath: the A* search from the start node to the goal node (*goal) over the path nodes' links, into the path.
// The open list is kept sorted by f = g + h and linked through the nodes (+0x6c next, +0x70 prev) from a head node in
// the function's own frame (a path node cleared, its part from +0x28 built by PathNode_Construct, its four script
// strings released on the way out), so the frame sits where the game's does. Each node this search reaches keeps
// the search's id (+0x68, the counter 0x985fdc bumped once a search), its parent (+0x74), its cost from the start g
// (+0x78) and h, its 2D distance to the goal point (+0x7c, on the x87 at the game's precision, computed when first
// reached). Links are 12 bytes from +0x64 (+0x24 their count, a short): the node's handle, a blocked byte per team
// (+4) and the cost (+8). A popped node is closed (+0x70 cleared); a link that lowers a reached node's g moves it in
// the list (or puts a closed one back). An insertion that walks 50000 nodes gives up. Found: 1 without a path, else
// the path built back from the goal (0x2144f0: the path in ecx, the team in edx; start point, goal point, start
// node, goal node and a5, a6 on the stack); 0 when the list runs out or the walk gives up. The registers end as the
// game's code leaves them: eax the result, ecx and edx from the releases, xmm0 and xmm1 the last f and sum
uint32_t Path_FindPath(uint32_t path, uint32_t team, uint32_t start_pos, uint32_t start, uint32_t goal_pos, uint32_t a5,
                       uint32_t a6, uint32_t goal) {
    X86Context& ctx = *t_ctx;
    const uint32_t entry = ctx.esp;
    const uint32_t frame = entry - 0x94;     // the game's esp after its four pushes
    const uint32_t head = frame + 0x14;      // the list's head node (0x80 bytes)
    title_global<uint32_t>(entry - 0x88) = ctx.ebx;
    title_global<uint32_t>(entry - 0x8C) = ctx.ebp;
    title_global<uint32_t>(entry - 0x90) = ctx.esi;
    title_global<uint32_t>(entry - 0x94) = ctx.edi;
    uint32_t ebp = ctx.ebp, esi = head + 0x28, edi = ctx.edi, edx = 0;  // the game's registers, for its calls
    at<uint16_t>(head, 0) = 0;
    at<uint32_t>(head, 4) = 0;
    at<uint32_t>(head, 8) = 0;
    at<uint16_t>(head, 0x24) = 0;
    at<uint16_t>(head, 0x26) = 0;
    for (const uint32_t off : {0x14u, 0x10u, 0x0Cu, 0x20u, 0x1Cu, 0x18u}) at<uint32_t>(head, off) = 0;
    ctx.ebx = 0;
    ctx.esi = esi;
    GameCall(frame, 0x001FDAD4, 0x0002BD50);  // PathNode_Construct(esi)
    const uint32_t id = title_global<uint32_t>(kPathSearchId) + 1;
    title_global<uint32_t>(kPathSearchId) = id;
    edx = start;
    ctx.xmm[0] = X86Xmm{};
    at<uint32_t>(start, 0x68) = id;
    at<uint32_t>(start, 0x74) = head;
    at<uint32_t>(head, 0x68) = 0;
    at<uint32_t>(head, 0x70) = 0;
    at<uint32_t>(head, 0x74) = 0;
    at<float>(head, 0x78) = 0.0f;
    at<float>(head, 0x7C) = 0.0f;
    at<uint32_t>(start, 0x6C) = 0;
    at<uint32_t>(start, 0x70) = head;
    at<float>(start, 0x78) = 0.0f;
    at<uint32_t>(head, 0x6C) = start;

    uint32_t result = 0;
    uint32_t releases = 0x001FDCD2;  // the return addresses of the four releases on the way out
    uint32_t node = start;
    for (;;) {
        edi = node;
        if (node == at<uint32_t>(goal, 0)) {
            if (path == 0) {
                result = 1;
                releases = 0x001FDD0E;
                break;
            }
            ctx.esp = frame;
            for (const uint32_t v : {a6, a5, node, edx, goal_pos, start_pos}) {
                ctx.esp -= 4;
                title_global<uint32_t>(ctx.esp) = v;
            }
            ctx.eax = start_pos, ctx.ecx = path, ctx.edx = team;
            ctx.ebx = 0, ctx.ebp = ebp, ctx.esi = a5, ctx.edi = node;
            GameCall(ctx.esp, 0x001FDD67, 0x002144F0);  // pops its six arguments
            result = ctx.eax;
            releases = 0x001FDD72;
            esi = result;
            break;
        }
        const uint32_t next = at<uint32_t>(node, 0x6C);
        at<uint32_t>(head, 0x6C) = next;
        if (next != 0) at<uint32_t>(next, 0x70) = head;
        int32_t i = 0;
        at<int32_t>(frame, 0x10) = 0;
        bool gave_up = false;
        if (at<int16_t>(node, 0x24) > 0) {
            ebp = 0;
            do {
                const uint32_t link = at<uint32_t>(node, 0x64) + ebp;
                edx = link;
                if (at<uint8_t>(link, 4 + team) == 0) {
                    esi = title_global<uint32_t>(kPathNodeBlocks);
                    if (at<uint32_t>(esi, uint32_t(uint16_t((at<uint16_t>(link, 0) >> 9) - 1)) * 4 + 8) != 0) {
                        const uint16_t handle = at<uint16_t>(link, 0);
                        uint32_t nb = 0;
                        if (handle != 0 && handle != 0xFFFF) {
                            const uint32_t block = at<uint32_t>(esi, uint32_t(uint16_t((handle >> 9) - 1)) * 4 + 8);
                            if (block != 0) {
                                esi = at<uint32_t>(block, 0x10);
                                nb = ((uint32_t(handle) & 0x1FF) << 7) + esi;
                            }
                        }
                        const float g = at<float>(link, 8) + at<float>(node, 0x78);
                        SetXmmSum(1, at<float>(link, 8), at<float>(node, 0x78));
                        const uint32_t current = title_global<uint32_t>(kPathSearchId);
                        bool place = true;
                        if (at<uint32_t>(nb, 0x68) == current) {
                            if (g >= at<float>(nb, 0x78)) {
                                place = false;
                            } else if (const uint32_t prev = at<uint32_t>(nb, 0x70); prev != 0) {
                                edx = at<uint32_t>(nb, 0x6C);
                                at<uint32_t>(prev, 0x6C) = edx;
                                if (const uint32_t after = at<uint32_t>(nb, 0x6C); after != 0) {
                                    edx = at<uint32_t>(nb, 0x70);
                                    at<uint32_t>(after, 0x70) = edx;
                                }
                            }
                        } else {
                            // h: the x87 sequence of the game, its scratch slots left as it leaves them
                            const float px = at<float>(nb, 0x44);
                            at<uint32_t>(nb, 0x68) = current;
                            const double dx = X87(double(px) - double(at<float>(goal_pos, 0)));
                            const double dy = X87(double(at<float>(nb, 0x48)) - double(at<float>(goal_pos, 4)));
                            const double dx2 = X87(dx * dx);
                            const double dy2 = X87(dy * dy);
                            const double sum = X87(dx2 + dy2);
                            const double root = X87(std::sqrt(sum));
                            ctx.st[(ctx.top - 1) & 7] = root;
                            ctx.st[(ctx.top - 2) & 7] = root;
                            ctx.st[(ctx.top - 3) & 7] = dy2;
                            at<float>(nb, 0x7C) = float(root);
                        }
                        if (place) {
                            const float h = at<float>(nb, 0x7C);
                            at<uint32_t>(nb, 0x74) = node;
                            at<float>(nb, 0x78) = g;
                            edx = at<uint32_t>(head, 0x6C);
                            esi = 0;
                            const float f = h + g;
                            SetXmmSum(0, h, g);
                            uint32_t before = head;
                            if (edx != 0) {
                                for (;;) {
                                    edx = at<uint32_t>(before, 0x6C);
                                    const float other = at<float>(edx, 0x7C) + at<float>(edx, 0x78);
                                    SetXmmSum(1, at<float>(edx, 0x7C), at<float>(edx, 0x78));
                                    if (other >= f) break;
                                    if (int32_t(++esi) >= 50000) {
                                        gave_up = true;
                                        break;
                                    }
                                    before = edx;
                                    if (at<uint32_t>(edx, 0x6C) == 0) break;
                                }
                            }
                            if (gave_up) break;
                            at<uint32_t>(nb, 0x70) = before;
                            edx = at<uint32_t>(before, 0x6C);
                            at<uint32_t>(nb, 0x6C) = edx;
                            at<uint32_t>(before, 0x6C) = nb;
                            if (const uint32_t after = at<uint32_t>(nb, 0x6C); after != 0) at<uint32_t>(after, 0x70) = nb;
                        }
                    }
                }
                i++;
                ebp += 0x0C;
                at<int32_t>(frame, 0x10) = i;
            } while (i < at<int16_t>(node, 0x24));
            if (!gave_up) edx = kernel::R32(entry + 0x10);
        }
        if (gave_up) break;
        at<uint32_t>(node, 0x70) = 0;
        node = at<uint32_t>(head, 0x6C);
        if (node == 0) break;
    }

    // the head's four script strings released (0x11d640, each in ecx), from the last to the first
    if (releases != 0x001FDD72) ctx.ebx = 0, ctx.ebp = ebp, ctx.esi = esi, ctx.edi = edi, ctx.edx = edx;
    else ctx.esi = esi;  // after the path's build, the registers as it leaves them (esi its result)
    for (uint32_t k = 0; k < 4; k++) {
        ctx.ecx = head + 0x3C - k * 4;
        GameCall(frame, releases + k * 9, 0x0011D640);
    }
    ctx.edi = title_global<uint32_t>(frame);
    ctx.esi = title_global<uint32_t>(frame + 4);
    ctx.ebp = title_global<uint32_t>(frame + 8);
    ctx.ebx = title_global<uint32_t>(frame + 0x0C);
    ctx.esp = entry;
    return result;
}
}  // namespace

using decomp::Arg;
using decomp::ArgF;

// the actor in ecx, the node in edx; the score on the x87 stack
DECOMP_FUNC(00201640) {
    uint32_t eax = 0;
    const double score = decomp::Actor_CoverNodeScore(ctx.ecx, ctx.edx, eax);
    ctx.eax = eax;
    x87_push(ctx, score);
    decomp::ReturnCdecl(ctx);
}

// the actor in ebx, the query's mask in eax, origin, the two query arguments and the callbacks on the stack (the
// function pops them)
DECOMP_FUNC(001FFE10) {
    ctx.eax = decomp::Actor_GatherCoverNodes(ctx.ebx, ctx.eax, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4));
    ctx.esp += 0x18;
}

// the entity pointer's pointer in eax, the yaw in xmm1
DECOMP_FUNC(001FFD10) {
    decomp::Actor_SetEntityYaw(ctx.eax, ctx.xmm[1].f[0]);
    decomp::ReturnCdecl(ctx);
}

// out in eax, a in xmm1, b on the stack (the function pops it)
DECOMP_FUNC(001FFD50) {
    decomp::Actor_SetAnglesThroughShort(ctx.eax, ctx.xmm[1].f[0], ArgF(ctx, 0));
    ctx.esp += 8;
}

// the actor in esi
DECOMP_FUNC(001FFDE0) {
    decomp::Actor_ResetPath(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the entity in ecx; the index in eax, the slot in ecx
DECOMP_FUNC(00200300) {
    uint32_t end = 0;
    ctx.edx = decomp::at<uint32_t>(ctx.ecx, 0x224);
    ctx.eax = decomp::Actor_FindSlotIndex(ctx.ecx, end);
    ctx.ecx = end;
    decomp::ReturnCdecl(ctx);
}

// the entity in eax: its slot's first word cleared (slot 0 when none)
DECOMP_FUNC(00200330) {
    uint32_t end = 0;
    ctx.edx = decomp::at<uint32_t>(ctx.eax, 0x224);
    const uint32_t index = decomp::Actor_FindSlotIndex(ctx.eax, end);
    ctx.eax = end;
    ctx.ecx = index * 0x1C;
    decomp::title_global<uint32_t>(0x009881C8 + ctx.ecx) = 0;
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx (ecx ends as the game's slot pops it)
DECOMP_FUNC(00201E70) {
    const uint32_t actor = ctx.ecx;
    ctx.eax = decomp::Actor_ReleaseNodeClaim(actor);
    ctx.ecx = actor & 0xFFFF0000u;
    decomp::ReturnCdecl(ctx);
}

// the list in esi, a and b on the stack (the function pops them); the node in eax
DECOMP_FUNC(00203240) {
    uint32_t old_last = 0;
    ctx.eax = decomp::List_AppendNew(ctx.esi, Arg(ctx, 0), Arg(ctx, 1), old_last);
    ctx.ecx = old_last;
    ctx.edx = ctx.esi + 8;
    ctx.esp += 12;
}

// the actor in edi
DECOMP_FUNC(00201CF0) {
    ctx.eax = decomp::Actor_TrimPathAtGoal(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00201E00) {
    decomp::BadPlace_ClearCrossingPaths();
    ctx.eax = 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002031E0) {
    ctx.eax = decomp::Actor_FreeAllCorpses();
    decomp::ReturnCdecl(ctx);
}

// the sentient in ecx
DECOMP_FUNC(00200AD0) {
    ctx.eax = decomp::Sentient_UpdateNearestNode(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the actor in esi, the sentient in edi
DECOMP_FUNC(001FD920) {
    ctx.eax = decomp::Actor_ForgetSentient(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the sentient in ecx, out in eax
DECOMP_FUNC(001FDFD0) {
    decomp::Sentient_GetVelocity(ctx.ecx, ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the damage in eax, the actor in edi; the damage to take in eax
DECOMP_FUNC(001FD7F0) {
    ctx.eax = uint32_t(decomp::Actor_LethalDamageExcess(ctx.edi, int32_t(ctx.eax)));
    decomp::ReturnCdecl(ctx);
}

// the removed sentient in eax, the other sentient in ebx, the team on the stack
DECOMP_FUNC(001FE070) {
    ctx.eax = decomp::Sentient_ForgetRemoved(ctx.ebx, ctx.eax, Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the actor in ecx, msec in eax
DECOMP_FUNC(001FE1A0) {
    ctx.eax = decomp::Actor_IgnoreEnemyFor(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the handle on the stack (the function pops it); the actor in eax
DECOMP_FUNC(001FE1F0) {
    ctx.eax = decomp::Actor_FromHandle(Arg(ctx, 0), ctx.ecx, ctx.edx);
    ctx.esp += 8;
}

DECOMP_FUNC(001FE230) {
    ctx.eax = decomp::Global_AddVelocity();
    decomp::ReturnCdecl(ctx);
}

// the path in edx
DECOMP_FUNC(001FECF0) {
    decomp::Path_Reset(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the name in edi; the index in eax
DECOMP_FUNC(001FF250) {
    ctx.eax = decomp::Actor_NameIndex(ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax, the think in ecx
DECOMP_FUNC(001FF290) {
    decomp::Actor_SetMoveThink(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the object in eax
DECOMP_FUNC(001FD300) {
    decomp::Timer_Bump(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// out in eax, a in ecx, b in edx; the length on the x87 stack
DECOMP_FUNC(001FD020) {
    uint32_t ecx = 0;
    const double length = decomp::Vec2_DirectionTo(ctx.eax, ctx.ecx, ctx.edx, ecx);
    ctx.ecx = ecx;
    x87_push(ctx, length);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax; the answer in eax
DECOMP_FUNC(001FD1B0) {
    ctx.eax = decomp::Actor_WeaponIsClass3(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the entity in eax: its handle's object is there (eax 1)
DECOMP_FUNC(001FD350) {
    uint32_t ecx = 0, edx = 0;
    const uint32_t object = decomp::Entity_HandleObject(ctx.eax, ecx, edx);
    ctx.ecx = ecx;
    ctx.edx = object;
    ctx.eax = object != 0 ? 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the entity in eax: its handle's object is there without bit 3 of its +0x10 (eax 1)
DECOMP_FUNC(001FD390) {
    uint32_t ecx = 0, edx = 0;
    const uint32_t object = decomp::Entity_HandleObject(ctx.eax, ecx, edx);
    ctx.ecx = ecx;
    ctx.edx = edx;
    ctx.eax = object != 0 ? ((decomp::at<uint32_t>(object, 0x10) >> 3) & 1) ^ 1 : 0;
    decomp::ReturnCdecl(ctx);
}

// the path, the team, the start point, the start node, the goal point, a5, a6 and the goal node's pointer on the stack
DECOMP_FUNC(001FDA90) {
    ctx.eax = decomp::Path_FindPath(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), Arg(ctx, 5), Arg(ctx, 6),
                                    Arg(ctx, 7));
    decomp::ReturnCdecl(ctx);
}

// ---- from ai_game_small3.cpp ----
// Small actor, sentient, path, player, vehicle and game entity helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/ai_game_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// SP_info_grenade_hint (00202A70): spawn - the entity's origin becomes a grenade hint (0x0095ee20, at most 128);
// entity freed.
void SP_info_grenade_hint(X86Context& c) {
    c.edx = R32(0x985FD4u);
    if (c.edx >= 0x80u) {
        Push(c, 0x80u);
        Push(c, 0x83D0CCu);
        CallAt(c, 0x00248AF0, 0x00202A8D);
        c.edx = R32(0x985FD4u);
        c.esp = c.esp + 0x8u;
    }
    c.ecx = R32(c.esp + 0x4u);
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0x140u);
    c.eax = c.edx + c.edx * 2;
    c.eax = c.eax << 2u;
    W32(c.eax + 0x95EE20u, c.esi);
    c.esi = R32(c.ecx + 0x144u);
    W32(c.eax + 0x95EE24u, c.esi);
    c.esi = R32(c.ecx + 0x148u);
    c.edx = c.edx + 1u;
    Push(c, 0x0u);
    Push(c, c.ecx);
    W32(c.eax + 0x95EE28u, c.esi);
    W32(0x985FD4u, c.edx);
    CallAt(c, 0x002BE420, 0x00202AD4);
    c.esp = c.esp + 0x8u;
    c.esi = Pop(c);
    return Ret(c);
}

// Sentient_TakeNodeClaim (002048C0): EAX other sentient, EBX sentient: claims the other's node (+0x48).
void Sentient_TakeNodeClaim(X86Context& c) {
    uint32_t ua = 0;
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x48u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_0020492F;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0020492F;
    c.edx = R32(0x95F4F4u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_0020492F;
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    ua = c.eax;
    Push(c, c.esi);
    c.esi = c.eax;
    if (ua != 0) {
        Push(c, c.edi);
        c.edi = c.ebx + 0x48u;
        c.eax = c.edi;
        CallAt(c, 0x00014480, 0x00204907);
        if ((c.eax & 0xFF) != 0) {
            c.eax = c.edi;
            CallAt(c, 0x002BA010, 0x00204912);
            c.edx = c.eax;
            CallAt(c, 0x002BA2A0, 0x00204919);
        }
        c.eax = c.ebx;
        CallAt(c, 0x002CABF0, 0x00204920);
        SetLow16(c.eax, uint32_t(R16(c.esi)));
        W16(c.edi, uint16_t((c.eax & 0xFFFF)));
        SetLow16(c.ecx, uint32_t(R16(c.esi)));
        W16(c.ebx + 0x50u, uint16_t((c.ecx & 0xFFFF)));
        c.edi = Pop(c);
    }
    c.esi = Pop(c);
loc_0020492F:
    return Ret(c);
}

// Actor_Grenade_CoverAttack (00204F80): (actor in EAX): grenade state: cower without an enemy, else the cover
// attack anim.
void Actor_Grenade_CoverAttack(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.ecx + 0x3Cu);
    if (c.edx == 0) {
        W32(c.eax + 0x28u, 0x25Au);
        c.edx = R32(0x98540Cu);
        c.edx = c.edx + 1u;
        W32(c.eax + 0x2Cu, c.edx);
        c.ecx = R32(0x98540Cu);
        Push(c, c.esi);
        c.ecx = c.ecx + 0x1F5u;
        c.esi = 0x987BC8u;
        W32(c.eax + 0x34u, c.ecx);
        W32(c.eax + 0x12Cu, 0x1u);
        CallAt(c, 0x00203DE0, 0x00204FBF);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.ecx = R32(c.eax + 0x280u);
    ua = c.ecx;
    c.edx = R32(c.eax + 0x820u);
    W32(c.eax + 0x12Cu, 0x3u);
    W32(c.eax + 0x254u, c.edx);
    if (ua != 0) {
        W32(c.eax + 0x27Cu, c.ecx);
        W8(c.eax + 0x285u, uint8_t(0x1u));
        return Ret(c);
    }
    W32(c.eax + 0x27Cu, 0x4u);
    W8(c.eax + 0x285u, uint8_t(0x1u));
    return Ret(c);
}

// Sentient_GetLaggedEyeOrigin (00207C00): EAX sentient, ECX out, ESI out time: a player's eye one frame back, else
// the eye now.
void Sentient_GetLaggedEyeOrigin(X86Context& c) {
    c.edx = R32(c.eax);
    Push(c, c.edi);
    c.edi = R32(c.edx + 0x23Cu);
    if (c.edi != 0) {
        c.edx = R32(0x95F428u);
        c.edx = c.edx - 1u;
        if (int32_t(c.edx) < 0) {
            c.edx = 0x1u;
        }
        c.eax = c.edx + c.edx * 2;
        c.eax = c.eax << 2u;
        c.edi = R32(c.eax + 0x95F42Cu);
        W32(c.ecx, c.edi);
        c.edi = R32(c.eax + 0x95F430u);
        W32(c.ecx + 0x4u, c.edi);
        c.eax = R32(c.eax + 0x95F434u);
        W32(c.ecx + 0x8u, c.eax);
        c.ecx = R32(c.edx * 4 + 0x95F444u);
        W32(c.esi, c.ecx);
        c.edi = Pop(c);
        return Ret(c);
    }
    CallAt(c, 0x002066E0, 0x00207C4B);
    c.edx = R32(0x98540Cu);
    W32(c.esi, c.edx);
    c.edi = Pop(c);
    return Ret(c);
}

// Actor_Grenade_Grab (002091E0): ESI actor: grabs a grenade (attach / detach the model, the grenade stops, owner
// set).
void Actor_Grenade_Grab(X86Context& c) {
    c.eax = R32(c.esi + 0x1310u);
    c.ecx = uint32_t(R8(c.eax + 0x3u));
    c.edx = R32(0x95F4D8u);
    c.eax = R32(c.edx + c.ecx * 4);
    c.ecx = R32(c.esi);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x57Cu);
    Push(c, 0x831E14u);
    Push(c, c.edi);
    Push(c, c.ecx);
    CallAt(c, 0x002E9230, 0x00209208);
    Push(c, 0x0u);
    Push(c, 0x831E14u);
    Push(c, c.edi);
    c.edi = R32(c.esi);
    c.ecx = c.ecx | 0xFFFFFFFFu;
    CallAt(c, 0x002E9370, 0x0020921A);
    c.edx = R32(c.esi + 0x1310u);
    W32(c.esi + 0x12Cu, 0x3u);
    W32(c.edx + 0x14u, 0x0u);
    c.eax = R32(c.esi + 0x1310u);
    W32(c.eax + 0xD4u, R32(c.eax + 0xD4u) | 0x1u);
    c.eax = R32(c.esi);
    c.eax = R32(c.eax + 0x224u);
    c.ecx = R32(c.esi + 0x1310u);
    c.esp = c.esp + 0x18u;
    W32(c.ecx + 0x2B0u, c.eax);
    c.edi = Pop(c);
    return Ret(c);
}

// Path_Route (0020C820): (EAX goal point, stack path, team, start node, two search arguments; ret 0x14): a route
// from `start` to the node nearest the goal.
void Path_Route(X86Context& c) {
    c.esp = c.esp - 0x204u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x18u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x0020C84D);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.esp = c.esp + 0x204u;
        return Ret(c, 0x14);
    }
    c.ecx = R32(c.esp + 0x214u);
    W32(c.esp + 0x4u, c.eax);
    c.eax = R32(c.esp + 0x21Cu);
    c.edx = c.esp + 0x4u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x21Cu);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x218u);
    Push(c, 0x1u);
    Push(c, c.esi);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x220u);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x001FDA90, 0x0020C897);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x14);
}

// Actor_CanShootEnemy (0020EAF0): (EAX actor): a clear shot from the muzzle at the sentient's enemy.
void Actor_CanShootEnemy(X86Context& c) {
    c.esp = c.esp - 0x18u;
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    c.ecx = c.esp + 0x4u;
    CallAt(c, 0x002066E0, 0x0020EB05);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBB8u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x00206080, 0x0020EB25);
    if (c.eax == 0) {
        c.edi = Pop(c);
        c.esp = c.esp + 0x18u;
        return Ret(c);
    }
    Push(c, c.edi);
    c.eax = c.esp + 0x14u;
    c.ecx = c.esp + 0x8u;
    CallAt(c, 0x0020A140, 0x0020EB3C);
    c.edi = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// Actor_Grenade_Finish (0020F7A0): / 0x0020f810 (EDX next state, ECX actor): grenade state finish / suspend - the
// held grenade released.
void Actor_Grenade_Finish(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    ua = c.edx; ub = 0x1u;
    Push(c, c.esi);
    c.esi = c.ecx;
    if (ua != ub) {
        c.ecx = R32(c.esi + 0x4u);
        W16(c.esp + 0x4u, uint16_t(0x0u));
        c.eax = R32(c.esp + 0x4u);
        Push(c, c.eax);
        Push(c, c.ecx);
        CallAt(c, 0x00200960, 0x0020F7BE);
    }
    c.eax = R32(c.esi + 0x1310u);
    if (c.eax == 0) goto loc_0020F7FF;
    c.edx = R32(c.eax + 0x378u);
    if (c.edx != R32(c.esi)) goto loc_0020F7FF;
    if ((uint32_t(R8(c.eax + 0xD4u)) & 0x1u) != 0) {
        Push(c, c.edi);
        c.edi = c.esi;
        CallAt(c, 0x00209070, 0x0020F7E3);
        c.edi = R32(c.esi + 0x1310u);
        CallAt(c, 0x002D7FE0, 0x0020F7EE);
        c.edi = Pop(c);
    }
    c.eax = R32(c.esi + 0x1310u);
    W32(c.eax + 0x378u, 0x0u);
loc_0020F7FF:
    c.esi = Pop(c);
    return Jump(c, 0x0020F800);
}

// Actor_UpdateVisibilityIfNeeded (00212060): (ESI actor, EDI sentient; stack cone cos, max squared distance,
// maximum age; ret 12; XMM0).
void Actor_UpdateVisibilityIfNeeded(X86Context& c) {
    c.edx = R32(0x985378u);
    c.ecx = c.edi;
    c.ecx = c.ecx - c.edx;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.eax = c.eax + c.eax * 4;
    c.eax = c.eax << 4u;
    c.ecx = c.eax + c.esi * 1 + 0x850u;
    c.eax = R32(c.ecx + 0x8u);
    if (c.eax == 0) goto loc_002120D1;
    c.edx = R32(c.esp + 0xCu);
    c.eax = c.eax + c.edx;
    if (int32_t(c.eax) < int32_t(R32(0x98540Cu))) goto loc_002120D1;
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_002120D1;
    LoadSS(c, 0, R32(c.esi + 0x828u));
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x4u))) goto loc_002120D1;
    LoadSS(c, 0, R32(c.esi + 0x82Cu));
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x8u))) goto loc_002120D1;
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    return Ret(c, 0xC);
loc_002120D1:
    c.eax = R32(c.esp + 0x8u);
    c.ecx = R32(c.esp + 0x4u);
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.eax = c.esi;
    CallAt(c, 0x00210D10, 0x002120E5);
    c.ebx = Pop(c);
    return Ret(c, 0xC);
}

// Actor_UpdateVisibilityIfStale (00212190): (EAX sentient, ESI actor; stack maximum age; ret 4; XMM0).
void Actor_UpdateVisibilityIfStale(X86Context& c) {
    c.edx = R32(0x985378u);
    Push(c, c.edi);
    c.edi = c.eax;
    c.ecx = c.edi;
    c.ecx = c.ecx - c.edx;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.eax = c.eax + c.eax * 4;
    c.eax = c.eax << 4u;
    c.ecx = c.eax + c.esi * 1 + 0x850u;
    c.eax = R32(c.ecx + 0x8u);
    if (c.eax == 0) goto loc_002121D9;
    c.edx = R32(c.esp + 0x8u);
    c.eax = c.eax + c.edx;
    if (int32_t(c.eax) < int32_t(R32(0x98540Cu))) goto loc_002121D9;
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    c.edi = Pop(c);
    return Ret(c, 0x4);
loc_002121D9:
    c.eax = R32(c.esi + 0x82Cu);
    c.edi = R32(c.edi);
    c.ecx = R32(c.esi + 0x828u);
    Push(c, c.ebx);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ebx = c.edi;
    c.eax = c.esi;
    CallAt(c, 0x00210D10, 0x002121F3);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    return Ret(c, 0x4);
}

// Actor_Death_Start (00212990): (ECX actor): death state Start.
void Actor_Death_Start(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = c.ecx;
    if (R32(c.edi + 0x278u) == 0x8u) goto loc_002129F9;
    c.eax = R32(c.edi);
    c.ecx = R32(c.eax + 0x3CCu);
    if (c.ecx != 0) goto loc_002129F9;
    Push(c, c.esi);
    c.esi = R32(0x98540Cu);
    c.edx = c.edi + 0x198u;
    CallAt(c, 0x002AD810, 0x002129BA);
    ua = c.eax;
    c.esi = Pop(c);
    if (ua != 0) goto loc_002129F9;
    c.ecx = R32(0x98540Cu);
    c.xmm[0] = X86Xmm{};
    Push(c, c.eax);
    c.eax = R32(c.edi);
    W32(c.edi + 0x19Cu, c.ecx);
    W32(c.edx, 0x1u);
    W32(c.edi + 0x1A0u, 0x1F4u);
    W32(c.edi + 0x1A8u, c.xmm[0].u[0]);
    W32(c.edi + 0x1ACu, c.xmm[0].u[0]);
    CallAt(c, 0x00211DB0, 0x002129F6);
    c.esp = c.esp + 0x4u;
loc_002129F9:
    W32(c.edi + 0x28u, 0x190u);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 1u;
    W32(c.edi + 0x2Cu, c.edx);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x1F5u;
    W32(c.edi + 0x34u, c.eax);
    c.eax = 0u;
    c.edi = Pop(c);
    return Ret(c);
}

// Actor_Pain_Finish (00218850): (ECX actor; state Finish): sends the pending pain event.
void Actor_Pain_Finish(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.ecx;
    c.eax = R32(c.esi);
    c.ecx = R32(c.eax + 0x374u);
    if (c.ecx != 0) {
        c.ecx = R32(c.esi + 0x4u);
        c.edx = R32(c.ecx);
        c.ecx = R32(c.ecx + 0x4u);
        Push(c, 0x0u);
        c.eax = c.edx + 0x140u;
        Push(c, c.eax);
        c.eax = 0x1u;
        c.eax = c.eax << (c.ecx & 31);
        Push(c, 0x5u);
        Push(c, c.edx);
        CallAt(c, 0x00214A90, 0x0021887F);
        c.ecx = R32(c.esi);
        W32(c.ecx + 0x374u, 0x0u);
    }
    c.esi = Pop(c);
    return Ret(c);
}

// Path_RouteNearPoint (00218E50): (EAX point; stack path, team, a3, a4, a5; ret 0x14): a route near a point.
void Path_RouteNearPoint(X86Context& c) {
    c.esp = c.esp - 0x204u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x18u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218E7D);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.esp = c.esp + 0x204u;
        return Ret(c, 0x14);
    }
    c.ecx = R32(c.esp + 0x21Cu);
    LoadSS(c, 0, R32(c.esp + 0x218u));
    c.edx = c.esp + 0x4u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x218u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x214u);
    Push(c, 0x0u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x224u);
    Push(c, c.esi);
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    CallAt(c, 0x002176B0, 0x00218ECB);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x14);
}

// Path_RouteAwayFromGrenade (00219100): (EAX start point, EBX path; stack team, grenade point, radius, a4; ret
// 0x10).
void Path_RouteAwayFromGrenade(X86Context& c) {
    c.esp = c.esp - 0x204u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.eax;
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x1Cu;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x0021912E);
    c.edi = c.eax;
    c.esp = c.esp + 0x18u;
    if (c.edi == 0) {
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.esp = c.esp + 0x204u;
        return Ret(c, 0x10);
    }
    c.edx = R32(c.esp + 0x21Cu);
    c.eax = R32(c.esp + 0x218u);
    c.ecx = R32(c.esp + 0x210u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x21Cu);
    Push(c, c.ecx);
    CallAt(c, 0x00219030, 0x00219166);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x10);
}

// Actor_AnimMove (002198A0): (EDI actor, EAX; stack run flag; ret 4): run, walk or stationary animation by
// Actor_AvoidOthers.
void Actor_AnimMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.eax);
    c.eax = c.edi;
    CallAt(c, 0x00214C80, 0x002198A8);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua != ub) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) {
            c.eax = c.eax - 1u;
            if (c.eax == 0) goto loc_002198DE;
            return Ret(c, 0x4);
        }
        Push(c, c.esi);
        c.esi = 0x987BB8u;
        c.eax = c.edi;
        CallAt(c, 0x00203DE0, 0x002198C3);
        c.esi = Pop(c);
        return Ret(c, 0x4);
    }
    c.eax = R32(c.esp + 0x4u);
    if (c.eax == 0) goto loc_002198DE;
    W32(c.esp + 0x4u, 0x987BB8u);
    c.eax = c.edi;
    return Jump(c, 0x00201A10);
loc_002198DE:
    W32(c.esp + 0x4u, 0x987BB8u);
    c.eax = c.edi;
    return Jump(c, 0x00201A80);
}

// Actor_Grenade_Start (002207A0): (ECX actor; state Start): grenade reaction time and distance reaction.
void Actor_Grenade_Start(X86Context& c) {
    c.eax = R32(c.ecx + 0x1310u);
    if (c.eax == 0) {
        c.eax = 0x1u;
        return Ret(c);
    }
    c.eax = R32(0x8D5A70u);
    c.edx = R32(0x98540Cu);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));
    c.eax = c.eax + 0x269EC3u;
    W32(0x8D5A70u, c.eax);
    c.eax = c.eax >> 17u;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x3E8u));
    c.eax = uint32_t(int32_t(c.eax) >> 15u);
    Push(c, c.edi);
    c.eax = c.eax + c.edx;
    c.edi = c.ecx;
    W32(c.ecx + 0x1318u, c.eax);
    CallAt(c, 0x0021F790, 0x002207E7);
    c.eax = 0u;
    c.edi = Pop(c);
    return Ret(c);
}

// multi_trigger (00249A40): (activator in EAX, trigger in ESI): fires a multiple trigger: stores the activator
// (+0x378); unless waiting or blocked (+0x32c 0x1c, +0x328 set) schedules the next think: after wait (+0x384) +
// random spread (+0x388) ...
void multi_trigger(X86Context& c) {
    W32(c.esi + 0x378u, c.eax);
    if (R32(c.esi + 0x32Cu) == 0x1Cu) goto loc_00249ADC;
    c.eax = R32(c.esi + 0x328u);
    if (c.eax != 0) goto loc_00249ADC;
    LoadSS(c, 0, R32(c.esi + 0x384u));
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {
        W32(c.esi + 0x32Cu, 0x12u);
        CallAt(c, 0x001EFCC0, 0x00249A7D);
        c.edx = R32(0x98540Cu);
        c.xmm[0].f[0] = float(int32_t(c.eax));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83ECF8u);
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x388u);
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x384u);
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC74u);
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
        c.edx = c.edx - c.ecx;
        W32(c.esi + 0x328u, c.edx);
        return Ret(c);
    }
    W32(c.esi + 0x338u, 0x0u);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 1u;
    W32(c.esi + 0x328u, c.eax);
    W32(c.esi + 0x32Cu, 0xCu);
loc_00249ADC:
    return Ret(c);
}

// SP_info_player_start (0024F000): Q3's SP_info_player_start - renamed info_player_deathmatch, think 5 in 200 ms.
void SP_info_player_start(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = c.esi + 0x25Cu;
    Push(c, 0x984B70u);
    c.ecx = c.edi;
    CallAt(c, 0x0011D600, 0x0024F018);
    c.edi = R32(c.edi);
    if (c.edi != 0) {
        c.edx = c.edi + 0x6u;
        goto loc_0024F025;
    }
    c.edx = 0u;
loc_0024F025:
    CallAt(c, 0x00292FE0, 0x0024F02A);
    W32(c.esi + 0x260u, c.eax);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0xC8u;
    W32(c.esi + 0x328u, c.eax);
    W32(c.esi + 0x32Cu, 0x5u);
    CallAt(c, 0x002FB310, 0x0024F04F);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}

// SP_trigger_mount (002591E0): spawn for trigger_mount.
void SP_trigger_mount(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xCu);
    c.ebx = c.edi;
    W32(c.edi + 0x338u, 0xAu);
    CallAt(c, 0x00255150, 0x002591F7);
    ua = uint32_t(R8(c.edi + 0x2A0u)); ub = 0x1u;
    c.eax = R32(c.edi + 0x134u);
    if ((ua & ub) != 0) {
        c.eax = c.eax | 0x400000u;
        W32(c.edi + 0x134u, c.eax);
        CallAt(c, 0x002D7FE0, 0x00259216);
        c.edi = Pop(c);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.eax = c.eax | 0x1000000u;
    W32(c.edi + 0x134u, c.eax);
    CallAt(c, 0x002D7FE0, 0x00259229);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// SP_trigger_lookat (00259230): spawn for trigger_lookat.
void SP_trigger_lookat(X86Context& c) {
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.eax = c.edi;
    CallAt(c, 0x002D87A0, 0x0025923C);
    c.eax = R32(c.edi + 0x10u);
    c.eax = c.eax | 0x2u;
    W32(c.edi + 0x134u, 0x20000000u);
    W32(c.edi + 0xD4u, 0x1u);
    W32(c.edi + 0x10u, c.eax);
    CallAt(c, 0x002D7FE0, 0x0025925E);
    c.edi = Pop(c);
    return Ret(c);
}

// SP_trigger_once (002593B0): spawn for trigger_once.
void SP_trigger_once(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB34u));
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xCu);
    c.eax = 0x9u;
    c.ebx = c.edi;
    W32(c.edi + 0x384u, c.xmm[0].u[0]);
    W32(c.edi + 0x338u, c.eax);
    W32(c.edi + 0x33Cu, c.eax);
    CallAt(c, 0x00255150, 0x002593DE);
    c.eax = c.edi;
    CallAt(c, 0x002482F0, 0x002593E5);
    CallAt(c, 0x002D7FE0, 0x002593EA);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// SP_trigger_friendlychain (002594E0): spawn for trigger_friendlychain.
void SP_trigger_friendlychain(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0xCu);
    c.eax = R32(c.edi + 0x26Cu);
    ua = c.eax;
    W32(c.edi + 0x338u, 0x5u);
    if (ua == 0) goto loc_00259508;
    if (c.eax == 0) goto loc_00259508;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_00259508;
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00259515;
loc_00259508:
    Push(c, 0x839CC0u);
    CallAt(c, 0x00248AF0, 0x00259512);
    c.esp = c.esp + 0x4u;
loc_00259515:
    c.ebx = c.edi;
    CallAt(c, 0x00255150, 0x0025951C);
    c.eax = c.edi;
    CallAt(c, 0x002482F0, 0x00259523);
    CallAt(c, 0x002D7FE0, 0x00259528);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_CanUseTurret (0026C4D0): (actor in ECX, turret in EDI): whether the actor can use the turret.
void Actor_CanUseTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x136Cu);
    if (c.eax == 0) goto loc_0026C513;
    c.edx = R32(c.eax + 0x1A0u);
    c.eax = c.edx;
    Push(c, c.esi);
    c.eax = c.eax & 0xFFFu;
    c.esi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0026C508;
    Push(c, c.ebx);
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);
    c.edx = c.edx >> 12u;
    ua = c.edx; ub = c.ebx;
    c.ebx = Pop(c);
    if (ua != ub) goto loc_0026C508;
    c.esi = R32(c.eax * 8 + 0x97A968u);
loc_0026C508:
    ua = c.esi; ub = R32(c.ecx);
    c.esi = Pop(c);
    if (ua != ub) goto loc_0026C513;
    c.eax = 0x1u;
    return Ret(c);
loc_0026C513:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x297u)));
    if ((c.eax & 0xFF) != 0) {
        c.eax = 0u;
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x24Cu);
    if ((uint32_t(R8(c.eax + 0x2u)) & 0x2u) != 0) {
        Push(c, c.ecx);
        Push(c, c.edi);
        CallAt(c, 0x00262E00, 0x0026C533);
        c.esp = c.esp + 0x8u;
        return Ret(c);
    }
    Push(c, c.edi);
    CallAt(c, 0x00267A50, 0x0026C53D);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00202A70) { decomp::SP_info_grenade_hint(ctx); }
DECOMP_FUNC(002048C0) { decomp::Sentient_TakeNodeClaim(ctx); }
DECOMP_FUNC(00204F80) { decomp::Actor_Grenade_CoverAttack(ctx); }
DECOMP_FUNC(00207C00) { decomp::Sentient_GetLaggedEyeOrigin(ctx); }
DECOMP_FUNC(002091E0) { decomp::Actor_Grenade_Grab(ctx); }
DECOMP_FUNC(0020C820) { decomp::Path_Route(ctx); }
DECOMP_FUNC(0020EAF0) { decomp::Actor_CanShootEnemy(ctx); }
DECOMP_FUNC(0020F7A0) { decomp::Actor_Grenade_Finish(ctx); }
DECOMP_FUNC(00212060) { decomp::Actor_UpdateVisibilityIfNeeded(ctx); }
DECOMP_FUNC(00212190) { decomp::Actor_UpdateVisibilityIfStale(ctx); }
DECOMP_FUNC(00212990) { decomp::Actor_Death_Start(ctx); }
DECOMP_FUNC(00218850) { decomp::Actor_Pain_Finish(ctx); }
DECOMP_FUNC(00218E50) { decomp::Path_RouteNearPoint(ctx); }
DECOMP_FUNC(00219100) { decomp::Path_RouteAwayFromGrenade(ctx); }
DECOMP_FUNC(002198A0) { decomp::Actor_AnimMove(ctx); }
DECOMP_FUNC(002207A0) { decomp::Actor_Grenade_Start(ctx); }
DECOMP_FUNC(00249A40) { decomp::multi_trigger(ctx); }
DECOMP_FUNC(0024F000) { decomp::SP_info_player_start(ctx); }
DECOMP_FUNC(002591E0) { decomp::SP_trigger_mount(ctx); }
DECOMP_FUNC(00259230) { decomp::SP_trigger_lookat(ctx); }
DECOMP_FUNC(002593B0) { decomp::SP_trigger_once(ctx); }
DECOMP_FUNC(002594E0) { decomp::SP_trigger_friendlychain(ctx); }
DECOMP_FUNC(0026C4D0) { decomp::Actor_CanUseTurret(ctx); }

// ---- from ai_live_small4.cpp ----
// Small actor, path, sentient and Live/voice helpers in 0x200000-0x224FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/ai_live_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// AnimRef_Init (002028A0): the anim reference at EDI for a name (stack argument) plus ".anim": its zone string looked
// up, then its "ANIM" FX trigger entry; marked missing (+0x10) when there is none, else registered with 0x200450;
// returns EDI (ret 4) (in: EDI, ECX)
void AnimRef_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x108u;
    c.eax = R32(c.esp + 0x10Cu);
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, 0x988C58u);
    c.ebx = 0u;
    Push(c, 0xFEu);
    c.edx = c.esp + 0x10u;
    W32(c.edi + 0x8u, c.eax);
    Push(c, c.edx);
    c.eax = c.esp + 0x1Cu;
    Push(c, c.eax);
    W32(c.edi, c.ebx);
    W32(c.edi + 0x4u, c.ebx);
    W32(c.edi + 0xCu, c.ebx);
    W8(c.edi + 0x10u, uint8_t((c.ebx & 0xFF)));
    W32(c.edi + 0x14u, c.ebx);
    W32(c.edi + 0x18u, c.ecx);
    W32(c.edi + 0x1Cu, 0xFFFFFFFFu);
    CallAt(c, 0x000442E0, 0x002028E5);
    c.eax = R32(c.esp + 0x18u);
    Push(c, 0x83CE94u);
    c.ecx = (c.eax & 0xFFFF);
    Push(c, 0xFEu);
    c.edx = c.esp + 0x20u;
    W16(c.esp + 0x126u, uint16_t((c.eax & 0xFFFF)));
    Push(c, c.edx);
    c.eax = c.esp + 0x2Cu;
    Push(c, c.eax);
    W32(c.esp + 0x28u, c.ecx);
    CallAt(c, 0x00044330, 0x00202911);
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x28u)));
    c.esp = c.esp + 0x20u;
    Push(c, c.ebx);
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));
    c.edx = R32(c.esp + 0x10u);
    Push(c, c.edx);
    c.edx = R32(0x95F5A8u);
    W16(c.esp + 0x116u, uint16_t((c.ecx & 0xFFFF)));
    c.eax = c.esp + 0x18u;
    Push(c, c.eax);
    c.eax = R32(0x95F638u);
    c.ecx = c.esp + 0x18u;
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edx = R32(c.eax + 0x34u);
    CallAt(c, 0x0002BF80, 0x00202949);
    c.esi = R32(c.esp + 0xCu);
    if (c.esi != c.ebx) {
        Push(c, 0x83846Cu);
        CallAt(c, 0x00023640, 0x0020295B);
        W32(c.edi + 0x14u, c.eax);
    }
    c.eax = R32(c.edi + 0x14u);
    c.esi = Pop(c);
    ua = c.eax; ub = c.ebx;
    c.ebx = Pop(c);
    if (ua == ub) {
        W8(c.edi + 0x10u, uint8_t(0x1u));
        c.eax = c.edi;
        c.esp = c.esp + 0x108u;
        return Ret(c, 0x4);
    }
    Push(c, c.edi);
    CallAt(c, 0x00200450, 0x0020297C);
    c.eax = c.edi;
    c.esp = c.esp + 0x108u;
    return Ret(c, 0x4);
}

// Path_GetNegotiationNodeInfo (00204E10): a negotiation node's script name hashed (no case) and inserted in the name
// map (in: EAX)
void Path_GetNegotiationNodeInfo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x386u)))));
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x1Cu));
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    c.eax = c.ecx + c.eax * 1 + 0x18u;
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    ua = (c.eax & 0xFFFF);
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua != 0) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_00204E37;
    }
    c.esi = 0u;
    goto loc_00204E65;
loc_00204E37:
    c.edx = 0u;
    SetLow16(c.edx, (c.eax & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.edx = c.edx - 1u;
    c.ecx = (c.edx & 0xFFFF);
    c.edx = R32(0x95F4F4u);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) {
        c.esi = 0u;
        goto loc_00204E65;
    }
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    c.esi = c.eax;
loc_00204E65:
    c.eax = R32(c.esi + 0x40u);
    W32(c.ebp + 0x8u, c.eax);
    W32(c.ebp + 0xCu, 0x0u);
    c.eax = R32(c.esi + 0x3Cu);
    if (c.eax == 0) goto loc_00204EA9;
    c.edi = c.eax + 0x6u;
    if (c.edi == 0) goto loc_00204EA9;
    Push(c, c.ebx);
    Push(c, c.edi);
    CallAt(c, 0x002F5470, 0x00204E87);
    c.ebx = c.eax;
    Push(c, c.edi);
    Push(c, c.ebx);
    CallAt(c, 0x00300B30, 0x00204E90);
    c.edx = R32(c.esp + 0x24u);
    c.esp = c.esp + 0xCu;
    c.eax = c.ebx;
    c.ebx = Pop(c);
    W16(c.ebp + 0x4u, uint16_t((c.eax & 0xFFFF)));
    c.ecx = R32(c.esi + 0x50u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.edx, c.ecx);
    c.ebp = Pop(c);
    return Ret(c, 0x8);
loc_00204EA9:
    c.edx = R32(c.esp + 0x14u);
    c.eax = 0u;
    W16(c.ebp + 0x4u, uint16_t((c.eax & 0xFFFF)));
    c.ecx = R32(c.esi + 0x50u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.edx, c.ecx);
    c.ebp = Pop(c);
    return Ret(c, 0x8);
}

// Actor_ReleaseTurret (00205C00): the actor leaves its turret: script notifies, the turret entity unlinked and linked
// back at its tag offset
void Actor_ReleaseTurret(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x136Cu);
    W8(c.edi + 0x297u, uint8_t(0x0u));
    W32(c.edi + 0x1A0u, 0x0u);
    c.eax = R32(0x97A864u);
    Push(c, c.eax);
    c.esi = c.edi;
    CallAt(c, 0x002B75C0, 0x00205C2B);
    c.ecx = R32(0x97A864u);
    c.esi = R32(c.ebp);
    Push(c, c.ecx);
    CallAt(c, 0x002B75C0, 0x00205C3A);
    c.ebp = R32(c.ebp);
    c.eax = R32(c.ebp + 0x3CCu);
    if (c.eax == 0) goto loc_00205CA0;
    if (R32(c.eax) != c.edi) goto loc_00205CA0;
    c.esi = R32(c.edi + 0x3CCu);
    if (c.esi == 0) {
        c.eax = c.ebp;
        CallAt(c, 0x002B7900, 0x00205C5C);
        c.edi = R32(c.edi + 0x24Cu);
        W8(c.edi + 0x3u, uint8_t(uint32_t(R8(c.edi + 0x3u)) & 0xFDu));
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.esi + 0x8u);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x002F6320, 0x00205C77);
        c.esp = c.esp + 0x4u;
        goto loc_00205C81;
    }
    c.eax = 0x82DFEBu;
loc_00205C81:
    c.esi = R32(c.esi);
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.ebp);
    c.eax = c.esi;
    CallAt(c, 0x002DF740, 0x00205C8E);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_00205CA0;
    Push(c, 0x0u);
    Push(c, c.ebp);
    CallAt(c, 0x002E3F10, 0x00205C9D);
    c.esp = c.esp + 0x8u;
loc_00205CA0:
    c.edi = R32(c.edi + 0x24Cu);
    W8(c.edi + 0x3u, uint8_t(uint32_t(R8(c.edi + 0x3u)) & 0xFDu));
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}

// Actor_Turret_Pain (00205F40): pain while on a turret: the actor leaves it when it is using one (in: EDX, ECX)
void Actor_Turret_Pain(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x14u;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.ebp = c.edx;
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x244u);
    ua = c.edi;
    c.esi = c.ecx;
    if (ua == 0) goto loc_00205FC5;
    Push(c, c.ebx);
    c.ebx = R32(c.esi + 0x4u);
    if (R32(c.ebx + 0x30u) == 0x1u) goto loc_00205FC4;
    CallAt(c, 0x001FE0C0, 0x00205F63);
    if (c.eax == 0) goto loc_00205FC4;
    c.ecx = R32(c.edi + 0x4u);
    c.eax = 0u;
    W32(c.esp + 0x10u, c.eax);
    W32(c.esp + 0x1Cu, c.eax);
    W32(c.esp + 0x20u, c.eax);
    c.eax = R32(c.ebx + 0x4u);
    W32(c.esp + 0x14u, 0x2u);
    W32(c.esp + 0x18u, 0x1u);
    if (c.ecx != R32(c.esp + c.eax * 4 + 0x10u)) goto loc_00205FC4;
    c.edx = R32(c.esi + 0x136Cu);
    c.ecx = R32(c.edx + 0x24Cu);
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x2u)));
    if (((c.eax & 0xFF) & 0x10u) != 0) {
        CallAt(c, 0x00205EF0, 0x00205FAA);
        c.ebx = Pop(c);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x14u;
        return Ret(c, 0x14);
    }
    c.eax = c.eax | 0x10u;
    W16(c.ecx + 0x2u, uint16_t((c.eax & 0xFFFF)));
    c.eax = R32(c.ebp + 0x244u);
    W32(c.ecx + 0x4Cu, c.eax);
loc_00205FC4:
    c.ebx = Pop(c);
loc_00205FC5:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c, 0x14);
}

// Actor_GetMuzzleInfo (00206080): the actor's weapon muzzle tag ("tag_flash") looked up in its DObj and its world
// matrix read (in: EDI)
void Actor_GetMuzzleInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x1CCu);
    c.ecx = R32(0x98540Cu);
    c.esp = c.esp - 0x40u;
    ua = c.eax; ub = c.ecx;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x4Cu);
    if (ua != ub) {
        if ((uint32_t(R8(0x98EBACu)) & 0x1u) == 0) {
            c.eax = R32(0x98EBACu);
            c.eax = c.eax | 0x1u;
            c.edx = 0x8389C0u;
            W32(0x98EBACu, c.eax);
            CallAt(c, 0x00292FE0, 0x002060BD);
            W32(0x98EBA8u, c.eax);
        }
        c.ebx = R32(c.edi);
        c.eax = R32(c.ebx + 0x22Cu);
        if (c.eax == 0) goto loc_002061A0;
        Push(c, c.esi);
        c.esi = R32(0x98EBA8u);
        CallAt(c, 0x0023AEA0, 0x002060DE);
        ua = c.eax;
        c.esi = Pop(c);
        if (int32_t(ua) < 0) goto loc_002061A0;
        c.ecx = c.esp + 0x8u;
        Push(c, c.ecx);
        Push(c, c.eax);
        Push(c, c.ebx);
        CallAt(c, 0x002E3780, 0x002060F3);
        c.edx = R32(0x98540Cu);
        LoadSS(c, 0, R32(c.esp + 0x44u));
        W32(c.edi + 0x1D0u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x48u));
        W32(c.edi + 0x1D4u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x4Cu));
        W32(c.edi + 0x1D8u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x14u));
        W32(c.edi + 0x1DCu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x18u));
        W32(c.edi + 0x1E0u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x1Cu));
        c.esp = c.esp + 0xCu;
        W32(c.edi + 0x1CCu, c.edx);
        W32(c.edi + 0x1E4u, c.xmm[0].u[0]);
    }
    c.eax = R32(c.edi + 0x1D0u);
    W32(c.ebp, c.eax);
    c.ecx = R32(c.edi + 0x1D4u);
    c.eax = R32(c.esp + 0x50u);
    ua = c.eax;
    W32(c.ebp + 0x4u, c.ecx);
    c.edx = R32(c.edi + 0x1D8u);
    W32(c.ebp + 0x8u, c.edx);
    if (ua != 0) {
        c.ecx = R32(c.edi + 0x1DCu);
        W32(c.eax, c.ecx);
        c.edx = R32(c.edi + 0x1E0u);
        W32(c.eax + 0x4u, c.edx);
        c.ecx = R32(c.edi + 0x1E4u);
        W32(c.eax + 0x8u, c.ecx);
    }
    c.ebp = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x40u;
    return Ret(c, 0x8);
loc_002061A0:
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x40u;
    return Ret(c, 0x8);
}

// Actor_RefreshEyeOrigin (002061B0): the actor's eye tag world position and its 2D look direction, refreshed once a
// frame (in: EDI)
void Actor_RefreshEyeOrigin(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x98540Cu);
    c.ecx = R32(c.edi + 0x1B0u);
    c.esp = c.esp - 0x40u;
    if (c.ecx == c.eax) goto loc_002062F9;
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    W32(c.edi + 0x1B0u, c.eax);
    c.eax = R32(c.ebx + 0x22Cu);
    ua = c.eax;
    c.ecx = 0x1u;
    if (ua == 0) goto loc_002061EA;
    if ((uint32_t(R8(c.eax + 0x9Cu)) & (c.ecx & 0xFF)) != 0) goto loc_002061EA;
    SetLow8(c.eax, (c.ecx & 0xFF));
    goto loc_002061EC;
loc_002061EA:
    SetLow8(c.eax, 0u);
loc_002061EC:
    Push(c, c.esi);
    c.esi = (c.eax & 0xFF);
    if ((uint32_t(R8(0x98EBB4u)) & (c.ecx & 0xFF)) == 0) {
        c.eax = R32(0x98EBB4u);
        c.eax = c.eax | c.ecx;
        c.edx = 0x83D3E8u;
        W32(0x98EBB4u, c.eax);
        CallAt(c, 0x00292FE0, 0x0020620E);
        W32(0x98EBB0u, c.eax);
    }
    if (c.esi == 0) goto loc_002062A1;
    c.eax = R32(c.ebx + 0x22Cu);
    if (c.eax == 0) goto loc_002062A1;
    c.esi = R32(0x98EBB0u);
    CallAt(c, 0x0023AEA0, 0x00206230);
    if (int32_t(c.eax) < 0) goto loc_002062A1;
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.ebx);
    CallAt(c, 0x002E3780, 0x00206240);
    LoadSS(c, 0, R32(c.esp + 0x44u));
    W32(c.edi + 0x1B4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x48u));
    W32(c.edi + 0x1B8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4Cu));
    W32(c.edi + 0x1BCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    c.esi = c.edi + 0x1C0u;
    W32(c.esi, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x28u));
    c.esp = c.esp + 0xCu;
    W32(c.edi + 0x1C4u, c.xmm[0].u[0]);
    CallAt(c, 0x00297700, 0x00206290);
    c.xmm[0] = X86Xmm{};
    c.esi = Pop(c);
    W32(c.edi + 0x1C8u, c.xmm[0].u[0]);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x40u;
    return Ret(c);
loc_002062A1:
    c.eax = R32(c.edi);
    c.edx = R32(c.eax + 0x140u);
    W32(c.edi + 0x1B4u, c.edx);
    c.ecx = R32(c.eax + 0x144u);
    c.edx = R32(c.edi + 0x108u);
    W32(c.edi + 0x1B8u, c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x148u));
    c.eax = R32(c.edi + 0x10Cu);
    c.ecx = R32(c.edi + 0x110u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x830C1Cu);
    c.esi = Pop(c);
    W32(c.edi + 0x1BCu, c.xmm[0].u[0]);
    W32(c.edi + 0x1C0u, c.edx);
    W32(c.edi + 0x1C4u, c.eax);
    W32(c.edi + 0x1C8u, c.ecx);
    c.ebx = Pop(c);
loc_002062F9:
    c.esp = c.esp + 0x40u;
    return Ret(c);
}

// Sentient_EyeOrigin (002066E0): a sentient's eye position: the actor's refreshed eye tag, or the player's view
// origin plus lean (in: ECX, EAX)
void Sentient_EyeOrigin(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    c.esi = c.ecx;
    c.ecx = R32(c.eax);
    c.edx = R32(c.ecx + 0x22Cu);
    ua = c.edx;
    Push(c, c.edi);
    if (ua == 0) goto loc_002066FD;
    if ((uint32_t(R8(c.edx + 0x9Cu)) & 0x1u) != 0) goto loc_002066FD;
    SetLow8(c.edx, 0x1u);
    goto loc_002066FF;
loc_002066FD:
    SetLow8(c.edx, 0u);
loc_002066FF:
    c.edi = R32(c.ecx + 0x240u);
    if (c.edi == 0) goto loc_0020672F;
    if ((c.edx & 0xFF) == 0) goto loc_0020672F;
    CallAt(c, 0x002061B0, 0x00206712);
    c.eax = R32(c.edi + 0x1B4u);
    W32(c.esi, c.eax);
    c.ecx = R32(c.edi + 0x1B8u);
    W32(c.esi + 0x4u, c.ecx);
    c.edx = R32(c.edi + 0x1BCu);
    c.edi = Pop(c);
    W32(c.esi + 0x8u, c.edx);
    c.esi = Pop(c);
    return Ret(c);
loc_0020672F:
    c.ecx = R32(c.ecx + 0x140u);
    W32(c.esi, c.ecx);
    c.edx = R32(c.eax);
    c.ecx = R32(c.edx + 0x144u);
    W32(c.esi + 0x4u, c.ecx);
    c.edx = R32(c.eax);
    LoadSS(c, 0, R32(c.edx + 0x148u));
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    c.ecx = R32(c.eax);
    c.ecx = R32(c.ecx + 0x23Cu);
    if (c.ecx != 0) {
        LoadSS(c, 1, R32(c.ecx + 0xACu));
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
        W32(c.esi + 0x8u, c.xmm[1].u[0]);
        c.eax = R32(c.eax);
        c.eax = R32(c.eax + 0x23Cu);
        c.edx = R32(c.eax + 0xA0u);
        LoadSS(c, 1, R32(c.eax + 0x4Cu));
        Push(c, 0x41A00000u);
        Push(c, 0x41800000u);
        Push(c, c.edx);
        CallAt(c, 0x002D9CC0, 0x00206791);
        c.esp = c.esp + 0xCu;
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x830C1Cu);
    c.edi = Pop(c);
    W32(c.esi + 0x8u, c.xmm[0].u[0]);
    c.esi = Pop(c);
    return Ret(c);
}

// Actor_GetWeaponFireOrigin (002076E0): where the actor's shots start: the muzzle, or the eye when the muzzle is not
// known (in: EAX, ESI)
void Actor_GetWeaponFireOrigin(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x108u);
    W32(c.esi, c.eax);
    c.ecx = R32(c.edi + 0x10Cu);
    W32(c.esi + 0x4u, c.ecx);
    c.edx = R32(c.edi + 0x110u);
    W32(c.esi + 0x8u, c.edx);
    c.eax = R32(c.edi + 0x114u);
    W32(c.esi + 0xCu, c.eax);
    c.ecx = R32(c.edi + 0x118u);
    W32(c.esi + 0x10u, c.ecx);
    c.edx = R32(c.edi + 0x11Cu);
    W32(c.esi + 0x14u, c.edx);
    c.eax = R32(c.edi + 0x120u);
    W32(c.esi + 0x18u, c.eax);
    c.ecx = R32(c.edi + 0x124u);
    c.ebp = c.esi + 0x30u;
    W32(c.esi + 0x1Cu, c.ecx);
    c.edx = R32(c.edi + 0x128u);
    Push(c, c.ebp);
    c.ebx = c.esi + 0x24u;
    Push(c, c.ebx);
    W32(c.esi + 0x20u, c.edx);
    CallAt(c, 0x00206080, 0x00207742);
    if (c.eax == 0) {
        CallAt(c, 0x002061B0, 0x0020774B);
        c.eax = R32(c.edi + 0x1B4u);
        W32(c.ebx, c.eax);
        c.ecx = R32(c.edi + 0x1B8u);
        W32(c.ebx + 0x4u, c.ecx);
        c.edx = R32(c.edi + 0x1BCu);
        W32(c.ebx + 0x8u, c.edx);
        c.eax = R32(c.esi);
        c.ecx = R32(c.esi + 0x4u);
        c.edx = R32(c.esi + 0x8u);
        W32(c.ebp, c.eax);
        W32(c.esi + 0x34u, c.ecx);
        W32(c.esi + 0x38u, c.edx);
    }
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_Grenade_AttachToTag (00209070): the grenade the actor holds attached to its hand tag, placed at the tag's
// world matrix (in: EDI)
void Actor_Grenade_AttachToTag(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x1310u);
    c.ecx = uint32_t(R8(c.eax + 0x3u));
    c.edx = R32(0x95F4D8u);
    c.eax = R32(c.edx + c.ecx * 4);
    c.ecx = R32(c.eax + 0x57Cu);
    c.edx = R32(c.edi);
    c.esp = c.esp - 0x40u;
    Push(c, 0x831E14u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x002E9230, 0x0020909A);
    SetLow8(c.ecx, uint32_t(R8(0x98EEE4u)));
    c.eax = 0x1u;
    c.esp = c.esp + 0xCu;
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {
        c.ecx = R32(0x98EEE4u);
        c.ecx = c.ecx | c.eax;
        c.edx = 0x831E14u;
        W32(0x98EEE4u, c.ecx);
        CallAt(c, 0x00292FE0, 0x002090C4);
        W32(0x98EEE0u, c.eax);
    }
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    c.eax = R32(c.ebx + 0x22Cu);
    if (c.eax == 0) goto loc_002090F6;
    Push(c, c.esi);
    c.esi = R32(0x98EEE0u);
    CallAt(c, 0x0023AEA0, 0x002090E2);
    ua = c.eax;
    c.esi = Pop(c);
    if (int32_t(ua) < 0) goto loc_002090F6;
    c.ecx = c.esp + 0x4u;
    Push(c, c.ecx);
    Push(c, c.eax);
    Push(c, c.ebx);
    CallAt(c, 0x002E3780, 0x002090F3);
    c.esp = c.esp + 0xCu;
loc_002090F6:
    c.edx = R32(c.edi + 0x1310u);
    LoadSS(c, 0, R32(c.esp + 0x34u));
    W32(c.edx + 0x140u, c.xmm[0].u[0]);
    c.eax = R32(c.edi + 0x1310u);
    LoadSS(c, 1, R32(c.esp + 0x38u));
    LoadSS(c, 2, R32(c.esp + 0x3Cu));
    W32(c.eax + 0x144u, c.xmm[1].u[0]);
    c.ecx = R32(c.edi + 0x1310u);
    W32(c.ecx + 0x148u, c.xmm[2].u[0]);
    c.edx = R32(c.edi + 0x1310u);
    W32(c.edx + 0x20u, c.xmm[0].u[0]);
    c.eax = R32(c.edi + 0x1310u);
    c.xmm[0] = X86Xmm{};
    W32(c.eax + 0x24u, c.xmm[1].u[0]);
    c.ecx = R32(c.edi + 0x1310u);
    W32(c.ecx + 0x28u, c.xmm[2].u[0]);
    c.edx = R32(c.edi + 0x1310u);
    W32(c.edx + 0x34u, c.xmm[0].u[0]);
    c.eax = R32(c.edi + 0x1310u);
    W32(c.eax + 0x30u, c.xmm[0].u[0]);
    c.ecx = R32(c.edi + 0x1310u);
    W32(c.ecx + 0x2Cu, c.xmm[0].u[0]);
    c.edx = R32(c.edi + 0x1310u);
    c.eax = R32(0x98540Cu);
    W32(c.edx + 0x18u, c.eax);
    c.ecx = R32(c.edi + 0x1310u);
    W32(c.ecx + 0x14u, 0x5u);
    c.eax = R32(c.edi + 0x1310u);
    W32(c.eax + 0xD4u, R32(c.eax + 0xD4u) & 0xFFFFFFFEu);
    c.edx = R32(c.edi + 0x1310u);
    W32(c.edx + 0x378u, 0x0u);
    c.eax = R32(c.edi + 0x1310u);
    W32(c.eax + 0x2C8u, c.xmm[0].u[0]);
    c.ecx = R32(c.edi + 0x1310u);
    W32(c.ecx + 0x2C4u, c.xmm[0].u[0]);
    c.edx = R32(c.edi + 0x1310u);
    W32(c.edx + 0x2C0u, c.xmm[0].u[0]);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x40u;
    return Ret(c);
}

// Path_RouteBetween (0020C8B0): a path between two points: the nearest path node to each, then the A* search between
// them (in: EBX)
void Path_RouteBetween(X86Context& c) {
    c.esp = c.esp - 0x204u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x214u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x20u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    c.esi = c.ebx;
    CallAt(c, 0x002EA820, 0x0020C8E6);
    c.edi = c.eax;
    c.esp = c.esp + 0x18u;
    if (c.edi != 0) {
        c.edx = c.esp + 0xCu;
        Push(c, c.edx);
        Push(c, 0x0u);
        Push(c, 0x0u);
        Push(c, 0x0u);
        c.eax = c.esp + 0x20u;
        Push(c, 0x43400000u);
        Push(c, c.eax);
        c.eax = 0xFFFFFFFEu;
        c.ecx = 0x40u;
        c.esi = c.ebp;
        CallAt(c, 0x002EA820, 0x0020C915);
        c.esp = c.esp + 0x18u;
        if (c.eax != 0) goto loc_0020C92A;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x10);
loc_0020C92A:
    c.edx = R32(c.esp + 0x220u);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x218u);
    Push(c, c.edx);
    Push(c, 0x1u);
    Push(c, c.ebx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x22Cu);
    Push(c, c.ebp);
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.esp + 0x2Cu, c.edi);
    CallAt(c, 0x001FDA90, 0x0020C955);
    c.esp = c.esp + 0x20u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x10);
}

// Sentient_SetGoalEntity (00210C00): the goal entity set: path trimmed, goal node cleared, the goal taken from the
// entity
void Sentient_SetGoalEntity(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    if (c.ebx == R32(c.ebp + 0x8u)) goto loc_00210CD3;
    c.eax = R32(c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x240u);
    if (c.edi != 0) {
        c.ebx = R32(c.edi);
        c.esi = c.edi + 0x3C0u;
        c.ebx = c.ebx + 0x140u;
        CallAt(c, 0x001FEE70, 0x00210C35);
        c.ebx = R32(c.esp + 0x18u);
        c.eax = 0u;
        W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));
        W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));
        W32(c.edi + 0x7C4u, c.eax);
    }
    c.ecx = R32(c.ebp);
    c.esi = R32(c.ecx + 0x240u);
    if (c.esi == 0) goto loc_00210CB4;
    c.ecx = c.esi + 0x834u;
    W32(c.ecx, 0x0u);
    c.eax = R32(c.ebx + 0x244u);
    if (c.eax == 0) goto loc_00210CB4;
    c.eax = c.eax - R32(0x985378u);
    c.edx = c.eax;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = c.eax + c.eax * 4;
    c.edx = c.edx << 4u;
    c.eax = c.edx + c.esi * 1 + 0x850u;
    c.edx = R32(c.eax);
    W32(c.ecx, c.edx);
    c.edx = R32(c.eax + 0x4u);
    W32(c.ecx + 0x4u, c.edx);
    c.edx = R32(c.eax + 0x8u);
    W32(c.ecx + 0x8u, c.edx);
    c.edx = R32(c.eax + 0xCu);
    W32(c.ecx + 0xCu, c.edx);
    c.eax = R32(c.eax + 0x10u);
    W32(c.ecx + 0x10u, c.eax);
loc_00210CB4:
    W16(c.esp + 0x18u, uint16_t(0x0u));
    c.ecx = R32(c.esp + 0x18u);
    W32(c.ebp + 0x8u, c.ebx);
    Push(c, c.ecx);
    c.ebx = c.ebp;
    CallAt(c, 0x00200A00, 0x00210CCA);
    c.eax = c.ebp;
    CallAt(c, 0x00210AC0, 0x00210CD1);
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_00210CD3:
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x8);
}

// ActorMove_Air (00211460): an actor's move in the air: step-slide moves under gravity
void ActorMove_Air(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(0x98A4E8u);
    if (c.eax == 0) goto loc_0021159C;
    LoadSS(c, 3, R32(0x98A508u));
    fa = c.xmm[3].f[0]; fb = F(0x83ED28u);
    c.eax = R32(0x95F450u);
    if (!(fa >= fb)) goto loc_0021150D;
    LoadSS(c, 1, R32(c.eax + 0x10u));
    LoadSS(c, 0, R32(c.eax + 0x14u));
    LoadSS(c, 2, R32(c.eax + 0x18u));
    c.xmm[4] = c.xmm[1];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[0] = c.xmm[2];
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    if (!(c.xmm[4].f[0] >= c.xmm[0].f[0])) goto loc_0021150D;
    LoadSS(c, 0, R32(c.eax + 0x10u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A500u);
    c.xmm[1] = X86Xmm{};
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.eax + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A504u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    W32(c.eax + 0x18u, c.xmm[1].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x10u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A508u);
    W32(c.eax + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A508u);
    Push(c, 0x1u);
    W32(c.eax + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x0020ED10, 0x00211509);
    c.esp = c.esp + 0x4u;
    return Ret(c);
loc_0021150D:
    LoadSS(c, 0, R32(c.eax + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x98A504u);
    LoadSS(c, 1, R32(c.eax + 0x18u));
    LoadSS(c, 2, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x98A500u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    c.xmm[2] = X86Xmm{};
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F1BCu);
        goto loc_00211556;
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83F1B8u);
loc_00211556:
    LoadSS(c, 2, R32(c.eax + 0x10u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    W32(c.eax + 0x10u, c.xmm[2].u[0]);
    LoadSS(c, 1, R32(0x98A504u));
    LoadSS(c, 2, R32(c.eax + 0x14u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    W32(c.eax + 0x14u, c.xmm[2].u[0]);
    LoadSS(c, 1, R32(0x98A508u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.eax + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    W32(c.eax + 0x18u, c.xmm[0].u[0]);
loc_0021159C:
    Push(c, 0x1u);
    CallAt(c, 0x0020ED10, 0x002115A3);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// Actor_NoticeGrenade (00213E00): the actor notices a grenade: a random reaction delay, the "grenade danger" notify,
// the landing spot updated, and whether it is safe from it (in: EAX, EBX)
void Actor_NoticeGrenade(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.ebx + 0x1310u);
    if (c.eax != 0) goto loc_00213EEB;
    CallAt(c, 0x001EFCC0, 0x00213E19);
    LoadSS(c, 1, R32(c.ebx + 0x130Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F258u);
    c.xmm[0].f[0] = float(int32_t(c.eax));
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_00213EEB;
    W32(c.ebx + 0x1310u, c.esi);
    c.ecx = R32(c.esi + 0x2B0u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00213E9E;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_00213E9E;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_00213E9E;
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x244u);
    if (c.edi == 0) goto loc_00213E9D;
    c.eax = R32(c.ebx + 0x4u);
    c.ecx = R32(c.eax + 0x4u);
    Push(c, c.ecx);
    CallAt(c, 0x000123D0, 0x00213E80);
    c.ecx = R32(c.edi + 0x4u);
    c.esp = c.esp + 0x4u;
    if (c.ecx != c.eax) goto loc_00213E9D;
    c.edx = R32(0x97A6F8u);
    c.edi = R32(c.ebx);
    Push(c, c.edx);
    c.eax = c.esi;
    CallAt(c, 0x0024F570, 0x00213E9A);
    c.esp = c.esp + 0x4u;
loc_00213E9D:
    c.edi = Pop(c);
loc_00213E9E:
    CallAt(c, 0x002128A0, 0x00213EA3);
    c.eax = R32(c.ebx + 0x4u);
    c.eax = R32(c.eax);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x144u));
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x148u));
    c.ecx = c.esp + 0x4u;
    c.edx = c.ebx;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    CallAt(c, 0x0020C9C0, 0x00213EDD);
    if (c.eax == 0) goto loc_00213EEB;
    W32(c.ebx + 0x1310u, 0x0u);
loc_00213EEB:
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Actor_Death_Cleanup (00214BD0): the actor's death: point event sent, grenade dropped to its tag, relinked, its
// sentient dissociated and path cleared
void Actor_Death_Cleanup(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    c.ecx = R32(c.ebp + 0x4u);
    c.edx = R32(c.ecx);
    c.ecx = R32(c.ecx + 0x4u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    Push(c, c.edi);
    c.eax = c.edx + 0x140u;
    Push(c, c.eax);
    c.eax = 0x1u;
    c.eax = c.eax << (c.ecx & 31);
    Push(c, 0x6u);
    Push(c, c.edx);
    CallAt(c, 0x00214A90, 0x00214BF9);
    c.eax = R32(c.ebp + 0x1310u);
    if (c.eax == c.edi) goto loc_00214C37;
    c.ecx = R32(c.eax + 0x378u);
    if (c.ecx != R32(c.ebp)) goto loc_00214C37;
    if ((uint32_t(R8(c.eax + 0xD4u)) & 0x1u) != 0) {
        c.edi = c.ebp;
        CallAt(c, 0x00209070, 0x00214C1E);
        c.edi = R32(c.ebp + 0x1310u);
        CallAt(c, 0x002D7FE0, 0x00214C29);
        c.edi = 0u;
    }
    c.edx = R32(c.ebp + 0x1310u);
    W32(c.edx + 0x378u, c.edi);
loc_00214C37:
    c.eax = R32(c.ebp + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x00200B50, 0x00214C40);
    c.ebx = R32(c.ebp);
    c.esp = c.esp + 0x4u;
    c.esi = c.ebp + 0x3C0u;
    c.ebx = c.ebx + 0x140u;
    CallAt(c, 0x001FEE70, 0x00214C57);
    W16(c.esi + 0x380u, uint16_t((c.edi & 0xFFFF)));
    W16(c.esi + 0x382u, uint16_t((c.edi & 0xFFFF)));
    W32(c.ebp + 0x7C4u, c.edi);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// Sentient_SetEnemy (002184F0): the sentient's enemy set: point events to the old and new enemy and to itself (in:
// EDX, ECX)
void Sentient_SetEnemy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    ua = c.ebx;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.edx;
    c.esi = c.ecx;
    if (ua == 0) goto loc_00218532;
    c.eax = R32(c.esi + 0x40u);
    if (c.eax == 0) goto loc_00218532;
    if (int32_t(R32(0x98540Cu)) < int32_t(c.eax)) goto loc_00218532;
    c.edx = R32(c.esi);
    c.ecx = R32(c.esi + 0x4u);
    Push(c, 0x0u);
    c.eax = c.edx + 0x140u;
    Push(c, c.eax);
    c.eax = 0x1u;
    c.eax = c.eax << (c.ecx & 31);
    Push(c, 0x4u);
    Push(c, c.edx);
    CallAt(c, 0x00214A90, 0x0021852B);
    W32(c.esi + 0x40u, 0x0u);
loc_00218532:
    c.eax = R32(c.esi + 0x3Cu);
    if (c.eax == c.edi) goto loc_002185AE;
    if (c.ebx == 0) goto loc_00218558;
    c.ecx = R32(c.esi + 0x40u);
    if (c.ecx == 0) goto loc_00218558;
    if (c.eax == 0) goto loc_00218558;
    Push(c, 0x4u);
    c.ecx = c.esi;
    CallAt(c, 0x00214BA0, 0x00218551);
    W32(c.esi + 0x40u, 0x0u);
loc_00218558:
    c.eax = R32(c.esi + 0x3Cu);
    if (c.eax != 0) {
        W16(c.eax + 0x44u, uint16_t(uint32_t(R16(c.eax + 0x44u)) - 1u));
    }
    if (c.edi != 0) {
        W16(c.edi + 0x44u, uint16_t(uint32_t(R16(c.edi + 0x44u)) + 1u));
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 0x3E8u;
        W32(c.esi + 0x40u, c.ecx);
        goto loc_00218583;
    }
    W32(c.esi + 0x40u, 0x0u);
loc_00218583:
    ua = R32(c.esi + 0x4u); ub = 0x2u;
    W32(c.esi + 0x3Cu, c.edi);
    if (ua != ub) goto loc_002185AE;
    c.edx = R32(c.esi);
    c.eax = R32(c.edx + 0x240u);
    if (c.eax == 0) goto loc_002185AE;
    c.ecx = R32(0x98540Cu);
    c.edx = R32(c.eax + 0x34u);
    c.ecx = c.ecx + 0x1F4u;
    if (int32_t(c.edx) >= int32_t(c.ecx)) goto loc_002185AE;
    W32(c.eax + 0x34u, c.ecx);
loc_002185AE:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// Path_RouteFromNodeSearch (00218A40): (EAX origin, ECX path): nearest path node to the origin, a check of it
// (0x2BE70), then the node search 0x216390 from it; 0 when there is no node (ret 0x28) (in: EAX, ECX)
void Path_RouteFromNodeSearch(X86Context& c) {
    c.esp = c.esp - 0x224u;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x24Cu);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x24Cu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = c.esp + 0x30u;
    Push(c, c.eax);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.esi = c.ecx;
    Push(c, c.edi);
    c.ecx = c.esp + 0x44u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218A7D);
    c.esp = c.esp + 0x18u;
    if (c.eax != 0) {
        W32(c.esp + 0x10u, c.eax);
        c.eax = R32(c.esp + 0x248u);
        LoadSS(c, 0, R32(c.eax));
        W32(c.esp + 0x14u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.eax + 0x4u));
        W32(c.esp + 0x18u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x24Cu));
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x250u));
        W32(c.esp + 0x28u, c.edi);
        c.edi = R32(c.esp + 0x240u);
        c.eax = c.esp + 0x10u;
        W32(c.esp + 0x20u, c.xmm[0].u[0]);
        W32(c.esp + 0x24u, c.ebx);
        W32(c.esp + 0x2Cu, c.ebp);
        CallAt(c, 0x0002BE70, 0x00218ADE);
        if ((c.eax & 0xFF) == 0) goto loc_00218AF1;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x224u;
    return Ret(c, 0x28);
loc_00218AF1:
    c.eax = R32(c.esp + 0x25Cu);
    c.ecx = R32(c.esp + 0x244u);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x240u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x240u);
    Push(c, 0x1u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00216390, 0x00218B1F);
    c.esp = c.esp + 0x20u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x224u;
    return Ret(c, 0x28);
}

// Path_RouteNearPoint_ai_live_small4 (00218B30): (EAX path, EDI point): nearest path node to the start, then the search 0x216770
// towards the point (ret 0x1C) (in: EAX)
void Path_RouteNearPoint_ai_live_small4(X86Context& c) {
    c.esp = c.esp - 0x218u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = c.esp + 0x18u;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x2Cu;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218B5D);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.esp = c.esp + 0x218u;
        return Ret(c, 0x1C);
    }
    c.ecx = R32(c.esp + 0x228u);
    LoadSS(c, 0, R32(c.edi));
    W32(c.esp + 0x4u, c.eax);
    c.eax = R32(c.esp + 0x238u);
    c.edx = c.esp + 0x4u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x230u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x22Cu);
    Push(c, 0x1u);
    Push(c, c.esi);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x234u);
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x4u));
    Push(c, c.edx);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x248u));
    Push(c, c.eax);
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x250u));
    Push(c, c.ecx);
    W32(c.esp + 0x34u, c.xmm[0].u[0]);
    CallAt(c, 0x00216770, 0x00218BDA);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x218u;
    return Ret(c, 0x1C);
}

// Path_RouteAwayInsidePlanes (00218BF0): a path away from a point that stays inside the boundary planes (in: EAX)
void Path_RouteAwayInsidePlanes(X86Context& c) {
    c.ecx = R32(c.esp + 0x1Cu);
    c.esp = c.esp - 0x228u;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x250u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x250u);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = c.esp + 0x30u;
    Push(c, c.eax);
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.ecx);
    c.edx = c.esp + 0x44u;
    Push(c, 0x43400000u);
    Push(c, c.edx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218C2E);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x228u;
        return Ret(c, 0x28);
    }
    c.ecx = R32(c.esp + 0x250u);
    LoadSS(c, 0, R32(c.esp + 0x24Cu));
    W32(c.esp + 0x28u, c.ecx);
    c.ecx = R32(c.esp + 0x25Cu);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x244u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x240u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi));
    Push(c, 0x0u);
    Push(c, c.edx);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x4u));
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x250u);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x8u));
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x258u));
    Push(c, c.esi);
    Push(c, c.eax);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x264u));
    Push(c, c.ecx);
    W32(c.esp + 0x40u, c.xmm[0].u[0]);
    W32(c.esp + 0x44u, c.ebx);
    W32(c.esp + 0x4Cu, c.ebp);
    CallAt(c, 0x00216AE0, 0x00218CCF);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x228u;
    return Ret(c, 0x28);
}

// Path_RouteAway (00218CE0): a path away from a point (in: EAX)
void Path_RouteAway(X86Context& c) {
    c.esp = c.esp - 0x21Cu;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = c.esp + 0x1Cu;
    Push(c, c.eax);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.ecx = c.esp + 0x30u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218D0D);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.esp = c.esp + 0x21Cu;
        return Ret(c, 0x1C);
    }
    c.ecx = R32(c.esp + 0x23Cu);
    LoadSS(c, 0, R32(c.esp + 0x238u));
    c.edx = c.esp + 0x4u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x230u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x22Cu);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi));
    Push(c, 0x0u);
    Push(c, c.edx);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x4u));
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x23Cu);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x8u));
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x244u));
    Push(c, c.esi);
    Push(c, c.eax);
    W32(c.esp + 0x30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x250u));
    Push(c, c.ecx);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);
    CallAt(c, 0x00216F10, 0x00218D99);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x21Cu;
    return Ret(c, 0x1C);
}

// Path_RouteNearPointInsidePlanes (00218DB0): a path to near a point that stays inside the boundary planes (in: EAX,
// EDI, EBX)
void Path_RouteNearPointInsidePlanes(X86Context& c) {
    c.esp = c.esp - 0x214u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x22Cu);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = c.esp + 0x18u;
    Push(c, c.eax);
    Push(c, c.edi);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ecx = c.esp + 0x2Cu;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218DE2);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x214u;
        return Ret(c, 0x18);
    }
    c.ecx = R32(c.esp + 0x234u);
    LoadSS(c, 0, R32(c.esp + 0x22Cu));
    c.edx = c.esp + 0x8u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x22Cu);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x228u);
    Push(c, 0x0u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x238u);
    Push(c, c.esi);
    Push(c, c.eax);
    Push(c, c.ecx);
    W32(c.esp + 0x28u, c.xmm[0].u[0]);
    W32(c.esp + 0x2Cu, c.edi);
    W32(c.esp + 0x30u, c.ebp);
    W32(c.esp + 0x34u, c.ebx);
    CallAt(c, 0x002172E0, 0x00218E3D);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x214u;
    return Ret(c, 0x18);
}

// Path_RouteAwayFromGrenadeInsidePlanes (00218FA0): a path away from a grenade that stays inside the boundary planes
// (in: EAX, EBX, ECX)
void Path_RouteAwayFromGrenadeInsidePlanes(X86Context& c) {
    c.esp = c.esp - 0x204u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x21Cu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    Push(c, c.ebx);
    Push(c, c.edi);
    c.esi = c.ecx;
    Push(c, c.ebp);
    c.ecx = c.esp + 0x20u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00218FD5);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x204u;
        return Ret(c, 0x18);
    }
    c.edx = R32(c.esp + 0x228u);
    c.ecx = R32(c.esp + 0x220u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x21Cu);
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x224u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x234u);
    c.edx = c.ebx;
    c.ecx = c.ebp;
    CallAt(c, 0x00218EE0, 0x0021901A);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x18);
}

// Path_SearchAwayFromGrenade (00219030): the A* search away from a grenade, and the path built from the nodes it
// found (in: EAX, ESI, EDI, EBX)
void Path_SearchAwayFromGrenade(X86Context& c) {
    c.esp = c.esp - 0x1Cu;
    LoadSS(c, 0, R32(0x83EB34u));
    c.ecx = R32(c.esp + 0x20u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    W32(c.esp, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x2Cu);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi);
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    Push(c, c.ebp);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.edi);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    Push(c, c.esi);
    c.xmm[1] = c.xmm[0];
    Push(c, c.ecx);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    Push(c, c.ebx);
    W32(c.esp + 0x3Cu, 0x0u);
    W32(c.esp + 0x34u, c.xmm[2].u[0]);
    CallAt(c, 0x00217E00, 0x002190BC);
    c.esp = c.esp + 0x20u;
    if (c.eax == 0) {
        c.eax = R32(c.esp + 0x1Cu);
        if (c.eax == c.edi) {
            c.eax = 0u;
            c.ebp = Pop(c);
            c.esp = c.esp + 0x1Cu;
            return Ret(c, 0xC);
        }
        if (c.ebx != 0) goto loc_002190E4;
    }
    c.eax = 0x1u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0xC);
loc_002190E4:
    c.edx = R32(c.esp + 0x24u);
    Push(c, c.ebp);
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.edi);
    Push(c, 0x0u);
    Push(c, c.esi);
    c.ecx = c.ebx;
    CallAt(c, 0x002144F0, 0x002190F7);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0xC);
}

// Path_RouteInsidePlanes (00219230): a path between two points that stays inside the boundary planes (in: EAX, EBX,
// ECX)
void Path_RouteInsidePlanes(X86Context& c) {
    c.esp = c.esp - 0x204u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x21Cu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    Push(c, c.edi);
    Push(c, c.ebx);
    c.esi = c.ecx;
    Push(c, c.ebp);
    c.ecx = c.esp + 0x20u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x00219265);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) {
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x204u;
        return Ret(c, 0x18);
    }
    c.edx = R32(c.esp + 0x228u);
    c.ecx = R32(c.esp + 0x220u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x220u);
    Push(c, c.esi);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x224u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x224u);
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edx = c.edi;
    c.esi = c.ebx;
    c.ecx = c.ebp;
    c.edi = c.eax;
    CallAt(c, 0x00219180, 0x002192AE);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x204u;
    return Ret(c, 0x18);
}

// Actor_FindPathAwayFromGrenade (002198F0): the actor's path away from a grenade, inside its boundary planes when it
// has them (in: EDI)
void Actor_FindPathAwayFromGrenade(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.ebp = c.edi + 0x3C0u;
    c.ebx = c.ebx + 0x140u;
    c.esi = c.ebp;
    CallAt(c, 0x001FEE70, 0x0021990B);
    c.eax = R32(c.esp + 0x48u);
    c.ebx = 0u;
    ua = c.eax; ub = c.ebx;
    W16(c.ebp + 0x380u, uint16_t((c.ebx & 0xFFFF)));
    W16(c.ebp + 0x382u, uint16_t((c.ebx & 0xFFFF)));
    W32(c.edi + 0x7C4u, c.ebx);
    if (ua == ub) goto loc_0021996E;
    c.esi = c.esp + 0xCu;
    c.edx = c.esp + 0x1Cu;
    c.ecx = c.edi;
    CallAt(c, 0x001FA6E0, 0x00219938);
    if (c.eax == c.ebx) goto loc_0021996E;
    c.ecx = R32(c.esp + 0x4Cu);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x48u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x48u);
    Push(c, c.ecx);
    c.ecx = R32(c.edi);
    Push(c, c.edx);
    c.edx = R32(c.edi + 0x4u);
    c.edx = R32(c.edx + 0x4u);
    Push(c, c.edx);
    c.ebx = c.eax;
    c.ecx = c.ecx + 0x140u;
    Push(c, c.ebp);
    c.eax = c.esi;
    CallAt(c, 0x00218FA0, 0x00219965);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x10);
loc_0021996E:
    c.eax = R32(c.esp + 0x4Cu);
    c.ecx = R32(c.esp + 0x44u);
    c.edx = R32(c.esp + 0x40u);
    Push(c, c.eax);
    c.eax = R32(c.edi);
    Push(c, c.ecx);
    c.ecx = R32(c.edi + 0x4u);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    c.eax = c.eax + 0x140u;
    Push(c, c.edx);
    c.ebx = c.ebp;
    CallAt(c, 0x00219100, 0x00219992);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x10);
}

// Actor_FindPathAway (002199A0): the actor's path away from a point, inside its boundary planes when it has them (in:
// EAX)
void Actor_FindPathAway(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x3Cu);
    c.ebx = R32(c.ebp);
    Push(c, c.esi);
    c.esi = c.ebp + 0x3C0u;
    Push(c, c.edi);
    c.ebx = c.ebx + 0x140u;
    c.edi = c.eax;
    W32(c.esp + 0x44u, c.esi);
    CallAt(c, 0x001FEE70, 0x002199C5);
    c.eax = R32(c.esp + 0x50u);
    c.ebx = 0u;
    ua = c.eax; ub = c.ebx;
    W16(c.esi + 0x380u, uint16_t((c.ebx & 0xFFFF)));
    W16(c.esi + 0x382u, uint16_t((c.ebx & 0xFFFF)));
    W32(c.ebp + 0x7C4u, c.ebx);
    if (ua == ub) goto loc_00219A35;
    c.esi = c.esp + 0x10u;
    c.edx = c.esp + 0x20u;
    c.ecx = c.ebp;
    CallAt(c, 0x001FA6E0, 0x002199F2);
    if (c.eax == c.ebx) goto loc_00219A35;
    c.ecx = R32(c.ebp + 0x4u);
    Push(c, c.edi);
    Push(c, c.eax);
    c.eax = c.esi;
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x58u);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x1Cu);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x5Cu);
    Push(c, 0x45C80000u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x60u);
    Push(c, c.eax);
    c.eax = R32(c.ebp);
    c.edi = c.ecx + 0xCu;
    c.ecx = R32(c.ecx + 0x4u);
    Push(c, c.ecx);
    c.eax = c.eax + 0x140u;
    Push(c, c.edx);
    CallAt(c, 0x00218BF0, 0x00219A2B);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x10);
loc_00219A35:
    c.ecx = R32(c.ebp + 0x4u);
    c.eax = R32(c.esp + 0x4Cu);
    c.edx = R32(c.ecx + 0x1Cu);
    Push(c, c.edi);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x50u);
    Push(c, 0x45C80000u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x54u);
    Push(c, c.eax);
    c.eax = R32(c.ebp);
    c.edi = c.ecx + 0xCu;
    c.ecx = R32(c.ecx + 0x4u);
    Push(c, c.ecx);
    c.eax = c.eax + 0x140u;
    Push(c, c.edx);
    CallAt(c, 0x00218CE0, 0x00219A65);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x10);
}

// Actor_FindPathToGoal (0021A180): the actor's path to its goal position (in: EAX)
void Actor_FindPathToGoal(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) > int16_t(0x0u)) goto loc_0021A1D5;
    c.ecx = R32(c.edi + 0x39Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0021A1C8;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_0021A1C8;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_0021A1C8;
    c.ecx = R32(c.eax + 0x244u);
    if (c.ecx != 0) goto loc_0021A254;
loc_0021A1C8:
    c.eax = R32(0x98540Cu);
    if (int32_t(c.eax) < int32_t(R32(c.edi + 0x7C0u))) goto loc_0021A254;
loc_0021A1D5:
    Push(c, 0x0u);
    CallAt(c, 0x00201E90, 0x0021A1DC);
    c.eax = R32(c.edi + 0x4u);
    c.ecx = R32(c.edi);
    LoadSS(c, 2, R32(c.eax + 0x10u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x144u);
    LoadSS(c, 1, R32(c.eax + 0xCu));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x140u);
    LoadSS(c, 3, R32(c.eax + 0x14u));
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x148u);
    c.xmm[4] = c.xmm[2];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    if (!(c.xmm[4].f[0] > c.xmm[1].f[0])) {
        c.xmm[0] = c.xmm[3];
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[3].f[0];
        if (!(c.xmm[0].f[0] > F(0x83EB6Cu))) goto loc_0021A254;
    }
    c.ecx = R32(c.esp + 0x10u);
    c.edx = R32(c.esp + 0xCu);
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.ecx = R32(c.edi + 0x4u);
    Push(c, c.edx);
    Push(c, c.eax);
    c.ecx = c.ecx + 0xCu;
    Push(c, c.ecx);
    Push(c, c.edi);
    c.eax = 0u;
    CallAt(c, 0x0021A030, 0x0021A254);
loc_0021A254:
    c.edi = Pop(c);
    return Ret(c, 0xC);
}

// Actor_Grenade_FindCover (0021DB00): cover from a grenade: candidates gathered and the best one claimed (in: ECX,
// EAX)
void Actor_Grenade_FindCover(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.ebx);
    c.ebx = c.ecx;
    c.ecx = R32(c.eax);
    W32(c.ebx + 0x1350u, c.ecx);
    c.edx = R32(c.eax + 0x4u);
    W32(c.ebx + 0x1354u, c.edx);
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83F01Cu);
    c.eax = R32(c.ebx);
    W32(c.ebx + 0x1358u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    Push(c, 0x201640u);
    W32(c.ebx + 0x135Cu, c.xmm[1].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    Push(c, 0x20D030u);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x144u));
    Push(c, 0x42A00000u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x148u));
    Push(c, 0x49100000u);
    c.eax = c.esp + 0x14u;
    Push(c, c.eax);
    c.eax = 0x1FFCu;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    CallAt(c, 0x001FFE10, 0x0021DB90);
    c.ecx = R32(c.ebx);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(c.ecx + 0x140u, c.xmm[0].u[0]);
    c.edx = R32(c.ebx);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(c.edx + 0x144u, c.xmm[0].u[0]);
    c.eax = R32(c.ebx);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    Push(c, c.ebx);
    W32(c.eax + 0x148u, c.xmm[0].u[0]);
    CallAt(c, 0x0021C810, 0x0021DBC6);
    c.ebx = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c, 0x4);
}

// Actor_UpdateMovement (0021EA60): the actor's move for the frame: linked to a tag or moved by its anim mode,
// applied, impacts and triggers touched (in: EAX)
void Actor_UpdateMovement(X86Context& c) {
    c.esp = c.esp - 0x60u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.esi = R32(c.edi);
    if ((R32(c.esi + 0x2A4u) & 0x40000000u) != 0) goto loc_0021EB9A;
    if (R32(c.edi + 0x278u) == 0x8u) goto loc_0021EB76;
    c.eax = R32(c.esi + 0x3CCu);
    if (c.eax != 0) {
        c.eax = c.esp + 0x38u;
        Push(c, c.eax);
        c.eax = c.esi;
        CallAt(c, 0x002DF3E0, 0x0021EAA0);
        c.eax = R32(c.esi + 0x3CCu);
        c.eax = c.eax + 0x10u;
        Push(c, c.eax);
        c.edx = c.esp + 0x10u;
        c.eax = c.esp + 0x40u;
        CallAt(c, 0x002954A0, 0x0021EAB7);
        LoadSS(c, 0, R32(c.esp + 0x34u));
        W32(c.esi + 0x140u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x38u));
        W32(c.esi + 0x144u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x3Cu));
        c.esp = c.esp + 0x8u;
        c.ecx = c.edx;
        W32(c.esi + 0x148u, c.xmm[0].u[0]);
        CallAt(c, 0x002A1830, 0x0021EAEB);
        W32(c.esi + 0x154u, c.xmm[0].u[0]);
        if (R32(c.edi + 0x278u) == 0x1u) {
            W32(c.edi + 0x278u, 0x7u);
            CallAt(c, 0x001FFDB0, 0x0021EB0B);
        }
        Push(c, c.ebx);
        Push(c, c.edi);
        CallAt(c, 0x0021DC80, 0x0021EB12);
        c.xmm[0] = X86Xmm{};
        W32(c.edi + 0x2A8u, c.xmm[0].u[0]);
        W32(c.edi + 0x2A4u, c.xmm[0].u[0]);
        W32(c.edi + 0x2A0u, c.xmm[0].u[0]);
        Push(c, 0x1u);
        Push(c, c.esi);
        W32(c.edi + 0x2CCu, c.xmm[0].u[0]);
        W32(c.edi + 0x2C8u, c.xmm[0].u[0]);
        W32(c.edi + 0x2C4u, c.xmm[0].u[0]);
        CallAt(c, 0x002E3F10, 0x0021EB4D);
        c.esp = c.esp + 0x8u;
        goto loc_0021EB76;
    }
    Push(c, c.ebx);
    Push(c, c.edi);
    CallAt(c, 0x0021DC80, 0x0021EB59);
    Push(c, c.edi);
    CallAt(c, 0x0021BE30, 0x0021EB5F);
    c.edx = R32(c.edi + 0x318u);
    c.ecx = c.edi + 0x31Cu;
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.esi);
    CallAt(c, 0x00250BF0, 0x0021EB73);
    c.esp = c.esp + 0xCu;
loc_0021EB76:
    if (R32(c.edi + 0x278u) != 0x1u) {
        W32(c.edi + 0x798u, 0x0u);
    }
    c.edi = R32(c.edi);
    c.esi = c.edi + 0x140u;
    Push(c, c.edi);
    CallAt(c, 0x00207780, 0x0021EB97);
    c.esp = c.esp + 0x4u;
loc_0021EB9A:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x60u;
    return Ret(c);
}

// Actor_Grenade_NodeClaimRevoked (0021F4E0): the actor's claimed node taken from it while reacting to a grenade:
// claim revoked, reaction chosen again (in: ECX, EAX)
void Actor_Grenade_NodeClaimRevoked(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.edx = R32(c.edi + 0x4u);
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x48u)));
    if ((c.eax & 0xFFFF) != 0) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0021F4FB;
    }
    c.esi = 0u;
    goto loc_0021F529;
loc_0021F4FB:
    c.esi = R32(0x95F4F4u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) {
        c.esi = 0u;
        goto loc_0021F529;
    }
    c.esi = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.esi;
    c.esi = c.eax;
loc_0021F529:
    W16(c.esp + 0x8u, uint16_t(0x0u));
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.eax);
    Push(c, c.edx);
    CallAt(c, 0x00200960, 0x0021F53B);
    c.ecx = R32(c.edi + 0x4u);
    c.edx = R32(c.ecx + 0x4u);
    Push(c, c.edx);
    CallAt(c, 0x002BA0D0, 0x0021F547);
    c.eax = R32(c.edi + 0x28u);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0x259u) {
        if (c.eax != 0x25Cu) goto loc_0021F56E;
    }
    c.eax = R32(c.edi + 0x1310u);
    if (c.eax == 0) goto loc_0021F56E;
    Push(c, 0x1u);
    c.eax = c.edi;
    CallAt(c, 0x0021E120, 0x0021F56E);
loc_0021F56E:
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Actor_Grenade_UpdateReaction (0021F6D0): the grenade reaction: throw back when it can, else check the claimed node
// is still safe and choose again (in: ESI)
void Actor_Grenade_UpdateReaction(X86Context& c) {
    c.eax = R32(c.esi + 0x1310u);
    c.eax = R32(c.eax + 0x378u);
    c.ecx = R32(c.esi);
    c.esp = c.esp - 0xCu;
    if (c.eax != c.ecx) {
        if (c.eax != 0) goto loc_0021F70D;
        c.eax = R32(c.esi + 0x1324u);
        if (c.eax != 0) goto loc_0021F70D;
    }
    Push(c, c.esi);
    CallAt(c, 0x0021AF20, 0x0021F6F9);
    if (c.eax != 0) goto loc_0021F784;
    c.ecx = R32(c.esi + 0x1310u);
    W32(c.ecx + 0x378u, c.eax);
loc_0021F70D:
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.edi);
    c.edi = c.eax + 0x48u;
    c.eax = c.edi;
    CallAt(c, 0x00014480, 0x0021F71B);
    if ((c.eax & 0xFF) != 0) {
        c.eax = c.edi;
        CallAt(c, 0x002B9F90, 0x0021F726);
        c.ecx = c.eax;
        c.ecx = c.ecx + 0x44u;
        goto loc_0021F76F;
    }
    if (int16_t(uint32_t(R16(c.esi + 0x740u))) > int16_t(0x0u)) {
        LoadSS(c, 0, R32(c.esi + 0x750u));
        W32(c.esp + 0x4u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esi + 0x754u));
        W32(c.esp + 0x8u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esi + 0x758u));
        W32(c.esp + 0xCu, c.xmm[0].u[0]);
        c.ecx = c.esp + 0x4u;
        goto loc_0021F76F;
    }
    c.ecx = R32(c.esi);
    c.ecx = c.ecx + 0x140u;
loc_0021F76F:
    c.edx = c.esi;
    CallAt(c, 0x0020C9C0, 0x0021F776);
    if (c.eax == 0) {
        Push(c, 0x1u);
        c.eax = c.esi;
        CallAt(c, 0x0021E120, 0x0021F783);
    }
    c.edi = Pop(c);
loc_0021F784:
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Actor_Exposed_ReacquireProximatePath (0021F9D0): exposed state: combat when it can, else a path away to get back in
// range (in: ESI)
void Actor_Exposed_ReacquireProximatePath(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x10u;
    c.eax = c.esi;
    CallAt(c, 0x0021E7C0, 0x0021F9DA);
    if ((c.eax & 0xFF) == 0) {
        c.eax = R32(c.esi + 0x4u);
        c.eax = R32(c.eax + 0x3Cu);
        c.eax = R32(c.eax);
        LoadSS(c, 0, R32(c.eax + 0x140u));
        LoadSS(c, 1, R32(c.eax + 0x144u));
        LoadSS(c, 2, R32(c.eax + 0x148u));
        c.eax = R32(c.esi);
        W32(c.esp + 0x4u, c.xmm[0].u[0]);
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);
        c.eax = c.eax + 0x140u;
        c.xmm[3] = c.xmm[0];
        W32(c.esp + 0x8u, c.xmm[1].u[0]);
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);
        W32(c.esp + 0xCu, c.xmm[2].u[0]);
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);
        c.xmm[0] = c.xmm[2];
        c.xmm[2] = c.xmm[1];
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
        c.xmm[1] = c.xmm[3];
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC24u);
        LoadSS(c, 1, R32(c.esi + 0x82Cu));
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F028u);
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        W32(c.esp, c.xmm[0].u[0]);
        if (fa > fb) {
            W32(c.esp, c.xmm[1].u[0]);
        }
        c.ecx = R32(c.esp);
        Push(c, 0x1u);
        Push(c, c.ecx);
        c.edx = c.esp + 0xCu;
        Push(c, c.edx);
        Push(c, c.esi);
        c.eax = 0x1u;
        CallAt(c, 0x002199A0, 0x0021FA8A);
        W32(c.esi + 0x28u, 0xD1u);
        c.eax = R32(0x98540Cu);
        c.eax = c.eax + 1u;
        W32(c.esi + 0x2Cu, c.eax);
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 0x1F5u;
        W32(c.esi + 0x34u, c.ecx);
        if (uint32_t(R16(c.esi + 0x740u)) != 0x0u) {
            W32(c.esi + 0x7ACu, 0xFFFFFFFEu);
            c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x740u)))));
            c.edx = c.edx + 1u;
            W32(c.esi + 0x7A8u, c.edx);
            c.esp = c.esp + 0x10u;
            return Ret(c);
        }
        W32(c.esi + 0x28u, 0xD2u);
        c.eax = R32(0x98540Cu);
        c.eax = c.eax + 1u;
        W32(c.esi + 0x2Cu, c.eax);
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 0x1F5u;
        W32(c.esi + 0x34u, c.ecx);
    }
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Actor_Exposed_ReacquireDirectPath (0021FB00): exposed state: combat when it can, else a path to the enemy trimmed
// at the goal (in: EAX)
void Actor_Exposed_ReacquireDirectPath(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x0021E7C0, 0x0021FB0B);
    if ((c.eax & 0xFF) != 0) goto loc_0021FC0A;
    c.eax = R32(c.edi + 0x4u);
    c.ecx = R32(c.eax + 0x3Cu);
    c.eax = R32(c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    Push(c, 0x1u);
    Push(c, 0x1u);
    Push(c, 0x0u);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x144u));
    Push(c, c.ecx);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x148u));
    Push(c, c.edi);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    CallAt(c, 0x00219C40, 0x0021FB52);
    c.eax = R32(c.edi + 0x4u);
    LoadSS(c, 2, R32(c.esp + 0xCu));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x14u);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    LoadSS(c, 1, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0xCu);
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x10u);
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    if (!(c.xmm[3].f[0] > F(0x83EB6Cu))) {
        c.xmm[2] = c.xmm[1];
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
        c.xmm[1] = c.xmm[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
        if (!(c.xmm[2].f[0] > F(c.eax + 0x1Cu))) goto loc_0021FBA3;
    }
    CallAt(c, 0x00201CF0, 0x0021FBA3);
loc_0021FBA3:
    W32(c.edi + 0x28u, 0xCFu);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.edi + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    W32(c.edi + 0x34u, c.edx);
    if (uint32_t(R16(c.edi + 0x740u)) != 0x0u) {
        W32(c.edi + 0x7ACu, 0xFFFFFFFEu);
        c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x740u)))));
        c.eax = c.eax + 1u;
        W32(c.edi + 0x7A8u, c.eax);
        c.edi = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c);
    }
    W32(c.edi + 0x28u, 0xD0u);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.edi + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    W32(c.edi + 0x34u, c.edx);
loc_0021FC0A:
    c.edi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Actor_CriticalSection_Think (002201A0): the actor's think in a critical section: state transitions, sight, enemy,
// anim script and movement (in: ECX, EDX)
void Actor_CriticalSection_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x98540Cu);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.ecx;
    c.ebx = c.edx;
    c.eax = c.eax - R32(c.esi + 0xC4u);
    if (int32_t(c.eax) > int32_t(0x2710u)) {
        c.eax = R32(c.esi + 0xA0u);
        W32(c.esi + c.eax * 8 + 0x38u, 0x3u);
        c.ecx = R32(c.esi + 0xA0u);
        W32(c.esi + c.ecx * 8 + 0x3Cu, 0x0u);
        c.ecx = R32(c.esi + 0xA0u);
        c.ecx = c.ecx + 1u;
        c.eax = c.esi;
        W32(c.esi + 0xA0u, c.ecx);
        CallAt(c, 0x001FD860, 0x002201E8);
        W32(c.esi + 0xBCu, R32(c.esi + 0xBCu) - 1u);
        c.esi = Pop(c);
        c.eax = 0x1u;
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.ecx = R32(c.esi + 0x12A0u);
    ua = c.ecx;
    W32(c.esi + 0x13E8u, 0x83D31Cu);
    if (ua != 0) {
        CallAt(c, 0x00200050, 0x0022020F);
    }
    Push(c, c.esi);
    CallAt(c, 0x002135D0, 0x00220215);
    Push(c, 0x1u);
    Push(c, c.esi);
    CallAt(c, 0x002185C0, 0x0022021D);
    c.eax = R32(c.esi + 0x278u);
    ua = c.eax; ub = 0x1u;
    c.edx = R32(c.esi + 0x250u);
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x284u)));
    W32(c.esi + 0x254u, c.edx);
    W32(c.esi + 0x27Cu, c.eax);
    W8(c.esi + 0x285u, uint8_t((c.ecx & 0xFF)));
    if (ua != ub) goto loc_0022025A;
    if (int16_t(uint32_t(R16(c.esi + 0x740u))) > int16_t(0x0u)) goto loc_0022025A;
    W32(c.esi + 0x27Cu, 0x7u);
loc_0022025A:
    CallAt(c, 0x00205DD0, 0x0022025F);
    c.eax = c.esi;
    CallAt(c, 0x0021EA60, 0x00220266);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_AnimCustom_Think (002203E0): the actor's think while a custom anim plays: anim script, sight, enemy and
// movement (in: ECX, EDX)
void Actor_AnimCustom_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.ecx;
    c.eax = c.esi + 0x258u;
    W32(c.esi + 0x254u, c.eax);
    c.eax = R32(c.esi + 0x280u);
    ua = c.eax;
    c.ebx = c.edx;
    W32(c.esi + 0x13E8u, 0x83D378u);
    if (ua != 0) {
        W32(c.esi + 0x27Cu, c.eax);
        goto loc_00220418;
    }
    W32(c.esi + 0x27Cu, 0x4u);
loc_00220418:
    W8(c.esi + 0x285u, uint8_t(0x1u));
    CallAt(c, 0x00205DD0, 0x00220424);
    c.ecx = R32(c.esi + 0x24Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002204B4;
    Push(c, c.edi);
    c.edi = R32(c.eax * 8 + 0x8DD22Cu);
    c.edx = c.ecx;
    c.edx = c.edx >> 8u;
    ua = c.edx; ub = c.edi;
    c.edi = Pop(c);
    if (ua != ub) goto loc_002204B4;
    c.edx = R32(c.eax * 8 + 0x8DD228u);
    if (c.edx == 0) goto loc_002204B4;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002204B4;
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);
    c.ecx = c.ecx >> 8u;
    if (c.ecx != c.edx) goto loc_002204B4;
    c.eax = R32(c.eax * 8 + 0x8DD228u);
    if (c.eax == 0) goto loc_002204B4;
    c.eax = R32(c.eax + 0x10u);
    c.eax = c.eax >> 3u;
    SetLow8(c.eax, ~(c.eax & 0xFF));
    c.eax = c.eax & 0x1u;
    if (c.eax == 0) goto loc_002204B4;
    c.ecx = R32(c.esi + 0x12A0u);
    if (c.ecx != 0) {
        CallAt(c, 0x00200050, 0x0022049A);
    }
    Push(c, c.esi);
    CallAt(c, 0x002135D0, 0x002204A0);
    Push(c, 0x1u);
    Push(c, c.esi);
    CallAt(c, 0x002185C0, 0x002204A8);
    c.eax = c.esi;
    CallAt(c, 0x0021EA60, 0x002204AF);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
loc_002204B4:
    c.eax = R32(c.esi + 0xA0u);
    W32(c.esi + c.eax * 8 + 0x38u, 0x3u);
    c.ecx = R32(c.esi + 0xA0u);
    W32(c.esi + c.ecx * 8 + 0x3Cu, 0x0u);
    c.ecx = R32(c.esi + 0xA0u);
    c.ecx = c.ecx + 1u;
    c.eax = c.esi;
    W32(c.esi + 0xA0u, c.ecx);
    CallAt(c, 0x001FD860, 0x002204E4);
    W32(c.esi + 0xBCu, R32(c.esi + 0xBCu) - 1u);
    c.esi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c);
}

// LiveMgr_Construct (00224920): the Live manager object built on its base and its vtable set (in: EAX)
void LiveMgr_Construct(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    CallAt(c, 0x00222DF0, 0x00224928);
    c.eax = 0u;
    W32(c.esi + 0x44CCu, c.eax);
    W8(c.esi + 0x44D4u, uint8_t((c.eax & 0xFF)));
    W32(c.esi + 0x44D8u, c.eax);
    W32(c.esi + 0x44F4u, c.eax);
    W32(c.esi, 0x83C788u);
    W32(c.esi + 0x44D0u, 0xFFFFFFFFu);
    c.ecx = c.esi + 0x44DCu;
    W32(c.ecx, c.eax);
    W32(c.ecx + 0x4u, c.eax);
    W32(c.ecx + 0x8u, c.eax);
    W32(c.ecx + 0xCu, c.eax);
    W32(c.ecx + 0x10u, c.eax);
    W32(c.ecx + 0x14u, c.eax);
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(002028A0) { decomp::AnimRef_Init(ctx); }
DECOMP_FUNC(00204E10) { decomp::Path_GetNegotiationNodeInfo(ctx); }
DECOMP_FUNC(00205C00) { decomp::Actor_ReleaseTurret(ctx); }
DECOMP_FUNC(00205F40) { decomp::Actor_Turret_Pain(ctx); }
DECOMP_FUNC(00206080) { decomp::Actor_GetMuzzleInfo(ctx); }
DECOMP_FUNC(002061B0) { decomp::Actor_RefreshEyeOrigin(ctx); }
DECOMP_FUNC(002066E0) { decomp::Sentient_EyeOrigin(ctx); }
DECOMP_FUNC(002076E0) { decomp::Actor_GetWeaponFireOrigin(ctx); }
DECOMP_FUNC(00209070) { decomp::Actor_Grenade_AttachToTag(ctx); }
DECOMP_FUNC(0020C8B0) { decomp::Path_RouteBetween(ctx); }
DECOMP_FUNC(00210C00) { decomp::Sentient_SetGoalEntity(ctx); }
DECOMP_FUNC(00211460) { decomp::ActorMove_Air(ctx); }
DECOMP_FUNC(00213E00) { decomp::Actor_NoticeGrenade(ctx); }
DECOMP_FUNC(00214BD0) { decomp::Actor_Death_Cleanup(ctx); }
DECOMP_FUNC(002184F0) { decomp::Sentient_SetEnemy(ctx); }
DECOMP_FUNC(00218A40) { decomp::Path_RouteFromNodeSearch(ctx); }
DECOMP_FUNC(00218B30) { decomp::Path_RouteNearPoint_ai_live_small4(ctx); }
DECOMP_FUNC(00218BF0) { decomp::Path_RouteAwayInsidePlanes(ctx); }
DECOMP_FUNC(00218CE0) { decomp::Path_RouteAway(ctx); }
DECOMP_FUNC(00218DB0) { decomp::Path_RouteNearPointInsidePlanes(ctx); }
DECOMP_FUNC(00218FA0) { decomp::Path_RouteAwayFromGrenadeInsidePlanes(ctx); }
DECOMP_FUNC(00219030) { decomp::Path_SearchAwayFromGrenade(ctx); }
DECOMP_FUNC(00219230) { decomp::Path_RouteInsidePlanes(ctx); }
DECOMP_FUNC(002198F0) { decomp::Actor_FindPathAwayFromGrenade(ctx); }
DECOMP_FUNC(002199A0) { decomp::Actor_FindPathAway(ctx); }
DECOMP_FUNC(0021A180) { decomp::Actor_FindPathToGoal(ctx); }
DECOMP_FUNC(0021DB00) { decomp::Actor_Grenade_FindCover(ctx); }
DECOMP_FUNC(0021EA60) { decomp::Actor_UpdateMovement(ctx); }
DECOMP_FUNC(0021F4E0) { decomp::Actor_Grenade_NodeClaimRevoked(ctx); }
DECOMP_FUNC(0021F6D0) { decomp::Actor_Grenade_UpdateReaction(ctx); }
DECOMP_FUNC(0021F9D0) { decomp::Actor_Exposed_ReacquireProximatePath(ctx); }
DECOMP_FUNC(0021FB00) { decomp::Actor_Exposed_ReacquireDirectPath(ctx); }
DECOMP_FUNC(002201A0) { decomp::Actor_CriticalSection_Think(ctx); }
DECOMP_FUNC(002203E0) { decomp::Actor_AnimCustom_Think(ctx); }
DECOMP_FUNC(00224920) { decomp::LiveMgr_Construct(ctx); }

// ---- from ai_phys_small.cpp ----
// Small actor, bad place, ragdoll and vehicle physics helpers: the thin wrappers around the AI's grenade, eye,
// sight and turret code, bad place slots freed, ragdoll bodies and physics freed, and the vehicle physics lists
// walked.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kHandles = 0x0097A968;   // {entity, serial} for each of the 0x540 handles
constexpr uint32_t kBadPlaces = 0x0098A574; // the bad places, 0x28 bytes each

// Actor_Grenade_Recover / Actor_Grenade_Cower (eax actor): the stationary anim (esi the anim's record), the actor's
// +0x12c set to 1, then 0x203de0
void Actor_GrenadeAnim(X86Context& c, uint32_t anim, uint32_t ret) {
    Push(c, c.esi);
    c.esi = anim;
    W32(c.eax + 0x12C, 1);
    CallAt(c, 0x00203DE0, ret);
    c.esi = Pop(c);
    Ret(c);
}

// Actor_ThinkLinked (entity): +0x328 the next level time; on into 0x2e6490 when the entity has its +0x3cc
void Actor_ThinkLinked(X86Context& c) {
    c.eax = R32(0x0098540C);
    c.ecx = c.eax + 1;
    c.eax = R32(c.esp + 4);
    W32(c.eax + 0x328, c.ecx);
    c.ecx = R32(c.eax + 0x3CC);
    if (c.ecx != 0) return Jump(c, 0x002E6490);
    Ret(c);
}

// Actor_CopyEyeDirection / Actor_GetEyePosition (eax actor, esi out): the eye refreshed (0x2061b0), then the
// three words at `off` copied out
void Actor_CopyEye(X86Context& c, uint32_t off, uint32_t ret) {
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x002061B0, ret);
    c.eax = R32(c.edi + off);
    W32(c.esi, c.eax);
    c.ecx = R32(c.edi + off + 4);
    W32(c.esi + 4, c.ecx);
    c.edx = R32(c.edi + off + 8);
    W32(c.esi + 8, c.edx);
    c.edi = Pop(c);
    Ret(c);
}

// Sentient_EyeOrigin_2 (eax sentient, esi out): Sentient_EyeOrigin (0x2066e0) into a stack copy, then copied out
void Sentient_EyeOrigin_2(X86Context& c) {
    c.esp -= 0x0C;
    c.ecx = c.esp;
    CallAt(c, 0x002066E0, 0x00207D4B);
    for (uint32_t i = 0; i < 3; i++) {
        LoadSS(c, 0, R32(c.esp + i * 4));
        W32(c.esi + i * 4, c.xmm[0].u[0]);
    }
    c.esp += 0x0C;
    Ret(c);
}

// Actor_CanSeePointIgnoringEnt (eax actor, ecx entity, point; ret 4): Actor_CanSeePoint (0x20eb50) with the
// point, the actor's cone (+0x828) and range (+0x82c) and the entity's number (+0x224)
void Actor_CanSeePointIgnoringEnt(X86Context& c) {
    c.ecx = R32(c.ecx + 0x224);
    c.edx = R32(c.eax + 0x82C);
    Push(c, c.ecx);
    c.ecx = R32(c.eax + 0x828);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x0C);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x0020EB50, 0x0020EC6F);
    Ret(c, 4);
}

// Actor_CanSeePointDefault (eax actor, point; ret 4): the same with 0 for the entity
void Actor_CanSeePointDefault(X86Context& c) {
    Push(c, c.ecx);
    c.ecx = c.esp;
    W32(c.ecx, 0);
    c.ecx = R32(c.eax + 0x82C);
    c.edx = R32(c.eax + 0x828);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x0C);
    Push(c, c.edx);
    Push(c, c.ecx);
    CallAt(c, 0x0020EB50, 0x0020ECA1);
    Ret(c, 4);
}

// Actor_UpdateVisibilityIfStaleCall (ecx actor, eax maximum age): Actor_UpdateVisibilityIfStale (0x212190) on the
// enemy's sentient (+4, its +0x3c)
void Actor_UpdateVisibilityIfStaleCall(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.ecx;
    c.ecx = R32(c.esi + 4);
    Push(c, c.eax);
    c.eax = R32(c.ecx + 0x3C);
    CallAt(c, 0x00212190, 0x0021383F);
    c.esi = Pop(c);
    Ret(c);
}

// Actor_EventGrenade (eax actor, grenade): 0x213e00 with the grenade unless the actor's entity has flag 0x8000000
// in +0x2a4
void Actor_EventGrenade(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = c.eax;
    c.eax = R32(c.ebx);
    if (c.eax == 0 || (R32(c.eax + 0x2A4) & 0x8000000) == 0) {
        c.eax = R32(c.esp + 8);
        CallAt(c, 0x00213E00, 0x0021404E);
    }
    c.ebx = Pop(c);
    Ret(c);
}

// Sentient_SendPointEventAtSelf (ecx sentient, type; ret 4): 0x214a90 (eax the team's bit) with the entity, the
// type, its origin (+0x140) and 0
void Sentient_SendPointEventAtSelf(X86Context& c) {
    c.edx = R32(c.ecx);
    c.ecx = R32(c.ecx + 4);
    Push(c, 0);
    c.eax = c.edx + 0x140;
    Push(c, c.eax);
    c.eax = 1u << (c.ecx & 31);
    c.ecx = R32(c.esp + 0x0C);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00214A90, 0x00214BC0);
    Ret(c, 4);
}

// Actor_Exposed_Resume (edx previous state): 0 from state 9, else on into Actor_Exposed_Start (0x21d300)
void Actor_Exposed_Resume(X86Context& c) {
    if (c.edx != 9) return Jump(c, 0x0021D300);
    c.eax = 0;
    Ret(c);
}

// Actor_UpdateAnimScriptThenMovement (eax actor): the anim script (0x205dd0), then on into the movement (0x21ea60)
void Actor_UpdateAnimScriptThenMovement(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    CallAt(c, 0x00205DD0, 0x0021EBA8);
    c.eax = c.esi;
    c.esi = Pop(c);
    Jump(c, 0x0021EA60);
}

// the bad place of index eax freed: its nodes released (0x2d0db0) while it is of type 1, its type cleared, then on
// into 0x11d660 with its name (ecx)
void BadPlace_FreeAt(X86Context& c, uint32_t ret) {
    if (int32_t(c.eax) < 0) return Ret(c);
    Push(c, c.esi);
    c.esi = (c.eax * 5) << 3;
    c.eax = R8(c.esi + kBadPlaces + 4);
    c.eax -= 1;
    if (c.eax == 0) {
        c.eax = R8(c.esi + kBadPlaces + 5);
        c.edx = R32(0x0095F4F4);
        Push(c, 0xFFFFFFFFu);
        Push(c, c.eax);
        c.ecx = c.esi + kBadPlaces + 8;
        Push(c, c.ecx);
        Push(c, c.edx);
        CallAt(c, 0x002D0DB0, ret);
    }
    W8(c.esi + kBadPlaces + 4, 0);
    c.ecx = c.esi + kBadPlaces;
    c.esi = Pop(c);
    Jump(c, 0x0011D660);
}

// BadPlace_Delete (ebx name): the bad place of that name (0x1fb4e0) freed
void BadPlace_Delete(X86Context& c) {
    CallAt(c, 0x001FB4E0, 0x00205AD5);
    BadPlace_FreeAt(c, 0x00205B07);
}

// the entity of the turret's owner handle (+0x1a0), 0 when stale
uint32_t TurretOwner(X86Context& c, uint32_t turret, uint32_t X86Context::* reg, uint32_t X86Context::* save) {
    c.*reg = R32(turret + 0x1A0);
    c.eax = c.*reg & 0xFFF;
    uint32_t ent = 0;
    if (int32_t(c.eax) < 0x540) {
        Push(c, c.*save);
        c.*save = R32(c.eax * 8 + kHandles + 4);
        c.*reg >>= 12;
        const bool same = c.*reg == c.*save;
        c.*save = Pop(c);
        if (same) ent = R32(c.eax * 8 + kHandles);
    }
    return ent;
}

// Actor_LeaveTurret (esi actor): the turret (+0x136c) released (0x205c00) when the actor is its user, the pointer
// cleared
void Actor_LeaveTurret(X86Context& c) {
    c.eax = R32(c.esi + 0x136C);
    if (c.eax != 0) {
        c.edx = 0;
        c.edx = TurretOwner(c, c.eax, &X86Context::ecx, &X86Context::ebx);
        if (c.edx == R32(c.esi)) {
            Push(c, c.esi);
            CallAt(c, 0x00205C00, 0x00205F31);
            c.esp += 4;
        }
    }
    W32(c.esi + 0x136C, 0);
    Ret(c);
}

// Actor_Turret_Finish (ecx actor): the turret released when the actor is its user
void Actor_Turret_Finish(X86Context& c) {
    c.eax = R32(c.ecx + 0x136C);
    if (c.eax == 0) return Ret(c);
    const uint32_t turret = c.eax;
    c.edx = R32(turret + 0x1A0);
    c.eax = c.edx;
    Push(c, c.esi);
    c.esi = TurretOwner(c, turret, &X86Context::edx, &X86Context::edi);
    const bool user = c.esi == R32(c.ecx);
    c.esi = Pop(c);
    if (user) {
        Push(c, c.ecx);
        CallAt(c, 0x00205C00, 0x00206013);
        c.ecx = Pop(c);
    }
    Ret(c);
}

// Actor_TrimPathFromEye (esi actor): the enemy's eye (Sentient_EyeOrigin 0x2066e0) into a stack copy, then
// Path_TrimToVisiblePoint (0x20c6d0: eax actor, ecx path +0x3c0, xmm4 the range +0x82c) with +0x7a8, the enemy
// entity's number and the eye
void Actor_TrimPathFromEye(X86Context& c) {
    c.eax = R32(c.esi + 4);
    c.eax = R32(c.eax + 0x3C);
    c.esp -= 0x0C;
    c.ecx = c.esp;
    CallAt(c, 0x002066E0, 0x0020D121);
    c.ecx = R32(c.esi + 4);
    c.edx = R32(c.ecx + 0x3C);
    c.eax = R32(c.edx);
    c.eax = R32(c.eax + 0x224);
    LoadSS(c, 4, R32(c.esi + 0x82C));
    c.ecx = c.esp;
    Push(c, c.ecx);
    Push(c, c.eax);
    c.edx = c.esi + 0x7A8;
    Push(c, c.edx);
    c.ecx = c.esi + 0x3C0;
    c.eax = c.esi;
    CallAt(c, 0x0020C6D0, 0x0020D150);
    c.esp += 0x0C;
    Ret(c);
}

// ActorMove_Fly: the move's velocity (+0x10) its delta (+0x34) over the frame time (0x98a4e0), then the slide move
// (0x20ae40) without gravity
void ActorMove_Fly(X86Context& c) {
    c.eax = R32(0x0095F450);
    LoadSS(c, 0, R32(0x0083EB20));
    for (uint32_t i = 0; i < 2; i++) {
        c.xmm[1] = c.xmm[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(0x0098A4E0);
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.eax + 0x34 + i * 4);
        W32(c.eax + 0x10 + i * 4, c.xmm[1].u[0]);
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x0098A4E0);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x3C);
    Push(c, 0);
    W32(c.eax + 0x18, c.xmm[0].u[0]);
    CallAt(c, 0x0020AE40, 0x0020ED00);
    c.ecx = Pop(c);
    Ret(c);
}

// LiveMgr_PadInput (ecx manager, pad, input; ret 8): on into 0x2220e0 when the Live UI is up (+8) and the pad is
// its pad (+0x44d0) or it takes any (-1); al 0 otherwise
void LiveMgr_PadInput(X86Context& c) {
    c.eax = R32(c.ecx + 8);
    if (c.eax != 0) {
        c.eax = R32(c.ecx + 0x44D0);
        c.edx = R32(c.esp + 4);
        if (c.edx == c.eax || c.eax == 0xFFFFFFFFu) {
            W32(c.esp + 4, c.edx);
            return Jump(c, 0x002220E0);
        }
    }
    c.eax &= 0xFFFFFF00u;
    Ret(c, 8);
}

// Sentient_Free (eax sentient): its claims (0x2b7780, edx the entity) and node (0x200b50) let go, the entity's
// +0x244 cleared, 0x24c5a0 on 0x82fdc0, and the sentient count (0x95f420) one less, kept at +0x5c
void Sentient_Free(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = c.eax;
    c.edx = R32(c.ebx);
    CallAt(c, 0x002B7780, 0x002029DA);
    Push(c, c.ebx);
    CallAt(c, 0x00200B50, 0x002029E0);
    c.eax = R32(c.ebx);
    W32(c.eax + 0x244, 0);
    c.esp += 4;
    c.eax = 0x0082FDC0;
    CallAt(c, 0x0024C5A0, 0x002029F9);
    c.eax = R32(0x0095F420);
    c.eax -= 1;
    W32(c.ebx + 0x5C, c.eax);
    W32(0x0095F420, c.eax);
    c.ebx = Pop(c);
    Ret(c);
}

// Actor_Grenade_Suspend (ecx actor): when the actor holds its grenade (+0x1310, the grenade's +0x378), the
// grenade put down (0x209070, 0x2d7fe0) if it is flagged (+0xd4 bit 0), and the hold cleared
void Actor_Grenade_Suspend(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.ecx;
    c.eax = R32(c.esi + 0x1310);
    if (c.eax != 0) {
        c.ecx = R32(c.eax + 0x378);
        if (c.ecx == R32(c.esi)) {
            if (R8(c.eax + 0xD4) & 1) {
                Push(c, c.edi);
                c.edi = c.esi;
                CallAt(c, 0x00209070, 0x0020F838);
                c.edi = R32(c.esi + 0x1310);
                CallAt(c, 0x002D7FE0, 0x0020F843);
                c.edi = Pop(c);
            }
            c.edx = R32(c.esi + 0x1310);
            W32(c.edx + 0x378, 0);
        }
    }
    c.esi = Pop(c);
    Ret(c);
}

// Actor_UpdateSightAndSelectEnemy (eax actor, arg; ret 4): 0x200050 when the actor has +0x12a0, the sight
// (0x2135d0), then the enemy selected (0x2185c0)
void Actor_UpdateSightAndSelectEnemy(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.ecx = R32(c.esi + 0x12A0);
    if (c.ecx != 0) CallAt(c, 0x00200050, 0x0021AA62);
    Push(c, c.esi);
    CallAt(c, 0x002135D0, 0x0021AA68);
    c.eax = R32(c.esp + 8);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x002185C0, 0x0021AA73);
    c.esi = Pop(c);
    Ret(c, 4);
}

// Actor_HasPathToGoal (esi actor): 0 when +0x7df is set; else the path found (0x21a180) and 1 when it has points
// (+0x740 above 0)
void Actor_HasPathToGoal(X86Context& c) {
    c.eax = (c.eax & 0xFFFFFF00u) | R8(c.esi + 0x7DF);
    if ((c.eax & 0xFF) == 0) {
        Push(c, 1);
        Push(c, 1);
        Push(c, 0);
        c.eax = c.esi;
        CallAt(c, 0x0021A180, 0x0021B377);
        if (kernel::G<int16_t>(c.esi + 0x740) > 0) {
            c.eax = 1;
            return Ret(c);
        }
    }
    c.eax = 0;
    Ret(c);
}

// VehiclePhys_Destroy (esi): its two physics objects freed (0xb56e0 for +0x34, 0xb5710 for +0x30), then on into
// the pool's free (0x2b300, ecx the pool 0x8fe0d0)
void VehiclePhys_Destroy(X86Context& c) {
    c.eax = R32(c.esi + 0x34);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000B56E0, 0x0022552D);
        c.esp += 4;
        W32(c.esi + 0x34, 0);
    }
    c.eax = R32(c.esi + 0x30);
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000B5710, 0x00225544);
        c.esp += 4;
        W32(c.esi + 0x30, 0);
    }
    c.eax = c.esi;
    c.ecx = 0x008FE0D0;
    Jump(c, 0x0002B300);
}

// a list of pointers (count at `count`, from `list`) walked, fn on each in eax
void ForEachEax(X86Context& c, uint32_t list, uint32_t count, uint32_t fn, uint32_t ret) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(count);
    c.esi = list;
    c.edi = c.edi * 4 + list;
    while (c.edi != c.esi) {
        c.eax = R32(c.esi);
        CallAt(c, fn, ret);
        c.esi += 4;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    Ret(c);
}

// VehiclePhys_GetOrCreate (esi entity): the vehicle's physics (+0x248, its +0x300), made (0x2b2c0 from the pool
// 0x8fe0d0, set up by 0x233c40) when it has none
void VehiclePhys_GetOrCreate(X86Context& c) {
    c.eax = R32(c.esi + 0x248);
    c.eax = R32(c.eax + 0x300);
    if (c.eax != 0) return Ret(c);
    Push(c, c.ebx);
    c.edx = 0x008FE0D0;
    CallAt(c, 0x0002B2C0, 0x0023457B);
    c.ebx = c.eax;
    c.eax = c.esi;
    CallAt(c, 0x00233C40, 0x00234584);
    c.ecx = R32(c.esi + 0x248);
    W32(c.ecx + 0x300, c.ebx);
    c.eax = c.ebx;
    c.ebx = Pop(c);
    Ret(c);
}

// VehiclePhys_ApplyDriveInputsAll (arg): 0x2341f0 (eax the vehicle, the argument) on each vehicle physics
// (0x8fe0b0, count 0x8fe0c4)
void VehiclePhys_ApplyDriveInputsAll(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x008FE0C4);
    c.esi = 0x008FE0B0;
    c.edi = c.edi * 4 + 0x008FE0B0;
    if (c.edi != c.esi) {
        Push(c, c.ebx);
        c.ebx = R32(c.esp + 0x10);
        do {
            c.eax = R32(c.esi);
            Push(c, c.ebx);
            CallAt(c, 0x002341F0, 0x002348C8);
            c.esi += 4;
        } while (c.esi != c.edi);
        c.ebx = Pop(c);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00204320) { decomp::Actor_GrenadeAnim(ctx, 0x00987BD8, 0x00204335); }
DECOMP_FUNC(00204340) { decomp::Actor_GrenadeAnim(ctx, 0x00987BC8, 0x00204355); }
DECOMP_FUNC(00206300) { decomp::Actor_ThinkLinked(ctx); }
DECOMP_FUNC(00206550) { decomp::Actor_CopyEye(ctx, 0x1C0, 0x00206558); }
DECOMP_FUNC(00206580) { decomp::Actor_CopyEye(ctx, 0x1B4, 0x00206588); }
DECOMP_FUNC(00207D40) { decomp::Sentient_EyeOrigin_2(ctx); }
DECOMP_FUNC(0020EC50) { decomp::Actor_CanSeePointIgnoringEnt(ctx); }
DECOMP_FUNC(0020EC80) { decomp::Actor_CanSeePointDefault(ctx); }
DECOMP_FUNC(00213830) { decomp::Actor_UpdateVisibilityIfStaleCall(ctx); }
DECOMP_FUNC(00214030) { decomp::Actor_EventGrenade(ctx); }
DECOMP_FUNC(00214BA0) { decomp::Sentient_SendPointEventAtSelf(ctx); }
DECOMP_FUNC(0021E7B0) { decomp::Actor_Exposed_Resume(ctx); }
DECOMP_FUNC(0021EBA0) { decomp::Actor_UpdateAnimScriptThenMovement(ctx); }
DECOMP_FUNC(00205760) { decomp::BadPlace_FreeAt(ctx, 0x00205792); }
DECOMP_FUNC(00205AD0) { decomp::BadPlace_Delete(ctx); }
DECOMP_FUNC(00205EF0) { decomp::Actor_LeaveTurret(ctx); }
DECOMP_FUNC(00205FD0) { decomp::Actor_Turret_Finish(ctx); }
DECOMP_FUNC(0020D110) { decomp::Actor_TrimPathFromEye(ctx); }
DECOMP_FUNC(0020ECB0) { decomp::ActorMove_Fly(ctx); }
DECOMP_FUNC(002227F0) { decomp::LiveMgr_PadInput(ctx); }
DECOMP_FUNC(002029D0) { decomp::Sentient_Free(ctx); }
DECOMP_FUNC(0020F810) { decomp::Actor_Grenade_Suspend(ctx); }
DECOMP_FUNC(0021AA50) { decomp::Actor_UpdateSightAndSelectEnemy(ctx); }
DECOMP_FUNC(0021B360) { decomp::Actor_HasPathToGoal(ctx); }
DECOMP_FUNC(00225520) { decomp::VehiclePhys_Destroy(ctx); }
// VehiclePhys_DebugDrawAll: 0x226950 on each vehicle physics in the debug list (0x8feb70, count 0x8feb9c)
DECOMP_FUNC(00228BC0) { decomp::ForEachEax(ctx, 0x008FEB70, 0x008FEB9C, 0x00226950, 0x00228BDF); }
// Phys_RagdollStepCallback: Ragdoll_CollideAll (0x233b80), then on into 0x22a0b0
DECOMP_FUNC(00233C30) {
    decomp::CallAt(ctx, 0x00233B80, 0x00233C35);
    decomp::Jump(ctx, 0x0022A0B0);
}
DECOMP_FUNC(00234560) { decomp::VehiclePhys_GetOrCreate(ctx); }
DECOMP_FUNC(002348A0) { decomp::VehiclePhys_ApplyDriveInputsAll(ctx); }

// ---- from eng_small4.cpp ----
// Small stream, zone, FX/sound component, network, path node, entity and client helpers in 0x270000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Actor_IsFlag1000Set (002AA0C0): (EAX actor): its flags (+0x2A4) masked with 0x1000 (in: EAX)
void Actor_IsFlag1000Set(X86Context& c) {
    c.eax = R32(c.eax + 0x2A4u);
    c.eax = c.eax & 0x1000u;
    return Ret(c);
}

// Actor_GetProneBlend (002AD770): the actor's blend into or out of prone at a time, from its prone timers (in: ESI,
// ECX)
void Actor_GetProneBlend(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esi + 0x4u);
    if (c.edx != 0) {
        c.eax = R32(c.esi + 0x8u);
        ua = c.eax;
        if (c.eax != 0) {
            Push(c, c.ebx);
            if (int32_t(ua) < 0) {
                c.ebx = c.edx;
                c.ebx = c.ebx - c.eax;
                if (int32_t(c.ebx) < int32_t(c.ecx)) {
                    c.xmm[0] = X86Xmm{};
                    W32(c.esi + 0x4u, 0x0u);
                    c.ebx = Pop(c);
                    return Ret(c);
                }
                c.ecx = c.ecx - c.edx;
                c.eax = 0u - c.eax;
                c.xmm[1].f[0] = float(int32_t(c.eax));
                c.xmm[0].f[0] = float(int32_t(c.ecx));
                c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
                LoadSS(c, 1, R32(0x83EB20u));
                c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
                c.xmm[0] = c.xmm[1];
                c.ebx = Pop(c);
                return Ret(c);
            }
            c.ebx = c.eax + c.edx * 1;
            if (int32_t(c.ebx) < int32_t(c.ecx)) {
                LoadSS(c, 0, R32(0x83EB20u));
                W32(c.esi + 0x8u, 0x0u);
                c.ebx = Pop(c);
                return Ret(c);
            }
            c.ecx = c.ecx - c.edx;
            c.xmm[0].f[0] = float(int32_t(c.ecx));
            c.xmm[1].f[0] = float(int32_t(c.eax));
            c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
            c.ebx = Pop(c);
            return Ret(c);
        }
        LoadSS(c, 0, R32(0x83EB20u));
        return Ret(c);
    }
    c.xmm[0] = X86Xmm{};
    return Ret(c);
}

// PathNode_DisableLink (002B0C10): a link between two path nodes disabled on both sides (in: ECX, EDX, EAX)
void PathNode_DisableLink(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x2u)));
    SetLow8(c.edx, (c.edx & 0xFF) + 1u);
    ua = (c.edx & 0xFF);
    W8(c.ecx + 0x2u, uint8_t((c.edx & 0xFF)));
    if (ua == 0) goto loc_002B0C6B;
    if ((c.edx & 0xFF) > 0x1u) goto loc_002B0C6B;
    W16(c.eax + 0x24u, uint16_t(uint32_t(R16(c.eax + 0x24u)) - 1u));
    SetLow16(c.edx, uint32_t(R16(c.eax + 0x24u)));
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.eax + 0x64u);
    c.edx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));
    Push(c, c.esi);
    c.edx = c.edx + c.edx * 2;
    c.ebx = c.ecx;
    c.esi = R32(c.ebx);
    Push(c, c.edi);
    c.edi = R32(c.ebx + 0x4u);
    c.ebx = R32(c.ebx + 0x8u);
    c.edx = c.ebp + c.edx * 4;
    c.ebp = R32(c.edx);
    W32(c.ecx, c.ebp);
    c.ebp = R32(c.edx + 0x4u);
    W32(c.ecx + 0x4u, c.ebp);
    c.edx = R32(c.edx + 0x8u);
    W32(c.ecx + 0x8u, c.edx);
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));
    c.edx = R32(c.eax + 0x64u);
    c.ecx = c.ecx + c.ecx * 2;
    c.eax = c.edx + c.ecx * 4;
    W32(c.eax, c.esi);
    W32(c.eax + 0x4u, c.edi);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    W32(c.eax + 0x8u, c.ebx);
    c.ebx = Pop(c);
loc_002B0C6B:
    return Ret(c);
}

// PathNode_CanSee_2 (002B0C70): whether one path node can see another, from the node's visibility bits (in: EAX, EDX)
void PathNode_CanSee_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    c.eax = c.eax & 0x1FFu;
    c.esi = c.ecx - 0x1u;
    c.ecx = R32(c.esp + 0x14u);
    SetLow16(c.ecx, uint32_t(R16(c.ecx)));
    SetLow16(c.edi, (c.ecx & 0xFFFF));
    SetLow16(c.edi, (c.edi & 0xFFFF) >> 9u);
    c.ecx = c.ecx & 0x1FFu;
    c.edi = c.edi - 1u;
    ua = (c.esi & 0xFFFF); ub = (c.edi & 0xFFFF);
    c.edi = (c.edi & 0xFFFF);
    c.esi = (c.esi & 0xFFFF);
    if (ua < ub) {
        c.esi = R32(c.edx + c.esi * 4 + 0x8u);
        c.ebx = R32(c.esi + 0x28u);
        c.ebp = R32(c.ebx + c.edi * 8);
        c.ebx = R32(c.esi + 0x4u);
        c.edx = R32(c.edx + c.edi * 4 + 0x8u);
        c.eax = c.eax + c.ebx;
        c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.edx + 0x4u)));
        c.eax = c.eax + c.ecx;
        goto loc_002B0CE0;
    }
    c.edi = R32(c.edx + c.edi * 4 + 0x8u);
    c.ebx = R32(c.edi + 0x28u);
    c.ebp = R32(c.ebx + c.esi * 8);
    c.ebx = R32(c.edi + 0x4u);
    c.edx = R32(c.edx + c.esi * 4 + 0x8u);
    c.ecx = c.ecx + c.ebx;
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(R32(c.edx + 0x4u)));
    c.ecx = c.ecx + c.eax;
    c.eax = c.ecx;
loc_002B0CE0:
    if (c.ebp == 0) goto loc_002B0D06;
    c.ecx = c.eax;
    c.ecx = c.ecx & 0x7u;
    c.edx = 0x1u;
    c.edx = c.edx << (c.ecx & 31);
    c.eax = uint32_t(int32_t(c.eax) >> 3u);
    SetLow8(c.eax, uint32_t(R8(c.eax + c.ebp * 1)));
    if (((c.eax & 0xFF) & (c.edx & 0xFF)) == 0) goto loc_002B0D06;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
loc_002B0D06:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// Path_RecordDisconnectedLink (002B9740): a disconnected link between two path nodes recorded and disabled both ways
// (in: EAX, EDI)
void Path_RecordDisconnectedLink(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x194u);
    c.edx = R32(c.eax + 0x10u);
    Push(c, c.edi);
    SetLow16(c.edi, uint32_t(R16(c.edx + 0x6u)));
    if ((c.edi & 0xFFFF) == 0) {
        Push(c, 0x8339ACu);
        Push(c, 0x1u);
        CallAt(c, 0x002938F0, 0x002B9768);
        c.esp = c.esp + 0x8u;
    }
    c.eax = R32(c.esi + 0x194u);
    c.ebx = R32(c.eax + 0x10u);
    c.edx = (c.edi & 0xFFFF);
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.edx * 8 + 0x6u)));
    c.edx = c.ebx + c.edx * 8;
    W16(c.ebx + 0x6u, uint16_t((c.eax & 0xFFFF)));
    c.ebx = R32(c.esi + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    c.eax = uint32_t(R16(c.edx + 0x6u));
    W16(c.ebx + c.eax * 8 + 0x4u, uint16_t(0x0u));
    c.eax = R32(c.esp + 0x18u);
    SetLow16(c.ebx, uint32_t(R16(c.eax)));
    W16(c.edx, uint16_t((c.ebx & 0xFFFF)));
    SetLow16(c.ebx, uint32_t(R16(c.ecx)));
    W16(c.edx + 0x2u, uint16_t((c.ebx & 0xFFFF)));
    SetLow16(c.ebx, uint32_t(R16(c.ebp + 0x410u)));
    if ((c.ebx & 0xFFFF) == 0) {
        W16(c.ebp + 0x410u, uint16_t((c.edi & 0xFFFF)));
        W16(c.edx + 0x6u, uint16_t((c.edi & 0xFFFF)));
        W16(c.edx + 0x4u, uint16_t((c.edi & 0xFFFF)));
        CallAt(c, 0x002B0C10, 0x002B97C8);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.ebx = Pop(c);
        return Ret(c, 0x8);
    }
    W16(c.edx + 0x4u, uint16_t((c.ebx & 0xFFFF)));
    c.ebx = uint32_t(R16(c.ebp + 0x410u));
    c.ebp = R32(c.esi + 0x194u);
    c.ebp = R32(c.ebp + 0x10u);
    SetLow16(c.ebx, uint32_t(R16(c.ebp + c.ebx * 8 + 0x6u)));
    W16(c.edx + 0x6u, uint16_t((c.ebx & 0xFFFF)));
    c.ebp = R32(c.esi + 0x194u);
    c.ebp = R32(c.ebp + 0x10u);
    c.ebx = (c.ebx & 0xFFFF);
    W16(c.ebp + c.ebx * 8 + 0x4u, uint16_t((c.edi & 0xFFFF)));
    c.esi = R32(c.esi + 0x194u);
    c.edx = uint32_t(R16(c.edx + 0x4u));
    c.esi = R32(c.esi + 0x10u);
    W16(c.esi + c.edx * 8 + 0x6u, uint16_t((c.edi & 0xFFFF)));
    CallAt(c, 0x002B0C10, 0x002B9814);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x8);
}

// Actor_SetStanceLimitsFromNode (002BA050): the actor's allowed stances taken from its path node's spawn flags (in:
// EAX, EDX, EBX)
void Actor_SetStanceLimitsFromNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x18u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_002BA0C3;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA0C3;
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    Push(c, c.esi);
    c.esi = R32(0x95F4F4u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_002BA0C2;
    c.esi = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.esi;
    if (c.eax == 0) goto loc_002BA0C2;
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x10u) != 0) {
        W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) | 0x1u));
        goto loc_002BA09A;
    }
    W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) & 0xFEu));
loc_002BA09A:
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x8u) != 0) {
        W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) | 0x2u));
        goto loc_002BA0AA;
    }
    W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) & 0xFDu));
loc_002BA0AA:
    Push(c, c.ebx);
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x2Cu)));
    c.ecx = 0x4u;
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    c.ebx = Pop(c);
    if ((ua & ub) != 0) {
        W16(c.edx + 0x46u, uint16_t(uint32_t(R16(c.edx + 0x46u)) | (c.ecx & 0xFFFF)));
        c.esi = Pop(c);
        return Ret(c);
    }
    W8(c.edx + 0x46u, uint8_t(uint32_t(R8(c.edx + 0x46u)) & 0xFBu));
loc_002BA0C2:
    c.esi = Pop(c);
loc_002BA0C3:
    return Ret(c);
}

// PathNode_RevokeClaim (002BA0D0): a path node's claim taken from the sentient that holds it (in: ESI)
void PathNode_RevokeClaim(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.edi);
    c.edi = 0u;
    if (c.eax == c.edi) goto loc_002BA0E7;
    if (R32(c.eax + 0x4u) != c.ebp) goto loc_002BA0E7;
    W32(c.esi + 0x4u, c.edi);
loc_002BA0E7:
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x1388u;
    W32(c.esi + c.ebp * 4 + 0x8u, c.eax);
    if (uint32_t(R16(c.esi + 0x26u)) != (c.edi & 0xFFFF)) goto loc_002BA1B0;
    W32(c.esi + 0x8u, c.edi);
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x58u)));
    if ((c.eax & 0xFFFF) == (c.edi & 0xFFFF)) goto loc_002BA1B0;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002BA1B0;
    ua = (c.eax & 0xFFFF); ub = (c.edi & 0xFFFF);
    c.edx = R32(0x95F4F4u);
    if (ua != ub) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002BA12E;
    }
    c.eax = 0u;
    goto loc_002BA156;
loc_002BA12E:
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx == c.edi) {
        c.eax = 0u;
        goto loc_002BA156;
    }
    c.eax = c.eax & 0x1FFu;
    Push(c, c.ebx);
    c.ebx = R32(c.ecx + 0x10u);
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.ebx;
    c.ebx = Pop(c);
loc_002BA156:
    if (uint32_t(R16(c.eax + 0x26u)) != (c.edi & 0xFFFF)) goto loc_002BA177;
    if (int32_t(R32(c.eax + 0x8u)) >= int32_t(0x7FFFFFFFu)) goto loc_002BA177;
    c.ecx = R32(c.eax + 0x4u);
    if (c.ecx == c.edi) goto loc_002BA174;
    if (R32(c.ecx + 0x4u) != c.ebp) goto loc_002BA174;
    W32(c.eax + 0x4u, c.edi);
loc_002BA174:
    W32(c.eax + 0x8u, c.edi);
loc_002BA177:
    SetLow16(c.ecx, uint32_t(R16(c.esi + 0x5Au)));
    ua = (c.ecx & 0xFFFF); ub = (c.edi & 0xFFFF);
    c.eax = c.esi + 0x5Au;
    if (ua == ub) goto loc_002BA1B0;
    if ((c.ecx & 0xFFFF) == 0xFFFFu) goto loc_002BA1B0;
    CallAt(c, 0x000145D0, 0x002BA18F);
    if (uint32_t(R16(c.eax + 0x26u)) != (c.edi & 0xFFFF)) goto loc_002BA1B0;
    if (int32_t(R32(c.eax + 0x8u)) >= int32_t(0x7FFFFFFFu)) goto loc_002BA1B0;
    c.ecx = R32(c.eax + 0x4u);
    if (c.ecx == c.edi) goto loc_002BA1AD;
    if (R32(c.ecx + 0x4u) != c.ebp) goto loc_002BA1AD;
    W32(c.eax + 0x4u, c.edi);
loc_002BA1AD:
    W32(c.eax + 0x8u, c.edi);
loc_002BA1B0:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AA0C0) { decomp::Actor_IsFlag1000Set(ctx); }
DECOMP_FUNC(002AD770) { decomp::Actor_GetProneBlend(ctx); }
DECOMP_FUNC(002B0C10) { decomp::PathNode_DisableLink(ctx); }
DECOMP_FUNC(002B0C70) { decomp::PathNode_CanSee_2(ctx); }
DECOMP_FUNC(002B9740) { decomp::Path_RecordDisconnectedLink(ctx); }
DECOMP_FUNC(002BA050) { decomp::Actor_SetStanceLimitsFromNode(ctx); }
DECOMP_FUNC(002BA0D0) { decomp::PathNode_RevokeClaim(ctx); }

// ---- from eng_small5.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Path_NodeIndexPair (002B0B00): the pair index of the two node references at eax and edx (9-bit offsets into the
// node groups of esi) (in: EDX, EAX, ESI)
void Path_NodeIndexPair(X86Context& c) {
    SetLow16(c.edx, uint32_t(R16(c.edx)));
    c.ecx = 0u;
    SetLow16(c.ecx, uint32_t(R16(c.eax)));
    c.eax = 0u;
    SetLow16(c.eax, (c.ecx & 0xFFFF));
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);
    c.ecx = c.ecx & 0x1FFu;
    c.eax = c.eax - 1u;
    c.eax = (c.eax & 0xFFFF);
    c.eax = R32(c.esi + c.eax * 4 + 0x8u);
    c.eax = R32(c.eax + 0x4u);
    c.eax = c.eax + c.ecx;
    c.ecx = 0u;
    SetLow16(c.ecx, (c.edx & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.edx = c.edx & 0x1FFu;
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.ecx + 0x4u)));
    c.eax = c.eax + c.edx;
    return Ret(c);
}

// Path_NodeIndexPairArgs (002B0B50): the same with the group table and the second reference on the stack (ret 8)
// (in: ECX, EAX)
void Path_NodeIndexPairArgs(X86Context& c) {
    SetLow16(c.ecx, uint32_t(R16(c.eax)));
    c.edx = 0u;
    SetLow16(c.edx, (c.ecx & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.ecx = c.ecx & 0x1FFu;
    c.edx = c.edx - 1u;
    c.eax = (c.edx & 0xFFFF);
    c.edx = R32(c.esp + 0x4u);
    c.edx = R32(c.edx + c.eax * 4 + 0x8u);
    c.eax = R32(c.esp + 0x8u);
    c.eax = uint32_t(R16(c.eax));
    c.eax = c.eax & 0x1FFu;
    c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.edx + 0x4u)));
    c.eax = c.eax + c.ecx;
    return Ret(c, 0x8);
}

// PathNode_CanSeeOrSame (002B0DB0): 1 when ecx is eax, else PathNode_CanSee (ret 4) (in: ECX, EAX)
void PathNode_CanSeeOrSame(X86Context& c) {
    if (c.ecx == c.eax) {
        SetLow8(c.eax, 0x1u);
        return Ret(c, 0x4);
    }
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x8u);
    CallAt(c, 0x002B0D10, 0x002B0DC3);
    return Ret(c, 0x4);
}

// Path_ReleaseNode (002B9820): the node's use count (ecx+2) lowered; at zero its six bytes swapped into the free
// slot (+0x24) of the list +0x64, which is raised (in: ECX, EAX)
void Path_ReleaseNode(X86Context& c) {
    W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) - 1u));
    if (uint32_t(R8(c.ecx + 0x2u)) == 0) {
        Push(c, c.ebx);
        Push(c, c.ebp);
        c.ebp = R32(c.eax + 0x64u);
        c.edx = c.ecx;
        Push(c, c.esi);
        c.esi = R32(c.edx);
        Push(c, c.edi);
        c.edi = R32(c.edx + 0x4u);
        c.ebx = R32(c.edx + 0x8u);
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));
        c.edx = c.edx + c.edx * 2;
        c.edx = c.ebp + c.edx * 4;
        c.ebp = R32(c.edx);
        W32(c.ecx, c.ebp);
        c.ebp = R32(c.edx + 0x4u);
        W32(c.ecx + 0x4u, c.ebp);
        c.edx = R32(c.edx + 0x8u);
        W32(c.ecx + 0x8u, c.edx);
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));
        c.edx = R32(c.eax + 0x64u);
        c.ecx = c.ecx + c.ecx * 2;
        c.ecx = c.edx + c.ecx * 4;
        W32(c.ecx, c.esi);
        W32(c.ecx + 0x4u, c.edi);
        c.edi = Pop(c);
        c.esi = Pop(c);
        W32(c.ecx + 0x8u, c.ebx);
        W16(c.eax + 0x24u, uint16_t(uint32_t(R16(c.eax + 0x24u)) + 1u));
        c.ebp = Pop(c);
        c.ebx = Pop(c);
    }
    return Ret(c);
}

// PathNode_GetData (002B9F50): the 128-byte record of node reference eax (9-bit offset into its group of 0x95F4F4),
// 0 for none (in: EAX)
void PathNode_GetData(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    if ((c.eax & 0xFFFF) == 0) goto loc_002B9F79;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B9F79;
    c.edx = R32(0x95F4F4u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx != 0) goto loc_002B9F7C;
loc_002B9F79:
    c.eax = 0u;
    return Ret(c);
loc_002B9F7C:
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    return Ret(c);
}

// PathNode_GetData2 (002B9FD0): the same (a second copy) (in: EAX)
void PathNode_GetData2(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    if ((c.eax & 0xFFFF) == 0) goto loc_002B9FF9;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B9FF9;
    c.edx = R32(0x95F4F4u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx != 0) goto loc_002B9FFC;
loc_002B9FF9:
    c.eax = 0u;
    return Ret(c);
loc_002B9FFC:
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002B0B00) { decomp::Path_NodeIndexPair(ctx); }
DECOMP_FUNC(002B0B50) { decomp::Path_NodeIndexPairArgs(ctx); }
DECOMP_FUNC(002B0DB0) { decomp::PathNode_CanSeeOrSame(ctx); }
DECOMP_FUNC(002B9820) { decomp::Path_ReleaseNode(ctx); }
DECOMP_FUNC(002B9F50) { decomp::PathNode_GetData(ctx); }
DECOMP_FUNC(002B9FD0) { decomp::PathNode_GetData2(ctx); }

// ---- from g_loop_small4.cpp ----
// Small actor, ragdoll, renderer, game entity, path node, localisation and module helpers with loops or calls through tables in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_loop_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Actor_Pain (00204930): the actor's pain: the attacker remembered, the yaw to it, and the pain state pushed through
// its state table
void Actor_Pain(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    W32(c.eax + 0x374u, c.ebx);
    c.ecx = R32(c.ebx + 0x224u);
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x240u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00204984;
    c.edx = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.edx) goto loc_00204984;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_00204984;
    c.eax = R32(c.ebx + 0x244u);
    if (c.eax == 0) goto loc_00204984;
    c.ecx = c.esi;
    CallAt(c, 0x001FB3F0, 0x00204984);
loc_00204984:
    c.eax = R32(c.esi + 0x4u);
    if (R32(c.eax + 0x34u) != 0x1u) {
        c.ecx = R32(c.esp + 0x14u);
        Push(c, c.ebp);
        c.ebp = R32(c.esp + 0x20u);
        Push(c, c.edi);
        c.edi = R32(c.esp + 0x28u);
        W32(c.esi + 0x22Cu, c.ecx);
        c.ecx = c.edi;
        W32(c.esi + 0x228u, c.ebp);
        CallAt(c, 0x002A1830, 0x002049B2);
        c.edx = R32(c.esp + 0x14u);
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x154u);
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD8u);
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));
        c.eax = c.eax & 0xFFFFu;
        c.xmm[0].f[0] = float(int32_t(c.eax));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBD4u);
        if (c.xmm[0].f[0] > F(0x83EB60u)) {
            c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);
        }
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
        W32(c.esi + 0x230u, c.ecx);
        c.edx = R32(c.edi);
        W32(c.esi + 0x234u, c.edx);
        c.eax = R32(c.edi + 0x4u);
        W32(c.esi + 0x238u, c.eax);
        c.ecx = R32(c.edi + 0x8u);
        c.eax = R32(c.esi + 0x20u);
        W32(c.esi + 0x23Cu, c.ecx);
        c.ecx = R32(c.esp + 0x2Cu);
        c.edx = R32(c.ecx * 4 + 0x95C0B0u);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x24u);
        Push(c, c.edi);
        W32(c.esi + 0x240u, c.edx);
        c.edx = R32(c.esp + 0x24u);
        c.eax = R32(c.esi + c.eax * 4 + 0x8u);
        Push(c, c.ebp);
        Push(c, c.ecx);
        Push(c, c.edx);
        c.eax = c.eax + c.eax * 8;
        c.edx = c.ebx;
        c.ecx = c.esi;
        CallAt(c, R32(c.eax * 4 + 0x830C44u), 0x00204A43);
        c.edi = 0x8u;
        CallAt(c, 0x00202770, 0x00204A4D);
        c.edi = Pop(c);
        c.ebp = Pop(c);
    }
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// BadPlace_Alloc (00205B20): a bad place by name: an existing one of that name freed, a free slot found and its name
// assigned (in: ECX, EAX)
void BadPlace_Alloc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.ebx = c.ecx;
    c.esi = c.eax;
    c.eax = R32(c.ebx);
    ua = c.eax;
    Push(c, c.edi);
    if (ua == 0) goto loc_00205B37;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_00205B37;
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00205B41;
loc_00205B37:
    CallAt(c, 0x001FB4E0, 0x00205B3C);
    CallAt(c, 0x00205760, 0x00205B41);
loc_00205B41:
    ua = c.esi;
    c.eax = R32(0x98540Cu);
    c.edi = c.eax + c.esi * 1;
    if (int32_t(ua) <= 0) {
        c.eax = R32(c.ebx);
        if (c.eax == 0) goto loc_00205B8F;
        c.eax = c.eax + 0x6u;
        if (c.eax == 0) goto loc_00205B8F;
        if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00205B8F;
        c.edi = 0x7FFFFFFFu;
    }
    c.ecx = 0u;
    c.eax = 0x98A578u;
    c.esp = c.esp;
loc_00205B70:
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00205B95;
    c.eax = c.eax + 0x28u;
    c.ecx = c.ecx + 1u;
    if (int32_t(c.eax) < int32_t(0x98AA78u)) goto loc_00205B70;
    Push(c, 0x20u);
    Push(c, 0x83D354u);
    CallAt(c, 0x002A93D0, 0x00205B8C);
    c.esp = c.esp + 0x8u;
loc_00205B8F:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
loc_00205B95:
    c.esi = c.ecx + c.ecx * 4;
    c.esi = c.esi << 3u;
    Push(c, c.ebx);
    c.ecx = c.esi + 0x98A574u;
    CallAt(c, 0x0011D600, 0x00205BA7);
    c.eax = c.esi + 0x98A570u;
    W32(c.eax, c.edi);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_UpdateAnimScript (00205DD0): the actor's anim script run for the frame through its state's function; state
// transitions merged, anims advanced (in: ESI)
void Actor_UpdateAnimScript(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x27Cu);
    ua = R32(c.esi + 0x278u); ub = c.eax;
    Push(c, c.ebx);
    Push(c, c.edi);
    if (ua == ub) goto loc_00205DFB;
    ua = c.eax; ub = 0x1u;
    W32(c.esi + 0x278u, c.eax);
    if (ua != ub) goto loc_00205DFB;
    c.eax = c.esi;
    CallAt(c, 0x001FBC50, 0x00205DF2);
    c.eax = R32(c.esi);
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFFFFFF3u);
loc_00205DFB:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x285u)));
    W8(c.esi + 0x284u, uint8_t((c.eax & 0xFF)));
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x26Cu)));
    c.ebx = 0u;
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) {
        c.ecx = R32(c.esi + 0x250u);
        if (c.ecx == R32(c.esi + 0x254u)) goto loc_00205EC9;
    }
    c.eax = R32(c.esi);
    W8(c.esi + 0x26Cu, uint8_t((c.ebx & 0xFF)));
    W32(c.esi + 0x140u, c.ebx);
    W32(c.esi + 0x1324u, c.ebx);
    W32(c.esi + 0x280u, c.ebx);
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0xFFFEFFFFu);
    c.edx = R32(c.esi + 0xBCu);
    if (R32(c.esi + c.edx * 4 + 0xA4u) == 0x9u) {
        c.eax = R32(c.esi + 0xA0u);
        W32(c.esi + c.eax * 8 + 0x38u, 0x3u);
        c.ecx = R32(c.esi + 0xA0u);
        W32(c.esi + c.ecx * 8 + 0x3Cu, c.ebx);
        c.ecx = R32(c.esi + 0xA0u);
        c.ecx = c.ecx + 1u;
        c.eax = c.esi;
        W32(c.esi + 0xA0u, c.ecx);
        CallAt(c, 0x001FD860, 0x00205E85);
        W32(c.esi + 0xBCu, R32(c.esi + 0xBCu) - 1u);
    }
    c.edi = c.esi;
    CallAt(c, 0x00202C40, 0x00205E92);
    c.eax = R32(c.esi + 0x254u);
    W32(c.esi + 0x250u, c.eax);
    if (R32(c.eax + 0x8u) != c.ebx) {
        c.edx = R32(c.esi);
        Push(c, c.ecx);
        c.ecx = R32(c.edx + 0x224u);
        c.eax = c.esp;
        W32(c.eax, c.ecx);
        c.edx = R32(c.esi + 0x254u);
        CallAt(c, R32(c.edx + 0x8u), 0x00205EB9);
        c.esp = c.esp + 0x4u;
        W32(c.esi + 0x24Cu, c.eax);
    }
    c.edi = R32(c.esi);
    CallAt(c, 0x0025B4D0, 0x00205EC9);
loc_00205EC9:
    c.eax = R32(c.esi + 0x254u);
    c.ecx = R32(c.esi + 0x27Cu);
    c.edi = Pop(c);
    W32(c.esi + 0x254u, c.ebx);
    W32(c.esi + 0x27Cu, c.ebx);
    W32(c.esi + 0x270u, c.eax);
    W32(c.esi + 0x274u, c.ecx);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_MeleeAttack (0020FD20): the actor's melee: the fire origin and the eye, the direction to the target and the
// melee trace (in: EAX, EBX)
void Actor_MeleeAttack(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x4Cu;
    Push(c, c.ebp);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(0x98540Cu);
    ua = R32(c.edi + 0xE8u); ub = c.eax;
    c.ebp = R32(c.edi);
    if (ua == ub) goto loc_0020FE15;
    c.ecx = R32(0x95F4D8u);
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = R32(0x95F4D4u);
    W32(c.edi + 0xE8u, c.eax);
    c.eax = 0u;
    if (int32_t(c.esi) < 0) goto loc_0020FD6D;
    c.edx = R32(c.edi + 0xF0u);
    c.ebx = c.ebx;
loc_0020FD60:
    c.ebx = R32(c.ecx + c.eax * 4);
    if (c.edx == R32(c.ebx + 0x4u)) goto loc_0020FD6F;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_0020FD60;
loc_0020FD6D:
    SetLow8(c.eax, 0u);
loc_0020FD6F:
    c.ebx = (c.eax & 0xFF);
    c.eax = R32(c.ecx + c.ebx * 4);
    W32(c.esp + 0x58u, c.eax);
    c.esi = c.esp + 0x1Cu;
    c.eax = c.edi;
    CallAt(c, 0x002076E0, 0x0020FD84);
    CallAt(c, 0x002061B0, 0x0020FD89);
    LoadSS(c, 0, R32(c.edi + 0x1B4u));
    c.ecx = R32(c.edi + 0x4u);
    c.eax = R32(c.ecx + 0x3Cu);
    ua = c.eax;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x1B8u));
    W32(c.esp + 0x44u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x1BCu));
    W32(c.esp + 0x48u, c.xmm[0].u[0]);
    if (ua != 0) {
        c.ecx = c.esp + 0x10u;
        CallAt(c, 0x002066E0, 0x0020FDC6);
        LoadSS(c, 0, R32(c.esp + 0x10u));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x14u));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x44u);
        W32(c.esp + 0x20u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.esp + 0x18u));
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);
        W32(c.esp + 0x24u, c.xmm[0].u[0]);
        CallAt(c, 0x00297770, 0x0020FE01);
    }
    W8(c.ebp + 0x3u, uint8_t((c.ebx & 0xFF)));
    c.edx = R32(c.edi);
    Push(c, c.edx);
    c.eax = c.esp + 0x20u;
    CallAt(c, 0x00265C10, 0x0020FE10);
    c.esp = c.esp + 0x4u;
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_0020FE15:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x4Cu;
    return Ret(c);
}

// Path_StartAwayFromGrenadeInsidePlanes (00218EE0): the A* search away from a grenade inside the boundary planes,
// from each start node in turn (in: EAX, EDX, ECX, EDI)
void Path_StartAwayFromGrenadeInsidePlanes(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x28u;
    LoadSS(c, 0, R32(0x83EB34u));
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax));
    W32(c.esp, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x4u));
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x3Cu));
    c.xmm[1] = c.xmm[0];
    c.eax = 0u;
    ua = c.edx;
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x38u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(c.esp + 0x1Cu, 0x0u);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    W32(c.esp + 0x20u, c.edx);
    W32(c.esp + 0x24u, c.ecx);
    W32(c.esp + 0x28u, c.edi);
    if (int32_t(ua) <= 0) goto loc_00218F64;
    c.ecx = c.ecx;
loc_00218F40:
    LoadSS(c, 0, R32(c.ecx + c.eax * 8 + 0x4u));
    LoadSS(c, 1, R32(c.ecx + c.eax * 8));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x48u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x44u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] > F(c.edi + c.eax * 4)) goto loc_00218F91;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00218F40;
loc_00218F64:
    c.ecx = R32(c.esp + 0x44u);
    c.edx = R32(c.esp + 0x3Cu);
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x38u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x38u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.esi);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x00217A30, 0x00218F87);
    c.esp = c.esp + 0x20u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x28u;
    return Ret(c, 0x18);
loc_00218F91:
    c.eax = 0u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x28u;
    return Ret(c, 0x18);
}

// Path_RouteBetweenInsidePlanes (00219180): the A* search between two nodes inside the boundary planes, from each
// start node in turn (in: EDX, EDI, ECX, ESI)
void Path_RouteBetweenInsidePlanes(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x10u;
    c.eax = 0u;
    ua = c.edx;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x20u);
    W32(c.esp + 0x4u, c.edi);
    W32(c.esp + 0x8u, c.edx);
    W32(c.esp + 0xCu, c.ecx);
    W32(c.esp + 0x10u, c.esi);
    if (int32_t(ua) <= 0) goto loc_002191C4;
    c.edi = c.edi;
loc_002191A0:
    LoadSS(c, 0, R32(c.ecx + c.eax * 8 + 0x4u));
    LoadSS(c, 1, R32(c.ecx + c.eax * 8));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx + 0x48u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ebx + 0x44u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] > F(c.esi + c.eax * 4)) goto loc_00219224;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002191A0;
loc_002191C4:
    c.eax = 0u;
    if (int32_t(c.edx) <= 0) goto loc_002191F4;
    c.ebx = c.ebx;
loc_002191D0:
    LoadSS(c, 0, R32(c.ecx + c.eax * 8 + 0x4u));
    LoadSS(c, 1, R32(c.ecx + c.eax * 8));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edi + 0x48u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.edi + 0x44u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] > F(c.esi + c.eax * 4)) goto loc_00219224;
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002191D0;
loc_002191F4:
    c.ecx = R32(c.esp + 0x2Cu);
    c.edx = R32(c.esp + 0x28u);
    c.eax = c.esp + 0x4u;
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x28u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    Push(c, 0x1u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x28u);
    Push(c, c.ebx);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00218170, 0x0021921A);
    c.esp = c.esp + 0x20u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x18);
loc_00219224:
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x18);
}

// Actor_Grenade_Flee (0021AE00): grenade reaction: flee along the path, walk, run or stand, combat when safe (in:
// EAX)
void Actor_Grenade_Flee(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) <= int16_t(0x0u)) {
        c.ecx = R32(c.edi);
        c.ecx = c.ecx + 0x140u;
        c.edx = c.edi;
        CallAt(c, 0x0020C9C0, 0x0021AE1D);
        if (c.eax != 0) {
            W32(c.edi + 0x28u, 0x25Bu);
            c.eax = R32(0x98540Cu);
            c.eax = c.eax + 1u;
            W32(c.edi + 0x2Cu, c.eax);
            c.ecx = R32(0x98540Cu);
            c.ecx = c.ecx + 0x1F5u;
            W32(c.edi + 0x34u, c.ecx);
            c.ecx = c.edi;
            CallAt(c, 0x00205010, 0x0021AE47);
            c.edi = Pop(c);
            c.eax = 0u;
            c.esi = Pop(c);
            return Ret(c);
        }
        W32(c.edi + 0x28u, 0x25Au);
        c.edx = R32(0x98540Cu);
        c.edx = c.edx + 1u;
        W32(c.edi + 0x2Cu, c.edx);
        c.eax = R32(0x98540Cu);
        c.eax = c.eax + 0x1F5u;
        W32(c.edi + 0x34u, c.eax);
        c.esi = 0x987BC8u;
        c.eax = c.edi;
        W32(c.edi + 0x12Cu, 0x1u);
        CallAt(c, 0x00203DE0, 0x0021AE80);
        c.edi = Pop(c);
        c.eax = 0u;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = R32(0x98540Cu);
    c.ecx = R32(c.edi + 0x1318u);
    ua = c.ecx; ub = c.eax;
    c.eax = c.edi;
    if (int32_t(ua) >= int32_t(ub)) goto loc_0021AF09;
    Push(c, 0x0u);
    W32(c.edi + 0x12Cu, 0x4u);
    W8(c.edi + 0x7DFu, uint8_t(0x0u));
    W32(c.edi + 0x7C0u, 0x0u);
    CallAt(c, 0x00214C80, 0x0021AEB8);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua == ub) goto loc_0021AEFB;
    c.eax = c.eax - 1u;
    if (c.eax == 0) goto loc_0021AEED;
    c.eax = c.eax - 1u;
    if (c.eax != 0) goto loc_0021AECF;
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A80, 0x0021AECF);
loc_0021AECF:
    c.eax = R32(c.edi + 0x1390u);
    if (c.eax == 0) {
        c.eax = R32(c.edi + 0x7C8u);
        if (c.eax == 0) goto loc_0021AF13;
    }
    CallAt(c, 0x001FFDB0, 0x0021AEE8);
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
loc_0021AEED:
    c.esi = 0x987BB8u;
    c.eax = c.edi;
    CallAt(c, 0x00203DE0, 0x0021AEF9);
    goto loc_0021AECF;
loc_0021AEFB:
    Push(c, 0x987BB8u);
    // 0x21AF00 on is a function of its own (mov eax, edi; call 0x201A10; back to 0x21AECF): the game falls into it
    return Jump(c, 0x0021AF00);
loc_0021AF09:
    c.esi = 0x987BB8u;
    CallAt(c, 0x00203DE0, 0x0021AF13);
loc_0021AF13:
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
}

// Actor_Exposed_ReacquirePathTrim (0021F920): exposed state: combat when it can, else the path trimmed from the eye
// and walked or run (in: EDI)
void Actor_Exposed_ReacquirePathTrim(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = c.edi;
    CallAt(c, 0x0021E7C0, 0x0021F927);
    if ((c.eax & 0xFF) != 0) goto loc_0021F9C9;
    Push(c, c.esi);
    c.esi = c.edi;
    CallAt(c, 0x0020D110, 0x0021F937);
    if (c.eax != 0) goto loc_0021F9C8;
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) <= int16_t((c.eax & 0xFFFF))) goto loc_0021F9AE;
    Push(c, c.eax);
    c.eax = c.edi;
    W32(c.edi + 0x12Cu, 0x4u);
    CallAt(c, 0x00214C80, 0x0021F95A);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua == ub) goto loc_0021F9A0;
    c.eax = c.eax - 1u;
    if (c.eax == 0) goto loc_0021F992;
    c.eax = c.eax - 1u;
    if (c.eax != 0) goto loc_0021F971;
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A80, 0x0021F971);
loc_0021F971:
    W32(c.edi + 0x28u, 0xD3u);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 1u;
    W32(c.edi + 0x2Cu, c.eax);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 0x1F5u;
    W32(c.edi + 0x34u, c.ecx);
    c.esi = Pop(c);
    return Ret(c);
loc_0021F992:
    c.esi = 0x987BB8u;
    c.eax = c.edi;
    CallAt(c, 0x00203DE0, 0x0021F99E);
    goto loc_0021F971;
loc_0021F9A0:
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A10, 0x0021F9AC);
    goto loc_0021F971;
loc_0021F9AE:
    W32(c.edi + 0x28u, R32(c.edi + 0x28u) + 1u);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 1u;
    W32(c.edi + 0x2Cu, c.edx);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x1F5u;
    W32(c.edi + 0x34u, c.eax);
loc_0021F9C8:
    c.esi = Pop(c);
loc_0021F9C9:
    return Ret(c);
}

// PathNode_ReleaseClaimsBy (002B0600): every path node claim held by a sentient released (in: EBX)
void PathNode_ReleaseClaimsBy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    c.eax = R32(c.ebp + 0x194u);
    if (c.eax == 0) goto loc_002B0662;
    c.ecx = R32(c.eax + 0xCu);
    Push(c, c.edi);
    c.edi = 0u;
    if (int32_t(c.ecx) <= 0) goto loc_002B0661;
    c.edx = c.ebp + 0x8u;
    Push(c, c.esi);
    c.ecx = c.ecx;
loc_002B0620:
    c.eax = R32(c.edx);
    if (c.eax == 0) goto loc_002B064F;
    c.eax = R32(c.eax + 0x4u);
    if (int32_t(c.eax) <= 0) goto loc_002B064F;
    c.ecx = 0u;
    c.esi = c.eax;
loc_002B0631:
    c.eax = R32(c.edx);
    c.eax = R32(c.eax + 0x10u);
    ua = R32(c.eax + c.ecx * 1 + 0x4u); ub = c.ebx;
    c.eax = c.eax + c.ecx * 1 + 0x4u;
    if (ua == ub) {
        W32(c.eax, 0x0u);
    }
    c.ecx = c.ecx + 0x80u;
    c.esi = c.esi - 1u;
    if (c.esi != 0) goto loc_002B0631;
loc_002B064F:
    c.ecx = R32(c.ebp + 0x194u);
    c.eax = R32(c.ecx + 0xCu);
    c.edi = c.edi + 1u;
    c.edx = c.edx + 0x4u;
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002B0620;
    c.esi = Pop(c);
loc_002B0661:
    c.edi = Pop(c);
loc_002B0662:
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// PathNode_First (002B0760): the first path node of a type (in: ECX)
void PathNode_First(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    c.eax = R32(c.ebx + 0x194u);
    c.edx = R32(c.eax + 0xCu);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.edx;
    W32(c.esp + 0x10u, c.edx);
    if (int32_t(ua) <= 0) goto loc_002B07BD;
    c.ebx = c.ebx + 0x8u;
loc_002B0780:
    c.ecx = R32(c.ebx);
    if (c.ecx == 0) goto loc_002B07B5;
    c.esi = R32(c.ecx + 0x4u);
    c.eax = 0u;
    if (int32_t(c.esi) <= 0) goto loc_002B07B5;
    c.edx = R32(c.ecx + 0x10u);
    c.edx = c.edx + 0x28u;
loc_002B0795:
    c.ecx = R32(c.edx);
    c.ebp = 0x1u;
    c.ebp = c.ebp << (c.ecx & 31);
    c.ecx = R32(c.esp + 0x1Cu);
    if ((c.ecx & c.ebp) != 0) goto loc_002B07C7;
    c.eax = c.eax + 1u;
    c.edx = c.edx + 0x80u;
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002B0795;
    c.edx = R32(c.esp + 0x10u);
loc_002B07B5:
    c.edi = c.edi + 1u;
    c.ebx = c.ebx + 0x4u;
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_002B0780;
loc_002B07BD:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x8);
loc_002B07C7:
    c.edx = R32(c.esp + 0x18u);
    c.ecx = R32(c.edx + c.edi * 4 + 0x8u);
    c.edx = R32(c.ecx + 0x10u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.eax << 7u;
    c.ebp = Pop(c);
    c.eax = c.eax + c.edx;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x8);
}

// PathNode_FindSortedIndex (002B07E0): a path node's index in the sorted list (in: ECX, EBX)
void PathNode_FindSortedIndex(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.ecx + 0x194u);
    c.edx = R32(c.ecx + 0x8u);
    c.eax = 0u;
    ua = c.edx;
    Push(c, c.esi);
    if (int32_t(ua) <= 0) goto loc_002B080D;
    c.esi = R32(c.esp + 0x8u);
    SetLow16(c.esi, uint32_t(R16(c.esi)));
    c.ecx = R32(c.ecx + 0x14u);
    c.ebx = c.ebx;
loc_002B0800:
    if ((c.esi & 0xFFFF) == uint32_t(R16(c.ecx))) goto loc_002B0810;
    c.eax = c.eax + 1u;
    c.ecx = c.ecx + 0x2u;
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002B0800;
loc_002B080D:
    c.eax = c.eax | 0xFFFFFFFFu;
loc_002B0810:
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// PathNode_ResetAllRuntimeState (002B0B90): every path node's runtime state reset (in: ECX)
void PathNode_ResetAllRuntimeState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.eax = R32(c.esp + 0x8u);
    c.ecx = R32(c.eax + 0x194u);
    c.edx = R32(c.ecx + 0xCu);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.edx; ub = c.edi;
    W32(c.esp + 0x4u, c.edi);
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B0BFF;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.ebp = c.eax + 0x8u;
    c.ebx = 0xFFFFFFFEu;
loc_002B0BB4:
    c.ecx = R32(c.ebp);
    if (c.ecx == c.edi) goto loc_002B0BE3;
    c.esi = R32(c.ecx + 0x4u);
    c.edx = 0u;
    if (int32_t(c.esi) <= int32_t(c.edi)) goto loc_002B0BE3;
    c.esi = 0u;
loc_002B0BC6:
    c.eax = R32(c.ecx + 0x10u);
    c.eax = c.eax + c.esi;
    W32(c.eax + 0x8u, c.edi);
    W32(c.eax + 0x68u, c.ebx);
    c.eax = R32(c.ecx + 0x4u);
    c.edx = c.edx + 1u;
    c.esi = c.esi + 0x80u;
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_002B0BC6;
    c.eax = R32(c.esp + 0x18u);
loc_002B0BE3:
    c.ecx = R32(c.esp + 0x10u);
    c.edx = R32(c.eax + 0x194u);
    c.esi = R32(c.edx + 0xCu);
    c.ecx = c.ecx + 1u;
    c.ebp = c.ebp + 0x4u;
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x10u, c.ecx);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B0BB4;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
loc_002B0BFF:
    c.edi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// PathNodeBlock_ResetLinkState (002B0DD0): a block of path nodes' link state reset (in: EAX, ESI)
void PathNodeBlock_ResetLinkState(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.eax + 0x194u);
    Push(c, c.ebx);
    c.ebx = 0u;
    if (c.ecx == c.ebx) goto loc_002B0E73;
    c.ecx = R32(c.esp + 0x8u);
    c.ecx = R32(c.eax + c.ecx * 4 + 0x8u);
    ua = R32(c.ecx + 0x4u); ub = c.ebx;
    W32(c.esp + 0x8u, c.ebx);
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B0E73;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.edx = 0u;
    Push(c, c.edi);
    goto loc_002B0E00;
loc_002B0E00:
    c.eax = R32(c.ecx + 0x10u);
    SetLow16(c.esi, uint32_t(R16(c.eax + c.edx * 1 + 0x62u)));
    c.eax = c.eax + c.edx;
    W16(c.eax + 0x24u, uint16_t((c.esi & 0xFFFF)));
    c.eax = R32(c.ecx + 0x10u);
    c.esi = c.edx + c.eax * 1;
    c.edi = 0u;
    if (int16_t(uint32_t(R16(c.esi + 0x62u))) <= int16_t((c.ebx & 0xFFFF))) goto loc_002B0E5A;
    c.eax = 0u;
    c.edi = c.edi;
loc_002B0E20:
    c.esi = R32(c.esi + 0x64u);
    W8(c.esi + c.eax * 1 + 0x4u, uint8_t((c.ebx & 0xFF)));
    c.esi = R32(c.ecx + 0x10u);
    c.esi = R32(c.edx + c.esi * 1 + 0x64u);
    W8(c.esi + c.eax * 1 + 0x5u, uint8_t((c.ebx & 0xFF)));
    c.esi = R32(c.ecx + 0x10u);
    c.esi = R32(c.edx + c.esi * 1 + 0x64u);
    W8(c.esi + c.eax * 1 + 0x6u, uint8_t((c.ebx & 0xFF)));
    c.esi = R32(c.ecx + 0x10u);
    c.esi = R32(c.edx + c.esi * 1 + 0x64u);
    W8(c.esi + c.eax * 1 + 0x7u, uint8_t((c.ebx & 0xFF)));
    c.esi = R32(c.ecx + 0x10u);
    c.ebp = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + c.edx * 1 + 0x62u)))));
    c.esi = c.esi + c.edx;
    c.edi = c.edi + 1u;
    c.eax = c.eax + 0xCu;
    if (int32_t(c.edi) < int32_t(c.ebp)) goto loc_002B0E20;
loc_002B0E5A:
    c.eax = R32(c.esp + 0x14u);
    c.esi = R32(c.ecx + 0x4u);
    c.eax = c.eax + 1u;
    c.edx = c.edx + 0x80u;
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B0E00;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
loc_002B0E73:
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// PathNode_ListInCylinder (002B1060): the path nodes in a cylinder listed from the tree (in: EDI, ECX)
void PathNode_ListInCylinder(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x194u);
    if (c.eax == 0) goto loc_002B1137;
    c.edx = R32(c.eax + 0x4u);
    if (c.edx == 0) goto loc_002B1137;
    LoadSS(c, 0, R32(c.ecx));
    c.edx = R32(c.esp + 0xCu);
    W32(0x929B24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x4u));
    W32(0x929B28u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.ecx + 0x8u));
    c.ecx = R32(c.esp + 0x14u);
    W32(0x929B2Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x4u));
    W32(0x929B3Cu, c.ecx);
    c.ecx = R32(c.esp + 0x10u);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(0x929B30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(0x929B34u, c.xmm[1].u[0]);
    W32(0x929B44u, c.ecx);
    c.ecx = R32(c.eax + 0xCu);
    Push(c, c.esi);
    c.xmm[1] = c.xmm[0];
    c.esi = 0u;
    ua = c.ecx;
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    W32(0x929B38u, c.xmm[1].u[0]);
    W32(0x929B40u, c.edx);
    W32(0x929B48u, 0x0u);
    if (int32_t(ua) <= 0) goto loc_002B112E;
    Push(c, c.ebx);
    c.ebx = c.edi + 0x8u;
loc_002B1107:
    c.eax = R32(c.ebx);
    if (c.eax == 0) goto loc_002B111C;
    c.eax = R32(c.eax + 0x18u);
    if (c.eax == 0) goto loc_002B111C;
    Push(c, c.eax);
    c.ecx = c.edi;
    CallAt(c, 0x002A9E00, 0x002B111C);
loc_002B111C:
    c.edx = R32(c.edi + 0x194u);
    c.eax = R32(c.edx + 0xCu);
    c.esi = c.esi + 1u;
    c.ebx = c.ebx + 0x4u;
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002B1107;
    c.ebx = Pop(c);
loc_002B112E:
    c.eax = R32(0x929B48u);
    c.esi = Pop(c);
    return Ret(c, 0x14);
loc_002B1137:
    c.eax = 0u;
    return Ret(c, 0x14);
}

// PathNode_IsSentientClaimed (002B12A0): whether a sentient of the teams has claimed a node
void PathNode_IsSentientClaimed(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = 0x4u;
    CallAt(c, 0x001FA570, 0x002B12AC);
    if (c.eax == 0) goto loc_002B12CB;
    c.ecx = R32(c.esp + 0xCu);
    SetLow16(c.esi, uint32_t(R16(c.ecx)));
loc_002B12B7:
    if ((c.esi & 0xFFFF) == uint32_t(R16(c.eax + 0x50u))) goto loc_002B12D0;
    c.edi = 0x4u;
    CallAt(c, 0x001FA510, 0x002B12C7);
    if (c.eax != 0) goto loc_002B12B7;
loc_002B12CB:
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
loc_002B12D0:
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
}

// PathNode_ParseAllScriptKeys (002B99F0): every path node's script keys parsed (in: EDI)
void PathNode_ParseAllScriptKeys(X86Context& c) {
    c.eax = R32(c.edi + 0x194u);
    if (c.eax == 0) goto loc_002B9A29;
    c.ecx = R32(c.eax + 0xCu);
    Push(c, c.esi);
    c.esi = 0u;
    if (int32_t(c.ecx) <= 0) goto loc_002B9A28;
    Push(c, c.ebx);
    c.ebx = c.edi + 0x8u;
loc_002B9A08:
    if (R32(c.ebx) != 0x0u) {
        c.ecx = c.esi;
        c.eax = c.edi;
        CallAt(c, 0x002B0E80, 0x002B9A16);
    }
    c.eax = R32(c.edi + 0x194u);
    c.ecx = R32(c.eax + 0xCu);
    c.esi = c.esi + 1u;
    c.ebx = c.ebx + 0x4u;
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_002B9A08;
    c.ebx = Pop(c);
loc_002B9A28:
    c.esi = Pop(c);
loc_002B9A29:
    return Ret(c);
}

// PathNode_FindLinkTo (002C08C0): (EAX node, stack: node number): the node's link to that node, from its first link
// on, else none (ret 4) (in: EAX, ESI)
void PathNode_FindLinkTo(X86Context& c) {
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x62u)))));
    if (int32_t(c.edx) >= int32_t(c.ecx)) goto loc_002C0942;
    c.ecx = R32(c.esp + 0x4u);
    Push(c, c.esi);
    SetLow16(c.esi, uint32_t(R16(c.ecx)));
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x64u);
    c.ecx = c.edx + c.edx * 2;
    c.ecx = c.edi + c.ecx * 4;
    c.edi = c.edi;
loc_002C08E0:
    if ((c.esi & 0xFFFF) != uint32_t(R16(c.ecx))) {
        c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x62u)))));
        c.edx = c.edx + 1u;
        c.ecx = c.ecx + 0xCu;
        if (int32_t(c.edx) < int32_t(c.edi)) goto loc_002C08E0;
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c, 0x4);
    }
    W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) - 1u));
    if (uint32_t(R8(c.ecx + 0x2u)) == 0) {
        c.edx = c.ecx;
        c.esi = R32(c.edx);
        c.edi = R32(c.edx + 0x4u);
        Push(c, c.ebx);
        c.ebx = R32(c.edx + 0x8u);
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));
        Push(c, c.ebp);
        c.ebp = R32(c.eax + 0x64u);
        c.edx = c.edx + c.edx * 2;
        c.edx = c.ebp + c.edx * 4;
        c.ebp = R32(c.edx);
        W32(c.ecx, c.ebp);
        c.ebp = R32(c.edx + 0x4u);
        W32(c.ecx + 0x4u, c.ebp);
        c.edx = R32(c.edx + 0x8u);
        W32(c.ecx + 0x8u, c.edx);
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x24u)))));
        c.edx = R32(c.eax + 0x64u);
        c.ecx = c.ecx + c.ecx * 2;
        c.ecx = c.edx + c.ecx * 4;
        W32(c.ecx, c.esi);
        W32(c.ecx + 0x4u, c.edi);
        W32(c.ecx + 0x8u, c.ebx);
        W16(c.eax + 0x24u, uint16_t(uint32_t(R16(c.eax + 0x24u)) + 1u));
        c.ebp = Pop(c);
        c.ebx = Pop(c);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_002C0942:
    return Ret(c, 0x4);
}

// PathNode_ResolveAnimScripts (002C0950): a path node's anim script names resolved (in: EAX, ECX)
void PathNode_ResolveAnimScripts(X86Context& c) {
    c.esp = c.esp - 0x80u;
    Push(c, c.ebx);
    c.ebx = R32(c.eax + c.ecx * 4 + 0x8u);
    c.ecx = R32(c.ebx + 0x4u);
    c.eax = R32(c.ebx + 0x10u);
    Push(c, c.ebp);
    c.ebp = 0u;
    if (int32_t(c.ecx) <= 0) goto loc_002C09C5;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax + 0x3Cu;
    c.ecx = c.ecx;
loc_002C0970:
    c.eax = R32(c.edi);
    if (c.eax == 0) goto loc_002C09B5;
    if (c.eax != 0) {
        c.esi = c.eax + 0x6u;
        goto loc_002C0981;
    }
    c.esi = 0u;
loc_002C0981:
    c.edx = c.esi;
    CallAt(c, 0x00292FE0, 0x002C0988);
    c.edx = 0x927170u;
    c.ecx = 0u;
loc_002C0990:
    if (c.eax == R32(c.edx)) goto loc_002C09CE;
    c.ecx = c.ecx + 1u;
    c.edx = c.edx + 0x8u;
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_002C0990;
    Push(c, c.esi);
    c.edx = c.esp + 0x14u;
    Push(c, 0x832320u);
    Push(c, c.edx);
    CallAt(c, 0x001EE901, 0x002C09AD);
    c.esp = c.esp + 0xCu;
    c.edx = 0u;
loc_002C09B2:
    W32(c.edi + 0x4u, c.edx);
loc_002C09B5:
    c.eax = R32(c.ebx + 0x4u);
    c.ebp = c.ebp + 1u;
    c.edi = c.edi + 0x80u;
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002C0970;
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_002C09C5:
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x80u;
    return Ret(c);
loc_002C09CE:
    c.edx = R32(c.edx + 0x4u);
    goto loc_002C09B2;
}

// Path_ConnectPathsForEntity (002C5EF0): the path links an entity blocked connected again (in: EAX, ECX, ESI, EBP)
void Path_ConnectPathsForEntity(X86Context& c) {
    uint32_t ua = 0;
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x410u)));
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x2A4u);
    c.edi = c.edi | 0x4000u;
    ua = (c.ecx & 0xFFFF);
    W32(c.eax + 0x2A4u, c.edi);
    if (ua == 0) goto loc_002C5FED;
    W16(c.eax + 0x410u, uint16_t(0x0u));
    c.edx = R32(c.esi + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    c.eax = (c.ecx & 0xFFFF);
    c.eax = c.eax << 3u;
    c.edi = uint32_t(R16(c.edx + c.eax * 1 + 0x4u));
    W16(c.edx + c.edi * 8 + 0x6u, uint16_t(0x0u));
    c.edx = R32(c.esi + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    c.edi = uint32_t(R16(c.edx + 0x4u));
    W16(c.edx + c.edi * 8 + 0x6u, uint16_t((c.ecx & 0xFFFF)));
    c.edx = R32(c.esi + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    SetLow16(c.edi, uint32_t(R16(c.edx + 0x4u)));
    Push(c, c.ebp);
    SetLow16(c.ebp, uint32_t(R16(c.edx + c.eax * 1 + 0x4u)));
    W16(c.edx + 0x4u, uint16_t((c.ebp & 0xFFFF)));
    c.edx = R32(c.esi + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    W16(c.edx + c.eax * 1 + 0x4u, uint16_t((c.edi & 0xFFFF)));
    c.edi = c.edi;
loc_002C5F70:
    c.eax = R32(c.esi + 0x194u);
    c.edi = (c.ecx & 0xFFFF);
    c.ecx = R32(c.eax + 0x10u);
    c.edi = c.edi << 3u;
    c.eax = 0u;
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.edi * 1)));
    c.edx = c.ecx + c.edi * 1;
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);
    c.eax = c.eax - 1u;
    c.ecx = (c.eax & 0xFFFF);
    c.eax = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.eax == 0) goto loc_002C5FD9;
    SetLow16(c.eax, uint32_t(R16(c.edx)));
    if ((c.eax & 0xFFFF) != 0) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_002C5FAA;
    }
    c.eax = 0u;
    goto loc_002C5FD0;
loc_002C5FAA:
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) {
        c.eax = 0u;
        goto loc_002C5FD0;
    }
    c.ebp = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.ebp;
loc_002C5FD0:
    c.edx = c.edx + 0x2u;
    Push(c, c.edx);
    CallAt(c, 0x002C08C0, 0x002C5FD9);
loc_002C5FD9:
    c.edx = R32(c.esi + 0x194u);
    c.eax = R32(c.edx + 0x10u);
    SetLow16(c.ecx, uint32_t(R16(c.eax + c.edi * 1 + 0x6u)));
    if ((c.ecx & 0xFFFF) != 0) goto loc_002C5F70;
    c.ebp = Pop(c);
loc_002C5FED:
    c.edi = Pop(c);
    return Ret(c);
}

// PathNode_ResolveAllAnimScripts (002C5FF0): every path node's anim script names resolved (in: EDI)
void PathNode_ResolveAllAnimScripts(X86Context& c) {
    c.eax = R32(c.edi + 0x194u);
    if (c.eax == 0) goto loc_002C6029;
    c.ecx = R32(c.eax + 0xCu);
    Push(c, c.esi);
    c.esi = 0u;
    if (int32_t(c.ecx) <= 0) goto loc_002C6028;
    Push(c, c.ebx);
    c.ebx = c.edi + 0x8u;
loc_002C6008:
    if (R32(c.ebx) != 0x0u) {
        c.ecx = c.esi;
        c.eax = c.edi;
        CallAt(c, 0x002C0950, 0x002C6016);
    }
    c.eax = R32(c.edi + 0x194u);
    c.ecx = R32(c.eax + 0xCu);
    c.esi = c.esi + 1u;
    c.ebx = c.ebx + 0x4u;
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_002C6008;
    c.ebx = Pop(c);
loc_002C6028:
    c.esi = Pop(c);
loc_002C6029:
    return Ret(c);
}

// Path_DisconnectAllEntities (002E9120): the paths through every entity cut
void Path_DisconnectAllEntities(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x97D36Cu);
    c.esi = 0x97D370u;
    c.edi = c.edi * 4 + 0x97D370u;
    if (c.edi == c.esi) goto loc_002E9161;
loc_002E9138:
    c.eax = R32(c.esi);
    if (c.eax == 0) goto loc_002E915A;
    c.ecx = R32(c.eax + 0x2A4u);
    if ((((c.ecx >> 8) & 0xFF) & 0x10u) == 0) goto loc_002E915A;
    if ((((c.ecx >> 8) & 0xFF) & 0x20u) == 0) goto loc_002E915A;
    Push(c, c.eax);
    c.eax = R32(0x95F4F4u);
    Push(c, c.eax);
    CallAt(c, 0x002E8EF0, 0x002E915A);
loc_002E915A:
    c.esi = c.esi + 0x4u;
    if (c.esi != c.edi) goto loc_002E9138;
loc_002E9161:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00204930) { decomp::Actor_Pain(ctx); }
DECOMP_FUNC(00205B20) { decomp::BadPlace_Alloc(ctx); }
DECOMP_FUNC(00205DD0) { decomp::Actor_UpdateAnimScript(ctx); }
DECOMP_FUNC(0020FD20) { decomp::Actor_MeleeAttack(ctx); }
DECOMP_FUNC(00218EE0) { decomp::Path_StartAwayFromGrenadeInsidePlanes(ctx); }
DECOMP_FUNC(00219180) { decomp::Path_RouteBetweenInsidePlanes(ctx); }
DECOMP_FUNC(0021AE00) { decomp::Actor_Grenade_Flee(ctx); }
DECOMP_FUNC(0021F920) { decomp::Actor_Exposed_ReacquirePathTrim(ctx); }
DECOMP_FUNC(002B0600) { decomp::PathNode_ReleaseClaimsBy(ctx); }
DECOMP_FUNC(002B0760) { decomp::PathNode_First(ctx); }
DECOMP_FUNC(002B07E0) { decomp::PathNode_FindSortedIndex(ctx); }
DECOMP_FUNC(002B0B90) { decomp::PathNode_ResetAllRuntimeState(ctx); }
DECOMP_FUNC(002B0DD0) { decomp::PathNodeBlock_ResetLinkState(ctx); }
DECOMP_FUNC(002B1060) { decomp::PathNode_ListInCylinder(ctx); }
DECOMP_FUNC(002B12A0) { decomp::PathNode_IsSentientClaimed(ctx); }
DECOMP_FUNC(002B99F0) { decomp::PathNode_ParseAllScriptKeys(ctx); }
DECOMP_FUNC(002C08C0) { decomp::PathNode_FindLinkTo(ctx); }
DECOMP_FUNC(002C0950) { decomp::PathNode_ResolveAnimScripts(ctx); }
DECOMP_FUNC(002C5EF0) { decomp::Path_ConnectPathsForEntity(ctx); }
DECOMP_FUNC(002C5FF0) { decomp::PathNode_ResolveAllAnimScripts(ctx); }
DECOMP_FUNC(002E9120) { decomp::Path_DisconnectAllEntities(ctx); }

// ---- from g_mid_small4.cpp ----
// Mid-sized actor, game entity, vehicle, weapon, path node and localisation functions with drafts complete in 0x200000-0x2F3FFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_mid_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Actor_Free (00206360): an actor freed: its claims, path, anims, turret and sentient released and its slot cleared
// (in: EAX)
void Actor_Free(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.eax;
    c.ebx = R32(c.esi);
    Push(c, c.edi);
    CallAt(c, 0x00205EF0, 0x0020636C);
    c.edi = c.esi;
    CallAt(c, 0x00202C40, 0x00206373);
    c.eax = R32(c.esi + 0x1310u);
    c.edi = 0u;
    if (c.eax == c.edi) goto loc_002063A0;
    if (R32(c.eax + 0x378u) != c.ebx) goto loc_002063A0;
    if ((uint32_t(R8(c.eax + 0xD4u)) & 0x1u) == 0) goto loc_002063A0;
    Push(c, c.edi);
    Push(c, c.eax);
    CallAt(c, 0x002BE420, 0x00206397);
    c.esp = c.esp + 0x8u;
    W32(c.esi + 0x1310u, c.edi);
loc_002063A0:
    c.edx = R32(c.ebx + 0x224u);
    c.ecx = 0x985384u;
    Push(c, c.ebp);
    c.esp = c.esp;
loc_002063B0:
    c.eax = R32(c.ecx);
    if (c.eax == c.edi) goto loc_002063FC;
    if (int32_t(R32(c.eax + 0x1360u)) < int32_t(c.edi)) goto loc_002063FC;
    if (R32(c.eax + 0x74Cu) == c.edx) {
        W32(c.eax + 0x74Cu, c.edi);
    }
    if (R32(c.eax + 0x39Cu) == c.edx) {
        W32(c.eax + 0x39Cu, c.edi);
    }
    if (R32(c.eax + 0x1390u) == c.ebx) {
        W32(c.eax + 0x1390u, c.edi);
    }
    if (R32(c.eax + 0x7C8u) != c.esi) goto loc_002063FC;
    W32(c.eax + 0x7C8u, c.edi);
    W32(c.eax + 0x7CCu, c.edi);
loc_002063FC:
    c.ecx = c.ecx + 0x4u;
    if (int32_t(c.ecx) < int32_t(0x985404u)) goto loc_002063B0;
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x00200B50, 0x00206410);
    W32(c.ebx + 0x240u, c.edi);
    c.ebp = R32(c.esi + 0x4u);
    c.edx = R32(c.ebp);
    CallAt(c, 0x002B7780, 0x00206421);
    Push(c, c.ebp);
    CallAt(c, 0x00200B50, 0x00206427);
    c.ecx = R32(c.ebp);
    c.esp = c.esp + 0x8u;
    W32(c.ecx + 0x244u, c.edi);
    c.ebx = 0x82FDC4u;
loc_00206438:
    if (R32(c.ebx) == 0x10u) {
        c.edi = R32(c.ebx - 0x4u);
        c.ecx = R32(c.edi + c.ebp * 1);
        c.edi = c.edi + c.ebp;
        if (c.ecx != 0) {
            CallAt(c, 0x0011D5B0, 0x0020644E);
            W32(c.edi, 0x0u);
        }
        c.edi = 0u;
    }
    c.eax = R32(c.ebx + 0x8u);
    c.ebx = c.ebx + 0x8u;
    if (c.eax != c.edi) goto loc_00206438;
    c.eax = R32(0x95F420u);
    c.eax = c.eax - 1u;
    W32(c.ebp + 0x5Cu, c.eax);
    W32(0x95F420u, c.eax);
    W32(c.esi + 0x4u, c.edi);
    c.ebx = 0x82FB74u;
    c.ebp = Pop(c);
loc_00206477:
    if (R32(c.ebx) == 0x10u) {
        c.edi = R32(c.ebx - 0x4u);
        c.ecx = R32(c.edi + c.esi * 1);
        c.edi = c.edi + c.esi;
        if (c.ecx != 0) {
            CallAt(c, 0x0011D5B0, 0x0020648D);
            W32(c.edi, 0x0u);
        }
        c.edi = 0u;
    }
    c.eax = R32(c.ebx + 0x8u);
    c.ebx = c.ebx + 0x8u;
    if (c.eax != c.edi) goto loc_00206477;
    c.ecx = c.esi + 0x138Cu;
    CallAt(c, 0x0011D640, 0x002064AA);
    c.ecx = c.esi + 0x1388u;
    CallAt(c, 0x0011D640, 0x002064B5);
    c.ecx = c.esi + 0x1384u;
    CallAt(c, 0x0011D640, 0x002064C0);
    c.ecx = c.esi + 0x1320u;
    CallAt(c, 0x0011D640, 0x002064CB);
    c.ecx = c.esi + 0xF8u;
    CallAt(c, 0x0011D640, 0x002064D6);
    c.ecx = c.esi + 0xECu;
    CallAt(c, 0x0011D640, 0x002064E1);
    c.ecx = c.esi + 0xC8u;
    CallAt(c, 0x0011D640, 0x002064EC);
    c.eax = R32(0x95F44Cu);
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x1382u)))));
    c.ecx = R32(0x95F638u);
    c.eax = c.eax - 1u;
    W32(c.esi + 0x1360u, c.eax);
    W32(0x95F44Cu, c.eax);
    W32(c.edx * 4 + 0x985384u, c.edi);
    c.eax = R32(c.esi);
    c.eax = R32(c.eax + 0x220u);
    if (c.eax == 0xFFFFFFFFu) {
        c.eax = R32(c.ecx + 0x34u);
        if (c.eax == 0xFFFFFFFFu) goto loc_00206543;
    }
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00206535;
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_00206535;
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);
    goto loc_00206537;
loc_00206535:
    c.eax = 0u;
loc_00206537:
    Push(c, c.esi);
    c.ecx = c.eax;
    CallAt(c, 0x0028BFC0, 0x0020653F);
    if ((c.eax & 0xFF) != 0) goto loc_0020654C;
loc_00206543:
    Push(c, c.esi);
    CallAt(c, 0x000428D0, 0x00206549);
    c.esp = c.esp + 0x4u;
loc_0020654C:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Sentient_CachedNearestNode (002095C0): the sentient's nearest path node, found again only when it has moved or the
// cache is old (in: EDI, EAX)
void Sentient_CachedNearestNode(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x5Au)));
    c.esp = c.esp - 0x210u;
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x224u);
    Push(c, c.esi);
    if (ua == 0) goto loc_002095F6;
    c.esi = c.edi + 0x58u;
    c.eax = c.esi;
    CallAt(c, 0x00014480, 0x002095E0);
    if ((c.eax & 0xFF) == 0) goto loc_002095F6;
    c.eax = c.esi;
    CallAt(c, 0x002B9F90, 0x002095EB);
    if (uint32_t(R16(c.eax + 0x24u)) != 0x0u) goto loc_002096AA;
loc_002095F6:
    c.eax = R32(c.edi);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    c.ecx = R32(c.esp + 0x230u);
    ua = c.ecx;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x144u));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.eax + 0x148u));
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    c.eax = 0xFFFFFFFEu;
    if (ua != 0) {
        c.eax = 0xFFFEFFFEu;
    }
    c.edx = R32(c.esp + 0x224u);
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x224u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x224u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x238u);
    Push(c, c.edx);
    Push(c, c.ecx);
    c.edx = c.esp + 0x2Cu;
    Push(c, c.edx);
    c.ecx = 0x40u;
    c.esi = c.esp + 0x24u;
    W32(0x8DB4A0u, c.ebx);
    CallAt(c, 0x002EA820, 0x00209675);
    c.esp = c.esp + 0x18u;
    ua = c.eax;
    W32(0x8DB4A0u, c.ebx);
    SetLow8(c.ecx, 0x1u);
    if (ua != 0) {
        SetLow16(c.eax, uint32_t(R16(c.eax)));
        W16(c.edi + 0x58u, uint16_t((c.eax & 0xFFFF)));
        W8(c.edi + 0x5Bu, uint8_t(0x0u));
        goto loc_002096A7;
    }
    c.eax = R32(c.esp + 0x8u);
    if (c.eax != 0) {
        c.edx = R32(c.esp + 0x18u);
        SetLow16(c.eax, uint32_t(R16(c.edx)));
        W16(c.edi + 0x58u, uint16_t((c.eax & 0xFFFF)));
    }
    W8(c.edi + 0x5Bu, uint8_t((c.ecx & 0xFF)));
loc_002096A7:
    W8(c.edi + 0x5Au, uint8_t((c.ecx & 0xFF)));
loc_002096AA:
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x58u)));
    ua = (c.eax & 0xFFFF);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    if (ua == 0) goto loc_002096D6;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002096D6;
    c.edx = R32(0x95F4F4u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edx + c.ecx * 4 + 0x8u);
    if (c.ecx != 0) goto loc_002096E1;
loc_002096D6:
    c.eax = 0u;
    c.esp = c.esp + 0x210u;
    return Ret(c, 0x18);
loc_002096E1:
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    c.esp = c.esp + 0x210u;
    return Ret(c, 0x18);
}

// Actor_CanSeePointFromBounds (00209FC0): whether the actor sees a point from the corners of its bounds (in: EAX,
// EBX)
void Actor_CanSeePointFromBounds(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x34u;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.ebp + 0x8u);
    LoadSS(c, 0, R32(c.edi));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);
    LoadSS(c, 1, R32(c.edi + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x4u);
    LoadSS(c, 2, R32(c.edi + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x8u);
    c.xmm[3] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];
    c.xmm[0] = c.xmm[1];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];
    c.xmm[0] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(0x83F1C4u);
    if (c.xmm[3].f[0] > F(0x985FD0u)) goto loc_0020A124;
    c.esi = 0u;
    W32(c.esp + 0xCu, c.esi);
    goto loc_0020A030;
loc_0020A027:
    c.eax = R32(c.ebp + 0x8u);
    c.ebx = c.ebx;
loc_0020A030:
    LoadSS(c, 0, R32(0x98A560u));
    LoadSS(c, 1, R32(0x98A550u));
    c.ecx = R32(0x82E294u);
    c.edx = R32(0x82E298u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x830F80u);
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax);
    c.ebx = R32(0x82E29Cu);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x98A564u));
    W32(c.esp + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x98A554u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x830F84u);
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + 0x4u);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x98A568u));
    W32(c.esp + 0x34u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(0x98A558u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x830F88u);
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.eax + 0x8u);
    c.eax = R32(0x82E290u);
    Push(c, 0x0u);
    W32(c.esp + 0x24u, c.eax);
    W32(c.esp + 0x14u, c.eax);
    c.eax = R32(c.ebp + 0x10u);
    Push(c, 0x1u);
    Push(c, c.eax);
    W32(c.esp + 0x30u, c.ecx);
    W32(c.esp + 0x20u, c.ecx);
    c.ecx = R32(c.ebp + 0xCu);
    W32(c.esp + 0x34u, c.edx);
    W32(c.esp + 0x24u, c.edx);
    Push(c, c.ecx);
    c.edx = c.esp + 0x20u;
    Push(c, c.edx);
    c.eax = c.esp + 0x20u;
    W32(c.esp + 0x40u, c.ebx);
    W32(c.esp + 0x30u, c.ebx);
    Push(c, c.eax);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    c.eax = c.esp + 0x48u;
    c.ebx = c.esp + 0x38u;
    W32(c.esp + 0x50u, c.xmm[1].u[0]);
    CallAt(c, 0x002E9840, 0x0020A10A);
    c.eax = R32(c.esp + 0x24u);
    c.esp = c.esp + 0x18u;
    if (c.eax == 0) goto loc_0020A12D;
    c.esi = c.esi + 0xCu;
    if (c.esi < 0x84u) goto loc_0020A027;
loc_0020A124:
    c.eax = 0u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
loc_0020A12D:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Actor_DropToFloor (0020E5A0): the actor dropped to the floor under it by a trace (in: ESI)
void Actor_DropToFloor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x7Cu;
    Push(c, c.ebx);
    c.ebx = c.esi + 0x140u;
    c.eax = c.ebx;
    c.ecx = R32(c.eax);
    c.edx = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.ecx);
    c.ecx = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.edx);
    c.edx = R32(c.eax + 0xCu);
    W32(c.esp + 0x1Cu, c.edx);
    c.edx = c.esp + 0x10u;
    W32(c.esp + 0x18u, c.ecx);
    CallAt(c, 0x0023CC80, 0x0020E5D6);
    ua = c.eax;
    W32(c.esi + 0x458u, c.eax);
    if (int32_t(ua) < 0) {
        LoadSS(c, 0, R32(c.esp + 0x18u));
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB5Cu);
        W32(c.esp + 0x18u, c.xmm[0].u[0]);
        CallAt(c, 0x0023CC80, 0x0020E5F9);
        W32(c.esi + 0x458u, c.eax);
    }
    c.eax = R32(0x95BF0Cu);
    if (c.eax == 0) {
        c.eax = R32(c.esi + 0x458u);
        if (int32_t(c.eax) < 0) goto loc_0020E75D;
        c.ecx = R32(0x95F6B8u);
        if (c.eax >= R32(c.ecx + 0x18u)) {
            c.eax = 0u;
        }
        c.ecx = R32(c.ecx + 0x1Cu);
        c.eax = c.eax + c.eax * 4;
        c.eax = c.eax << 4u;
        c.edx = R32(c.eax + c.ecx * 1 + 0x3Cu);
        SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);
        if ((c.eax & 0xFF) == 0) goto loc_0020E75D;
    }
    LoadSS(c, 0, R32(c.ebx));
    W32(c.esp + 0x30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x144u));
    W32(c.esp + 0x34u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x148u));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(0x83EB20u);
    W32(c.esi + 0x148u, c.xmm[1].u[0]);
    c.eax = R32(0x98A564u);
    c.ecx = R32(0x98A568u);
    c.edx = R32(0x98A560u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBE8u);
    W32(c.esp + 0x24u, c.eax);
    c.eax = R32(0x98A550u);
    W32(c.esp + 0x10u, c.eax);
    c.eax = R32(0x98A55Cu);
    W32(c.esp + 0x1Cu, c.eax);
    c.eax = 0u;
    Push(c, c.eax);
    Push(c, c.eax);
    Push(c, c.eax);
    Push(c, c.eax);
    W32(c.esp + 0x38u, c.ecx);
    c.ecx = R32(0x98A554u);
    W32(c.esp + 0x30u, c.edx);
    c.edx = R32(0x98A56Cu);
    Push(c, 0x1u);
    W32(c.esp + 0x40u, c.edx);
    c.edx = R32(0x98A558u);
    W32(c.esp + 0x28u, c.ecx);
    c.ecx = R32(0x8FF058u);
    Push(c, c.ecx);
    Push(c, c.eax);
    W32(c.esp + 0x34u, c.edx);
    c.edx = c.esp + 0x4Cu;
    Push(c, c.edx);
    c.eax = c.esp + 0x30u;
    W32(c.esp + 0x58u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(0x98A550u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x98A560u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x48u);
    Push(c, c.eax);
    c.ecx = c.esp + 0x44u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x68u;
    Push(c, c.edx);
    W32(c.esp + 0x44u, c.xmm[0].u[0]);
    CallAt(c, 0x002E9AF0, 0x0020E710);
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xA9u)));
    c.esp = c.esp + 0x2Cu;
    if ((c.eax & 0xFF) != 0) {
        c.eax = 0x1u;
        c.ebx = Pop(c);
        c.esp = c.ebp;
        c.ebp = Pop(c);
        return Ret(c);
    }
    LoadSS(c, 0, R32(0x83EB20u));
    if (!(c.xmm[0].f[0] > F(c.esp + 0x60u))) goto loc_0020E75D;
    LoadSS(c, 0, R32(c.esp + 0x40u));
    W32(c.ebx, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x44u));
    W32(c.esi + 0x144u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x48u));
    W32(c.esi + 0x148u, c.xmm[0].u[0]);
loc_0020E75D:
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Sentient_UpdateGoalEntity (00210AC0): the sentient's goal moved to its goal entity's position when it has moved
// (in: EAX)
void Sentient_UpdateGoalEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x18u;
    Push(c, c.ebx);
    c.ebx = c.eax;
    c.eax = R32(c.ebx + 0x8u);
    Push(c, c.edi);
    c.edi = 0u;
    if (c.eax == c.edi) goto loc_00210BE4;
    c.edx = R32(c.eax + 0x244u);
    ua = c.edx; ub = c.edi;
    c.ecx = R32(c.ebx);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0x240u);
    if (ua == ub) goto loc_00210B77;
    if (c.esi == c.edi) goto loc_00210B77;
    c.ebp = R32(c.ebx + 0x4u);
    c.edx = R32(c.edx + 0x4u);
    W32(c.esp + 0x14u, c.edi);
    W32(c.esp + 0x18u, 0x2u);
    W32(c.esp + 0x1Cu, 0x1u);
    W32(c.esp + 0x20u, c.edi);
    W32(c.esp + 0x24u, c.edi);
    if (c.edx == R32(c.esp + c.ebp * 4 + 0x14u)) goto loc_00210B77;
    c.edx = R32(c.esi + 0x7B0u);
    c.esi = R32(c.esi + 0x7B4u);
    if (int32_t(c.edx) > int32_t(c.esi)) goto loc_00210B77;
    if (c.ebp != 0x4u) {
        Push(c, c.esi);
        Push(c, c.edx);
        c.esi = c.ebx;
        CallAt(c, 0x0020E770, 0x00210B3A);
    }
    c.esi = c.ebx + 0x50u;
    c.eax = c.esi;
    CallAt(c, 0x00014480, 0x00210B44);
    if ((c.eax & 0xFF) == 0) goto loc_00210BAF;
    c.eax = c.esi;
    CallAt(c, 0x002B9F90, 0x00210B4F);
    c.eax = R32(c.eax + 0x44u);
    W32(c.ebx + 0xCu, c.eax);
    c.eax = c.esi;
    CallAt(c, 0x002B9F90, 0x00210B5C);
    c.ecx = R32(c.eax + 0x48u);
    c.eax = c.esi;
    W32(c.ebx + 0x10u, c.ecx);
    CallAt(c, 0x002B9F90, 0x00210B69);
    c.edx = R32(c.eax + 0x4Cu);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.edi = Pop(c);
    W32(c.ebx + 0x14u, c.edx);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
loc_00210B77:
    c.edx = R32(c.eax + 0x23Cu);
    ua = c.edx; ub = c.edi;
    W16(c.esp + 0x10u, uint16_t((c.edi & 0xFFFF)));
    if (ua == ub) goto loc_00210BB7;
    c.ecx = c.edx;
    c.edx = R32(c.ecx);
    W32(c.ebx + 0xCu, c.edx);
    c.ecx = R32(c.eax + 0x23Cu);
    c.edx = R32(c.ecx + 0x4u);
    W32(c.ebx + 0x10u, c.edx);
    c.eax = R32(c.eax + 0x23Cu);
    c.edx = R32(c.esp + 0x10u);
    c.ecx = R32(c.eax + 0x8u);
    Push(c, c.edx);
    W32(c.ebx + 0x14u, c.ecx);
    CallAt(c, 0x00200A00, 0x00210BAF);
loc_00210BAF:
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
loc_00210BB7:
    c.eax = R32(c.ecx + 0x140u);
    W32(c.ebx + 0xCu, c.eax);
    c.edx = R32(c.ecx + 0x144u);
    W32(c.ebx + 0x10u, c.edx);
    c.eax = R32(c.ecx + 0x148u);
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.ecx);
    W32(c.ebx + 0x14u, c.eax);
    CallAt(c, 0x00200A00, 0x00210BDC);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
loc_00210BE4:
    W16(c.esp + 0x8u, uint16_t((c.edi & 0xFFFF)));
    c.edx = R32(c.esp + 0x8u);
    Push(c, c.edx);
    CallAt(c, 0x00200A00, 0x00210BF3);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// Actor_CheckGrenadeThrow (002117C0): whether the actor throws a grenade at its enemy now
void Actor_CheckGrenadeThrow(X86Context& c) {
    c.esp = c.esp - 0x18u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x20u);
    c.eax = R32(c.ebp + 0x4u);
    c.ecx = R32(c.eax + 0x3Cu);
    if (c.ecx == 0) goto loc_002117F0;
    c.xmm[0] = X86Xmm{};
    if (c.xmm[0].f[0] >= F(0x94D450u)) goto loc_002117F0;
    c.eax = R32(c.ebp + 0x1310u);
    if (c.eax == 0) goto loc_00211802;
    c.eax = R32(c.esp + 0x38u);
    if (c.eax != 0) goto loc_00211802;
loc_002117F0:
    c.ecx = c.esp + 0x2Cu;
    CallAt(c, 0x0011D640, 0x002117F9);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c, 0x1C);
loc_00211802:
    c.eax = R32(c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    LoadSS(c, 1, R32(c.eax + 0x144u));
    LoadSS(c, 2, R32(c.eax + 0x148u));
    Push(c, c.ebx);
    c.eax = c.esp + 0x14u;
    CallAt(c, 0x001FDFD0, 0x00211826);
    LoadSS(c, 3, R32(c.esp + 0x14u));
    c.ecx = R32(c.ebp + 0x131Cu);
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.esp + 0x18u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    Push(c, c.ebp);
    c.ebx = c.esp + 0xCu;
    W32(c.esp + 0xCu, c.xmm[3].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    CallAt(c, 0x001FF030, 0x00211866);
    if (c.eax == 0) {
        c.ecx = c.esp + 0x30u;
        CallAt(c, 0x0011D640, 0x00211873);
        c.ebx = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0x18u;
        return Ret(c, 0x1C);
    }
    c.edx = R32(c.esp + 0x28u);
    c.ebx = R32(c.esp + 0x2Cu);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x38u);
    Push(c, c.edi);
    c.ecx = c.esp + 0x1Cu;
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edi = c.esp + 0x18u;
    CallAt(c, 0x001FF110, 0x0021189A);
    c.eax = c.esp + 0x38u;
    Push(c, 0x984B90u);
    Push(c, c.eax);
    CallAt(c, 0x0011D820, 0x002118A9);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) != 0) {
        c.ecx = R32(c.esp + 0x40u);
        Push(c, c.ebp);
        c.edx = c.esp + 0x20u;
        c.eax = c.esi;
        CallAt(c, 0x0020FB40, 0x002118C0);
        goto loc_002118EC;
    }
    c.ecx = c.esp + 0x38u;
    Push(c, 0x984B94u);
    Push(c, c.ecx);
    CallAt(c, 0x0011D820, 0x002118D1);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) == 0) goto loc_0021191C;
    c.edx = R32(c.esp + 0x40u);
    Push(c, c.ebp);
    c.esi = 0u;
loc_002118DF:
    c.eax = R32(c.esp + 0x40u);
    c.ecx = c.esp + 0x20u;
    CallAt(c, 0x0020FC20, 0x002118EC);
loc_002118EC:
    c.esi = c.eax;
    if (c.esi != 0) goto loc_00211907;
loc_002118F2:
    c.eax = R32(c.esp + 0x40u);
    c.esi = R32(c.esp + 0x3Cu);
    Push(c, c.eax);
    Push(c, c.ebp);
    c.edi = c.esp + 0x24u;
    CallAt(c, 0x0020F860, 0x00211905);
    c.esi = c.eax;
loc_00211907:
    c.ecx = c.esp + 0x38u;
    CallAt(c, 0x0011D640, 0x00211910);
    c.edi = Pop(c);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c, 0x1C);
loc_0021191C:
    c.edx = c.esp + 0x38u;
    Push(c, 0x984B88u);
    Push(c, c.edx);
    CallAt(c, 0x0011D820, 0x0021192B);
    c.esp = c.esp + 0x8u;
    if ((c.eax & 0xFF) != 0) {
        c.edx = R32(c.esp + 0x40u);
        Push(c, c.ebp);
        c.esi = 0x1u;
        goto loc_002118DF;
    }
    c.eax = R32(c.esp + 0x38u);
    if (c.eax != 0) {
        c.eax = c.eax + 0x6u;
        Push(c, c.eax);
        Push(c, 0x83D068u);
        CallAt(c, 0x002A93D0, 0x00211954);
        c.esp = c.esp + 0x8u;
        goto loc_002118F2;
    }
    c.eax = 0u;
    Push(c, c.eax);
    Push(c, 0x83D068u);
    CallAt(c, 0x002A93D0, 0x00211966);
    c.esp = c.esp + 0x8u;
    goto loc_002118F2;
}

// Actor_BecomeCorpse (002133A0): the dead actor turned into a corpse entity (in: EAX)
void Actor_BecomeCorpse(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x240u);
    c.ecx = R32(c.eax + 0x19Cu);
    c.ebp = 0u;
    ua = c.ecx; ub = c.ebp;
    Push(c, c.edi);
    if (ua == ub) goto loc_002133EA;
    if (R32(c.eax + 0x198u) != c.ebp) goto loc_002133EA;
    c.edx = R32(c.eax + 0x1A0u);
    if (c.edx == c.ebp) goto loc_002135B8;
    if (int32_t(c.edx) >= int32_t(c.ebp)) goto loc_002135A8;
    c.ecx = c.ecx - c.edx;
    if (int32_t(c.ecx) >= int32_t(R32(0x98540Cu))) goto loc_002135B8;
    W32(c.eax + 0x19Cu, c.ebp);
loc_002133EA:
    c.ecx = 0u;
loc_002133EC:
    ua = c.ecx; ub = c.ebp;
    c.edx = R32(c.eax + 0x19Cu);
    W32(c.esp + 0x14u, c.edx);
    c.edx = R32(c.eax + 0x1A0u);
    W32(c.esp + 0x18u, c.edx);
    c.edx = R32(c.eax + 0x1A4u);
    W32(c.esp + 0x1Cu, c.edx);
    c.edx = R32(c.eax + 0x1A8u);
    W32(c.esp + 0x20u, c.edx);
    c.edx = R32(c.eax + 0x1ACu);
    Push(c, c.ebx);
    c.ebx = R32(c.eax + 0x198u);
    W32(c.esp + 0x28u, c.edx);
    c.edi = 0x8u;
    if (ua != ub) goto loc_00213446;
    if (R32(c.eax + 0x278u) == c.edi) goto loc_00213446;
    ua = R32(c.esi + 0x3CCu); ub = c.ebp;
    W32(c.esp + 0x10u, 0x1u);
    if (ua == ub) goto loc_0021344A;
loc_00213446:
    W32(c.esp + 0x10u, c.ebp);
loc_0021344A:
    CallAt(c, 0x00206360, 0x0021344F);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x32Cu, 0x1u);
    W32(c.esi + 0x330u, c.ebp);
    W32(c.esi + 0x334u, c.ebp);
    W32(c.esi + 0x338u, c.ebp);
    W32(c.esi + 0x33Cu, c.ebp);
    W32(c.esi + 0x340u, c.ebp);
    W32(c.esi + 0x344u, c.ebp);
    W32(c.esi + 0x348u, 0x2u);
    W32(c.esi + 0x34Cu, c.ebp);
    W32(c.esi + 0x134u, 0x4000000u);
    W8(c.esi, uint8_t(0xDu));
    W32(c.esi + 0x2A8u, 0x820011u);
    W8(c.esi + 0x294u, uint8_t(0x1u));
    c.eax = R32(c.esi + 0x140u);
    W32(c.esi + 0x20u, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.esi + 0x24u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    W32(c.esi + 0x14u, c.ebp);
    W32(c.esi + 0x28u, c.edx);
    W32(c.esi + 0x18u, c.ebp);
    W32(c.esi + 0x1Cu, c.ebp);
    W32(c.esi + 0x34u, c.xmm[0].u[0]);
    W32(c.esi + 0x30u, c.xmm[0].u[0]);
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);
    c.eax = R32(c.esi + 0x140u);
    W32(c.esi + 0x140u, c.eax);
    c.ecx = R32(c.esi + 0x144u);
    W32(c.esi + 0x144u, c.ecx);
    c.edx = R32(c.esi + 0x148u);
    W32(c.esi + 0x148u, c.edx);
    W32(c.esi + 0x14u, c.edi);
    CallAt(c, 0x00204C70, 0x0021350D);
    c.ecx = R32(0x97A684u);
    c.edi = c.eax;
    c.eax = R32(c.esi + 0x224u);
    c.edi = uint32_t(int32_t(c.edi) * int32_t(0x1Cu));
    c.edi = c.edi + 0x9881C8u;
    Push(c, c.ecx);
    W32(c.edi, c.eax);
    CallAt(c, 0x002B75C0, 0x0021352C);
    Push(c, c.esi);
    CallAt(c, 0x002E8BE0, 0x00213532);
    c.ecx = R32(c.esp + 0x1Cu);
    c.eax = c.edi + 0x4u;
    c.edx = c.eax;
    W32(c.edx, c.ebx);
    W32(c.edx + 0x4u, c.ecx);
    c.ecx = R32(c.esp + 0x20u);
    W32(c.edx + 0x8u, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    W32(c.edx + 0xCu, c.ecx);
    c.ecx = R32(c.esp + 0x28u);
    W32(c.edx + 0x10u, c.ecx);
    c.ecx = R32(c.esp + 0x2Cu);
    W32(c.edx + 0x14u, c.ecx);
    c.ecx = R32(c.esp + 0x14u);
    c.esp = c.esp + 0x4u;
    ua = c.ecx; ub = c.ebp;
    c.ebx = Pop(c);
    if (ua != ub) {
        if (R32(c.eax) == c.ebp) {
            c.xmm[0] = X86Xmm{};
            c.edx = R32(0x98540Cu);
            W32(c.edi + 0x14u, c.xmm[0].u[0]);
            W32(c.edi + 0x18u, c.xmm[0].u[0]);
            W32(c.eax, 0x1u);
            W32(c.edi + 0x8u, c.edx);
            W32(c.edi + 0xCu, 0x1F4u);
        }
        Push(c, c.ebp);
        c.eax = c.esi;
        CallAt(c, 0x00211DB0, 0x00213597);
        c.esp = c.esp + 0x4u;
    }
    c.edi = c.esi;
    CallAt(c, 0x002D7FE0, 0x002135A1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c);
loc_002135A8:
    c.edx = c.edx + c.ecx;
    if (int32_t(c.edx) >= int32_t(R32(0x98540Cu))) goto loc_002135B8;
    W32(c.eax + 0x1A0u, c.ebp);
loc_002135B8:
    c.ecx = 0x1u;
    goto loc_002133EC;
}

// Actor_UpdateSight (002135D0): the actor's sight of the sentients updated for the frame
void Actor_UpdateSight(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x124u;
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x134u);
    c.eax = R32(c.edi + 0x4u);
    c.ecx = R32(c.eax + 0x4u);
    c.ebp = 0u;
    c.esi = 0x1u;
    W32(c.esp + 0x14u, c.ebp);
    W32(c.esp + 0x18u, 0x2u);
    W32(c.esp + 0x1Cu, c.esi);
    W32(c.esp + 0x20u, c.ebp);
    W32(c.esp + 0x24u, c.ebp);
    c.ecx = R32(c.esp + c.ecx * 4 + 0x14u);
    if (c.ecx == c.ebp) goto loc_002137CB;
    c.esi = c.esi << (c.ecx & 31);
    Push(c, c.ebx);
    CallAt(c, 0x001FA570, 0x00213619);
    c.ecx = c.eax;
    if (c.ecx == c.ebp) goto loc_00213745;
    c.ebx = R32(c.edi);
    LoadSS(c, 4, R32(0x83EB24u));
    LoadSS(c, 5, R32(0x83EAF4u));
    goto loc_00213640;
loc_00213637:
    c.edi = R32(c.esp + 0x138u);
    c.edi = c.edi;
loc_00213640:
    c.eax = R32(c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    LoadSS(c, 1, R32(c.eax + 0x144u));
    LoadSS(c, 2, R32(c.eax + 0x148u));
    c.eax = R32(0x985378u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x140u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx + 0x148u);
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x144u);
    c.edx = c.ecx;
    c.edx = c.edx - c.eax;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.xmm[3] = c.xmm[0];
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.xmm[0] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    c.edx = c.eax + c.eax * 4;
    c.eax = R32(0x98540Cu);
    c.edx = c.edx << 4u;
    c.eax = c.eax - R32(c.edx + c.edi * 1 + 0x858u);
    c.xmm[1] = c.xmm[3];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    c.edx = R32(c.esp + 0x14u);
    c.edx = uint32_t(int32_t(c.edx) >> 1u);
    c.eax = c.eax - 0x64u;
    c.edi = 0x5F3759DFu;
    c.edi = c.edi - c.edx;
    c.edx = c.eax;
    c.edx = uint32_t(int32_t(c.edx) >> 31u);
    W32(c.esp + 0x10u, c.edi);
    LoadSS(c, 1, R32(c.esp + 0x10u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[4].f[0];
    c.edx = ~c.edx;
    c.edx = c.edx & c.eax;
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[2] = c.xmm[5];
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];
    c.xmm[0].f[0] = float(int32_t(c.edx));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
    W32(c.esp + c.ebp * 8 + 0x30u, c.xmm[2].u[0]);
    W32(c.esp + c.ebp * 8 + 0x2Cu, c.ecx);
    c.edi = c.esi;
    c.eax = c.ecx;
    c.ebp = c.ebp + 1u;
    CallAt(c, 0x001FA510, 0x0021371A);
    c.ecx = c.eax;
    if (c.ecx != 0) goto loc_00213637;
    if (int32_t(c.ebp) > int32_t(0x1u)) {
        Push(c, 0x1FA990u);
        Push(c, 0x8u);
        c.eax = c.esp + 0x34u;
        Push(c, c.ebp);
        Push(c, c.eax);
        CallAt(c, 0x001EF880, 0x0021373B);
        c.esp = c.esp + 0x10u;
    }
    c.edi = R32(c.esp + 0x138u);
loc_00213745:
    c.ecx = R32(c.edi + 0xFCu);
    c.esi = 0u;
    ua = c.ebp;
    W32(c.esp + 0x10u, c.ecx);
    if (int32_t(ua) <= 0) goto loc_002137CA;
    goto loc_00213760;
loc_00213760:
    c.ebx = R32(c.esp + c.esi * 8 + 0x2Cu);
    c.edx = R32(0x985378u);
    c.ecx = c.ebx;
    c.ecx = c.ecx - c.edx;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = c.eax + c.eax * 4;
    c.edx = c.edx << 4u;
    c.eax = c.edx + c.edi * 1 + 0x850u;
    c.eax = R32(c.eax + 0x8u);
    if (c.eax != 0) {
        c.ecx = R32(0x98540Cu);
        c.eax = c.eax + 0x7D0u;
        if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_002137B9;
    }
    c.eax = R32(c.edi + 0x82Cu);
    c.ecx = R32(c.edi + 0x828u);
    c.ebx = R32(c.ebx);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.eax = c.edi;
    CallAt(c, 0x00210D10, 0x002137B9);
loc_002137B9:
    c.edx = R32(c.esp + 0x10u);
    if (R32(c.edi + 0xFCu) != c.edx) goto loc_002137CA;
    c.esi = c.esi + 1u;
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_00213760;
loc_002137CA:
    c.ebx = Pop(c);
loc_002137CB:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x124u;
    return Ret(c, 0x4);
}

// Actor_SelectEnemy (002185C0): the actor's best enemy chosen from those it knows
void Actor_SelectEnemy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x24u);
    c.eax = R32(c.ebx);
    Push(c, c.edi);
    c.edi = 0u;
    if (c.eax != c.edi) {
        if ((R32(c.eax + 0x2A4u) & 0x10000000u) != 0) goto loc_00218782;
    }
    c.eax = R32(c.ebx + 0x4u);
    c.ecx = R32(c.eax + 0x4u);
    Push(c, c.esi);
    c.esi = 0x1u;
    W32(c.esp + 0x14u, c.edi);
    W32(c.esp + 0x18u, 0x2u);
    W32(c.esp + 0x1Cu, c.esi);
    W32(c.esp + 0x20u, c.edi);
    W32(c.esp + 0x24u, c.edi);
    c.ecx = R32(c.esp + c.ecx * 4 + 0x14u);
    if (c.ecx == c.edi) goto loc_00218781;
    c.esi = c.esi << (c.ecx & 31);
    Push(c, c.ebp);
    W32(c.esp + 0x30u, 0x80000001u);
    W32(c.esp + 0x10u, c.edi);
    W32(c.esp + 0x14u, c.esi);
    CallAt(c, 0x001FA570, 0x00218629);
    c.ebp = c.eax;
    if (c.ebp == 0) goto loc_00218765;
loc_00218633:
    c.edi = R32(0x985378u);
    c.ecx = c.ebp;
    c.ecx = c.ecx - c.edi;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = c.eax + c.eax * 4;
    c.edx = c.edx << 4u;
    c.ecx = R32(c.edx + c.ebx * 1 + 0x868u);
    ua = c.ecx;
    c.eax = c.edx + c.ebx * 1 + 0x850u;
    if (int32_t(ua) <= 0) goto loc_0021874C;
    c.ecx = R32(c.ebp);
    if ((uint32_t(R8(c.ecx + 0x2A4u)) & 0x2u) != 0) goto loc_0021874C;
    c.ecx = R32(c.ebp + 0x30u);
    if (c.ecx != 0) goto loc_0021874C;
    c.ecx = R32(c.ebx + 0x4u);
    if (R32(c.ecx + 0x4u) != 0x2u) goto loc_002186EA;
    if (c.ebp != R32(c.ecx + 0x3Cu)) goto loc_002186EA;
    c.ecx = R32(c.ebx);
    LoadSS(c, 2, R32(c.eax + 0x48u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x148u);
    LoadSS(c, 1, R32(c.eax + 0x44u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x144u);
    LoadSS(c, 0, R32(c.eax + 0x40u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x140u);
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83ED4Cu));
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_002186EA;
    c.esi = 0u;
    goto loc_00218708;
loc_002186EA:
    c.esi = R32(c.eax + 0x1Cu);
    c.ecx = R32(0x98540Cu);
    c.edx = 0u;
    SetLow8(c.edx, (int32_t(c.esi) > int32_t(c.ecx)) ? 1u : 0u);
    c.esi = c.edx;
    if (c.esi == 0) goto loc_00218708;
    c.eax = R32(c.esp + 0x34u);
    if (c.eax == 0) goto loc_0021874C;
loc_00218708:
    Push(c, c.ebp);
    Push(c, c.ebx);
    CallAt(c, 0x002097B0, 0x0021870F);
    if (c.eax == 0x80000000u) goto loc_0021874C;
    if (int32_t(R32(c.esp + 0x30u)) < int32_t(c.eax)) goto loc_00218730;
    c.ecx = R32(c.esp + 0x34u);
    if (c.ecx != 0) {
        if (c.esi == 0) goto loc_00218730;
    }
    if (c.ebp != R32(c.ebx + 0x12A0u)) goto loc_0021874C;
loc_00218730:
    ua = c.ebp; ub = R32(c.ebx + 0x12A0u);
    W32(c.esp + 0x30u, 0x7FFFFFFEu);
    if (ua != ub) {
        W32(c.esp + 0x30u, c.eax);
    }
    W32(c.esp + 0x10u, c.ebp);
    W32(c.esp + 0x34u, c.esi);
loc_0021874C:
    c.edi = R32(c.esp + 0x14u);
    c.eax = c.ebp;
    CallAt(c, 0x001FA510, 0x00218757);
    c.ebp = c.eax;
    if (c.ebp != 0) goto loc_00218633;
    c.edi = R32(c.esp + 0x10u);
loc_00218765:
    c.ecx = R32(c.ebx + 0x4u);
    ua = c.edi; ub = R32(c.ecx + 0x3Cu);
    c.ebp = Pop(c);
    if (ua != ub) {
        W32(c.ebx + 0x818u, 0x0u);
    }
    Push(c, 0x1u);
    c.edx = c.edi;
    CallAt(c, 0x002184F0, 0x00218781);
loc_00218781:
    c.esi = Pop(c);
loc_00218782:
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c, 0x8);
}

// Actor_FaceNearestEnemyRoute (002196D0): the actor turned towards the route to its nearest enemy
void Actor_FaceNearestEnemyRoute(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x20u;
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x30u);
    c.eax = R32(c.edi + 0x4u);
    c.eax = R32(c.eax + 0x4u);
    c.ebp = 0u;
    c.esi = 0x1u;
    W32(c.esp + 0x18u, c.ebp);
    W32(c.esp + 0x1Cu, 0x2u);
    W32(c.esp + 0x20u, c.esi);
    W32(c.esp + 0x24u, c.ebp);
    W32(c.esp + 0x28u, c.ebp);
    c.ecx = R32(c.esp + c.eax * 4 + 0x18u);
    if (c.ecx == c.ebp) goto loc_0021988F;
    LoadSS(c, 4, R32(0x82EED0u));
    c.esi = c.esi << (c.ecx & 31);
    CallAt(c, 0x001FA570, 0x0021971A);
    if (c.eax == c.ebp) goto loc_0021988F;
    LoadSS(c, 5, R32(0x83EC24u));
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    c.ecx = c.ecx;
loc_00219730:
    c.ecx = R32(c.eax);
    LoadSS(c, 0, R32(c.ecx + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x140u);
    LoadSS(c, 2, R32(c.ecx + 0x148u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx + 0x148u);
    LoadSS(c, 1, R32(c.ecx + 0x144u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x144u);
    c.edx = R32(c.ecx + 0x23Cu);
    ua = c.edx;
    c.xmm[3] = c.xmm[0];
    c.xmm[0] = c.xmm[2];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[1] = c.xmm[3];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    if (ua != 0) {
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[5].f[0];
    }
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) {
        c.xmm[4] = c.xmm[0];
        c.ebp = c.eax;
    }
    c.edi = c.esi;
    CallAt(c, 0x001FA510, 0x002197A1);
    if (c.eax != 0) goto loc_00219730;
    if (c.ebp == 0) goto loc_0021988E;
    c.ecx = R32(c.esp + 0x34u);
    c.eax = R32(c.ecx + 0x4u);
    Push(c, c.ebp);
    Push(c, c.eax);
    c.ebx = 0u;
    CallAt(c, 0x00218890, 0x002197BD);
    if (c.eax == 0) goto loc_0021988E;
    c.edx = R32(c.esp + 0x34u);
    c.ecx = R32(c.edx);
    LoadSS(c, 2, R32(c.eax + 0x4Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x148u);
    LoadSS(c, 1, R32(c.eax + 0x48u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x144u);
    LoadSS(c, 0, R32(c.eax + 0x44u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x140u);
    W32(c.esp + 0x18u, c.xmm[2].u[0]);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    fa = c.xmm[2].f[0]; fb = F(0x83EB20u);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    if (!(fa >= fb)) goto loc_0021988E;
    c.edi = c.esp + 0x1Cu;
    c.esi = c.esp + 0x10u;
    CallAt(c, 0x002A0850, 0x0021982C);
    LoadSS(c, 1, R32(0x83EBD8u));
    LoadSS(c, 0, R32(c.esp + 0x20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EAFCu);
    LoadSS(c, 2, R32(c.esp + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));
    LoadSS(c, 2, R32(0x83EBD4u));
    c.eax = c.eax & 0xFFFFu;
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[3].f[0] = float(int32_t(c.eax));
    c.eax = R32(c.esp + 0x38u);
    c.ecx = c.ecx & 0xFFFFu;
    c.xmm[0].f[0] = float(int32_t(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    W32(c.eax + 0x4u, c.xmm[3].u[0]);
    W32(c.eax + 0x8u, c.xmm[0].u[0]);
    W32(c.eax + 0xCu, c.xmm[0].u[0]);
loc_0021988E:
    c.ebx = Pop(c);
loc_0021988F:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x20u;
    return Ret(c, 0x8);
}

// Actor_FindPathToNode (00219E60): the actor's path to a path node (in: EBX)
void Actor_FindPathToNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x61Cu;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x624u);
    Push(c, c.edi);
    c.eax = c.esp + 0x60u;
    c.ecx = 0x20u;
    goto loc_00219E80;
loc_00219E80:
    W16(c.eax, uint16_t(0x0u));
    c.eax = c.eax + 0x1Cu;
    c.ecx = c.ecx - 1u;
    if (c.ecx != 0) goto loc_00219E80;
    c.edi = 0u;
    c.eax = 0u;
    ua = uint32_t(R16(c.ebx + 0x740u)); ub = (c.edi & 0xFFFF);
    W32(c.esp + 0x3D4u, c.edi);
    SetLow8(c.eax, (int16_t(ua) > int16_t(ub)) ? 1u : 0u);
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);
    if (ua != ub) {
        c.eax = R32(c.esp + 0x62Cu);
        Push(c, c.eax);
        c.ecx = c.ebp + 0x44u;
        c.eax = c.ebx + 0x3C0u;
        CallAt(c, 0x001FCE60, 0x00219EBE);
        if (c.eax == 0) {
            c.edi = Pop(c);
            c.eax = 0x1u;
            c.ebp = Pop(c);
            c.esp = c.esp + 0x61Cu;
            return Ret(c, 0x10);
        }
        c.ecx = c.esp + 0x48u;
        W32(c.esp + 0xCu, c.ecx);
        goto loc_00219EE6;
    }
    c.edx = c.ebx + 0x3C0u;
    W32(c.esp + 0xCu, c.edx);
loc_00219EE6:
    ua = R32(c.esp + 0x630u); ub = c.edi;
    Push(c, c.esi);
    if (ua != ub) {
        c.esi = c.esp + 0x1Cu;
        c.edx = c.esp + 0x2Cu;
        c.ecx = c.ebx;
        CallAt(c, 0x001FA6E0, 0x00219EFF);
        c.esi = c.eax;
        W32(c.esp + 0xCu, c.esi);
        goto loc_00219F0D;
    }
    W32(c.esp + 0xCu, c.edi);
    c.esi = c.edi;
loc_00219F0D:
    Push(c, c.edi);
    c.edi = R32(c.ebx + 0x4u);
    Push(c, 0x43400000u);
    Push(c, 0x1u);
    Push(c, c.esi);
    c.eax = c.esp + 0x2Cu;
    Push(c, c.eax);
    c.ecx = c.esp + 0x40u;
    Push(c, c.ecx);
    CallAt(c, 0x002095C0, 0x00219F28);
    c.edi = c.eax;
    if (c.edi != 0) goto loc_00219F3C;
loc_00219F2E:
    c.esi = Pop(c);
    c.edi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x61Cu;
    return Ret(c, 0x10);
loc_00219F3C:
    if ((uint32_t(R8(c.ebp + 0x2Cu)) & 0x1u) != 0) {
        c.edx = c.esp + 0x18u;
        Push(c, c.edx);
        Push(c, 0x0u);
        Push(c, 0x0u);
        Push(c, 0x0u);
        c.eax = c.esp + 0x438u;
        Push(c, 0x43400000u);
        Push(c, c.eax);
        c.esi = c.ebp + 0x44u;
        c.eax = 0xFFFFFFFEu;
        c.ecx = 0x40u;
        CallAt(c, 0x002EA820, 0x00219F6C);
        c.ebp = c.eax;
        c.esp = c.esp + 0x18u;
        if (c.ebp == 0) goto loc_00219F2E;
        c.esi = R32(c.esp + 0xCu);
    }
    c.eax = R32(c.esp + 0x14u);
    if (c.eax != 0) {
        c.edx = c.esp + 0x4Cu;
        c.eax = c.ebx;
        CallAt(c, 0x001FBDA0, 0x00219F8C);
    }
    c.eax = R32(c.ebx);
    c.eax = c.eax + 0x140u;
    if (c.esi != 0) {
        c.ecx = R32(c.esp + 0x638u);
        Push(c, c.ecx);
        c.ecx = R32(c.ebx + 0x4u);
        c.edx = c.ebp + 0x44u;
        Push(c, c.edx);
        c.edx = R32(c.ecx + 0x4u);
        Push(c, c.eax);
        c.eax = R32(c.esp + 0x1Cu);
        Push(c, c.edi);
        Push(c, c.edx);
        c.edx = c.esi;
        Push(c, c.eax);
        c.esi = c.esp + 0x34u;
        c.ecx = c.esp + 0x44u;
        c.edi = c.ebp;
        CallAt(c, 0x00219180, 0x00219FC2);
        goto loc_00219FF1;
    }
    c.edx = R32(c.esp + 0x638u);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    c.ecx = R32(c.ebx + 0x4u);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    Push(c, 0x1u);
    W32(c.esp + 0x18u, c.ebp);
    c.ebp = c.ebp + 0x44u;
    Push(c, c.ebp);
    Push(c, c.edi);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x28u);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x001FDA90, 0x00219FEE);
    c.esp = c.esp + 0x20u;
loc_00219FF1:
    c.ecx = R32(c.esp + 0x10u);
    if (int16_t(uint32_t(R16(c.ecx + 0x380u))) <= int16_t(0x0u)) goto loc_00219F2E;
    c.eax = R32(c.esp + 0x14u);
    if (c.eax != 0) {
        c.eax = c.esp + 0x4Cu;
        c.edx = c.ebx;
        CallAt(c, 0x001FBD60, 0x0021A016);
    }
    c.esi = Pop(c);
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x61Cu;
    return Ret(c, 0x10);
}

// Actor_FindPath (0021A030): the actor's path to a point (in: EAX)
void Actor_FindPath(X86Context& c) {
    c.esp = c.esp - 0x30u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x3Cu);
    Push(c, c.esi);
    c.ebx = c.eax;
    c.eax = R32(c.ebp);
    c.ecx = R32(c.eax + 0x3CCu);
    Push(c, c.edi);
    c.edi = 0u;
    if (c.ecx != c.edi) {
        c.esi = c.ebp + 0x3C0u;
        c.ebx = c.eax + 0x140u;
        CallAt(c, 0x001FEE70, 0x0021A05D);
        W16(c.esi + 0x380u, uint16_t((c.edi & 0xFFFF)));
        W16(c.esi + 0x382u, uint16_t((c.edi & 0xFFFF)));
        W32(c.ebp + 0x7C4u, c.edi);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x30u;
        return Ret(c, 0x14);
    }
    c.eax = R32(c.ebp + 0x4u);
    W16(c.eax + 0x46u, uint16_t((c.edi & 0xFFFF)));
    if (int16_t(uint32_t(R16(c.ebp + 0x740u))) > int16_t((c.edi & 0xFFFF))) {
        c.ecx = R32(c.esp + 0x4Cu);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x4Cu);
        c.eax = c.ebp + 0x3C0u;
        CallAt(c, 0x001FCE60, 0x0021A09F);
        if (c.eax == 0) goto loc_0021A16A;
        c.edi = c.ebp;
        CallAt(c, 0x001FFDB0, 0x0021A0AE);
        c.edi = 0u;
    }
    if (R32(c.esp + 0x50u) != c.edi) {
        c.esi = c.esp + 0x10u;
        c.edx = c.esp + 0x20u;
        c.ecx = c.ebp;
        CallAt(c, 0x001FA6E0, 0x0021A0C5);
        c.esi = c.eax;
        goto loc_0021A0CB;
    }
    c.esi = 0u;
loc_0021A0CB:
    c.ecx = R32(c.ebp + 0x77Cu);
    c.eax = 0u;
    if ((((c.ecx >> 8) & 0xFF) & 0x1u) != 0) {
        c.eax = 0x1u;
    }
    if (c.ebx == c.edi) {
        c.edi = R32(c.ebp + 0x4u);
        Push(c, c.eax);
        Push(c, 0x43400000u);
        Push(c, 0x1u);
        Push(c, c.esi);
        c.edx = c.esp + 0x20u;
        Push(c, c.edx);
        c.eax = c.esp + 0x34u;
        Push(c, c.eax);
        CallAt(c, 0x002095C0, 0x0021A0FC);
        c.ebx = c.eax;
        if (c.ebx == 0) goto loc_0021A16A;
        c.edi = 0u;
    }
    if (c.esi != c.edi) {
        c.ecx = R32(c.esp + 0x54u);
        c.eax = R32(c.ebp);
        Push(c, c.ecx);
        c.ecx = R32(c.ebp + 0x4u);
        c.edx = c.esp + 0x24u;
        Push(c, c.edx);
        c.edx = R32(c.ecx + 0x4u);
        c.ecx = R32(c.esp + 0x50u);
        c.eax = c.eax + 0x140u;
        Push(c, c.eax);
        Push(c, c.ebx);
        Push(c, c.edx);
        c.ebp = c.ebp + 0x3C0u;
        Push(c, c.ebp);
        c.eax = c.esi;
        c.ebx = c.esp + 0x28u;
        CallAt(c, 0x00219230, 0x0021A139);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.esp + 0x30u;
        return Ret(c, 0x14);
    }
    c.ecx = R32(c.ebp);
    c.eax = R32(c.esp + 0x54u);
    c.edx = R32(c.ebp + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.edx + 0x4u);
    c.ecx = c.ecx + 0x140u;
    Push(c, c.ecx);
    Push(c, c.ebx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x58u);
    c.ebp = c.ebp + 0x3C0u;
    Push(c, c.ebp);
    CallAt(c, 0x0020C820, 0x0021A16A);
loc_0021A16A:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x14);
}

// Actor_Grenade_TakeCover (0021AC70): grenade reaction: run to cover from the grenade (in: ECX, EDI, EAX)
void Actor_Grenade_TakeCover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = 0u;
    ua = uint32_t(R16(c.edi + 0x740u)); ub = (c.ebx & 0xFFFF);
    Push(c, c.esi);
    if (int16_t(ua) > int16_t(ub)) goto loc_0021AD6D;
    c.edx = R32(c.edi + 0x4u);
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x48u)));
    if ((c.eax & 0xFFFF) != (c.ebx & 0xFFFF)) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0021AC98;
    }
    c.eax = 0u;
    goto loc_0021ACC4;
loc_0021AC98:
    c.esi = R32(0x95F4F4u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.ecx == c.ebx) {
        c.eax = 0u;
        goto loc_0021ACC4;
    }
    c.esi = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.esi;
loc_0021ACC4:
    c.edx = R32(c.edx + 0x3Cu);
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    Push(c, c.edx);
    c.edx = c.edi;
    CallAt(c, 0x002038B0, 0x0021ACD4);
    if (c.eax != 0) {
        c.eax = R32(c.esp + 0x8u);
        W32(c.edi + 0x820u, c.eax);
        goto loc_0021ACEA;
    }
    W32(c.edi + 0x820u, c.ebx);
loc_0021ACEA:
    if (R32(c.edi + 0x820u) == c.ebx) goto loc_0021AD32;
    c.ecx = R32(c.edi);
    c.ecx = c.ecx + 0x140u;
    c.edx = c.edi;
    CallAt(c, 0x0020C9C0, 0x0021AD01);
    if (c.eax == 0) goto loc_0021AD32;
    W32(c.edi + 0x28u, 0x25Cu);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.edi + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    c.eax = c.edi;
    W32(c.edi + 0x34u, c.edx);
    CallAt(c, 0x00204F80, 0x0021AD2C);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_0021AD32:
    W32(c.edi + 0x28u, 0x25Au);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 1u;
    W32(c.edi + 0x2Cu, c.eax);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 0x1F5u;
    c.esi = 0x987BC8u;
    c.eax = c.edi;
    W32(c.edi + 0x34u, c.ecx);
    W32(c.edi + 0x12Cu, 0x1u);
    CallAt(c, 0x00203DE0, 0x0021AD67);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_0021AD6D:
    Push(c, c.ebx);
    c.eax = c.edi;
    W32(c.edi + 0x12Cu, 0x4u);
    W8(c.edi + 0x7DFu, uint8_t((c.ebx & 0xFF)));
    W32(c.edi + 0x7C0u, c.ebx);
    CallAt(c, 0x00214C80, 0x0021AD8B);
    ua = c.eax; ub = c.ebx;
    c.eax = c.eax - c.ebx;
    if (ua == ub) goto loc_0021ADEE;
    c.eax = c.eax - 1u;
    if (c.eax == 0) goto loc_0021ADE0;
    c.eax = c.eax - 1u;
    if (c.eax != 0) goto loc_0021ADA1;
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A80, 0x0021ADA1);
loc_0021ADA1:
    if (R32(c.edi + 0x1390u) == c.ebx) {
        if (R32(c.edi + 0x7C8u) == c.ebx) goto loc_0021ADDA;
    }
    c.ebx = R32(c.edi);
    c.esi = c.edi + 0x3C0u;
    c.ebx = c.ebx + 0x140u;
    CallAt(c, 0x001FEE70, 0x0021ADC4);
    c.eax = 0u;
    W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));
    W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));
    W32(c.edi + 0x7C4u, c.eax);
loc_0021ADDA:
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_0021ADE0:
    c.esi = 0x987BB8u;
    c.eax = c.edi;
    CallAt(c, 0x00203DE0, 0x0021ADEC);
    goto loc_0021ADA1;
loc_0021ADEE:
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A10, 0x0021ADFA);
    goto loc_0021ADA1;
}

// Actor_Exposed_MoveToGoalStart (0021B220): exposed state: start moving to the goal (in: EDI, EAX)
void Actor_Exposed_MoveToGoalStart(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R16(c.edi + 0x740u)); ub = 0x0u;
    Push(c, c.esi);
    if (int16_t(ua) <= int16_t(ub)) {
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x7DFu)));
        ua = (c.eax & 0xFF);
        W32(c.edi + 0x12Cu, 0x1u);
        if (ua == 0) {
            Push(c, 0x1u);
            Push(c, 0x1u);
            Push(c, 0x0u);
            c.eax = c.edi;
            CallAt(c, 0x0021A180, 0x0021B24C);
            if (int16_t(uint32_t(R16(c.edi + 0x740u))) > int16_t(0x0u)) goto loc_0021B338;
        }
        c.eax = c.edi;
        CallAt(c, 0x001FB5C0, 0x0021B261);
        c.eax = 0x1u;
        c.esi = c.edi;
        CallAt(c, 0x00201380, 0x0021B26D);
        c.eax = 0u;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.esi = R32(c.edi + 0x4u);
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x48u)));
    ua = (c.eax & 0xFFFF); ub = uint32_t(R16(c.esi + 0x50u));
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = c.esi + 0x50u;
    if (ua == ub) goto loc_0021B2B1;
    c.eax = c.ebp;
    CallAt(c, 0x00014480, 0x0021B28A);
    if ((c.eax & 0xFF) == 0) goto loc_0021B2B1;
    Push(c, c.esi);
    c.eax = c.ebp;
    CallAt(c, 0x002BA010, 0x0021B296);
    c.ebx = c.eax;
    CallAt(c, 0x002B1240, 0x0021B29D);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_0021B2B1;
    c.ecx = 0u;
    SetLow16(c.ecx, uint32_t(R16(c.ebp)));
    Push(c, c.ecx);
    Push(c, c.esi);
    CallAt(c, 0x00200960, 0x0021B2B1);
loc_0021B2B1:
    Push(c, 0x1u);
    c.eax = c.edi;
    W32(c.edi + 0x12Cu, 0x4u);
    W32(c.edi + 0x7C0u, 0x0u);
    CallAt(c, 0x00214C80, 0x0021B2CE);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua == ub) goto loc_0021B34D;
    c.eax = c.eax - 1u;
    if (c.eax == 0) goto loc_0021B33F;
    c.eax = c.eax - 1u;
    if (c.eax != 0) goto loc_0021B2E5;
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A80, 0x0021B2E5);
loc_0021B2E5:
    c.eax = R32(c.edi + 0x1390u);
    if (c.eax != 0) {
        c.ebx = R32(c.edi);
        c.esi = c.edi + 0x3C0u;
        c.ebx = c.ebx + 0x140u;
        CallAt(c, 0x001FEE70, 0x0021B302);
        c.eax = 0u;
        W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));
        W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));
        W32(c.edi + 0x7C4u, c.eax);
    }
    W32(c.edi + 0x28u, 0xD7u);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 1u;
    W32(c.edi + 0x2Cu, c.edx);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x1F5u;
    c.ebp = Pop(c);
    W32(c.edi + 0x34u, c.eax);
    c.ebx = Pop(c);
loc_0021B338:
    c.eax = 0x1u;
    c.esi = Pop(c);
    return Ret(c);
loc_0021B33F:
    c.esi = 0x987BB8u;
    c.eax = c.edi;
    CallAt(c, 0x00203DE0, 0x0021B34B);
    goto loc_0021B2E5;
loc_0021B34D:
    Push(c, 0x987BB8u);
    c.eax = c.edi;
    CallAt(c, 0x00201A10, 0x0021B359);
    goto loc_0021B2E5;
}

// Actor_AnimScripted_Think (0021B6D0): the actor's think while a scripted anim plays (in: ECX)
void Actor_AnimScripted_Think(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.ecx;
    Push(c, c.edi);
    W32(c.esi + 0x13E8u, 0x83D384u);
    W32(c.esi + 0x254u, 0x987BA8u);
    W32(c.esi + 0x27Cu, 0x4u);
    W8(c.esi + 0x285u, uint8_t(0x1u));
    CallAt(c, 0x00205DD0, 0x0021B6FE);
    c.ecx = R32(c.esi + 0x24Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021B865;
    c.edi = R32(c.eax * 8 + 0x8DD22Cu);
    c.edx = c.ecx;
    c.edx = c.edx >> 8u;
    if (c.edx != c.edi) goto loc_0021B865;
    c.edx = R32(c.eax * 8 + 0x8DD228u);
    if (c.edx == 0) goto loc_0021B865;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021B865;
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);
    c.ecx = c.ecx >> 8u;
    if (c.ecx != c.edx) goto loc_0021B865;
    c.eax = R32(c.eax * 8 + 0x8DD228u);
    if (c.eax == 0) goto loc_0021B865;
    c.eax = R32(c.eax + 0x10u);
    c.eax = c.eax >> 3u;
    SetLow8(c.eax, ~(c.eax & 0xFF));
    c.eax = c.eax & 0x1u;
    if (c.eax == 0) goto loc_0021B865;
    c.edi = R32(c.esi);
    CallAt(c, 0x00255050, 0x0021B786);
    c.eax = R32(c.edi + 0x3D4u);
    if (c.eax == 0) {
        c.eax = c.esi;
        CallAt(c, 0x002000E0, 0x0021B797);
        c.edi = Pop(c);
        c.eax = 0u;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.ecx = R32(c.esi + 0x12A0u);
    if (c.ecx != 0) {
        CallAt(c, 0x00200050, 0x0021B7AB);
    }
    Push(c, c.esi);
    CallAt(c, 0x002135D0, 0x0021B7B1);
    Push(c, 0x1u);
    Push(c, c.esi);
    CallAt(c, 0x002185C0, 0x0021B7B9);
    LoadSS(c, 0, R32(c.edi + 0x154u));
    LoadSS(c, 1, R32(c.edi + 0x150u));
    LoadSS(c, 2, R32(0x83EBD8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    LoadSS(c, 1, R32(0x83EBD4u));
    c.eax = c.eax & 0xFFFFu;
    c.ecx = c.ecx & 0xFFFFu;
    c.xmm[3].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = float(int32_t(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    W32(c.esi + 0x134u, c.xmm[0].u[0]);
    W32(c.esi + 0x138u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];
    W32(c.esi + 0x130u, c.xmm[3].u[0]);
    W32(c.esi + 0x2A8u, c.xmm[0].u[0]);
    W32(c.esi + 0x2A4u, c.xmm[0].u[0]);
    W32(c.esi + 0x2A0u, c.xmm[0].u[0]);
    c.eax = R32(c.esi);
    W32(c.esi + 0x2CCu, c.xmm[0].u[0]);
    W32(c.esi + 0x2C8u, c.xmm[0].u[0]);
    W32(c.esi + 0x2C4u, c.xmm[0].u[0]);
    c.esi = c.eax + 0x140u;
    Push(c, c.eax);
    CallAt(c, 0x00207780, 0x0021B85D);
    c.esp = c.esp + 0x4u;
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
loc_0021B865:
    c.edx = R32(c.esi + 0xBCu);
    if (R32(c.esi + c.edx * 4 + 0xA4u) == 0xAu) {
        c.eax = R32(c.esi + 0xA0u);
        W32(c.esi + c.eax * 8 + 0x38u, 0x3u);
        c.ecx = R32(c.esi + 0xA0u);
        W32(c.esi + c.ecx * 8 + 0x3Cu, 0x0u);
        c.ecx = R32(c.esi + 0xA0u);
        c.ecx = c.ecx + 1u;
        c.eax = c.esi;
        W32(c.esi + 0xA0u, c.ecx);
        CallAt(c, 0x001FD860, 0x0021B8A5);
        W32(c.esi + 0xBCu, R32(c.esi + 0xBCu) - 1u);
    }
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
}

// Actor_UpdateBlockingPairs (0021BAE0): the pairs of actors that block each other updated (in: ESI)
void Actor_UpdateBlockingPairs(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = c.esi | 0xFFFFFFFFu;
    CallAt(c, 0x001FC0C0, 0x0021BAEF);
    c.ebx = c.eax;
    if (c.ebx == 0) goto loc_0021BBF1;
    LoadSS(c, 5, R32(0x830C1Cu));
    Push(c, c.edi);
loc_0021BB02:
    c.edi = R32(c.ebx);
    if (c.edi == 0) goto loc_0021BBDC;
    LoadSS(c, 3, R32(c.edi + 0x140u));
    LoadSS(c, 4, R32(c.edi + 0x144u));
    c.edx = 0x985384u;
loc_0021BB21:
    c.eax = R32(c.edx);
    if (c.eax == 0) goto loc_0021BB42;
    c.ecx = R32(c.eax + 0x1360u);
    if (int32_t(c.ecx) < 0) goto loc_0021BB42;
    c.ecx = R32(c.eax + 0x4u);
    c.ecx = R32(c.ecx + 0x4u);
    c.esi = 0x1u;
    c.esi = c.esi << (c.ecx & 31);
    if (c.esi != 0) goto loc_0021BB52;
loc_0021BB42:
    c.edx = c.edx + 0x4u;
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0021BB21;
    goto loc_0021BBDC;
loc_0021BB52:
    c.esi = c.eax;
    c.eax = R32(c.esi);
    if (c.eax == 0) goto loc_0021BB98;
    if (c.eax == c.edi) goto loc_0021BB98;
    LoadSS(c, 0, R32(c.eax + 0x140u));
    LoadSS(c, 1, R32(c.eax + 0x144u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    c.xmm[2] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];
    c.xmm[0] = c.xmm[1];
    c.xmm[1] = c.xmm[2];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    if (!(c.xmm[5].f[0] > c.xmm[0].f[0])) goto loc_0021BB98;
    Push(c, c.esi);
    c.ecx = c.ebp;
    CallAt(c, 0x001FD500, 0x0021BB98);
loc_0021BB98:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x1382u)))));
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) >= int32_t(0x20u)) goto loc_0021BBDC;
    c.edx = c.eax * 4 + 0x985384u;
    c.esp = c.esp;
loc_0021BBB0:
    c.eax = R32(c.edx);
    if (c.eax == 0) goto loc_0021BBD1;
    c.ecx = R32(c.eax + 0x1360u);
    if (int32_t(c.ecx) < 0) goto loc_0021BBD1;
    c.ecx = R32(c.eax + 0x4u);
    c.ecx = R32(c.ecx + 0x4u);
    c.esi = 0x1u;
    c.esi = c.esi << (c.ecx & 31);
    if (c.esi != 0) goto loc_0021BB52;
loc_0021BBD1:
    c.edx = c.edx + 0x4u;
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0021BBB0;
loc_0021BBDC:
    c.esi = c.esi | 0xFFFFFFFFu;
    c.eax = c.ebx;
    CallAt(c, 0x001FC060, 0x0021BBE6);
    c.ebx = c.eax;
    if (c.ebx != 0) goto loc_0021BB02;
    c.edi = Pop(c);
loc_0021BBF1:
    Push(c, c.ebp);
    CallAt(c, 0x0021B8B0, 0x0021BBF7);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// Actor_ChooseIdleOrient (0021BC00): the direction the actor faces when idle (in: EAX)
void Actor_ChooseIdleOrient(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    if (c.eax == 0) {
        c.ecx = R32(c.esp + 0x20u);
        Push(c, c.ecx);
        Push(c, c.esi);
        CallAt(c, 0x002196D0, 0x0021BC1B);
        c.esi = Pop(c);
        c.esp = c.esp + 0x18u;
        return Ret(c, 0x4);
    }
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(0x985378u);
    c.eax = c.eax - c.ebp;
    c.ecx = c.eax;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = c.eax + c.eax * 4;
    c.edx = c.edx << 4u;
    SetLow8(c.ecx, uint32_t(R8(c.edx + c.esi * 1 + 0x850u)));
    ua = (c.ecx & 0xFF);
    c.eax = c.edx + c.esi * 1 + 0x850u;
    Push(c, c.edi);
    if (ua != 0) goto loc_0021BD38;
    c.ecx = R32(0x98540Cu);
    c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x780u)));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83ED04u);
    c.xmm[1].f[0] = float(int32_t(c.ecx));
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0021BD38;
    c.ecx = c.ecx - R32(c.eax + 0x8u);
    if (int32_t(c.ecx) <= int32_t(0x1F4u)) goto loc_0021BD38;
    c.edi = R32(c.esi + 0x4u);
    c.ebx = R32(c.edi + 0x3Cu);
    c.ecx = c.ebx;
    c.ecx = c.ecx - c.ebp;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.eax = c.eax + c.eax * 4;
    c.eax = c.eax << 4u;
    Push(c, c.ebx);
    c.eax = c.eax + c.esi * 1 + 0x850u;
    Push(c, c.edi);
    c.ebx = c.eax;
    CallAt(c, 0x00218890, 0x0021BCBF);
    if (c.eax == 0) goto loc_0021BD38;
    c.esi = R32(c.esi);
    LoadSS(c, 2, R32(c.eax + 0x4Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x148u);
    LoadSS(c, 1, R32(c.eax + 0x48u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x144u);
    LoadSS(c, 0, R32(c.eax + 0x44u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);
    W32(c.esp + 0x18u, c.xmm[2].u[0]);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    fa = c.xmm[2].f[0]; fb = F(0x83EB20u);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    if (!(fa >= fb)) goto loc_0021BE17;
    c.ebx = R32(c.esp + 0x2Cu);
    c.ecx = R32(c.ebx + 0x10u);
    Push(c, c.ecx);
    c.esi = c.esp + 0x14u;
    CallAt(c, 0x00204850, 0x0021BD2E);
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c, 0x4);
loc_0021BD38:
    c.edx = R32(c.esi + 0x4u);
    c.eax = R32(c.edx + 0x3Cu);
    c.eax = R32(c.eax);
    c.esi = R32(c.esi);
    LoadSS(c, 2, R32(c.eax + 0x148u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0x148u);
    LoadSS(c, 1, R32(c.eax + 0x144u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x144u);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x140u);
    W32(c.esp + 0x18u, c.xmm[2].u[0]);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    fa = c.xmm[2].f[0]; fb = F(0x83EB20u);
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    if (!(fa >= fb)) goto loc_0021BE17;
    c.ebx = R32(c.esp + 0x2Cu);
    LoadSS(c, 0, R32(c.ebx + 0x10u));
    c.edi = c.esp + 0x1Cu;
    c.esi = c.esp + 0x10u;
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    CallAt(c, 0x002A0850, 0x0021BDBB);
    LoadSS(c, 1, R32(0x83EBD8u));
    LoadSS(c, 0, R32(c.esp + 0x20u));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x2Cu);
    LoadSS(c, 2, R32(c.esp + 0x1Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));
    LoadSS(c, 2, R32(0x83EBD4u));
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.eax = c.eax & 0xFFFFu;
    c.ecx = c.ecx & 0xFFFFu;
    c.xmm[3].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = float(int32_t(c.ecx));
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    W32(c.ebx + 0x4u, c.xmm[3].u[0]);
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);
    W32(c.ebx + 0xCu, c.xmm[0].u[0]);
loc_0021BE17:
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x18u;
    return Ret(c, 0x4);
}

// Actor_Exposed_CheckMoveToGoal (0021C700): exposed state: whether to move to the goal now (in: ECX, EAX)
void Actor_Exposed_CheckMoveToGoal(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x28u);
    if (c.eax != 0xD7u) {
        if (c.eax != 0xD6u) goto loc_0021C772;
    }
    c.esi = R32(c.edi + 0x4u);
    Push(c, c.ebp);
    c.ebp = c.esi + 0x50u;
    c.eax = c.ebp;
    CallAt(c, 0x00014480, 0x0021C724);
    if ((c.eax & 0xFF) == 0) goto loc_0021C771;
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x48u)));
    if ((c.eax & 0xFFFF) == uint32_t(R16(c.ebp))) goto loc_0021C771;
    W16(c.esp + 0xCu, uint16_t(0x0u));
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    Push(c, c.esi);
    CallAt(c, 0x00200960, 0x0021C744);
    W32(c.edi + 0x28u, 0xC8u);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 1u;
    W32(c.edi + 0x2Cu, c.edx);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 0x1F5u;
    W32(c.edi + 0x34u, c.eax);
    W32(c.edi + 0x7D0u, 0x0u);
    CallAt(c, 0x001FFDB0, 0x0021C771);
loc_0021C771:
    c.ebp = Pop(c);
loc_0021C772:
    c.eax = R32(0x98540Cu);
    if (int32_t(c.eax) <= int32_t(R32(c.edi + 0x7D0u))) goto loc_0021C807;
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) > int16_t(0x0u)) goto loc_0021C807;
    if (c.eax == R32(c.edi + 0x1360u)) {
        c.eax = c.eax + 0x32u;
        goto loc_0021C79F;
    }
    c.eax = c.eax + 0xBB7u;
loc_0021C79F:
    W32(c.edi + 0x7D0u, c.eax);
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x7DFu)));
    if ((c.eax & 0xFF) != 0) goto loc_0021C7CD;
    Push(c, 0x1u);
    Push(c, 0x1u);
    Push(c, 0x0u);
    c.eax = c.edi;
    CallAt(c, 0x0021A180, 0x0021C7BC);
    if (int16_t(uint32_t(R16(c.edi + 0x740u))) <= int16_t(0x0u)) goto loc_0021C7CD;
    c.eax = 0x1u;
    goto loc_0021C7CF;
loc_0021C7CD:
    c.eax = 0u;
loc_0021C7CF:
    c.eax = c.eax - 1u;
    if (c.eax != 0) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) goto loc_0021C807;
        c.esi = 0x1u;
        c.eax = c.edi;
        CallAt(c, 0x00200110, 0x0021C7E1);
        c.edi = Pop(c);
        c.eax = c.esi;
        c.esi = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    W32(c.edi + 0x28u, 0xD6u);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.edi + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    W32(c.edi + 0x34u, c.edx);
loc_0021C807:
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Actor_Grenade_ClaimBestCover (0021C810): the best cover node from a grenade claimed
void Actor_Grenade_ClaimBestCover(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    c.eax = R32(c.ebp + 0x818u);
    ua = c.eax;
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua == 0) goto loc_0021C995;
loc_0021C826:
    c.esi = R32(c.ebp + 0x818u);
    c.esi = c.esi - 1u;
    c.eax = c.esi;
    W32(c.ebp + 0x818u, c.esi);
    c.esi = R32(c.ebp + c.eax * 4 + 0x7F0u);
    Push(c, c.ebp);
    c.eax = c.esi;
    CallAt(c, 0x0021B390, 0x0021C844);
    if (c.eax != 0) goto loc_0021C99E;
    c.ebx = R32(c.ebp + 0x4u);
    SetLow16(c.eax, uint32_t(R16(c.esi)));
    if ((c.eax & 0xFFFF) != uint32_t(R16(c.ebx + 0x48u))) goto loc_0021C95F;
    if (uint32_t(R16(c.ebx + 0x48u)) == 0x0u) goto loc_0021C95F;
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x48u)));
    ua = (c.eax & 0xFFFF);
    c.edi = R32(0x95F4F4u);
    if (ua == 0) goto loc_0021C8E4;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0021C8E4;
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_0021C8E4;
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);
    if (ua == 0) goto loc_0021C8E4;
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x48u)));
    if ((c.eax & 0xFFFF) != 0) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0021C8B7;
    }
    c.eax = 0u;
    goto loc_0021C8DD;
loc_0021C8B7:
    c.edx = 0u;
    SetLow16(c.edx, (c.eax & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.edx = c.edx - 1u;
    c.ecx = (c.edx & 0xFFFF);
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) {
        c.eax = 0u;
        goto loc_0021C8DD;
    }
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
loc_0021C8DD:
    c.edx = c.eax;
    CallAt(c, 0x002BA1C0, 0x0021C8E4);
loc_0021C8E4:
    W16(c.ebx + 0x48u, uint16_t(0x0u));
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x48u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_0021C95F;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0021C95F;
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_0021C95F;
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);
    if (ua == 0) goto loc_0021C95F;
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x48u)));
    if ((c.eax & 0xFFFF) != 0) {
        if ((c.eax & 0xFFFF) != 0xFFFFu) goto loc_0021C934;
    }
    c.ecx = 0u;
    goto loc_0021C958;
loc_0021C934:
    c.edx = 0u;
    SetLow16(c.edx, (c.eax & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.edx = c.edx - 1u;
    c.ecx = (c.edx & 0xFFFF);
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_0021C958;
    c.edx = R32(c.ecx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edx;
    c.ecx = c.eax;
loc_0021C958:
    c.eax = c.ebx;
    CallAt(c, 0x002BA360, 0x0021C95F);
loc_0021C95F:
    c.eax = R32(c.ebp + 0x4u);
    if (R32(c.esi + 0x4u) != c.eax) {
        c.edx = R32(c.eax + 0x4u);
        c.ecx = R32(0x98540Cu);
        if (int32_t(c.ecx) <= int32_t(R32(c.esi + c.edx * 4 + 0x8u))) goto loc_0021C987;
        if (int32_t(c.ecx) <= int32_t(R32(c.esi + 0x8u))) goto loc_0021C987;
    }
    c.eax = R32(c.eax + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x002BA0D0, 0x0021C984);
    c.esp = c.esp + 0x4u;
loc_0021C987:
    c.eax = R32(c.ebp + 0x818u);
    if (c.eax != 0) goto loc_0021C826;
loc_0021C995:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
loc_0021C99E:
    c.edx = R32(c.ebp + 0x4u);
    c.ecx = 0u;
    SetLow16(c.ecx, uint32_t(R16(c.esi)));
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00200960, 0x0021C9AD);
    c.edi = Pop(c);
    c.esi = Pop(c);
    W32(c.ebp + 0x818u, 0x0u);
    c.ebp = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// Actor_FindNearbyCoverNode (0021C9D0): a cover node near the actor (in: ECX, EAX)
void Actor_FindNearbyCoverNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.edx = R32(0x98540Cu);
    Push(c, c.ebx);
    c.ebx = c.ecx;
    ua = uint32_t(R16(c.ebx + 0x740u)); ub = 0x0u;
    Push(c, c.esi);
    c.esi = c.eax;
    if (int16_t(ua) > int16_t(ub)) goto loc_0021CA38;
    c.ecx = R32(c.ebx + 0x39Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0021CA20;
    Push(c, c.ebp);
    c.ebp = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    ua = c.ecx; ub = c.ebp;
    c.ebp = Pop(c);
    if (ua != ub) goto loc_0021CA20;
    c.eax = R32(c.eax * 8 + 0x97A968u);
    if (c.eax == 0) goto loc_0021CA20;
    c.ecx = R32(c.eax + 0x244u);
    if (c.ecx != 0) goto loc_0021CA28;
loc_0021CA20:
    if (int32_t(c.edx) >= int32_t(R32(c.ebx + 0x7C0u))) goto loc_0021CA38;
loc_0021CA28:
    c.esi = Pop(c);
    W32(c.ebx + 0x818u, 0x0u);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_0021CA38:
    c.eax = R32(c.ebx + 0x818u);
    if (c.eax == 0) {
        if (c.esi == 0xFFFFFFFFu) goto loc_0021CB29;
        c.edx = c.edx - R32(c.ebx + 0x81Cu);
        if (int32_t(c.edx) < int32_t(c.esi)) goto loc_0021CB29;
        c.eax = R32(c.ebx);
        c.ecx = R32(c.eax + 0x140u);
        W32(c.ebx + 0x1350u, c.ecx);
        c.edx = R32(c.eax + 0x144u);
        W32(c.ebx + 0x1354u, c.edx);
        c.eax = R32(c.eax + 0x148u);
        Push(c, 0x201640u);
        W32(c.ebx + 0x1358u, c.eax);
        c.eax = R32(c.ebx + 0x4u);
        c.ecx = R32(c.eax + 0x18u);
        Push(c, 0x0u);
        Push(c, 0x42A00000u);
        c.eax = c.eax + 0xCu;
        Push(c, c.ecx);
        Push(c, c.eax);
        c.eax = 0x1FFCu;
        CallAt(c, 0x001FFE10, 0x0021CAA0);
        c.edx = R32(0x98540Cu);
    }
    c.eax = R32(c.ebx + 0x818u);
    ua = c.eax;
    W32(c.ebx + 0x81Cu, c.edx);
    if (ua == 0) goto loc_0021CB29;
    c.eax = c.eax - 1u;
    W32(c.ebx + 0x818u, c.eax);
    c.esi = R32(c.ebx + c.eax * 4 + 0x7F0u);
    Push(c, c.ebx);
    c.eax = c.esi;
    CallAt(c, 0x0021B390, 0x0021CACC);
    ua = c.eax;
    c.eax = R32(c.ebx + 0x4u);
    if (ua != 0) {
        c.edx = 0u;
        SetLow16(c.edx, uint32_t(R16(c.esi)));
        Push(c, c.edx);
        Push(c, c.eax);
        CallAt(c, 0x00200960, 0x0021CADF);
        c.esi = Pop(c);
        W32(c.ebx + 0x818u, 0x0u);
        c.eax = 0x1u;
        c.ebx = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    SetLow16(c.ecx, uint32_t(R16(c.esi)));
    if ((c.ecx & 0xFFFF) == uint32_t(R16(c.eax + 0x48u))) {
        W16(c.esp + 0x8u, uint16_t(0x0u));
        c.edx = R32(c.esp + 0x8u);
        Push(c, c.edx);
        Push(c, c.eax);
        CallAt(c, 0x00200960, 0x0021CB0D);
    }
    c.ebx = R32(c.ebx + 0x4u);
    c.ecx = c.ebx;
    c.eax = c.esi;
    CallAt(c, 0x002B1210, 0x0021CB19);
    if (c.eax == 0) goto loc_0021CB29;
    c.eax = R32(c.ebx + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x002BA0D0, 0x0021CB26);
    c.esp = c.esp + 0x4u;
loc_0021CB29:
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Actor_Cover_FindBetterCover (0021D590): a better cover node than the actor's (in: ECX, EAX)
void Actor_Cover_FindBetterCover(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.ebx = c.eax;
    c.ecx = R32(c.ebx + 0x4u);
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x48u)));
    ua = (c.eax & 0xFFFF);
    Push(c, c.esi);
    if (ua == 0) goto loc_0021D6CD;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_0021D6CD;
    c.esi = R32(0x95F4F4u);
    c.edx = 0u;
    SetLow16(c.edx, (c.eax & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.edx = c.edx - 1u;
    c.edx = (c.edx & 0xFFFF);
    c.edx = R32(c.esi + c.edx * 4 + 0x8u);
    if (c.edx == 0) goto loc_0021D6CD;
    c.esi = R32(c.edx + 0x10u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.esi;
    ua = c.eax;
    W32(c.esp + 0x8u, c.eax);
    if (ua == 0) goto loc_0021D6CD;
    c.eax = R32(c.ebx + 0x8u);
    if (R32(c.ebx + 0xA4u) != c.eax) goto loc_0021D6CD;
    if (c.eax != 0x1u) goto loc_0021D6CD;
    c.eax = R32(c.ecx + 0x3Cu);
    if (c.eax == 0) goto loc_0021D6CD;
    c.eax = R32(c.ecx + 0x18u);
    Push(c, c.edi);
    SetLow16(c.edi, uint32_t(R16(c.ecx + 0x48u)));
    Push(c, 0x201640u);
    Push(c, 0x201F60u);
    Push(c, 0x42A00000u);
    Push(c, c.eax);
    c.ecx = c.ecx + 0xCu;
    Push(c, c.ecx);
    c.eax = 0x1FFCu;
    CallAt(c, 0x001FFE10, 0x0021D62E);
    c.eax = R32(c.ebx + 0x818u);
    if (c.eax == 0) goto loc_0021D65C;
    c.eax = 0u;
    c.ecx = c.ebx;
    CallAt(c, 0x0021C9D0, 0x0021D641);
    if (c.eax != 0) goto loc_0021D65C;
loc_0021D645:
    c.eax = R32(c.ebx + 0x818u);
    if (c.eax == 0) goto loc_0021D65C;
    c.eax = 0u;
    c.ecx = c.ebx;
    CallAt(c, 0x0021C9D0, 0x0021D658);
    if (c.eax == 0) goto loc_0021D645;
loc_0021D65C:
    c.esi = R32(c.ebx + 0x4u);
    ua = uint32_t(R16(c.esi + 0x48u)); ub = (c.edi & 0xFFFF);
    c.eax = c.esi + 0x48u;
    c.edi = Pop(c);
    if (ua == ub) goto loc_0021D6A7;
    Push(c, 0x1u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    CallAt(c, 0x002BA010, 0x0021D674);
    Push(c, c.eax);
    CallAt(c, 0x00219E60, 0x0021D67A);
    if (c.eax == 0) goto loc_0021D69E;
    W32(c.ebx + 0x28u, 0x64u);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.ebx + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    W32(c.ebx + 0x34u, c.edx);
loc_0021D69E:
    c.esi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
loc_0021D6A7:
    CallAt(c, 0x002BA010, 0x0021D6AC);
    c.ecx = R32(c.esi + 0x3Cu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x00204610, 0x0021D6B7);
    c.eax = R32(c.ebx + 0x820u);
    if (c.eax != 0) goto loc_0021D69E;
    c.esi = 0x2u;
    c.eax = c.ebx;
    CallAt(c, 0x00200110, 0x0021D6CD);
loc_0021D6CD:
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Actor_FinishSpawnAll (0021DFC0): the spawn of every new actor finished (in: ECX)
void Actor_FinishSpawnAll(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;
    Push(c, c.ebp);
    c.ebp = R32(0x97D36Cu);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0x97D370u;
    c.ebp = c.ebp * 4 + 0x97D370u;
    if (c.ebp == c.edi) goto loc_0021E085;
loc_0021DFE0:
    c.esi = R32(c.edi);
    if (c.esi == 0) goto loc_0021E07A;
    SetLow8(c.ecx, uint32_t(R8(c.esi)));
    if ((c.ecx & 0xFF) != 0xBu) {
        if ((c.ecx & 0xFF) != 0xCu) goto loc_0021E07A;
    }
    c.eax = R32(c.esi + 0x25Cu);
    if (c.eax != 0) {
        c.edx = c.eax + 0x6u;
        goto loc_0021E00B;
    }
    c.edx = 0u;
loc_0021E00B:
    if ((c.ecx & 0xFF) != 0xCu) goto loc_0021E07A;
    c.eax = R32(c.esi + 0x220u);
    if (c.eax == 0xFFFFFFFFu) {
        c.eax = R32(0x95F638u);
        c.eax = R32(c.eax + 0x34u);
    }
    Push(c, 0x0u);
    W8(c.esp + 0x10u, uint8_t(0x0u));
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.ecx);
    c.ecx = R32(0x95F718u);
    c.edx = c.edx + 0x6u;
    Push(c, c.edx);
    c.edx = c.esp + 0x1Cu;
    Push(c, c.edx);
    Push(c, c.ecx);
    c.edx = c.eax;
    CallAt(c, 0x0002BF80, 0x0021E046);
    c.edx = R32(c.esp + 0x10u);
    c.eax = R32(c.edx + 0x4u);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua != ub) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) {
            c.eax = c.eax - 1u;
            if (c.eax != 0) goto loc_0021E07A;
            W32(c.esi + 0x3B4u, 0x3u);
            goto loc_0021E07A;
        }
        W32(c.esi + 0x3B4u, 0x2u);
        goto loc_0021E07A;
    }
    W32(c.esi + 0x3B4u, 0x1u);
loc_0021E07A:
    c.edi = c.edi + 0x4u;
    if (c.edi != c.ebp) goto loc_0021DFE0;
loc_0021E085:
    c.edx = 0x985384u;
    c.ebx = c.ebx;
loc_0021E090:
    c.eax = R32(c.edx);
    if (c.eax == 0) goto loc_0021E0B1;
    c.ecx = R32(c.eax + 0x1360u);
    if (int32_t(c.ecx) < 0) goto loc_0021E0B1;
    c.ecx = R32(c.eax + 0x4u);
    c.ecx = R32(c.ecx + 0x4u);
    c.esi = 0x1u;
    c.esi = c.esi << (c.ecx & 31);
    if (c.esi != 0) goto loc_0021E0C3;
loc_0021E0B1:
    c.edx = c.edx + 0x4u;
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0021E090;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
loc_0021E0C3:
    c.esi = c.eax;
    CallAt(c, 0x0021CCA0, 0x0021E0CA);
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x1382u)))));
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) >= int32_t(0x20u)) goto loc_0021E10C;
    c.edx = c.eax * 4 + 0x985384u;
    c.edi = c.edi;
loc_0021E0E0:
    c.eax = R32(c.edx);
    if (c.eax == 0) goto loc_0021E101;
    c.ecx = R32(c.eax + 0x1360u);
    if (int32_t(c.ecx) < 0) goto loc_0021E101;
    c.ecx = R32(c.eax + 0x4u);
    c.ecx = R32(c.ecx + 0x4u);
    c.esi = 0x1u;
    c.esi = c.esi << (c.ecx & 31);
    if (c.esi != 0) goto loc_0021E0C3;
loc_0021E101:
    c.edx = c.edx + 0x4u;
    if (int32_t(c.edx) < int32_t(0x985404u)) goto loc_0021E0E0;
loc_0021E10C:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Actor_Pain_Think (0021EBB0): the actor's think in pain (in: ECX, EDX)
void Actor_Pain_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.ecx = R32(c.edi + 0xC0u);
    W32(c.edi + 0x13E8u, 0x831F68u);
    c.eax = R32(0x98540Cu);
    c.ebx = 0u;
    ua = c.eax; ub = c.ecx;
    c.ebp = c.edx;
    if (int32_t(ua) <= int32_t(ub)) goto loc_0021EC49;
    c.ecx = R32(c.edi + 0x24Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021EC0E;
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);
    c.ecx = c.ecx >> 8u;
    if (c.ecx != c.edx) goto loc_0021EC0E;
    c.eax = R32(c.eax * 8 + 0x8DD228u);
    if (c.eax == c.ebx) goto loc_0021EC0E;
    c.eax = R32(c.eax + 0x10u);
    c.eax = c.eax >> 3u;
    SetLow8(c.eax, ~(c.eax & 0xFF));
    c.eax = c.eax & 0x1u;
    if (c.eax != c.ebx) goto loc_0021EC49;
loc_0021EC0E:
    c.ecx = R32(c.edi + 0xA0u);
    W32(c.edi + c.ecx * 8 + 0x38u, 0x3u);
    c.edx = R32(c.edi + 0xA0u);
    W32(c.edi + c.edx * 8 + 0x3Cu, c.ebx);
    c.ecx = R32(c.edi + 0xA0u);
    c.ecx = c.ecx + 1u;
    c.eax = c.edi;
    W32(c.edi + 0xA0u, c.ecx);
    CallAt(c, 0x001FD860, 0x0021EC3A);
    W32(c.edi + 0xBCu, R32(c.edi + 0xBCu) - 1u);
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c);
loc_0021EC49:
    c.eax = R32(0x97A750u);
    Push(c, c.esi);
    c.esi = R32(c.edi);
    Push(c, c.eax);
    CallAt(c, 0x002B75C0, 0x0021EC57);
    c.ecx = R32(c.edi);
    if (R32(c.ecx + 0x374u) == c.ebx) goto loc_0021EC9C;
    c.edx = R32(0x98540Cu);
    c.edx = c.edx - R32(c.edi + 0xC0u);
    if (int32_t(c.edx) < int32_t(0x1F4u)) goto loc_0021EC9C;
    c.ecx = R32(c.edi + 0x4u);
    c.edx = R32(c.ecx);
    c.ecx = R32(c.ecx + 0x4u);
    Push(c, c.ebx);
    c.eax = c.edx + 0x140u;
    Push(c, c.eax);
    c.eax = 0x1u;
    c.eax = c.eax << (c.ecx & 31);
    Push(c, 0x5u);
    Push(c, c.edx);
    CallAt(c, 0x00214A90, 0x0021EC94);
    c.ecx = R32(c.edi);
    W32(c.ecx + 0x374u, c.ebx);
loc_0021EC9C:
    c.ecx = R32(c.edi + 0x12A0u);
    if (c.ecx != c.ebx) {
        c.esi = c.edi;
        CallAt(c, 0x00200050, 0x0021ECAD);
    }
    Push(c, c.edi);
    CallAt(c, 0x002135D0, 0x0021ECB3);
    Push(c, 0x1u);
    Push(c, c.edi);
    CallAt(c, 0x002185C0, 0x0021ECBB);
    c.esi = c.edi;
    W32(c.edi + 0x12Cu, 0x1u);
    W32(c.edi + 0x254u, 0x987B78u);
    W32(c.edi + 0x27Cu, 0x4u);
    W8(c.edi + 0x285u, uint8_t((c.ebx & 0xFF)));
    CallAt(c, 0x00205DD0, 0x0021ECE6);
    c.ebx = c.ebp;
    c.eax = c.edi;
    CallAt(c, 0x0021EA60, 0x0021ECEF);
    c.esi = Pop(c);
    c.edi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_Negotiation_Think (0021F010): the actor's think while it crosses a negotiation node (in: ECX, EDX)
void Actor_Negotiation_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.eax = R32(c.edi + 0x268u);
    ua = c.eax; ub = 0x1u;
    c.ebx = c.edx;
    c.ecx = 0x6u;
    if (ua == ub) {
        c.ecx = 0x4u;
        goto loc_0021F038;
    }
    if (c.eax != 0x3u) goto loc_0021F038;
    c.ecx = 0x5u;
loc_0021F038:
    c.eax = c.edi + 0x258u;
    W32(c.edi + 0x254u, c.eax);
    c.eax = R32(c.edi + 0x280u);
    if (c.eax != 0) {
        W32(c.edi + 0x27Cu, c.eax);
        goto loc_0021F05C;
    }
    W32(c.edi + 0x27Cu, c.ecx);
loc_0021F05C:
    c.esi = c.edi;
    W8(c.edi + 0x285u, uint8_t(0x1u));
    CallAt(c, 0x00205DD0, 0x0021F06A);
    c.ecx = R32(c.edi + 0x24Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021F109;
    c.esi = R32(c.eax * 8 + 0x8DD22Cu);
    c.edx = c.ecx;
    c.edx = c.edx >> 8u;
    if (c.edx != c.esi) goto loc_0021F109;
    c.edx = R32(c.eax * 8 + 0x8DD228u);
    if (c.edx == 0) goto loc_0021F109;
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021F109;
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);
    c.ecx = c.ecx >> 8u;
    if (c.ecx != c.edx) goto loc_0021F109;
    c.eax = R32(c.eax * 8 + 0x8DD228u);
    if (c.eax == 0) goto loc_0021F109;
    c.eax = R32(c.eax + 0x10u);
    c.eax = c.eax >> 3u;
    SetLow8(c.eax, ~(c.eax & 0xFF));
    c.eax = c.eax & 0x1u;
    if (c.eax == 0) goto loc_0021F109;
    c.ecx = R32(c.edi + 0x12A0u);
    ua = c.ecx;
    W32(c.edi + 0x13E8u, 0x83CF54u);
    if (ua != 0) {
        c.esi = c.edi;
        CallAt(c, 0x00200050, 0x0021F0EE);
    }
    Push(c, c.edi);
    CallAt(c, 0x002135D0, 0x0021F0F4);
    Push(c, 0x1u);
    Push(c, c.edi);
    CallAt(c, 0x002185C0, 0x0021F0FC);
    c.eax = c.edi;
    CallAt(c, 0x0021EA60, 0x0021F103);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
loc_0021F109:
    c.esi = c.edi + 0x3C0u;
    Push(c, c.ebp);
    c.eax = c.esi;
    CallAt(c, 0x001FE3C0, 0x0021F117);
    c.ebx = R32(c.edi);
    c.ebx = c.ebx + 0x140u;
    c.ebp = c.eax;
    CallAt(c, 0x001FEE70, 0x0021F126);
    c.ebx = 0u;
    Push(c, 0x1u);
    Push(c, c.ebx);
    W16(c.esi + 0x380u, uint16_t((c.ebx & 0xFFFF)));
    W16(c.esi + 0x382u, uint16_t((c.ebx & 0xFFFF)));
    c.ecx = R32(c.edi + 0x77Cu);
    Push(c, c.ebx);
    c.eax = c.edi + 0x750u;
    Push(c, c.eax);
    c.ecx = c.ecx | 0x180u;
    Push(c, c.edi);
    c.eax = c.ebp;
    W32(c.edi + 0x7C4u, c.ebx);
    W32(c.edi + 0x77Cu, c.ecx);
    CallAt(c, 0x0021A030, 0x0021F161);
    c.ecx = R32(c.edi + 0x77Cu);
    c.edx = R32(c.edi + 0xA0u);
    c.ecx = c.ecx & 0xFFFFFEFFu;
    c.ecx = c.ecx | 0x80u;
    W32(c.edi + 0x77Cu, c.ecx);
    W32(c.edi + c.edx * 8 + 0x38u, 0x3u);
    c.eax = R32(c.edi + 0xA0u);
    W32(c.edi + c.eax * 8 + 0x3Cu, c.ebx);
    c.ecx = R32(c.edi + 0xA0u);
    c.ecx = c.ecx + 1u;
    c.eax = c.edi;
    W32(c.edi + 0xA0u, c.ecx);
    CallAt(c, 0x001FD860, 0x0021F1A5);
    c.eax = R32(c.edi + 0xBCu);
    c.eax = c.eax - 1u;
    c.ebp = Pop(c);
    W32(c.edi + 0xBCu, c.eax);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0x1u;
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_Death_Think (00220050): the actor's think while it dies (in: ECX, EDX)
void Actor_Death_Think(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.ecx;
    c.eax = R32(c.esi + 0x28u);
    Push(c, c.edi);
    c.edi = 0x190u;
    ua = c.eax; ub = c.edi;
    c.ebx = c.edx;
    W32(c.esi + 0x13E8u, 0x831F60u);
    if (ua != ub) goto loc_002200A2;
    c.eax = R32(0x98540Cu);
    c.eax = c.eax - R32(c.esi + 0x2Cu);
    if (int32_t(c.eax) < int32_t(0x2EEu)) goto loc_002200A2;
    Push(c, c.esi);
    CallAt(c, 0x00214BD0, 0x00220082);
    W32(c.esi + 0x28u, 0x191u);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.esi + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    W32(c.esi + 0x34u, c.edx);
loc_002200A2:
    c.eax = R32(c.esi + 0x250u);
    c.edx = 0x987B48u;
    if (c.eax != c.edx) goto loc_00220103;
    c.ecx = R32(c.esi + 0x24Cu);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002200EF;
    Push(c, c.ebp);
    c.ebp = R32(c.eax * 8 + 0x8DD22Cu);
    c.ecx = c.ecx >> 8u;
    ua = c.ecx; ub = c.ebp;
    c.ebp = Pop(c);
    if (ua != ub) goto loc_002200EF;
    c.eax = R32(c.eax * 8 + 0x8DD228u);
    if (c.eax == 0) goto loc_002200EF;
    c.eax = R32(c.eax + 0x10u);
    c.eax = c.eax >> 3u;
    SetLow8(c.eax, ~(c.eax & 0xFF));
    c.eax = c.eax & 0x1u;
    if (c.eax != 0) goto loc_00220103;
loc_002200EF:
    if (R32(c.esi + 0x28u) != c.edi) goto loc_002200FA;
    Push(c, c.esi);
    CallAt(c, 0x00214BD0, 0x002200FA);
loc_002200FA:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0x2u;
    c.ebx = Pop(c);
    return Ret(c);
loc_00220103:
    c.eax = R32(c.esi + 0x280u);
    ua = c.eax;
    W32(c.esi + 0x12Cu, 0x1u);
    W32(c.esi + 0x254u, c.edx);
    if (ua != 0) {
        W32(c.esi + 0x27Cu, c.eax);
        goto loc_0022012F;
    }
    W32(c.esi + 0x27Cu, 0x4u);
loc_0022012F:
    W8(c.esi + 0x285u, uint8_t(0x0u));
    CallAt(c, 0x00205DD0, 0x0022013B);
    c.eax = c.esi;
    CallAt(c, 0x0021EA60, 0x00220142);
    c.eax = R32(c.esi + 0x198u);
    if (c.eax != 0) {
        c.eax = R32(c.esi);
        Push(c, 0x1u);
        CallAt(c, 0x00211DB0, 0x00220155);
        c.esp = c.esp + 0x4u;
    }
    c.eax = R32(c.esi + 0x24u);
    c.ecx = R32(0x98540Cu);
    c.eax = c.eax + 0x1F4u;
    if (int32_t(c.ecx) >= int32_t(c.eax)) {
        c.ecx = R32(c.esi);
        W32(c.ecx + 0x134u, 0x4000000u);
        c.edi = R32(c.esi);
        CallAt(c, 0x002D7FE0, 0x0022017D);
        c.edx = R32(c.esi);
        c.eax = R32(c.edx + 0x238u);
        c.ecx = R32(c.eax + 0x568u);
        if (c.ecx != 0) goto loc_002200FA;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}

// ClientCommand (002507D0): a client's command run by name
void ClientCommand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x400u;
    c.eax = R32(c.esp + 0x404u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.esi = 0u;
    c.edi = c.edi & 0xFFFu;
    ua = c.edi; ub = 0x540u;
    W16(c.esp + 0x406u, uint16_t((c.esi & 0xFFFF)));
    W8(c.esp + 0x8u, uint8_t(0x0u));
    if (int32_t(ua) >= int32_t(ub)) goto loc_0025094D;
    Push(c, c.ebx);
    c.ebx = c.eax;
    c.eax = R32(c.edi * 8 + 0x97A96Cu);
    c.ebx = c.ebx >> 12u;
    if (c.ebx != c.eax) goto loc_0025094C;
    Push(c, c.ebp);
    c.ebp = R32(c.edi * 8 + 0x97A968u);
    if (c.ebp == c.esi) goto loc_0025094B;
    if (R32(c.ebp + 0x23Cu) == c.esi) goto loc_0025094B;
    ua = R32(0x934248u); ub = c.esi;
    c.eax = 0x82DFEBu;
    if (ua > ub) {
        c.eax = R32(0x92DF90u);
    }
    Push(c, 0x3FDu);
    Push(c, c.eax);
    c.eax = c.esp + 0x18u;
    Push(c, c.eax);
    CallAt(c, 0x001EED80, 0x00250855);
    c.esp = c.esp + 0xCu;
    W8(c.esp + 0x40Du, uint8_t(0x0u));
loc_00250860:
    c.ecx = R32(c.esi * 8 + 0x8DDAE0u);
    Push(c, 0xFFFFFFFu);
    Push(c, c.ecx);
    c.edx = c.esp + 0x18u;
    Push(c, c.edx);
    CallAt(c, 0x000441C0, 0x00250877);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002508DC;
    c.esi = c.esi + 1u;
    if (c.esi < 0x12u) goto loc_00250860;
    c.esi = 0u;
    goto loc_00250890;
loc_00250890:
    c.eax = R32(c.esi * 8 + 0x8DDB70u);
    Push(c, 0xFFFFFFFu);
    Push(c, c.eax);
    c.ecx = c.esp + 0x18u;
    Push(c, c.ecx);
    CallAt(c, 0x000441C0, 0x002508A7);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002508EE;
    c.esi = c.esi + 1u;
    if (c.esi < 0x10u) goto loc_00250890;
    c.eax = 0u;
    if (int32_t(c.edi) >= int32_t(0x540u)) goto loc_002508CE;
    if (c.ebx != R32(c.edi * 8 + 0x97A96Cu)) goto loc_002508CE;
    c.eax = R32(c.edi * 8 + 0x97A968u);
loc_002508CE:
    c.ecx = R32(c.eax + 0x224u);
    if (c.ecx != 0) goto loc_00250904;
    c.esi = 0u;
    goto loc_00250939;
loc_002508DC:
    CallAt(c, R32(c.esi * 8 + 0x8DDAE4u), 0x002508E3);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
loc_002508EE:
    Push(c, c.ebp);
    CallAt(c, R32(c.esi * 8 + 0x8DDB74u), 0x002508F6);
    c.esp = c.esp + 0x4u;
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
loc_00250904:
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00250929;
    c.esi = R32(c.eax * 8 + 0x97A96Cu);
    c.ecx = c.ecx >> 12u;
    if (c.ecx != c.esi) goto loc_00250929;
    c.edx = R32(c.eax * 8 + 0x97A968u);
loc_00250929:
    c.eax = R32(c.edx + 0x23Cu);
    if (c.eax == 0) goto loc_0025094B;
    c.esi = R32(0x927E8Cu);
loc_00250939:
    Push(c, 0x83BAC4u);
    Push(c, 0x82DDD4u);
    CallAt(c, 0x002BFD10, 0x00250948);
    c.esp = c.esp + 0x8u;
loc_0025094B:
    c.ebp = Pop(c);
loc_0025094C:
    c.ebx = Pop(c);
loc_0025094D:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
}

// Actor_EnterProne (00265900): the actor goes prone (in: EDI, EBX)
void Actor_EnterProne(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x1Cu;
    c.eax = R32(c.edi + 0x19Cu);
    Push(c, c.esi);
    c.esi = c.edi + 0x198u;
    c.edx = 0u;
    if (c.eax == c.edx) goto loc_00265942;
    if (R32(c.esi) != c.edx) goto loc_00265942;
    c.ecx = R32(c.esi + 0x8u);
    if (c.ecx == c.edx) goto loc_002659ED;
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_002659E0;
    c.eax = c.eax - c.ecx;
    if (int32_t(c.eax) >= int32_t(R32(0x98540Cu))) goto loc_002659ED;
    W32(c.esi + 0x4u, c.edx);
loc_00265942:
    W32(c.esi, c.edx);
    c.edx = R32(0x98540Cu);
    Push(c, 0x42340000u);
    W32(c.edi + 0x19Cu, c.edx);
    Push(c, 0x1u);
    Push(c, 0x2601E0u);
    W32(c.edi + 0x1A0u, c.ebx);
    c.edx = R32(0x82E118u);
    c.eax = R32(0x82E110u);
    c.ecx = R32(0x82E114u);
    Push(c, 0x2601A0u);
    W32(c.esp + 0x28u, c.edx);
    c.edx = c.esp + 0x20u;
    Push(c, c.edx);
    Push(c, 0x1u);
    c.edx = c.edi + 0x1ACu;
    Push(c, c.edx);
    W32(c.esp + 0x2Cu, c.eax);
    c.eax = R32(0x82E11Cu);
    c.edx = c.edi + 0x1A8u;
    Push(c, c.edx);
    W32(c.esp + 0x3Cu, c.eax);
    c.eax = R32(c.edi);
    c.edx = c.edi + 0x1A4u;
    Push(c, c.edx);
    c.edx = R32(c.eax + 0x154u);
    Push(c, c.edx);
    c.edx = R32(0x98A550u);
    W32(c.esp + 0x3Cu, c.ecx);
    c.ecx = R32(c.eax + 0x224u);
    Push(c, 0x41C00000u);
    Push(c, c.edx);
    c.eax = c.eax + 0x140u;
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ecx = 0u;
    CallAt(c, 0x002DCC60, 0x002659D2);
    c.esp = c.esp + 0x38u;
    W32(c.edi + 0x194u, c.eax);
loc_002659DB:
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
loc_002659E0:
    c.ecx = c.ecx + c.eax;
    if (int32_t(c.ecx) >= int32_t(R32(0x98540Cu))) goto loc_002659ED;
    W32(c.esi + 0x8u, c.edx);
loc_002659ED:
    c.eax = R32(c.edi + 0x1A0u);
    if (c.eax == c.edx) goto loc_002659DB;
    if (c.ebx == c.eax) goto loc_002659DB;
    c.ecx = R32(0x98540Cu);
    CallAt(c, 0x002AD770, 0x00265A06);
    LoadSS(c, 1, R32(0x83EB20u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.ecx = R32(0x98540Cu);
        c.xmm[1].f[0] = float(int32_t(c.ebx));
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));
        c.ecx = c.ecx - c.eax;
        W32(c.edi + 0x19Cu, c.ecx);
    }
    W32(c.edi + 0x1A0u, c.ebx);
    c.esi = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// PathNode_ListInCylinder_r (002A9E00): the path nodes of a tree branch in a cylinder listed (in: ECX)
void PathNode_ListInCylinder_r(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x8u);
    c.eax = R32(c.esi);
    ua = c.eax;
    Push(c, c.edi);
    c.edi = c.ecx;
    if (int32_t(ua) < 0) goto loc_002A9E6B;
    LoadSS(c, 1, R32(0x929B30u));
    goto loc_002A9E20;
loc_002A9E20:
    LoadSS(c, 0, R32(c.eax * 4 + 0x929B24u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x4u);
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);
    if (fa >= fb) {
        c.eax = R32(c.esi + 0x8u);
        Push(c, c.eax);
        c.ecx = c.edi;
        CallAt(c, 0x002A9E00, 0x002A9E44);
        LoadSS(c, 1, R32(0x929B30u));
        LoadSS(c, 0, R32(c.esp + 0xCu));
    }
    c.xmm[2] = X86Xmm{};
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];
    if (!(c.xmm[0].f[0] >= c.xmm[2].f[0])) goto loc_002A9F44;
    c.esi = R32(c.esi + 0xCu);
    c.eax = R32(c.esi);
    if (int32_t(c.eax) >= 0) goto loc_002A9E20;
loc_002A9E6B:
    c.eax = R32(c.esi + 0xCu);
    c.edx = 0u;
    ua = c.eax;
    Push(c, c.ebp);
    c.ebp = R32(c.esi + 0x8u);
    if (int32_t(ua) <= 0) goto loc_002A9F43;
    LoadSS(c, 5, R32(0x929B38u));
    LoadSS(c, 6, R32(0x929B2Cu));
    LoadSS(c, 2, R32(0x929B34u));
    LoadSS(c, 3, R32(0x929B28u));
    LoadSS(c, 4, R32(0x929B24u));
    c.edi = R32(0x929B48u);
    Push(c, c.ebx);
    goto loc_002A9EB0;
loc_002A9EB0:
    c.eax = R32(c.ebp + c.edx * 4);
    LoadSS(c, 0, R32(c.eax + 0x44u));
    LoadSS(c, 1, R32(c.eax + 0x48u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];
    c.xmm[7] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[1].f[0];
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[7].f[0];
    if (!(c.xmm[2].f[0] >= c.xmm[1].f[0])) goto loc_002A9F30;
    c.ecx = R32(c.eax + 0x28u);
    c.ebx = 0x1u;
    c.ebx = c.ebx << (c.ecx & 31);
    c.ecx = R32(0x929B3Cu);
    if ((c.ecx & c.ebx) == 0) goto loc_002A9F30;
    c.ebx = R32(0x8DB4A0u);
    if (c.ebx == 0) goto loc_002A9F03;
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x1u) == 0) goto loc_002A9F03;
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_002A9F30;
loc_002A9F03:
    LoadSS(c, 0, R32(c.eax + 0x4Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];
    c.xmm[7] = c.xmm[0];
    c.xmm[7].f[0] = c.xmm[7].f[0] * c.xmm[0].f[0];
    if (c.xmm[7].f[0] > c.xmm[5].f[0]) goto loc_002A9F30;
    if (c.edi == R32(0x929B44u)) goto loc_002A9F3C;
    c.ecx = R32(0x929B40u);
    W32(c.ecx + c.edi * 8, c.eax);
    W32(c.ecx + c.edi * 8 + 0x4u, c.xmm[1].u[0]);
    c.edi = c.edi + 1u;
loc_002A9F30:
    c.eax = R32(c.esi + 0xCu);
    c.edx = c.edx + 1u;
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_002A9EB0;
loc_002A9F3C:
    W32(0x929B48u, c.edi);
    c.ebx = Pop(c);
loc_002A9F43:
    c.ebp = Pop(c);
loc_002A9F44:
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// PathNode_Next (002B0670): the next path node of a type after one (in: ECX, EAX)
void PathNode_Next(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);
    c.eax = uint32_t(R16(c.eax));
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.eax = c.eax & 0x1FFu;
    c.ecx = c.ecx - 1u;
    c.edi = (c.ecx & 0xFFFF);
    c.ecx = R32(c.ebx + c.edi * 4 + 0x8u);
    c.esi = R32(c.ecx + 0x4u);
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) >= int32_t(c.esi)) goto loc_002B06C4;
    c.ebx = R32(c.ecx + 0x10u);
    c.edx = c.eax;
    c.edx = c.edx << 7u;
    c.edx = c.edx + c.ebx * 1 + 0x28u;
loc_002B06A6:
    c.ecx = R32(c.edx);
    c.ebp = 0x1u;
    c.ebp = c.ebp << (c.ecx & 31);
    if ((R32(c.esp + 0x1Cu) & c.ebp) != 0) goto loc_002B0732;
    c.eax = c.eax + 1u;
    c.edx = c.edx + 0x80u;
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002B06A6;
    c.ebx = R32(c.esp + 0x18u);
loc_002B06C4:
    c.eax = R32(c.ebx + 0x194u);
    c.edx = R32(c.eax + 0xCu);
    c.edi = c.edi + 1u;
    ua = c.edi; ub = c.edx;
    W32(c.esp + 0x10u, c.edx);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B0728;
    c.ebx = c.ebx + c.edi * 4 + 0x8u;
    c.ebx = c.ebx;
loc_002B06E0:
    c.ecx = R32(c.ebx);
    if (c.ecx == 0) goto loc_002B0720;
    c.eax = R32(c.ecx + 0x4u);
    if (c.eax == 0) goto loc_002B0720;
    c.eax = 0u;
    if (int32_t(c.esi) <= 0) goto loc_002B0720;
    c.edx = R32(c.ecx + 0x10u);
    c.edx = c.edx + 0x28u;
    c.esp = c.esp;
loc_002B0700:
    c.ecx = R32(c.edx);
    c.ebp = 0x1u;
    c.ebp = c.ebp << (c.ecx & 31);
    c.ecx = R32(c.esp + 0x1Cu);
    if ((c.ecx & c.ebp) != 0) goto loc_002B073F;
    c.eax = c.eax + 1u;
    c.edx = c.edx + 0x80u;
    if (int32_t(c.eax) < int32_t(c.esi)) goto loc_002B0700;
    c.edx = R32(c.esp + 0x10u);
loc_002B0720:
    c.edi = c.edi + 1u;
    c.ebx = c.ebx + 0x4u;
    if (int32_t(c.edi) < int32_t(c.edx)) goto loc_002B06E0;
loc_002B0728:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x8);
loc_002B0732:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.eax << 7u;
    c.ebp = Pop(c);
    c.eax = c.eax + c.ebx;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x8);
loc_002B073F:
    c.edx = R32(c.esp + 0x18u);
    c.ecx = R32(c.edx + c.edi * 4 + 0x8u);
    c.edx = R32(c.ecx + 0x10u);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.eax << 7u;
    c.ebp = Pop(c);
    c.eax = c.eax + c.edx;
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c, 0x8);
}

// PathNodeTree_ScanUnclaimedInDepthRange (002B9190): the unclaimed path nodes of the tree in a depth range (in: EAX)
void PathNodeTree_ScanUnclaimedInDepthRange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;
    c.ecx = R32(c.esp + 0x14u);
    c.ecx = R32(c.ecx + 0x194u);
    c.edx = R32(c.ecx + 0x8u);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = 0u;
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x8u, c.esi);
    c.ebp = 0x7FFFFFFFu;
    W32(c.esp + 0xCu, c.eax);
    W32(c.esp + 0x14u, c.edx);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B927E;
    c.ecx = R32(c.ecx + 0x14u);
    c.eax = c.ecx + c.eax * 2;
    Push(c, c.ebx);
    W32(c.esp + 0x14u, c.eax);
    Push(c, c.edi);
    c.esp = c.esp;
loc_002B91D0:
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    c.esi = R32(c.esp + 0x24u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_002B9254;
    c.edi = R32(c.ecx + 0x10u);
    c.ecx = R32(c.esp + 0x30u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edi;
    c.ebx = c.eax;
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x5Cu)));
    if ((c.eax & 0xFFFF) != uint32_t(R16(c.ecx + 0x5Cu))) goto loc_002B9270;
    c.eax = R32(0x98540Cu);
    if (int32_t(c.eax) > int32_t(R32(c.ebx + 0x8u))) goto loc_002B9254;
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));
    c.esi = R32(c.esp + 0x28u);
    if (int32_t(c.edi) < int32_t(c.esi)) {
        c.esi = c.esi - c.edi;
        goto loc_002B9233;
    }
    c.eax = R32(c.esp + 0x2Cu);
    if (int32_t(c.edi) > int32_t(c.eax)) {
        c.esi = c.edi;
        c.esi = c.esi - c.eax;
        goto loc_002B9233;
    }
    c.esi = 0u;
loc_002B9233:
    if (int32_t(c.esi) > int32_t(c.ebp)) goto loc_002B9254;
    Push(c, c.ebx);
    CallAt(c, 0x002B12A0, 0x002B923D);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) {
        ua = R32(c.esp + 0x2Cu); ub = c.edi;
        c.ebp = c.esi;
        W32(c.esp + 0x10u, c.ebx);
        if (int32_t(ua) < int32_t(ub)) goto loc_002B9270;
    }
    c.edx = R32(c.esp + 0x1Cu);
loc_002B9254:
    c.ecx = R32(c.esp + 0x14u);
    c.eax = R32(c.esp + 0x18u);
    c.ecx = c.ecx + 1u;
    c.eax = c.eax + 0x2u;
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x14u, c.ecx);
    W32(c.esp + 0x18u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B91D0;
loc_002B9270:
    c.eax = R32(c.esp + 0x10u);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x10);
loc_002B927E:
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x10);
}

// PathNodeTree_ScanAvailableInDepthRange (002B9290): the available path nodes of the tree in a depth range (in: EAX)
void PathNodeTree_ScanAvailableInDepthRange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;
    c.ecx = R32(c.esp + 0x14u);
    c.ecx = R32(c.ecx + 0x194u);
    c.edx = R32(c.ecx + 0x8u);
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = 0u;
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x8u, c.esi);
    c.ebp = 0x7FFFFFFFu;
    W32(c.esp + 0xCu, c.eax);
    W32(c.esp + 0x14u, c.edx);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B9374;
    c.ecx = R32(c.ecx + 0x14u);
    c.eax = c.ecx + c.eax * 2;
    Push(c, c.ebx);
    W32(c.esp + 0x14u, c.eax);
    Push(c, c.edi);
    c.esp = c.esp;
loc_002B92D0:
    SetLow16(c.eax, uint32_t(R16(c.eax)));
    c.esi = R32(c.esp + 0x24u);
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);
    if (c.ecx == 0) goto loc_002B934A;
    c.edi = R32(c.ecx + 0x10u);
    c.ecx = R32(c.esp + 0x30u);
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    c.eax = c.eax + c.edi;
    c.ebx = c.eax;
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x5Cu)));
    if ((c.eax & 0xFFFF) != uint32_t(R16(c.ecx + 0x5Cu))) goto loc_002B9366;
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));
    c.esi = R32(c.esp + 0x28u);
    if (int32_t(c.edi) < int32_t(c.esi)) {
        c.esi = c.esi - c.edi;
        goto loc_002B9325;
    }
    c.eax = R32(c.esp + 0x2Cu);
    if (int32_t(c.edi) <= int32_t(c.eax)) goto loc_002B934A;
    c.esi = c.edi;
    c.esi = c.esi - c.eax;
loc_002B9325:
    if (int32_t(c.esi) > int32_t(c.ebp)) goto loc_002B934A;
    c.edx = R32(c.esp + 0x34u);
    Push(c, c.edx);
    CallAt(c, 0x002B1240, 0x002B9333);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        ua = R32(c.esp + 0x2Cu); ub = c.edi;
        c.ebp = c.esi;
        W32(c.esp + 0x10u, c.ebx);
        if (int32_t(ua) < int32_t(ub)) goto loc_002B9366;
    }
    c.edx = R32(c.esp + 0x1Cu);
loc_002B934A:
    c.ecx = R32(c.esp + 0x14u);
    c.eax = R32(c.esp + 0x18u);
    c.ecx = c.ecx + 1u;
    c.eax = c.eax + 0x2u;
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x14u, c.ecx);
    W32(c.esp + 0x18u, c.eax);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B92D0;
loc_002B9366:
    c.eax = R32(c.esp + 0x10u);
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x14);
loc_002B9374:
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x14);
}

// PathNodeTree_FindAvailableAncestor (002B9380): the nearest available ancestor of a path node in the tree (in: EAX,
// EDX, EDI)
void PathNodeTree_FindAvailableAncestor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    c.ebx = c.eax;
    ua = c.ebx;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    if (ua == 0) goto loc_002B945E;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));
    if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_002B93F7;
    c.ecx = R32(0x95F4F4u);
    c.edi = c.edi;
loc_002B93A0:
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x60u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_002B945E;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B945E;
    SetLow16(c.ebx, (c.eax & 0xFFFF));
    if ((c.ebx & 0xFFFF) != 0) {
        if ((c.ebx & 0xFFFF) != 0xFFFFu) goto loc_002B93CA;
    }
    c.ebx = 0u;
    goto loc_002B93EF;
loc_002B93CA:
    c.eax = 0u;
    SetLow16(c.eax, (c.ebx & 0xFFFF));
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);
    c.eax = c.eax - 1u;
    c.eax = (c.eax & 0xFFFF);
    c.eax = R32(c.ecx + c.eax * 4 + 0x8u);
    if (c.eax == 0) {
        c.ebx = 0u;
        goto loc_002B93EF;
    }
    c.ebx = c.ebx & 0x1FFu;
    c.ebx = c.ebx << 7u;
    c.ebx = c.ebx + R32(c.eax + 0x10u);
loc_002B93EF:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));
    if (int32_t(c.eax) > int32_t(c.edx)) goto loc_002B93A0;
loc_002B93F7:
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));
    if (int32_t(c.ecx) < int32_t(c.edi)) goto loc_002B945E;
loc_002B9400:
    Push(c, c.ebp);
    CallAt(c, 0x002B1240, 0x002B9406);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) goto loc_002B9465;
    SetLow16(c.eax, uint32_t(R16(c.ebx + 0x60u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_002B945E;
    if ((c.eax & 0xFFFF) == 0xFFFFu) goto loc_002B945E;
    SetLow16(c.ebx, (c.eax & 0xFFFF));
    if ((c.ebx & 0xFFFF) != 0) {
        if ((c.ebx & 0xFFFF) != 0xFFFFu) goto loc_002B942F;
    }
    c.ebx = 0u;
    goto loc_002B9456;
loc_002B942F:
    c.edx = 0u;
    SetLow16(c.edx, (c.ebx & 0xFFFF));
    SetLow16(c.edx, (c.edx & 0xFFFF) >> 9u);
    c.edx = c.edx - 1u;
    c.eax = (c.edx & 0xFFFF);
    c.eax = R32(c.esi + c.eax * 4 + 0x8u);
    if (c.eax == 0) {
        c.ebx = 0u;
        goto loc_002B9456;
    }
    c.ecx = R32(c.eax + 0x10u);
    c.ebx = c.ebx & 0x1FFu;
    c.ebx = c.ebx << 7u;
    c.ebx = c.ebx + c.ecx;
loc_002B9456:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x5Eu)))));
    if (int32_t(c.eax) >= int32_t(c.edi)) goto loc_002B9400;
loc_002B945E:
    c.ebp = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
loc_002B9465:
    c.ebp = Pop(c);
    c.eax = c.ebx;
    c.ebx = Pop(c);
    return Ret(c, 0x4);
}

// PathNodeTree_PickAvailableDescendant_r (002B9530): an available descendant of a path node in the tree (in: ECX)
void PathNodeTree_PickAvailableDescendant_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x34u);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.edx = R32(c.edi + 0x194u);
    c.eax = R32(c.edx + 0x14u);
    c.eax = uint32_t(R16(c.eax + c.esi * 2));
    c.ecx = 0u;
    SetLow16(c.ecx, (c.eax & 0xFFFF));
    SetLow16(c.ecx, (c.ecx & 0xFFFF) >> 9u);
    c.ebp = 0u;
    W32(c.esp + 0x18u, c.edi);
    W32(c.esp + 0x24u, c.eax);
    c.ecx = c.ecx - 1u;
    c.ecx = (c.ecx & 0xFFFF);
    c.ecx = R32(c.edi + c.ecx * 4 + 0x8u);
    if (c.ecx == c.ebp) {
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0x20u;
        return Ret(c, 0x10);
    }
    c.eax = c.eax & 0x1FFu;
    c.eax = c.eax << 7u;
    Push(c, c.ebx);
    c.ebx = R32(c.ecx + 0x10u);
    SetLow16(c.ecx, uint32_t(R16(c.eax + c.ebx * 1 + 0x5Cu)));
    c.eax = c.eax + c.ebx;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x5Eu)))));
    c.ebx = R32(c.esp + 0x38u);
    c.eax = c.eax + 1u;
    ua = c.ebx; ub = c.eax;
    W16(c.esp + 0x24u, uint16_t((c.ecx & 0xFFFF)));
    W32(c.esp + 0x14u, c.ebx);
    if (int32_t(ua) >= int32_t(ub)) {
        W32(c.esp + 0x14u, c.eax);
    }
    c.edx = R32(c.edx + 0x8u);
    c.esi = c.esi + 1u;
    ua = c.esi; ub = c.edx;
    W32(c.esp + 0x18u, c.ebp);
    W32(c.esp + 0x3Cu, c.ebp);
    W32(c.esp + 0x2Cu, c.edx);
    W32(c.esp + 0x10u, c.esi);
    if (int32_t(ua) >= int32_t(ub)) goto loc_002B96AB;
    c.esp = c.esp;
loc_002B95C0:
    c.edx = R32(c.edi + 0x194u);
    c.eax = R32(c.edx + 0x14u);
    c.eax = uint32_t(R16(c.eax + c.esi * 2));
    W16(c.esp + 0x20u, uint16_t((c.eax & 0xFFFF)));
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);
    c.eax = c.eax - 1u;
    c.ecx = (c.eax & 0xFFFF);
    c.eax = R32(c.edi + c.ecx * 4 + 0x8u);
    if (c.eax == 0) goto loc_002B969A;
    c.ebp = R32(c.esp + 0x20u);
    c.ecx = R32(c.eax + 0x10u);
    SetLow16(c.edx, uint32_t(R16(c.esp + 0x24u)));
    c.ebp = c.ebp & 0x1FFu;
    c.ebp = c.ebp << 7u;
    c.ebp = c.ebp + c.ecx;
    if (uint32_t(R16(c.ebp + 0x5Cu)) != (c.edx & 0xFFFF)) goto loc_002B96AB;
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x5Eu)))));
    if (int32_t(c.eax) > int32_t(R32(c.esp + 0x14u))) goto loc_002B96AB;
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x28u)));
    if ((c.ecx & 0xFFFF) != uint32_t(R16(c.ebp + 0x60u))) goto loc_002B969A;
    if (int32_t(c.eax) >= int32_t(c.ebx)) goto loc_002B9656;
    c.edx = R32(c.esp + 0x40u);
    c.eax = R32(c.esp + 0x34u);
    Push(c, c.edx);
    Push(c, c.esi);
    Push(c, c.ebx);
    Push(c, c.eax);
    c.ecx = c.edi;
    CallAt(c, 0x002B9530, 0x002B9637);
    if (c.eax == 0) goto loc_002B9656;
    c.ebx = c.esp + 0x18u;
    c.edi = c.esp + 0x3Cu;
    c.esi = c.eax;
    CallAt(c, 0x002A9D70, 0x002B964A);
    c.edi = R32(c.esp + 0x1Cu);
    c.esi = R32(c.esp + 0x10u);
    c.ebx = R32(c.esp + 0x38u);
loc_002B9656:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp + 0x5Eu)))));
    if (c.eax != c.ebx) {
        c.ecx = R32(c.esp + 0x3Cu);
        if (c.ecx != 0) goto loc_002B969A;
        if (int32_t(c.eax) < int32_t(R32(c.esp + 0x34u))) goto loc_002B969A;
    }
    c.ecx = R32(c.esp + 0x40u);
    Push(c, c.ecx);
    c.ebx = c.ebp;
    CallAt(c, 0x002B1240, 0x002B9678);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) {
        c.ebx = c.esp + 0x18u;
        c.edi = c.esp + 0x3Cu;
        c.esi = c.ebp;
        CallAt(c, 0x002A9D70, 0x002B968E);
        c.edi = R32(c.esp + 0x1Cu);
        c.esi = R32(c.esp + 0x10u);
    }
    c.ebx = R32(c.esp + 0x38u);
loc_002B969A:
    c.eax = R32(c.esp + 0x2Cu);
    c.esi = c.esi + 1u;
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x10u, c.esi);
    if (int32_t(ua) < int32_t(ub)) goto loc_002B95C0;
loc_002B96AB:
    c.eax = R32(c.esp + 0x3Cu);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x20u;
    return Ret(c, 0x10);
}

// Path_ResetLinkList2048 (002B9870): the list of 2048 disconnected links reset (in: ECX)
void Path_ResetLinkList2048(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ecx + 0x194u);
    Push(c, c.edi);
    c.edi = 0u;
    if (c.eax == c.edi) goto loc_002B99DF;
    Push(c, c.ebx);
    c.eax = 0u;
    Push(c, c.esi);
loc_002B9885:
    ua = c.eax; ub = c.edi;
    c.edx = R32(c.ecx + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    W16(c.edx + c.eax * 8 + 0x2u, uint16_t((c.edi & 0xFFFF)));
    c.edx = R32(c.ecx + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    W16(c.edx + c.eax * 8, uint16_t((c.edi & 0xFFFF)));
    c.edx = c.eax - 0x1u;
    if (ua == ub) {
        c.edx = 0x7FFu;
    }
    ua = c.eax; ub = 0x7FFu;
    c.esi = R32(c.ecx + 0x194u);
    c.esi = R32(c.esi + 0x10u);
    W16(c.esi + c.eax * 8 + 0x4u, uint16_t((c.edx & 0xFFFF)));
    if (ua != ub) {
        c.edx = c.eax + 0x1u;
        goto loc_002B98C8;
    }
    c.edx = 0u;
loc_002B98C8:
    c.esi = R32(c.ecx + 0x194u);
    c.esi = R32(c.esi + 0x10u);
    W16(c.esi + c.eax * 8 + 0x6u, uint16_t((c.edx & 0xFFFF)));
    c.edx = R32(c.ecx + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    W16(c.edx + c.eax * 8 + 0xAu, uint16_t((c.edi & 0xFFFF)));
    c.edx = R32(c.ecx + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    W16(c.edx + c.eax * 8 + 0x8u, uint16_t((c.edi & 0xFFFF)));
    c.edx = c.eax + 0x1u;
    ua = c.edx; ub = c.edi;
    c.esi = c.eax;
    if (ua == ub) {
        c.esi = 0x7FFu;
    }
    ua = c.edx; ub = 0x7FFu;
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    W16(c.ebx + c.eax * 8 + 0xCu, uint16_t((c.esi & 0xFFFF)));
    if (ua != ub) {
        c.esi = c.eax + 0x2u;
        goto loc_002B991D;
    }
    c.esi = 0u;
loc_002B991D:
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    W16(c.ebx + c.eax * 8 + 0xEu, uint16_t((c.esi & 0xFFFF)));
    c.esi = R32(c.ecx + 0x194u);
    c.esi = R32(c.esi + 0x10u);
    W16(c.esi + c.eax * 8 + 0x12u, uint16_t((c.edi & 0xFFFF)));
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    c.esi = c.eax + 0x2u;
    ua = c.esi; ub = c.edi;
    W16(c.ebx + c.esi * 8, uint16_t((c.edi & 0xFFFF)));
    if (ua == ub) {
        c.edx = 0x7FFu;
    }
    ua = c.esi; ub = 0x7FFu;
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    W16(c.ebx + c.eax * 8 + 0x14u, uint16_t((c.edx & 0xFFFF)));
    if (ua != ub) {
        c.edx = c.eax + 0x3u;
        goto loc_002B996F;
    }
    c.edx = 0u;
loc_002B996F:
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    W16(c.ebx + c.eax * 8 + 0x16u, uint16_t((c.edx & 0xFFFF)));
    c.edx = R32(c.ecx + 0x194u);
    c.edx = R32(c.edx + 0x10u);
    W16(c.edx + c.eax * 8 + 0x1Au, uint16_t((c.edi & 0xFFFF)));
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    c.edx = c.eax + 0x3u;
    ua = c.edx; ub = c.edi;
    W16(c.ebx + c.edx * 8, uint16_t((c.edi & 0xFFFF)));
    if (ua == ub) {
        c.esi = 0x7FFu;
    }
    ua = c.edx; ub = 0x7FFu;
    c.ebx = R32(c.ecx + 0x194u);
    c.ebx = R32(c.ebx + 0x10u);
    W16(c.ebx + c.eax * 8 + 0x1Cu, uint16_t((c.esi & 0xFFFF)));
    if (ua != ub) {
        c.edx = c.eax + 0x4u;
        goto loc_002B99C1;
    }
    c.edx = 0u;
loc_002B99C1:
    c.esi = R32(c.ecx + 0x194u);
    c.esi = R32(c.esi + 0x10u);
    W16(c.esi + c.eax * 8 + 0x1Eu, uint16_t((c.edx & 0xFFFF)));
    c.eax = c.eax + 0x4u;
    if (int32_t(c.eax) < int32_t(0x800u)) goto loc_002B9885;
    c.esi = Pop(c);
    c.ebx = Pop(c);
loc_002B99DF:
    c.edi = Pop(c);
    return Ret(c);
}

// Path_RelocateNodeBlock (002C09E0): a block of path nodes moved and its pointers fixed
void Path_RelocateNodeBlock(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    Push(c, c.esi);
    c.esi = R32(c.eax + c.ebx * 4 + 0x8u);
    if (R32(c.esi) != 0x2u) {
        c.esi = Pop(c);
        SetLow8(c.eax, 0u);
        c.ebx = Pop(c);
        return Ret(c, 0x8);
    }
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.ebp);
    c.edx = 0u;
    ua = c.eax;
    Push(c, c.edi);
    if (int32_t(ua) <= 0) goto loc_002C0A33;
    c.edi = 0u;
    goto loc_002C0A10;
loc_002C0A10:
    c.ecx = R32(c.esi + 0x10u);
    c.ebp = R32(c.esi + 0x14u);
    c.eax = c.edi + c.ecx * 1 + 0x64u;
    c.ecx = R32(c.eax);
    c.ecx = c.ecx + c.ecx * 2;
    c.ecx = c.ebp + c.ecx * 4;
    W32(c.eax, c.ecx);
    c.eax = R32(c.esi + 0x4u);
    c.edx = c.edx + 1u;
    c.edi = c.edi + 0x80u;
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_002C0A10;
loc_002C0A33:
    c.ecx = R32(c.esi + 0x4u);
    c.edx = 0u;
    c.eax = 0u;
    if (int32_t(c.ecx) <= int32_t(c.edx)) goto loc_002C0A5B;
    c.edi = c.edi;
loc_002C0A40:
    c.ecx = R32(c.esi + 0x1Cu);
    c.edi = R32(c.ecx + c.eax * 4);
    c.ebp = R32(c.esi + 0x10u);
    c.ecx = c.ecx + c.eax * 4;
    c.edi = c.edi << 7u;
    c.edi = c.edi + c.ebp;
    W32(c.ecx, c.edi);
    c.ecx = R32(c.esi + 0x4u);
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002C0A40;
loc_002C0A5B:
    if (R32(c.esi + 0x4u) != c.edx) {
        c.edi = R32(c.esi + 0x18u);
        c.ebx = R32(c.esi + 0x1Cu);
        c.ebp = c.esi + 0x18u;
        c.edx = c.edi + 0x10u;
        W32(c.ebp, c.edx);
        if (int32_t(R32(c.edi)) >= int32_t(0x0u)) {
            c.ecx = R32(c.esp + 0x14u);
            Push(c, c.ebp);
            Push(c, c.ebx);
            CallAt(c, 0x002A9DB0, 0x002C0A7F);
            c.ecx = R32(c.esp + 0x14u);
            Push(c, c.ebp);
            Push(c, c.ebx);
            W32(c.edi + 0x8u, c.eax);
            CallAt(c, 0x002A9DB0, 0x002C0A8D);
            c.ebx = R32(c.esp + 0x18u);
            W32(c.edi + 0xCu, c.eax);
            W32(c.ebp, c.edi);
            goto loc_002C0AB1;
        }
        c.eax = R32(c.edi + 0x8u);
        c.ecx = c.ebx + c.eax * 4;
        c.ebx = R32(c.esp + 0x18u);
        W32(c.edi + 0x8u, c.ecx);
        W32(c.ebp, c.edi);
        goto loc_002C0AB1;
    }
    W32(c.esi + 0x18u, c.edx);
    W32(c.esi + 0x1Cu, c.edx);
loc_002C0AB1:
    c.eax = R32(c.esi + 0x4u);
    c.ebp = 0u;
    if (int32_t(c.eax) <= 0) goto loc_002C0B43;
    c.ebx = 0u;
loc_002C0AC0:
    c.edi = R32(c.esi + 0x10u);
    c.edi = c.edi + c.ebx;
    c.eax = R32(c.edi + 0x30u);
    ua = c.eax;
    c.ecx = c.edi + 0x30u;
    if (ua == 0) goto loc_002C0AE0;
    if (c.ecx == 0) goto loc_002C0AE0;
    c.edx = R32(c.esi + 0x24u);
    c.eax = c.edx + c.eax * 1 - 0x1u;
    Push(c, c.eax);
    CallAt(c, 0x0011EB50, 0x002C0AE0);
loc_002C0AE0:
    c.eax = R32(c.edi + 0x38u);
    ua = c.eax;
    c.ecx = c.edi + 0x38u;
    if (ua == 0) goto loc_002C0AFB;
    if (c.ecx == 0) goto loc_002C0AFB;
    c.edx = R32(c.esi + 0x24u);
    c.eax = c.edx + c.eax * 1 - 0x1u;
    Push(c, c.eax);
    CallAt(c, 0x0011EB50, 0x002C0AFB);
loc_002C0AFB:
    c.eax = R32(c.edi + 0x34u);
    ua = c.eax;
    c.ecx = c.edi + 0x34u;
    if (ua == 0) goto loc_002C0B16;
    if (c.ecx == 0) goto loc_002C0B16;
    c.edx = R32(c.esi + 0x24u);
    c.eax = c.edx + c.eax * 1 - 0x1u;
    Push(c, c.eax);
    CallAt(c, 0x0011EB50, 0x002C0B16);
loc_002C0B16:
    c.eax = R32(c.edi + 0x3Cu);
    ua = c.eax;
    c.ecx = c.edi + 0x3Cu;
    if (ua == 0) goto loc_002C0B31;
    if (c.ecx == 0) goto loc_002C0B31;
    c.edx = R32(c.esi + 0x24u);
    c.eax = c.edx + c.eax * 1 - 0x1u;
    Push(c, c.eax);
    CallAt(c, 0x0011EB50, 0x002C0B31);
loc_002C0B31:
    c.eax = R32(c.esi + 0x4u);
    c.ebp = c.ebp + 1u;
    c.ebx = c.ebx + 0x80u;
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002C0AC0;
    c.ebx = R32(c.esp + 0x18u);
loc_002C0B43:
    SetLow8(c.eax, uint32_t(R8(0x986015u)));
    ua = (c.eax & 0xFF);
    c.esi = R32(c.esp + 0x14u);
    c.edi = Pop(c);
    c.ebp = Pop(c);
    if (ua != 0) {
        c.ecx = c.ebx;
        c.eax = c.esi;
        CallAt(c, 0x002B0E80, 0x002C0B5B);
        c.ecx = c.ebx;
        c.eax = c.esi;
        CallAt(c, 0x002C0950, 0x002C0B64);
    }
    Push(c, c.ebx);
    c.eax = c.esi;
    CallAt(c, 0x002B0DD0, 0x002C0B6C);
    c.esi = Pop(c);
    SetLow8(c.eax, 0x1u);
    c.ebx = Pop(c);
    return Ret(c, 0x8);
}

// Checkpoint_Init (002CDCA0): the checkpoint data set up (in: ESI)
void Checkpoint_Init(X86Context& c) {
    c.esp = c.esp - 0x8u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.edi);
    c.edi = c.esi + 0x8u;
    c.ebp = 0x6u;
    c.ebx = 0u;
loc_002CDCB0:
    Push(c, c.ebx);
    c.ecx = c.edi;
    CallAt(c, 0x0011D5D0, 0x002CDCB8);
    c.edi = c.edi + 0x4u;
    c.ebp = c.ebp - 1u;
    if (c.ebp != 0) goto loc_002CDCB0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));
    W8(c.esi + 0x350u, uint8_t((c.eax & 0xFF)));
    CallAt(c, 0x000215E0, 0x002CDCCD);
    c.ecx = c.eax;
    c.edx = c.esp + 0x10u;
    W32(c.esi + 0x358u, c.eax);
    Push(c, c.edx);
    c.eax = c.esi + 0x360u;
    W32(c.esp + 0x14u, c.ecx);
    Push(c, c.eax);
    c.ecx = 0x9u;
    W32(c.esi + 0x35Cu, c.ebx);
    CallAt(c, 0x00015650, 0x002CDCF5);
    c.eax = 0x1u;
    W32(c.esi + 0x370u, c.eax);
    W32(c.esi + 0x374u, c.eax);
    c.edi = c.esi + 0x394u;
    c.ebp = 0x10u;
loc_002CDD11:
    Push(c, c.ebx);
    c.ecx = c.edi;
    CallAt(c, 0x0011D5D0, 0x002CDD19);
    c.xmm[0] = X86Xmm{};
    W32(c.edi + 0x4u, c.xmm[0].u[0]);
    W32(c.edi + 0x8u, c.xmm[0].u[0]);
    W32(c.edi + 0xCu, c.xmm[0].u[0]);
    W32(c.edi + 0x10u, c.xmm[0].u[0]);
    W32(c.edi + 0x14u, c.xmm[0].u[0]);
    W32(c.edi + 0x18u, c.xmm[0].u[0]);
    c.edi = c.edi + 0x1Cu;
    c.ebp = c.ebp - 1u;
    if (c.ebp != 0) goto loc_002CDD11;
    Push(c, c.ebx);
    c.ecx = c.esi + 0x558u;
    CallAt(c, 0x0011D5D0, 0x002CDD4C);
    Push(c, c.ebx);
    c.ecx = c.esi + 0x55Cu;
    CallAt(c, 0x0011D5D0, 0x002CDD58);
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0xFu)));
    W32(c.esi + 0x560u, c.ebx);
    W32(c.esi + 0x564u, c.ebx);
    W32(c.esi + 0x568u, c.ebx);
    W8(c.esi + 0x56Cu, uint8_t((c.ecx & 0xFF)));
    CallAt(c, 0x000215E0, 0x002CDD79);
    c.edx = c.eax;
    W32(c.esi + 0x574u, c.eax);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    c.ecx = c.esi + 0x57Cu;
    Push(c, c.ecx);
    c.ecx = 0x9u;
    W32(c.esi + 0x578u, c.ebx);
    W32(c.esp + 0x18u, c.edx);
    CallAt(c, 0x00015650, 0x002CDDA1);
    c.xmm[0] = X86Xmm{};
    c.eax = 0x1u;
    Push(c, c.eax);
    W32(c.esi + 0x58Cu, c.eax);
    W32(c.esi + 0x590u, c.eax);
    Push(c, 0x82E098u);
    Push(c, 0x8353B8u);
    W8(c.esi + 0x390u, uint8_t((c.ebx & 0xFF)));
    W8(c.esi, uint8_t((c.ebx & 0xFF)));
    W32(c.esi + 0x554u, c.ebx);
    W32(c.esi + 0x34Cu, c.xmm[0].u[0]);
    W32(c.esi + 0x594u, c.ebx);
    CallAt(c, 0x0029C030, 0x002CDDE1);
    W32(c.esi + 0x4u, c.ebx);
    c.edx = 0u;
    c.eax = c.esi + 0x20u;
    W32(c.eax, c.edx);
    W32(c.eax + 0x4u, c.edx);
    W32(c.eax + 0x8u, c.edx);
    W32(c.eax + 0xCu, c.edx);
    W32(c.eax + 0x10u, c.edx);
    W32(c.eax + 0x14u, c.edx);
    c.esp = c.esp + 0xCu;
    c.ecx = 0u;
    c.edx = c.esi + 0x38u;
    W32(c.edx, c.ecx);
    W32(c.edx + 0x4u, c.ecx);
    W32(c.edx + 0x8u, c.ecx);
    W32(c.edx + 0xCu, c.ecx);
    c.edi = Pop(c);
    W32(c.edx + 0x10u, c.ecx);
    c.ebp = Pop(c);
    W32(c.edx + 0x14u, c.ecx);
    c.eax = c.esi;
    c.ebx = Pop(c);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00206360) { decomp::Actor_Free(ctx); }
DECOMP_FUNC(002095C0) { decomp::Sentient_CachedNearestNode(ctx); }
DECOMP_FUNC(00209FC0) { decomp::Actor_CanSeePointFromBounds(ctx); }
DECOMP_FUNC(0020E5A0) { decomp::Actor_DropToFloor(ctx); }
DECOMP_FUNC(00210AC0) { decomp::Sentient_UpdateGoalEntity(ctx); }
DECOMP_FUNC(002117C0) { decomp::Actor_CheckGrenadeThrow(ctx); }
DECOMP_FUNC(002133A0) { decomp::Actor_BecomeCorpse(ctx); }
DECOMP_FUNC(002135D0) { decomp::Actor_UpdateSight(ctx); }
DECOMP_FUNC(002185C0) { decomp::Actor_SelectEnemy(ctx); }
DECOMP_FUNC(002196D0) { decomp::Actor_FaceNearestEnemyRoute(ctx); }
DECOMP_FUNC(00219E60) { decomp::Actor_FindPathToNode(ctx); }
DECOMP_FUNC(0021A030) { decomp::Actor_FindPath(ctx); }
DECOMP_FUNC(0021AC70) { decomp::Actor_Grenade_TakeCover(ctx); }
DECOMP_FUNC(0021B220) { decomp::Actor_Exposed_MoveToGoalStart(ctx); }
DECOMP_FUNC(0021B6D0) { decomp::Actor_AnimScripted_Think(ctx); }
DECOMP_FUNC(0021BAE0) { decomp::Actor_UpdateBlockingPairs(ctx); }
DECOMP_FUNC(0021BC00) { decomp::Actor_ChooseIdleOrient(ctx); }
DECOMP_FUNC(0021C700) { decomp::Actor_Exposed_CheckMoveToGoal(ctx); }
DECOMP_FUNC(0021C810) { decomp::Actor_Grenade_ClaimBestCover(ctx); }
DECOMP_FUNC(0021C9D0) { decomp::Actor_FindNearbyCoverNode(ctx); }
DECOMP_FUNC(0021D590) { decomp::Actor_Cover_FindBetterCover(ctx); }
DECOMP_FUNC(0021DFC0) { decomp::Actor_FinishSpawnAll(ctx); }
DECOMP_FUNC(0021EBB0) { decomp::Actor_Pain_Think(ctx); }
DECOMP_FUNC(0021F010) { decomp::Actor_Negotiation_Think(ctx); }
DECOMP_FUNC(00220050) { decomp::Actor_Death_Think(ctx); }
DECOMP_FUNC(002507D0) { decomp::ClientCommand(ctx); }
DECOMP_FUNC(00265900) { decomp::Actor_EnterProne(ctx); }
DECOMP_FUNC(002A9E00) { decomp::PathNode_ListInCylinder_r(ctx); }
DECOMP_FUNC(002B0670) { decomp::PathNode_Next(ctx); }
DECOMP_FUNC(002B9190) { decomp::PathNodeTree_ScanUnclaimedInDepthRange(ctx); }
DECOMP_FUNC(002B9290) { decomp::PathNodeTree_ScanAvailableInDepthRange(ctx); }
DECOMP_FUNC(002B9380) { decomp::PathNodeTree_FindAvailableAncestor(ctx); }
DECOMP_FUNC(002B9530) { decomp::PathNodeTree_PickAvailableDescendant_r(ctx); }
DECOMP_FUNC(002B9870) { decomp::Path_ResetLinkList2048(ctx); }
DECOMP_FUNC(002C09E0) { decomp::Path_RelocateNodeBlock(ctx); }
DECOMP_FUNC(002CDCA0) { decomp::Checkpoint_Init(ctx); }

// ---- from g_small4.cpp ----
// Small ragdoll, memory pool, game entity, trigger, turret and command helpers in 0x225000-0x26FFFF, decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small4.h) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Actor_ExitProne (0024AFE0): (EDI actor, EAX blend time): the actor's prone transition timers (+0x198..+0x1A0) ended
// or restarted at its current prone blend (in: EDI, EAX)
void Actor_ExitProne(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.edi + 0x198u;
    c.ebx = c.eax;
    c.eax = R32(c.esi + 0x4u);
    c.edx = 0u;
    if (c.eax == c.edx) goto loc_0024B06F;
    if (R32(c.esi) != c.edx) goto loc_0024B06F;
    c.ecx = R32(c.esi + 0x8u);
    if (c.ecx == c.edx) goto loc_0024B01D;
    if (int32_t(c.ecx) < int32_t(c.edx)) {
        c.eax = c.eax - c.ecx;
        if (int32_t(c.eax) >= int32_t(R32(0x98540Cu))) goto loc_0024B01D;
        W32(c.esi + 0x4u, c.edx);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.ecx = c.ecx + c.eax;
    if (int32_t(c.ecx) >= int32_t(R32(0x98540Cu))) goto loc_0024B01D;
    W32(c.esi + 0x8u, c.edx);
loc_0024B01D:
    c.eax = R32(c.edi + 0x1A0u);
    if (c.eax == c.edx) goto loc_0024B05B;
    if (c.ebx == c.eax) goto loc_0024B05B;
    c.ecx = R32(0x98540Cu);
    CallAt(c, 0x002AD770, 0x0024B036);
    c.ecx = R32(0x98540Cu);
    c.xmm[1].f[0] = float(int32_t(c.ebx));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));
    c.ecx = c.ecx - c.eax;
    c.ebx = 0u - c.ebx;
    c.esi = Pop(c);
    W32(c.edi + 0x1A0u, c.ebx);
    W32(c.edi + 0x19Cu, c.ecx);
    c.ebx = Pop(c);
    return Ret(c);
loc_0024B05B:
    c.edx = R32(0x98540Cu);
    c.ebx = 0u - c.ebx;
    W32(c.edi + 0x19Cu, c.edx);
    W32(c.edi + 0x1A0u, c.ebx);
loc_0024B06F:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0024AFE0) { decomp::Actor_ExitProne(ctx); }

// ---- from g_small5.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Actor_EntNodeClaimRevoked (002029C0): an entity's actor (+0x240 of its first word) told its node claim was revoked
// (Actor_NodeClaimRevoked) (in: EAX)
void Actor_EntNodeClaimRevoked(X86Context& c) {
    c.ecx = R32(c.eax);
    c.eax = R32(c.ecx + 0x240u);
    CallAt(c, 0x002027D0, 0x002029CD);
    return Ret(c, 0x4);
}

// Actor_Exposed_FinishUnless9 (00202B50): the exposed state's finish, unless the next state (edx) is 9 (in: EDX)
void Actor_Exposed_FinishUnless9(X86Context& c) {
    if (c.edx != 0x9u) {
        return Jump(c, 0x00201300);
    }
    return Ret(c);
}

// Actor_ShotAtEvent (00204360): events 0x10 and 0x11 (edx) passed on as Actor_ShotAt with quiet set or clear; others
// ignored (ret 0x10) (in: EDX)
void Actor_ShotAtEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.edx; ub = 0x10u;
    c.edx = c.edx - 0x10u;
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    if (ua != ub) {
        c.edx = c.edx - 1u;
        if (c.edx != 0) goto loc_00204381;
        Push(c, 0x1u);
        Push(c, c.esi);
        CallAt(c, 0x00203780, 0x00204375);
        c.edi = Pop(c);
        return Ret(c, 0x10);
    }
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x00203780, 0x00204381);
loc_00204381:
    c.edi = Pop(c);
    return Ret(c, 0x10);
}

// BadPlace_OnPathEvent (00205130): a type-1 record (ecx) linked into the world tree (0x2D0DB0); then bad place
// crossing paths cleared when esi is positive (in: ECX, ESI)
void BadPlace_OnPathEvent(X86Context& c) {
    c.eax = uint32_t(R8(c.ecx + 0x8u));
    c.eax = c.eax - 1u;
    if (c.eax == 0) {
        c.eax = uint32_t(R8(c.ecx + 0x9u));
        Push(c, c.esi);
        Push(c, c.eax);
        c.ecx = c.ecx + 0xCu;
        Push(c, c.ecx);
        c.ecx = R32(0x95F4F4u);
        Push(c, c.ecx);
        CallAt(c, 0x002D0DB0, 0x0020514D);
    }
    if (int32_t(c.esi) > 0) {
        return Jump(c, 0x00201E00);
    }
    return Ret(c);
}

// Actor_GetRootAnimDelta (00205A60): the actor's DObj (+0x22C of the entity's first word) root animation delta
// (DObj_GetRootAnimDelta) (in: EAX)
void Actor_GetRootAnimDelta(X86Context& c) {
    c.ecx = R32(c.eax);
    c.eax = R32(c.ecx + 0x22Cu);
    return Jump(c, 0x002D7E30);
}

// Actor_AdvanceAnimTime (00205BC0): the actor's DObj animation tree advanced by the frame time (level time 0x8DDA9C
// in ms times 0.001) (in: EAX)
void Actor_AdvanceAnimTime(X86Context& c) {
    c.eax = R32(c.eax);
    c.eax = R32(c.eax + 0x22Cu);
    if (c.eax != 0) {
        c.xmm[0].f[0] = float(int32_t(R32(0x8DDA9Cu)));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);
        Push(c, c.esi);
        Push(c, 0x0u);
        Push(c, c.ecx);
        W32(c.esp, c.xmm[0].u[0]);
        Push(c, c.eax);
        c.esi = 0u;
        CallAt(c, 0x002D7F20, 0x00205BED);
        c.esp = c.esp + 0xCu;
        c.esi = Pop(c);
    }
    return Ret(c);
}

// Actor_ForgetEntity (00206330): an entity (edi) dropped from the actor's turret (leaving it) and its +0x1310 slot
// (in: EAX, EDI)
void Actor_ForgetEntity(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    if (R32(c.esi + 0x136Cu) == c.edi) {
        CallAt(c, 0x00205EF0, 0x00206340);
    }
    if (R32(c.esi + 0x1310u) == c.edi) {
        W32(c.esi + 0x1310u, 0x0u);
    }
    c.esi = Pop(c);
    return Ret(c);
}

// Actor_PushBlockedAndUpdate (00209260): the counter at +0xDC raised and the entity's update (0x206DC0) run on its
// +0x3C object (in: EAX)
void Actor_PushBlockedAndUpdate(X86Context& c) {
    W32(c.eax + 0xDCu, R32(c.eax + 0xDCu) + 1u);
    c.eax = R32(c.eax + 0x4u);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x3Cu);
    CallAt(c, 0x00206DC0, 0x00209272);
    c.edi = Pop(c);
    return Ret(c);
}

// Actor_ClearBlockedAndUpdate (00209280): the counter at +0xDC cleared and the entity's other update (0x2072D0) run
// on its +0x3C object (in: EAX)
void Actor_ClearBlockedAndUpdate(X86Context& c) {
    W32(c.eax + 0xDCu, 0x0u);
    c.eax = R32(c.eax + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    return Jump(c, 0x002072D0);
}

// Actor_DetachGrenade (0020C970): the actor's held grenade (+0x1310), when the actor owns it, attached to its tag
// and relinked if bit 0 of +0xD4 is set, then its owner cleared (in: ESI)
void Actor_DetachGrenade(X86Context& c) {
    c.eax = R32(c.esi + 0x1310u);
    if (c.eax == 0) goto loc_0020C9B1;
    c.ecx = R32(c.eax + 0x378u);
    if (c.ecx != R32(c.esi)) goto loc_0020C9B1;
    if ((uint32_t(R8(c.eax + 0xD4u)) & 0x1u) != 0) {
        Push(c, c.edi);
        c.edi = c.esi;
        CallAt(c, 0x00209070, 0x0020C995);
        c.edi = R32(c.esi + 0x1310u);
        CallAt(c, 0x002D7FE0, 0x0020C9A0);
        c.edi = Pop(c);
    }
    c.edx = R32(c.esi + 0x1310u);
    W32(c.edx + 0x378u, 0x0u);
loc_0020C9B1:
    return Ret(c);
}

// Actor_TrySetTurret (00210CE0): the turret (eax) taken as the actor's (+0x136C) when Actor_CanUseTurret allows it;
// 1 if taken, else 0 with the slot cleared (in: EAX, ESI)
void Actor_TrySetTurret(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    c.ecx = c.esi;
    CallAt(c, 0x0026C4D0, 0x00210CEA);
    if (c.eax == 0) {
        W32(c.esi + 0x136Cu, c.eax);
        c.edi = Pop(c);
        return Ret(c);
    }
    W32(c.esi + 0x136Cu, c.edi);
    c.eax = 0x1u;
    c.edi = Pop(c);
    return Ret(c);
}

// Actor_PathTo82C (00211170): the path query 0x210D10 with no start and the goal at +0x82C (in: EAX)
void Actor_PathTo82C(X86Context& c) {
    c.ecx = R32(c.eax + 0x82Cu);
    Push(c, c.ecx);
    Push(c, 0x0u);
    CallAt(c, 0x00210D10, 0x0021117E);
    return Ret(c);
}

// Actor_PathFrom828To82C (00211180): the path query 0x210D10 from +0x828 to +0x82C (in: EAX)
void Actor_PathFrom828To82C(X86Context& c) {
    c.ecx = R32(c.eax + 0x82Cu);
    c.edx = R32(c.eax + 0x828u);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x00210D10, 0x00211193);
    return Ret(c);
}

// Actor_PathTo82CForEnt (00212170): the path query 0x210D10 with no start and the goal at +0x82C, ebx the entity's
// first word (in: EAX, ECX)
void Actor_PathTo82CForEnt(X86Context& c) {
    c.edx = R32(c.eax + 0x82Cu);
    Push(c, c.ebx);
    c.ebx = R32(c.ecx);
    Push(c, c.edx);
    Push(c, 0x0u);
    CallAt(c, 0x00210D10, 0x00212181);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_GetVisibility (002137E0): the actor's visibility of a point (Actor_UpdateVisibilityIfNeeded), 0.0 when the
// entity has no actor (ret 8) (in: EAX)
void Actor_GetVisibility(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.edi);
    c.edi = R32(c.eax + 0x3Cu);
    if (c.edi == 0) {
        c.xmm[0] = X86Xmm{};
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c, 0x8);
    }
    c.edx = R32(c.esp + 0x10u);
    c.eax = R32(c.esp + 0xCu);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00212060, 0x00213806);
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c, 0x8);
}

// Actor_PathTo82CForSelf (00213810): the path query 0x210D10 with no start and the goal at +0x82C, ebx the actor's
// own first word (in: EAX)
void Actor_PathTo82CForSelf(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);
    c.edx = R32(c.ecx + 0x3Cu);
    c.ecx = R32(c.eax + 0x82Cu);
    Push(c, c.ebx);
    c.ebx = R32(c.edx);
    Push(c, c.ecx);
    Push(c, 0x0u);
    CallAt(c, 0x00210D10, 0x00213827);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_SetCurrentAndThink (0021AC50): the current actor (0x95F450) set, its +0x40 hook (0x218790) run when set,
// then on into 0x20A730 (in: EAX)
void Actor_SetCurrentAndThink(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x40u);
    ua = c.ecx;
    W32(0x95F450u, c.eax);
    if (ua != 0) {
        CallAt(c, 0x00218790, 0x0021AC61);
    }
    return Jump(c, 0x0020A730);
}

// Actor_UpdateAnimBlend (0021EA30): the actor's state time update (0x21DC80) and 0x21BE30 run, then the DObj
// animation weights blended by the frame time (0x8DDAA0) (in: ESI)
void Actor_UpdateAnimBlend(X86Context& c) {
    c.eax = R32(0x8DDA9Cu);
    Push(c, c.edi);
    c.edi = R32(c.esi);
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x0021DC80, 0x0021EA3F);
    Push(c, c.esi);
    CallAt(c, 0x0021BE30, 0x0021EA45);
    c.edi = R32(c.edi + 0x22Cu);
    if (c.edi != 0) {
        LoadSS(c, 0, R32(0x8DDAA0u));
        CallAt(c, 0x002CF530, 0x0021EA5C);
    }
    c.edi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002029C0) { decomp::Actor_EntNodeClaimRevoked(ctx); }
DECOMP_FUNC(00202B50) { decomp::Actor_Exposed_FinishUnless9(ctx); }
DECOMP_FUNC(00204360) { decomp::Actor_ShotAtEvent(ctx); }
DECOMP_FUNC(00205130) { decomp::BadPlace_OnPathEvent(ctx); }
DECOMP_FUNC(00205A60) { decomp::Actor_GetRootAnimDelta(ctx); }
DECOMP_FUNC(00205BC0) { decomp::Actor_AdvanceAnimTime(ctx); }
DECOMP_FUNC(00206330) { decomp::Actor_ForgetEntity(ctx); }
DECOMP_FUNC(00209260) { decomp::Actor_PushBlockedAndUpdate(ctx); }
DECOMP_FUNC(00209280) { decomp::Actor_ClearBlockedAndUpdate(ctx); }
DECOMP_FUNC(0020C970) { decomp::Actor_DetachGrenade(ctx); }
DECOMP_FUNC(00210CE0) { decomp::Actor_TrySetTurret(ctx); }
DECOMP_FUNC(00211170) { decomp::Actor_PathTo82C(ctx); }
DECOMP_FUNC(00211180) { decomp::Actor_PathFrom828To82C(ctx); }
DECOMP_FUNC(00212170) { decomp::Actor_PathTo82CForEnt(ctx); }
DECOMP_FUNC(002137E0) { decomp::Actor_GetVisibility(ctx); }
DECOMP_FUNC(00213810) { decomp::Actor_PathTo82CForSelf(ctx); }
DECOMP_FUNC(0021AC50) { decomp::Actor_SetCurrentAndThink(ctx); }
DECOMP_FUNC(0021EA30) { decomp::Actor_UpdateAnimBlend(ctx); }

// ---- from game_small.cpp ----
// Small game functions: server set-up, entity script methods (look targets, turning, sounds, spawning), HUD
// elements, rumble, and front-end menus, dialogs and movie streams.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// Path_RemainingLength: a path's remaining length in xmm0: 0 when it has no points (+0x380), else +0x3b8 plus +0x3b0, the last segment's +0x3c8 when at the end, and the lengths (+0x14 of 0x1c-byte points) from the current point back to the first (+0x386)
void Path_RemainingLength(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.esi);  // 001FAB40 push esi
    SetLow16(c.esi, uint32_t(R16(c.ecx + 0x380u)));  // 001FAB41 mov si, [ecx+0x380]
    // test si, si
    if (int16_t(((c.esi & 0xFFFF) & (c.esi & 0xFFFF))) == 0) {  // 001FAB4B jnz 0x001FAB52
        c.xmm[0] = X86Xmm{};  // 001FAB4D xorps xmm0, xmm0
        c.esi = Pop(c);  // 001FAB50 pop esi
        return Ret(c);  // 001FAB51 ret
    }
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0x388u)));  // 001FAB52 mov ax, [ecx+0x388]
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x386u)));  // 001FAB59 mov dx, [ecx+0x386]
    flags_a = (c.eax & 0xFFFF); flags_b = (c.edx & 0xFFFF);  // 001FAB60 cmp ax, dx
    LoadSS(c, 0, R32(c.ecx + 0x3B8u));  // 001FAB63 movss xmm0, dword ptr [ecx+0x3B8]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ecx + 0x3B0u);  // 001FAB6B addss xmm0, [ecx+0x3B0]
    if ((flags_a & 0xFFFFu) != (flags_b & 0xFFFFu)) {  // 001FAB73 jz 0x001FABB7
        c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 001FAB75 movsx eax, ax
        c.esi = uint32_t(int32_t(int16_t((c.esi & 0xFFFF))));  // 001FAB78 movsx esi, si
        c.eax = c.eax - 1u;  // 001FAB7B dec eax
        flags_a = c.esi; c.esi = c.esi - 0x2u;  // 001FAB7C sub esi, 0x02
        // cmp eax, esi
        if (c.eax == c.esi) {  // 001FAB81 jnz 0x001FAB93
            LoadSS(c, 1, R32(c.ecx + 0x3C8u));  // 001FAB83 movss xmm1, dword ptr [ecx+0x3C8]
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 001FAB8B addss xmm1, xmm0
            c.xmm[0] = c.xmm[1];  // 001FAB8F movaps xmm0, xmm1
            c.eax = c.eax - 1u;  // 001FAB92 dec eax
        }
        c.edx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));  // 001FAB93 movsx edx, dx
        // cmp eax, edx
        if (int32_t(c.eax) < int32_t(c.edx)) {  // 001FAB98 jl 0x001FABB7
            c.esi = Pop(c);  // 001FABB7 pop esi
            return Ret(c);  // 001FABB8 ret
        }
        c.esi = c.eax;  // 001FAB9A mov esi, eax
        c.esi = uint32_t(int32_t(c.esi) * int32_t(0x1Cu));  // 001FAB9C imul esi, esi, 0x1C
        flags_a = c.eax; c.eax = c.eax - c.edx;  // 001FAB9F sub eax, edx
        c.ecx = c.esi + c.ecx * 1 + 0x14u;  // 001FABA1 lea ecx, [esi+ecx*1+0x14]
        c.eax = c.eax + 1u;  // 001FABA5 inc eax
        do {
            LoadSS(c, 1, R32(c.ecx));  // 001FABA6 movss xmm1, dword ptr [ecx]
            flags_a = c.ecx; c.ecx = c.ecx - 0x1Cu;  // 001FABAA sub ecx, 0x1C
            c.eax = c.eax - 1u; flags_a = c.eax;  // 001FABAD dec eax
            c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];  // 001FABAE addss xmm1, xmm0
            c.xmm[0] = c.xmm[1];  // 001FABB2 movaps xmm0, xmm1
        } while (flags_a != 0);  // 001FABB5 jnz 0x001FABA6
    }
    c.esi = Pop(c);  // 001FABB7 pop esi
    return Ret(c);  // 001FABB8 ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(001FAB40) { Path_RemainingLength(ctx); }

// ---- from scr_game_api.cpp ----
// Game script interface functions (agent 1, round 23): the server's load commands, the functions the game's script
// interface table (filled at 0x302xxx-0x30bxxx) points to for entities by handle (vehicles +0x248, clients +0x23c,
// actors +0x240: flags, speeds, goals, weapons and buttons), hud elements' timed moves, values and timers, the game's
// alloc and free, persistent values, the pad stick and two small event constructors.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Actor_SetFlag2000000 (002F8420): an entity handle: its actor's (+0x240) +0x310 bit 0x2000000 cleared for a true byte argument, set for false
void Actor_SetFlag2000000(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F8420 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8424 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8426 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F847C;  // 002F8430 jnl 0x002F847C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8432 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8439 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F847C;  // 002F843E jnz 0x002F847C
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8440 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F847C;  // 002F8449 jz 0x002F847C
    c.eax = R32(c.eax + 0x240u);  // 002F844B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F847C;  // 002F8453 jz 0x002F847C
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002F8455 mov cl, byte ptr [esp+0x08]
    ua = (c.ecx & 0xFF);
    c.ecx = R32(c.eax + 0x310u);  // 002F845B mov ecx, [eax+0x310]
    if (ua != 0) {  // 002F8461 jz 0x002F8470
        c.ecx = c.ecx & 0xFDFFFFFFu;  // 002F8463 and ecx, 0xFDFFFFFF
        W32(c.eax + 0x310u, c.ecx);  // 002F8469 mov [eax+0x310], ecx
        return Ret(c);  // 002F846F ret
    }
    c.ecx = c.ecx | 0x2000000u;  // 002F8470 or ecx, 0x2000000
    W32(c.eax + 0x310u, c.ecx);  // 002F8476 mov [eax+0x310], ecx
loc_002F847C:
    return Ret(c);  // 002F847C ret
}

// Actor_GetGoalPos (002F8480): an entity handle: its actor's goal into the out vector: the entity origin (+0x140) without a path (+0x740 <= 0) or goal node (+0x746), else the node's origin (+0x44)
void Actor_GetGoalPos(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8480 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8484 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8486 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F853F;  // 002F8490 jnl 0x002F853F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8496 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F849D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F853F;  // 002F84A2 jnz 0x002F853F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F84A8 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F853F;  // 002F84B1 jz 0x002F853F
    c.eax = R32(c.eax + 0x240u);  // 002F84B7 mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F853F;  // 002F84BF jz 0x002F853F
    if (int16_t(uint32_t(R16(c.eax + 0x740u))) <= int16_t(0x0u)) {  // 002F84C9 jnle 0x002F84E7
        c.eax = R32(c.eax);  // 002F84CB mov eax, [eax]
        c.ecx = R32(c.esp + 0x8u);  // 002F84CD mov ecx, [esp+0x08]
        c.eax = c.eax + 0x140u;  // 002F84D1 add eax, 0x140
        c.edx = R32(c.eax);  // 002F84D6 mov edx, [eax]
        W32(c.ecx, c.edx);  // 002F84D8 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 002F84DA mov edx, [eax+0x04]
        W32(c.ecx + 0x4u, c.edx);  // 002F84DD mov [ecx+0x04], edx
        c.eax = R32(c.eax + 0x8u);  // 002F84E0 mov eax, [eax+0x08]
        W32(c.ecx + 0x8u, c.eax);  // 002F84E3 mov [ecx+0x08], eax
        return Ret(c);  // 002F84E6 ret
    }
    SetLow16(c.ecx, uint32_t(R16(c.eax + 0x746u)));  // 002F84E7 mov cx, word ptr [eax+0x746]
    if ((c.ecx & 0xFFFF) == 0) {  // 002F84F1 jnz 0x002F8510
        c.ecx = R32(c.eax);  // 002F84F3 mov ecx, [eax]
        c.edx = R32(c.esp + 0x8u);  // 002F84F5 mov edx, [esp+0x08]
        c.ecx = c.ecx + 0x140u;  // 002F84F9 add ecx, 0x140
        c.eax = R32(c.ecx);  // 002F84FF mov eax, [ecx]
        W32(c.edx, c.eax);  // 002F8501 mov [edx], eax
        c.eax = R32(c.ecx + 0x4u);  // 002F8503 mov eax, [ecx+0x04]
        W32(c.edx + 0x4u, c.eax);  // 002F8506 mov [edx+0x04], eax
        c.ecx = R32(c.ecx + 0x8u);  // 002F8509 mov ecx, [ecx+0x08]
        W32(c.edx + 0x8u, c.ecx);  // 002F850C mov [edx+0x08], ecx
        return Ret(c);  // 002F850F ret
    }
    c.edx = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 002F8510 movsx edx, cx
    c.edx = uint32_t(int32_t(c.edx) * int32_t(0x1Cu));  // 002F8513 imul edx, edx, 0x1C
    c.eax = c.edx + c.eax * 1 + 0x3BCu;  // 002F8516 lea eax, [edx+eax*1+0x3BC]
    c.edx = R32(0x95F4F4u);  // 002F851D mov edx, [0x0095F4F4]
    CallAt(c, 0x000145D0, 0x002F8528);  // 002F8523 call 0x000145D0
    c.ecx = R32(c.esp + 0x8u);  // 002F8528 mov ecx, [esp+0x08]
    c.eax = c.eax + 0x44u;  // 002F852C add eax, 0x44
    c.edx = R32(c.eax);  // 002F852F mov edx, [eax]
    W32(c.ecx, c.edx);  // 002F8531 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 002F8533 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 002F8536 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 002F8539 mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 002F853C mov [ecx+0x08], eax
loc_002F853F:
    return Ret(c);  // 002F853F ret
}

// Actor_SetGoalRadius (002F86B0): an entity handle: its actor's goal radius +0x200 set when the argument is over 20 (0x83eb5c), +0x1e8 cleared
void Actor_SetGoalRadius(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F86B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F86B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F86B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8702;  // 002F86C0 jnl 0x002F8702
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F86C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F86C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8702;  // 002F86CE jnz 0x002F8702
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F86D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8702;  // 002F86D9 jz 0x002F8702
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002F86DB movss xmm0, dword ptr [esp+0x08]
    fa = c.xmm[0].f[0]; fb = F(0x83EB5Cu);
    c.eax = R32(c.eax + 0x240u);  // 002F86E8 mov eax, [eax+0x240]
    if (fa > fb) {  // 002F86EE jbe 0x002F86F8
        W32(c.eax + 0x200u, c.xmm[0].u[0]);  // 002F86F0 movss [eax+0x200], xmm0
    }
    W32(c.eax + 0x1E8u, 0x0u);  // 002F86F8 mov dword ptr [eax+0x1E8], 0x00
loc_002F8702:
    return Ret(c);  // 002F8702 ret
}

// Actor_SetGoalPos (002F8710): an entity handle: its actor's goal point +0x1ec..+0x1f4 set, the radius +0x200 the argument, at least 20, +0x1e8 set
void Actor_SetGoalPos(X86Context& c) {
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F8710 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8714 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8716 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8795;  // 002F8720 jnl 0x002F8795
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8722 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8729 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8795;  // 002F872E jnz 0x002F8795
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8730 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8795;  // 002F8739 jz 0x002F8795
    c.ecx = R32(c.esp + 0x8u);  // 002F873B mov ecx, [esp+0x08]
    c.edx = R32(c.ecx);  // 002F873F mov edx, [ecx]
    c.eax = R32(c.eax + 0x240u);  // 002F8741 mov eax, [eax+0x240]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002F8747 movss xmm1, dword ptr [esp+0x0C]
    LoadSS(c, 0, R32(0x83EB5Cu));  // 002F874D movss xmm0, dword ptr [0x0083EB5C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.eax + 0x1ECu, c.edx);  // 002F8758 mov [eax+0x1EC], edx
    c.edx = R32(c.ecx + 0x4u);  // 002F875E mov edx, [ecx+0x04]
    W32(c.eax + 0x1F0u, c.edx);  // 002F8761 mov [eax+0x1F0], edx
    c.ecx = R32(c.ecx + 0x8u);  // 002F8767 mov ecx, [ecx+0x08]
    W32(c.eax + 0x1F4u, c.ecx);  // 002F876A mov [eax+0x1F4], ecx
    if (fa > fb) {  // 002F8770 jbe 0x002F877A
        W32(c.eax + 0x200u, c.xmm[1].u[0]);  // 002F8772 movss [eax+0x200], xmm1
    }
    if (c.xmm[0].f[0] > F(c.eax + 0x200u)) {  // 002F8781 jbe 0x002F878B
        W32(c.eax + 0x200u, c.xmm[0].u[0]);  // 002F8783 movss [eax+0x200], xmm0
    }
    W32(c.eax + 0x1E8u, 0x1u);  // 002F878B mov dword ptr [eax+0x1E8], 0x01
loc_002F8795:
    return Ret(c);  // 002F8795 ret
}

// Actor_GetByte3B1 (002F87B0): an entity handle: its actor's byte +0x3b1 (0 without one)
void Actor_GetByte3B1(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F87B0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F87B4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F87B6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F87E5;  // 002F87C0 jnl 0x002F87E5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F87C2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F87C9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F87E5;  // 002F87CE jnz 0x002F87E5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F87D0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F87E5;  // 002F87D9 jz 0x002F87E5
    c.eax = R32(c.eax + 0x240u);  // 002F87DB mov eax, [eax+0x240]
    if (c.eax != 0) goto loc_002F87E8;  // 002F87E3 jnz 0x002F87E8
loc_002F87E5:
    c.eax = 0u;  // 002F87E5 xor eax, eax
    return Ret(c);  // 002F87E7 ret
loc_002F87E8:
    c.eax = uint32_t(R8(c.eax + 0x3B1u));  // 002F87E8 movzx eax, byte ptr [eax+0x3B1]
    return Ret(c);  // 002F87EF ret
}

// Actor_GetTurretHandle (002F89A0): an entity handle: the handle (+0x224) of its actor's turret (+0x136c) when Actor_IsUsingTurret, else 0
void Actor_GetTurretHandle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F89A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F89A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F89A6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002F89B0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F89ED;  // 002F89B1 jnl 0x002F89ED
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F89B3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F89BA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F89ED;  // 002F89BF jnz 0x002F89ED
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F89C1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F89ED;  // 002F89CA jz 0x002F89ED
    c.esi = R32(c.eax + 0x240u);  // 002F89CC mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_002F89ED;  // 002F89D4 jz 0x002F89ED
    CallAt(c, 0x001FE0C0, 0x002F89DB);  // 002F89D6 call 0x001FE0C0
    if (c.eax == 0) goto loc_002F89ED;  // 002F89DD jz 0x002F89ED
    c.eax = R32(c.esi + 0x136Cu);  // 002F89DF mov eax, [esi+0x136C]
    c.eax = R32(c.eax + 0x224u);  // 002F89E5 mov eax, [eax+0x224]
    c.esi = Pop(c);  // 002F89EB pop esi
    return Ret(c);  // 002F89EC ret
loc_002F89ED:
    c.eax = 0u;  // 002F89ED xor eax, eax
    c.esi = Pop(c);  // 002F89EF pop esi
    return Ret(c);  // 002F89F0 ret
}

// Actor_Set1370 (002F8A00): an entity handle: its actor's +0x1370 set to the argument
void Actor_Set1370(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8A00 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8A04 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8A06 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8A3F;  // 002F8A10 jnl 0x002F8A3F
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8A12 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8A19 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8A3F;  // 002F8A1E jnz 0x002F8A3F
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8A20 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8A3F;  // 002F8A29 jz 0x002F8A3F
    c.eax = R32(c.eax + 0x240u);  // 002F8A2B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F8A3F;  // 002F8A33 jz 0x002F8A3F
    c.ecx = R32(c.esp + 0x8u);  // 002F8A35 mov ecx, [esp+0x08]
    W32(c.eax + 0x1370u, c.ecx);  // 002F8A39 mov [eax+0x1370], ecx
loc_002F8A3F:
    return Ret(c);  // 002F8A3F ret
}

// Actor_SetPose (002F8A40): an entity handle and a name: its actor's +0x280 set by the name's hash (Com_HashKeyNoCase) against five strings (8, 4, 6, 3, 0); the entity's +0x2a4 bit 0x10000 set for the first, cleared otherwise
void Actor_SetPose(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8A40 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8A44 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8A46 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8B17;  // 002F8A50 jnl 0x002F8B17
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8A56 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8A5D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8B17;  // 002F8A62 jnz 0x002F8B17
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8A68 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8B17;  // 002F8A71 jz 0x002F8B17
    Push(c, c.esi);  // 002F8A77 push esi
    c.esi = R32(c.eax + 0x240u);  // 002F8A78 mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_002F8B16;  // 002F8A80 jz 0x002F8B16
    c.eax = R32(c.esp + 0xCu);  // 002F8A86 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 002F8A8A mov eax, [eax]
    if (c.eax != 0) {  // 002F8A8E jz 0x002F8A95
        c.edx = c.eax + 0x6u;  // 002F8A90 lea edx, [eax+0x06]
        goto loc_002F8A97;  // 002F8A93 jmp 0x002F8A97
    }
    c.edx = 0u;  // 002F8A95 xor edx, edx
loc_002F8A97:
    CallAt(c, 0x00292FE0, 0x002F8A9C);  // 002F8A97 call 0x00292FE0
    if (c.eax == R32(0x97A868u)) {  // 002F8AA2 jnz 0x002F8ABC
        W32(c.esi + 0x280u, 0x8u);  // 002F8AA4 mov dword ptr [esi+0x280], 0x08
        c.esi = R32(c.esi);  // 002F8AAE mov esi, [esi]
        W32(c.esi + 0x2A4u, R32(c.esi + 0x2A4u) | 0x10000u);  // 002F8AB0 or dword ptr [esi+0x2A4], 0x10000
        c.esi = Pop(c);  // 002F8ABA pop esi
        return Ret(c);  // 002F8ABB ret
    }
    c.ecx = R32(c.esi);  // 002F8ABC mov ecx, [esi]
    W32(c.ecx + 0x2A4u, R32(c.ecx + 0x2A4u) & 0xFFFEFFFFu);  // 002F8ABE and dword ptr [ecx+0x2A4], 0xFFFEFFFF
    if (c.eax == R32(0x97A6F0u)) {  // 002F8ACE jnz 0x002F8ADC
        W32(c.esi + 0x280u, 0x4u);  // 002F8AD0 mov dword ptr [esi+0x280], 0x04
        c.esi = Pop(c);  // 002F8ADA pop esi
        return Ret(c);  // 002F8ADB ret
    }
    if (c.eax == R32(0x97A740u)) {  // 002F8AE2 jnz 0x002F8AF0
        W32(c.esi + 0x280u, 0x6u);  // 002F8AE4 mov dword ptr [esi+0x280], 0x06
        c.esi = Pop(c);  // 002F8AEE pop esi
        return Ret(c);  // 002F8AEF ret
    }
    if (c.eax == R32(0x97A658u)) {  // 002F8AF6 jnz 0x002F8B04
        W32(c.esi + 0x280u, 0x3u);  // 002F8AF8 mov dword ptr [esi+0x280], 0x03
        c.esi = Pop(c);  // 002F8B02 pop esi
        return Ret(c);  // 002F8B03 ret
    }
    if (c.eax != R32(0x97A86Cu)) goto loc_002F8B16;  // 002F8B0A jnz 0x002F8B16
    W32(c.esi + 0x280u, 0x0u);  // 002F8B0C mov dword ptr [esi+0x280], 0x00
loc_002F8B16:
    c.esi = Pop(c);  // 002F8B16 pop esi
loc_002F8B17:
    return Ret(c);  // 002F8B17 ret
}

// Actor_Set268ByName (002F8B20): an entity handle and a script string: its actor's +0x268 set to 1, 2 or 3 for three names (ScriptString_EqualsString)
void Actor_Set268ByName(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8B20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8B24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8B26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8BBB;  // 002F8B30 jnl 0x002F8BBB
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8B36 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8B3D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8BBB;  // 002F8B42 jnz 0x002F8BBB
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8B44 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8BBB;  // 002F8B4D jz 0x002F8BBB
    Push(c, c.esi);  // 002F8B4F push esi
    c.esi = R32(c.eax + 0x240u);  // 002F8B50 mov esi, [eax+0x240]
    if (c.esi != 0) {  // 002F8B58 jz 0x002F8BBA
        Push(c, c.edi);  // 002F8B5A push edi
        c.edi = R32(c.esp + 0x10u);  // 002F8B5B mov edi, [esp+0x10]
        Push(c, 0x984B60u);  // 002F8B5F push 0x984B60
        Push(c, c.edi);  // 002F8B64 push edi
        CallAt(c, 0x0011D820, 0x002F8B6A);  // 002F8B65 call 0x0011D820
        c.esp = c.esp + 0x8u;  // 002F8B6A add esp, 0x08
        if ((c.eax & 0xFF) != 0) {  // 002F8B6F jz 0x002F8B7E
            c.edi = Pop(c);  // 002F8B71 pop edi
            W32(c.esi + 0x268u, 0x1u);  // 002F8B72 mov dword ptr [esi+0x268], 0x01
            c.esi = Pop(c);  // 002F8B7C pop esi
            return Ret(c);  // 002F8B7D ret
        }
        Push(c, 0x984BB0u);  // 002F8B7E push 0x984BB0
        Push(c, c.edi);  // 002F8B83 push edi
        CallAt(c, 0x0011D820, 0x002F8B89);  // 002F8B84 call 0x0011D820
        c.esp = c.esp + 0x8u;  // 002F8B89 add esp, 0x08
        if ((c.eax & 0xFF) != 0) {  // 002F8B8E jz 0x002F8B9D
            c.edi = Pop(c);  // 002F8B90 pop edi
            W32(c.esi + 0x268u, 0x2u);  // 002F8B91 mov dword ptr [esi+0x268], 0x02
            c.esi = Pop(c);  // 002F8B9B pop esi
            return Ret(c);  // 002F8B9C ret
        }
        Push(c, 0x984BA8u);  // 002F8B9D push 0x984BA8
        Push(c, c.edi);  // 002F8BA2 push edi
        CallAt(c, 0x0011D820, 0x002F8BA8);  // 002F8BA3 call 0x0011D820
        c.esp = c.esp + 0x8u;  // 002F8BA8 add esp, 0x08
        if ((c.eax & 0xFF) != 0) {  // 002F8BAD jz 0x002F8BB9
            W32(c.esi + 0x268u, 0x3u);  // 002F8BAF mov dword ptr [esi+0x268], 0x03
        }
        c.edi = Pop(c);  // 002F8BB9 pop edi
    }
    c.esi = Pop(c);  // 002F8BBA pop esi
loc_002F8BBB:
    return Ret(c);  // 002F8BBB ret
}

// Actor_SetAllowedStances (002F8C20): an entity handle and three string handles: its actor's +0x244 the stance bits (1, 2, 4) they name, all (7) for none
void Actor_SetAllowedStances(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F8C20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8C24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8C26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8D46;  // 002F8C30 jnl 0x002F8D46
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8C36 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8C3D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8D46;  // 002F8C42 jnz 0x002F8D46
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8C48 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8D46;  // 002F8C51 jz 0x002F8D46
    c.eax = R32(c.eax + 0x240u);  // 002F8C57 mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F8D46;  // 002F8C5F jz 0x002F8D46
    c.ecx = R32(c.esp + 0x8u);  // 002F8C65 mov ecx, [esp+0x08]
    Push(c, c.ebx);  // 002F8C69 push ebx
    W32(c.eax + 0x244u, 0x0u);  // 002F8C6A mov dword ptr [eax+0x244], 0x00
    ua = c.ecx; ub = R32(0x97A7E8u);
    c.edx = 0x1u;  // 002F8C7A mov edx, 0x01
    if (ua == ub) {  // 002F8C7F jnz 0x002F8C89
        W32(c.eax + 0x244u, c.edx);  // 002F8C81 mov [eax+0x244], edx
        goto loc_002F8CAF;  // 002F8C87 jmp 0x002F8CAF
    }
    if (c.ecx == R32(0x97A674u)) {  // 002F8C8F jnz 0x002F8C9D
        W32(c.eax + 0x244u, 0x2u);  // 002F8C91 mov dword ptr [eax+0x244], 0x02
        goto loc_002F8CAF;  // 002F8C9B jmp 0x002F8CAF
    }
    if (c.ecx != R32(0x97A764u)) goto loc_002F8CAF;  // 002F8CA3 jnz 0x002F8CAF
    W32(c.eax + 0x244u, 0x4u);  // 002F8CA5 mov dword ptr [eax+0x244], 0x04
loc_002F8CAF:
    c.ecx = R32(c.esp + 0x10u);  // 002F8CAF mov ecx, [esp+0x10]
    if (c.ecx == R32(0x97A7E8u)) {  // 002F8CB9 jnz 0x002F8CC5
        c.ecx = R32(c.eax + 0x244u);  // 002F8CBB mov ecx, [eax+0x244]
        c.ecx = c.ecx | c.edx;  // 002F8CC1 or ecx, edx
        goto loc_002F8CE9;  // 002F8CC3 jmp 0x002F8CE9
    }
    if (c.ecx == R32(0x97A674u)) {  // 002F8CCB jnz 0x002F8CD8
        c.ecx = R32(c.eax + 0x244u);  // 002F8CCD mov ecx, [eax+0x244]
        c.ecx = c.ecx | 0x2u;  // 002F8CD3 or ecx, 0x02
        goto loc_002F8CE9;  // 002F8CD6 jmp 0x002F8CE9
    }
    if (c.ecx != R32(0x97A764u)) goto loc_002F8CEF;  // 002F8CDE jnz 0x002F8CEF
    c.ecx = R32(c.eax + 0x244u);  // 002F8CE0 mov ecx, [eax+0x244]
    c.ecx = c.ecx | 0x4u;  // 002F8CE6 or ecx, 0x04
loc_002F8CE9:
    W32(c.eax + 0x244u, c.ecx);  // 002F8CE9 mov [eax+0x244], ecx
loc_002F8CEF:
    c.ebx = R32(0x97A7E8u);  // 002F8CEF mov ebx, [0x0097A7E8]
    c.ecx = R32(c.esp + 0x14u);  // 002F8CF5 mov ecx, [esp+0x14]
    ua = c.ecx; ub = c.ebx;
    c.ebx = Pop(c);  // 002F8CFB pop ebx
    if (ua == ub) {  // 002F8CFC jnz 0x002F8D08
        c.ecx = R32(c.eax + 0x244u);  // 002F8CFE mov ecx, [eax+0x244]
        c.ecx = c.ecx | c.edx;  // 002F8D04 or ecx, edx
        goto loc_002F8D2C;  // 002F8D06 jmp 0x002F8D2C
    }
    if (c.ecx == R32(0x97A674u)) {  // 002F8D0E jnz 0x002F8D1B
        c.ecx = R32(c.eax + 0x244u);  // 002F8D10 mov ecx, [eax+0x244]
        c.ecx = c.ecx | 0x2u;  // 002F8D16 or ecx, 0x02
        goto loc_002F8D2C;  // 002F8D19 jmp 0x002F8D2C
    }
    if (c.ecx != R32(0x97A764u)) goto loc_002F8D32;  // 002F8D21 jnz 0x002F8D32
    c.ecx = R32(c.eax + 0x244u);  // 002F8D23 mov ecx, [eax+0x244]
    c.ecx = c.ecx | 0x4u;  // 002F8D29 or ecx, 0x04
loc_002F8D2C:
    W32(c.eax + 0x244u, c.ecx);  // 002F8D2C mov [eax+0x244], ecx
loc_002F8D32:
    c.ecx = R32(c.eax + 0x244u);  // 002F8D32 mov ecx, [eax+0x244]
    if (c.ecx != 0) goto loc_002F8D46;  // 002F8D3A jnz 0x002F8D46
    W32(c.eax + 0x244u, 0x7u);  // 002F8D3C mov dword ptr [eax+0x244], 0x07
loc_002F8D46:
    return Ret(c);  // 002F8D46 ret
}

// Actor_GetPathFlag (002F8D50): an entity handle: bit 0 of its actor's +0x77c when it has a path (+0x740 > 0), else 0
void Actor_GetPathFlag(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8D50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8D54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8D56 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8D99;  // 002F8D60 jnl 0x002F8D99
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8D62 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8D69 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8D99;  // 002F8D6E jnz 0x002F8D99
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8D70 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8D99;  // 002F8D79 jz 0x002F8D99
    c.eax = R32(c.eax + 0x240u);  // 002F8D7B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F8D99;  // 002F8D83 jz 0x002F8D99
    if (int16_t(uint32_t(R16(c.eax + 0x740u))) <= int16_t(0x0u)) goto loc_002F8D99;  // 002F8D8D jle 0x002F8D99
    c.eax = R32(c.eax + 0x77Cu);  // 002F8D8F mov eax, [eax+0x77C]
    c.eax = c.eax & 0x1u;  // 002F8D95 and eax, 0x01
    return Ret(c);  // 002F8D98 ret
loc_002F8D99:
    c.eax = 0u;  // 002F8D99 xor eax, eax
    return Ret(c);  // 002F8D9B ret
}

// Actor_SetRates (002F8ED0): an entity handle: its actor's +0x178..+0x180 set from three words, +0x188, +0x18c to 1 over two floats
void Actor_SetRates(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8ED0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8ED4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8ED6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8F4A;  // 002F8EE0 jnl 0x002F8F4A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8EE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8EE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8F4A;  // 002F8EEE jnz 0x002F8F4A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8EF0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8F4A;  // 002F8EF9 jz 0x002F8F4A
    c.eax = R32(c.eax + 0x240u);  // 002F8EFB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F8F4A;  // 002F8F03 jz 0x002F8F4A
    c.ecx = R32(c.esp + 0x10u);  // 002F8F05 mov ecx, [esp+0x10]
    LoadSS(c, 0, R32(0x83EB20u));  // 002F8F09 movss xmm0, dword ptr [0x0083EB20]
    c.edx = R32(c.esp + 0x14u);  // 002F8F11 mov edx, [esp+0x14]
    c.xmm[1] = c.xmm[0];  // 002F8F15 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x8u);  // 002F8F18 divss xmm1, [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 002F8F1E divss xmm0, [esp+0x0C]
    W32(c.eax + 0x178u, c.ecx);  // 002F8F24 mov [eax+0x178], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002F8F2A mov ecx, [esp+0x18]
    W32(c.eax + 0x188u, c.xmm[1].u[0]);  // 002F8F2E movss [eax+0x188], xmm1
    W32(c.eax + 0x18Cu, c.xmm[0].u[0]);  // 002F8F36 movss [eax+0x18C], xmm0
    W32(c.eax + 0x17Cu, c.edx);  // 002F8F3E mov [eax+0x17C], edx
    W32(c.eax + 0x180u, c.ecx);  // 002F8F44 mov [eax+0x180], ecx
loc_002F8F4A:
    return Ret(c);  // 002F8F4A ret
}

// Actor_SetSixWords (002F8FA0): an entity handle: its actor's +0x160..+0x174 set from six words
void Actor_SetSixWords(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8FA0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8FA4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8FA6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F9011;  // 002F8FB0 jnl 0x002F9011
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8FB2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8FB9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F9011;  // 002F8FBE jnz 0x002F9011
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8FC0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F9011;  // 002F8FC9 jz 0x002F9011
    c.eax = R32(c.eax + 0x240u);  // 002F8FCB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F9011;  // 002F8FD3 jz 0x002F9011
    c.ecx = R32(c.esp + 0x8u);  // 002F8FD5 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 002F8FD9 mov edx, [esp+0x0C]
    W32(c.eax + 0x160u, c.ecx);  // 002F8FDD mov [eax+0x160], ecx
    c.ecx = R32(c.esp + 0x10u);  // 002F8FE3 mov ecx, [esp+0x10]
    W32(c.eax + 0x164u, c.edx);  // 002F8FE7 mov [eax+0x164], edx
    c.edx = R32(c.esp + 0x14u);  // 002F8FED mov edx, [esp+0x14]
    W32(c.eax + 0x168u, c.ecx);  // 002F8FF1 mov [eax+0x168], ecx
    c.ecx = R32(c.esp + 0x18u);  // 002F8FF7 mov ecx, [esp+0x18]
    W32(c.eax + 0x16Cu, c.edx);  // 002F8FFB mov [eax+0x16C], edx
    c.edx = R32(c.esp + 0x1Cu);  // 002F9001 mov edx, [esp+0x1C]
    W32(c.eax + 0x170u, c.ecx);  // 002F9005 mov [eax+0x170], ecx
    W32(c.eax + 0x174u, c.edx);  // 002F900B mov [eax+0x174], edx
loc_002F9011:
    return Ret(c);  // 002F9011 ret
}
}  // namespace
DECOMP_FUNC(002F8420) { decomp::Actor_SetFlag2000000(ctx); }
DECOMP_FUNC(002F8480) { decomp::Actor_GetGoalPos(ctx); }
DECOMP_FUNC(002F86B0) { decomp::Actor_SetGoalRadius(ctx); }
DECOMP_FUNC(002F8710) { decomp::Actor_SetGoalPos(ctx); }
DECOMP_FUNC(002F87B0) { decomp::Actor_GetByte3B1(ctx); }
DECOMP_FUNC(002F89A0) { decomp::Actor_GetTurretHandle(ctx); }
DECOMP_FUNC(002F8A00) { decomp::Actor_Set1370(ctx); }
DECOMP_FUNC(002F8A40) { decomp::Actor_SetPose(ctx); }
DECOMP_FUNC(002F8B20) { decomp::Actor_Set268ByName(ctx); }
DECOMP_FUNC(002F8C20) { decomp::Actor_SetAllowedStances(ctx); }
DECOMP_FUNC(002F8D50) { decomp::Actor_GetPathFlag(ctx); }
DECOMP_FUNC(002F8ED0) { decomp::Actor_SetRates(ctx); }
DECOMP_FUNC(002F8FA0) { decomp::Actor_SetSixWords(ctx); }

// ---- from scr_handles.cpp ----
// Script builtins and helpers that work on an entity by its handle (the low 12 bits index the handle table 0x97a968,
// {entity, serial} for 0x540 entities, the bits above must match the serial): an actor part check, a byte of the
// entity's render entity, the angles and origin of a tag, the actor's script flags and anim slot, and a few script
// side helpers around them (a string argument passed on as an empty script string, the music call, the anim tree
// update of every BRO function, two entity searches by field, the BRO import slots).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx and the SSE registers as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {
constexpr uint32_t kWarn = 0x002A93D0;     // the script warning print (format, ...)

uint32_t R32_scr_handles(uint32_t a) { return kernel::R32(a); }
void W32_scr_handles(uint32_t a, uint32_t v) { kernel::W32(a, v); }

// a call with its arguments pushed below esp and the game's return address; registers as the callee leaves them,
// esp back where it was before the pushes
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32_scr_handles(c.esp, *--p);
    }
    c.esp -= 4;
    W32_scr_handles(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

// the entity of a handle: eax the entity (true), or the game's registers where it gave up (false). ecx the handle's
// serial bits and edx the table's serial once the index is in range
bool Lookup(X86Context& c, uint32_t handle) {
    c.ecx = handle;
    c.eax = handle & 0xFFF;
    if (c.eax >= 0x540) return false;
    c.edx = R32_scr_handles(kHandles + 4 + c.eax * 8);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return false;
    c.eax = R32_scr_handles(kHandles + c.eax * 8);
    return c.eax != 0;
}
}  // namespace

// Actor_SetAnimSlot (handle, &slot): the actor's (+0x248) anim slot (+0x17a, a word) set and +0x2f8 cleared, with a
// warning when the actor's state (+0x297) is 2; nothing for slot -1
void Actor_SetAnimSlot(X86Context& c) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_handles(esp0 + 4))) return;
    W32_scr_handles(esp0 - 4, c.edi);
    c.edi = R32_scr_handles(esp0 + 8);
    if (R32_scr_handles(c.edi) != 0xFFFFFFFFu) {
        W32_scr_handles(esp0 - 8, c.esi);
        c.esi = R32_scr_handles(c.eax + 0x248);
        if (c.esi != 0) {
            if (kernel::G<uint8_t>(c.eax + 0x297) == 2) {
                c.esp = esp0 - 8;
                Raw(kWarn, {0x008319F4}, 0x002F7103);
                c.esp = esp0;
            }
            c.eax = (c.eax & 0xFFFF0000u) | kernel::G<uint16_t>(c.edi);
            kernel::G<uint16_t>(c.esi + 0x17A) = uint16_t(c.eax);
            W32_scr_handles(c.esi + 0x2F8, 0);
        }
        c.esi = R32_scr_handles(esp0 - 8);
    }
    c.edi = R32_scr_handles(esp0 - 4);
}

// Actor_StartAnimSlot (handle): the actor's state (+0x297) set to 1, with warnings when it was 2 and when the
// actor's slot word is negative
void Actor_StartAnimSlot(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.ecx = R32_scr_handles(esp0 + 4);
    c.eax = c.ecx & 0xFFF;
    if (c.eax >= 0x540) return;
    c.edx = R32_scr_handles(kHandles + 4 + c.eax * 8);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return;
    W32_scr_handles(esp0 - 4, c.esi);
    c.esi = R32_scr_handles(kHandles + c.eax * 8);
    if (c.esi != 0) {
        W32_scr_handles(esp0 - 8, c.edi);
        c.edi = R32_scr_handles(c.esi + 0x248);
        if (c.edi != 0) {
            c.esp = esp0 - 8;
            if (kernel::G<uint8_t>(c.esi + 0x297) == 2) Raw(kWarn, {0x008319F4}, 0x002F71EA);
            if (int16_t(kernel::G<uint16_t>(c.edi)) < 0) Raw(kWarn, {0x008319BC}, 0x002F71FD);
            kernel::G<uint8_t>(c.esi + 0x297) = 1;
            c.esp = esp0;
        }
        c.edi = R32_scr_handles(esp0 - 8);
    }
    c.esi = R32_scr_handles(esp0 - 4);
}
}  // namespace
DECOMP_FUNC(002F70B0) {
    decomp::Actor_SetAnimSlot(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(002F71A0) {
    decomp::Actor_StartAnimSlot(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from sv_cm_small3.cpp ----
// Small server, collision, script, model and sound helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/sv_cm_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Actor_GetAllowedStanceMask (002A9F90): (ECX node): the stances the node allows (bits 1 stand, 2 crouch, 4 prone)
// from its disallow flags (+0x46: 4 stand, 2 crouch, 1 prone).
void Actor_GetAllowedStanceMask(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow16(c.ecx, uint32_t(R16(c.ecx + 0x46u)));
    ua = (c.ecx & 0xFF); ub = 0x4u;
    c.eax = 0x7u;
    if ((ua & ub) != 0) {
        c.eax = 0x6u;
    }
    if (((c.ecx & 0xFF) & 0x2u) != 0) {
        c.eax = c.eax & 0xFFFFFFFDu;
    }
    if (((c.ecx & 0xFF) & 0x1u) != 0) {
        c.eax = c.eax & 0xFFFFFFFBu;
    }
    return Ret(c);
}

// ResourceManager_OnZoneRemoved (002B1170): (ResourceManager vtable slot 1): +0x194 cleared when zone is the
// stream system's (0x0095f638) +0x34.
void ResourceManager_OnZoneRemoved(X86Context& c) {
    c.eax = R32(0x95F638u);
    c.edx = R32(c.eax + 0x34u);
    if (c.edx == R32(c.esp + 0x4u)) {
        W32(c.ecx + 0x194u, 0x0u);
    }
    return Ret(c, 0x4);
}

// PathNode_IsUnclaimedFor (002B1210): (EAX node, ECX sentient): 1 when the sentient holds the claim (+4) or both
// the team's claim time (+8 + team * 4, team = sentient +4) and +8 have passed (level_time), else 0.
void PathNode_IsUnclaimedFor(X86Context& c) {
    if (R32(c.eax + 0x4u) == c.ecx) {
        c.eax = 0x1u;
        return Ret(c);
    }
    c.edx = R32(c.ecx + 0x4u);
    c.ecx = R32(0x98540Cu);
    Push(c, c.esi);
    if (int32_t(c.ecx) <= int32_t(R32(c.eax + c.edx * 4 + 0x8u))) {
        c.eax = 0u;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.esi = R32(c.eax + 0x8u);
    c.edx = 0u;
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);
    c.esi = Pop(c);
    c.eax = c.edx;
    return Ret(c);
}

// PathNode_FindNearestNoPlanes (002EABB0): TODO.
void PathNode_FindNearestNoPlanes(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0xCu);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x18u);
    Push(c, c.edx);
    CallAt(c, 0x002EA820, 0x002EABCA);
    c.esp = c.esp + 0x18u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A9F90) { decomp::Actor_GetAllowedStanceMask(ctx); }
DECOMP_FUNC(002B1170) { decomp::ResourceManager_OnZoneRemoved(ctx); }
DECOMP_FUNC(002B1210) { decomp::PathNode_IsUnclaimedFor(ctx); }
DECOMP_FUNC(002EABB0) { decomp::PathNode_FindNearestNoPlanes(ctx); }

// ---- from tiny.cpp ----
// Tiny functions the game calls from many places: empty functions, constant results (type ids, the effect actions'
// four-character ids), this returned, single stores, and thunks that jump to another function
// (ScriptString_Release, SndVoice_Free, Com_HashKeyNoCase, FX_StopEffectById).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from); a jump stays a jump (the callee
// returns to the caller).
namespace decomp {
namespace {
using namespace regs;

// Return_Zero_001FAB10: 0 in eax
void Return_Zero_001FAB10(X86Context& c) {
    c.eax = 0u;  // 001FAB10 xor eax, eax
    Ret(c);  // 001FAB12 ret
}

// Nop_001FAB20: an empty function
void Nop_001FAB20(X86Context& c) {
    Ret(c);  // 001FAB20 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(001FAB10) { Return_Zero_001FAB10(ctx); }
DECOMP_FUNC(001FAB20) { Nop_001FAB20(ctx); }

// ---- from a1_r25.cpp ----
// Agent 1, round 25: more of the game's script interface functions (the table filled at 0x309xxx, after those of
// scr_misc_api.cpp): entity links to tags, bad places, box and item spawns, rotations and moves along one axis,
// cached tag matrices, anim deltas and start origins, actor grenades, turrets, prone, melee, visibility and cover,
// doors' paths, sounds, radius damage, magic bullets and actor spawners.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Actor_CheckMoveTo (00305470): an entity handle, a point and a byte: the actor's move to the point tested (0x2dcc60 with bounds 0x98a550 / 24 / 60 and the callbacks 0x2601a0, 0x2601e0); al whether it passed, 0 for no actor
void Actor_CheckMoveTo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00305470 push ebp
    c.ebp = c.esp;  // 00305471 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00305473 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 00305476 sub esp, 0x2C
    c.edx = R32(c.ebp + 0x8u);  // 00305479 mov edx, [ebp+0x08]
    c.eax = c.edx;  // 0030547C mov eax, edx
    c.eax = c.eax & 0xFFFu;  // 0030547E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00305488 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_003054B0;  // 00305489 jnl 0x003054B0
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 0030548B mov esi, [eax*8+0x97A96C]
    c.ecx = c.edx;  // 00305492 mov ecx, edx
    c.ecx = c.ecx >> 12u;  // 00305494 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_003054B0;  // 00305499 jnz 0x003054B0
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0030549B mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003054B0;  // 003054A4 jz 0x003054B0
    c.ecx = R32(c.eax + 0x240u);  // 003054A6 mov ecx, [eax+0x240]
    if (c.ecx != 0) goto loc_003054B7;  // 003054AE jnz 0x003054B7
loc_003054B0:
    SetLow8(c.eax, 0u);  // 003054B0 xor al, al
    c.esi = Pop(c);  // 003054B2 pop esi
    c.esp = c.ebp;  // 003054B3 mov esp, ebp
    c.ebp = Pop(c);  // 003054B5 pop ebp
    return Ret(c);  // 003054B6 ret
loc_003054B7:
    c.eax = R32(0x82E110u);  // 003054B7 mov eax, [0x0082E110]
    c.ecx = R32(0x82E114u);  // 003054BC mov ecx, [0x0082E114]
    Push(c, 0x42700000u);  // 003054C2 push 0x42700000
    W32(c.esp + 0x24u, c.eax);  // 003054C7 mov [esp+0x24], eax
    c.eax = R32(0x82E118u);  // 003054CB mov eax, [0x0082E118]
    Push(c, 0x1u);  // 003054D0 push 0x01
    Push(c, 0x2601E0u);  // 003054D2 push 0x2601E0
    W32(c.esp + 0x34u, c.eax);  // 003054D7 mov [esp+0x34], eax
    c.eax = R32(c.ebp + 0xCu);  // 003054DB mov eax, [ebp+0x0C]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 003054DE movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 003054E3 movss xmm0, dword ptr [eax]
    Push(c, 0x2601A0u);  // 003054E7 push 0x2601A0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 003054EC movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 003054F2 movss xmm1, dword ptr [eax+0x04]
    c.eax = c.esp + 0x30u;  // 003054F7 lea eax, [esp+0x30]
    Push(c, c.eax);  // 003054FB push eax
    c.eax = R32(c.ebp + 0x10u);  // 003054FC mov eax, [ebp+0x10]
    Push(c, 0x1u);  // 003054FF push 0x01
    Push(c, 0x0u);  // 00305501 push 0x00
    Push(c, 0x0u);  // 00305503 push 0x00
    Push(c, 0x0u);  // 00305505 push 0x00
    Push(c, c.eax);  // 00305507 push eax
    c.eax = R32(0x98A550u);  // 00305508 mov eax, [0x0098A550]
    Push(c, 0x41C00000u);  // 0030550D push 0x41C00000
    W32(c.esp + 0x50u, c.ecx);  // 00305512 mov [esp+0x50], ecx
    c.ecx = R32(0x82E11Cu);  // 00305516 mov ecx, [0x0082E11C]
    Push(c, c.eax);  // 0030551C push eax
    c.eax = c.esp + 0x40u;  // 0030551D lea eax, [esp+0x40]
    W32(c.esp + 0x5Cu, c.ecx);  // 00305521 mov [esp+0x5C], ecx
    c.ecx = uint32_t(R8(c.ebp + 0x14u));  // 00305525 movzx ecx, byte ptr [ebp+0x14]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00305529 movss [esp+0x4C], xmm0
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0030552F movss [esp+0x44], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00305535 movss [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0030553B movaps xmm0, [esp+0x40]
    Push(c, c.eax);  // 00305540 push eax
    Push(c, c.edx);  // 00305541 push edx
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00305542 movaps [esp+0x48], xmm0
    CallAt(c, 0x002DCC60, 0x0030554C);  // 00305547 call 0x002DCC60
    c.esp = c.esp + 0x38u;  // 0030554C add esp, 0x38
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00305551 setnz al
    c.esi = Pop(c);  // 00305554 pop esi
    c.esp = c.ebp;  // 00305555 mov esp, ebp
    c.ebp = Pop(c);  // 00305557 pop ebp
    return Ret(c);  // 00305558 ret
}

// Actor_GetNearestNode (003062A0): an entity handle: the actor's nearest path node (Sentient_CachedNearestNode, radius 192) stored at +0x7e0; eax its number, 0 for none
void Actor_GetNearestNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003062A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003062A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003062A6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 003062B0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00306308;  // 003062B1 jnl 0x00306308
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003062B3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003062BA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00306308;  // 003062BF jnz 0x00306308
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 003062C1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00306308;  // 003062CA jz 0x00306308
    c.esi = R32(c.eax + 0x240u);  // 003062CC mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_00306308;  // 003062D4 jz 0x00306308
    Push(c, c.edi);  // 003062D6 push edi
    c.edi = R32(c.esi + 0x4u);  // 003062D7 mov edi, [esi+0x04]
    Push(c, 0x0u);  // 003062DA push 0x00
    Push(c, 0x43400000u);  // 003062DC push 0x43400000
    Push(c, 0x0u);  // 003062E1 push 0x00
    Push(c, 0x0u);  // 003062E3 push 0x00
    Push(c, 0x0u);  // 003062E5 push 0x00
    Push(c, 0x0u);  // 003062E7 push 0x00
    CallAt(c, 0x002095C0, 0x003062EE);  // 003062E9 call 0x002095C0
    ua = c.eax;
    c.edi = Pop(c);  // 003062F0 pop edi
    if (ua != 0) {  // 003062F1 jz 0x003062FE
        W32(c.esi + 0x7E0u, c.eax);  // 003062F3 mov [esi+0x7E0], eax
        c.eax = uint32_t(R16(c.eax));  // 003062F9 movzx eax, word ptr [eax]
        c.esi = Pop(c);  // 003062FC pop esi
        return Ret(c);  // 003062FD ret
    }
    W32(c.esi + 0x7E0u, 0x0u);  // 003062FE mov dword ptr [esi+0x7E0], 0x00
loc_00306308:
    c.eax = 0u;  // 00306308 xor eax, eax
    c.esi = Pop(c);  // 0030630A pop esi
    return Ret(c);  // 0030630B ret
}

// Actor_NodeSeesEnemyNode (00306310): an entity handle: eax 1 when the actor's and its enemy's nearest nodes are the same or see each other (PathNode_CanSee), 0 otherwise
void Actor_NodeSeesEnemyNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00306310 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00306314 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00306316 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 00306320 push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_00306346;  // 00306321 jnl 0x00306346
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00306323 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030632A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00306346;  // 0030632F jnz 0x00306346
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00306331 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00306346;  // 0030633A jz 0x00306346
    c.ebx = R32(c.eax + 0x240u);  // 0030633C mov ebx, [eax+0x240]
    if (c.ebx != 0) goto loc_0030634A;  // 00306344 jnz 0x0030634A
loc_00306346:
    c.eax = 0u;  // 00306346 xor eax, eax
    c.ebx = Pop(c);  // 00306348 pop ebx
    return Ret(c);  // 00306349 ret
loc_0030634A:
    Push(c, c.edi);  // 0030634A push edi
    c.edi = R32(c.ebx + 0x4u);  // 0030634B mov edi, [ebx+0x04]
    c.eax = R32(c.edi + 0x3Cu);  // 0030634E mov eax, [edi+0x3C]
    if (c.eax == 0) {  // 00306353 jnz 0x0030635A
        c.edi = Pop(c);  // 00306355 pop edi
        c.eax = 0u;  // 00306356 xor eax, eax
        c.ebx = Pop(c);  // 00306358 pop ebx
        return Ret(c);  // 00306359 ret
    }
    Push(c, c.esi);  // 0030635A push esi
    Push(c, 0x0u);  // 0030635B push 0x00
    Push(c, 0x43400000u);  // 0030635D push 0x43400000
    Push(c, 0x1u);  // 00306362 push 0x01
    Push(c, 0x0u);  // 00306364 push 0x00
    Push(c, 0x0u);  // 00306366 push 0x00
    Push(c, 0x0u);  // 00306368 push 0x00
    CallAt(c, 0x002095C0, 0x0030636F);  // 0030636A call 0x002095C0
    Push(c, 0x0u);  // 0030636F push 0x00
    Push(c, 0x43400000u);  // 00306371 push 0x43400000
    Push(c, 0x1u);  // 00306376 push 0x01
    Push(c, 0x0u);  // 00306378 push 0x00
    c.esi = c.eax;  // 0030637A mov esi, eax
    c.eax = R32(c.ebx + 0x4u);  // 0030637C mov eax, [ebx+0x04]
    c.edi = R32(c.eax + 0x3Cu);  // 0030637F mov edi, [eax+0x3C]
    Push(c, 0x0u);  // 00306382 push 0x00
    Push(c, 0x0u);  // 00306384 push 0x00
    CallAt(c, 0x002095C0, 0x0030638B);  // 00306386 call 0x002095C0
    if (c.esi == 0) goto loc_003063B1;  // 0030638D jz 0x003063B1
    if (c.eax == 0) goto loc_003063B1;  // 00306391 jz 0x003063B1
    if (c.esi != c.eax) {  // 00306395 jz 0x003063A8
        Push(c, c.eax);  // 00306397 push eax
        c.eax = R32(0x95F4F4u);  // 00306398 mov eax, [0x0095F4F4]
        c.ecx = c.esi;  // 0030639D mov ecx, esi
        CallAt(c, 0x002B0D10, 0x003063A4);  // 0030639F call 0x002B0D10
        if ((c.eax & 0xFF) == 0) goto loc_003063B1;  // 003063A6 jz 0x003063B1
    }
    c.esi = Pop(c);  // 003063A8 pop esi
    c.edi = Pop(c);  // 003063A9 pop edi
    c.eax = 0x1u;  // 003063AA mov eax, 0x01
    c.ebx = Pop(c);  // 003063AF pop ebx
    return Ret(c);  // 003063B0 ret
loc_003063B1:
    c.esi = Pop(c);  // 003063B1 pop esi
    c.edi = Pop(c);  // 003063B2 pop edi
    c.eax = 0u;  // 003063B3 xor eax, eax
    c.ebx = Pop(c);  // 003063B5 pop ebx
    return Ret(c);  // 003063B6 ret
}

// Actor_FindNodeNear (00306D50): an entity handle and two values: a path node found for the actor (0x209700); eax its number, 0 for none
void Actor_FindNodeNear(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00306D50 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00306D54 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00306D56 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00306DAA;  // 00306D60 jnl 0x00306DAA
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00306D62 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00306D69 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00306DAA;  // 00306D6E jnz 0x00306DAA
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00306D70 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00306DAA;  // 00306D79 jz 0x00306DAA
    c.eax = R32(c.eax + 0x240u);  // 00306D7B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_00306DAA;  // 00306D83 jz 0x00306DAA
    c.ecx = R32(c.esp + 0xCu);  // 00306D85 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 00306D89 mov edx, [esp+0x08]
    c.eax = R32(c.eax + 0x4u);  // 00306D8D mov eax, [eax+0x04]
    Push(c, c.ebx);  // 00306D90 push ebx
    Push(c, c.ecx);  // 00306D91 push ecx
    Push(c, c.edx);  // 00306D92 push edx
    Push(c, 0x0u);  // 00306D93 push 0x00
    Push(c, 0x0u);  // 00306D95 push 0x00
    Push(c, c.eax);  // 00306D97 push eax
    c.ebx = 0u;  // 00306D98 xor ebx, ebx
    c.edx = 0u;  // 00306D9A xor edx, edx
    CallAt(c, 0x00209700, 0x00306DA1);  // 00306D9C call 0x00209700
    ua = c.eax;
    c.ebx = Pop(c);  // 00306DA3 pop ebx
    if (ua == 0) goto loc_00306DAA;  // 00306DA4 jz 0x00306DAA
    c.eax = uint32_t(R16(c.eax));  // 00306DA6 movzx eax, word ptr [eax]
    return Ret(c);  // 00306DA9 ret
loc_00306DAA:
    c.eax = 0u;  // 00306DAA xor eax, eax
    return Ret(c);  // 00306DAC ret
}

// Actor_TraceFromMuzzle (00306DB0): an entity handle, an offset and a value: the actor's muzzle (Actor_GetMuzzleInfo) plus the offset traced (0x20a140, 0x95f704 the actor's entity meanwhile); eax its result, 0 without a muzzle
void Actor_TraceFromMuzzle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00306DB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00306DB4 mov eax, ecx
    c.esp = c.esp - 0x18u;  // 00306DB6 sub esp, 0x18
    c.eax = c.eax & 0xFFFu;  // 00306DB9 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 00306DC3 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00306E13;  // 00306DC4 jnl 0x00306E13
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00306DC6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00306DCD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00306E13;  // 00306DD2 jnz 0x00306E13
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00306DD4 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00306E13;  // 00306DDD jz 0x00306E13
    c.edi = R32(c.eax + 0x240u);  // 00306DDF mov edi, [eax+0x240]
    if (c.edi == 0) goto loc_00306E13;  // 00306DE7 jz 0x00306E13
    LoadSS(c, 0, R32(0x922EB8u));  // 00306DE9 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x0u);  // 00306DF1 push 0x00
    c.eax = c.esp + 0x8u;  // 00306DF3 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00306DF7 push eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00306DF8 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00306DFE movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00306E04 movss [esp+0x14], xmm0
    CallAt(c, 0x00206080, 0x00306E0F);  // 00306E0A call 0x00206080
    if (c.eax != 0) goto loc_00306E1A;  // 00306E11 jnz 0x00306E1A
loc_00306E13:
    c.eax = 0u;  // 00306E13 xor eax, eax
    c.edi = Pop(c);  // 00306E15 pop edi
    c.esp = c.esp + 0x18u;  // 00306E16 add esp, 0x18
    return Ret(c);  // 00306E19 ret
loc_00306E1A:
    c.eax = R32(c.esp + 0x28u);  // 00306E1A mov eax, [esp+0x28]
    LoadSS(c, 0, R32(c.eax));  // 00306E1E movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x4u);  // 00306E22 addss xmm0, [esp+0x04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00306E28 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00306E2E movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x8u);  // 00306E33 addss xmm0, [esp+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 00306E39 mov ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00306E3D movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00306E43 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0xCu);  // 00306E48 addss xmm0, [esp+0x0C]
    c.edx = R32(c.esp + 0x14u);  // 00306E4E mov edx, [esp+0x14]
    W32(c.esp + 0x4u, c.ecx);  // 00306E52 mov [esp+0x04], ecx
    c.ecx = R32(c.edi);  // 00306E56 mov ecx, [edi]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00306E58 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 00306E5E mov eax, [esp+0x18]
    W32(c.esp + 0xCu, c.eax);  // 00306E62 mov [esp+0x0C], eax
    W32(0x95F704u, c.ecx);  // 00306E66 mov [0x0095F704], ecx
    c.ecx = R32(c.esp + 0x24u);  // 00306E6C mov ecx, [esp+0x24]
    Push(c, c.edi);  // 00306E70 push edi
    c.eax = c.esp + 0x8u;  // 00306E71 lea eax, [esp+0x08]
    W32(c.esp + 0xCu, c.edx);  // 00306E75 mov [esp+0x0C], edx
    CallAt(c, 0x0020A140, 0x00306E7E);  // 00306E79 call 0x0020A140
    W32(0x95F704u, 0x0u);  // 00306E7E mov dword ptr [0x0095F704], 0x00
    c.edi = Pop(c);  // 00306E88 pop edi
    c.esp = c.esp + 0x18u;  // 00306E89 add esp, 0x18
    return Ret(c);  // 00306E8C ret
}

// Actor_SetAnimPairWeights (00306E90): an entity handle, two anims, a weight and a time: when the actor's anim timers (+0x198, +0x19c, +0x1a0) allow, the first anim's goal weight set and the second's cleared (AnimTree_SetGoalWeight), then 0x20d430 (jumped to)
void Actor_SetAnimPairWeights(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00306E90 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00306E94 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00306E96 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00306EF9;  // 00306EA0 jnl 0x00306EF9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00306EA2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00306EA9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00306EF9;  // 00306EAE jnz 0x00306EF9
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00306EB0 mov eax, [eax*8+0x97A968]
    Push(c, c.ebx);  // 00306EB7 push ebx
    c.ebx = 0u;  // 00306EB8 xor ebx, ebx
    if (c.eax == c.ebx) goto loc_00306EF8;  // 00306EBC jz 0x00306EF8
    Push(c, c.esi);  // 00306EBE push esi
    c.esi = R32(c.eax + 0x240u);  // 00306EBF mov esi, [eax+0x240]
    if (c.esi == c.ebx) goto loc_00306EF7;  // 00306EC7 jz 0x00306EF7
    c.ecx = R32(c.esi + 0x19Cu);  // 00306EC9 mov ecx, [esi+0x19C]
    if (c.ecx == c.ebx) goto loc_00306EF7;  // 00306ED1 jz 0x00306EF7
    if (R32(c.esi + 0x198u) != c.ebx) goto loc_00306EF7;  // 00306ED9 jnz 0x00306EF7
    c.eax = R32(c.esi + 0x1A0u);  // 00306EDB mov eax, [esi+0x1A0]
    if (c.eax == c.ebx) goto loc_00306F0A;  // 00306EE3 jz 0x00306F0A
    if (int32_t(c.eax) >= int32_t(c.ebx)) goto loc_00306EFA;  // 00306EE5 jnl 0x00306EFA
    c.ecx = c.ecx - c.eax;  // 00306EE7 sub ecx, eax
    if (int32_t(c.ecx) >= int32_t(R32(0x98540Cu))) goto loc_00306F0A;  // 00306EEF jnl 0x00306F0A
    W32(c.esi + 0x19Cu, c.ebx);  // 00306EF1 mov [esi+0x19C], ebx
loc_00306EF7:
    c.esi = Pop(c);  // 00306EF7 pop esi
loc_00306EF8:
    c.ebx = Pop(c);  // 00306EF8 pop ebx
loc_00306EF9:
    return Ret(c);  // 00306EF9 ret
loc_00306EFA:
    c.eax = c.eax + c.ecx;  // 00306EFA add eax, ecx
    if (int32_t(c.eax) >= int32_t(R32(0x98540Cu))) goto loc_00306F0A;  // 00306F02 jnl 0x00306F0A
    W32(c.esi + 0x1A0u, c.ebx);  // 00306F04 mov [esi+0x1A0], ebx
loc_00306F0A:
    Push(c, c.ebp);  // 00306F0A push ebp
    Push(c, c.edi);  // 00306F0B push edi
    CallAt(c, 0x00204060, 0x00306F11);  // 00306F0C call 0x00204060
    c.ebp = R32(c.esp + 0x24u);  // 00306F11 mov ebp, [esp+0x24]
    Push(c, c.ebx);  // 00306F15 push ebx
    Push(c, c.ebx);  // 00306F16 push ebx
    Push(c, c.ebx);  // 00306F17 push ebx
    c.ebx = R32(c.esp + 0x34u);  // 00306F18 mov ebx, [esp+0x34]
    c.edi = c.eax;  // 00306F1C mov edi, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00306F1E mov eax, [esp+0x2C]
    Push(c, c.ebx);  // 00306F22 push ebx
    Push(c, c.ebp);  // 00306F23 push ebp
    Push(c, c.eax);  // 00306F24 push eax
    c.eax = uint32_t(R16(c.esp + 0x30u));  // 00306F25 movzx eax, word ptr [esp+0x30]
    Push(c, c.edi);  // 00306F2A push edi
    CallAt(c, 0x002CF090, 0x00306F30);  // 00306F2B call 0x002CF090
    c.ecx = R32(c.esp + 0x3Cu);  // 00306F30 mov ecx, [esp+0x3C]
    c.eax = uint32_t(R16(c.esp + 0x38u));  // 00306F34 movzx eax, word ptr [esp+0x38]
    Push(c, 0x0u);  // 00306F39 push 0x00
    Push(c, 0x0u);  // 00306F3B push 0x00
    Push(c, 0x0u);  // 00306F3D push 0x00
    Push(c, c.ebx);  // 00306F3F push ebx
    Push(c, c.ebp);  // 00306F40 push ebp
    Push(c, c.ecx);  // 00306F41 push ecx
    Push(c, c.edi);  // 00306F42 push edi
    CallAt(c, 0x002CF090, 0x00306F48);  // 00306F43 call 0x002CF090
    c.esp = c.esp + 0x38u;  // 00306F48 add esp, 0x38
    c.edi = Pop(c);  // 00306F4B pop edi
    c.ebp = Pop(c);  // 00306F4C pop ebp
    c.ecx = c.esi;  // 00306F4D mov ecx, esi
    c.esi = Pop(c);  // 00306F4F pop esi
    c.eax = 0u;  // 00306F50 xor eax, eax
    c.ebx = Pop(c);  // 00306F52 pop ebx
    return Jump(c, 0x0020D430);  // 00306F53 jmp 0x0020D430
}

// Actor_TraceFromMuzzleNoOffset (003072D0): an entity handle and a value: Actor_TraceFromMuzzle with a zero offset
void Actor_TraceFromMuzzleNoOffset(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 003072D0 sub esp, 0x0C
    c.ecx = R32(c.esp + 0x14u);  // 003072D3 mov ecx, [esp+0x14]
    c.xmm[0] = X86Xmm{};  // 003072D7 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x10u);  // 003072DA mov edx, [esp+0x10]
    c.eax = c.esp;  // 003072DE lea eax, [esp]
    Push(c, c.eax);  // 003072E1 push eax
    Push(c, c.ecx);  // 003072E2 push ecx
    Push(c, c.edx);  // 003072E3 push edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 003072E4 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003072EA movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 003072F0 movss [esp+0x14], xmm0
    CallAt(c, 0x00306DB0, 0x003072FB);  // 003072F6 call 0x00306DB0
    c.esp = c.esp + 0x18u;  // 003072FB add esp, 0x18
    return Ret(c);  // 003072FE ret
}

// Actor_ThrowGrenadeAt (00307350): an entity handle, a target point and a fuse time: a throw found by 0x20fb40, 0x20fc20 (twice) or 0x20f860 from the actor's facing frame, then the grenade fired (G_FireGrenade 0x25e6e0)
void Actor_ThrowGrenadeAt(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00307350 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307354 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307356 and eax, 0xFFF
    c.esp = c.esp - 0x18u;  // 0030735B sub esp, 0x18
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00307454;  // 00307363 jnl 0x00307454
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307369 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307370 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307454;  // 00307375 jnz 0x00307454
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0030737B mov eax, [eax*8+0x97A968]
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 00307384 mov [esp+0x1C], eax
    if (ua == 0) goto loc_00307454;  // 00307388 jz 0x00307454
    Push(c, c.ebp);  // 0030738E push ebp
    c.ebp = R32(c.eax + 0x240u);  // 0030738F mov ebp, [eax+0x240]
    if (c.ebp == 0) goto loc_00307453;  // 00307397 jz 0x00307453
    c.xmm[0] = X86Xmm{};  // 0030739D xorps xmm0, xmm0
    Push(c, c.ebx);  // 003073A0 push ebx
    Push(c, c.esi);  // 003073A1 push esi
    c.esi = R32(c.esp + 0x2Cu);  // 003073A2 mov esi, [esp+0x2C]
    Push(c, c.edi);  // 003073A6 push edi
    c.edi = R32(c.esp + 0x34u);  // 003073A7 mov edi, [esp+0x34]
    c.eax = c.esp + 0x10u;  // 003073AB lea eax, [esp+0x10]
    Push(c, c.eax);  // 003073AF push eax
    Push(c, c.esi);  // 003073B0 push esi
    c.ebx = c.esp + 0x24u;  // 003073B1 lea ebx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 003073B5 movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 003073BB movss [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 003073C1 movss [esp+0x24], xmm0
    CallAt(c, 0x001FF110, 0x003073CC);  // 003073C7 call 0x001FF110
    c.ebx = c.esi;  // 003073CC mov ebx, esi
    Push(c, c.ebp);  // 003073CE push ebp
    c.ecx = c.esp + 0x20u;  // 003073CF lea ecx, [esp+0x20]
    c.edx = c.esp + 0x14u;  // 003073D3 lea edx, [esp+0x14]
    c.eax = c.ebx;  // 003073D7 mov eax, ebx
    CallAt(c, 0x0020FB40, 0x003073DE);  // 003073D9 call 0x0020FB40
    if (c.eax != 0) goto loc_00307426;  // 003073E0 jnz 0x00307426
    Push(c, c.ebp);  // 003073E2 push ebp
    c.edx = c.esp + 0x20u;  // 003073E3 lea edx, [esp+0x20]
    c.esi = 0u;  // 003073E7 xor esi, esi
    c.ecx = c.esp + 0x14u;  // 003073E9 lea ecx, [esp+0x14]
    c.eax = c.ebx;  // 003073ED mov eax, ebx
    CallAt(c, 0x0020FC20, 0x003073F4);  // 003073EF call 0x0020FC20
    if (c.eax != 0) goto loc_00307426;  // 003073F6 jnz 0x00307426
    Push(c, c.ebp);  // 003073F8 push ebp
    c.edx = c.esp + 0x20u;  // 003073F9 lea edx, [esp+0x20]
    c.esi = 0x1u;  // 003073FD mov esi, 0x01
    c.ecx = c.esp + 0x14u;  // 00307402 lea ecx, [esp+0x14]
    c.eax = c.ebx;  // 00307406 mov eax, ebx
    CallAt(c, 0x0020FC20, 0x0030740D);  // 00307408 call 0x0020FC20
    if (c.eax != 0) goto loc_00307426;  // 0030740F jnz 0x00307426
    c.ecx = c.esp + 0x1Cu;  // 00307411 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00307415 push ecx
    Push(c, c.ebp);  // 00307416 push ebp
    c.edi = c.esp + 0x18u;  // 00307417 lea edi, [esp+0x18]
    c.esi = c.ebx;  // 0030741B mov esi, ebx
    CallAt(c, 0x0020F860, 0x00307422);  // 0030741D call 0x0020F860
    if (c.eax == 0) goto loc_00307450;  // 00307424 jz 0x00307450
loc_00307426:
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00307426 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 0030742C mulss xmm0, [0x0083EB9C]
    c.eax = R32(c.ebp + 0x131Cu);  // 00307434 mov eax, [ebp+0x131C]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0030743A cvttss2si edx, xmm0
    Push(c, c.edx);  // 0030743E push edx
    c.edx = R32(c.esp + 0x30u);  // 0030743F mov edx, [esp+0x30]
    Push(c, c.ebx);  // 00307443 push ebx
    c.ecx = c.esp + 0x24u;  // 00307444 lea ecx, [esp+0x24]
    CallAt(c, 0x0025E6E0, 0x0030744D);  // 00307448 call 0x0025E6E0
    c.esp = c.esp + 0x8u;  // 0030744D add esp, 0x08
loc_00307450:
    c.edi = Pop(c);  // 00307450 pop edi
    c.esi = Pop(c);  // 00307451 pop esi
    c.ebx = Pop(c);  // 00307452 pop ebx
loc_00307453:
    c.ebp = Pop(c);  // 00307453 pop ebp
loc_00307454:
    c.esp = c.esp + 0x18u;  // 00307454 add esp, 0x18
    return Ret(c);  // 00307457 ret
}

// Actor_ThrowGrenadeAtDefault (00307CA0): an entity handle and a target point: Actor_ThrowGrenadeAt with a 5 second fuse
void Actor_ThrowGrenadeAtDefault(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00307CA0 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 00307CA4 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00307CA8 mov edx, [esp+0x04]
    Push(c, 0x40A00000u);  // 00307CAC push 0x40A00000
    Push(c, c.eax);  // 00307CB1 push eax
    Push(c, c.ecx);  // 00307CB2 push ecx
    Push(c, c.edx);  // 00307CB3 push edx
    CallAt(c, 0x00307350, 0x00307CB9);  // 00307CB4 call 0x00307350
    c.esp = c.esp + 0x10u;  // 00307CB9 add esp, 0x10
    return Ret(c);  // 00307CBC ret
}

// Actor_GetVisibilityOf (00307ED0): two entity handles and a time: st0 the actor's visibility of the other (Actor_UpdateVisibilityIfStale for a sentient, 0x210d10 otherwise), 0 for bad handles
void Actor_GetVisibilityOf(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00307ED0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307ED4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307ED6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00307EE0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00307F06;  // 00307EE1 jnl 0x00307F06
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307EE3 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307EEA shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307F06;  // 00307EEF jnz 0x00307F06
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00307EF1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00307F06;  // 00307EFA jz 0x00307F06
    c.esi = R32(c.eax + 0x240u);  // 00307EFC mov esi, [eax+0x240]
    if (c.esi != 0) goto loc_00307F0E;  // 00307F04 jnz 0x00307F0E
loc_00307F06:
    x87_push(c, double(F(0x83EAFCu)));  // 00307F06 fld [0x0083EAFC]
    c.esi = Pop(c);  // 00307F0C pop esi
    return Ret(c);  // 00307F0D ret
loc_00307F0E:
    c.ecx = R32(c.esp + 0xCu);  // 00307F0E mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 00307F12 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307F14 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 00307F1E push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_00307F3A;  // 00307F1F jnl 0x00307F3A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307F21 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307F28 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307F3A;  // 00307F2D jnz 0x00307F3A
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 00307F2F mov ebx, [eax*8+0x97A968]
    if (c.ebx != 0) goto loc_00307F43;  // 00307F38 jnz 0x00307F43
loc_00307F3A:
    x87_push(c, double(F(0x83EAFCu)));  // 00307F3A fld [0x0083EAFC]
    c.ebx = Pop(c);  // 00307F40 pop ebx
    c.esi = Pop(c);  // 00307F41 pop esi
    return Ret(c);  // 00307F42 ret
loc_00307F43:
    c.eax = R32(c.ebx + 0x244u);  // 00307F43 mov eax, [ebx+0x244]
    if (c.eax != 0) {  // 00307F4B jz 0x00307F72
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 00307F4D movss xmm0, dword ptr [esp+0x14]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 00307F53 mulss xmm0, [0x0083EB9C]
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00307F5B cvttss2si ecx, xmm0
        Push(c, c.ecx);  // 00307F5F push ecx
        CallAt(c, 0x00212190, 0x00307F65);  // 00307F60 call 0x00212190
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00307F65 movss [esp+0x0C], xmm0
        x87_push(c, double(F(c.esp + 0xCu)));  // 00307F6B fld [esp+0x0C]
        c.ebx = Pop(c);  // 00307F6F pop ebx
        c.esi = Pop(c);  // 00307F70 pop esi
        return Ret(c);  // 00307F71 ret
    }
    c.edx = R32(c.esi + 0x82Cu);  // 00307F72 mov edx, [esi+0x82C]
    c.eax = R32(c.esi + 0x828u);  // 00307F78 mov eax, [esi+0x828]
    Push(c, c.edx);  // 00307F7E push edx
    Push(c, c.eax);  // 00307F7F push eax
    c.eax = c.esi;  // 00307F80 mov eax, esi
    CallAt(c, 0x00210D10, 0x00307F87);  // 00307F82 call 0x00210D10
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00307F87 movss [esp+0x0C], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 00307F8D fld [esp+0x0C]
    c.ebx = Pop(c);  // 00307F91 pop ebx
    c.esi = Pop(c);  // 00307F92 pop esi
    return Ret(c);  // 00307F93 ret
}

// Actor_GetEnemyVisibility (00308010): an entity handle: st0 the visibility of the actor's enemy (Actor_UpdateVisibilityIfStale with the age +0x830), 0 for none
void Actor_GetEnemyVisibility(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00308010 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308014 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308016 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00308020 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00308046;  // 00308021 jnl 0x00308046
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308023 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030802A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308046;  // 0030802F jnz 0x00308046
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308031 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308046;  // 0030803A jz 0x00308046
    c.esi = R32(c.eax + 0x240u);  // 0030803C mov esi, [eax+0x240]
    if (c.esi != 0) goto loc_0030804E;  // 00308044 jnz 0x0030804E
loc_00308046:
    x87_push(c, double(F(0x83EAFCu)));  // 00308046 fld [0x0083EAFC]
    c.esi = Pop(c);  // 0030804C pop esi
    return Ret(c);  // 0030804D ret
loc_0030804E:
    c.eax = R32(c.esi + 0x4u);  // 0030804E mov eax, [esi+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 00308051 mov eax, [eax+0x3C]
    if (c.eax == 0) goto loc_00308046;  // 00308056 jz 0x00308046
    c.ecx = R32(c.esi + 0x830u);  // 00308058 mov ecx, [esi+0x830]
    Push(c, c.ecx);  // 0030805E push ecx
    CallAt(c, 0x00212190, 0x00308064);  // 0030805F call 0x00212190
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00308064 movss [esp+0x08], xmm0
    x87_push(c, double(F(c.esp + 0x8u)));  // 0030806A fld [esp+0x08]
    c.esi = Pop(c);  // 0030806E pop esi
    return Ret(c);  // 0030806F ret
}

// Actor_GetEnemyVisibilityAge (00308070): an entity handle and a time: the same with the time in ms as the age
void Actor_GetEnemyVisibilityAge(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00308070 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308074 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308076 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00308080 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_003080A6;  // 00308081 jnl 0x003080A6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308083 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030808A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003080A6;  // 0030808F jnz 0x003080A6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308091 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_003080A6;  // 0030809A jz 0x003080A6
    c.esi = R32(c.eax + 0x240u);  // 0030809C mov esi, [eax+0x240]
    if (c.esi != 0) goto loc_003080AE;  // 003080A4 jnz 0x003080AE
loc_003080A6:
    x87_push(c, double(F(0x83EAFCu)));  // 003080A6 fld [0x0083EAFC]
    c.esi = Pop(c);  // 003080AC pop esi
    return Ret(c);  // 003080AD ret
loc_003080AE:
    c.eax = R32(c.esi + 0x4u);  // 003080AE mov eax, [esi+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 003080B1 mov eax, [eax+0x3C]
    if (c.eax == 0) goto loc_003080A6;  // 003080B6 jz 0x003080A6
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 003080B8 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB9Cu);  // 003080BE mulss xmm0, [0x0083EB9C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 003080C6 cvttss2si ecx, xmm0
    Push(c, c.ecx);  // 003080CA push ecx
    CallAt(c, 0x00212190, 0x003080D0);  // 003080CB call 0x00212190
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 003080D0 movss [esp+0x08], xmm0
    x87_push(c, double(F(c.esp + 0x8u)));  // 003080D6 fld [esp+0x08]
    c.esi = Pop(c);  // 003080DA pop esi
    return Ret(c);  // 003080DB ret
}

// Actor_GetVisibilityOfDefault (003080E0): two entity handles: Actor_GetVisibilityOf with the actor's age (+0x830 times 0.001)
void Actor_GetVisibilityOfDefault(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003080E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003080E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003080E6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308119;  // 003080F0 jnl 0x00308119
    Push(c, c.esi);  // 003080F2 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 003080F3 mov esi, [eax*8+0x97A96C]
    c.edx = c.ecx;  // 003080FA mov edx, ecx
    c.edx = c.edx >> 12u;  // 003080FC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 00308101 pop esi
    if (ua != ub) goto loc_00308119;  // 00308102 jnz 0x00308119
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308104 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308119;  // 0030810D jz 0x00308119
    c.eax = R32(c.eax + 0x240u);  // 0030810F mov eax, [eax+0x240]
    if (c.eax != 0) goto loc_00308120;  // 00308117 jnz 0x00308120
loc_00308119:
    x87_push(c, double(F(0x83EAFCu)));  // 00308119 fld [0x0083EAFC]
    return Ret(c);  // 0030811F ret
loc_00308120:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x830u)));  // 00308120 cvtsi2ss xmm0, [eax+0x830]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB4Cu);  // 00308128 mulss xmm0, [0x0083EB4C]
    c.eax = R32(c.esp + 0x8u);  // 00308130 mov eax, [esp+0x08]
    Push(c, c.ecx);  // 00308134 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00308135 movss [esp], xmm0
    Push(c, c.eax);  // 0030813A push eax
    Push(c, c.ecx);  // 0030813B push ecx
    CallAt(c, 0x00307ED0, 0x00308141);  // 0030813C call 0x00307ED0
    c.esp = c.esp + 0xCu;  // 00308141 add esp, 0x0C
    return Ret(c);  // 00308144 ret
}

// Actor_RestartThink (00308F20): an entity handle: the actor's +0x278 from +0x280 (4 when 0), +0x284 set, moved (0x21dc80 by the frame time) and updated (0x21be30), its model's anims blended (AnimTree_BlendWeightsForModel)
void Actor_RestartThink(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00308F20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00308F24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00308F26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00308FA7;  // 00308F30 jnl 0x00308FA7
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00308F32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00308F39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00308FA7;  // 00308F3E jnz 0x00308FA7
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00308F40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00308FA7;  // 00308F49 jz 0x00308FA7
    Push(c, c.esi);  // 00308F4B push esi
    c.esi = R32(c.eax + 0x240u);  // 00308F4C mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_00308FA6;  // 00308F54 jz 0x00308FA6
    c.eax = R32(c.esi + 0x280u);  // 00308F56 mov eax, [esi+0x280]
    if (c.eax != 0) {  // 00308F5E jz 0x00308F68
        W32(c.esi + 0x278u, c.eax);  // 00308F60 mov [esi+0x278], eax
        goto loc_00308F72;  // 00308F66 jmp 0x00308F72
    }
    W32(c.esi + 0x278u, 0x4u);  // 00308F68 mov dword ptr [esi+0x278], 0x04
loc_00308F72:
    Push(c, c.edi);  // 00308F72 push edi
    c.edi = R32(c.esi);  // 00308F73 mov edi, [esi]
    W8(c.esi + 0x284u, uint8_t(0x1u));  // 00308F75 mov byte ptr [esi+0x284], 0x01
    c.eax = R32(0x8DDA9Cu);  // 00308F7C mov eax, [0x008DDA9C]
    Push(c, c.eax);  // 00308F81 push eax
    Push(c, c.esi);  // 00308F82 push esi
    CallAt(c, 0x0021DC80, 0x00308F88);  // 00308F83 call 0x0021DC80
    Push(c, c.esi);  // 00308F88 push esi
    CallAt(c, 0x0021BE30, 0x00308F8E);  // 00308F89 call 0x0021BE30
    c.edi = R32(c.edi + 0x22Cu);  // 00308F8E mov edi, [edi+0x22C]
    if (c.edi != 0) {  // 00308F96 jz 0x00308FA5
        LoadSS(c, 0, R32(0x8DDAA0u));  // 00308F98 movss xmm0, dword ptr [0x008DDAA0]
        CallAt(c, 0x002CF530, 0x00308FA5);  // 00308FA0 call 0x002CF530
    }
    c.edi = Pop(c);  // 00308FA5 pop edi
loc_00308FA6:
    c.esi = Pop(c);  // 00308FA6 pop esi
loc_00308FA7:
    return Ret(c);  // 00308FA7 ret
}
}  // namespace
DECOMP_FUNC(00305470) { decomp::Actor_CheckMoveTo(ctx); }
DECOMP_FUNC(003062A0) { decomp::Actor_GetNearestNode(ctx); }
DECOMP_FUNC(00306310) { decomp::Actor_NodeSeesEnemyNode(ctx); }
DECOMP_FUNC(00306D50) { decomp::Actor_FindNodeNear(ctx); }
DECOMP_FUNC(00306DB0) { decomp::Actor_TraceFromMuzzle(ctx); }
DECOMP_FUNC(00306E90) { decomp::Actor_SetAnimPairWeights(ctx); }
DECOMP_FUNC(003072D0) { decomp::Actor_TraceFromMuzzleNoOffset(ctx); }
DECOMP_FUNC(00307350) { decomp::Actor_ThrowGrenadeAt(ctx); }
DECOMP_FUNC(00307CA0) { decomp::Actor_ThrowGrenadeAtDefault(ctx); }
DECOMP_FUNC(00307ED0) { decomp::Actor_GetVisibilityOf(ctx); }
DECOMP_FUNC(00308010) { decomp::Actor_GetEnemyVisibility(ctx); }
DECOMP_FUNC(00308070) { decomp::Actor_GetEnemyVisibilityAge(ctx); }
DECOMP_FUNC(003080E0) { decomp::Actor_GetVisibilityOfDefault(ctx); }
DECOMP_FUNC(00308F20) { decomp::Actor_RestartThink(ctx); }

// ---- from a1_r27.cpp ----
// Agent 1, round 27: small functions from 0x2F4550 to 0x302210: the game interface entries the tables at
// [0x95F49C] and 0x8D20EC..0x8D2170 point at (setters of globals, script field accessors, empty and constant entries),
// checkpoint values, HUD message and meter calls, script waits and threads, objectives, turrets, teams, hints,
// weapon slots and ammo, actor angles, and the load command.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
//
namespace decomp {
namespace {
using namespace regs;
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
}  // namespace

// Actor_BlendAnglePair (002F8540): sets an actor's +0x208/+0x20c pair over a time in seconds, with blend rates (+0x220, +0x224) from what was left of the old blend, clamped 0..180
void Actor_BlendAnglePair(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F8540 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8544 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8546 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F86AD;  // 002F8550 jnl 0x002F86AD
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8556 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F855D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F86AD;  // 002F8562 jnz 0x002F86AD
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8568 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F86AD;  // 002F8571 jz 0x002F86AD
    c.ecx = R32(c.eax + 0x240u);  // 002F8577 mov ecx, [eax+0x240]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 002F857D movss xmm1, dword ptr [esp+0x08]
    fa = c.xmm[1].f[0]; fb = F(c.ecx + 0x208u);
    LoadSS(c, 2, R32(c.esp + 0xCu));  // 002F858A movss xmm2, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 002F8590 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002F8594 jp 0x002F85A7
        SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], F(c.ecx + 0x20Cu)));  // 002F859D lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002F86AD;  // 002F85A1 jnp 0x002F86AD
    }
    c.edx = R32(c.ecx + 0x21Cu);  // 002F85A7 mov edx, [ecx+0x21C]
    Push(c, c.esi);  // 002F85AD push esi
    c.esi = R32(0x98540Cu);  // 002F85AE mov esi, [0x0098540C]
    c.eax = c.edx;  // 002F85B4 mov eax, edx
    ua = c.eax; ub = c.esi;
    c.eax = c.eax - c.esi;  // 002F85B6 sub eax, esi
    c.esi = Pop(c);  // 002F85B8 pop esi
    if (int32_t(ua - ub) < 0) {  // 002F85B9 jns 0x002F85BD
        c.eax = 0u;  // 002F85BB xor eax, eax
    }
    LoadSS(c, 0, R32(c.ecx + 0x208u));  // 002F85BD movss xmm0, dword ptr [ecx+0x208]
    c.xmm[5] = X86Xmm{};  // 002F85C5 xorps xmm5, xmm5
    c.xmm[3].f[0] = float(int32_t(c.eax));  // 002F85C8 cvtsi2ss xmm3, eax
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.ecx + 0x220u);  // 002F85CC mulss xmm3, [ecx+0x220]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002F85D4 subss xmm0, xmm3
    fa = c.xmm[5].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 3, R32(0x83EB60u));  // 002F85DB movss xmm3, dword ptr [0x0083EB60]
    if (fa > fb) {  // 002F85E3 jbe 0x002F85EA
        c.xmm[0] = c.xmm[5];  // 002F85E5 movaps xmm0, xmm5
        goto loc_002F85F2;  // 002F85E8 jmp 0x002F85F2
    }
    if (!(c.xmm[0].f[0] > c.xmm[3].f[0])) goto loc_002F85F2;  // 002F85ED jbe 0x002F85F2
    c.xmm[0] = c.xmm[3];  // 002F85EF movaps xmm0, xmm3
loc_002F85F2:
    W32(c.ecx + 0x208u, c.xmm[1].u[0]);  // 002F85F2 movss [ecx+0x208], xmm1
    ua = c.edx; ub = R32(0x98540Cu);
    c.edx = c.edx - R32(0x98540Cu);  // 002F85FA sub edx, [0x0098540C]
    c.xmm[4] = c.xmm[1];  // 002F8600 movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002F8603 subss xmm4, xmm0
    if (int32_t(ua - ub) < 0) {  // 002F8607 jns 0x002F860B
        c.edx = 0u;  // 002F8609 xor edx, edx
    }
    LoadSS(c, 1, R32(c.ecx + 0x20Cu));  // 002F860B movss xmm1, dword ptr [ecx+0x20C]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002F8613 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ecx + 0x224u);  // 002F8617 mulss xmm0, [ecx+0x224]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002F861F subss xmm1, xmm0
    if (c.xmm[5].f[0] > c.xmm[1].f[0]) {  // 002F8626 jbe 0x002F862D
        c.xmm[1] = c.xmm[5];  // 002F8628 movaps xmm1, xmm5
        goto loc_002F8635;  // 002F862B jmp 0x002F8635
    }
    if (!(c.xmm[1].f[0] > c.xmm[3].f[0])) goto loc_002F8635;  // 002F8630 jbe 0x002F8635
    c.xmm[1] = c.xmm[3];  // 002F8632 movaps xmm1, xmm3
loc_002F8635:
    LoadSS(c, 3, R32(c.esp + 0x10u));  // 002F8635 movss xmm3, dword ptr [esp+0x10]
    W32(c.ecx + 0x20Cu, c.xmm[2].u[0]);  // 002F863B movss [ecx+0x20C], xmm2
    c.edx = R32(0x98540Cu);  // 002F8643 mov edx, [0x0098540C]
    c.xmm[0] = c.xmm[3];  // 002F8649 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EC74u);  // 002F864C mulss xmm0, [0x0083EC74]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F8654 cvttss2si eax, xmm0
    c.edx = c.edx - c.eax;  // 002F8658 sub edx, eax
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[5].f[0]));  // 002F865D lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.ecx + 0x21Cu, c.edx);  // 002F8661 mov [ecx+0x21C], edx
    if (!EvenParity(ua & ub)) {  // 002F8667 jp 0x002F8682
        LoadSS(c, 0, R32(0x83ECE4u));  // 002F8669 movss xmm0, dword ptr [0x0083ECE4]
        W32(c.ecx + 0x220u, c.xmm[0].u[0]);  // 002F8671 movss [ecx+0x220], xmm0
        W32(c.ecx + 0x224u, c.xmm[0].u[0]);  // 002F8679 movss [ecx+0x224], xmm0
        return Ret(c);  // 002F8681 ret
    }
    LoadSS(c, 0, R32(0x83EB4Cu));  // 002F8682 movss xmm0, dword ptr [0x0083EB4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 002F868A divss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 002F868E movaps xmm3, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002F8691 subss xmm2, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[4].f[0];  // 002F8695 mulss xmm3, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002F8699 mulss xmm2, xmm0
    W32(c.ecx + 0x220u, c.xmm[3].u[0]);  // 002F869D movss [ecx+0x220], xmm3
    W32(c.ecx + 0x224u, c.xmm[2].u[0]);  // 002F86A5 movss [ecx+0x224], xmm2
loc_002F86AD:
    return Ret(c);  // 002F86AD ret
}

// Actor_SetOriginAndAngles (002F87F0): sets an actor's position and angles and their deltas from the old position
void Actor_SetOriginAndAngles(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F87F0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F87F4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F87F6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F899E;  // 002F8800 jnl 0x002F899E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8806 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F880D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F899E;  // 002F8812 jnz 0x002F899E
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8818 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F899E;  // 002F8821 jz 0x002F899E
    c.eax = R32(c.eax + 0x240u);  // 002F8827 mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F899E;  // 002F882F jz 0x002F899E
    c.ecx = R32(c.eax);  // 002F8835 mov ecx, [eax]
    c.edx = R32(c.esp + 0xCu);  // 002F8837 mov edx, [esp+0x0C]
    LoadSS(c, 2, R32(0x83EBD8u));  // 002F883B movss xmm2, dword ptr [0x0083EBD8]
    Push(c, c.esi);  // 002F8843 push esi
    c.esi = R32(c.edx);  // 002F8844 mov esi, [edx]
    W32(c.ecx + 0x150u, c.esi);  // 002F8846 mov [ecx+0x150], esi
    c.esi = R32(c.edx + 0x4u);  // 002F884C mov esi, [edx+0x04]
    W32(c.ecx + 0x154u, c.esi);  // 002F884F mov [ecx+0x154], esi
    c.edx = R32(c.edx + 0x8u);  // 002F8855 mov edx, [edx+0x08]
    W32(c.ecx + 0x158u, c.edx);  // 002F8858 mov [ecx+0x158], edx
    LoadSS(c, 1, R32(c.ecx + 0x150u));  // 002F885E movss xmm1, dword ptr [ecx+0x150]
    LoadSS(c, 0, R32(c.ecx + 0x154u));  // 002F8866 movss xmm0, dword ptr [ecx+0x154]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 002F886E mulss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];  // 002F8872 mulss xmm1, xmm2
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002F8876 cvttss2si edx, xmm1
    LoadSS(c, 1, R32(0x83EBD4u));  // 002F887A movss xmm1, dword ptr [0x0083EBD4]
    c.edx = c.edx & 0xFFFFu;  // 002F8882 and edx, 0xFFFF
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 002F8888 cvtsi2ss xmm3, edx
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002F888C cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 002F8890 and edx, 0xFFFF
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 002F8896 mulss xmm3, xmm1
    W32(c.eax + 0x130u, c.xmm[3].u[0]);  // 002F889A movss [eax+0x130], xmm3
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002F88A2 cvtsi2ss xmm0, edx
    c.edx = R32(c.esp + 0xCu);  // 002F88A6 mov edx, [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002F88AA mulss xmm0, xmm1
    W32(c.eax + 0x134u, c.xmm[0].u[0]);  // 002F88AE movss [eax+0x134], xmm0
    W32(c.eax + 0x138u, c.xmm[0].u[0]);  // 002F88B6 movss [eax+0x138], xmm0
    LoadSS(c, 0, R32(c.edx));  // 002F88BE movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x140u);  // 002F88C2 subss xmm0, [ecx+0x140]
    W32(c.eax + 0x2A0u, c.xmm[0].u[0]);  // 002F88CA movss [eax+0x2A0], xmm0
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 002F88D2 movss xmm0, dword ptr [edx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x144u);  // 002F88D7 subss xmm0, [ecx+0x144]
    W32(c.eax + 0x2A4u, c.xmm[0].u[0]);  // 002F88DF movss [eax+0x2A4], xmm0
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 002F88E7 movss xmm0, dword ptr [edx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x148u);  // 002F88EC subss xmm0, [ecx+0x148]
    W32(c.eax + 0x2A8u, c.xmm[0].u[0]);  // 002F88F4 movss [eax+0x2A8], xmm0
    c.xmm[1].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 002F88FC cvtsi2ss xmm1, [0x008DDA9C]
    LoadSS(c, 0, R32(0x83EB9Cu));  // 002F8904 movss xmm0, dword ptr [0x0083EB9C]
    c.xmm[2] = c.xmm[0];  // 002F890C movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 002F890F divss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x2A0u);  // 002F8913 mulss xmm2, [eax+0x2A0]
    W32(c.eax + 0x2A0u, c.xmm[2].u[0]);  // 002F891B movss [eax+0x2A0], xmm2
    c.xmm[1].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 002F8923 cvtsi2ss xmm1, [0x008DDA9C]
    c.xmm[2] = c.xmm[0];  // 002F892B movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 002F892E divss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.eax + 0x2A4u);  // 002F8932 mulss xmm2, [eax+0x2A4]
    W32(c.eax + 0x2A4u, c.xmm[2].u[0]);  // 002F893A movss [eax+0x2A4], xmm2
    c.xmm[1].f[0] = float(int32_t(R32(0x8DDA9Cu)));  // 002F8942 cvtsi2ss xmm1, [0x008DDA9C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002F894A divss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.eax + 0x2A8u);  // 002F894E mulss xmm0, [eax+0x2A8]
    W32(c.eax + 0x2A8u, c.xmm[0].u[0]);  // 002F8956 movss [eax+0x2A8], xmm0
    c.xmm[0] = X86Xmm{};  // 002F895E xorps xmm0, xmm0
    W32(c.eax + 0x2CCu, c.xmm[0].u[0]);  // 002F8961 movss [eax+0x2CC], xmm0
    W32(c.eax + 0x2C8u, c.xmm[0].u[0]);  // 002F8969 movss [eax+0x2C8], xmm0
    W32(c.eax + 0x2C4u, c.xmm[0].u[0]);  // 002F8971 movss [eax+0x2C4], xmm0
    c.esi = R32(c.edx);  // 002F8979 mov esi, [edx]
    W32(c.ecx + 0x140u, c.esi);  // 002F897B mov [ecx+0x140], esi
    c.esi = R32(c.edx + 0x4u);  // 002F8981 mov esi, [edx+0x04]
    W32(c.ecx + 0x144u, c.esi);  // 002F8984 mov [ecx+0x144], esi
    c.edx = R32(c.edx + 0x8u);  // 002F898A mov edx, [edx+0x08]
    W32(c.ecx + 0x148u, c.edx);  // 002F898D mov [ecx+0x148], edx
    W32(c.eax + 0x2B0u, 0x0u);  // 002F8993 mov dword ptr [eax+0x2B0], 0x00
    c.esi = Pop(c);  // 002F899D pop esi
loc_002F899E:
    return Ret(c);  // 002F899E ret
}

// Actor_HasPendingWeaponChange (002F8BC0): true when one of an actor's four weapon slots is set and its +0x14 is clear
void Actor_HasPendingWeaponChange(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8BC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8BC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8BC6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8C15;  // 002F8BD0 jnl 0x002F8C15
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8BD2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8BD9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8C15;  // 002F8BDE jnz 0x002F8C15
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8BE0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8C15;  // 002F8BE9 jz 0x002F8C15
    c.eax = R32(c.eax + 0x240u);  // 002F8BEB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F8C15;  // 002F8BF3 jz 0x002F8C15
    c.ecx = 0u;  // 002F8BF5 xor ecx, ecx
    c.eax = c.eax + 0x12BCu;  // 002F8BF7 add eax, 0x12BC
    c.esp = c.esp;  // 002F8BFC lea esp, [esp]
loc_002F8C00:
    c.edx = R32(c.eax - 0x14u);  // 002F8C00 mov edx, [eax-0x14]
    if (c.edx != 0) {  // 002F8C05 jz 0x002F8C0C
        if (R32(c.eax) == 0x0u) goto loc_002F8C18;  // 002F8C0A jz 0x002F8C18
    }
    c.ecx = c.ecx + 1u;  // 002F8C0C inc ecx
    c.eax = c.eax + 0x18u;  // 002F8C0D add eax, 0x18
    if (int32_t(c.ecx) < int32_t(0x4u)) goto loc_002F8C00;  // 002F8C13 jl 0x002F8C00
loc_002F8C15:
    c.eax = 0u;  // 002F8C15 xor eax, eax
    return Ret(c);  // 002F8C17 ret
loc_002F8C18:
    c.eax = 0x1u;  // 002F8C18 mov eax, 0x01
    return Ret(c);  // 002F8C1D ret
}
}  // namespace
DECOMP_FUNC(002F8540) { decomp::Actor_BlendAnglePair(ctx); }
DECOMP_FUNC(002F87F0) { decomp::Actor_SetOriginAndAngles(ctx); }
DECOMP_FUNC(002F8BC0) { decomp::Actor_HasPendingWeaponChange(ctx); }

// ---- from a3_r12.cpp ----
// Run-on parts and small renderer, client game, stream, effects command, network and server functions (batch r12),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r12.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// Actor_RecordSentientPosition_IndexDivide (00200055): a run-on part of Actor_RecordSentientPosition (0x200050): the
// sentient's offset (ecx - eax) multiplied by 0x2AAAAAAB to divide it by the record size, on into the next part (in:
// ECX, EAX)
void Actor_RecordSentientPosition_IndexDivide(X86Context& c) {
    c.edx = c.ecx;
    c.edx = c.edx - c.eax;
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    return Jump(c, 0x00200060);
}

// Actor_RecordSentientPosition_IndexSign (00200065): a run-on part of Actor_RecordSentientPosition: the sign bit of
// the quotient (eax >> 31), on into the next part (in: EAX)
void Actor_RecordSentientPosition_IndexSign(X86Context& c) {
    c.eax = c.eax >> 31u;
    return Jump(c, 0x00200068);
}

// Actor_RecordSentientPosition_StampTime (00200068): a run-on part of Actor_RecordSentientPosition: the sentient
// index finished and the level time (0x98540C) stamped in its record (+0x868 of the actor esi, 0x50 bytes each) (in:
// EAX, EDX, ESI)
void Actor_RecordSentientPosition_StampTime(X86Context& c) {
    c.eax = c.eax + c.edx;
    c.edx = R32(0x98540Cu);
    c.eax = c.eax + c.eax * 4;
    c.eax = c.eax << 4u;
    W32(c.eax + c.esi * 1 + 0x868u, c.edx);
    return Jump(c, 0x0020007D);
}

// Actor_RecordSentientPosition_CopyOrigin (0020007D): a run-on part of Actor_RecordSentientPosition: the sentient
// entity's origin (+0x140..+0x148) read and its x and y stored in the record (+0x20, +0x24 of the entry at
// esi+0x850) (in: ECX, EAX, ESI)
void Actor_RecordSentientPosition_CopyOrigin(X86Context& c) {
    c.edx = R32(c.ecx);
    LoadSS(c, 0, R32(c.edx + 0x140u));
    LoadSS(c, 1, R32(c.edx + 0x144u));
    LoadSS(c, 2, R32(c.edx + 0x148u));
    c.eax = c.eax + c.esi * 1 + 0x850u;
    W32(c.eax + 0x20u, c.xmm[0].u[0]);
    W32(c.eax + 0x24u, c.xmm[1].u[0]);
    return Jump(c, 0x002000A8);
}

// Actor_RecordSentientPosition_CopyState (002000A8): a run-on part of Actor_RecordSentientPosition: the origin's z
// (+0x28), the sentient's team byte (+0x5A to +0x34) and short (+0x58 to +0x30) stored, and the actor's own x
// (+0x40) (in: EAX, XMM2, ECX, ESI)
void Actor_RecordSentientPosition_CopyState(X86Context& c) {
    W32(c.eax + 0x28u, c.xmm[2].u[0]);
    c.edx = uint32_t(R8(c.ecx + 0x5Au));
    W32(c.eax + 0x34u, c.edx);
    SetLow16(c.ecx, uint32_t(R16(c.ecx + 0x58u)));
    W16(c.eax + 0x30u, uint16_t((c.ecx & 0xFFFF)));
    c.edx = R32(c.esi);
    c.ecx = R32(c.edx + 0x140u);
    W32(c.eax + 0x40u, c.ecx);
    return Jump(c, 0x002000C7);
}

// Actor_RecordSentientPosition_CopyOwnY (002000C7): a run-on part of Actor_RecordSentientPosition: the actor's own y
// (+0x144) stored at +0x44 (in: ESI, EAX)
void Actor_RecordSentientPosition_CopyOwnY(X86Context& c) {
    c.edx = R32(c.esi);
    c.ecx = R32(c.edx + 0x144u);
    W32(c.eax + 0x44u, c.ecx);
    return Jump(c, 0x002000D2);
}

// Actor_RecordSentientPosition_ReadOwnZ (002000D2): a run-on part of Actor_RecordSentientPosition: the actor's own z
// (+0x148) read into ecx (in: ESI)
void Actor_RecordSentientPosition_ReadOwnZ(X86Context& c) {
    c.edx = R32(c.esi);
    c.ecx = R32(c.edx + 0x148u);
    return Jump(c, 0x002000DA);
}

// Actor_RecordSentientPosition_StoreOwnZ (002000DA): the last run-on part of Actor_RecordSentientPosition: the
// actor's own z stored at +0x48, and the return (in: EAX, ECX)
void Actor_RecordSentientPosition_StoreOwnZ(X86Context& c) {
    W32(c.eax + 0x48u, c.ecx);
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00200055) { decomp::Actor_RecordSentientPosition_IndexDivide(ctx); }
DECOMP_FUNC(00200065) { decomp::Actor_RecordSentientPosition_IndexSign(ctx); }
DECOMP_FUNC(00200068) { decomp::Actor_RecordSentientPosition_StampTime(ctx); }
DECOMP_FUNC(0020007D) { decomp::Actor_RecordSentientPosition_CopyOrigin(ctx); }
DECOMP_FUNC(002000A8) { decomp::Actor_RecordSentientPosition_CopyState(ctx); }
DECOMP_FUNC(002000C7) { decomp::Actor_RecordSentientPosition_CopyOwnY(ctx); }
DECOMP_FUNC(002000D2) { decomp::Actor_RecordSentientPosition_ReadOwnZ(ctx); }
DECOMP_FUNC(002000DA) { decomp::Actor_RecordSentientPosition_StoreOwnZ(ctx); }

// ---- from a3_r13.cpp ----
// AI path and sight, spawn, vehicle, math, file and console functions (batch r13),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r13.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a3_r13(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r13(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Actor_TurnTowardAnglesClamped (002057B0): the actor's (esi) desired yaw and pitch turned toward the target angles
// (+0x140, or +0x12C when that is clear), each difference wrapped to [-180, 180] (fmod) and clamped to 0.8 of the
// turn limit argument, then set through 0x2053B0 (in: ESI)
void Actor_TurnTowardAnglesClamped(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.ecx = R32(c.esi + 0x140u);
    c.eax = c.esi + 0x140u;
    c.esp = c.esp - 0x10u;
    ua = c.ecx;
    Push(c, c.edi);
    c.edi = c.eax;
    if (ua == 0) {
        c.edi = c.esi + 0x12Cu;
    }
    c.ecx = R32(c.edi + 0x4u);
    c.eax = R32(c.esi + 0x100u);
    W32(c.esp + 0x4u, c.ecx);
    x87_push(c, double(F(c.esp + 0x4u)));
    W32(c.esp + 0x8u, c.eax);
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }
    CallAt(c, 0x0033ACDA, 0x002057F0);
    FstpF(c, c.esp + 0x8u);
    x87_push(c, double(F(c.esp + 0x8u)));
    FstpF(c, c.esp + 0x4u);
    x87_push(c, double(F(0x83EB60u)));
    LoadSS(c, 0, R32(c.esp + 0x4u));
    x87_push(c, double(F(c.esp + 0x4u)));
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    if (da > db) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);
    }
    LoadSS(c, 1, R32(0x83EBD0u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);
    }
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x18u)));
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(0x83EBC0u);
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp + 0xCu, c.xmm[1].u[0]);
    W32(c.esp + 0x4u, c.xmm[2].u[0]);
    if (fa > fb) {
        c.xmm[0] = c.xmm[2];
        goto loc_00205866;
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F0C4u);
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00205866;
    c.xmm[0] = c.xmm[1];
loc_00205866:
    c.eax = R32(c.edi + 0x8u);
    c.edx = R32(c.esi + 0x104u);
    LoadSS(c, 1, R32(c.esi + 0x100u));
    W32(c.esp + 0x18u, c.eax);
    x87_push(c, double(F(c.esp + 0x18u)));
    W32(c.esp + 0x8u, c.edx);
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }
    W32(c.esp + 0x10u, c.xmm[1].u[0]);
    CallAt(c, 0x0033ACDA, 0x0020589C);
    FstpF(c, c.esp + 0x18u);
    x87_push(c, double(F(c.esp + 0x18u)));
    c.edi = Pop(c);
    FstpF(c, c.esp + 0x14u);
    x87_push(c, double(F(0x83EB60u)));
    LoadSS(c, 0, R32(c.esp + 0x14u));
    x87_push(c, double(F(c.esp + 0x14u)));
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    if (da > db) {
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);
    }
    LoadSS(c, 1, R32(0x83EBD0u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EBCCu);
    }
    LoadSS(c, 1, R32(c.esp));
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    if (fa <= fb) {
        LoadSS(c, 1, R32(c.esp + 0x8u));
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83F0C4u);
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00205905;
    }
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
loc_00205905:
    x87_push(c, double(F(c.esp + 0x14u)));
    LoadSS(c, 0, R32(c.esp + 0xCu));
    { uint32_t ea = (uint32_t)(c.esi + 0x104u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
    FstpF(c, c.esp + 0x14u);
    c.ecx = R32(c.esp + 0x14u);
    c.esp = c.esp + 0x10u;
    W32(c.esp + 0x4u, c.ecx);
    c.eax = c.esi;
    return Jump(c, 0x002053B0);
}

// Actor_SightTraceToPoint (0020A140): a sight trace from one point (ecx) to another (eax), mask 0x200C061, ignoring
// the actor's entity: none past the sight range (0x985FD0, squared); clear when the fraction is 1 or the hit is the
// target (in: EAX, ECX)
void Actor_SightTraceToPoint(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x84u;
    LoadSS(c, 2, R32(c.eax + 0x8u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x8u);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x4u);
    LoadSS(c, 0, R32(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    Push(c, c.ebx);
    c.xmm[1] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    Push(c, c.esi);
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    fa = c.xmm[3].f[0]; fb = F(0x985FD0u);
    Push(c, c.edi);
    if (fa > fb) goto loc_0020A2C8;
    c.esi = R32(0x82E294u);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    LoadSS(c, 0, R32(c.ecx));
    c.ebx = R32(0x82E298u);
    c.edi = R32(0x82E29Cu);
    Push(c, 0x0u);
    Push(c, 0x0u);
    c.edx = 0u;
    Push(c, 0x0u);
    W32(c.esp + 0x24u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    W32(c.esp + 0x8Cu, c.edx);
    W32(c.esp + 0x90u, c.edx);
    c.edx = R32(0x82E290u);
    Push(c, 0x0u);
    W32(c.esp + 0x24u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x8u));
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    Push(c, 0x0u);
    W32(c.esp + 0x34u, c.edx);
    W32(c.esp + 0x38u, c.esi);
    W32(c.esp + 0x44u, c.edx);
    W32(c.esp + 0x48u, c.esi);
    c.esi = R32(c.ebp + 0x8u);
    c.edx = R32(c.esi);
    c.edx = R32(c.edx + 0x224u);
    Push(c, 0x200C061u);
    W32(c.esp + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.eax + 0x4u));
    Push(c, c.edx);
    { uint32_t ea = (uint32_t)(c.esp + 0x5Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    LoadSS(c, 0, R32(c.eax));
    c.eax = c.esp + 0x5Cu;
    Push(c, c.eax);
    c.ecx = c.esp + 0x40u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x54u;
    W32(c.esp + 0x40u, c.xmm[0].u[0]);
    W32(c.esp + 0x38u, c.xmm[1].u[0]);
    W32(c.esp + 0x34u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    Push(c, c.edx);
    c.eax = c.esp + 0x78u;
    W32(c.esp + 0x50u, c.ebx);
    W32(c.esp + 0x60u, c.ebx);
    Push(c, c.eax);
    c.ebx = c.esp + 0x3Cu;
    W32(c.esp + 0x58u, c.edi);
    W32(c.esp + 0x68u, c.edi);
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x002E9AF0, 0x0020A275);
    LoadSS(c, 0, R32(c.esp + 0x9Cu));
    c.esp = c.esp + 0x2Cu;
    SetHigh8(c.eax, LahfOf_a3_r13(c.xmm[0].f[0], F(0x83EB20u)));
    if (EvenParity_a3_r13(((c.eax >> 8) & 0xFF) & 0x44u)) {
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x8Du)));
        if ((c.eax & 0xFF) != 0) goto loc_0020A2C8;
        c.eax = c.esp + 0x80u;
        CallAt(c, 0x00013860, 0x0020A2A5);
        c.eax = R32(c.eax + 0x244u);
        if (c.eax == 0) goto loc_0020A2C8;
        c.ecx = R32(c.esi + 0x4u);
        c.edx = R32(c.eax + 0x4u);
        if (c.edx == R32(c.ecx + 0x4u)) goto loc_0020A2C8;
    }
    c.eax = 0x1u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x4);
loc_0020A2C8:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// Actor_PathTracePassed (0020A5D0): a path trace from ecx to edx (mask 0x280D003, 0x2E9840) for the actor (esi),
// counted at +0xFC: none when the distance is past the limit (xmm4, when not 0) or past the sight range; 1.0 in xmm0
// when it passed, else 0 (in: XMM4, ECX, EDX, ESI)
void Actor_PathTracePassed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x48u;
    c.xmm[0] = X86Xmm{};
    SetHigh8(c.eax, LahfOf_a3_r13(c.xmm[4].f[0], c.xmm[0].f[0]));
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.ebx);
    Push(c, c.edi);
    if (EvenParity_a3_r13(ua & ub)) {
        LoadSS(c, 3, R32(c.ecx + 0x4u));
        c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.edx + 0x4u);
        LoadSS(c, 2, R32(c.ecx));
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edx);
        LoadSS(c, 1, R32(c.ecx + 0x8u));
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edx + 0x8u);
        c.xmm[5] = c.xmm[3];
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[3].f[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[1].f[0];
        c.xmm[3] = c.xmm[2];
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[5].f[0];
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];
        if (c.xmm[1].f[0] > c.xmm[4].f[0]) goto loc_0020A724;
        if (c.xmm[1].f[0] > F(0x985FD0u)) goto loc_0020A724;
    }
    W32(c.esi + 0xFCu, R32(c.esi + 0xFCu) + 1u);
    c.eax = R32(0x82E290u);
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    LoadSS(c, 0, R32(c.ecx));
    c.ebx = R32(0x82E298u);
    c.edi = R32(0x82E294u);
    W32(c.esp + 0x30u, c.eax);
    W32(c.esp + 0x20u, c.eax);
    c.eax = R32(0x82E298u);
    W32(c.esp + 0x18u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ecx + 0x4u));
    c.ecx = R32(c.ebp + 0x8u);
    W32(c.esp + 0x14u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.edx + 0x8u));
    Push(c, 0x0u);
    W32(c.esp + 0x2Cu, c.eax);
    c.eax = R32(c.esi);
    c.eax = R32(c.eax + 0x224u);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    Push(c, 0x280D003u);
    W32(c.esp + 0x20u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.edx + 0x4u));
    Push(c, c.ecx);
    { uint32_t ea = (uint32_t)(c.esp + 0x4Cu); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    LoadSS(c, 0, R32(c.edx));
    Push(c, c.eax);
    W32(c.esp + 0x48u, c.ebx);
    c.ebx = R32(0x82E29Cu);
    c.edx = c.esp + 0x30u;
    Push(c, c.edx);
    c.eax = c.esp + 0x20u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);
    W32(c.esp + 0x28u, c.xmm[1].u[0]);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    W32(c.esp + 0x48u, c.edi);
    W32(c.esp + 0x50u, c.ebx);
    W32(c.esp + 0x38u, c.edi);
    W32(c.esp + 0x40u, c.ebx);
    Push(c, c.eax);
    c.eax = c.esp + 0x58u;
    c.ebx = c.esp + 0x48u;
    c.edi = c.esp + 0x28u;
    W32(0x94CBA0u, 0x0u);
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x002E9840, 0x0020A70E);
    c.eax = R32(c.esp + 0x24u);
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp + 0x18u;
    if (c.eax != 0) goto loc_0020A724;
    LoadSS(c, 0, R32(0x83EB20u));
loc_0020A724:
    c.edi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x4);
}

// Path_TrimToVisiblePoint (0020C6D0): one step of Actor_TrimPathFromEye: the next path point (or the goal +0x3CC,
// raised 64) traced from the eye (0x20A5D0); visible: the path dropped up to it (0x1FED20) or cleared at the end
// (0x1FFDB0); returns 1 when the walk goes on (ret 0xC) (in: ECX, EAX)
void Path_TrimToVisiblePoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x14u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ecx;
    c.esi = c.eax;
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x380u)));
    if (int16_t((c.eax & 0xFFFF)) <= 0) {
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c, 0xC);
    }
    c.edx = R32(c.ebp + 0x4u);
    Push(c, c.ebx);
    c.ebx = R32(c.ebp);
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));
    c.ebx = c.ebx + c.edx;
    c.eax = c.eax - 1u;
    c.ecx = 0u;
    SetLow8(c.ecx, (c.ebx == c.eax) ? 1u : 0u);
    c.eax = c.ecx;
    ua = c.eax;
    W32(c.esp + 0x20u, c.eax);
    if (ua == 0) {
        c.edx = c.ebx;
        c.edx = uint32_t(int32_t(c.edx) * int32_t(0x1Cu));
        LoadSS(c, 0, R32(c.edx + c.edi * 1));
        c.eax = c.edx + c.edi * 1;
        W32(c.esp + 0x10u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.eax + 0x4u));
        W32(c.esp + 0x14u, c.xmm[0].u[0]);
        LoadSS(c, 0, R32(c.eax + 0x8u));
        goto loc_0020C75C;
    }
    LoadSS(c, 0, R32(c.edi + 0x3CCu));
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x3D0u));
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x3D4u));
loc_0020C75C:
    c.eax = R32(c.esp + 0x24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x830C1Cu);
    c.ecx = R32(c.esp + 0x28u);
    Push(c, c.eax);
    c.edx = c.esp + 0x14u;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);
    CallAt(c, 0x0020A5D0, 0x0020C77C);
    SetHigh8(c.eax, LahfOf_a3_r13(c.xmm[0].f[0], F(0x83EAFCu)));
    if (!EvenParity_a3_r13(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020C7C1;
    if (R32(c.ebp + 0x4u) != 0xFFFFFFFEu) goto loc_0020C7AC;
    c.eax = R32(c.esp + 0x20u);
    if (c.eax != 0) goto loc_0020C7AC;
    W32(c.ebp, c.ebx);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    W32(c.ebp + 0x4u, c.eax);
    c.ebp = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c, 0xC);
loc_0020C7AC:
    c.eax = c.ebx;
    c.esi = c.edi;
    CallAt(c, 0x001FED20, 0x0020C7B5);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c, 0xC);
loc_0020C7C1:
    c.ecx = R32(c.ebp + 0x4u);
    c.eax = 0x1u;
    if (c.ecx == c.eax) {
        c.eax = R32(c.ebp);
        c.esi = c.edi;
        CallAt(c, 0x001FED20, 0x0020C7D7);
        c.ebx = Pop(c);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c, 0xC);
    }
    if (c.ebx == 0) {
        c.edi = c.esi;
        CallAt(c, 0x001FFDB0, 0x0020C7EE);
        c.ebx = Pop(c);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        c.esp = c.esp + 0xCu;
        return Ret(c, 0xC);
    }
    ua = c.ebx; ub = c.eax;
    W32(c.ebp, c.ebx);
    if (ua == ub) {
        W32(c.ebp + 0x4u, 0xFFFFFFFFu);
    }
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c, 0xC);
}

// Actor_IsSafeFromGrenade (0020C9C0): 1 when the point (ecx) is out of the grenade's reach: farther from the actor's
// grenade (+0x1310, origin +0x2C0) than 1.2 times its radius (+0x364), or blocked from it by a trace (mask 0x11,
// both 36 units up); 0 without a grenade (in: EDX, ECX)
void Actor_IsSafeFromGrenade(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x44u;
    c.eax = R32(c.edx + 0x1310u);
    ua = c.eax;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    W32(c.esp + 0xCu, 0x0u);
    if (ua == 0) {
        c.eax = 0u;
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.ebp;
        c.ebp = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.edx + 0x1310u);
    LoadSS(c, 3, R32(c.ecx + 0x8u));
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0x2C8u);
    LoadSS(c, 2, R32(c.ecx + 0x4u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x2C4u);
    LoadSS(c, 1, R32(c.ecx));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x2C0u);
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x364u)));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x830F60u);
    c.xmm[4] = c.xmm[3];
    c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[3].f[0];
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[3].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[4].f[0] = c.xmm[4].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    if (c.xmm[4].f[0] > c.xmm[1].f[0]) {
        c.eax = 0x1u;
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.ebp;
        c.ebp = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.edx + 0x1310u);
    LoadSS(c, 2, R32(c.eax + 0x2C0u));
    LoadSS(c, 0, R32(c.eax + 0x2C8u));
    LoadSS(c, 4, R32(c.eax + 0x2C4u));
    c.eax = R32(0x82E290u);
    LoadSS(c, 3, R32(c.ecx));
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    LoadSS(c, 6, R32(c.ecx + 0x4u));
    c.ecx = R32(0x82E294u);
    LoadSS(c, 5, R32(0x83F01Cu));
    c.edi = R32(0x82E29Cu);
    c.esi = R32(0x82E298u);
    W32(c.esp + 0x30u, c.eax);
    W32(c.esp + 0x20u, c.eax);
    c.eax = 0u;
    Push(c, c.eax);
    W32(c.esp + 0x38u, c.ecx);
    W32(c.esp + 0x28u, c.ecx);
    c.ecx = R32(c.edx);
    c.ecx = R32(c.ecx + 0x224u);
    Push(c, 0x11u);
    Push(c, c.eax);
    W32(c.esp + 0x28u, c.xmm[3].u[0]);
    W32(c.esp + 0x20u, c.xmm[6].u[0]);
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);
    Push(c, c.ecx);
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[5].f[0];
    W32(c.esp + 0x28u, c.xmm[1].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }
    c.edx = c.esp + 0x30u;
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];
    Push(c, c.edx);
    c.eax = c.esp + 0x20u;
    W32(c.esp + 0x30u, c.xmm[2].u[0]);
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    W32(c.esp + 0x28u, c.xmm[4].u[0]);
    W32(c.esp + 0x24u, c.xmm[2].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    W32(c.esp + 0x50u, c.edi);
    W32(c.esp + 0x40u, c.edi);
    Push(c, c.eax);
    c.eax = c.esp + 0x58u;
    c.ebx = c.esp + 0x48u;
    c.edi = c.esp + 0x28u;
    W32(c.esp + 0x50u, c.esi);
    W32(c.esp + 0x40u, c.esi);
    { uint32_t ea = (uint32_t)(c.esp + 0x58u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x002E9840, 0x0020CB39);
    c.ecx = R32(c.esp + 0x24u);
    c.esp = c.esp + 0x18u;
    c.edi = Pop(c);
    c.eax = 0u;
    ua = c.ecx;
    c.esi = Pop(c);
    SetLow8(c.eax, (ua != 0) ? 1u : 0u);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

// Actor_CanSeePointFrom (0020EB50): the sight check behind Actor_CanSeePointIgnoringEnt and
// Actor_CanSeePointDefault: from a vehicle or turret the actor uses (+0x136C, its owner the actor's entity) through
// 0x25CCD0, else from the eye origin (+0x1B4, refreshed by Actor_RefreshEyeOrigin) through 0x20A2E0 (ret 0x10) (in:
// EAX)
void Actor_CanSeePointFrom(X86Context& c) {
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF0u;
    c.esp = c.esp - 0x34u;
    Push(c, c.ebx);
    c.ebx = R32(c.ebp + 0x8u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    c.edx = R32(c.edi + 0x136Cu);
    if (c.edx == 0) goto loc_0020EBE4;
    c.ecx = R32(c.edx + 0x1A0u);
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFFu;
    c.esi = 0u;
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0020EB94;
    c.ecx = c.ecx >> 12u;
    if (c.ecx != R32(c.eax * 8 + 0x97A96Cu)) goto loc_0020EB94;
    c.esi = R32(c.eax * 8 + 0x97A968u);
loc_0020EB94:
    if (c.esi != R32(c.edi)) goto loc_0020EBE4;
    LoadSS(c, 1, R32(c.ebx + 0x8u));
    LoadSS(c, 0, R32(c.ebx));
    c.eax = c.esp + 0x18u;
    Push(c, c.eax);
    c.ecx = c.esp + 0x24u;
    Push(c, c.ecx);
    W32(c.esp + 0x30u, c.xmm[1].u[0]);
    LoadSS(c, 1, R32(c.ebx + 0x4u));
    c.eax = c.esp + 0x38u;
    Push(c, c.eax);
    W32(c.esp + 0x38u, c.xmm[0].u[0]);
    W32(c.esp + 0x30u, c.xmm[1].u[0]);
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); c.xmm[0] = kernel::G<X86Xmm>(ea); }
    Push(c, c.edx);
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }
    CallAt(c, 0x0025CCD0, 0x0020EBDD);
    c.esp = c.esp + 0x10u;
    if (c.eax != 0) goto loc_0020EC13;
loc_0020EBE4:
    CallAt(c, 0x002061B0, 0x0020EBE9);
    LoadSS(c, 0, R32(c.edi + 0x1B4u));
    W32(c.esp + 0x20u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x1B8u));
    W32(c.esp + 0x24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edi + 0x1BCu));
    W32(c.esp + 0x28u, c.xmm[0].u[0]);
loc_0020EC13:
    c.edx = R32(c.ebp + 0x14u);
    c.eax = R32(c.ebp + 0x10u);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    c.ecx = R32(c.ebp + 0xCu);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.edx = c.esp + 0x28u;
    Push(c, c.edx);
    c.eax = c.ebx;
    c.ecx = c.edi;
    W32(c.esp + 0x2Cu, 0x0u);
    CallAt(c, 0x0020A2E0, 0x0020EC3A);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c, 0x10);
}

// Actor_GrenadeThrowVelocity (0020FC20): the launch velocity (edx) to throw a grenade from eax to ecx at speed 600
// under g_gravity (0x94D450): high (esi set) or low arc, 0 when out of reach; then checked by 0x20CB50 (ret 4) (in:
// ECX, EAX, ESI, EDX)
void Actor_GrenadeThrowVelocity(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x8u;
    LoadSS(c, 4, R32(0x94D450u));
    LoadSS(c, 1, R32(c.ecx + 0x8u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x8u);
    LoadSS(c, 3, R32(c.ecx + 0x4u));
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.eax + 0x4u);
    LoadSS(c, 0, R32(0x830F64u));
    LoadSS(c, 2, R32(c.ecx));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax);
    c.xmm[5] = c.xmm[4];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];
    c.xmm[5] = c.xmm[1];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];
    c.xmm[6] = c.xmm[3];
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];
    c.xmm[6] = c.xmm[2];
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];
    c.xmm[4] = X86Xmm{};
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];
    fa = c.xmm[4].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp, c.xmm[0].u[0]);
    if (fa > fb) {
        c.eax = 0u;
        c.esp = c.esp + 0x8u;
        return Ret(c, 0x4);
    }
    ua = c.esi;
    x87_push(c, double(F(c.esp)));
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    if (ua != 0) {
        { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
        goto loc_0020FCB5;
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }
loc_0020FCB5:
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
    LoadSS(c, 0, R32(0x83EB20u));
    Push(c, c.ecx);
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }
    c.ecx = R32(c.esp + 0x10u);
    Push(c, c.edx);
    Push(c, c.ecx);
    { uint32_t ea = (uint32_t)(0x94D450u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }
    FstpF(c, c.esp + 0x10u);
    LoadSS(c, 4, R32(c.esp + 0x10u));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];
    c.xmm[5] = c.xmm[0];
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];
    W32(c.edx, c.xmm[5].u[0]);
    W32(c.edx + 0x4u, c.xmm[2].u[0]);
    LoadSS(c, 1, R32(0x94D450u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.edx + 0x8u, c.xmm[0].u[0]);
    CallAt(c, 0x0020CB50, 0x0020FD19);
    c.esp = c.esp + 0x8u;
    return Ret(c, 0x4);
}

// Actor_GrenadeAimWithScatter (00211B00): the grenade target: the enemy's eye point pulled down toward its origin
// (0.75), the throw velocity from the eye (0x20FE20), and a random scatter (the title's rand, 0x8D5A70) scaled by
// the distance and the actor's accuracy (+0xD4, 1.2 minus it) (in: EAX, EBX, EDI)
void Actor_GrenadeAimWithScatter(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x14u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x4u);
    c.ecx = c.ebx;
    CallAt(c, 0x002066E0, 0x00211B10);
    c.eax = R32(c.esi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    c.ecx = R32(c.eax);
    c.edx = R32(c.ecx + 0x140u);
    W32(c.edi, c.edx);
    c.ecx = R32(c.eax);
    c.edx = R32(c.ecx + 0x144u);
    W32(c.edi + 0x4u, c.edx);
    c.eax = R32(c.eax);
    c.ecx = R32(c.eax + 0x148u);
    W32(c.edi + 0x8u, c.ecx);
    c.edx = R32(c.esi + 0x4u);
    c.eax = R32(c.edx + 0x3Cu);
    c.ecx = c.esp + 0xCu;
    CallAt(c, 0x002066E0, 0x00211B45);
    x87_push(c, double(F(c.edi)));
    LoadSS(c, 0, R32(c.esp + 0x14u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB58u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.edi + 0x8u);
    W32(c.edi + 0x8u, c.xmm[0].u[0]);
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x8u);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);
    FstpF(c, c.esp + 0xCu);
    x87_push(c, double(F(c.edi + 0x4u)));
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
    FstpF(c, c.esp + 0x10u);
    x87_push(c, double(F(c.esp + 0x14u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.esp + 0x10u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    x87_push(c, double(F(c.esp + 0xCu)));
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    CallAt(c, 0x0033ACF4, 0x00211BA0);
    FstpF(c, c.esp + 0x4u);
    x87_push(c, double(F(c.esp + 0x4u)));
    LoadSS(c, 2, R32(0x830F60u));
    c.edx = R32(c.esi + 0x4u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi + 0xD4u);
    c.eax = R32(c.esp + 0x28u);
    c.edx = R32(c.edx + 0x3Cu);
    FstpF(c, c.esp + 0x4u);
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x4u);
    c.ecx = c.esp + 0x8u;
    W32(c.esp + 0x4u, c.xmm[2].u[0]);
    CallAt(c, 0x0020FE20, 0x00211BDB);
    c.eax = R32(0x8D5A70u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));
    LoadSS(c, 2, R32(0x8DB498u));
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x4u);
    c.eax = c.eax + 0x269EC3u;
    c.ecx = c.eax;
    c.ecx = c.ecx >> 17u;
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ecx);
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    if (int32_t(ua) < 0) {
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
    }
    LoadSS(c, 3, R32(0x83EB20u));
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));
    FstpF(c, c.esp + 0x1Cu);
    LoadSS(c, 4, R32(0x83EBC8u));
    c.eax = c.eax + 0x269EC3u;
    c.xmm[1] = c.xmm[3];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x1Cu);
    W32(0x8D5A70u, c.eax);
    c.eax = c.eax >> 17u;
    ua = c.eax;
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[4].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[0].f[0];
    c.xmm[0] = c.xmm[1];
    W32(c.esp + 0x1Cu, c.eax);
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    if (int32_t(ua) < 0) {
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
    }
    c.xmm[1] = X86Xmm{};
    FstpF(c, c.esp + 0x1Cu);
    c.edx = R32(c.esp + 0x20u);
    c.eax = R32(c.esp + 0x24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    W32(c.edx, c.xmm[3].u[0]);
    W32(c.eax, c.xmm[2].u[0]);
    c.esi = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// Actor_PointVisibilityCached (00211FA0): the actor's (ecx) visibility of its enemy: the cached value (+0x838) while
// it is fresh (+0x83C plus the age edx past level.time) and its bounds (+0x828, +0x82C) cover the arguments; else
// 0x210D10 for an enemy sentient with an entity, or the sight check (0x20EB50) to its point (ret 8) (in: ECX, EDX)
void Actor_PointVisibilityCached(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x83Cu);
    ua = c.eax;
    c.xmm[0] = X86Xmm{};
    Push(c, c.ebx);
    if (ua == 0) goto loc_00211FEF;
    c.eax = c.eax + c.edx;
    if (int32_t(c.eax) < int32_t(R32(0x98540Cu))) goto loc_00211FEF;
    LoadSS(c, 1, R32(c.ecx + 0x838u));
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00211FEF;
    LoadSS(c, 1, R32(c.ecx + 0x828u));
    if (!(c.xmm[1].f[0] >= F(c.esp + 0x8u))) goto loc_00211FEF;
    LoadSS(c, 1, R32(c.ecx + 0x82Cu));
    if (!(c.xmm[1].f[0] >= F(c.esp + 0xCu))) goto loc_00211FEF;
    LoadSS(c, 0, R32(c.ecx + 0x838u));
    c.ebx = Pop(c);
    return Ret(c, 0x8);
loc_00211FEF:
    c.edx = R32(c.ecx + 0x4u);
    c.ebx = R32(c.edx + 0x8u);
    if (c.ebx != 0) {
        c.eax = R32(c.esp + 0xCu);
        c.edx = R32(c.esp + 0x8u);
        Push(c, c.eax);
        Push(c, c.edx);
        c.eax = c.ecx;
        CallAt(c, 0x00210D10, 0x0021200A);
        c.ebx = Pop(c);
        return Ret(c, 0x8);
    }
    LoadSS(c, 1, R32(c.edx + 0xCu));
    SetHigh8(c.eax, LahfOf_a3_r13(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_a3_r13(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212059;
    LoadSS(c, 1, R32(c.edx + 0x10u));
    SetHigh8(c.eax, LahfOf_a3_r13(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_a3_r13(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212059;
    LoadSS(c, 1, R32(c.edx + 0x14u));
    SetHigh8(c.eax, LahfOf_a3_r13(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_a3_r13(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212059;
    c.edx = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.eax = c.esp;
    W32(c.eax, 0x0u);
    c.eax = R32(c.esp + 0x10u);
    Push(c, c.eax);
    c.eax = R32(c.ecx + 0x4u);
    c.eax = c.eax + 0xCu;
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = c.ecx;
    CallAt(c, 0x0020EB50, 0x00212059);
loc_00212059:
    c.ebx = Pop(c);
    return Ret(c, 0x8);
}

// Path_LookaheadMoveDelta (00212670): the move for this frame along the lookahead direction (+0x39C): 0 for no time;
// the lookahead refreshed (0x212450), the speed scaled by the cube root of the turn dot (at least 1e-6, at least
// 0.6), the length kept within the lookahead distance (+0x3B0) (ret 0xC) (in: ESI, EDI)
void Path_LookaheadMoveDelta(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.xmm[0] = X86Xmm{};
    LoadSS(c, 1, R32(c.esp + 0x8u));
    SetHigh8(c.eax, LahfOf_a3_r13(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_a3_r13(((c.eax >> 8) & 0xFF) & 0x44u)) {
        c.eax = R32(c.esp + 0xCu);
        Push(c, 0x0u);
        Push(c, c.eax);
        c.eax = R32(c.esp + 0xCu);
        c.ecx = c.esi;
        CallAt(c, 0x00212450, 0x00212698);
        LoadSS(c, 0, R32(c.esi + 0x3A8u));
        LoadSS(c, 1, R32(c.esi + 0x3ACu));
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x3A0u);
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esi + 0x39Cu);
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
        LoadSS(c, 1, R32(0x83F02Cu));
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        W32(c.esp + 0xCu, c.xmm[0].u[0]);
        if (fa > fb) {
            W32(c.esp + 0xCu, c.xmm[1].u[0]);
        }
        x87_push(c, double(F(c.esp + 0xCu)));
        LoadSS(c, 0, R32(0x83EBA4u));
        { x87_push(c, 0.693147180559945309417); }
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
        { double v = ST(c, 1) * std::log2(ST(c, 0)); x87_pop(c); ST(c, 0) = v; }
        { uint32_t ea = (uint32_t)(0x83F248u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
        { x87_push(c, 1.44269504088896340736); }
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d * s)); x87_pop(c); }
        { double v = ST(c, 0); x87_push(c, v); }
        { ST(c, 0) = x87_round(c, ST(c, 0)); }
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d - s)); }
        { ST(c, 0) = std::exp2(ST(c, 0)) - 1.0; }
        { x87_push(c, 1.0); }
        { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
        { ST(c, 0) = std::ldexp(ST(c, 0), (int)std::trunc(ST(c, 1))); }
        { ST(c, 1) = ST(c, 0); x87_pop(c); }
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }
        x87_push(c, double(F(0x83EBA4u)));
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);
        { ST(c, 0) = ST(c, 0); x87_pop(c); }
        if (da <= db) {
            LoadSS(c, 0, R32(c.esp + 0xCu));
        }
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x8u);
        if (c.xmm[0].f[0] > F(c.esi + 0x3B0u)) {
            LoadSS(c, 0, R32(c.esi + 0x3B0u));
        }
        LoadSS(c, 1, R32(c.esi + 0x39Cu));
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        W32(c.edi, c.xmm[1].u[0]);
        LoadSS(c, 1, R32(c.esi + 0x3A0u));
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        W32(c.edi + 0x4u, c.xmm[1].u[0]);
        LoadSS(c, 1, R32(c.esi + 0x3A4u));
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
        W32(c.edi + 0x8u, c.xmm[1].u[0]);
        return Ret(c, 0xC);
    }
    W32(c.edi + 0x8u, c.xmm[0].u[0]);
    W32(c.edi + 0x4u, c.xmm[0].u[0]);
    W32(c.edi, c.xmm[0].u[0]);
    return Ret(c, 0xC);
}

// Path_SetLookaheadFromPoint (00212780): the lookahead direction (+0x39C) from the point (edi) to the lookahead
// point (+0x3CC), normalized in 2D with its length at +0x3B0 and the slope at +0x3A4, the lookahead index (+0x388)
// the last point, then refreshed (0x212450) (ret 4) (in: ESI, EDI)
void Path_SetLookaheadFromPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, c.ecx);
    LoadSS(c, 0, R32(c.esi + 0x3CCu));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);
    W32(c.esi + 0x39Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x3D0u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x4u);
    W32(c.esi + 0x3A0u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esi + 0x3D4u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);
    W32(c.esi + 0x3A4u, c.xmm[0].u[0]);
    LoadSS(c, 1, R32(c.esi + 0x39Cu));
    LoadSS(c, 0, R32(c.esi + 0x3A0u));
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    W32(c.esp, c.xmm[2].u[0]);
    x87_push(c, double(F(c.esp)));
    CallAt(c, 0x0033ACF4, 0x002127EE);
    FstpF(c, c.esp);
    x87_push(c, double(F(c.esp)));
    FstpF(c, c.esp);
    x87_push(c, double(F(0x83EAFCu)));
    LoadSS(c, 1, R32(c.esp));
    x87_push(c, double(F(c.esp)));
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    SetHigh8(c.eax, LahfOf_a3_r13(da, db));
    if (EvenParity_a3_r13(((c.eax >> 8) & 0xFF) & 0x44u)) {
        LoadSS(c, 0, R32(0x83EB20u));
        LoadSS(c, 2, R32(c.esi + 0x39Cu));
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
        W32(c.esi + 0x39Cu, c.xmm[2].u[0]);
        LoadSS(c, 2, R32(c.esi + 0x3A0u));
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];
        W32(c.esi + 0x3A0u, c.xmm[2].u[0]);
    }
    c.xmm[2] = X86Xmm{};
    SetHigh8(c.eax, LahfOf_a3_r13(c.xmm[1].f[0], c.xmm[2].f[0]));
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esi + 0x3B0u, c.xmm[1].u[0]);
    if (EvenParity_a3_r13(ua & ub)) {
        LoadSS(c, 0, R32(c.esi + 0x3A4u));
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
        goto loc_00212868;
    }
    c.xmm[0] = c.xmm[2];
loc_00212868:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x380u)));
    c.ecx = R32(c.esp + 0x8u);
    SetLow16(c.eax, (c.eax & 0xFFFF) - 1u);
    Push(c, c.ecx);
    W16(c.esi + 0x388u, uint16_t((c.eax & 0xFFFF)));
    Push(c, 0x0u);
    c.eax = c.edi;
    c.ecx = c.esi;
    W32(c.esi + 0x3A4u, c.xmm[0].u[0]);
    W32(c.esi + 0x3B8u, c.xmm[2].u[0]);
    CallAt(c, 0x00212450, 0x00212898);
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// Path_FindPathBetweenPoints (002192C0): a path between two points: the nodes near each (0x2EA820, radius 192, up to
// 64) found for both, then the route between them (Path_RouteBetweenInsidePlanes); 0 when either has none (ret 0x18)
// (in: EAX, EBX)
void Path_FindPathBetweenPoints(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x208u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x220u);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0x220u);
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.edi);
    c.ecx = c.esp + 0x24u;
    Push(c, 0x43400000u);
    Push(c, c.ecx);
    c.eax = 0xFFFFFFFEu;
    c.ecx = 0x40u;
    CallAt(c, 0x002EA820, 0x002192FA);
    c.esp = c.esp + 0x18u;
    ua = c.eax;
    W32(c.esp + 0xCu, c.eax);
    if (ua != 0) {
        c.esi = R32(c.esp + 0x220u);
        c.edx = c.esp + 0x10u;
        Push(c, c.edx);
        Push(c, c.ebx);
        Push(c, c.ebp);
        Push(c, c.edi);
        c.eax = c.esp + 0x24u;
        Push(c, 0x43400000u);
        Push(c, c.eax);
        c.eax = 0xFFFFFFFEu;
        c.ecx = 0x40u;
        CallAt(c, 0x002EA820, 0x0021932D);
        c.esp = c.esp + 0x18u;
        if (c.eax != 0) goto loc_00219342;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x208u;
    return Ret(c, 0x18);
loc_00219342:
    c.ecx = R32(c.esp + 0x22Cu);
    c.edx = R32(c.esp + 0x224u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x224u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x224u);
    Push(c, c.ecx);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x228u);
    Push(c, c.edx);
    c.ecx = c.edi;
    c.edi = R32(c.esp + 0x20u);
    Push(c, c.eax);
    c.edx = c.ebx;
    c.esi = c.ebp;
    CallAt(c, 0x00219180, 0x0021937A);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x208u;
    return Ret(c, 0x18);
}

// Actor_FindPathToPoint (00219A70): the actor's (ebp) path to a point: an existing path kept when it already ends
// there (0x1FCE60); else cleared, the boundary planes taken when asked (0x1FA6E0), the start node
// (Sentient_CachedNearestNode, radius 192) and the route searched from it (ret 0x14)
void Actor_FindPathToPoint(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x30u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x38u);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    if (int16_t(uint32_t(R16(c.ebp + 0x740u))) > int16_t((c.edi & 0xFFFF))) {
        c.eax = R32(c.esp + 0x48u);
        c.ecx = R32(c.esp + 0x44u);
        c.esi = c.ebp + 0x3C0u;
        Push(c, c.eax);
        c.eax = c.esi;
        CallAt(c, 0x001FCE60, 0x00219A9B);
        if (c.eax == 0) goto loc_00219B77;
        Push(c, c.ebx);
        c.ebx = R32(c.ebp);
        c.ebx = c.ebx + 0x140u;
        CallAt(c, 0x001FEE70, 0x00219AB2);
        W16(c.esi + 0x380u, uint16_t((c.edi & 0xFFFF)));
        W16(c.esi + 0x382u, uint16_t((c.edi & 0xFFFF)));
        W32(c.ebp + 0x7C4u, c.edi);
        c.ebx = Pop(c);
    }
    if (R32(c.esp + 0x4Cu) != c.edi) {
        c.esi = c.esp + 0xCu;
        c.edx = c.esp + 0x1Cu;
        c.ecx = c.ebp;
        CallAt(c, 0x001FA6E0, 0x00219ADC);
        c.esi = c.eax;
        goto loc_00219AE2;
    }
    c.esi = 0u;
loc_00219AE2:
    Push(c, c.edi);
    c.edi = R32(c.ebp + 0x4u);
    Push(c, 0x43400000u);
    Push(c, 0x1u);
    Push(c, c.esi);
    c.ecx = c.esp + 0x1Cu;
    Push(c, c.ecx);
    c.edx = c.esp + 0x30u;
    Push(c, c.edx);
    CallAt(c, 0x002095C0, 0x00219AFD);
    if (c.eax == 0) goto loc_00219B77;
    ua = c.esi;
    c.edx = R32(c.esp + 0x50u);
    c.ecx = R32(c.ebp + 0x4u);
    Push(c, c.edx);
    if (ua != 0) {
        Push(c, c.esi);
        c.edx = c.esp + 0x14u;
        Push(c, c.edx);
        c.edx = R32(c.ecx + 0x1Cu);
        Push(c, 0x45C80000u);
        Push(c, c.edx);
        c.edx = c.ecx + 0xCu;
        Push(c, c.edx);
        c.edx = R32(c.ebp);
        c.edx = c.edx + 0x140u;
        Push(c, c.edx);
        Push(c, c.eax);
        c.eax = R32(c.ecx + 0x4u);
        c.ecx = R32(c.esp + 0x64u);
        Push(c, c.eax);
        c.ebp = c.ebp + 0x3C0u;
        Push(c, c.ebp);
        c.eax = c.esp + 0x44u;
        CallAt(c, 0x00218A40, 0x00219B43);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.esp = c.esp + 0x30u;
        return Ret(c, 0x14);
    }
    c.edx = R32(c.ecx + 0x1Cu);
    Push(c, 0x45C80000u);
    Push(c, c.edx);
    c.edx = R32(c.ebp);
    c.edx = c.edx + 0x140u;
    Push(c, c.edx);
    Push(c, c.eax);
    c.eax = R32(c.ecx + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x5Cu);
    c.ebp = c.ebp + 0x3C0u;
    c.edi = c.ecx + 0xCu;
    Push(c, c.ebp);
    CallAt(c, 0x00218B30, 0x00219B77);
loc_00219B77:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x14);
}

// Actor_FindPathNearPoint (00219B80): the actor's (ebp) path cleared and a new one to near a point: inside its
// boundary planes when asked and it has some (Path_RouteNearPointInsidePlanes), else Path_RouteNearPoint (ret 0x14)
void Actor_FindPathNearPoint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x3Cu);
    c.ebx = R32(c.ebp);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.ebp + 0x3C0u;
    c.ebx = c.ebx + 0x140u;
    c.esi = c.edi;
    CallAt(c, 0x001FEE70, 0x00219BA1);
    c.eax = R32(c.esp + 0x50u);
    c.ebx = 0u;
    ua = c.eax; ub = c.ebx;
    W16(c.edi + 0x380u, uint16_t((c.ebx & 0xFFFF)));
    W16(c.edi + 0x382u, uint16_t((c.ebx & 0xFFFF)));
    W32(c.ebp + 0x7C4u, c.ebx);
    if (ua == ub) goto loc_00219C07;
    c.esi = c.esp + 0x10u;
    c.edx = c.esp + 0x20u;
    c.ecx = c.ebp;
    CallAt(c, 0x001FA6E0, 0x00219BCE);
    c.ecx = c.eax;
    if (c.ecx == c.ebx) goto loc_00219C07;
    c.eax = R32(c.esp + 0x54u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x50u);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x50u);
    Push(c, c.eax);
    c.eax = R32(c.ebp);
    Push(c, c.edx);
    c.edx = R32(c.ebp + 0x4u);
    c.edx = R32(c.edx + 0x4u);
    Push(c, c.edx);
    Push(c, c.edi);
    c.eax = c.eax + 0x140u;
    c.edi = c.ecx;
    c.ebx = c.esi;
    CallAt(c, 0x00218DB0, 0x00219BFD);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x14);
loc_00219C07:
    c.eax = R32(c.esp + 0x54u);
    c.ecx = R32(c.esp + 0x4Cu);
    c.edx = R32(c.esp + 0x48u);
    Push(c, c.eax);
    c.eax = R32(c.ebp);
    Push(c, c.ecx);
    c.ecx = R32(c.ebp + 0x4u);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x4u);
    Push(c, c.edx);
    c.eax = c.eax + 0x140u;
    Push(c, c.edi);
    CallAt(c, 0x00218E50, 0x00219C2B);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c, 0x14);
}

// Actor_Exposed_PickCoverOrReacquire (0021D300): the exposed state's choice: the enemy refreshed (Actor_UpdateSight,
// Actor_SelectEnemy), 5 without one; mode 1 looks for cover (Actor_FindNearbyCoverNode, 1 when found); else the last
// check time (+0x81C) set and the reacquire step chosen by visibility (+0x28 = 0xC8 seen or 0xCA not, timers
// +0x2C/+0x34) (in: ECX, EDX)
void Actor_Exposed_PickCoverOrReacquire(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);
    c.esi = c.ecx;
    c.eax = R32(c.esi + 0x4u);
    c.ecx = R32(c.eax + 0x3Cu);
    ua = c.ecx;
    Push(c, c.edi);
    c.edi = c.edx;
    if (ua != 0) goto loc_0021D330;
    Push(c, c.esi);
    CallAt(c, 0x002135D0, 0x0021D316);
    Push(c, 0x1u);
    Push(c, c.esi);
    CallAt(c, 0x002185C0, 0x0021D31E);
    c.ecx = R32(c.esi + 0x4u);
    c.eax = R32(c.ecx + 0x3Cu);
    if (c.eax != 0) goto loc_0021D330;
    c.edi = Pop(c);
    c.eax = 0x5u;
    c.esi = Pop(c);
    return Ret(c);
loc_0021D330:
    if (c.edi != 0x1u) {
        c.eax = 0u;
        c.ecx = c.esi;
        CallAt(c, 0x0021C9D0, 0x0021D33E);
        if (c.eax == 0) goto loc_0021D356;
        c.edi = Pop(c);
        c.eax = 0x1u;
        c.esi = Pop(c);
        return Ret(c);
    }
    c.edx = R32(0x98540Cu);
    W32(c.esi + 0x81Cu, c.edx);
loc_0021D356:
    c.eax = R32(c.esi + 0x830u);
    Push(c, c.eax);
    c.eax = R32(c.esi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    CallAt(c, 0x00212190, 0x0021D368);
    SetHigh8(c.eax, LahfOf_a3_r13(c.xmm[0].f[0], F(0x83EAFCu)));
    if (EvenParity_a3_r13(((c.eax >> 8) & 0xFF) & 0x44u)) {
        W32(c.esi + 0x28u, 0xC8u);
        c.ecx = R32(0x98540Cu);
        c.ecx = c.ecx + 1u;
        W32(c.esi + 0x2Cu, c.ecx);
        c.edx = R32(0x98540Cu);
        c.edx = c.edx + 0x1F5u;
        c.edi = Pop(c);
        W32(c.esi + 0x34u, c.edx);
        c.eax = 0u;
        c.esi = Pop(c);
        return Ret(c);
    }
    W32(c.esi + 0x28u, 0xCAu);
    c.eax = R32(0x98540Cu);
    c.eax = c.eax + 1u;
    W32(c.esi + 0x2Cu, c.eax);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 0x1F5u;
    c.edi = Pop(c);
    W32(c.esi + 0x34u, c.ecx);
    c.eax = 0u;
    c.esi = Pop(c);
    return Ret(c);
}

// Actor_StartExposedStand (0021D3C0): the actor's (edi) path cleared, state +0x12C 3 and the stand anim script
// (0x987A98, mode 4); a make-way request (+0x1390) ended when its partner is close (30) and stopped, else
// Actor_FindNearbyActor; then cover or the visibility state by how long ago the enemy was seen (in: EDI)
void Actor_StartExposedStand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    Push(c, c.esi);
    c.esi = c.edi + 0x3C0u;
    c.ebx = c.ebx + 0x140u;
    CallAt(c, 0x001FEE70, 0x0021D3D5);
    c.ebx = 0u;
    W16(c.esi + 0x380u, uint16_t((c.ebx & 0xFFFF)));
    W16(c.esi + 0x382u, uint16_t((c.ebx & 0xFFFF)));
    c.edx = R32(c.edi + 0x1390u);
    ua = c.edx; ub = c.ebx;
    c.esi = 0x987A98u;
    W32(c.edi + 0x7C4u, c.ebx);
    W32(c.edi + 0x12Cu, 0x3u);
    W32(c.edi + 0x254u, c.esi);
    W32(c.edi + 0x27Cu, 0x4u);
    W8(c.edi + 0x285u, uint8_t((c.ebx & 0xFF)));
    if (ua == ub) goto loc_0021D4B3;
    c.ecx = R32(c.edx + 0x240u);
    if (c.ecx == c.ebx) goto loc_0021D4AC;
    LoadSS(c, 1, R32(c.ecx + 0x2A0u));
    c.xmm[0] = X86Xmm{};
    SetHigh8(c.eax, LahfOf_a3_r13(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_a3_r13(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021D4B3;
    LoadSS(c, 1, R32(c.ecx + 0x2A4u));
    SetHigh8(c.eax, LahfOf_a3_r13(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_a3_r13(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021D4B3;
    if (c.ecx == c.ebx) goto loc_0021D4AC;
    c.eax = R32(c.edi);
    if (R32(c.ecx + 0x1390u) != c.eax) goto loc_0021D4AC;
    LoadSS(c, 1, R32(c.edx + 0x144u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x144u);
    LoadSS(c, 0, R32(c.edx + 0x140u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EE3Cu));
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_0021D4AC;
    W32(c.ecx + 0x1390u, c.ebx);
    W32(c.edi + 0x1390u, c.ebx);
    goto loc_0021D4B3;
loc_0021D4AC:
    c.eax = c.edi;
    CallAt(c, 0x00203DE0, 0x0021D4B3);
loc_0021D4B3:
    c.eax = R32(c.edi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    Push(c, 0x7D0u);
    c.esi = c.edi;
    CallAt(c, 0x00212190, 0x0021D4C5);
    SetHigh8(c.eax, LahfOf_a3_r13(c.xmm[0].f[0], F(0x83EAFCu)));
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.ebx = 0x1u;
    if (EvenParity_a3_r13(ua & ub)) goto loc_0021D546;
    c.eax = R32(c.edi + 0x4u);
    if (R32(c.eax + 0x4u) != 0x2u) goto loc_0021D53D;
    c.ecx = R32(c.eax + 0x3Cu);
    c.ecx = c.ecx - R32(0x985378u);
    c.eax = 0x2AAAAAABu;
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = R32(0x98540Cu);
    c.ecx = c.eax + c.eax * 4;
    c.ecx = c.ecx << 4u;
    c.edx = c.edx - R32(c.ecx + c.edi * 1 + 0x85Cu);
    if (int32_t(c.edx) >= int32_t(0x2710u)) goto loc_0021D53D;
    c.eax = 0u;
    c.ecx = c.edi;
    CallAt(c, 0x0021C9D0, 0x0021D51E);
    if (c.eax != 0) {
        c.esi = c.ebx;
        c.eax = c.edi;
        CallAt(c, 0x00200110, 0x0021D52B);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.eax = 0x1u;
    c.esi = c.edi;
    CallAt(c, 0x00201380, 0x0021D53A);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
loc_0021D53D:
    c.eax = c.ebx;
    c.esi = c.edi;
    CallAt(c, 0x00201380, 0x0021D546);
loc_0021D546:
    c.eax = c.eax | 0xFFFFFFFFu;
    c.ecx = c.edi;
    CallAt(c, 0x0021C9D0, 0x0021D550);
    if (c.eax != 0) {
        c.eax = R32(c.edi + 0xA0u);
        W32(c.edi + c.eax * 8 + 0x38u, c.ebx);
        c.ecx = R32(c.edi + 0xA0u);
        W32(c.edi + c.ecx * 8 + 0x3Cu, c.ebx);
        W32(c.edi + 0xA0u, R32(c.edi + 0xA0u) + 1u);
        c.eax = c.edi;
        CallAt(c, 0x001FD860, 0x0021D575);
        c.edx = R32(c.edi + 0xBCu);
        W32(c.edi + c.edx * 4 + 0xA4u, c.ebx);
    }
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(002057B0) { decomp::Actor_TurnTowardAnglesClamped(ctx); }
DECOMP_FUNC(0020A140) { decomp::Actor_SightTraceToPoint(ctx); }
DECOMP_FUNC(0020A5D0) { decomp::Actor_PathTracePassed(ctx); }
DECOMP_FUNC(0020C6D0) { decomp::Path_TrimToVisiblePoint(ctx); }
DECOMP_FUNC(0020C9C0) { decomp::Actor_IsSafeFromGrenade(ctx); }
DECOMP_FUNC(0020EB50) { decomp::Actor_CanSeePointFrom(ctx); }
DECOMP_FUNC(0020FC20) { decomp::Actor_GrenadeThrowVelocity(ctx); }
DECOMP_FUNC(00211B00) { decomp::Actor_GrenadeAimWithScatter(ctx); }
DECOMP_FUNC(00211FA0) { decomp::Actor_PointVisibilityCached(ctx); }
DECOMP_FUNC(00212670) { decomp::Path_LookaheadMoveDelta(ctx); }
DECOMP_FUNC(00212780) { decomp::Path_SetLookaheadFromPoint(ctx); }
DECOMP_FUNC(002192C0) { decomp::Path_FindPathBetweenPoints(ctx); }
DECOMP_FUNC(00219A70) { decomp::Actor_FindPathToPoint(ctx); }
DECOMP_FUNC(00219B80) { decomp::Actor_FindPathNearPoint(ctx); }
DECOMP_FUNC(0021D300) { decomp::Actor_Exposed_PickCoverOrReacquire(ctx); }
DECOMP_FUNC(0021D3C0) { decomp::Actor_StartExposedStand(ctx); }

// ---- from a3_r15.cpp ----
// File system, cvar, command buffer, game spawn and asset loading functions with loops (batch r15),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r15.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a3_r15(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r15(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Path_InitAfterLoad (002C0B80): the path data (esi) relocated after its load (0x2B9870) with the path loading flags
// set; 0 when g_connectpaths is set or the node table (+0x194) is missing or not version 9; else each of its entries
// rebased onto its data (+0x18 pointers, +0x1C base), 1 (in: ESI, EDI)
void Path_InitAfterLoad(X86Context& c) {
    c.ecx = c.esi;
    CallAt(c, 0x002B9870, 0x002C0B87);
    Push(c, 0x0u);
    Push(c, 0x82E098u);
    Push(c, 0x833A4Cu);
    W8(0x986015u, uint8_t(0x0u));
    W8(0x986014u, uint8_t(0x1u));
    W8(0x986016u, uint8_t(0x0u));
    CallAt(c, 0x0029C2D0, 0x002C0BAD);
    LoadSS(c, 0, R32(c.eax + 0x1Cu));
    c.esp = c.esp + 0xCu;
    SetHigh8(c.eax, LahfOf_a3_r15(c.xmm[0].f[0], F(0x83EAFCu)));
    if (EvenParity_a3_r15(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C0BD1;
    c.ecx = R32(c.esi + 0x194u);
    if (c.ecx == 0) goto loc_002C0BD1;
    if (R32(c.ecx) == 0x9u) goto loc_002C0BD4;
loc_002C0BD1:
    SetLow8(c.eax, 0u);
    return Ret(c);
loc_002C0BD4:
    c.edx = R32(c.ecx + 0xCu);
    c.eax = 0u;
    if (int32_t(c.edx) <= 0) goto loc_002C0C05;
    Push(c, c.edi);
    c.edi = c.edi;
loc_002C0BE0:
    c.ecx = R32(c.esi + 0x194u);
    c.edx = R32(c.ecx + 0x18u);
    c.ecx = R32(c.ecx + 0x1Cu);
    c.edi = R32(c.edx + c.eax * 4);
    c.edx = c.edx + c.eax * 4;
    c.edi = c.edi + c.ecx;
    W32(c.edx, c.edi);
    c.edx = R32(c.esi + 0x194u);
    c.ecx = R32(c.edx + 0xCu);
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002C0BE0;
    c.edi = Pop(c);
loc_002C0C05:
    W8(0x986014u, uint8_t(0x0u));
    SetLow8(c.eax, 0x1u);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002C0B80) { decomp::Path_InitAfterLoad(ctx); }

// ---- from a3_r7.cpp ----
// Small actor, game and online helpers in 0x200000-0x22FFFF (batch r7),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r7.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a3_r7(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a3_r7(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a3_r7(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a3_r7(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a3_r7(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Actor_TurnToMoveHistory (002052C0): an actor (ecx) with a path, in state 1 (with bit 0 of +0x77C set, only once
// +0x770 reaches 60) or 7, turned (Actor_SetOrientFromDir) towards its summed move history (Actor_SumMoveHistory)
// when that is not zero, in state 7 only when it is more than about 25 degrees from the yaw at ebx+0xC (cosine 0.9)
// (in: ECX, EAX)
void Actor_TurnToMoveHistory(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;
    ua = uint32_t(R16(c.ecx + 0x740u)); ub = 0x0u;
    Push(c, c.ebx);
    c.ebx = c.eax;
    if (int16_t(ua) <= int16_t(ub)) goto loc_0020539D;
    Push(c, c.esi);
    c.esi = R32(c.ecx + 0x278u);
    if (c.esi != 0x1u) {
        if (c.esi != 0x7u) goto loc_0020539C;
        if (c.esi != 0x1u) goto loc_0020530C;
    }
    if ((uint32_t(R8(c.ecx + 0x77Cu)) & 0x1u) == 0) goto loc_0020530C;
    LoadSS(c, 0, R32(0x83EB3Cu));
    if (c.xmm[0].f[0] > F(c.ecx + 0x770u)) goto loc_0020539C;
loc_0020530C:
    c.eax = c.esp + 0x10u;
    CallAt(c, 0x001FBAF0, 0x00205315);
    LoadSS(c, 1, R32(c.esp + 0x10u));
    c.xmm[0] = X86Xmm{};
    SetHigh8(c.eax, LahfOf_a3_r7(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (!EvenParity_a3_r7(((c.eax >> 8) & 0xFF) & 0x44u)) {
        LoadSS(c, 1, R32(c.esp + 0x14u));
        SetHigh8(c.eax, LahfOf_a3_r7(c.xmm[1].f[0], c.xmm[0].f[0]));
        if (!EvenParity_a3_r7(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020539C;
    }
    if (c.esi == 0x7u) {
        c.esi = c.esp + 0x10u;
        CallAt(c, 0x00297700, 0x00205344);
        LoadSS(c, 0, R32(c.ebx + 0xCu));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EDD8u);
        W32(c.esp + 0x8u, c.xmm[0].u[0]);
        c.eax = R32(c.esp + 0x8u);
        Push(c, c.eax);
        c.ecx = c.esp + 0x10u;
        c.eax = c.esp + 0xCu;
        CallAt(c, 0x000110F0, 0x00205369);
        LoadSS(c, 0, R32(c.esp + 0xCu));
        LoadSS(c, 1, R32(c.esp + 0x10u));
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x14u);
        c.esp = c.esp + 0x4u;
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
        if (c.xmm[0].f[0] >= F(0x83EC18u)) goto loc_0020539C;
    }
    Push(c, 0x0u);
    c.esi = c.esp + 0x14u;
    CallAt(c, 0x00204850, 0x0020539C);
loc_0020539C:
    c.esi = Pop(c);
loc_0020539D:
    c.ebx = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// Actor_CheckGoalRadius (0020D030): whether an entity (edx) has left an actor's (ecx) goal (+0x1350, squared radius
// +0x135C): 0 when more than twice the radius away or within a quarter of it, 1 between the radius and twice it, and
// in between 1 when a trace from 36 above the entity to the goal (0x20A5D0) is blocked at its start (in: ECX, EDX)
void Actor_CheckGoalRadius(X86Context& c) {
    c.esp = c.esp - 0xCu;
    Push(c, c.esi);
    c.esi = c.ecx;
    LoadSS(c, 2, R32(c.esi + 0x1354u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edx + 0x48u);
    LoadSS(c, 1, R32(c.esi + 0x1350u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edx + 0x44u);
    LoadSS(c, 0, R32(c.esi + 0x1358u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x4Cu);
    c.ecx = c.esi + 0x1350u;
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    LoadSS(c, 1, R32(c.esi + 0x135Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EBA8u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) goto loc_0020D0FB;
    if (c.xmm[0].f[0] > F(c.esi + 0x135Cu)) goto loc_0020D102;
    LoadSS(c, 1, R32(c.esi + 0x135Cu));
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EC24u);
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_0020D0FB;
    LoadSS(c, 0, R32(c.edx + 0x44u));
    c.xmm[4] = X86Xmm{};
    W32(c.esp + 0x4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x48u));
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.edx + 0x4Cu));
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83F01Cu);
    Push(c, c.ecx);
    c.eax = c.esp;
    c.edx = c.esp + 0x8u;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.eax, 0x0u);
    CallAt(c, 0x0020A5D0, 0x0020D0EE);
    SetHigh8(c.eax, LahfOf_a3_r7(c.xmm[0].f[0], F(0x83EAFCu)));
    if (!EvenParity_a3_r7(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0020D102;
loc_0020D0FB:
    c.eax = 0u;
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
loc_0020D102:
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Actor_GrenadeLobVelocity (0020FB40): the velocity (into ecx) to lob a grenade from eax to edx: 0 when (the
// distance + the height) times the gravity factor (0x94D450) is past 360000; else the launch vector worked out and
// checked along its path (0x20CB50 with the argument) (ret 4) (in: EDX, EAX, ECX)
void Actor_GrenadeLobVelocity(X86Context& c) {
    c.esp = c.esp - 0x10u;
    x87_push(c, double(F(c.edx)));
    LoadSS(c, 1, R32(c.edx + 0x8u));
    { uint32_t ea = (uint32_t)(c.eax); double s = (double)kernel::G<float>(ea); double d = ST_a3_r7(c, 0); ST_a3_r7(c, 0) = x87_prec(c, (d - s)); }
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x8u);
    W32(c.esp + 0xCu, c.xmm[1].u[0]);
    FstpF_a3_r7(c, c.esp + 0x4u);
    x87_push(c, double(F(c.edx + 0x4u)));
    { uint32_t ea = (uint32_t)(c.eax + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r7(c, 0); ST_a3_r7(c, 0) = x87_prec(c, (d - s)); }
    FstpF_a3_r7(c, c.esp + 0x8u);
    x87_push(c, double(F(c.esp + 0xCu)));
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r7(c, 0); ST_a3_r7(c, 0) = x87_prec(c, (d * s)); }
    x87_push(c, double(F(c.esp + 0x8u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r7(c, 0); ST_a3_r7(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_a3_r7(c, 0); double d = ST_a3_r7(c, 1); ST_a3_r7(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    x87_push(c, double(F(c.esp + 0x4u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r7(c, 0); ST_a3_r7(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_a3_r7(c, 0); double d = ST_a3_r7(c, 1); ST_a3_r7(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST_a3_r7(c, 0) = x87_prec(c, std::sqrt(ST_a3_r7(c, 0))); }
    FstpF_a3_r7(c, c.esp);
    LoadSS(c, 0, R32(c.esp));
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x94D450u);
    if (c.xmm[0].f[0] > F(0x830F64u)) {
        c.eax = 0u;
        c.esp = c.esp + 0x10u;
        return Ret(c, 0x4);
    }
    x87_push(c, double(F(c.esp)));
    LoadSS(c, 0, R32(0x83EB20u));
    { uint32_t ea = (uint32_t)(0x94D450u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r7(c, 0); ST_a3_r7(c, 0) = x87_prec(c, (d / s)); }
    Push(c, c.edx);
    Push(c, c.ecx);
    { double s = ST_a3_r7(c, 0); double d = ST_a3_r7(c, 0); ST_a3_r7(c, 0) = x87_prec(c, (d + s)); }
    { ST_a3_r7(c, 0) = x87_prec(c, std::sqrt(ST_a3_r7(c, 0))); }
    FstpF_a3_r7(c, c.esp + 0x8u);
    LoadSS(c, 2, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];
    c.xmm[3] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0xCu);
    W32(c.ecx, c.xmm[3].u[0]);
    c.xmm[3] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.esp + 0x10u);
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);
    LoadSS(c, 1, R32(0x94D450u));
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);
    c.ecx = R32(c.esp + 0x1Cu);
    Push(c, c.ecx);
    CallAt(c, 0x0020CB50, 0x0020FC13);
    c.esp = c.esp + 0x10u;
    return Ret(c, 0x4);
}

// Actor_RollChanceByEnemyDistance (00211CB0): a chance from the distance between an actor (esi+4) and its enemy
// (0x20FE20, scaled by the argument and kept at esi+0xE4) rolled (rand): 1 when the roll is under it; 0 when the
// chance is under 0.02 (in: EAX)
void Actor_RollChanceByEnemyDistance(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x10u;
    Push(c, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    c.ecx = c.esp + 0x8u;
    CallAt(c, 0x002066E0, 0x00211CC5);
    c.ecx = R32(c.esi + 0x4u);
    c.eax = R32(c.ecx);
    LoadSS(c, 0, R32(c.eax + 0x140u));
    LoadSS(c, 1, R32(c.eax + 0x144u));
    LoadSS(c, 2, R32(c.eax + 0x148u));
    c.edx = R32(c.ecx + 0x3Cu);
    c.eax = R32(c.edx);
    LoadSS(c, 5, R32(c.eax + 0x148u));
    LoadSS(c, 4, R32(c.eax + 0x144u));
    LoadSS(c, 3, R32(c.eax + 0x140u));
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];
    W32(c.esp + 0x10u, c.xmm[2].u[0]);
    x87_push(c, double(F(c.esp + 0x10u)));
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r7(c, 0); ST_a3_r7(c, 0) = x87_prec(c, (d * s)); }
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];
    W32(c.esp + 0xCu, c.xmm[1].u[0]);
    x87_push(c, double(F(c.esp + 0xCu)));
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a3_r7(c, 0); ST_a3_r7(c, 0) = x87_prec(c, (d * s)); }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    c.eax = R32(c.esp + 0x18u);
    { double s = ST_a3_r7(c, 0); double d = ST_a3_r7(c, 1); ST_a3_r7(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    c.ecx = R32(c.esp + 0x1Cu);
    x87_push(c, double(F(c.esp + 0x8u)));
    c.eax = R32(c.eax + 0x3Cu);
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST_a3_r7(c, 0); ST_a3_r7(c, 0) = x87_prec(c, (d * s)); }
    { double s = ST_a3_r7(c, 0); double d = ST_a3_r7(c, 1); ST_a3_r7(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }
    { ST_a3_r7(c, 0) = x87_prec(c, std::sqrt(ST_a3_r7(c, 0))); }
    FstpF_a3_r7(c, c.esp + 0x4u);
    LoadSS(c, 2, R32(c.esp + 0x4u));
    CallAt(c, 0x0020FE20, 0x00211D55);
    LoadSS(c, 1, R32(0x830670u));
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {
        c.xmm[0] = c.xmm[1];
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x20u);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);
    W32(c.esi + 0xE4u, c.xmm[0].u[0]);
    CallAt(c, 0x001EFCC0, 0x00211D7E);
    LoadSS(c, 1, R32(c.esp + 0x18u));
    c.xmm[0].f[0] = float(int32_t(c.eax));
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EBE0u);
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.esi = Pop(c);
    if (fa > fb) {
        c.eax = 0x1u;
        c.esp = c.esp + 0x10u;
        return Ret(c);
    }
    c.eax = 0u;
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Actor_PickGrenadeEscapePoint (002128A0): when the actor's (esi) grenade escape point (+0x2C0) is not set (all
// zero): one looked for (0x26E810, with the time left of +0x328) with the avoid flags of +0x2A8 cleared for the
// search; found, it is kept (and +0x3C0 set), else the actor's own origin (in: ESI)
void Actor_PickGrenadeEscapePoint(X86Context& c) {
    uint32_t ua = 0;
    LoadSS(c, 1, R32(c.esi + 0x2C0u));
    c.xmm[0] = X86Xmm{};
    c.esp = c.esp - 0x10u;
    SetHigh8(c.eax, LahfOf_a3_r7(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_a3_r7(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212986;
    LoadSS(c, 1, R32(c.esi + 0x2C4u));
    SetHigh8(c.eax, LahfOf_a3_r7(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_a3_r7(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212986;
    LoadSS(c, 1, R32(c.esi + 0x2C8u));
    SetHigh8(c.eax, LahfOf_a3_r7(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_a3_r7(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212986;
    Push(c, c.edi);
    c.edi = R32(c.esi + 0x2A8u);
    c.ecx = c.esp + 0x4u;
    Push(c, c.ecx);
    c.eax = c.edi;
    c.eax = c.eax & 0xFDFF3FFFu;
    W32(c.esi + 0x2A8u, c.eax);
    c.eax = R32(c.esi + 0x328u);
    Push(c, 0x1u);
    c.edx = c.esp + 0x10u;
    Push(c, c.edx);
    c.eax = c.eax - R32(0x98540Cu);
    Push(c, c.eax);
    c.eax = c.esi;
    CallAt(c, 0x0026E810, 0x00212919);
    c.esp = c.esp + 0x10u;
    ua = c.eax;
    W32(c.esi + 0x3C0u, c.eax);
    if (ua == 0) {
        c.ecx = R32(c.esi + 0x140u);
        W32(c.esi + 0x2C0u, c.ecx);
        c.edx = R32(c.esi + 0x144u);
        W32(c.esi + 0x2C4u, c.edx);
        c.eax = R32(c.esi + 0x148u);
        W32(c.esi + 0x2C8u, c.eax);
        W32(c.esi + 0x2A8u, c.edi);
        c.edi = Pop(c);
        c.esp = c.esp + 0x10u;
        return Ret(c);
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));
    W32(c.esi + 0x2C0u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.esi + 0x2C4u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x10u));
    W32(c.esi + 0x2C8u, c.xmm[0].u[0]);
    W32(c.esi + 0x2A8u, c.edi);
    c.edi = Pop(c);
loc_00212986:
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Actor_TickMoveTimer (00218790): the actor move state (0x95F450): when on (+0x20) in mode 2 its timer (+0x24)
// raised by +0x50; at 500 ms the move's entity (handle +0x44) told (0x214A90 with the bit of its team) and the timer
// kept modulo 500; else the timer cleared
void Actor_TickMoveTimer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F450u);
    c.ecx = R32(c.eax + 0x20u);
    c.edx = R32(c.eax + 0x24u);
    c.esp = c.esp - 0x14u;
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.ecx; ub = c.edi;
    W32(c.eax + 0x24u, c.edi);
    if (ua == ub) goto loc_00218849;
    c.ecx = R32(c.eax + 0x48u);
    if (c.ecx != 0x1u) {
        if (c.ecx != 0x2u) goto loc_00218849;
    }
    c.ecx = R32(c.eax + 0x50u);
    c.ecx = c.ecx + c.edx;
    ua = c.ecx; ub = 0x1F4u;
    W32(c.eax + 0x24u, c.ecx);
    if (int32_t(ua) < int32_t(ub)) goto loc_00218849;
    Push(c, c.esi);
    c.esi = R32(c.eax + 0x44u);
    c.ecx = c.esi;
    c.ecx = c.ecx & 0xFFFu;
    c.edx = 0u;
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_002187FA;
    Push(c, c.ebx);
    c.ebx = R32(c.ecx * 8 + 0x97A96Cu);
    c.esi = c.esi >> 12u;
    ua = c.esi; ub = c.ebx;
    c.ebx = Pop(c);
    if (ua != ub) goto loc_002187FA;
    c.edx = R32(c.ecx * 8 + 0x97A968u);
loc_002187FA:
    Push(c, c.edi);
    Push(c, c.eax);
    c.eax = R32(c.edx + 0x244u);
    c.ecx = R32(c.eax + 0x4u);
    W32(c.esp + 0x10u, c.edi);
    W32(c.esp + 0x14u, 0x2u);
    W32(c.esp + 0x18u, 0x1u);
    W32(c.esp + 0x1Cu, c.edi);
    W32(c.esp + 0x20u, c.edi);
    c.ecx = R32(c.esp + c.ecx * 4 + 0x10u);
    c.eax = 0x1u;
    c.eax = c.eax << (c.ecx & 31);
    Push(c, 0x2u);
    Push(c, c.edx);
    CallAt(c, 0x00214A90, 0x00218834);
    c.ecx = R32(0x95F450u);
    c.eax = R32(c.ecx + 0x24u);
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
    c.esi = 0x1F4u;
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x218843, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x218843, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x218843, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    c.esi = Pop(c);
    W32(c.ecx + 0x24u, c.edx);
loc_00218849:
    c.edi = Pop(c);
    c.esp = c.esp + 0x14u;
    return Ret(c);
}

// Actor_SeekCoverKeepPath (0021D250): an actor (ecx) with an enemy (+4, +0x3C) and no cover (+0xBC): its path saved,
// a cover node nearby looked for (Actor_FindNearbyCoverNode); found, state 1 (Actor_SetState); else with no path
// left the saved path put back (0x1FBD60) (in: ECX)
void Actor_SeekCoverKeepPath(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0x3E4u;
    Push(c, c.ebx);
    c.ebx = c.ecx;
    c.eax = R32(c.ebx + 0x4u);
    c.ecx = R32(c.eax + 0x3Cu);
    ua = c.ecx;
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua == 0) goto loc_0021D2EF;
    c.eax = R32(c.ebx + 0xBCu);
    if (c.eax != 0) goto loc_0021D2EF;
    c.eax = c.esp + 0x10u;
    CallAt(c, 0x0002BE40, 0x0021D282);
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x742u)))));
    c.eax = c.ebx + 0x3C0u;
    c.ecx = uint32_t(int32_t(c.ecx) * int32_t(0x1Cu));
    c.edx = c.ecx;
    c.ecx = c.ecx >> 2u;
    c.esi = c.eax;
    c.edi = c.esp + 0x10u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.edx;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.esi = c.eax + 0x380u;
    c.ecx = 0x17u;
    c.edi = c.esp + 0x390u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = 0u;
    c.ecx = c.ebx;
    CallAt(c, 0x0021C9D0, 0x0021D2C3);
    if (c.eax != 0) {
        c.esi = 0x1u;
        c.eax = c.ebx;
        CallAt(c, 0x00200110, 0x0021D2D3);
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.ebp;
        c.ebp = Pop(c);
        return Ret(c);
    }
    if (int16_t(uint32_t(R16(c.ebx + 0x740u))) > int16_t(0x0u)) goto loc_0021D2EF;
    c.eax = c.esp + 0x10u;
    c.edx = c.ebx;
    CallAt(c, 0x001FBD60, 0x0021D2EF);
loc_0021D2EF:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002052C0) { decomp::Actor_TurnToMoveHistory(ctx); }
DECOMP_FUNC(0020D030) { decomp::Actor_CheckGoalRadius(ctx); }
DECOMP_FUNC(0020FB40) { decomp::Actor_GrenadeLobVelocity(ctx); }
DECOMP_FUNC(00211CB0) { decomp::Actor_RollChanceByEnemyDistance(ctx); }
DECOMP_FUNC(002128A0) { decomp::Actor_PickGrenadeEscapePoint(ctx); }
DECOMP_FUNC(00218790) { decomp::Actor_TickMoveTimer(ctx); }
DECOMP_FUNC(0021D250) { decomp::Actor_SeekCoverKeepPath(ctx); }

// ---- from eng_small6.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// BadPlace_ClearAll (002AA0D0): every bad place cleared (32 of 0x28 bytes at 0x98A570) and their count (0x929C34)
void BadPlace_ClearAll(X86Context& c) {
    Push(c, c.edi);
    c.ecx = 0x140u;
    c.eax = 0u;
    c.edi = 0x98A570u;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(0x929C34u, 0x0u);
    c.edi = Pop(c);
    return Ret(c);
}

// Path_ResetFlags (002B1140): the path state's +0x194 and 0x63 words at +8 cleared, the flags at 0x986015/0x986016
// cleared and 0x986014 set (in: EAX)
void Path_ResetFlags(X86Context& c) {
    c.ecx = 0u;
    W32(c.eax + 0x194u, c.ecx);
    Push(c, c.edi);
    W8(0x986015u, uint8_t((c.ecx & 0xFF)));
    W8(0x986016u, uint8_t((c.ecx & 0xFF)));
    c.edi = c.eax + 0x8u;
    c.ecx = 0x63u;
    c.eax = 0u;
    W8(0x986014u, uint8_t(0x1u));
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = Pop(c);
    return Ret(c);
}

// Actor_RevokeOtherNodeClaim (002C6110): when the claim (ecx) has a node (+4) other than edx and no time (+8
// 0x7FFFFFFF), its actor told the claim was revoked (Actor_NodeClaimRevoked) (in: ECX, EDX)
void Actor_RevokeOtherNodeClaim(X86Context& c) {
    c.eax = R32(c.ecx + 0x4u);
    if (c.eax == 0) goto loc_002C6131;
    if (c.eax == c.edx) goto loc_002C6131;
    if (R32(c.ecx + 0x8u) != 0x7FFFFFFFu) goto loc_002C6131;
    c.eax = R32(c.eax);
    c.eax = R32(c.eax + 0x240u);
    return Jump(c, 0x002027D0);
loc_002C6131:
    return Ret(c);
}

// Path_FinishLoad (002CABC0): the path nodes' script keys and anim scripts resolved and, when 0x95BF0C is set, the
// link list reset; the flags at 0x986015 and 0x986016 set (in: EAX)
void Path_FinishLoad(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.eax;
    CallAt(c, 0x002B99F0, 0x002CABC8);
    CallAt(c, 0x002C5FF0, 0x002CABCD);
    c.eax = R32(0x95BF0Cu);
    if (c.eax != 0) {
        c.ecx = c.edi;
        CallAt(c, 0x002B9870, 0x002CABDD);
    }
    SetLow8(c.eax, 0x1u);
    W8(0x986015u, uint8_t((c.eax & 0xFF)));
    W8(0x986016u, uint8_t((c.eax & 0xFF)));
    c.edi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AA0D0) { decomp::BadPlace_ClearAll(ctx); }
DECOMP_FUNC(002B1140) { decomp::Path_ResetFlags(ctx); }
DECOMP_FUNC(002C6110) { decomp::Actor_RevokeOtherNodeClaim(ctx); }
DECOMP_FUNC(002CABC0) { decomp::Path_FinishLoad(ctx); }

// ---- from g_small6.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small6.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_g_small6(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_g_small6(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Actor_SentientIndexPart (00200060): the run-on part of a sentient index (edx >> 4 into eax), going on into the
// next part (0x200065) (in: EDX)
void Actor_SentientIndexPart(X86Context& c) {
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    return Jump(c, 0x00200065);
}

// Actor_RecordSentientPositionThunk1 (00201410): a jump to Actor_RecordSentientPosition (0x200050)
void Actor_RecordSentientPositionThunk1(X86Context& c) {
    return Jump(c, 0x00200050);
}

// Actor_RecordSentientPositionThunk2 (00201420): a jump to Actor_RecordSentientPosition (0x200050)
void Actor_RecordSentientPositionThunk2(X86Context& c) {
    return Jump(c, 0x00200050);
}

// Actor_RecordSentientPositionThunk3 (00202B90): a jump to Actor_RecordSentientPosition (0x200050)
void Actor_RecordSentientPositionThunk3(X86Context& c) {
    return Jump(c, 0x00200050);
}

// BadPlace_AddFromArgs (00205D80): a bad place made (BadPlace_Alloc) with its kind and team from the arguments and
// seven words copied in from esi; linked into the world tree (0x2D0DB0) when the kind is 1; then on to
// BadPlace_ClearCrossingPaths (in: EBX)
void BadPlace_AddFromArgs(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xCu)));
    CallAt(c, 0x00205B20, 0x00205D8A);
    if (c.eax != 0) {
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));
        Push(c, c.esi);
        c.esi = R32(c.esp + 0x14u);
        Push(c, c.edi);
        W8(c.eax + 0x9u, uint8_t((c.ecx & 0xFF)));
        c.edx = c.eax + 0xCu;
        W8(c.eax + 0x8u, uint8_t((c.ebx & 0xFF)));
        c.ecx = 0x7u;
        c.edi = c.edx;
        c.eax = (c.ebx & 0xFF);
        c.eax = c.eax - 1u;
        ua = c.eax;
        x86_rep_movs(c, kernel::g_base, 4);
        c.edi = Pop(c);
        c.esi = Pop(c);
        if (ua == 0) {
            c.eax = uint32_t(R8(c.esp + 0x8u));
            c.ecx = R32(0x95F4F4u);
            Push(c, 0x1u);
            Push(c, c.eax);
            Push(c, c.edx);
            Push(c, c.ecx);
            CallAt(c, 0x002D0DB0, 0x00205DC7);
        }
        c.ebx = Pop(c);
        return Jump(c, 0x00201E00);
    }
    c.ebx = Pop(c);
    return Ret(c);
}

// BadPlace_AddRecord (00206020): a type-1 bad place made (BadPlace_Alloc) from the seven words at edx and the team
// argument, linked into the world tree (0x2D0DB0) and crossing paths cleared (in: EBX, EDX)
void BadPlace_AddRecord(X86Context& c) {
    c.esp = c.esp - 0x1Cu;
    Push(c, c.ebx);
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x28u)));
    Push(c, c.esi);
    Push(c, c.edi);
    c.esi = c.edx;
    c.ecx = 0x7u;
    c.edi = c.esp + 0xCu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = R32(c.esp + 0x2Cu);
    CallAt(c, 0x00205B20, 0x00206040);
    if (c.eax != 0) {
        c.edx = R32(0x95F4F4u);
        W8(c.eax + 0x9u, uint8_t((c.ebx & 0xFF)));
        W8(c.eax + 0x8u, uint8_t(0x1u));
        c.eax = c.eax + 0xCu;
        c.edi = c.eax;
        c.ecx = 0x7u;
        c.esi = c.esp + 0xCu;
        x86_rep_movs(c, kernel::g_base, 4);
        Push(c, 0x1u);
        c.ecx = (c.ebx & 0xFF);
        Push(c, c.ecx);
        Push(c, c.eax);
        Push(c, c.edx);
        CallAt(c, 0x002D0DB0, 0x0020606E);
        CallAt(c, 0x00201E00, 0x00206073);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x1Cu;
    return Ret(c);
}

// Actor_PopEcxReturn (0020F800): a pop of ecx and return (the shared tail of a caller's frame)
void Actor_PopEcxReturn(X86Context& c) {
    c.ecx = Pop(c);
    return Ret(c);
}

// Actor_GetLookAheadOrSight (002120F0): the actor's (edx) timed value at +0x838 while +0x83C plus ecx has not passed
// the level time; else a path test (0x210D10) or, when the point at ecx+0xC is not zero, Actor_CanSeePointDefault
// (in: EDX, ECX)
void Actor_GetLookAheadOrSight(X86Context& c) {
    c.eax = R32(c.edx + 0x83Cu);
    if (c.eax == 0) goto loc_0021210D;
    c.eax = c.eax + c.ecx;
    if (int32_t(c.eax) < int32_t(R32(0x98540Cu))) goto loc_0021210D;
    LoadSS(c, 0, R32(c.edx + 0x838u));
    return Ret(c);
loc_0021210D:
    c.ecx = R32(c.edx + 0x4u);
    Push(c, c.ebx);
    c.ebx = R32(c.ecx + 0x8u);
    if (c.ebx != 0) {
        c.eax = R32(c.edx + 0x82Cu);
        c.ecx = R32(c.edx + 0x828u);
        Push(c, c.eax);
        Push(c, c.ecx);
        c.eax = c.edx;
        CallAt(c, 0x00210D10, 0x0021212D);
        c.ebx = Pop(c);
        return Ret(c);
    }
    LoadSS(c, 1, R32(c.ecx + 0xCu));
    c.xmm[0] = X86Xmm{};
    Push(c, c.esi);
    c.esi = c.ecx + 0xCu;
    SetHigh8(c.eax, LahfOf_g_small6(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_g_small6(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212168;
    LoadSS(c, 1, R32(c.ecx + 0x10u));
    SetHigh8(c.eax, LahfOf_g_small6(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_g_small6(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212168;
    LoadSS(c, 1, R32(c.ecx + 0x14u));
    SetHigh8(c.eax, LahfOf_g_small6(c.xmm[1].f[0], c.xmm[0].f[0]));
    if (EvenParity_g_small6(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00212168;
    Push(c, c.esi);
    c.eax = c.edx;
    CallAt(c, 0x0020EC80, 0x00212168);
loc_00212168:
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// Actor_EnemyLastKnownCheckPart (0021DA00): the run-on part of a think state: the enemy slot's last known time
// (+0x86C) past ecx forgets it (Actor_ForgetEnemyLastKnownTime) and gives 5, else 2 (in: EDX, ESI, ECX)
void Actor_EnemyLastKnownCheckPart(X86Context& c) {
    c.edx = uint32_t(int32_t(c.edx) >> 4u);
    c.eax = c.edx;
    c.eax = c.eax >> 31u;
    c.eax = c.eax + c.edx;
    c.edx = c.eax + c.eax * 4;
    c.edx = c.edx << 4u;
    c.eax = R32(c.edx + c.esi * 1 + 0x86Cu);
    if (int32_t(c.eax) > int32_t(c.ecx)) {
        CallAt(c, 0x001FA680, 0x0021DA20);
        c.ebx = Pop(c);
        c.edi = Pop(c);
        c.eax = 0x5u;
        c.esi = Pop(c);
        c.ecx = Pop(c);
        return Ret(c);
    }
    c.ebx = Pop(c);
    c.edi = Pop(c);
    c.eax = 0x2u;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// Actor_TryStartAimState (0021E7C0): an actor (eax) put into state 4 and its animation reacquired; when its enemy is
// visible and shootable its path trimmed, aim counters cleared and timers set from the level time (0x21D3C0), true;
// else false (in: EAX)
void Actor_TryStartAimState(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = c.eax;
    W32(c.edi + 0x12Cu, 0x4u);
    CallAt(c, 0x001FB5C0, 0x0021E7D3);
    c.eax = R32(c.edi + 0x830u);
    Push(c, c.eax);
    c.eax = R32(c.edi + 0x4u);
    c.eax = R32(c.eax + 0x3Cu);
    c.esi = c.edi;
    CallAt(c, 0x00212190, 0x0021E7E7);
    SetHigh8(c.eax, LahfOf_g_small6(c.xmm[0].f[0], F(0x83EAFCu)));
    if (!EvenParity_g_small6(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021E854;
    c.eax = c.edi;
    CallAt(c, 0x0020EAF0, 0x0021E7FB);
    if (c.eax == 0) goto loc_0021E854;
    Push(c, c.ebx);
    c.ebx = R32(c.edi);
    c.esi = c.edi + 0x3C0u;
    c.ebx = c.ebx + 0x140u;
    CallAt(c, 0x001FEE70, 0x0021E813);
    c.eax = 0u;
    W16(c.esi + 0x380u, uint16_t((c.eax & 0xFFFF)));
    W16(c.esi + 0x382u, uint16_t((c.eax & 0xFFFF)));
    W32(c.edi + 0x7C4u, c.eax);
    W32(c.edi + 0x28u, 0xC8u);
    c.ecx = R32(0x98540Cu);
    c.ecx = c.ecx + 1u;
    W32(c.edi + 0x2Cu, c.ecx);
    c.edx = R32(0x98540Cu);
    c.edx = c.edx + 0x1F5u;
    W32(c.edi + 0x34u, c.edx);
    CallAt(c, 0x0021D3C0, 0x0021E84E);
    c.ebx = Pop(c);
    c.edi = Pop(c);
    SetLow8(c.eax, 0x1u);
    c.esi = Pop(c);
    return Ret(c);
loc_0021E854:
    c.edi = Pop(c);
    SetLow8(c.eax, 0u);
    c.esi = Pop(c);
    return Ret(c);
}

// Actor_GrenadeThinkPart (00220C00): the run-on part of a grenade think: take cover (Actor_Grenade_TakeCover) and
// when that gives 1 return, else the animation script and movement updated and 0 (in: EDI)
void Actor_GrenadeThinkPart(X86Context& c) {
    CallAt(c, 0x0021AC70, 0x00220C05);
    if (c.eax == 0x1u) {
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebx = Pop(c);
        return Ret(c);
    }
    c.esi = c.edi;
    CallAt(c, 0x00205DD0, 0x00220C26);
    c.eax = c.edi;
    CallAt(c, 0x0021EA60, 0x00220C2D);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00200060) { decomp::Actor_SentientIndexPart(ctx); }
DECOMP_FUNC(00201410) { decomp::Actor_RecordSentientPositionThunk1(ctx); }
DECOMP_FUNC(00201420) { decomp::Actor_RecordSentientPositionThunk2(ctx); }
DECOMP_FUNC(00202B90) { decomp::Actor_RecordSentientPositionThunk3(ctx); }
DECOMP_FUNC(00205D80) { decomp::BadPlace_AddFromArgs(ctx); }
DECOMP_FUNC(00206020) { decomp::BadPlace_AddRecord(ctx); }
DECOMP_FUNC(0020F800) { decomp::Actor_PopEcxReturn(ctx); }
DECOMP_FUNC(002120F0) { decomp::Actor_GetLookAheadOrSight(ctx); }
DECOMP_FUNC(0021DA00) { decomp::Actor_EnemyLastKnownCheckPart(ctx); }
DECOMP_FUNC(0021E7C0) { decomp::Actor_TryStartAimState(ctx); }
DECOMP_FUNC(00220C00) { decomp::Actor_GrenadeThinkPart(ctx); }

// ---- from scr_misc_api.cpp ----
// Game script interface functions (agent 1, round 24): weapons by name, level changes, client names, queued
// script events and waits on entities, objectives, noclip, players' ammo and teleport, shakes and rumbles, hud
// timers, key bindings, hint strings, tracers, game messages, sounds, entity anims (goal weights, knobs, blends),
// models, bounds, contents and links, from the table the game's script interface fills at 0x302xxx-0x30bxxx (after
// those of scr_game_api.cpp and scr_ent_api.cpp).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Actor_GetTeamString (002FCE80): an entity handle and an out string: the team name (Ent_GetTeamString) of the actor's (+0x240) team handle +0x2b0
void Actor_GetTeamString(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FCE80 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCE84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCE86 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCEC6;  // 002FCE90 jnl 0x002FCEC6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCE92 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCE99 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCEC6;  // 002FCE9E jnz 0x002FCEC6
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCEA0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FCEC6;  // 002FCEA9 jz 0x002FCEC6
    c.eax = R32(c.eax + 0x240u);  // 002FCEAB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002FCEC6;  // 002FCEB3 jz 0x002FCEC6
    c.eax = R32(c.eax + 0x2B0u);  // 002FCEB5 mov eax, [eax+0x2B0]
    c.ecx = R32(c.esp + 0x8u);  // 002FCEBB mov ecx, [esp+0x08]
    Push(c, c.eax);  // 002FCEBF push eax
    CallAt(c, 0x002FB2B0, 0x002FCEC5);  // 002FCEC0 call 0x002FB2B0
    c.ecx = Pop(c);  // 002FCEC5 pop ecx
loc_002FCEC6:
    return Ret(c);  // 002FCEC6 ret
}

// Actor_GetTeamString2 (002FCED0): the same with the actor's +0x39c
void Actor_GetTeamString2(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FCED0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCED4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCED6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCF16;  // 002FCEE0 jnl 0x002FCF16
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCEE2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCEE9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCF16;  // 002FCEEE jnz 0x002FCF16
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCEF0 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FCF16;  // 002FCEF9 jz 0x002FCF16
    c.eax = R32(c.eax + 0x240u);  // 002FCEFB mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002FCF16;  // 002FCF03 jz 0x002FCF16
    c.eax = R32(c.eax + 0x39Cu);  // 002FCF05 mov eax, [eax+0x39C]
    c.ecx = R32(c.esp + 0x8u);  // 002FCF0B mov ecx, [esp+0x08]
    Push(c, c.eax);  // 002FCF0F push eax
    CallAt(c, 0x002FB2B0, 0x002FCF15);  // 002FCF10 call 0x002FB2B0
    c.ecx = Pop(c);  // 002FCF15 pop ecx
loc_002FCF16:
    return Ret(c);  // 002FCF16 ret
}

// Actor_StartReacquire (002FCF20): an entity handle: for an actor (+0x240) whose state checks pass, Actor_Exposed_StartReacquire
void Actor_StartReacquire(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FCF20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FCF24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FCF26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FCF70;  // 002FCF30 jnl 0x002FCF70
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FCF32 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FCF39 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FCF70;  // 002FCF3E jnz 0x002FCF70
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FCF40 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FCF70;  // 002FCF49 jz 0x002FCF70
    Push(c, c.esi);  // 002FCF4B push esi
    c.esi = R32(c.eax + 0x240u);  // 002FCF4C mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_002FCF6F;  // 002FCF54 jz 0x002FCF6F
    if (R32(c.esi + 0x8u) != 0x2u) goto loc_002FCF6F;  // 002FCF5A jnz 0x002FCF6F
    if (R32(c.esi + 0x28u) != 0xC8u) goto loc_002FCF6F;  // 002FCF63 jnz 0x002FCF6F
    c.eax = 0x1u;  // 002FCF65 mov eax, 0x01
    CallAt(c, 0x00201380, 0x002FCF6F);  // 002FCF6A call 0x00201380
loc_002FCF6F:
    c.esi = Pop(c);  // 002FCF6F pop esi
loc_002FCF70:
    return Ret(c);  // 002FCF70 ret
}

// Thunk_FreeAllCorpses (002FF590): a jump to Actor_FreeAllCorpses
void Thunk_FreeAllCorpses(X86Context& c) {
    return Jump(c, 0x002031E0);  // 002FF590 jmp 0x002031E0
}

// Actor_GetLookYaw (002FFCB0): an entity handle: st0 the yaw (0x2a1830) of the actor's negated +0x3a8, +0x3ac; 0x83eafc for no actor
void Actor_GetLookYaw(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FFCB0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FFCB4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFCB6 and eax, 0xFFF
    c.esp = c.esp - 0xCu;  // 002FFCBB sub esp, 0x0C
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FFCE8;  // 002FFCC3 jnl 0x002FFCE8
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFCC5 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFCCC shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FFCE8;  // 002FFCD1 jnz 0x002FFCE8
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FFCD3 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FFCE8;  // 002FFCDC jz 0x002FFCE8
    c.eax = R32(c.eax + 0x240u);  // 002FFCDE mov eax, [eax+0x240]
    if (c.eax != 0) goto loc_002FFCF2;  // 002FFCE6 jnz 0x002FFCF2
loc_002FFCE8:
    x87_push(c, double(F(0x83EAFCu)));  // 002FFCE8 fld [0x0083EAFC]
    c.esp = c.esp + 0xCu;  // 002FFCEE add esp, 0x0C
    return Ret(c);  // 002FFCF1 ret
loc_002FFCF2:
    c.xmm[0] = X86Xmm{};  // 002FFCF2 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002FFCF5 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x3A8u);  // 002FFCF8 subss xmm1, [eax+0x3A8]
    W32(c.esp, c.xmm[1].u[0]);  // 002FFD00 movss [esp], xmm1
    c.xmm[1] = c.xmm[0];  // 002FFD05 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x3ACu);  // 002FFD08 subss xmm1, [eax+0x3AC]
    c.ecx = c.esp;  // 002FFD10 lea ecx, [esp]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002FFD13 movss [esp+0x04], xmm1
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002FFD19 movss [esp+0x08], xmm0
    CallAt(c, 0x002A1830, 0x002FFD24);  // 002FFD1F call 0x002A1830
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002FFD24 movss [esp+0x10], xmm0
    x87_push(c, double(F(c.esp + 0x10u)));  // 002FFD2A fld [esp+0x10]
    c.esp = c.esp + 0xCu;  // 002FFD2E add esp, 0x0C
    return Ret(c);  // 002FFD31 ret
}

// Actor_SetGoalPosAndYaw (002FFFA0): an entity handle, a point and a yaw: the sentient's (+0x244) goal point set (Sentient_SetGoalPoint) and its yaw (+0x20) brought into range by steps of 0x83ebcc; 0x95f704 cleared
void Actor_SetGoalPosAndYaw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002FFFA0 push ebp
    c.ebp = c.esp;  // 002FFFA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002FFFA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 002FFFA6 sub esp, 0x1C
    c.ecx = R32(c.ebp + 0x8u);  // 002FFFA9 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 002FFFAC mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFFAE and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 002FFFB8 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00300088;  // 002FFFB9 jnl 0x00300088
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFFBF mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFFC6 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00300088;  // 002FFFCB jnz 0x00300088
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FFFD1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00300088;  // 002FFFDA jz 0x00300088
    c.esi = R32(c.eax + 0x244u);  // 002FFFE0 mov esi, [eax+0x244]
    if (c.esi == 0) goto loc_00300088;  // 002FFFE8 jz 0x00300088
    c.eax = R32(c.ebp + 0xCu);  // 002FFFEE mov eax, [ebp+0x0C]
    LoadSS(c, 0, R32(c.eax));  // 002FFFF1 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002FFFF5 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 002FFFFA movss xmm2, dword ptr [eax+0x04]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002FFFFF movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00300005 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0030000B movss [esp+0x14], xmm2
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00300011 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00300017 movaps xmm0, [esp+0x10]
    Push(c, c.esi);  // 0030001C push esi
    c.ecx = c.esp + 0x14u;  // 0030001D lea ecx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00300021 movaps [esp+0x14], xmm0
    CallAt(c, 0x00203550, 0x0030002B);  // 00300026 call 0x00203550
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 0030002B movss xmm0, dword ptr [ebp+0x10]
    c.xmm[1] = X86Xmm{};  // 00300030 xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0030005D;  // 00300036 jbe 0x0030005D
    LoadSS(c, 2, R32(0x83EBCCu));  // 00300038 movss xmm2, dword ptr [0x0083EBCC]
loc_00300040:
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00300040 addss xmm0, xmm2
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_00300040;  // 00300047 jnbe 0x00300040
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00300049 movss [esi+0x20], xmm0
    W32(0x95F704u, 0x0u);  // 0030004E mov dword ptr [0x0095F704], 0x00
    c.esi = Pop(c);  // 00300058 pop esi
    c.esp = c.ebp;  // 00300059 mov esp, ebp
    c.ebp = Pop(c);  // 0030005B pop ebp
    return Ret(c);  // 0030005C ret
loc_0030005D:
    LoadSS(c, 1, R32(0x83EBCCu));  // 0030005D movss xmm1, dword ptr [0x0083EBCC]
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_00300079;  // 00300068 jb 0x00300079
    c.ebx = c.ebx;  // 0030006A lea ebx, [ebx]
loc_00300070:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00300070 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_00300070;  // 00300077 jnb 0x00300070
loc_00300079:
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00300079 movss [esi+0x20], xmm0
    W32(0x95F704u, 0x0u);  // 0030007E mov dword ptr [0x0095F704], 0x00
loc_00300088:
    c.esi = Pop(c);  // 00300088 pop esi
    c.esp = c.ebp;  // 00300089 mov esp, ebp
    c.ebp = Pop(c);  // 0030008B pop ebp
    return Ret(c);  // 0030008C ret
}

// Actor_StartAnimBlend (00300E20): an entity handle and three anims: the actor's anim tree made when missing, the anims stored (+0x210, +0x214, +0x218), the second and third cleared and the first's goal weight set to 1; the blend fields reset and +0x204 set
void Actor_StartAnimBlend(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00300E20 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00300E24 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00300E26 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00300F1A;  // 00300E30 jnl 0x00300F1A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00300E36 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00300E3D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00300F1A;  // 00300E42 jnz 0x00300F1A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00300E48 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00300F1A;  // 00300E51 jz 0x00300F1A
    Push(c, c.esi);  // 00300E57 push esi
    c.esi = R32(c.eax + 0x240u);  // 00300E58 mov esi, [eax+0x240]
    if (c.esi != 0) {  // 00300E60 jz 0x00300F19
        c.eax = R32(c.esi);  // 00300E66 mov eax, [esi]
        c.ecx = R32(c.eax + 0x254u);  // 00300E68 mov ecx, [eax+0x254]
        if (c.ecx == 0) {  // 00300E70 jnz 0x00300E8A
            c.ecx = R32(0x987A90u);  // 00300E72 mov ecx, [0x00987A90]
            Push(c, c.ecx);  // 00300E78 push ecx
            Push(c, c.eax);  // 00300E79 push eax
            CallAt(c, 0x002C4A00, 0x00300E7F);  // 00300E7A call 0x002C4A00
            c.edx = R32(c.esi);  // 00300E7F mov edx, [esi]
            c.esp = c.esp + 0x8u;  // 00300E81 add esp, 0x08
            W32(c.edx + 0x254u, c.eax);  // 00300E84 mov [edx+0x254], eax
        }
        c.eax = R32(c.esi);  // 00300E8A mov eax, [esi]
        c.edx = R32(c.esp + 0x10u);  // 00300E8C mov edx, [esp+0x10]
        c.ecx = R32(c.esp + 0xCu);  // 00300E90 mov ecx, [esp+0x0C]
        Push(c, c.edi);  // 00300E94 push edi
        c.edi = R32(c.eax + 0x254u);  // 00300E95 mov edi, [eax+0x254]
        c.eax = R32(c.esp + 0x18u);  // 00300E9B mov eax, [esp+0x18]
        W32(c.esi + 0x218u, c.eax);  // 00300E9F mov [esi+0x218], eax
        c.eax = (c.edx & 0xFFFF);  // 00300EA5 movzx eax, dx
        Push(c, 0x0u);  // 00300EA8 push 0x00
        Push(c, c.eax);  // 00300EAA push eax
        Push(c, c.edi);  // 00300EAB push edi
        W32(c.esi + 0x210u, c.ecx);  // 00300EAC mov [esi+0x210], ecx
        W32(c.esi + 0x214u, c.edx);  // 00300EB2 mov [esi+0x214], edx
        CallAt(c, 0x002C3E60, 0x00300EBD);  // 00300EB8 call 0x002C3E60
        c.eax = uint32_t(R16(c.esi + 0x218u));  // 00300EBD movzx eax, word ptr [esi+0x218]
        Push(c, 0x0u);  // 00300EC4 push 0x00
        Push(c, c.eax);  // 00300EC6 push eax
        Push(c, c.edi);  // 00300EC7 push edi
        CallAt(c, 0x002C3E60, 0x00300ECD);  // 00300EC8 call 0x002C3E60
        c.eax = uint32_t(R16(c.esi + 0x210u));  // 00300ECD movzx eax, word ptr [esi+0x210]
        Push(c, 0x0u);  // 00300ED4 push 0x00
        Push(c, 0x0u);  // 00300ED6 push 0x00
        Push(c, 0x0u);  // 00300ED8 push 0x00
        Push(c, 0x3F800000u);  // 00300EDA push 0x3F800000
        Push(c, 0x0u);  // 00300EDF push 0x00
        Push(c, 0x3F800000u);  // 00300EE1 push 0x3F800000
        Push(c, c.edi);  // 00300EE6 push edi
        CallAt(c, 0x002CF090, 0x00300EEC);  // 00300EE7 call 0x002CF090
        c.xmm[0] = X86Xmm{};  // 00300EEC xorps xmm0, xmm0
        W32(c.esi + 0x220u, c.xmm[0].u[0]);  // 00300EEF movss [esi+0x220], xmm0
        W32(c.esi + 0x224u, c.xmm[0].u[0]);  // 00300EF7 movss [esi+0x224], xmm0
        c.ecx = R32(0x98540Cu);  // 00300EFF mov ecx, [0x0098540C]
        c.esp = c.esp + 0x34u;  // 00300F05 add esp, 0x34
        W32(c.esi + 0x21Cu, c.ecx);  // 00300F08 mov [esi+0x21C], ecx
        W32(c.esi + 0x204u, 0x1u);  // 00300F0E mov dword ptr [esi+0x204], 0x01
        c.edi = Pop(c);  // 00300F18 pop edi
    }
    c.esi = Pop(c);  // 00300F19 pop esi
loc_00300F1A:
    return Ret(c);  // 00300F1A ret
}
}  // namespace
DECOMP_FUNC(002FCE80) { decomp::Actor_GetTeamString(ctx); }
DECOMP_FUNC(002FCED0) { decomp::Actor_GetTeamString2(ctx); }
DECOMP_FUNC(002FCF20) { decomp::Actor_StartReacquire(ctx); }
DECOMP_FUNC(002FF590) { decomp::Thunk_FreeAllCorpses(ctx); }
DECOMP_FUNC(002FFCB0) { decomp::Actor_GetLookYaw(ctx); }
DECOMP_FUNC(002FFFA0) { decomp::Actor_SetGoalPosAndYaw(ctx); }
DECOMP_FUNC(00300E20) { decomp::Actor_StartAnimBlend(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the empty default callbacks of actor states.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r1.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Actor_Lmg_Finish (001FB270): the machine gunner's state finish callback: does nothing
void Actor_Lmg_Finish(X86Context& c) {
    return Ret(c);  // 001FB270 ret
}

// Actor_DefaultPain (001FB330): the default pain callback of an actor state: does nothing (ret 0x14)
void Actor_DefaultPain(X86Context& c) {
    return Ret(c, 0x14);  // 001FB330 ret 0x14
}

// Actor_DefaultFinish (001FB380): the default finish callback of an actor state: does nothing
void Actor_DefaultFinish(X86Context& c) {
    return Ret(c);  // 001FB380 ret
}

// Actor_Callback348Stub (001FBEC0): an empty actor callback (+0x348 of the state table): does nothing
void Actor_Callback348Stub(X86Context& c) {
    return Ret(c);  // 001FBEC0 ret
}

// Actor_DefaultSlot5 (001FD2A0): the default fifth callback of an actor state: does nothing
void Actor_DefaultSlot5(X86Context& c) {
    return Ret(c);  // 001FD2A0 ret
}
}  // namespace decomp

DECOMP_FUNC(001FB270) { decomp::Actor_Lmg_Finish(ctx); }
DECOMP_FUNC(001FB330) { decomp::Actor_DefaultPain(ctx); }
DECOMP_FUNC(001FB380) { decomp::Actor_DefaultFinish(ctx); }
DECOMP_FUNC(001FBEC0) { decomp::Actor_Callback348Stub(ctx); }
DECOMP_FUNC(001FD2A0) { decomp::Actor_DefaultSlot5(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: actor state callbacks that jump through the state table, the bad place reset, the anim end notify queue, the shot direction and the actor box static inits.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r2.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Actor_DefaultResume (001FB340): an actor state's resume: a jump to the resume callback (+4 of the 36-byte entry at 0x830C28) of the actor's current state ([ecx+0x20] indexes the state stack at +8)
void Actor_DefaultResume(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 001FB340 mov eax, [ecx+0x20]
    c.eax = R32(c.ecx + c.eax * 4 + 0x8u);  // 001FB343 mov eax, [ecx+eax*4+0x08]
    c.eax = c.eax + c.eax * 8;  // 001FB347 lea eax, [eax+eax*8]
    return Jump(c, R32(c.eax * 4 + 0x830C28u));  // 001FB34A jmp [eax*4+0x830C28]
}

// Actor_DefaultSuspend (001FB360): an actor state's suspend: a jump to the suspend callback (+8 of the 36-byte entry at 0x830C28) of the actor's current state
void Actor_DefaultSuspend(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 001FB360 mov eax, [ecx+0x20]
    c.eax = R32(c.ecx + c.eax * 4 + 0x8u);  // 001FB363 mov eax, [ecx+eax*4+0x08]
    c.eax = c.eax + c.eax * 8;  // 001FB367 lea eax, [eax+eax*8]
    return Jump(c, R32(c.eax * 4 + 0x830C2Cu));  // 001FB36A jmp [eax*4+0x830C2C]
}

// BadPlace_ResetTable (001FB470): clears all 32 bad places (0x98A570, 40 bytes each): each one's name made empty, then the whole table zeroed
void BadPlace_ResetTable(X86Context& c) {
    Push(c, c.ecx);  // 001FB470 push ecx
    Push(c, c.esi);  // 001FB471 push esi
    Push(c, c.edi);  // 001FB472 push edi
    c.esi = 0x98A574u;  // 001FB473 mov esi, 0x98A574
    c.edi = 0x20u;  // 001FB478 mov edi, 0x20
    c.ecx = c.ecx;  // 001FB47D lea ecx, [ecx]
loc_001FB480:
    Push(c, 0x0u);  // 001FB480 push 0x00
    c.ecx = c.esp + 0xCu;  // 001FB482 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x001FB48B);  // 001FB486 call 0x0011D5D0
    c.eax = c.esp + 0x8u;  // 001FB48B lea eax, [esp+0x08]
    Push(c, c.eax);  // 001FB48F push eax
    c.ecx = c.esi;  // 001FB490 mov ecx, esi
    CallAt(c, 0x0011D600, 0x001FB497);  // 001FB492 call 0x0011D600
    c.ecx = c.esp + 0x8u;  // 001FB497 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x001FB4A0);  // 001FB49B call 0x0011D640
    c.esi = c.esi + 0x28u;  // 001FB4A0 add esi, 0x28
    c.edi = c.edi - 1u;  // 001FB4A3 dec edi
    if (c.edi != 0) goto loc_001FB480;  // 001FB4A4 jnz 0x001FB480
    c.ecx = 0x140u;  // 001FB4A6 mov ecx, 0x140
    c.eax = 0u;  // 001FB4AB xor eax, eax
    c.edi = 0x98A570u;  // 001FB4AD mov edi, 0x98A570
    x86_rep_stos(c, kernel::g_base, 4);  // 001FB4B2 rep stosd
    c.edi = Pop(c);  // 001FB4B4 pop edi
    c.esi = Pop(c);  // 001FB4B5 pop esi
    c.ecx = Pop(c);  // 001FB4B6 pop ecx
    return Ret(c);  // 001FB4B7 ret
}

// Actor_Touch (001FBED0): an actor entity's touch: a jump to the touch callback (+0x18 of the 36-byte entry at 0x830C28) of its actor's (+0x240) current state, edx the other entity
void Actor_Touch(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001FBED0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x240u);  // 001FBED4 mov ecx, [eax+0x240]
    c.edx = R32(c.ecx + 0x20u);  // 001FBEDA mov edx, [ecx+0x20]
    c.eax = R32(c.ecx + c.edx * 4 + 0x8u);  // 001FBEDD mov eax, [ecx+edx*4+0x08]
    c.edx = R32(c.esp + 0x8u);  // 001FBEE1 mov edx, [esp+0x08]
    c.eax = c.eax + c.eax * 8;  // 001FBEE5 lea eax, [eax+eax*8]
    return Jump(c, R32(c.eax * 4 + 0x830C40u));  // 001FBEE8 jmp [eax*4+0x830C40]
}

// Scr_QueueAnimEndNotify (001FDDA0): queues an anim end notify for the script anim edi: a 20-byte node (SmallHeap_Alloc) with its owner (+8) and the hash of "end" (Com_HashKeyNoCase) linked at the tail of the list 0x8DD200 (count 0x8DD1F8); marks the anim notified (+0x10)
void Scr_QueueAnimEndNotify(X86Context& c) {
    c.ecx = R32(0x95F56Cu);  // 001FDDA0 mov ecx, [0x0095F56C]
    Push(c, c.esi);  // 001FDDA6 push esi
    Push(c, 0x0u);  // 001FDDA7 push 0x00
    Push(c, 0x14u);  // 001FDDA9 push 0x14
    CallAt(c, 0x00044850, 0x001FDDB0);  // 001FDDAB call 0x00044850
    c.esi = c.eax;  // 001FDDB0 mov esi, eax
    if (c.esi != 0) {  // 001FDDB4 jz 0x001FDDDF
        c.edx = R32(c.edi + 0x18u);  // 001FDDB6 mov edx, [edi+0x18]
        Push(c, c.ebx);  // 001FDDB9 push ebx
        c.ebx = R32(c.edi + 0x8u);  // 001FDDBA mov ebx, [edi+0x08]
        CallAt(c, 0x00292FE0, 0x001FDDC2);  // 001FDDBD call 0x00292FE0
        W32(c.esi + 0xCu, c.ebx);  // 001FDDC2 mov [esi+0x0C], ebx
        W32(c.esi, 0x0u);  // 001FDDC5 mov dword ptr [esi], 0x00
        W32(c.esi + 0x4u, 0x0u);  // 001FDDCB mov dword ptr [esi+0x04], 0x00
        W32(c.esi + 0x8u, c.eax);  // 001FDDD2 mov [esi+0x08], eax
        W32(c.esi + 0x10u, 0x0u);  // 001FDDD5 mov dword ptr [esi+0x10], 0x00
        c.ebx = Pop(c);  // 001FDDDC pop ebx
        goto loc_001FDDE1;  // 001FDDDD jmp 0x001FDDE1
    }
    c.esi = 0u;  // 001FDDDF xor esi, esi
loc_001FDDE1:
    W32(c.esi, 0x8DD200u);  // 001FDDE1 mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 001FDDE7 mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 001FDDEC mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 001FDDEF mov [eax], esi
    c.eax = R32(0x8DD1F8u);  // 001FDDF1 mov eax, [0x008DD1F8]
    c.eax = c.eax + 1u;  // 001FDDF6 inc eax
    W32(0x8DD204u, c.esi);  // 001FDDF7 mov [0x008DD204], esi
    W32(0x8DD1F8u, c.eax);  // 001FDDFD mov [0x008DD1F8], eax
    W8(c.edi + 0x10u, uint8_t(0x1u));  // 001FDE02 mov byte ptr [edi+0x10], 0x01
    c.esi = Pop(c);  // 001FDE06 pop esi
    return Ret(c);  // 001FDE07 ret
}

// Actor_ComputeShotDir (001FF2E0): an actor's shot direction (esi+0..8): the target point (eax) less the muzzle (esi+0x24), normalized when its length is not 0
void Actor_ComputeShotDir(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 001FF2E0 push ecx
    LoadSS(c, 0, R32(c.eax));  // 001FF2E1 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x24u);  // 001FF2E5 subss xmm0, [esi+0x24]
    W32(c.esi, c.xmm[0].u[0]);  // 001FF2EA movss [esi], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 001FF2EE movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x28u);  // 001FF2F3 subss xmm0, [esi+0x28]
    LoadSS(c, 2, R32(c.esi));  // 001FF2F8 movss xmm2, dword ptr [esi]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 001FF2FC movss [esi+0x04], xmm0
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 001FF301 movss xmm1, dword ptr [esi+0x04]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 001FF306 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x2Cu);  // 001FF30B subss xmm0, [esi+0x2C]
    c.xmm[3] = c.xmm[2];  // 001FF310 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 001FF313 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 001FF317 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 001FF31A mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 001FF31E movaps xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 001FF321 addss xmm3, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001FF325 mulss xmm1, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 001FF329 addss xmm3, xmm1
    W32(c.esp, c.xmm[3].u[0]);  // 001FF32D movss [esp], xmm3
    x87_push(c, double(F(c.esp)));  // 001FF332 fld [esp]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 001FF335 movss [esi+0x08], xmm0
    CallAt(c, 0x0033ACF4, 0x001FF33F);  // 001FF33A call 0x0033ACF4
    FstpF(c, c.esp);  // 001FF33F fstp [esp]
    x87_push(c, double(F(c.esp)));  // 001FF342 fld [esp]
    FstpF(c, c.esp);  // 001FF345 fstp [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 001FF348 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp)));  // 001FF34E fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001FF351 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001FF353 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 001FF355 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001FF359 jnp 0x001FF390
        LoadSS(c, 0, R32(0x83EB20u));  // 001FF35B movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp);  // 001FF363 divss xmm0, [esp]
        LoadSS(c, 1, R32(c.esi));  // 001FF368 movss xmm1, dword ptr [esi]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001FF36C mulss xmm1, xmm0
        W32(c.esi, c.xmm[1].u[0]);  // 001FF370 movss [esi], xmm1
        LoadSS(c, 1, R32(c.esi + 0x4u));  // 001FF374 movss xmm1, dword ptr [esi+0x04]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001FF379 mulss xmm1, xmm0
        W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 001FF37D movss [esi+0x04], xmm1
        LoadSS(c, 1, R32(c.esi + 0x8u));  // 001FF382 movss xmm1, dword ptr [esi+0x08]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 001FF387 mulss xmm1, xmm0
        W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 001FF38B movss [esi+0x08], xmm1
    }
    c.ecx = Pop(c);  // 001FF390 pop ecx
    return Ret(c);  // 001FF391 ret
}

// StaticInit_g_actorMins (00377BC0): static init: the actor box mins (a, a, 0, a from 0x83EF14) at 0x98A560; xmm0 the vector
void StaticInit_g_actorMins(X86Context& c) {
    Push(c, c.ebp);  // 00377BC0 push ebp
    c.ebp = c.esp;  // 00377BC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00377BC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00377BC6 sub esp, 0x10
    LoadSS(c, 0, R32(0x83EF14u));  // 00377BC9 movss xmm0, dword ptr [0x0083EF14]
    c.xmm[1] = X86Xmm{};  // 00377BD1 xorps xmm1, xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00377BD4 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00377BDA movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00377BE0 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00377BE6 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00377BEB movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x98A560u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00377BEF movaps [0x0098A560], xmm0
    c.esp = c.ebp;  // 00377BF6 mov esp, ebp
    c.ebp = Pop(c);  // 00377BF8 pop ebp
    return Ret(c);  // 00377BF9 ret
}

// StaticInit_g_actorMaxs (00377C00): static init: the actor box maxs (a, a, b, a from 0x83EF10 and 0x83ECDC) at 0x98A550; xmm0 the vector
void StaticInit_g_actorMaxs(X86Context& c) {
    Push(c, c.ebp);  // 00377C00 push ebp
    c.ebp = c.esp;  // 00377C01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00377C03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00377C06 sub esp, 0x10
    LoadSS(c, 0, R32(0x83EF10u));  // 00377C09 movss xmm0, dword ptr [0x0083EF10]
    LoadSS(c, 1, R32(0x83ECDCu));  // 00377C11 movss xmm1, dword ptr [0x0083ECDC]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00377C19 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00377C1F movss [esp+0x08], xmm1
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00377C25 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 00377C2B movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00377C30 movaps xmm0, [esp]
    { uint32_t ea = (uint32_t)(0x98A550u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00377C34 movaps [0x0098A550], xmm0
    c.esp = c.ebp;  // 00377C3B mov esp, ebp
    c.ebp = Pop(c);  // 00377C3D pop ebp
    return Ret(c);  // 00377C3E ret
}
}  // namespace decomp

DECOMP_FUNC(001FB340) { decomp::Actor_DefaultResume(ctx); }
DECOMP_FUNC(001FB360) { decomp::Actor_DefaultSuspend(ctx); }
DECOMP_FUNC(001FB470) { decomp::BadPlace_ResetTable(ctx); }
DECOMP_FUNC(001FBED0) { decomp::Actor_Touch(ctx); }
DECOMP_FUNC(001FDDA0) { decomp::Scr_QueueAnimEndNotify(ctx); }
DECOMP_FUNC(001FF2E0) { decomp::Actor_ComputeShotDir(ctx); }
DECOMP_FUNC(00377BC0) { decomp::StaticInit_g_actorMins(ctx); }
DECOMP_FUNC(00377C00) { decomp::StaticInit_g_actorMaxs(ctx); }
// ---- a1 round 2 ----
// Agent 1, round 2: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// ScrPathNode_SetTargetname (00015ED0): a path node's (handle: table 0x95F4F4, 0x80 bytes each) targetname (+0x30) set from the string argument, through the field callback 0x8D20E8 when one is set; the argument then released
void ScrPathNode_SetTargetname(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 00015ED0 mov edx, [esp+0x04]
    if ((c.edx & 0xFFFF) == 0) goto loc_00015F40;  // 00015ED7 jz 0x00015F40
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_00015F40;  // 00015EDE jz 0x00015F40
    c.ecx = R32(0x95F4F4u);  // 00015EE0 mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 00015EE6 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 00015EE8 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 00015EEB shr ax, 0x09
    c.eax = c.eax - 1u;  // 00015EEF dec eax
    c.eax = (c.eax & 0xFFFF);  // 00015EF0 movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 00015EF3 mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_00015F40;  // 00015EF9 jz 0x00015F40
    c.eax = c.edx;  // 00015EFB mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 00015EFD and eax, 0x1FF
    Push(c, c.esi);  // 00015F02 push esi
    c.esi = R32(c.ecx + 0x10u);  // 00015F03 mov esi, [ecx+0x10]
    c.eax = c.eax << 7u;  // 00015F06 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 00015F09 add eax, esi
    ua = c.eax;
    c.esi = Pop(c);  // 00015F0B pop esi
    if (ua == 0) goto loc_00015F40;  // 00015F0C jz 0x00015F40
    if (c.edx == 0xFFFFFFFFu) goto loc_00015F40;  // 00015F11 jz 0x00015F40
    c.ecx = R32(0x8D20E8u);  // 00015F13 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 00015F1B jz 0x00015F33
        c.edx = c.esp + 0x8u;  // 00015F1D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00015F21 push edx
        Push(c, 0x30u);  // 00015F22 push 0x30
        Push(c, c.eax);  // 00015F24 push eax
        CallAt(c, c.ecx, 0x00015F27);  // 00015F25 call ecx
        c.esp = c.esp + 0xCu;  // 00015F27 add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 00015F2A lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 00015F2E jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 00015F33 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00015F37 push ecx
    c.ecx = c.eax + 0x30u;  // 00015F38 lea ecx, [eax+0x30]
    CallAt(c, 0x0011D600, 0x00015F40);  // 00015F3B call 0x0011D600
loc_00015F40:
    c.ecx = c.esp + 0x8u;  // 00015F40 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00015F44 jmp 0x0011D640
}

// ScrPathNode_SetTarget (00016010): a path node's target string set from the string argument (through the field callback 0x8D20E8 when set); the argument then released
void ScrPathNode_SetTarget(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 00016010 mov edx, [esp+0x04]
    if ((c.edx & 0xFFFF) == 0) goto loc_00016080;  // 00016017 jz 0x00016080
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_00016080;  // 0001601E jz 0x00016080
    c.ecx = R32(0x95F4F4u);  // 00016020 mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 00016026 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 00016028 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 0001602B shr ax, 0x09
    c.eax = c.eax - 1u;  // 0001602F dec eax
    c.eax = (c.eax & 0xFFFF);  // 00016030 movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 00016033 mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_00016080;  // 00016039 jz 0x00016080
    c.eax = c.edx;  // 0001603B mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 0001603D and eax, 0x1FF
    Push(c, c.esi);  // 00016042 push esi
    c.esi = R32(c.ecx + 0x10u);  // 00016043 mov esi, [ecx+0x10]
    c.eax = c.eax << 7u;  // 00016046 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 00016049 add eax, esi
    ua = c.eax;
    c.esi = Pop(c);  // 0001604B pop esi
    if (ua == 0) goto loc_00016080;  // 0001604C jz 0x00016080
    if (c.edx == 0xFFFFFFFFu) goto loc_00016080;  // 00016051 jz 0x00016080
    c.ecx = R32(0x8D20E8u);  // 00016053 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001605B jz 0x00016073
        c.edx = c.esp + 0x8u;  // 0001605D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00016061 push edx
        Push(c, 0x38u);  // 00016062 push 0x38
        Push(c, c.eax);  // 00016064 push eax
        CallAt(c, c.ecx, 0x00016067);  // 00016065 call ecx
        c.esp = c.esp + 0xCu;  // 00016067 add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 0001606A lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 0001606E jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 00016073 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00016077 push ecx
    c.ecx = c.eax + 0x38u;  // 00016078 lea ecx, [eax+0x38]
    CallAt(c, 0x0011D600, 0x00016080);  // 0001607B call 0x0011D600
loc_00016080:
    c.ecx = c.esp + 0x8u;  // 00016080 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00016084 jmp 0x0011D640
}

// ScrPathNode_SetAnimscript (00016150): a path node's animscript string set from the string argument (through the field callback 0x8D20E8 when set); the argument then released
void ScrPathNode_SetAnimscript(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 00016150 mov edx, [esp+0x04]
    if ((c.edx & 0xFFFF) == 0) goto loc_000161C0;  // 00016157 jz 0x000161C0
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_000161C0;  // 0001615E jz 0x000161C0
    c.ecx = R32(0x95F4F4u);  // 00016160 mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 00016166 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 00016168 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 0001616B shr ax, 0x09
    c.eax = c.eax - 1u;  // 0001616F dec eax
    c.eax = (c.eax & 0xFFFF);  // 00016170 movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 00016173 mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_000161C0;  // 00016179 jz 0x000161C0
    c.eax = c.edx;  // 0001617B mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 0001617D and eax, 0x1FF
    Push(c, c.esi);  // 00016182 push esi
    c.esi = R32(c.ecx + 0x10u);  // 00016183 mov esi, [ecx+0x10]
    c.eax = c.eax << 7u;  // 00016186 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 00016189 add eax, esi
    ua = c.eax;
    c.esi = Pop(c);  // 0001618B pop esi
    if (ua == 0) goto loc_000161C0;  // 0001618C jz 0x000161C0
    if (c.edx == 0xFFFFFFFFu) goto loc_000161C0;  // 00016191 jz 0x000161C0
    c.ecx = R32(0x8D20E8u);  // 00016193 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001619B jz 0x000161B3
        c.edx = c.esp + 0x8u;  // 0001619D lea edx, [esp+0x08]
        Push(c, c.edx);  // 000161A1 push edx
        Push(c, 0x3Cu);  // 000161A2 push 0x3C
        Push(c, c.eax);  // 000161A4 push eax
        CallAt(c, c.ecx, 0x000161A7);  // 000161A5 call ecx
        c.esp = c.esp + 0xCu;  // 000161A7 add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 000161AA lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 000161AE jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 000161B3 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 000161B7 push ecx
    c.ecx = c.eax + 0x3Cu;  // 000161B8 lea ecx, [eax+0x3C]
    CallAt(c, 0x0011D600, 0x000161C0);  // 000161BB call 0x0011D600
loc_000161C0:
    c.ecx = c.esp + 0x8u;  // 000161C0 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 000161C4 jmp 0x0011D640
}

// ScrPathNode_SetScriptNoteworthy (00016290): a path node's script_noteworthy string set from the string argument (through the field callback 0x8D20E8 when set); the argument then released
void ScrPathNode_SetScriptNoteworthy(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 00016290 mov edx, [esp+0x04]
    if ((c.edx & 0xFFFF) == 0) goto loc_00016300;  // 00016297 jz 0x00016300
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_00016300;  // 0001629E jz 0x00016300
    c.ecx = R32(0x95F4F4u);  // 000162A0 mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 000162A6 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 000162A8 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 000162AB shr ax, 0x09
    c.eax = c.eax - 1u;  // 000162AF dec eax
    c.eax = (c.eax & 0xFFFF);  // 000162B0 movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 000162B3 mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_00016300;  // 000162B9 jz 0x00016300
    c.eax = c.edx;  // 000162BB mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 000162BD and eax, 0x1FF
    Push(c, c.esi);  // 000162C2 push esi
    c.esi = R32(c.ecx + 0x10u);  // 000162C3 mov esi, [ecx+0x10]
    c.eax = c.eax << 7u;  // 000162C6 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 000162C9 add eax, esi
    ua = c.eax;
    c.esi = Pop(c);  // 000162CB pop esi
    if (ua == 0) goto loc_00016300;  // 000162CC jz 0x00016300
    if (c.edx == 0xFFFFFFFFu) goto loc_00016300;  // 000162D1 jz 0x00016300
    c.ecx = R32(0x8D20E8u);  // 000162D3 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000162DB jz 0x000162F3
        c.edx = c.esp + 0x8u;  // 000162DD lea edx, [esp+0x08]
        Push(c, c.edx);  // 000162E1 push edx
        Push(c, 0x34u);  // 000162E2 push 0x34
        Push(c, c.eax);  // 000162E4 push eax
        CallAt(c, c.ecx, 0x000162E7);  // 000162E5 call ecx
        c.esp = c.esp + 0xCu;  // 000162E7 add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 000162EA lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 000162EE jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 000162F3 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 000162F7 push ecx
    c.ecx = c.eax + 0x34u;  // 000162F8 lea ecx, [eax+0x34]
    CallAt(c, 0x0011D600, 0x00016300);  // 000162FB call 0x0011D600
loc_00016300:
    c.ecx = c.esp + 0x8u;  // 00016300 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 00016304 jmp 0x0011D640
}

// ScrPathNode_SetOrigin (000163D0): a path node's origin set from the vector argument (through the field callback 0x8D20E8 when set)
void ScrPathNode_SetOrigin(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 000163D0 mov edx, [esp+0x04]
    if ((c.edx & 0xFFFF) == 0) goto loc_00016442;  // 000163D7 jz 0x00016442
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_00016442;  // 000163DE jz 0x00016442
    c.ecx = R32(0x95F4F4u);  // 000163E0 mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 000163E6 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 000163E8 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 000163EB shr ax, 0x09
    c.eax = c.eax - 1u;  // 000163EF dec eax
    c.eax = (c.eax & 0xFFFF);  // 000163F0 movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 000163F3 mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_00016442;  // 000163F9 jz 0x00016442
    c.eax = c.edx;  // 000163FB mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 000163FD and eax, 0x1FF
    Push(c, c.esi);  // 00016402 push esi
    c.esi = R32(c.ecx + 0x10u);  // 00016403 mov esi, [ecx+0x10]
    c.eax = c.eax << 7u;  // 00016406 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 00016409 add eax, esi
    ua = c.eax;
    c.esi = Pop(c);  // 0001640B pop esi
    if (ua == 0) goto loc_00016442;  // 0001640C jz 0x00016442
    if (c.edx == 0xFFFFFFFFu) goto loc_00016442;  // 00016411 jz 0x00016442
    c.ecx = R32(0x8D20E8u);  // 00016413 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001641B jz 0x0001642B
        c.edx = c.esp + 0x8u;  // 0001641D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00016421 push edx
        Push(c, 0x44u);  // 00016422 push 0x44
        Push(c, c.eax);  // 00016424 push eax
        CallAt(c, c.ecx, 0x00016427);  // 00016425 call ecx
        c.esp = c.esp + 0xCu;  // 00016427 add esp, 0x0C
        return Ret(c);  // 0001642A ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001642B mov ecx, [esp+0x08]
    c.eax = c.eax + 0x44u;  // 0001642F add eax, 0x44
    W32(c.eax, c.ecx);  // 00016432 mov [eax], ecx
    c.edx = R32(c.esp + 0xCu);  // 00016434 mov edx, [esp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 00016438 mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x10u);  // 0001643B mov ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 0001643F mov [eax+0x08], ecx
loc_00016442:
    return Ret(c);  // 00016442 ret
}

// ScrPathNode_SetRadius (00016690): a path node's radius (+0x54) set (through the field callback 0x8D20E8 when set)
void ScrPathNode_SetRadius(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 00016690 mov edx, [esp+0x04]
    if ((c.edx & 0xFFFF) == 0) goto loc_000166F6;  // 00016697 jz 0x000166F6
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_000166F6;  // 0001669E jz 0x000166F6
    c.ecx = R32(0x95F4F4u);  // 000166A0 mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 000166A6 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 000166A8 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 000166AB shr ax, 0x09
    c.eax = c.eax - 1u;  // 000166AF dec eax
    c.eax = (c.eax & 0xFFFF);  // 000166B0 movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 000166B3 mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_000166F6;  // 000166B9 jz 0x000166F6
    c.eax = c.edx;  // 000166BB mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 000166BD and eax, 0x1FF
    Push(c, c.esi);  // 000166C2 push esi
    c.esi = R32(c.ecx + 0x10u);  // 000166C3 mov esi, [ecx+0x10]
    c.eax = c.eax << 7u;  // 000166C6 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 000166C9 add eax, esi
    ua = c.eax;
    c.esi = Pop(c);  // 000166CB pop esi
    if (ua == 0) goto loc_000166F6;  // 000166CC jz 0x000166F6
    if (c.edx == 0xFFFFFFFFu) goto loc_000166F6;  // 000166D1 jz 0x000166F6
    c.ecx = R32(0x8D20E8u);  // 000166D3 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000166DB jz 0x000166EB
        c.edx = c.esp + 0x8u;  // 000166DD lea edx, [esp+0x08]
        Push(c, c.edx);  // 000166E1 push edx
        Push(c, 0x54u);  // 000166E2 push 0x54
        Push(c, c.eax);  // 000166E4 push eax
        CallAt(c, c.ecx, 0x000166E7);  // 000166E5 call ecx
        c.esp = c.esp + 0xCu;  // 000166E7 add esp, 0x0C
        return Ret(c);  // 000166EA ret
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 000166EB movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 000166F1 movss [eax+0x54], xmm0
loc_000166F6:
    return Ret(c);  // 000166F6 ret
}

// ScrPathNode_GetRadius (00016700): a path node's radius (+0x54) on the x87 stack (through the field callback 0x8D20E8 when set), else the constant 0x83EAFC
void ScrPathNode_GetRadius(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 00016700 mov edx, [esp+0x04]
    if ((c.edx & 0xFFFF) == 0) goto loc_00016763;  // 00016707 jz 0x00016763
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_00016763;  // 0001670E jz 0x00016763
    c.ecx = R32(0x95F4F4u);  // 00016710 mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 00016716 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 00016718 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 0001671B shr ax, 0x09
    c.eax = c.eax - 1u;  // 0001671F dec eax
    c.eax = (c.eax & 0xFFFF);  // 00016720 movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 00016723 mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_00016763;  // 00016729 jz 0x00016763
    c.eax = c.edx;  // 0001672B mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 0001672D and eax, 0x1FF
    Push(c, c.esi);  // 00016732 push esi
    c.esi = R32(c.ecx + 0x10u);  // 00016733 mov esi, [ecx+0x10]
    c.eax = c.eax << 7u;  // 00016736 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 00016739 add eax, esi
    ua = c.eax;
    c.esi = Pop(c);  // 0001673B pop esi
    if (ua == 0) goto loc_00016763;  // 0001673C jz 0x00016763
    if (c.edx == 0xFFFFFFFFu) goto loc_00016763;  // 00016741 jz 0x00016763
    c.ecx = R32(0x8D20E8u);  // 00016743 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001674B jz 0x0001675F
        c.edx = c.esp + 0x4u;  // 0001674D lea edx, [esp+0x04]
        Push(c, c.edx);  // 00016751 push edx
        Push(c, 0x54u);  // 00016752 push 0x54
        Push(c, c.eax);  // 00016754 push eax
        CallAt(c, c.ecx, 0x00016757);  // 00016755 call ecx
        x87_push(c, double(F(c.esp + 0x10u)));  // 00016757 fld [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001675B add esp, 0x0C
        return Ret(c);  // 0001675E ret
    }
    x87_push(c, double(F(c.eax + 0x54u)));  // 0001675F fld [eax+0x54]
    return Ret(c);  // 00016762 ret
loc_00016763:
    x87_push(c, double(F(0x83EAFCu)));  // 00016763 fld [0x0083EAFC]
    return Ret(c);  // 00016769 ret
}

// ScrPathNode_SetSpawnflags (00016770): a path node's spawnflags set (through the field callback 0x8D20E8 when set)
void ScrPathNode_SetSpawnflags(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 00016770 mov edx, [esp+0x04]
    if ((c.edx & 0xFFFF) == 0) goto loc_000167D4;  // 00016777 jz 0x000167D4
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_000167D4;  // 0001677E jz 0x000167D4
    c.ecx = R32(0x95F4F4u);  // 00016780 mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 00016786 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 00016788 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 0001678B shr ax, 0x09
    c.eax = c.eax - 1u;  // 0001678F dec eax
    c.eax = (c.eax & 0xFFFF);  // 00016790 movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 00016793 mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_000167D4;  // 00016799 jz 0x000167D4
    c.eax = c.edx;  // 0001679B mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 0001679D and eax, 0x1FF
    Push(c, c.esi);  // 000167A2 push esi
    c.esi = R32(c.ecx + 0x10u);  // 000167A3 mov esi, [ecx+0x10]
    c.eax = c.eax << 7u;  // 000167A6 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 000167A9 add eax, esi
    ua = c.eax;
    c.esi = Pop(c);  // 000167AB pop esi
    if (ua == 0) goto loc_000167D4;  // 000167AC jz 0x000167D4
    if (c.edx == 0xFFFFFFFFu) goto loc_000167D4;  // 000167B1 jz 0x000167D4
    c.ecx = R32(0x8D20E8u);  // 000167B3 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000167BB jz 0x000167CB
        c.edx = c.esp + 0x8u;  // 000167BD lea edx, [esp+0x08]
        Push(c, c.edx);  // 000167C1 push edx
        Push(c, 0x2Cu);  // 000167C2 push 0x2C
        Push(c, c.eax);  // 000167C4 push eax
        CallAt(c, c.ecx, 0x000167C7);  // 000167C5 call ecx
        c.esp = c.esp + 0xCu;  // 000167C7 add esp, 0x0C
        return Ret(c);  // 000167CA ret
    }
    SetLow16(c.ecx, uint32_t(R16(c.esp + 0x8u)));  // 000167CB mov cx, word ptr [esp+0x08]
    W16(c.eax + 0x2Cu, uint16_t((c.ecx & 0xFFFF)));  // 000167D0 mov word ptr [eax+0x2C], cx
loc_000167D4:
    return Ret(c);  // 000167D4 ret
}

// ScrPathNode_GetSpawnflags (000167E0): a path node's 16-bit spawnflags (+0x2C) in ax (through the field callback 0x8D20E8 when set), else 0
void ScrPathNode_GetSpawnflags(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 000167E0 mov edx, [esp+0x04]
    if ((c.edx & 0xFFFF) == 0) goto loc_00016845;  // 000167E7 jz 0x00016845
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_00016845;  // 000167EE jz 0x00016845
    c.ecx = R32(0x95F4F4u);  // 000167F0 mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 000167F6 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 000167F8 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 000167FB shr ax, 0x09
    c.eax = c.eax - 1u;  // 000167FF dec eax
    c.eax = (c.eax & 0xFFFF);  // 00016800 movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 00016803 mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_00016845;  // 00016809 jz 0x00016845
    c.eax = c.edx;  // 0001680B mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 0001680D and eax, 0x1FF
    Push(c, c.esi);  // 00016812 push esi
    c.esi = R32(c.ecx + 0x10u);  // 00016813 mov esi, [ecx+0x10]
    c.eax = c.eax << 7u;  // 00016816 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 00016819 add eax, esi
    ua = c.eax;
    c.esi = Pop(c);  // 0001681B pop esi
    if (ua == 0) goto loc_00016845;  // 0001681C jz 0x00016845
    if (c.edx == 0xFFFFFFFFu) goto loc_00016845;  // 00016821 jz 0x00016845
    c.ecx = R32(0x8D20E8u);  // 00016823 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 0001682B jz 0x00016840
        c.edx = c.esp + 0x4u;  // 0001682D lea edx, [esp+0x04]
        Push(c, c.edx);  // 00016831 push edx
        Push(c, 0x2Cu);  // 00016832 push 0x2C
        Push(c, c.eax);  // 00016834 push eax
        CallAt(c, c.ecx, 0x00016837);  // 00016835 call ecx
        SetLow16(c.eax, uint32_t(R16(c.esp + 0x10u)));  // 00016837 mov ax, word ptr [esp+0x10]
        c.esp = c.esp + 0xCu;  // 0001683C add esp, 0x0C
        return Ret(c);  // 0001683F ret
    }
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x2Cu)));  // 00016840 mov ax, word ptr [eax+0x2C]
    return Ret(c);  // 00016844 ret
loc_00016845:
    SetLow16(c.eax, 0u);  // 00016845 xor ax, ax
    return Ret(c);  // 00016848 ret
}

// ScrPathNode_SetType (00016850): a path node's type string set from the string argument (through the field callback 0x8D20E8 when set); the argument then released
void ScrPathNode_SetType(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 00016850 mov edx, [esp+0x04]
    if ((c.edx & 0xFFFF) == 0) goto loc_000168C0;  // 00016857 jz 0x000168C0
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_000168C0;  // 0001685E jz 0x000168C0
    c.ecx = R32(0x95F4F4u);  // 00016860 mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 00016866 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 00016868 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 0001686B shr ax, 0x09
    c.eax = c.eax - 1u;  // 0001686F dec eax
    c.eax = (c.eax & 0xFFFF);  // 00016870 movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 00016873 mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_000168C0;  // 00016879 jz 0x000168C0
    c.eax = c.edx;  // 0001687B mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 0001687D and eax, 0x1FF
    Push(c, c.esi);  // 00016882 push esi
    c.esi = R32(c.ecx + 0x10u);  // 00016883 mov esi, [ecx+0x10]
    c.eax = c.eax << 7u;  // 00016886 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 00016889 add eax, esi
    ua = c.eax;
    c.esi = Pop(c);  // 0001688B pop esi
    if (ua == 0) goto loc_000168C0;  // 0001688C jz 0x000168C0
    if (c.edx == 0xFFFFFFFFu) goto loc_000168C0;  // 00016891 jz 0x000168C0
    c.ecx = R32(0x8D216Cu);  // 00016893 mov ecx, [0x008D216C]
    if (c.ecx != 0) {  // 0001689B jz 0x000168B3
        c.edx = c.esp + 0x8u;  // 0001689D lea edx, [esp+0x08]
        Push(c, c.edx);  // 000168A1 push edx
        Push(c, 0x28u);  // 000168A2 push 0x28
        Push(c, c.eax);  // 000168A4 push eax
        CallAt(c, c.ecx, 0x000168A7);  // 000168A5 call ecx
        c.esp = c.esp + 0xCu;  // 000168A7 add esp, 0x0C
        c.ecx = c.esp + 0x8u;  // 000168AA lea ecx, [esp+0x08]
        return Jump(c, 0x0011D640);  // 000168AE jmp 0x0011D640
    }
    c.ecx = c.esp + 0x8u;  // 000168B3 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 000168B7 push ecx
    c.ecx = c.eax + 0x28u;  // 000168B8 lea ecx, [eax+0x28]
    CallAt(c, 0x0011D600, 0x000168C0);  // 000168BB call 0x0011D600
loc_000168C0:
    c.ecx = c.esp + 0x8u;  // 000168C0 lea ecx, [esp+0x08]
    return Jump(c, 0x0011D640);  // 000168C4 jmp 0x0011D640
}

}  // namespace
}  // namespace
DECOMP_FUNC(00015ED0) { decomp::ScrPathNode_SetTargetname(ctx); }
DECOMP_FUNC(00016010) { decomp::ScrPathNode_SetTarget(ctx); }
DECOMP_FUNC(00016150) { decomp::ScrPathNode_SetAnimscript(ctx); }
DECOMP_FUNC(00016290) { decomp::ScrPathNode_SetScriptNoteworthy(ctx); }
DECOMP_FUNC(000163D0) { decomp::ScrPathNode_SetOrigin(ctx); }
DECOMP_FUNC(00016690) { decomp::ScrPathNode_SetRadius(ctx); }
DECOMP_FUNC(00016700) { decomp::ScrPathNode_GetRadius(ctx); }
DECOMP_FUNC(00016770) { decomp::ScrPathNode_SetSpawnflags(ctx); }
DECOMP_FUNC(000167E0) { decomp::ScrPathNode_GetSpawnflags(ctx); }
DECOMP_FUNC(00016850) { decomp::ScrPathNode_SetType(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: actor states (grenade, exposed reacquire), goals, orientation, point events and triggers.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r3.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Actor_Grenade_Combat (00205010): the grenade state's combat think: stands (Actor_AnimStationary) and waits out the reaction time
void Actor_Grenade_Combat(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x4u);  // 00205010 mov eax, [ecx+0x04]
    c.edx = R32(c.eax + 0x3Cu);  // 00205013 mov edx, [eax+0x3C]
    ua = c.edx;
    Push(c, c.esi);  // 00205018 push esi
    if (ua == 0) {  // 00205019 jnz 0x00205051
        W32(c.ecx + 0x28u, 0x25Au);  // 0020501B mov dword ptr [ecx+0x28], 0x25A
        c.edx = R32(0x98540Cu);  // 00205022 mov edx, [0x0098540C]
        c.edx = c.edx + 1u;  // 00205028 inc edx
        W32(c.ecx + 0x2Cu, c.edx);  // 00205029 mov [ecx+0x2C], edx
        c.eax = R32(0x98540Cu);  // 0020502C mov eax, [0x0098540C]
        c.eax = c.eax + 0x1F5u;  // 00205031 add eax, 0x1F5
        W32(c.ecx + 0x34u, c.eax);  // 00205036 mov [ecx+0x34], eax
        c.esi = 0x987BC8u;  // 00205039 mov esi, 0x987BC8
        c.eax = c.ecx;  // 0020503E mov eax, ecx
        W32(c.ecx + 0x12Cu, 0x1u);  // 00205040 mov dword ptr [ecx+0x12C], 0x01
        CallAt(c, 0x00203DE0, 0x0020504F);  // 0020504A call 0x00203DE0
        c.esi = Pop(c);  // 0020504F pop esi
        return Ret(c);  // 00205050 ret
    }
    c.esi = R32(c.ecx + 0x1390u);  // 00205051 mov esi, [ecx+0x1390]
    ua = c.esi;
    W32(c.ecx + 0x12Cu, 0x3u);  // 00205059 mov dword ptr [ecx+0x12C], 0x03
    if (ua == 0) goto loc_002050FD;  // 00205063 jz 0x002050FD
    c.edx = R32(c.esi + 0x240u);  // 00205069 mov edx, [esi+0x240]
    if (c.edx == 0) goto loc_0020511A;  // 00205071 jz 0x0020511A
    LoadSS(c, 1, R32(c.edx + 0x2A0u));  // 00205077 movss xmm1, dword ptr [edx+0x2A0]
    c.xmm[0] = X86Xmm{};  // 0020507F xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00205085 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002050FD;  // 00205089 jp 0x002050FD
    LoadSS(c, 1, R32(c.edx + 0x2A4u));  // 0020508B movss xmm1, dword ptr [edx+0x2A4]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00205096 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002050FD;  // 0020509A jp 0x002050FD
    if (c.edx == 0) goto loc_0020511A;  // 0020509E jz 0x0020511A
    c.eax = R32(c.ecx);  // 002050A0 mov eax, [ecx]
    if (R32(c.edx + 0x1390u) != c.eax) goto loc_0020511A;  // 002050A8 jnz 0x0020511A
    LoadSS(c, 1, R32(c.esi + 0x144u));  // 002050AA movss xmm1, dword ptr [esi+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x144u);  // 002050B2 subss xmm1, [eax+0x144]
    LoadSS(c, 0, R32(c.esi + 0x140u));  // 002050BA movss xmm0, dword ptr [esi+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);  // 002050C2 subss xmm0, [eax+0x140]
    c.xmm[2] = c.xmm[1];  // 002050CA movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002050CD mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002050D1 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 002050D4 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EE3Cu));  // 002050D8 movss xmm0, dword ptr [0x0083EE3C]
    c.xmm[2].f[0] = c.xmm[2].f[0] + c.xmm[1].f[0];  // 002050E0 addss xmm2, xmm1
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_0020511A;  // 002050E7 jnbe 0x0020511A
    W32(c.edx + 0x1390u, 0x0u);  // 002050E9 mov dword ptr [edx+0x1390], 0x00
    W32(c.ecx + 0x1390u, 0x0u);  // 002050F3 mov dword ptr [ecx+0x1390], 0x00
loc_002050FD:
    W32(c.ecx + 0x254u, 0x987A98u);  // 002050FD mov dword ptr [ecx+0x254], 0x987A98
    W32(c.ecx + 0x27Cu, 0x4u);  // 00205107 mov dword ptr [ecx+0x27C], 0x04
    W8(c.ecx + 0x285u, uint8_t(0x0u));  // 00205111 mov byte ptr [ecx+0x285], 0x00
    c.esi = Pop(c);  // 00205118 pop esi
    return Ret(c);  // 00205119 ret
loc_0020511A:
    c.esi = 0x987A98u;  // 0020511A mov esi, 0x987A98
    c.eax = c.ecx;  // 0020511F mov eax, ecx
    CallAt(c, 0x00203DE0, 0x00205126);  // 00205121 call 0x00203DE0
    c.esi = Pop(c);  // 00205126 pop esi
    return Ret(c);  // 00205127 ret
}

// Actor_ClampShotDirToCone (00205160): clamps an actor's shot direction to the cone of its aim limit, rotating it back toward the forward axis
void Actor_ClampShotDirToCone(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x1Cu;  // 00205160 sub esp, 0x1C
    x87_push(c, double(F(c.esi + 0x38u)));  // 00205163 fld [esi+0x38]
    Push(c, c.ebx);  // 00205166 push ebx
    { uint32_t ea = (uint32_t)(c.esi + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00205167 fmul [esi+0x08]
    c.ebx = c.esi + 0x30u;  // 0020516A lea ebx, [esi+0x30]
    x87_push(c, double(F(c.esi + 0x34u)));  // 0020516D fld [esi+0x34]
    { uint32_t ea = (uint32_t)(c.esi + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00205170 fmul [esi+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00205173 faddp st1, st0
    x87_push(c, double(F(c.ebx)));  // 00205175 fld [ebx]
    { uint32_t ea = (uint32_t)(c.esi); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00205177 fmul [esi]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, (d + s)); x87_pop(c); }  // 00205179 faddp st1, st0
    FstpF(c, c.esp + 0x4u);  // 0020517B fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 0020517F fld [esp+0x04]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00205183 fabs
    FstpF(c, c.esp + 0x4u);  // 00205185 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00205189 fld [esp+0x04]
    x87_push(c, double(F(0x83F024u)));  // 0020518D fld [0x0083F024]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00205193 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00205195 fstp st0
    if (da > db) {  // 00205197 jbe 0x002052B2
        LoadSS(c, 0, R32(c.esi + 0x8u));  // 0020519D movss xmm0, dword ptr [esi+0x08]
        LoadSS(c, 1, R32(c.ebx + 0x8u));  // 002051A2 movss xmm1, dword ptr [ebx+0x08]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esi + 0x4u);  // 002051A7 mulss xmm1, [esi+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.ebx + 0x4u);  // 002051AC mulss xmm0, [ebx+0x04]
        LoadSS(c, 2, R32(c.ebx));  // 002051B1 movss xmm2, dword ptr [ebx]
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esi + 0x8u);  // 002051B5 mulss xmm2, [esi+0x08]
        LoadSS(c, 3, R32(c.esi));  // 002051BA movss xmm3, dword ptr [esi]
        c.xmm[3].f[0] = c.xmm[3].f[0] * F(c.ebx + 0x4u);  // 002051BE mulss xmm3, [ebx+0x04]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002051C3 subss xmm0, xmm1
        LoadSS(c, 1, R32(c.esi));  // 002051C7 movss xmm1, dword ptr [esi]
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.ebx + 0x8u);  // 002051CB mulss xmm1, [ebx+0x08]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002051D0 subss xmm1, xmm2
        LoadSS(c, 2, R32(c.ebx));  // 002051D4 movss xmm2, dword ptr [ebx]
        c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esi + 0x4u);  // 002051D8 mulss xmm2, [esi+0x04]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 002051DD subss xmm2, xmm3
        c.xmm[3] = c.xmm[2];  // 002051E1 movaps xmm3, xmm2
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 002051E4 mulss xmm3, xmm2
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002051E8 movss [esp+0x10], xmm2
        c.xmm[2] = c.xmm[1];  // 002051EE movaps xmm2, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002051F1 mulss xmm2, xmm1
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002051F5 movss [esp+0x0C], xmm1
        c.xmm[1] = c.xmm[0];  // 002051FB movaps xmm1, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];  // 002051FE addss xmm3, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00205202 mulss xmm1, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 00205206 addss xmm3, xmm1
        W32(c.esp + 0x4u, c.xmm[3].u[0]);  // 0020520A movss [esp+0x04], xmm3
        x87_push(c, double(F(c.esp + 0x4u)));  // 00205210 fld [esp+0x04]
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00205214 movss [esp+0x08], xmm0
        CallAt(c, 0x0033ACF4, 0x0020521F);  // 0020521A call 0x0033ACF4
        FstpF(c, c.esp + 0x4u);  // 0020521F fstp [esp+0x04]
        x87_push(c, double(F(c.esp + 0x4u)));  // 00205223 fld [esp+0x04]
        FstpF(c, c.esp + 0x4u);  // 00205227 fstp [esp+0x04]
        x87_push(c, double(F(0x83EAFCu)));  // 0020522B fld [0x0083EAFC]
        x87_push(c, double(F(c.esp + 0x4u)));  // 00205231 fld [esp+0x04]
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00205235 fucomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00205237 fstp st0
        SetHigh8(c.eax, LahfOf(da, db));  // 00205239 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0020523D jnp 0x0020527C
            LoadSS(c, 0, R32(0x83EB20u));  // 0020523F movss xmm0, dword ptr [0x0083EB20]
            c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x4u);  // 00205247 divss xmm0, [esp+0x04]
            c.xmm[1] = c.xmm[0];  // 0020524D movaps xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x8u);  // 00205250 mulss xmm1, [esp+0x08]
            W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00205256 movss [esp+0x08], xmm1
            LoadSS(c, 1, R32(c.esp + 0xCu));  // 0020525C movss xmm1, dword ptr [esp+0x0C]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00205262 mulss xmm1, xmm0
            W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 00205266 movss [esp+0x0C], xmm1
            LoadSS(c, 1, R32(c.esp + 0x10u));  // 0020526C movss xmm1, dword ptr [esp+0x10]
            c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00205272 mulss xmm1, xmm0
            W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00205276 movss [esp+0x10], xmm1
        }
        c.eax = c.esp + 0x14u;  // 0020527C lea eax, [esp+0x14]
        Push(c, 0x41700000u);  // 00205280 push 0x41700000
        Push(c, c.eax);  // 00205285 push eax
        c.eax = c.esp + 0x10u;  // 00205286 lea eax, [esp+0x10]
        CallAt(c, 0x002A2C80, 0x0020528F);  // 0020528A call 0x002A2C80
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0020528F movss xmm0, dword ptr [esp+0x1C]
        W32(c.esi, c.xmm[0].u[0]);  // 00205295 movss [esi], xmm0
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 00205299 movss xmm0, dword ptr [esp+0x20]
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 0020529F movss [esi+0x04], xmm0
        LoadSS(c, 0, R32(c.esp + 0x24u));  // 002052A4 movss xmm0, dword ptr [esp+0x24]
        c.esp = c.esp + 0x8u;  // 002052AA add esp, 0x08
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002052AD movss [esi+0x08], xmm0
    }
    c.ebx = Pop(c);  // 002052B2 pop ebx
    c.esp = c.esp + 0x1Cu;  // 002052B3 add esp, 0x1C
    return Ret(c);  // 002052B6 ret
}

// Actor_ApplySpawnTemplate (002065B0): applies a spawn template to a new actor: its name, weapon (by name hash, random among the choices), model and links it
void Actor_ApplySpawnTemplate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002065B0 push ecx
    c.eax = R32(c.ebx + 0x4u);  // 002065B1 mov eax, [ebx+0x04]
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 002065B4 sub eax, 0x00
    Push(c, c.ebp);  // 002065B7 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002065B8 mov ebp, [esp+0x0C]
    c.ecx = R32(c.ebp + 0x4u);  // 002065BC mov ecx, [ebp+0x04]
    Push(c, c.edi);  // 002065BF push edi
    c.edi = R32(c.ebp);  // 002065C0 mov edi, [ebp]
    W32(c.esp + 0x8u, c.edi);  // 002065C3 mov [esp+0x08], edi
    if (ua != ub) {  // 002065C7 jz 0x002065E1
        c.eax = c.eax - 1u;  // 002065C9 dec eax
        if (c.eax != 0) {  // 002065CA jz 0x002065D8
            c.eax = c.eax - 1u;  // 002065CC dec eax
            if (c.eax != 0) goto loc_002065E8;  // 002065CD jnz 0x002065E8
            W32(c.ecx + 0x4u, 0x3u);  // 002065CF mov dword ptr [ecx+0x04], 0x03
            goto loc_002065E8;  // 002065D6 jmp 0x002065E8
        }
        W32(c.ecx + 0x4u, 0x2u);  // 002065D8 mov dword ptr [ecx+0x04], 0x02
        goto loc_002065E8;  // 002065DF jmp 0x002065E8
    }
    W32(c.ecx + 0x4u, 0x1u);  // 002065E1 mov dword ptr [ecx+0x04], 0x01
loc_002065E8:
    c.eax = R32(c.ebx + 0x8u);  // 002065E8 mov eax, [ebx+0x08]
    W32(c.ebp + 0xD4u, c.eax);  // 002065EB mov [ebp+0xD4], eax
    c.edx = R32(c.ebx + 0xCu);  // 002065F1 mov edx, [ebx+0x0C]
    W32(c.edi + 0x350u, c.edx);  // 002065F4 mov [edi+0x350], edx
    c.eax = R32(c.ebx + 0x1Cu);  // 002065FA mov eax, [ebx+0x1C]
    W32(c.ecx + 0x2Cu, c.eax);  // 002065FD mov [ecx+0x2C], eax
    c.ecx = R32(c.ebx + 0x20u);  // 00206600 mov ecx, [ebx+0x20]
    W32(c.ebp + 0x7E4u, c.ecx);  // 00206603 mov [ebp+0x7E4], ecx
    c.edx = R32(c.ebx + 0x24u);  // 00206609 mov edx, [ebx+0x24]
    Push(c, c.esi);  // 0020660C push esi
    W32(c.ebp + 0x1328u, c.edx);  // 0020660D mov [ebp+0x1328], edx
    c.esi = R32(c.ebx + 0x10u);  // 00206613 mov esi, [ebx+0x10]
    if (c.esi != 0) {  // 00206618 jz 0x00206638
        Push(c, c.esi);  // 0020661A push esi
        CallAt(c, 0x002F5470, 0x00206620);  // 0020661B call 0x002F5470
        Push(c, c.esi);  // 00206620 push esi
        Push(c, c.eax);  // 00206621 push eax
        W32(c.esp + 0x20u, c.eax);  // 00206622 mov [esp+0x20], eax
        CallAt(c, 0x00300B30, 0x0020662B);  // 00206626 call 0x00300B30
        c.eax = R32(c.esp + 0x20u);  // 0020662B mov eax, [esp+0x20]
        c.esp = c.esp + 0xCu;  // 0020662F add esp, 0x0C
        W32(c.ebp + 0xF0u, c.eax);  // 00206632 mov [ebp+0xF0], eax
    }
    c.esi = R32(c.ebx + 0x14u);  // 00206638 mov esi, [ebx+0x14]
    if (c.esi != 0) {  // 0020663D jz 0x0020665B
        Push(c, c.esi);  // 0020663F push esi
        CallAt(c, 0x002F5470, 0x00206645);  // 00206640 call 0x002F5470
        c.edi = c.eax;  // 00206645 mov edi, eax
        Push(c, c.esi);  // 00206647 push esi
        Push(c, c.edi);  // 00206648 push edi
        CallAt(c, 0x00300B30, 0x0020664E);  // 00206649 call 0x00300B30
        W32(c.ebp + 0xF4u, c.edi);  // 0020664E mov [ebp+0xF4], edi
        c.edi = R32(c.esp + 0x18u);  // 00206654 mov edi, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00206658 add esp, 0x0C
    }
    c.edx = R32(c.ebx + 0x18u);  // 0020665B mov edx, [ebx+0x18]
    if (c.edx == 0) goto loc_00206680;  // 00206660 jz 0x00206680
    if (uint32_t(R8(c.edx)) != 0x0u) {  // 00206665 jz 0x00206675
        CallAt(c, 0x00292FE0, 0x0020666C);  // 00206667 call 0x00292FE0
        c.esi = c.eax;  // 0020666C mov esi, eax
        CallAt(c, 0x002ACB00, 0x00206673);  // 0020666E call 0x002ACB00
        goto loc_00206677;  // 00206673 jmp 0x00206677
    }
    SetLow8(c.eax, 0u);  // 00206675 xor al, al
loc_00206677:
    c.ecx = (c.eax & 0xFF);  // 00206677 movzx ecx, al
    W32(c.ebp + 0x131Cu, c.ecx);  // 0020667A mov [ebp+0x131C], ecx
loc_00206680:
    c.esi = R32(c.ebx + 0x28u);  // 00206680 mov esi, [ebx+0x28]
    CallAt(c, 0x001EFCC0, 0x00206688);  // 00206683 call 0x001EFCC0
    c.edx = 0u;  // 00206688 xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0x20668A, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x20668A, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0020668A div esi
    c.eax = R32(c.ebx + 0x28u);  // 0020668C mov eax, [ebx+0x28]
    c.esi = c.edx;  // 0020668F mov esi, edx
    ua = c.esi; ub = c.eax;
    c.ecx = c.esi;  // 00206693 mov ecx, esi
    if (ua >= ub) {  // 00206695 jb 0x00206699
        c.ecx = 0u;  // 00206697 xor ecx, ecx
    }
    c.edx = R32(c.ebx + 0x2Cu);  // 00206699 mov edx, [ebx+0x2C]
    c.ecx = R32(c.edx + c.ecx * 8);  // 0020669C mov ecx, [edx+ecx*8]
    c.eax = c.eax | 0xFFFFFFFFu;  // 0020669F or eax, 0xFFFFFFFF
    c.edx = c.edi;  // 002066A2 mov edx, edi
    CallAt(c, 0x002D7C60, 0x002066A9);  // 002066A4 call 0x002D7C60
    c.ecx = R32(c.ebx + 0x28u);  // 002066A9 mov ecx, [ebx+0x28]
    c.eax = c.esi;  // 002066AC mov eax, esi
    ua = c.esi; ub = c.ecx;
    c.esi = Pop(c);  // 002066B0 pop esi
    if (ua >= ub) {  // 002066B1 jb 0x002066B5
        c.eax = 0u;  // 002066B3 xor eax, eax
    }
    c.ecx = R32(c.ebx + 0x2Cu);  // 002066B5 mov ecx, [ebx+0x2C]
    c.edx = R32(c.ecx + c.eax * 8 + 0x4u);  // 002066B8 mov edx, [ecx+eax*8+0x04]
    Push(c, c.edx);  // 002066BC push edx
    c.ecx = c.ebp + 0xF8u;  // 002066BD lea ecx, [ebp+0xF8]
    CallAt(c, 0x0011DD20, 0x002066C8);  // 002066C3 call 0x0011DD20
    Push(c, c.edi);  // 002066C8 push edi
    CallAt(c, 0x002E8BE0, 0x002066CE);  // 002066C9 call 0x002E8BE0
    c.esp = c.esp + 0x4u;  // 002066CE add esp, 0x04
    CallAt(c, 0x002D7FE0, 0x002066D6);  // 002066D1 call 0x002D7FE0
    c.edi = Pop(c);  // 002066D6 pop edi
    c.ebp = Pop(c);  // 002066D7 pop ebp
    c.ecx = Pop(c);  // 002066D8 pop ecx
    return Ret(c, 0x4);  // 002066D9 ret 0x04
}

// G_TouchTriggers (00207780): touches the triggers in an entity's box: gathers the area's entities (SV_AreaEntities) of its touch type and runs their touch
void G_TouchTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.ecx, uint32_t(R8(0x98EE20u)));  // 00207780 mov cl, byte ptr [0x0098EE20]
    c.eax = 0x1u;  // 00207786 mov eax, 0x01
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    Push(c, c.ebx);  // 0020778D push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0020778E mov ebx, [esp+0x08]
    if ((ua & ub) == 0) {  // 00207792 jnz 0x002077B2
        c.ecx = R32(0x98EE20u);  // 00207794 mov ecx, [0x0098EE20]
        c.ecx = c.ecx | c.eax;  // 0020779A or ecx, eax
        Push(c, c.edi);  // 0020779C push edi
        W32(0x98EE20u, c.ecx);  // 0020779D mov [0x0098EE20], ecx
        c.ecx = 0x80u;  // 002077A3 mov ecx, 0x80
        c.eax = 0u;  // 002077A8 xor eax, eax
        c.edi = 0x98EC20u;  // 002077AA mov edi, 0x98EC20
        x86_rep_stos(c, kernel::g_base, 4);  // 002077AF rep stosd
        c.edi = Pop(c);  // 002077B1 pop edi
    }
    LoadSS(c, 1, R32(c.esi));  // 002077B2 movss xmm1, dword ptr [esi]
    LoadSS(c, 0, R32(0x8FF04Cu));  // 002077B6 movss xmm0, dword ptr [0x008FF04C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002077BE subss xmm1, xmm0
    W32(0x98EC00u, c.xmm[1].u[0]);  // 002077C2 movss [0x0098EC00], xmm1
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 002077CA movss xmm2, dword ptr [esi+0x04]
    LoadSS(c, 1, R32(0x8FF050u));  // 002077CF movss xmm1, dword ptr [0x008FF050]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002077D7 subss xmm2, xmm1
    W32(0x98EC04u, c.xmm[2].u[0]);  // 002077DB movss [0x0098EC04], xmm2
    LoadSS(c, 3, R32(c.esi + 0x8u));  // 002077E3 movss xmm3, dword ptr [esi+0x08]
    LoadSS(c, 2, R32(0x8FF054u));  // 002077E8 movss xmm2, dword ptr [0x008FF054]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 002077F0 subss xmm3, xmm2
    W32(0x98EC08u, c.xmm[3].u[0]);  // 002077F4 movss [0x0098EC08], xmm3
    LoadSS(c, 3, R32(c.esi));  // 002077FC movss xmm3, dword ptr [esi]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[0].f[0];  // 00207800 addss xmm3, xmm0
    W32(0x98EC10u, c.xmm[3].u[0]);  // 00207804 movss [0x0098EC10], xmm3
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0020780C movss xmm0, dword ptr [esi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00207811 addss xmm0, xmm1
    W32(0x98EC14u, c.xmm[0].u[0]);  // 00207815 movss [0x0098EC14], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0020781D movss xmm0, dword ptr [esi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00207822 addss xmm0, xmm2
    c.ecx = c.ebx;  // 00207826 mov ecx, ebx
    W32(0x98EC18u, c.xmm[0].u[0]);  // 00207828 movss [0x0098EC18], xmm0
    CallAt(c, 0x00248EE0, 0x00207835);  // 00207830 call 0x00248EE0
    c.eax = c.eax | 0x800000u;  // 00207835 or eax, 0x800000
    Push(c, c.eax);  // 0020783A push eax
    Push(c, 0x80u);  // 0020783B push 0x80
    Push(c, 0x98EC20u);  // 00207840 push 0x98EC20
    c.eax = 0x98EC10u;  // 00207845 mov eax, 0x98EC10
    c.ecx = 0x98EC00u;  // 0020784A mov ecx, 0x98EC00
    CallAt(c, 0x002CC400, 0x00207854);  // 0020784F call 0x002CC400
    c.esp = c.esp + 0xCu;  // 00207854 add esp, 0x0C
    ua = c.eax;
    W32(0x98EBF0u, c.eax);  // 00207859 mov [0x0098EBF0], eax
    if (ua != 0) {  // 0020785E jz 0x002078FC
        LoadSS(c, 0, R32(c.ebx + 0xE0u));  // 00207864 movss xmm0, dword ptr [ebx+0xE0]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi);  // 0020786C addss xmm0, [esi]
        W32(0x98EC00u, c.xmm[0].u[0]);  // 00207870 movss [0x0098EC00], xmm0
        LoadSS(c, 0, R32(c.ebx + 0xE4u));  // 00207878 movss xmm0, dword ptr [ebx+0xE4]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x4u);  // 00207880 addss xmm0, [esi+0x04]
        W32(0x98EC04u, c.xmm[0].u[0]);  // 00207885 movss [0x0098EC04], xmm0
        LoadSS(c, 0, R32(c.ebx + 0xE8u));  // 0020788D movss xmm0, dword ptr [ebx+0xE8]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x8u);  // 00207895 addss xmm0, [esi+0x08]
        W32(0x98EC08u, c.xmm[0].u[0]);  // 0020789A movss [0x0098EC08], xmm0
        LoadSS(c, 0, R32(c.ebx + 0xF0u));  // 002078A2 movss xmm0, dword ptr [ebx+0xF0]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi);  // 002078AA addss xmm0, [esi]
        W32(0x98EC10u, c.xmm[0].u[0]);  // 002078AE movss [0x0098EC10], xmm0
        LoadSS(c, 0, R32(c.ebx + 0xF4u));  // 002078B6 movss xmm0, dword ptr [ebx+0xF4]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x4u);  // 002078BE addss xmm0, [esi+0x04]
        W32(0x98EC14u, c.xmm[0].u[0]);  // 002078C3 movss [0x0098EC14], xmm0
        LoadSS(c, 0, R32(c.ebx + 0xF8u));  // 002078CB movss xmm0, dword ptr [ebx+0xF8]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x8u);  // 002078D3 addss xmm0, [esi+0x08]
        Push(c, 0x98EBF0u);  // 002078D8 push 0x98EBF0
        Push(c, c.ebx);  // 002078DD push ebx
        c.ecx = c.esi;  // 002078DE mov ecx, esi
        W32(0x98EC18u, c.xmm[0].u[0]);  // 002078E0 movss [0x0098EC18], xmm0
        CallAt(c, 0x0025D230, 0x002078ED);  // 002078E8 call 0x0025D230
        c.esp = c.esp + 0x8u;  // 002078ED add esp, 0x08
        c.edx = 0x98EBF0u;  // 002078F0 mov edx, 0x98EBF0
        c.ecx = c.esi;  // 002078F5 mov ecx, esi
        CallAt(c, 0x0025D520, 0x002078FC);  // 002078F7 call 0x0025D520
    }
    c.ebx = Pop(c);  // 002078FC pop ebx
    return Ret(c);  // 002078FD ret
}

// Actor_FindNearestNode (00209700): the path node nearest to an actor's origin (PathNode_FindNearest), the 128-entry scratch cleared first
void Actor_FindNearestNode(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00209700 push ebp
    c.ebp = c.esp;  // 00209701 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00209703 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x210u;  // 00209706 sub esp, 0x210
    Push(c, c.esi);  // 0020970C push esi
    Push(c, c.edi);  // 0020970D push edi
    c.eax = 0u;  // 0020970E xor eax, eax
    c.ecx = 0x80u;  // 00209710 mov ecx, 0x80
    c.edi = c.esp + 0x18u;  // 00209715 lea edi, [esp+0x18]
    x86_rep_stos(c, kernel::g_base, 4);  // 00209719 rep stosd
    c.eax = R32(c.ebp + 0x8u);  // 0020971B mov eax, [ebp+0x08]
    c.eax = R32(c.eax);  // 0020971E mov eax, [eax]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 00209720 movss xmm0, dword ptr [eax+0x140]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00209728 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 0020972E movss xmm0, dword ptr [eax+0x144]
    c.ecx = c.esp + 0x14u;  // 00209736 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0020973A push ecx
    c.ecx = R32(c.ebp + 0xCu);  // 0020973B mov ecx, [ebp+0x0C]
    Push(c, c.edx);  // 0020973E push edx
    c.edx = R32(c.ebp + 0x14u);  // 0020973F mov edx, [ebp+0x14]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00209742 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 00209748 movss xmm0, dword ptr [eax+0x148]
    c.eax = R32(c.ebp + 0x10u);  // 00209750 mov eax, [ebp+0x10]
    Push(c, c.eax);  // 00209753 push eax
    Push(c, c.ecx);  // 00209754 push ecx
    Push(c, c.edx);  // 00209755 push edx
    c.eax = c.esp + 0x2Cu;  // 00209756 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0020975A push eax
    c.eax = 0x1FFCu;  // 0020975B mov eax, 0x1FFC
    c.ecx = 0x40u;  // 00209760 mov ecx, 0x40
    c.esi = c.esp + 0x20u;  // 00209765 lea esi, [esp+0x20]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00209769 movss [esp+0x28], xmm0
    W32(0x8DB4A0u, c.ebx);  // 0020976F mov [0x008DB4A0], ebx
    CallAt(c, 0x002EA820, 0x0020977A);  // 00209775 call 0x002EA820
    SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x18u)));  // 0020977A mov cl, byte ptr [ebp+0x18]
    c.esp = c.esp + 0x18u;  // 0020977D add esp, 0x18
    ua = (c.ecx & 0xFF);
    W32(0x8DB4A0u, c.ebx);  // 00209782 mov [0x008DB4A0], ebx
    if (ua == 0) goto loc_002097A5;  // 00209788 jz 0x002097A5
    c.ecx = 0u;  // 0020978A xor ecx, ecx
    c.esp = c.esp;  // 0020978C lea esp, [esp]
loc_00209790:
    c.eax = R32(c.esp + c.ecx * 8 + 0x18u);  // 00209790 mov eax, [esp+ecx*8+0x18]
    if (c.eax != 0) {  // 00209796 jz 0x0020979F
        c.edx = R32(c.eax + 0x4u);  // 00209798 mov edx, [eax+0x04]
        if (c.edx == 0) goto loc_002097A5;  // 0020979D jz 0x002097A5
    }
    c.ecx = c.ecx + 1u;  // 0020979F inc ecx
    if (c.ecx < 0x40u) goto loc_00209790;  // 002097A3 jb 0x00209790
loc_002097A5:
    c.edi = Pop(c);  // 002097A5 pop edi
    c.esi = Pop(c);  // 002097A6 pop esi
    c.esp = c.ebp;  // 002097A7 mov esp, ebp
    c.ebp = Pop(c);  // 002097A9 pop ebp
    return Ret(c, 0x14);  // 002097AA ret 0x14
}

// Actor_Grenade_FindThrowbackVelocity (00211970): tries the throw-back arcs sorted by distance (qsort) until one clears (Actor_GrenadeThrow_TestArc): the velocity of the first
void Actor_Grenade_FindThrowbackVelocity(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = R32(0x985FD4u);  // 00211970 mov eax, [0x00985FD4]
    c.esp = c.esp - 0xCu;  // 00211975 sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebx);  // 0021197A push ebx
    Push(c, c.ebp);  // 0021197B push ebp
    if (int32_t(ua) <= 0) goto loc_00211ADD;  // 0021197C jle 0x00211ADD
    LoadSS(c, 0, R32(c.esi));  // 00211982 movss xmm0, dword ptr [esi]
    Push(c, 0x1FB290u);  // 00211986 push 0x1FB290
    W32(0x95EE10u, c.xmm[0].u[0]);  // 0021198B movss [0x0095EE10], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 00211993 movss xmm0, dword ptr [esi+0x04]
    Push(c, 0xCu);  // 00211998 push 0x0C
    Push(c, c.eax);  // 0021199A push eax
    W32(0x95EE14u, c.xmm[0].u[0]);  // 0021199B movss [0x0095EE14], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002119A3 movss xmm0, dword ptr [esi+0x08]
    Push(c, 0x95EE20u);  // 002119A8 push 0x95EE20
    W32(0x95EE18u, c.xmm[0].u[0]);  // 002119AD movss [0x0095EE18], xmm0
    CallAt(c, 0x001EF880, 0x002119BA);  // 002119B5 call 0x001EF880
    c.eax = R32(0x985FD4u);  // 002119BA mov eax, [0x00985FD4]
    c.esp = c.esp + 0x10u;  // 002119BF add esp, 0x10
    c.ebp = 0u;  // 002119C2 xor ebp, ebp
    if (int32_t(c.eax) <= 0) goto loc_00211ADD;  // 002119C6 jle 0x00211ADD
    LoadSS(c, 4, R32(0x94D450u));  // 002119CC movss xmm4, dword ptr [0x0094D450]
    c.ebx = 0x95EE20u;  // 002119D4 mov ebx, 0x95EE20
    c.esp = c.esp;  // 002119D9 lea esp, [esp]
loc_002119E0:
    LoadSS(c, 1, R32(c.ebx + 0x8u));  // 002119E0 movss xmm1, dword ptr [ebx+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x8u);  // 002119E5 subss xmm1, [esi+0x08]
    LoadSS(c, 3, R32(c.ebx + 0x4u));  // 002119EA movss xmm3, dword ptr [ebx+0x04]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.esi + 0x4u);  // 002119EF subss xmm3, [esi+0x04]
    LoadSS(c, 0, R32(0x830F64u));  // 002119F4 movss xmm0, dword ptr [0x00830F64]
    LoadSS(c, 2, R32(c.ebx));  // 002119FC movss xmm2, dword ptr [ebx]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi);  // 00211A00 subss xmm2, [esi]
    c.xmm[5] = c.xmm[4];  // 00211A04 movaps xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];  // 00211A07 mulss xmm5, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 00211A0B subss xmm0, xmm5
    c.xmm[5] = c.xmm[1];  // 00211A0F movaps xmm5, xmm1
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[1].f[0];  // 00211A12 mulss xmm5, xmm1
    c.xmm[6] = c.xmm[3];  // 00211A16 movaps xmm6, xmm3
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[3].f[0];  // 00211A19 mulss xmm6, xmm3
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 00211A1D addss xmm5, xmm6
    c.xmm[6] = c.xmm[2];  // 00211A21 movaps xmm6, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[2].f[0];  // 00211A24 mulss xmm6, xmm2
    c.xmm[5].f[0] = c.xmm[5].f[0] + c.xmm[6].f[0];  // 00211A28 addss xmm5, xmm6
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00211A2C movss [esp+0x0C], xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 00211A32 mulss xmm5, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[4].f[0];  // 00211A36 mulss xmm5, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 00211A3A mulss xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 00211A3E subss xmm0, xmm5
    c.xmm[5] = X86Xmm{};  // 00211A42 xorps xmm5, xmm5
    fa = c.xmm[5].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00211A48 movss [esp+0x08], xmm0
    if (!(fa > fb)) {  // 00211A4E jnbe 0x00211ACC
        x87_push(c, double(F(c.esp + 0x8u)));  // 00211A50 fld [esp+0x08]
        LoadSS(c, 0, R32(0x83EB20u));  // 00211A54 movss xmm0, dword ptr [0x0083EB20]
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00211A5C fsqrt
        c.eax = R32(c.esp + 0x18u);  // 00211A5E mov eax, [esp+0x18]
        Push(c, c.ebx);  // 00211A62 push ebx
        Push(c, c.edi);  // 00211A63 push edi
        Push(c, c.eax);  // 00211A64 push eax
        c.eax = c.esi;  // 00211A65 mov eax, esi
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (s - d)); }  // 00211A67 fsubr [esp+0x18]
        { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00211A6B fadd st0, st0
        { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 00211A6D fsqrt
        { uint32_t ea = (uint32_t)(0x94D450u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }  // 00211A6F fdiv [0x0094D450]
        FstpF(c, c.esp + 0x1Cu);  // 00211A75 fstp [esp+0x1C]
        LoadSS(c, 4, R32(c.esp + 0x1Cu));  // 00211A79 movss xmm4, dword ptr [esp+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];  // 00211A7F divss xmm0, xmm4
        c.xmm[5] = c.xmm[0];  // 00211A83 movaps xmm5, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];  // 00211A86 mulss xmm5, xmm2
        c.xmm[2] = c.xmm[0];  // 00211A8A movaps xmm2, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00211A8D mulss xmm0, xmm1
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 00211A91 mulss xmm2, xmm3
        W32(c.edi, c.xmm[5].u[0]);  // 00211A95 movss [edi], xmm5
        W32(c.edi + 0x4u, c.xmm[2].u[0]);  // 00211A99 movss [edi+0x04], xmm2
        LoadSS(c, 1, R32(0x94D450u));  // 00211A9E movss xmm1, dword ptr [0x0094D450]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[4].f[0];  // 00211AA6 mulss xmm1, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(0x83EB24u);  // 00211AAA mulss xmm1, [0x0083EB24]
        c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 00211AB2 addss xmm0, xmm1
        W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00211AB6 movss [edi+0x08], xmm0
        CallAt(c, 0x0020CB50, 0x00211AC0);  // 00211ABB call 0x0020CB50
        if (c.eax != 0) goto loc_00211AE7;  // 00211AC2 jnz 0x00211AE7
        LoadSS(c, 4, R32(0x94D450u));  // 00211AC4 movss xmm4, dword ptr [0x0094D450]
    }
    c.eax = R32(0x985FD4u);  // 00211ACC mov eax, [0x00985FD4]
    c.ebp = c.ebp + 1u;  // 00211AD1 inc ebp
    c.ebx = c.ebx + 0xCu;  // 00211AD2 add ebx, 0x0C
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002119E0;  // 00211AD7 jl 0x002119E0
loc_00211ADD:
    c.ebp = Pop(c);  // 00211ADD pop ebp
    c.eax = 0u;  // 00211ADE xor eax, eax
    c.ebx = Pop(c);  // 00211AE0 pop ebx
    c.esp = c.esp + 0xCu;  // 00211AE1 add esp, 0x0C
    return Ret(c, 0x4);  // 00211AE4 ret 0x04
loc_00211AE7:
    c.ebp = Pop(c);  // 00211AE7 pop ebp
    c.eax = 0x1u;  // 00211AE8 mov eax, 0x01
    c.ebx = Pop(c);  // 00211AED pop ebx
    c.esp = c.esp + 0xCu;  // 00211AEE add esp, 0x0C
    return Ret(c, 0x4);  // 00211AF1 ret 0x04
}

// Actor_Exposed_ReacquireLast (00213EF0): the exposed state's reacquire at the last spot: claims the node, stands and updates its sight, then back to combat when done
void Actor_Exposed_ReacquireLast(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00213EF0 push ecx
    c.ecx = R32(c.ebx + 0x4u);  // 00213EF1 mov ecx, [ebx+0x04]
    Push(c, c.esi);  // 00213EF4 push esi
    W16(c.esp + 0x4u, uint16_t(0x0u));  // 00213EF5 mov word ptr [esp+0x04], 0x00
    c.eax = R32(c.esp + 0x4u);  // 00213EFC mov eax, [esp+0x04]
    Push(c, c.eax);  // 00213F00 push eax
    Push(c, c.ecx);  // 00213F01 push ecx
    CallAt(c, 0x00200960, 0x00213F07);  // 00213F02 call 0x00200960
    c.edx = R32(c.ebx + 0x4u);  // 00213F07 mov edx, [ebx+0x04]
    ua = R32(c.edx + 0x4u); ub = 0x1u;
    c.eax = c.ebx;  // 00213F0E mov eax, ebx
    c.esi = 0x987B88u;  // 00213F10 mov esi, 0x987B88
    if (ua != ub) {  // 00213F15 jz 0x00213F1C
        c.esi = 0x987BB8u;  // 00213F17 mov esi, 0x987BB8
    }
    CallAt(c, 0x00203DE0, 0x00213F21);  // 00213F1C call 0x00203DE0
    c.eax = R32(c.ebx + 0x4u);  // 00213F21 mov eax, [ebx+0x04]
    LoadSS(c, 0, R32(c.ebx + 0x82Cu));  // 00213F24 movss xmm0, dword ptr [ebx+0x82C]
    Push(c, c.edi);  // 00213F2C push edi
    c.edi = R32(c.eax + 0x3Cu);  // 00213F2D mov edi, [eax+0x3C]
    ua = c.edi;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00213F32 movss [esp+0x08], xmm0
    if (ua != 0) {  // 00213F38 jz 0x00213F57
        c.ecx = R32(c.esp + 0x8u);  // 00213F3A mov ecx, [esp+0x08]
        Push(c, 0x0u);  // 00213F3E push 0x00
        Push(c, c.ecx);  // 00213F40 push ecx
        Push(c, 0x0u);  // 00213F41 push 0x00
        c.esi = c.ebx;  // 00213F43 mov esi, ebx
        CallAt(c, 0x00212060, 0x00213F4A);  // 00213F45 call 0x00212060
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00213F51 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00213F85;  // 00213F55 jp 0x00213F85
    }
    c.edx = R32(c.ebx + 0x4u);  // 00213F57 mov edx, [ebx+0x04]
    c.ecx = R32(c.edx + 0x3Cu);  // 00213F5A mov ecx, [edx+0x3C]
    c.ecx = c.ecx - R32(0x985378u);  // 00213F5D sub ecx, [0x00985378]
    c.eax = 0x2AAAAAABu;  // 00213F63 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 00213F68 imul ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 00213F6A sar edx, 0x04
    c.eax = c.edx;  // 00213F6D mov eax, edx
    c.eax = c.eax >> 31u;  // 00213F6F shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 00213F72 add eax, edx
    c.eax = c.eax + c.eax * 4;  // 00213F74 lea eax, [eax+eax*4]
    c.eax = c.eax << 4u;  // 00213F77 shl eax, 0x04
    W32(c.eax + c.ebx * 1 + 0x86Cu, 0x7FFFFFFFu);  // 00213F7A mov dword ptr [eax+ebx*1+0x86C], 0x7FFFFFFF
loc_00213F85:
    c.eax = R32(c.ebx + 0x4u);  // 00213F85 mov eax, [ebx+0x04]
    ua = R32(c.eax + 0x4u); ub = 0x2u;
    c.edi = Pop(c);  // 00213F8C pop edi
    if (ua != ub) goto loc_00213FBE;  // 00213F8D jnz 0x00213FBE
    c.eax = R32(c.eax + 0x3Cu);  // 00213F8F mov eax, [eax+0x3C]
    if (c.eax == 0) goto loc_00213FBE;  // 00213F94 jz 0x00213FBE
    Push(c, 0x3E8u);  // 00213F96 push 0x3E8
    c.esi = c.ebx;  // 00213F9B mov esi, ebx
    CallAt(c, 0x00212190, 0x00213FA2);  // 00213F9D call 0x00212190
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00213FA9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00213FBE;  // 00213FAD jp 0x00213FBE
    c.esi = 0x5u;  // 00213FAF mov esi, 0x05
    c.eax = c.ebx;  // 00213FB4 mov eax, ebx
    CallAt(c, 0x00200110, 0x00213FBB);  // 00213FB6 call 0x00200110
    c.esi = Pop(c);  // 00213FBB pop esi
    c.ecx = Pop(c);  // 00213FBC pop ecx
    return Ret(c);  // 00213FBD ret
loc_00213FBE:
    c.eax = R32(c.ebx + 0x1390u);  // 00213FBE mov eax, [ebx+0x1390]
    if (c.eax != 0) goto loc_00214008;  // 00213FC6 jnz 0x00214008
    c.ecx = R32(c.ebx + 0x4u);  // 00213FC8 mov ecx, [ebx+0x04]
    c.eax = R32(c.ecx + 0x3Cu);  // 00213FCB mov eax, [ecx+0x3C]
    Push(c, 0x3E8u);  // 00213FCE push 0x3E8
    c.esi = c.ebx;  // 00213FD3 mov esi, ebx
    CallAt(c, 0x00212190, 0x00213FDA);  // 00213FD5 call 0x00212190
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00213FE1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00214008;  // 00213FE5 jnp 0x00214008
    W32(c.ebx + 0x28u, 0xC8u);  // 00213FE7 mov dword ptr [ebx+0x28], 0xC8
    c.edx = R32(0x98540Cu);  // 00213FEE mov edx, [0x0098540C]
    c.edx = c.edx + 1u;  // 00213FF4 inc edx
    W32(c.ebx + 0x2Cu, c.edx);  // 00213FF5 mov [ebx+0x2C], edx
    c.eax = R32(0x98540Cu);  // 00213FF8 mov eax, [0x0098540C]
    c.eax = c.eax + 0x1F5u;  // 00213FFD add eax, 0x1F5
    W32(c.ebx + 0x34u, c.eax);  // 00214002 mov [ebx+0x34], eax
    c.esi = Pop(c);  // 00214005 pop esi
    c.ecx = Pop(c);  // 00214006 pop ecx
    return Ret(c);  // 00214007 ret
loc_00214008:
    W32(c.ebx + 0x28u, 0xCAu);  // 00214008 mov dword ptr [ebx+0x28], 0xCA
    c.ecx = R32(0x98540Cu);  // 0021400F mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 00214015 inc ecx
    W32(c.ebx + 0x2Cu, c.ecx);  // 00214016 mov [ebx+0x2C], ecx
    c.edx = R32(0x98540Cu);  // 00214019 mov edx, [0x0098540C]
    c.edx = c.edx + 0x1F5u;  // 0021401F add edx, 0x1F5
    W32(c.ebx + 0x34u, c.edx);  // 00214025 mov [ebx+0x34], edx
    c.esi = Pop(c);  // 00214028 pop esi
    c.ecx = Pop(c);  // 00214029 pop ecx
    return Ret(c);  // 0021402A ret
}

// Actor_SendPointEvent (00214A90): sends a point event to each actor of the given teams (Actor_FirstOfTeams ... Actor_NextOfTeams) that handles it
void Actor_SendPointEvent(X86Context& c) {
    c.esp = c.esp - 0x14u;  // 00214A90 sub esp, 0x14
    Push(c, c.ebx);  // 00214A93 push ebx
    c.ebx = R32(c.esp + 0x24u);  // 00214A94 mov ebx, [esp+0x24]
    Push(c, c.ebp);  // 00214A98 push ebp
    c.ebp = R32(c.esp + 0x20u);  // 00214A99 mov ebp, [esp+0x20]
    Push(c, c.esi);  // 00214A9D push esi
    c.esi = c.eax;  // 00214A9E mov esi, eax
    c.edx = 0u;  // 00214AA0 xor edx, edx
    if (c.esi == c.edx) {  // 00214AA4 jnz 0x00214AE2
        c.eax = R32(c.ebp + 0x244u);  // 00214AA6 mov eax, [ebp+0x244]
        if (c.eax == c.edx) goto loc_00214B89;  // 00214AAE jz 0x00214B89
        c.eax = R32(c.eax + 0x4u);  // 00214AB4 mov eax, [eax+0x04]
        c.esi = 0x1u;  // 00214AB7 mov esi, 0x01
        W32(c.esp + 0xCu, c.edx);  // 00214ABC mov [esp+0x0C], edx
        W32(c.esp + 0x10u, 0x2u);  // 00214AC0 mov dword ptr [esp+0x10], 0x02
        W32(c.esp + 0x14u, c.esi);  // 00214AC8 mov [esp+0x14], esi
        W32(c.esp + 0x18u, c.edx);  // 00214ACC mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.edx);  // 00214AD0 mov [esp+0x1C], edx
        c.ecx = R32(c.esp + c.eax * 4 + 0xCu);  // 00214AD4 mov ecx, [esp+eax*4+0x0C]
        if (c.ecx == c.edx) goto loc_00214B89;  // 00214ADA jz 0x00214B89
        c.esi = c.esi << (c.ecx & 31);  // 00214AE0 shl esi, cl
    }
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00214AE2 movss xmm0, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00214AEF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00214AF3 jp 0x00214B08
        c.ecx = R32(c.esp + 0x28u);  // 00214AF5 mov ecx, [esp+0x28]
        LoadSS(c, 0, R32(c.ecx * 8 + 0x8FEDB4u));  // 00214AF9 movss xmm0, dword ptr [ecx*8+0x8FEDB4]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00214B02 movss [esp+0x30], xmm0
    }
    Push(c, c.edi);  // 00214B08 push edi
    CallAt(c, 0x001FC0C0, 0x00214B0E);  // 00214B09 call 0x001FC0C0
    c.edi = c.eax;  // 00214B0E mov edi, eax
    if (c.edi == 0) goto loc_00214B88;  // 00214B12 jz 0x00214B88
    goto loc_00214B20;  // 00214B14 jmp 0x00214B20
loc_00214B20:
    c.eax = R32(c.edi);  // 00214B20 mov eax, [edi]
    LoadSS(c, 2, R32(c.eax + 0x144u));  // 00214B22 movss xmm2, dword ptr [eax+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx + 0x4u);  // 00214B2A subss xmm2, [ebx+0x04]
    LoadSS(c, 1, R32(c.eax + 0x140u));  // 00214B2F movss xmm1, dword ptr [eax+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx);  // 00214B37 subss xmm1, [ebx]
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 00214B3B movss xmm0, dword ptr [eax+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x8u);  // 00214B43 subss xmm0, [ebx+0x08]
    c.xmm[3] = c.xmm[2];  // 00214B48 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 00214B4B mulss xmm3, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 00214B4F mulss xmm0, xmm0
    c.xmm[2] = c.xmm[1];  // 00214B53 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 00214B56 mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 00214B5A movss xmm1, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 00214B60 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 00214B64 addss xmm0, xmm2
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 00214B6B jb 0x00214B7B
        c.eax = R32(c.esp + 0x2Cu);  // 00214B6D mov eax, [esp+0x2C]
        Push(c, c.ebx);  // 00214B71 push ebx
        c.ecx = c.ebp;  // 00214B72 mov ecx, ebp
        c.edx = c.edi;  // 00214B74 mov edx, edi
        CallAt(c, 0x00214910, 0x00214B7B);  // 00214B76 call 0x00214910
    }
    c.eax = c.edi;  // 00214B7B mov eax, edi
    CallAt(c, 0x001FC060, 0x00214B82);  // 00214B7D call 0x001FC060
    c.edi = c.eax;  // 00214B82 mov edi, eax
    if (c.edi != 0) goto loc_00214B20;  // 00214B86 jnz 0x00214B20
loc_00214B88:
    c.edi = Pop(c);  // 00214B88 pop edi
loc_00214B89:
    c.esi = Pop(c);  // 00214B89 pop esi
    c.ebp = Pop(c);  // 00214B8A pop ebp
    c.ebx = Pop(c);  // 00214B8B pop ebx
    c.esp = c.esp + 0x14u;  // 00214B8C add esp, 0x14
    return Ret(c, 0x10);  // 00214B8F ret 0x10
}

// Actor_SetGoalNodeAndTakeCover (0021C500): sets an actor's goal at a node, updates its sight and enemy, and tries the node as cover (state change when it can)
void Actor_SetGoalNodeAndTakeCover(X86Context& c) {
    Push(c, c.ebp);  // 0021C500 push ebp
    c.ebp = c.esp;  // 0021C501 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0021C503 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0021C506 sub esp, 0x14
    Push(c, c.ebx);  // 0021C509 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0021C50A mov ebx, [ebp+0x08]
    LoadSS(c, 1, R32(c.ebx + 0x4Cu));  // 0021C50D movss xmm1, dword ptr [ebx+0x4C]
    LoadSS(c, 0, R32(c.ebx + 0x44u));  // 0021C512 movss xmm0, dword ptr [ebx+0x44]
    Push(c, c.esi);  // 0021C517 push esi
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0021C518 movss [esp+0x14], xmm1
    LoadSS(c, 1, R32(c.ebx + 0x48u));  // 0021C51E movss xmm1, dword ptr [ebx+0x48]
    Push(c, c.edi);  // 0021C523 push edi
    c.esi = c.eax;  // 0021C524 mov esi, eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0021C526 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0021C52C movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0021C532 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0021C538 movaps xmm0, [esp+0x10]
    Push(c, c.esi);  // 0021C53D push esi
    c.ecx = c.esp + 0x14u;  // 0021C53E lea ecx, [esp+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0021C542 movaps [esp+0x14], xmm0
    CallAt(c, 0x00203550, 0x0021C54C);  // 0021C547 call 0x00203550
    c.ecx = R32(c.ebx + 0x28u);  // 0021C54C mov ecx, [ebx+0x28]
    c.eax = 0x1u;  // 0021C54F mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 0021C554 shl eax, cl
    if ((c.eax & 0x1FFCu) == 0) goto loc_0021C5AC;  // 0021C55B jz 0x0021C5AC
    c.ecx = R32(c.esi);  // 0021C55D mov ecx, [esi]
    c.edi = R32(c.ecx + 0x240u);  // 0021C55F mov edi, [ecx+0x240]
    if (c.edi == 0) goto loc_0021C5AC;  // 0021C567 jz 0x0021C5AC
    c.eax = R32(c.esi + 0x3Cu);  // 0021C569 mov eax, [esi+0x3C]
    if (c.eax == 0) {  // 0021C56E jnz 0x0021C585
        Push(c, c.edi);  // 0021C570 push edi
        CallAt(c, 0x002135D0, 0x0021C576);  // 0021C571 call 0x002135D0
        Push(c, 0x1u);  // 0021C576 push 0x01
        Push(c, c.edi);  // 0021C578 push edi
        CallAt(c, 0x002185C0, 0x0021C57E);  // 0021C579 call 0x002185C0
        c.eax = R32(c.esi + 0x3Cu);  // 0021C57E mov eax, [esi+0x3C]
        if (c.eax == 0) goto loc_0021C5AC;  // 0021C583 jz 0x0021C5AC
    }
    Push(c, c.edi);  // 0021C585 push edi
    c.eax = c.ebx;  // 0021C586 mov eax, ebx
    CallAt(c, 0x0021B390, 0x0021C58D);  // 0021C588 call 0x0021B390
    if (c.eax == 0) goto loc_0021C5AC;  // 0021C58F jz 0x0021C5AC
    c.esi = 0x1u;  // 0021C591 mov esi, 0x01
    c.eax = c.edi;  // 0021C596 mov eax, edi
    CallAt(c, 0x00200110, 0x0021C59D);  // 0021C598 call 0x00200110
    c.eax = R32(c.edi + 0x4u);  // 0021C59D mov eax, [edi+0x04]
    c.edx = 0u;  // 0021C5A0 xor edx, edx
    SetLow16(c.edx, uint32_t(R16(c.ebx)));  // 0021C5A2 mov dx, word ptr [ebx]
    Push(c, c.edx);  // 0021C5A5 push edx
    Push(c, c.eax);  // 0021C5A6 push eax
    CallAt(c, 0x00200960, 0x0021C5AC);  // 0021C5A7 call 0x00200960
loc_0021C5AC:
    c.edi = Pop(c);  // 0021C5AC pop edi
    c.esi = Pop(c);  // 0021C5AD pop esi
    c.ebx = Pop(c);  // 0021C5AE pop ebx
    c.esp = c.ebp;  // 0021C5AF mov esp, ebp
    c.ebp = Pop(c);  // 0021C5B1 pop ebp
    return Ret(c, 0x4);  // 0021C5B2 ret 0x04
}

// Actor_OrientToEnemyOrMotion (0021CB30): turns an actor toward its enemy when its path allows facing it, else along its motion or an idle facing
void Actor_OrientToEnemyOrMotion(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebx + 0x4u);  // 0021CB30 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0021CB33 mov ecx, [eax+0x04]
    c.esp = c.esp - 0x18u;  // 0021CB36 sub esp, 0x18
    ua = c.ecx; ub = 0x2u;
    Push(c, c.ebp);  // 0021CB3C push ebp
    c.ebp = R32(c.esp + 0x20u);  // 0021CB3D mov ebp, [esp+0x20]
    Push(c, c.esi);  // 0021CB41 push esi
    Push(c, c.edi);  // 0021CB42 push edi
    c.edi = 0xD3u;  // 0021CB43 mov edi, 0xD3
    if (ua != ub) goto loc_0021CB83;  // 0021CB48 jnz 0x0021CB83
    c.eax = R32(c.eax + 0x3Cu);  // 0021CB4A mov eax, [eax+0x3C]
    if (c.eax == 0) goto loc_0021CB83;  // 0021CB4F jz 0x0021CB83
    if (R32(c.ebx + 0x28u) == c.edi) goto loc_0021CB83;  // 0021CB54 jz 0x0021CB83
    Push(c, 0x3E8u);  // 0021CB56 push 0x3E8
    c.esi = c.ebx;  // 0021CB5B mov esi, ebx
    CallAt(c, 0x00212190, 0x0021CB62);  // 0021CB5D call 0x00212190
    c.xmm[1] = c.xmm[0];  // 0021CB62 movaps xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 0021CB65 xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0021CB6B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021CB86;  // 0021CB6F jp 0x0021CB86
loc_0021CB71:
    c.eax = c.ebp;  // 0021CB71 mov eax, ebp
    c.ecx = c.ebx;  // 0021CB73 mov ecx, ebx
    CallAt(c, 0x002052C0, 0x0021CB7A);  // 0021CB75 call 0x002052C0
    c.edi = Pop(c);  // 0021CB7A pop edi
    c.esi = Pop(c);  // 0021CB7B pop esi
    c.ebp = Pop(c);  // 0021CB7C pop ebp
    c.esp = c.esp + 0x18u;  // 0021CB7D add esp, 0x18
    return Ret(c, 0x4);  // 0021CB80 ret 0x04
loc_0021CB83:
    c.xmm[0] = X86Xmm{};  // 0021CB83 xorps xmm0, xmm0
loc_0021CB86:
    if (int16_t(uint32_t(R16(c.ebx + 0x740u))) <= int16_t(0x0u)) goto loc_0021CC80;  // 0021CB8E jle 0x0021CC80
    LoadSS(c, 1, R32(c.ebx + 0x2A0u));  // 0021CB94 movss xmm1, dword ptr [ebx+0x2A0]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0021CB9F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0021CBA3 jp 0x0021CBBA
        LoadSS(c, 1, R32(c.ebx + 0x2A4u));  // 0021CBA5 movss xmm1, dword ptr [ebx+0x2A4]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0021CBB0 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021CC80;  // 0021CBB4 jnp 0x0021CC80
    }
    c.eax = R32(c.ebx + 0x4u);  // 0021CBBA mov eax, [ebx+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 0021CBBD mov eax, [eax+0x3C]
    if (c.eax == 0) goto loc_0021CB71;  // 0021CBC2 jz 0x0021CB71
    if (R32(c.ebx + 0x28u) != c.edi) {  // 0021CBC7 jz 0x0021CBE2
        Push(c, 0x3E8u);  // 0021CBC9 push 0x3E8
        c.esi = c.ebx;  // 0021CBCE mov esi, ebx
        CallAt(c, 0x00212190, 0x0021CBD5);  // 0021CBD0 call 0x00212190
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0021CBDC lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021CB71;  // 0021CBE0 jnp 0x0021CB71
    }
    c.ecx = R32(c.ebx + 0x4u);  // 0021CBE2 mov ecx, [ebx+0x04]
    c.eax = R32(c.ecx + 0x3Cu);  // 0021CBE5 mov eax, [ecx+0x3C]
    c.eax = R32(c.eax);  // 0021CBE8 mov eax, [eax]
    c.edi = R32(c.ebx);  // 0021CBEA mov edi, [ebx]
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 0021CBEC movss xmm0, dword ptr [eax+0x140]
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 0021CBF4 movss xmm1, dword ptr [eax+0x144]
    LoadSS(c, 2, R32(c.eax + 0x148u));  // 0021CBFC movss xmm2, dword ptr [eax+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x140u);  // 0021CC04 subss xmm0, [edi+0x140]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x144u);  // 0021CC0C subss xmm1, [edi+0x144]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x148u);  // 0021CC14 subss xmm2, [edi+0x148]
    c.esi = c.esp + 0xCu;  // 0021CC1C lea esi, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0021CC20 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0021CC26 movss [esp+0x10], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0021CC2C movss [esp+0x14], xmm2
    CallAt(c, 0x00297770, 0x0021CC37);  // 0021CC32 call 0x00297770
    LoadSS(c, 0, R32(c.edi + 0x140u));  // 0021CC37 movss xmm0, dword ptr [edi+0x140]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0021CC3F movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edi + 0x144u));  // 0021CC45 movss xmm0, dword ptr [edi+0x144]
    c.edx = c.esi;  // 0021CC4D mov edx, esi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0021CC4F movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x148u));  // 0021CC55 movss xmm0, dword ptr [edi+0x148]
    Push(c, c.edx);  // 0021CC5D push edx
    c.esi = c.ebx + 0x3C0u;  // 0021CC5E lea esi, [ebx+0x3C0]
    c.edi = c.esp + 0x1Cu;  // 0021CC64 lea edi, [esp+0x1C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0021CC68 movss [esp+0x24], xmm0
    CallAt(c, 0x001FC540, 0x0021CC73);  // 0021CC6E call 0x001FC540
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0021CC75 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0021CB71;  // 0021CC7A jz 0x0021CB71
loc_0021CC80:
    c.eax = c.ebx;  // 0021CC80 mov eax, ebx
    Push(c, c.ebp);  // 0021CC82 push ebp
    CallAt(c, 0x0021BC00, 0x0021CC88);  // 0021CC83 call 0x0021BC00
    c.edi = Pop(c);  // 0021CC88 pop edi
    c.esi = Pop(c);  // 0021CC89 pop esi
    c.ebp = Pop(c);  // 0021CC8A pop ebp
    c.esp = c.esp + 0x18u;  // 0021CC8B add esp, 0x18
    return Ret(c, 0x4);  // 0021CC8E ret 0x04
}

// Actor_Exposed_ReacquireMove (0021E6A0): the exposed state's reacquire move: walks the trimmed path, stops to shoot when it can see the enemy
void Actor_Exposed_ReacquireMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0021E6A0 push ecx
    Push(c, c.ebx);  // 0021E6A1 push ebx
    Push(c, c.ebp);  // 0021E6A2 push ebp
    Push(c, c.esi);  // 0021E6A3 push esi
    Push(c, c.edi);  // 0021E6A4 push edi
    c.edi = c.eax;  // 0021E6A5 mov edi, eax
    c.eax = R32(c.edi + 0x830u);  // 0021E6A7 mov eax, [edi+0x830]
    Push(c, c.eax);  // 0021E6AD push eax
    c.eax = R32(c.edi + 0x4u);  // 0021E6AE mov eax, [edi+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 0021E6B1 mov eax, [eax+0x3C]
    c.ebx = 0u;  // 0021E6B4 xor ebx, ebx
    c.ebp = 0u;  // 0021E6B6 xor ebp, ebp
    ua = uint32_t(R16(c.edi + 0x740u)); ub = (c.ebp & 0xFFFF);
    c.esi = c.edi;  // 0021E6BF mov esi, edi
    SetLow8(c.ebx, (int16_t(ua) > int16_t(ub)) ? 1u : 0u);  // 0021E6C1 setnle bl
    CallAt(c, 0x00212190, 0x0021E6C9);  // 0021E6C4 call 0x00212190
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0021E6D0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0021E745;  // 0021E6D4 jnp 0x0021E745
    c.eax = c.edi;  // 0021E6D6 mov eax, edi
    CallAt(c, 0x0020EAF0, 0x0021E6DD);  // 0021E6D8 call 0x0020EAF0
    if (c.eax == 0) goto loc_0021E745;  // 0021E6DF jz 0x0021E745
    c.edx = R32(c.edi + 0x4u);  // 0021E6E1 mov edx, [edi+0x04]
    W16(c.esp + 0x10u, uint16_t((c.ebp & 0xFFFF)));  // 0021E6E4 mov word ptr [esp+0x10], bp
    c.ecx = R32(c.esp + 0x10u);  // 0021E6E9 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 0021E6ED push ecx
    Push(c, c.edx);  // 0021E6EE push edx
    CallAt(c, 0x00200960, 0x0021E6F4);  // 0021E6EF call 0x00200960
    c.ebx = R32(c.edi);  // 0021E6F4 mov ebx, [edi]
    c.esi = c.edi + 0x3C0u;  // 0021E6F6 lea esi, [edi+0x3C0]
    c.ebx = c.ebx + 0x140u;  // 0021E6FC add ebx, 0x140
    CallAt(c, 0x001FEE70, 0x0021E707);  // 0021E702 call 0x001FEE70
    W16(c.esi + 0x380u, uint16_t((c.ebp & 0xFFFF)));  // 0021E707 mov word ptr [esi+0x380], bp
    W16(c.esi + 0x382u, uint16_t((c.ebp & 0xFFFF)));  // 0021E70E mov word ptr [esi+0x382], bp
    W32(c.edi + 0x7C4u, c.ebp);  // 0021E715 mov [edi+0x7C4], ebp
    W32(c.edi + 0x28u, 0xC8u);  // 0021E71B mov dword ptr [edi+0x28], 0xC8
    c.eax = R32(0x98540Cu);  // 0021E722 mov eax, [0x0098540C]
    c.eax = c.eax + 1u;  // 0021E727 inc eax
    W32(c.edi + 0x2Cu, c.eax);  // 0021E728 mov [edi+0x2C], eax
    c.ecx = R32(0x98540Cu);  // 0021E72B mov ecx, [0x0098540C]
    c.ecx = c.ecx + 0x1F5u;  // 0021E731 add ecx, 0x1F5
    W32(c.edi + 0x34u, c.ecx);  // 0021E737 mov [edi+0x34], ecx
    CallAt(c, 0x0021D3C0, 0x0021E73F);  // 0021E73A call 0x0021D3C0
    c.edi = Pop(c);  // 0021E73F pop edi
    c.esi = Pop(c);  // 0021E740 pop esi
    c.ebp = Pop(c);  // 0021E741 pop ebp
    c.ebx = Pop(c);  // 0021E742 pop ebx
    c.ecx = Pop(c);  // 0021E743 pop ecx
    return Ret(c);  // 0021E744 ret
loc_0021E745:
    if (c.ebx != c.ebp) {  // 0021E747 jz 0x0021E79B
        Push(c, c.ebp);  // 0021E749 push ebp
        c.eax = c.edi;  // 0021E74A mov eax, edi
        W32(c.edi + 0x12Cu, 0x4u);  // 0021E74C mov dword ptr [edi+0x12C], 0x04
        CallAt(c, 0x00214C80, 0x0021E75B);  // 0021E756 call 0x00214C80
        ua = c.eax; ub = c.ebp;
        c.eax = c.eax - c.ebp;  // 0021E75B sub eax, ebp
        if (ua != ub) {  // 0021E75D jz 0x0021E789
            c.eax = c.eax - 1u;  // 0021E75F dec eax
            if (c.eax != 0) {  // 0021E760 jz 0x0021E777
                c.eax = c.eax - 1u;  // 0021E762 dec eax
                if (c.eax != 0) goto loc_0021E7A2;  // 0021E763 jnz 0x0021E7A2
                Push(c, 0x987BB8u);  // 0021E765 push 0x987BB8
                c.eax = c.edi;  // 0021E76A mov eax, edi
                CallAt(c, 0x00201A80, 0x0021E771);  // 0021E76C call 0x00201A80
                c.edi = Pop(c);  // 0021E771 pop edi
                c.esi = Pop(c);  // 0021E772 pop esi
                c.ebp = Pop(c);  // 0021E773 pop ebp
                c.ebx = Pop(c);  // 0021E774 pop ebx
                c.ecx = Pop(c);  // 0021E775 pop ecx
                return Ret(c);  // 0021E776 ret
            }
            c.esi = 0x987BB8u;  // 0021E777 mov esi, 0x987BB8
            c.eax = c.edi;  // 0021E77C mov eax, edi
            CallAt(c, 0x00203DE0, 0x0021E783);  // 0021E77E call 0x00203DE0
            c.edi = Pop(c);  // 0021E783 pop edi
            c.esi = Pop(c);  // 0021E784 pop esi
            c.ebp = Pop(c);  // 0021E785 pop ebp
            c.ebx = Pop(c);  // 0021E786 pop ebx
            c.ecx = Pop(c);  // 0021E787 pop ecx
            return Ret(c);  // 0021E788 ret
        }
        Push(c, 0x987BB8u);  // 0021E789 push 0x987BB8
        c.eax = c.edi;  // 0021E78E mov eax, edi
        CallAt(c, 0x00201A10, 0x0021E795);  // 0021E790 call 0x00201A10
        c.edi = Pop(c);  // 0021E795 pop edi
        c.esi = Pop(c);  // 0021E796 pop esi
        c.ebp = Pop(c);  // 0021E797 pop ebp
        c.ebx = Pop(c);  // 0021E798 pop ebx
        c.ecx = Pop(c);  // 0021E799 pop ecx
        return Ret(c);  // 0021E79A ret
    }
    c.ebx = c.edi;  // 0021E79B mov ebx, edi
    CallAt(c, 0x00213EF0, 0x0021E7A2);  // 0021E79D call 0x00213EF0
loc_0021E7A2:
    c.edi = Pop(c);  // 0021E7A2 pop edi
    c.esi = Pop(c);  // 0021E7A3 pop esi
    c.ebp = Pop(c);  // 0021E7A4 pop ebp
    c.ebx = Pop(c);  // 0021E7A5 pop ebx
    c.ecx = Pop(c);  // 0021E7A6 pop ecx
    return Ret(c);  // 0021E7A7 ret
}

// Actor_Grenade_ThrowBack (0021F580): the grenade throw-back state: runs its anim script and movement, merging the state transitions
void Actor_Grenade_ThrowBack(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0021F580 push ebx
    Push(c, c.esi);  // 0021F581 push esi
    c.esi = c.eax;  // 0021F582 mov esi, eax
    c.eax = R32(c.esi + 0x280u);  // 0021F584 mov eax, [esi+0x280]
    ua = c.eax;
    W32(c.esi + 0x254u, 0x987B58u);  // 0021F58C mov dword ptr [esi+0x254], 0x987B58
    if (ua != 0) {  // 0021F596 jz 0x0021F5A0
        W32(c.esi + 0x27Cu, c.eax);  // 0021F598 mov [esi+0x27C], eax
        goto loc_0021F5AA;  // 0021F59E jmp 0x0021F5AA
    }
    W32(c.esi + 0x27Cu, 0x7u);  // 0021F5A0 mov dword ptr [esi+0x27C], 0x07
loc_0021F5AA:
    c.ebx = 0x1u;  // 0021F5AA mov ebx, 0x01
    W8(c.esi + 0x285u, uint8_t((c.ebx & 0xFF)));  // 0021F5AF mov byte ptr [esi+0x285], bl
    CallAt(c, 0x00205DD0, 0x0021F5BA);  // 0021F5B5 call 0x00205DD0
    c.ecx = R32(c.esi + 0x24Cu);  // 0021F5BA mov ecx, [esi+0x24C]
    c.eax = c.ecx;  // 0021F5C0 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 0021F5C2 and eax, 0xFF
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021F630;  // 0021F5CC jnl 0x0021F630
    Push(c, c.edi);  // 0021F5CE push edi
    c.edi = R32(c.eax * 8 + 0x8DD22Cu);  // 0021F5CF mov edi, [eax*8+0x8DD22C]
    c.edx = c.ecx;  // 0021F5D6 mov edx, ecx
    c.edx = c.edx >> 8u;  // 0021F5D8 shr edx, 0x08
    ua = c.edx; ub = c.edi;
    c.edi = Pop(c);  // 0021F5DD pop edi
    if (ua != ub) goto loc_0021F630;  // 0021F5DE jnz 0x0021F630
    c.edx = R32(c.eax * 8 + 0x8DD228u);  // 0021F5E0 mov edx, [eax*8+0x8DD228]
    if (c.edx == 0) goto loc_0021F630;  // 0021F5E9 jz 0x0021F630
    c.eax = c.ecx;  // 0021F5EB mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 0021F5ED and eax, 0xFF
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_0021F630;  // 0021F5F7 jnl 0x0021F630
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);  // 0021F5F9 mov edx, [eax*8+0x8DD22C]
    c.ecx = c.ecx >> 8u;  // 0021F600 shr ecx, 0x08
    if (c.ecx != c.edx) goto loc_0021F630;  // 0021F605 jnz 0x0021F630
    c.eax = R32(c.eax * 8 + 0x8DD228u);  // 0021F607 mov eax, [eax*8+0x8DD228]
    if (c.eax == 0) goto loc_0021F630;  // 0021F610 jz 0x0021F630
    c.eax = R32(c.eax + 0x10u);  // 0021F612 mov eax, [eax+0x10]
    c.eax = c.eax >> 3u;  // 0021F615 shr eax, 0x03
    SetLow8(c.eax, ~(c.eax & 0xFF));  // 0021F618 not al
    c.eax = c.eax & c.ebx;  // 0021F61A and eax, ebx
    if (c.eax == 0) goto loc_0021F630;  // 0021F61E jz 0x0021F630
    c.ebx = R32(c.esp + 0xCu);  // 0021F620 mov ebx, [esp+0x0C]
    c.eax = c.esi;  // 0021F624 mov eax, esi
    CallAt(c, 0x0021EA60, 0x0021F62B);  // 0021F626 call 0x0021EA60
    c.esi = Pop(c);  // 0021F62B pop esi
    c.eax = 0u;  // 0021F62C xor eax, eax
    c.ebx = Pop(c);  // 0021F62E pop ebx
    return Ret(c);  // 0021F62F ret
loc_0021F630:
    c.eax = R32(c.esi + 0xA0u);  // 0021F630 mov eax, [esi+0xA0]
    W32(c.esi + c.eax * 8 + 0x38u, c.ebx);  // 0021F636 mov [esi+eax*8+0x38], ebx
    c.ecx = R32(c.esi + 0xA0u);  // 0021F63A mov ecx, [esi+0xA0]
    W32(c.esi + c.ecx * 8 + 0x3Cu, 0x2u);  // 0021F640 mov dword ptr [esi+ecx*8+0x3C], 0x02
    c.edx = R32(c.esi + 0xA0u);  // 0021F648 mov edx, [esi+0xA0]
    c.edx = c.edx + 1u;  // 0021F64E inc edx
    c.eax = c.esi;  // 0021F64F mov eax, esi
    W32(c.esi + 0xA0u, c.edx);  // 0021F651 mov [esi+0xA0], edx
    CallAt(c, 0x001FD860, 0x0021F65C);  // 0021F657 call 0x001FD860
    c.edx = R32(c.esi + 0xBCu);  // 0021F65C mov edx, [esi+0xBC]
    W32(c.esi + c.edx * 4 + 0xA4u, 0x2u);  // 0021F662 mov dword ptr [esi+edx*4+0xA4], 0x02
    c.eax = R32(c.esi + 0x1310u);  // 0021F66D mov eax, [esi+0x1310]
    if (c.eax == 0) goto loc_0021F6C8;  // 0021F675 jz 0x0021F6C8
    c.esi = R32(c.esi);  // 0021F677 mov esi, [esi]
    if (R32(c.eax + 0x378u) != c.esi) goto loc_0021F6C8;  // 0021F67F jnz 0x0021F6C8
    if ((uint32_t(R8(c.eax + 0xD4u)) & (c.ebx & 0xFF)) == 0) goto loc_0021F6C8;  // 0021F687 jz 0x0021F6C8
    c.eax = R32(c.esi + 0x25Cu);  // 0021F689 mov eax, [esi+0x25C]
    if (c.eax != 0) {  // 0021F691 jz 0x0021F698
        c.eax = c.eax + 0x6u;  // 0021F693 add eax, 0x06
        goto loc_0021F69A;  // 0021F696 jmp 0x0021F69A
    }
    c.eax = 0u;  // 0021F698 xor eax, eax
loc_0021F69A:
    x87_push(c, double(F(c.esi + 0x148u)));  // 0021F69A fld [esi+0x148]
    c.esp = c.esp - 0x18u;  // 0021F6A0 sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0021F6A3 fstp [esp+0x10]
    x87_push(c, double(F(c.esi + 0x144u)));  // 0021F6A7 fld [esi+0x144]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0021F6AD fstp [esp+0x08]
    x87_push(c, double(F(c.esi + 0x140u)));  // 0021F6B1 fld [esi+0x140]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0021F6B7 fstp [esp]
    Push(c, c.eax);  // 0021F6BA push eax
    Push(c, 0x83D008u);  // 0021F6BB push 0x83D008
    CallAt(c, 0x002A93D0, 0x0021F6C5);  // 0021F6C0 call 0x002A93D0
    c.esp = c.esp + 0x20u;  // 0021F6C5 add esp, 0x20
loc_0021F6C8:
    c.esi = Pop(c);  // 0021F6C8 pop esi
    c.eax = c.ebx;  // 0021F6C9 mov eax, ebx
    c.ebx = Pop(c);  // 0021F6CB pop ebx
    return Ret(c);  // 0021F6CC ret
}

// Actor_Grenade_ReactToDistance (0021F790): reacts to a grenade by its distance: throws it back, flees or stands as Actor_Grenade_ChooseReaction says
void Actor_Grenade_ReactToDistance(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 0021F790 push ecx
    c.eax = R32(c.edi + 0x1310u);  // 0021F791 mov eax, [edi+0x1310]
    c.ecx = R32(c.eax + 0x378u);  // 0021F797 mov ecx, [eax+0x378]
    if (c.ecx != 0) goto loc_0021F7B9;  // 0021F79F jnz 0x0021F7B9
    c.eax = R32(c.edi + 0x1324u);  // 0021F7A1 mov eax, [edi+0x1324]
    if (c.eax != 0) goto loc_0021F7B9;  // 0021F7A9 jnz 0x0021F7B9
    Push(c, c.edi);  // 0021F7AB push edi
    CallAt(c, 0x0021AF20, 0x0021F7B1);  // 0021F7AC call 0x0021AF20
    if (c.eax != 0) goto loc_0021F91B;  // 0021F7B3 jnz 0x0021F91B
loc_0021F7B9:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1364u)));  // 0021F7B9 mov al, byte ptr [edi+0x1364]
    ua = (c.eax & 0xFF);
    c.ecx = R32(c.edi);  // 0021F7C1 mov ecx, [edi]
    if (ua != 0) goto loc_0021F7DE;  // 0021F7C3 jnz 0x0021F7DE
    c.edx = R32(c.edi + 0x1368u);  // 0021F7C5 mov edx, [edi+0x1368]
    if (c.edx == R32(0x98540Cu)) goto loc_0021F7DE;  // 0021F7D1 jz 0x0021F7DE
loc_0021F7D3:
    Push(c, 0x0u);  // 0021F7D3 push 0x00
    c.eax = c.edi;  // 0021F7D5 mov eax, edi
    CallAt(c, 0x0021E120, 0x0021F7DC);  // 0021F7D7 call 0x0021E120
    c.ecx = Pop(c);  // 0021F7DC pop ecx
    return Ret(c);  // 0021F7DD ret
loc_0021F7DE:
    c.eax = R32(c.edi + 0x1310u);  // 0021F7DE mov eax, [edi+0x1310]
    LoadSS(c, 2, R32(c.eax + 0x2C4u));  // 0021F7E4 movss xmm2, dword ptr [eax+0x2C4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x144u);  // 0021F7EC subss xmm2, [ecx+0x144]
    LoadSS(c, 1, R32(c.eax + 0x2C0u));  // 0021F7F4 movss xmm1, dword ptr [eax+0x2C0]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x140u);  // 0021F7FC subss xmm1, [ecx+0x140]
    LoadSS(c, 0, R32(c.eax + 0x2C8u));  // 0021F804 movss xmm0, dword ptr [eax+0x2C8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x148u);  // 0021F80C subss xmm0, [ecx+0x148]
    c.eax = c.eax + 0x2C0u;  // 0021F814 add eax, 0x2C0
    c.xmm[3] = c.xmm[2];  // 0021F819 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];  // 0021F81C mulss xmm3, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[0].f[0];  // 0021F820 mulss xmm0, xmm0
    c.xmm[2] = c.xmm[1];  // 0021F824 movaps xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 0021F827 mulss xmm2, xmm1
    c.xmm[1].f[0] = float(int32_t(R32(0x8DB49Cu)));  // 0021F82B cvtsi2ss xmm1, [0x008DB49C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 0021F833 addss xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0021F837 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0021F83B divss xmm0, xmm1
    LoadSS(c, 1, R32(0x83066Cu));  // 0021F83F movss xmm1, dword ptr [0x0083066C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_0021F7D3;  // 0021F84A jnbe 0x0021F7D3
    LoadSS(c, 1, R32(0x83ED28u));  // 0021F84C movss xmm1, dword ptr [0x0083ED28]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    Push(c, c.esi);  // 0021F857 push esi
    if (fa > fb) {  // 0021F858 jbe 0x0021F8E6
        c.eax = R32(0x8D5A70u);  // 0021F85E mov eax, [0x008D5A70]
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x343FDu));  // 0021F863 imul eax, eax, 0x343FD
        c.eax = c.eax + 0x269EC3u;  // 0021F869 add eax, 0x269EC3
        W32(0x8D5A70u, c.eax);  // 0021F86E mov [0x008D5A70], eax
        c.eax = c.eax >> 17u;  // 0021F873 shr eax, 0x11
        ua = c.eax;
        W32(c.esp + 0x4u, c.eax);  // 0021F878 mov [esp+0x04], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0021F87C fild [esp+0x04]
        if (int32_t(ua) < 0) {  // 0021F880 jnl 0x0021F888
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0021F882 fadd [0x0083EB2C]
        }
        LoadSS(c, 2, R32(0x83EB20u));  // 0021F888 movss xmm2, dword ptr [0x0083EB20]
        FstpF(c, c.esp + 0x4u);  // 0021F890 fstp [esp+0x04]
        c.xmm[3] = X86Xmm{};  // 0021F894 xorps xmm3, xmm3
        c.xmm[1] = c.xmm[2];  // 0021F897 movaps xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0021F89A subss xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] * F(c.esp + 0x4u);  // 0021F89E mulss xmm1, [esp+0x04]
        c.xmm[1].f[0] = c.xmm[1].f[0] / F(0x83EBC8u);  // 0021F8A4 divss xmm1, [0x0083EBC8]
        c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 0021F8AC addss xmm1, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 0021F8B0 subss xmm2, xmm0
        if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 0021F8B7 jbe 0x0021F8C5
            Push(c, 0x0u);  // 0021F8B9 push 0x00
            c.eax = c.edi;  // 0021F8BB mov eax, edi
            CallAt(c, 0x0021E120, 0x0021F8C2);  // 0021F8BD call 0x0021E120
            c.esi = Pop(c);  // 0021F8C2 pop esi
            c.ecx = Pop(c);  // 0021F8C3 pop ecx
            return Ret(c);  // 0021F8C4 ret
        }
        W32(c.edi + 0x28u, 0x25Au);  // 0021F8C5 mov dword ptr [edi+0x28], 0x25A
        c.eax = R32(0x98540Cu);  // 0021F8CC mov eax, [0x0098540C]
        c.eax = c.eax + 1u;  // 0021F8D1 inc eax
        W32(c.edi + 0x2Cu, c.eax);  // 0021F8D2 mov [edi+0x2C], eax
        c.ecx = R32(0x98540Cu);  // 0021F8D5 mov ecx, [0x0098540C]
        c.ecx = c.ecx + 0x1F5u;  // 0021F8DB add ecx, 0x1F5
        W32(c.edi + 0x34u, c.ecx);  // 0021F8E1 mov [edi+0x34], ecx
        goto loc_0021F904;  // 0021F8E4 jmp 0x0021F904
    }
    W32(c.edi + 0x28u, 0x25Au);  // 0021F8E6 mov dword ptr [edi+0x28], 0x25A
    c.edx = R32(0x98540Cu);  // 0021F8ED mov edx, [0x0098540C]
    c.edx = c.edx + 1u;  // 0021F8F3 inc edx
    W32(c.edi + 0x2Cu, c.edx);  // 0021F8F4 mov [edi+0x2C], edx
    c.eax = R32(0x98540Cu);  // 0021F8F7 mov eax, [0x0098540C]
    c.eax = c.eax + 0x1F5u;  // 0021F8FC add eax, 0x1F5
    W32(c.edi + 0x34u, c.eax);  // 0021F901 mov [edi+0x34], eax
loc_0021F904:
    c.eax = c.edi;  // 0021F904 mov eax, edi
    c.esi = 0x987BC8u;  // 0021F906 mov esi, 0x987BC8
    W32(c.edi + 0x12Cu, 0x1u);  // 0021F90B mov dword ptr [edi+0x12C], 0x01
    CallAt(c, 0x00203DE0, 0x0021F91A);  // 0021F915 call 0x00203DE0
    c.esi = Pop(c);  // 0021F91A pop esi
loc_0021F91B:
    c.ecx = Pop(c);  // 0021F91B pop ecx
    return Ret(c);  // 0021F91C ret
}

// Actor_Exposed_ReacquireNode (0021FEF0): the exposed state's reacquire: picks a cover node that can see the enemy and paths to it, claiming it
void Actor_Exposed_ReacquireNode(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 0021FEF0 sub esp, 0x18
    Push(c, c.ebx);  // 0021FEF3 push ebx
    c.ebx = c.eax;  // 0021FEF4 mov ebx, eax
    CallAt(c, 0x0021E7C0, 0x0021FEFB);  // 0021FEF6 call 0x0021E7C0
    if ((c.eax & 0xFF) != 0) goto loc_00220020;  // 0021FEFD jnz 0x00220020
    c.eax = R32(c.ebx + 0x2Cu);  // 0021FF03 mov eax, [ebx+0x2C]
    if (c.eax != 0) {  // 0021FF08 jz 0x0021FF32
        c.eax = R32(c.ebx + 0x4u);  // 0021FF0A mov eax, [ebx+0x04]
        Push(c, 0x1FD2B0u);  // 0021FF0D push 0x1FD2B0
        Push(c, 0x0u);  // 0021FF12 push 0x00
        W32(c.ebx + 0x2Cu, 0x0u);  // 0021FF14 mov dword ptr [ebx+0x2C], 0x00
        c.ecx = R32(c.eax + 0x18u);  // 0021FF1B mov ecx, [eax+0x18]
        Push(c, 0x42A00000u);  // 0021FF1E push 0x42A00000
        c.eax = c.eax + 0xCu;  // 0021FF23 add eax, 0x0C
        Push(c, c.ecx);  // 0021FF26 push ecx
        Push(c, c.eax);  // 0021FF27 push eax
        c.eax = 0x2000u;  // 0021FF28 mov eax, 0x2000
        CallAt(c, 0x001FFE10, 0x0021FF32);  // 0021FF2D call 0x001FFE10
    }
    c.eax = R32(c.ebx + 0x818u);  // 0021FF32 mov eax, [ebx+0x818]
    if (c.eax == 0) goto loc_00220025;  // 0021FF3A jz 0x00220025
    c.eax = c.eax - 1u;  // 0021FF40 dec eax
    Push(c, c.esi);  // 0021FF41 push esi
    W32(c.ebx + 0x818u, c.eax);  // 0021FF42 mov [ebx+0x818], eax
    Push(c, c.edi);  // 0021FF48 push edi
    c.edi = R32(c.ebx + c.eax * 4 + 0x7F0u);  // 0021FF49 mov edi, [ebx+eax*4+0x7F0]
    c.eax = R32(c.ebx + 0x4u);  // 0021FF50 mov eax, [ebx+0x04]
    if (R32(c.edi + 0x4u) != c.eax) {  // 0021FF56 jz 0x0021FF74
        c.edx = R32(c.eax + 0x4u);  // 0021FF58 mov edx, [eax+0x04]
        c.ecx = R32(0x98540Cu);  // 0021FF5B mov ecx, [0x0098540C]
        if (int32_t(c.ecx) <= int32_t(R32(c.edi + c.edx * 4 + 0x8u))) goto loc_0022001E;  // 0021FF65 jle 0x0022001E
        if (int32_t(c.ecx) <= int32_t(R32(c.edi + 0x8u))) goto loc_0022001E;  // 0021FF6E jle 0x0022001E
    }
    LoadSS(c, 0, R32(c.edi + 0x44u));  // 0021FF74 movss xmm0, dword ptr [edi+0x44]
    c.eax = R32(c.eax + 0x3Cu);  // 0021FF79 mov eax, [eax+0x3C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0021FF7C movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x48u));  // 0021FF82 movss xmm0, dword ptr [edi+0x48]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0021FF87 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4Cu));  // 0021FF8D movss xmm0, dword ptr [edi+0x4C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x830C1Cu);  // 0021FF92 addss xmm0, [0x00830C1C]
    c.ecx = c.esp + 0x18u;  // 0021FF9A lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0021FF9E movss [esp+0x14], xmm0
    CallAt(c, 0x002066E0, 0x0021FFA9);  // 0021FFA4 call 0x002066E0
    c.eax = R32(c.ebx + 0x4u);  // 0021FFA9 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x3Cu);  // 0021FFAC mov ecx, [eax+0x3C]
    c.edx = R32(c.ecx);  // 0021FFAF mov edx, [ecx]
    c.eax = R32(c.edx + 0x224u);  // 0021FFB1 mov eax, [edx+0x224]
    c.xmm[4] = X86Xmm{};  // 0021FFB7 xorps xmm4, xmm4
    Push(c, c.eax);  // 0021FFBA push eax
    c.ecx = c.esp + 0x1Cu;  // 0021FFBB lea ecx, [esp+0x1C]
    c.edx = c.esp + 0x10u;  // 0021FFBF lea edx, [esp+0x10]
    c.esi = c.ebx;  // 0021FFC3 mov esi, ebx
    CallAt(c, 0x0020A5D0, 0x0021FFCA);  // 0021FFC5 call 0x0020A5D0
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0021FFD1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0022001E;  // 0021FFD5 jnp 0x0022001E
    Push(c, 0x1u);  // 0021FFD7 push 0x01
    Push(c, 0x1u);  // 0021FFD9 push 0x01
    Push(c, 0x0u);  // 0021FFDB push 0x00
    Push(c, c.edi);  // 0021FFDD push edi
    CallAt(c, 0x00219E60, 0x0021FFE3);  // 0021FFDE call 0x00219E60
    if (c.eax == 0) goto loc_0022001E;  // 0021FFE5 jz 0x0022001E
    c.ecx = R32(c.ebx + 0x4u);  // 0021FFE7 mov ecx, [ebx+0x04]
    c.eax = 0u;  // 0021FFEA xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.edi)));  // 0021FFEC mov ax, word ptr [edi]
    Push(c, c.eax);  // 0021FFEF push eax
    Push(c, c.ecx);  // 0021FFF0 push ecx
    CallAt(c, 0x00200960, 0x0021FFF6);  // 0021FFF1 call 0x00200960
    W32(c.ebx + 0x818u, 0x0u);  // 0021FFF6 mov dword ptr [ebx+0x818], 0x00
    W32(c.ebx + 0x28u, 0xD3u);  // 00220000 mov dword ptr [ebx+0x28], 0xD3
    c.edx = R32(0x98540Cu);  // 00220007 mov edx, [0x0098540C]
    c.edx = c.edx + 1u;  // 0022000D inc edx
    W32(c.ebx + 0x2Cu, c.edx);  // 0022000E mov [ebx+0x2C], edx
    c.eax = R32(0x98540Cu);  // 00220011 mov eax, [0x0098540C]
    c.eax = c.eax + 0x1F5u;  // 00220016 add eax, 0x1F5
    W32(c.ebx + 0x34u, c.eax);  // 0022001B mov [ebx+0x34], eax
loc_0022001E:
    c.edi = Pop(c);  // 0022001E pop edi
    c.esi = Pop(c);  // 0022001F pop esi
loc_00220020:
    c.ebx = Pop(c);  // 00220020 pop ebx
    c.esp = c.esp + 0x18u;  // 00220021 add esp, 0x18
    return Ret(c);  // 00220024 ret
loc_00220025:
    W32(c.ebx + 0x28u, R32(c.ebx + 0x28u) + 1u);  // 00220025 inc [ebx+0x28]
    c.ecx = R32(0x98540Cu);  // 00220028 mov ecx, [0x0098540C]
    c.ecx = c.ecx + 1u;  // 0022002E inc ecx
    W32(c.ebx + 0x2Cu, c.ecx);  // 0022002F mov [ebx+0x2C], ecx
    c.edx = R32(0x98540Cu);  // 00220032 mov edx, [0x0098540C]
    c.edx = c.edx + 0x1F5u;  // 00220038 add edx, 0x1F5
    W32(c.ebx + 0x34u, c.edx);  // 0022003E mov [ebx+0x34], edx
    c.ebx = Pop(c);  // 00220041 pop ebx
    c.esp = c.esp + 0x18u;  // 00220042 add esp, 0x18
    return Ret(c);  // 00220045 ret
}
}  // namespace decomp

DECOMP_FUNC(00205010) { decomp::Actor_Grenade_Combat(ctx); }
DECOMP_FUNC(00205160) { decomp::Actor_ClampShotDirToCone(ctx); }
DECOMP_FUNC(002065B0) { decomp::Actor_ApplySpawnTemplate(ctx); }
DECOMP_FUNC(00207780) { decomp::G_TouchTriggers(ctx); }
DECOMP_FUNC(00209700) { decomp::Actor_FindNearestNode(ctx); }
DECOMP_FUNC(00211970) { decomp::Actor_Grenade_FindThrowbackVelocity(ctx); }
DECOMP_FUNC(00213EF0) { decomp::Actor_Exposed_ReacquireLast(ctx); }
DECOMP_FUNC(00214A90) { decomp::Actor_SendPointEvent(ctx); }
DECOMP_FUNC(0021C500) { decomp::Actor_SetGoalNodeAndTakeCover(ctx); }
DECOMP_FUNC(0021CB30) { decomp::Actor_OrientToEnemyOrMotion(ctx); }
DECOMP_FUNC(0021E6A0) { decomp::Actor_Exposed_ReacquireMove(ctx); }
DECOMP_FUNC(0021F580) { decomp::Actor_Grenade_ThrowBack(ctx); }
DECOMP_FUNC(0021F790) { decomp::Actor_Grenade_ReactToDistance(ctx); }
DECOMP_FUNC(0021FEF0) { decomp::Actor_Exposed_ReacquireNode(ctx); }
