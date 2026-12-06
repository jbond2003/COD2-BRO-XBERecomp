// The AI soldiers (actors) and their sentients: the per-sentient records an actor keeps (positions, attack and
// last-known times), the state stack's transitions and a few state callbacks, the anim scripts to run, the path
// copies and lookahead, the actor and sentient lists by team and the path node handles.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>
#include <utility>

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

// the cached candidates (eax: +0x430 mins, +0x440 maxs, the lists at +0x450 and +0x454) cover the box from the two
// corners (the first two arguments, 16 bytes each, either order) grown by the radius (the third; its height by
// the radius times 0x0083eba8) within the slack at 0x0082e3c0 on x, y and z: then 0x002c6630 filters them into the
// box for the last three arguments, and al is 1. xmm0..xmm3 as the game leaves them
uint32_t G_FilterCachedCandidates(uint32_t cache, uint32_t a, uint32_t b, float radius, uint32_t mask, uint32_t out,
                                  uint32_t list) {
    X86Context& ctx = *t_ctx;
    if (cache == 0) return 0;
    const uint32_t first = at<uint32_t>(cache, 0x450);
    if (first == 0) return cache & ~0xFFu;
    const uint32_t second = at<uint32_t>(cache, 0x454);
    if (second == 0) return cache & ~0xFFu;
    float lo[4], hi[4], wide[4], over[4];
    uint32_t inside = 0;
    const float h = radius * g(0x0083EBA8);
    for (uint32_t i = 0; i < 4; i++) {
        const float p = at<float>(a, i * 4), q = at<float>(b, i * 4);
        const float grow = i == 2 ? h : radius;
        hi[i] = p > q ? p : q;
        lo[i] = p < q ? p : q;
        lo[i] = lo[i] - (i == 2 ? 0.0f : radius);
        hi[i] = hi[i] + grow;
        wide[i] = hi[i] - at<float>(cache, 0x440 + i * 4);
        over[i] = at<float>(cache, 0x430 + i * 4) - lo[i];
        over[i] = over[i] > wide[i] ? over[i] : wide[i];
        if (over[i] < at<float>(0x0082E3C0, i * 4)) inside |= 1u << i;
    }
    for (uint32_t i = 0; i < 4; i++) {
        ctx.xmm[0].u[i] = at<uint32_t>(0x0082E3C0, i * 4);
        ctx.xmm[1].u[i] = Bits(lo[i]);
        ctx.xmm[2].u[i] = Bits(wide[i]);
        ctx.xmm[3].u[i] = (inside >> i) & 1 ? 0xFFFFFFFFu : 0;
    }
    if ((inside & 7) != 7) return 0;
    GuestArray<float, 4> box_lo({lo[0], lo[1], lo[2], lo[3]});
    GuestArray<float, 4> box_hi({hi[0], hi[1], hi[2], hi[3]});
    const uint32_t eax = CallRegs(0x002C6630, {{&X86Context::eax, list}, {&X86Context::ecx, second}},
                                  {box_lo.addr(), box_hi.addr(), mask, first, out});
    return (eax & ~0xFFu) | 1;
}

// flag 0x10 of the path's +0x3bc, as 0 or 1
uint32_t Path_Flag10(uint32_t path) { return (at<uint32_t>(path, 0x3BC) >> 4) & 1; }

// flag 0x40 of the path's +0x3bc, as 0 or 1
uint32_t Path_Flag40(uint32_t path) { return (at<uint32_t>(path, 0x3BC) >> 6) & 1; }

// flag 1 of the path's +0x3bc
uint32_t Path_Flag1(uint32_t path) { return at<uint32_t>(path, 0x3BC) & 1; }

// the path's current corner (+0x386) is past the first
uint32_t Path_PastFirstCorner(uint32_t path) { return at<int16_t>(path, 0x386) > 0 ? 1 : 0; }

// the path has corners (+0x380)
uint32_t Path_HasCorners(uint32_t path) { return at<int16_t>(path, 0x380) > 0 ? 1 : 0; }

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

// for a path with corners: out gets the corner count plus one and -2, and the answer is 1; else 0
uint32_t Path_GetCornerRange(uint32_t path, uint32_t out) {
    if (at<int16_t>(path, 0x380) == 0) return 0;
    at<int32_t>(out, 4) = -2;
    at<int32_t>(out, 0) = int32_t(at<int16_t>(path, 0x380)) + 1;
    return 1;
}

// clears the actor's +0x1e8 and takes value as its +0x200 when it is above 0x0083eb5c
void Actor_SetValue200(uint32_t actor, float value) {
    at<uint32_t>(actor, 0x1E8) = 0;
    if (value > g(0x0083EB5C)) at<float>(actor, 0x200) = value;
}

// keeps value at 0x00926d4c
uint32_t AI_SetGlobal926D4C(uint32_t value) {
    title_global<uint32_t>(0x00926D4C) = value;
    return value;
}

