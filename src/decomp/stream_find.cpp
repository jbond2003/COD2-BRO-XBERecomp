// The streaming system's lookups across zones: a file name hashed into a zone key, and an effect, an asset and a
// texture found in the zones that are loaded (or searched from a zone), and the view position that picks the zones to
// load.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kZoneManager = 0x0095F638;       // the zone manager (0 before it is made)
constexpr uint32_t kCollectLoadedZoneIds = 0x0028CCF0;  // Pak_CollectLoadedZoneIds(esi list)
constexpr uint32_t kListActive = 0x0028FF70;         // MemContext_ListActive(list), removing its argument
constexpr uint32_t kListSearchZones = 0x0028FB10;    // Stream_ListSearchZones(edx zone, esi list)
constexpr uint32_t kStrncpyLen = 0x000442E0;         // Q_strncpyLen(dest, length out, max, src)
constexpr uint32_t kBaseName = 0x00025330;           // FixedStr512_BaseName(eax src, esi dest; 1), removing its argument
constexpr uint32_t kZoneKey = 0x00011060;            // the key of a name (this in ecx; name), removing its argument
constexpr uint32_t kHashFileName = 0x0028EEB0;       // Stream_HashFileName(eax name, edi key)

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

// the game's esp for calls made below a frame of the game's own size
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};

// MemContext_ListActive: the zones of the manager's stack (count +0x374, the ids from +0x378, read from the top),
// each once (a 128-bit mask in the game's frame), added to list (a count, then at most 0x20 ids), with the
// manager's two base zones (+0x28, +0x2c) pushed on the global zone manager's stack for the walk and popped after
// (MemContext_Push 0x0028f6c0, MemContext_Pop 0x0028c690). eax, ecx and edx as the game leaves them
void MemContext_ListActive(uint32_t manager, uint32_t list, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t mask = entry - 0x10;
    GameEsp esp(entry - 0x20);
    CallScratch(0x0028F6C0, {{&X86Context::esi, title_global<uint32_t>(kZoneManager)},
                             {&X86Context::edi, at<uint32_t>(manager, 0x28)}}, {});
    CallScratch(0x0028F6C0, {{&X86Context::esi, title_global<uint32_t>(kZoneManager)},
                             {&X86Context::edi, at<uint32_t>(manager, 0x2C)}}, {});
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(mask, i) = 0;
    ctx.eax = at<uint32_t>(manager, 0x374) - 1;
    for (int32_t n = int32_t(ctx.eax); n >= 0; n--) {
        const uint32_t id = at<uint32_t>(manager + uint32_t(n) * 4, 0x378);
        ctx.edx = id;
        if (id == 0xFFFFFFFFu) continue;
        const uint32_t bit = 1u << (id & 31);
        const uint32_t word = mask + uint32_t(int32_t(id) >> 5) * 4;
        ctx.eax = bit, ctx.ecx = uint32_t(int32_t(id) >> 5);
        if (at<uint32_t>(word, 0) & bit) continue;
        const uint32_t set = at<uint32_t>(word, 0) | bit;
        ctx.ecx = word;
        ctx.eax = at<uint32_t>(list, 0);
        at<uint32_t>(word, 0) = set;
        if (int32_t(ctx.eax) < 0x20) {
            at<uint32_t>(list + ctx.eax * 4, 4) = id;
            at<uint32_t>(list, 0) = at<uint32_t>(list, 0) + 1;
        }
    }
    ctx.edx = title_global<uint32_t>(kZoneManager);
    CallScratch(0x0028C690, {}, {});
    CallScratch(0x0028C690, {}, {});
}

