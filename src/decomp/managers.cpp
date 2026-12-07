// The resource managers: their creation at start-up (models, xmpb, light grid, anim trees, localized strings, sound
// banks, dialogue, aitb, db, config strings, the level), the sound bank table cleared, the zone graph and the spg
// manager set up, an spg slot unloaded; their destructors and deleting destructors (the managers above, the zone
// managers and each of their texture, mesh file, mesh, clip, clip set, anim and skeleton managers, the zone graph, the
// heap allocator and the profile save); and the memory stream's set-up and teardown.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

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

// CallScratch with its arguments pushed from esp, the game's own stack position at that call
uint32_t CallAt(uint32_t esp, uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    c.esp = esp;
    const uint32_t r = CallScratch(fn, regs, args);
    c.esp = saved;
    return r;
}

constexpr uint32_t kZFree = 0x000428D0;              // Z_Free(block)
constexpr uint32_t kZMallocTagged = 0x00042C60;      // the zone allocation the managers are made with (4, size)
constexpr uint32_t kMemAlignedFree = 0x000939B0;     // Mem_AlignedFree(block)
constexpr uint32_t kResourceManagerDestruct = 0x0028D7D0;  // ResourceManager_Destruct(ecx manager)
constexpr uint32_t kCmdAddCommand = 0x002BA5C0;      // Cmd_AddCommand(name, function)
constexpr uint32_t kCmdRemoveCommand = 0x002B1DC0;   // Cmd_RemoveCommand(name)
constexpr uint32_t kNglSetTextureManager = 0x000633B0;
constexpr uint32_t kNglSetMeshFileManager = 0x000673C0;
constexpr uint32_t kNglSetMeshManager = 0x000673E0;

constexpr uint32_t kManagerCount = 0x009719F8;       // the resource managers registered, at most 0x14
constexpr uint32_t kManagers = 0x009719FC;
constexpr uint32_t kResourceManagerVtable = 0x00838220;
constexpr uint32_t kZoneGraphName = 0x00838320;      // "ZoneGraph", its console command
constexpr uint32_t kZoneGraphCommand = 0x0028C430;
constexpr uint32_t kZoneGraphVtable = 0x00838214;
constexpr uint32_t kZoneGraphBaseVtable = 0x00838308;
constexpr uint32_t kFrameCallbackCount = 0x00988780; // functions run each frame, at most 0x20
constexpr uint32_t kFrameCallbacks = 0x00988784;
constexpr uint32_t kZoneGraphFrame = 0x0001B9A0;
constexpr uint32_t kSpgManagerVtable = 0x00832660;
constexpr uint32_t kSpgUnloadHook = 0x00909940;      // the spg manager's unload function, set when it is made
constexpr uint32_t kSpgUnload = 0x002AE1B0;
constexpr uint32_t kMemStreamVtable = 0x007BAD98;
constexpr uint32_t kMemStreamBaseVtable = 0x007BAD80;
// the zone managers' current managers, as ngl and the stream code find them
constexpr uint32_t kCurrentClipSetManager = 0x00909828;
constexpr uint32_t kCurrentAnimManager = 0x0090982C;
constexpr uint32_t kCurrentClipManager = 0x00909830;
constexpr uint32_t kCurrentSkelManager = 0x00909838;

