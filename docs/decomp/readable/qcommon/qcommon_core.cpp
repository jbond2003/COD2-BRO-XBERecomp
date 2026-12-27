// Reference only, not compiled: the readable versions of functions of src/decomp/qcommon/qcommon_core.cpp. What runs is the exact version,
// written to the original's registers, under the same address (DECOMP_FUNC) in src/decomp.

uint32_t AnimScriptNode_DeletingDtor(uint32_t self, uint32_t vtable, uint32_t flags);

// the case-folded hash of a name: h = rotl(h, 5) ^ c for each character, upper case folded through the C library
uint32_t AnimScript_HashName(uint32_t name) {
    uint32_t h = 0;
    for (uint32_t p = name; at<uint8_t>(p, 0) != 0; p++) {
        const int32_t c = at<int8_t>(p, 0);
        int8_t folded = int8_t(c);
        if (Call(0x001EEF49, {uint32_t(c)}) != 0) folded = int8_t(Call(0x001EED48, {uint32_t(c)}));
        h = ((h >> 27) | (h << 5)) ^ uint32_t(int32_t(folded));
    }
    return h;
}

// empties the two short strings of the object (esi; at +4 and +0x20, freed when they were on the heap)
void AnimScriptNames_Clear(uint32_t self) {
    if (at<uint32_t>(self, 0x34) >= 0x10) Call(kFree, {at<uint32_t>(self, 0x20)});
    at<uint32_t>(self, 0x34) = 0x0F;
    at<uint32_t>(self, 0x30) = 0;
    at<uint8_t>(self, 0x20) = 0;
    if (at<uint32_t>(self, 0x18) >= 0x10) Call(kFree, {at<uint32_t>(self, 4)});
    at<uint32_t>(self, 0x14) = 0;
    at<uint32_t>(self, 0x18) = 0x0F;
    at<uint8_t>(self, 4) = 0;
}

// the right-most node of a tree below node (the +8 links until a nil node, flag +0x29)
uint32_t AnimTree_Rightmost(uint32_t node) {
    while (at<uint8_t>(at<uint32_t>(node, 8), 0x29) == 0) node = at<uint32_t>(node, 8);
    return node;
}

// the left-most node of a tree below node (the +0 links until a nil node, flag +0x29)
uint32_t AnimTree_Leftmost(uint32_t node) {
    while (at<uint8_t>(at<uint32_t>(node, 0), 0x29) == 0) node = at<uint32_t>(node, 0);
    return node;
}

// a map node (esi) with links (eax, ecx, edx), a value copied from value (0x00022900) and its colour; the node in eax
uint32_t AnimMapNode_Construct(uint32_t node, uint32_t left, uint32_t parent, uint32_t right, uint32_t value, uint8_t colour) {
    at<uint32_t>(node, 0) = left;
    at<uint32_t>(node, 4) = parent;
    at<uint32_t>(node, 8) = right;
    CallRegs(0x00022900, {{&X86Context::eax, value}, {&X86Context::edi, node + 0xC}, {&X86Context::esi, node}}, {});
    at<uint8_t>(node, 0x64) = colour;
    at<uint8_t>(node, 0x65) = 0;
    return node;
}

// a string-keyed map node (esi) with links (eax, ecx, edx), the key copied from key with its +0x1c, and its colour;
// the node in eax
uint32_t AnimNameNode_Construct(uint32_t node, uint32_t left, uint32_t parent, uint32_t right, uint32_t key, uint8_t colour) {
    at<uint32_t>(node, 4) = parent;
    at<uint32_t>(node, 0) = left;
    at<uint32_t>(node, 8) = right;
    const uint32_t str = node + 0xC;
    at<uint32_t>(str, 0x18) = 0x0F;
    at<uint32_t>(str, 0x14) = 0;
    at<uint8_t>(str, 4) = 0;
    CallRegs(0x00014CE0, {{&X86Context::ecx, str}, {&X86Context::edi, str}, {&X86Context::esi, node}, {&X86Context::ebp, key}},
             {key, 0, 0xFFFFFFFFu});
    at<uint32_t>(str, 0x1C) = at<uint32_t>(key, 0x1C);
    at<uint8_t>(node, 0x2C) = colour;
    at<uint8_t>(node, 0x2D) = 0;
    return node;
}

// the next node of a tree iterator (edx): the left-most below the right child, else up past the parents it is the
// right child of; nothing for the nil node. eax as the walk leaves it (the nil node reached, or the new node)
uint32_t AnimTreeIter_Next(uint32_t it) {
    uint32_t node = at<uint32_t>(it, 0);
    if (at<uint8_t>(node, 0x29) != 0) return node;
    uint32_t right = at<uint32_t>(node, 8);
    if (at<uint8_t>(right, 0x29) == 0) {
        uint32_t left = at<uint32_t>(right, 0);
        while (at<uint8_t>(left, 0x29) == 0) {
            right = left;
            left = at<uint32_t>(right, 0);
        }
        at<uint32_t>(it, 0) = right;
        return left;
    }
    uint32_t parent = at<uint32_t>(node, 4);
    while (at<uint8_t>(parent, 0x29) == 0 && at<uint32_t>(it, 0) == at<uint32_t>(parent, 8)) {
        at<uint32_t>(it, 0) = parent;
        parent = at<uint32_t>(parent, 4);
    }
    at<uint32_t>(it, 0) = parent;
    return parent;
}

// a map value (edi) copied from another (eax): its three short strings (+0, +0x1c, +0x38) and +0x54; dst in eax
uint32_t AnimMapValue_Copy(uint32_t dst, uint32_t src) {
    for (uint32_t k = 0; k < 3; k++) {
        const uint32_t str = dst + k * 0x1C;
        at<uint32_t>(str, 0x18) = 0x0F;
        at<uint32_t>(str, 0x14) = 0;
        at<uint8_t>(str, 4) = 0;
        CallRegs(0x00014CE0, {{&X86Context::ecx, str}, {&X86Context::ebx, 0}, {&X86Context::edi, dst},
                              {&X86Context::esi, k == 0 ? src : dst + 0x1C}, {&X86Context::ebp, src + 0x1C}},
                 {src + k * 0x1C, 0, 0xFFFFFFFFu});
    }
    at<uint32_t>(dst + 0x1C, 0x38) = at<uint32_t>(src + 0x1C, 0x38);
    return dst;
}