// Stream_SetZoneDistancesFromMask: each zone of a set (ebx: count +0x10, the zones +0x14) given its distance
// (Zone_SetDistance_r 0x0028ca10 on the zone manager, the zone's +0x24): the next of the distances (a count, then
// the values; the first when past the count) for a zone whose bit is set in the 64-bit mask, else 0x0082eed0; 1
// (0x0083eb20) when the cvar 0x00833a4c is set. The game keeps the distance in the slot it saved ecx in, so ecx comes
// back as the last one; eax the count, edx as the last call leaves it
void Stream_SetZoneDistancesFromMask(uint32_t set, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t dists = at<uint32_t>(entry, 0xC);
    GameEsp esp(entry - 0x10);
    uint32_t next = 0;
    ctx.eax = at<uint32_t>(set, 0x10);
    for (uint32_t i = 0; i < at<uint32_t>(set, 0x10); i++) {
        float d;
        if (at<uint32_t>(entry + 4 + uint32_t(int32_t(i) >> 5) * 4, 0) & (1u << (i & 31))) {
            ctx.ecx = dists;
            const uint32_t k = next < at<uint32_t>(dists, 0) ? next : 0;
            ctx.edx = at<uint32_t>(dists, 4);
            d = at<float>(ctx.edx + k * 4, 0);
            next++;
        } else {
            d = g(0x0082EED0);
        }
        const uint32_t k = i < at<uint32_t>(set, 0x10) ? i : 0;
        const uint32_t zone = at<uint32_t>(at<uint32_t>(set, 0x14) + k * 4, 0);
        const uint32_t cvar = CallScratch(0x0029C2D0, {}, {0x00833A4C, 0x0082E098, 0});
        if (at<uint32_t>(cvar, 0x20)) d = g(0x0083EB20);
        ctx.xmm[0].f[0] = d, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
        at<float>(entry, uint32_t(-4)) = d;
        CallScratch(0x0028CA10, {{&X86Context::eax, Bits(d)}, {&X86Context::ecx, title_global<uint32_t>(kZoneManager)}},
                    {at<uint32_t>(zone, 0x24), Bits(d), 0});
        ctx.ecx = Bits(d);
        ctx.eax = at<uint32_t>(set, 0x10);
    }
}

// Stream_SetViewPosition: the view's cell (-1: nothing done) and position (copied to +0x1b0) given to the pak: each
// zone graph node from the first (+0x1cc, linked by +0x3c) gets its visible cell (+0x44) from its cell list (+0x20,
// count +0x1c; 0x00024da0 with the position in ebx) and each of its portals (+0x38, count +0x34) its open flag
// (0x00024df0); when anything changed (or the graph changed: +0x1c8 against +0x1d0, or force) the zone distances are
// worked out again (Stream_UpdateZoneDistances 0x0028fdb0). The game keeps its changed flag in the low byte of the
// pak argument's slot, as here. eax, ecx and edx as the game leaves them
void Stream_SetViewPosition(uint32_t pak, uint32_t cell, uint32_t pos, uint32_t entry) {
    X86Context& c = *t_ctx;
    c.ecx = cell;
    if (cell == 0xFFFFFFFFu) return;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(pak + 0x1B0, i) = at<uint32_t>(pos, i);
    c.edx = at<uint32_t>(pos, 0xC);
    c.eax = at<uint32_t>(pak, 0x1D0);
    const uint32_t dirty = entry + 4;  // the low byte of the pak argument's slot
    at<uint8_t>(dirty, 0) = at<uint32_t>(pak, 0x1C8) != c.eax ? 1 : 0;
    uint32_t idx = at<uint32_t>(pak, 0x1CC);
    at<uint32_t>(pak, 0x1C4) = cell;
    at<uint32_t>(pak, 0x1C8) = c.eax;
    at<uint32_t>(entry, uint32_t(-8)) = idx;
    {
        GameEsp esp(entry - 0x18);
        while (idx != 0xFFFFFFFFu) {
            const uint32_t node = at<uint32_t>(pak + idx * 4, 4);
            const uint32_t old = at<uint32_t>(node, 0x44);
            at<uint32_t>(entry, uint32_t(-4)) = old;
            c.eax = cell < at<uint32_t>(node, 0x1C) ? cell : 0;
            c.ecx = at<uint32_t>(node, 0x20);
            c.edx = at<uint32_t>(c.ecx + c.eax * 4, 0);
            at<uint32_t>(node, 0x44) = CallScratch(0x00024DA0,
                                                   {{&X86Context::ebx, pos}, {&X86Context::esi, node},
                                                    {&X86Context::edi, idx}},
                                                   {c.edx});
            c.eax = at<uint32_t>(node, 0x34);
            if (c.eax) {
                uint32_t n = 0;
                do {
                    c.eax = n < at<uint32_t>(node, 0x34) ? n : 0;
                    c.ecx = at<uint32_t>(node, 0x38);
                    c.edx = pos;
                    const uint32_t item = at<uint32_t>(c.ecx + c.eax * 4, 0);
                    const uint8_t open = uint8_t(CallScratch(0x00024DF0,
                                                             {{&X86Context::ebx, n}, {&X86Context::esi, node},
                                                              {&X86Context::edi, item}},
                                                             {pos}));
                    const uint8_t was = at<uint32_t>(item, 0) != 0 ? 1 : 0;
                    c.ecx = (c.ecx & ~0xFFu) | was;
                    c.edx = open;
                    at<uint32_t>(item, 0) = open;
                    if (open != was) at<uint8_t>(dirty, 0) = 1;
                    c.eax = at<uint32_t>(node, 0x34);
                    n++;
                } while (n < at<uint32_t>(node, 0x34));
            }
            c.eax = old;
            if (old != at<uint32_t>(node, 0x44)) at<uint8_t>(dirty, 0) = 1;
            c.ecx = at<uint32_t>(pak + idx * 4, 4);
            c.eax = at<uint32_t>(c.ecx, 0x3C);
            at<uint32_t>(entry, uint32_t(-8)) = c.eax;
            idx = c.eax;
            cell = at<uint32_t>(entry, 8);
        }
    }
    c.eax = (c.eax & ~0xFFu) | at<uint8_t>(dirty, 0);
    if (!(c.eax & 0xFF)) c.eax = (c.eax & ~0xFFu) | at<uint8_t>(entry, 0x10);
    if (c.eax & 0xFF) {
        GameEsp esp(entry - 0xC);
        CallScratch(0x0028FDB0, {}, {pak});
    }
}

