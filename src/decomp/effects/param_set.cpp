// effects / param_set: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <cmath>
#include "decomp/regs.h"

// ---- from fx.cpp ----
// The effects system: effect definitions and systems, their emitters and particle pools, random numbers and the
// effects the game plays.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the game's stack depth for the life of the scope (its pushes, or a call's return address)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};
}  // namespace

// a parameter set (ecx) destroyed: its table 0x8376b8, +0x45c and +0x258 cleared, its list (+8) emptied, given
// back its own table (0x8376c0) and emptied again; eax the list
uint32_t ParamSet_Destruct(uint32_t set) {
    const uint32_t list = set + 8;
    {
        StackDepth pushes(8);  // esi, edi
        at<uint32_t>(set, 0) = 0x008376B8;
        at<uint32_t>(set, 0x45C) = 0;
        {
            StackDepth call(4);
        }
        at<uint8_t>(set, 0x258) = 0;
        at<uint32_t>(list, 0) = 0x008376C0;
    }
    return list;
}

}  // namespace

// the set in ecx
DECOMP_FUNC(00023870) {
    ctx.eax = decomp::ParamSet_Destruct(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ---- from param_set.cpp ----
// The effects' parameter sets: a list of up to 64 parameter nodes (count +4, the nodes from +8, a byte per parameter
// id at +0x108 with the node's place, and bit fields by id at +0x208, +0x228 and +0x230), and a set (a list at +8
// with the nodes' own storage from +0x259, its fill +0x45c and a full flag +0x258) filled from a definition (+4).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kListClear = 0x000237B0;  // ParamList_Clear (the list in eax)
constexpr uint32_t kListAdd = 0x00023710;    // ParamList_Add (the list in eax, the node in esi, the flag in cl)
constexpr uint32_t kZFree = 0x000428D0;      // Z_Free (cdecl)

}  // namespace

// a parameter list (ecx) destroyed (its table 0x8376c0, emptied) and freed when the flag's bit 0 is set; returns it
uint32_t ParamList_Delete(uint32_t list, uint32_t flags) {
    StackDepth pushes(4);  // esi
    at<uint32_t>(list, 0) = 0x008376C0;
    CallEax(kListClear, list, {});
    if (flags & 1) Call(kZFree, {list});
    return list;
}

// a parameter set (ecx) destroyed as ParamSet_Destruct does and freed when the flag's bit 0 is set; returns it
uint32_t ParamSet_Delete(uint32_t set, uint32_t flags) {
    StackDepth pushes(8);  // esi, edi
    const uint32_t list = set + 8;
    at<uint32_t>(set, 0) = 0x008376B8;
    at<uint32_t>(set, 0x45C) = 0;
    CallEax(kListClear, list, {});
    at<uint8_t>(set, 0x258) = 0;
    at<uint32_t>(list, 0) = 0x008376C0;
    CallEax(kListClear, list, {});
    if (flags & 1) Call(kZFree, {set});
    return set;
}

// a node list's (ecx: the nodes +0, their count a short +4) nodes gathered into a choice (eax): every node (up to 64,
// count +0, from +4), and those of the highest priority (a short at the node's +0xa; up to 64 at +0x108, their count
// +0x104, the priority +0x208)
void ParamNode_CollectChoices(uint32_t nodes, uint32_t out) {
    const uint32_t n = at<uint16_t>(nodes, 4);
    const uint32_t arr = at<uint32_t>(nodes, 0);
    for (uint32_t i = 0; i < n; i++) {
        const int32_t pri = at<int16_t>(at<uint32_t>(arr + i * 4, 0), 0xA);
        const int32_t best = at<int32_t>(out, 0x208);
        if (pri >= best) {
            if (pri > best) {
                at<int32_t>(out, 0x208) = pri;
                at<uint32_t>(out, 0x104) = 0;
            }
            const int32_t k = at<int32_t>(out, 0x104);
            if (k < 0x40) {
                at<uint32_t>(out + uint32_t(k) * 4, 0x108) = at<uint32_t>(arr + i * 4, 0);
                at<uint32_t>(out, 0x104) = at<uint32_t>(out, 0x104) + 1;
            }
        }
        const int32_t c = at<int32_t>(out, 0);
        if (c < 0x40) {
            at<uint32_t>(out + uint32_t(c) * 4, 4) = at<uint32_t>(arr + i * 4, 0);
            at<uint32_t>(out, 0) = at<uint32_t>(out, 0) + 1;
        }
    }
}

namespace {
// a parameter's node in a set's list (eax: the place by id +0x110, the nodes +0x10)
uint32_t NodeOf(uint32_t list, uint32_t id) {
    return at<uint32_t>(list + uint32_t(at<uint8_t>(list + id, 0x110)) * 4, 0x10);
}

// the game's inline strcmp (two bytes a step): 0 equal, else -1 or 1 by the first differing byte (unsigned) as the
// code's sbb pair gives it
int32_t InlineStrcmp(uint32_t a, uint32_t b) {
    for (;;) {
        const uint8_t x = at<uint8_t>(a, 0), y = at<uint8_t>(b, 0);
        if (x != y) return x < y ? -1 : 1;
        if (x == 0) return 0;
        a++, b++;
    }
}

// xmm0 as movss leaves it
void SetXmm0(float f) {
    X86Context& ctx = *t_ctx;
    ctx.xmm[0].f[0] = f;
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
}

// ah as lahf leaves it after a ucomiss of a against b
uint32_t LahfUcomiss(float a, float b) {
    if (a != a || b != b) return 0x47;
    if (a < b) return 0x03;
    if (a == b) return 0x42;
    return 0x02;
}
}  // namespace

// whether a parameter's value (eax: the set's list, edx: the id) meets a value (ecx: its address) by the node's type
// (0x299498/0x299484) and its comparison (the subtype; integers 0x2994a4, floats 0x2994c8): equal, less, greater and
// so on, a plain equality, or strings equal (strcmp, or stricmp 0x1f1443 for subtype 9). eax as the code leaves it,
// the answer in al
uint32_t ParamSet_TestCondition(uint32_t list, uint32_t id, uint32_t value) {
    X86Context& ctx = *t_ctx;
    StackDepth pushes(4);  // esi
    const uint32_t node = NodeOf(list, id);
    const uint32_t sub = at<uint8_t>(node, 1);
    const uint32_t type = at<uint8_t>(node, 0);
    auto al = [](uint32_t eax, bool b) { return (eax & ~0xFFu) | (b ? 1u : 0u); };
    uint32_t target = 0x0029947B;
    if (type <= 0xB) target = title_global<uint32_t>(0x00299484 + uint32_t(title_global<uint8_t>(0x00299498 + type)) * 4);
    switch (target) {
    case 0x0029933B: {
        if (sub > 8) return al(node, false);
        const uint32_t op = title_global<uint32_t>(0x002994A4 + sub * 4);
        const int32_t r = at<int32_t>(node, 4), v = at<int32_t>(value, 0);
        switch (op) {
        case 0x0029934B: return al(uint32_t(r), r == v);
        case 0x00299355: return al(node, r < v);
        case 0x0029935F: return al(uint32_t(r), r > v);
        case 0x00299369: return al(node, r <= v);
        case 0x00299373: return al(uint32_t(r), r >= v);
        case 0x0029937D: return al(node, r != v);
        default: return al(node, false);
        }
    }
    case 0x00299387: {
        if (sub > 8) return al(node, false);
        const uint32_t op = title_global<uint32_t>(0x002994C8 + sub * 4);
        const float r = at<float>(node, 4), v = at<float>(value, 0);
        switch (op) {
        case 0x00299397: {
            SetXmm0(r);
            const uint32_t ah = LahfUcomiss(r, v);
            return al((node & ~0xFF00u) | (ah << 8), ah == 0x42);
        }
        case 0x002993AD: SetXmm0(v); return al(node, v > r);
        case 0x002993BF: SetXmm0(r); return al(node, r > v);
        case 0x002993D1: SetXmm0(v); return al(node, v >= r);
        case 0x002993E3: SetXmm0(r); return al(node, r >= v);
        case 0x002993F5: {
            SetXmm0(r);
            const uint32_t ah = LahfUcomiss(r, v);
            return al((node & ~0xFF00u) | (ah << 8), ah != 0x42);
        }
        default: return al(node, false);
        }
    }
    case 0x00299407:
        if (sub != 0) return al(node, false);
        return al(node, at<uint32_t>(node, 4) == at<uint32_t>(value, 0));
    case 0x00299417: {
        const uint32_t text = node + 4;
        if (sub == 0) {
            const int32_t r = InlineStrcmp(text, at<uint32_t>(value, 0));
            return al(uint32_t(r), r == 0);
        }
        if (sub != 9) return al(text, false);
        const uint32_t r = 0u - Call(0x001F1443, {text, at<uint32_t>(value, 0)});
        return al(r, r == 0);
    }
    default: {
        const uint32_t eax = Call(0x00042460, {});
        (void)ctx;
        return al(eax, false);
    }
    }
}

namespace {
}  // namespace

}  // namespace

