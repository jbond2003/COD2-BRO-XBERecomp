// The stream system's zone unloading: a zone's unload started (its read cancelled, its cell meshes released) and the
// steps of an unload (the managers told, the zone's assets released by kind, the zone's memory freed). The zone
// manager (0x0095F630) keeps one asset list per zone at +0x5C (each list a count and an array of 8-byte entries, the
// asset in the second word); the zone record: +0x48 kind, +0x74 id, +0x78 its zone info, +0xDC request state, +0xE0
// unload step. The release helpers return the eax the game leaves: the list's count, or with no list the register the
// manager or the id came in.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kZoneManager = 0x0095F630;  // the zone manager (pointer)
constexpr uint32_t kMemContext = 0x0095F638;  // the stream memory context (pointer)
constexpr uint32_t kCellSystem = 0x0095F640;  // the cell mesh system (pointer)
constexpr uint32_t kUnloadListeners = 0x009719F8;  // count, then the listener objects from 0x009719FC

constexpr uint32_t kReleaseFont = 0x000659F0;  // (font)
constexpr uint32_t kEffectDestroy = 0x00096800;  // ecx the effect
constexpr uint32_t kFree = 0x000428D0;  // (block)
constexpr uint32_t kReleaseSkeleton = 0x0008E2C0;  // (skeleton)
constexpr uint32_t kReleaseMeshFile = 0x00067720;  // (mesh file)
constexpr uint32_t kReleaseTexture = 0x00063630;  // (texture)
constexpr uint32_t kReleaseAnims = 0x00290C00;  // Stream_ReleaseAnims(manager, id), stdcall
constexpr uint32_t kMemContextPush = 0x0028F6C0;  // esi the context, edi the zone id
constexpr uint32_t kMemContextPop = 0x0028C690;  // edx the context
constexpr uint32_t kCodNoteFreeForZone = 0x002C4020;  // ebx the zone id
constexpr uint32_t kZoneScriptsFree = 0x0023B5C0;  // (zone id)
constexpr uint32_t kRequestCancel = 0x0028F2F0;  // StreamRequest_Cancel(record), stdcall
constexpr uint32_t kReleaseCellMeshes = 0x00290FE0;  // Pak_ReleaseCellMeshesForZone(system, id), stdcall
constexpr uint32_t kFreeZoneMemory = 0x0028F1A0;  // Stream_FreeZoneMemory(record), stdcall
constexpr uint32_t kZoneInfo = 0x0028E550;  // ecx the memory context; (zone id): the zone's info
constexpr uint32_t kZoneInfoRelease = 0x002FB420;  // (handle)
constexpr uint32_t kNotifyManagers = 0x00290F00;
constexpr uint32_t kReleaseMeshFiles = 0x0028CE60;  // Stream_ReleaseMeshFiles(manager, id), stdcall
constexpr uint32_t kReleaseFonts = 0x0028CEF0;  // eax the manager, ecx the zone id
constexpr uint32_t kReleaseTextures = 0x0028CF40;  // Stream_ReleaseTextures(manager), eax the zone id, stdcall
constexpr uint32_t kReleaseSkeletons = 0x0028CDE0;  // Stream_ReleaseZoneSkeletons(manager), eax the zone id, stdcall
constexpr uint32_t kReleaseEffects = 0x0028CD60;  // eax the manager, ecx the zone id
constexpr uint32_t kReleaseZoneResources = 0x00290E70;

// a call into recompiled code with the registers given set for it, the arguments pushed below the current esp; eax,
// ecx and edx left as the callee leaves them (ebx, esi, edi, ebp and esp put back, so a stdcall callee is fine)
uint32_t CallS(uint32_t fn, std::initializer_list<uint32_t> args, std::initializer_list<RegArg> regs = {}) {
    X86Context& c = *t_ctx;
    const uint32_t saved[5] = {c.ebx, c.esi, c.edi, c.ebp, c.esp};
    for (const RegArg& r : regs) c.*r.reg = r.value;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, 0xFFFFFFF0u);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.ebx = saved[0], c.esi = saved[1], c.edi = saved[2], c.ebp = saved[3], c.esp = saved[4];
    return c.eax;
}

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;
constexpr uint32_t X86Context::*kEbx = &X86Context::ebx;
constexpr uint32_t X86Context::*kEsi = &X86Context::esi;
constexpr uint32_t X86Context::*kEdi = &X86Context::edi;

