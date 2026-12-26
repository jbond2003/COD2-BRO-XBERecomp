// anim / xanim: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include "decomp/regs.h"
#include <bit>
#include <cmath>
#include <vector>

// ---- from anim_misc.cpp ----
// Animation leftovers, decompiled: a model's root transform from its animation tree, and an animation tree's set up
// (its animations registered and reset).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// AnimTree_Setup (ebx the tree's index into the tree table 0x95f524 +4, an index past the end taken as 0; the keep
// flag): the tree's name handle made in the game's frame (0x11060), each of its animations (+8, 0x38 bytes each)
// registered through the game import table (0x95f49c +0x858: the handle, the tree, the animation's name and its
// index) and its times (+0x24, +0x2c) cleared, reset (0x2b7e40) unless kept; the tree reset too (0x2b7ad0) unless kept.
// eax as the game's code leaves it
uint32_t AnimTree_Setup(uint32_t index, uint8_t keep) {
    X86Context& c = *t_ctx;
    const uint32_t entry = c.esp;
    const uint32_t table = at<uint32_t>(title_global<uint32_t>(0x0095F524), 4);
    const uint32_t i = index < at<uint32_t>(table, 0) ? index : 0;
    const uint32_t tree = at<uint32_t>(table, 4) + i * 12;
    const uint32_t handle = entry - 0x20;
    c.esp = entry - 0x28;  // sub esp 0x20, push ebp, edi
    CallRegs(0x00011060, {{&X86Context::ecx, handle}, {&X86Context::ebx, index}}, {at<uint32_t>(tree, 0)});
    for (uint32_t n = 0; n < at<uint32_t>(tree, 4); n++) {
        c.esp = entry - 0x2C;  // push esi
        const uint32_t k = n < at<uint32_t>(tree, 4) ? n : 0;
        const uint32_t anim = at<uint32_t>(tree, 8) + k * 0x38;
        const uint32_t imports = title_global<uint32_t>(0x0095F49C);
        CallRegs(at<uint32_t>(imports, 0x858), {{&X86Context::ecx, imports}, {&X86Context::eax, kernel::R32(handle)}, {&X86Context::edx, at<uint32_t>(anim, 0)}, {&X86Context::ebx, index}, {&X86Context::esi, anim}},
                 {kernel::R32(handle), index, at<uint32_t>(anim, 0), n});
        at<uint32_t>(anim, 0x2C) = 0;
        at<uint32_t>(anim, 0x24) = 0;
        if (keep == 0) CallRegs(0x002B7E40, {{&X86Context::ebx, index}, {&X86Context::esi, anim}}, {anim});
    }
    c.esp = entry - 0x28;
    uint32_t eax = (at<uint32_t>(tree, 4) & ~0xFFu) | keep;
    if (keep == 0) eax = CallRegs(0x002B7AD0, {{&X86Context::ebx, index}, {&X86Context::edi, tree}}, {tree, 0});
    c.esp = entry;
    return eax;
}
}  // namespace
}  // namespace

// the tree's index in ebx; the keep flag (cdecl)
DECOMP_FUNC(002FC670) {
    ctx.eax = decomp::AnimTree_Setup(ctx.ebx, uint8_t(decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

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

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Model_GetBounds (002B2790): (EDX model or 0, ECX mins out, EAX maxs out): the model's bounds (+0x10, +0x20), or the
// default box without one (in: EDX, ECX, EAX)
static void Model_GetBounds(X86Context& c) {
    if (c.edx == 0) {  // 002B2792 jnz 0x002B27DB
        c.edx = R32(0x82E290u);  // 002B2794 mov edx, [0x0082E290]
        W32(c.ecx, c.edx);  // 002B279A mov [ecx], edx
        c.edx = R32(0x82E294u);  // 002B279C mov edx, [0x0082E294]
        W32(c.ecx + 0x4u, c.edx);  // 002B27A2 mov [ecx+0x04], edx
        c.edx = R32(0x82E298u);  // 002B27A5 mov edx, [0x0082E298]
        W32(c.ecx + 0x8u, c.edx);  // 002B27AB mov [ecx+0x08], edx
        c.edx = R32(0x82E29Cu);  // 002B27AE mov edx, [0x0082E29C]
        W32(c.ecx + 0xCu, c.edx);  // 002B27B4 mov [ecx+0x0C], edx
        c.ecx = R32(0x82E290u);  // 002B27B7 mov ecx, [0x0082E290]
        W32(c.eax, c.ecx);  // 002B27BD mov [eax], ecx
        c.edx = R32(0x82E294u);  // 002B27BF mov edx, [0x0082E294]
        W32(c.eax + 0x4u, c.edx);  // 002B27C5 mov [eax+0x04], edx
        c.ecx = R32(0x82E298u);  // 002B27C8 mov ecx, [0x0082E298]
        W32(c.eax + 0x8u, c.ecx);  // 002B27CE mov [eax+0x08], ecx
        c.edx = R32(0x82E29Cu);  // 002B27D1 mov edx, [0x0082E29C]
        W32(c.eax + 0xCu, c.edx);  // 002B27D7 mov [eax+0x0C], edx
        return Ret(c);  // 002B27DA ret
    }
    Push(c, c.esi);  // 002B27DB push esi
    c.esi = c.edx + 0x10u;  // 002B27DC lea esi, [edx+0x10]
    Push(c, c.edi);  // 002B27DF push edi
    c.edi = R32(c.esi);  // 002B27E0 mov edi, [esi]
    W32(c.ecx, c.edi);  // 002B27E2 mov [ecx], edi
    c.edi = R32(c.esi + 0x4u);  // 002B27E4 mov edi, [esi+0x04]
    W32(c.ecx + 0x4u, c.edi);  // 002B27E7 mov [ecx+0x04], edi
    c.edi = R32(c.esi + 0x8u);  // 002B27EA mov edi, [esi+0x08]
    W32(c.ecx + 0x8u, c.edi);  // 002B27ED mov [ecx+0x08], edi
    c.esi = R32(c.esi + 0xCu);  // 002B27F0 mov esi, [esi+0x0C]
    W32(c.ecx + 0xCu, c.esi);  // 002B27F3 mov [ecx+0x0C], esi
    c.edx = c.edx + 0x20u;  // 002B27F6 add edx, 0x20
    c.ecx = R32(c.edx);  // 002B27F9 mov ecx, [edx]
    W32(c.eax, c.ecx);  // 002B27FB mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002B27FD mov ecx, [edx+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 002B2800 mov [eax+0x04], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002B2803 mov ecx, [edx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 002B2806 mov [eax+0x08], ecx
    c.edx = R32(c.edx + 0xCu);  // 002B2809 mov edx, [edx+0x0C]
    c.edi = Pop(c);  // 002B280C pop edi
    c.esi = Pop(c);  // 002B280D pop esi
    W32(c.eax + 0xCu, c.edx);  // 002B280E mov [eax+0x0C], edx
    return Ret(c);  // 002B2811 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B2790) { decomp::exact::Model_GetBounds(ctx); }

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

// XAnim_IsLeaf (002AECB0): 1 when animation eax (0 when out of range) of the tree at ecx has no children (+0x20),
// else 0 (in: EAX, ECX)
void XAnim_IsLeaf(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x8u);
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));
    c.edx = 0u;
    SetLow8(c.edx, (uint32_t(R16(c.eax + c.ecx * 1 + 0x20u)) == (c.edx & 0xFFFF)) ? 1u : 0u);
    c.eax = c.edx;
    return Ret(c);
}

// XAnim_GetRootNumChildren (002AEF80): the children count (+0x20) of the first animation of the tree at eax (in:
// EAX)
void XAnim_GetRootNumChildren(X86Context& c) {
    c.ecx = R32(c.eax + 0x8u);
    c.eax = uint32_t(R16(c.ecx + 0x20u));
    return Ret(c);
}

// XAnim_GetNoteOffset (002AEFA0): the short +0x36 of animation eax (0 when out of range) of the tree at ecx, plus
// the argument (in: EAX, ECX)
void XAnim_GetNoteOffset(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x8u);
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));
    c.eax = uint32_t(R16(c.eax + c.ecx * 1 + 0x36u));
    c.eax = c.eax + R32(c.esp + 0x4u);
    return Ret(c);
}

// XAnim_GetNumChildren (002AEFC0): the short +0x20 of animation eax (0 when out of range) of the tree at ecx (in:
// EAX, ECX)
void XAnim_GetNumChildren(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {
        c.eax = 0u;
    }
    c.ecx = R32(c.ecx + 0x8u);
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));
    c.eax = uint32_t(R16(c.eax + c.ecx * 1 + 0x20u));
    return Ret(c);
}

// AnimInfo_Clear (002AF060): the index +2 set to -1 and the pointer +4 cleared (in: EAX)
void AnimInfo_Clear(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.eax + 0x4u);
    ua = c.ecx;
    W16(c.eax + 0x2u, uint16_t(0xFFFFu));
    if (ua != 0) {
        W32(c.eax + 0x4u, 0x0u);
    }
    return Ret(c);
}

// AnimInfo_SetName (002B7DE0): the 32-byte name record at esi set from eax (AnimName_Set) and +0x24, +0x2C cleared
// (in: ESI)
void AnimInfo_SetName(X86Context& c) {
    c.esp = c.esp - 0x20u;
    Push(c, c.eax);
    c.ecx = c.esp + 0x4u;
    W32(c.esi + 0x2Cu, 0x0u);
    CallAt(c, 0x00011060, 0x002B7DF4);
    c.ecx = R32(c.esp);
    c.edx = R32(c.esp + 0x4u);
    c.eax = R32(c.esp + 0x8u);
    W32(c.esi, c.ecx);
    c.ecx = R32(c.esp + 0xCu);
    W32(c.esi + 0x4u, c.edx);
    c.edx = R32(c.esp + 0x10u);
    W32(c.esi + 0x8u, c.eax);
    c.eax = R32(c.esp + 0x14u);
    W32(c.esi + 0xCu, c.ecx);
    c.ecx = R32(c.esp + 0x18u);
    W32(c.esi + 0x10u, c.edx);
    c.edx = R32(c.esp + 0x1Cu);
    W32(c.esi + 0x14u, c.eax);
    W32(c.esi + 0x18u, c.ecx);
    W32(c.esi + 0x1Cu, c.edx);
    W32(c.esi + 0x24u, 0x0u);
    c.esp = c.esp + 0x20u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002AECB0) { decomp::XAnim_IsLeaf(ctx); }
DECOMP_FUNC(002AEF80) { decomp::XAnim_GetRootNumChildren(ctx); }
DECOMP_FUNC(002AEFA0) { decomp::XAnim_GetNoteOffset(ctx); }
DECOMP_FUNC(002AEFC0) { decomp::XAnim_GetNumChildren(ctx); }
DECOMP_FUNC(002AF060) { decomp::AnimInfo_Clear(ctx); }
DECOMP_FUNC(002B7DE0) { decomp::AnimInfo_SetName(ctx); }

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

// Model_GetNumBones (00237D60): the signed word +0x44 of the argument
void Model_GetNumBones(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x44u)))));
    return Ret(c);
}

// Model_GetField40 (00238180): the word +0x40 of the argument
void Model_GetField40(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.eax = R32(c.eax + 0x40u);
    return Ret(c);
}

// Model_GetField48 (0023B1A0): the word +0x48 of the argument
void Model_GetField48(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.eax = R32(c.eax + 0x48u);
    return Ret(c);
}

// Model_GetBounds_g_small5 (0023B1B0): when the argument is set: its mins (+0) into edx and its maxs (+0x10) into ecx (in:
// EDX, ECX)
void Model_GetBounds_g_small5(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    if (c.eax != 0) {
        Push(c, c.esi);
        c.esi = R32(c.eax);
        W32(c.edx, c.esi);
        c.esi = R32(c.eax + 0x4u);
        W32(c.edx + 0x4u, c.esi);
        c.esi = R32(c.eax + 0x8u);
        W32(c.edx + 0x8u, c.esi);
        c.edx = R32(c.eax + 0x10u);
        W32(c.ecx, c.edx);
        c.edx = R32(c.eax + 0x14u);
        W32(c.ecx + 0x4u, c.edx);
        c.eax = R32(c.eax + 0x18u);
        W32(c.ecx + 0x8u, c.eax);
        c.esi = Pop(c);
    }
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00237D60) { decomp::Model_GetNumBones(ctx); }
DECOMP_FUNC(00238180) { decomp::Model_GetField40(ctx); }
DECOMP_FUNC(0023B1A0) { decomp::Model_GetField48(ctx); }
DECOMP_FUNC(0023B1B0) { decomp::Model_GetBounds_g_small5(ctx); }

// ---- from xanim.cpp ----
// The animation trees (AnimTree) and their animations' data (XAnim).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the anim infos (0x30 bytes each) at 0x965d00
constexpr uint32_t kAnimInfos = 0x00965D00;
// the trees' table: 0x0095f524 -> +4 -> {count, entries of 12 bytes: {node count, nodes (0x38 bytes each), -}}
constexpr uint32_t kTrees = 0x0095F524;

void SetScalar(int r, float v) {
    t_ctx->xmm[r].f[0] = v;
    t_ctx->xmm[r].u[1] = t_ctx->xmm[r].u[2] = t_ctx->xmm[r].u[3] = 0;
}

// calls made at the game's stack depth (esp as the game has it at the call), for callees whose results depend on it
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

// eax after a compare of a with b and lahf (ah: ZF, PF, bit 1, CF)
uint32_t LahfCompare(uint32_t eax, float a, float b) {
    const bool nan = a != a || b != b;
    const uint32_t ah = ((nan || a == b) ? 0x40u : 0u) | (nan ? 4u : 0u) | 2u | ((nan || a < b) ? 1u : 0u);
    return (eax & 0xFFFF00FFu) | (ah << 8);
}

// a tree handle's node (high word the tree, low word the node; either out of range taken as 0)
uint32_t HandleNode(uint32_t handle) {
    const uint32_t trees = at<uint32_t>(title_global<uint32_t>(kTrees), 4);
    uint32_t t = handle >> 16;
    if (t >= at<uint32_t>(trees, 0)) t = 0;
    const uint32_t entry = at<uint32_t>(trees, 4) + t * 12 + 4;
    uint32_t n = handle & 0xFFFF;
    if (n >= at<uint32_t>(entry, 0)) n = 0;
    return at<uint32_t>(entry, 4) + n * 0x38;
}
}  // namespace

// AnimTree_ParentsActive (node in ecx, tree info in esi): AL 1 when every parent up from the node (+0x22, through
// the info's anim indices at +0x18 into the anim infos) has a weight (+0x14) other than 0, else 0. xmm0 0, xmm1 the
// last weight; eax as the game's lahf leaves it
uint32_t AnimTree_ParentsActive(uint32_t info, uint32_t node, uint32_t eax) {
    if (node == 0) return (eax & ~0xFFu) | 1;
    auto& x = t_ctx->xmm;
    for (int i = 0; i < 4; i++) x[0].u[i] = 0;
    const uint32_t tree = at<uint32_t>(info, 8);
    const uint32_t count = at<uint32_t>(tree, 4);
    do {
        const uint32_t i = node < count ? node : 0;
        node = at<uint16_t>(i * 0x38 + at<uint32_t>(tree, 8), 0x22);
        eax = uint32_t(at<uint16_t>(info + node * 2, 0x18)) * 0x30;
        SetScalar(1, at<float>(eax + kAnimInfos, 0x14));
        eax = LahfCompare(eax, x[1].f[0], x[0].f[0]);
        if (x[1].f[0] == x[0].f[0]) return eax & ~0xFFu;
    } while (node != 0);
    return (eax & ~0xFFu) | 1;
}

// AnimData_FindNotetrack (data in eax, time in xmm2): the index of the earliest notetrack (12-byte entries from +0x28
// while +4 is set) at or after the time (below 0x83eba8), or ax -1 without any; xmm0 the last time, xmm1 the best.
// From no match the index of the null entry (0 - start) / 12
uint32_t AnimData_FindNotetrack(uint32_t data) {
    auto& x = t_ctx->xmm;
    const uint32_t start = at<uint32_t>(data, 0x28);
    SetScalar(1, g(0x0083EBA8));
    if (start == 0) return data | 0xFFFF;
    uint32_t best = 0;
    for (uint32_t e = start; at<uint32_t>(e, 4) != 0; e += 0x0C) {
        SetScalar(0, at<float>(e, 8));
        if (x[2].f[0] > x[0].f[0]) continue;
        if (x[1].f[0] > x[0].f[0]) {
            x[1] = x[0];
            best = e;
        }
    }
    const int32_t d = int32_t(best - start);
    const int32_t hi = int32_t((int64_t(d) * 0x2AAAAAAB) >> 32) >> 1;
    return uint32_t(hi) + (uint32_t(hi) >> 31);
}

// XAnim_HasNotetrack (cdecl: tree handle, &name): AL 1 when the node's notetrack list (+0x28, 12-byte entries from
// +4 while set) has the name, else 0 (eax the name with AL 1 on a match)
uint32_t XAnim_HasNotetrack(uint32_t handle, uint32_t name) {
    const uint32_t list = at<uint32_t>(HandleNode(handle), 0x28);
    if (list == 0) return 0;
    const uint32_t key = at<uint32_t>(name, 0);
    for (uint32_t e = list + 4; at<uint32_t>(e, 0) != 0; e += 0x0C)
        if (at<uint32_t>(e, 0) == key) return (key & ~0xFFu) | 1;
    return 0;
}

// AnimTree_HasAnimEnded (tree info in ecx; cdecl: anim slot): 0 only for a slot with an anim info whose time (+4) is
// not past its end (+0), whose end is not 1 and whose loop count (+8) has not passed its limit (+0xa); else 1.
// xmm0 the last time read
uint32_t AnimTree_HasAnimEnded(uint32_t info, uint32_t slot) {
    auto& x = t_ctx->xmm;
    const uint16_t index = at<uint16_t>(info + (slot & 0xFFFF) * 2, 0x18);
    if (index == 0) return 1;
    const uint32_t a = uint32_t(index) * 0x30 + kAnimInfos;
    SetScalar(0, at<float>(a, 4));
    if (x[0].f[0] > at<float>(a, 0)) return 1;
    SetScalar(0, at<float>(a, 0));
    if (x[0].f[0] == g(0x0083EB20)) return 1;
    if (int16_t(at<uint16_t>(a, 8)) > int16_t(at<uint16_t>(a, 0x0A))) return 1;
    return 0;
}

// the tree info's node (an index out of range taken as 0)
uint32_t InfoNode(uint32_t info, uint32_t index) {
    const uint32_t tree = at<uint32_t>(info, 8);
    if (index >= at<uint32_t>(tree, 4)) index = 0;
    return index * 0x38 + at<uint32_t>(tree, 8);
}

// AnimTree_HasActiveLeaf_r (cdecl: tree info, node): AL 1 when the node's anim has a weight other than 0 and it is a
// leaf or one of its children has one. eax from the game's lahf, node and calls; xmm0 the last weight read
uint32_t AnimTree_HasActiveLeaf_r(uint32_t info, uint32_t index, uint32_t eax) {
    const uint16_t a = at<uint16_t>(info + index * 2, 0x18);
    if (a == 0) return eax & 0xFFFF0000u;
    eax = uint32_t(a) * 0x30;
    SetScalar(0, at<float>(eax + kAnimInfos, 0x14));
    const float w = t_ctx->xmm[0].f[0];
    eax = LahfCompare(eax, w, g(0x0083EAFC));
    if (w == g(0x0083EAFC)) return eax & ~0xFFu;
    const uint32_t node = InfoNode(info, index);
    eax = node;
    const uint32_t n = at<uint16_t>(node, 0x20);
    if (n == 0) return (eax & ~0xFFu) | 1;
    for (uint32_t j = 0; j < n; j++) {
        eax = AnimTree_HasActiveLeaf_r(info, at<uint16_t>(node, 0x36) + j, eax);
        if ((eax & 0xFF) != 0) return (eax & ~0xFFu) | 1;
    }
    return eax & ~0xFFu;
}

// AnimTree_SetTime_r (cdecl: node; the tree info at 0x928588): the node's anim's time (+0) to 0x927f58 and its loop
// stamp (+8) to 0x93ef64, then its children's. eax as the game leaves it, xmm0 the time
uint32_t AnimTree_SetTime_r(uint32_t index, uint32_t eax) {
    const uint32_t info = title_global<uint32_t>(0x00928588);
    const uint16_t a = at<uint16_t>(info + index * 2, 0x18);
    if (a == 0) return eax & 0xFFFF0000u;
    SetScalar(0, g(0x00927F58));
    const uint32_t e = uint32_t(a) * 0x30 + kAnimInfos;
    at<uint32_t>(e, 0) = t_ctx->xmm[0].u[0];
    at<uint16_t>(e, 8) = title_global<uint16_t>(0x0093EF64);
    const uint32_t node = InfoNode(info, index);
    eax = node;
    // each call gets its node in eax too
    for (uint32_t j = 0; j < at<uint16_t>(node, 0x20); j++) {
        const uint32_t child = at<uint16_t>(node, 0x36) + j;
        eax = AnimTree_SetTime_r(child, child);
    }
    return eax;
}

// AnimTree_UpdateNoteIndex (node in edx; the tree info at 0x928588): for a playing anim (+4 of the 0x965cf0 entry)
// its next notetrack's index (+2): -1 at weight (+0x10) 1, else from the node's (or for a parent, its first anim's
// (+0)) notetracks at that time
uint32_t AnimTree_UpdateNoteIndex(uint32_t index) {
    const uint32_t info = title_global<uint32_t>(0x00928588);
    const uint32_t e = uint32_t(at<uint16_t>(info + index * 2, 0x18)) * 0x30 + 0x00965CF0;
    uint32_t eax = at<uint32_t>(e, 4);
    if (eax == 0) return eax;
    SetScalar(0, at<float>(e, 0x10));
    eax = LahfCompare(eax, t_ctx->xmm[0].f[0], g(0x0083EB20));
    if (t_ctx->xmm[0].f[0] == g(0x0083EB20)) {
        at<uint16_t>(e, 2) = 0xFFFF;
        return eax;
    }
    const uint32_t tree = at<uint32_t>(info, 8);
    eax = InfoNode(info, index);
    if (at<uint16_t>(eax, 0x20) != 0) {
        const uint16_t first = at<uint16_t>(e, 0);
        eax = (eax & 0xFFFF0000u) | first;
        if (first == 0) return eax;
        eax = (first < at<uint32_t>(tree, 4) ? first : 0) * 0x38 + at<uint32_t>(tree, 8);
    }
    SetScalar(2, at<float>(e, 0x10));
    eax = AnimData_FindNotetrack(eax);
    at<uint16_t>(e, 2) = uint16_t(eax);
    return eax;
}

// AnimTree_ClearGoalWeight (tree info in eax, node in ebx; cdecl: blend time): an anim whose parents are not all
// active or that has no active leaf drops its weights (+0x20, +0x24) and blend time (+0x1c); else its goal weight
// (+0x20) to 0 with the blend time, or the blend time cut to the given one. Its note index (+2) to -1, +4 cleared
uint32_t AnimTree_ClearGoalWeight(uint32_t info, uint32_t index, uint32_t time_slot) {
    auto& x = t_ctx->xmm;
    const uint16_t a = at<uint16_t>(info + index * 2, 0x18);
    if (a == 0) return info & 0xFFFF0000u;
    const uint32_t e = uint32_t(a) * 0x30 + 0x00965CF0;
    uint32_t eax = AnimTree_ParentsActive(info, index, a);
    bool active = (eax & 0xFF) != 0;
    if (active) {
        eax = Call(0x002AEE60, {info, index});
        active = (eax & 0xFF) != 0;
    }
    bool store = true;
    if (!active) {
        for (int i = 0; i < 4; i++) x[0].u[i] = 0;
        at<uint32_t>(e, 0x24) = 0;
        at<uint32_t>(e, 0x20) = 0;
    } else {
        SetScalar(1, at<float>(e, 0x20));
        for (int i = 0; i < 4; i++) x[0].u[i] = 0;
        if (x[1].f[0] != 0.0f) {
            at<uint32_t>(e, 0x20) = x[0].u[0];
            SetScalar(0, at<float>(time_slot, 0));
        } else {
            SetScalar(1, at<float>(e, 0x1C));
            SetScalar(0, at<float>(time_slot, 0));
            store = x[1].f[0] > x[0].f[0];
        }
    }
    if (store) at<uint32_t>(e, 0x1C) = x[0].u[0];
    eax = at<uint32_t>(e, 4);
    if (eax != 0) at<uint32_t>(e, 4) = 0;
    at<uint16_t>(e, 2) = 0xFFFF;
    return eax;
}

// AnimTree_ClearSiblingGoalWeights (cdecl: tree info, node, blend time; the node's goal in xmm2): the largest of the
// siblings' weights (+0x14 of their anims at 0x965d00; for the node itself its distance from the goal) times the blend
// time, 0 below 0x83eb4c, is the time over which every other sibling's goal weight is cleared (0x2be720). esp the
// function's entry esp; eax and xmm0, xmm1, xmm3, xmm4 as the game leaves them
uint32_t AnimTree_ClearSiblingGoalWeights(uint32_t info, uint32_t index, uint32_t time, uint32_t esp) {
    auto& x = t_ctx->xmm;
    if (index == 0) return 0;
    const uint32_t tree = at<uint32_t>(info, 8);
    const uint32_t count = at<uint32_t>(tree, 4);
    uint32_t parent = at<uint16_t>((index < count ? index : 0) * 0x38 + at<uint32_t>(tree, 8), 0x22);
    if (parent >= count) parent = 0;
    const uint32_t node = parent * 0x38 + at<uint32_t>(tree, 8);
    for (int i = 0; i < 4; i++) x[3].u[i] = 0;
    x[1] = x[3];
    const uint32_t n = at<uint16_t>(node, 0x20);
    const uint32_t first = at<uint16_t>(node, 0x36);
    uint32_t eax = node;
    // (the game's loop runs four children a round, then the rest; the order is the same)
    for (uint32_t i = 0; i < n; i++) {
        const uint16_t a = at<uint16_t>(info + (first + i) * 2, 0x18);
        if (a != 0) SetScalar(0, at<float>(uint32_t(a) * 0x30 + 0x00965D14, 0));
        else x[0] = x[3];
        if (first + i == index) {
            x[4] = x[2];
            x[4].f[0] = x[4].f[0] - x[0].f[0];
            SetScalar(0, std::bit_cast<float>(x[4].u[0] & 0x7FFFFFFFu));
        }
        if (x[0].f[0] > x[1].f[0]) x[1] = x[0];
    }
    if (n >= 4) eax = info + 0x1A + first * 2 + (n / 4) * 8;
    if (n % 4 != 0) eax = 0;
    x[1].f[0] = x[1].f[0] * std::bit_cast<float>(time);
    SetScalar(0, g(0x0083EB4C));
    const uint32_t blend = x[0].f[0] > x[1].f[0] ? x[3].u[0] : x[1].u[0];
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t c = uint32_t(at<uint16_t>(node, 0x36)) + i;
        eax = at<uint16_t>(node, 0x36);
        if (c == index) continue;
        GameEsp ge(esp - 0x1C);
        eax = CallRegs(0x002BE720, {{&X86Context::eax, info}, {&X86Context::ebx, c}, {&X86Context::esi, i},
                                    {&X86Context::edi, blend}, {&X86Context::ebp, n}}, {blend});
    }
    return eax;
}

// AnimTree_ClearGoalWeight_r (cdecl: tree info, node, blend time): AnimTree_ClearGoalWeight on the node and its
// children down
uint32_t AnimTree_ClearGoalWeight_r(uint32_t info, uint32_t index, uint32_t time_slot, uint32_t eax) {
    if (at<uint16_t>(info + index * 2, 0x18) == 0) return eax;
    AnimTree_ClearGoalWeight(info, index, time_slot);
    const uint32_t node = InfoNode(info, index);
    eax = node;
    const int32_t n = at<uint16_t>(node, 0x20);
    for (int32_t j = 0; j < n; j++)
        eax = AnimTree_ClearGoalWeight_r(info, at<uint16_t>(node, 0x36) + j, time_slot, eax);
    return eax;
}

// AnimTree_ClearChildGoalWeights (node in eax; cdecl: tree info, blend time): the blend time to 0 below 0x83eb4c
// (written back to its argument), then AnimTree_ClearGoalWeight_r on each child
uint32_t AnimTree_ClearChildGoalWeights(uint32_t index, uint32_t info, uint32_t time_slot) {
    auto& x = t_ctx->xmm;
    SetScalar(0, g(0x0083EB4C));
    if (x[0].f[0] > at<float>(time_slot, 0)) {
        for (int i = 0; i < 4; i++) x[0].u[i] = 0;
        at<uint32_t>(time_slot, 0) = x[0].u[0];
    }
    const uint32_t node = InfoNode(info, index);
    uint32_t eax = node;
    const int32_t n = at<uint16_t>(node, 0x20);
    // each call gets the blend time in eax too
    for (int32_t j = 0; j < n; j++)
        eax = AnimTree_ClearGoalWeight_r(info, at<uint16_t>(node, 0x36) + j, time_slot, at<uint32_t>(time_slot, 0));
    return eax;
}

// AnimTree_FreeInfo (tree info in ebx; cdecl: anim index): the anim's object (+0x2c of the 0x965cf0 entry) released in
// the tree's memory context (+0x10 when not -1), the anim back on the free list (head word 0x965cfc, links +0xa/+0xc)
// and the tree's anim count (+0x14) one down, returned
uint32_t AnimTree_FreeInfo(uint32_t info, uint32_t slot) {
    const uint16_t a = at<uint16_t>(slot, 0);
    const uint32_t e = uint32_t(a) * 0x30 + 0x00965CF0;
    if (at<uint32_t>(e, 0x2C) != 0) {
        const uint32_t context = at<uint32_t>(info, 0x10);
        uint8_t saved = 0;
        if (context != 0xFFFFFFFF) {
            saved = title_global<uint8_t>(0x0095F5D0);
            title_global<uint8_t>(0x0095F5D1) = 0;
            title_global<uint8_t>(0x0095F5D0) = 1;
            CallRegs(0x0028F6C0, {{&X86Context::esi, title_global<uint32_t>(0x0095F638)}, {&X86Context::edi, context}},
                     {});
        }
        const uint32_t obj = at<uint32_t>(e, 0x2C);
        if (obj != 0) CallReg(&X86Context::ecx, obj, at<uint32_t>(at<uint32_t>(obj, 0), 0), {1});
        at<uint32_t>(e, 0x2C) = 0;
        if (context != 0xFFFFFFFF) {
            title_global<uint8_t>(0x0095F5D1) = 0;
            title_global<uint8_t>(0x0095F5D0) = saved;
            CallReg(&X86Context::edx, title_global<uint32_t>(0x0095F638), 0x0028C690, {});
        }
    }
    at<uint16_t>(e, 0x0A) = 0;
    const uint16_t head = title_global<uint16_t>(0x00965CFC);
    at<uint16_t>(e, 0x0C) = head;
    at<uint16_t>(uint32_t(head) * 0x30, 0x00965CFA) = a;
    title_global<uint16_t>(0x00965CFC) = a;
    at<uint32_t>(info, 0x14) = at<uint32_t>(info, 0x14) - 1;
    return at<uint32_t>(info, 0x14);
}

// AnimTree_ClearNode_r (cdecl: tree info, node): the node's children cleared, then its anim freed (its index written
// to the first argument) and the node's anim index to 0
uint32_t AnimTree_ClearNode_r(uint32_t info, uint32_t index, uint32_t slot) {
    const uint16_t a = at<uint16_t>(info + index * 2, 0x18);
    at<uint32_t>(slot, 0) = a;
    if (a == 0) return index;
    const uint32_t node = InfoNode(info, index);
    const int32_t n = at<uint16_t>(node, 0x20);
    for (int32_t j = 0; j < n; j++) {
        // each call's first argument, below the game's stack, takes its own anim index
        GuestArray<uint32_t, 1> s({0});
        AnimTree_ClearNode_r(info, at<uint16_t>(node, 0x36) + j, s.addr());
    }
    const uint32_t eax = AnimTree_FreeInfo(info, slot);
    at<uint16_t>(info + index * 2, 0x18) = 0;
    return eax;
}

