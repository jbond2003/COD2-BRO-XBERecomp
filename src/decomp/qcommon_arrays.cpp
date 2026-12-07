// More of the common engine's container helpers, the C++ library's code and the game's dynamic arrays: std::list head
// and node allocation and a node inserted before another, a vector's storage given back, a string map's three strings
// destroyed; the word arrays on the script small heap (reserved, resized, zeroed allocations), aligned zeroed
// allocations, and the script arrays from Scr_Alloc (filled allocations, assigned from another, resized, a 16-byte list
// node).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <algorithm>

#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kZMalloc = 0x00042C10;          // Z_Malloc(size)
constexpr uint32_t kZFree = 0x000428D0;            // Z_Free(block)
constexpr uint32_t kIncSize = 0x00028B40;          // std_list_IncSize(ecx count, edx list): the size grown
constexpr uint32_t kBuyNode8 = 0x00015850;         // std_list_BuyNode8(ecx value; next, prev)
constexpr uint32_t kMemAlignedAlloc = 0x00093950;  // Mem_AlignedAlloc(size, alignment, flags)
constexpr uint32_t kScrAlloc = 0x002FB3D0;         // Scr_Alloc(size, alignment)
constexpr uint32_t kScrFree = 0x002F5E10;          // Scr_Free(block)
constexpr uint32_t kAllocIntFill = 0x0017AC00;     // DynArray_AllocInt_FillUndefined(count), stdcall
constexpr uint32_t kAllocBoolFill = 0x0017AC40;    // DynArray_AllocBool_FillUndefined(count), stdcall
constexpr uint32_t kAllocIntsZeroed = 0x0001B660;  // DynArray_AllocIntsZeroed(count, unused), stdcall
constexpr uint32_t kAllocIntsZeroed2 = 0x0001B6D0;  // DynArray_AllocIntsZeroed_2(count), stdcall
constexpr uint32_t kSmallHeap = 0x0095F4A4;        // the script small heap's address
constexpr uint32_t kScriptHeap = 0x0095F4A0;       // the script heap's address
constexpr uint32_t kSmallHeapAlloc = 0x00044850;   // SmallHeap_Alloc(ecx; size, flags)
constexpr uint32_t kSmallHeapOwns = 0x00044960;    // SmallHeap_Owns(ecx; block)
constexpr uint32_t kSmallHeapFree = 0x00044910;    // SmallHeap_Free(ecx; block)
constexpr uint32_t kHeapAllocIn = 0x00042DE0;      // Heap_AllocIn(ecx heap; size, alignment)
constexpr uint32_t kHeapFreeIn = 0x00042E30;       // Heap_FreeIn(ecx heap; block)
constexpr uint32_t kUndefinedFloat = 0x00922EB8;   // the value new float slots get
constexpr uint32_t kUndefinedByte = 0x00922ED0;    // the value new byte slots get

constexpr uint32_t X86Context::*kEax = &X86Context::eax;
constexpr uint32_t X86Context::*kEcx = &X86Context::ecx;
constexpr uint32_t X86Context::*kEdx = &X86Context::edx;

// a call into recompiled code with registers set for it, the arguments below the current esp; eax, ecx and edx left
// as the callee leaves them (ebx, esi, edi, ebp and esp put back)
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

// a list's head node of `size` bytes from Z_Malloc, linked to itself (next +0, prev +4). ecx the exception list head
// as the game's frame puts it back
uint32_t BuyHead(uint32_t size) {
    X86Context& c = *t_ctx;
    const uint32_t node = CallS(kZMalloc, {size});
    if (node != 0) at<uint32_t>(node, 0) = node;
    if (node + 4 != 0) at<uint32_t>(node + 4, 0) = node;
    c.ecx = kernel::R32(c.fs_base);
    return node;
}