// the asset in entry i of a list (count at `count`, entries at `entries`), the game's index check making an index
// past the count read entry 0
uint32_t& Slot(uint32_t list, uint32_t count, uint32_t entries, uint32_t i) {
    const uint32_t idx = i < at<uint32_t>(list, count) ? i : 0;
    return at<uint32_t>(at<uint32_t>(list, entries), idx * 8 + 4);
}

uint32_t ZoneList(uint32_t manager, uint32_t id) { return at<uint32_t>(manager, id * 4 + 0x5C); }

}  // namespace

// Stream_ReleaseFonts(manager, id): each font of the zone's list (+0x20 count, +0x24 entries) released, its entry
// emptied
uint32_t Stream_ReleaseFonts(uint32_t manager, uint32_t id) {
    const uint32_t list = ZoneList(manager, id);
    if (!list) return manager;
    for (uint32_t i = 0; i < at<uint32_t>(list, 0x20); i++) {
        CallS(kReleaseFont, {Slot(list, 0x20, 0x24, i)});
        Slot(list, 0x20, 0x24, i) = 0;
    }
    return at<uint32_t>(list, 0x20);
}

// Stream_ReleaseEffects(manager, id): each effect of the zone's list (+0xD0, +0xD4) destroyed and freed, its entry
// emptied
uint32_t Stream_ReleaseEffects(uint32_t manager, uint32_t id) {
    const uint32_t list = ZoneList(manager, id);
    if (!list) return manager;
    for (uint32_t i = 0; i < at<uint32_t>(list, 0xD0); i++) {
        if (const uint32_t effect = Slot(list, 0xD0, 0xD4, i); effect != 0) {
            CallS(kEffectDestroy, {}, {{kEcx, effect}});
            CallS(kFree, {effect});
        }
        Slot(list, 0xD0, 0xD4, i) = 0;
    }
    return at<uint32_t>(list, 0xD0);
}

// Stream_ReleaseZoneSkeletons(manager, id): each skeleton of the zone's list (+0xC0, +0xC4) released and its entry
// emptied, with the manager's releasing flag (+0x54) set meanwhile
uint32_t Stream_ReleaseZoneSkeletons(uint32_t manager, uint32_t id) {
    at<uint8_t>(manager, 0x54) = 1;
    uint32_t eax = id;
    if (const uint32_t list = ZoneList(manager, id); list != 0) {
        for (uint32_t i = 0; i < at<uint32_t>(list, 0xC0); i++) {
            CallS(kReleaseSkeleton, {Slot(list, 0xC0, 0xC4, i)});
            Slot(list, 0xC0, 0xC4, i) = 0;
        }
        eax = at<uint32_t>(list, 0xC0);
    }
    at<uint8_t>(manager, 0x54) = 0;
    return eax;
}

// Stream_ReleaseMeshFiles(manager, id): each mesh file of the zone's list (+0x40, +0x44) released and its entry
// emptied, then the entries of its second list (+0x30, +0x34) emptied, with the manager's two flags (+0x24, +0x18)
// set meanwhile
uint32_t Stream_ReleaseMeshFiles(uint32_t manager, uint32_t id) {
    at<uint8_t>(manager, 0x24) = 1;
    at<uint8_t>(manager, 0x18) = 1;
    uint32_t eax = id;
    if (const uint32_t list = ZoneList(manager, id); list != 0) {
        for (uint32_t i = 0; i < at<uint32_t>(list, 0x40); i++) {
            if (const uint32_t mesh = Slot(list, 0x40, 0x44, i); mesh != 0) {
                CallS(kReleaseMeshFile, {mesh});
                Slot(list, 0x40, 0x44, i) = 0;
            }
        }
        for (uint32_t i = 0; i < at<uint32_t>(list, 0x30); i++) Slot(list, 0x30, 0x34, i) = 0;
        eax = at<uint32_t>(list, 0x30);
    }
    at<uint8_t>(manager, 0x24) = 0;
    at<uint8_t>(manager, 0x18) = 0;
    return eax;
}

