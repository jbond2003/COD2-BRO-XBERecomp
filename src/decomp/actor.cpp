// The AI soldiers (actors) and their sentients: the per-sentient records an actor keeps (positions, attack and
// last-known times), the state stack's transitions and a few state callbacks, the anim scripts to run, the path
// copies and lookahead, the actor and sentient lists by team and the path node handles.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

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
void QueueTransition(uint32_t actor, uint32_t kind, uint32_t state) {
    at<uint32_t>(actor, at<uint32_t>(actor, 0xA0) * 8 + 0x38) = kind;
    at<uint32_t>(actor, at<uint32_t>(actor, 0xA0) * 8 + 0x3C) = state;
    at<uint32_t>(actor, 0xA0) += 1;
    CallReg(&X86Context::eax, actor, kMergeTransitions, {});
}

// the path trimmed against the actor's entity origin and emptied (+0x380 and +0x382 words of the path at +0x3c0),
// +0x7c4 cleared
void ClearPath(uint32_t actor) {
    CallRegs(kPathTrim, {{&X86Context::ebx, at<uint32_t>(actor, 0) + 0x140}, {&X86Context::esi, actor + 0x3C0},
                         {&X86Context::edi, actor}}, {});
    at<uint16_t>(actor, 0x740) = 0;
    at<uint16_t>(actor, 0x742) = 0;
    at<uint32_t>(actor, 0x7C4) = 0;
}

// Sentient_SetClaimedNode(sentient, a word whose low half is the null node handle) from the game's pushed slot
uint32_t ReleaseClaimedNode(uint32_t actor) {
    Pushed slot(actor);
    title_global<uint16_t>(slot.addr()) = 0;
    const uint32_t value = title_global<uint32_t>(slot.addr());
    const uint32_t sentient = at<uint32_t>(actor, 4);
    return CallRegs(kSetClaimedNode, {{&X86Context::eax, value}, {&X86Context::ecx, sentient}}, {sentient, value});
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