// AnimData_EnsureLoaded (node in edi): a node without its anim data (+0x24) loaded since the last level (+0x2c
// against 0x8d508c) drops its notetracks (+0x28, a counted array of 12-byte names) and looks the data up again
uint32_t AnimData_EnsureLoaded(uint32_t node) {
    uint32_t eax = at<uint32_t>(node, 0x24);
    if (eax != 0) return eax;
    eax = at<uint32_t>(node, 0x2C);
    if (eax == title_global<uint32_t>(0x008D508C)) return eax;
    const uint32_t notes = at<uint32_t>(node, 0x28);
    if (notes != 0) {
        const uint32_t n = at<uint32_t>(notes - 4, 0);
        uint32_t e = notes + n * 12;
        if (int32_t(n - 1) >= 0) {
            for (uint32_t k = n; k != 0; k--) {
                e -= 12;
                CallReg(&X86Context::ecx, e, 0x0011D640, {});
            }
        }
        Call(0x000428D0, {notes - 4});
        at<uint32_t>(node, 0x28) = 0;
    }
    at<uint32_t>(node, 0x2C) = title_global<uint32_t>(0x008D508C);
    eax = Call(0x0008D950, {node});
    if (eax != 0 && at<uint32_t>(eax, 0) != title_global<uint32_t>(0x00903F98)) eax = 0;
    at<uint32_t>(node, 0x24) = eax;
    return Call(0x002B7E40, {node});
}

// AnimTree_EnsureAnimLoaded (cdecl: tree handle): the node's anim data loaded; xmm0 its length (+0x38), or 1 without
uint32_t AnimTree_EnsureAnimLoaded(uint32_t handle) {
    const uint32_t node = HandleNode(handle);
    uint32_t eax = at<uint32_t>(node, 0x24);
    if (eax == 0) {
        GameEsp esp(t_ctx->esp - 8);
        eax = AnimData_EnsureLoaded(node);
    }
    const uint32_t data = at<uint32_t>(node, 0x24);
    SetScalar(0, data != 0 ? at<float>(data, 0x38) : g(0x0083EB20));
    return eax;
}

// AnimTree_BlendWeightsForModel (object in edi, blend time in xmm0 to 0x92f550): each of the object's trees (+0,
// count +0x2e) through 0x2c9c20 from the root
uint32_t AnimTree_BlendWeightsForModel(uint32_t obj, uint32_t eax) {
    if (at<uint32_t>(obj, 0) == 0) return eax;
    const uint8_t n = at<uint8_t>(obj, 0x2E);
    title_global<uint32_t>(0x0092F550) = t_ctx->xmm[0].u[0];
    if (n == 0) return eax & ~0xFFu;
    GameEsp esp(t_ctx->esp - 4);
    int32_t i = 0;
    do {
        const uint32_t tree = at<uint32_t>(obj + uint32_t(i) * 4, 0);
        title_global<uint32_t>(0x00928588) = tree;
        if (tree != 0) Call(0x002C9C20, {0});
        i++;
    } while (i < int32_t(at<uint8_t>(obj, 0x2E)));
    return at<uint8_t>(obj, 0x2E);
}

uint32_t AnimTree_Free(uint32_t info);

// AnimTree_FindHeaviestLeaf_r (cdecl: node; the tree info at 0x928588): the node for a leaf, else the leaf found
// under the heaviest child (weight +0x10 of the 0x965d00 entry) with one; 0 for none. The best weight is kept in the
// argument's slot; xmm0 and xmm1 as the game leaves them
uint32_t AnimTree_FindHeaviestLeaf_r(uint32_t index, uint32_t slot) {
    auto& x = t_ctx->xmm;
    const uint32_t node = InfoNode(title_global<uint32_t>(0x00928588), index);
    if (at<uint16_t>(node, 0x20) == 0) return index;
    for (int i = 0; i < 4; i++) x[0].u[i] = 0;
    uint32_t best = 0;
    at<uint32_t>(slot, 0) = x[0].u[0];
    for (uint32_t j = 0; j < at<uint16_t>(node, 0x20); j++) {
        const uint32_t child = at<uint16_t>(node, 0x36) + j;
        const uint32_t info = title_global<uint32_t>(0x00928588);
        SetScalar(1, at<float>(slot, 0));
        const uint32_t w = at<uint32_t>(uint32_t(at<uint16_t>(info + child * 2, 0x18)) * 0x30 + 0x00965D10, 0);
        SetScalar(0, std::bit_cast<float>(w));
        if (x[1].f[0] >= x[0].f[0]) continue;
        uint32_t r;
        {
            GuestArray<uint32_t, 1> s({child});
            r = AnimTree_FindHeaviestLeaf_r(child, s.addr());
        }
        if (r != 0) {
            SetScalar(0, std::bit_cast<float>(w));
            at<uint32_t>(slot, 0) = w;
            best = r;
        }
    }
    return best;
}

// AnimTree_SyncChildTimes_r (cdecl: node, source anim): each child's anim takes the source's rate and times (+0x10,
// +0x14, +0x18, +0x1a), its note index updated, then its children's. eax the node, or its child count
uint32_t AnimTree_SyncChildTimes_r(uint32_t index, uint32_t src) {
    const uint32_t node = InfoNode(title_global<uint32_t>(0x00928588), index);
    if (at<uint16_t>(node, 0x20) == 0) return node;
    for (uint32_t j = 0; j < at<uint16_t>(node, 0x20); j++) {
        const uint32_t child = at<uint16_t>(node, 0x36) + j;
        const uint16_t a = at<uint16_t>(title_global<uint32_t>(0x00928588) + child * 2, 0x18);
        if (a == 0) continue;
        const uint32_t e = uint32_t(a) * 0x30 + 0x00965CF0;
        at<uint32_t>(e, 0x10) = at<uint32_t>(src, 0x10);
        at<uint16_t>(e, 0x18) = at<uint16_t>(src, 0x18);
        at<uint32_t>(e, 0x14) = at<uint32_t>(src, 0x14);
        at<uint16_t>(e, 0x1A) = at<uint16_t>(src, 0x1A);
        AnimTree_UpdateNoteIndex(child);
        AnimTree_SyncChildTimes_r(child, src);
    }
    return at<uint16_t>(node, 0x20);
}

// AnimTree_SampleRootTransform / AnimTree_SampleRootTransformBetween (node in eax; cdecl: out, time / out, from, to):
// the node's anim data (+0x24, loaded by AnimData_EnsureLoaded when missing) opened as a clip player (0x93950: 0x30
// bytes; 0x87dd0 with the data and its +0x30), whose skeleton (+0xc, kept only with the type 0x903fdc) starts a pose
// object on the stack (0x87ad0); the player samples the root (0x881c0: the time, or from and to, with to + 1
// (0x83eb20) when it wrapped, written back to its argument), the root's transform (0x86d30) goes through 0x1cae0
// into 32 bytes at out, then the player and the pose object are freed. esp the function's entry esp; eax as the
// game leaves it
uint32_t AnimTree_SampleRoot(uint32_t node, uint32_t esp, bool between) {
    const uint32_t f = ((esp - 4) & ~0xFu) - 0x60;
    GameEsp ge(f);
    const uint32_t out = at<uint32_t>(esp, 4);
    uint32_t eax = at<uint32_t>(node, 0x24);
    if (eax == 0) eax = CallRegs(0x002BFB90, {{&X86Context::eax, 0}, {&X86Context::edi, node}}, {});
    uint32_t data = at<uint32_t>(node, 0x24);
    if (data == 0) return eax;
    const uint32_t extra = at<uint32_t>(data, 0x30);
    eax = Call(0x00093950, {0x30, 4, 0});
    if (eax == 0) return eax;
    const uint32_t player = CallRegs(0x00087DD0, {{&X86Context::ecx, eax}, {&X86Context::esi, data}, {&X86Context::edi, extra}},
                                     {data, extra});
    if (player == 0) return 0;
    uint32_t skel = at<uint32_t>(player, 0x0C);
    if (skel != 0 && at<uint32_t>(skel, 0) != title_global<uint32_t>(0x00903FDC)) skel = 0;
    const uint32_t pose = f + 0x10;
    CallRegs(0x00087AD0, {{&X86Context::ecx, pose}, {&X86Context::ebx, player}, {&X86Context::esi, skel}}, {skel, 0});
    const uint32_t last = at<uint32_t>(skel, 0x60) - 1;
    if (between) {
        auto& x = t_ctx->xmm;
        SetScalar(1, std::bit_cast<float>(at<uint32_t>(esp, 8)));
        SetScalar(0, std::bit_cast<float>(at<uint32_t>(esp, 0x0C)));
        if (x[1].f[0] > x[0].f[0]) {
            x[0].f[0] = x[0].f[0] + g(0x0083EB20);
            at<float>(esp, 0x0C) = x[0].f[0];
        }
        CallRegs(0x000881C0,
                 {{&X86Context::eax, at<uint32_t>(esp, 8)}, {&X86Context::ecx, player}, {&X86Context::edx, pose},
                  {&X86Context::ebx, player}, {&X86Context::esi, skel + 0xC8}, {&X86Context::edi, extra}},
                 {at<uint32_t>(esp, 0x0C), at<uint32_t>(esp, 8), pose, skel + 0xC8, last, 0});
        CallRegs(0x00086D30,
                 {{&X86Context::eax, pose}, {&X86Context::ecx, at<uint32_t>(pose, 0)}, {&X86Context::edx, f + 0x20},
                  {&X86Context::ebx, player}, {&X86Context::esi, skel + 0xC8}, {&X86Context::edi, extra}},
                 {pose, f + 0x20});
    } else {
        CallRegs(0x000881C0,
                 {{&X86Context::eax, at<uint32_t>(esp, 8)}, {&X86Context::ecx, player}, {&X86Context::edx, pose},
                  {&X86Context::ebx, player}, {&X86Context::esi, skel + 0xC8}, {&X86Context::edi, extra}},
                 {at<uint32_t>(esp, 8), 0, pose, skel + 0xC8, last, 0});
        CallRegs(0x00086D30,
                 {{&X86Context::ecx, at<uint32_t>(pose, 0)}, {&X86Context::edx, pose}, {&X86Context::ebx, player},
                  {&X86Context::esi, skel + 0xC8}, {&X86Context::edi, extra}},
                 {pose, f + 0x20});
    }
    const uint32_t src = CallRegs(0x0001CAE0, {{&X86Context::ebx, player}, {&X86Context::edi, out}},
                                  {f + 0x40, out, f + 0x20});
    for (uint32_t k = 0; k < 8; k++) at<uint32_t>(out, k * 4) = at<uint32_t>(src, k * 4);
    CallRegs(at<uint32_t>(at<uint32_t>(player, 0), 0),
             {{&X86Context::ecx, player}, {&X86Context::ebx, player}, {&X86Context::esi, src + 0x20},
              {&X86Context::edi, out + 0x20}},
             {1});
    return CallRegs(0x00086DA0,
                    {{&X86Context::ecx, pose}, {&X86Context::ebx, player}, {&X86Context::esi, src + 0x20},
                     {&X86Context::edi, out + 0x20}},
                    {});
}

// AnimTree_DebugDraw_r (cdecl: tree info, node, depth, &line): for a node whose anim (0x965d00 entries) has a weight
// (+0x14), one debug text line (0x23bf30, white, at x 0x10 + 12 * depth, y (line + 2) * 16; line counted up) made
// by va (0x2a93d0) from the weights (+0x14, +0x10), the times (+4, +0) and, for a leaf, the anim's name (its data's
// +0xc, 0x832aec without data) and its time in seconds ((+0 - +4, plus 1 when negative) times its data's length
// +0x38); for a parent the node's name (0x95f49c +0x870 with the tree handle, else its index), then its children
// with depth + 1. esp the function's entry esp; eax as the game leaves it
uint32_t AnimTree_DebugDraw_r(uint32_t info, uint32_t index, uint32_t depth, uint32_t line, uint32_t esp,
                              uint32_t eax) {
    auto& x = t_ctx->xmm;
    const uint32_t f = ((esp - 4) & ~7u) - 0x28;  // the game's esp after its prologue
    const uint16_t a = at<uint16_t>(info + index * 2, 0x18);
    if (a == 0) return eax;
    const uint32_t tree = at<uint32_t>(info, 8);
    const uint32_t node = (index < at<uint32_t>(tree, 4) ? index : 0) * 0x38 + at<uint32_t>(tree, 8);
    for (int i = 0; i < 4; i++) x[1].u[i] = 0;
    const uint32_t anim = uint32_t(a) * 0x30 + 0x00965D00;
    SetScalar(0, at<float>(anim, 0x14));
    const uint32_t children = at<uint16_t>(node, 0x20);
    at<uint32_t>(f, 0x14) = node;
    at<uint32_t>(f, 0x10) = children;
    eax = LahfCompare(node, x[0].f[0], x[1].f[0]);
    if (x[0].f[0] == x[1].f[0]) return eax;
    auto put_double = [&](uint32_t addr, float v) { at<double>(addr, 0) = double(v); };
    // the text drawn: white (four 1s at f + 0x18), x 0x10 + 12 * depth, y (line + 2) * 16; the line counted up
    auto draw = [&](uint32_t text, uint32_t call_esp) {
        SetScalar(0, g(0x0083EB20));
        for (uint32_t k = 0; k < 4; k++) at<float>(f + 0x18, k * 4) = x[0].f[0];
        GameEsp ge(call_esp);
        CallRegs(0x0023BF30, {{&X86Context::eax, f + 0x18}},
                 {text, depth * 12 + 0x10, (at<uint32_t>(line, 0) + 2) << 4, 0, 0x3F800000});
    };
    if (children == 0) {
        SetScalar(0, at<float>(anim, 0));
        x[0].f[0] = x[0].f[0] - at<float>(anim, 4);
        at<float>(f, 0x10) = x[0].f[0];
        if (x[1].f[0] > x[0].f[0]) {
            x[0].f[0] = x[0].f[0] + g(0x0083EB20);
            at<float>(f, 0x10) = x[0].f[0];
        }
        if (at<uint32_t>(node, 0x24) == 0) {
            GameEsp ge(f);
            CallRegs(0x002BFB90, {{&X86Context::eax, 0}, {&X86Context::edi, node}}, {});
            SetScalar(0, at<float>(f, 0x10));
            for (int i = 0; i < 4; i++) x[1].u[i] = 0;
        }
        const uint32_t data = at<uint32_t>(node, 0x24);
        if (data != 0) {
            SetScalar(2, at<float>(data, 0x38));
            if (!(x[2].f[0] == x[1].f[0])) {
                SetScalar(1, g(0x0083EB20));
                x[1].f[0] = x[1].f[0] / x[2].f[0];
            }
            x[0].f[0] = x[0].f[0] / x[1].f[0];
            at<float>(f, 0x10) = x[0].f[0];
        } else {
            at<float>(f, 0x10) = x[1].f[0];
        }
        const uint32_t name = data != 0 ? data + 0x0C : 0x00832AEC;
        const uint32_t args = f - 0x28;
        put_double(args + 0x20, at<float>(f, 0x10));
        put_double(args + 0x18, at<float>(anim, 0));
        put_double(args + 0x10, at<float>(anim, 4));
        put_double(args + 0x08, at<float>(anim, 0x10));
        put_double(args + 0x00, at<float>(anim, 0x14));
        uint32_t text;
        {
            GameEsp ge(args);
            text = Call(0x002A93D0, {0x00832AC8, name});
        }
        draw(text, f - 0x30);
        eax = at<uint32_t>(line, 0) + 1;
        at<uint32_t>(line, 0) = eax;
        return eax;
    }
    const uint32_t trees = at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x0095F524), 4), 4);
    const int32_t d = int32_t(tree - trees);
    const int32_t hi = int32_t((int64_t(d) * 0x2AAAAAAB) >> 32) >> 1;
    const uint32_t handle = ((uint32_t(hi) + (uint32_t(hi) >> 31)) << 16) + index;
    uint32_t leaf;
    {
        GameEsp ge(f);
        leaf = CallRegs(0x002AECD0, {{&X86Context::eax, index}, {&X86Context::ecx, tree}}, {});
    }
    const uint32_t table = title_global<uint32_t>(0x0095F49C);
    uint32_t name;
    {
        GameEsp ge(f);
        name = CallRegs(at<uint32_t>(table, 0x870), {{&X86Context::eax, table}, {&X86Context::ecx, table}}, {handle});
    }
    uint32_t text;
    if (leaf != 0) {
        const uint32_t args = f - 0x20;
        put_double(args + 0x18, at<float>(anim, 0));
        put_double(args + 0x10, at<float>(anim, 4));
        put_double(args + 0x08, at<float>(anim, 0x10));
        put_double(args + 0x00, at<float>(anim, 0x14));
        GameEsp ge(args);
        text = name != 0 ? Call(0x002A93D0, {0x00832AAC, name}) : Call(0x002A93D0, {0x00832A90, index});
    } else {
        const uint32_t args = f - 0x10;
        put_double(args + 0x08, at<float>(anim, 0x10));
        put_double(args + 0x00, at<float>(anim, 0x14));
        GameEsp ge(args);
        text = name != 0 ? Call(0x002A93D0, {0x00832A80, name}) : Call(0x002A93D0, {0x00832A70, index});
    }
    draw(text, f);
    at<uint32_t>(line, 0) = at<uint32_t>(line, 0) + 1;
    eax = at<uint32_t>(f, 0x10);
    for (uint32_t i = 0; int32_t(i) < int32_t(eax); i++) {
        GameEsp ge(f);
        Call(0x002C4310, {info, at<uint16_t>(at<uint32_t>(f, 0x14), 0x36) + i, depth + 1, line});
        eax = at<uint32_t>(f, 0x10);
    }
    return eax;
}

// AnimTree_ProcessNotetracks (cdecl: anim, node; the entity at 0x95f51c): the notetracks (12-byte entries from the
// node's +0x28 while +4 is set, the time at +8) passed by the step from 0x93e754 to 0x927f58 notified to the entity
// under the anim's name (+4), from the anim's note index (+2); the index then moved to the next note. A node whose
// first note is the special name 0x832af8 notifies the entity at [0x95f534]+4 (written to 0x95f51c) with that name.
// An anim at time 0 (0x83eb20), or a parent without an anim (+0) wrapped or at time 0, notifies the end (0x965ce8)
// only. A parent's notes are its anim's node's (+0 through the tree at 0x928588; written to the node argument). esp
// the function's entry esp; eax and xmm0-2 as the game leaves them
uint32_t AnimTree_ProcessNotetracks(uint32_t anim, uint32_t node, uint32_t esp) {
    auto& x = t_ctx->xmm;
    const uint32_t frame = esp - 0x18, local = esp - 4;
    const uint32_t ebp = anim + 4;
    bool special = false;
    uint32_t eax = at<uint32_t>(node, 0x28);
    uint32_t ent;
    if (eax != 0 && at<uint32_t>(eax, 0) != 0 && at<uint32_t>(eax, 0) + 6 != 0 &&
        at<uint8_t>(at<uint32_t>(eax, 0), 6) != 0) {
        GameEsp ge(frame);
        eax = Call(0x001EFB10, {at<uint32_t>(eax, 0) + 6, 0x00832AF8});
        if (eax != 0) {
            eax = title_global<uint32_t>(0x0095F534);
            ent = at<uint32_t>(eax, 4);
            title_global<uint32_t>(0x0095F51C) = ent;
            special = true;
        } else {
            ent = title_global<uint32_t>(0x0095F51C);
        }
    } else {
        ent = title_global<uint32_t>(0x0095F51C);
    }
    if (ent == 0) return eax;
    eax = at<uint32_t>(anim, 4);
    if (eax == 0) return 0;
    // the end notified: 22df0(name, 0x965ce8) with the entity in ebx
    auto notify_end = [&]() {
        GameEsp ge(frame);
        return CallRegs(0x00022DF0, {{&X86Context::ebx, ent}, {&X86Context::esi, ent}, {&X86Context::ebp, ebp}},
                        {at<uint32_t>(ebp, 0), 0x00965CE8});
    };
    SetScalar(0, title_global<float>(0x0093E754));
    SetScalar(2, g(0x0083EB20));
    eax = LahfCompare(eax, x[0].f[0], x[2].f[0]);
    if (x[0].f[0] == x[2].f[0]) return notify_end();
    if (at<uint16_t>(node, 0x20) != 0) {
        const uint16_t a = at<uint16_t>(anim, 0);
        eax = (eax & 0xFFFF0000u) | a;
        if (a == 0) {
            SetScalar(1, title_global<float>(0x00927F58));
            if (x[0].f[0] > x[1].f[0]) return notify_end();
            eax = LahfCompare(eax, x[1].f[0], x[2].f[0]);
            if (!(x[1].f[0] == x[2].f[0])) return eax;
            return notify_end();
        }
        const uint32_t tree = at<uint32_t>(title_global<uint32_t>(0x00928588), 8);
        eax = a < at<uint32_t>(tree, 4) ? a : 0;
        eax = eax * 0x38 + at<uint32_t>(tree, 8);
        at<uint32_t>(esp, 8) = eax;
        node = eax;
    }
    const uint16_t idx = at<uint16_t>(anim, 2);
    eax = (eax & 0xFFFF0000u) | idx;
    if (int16_t(idx) < 0) return eax;
    SetScalar(1, title_global<float>(0x00927F58));
    eax = at<uint32_t>(node, 0x28);
    uint32_t edi = eax + uint32_t(int32_t(int16_t(idx))) * 12;
    // 2bfaa0(note) with the name in ecx, the entity in edx
    auto notify = [&](uint32_t note, uint32_t name, uint32_t who) {
        GameEsp ge(frame);
        CallRegs(0x002BFAA0,
                 {{&X86Context::eax, note}, {&X86Context::ecx, name}, {&X86Context::edx, who}, {&X86Context::ebp, ebp}},
                 {note + 4});
    };
    // the anim's note index moved to the next note after the time at 0x927f58
    auto next_index = [&]() {
        SetScalar(2, title_global<float>(0x00927F58));
        eax = CallEax(0x002A8330, at<uint32_t>(esp, 8), {});
        at<uint16_t>(anim, 2) = uint16_t(eax);
        return eax;
    };
    if (x[0].f[0] > x[1].f[0]) {
        // wrapped: the notes from the index to the end, then those from the start before the new time
        if (x[1].f[0] > at<float>(edi, 8)) {
            // (the game's loop for a note index already past the new time: each note to the entity directly)
            for (;;) {
                {
                    GameEsp ge(frame);
                    CallRegs(0x00022DF0, {{&X86Context::ebx, ent}, {&X86Context::esi, ent}, {&X86Context::edi, edi},
                                          {&X86Context::ebp, ebp}}, {at<uint32_t>(ebp, 0), edi});
                    CallRegs(0x002B75C0, {{&X86Context::ebx, ent}, {&X86Context::esi, ent}, {&X86Context::edi, edi},
                                          {&X86Context::ebp, ebp}}, {at<uint32_t>(edi, 4)});
                }
                eax = at<uint32_t>(edi, 0x10);
                SetScalar(2, title_global<float>(0x00927F58));
                edi += 0x0C;
                if (eax == 0 || !(x[2].f[0] > at<float>(edi, 8))) break;
                ent = title_global<uint32_t>(0x0095F51C);
            }
            return next_index();
        }
        if (x[0].f[0] > at<float>(edi, 8)) return eax;
        for (;;) {
            notify(edi, ebp, ent);
            eax = at<uint32_t>(edi, 0x10);
            edi += 0x0C;
            if (eax == 0) break;
            ent = title_global<uint32_t>(0x0095F51C);
        }
        uint32_t esi = at<uint32_t>(node, 0x28);
        SetScalar(2, title_global<float>(0x00927F58));
        while (x[2].f[0] > at<float>(esi, 8)) {
            notify(esi, ebp, title_global<uint32_t>(0x0095F51C));
            SetScalar(2, title_global<float>(0x00927F58));
            esi += 0x0C;
        }
        eax = CallEax(0x002A8330, node, {});
        at<uint16_t>(anim, 2) = uint16_t(eax);
        return eax;
    }
    eax = LahfCompare(eax, x[1].f[0], x[2].f[0]);
    if (x[1].f[0] == x[2].f[0]) {
        // the anim ended at time 0: every note from the index on
        if (x[0].f[0] > at<float>(edi, 8)) return eax;
        for (;;) {
            notify(edi, ebp, ent);
            eax = at<uint32_t>(edi, 0x10);
            edi += 0x0C;
            if (eax == 0) return eax;
            ent = title_global<uint32_t>(0x0095F51C);
        }
    }
    SetScalar(2, at<float>(edi, 8));
    if (x[2].f[0] >= x[1].f[0]) return eax;
    if (x[0].f[0] > x[2].f[0]) return eax;
    uint32_t ebx = edi + 4;
    for (;;) {
        uint32_t name = ebp;
        if (special) {
            GameEsp ge(frame);
            at<uint32_t>(local, 0) = CallRegs(0x00292FE0, {{&X86Context::edx, 0x00832AF8}}, {});
            name = local;
        }
        notify(edi, name, ent);
        eax = at<uint32_t>(ebx, 0x0C);
        SetScalar(2, title_global<float>(0x00927F58));
        ebx += 0x0C;
        edi += 0x0C;
        if (eax == 0 || !(x[2].f[0] > at<float>(ebx, 4))) break;
        ent = title_global<uint32_t>(0x0095F51C);
    }
    return next_index();
}

// AnimTree_ProcessNotetracks_r (cdecl: anim, node): the anim's notetracks through 0x2c45f0, then each child's with
// an anim of weight (+0x24) and goal weight (+0x20) other than 0, each call at the game's stack depth (esp the
// function's own). eax as the game's lahf and calls leave it
uint32_t AnimTree_ProcessNotetracks_r(uint32_t anim, uint32_t node, uint32_t esp) {
    auto& x = t_ctx->xmm;
    uint32_t eax;
    {
        GameEsp at_game(esp - 8);
        eax = Call(0x002C45F0, {anim, node});
    }
    if (at<uint16_t>(node, 0x20) == 0) return eax;
    uint32_t info = title_global<uint32_t>(0x00928588);
    for (uint32_t j = 0; j < at<uint16_t>(node, 0x20); j++) {
        const uint32_t child = at<uint16_t>(node, 0x36) + j;
        const uint16_t a = at<uint16_t>(info + child * 2, 0x18);
        eax = (eax & 0xFFFF0000u) | a;
        if (a == 0) continue;
        for (int i = 0; i < 4; i++) x[0].u[i] = 0;
        eax = a;
        const uint32_t e = uint32_t(a) * 0x30 + 0x00965CF0;
        SetScalar(1, at<float>(e, 0x24));
        eax = LahfCompare(eax, x[1].f[0], x[0].f[0]);
        if (x[1].f[0] == x[0].f[0]) continue;
        SetScalar(1, at<float>(e, 0x20));
        eax = LahfCompare(eax, x[1].f[0], x[0].f[0]);
        if (x[1].f[0] == x[0].f[0]) continue;
        eax = AnimTree_ProcessNotetracks_r(e, InfoNode(info, child), esp - 0x1C);
        info = title_global<uint32_t>(0x00928588);
    }
    return eax;
}

// AnimTree_FlushClearLists: the trees queued at 0x987074 (count 0x987070) cleared and freed, those at 0x987878
// (count 0x987874) cleared; both counts to 0. eax the second count as last read
uint32_t AnimTree_FlushClearLists() {
    for (int32_t i = 0; i < int32_t(title_global<uint32_t>(0x00987070)); i++) {
        const uint32_t info = at<uint32_t>(0x00987074 + uint32_t(i) * 4, 0);
        GuestArray<uint32_t, 2> s({info, 0});
        AnimTree_ClearNode_r(info, 0, s.addr());
        AnimTree_Free(info);
    }
    title_global<uint32_t>(0x00987070) = 0;
    uint32_t eax = title_global<uint32_t>(0x00987874);
    for (int32_t i = 0; i < int32_t(eax); i++) {
        const uint32_t info = at<uint32_t>(0x00987878 + uint32_t(i) * 4, 0);
        GuestArray<uint32_t, 2> s({info, 0});
        AnimTree_ClearNode_r(info, 0, s.addr());
        eax = title_global<uint32_t>(0x00987874);
    }
    title_global<uint32_t>(0x00987874) = 0;
    return eax;
}

// the tree's node (an index out of range taken as 0)
uint32_t TreeNode(uint32_t tree, uint32_t index) {
    if (index >= at<uint32_t>(tree, 4)) index = 0;
    return index * 0x38 + at<uint32_t>(tree, 8);
}

// AnimTree_ActivateParents (node in eax; cdecl: weight): up from the node, each parent without an anim (+0x18 of the
// info) gets one (0x2c3ed0) heading for weight 1 (the root) or 0 with the blend time from the weight; stops at a
// parent that has one. eax the last anim, or the nodes
uint32_t AnimTree_ActivateParents(uint32_t index, uint32_t weight_slot) {
    auto& x = t_ctx->xmm;
    uint32_t eax = index;
    if (index == 0) return eax;
    do {
        const uint32_t info = title_global<uint32_t>(0x00928588);
        const uint32_t tree = at<uint32_t>(info, 8);
        eax = at<uint32_t>(tree, 8);
        index = at<uint16_t>(TreeNode(tree, index), 0x22);
        if (at<uint16_t>(info + index * 2, 0x18) != 0) return eax;
        const uint32_t weight = at<uint32_t>(weight_slot, 0);
        for (int i = 0; i < 4; i++) x[0].u[i] = 0;
        eax = CallEax(0x002C3ED0, index, {info});
        const uint32_t a = eax;
        for (int i = 0; i < 4; i++) x[3].u[i] = 0;
        if (index == 0) {
            SetScalar(1, g(0x0083EB20));
            x[2] = x[3];
        } else {
            SetScalar(2, std::bit_cast<float>(weight));
            SetScalar(1, 0.0f);
        }
        x[0] = x[1];
        x[0].f[0] = x[0].f[0] - at<float>(a, 0x24);
        SetScalar(0, std::bit_cast<float>(x[0].u[0] & 0x7FFFFFFFu));
        x[0].f[0] = x[0].f[0] * x[2].f[0];
        SetScalar(2, g(0x0083EB4C));
        at<uint32_t>(a, 0x20) = x[1].u[0];
        at<uint32_t>(a, 0x1C) = x[0].u[0];
        if (x[2].f[0] > x[0].f[0]) {
            at<uint32_t>(a, 0x1C) = x[3].u[0];
            at<uint32_t>(a, 0x24) = x[1].u[0];
        } else {
            SetScalar(0, at<float>(a, 0x24));
            eax = LahfCompare(eax, x[0].f[0], x[3].f[0]);
            if (x[0].f[0] == x[3].f[0]) {
                x[1].f[0] = x[1].f[0] * x[2].f[0];
                at<uint32_t>(a, 0x24) = x[1].u[0];
            }
        }
        SetScalar(0, g(0x0083EB20));
        at<uint32_t>(a, 0x28) = x[0].u[0];
        at<uint16_t>(a, 2) = 0xFFFF;
        at<uint16_t>(a, 0) = 0;
    } while (index != 0);
    return eax;
}

// AnimTree_CopyInfos (source info in eax, destination info in ecx): each node's anim copied (0x30 bytes of the
// 0x965cf0 entries), the destination's allocated (0x2c3ed0) where missing and freed where the source has none. eax the
// node count (the source without nodes)
uint32_t AnimTree_CopyInfos(uint32_t src, uint32_t dst) {
    const uint32_t count = at<uint32_t>(at<uint32_t>(src, 8), 4);
    if (int32_t(count) <= 0) return src;
    for (int32_t i = 0; i < int32_t(count); i++) {
        const uint16_t sa = at<uint16_t>(src + uint32_t(i) * 2, 0x18);
        const uint16_t da = at<uint16_t>(dst + uint32_t(i) * 2, 0x18);
        if (sa == 0) {
            if (da != 0) {
                GuestArray<uint32_t, 1> arg({da});
                AnimTree_FreeInfo(dst, arg.addr());
                at<uint16_t>(dst + uint32_t(i) * 2, 0x18) = 0;
            }
            continue;
        }
        const uint32_t to = da == 0 ? CallEax(0x002C3ED0, uint32_t(i), {dst}) : uint32_t(da) * 0x30 + 0x00965CF0;
        const uint32_t from = uint32_t(sa) * 0x30 + 0x00965CF0;
        for (uint32_t o = 0; o < 0x30; o += 4) at<uint32_t>(to, o) = at<uint32_t>(from, o);
    }
    return count;
}

