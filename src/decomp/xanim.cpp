// The animation trees (AnimTree) and their animations' data (XAnim).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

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

// AnimTree_IsLeafOrSynced (index in eax, tree in ecx; an index out of range taken as 0): 1 when the node has no
// children (+0x20) or is synced (+0x34 bits 0-1). edx the nodes
uint32_t AnimTree_IsLeafOrSynced(uint32_t tree, uint32_t index, uint32_t& edx) {
    if (index >= at<uint32_t>(tree, 4)) index = 0;
    edx = at<uint32_t>(tree, 8);
    const uint32_t node = index * 0x38 + edx;
    if (at<uint16_t>(node, 0x20) == 0) return 1;
    return (at<uint8_t>(node, 0x34) & 3) != 0 ? 1 : 0;
}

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

}  // namespace decomp

// AnimTree_CheckLeafNotes: xmm0 1 (the notes checks it reads are gone from this build)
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
DECOMP_FUNC(002AECD0) {
    ctx.eax = decomp::AnimTree_IsLeafOrSynced(ctx.ecx, ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the node in ecx, the tree info in esi
DECOMP_FUNC(002AEEF0) {
    ctx.eax = decomp::AnimTree_ParentsActive(ctx.esi, ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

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
