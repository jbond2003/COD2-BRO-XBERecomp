// Reference only, not compiled: the readable versions of functions of src/decomp/qcommon/stream.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

// a zone manager's destructor that hands ngl its leftover manager (the setter's argument in eax): its vtable before
// and after the call, then the aligned delete. ecx and edx as they were unless the delete ran
void ZoneNglManager_Destruct(uint32_t entry, uint32_t self, uint32_t flags, uint32_t vtable, uint32_t setter,
                             uint32_t vtable_after) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(self, 0) = vtable;
    CallAt_managers(entry - 4, setter, {{&X86Context::eax, at<uint32_t>(self, 4)}}, {at<uint32_t>(self, 4)});
    at<uint32_t>(self, 0) = vtable_after;
    ctx.eax = Lo8(ctx.eax, uint8_t(flags));
    DeleteIf(entry, self, flags, kMemAlignedFree);
}

// a zone manager's destructor that makes its leftover manager the current one: the global, the vtable, the aligned
// delete
void ZoneCurrentManager_Destruct(uint32_t entry, uint32_t self, uint32_t flags, uint32_t global, uint32_t vtable) {
    t_ctx->eax = at<uint32_t>(self, 4);
    title_global<uint32_t>(global) = t_ctx->eax;
    at<uint32_t>(self, 0) = vtable;
    DeleteIf(entry, self, flags, kMemAlignedFree);
}

// ZoneGraph_Init: the zone graph registered, its 0x63 slots cleared, its vtable, its two -1/0 pairs at +0x1c4, its
// frame function added while the list has room, its list head at +0x190 cleared, and its console command added.
// Returns the graph; ecx and edx as Cmd_AddCommand leaves them
uint32_t ZoneGraph_Init(uint32_t entry, uint32_t graph) {
    ResourceManager_Register(graph);
    for (uint32_t i = 0; i < 0x63; i++) at<uint32_t>(graph, 4 + i * 4) = 0;
    at<uint32_t>(graph, 0) = kZoneGraphVtable;
    at<uint32_t>(graph, 0x1C4) = 0xFFFFFFFFu;
    at<uint32_t>(graph, 0x1C8) = 0;
    at<uint32_t>(graph, 0x1CC) = 0xFFFFFFFFu;
    at<uint32_t>(graph, 0x1D0) = 0;
    const int32_t frames = title_global<int32_t>(kFrameCallbackCount);
    if (frames < 0x20) {
        title_global<uint32_t>(kFrameCallbacks + uint32_t(frames) * 4) = kZoneGraphFrame;
        title_global<int32_t>(kFrameCallbackCount) += 1;
    }
    at<uint32_t>(graph, 0x190) = 0;
    at<uint32_t>(graph, 0x194) = 0;
    at<uint32_t>(graph, 0x190) = at<uint32_t>(graph, 0x190) & ~1u;
    CallAt_managers(entry - 4, kCmdAddCommand, {{&X86Context::eax, graph + 0x190}, {&X86Context::ecx, 0}, {&X86Context::edx, graph + 0x190}},
           {kZoneGraphName, kZoneGraphCommand});
    return graph;
}

// ZoneManagers_Destruct: the zone managers' vtables put back to their bases one by one, the leftover clip set, anim,
// skeleton and clip managers made current, the mesh, mesh file and texture managers handed to ngl, then
// ResourceManager_Destruct (a tail call: eax the texture manager, ecx the managers, edx the mesh file manager)
void ZoneManagers_Destruct(uint32_t entry, uint32_t self) {
    at<uint32_t>(self, 0) = 0x00838300;
    const uint32_t skel = at<uint32_t>(self, 0x50);
    at<uint32_t>(self, 0x4C) = 0x00838294;
    const uint32_t anim = at<uint32_t>(self, 0x44);
    at<uint32_t>(self, 0x40) = 0x008381F0;
    const uint32_t clip_set = at<uint32_t>(self, 0x38);
    at<uint32_t>(self, 0x34) = 0x008380F4;
    at<uint32_t>(self, 0x28) = 0x00838160;
    title_global<uint32_t>(kCurrentAnimManager) = anim;
    const uint32_t mesh = at<uint32_t>(self, 0x20);
    title_global<uint32_t>(kCurrentSkelManager) = skel;
    const uint32_t clip = at<uint32_t>(self, 0x2C);
    title_global<uint32_t>(kCurrentClipSetManager) = clip_set;
    title_global<uint32_t>(kCurrentClipManager) = clip;
    at<uint32_t>(self, 0x1C) = 0x008382B8;
    CallAt_managers(entry, kNglSetMeshManager, {{&X86Context::eax, clip}, {&X86Context::ecx, mesh}, {&X86Context::edx, clip_set}},
           {mesh});
    at<uint32_t>(self, 0x1C) = 0x00838228;
    const uint32_t mesh_file = at<uint32_t>(self, 0x14);
    at<uint32_t>(self, 0x10) = 0x00838184;
    CallAt_managers(entry - 4, kNglSetMeshFileManager, {{&X86Context::edx, mesh_file}}, {mesh_file});
    at<uint32_t>(self, 0x10) = 0x00838270;
    const uint32_t texture = at<uint32_t>(self, 0x08);
    at<uint32_t>(self, 0x04) = 0x0083813C;
    CallAt_managers(entry - 8, kNglSetTextureManager, {{&X86Context::eax, texture}}, {texture});
    at<uint32_t>(self, 0x04) = 0x008381CC;
    CallAt_managers(entry, kResourceManagerDestruct, {{&X86Context::ecx, self}}, {});
}

// MemStream_Destroy: the memory stream's vtable, its data freed when it owns it, then the base vtable. eax's low byte
// the ownership flag (eax the data, or Z_Free's eax, when it owns data)
void MemStream_Destroy(uint32_t entry, uint32_t stream) {
    X86Context& ctx = *t_ctx;
    const uint8_t owns = at<uint8_t>(stream, 0x10);
    ctx.eax = Lo8(ctx.eax, owns);
    at<uint32_t>(stream, 0) = kMemStreamVtable;
    if (owns != 0) {
        const uint32_t data = at<uint32_t>(stream, 4);
        ctx.eax = data;
        if (data != 0) CallAt_managers(entry - 4, kZFree, {}, {data});
    }
    at<uint32_t>(stream, 0) = kMemStreamBaseVtable;
}