// AnimTree_SetGoalWeightInternal (node in edi, the anim's +4 in ebx; cdecl: goal weight, blend time, rate, force):
// the node's anim (allocated by 0x2c3ed0 unless the goal is 0 and not forced) heads for the goal (the root for 1 at
// once) with a blend time from the difference, a rate (+0x28), its note index -1; a synced parent given ebx takes its
// heaviest leaf (+0). eax 2 when it has none, else 0
uint32_t AnimTree_SetGoalWeightInternal(uint32_t index, uint32_t ebx, uint32_t args) {
    auto& x = t_ctx->xmm;
    uint32_t info = title_global<uint32_t>(0x00928588);
    const uint16_t a = at<uint16_t>(info + index * 2, 0x18);
    uint32_t anim;
    if (a == 0) {
        SetScalar(0, at<float>(args, 0));
        if (x[0].f[0] == g(0x0083EAFC) && at<uint8_t>(args, 0x0C) == 0) return 0;
        anim = CallEax(0x002C3ED0, index, {info});
        info = title_global<uint32_t>(0x00928588);
    } else {
        anim = uint32_t(a) * 0x30 + 0x00965CF0;
    }
    for (int i = 0; i < 4; i++) x[3].u[i] = 0;
    if (index == 0) {
        SetScalar(0, g(0x0083EB20));
        x[2] = x[3];
        x[4] = x[0];
    } else {
        SetScalar(4, at<float>(args, 8));
        SetScalar(2, at<float>(args, 4));
        SetScalar(0, at<float>(args, 0));
    }
    x[1] = x[0];
    x[1].f[0] = x[1].f[0] - at<float>(anim, 0x24);
    SetScalar(1, std::bit_cast<float>(x[1].u[0] & 0x7FFFFFFFu));
    x[1].f[0] = x[1].f[0] * x[2].f[0];
    SetScalar(2, g(0x0083EB4C));
    at<uint32_t>(anim, 0x20) = x[0].u[0];
    at<uint32_t>(anim, 0x1C) = x[1].u[0];
    if (x[2].f[0] > x[1].f[0]) {
        at<uint32_t>(anim, 0x1C) = x[3].u[0];
        at<uint32_t>(anim, 0x24) = x[0].u[0];
    } else {
        SetScalar(1, at<float>(anim, 0x24));
        if (x[1].f[0] == x[3].f[0]) {
            x[0].f[0] = x[0].f[0] * x[2].f[0];
            at<uint32_t>(anim, 0x24) = x[0].u[0];
        }
    }
    at<uint32_t>(anim, 0x28) = x[4].u[0];
    if (ebx != 0) at<uint32_t>(anim, 4) = ebx;
    at<uint16_t>(anim, 2) = 0xFFFF;
    const uint32_t node = TreeNode(at<uint32_t>(info, 8), index);
    if (ebx != 0 && at<uint16_t>(node, 0x20) != 0 && (at<uint8_t>(node, 0x34) & 3) != 0) {
        uint32_t r;
        {
            GuestArray<uint32_t, 1> arg({index});
            r = AnimTree_FindHeaviestLeaf_r(index, arg.addr());
        }
        at<uint16_t>(anim, 0) = uint16_t(r);
        return uint16_t(r) != 0 ? 0 : 2;
    }
    at<uint16_t>(anim, 0) = 0;
    return 0;
}

// AnimTree_SetKnob (node in eax, goal in xmm5 (0 below 0x83eb4c); cdecl: tree info, blend time, rate, the anim's +4,
// -, restart): the siblings' goals cleared (0x2c3bd0), then as AnimTree_SetGoalWeightClamped with the goal written to
// the info's argument. eax UpdateNoteIndex's
uint32_t AnimTree_SetKnob(uint32_t index, uint32_t args) {
    auto& x = t_ctx->xmm;
    SetScalar(6, g(0x0083EB4C));
    for (int i = 0; i < 4; i++) x[7].u[i] = 0;
    if (x[6].f[0] > x[5].f[0]) x[5] = x[7];
    const uint32_t info = at<uint32_t>(args, 0);
    const uint32_t time = at<uint32_t>(args, 4);
    x[2] = x[5];
    CallRegs(0x002C3BD0, {{&X86Context::edi, index}, {&X86Context::ebx, info}, {&X86Context::esi, time}},
             {info, index, time});
    at<uint32_t>(args, 0) = x[5].u[0];
    title_global<uint32_t>(0x00928588) = info;
    if (x[6].f[0] > x[5].f[0]) at<uint32_t>(args, 0) = x[7].u[0];
    CallRegs(0x002C9940,
             {{&X86Context::edi, index}, {&X86Context::ebx, at<uint32_t>(args, 0x0C)}, {&X86Context::esi, time}},
             {at<uint32_t>(args, 0), time, at<uint32_t>(args, 8), 0});
    CallRegs(0x002CF220, {{&X86Context::eax, index}, {&X86Context::edi, index}, {&X86Context::esi, time}}, {time});
    CallRegs(0x002BE5A0, {{&X86Context::edi, index}, {&X86Context::esi, time}}, {index, at<uint32_t>(args, 0x14)});
    return AnimTree_UpdateNoteIndex(index);
}

// AnimTree_AllocInfo (node in eax; cdecl: tree info): an anim taken from the free list (head word 0x965cfc; none:
// 0x42460, eax 0) for the node, cleared; for a leaf with anim data its notetracks (built by 0x2b7e40 when missing)
// and, in the tree's memory context, a new 0x30-byte anim state (0x87dd0). eax the anim (0x965cf0 entry)
uint32_t AnimTree_AllocInfo(uint32_t index, uint32_t info) {
    const uint16_t head = title_global<uint16_t>(0x00965CFC);
    if (head == 0) {
        Call(0x00042460, {});
        return 0;
    }
    at<uint32_t>(info, 0x14) = at<uint32_t>(info, 0x14) + 1;
    const uint32_t e = uint32_t(head) * 0x30;
    const uint16_t next = at<uint16_t>(e, 0x00965CFC);
    title_global<uint16_t>(0x00965CFC) = next;
    at<uint16_t>(uint32_t(next) * 0x30, 0x00965CFA) = 0;
    at<uint16_t>(info + index * 2, 0x18) = head;
    Call(0x002971A0, {e + 0x00965D00, 0, 0x20});
    const uint32_t anim = e + 0x00965CF0;
    at<uint16_t>(anim, 0) = 0;
    at<uint32_t>(anim, 4) = 0;
    at<uint16_t>(anim, 2) = 0xFFFF;
    at<uint16_t>(anim, 8) = 0;
    const uint32_t node = TreeNode(at<uint32_t>(info, 8), index);
    if (at<uint16_t>(node, 0x20) != 0) return anim;
    if (at<uint32_t>(node, 0x24) == 0) {
        AnimData_EnsureLoaded(node);
        if (at<uint32_t>(node, 0x24) == 0) return anim;
    }
    const uint32_t notes = at<uint32_t>(node, 0x28);
    if (notes == 0) Call(0x002B7E40, {node});
    else at<uint32_t>(anim, 4) = at<uint32_t>(notes, 4);
    GuestArray<uint32_t, 2> scope({0, 0});
    CallRegs(0x0028FCC0, {{&X86Context::eax, 1}, {&X86Context::ecx, at<uint32_t>(info, 0x10)}}, {scope.addr()});
    const uint32_t data = at<uint32_t>(node, 0x24);
    const uint32_t length = at<uint32_t>(data, 0x30);
    const uint32_t mem = Call(0x00093950, {0x30, 4, 0});
    const uint32_t state = mem != 0 ? CallReg(&X86Context::ecx, mem, 0x00087DD0, {data, length}) : 0;
    at<uint32_t>(e, 0x00965D1C) = state;
    if (at<uint32_t>(scope.addr(), 0) != 0xFFFFFFFF) {
        title_global<uint8_t>(0x0095F5D1) = 0;
        title_global<uint8_t>(0x0095F5D0) = at<uint8_t>(scope.addr(), 4);
        CallReg(&X86Context::edx, title_global<uint32_t>(0x0095F638), 0x0028C690, {});
    }
    return anim;
}

// AnimTree_FreeInactive_r (cdecl: node; the tree info at 0x928588): the anim's weight (+0x10 of the 0x965d00 entry)
// to its last weight (+0x14), +0xc cleared; frees (AnimTree_FreeInfo) the anims of a subtree whose weights are all 0.
// AL 1 when something stays; eax as the game's lahf and calls leave it
uint32_t AnimTree_FreeInactive_r(uint32_t index, uint32_t eax) {
    auto& x = t_ctx->xmm;
    const uint32_t info = title_global<uint32_t>(0x00928588);
    const uint16_t a = at<uint16_t>(info + index * 2, 0x18);
    if (a == 0) return eax & ~0xFFu;
    for (int i = 0; i < 4; i++) x[0].u[i] = 0;
    const uint32_t s = uint32_t(a) * 0x30 + 0x00965D00;
    SetScalar(1, at<float>(s, 0x10));
    at<uint32_t>(s, 0x14) = x[1].u[0];
    at<uint32_t>(s, 0x0C) = x[0].u[0];
    const uint32_t node = TreeNode(at<uint32_t>(info, 8), index);
    const uint32_t n = at<uint16_t>(node, 0x20);
    eax = node;
    if (n != 0) {
        uint8_t any = 0;
        for (uint32_t j = 0; j < n; j++) {
            // each call gets the node in eax
            eax = AnimTree_FreeInactive_r(at<uint16_t>(node, 0x36) + j, node);
            if ((eax & 0xFF) != 0) any = 1;
        }
        eax = (eax & ~0xFFu) | any;
        if (any != 0) return (eax & ~0xFFu) | 1;
        for (int i = 0; i < 4; i++) x[0].u[i] = 0;
        SetScalar(1, at<float>(s, 0x14));
    }
    eax = LahfCompare(eax, x[1].f[0], x[0].f[0]);
    if (x[1].f[0] != x[0].f[0]) return (eax & ~0xFFu) | 1;
    SetScalar(1, at<float>(s, 0x10));
    eax = LahfCompare(eax, x[1].f[0], x[0].f[0]);
    if (x[1].f[0] != x[0].f[0]) return (eax & ~0xFFu) | 1;
    GuestArray<uint32_t, 1> arg({a});
    if (n == 0) {
        AnimTree_FreeInfo(info, arg.addr());
        eax = title_global<uint32_t>(0x00928588);
        at<uint16_t>(eax + index * 2, 0x18) = 0;
        return eax & ~0xFFu;
    }
    eax = AnimTree_FreeInfo(title_global<uint32_t>(0x00928588), arg.addr());
    at<uint16_t>(title_global<uint32_t>(0x00928588) + index * 2, 0x18) = 0;
    return eax & ~0xFFu;
}

// AnimTree_SetGoalWeight (node in eax; cdecl: tree info (to 0x928588), goal (0 below 0x83eb4c), blend time, rate, the
// anim's +4, -, restart): the goal set (0x2c9940), then each parent up without an active anim heading for weight 1
// over the blend time (the root at once; the goal argument keeps the time, the info's the last difference), the time
// reset (0x2be5a0) and the note index updated. eax UpdateNoteIndex's
uint32_t AnimTree_SetGoalWeight(uint32_t index, uint32_t args) {
    auto& x = t_ctx->xmm;
    const uint32_t info = at<uint32_t>(args, 0);
    title_global<uint32_t>(0x00928588) = info;
    if (g(0x0083EB4C) > at<float>(args, 4)) {
        for (int i = 0; i < 4; i++) x[0].u[i] = 0;
        at<uint32_t>(args, 4) = 0;
    } else {
        SetScalar(0, g(0x0083EB4C));
    }
    CallRegs(0x002C9940, {{&X86Context::edi, index}, {&X86Context::ebx, at<uint32_t>(args, 0x10)}},
             {at<uint32_t>(args, 4), at<uint32_t>(args, 8), at<uint32_t>(args, 0x0C), 0});
    uint32_t p = index;
    if (p != 0) {
        uint32_t info2 = title_global<uint32_t>(0x00928588);
        do {
            p = at<uint16_t>(TreeNode(at<uint32_t>(info, 8), p), 0x22);
            const uint16_t a = at<uint16_t>(info + p * 2, 0x18);
            for (int i = 0; i < 4; i++) x[3].u[i] = 0;
            if (a != 0) {
                SetScalar(0, at<float>(uint32_t(a) * 0x30, 0x00965D10));
                if (x[0].f[0] != x[3].f[0]) continue;
            }
            const uint16_t b = at<uint16_t>(info2 + p * 2, 0x18);
            SetScalar(0, at<float>(args, 8));
            at<uint32_t>(args, 4) = x[0].u[0];
            uint32_t anim;
            if (b == 0) {
                anim = CallEax(0x002C3ED0, p, {info2});
                info2 = title_global<uint32_t>(0x00928588);
                for (int i = 0; i < 4; i++) x[3].u[i] = 0;
            } else {
                anim = uint32_t(b) * 0x30 + 0x00965CF0;
            }
            if (p == 0) at<uint32_t>(args, 4) = x[3].u[0];
            SetScalar(1, g(0x0083EB20));
            SetScalar(2, g(0x0083EB4C));
            x[0] = x[1];
            x[0].f[0] = x[0].f[0] - at<float>(anim, 0x24);
            // the game keeps the difference in the tree info's argument slot
            at<uint32_t>(args, 0) = x[0].u[0];
            SetScalar(0, std::bit_cast<float>(x[0].u[0] & 0x7FFFFFFFu));
            x[0].f[0] = x[0].f[0] * at<float>(args, 4);
            at<uint32_t>(anim, 0x20) = x[1].u[0];
            at<uint32_t>(anim, 0x1C) = x[0].u[0];
            if (x[2].f[0] > x[0].f[0]) {
                at<uint32_t>(anim, 0x1C) = x[3].u[0];
                at<uint32_t>(anim, 0x24) = x[1].u[0];
            } else {
                SetScalar(0, at<float>(anim, 0x24));
                if (x[0].f[0] == x[3].f[0]) at<uint32_t>(anim, 0x24) = x[2].u[0];
            }
            at<uint32_t>(anim, 0x28) = x[1].u[0];
            at<uint16_t>(anim, 2) = 0xFFFF;
            at<uint16_t>(anim, 0) = 0;
        } while (p != 0);
    }
    Call(0x002BE5A0, {index, at<uint32_t>(args, 0x18)});
    return AnimTree_UpdateNoteIndex(index);
}

// AnimTree_GetAvgFrequency_r (cdecl: node; the tree info at 0x928588): xmm0 the node's frequency: for a leaf 1 over
// its anim data's length (+0x38; 0 for length 0, 1 without data), else the children's frequencies times their rates
// (+0x28) weighted by their weights (+0x24) over the weights' sum (kept in the node's argument slot), 0 for no
// weight. eax as the game's lahf and calls leave it
uint32_t AnimTree_GetAvgFrequency_r(uint32_t index, uint32_t slot) {
    auto& x = t_ctx->xmm;
    const uint32_t node = TreeNode(at<uint32_t>(title_global<uint32_t>(0x00928588), 8), index);
    uint32_t eax = node;
    const uint32_t n = at<uint16_t>(node, 0x20);
    if (n == 0) {
        const uint32_t data = at<uint32_t>(node, 0x24);
        if (data == 0) {
            SetScalar(0, g(0x0083EB20));
            return eax;
        }
        SetScalar(1, at<float>(data, 0x38));
        for (int i = 0; i < 4; i++) x[0].u[i] = 0;
        eax = LahfCompare(eax, x[1].f[0], x[0].f[0]);
        if (x[1].f[0] == x[0].f[0]) return eax;
        SetScalar(0, g(0x0083EB20));
        x[0].f[0] = x[0].f[0] / x[1].f[0];
        return eax;
    }
    for (int i = 0; i < 4; i++) x[0].u[i] = 0;
    at<uint32_t>(slot, 0) = 0;
    float sum = 0.0f;
    for (uint32_t j = 0; j < n; j++) {
        const uint32_t child = at<uint16_t>(node, 0x36) + j;
        const uint32_t info = title_global<uint32_t>(0x00928588);
        const uint16_t a = at<uint16_t>(info + child * 2, 0x18);
        eax = (info & 0xFFFF0000u) | a;
        if (a == 0) continue;
        const uint32_t anim = uint32_t(a) * 0x30 + 0x00965CF0;
        eax = a;
        SetScalar(1, at<float>(anim, 0x24));
        eax = LahfCompare(eax, x[1].f[0], x[0].f[0]);
        const float w = x[1].f[0];
        if (w == x[0].f[0]) continue;
        {
            GuestArray<uint32_t, 1> arg({child});
            eax = AnimTree_GetAvgFrequency_r(child, arg.addr());
        }
        const float r = x[0].f[0];
        eax = LahfCompare(eax, r, g(0x0083EAFC));
        if (r != g(0x0083EAFC)) {
            SetScalar(0, w);
            x[1] = x[0];
            x[1].f[0] = x[1].f[0] + at<float>(slot, 0);
            at<uint32_t>(slot, 0) = x[1].u[0];
            SetScalar(1, at<float>(anim, 0x28));
            x[1].f[0] = x[1].f[0] * r;
            x[1].f[0] = x[1].f[0] * x[0].f[0];
            x[1].f[0] = x[1].f[0] + sum;
            sum = x[1].f[0];
        }
        for (int i = 0; i < 4; i++) x[0].u[i] = 0;
    }
    SetScalar(1, at<float>(slot, 0));
    eax = LahfCompare(eax, x[1].f[0], x[0].f[0]);
    if (x[1].f[0] == x[0].f[0]) return eax;
    SetScalar(0, sum);
    x[0].f[0] = x[0].f[0] / x[1].f[0];
    return eax;
}

// the node's parent in the tree (an index out of range taken as 0)
uint32_t TreeParent(uint32_t tree, uint32_t index) {
    return at<uint16_t>(TreeNode(tree, index), 0x22);
}

// AnimTree_ResetTime (cdecl: node, restart; the tree info at 0x928588): under a synced parent (+0x34 bit 2) the
// parent's times are reset (unless it plays on without restart) and synced down to the node and up its chain; else a
// leaf's anim times (+0, +4, +8, +0xa of the 0x965d00 entry) are reset unless it plays on without restart. eax as
// the game's calls leave it
uint32_t AnimTree_ResetTime(uint32_t index, uint32_t restart) {
    const uint32_t info = title_global<uint32_t>(0x00928588);
    const uint32_t tree = at<uint32_t>(info, 8);
    uint32_t sync = index;
    while (sync != 0) {
        const uint32_t e = uint32_t(at<uint16_t>(info + sync * 2, 0x18)) * 0x30 + 0x00965CF0;
        const uint32_t node = TreeNode(tree, sync);
        if (at<uint16_t>(node, 0x20) != 0 && (at<uint8_t>(node, 0x34) & 4) != 0) {
            bool reset = true;
            if (restart == 0) {
                uint32_t eax = AnimTree_ParentsActive(info, sync, node);
                if ((eax & 0xFF) != 0) {
                    eax = AnimTree_HasActiveLeaf_r(info, sync, eax);
                    if ((eax & 0xFF) != 0) reset = false;
                }
            }
            if (reset) {
                at<uint32_t>(e, 0x10) = 0;
                at<uint16_t>(e, 0x18) = 0;
                at<uint32_t>(e, 0x14) = 0;
                at<uint16_t>(e, 0x1A) = 0;
                for (int i = 0; i < 4; i++) t_ctx->xmm[0].u[i] = 0;
            }
            uint32_t eax;
            {
                GuestArray<uint32_t, 2> args({index, e});
                eax = AnimTree_SyncChildTimes_r(index, e);
            }
            for (uint32_t n = index; n != sync; n = TreeParent(at<uint32_t>(info, 8), n)) {
                const uint32_t anim = uint32_t(at<uint16_t>(info + n * 2, 0x18)) * 0x30 + 0x00965CF0;
                at<uint32_t>(anim, 0x10) = at<uint32_t>(e, 0x10);
                at<uint16_t>(anim, 0x18) = at<uint16_t>(e, 0x18);
                at<uint32_t>(anim, 0x14) = at<uint32_t>(e, 0x14);
                at<uint16_t>(anim, 0x1A) = at<uint16_t>(e, 0x1A);
                AnimTree_UpdateNoteIndex(n);
                eax = at<uint32_t>(at<uint32_t>(info, 8), 8);
            }
            return eax;
        }
        sync = TreeParent(tree, sync);
    }
    uint32_t eax = at<uint32_t>(at<uint32_t>(info, 8), 8);
    if (at<uint16_t>(TreeNode(at<uint32_t>(info, 8), index), 0x20) != 0) return eax;
    if (restart == 0) {
        eax = AnimTree_ParentsActive(info, index, eax);
        if ((eax & 0xFF) != 0) {
            eax = AnimTree_HasActiveLeaf_r(info, index, eax);
            if ((eax & 0xFF) != 0) return eax;
        }
    }
    for (int i = 0; i < 4; i++) t_ctx->xmm[0].u[i] = 0;
    const uint32_t s = uint32_t(at<uint16_t>(info + index * 2, 0x18)) * 0x30 + 0x00965D00;
    at<uint32_t>(s, 0) = 0;
    at<uint16_t>(s, 8) = 0;
    at<uint32_t>(s, 4) = 0;
    at<uint16_t>(s, 0x0A) = 0;
    return s;
}

// AnimTree_SetKnobAll (node in eax, tree info in esi (to 0x928588); cdecl: stop node, goal (0 below 0x83eb4c),
// blend time, rate, the anim's +4, -, restart): the node's siblings cleared and its goal set as AnimTree_SetKnob,
// then each parent up to the stop node the same toward weight 1 (allocated by 0x2c3ed0 when missing; the goal
// argument keeps the time). eax SetGoalWeightInternal's at the stop node, else 1
uint32_t AnimTree_SetKnobAll(uint32_t index, uint32_t info, uint32_t args) {
    auto& x = t_ctx->xmm;
    SetScalar(2, at<float>(args, 4));
    title_global<uint32_t>(0x00928588) = info;
    if (g(0x0083EB4C) > x[2].f[0]) {
        for (int i = 0; i < 4; i++) x[2].u[i] = 0;
        at<uint32_t>(args, 4) = 0;
    }
    SetScalar(0, g(0x0083EB4C));
    const uint32_t time = at<uint32_t>(args, 8);
    CallRegs(0x002C3BD0, {{&X86Context::edi, index}, {&X86Context::esi, info}}, {info, index, time});
    const uint32_t r = CallRegs(0x002C9940, {{&X86Context::edi, index}, {&X86Context::ebx, at<uint32_t>(args, 0x10)}},
                                {at<uint32_t>(args, 4), time, at<uint32_t>(args, 0x0C), 0});
    CallRegs(0x002CF220, {{&X86Context::eax, index}, {&X86Context::edi, index}}, {time});
    CallReg(&X86Context::edi, index, 0x002BE5A0, {index, at<uint32_t>(args, 0x18)});
    AnimTree_UpdateNoteIndex(index);
    if (index == 0) return 1;
    uint32_t info2 = title_global<uint32_t>(0x00928588);
    uint32_t p = index;
    do {
        p = TreeParent(at<uint32_t>(info, 8), p);
        if (p == at<uint32_t>(args, 0)) return r;
        SetScalar(5, g(0x0083EB20));
        x[2] = x[5];
        CallRegs(0x002C3BD0, {{&X86Context::edi, p}, {&X86Context::ebx, info2}}, {info, p, time});
        const uint16_t a = at<uint16_t>(info2 + p * 2, 0x18);
        SetScalar(0, at<float>(args, 8));
        at<uint32_t>(args, 4) = x[0].u[0];
        uint32_t anim;
        if (a == 0) {
            anim = CallRegs(0x002C3ED0, {{&X86Context::eax, p}, {&X86Context::edi, p}}, {info2});
            info2 = title_global<uint32_t>(0x00928588);
            SetScalar(5, g(0x0083EB20));
        } else {
            anim = uint32_t(a) * 0x30 + 0x00965CF0;
        }
        for (int i = 0; i < 4; i++) x[2].u[i] = 0;
        if (p == 0) at<uint32_t>(args, 4) = x[2].u[0];
        SetScalar(1, g(0x0083EB4C));
        x[0] = x[5];
        x[0].f[0] = x[0].f[0] - at<float>(anim, 0x24);
        SetScalar(0, std::bit_cast<float>(x[0].u[0] & 0x7FFFFFFFu));
        x[0].f[0] = x[0].f[0] * at<float>(args, 4);
        at<uint32_t>(anim, 0x20) = x[5].u[0];
        at<uint32_t>(anim, 0x1C) = x[0].u[0];
        if (x[1].f[0] > x[0].f[0]) {
            at<uint32_t>(anim, 0x1C) = x[2].u[0];
            at<uint32_t>(anim, 0x24) = x[5].u[0];
        } else {
            SetScalar(0, at<float>(anim, 0x24));
            if (x[0].f[0] == x[2].f[0]) at<uint32_t>(anim, 0x24) = x[1].u[0];
        }
        at<uint32_t>(anim, 0x28) = x[5].u[0];
        at<uint16_t>(anim, 2) = 0xFFFF;
        at<uint16_t>(anim, 0) = 0;
        CallRegs(0x002BE5A0, {{&X86Context::edi, p}, {&X86Context::ebx, info2}}, {p, at<uint32_t>(args, 0x18)});
        AnimTree_UpdateNoteIndex(p);
    } while (p != 0);
    return 1;
}

// AnimTree_FreeNotetracks (tree index in eax): every node of the tree (index out of range taken as 0) loses its anim
// data (+0x24), child count (+0x20), notetracks (+0x28, a counted array of 12-byte names) and level stamp (+0x2c).
// eax the node count
uint32_t AnimTree_FreeNotetracks(uint32_t index) {
    const uint32_t trees = at<uint32_t>(title_global<uint32_t>(kTrees), 4);
    if (index >= at<uint32_t>(trees, 0)) index = 0;
    const uint32_t entry = at<uint32_t>(trees, 4) + index * 12;
    for (uint32_t j = 0; j < at<uint32_t>(entry, 4); j++) {
        const uint32_t node = (j < at<uint32_t>(entry, 4) ? j : 0) * 0x38 + at<uint32_t>(entry, 8);
        const uint32_t notes = at<uint32_t>(node, 0x28);
        at<uint32_t>(node, 0x24) = 0;
        at<uint16_t>(node, 0x20) = 0;
        if (notes != 0) {
            const uint32_t n = at<uint32_t>(notes - 4, 0);
            uint32_t e = notes + n * 12;
            if (int32_t(n - 1) >= 0) {
                for (uint32_t k = n; k != 0; k--) {
                    e -= 12;
                    CallReg(&X86Context::ecx, e, 0x0011D640, {});
                }
            }
            Call(0x000428D0, {notes - 4});
            at<uint32_t>(node, 0x28) = 0;
        }
        at<uint32_t>(node, 0x2C) = 0;
    }
    return at<uint32_t>(entry, 4);
}

// AnimTree_BlendWeights_r (cdecl: node; the tree info at 0x928588, the step at 0x92f550): the anim's time and loop
// count kept as the previous (+4, +0xa of the 0x965d00 entry), its weight (+0x14) moved toward its goal (+0x10) over
// the blend time left (+0xc; reached when the step covers it, a weight below 0x83efdc snapped to goal * 0x83eb4c),
// then the children's; an anim and subtree with no weight and no goal freed. eax as the game's lahf and calls leave it
uint32_t AnimTree_BlendWeights_r(uint32_t index, uint32_t eax) {
    auto& x = t_ctx->xmm;
    const uint32_t info = title_global<uint32_t>(0x00928588);
    const uint16_t a = at<uint16_t>(info + index * 2, 0x18);
    if (a == 0) return eax;
    SetScalar(1, g(0x0092F550));
    SetScalar(2, g(0x0083EB4C));
    for (int i = 0; i < 4; i++) x[3].u[i] = 0;
    const uint32_t e = uint32_t(a) * 0x30 + 0x00965D00;
    at<uint32_t>(e, 4) = at<uint32_t>(e, 0);
    x[0] = x[1];
    x[0].f[0] = x[0].f[0] + x[2].f[0];
    at<uint16_t>(e, 0x0A) = at<uint16_t>(e, 8);
    if (x[0].f[0] > at<float>(e, 0x0C)) {
        at<uint32_t>(e, 0x14) = at<uint32_t>(e, 0x10);
        at<uint32_t>(e, 0x0C) = x[3].u[0];
    } else {
        SetScalar(0, at<float>(e, 0x10));
        x[0].f[0] = x[0].f[0] - at<float>(e, 0x14);
        x[0].f[0] = x[0].f[0] / at<float>(e, 0x0C);
        SetScalar(4, g(0x0083EFDC));
        x[0].f[0] = x[0].f[0] * x[1].f[0];
        x[0].f[0] = x[0].f[0] + at<float>(e, 0x14);
        at<uint32_t>(e, 0x14) = x[0].u[0];
        if (x[4].f[0] > x[0].f[0]) {
            SetScalar(0, at<float>(e, 0x10));
            x[0].f[0] = x[0].f[0] * x[2].f[0];
            at<uint32_t>(e, 0x14) = x[0].u[0];
        }
        SetScalar(0, at<float>(e, 0x0C));
        x[0].f[0] = x[0].f[0] - x[1].f[0];
        at<uint32_t>(e, 0x0C) = x[0].u[0];
    }
    const uint32_t node = TreeNode(at<uint32_t>(info, 8), index);
    eax = node;
    SetScalar(0, at<float>(e, 0x14));
    const uint32_t n = at<uint16_t>(node, 0x20);
    eax = LahfCompare(eax, x[0].f[0], x[3].f[0]);
    bool idle = x[0].f[0] == x[3].f[0];
    if (idle) {
        SetScalar(0, at<float>(e, 0x10));
        eax = LahfCompare(eax, x[0].f[0], x[3].f[0]);
        idle = x[0].f[0] == x[3].f[0];
    }
    if (n == 0) {
        if (!idle) return eax;
        GuestArray<uint32_t, 1> arg({a});
        eax = AnimTree_FreeInfo(title_global<uint32_t>(0x00928588), arg.addr());
        at<uint16_t>(title_global<uint32_t>(0x00928588) + index * 2, 0x18) = 0;
        return eax;
    }
    if (!idle) {
        for (uint32_t j = 0; j < n; j++) {
            const uint32_t child = at<uint16_t>(node, 0x36) + j;
            eax = AnimTree_BlendWeights_r(child, child);
        }
        return eax;
    }
    bool any = false;
    for (uint32_t j = 0; j < n; j++) {
        eax = AnimTree_FreeInactive_r(at<uint16_t>(node, 0x36) + j, eax);
        if ((eax & 0xFF) != 0) any = true;
    }
    if (any) return eax;
    GuestArray<uint32_t, 1> arg({a});
    eax = AnimTree_FreeInfo(title_global<uint32_t>(0x00928588), arg.addr());
    at<uint16_t>(title_global<uint32_t>(0x00928588) + index * 2, 0x18) = 0;
    return eax;
}

// AnimData_Purge (cdecl: anim data): every node of the anim-tree table ([[0x95f524]+4]: count, 12-byte entries from
// entry 1, each a tree: +4 count, +8 nodes) that uses the data loses it. The live trees on that entry (list 0x8dda40,
// the last entry, whose next is 0, left out) free the node's anim; the node drops its data, child count, notetracks
// and level stamp. The game returns the last entry's node count
uint32_t AnimData_Purge(uint32_t data) {
    const uint32_t table = at<uint32_t>(title_global<uint32_t>(0x0095F524), 4);
    uint32_t eax = title_global<uint32_t>(0x0095F524);
    for (uint32_t e = 1; e < at<uint32_t>(table, 0); e++) {
        const uint32_t entry = at<uint32_t>(table, 4) + (e < at<uint32_t>(table, 0) ? e : 0) * 12;
        eax = at<uint32_t>(entry, 4);
        if (eax == 0) continue;
        for (uint32_t i = 0; i < at<uint32_t>(entry, 4); eax = at<uint32_t>(entry, 4)) {
            const uint32_t k = i < at<uint32_t>(entry, 4) ? i : 0;
            if (at<uint32_t>(at<uint32_t>(entry, 8) + k * 0x38, 0x24) == data) {
                uint32_t tree = title_global<uint32_t>(0x008DDA40);
                uint32_t next = tree != 0 ? at<uint32_t>(tree, 0) : 0;
                if (tree != 0x008DDA44 && next != 0) {
                    for (;;) {
                        if (at<uint32_t>(tree, 8) == entry) {
                            const uint16_t id = at<uint16_t>(tree + i * 2, 0x18);
                            if (id != 0) {
                                GuestArray<uint32_t, 1> arg({id});
                                AnimTree_FreeInfo(tree, arg.addr());
                                at<uint16_t>(tree + i * 2, 0x18) = 0;
                            }
                        }
                        tree = next;
                        next = at<uint32_t>(next, 0);
                        if (next == 0) break;
                    }
                }
                const uint32_t node = at<uint32_t>(entry, 8) + (i < at<uint32_t>(entry, 4) ? i : 0) * 0x38;
                const uint32_t notes = at<uint32_t>(node, 0x28);
                at<uint32_t>(node, 0x24) = 0;
                at<uint16_t>(node, 0x20) = 0;
                if (notes != 0) {
                    const uint32_t n = at<uint32_t>(notes - 4, 0);
                    uint32_t p = notes + n * 12;
                    if (int32_t(n - 1) >= 0) {
                        for (uint32_t c = n; c != 0; c--) {
                            p -= 12;
                            CallReg(&X86Context::ecx, p, 0x0011D640, {});
                        }
                    }
                    Call(0x000428D0, {notes - 4});
                    at<uint32_t>(node, 0x28) = 0;
                }
                at<uint32_t>(node, 0x2C) = 0;
            }
            i++;
        }
    }
    return eax;
}

