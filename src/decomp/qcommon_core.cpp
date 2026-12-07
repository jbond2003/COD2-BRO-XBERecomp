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

// the open files: handle pool 0x009207e8 over 36-byte records at 0x00920820 (+0 size, +4 device bit, +8 the aliased
// handle when +0x20 is 1); the requests: handle pool 0x00920798 over 0x44-byte records at 0x00920810 (+0x2c state)
constexpr uint32_t kFilePool = 0x009207E8;
constexpr uint32_t kFileRecords = 0x00920820;
constexpr uint32_t kRequestPool = 0x00920798;
constexpr uint32_t kRequestRecords = 0x00920810;
constexpr uint32_t kHandlePoolResolve = 0x000CB440;
constexpr uint32_t kStateToStatusTable = 0x000C94BC;  // the game's jump table of File_RequestStateToStatus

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

// an open file's handle as its record says to use it: its alias (+8) when its +0x20 is 1, else the handle itself; -1
// when it is not open. ecx the records when it is
uint32_t FileAlias(int32_t handle) {
    X86Context& c = *t_ctx;
    const uint32_t index = CallScratch(kHandlePoolResolve, {}, {kFilePool, uint32_t(handle)});
    if (index == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    c.ecx = title_global<uint32_t>(kFileRecords);
    const uint32_t record = c.ecx + index * 9 * 4;
    if (record == 0) return 0xFFFFFFFFu;
    return at<uint32_t>(record, 0x20) == 1 ? at<uint32_t>(record, 8) : uint32_t(handle);
}

// File_GetRecord: an open file's record, through its alias when its +0x20 is 1 (the alias's own record), 0 when the
// handle (or the alias) is not open. ecx and edx as the game leaves them
uint32_t File_GetRecord(int32_t handle) {
    X86Context& c = *t_ctx;
    const uint32_t found = CallScratch(kHandlePoolResolve, {}, {kFilePool, FileAlias(handle)});
    if (found == 0xFFFFFFFFu) return 0;
    c.edx = found * 9;
    return title_global<uint32_t>(kFileRecords) + c.edx * 4;
}

// File_GetDriverData: an open file's driver data (0x00920824 + 0x00920828 * its index, through its alias like
// File_GetRecord), 0 when it is not open. ecx the index found, edx as the game leaves it
uint32_t File_GetDriverData(int32_t handle) {
    X86Context& c = *t_ctx;
    c.ecx = CallScratch(kHandlePoolResolve, {}, {kFilePool, FileAlias(handle)});
    if (c.ecx == 0xFFFFFFFFu) return 0;
    return title_global<uint32_t>(0x00920828) * c.ecx + title_global<uint32_t>(0x00920824);
}

// File_GetDeviceBit: an open file's device bit (its record's +4), -1 when it is not open
uint32_t File_GetDeviceBit(int32_t handle) {
    const uint32_t record = File_GetRecord(handle);
    return record != 0 ? at<uint32_t>(record, 4) : 0xFFFFFFFFu;
}

// File_RequestStateToStatus: a request's state 0..7 as a status, through the game's jump table ({4, 4, 0, 1, 1, 2, 3,
// 3}); -1 for any other state
uint32_t File_RequestStateToStatus(uint32_t state) {
    if (state > 7) return 0xFFFFFFFFu;
    switch (title_global<uint32_t>(kStateToStatusTable + state * 4)) {
    case 0x000C949C: return 4;
    case 0x000C94A2: return 0;
    case 0x000C94A5: return 1;
    case 0x000C94AB: return 3;
    case 0x000C94B1: return 2;
    default: std::abort();  // not a target of the game's table
    }
}

// File_GetSize: an open file's size (its record's +0, no alias followed), -1 when it is not open. ecx and edx as the
// game leaves them
uint32_t File_GetSize(int32_t handle) {
    X86Context& c = *t_ctx;
    const uint32_t index = CallScratch(kHandlePoolResolve, {}, {kFilePool, uint32_t(handle)});
    if (index == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    c.edx = title_global<uint32_t>(kFileRecords);
    c.ecx = index * 9;
    const uint32_t record = c.edx + c.ecx * 4;
    return record != 0 ? at<uint32_t>(record, 0) : 0xFFFFFFFFu;
}

// File_GetRequestStatus: a request's status from its state (+0x2c), -1 when the handle is not live. edx as the game
// leaves it
uint32_t File_GetRequestStatus(int32_t handle) {
    X86Context& c = *t_ctx;
    const uint32_t index = CallScratch(kHandlePoolResolve, {}, {kRequestPool, uint32_t(handle)});
    if (index == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    c.edx = title_global<uint32_t>(kRequestRecords);
    const uint32_t record = index * 0x44 + c.edx;
    if (record == 0) return 0xFFFFFFFFu;
    return File_RequestStateToStatus(at<uint32_t>(record, 0x2C));
}

// File_FindDeviceForBit: the first of the devices (count 0x008bfe7c, their addresses at 0x008bfe80) whose mask (the
// word at their +8's address) has bit set, -1 when none has. edx the bit's mask and ecx the devices when there are any
uint32_t File_FindDeviceForBit(X86Context& c, uint32_t bit) {
    const int32_t count = title_global<int32_t>(0x008BFE7C);
    if (count <= 0) return 0xFFFFFFFFu;
    c.edx = 1u << (bit & 31);
    c.ecx = title_global<uint32_t>(0x008BFE80);
    for (int32_t i = 0; i < count; i++) {
        if (at<uint32_t>(at<uint32_t>(at<uint32_t>(c.ecx, uint32_t(i) * 4), 8), 0) & c.edx) return uint32_t(i);
    }
    return 0xFFFFFFFFu;
}

// File_GetDeviceInfoForBit: out = the device info words (its +0x14: +8, +0, +4) of the device for bit, returning out;
// 0 when there is none. ecx and edx as the game leaves them
uint32_t File_GetDeviceInfoForBit(X86Context& c, uint32_t bit, uint32_t out) {
    c.ecx = bit;
    const uint32_t index = File_FindDeviceForBit(c, bit);
    if (index == 0xFFFFFFFFu) return 0;
    c.ecx = at<uint32_t>(title_global<uint32_t>(0x008BFE80), index * 4);
    if (c.ecx == 0) return 0;
    const uint32_t info = at<uint32_t>(c.ecx, 0x14);
    c.edx = at<uint32_t>(info, 8);
    at<uint32_t>(out, 0) = c.edx;
    c.edx = at<uint32_t>(info, 0);
    at<uint32_t>(out, 4) = c.edx;
    c.ecx = info;
    c.edx = at<uint32_t>(info, 4);
    at<uint32_t>(out, 8) = c.edx;
    return out;
}

// Str_AppendBounded: src (nothing for none) appended to buf at the length *len, one character at a time while the
// length is below max (signed), the length kept up to date; buf ends in a 0 there. eax the end, ecx and edx as the
// game's loop leaves them
void Str_AppendBounded(X86Context& c, uint32_t buf, uint32_t len, int32_t max, uint32_t src) {
    c.ecx = src;
    if (src == 0) return;
    c.edx = (c.edx & ~0xFFu) | at<uint8_t>(src, 0);
    uint32_t end = at<uint32_t>(len, 0) + buf;
    if ((c.edx & 0xFF) != 0) {
        for (;;) {
            c.edx = at<uint32_t>(len, 0);
            if (!(int32_t(c.edx) < max)) break;
            c.edx++;
            at<uint32_t>(len, 0) = c.edx;
            c.edx = (c.edx & ~0xFFu) | at<uint8_t>(c.ecx, 0);
            at<uint8_t>(end, 0) = uint8_t(c.edx);
            c.edx = (c.edx & ~0xFFu) | at<uint8_t>(c.ecx, 1);
            end++;
            c.ecx++;
            if ((c.edx & 0xFF) == 0) break;
        }
    }
    at<uint8_t>(end, 0) = 0;
    c.eax = end;
}

// AnglesToForward: the forward vector of angles (pitch, yaw), each angle times the degrees-to-radians constant
// (0x0083edd8) through the sine and cosine (0x000110f0: the angle on the stack, its results written through eax and
// ecx; frame pointer, so at the game's esp, its results in the game's frame locals): out = (cos pitch * cos yaw,
// cos pitch * sin yaw, 0 - sin pitch) in the game's order. eax, ecx, edx as the second call leaves them, xmm0 and
// xmm1 as the game leaves them
void AnglesToForward(X86Context& c, uint32_t angles, uint32_t out, uint32_t esp0) {
    const uint32_t entry = c.esp;
    const uint32_t s0 = esp0 - 0x14;  // the argument slot; the results at s0 + 4 .. s0 + 0x10
    kernel::W32(s0, c.ecx);           // push ecx
    c.esp = esp0 - 0x10;
    const float yaw = at<float>(angles, 4) * g(0x0083EDD8);
    c.xmm[0].f[0] = yaw, c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    CallScratch(0x000110F0, {{&X86Context::ecx, s0 + 8}, {&X86Context::eax, s0 + 0x0C}}, {Bits(yaw)});
    const float pitch = at<float>(angles, 0) * g(0x0083EDD8);
    c.xmm[0].f[0] = pitch, c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    CallScratch(0x000110F0, {{&X86Context::ecx, s0 + 4}, {&X86Context::eax, s0 + 0x10}}, {Bits(pitch)});
    c.esp = entry;
    const float a = at<float>(s0, 4);
    const float x1 = a * at<float>(s0, 8);
    const float x0 = a * at<float>(s0, 0x0C);
    at<float>(out, 4) = x0;
    const float z = 0.0f - at<float>(s0, 0x10);
    at<float>(out, 0) = x1;
    at<float>(out, 8) = z;
    c.xmm[0].f[0] = z, c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    c.xmm[1].f[0] = x1, c.xmm[1].u[1] = c.xmm[1].u[2] = c.xmm[1].u[3] = 0;
}

// IntHashMap_Find / UintHashMap_Find: the iterator of a key in a hash map (map in esi: +0x08 the end node, +0x14
// the buckets' list positions, +0x20 the mask, +0x24 the bucket count), the bucket's sorted nodes (+0x08 key) walked
// to the first not below the key, the end when it is not the key; the iterator stored at out. Leaves ecx and edx as
// the game's code does (ecx the address of its stack slot holding the answer when the walk stopped on a node).
template <bool kSigned>
void HashMap_FindKey(X86Context& ctx, uint32_t map, uint32_t key_addr, uint32_t out) {
    const uint32_t mask = at<uint32_t>(map, 0x20);
    const uint32_t key = at<uint32_t>(key_addr, 0);
    uint32_t bucket = (key ^ 0xDEADBEEFu) & mask;
    if (!(at<uint32_t>(map, 0x24) > bucket)) bucket += 0xFFFFFFFFu - (mask >> 1);
    const uint32_t slot = at<uint32_t>(map, 0x14) + bucket * 4;
    const uint32_t last = at<uint32_t>(slot, 4);
    const uint32_t local = ctx.esp - 8;  // the game's [esp+0x08] after its pushes; [esp+0x0c] is local + 4
    at<uint32_t>(local, -4) = ctx.ebx;  // its pushes of ebx and edi
    at<uint32_t>(local, -8) = ctx.edi;
    auto below = [](uint32_t a, uint32_t b) { return kSigned ? int32_t(a) < int32_t(b) : a < b; };
    uint32_t node = at<uint32_t>(slot, 0);
    at<uint32_t>(local, 0) = node;
    ctx.edx = slot;
    if (node != last) {
        ctx.edx = last;
        for (;;) {
            if (!below(at<uint32_t>(node, 8), key)) {
                at<uint32_t>(local, 0) = node;
                if (below(key, at<uint32_t>(node, 8))) {
                    at<uint32_t>(local, 4) = at<uint32_t>(map, 8);
                    ctx.ecx = local + 4;
                } else {
                    ctx.ecx = local;
                }
                ctx.edx = at<uint32_t>(ctx.ecx, 0);
                at<uint32_t>(out, 0) = ctx.edx;
                return;
            }
            node = at<uint32_t>(node, 0);
            if (node == last) break;
        }
        at<uint32_t>(local, 0) = node;
    }
    ctx.ecx = at<uint32_t>(map, 8);
    at<uint32_t>(out, 0) = ctx.ecx;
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

// the SEH frame of the std library's helpers below (push ebp; push -1; push the scope table; push fs:[0]; sub 8;
// push ebx, esi, edi), written where the game writes it, its record unlinked again at the end; ecx the record's old
// link (fs:[0]) as the game leaves it, esp0 the return address
void SehFrame(X86Context& ctx, uint32_t esp0, uint32_t scope) {
    const uint32_t ebp = esp0 - 4;
    at<uint32_t>(ebp, 0) = ctx.ebp;
    at<uint32_t>(ebp, -4) = 0xFFFFFFFFu;
    at<uint32_t>(ebp, -8) = scope;
    at<uint32_t>(ebp, -0xC) = kernel::R32(ctx.fs_base);
    at<uint32_t>(ebp, -0x18) = ctx.ebx;
    at<uint32_t>(ebp, -0x1C) = ctx.esi;
    at<uint32_t>(ebp, -0x20) = ctx.edi;
    at<uint32_t>(ebp, -0x10) = ebp - 0x20;
    ctx.ecx = kernel::R32(ctx.fs_base);
}

// std_UninitializedFillN4_2: count words at dest set to *value (no stores through a null dest, which still moves
// on), the arguments' slots (dest +8, count +0xc from the frame) run on as the game runs them; returns dest's end
uint32_t std_UninitializedFillN4_2(X86Context& ctx, uint32_t value, uint32_t esp0) {
    SehFrame(ctx, esp0, 0x00372410);
    const uint32_t ebp = esp0 - 4;
    uint32_t count = at<uint32_t>(ebp, 0xC), dest = at<uint32_t>(ebp, 8);
    at<uint32_t>(ebp, -4) = 0;
    for (; count != 0; count--, dest += 4) {
        at<uint32_t>(ebp, -0x14) = dest;
        if (dest != 0) at<uint32_t>(dest, 0) = at<uint32_t>(value, 0);
        at<uint32_t>(ebp, 0xC) = count - 1;
        at<uint32_t>(ebp, 8) = dest + 4;
    }
    at<uint32_t>(ebp, -4) = 0xFFFFFFFFu;
    return dest;
}

// std_UninitializedCopy4_2: the words [first, last) copied to dest (no stores through a null dest, which still moves
// on), the arguments' slots (first +8, dest +0xc from the frame) run on as the game runs them; returns dest's end
uint32_t std_UninitializedCopy4_2(X86Context& ctx, uint32_t last, uint32_t esp0) {
    SehFrame(ctx, esp0, 0x00372560);
    const uint32_t ebp = esp0 - 4;
    uint32_t dest = at<uint32_t>(ebp, 0xC), first = at<uint32_t>(ebp, 8);
    at<uint32_t>(ebp, -4) = 0;
    for (; first != last; first += 4, dest += 4) {
        at<uint32_t>(ebp, -0x14) = dest;
        if (dest != 0) at<uint32_t>(dest, 0) = at<uint32_t>(first, 0);
        at<uint32_t>(ebp, 0xC) = dest + 4;
        at<uint32_t>(ebp, 8) = first + 4;
    }
    at<uint32_t>(ebp, -4) = 0xFFFFFFFFu;
    return dest;
}

// std_vector_Erase4_2: the words [first, last) of a vector (end +8) erased, the words after them moved down; *out
// set to first. ecx and edx where the move left them (edx the new end), as the game leaves them
void std_vector_Erase4_2(X86Context& ctx, uint32_t vec, uint32_t out, uint32_t first, uint32_t last, uint32_t esp0) {
    ctx.ecx = last;
    at<uint32_t>(esp0, -4) = ctx.edi;
    if (first != last) {
        at<uint32_t>(esp0, -8) = ctx.esi;
        const uint32_t end = at<uint32_t>(vec, 8);
        ctx.edx = first;
        if (last != end) {
            at<uint32_t>(esp0, -12) = ctx.ebp;
            for (; ctx.ecx != end; ctx.ecx += 4, ctx.edx += 4) at<uint32_t>(ctx.edx, 0) = at<uint32_t>(ctx.ecx, 0);
        }
        at<uint32_t>(vec, 8) = ctx.edx;
    }
    at<uint32_t>(out, 0) = first;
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

// PhysBody_RotateVector: a vector (16 bytes) turned by a body's rotation (its rows +0, +0x10, +0x20) into out,
// lane by lane row0 * x + row1 * y + row2 * z; copied unturned when the body's flag 0x10 (+0x144) is set. The rows go
// through the aligned frame; ecx, edx and xmm0 to xmm3 as the game leaves them
void PhysBody_RotateVector(X86Context& ctx, uint32_t esp0) {
    const uint32_t out = at<uint32_t>(esp0, 4), body = at<uint32_t>(esp0, 8), v = at<uint32_t>(esp0, 12);
    at<uint32_t>(esp0, -4) = ctx.ebp;
    const uint32_t frame = ((esp0 - 4) & ~15u) - 0x4C;  // esp after its sub
    at<uint32_t>(frame, -4) = ctx.esi;
    ctx.eax = body;
    if (at<uint8_t>(body, 0x144) & 0x10) {
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(v, i * 4);
        ctx.eax = ctx.edx = out;
        ctx.ecx = at<uint32_t>(v, 0x0C);
        return;
    }
    X86Xmm* x = ctx.xmm;
    const uint32_t loc = frame - 4;  // [esp] after its push of esi
    for (uint32_t i = 0; i < 4; i++) {
        at<uint32_t>(loc, 0x10 + i * 4) = at<uint32_t>(v, i * 4);
        at<uint32_t>(loc, 0x20 + i * 4) = at<uint32_t>(body, i * 4);
        at<uint32_t>(loc, 0x30 + i * 4) = at<uint32_t>(body, 0x10 + i * 4);
        at<uint32_t>(loc, 0x40 + i * 4) = at<uint32_t>(body, 0x20 + i * 4);
    }
    X86Xmm vec, row1;
    for (int i = 0; i < 4; i++) {
        vec.u[i] = at<uint32_t>(loc, 0x10 + uint32_t(i) * 4);
        row1.u[i] = at<uint32_t>(loc, 0x30 + uint32_t(i) * 4);
    }
    for (int i = 0; i < 4; i++) {
        x[1].f[i] = at<float>(loc, 0x20 + uint32_t(i) * 4) * vec.f[0];
        x[3].f[i] = row1.f[i] * vec.f[1];
        x[2].f[i] = vec.f[2];
        x[0].f[i] = at<float>(loc, 0x40 + uint32_t(i) * 4) * vec.f[2];
        x[1].f[i] = x[1].f[i] + x[3].f[i];
        x[1].f[i] = x[1].f[i] + x[0].f[i];
    }
    for (int i = 0; i < 4; i++) at<uint32_t>(out, uint32_t(i) * 4) = x[1].u[i];
    ctx.eax = out;
    ctx.ecx = at<uint32_t>(body, 0x28);
    ctx.edx = at<uint32_t>(body, 0x2C);
}

// std_map_string_LowerBound (and its twins for other node types): the first node of a std::map keyed by std::string
// whose key is not less than key (head's node when there is none). key is a string object (its characters inline at
// +4 below 16 bytes of capacity, else pointed to from +4; size +0x14, capacity +0x18), a node's key one at +0xc (its
// characters +0x10, size +0x20, capacity +0x24); nodes: left +0, right +8, the nil flag byte at nil. Keys compare as
// memcmp of the shorter length (repe cmpsb), then by length. ecx and edx as the game leaves them
uint32_t std_map_string_LowerBound(X86Context& ctx, uint32_t map, uint32_t key, uint32_t esp0, uint32_t nil) {
    const uint32_t head = at<uint32_t>(map, 4);
    uint32_t node = at<uint32_t>(head, 4);
    const uint8_t root_nil = at<uint8_t>(node, nil);
    ctx.edx = (ctx.edx & ~0xFFu) | root_nil;
    at<uint32_t>(esp0, -0x0C) = head;
    at<uint32_t>(esp0, -0x10) = ctx.ebp;
    if (root_nil != 0) return head;
    const uint32_t ksize = at<uint32_t>(key, 0x14), kcap = at<uint32_t>(key, 0x18);
    at<uint32_t>(esp0, -0x14) = ctx.ebx;
    at<uint32_t>(esp0, -0x18) = ctx.esi;
    at<uint32_t>(esp0, -0x1C) = ctx.edi;
    at<uint32_t>(esp0, -4) = kcap;
    at<uint32_t>(esp0, -8) = key + 4;
    for (;;) {
        ctx.ecx = key + 4;
        ctx.edx = 0x10;
        const uint32_t kchars = kcap >= 0x10 ? at<uint32_t>(key, 4) : key + 4;
        const uint32_t nsize = at<uint32_t>(node, 0x20);
        ctx.ecx = nsize;
        int32_t r = 0;
        if (nsize != 0) {
            ctx.ecx = nsize >= ksize ? ksize : nsize;
            const uint32_t nchars = at<uint32_t>(node, 0x24) >= 0x10 ? at<uint32_t>(node, 0x10) : node + 0x10;
            ctx.edx = 0;
            for (uint32_t i = 0; ctx.ecx != 0;) {
                const uint8_t a = at<uint8_t>(nchars, i), b = at<uint8_t>(kchars, i);
                ctx.ecx--, i++;
                if (a != b) {
                    r = a < b ? -1 : 1;
                    break;
                }
            }
            ctx.edx = uint32_t(r);
        }
        bool right;
        if (r != 0) {
            right = r < 0;
        } else if (nsize < ksize) {
            right = true;
        } else {
            ctx.edx = nsize != ksize ? 1 : 0;
            right = false;
        }
        if (right) {
            node = at<uint32_t>(node, 8);
        } else {
            at<uint32_t>(esp0, -0x0C) = node;
            node = at<uint32_t>(node, 0);
        }
        const uint8_t n = at<uint8_t>(node, nil);
        ctx.ecx = (ctx.ecx & ~0xFFu) | n;
        if (n != 0) return at<uint32_t>(esp0, -0x0C);
    }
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

// ---- the zone heaps' setup, the small heaps and the aligned allocator's hooks ----
namespace {

constexpr uint32_t kZMallocThunk = 0x00042C10;      // a jump to Z_Malloc
constexpr uint32_t kZFree = 0x000428D0;
constexpr uint32_t kSmallHeapInitPool = 0x00044620; // SmallHeap_InitPool(ecx pool; base, size, index, count)
constexpr uint32_t kAllocatorHooks = 0x009098D8;   // Mem_AlignedAlloc's and Mem_AlignedFree's six hooks

// Heap_Init: a heap's record cleared and given the region [start, end) (its break at start, the region's size as
// its free bytes +0x484) and the heap to try after it; nothing when the region is empty (eax, ecx and edx then as
// they were, else the next heap, 0 and the heap as the game leaves them)
void Heap_Init(X86Context& c, uint32_t heap, uint32_t start, uint32_t end, uint32_t next) {
    if (start == end) return;
    for (uint32_t i = 0; i < kHeapSize; i += 4) at<uint32_t>(heap, i) = 0;
    at<uint32_t>(heap, 0x480) = end;
    at<uint32_t>(heap, 0x478) = end;
    at<uint32_t>(heap, 0x488) = 0;
    at<uint32_t>(heap, 0x48C) = 0;
    at<uint32_t>(heap, 0x47C) = start;
    at<uint32_t>(heap, 0x474) = start;
    at<uint32_t>(heap, 0x484) = end - start;
    at<uint32_t>(heap, 0x490) = next;
    c.eax = next, c.ecx = 0, c.edx = heap;
}

// Heap_CreateFromZone: a heap (this) set up over size bytes taken from the zone heaps; this back
uint32_t Heap_CreateFromZone(X86Context& c, uint32_t heap, uint32_t size) {
    const uint32_t start = CallScratch(kZMallocThunk, {}, {size});
    c.ecx = start + size;
    Heap_Init(c, heap, start, start + size, 0);
    return heap;
}

// Heap_DetachRegion: a heap's region, break, top and free bytes forgotten; -4 when it still has bytes in use, else 1
uint32_t Heap_DetachRegion(X86Context& c, uint32_t heap) {
    for (uint32_t off = 0x474; off <= 0x484; off += 4) at<uint32_t>(heap, off) = 0;
    c.ecx = 0;
    return at<uint32_t>(heap, 0x488) != 0 ? 0xFFFFFFFCu : 1u;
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

// SmallHeap_Destroy: each pool's blocks and the pool itself freed
void SmallHeap_Destroy(X86Context& c, uint32_t heap) {
    for (uint32_t p = heap + 4; p != heap + at<uint32_t>(heap, 0) * 4 + 4; p += 4) {
        const uint32_t pool = at<uint32_t>(p, 0);
        if (pool == 0) continue;
        c.edx = at<uint32_t>(pool, 0x18);
        CallScratch(kZFree, {}, {c.edx});
        CallScratch(kZFree, {}, {pool});
    }
    c.eax = at<uint32_t>(heap, 0);
    c.ecx = heap + c.eax * 4 + 4;
}

// SmallHeap_Free: a block put back on the free list of the pool that holds it (its free count up), else freed to
// the zone heaps; nothing for 0
void SmallHeap_Free(X86Context& c, uint32_t heap, uint32_t block) {
    if (block == 0) return;
    const uint32_t end = heap + at<uint32_t>(heap, 0) * 4 + 4;
    for (uint32_t p = heap + 4; p != end; p += 4) {
        const uint32_t pool = at<uint32_t>(p, 0);
        if (block >= at<uint32_t>(pool, 0x18) && block <= at<uint32_t>(pool, 0x1C)) {
            at<uint32_t>(pool, 8)++;
            const uint32_t head = at<uint32_t>(pool, 0x24);
            at<uint32_t>(block, 4) = head;
            at<uint32_t>(pool, 0x24) = block + 4;
            c.eax = pool, c.ecx = block + 4, c.edx = head;
            return;
        }
    }
    c.ecx = end, c.edx = end;
    c.eax = end != heap + 4 ? at<uint32_t>(end, uint32_t(-4)) : 0;  // the last pool looked at, else the count
    c.eax = CallScratch(kZFree, {}, {block});
}

// Mem_SetAllocatorHooks: the aligned allocator's six hooks copied from a table
void Mem_SetAllocatorHooks(X86Context& c, uint32_t hooks) {
    for (uint32_t i = 0; i < 6; i++) title_global<uint32_t>(kAllocatorHooks + i * 4) = at<uint32_t>(hooks, i * 4);
    c.eax = hooks;
    c.ecx = at<uint32_t>(hooks, 0x10);
    c.edx = at<uint32_t>(hooks, 0x14);
}

}  // namespace

// Heap_GetMallInfo: the current heap's summary (dlmalloc's mallinfo) written as 10 words to out, the heap set up
// first when it has no top chunk (+0x2c; Heap_EnsureInit 0x42f00): the system bytes (+0x464), the free chunks (1 for
// the top, plus every chunk of the 127 bins from +0x34), the fast chunks of the 10 fast bins from +4 (linked at +8),
// +0x450, +0x460, +0x470, the fast chunks' bytes, the bytes in use (system bytes less the free ones: the top, the
// fast chunks and the binned ones, sizes +4 without the low two bits), the free bytes and the top's size. eax out,
// ecx 0, edx +0x470
void Heap_GetMallInfo(uint32_t out) {
    X86Context& c = *t_ctx;
    const uint32_t heap = Heap_GetCurrent();
    if (!at<uint32_t>(heap, 0x2C)) CallScratch(0x00042F00, {}, {heap});
    const uint32_t top = at<uint32_t>(at<uint32_t>(heap, 0x2C), 4) & ~3u;
    uint32_t free_bytes = top, chunks = 1, fast_chunks = 0, fast_bytes = 0;
    for (uint32_t b = 0; b < 10; b++)
        for (uint32_t p = at<uint32_t>(heap, 4 + b * 4); p; p = at<uint32_t>(p, 8)) {
            fast_chunks++;
            fast_bytes += at<uint32_t>(p, 4) & ~3u;
        }
    free_bytes += fast_bytes;
    for (uint32_t b = 0; b < 0x7F; b++) {
        const uint32_t bin = heap + 0x34 + b * 8;
        for (uint32_t p = at<uint32_t>(bin, 0xC); p != bin; p = at<uint32_t>(p, 0xC)) {
            chunks++;
            free_bytes += at<uint32_t>(p, 4) & ~3u;
        }
    }
    const uint32_t info[10] = {at<uint32_t>(heap, 0x464), chunks, fast_chunks, at<uint32_t>(heap, 0x450),
                               at<uint32_t>(heap, 0x460), at<uint32_t>(heap, 0x470), fast_bytes,
                               at<uint32_t>(heap, 0x464) - free_bytes, free_bytes, top};
    for (uint32_t i = 0; i < 10; i++) at<uint32_t>(out, i * 4) = info[i];
    c.eax = out, c.ecx = 0, c.edx = at<uint32_t>(heap, 0x470);
}
}  // namespace decomp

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

// UintHashMap_Find: the same with unsigned keys
DECOMP_FUNC(000289C0) {
    decomp::HashMap_FindKey<false>(ctx, ctx.esi, ctx.ecx, ctx.eax);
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

// last in edx, first and dest on the stack
DECOMP_FUNC(0001B880) {
    ctx.eax = decomp::std_UninitializedCopy4_2(ctx, ctx.edx, ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the vector in ebx, out in eax, first and last on the stack (removed by the function)
DECOMP_FUNC(00015790) {
    decomp::std_vector_Erase4_2(ctx, ctx.ebx, ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 12;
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
// std_map_string_LowerBound, std_map_string_LowerBound_2, std_tree_LowerBound29: the map in eax, the key in ecx
// (nodes with the nil flag at +0x65, +0x2d and +0x29)
DECOMP_FUNC(00020DB0) {
    ctx.eax = decomp::std_map_string_LowerBound(ctx, ctx.eax, ctx.ecx, ctx.esp, 0x65);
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

namespace decomp {

// ---- a colour scaled, clamped and packed ----
namespace {

constexpr uint32_t kFtol = 0x001F0BF4;  // the C library's _ftol (st0 to eax, popped)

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

// apsColor_PackScaled: a colour (r, g, b and an alpha of 1, the colour's own alpha unused) times a scale vector
// (16-byte aligned) times 255, clamped to [0, 255] lane by lane (maxps then minps), packed as ARGB bytes by _ftol;
// xmm0..xmm3 as the game leaves them
uint32_t apsColor_PackScaled(X86Context& c, uint32_t color, uint32_t scale) {
    const float k255 = g(0x0083EB8C), one = g(0x0083EB20), zero = g(0x0083EAFC);
    X86Xmm s;
    for (uint32_t i = 0; i < 4; i++) s.u[i] = at<uint32_t>(scale, i * 4);
    X86Xmm v;
    v.u[0] = at<uint32_t>(color, 0), v.u[1] = at<uint32_t>(color, 4), v.u[2] = at<uint32_t>(color, 8);
    v.f[3] = one;
    const X86Xmm k = Splat(k255), lo = Splat(zero);
    X86Xmm p;
    for (uint32_t i = 0; i < 4; i++) {
        const float a = s.f[i] * k.f[i];
        p.f[i] = a * v.f[i];
    }
    X86Xmm hi = lo;  // maxps: zero where it is the larger, else the product
    for (uint32_t i = 0; i < 4; i++) hi.u[i] = lo.f[i] > p.f[i] ? lo.u[i] : p.u[i];
    X86Xmm out = k;  // minps: 255 where it is the smaller, else that
    for (uint32_t i = 0; i < 4; i++) out.u[i] = k.f[i] < hi.f[i] ? k.u[i] : hi.u[i];
    c.xmm[0] = k, c.xmm[1] = out, c.xmm[2] = hi, c.xmm[3] = lo;
    c.ecx = color;
    uint32_t packed = Ftol(out.f[3]) << 8;
    packed = (packed | Ftol(out.f[0])) << 8;
    packed = (packed | Ftol(out.f[1])) << 8;
    return Ftol(out.f[2]) | packed;
}

}  // namespace
}  // namespace decomp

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