// ZoneGraph_Init: the graph in esi
DECOMP_FUNC(0028F620) {
    ctx.eax = decomp::ZoneGraph_Init(ctx.esp, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

MANAGER_DELETING_DTOR(00025880, 0x00838308)  // ZoneGraphBase

// ZoneGraph_DeletingDtor: the graph in ecx, the flags on the stack (removed by the function); its vtable, its console
// command removed, the base's vtable, then as a manager
DECOMP_FUNC(000251C0) {
    const uint32_t self = ctx.ecx, flags = Arg(ctx, 0), entry = ctx.esp;
    decomp::at<uint32_t>(self, 0) = decomp::kZoneGraphVtable;
    decomp::CallAt_managers(entry - 4, decomp::kCmdRemoveCommand, {}, {decomp::kZoneGraphName});
    decomp::at<uint32_t>(self, 0) = decomp::kZoneGraphBaseVtable;
    decomp::CallAt_managers(entry - 4, decomp::kResourceManagerDestruct, {{&X86Context::ecx, self}}, {});
    decomp::DeleteIf(entry, self, flags, decomp::kZFree);
    ctx.esp += 8;
}

// ZoneManagers_Destruct: the managers in esi
DECOMP_FUNC(0028EB90) {
    decomp::ZoneManagers_Destruct(ctx.esp, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// ZoneManagers_DeletingDtor: the managers in ecx, the flags on the stack (removed by the function)
DECOMP_FUNC(000251A0) {
    const uint32_t self = ctx.ecx, flags = Arg(ctx, 0), entry = ctx.esp;
    decomp::ZoneManagers_Destruct(entry - 8, self);
    decomp::DeleteIf(entry, self, flags, decomp::kZFree);
    ctx.esp += 8;
}

// the zone texture, mesh file and mesh managers' deleting destructors: the manager in ecx, the flags on the stack
// (removed by the function)
DECOMP_FUNC(000258D0) {
    decomp::ZoneNglManager_Destruct(ctx.esp, ctx.ecx, Arg(ctx, 0), 0x0083813C, decomp::kNglSetTextureManager, 0x008381CC);
    ctx.esp += 8;
}

DECOMP_FUNC(00025930) {
    decomp::ZoneNglManager_Destruct(ctx.esp, ctx.ecx, Arg(ctx, 0), 0x00838184, decomp::kNglSetMeshFileManager, 0x00838270);
    ctx.esp += 8;
}

DECOMP_FUNC(00025990) {
    decomp::ZoneNglManager_Destruct(ctx.esp, ctx.ecx, Arg(ctx, 0), 0x008382B8, decomp::kNglSetMeshManager, 0x00838228);
    ctx.esp += 8;
}

// the zone clip, clip set, anim and skeleton managers' deleting destructors: the manager in ecx, the flags on the
// stack (removed by the function)
DECOMP_FUNC(000259F0) {
    decomp::ZoneCurrentManager_Destruct(ctx.esp, ctx.ecx, Arg(ctx, 0), decomp::kCurrentClipManager, 0x00838160);
    ctx.esp += 8;
}

DECOMP_FUNC(00025A40) {
    decomp::ZoneCurrentManager_Destruct(ctx.esp, ctx.ecx, Arg(ctx, 0), decomp::kCurrentClipSetManager, 0x008380F4);
    ctx.esp += 8;
}

DECOMP_FUNC(00025A90) {
    decomp::ZoneCurrentManager_Destruct(ctx.esp, ctx.ecx, Arg(ctx, 0), decomp::kCurrentAnimManager, 0x008381F0);
    ctx.esp += 8;
}

DECOMP_FUNC(00025AE0) {
    decomp::ZoneCurrentManager_Destruct(ctx.esp, ctx.ecx, Arg(ctx, 0), decomp::kCurrentSkelManager, 0x00838294);
    ctx.esp += 8;
}

// MemStream_Init: the stream in ecx, the data and its size on the stack (removed by the function); position 0, not
// owning its data. eax the stream, ecx 0, edx the size
DECOMP_FUNC(000554B0) {
    const uint32_t stream = ctx.ecx, data = Arg(ctx, 0), size = Arg(ctx, 1);
    decomp::at<uint32_t>(stream, 4) = data;
    decomp::at<uint32_t>(stream, 0) = decomp::kMemStreamVtable;
    decomp::at<uint32_t>(stream, 8) = size;
    decomp::at<uint32_t>(stream, 0x0C) = 0;
    decomp::at<uint8_t>(stream, 0x10) = 0;
    ctx.eax = stream, ctx.ecx = 0, ctx.edx = size;
    ctx.esp += 12;
}

// MemStream_Destroy: the stream in ecx
DECOMP_FUNC(000554E0) {
    decomp::MemStream_Destroy(ctx.esp, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// MemStream_DeletingDestroy: the stream in ecx, the flags on the stack (removed by the function)
DECOMP_FUNC(000555F0) {
    const uint32_t self = ctx.ecx, flags = Arg(ctx, 0), entry = ctx.esp;
    decomp::MemStream_Destroy(entry, self);
    decomp::DeleteIf(entry, self, flags, decomp::kZFree);
    ctx.esp += 8;
}

constexpr uint32_t kRelocateAnimTrees = 0x002AEAB0;   // Stream_RelocateAnimTrees(esi data; manager)

constexpr uint32_t kAnimTreeManager = 0x0095F524;

// StreamMem_Free: each of the stream memory's slots checked (a debug break for a slot not in use, or one in use and
// marked in the second map), then its table freed. eax the slot count read last (Z_Free's when it ran), ecx the last
// slot's word index
void StreamMem_Free(uint32_t entry, uint32_t mem) {
    X86Context& ctx = *t_ctx;
    ctx.eax = at<uint32_t>(mem, 0x10);
    for (uint32_t i = 0; i < ctx.eax; ) {
        const uint32_t bit = 1u << (i & 0x1F);
        const uint32_t word = uint32_t(int32_t(i) >> 5);
        ctx.ecx = word;
        if ((at<uint32_t>(mem, word * 4) & bit) == 0 || (at<uint32_t>(mem, word * 4 + 8) & bit) != 0)
            CallAt_qcommon_glue(entry - 8, kBreakIfSet, {{&X86Context::eax, bit}, {&X86Context::esi, i}, {&X86Context::edi, mem}}, {});
        ctx.eax = at<uint32_t>(mem, 0x10);
        i++;
    }
    const uint32_t table = at<uint32_t>(mem, 0x18);
    if (table != 0) CallAt_qcommon_glue(entry - 8, kZFree, {}, {table});
}

// Stream_LoadAtrb: (name, data, size, zone): the anim trees relocated into their manager
DECOMP_HOOKED_FUNC(002AEB70) {
    const uint32_t manager = decomp::title_global<uint32_t>(decomp::kAnimTreeManager);
    decomp::CallAt_qcommon_glue(ctx.esp - 4, decomp::kRelocateAnimTrees, {{&X86Context::eax, manager}, {&X86Context::esi, Arg(ctx, 1)}},
                   {manager});
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadDcg: (name, data, size, zone): the dcg relocated into its table at the zone
DECOMP_FUNC(002CABA0) {
    const uint32_t table = decomp::title_global<uint32_t>(decomp::kDcgTable);
    decomp::CallAt_qcommon_glue(ctx.esp, decomp::kRelocateDcg, {{&X86Context::eax, Arg(ctx, 1)}, {&X86Context::ecx, table}},
                   {table, Arg(ctx, 3)});
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadCg: (name, data, size, zone): the world's collision tree loaded for the zone
DECOMP_FUNC(002D0D40) {
    decomp::CallAt_qcommon_glue(ctx.esp - 8, decomp::kLoadWorldTree,
                   {{&X86Context::eax, Arg(ctx, 3)}, {&X86Context::ebx, decomp::title_global<uint32_t>(decomp::kWorldTreeManager)},
                    {&X86Context::edi, Arg(ctx, 1)}},
                   {Arg(ctx, 3)});
    decomp::ReturnCdecl(ctx);
}

// StreamMem_Free: the stream memory in eax
DECOMP_FUNC(0028EF40) {
    decomp::StreamMem_Free(ctx.esp, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from qcommon_misc.cpp ----
// The common engine's odds and ends: a block copy that touches its source first, a path built from the game folder,
// a base folder and a name, the command tokenizer, an info string's key set, a localized string's text, items taken
// out of an array, the floats' byte order helpers, the heap's summary taken and dropped, and a stream chunk that
// needs no loading, and a save header checked against the game's magic and version; also a big info string's key set.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.

// Stream_LoadSpace: a zone's space chunk needs no loading: it does nothing
DECOMP_FUNC(0028BEA0) {
    decomp::ReturnCdecl(ctx);
}

void Zone_UpdatePriority(X86Context& c, uint32_t zone);

// ZoneRecord_GetContext: the zone record's memory context (+0x78), looked up first (0x0028e550 on the manager at
// 0x0095f638, by the record's zone id +0x74) and kept there when it has none; eax, ecx and edx as the lookup leaves
// them when it runs
uint32_t ZoneRecord_GetContext(X86Context& c, uint32_t record) {
    if (at<uint32_t>(record, 0x78) == 0) {
        const uint32_t id = at<uint32_t>(record, 0x74);
        const uint32_t mgr = title_global<uint32_t>(0x0095F638);
        at<uint32_t>(record, 0x78) = CallScratch(0x0028E550, {{&X86Context::eax, id}, {&X86Context::ecx, mgr}}, {id});
    }
    return at<uint32_t>(record, 0x78);
}

// Pak_ResetZoneDistances: every zone of the pak (in esi; +0x18 its zone list: +0x10 count, +0x14 zones) put back to
// the far distance 0x0082eed0 (+0x30), and its second distance (+0x34) too when asked
void Pak_ResetZoneDistances(X86Context& ctx, uint32_t pak, uint8_t both, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebx;  // its pushes
    uint32_t list = at<uint32_t>(pak, 0x18) + 0x10;
    ctx.edx = at<uint32_t>(list, 0);
    ctx.ecx = list;
    ctx.eax = 0;
    if (int32_t(ctx.edx) <= 0) return;
    at<uint32_t>(esp0, -8) = ctx.edi;
    const uint32_t far = title_global<uint32_t>(0x0082EED0);
    uint32_t i = 0;
    do {
        uint32_t index = i < at<uint32_t>(list, 0) ? i : 0;
        at<uint32_t>(at<uint32_t>(at<uint32_t>(list, 4), index * 4), 0x30) = far;
        if (both) {
            list = at<uint32_t>(pak, 0x18) + 0x10;
            index = i < at<uint32_t>(list, 0) ? i : 0;
            at<uint32_t>(at<uint32_t>(at<uint32_t>(list, 4), index * 4), 0x34) = far;
        }
        list = at<uint32_t>(pak, 0x18) + 0x10;
        ctx.edx = at<uint32_t>(list, 0);
        i++;
    } while (int32_t(i) < int32_t(ctx.edx));
    ctx.eax = i, ctx.ecx = list;
    ctx.xmm[0].u[0] = far, ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
}

// Stream_FindZoneRawFile: a raw file of the pak's zone (the zone's record at pak +0x5c + 4 * zone) found by its
// name's hash (0x0001d830 of the name, 0 for no name) in the zone's file map (+0xd8, found by 0x000231f0): its data
// and size (the record's first two words, the record at +0xe4 + 8 * index + 4, index 0 when out of range +0xe0) into
// *data and *size; false (al 0) for none. The hash is kept in the pushed ecx slot, which the game pops back into ecx
uint32_t Stream_FindZoneRawFile(X86Context& ctx, uint32_t name, uint32_t zone, uint32_t pak, uint32_t esp0) {
    const uint32_t slot = esp0 - 4;
    at<uint32_t>(slot, 0) = zone;
    at<uint32_t>(esp0, -8) = ctx.esi;
    uint32_t eax = name;
    auto fail = [&]() {
        ctx.ecx = at<uint32_t>(slot, 0);
        return eax & ~0xFFu;
    };
    if (zone == 0xFFFFFFFFu) return fail();
    const uint32_t rec = at<uint32_t>(pak + zone * 4, 0x5C);
    if (rec == 0) return fail();
    at<uint32_t>(esp0, -0x0C) = ctx.edi;
    at<uint32_t>(slot, 0) = 0;
    const uint32_t map = rec + 0xD8;
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 0x0C;
    if (name != 0) {
        at<uint32_t>(slot, 0) = CallScratch(0x0001D830, {{&X86Context::eax, name}, {&X86Context::esi, rec},
                                                         {&X86Context::edi, map}}, {});
        kernel::W32(esp0 - 0x10, 0x0028EA47);
    }
    eax = CallScratch(0x000231F0, {{&X86Context::esi, rec}, {&X86Context::edi, map}}, {map, slot});
    ctx.esp = esp;
    kernel::W32(esp0 - 0x18, 0x0028EA56);
    if (eax == 0) return fail();
    eax = at<uint32_t>(eax, 0);
    if (eax == 0xFFFFFFFFu) return fail();
    if (!(eax < at<uint32_t>(rec, 0xE0))) eax = 0;
    ctx.ecx = at<uint32_t>(rec, 0xE4);
    eax = ctx.ecx + eax * 8 + 4;
    if (eax == 0) return fail();
    ctx.edx = at<uint32_t>(eax, 0);
    ctx.ecx = at<uint32_t>(ctx.edx, 0);
    ctx.edx = at<uint32_t>(esp0, 4);
    at<uint32_t>(ctx.edx, 0) = ctx.ecx;
    eax = at<uint32_t>(eax, 0);
    ctx.ecx = at<uint32_t>(eax, 4);
    ctx.edx = at<uint32_t>(esp0, 8);
    at<uint32_t>(ctx.edx, 0) = ctx.ecx;
    ctx.ecx = at<uint32_t>(slot, 0);
    return (eax & ~0xFFu) | 1;
}

// ZoneStringMap_Lookup: a name (the string at key) looked up in the string maps (+8: count, then 8-byte entries of
// name and index; 0x000249a0) of the zones to search from zone (0x0028fb10, into the frame's list); the first found
// gives *out = the record's table (+0x14) at its index (index 0 when out of range +0x10), and *zone_out (when not 0)
// the zone it was found in; else *out = 0. Returns out; ecx and edx as the game leaves them
uint32_t ZoneStringMap_Lookup(X86Context& ctx, uint32_t zone, uint32_t esp0) {
    const uint32_t zones = at<uint32_t>(esp0, 4), out = at<uint32_t>(esp0, 8), zone_out = at<uint32_t>(esp0, 0x14);
    if (zone == 0xFFFFFFFFu) {
        at<uint32_t>(out, 0) = 0;
        return out;
    }
    const uint32_t list = esp0 - 0x84;
    at<uint32_t>(esp0, -0x88) = ctx.ebx;
    at<uint32_t>(esp0, -0x8C) = ctx.ebp;
    at<uint32_t>(esp0, -0x90) = ctx.esi;
    at<uint32_t>(esp0, -0x94) = ctx.edi;
    at<uint32_t>(list, 0) = 0;
    const uint32_t esp = ctx.esp;
    ctx.esp = esp0 - 0x94;
    CallScratch(0x0028FB10, {{&X86Context::esi, list}, {&X86Context::ebp, 0}}, {});
    kernel::W32(esp0 - 0x98, 0x0002BFB4);
    for (int32_t i = 0; i < at<int32_t>(list, 0); i++) {
        const uint32_t id = at<uint32_t>(list, 4 + uint32_t(i) * 4);
        if (id == 0xFFFFFFFFu) continue;
        const uint32_t rec = at<uint32_t>(zones + id * 4, 4);
        if (rec == 0) continue;
        const uint32_t found = CallScratch(0x000249A0, {{&X86Context::eax, zones}, {&X86Context::ecx, esp0 + 0x0C},
                                                        {&X86Context::ebx, rec + 8},
                                                        {&X86Context::esi, rec}, {&X86Context::edi, id},
                                                        {&X86Context::ebp, uint32_t(i)}}, {esp0 + 0x0C});
        kernel::W32(esp0 - 0x9C, 0x0002BFE8);
        if (found != 0) {
            ctx.esp = esp;
            ctx.ecx = zone_out;
            uint32_t index = at<uint32_t>(found, 0);
            if (zone_out != 0) at<uint32_t>(zone_out, 0) = id;
            if (!(index < at<uint32_t>(rec, 0x10))) index = 0;
            ctx.edx = at<uint32_t>(rec, 0x14);
            ctx.ecx = at<uint32_t>(ctx.edx + index * 4, 0);
            at<uint32_t>(out, 0) = ctx.ecx;
            return out;
        }
    }
    ctx.esp = esp;
    at<uint32_t>(out, 0) = 0;
    return out;
}

uint32_t Stream_AddTextureToZone(X86Context& c, uint32_t pak, uint32_t asset, uint32_t slot) {
    const uint32_t zone = MemContext_CurrentZone(c);
    const uint32_t rec = at<uint32_t>(pak, zone * 4 + 0x5C);
    const uint32_t entry = ZoneAsset_Slot(c, rec, 0x08, 0x10, 0x14, at<uint32_t>(asset, 0x54), asset + 0x58, slot);
    if (entry == 0) return 0;
    const uint32_t old = at<uint32_t>(entry, 0);
    at<uint32_t>(entry, 0) = asset;
    return old;
}

// the chain in eax, the bits in ebx
DECOMP_FUNC(00055AB0) {
    decomp::Pack_RelocateChain(ctx, ctx.eax, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the table in ecx, the base on the stack (removed by the function)
DECOMP_FUNC(00055B00) {
    decomp::Pack_RelocateTable(ctx, ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the memory context in esi, the id in edi
DECOMP_FUNC(0028F6C0) {
    ctx.eax = decomp::MemContext_Push(ctx, ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// the point in eax, the box in ecx
DECOMP_FUNC(00024CB0) {
    ctx.eax = decomp::Stream_BoundsContainPoint(ctx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the volume in esi, the point in edx
DECOMP_FUNC(00024D30) {
    ctx.eax = decomp::Stream_NearestPoint(ctx, ctx.esi, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// the point in ebx, the list on the stack (removed by the function; the game keeps its answer in that slot)
DECOMP_FUNC(00024DA0) {
    ctx.eax = decomp::Stream_PickVolumePoint(ctx, Arg(ctx, 0), ctx.ebx, ctx.esp + 4);
    ctx.esp += 8;
}

// the boxes in edi, the point on the stack (removed by the function)
DECOMP_FUNC(00024DF0) {
    ctx.eax = decomp::Stream_PointInAnyBox(ctx, ctx.edi, Arg(ctx, 0));
    ctx.esp += 8;
}

// the record in ecx, the value in edx
DECOMP_FUNC(00024E40) {
    decomp::Stream_SetLoadProgress(ctx, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// ZoneTextureMap_Lookup: the manager in edi, the key in ecx, the name in eax
DECOMP_FUNC(00024ED0) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x08, 0x10, 0x14, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// ZoneMeshFileMap_Lookup: the manager in edi, the key in ecx, the name in eax
DECOMP_FUNC(00024FC0) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x38, 0x40, 0x44, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// MemContext_Pop: the context in edx
DECOMP_FUNC(0028C690) {
    ctx.eax = decomp::MemContext_Pop(ctx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// Zone_Release_r: ecx passed on to each call, the zone on the stack (removed by the function)
DECOMP_FUNC(0028C780) {
    decomp::Zone_AdjustRefs_r(ctx, Arg(ctx, 0), 0xFFFFFFFFu);
    ctx.esp += 8;
}

// Zone_AddRef_r: ecx passed on to each call, the zone on the stack (removed by the function)
DECOMP_FUNC(0028C7D0) {
    decomp::Zone_AdjustRefs_r(ctx, Arg(ctx, 0), 1);
    ctx.esp += 8;
}

// the zone in esi, the pak on the stack (removed by the function)
DECOMP_FUNC(0028C820) {
    ctx.eax = decomp::Zone_FindUnloadedChild(ctx, ctx.esi, Arg(ctx, 0));
    ctx.esp += 8;
}

// the zone in ecx; the priority in xmm0
DECOMP_FUNC(0028C870) {
    decomp::Zone_UpdatePriority(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the request in ecx
DECOMP_FUNC(0028C240) {
    decomp::Stream_SeekNextItem(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the memory in ecx, the bit sets in edi
DECOMP_FUNC(0028D480) {
    ctx.eax = decomp::StreamMem_CountUsed(ctx, ctx.ecx, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReadInt: the stream in ecx
DECOMP_FUNC(000557C0) {
    ctx.eax = decomp::Stream_ReadInt(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReadFloat: the stream in ecx; the float on the x87 stack
DECOMP_FUNC(00055840) {
    ctx.eax = decomp::Stream_ReadFloat(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Stream_ReadString: the stream in ecx; buf, len and max on the stack (removed by the function)
DECOMP_FUNC(00055880) {
    ctx.eax = decomp::Stream_ReadString(ctx, ctx.ecx, ctx.esp);
    ctx.esp += 4 + 12;
}

// MemStream_Read: the stream in ecx; buf and n on the stack (removed by the function)
DECOMP_FUNC(00055590) {
    using decomp::Arg;
    ctx.eax = decomp::MemStream_Read(ctx, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}

// Stream_ReadUInt: the same code; the stream in ecx
DECOMP_FUNC(00055800) {
    ctx.eax = decomp::Stream_ReadInt(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the zone record in esi
DECOMP_FUNC(0028D8B0) {
    ctx.eax = decomp::ZoneRecord_GetContext(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the memory in edx, four words on the stack (removed by the function)
DECOMP_FUNC(0028D360) {
    ctx.eax = decomp::StreamMem_HasSpace(ctx, ctx.esp);
    ctx.esp += 0x14;
}

// the pak in ecx; the zone, the distance and the force flag on the stack (removed by the function)
DECOMP_FUNC(0028CA10) {
    decomp::Zone_SetDistance_r(ctx, ctx.ecx, ctx.esp);
    ctx.esp += 16;
}

// the pak in esi, the flag on the stack (removed by the function)
DECOMP_FUNC(0028CA90) {
    decomp::Pak_ResetZoneDistances(ctx, ctx.esi, uint8_t(decomp::Arg(ctx, 0)), ctx.esp);
    ctx.esp += 8;
}

// the name in eax, the zone in ecx, the pak in edx, data and size on the stack (removed by the function)
DECOMP_FUNC(0028EA20) {
    ctx.eax = decomp::Stream_FindZoneRawFile(ctx, ctx.eax, ctx.ecx, ctx.edx, ctx.esp);
    ctx.esp += 12;
}

// Stream_FindMeshFile, Stream_FindMapA8: the name in ebx; the zones, the pak and the active flag on the stack (four
// arguments, removed by the function)
DECOMP_FUNC(00290400) {
    ctx.eax = decomp::Stream_FindInSearchZones(ctx, ctx.esp, 0x0095F635, 0x00024FC0, 0x00290440, 0x00290452,
                                               0x00290482);
    ctx.esp += 0x14;
}

DECOMP_FUNC(00290350) {
    ctx.eax = decomp::Stream_FindInSearchZones(ctx, ctx.esp, 0x0095F636, 0x000250B0, 0x00290390, 0x002903A2,
                                               0x002903D2);
    ctx.esp += 0x14;
}

// the zone in edx; the zones, out, the key (by its slot), one more word and the zone out on the stack (removed by
// the function)
DECOMP_FUNC(0002BF80) {
    ctx.eax = decomp::ZoneStringMap_Lookup(ctx, ctx.edx, ctx.esp);
    ctx.esp += 0x18;
}

// Stream_AddSkelToZone: the asset in esi, the pak on the stack (removed by the function)
DECOMP_FUNC(0028E690) {
    ctx.eax = decomp::Stream_AddNamedAssetToZone(ctx, Arg(ctx, 0), ctx.esi, 0x08, 0x00025100);
    ctx.esp += 8;
}

// Stream_AddClipToZone: the asset in esi, the pak on the stack (removed by the function)
DECOMP_FUNC(0028E740) {
    ctx.eax = decomp::Stream_AddNamedAssetToZone(ctx, Arg(ctx, 0), ctx.esi, 0x08, 0x00025060);
    ctx.esp += 8;
}

// Stream_AddAnimToZone: the asset in esi, the pak on the stack (removed by the function)
DECOMP_FUNC(0028E790) {
    ctx.eax = decomp::Stream_AddNamedAssetToZone(ctx, Arg(ctx, 0), ctx.esi, 0x10, 0x00025010);
    ctx.esp += 8;
}

// Stream_AddMeshFileToZone: the pak and the asset on the stack (removed by the function; the key kept in the
// asset's slot)
DECOMP_FUNC(0028E7E0) {
    ctx.eax = decomp::Stream_AddMeshFileToZone(ctx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp + 8);
    ctx.esp += 12;
}

// Stream_AddMeshToZone: the pak and the asset's pointer on the stack (removed by the function; the key kept in the
// pak's slot)
DECOMP_FUNC(0028E880) {
    ctx.eax = decomp::Stream_AddMeshToZone(ctx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp + 4);
    ctx.esp += 12;
}

// Stream_AddTextureToZone: the pak and the asset on the stack (removed by the function; the key kept in the asset's
// slot)
DECOMP_FUNC(0028E930) {
    ctx.eax = decomp::Stream_AddTextureToZone(ctx, Arg(ctx, 0), Arg(ctx, 1), ctx.esp + 8);
    ctx.esp += 12;
}

// ZoneTextureManager_Add, ZoneMeshFileManager_Add, ZoneMeshManager_Add, ZoneClipManager_Add, ZoneAnimManager_Add,
// ZoneSkelManager_Add: the manager in ecx, the asset on the stack
// (removed by the function)
DECOMP_FUNC(00025B50) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E930, false);
    ctx.esp += 8;
}

DECOMP_FUNC(00025BF0) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E7E0, false);
    ctx.esp += 8;
}

DECOMP_FUNC(00025C90) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E880, false);
    ctx.esp += 8;
}

DECOMP_FUNC(00025D30) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E740, true);
    ctx.esp += 8;
}

DECOMP_FUNC(00025E70) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E790, true);
    ctx.esp += 8;
}

DECOMP_FUNC(00025F10) {
    ctx.eax = decomp::ZoneManager_Add(ctx, ctx.ecx, Arg(ctx, 0), 0x0028E690, true);
    ctx.esp += 8;
}

// the zone in edx, the list in esi
DECOMP_FUNC(0028FB10) {
    decomp::Stream_ListSearchZones(ctx, ctx.edx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the size in ebx
DECOMP_FUNC(0028BEB0) {
    ctx.eax = decomp::Stream_Alloc(ctx, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

// the memory context in esi, the block's start in eax, its size on the stack (removed by the function)
DECOMP_FUNC(0028C1C0) {
    decomp::Stream_AddFreeBlock(ctx, ctx.esi, ctx.eax, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the memory in edx; out on the stack, removed by the function
DECOMP_FUNC(0028D150) {
    decomp::StreamMem_CountFree(ctx, ctx.edx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the bits in edi; the memory, out and n on the stack, removed by the function
DECOMP_FUNC(0028D390) {
    decomp::StreamMem_GetBlock(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 12, ctx.edi);
    ctx.esp += 4 + 12;
}

// the type's name in eax; the loader in eax
DECOMP_FUNC(00292420) {
    ctx.eax = decomp::Stream_GetLoadHandler(ctx, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the source in edx; the destination and n on the stack, removed by the function
DECOMP_FUNC(0028D4C0) {
    decomp::StreamMem_MoveSlots(ctx, ctx.edx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 4 + 8;
}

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

// a file whose pointer table's offset is at +off: the table relocated against the file
void RelocateTable(uint32_t data, uint32_t off) {
    const uint32_t table = Reloc(data, off);
    CallScratch(kRelocateTable, {{&X86Context::ecx, table}}, {data});
}

// Stream_LoadLgrid: a light grid's four offsets relocated, the grid put in its manager's slot. eax the grid, ecx
// the slot, edx the manager
void Stream_LoadLgrid(uint32_t data, uint32_t slot) {
    X86Context& ctx = *t_ctx;
    Reloc(data, 0x00);
    Reloc(data, 0x08);
    Reloc(data, 0x10);
    Reloc(data, 0x18);
    ctx.edx = title_global<uint32_t>(0x0095F6A0);
    ctx.ecx = slot;
    at<uint32_t>(ctx.edx, 4 + slot * 4) = data;
    ctx.eax = data;
}

// a file with a pointer table at +0x18 put in slot +4 of a manager (Stream_LoadAitb, Stream_LoadDb). eax the slot
void Stream_LoadTabled(uint32_t manager_va, uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(manager_va);
    RelocateTable(data, 0x18);
    t_ctx->eax = slot;
    at<uint32_t>(manager, 4 + slot * 4) = data;
}

// Stream_LoadIb: an index buffer (pointer table at +0xe8) put in the texture manager's slot +0x5c. eax the slot
void Stream_LoadIb(uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(0x0095F630);
    RelocateTable(data, 0xE8);
    t_ctx->eax = slot;
    at<uint32_t>(manager, 0x5C + slot * 4) = data;
}

// Stream_LoadBmips: the mip bank (pointer table at +0x14) given its slot (+8) and made the texture manager's
// (+0x58). eax the slot
void Stream_LoadBmips(uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(0x0095F630);
    RelocateTable(data, 0x14);
    t_ctx->eax = slot;
    at<uint32_t>(data, 0x08) = slot;
    at<uint32_t>(manager, 0x58) = data;
}

// Stream_LoadLpth: a path file's four offsets relocated; a type 9 file is made the game's level path (+0x194 of
// the level) and the level's path set up. eax the file (or the setup's result), ecx its type, edx the last offset
void Stream_LoadLpth(uint32_t data) {
    X86Context& ctx = *t_ctx;
    Reloc(data, 0x14);
    Reloc(data, 0x10);
    Reloc(data, 0x18);
    ctx.edx = Reloc(data, 0x1C);
    ctx.ecx = at<uint32_t>(data, 0);
    ctx.eax = data;
    if (ctx.ecx == 9) {
        const uint32_t level = title_global<uint32_t>(0x0095F4F4);
        at<uint32_t>(level, 0x194) = data;
        CallScratch(0x002C0B80, {{&X86Context::eax, data}, {&X86Context::esi, level}}, {});
    }
}

// Stream_LoadXmb: a model's table (+0x18) relocated, its parts resolved (Stream_ResolveXmbParts, the model in ebx),
// the model put in its manager's slot
void Stream_LoadXmb(uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(0x0095F6AC);
    const uint32_t table = Reloc(data, 0x18);
    CallScratch(kRelocateTable, {{&X86Context::ecx, table}, {&X86Context::edx, table}}, {data});
    CallScratch(0x0023CFB0, {{&X86Context::ebx, data}, {&X86Context::esi, manager}, {&X86Context::edi, slot}}, {slot});
    at<uint32_t>(manager, 4 + slot * 4) = data;
}

// Stream_LoadXmpb: a skinned model's table (+0x18) relocated, its skeletons resolved (Stream_ResolveXmpbSkeletons),
// the model put in its manager's slot
void Stream_LoadXmpb(uint32_t data, uint32_t slot) {
    const uint32_t manager = title_global<uint32_t>(0x0095F6B0);
    const uint32_t table = Reloc(data, 0x18);
    CallScratch(kRelocateTable, {{&X86Context::ecx, table}, {&X86Context::ebx, table}, {&X86Context::esi, data},
                                 {&X86Context::edi, manager}}, {data});
    CallScratch(0x00241D00, {{&X86Context::ebx, slot}, {&X86Context::esi, data}, {&X86Context::edi, manager}},
                {data, slot});
    at<uint32_t>(manager, 4 + slot * 4) = data;
}

// the loaders' arguments on the stack: the zone, the file's data, its size and its slot

DECOMP_FUNC(0028D0E0) {
    decomp::Stream_LoadLgrid(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028D120) {
    decomp::Stream_LoadTabled(0x0095F718, decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadFli: the list file read for the zone manager (Pak_ParseFli: the file in eax, the zone manager in ecx)
DECOMP_FUNC(0028E030) {
    decomp::CallScratch(0x0028CBD0, {{&X86Context::eax, decomp::Arg(ctx, 1)},
                                     {&X86Context::ecx, decomp::title_global<uint32_t>(0x0095F638)}}, {});
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028EE20) {
    decomp::Stream_LoadTabled(0x0095F5A8, decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028EE50) {
    decomp::Stream_LoadIb(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0028EE80) {
    decomp::Stream_LoadBmips(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadFdf: the font registered with the texture manager (Stream_RegisterFont, the zone in ebx)
DECOMP_FUNC(0028FC60) {
    using decomp::Arg;
    ctx.eax = decomp::CallScratch(0x0028FBE0, {{&X86Context::eax, Arg(ctx, 3)}, {&X86Context::ecx, Arg(ctx, 1)}, {&X86Context::edx, decomp::title_global<uint32_t>(0x0095F630)}, {&X86Context::ebx, Arg(ctx, 0)}},
                                  {decomp::title_global<uint32_t>(0x0095F630), Arg(ctx, 1), Arg(ctx, 3)});
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(002906F0) {
    decomp::Stream_LoadLpth(decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00290730) {
    decomp::Stream_LoadXmb(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadZpth: the zone's path file handed to the level (0x2c6030: the file in eax, the size in ebx)
DECOMP_FUNC(00290DF0) {
    using decomp::Arg;
    decomp::CallScratch(0x002C6030, {{&X86Context::eax, Arg(ctx, 0)}, {&X86Context::ebx, Arg(ctx, 1)}},
                        {decomp::title_global<uint32_t>(0x0095F4F4)});
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00291300) {
    decomp::Stream_LoadXmpb(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadZbb: the zone's bounding boxes parsed (Stream_ParseZbb, removing its arguments)
DECOMP_FUNC(00291920) {
    using decomp::Arg;
    ctx.eax = decomp::CallScratch(0x00291610, {{&X86Context::eax, Arg(ctx, 3)}, {&X86Context::ecx, Arg(ctx, 1)}, {&X86Context::edx, decomp::title_global<uint32_t>(0x0095F640)}}, {decomp::title_global<uint32_t>(0x0095F640), Arg(ctx, 1), Arg(ctx, 3)});
    decomp::ReturnCdecl(ctx);
}

// Stream_LoadCfgstr and Stream_LoadDlg: config strings and dialogs, a pointer table at +0x18, put in their managers'
// slots
DECOMP_FUNC(00298570) {
    decomp::Stream_LoadTabled(0x0095F5D4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00299250) {
    decomp::Stream_LoadTabled(0x0095F5AC, decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// ZoneTextureManager_Find (ecx the manager, the name on the stack; ret 4)
DECOMP_FUNC(00025B10) { decomp::ZoneManager_Find(ctx, decomp::Kind::Texture); }

// ZoneMeshFileManager_Find (ecx the manager, the name on the stack; ret 4)
DECOMP_FUNC(00025BB0) { decomp::ZoneManager_Find(ctx, decomp::Kind::MeshFile); }

// ZoneMeshManager_Find (ecx the manager, the name on the stack; ret 4)
DECOMP_FUNC(00025C50) { decomp::ZoneManager_Find(ctx, decomp::Kind::Mesh); }

// ZoneAnimManager_Find (ecx the manager, the name on the stack; ret 4)
DECOMP_FUNC(00025E30) { decomp::ZoneManager_Find(ctx, decomp::Kind::Anim); }

// ZoneSkelManager_Find (ecx the manager, the name on the stack; ret 4)
DECOMP_FUNC(00025ED0) { decomp::ZoneManager_Find(ctx, decomp::Kind::Skel); }

// the zone on top of a zone manager's stack of zones (count +0x374, entries +0x378): the last entry (the first when
// the count is 0 or less after the decrement); ecx and edx as the game's index masking leaves them
uint32_t ZoneStackTop(uint32_t mgr, uint32_t count_off, uint32_t& mask) {
    int32_t i = int32_t(at<uint32_t>(mgr, count_off)) - 1;
    mask = (i <= 0) ? 0u : 0xFFFFFFFFu;
    i &= int32_t(mask);
    return at<uint32_t>(mgr, count_off + 4 + uint32_t(i) * 4);
}

// Stream_LoadSpg: a sprite group put in the first free one of the 32 entries (12 bytes from +4, -1 free) of its
// table: the slot and the group kept, the group's pointer table (+0x18) relocated against it. With none free the
// game asserts and writes through a null entry
void Stream_LoadSpg(uint32_t data, uint32_t slot) {
    X86Context& ctx = *t_ctx;
    const uint32_t table = title_global<uint32_t>(0x0095F564);
    uint32_t entry = 0;
    uint32_t i = 0;
    for (; int32_t(i) < 0x20; i++) {
        if (at<uint32_t>(table + 4 + i * 12, 0) == 0xFFFFFFFFu) break;
    }
    if (i < 0x20) {
        entry = table + 4 + i * 12;
    } else {
        CallScratch(kAssert, {{&X86Context::eax, i}, {&X86Context::ecx, table + 4 + i * 12}, {&X86Context::edx, table}},
                    {});
        entry = 0;
    }
    at<uint32_t>(entry, 0) = slot;
    at<uint32_t>(entry, 8) = data;
    const uint32_t ptrs = at<uint32_t>(data, 0x18) + data;
    at<uint32_t>(data, 0x18) = ptrs;
    ctx.eax = CallScratch(kRelocateTable, {{&X86Context::eax, data}, {&X86Context::ecx, ptrs}, {&X86Context::edx, ptrs}},
                          {data});
}

// MemContext_AddFreeBlock: a block handed to the context's free list (0x28c1c0, which may make a block record but answers 0);
// the record made is linked after the context's last block record (+0x490 the next) when there is one. The answer the
// new record (eax)
uint32_t MemContext_AddFreeBlock(uint32_t context, uint32_t block, uint32_t edx) {
    X86Context& ctx = *t_ctx;
    uint32_t last = 0;
    uint32_t ecx = ctx.ecx;
    if (at<uint32_t>(context, 0x8C)) last = ZoneStackTop(context, 0x8C, ecx);
    const uint32_t rec = CallScratch(0x0028C1C0, {{&X86Context::eax, block}, {&X86Context::ecx, ecx},
                                                  {&X86Context::edx, edx}, {&X86Context::esi, context},
                                                  {&X86Context::edi, last}}, {edx});
    if (rec && last) {
        ctx.ecx = at<uint32_t>(last, 0x490);
        at<uint32_t>(rec, 0x490) = ctx.ecx;
        at<uint32_t>(last, 0x490) = rec;
    }
    return rec;
}

// FixedStr512_BaseName: a path's base name (0x44500, into a 512-byte string on the stack) copied into the fixed
// string in esi (0x44370, its length word at +0x1fe); the answer esi
uint32_t FixedStr512_BaseName(uint32_t dst, uint32_t src, uint32_t arg, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = entry - 0x208;
    GameEsp esp(frame);
    at<uint16_t>(frame, 0x206) = 0;
    at<uint8_t>(frame, 8) = 0;
    CallScratch(0x00044500, {{&X86Context::eax, frame + 4}, {&X86Context::ecx, frame + 8},
                             {&X86Context::edx, at<uint16_t>(src, 0x1FE)}},
                {frame + 8, frame + 4, src, at<uint16_t>(src, 0x1FE), arg});
    const uint32_t len = at<uint32_t>(frame, 4);
    at<uint16_t>(frame, 0x206) = uint16_t(len);
    CallScratch(0x00044370, {{&X86Context::eax, frame + 8}, {&X86Context::ecx, frame}, {&X86Context::edx, len & 0xFFFF}},
                {dst, frame, 0x1FE, frame + 8, len & 0xFFFF});
    const uint16_t n = at<uint16_t>(frame, 0);
    ctx.edx = (ctx.edx & 0xFFFF0000u) | n;
    at<uint16_t>(dst, 0x1FE) = n;
    return dst;
}

// the zone a loader works in made current (esp the game's at the call): the loading flags (0x95f5d0, 0x95f5d1) set
// and the zone pushed on the zone manager's stack (0x28f6c0: the manager in esi, the zone in edi); the old flag byte
// is the answer, eax's low byte as the game's byte load leaves it
uint8_t ZoneBegin(uint32_t esp, uint32_t zone, uint32_t ebx, bool byte_in_ebx) {
    X86Context& ctx = *t_ctx;
    const uint8_t old = title_global<uint8_t>(0x0095F5D0);
    title_global<uint8_t>(0x0095F5D1) = 0;
    title_global<uint8_t>(0x0095F5D0) = 1;
    if (byte_in_ebx) ebx = (ebx & ~0xFFu) | old;
    GameEsp game(esp);
    CallScratch(0x0028F6C0, {{&X86Context::eax, (ctx.eax & ~0xFFu) | old}, {&X86Context::ebx, ebx},
                             {&X86Context::esi, title_global<uint32_t>(kZoneManager_stream_misc)}, {&X86Context::edi, zone}}, {});
    return old;
}

// the loader's zone popped again (0x28c690: the manager in edx) with the flag byte put back
void ZoneEnd(uint32_t esp, uint8_t old, std::initializer_list<RegArg> regs) {
    X86Context& ctx = *t_ctx;
    ctx.edx = title_global<uint32_t>(kZoneManager_stream_misc);
    title_global<uint8_t>(0x0095F5D1) = 0;
    title_global<uint8_t>(0x0095F5D0) = old;
    GameEsp game(esp);
    CallScratch(0x0028C690, regs, {});
}

// Stream_LoadXbskel: a skeleton file loaded (0x8e130), in its zone when it has one (not -1). Without a zone the game
// reads a never-written byte of its frame for the flag byte it then does not use
void Stream_LoadXbskel(uint32_t data, uint32_t zone, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    uint32_t ebx = ctx.ebx;
    if (zone != 0xFFFFFFFFu) {
        ebx = (ebx & ~0xFFu) | ZoneBegin(entry - 0x14, zone, ebx, true);
    } else {
        ebx = (ebx & ~0xFFu) | at<uint8_t>(entry - 4, 0);
    }
    {
        GameEsp game(entry - 0x10);
        CallScratch(0x0008E130, {{&X86Context::eax, data}, {&X86Context::ebx, ebx}, {&X86Context::edi, zone}}, {data});
    }
    if (zone != 0xFFFFFFFFu) ZoneEnd(entry, uint8_t(ebx), {});
}

// Stream_LoadXbanim: an animation file loaded (0x8dbb0) under its name (0x28eeb0 into a string on the frame), the
// load counter 0x8d508c counted up; in its zone when it has one
void Stream_LoadXbanim(uint32_t name, uint32_t data, uint32_t zone, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    uint32_t ebx = ctx.ebx;
    if (zone != 0xFFFFFFFFu) {
        ebx = (ebx & ~0xFFu) | ZoneBegin(entry - 0x38, zone, ebx, true);
    } else {
        ebx = (ebx & ~0xFFu) | at<uint8_t>(entry - 0x24, 0);
    }
    const uint32_t buf = entry - 0x20;
    const uint32_t count = title_global<uint32_t>(0x008D508C) + 1;
    title_global<uint32_t>(0x008D508C) = count;
    {
        GameEsp game(entry - 0x34);
        CallScratch(0x0028EEB0, {{&X86Context::eax, name}, {&X86Context::ebx, ebx}, {&X86Context::ebp, zone},
                                 {&X86Context::edi, buf}}, {});
        CallScratch(0x0008DBB0, {{&X86Context::eax, data}, {&X86Context::ecx, buf}, {&X86Context::ebx, ebx},
                                 {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {buf, data});
    }
    if (zone != 0xFFFFFFFFu)
        ZoneEnd(entry - 0x34, uint8_t(ebx), {{&X86Context::ebx, ebx}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}});
}

// Stream_LoadMeshFile: a mesh file loaded (0x68230) under its name after its data is made read only (0x1e76aa); its
// meshes (+0x138, linked by +0x38) flagged 0x1000000; in its zone when it has one
void Stream_LoadMeshFile(uint32_t name, uint32_t data, uint32_t size, uint32_t zone, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    if (zone != 0xFFFFFFFFu) {
        at<uint8_t>(entry - 0x24, 0) = title_global<uint8_t>(0x0095F5D0);
        ZoneBegin(entry - 0x34, zone, ctx.ebx, false);
    }
    const uint32_t buf = entry - 0x20;
    uint32_t mesh;
    {
        GameEsp game(entry - 0x34);
        CallScratch(0x0028EEB0, {{&X86Context::eax, name}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {});
        CallScratch(0x001E76AA, {{&X86Context::eax, size}, {&X86Context::esi, data}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}},
                    {data, size, 0x400});
        const uint32_t file = CallScratch(0x00068230, {{&X86Context::ecx, buf}, {&X86Context::esi, data},
                                                       {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {buf, data});
        mesh = at<uint32_t>(file, 0x138);
    }
    ctx.eax = mesh;
    if (mesh) {
        ctx.ecx = 0x1000000;
        for (; mesh; mesh = at<uint32_t>(mesh, 0x38)) at<uint32_t>(mesh, 4) |= 0x1000000;
        ctx.eax = 0;
    }
    if (zone != 0xFFFFFFFFu) {
        const uint8_t old = at<uint8_t>(entry - 0x24, 0);
        ctx.edx = (ctx.edx & ~0xFFu) | old;
        ZoneEnd(entry - 0x28, old, {});
    }
}

// Stream_LoadTexture: a texture loaded (0x635a0) under its name (ebx; a name starting with the three characters at
// 0x83843c gets a 'p' first), the static default name string (0x98bc98) made once; in its zone when it has one
void Stream_LoadTexture(uint32_t zone_arg, uint32_t data, uint32_t zone, uint32_t slot, uint32_t name, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    if (zone != 0xFFFFFFFFu) {
        at<uint8_t>(entry - 0x24, 0) = title_global<uint8_t>(0x0095F5D0);
        ZoneBegin(entry - 0x34, zone, ctx.ebx, false);
    }
    const uint32_t buf = entry - 0x20;
    {
        GameEsp game(entry - 0x30);
        if (!CallScratch(0x001EEAF0, {{&X86Context::ebp, zone}}, {name, 0x0083843C, 3})) at<uint8_t>(name, 0) = 0x70;
        CallScratch(0x0028EEB0, {{&X86Context::eax, name}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {});
        if (!(title_global<uint32_t>(0x0098BCB8) & 1)) {
            title_global<uint32_t>(0x0098BCB8) |= 1;
            CallScratch(0x00011060, {{&X86Context::ecx, 0x0098BC98}, {&X86Context::ebp, zone}, {&X86Context::edi, buf}},
                        {0x00838434});
        }
        CallScratch(0x000635A0, {{&X86Context::eax, buf}, {&X86Context::ecx, zone_arg}, {&X86Context::edx, slot},
                                 {&X86Context::ebp, zone}, {&X86Context::edi, buf}}, {buf, slot, zone_arg, data});
    }
    if (zone != 0xFFFFFFFFu) {
        const uint8_t old = at<uint8_t>(entry - 0x24, 0);
        ctx.ecx = (ctx.ecx & ~0xFFu) | old;
        ZoneEnd(entry - 0x28, old, {});
    }
}

// Stream_RegisterFont: a font file loaded (0x658f0) under the zone's name (ebx; 0x28eeb0 into a string on the frame)
// and kept in the texture manager's record of its slot (0x24f20); its name (31 characters) found among the 8 font
// names (0x30f2b0), the font put in that table slot (0x95f8d4) marked loaded (0x95f90c)
uint32_t Stream_RegisterFont(uint32_t manager, uint32_t data, uint32_t slot, uint32_t zone, uint32_t entry) {
    const uint32_t frame = entry - 0x48;
    GameEsp game(frame);
    const uint32_t buf = frame + 8;
    CallScratch(0x0028EEB0, {{&X86Context::eax, zone}, {&X86Context::edi, buf}}, {});
    const uint32_t font = CallScratch(0x000658F0, {{&X86Context::eax, data}, {&X86Context::ecx, buf}, {&X86Context::edi, buf}},
                                      {buf, data});
    if (!font) return 0;
    const uint32_t rec = at<uint32_t>(manager + slot * 4, 0x5C);
    const uint32_t ptr = CallScratch(0x00024F20, {{&X86Context::eax, frame + 0xC}, {&X86Context::ecx, at<uint32_t>(frame, 8)}, {&X86Context::edx, manager},
                                                  {&X86Context::esi, font}, {&X86Context::edi, rec}}, {});
    at<uint32_t>(ptr, 0) = font;
    const uint32_t name = frame + 0x28;
    CallScratch(0x001EED80, {{&X86Context::eax, ptr}, {&X86Context::ecx, name}, {&X86Context::esi, font},
                             {&X86Context::edi, rec}}, {name, zone, 0x1F});
    at<uint8_t>(frame, 0x47) = 0;
    const uint32_t i = CallScratch(0x0030F2B0, {{&X86Context::eax, name}, {&X86Context::esi, font}, {&X86Context::edi, rec}},
                                   {1});
    if (i != 8) {
        title_global<uint32_t>(0x0095F8D4 + i * 4) = font;
        title_global<uint8_t>(0x0095F90C + i) = 1;
    }
    return i;
}

// Stream_RelocateAnimTrees: an anim tree file (esi): its table (+8) relocated, the file kept at +4 of the given
// record, and every tree's (12 bytes from +4: count +4, nodes +8) nodes (0x38 bytes) given clear +0x24 and +0x28
void Stream_RelocateAnimTrees(uint32_t file, uint32_t rec) {
    X86Context& ctx = *t_ctx;
    const uint32_t table = at<uint32_t>(file, 8) + file;
    at<uint32_t>(file, 8) = table;
    CallScratch(kRelocateTable, {{&X86Context::ecx, table}, {&X86Context::edx, table}}, {file});
    ctx.eax = rec;
    at<uint32_t>(rec, 4) = file;
    ctx.ecx = at<uint32_t>(file, 0);
    for (uint32_t i = 0; i < ctx.ecx; i++) {
        const uint32_t tree = at<uint32_t>(file, 4) + i * 12;
        ctx.edx = tree;
        ctx.eax = at<uint32_t>(tree, 4);
        ctx.ecx = 0;
        for (; ctx.ecx < ctx.eax; ctx.ecx++) {
            const uint32_t node = ctx.ecx * 0x38 + at<uint32_t>(tree, 8);
            at<uint32_t>(node, 0x28) = 0;
            at<uint32_t>(node, 0x24) = 0;
            ctx.eax = at<uint32_t>(tree, 4);
        }
        ctx.ecx = at<uint32_t>(file, 0);
    }
}

// Stream_UnrelocateZone: a zone's records (count +0xc, 0x18 bytes from +8) turned back into offsets from the zone:
// each record's entries (count the word +0xe, 0x14 bytes from +0x14; their second pointer kept 0 when 0) and its two
// pointers +0x10 and +0x14, then the records' own pointer. eax and ecx the count of records
void Stream_UnrelocateZone(uint32_t zone) {
    X86Context& ctx = *t_ctx;
    uint32_t k = 0;
    if (at<uint32_t>(zone, 0x0C)) {
        do {
            const uint32_t rec = at<uint32_t>(zone, 8) + k * 0x18;
            for (int32_t n = 0; n < int32_t(at<uint16_t>(rec, 0x0E)); n++) {
                const uint32_t e = at<uint32_t>(rec, 0x14) + uint32_t(n) * 0x14;
                at<uint32_t>(e, 0) = at<uint32_t>(e, 0) - zone;
                uint32_t p = at<uint32_t>(e, 4);
                p = p ? p - zone : 0;
                ctx.edx = p;
                at<uint32_t>(e, 4) = p;
            }
            at<uint32_t>(rec, 0x10) = at<uint32_t>(rec, 0x10) - zone;
            at<uint32_t>(rec, 0x14) = at<uint32_t>(rec, 0x14) - zone;
            k++;
        } while (k < at<uint32_t>(zone, 0x0C));
    }
    at<uint32_t>(zone, 8) = at<uint32_t>(zone, 8) - zone;
    ctx.eax = k;
    ctx.ecx = k;
}

// Stream_RelocateZone: a zone's records (count +0xc, 0x18 bytes from +8, made an address first) turned from offsets
// into addresses: each record's two pointers +0x10 and +0x14; with flag set the entry list +0x14 is cleared instead,
// else each of its entries (count the word +0xe, 0x14 bytes) gets its pointer and its second pointer (kept 0 when 0)
// relocated. eax and ecx the count of records
void Stream_RelocateZone(uint32_t zone, uint8_t flag) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(zone, 8) = at<uint32_t>(zone, 8) + zone;
    uint32_t k = 0;
    ctx.ecx = at<uint32_t>(zone, 8);
    if (at<uint32_t>(zone, 0x0C)) {
        do {
            const uint32_t rec = at<uint32_t>(zone, 8) + k * 0x18;
            at<uint32_t>(rec, 0x10) = at<uint32_t>(rec, 0x10) + zone;
            at<uint32_t>(rec, 0x14) = at<uint32_t>(rec, 0x14) + zone;
            if (flag) {
                at<uint32_t>(rec, 0x14) = 0;
            } else {
                for (int32_t n = 0; n < int32_t(at<uint16_t>(rec, 0x0E)); n++) {
                    const uint32_t e = at<uint32_t>(rec, 0x14) + uint32_t(n) * 0x14;
                    at<uint32_t>(e, 0) = at<uint32_t>(e, 0) + zone;
                    const uint32_t q = at<uint32_t>(e, 4);
                    at<uint32_t>(e, 4) = q ? q + zone : 0;
                }
            }
            k++;
            ctx.ecx = at<uint32_t>(zone, 0x0C);
        } while (k < ctx.ecx);
    }
    ctx.eax = k;
}

// Stream_RelocateDcg: a decal group file relocated (0x1cf50 with an alignment of 8 on the frame), put in its manager's
// slot, and every group's (0x50 bytes from +4) entries (0x40 bytes) given their vtable 0x8325ec and their flags fixed:
// 0x1000000 cleared, then 0x4000 turned into 0x1000000
void Stream_RelocateDcg(uint32_t data, uint32_t manager, uint32_t slot, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = ((entry - 4) & ~15u) - 0x20;
    at<uint32_t>(S, 0x1C) = 8;
    {
        GameEsp game(S);
        CallScratch(0x0001CF50, {{&X86Context::eax, data}, {&X86Context::esi, S + 0x1C}, {&X86Context::edi, data}}, {data});
    }
    at<uint32_t>(manager + slot * 4, 4) = data;
    ctx.eax = 0;
    ctx.ecx = at<uint32_t>(data, 0);
    at<uint32_t>(S, 0x1C) = 0;
    if (!ctx.ecx) return;
    at<uint32_t>(S, 0x18) = 0;
    for (uint32_t i = 0; i < at<uint32_t>(data, 0); i++) {
        const uint32_t group = at<uint32_t>(data, 4) + i * 0x50;
        for (uint32_t j = 0; j < at<uint32_t>(group, 0); j++) {
            const uint32_t e = at<uint32_t>(group, 4) + j * 0x40;
            uint32_t flags = at<uint32_t>(e, 8);
            at<uint32_t>(e, 0) = 0x008325EC;
            if (flags & 0x1000000) {
                flags &= 0xFEFFFFFF;
                at<uint32_t>(e, 8) = flags;
            }
            flags = at<uint32_t>(e, 8);
            if (flags & 0x4000) {
                flags = (flags & 0xFFFFBFFF) | 0x1000000;
                at<uint32_t>(e, 8) = flags;
            }
        }
        at<uint32_t>(S, 0x1C) = i + 1;
        at<uint32_t>(S, 0x18) = (i + 1) * 0x50;
        ctx.eax = i + 1, ctx.edx = (i + 1) * 0x50, ctx.ecx = at<uint32_t>(data, 0);
    }
}

// Stream_RelocateBtrNodes: a tree's nodes (count +8, 16 bytes from +0xc): each leaf-linking node (first word 0xffff)
// gets its two child indices (+8, +0xc) and its leaf index (+4, against the leaves at +0x14, count +0x10) turned into
// addresses, an index out of range read as 0. ecx and edx the node count
void Stream_RelocateBtrNodes(uint32_t tree) {
    X86Context& ctx = *t_ctx;
    ctx.ecx = 0;
    ctx.edx = at<uint32_t>(tree, 8);
    for (; ctx.ecx < at<uint32_t>(tree, 8); ctx.ecx++) {
        auto in = [&](uint32_t idx, uint32_t count_off) { return idx < at<uint32_t>(tree, count_off) ? idx : 0u; };
        const uint32_t node = at<uint32_t>(tree, 0xC) + in(ctx.ecx, 8) * 16;
        if (at<uint16_t>(node, 0) == 0xFFFF) {
            at<uint32_t>(node, 8) = in(at<uint32_t>(node, 8), 8) * 16 + at<uint32_t>(tree, 0xC);
            at<uint32_t>(node, 0xC) = in(at<uint32_t>(node, 0xC), 8) * 16 + at<uint32_t>(tree, 0xC);
            at<uint32_t>(node, 4) = in(at<uint32_t>(node, 4), 0x10) * 16 + at<uint32_t>(tree, 0x14);
        }
        ctx.edx = at<uint32_t>(tree, 8);
    }
}

// Stream_ResolveXmbParts: each of a model's parts (+0x10 of them, listed at +0x14): its 5 level slots (+0x24) that are
// set looked up by name in the skinned model manager (0x2bf80 with the slot, a flag word on the frame whose low byte
// is cleared and whose other bytes the game never wrote); the slot's +8 the answer, the part's +0x20 the first answer
void Stream_ResolveXmbParts(uint32_t model, uint32_t slot, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(entry - 0xC, 0) = 0;
    ctx.eax = 0;
    ctx.ecx = at<uint32_t>(model, 0x10);
    if (!ctx.ecx) return;
    GameEsp game(entry - 0x18);
    for (uint32_t i = 0; i < at<uint32_t>(model, 0x10); i++) {
        const uint32_t part = at<uint32_t>(at<uint32_t>(model, 0x14), i * 4);
        for (uint32_t k = 0; k < 5; k++) {
            const uint32_t lod = part + 0x24 + k * 4;
            if (!at<uint32_t>(lod, 0)) continue;
            const uint32_t name = at<uint32_t>(at<uint32_t>(lod, 0), 4);
            at<uint8_t>(entry - 8, 0) = 0;
            const uint32_t flag = at<uint32_t>(entry - 8, 0);
            CallScratch(0x0002BF80, {{&X86Context::eax, name}, {&X86Context::ecx, entry - 4}, {&X86Context::edx, slot},
                                     {&X86Context::esi, lod}, {&X86Context::edi, part}, {&X86Context::ebp, 5 - k}},
                        {title_global<uint32_t>(0x0095F6B0), entry - 4, name, flag, 0});
            ctx.eax = at<uint32_t>(lod, 0);
            ctx.ecx = at<uint32_t>(entry - 4, 0);
            at<uint32_t>(ctx.eax, 8) = ctx.ecx;
            ctx.eax = at<uint32_t>(part, 0x20);
            if (!ctx.eax) {
                ctx.edx = at<uint32_t>(lod, 0);
                ctx.eax = at<uint32_t>(ctx.edx, 8);
                at<uint32_t>(part, 0x20) = ctx.eax;
            }
        }
        at<uint32_t>(entry - 0xC, 0) = i + 1;
        ctx.eax = i + 1;
        ctx.ecx = at<uint32_t>(model, 0x10);
    }
}

// Stream_RelocatePathData: a zone's path file (ebx) for the level: the zone's name (128 characters) cut to its base
// name on the frame; with the level's path set up (+0x194), the file's seven offsets (+0x10 to +0x28) and the
// entries of its +0x28 table (8 bytes, the level path's +0xc of them) turned into addresses, the file's slot found by
// name (0x2c0c50) and a type 2 file put in it (+8) and linked (0x2c09e0)
void Stream_RelocatePathData(uint32_t name, uint32_t data, uint32_t level, uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t S = ((entry - 4) & ~7u) - 0x110;
    GameEsp game(S);
    CallScratch(0x000442E0, {{&X86Context::eax, name}, {&X86Context::ecx, S + 0xC}, {&X86Context::edx, S + 0x10}},
                {S + 0x10, S + 0xC, 0x7F, name});
    at<uint8_t>(S, 0x8F) = at<uint8_t>(S, 0xC);
    ctx.eax = (ctx.eax & ~0xFFu) | at<uint8_t>(S, 0xC);
    const uint32_t base = CallScratch(0x0001F040, {{&X86Context::eax, S + 0x10}, {&X86Context::esi, S + 0x90}}, {1});
    for (uint32_t i = 0; i < 0x80; i += 4) at<uint32_t>(S + 0x10, i) = at<uint32_t>(base, i);
    ctx.ecx = 0;
    ctx.eax = at<uint32_t>(level, 0x194);
    if (!ctx.eax) return;
    for (uint32_t o = 0x10; o <= 0x28; o += 4) at<uint32_t>(data, o) = at<uint32_t>(data, o) + data;
    ctx.ecx = at<uint32_t>(level, 0x194);
    ctx.eax = 0;
    for (; int32_t(ctx.eax) < int32_t(at<uint32_t>(at<uint32_t>(level, 0x194), 0xC)); ctx.eax++) {
        const uint32_t e = at<uint32_t>(data, 0x28) + ctx.eax * 8;
        at<uint32_t>(e, 0) = at<uint32_t>(e, 0) + data;
        ctx.ecx = at<uint32_t>(level, 0x194);
    }
    ctx.edx = at<uint32_t>(at<uint32_t>(level, 0x194), 0xC);
    const uint32_t slot = CallScratch(0x002C0C50, {{&X86Context::ebx, data}, {&X86Context::esi, level},
                                                   {&X86Context::edi, at<uint32_t>(data, 0x28)}, {&X86Context::edx, S + 0x10}},
                                      {level, S + 0x10});
    if (int32_t(slot) < 0 || at<uint32_t>(data, 0) != 2) return;
    at<uint32_t>(level + slot * 4, 8) = data;
    CallScratch(0x002C09E0, {{&X86Context::ebx, data}, {&X86Context::esi, level},
                             {&X86Context::edi, at<uint32_t>(data, 0x28)}}, {level, slot});
}

// the loaders' arguments on the stack: the zone, the file's data, its size and its slot
DECOMP_FUNC(002B7010) {
    decomp::Stream_LoadSpg(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the context in eax, a value in edx (pushed for the callee), the block on the stack (the function pops it)
DECOMP_FUNC(0028D860) {
    ctx.eax = decomp::MemContext_AddFreeBlock(ctx.eax, decomp::Arg(ctx, 0), ctx.edx);
    ctx.esp += 8;
}

// the source in eax, the destination in esi, one more argument on the stack (the function pops it)
DECOMP_FUNC(00025330) {
    ctx.eax = decomp::FixedStr512_BaseName(ctx.esi, ctx.eax, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the loaders' arguments on the stack: the zone, the file's data, its size and its slot (the zone they are loaded
// in, or -1)
DECOMP_FUNC(002907F0) {
    decomp::Stream_LoadXbskel(decomp::Arg(ctx, 1), decomp::Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00290760) {
    decomp::Stream_LoadXbanim(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 3), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00290920) {
    decomp::Stream_LoadMeshFile(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the name in ebx, four arguments on the stack (the third the zone)
DECOMP_FUNC(00290860) {
    using decomp::Arg;
    decomp::Stream_LoadTexture(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), ctx.ebx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the zone in ebx; the texture manager, the font's data and its slot on the stack (the function pops them)
DECOMP_FUNC(0028FBE0) {
    using decomp::Arg;
    ctx.eax = decomp::Stream_RegisterFont(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.ebx, ctx.esp);
    ctx.esp += 16;
}

// the file in esi, the record on the stack (the function pops it)
DECOMP_FUNC(002AEAB0) {
    decomp::Stream_RelocateAnimTrees(ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the zone in esi
DECOMP_FUNC(00024B90) {
    decomp::Stream_UnrelocateZone(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the zone in edx, the flag on the stack (the function pops it)
DECOMP_FUNC(00024C10) {
    decomp::Stream_RelocateZone(ctx.edx, uint8_t(decomp::Arg(ctx, 0)));
    ctx.esp += 8;
}

// the file in eax; the manager and the slot on the stack (the function pops them)
DECOMP_FUNC(002CAA40) {
    decomp::Stream_RelocateDcg(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 12;
}

// the tree in eax
DECOMP_FUNC(000292A0) {
    decomp::Stream_RelocateBtrNodes(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the model in ebx, the slot on the stack (the function pops it)
DECOMP_FUNC(0023CFB0) {
    decomp::Stream_ResolveXmbParts(ctx.ebx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the zone's name in eax, the file in ebx, the level on the stack (the function pops it)
DECOMP_FUNC(002C6030) {
    decomp::Stream_RelocatePathData(ctx.eax, ctx.ebx, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the asset in entry i of a list (count at `count`, entries at `entries`), the game's index check making an index
// past the count read entry 0
uint32_t& Slot(uint32_t list, uint32_t count, uint32_t entries, uint32_t i) {
    const uint32_t idx = i < at<uint32_t>(list, count) ? i : 0;
    return at<uint32_t>(at<uint32_t>(list, entries), idx * 8 + 4);
}

uint32_t ZoneList(uint32_t manager, uint32_t id) { return at<uint32_t>(manager, id * 4 + 0x5C); }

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

// each: the manager in edi, the key in ecx, the name in eax; the map, its count and its records at the offsets given

// ZoneFontMap_Lookup
DECOMP_FUNC(00024F20) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x18, 0x20, 0x24, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// ZoneMap28_Lookup
DECOMP_FUNC(00024F70) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x28, 0x30, 0x34, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// ZoneAnimMap_Lookup
DECOMP_FUNC(00025010) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x88, 0x90, 0x94, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// ZoneMap98_Lookup
DECOMP_FUNC(00025060) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0x98, 0xA0, 0xA4, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// ZoneMapA8_Lookup
DECOMP_FUNC(000250B0) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0xA8, 0xB0, 0xB4, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// ZoneSkelMap_Lookup
DECOMP_FUNC(00025100) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0xB8, 0xC0, 0xC4, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// ZoneEffectMap_Lookup
DECOMP_FUNC(00025150) {
    ctx.eax = decomp::ZoneMap_Lookup(ctx, ctx.edi, 0xC8, 0xD0, 0xD4, ctx.ecx, ctx.eax, ctx.esp - 4);
    decomp::ReturnCdecl(ctx);
}

// Stream_EmptyUnused_28BC40 (0028BC40): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Stream_EmptyUnused_28BC40(X86Context& c) {
    return Ret(c);
}

// Stream_EmptyUnused_28BD90 (0028BD90): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Stream_EmptyUnused_28BD90(X86Context& c) {
    return Ret(c);
}

// Stream_EmptyUnused_28BE00 (0028BE00): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Stream_EmptyUnused_28BE00(X86Context& c) {
    return Ret(c);
}

DECOMP_FUNC(0028BC40) { decomp::Stream_EmptyUnused_28BC40(ctx); }

DECOMP_FUNC(0028BD90) { decomp::Stream_EmptyUnused_28BD90(ctx); }

DECOMP_FUNC(0028BE00) { decomp::Stream_EmptyUnused_28BE00(ctx); }

// Stream_SetField1C0 (0028BBF0): ecx stored at eax+0x1C0 (in: EAX, ECX)
void Stream_SetField1C0(X86Context& c) {
    W32(c.eax + 0x1C0u, c.ecx);
    return Ret(c);
}

// Stream_Thunk_CA690 (0028BC00): a jump to 0xCA690
void Stream_Thunk_CA690(X86Context& c) {
    return Jump(c, 0x000CA690);
}

// Stream_ClearField18 (0028BDA0): the word at eax+0x18 cleared (in: EAX)
void Stream_ClearField18(X86Context& c) {
    W32(c.eax + 0x18u, 0x0u);
    return Ret(c);
}

// Stream_ClearSlot5C (0028BDF0): the word at eax+0x5C + ecx*4 cleared (in: EAX, ECX)
void Stream_ClearSlot5C(X86Context& c) {
    W32(c.eax + c.ecx * 4 + 0x5Cu, 0x0u);
    return Ret(c);
}

DECOMP_FUNC(0028BBF0) { decomp::Stream_SetField1C0(ctx); }

DECOMP_FUNC(0028BC00) { decomp::Stream_Thunk_CA690(ctx); }

DECOMP_FUNC(0028BDA0) { decomp::Stream_ClearField18(ctx); }

DECOMP_FUNC(0028BDF0) { decomp::Stream_ClearSlot5C(ctx); }