// thiscall: the list in ecx, the flags (ret 4)
DECOMP_FUNC(00023840) {
    ctx.eax = decomp::ParamList_Delete(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// thiscall: the set in ecx, the flags (ret 4)
DECOMP_FUNC(000238B0) {
    ctx.eax = decomp::ParamSet_Delete(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the node list in ecx, the choice in eax (left there)
DECOMP_FUNC(00296E50) {
    decomp::ParamNode_CollectChoices(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the set's list in eax, the id in edx, the value's address in ecx; cdecl
DECOMP_FUNC(00299310) {
    ctx.eax = decomp::ParamSet_TestCondition(ctx.eax, ctx.edx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_core.cpp ----
// The common engine's memory: the zone heaps (aligned allocations, frees, the current heap, its fallbacks and the level
// heaps), the handle pools (fixed arrays of items handed out by handle), and the open files' and file requests'
// records looked up by handle (a file's record, driver data, size and device bit, a request's status), the file
// devices by bit, a string appended within a bound and the forward vector of angles; also the std library's fill,
// copy and erase of words, a 256-handle table's free, a name map's node, the string-keyed maps' lower and upper
// bounds, a block's tail cleared and a vector turned by a physics body; a heap set up (also over zone memory) and its
// region detached, the small heaps' setup, free and destroy, the aligned allocator's hooks, a colour scaled,
// clamped and packed, and the current heap's summary.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the heaps: 8 of 0x494 bytes from 0x008ff638 (the first is the default heap), the current one's address at
// 0x00901ae8; a heap's region is [+0x474, +0x478), its break +0x47c, bytes in use +0x488, their peak +0x48c and the
// heap to try next +0x490
constexpr uint32_t kHeaps = 0x008FF638;
constexpr uint32_t kHeapSize = 0x494;
constexpr uint32_t kCurrentHeap = 0x00901AE8;
constexpr uint32_t kDefaultInUse = 0x008FFABC;  // the default heap's +0x484: 0 before it is set up
constexpr uint32_t kLevelHeapCount = 0x008FF5A8;
constexpr uint32_t kLevelHeaps = 0x008FF4A8;    // the level heaps' addresses
constexpr uint32_t kBreakOnFail = 0x00901AEC;   // a byte: an int3 when an allocation fails or a free is bad
constexpr uint32_t kHeapFreeBlock = 0x00043260;

// the default heap when it is set up, else 0 (the game's neg, sbb, and)
uint32_t DefaultHeap() { return title_global<uint32_t>(kDefaultInUse) != 0 ? kHeaps : 0; }

// a block's size from the word before it (its low two bits are flags)
uint32_t BlockSize(uint32_t block) { return at<uint32_t>(block, uint32_t(-4)) & ~3u; }

// a jump to fn at the game's esp (esp0, where the return address is): fn gets the overridden function's own
// arguments in place, as the game's tail jump gives them (and may change them there); callee-saved registers kept
uint32_t TailJump(uint32_t fn, uint32_t esp0) {
    X86Context& c = *t_ctx;
    const uint32_t saved[4] = {c.ebx, c.esi, c.edi, c.ebp};
    const uint32_t ret = kernel::R32(esp0);  // the caller's return address, kept
    c.esp = esp0;
    kernel::W32(c.esp, 0xFFFFFFF0u);  // calls return through the host stack
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = esp0;
    kernel::W32(esp0, ret);
    return c.eax;
}
}  // namespace
uint32_t Heap_Free(uint32_t block, uint32_t tail_esp = 0);
uint32_t Heap_FreeFromOwner(uint32_t heap, uint32_t block, uint32_t entry);

}  // namespace

// ---- from qcom_small6.cpp ----
// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small6.h, autotest.py) and in play.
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

// Res_Construct_296DF0 (00296DF0): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// vtable set to 0x837728 and its 0x63 words cleared; returned (in: EDX)
void Res_Construct_296DF0(X86Context& c) {
    W32(c.edx, 0x838220u);
    c.eax = R32(0x9719F8u);
    if (int32_t(c.eax) < int32_t(0x14u)) {
        W32(c.eax * 4 + 0x9719FCu, c.edx);
        W32(0x9719F8u, R32(0x9719F8u) + 1u);
    }
    Push(c, c.edi);
    c.eax = 0u;
    c.edi = c.edx + 0x4u;
    c.ecx = 0x63u;
    W32(c.edx, 0x837728u);
    x86_rep_stos(c, kernel::g_base, 4);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00296DF0) { decomp::Res_Construct_296DF0(ctx); }
