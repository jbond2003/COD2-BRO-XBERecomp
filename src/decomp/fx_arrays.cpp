// The particle library's (aps) growable arrays, decompiled: pointer and parameter arrays pushed onto and reserved,
// pointer vectors pushed at either end, and a block taken from the pool set's best fitting pool.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// An array is { +0 data, +4 capacity (16-bit), +6 count (16-bit) }; all are thiscall (the array in ecx). The arrays
// grow through their own methods (grow in place, allocate, free the old data); the vectors through the library's
// allocator object 0x8BB760 (vtable +4 allocate(size, align), +8 free) with the allocation tag 0x909948 cleared for
// the call.
#include "decomp/decomp.h"

namespace decomp {
namespace {

constexpr uint32_t kAllocator = 0x008BB760;  // the library's allocator object
constexpr uint32_t kAllocTag = 0x00909948;   // the allocation tag, cleared around the library's own allocations

uint32_t This(uint32_t object, uint32_t fn, std::initializer_list<uint32_t> args = {}) {
    return CallReg(&X86Context::ecx, object, fn, args);
}

// the library allocator's method (vtable slot) with the allocation tag cleared for the call
uint32_t Allocator(uint32_t slot, std::initializer_list<uint32_t> args) {
    const uint32_t tag = title_global<uint32_t>(kAllocTag);
    title_global<uint32_t>(kAllocTag) = 0;
    const uint32_t allocator = title_global<uint32_t>(kAllocator);
    const uint32_t result = This(allocator, at<uint32_t>(at<uint32_t>(allocator, 0), slot), args);
    title_global<uint32_t>(kAllocTag) = tag;
    return result;
}

int16_t& Capacity(uint32_t array) { return at<int16_t>(array, 4); }
int16_t& Count(uint32_t array) { return at<int16_t>(array, 6); }

// the capacity the arrays grow to from a count: one more up to 3, then four more
int32_t Grown(int32_t count) { return count > 3 ? count + 4 : count + 1; }

void Copy12(uint32_t to, uint32_t from) {
    for (uint32_t k = 0; k < 12; k += 4) kernel::W32(to + k, kernel::R32(from + k));
}

}  // namespace

// apsPtrArray_PushBack: a pointer (read through value) added at the end, the array grown first when full (in place
// by 0x95880, else into a new block from 0x95830 with the old one freed by 0x957D0). eax 1, or 0 without data
uint32_t apsPtrArray_PushBack(uint32_t array, uint32_t value) {
    if (Count(array) >= Capacity(array)) {
        const int32_t count = Count(array);
        const int32_t capacity = Grown(count);
        if (This(array, 0x00095880, {uint32_t(capacity), uint32_t(count + 1)}) == 0) {
            const uint32_t data = This(array, 0x00095830, {uint32_t(capacity), uint32_t(count + 1)});
            if (data == 0) return 0;
            for (int32_t i = 0; i < count; i++)
                kernel::W32(data + uint32_t(i) * 4, at<uint32_t>(at<uint32_t>(array, 0), uint32_t(i) * 4));
            This(array, 0x000957D0);
            Count(array) = int16_t(count);
            at<uint32_t>(array, 0) = data;
            Capacity(array) = int16_t(capacity);
            kernel::W32(data + uint32_t(Count(array)) * 4, kernel::R32(value));
            Count(array)++;
            return 1;
        }
        Capacity(array) = int16_t(capacity);
    }
    const uint32_t data = at<uint32_t>(array, 0);
    if (data == 0) return 0;
    kernel::W32(data + uint32_t(int32_t(Count(array))) * 4, kernel::R32(value));
    Count(array)++;
    return 1;
}

// apsParamArray_Reserve: room for size parameters (12 bytes each): nothing when the capacity is enough, else grown
// in place (0x95930) or moved to a new block (0x958E0, the old one freed by 0x957D0). eax 1, or 0 when that fails
uint32_t apsParamArray_Reserve(uint32_t array, int32_t size) {
    if (size <= Capacity(array)) return 1;
    const int32_t count = Count(array);
    if (This(array, 0x00095930, {uint32_t(size), uint32_t(count)}) != 0) {
        Capacity(array) = int16_t(size);
        return 1;
    }
    const uint32_t data = This(array, 0x000958E0, {uint32_t(size), uint32_t(count)});
    if (data == 0) return 0;
    for (int32_t i = 0; i < count; i++) Copy12(data + uint32_t(i) * 12, at<uint32_t>(array, 0) + uint32_t(i) * 12);
    This(array, 0x000957D0);
    at<uint32_t>(array, 0) = data;
    Count(array) = int16_t(count);
    Capacity(array) = int16_t(size);
    return 1;
}

// apsParamArray_PushBack: a parameter (12 bytes, read through value) added at the end, the array grown first when
// full as apsPtrArray_PushBack does. eax 1, or 0 without data
uint32_t apsParamArray_PushBack(uint32_t array, uint32_t value) {
    uint32_t slot;
    if (Count(array) >= Capacity(array)) {
        const int32_t count = Count(array);
        const int32_t capacity = Grown(count);
        if (This(array, 0x00095930, {uint32_t(capacity), uint32_t(count + 1)}) == 0) {
            const uint32_t data = This(array, 0x000958E0, {uint32_t(capacity), uint32_t(count + 1)});
            if (data == 0) return 0;
            for (int32_t i = 0; i < count; i++)
                Copy12(data + uint32_t(i) * 12, at<uint32_t>(array, 0) + uint32_t(i) * 12);
            This(array, 0x000957D0);
            at<uint32_t>(array, 0) = data;
            Capacity(array) = int16_t(capacity);
            Count(array) = int16_t(count);
            slot = data + uint32_t(count) * 12;
            Copy12(slot, value);
            Count(array)++;
            return 1;
        }
        Capacity(array) = int16_t(capacity);
    }
    const uint32_t data = at<uint32_t>(array, 0);
    if (data == 0) return 0;
    slot = data + uint32_t(int32_t(Count(array))) * 12;
    Copy12(slot, value);
    Count(array)++;
    return 1;
}

// apsPoolSet_Alloc: a block of size (none for 0) from the pool set's pools (+0 the pools, +6 their count; a pool's
// +0x14 is its block size): the pool of exactly that size (a later one only while the chosen one has nothing free,
// its +0 equal to its +4), else the smallest larger one; the largest size asked kept in +0x18. The pool's allocation
// (0x9BA90) counted in +0x10 and +8 (bytes), a failure in +0x14 and +0xc. eax the block or 0
uint32_t apsPoolSet_Alloc(uint32_t set, int32_t size) {
    if (size == 0) return 0;
    if (size > at<int32_t>(set, 0x18)) at<int32_t>(set, 0x18) = size;
    const uint32_t first = at<uint32_t>(set, 0);
    const uint32_t end = first + uint32_t(int32_t(Count(set))) * 4;
    uint32_t best = 0;
    int32_t best_gap = 0x40000000;
    for (uint32_t p = first; p != end; p += 4) {
        const uint32_t pool = kernel::R32(p);
        const int32_t gap = Wrap(at<uint32_t>(pool, 0x14) - uint32_t(size));
        if (gap == 0) {
            if (best != 0 && at<uint32_t>(best, 0) != at<uint32_t>(best, 4)) continue;
            best = pool;
        } else {
            if (gap < 0 || gap >= best_gap) continue;
            best_gap = gap;
            best = pool;
        }
    }
    if (best == 0) return 0;
    const uint32_t block = This(best, 0x0009BA90, {uint32_t(size)});
    if (block == 0) {
        at<uint32_t>(set, 0x14)++;
        at<uint32_t>(set, 0xC) += uint32_t(size);
    } else {
        at<uint32_t>(set, 0x10)++;
        at<uint32_t>(set, 8) += uint32_t(size);
    }
    return block;
}

// apsPtrVector_PushFront: with room, the pointers are moved up one place and nothing else is done (the value is not
// stored and the count not changed, as in the game); when full, a new block of count + 1 pointers is made with the
// value first and the old ones after it, the old block freed. eax 1, or 0 when the allocation fails
uint32_t apsPtrVector_PushFront(uint32_t vector, uint32_t value) {
    const int16_t count16 = Count(vector);
    if (count16 < Capacity(vector)) {
        if (count16 > 0) {
            const uint32_t data = at<uint32_t>(vector, 0);
            for (uint32_t p = data + uint32_t(int32_t(count16)) * 4; p != at<uint32_t>(vector, 0); p -= 4)
                kernel::W32(p, kernel::R32(p - 4));
        }
        return 1;
    }
    const int32_t count = count16;
    const uint32_t data = Allocator(4, {uint32_t(count + 1) * 4, 4});
    if (data == 0) return 0;
    for (int32_t i = 0; i < Count(vector); i++)
        kernel::W32(data + 4 + uint32_t(i) * 4, at<uint32_t>(at<uint32_t>(vector, 0), uint32_t(i) * 4));
    if (at<uint32_t>(vector, 0) != 0) {
        Allocator(8, {at<uint32_t>(vector, 0)});
        at<uint32_t>(vector, 0) = 0;
        Capacity(vector) = 0;
        Count(vector) = 0;
    }
    Capacity(vector) = int16_t(count + 1);
    Count(vector) = int16_t(count);
    at<uint32_t>(vector, 0) = data;
    kernel::W32(data, kernel::R32(value));
    Count(vector)++;
    return 1;
}

// apsPtrVector_PushBack: a pointer (read through value) added at the end; when full the vector moves to a new block
// (one more pointer up to 3, then four more), the old block freed. eax 1, or 0 when the allocation fails
uint32_t apsPtrVector_PushBack(uint32_t vector, uint32_t value) {
    if (Count(vector) < Capacity(vector)) {
        kernel::W32(at<uint32_t>(vector, 0) + uint32_t(int32_t(Count(vector))) * 4, kernel::R32(value));
        Count(vector)++;
        return 1;
    }
    const int32_t count = Count(vector);
    const int32_t capacity = Grown(count);
    const uint32_t data = Allocator(4, {uint32_t(capacity) * 4, 4});
    if (data == 0) return 0;
    for (int32_t i = 0; i < count; i++)
        kernel::W32(data + uint32_t(i) * 4, at<uint32_t>(at<uint32_t>(vector, 0), uint32_t(i) * 4));
    if (at<uint32_t>(vector, 0) != 0) {
        Allocator(8, {at<uint32_t>(vector, 0)});
        at<uint32_t>(vector, 0) = 0;
        Capacity(vector) = 0;
        Count(vector) = 0;
    }
    Capacity(vector) = int16_t(capacity);
    Count(vector) = int16_t(count);
    at<uint32_t>(vector, 0) = data;
    kernel::W32(data + uint32_t(count) * 4, kernel::R32(value));
    Count(vector)++;
    return 1;
}

}  // namespace decomp

// each: the array in ecx, the value (a pointer) on the stack, ret 4
DECOMP_FUNC(00095B10) {
    ctx.eax = decomp::apsPtrArray_PushBack(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00095BC0) {
    ctx.eax = decomp::apsParamArray_Reserve(ctx.ecx, int32_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(00095C70) {
    ctx.eax = decomp::apsParamArray_PushBack(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

// the set in ecx, the size and an unused word on the stack (ret 8)
DECOMP_FUNC(0009BBA0) {
    ctx.eax = decomp::apsPoolSet_Alloc(ctx.ecx, int32_t(decomp::Arg(ctx, 0)));
    ctx.esp += 4 + 8;
}

DECOMP_FUNC(0009CB60) {
    ctx.eax = decomp::apsPtrVector_PushFront(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0009F570) {
    ctx.eax = decomp::apsPtrVector_PushBack(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 4;
}