uint32_t Lo8(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

// a resource manager's base made: the base vtable, then the manager put in the registry while it has room (the count
// read again for the increment, as the game does). Returns the count read
uint32_t ResourceManager_Register(uint32_t manager) {
    at<uint32_t>(manager, 0) = kResourceManagerVtable;
    const int32_t count = title_global<int32_t>(kManagerCount);
    if (count < 0x14) {
        title_global<uint32_t>(kManagers + uint32_t(count) * 4) = manager;
        title_global<int32_t>(kManagerCount) += 1;
    }
    return uint32_t(count);
}

// ResourceManager_Create (the 0x190-byte managers): a manager allocated, registered, its 0x63 slots cleared and its
// vtable set, then kept in its global (0 if the allocation failed). eax and ecx 0 as the clear leaves them, edx the
// manager (eax and edx 0 and ecx the allocator's when it failed)
void ResourceManager_Create(uint32_t entry, uint32_t vtable, uint32_t global) {
    X86Context& ctx = *t_ctx;
    const uint32_t manager = CallAt(entry, kZMallocTagged, {}, {4, 0x190});
    ctx.edx = manager;
    if (manager == 0) {
        title_global<uint32_t>(global) = 0;
        return;
    }
    ResourceManager_Register(manager);
    for (uint32_t i = 0; i < 0x63; i++) at<uint32_t>(manager, 4 + i * 4) = 0;
    at<uint32_t>(manager, 0) = vtable;
    title_global<uint32_t>(global) = manager;
    ctx.eax = 0, ctx.ecx = 0;
}

// a deleting destructor's end: the object freed (Z_Free or Mem_AlignedFree) when bit 0 of the flags is set; eax the
// object
void DeleteIf(uint32_t entry, uint32_t self, uint32_t flags, uint32_t free_fn) {
    if (flags & 1) CallAt(entry - 4, free_fn, {}, {self});
    t_ctx->eax = self;
}

// a resource manager's deleting destructor: its own vtable (when it has one), ResourceManager_Destruct, the delete
void Manager_DeletingDtor(uint32_t entry, uint32_t self, uint32_t vtable, uint32_t flags) {
    if (vtable) at<uint32_t>(self, 0) = vtable;
    CallAt(entry - 4, kResourceManagerDestruct, {{&X86Context::ecx, self}}, {});
    DeleteIf(entry, self, flags, kZFree);
}

// a zone manager's destructor that hands ngl its leftover manager (the setter's argument in eax): its vtable before
// and after the call, then the aligned delete. ecx and edx as they were unless the delete ran
void ZoneNglManager_Destruct(uint32_t entry, uint32_t self, uint32_t flags, uint32_t vtable, uint32_t setter,
                             uint32_t vtable_after) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(self, 0) = vtable;
    CallAt(entry - 4, setter, {{&X86Context::eax, at<uint32_t>(self, 4)}}, {at<uint32_t>(self, 4)});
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

}  // namespace

// SoundBankTable_Init: the sound bank table's count cleared and its 0x10 banks of 0x84 bytes reset: eight words 0,
// the bank id -1, then six slots each of two words 0 and two -1. ecx as the last bank's loop leaves it, edx 0
void SoundBankTable_Init(uint32_t table) {
    X86Context& ctx = *t_ctx;
    at<uint32_t>(table, 0) = 0;
    uint32_t bank = table + 4;
    for (int b = 0; b < 0x10; b++, bank += 0x84) {
        for (uint32_t o = 0; o < 0x20; o += 4) at<uint32_t>(bank, o) = 0;
        at<uint32_t>(bank, 0x20) = 0xFFFFFFFFu;
        for (uint32_t k = 0; k < 6; k++) {
            const uint32_t slot = bank + 0x3C + k * 4;
            at<uint32_t>(slot, uint32_t(-0x18)) = 0;
            at<uint32_t>(slot, 0) = 0;
            at<uint32_t>(slot, 0x18) = 0xFFFFFFFFu;
            at<uint32_t>(slot, 0x30) = 0xFFFFFFFFu;
        }
    }
    ctx.ecx = bank - 0x84 + 0x3C + 6 * 4;
    ctx.edx = 0;
}

// ResourceManager_CreateSoundBanks: the sound bank manager (0x84c bytes) allocated, registered, its two flags
// cleared, its table reset, then kept in its global (0 if the allocation failed). eax the table, ecx and edx as the
// reset leaves them (eax 0, ecx 0 and edx the allocator's when it failed)
void ResourceManager_CreateSoundBanks(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t manager = CallAt(entry - 4, kZMallocTagged, {}, {4, 0x84C});
    ctx.ecx = 0;
    if (manager == 0) {
        title_global<uint32_t>(0x0095F4C0) = 0;
        return;
    }
    ResourceManager_Register(manager);
    at<uint32_t>(manager, 0) = 0x008327A8;
    at<uint8_t>(manager, 4) = 0;
    at<uint8_t>(manager, 5) = 0;
    ctx.eax = manager + 8;
    SoundBankTable_Init(manager + 8);
    title_global<uint32_t>(0x0095F4C0) = manager;
}

// ResourceManager_CreateLevel: the level manager (0xc bytes) allocated, registered, its two words cleared and kept
// in its global (0 if the allocation failed). eax the manager, ecx the registry count read, edx 0
void ResourceManager_CreateLevel(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t manager = CallAt(entry, kZMallocTagged, {}, {4, 0x0C});
    ctx.edx = 0;
    if (manager == 0) {
        title_global<uint32_t>(0x0095F534) = 0;
        return;
    }
    ctx.ecx = ResourceManager_Register(manager);
    at<uint32_t>(manager, 0) = 0x00832614;
    at<uint32_t>(manager, 8) = 0;
    at<uint32_t>(manager, 4) = 0;
    title_global<uint32_t>(0x0095F534) = manager;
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
    CallAt(entry - 4, kCmdAddCommand, {{&X86Context::eax, graph + 0x190}, {&X86Context::ecx, 0}, {&X86Context::edx, graph + 0x190}},
           {kZoneGraphName, kZoneGraphCommand});
    return graph;
}