// Stream_ReleaseTextures(manager, id): each texture of the zone's list (+0x10, +0x14) that is loaded (+0x28 bit 0)
// released, a texture in state 3 (+0xC) with the manager's flag +0xC cleared and +0xE set around it; every entry
// emptied. The manager's flag +0xC is set meanwhile
uint32_t Stream_ReleaseTextures(uint32_t manager, uint32_t id) {
    at<uint8_t>(manager, 0x0C) = 1;
    uint32_t eax = id;
    if (const uint32_t list = ZoneList(manager, id); list != 0) {
        for (uint32_t i = 0; i < at<uint32_t>(list, 0x10); i++) {
            const uint32_t texture = Slot(list, 0x10, 0x14, i);
            if (texture != 0 && (at<uint8_t>(texture, 0x28) & 1) != 0) {
                const bool pending = at<uint32_t>(texture, 0x0C) == 3;
                if (pending) {
                    at<uint8_t>(manager, 0x0C) = 0;
                    at<uint8_t>(manager, 0x0E) = 1;
                }
                CallS(kReleaseTexture, {texture});
                if (pending) at<uint8_t>(manager, 0x0C) = 1;
            }
            Slot(list, 0x10, 0x14, i) = 0;
        }
        eax = at<uint32_t>(list, 0x10);
    }
    at<uint8_t>(manager, 0x0C) = 0;
    return eax;
}

// Stream_ReleaseZoneResources(record): in the zone's memory context, its mesh files, fonts, textures, animations,
// skeletons and effects released and its asset list dropped; the context left again (a tail call). eax, ecx and edx
// as that leaves them
void Stream_ReleaseZoneResources(uint32_t rec) {
    const uint32_t context = title_global<uint32_t>(kMemContext), zone = at<uint32_t>(rec, 0x74);
    CallS(kMemContextPush, {}, {{kEsi, context}, {kEdi, zone}});
    // each release through the game's dispatch, with the registers the game sets (esi and edi still the context and
    // the zone id)
    auto release = [&](uint32_t fn, std::initializer_list<uint32_t> args, std::initializer_list<RegArg> regs) {
        X86Context& c = *t_ctx;
        const uint32_t esi = c.esi, edi = c.edi;
        c.esi = context, c.edi = zone;
        CallS(fn, args, regs);
        c.esi = esi, c.edi = edi;
    };
    auto manager = [] { return title_global<uint32_t>(kZoneManager); };
    auto id = [&] { return at<uint32_t>(rec, 0x74); };
    release(kReleaseMeshFiles, {manager(), id()}, {{kEax, id()}, {kEcx, manager()}});
    release(kReleaseFonts, {}, {{kEcx, id()}, {kEax, manager()}});
    release(kReleaseTextures, {manager()}, {{kEdx, manager()}, {kEax, id()}});
    release(kReleaseAnims, {manager(), id()}, {{kEax, id()}, {kEcx, manager()}});
    release(kReleaseSkeletons, {manager()}, {{kEdx, manager()}, {kEax, id()}});
    release(kReleaseEffects, {}, {{kEcx, id()}, {kEax, manager()}});
    const uint32_t last = id(), m = manager();
    at<uint32_t>(m, last * 4 + 0x5C) = 0;
    CallS(kMemContextPop, {}, {{kEax, last}, {kEcx, m}, {kEdx, title_global<uint32_t>(kMemContext)}, {kEbx, rec}});
}

// Stream_UnloadNotifyManagers(record): in the zone's memory context, each unload listener told (its second virtual,
// with the zone id), the zone's scripts and code notes freed, the context left again. Returns what the pop leaves
uint32_t Stream_UnloadNotifyManagers(uint32_t rec) {
    CallS(kMemContextPush, {}, {{kEsi, title_global<uint32_t>(kMemContext)}, {kEdi, at<uint32_t>(rec, 0x74)}});
    const uint32_t id = at<uint32_t>(rec, 0x74);
    const uint32_t end = kUnloadListeners + 4 + title_global<uint32_t>(kUnloadListeners) * 4;
    for (uint32_t p = kUnloadListeners + 4; p != end; p += 4) {
        const uint32_t listener = title_global<uint32_t>(p);
        CallS(at<uint32_t>(at<uint32_t>(listener, 0), 4), {id}, {{kEcx, listener}});
    }
    CallS(kZoneScriptsFree, {at<uint32_t>(rec, 0x74)});
    const uint32_t id2 = at<uint32_t>(rec, 0x74);
    CallS(kCodNoteFreeForZone, {}, {{kEbx, id2}});
    return CallS(kMemContextPop, {}, {{kEdx, title_global<uint32_t>(kMemContext)}, {kEbx, id2}});
}