// this in ecx, the flags popped by the callee
DECOMP_FUNC(0001EBD0) {
    ctx.eax = decomp::AnimScriptNode_DeletingDtor(ctx.ecx, 0x0083261C, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the name in eax; the hash in eax
DECOMP_FUNC(0001D830) {
    ctx.eax = decomp::AnimScript_HashName(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// this in esi
DECOMP_FUNC(0001DAF0) {
    decomp::AnimScriptNames_Clear(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// the node in eax; the right-most in eax
DECOMP_FUNC(00022840) {
    ctx.eax = decomp::AnimTree_Rightmost(ctx.eax);
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 8);
    decomp::ReturnCdecl(ctx);
}

// the node in eax; the left-most in eax
DECOMP_FUNC(00022860) {
    ctx.eax = decomp::AnimTree_Leftmost(ctx.eax);
    ctx.ecx = decomp::at<uint32_t>(ctx.eax, 0);
    decomp::ReturnCdecl(ctx);
}

// the node in esi, links in eax, ecx, edx; the value and colour popped by the callee
DECOMP_FUNC(00022880) {
    ctx.eax = decomp::AnimMapNode_Construct(ctx.esi, ctx.eax, ctx.ecx, ctx.edx, decomp::Arg(ctx, 0), uint8_t(decomp::Arg(ctx, 1)));
    ctx.esp += 12;
}

// the node in esi, links in eax, ecx, edx; the key and colour popped by the callee
DECOMP_FUNC(000228B0) {
    ctx.eax = decomp::AnimNameNode_Construct(ctx.esi, ctx.eax, ctx.ecx, ctx.edx, decomp::Arg(ctx, 0), uint8_t(decomp::Arg(ctx, 1)));
    ctx.ecx = (ctx.ecx & ~0xFFu) | uint8_t(decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// the iterator in edx
DECOMP_FUNC(00022970) {
    ctx.eax = decomp::AnimTreeIter_Next(ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// dst in edi, src in eax; dst in eax
DECOMP_FUNC(00022900) {
    ctx.eax = decomp::AnimMapValue_Copy(ctx.edi, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

void W8_core_regs(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }

// HandleTable256_Alloc: the table in eax, the handle's place in ebx
DECOMP_FUNC(000147E0) {
    decomp::HandleTable_Alloc(ctx, 0x000152B0, 0x0001480A, 0x00014DD0, 0x00014833, 0x24, 8);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0002BA90) {
    decomp::SmallObject_Construct(ctx);
    decomp::ReturnCdecl(ctx);
}

// the heap in ecx, the block on the stack (ret 4)
DECOMP_FUNC(00044960) {
    ctx.eax = decomp::SmallHeap_Owns(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the heap in ecx, the size and nosmall on the stack (ret 8)
DECOMP_FUNC(00044850) {
    ctx.eax = decomp::SmallHeap_Alloc(ctx.ecx, decomp::Arg(ctx, 0), ctx.esp + 8);
    ctx.esp += 12;
}

// the heap in ecx, the size and the alignment on the stack (ret 8)
DECOMP_FUNC(00042DE0) {
    ctx.eax = decomp::Heap_AllocFromHeap(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// ResourceManager_Create (the 0x190-byte managers): a manager allocated, registered, its 0x63 slots cleared and its
// vtable set, then kept in its global (0 if the allocation failed). eax and ecx 0 as the clear leaves them, edx the
// manager (eax and edx 0 and ecx the allocator's when it failed)
void ResourceManager_Create(uint32_t entry, uint32_t vtable, uint32_t global) {
    X86Context& ctx = *t_ctx;
    const uint32_t manager = CallAt_managers(entry, kZMallocTagged, {}, {4, 0x190});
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

// ResourceManager_CreateSoundBanks: the sound bank manager (0x84c bytes) allocated, registered, its two flags
// cleared, its table reset, then kept in its global (0 if the allocation failed). eax the table, ecx and edx as the
// reset leaves them (eax 0, ecx 0 and edx the allocator's when it failed)
void ResourceManager_CreateSoundBanks(uint32_t entry) {
    X86Context& ctx = *t_ctx;
    const uint32_t manager = CallAt_managers(entry - 4, kZMallocTagged, {}, {4, 0x84C});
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
    const uint32_t manager = CallAt_managers(entry, kZMallocTagged, {}, {4, 0x0C});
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

MANAGER_DELETING_DTOR(000242C0, 0x00837728)  // DlgManager
MANAGER_DELETING_DTOR(0001ED20, 0x00832660)  // SpgManager
MANAGER_DELETING_DTOR(00024490, 0x0083765C)  // LocStringManager
MANAGER_DELETING_DTOR(000245D0, 0x008376A0)  // DbManager
MANAGER_DELETING_DTOR(00024600, 0x00837618)  // CfgstrManager
MANAGER_DELETING_DTOR(00029960, 0x0083BE8C)  // ModelManager
MANAGER_DELETING_DTOR(00029990, 0x0083BEA4)  // XmpbManager
MANAGER_DELETING_DTOR(0002BF50, 0x0083CE3C)  // AitbManager
MANAGER_DELETING_DTOR(00024EB0, 0)           // ResourceManager (no vtable of its own)

// HeapAllocator_DeletingDtor: the allocator in ecx, the flags on the stack (removed by the function); its block freed
// between its vtable and its base's, then the delete
DECOMP_FUNC(00024400) {
    const uint32_t self = ctx.ecx, flags = Arg(ctx, 0), entry = ctx.esp;
    decomp::at<uint32_t>(self, 0) = 0x008376C4;
    const uint32_t block = decomp::at<uint32_t>(self, 4);
    decomp::CallAt_managers(entry - 4, decomp::kZFree, {{&X86Context::eax, block}}, {block});
    ctx.eax = (ctx.eax & ~0xFFu) | (flags & 0xFFu);
    decomp::at<uint32_t>(self, 0) = 0x0083760C;
    decomp::DeleteIf_managers(entry, self, flags, decomp::kZFree);
    ctx.esp += 8;
}

// ProfileSave_DeletingDtor: the save in ecx, the flags on the stack (removed by the function)
DECOMP_FUNC(00013840) {
    const uint32_t self = ctx.ecx, flags = Arg(ctx, 0), entry = ctx.esp;
    decomp::ProfileSave_Dtor(entry - 8, self);
    decomp::DeleteIf_managers(entry, self, flags, decomp::kZFree);
    ctx.esp += 8;
}

// std_vector_Tidy4: a vector's storage (+4) given back to Z_Free and its three pointers (+4 first, +8 last, +0xc end)
// cleared
uint32_t VectorTidy(uint32_t vec) {
    uint32_t eax = at<uint32_t>(vec, 4);
    if (eax != 0) eax = CallS(kZFree, {eax}, {{kEax, eax}});
    at<uint32_t>(vec, 4) = 0;
    at<uint32_t>(vec, 8) = 0;
    at<uint32_t>(vec, 0xC) = 0;
    return eax;
}

// a std::string at s (text or its buffer +0, size +0x10, capacity +0x14) freed when it had a buffer of its own
// (capacity at least 16; the buffer passed in `reg` as the game loads it) and made empty
void DestroyString(uint32_t s, uint32_t X86Context::*reg) {
    if (at<uint32_t>(s, 0x14) >= 0x10) CallS(kZFree, {at<uint32_t>(s, 0)}, {{reg, at<uint32_t>(s, 0)}});
    at<uint32_t>(s, 0x14) = 0x0F;
    at<uint32_t>(s, 0x10) = 0;
    at<uint8_t>(s, 0) = 0;
}

// std_map_string_DestroyValue: a map node's three strings (+0x3c, +0x20, +4) destroyed in that order
void MapStringDestroyValue(uint32_t node) {
    DestroyString(node + 0x3C, kEax);
    DestroyString(node + 0x20, kEcx);
    DestroyString(node + 0x04, kEdx);
}

// DynArray_AllocIntsZeroed: count words from the script small heap when they fit its largest class (the class table
// +0x28, its last entry by the class count +0x24), else from the script heap (4-aligned; a failure traps), all 0
uint32_t AllocIntsZeroed(uint32_t count, uint32_t trap) {
    X86Context& c = *t_ctx;
    const uint32_t heap = title_global<uint32_t>(kSmallHeap);
    const int32_t last = int32_t(at<uint32_t>(heap, 0x24)) - 1;
    const uint32_t size = count << 2;
    const uint32_t limit = uint32_t(int32_t(at<int16_t>(heap, uint32_t(last > 0 ? last : 0) * 2 + 0x28)));
    uint32_t p = 0;
    if (size <= limit) p = CallS(kSmallHeapAlloc, {size, 0}, {{kEcx, heap}});
    if (p == 0) {
        p = CallS(kHeapAllocIn, {size, 4}, {{kEcx, title_global<uint32_t>(kScriptHeap)}});
        if (p == 0) x86_trap(c, trap, "int3");
    }
    return ZeroWords(p, p + size);
}

// the array's old data given back to the small heap when it owns it, else to the script heap; eax as that leaves it
void FreeOld(uint32_t old) {
    const uint32_t heap = title_global<uint32_t>(kSmallHeap);
    if ((CallS(kSmallHeapOwns, {old}, {{kEcx, heap}}) & 0xFF) != 0) {
        CallS(kSmallHeapFree, {old}, {{kEcx, title_global<uint32_t>(kSmallHeap)}});
    } else {
        CallS(kHeapFreeIn, {old}, {{kEcx, title_global<uint32_t>(kScriptHeap)}});
    }
}

// std_list_BuyHeadNameMap: a 0x2c-byte head
DECOMP_FUNC(00015540) {
    ctx.eax = decomp::BuyHead(0x2C);
    decomp::ReturnCdecl(ctx);
}

// std_list_BuyHeadZ: a 0x10-byte head
DECOMP_FUNC(000215E0) {
    ctx.eax = decomp::BuyHead(0x10);
    decomp::ReturnCdecl(ctx);
}

// std_list_BuyNode8: the value's pointer in ecx; next and prev on the stack (removed by the function)
DECOMP_FUNC(00015850) {
    ctx.eax = decomp::BuyNode8(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// std_list_Insert8: the value's pointer in ecx; the list and the node to insert before on the stack (removed)
DECOMP_FUNC(00015760) {
    ctx.eax = decomp::Insert8(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// std_vector_Tidy4: the vector in ecx
DECOMP_FUNC(00028AD0) {
    ctx.eax = decomp::VectorTidy(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// std_map_string_DestroyValue: the node in esi
DECOMP_FUNC(0001F810) {
    decomp::MapStringDestroyValue(ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// DynArray_AllocIntsZeroed(count, unused): stdcall
DECOMP_FUNC(0001B660) {
    ctx.eax = decomp::AllocIntsZeroed(decomp::Arg(ctx, 0), 0x1B6A3);
    ctx.esp += 12;
}

// DynArray_AllocIntsZeroed_2(count): stdcall
DECOMP_FUNC(0001B6D0) {
    ctx.eax = decomp::AllocIntsZeroed(decomp::Arg(ctx, 0), 0x1B713);
    ctx.esp += 8;
}

// DynArray_Reserve: the array in ecx, the word count on the stack (removed by the function)
DECOMP_FUNC(00015A10) {
    decomp::Reserve(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// DynArray_ResizeZeroed: the array in ecx, the count and the capacity on the stack (removed by the function)
DECOMP_FUNC(00015A90) {
    decomp::ResizeZeroed(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// DynArray_Alloc12: the capacity in eax, the count to clear in esi
DECOMP_FUNC(0001FF10) {
    ctx.eax = decomp::AllocAlignedZeroed(ctx.eax, ctx.esi, 12);
    decomp::ReturnCdecl(ctx);
}

// DynArray_AllocAlignedZeroed: the capacity in eax, the count to clear on the stack (removed by the function)
DECOMP_FUNC(00028530) {
    ctx.eax = decomp::AllocAlignedZeroed(ctx.eax, decomp::Arg(ctx, 0), 4);
    ctx.esp += 8;
}

// Vec3_IsNonZero: 1 when any of a vector's three floats differs from 0.0 (0x00922eb8) or is not a number, else 0;
// xmm0 the zero and xmm1 the last float read (movss loads), as the game leaves them
uint32_t Vec3_IsNonZero(X86Context& c, uint32_t v) {
    const float zero = g(0x00922EB8);
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = c.xmm[1].u[i] = 0;
    c.xmm[0].f[0] = zero;
    for (uint32_t i = 0; i < 3; i++) {
        const float x = at<float>(v, i * 4);
        c.xmm[1].f[0] = x;
        if (!(x == zero)) return 1;
    }
    return 0;
}

// the array in ecx, the value's pointer on the stack (removed by the function)
DECOMP_FUNC(00015B50) {
    decomp::DynArray_PushBack(ctx, ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the vector in esi, the value's pointer on the stack (removed by the function)
DECOMP_FUNC(000138C0) {
    decomp::PtrVector_PushBack(ctx, ctx.esi, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the vector in esi, the count in ebx
DECOMP_FUNC(00013970) {
    decomp::PtrVector_Resize_qcommon_containers(ctx, ctx.esi, ctx.ebx);
    decomp::ReturnCdecl(ctx);
}

TREE_ROTATE(00021330, TreeLrotate, 0x29)
TREE_ROTATE(00021940, TreeLrotate, 0x65)
TREE_ROTATE(00021E20, TreeLrotate, 0x2D)
TREE_ROTATE(00021390, TreeRrotate, 0x29)
TREE_ROTATE(000219A0, TreeRrotate, 0x65)
TREE_ROTATE(00021E80, TreeRrotate, 0x2D)
#define TREE_STEP(addr, fn, nil)          \

TREE_STEP(00022500, TreeDec, 0x29)
TREE_STEP(00022660, TreeDec, 0x2D)
TREE_STEP(00022720, TreeDec, 0x65)
TREE_STEP(000226C0, TreeInc, 0x2D)
TREE_STEP(00022780, TreeInc, 0x65)
#define TREE_END(addr, link, nil)                    \

TREE_END(000225E0, 8, 0x65)
TREE_END(00022620, 8, 0x2D)
TREE_END(00022600, 0, 0x65)
TREE_END(00022640, 0, 0x2D)

// BitSet256_NextSet (words 0..7) and BitIter_Next (words 0..15): the iterator in edx
DECOMP_FUNC(000152B0) {
    ctx.eax = decomp::BitIterNext(ctx, ctx.edx, 7);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00021480) {
    ctx.eax = decomp::BitIterNext(ctx, ctx.edx, 15);
    decomp::ReturnCdecl(ctx);
}

// the list in edx, the key's address on the stack (removed by the callee)
DECOMP_FUNC(00013DF0) {
    ctx.eax = decomp::KeyList_Contains(ctx, ctx.edx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the vector in ecx
DECOMP_FUNC(00013E30) {
    ctx.eax = decomp::Vec3_IsNonZero(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the table in eax
DECOMP_FUNC(00014780) {
    decomp::HandleTable256_Init(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// dst in ecx, src on the stack (removed by the callee)
DECOMP_FUNC(0002B950) {
    decomp::Vec3A_CopyXYZ(ctx, ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// out, x, y, z and the scale on the stack
DECOMP_FUNC(0011FD80) {
    decomp::Vec3_Scale(ctx, ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// out and v on the stack
DECOMP_FUNC(00029AA0) {
    decomp::Vec3A_Normalize(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), {0x0082E620, 0x0082E660, 0x0082E670, 0x0082E6A0});
    decomp::ReturnCdecl(ctx);
}

// Vec3A_NormalizeDup: out and v on the stack
DECOMP_FUNC(000B88C0) {
    decomp::Vec3A_Normalize(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), {0x007CD5F0, 0x007CD630, 0x007CD640, 0x007CD670});
    decomp::ReturnCdecl(ctx);
}

// the list in esi
DECOMP_FUNC(00015810) {
    decomp::std_list_Clear(ctx, ctx.esi);
    decomp::ReturnCdecl(ctx);
}

// std_list_Clear_2: the same, the list in ecx
DECOMP_FUNC(00028B00) {
    decomp::std_list_Clear(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the first string in eax, the end in edi
DECOMP_FUNC(00023510) {
    decomp::std_string_DestroyRange(ctx, ctx.eax, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// a block just allocated from heap counted into its bytes in use and their peak
void CountAlloc(uint32_t heap, uint32_t block) {
    at<uint32_t>(heap, 0x488) += BlockSize(block);
    const uint32_t used = at<uint32_t>(heap, 0x488);
    if (at<uint32_t>(heap, 0x48C) < used) at<uint32_t>(heap, 0x48C) = used;
}

// a handle pool: items +0 (each stride +0x1c bytes, handle at item +8), free list's head +4, used list's head +0x10,
// count +0x20 and index mask +0x24; a list node is next +0, previous +4
uint32_t PoolItem(uint32_t pool, int32_t handle) {
    if (handle < 0) return 0;
    const uint32_t index = at<uint32_t>(pool, 0x24) & uint32_t(handle);
    if (index >= at<uint32_t>(pool, 0x20)) return 0;
    const uint32_t item = at<uint32_t>(pool, 0x1C) * index + at<uint32_t>(pool, 0);
    return at<uint32_t>(item, 8) == uint32_t(handle) ? item : 0;
}

// node taken out of its list and put last in the list whose head is at head
void MoveToTail(uint32_t node, uint32_t head) {
    const uint32_t next = at<uint32_t>(node, 0);
    at<uint32_t>(at<uint32_t>(node, 4), 0) = next;
    at<uint32_t>(at<uint32_t>(node, 0), 4) = at<uint32_t>(node, 4);
    at<uint32_t>(node, 0) = head;
    at<uint32_t>(node, 4) = at<uint32_t>(head, 4);
    at<uint32_t>(at<uint32_t>(head, 4), 0) = node;
    at<uint32_t>(head, 4) = node;
}

// Heap_GetCurrent: the current heap
uint32_t Heap_GetCurrent() { return CurrentHeap(); }

// Heap_SetCurrent: heap made current; returns the one before
uint32_t Heap_SetCurrent(uint32_t heap) {
    const uint32_t old = CurrentHeap();
    CurrentHeap() = heap;
    return old;
}

// Heap_SelectByIndex: the index-th heap made current; returns the one before
uint32_t Heap_SelectByIndex(uint32_t index) { return Heap_SetCurrent(index * kHeapSize + kHeaps); }

// Heap_Sbrk: the current heap's break moved up by size bytes; returns the old break, or -1 when that would reach the
// region's end
uint32_t Heap_Sbrk(uint32_t size) {
    const uint32_t heap = CurrentHeap();
    const uint32_t old = at<uint32_t>(heap, 0x47C);
    const uint32_t brk = size + old;
    if (brk >= at<uint32_t>(heap, 0x478)) return 0xFFFFFFFFu;
    at<uint32_t>(heap, 0x47C) = brk;
    return old;
}

// Heap_FreeIn: a block given back to heap (made current for the free)
void Heap_FreeIn(uint32_t heap, uint32_t block) {
    const uint32_t old = CurrentHeap();
    CurrentHeap() = heap;
    Heap_Free(block);
    CurrentHeap() = old;
}

// Heap_AllocAligned: size bytes at an alignment from the current heap (Heap_MallocAligned 0x00043b70, the heaps set
// up first), counted into its bytes in use and their peak; when it has none, from the heap after it (+0x490), then
// from the default heap's level heaps (0x008ff4a8), each made current for the try; an int3 (when 0x00901aec is set)
// when all fail
uint32_t Heap_AllocAligned(uint32_t align, uint32_t size) {
    if (title_global<uint32_t>(kHeapsReady) == 0) Call(kHeapInitDefaultHeaps, {});
    uint32_t block = Call(kHeapMallocAligned, {align, size});
    const uint32_t heap = CurrentHeap();
    if (block != 0) {
        CountAlloc(heap, block);
        return block;
    }
    if (const uint32_t next = at<uint32_t>(heap, 0x490); next != 0) {
        CurrentHeap() = next;
        block = Heap_AllocAligned(align, size);
        CurrentHeap() = heap;
        if (block != 0) return block;
    }
    if (heap != DefaultHeap()) return block;
    for (int32_t i = 0; i < int32_t(title_global<uint32_t>(kLevelHeapCount)); i++) {
        CurrentHeap() = title_global<uint32_t>(kLevelHeaps + uint32_t(i) * 4);
        block = Heap_AllocAligned(align, size);
        CurrentHeap() = heap;
        if (block != 0) return block;
    }
    if (title_global<uint8_t>(kBreakOnFail) != 0) x86_trap(*t_ctx, 0x00042BD9, "int3");
    return block;
}

// HandlePool_Alloc: the first free item moved to the end of the used list and given a new handle: its old one plus
// the mask plus one (the same index, the next serial), kept positive, and once more when the serial part comes out
// 0; returns it, -1 when none is free
uint32_t HandlePool_Alloc(uint32_t pool) {
    const uint32_t item = at<uint32_t>(pool, 4);
    if (item == pool + 4) return 0xFFFFFFFFu;
    MoveToTail(item, pool + 0x10);
    const uint32_t mask = at<uint32_t>(pool, 0x24);
    const uint32_t handle = (at<uint32_t>(item, 8) + mask + 1) & 0x7FFFFFFF;
    at<uint32_t>(item, 8) = handle;
    if ((handle & ~(mask | 0x80000000u)) == 0) at<uint32_t>(item, 8) = at<uint32_t>(pool, 0x24) + handle + 1;
    return at<uint32_t>(item, 8);
}

// HandlePool_Free: a live handle's item marked free (top bit of its handle) and moved to the end of the free list
void HandlePool_Free(uint32_t pool, int32_t handle) {
    const uint32_t item = PoolItem(pool, handle);
    if (item == 0) return;
    at<uint32_t>(item, 8) |= 0x80000000u;
    MoveToTail(item, pool + 4);
}

// File_GetDeviceBit: an open file's device bit (its record's +4), -1 when it is not open
uint32_t File_GetDeviceBit(int32_t handle) {
    const uint32_t record = File_GetRecord(handle);
    return record != 0 ? at<uint32_t>(record, 4) : 0xFFFFFFFFu;
}

// BitMask64_IndexOfBit: the index of a bit among the bits set in a 64-bit mask (the set bits below it counted),
// -1 when the bit is not in the mask
uint32_t BitMask64_IndexOfBit(X86Context& ctx, uint32_t mask, uint32_t lo, uint32_t hi) {
    const uint32_t m_lo = at<uint32_t>(mask, 0);
    const uint32_t m_hi = at<uint32_t>(mask, 4);
    if ((m_lo & lo) != lo || (m_hi & hi) != hi) {
        ctx.ecx = m_hi & hi;
        ctx.edx = lo;
        return 0xFFFFFFFFu;
    }
    // _allmul: the bit times 2 (the registers as the game has them at each call)
    const uint32_t twice_lo = CallScratch(0x001F1170, {{&X86Context::eax, m_lo & lo}, {&X86Context::ecx, m_hi & hi},
                                                       {&X86Context::edx, lo}}, {lo, hi, 2, 0});
    const uint64_t below = ((uint64_t(ctx.edx) << 32) | twice_lo) - 1;
    const uint32_t b_lo = uint32_t(below) & m_lo, b_hi = uint32_t(below >> 32) & m_hi;
    const uint32_t count = CallScratch(0x000C5560, {{&X86Context::eax, b_lo}, {&X86Context::edx, b_hi}}, {b_lo, b_hi});
    return count - 1;
}

// FixedStr_Copy: at most max of n bytes of a string copied into a fixed string (words, then the bytes left), its
// length stored and a terminator written; returns the terminator's address
uint32_t FixedStr_Copy(X86Context& ctx, uint32_t dest, uint32_t len_out, int32_t n, uint32_t src, int32_t max,
                       uint32_t esp0) {
    const int32_t len = n < max ? n : max;  // cmovnl
    at<uint32_t>(esp0, -4) = ctx.esi;  // its pushes
    at<uint32_t>(esp0, -8) = ctx.edi;
    at<int32_t>(len_out, 0) = len;
    for (uint32_t words = uint32_t(len / 4); words != 0; words--, dest += 4, src += 4)
        at<uint32_t>(dest, 0) = at<uint32_t>(src, 0);
    uint32_t left = uint32_t(at<int32_t>(len_out, 0) % 4);
    uint32_t p = dest;
    ctx.ecx = dest;
    ctx.edx = 0;  // the count of bytes left, run down to 0
    for (; left != 0; left--, p++) {
        const uint8_t c = at<uint8_t>(src + (p - dest), 0);
        ctx.ecx = (ctx.ecx & ~0xFFu) | c;
        at<uint8_t>(p, 0) = c;
    }
    at<uint8_t>(p, 0) = 0;
    return p;
}

// NameTable12_FindFrom1: the 12-byte record (+0 its name) of a table (+0 count, +4 records) whose name matches,
// record 0 left out; 0 for none
uint32_t NameTable12_FindFrom1(X86Context& ctx, uint32_t table, uint32_t name, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ebx;  // its pushes
    at<uint32_t>(esp0, -8) = ctx.ebp;
    at<uint32_t>(esp0, -12) = ctx.esi;
    at<uint32_t>(esp0, -16) = ctx.edi;
    const uint32_t count = at<uint32_t>(table, 0);
    if (count <= 1) return 0;
    const uint32_t records = at<uint32_t>(table, 4);
    ctx.edx = records;
    for (uint32_t i = 1; i < count; i++) {
        uint32_t s = at<uint32_t>(records, i * 12);
        uint32_t t = name;
        bool same;
        for (;;) {
            uint8_t c = at<uint8_t>(s, 0);
            ctx.ecx = (ctx.ecx & ~0xFFu) | c;
            if (c != at<uint8_t>(t, 0)) { same = false; break; }
            if (c == 0) { same = true; break; }
            c = at<uint8_t>(s, 1);
            ctx.ecx = (ctx.ecx & ~0xFFu) | c;
            if (c != at<uint8_t>(t, 1)) { same = false; break; }
            s += 2, t += 2;
            if (c == 0) { same = true; break; }
        }
        if (same) {
            ctx.ecx = i * 3;
            return records + i * 12;
        }
    }
    return 0;
}

// BlockTail80_Clear: the words +0x80 to +0xfc of a block cleared; ecx 0, as the game leaves it
void BlockTail80_Clear(X86Context& ctx, uint32_t block) {
    ctx.ecx = 0;
    for (uint32_t o = 0x80; o < 0x100; o += 4) at<uint32_t>(block, o) = 0;
}

// HandleTable256_Free: a handle (its slot in the low byte, the slot's serial above it) given back when its serial
// matches: the slot's bit set in the free mask (+0), its serial (+0x24) moved on and its value (+0x20) cleared;
// eax, ecx and edx as the game leaves them
void HandleTable256_Free(X86Context& ctx, uint32_t table, uint32_t handle, uint32_t esp0) {
    ctx.eax = handle;
    if (handle == 0) return;
    const uint32_t slot = handle & 0xFF;
    ctx.edx = slot;
    ctx.ecx = at<uint32_t>(table, 0x24 + slot * 8);
    ctx.eax = handle >> 8;
    if (ctx.ecx != ctx.eax) return;
    at<uint32_t>(esp0, -4) = ctx.edi;
    ctx.ecx = slot & 0x1F;
    ctx.eax = slot >> 5;
    at<uint32_t>(table, ctx.eax * 4) |= 1u << ctx.ecx;
    at<uint32_t>(table, 0x24 + slot * 8) += 1;
    at<uint32_t>(table, 0x20 + slot * 8) = 0;
}

// NameMap_NodeCtor: a name map's node built: links ecx and edx (+0, +4), the value (+8) and the 32-byte fixed name
// (+0xc, its length byte +0x2b) from the source (value +0, name +4); the length is stored into the pushed ecx slot,
// which the game pops back into ecx
uint32_t NameMap_NodeCtor(X86Context& ctx, uint32_t node, uint32_t src, uint32_t esp0) {
    at<uint32_t>(esp0, -4) = ctx.ecx;
    at<uint32_t>(node, 0) = ctx.ecx;
    at<uint32_t>(node, 4) = ctx.edx;
    at<uint32_t>(node, 8) = at<uint32_t>(src, 0);
    const uint32_t name = src + 4;
    const uint32_t most = at<uint8_t>(name, 0x1F);
    at<uint32_t>(esp0, -8) = ctx.edi;
    at<uint32_t>(esp0, -12) = most;
    at<uint32_t>(esp0, -16) = name;
    at<uint32_t>(esp0, -20) = 0x1F;
    at<uint32_t>(esp0, -24) = esp0 - 4;
    at<uint32_t>(esp0, -28) = node + 0xC;
    at<uint32_t>(esp0, -32) = 0x00015905;  // the call's return address
    const uint32_t edi = ctx.edi;
    ctx.edi = node + 0xC;
    FixedStr_Copy(ctx, node + 0xC, esp0 - 4, 0x1F, name, int32_t(most), esp0 - 32);
    ctx.edi = edi;
    at<uint8_t>(node, 0x2B) = at<uint8_t>(esp0, -4);
    ctx.ecx = at<uint32_t>(esp0, -4);
    return node;
}

// std_tree_UpperBound29: the first node of a string-keyed tree (nodes as std_map_string_LowerBound's, the nil flag at
// +0x29) whose key is greater than key (head's node when there is none); the keys compared the same way, key first.
// ecx and edx as the game leaves them
uint32_t std_tree_UpperBound29(X86Context& ctx, uint32_t map, uint32_t key, uint32_t esp0) {
    const uint32_t head = at<uint32_t>(map, 4);
    uint32_t node = at<uint32_t>(head, 4);
    const uint8_t root_nil = at<uint8_t>(node, 0x29);
    ctx.ecx = (ctx.ecx & ~0xFFu) | root_nil;
    at<uint32_t>(esp0, -0x0C) = head;
    at<uint32_t>(esp0, -0x10) = ctx.ebp;
    if (root_nil != 0) return head;
    at<uint32_t>(esp0, -0x14) = ctx.ebx;
    at<uint32_t>(esp0, -0x18) = ctx.esi;
    const uint32_t ksize = at<uint32_t>(key, 0x14);
    at<uint32_t>(esp0, -0x1C) = ctx.edi;
    at<uint32_t>(esp0, -4) = ksize;
    at<uint32_t>(esp0, -8) = ksize;
    for (;;) {
        const uint32_t nsize = at<uint32_t>(node, 0x20);
        const uint32_t nchars = at<uint32_t>(node, 0x24) >= 0x10 ? at<uint32_t>(node, 0x10) : node + 0x10;
        ctx.ecx = ksize;
        ctx.edx = 0x10;
        int32_t r = 0;
        if (ksize != 0) {
            ctx.ecx = ksize >= nsize ? nsize : ksize;
            const uint32_t kchars = at<uint32_t>(key, 0x18) >= 0x10 ? at<uint32_t>(key, 4) : key + 4;
            ctx.edx = 0;
            for (uint32_t i = 0; ctx.ecx != 0;) {
                const uint8_t a = at<uint8_t>(kchars, i), b = at<uint8_t>(nchars, i);
                ctx.ecx--, i++;
                if (a != b) {
                    r = a < b ? -1 : 1;
                    break;
                }
            }
            ctx.edx = uint32_t(r);
        }
        bool left;
        if (r != 0) {
            left = r < 0;
        } else if (ksize < nsize) {
            left = true;
        } else {
            ctx.edx = ksize != nsize ? 1 : 0;
            left = false;
        }
        if (left) {
            at<uint32_t>(esp0, -0x0C) = node;
            node = at<uint32_t>(node, 0);
        } else {
            node = at<uint32_t>(node, 8);
        }
        if (at<uint8_t>(node, 0x29) != 0) return at<uint32_t>(esp0, -0x0C);
    }
}

// a small heap: its pools' count +0 and the pools from +4 (8 at most), the pools' ids' count +0x24 and the ids (16-bit)
// from +0x28, three flags at +0x38; a pool's blocks lie in [+0x18, +0x1c], its free count +8 and free list +0x24

// SmallHeap_Init: a small heap's pools made from a table (its count +0, then 12-byte entries: base, size, block
// count), each pool 0x28 bytes from the zone heaps (0 when there is none), with the two flags; this back
uint32_t SmallHeap_Init(X86Context& c, uint32_t heap, uint32_t table, uint8_t flag0, uint8_t flag2) {
    at<uint32_t>(heap, 0) = 0;
    at<uint32_t>(heap, 0x24) = 0;
    at<uint8_t>(heap, 0x38) = flag0;
    at<uint8_t>(heap, 0x39) = 0;
    at<uint8_t>(heap, 0x3A) = flag2;
    uint32_t index = 0;
    for (uint32_t e = table + 4; e != table + at<uint32_t>(table, 0) * 12 + 4; e += 12, index++) {
        uint32_t pool = CallScratch(kZMallocThunk, {}, {0x28});
        if (pool != 0) {
            pool = CallScratch(kSmallHeapInitPool, {{&X86Context::ecx, pool}},
                               {at<uint32_t>(e, 0), at<uint32_t>(e, 8), index & 0xFFFF, at<uint32_t>(e, 4)});
        }
        const int32_t pools = int32_t(at<uint32_t>(heap, 0));
        if (pools < 8) {
            at<uint32_t>(heap, 4 + uint32_t(pools) * 4) = pool;
            at<uint32_t>(heap, 0)++;
        }
        const int32_t ids = int32_t(at<uint32_t>(heap, 0x24));
        if (ids < 8) {
            at<uint16_t>(heap, 0x28 + uint32_t(ids) * 2) = at<uint16_t>(e, 0);
            at<uint32_t>(heap, 0x24)++;
        }
    }
    (void)c;
    return heap;
}

// the hooks' table on the stack
DECOMP_FUNC(000938F0) {
    decomp::Mem_SetAllocatorHooks(ctx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the heap, the region's start and end and the next heap on the stack
DECOMP_FUNC(00042470) {
    decomp::Heap_Init(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the heap in ecx, the size on the stack (removed by the function)
DECOMP_FUNC(00042DA0) {
    ctx.eax = decomp::Heap_CreateFromZone(ctx, ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the heap on the stack
DECOMP_FUNC(00042560) {
    ctx.eax = decomp::Heap_DetachRegion(ctx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the small heap in ecx; the table and the two flags on the stack (removed by the function)
DECOMP_FUNC(00044770) {
    ctx.eax = decomp::SmallHeap_Init(ctx, ctx.ecx, decomp::Arg(ctx, 0), uint8_t(decomp::Arg(ctx, 1)),
                                     uint8_t(decomp::Arg(ctx, 2)));
    ctx.esp += 16;
}

// the small heap in ecx
DECOMP_FUNC(00044810) {
    decomp::SmallHeap_Destroy(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the small heap in ecx, the block on the stack (removed by the function)
DECOMP_FUNC(00044910) {
    decomp::SmallHeap_Free(ctx, ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

DECOMP_FUNC(00042860) {
    ctx.eax = decomp::Heap_GetCurrent();
    decomp::ReturnCdecl(ctx);
}

// the heap on the stack
DECOMP_FUNC(00042CA0) {
    ctx.eax = decomp::Heap_SetCurrent(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the index on the stack
DECOMP_FUNC(00042AC0) {
    ctx.eax = decomp::Heap_SelectByIndex(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the size on the stack
DECOMP_FUNC(00042830) {
    ctx.eax = decomp::Heap_Sbrk(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the block on the stack
DECOMP_FUNC(00042680) {
    ctx.eax = decomp::Heap_Free(decomp::Arg(ctx, 0), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the heap and the block on the stack
DECOMP_FUNC(00042710) {
    decomp::Heap_FreeIn(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the heap in ecx, the block on the stack (removed by the function)
DECOMP_FUNC(00042E30) {
    decomp::Heap_FreeIn(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the heap and the block on the stack
DECOMP_FUNC(00042870) {
    ctx.eax = decomp::Heap_FreeFromOwner(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the alignment and the size on the stack
DECOMP_FUNC(00042AF0) {
    ctx.eax = decomp::Heap_AllocAligned(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// Heap_Alloc16: 16-byte aligned; the size on the stack
DECOMP_FUNC(00042C30) {
    ctx.eax = decomp::Heap_AllocAligned(0x10, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// Heap_Alloc16_2: the same; the size on the stack
DECOMP_FUNC(00042C40) {
    ctx.eax = decomp::Heap_AllocAligned(0x10, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// AlignedAllocator_Alloc: Mem_AlignedAlloc with no flags, 0 for 0 bytes; size and alignment on the stack (removed by
// the function)
DECOMP_FUNC(00094120) {
    using decomp::Arg;
    const uint32_t size = Arg(ctx, 0);
    ctx.eax = size == 0 ? 0 : decomp::Call(0x00093950, {size, Arg(ctx, 1), 0});  // Mem_AlignedAlloc
    ctx.esp += 12;
}

// the pool on the stack
DECOMP_FUNC(000CB510) {
    ctx.eax = decomp::HandlePool_Alloc(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the pool and the handle on the stack
DECOMP_FUNC(000CB580) {
    decomp::HandlePool_Free(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

// File_GetRecord: the handle in esi
DECOMP_FUNC(000C9320) {
    ctx.eax = decomp::File_GetRecord(int32_t(ctx.esi));
    decomp::ReturnCdecl(ctx);
}

// the handle on the stack
DECOMP_FUNC(000C9390) {
    ctx.eax = decomp::File_GetDeviceBit(int32_t(decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// the state in eax (ecx and edx kept)
DECOMP_FUNC(000C9490) {
    ctx.eax = decomp::File_RequestStateToStatus(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the handle on the stack
DECOMP_FUNC(000C9D10) {
    ctx.eax = decomp::File_GetSize(int32_t(decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// the handle on the stack
DECOMP_FUNC(000C9DB0) {
    ctx.eax = decomp::File_GetRequestStatus(int32_t(decomp::Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// File_GetDriverData: the handle in esi
DECOMP_FUNC(000C93D0) {
    ctx.eax = decomp::File_GetDriverData(int32_t(ctx.esi));
    decomp::ReturnCdecl(ctx);
}

// the buffer, the length's address, the most and the string on the stack
DECOMP_FUNC(00044330) {
    using decomp::Arg;
    decomp::Str_AppendBounded(ctx, Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2)), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// the angles in edi, out in esi
DECOMP_FUNC(00013C60) {
    decomp::AnglesToForward(ctx, ctx.edi, ctx.esi, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the bit in ecx
DECOMP_FUNC(000C9250) {
    ctx.eax = decomp::File_FindDeviceForBit(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the bit and out on the stack
DECOMP_FUNC(000C9940) {
    ctx.eax = decomp::File_GetDeviceInfoForBit(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// IntHashMap_Find: the map in esi, the key's address in ecx, out in eax
DECOMP_FUNC(00014E40) {
    decomp::HashMap_FindKey<true>(ctx, ctx.esi, ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the mask in eax, the bit's low and high words on the stack
DECOMP_FUNC(000C56B0) {
    ctx.eax = decomp::BitMask64_IndexOfBit(ctx, ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// dest, the length's address, n, the string and the most on the stack
DECOMP_FUNC(00044370) {
    using decomp::Arg;
    ctx.eax = decomp::FixedStr_Copy(ctx, Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2)), Arg(ctx, 3),
                                    int32_t(Arg(ctx, 4)), ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the table in eax, the name on the stack (removed by the function)
DECOMP_FUNC(00026050) {
    ctx.eax = decomp::NameTable12_FindFrom1(ctx, ctx.eax, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the block in eax
DECOMP_FUNC(000261D0) {
    decomp::BlockTail80_Clear(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the value's address in edx, dest and the count on the stack
DECOMP_FUNC(0001B810) {
    ctx.eax = decomp::std_UninitializedFillN4_2(ctx, ctx.edx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the table in esi, the handle on the stack (removed by the function)
DECOMP_FUNC(00014850) {
    decomp::HandleTable256_Free(ctx, ctx.esi, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// the node in esi, its links in ecx and edx, the source in eax
DECOMP_FUNC(000158E0) {
    ctx.eax = decomp::NameMap_NodeCtor(ctx, ctx.esi, ctx.eax, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// out, the body and the vector on the stack
DECOMP_FUNC(0002AC30) {
    decomp::PhysBody_RotateVector(ctx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00021200) {
    ctx.eax = decomp::std_map_string_LowerBound(ctx, ctx.eax, ctx.ecx, ctx.esp, 0x2D);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00022300) {
    ctx.eax = decomp::std_map_string_LowerBound(ctx, ctx.eax, ctx.ecx, ctx.esp, 0x29);
    decomp::ReturnCdecl(ctx);
}

// the map in eax, the key on the stack (removed by the function)
DECOMP_FUNC(000223B0) {
    ctx.eax = decomp::std_tree_UpperBound29(ctx, ctx.eax, decomp::Arg(ctx, 0), ctx.esp);
    ctx.esp += 8;
}

// a float to an int by _ftol, the way the game's fld/call pair does it (ecx and edx as _ftol leaves them)
uint32_t Ftol(float f) {
    x87_push(*t_ctx, double(f));
    return CallScratch(kFtol, {}, {});
}

X86Xmm Splat(float f) {
    X86Xmm x;
    for (uint32_t i = 0; i < 4; i++) x.f[i] = f;
    return x;
}

// the colour and the scale vector on the stack
DECOMP_FUNC(000A7670) {
    ctx.eax = decomp::apsColor_PackScaled(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// the summary's address on the stack
DECOMP_FUNC(00043020) {
    decomp::Heap_GetMallInfo(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// a fixed string's printf: its length byte and first byte cleared, vsprintf into it, its length kept in its last
// byte. eax the string, ecx's low byte 0 as the length loop leaves it, edx the string + 1
void FixedStr_Printf(uint32_t entry, uint32_t dest, uint32_t length_at) {
    X86Context& ctx = *t_ctx;
    const uint32_t format = kernel::R32(entry + 4);
    at<uint8_t>(dest, length_at) = 0;
    at<uint8_t>(dest, 0) = 0;
    CallAt_qcommon_glue(entry, kVsprintf, {{&X86Context::eax, entry + 8}, {&X86Context::ecx, format}}, {dest, format, entry + 8});
    uint32_t end = dest;
    while (at<uint8_t>(end, 0) != 0) end++;
    at<uint8_t>(dest, length_at) = uint8_t(end - dest);
    ctx.eax = dest, ctx.ecx = Lo8(ctx.ecx, 0), ctx.edx = dest + 1;
}

// ShortString_Printf: the 0x80-byte string in esi; the format and its arguments on the stack
DECOMP_FUNC(00013940) {
    decomp::FixedStr_Printf(ctx.esp, ctx.esi, 0x7F);
    decomp::ReturnCdecl(ctx);
}

// FixedStr64_Printf: the 0x40-byte string in esi; the format and its arguments on the stack
DECOMP_FUNC(00029680) {
    decomp::FixedStr_Printf(ctx.esp, ctx.esi, 0x3F);
    decomp::ReturnCdecl(ctx);
}

// Mat34_FromRotationVector: the rotation about v (16 bytes) by its length times scale (x87): the identity
// (Matrix_Identity) when the length is below 0x0083effc; else the axis v over its length and the sine and cosine of
// the angle (the recompiled fsin and fcos)
void Mat34_FromRotationVector(X86Context& c, uint32_t out, uint32_t v, float scale) {
    float vv[4];
    for (int i = 0; i < 4; i++) vv[i] = at<float>(v, i * 4);
    const float len = SseLength(vv[0], vv[1], vv[2], 0x007CD650, 0x007CD630, 0x007CD640);
    if (g(kTinyLen) > len) {
        CallScratch(0x0001C140, {}, {out});
        return;
    }
    const double angle = X87(double(len) * double(scale));
    const float inv = g(kOne) / len;
    float axis[4];
    for (int i = 0; i < 4; i++) axis[i] = inv * vv[i];
    const float co = float(std::cos(angle));
    const float s = float(std::sin(angle));
    Mat34_FromAxisSinCos(c, out, axis, s, co);
}

// Mat34_RotationBetweenVectors: the rotation taking a to b (16 bytes each): about their cross product, the identity
// (Matrix_Identity) when its squared length is below 0x0083effc; the sine and cosine from the cross product's length
// and the dot product over their joint length (x87)
void Mat34_RotationBetweenVectors(X86Context& c, uint32_t out, uint32_t a, uint32_t b) {
    float av[4], bv[4];
    for (int i = 0; i < 4; i++) av[i] = at<float>(a, i * 4), bv[i] = at<float>(b, i * 4);
    // (a1 b2 - a2 b1, a2 b0 - a0 b2, a0 b1 - a1 b0) from the game's two shuffled products
    const float m0 = av[0] * bv[1], n0 = av[1] * bv[0];
    const float m1 = av[1] * bv[2], n1 = av[2] * bv[1];
    const float m2 = av[2] * bv[0], n2 = av[0] * bv[2];
    const float m3 = av[3] * bv[3], n3 = av[3] * bv[3];
    const float cross[4] = {m1 - n1, m2 - n2, m0 - n0, m3 - n3};
    const float c0 = cross[0] * cross[0], c1 = cross[1] * cross[1], c2 = cross[2] * cross[2];
    float len2 = c0 + c1;
    len2 = len2 + c2;
    if (g(kTinyLen) > len2) {
        CallScratch(0x0001C140, {}, {out});
        return;
    }
    const float len = float(X87(std::sqrt(double(len2))));
    const float inv = float(X87(double(g(kOne)) / double(len)));
    float axis[4];
    for (int i = 0; i < 4; i++) axis[i] = cross[i] * inv;
    const float p0 = av[0] * bv[0], p1 = av[1] * bv[1], p2 = av[2] * bv[2];
    float dot = p0 + p1;
    dot = dot + p2;
    const double dd = X87(double(dot) * double(dot));
    const double ll = X87(double(len) * double(len));
    const float norm = float(X87(std::sqrt(X87(dd + ll))));
    const float k = g(kOne) / norm;
    Mat34_FromAxisSinCos(c, out, axis, k * len, k * dot);
}

// FastAcos: the arc cosine of x by the game's polynomials: below 0x0083eb24 in size the odd series in |x|, else the
// one in sqrt((1 - |x|) / 2) (x87); the series (negated for a negative x) kept in x's stack slot and taken from
// 0x0083ed0c in x87, which is the answer; xmm0 the series, xmm1 its negation or 0
double FastAcos(uint32_t slot) {
    const float x = at<float>(slot, 0);
    const float a = std::fabs(x);
    float r;
    if (g(kHalf) > a) {
        const float a2 = a * a;
        const float a3 = a2 * a;
        const float a5 = a3 * a2;
        const float a7 = a5 * a2;
        const float t1 = a3 * g(0x0083EE9C);
        const float t2 = a5 * g(0x0083EE98);
        r = a7 * g(0x0083EE94);
        r = r + t2;
        r = r + t1;
        r = r + a;
    } else {
        double d = X87(double(g(kOne)) - double(a));
        d = X87(d * double(g(kHalf)));
        const float s = float(X87(std::sqrt(std::fabs(d))));
        const float s2 = s * s;
        const float s3 = s2 * s;
        const float s5 = s3 * s2;
        const float s7 = s5 * s2;
        const float t3 = s * g(0x0083EBA8);
        const float t1 = s3 * g(0x0083EE90);
        const float t2 = s5 * g(0x0083ED2C);
        r = s7 * g(0x0083EE8C);
        r = r - t2;
        r = r - t1;
        r = r - t3;
        r = r + g(0x0083EE88);
    }
    SetLanes(t_ctx->xmm[0], r, 0.0f, 0.0f, 0.0f);
    SetLanes(t_ctx->xmm[1], 0.0f, 0.0f, 0.0f, 0.0f);
    if (0.0f > x) r = 0.0f - r, t_ctx->xmm[1].f[0] = r;
    at<float>(slot, 0) = r;
    return X87(double(g(0x0083ED0C)) - double(r));
}

// RayPlaneIntersectFrac: the ray's fraction for the plane through q with normal n (16 bytes each), as the game takes
// it: n.(p - q) over n.dir; the constant 0x007cc950 when |n.dir| is below 0x0083ed50
double RayPlaneIntersectFrac(uint32_t p, uint32_t n, uint32_t q, uint32_t dir) {
    float nv[4];
    for (int i = 0; i < 4; i++) nv[i] = at<float>(n, i * 4);
    const float d0 = nv[0] * at<float>(dir, 0), d1 = nv[1] * at<float>(dir, 4), d2 = nv[2] * at<float>(dir, 8);
    float denom = d0 + d1;
    denom = denom + d2;
    if (g(0x0083ED50) > std::fabs(denom)) return double(g(0x007CC950));
    float e[3];
    for (int i = 0; i < 3; i++) e[i] = nv[i] * (at<float>(p, i * 4) - at<float>(q, i * 4));
    float num = e[0] + e[1];
    num = num + e[2];
    return double(num / denom);
}

// Sphere_Merge: the centre in ecx, the radius's address in edx, the other centre in eax, its radius on the stack
DECOMP_FUNC(0002A230) {
    decomp::Sphere_Merge(ctx, ctx.ecx, ctx.edx, ctx.eax, decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// Mat34_FromAxisSinCos: out, the axis, the sine and the cosine on the stack
DECOMP_FUNC(000B8ED0) {
    float axis[4];
    for (uint32_t i = 0; i < 4; i++) axis[i] = decomp::at<float>(Arg(ctx, 1), i * 4);
    decomp::Mat34_FromAxisSinCos(ctx, Arg(ctx, 0), axis, decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

// Mat34_FromRotationVector: out, the vector and the scale on the stack
DECOMP_FUNC(000B9080) {
    decomp::Mat34_FromRotationVector(ctx, Arg(ctx, 0), Arg(ctx, 1), decomp::ArgF(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// Mat34_RotationBetweenVectors: out, a and b on the stack
DECOMP_FUNC(000B9180) {
    decomp::Mat34_RotationBetweenVectors(ctx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// Mat44_InverseRigid_2: out and in on the stack
DECOMP_FUNC(00029E30) {
    decomp::Mat44_InverseRigid_2(ctx, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// FastAcos: x on the stack; the answer in st0
DECOMP_FUNC(000A7570) {
    const double r = decomp::FastAcos(ctx.esp + 4);
    x87_push(ctx, r);
    decomp::ReturnCdecl(ctx);
}

// RayPlaneIntersectFrac: p, n, q and dir on the stack; the answer in st0
DECOMP_FUNC(000AFF30) {
    const double r = decomp::RayPlaneIntersectFrac(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3));
    x87_push(ctx, r);
    decomp::ReturnCdecl(ctx);
}

// Heap_MallInfo: the heap's allocation summary taken (Heap_GetMallInfo 0x00043020) into the game's frame and dropped;
// eax, ecx and edx as that call leaves them
DECOMP_FUNC(00043150) {
    const uint32_t info = ctx.esp - 0x28;
    const uint32_t entry = ctx.esp;
    {
        decomp::GameEsp esp(info);
        decomp::CallScratch(0x00043020, {{&X86Context::eax, info}}, {info});
    }
    ctx.esp = entry;
    decomp::ReturnCdecl(ctx);
}

int32_t Save_FirstPort() { return 0; }

int32_t Save_LastPort() { return 8; }

// the save system set up: the value kept, the default drive names, no port (8) and no result; returns the result (0)
uint32_t Save_Init(X86Context& c, uint32_t value) {
    title_global<uint32_t>(kInitValue) = value;
    Save_SetDriveNames(c, kDefaultDriveNames);
    Save_SetPort(8);
    Save_SetLastResult(0);
    return Save_GetLastResult();
}

// a device error as the game's own code: none 0, 0x70 (disk full) -3, 0x55 -17, 0x48f -10, anything else -1
int32_t Save_TranslateError(int32_t error) {
    switch (error) {
    case 0: return 0;
    case 0x70: return -3;
    case 0x55: return -17;
    case 0x48F: return -10;
    default: return -1;
    }
}

DECOMP_FUNC(000D0C40) {
    ctx.eax = decomp::Save_GetLastResult();
    decomp::ReturnCdecl(ctx);
}

// the result on the stack
DECOMP_FUNC(000D0C50) {
    ctx.eax = Arg(ctx, 0);
    decomp::Save_SetLastResult(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Save_SetPathPrefix: the prefix on the stack copied to 0x920aa8; eax past its zero, edx the copy's distance and cl 0,
// as the game leaves them
DECOMP_FUNC(000D0C60) {
    const uint32_t src = Arg(ctx, 0);
    ctx.edx = decomp::kPathPrefix - src;
    ctx.eax = decomp::CopyBytes(decomp::kPathPrefix, src);
    ctx.ecx = decomp::LowZero(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// Save_GetData
DECOMP_FUNC(000D0C80) {
    ctx.eax = decomp::kPathPrefix;
    decomp::ReturnCdecl(ctx);
}

// Save_SetPort: the port on the stack
DECOMP_FUNC(000D0C90) {
    ctx.eax = Arg(ctx, 0);
    decomp::Save_SetPort(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// Save_GetPort
DECOMP_FUNC(000D0CA0) {
    ctx.eax = decomp::title_global<uint32_t>(decomp::kPort);
    decomp::ReturnCdecl(ctx);
}

// Save_SetListener: the listener on the stack
DECOMP_FUNC(000D0CB0) {
    ctx.eax = Arg(ctx, 0);
    decomp::title_global<uint32_t>(decomp::kListener) = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

// Save_SetDeviceRemovedListener: the listener on the stack
DECOMP_FUNC(000D0CC0) {
    ctx.eax = Arg(ctx, 0);
    decomp::title_global<uint32_t>(decomp::kRemovedListener) = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

// Save_GetBuffer
DECOMP_FUNC(000D0CF0) {
    ctx.eax = decomp::title_global<uint32_t>(decomp::kBuffer);
    decomp::ReturnCdecl(ctx);
}

// Save_GetBufferSize
DECOMP_FUNC(000D0D00) {
    ctx.eax = decomp::title_global<uint32_t>(decomp::kBufferSize);
    decomp::ReturnCdecl(ctx);
}

// SaveRequest_SetFileName: the request in ecx, the name on the stack (removed by the function); dl 0 as the game
// leaves it
DECOMP_FUNC(000D0D10) {
    ctx.eax = decomp::SaveRequest_Reset(ctx.ecx, Arg(ctx, 0));
    ctx.edx = decomp::LowZero(ctx.edx);
    ctx.esp += 8;
}

// SaveRequest_AddFile: the request in ecx, the name and two words on the stack (removed by the function)
DECOMP_FUNC(000D0D50) {
    decomp::SaveRequest_AddFile(ctx, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    ctx.esp += 16;
}

// SaveRequest_NextFile: the request in ecx, where the name and the two words go on the stack (removed by the
// function)
DECOMP_FUNC(000D0DD0) {
    decomp::SaveRequest_NextFile(ctx, ctx.ecx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    ctx.esp += 16;
}

// SaveRequest_GetFileName: the request in ecx
DECOMP_FUNC(000D0E30) {
    ctx.eax = ctx.ecx + 0x248;
    decomp::ReturnCdecl(ctx);
}

// Save_GetOpState
DECOMP_FUNC(000D0E40) {
    ctx.eax = decomp::title_global<uint32_t>(decomp::kOpState);
    decomp::ReturnCdecl(ctx);
}

// Save_SetDriveNames: the names on the stack
DECOMP_FUNC(000D0E60) {
    decomp::Save_SetDriveNames(ctx, Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// SaveRequest_Init: the request in ecx, the name on the stack (removed by the function); returns the request, ecx 0
// and edx past the name's zero as the game leaves them
DECOMP_FUNC(000D11D0) {
    const uint32_t req = ctx.ecx;
    ctx.edx = decomp::SaveRequest_Reset(req, Arg(ctx, 0));
    ctx.eax = req, ctx.ecx = 0;
    ctx.esp += 8;
}

// Save_TranslateError: the error on the stack
DECOMP_FUNC(000D1360) {
    ctx.eax = uint32_t(decomp::Save_TranslateError(int32_t(Arg(ctx, 0))));
    decomp::ReturnCdecl(ctx);
}

// Save_LastPort
DECOMP_FUNC(000D13D0) {
    ctx.eax = uint32_t(decomp::Save_LastPort());
    decomp::ReturnCdecl(ctx);
}

// Save_Init: the value on the stack
DECOMP_FUNC(000D1410) {
    ctx.eax = decomp::Save_Init(ctx, Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// BytesToBlocks: the size's low and high words on the stack
DECOMP_FUNC(000D1610) {
    ctx.eax = decomp::BytesToBlocks(ctx, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// Save_PortToDevice: the port and where the controller and slot go on the stack
DECOMP_FUNC(000D1630) {
    ctx.eax = uint32_t(decomp::Save_PortToDevice(ctx, int32_t(Arg(ctx, 0)), Arg(ctx, 1), Arg(ctx, 2),
                                                 kernel::R32(ctx.esp)));
    decomp::ReturnCdecl(ctx);
}

void W32_scr_entfields(uint32_t a, uint32_t v) { kernel::W32(a, v); }

    DECOMP_FUNC(addr) {                      \
        decomp::Ent_GetInt(ctx, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);            \
    }

    DECOMP_FUNC(addr) {                        \
        decomp::Ent_GetFloat(ctx, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);              \
    }

    DECOMP_FUNC(addr) {                            \
        decomp::Ent_SetInt(ctx, keep, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);                  \
    }

    DECOMP_FUNC(addr) {                              \
        decomp::Ent_SetFloat(ctx, keep, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);              \
    }

    DECOMP_FUNC(addr) {                            \
        decomp::Ent_SetVec(ctx, keep, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);       \
    }

    DECOMP_FUNC(addr) {                      \
        decomp::Ent_GetVec(ctx, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);       \
    }

    DECOMP_FUNC(addr) {                                           \
        decomp::Ent_SetString(ctx, keep, sub, cb, off, ret_cb, ret_set); \
        decomp::ReturnCdecl(ctx);                                 \
    }

    DECOMP_FUNC(addr) {                                                  \
        static const uint32_t rets[6] = {r0, r1, r2, r3, r4, r5};        \
        decomp::Ent_GetString(ctx, sub, cb, off, rets);                  \
        decomp::ReturnCdecl(ctx);                                        \
    }

    DECOMP_FUNC(addr) {                       \
        decomp::Ent_GetWord(ctx, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);             \
    }

    DECOMP_FUNC(addr) {                               \
        decomp::Ent_SetNarrow(ctx, size, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);                     \
    }

    DECOMP_FUNC(addr) {                               \
        decomp::Ent_GetNarrow(ctx, size, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);                     \
    }

// the accessors by kind (the getters first), by address
// words
ENT_GET_INT(00017020, 0, 0x008D20E8, 0x2A0, 0x00017062)
ENT_GET_INT(00017710, 0, 0x008D20E8, 0x370, 0x00017752)
ENT_GET_INT(000177D0, 0, 0x008D20E8, 0x350, 0x00017812)
ENT_GET_INT(00017890, 0, 0x008D20E8, 0x358, 0x000178D2)
ENT_GET_INT(00017C90, 0, 0x008D20E8, 0x3B4, 0x00017CD2)
ENT_GET_INT(00018140, 0, 0x008D20E8, 0x354, 0x00018182)
ENT_GET_INT(00018310, 0, 0x008D20E8, 0x290, 0x00018352)
ENT_GET_INT(000183D0, 0, 0x008D2104, 0x29C, 0x00018412)
ENT_GET_INT(00018C90, 0x240, 0x008D20E8, 0x830, 0x00018CDC)
ENT_GET_INT(00018D50, 0x240, 0x008D20E8, 0x7B0, 0x00018D9C)
ENT_GET_INT(00018E10, 0x240, 0x008D20E8, 0x7B4, 0x00018E5C)
ENT_GET_INT(00019140, 0x240, 0x008D20E8, 0x228, 0x0001918C)
ENT_GET_INT(00019200, 0x240, 0x008D20E8, 0x22C, 0x0001924C)
ENT_GET_INT(00019410, 0x240, 0x008D20E8, 0x230, 0x0001945C)
ENT_GET_INT(000194D0, 0x240, 0x008D20E8, 0x240, 0x0001951C)
ENT_GET_INT(00019590, 0x240, 0x008D20E8, 0x194, 0x000195DC)
ENT_GET_INT(000198C0, 0x240, 0x008D20E8, 0x7E8, 0x0001990C)
ENT_GET_INT(00019980, 0x240, 0x008D2128, 0x7EC, 0x000199CC)
ENT_GET_INT(00019A40, 0x240, 0x008D2128, 0x1308, 0x00019A8C)
ENT_GET_INT(00019C30, 0x240, 0x008D20E8, 0x0F0, 0x00019C7C)
ENT_GET_INT(00019CF0, 0x240, 0x008D20E8, 0x0F4, 0x00019D3C)
ENT_GET_INT(00019EE0, 0x240, 0x008D20E8, 0x7D8, 0x00019F2C)
ENT_GET_INT(0001A150, 0x240, 0x008D2130, 0x131C, 0x0001A19C)
ENT_GET_INT(0001A210, 0x240, 0x008D20E8, 0x1328, 0x0001A25C)
ENT_GET_INT(0001A3B0, 0x240, 0x008D20E8, 0x0CC, 0x0001A3FC)
ENT_GET_INT(0001A5F0, 0x240, 0x008D20E8, 0x1378, 0x0001A63C)
ENT_GET_INT(0001A6B0, 0x240, 0x008D20E8, 0x137C, 0x0001A6FC)
ENT_GET_INT(0001AC30, 0x240, 0x008D20E8, 0x184, 0x0001AC7C)
ENT_GET_INT(0001AE00, 0x244, 0x008D20E8, 0x028, 0x0001AE49)
ENT_GET_INT(0001B3A0, 0x244, 0x008D20E8, 0x030, 0x0001B3E9)
ENT_GET_INT(0001B460, 0x244, 0x008D20E8, 0x034, 0x0001B4A9)
ENT_GET_INT(0001B520, 0x244, 0x008D20E8, 0x038, 0x0001B569)
ENT_SET_INT(00016FC0, true, 0, 0x008D20EC, 0x2A0, 0x0001700A)
ENT_SET_INT(000176B0, true, 0, 0x008D20E8, 0x370, 0x000176FA)
ENT_SET_INT(00017770, true, 0, 0x008D20F4, 0x350, 0x000177BA)
ENT_SET_INT(00017830, true, 0, 0x008D20E8, 0x358, 0x0001787A)
ENT_SET_INT(00017C30, true, 0, 0x008D20E8, 0x3B4, 0x00017C7A)
ENT_SET_INT(000180E0, true, 0, 0x008D20E8, 0x354, 0x0001812A)
ENT_SET_INT(000182B0, true, 0, 0x008D20E8, 0x290, 0x000182FA)
ENT_SET_INT(00018370, true, 0, 0x008D2100, 0x29C, 0x000183BA)
ENT_SET_INT(00018C30, false, 0x240, 0x008D20E8, 0x830, 0x00018C7C)
ENT_SET_INT(00018CF0, false, 0x240, 0x008D20E8, 0x7B0, 0x00018D3C)
ENT_SET_INT(00018DB0, false, 0x240, 0x008D20E8, 0x7B4, 0x00018DFC)
ENT_SET_INT(000190E0, false, 0x240, 0x008D20E8, 0x228, 0x0001912C)
ENT_SET_INT(000191A0, false, 0x240, 0x008D211C, 0x22C, 0x000191EC)
ENT_SET_INT(000193B0, false, 0x240, 0x008D211C, 0x230, 0x000193FC)
ENT_SET_INT(00019470, false, 0x240, 0x008D211C, 0x240, 0x000194BC)
ENT_SET_INT(00019530, false, 0x240, 0x008D211C, 0x194, 0x0001957C)
ENT_SET_INT(00019860, false, 0x240, 0x008D20E8, 0x7E8, 0x000198AC)
ENT_SET_INT(00019920, false, 0x240, 0x008D2124, 0x7EC, 0x0001996C)
ENT_SET_INT(000199E0, false, 0x240, 0x008D2124, 0x1308, 0x00019A2C)
ENT_SET_INT(00019BD0, false, 0x240, 0x008D20E8, 0x0F0, 0x00019C1C)
ENT_SET_INT(00019C90, false, 0x240, 0x008D20E8, 0x0F4, 0x00019CDC)
ENT_SET_INT(00019E80, false, 0x240, 0x008D20E8, 0x7D8, 0x00019ECC)
ENT_SET_INT(0001A010, false, 0x240, 0x008D211C, 0x1310, 0x0001A05C)
ENT_SET_INT(0001A0F0, false, 0x240, 0x008D212C, 0x131C, 0x0001A13C)
ENT_SET_INT(0001A1B0, false, 0x240, 0x008D20E8, 0x1328, 0x0001A1FC)
ENT_SET_INT(0001A270, false, 0x240, 0x008D213C, 0x12A0, 0x0001A2BC)
ENT_SET_INT(0001A350, false, 0x240, 0x008D20E8, 0x0CC, 0x0001A39C)
ENT_SET_INT(0001A590, false, 0x240, 0x008D20E8, 0x1378, 0x0001A5DC)
ENT_SET_INT(0001A650, false, 0x240, 0x008D20E8, 0x137C, 0x0001A69C)
ENT_SET_INT(0001ABD0, false, 0x240, 0x008D2138, 0x184, 0x0001AC1C)
ENT_SET_INT(0001ADA0, false, 0x244, 0x008D20E8, 0x028, 0x0001ADE9)
ENT_SET_INT(0001AF20, false, 0x244, 0x008D2144, 0x048, 0x0001AF69)
ENT_SET_INT(0001B000, false, 0x244, 0x008D2144, 0x050, 0x0001B049)
ENT_SET_INT(0001B260, false, 0x244, 0x008D2144, 0x03C, 0x0001B2A9)
ENT_SET_INT(0001B340, false, 0x244, 0x008D20E8, 0x030, 0x0001B389)
ENT_SET_INT(0001B400, false, 0x244, 0x008D20E8, 0x034, 0x0001B449)
ENT_SET_INT(0001B4C0, false, 0x244, 0x008D20E8, 0x038, 0x0001B509)
// floats
ENT_GET_FLOAT(000170E0, 0, 0x008D20E8, 0x2FC, 0x00017122)
ENT_GET_FLOAT(000171A0, 0, 0x008D20E8, 0x300, 0x000171E2)
ENT_GET_FLOAT(00017590, 0, 0x008D20E8, 0x384, 0x000175D2)
ENT_GET_FLOAT(00017650, 0, 0x008D20E8, 0x388, 0x00017692)
ENT_GET_FLOAT(00017BD0, 0, 0x008D20E8, 0x2F4, 0x00017C12)
ENT_GET_FLOAT(00017D50, 0, 0x008D20E8, 0x38C, 0x00017D92)
ENT_GET_FLOAT(00018490, 0x240, 0x008D20E8, 0x0D4, 0x000184DC)
ENT_GET_FLOAT(00018560, 0x240, 0x008D20E8, 0x0D8, 0x000185AC)
ENT_GET_FLOAT(00018A20, 0x240, 0x008D20E8, 0x828, 0x00018A6C)
ENT_GET_FLOAT(00018AF0, 0x240, 0x008D20E8, 0x82C, 0x00018B3C)
ENT_GET_FLOAT(00018BC0, 0x240, 0x008D20E8, 0x824, 0x00018C0C)
ENT_GET_FLOAT(00018FA0, 0x240, 0x008D20E8, 0x7B8, 0x00018FEC)
ENT_GET_FLOAT(00019070, 0x240, 0x008D20E8, 0x7BC, 0x000190BC)
ENT_GET_FLOAT(00019650, 0x240, 0x008D20E8, 0x7A4, 0x0001969C)
ENT_GET_FLOAT(00019720, 0x240, 0x008D20E8, 0x154, 0x0001976C)
ENT_GET_FLOAT(000197F0, 0x240, 0x008D20E8, 0x7E4, 0x0001983C)
ENT_GET_FLOAT(00019FA0, 0x240, 0x008D20E8, 0x130C, 0x00019FEC)
ENT_GET_FLOAT(0001AEC0, 0x244, 0x008D20E8, 0x02C, 0x0001AF09)
ENT_GET_FLOAT(0001B140, 0x244, 0x008D20E8, 0x018, 0x0001B189)
ENT_GET_FLOAT(0001B200, 0x244, 0x008D20E8, 0x024, 0x0001B249)
ENT_SET_FLOAT(00017080, true, 0, 0x008D20E8, 0x2FC, 0x000170CA)
ENT_SET_FLOAT(00017140, true, 0, 0x008D20E8, 0x300, 0x0001718A)
ENT_SET_FLOAT(00017530, true, 0, 0x008D20E8, 0x384, 0x0001757A)
ENT_SET_FLOAT(000175F0, true, 0, 0x008D20E8, 0x388, 0x0001763A)
ENT_SET_FLOAT(00017B70, true, 0, 0x008D20E8, 0x2F4, 0x00017BBA)
ENT_SET_FLOAT(00017CF0, true, 0, 0x008D20E8, 0x38C, 0x00017D3A)
ENT_SET_FLOAT(00018430, false, 0x240, 0x008D20E8, 0x0D4, 0x0001847C)
ENT_SET_FLOAT(00018500, false, 0x240, 0x008D20E8, 0x0D8, 0x0001854C)
ENT_SET_FLOAT(000189C0, false, 0x240, 0x008D2120, 0x828, 0x00018A0C)
ENT_SET_FLOAT(00018A90, false, 0x240, 0x008D20E8, 0x82C, 0x00018ADC)
ENT_SET_FLOAT(00018B60, false, 0x240, 0x008D2120, 0x824, 0x00018BAC)
ENT_SET_FLOAT(00018F40, false, 0x240, 0x008D20E8, 0x7B8, 0x00018F8C)
ENT_SET_FLOAT(00019010, false, 0x240, 0x008D20E8, 0x7BC, 0x0001905C)
ENT_SET_FLOAT(000195F0, false, 0x240, 0x008D20E8, 0x7A4, 0x0001963C)
ENT_SET_FLOAT(000196C0, false, 0x240, 0x008D211C, 0x154, 0x0001970C)
ENT_SET_FLOAT(00019790, false, 0x240, 0x008D20E8, 0x7E4, 0x000197DC)
ENT_SET_FLOAT(00019F40, false, 0x240, 0x008D2120, 0x130C, 0x00019F8C)
ENT_SET_FLOAT(0001AE60, false, 0x244, 0x008D20E8, 0x02C, 0x0001AEA9)
ENT_SET_FLOAT(0001B0E0, false, 0x244, 0x008D2150, 0x018, 0x0001B129)
ENT_SET_FLOAT(0001B1A0, false, 0x244, 0x008D2154, 0x024, 0x0001B1E9)
// bytes and 16-bit words
ENT_GET_NARROW(00018ED0, 2, 0x240, 0x008D20E8, 0x7DC, 0x00018F1C)
ENT_GET_NARROW(0001A470, 1, 0x240, 0x008D20E8, 0x1374, 0x0001A4BC)
ENT_GET_NARROW(0001A530, 1, 0x240, 0x008D20E8, 0x7DE, 0x0001A57C)
ENT_SET_NARROW(00018E70, 2, 0x240, 0x008D20E8, 0x7DC, 0x00018EBC)
ENT_SET_NARROW(0001A410, 1, 0x240, 0x008D20E8, 0x1374, 0x0001A45C)
ENT_SET_NARROW(0001A4D0, 1, 0x240, 0x008D20E8, 0x7DE, 0x0001A51C)
// vectors
ENT_GET_VEC(00016DE0, 0, 0x008D20E8, 0x140, 0x00016E42)
ENT_GET_VEC(00017960, 0, 0x008D20E8, 0x150, 0x000179C2)
ENT_GET_VEC(00017AA0, 0, 0x008D20E8, 0x390, 0x00017B02)
ENT_GET_VEC(00018640, 0x240, 0x008D20E8, 0x108, 0x000186B0)
ENT_GET_VEC(00018790, 0x240, 0x008D20E8, 0x114, 0x00018800)
ENT_GET_VEC(000188E0, 0x240, 0x008D20E8, 0x120, 0x00018950)
ENT_GET_VEC(000192D0, 0x240, 0x008D20E8, 0x234, 0x00019340)
ENT_SET_VEC(00016D70, true, 0, 0x008D20F0, 0x140, 0x00016DBA)
ENT_SET_VEC(000178F0, true, 0, 0x008D20F8, 0x150, 0x0001793A)
ENT_SET_VEC(00017A30, true, 0, 0x008D20E8, 0x390, 0x00017A7A)
ENT_SET_VEC(000185D0, false, 0x240, 0x008D211C, 0x108, 0x0001861C)
ENT_SET_VEC(00018720, false, 0x240, 0x008D211C, 0x114, 0x0001876C)
ENT_SET_VEC(00018870, false, 0x240, 0x008D211C, 0x120, 0x000188BC)
ENT_SET_VEC(00019260, false, 0x240, 0x008D211C, 0x234, 0x000192AC)
// script strings
ENT_GET_STRING(00016CD0, 0, 0x008D20E8, 0x25C, 0x00016D12, 0x00016D1F, 0x00016D32, 0x00016D3B, 0x00016D52, 0x00016D64)
ENT_GET_STRING(00016F20, 0, 0x008D20FC, 0x258, 0x00016F62, 0x00016F6F, 0x00016F82, 0x00016F8B, 0x00016FA2, 0x00016FB4)
ENT_GET_STRING(00017270, 0, 0x008D20E8, 0x26C, 0x000172B2, 0x000172BF, 0x000172D2, 0x000172DB, 0x000172F2, 0x00017304)
ENT_GET_STRING(00017380, 0, 0x008D20E8, 0x264, 0x000173C2, 0x000173CF, 0x000173E2, 0x000173EB, 0x00017402, 0x00017414)
ENT_GET_STRING(00017490, 0, 0x008D20E8, 0x2F8, 0x000174D2, 0x000174DF, 0x000174F2, 0x000174FB, 0x00017512, 0x00017524)
ENT_GET_STRING(00017E20, 0, 0x008D20E8, 0x3B8, 0x00017E62, 0x00017E6F, 0x00017E82, 0x00017E8B, 0x00017EA2, 0x00017EB4)
ENT_GET_STRING(00017F30, 0, 0x008D20E8, 0x274, 0x00017F72, 0x00017F7F, 0x00017F92, 0x00017F9B, 0x00017FB2, 0x00017FC4)
ENT_GET_STRING(00018040, 0, 0x008D20E8, 0x27C, 0x00018082, 0x0001808F, 0x000180A2, 0x000180AB, 0x000180C2, 0x000180D4)
ENT_GET_STRING(00018210, 0, 0x008D20E8, 0x284, 0x00018252, 0x0001825F, 0x00018272, 0x0001827B, 0x00018292, 0x000182A4)
ENT_GET_STRING(00019B20, 0x240, 0x008D20E8, 0x0EC, 0x00019B6C, 0x00019B79, 0x00019B8C, 0x00019B95, 0x00019BAC, 0x00019BBE)
ENT_GET_STRING(00019DD0, 0x240, 0x008D20E8, 0x0F8, 0x00019E1C, 0x00019E29, 0x00019E3C, 0x00019E45, 0x00019E5C, 0x00019E6E)
ENT_GET_STRING(0001A790, 0x240, 0x008D20E8, 0x1384, 0x0001A7DC, 0x0001A7E9, 0x0001A7FC, 0x0001A805, 0x0001A81C, 0x0001A82E)
ENT_GET_STRING(0001A8C0, 0x240, 0x008D20E8, 0x1388, 0x0001A90C, 0x0001A919, 0x0001A92C, 0x0001A935, 0x0001A94C, 0x0001A95E)
ENT_GET_STRING(0001A9F0, 0x240, 0x008D20E8, 0x138C, 0x0001AA3C, 0x0001AA49, 0x0001AA5C, 0x0001AA65, 0x0001AA7C, 0x0001AA8E)
ENT_GET_STRING(0001AB20, 0x240, 0x008D2134, 0x2C0, 0x0001AB6C, 0x0001AB79, 0x0001AB8C, 0x0001AB95, 0x0001ABAC, 0x0001ABBE)
ENT_GET_STRING(0001AD00, 0x244, 0x008D214C, 0x004, 0x0001AD4C, 0x0001AD56, 0x0001AD69, 0x0001AD72, 0x0001AD86, 0x0001AD98)
ENT_SET_STRING(00016C60, true, 0, 0x008D20EC, 0x25C, 0x00016CAA, 0x00016CC6)
ENT_SET_STRING(00016EB0, true, 0, 0x008D20EC, 0x258, 0x00016EFA, 0x00016F16)
ENT_SET_STRING(00017200, true, 0, 0x008D2108, 0x26C, 0x0001724A, 0x00017266)
ENT_SET_STRING(00017310, true, 0, 0x008D210C, 0x264, 0x0001735A, 0x00017376)
ENT_SET_STRING(00017420, true, 0, 0x008D20E8, 0x2F8, 0x0001746A, 0x00017486)
ENT_SET_STRING(00017DB0, true, 0, 0x008D20E8, 0x3B8, 0x00017DFA, 0x00017E16)
ENT_SET_STRING(00017EC0, true, 0, 0x008D2110, 0x274, 0x00017F0A, 0x00017F26)
ENT_SET_STRING(00017FD0, true, 0, 0x008D2114, 0x27C, 0x0001801A, 0x00018036)
ENT_SET_STRING(000181A0, true, 0, 0x008D2118, 0x284, 0x000181EA, 0x00018206)
ENT_SET_STRING(00019AA0, false, 0x240, 0x008D20E8, 0x0EC, 0x00019AEC, 0x00019B08)
ENT_SET_STRING(00019D50, false, 0x240, 0x008D20E8, 0x0F8, 0x00019D9C, 0x00019DB8)
ENT_SET_STRING(0001A710, false, 0x240, 0x008D211C, 0x1384, 0x0001A75C, 0x0001A778)
ENT_SET_STRING(0001A840, false, 0x240, 0x008D211C, 0x1388, 0x0001A88C, 0x0001A8A8)
ENT_SET_STRING(0001A970, false, 0x240, 0x008D211C, 0x138C, 0x0001A9BC, 0x0001A9D8)
ENT_SET_STRING(0001AAA0, false, 0x240, 0x008D211C, 0x2C0, 0x0001AAEC, 0x0001AB08)
ENT_SET_STRING(0001AC90, false, 0x244, 0x008D2148, 0x004, 0x0001ACD9, 0x0001ACF2)
// words of a part, through an out pointer
ENT_GET_WORD(0001A070, 0x240, 0x008D20E8, 0x1310, 0x0001A0C4)
ENT_GET_WORD(0001A2D0, 0x240, 0x008D2140, 0x12A0, 0x0001A324)
ENT_GET_WORD(0001AF80, 0x244, 0x008D2158, 0x48, 0x0001AFD1)
ENT_GET_WORD(0001B060, 0x244, 0x008D20E8, 0x050, 0x0001B0B1)
ENT_GET_WORD(0001B2C0, 0x244, 0x008D2160, 0x3C, 0x0001B311)

// the vehicle path nodes' strings: (out, node index) on the stack
DECOMP_FUNC(00016A30) {
    decomp::VehPathNode_GetString(ctx, 0x04, 0x00016A54, 0x00016A65);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00016C20) {
    decomp::VehPathNode_GetString(ctx, 0x10, 0x00016C44, 0x00016C55);
    decomp::ReturnCdecl(ctx);
}

// the copies: start, name hash (and the undefined value, or the string field's setter)
DECOMP_FUNC(00129210) { ScrField_InitInt(ctx, 0x00129210, 0xE2C9CCDD, kUndefinedInt); }

DECOMP_FUNC(00129250) { ScrField_IsIntSet(ctx, 0x00129250, 0xE2C9CCDD, kUndefinedInt); }

DECOMP_FUNC(001292B0) { ScrField_InitInt(ctx, 0x001292B0, 0x7F3C9F90, kUndefinedInt); }

DECOMP_FUNC(00129350) { ScrField_InitByte(ctx, 0x00129350, 0x19738AF8); }

DECOMP_FUNC(00129830) { ScrField_IsIntSet(ctx, 0x00129830, 0x9A652FCD, kUndefinedInt); }

DECOMP_FUNC(00129BC0) { ScrField_InitFloat(ctx, 0x00129BC0, 0x8166D37C); }

DECOMP_FUNC(00129C10) { ScrField_IsFloatSet(ctx, 0x00129C10, 0x8166D37C); }

DECOMP_FUNC(00129CF0) { ScrField_IsFloatSet(ctx, 0x00129CF0, 0x2297B461); }

DECOMP_FUNC(00129ED0) { ScrField_InitFloat(ctx, 0x00129ED0, 0xA22FA6BA); }

DECOMP_FUNC(00129F20) { ScrField_IsFloatSet(ctx, 0x00129F20, 0xA22FA6BA); }

DECOMP_FUNC(0012A9E0) { ScrField_InitFloat(ctx, 0x0012A9E0, 0x35EE66AF); }

DECOMP_FUNC(0012AA30) { ScrField_IsFloatSet(ctx, 0x0012AA30, 0x35EE66AF); }

DECOMP_FUNC(0012AD00) { ScrField_InitZero(ctx, 0x0012AD00, 0x6BD99ABB); }

DECOMP_FUNC(0012B400) { ScrField_InitFloat(ctx, 0x0012B400, 0xDF09FD77); }

DECOMP_FUNC(0012B450) { ScrField_IsFloatSet(ctx, 0x0012B450, 0xDF09FD77); }

DECOMP_FUNC(0012B580) { ScrField_InitFloat(ctx, 0x0012B580, 0x3873520A); }

DECOMP_FUNC(0012B660) { ScrField_InitString(ctx, 0x0012B660, 0x1A7E7545, 0x00458DA0); }

DECOMP_FUNC(0012B690) { ScrField_IsStringSet(ctx, 0x0012B690, 0x1A7E7545); }

DECOMP_FUNC(0012B870) { ScrField_IsIntSet(ctx, 0x0012B870, 0x8473DD9D, kUndefinedInt); }

DECOMP_FUNC(0012B970) { ScrField_InitZero(ctx, 0x0012B970, 0x384AD510); }

DECOMP_FUNC(0012BAF0) { ScrField_InitString(ctx, 0x0012BAF0, 0x05D2529A, 0x00458DA0); }

DECOMP_FUNC(0012BB80) { ScrField_InitFloat(ctx, 0x0012BB80, 0x07355C08); }

DECOMP_FUNC(0012BBD0) { ScrField_IsFloatSet(ctx, 0x0012BBD0, 0x07355C08); }

DECOMP_FUNC(0012BE10) { ScrField_InitInt(ctx, 0x0012BE10, 0x380A75C4, kUndefinedInt); }

DECOMP_FUNC(0012C010) { ScrField_InitFloat(ctx, 0x0012C010, 0xB873524F); }

DECOMP_FUNC(0012C190) { ScrField_InitFloat(ctx, 0x0012C190, 0xBE149B8C); }

DECOMP_FUNC(0012C1E0) { ScrField_IsFloatSet(ctx, 0x0012C1E0, 0xBE149B8C); }

DECOMP_FUNC(0012C980) { ScrField_InitFloat(ctx, 0x0012C980, 0x766FE577); }

DECOMP_FUNC(0012EC30) { ScrField_InitZero(ctx, 0x0012EC30, 0x095A5675); }

// the masks in eax; the progress in xmm0
DECOMP_FUNC(00024A30) {
    decomp::LoadBits_Progress(ctx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from stream_misc.cpp ----
// The streaming system's smaller pieces: loaders of a zone's sprite groups, skeletons, animations, meshes, textures
// and fonts (each made in its zone), anim trees, decal groups, tree nodes and path data relocated, model parts
// resolved, a zone's records relocated and turned back into offsets, a stream memory context's free blocks, a fixed
// string's base name, a sound bank slot's copy, and zone ids given by name.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.

// SoundBankSlot_Copy: a 0x84-byte slot copied (eax the destination, ecx the source), word by word
DECOMP_FUNC(0001F740) {
    for (uint32_t i = 0; i < 0x80; i += 4) {
        ctx.edx = decomp::at<uint32_t>(ctx.ecx, i);
        decomp::at<uint32_t>(ctx.eax, i) = ctx.edx;
    }
    ctx.ecx = decomp::at<uint32_t>(ctx.ecx, 0x80);
    decomp::at<uint32_t>(ctx.eax, 0x80) = ctx.ecx;
    decomp::ReturnCdecl(ctx);
}

// st(i) of the x87 stack
inline double& ST_a1_r31(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a1_r31(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a1_r31(c, 0));
    x87_pop(c);
}

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a1_r31(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a1_r31(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