// sets +4 of the object to value when it differs
void Sentient_SetField4(uint32_t object, uint32_t value) {
    if (at<uint32_t>(object, 4) != value) at<uint32_t>(object, 4) = value;
}

// the entry of the table at 0x008ff02c
uint32_t AI_TableEntry8FF02C(uint32_t index) { return title_global<uint32_t>(0x008FF02C + index * 4); }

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

// clears +8 of the object when it is value; ecx as the game leaves it
uint32_t AI_ClearField8If(uint32_t object, uint32_t value) {
    const uint32_t ecx = at<uint32_t>(object, 8);
    if (ecx == value) at<uint32_t>(object, 8) = 0;
    return ecx;
}

// +8 of the object becomes +8 of other when its +4 is value, else 0
void AI_CopyField8If(uint32_t object, uint32_t value, uint32_t other) {
    at<uint32_t>(object, 8) = at<uint32_t>(object, 4) == value ? at<uint32_t>(other, 8) : 0;
}

// xmm0 times 0x0083eb38 as an integer from -500 to 1000; xmm0 as the game leaves it
uint32_t AI_ScaleToClampedInt(float value) {
    const float v = value * g(0x0083EB38);
    t_ctx->xmm[0].u[0] = Bits(v);  // mulss: the other lanes stay
    int32_t r = sse_cvtt(v);
    if (r < -500) return uint32_t(-500);
    if (r > 1000) r = 1000;
    return uint32_t(r);
}

// a sort compare by +4, highest first: b's +4 less a's
uint32_t AI_CompareField4Descending(uint32_t a, uint32_t b) { return uint32_t(Wrap(at<uint32_t>(b, 4) - at<uint32_t>(a, 4))); }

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

}  // namespace decomp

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

// the cache in eax, the box, radius, mask, output and list on the stack; the answer in al
DECOMP_FUNC(00203F60) {
    ctx.eax = decomp::G_FilterCachedCandidates(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::ArgF(ctx, 2),
                                               decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// the path in eax; the flag in eax
DECOMP_FUNC(001FB000) {
    ctx.eax = decomp::Path_Flag10(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the path in ecx; the answer in eax
DECOMP_FUNC(001FB010) {
    ctx.eax = decomp::Path_PastFirstCorner(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the path in eax; the flag in eax
DECOMP_FUNC(001FB020) {
    ctx.eax = decomp::Path_Flag40(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the path in eax; the flag in eax
DECOMP_FUNC(001FB030) {
    ctx.eax = decomp::Path_Flag1(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the path in ecx; the answer in eax
DECOMP_FUNC(001FB040) {
    ctx.eax = decomp::Path_HasCorners(ctx.ecx);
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

// the path in ecx, out in eax; the answer in eax
DECOMP_FUNC(001FB0B0) {
    const uint32_t out = ctx.eax;
    ctx.eax = decomp::Path_GetCornerRange(ctx.ecx, out);
    if (ctx.eax) ctx.ecx = decomp::at<uint32_t>(out, 0);
    decomp::ReturnCdecl(ctx);
}

// the actor in eax, the value in xmm0
DECOMP_FUNC(001FB0E0) {
    decomp::Actor_SetValue200(ctx.eax, std::bit_cast<float>(ctx.xmm[0].u[0]));
    decomp::ReturnCdecl(ctx);
}

// the value on the stack, also in eax
DECOMP_FUNC(001FA100) {
    ctx.eax = decomp::AI_SetGlobal926D4C(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the object in ecx, the value in eax
DECOMP_FUNC(001FA4F0) {
    decomp::Sentient_SetField4(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the index in eax; the entry in eax
DECOMP_FUNC(001FA500) {
    ctx.eax = decomp::AI_TableEntry8FF02C(ctx.eax);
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

// the object in eax, the value in edx
DECOMP_FUNC(001FA620) {
    ctx.ecx = decomp::AI_ClearField8If(ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the object in eax, the value in edx, the other on the stack
DECOMP_FUNC(001FA630) {
    const uint32_t ecx = decomp::at<uint32_t>(ctx.eax, 4);
    const bool same = ecx == ctx.edx;
    decomp::AI_CopyField8If(ctx.eax, ctx.edx, decomp::Arg(ctx, 0));
    ctx.ecx = same ? decomp::at<uint32_t>(ctx.eax, 8) : ecx;
    if (same) ctx.edx = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// the value in xmm0; the integer in eax
DECOMP_FUNC(001FA650) {
    ctx.eax = decomp::AI_ScaleToClampedInt(std::bit_cast<float>(ctx.xmm[0].u[0]));
    decomp::ReturnCdecl(ctx);
}

// a and b on the stack; the difference in eax, a in ecx
DECOMP_FUNC(001FA990) {
    ctx.eax = decomp::AI_CompareField4Descending(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.ecx = decomp::Arg(ctx, 0);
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