// SpgManager_Construct: the spg manager registered, its vtable, its 0x20 slots of 0xc bytes emptied (id -1, data 0),
// and its unload function set. ecx past the last slot, edx 0
void SpgManager_Construct(uint32_t manager) {
    X86Context& ctx = *t_ctx;
    ResourceManager_Register(manager);
    at<uint32_t>(manager, 0) = kSpgManagerVtable;
    for (uint32_t i = 0; i < 0x20; i++) {
        at<uint32_t>(manager, 4 + i * 0x0C) = 0xFFFFFFFFu;
        at<uint32_t>(manager, 4 + i * 0x0C + 8) = 0;
    }
    title_global<uint32_t>(kSpgUnloadHook) = kSpgUnload;
    ctx.ecx = manager + 4 + 0x20 * 0x0C;
    ctx.edx = 0;
}

// SpgManager_Unload: the slot holding the id emptied (id -1, data 0). eax and edx that slot, or eax 0x20 and edx
// past the last slot when no slot holds it
void SpgManager_Unload(uint32_t manager, uint32_t id) {
    X86Context& ctx = *t_ctx;
    for (uint32_t i = 0; i < 0x20; i++) {
        const uint32_t slot = manager + 4 + i * 0x0C;
        if (at<uint32_t>(slot, 0) == id) {
            at<uint32_t>(slot, 0) = 0xFFFFFFFFu;
            at<uint32_t>(slot, 8) = 0;
            ctx.eax = slot, ctx.edx = slot;
            return;
        }
    }
    ctx.eax = 0x20, ctx.edx = manager + 4 + 0x20 * 0x0C;
}

// ProfileSave_Dtor: the profile save's vtable, then its four buffers at +0x11c0 and the one at +0x11bc freed
void ProfileSave_Dtor(uint32_t entry, uint32_t save) {
    at<uint32_t>(save, 0) = 0x008287DC;
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t block = at<uint32_t>(save, 0x11C0 + i * 4);
        CallAt(entry - 0x0C, kZFree, {{&X86Context::eax, block}}, {block});
    }
    const uint32_t block = at<uint32_t>(save, 0x11BC);
    CallAt(entry - 0x0C, kZFree, {{&X86Context::ecx, block}}, {block});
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
    CallAt(entry, kNglSetMeshManager, {{&X86Context::eax, clip}, {&X86Context::ecx, mesh}, {&X86Context::edx, clip_set}},
           {mesh});
    at<uint32_t>(self, 0x1C) = 0x00838228;
    const uint32_t mesh_file = at<uint32_t>(self, 0x14);
    at<uint32_t>(self, 0x10) = 0x00838184;
    CallAt(entry - 4, kNglSetMeshFileManager, {{&X86Context::edx, mesh_file}}, {mesh_file});
    at<uint32_t>(self, 0x10) = 0x00838270;
    const uint32_t texture = at<uint32_t>(self, 0x08);
    at<uint32_t>(self, 0x04) = 0x0083813C;
    CallAt(entry - 8, kNglSetTextureManager, {{&X86Context::eax, texture}}, {texture});
    at<uint32_t>(self, 0x04) = 0x008381CC;
    CallAt(entry, kResourceManagerDestruct, {{&X86Context::ecx, self}}, {});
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
        if (data != 0) CallAt(entry - 4, kZFree, {}, {data});
    }
    at<uint32_t>(stream, 0) = kMemStreamBaseVtable;
}

}  // namespace decomp

using decomp::Arg;