// AnimTree_Create (cdecl: owner, anims): a tree info (0x18 bytes and a word per node of the anims' tree, cleared) from
// the owner's memory context (+0x220; without an owner, or -1 there, the client's +0x34; -1 for none) or the heap,
// 16-aligned: +8 the anims, +0x10 the context, +0xc the owner's +0x224. Every node's data loaded; linked at the end
// of the live list (0x8dda44 ends it, 0x8dda48 its last, count 0x8dda3c)
uint32_t AnimTree_Create(uint32_t owner, uint32_t anims) {
    const uint32_t size = at<uint32_t>(anims, 4) * 2 + 0x18;
    uint32_t eax = owner;
    uint32_t id = 0xFFFFFFFF;
    if (owner != 0) id = eax = at<uint32_t>(owner, 0x220);
    if (id == 0xFFFFFFFF) id = at<uint32_t>(title_global<uint32_t>(0x0095F638), 0x34);
    uint32_t info = 0;
    if (id != 0xFFFFFFFF) {
        const bool known = int32_t(id) >= 0 && int32_t(id) < 0x63;
        const uint32_t context = known ? at<uint32_t>(title_global<uint32_t>(0x0095F638) + id * 4, 0x38) : 0;
        info = CallRegs(0x0028C0F0, {{&X86Context::eax, eax}, {&X86Context::ecx, context}}, {0x10, size});
    }
    if (info == 0) info = Call(0x00042C50, {0x10, size});
    Call(0x002971A0, {info, 0, size});
    at<uint32_t>(info, 8) = anims;
    at<uint32_t>(info, 0x10) = id;
    at<uint32_t>(info, 0xC) = owner != 0 ? at<uint32_t>(owner, 0x224) : 0;
    for (uint32_t i = 0; i < at<uint32_t>(anims, 4); i++)
        AnimData_EnsureLoaded(at<uint32_t>(anims, 8) + (i < at<uint32_t>(anims, 4) ? i : 0) * 0x38);
    at<uint32_t>(info, 0) = 0x008DDA44;
    at<uint32_t>(info, 4) = title_global<uint32_t>(0x008DDA48);
    at<uint32_t>(title_global<uint32_t>(0x008DDA48), 0) = info;
    title_global<uint32_t>(0x008DDA3C) = title_global<uint32_t>(0x008DDA3C) + 1;
    title_global<uint32_t>(0x008DDA48) = info;
    return info;
}

// a note name's hash as the game takes it inline: rotate left 5, xor the character (sign-extended, A-Z lowered);
// 0 for no name
uint32_t NoteHash(uint32_t name) {
    uint32_t h = 0;
    if (name == 0) return h;
    for (uint32_t i = 0; at<uint8_t>(name, i) != 0; i++) {
        int8_t c = at<int8_t>(name, i);
        if (c >= 0x41 && c <= 0x5A) c = int8_t(c + 0x20);
        h = ((h << 5) | (h >> 27)) ^ uint32_t(int32_t(c));
    }
    return h;
}

// XAnim_BuildNotetracks (cdecl: node): the node's notetracks (+0x28) from its data's (+0x24) "COD_Note" channel on
// "fakeroot", else on "tag_origin" (0x22be0 over the data's +0x30, then 0x22d10): +4 notes, +8 names, then {name
// index, frame} pairs and the names. A counted array of 12-byte records {script string, hash, frame / the data's
// frames (+0x44)}, then "end" at 1 and a terminator (0x83ee54); without notes only those two. eax as the game leaves
// it (the hash of "end")
uint32_t XAnim_BuildNotetracks(uint32_t node) {
    auto& ctx = *t_ctx;
    uint32_t data = 0;
    if (at<uint32_t>(node, 0x24) != 0) {
        // the game's locals: the channel cursor at +0x10 (its first word cleared), two names at +0x20 and +0x40
        GuestArray<uint32_t, 24> frame({});
        const uint32_t cursor = frame.addr() + 0x10, a = frame.addr() + 0x20, b = frame.addr() + 0x40;
        at<uint32_t>(cursor, 0) = 0;
        CallReg(&X86Context::ecx, a, 0x00011060, {0x00832B1C});
        CallReg(&X86Context::ecx, b, 0x00011060, {0x00832B10});
        CallRegs(0x00022BE0,
                 {{&X86Context::edi, at<uint32_t>(at<uint32_t>(node, 0x24), 0x30)}, {&X86Context::ebx, node}},
                 {cursor, b, a});
        if (at<uint32_t>(cursor, 0) == 0) {
            CallReg(&X86Context::ecx, b, 0x00011060, {0x00832B1C});
            CallReg(&X86Context::ecx, a, 0x00011060, {0x00832B04});
            CallRegs(0x00022BE0,
                     {{&X86Context::edi, at<uint32_t>(at<uint32_t>(node, 0x24), 0x30)}, {&X86Context::ebx, node}},
                     {cursor, a, b});
        }
        if (at<uint32_t>(cursor, 0) != 0)
            data = CallReg(&X86Context::ebx, at<uint32_t>(node, 0x24), 0x00022D10, {cursor});
    }
    uint32_t rec = 0;
    if (data != 0) {
        const int32_t strings = at<int32_t>(data, 8);
        std::vector<uint32_t> names(strings > 0 ? size_t(strings) : 0);
        uint32_t str = data + at<uint32_t>(data, 4) * 8 + 0xC;
        for (int32_t i = 0; i < strings; i++) {
            names[size_t(i)] = str;
            uint32_t len = 0;
            while (at<uint8_t>(str, len) != 0) len++;
            str += len + 1;
        }
        const uint32_t m = at<uint32_t>(data, 4) + 2;
        const uint32_t block = Call(0x00042C30, {m * 12 + 4});
        if (block != 0) {
            at<uint32_t>(block, 0) = m;
            for (uint32_t k = 0; int32_t(m - 1) >= 0 && k < m; k++)  // none for a count of 0 or less
                CallReg(&X86Context::ecx, block + 4 + k * 0xC, 0x0011D5D0, {0});
            rec = block + 4;
        }
        at<uint32_t>(node, 0x28) = rec;
        if (at<uint32_t>(data, 8) != 0) {
            for (int32_t j = 0; j < at<int32_t>(data, 4); j++) {
                const uint32_t idx = at<uint32_t>(data, 0xC + uint32_t(j) * 8);
                const uint32_t name = idx < names.size() ? names[idx] : 0;
                CallRegs(0x0011DD20, {{&X86Context::ecx, rec}, {&X86Context::esi, rec}, {&X86Context::ebp, data},
                                      {&X86Context::edi, uint32_t(j)}},
                         {name});
                at<uint32_t>(rec, 4) = NoteHash(name);
                const float t = float(at<int32_t>(data, 0x10 + uint32_t(j) * 8));
                const float frames = float(at<int32_t>(at<uint32_t>(node, 0x24), 0x44));
                ctx.xmm[1].f[0] = frames;
                at<float>(rec, 8) = t / frames;
                rec += 0xC;
            }
        }
    } else {
        const uint32_t block = Call(0x00042C30, {0x1C});
        if (block != 0) {
            at<uint32_t>(block, 0) = 2;
            rec = block + 4;
            CallReg(&X86Context::esi, rec, 0x00011240, {rec, 0x0C, 2, 0x0001DC00});
        }
        at<uint32_t>(node, 0x28) = rec;
    }
    CallRegs(0x0011DD20, {{&X86Context::ecx, rec}, {&X86Context::esi, rec}}, {0x00832B28});
    uint32_t eax = NoteHash(0x00832B28);
    at<uint32_t>(rec, 4) = eax;
    at<float>(rec, 8) = g(0x0083EB20);
    const uint32_t ref = at<uint32_t>(rec, 0xC);
    rec += 0xC;
    if (ref != 0) {
        eax = CallRegs(0x0011D5B0, {{&X86Context::ecx, ref}, {&X86Context::esi, rec}}, {});
        at<uint32_t>(rec, 0) = 0;
    }
    at<uint32_t>(rec, 4) = 0;
    at<float>(rec, 8) = g(0x0083EE54);
    ctx.xmm[0].u[0] = title_global<uint32_t>(0x0083EE54);
    ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    return eax;
}

// AnimTree_AdvanceTime_r (cdecl: index, dt, notify; the tree info at 0x928588): node `index`'s anim (+0x18, the
// 0x965cf0 entry; none, or weight +0x24 at 0, does nothing) steps by rate (+0x28) times dt. A leaf (its data loaded
// by 0x2bfb90) steps over its data's length (+0x38) from its time (+0x14), wrapping by whole loops (+0x1a) when the
// data loops (+0x34 & 1), else stopping at 1 (or doing nothing at 0); past its next note (+0x10 at loop +0x18) the
// notetracks run (0x2c45f0) when notifying, then the time (+0x10) and loop (+0x18) are kept. A synced node (+0x34 &
// 3) steps times its average frequency (0x2af0a0), notes through 0x2c9b80, the sync through 0x2aefe0. Others step
// their children with the scaled dt (kept in dt's slot). Notify is cleared (its slot) when weight +0x20 is 0; the
// leaf keeps its new time in index's slot. eax as the game leaves it
uint32_t AnimTree_AdvanceTime_r(uint32_t index, uint32_t dt, uint32_t slot) {
    auto& c = *t_ctx;
    auto& x = c.xmm;
    const uint32_t info = title_global<uint32_t>(0x00928588);
    const uint16_t id = at<uint16_t>(info + index * 2, 0x18);
    uint32_t eax = (c.eax & 0xFFFF0000u) | id;
    if (id == 0) return eax;
    for (int i = 0; i < 4; i++) x[2].u[i] = 0;
    const uint32_t e = 0x00965CF0 + uint32_t(id) * 0x30;
    eax = id;
    SetScalar(0, at<float>(e, 0x24));
    eax = LahfCompare(eax, x[0].f[0], x[2].f[0]);
    if (x[0].f[0] == x[2].f[0]) return eax;
    SetScalar(0, at<float>(e, 0x20));
    eax = LahfCompare(eax, x[0].f[0], x[2].f[0]);
    if (x[0].f[0] == x[2].f[0]) at<uint8_t>(slot, 8) = 0;
    const uint32_t tree = at<uint32_t>(info, 8);
    const uint32_t node = at<uint32_t>(tree, 8) + (index < at<uint32_t>(tree, 4) ? index : 0) * 0x38;
    const uint32_t count = at<uint16_t>(node, 0x20);
    if (count == 0) {
        eax = at<uint32_t>(node, 0x24);
        if (eax == 0) {
            eax = CallRegs(0x002BFB90, {{&X86Context::edi, node}, {&X86Context::esi, e}, {&X86Context::ebx, index}},
                           {});
            for (int i = 0; i < 4; i++) x[2].u[i] = 0;
        }
        const uint32_t data = at<uint32_t>(node, 0x24);
        SetScalar(1, g(0x0083EB20));
        if (data != 0) {
            SetScalar(0, at<float>(data, 0x38));
            eax = LahfCompare(eax, x[0].f[0], x[2].f[0]);
            if (x[0].f[0] == x[2].f[0]) {
                x[3] = x[2];
            } else {
                x[3] = x[1];
                x[3].f[0] = x[3].f[0] / x[0].f[0];
            }
        } else {
            x[3] = x[1];
        }
        SetScalar(0, at<float>(e, 0x28));
        uint32_t loops = at<uint16_t>(e, 0x1A);
        x[0].f[0] = x[0].f[0] * x[3].f[0];
        x[0].f[0] = x[0].f[0] * std::bit_cast<float>(dt);
        x[0].f[0] = x[0].f[0] + at<float>(e, 0x14);
        at<float>(slot, 0) = x[0].f[0];
        const float one = x[1].f[0];
        if (data != 0 && (at<uint8_t>(data, 0x34) & 1) != 0) {
            while (x[2].f[0] > x[0].f[0]) {
                x[0].f[0] = x[0].f[0] + one;
                loops--;
                at<float>(slot, 0) = x[0].f[0];
            }
            if (!(x[0].f[0] < one || std::isnan(x[0].f[0]))) {
                do {
                    x[0].f[0] = x[0].f[0] - one;
                    loops++;
                    at<float>(slot, 0) = x[0].f[0];
                } while (!(x[0].f[0] < one || std::isnan(x[0].f[0])));
                SetScalar(0, at<float>(slot, 0));
            }
        } else if (!(x[0].f[0] < one || std::isnan(x[0].f[0]))) {
            at<float>(slot, 0) = one;
            SetScalar(0, one);
        } else if (x[2].f[0] >= x[0].f[0]) {
            return eax;
        }
        const uint16_t loop = at<uint16_t>(e, 0x18);
        eax = (eax & 0xFFFF0000u) | loop;
        SetScalar(2, at<float>(e, 0x10));
        x[1].f[0] = float(int32_t(int16_t(loops)) - int32_t(int16_t(loop)));
        x[2].f[0] = x[2].f[0] - x[0].f[0];
        if (x[2].f[0] > x[1].f[0]) return eax;
        if (at<uint8_t>(slot, 8) != 0) {
            title_global<float>(0x00927F58) = x[0].f[0];
            SetScalar(0, at<float>(e, 0x10));
            title_global<float>(0x0093E754) = x[0].f[0];
            title_global<uint16_t>(0x00935114) = loop;
            eax = CallRegs(0x002C45F0, {{&X86Context::eax, eax}, {&X86Context::esi, e}, {&X86Context::edi, node},
                                        {&X86Context::ebx, index}, {&X86Context::ebp, loops}},
                           {e, node});
            SetScalar(0, at<float>(slot, 0));
        }
        at<uint16_t>(e, 0x18) = uint16_t(loops);
        at<float>(e, 0x10) = x[0].f[0];
        return eax;
    }
    if ((at<uint8_t>(node, 0x34) & 3) != 0) {
        eax = CallRegs(0x002AF0A0, {{&X86Context::eax, node}, {&X86Context::esi, e}, {&X86Context::edi, node},
                                    {&X86Context::ebx, index}, {&X86Context::ebp, count}},
                       {index});
        x[0].f[0] = x[0].f[0] * at<float>(e, 0x28);
        x[0].f[0] = x[0].f[0] * at<float>(slot, 4);
        const uint8_t flags = at<uint8_t>(node, 0x34);
        eax = (eax & ~0xFFu) | flags;
        SetScalar(1, at<float>(e, 0x14));
        uint32_t loops = at<uint16_t>(e, 0x1A);
        x[1].f[0] = x[1].f[0] + x[0].f[0];
        SetScalar(0, g(0x0083EB20));
        const float one = x[0].f[0];
        if ((flags & 2) != 0) {
            if (!(x[1].f[0] < one || std::isnan(x[1].f[0]))) x[1] = x[0];
            else if (x[2].f[0] >= x[1].f[0]) return eax;
        } else {
            while (x[2].f[0] > x[1].f[0]) {
                x[1].f[0] = x[1].f[0] + one;
                loops--;
            }
            while (!(x[1].f[0] < one || std::isnan(x[1].f[0]))) {
                x[1].f[0] = x[1].f[0] - one;
                loops++;
            }
        }
        const uint16_t loop = at<uint16_t>(e, 0x18);
        eax = (eax & 0xFFFF0000u) | loop;
        SetScalar(2, at<float>(e, 0x10));
        x[0].f[0] = float(int32_t(int16_t(loops)) - int32_t(int16_t(loop)));
        x[2].f[0] = x[2].f[0] - x[1].f[0];
        if (x[2].f[0] > x[0].f[0]) return eax;
        title_global<float>(0x00927F58) = x[1].f[0];
        if (at<uint8_t>(slot, 8) != 0) {
            SetScalar(0, at<float>(e, 0x10));
            title_global<float>(0x0093E754) = x[0].f[0];
            title_global<uint16_t>(0x00935114) = loop;
            CallRegs(0x002C9B80, {{&X86Context::eax, eax}, {&X86Context::esi, e}, {&X86Context::edi, node},
                                  {&X86Context::ebx, index}, {&X86Context::ebp, loops}},
                     {e, node});
        }
        title_global<uint16_t>(0x0093EF64) = uint16_t(loops);
        return CallRegs(0x002AEFE0, {{&X86Context::esi, e}, {&X86Context::edi, node}, {&X86Context::ebx, index},
                                     {&X86Context::ebp, loops}},
                        {index});
    }
    SetScalar(0, at<float>(e, 0x28));
    x[0].f[0] = x[0].f[0] * at<float>(slot, 4);
    at<float>(slot, 4) = x[0].f[0];
    for (uint32_t i = 0; int32_t(i) < int32_t(count); i++) {
        const uint32_t child = at<uint16_t>(node, 0x36) + i;
        const uint32_t notify = at<uint32_t>(slot, 8);
        eax = CallRegs(0x002CF580, {{&X86Context::eax, notify}, {&X86Context::ecx, child}, {&X86Context::esi, i},
                                    {&X86Context::edi, node}, {&X86Context::ebx, at<uint32_t>(slot, 4)},
                                    {&X86Context::ebp, count}},
                       {child, at<uint32_t>(slot, 4), notify});
    }
    return eax;
}
namespace {
// a root motion in the game's aligned frame (esp at the call's return address; the calls made below more pushed
// words): a rotation (x, y, z, w) and a translation, from none (0, 0, 0, 1 and 0, 0, 0), filled by the reader
// given; the rotation made a matrix (0x0001c890) whose first row's x and y go to dir, the translation to pos.
// eax and xmm0 as the game leaves them
template <typename Read>
uint32_t RootDeltaFrame(uint32_t dir, uint32_t pos, uint32_t esp, uint32_t below, Read read) {
    const uint32_t frame = ((esp - 4) & ~15u) - 0x60;
    GameEsp game(frame - below);
    at<uint32_t>(frame, 0x0C) = title_global<uint32_t>(0x0083EB20);
    at<float>(frame, 0x08) = 0.0f;
    at<float>(frame, 0x04) = 0.0f;
    at<float>(frame, 0x00) = 0.0f;
    at<float>(frame, 0x10) = 0.0f;
    at<float>(frame, 0x14) = 0.0f;
    at<float>(frame, 0x18) = 0.0f;
    read(frame);
    const uint32_t eax = CallReg(&X86Context::ecx, frame + 0x20, 0x0001C890, {frame});
    at<uint32_t>(dir, 0) = at<uint32_t>(frame, 0x20);
    at<uint32_t>(dir, 4) = at<uint32_t>(frame, 0x24);
    for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(pos, i) = at<uint32_t>(frame, 0x10 + i);
    SetScalar(0, at<float>(frame, 0x18));
    return eax;
}

// the node of an anim of a tree entry (node count +4, nodes +8, 0x38 bytes each; an index out of range taken as 0)
uint32_t AnimEntryNode(uint32_t entry, uint32_t index) {
    if (index >= at<uint32_t>(entry, 4)) index = 0;
    return index * 0x38 + at<uint32_t>(entry, 8);
}
}  // namespace

// AnimTree_GetRootDelta: the root motion of the anim (eax) of the tree entry (ecx) from its start to time (a stack
// argument; 0x002e4570), its direction to dir (edi) and its translation to pos (esi)
uint32_t AnimTree_GetRootDelta(uint32_t entry, uint32_t index, uint32_t time, uint32_t dir, uint32_t pos, uint32_t esp) {
    const uint32_t node = AnimEntryNode(entry, index);
    return RootDeltaFrame(dir, pos, esp, 0, [node, time](uint32_t frame) {
        if (at<uint16_t>(node, 0x20) == 0) CallEax(0x002E4570, node, {frame, time});
    });
}

// AnimTree_GetRootDeltaBetween: the same between two times (stack arguments; 0x002e4650)
uint32_t AnimTree_GetRootDeltaBetween(uint32_t entry, uint32_t index, uint32_t from, uint32_t to, uint32_t dir, uint32_t pos,
                                      uint32_t esp) {
    const uint32_t node = AnimEntryNode(entry, index);
    return RootDeltaFrame(dir, pos, esp, 0, [node, from, to](uint32_t frame) {
        if (at<uint16_t>(node, 0x20) == 0) CallEax(0x002E4650, node, {frame, from, to});
    });
}
}  // namespace