// std_list_BuyNode8: a node (next, prev, then the 8-byte value read through `value`) from Z_Malloc
uint32_t BuyNode8(uint32_t value, uint32_t next, uint32_t prev) {
    X86Context& c = *t_ctx;
    const uint32_t node = CallS(kZMalloc, {0x10});
    if (node != 0) {
        at<uint32_t>(node, 0) = next;
        at<uint32_t>(node, 4) = prev;
        at<uint32_t>(node, 8) = at<uint32_t>(value, 0);
        c.edx = at<uint32_t>(value, 4);
        at<uint32_t>(node, 0xC) = c.edx;
    }
    c.ecx = kernel::R32(c.fs_base);
    return node;
}

// std_list_Insert8: a node holding the value read through `value` made before `where`, the list's size (+8) grown,
// the node linked in after its prev
uint32_t Insert8(uint32_t value, uint32_t list, uint32_t where) {
    X86Context& c = *t_ctx;
    const uint32_t node = CallS(kBuyNode8, {where, at<uint32_t>(where, 4)}, {{kEcx, value}});
    CallS(kIncSize, {}, {{kEcx, 1}, {kEdx, list}});
    at<uint32_t>(where, 4) = node;
    c.ecx = at<uint32_t>(node, 4);
    at<uint32_t>(c.ecx, 0) = node;
    return c.eax;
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

// count words set to 0 from p (no stores through a null pointer, which still moves on); ecx and edx the end
uint32_t ZeroWords(uint32_t p, uint32_t end) {
    X86Context& c = *t_ctx;
    for (c.ecx = p; c.ecx != end; c.ecx += 4) {
        if (c.ecx != 0) at<uint32_t>(c.ecx, 0) = 0;
    }
    c.edx = end;
    return p;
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

// DynArray_Reserve: an array (data +0, capacity +4, count +8) given room for n words when it has less: new zeroed
// data, the words copied over, the old data freed
void Reserve(uint32_t array, uint32_t n) {
    X86Context& c = *t_ctx;
    if (n <= at<uint32_t>(array, 4)) return;
    const uint32_t data = CallS(kAllocIntsZeroed, {n, at<uint32_t>(array, 8)});
    c.eax = 0;
    for (c.ecx = at<uint32_t>(array, 8); c.eax < c.ecx; c.ecx = at<uint32_t>(array, 8)) {
        c.edx = at<uint32_t>(at<uint32_t>(array, 0), c.eax * 4);
        at<uint32_t>(data, c.eax * 4) = c.edx;
        c.eax++;
    }
    if (const uint32_t old = at<uint32_t>(array, 0); old != 0) FreeOld(old);
    at<uint32_t>(array, 0) = data;
    at<uint32_t>(array, 4) = n;
}

// DynArray_ResizeZeroed: the count set to n; new slots within the capacity set to 0; past it, new zeroed data of the
// given capacity, the old words copied over and the old data freed
void ResizeZeroed(uint32_t array, uint32_t n, uint32_t capacity) {
    X86Context& c = *t_ctx;
    if (n > at<uint32_t>(array, 4)) {
        const uint32_t data = CallS(kAllocIntsZeroed2, {capacity}, {{kEcx, array}});
        for (c.eax = 0;; c.eax++) {
            c.ecx = std::min(at<uint32_t>(array, 8), n);
            if (c.eax >= c.ecx) break;
            c.ecx = at<uint32_t>(array, 0);
            c.edx = at<uint32_t>(c.ecx, c.eax * 4);
            at<uint32_t>(data, c.eax * 4) = c.edx;
        }
        if (const uint32_t old = at<uint32_t>(array, 0); old != 0) FreeOld(old);
        c.eax = capacity;
        at<uint32_t>(array, 0) = data;
        at<uint32_t>(array, 8) = n;
        at<uint32_t>(array, 4) = capacity;
        return;
    }
    c.eax = at<uint32_t>(array, 8);
    if (n > c.eax) {
        c.ecx = at<uint32_t>(array, 0);
        c.eax = c.ecx + c.eax * 4;
        c.ecx += n * 4;
        if (c.eax != c.ecx) {
            for (; c.eax != c.ecx; c.eax += 4) {
                if (c.eax != 0) at<uint32_t>(c.eax, 0) = 0;
            }
            at<uint32_t>(array, 8) = n;
            return;
        }
    }
    at<uint32_t>(array, 8) = n;
}

// a run of 12-byte (or 4-byte) slots from Mem_AlignedAlloc for `capacity`, the first `count` set to 0
uint32_t AllocAlignedZeroed(uint32_t capacity, uint32_t count, uint32_t stride) {
    const uint32_t p = CallS(kMemAlignedAlloc, {capacity * stride, 4, 0});
    X86Context& c = *t_ctx;
    const uint32_t end = p + count * stride;
    for (c.ecx = p; c.ecx != end; c.ecx += stride) {
        if (c.ecx != 0) {
            for (uint32_t o = 0; o < stride; o += 4) at<uint32_t>(c.ecx, o) = 0;
        }
    }
    c.edx = end;
    return p;
}

// DynArray_Alloc24_FillUndefined: count 24-byte slots from Scr_Alloc, each of their six floats the undefined value
uint32_t Alloc24Fill(uint32_t count) {
    X86Context& c = *t_ctx;
    const uint32_t size = count * 24;
    const uint32_t p = CallS(kScrAlloc, {size, 4});
    c.edx = p + size;
    if (p == c.edx) return p;
    for (c.ecx = p + 0x14;; c.ecx += 0x18) {
        if (c.ecx - 0x14 != 0) {
            for (uint32_t o = 0; o < 0x18; o += 4) {
                c.xmm[0].u[0] = title_global<uint32_t>(kUndefinedFloat);
                c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
                at<uint32_t>(c.ecx - 0x14, o) = c.xmm[0].u[0];
            }
        }
        if (c.ecx + 0x18 - 0x14 == c.edx) break;
    }
    c.ecx += 0x18;
    return p;
}

// DynArray_AllocBool_FillUndefined: count bytes from Scr_Alloc, each the undefined byte
uint32_t AllocBoolFill(uint32_t count) {
    X86Context& c = *t_ctx;
    const uint32_t p = CallS(kScrAlloc, {count, 4});
    const uint32_t end = count + p;
    for (c.ecx = p; c.ecx != end; c.ecx++) {
        if (c.ecx != 0) {
            c.edx = (c.edx & ~0xFFu) | title_global<uint8_t>(kUndefinedByte);
            at<uint8_t>(c.ecx, 0) = uint8_t(c.edx);
        }
    }
    return p;
}

// DynArray_Assign4 / DynArray_AssignBytes: the array's data given back to Scr_Free, then a copy of `other`: new data
// of its capacity (filled), its count's elements copied; an empty `other` leaves the array cleared
uint32_t Assign(uint32_t array, uint32_t other, bool bytes) {
    X86Context& c = *t_ctx;
    if (const uint32_t old = at<uint32_t>(array, 0); old != 0) CallS(kScrFree, {old}, {{kEax, old}});
    if (at<uint32_t>(other, 8) == 0) {
        at<uint32_t>(array, 0) = 0;
        at<uint32_t>(array, 8) = 0;
        at<uint32_t>(array, 4) = 0;
        return 0;
    }
    const uint32_t data = CallS(bytes ? kAllocBoolFill : kAllocIntFill, {at<uint32_t>(other, 4)}, {{kEcx, array}});
    c.edx = at<uint32_t>(other, 8);
    for (c.ecx = 0; int32_t(c.ecx) < int32_t(c.edx); c.ecx++) {
        if (bytes) {
            c.edx = at<uint32_t>(other, 0);
            c.edx = (c.edx & ~0xFFu) | at<uint8_t>(c.edx, c.ecx);
            at<uint8_t>(data, c.ecx) = uint8_t(c.edx);
        } else {
            c.edx = at<uint32_t>(at<uint32_t>(other, 0), c.ecx * 4);
            at<uint32_t>(data, c.ecx * 4) = c.edx;
        }
        c.edx = at<uint32_t>(other, 8);
    }
    at<uint32_t>(array, 0) = data;
    at<uint32_t>(array, 8) = at<uint32_t>(other, 8);
    c.ecx = at<uint32_t>(other, 4);
    at<uint32_t>(array, 4) = c.ecx;
    return at<uint32_t>(other, 8);
}

// std_list_BuyNode16: a node (next, prev, then the 16-byte value read through `value`) from Scr_Alloc
uint32_t BuyNode16(uint32_t next, uint32_t prev, uint32_t value) {
    X86Context& c = *t_ctx;
    const uint32_t node = CallS(kScrAlloc, {0x18, 4});
    if (node == 0) return 0;
    at<uint32_t>(node, 0) = next;
    at<uint32_t>(node, 4) = prev;
    c.ecx = node + 8;
    for (uint32_t o = 0; o < 0x10; o += 4) at<uint32_t>(c.ecx, o) = at<uint32_t>(value, o);
    c.edx = at<uint32_t>(value, 0xC);
    return node;
}

// DynArray_Resize4: the count set to n; past the capacity, new (unfilled) data of the given capacity from Scr_Alloc,
// the old words copied over and the old data freed; within it, the old count left in the first argument's slot
uint32_t Resize4(uint32_t array, uint32_t n, uint32_t capacity, uint32_t esp0) {
    X86Context& c = *t_ctx;
    if (n <= at<uint32_t>(array, 4)) {
        const uint32_t old = at<uint32_t>(array, 8);
        at<uint32_t>(array, 8) = n;
        kernel::W32(esp0 + 4, old);
        return old;
    }
    const uint32_t data = CallS(kScrAlloc, {capacity * 4, 4});
    for (c.eax = 0;; c.eax++) {
        c.ecx = std::min(at<uint32_t>(array, 8), n);
        if (c.eax >= c.ecx) break;
        c.edx = at<uint32_t>(array, 0);
        c.ecx = at<uint32_t>(c.edx, c.eax * 4);
        at<uint32_t>(data, c.eax * 4) = c.ecx;
    }
    c.eax = at<uint32_t>(array, 0);
    if (c.eax != 0) CallS(kScrFree, {c.eax}, {{kEax, c.eax}});
    at<uint32_t>(array, 4) = capacity;
    at<uint32_t>(array, 0) = data;
    at<uint32_t>(array, 8) = n;
    return c.eax;
}

}  // namespace
}  // namespace decomp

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