// ResourceManager_CreateModels .. CreateCfgstr: nothing in; the manager's vtable and global
DECOMP_FUNC(00023900) { decomp::ResourceManager_Create(ctx.esp, 0x0083BE98, 0x0095F6AC); decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00023960) { decomp::ResourceManager_Create(ctx.esp, 0x0083BEB0, 0x0095F6B0); decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(000239C0) { decomp::ResourceManager_Create(ctx.esp, 0x0083BE70, 0x0095F6A0); decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00023D80) { decomp::ResourceManager_Create(ctx.esp, 0x0083261C, 0x0095F524); decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00023E70) { decomp::ResourceManager_Create(ctx.esp, 0x00837668, 0x0095F5D8); decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00023F30) { decomp::ResourceManager_Create(ctx.esp, 0x00837728, 0x0095F5AC); decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00023F90) { decomp::ResourceManager_Create(ctx.esp, 0x0083CE48, 0x0095F718); decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00023FF0) { decomp::ResourceManager_Create(ctx.esp, 0x008376AC, 0x0095F5A8); decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00024050) { decomp::ResourceManager_Create(ctx.esp, 0x00837650, 0x0095F5D4); decomp::ReturnCdecl(ctx); }

// ResourceManager_CreateSoundBanks: nothing in
DECOMP_FUNC(00023ED0) {
    decomp::ResourceManager_CreateSoundBanks(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// ResourceManager_CreateLevel: nothing in
DECOMP_FUNC(00023A20) {
    decomp::ResourceManager_CreateLevel(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// SoundBankTable_Init: the table in eax
DECOMP_FUNC(0001ED50) {
    decomp::SoundBankTable_Init(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ZoneGraph_Init: the graph in esi
DECOMP_FUNC(0028F620) {
    ctx.eax = decomp::ZoneGraph_Init(ctx.esp, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// SpgManager_Construct: the manager in eax
DECOMP_FUNC(002B6FC0) {
    decomp::SpgManager_Construct(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// SpgManager_Unload: the manager in ecx, the id on the stack (removed by the function)
DECOMP_FUNC(002AE040) {
    decomp::SpgManager_Unload(ctx.ecx, Arg(ctx, 0));
    ctx.esp += 8;
}

// the resource managers' deleting destructors: the manager in ecx, the flags on the stack (removed by the function)
#define MANAGER_DELETING_DTOR(addr, vtable)                                        \
    DECOMP_FUNC(addr) {                                                            \
        decomp::Manager_DeletingDtor(ctx.esp, ctx.ecx, vtable, Arg(ctx, 0));       \
        ctx.esp += 8;                                                              \
    }
MANAGER_DELETING_DTOR(000242C0, 0x00837728)  // DlgManager
MANAGER_DELETING_DTOR(0001ED20, 0x00832660)  // SpgManager
MANAGER_DELETING_DTOR(00024490, 0x0083765C)  // LocStringManager
MANAGER_DELETING_DTOR(000245D0, 0x008376A0)  // DbManager
MANAGER_DELETING_DTOR(00024600, 0x00837618)  // CfgstrManager
MANAGER_DELETING_DTOR(00025880, 0x00838308)  // ZoneGraphBase
MANAGER_DELETING_DTOR(00029960, 0x0083BE8C)  // ModelManager
MANAGER_DELETING_DTOR(00029990, 0x0083BEA4)  // XmpbManager
MANAGER_DELETING_DTOR(0002BF50, 0x0083CE3C)  // AitbManager
MANAGER_DELETING_DTOR(00024EB0, 0)           // ResourceManager (no vtable of its own)
#undef MANAGER_DELETING_DTOR

// ZoneGraph_DeletingDtor: the graph in ecx, the flags on the stack (removed by the function); its vtable, its console
// command removed, the base's vtable, then as a manager
DECOMP_FUNC(000251C0) {
    const uint32_t self = ctx.ecx, flags = Arg(ctx, 0), entry = ctx.esp;
    decomp::at<uint32_t>(self, 0) = decomp::kZoneGraphVtable;
    decomp::CallAt(entry - 4, decomp::kCmdRemoveCommand, {}, {decomp::kZoneGraphName});
    decomp::at<uint32_t>(self, 0) = decomp::kZoneGraphBaseVtable;
    decomp::CallAt(entry - 4, decomp::kResourceManagerDestruct, {{&X86Context::ecx, self}}, {});
    decomp::DeleteIf(entry, self, flags, decomp::kZFree);
    ctx.esp += 8;
}

// HeapAllocator_DeletingDtor: the allocator in ecx, the flags on the stack (removed by the function); its block freed
// between its vtable and its base's, then the delete
DECOMP_FUNC(00024400) {
    const uint32_t self = ctx.ecx, flags = Arg(ctx, 0), entry = ctx.esp;
    decomp::at<uint32_t>(self, 0) = 0x008376C4;
    const uint32_t block = decomp::at<uint32_t>(self, 4);
    decomp::CallAt(entry - 4, decomp::kZFree, {{&X86Context::eax, block}}, {block});
    ctx.eax = (ctx.eax & ~0xFFu) | (flags & 0xFFu);
    decomp::at<uint32_t>(self, 0) = 0x0083760C;
    decomp::DeleteIf(entry, self, flags, decomp::kZFree);
    ctx.esp += 8;
}

// ProfileSave_Dtor: the save in ecx
DECOMP_FUNC(003124F0) {
    decomp::ProfileSave_Dtor(ctx.esp, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ProfileSave_DeletingDtor: the save in ecx, the flags on the stack (removed by the function)
DECOMP_FUNC(00013840) {
    const uint32_t self = ctx.ecx, flags = Arg(ctx, 0), entry = ctx.esp;
    decomp::ProfileSave_Dtor(entry - 8, self);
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
