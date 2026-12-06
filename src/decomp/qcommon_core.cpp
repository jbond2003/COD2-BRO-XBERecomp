// The common engine's memory: the zone heaps (aligned allocations, frees, the current heap, its fallbacks and the level
// heaps), and the handle pools (fixed arrays of items handed out by handle).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include "decomp/decomp.h"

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
constexpr uint32_t kHeapsReady = 0x00901AD8;
constexpr uint32_t kBreakOnFail = 0x00901AEC;   // a byte: an int3 when an allocation fails or a free is bad

constexpr uint32_t kHeapInitDefaultHeaps = 0x00042740;
constexpr uint32_t kHeapMalloc = 0x00043500;
constexpr uint32_t kHeapMallocAligned = 0x00043B70;
constexpr uint32_t kHeapFreeBlock = 0x00043260;

uint32_t& CurrentHeap() { return title_global<uint32_t>(kCurrentHeap); }

// the default heap when it is set up, else 0 (the game's neg, sbb, and)
uint32_t DefaultHeap() { return title_global<uint32_t>(kDefaultInUse) != 0 ? kHeaps : 0; }

// a block's size from the word before it (its low two bits are flags)
uint32_t BlockSize(uint32_t block) { return at<uint32_t>(block, uint32_t(-4)) & ~3u; }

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

// Heap_Free: a block given back to the current heap (Heap_FreeBlock 0x00043260) and taken off its bytes in use; on
// the default heap an int3 (when 0x00901aec is set) for a block inside one of the fixed regions (0x008ff5b0, count
// 0x008ff630). Returns eax as the game leaves it. The game jumps to Heap_FreeBlock with its own argument slot (which
// Heap_FreeBlock changes): tail_esp is that esp when the game called Heap_Free itself, else 0 for a call here
uint32_t Heap_Free(uint32_t block, uint32_t tail_esp = 0) {
    uint32_t eax = DefaultHeap();
    if (CurrentHeap() == eax) {
        eax = title_global<uint32_t>(0x008FF630);
        for (int32_t i = 0; i < int32_t(title_global<uint32_t>(0x008FF630)); i++) {
            const uint32_t base = title_global<uint32_t>(0x008FF5B0 + uint32_t(i) * 8);
            if (block >= base && block < base + title_global<uint32_t>(0x008FF5B4 + uint32_t(i) * 8) &&
                title_global<uint8_t>(kBreakOnFail) != 0)
                x86_trap(*t_ctx, 0x000426D1, "int3");
            eax = title_global<uint32_t>(0x008FF630);
        }
    }
    if (block == 0) return eax;
    at<uint32_t>(CurrentHeap(), 0x488) -= BlockSize(block);
    if (tail_esp != 0) {
        kernel::W32(tail_esp + 4, block);
        return TailJump(kHeapFreeBlock, tail_esp);
    }
    return Call(kHeapFreeBlock, {block});
}

// Heap_FreeIn: a block given back to heap (made current for the free)
void Heap_FreeIn(uint32_t heap, uint32_t block) {
    const uint32_t old = CurrentHeap();
    CurrentHeap() = heap;
    Heap_Free(block);
    CurrentHeap() = old;
}

// Heap_FreeFromOwner: the block freed into heap or the first heap after it (+0x490, up to the default heap) whose
// region holds it; al 1 when one did, else 0. Returns eax as the game leaves it (entry is the caller's eax)
uint32_t Heap_FreeFromOwner(uint32_t heap, uint32_t block, uint32_t entry) {
    uint32_t eax = entry;
    for (;;) {
        if (block >= at<uint32_t>(heap, 0x474) && block < at<uint32_t>(heap, 0x478)) {
            const uint32_t old = CurrentHeap();
            CurrentHeap() = heap;
            eax = Heap_Free(block);
            CurrentHeap() = old;
            return (eax & ~0xFFu) | 1;
        }
        heap = at<uint32_t>(heap, 0x490);
        if (heap == 0) break;
        eax = DefaultHeap();
        if (heap == eax) break;
    }
    return eax & ~0xFFu;
}

// Z_Free: a block freed into the level heap that holds it (0x008ff4a8), else the heap whose region holds it (made
// current for the free), else the current heap when its region holds it; nothing for a null block
void Z_Free(uint32_t block) {
    if (block == 0) return;
    for (int32_t i = 0; i < int32_t(title_global<uint32_t>(kLevelHeapCount)); i++) {
        if (Heap_FreeFromOwner(title_global<uint32_t>(kLevelHeaps + uint32_t(i) * 4), block, 0) & 0xFF) return;
    }
    for (uint32_t i = 0; i < 8; i++) {
        const uint32_t heap = kHeaps + i * kHeapSize;
        if (at<uint32_t>(heap, 0x484) != 0 && block >= at<uint32_t>(heap, 0x474) && block < at<uint32_t>(heap, 0x478)) {
            Heap_FreeIn(heap, block);
            return;
        }
    }
    const uint32_t heap = CurrentHeap();
    if (block >= at<uint32_t>(heap, 0x474) && block < at<uint32_t>(heap, 0x478)) Heap_Free(block);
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

// HandlePool_First: the handle of the first item in use
uint32_t HandlePool_First(uint32_t pool) { return at<uint32_t>(at<uint32_t>(pool, 0x10), 8); }

// HandlePool_Next: the handle of the item in use after handle's, -1 when handle is not a live one
uint32_t HandlePool_Next(uint32_t pool, int32_t handle) {
    const uint32_t item = PoolItem(pool, handle);
    if (item == 0) return 0xFFFFFFFFu;
    return at<uint32_t>(at<uint32_t>(item, 0), 8);
}

// HandlePool_Resolve: a live handle's index in the items, -1 when it is not live
uint32_t HandlePool_Resolve(uint32_t pool, int32_t handle) {
    if (PoolItem(pool, handle) == 0) return 0xFFFFFFFFu;
    return uint32_t(handle) & at<uint32_t>(pool, 0x24);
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

}  // namespace decomp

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

// the block on the stack
DECOMP_FUNC(000428D0) {
    decomp::Z_Free(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// Z_MallocDebug: Z_Malloc (0x00042cb0); the size on the stack
DECOMP_FUNC(00042C20) {
    ctx.eax = decomp::Call(0x00042CB0, {decomp::Arg(ctx, 0)});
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
DECOMP_FUNC(000CB5E0) {
    ctx.eax = decomp::HandlePool_First(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the pool and the handle on the stack
DECOMP_FUNC(000CB600) {
    ctx.eax = decomp::HandlePool_Next(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
}

// the pool and the handle on the stack
DECOMP_FUNC(000CB440) {
    ctx.eax = decomp::HandlePool_Resolve(decomp::Arg(ctx, 0), int32_t(decomp::Arg(ctx, 1)));
    decomp::ReturnCdecl(ctx);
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