// Stream_BeginZoneUnload(system, index): the zone at that index of the system (+0x38 its records) becomes the one
// unloading (+0x20 the index, +0x10 set, +0x354 its zone info, looked up once and kept), a kind 6 zone taken off the
// system's count (+0x578); its read cancelled if one is running, unload step 4 and request state 2 set, its cell
// meshes released. Returns what that leaves in eax
uint32_t Stream_BeginZoneUnload(uint32_t system, uint32_t index) {
    at<uint32_t>(system, 0x20) = index;
    at<uint32_t>(system, 0x10) = 1;
    const uint32_t rec = at<uint32_t>(system, index * 4 + 0x38);
    if (at<uint32_t>(rec, 0x78) == 0)
        at<uint32_t>(rec, 0x78) = CallS(kZoneInfo, {at<uint32_t>(rec, 0x74)},
                                        {{kEax, at<uint32_t>(rec, 0x74)}, {kEcx, title_global<uint32_t>(kMemContext)}});
    at<uint32_t>(system, 0x354) = at<uint32_t>(rec, 0x78);
    if (at<uint32_t>(rec, 0x48) == 6) at<uint32_t>(system, 0x578) -= 1;
    if (at<uint32_t>(rec, 0xDC) == 1) CallS(kRequestCancel, {rec});
    const uint32_t id = at<uint32_t>(rec, 0x74), cells = title_global<uint32_t>(kCellSystem);
    at<uint32_t>(rec, 0xE0) = 4;
    at<uint32_t>(rec, 0xDC) = 2;
    return CallS(kReleaseCellMeshes, {cells, id}, {{kEcx, id}, {kEdx, cells}});
}

// Stream_UpdateUnload(record): the zone's next unload step: 4 the managers told (then 5), 5 its resources released
// (then 6), 6 its memory freed and its zone info released. eax as the step leaves it (another step: the step less 6)
uint32_t Stream_UpdateUnload(uint32_t rec) {
    switch (at<uint32_t>(rec, 0xE0)) {
    case 4: {
        const uint32_t r = CallS(kNotifyManagers, {rec});
        at<uint32_t>(rec, 0xE0) = 5;
        return r;
    }
    case 5: {
        const uint32_t r = CallS(kReleaseZoneResources, {}, {{kEbx, rec}});
        at<uint32_t>(rec, 0xE0) = 6;
        return r;
    }
    case 6:
        CallS(kFreeZoneMemory, {rec}, {{kEbx, rec}});
        if (at<uint32_t>(rec, 0x78) == 0)
            at<uint32_t>(rec, 0x78) = CallS(kZoneInfo, {at<uint32_t>(rec, 0x74)},
                                            {{kEax, at<uint32_t>(rec, 0x74)}, {kEcx, title_global<uint32_t>(kMemContext)}});
        {
            const uint32_t handle = at<uint32_t>(at<uint32_t>(rec, 0x78), 4);
            return CallS(kZoneInfoRelease, {handle}, {{kEcx, at<uint32_t>(rec, 0x78)}, {kEdx, handle}});
        }
    default:
        return at<uint32_t>(rec, 0xE0) - 6;
    }
}

}  // namespace decomp

// Stream_ReleaseFonts: the manager in eax, the zone id in ecx
DECOMP_FUNC(0028CEF0) {
    ctx.eax = decomp::Stream_ReleaseFonts(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReleaseEffects: the manager in eax, the zone id in ecx
DECOMP_FUNC(0028CD60) {
    ctx.eax = decomp::Stream_ReleaseEffects(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReleaseZoneSkeletons(manager): the zone id in eax; stdcall
DECOMP_FUNC(0028CDE0) {
    ctx.eax = decomp::Stream_ReleaseZoneSkeletons(decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 8;
}

// Stream_ReleaseMeshFiles(manager, id): stdcall
DECOMP_FUNC(0028CE60) {
    ctx.eax = decomp::Stream_ReleaseMeshFiles(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// Stream_ReleaseTextures(manager): the zone id in eax; stdcall
DECOMP_FUNC(0028CF40) {
    ctx.eax = decomp::Stream_ReleaseTextures(decomp::Arg(ctx, 0), ctx.eax);
    ctx.esp += 8;
}

// Stream_ReleaseZoneResources: the zone record in ebx
DECOMP_FUNC(00290E70) {
    decomp::Stream_ReleaseZoneResources(ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// Stream_UnloadNotifyManagers(record): stdcall; eax what the context pop leaves
DECOMP_FUNC(00290F00) {
    ctx.eax = decomp::Stream_UnloadNotifyManagers(decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// Stream_BeginZoneUnload: the system in edi, the zone's index in eax
DECOMP_FUNC(00291280) {
    ctx.eax = decomp::Stream_BeginZoneUnload(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Stream_UpdateUnload: the zone record in eax
DECOMP_FUNC(00290F70) {
    ctx.eax = decomp::Stream_UpdateUnload(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