// DynArray_Alloc24_FillUndefined(count, unused): stdcall
DECOMP_FUNC(0017AB70) {
    ctx.eax = decomp::Alloc24Fill(decomp::Arg(ctx, 0));
    ctx.esp += 12;
}

// DynArray_AllocBool_FillUndefined(count): stdcall
DECOMP_FUNC(0017AC40) {
    ctx.eax = decomp::AllocBoolFill(decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// DynArray_Assign4: the array in ecx, the other on the stack (removed by the function)
DECOMP_FUNC(0017BA30) {
    ctx.eax = decomp::Assign(ctx.ecx, decomp::Arg(ctx, 0), false);
    ctx.esp += 8;
}

// DynArray_AssignBytes: the same for bytes
DECOMP_FUNC(0017BB40) {
    ctx.eax = decomp::Assign(ctx.ecx, decomp::Arg(ctx, 0), true);
    ctx.esp += 8;
}

// std_list_BuyNode16(next, prev, value): stdcall
DECOMP_FUNC(0017BC40) {
    ctx.eax = decomp::BuyNode16(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 16;
}

// DynArray_Resize4: the array in ecx, the count and the capacity on the stack (removed by the function)
DECOMP_FUNC(0017BCA0) {
    ctx.eax = decomp::Resize4(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp);
    ctx.esp += 12;
}