// the zones to search into list (a count, then zone ids): with all, the zone manager's active ones (when there is a
// manager), else the ones searched from zone
void ListZones(bool all, uint32_t zone, uint32_t list) {
    if (all) {
        if (title_global<uint32_t>(kZoneManager))
            CallScratch(kListActive, {{&X86Context::eax, title_global<uint32_t>(kZoneManager)}, {&X86Context::ecx, list}},
                        {list});
    } else {
        CallScratch(kListSearchZones, {{&X86Context::edx, zone}, {&X86Context::esi, list}}, {});
    }
}

}  // namespace

// Stream_HashFileName: the zone key of a file name (0x20 bytes into key): the name copied into a 0x200-byte string
// (at most 0x1fe characters, its length kept in the string's last word), its base name taken, and the key made from
// that; the game's frame from the entry esp. Returns key
uint32_t Stream_HashFileName(uint32_t name, uint32_t key, uint32_t entry) {
    const uint32_t path = entry - 0x400, base = entry - 0x200, hash = entry - 0x420, length = entry - 0x424;
    GameEsp esp(entry - 0x428);
    CallScratch(kStrncpyLen, {}, {path, length, 0x1FE, name});
    at<uint16_t>(path, 0x1FE) = at<uint16_t>(length, 0);
    const uint32_t file = CallScratch(kBaseName, {{&X86Context::eax, path}, {&X86Context::esi, base}}, {1});
    CallScratch(kZoneKey, {{&X86Context::ecx, hash}}, {file});
    for (uint32_t i = 0; i < 0x20; i += 4) at<uint32_t>(key, i) = at<uint32_t>(hash, i);
    t_ctx->ecx = at<uint32_t>(hash, 0x18), t_ctx->edx = at<uint32_t>(hash, 0x1C);
    return key;
}

// Stream_FindEffect: an effect by its key (ebx: its hash +0, name +4) in the pak's zones (their effect maps at
// +0x5c by zone id, looked up by 0x00025150): the loaded zones, then with all the active ones, else those searched
// from zone; the first found (the map's value), else 0
uint32_t Stream_FindEffect(uint32_t key, uint32_t pak, uint32_t zone, bool all, uint32_t entry) {
    const uint32_t list = entry - 0x84;
    GameEsp esp(entry - 0x90);
    at<uint32_t>(list, 0) = 0;
    CallScratch(kCollectLoadedZoneIds, {{&X86Context::esi, list}}, {});
    ListZones(all, zone, list);
    const int32_t count = at<int32_t>(list, 0);
    for (int32_t i = 0; i < count; i++) {
        const uint32_t id = at<uint32_t>(list, 4 + uint32_t(i) * 4);
        if (id == 0xFFFFFFFFu) continue;
        t_ctx->edx = pak;
        const uint32_t map = at<uint32_t>(pak + id * 4, 0x5C);
        if (!map) continue;
        const uint32_t found = CallScratch(
            0x00025150,
            {{&X86Context::ecx, at<uint32_t>(key, 0)}, {&X86Context::edx, pak}, {&X86Context::eax, key + 4},
             {&X86Context::edi, map}},
            {});
        if (found) return at<uint32_t>(found, 0);
    }
    return 0;
}

