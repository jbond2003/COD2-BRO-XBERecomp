// The AI soldiers' choices of path nodes: the cover node candidates around a point (filtered, scored and sorted),
// the score of a node by its type, the claims on it and its distance; the A* search over the path nodes into a path.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

#include <cmath>

namespace decomp {
namespace {

constexpr uint32_t kLevelTime = 0x0098540C;       // level.time
constexpr uint32_t kPathNodeBlocks = 0x0095F4F4;  // the path node blocks (+8 the block pointers)
constexpr uint32_t kSentients = 0x00985378;       // a pointer to the sentients, 0x60 bytes each

// an xmm register as a movss load (upper lanes zero) leaves it
void SetXmmScalar(uint32_t i, uint32_t bits) {
    X86Xmm& x = t_ctx->xmm[i];
    x.u[0] = bits, x.u[1] = 0, x.u[2] = 0, x.u[3] = 0;
}

// the path node of a handle (0 and 0xffff are none): block (handle >> 9) - 1, node (handle & 0x1ff), 0x80 bytes each
// from the block's +0x10; 0 when the block is missing
uint32_t PathNode(uint16_t handle) {
    if (handle == 0 || handle == 0xFFFF) return 0;
    const uint32_t block = at<uint32_t>(title_global<uint32_t>(kPathNodeBlocks), uint32_t(uint16_t((handle >> 9) - 1)) * 4 + 8);
    if (block == 0) return 0;
    return ((uint32_t(handle) & 0x1FF) << 7) + at<uint32_t>(block, 0x10);
}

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

// the actor's path (+0x3c0) trimmed against its entity's origin (0x1fee70) and emptied: no points (+0x380, +0x382
// words), +0x7c4 cleared
void ClearPath(uint32_t actor) {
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
    ClearPath(actor);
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
                ClearPath(actor);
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

}  // namespace decomp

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