// AnimTree_CheckLeafNotes: xmm0 1 (the notes checks it reads are gone from this build)
// the tree entry in ecx, the anim in eax, dir in edi, pos in esi, the time on the stack
DECOMP_FUNC(002E6650) {
    ctx.eax = decomp::AnimTree_GetRootDelta(ctx.ecx, ctx.eax, decomp::Arg(ctx, 0), ctx.edi, ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the same, the two times on the stack
DECOMP_FUNC(002E6710) {
    ctx.eax = decomp::AnimTree_GetRootDeltaBetween(ctx.ecx, ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.edi, ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AF080) {
    if (decomp::title_global<uint32_t>(0x0095F51C) != 0) {
        ctx.ecx = decomp::at<uint32_t>(ctx.eax, 4);
        if (ctx.ecx != 0) ctx.ecx = decomp::Arg(ctx, 0);
    } else {
        ctx.ecx = 0;
    }
    decomp::SetScalar(0, decomp::g(0x0083EB20));
    decomp::ReturnCdecl(ctx);
}

// the index in eax, the tree in ecx
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// AnimTree_IsLeafOrSynced (index in eax, tree in ecx; an index out of range taken as 0): 1 when the node has no
// children (+0x20) or is synced (+0x34 bits 0-1). edx the nodes
static void AnimTree_IsLeafOrSynced(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {  // 002AECD3 jb 0x002AECD7
        c.eax = 0u;  // 002AECD5 xor eax, eax
    }
    c.edx = R32(c.ecx + 0x8u);  // 002AECD7 mov edx, [ecx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002AECDA imul eax, eax, 0x38
    c.eax = c.eax + c.edx;  // 002AECDD add eax, edx
    if (uint32_t(R16(c.eax + 0x20u)) == 0x0u) goto loc_002AECEF;  // 002AECE4 jz 0x002AECEF
    if ((uint32_t(R8(c.eax + 0x34u)) & 0x3u) != 0) goto loc_002AECEF;  // 002AECEA jnz 0x002AECEF
    c.eax = 0u;  // 002AECEC xor eax, eax
    return Ret(c);  // 002AECEE ret
loc_002AECEF:
    c.eax = 0x1u;  // 002AECEF mov eax, 0x01
    return Ret(c);  // 002AECF4 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AECD0) { decomp::exact::AnimTree_IsLeafOrSynced(ctx); }

// the node in ecx, the tree info in esi
namespace decomp::exact {
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
[[maybe_unused]] static inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
[[maybe_unused]] static inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
static void AnimTree_ParentsActive(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.ecx;
    Push(c, c.edi);  // 002AEEF2 push edi
    if (ua == 0) goto loc_002AEF34;  // 002AEEF3 jz 0x002AEF34
    c.edx = R32(c.esi + 0x8u);  // 002AEEF5 mov edx, [esi+0x08]
    c.edi = R32(c.edx + 0x4u);  // 002AEEF8 mov edi, [edx+0x04]
    c.xmm[0] = X86Xmm{};  // 002AEEFB xorps xmm0, xmm0
    c.edx = c.edx + 0x4u;  // 002AEEFE add edx, 0x04
loc_002AEF01:
    ua = c.ecx; ub = c.edi;
    c.eax = c.ecx;  // 002AEF03 mov eax, ecx
    if (ua >= ub) {  // 002AEF05 jb 0x002AEF09
        c.eax = 0u;  // 002AEF07 xor eax, eax
    }
    c.ecx = R32(c.edx + 0x4u);  // 002AEF09 mov ecx, [edx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002AEF0C imul eax, eax, 0x38
    c.ecx = uint32_t(R16(c.eax + c.ecx * 1 + 0x22u));  // 002AEF0F movzx ecx, word ptr [eax+ecx*1+0x22]
    c.eax = uint32_t(R16(c.esi + c.ecx * 2 + 0x18u));  // 002AEF14 movzx eax, word ptr [esi+ecx*2+0x18]
    c.eax = c.eax + c.eax * 2;  // 002AEF19 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002AEF1C shl eax, 0x04
    LoadSS(c, 1, R32(c.eax + 0x965D14u));  // 002AEF1F movss xmm1, dword ptr [eax+0x965D14]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002AEF2A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002AEF38;  // 002AEF2E jnp 0x002AEF38
    if (c.ecx != 0) goto loc_002AEF01;  // 002AEF32 jnz 0x002AEF01
loc_002AEF34:
    SetLow8(c.eax, 0x1u);  // 002AEF34 mov al, 0x01
    c.edi = Pop(c);  // 002AEF36 pop edi
    return Ret(c);  // 002AEF37 ret
loc_002AEF38:
    SetLow8(c.eax, 0u);  // 002AEF38 xor al, al
    c.edi = Pop(c);  // 002AEF3A pop edi
    return Ret(c);  // 002AEF3B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AEEF0) { decomp::exact::AnimTree_ParentsActive(ctx); }

// the data in eax, the time in xmm2
DECOMP_FUNC(002A8330) {
    ctx.eax = decomp::AnimData_FindNotetrack(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0024B700) {
    ctx.eax = decomp::XAnim_HasNotetrack(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the tree info in ecx
DECOMP_FUNC(00249AE0) {
    ctx.eax = decomp::AnimTree_HasAnimEnded(ctx.ecx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the tree info, node
DECOMP_FUNC(002AEE60) {
    ctx.eax = decomp::AnimTree_HasActiveLeaf_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AEFE0) {
    ctx.eax = decomp::AnimTree_SetTime_r(decomp::Arg(ctx, 0), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the node in edx
DECOMP_FUNC(002AEBF0) {
    ctx.eax = decomp::AnimTree_UpdateNoteIndex(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the tree info in eax, the node in ebx
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void AnimTree_ClearGoalWeight(X86Context& c) {
    Push(c, c.esi);  // 002BE720 push esi
    c.esi = c.eax;  // 002BE721 mov esi, eax
    SetLow16(c.eax, uint32_t(R16(c.esi + c.ebx * 2 + 0x18u)));  // 002BE723 mov ax, word ptr [esi+ebx*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_002BE7B1;  // 002BE72B jz 0x002BE7B1
    c.eax = (c.eax & 0xFFFF);  // 002BE731 movzx eax, ax
    Push(c, c.edi);  // 002BE734 push edi
    c.edi = c.eax + c.eax * 2;  // 002BE735 lea edi, [eax+eax*2]
    c.edi = c.edi << 4u;  // 002BE738 shl edi, 0x04
    c.ecx = c.ebx;  // 002BE73B mov ecx, ebx
    c.edi = c.edi + 0x965CF0u;  // 002BE73D add edi, 0x965CF0
    CallAt(c, 0x002AEEF0, 0x002BE748);  // 002BE743 call 0x002AEEF0
    if ((c.eax & 0xFF) != 0) {  // 002BE74A jz 0x002BE75A
        Push(c, c.ebx);  // 002BE74C push ebx
        Push(c, c.esi);  // 002BE74D push esi
        CallAt(c, 0x002AEE60, 0x002BE753);  // 002BE74E call 0x002AEE60
        c.esp = c.esp + 0x8u;  // 002BE753 add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_002BE769;  // 002BE758 jnz 0x002BE769
    }
    c.xmm[0] = X86Xmm{};  // 002BE75A xorps xmm0, xmm0
    W32(c.edi + 0x24u, c.xmm[0].u[0]);  // 002BE75D movss [edi+0x24], xmm0
    W32(c.edi + 0x20u, c.xmm[0].u[0]);  // 002BE762 movss [edi+0x20], xmm0
    goto loc_002BE797;  // 002BE767 jmp 0x002BE797
loc_002BE769:
    LoadSS(c, 1, R32(c.edi + 0x20u));  // 002BE769 movss xmm1, dword ptr [edi+0x20]
    c.xmm[0] = X86Xmm{};  // 002BE76E xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002BE774 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002BE778 jnp 0x002BE787
        W32(c.edi + 0x20u, c.xmm[0].u[0]);  // 002BE77A movss [edi+0x20], xmm0
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 002BE77F movss xmm0, dword ptr [esp+0x0C]
        goto loc_002BE797;  // 002BE785 jmp 0x002BE797
    }
    LoadSS(c, 1, R32(c.edi + 0x1Cu));  // 002BE787 movss xmm1, dword ptr [edi+0x1C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002BE78C movss xmm0, dword ptr [esp+0x0C]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002BE79C;  // 002BE795 jbe 0x002BE79C
loc_002BE797:
    W32(c.edi + 0x1Cu, c.xmm[0].u[0]);  // 002BE797 movss [edi+0x1C], xmm0
loc_002BE79C:
    c.eax = R32(c.edi + 0x4u);  // 002BE79C mov eax, [edi+0x04]
    if (c.eax != 0) {  // 002BE7A1 jz 0x002BE7AA
        W32(c.edi + 0x4u, 0x0u);  // 002BE7A3 mov dword ptr [edi+0x04], 0x00
    }
    W16(c.edi + 0x2u, uint16_t(0xFFFFu));  // 002BE7AA mov word ptr [edi+0x02], 0xFFFF
    c.edi = Pop(c);  // 002BE7B0 pop edi
loc_002BE7B1:
    c.esi = Pop(c);  // 002BE7B1 pop esi
    return Ret(c);  // 002BE7B2 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002BE720) { decomp::exact::AnimTree_ClearGoalWeight(ctx); }

DECOMP_FUNC(002C3E60) {
    ctx.eax = decomp::AnimTree_ClearGoalWeight_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 0x0C, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the node in eax
DECOMP_FUNC(002C9A90) {
    ctx.eax = decomp::AnimTree_ClearChildGoalWeights(ctx.eax, decomp::Arg(ctx, 0), ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

// the tree info in ebx
DECOMP_FUNC(002BFAD0) {
    ctx.eax = decomp::AnimTree_FreeInfo(ctx.ebx, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C3AE0) {
    ctx.eax = decomp::AnimTree_ClearNode_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the node in edi
namespace decomp::exact {
static void AnimData_EnsureLoaded(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x24u);  // 002BFB90 mov eax, [edi+0x24]
    if (c.eax != 0) goto loc_002BFC0B;  // 002BFB95 jnz 0x002BFC0B
    c.eax = R32(c.edi + 0x2Cu);  // 002BFB97 mov eax, [edi+0x2C]
    if (c.eax == R32(0x8D508Cu)) goto loc_002BFC0B;  // 002BFBA0 jz 0x002BFC0B
    c.ecx = R32(c.edi + 0x28u);  // 002BFBA2 mov ecx, [edi+0x28]
    if (c.ecx == 0) goto loc_002BFBE0;  // 002BFBA7 jz 0x002BFBE0
    c.eax = R32(c.ecx - 0x4u);  // 002BFBA9 mov eax, [ecx-0x04]
    Push(c, c.ebp);  // 002BFBAC push ebp
    c.ebp = c.ecx - 0x4u;  // 002BFBAD lea ebp, [ecx-0x04]
    c.edx = c.eax + c.eax * 2;  // 002BFBB0 lea edx, [eax+eax*2]
    c.eax = c.eax - 1u;  // 002BFBB3 dec eax
    ua = c.eax;
    Push(c, c.esi);  // 002BFBB4 push esi
    c.esi = c.ecx + c.edx * 4;  // 002BFBB5 lea esi, [ecx+edx*4]
    if (int32_t(ua) < 0) goto loc_002BFBCE;  // 002BFBB8 js 0x002BFBCE
    Push(c, c.ebx);  // 002BFBBA push ebx
    c.ebx = c.eax + 0x1u;  // 002BFBBB lea ebx, [eax+0x01]
    c.edi = c.edi;  // 002BFBBE mov edi, edi
loc_002BFBC0:
    c.esi = c.esi - 0xCu;  // 002BFBC0 sub esi, 0x0C
    c.ecx = c.esi;  // 002BFBC3 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002BFBCA);  // 002BFBC5 call 0x0011D640
    c.ebx = c.ebx - 1u;  // 002BFBCA dec ebx
    if (c.ebx != 0) goto loc_002BFBC0;  // 002BFBCB jnz 0x002BFBC0
    c.ebx = Pop(c);  // 002BFBCD pop ebx
loc_002BFBCE:
    Push(c, c.ebp);  // 002BFBCE push ebp
    CallAt(c, 0x000428D0, 0x002BFBD4);  // 002BFBCF call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002BFBD4 add esp, 0x04
    c.esi = Pop(c);  // 002BFBD7 pop esi
    W32(c.edi + 0x28u, 0x0u);  // 002BFBD8 mov dword ptr [edi+0x28], 0x00
    c.ebp = Pop(c);  // 002BFBDF pop ebp
loc_002BFBE0:
    c.eax = R32(0x8D508Cu);  // 002BFBE0 mov eax, [0x008D508C]
    Push(c, c.edi);  // 002BFBE5 push edi
    W32(c.edi + 0x2Cu, c.eax);  // 002BFBE6 mov [edi+0x2C], eax
    CallAt(c, 0x0008D950, 0x002BFBEE);  // 002BFBE9 call 0x0008D950
    c.esp = c.esp + 0x4u;  // 002BFBEE add esp, 0x04
    if (c.eax != 0) {  // 002BFBF3 jz 0x002BFBFF
        c.ecx = R32(c.eax);  // 002BFBF5 mov ecx, [eax]
        if (c.ecx == R32(0x903F98u)) goto loc_002BFC01;  // 002BFBFD jz 0x002BFC01
    }
    c.eax = 0u;  // 002BFBFF xor eax, eax
loc_002BFC01:
    Push(c, c.edi);  // 002BFC01 push edi
    W32(c.edi + 0x24u, c.eax);  // 002BFC02 mov [edi+0x24], eax
    CallAt(c, 0x002B7E40, 0x002BFC0A);  // 002BFC05 call 0x002B7E40
    c.ecx = Pop(c);  // 002BFC0A pop ecx
loc_002BFC0B:
    return Ret(c);  // 002BFC0B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002BFB90) { decomp::exact::AnimData_EnsureLoaded(ctx); }

DECOMP_FUNC(00250E70) {
    ctx.eax = decomp::AnimTree_EnsureAnimLoaded(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the object in edi, the blend time in xmm0
DECOMP_FUNC(002CF530) {
    ctx.eax = decomp::AnimTree_BlendWeightsForModel(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
// AnimTree_NotifyNotetrack (eax, the name in ecx, the entity in edx; cdecl: &note): queues the two notify events
static void AnimTree_NotifyNotetrack(X86Context& c) {
    Push(c, c.ebx);  // 002BFAA0 push ebx
    Push(c, c.esi);  // 002BFAA1 push esi
    c.esi = c.edx;  // 002BFAA2 mov esi, edx
    c.edx = R32(c.ecx);  // 002BFAA4 mov edx, [ecx]
    Push(c, c.eax);  // 002BFAA6 push eax
    Push(c, c.edx);  // 002BFAA7 push edx
    c.ebx = c.esi;  // 002BFAA8 mov ebx, esi
    CallAt(c, 0x00022DF0, 0x002BFAAF);  // 002BFAAA call 0x00022DF0
    Push(c, c.ecx);  // 002BFAAF push ecx
    c.ecx = R32(c.esp + 0x10u);  // 002BFAB0 mov ecx, [esp+0x10]
    c.edx = R32(c.ecx);  // 002BFAB4 mov edx, [ecx]
    c.eax = c.esp;  // 002BFAB6 mov eax, esp
    W32(c.eax, c.edx);  // 002BFAB8 mov [eax], edx
    CallAt(c, 0x002B75C0, 0x002BFABF);  // 002BFABA call 0x002B75C0
    c.esi = Pop(c);  // 002BFABF pop esi
    c.ebx = Pop(c);  // 002BFAC0 pop ebx
    return Ret(c);  // 002BFAC1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002BFAA0) { decomp::exact::AnimTree_NotifyNotetrack(ctx); }

namespace decomp::exact {
static void AnimTree_FindHeaviestLeaf_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 002AEDB0 push ecx
    c.edx = R32(0x928588u);  // 002AEDB1 mov edx, [0x00928588]
    c.edx = R32(c.edx + 0x8u);  // 002AEDB7 mov edx, [edx+0x08]
    c.eax = R32(c.esp + 0x8u);  // 002AEDBA mov eax, [esp+0x08]
    c.edx = c.edx + 0x4u;  // 002AEDBE add edx, 0x04
    Push(c, c.esi);  // 002AEDC1 push esi
    ua = c.eax; ub = R32(c.edx);
    Push(c, c.edi);  // 002AEDC4 push edi
    c.ecx = c.eax;  // 002AEDC5 mov ecx, eax
    if (ua >= ub) {  // 002AEDC7 jb 0x002AEDCB
        c.ecx = 0u;  // 002AEDC9 xor ecx, ecx
    }
    c.esi = R32(c.edx + 0x4u);  // 002AEDCB mov esi, [edx+0x04]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x38u));  // 002AEDCE imul ecx, ecx, 0x38
    c.ecx = c.ecx + c.esi;  // 002AEDD1 add ecx, esi
    c.edi = c.ecx;  // 002AEDD3 mov edi, ecx
    SetLow16(c.ecx, uint32_t(R16(c.edi + 0x20u)));  // 002AEDD5 mov cx, word ptr [edi+0x20]
    if ((c.ecx & 0xFFFF) == 0) goto loc_002AEE58;  // 002AEDDC jz 0x002AEE58
    c.xmm[0] = X86Xmm{};  // 002AEDDE xorps xmm0, xmm0
    Push(c, c.ebx);  // 002AEDE1 push ebx
    c.ebx = 0u;  // 002AEDE2 xor ebx, ebx
    c.esi = 0u;  // 002AEDE4 xor esi, esi
    ua = (c.ecx & 0xFFFF);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002AEDE9 movss [esp+0x14], xmm0
    if (int16_t(ua) == 0) goto loc_002AEE55;  // 002AEDEF jbe 0x002AEE55
    goto loc_002AEE00;  // 002AEDF1 jmp 0x002AEE00
loc_002AEE00:
    c.eax = uint32_t(R16(c.edi + 0x36u));  // 002AEE00 movzx eax, word ptr [edi+0x36]
    c.edx = R32(0x928588u);  // 002AEE04 mov edx, [0x00928588]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 002AEE0A movss xmm1, dword ptr [esp+0x14]
    c.ecx = c.eax + c.esi * 1;  // 002AEE10 lea ecx, [eax+esi*1]
    c.eax = uint32_t(R16(c.edx + c.ecx * 2 + 0x18u));  // 002AEE13 movzx eax, word ptr [edx+ecx*2+0x18]
    c.eax = c.eax + c.eax * 2;  // 002AEE18 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002AEE1B shl eax, 0x04
    LoadSS(c, 0, R32(c.eax + 0x965D10u));  // 002AEE1E movss xmm0, dword ptr [eax+0x965D10]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002AEE29 movss [esp+0x0C], xmm0
    if (fa >= fb) goto loc_002AEE4C;  // 002AEE2F jnb 0x002AEE4C
    Push(c, c.ecx);  // 002AEE31 push ecx
    CallAt(c, 0x002AEDB0, 0x002AEE37);  // 002AEE32 call 0x002AEDB0
    c.esp = c.esp + 0x4u;  // 002AEE37 add esp, 0x04
    if (c.eax == 0) goto loc_002AEE4C;  // 002AEE3C jz 0x002AEE4C
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002AEE3E movss xmm0, dword ptr [esp+0x0C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002AEE44 movss [esp+0x14], xmm0
    c.ebx = c.eax;  // 002AEE4A mov ebx, eax
loc_002AEE4C:
    c.ecx = uint32_t(R16(c.edi + 0x20u));  // 002AEE4C movzx ecx, word ptr [edi+0x20]
    c.esi = c.esi + 1u;  // 002AEE50 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_002AEE00;  // 002AEE53 jl 0x002AEE00
loc_002AEE55:
    c.eax = c.ebx;  // 002AEE55 mov eax, ebx
    c.ebx = Pop(c);  // 002AEE57 pop ebx
loc_002AEE58:
    c.edi = Pop(c);  // 002AEE58 pop edi
    c.esi = Pop(c);  // 002AEE59 pop esi
    c.ecx = Pop(c);  // 002AEE5A pop ecx
    return Ret(c);  // 002AEE5B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AEDB0) { decomp::exact::AnimTree_FindHeaviestLeaf_r(ctx); }

DECOMP_FUNC(002B7A30) {
    ctx.eax = decomp::AnimTree_SyncChildTimes_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C9B80) {
    ctx.eax = decomp::AnimTree_ProcessNotetracks_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002CED30) {
    ctx.eax = decomp::AnimTree_FlushClearLists();
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// AnimTree_SetSyncFlag_r (cdecl: tree, node, flag): the node and its children marked synced (+0x34: 1 with the
// flag, else 2). A node already marked is reported (0x2938f0, its leaf's depth and name), and from then on the
// game marks that leaf and walks its children instead. The child count is written to the node's argument slot
static void AnimTree_SetSyncFlag_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002AED00 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002AED01 mov ebp, [esp+0x08]
    c.eax = R32(c.ebp + 0x4u);  // 002AED05 mov eax, [ebp+0x04]
    Push(c, c.esi);  // 002AED08 push esi
    c.esi = R32(c.esp + 0x10u);  // 002AED09 mov esi, [esp+0x10]
    if (c.esi >= c.eax) {  // 002AED0F jb 0x002AED13
        c.esi = 0u;  // 002AED11 xor esi, esi
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002AED13 mov ecx, [ebp+0x08]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x38u));  // 002AED16 imul esi, esi, 0x38
    c.edx = uint32_t(R16(c.esi + c.ecx * 1 + 0x20u));  // 002AED19 movzx edx, word ptr [esi+ecx*1+0x20]
    c.esi = c.esi + c.ecx;  // 002AED1E add esi, ecx
    ua = c.edx;
    W32(c.esp + 0x10u, c.edx);  // 002AED22 mov [esp+0x10], edx
    if (ua == 0) goto loc_002AEDAD;  // 002AED26 jz 0x002AEDAD
    ua = uint32_t(R8(c.esi + 0x34u)); ub = 0x3u;
    Push(c, c.edi);  // 002AED30 push edi
    if ((ua & ub) == 0) goto loc_002AED7A;  // 002AED31 jz 0x002AED7A
    c.edi = R32(c.ebp + 0x4u);  // 002AED33 mov edi, [ebp+0x04]
    c.ecx = 0u;  // 002AED36 xor ecx, ecx
loc_002AED38:
    c.eax = uint32_t(R16(c.esi + 0x36u));  // 002AED38 movzx eax, word ptr [esi+0x36]
    c.ecx = c.ecx + 1u;  // 002AED3C inc ecx
    if (c.eax >= c.edi) {  // 002AED3F jb 0x002AED43
        c.eax = 0u;  // 002AED41 xor eax, eax
    }
    c.esi = R32(c.ebp + 0x8u);  // 002AED43 mov esi, [ebp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002AED46 imul eax, eax, 0x38
    c.eax = c.eax + c.esi;  // 002AED49 add eax, esi
    c.esi = c.eax;  // 002AED4B mov esi, eax
    if (uint32_t(R16(c.esi + 0x20u)) != 0x0u) goto loc_002AED38;  // 002AED52 jnz 0x002AED38
    c.eax = R32(c.esi + 0x24u);  // 002AED54 mov eax, [esi+0x24]
    if (c.eax != 0) {  // 002AED59 jz 0x002AED60
        c.eax = c.eax + 0xCu;  // 002AED5B add eax, 0x0C
        goto loc_002AED65;  // 002AED5E jmp 0x002AED65
    }
    c.eax = 0x832AECu;  // 002AED60 mov eax, 0x832AEC
loc_002AED65:
    Push(c, c.eax);  // 002AED65 push eax
    c.eax = R32(c.ebp);  // 002AED66 mov eax, [ebp]
    Push(c, c.ecx);  // 002AED69 push ecx
    Push(c, c.eax);  // 002AED6A push eax
    Push(c, 0x8329E0u);  // 002AED6B push 0x8329E0
    Push(c, 0x1u);  // 002AED70 push 0x01
    CallAt(c, 0x002938F0, 0x002AED77);  // 002AED72 call 0x002938F0
    c.esp = c.esp + 0x14u;  // 002AED77 add esp, 0x14
loc_002AED7A:
    c.ecx = 0u;  // 002AED7A xor ecx, ecx
    Push(c, c.ebx);  // 002AED7C push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 002AED7D mov ebx, [esp+0x1C]
    SetLow8(c.ecx, ((c.ebx & 0xFF) == 0) ? 1u : 0u);  // 002AED83 setz cl
    c.edi = 0u;  // 002AED86 xor edi, edi
    c.ecx = c.ecx + 1u;  // 002AED88 inc ecx
    W16(c.esi + 0x34u, uint16_t(uint32_t(R16(c.esi + 0x34u)) | (c.ecx & 0xFFFF)));  // 002AED89 or word ptr [esi+0x34], cx
    if (int32_t(c.edx) <= 0) goto loc_002AEDAB;  // 002AED8F jle 0x002AEDAB
loc_002AED91:
    c.edx = uint32_t(R16(c.esi + 0x36u));  // 002AED91 movzx edx, word ptr [esi+0x36]
    Push(c, c.ebx);  // 002AED95 push ebx
    c.edx = c.edx + c.edi;  // 002AED96 add edx, edi
    Push(c, c.edx);  // 002AED98 push edx
    Push(c, c.ebp);  // 002AED99 push ebp
    CallAt(c, 0x002AED00, 0x002AED9F);  // 002AED9A call 0x002AED00
    c.eax = R32(c.esp + 0x24u);  // 002AED9F mov eax, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 002AEDA3 add esp, 0x0C
    c.edi = c.edi + 1u;  // 002AEDA6 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002AED91;  // 002AEDA9 jl 0x002AED91
loc_002AEDAB:
    c.ebx = Pop(c);  // 002AEDAB pop ebx
    c.edi = Pop(c);  // 002AEDAC pop edi
loc_002AEDAD:
    c.esi = Pop(c);  // 002AEDAD pop esi
    c.ebp = Pop(c);  // 002AEDAE pop ebp
    return Ret(c);  // 002AEDAF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AED00) { decomp::exact::AnimTree_SetSyncFlag_r(ctx); }

namespace decomp::exact {
// AnimTree_MarkSync_r (cdecl: tree, node): the first parent down with a sync mode (+0x34 bits 0-1; 3 reported via
// 0x2938f0) gets bit 2 and its children the sync flag (mode 1 the flag in the tree argument's low byte, as the game
// keeps it)
static void AnimTree_MarkSync_r(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002B7AD0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002B7AD1 mov ebp, [esp+0x08]
    c.eax = R32(c.ebp + 0x4u);  // 002B7AD5 mov eax, [ebp+0x04]
    if (c.eax == 0) goto loc_002B7B6D;  // 002B7ADA jz 0x002B7B6D
    Push(c, c.esi);  // 002B7AE0 push esi
    c.esi = R32(c.esp + 0x10u);  // 002B7AE1 mov esi, [esp+0x10]
    if (c.esi >= c.eax) {  // 002B7AE7 jb 0x002B7AEB
        c.esi = 0u;  // 002B7AE9 xor esi, esi
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002B7AEB mov ecx, [ebp+0x08]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x38u));  // 002B7AEE imul esi, esi, 0x38
    c.esi = c.esi + c.ecx;  // 002B7AF1 add esi, ecx
    Push(c, c.ebx);  // 002B7AF3 push ebx
    c.ebx = uint32_t(R16(c.esi + 0x20u));  // 002B7AF4 movzx ebx, word ptr [esi+0x20]
    if (c.ebx == 0) goto loc_002B7B6B;  // 002B7AFA jz 0x002B7B6B
    c.eax = 0u;  // 002B7AFC xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x34u)));  // 002B7AFE mov al, byte ptr [esi+0x34]
    Push(c, c.edi);  // 002B7B01 push edi
    c.eax = c.eax & 0x3u;  // 002B7B02 and eax, 0x03
    if (c.eax == 0) goto loc_002B7B4F;  // 002B7B05 jz 0x002B7B4F
    if (c.eax == 0x3u) {  // 002B7B0A jnz 0x002B7B1B
        Push(c, 0x8329A8u);  // 002B7B0C push 0x8329A8
        Push(c, 0x1u);  // 002B7B11 push 0x01
        CallAt(c, 0x002938F0, 0x002B7B18);  // 002B7B13 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002B7B18 add esp, 0x08
    }
    W8(c.esi + 0x34u, uint8_t(uint32_t(R8(c.esi + 0x34u)) | 0x4u));  // 002B7B1B or byte ptr [esi+0x34], 0x04
    SetLow8(c.eax, (c.eax == 0x1u) ? 1u : 0u);  // 002B7B22 setz al
    c.edi = 0u;  // 002B7B25 xor edi, edi
    ua = c.ebx;
    W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 002B7B29 mov byte ptr [esp+0x14], al
    if (int32_t(ua) <= 0) goto loc_002B7B6A;  // 002B7B2D jle 0x002B7B6A
loc_002B7B30:
    c.edx = uint32_t(R16(c.esi + 0x36u));  // 002B7B30 movzx edx, word ptr [esi+0x36]
    c.ecx = R32(c.esp + 0x14u);  // 002B7B34 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 002B7B38 push ecx
    c.edx = c.edx + c.edi;  // 002B7B39 add edx, edi
    Push(c, c.edx);  // 002B7B3B push edx
    Push(c, c.ebp);  // 002B7B3C push ebp
    CallAt(c, 0x002AED00, 0x002B7B42);  // 002B7B3D call 0x002AED00
    c.esp = c.esp + 0xCu;  // 002B7B42 add esp, 0x0C
    c.edi = c.edi + 1u;  // 002B7B45 inc edi
    if (int32_t(c.edi) < int32_t(c.ebx)) goto loc_002B7B30;  // 002B7B48 jl 0x002B7B30
    c.edi = Pop(c);  // 002B7B4A pop edi
    c.ebx = Pop(c);  // 002B7B4B pop ebx
    c.esi = Pop(c);  // 002B7B4C pop esi
    c.ebp = Pop(c);  // 002B7B4D pop ebp
    return Ret(c);  // 002B7B4E ret
loc_002B7B4F:
    c.edi = 0u;  // 002B7B4F xor edi, edi
    if (int32_t(c.ebx) <= 0) goto loc_002B7B6A;  // 002B7B53 jle 0x002B7B6A
loc_002B7B55:
    c.eax = uint32_t(R16(c.esi + 0x36u));  // 002B7B55 movzx eax, word ptr [esi+0x36]
    c.eax = c.eax + c.edi;  // 002B7B59 add eax, edi
    Push(c, c.eax);  // 002B7B5B push eax
    Push(c, c.ebp);  // 002B7B5C push ebp
    CallAt(c, 0x002B7AD0, 0x002B7B62);  // 002B7B5D call 0x002B7AD0
    c.esp = c.esp + 0x8u;  // 002B7B62 add esp, 0x08
    c.edi = c.edi + 1u;  // 002B7B65 inc edi
    if (int32_t(c.edi) < int32_t(c.ebx)) goto loc_002B7B55;  // 002B7B68 jl 0x002B7B55
loc_002B7B6A:
    c.edi = Pop(c);  // 002B7B6A pop edi
loc_002B7B6B:
    c.ebx = Pop(c);  // 002B7B6B pop ebx
    c.esi = Pop(c);  // 002B7B6C pop esi
loc_002B7B6D:
    c.ebp = Pop(c);  // 002B7B6D pop ebp
    return Ret(c);  // 002B7B6E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B7AD0) { decomp::exact::AnimTree_MarkSync_r(ctx); }

// the node in eax
DECOMP_FUNC(002CF220) {
    ctx.eax = decomp::AnimTree_ActivateParents(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the source info in eax, the destination in ecx
DECOMP_FUNC(002C9890) {
    ctx.eax = decomp::AnimTree_CopyInfos(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the node in edi, the anim's +4 in ebx
DECOMP_FUNC(002C9940) {
    ctx.eax = decomp::AnimTree_SetGoalWeightInternal(ctx.edi, ctx.ebx, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the tree info in eax, the node in ecx
namespace decomp::exact {
// AnimTree_SetGoalWeightClamped (tree info in eax to 0x928588, node in ecx; cdecl: goal (0 below 0x83eb4c, written
// back), blend time, rate, the anim's +4, -, restart): the goal set, the parents activated, the time reset, the note
// index updated. eax SetGoalWeightInternal's
static void AnimTree_SetGoalWeightClamped(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 0, R32(0x83EB4Cu));  // 002D7D40 movss xmm0, dword ptr [0x0083EB4C]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x4u);
    Push(c, c.ebx);  // 002D7D4D push ebx
    Push(c, c.esi);  // 002D7D4E push esi
    Push(c, c.edi);  // 002D7D4F push edi
    c.edi = c.ecx;  // 002D7D50 mov edi, ecx
    W32(0x928588u, c.eax);  // 002D7D52 mov [0x00928588], eax
    if (fa > fb) {  // 002D7D57 jbe 0x002D7D62
        c.xmm[0] = X86Xmm{};  // 002D7D59 xorps xmm0, xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002D7D5C movss [esp+0x10], xmm0
    }
    c.ecx = R32(c.esp + 0x18u);  // 002D7D62 mov ecx, [esp+0x18]
    c.esi = R32(c.esp + 0x14u);  // 002D7D66 mov esi, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 002D7D6A mov edx, [esp+0x10]
    c.ebx = R32(c.esp + 0x1Cu);  // 002D7D6E mov ebx, [esp+0x1C]
    Push(c, 0x0u);  // 002D7D72 push 0x00
    Push(c, c.ecx);  // 002D7D74 push ecx
    Push(c, c.esi);  // 002D7D75 push esi
    Push(c, c.edx);  // 002D7D76 push edx
    CallAt(c, 0x002C9940, 0x002D7D7C);  // 002D7D77 call 0x002C9940
    c.ebx = c.eax;  // 002D7D7C mov ebx, eax
    Push(c, c.esi);  // 002D7D7E push esi
    c.eax = c.edi;  // 002D7D7F mov eax, edi
    CallAt(c, 0x002CF220, 0x002D7D86);  // 002D7D81 call 0x002CF220
    c.eax = R32(c.esp + 0x38u);  // 002D7D86 mov eax, [esp+0x38]
    Push(c, c.eax);  // 002D7D8A push eax
    Push(c, c.edi);  // 002D7D8B push edi
    CallAt(c, 0x002BE5A0, 0x002D7D91);  // 002D7D8C call 0x002BE5A0
    c.esp = c.esp + 0x1Cu;  // 002D7D91 add esp, 0x1C
    c.edx = c.edi;  // 002D7D94 mov edx, edi
    CallAt(c, 0x002AEBF0, 0x002D7D9B);  // 002D7D96 call 0x002AEBF0
    c.edi = Pop(c);  // 002D7D9B pop edi
    c.esi = Pop(c);  // 002D7D9C pop esi
    c.eax = c.ebx;  // 002D7D9D mov eax, ebx
    c.ebx = Pop(c);  // 002D7D9F pop ebx
    return Ret(c);  // 002D7DA0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D7D40) { decomp::exact::AnimTree_SetGoalWeightClamped(ctx); }

// the node in eax, the goal in xmm5
DECOMP_FUNC(002D7DB0) {
    ctx.eax = decomp::AnimTree_SetKnob(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the node in eax
DECOMP_FUNC(002C3ED0) {
    ctx.eax = decomp::AnimTree_AllocInfo(ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C48C0) {
    ctx.eax = decomp::AnimTree_FreeInactive_r(decomp::Arg(ctx, 0), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the node in eax
DECOMP_FUNC(002CF090) {
    ctx.eax = decomp::AnimTree_SetGoalWeight(ctx.eax, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002AF0A0) {
    ctx.eax = decomp::AnimTree_GetAvgFrequency_r(decomp::Arg(ctx, 0), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002BE5A0) {
    ctx.eax = decomp::AnimTree_ResetTime(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the node in eax, the tree info in esi
DECOMP_FUNC(002CF330) {
    ctx.eax = decomp::AnimTree_SetKnobAll(ctx.eax, ctx.esi, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// the tree index in eax
DECOMP_FUNC(002F6840) {
    ctx.eax = decomp::AnimTree_FreeNotetracks(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C9C20) {
    ctx.eax = decomp::AnimTree_BlendWeights_r(decomp::Arg(ctx, 0), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C4AE0) {
    ctx.eax = decomp::AnimData_Purge(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// atexit: the script string at 0x965ce8 released (a tail jump)
DECOMP_FUNC(00379A30) {
    ctx.eax = decomp::CallReg(&X86Context::ecx, 0x00965CE8, 0x0011D640, {});
    decomp::ReturnCdecl(ctx);
}

// atexit: the 1024 script strings below 0x965ce0 released, last first
DECOMP_FUNC(00379A10) {
    for (uint32_t k = 1; k <= 0x400; k++)
        ctx.eax = decomp::CallReg(&X86Context::ecx, 0x00965CE0 - k * 4, 0x0011D640, {});
    decomp::ReturnCdecl(ctx);
}

// atexit: the hash map at 0x903ff4 cleared (a tail jump)
DECOMP_FUNC(00379DD0) {
    ctx.eax = decomp::CallReg(&X86Context::ecx, 0x00903FF4, 0x00094010, {});
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C4A00) {
    ctx.eax = decomp::AnimTree_Create(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002B7E40) {
    ctx.eax = decomp::XAnim_BuildNotetracks(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the index in esi
namespace decomp::exact {
// AnimTree_AdvanceTimeForModel (index in esi; cdecl: object, dt, until_done): each of the object's trees (+0, count
// +0x2e; owner +0x88 into 0x95f51c, the tree into 0x928588) advanced (0x2cf580). With until_done only up to the next
// notetrack: the fraction 0x2bf7d0 gives (1 for none) times dt plus 0x83eb4c, when within dt, with bl (the result)
// set; a tree past it is left as it is. The game counts the trees in the object's argument slot and leaves the count
// above the result in eax
static void AnimTree_AdvanceTimeForModel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 002D7F20 push ecx
    Push(c, c.ebp);  // 002D7F21 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002D7F22 mov ebp, [esp+0x0C]
    if (R32(c.ebp) == 0x0u) {  // 002D7F2A jnz 0x002D7F31
        SetLow8(c.eax, 0u);  // 002D7F2C xor al, al
        c.ebp = Pop(c);  // 002D7F2E pop ebp
        c.ecx = Pop(c);  // 002D7F2F pop ecx
        return Ret(c);  // 002D7F30 ret
    }
    c.eax = R32(c.ebp + 0x88u);  // 002D7F31 mov eax, [ebp+0x88]
    SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x2Eu)));  // 002D7F37 mov cl, byte ptr [ebp+0x2E]
    Push(c, c.ebx);  // 002D7F3A push ebx
    W32(0x95F51Cu, c.eax);  // 002D7F3B mov [0x0095F51C], eax
    c.eax = 0u;  // 002D7F40 xor eax, eax
    SetLow8(c.ebx, 0u);  // 002D7F42 xor bl, bl
    ua = (c.ecx & 0xFF);
    W32(c.esp + 0x10u, c.eax);  // 002D7F46 mov [esp+0x10], eax
    if (int8_t(ua) == 0) goto loc_002D7FD6;  // 002D7F4A jbe 0x002D7FD6
    Push(c, c.edi);  // 002D7F50 push edi
    c.edi = R32(c.esp + 0x18u);  // 002D7F51 mov edi, [esp+0x18]
loc_002D7F55:
    c.eax = R32(c.ebp + c.eax * 4);  // 002D7F55 mov eax, [ebp+eax*4]
    ua = c.eax;
    W32(0x928588u, c.eax);  // 002D7F5B mov [0x00928588], eax
    if (ua == 0) goto loc_002D7FC4;  // 002D7F60 jz 0x002D7FC4
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 002D7F62 mov al, byte ptr [esp+0x1C]
    if ((c.eax & 0xFF) == 0) {  // 002D7F68 jnz 0x002D7F6E
        Push(c, 0x0u);  // 002D7F6A push 0x00
        goto loc_002D7FB8;  // 002D7F6C jmp 0x002D7FB8
    }
    Push(c, c.edi);  // 002D7F6E push edi
    Push(c, c.esi);  // 002D7F6F push esi
    CallAt(c, 0x002BF7D0, 0x002D7F75);  // 002D7F70 call 0x002BF7D0
    c.esp = c.esp + 0x8u;  // 002D7F75 add esp, 0x08
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002D7F7F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002D7F83 jnp 0x002D7FB6
        LoadSS(c, 1, R32(c.esp + 0x18u));  // 002D7F85 movss xmm1, dword ptr [esp+0x18]
        c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 002D7F8B mulss xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB4Cu);  // 002D7F8F addss xmm0, [0x0083EB4C]
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002D7F9A movss [esp+0x0C], xmm0
        if (!(fa >= fb)) goto loc_002D7FC4;  // 002D7FA0 jb 0x002D7FC4
        c.ecx = R32(c.esp + 0xCu);  // 002D7FA2 mov ecx, [esp+0x0C]
        Push(c, 0x1u);  // 002D7FA6 push 0x01
        Push(c, c.ecx);  // 002D7FA8 push ecx
        Push(c, c.esi);  // 002D7FA9 push esi
        CallAt(c, 0x002CF580, 0x002D7FAF);  // 002D7FAA call 0x002CF580
        c.esp = c.esp + 0xCu;  // 002D7FAF add esp, 0x0C
        SetLow8(c.ebx, 0x1u);  // 002D7FB2 mov bl, 0x01
        goto loc_002D7FC4;  // 002D7FB4 jmp 0x002D7FC4
    }
    Push(c, 0x1u);  // 002D7FB6 push 0x01
loc_002D7FB8:
    Push(c, c.edi);  // 002D7FB8 push edi
    Push(c, c.esi);  // 002D7FB9 push esi
    CallAt(c, 0x002CF580, 0x002D7FBF);  // 002D7FBA call 0x002CF580
    c.esp = c.esp + 0xCu;  // 002D7FBF add esp, 0x0C
    SetLow8(c.ebx, 0u);  // 002D7FC2 xor bl, bl
loc_002D7FC4:
    c.eax = R32(c.esp + 0x14u);  // 002D7FC4 mov eax, [esp+0x14]
    c.edx = uint32_t(R8(c.ebp + 0x2Eu));  // 002D7FC8 movzx edx, byte ptr [ebp+0x2E]
    c.eax = c.eax + 1u;  // 002D7FCC inc eax
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x14u, c.eax);  // 002D7FCF mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002D7F55;  // 002D7FD3 jl 0x002D7F55
    c.edi = Pop(c);  // 002D7FD5 pop edi
loc_002D7FD6:
    SetLow8(c.eax, (c.ebx & 0xFF));  // 002D7FD6 mov al, bl
    c.ebx = Pop(c);  // 002D7FD8 pop ebx
    c.ebp = Pop(c);  // 002D7FD9 pop ebp
    c.ecx = Pop(c);  // 002D7FDA pop ecx
    return Ret(c);  // 002D7FDB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D7F20) { decomp::exact::AnimTree_AdvanceTimeForModel(ctx); }

namespace decomp::exact {
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// AnimTree_NextNoteFraction_r (cdecl: index, dt; the tree info at 0x928588): in xmm0 the fraction of dt a step of
// node `index` can take before its next notetrack, 1 for the whole step. Its anim (+0x18, the 0x965cf0 entry) with
// weights (+0x24, +0x20) steps by rate (+0x28) times dt, for a leaf over its data's length (+0x38), for a synced
// node (+0x34 & 3) times its average frequency (0x2af0a0); the new time (+0x14 plus the step) wraps by whole loops
// (+0x1a counts them) or stops at 1, and when that passes the next note (+0x10 at loop +0x18) the step goes to the
// note checks (0x2af080, 0x2b7c60) through 0x93e754, 0x927f58, 0x93510c, 0x935114, 0x92f090 and 0x93424c. Other
// nodes: the least over their children, the scaled dt in dt's argument slot and the least kept in index's.
// Registers (eax, xmm0-4) as the game leaves them
static void AnimTree_NextNoteFraction_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.ecx = R32(0x928588u);  // 002BF7D0 mov ecx, [0x00928588]
    c.edx = R32(c.esp + 0x4u);  // 002BF7D6 mov edx, [esp+0x04]
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.edx * 2 + 0x18u)));  // 002BF7DA mov ax, word ptr [ecx+edx*2+0x18]
    c.esp = c.esp - 0x8u;  // 002BF7DF sub esp, 0x08
    if ((c.eax & 0xFFFF) == 0) {  // 002BF7E5 jnz 0x002BF7F3
        LoadSS(c, 0, R32(0x83EB20u));  // 002BF7E7 movss xmm0, dword ptr [0x0083EB20]
        c.esp = c.esp + 0x8u;  // 002BF7EF add esp, 0x08
        return Ret(c);  // 002BF7F2 ret
    }
    c.xmm[3] = X86Xmm{};  // 002BF7F3 xorps xmm3, xmm3
    c.eax = (c.eax & 0xFFFF);  // 002BF7F6 movzx eax, ax
    Push(c, c.esi);  // 002BF7F9 push esi
    c.esi = c.eax + c.eax * 2;  // 002BF7FA lea esi, [eax+eax*2]
    c.esi = c.esi << 4u;  // 002BF7FD shl esi, 0x04
    c.esi = c.esi + 0x965CF0u;  // 002BF800 add esi, 0x965CF0
    LoadSS(c, 0, R32(c.esi + 0x24u));  // 002BF806 movss xmm0, dword ptr [esi+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002BF80E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BFA8B;  // 002BF812 jnp 0x002BFA8B
    LoadSS(c, 0, R32(c.esi + 0x20u));  // 002BF818 movss xmm0, dword ptr [esi+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002BF820 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BFA8B;  // 002BF824 jnp 0x002BFA8B
    c.ecx = R32(c.ecx + 0x8u);  // 002BF82A mov ecx, [ecx+0x08]
    c.ecx = c.ecx + 0x4u;  // 002BF82D add ecx, 0x04
    Push(c, c.edi);  // 002BF830 push edi
    ua = c.edx; ub = R32(c.ecx);
    c.eax = c.edx;  // 002BF833 mov eax, edx
    if (ua >= ub) {  // 002BF835 jb 0x002BF839
        c.eax = 0u;  // 002BF837 xor eax, eax
    }
    c.edi = R32(c.ecx + 0x4u);  // 002BF839 mov edi, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BF83C imul eax, eax, 0x38
    c.eax = c.eax + c.edi;  // 002BF83F add eax, edi
    c.edi = c.eax;  // 002BF841 mov edi, eax
    Push(c, c.ebx);  // 002BF843 push ebx
    c.ebx = uint32_t(R16(c.edi + 0x20u));  // 002BF844 movzx ebx, word ptr [edi+0x20]
    if (c.ebx != 0) goto loc_002BF938;  // 002BF84A jnz 0x002BF938
    c.ecx = R32(c.edi + 0x24u);  // 002BF850 mov ecx, [edi+0x24]
    ua = c.ecx;
    LoadSS(c, 0, R32(0x83EB20u));  // 002BF855 movss xmm0, dword ptr [0x0083EB20]
    if (ua != 0) {  // 002BF85D jz 0x002BF87C
        LoadSS(c, 1, R32(c.ecx + 0x38u));  // 002BF85F movss xmm1, dword ptr [ecx+0x38]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[3].f[0]));  // 002BF867 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002BF86B jnp 0x002BF877
            c.xmm[1] = c.xmm[0];  // 002BF86D movaps xmm1, xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.ecx + 0x38u);  // 002BF870 divss xmm1, [ecx+0x38]
            goto loc_002BF87F;  // 002BF875 jmp 0x002BF87F
        }
        c.xmm[1] = c.xmm[3];  // 002BF877 movaps xmm1, xmm3
        goto loc_002BF87F;  // 002BF87A jmp 0x002BF87F
    }
    c.xmm[1] = c.xmm[0];  // 002BF87C movaps xmm1, xmm0
loc_002BF87F:
    LoadSS(c, 2, R32(c.esi + 0x28u));  // 002BF87F movss xmm2, dword ptr [esi+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];  // 002BF884 mulss xmm2, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x1Cu);  // 002BF888 mulss xmm2, [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[3].f[0]));  // 002BF891 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BF931;  // 002BF895 jnp 0x002BF931
    LoadSS(c, 1, R32(c.esi + 0x14u));  // 002BF89B movss xmm1, dword ptr [esi+0x14]
    c.edx = 0u;  // 002BF8A0 xor edx, edx
    ua = c.ecx;
    SetLow16(c.edx, uint32_t(R16(c.esi + 0x1Au)));  // 002BF8A4 mov dx, word ptr [esi+0x1A]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 002BF8A8 addss xmm1, xmm2
    c.ebx = c.edx;  // 002BF8AC mov ebx, edx
    if (ua != 0) {  // 002BF8AE jz 0x002BF8B8
        SetLow8(c.ecx, uint32_t(R8(c.ecx + 0x34u)));  // 002BF8B0 mov cl, byte ptr [ecx+0x34]
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 002BF8B3 and cl, 0x01
        if ((c.ecx & 0xFF) != 0) goto loc_002BF8C2;  // 002BF8B6 jnz 0x002BF8C2
    }
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002BF8D1;  // 002BF8BB jb 0x002BF8D1
    c.xmm[1] = c.xmm[0];  // 002BF8BD movaps xmm1, xmm0
    goto loc_002BF8D1;  // 002BF8C0 jmp 0x002BF8D1
loc_002BF8C2:
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002BF8D1;  // 002BF8C5 jb 0x002BF8D1
loc_002BF8C7:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002BF8C7 subss xmm1, xmm0
    c.ebx = c.ebx + 1u;  // 002BF8CB inc ebx
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_002BF8C7;  // 002BF8CF jnb 0x002BF8C7
loc_002BF8D1:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x18u)));  // 002BF8D1 mov ax, word ptr [esi+0x18]
    LoadSS(c, 4, R32(c.esi + 0x10u));  // 002BF8D5 movss xmm4, dword ptr [esi+0x10]
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002BF8DA movsx ecx, ax
    c.ebx = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 002BF8DD movsx ebx, bx
    c.ebx = c.ebx - c.ecx;  // 002BF8E0 sub ebx, ecx
    c.xmm[3].f[0] = float(int32_t(c.ebx));  // 002BF8E2 cvtsi2ss xmm3, ebx
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002BF8E6 subss xmm4, xmm1
    if (c.xmm[4].f[0] > c.xmm[3].f[0]) goto loc_002BF931;  // 002BF8ED jnbe 0x002BF931
    LoadSS(c, 0, R32(c.esi + 0x14u));  // 002BF8EF movss xmm0, dword ptr [esi+0x14]
    W32(0x93E754u, c.xmm[0].u[0]);  // 002BF8F4 movss [0x0093E754], xmm0
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 002BF8FC movss xmm0, dword ptr [esi+0x10]
    W16(0x92F090u, uint16_t((c.eax & 0xFFFF)));  // 002BF901 mov word ptr [0x0092F090], ax
    Push(c, c.edi);  // 002BF907 push edi
    c.eax = c.esi;  // 002BF908 mov eax, esi
    W32(0x93510Cu, c.xmm[2].u[0]);  // 002BF90A movss [0x0093510C], xmm2
    W16(0x935114u, uint16_t((c.edx & 0xFFFF)));  // 002BF912 mov word ptr [0x00935114], dx
    W32(0x927F58u, c.xmm[1].u[0]);  // 002BF919 movss [0x00927F58], xmm1
    W32(0x93424Cu, c.xmm[0].u[0]);  // 002BF921 movss [0x0093424C], xmm0
    CallAt(c, 0x002AF080, 0x002BF92E);  // 002BF929 call 0x002AF080
    c.esp = c.esp + 0x4u;  // 002BF92E add esp, 0x04
loc_002BF931:
    c.ebx = Pop(c);  // 002BF931 pop ebx
    c.edi = Pop(c);  // 002BF932 pop edi
    c.esi = Pop(c);  // 002BF933 pop esi
    c.esp = c.esp + 0x8u;  // 002BF934 add esp, 0x08
    return Ret(c);  // 002BF937 ret
loc_002BF938:
    if ((uint32_t(R8(c.edi + 0x34u)) & 0x3u) == 0) goto loc_002BFA05;  // 002BF93C jz 0x002BFA05
    Push(c, c.edx);  // 002BF942 push edx
    CallAt(c, 0x002AF0A0, 0x002BF948);  // 002BF943 call 0x002AF0A0
    c.xmm[2] = c.xmm[0];  // 002BF948 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esi + 0x28u);  // 002BF94B mulss xmm2, [esi+0x28]
    c.xmm[2].f[0] = c.xmm[2].f[0] * F(c.esp + 0x20u);  // 002BF950 mulss xmm2, [esp+0x20]
    LoadSS(c, 0, R32(0x83EB20u));  // 002BF956 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 002BF95E add esp, 0x04
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[3].f[0]));  // 002BF964 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002BF931;  // 002BF968 jnp 0x002BF931
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));  // 002BF96A mov al, byte ptr [edi+0x34]
    LoadSS(c, 1, R32(c.esi + 0x14u));  // 002BF96D movss xmm1, dword ptr [esi+0x14]
    c.ecx = 0u;  // 002BF972 xor ecx, ecx
    ua = (c.eax & 0xFF); ub = 0x2u;
    SetLow16(c.ecx, uint32_t(R16(c.esi + 0x1Au)));  // 002BF976 mov cx, word ptr [esi+0x1A]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 002BF97A addss xmm1, xmm2
    c.edx = c.ecx;  // 002BF97E mov edx, ecx
    if ((ua & ub) != 0) {  // 002BF980 jz 0x002BF98C
        if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002BF99B;  // 002BF985 jb 0x002BF99B
        c.xmm[1] = c.xmm[0];  // 002BF987 movaps xmm1, xmm0
        goto loc_002BF99B;  // 002BF98A jmp 0x002BF99B
    }
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002BF99B;  // 002BF98F jb 0x002BF99B
loc_002BF991:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002BF991 subss xmm1, xmm0
    c.edx = c.edx + 1u;  // 002BF995 inc edx
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_002BF991;  // 002BF999 jnb 0x002BF991
loc_002BF99B:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x18u)));  // 002BF99B mov ax, word ptr [esi+0x18]
    LoadSS(c, 4, R32(c.esi + 0x10u));  // 002BF99F movss xmm4, dword ptr [esi+0x10]
    c.ebx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002BF9A4 movsx ebx, ax
    c.edx = uint32_t(int32_t(int16_t((c.edx & 0xFFFF))));  // 002BF9A7 movsx edx, dx
    c.edx = c.edx - c.ebx;  // 002BF9AA sub edx, ebx
    c.xmm[3].f[0] = float(int32_t(c.edx));  // 002BF9AC cvtsi2ss xmm3, edx
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002BF9B0 subss xmm4, xmm1
    if (c.xmm[4].f[0] > c.xmm[3].f[0]) goto loc_002BF931;  // 002BF9B7 jnbe 0x002BF931
    LoadSS(c, 0, R32(c.esi + 0x14u));  // 002BF9BD movss xmm0, dword ptr [esi+0x14]
    W32(0x93E754u, c.xmm[0].u[0]);  // 002BF9C2 movss [0x0093E754], xmm0
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 002BF9CA movss xmm0, dword ptr [esi+0x10]
    Push(c, c.edi);  // 002BF9CF push edi
    Push(c, c.esi);  // 002BF9D0 push esi
    W32(0x93510Cu, c.xmm[2].u[0]);  // 002BF9D1 movss [0x0093510C], xmm2
    W16(0x935114u, uint16_t((c.ecx & 0xFFFF)));  // 002BF9D9 mov word ptr [0x00935114], cx
    W32(0x927F58u, c.xmm[1].u[0]);  // 002BF9E0 movss [0x00927F58], xmm1
    W32(0x93424Cu, c.xmm[0].u[0]);  // 002BF9E8 movss [0x0093424C], xmm0
    W16(0x92F090u, uint16_t((c.eax & 0xFFFF)));  // 002BF9F0 mov word ptr [0x0092F090], ax
    CallAt(c, 0x002B7C60, 0x002BF9FB);  // 002BF9F6 call 0x002B7C60
    c.esp = c.esp + 0x8u;  // 002BF9FB add esp, 0x08
    c.ebx = Pop(c);  // 002BF9FE pop ebx
    c.edi = Pop(c);  // 002BF9FF pop edi
    c.esi = Pop(c);  // 002BFA00 pop esi
    c.esp = c.esp + 0x8u;  // 002BFA01 add esp, 0x08
    return Ret(c);  // 002BFA04 ret
loc_002BFA05:
    LoadSS(c, 0, R32(c.esi + 0x28u));  // 002BFA05 movss xmm0, dword ptr [esi+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 002BFA0A mulss xmm0, [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002BFA13 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002BFA17 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002BFA1D movss xmm0, dword ptr [0x0083EB20]
    if (!EvenParity(ua & ub)) goto loc_002BF931;  // 002BFA25 jnp 0x002BF931
    c.esi = 0u;  // 002BFA2B xor esi, esi
    ua = c.ebx;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002BFA2F movss [esp+0x18], xmm0
    if (int32_t(ua) <= 0) goto loc_002BFA7E;  // 002BFA35 jle 0x002BFA7E
    Push(c, c.ebp);  // 002BFA37 push ebp
    c.ebp = R32(c.esp + 0x20u);  // 002BFA38 mov ebp, [esp+0x20]
    c.esp = c.esp;  // 002BFA3C lea esp, [esp]
loc_002BFA40:
    c.eax = uint32_t(R16(c.edi + 0x36u));  // 002BFA40 movzx eax, word ptr [edi+0x36]
    c.eax = c.eax + c.esi;  // 002BFA44 add eax, esi
    Push(c, c.ebp);  // 002BFA46 push ebp
    Push(c, c.eax);  // 002BFA47 push eax
    CallAt(c, 0x002BF7D0, 0x002BFA4D);  // 002BFA48 call 0x002BF7D0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002BFA4D movss [esp+0x1C], xmm0
    c.esp = c.esp + 0x8u;  // 002BFA53 add esp, 0x08
    c.ecx = R32(c.esp + 0x14u);  // 002BFA56 mov ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.ecx);  // 002BFA5A mov [esp+0x10], ecx
    x87_push(c, double(F(c.esp + 0x10u)));  // 002BFA5E fld [esp+0x10]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002BFA62 fld [esp+0x1C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002BFA66 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002BFA68 fstp st0
    if (da > db) {  // 002BFA6A jbe 0x002BFA78
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 002BFA6C movss xmm0, dword ptr [esp+0x10]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002BFA72 movss [esp+0x1C], xmm0
    }
    c.esi = c.esi + 1u;  // 002BFA78 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002BFA40;  // 002BFA7B jl 0x002BFA40
    c.ebp = Pop(c);  // 002BFA7D pop ebp
loc_002BFA7E:
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002BFA7E movss xmm0, dword ptr [esp+0x18]
    c.ebx = Pop(c);  // 002BFA84 pop ebx
    c.edi = Pop(c);  // 002BFA85 pop edi
    c.esi = Pop(c);  // 002BFA86 pop esi
    c.esp = c.esp + 0x8u;  // 002BFA87 add esp, 0x08
    return Ret(c);  // 002BFA8A ret
loc_002BFA8B:
    LoadSS(c, 0, R32(0x83EB20u));  // 002BFA8B movss xmm0, dword ptr [0x0083EB20]
    c.esi = Pop(c);  // 002BFA93 pop esi
    c.esp = c.esp + 0x8u;  // 002BFA94 add esp, 0x08
    return Ret(c);  // 002BFA97 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002BF7D0) { decomp::exact::AnimTree_NextNoteFraction_r(ctx); }

DECOMP_FUNC(002CF580) {
    ctx.eax = decomp::AnimTree_AdvanceTime_r(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C45F0) {
    ctx.eax = decomp::AnimTree_ProcessNotetracks(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the goal in xmm2
DECOMP_FUNC(002C3BD0) {
    using decomp::Arg;
    ctx.eax = decomp::AnimTree_ClearSiblingGoalWeights(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the node in eax
DECOMP_FUNC(002E4570) {
    ctx.eax = decomp::AnimTree_SampleRoot(ctx.eax, ctx.esp, false);
    decomp::ReturnCdecl(ctx);
}

// the node in eax
DECOMP_FUNC(002E4650) {
    ctx.eax = decomp::AnimTree_SampleRoot(ctx.eax, ctx.esp, true);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002C4310) {
    using decomp::Arg;
    ctx.eax = decomp::AnimTree_DebugDraw_r(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), ctx.esp, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from xanim_channels.cpp ----
// An animation clip's channels: a channel found by its two names (the channel's and its bone's) among the clip's
// channel groups, and the data of a found channel reached by walking an instance's decoders through the groups.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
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

// two 32-byte names equal word by word
bool SameName(uint32_t a, uint32_t b) {
    for (uint32_t i = 0; i < 32; i += 4)
        if (at<uint32_t>(a, i) != at<uint32_t>(b, i)) return false;
    return true;
}
}  // namespace

// NAL_Clip_FindChannelByName: a channel of the clip (edi) by its name (32 bytes at name, against the channels'
// records of 40 bytes from +0x80) and its bone's name (bone, against the bone names of 48 bytes from +0x74, the
// channel's +0x20 the bone). The groups (+0x84 of them, 48 bytes from +0x88, their channel counts +0x28) are walked
// with the channels counted on across them. A found channel's group decoder (+0x20) gets its first virtual call and
// the handle (the clip, the group, the channel's index in it) is written to out; out's last word, and with nothing
// found the three after a cleared first, are copied from words of the frame the game never wrote. The answer the
// group (eax)
uint32_t NAL_Clip_FindChannelByName(uint32_t clip, uint32_t out, uint32_t bone, uint32_t name, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t L = entry - 0x1C;
    at<uint32_t>(out, 0) = 0;
    at<uint32_t>(out, 4) = at<uint32_t>(L, 0x10);
    at<uint32_t>(out, 8) = at<uint32_t>(L, 0x14);
    at<uint32_t>(out, 0xC) = at<uint32_t>(L, 0x18);
    at<uint32_t>(L, 0) = 0;
    at<uint32_t>(L, 4) = 0;
    ctx.ecx = out;
    ctx.edx = at<uint32_t>(L, 0x18);
    if (int32_t(at<uint32_t>(clip, 0x84)) <= 0) return 0;
    uint32_t ptr = at<uint32_t>(clip, 0x88) + 0x28;
    at<uint32_t>(L, 8) = ptr;
    for (;;) {
        const int32_t count = int32_t(at<uint32_t>(ptr, 0));
        if (count > 0) {
            uint32_t rec = at<uint32_t>(clip, 0x80) + at<uint32_t>(L, 0) * 40;
            for (int32_t j = 0; j < count; j++, rec += 40) {
                if (SameName(name, rec) &&
                    SameName(bone, at<uint32_t>(clip, 0x74) + at<uint32_t>(rec, 0x20) * 48)) {
                    const uint32_t off = at<uint32_t>(L, 4) * 48;
                    const uint32_t groups = at<uint32_t>(clip, 0x88);
                    const uint32_t obj = at<uint32_t>(groups + off, 0x20);
                    const uint32_t vt = at<uint32_t>(obj, 0);
                    {
                        GameEsp game(entry - 0x28);
                        CallScratch(at<uint32_t>(vt, 0), {{&X86Context::eax, vt}, {&X86Context::ecx, obj},
                                                          {&X86Context::edx, groups}, {&X86Context::ebx, uint32_t(j)},
                                                          {&X86Context::esi, off}, {&X86Context::edi, clip},
                                                          {&X86Context::ebp, at<uint32_t>(bone, 0x1C)}}, {});
                    }
                    const uint32_t group = at<uint32_t>(clip, 0x88) + off;
                    ctx.ecx = out;
                    ctx.edx = at<uint32_t>(L, 0x18);
                    at<uint32_t>(out, 0) = clip;
                    at<uint32_t>(out, 4) = group;
                    at<uint32_t>(out, 8) = uint32_t(j);
                    at<uint32_t>(out, 0xC) = ctx.edx;
                    return group;
                }
                at<uint32_t>(L, 0) = at<uint32_t>(L, 0) + 1;
            }
        }
        const uint32_t g = at<uint32_t>(L, 4) + 1;
        ptr += 0x30;
        at<uint32_t>(L, 4) = g;
        at<uint32_t>(L, 8) = ptr;
        ctx.ecx = g;
        ctx.edx = at<uint32_t>(clip, 0x84);
        if (!(int32_t(g) < int32_t(ctx.edx))) return ptr;
    }
}

// NAL_Clip_FindChannelData: the data of a channel (handle: +4 its group, +8 its index) for an anim instance (ebx: its
// clip +0x30, data cursor +0x50, present channel bits +0x54): each group's decoder (+0x20) starts the group with its
// virtual calls +0x50, +0x54, +0x58 on a cursor on the frame; each present channel (bit +0x24 + index) that is not
// the one sought is skipped (+0x5c). The answer the cursor at the channel, 0 when it is not found
uint32_t NAL_Clip_FindChannelData(uint32_t inst, uint32_t handle, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t cursor = entry - 0xC;
    at<uint32_t>(cursor, 0) = at<uint32_t>(inst, 0x50);
    const uint32_t clip = at<uint32_t>(inst, 0x30);
    uint32_t group = at<uint32_t>(clip, 0x88);
    at<uint32_t>(entry - 8, 0) = 0;
    if (int32_t(at<uint32_t>(clip, 0x84)) <= 0) return 0;
    GameEsp game(entry - 0x18);
    uint32_t edi = ctx.edi;
    auto vcall = [&](uint32_t slot) {
        const uint32_t obj = at<uint32_t>(group, 0x20);
        const uint32_t vt = at<uint32_t>(obj, 0);
        CallScratch(at<uint32_t>(vt, slot), {{&X86Context::eax, cursor}, {&X86Context::ecx, obj}, {&X86Context::edx, vt},
                                             {&X86Context::ebx, inst}, {&X86Context::esi, group},
                                             {&X86Context::edi, edi}, {&X86Context::ebp, clip}}, {cursor});
    };
    for (;;) {
        vcall(0x50);
        vcall(0x54);
        vcall(0x58);
        edi = 0;
        for (; int32_t(edi) < int32_t(at<uint32_t>(group, 0x28)); edi++) {
            const int32_t bit = int32_t(at<uint32_t>(group, 0x24) + edi);
            const uint32_t mask = 1u << (uint32_t(bit) & 0x1F);
            at<uint32_t>(entry - 4, 0) = mask;
            const int32_t word = int32_t(uint32_t(bit) + (uint32_t(bit >> 31) & 0x1F)) >> 5;
            ctx.edx = mask;
            if (!(at<uint32_t>(at<uint32_t>(inst, 0x54) + uint32_t(word) * 4, 0) & mask)) continue;
            if (at<uint32_t>(handle, 4) == group && at<uint32_t>(handle, 8) == edi) return at<uint32_t>(cursor, 0);
            vcall(0x5C);
        }
        const uint32_t g = at<uint32_t>(entry - 8, 0) + 1;
        group += 0x30;
        at<uint32_t>(entry - 8, 0) = g;
        ctx.ecx = at<uint32_t>(clip, 0x84);
        if (!(int32_t(g) < int32_t(ctx.ecx))) return 0;
    }
}
}  // namespace

// the clip in edi; out, the bone's name and the channel's name on the stack (the function pops them); the answer in
// eax
DECOMP_FUNC(00022BE0) {
    using decomp::Arg;
    ctx.eax = decomp::NAL_Clip_FindChannelByName(ctx.edi, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp);
    ctx.esp += 16;
}

// the instance in ebx, the channel's handle on the stack (the function pops it); the answer in eax
DECOMP_FUNC(00022D10) {
    ctx.eax = decomp::NAL_Clip_FindChannelData(ctx.ebx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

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
}  // namespace

// ScrList_FreeAll (002F65D0): frees every node of the list at esi through the small heap at 0x95f490
void ScrList_FreeAll(X86Context& c) {
    if (R32(c.esi) == 0x0u) goto loc_002F65F0;  // 002F65D3 jz 0x002F65F0
loc_002F65D5:
    c.eax = R32(c.esi);  // 002F65D5 mov eax, [esi]
    c.ecx = R32(c.eax + 0xFCu);  // 002F65D7 mov ecx, [eax+0xFC]
    W32(c.esi, c.ecx);  // 002F65DD mov [esi], ecx
    c.ecx = R32(0x95F490u);  // 002F65DF mov ecx, [0x0095F490]
    Push(c, c.eax);  // 002F65E5 push eax
    CallAt(c, 0x00044910, 0x002F65EB);  // 002F65E6 call 0x00044910
    if (R32(c.esi) != 0x0u) goto loc_002F65D5;  // 002F65EE jnz 0x002F65D5
loc_002F65F0:
    return Ret(c);  // 002F65F0 ret
}

// Nop_002F6B70 (002F6B70): an empty function (ret)
void Nop_002F6B70(X86Context& c) {
    return Ret(c);  // 002F6B70 ret
}
}  // namespace
DECOMP_FUNC(002F65D0) { decomp::ScrList_FreeAll(ctx); }
DECOMP_FUNC(002F6B70) { decomp::Nop_002F6B70(ctx); }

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

// AnimTree_MarkSyncAll (002BE710): AnimTree_MarkSync_r of eax from 0
void AnimTree_MarkSyncAll(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x002B7AD0, 0x002BE718);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// AnimData_GetLooping (002C3A90): an animation's (eax in the list ecx, 0x38 each) loop bit (+0x34 bit 0), loaded
// first when needed (AnimData_EnsureLoaded) (in: EAX, ECX)
void AnimData_GetLooping(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x8u);
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));
    c.eax = c.eax + c.edx;
    Push(c, c.edi);
    c.edi = c.eax;
    if (uint32_t(R16(c.edi + 0x20u)) != 0x0u) {
        c.eax = 0u;
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));
        c.edi = Pop(c);
        c.eax = c.eax & 0x1u;
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x24u);
    if (c.eax == 0) {
        CallAt(c, 0x002BFB90, 0x002C3ABF);
    }
    c.edi = R32(c.edi + 0x24u);
    if (c.edi != 0) {
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));
        SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);
        c.eax = (c.eax & 0xFF);
        c.edi = Pop(c);
        return Ret(c);
    }
    SetLow8(c.eax, 0u);
    c.eax = (c.eax & 0xFF);
    c.edi = Pop(c);
    return Ret(c);
}

// AnimData_GetName (002C4290): an animation's (eax in the list ecx) name (+0xC of its data, loaded first when
// needed), or the defaults 0x832A60 and 0x832AEC (in: EAX, ECX)
void AnimData_GetName(X86Context& c) {
    uint32_t ua = 0;
    if (c.eax >= R32(c.ecx + 0x4u)) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x8u);
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));
    c.eax = c.eax + c.edx;
    Push(c, c.edi);
    c.edi = c.eax;
    if (uint32_t(R16(c.edi + 0x20u)) != 0x0u) {
        c.eax = 0x832A60u;
        c.edi = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.edi + 0x24u);
    if (c.eax == 0) {
        CallAt(c, 0x002BFB90, 0x002C42BC);
    }
    c.edi = R32(c.edi + 0x24u);
    ua = c.edi;
    c.eax = c.edi + 0xCu;
    if (ua == 0) {
        c.eax = 0x832AECu;
    }
    c.edi = Pop(c);
    return Ret(c);
}

// AnimData_GetRate (002C42D0): an animation's (eax in the list ecx) rate (+0x38 of its data, loaded first when
// needed), or 1.0 (in: EAX, ECX)
void AnimData_GetRate(X86Context& c) {
    if (c.eax >= R32(c.ecx + 0x4u)) {
        c.eax = 0u;
    }
    c.edx = R32(c.ecx + 0x8u);
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));
    c.eax = c.eax + c.edx;
    Push(c, c.edi);
    c.edi = c.eax;
    c.eax = R32(c.edi + 0x24u);
    if (c.eax == 0) {
        CallAt(c, 0x002BFB90, 0x002C42EE);
    }
    c.edi = R32(c.edi + 0x24u);
    if (c.edi != 0) {
        LoadSS(c, 0, R32(c.edi + 0x38u));
        c.edi = Pop(c);
        return Ret(c);
    }
    LoadSS(c, 0, R32(0x83EB20u));
    c.edi = Pop(c);
    return Ret(c);
}

// AnimTree_ClearNode (002C9A80): AnimTree_ClearNode_r of eax from 0
void AnimTree_ClearNode(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x002C3AE0, 0x002C9A88);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}

// Cbuf_AddText_832B98 (002C9DC0): the command text 0x832B98 added (Cbuf_AddText)
void Cbuf_AddText_832B98(X86Context& c) {
    c.eax = 0x832B98u;
    return Jump(c, 0x002AABB0);
}

// Cbuf_AddText_832BB8 (002C9DD0): the command text 0x832BB8 added (Cbuf_AddText)
void Cbuf_AddText_832BB8(X86Context& c) {
    c.eax = 0x832BB8u;
    return Jump(c, 0x002AABB0);
}

// AnimTree_QueueClear987874 (002CEDA0): ecx added to the clear list at 0x987874, then on to AnimTree_FlushClearLists
// (in: ECX)
void AnimTree_QueueClear987874(X86Context& c) {
    c.eax = R32(0x987874u);
    W32(c.eax * 4 + 0x987878u, c.ecx);
    W32(0x987874u, R32(0x987874u) + 1u);
    return Jump(c, 0x002CED30);
}

// AnimTree_QueueClear987070 (002CEDC0): ecx added to the clear list at 0x987070, then on to AnimTree_FlushClearLists
// (in: ECX)
void AnimTree_QueueClear987070(X86Context& c) {
    c.eax = R32(0x987070u);
    W32(c.eax * 4 + 0x987074u, c.ecx);
    W32(0x987070u, R32(0x987070u) + 1u);
    return Jump(c, 0x002CED30);
}

// AnimTree_SetGoalWeightAlone (002CF4E0): the time (0 when below 0x83EB4C), the node's siblings' goal weights
// cleared (AnimTree_ClearSiblingGoalWeights) and its own set (AnimTree_SetGoalWeight) (in: EDI)
void AnimTree_SetGoalWeightAlone(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB4Cu));
    LoadSS(c, 2, R32(c.esp + 0x4u));
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {
        c.xmm[2] = X86Xmm{};
        W32(c.esp + 0x4u, c.xmm[2].u[0]);
    }
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.ebx);
    CallAt(c, 0x002C3BD0, 0x002CF509);
    c.eax = R32(c.esp + 0x28u);
    c.ecx = R32(c.esp + 0x24u);
    c.edx = R32(c.esp + 0x20u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x20u);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x1Cu);
    Push(c, c.edx);
    Push(c, c.eax);
    Push(c, c.esi);
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.eax = c.edi;
    CallAt(c, 0x002CF090, 0x002CF52B);
    c.esp = c.esp + 0x28u;
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002BE710) { decomp::AnimTree_MarkSyncAll(ctx); }
namespace decomp::exact {
// Model_RelocatePointers (002C0C10): a model's (eax) offsets at +0x10, +0x14, +0x18 and +0x1C made pointers by
// adding its base; a kind 9 kept at esi+0x194 and set up (0x2C0B80) (in: EAX, ECX)
static void Model_RelocatePointers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0x10u);  // 002C0C10 mov edx, [eax+0x10]
    Push(c, c.esi);  // 002C0C13 push esi
    c.esi = c.ecx;  // 002C0C14 mov esi, ecx
    W32(c.eax + 0x14u, R32(c.eax + 0x14u) + c.eax);  // 002C0C16 add [eax+0x14], eax
    c.ecx = R32(c.eax + 0x18u);  // 002C0C19 mov ecx, [eax+0x18]
    c.edx = c.edx + c.eax;  // 002C0C1C add edx, eax
    c.ecx = c.ecx + c.eax;  // 002C0C1E add ecx, eax
    W32(c.eax + 0x10u, c.edx);  // 002C0C20 mov [eax+0x10], edx
    c.edx = R32(c.eax + 0x1Cu);  // 002C0C23 mov edx, [eax+0x1C]
    W32(c.eax + 0x18u, c.ecx);  // 002C0C26 mov [eax+0x18], ecx
    c.ecx = R32(c.eax);  // 002C0C29 mov ecx, [eax]
    c.edx = c.edx + c.eax;  // 002C0C2B add edx, eax
    ua = c.ecx; ub = 0x9u;
    W32(c.eax + 0x1Cu, c.edx);  // 002C0C30 mov [eax+0x1C], edx
    if (ua == ub) {  // 002C0C33 jnz 0x002C0C40
        W32(c.esi + 0x194u, c.eax);  // 002C0C35 mov [esi+0x194], eax
        CallAt(c, 0x002C0B80, 0x002C0C40);  // 002C0C3B call 0x002C0B80
    }
    c.esi = Pop(c);  // 002C0C40 pop esi
    return Ret(c);  // 002C0C41 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C0C10) { decomp::exact::Model_RelocatePointers(ctx); }
DECOMP_FUNC(002C3A90) { decomp::AnimData_GetLooping(ctx); }
DECOMP_FUNC(002C4290) { decomp::AnimData_GetName(ctx); }
DECOMP_FUNC(002C42D0) { decomp::AnimData_GetRate(ctx); }
DECOMP_FUNC(002C9A80) { decomp::AnimTree_ClearNode(ctx); }
DECOMP_FUNC(002C9DC0) { decomp::Cbuf_AddText_832B98(ctx); }
DECOMP_FUNC(002C9DD0) { decomp::Cbuf_AddText_832BB8(ctx); }
DECOMP_FUNC(002CEDA0) { decomp::AnimTree_QueueClear987874(ctx); }
DECOMP_FUNC(002CEDC0) { decomp::AnimTree_QueueClear987070(ctx); }
DECOMP_FUNC(002CF4E0) { decomp::AnimTree_SetGoalWeightAlone(ctx); }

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

// XAnim_CloneParts (00238190): a 0x34-byte copy of the argument made (0x42C10), its +0x2C and +0x30 cleared and its
// table (8 bytes a part, +2 parts) copied (Z_MallocDebug, Com_MemcpyPrefetch); returned
void XAnim_CloneParts(X86Context& c) {
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0x34u);
    CallAt(c, 0x00042C10, 0x0023819F);
    c.ebx = c.eax;
    c.eax = 0u;
    c.ecx = 0xDu;
    c.esi = c.ebp;
    c.edi = c.ebx;
    x86_rep_movs(c, kernel::g_base, 4);
    W32(c.ebx + 0x2Cu, c.eax);
    W32(c.ebx + 0x30u, c.eax);
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x2u)))));
    Push(c, 0xF7u);
    Push(c, 0x83C5B0u);
    c.eax = c.eax << 3u;
    Push(c, 0x83534Cu);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x002381D0);
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebx + 0x2u)))));
    c.ecx = c.ecx << 3u;
    W32(c.ebx + 0x24u, c.eax);
    c.edx = R32(c.ebp + 0x24u);
    Push(c, c.ecx);
    Push(c, c.edx);
    Push(c, c.eax);
    CallAt(c, 0x00293AB0, 0x002381E5);
    c.esp = c.esp + 0x20u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.eax = c.ebx;
    c.ebx = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(00238190) { decomp::XAnim_CloneParts(ctx); }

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

// ScrHandles_Free (002FC340): ecx a holder: a handle given back to its 256-slot table (+0x30, 0x14850) unless 0
void ScrHandles_Free(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002FC340 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 002FC346 jz 0x002FC355
        Push(c, c.esi);  // 002FC348 push esi
        c.esi = c.ecx;  // 002FC349 mov esi, ecx
        Push(c, c.eax);  // 002FC34B push eax
        c.esi = c.esi + 0x30u;  // 002FC34C add esi, 0x30
        CallAt(c, 0x00014850, 0x002FC354);  // 002FC34F call 0x00014850
        c.esi = Pop(c);  // 002FC354 pop esi
    }
    return Ret(c, 0x4);  // 002FC355 ret 0x04
}

// ScrHandles_FreeOf (002FC360): ecx a holder, edi an object: the object's handle (+0x14) given back to the table (+0x30) and cleared
void ScrHandles_FreeOf(X86Context& c) {
    c.eax = R32(c.edi + 0x14u);  // 002FC360 mov eax, [edi+0x14]
    if (c.eax != 0) {  // 002FC365 jz 0x002FC37B
        Push(c, c.esi);  // 002FC367 push esi
        c.esi = c.ecx;  // 002FC368 mov esi, ecx
        Push(c, c.eax);  // 002FC36A push eax
        c.esi = c.esi + 0x30u;  // 002FC36B add esi, 0x30
        CallAt(c, 0x00014850, 0x002FC373);  // 002FC36E call 0x00014850
        W32(c.edi + 0x14u, 0x0u);  // 002FC373 mov dword ptr [edi+0x14], 0x00
        c.esi = Pop(c);  // 002FC37A pop esi
    }
    return Ret(c);  // 002FC37B ret
}

// ScrHandles_Alloc (002FC380): esi a holder, edi an object: a handle taken from the table (+0x30, 0x147e0), the object stored at its slot (+0x50) and the handle written to the object (+0x14) and the out argument
void ScrHandles_Alloc(X86Context& c) {
    Push(c, c.ebx);  // 002FC380 push ebx
    Push(c, c.ebp);  // 002FC381 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002FC382 mov ebp, [esp+0x0C]
    c.eax = c.esi + 0x30u;  // 002FC386 lea eax, [esi+0x30]
    c.ebx = c.esp + 0xCu;  // 002FC389 lea ebx, [esp+0x0C]
    CallAt(c, 0x000147E0, 0x002FC392);  // 002FC38D call 0x000147E0
    c.ecx = R32(c.eax);  // 002FC392 mov ecx, [eax]
    c.eax = c.ecx;  // 002FC394 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 002FC396 and eax, 0xFF
    if (int32_t(c.eax) < int32_t(0x100u)) {  // 002FC3A0 jnl 0x002FC3A6
        W32(c.esi + c.eax * 8 + 0x50u, c.edi);  // 002FC3A2 mov [esi+eax*8+0x50], edi
    }
    W32(c.edi + 0x14u, c.ecx);  // 002FC3A6 mov [edi+0x14], ecx
    W32(c.ebp, c.ecx);  // 002FC3A9 mov [ebp], ecx
    c.eax = c.ebp;  // 002FC3AC mov eax, ebp
    c.ebp = Pop(c);  // 002FC3AE pop ebp
    c.ebx = Pop(c);  // 002FC3AF pop ebx
    return Ret(c, 0x4);  // 002FC3B0 ret 0x04
}

// ScrThread_LinkWaiter (002FC400): eax a thread: flags +0x10 or 0x212 and the waiter node (argument +4) appended to its list (+0x20, count +0x18)
void ScrThread_LinkWaiter(X86Context& c) {
    c.edx = R32(c.eax + 0x10u);  // 002FC400 mov edx, [eax+0x10]
    c.edx = c.edx | 0x2u;  // 002FC403 or edx, 0x02
    W32(c.eax + 0x10u, c.edx);  // 002FC406 mov [eax+0x10], edx
    c.ecx = c.edx;  // 002FC409 mov ecx, edx
    c.ecx = c.ecx | 0x10u;  // 002FC40B or ecx, 0x10
    W32(c.eax + 0x10u, c.ecx);  // 002FC40E mov [eax+0x10], ecx
    c.edx = c.ecx;  // 002FC411 mov edx, ecx
    c.ecx = R32(c.esp + 0x4u);  // 002FC413 mov ecx, [esp+0x04]
    c.edx = c.edx | 0x200u;  // 002FC417 or edx, 0x200
    W32(c.eax + 0x10u, c.edx);  // 002FC41D mov [eax+0x10], edx
    c.ecx = c.ecx + 0x4u;  // 002FC420 add ecx, 0x04
    c.edx = c.eax + 0x20u;  // 002FC423 lea edx, [eax+0x20]
    W32(c.ecx, c.edx);  // 002FC426 mov [ecx], edx
    c.edx = R32(c.eax + 0x24u);  // 002FC428 mov edx, [eax+0x24]
    W32(c.ecx + 0x4u, c.edx);  // 002FC42B mov [ecx+0x04], edx
    W32(c.edx, c.ecx);  // 002FC42E mov [edx], ecx
    W32(c.eax + 0x24u, c.ecx);  // 002FC430 mov [eax+0x24], ecx
    W32(c.eax + 0x18u, R32(c.eax + 0x18u) + 1u);  // 002FC433 inc [eax+0x18]
    return Ret(c, 0x4);  // 002FC436 ret 0x04
}

// ScrThread_Init (002FC5F0): eax a thread: its fields cleared, ecx and edx stored (+0x8, +0xc), its waiter list emptied and flags 1 (or 0x401 when the argument byte is set)
void ScrThread_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002FC5F0 push ebx
    c.ebx = 0u;  // 002FC5F1 xor ebx, ebx
    W32(c.eax, c.ebx);  // 002FC5F3 mov [eax], ebx
    W32(c.eax + 0x4u, c.ebx);  // 002FC5F5 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ecx);  // 002FC5F8 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 002FC5FB mov [eax+0x0C], edx
    W32(c.eax + 0x10u, c.ebx);  // 002FC5FE mov [eax+0x10], ebx
    W32(c.eax + 0x14u, c.ebx);  // 002FC601 mov [eax+0x14], ebx
    W32(c.eax + 0x20u, c.ebx);  // 002FC604 mov [eax+0x20], ebx
    W32(c.eax + 0x18u, c.ebx);  // 002FC607 mov [eax+0x18], ebx
    c.ecx = c.eax + 0x20u;  // 002FC60A lea ecx, [eax+0x20]
    W32(c.eax + 0x1Cu, c.ecx);  // 002FC60D mov [eax+0x1C], ecx
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002FC610 mov cl, byte ptr [esp+0x08]
    c.edx = c.eax + 0x1Cu;  // 002FC614 lea edx, [eax+0x1C]
    W32(c.eax + 0x24u, c.edx);  // 002FC617 mov [eax+0x24], edx
    W32(c.eax + 0x2Cu, c.ebx);  // 002FC61A mov [eax+0x2C], ebx
    W32(c.eax + 0x30u, c.ebx);  // 002FC61D mov [eax+0x30], ebx
    c.edx = R32(c.eax + 0x10u);  // 002FC620 mov edx, [eax+0x10]
    c.edx = c.edx | 0x1u;  // 002FC623 or edx, 0x01
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    W32(c.eax + 0x10u, c.edx);  // 002FC628 mov [eax+0x10], edx
    c.ebx = Pop(c);  // 002FC62B pop ebx
    if (ua != ub) {  // 002FC62C jz 0x002FC639
        c.ecx = c.edx;  // 002FC62E mov ecx, edx
        c.ecx = c.ecx | 0x400u;  // 002FC630 or ecx, 0x400
        W32(c.eax + 0x10u, c.ecx);  // 002FC636 mov [eax+0x10], ecx
    }
    return Ret(c, 0x4);  // 002FC639 ret 0x04
}

// AnimTree_FreeAllNotetracks (002FC640): the notetracks of every anim tree from 1 below [0x927098] freed (AnimTree_FreeNotetracks)
void AnimTree_FreeAllNotetracks(X86Context& c) {
    c.eax = R32(0x927098u);  // 002FC640 mov eax, [0x00927098]
    Push(c, c.esi);  // 002FC645 push esi
    c.esi = 0x1u;  // 002FC646 mov esi, 0x01
    if (int32_t(c.eax) <= int32_t(c.esi)) goto loc_002FC661;  // 002FC64D jle 0x002FC661
loc_002FC650:
    c.eax = c.esi;  // 002FC650 mov eax, esi
    CallAt(c, 0x002F6840, 0x002FC657);  // 002FC652 call 0x002F6840
    c.eax = R32(0x927098u);  // 002FC657 mov eax, [0x00927098]
    c.esi = c.esi + 1u;  // 002FC65C inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002FC650;  // 002FC65F jl 0x002FC650
loc_002FC661:
    c.esi = Pop(c);  // 002FC661 pop esi
    return Ret(c);  // 002FC662 ret
}

// Model_GetBoneCountByName (003022E0): a model name: its model (0x241f40) and XModel_GetBoneCount (jumped to)
void Model_GetBoneCountByName(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 003022E0 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 003022E4 mov eax, [eax]
    if (c.eax != 0) {  // 003022E8 jz 0x003022EF
        c.eax = c.eax + 0x6u;  // 003022EA add eax, 0x06
        goto loc_003022F1;  // 003022ED jmp 0x003022F1
    }
    c.eax = 0u;  // 003022EF xor eax, eax
loc_003022F1:
    c.ecx = R32(0x95F638u);  // 003022F1 mov ecx, [0x0095F638]
    c.edx = R32(c.ecx + 0x34u);  // 003022F7 mov edx, [ecx+0x34]
    Push(c, c.edx);  // 003022FA push edx
    c.edx = R32(0x95F6ACu);  // 003022FB mov edx, [0x0095F6AC]
    c.ecx = c.esp + 0x8u;  // 00302301 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00302305 push ecx
    Push(c, c.edx);  // 00302306 push edx
    CallAt(c, 0x00241F40, 0x0030230C);  // 00302307 call 0x00241F40
    c.eax = R32(c.esp + 0x4u);  // 0030230C mov eax, [esp+0x04]
    W32(c.esp + 0x4u, c.eax);  // 00302310 mov [esp+0x04], eax
    return Jump(c, 0x0023B1E0);  // 00302314 jmp 0x0023B1E0
}
}  // namespace
DECOMP_FUNC(002FC340) { decomp::ScrHandles_Free(ctx); }
DECOMP_FUNC(002FC360) { decomp::ScrHandles_FreeOf(ctx); }
DECOMP_FUNC(002FC380) { decomp::ScrHandles_Alloc(ctx); }
DECOMP_FUNC(002FC400) { decomp::ScrThread_LinkWaiter(ctx); }
DECOMP_FUNC(002FC5F0) { decomp::ScrThread_Init(ctx); }
DECOMP_FUNC(002FC640) { decomp::AnimTree_FreeAllNotetracks(ctx); }
DECOMP_FUNC(003022E0) { decomp::Model_GetBoneCountByName(ctx); }

// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: the entity physics state init.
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

// G_InitEntityPhysics (002CEB50): initialises an entity's physics state block (eax): zeroes, the default axes and the four default words (0x82E290)
void G_InitEntityPhysics(X86Context& c) {
    Push(c, c.ebp);  // 002CEB50 push ebp
    c.ebp = c.esp;  // 002CEB51 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CEB53 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 002CEB56 sub esp, 0x1C
    Push(c, c.esi);  // 002CEB59 push esi
    c.xmm[0] = X86Xmm{};  // 002CEB5A xorps xmm0, xmm0
    c.ecx = 0u;  // 002CEB5D xor ecx, ecx
    W32(c.eax, c.ecx);  // 002CEB5F mov [eax], ecx
    W32(c.eax + 0x4u, c.ecx);  // 002CEB61 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 002CEB64 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.ecx);  // 002CEB67 mov [eax+0x0C], ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002CEB6A movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002CEB70 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002CEB76 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002CEB7C movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002CEB82 movaps xmm1, [esp+0x10]
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002CEB87 movaps [eax+0x10], xmm1
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002CEB8B movaps [eax+0x20], xmm1
    { uint32_t ea = (uint32_t)(c.eax + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002CEB8F movaps [eax+0x30], xmm1
    { uint32_t ea = (uint32_t)(c.eax + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002CEB93 movaps [eax+0x40], xmm1
    W32(c.eax + 0x64u, c.ecx);  // 002CEB97 mov [eax+0x64], ecx
    { uint32_t ea = (uint32_t)(c.eax + 0x70u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002CEB9A movaps [eax+0x70], xmm1
    { uint32_t ea = (uint32_t)(c.eax + 0x80u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002CEB9E movaps [eax+0x80], xmm1
    { uint32_t ea = (uint32_t)(0x82E140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002CEBA5 movaps xmm1, [0x0082E140]
    c.xmm[2] = c.xmm[1];  // 002CEBAC movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002CEBAF shufps xmm2, xmm1, 0x00
    { uint32_t ea = (uint32_t)(0x82E160u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002CEBB3 movaps xmm1, [0x0082E160]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002CEBBA mulps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.eax + 0x90u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002CEBBD movups [eax+0x90], xmm1
    { uint32_t ea = (uint32_t)(0x82E140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002CEBC4 movaps xmm1, [0x0082E140]
    c.xmm[2] = c.xmm[1];  // 002CEBCB movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002CEBCE shufps xmm2, xmm1, 0x00
    { uint32_t ea = (uint32_t)(0x82E170u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002CEBD2 movaps xmm1, [0x0082E170]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002CEBD9 mulps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002CEBDC movaps [esp+0x10], xmm1
    c.esi = R32(c.esp + 0x10u);  // 002CEBE1 mov esi, [esp+0x10]
    c.edx = c.eax + 0xA0u;  // 002CEBE5 lea edx, [eax+0xA0]
    W32(c.edx, c.esi);  // 002CEBEB mov [edx], esi
    c.esi = R32(c.esp + 0x14u);  // 002CEBED mov esi, [esp+0x14]
    W32(c.edx + 0x4u, c.esi);  // 002CEBF1 mov [edx+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 002CEBF4 mov esi, [esp+0x18]
    W32(c.edx + 0x8u, c.esi);  // 002CEBF8 mov [edx+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 002CEBFB mov esi, [esp+0x1C]
    W32(c.edx + 0xCu, c.esi);  // 002CEBFF mov [edx+0x0C], esi
    { uint32_t ea = (uint32_t)(0x82E140u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002CEC02 movaps xmm1, [0x0082E140]
    c.xmm[2] = c.xmm[1];  // 002CEC09 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002CEC0C shufps xmm2, xmm1, 0x00
    { uint32_t ea = (uint32_t)(0x82E180u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002CEC10 movaps xmm1, [0x0082E180]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002CEC17 mulps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002CEC1A movaps [esp+0x10], xmm1
    c.esi = R32(c.esp + 0x10u);  // 002CEC1F mov esi, [esp+0x10]
    c.edx = c.eax + 0xB0u;  // 002CEC23 lea edx, [eax+0xB0]
    W32(c.edx, c.esi);  // 002CEC29 mov [edx], esi
    c.esi = R32(c.esp + 0x14u);  // 002CEC2B mov esi, [esp+0x14]
    W32(c.edx + 0x4u, c.esi);  // 002CEC2F mov [edx+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 002CEC32 mov esi, [esp+0x18]
    W32(c.edx + 0x8u, c.esi);  // 002CEC36 mov [edx+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 002CEC39 mov esi, [esp+0x1C]
    W32(c.edx + 0xCu, c.esi);  // 002CEC3D mov [edx+0x0C], esi
    c.esi = R32(0x82E290u);  // 002CEC40 mov esi, [0x0082E290]
    c.edx = c.eax + 0xC0u;  // 002CEC46 lea edx, [eax+0xC0]
    W32(c.edx, c.esi);  // 002CEC4C mov [edx], esi
    c.esi = R32(0x82E294u);  // 002CEC4E mov esi, [0x0082E294]
    W32(c.edx + 0x4u, c.esi);  // 002CEC54 mov [edx+0x04], esi
    c.esi = R32(0x82E298u);  // 002CEC57 mov esi, [0x0082E298]
    W32(c.edx + 0x8u, c.esi);  // 002CEC5D mov [edx+0x08], esi
    c.esi = R32(0x82E29Cu);  // 002CEC60 mov esi, [0x0082E29C]
    W32(c.edx + 0xCu, c.esi);  // 002CEC66 mov [edx+0x0C], esi
    W32(c.eax + 0xD0u, c.ecx);  // 002CEC69 mov [eax+0xD0], ecx
    W32(c.eax + 0xD4u, c.ecx);  // 002CEC6F mov [eax+0xD4], ecx
    W32(c.eax + 0xD8u, c.ecx);  // 002CEC75 mov [eax+0xD8], ecx
    W32(c.eax + 0xDCu, c.ecx);  // 002CEC7B mov [eax+0xDC], ecx
    W32(c.eax + 0xE0u, c.ecx);  // 002CEC81 mov [eax+0xE0], ecx
    W32(c.eax + 0xE4u, c.ecx);  // 002CEC87 mov [eax+0xE4], ecx
    W32(c.eax + 0x128u, c.ecx);  // 002CEC8D mov [eax+0x128], ecx
    W32(c.eax + 0x12Cu, c.ecx);  // 002CEC93 mov [eax+0x12C], ecx
    W32(c.eax + 0x130u, c.ecx);  // 002CEC99 mov [eax+0x130], ecx
    W32(c.eax + 0x134u, c.ecx);  // 002CEC9F mov [eax+0x134], ecx
    W32(c.eax + 0xE8u, c.ecx);  // 002CECA5 mov [eax+0xE8], ecx
    W32(c.eax + 0xECu, c.ecx);  // 002CECAB mov [eax+0xEC], ecx
    W32(c.eax + 0xF0u, c.ecx);  // 002CECB1 mov [eax+0xF0], ecx
    W32(c.eax + 0xF4u, c.ecx);  // 002CECB7 mov [eax+0xF4], ecx
    W32(c.eax + 0xF8u, c.ecx);  // 002CECBD mov [eax+0xF8], ecx
    W32(c.eax + 0xFCu, c.ecx);  // 002CECC3 mov [eax+0xFC], ecx
    W32(c.eax + 0x100u, c.ecx);  // 002CECC9 mov [eax+0x100], ecx
    W32(c.eax + 0x104u, c.ecx);  // 002CECCF mov [eax+0x104], ecx
    W32(c.eax + 0x108u, c.ecx);  // 002CECD5 mov [eax+0x108], ecx
    W32(c.eax + 0x10Cu, c.ecx);  // 002CECDB mov [eax+0x10C], ecx
    W32(c.eax + 0x110u, c.ecx);  // 002CECE1 mov [eax+0x110], ecx
    W32(c.eax + 0x114u, c.ecx);  // 002CECE7 mov [eax+0x114], ecx
    W32(c.eax + 0x118u, c.ecx);  // 002CECED mov [eax+0x118], ecx
    W32(c.eax + 0x11Cu, c.ecx);  // 002CECF3 mov [eax+0x11C], ecx
    W32(c.eax + 0x120u, c.ecx);  // 002CECF9 mov [eax+0x120], ecx
    W32(c.eax + 0x124u, c.ecx);  // 002CECFF mov [eax+0x124], ecx
    W32(c.eax + 0x13Cu, c.xmm[0].u[0]);  // 002CED05 movss [eax+0x13C], xmm0
    W32(c.eax + 0x138u, c.xmm[0].u[0]);  // 002CED0D movss [eax+0x138], xmm0
    W32(c.eax + 0x144u, c.xmm[0].u[0]);  // 002CED15 movss [eax+0x144], xmm0
    W32(c.eax + 0x140u, c.xmm[0].u[0]);  // 002CED1D movss [eax+0x140], xmm0
    c.esi = Pop(c);  // 002CED25 pop esi
    c.esp = c.ebp;  // 002CED26 mov esp, ebp
    c.ebp = Pop(c);  // 002CED28 pop ebp
    return Ret(c);  // 002CED29 ret
}
}  // namespace decomp

DECOMP_FUNC(002CEB50) { decomp::G_InitEntityPhysics(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: matrix orthonormalising.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r5.h, autotest.py).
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

// Matrix_Orthonormalize (002CEDE0): orthonormalises a matrix's axes
void Matrix_Orthonormalize(X86Context& c) {
    Push(c, c.ebp);  // 002CEDE0 push ebp
    c.ebp = c.esp;  // 002CEDE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CEDE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 002CEDE6 sub esp, 0x2C
    Push(c, c.esi);  // 002CEDE9 push esi
    c.eax = c.ecx;  // 002CEDEA mov eax, ecx
    c.edx = R32(c.eax);  // 002CEDEC mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 002CEDEE mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 002CEDF2 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002CEDF5 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 002CEDF9 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002CEDFC mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 002CEDFF mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.edx);  // 002CEE03 mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002CEE07 movaps xmm1, [esp+0x10]
    c.xmm[0] = c.xmm[1];  // 002CEE0C movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002CEE0F mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002CEE12 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002CEE15 movaps xmm3, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002CEE18 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[3], b = c.xmm[0]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 002CEE1C shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[3].f[0];  // 002CEE20 addss xmm0, xmm3
    c.xmm[3] = X86Xmm{};  // 002CEE24 xorps xmm3, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002CEE27 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002CEE2B movaps [esp+0x10], xmm0
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 002CEE30 movss xmm2, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[3].f[0]));  // 002CEE39 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002CEE3D jnp 0x002CEE8D
        { uint32_t ea = (uint32_t)(0x82E620u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002CEE3F movaps xmm2, [0x0082E620]
        { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002CEE46 movaps xmm4, [0x0082E670]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 002CEE4D andnps xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002CEE50 movaps [esp+0x10], xmm2
        { float a = c.xmm[0].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 002CEE55 rsqrtss xmm0, xmm2
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002CEE59 movss [esp+0x10], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002CEE5F movaps xmm0, [esp+0x10]
        c.xmm[5] = c.xmm[0];  // 002CEE64 movaps xmm5, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[0].f[0];  // 002CEE67 mulss xmm5, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] * c.xmm[2].f[0];  // 002CEE6B mulss xmm5, xmm2
        { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002CEE6F movaps xmm2, [0x0082E660]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 002CEE76 subss xmm2, xmm5
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002CEE7A mulss xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[4].f[0];  // 002CEE7E mulss xmm2, xmm4
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002CEE82 movaps [esp+0x20], xmm2
        c.eax = c.esp + 0x20u;  // 002CEE87 lea eax, [esp+0x20]
        goto loc_002CEE92;  // 002CEE8B jmp 0x002CEE92
    }
    c.eax = 0x82E6A0u;  // 002CEE8D mov eax, 0x82E6A0
loc_002CEE92:
    c.edx = R32(c.eax);  // 002CEE92 mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 002CEE94 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 002CEE98 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002CEE9B mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 002CEE9F mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002CEEA2 mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 002CEEA5 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.edx);  // 002CEEA9 mov [esp+0x18], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002CEEAD movaps xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 002CEEB2 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002CEEB5 shufps xmm2, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002CEEB9 mulps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002CEEBC movaps [ecx], xmm1
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002CEEBF movaps xmm0, [ecx+0x10]
    c.xmm[2] = c.xmm[1];  // 002CEEC3 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 002CEEC6 shufps xmm2, xmm1, 0xC9
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002CEECA mulps xmm2, xmm0
    c.xmm[4] = c.xmm[2];  // 002CEECD movaps xmm4, xmm2
    c.xmm[2] = c.xmm[0];  // 002CEED0 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 002CEED3 shufps xmm2, xmm0, 0xC9
    c.xmm[0] = c.xmm[1];  // 002CEED7 movaps xmm0, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002CEEDA mulps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 002CEEDD movaps xmm2, xmm0
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 002CEEE0 subps xmm2, xmm4
    { X86Xmm a = c.xmm[2], b = c.xmm[2]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 002CEEE3 shufps xmm2, xmm2, 0xC9
    c.xmm[0] = c.xmm[2];  // 002CEEE7 movaps xmm0, xmm2
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002CEEEA mulps xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 002CEEED movaps xmm4, xmm0
    c.xmm[5] = c.xmm[0];  // 002CEEF0 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[2]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[2]; c.xmm[4].u[3] = b.u[2]; }  // 002CEEF3 shufps xmm4, xmm0, 0xAA
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 002CEEF7 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[5].f[0];  // 002CEEFB addss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002CEEFF addss xmm0, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002CEF03 movaps [esp+0x20], xmm0
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 002CEF08 movss xmm4, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], c.xmm[3].f[0]));  // 002CEF11 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002CEF15 jnp 0x002CEF65
        { uint32_t ea = (uint32_t)(0x82E620u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002CEF17 movaps xmm4, [0x0082E620]
        { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[5] = kernel::G<X86Xmm>(ea); }  // 002CEF1E movaps xmm5, [0x0082E670]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = ~a & b; } }  // 002CEF25 andnps xmm4, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 002CEF28 movaps [esp+0x10], xmm4
        { float a = c.xmm[0].f[0], b = c.xmm[4].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 002CEF2D rsqrtss xmm0, xmm4
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002CEF31 movss [esp+0x10], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002CEF37 movaps xmm0, [esp+0x10]
        c.xmm[6] = c.xmm[0];  // 002CEF3C movaps xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[0].f[0];  // 002CEF3F mulss xmm6, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] * c.xmm[4].f[0];  // 002CEF43 mulss xmm6, xmm4
        { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 002CEF47 movaps xmm4, [0x0082E660]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[6].f[0];  // 002CEF4E subss xmm4, xmm6
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002CEF52 mulss xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[5].f[0];  // 002CEF56 mulss xmm4, xmm5
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[4]; }  // 002CEF5A movaps [esp+0x20], xmm4
        c.eax = c.esp + 0x20u;  // 002CEF5F lea eax, [esp+0x20]
        goto loc_002CEF6A;  // 002CEF63 jmp 0x002CEF6A
    }
    c.eax = 0x82E6A0u;  // 002CEF65 mov eax, 0x82E6A0
loc_002CEF6A:
    c.edx = R32(c.eax);  // 002CEF6A mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 002CEF6C mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 002CEF70 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002CEF73 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 002CEF77 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002CEF7A mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002CEF7D mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 002CEF81 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002CEF85 movaps xmm0, [esp+0x10]
    c.xmm[4] = c.xmm[0];  // 002CEF8A movaps xmm4, xmm0
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[0]; c.xmm[4].u[1] = a.u[0]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[0]; }  // 002CEF8D shufps xmm4, xmm0, 0x00
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002CEF91 mulps xmm2, xmm4
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002CEF94 movaps [esp+0x10], xmm2
    c.esi = R32(c.esp + 0x10u);  // 002CEF99 mov esi, [esp+0x10]
    c.eax = c.ecx + 0x20u;  // 002CEF9D lea eax, [ecx+0x20]
    c.edx = c.eax;  // 002CEFA0 mov edx, eax
    W32(c.edx, c.esi);  // 002CEFA2 mov [edx], esi
    c.esi = R32(c.esp + 0x14u);  // 002CEFA4 mov esi, [esp+0x14]
    W32(c.edx + 0x4u, c.esi);  // 002CEFA8 mov [edx+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 002CEFAB mov esi, [esp+0x18]
    W32(c.edx + 0x8u, c.esi);  // 002CEFAF mov [edx+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 002CEFB2 mov esi, [esp+0x1C]
    W32(c.edx + 0xCu, c.esi);  // 002CEFB6 mov [edx+0x0C], esi
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002CEFB9 movaps xmm0, [eax]
    c.xmm[2] = c.xmm[0];  // 002CEFBC movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[3]; }  // 002CEFBF shufps xmm2, xmm0, 0xC9
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 002CEFC3 mulps xmm2, xmm1
    c.xmm[4] = c.xmm[1];  // 002CEFC6 movaps xmm4, xmm1
    { X86Xmm a = c.xmm[4], b = c.xmm[1]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[2]; c.xmm[4].u[2] = b.u[0]; c.xmm[4].u[3] = b.u[3]; }  // 002CEFC9 shufps xmm4, xmm1, 0xC9
    { X86Xmm v = c.xmm[4]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002CEFCD mulps xmm0, xmm4
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 002CEFD0 subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 002CEFD3 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[3]; }  // 002CEFD6 shufps xmm1, xmm0, 0xC9
    c.xmm[0] = c.xmm[1];  // 002CEFDA movaps xmm0, xmm1
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 002CEFDD mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002CEFE0 movaps xmm2, xmm0
    c.xmm[4] = c.xmm[0];  // 002CEFE3 movaps xmm4, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 002CEFE6 shufps xmm2, xmm0, 0xAA
    { X86Xmm a = c.xmm[4], b = c.xmm[0]; c.xmm[4].u[0] = a.u[1]; c.xmm[4].u[1] = a.u[1]; c.xmm[4].u[2] = b.u[1]; c.xmm[4].u[3] = b.u[1]; }  // 002CEFEA shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[4].f[0];  // 002CEFEE addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 002CEFF2 addss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002CEFF6 movaps [esp+0x20], xmm0
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 002CEFFB movss xmm2, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[3].f[0]));  // 002CF004 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002CF008 jnp 0x002CF058
        { uint32_t ea = (uint32_t)(0x82E620u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002CF00A movaps xmm2, [0x0082E620]
        { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 002CF011 movaps xmm3, [0x0082E670]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[2].u[i], b = v.u[i]; c.xmm[2].u[i] = ~a & b; } }  // 002CF018 andnps xmm2, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002CF01B movaps [esp+0x10], xmm2
        { float a = c.xmm[0].f[0], b = c.xmm[2].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 002CF020 rsqrtss xmm0, xmm2
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002CF024 movss [esp+0x10], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002CF02A movaps xmm0, [esp+0x10]
        c.xmm[4] = c.xmm[0];  // 002CF02F movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[0].f[0];  // 002CF032 mulss xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] * c.xmm[2].f[0];  // 002CF036 mulss xmm4, xmm2
        { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002CF03A movaps xmm2, [0x0082E660]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 002CF041 subss xmm2, xmm4
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 002CF045 mulss xmm2, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[3].f[0];  // 002CF049 mulss xmm2, xmm3
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002CF04D movaps [esp+0x20], xmm2
        c.eax = c.esp + 0x20u;  // 002CF052 lea eax, [esp+0x20]
        goto loc_002CF05D;  // 002CF056 jmp 0x002CF05D
    }
    c.eax = 0x82E6A0u;  // 002CF058 mov eax, 0x82E6A0
loc_002CF05D:
    c.edx = R32(c.eax);  // 002CF05D mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 002CF05F mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x4u);  // 002CF063 mov edx, [eax+0x04]
    W32(c.esp + 0x14u, c.edx);  // 002CF066 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 002CF06A mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 002CF06D mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 002CF070 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 002CF074 mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002CF078 movaps xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 002CF07D movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = a.u[0]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 002CF080 shufps xmm2, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 002CF084 mulps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002CF087 movaps [ecx+0x10], xmm1
    c.esi = Pop(c);  // 002CF08B pop esi
    c.esp = c.ebp;  // 002CF08C mov esp, ebp
    c.ebp = Pop(c);  // 002CF08E pop ebp
    return Ret(c);  // 002CF08F ret
}
}  // namespace decomp

DECOMP_FUNC(002CEDE0) { decomp::Matrix_Orthonormalize(ctx); }

// ---- a3 round 7 ----
// Agent 3, round 7: game functions of 0x209000-0x373400 (Live and voice, streaming and file system, loading screens, menus, actors, doors, ragdolls, renderer and client init).
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n7.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Path_FindZoneBlockIndex (002C0C50): the index of a zone (found by name, Pak_FindZoneByName, from the second argument) among the path data blocks of the first argument's +0x194 (+0xc names at +0x18, an inline strcmp with the zone's name +0x20); -1 when the zone or the name is not found (ret 8)
void Path_FindZoneBlockIndex(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F640u);  // 002C0C50 mov eax, [0x0095F640]
    Push(c, c.eax);  // 002C0C55 push eax
    c.eax = R32(c.esp + 0xCu);  // 002C0C56 mov eax, [esp+0x0C]
    CallAt(c, 0x0028F5C0, 0x002C0C5F);  // 002C0C5A call 0x0028F5C0
    if (c.eax == 0) {  // 002C0C61 jnz 0x002C0C69
        c.eax = c.eax | 0xFFFFFFFFu;  // 002C0C63 or eax, 0xFFFFFFFF
        return Ret(c, 0x8);  // 002C0C66 ret 0x08
    }
    c.ecx = R32(c.esp + 0x4u);  // 002C0C69 mov ecx, [esp+0x04]
    c.ecx = R32(c.ecx + 0x194u);  // 002C0C6D mov ecx, [ecx+0x194]
    Push(c, c.ebx);  // 002C0C73 push ebx
    c.ebx = R32(c.ecx + 0xCu);  // 002C0C74 mov ebx, [ecx+0x0C]
    Push(c, c.ebp);  // 002C0C77 push ebp
    Push(c, c.esi);  // 002C0C78 push esi
    c.ebp = 0u;  // 002C0C79 xor ebp, ebp
    ua = c.ebx;
    Push(c, c.edi);  // 002C0C7D push edi
    if (int32_t(ua) <= 0) goto loc_002C0CCB;  // 002C0C7E jle 0x002C0CCB
    c.edx = R32(c.eax + 0x20u);  // 002C0C80 mov edx, [eax+0x20]
    c.edi = R32(c.ecx + 0x18u);  // 002C0C83 mov edi, [ecx+0x18]
    W32(c.esp + 0x18u, c.edx);  // 002C0C86 mov [esp+0x18], edx
    c.ebx = c.ebx;  // 002C0C8A lea ebx, [ebx]
loc_002C0C90:
    c.esi = R32(c.esp + 0x18u);  // 002C0C90 mov esi, [esp+0x18]
    c.ecx = R32(c.edi);  // 002C0C94 mov ecx, [edi]
loc_002C0C96:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 002C0C96 mov al, byte ptr [ecx]
    SetLow8(c.edx, (c.eax & 0xFF));  // 002C0C98 mov dl, al
    ua = (c.eax & 0xFF); ub = uint32_t(R8(c.esi));  // 002C0C9A cmp al, [esi]
    if (ua != ub) goto loc_002C0CBA;  // 002C0C9C jnz 0x002C0CBA
    if ((c.edx & 0xFF) != 0) {  // 002C0CA0 jz 0x002C0CB6
        SetLow8(c.eax, uint32_t(R8(c.ecx + 0x1u)));  // 002C0CA2 mov al, byte ptr [ecx+0x01]
        SetLow8(c.edx, (c.eax & 0xFF));  // 002C0CA5 mov dl, al
        ua = (c.eax & 0xFF); ub = uint32_t(R8(c.esi + 0x1u));  // 002C0CA7 cmp al, [esi+0x01]
        if (ua != ub) goto loc_002C0CBA;  // 002C0CAA jnz 0x002C0CBA
        c.ecx = c.ecx + 0x2u;  // 002C0CAC add ecx, 0x02
        c.esi = c.esi + 0x2u;  // 002C0CAF add esi, 0x02
        if ((c.edx & 0xFF) != 0) goto loc_002C0C96;  // 002C0CB4 jnz 0x002C0C96
    }
    c.ecx = 0u;  // 002C0CB6 xor ecx, ecx
    goto loc_002C0CBF;  // 002C0CB8 jmp 0x002C0CBF
loc_002C0CBA:
    c.ecx = (ua < ub) ? 0xFFFFFFFFu : 1u;  // 002C0CBA sbb ecx, ecx; 002C0CBC sbb ecx, 0xFFFFFFFF (the strcmp's -1 or 1)
loc_002C0CBF:
    if (c.ecx == 0) goto loc_002C0CD5;  // 002C0CC1 jz 0x002C0CD5
    c.ebp = c.ebp + 1u;  // 002C0CC3 inc ebp
    c.edi = c.edi + 0x4u;  // 002C0CC4 add edi, 0x04
    if (int32_t(c.ebp) < int32_t(c.ebx)) goto loc_002C0C90;  // 002C0CC9 jl 0x002C0C90
loc_002C0CCB:
    c.edi = Pop(c);  // 002C0CCB pop edi
    c.esi = Pop(c);  // 002C0CCC pop esi
    c.ebp = Pop(c);  // 002C0CCD pop ebp
    c.eax = c.eax | 0xFFFFFFFFu;  // 002C0CCE or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 002C0CD1 pop ebx
    return Ret(c, 0x8);  // 002C0CD2 ret 0x08
loc_002C0CD5:
    c.edi = Pop(c);  // 002C0CD5 pop edi
    c.esi = Pop(c);  // 002C0CD6 pop esi
    c.eax = c.ebp;  // 002C0CD7 mov eax, ebp
    c.ebp = Pop(c);  // 002C0CD9 pop ebp
    c.ebx = Pop(c);  // 002C0CDA pop ebx
    return Ret(c, 0x8);  // 002C0CDB ret 0x08
}
}  // namespace decomp

DECOMP_FUNC(002C0C50) { decomp::Path_FindZoneBlockIndex(ctx); }

// ---- a3 round 9 ----
// Agent 3, round 9: actor, Live, stream, client, server, localization and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n9.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Com_ReadHunkUsage (002C9FE0): reads hunkusage.dat into com_expectedhunkusage
void Com_ReadHunkUsage(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 002C9FE0 sub esp, 0x08
    Push(c, c.ebx);  // 002C9FE3 push ebx
    Push(c, c.ebp);  // 002C9FE4 push ebp
    Push(c, c.esi);  // 002C9FE5 push esi
    Push(c, c.edi);  // 002C9FE6 push edi
    Push(c, 0x0u);  // 002C9FE7 push 0x00
    c.eax = c.esp + 0x14u;  // 002C9FE9 lea eax, [esp+0x14]
    Push(c, c.eax);  // 002C9FED push eax
    Push(c, 0x832CA8u);  // 002C9FEE push 0x832CA8
    CallAt(c, 0x002A1B30, 0x002C9FF8);  // 002C9FF3 call 0x002A1B30
    c.ebp = c.eax;  // 002C9FF8 mov ebp, eax
    c.esp = c.esp + 0xCu;  // 002C9FFA add esp, 0x0C
    if (int32_t(c.ebp) < 0) goto loc_002CA15E;  // 002C9FFF jl 0x002CA15E
    c.esi = c.ebp + 0x1u;  // 002CA005 lea esi, [ebp+0x01]
    Push(c, c.esi);  // 002CA008 push esi
    CallAt(c, 0x00042C10, 0x002CA00E);  // 002CA009 call 0x00042C10
    Push(c, c.esi);  // 002CA00E push esi
    c.ebx = c.eax;  // 002CA00F mov ebx, eax
    Push(c, 0x0u);  // 002CA011 push 0x00
    Push(c, c.ebx);  // 002CA013 push ebx
    W32(c.esp + 0x24u, c.ebx);  // 002CA014 mov [esp+0x24], ebx
    CallAt(c, 0x002971A0, 0x002CA01D);  // 002CA018 call 0x002971A0
    c.ecx = c.esi;  // 002CA01D mov ecx, esi
    c.esi = R32(c.esp + 0x20u);  // 002CA01F mov esi, [esp+0x20]
    c.edx = c.ecx;  // 002CA023 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 002CA025 shr ecx, 0x02
    c.eax = 0u;  // 002CA028 xor eax, eax
    c.edi = c.ebx;  // 002CA02A mov edi, ebx
    x86_rep_stos(c, kernel::g_base, 4);  // 002CA02C rep stosd
    Push(c, c.esi);  // 002CA02E push esi
    c.ecx = c.edx;  // 002CA02F mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 002CA031 and ecx, 0x03
    Push(c, c.ebp);  // 002CA034 push ebp
    Push(c, c.ebx);  // 002CA035 push ebx
    x86_rep_stos(c, kernel::g_base, 1);  // 002CA036 rep stosb
    CallAt(c, 0x00297AF0, 0x002CA03D);  // 002CA038 call 0x00297AF0
    Push(c, c.esi);  // 002CA03D push esi
    CallAt(c, 0x00297D70, 0x002CA043);  // 002CA03E call 0x00297D70
    c.ebp = R32(0x8D4CA0u);  // 002CA043 mov ebp, [0x008D4CA0]
    c.esp = c.esp + 0x20u;  // 002CA049 add esp, 0x20
    W32(c.esp + 0x10u, c.ebx);  // 002CA04C mov [esp+0x10], ebx
    goto loc_002CA056;  // 002CA050 jmp 0x002CA056
loc_002CA052:
    c.ebx = R32(c.esp + 0x14u);  // 002CA052 mov ebx, [esp+0x14]
loc_002CA056:
    c.eax = R32(c.ebp + 0x84u);  // 002CA056 mov eax, [ebp+0x84]
    if (c.eax != 0) {  // 002CA05E jz 0x002CA080
        c.eax = R32(c.ebp + 0x98u);  // 002CA060 mov eax, [ebp+0x98]
        c.ecx = R32(c.ebp + 0x94u);  // 002CA066 mov ecx, [ebp+0x94]
        W32(c.ebp + 0x84u, 0x0u);  // 002CA06C mov dword ptr [ebp+0x84], 0x00
        W32(c.esp + 0x10u, c.eax);  // 002CA076 mov [esp+0x10], eax
        W32(c.ebp + 0x80u, c.ecx);  // 002CA07A mov [ebp+0x80], ecx
    }
    c.edx = c.esp + 0x10u;  // 002CA080 lea edx, [esp+0x10]
    Push(c, 0x1u);  // 002CA084 push 0x01
    Push(c, c.edx);  // 002CA086 push edx
    CallAt(c, 0x002B0250, 0x002CA08C);  // 002CA087 call 0x002B0250
    c.esp = c.esp + 0x8u;  // 002CA08C add esp, 0x08
    if (c.eax == 0) goto loc_002CA155;  // 002CA091 jz 0x002CA155
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002CA155;  // 002CA09A jz 0x002CA155
    c.edx = R32(c.esp + 0x1Cu);  // 002CA0A0 mov edx, [esp+0x1C]
    c.edi = c.eax;  // 002CA0A4 mov edi, eax
    c.esi = 0x1869Fu;  // 002CA0A6 mov esi, 0x1869F
    c.edi = c.edi - c.edx;  // 002CA0AB sub edi, edx
    c.ecx = c.ecx;  // 002CA0AD lea ecx, [ecx]
loc_002CA0B0:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + c.edx * 1)))));  // 002CA0B0 movsx eax, byte ptr [edi+edx*1]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx)))));  // 002CA0B4 movsx ecx, byte ptr [edx]
    c.edx = c.edx + 1u;  // 002CA0B7 inc edx
    c.ebx = c.esi;  // 002CA0B8 mov ebx, esi
    c.esi = c.esi - 1u;  // 002CA0BA dec esi
    if (c.ebx == 0) goto loc_002CA0E9;  // 002CA0BD jz 0x002CA0E9
    if (c.eax == c.ecx) goto loc_002CA0E5;  // 002CA0C1 jz 0x002CA0E5
    if (int32_t(c.eax) < int32_t(0x61u)) goto loc_002CA0D0;  // 002CA0C6 jl 0x002CA0D0
    if (int32_t(c.eax) > int32_t(0x7Au)) goto loc_002CA0D0;  // 002CA0CB jnle 0x002CA0D0
    c.eax = c.eax - 0x20u;  // 002CA0CD sub eax, 0x20
loc_002CA0D0:
    if (int32_t(c.ecx) < int32_t(0x61u)) goto loc_002CA0DD;  // 002CA0D3 jl 0x002CA0DD
    if (int32_t(c.ecx) > int32_t(0x7Au)) goto loc_002CA0DD;  // 002CA0D8 jnle 0x002CA0DD
    c.ecx = c.ecx - 0x20u;  // 002CA0DA sub ecx, 0x20
loc_002CA0DD:
    if (c.eax != c.ecx) goto loc_002CA052;  // 002CA0DF jnz 0x002CA052
loc_002CA0E5:
    if (c.eax != 0) goto loc_002CA0B0;  // 002CA0E7 jnz 0x002CA0B0
loc_002CA0E9:
    c.eax = R32(c.ebp + 0x84u);  // 002CA0E9 mov eax, [ebp+0x84]
    if (c.eax != 0) {  // 002CA0F1 jz 0x002CA113
        c.eax = R32(c.ebp + 0x98u);  // 002CA0F3 mov eax, [ebp+0x98]
        c.ecx = R32(c.ebp + 0x94u);  // 002CA0F9 mov ecx, [ebp+0x94]
        W32(c.ebp + 0x84u, 0x0u);  // 002CA0FF mov dword ptr [ebp+0x84], 0x00
        W32(c.esp + 0x10u, c.eax);  // 002CA109 mov [esp+0x10], eax
        W32(c.ebp + 0x80u, c.ecx);  // 002CA10D mov [ebp+0x80], ecx
    }
    c.edx = c.esp + 0x10u;  // 002CA113 lea edx, [esp+0x10]
    Push(c, 0x1u);  // 002CA117 push 0x01
    Push(c, c.edx);  // 002CA119 push edx
    CallAt(c, 0x002B0250, 0x002CA11F);  // 002CA11A call 0x002B0250
    c.esp = c.esp + 0x8u;  // 002CA11F add esp, 0x08
    if (c.eax == 0) goto loc_002CA052;  // 002CA124 jz 0x002CA052
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002CA052;  // 002CA12D jz 0x002CA052
    Push(c, 0x1u);  // 002CA133 push 0x01
    Push(c, c.eax);  // 002CA135 push eax
    Push(c, 0x832C90u);  // 002CA136 push 0x832C90
    CallAt(c, 0x0029C030, 0x002CA140);  // 002CA13B call 0x0029C030
    c.eax = R32(c.esp + 0x20u);  // 002CA140 mov eax, [esp+0x20]
    Push(c, c.eax);  // 002CA144 push eax
    CallAt(c, 0x000428D0, 0x002CA14A);  // 002CA145 call 0x000428D0
    c.esp = c.esp + 0x10u;  // 002CA14A add esp, 0x10
    c.edi = Pop(c);  // 002CA14D pop edi
    c.esi = Pop(c);  // 002CA14E pop esi
    c.ebp = Pop(c);  // 002CA14F pop ebp
    c.ebx = Pop(c);  // 002CA150 pop ebx
    c.esp = c.esp + 0x8u;  // 002CA151 add esp, 0x08
    return Ret(c);  // 002CA154 ret
loc_002CA155:
    Push(c, c.ebx);  // 002CA155 push ebx
    CallAt(c, 0x000428D0, 0x002CA15B);  // 002CA156 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002CA15B add esp, 0x04
loc_002CA15E:
    Push(c, 0x1u);  // 002CA15E push 0x01
    Push(c, 0x832C8Cu);  // 002CA160 push 0x832C8C
    Push(c, 0x832C90u);  // 002CA165 push 0x832C90
    CallAt(c, 0x0029C030, 0x002CA16F);  // 002CA16A call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002CA16F add esp, 0x0C
    c.edi = Pop(c);  // 002CA172 pop edi
    c.esi = Pop(c);  // 002CA173 pop esi
    c.ebp = Pop(c);  // 002CA174 pop ebp
    c.ebx = Pop(c);  // 002CA175 pop ebx
    c.esp = c.esp + 0x8u;  // 002CA176 add esp, 0x08
    return Ret(c);  // 002CA179 ret
}
}  // namespace decomp

DECOMP_FUNC(002C9FE0) { decomp::Com_ReadHunkUsage(ctx); }

// ---- a3 round 10 ----
// Agent 3, round 10: actor, vehicle, mover, cgame, file system, stream, input and front end functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n10.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// SV_PacketEvent (002C9DE0): handles a packet for the server
void SV_PacketEvent(X86Context& c) {
    uint32_t sa = 0, sb = 0;
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;  // 002C9DE0 sub esp, 0x30
    Push(c, c.ebx);  // 002C9DE3 push ebx
    Push(c, c.ebp);  // 002C9DE4 push ebp
    c.ebx = c.eax;  // 002C9DE5 mov ebx, eax
    ua = R32(c.ebx + 0xCu); ub = 0x4u;
    Push(c, c.esi);  // 002C9DEB push esi
    Push(c, c.edi);  // 002C9DEC push edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002C9E30;  // 002C9DED jl 0x002C9E30
    c.eax = R32(c.ebx + 0x4u);  // 002C9DEF mov eax, [ebx+0x04]
    if (R32(c.eax) != 0xFFFFFFFFu) goto loc_002C9E30;  // 002C9DF5 jnz 0x002C9E30
    c.edx = R32(c.esp + 0x44u);  // 002C9DF7 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 002C9DFB mov eax, [esp+0x48]
    c.esp = c.esp - 0x14u;  // 002C9DFF sub esp, 0x14
    c.ecx = c.esp;  // 002C9E02 mov ecx, esp
    W32(c.ecx, c.edx);  // 002C9E04 mov [ecx], edx
    c.edx = R32(c.esp + 0x60u);  // 002C9E06 mov edx, [esp+0x60]
    W32(c.ecx + 0x4u, c.eax);  // 002C9E0A mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x64u);  // 002C9E0D mov eax, [esp+0x64]
    W32(c.ecx + 0x8u, c.edx);  // 002C9E11 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x68u);  // 002C9E14 mov edx, [esp+0x68]
    W32(c.ecx + 0xCu, c.eax);  // 002C9E18 mov [ecx+0x0C], eax
    c.eax = c.ebx;  // 002C9E1B mov eax, ebx
    W32(c.ecx + 0x10u, c.edx);  // 002C9E1D mov [ecx+0x10], edx
    CallAt(c, 0x002B8200, 0x002C9E25);  // 002C9E20 call 0x002B8200
    c.esp = c.esp + 0x14u;  // 002C9E25 add esp, 0x14
    c.edi = Pop(c);  // 002C9E28 pop edi
    c.esi = Pop(c);  // 002C9E29 pop esi
    c.ebp = Pop(c);  // 002C9E2A pop ebp
    c.ebx = Pop(c);  // 002C9E2B pop ebx
    c.esp = c.esp + 0x30u;  // 002C9E2C add esp, 0x30
    return Ret(c);  // 002C9E2F ret
loc_002C9E30:
    W32(0x93FC28u, R32(0x93FC28u) + 1u);  // 002C9E30 inc [0x0093FC28]
    if (R32(0x93FC28u) == 0) {  // 002C9E36 jnz 0x002C9E42
        W32(0x93FC28u, 0x1u);  // 002C9E38 mov dword ptr [0x0093FC28], 0x01
    }
    c.eax = c.ebx;  // 002C9E42 mov eax, ebx
    W32(0x95F510u, 0x1u);  // 002C9E44 mov dword ptr [0x0095F510], 0x01
    W32(c.ebx + 0x10u, 0x0u);  // 002C9E4E mov dword ptr [ebx+0x10], 0x00
    CallAt(c, 0x002AA5B0, 0x002C9E5A);  // 002C9E55 call 0x002AA5B0
    c.eax = R32(c.ebx + 0x10u);  // 002C9E5A mov eax, [ebx+0x10]
    c.ecx = R32(c.ebx + 0x4u);  // 002C9E5D mov ecx, [ebx+0x04]
    SetLow8(c.edx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002C9E60 mov dl, byte ptr [eax+ecx*1]
    c.eax = c.eax + 1u;  // 002C9E63 inc eax
    W32(c.ebx + 0x10u, c.eax);  // 002C9E64 mov [ebx+0x10], eax
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ecx * 1)));  // 002C9E67 mov cl, byte ptr [eax+ecx*1]
    W8(c.esp + 0x11u, uint8_t((c.ecx & 0xFF)));  // 002C9E6A mov byte ptr [esp+0x11], cl
    c.ecx = R32(c.ebx + 0xCu);  // 002C9E6E mov ecx, [ebx+0x0C]
    c.eax = c.eax + 1u;  // 002C9E71 inc eax
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 002C9E74 mov byte ptr [esp+0x10], dl
    W32(c.ebx + 0x10u, c.eax);  // 002C9E78 mov [ebx+0x10], eax
    if (int32_t(ua) > int32_t(ub)) {  // 002C9E7B jle 0x002C9E85
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 002C9E7D mov dword ptr [esp+0x10], 0xFFFFFFFF
    }
    c.ebp = R32(0x927E8Cu);  // 002C9E85 mov ebp, [0x00927E8C]
    c.edx = R32(c.esp + 0x54u);  // 002C9E8B mov edx, [esp+0x54]
    W32(c.esp + 0x14u, 0x0u);  // 002C9E8F mov dword ptr [esp+0x14], 0x00
    goto loc_002C9EA0;  // 002C9E97 jmp 0x002C9EA0
loc_002C9EA0:
    if (R32(c.ebp) == 0x0u) goto loc_002C9F42;  // 002C9EA4 jz 0x002C9F42
    c.eax = c.ebp + 0x698u;  // 002C9EAA lea eax, [ebp+0x698]
    c.ecx = R32(c.eax);  // 002C9EB0 mov ecx, [eax]
    c.esi = R32(c.eax + 0x4u);  // 002C9EB2 mov esi, [eax+0x04]
    W32(c.esp + 0x1Cu, c.esi);  // 002C9EB5 mov [esp+0x1C], esi
    c.esi = R32(c.eax + 0x8u);  // 002C9EB9 mov esi, [eax+0x08]
    W32(c.esp + 0x20u, c.esi);  // 002C9EBC mov [esp+0x20], esi
    c.esi = R32(c.eax + 0xCu);  // 002C9EC0 mov esi, [eax+0x0C]
    c.eax = R32(c.eax + 0x10u);  // 002C9EC3 mov eax, [eax+0x10]
    W32(c.esp + 0x24u, c.esi);  // 002C9EC6 mov [esp+0x24], esi
    c.esi = R32(c.esp + 0x48u);  // 002C9ECA mov esi, [esp+0x48]
    W32(c.esp + 0x30u, c.esi);  // 002C9ECE mov [esp+0x30], esi
    c.esi = R32(c.esp + 0x4Cu);  // 002C9ED2 mov esi, [esp+0x4C]
    W32(c.esp + 0x28u, c.eax);  // 002C9ED6 mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x44u);  // 002C9EDA mov eax, [esp+0x44]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x34u, c.esi);  // 002C9EE0 mov [esp+0x34], esi
    c.esi = R32(c.esp + 0x50u);  // 002C9EE4 mov esi, [esp+0x50]
    W32(c.esp + 0x18u, c.ecx);  // 002C9EE8 mov [esp+0x18], ecx
    W32(c.esp + 0x2Cu, c.eax);  // 002C9EEC mov [esp+0x2C], eax
    W32(c.esp + 0x38u, c.esi);  // 002C9EF0 mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.edx);  // 002C9EF4 mov [esp+0x3C], edx
    if (ua != ub) {  // 002C9EF8 jz 0x002C9EFE
        c.eax = c.eax - c.ecx;  // 002C9EFA sub eax, ecx
        goto loc_002C9F31;  // 002C9EFC jmp 0x002C9F31
    }
    if (c.eax == 0x2u) goto loc_002C9F35;  // 002C9F01 jz 0x002C9F35
    if (c.eax == 0x4u) {  // 002C9F06 jnz 0x002C9F14
        c.ecx = c.eax;  // 002C9F08 mov ecx, eax
        c.edi = c.esp + 0x1Cu;  // 002C9F0A lea edi, [esp+0x1C]
        c.esi = c.esp + 0x30u;  // 002C9F0E lea esi, [esp+0x30]
        goto loc_002C9F26;  // 002C9F12 jmp 0x002C9F26
    }
    if (c.eax != 0x5u) goto loc_002C9F35;  // 002C9F17 jnz 0x002C9F35
    c.ecx = 0xAu;  // 002C9F19 mov ecx, 0x0A
    c.edi = c.esp + 0x20u;  // 002C9F1E lea edi, [esp+0x20]
    c.esi = c.esp + 0x34u;  // 002C9F22 lea esi, [esp+0x34]
loc_002C9F26:
    c.eax = 0u;  // 002C9F26 xor eax, eax
    // 002C9F28 repe cmpsb: [esi] against [edi] while equal (ecx the bytes left, as the game leaves it)
    ua = 0u; sa = 0u; sb = 0u;
    while (c.ecx != 0) {
        sa = R8(c.esi); sb = R8(c.edi);
        c.esi = c.esi + (c.df ? 0xFFFFFFFFu : 1u);
        c.edi = c.edi + (c.df ? 0xFFFFFFFFu : 1u);
        c.ecx = c.ecx - 1u;
        ua = (sa != sb) ? 1u : 0u;
        if (ua != 0) break;
    }
    if (ua == 0) goto loc_002C9F31;  // 002C9F2A jz 0x002C9F31
    c.eax = (sa < sb) ? 0xFFFFFFFFu : 1u;  // 002C9F2C sbb eax, eax; 002C9F2E sbb eax, 0xFFFFFFFF (the strcmp's -1 or 1)
loc_002C9F31:
    if (c.eax != 0) goto loc_002C9F42;  // 002C9F33 jnz 0x002C9F42
loc_002C9F35:
    c.eax = uint32_t(R16(c.esp + 0x10u));  // 002C9F35 movzx eax, word ptr [esp+0x10]
    if (R32(c.ebp + 0x6ACu) == c.eax) goto loc_002C9FA1;  // 002C9F40 jz 0x002C9FA1
loc_002C9F42:
    c.eax = R32(c.esp + 0x14u);  // 002C9F42 mov eax, [esp+0x14]
    c.eax = c.eax + 1u;  // 002C9F46 inc eax
    c.ebp = c.ebp + 0xEC0u;  // 002C9F47 add ebp, 0xEC0
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x14u, c.eax);  // 002C9F50 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002C9EA0;  // 002C9F54 jl 0x002C9EA0
    c.eax = R32(c.esp + 0x44u);  // 002C9F5A mov eax, [esp+0x44]
    Push(c, 0x8341E4u);  // 002C9F5E push 0x8341E4
    c.esp = c.esp - 0x14u;  // 002C9F63 sub esp, 0x14
    c.ecx = c.esp;  // 002C9F66 mov ecx, esp
    W32(c.ecx, c.eax);  // 002C9F68 mov [ecx], eax
    c.eax = R32(c.esp + 0x60u);  // 002C9F6A mov eax, [esp+0x60]
    W32(c.ecx + 0x4u, c.eax);  // 002C9F6E mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x64u);  // 002C9F71 mov eax, [esp+0x64]
    W32(c.ecx + 0x8u, c.eax);  // 002C9F75 mov [ecx+0x08], eax
    c.eax = R32(c.esp + 0x68u);  // 002C9F78 mov eax, [esp+0x68]
    W32(c.ecx + 0xCu, c.eax);  // 002C9F7C mov [ecx+0x0C], eax
    c.eax = 0x1u;  // 002C9F7F mov eax, 0x01
    W32(c.ecx + 0x10u, c.edx);  // 002C9F84 mov [ecx+0x10], edx
    CallAt(c, 0x002BA530, 0x002C9F8C);  // 002C9F87 call 0x002BA530
    c.esp = c.esp + 0x18u;  // 002C9F8C add esp, 0x18
loc_002C9F8F:
    W32(0x95F510u, 0x0u);  // 002C9F8F mov dword ptr [0x0095F510], 0x00
    c.edi = Pop(c);  // 002C9F99 pop edi
    c.esi = Pop(c);  // 002C9F9A pop esi
    c.ebp = Pop(c);  // 002C9F9B pop ebp
    c.ebx = Pop(c);  // 002C9F9C pop ebx
    c.esp = c.esp + 0x30u;  // 002C9F9D add esp, 0x30
    return Ret(c);  // 002C9FA0 ret
loc_002C9FA1:
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x56u)));  // 002C9FA1 mov ax, word ptr [esp+0x56]
    if (uint32_t(R16(c.ebp + 0x6AAu)) != (c.eax & 0xFFFF)) {  // 002C9FAD jz 0x002C9FB6
        W16(c.ebp + 0x6AAu, uint16_t((c.eax & 0xFFFF)));  // 002C9FAF mov word ptr [ebp+0x6AA], ax
    }
    c.eax = c.ebp + 0x690u;  // 002C9FB6 lea eax, [ebp+0x690]
    CallAt(c, 0x002B13B0, 0x002C9FC1);  // 002C9FBC call 0x002B13B0
    if (c.eax == 0) goto loc_002C9F8F;  // 002C9FC3 jz 0x002C9F8F
    Push(c, c.ebp);  // 002C9FC5 push ebp
    CallAt(c, 0x002C4FE0, 0x002C9FCB);  // 002C9FC6 call 0x002C4FE0
    c.esp = c.esp + 0x4u;  // 002C9FCB add esp, 0x04
    c.edi = Pop(c);  // 002C9FCE pop edi
    c.esi = Pop(c);  // 002C9FCF pop esi
    c.ebp = Pop(c);  // 002C9FD0 pop ebp
    W32(0x95F510u, 0x0u);  // 002C9FD1 mov dword ptr [0x0095F510], 0x00
    c.ebx = Pop(c);  // 002C9FDB pop ebx
    c.esp = c.esp + 0x30u;  // 002C9FDC add esp, 0x30
    return Ret(c);  // 002C9FDF ret
}
}  // namespace decomp

DECOMP_FUNC(002C9DE0) { decomp::SV_PacketEvent(ctx); }