// Stream_FindInZones: an asset by its key (hash +0, name +4) in the pak's zones' maps (+0x5c by zone id, looked up
// by 0x00024f70): with all the active zones, else those searched from zone (no loaded zones first); the map's value,
// else 0
uint32_t Stream_FindInZones(uint32_t key, bool all, uint32_t pak, uint32_t zone, uint32_t entry) {
    const uint32_t list = entry - 0x84;
    GameEsp esp(entry - 0x94);
    at<uint32_t>(list, 0) = 0;
    ListZones(all, zone, list);
    for (int32_t i = 0; i < at<int32_t>(list, 0); i++) {
        const uint32_t id = at<uint32_t>(list, 4 + uint32_t(i) * 4);
        if (id == 0xFFFFFFFFu) continue;
        t_ctx->edx = pak;
        const uint32_t map = at<uint32_t>(pak + id * 4, 0x5C);
        if (!map) continue;
        const uint32_t found = CallScratch(
            0x00024F70,
            {{&X86Context::ecx, at<uint32_t>(key, 0)}, {&X86Context::edx, pak}, {&X86Context::eax, key + 4},
             {&X86Context::edi, map}},
            {});
        if (found) return at<uint32_t>(found, 0);
    }
    return 0;
}

// Stream_FindTexture: a texture by its file name (+4 of name) in the pak's zones' texture maps (+0x5c by zone id,
// looked up by ZoneTextureMap_Lookup 0x00024ed0 with the name's zone key): 0 while the streaming is off
// (0x0095f634); with all the active zones (none without a manager), else those searched from zone; the map's value,
// else 0
uint32_t Stream_FindTexture(uint32_t pak, uint32_t zone, uint32_t name, bool all, uint32_t entry) {
    if (title_global<uint8_t>(0x0095F634)) return 0;
    const uint32_t key = entry - 0xA4, list = entry - 0x84;
    GameEsp esp(entry - 0xB4);
    CallScratch(kHashFileName, {{&X86Context::eax, name + 4}, {&X86Context::edi, key}}, {});
    at<uint32_t>(list, 0) = 0;
    int32_t count = 0;
    if (all) {
        if (title_global<uint32_t>(kZoneManager)) {
            CallScratch(kListActive, {{&X86Context::eax, title_global<uint32_t>(kZoneManager)}, {&X86Context::ecx, list}},
                        {list});
            count = at<int32_t>(list, 0);
        }
    } else {
        CallScratch(kListSearchZones, {{&X86Context::edx, zone}, {&X86Context::esi, list}}, {});
        count = at<int32_t>(list, 0);
    }
    for (int32_t i = 0; i < count; i++) {
        const uint32_t id = at<uint32_t>(list, 4 + uint32_t(i) * 4);
        if (id == 0xFFFFFFFFu) continue;
        const uint32_t map = at<uint32_t>(pak + id * 4, 0x5C);
        if (!map) continue;
        const uint32_t found = CallScratch(
            0x00024ED0, {{&X86Context::ecx, at<uint32_t>(key, 0)}, {&X86Context::eax, key + 4}, {&X86Context::edi, map}},
            {});
        if (found) return at<uint32_t>(found, 0);
    }
    return 0;
}

}  // namespace decomp

// the name in eax, the key out in edi; the key in eax
DECOMP_FUNC(0028EEB0) {
    ctx.eax = decomp::Stream_HashFileName(ctx.eax, ctx.edi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the key in ebx; the pak, the zone, the all flag (a byte) and an unused word on the stack, removed on return
DECOMP_FUNC(00290150) {
    using decomp::Arg;
    ctx.eax = decomp::Stream_FindEffect(ctx.ebx, Arg(ctx, 0), Arg(ctx, 1), (Arg(ctx, 2) & 0xFF) != 0, ctx.esp);
    ctx.esp += 4 + 0x10;
}

// the all flag in al, the key in ecx; the pak, the zone and an unused word on the stack, removed on return
DECOMP_FUNC(002904B0) {
    using decomp::Arg;
    ctx.eax = decomp::Stream_FindInZones(ctx.ecx, (ctx.eax & 0xFF) != 0, Arg(ctx, 0), Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 0x0C;
}

// the pak, the zone, the name, the all flag (a byte) and an unused word on the stack, removed on return
DECOMP_FUNC(00290620) {
    using decomp::Arg;
    ctx.eax = decomp::Stream_FindTexture(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), (Arg(ctx, 3) & 0xFF) != 0, ctx.esp);
    ctx.esp += 4 + 0x14;
}

// the pak, the cell, the position and the force flag (a byte) on the stack, removed on return
DECOMP_FUNC(002914F0) {
    decomp::Stream_SetViewPosition(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), ctx.esp);
    ctx.esp += 4 + 0x10;
}

// the manager in eax, the list on the stack (removed by the function)
DECOMP_FUNC(0028FF70) {
    decomp::MemContext_ListActive(ctx.eax, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the zone set in ebx; the mask's two words and the distances on the stack (removed by the function)
DECOMP_FUNC(0028FD00) {
    decomp::Stream_SetZoneDistancesFromMask(ctx.ebx, ctx.esp);
    ctx.esp += 4 + 0x0C;
}
