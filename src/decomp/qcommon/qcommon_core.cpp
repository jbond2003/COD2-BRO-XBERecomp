// qcommon / qcommon_core: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <vector>
#include "decomp/regs.h"
#include "kernel/memory.h"
#undef MANAGER_DELETING_DTOR
#include <algorithm>
#include <cmath>
#undef TREE_ROTATE
#undef TREE_STEP
#undef TREE_END
#include <bit>

// ---- from anim_name.cpp ----
// An animation name record: the case-folded hash of the name (+0) and the name itself, lower case, at most 27
// characters (+4, 28 bytes); the record is cleared first.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them.
namespace decomp {
namespace {

// a call into recompiled code from the game's esp: every register as the game has it and left as the callee leaves
// it; the arguments pushed are taken off again
uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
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
    c.esp = esp;
    return c.eax;
}

constexpr uint32_t kIsAlpha = 0x001EEF49;  // the C library's isalpha
constexpr uint32_t kToLower = 0x001EED48;  // the C library's tolower
constexpr uint32_t kStrncpy = 0x001EED80;
constexpr uint32_t kStrlwr = 0x001FA3B2;
}  // namespace

// AnimName_Set (ecx the record; name): h = rotl(h, 5) ^ c over the name, letters through tolower; then the name copied
// (strncpy of 27, the last byte left 0 by the clearing) and lowered. Returns the record
void AnimName_Set(X86Context& c) {
    const uint32_t esp0 = c.esp, ebx0 = c.ebx, ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.ebx = 0;
    c.esi = c.ecx;
    c.ebp = c.esi + 4;
    c.edi = kernel::R32(esp0 + 4);
    for (uint32_t i = 0; i < 8; i++) kernel::W32(c.esi + i * 4, 0);
    c.esp = esp0 - 0x10;
    if (kernel::G<uint8_t>(c.edi) != 0) {
        do {
            c.eax = uint32_t(int32_t(kernel::G<int8_t>(c.edi)));
            Raw(kIsAlpha, {c.eax});
            if (c.eax != 0) {
                c.ecx = uint32_t(int32_t(kernel::G<int8_t>(c.edi)));
                Raw(kToLower, {c.ecx});
            } else {
                c.eax = uint32_t(int32_t(kernel::G<int8_t>(c.edi)));
            }
            c.ecx = kernel::R32(c.esi);
            c.edx = (c.ecx >> 27) | (c.ecx << 5);
            c.edx ^= c.eax;
            c.edi++;
            kernel::W32(c.esi, c.edx);
        } while (kernel::G<uint8_t>(c.edi) != 0);
        c.edi = kernel::R32(esp0 + 4);
    }
    Raw(kStrncpy, {c.ebp, c.edi, 0x1B});
    c.esp = esp0 - 0x1C;  // strncpy's arguments are taken off with the next call's
    Raw(kStrlwr, {c.ebp});
    c.eax = c.esi;
    c.ebx = ebx0, c.ebp = ebp0, c.esi = esi0, c.edi = edi0;
    c.esp = esp0 + 8;
}
}  // namespace

// ecx the record, the name on the stack (ret 4)
DECOMP_FUNC(00011060) { decomp::AnimName_Set(ctx); }

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kFree = 0x000428D0;      // the game's operator delete (cdecl)
constexpr uint32_t kBaseDtor = 0x0028D7D0;  // the base class destructor (ecx this)

// the end of a deleting destructor: frees this when bit 0 of flags is set; this in eax
uint32_t DeleteIf(uint32_t self, uint32_t flags) {
    if (flags & 1) Call(kFree, {self});
    return self;
}
}  // namespace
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
}  // namespace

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

// ---- from core_regs.cpp ----
// Small common-engine helpers written register for register: the random range's shared tail, bit set iterators and
// the handle tables' allocation (a free bit taken, the handle made from its serial), a 1344-bit set complemented,
// the cod note decoder's channel skips, a case-folded string hash, a sorted name table's search, a slot's release, a
// deleting destructor, the pointer vectors' push and resize, a std::vector resize, a small object's constructor and
// two std::map subtree erases.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx and edx as the game leaves them, pushes land where
// the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

uint32_t Raw_core_regs(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        kernel::W32(c.esp, *--p);
    }
    c.esp -= 4;
    kernel::W32(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

uint32_t R32_core_regs(uint32_t a) { return kernel::R32(a); }
void W32_core_regs(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8_core_regs(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8_core_regs(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }
uint32_t SetLow(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }
uint32_t Sar(uint32_t v, int n) { return uint32_t(int32_t(v) >> n); }

constexpr uint32_t kZFree = 0x000428D0;        // Z_Free (cdecl)
constexpr uint32_t kAlignedAlloc = 0x00093950;  // Mem_AlignedAlloc (size, align, flags; cdecl)
constexpr uint32_t kAlignedFree = 0x000939B0;   // Mem_AlignedFree (cdecl)

// a handle table's allocation (the table in eax, the handle written to ebx): the first free bit of its bit set found
// with a stack iterator, cleared, and the handle made from the slot's serial (+off, 8-byte slots) shifted over the
// index; no free bit calls the table's full handler first. Returns ebx
void HandleTable_Alloc(X86Context& c, uint32_t next, uint32_t next_ret, uint32_t full, uint32_t full_ret, uint32_t off,
                       int shift) {
    const uint32_t esp0 = c.esp, s = esp0 - 0x18;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32_core_regs(esp0 - 0x14, c.esi);
    c.esi = c.eax;
    c.eax = R32_core_regs(c.esi);
    W32_core_regs(s, c.edi);
    c.esp = s;
    c.edx = s + 8;
    W32_core_regs(s + 8, c.esi);
    W32_core_regs(s + 0x0C, c.eax);
    W32_core_regs(s + 0x10, 0);
    W32_core_regs(s + 0x14, 0xFFFFFFFFu);
    Raw_core_regs(next, {}, next_ret);
    c.edi = R32_core_regs(s + 0x14);
    c.ecx = c.edi & 0x1F;
    c.edx = 1u << c.ecx;
    c.eax = Sar(c.edi, 5);
    c.ecx = R32_core_regs(c.esi + c.eax * 4);
    c.edx = ~c.edx;
    c.ecx &= c.edx;
    W32_core_regs(c.esi + c.eax * 4, c.ecx);
    if (c.edi == 0xFFFFFFFFu) Raw_core_regs(full, {}, full_ret);
    c.esi = R32_core_regs(c.esi + c.edi * 8 + off);
    c.esi <<= shift;
    c.esi |= c.edi;
    W32_core_regs(c.ebx, c.esi);
    c.eax = c.ebx;
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}

// NameTable_Find (ebx the table {count, 8-byte entries kept as a binary heap by name}; the key's holder; ret 4): the
// entry's value (+4) whose name compares equal (0x1f1443), walking left or right by the compare; stops at the end or
// at an empty (all zero) entry. Returns 0 when not found
void NameTable_Find(X86Context& c) {
    const uint32_t esp0 = c.esp, s = esp0 - 0x0C;
    const uint32_t ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.eax = R32_core_regs(c.ebx);
    W32_core_regs(esp0 - 4, c.ebp);
    W32_core_regs(esp0 - 8, c.esi);
    c.ebp = 0;
    W32_core_regs(s, c.edi);
    c.esp = s;
    if (c.eax != 0) {
        for (;;) {
            c.eax = R32_core_regs(c.ebx + 4);
            c.edi = R32_core_regs(s + 0x10);
            c.ecx = R32_core_regs(c.edi);
            c.esi = c.ebp * 8;
            c.eax += c.esi;
            c.eax = R32_core_regs(c.eax);
            Raw_core_regs(0x001F1443, {c.eax, c.ecx}, 0x000249CB);
            if (c.eax == 0) {
                c.ecx = R32_core_regs(c.ebx + 4);
                c.edi = edi0, c.esi = esi0;
                c.eax = c.ecx + c.ebp * 8 + 4;
                c.ebp = ebp0;
                c.esp = esp0 + 8;
                return;
            }
            c.eax = R32_core_regs(c.ebx + 4);
            c.edi = R32_core_regs(c.edi);
            c.ecx = R32_core_regs(c.eax + c.esi);
            c.eax += c.esi;
            Raw_core_regs(0x001F1443, {c.ecx, c.edi}, 0x000249E3);
            if (int32_t(c.eax) < 0) c.ebp = c.ebp + c.ebp + 2;
            else c.ebp = c.ebp + c.ebp + 1;
            if (c.ebp >= R32_core_regs(c.ebx)) break;
            c.edx = R32_core_regs(c.ebx + 4);
            c.esi = c.edx + c.ebp * 8;
            Raw_core_regs(0x00055A60, {8}, 0x00024A05);
            c.edi = c.eax;
            c.ecx = 2;
            c.eax = 0;
            bool equal;
            do {
                equal = R32_core_regs(c.esi) == R32_core_regs(c.edi);
                c.esi += 4, c.edi += 4;
                c.ecx--;
            } while (c.ecx != 0 && equal);
            if (equal) break;
            if (c.ebp >= R32_core_regs(c.ebx)) break;
        }
    }
    c.edi = edi0, c.esi = esi0;
    c.eax = 0;
    c.ebp = ebp0;
    c.esp = esp0 + 8;
}

// a deleting destructor (ecx this, flags; ret 4): its base vtable (0x7f48c4) put back and, with flag 1, the object
// given back to its pool (0x95f574). Returns this
void PoolObject_DeletingDtor(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const bool del = R8_core_regs(esp0 + 4) & 1;
    W32_core_regs(esp0 - 4, c.esi);
    c.esi = c.ecx;
    W32_core_regs(c.esi, 0x007F48C4);
    c.esp = esp0 - 4;
    if (del) {
        c.ecx = R32_core_regs(0x0095F574);
        Raw_core_regs(0x00044910, {c.esi}, 0x0002845C);
    }
    c.eax = c.esi;
    c.esi = R32_core_regs(esp0 - 4);
    c.esp = esp0 + 8;
}

// PtrVector_Resize (edi the vector, the new size; ret 4): within the capacity, new entries cleared; beyond it a new
// zeroed block of exactly that size (Mem_AlignedAlloc), the old entries copied and the old block freed
void PtrVector_Resize(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_core_regs(c.edi + 4);
    W32_core_regs(esp0 - 4, c.ebp);
    c.ebp = R32_core_regs(esp0 + 4);
    if (int32_t(c.ebp) <= int32_t(c.eax)) {
        c.eax = R32_core_regs(c.edi + 8);
        if (int32_t(c.ebp) > int32_t(c.eax)) {
            c.ecx = R32_core_regs(c.edi);
            c.eax = c.ecx + c.eax * 4;
            c.ecx = c.ecx + c.ebp * 4;
            if (c.eax != c.ecx) {
                do {
                    if (c.eax != 0) W32_core_regs(c.eax, 0);
                    c.eax += 4;
                } while (c.eax != c.ecx);
                W32_core_regs(c.edi + 8, c.ebp);
                c.ebp = R32_core_regs(esp0 - 4);
                c.esp = esp0 + 8;
                return;
            }
        }
    } else {
        W32_core_regs(esp0 - 8, c.ebx);
        W32_core_regs(esp0 - 0x0C, c.esi);
        c.esp = esp0 - 0x0C;
        c.ebx = c.ebp * 4;
        Raw_core_regs(kAlignedAlloc, {c.ebx, 4, 0}, 0x000284C2);
        c.esi = c.eax;
        c.ecx = c.ebx + c.esi;
        if (c.esi != c.ecx) {
            do {
                if (c.eax != 0) W32_core_regs(c.eax, 0);
                c.eax += 4;
            } while (c.eax != c.ecx);
        }
        c.ecx = R32_core_regs(c.edi + 8);
        c.eax = 0;
        if (int32_t(c.ecx) > 0) {
            do {
                c.ecx = R32_core_regs(c.edi);
                c.edx = R32_core_regs(c.ecx + c.eax * 4);
                W32_core_regs(c.esi + c.eax * 4, c.edx);
                c.ecx = R32_core_regs(c.edi + 8);
                c.eax++;
            } while (int32_t(c.eax) < int32_t(c.ecx));
        }
        c.eax = R32_core_regs(c.edi);
        if (c.eax != 0) {
            Raw_core_regs(kAlignedFree, {c.eax}, 0x0002850C);
            W32_core_regs(c.edi, 0);
        }
        W32_core_regs(c.edi, c.esi);
        c.esi = R32_core_regs(esp0 - 0x0C);
        W32_core_regs(c.edi + 4, c.ebp);
        c.ebx = R32_core_regs(esp0 - 8);
    }
    W32_core_regs(c.edi + 8, c.ebp);
    c.ebp = R32_core_regs(esp0 - 4);
    c.esp = esp0 + 8;
}

// std_vector_Resize (edx the vector {_, first, last, end}, ecx the new size, the fill value's holder at the argument;
// ret 4): grown by inserting copies of the value at the end (0x28c70), or shrunk by erasing the tail (0x15790)
void std_vector_Resize(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32_core_regs(c.edx + 4);
    W32_core_regs(esp0 - 4, c.esi);
    W32_core_regs(esp0 - 8, c.edi);
    c.esp = esp0 - 8;
    if (c.eax == 0) c.esi = 0;
    else c.esi = Sar(R32_core_regs(c.edx + 8) - c.eax, 2);
    if (c.esi < c.ecx) {
        if (c.eax == 0) {
            c.eax = R32_core_regs(c.edx + 8);
            c.edi = esp0 + 4;
            c.esi = 0;
            c.ecx -= c.esi;
            Raw_core_regs(0x00028C70, {c.eax, c.edi}, 0x00028A7F);
        } else {
            c.esi = R32_core_regs(c.edx + 8);
            c.esi -= c.eax;
            c.eax = R32_core_regs(c.edx + 8);
            c.edi = esp0 + 4;
            c.esi = Sar(c.esi, 2);
            c.ecx -= c.esi;
            Raw_core_regs(0x00028C70, {c.eax, c.edi}, 0x00028A9C);
        }
    } else if (c.eax != 0) {
        c.edi = R32_core_regs(c.edx + 8);
        c.esi = c.edi;
        c.esi -= c.eax;
        c.esi = Sar(c.esi, 2);
        if (c.ecx < c.esi) {
            W32_core_regs(esp0 - 0x0C, c.ebx);
            c.esp = esp0 - 0x0C;
            c.eax = c.eax + c.ecx * 4;
            const uint32_t first = c.eax;
            c.eax = esp0 + 4;
            c.ebx = c.edx;
            Raw_core_regs(0x00015790, {first, c.edi}, 0x00028AC4);
            c.ebx = R32_core_regs(esp0 - 0x0C);
            c.esp = esp0 - 8;
        }
    }
    c.edi = R32_core_regs(esp0 - 8);
    c.esi = R32_core_regs(esp0 - 4);
    c.esp = esp0 + 8;
}

// a small object's constructor (ecx this): vtable 0x83c8c0, a 3-word and an 8-word block cleared, a flag cleared, mode
// 2, two words and eight bytes cleared. Returns this (ecx past the bytes, edx 0)
void SmallObject_Construct(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = c.ecx;
    c.ecx = c.eax + 4;
    W32_core_regs(esp0 - 4, c.ebx);
    W32_core_regs(esp0 - 8, c.esi);
    for (uint32_t i = 0; i < 3; i++) W32_core_regs(c.ecx + i * 4, 0);
    c.edx = c.eax + 0x10;
    W32_core_regs(esp0 - 0x0C, c.edi);
    for (uint32_t i = 0; i < 8; i++) W32_core_regs(c.edx + i * 4, 0);
    W32_core_regs(c.eax, 0x0083C8C0);
    for (uint32_t i = 0; i < 3; i++) W32_core_regs(c.ecx + i * 4, 0);
    for (uint32_t i = 0; i < 8; i++) W32_core_regs(c.edx + i * 4, 0);
    c.ecx = 0;
    W8_core_regs(c.eax + 0x30, 0);
    W32_core_regs(c.eax + 0x34, 2);
    W32_core_regs(c.eax + 0x3C, 0);
    W32_core_regs(c.eax + 0x38, 0);
    c.ecx = c.eax + 0x44;
    c.edx = 4;
    do {
        W8_core_regs(c.ecx - 4, 0);
        W8_core_regs(c.ecx, 0);
        c.ecx++;
        c.edx--;
    } while (c.edx != 0);
}

// std_map_Erase (ecx the tree, the node; ret 4): a subtree freed, right side by recursion and down the left; each
// node's value destroyed (0x1f810, esi the value at +0x0c) and the node given to Z_Free. Nodes' head byte at +0x65
void std_map_Erase65(X86Context& c) {
    const uint32_t esp0 = c.esp;
    W32_core_regs(esp0 - 4, c.ebx);
    c.ebx = R32_core_regs(esp0 + 4);
    c.eax = SetLow(c.eax, R8_core_regs(c.ebx + 0x65));
    W32_core_regs(esp0 - 8, c.ebp);
    W32_core_regs(esp0 - 0x0C, c.edi);
    c.ebp = c.ecx;
    c.edi = c.ebx;
    c.esp = esp0 - 0x0C;
    if (!(c.eax & 0xFF)) {
        W32_core_regs(esp0 - 0x10, c.esi);
        c.esp = esp0 - 0x10;
        do {
            c.eax = R32_core_regs(c.edi + 8);
            c.ecx = c.ebp;
            Raw_core_regs(0x000200D0, {c.eax}, 0x000200EE);
            c.edi = R32_core_regs(c.edi);
            c.esi = c.ebx + 0x0C;
            Raw_core_regs(0x0001F810, {}, 0x000200F8);
            Raw_core_regs(kZFree, {c.ebx}, 0x000200FE);
            c.eax = SetLow(c.eax, R8_core_regs(c.edi + 0x65));
            c.ebx = c.edi;
        } while (!(c.eax & 0xFF));
        c.esi = R32_core_regs(esp0 - 0x10);
    }
    c.edi = R32_core_regs(esp0 - 0x0C);
    c.ebp = R32_core_regs(esp0 - 8);
    c.ebx = R32_core_regs(esp0 - 4);
    c.esp = esp0 + 8;
}

// std_set_string_Erase (ecx the tree, the node; ret 4): as above for nodes holding a std::string (+0x0c: text +0x10,
// size +0x20, capacity +0x24; its own buffer freed from capacity 16), head byte at +0x2d
void std_set_string_Erase(X86Context& c) {
    const uint32_t esp0 = c.esp;
    W32_core_regs(esp0 - 4, c.ebx);
    W32_core_regs(esp0 - 8, c.ebp);
    W32_core_regs(esp0 - 0x0C, c.esi);
    c.esi = R32_core_regs(esp0 + 4);
    c.eax = SetLow(c.eax, R8_core_regs(c.esi + 0x2D));
    c.ebx = 0;
    W32_core_regs(esp0 - 0x10, c.edi);
    c.esp = esp0 - 0x10;
    c.ebp = c.ecx;
    c.edi = c.esi;
    if ((c.eax & 0xFF) == 0) {
        do {
            c.eax = R32_core_regs(c.edi + 8);
            c.ecx = c.ebp;
            Raw_core_regs(0x00020610, {c.eax}, 0x00020630);
            const bool own = R32_core_regs(c.esi + 0x24) >= 0x10;
            c.edi = R32_core_regs(c.edi);
            if (own) {
                c.ecx = R32_core_regs(c.esi + 0x10);
                Raw_core_regs(kZFree, {c.ecx}, 0x00020641);
            }
            W32_core_regs(c.esi + 0x24, 0x0F);
            W32_core_regs(c.esi + 0x20, c.ebx);
            W8_core_regs(c.esi + 0x10, uint8_t(c.ebx));
            Raw_core_regs(kZFree, {c.esi}, 0x00020657);
            c.eax = SetLow(c.eax, R8_core_regs(c.edi + 0x2D));
            c.esi = c.edi;
        } while ((c.eax & 0xFF) == (c.ebx & 0xFF));
    }
    c.edi = R32_core_regs(esp0 - 0x10);
    c.esi = R32_core_regs(esp0 - 0x0C);
    c.ebp = R32_core_regs(esp0 - 8);
    c.ebx = R32_core_regs(esp0 - 4);
    c.esp = esp0 + 8;
}
}  // namespace
}  // namespace
// HandleTable256_Alloc: the table in eax, the handle's place in ebx
DECOMP_FUNC(000147E0) {
    decomp::HandleTable_Alloc(ctx, 0x000152B0, 0x0001480A, 0x00014DD0, 0x00014833, 0x24, 8);
    decomp::ReturnCdecl(ctx);
}
// the table in ebx
DECOMP_FUNC(000249A0) {
    decomp::NameTable_Find(ctx);
}
DECOMP_FUNC(00028440) {
    decomp::PoolObject_DeletingDtor(ctx);
}
// the vector in edi
DECOMP_FUNC(00028470) {
    decomp::PtrVector_Resize(ctx);
}
// the vector in edx, the size in ecx
DECOMP_FUNC(00028A50) {
    decomp::std_vector_Resize(ctx);
}
DECOMP_FUNC(0002BA90) {
    decomp::SmallObject_Construct(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000200D0) {
    decomp::std_map_Erase65(ctx);
}
DECOMP_FUNC(00020610) {
    decomp::std_set_string_Erase(ctx);
}

// ---- from eng_small.cpp ----
// Small engine functions: the renderer's (ngl) materials, textures, fonts, vertex buffers and render lists, the
// animation library's (NAL) small methods, memory pools, and other helpers of the engine below the game.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// std_list_IncSize_36: a std::list's size (+8, list in edx) grown by ecx, the length_error "list<T> too long" thrown past 0x71c71c7 elements of 36 bytes
void std_list_IncSize_36(X86Context& c) {
    c.eax = R32(c.edx + 0x8u);  // 000151F0 mov eax, [edx+0x08]
    c.esp = c.esp - 0x44u;  // 000151F3 sub esp, 0x44
    Push(c, c.esi);  // 000151F6 push esi
    c.esi = 0x71C71C7u;  // 000151F7 mov esi, 0x71C71C7
    c.esi = c.esi - c.eax;  // 000151FC sub esi, eax
    // cmp esi, ecx
    if (c.esi < c.ecx) {  // 00015200 jnb 0x0001526C
        Push(c, c.ebx);  // 00015202 push ebx
        Push(c, 0x10u);  // 00015203 push 0x10
        c.ebx = 0u;  // 00015205 xor ebx, ebx
        c.esi = 0xFu;  // 00015207 mov esi, 0x0F
        Push(c, 0x831848u);  // 0001520C push 0x831848
        c.ecx = c.esp + 0x10u;  // 00015211 lea ecx, [esp+0x10]
        W32(c.esp + 0x28u, c.esi);  // 00015215 mov [esp+0x28], esi
        W32(c.esp + 0x24u, c.ebx);  // 00015219 mov [esp+0x24], ebx
        W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 0001521D mov [esp+0x14], bl
        CallAt(c, 0x00015920, 0x00015226);  // 00015221 call 0x00015920
        c.ecx = c.esp + 0x24u;  // 00015226 lea ecx, [esp+0x24]
        CallAt(c, 0x001EF700, 0x0001522F);  // 0001522A call 0x001EF700
        Push(c, 0xFFFFFFFFu);  // 0001522F push 0xFFFFFFFF
        Push(c, c.ebx);  // 00015231 push ebx
        c.eax = c.esp + 0x10u;  // 00015232 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00015236 push eax
        c.ecx = c.esp + 0x3Cu;  // 00015237 lea ecx, [esp+0x3C]
        W32(c.esp + 0x30u, 0x7F6748u);  // 0001523B mov dword ptr [esp+0x30], 0x7F6748
        W32(c.esp + 0x54u, c.esi);  // 00015243 mov [esp+0x54], esi
        W32(c.esp + 0x50u, c.ebx);  // 00015247 mov [esp+0x50], ebx
        W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0001524B mov [esp+0x40], bl
        CallAt(c, 0x00014CE0, 0x00015254);  // 0001524F call 0x00014CE0
        Push(c, 0x895AF4u);  // 00015254 push 0x895AF4
        c.ecx = c.esp + 0x28u;  // 00015259 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0001525D push ecx
        W32(c.esp + 0x2Cu, 0x7F7784u);  // 0001525E mov dword ptr [esp+0x2C], 0x7F7784
        CallAt(c, 0x001F2302, 0x0001526B);  // 00015266 call 0x001F2302
        c.ebx = Pop(c);  // 0001526B pop ebx
    }
    c.eax = c.eax + c.ecx;  // 0001526C add eax, ecx
    W32(c.edx + 0x8u, c.eax);  // 0001526E mov [edx+0x08], eax
    c.esi = Pop(c);  // 00015271 pop esi
    c.esp = c.esp + 0x44u;  // 00015272 add esp, 0x44
    return Ret(c);  // 00015275 ret
}

// Handle_GetNameString38: the script string at +0x38 of the object a 16-bit handle names (pool 0x95f4f4: block handle>>9, slot handle&0x1ff of 0x80 bytes), through the hook at 0x8d20e8 when one is set; the empty string for a null or bad handle (the string is returned in the first argument)
void Handle_GetNameString38(X86Context& c) {
    uint32_t flags_a = 0;
    c.ecx = R32(c.esp + 0x8u);  // 00016090 mov ecx, [esp+0x08]
    flags_a = (c.ecx & 0xFFFF);  // 00016094 test cx, cx
    Push(c, c.esi);  // 00016097 push esi
    if (flags_a != 0) {  // 00016098 jz 0x00016130
        // cmp cx, 0xFFFF
        if (((c.ecx & 0xFFFF) & 0xFFFFu) == (0xFFFFu & 0xFFFFu)) {  // 000160A3 jz 0x00016130
            c.esi = R32(c.esp + 0x8u);  // 00016130 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016134 push 0x00
            c.ecx = c.esi;  // 00016136 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001613D);  // 00016138 call 0x0011D5D0
            c.eax = c.esi;  // 0001613D mov eax, esi
            c.esi = Pop(c);  // 0001613F pop esi
            return Ret(c);  // 00016140 ret
        }
        c.edx = R32(0x95F4F4u);  // 000160A9 mov edx, [0x0095F4F4]
        c.eax = 0u;  // 000160AF xor eax, eax
        SetLow16(c.eax, (c.ecx & 0xFFFF));  // 000160B1 mov ax, cx
        SetLow16(c.eax, ((c.eax & 0xFFFF) >> 0x9u));  // 000160B4 shr ax, 0x09
        c.eax = c.eax - 1u;  // 000160B8 dec eax
        c.eax = (c.eax & 0xFFFF);  // 000160B9 movzx eax, ax
        c.eax = R32(c.edx + c.eax * 4 + 0x8u);  // 000160BC mov eax, [edx+eax*4+0x08]
        // test eax, eax
        if (c.eax == 0) {  // 000160C2 jz 0x00016130
            c.esi = R32(c.esp + 0x8u);  // 00016130 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016134 push 0x00
            c.ecx = c.esi;  // 00016136 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001613D);  // 00016138 call 0x0011D5D0
            c.eax = c.esi;  // 0001613D mov eax, esi
            c.esi = Pop(c);  // 0001613F pop esi
            return Ret(c);  // 00016140 ret
        }
        c.edx = R32(c.eax + 0x10u);  // 000160C4 mov edx, [eax+0x10]
        c.esi = c.ecx;  // 000160C7 mov esi, ecx
        c.esi = c.esi & 0x1FFu;  // 000160C9 and esi, 0x1FF
        c.esi = c.esi << 0x7u;  // 000160CF shl esi, 0x07
        c.esi = c.esi + c.edx;  // 000160D2 add esi, edx
        if (c.esi == 0) {  // 000160D4 jz 0x00016130
            c.esi = R32(c.esp + 0x8u);  // 00016130 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016134 push 0x00
            c.ecx = c.esi;  // 00016136 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001613D);  // 00016138 call 0x0011D5D0
            c.eax = c.esi;  // 0001613D mov eax, esi
            c.esi = Pop(c);  // 0001613F pop esi
            return Ret(c);  // 00016140 ret
        }
        // cmp ecx, 0xFFFFFFFF
        if (c.ecx == 0xFFFFFFFFu) {  // 000160D9 jz 0x00016130
            c.esi = R32(c.esp + 0x8u);  // 00016130 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016134 push 0x00
            c.ecx = c.esi;  // 00016136 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001613D);  // 00016138 call 0x0011D5D0
            c.eax = c.esi;  // 0001613D mov eax, esi
            c.esi = Pop(c);  // 0001613F pop esi
            return Ret(c);  // 00016140 ret
        }
        Push(c, c.edi);  // 000160DB push edi
        c.edi = R32(0x8D20E8u);  // 000160DC mov edi, [0x008D20E8]
        // test edi, edi
        if (c.edi != 0) {  // 000160E4 jz 0x0001611C
            Push(c, 0x0u);  // 000160E6 push 0x00
            c.ecx = c.esp + 0x14u;  // 000160E8 lea ecx, [esp+0x14]
            CallAt(c, 0x0011D5D0, 0x000160F1);  // 000160EC call 0x0011D5D0
            c.eax = c.esp + 0x10u;  // 000160F1 lea eax, [esp+0x10]
            Push(c, c.eax);  // 000160F5 push eax
            Push(c, 0x38u);  // 000160F6 push 0x38
            Push(c, c.esi);  // 000160F8 push esi
            CallAt(c, c.edi, 0x000160FB);  // 000160F9 call edi
            c.esi = R32(c.esp + 0x18u);  // 000160FB mov esi, [esp+0x18]
            c.esp = c.esp + 0xCu;  // 000160FF add esp, 0x0C
            c.ecx = c.esp + 0x10u;  // 00016102 lea ecx, [esp+0x10]
            Push(c, c.ecx);  // 00016106 push ecx
            c.ecx = c.esi;  // 00016107 mov ecx, esi
            CallAt(c, 0x0011D5E0, 0x0001610E);  // 00016109 call 0x0011D5E0
            c.ecx = c.esp + 0x10u;  // 0001610E lea ecx, [esp+0x10]
            CallAt(c, 0x0011D640, 0x00016117);  // 00016112 call 0x0011D640
            c.edi = Pop(c);  // 00016117 pop edi
            c.eax = c.esi;  // 00016118 mov eax, esi
            c.esi = Pop(c);  // 0001611A pop esi
            return Ret(c);  // 0001611B ret
        }
        c.esi = c.esi + 0x38u;  // 0001611C add esi, 0x38
        Push(c, c.esi);  // 0001611F push esi
        c.esi = R32(c.esp + 0x10u);  // 00016120 mov esi, [esp+0x10]
        c.ecx = c.esi;  // 00016124 mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x0001612B);  // 00016126 call 0x0011D5E0
        c.edi = Pop(c);  // 0001612B pop edi
        c.eax = c.esi;  // 0001612C mov eax, esi
        c.esi = Pop(c);  // 0001612E pop esi
        return Ret(c);  // 0001612F ret
    }
    c.esi = R32(c.esp + 0x8u);  // 00016130 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00016134 push 0x00
    c.ecx = c.esi;  // 00016136 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x0001613D);  // 00016138 call 0x0011D5D0
    c.eax = c.esi;  // 0001613D mov eax, esi
    c.esi = Pop(c);  // 0001613F pop esi
    return Ret(c);  // 00016140 ret
}

// Handle_GetNameString28: the same for the script string at +0x28 (hook 0x8d2170)
void Handle_GetNameString28(X86Context& c) {
    uint32_t flags_a = 0;
    c.ecx = R32(c.esp + 0x8u);  // 000168D0 mov ecx, [esp+0x08]
    flags_a = (c.ecx & 0xFFFF);  // 000168D4 test cx, cx
    Push(c, c.esi);  // 000168D7 push esi
    if (flags_a != 0) {  // 000168D8 jz 0x00016970
        // cmp cx, 0xFFFF
        if (((c.ecx & 0xFFFF) & 0xFFFFu) == (0xFFFFu & 0xFFFFu)) {  // 000168E3 jz 0x00016970
            c.esi = R32(c.esp + 0x8u);  // 00016970 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016974 push 0x00
            c.ecx = c.esi;  // 00016976 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001697D);  // 00016978 call 0x0011D5D0
            c.eax = c.esi;  // 0001697D mov eax, esi
            c.esi = Pop(c);  // 0001697F pop esi
            return Ret(c);  // 00016980 ret
        }
        c.edx = R32(0x95F4F4u);  // 000168E9 mov edx, [0x0095F4F4]
        c.eax = 0u;  // 000168EF xor eax, eax
        SetLow16(c.eax, (c.ecx & 0xFFFF));  // 000168F1 mov ax, cx
        SetLow16(c.eax, ((c.eax & 0xFFFF) >> 0x9u));  // 000168F4 shr ax, 0x09
        c.eax = c.eax - 1u;  // 000168F8 dec eax
        c.eax = (c.eax & 0xFFFF);  // 000168F9 movzx eax, ax
        c.eax = R32(c.edx + c.eax * 4 + 0x8u);  // 000168FC mov eax, [edx+eax*4+0x08]
        // test eax, eax
        if (c.eax == 0) {  // 00016902 jz 0x00016970
            c.esi = R32(c.esp + 0x8u);  // 00016970 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016974 push 0x00
            c.ecx = c.esi;  // 00016976 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001697D);  // 00016978 call 0x0011D5D0
            c.eax = c.esi;  // 0001697D mov eax, esi
            c.esi = Pop(c);  // 0001697F pop esi
            return Ret(c);  // 00016980 ret
        }
        c.edx = R32(c.eax + 0x10u);  // 00016904 mov edx, [eax+0x10]
        c.esi = c.ecx;  // 00016907 mov esi, ecx
        c.esi = c.esi & 0x1FFu;  // 00016909 and esi, 0x1FF
        c.esi = c.esi << 0x7u;  // 0001690F shl esi, 0x07
        c.esi = c.esi + c.edx;  // 00016912 add esi, edx
        if (c.esi == 0) {  // 00016914 jz 0x00016970
            c.esi = R32(c.esp + 0x8u);  // 00016970 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016974 push 0x00
            c.ecx = c.esi;  // 00016976 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001697D);  // 00016978 call 0x0011D5D0
            c.eax = c.esi;  // 0001697D mov eax, esi
            c.esi = Pop(c);  // 0001697F pop esi
            return Ret(c);  // 00016980 ret
        }
        // cmp ecx, 0xFFFFFFFF
        if (c.ecx == 0xFFFFFFFFu) {  // 00016919 jz 0x00016970
            c.esi = R32(c.esp + 0x8u);  // 00016970 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 00016974 push 0x00
            c.ecx = c.esi;  // 00016976 mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x0001697D);  // 00016978 call 0x0011D5D0
            c.eax = c.esi;  // 0001697D mov eax, esi
            c.esi = Pop(c);  // 0001697F pop esi
            return Ret(c);  // 00016980 ret
        }
        Push(c, c.edi);  // 0001691B push edi
        c.edi = R32(0x8D2170u);  // 0001691C mov edi, [0x008D2170]
        // test edi, edi
        if (c.edi != 0) {  // 00016924 jz 0x0001695C
            Push(c, 0x0u);  // 00016926 push 0x00
            c.ecx = c.esp + 0x14u;  // 00016928 lea ecx, [esp+0x14]
            CallAt(c, 0x0011D5D0, 0x00016931);  // 0001692C call 0x0011D5D0
            c.eax = c.esp + 0x10u;  // 00016931 lea eax, [esp+0x10]
            Push(c, c.eax);  // 00016935 push eax
            Push(c, 0x28u);  // 00016936 push 0x28
            Push(c, c.esi);  // 00016938 push esi
            CallAt(c, c.edi, 0x0001693B);  // 00016939 call edi
            c.esi = R32(c.esp + 0x18u);  // 0001693B mov esi, [esp+0x18]
            c.esp = c.esp + 0xCu;  // 0001693F add esp, 0x0C
            c.ecx = c.esp + 0x10u;  // 00016942 lea ecx, [esp+0x10]
            Push(c, c.ecx);  // 00016946 push ecx
            c.ecx = c.esi;  // 00016947 mov ecx, esi
            CallAt(c, 0x0011D5E0, 0x0001694E);  // 00016949 call 0x0011D5E0
            c.ecx = c.esp + 0x10u;  // 0001694E lea ecx, [esp+0x10]
            CallAt(c, 0x0011D640, 0x00016957);  // 00016952 call 0x0011D640
            c.edi = Pop(c);  // 00016957 pop edi
            c.eax = c.esi;  // 00016958 mov eax, esi
            c.esi = Pop(c);  // 0001695A pop esi
            return Ret(c);  // 0001695B ret
        }
        c.esi = c.esi + 0x28u;  // 0001695C add esi, 0x28
        Push(c, c.esi);  // 0001695F push esi
        c.esi = R32(c.esp + 0x10u);  // 00016960 mov esi, [esp+0x10]
        c.ecx = c.esi;  // 00016964 mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x0001696B);  // 00016966 call 0x0011D5E0
        c.edi = Pop(c);  // 0001696B pop edi
        c.eax = c.esi;  // 0001696C mov eax, esi
        c.esi = Pop(c);  // 0001696E pop esi
        return Ret(c);  // 0001696F ret
    }
    c.esi = R32(c.esp + 0x8u);  // 00016970 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 00016974 push 0x00
    c.ecx = c.esi;  // 00016976 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x0001697D);  // 00016978 call 0x0011D5D0
    c.eax = c.esi;  // 0001697D mov eax, esi
    c.esi = Pop(c);  // 0001697F pop esi
    return Ret(c);  // 00016980 ret
}

// StringTable_GetString: the script string of entry N of the table at 0x95c228, or the empty string for -1 or an empty entry (returned in the first argument)
void StringTable_GetString(X86Context& c) {
    uint32_t flags_a = 0;
    c.ecx = R32(c.esp + 0x8u);  // 000169C0 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx * 4 + 0x95C228u);  // 000169C4 mov eax, [ecx*4+0x95C228]
    flags_a = c.eax;  // 000169CB test eax, eax
    Push(c, c.esi);  // 000169CD push esi
    if (flags_a != 0) {  // 000169CE jz 0x000169E5
        // cmp ecx, 0xFFFFFFFF
        if (c.ecx == 0xFFFFFFFFu) {  // 000169D3 jz 0x000169E5
            c.esi = R32(c.esp + 0x8u);  // 000169E5 mov esi, [esp+0x08]
            Push(c, 0x0u);  // 000169E9 push 0x00
            c.ecx = c.esi;  // 000169EB mov ecx, esi
            CallAt(c, 0x0011D5D0, 0x000169F2);  // 000169ED call 0x0011D5D0
            c.eax = c.esi;  // 000169F2 mov eax, esi
            c.esi = Pop(c);  // 000169F4 pop esi
            return Ret(c);  // 000169F5 ret
        }
        c.esi = R32(c.esp + 0x8u);  // 000169D5 mov esi, [esp+0x08]
        Push(c, c.eax);  // 000169D9 push eax
        c.ecx = c.esi;  // 000169DA mov ecx, esi
        CallAt(c, 0x0011D5E0, 0x000169E1);  // 000169DC call 0x0011D5E0
        c.eax = c.esi;  // 000169E1 mov eax, esi
        c.esi = Pop(c);  // 000169E3 pop esi
        return Ret(c);  // 000169E4 ret
    }
    c.esi = R32(c.esp + 0x8u);  // 000169E5 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 000169E9 push 0x00
    c.ecx = c.esi;  // 000169EB mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x000169F2);  // 000169ED call 0x0011D5D0
    c.eax = c.esi;  // 000169F2 mov eax, esi
    c.esi = Pop(c);  // 000169F4 pop esi
    return Ret(c);  // 000169F5 ret
}

// ObjList_EraseRange: the nodes from the first argument up to the second unlinked in turn, the object of each (node-4) deleted through its vtable (delete flag 1)
void ObjList_EraseRange(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.ebx);  // 0001B580 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0001B581 mov ebx, [esp+0x14]
    Push(c, c.esi);  // 0001B585 push esi
    c.esi = R32(c.esp + 0x10u);  // 0001B586 mov esi, [esp+0x10]
    flags_a = c.esi; flags_b = c.ebx;  // 0001B58A cmp esi, ebx
    Push(c, c.edi);  // 0001B58C push edi
    c.edi = R32(c.esp + 0x10u);  // 0001B58D mov edi, [esp+0x10]
    if (flags_a != flags_b) {  // 0001B591 jz 0x0001B5B4
        do {
            flags_a = c.esi; flags_b = c.esi;  // 0001B593 test esi, esi
            c.eax = c.edi;  // 0001B595 mov eax, edi
            c.ecx = c.esi;  // 0001B597 mov ecx, esi
            if (int32_t((flags_a & flags_b)) != 0) {  // 0001B599 jz 0x0001B59F
                c.edi = c.esi;  // 0001B59B mov edi, esi
                c.esi = R32(c.esi);  // 0001B59D mov esi, [esi]
            }
            W32(c.esp + 0x14u, c.ecx);  // 0001B59F mov [esp+0x14], ecx
            c.ecx = c.eax - 0x4u;  // 0001B5A3 lea ecx, [eax-0x04]
            // test ecx, ecx
            if (c.ecx != 0) {  // 0001B5A8 jz 0x0001B5B0
                c.eax = R32(c.ecx);  // 0001B5AA mov eax, [ecx]
                Push(c, 0x1u);  // 0001B5AC push 0x01
                CallAt(c, R32(c.eax), 0x0001B5B0);  // 0001B5AE call [eax]
            }
            // cmp esi, ebx
        } while (c.esi != c.ebx);  // 0001B5B2 jnz 0x0001B593
    }
    c.edi = Pop(c);  // 0001B5B4 pop edi
    c.esi = Pop(c);  // 0001B5B5 pop esi
    c.ebx = Pop(c);  // 0001B5B6 pop ebx
    return Ret(c);  // 0001B5B7 ret
}

// NodeList_EraseRange: the nodes from the first argument up to the second unlinked in turn, the object at +0x10 of each deleted through its vtable and the node freed to the pool at 0x95f56c
void NodeList_EraseRange(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x10u);  // 0001B5C0 mov eax, [esp+0x10]
    Push(c, c.ebx);  // 0001B5C4 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0001B5C5 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0001B5C9 push esi
    c.esi = R32(c.esp + 0x10u);  // 0001B5CA mov esi, [esp+0x10]
    // cmp esi, eax
    if (c.esi != c.eax) {  // 0001B5D0 jz 0x0001B60E
        Push(c, c.edi);  // 0001B5D2 push edi
        do {
            flags_a = c.esi;  // 0001B5D3 test esi, esi
            c.edi = c.ebx;  // 0001B5D5 mov edi, ebx
            c.eax = c.esi;  // 0001B5D7 mov eax, esi
            if (flags_a != 0) {  // 0001B5D9 jz 0x0001B5DF
                c.ebx = c.esi;  // 0001B5DB mov ebx, esi
                c.esi = R32(c.esi);  // 0001B5DD mov esi, [esi]
            }
            flags_a = c.edi;  // 0001B5DF test edi, edi
            W32(c.esp + 0x14u, c.eax);  // 0001B5E1 mov [esp+0x14], eax
            if (flags_a != 0) {  // 0001B5E5 jz 0x0001B607
                c.ecx = R32(c.edi + 0x10u);  // 0001B5E7 mov ecx, [edi+0x10]
                // test ecx, ecx
                if (c.ecx != 0) {  // 0001B5EC jz 0x0001B5F4
                    c.eax = R32(c.ecx);  // 0001B5EE mov eax, [ecx]
                    Push(c, 0x1u);  // 0001B5F0 push 0x01
                    CallAt(c, R32(c.eax), 0x0001B5F4);  // 0001B5F2 call [eax]
                }
                c.ecx = R32(0x95F56Cu);  // 0001B5F4 mov ecx, [0x0095F56C]
                Push(c, c.edi);  // 0001B5FA push edi
                W32(c.edi + 0x10u, 0x0u);  // 0001B5FB mov dword ptr [edi+0x10], 0x00
                CallAt(c, 0x00044910, 0x0001B607);  // 0001B602 call 0x00044910
            }
            // cmp esi, [esp+0x1C]
        } while (c.esi != R32(c.esp + 0x1Cu));  // 0001B60B jnz 0x0001B5D3
        c.edi = Pop(c);  // 0001B60D pop edi
    }
    c.esi = Pop(c);  // 0001B60E pop esi
    c.ebx = Pop(c);  // 0001B60F pop ebx
    return Ret(c);  // 0001B610 ret
}

// List_InsertThunk: ecx, edx and the two arguments passed on to 0x1b880 (ret 8)
void List_InsertThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0001B620 mov eax, [esp+0x08]
    Push(c, c.eax);  // 0001B624 push eax
    Push(c, c.ecx);  // 0001B625 push ecx
    Push(c, c.edx);  // 0001B626 push edx
    c.edx = R32(c.esp + 0x14u);  // 0001B627 mov edx, [esp+0x14]
    CallAt(c, 0x0001B880, 0x0001B630);  // 0001B62B call 0x0001B880
    c.esp = c.esp + 0xCu;  // 0001B630 add esp, 0x0C
    return Ret(c, 0x8);  // 0001B633 ret 0x08
}

// TreeNode_DeletingDtor: the child at +0x38 destroyed (through this function) and the node freed to the pool at 0x95f568 when bit 0 of the argument is set (ret 4)
void TreeNode_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0001EC10 push esi
    c.esi = c.ecx;  // 0001EC11 mov esi, ecx
    c.ecx = R32(c.esi + 0x38u);  // 0001EC13 mov ecx, [esi+0x38]
    // test ecx, ecx
    if (c.ecx != 0) {  // 0001EC18 jz 0x0001EC21
        Push(c, 0x1u);  // 0001EC1A push 0x01
        CallAt(c, 0x0001EC10, 0x0001EC21);  // 0001EC1C call 0x0001EC10
    }
    // test byte ptr [esp+0x08], 0x01
    if (int8_t((uint32_t(R8(c.esp + 0x8u)) & 0x1u)) != 0) {  // 0001EC26 jz 0x0001EC34
        c.ecx = R32(0x95F568u);  // 0001EC28 mov ecx, [0x0095F568]
        Push(c, c.esi);  // 0001EC2E push esi
        CallAt(c, 0x00044910, 0x0001EC34);  // 0001EC2F call 0x00044910
    }
    c.eax = c.esi;  // 0001EC34 mov eax, esi
    c.esi = Pop(c);  // 0001EC36 pop esi
    return Ret(c, 0x4);  // 0001EC37 ret 0x04
}

// PoolObject837624_DeletingDtor: an object with vtable 0x837624 destroyed: +4 cleared and the memory freed to the pool at 0x95f5cc when bit 0 of the argument is set (ret 4)
void PoolObject837624_DeletingDtor(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    flags_a = uint32_t(R8(c.esp + 0x4u)); flags_b = 0x1u;  // 000242F0 test byte ptr [esp+0x04], 0x01
    Push(c, c.esi);  // 000242F5 push esi
    c.esi = c.ecx;  // 000242F6 mov esi, ecx
    W32(c.esi, 0x837624u);  // 000242F8 mov dword ptr [esi], 0x837624
    W32(c.esi + 0x4u, 0x0u);  // 000242FE mov dword ptr [esi+0x04], 0x00
    if (int8_t((flags_a & flags_b)) != 0) {  // 00024305 jz 0x00024313
        c.ecx = R32(0x95F5CCu);  // 00024307 mov ecx, [0x0095F5CC]
        Push(c, c.esi);  // 0002430D push esi
        CallAt(c, 0x00044910, 0x00024313);  // 0002430E call 0x00044910
    }
    c.eax = c.esi;  // 00024313 mov eax, esi
    c.esi = Pop(c);  // 00024315 pop esi
    return Ret(c, 0x4);  // 00024316 ret 0x04
}

// std_list_IncSize_4: a std::list's size (+8, list in edx) grown by ecx, the length_error "list<T> too long" thrown past 0x1fffffff elements
void std_list_IncSize_4(X86Context& c) {
    c.eax = R32(c.edx + 0x8u);  // 00028B40 mov eax, [edx+0x08]
    c.esp = c.esp - 0x44u;  // 00028B43 sub esp, 0x44
    Push(c, c.esi);  // 00028B46 push esi
    c.esi = 0x1FFFFFFFu;  // 00028B47 mov esi, 0x1FFFFFFF
    c.esi = c.esi - c.eax;  // 00028B4C sub esi, eax
    // cmp esi, ecx
    if (c.esi < c.ecx) {  // 00028B50 jnb 0x00028BBC
        Push(c, c.ebx);  // 00028B52 push ebx
        Push(c, 0x10u);  // 00028B53 push 0x10
        c.ebx = 0u;  // 00028B55 xor ebx, ebx
        c.esi = 0xFu;  // 00028B57 mov esi, 0x0F
        Push(c, 0x831848u);  // 00028B5C push 0x831848
        c.ecx = c.esp + 0x10u;  // 00028B61 lea ecx, [esp+0x10]
        W32(c.esp + 0x28u, c.esi);  // 00028B65 mov [esp+0x28], esi
        W32(c.esp + 0x24u, c.ebx);  // 00028B69 mov [esp+0x24], ebx
        W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 00028B6D mov [esp+0x14], bl
        CallAt(c, 0x00015920, 0x00028B76);  // 00028B71 call 0x00015920
        c.ecx = c.esp + 0x24u;  // 00028B76 lea ecx, [esp+0x24]
        CallAt(c, 0x001EF700, 0x00028B7F);  // 00028B7A call 0x001EF700
        Push(c, 0xFFFFFFFFu);  // 00028B7F push 0xFFFFFFFF
        Push(c, c.ebx);  // 00028B81 push ebx
        c.eax = c.esp + 0x10u;  // 00028B82 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00028B86 push eax
        c.ecx = c.esp + 0x3Cu;  // 00028B87 lea ecx, [esp+0x3C]
        W32(c.esp + 0x30u, 0x7F6748u);  // 00028B8B mov dword ptr [esp+0x30], 0x7F6748
        W32(c.esp + 0x54u, c.esi);  // 00028B93 mov [esp+0x54], esi
        W32(c.esp + 0x50u, c.ebx);  // 00028B97 mov [esp+0x50], ebx
        W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00028B9B mov [esp+0x40], bl
        CallAt(c, 0x00014CE0, 0x00028BA4);  // 00028B9F call 0x00014CE0
        Push(c, 0x895AF4u);  // 00028BA4 push 0x895AF4
        c.ecx = c.esp + 0x28u;  // 00028BA9 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00028BAD push ecx
        W32(c.esp + 0x2Cu, 0x7F7784u);  // 00028BAE mov dword ptr [esp+0x2C], 0x7F7784
        CallAt(c, 0x001F2302, 0x00028BBB);  // 00028BB6 call 0x001F2302
        c.ebx = Pop(c);  // 00028BBB pop ebx
    }
    c.eax = c.eax + c.ecx;  // 00028BBC add eax, ecx
    W32(c.edx + 0x8u, c.eax);  // 00028BBE mov [edx+0x08], eax
    c.esi = Pop(c);  // 00028BC1 pop esi
    c.esp = c.esp + 0x44u;  // 00028BC2 add esp, 0x44
    return Ret(c);  // 00028BC5 ret
}

// PhysPool5_Init: five entries of 0x220 bytes from the block at +0xac8 handed out in order, the count cleared
void PhysPool5_Init(X86Context& c) {
    c.ecx = 0u;  // 0002B8C0 xor ecx, ecx
    W32(c.eax + 0xAB4u, c.ecx);  // 0002B8C2 mov [eax+0xAB4], ecx
    c.edx = R32(c.eax + 0xAC8u);  // 0002B8C8 mov edx, [eax+0xAC8]
    W32(c.eax + 0xAA0u, c.edx);  // 0002B8CE mov [eax+0xAA0], edx
    W32(c.eax + 0xAB8u, 0x1u);  // 0002B8D4 mov dword ptr [eax+0xAB8], 0x01
    c.edx = R32(c.eax + 0xAC8u);  // 0002B8DE mov edx, [eax+0xAC8]
    c.edx = c.edx + 0x220u;  // 0002B8E4 add edx, 0x220
    W32(c.eax + 0xAA4u, c.edx);  // 0002B8EA mov [eax+0xAA4], edx
    W32(c.eax + 0xABCu, 0x2u);  // 0002B8F0 mov dword ptr [eax+0xABC], 0x02
    c.edx = R32(c.eax + 0xAC8u);  // 0002B8FA mov edx, [eax+0xAC8]
    c.edx = c.edx + 0x440u;  // 0002B900 add edx, 0x440
    W32(c.eax + 0xAA8u, c.edx);  // 0002B906 mov [eax+0xAA8], edx
    W32(c.eax + 0xAC0u, 0x3u);  // 0002B90C mov dword ptr [eax+0xAC0], 0x03
    c.edx = R32(c.eax + 0xAC8u);  // 0002B916 mov edx, [eax+0xAC8]
    c.edx = c.edx + 0x660u;  // 0002B91C add edx, 0x660
    W32(c.eax + 0xAACu, c.edx);  // 0002B922 mov [eax+0xAAC], edx
    W32(c.eax + 0xAC4u, 0x4u);  // 0002B928 mov dword ptr [eax+0xAC4], 0x04
    c.edx = R32(c.eax + 0xAC8u);  // 0002B932 mov edx, [eax+0xAC8]
    c.edx = c.edx + 0x880u;  // 0002B938 add edx, 0x880
    W32(c.eax + 0xAB0u, c.edx);  // 0002B93E mov [eax+0xAB0], edx
    W32(c.eax + 0xACCu, c.ecx);  // 0002B944 mov [eax+0xACC], ecx
    return Ret(c);  // 0002B94A ret
}

// Mem_GetPhysicalPoolEnd: the end of the physical pool, the pools made first when it is still 0
void Mem_GetPhysicalPoolEnd(X86Context& c) {
    c.eax = R32(0x901AF4u);  // 00044040 mov eax, [0x00901AF4]
    // test eax, eax
    if (c.eax == 0) {  // 00044047 jnz 0x00044053
        CallAt(c, 0x00043FB0, 0x0004404E);  // 00044049 call 0x00043FB0
        c.eax = R32(0x901AF4u);  // 0004404E mov eax, [0x00901AF4]
    }
    return Ret(c);  // 00044053 ret
}

// Mem_GetPhysicalPoolStart: the start of the physical pool, the pools made first when it is still 0
void Mem_GetPhysicalPoolStart(X86Context& c) {
    c.eax = R32(0x901AF0u);  // 00044060 mov eax, [0x00901AF0]
    // test eax, eax
    if (c.eax == 0) {  // 00044067 jnz 0x00044073
        CallAt(c, 0x00043FB0, 0x0004406E);  // 00044069 call 0x00043FB0
        c.eax = R32(0x901AF0u);  // 0004406E mov eax, [0x00901AF0]
    }
    return Ret(c);  // 00044073 ret
}

// Mem_GetDebugPoolStart: the debug pool word (0x901afc), the pools made first when it is still 0
void Mem_GetDebugPoolStart(X86Context& c) {
    c.eax = R32(0x901AFCu);  // 000440A0 mov eax, [0x00901AFC]
    // test eax, eax
    if (c.eax == 0) {  // 000440A7 jnz 0x000440B3
        CallAt(c, 0x00043FB0, 0x000440AE);  // 000440A9 call 0x00043FB0
        c.eax = R32(0x901AFCu);  // 000440AE mov eax, [0x00901AFC]
    }
    return Ret(c);  // 000440B3 ret
}

// Mem_GetWCPoolEnd: the end of the write-combined pool, the pools made first when it is still 0
void Mem_GetWCPoolEnd(X86Context& c) {
    c.eax = R32(0x901B0Cu);  // 000440C0 mov eax, [0x00901B0C]
    // test eax, eax
    if (c.eax == 0) {  // 000440C7 jnz 0x000440D3
        CallAt(c, 0x00043FB0, 0x000440CE);  // 000440C9 call 0x00043FB0
        c.eax = R32(0x901B0Cu);  // 000440CE mov eax, [0x00901B0C]
    }
    return Ret(c);  // 000440D3 ret
}

// Mem_GetWCPoolStart: the start of the write-combined pool, the pools made first when it is still 0
void Mem_GetWCPoolStart(X86Context& c) {
    c.eax = R32(0x901B08u);  // 000440E0 mov eax, [0x00901B08]
    // test eax, eax
    if (c.eax == 0) {  // 000440E7 jnz 0x000440F3
        CallAt(c, 0x00043FB0, 0x000440EE);  // 000440E9 call 0x00043FB0
        c.eax = R32(0x901B08u);  // 000440EE mov eax, [0x00901B08]
    }
    return Ret(c);  // 000440F3 ret
}

// PtrList_AllHave24: true when every entry of the counted pointer list (ecx) has a non-zero word at +0x24
void PtrList_AllHave24(X86Context& c) {
    uint32_t flags_a = 0;
    c.edx = R32(c.ecx);  // 000445D0 mov edx, [ecx]
    Push(c, c.esi);  // 000445D2 push esi
    c.eax = 0u;  // 000445D3 xor eax, eax
    flags_a = c.edx;  // 000445D5 test edx, edx
    Push(c, c.edi);  // 000445D7 push edi
    if (int32_t(flags_a) > 0) {  // 000445D8 jle 0x000445F1
        c.ecx = c.ecx + 0x4u;  // 000445DA add ecx, 0x04
        // lea ecx, [ecx]: no change
        do {
            c.esi = R32(c.ecx);  // 000445E0 mov esi, [ecx]
            c.edi = R32(c.esi + 0x24u);  // 000445E2 mov edi, [esi+0x24]
            // test edi, edi
            if (c.edi != 0) {  // 000445E7 jnz 0x000445F6
                c.edi = Pop(c);  // 000445F6 pop edi
                SetLow8(c.eax, (0u));  // 000445F7 xor al, al
                c.esi = Pop(c);  // 000445F9 pop esi
                return Ret(c);  // 000445FA ret
            }
            c.eax = c.eax + 1u;  // 000445E9 inc eax
            c.ecx = c.ecx + 0x4u;  // 000445EA add ecx, 0x04
            // cmp eax, edx
        } while (int32_t(c.eax) < int32_t(c.edx));  // 000445EF jl 0x000445E0
    }
    c.edi = Pop(c);  // 000445F1 pop edi
    SetLow8(c.eax, 0x1u);  // 000445F2 mov al, 0x01
    c.esi = Pop(c);  // 000445F4 pop esi
    return Ret(c);  // 000445F5 ret
    c.edi = Pop(c);  // 000445F6 pop edi
    SetLow8(c.eax, (0u));  // 000445F7 xor al, al
    c.esi = Pop(c);  // 000445F9 pop esi
    return Ret(c);  // 000445FA ret
}

// SmallHeap_InitPool: a fixed-size pool: element size, count, block, tag and owner kept, the block allocated (0x42c50) and every element put on the free list (ret 0x10)
void SmallHeap_InitPool(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x8u);  // 00044620 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x10u);  // 00044624 mov edx, [esp+0x10]
    Push(c, c.ebx);  // 00044628 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00044629 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 0004462D push ebp
    Push(c, c.esi);  // 0004462E push esi
    Push(c, c.edi);  // 0004462F push edi
    c.esi = c.ecx;  // 00044630 mov esi, ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00044632 mov ecx, [esp+0x1C]
    c.edi = c.ebx;  // 00044636 mov edi, ebx
    c.edi = uint32_t(int32_t(c.edi) * int32_t(c.eax));  // 00044638 imul edi, eax
    c.ebp = 0u;  // 0004463B xor ebp, ebp
    W32(c.esi + 0x4u, c.eax);  // 0004463D mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 00044640 mov [esi+0x08], eax
    W32(c.esi + 0x10u, c.edx);  // 00044643 mov [esi+0x10], edx
    W32(c.esi, c.ebx);  // 00044646 mov [esi], ebx
    W32(c.esi + 0xCu, c.ecx);  // 00044648 mov [esi+0x0C], ecx
    W32(c.esi + 0x14u, c.ebp);  // 0004464B mov [esi+0x14], ebp
    W32(c.esi + 0x18u, c.ebp);  // 0004464E mov [esi+0x18], ebp
    W32(c.esi + 0x20u, c.ebp);  // 00044651 mov [esi+0x20], ebp
    W32(c.esi + 0x24u, c.ebp);  // 00044654 mov [esi+0x24], ebp
    c.eax = R32(c.esi + 0x10u);  // 00044657 mov eax, [esi+0x10]
    Push(c, c.edi);  // 0004465A push edi
    Push(c, c.eax);  // 0004465B push eax
    CallAt(c, 0x00042C50, 0x00044661);  // 0004465C call 0x00042C50
    c.ecx = c.eax + c.edi * 1;  // 00044661 lea ecx, [eax+edi*1]
    W32(c.esi + 0x1Cu, c.ecx);  // 00044664 mov [esi+0x1C], ecx
    c.ecx = R32(c.esi + 0x4u);  // 00044667 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x8u;  // 0004466A add esp, 0x08
    c.ecx = c.ecx - 1u; flags_a = c.ecx;  // 0004466D dec ecx
    W32(c.esi + 0x18u, c.eax);  // 0004466E mov [esi+0x18], eax
    if (int32_t(flags_a) >= 0) {  // 00044671 js 0x0004469E
        c.edx = c.ecx + 0x1u;  // 00044673 lea edx, [ecx+0x01]
        do {
            // cmp eax, ebp
            if (c.eax != c.ebp) {  // 00044678 jz 0x0004468C
                SetLow16(c.ecx, uint32_t(R16(c.esi + 0xCu)));  // 0004467A mov cx, [esi+0x0C]
                W16(c.eax, uint16_t((c.ecx & 0xFFFF)));  // 0004467E mov [eax], cx
                W16(c.eax + 0x2u, uint16_t((c.ebp & 0xFFFF)));  // 00044681 mov [eax+0x02], bp
                W32(c.eax + 0x4u, c.ebp);  // 00044685 mov [eax+0x04], ebp
                c.ecx = c.eax;  // 00044688 mov ecx, eax
            } else {
                c.ecx = 0u;  // 0004468C xor ecx, ecx
            }
            c.edi = R32(c.esi + 0x24u);  // 0004468E mov edi, [esi+0x24]
            c.ecx = c.ecx + 0x4u;  // 00044691 add ecx, 0x04
            c.eax = c.eax + c.ebx;  // 00044694 add eax, ebx
            c.edx = c.edx - 1u; flags_a = c.edx;  // 00044696 dec edx
            W32(c.ecx, c.edi);  // 00044697 mov [ecx], edi
            W32(c.esi + 0x24u, c.ecx);  // 00044699 mov [esi+0x24], ecx
        } while (flags_a != 0);  // 0004469C jnz 0x00044676
    }
    c.edi = Pop(c);  // 0004469E pop edi
    c.eax = c.esi;  // 0004469F mov eax, esi
    c.esi = Pop(c);  // 000446A1 pop esi
    c.ebp = Pop(c);  // 000446A2 pop ebp
    c.ebx = Pop(c);  // 000446A3 pop ebx
    return Ret(c, 0x10);  // 000446A4 ret 0x10
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(000151F0) { std_list_IncSize_36(ctx); }
DECOMP_FUNC(00016090) { Handle_GetNameString38(ctx); }
DECOMP_FUNC(000168D0) { Handle_GetNameString28(ctx); }
DECOMP_FUNC(000169C0) { StringTable_GetString(ctx); }
DECOMP_FUNC(0001B580) { ObjList_EraseRange(ctx); }
DECOMP_FUNC(0001B5C0) { NodeList_EraseRange(ctx); }
DECOMP_FUNC(0001B620) { List_InsertThunk(ctx); }
DECOMP_FUNC(0001EC10) { TreeNode_DeletingDtor(ctx); }
DECOMP_FUNC(000242F0) { PoolObject837624_DeletingDtor(ctx); }
DECOMP_FUNC(00028B40) { std_list_IncSize_4(ctx); }
DECOMP_FUNC(0002B8C0) { PhysPool5_Init(ctx); }
DECOMP_FUNC(00044040) { Mem_GetPhysicalPoolEnd(ctx); }
DECOMP_FUNC(00044060) { Mem_GetPhysicalPoolStart(ctx); }
DECOMP_FUNC(000440A0) { Mem_GetDebugPoolStart(ctx); }
DECOMP_FUNC(000440C0) { Mem_GetWCPoolEnd(ctx); }
DECOMP_FUNC(000440E0) { Mem_GetWCPoolStart(ctx); }
DECOMP_FUNC(000445D0) { PtrList_AllHave24(ctx); }
DECOMP_FUNC(00044620) { SmallHeap_InitPool(ctx); }

// ---- from eng_small2.cpp ----
// Small engine functions, second batch: handle lookups, the heap, renderer resources (vertex buffers, textures,
// render targets, meshes, shader lists), resource release passes and effect pools.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// Handle_GetVec44: the vector at +0x44 of the object a 16-bit handle names (pool 0x95f4f4: block handle>>9, slot handle&0x1ff of 0x80 bytes), through the hook at 0x8d20e8 when one is set; the zero vector (0x922eb8) for a null or bad handle (returned in the first argument)
void Handle_GetVec44(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x8u);  // 00016450 mov edx, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 00016454 sub esp, 0x0C
    ua = (c.edx & 0xFFFF);
    Push(c, c.esi);  // 0001645A push esi
    if (ua == 0) goto loc_00016510;  // 0001645B jz 0x00016510
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_00016510;  // 00016466 jz 0x00016510
    c.ecx = R32(0x95F4F4u);  // 0001646C mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 00016472 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 00016474 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 00016477 shr ax, 0x09
    c.eax = c.eax - 1u;  // 0001647B dec eax
    c.eax = (c.eax & 0xFFFF);  // 0001647C movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 0001647F mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_00016510;  // 00016485 jz 0x00016510
    c.esi = R32(c.ecx + 0x10u);  // 0001648B mov esi, [ecx+0x10]
    c.eax = c.edx;  // 0001648E mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 00016490 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 00016495 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 00016498 add eax, esi
    if (c.eax == 0) goto loc_00016510;  // 0001649A jz 0x00016510
    if (c.edx == 0xFFFFFFFFu) goto loc_00016510;  // 0001649F jz 0x00016510
    c.ecx = R32(0x8D20E8u);  // 000164A1 mov ecx, [0x008D20E8]
    if (c.ecx != 0) {  // 000164A9 jz 0x000164F1
        LoadSS(c, 0, R32(0x922EB8u));  // 000164AB movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x4u;  // 000164B3 lea edx, [esp+0x04]
        Push(c, c.edx);  // 000164B7 push edx
        Push(c, 0x44u);  // 000164B8 push 0x44
        Push(c, c.eax);  // 000164BA push eax
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000164BB movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000164C1 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000164C7 movss [esp+0x18], xmm0
        CallAt(c, c.ecx, 0x000164CF);  // 000164CD call ecx
        c.eax = R32(c.esp + 0x20u);  // 000164CF mov eax, [esp+0x20]
        c.edx = R32(c.esp + 0x10u);  // 000164D3 mov edx, [esp+0x10]
        c.ecx = c.eax;  // 000164D7 mov ecx, eax
        W32(c.ecx, c.edx);  // 000164D9 mov [ecx], edx
        c.edx = R32(c.esp + 0x14u);  // 000164DB mov edx, [esp+0x14]
        W32(c.ecx + 0x4u, c.edx);  // 000164DF mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x18u);  // 000164E2 mov edx, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 000164E6 add esp, 0x0C
        W32(c.ecx + 0x8u, c.edx);  // 000164E9 mov [ecx+0x08], edx
        c.esi = Pop(c);  // 000164EC pop esi
        c.esp = c.esp + 0xCu;  // 000164ED add esp, 0x0C
        return Ret(c);  // 000164F0 ret
    }
    c.esi = R32(c.eax + 0x44u);  // 000164F1 mov esi, [eax+0x44]
    c.ecx = c.eax + 0x44u;  // 000164F4 lea ecx, [eax+0x44]
    c.eax = R32(c.esp + 0x14u);  // 000164F7 mov eax, [esp+0x14]
    c.edx = c.eax;  // 000164FB mov edx, eax
    W32(c.edx, c.esi);  // 000164FD mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 000164FF mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00016502 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00016505 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00016508 mov [edx+0x08], ecx
    c.esi = Pop(c);  // 0001650B pop esi
    c.esp = c.esp + 0xCu;  // 0001650C add esp, 0x0C
    return Ret(c);  // 0001650F ret
loc_00016510:
    c.eax = R32(c.esp + 0x14u);  // 00016510 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 00016514 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 0001651C movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00016520 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00016525 movss [eax+0x08], xmm0
    c.esi = Pop(c);  // 0001652A pop esi
    c.esp = c.esp + 0xCu;  // 0001652B add esp, 0x0C
    return Ret(c);  // 0001652E ret
}

// Handle_GetVec50: the same for the vector at +0x50 (hook 0x8d2168)
void Handle_GetVec50(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x8u);  // 000165B0 mov edx, [esp+0x08]
    c.esp = c.esp - 0xCu;  // 000165B4 sub esp, 0x0C
    ua = (c.edx & 0xFFFF);
    Push(c, c.esi);  // 000165BA push esi
    if (ua == 0) goto loc_00016670;  // 000165BB jz 0x00016670
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_00016670;  // 000165C6 jz 0x00016670
    c.ecx = R32(0x95F4F4u);  // 000165CC mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 000165D2 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 000165D4 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 000165D7 shr ax, 0x09
    c.eax = c.eax - 1u;  // 000165DB dec eax
    c.eax = (c.eax & 0xFFFF);  // 000165DC movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 000165DF mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_00016670;  // 000165E5 jz 0x00016670
    c.esi = R32(c.ecx + 0x10u);  // 000165EB mov esi, [ecx+0x10]
    c.eax = c.edx;  // 000165EE mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 000165F0 and eax, 0x1FF
    c.eax = c.eax << 7u;  // 000165F5 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 000165F8 add eax, esi
    if (c.eax == 0) goto loc_00016670;  // 000165FA jz 0x00016670
    if (c.edx == 0xFFFFFFFFu) goto loc_00016670;  // 000165FF jz 0x00016670
    c.ecx = R32(0x8D2168u);  // 00016601 mov ecx, [0x008D2168]
    if (c.ecx != 0) {  // 00016609 jz 0x00016651
        LoadSS(c, 0, R32(0x922EB8u));  // 0001660B movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x4u;  // 00016613 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00016617 push edx
        Push(c, 0x50u);  // 00016618 push 0x50
        Push(c, c.eax);  // 0001661A push eax
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0001661B movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00016621 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00016627 movss [esp+0x18], xmm0
        CallAt(c, c.ecx, 0x0001662F);  // 0001662D call ecx
        c.eax = R32(c.esp + 0x20u);  // 0001662F mov eax, [esp+0x20]
        c.edx = R32(c.esp + 0x10u);  // 00016633 mov edx, [esp+0x10]
        c.ecx = c.eax;  // 00016637 mov ecx, eax
        W32(c.ecx, c.edx);  // 00016639 mov [ecx], edx
        c.edx = R32(c.esp + 0x14u);  // 0001663B mov edx, [esp+0x14]
        W32(c.ecx + 0x4u, c.edx);  // 0001663F mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x18u);  // 00016642 mov edx, [esp+0x18]
        c.esp = c.esp + 0xCu;  // 00016646 add esp, 0x0C
        W32(c.ecx + 0x8u, c.edx);  // 00016649 mov [ecx+0x08], edx
        c.esi = Pop(c);  // 0001664C pop esi
        c.esp = c.esp + 0xCu;  // 0001664D add esp, 0x0C
        return Ret(c);  // 00016650 ret
    }
    c.esi = R32(c.eax + 0x50u);  // 00016651 mov esi, [eax+0x50]
    c.ecx = c.eax + 0x50u;  // 00016654 lea ecx, [eax+0x50]
    c.eax = R32(c.esp + 0x14u);  // 00016657 mov eax, [esp+0x14]
    c.edx = c.eax;  // 0001665B mov edx, eax
    W32(c.edx, c.esi);  // 0001665D mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0001665F mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 00016662 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 00016665 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00016668 mov [edx+0x08], ecx
    c.esi = Pop(c);  // 0001666B pop esi
    c.esp = c.esp + 0xCu;  // 0001666C add esp, 0x0C
    return Ret(c);  // 0001666F ret
loc_00016670:
    c.eax = R32(c.esp + 0x14u);  // 00016670 mov eax, [esp+0x14]
    LoadSS(c, 0, R32(0x922EB8u));  // 00016674 movss xmm0, dword ptr [0x00922EB8]
    W32(c.eax, c.xmm[0].u[0]);  // 0001667C movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00016680 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00016685 movss [eax+0x08], xmm0
    c.esi = Pop(c);  // 0001668A pop esi
    c.esp = c.esp + 0xCu;  // 0001668B add esp, 0x0C
    return Ret(c);  // 0001668E ret
}

// Heap_Consolidate: each of the heap's bins (eax, 0x7f lists of free blocks) emptied and its blocks merged with their free neighbours into the free list; the heap's bins set up (0x42ea0) when it has not been
void Heap_Consolidate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_00042F00;
loc_00042EA0:
    c.edx = c.eax + 0x34u;  // 00042EA0 lea edx, [eax+0x34]
    Push(c, c.esi);  // 00042EA3 push esi
    c.ecx = c.edx;  // 00042EA4 mov ecx, edx
    c.esi = 0x7Fu;  // 00042EA6 mov esi, 0x7F
    goto loc_00042EB0;  // 00042EAB jmp 0x00042EB0
loc_00042EB0:
    W32(c.ecx + 0xCu, c.ecx);  // 00042EB0 mov [ecx+0x0C], ecx
    W32(c.ecx + 0x8u, c.ecx);  // 00042EB3 mov [ecx+0x08], ecx
    c.ecx = c.ecx + 0x8u;  // 00042EB6 add ecx, 0x08
    c.esi = c.esi - 1u;  // 00042EB9 dec esi
    if (c.esi != 0) goto loc_00042EB0;  // 00042EBA jnz 0x00042EB0
    c.ecx = 0u;  // 00042EBC xor ecx, ecx
    W32(c.eax + 0x448u, c.ecx);  // 00042EBE mov [eax+0x448], ecx
    W32(c.eax + 0x454u, c.ecx);  // 00042EC4 mov [eax+0x454], ecx
    c.ecx = 0x20000u;  // 00042ECA mov ecx, 0x20000
    W32(c.eax + 0x44Cu, c.ecx);  // 00042ECF mov [eax+0x44C], ecx
    W32(c.eax + 0x444u, c.ecx);  // 00042ED5 mov [eax+0x444], ecx
    c.ecx = R32(c.eax);  // 00042EDB mov ecx, [eax]
    c.ecx = c.ecx & 0x2u;  // 00042EDD and ecx, 0x02
    c.ecx = c.ecx | 0x49u;  // 00042EE0 or ecx, 0x49
    W32(c.eax, c.ecx);  // 00042EE3 mov [eax], ecx
    W32(c.eax + 0x2Cu, c.edx);  // 00042EE5 mov [eax+0x2C], edx
    W32(c.eax + 0x45Cu, 0x2000u);  // 00042EE8 mov dword ptr [eax+0x45C], 0x2000
    c.esi = Pop(c);  // 00042EF2 pop esi
    return Ret(c);  // 00042EF3 ret
loc_00042F00:
    c.esp = c.esp - 0xCu;  // 00042F00 sub esp, 0x0C
    Push(c, c.ebp);  // 00042F03 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00042F04 mov ebp, [esp+0x14]
    c.ecx = R32(c.ebp);  // 00042F08 mov ecx, [ebp]
    if (c.ecx == 0) goto loc_00042FE8;  // 00042F0D jz 0x00042FE8
    c.ecx = c.ecx | 0x1u;  // 00042F13 or ecx, 0x01
    W32(c.ebp, c.ecx);  // 00042F16 mov [ebp], ecx
    c.ecx = c.ecx >> 3u;  // 00042F19 shr ecx, 0x03
    c.eax = c.ebp + c.ecx * 4 - 0x4u;  // 00042F1C lea eax, [ebp+ecx*4-0x04]
    Push(c, c.ebx);  // 00042F20 push ebx
    W32(c.esp + 0xCu, c.eax);  // 00042F21 mov [esp+0x0C], eax
    c.eax = c.ebp + 0x4u;  // 00042F25 lea eax, [ebp+0x04]
    Push(c, c.esi);  // 00042F28 push esi
    W32(c.esp + 0xCu, c.eax);  // 00042F29 mov [esp+0x0C], eax
    Push(c, c.edi);  // 00042F2D push edi
    c.edi = c.edi;  // 00042F2E mov edi, edi
loc_00042F30:
    c.ecx = R32(c.eax);  // 00042F30 mov ecx, [eax]
    if (c.ecx == 0) goto loc_00042FCB;  // 00042F34 jz 0x00042FCB
    W32(c.eax, 0x0u);  // 00042F3A mov dword ptr [eax], 0x00
loc_00042F40:
    c.ebx = R32(c.ecx + 0x4u);  // 00042F40 mov ebx, [ecx+0x04]
    c.eax = R32(c.ecx + 0x8u);  // 00042F43 mov eax, [ecx+0x08]
    c.edx = c.ebx;  // 00042F46 mov edx, ebx
    c.edx = c.edx & 0xFFFFFFFEu;  // 00042F48 and edx, 0xFFFFFFFE
    c.esi = R32(c.edx + c.ecx * 1 + 0x4u);  // 00042F4B mov esi, [edx+ecx*1+0x04]
    c.edi = c.edx + c.ecx * 1;  // 00042F4F lea edi, [edx+ecx*1]
    c.esi = c.esi & 0xFFFFFFFCu;  // 00042F52 and esi, 0xFFFFFFFC
    if (((c.ebx & 0xFF) & 0x1u) == 0) {  // 00042F58 jnz 0x00042F70
        c.ebx = R32(c.ecx);  // 00042F5A mov ebx, [ecx]
        c.edx = c.edx + c.ebx;  // 00042F5C add edx, ebx
        c.ecx = c.ecx - c.ebx;  // 00042F5E sub ecx, ebx
        c.ebp = R32(c.ecx + 0xCu);  // 00042F60 mov ebp, [ecx+0x0C]
        c.ebx = R32(c.ecx + 0x8u);  // 00042F63 mov ebx, [ecx+0x08]
        W32(c.ebx + 0xCu, c.ebp);  // 00042F66 mov [ebx+0x0C], ebp
        W32(c.ebp + 0x8u, c.ebx);  // 00042F69 mov [ebp+0x08], ebx
        c.ebp = R32(c.esp + 0x20u);  // 00042F6C mov ebp, [esp+0x20]
    }
    if (c.edi != R32(c.ebp + 0x2Cu)) {  // 00042F73 jz 0x00042FB2
        c.ebx = R32(c.esi + c.edi * 1 + 0x4u);  // 00042F75 mov ebx, [esi+edi*1+0x04]
        c.ebx = c.ebx & 0x1u;  // 00042F79 and ebx, 0x01
        ua = c.ebx;
        W32(c.esp + 0x18u, c.ebx);  // 00042F7C mov [esp+0x18], ebx
        W32(c.edi + 0x4u, c.esi);  // 00042F80 mov [edi+0x04], esi
        if (ua == 0) {  // 00042F83 jnz 0x00042F93
            c.edx = c.edx + c.esi;  // 00042F85 add edx, esi
            c.esi = R32(c.edi + 0x8u);  // 00042F87 mov esi, [edi+0x08]
            c.edi = R32(c.edi + 0xCu);  // 00042F8A mov edi, [edi+0x0C]
            W32(c.esi + 0xCu, c.edi);  // 00042F8D mov [esi+0x0C], edi
            W32(c.edi + 0x8u, c.esi);  // 00042F90 mov [edi+0x08], esi
        }
        c.esi = R32(c.ebp + 0x3Cu);  // 00042F93 mov esi, [ebp+0x3C]
        c.edi = c.ebp + 0x34u;  // 00042F96 lea edi, [ebp+0x34]
        W32(c.edi + 0x8u, c.ecx);  // 00042F99 mov [edi+0x08], ecx
        W32(c.esi + 0xCu, c.ecx);  // 00042F9C mov [esi+0x0C], ecx
        c.ebx = c.edx;  // 00042F9F mov ebx, edx
        c.ebx = c.ebx | 0x1u;  // 00042FA1 or ebx, 0x01
        W32(c.ecx + 0x4u, c.ebx);  // 00042FA4 mov [ecx+0x04], ebx
        W32(c.ecx + 0xCu, c.edi);  // 00042FA7 mov [ecx+0x0C], edi
        W32(c.ecx + 0x8u, c.esi);  // 00042FAA mov [ecx+0x08], esi
        W32(c.edx + c.ecx * 1, c.edx);  // 00042FAD mov [edx+ecx*1], edx
        goto loc_00042FBD;  // 00042FB0 jmp 0x00042FBD
    }
    c.esi = c.esi + c.edx;  // 00042FB2 add esi, edx
    c.esi = c.esi | 0x1u;  // 00042FB4 or esi, 0x01
    W32(c.ecx + 0x4u, c.esi);  // 00042FB7 mov [ecx+0x04], esi
    W32(c.ebp + 0x2Cu, c.ecx);  // 00042FBA mov [ebp+0x2C], ecx
loc_00042FBD:
    ua = c.eax;
    c.ecx = c.eax;  // 00042FBF mov ecx, eax
    if (ua != 0) goto loc_00042F40;  // 00042FC1 jnz 0x00042F40
    c.eax = R32(c.esp + 0x10u);  // 00042FC7 mov eax, [esp+0x10]
loc_00042FCB:
    c.edx = R32(c.esp + 0x14u);  // 00042FCB mov edx, [esp+0x14]
    c.ecx = c.eax;  // 00042FCF mov ecx, eax
    c.eax = c.eax + 0x4u;  // 00042FD1 add eax, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x10u, c.eax);  // 00042FD6 mov [esp+0x10], eax
    if (ua != ub) goto loc_00042F30;  // 00042FDA jnz 0x00042F30
    c.edi = Pop(c);  // 00042FE0 pop edi
    c.esi = Pop(c);  // 00042FE1 pop esi
    c.ebx = Pop(c);  // 00042FE2 pop ebx
    c.ebp = Pop(c);  // 00042FE3 pop ebp
    c.esp = c.esp + 0xCu;  // 00042FE4 add esp, 0x0C
    return Ret(c);  // 00042FE7 ret
loc_00042FE8:
    c.eax = c.ebp;  // 00042FE8 mov eax, ebp
    c.ebp = Pop(c);  // 00042FEA pop ebp
    c.esp = c.esp + 0xCu;  // 00042FEB add esp, 0x0C
    goto loc_00042EA0;  // 00042FEE jmp 0x00042EA0
}

// Heap_FreeBlock: a block (the argument, header 8 bytes before) given back to the heap (0x42860): small ones to their bin, others merged with free neighbours into the free list, the heap consolidated (0x42f00) when the merged block passes the trim size
void Heap_FreeBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00043260 push ebp
    CallAt(c, 0x00042860, 0x00043266);  // 00043261 call 0x00042860
    c.ebp = c.eax;  // 00043266 mov ebp, eax
    c.eax = R32(c.esp + 0x8u);  // 00043268 mov eax, [esp+0x08]
    if (c.eax == 0) goto loc_00043331;  // 0004326E jz 0x00043331
    c.ecx = c.eax - 0x8u;  // 00043274 lea ecx, [eax-0x08]
    c.eax = R32(c.ecx + 0x4u);  // 00043277 mov eax, [ecx+0x04]
    c.edx = c.eax;  // 0004327A mov edx, eax
    Push(c, c.esi);  // 0004327C push esi
    c.esi = R32(c.ebp);  // 0004327D mov esi, [ebp]
    c.edx = c.edx & 0xFFFFFFFCu;  // 00043280 and edx, 0xFFFFFFFC
    if (c.edx <= c.esi) {  // 00043285 jnbe 0x0004329E
        c.esi = c.esi & 0xFFFFFFFEu;  // 00043287 and esi, 0xFFFFFFFE
        W32(c.ebp, c.esi);  // 0004328A mov [ebp], esi
        c.edx = c.edx >> 3u;  // 0004328D shr edx, 0x03
        c.eax = c.ebp + c.edx * 4 - 0x4u;  // 00043290 lea eax, [ebp+edx*4-0x04]
        c.edx = R32(c.eax);  // 00043294 mov edx, [eax]
        c.esi = Pop(c);  // 00043296 pop esi
        W32(c.ecx + 0x8u, c.edx);  // 00043297 mov [ecx+0x08], edx
        W32(c.eax, c.ecx);  // 0004329A mov [eax], ecx
        c.ebp = Pop(c);  // 0004329C pop ebp
        return Ret(c);  // 0004329D ret
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) goto loc_00043330;  // 000432A0 jnz 0x00043330
    c.esi = R32(c.edx + c.ecx * 1 + 0x4u);  // 000432A6 mov esi, [edx+ecx*1+0x04]
    Push(c, c.edi);  // 000432AA push edi
    c.edi = c.edx + c.ecx * 1;  // 000432AB lea edi, [edx+ecx*1]
    c.esi = c.esi & 0xFFFFFFFCu;  // 000432AE and esi, 0xFFFFFFFC
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 000432B3 jnz 0x000432C9
        c.eax = R32(c.ecx);  // 000432B5 mov eax, [ecx]
        c.edx = c.edx + c.eax;  // 000432B7 add edx, eax
        c.ecx = c.ecx - c.eax;  // 000432B9 sub ecx, eax
        c.eax = R32(c.ecx + 0x8u);  // 000432BB mov eax, [ecx+0x08]
        Push(c, c.ebx);  // 000432BE push ebx
        c.ebx = R32(c.ecx + 0xCu);  // 000432BF mov ebx, [ecx+0x0C]
        W32(c.eax + 0xCu, c.ebx);  // 000432C2 mov [eax+0x0C], ebx
        W32(c.ebx + 0x8u, c.eax);  // 000432C5 mov [ebx+0x08], eax
        c.ebx = Pop(c);  // 000432C8 pop ebx
    }
    if (c.edi != R32(c.ebp + 0x2Cu)) {  // 000432CC jz 0x0004330B
        c.eax = R32(c.esi + c.edi * 1 + 0x4u);  // 000432CE mov eax, [esi+edi*1+0x04]
        c.eax = c.eax & 0x1u;  // 000432D2 and eax, 0x01
        ua = c.eax;
        W32(c.esp + 0x10u, c.eax);  // 000432D5 mov [esp+0x10], eax
        W32(c.edi + 0x4u, c.esi);  // 000432D9 mov [edi+0x04], esi
        if (ua == 0) {  // 000432DC jnz 0x000432EC
            c.eax = R32(c.edi + 0x8u);  // 000432DE mov eax, [edi+0x08]
            c.edi = R32(c.edi + 0xCu);  // 000432E1 mov edi, [edi+0x0C]
            W32(c.eax + 0xCu, c.edi);  // 000432E4 mov [eax+0x0C], edi
            W32(c.edi + 0x8u, c.eax);  // 000432E7 mov [edi+0x08], eax
            c.edx = c.edx + c.esi;  // 000432EA add edx, esi
        }
        c.eax = R32(c.ebp + 0x3Cu);  // 000432EC mov eax, [ebp+0x3C]
        c.esi = c.ebp + 0x34u;  // 000432EF lea esi, [ebp+0x34]
        W32(c.ecx + 0x8u, c.eax);  // 000432F2 mov [ecx+0x08], eax
        W32(c.ecx + 0xCu, c.esi);  // 000432F5 mov [ecx+0x0C], esi
        W32(c.esi + 0x8u, c.ecx);  // 000432F8 mov [esi+0x08], ecx
        W32(c.eax + 0xCu, c.ecx);  // 000432FB mov [eax+0x0C], ecx
        c.eax = c.edx;  // 000432FE mov eax, edx
        c.eax = c.eax | 0x1u;  // 00043300 or eax, 0x01
        W32(c.ecx + 0x4u, c.eax);  // 00043303 mov [ecx+0x04], eax
        W32(c.edx + c.ecx * 1, c.edx);  // 00043306 mov [edx+ecx*1], edx
        goto loc_00043318;  // 00043309 jmp 0x00043318
    }
    c.edx = c.edx + c.esi;  // 0004330B add edx, esi
    c.eax = c.edx;  // 0004330D mov eax, edx
    c.eax = c.eax | 0x1u;  // 0004330F or eax, 0x01
    W32(c.ecx + 0x4u, c.eax);  // 00043312 mov [ecx+0x04], eax
    W32(c.ebp + 0x2Cu, c.ecx);  // 00043315 mov [ebp+0x2C], ecx
loc_00043318:
    ua = c.edx; ub = 0x10000u;
    c.edi = Pop(c);  // 0004331E pop edi
    if (ua < ub) goto loc_00043330;  // 0004331F jb 0x00043330
    if ((uint32_t(R8(c.ebp)) & 0x1u) != 0) goto loc_00043330;  // 00043325 jnz 0x00043330
    Push(c, c.ebp);  // 00043327 push ebp
    CallAt(c, 0x00042F00, 0x0004332D);  // 00043328 call 0x00042F00
    c.esp = c.esp + 0x4u;  // 0004332D add esp, 0x04
loc_00043330:
    c.esi = Pop(c);  // 00043330 pop esi
loc_00043331:
    c.ebp = Pop(c);  // 00043331 pop ebp
    return Ret(c);  // 00043332 ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(00016450) { Handle_GetVec44(ctx); }
DECOMP_FUNC(000165B0) { Handle_GetVec50(ctx); }
DECOMP_FUNC(00042F00) { Heap_Consolidate(ctx); }
DECOMP_FUNC(00043260) { Heap_FreeBlock(ctx); }

// ---- from eng_small5.cpp ----
// Small engine helpers (messages, parsing, keys, client, script, animation and text) in 0x2A0000-0x2F3FFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/eng_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// List_AppendPair (002A8CD0): edx at +0x10 and the argument at +0x19C of slot +0xC of the list at eax, then the
// count raised (ret 4) (in: EAX, EDX)
void List_AppendPair(X86Context& c) {
    c.ecx = R32(c.eax + 0xCu);
    W32(c.eax + c.ecx * 4 + 0x10u, c.edx);
    c.ecx = R32(c.eax + 0xCu);
    c.edx = R32(c.esp + 0x4u);
    W32(c.eax + c.ecx * 4 + 0x19Cu, c.edx);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) + 1u);
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A8CD0) { decomp::List_AppendPair(ctx); }

// ---- from g_scr_runtime.cpp ----
// The game's side of the script runtime: name hashes through the script interface, the script threads' handles,
// script memory (the small-block heap 0x0095f4a4 and the large heap 0x0095f4a0), the queued notifies without a
// handler and the team names.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// SmallHeap_Owns: whether the small-block heap holds block: one of its pools (count at +0, pool pointers from +4)
// spans it (the pool's first and last block at +0x18 and +0x1c, both included). The answer in al, the rest of eax the
// pool slot reached; ecx the last pool looked at, edx the block, as the game leaves them
uint32_t SmallHeap_Owns(uint32_t heap, uint32_t block) {
    X86Context& c = *t_ctx;
    const uint32_t count = at<uint32_t>(heap, 0);
    c.edx = count;
    uint32_t slot = heap + 4;
    const uint32_t end = heap + count * 4 + 4;
    if (slot == end) return slot & ~0xFFu;
    c.edx = block;
    for (; slot != end; slot += 4) {
        c.ecx = at<uint32_t>(slot, 0);
        if (block >= at<uint32_t>(c.ecx, 0x18) && block <= at<uint32_t>(c.ecx, 0x1C)) return (slot & ~0xFFu) | 1;
    }
    return slot & ~0xFFu;
}

// Heap_AllocFromHeap: size bytes at the alignment from the heap (thiscall): 0 when the heap's use (+0x488) would pass
// its limit (+0x484), else Heap_AllocAligned (0x00042af0) with the heap made current (Heap_SetCurrent 0x00042ca0)
// for the call and the previous one put back
uint32_t Heap_AllocFromHeap(uint32_t heap, uint32_t size, uint32_t align) {
    X86Context& c = *t_ctx;
    c.edx = at<uint32_t>(heap, 0x484);
    if (at<uint32_t>(heap, 0x488) + size > c.edx) return 0;
    const uint32_t previous = Call(0x00042CA0, {heap});
    const uint32_t block = Call(0x00042AF0, {align, size});
    Call(0x00042CA0, {previous});
    return block;
}

// SmallHeap_Alloc: a block of size bytes from the small-block heap (thiscall): unless nosmall, or the heap is closed
// (+0x39), the first pool (pointers from +4, their count at +0x24) whose block size (int16s from +0x28) fits and that
// has a free block (its count of free blocks +8, the free list +0x24) gives one (the free count less one, the most in
// use +0x14 raised to the blocks +4 less the free); else Z_Malloc (0x00042c50) unless +0x3a forbids it (0). The game
// keeps its place in the size list in nosmall's slot (arg1 here: that slot's address)
uint32_t SmallHeap_Alloc(uint32_t heap, uint32_t size, uint32_t arg1) {
    X86Context& c = *t_ctx;
    if (!at<uint8_t>(arg1, 0) && !at<uint8_t>(heap, 0x39) && int32_t(at<uint32_t>(heap, 0x24)) > 0) {
        uint32_t sizes = heap + 0x28;
        title_global<uint32_t>(arg1) = sizes;
        for (int32_t i = 0; i < int32_t(at<uint32_t>(heap, 0x24)); i++) {
            c.edx = uint32_t(int32_t(at<int16_t>(sizes, 0)));
            if (int32_t(uint16_t(size)) <= int32_t(c.edx)) {
                c.edx = at<uint32_t>(heap, 4 + uint32_t(i) * 4);
                if (at<uint32_t>(c.edx, 8) != 0 && at<uint32_t>(c.edx, 0x24) != 0) {
                    const uint32_t block = at<uint32_t>(c.edx, 0x24);
                    at<uint32_t>(c.edx, 0x24) = at<uint32_t>(block, 0);
                    const uint32_t result = block - 4;
                    const uint32_t free = at<uint32_t>(c.edx, 8) - 1;
                    at<uint32_t>(c.edx, 8) = free;
                    const uint32_t used = at<uint32_t>(c.edx, 4) - free;
                    const uint32_t most = at<uint32_t>(c.edx, 0x14);
                    at<uint32_t>(c.edx, 0x14) = most > used ? most : used;
                    if (result != 0) return result;
                }
            }
            sizes += 2;
            title_global<uint32_t>(arg1) = sizes;
        }
    }
    if (at<uint8_t>(heap, 0x3A)) return 0;
    return Call(0x00042C50, {0x10, size});
}
}  // namespace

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

// ---- from g_small5.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// StringMap_LookupInto (00202990): a string map lookup (0x2BF80) of the argument's key in the table past ecx+6; the
// found word stored at esi, which is returned (ret 8) (in: ECX, ESI)
void StringMap_LookupInto(X86Context& c) {
    Push(c, c.ecx);
    Push(c, 0x0u);
    W8(c.esp + 0x4u, uint8_t(0x0u));
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    c.eax = R32(c.esp + 0x10u);
    c.ecx = c.ecx + 0x6u;
    Push(c, c.ecx);
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x1Cu);
    Push(c, c.eax);
    CallAt(c, 0x0002BF80, 0x002029B4);
    c.ecx = R32(c.esp + 0x8u);
    W32(c.esi, c.ecx);
    c.eax = c.esi;
    c.ecx = Pop(c);
    return Ret(c, 0x8);
}

// StringMap_LookupInto2 (0023CF90): the string map lookup (0x2BF80) of edx in ecx, with esi the output, which is
// returned (ret 4) (in: ESI)
void StringMap_LookupInto2(X86Context& c) {
    Push(c, c.ecx);
    Push(c, 0x0u);
    W8(c.esp + 0x4u, uint8_t(0x0u));
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x1Cu);
    CallAt(c, 0x0002BF80, 0x0023CFA9);
    c.eax = c.esi;
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace

DECOMP_FUNC(00202990) { decomp::StringMap_LookupInto(ctx); }
DECOMP_FUNC(0023CF90) { decomp::StringMap_LookupInto2(ctx); }

// ---- from managers.cpp ----
// The resource managers: their creation at start-up (models, xmpb, light grid, anim trees, localized strings, sound
// banks, dialogue, aitb, db, config strings, the level), the sound bank table cleared, the zone graph and the spg
// manager set up, an spg slot unloaded; their destructors and deleting destructors (the managers above, the zone
// managers and each of their texture, mesh file, mesh, clip, clip set, anim and skeleton managers, the zone graph, the
// heap allocator and the profile save); and the memory stream's set-up and teardown.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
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
uint32_t CallAt_managers(uint32_t esp, uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    c.esp = esp;
    const uint32_t r = CallScratch(fn, regs, args);
    c.esp = saved;
    return r;
}
constexpr uint32_t kZMallocTagged = 0x00042C60;      // the zone allocation the managers are made with (4, size)
constexpr uint32_t kResourceManagerDestruct = 0x0028D7D0;  // ResourceManager_Destruct(ecx manager)

constexpr uint32_t kManagerCount = 0x009719F8;       // the resource managers registered, at most 0x14
constexpr uint32_t kManagers = 0x009719FC;
constexpr uint32_t kResourceManagerVtable = 0x00838220;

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

// a deleting destructor's end: the object freed (Z_Free or Mem_AlignedFree) when bit 0 of the flags is set; eax the
// object
void DeleteIf_managers(uint32_t entry, uint32_t self, uint32_t flags, uint32_t free_fn) {
    if (flags & 1) CallAt_managers(entry - 4, free_fn, {}, {self});
    t_ctx->eax = self;
}

// a resource manager's deleting destructor: its own vtable (when it has one), ResourceManager_Destruct, the delete
void Manager_DeletingDtor(uint32_t entry, uint32_t self, uint32_t vtable, uint32_t flags) {
    if (vtable) at<uint32_t>(self, 0) = vtable;
    CallAt_managers(entry - 4, kResourceManagerDestruct, {{&X86Context::ecx, self}}, {});
    DeleteIf_managers(entry, self, flags, kZFree);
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
void ProfileSave_Dtor(uint32_t entry, uint32_t save);
}  // namespace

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

// ---- from qcom_small5.cpp ----
// Small memory context, stream, common, math and cvar helpers in 0x28C000-0x29FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/qcom_small5.h, autotest.py) and in play.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// StringMap_LookupInto3 (0029B9D0): the string map lookup (0x2BF80) of edx in ecx, with esi the output, which is
// returned (ret 4) (in: ESI)
void StringMap_LookupInto3(X86Context& c) {
    Push(c, c.ecx);
    Push(c, 0x0u);
    W8(c.esp + 0x4u, uint8_t(0x0u));
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.esi);
    Push(c, c.edx);
    c.edx = R32(c.esp + 0x1Cu);
    CallAt(c, 0x0002BF80, 0x0029B9E9);
    c.eax = c.esi;
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0029B9D0) { decomp::StringMap_LookupInto3(ctx); }

// ---- from qcommon_arrays.cpp ----
// More of the common engine's container helpers, the C++ library's code and the game's dynamic arrays: std::list head
// and node allocation and a node inserted before another, a vector's storage given back, a string map's three strings
// destroyed; the word arrays on the script small heap (reserved, resized, zeroed allocations), aligned zeroed
// allocations, and the script arrays from Scr_Alloc (filled allocations, assigned from another, resized, a 16-byte list
// node).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kZMalloc = 0x00042C10;          // Z_Malloc(size)
constexpr uint32_t kIncSize = 0x00028B40;          // std_list_IncSize(ecx count, edx list): the size grown
constexpr uint32_t kBuyNode8 = 0x00015850;         // std_list_BuyNode8(ecx value; next, prev)
constexpr uint32_t kMemAlignedAlloc = 0x00093950;  // Mem_AlignedAlloc(size, alignment, flags)
constexpr uint32_t kAllocIntsZeroed = 0x0001B660;  // DynArray_AllocIntsZeroed(count, unused), stdcall
constexpr uint32_t kAllocIntsZeroed2 = 0x0001B6D0;  // DynArray_AllocIntsZeroed_2(count), stdcall
constexpr uint32_t kSmallHeap = 0x0095F4A4;        // the script small heap's address
constexpr uint32_t kScriptHeap = 0x0095F4A0;       // the script heap's address
constexpr uint32_t kSmallHeapAlloc = 0x00044850;   // SmallHeap_Alloc(ecx; size, flags)
constexpr uint32_t kSmallHeapOwns = 0x00044960;    // SmallHeap_Owns(ecx; block)
constexpr uint32_t kSmallHeapFree = 0x00044910;    // SmallHeap_Free(ecx; block)
constexpr uint32_t kHeapAllocIn = 0x00042DE0;      // Heap_AllocIn(ecx heap; size, alignment)
constexpr uint32_t kHeapFreeIn = 0x00042E30;       // Heap_FreeIn(ecx heap; block)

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
}  // namespace
}  // namespace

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

// ---- from qcommon_containers.cpp ----
// The common engine's small container helpers, most of them the C++ library's code built into the game: the red-black
// tree of std::map and std::set (rotations, an iterator stepped forward or back, a subtree's first and last node; the
// trees differ only in where a node keeps its "is the head" byte), bit sets of 256 and 512 bits and their iterators,
// a handle table's reset, a key list's search, word copies, a 32-byte hash compare, a vector of strings' size, a 64-bit
// mask's words unpacked, small vector helpers (a test for zero, a copy, a scale) and the identity matrix, the library's
// word fills and copies, and a box grown by a point lane by lane; the dynamic arrays' push, resizes and filled
// allocation, the pointer vector's push and resize, std::list's clear and head node and a range of std::string
// destroyed.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a tree node: left +0, parent +4, right +8; its "is the head" byte at nil (0x29, 0x2d or 0x65 by the tree)
uint8_t IsNil(uint32_t node, uint32_t nil) { return at<uint8_t>(node, nil); }

// a register's low byte replaced, as a byte load into cl or dl leaves it
uint32_t LowByte(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

// _Lrotate: node x turned left under its right child y (tree's head at tree +4, the root the head's parent). eax y and
// edx the place the parent link was written (the head, or x's parent), as the game leaves them
void TreeLrotate(X86Context& c, uint32_t x, uint32_t tree, uint32_t nil) {
    const uint32_t y = at<uint32_t>(x, 8);
    at<uint32_t>(x, 8) = at<uint32_t>(y, 0);
    uint32_t edx = at<uint32_t>(y, 0);
    if (!IsNil(edx, nil)) at<uint32_t>(edx, 4) = x;
    at<uint32_t>(y, 4) = at<uint32_t>(x, 4);
    edx = at<uint32_t>(tree, 4);
    if (x == at<uint32_t>(edx, 4)) {
        at<uint32_t>(edx, 4) = y;
    } else {
        edx = at<uint32_t>(x, 4);
        if (x == at<uint32_t>(edx, 0)) at<uint32_t>(edx, 0) = y;
        else at<uint32_t>(edx, 8) = y;
    }
    at<uint32_t>(y, 0) = x;
    at<uint32_t>(x, 4) = y;
    c.eax = y, c.ecx = x, c.edx = edx;
}

// _Rrotate: node x turned right under its left child y; registers as TreeLrotate
void TreeRrotate(X86Context& c, uint32_t x, uint32_t tree, uint32_t nil) {
    const uint32_t y = at<uint32_t>(x, 0);
    at<uint32_t>(x, 0) = at<uint32_t>(y, 8);
    uint32_t edx = at<uint32_t>(y, 8);
    if (!IsNil(edx, nil)) at<uint32_t>(edx, 4) = x;
    at<uint32_t>(y, 4) = at<uint32_t>(x, 4);
    edx = at<uint32_t>(tree, 4);
    if (x == at<uint32_t>(edx, 4)) {
        at<uint32_t>(edx, 4) = y;
    } else {
        edx = at<uint32_t>(x, 4);
        if (x == at<uint32_t>(edx, 8)) at<uint32_t>(edx, 8) = y;
        else at<uint32_t>(edx, 0) = y;
    }
    at<uint32_t>(y, 8) = x;
    at<uint32_t>(x, 4) = y;
    c.eax = y, c.ecx = x, c.edx = edx;
}

// _Dec: the iterator at it stepped back: from the head to the last node (its right); else the last node of the left
// subtree, or up past the parents whose left child it came from. eax and ecx as the game leaves them
void TreeDec(X86Context& c, uint32_t it, uint32_t nil) {
    uint32_t eax = at<uint32_t>(it, 0);
    uint32_t ecx = LowByte(c.ecx, IsNil(eax, nil));
    if (ecx & 0xFF) {
        eax = at<uint32_t>(eax, 8);
        at<uint32_t>(it, 0) = eax;
    } else if (ecx = at<uint32_t>(eax, 0); !IsNil(ecx, nil)) {
        for (eax = at<uint32_t>(ecx, 8); !IsNil(eax, nil); eax = at<uint32_t>(ecx, 8)) ecx = eax;
        at<uint32_t>(it, 0) = ecx;
    } else {
        eax = at<uint32_t>(eax, 4);
        ecx = LowByte(ecx, IsNil(eax, nil));
        if (!(ecx & 0xFF)) {
            for (;;) {
                ecx = at<uint32_t>(it, 0);
                if (ecx != at<uint32_t>(eax, 0)) break;
                at<uint32_t>(it, 0) = eax;
                eax = at<uint32_t>(eax, 4);
                ecx = LowByte(ecx, IsNil(eax, nil));
                if (ecx & 0xFF) break;
            }
            ecx = LowByte(ecx, IsNil(eax, nil));
            if (!(ecx & 0xFF)) at<uint32_t>(it, 0) = eax;
        }
    }
    c.eax = eax, c.ecx = ecx;
}

// _Inc: the iterator at it stepped forward (nothing at the head): the first node of the right subtree, or up past the
// parents whose right child it came from. eax and ecx as the game leaves them
void TreeInc(X86Context& c, uint32_t it, uint32_t nil) {
    uint32_t eax = at<uint32_t>(it, 0);
    uint32_t ecx = LowByte(c.ecx, IsNil(eax, nil));
    if (!(ecx & 0xFF)) {
        if (ecx = at<uint32_t>(eax, 8); !IsNil(ecx, nil)) {
            for (eax = at<uint32_t>(ecx, 0); !IsNil(eax, nil); eax = at<uint32_t>(ecx, 0)) ecx = eax;
            at<uint32_t>(it, 0) = ecx;
        } else {
            eax = at<uint32_t>(eax, 4);
            ecx = LowByte(ecx, IsNil(eax, nil));
            if (!(ecx & 0xFF)) {
                for (;;) {
                    ecx = at<uint32_t>(it, 0);
                    if (ecx != at<uint32_t>(eax, 8)) break;
                    at<uint32_t>(it, 0) = eax;
                    eax = at<uint32_t>(eax, 4);
                    ecx = LowByte(ecx, IsNil(eax, nil));
                    if (ecx & 0xFF) break;
                }
            }
            at<uint32_t>(it, 0) = eax;
        }
    }
    c.eax = eax, c.ecx = ecx;
}

// _Max (link +8) and _Min (link +0): the last or first node of the subtree at node; edx's low byte the head byte
// that stopped it, as the game leaves it
void TreeEnd(X86Context& c, uint32_t node, uint32_t link, uint32_t nil) {
    uint32_t next = at<uint32_t>(node, link);
    while (!IsNil(next, nil)) {
        node = next;
        next = at<uint32_t>(node, link);
    }
    c.eax = node, c.ecx = next, c.edx = LowByte(c.edx, IsNil(next, nil));
}

// a bit set's iterator (it: the words +0, the word being read +4, its index +8, the bit found +0xc) moved to the next
// set bit, over words 0..last; -1 in +8 and +0xc at the end (and nothing when +8 is already -1). Returns the bit's
// number (or 0 at the end, -1 when already there); ecx the bit (or -1), as the game leaves it
uint32_t BitIterNext(X86Context& c, uint32_t it, int32_t last) {
    c.ecx = 0xFFFFFFFFu;
    if (at<uint32_t>(it, 8) == 0xFFFFFFFFu) return 0xFFFFFFFFu;
    if (at<uint32_t>(it, 4) == 0) {
        for (int32_t i = at<int32_t>(it, 8); i < last; i = at<int32_t>(it, 8)) {
            const uint32_t words = at<uint32_t>(it, 0);
            at<uint32_t>(it, 8) = uint32_t(i + 1);
            const uint32_t w = at<uint32_t>(words, uint32_t(i + 1) * 4);
            at<uint32_t>(it, 4) = w;
            if (w) break;
        }
    }
    const uint32_t word = at<uint32_t>(it, 4);
    if (!word) {
        at<uint32_t>(it, 0xC) = 0xFFFFFFFFu;
        at<uint32_t>(it, 8) = 0xFFFFFFFFu;
        return 0;
    }
    const uint32_t bit = uint32_t(std::countr_zero(word));
    c.ecx = bit;
    const uint32_t rest = at<uint32_t>(it, 4) & ~(1u << bit);
    const uint32_t n = (at<uint32_t>(it, 8) << 5) + bit;
    at<uint32_t>(it, 4) = rest;
    at<uint32_t>(it, 0xC) = n;
    return n;
}

// count words of src inverted into dst (all read before any is written)
void InvertWords(uint32_t dst, uint32_t src, uint32_t count) {
    uint32_t w[16];
    for (uint32_t i = 0; i < count; i++) w[i] = ~at<uint32_t>(src, i * 4);
    for (uint32_t i = 0; i < count; i++) at<uint32_t>(dst, i * 4) = w[i];
}
}  // namespace

// KeyList_Contains: whether a list (its first node at list +0x10, its end the sentinel at list +0x14; a node's next
// at +0, its key at +8) holds the key at *key. The game stops before the last node (the one whose next is 0), and an
// empty list or a lone node is "no". Returns in al (eax's other bytes as the next link leaves them); edx as the game
// leaves it
uint32_t KeyList_Contains(X86Context& c, uint32_t list, uint32_t key) {
    uint32_t node = at<uint32_t>(list, 0x10);
    uint32_t next = node ? at<uint32_t>(node, 0) : 0;
    c.edx = list + 0x14;
    bool found = false;
    if (node != list + 0x14 && next) {
        c.edx = at<uint32_t>(key, 0);
        for (;;) {
            if (at<uint32_t>(node, 8) == c.edx) {
                found = true;
                break;
            }
            node = next;
            next = at<uint32_t>(next, 0);
            if (!next) break;
        }
    }
    c.ecx = found ? node : 0;
    return LowByte(next, found);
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

// HandleTable256_Init: a table of 256 handles reset: its 256 slots (+0x20, 8 bytes each) set to 0 and 1, the count
// +0x820 to 0 and its 256-bit free mask (+0) all set; ecx the last mask word and edx its index, as the game leaves
// them
void HandleTable256_Init(X86Context& c, uint32_t table) {
    for (uint32_t i = 0; i < 8; i++) at<uint32_t>(table, i * 4) = 0;
    for (uint32_t i = 0; i < 0x100; i++) {
        at<uint32_t>(table, 0x20 + i * 8) = 0;
        at<uint32_t>(table, 0x24 + i * 8) = 1;
    }
    at<uint32_t>(table, 0x820) = 0;
    for (uint32_t i = 0; i < 0x100; i++) {
        c.ecx = at<uint32_t>(table, (i >> 5) * 4) | (1u << (i & 0x1F));
        at<uint32_t>(table, (i >> 5) * 4) = c.ecx;
    }
    c.edx = 7;
}

// BitSet256_Complement: a 256-bit set's every bit inverted from src into dst; ecx 0 (rep movsd) and edx the second
// word inverted, as the game leaves them
void BitSet256_Complement(X86Context& c, uint32_t dst, uint32_t src) {
    c.edx = ~at<uint32_t>(src, 4);
    InvertWords(dst, src, 8);
    c.ecx = 0;
}

// HandleBits512_Invert: a 512-bit set's every bit inverted from src into dst; ecx 0 (rep movsd), as the game leaves
// it
void HandleBits512_Invert(X86Context& c, uint32_t dst, uint32_t src) {
    InvertWords(dst, src, 16);
    c.ecx = 0;
}

// std::copy_backward of words: [first, last) copied to end at dest, the last word first; returns the copy's start.
// ecx first (when anything is copied), as the game leaves it
uint32_t std_CopyBackward4_2(X86Context& c, uint32_t first, uint32_t last, uint32_t dest) {
    if (first == last) return dest;
    while (last != first) {
        last -= 4;
        dest -= 4;
        at<uint32_t>(dest, 0) = at<uint32_t>(last, 0);
    }
    c.ecx = last;
    return dest;
}

// HashStr_Equals: whether two 32-byte hashes match, word by word; in al, eax's other bytes from the place reached in
// a. ecx b - a and edx the words that matched, as the game leaves them
uint32_t HashStr_Equals(X86Context& c, uint32_t a, uint32_t b) {
    c.ecx = b - a;
    for (uint32_t i = 0; i < 8; i++) {
        c.edx = i;
        if (at<uint32_t>(a, i * 4) != at<uint32_t>(a + c.ecx, i * 4)) return (a + i * 4) & ~0xFFu;
    }
    c.edx = 8;
    return LowByte(a + 32, 1);
}

// Array48_GetOrFirst: an array's element (48 bytes each, count +0, data +4) by index, the first when the index is out
// of range (unsigned); edx the data, as the game leaves it
uint32_t Array48_GetOrFirst(X86Context& c, uint32_t index, uint32_t array) {
    if (index >= at<uint32_t>(array, 0)) index = 0;
    c.edx = at<uint32_t>(array, 4);
    return index * 48 + c.edx;
}

// std_vector_string_Size: the number of strings (28 bytes each) in a vector (first +4, last +8): 0 when it has none
// allocated; else the bytes divided by 28 (the game's multiply by 0x92492493). ecx the bytes and edx the quotient
// before its sign is added, as the game leaves them
uint32_t std_vector_string_Size(X86Context& c, uint32_t v) {
    const uint32_t first = at<uint32_t>(v, 4);
    if (!first) return 0;
    const int32_t bytes = Wrap(at<uint32_t>(v, 8) - first);
    const int64_t prod = int64_t(int32_t(0x92492493u)) * bytes;
    const int32_t q = Wrap(uint32_t(uint64_t(prod) >> 32) + uint32_t(bytes)) >> 4;
    c.ecx = uint32_t(bytes);
    c.edx = uint32_t(q);
    return uint32_t(q) + (uint32_t(q) >> 31);
}

// Matrix_Identity: a 4x4 matrix set from the constant rows at 0x0082e160, 0x0082e170 and 0x0082e180 each scaled by the
// float at 0x0082e140 (one SSE multiply per lane), and the row at 0x0082e290 copied as the last. eax the last row,
// ecx and edx its last two words, xmm0 the third row and xmm1 the scale in every lane, as the game leaves them
void Matrix_Identity(X86Context& c, uint32_t out) {
    const float s = g(0x0082E140);
    const uint32_t rows[3] = {0x0082E160, 0x0082E170, 0x0082E180};
    for (uint32_t r = 0; r < 3; r++) {
        for (uint32_t i = 0; i < 4; i++) {
            const float v = at<float>(rows[r], i * 4) * s;
            at<float>(out, r * 0x10 + i * 4) = v;
            c.xmm[0].f[i] = v;
        }
    }
    for (uint32_t i = 0; i < 4; i++) {
        at<uint32_t>(out, 0x30 + i * 4) = title_global<uint32_t>(0x0082E290 + i * 4);
        c.xmm[1].f[i] = s;
    }
    c.eax = out + 0x30;
    c.ecx = title_global<uint32_t>(0x0082E298);
    c.edx = title_global<uint32_t>(0x0082E29C);
}


// Vec3A_CopyXYZ: an aligned vector's x, y and z copied from src, its fourth word kept. eax dst, ecx src's fourth word,
// edx its z, xmm0 the kept word and xmm1 src's four words, as the game leaves them
void Vec3A_CopyXYZ(X86Context& c, uint32_t dst, uint32_t src) {
    const uint32_t w = at<uint32_t>(dst, 0xC);
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    c.xmm[0].u[0] = w;
    for (uint32_t i = 0; i < 4; i++) c.xmm[1].u[i] = at<uint32_t>(src, i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(dst, i * 4) = c.xmm[1].u[i];
    at<uint32_t>(dst, 0xC) = w;
    c.eax = dst, c.ecx = c.xmm[1].u[3], c.edx = c.xmm[1].u[2];
}

// Vec3_Scale: out set to the vector (x, y, z, passed by value) times s; the game also writes s back into its own
// argument slot. eax and ecx out, edx z * s and xmm0 z * s, as the game leaves them
void Vec3_Scale(X86Context& c, uint32_t args) {
    const uint32_t out = at<uint32_t>(args, 0);
    const float s = at<float>(args, 0x10);
    at<float>(args, 0x10) = s;
    const float x = at<float>(args, 4) * s;
    const float y = at<float>(args, 8) * s;
    const float z = at<float>(args, 0xC) * s;
    at<float>(out, 0) = x;
    at<float>(out, 4) = y;
    at<float>(out, 8) = z;
    for (int i = 0; i < 4; i++) c.xmm[0].u[i] = 0;
    c.xmm[0].f[0] = z;
    c.eax = c.ecx = out, c.edx = Bits(z);
}

// Vec3A_Normalize (and its copy Vec3A_NormalizeDup, with its own constants): the aligned four-float vector v times
// one over its length into out (all four lanes; the length from x, y, z), the length's reciprocal square root refined
// by one Newton step (r * (half - r * r * len2) * scale, constants at half, scale); a length of exactly zero (zero)
// gives the lanes of fallback as the factor instead. abs is the mask of the sign bits cleared from the squares. eax
// out, ecx and edx the factor's third and fourth lanes, xmm0..xmm4 as the game leaves them
struct NormalizeConsts {
    uint32_t abs, half, scale, fallback;
};
void Vec3A_Normalize(X86Context& c, uint32_t out, uint32_t v, const NormalizeConsts& k) {
    X86Xmm& x0 = c.xmm[0];
    X86Xmm& x1 = c.xmm[1];
    X86Xmm& x2 = c.xmm[2];
    X86Xmm& x3 = c.xmm[3];
    X86Xmm& x4 = c.xmm[4];
    for (int i = 0; i < 4; i++) x2.u[i] = at<uint32_t>(v, uint32_t(i) * 4);
    for (int i = 0; i < 4; i++) x0.f[i] = x2.f[i] * x2.f[i];
    const uint32_t sq1 = x0.u[1], sq2 = x0.u[2];
    for (int i = 0; i < 4; i++) x1.u[i] = sq2, x3.u[i] = sq1;
    const float sum = x0.f[0] + x3.f[0];
    x0.f[0] = sum + x1.f[0];
    for (int i = 1; i < 4; i++) x1.u[i] = 0;
    x1.u[0] = x0.u[0];
    uint32_t factor[4];
    if (x1.f[0] == g(0x0083EAFC)) {
        for (int i = 0; i < 4; i++) factor[i] = at<uint32_t>(k.fallback, uint32_t(i) * 4);
    } else {
        for (int i = 0; i < 4; i++) x1.u[i] = ~at<uint32_t>(k.abs, uint32_t(i) * 4) & x0.u[i];
        for (int i = 0; i < 4; i++) x3.u[i] = at<uint32_t>(k.scale, uint32_t(i) * 4);
        const float r = 1.0f / std::sqrt(x1.f[0]);
        x0 = x1;
        x0.f[0] = r;
        x4 = x0;
        const float rr = r * r;
        x4.f[0] = rr * x1.f[0];
        for (int i = 0; i < 4; i++) x1.u[i] = at<uint32_t>(k.half, uint32_t(i) * 4);
        const float d = x1.f[0] - x4.f[0];
        const float dr = d * r;
        x1.f[0] = dr * x3.f[0];
        for (int i = 0; i < 4; i++) factor[i] = x1.u[i];
    }
    for (int i = 0; i < 4; i++) x0.u[i] = factor[i], x1.u[i] = factor[0];
    for (int i = 0; i < 4; i++) x2.f[i] = x2.f[i] * x1.f[i];
    for (int i = 0; i < 4; i++) at<uint32_t>(out, uint32_t(i) * 4) = x2.u[i];
    c.eax = out, c.ecx = factor[2], c.edx = factor[3];
}

// BitMask64_Unpack: for each set bit of a 64-bit mask (low word, high word) the next word from src written to out at
// that bit's place; the game steps src in its own argument slot (args +0xc). eax 0 and ecx:edx the bit past the last
// one looked at, as the game leaves them
void BitMask64_Unpack(X86Context& c, uint32_t args) {
    uint32_t out = at<uint32_t>(args, 0);
    uint64_t mask = uint64_t(at<uint32_t>(args, 4)) | uint64_t(at<uint32_t>(args, 8)) << 32;
    uint64_t bit = 1;
    while (mask) {
        if (mask & bit) {
            mask &= ~bit;
            const uint32_t src = at<uint32_t>(args, 0xC);
            at<uint32_t>(out, 0) = at<uint32_t>(src, 0);
            at<uint32_t>(args, 0xC) = src + 4;
        }
        bit <<= 1;
        out += 4;
    }
    c.eax = 0, c.ecx = uint32_t(bit), c.edx = uint32_t(bit >> 32);
}
namespace {
constexpr uint32_t kMemAlignedFree = 0x000939B0;

// DynArray_PushBack: a word added at the end (the value read through a pointer), the array grown to count + 4 first
// when full (its old data back to the small heap or the script heap)
void DynArray_PushBack(X86Context& c, uint32_t array, uint32_t value_ptr) {
    if (at<uint32_t>(array, 8) >= at<uint32_t>(array, 4)) {
        const uint32_t count = at<uint32_t>(array, 8);
        const uint32_t data = CallScratch(kAllocIntsZeroed, {{&X86Context::ecx, array}}, {count + 4, count + 1});
        for (uint32_t i = 0; i < at<uint32_t>(array, 8); i++) {
            at<uint32_t>(data, i * 4) = at<uint32_t>(at<uint32_t>(array, 0), i * 4);
        }
        if (const uint32_t old = at<uint32_t>(array, 0); old != 0) {
            if ((CallScratch(kSmallHeapOwns, {{&X86Context::ecx, title_global<uint32_t>(kSmallHeap)}}, {old}) & 0xFF) != 0) {
                CallScratch(kSmallHeapFree, {{&X86Context::ecx, title_global<uint32_t>(kSmallHeap)}}, {old});
            } else {
                CallScratch(kHeapFreeIn, {{&X86Context::ecx, title_global<uint32_t>(kScriptHeap)}}, {old});
            }
        }
        at<uint32_t>(array, 0) = data;
        at<uint32_t>(array, 4) = count + 4;
    }
    c.eax = at<uint32_t>(array, 8);
    c.edx = at<uint32_t>(value_ptr, 0);
    c.ecx = at<uint32_t>(array, 0);
    at<uint32_t>(c.ecx, c.eax * 4) = c.edx;
    at<uint32_t>(array, 8)++;
}

// a pointer vector (data +0, capacity +4, count +8, signed) given new data of a capacity from Mem_AlignedAlloc, its
// pointers copied over and the old data freed
void PtrVector_Grow(X86Context& c, uint32_t vec, uint32_t capacity) {
    const uint32_t data = CallScratch(kMemAlignedAlloc, {}, {capacity * 4, 4, 0});
    c.eax = 0;
    for (int32_t i = 0; i < int32_t(at<uint32_t>(vec, 8)); i++) {
        c.edx = at<uint32_t>(at<uint32_t>(vec, 0), uint32_t(i) * 4);
        at<uint32_t>(data, uint32_t(i) * 4) = c.edx;
        c.eax = uint32_t(i + 1);
    }
    c.ecx = at<uint32_t>(vec, 8);
    c.eax = at<uint32_t>(vec, 0);
    if (c.eax != 0) {
        CallScratch(kMemAlignedFree, {}, {c.eax});
        at<uint32_t>(vec, 0) = 0;
    }
    at<uint32_t>(vec, 0) = data;
    at<uint32_t>(vec, 4) = capacity;
}

// PtrVector_PushBack: a pointer added at the end (read through a pointer); a full vector grown by 1 while it holds
// up to 3, else by 4
void PtrVector_PushBack(X86Context& c, uint32_t vec, uint32_t value_ptr) {
    const int32_t count = int32_t(at<uint32_t>(vec, 8));
    if (count >= int32_t(at<uint32_t>(vec, 4))) PtrVector_Grow(c, vec, uint32_t(count > 3 ? count + 4 : count + 1));
    c.eax = at<uint32_t>(vec, 8);
    c.edx = at<uint32_t>(value_ptr, 0);
    c.ecx = at<uint32_t>(vec, 0);
    at<uint32_t>(c.ecx, c.eax * 4) = c.edx;
    at<uint32_t>(vec, 8)++;
}

// PtrVector_Resize_qcommon_containers: the count set to n, the vector grown to exactly n past its capacity (ecx: the old count when it
// fits, else as it was)
void PtrVector_Resize_qcommon_containers(X86Context& c, uint32_t vec, uint32_t n) {
    if (int32_t(n) <= int32_t(at<uint32_t>(vec, 4))) {
        c.eax = at<uint32_t>(vec, 8);
        at<uint32_t>(vec, 8) = n;
        c.ecx = c.eax;
        return;
    }
    const uint32_t ecx = c.ecx;
    PtrVector_Grow(c, vec, n);
    at<uint32_t>(vec, 8) = n;
    c.ecx = ecx;
}
}  // namespace
}  // namespace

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
#define TREE_ROTATE(addr, fn, nil)                       \
    DECOMP_FUNC(addr) {                                  \
        decomp::fn(ctx, ctx.ecx, decomp::Arg(ctx, 0), nil); \
        ctx.esp += 8;                                    \
    }
TREE_ROTATE(00021330, TreeLrotate, 0x29)
TREE_ROTATE(00021940, TreeLrotate, 0x65)
TREE_ROTATE(00021E20, TreeLrotate, 0x2D)
TREE_ROTATE(00021390, TreeRrotate, 0x29)
TREE_ROTATE(000219A0, TreeRrotate, 0x65)
TREE_ROTATE(00021E80, TreeRrotate, 0x2D)
#define TREE_STEP(addr, fn, nil)          \
    DECOMP_FUNC(addr) {                   \
        decomp::fn(ctx, ctx.edx, nil);    \
        decomp::ReturnCdecl(ctx);         \
    }
TREE_STEP(00022500, TreeDec, 0x29)
TREE_STEP(00022660, TreeDec, 0x2D)
TREE_STEP(00022720, TreeDec, 0x65)
TREE_STEP(000226C0, TreeInc, 0x2D)
TREE_STEP(00022780, TreeInc, 0x65)
#define TREE_END(addr, link, nil)                    \
    DECOMP_FUNC(addr) {                              \
        decomp::TreeEnd(ctx, ctx.eax, link, nil);    \
        decomp::ReturnCdecl(ctx);                    \
    }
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

// dst in eax, src in ecx
DECOMP_FUNC(00015190) {
    decomp::BitSet256_Complement(ctx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// dst in eax, src in edx
DECOMP_FUNC(00020990) {
    decomp::HandleBits512_Invert(ctx, ctx.eax, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

// first in edx, last in ecx, the destination's end in eax
DECOMP_FUNC(0001B640) {
    ctx.eax = decomp::std_CopyBackward4_2(ctx, ctx.edx, ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// a in ecx, b on the stack (removed by the callee)
DECOMP_FUNC(0001B8F0) {
    ctx.eax = decomp::HashStr_Equals(ctx, ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 8;
}

// the index in eax, the array in ecx
DECOMP_FUNC(0001EDB0) {
    ctx.eax = decomp::Array48_GetOrFirst(ctx, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the vector in ecx
DECOMP_FUNC(0001F340) {
    ctx.eax = decomp::std_vector_string_Size(ctx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the matrix on the stack
DECOMP_FUNC(0001C140) {
    decomp::Matrix_Identity(ctx, decomp::Arg(ctx, 0));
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

// out, the mask's low and high words and src on the stack
DECOMP_FUNC(000C3B40) {
    decomp::BitMask64_Unpack(ctx, ctx.esp + 4);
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
namespace decomp {
namespace {

// std_list_Clear: a list's nodes (head +4, size +8) freed, the head linked to itself and the size 0; eax and ecx
// left at the head
void std_list_Clear(X86Context& c, uint32_t list) {
    c.ecx = at<uint32_t>(list, 4);
    c.eax = at<uint32_t>(c.ecx, 0);
    at<uint32_t>(c.ecx, 0) = c.ecx;
    c.ecx = at<uint32_t>(list, 4);
    at<uint32_t>(c.ecx, 4) = c.ecx;
    at<uint32_t>(list, 8) = 0;
    if (c.eax == at<uint32_t>(list, 4)) return;
    do {
        const uint32_t next = at<uint32_t>(c.eax, 0);
        CallScratch(kZFree, {}, {c.eax});
        c.ecx = at<uint32_t>(list, 4);
        c.eax = next;
    } while (c.eax != c.ecx);
}

// std_string_DestroyRange: each std::string (0x1c bytes) in [first, last) freed when it had a buffer of its own
// (capacity +0x18 at least 16) and made empty (capacity 15, size +0x14 0, text +4 "")
void std_string_DestroyRange(X86Context& c, uint32_t first, uint32_t last) {
    for (uint32_t s = first; s != last; s += 0x1C) {
        if (at<uint32_t>(s, 0x18) >= 0x10) {
            c.eax = at<uint32_t>(s, 4);
            CallScratch(kZFree, {}, {c.eax});
        }
        at<uint32_t>(s, 0x18) = 0x0F;
        at<uint32_t>(s, 0x14) = 0;
        at<uint8_t>(s, 4) = 0;
    }
}
}  // namespace
}  // namespace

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

// ---- from qcommon_core.cpp ----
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
namespace {

constexpr uint32_t kZMallocThunk = 0x00042C10;      // a jump to Z_Malloc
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
}  // namespace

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
}  // namespace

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

// ---- from qcommon_glue.cpp ----
// Small engine-core functions that hand their work on: three of the stream's zone loaders (anim trees, dcg, the
// world's collision tree), an allocation from a zone's memory context or the
// heap, a memory context scope entered, the stream memory's slots checked and its table freed, printf into the
// game's fixed strings, a block prefetched, the search path's pack list freed, the skill's cvars from a profile, and
// zlib's init wrappers and its allocator.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// CallScratch with its arguments pushed from esp, the game's own stack position at that call
uint32_t CallAt_qcommon_glue(uint32_t esp, uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
    X86Context& c = *t_ctx;
    const uint32_t saved = c.esp;
    c.esp = esp;
    const uint32_t r = CallScratch(fn, regs, args);
    c.esp = saved;
    return r;
}
constexpr uint32_t kVsprintf = 0x001EEA95;            // the C library's vsprintf

uint32_t Lo8(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }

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
}  // namespace
}  // namespace

using decomp::Arg;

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

// ---- from qcommon_math.cpp ----
// The common engine's maths helpers: two bounding spheres merged, a 3x4 rotation matrix from an axis and the sine
// and cosine of its angle, from a rotation vector and between two vectors, a quaternion from a rotation vector, a
// quaternion to a 4x4 matrix and back, a rigid 4x4 matrix inverted, a fast arc cosine, a ray's fraction to a plane,
// angle differences wrapped into [-180, 180] (one angle, two angles against the view's, three against another set),
// 2D and 3D distances, the pitch of a plane along a yaw, a rotation matrix's angles, a general 4x4 matrix inverted,
// a vector's angles (vectoangles, and its copy without the wrap to [0, 360)), the noise tables made, and a
// vector's yaw (two ways) and pitch.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kOne = 0x0083EB20;      // 1.0f
constexpr uint32_t kHalf = 0x0083EB24;     // 0.5f
constexpr uint32_t kTinyLen = 0x0083EFFC;  // below this length a rotation is the identity

void SetLanes(X86Xmm& x, float a, float b, float c, float d) {
    x.f[0] = a, x.f[1] = b, x.f[2] = c, x.f[3] = d;
}

// the SSE length of a 4-lane vector's first three lanes as the game takes it: x*x + y*y + z*z, and when that is not
// equal to the constant's first lane (zero), its square root by rsqrtss and one Newton step with the two constants
// (the recompiled rsqrtss is exact, and so is this one); an equal or not-a-number sum is returned as it is
float SseLength(float x, float y, float z, uint32_t zero, uint32_t three, uint32_t half, bool* copied = nullptr) {
    const float xx = x * x, yy = y * y, zz = z * z;
    float sum = xx + yy;
    sum = sum + zz;
    if (copied) *copied = sum == g(zero) || sum != sum;
    if (sum == g(zero) || sum != sum) return sum;
    const float r = 1.0f / std::sqrt(sum);
    const float x0 = sum * r;
    const float x4 = x0 * r;
    float v = g(three) - x4;
    v = v * x0;
    v = v * g(half);
    return v;
}
}  // namespace

// Sphere_Merge: the sphere (centre a, 16 bytes aligned, radius *ra) grown to hold the sphere b, rb: b replaces it when
// it holds a and is larger, nothing changes when a holds b; else the new radius is half the distance plus both radii
// (x87) and the centre half of a + b plus the distance's step (the radius difference over the distance) along a to
// b. eax and edx as the game leaves them
void Sphere_Merge(X86Context& c, uint32_t a, uint32_t ra, uint32_t b, float rb) {
    float d[4], sq[4];
    for (int i = 0; i < 4; i++) d[i] = at<float>(b, i * 4) - at<float>(a, i * 4);
    for (int i = 0; i < 4; i++) sq[i] = d[i] * d[i];
    float dist2 = sq[0] + sq[1];
    dist2 = dist2 + sq[2];
    const float dr = rb - at<float>(ra, 0);
    const float dr2 = dr * dr;
    if (!(dr2 < dist2 || dr2 != dr2 || dist2 != dist2)) {
        c.eax = b;
        if (rb > at<float>(ra, 0)) {
            for (int i = 0; i < 4; i++) at<uint32_t>(a, i * 4) = at<uint32_t>(b, i * 4);
            c.eax = at<uint32_t>(b, 12);
            at<float>(ra, 0) = rb;
        }
        return;
    }
    const double dist = X87(std::sqrt(double(dist2)));
    double r = X87(dist + double(at<float>(ra, 0)));
    r = X87(r + double(rb));
    r = X87(r * double(g(kHalf)));
    at<float>(ra, 0) = float(r);
    const float step = float(X87(double(dr) / dist));
    float av[4], bv[4];
    for (int i = 0; i < 4; i++) av[i] = at<float>(a, i * 4), bv[i] = at<float>(b, i * 4);
    c.edx = at<uint32_t>(b, 8);
    c.eax = at<uint32_t>(b, 12);
    for (int i = 0; i < 4; i++) {
        const float sum = bv[i] + av[i];
        const float along = step * d[i];
        const float centre = sum + along;
        at<float>(a, i * 4) = g(kHalf) * centre;
    }
}

// Mat34_FromAxisSinCos: the 3x4 rotation matrix (rows of four floats) about the unit axis (16 bytes) by the angle of
// sine s and cosine co, each term as the game's SSE takes it (t = 1 - co: xx*t + co, xy*t + z*s, xz*t - y*s, ...);
// each row's fourth float repeats its first. eax the third row, ecx and edx its last two floats
void Mat34_FromAxisSinCos(X86Context& c, uint32_t out, const float axis[4], float s, float co) {
    const float t = g(kOne) - co;
    const float a0 = axis[0], a1 = axis[1], a2 = axis[2];
    const float p00 = a0 * a0, p01 = a0 * a1, p02 = a0 * a2, p12 = a1 * a2, p11 = a1 * a1, p22 = a2 * a2;
    const float t00 = p00 * t, t01 = p01 * t, t02 = p02 * t, t12 = p12 * t, t11 = p11 * t, t22 = p22 * t;
    const float s0 = a0 * s, s1 = a1 * s, s2 = a2 * s;
    const float row0[4] = {t00 + co, s2 + t01, t02 - s1, t00 + co};
    const float row1[4] = {t01 - s2, t11 + co, s0 + t12, t01 - s2};
    const float row2[4] = {s1 + t02, t12 - s0, t22 + co, s1 + t02};
    for (int i = 0; i < 4; i++) {
        at<float>(out, i * 4) = row0[i];
        at<float>(out, 0x10 + i * 4) = row1[i];
        at<float>(out, 0x20 + i * 4) = row2[i];
    }
    c.eax = out + 0x20;
    c.ecx = at<uint32_t>(out, 0x28);
    c.edx = at<uint32_t>(out, 0x2C);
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

// Mat44_InverseRigid_2: the inverse of a rigid 4x4 matrix (rows of four floats): the rotation transposed (each row's
// fourth float the third row's matching one) and the translation the transposed rows times the old one, its signs
// flipped by the mask 0x0082e0b0; an out that is in goes through a frame copy. eax, ecx and edx the translation's
// last three words (ecx 0 after the copy)
void Mat44_InverseRigid_2(X86Context& c, uint32_t out, uint32_t in) {
    if (out == in) {
        GuestArray<uint32_t, 16> tmp({});
        Mat44_InverseRigid_2(c, tmp.addr(), in);
        for (uint32_t i = 0; i < 16; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(tmp.addr(), i * 4);
        c.ecx = 0;
        return;
    }
    uint32_t r[12];
    for (uint32_t i = 0; i < 12; i++) r[i] = at<uint32_t>(in, i * 4);
    const uint32_t t[12] = {r[0], r[4], r[8], r[8], r[1], r[5], r[9], r[9], r[2], r[6], r[10], r[10]};
    for (uint32_t i = 0; i < 12; i++) at<uint32_t>(out, i * 4) = t[i];
    float tr[3];
    for (uint32_t i = 0; i < 3; i++) tr[i] = at<float>(in, 0x30 + i * 4);
    uint32_t res[4];
    for (uint32_t i = 0; i < 4; i++) {
        const float x = at<float>(out, i * 4) * tr[0];
        const float y = at<float>(out, 0x10 + i * 4) * tr[1];
        const float z = at<float>(out, 0x20 + i * 4) * tr[2];
        float sum = x + y;
        sum = sum + z;
        res[i] = Bits(sum) ^ title_global<uint32_t>(0x0082E0B0 + i * 4);
    }
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, 0x30 + i * 4) = res[i];
    c.eax = res[1], c.ecx = res[2], c.edx = res[3];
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
}  // namespace

using decomp::Arg;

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

// ---- from qcommon_misc.cpp ----
// The common engine's odds and ends: a block copy that touches its source first, a path built from the game folder,
// a base folder and a name, the command tokenizer, an info string's key set, a localized string's text, items taken
// out of an array, the floats' byte order helpers, the heap's summary taken and dropped, and a stream chunk that
// needs no loading, and a save header checked against the game's magic and version; also a big info string's key set.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// the game's esp for calls made below a frame of the game's own size
struct GameEsp {
    uint32_t saved;
    explicit GameEsp(uint32_t esp) : saved(t_ctx->esp) { t_ctx->esp = esp; }
    ~GameEsp() { t_ctx->esp = saved; }
    GameEsp(const GameEsp&) = delete;
    GameEsp& operator=(const GameEsp&) = delete;
};
}  // namespace

// DynArray_Erase12: the 12-byte items [first, last) taken out of an array (data +0, count +8): the items after them
// moved down and the count lowered by one for each item between the moved end and the old end. eax, ecx and edx as
// the game leaves them
void DynArray_Erase12(uint32_t first, uint32_t array, uint32_t last) {
    X86Context& ctx = *t_ctx;
    const uint32_t data = at<uint32_t>(array, 0);
    const uint32_t end = data + at<uint32_t>(array, 8) * 12;
    if (first == end) {
        ctx.eax = first, ctx.ecx = at<uint32_t>(array, 8) * 3, ctx.edx = data;
        return;
    }
    uint32_t dst = first;
    for (uint32_t src = last; src != end; src += 12, dst += 12)
        for (uint32_t i = 0; i < 12; i += 4) at<uint32_t>(dst, i) = at<uint32_t>(src, i);
    ctx.eax = dst, ctx.ecx = end, ctx.edx = end;
    if (dst == end) return;
    uint32_t count = at<uint32_t>(array, 8);
    do {
        dst += 12;
        count--;
    } while (dst != end);
    at<uint32_t>(array, 8) = count;
    ctx.eax = dst, ctx.edx = count;
}
}  // namespace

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

// first in eax; the array and last on the stack, removed on return
DECOMP_FUNC(0001EFD0) {
    decomp::DynArray_Erase12(ctx.eax, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 12;
}

// ---- from save.cpp ----
// The save system's in-memory state: the last result, the path prefix, the port (memory unit) in use, the listeners,
// the save buffer, the drive names per port, a save request's file list (up to 8 files of a name and two words), the
// device errors turned into the game's own codes, a size in bytes turned into 16 KB blocks and a port into its
// controller and slot. Nothing here touches a file.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

constexpr uint32_t kLastResult = 0x00920AA4;
constexpr uint32_t kPathPrefix = 0x00920AA8;   // also the save data the game gets
constexpr uint32_t kPort = 0x008C02D0;
constexpr uint32_t kListener = 0x00920AF0;
constexpr uint32_t kRemovedListener = 0x00920AF8;
constexpr uint32_t kBuffer = 0x00920AE8;
constexpr uint32_t kBufferSize = 0x00920AEC;
constexpr uint32_t kOpState = 0x00920AF4;
constexpr uint32_t kDriveNames = 0x00920860;   // 0x40 bytes a port
constexpr uint32_t kInitValue = 0x00920AFC;
constexpr uint32_t kDefaultDriveNames = 0x007CFA40;

// a save request: 8 file names of 0x40 bytes at +0, their two words at +0x200 and +0x220, the next file to read
// +0x240, the file count +0x244 and the request's own file name +0x248
constexpr uint32_t kMaxFiles = 8;

// the string at src copied byte by byte to dst (as the game's inline strcpy, so overlapping copies come out the same);
// returns the address past src's terminating zero
uint32_t CopyBytes(uint32_t dst, uint32_t src) {
    for (;;) {
        const uint8_t c = at<uint8_t>(src, 0);
        at<uint8_t>(dst, 0) = c;
        src++, dst++;
        if (c == 0) return src;
    }
}

// a register's low byte cleared, as the copy loops leave cl or dl (the terminating zero)
uint32_t LowZero(uint32_t reg) { return reg & ~0xFFu; }
}  // namespace

uint32_t Save_GetLastResult() { return title_global<uint32_t>(kLastResult); }
void Save_SetLastResult(uint32_t result) { title_global<uint32_t>(kLastResult) = result; }
void Save_SetPort(uint32_t port) { title_global<uint32_t>(kPort) = port; }
int32_t Save_FirstPort() { return 0; }
int32_t Save_LastPort() { return 8; }

// the drive name of every port copied from names (0x40 bytes each, by port); ecx's low byte the last zero copied
void Save_SetDriveNames(X86Context& c, uint32_t names) {
    for (int32_t port = Save_FirstPort(); port <= Save_LastPort(); port++) {
        CopyBytes(kDriveNames + uint32_t(port) * 0x40, names + uint32_t(port) * 0x40);
        c.ecx = LowZero(c.ecx);
    }
    c.eax = uint32_t(Save_LastPort());
}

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

// a size of bytes (64 bits, lo and hi) in 16 KB blocks, rounded up; ecx the high word, as the game leaves it
uint32_t BytesToBlocks(X86Context& c, uint32_t lo, uint32_t hi) {
    const uint64_t bytes = (uint64_t(hi) << 32 | lo) + 0x3FFF;
    const uint32_t rlo = uint32_t(bytes), rhi = uint32_t(bytes >> 32);
    c.ecx = rhi >> 14;
    return (rlo >> 14) | (rhi << 18);
}

// port 0..8 as its controller (port / 2) and slot (port % 2): 0 and both written, else -18 and nothing written. The
// game reads the controller from a table of four on its stack, so port 8 reads the word past it: the return address
// (ret, the word at the entry esp). ecx and edx as the game leaves them
int32_t Save_PortToDevice(X86Context& c, int32_t port, uint32_t controller, uint32_t slot, uint32_t ret) {
    if (port < 0 || port > 8) {
        c.ecx = uint32_t(port), c.edx = 0;
        return -18;
    }
    const uint32_t half = uint32_t(port / 2);
    at<uint32_t>(controller, 0) = half < 4 ? half : ret;
    at<uint32_t>(slot, 0) = uint32_t(port % 2);
    c.ecx = slot, c.edx = controller;
    return 0;
}

// SaveRequest_SetFileName and SaveRequest_Init: the request's file name copied from name and its file list emptied;
// returns the address past name's zero
uint32_t SaveRequest_Reset(uint32_t req, uint32_t name) {
    const uint32_t end = CopyBytes(req + 0x248, name);
    at<uint32_t>(req, 0x240) = 0;
    at<uint32_t>(req, 0x244) = 0;
    return end;
}

// a file of name and two words added to the request's list; false when it holds 8 already. eax and edx as the game
// leaves them
void SaveRequest_AddFile(X86Context& c, uint32_t req, uint32_t name, uint32_t a, uint32_t b) {
    const uint32_t count = at<uint32_t>(req, 0x244);
    if (count >= kMaxFiles) {
        c.eax = LowZero(count);
        return;
    }
    CopyBytes(req + count * 0x40, name);
    at<uint32_t>(req, at<uint32_t>(req, 0x244) * 4 + 0x200) = a;
    const uint32_t n = at<uint32_t>(req, 0x244);
    at<uint32_t>(req, n * 4 + 0x220) = b;
    at<uint32_t>(req, 0x244) += 1;
    c.eax = LowZero(n) | 1, c.edx = b;
}

// the request's next file read into name and the two words at a and b; false when none is left. eax and edx as the
// game leaves them
void SaveRequest_NextFile(X86Context& c, uint32_t req, uint32_t name, uint32_t a, uint32_t b) {
    const uint32_t next = at<uint32_t>(req, 0x240);
    if (next >= at<uint32_t>(req, 0x244)) {
        c.eax = LowZero(next);
        return;
    }
    CopyBytes(name, req + next * 0x40);
    at<uint32_t>(a, 0) = at<uint32_t>(req, at<uint32_t>(req, 0x240) * 4 + 0x200);
    const uint32_t value = at<uint32_t>(req, at<uint32_t>(req, 0x240) * 4 + 0x220);
    at<uint32_t>(b, 0) = value;
    at<uint32_t>(req, 0x240) += 1;
    c.eax = LowZero(value) | 1, c.edx = b;
}
}  // namespace

using decomp::Arg;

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

// ---- from scr_eh_small.cpp ----
// Small script functions with C++ exception frames: script strings got through the script imports, call records,
// key tables and key array maps, entity script fields and spawns. Each keeps the game's SEH frame (fs:[0]).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// KeyArrayMap_Construct: a key array map (ecx): its flag, a new list head (0x17bc80), an index vector of 9 entries filled with the value given (0x17e090) and both counts 1 (ret 8)
void KeyArrayMap_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017F590 push 0xFFFFFFFF
    Push(c, 0x36F77Bu);  // 0017F592 push 0x36F77B
    c.eax = R32(c.fs_base);  // 0017F597 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F59D push eax
    W32(c.fs_base, c.esp);  // 0017F59E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017F5A5 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0017F5A6 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0017F5AA push esi
    c.esi = c.ecx;  // 0017F5AB mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0017F5AD mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0017F5AF push edi
    W8(c.esi, uint8_t((c.ecx & 0xFF)));  // 0017F5B0 mov byte ptr [esi], cl
    c.edi = c.esi + 0x4u;  // 0017F5B2 lea edi, [esi+0x04]
    c.ecx = c.edi;  // 0017F5B5 mov ecx, edi
    W32(c.esp + 0x8u, c.esi);  // 0017F5B7 mov [esp+0x08], esi
    CallAt(c, 0x0017BC80, 0x0017F5C0);  // 0017F5BB call 0x0017BC80
    W32(c.edi + 0x4u, c.eax);  // 0017F5C0 mov [edi+0x04], eax
    c.eax = 0u;  // 0017F5C3 xor eax, eax
    W32(c.edi + 0x8u, c.eax);  // 0017F5C5 mov [edi+0x08], eax
    c.edx = R32(c.esi + 0x8u);  // 0017F5C8 mov edx, [esi+0x08]
    W32(c.esp + 0x14u, c.eax);  // 0017F5CB mov [esp+0x14], eax
    c.eax = c.esp + 0x1Cu;  // 0017F5CF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0017F5D3 push eax
    Push(c, 0x9u);  // 0017F5D4 push 0x09
    c.ecx = c.esi + 0x10u;  // 0017F5D6 lea ecx, [esi+0x10]
    W32(c.esp + 0x24u, c.edx);  // 0017F5D9 mov [esp+0x24], edx
    CallAt(c, 0x0017E090, 0x0017F5E2);  // 0017F5DD call 0x0017E090
    c.ecx = R32(c.esp + 0xCu);  // 0017F5E2 mov ecx, [esp+0x0C]
    c.eax = 0x1u;  // 0017F5E6 mov eax, 0x01
    W32(c.esi + 0x20u, c.eax);  // 0017F5EB mov [esi+0x20], eax
    W32(c.esi + 0x24u, c.eax);  // 0017F5EE mov [esi+0x24], eax
    c.edi = Pop(c);  // 0017F5F1 pop edi
    c.eax = c.esi;  // 0017F5F2 mov eax, esi
    c.esi = Pop(c);  // 0017F5F4 pop esi
    W32(c.fs_base, c.ecx);  // 0017F5F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017F5FC add esp, 0x10
    return Ret(c, 0x8);  // 0017F5FF ret 0x08
}

// KeyArrayMap_Insert: a key looked up in a map (0x17cb40) and, when missing, a new entry (0x78c930, 0x17eb90) inserted (0x17fa30); the entry's value returned (ret 4)
void KeyArrayMap_Insert(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0017FF50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0017FF56 push 0xFFFFFFFF
    Push(c, 0x36F850u);  // 0017FF58 push 0x36F850
    Push(c, c.eax);  // 0017FF5D push eax
    W32(c.fs_base, c.esp);  // 0017FF5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 0017FF65 sub esp, 0x5C
    Push(c, c.esi);  // 0017FF68 push esi
    Push(c, c.edi);  // 0017FF69 push edi
    c.edi = R32(c.esp + 0x74u);  // 0017FF6A mov edi, [esp+0x74]
    Push(c, c.edi);  // 0017FF6E push edi
    c.eax = c.esp + 0x78u;  // 0017FF6F lea eax, [esp+0x78]
    Push(c, c.eax);  // 0017FF73 push eax
    c.esi = c.ecx;  // 0017FF74 mov esi, ecx
    CallAt(c, 0x0017CB40, 0x0017FF7B);  // 0017FF76 call 0x0017CB40
    c.eax = R32(c.esi + 0x8u);  // 0017FF7B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 0017FF7E mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 0017FF84 jnz 0x00180002
        c.ecx = c.esp + 0x74u;  // 0017FF86 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0017FF8A push ecx
        c.edx = c.esp + 0x78u;  // 0017FF8B lea edx, [esp+0x78]
        Push(c, c.edx);  // 0017FF8F push edx
        c.ecx = c.esp + 0x18u;  // 0017FF90 lea ecx, [esp+0x18]
        CallAt(c, 0x0078C930, 0x0017FF99);  // 0017FF94 call 0x0078C930
        c.eax = R32(c.edi);  // 0017FF99 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 0017FF9B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0017FF9F push ecx
        c.ecx = c.esp + 0x40u;  // 0017FFA0 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 0017FFA4 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 0017FFAC mov [esp+0x3C], eax
        CallAt(c, 0x0017EB90, 0x0017FFB5);  // 0017FFB0 call 0x0017EB90
        c.edx = c.esp + 0x38u;  // 0017FFB5 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0017FFB9 push edx
        c.eax = c.esp + 0xCu;  // 0017FFBA lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0017FFBE push eax
        c.ecx = c.esi;  // 0017FFBF mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 0017FFC1 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x0017FA30, 0x0017FFCB);  // 0017FFC6 call 0x0017FA30
        c.esi = R32(c.eax);  // 0017FFCB mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 0017FFCD lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 0017FFD1 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x0045F1A0, 0x0017FFDB);  // 0017FFD6 call 0x0045F1A0
        c.ecx = c.esp + 0x10u;  // 0017FFDB lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0017FFDF mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x0045F1A0, 0x0017FFEC);  // 0017FFE7 call 0x0045F1A0
        c.edi = Pop(c);  // 0017FFEC pop edi
        c.eax = c.esi + 0xCu;  // 0017FFED lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 0017FFF0 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 0017FFF1 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 0017FFF5 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 0017FFFC add esp, 0x68
        return Ret(c, 0x4);  // 0017FFFF ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 00180002 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 00180005 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00180009 pop edi
    c.esi = Pop(c);  // 0018000A pop esi
    W32(c.fs_base, c.ecx);  // 0018000B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00180012 add esp, 0x68
    return Ret(c, 0x4);  // 00180015 ret 0x04
}

// KeyArrayMap_Insert3: the same as KeyArrayMap_Insert for the third map kind (0x17f590, 0x180310, 0x180b30) (ret 4)
void KeyArrayMap_Insert3(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00180FD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00180FD6 push 0xFFFFFFFF
    Push(c, 0x36F970u);  // 00180FD8 push 0x36F970
    Push(c, c.eax);  // 00180FDD push eax
    W32(c.fs_base, c.esp);  // 00180FDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00180FE5 sub esp, 0x5C
    Push(c, c.esi);  // 00180FE8 push esi
    Push(c, c.edi);  // 00180FE9 push edi
    c.edi = R32(c.esp + 0x74u);  // 00180FEA mov edi, [esp+0x74]
    Push(c, c.edi);  // 00180FEE push edi
    c.eax = c.esp + 0x78u;  // 00180FEF lea eax, [esp+0x78]
    Push(c, c.eax);  // 00180FF3 push eax
    c.esi = c.ecx;  // 00180FF4 mov esi, ecx
    CallAt(c, 0x0017CB40, 0x00180FFB);  // 00180FF6 call 0x0017CB40
    c.eax = R32(c.esi + 0x8u);  // 00180FFB mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x74u);  // 00180FFE mov ecx, [esp+0x74]
    if (c.ecx == c.eax) {  // 00181004 jnz 0x00181082
        c.ecx = c.esp + 0x74u;  // 00181006 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0018100A push ecx
        c.edx = c.esp + 0x78u;  // 0018100B lea edx, [esp+0x78]
        Push(c, c.edx);  // 0018100F push edx
        c.ecx = c.esp + 0x18u;  // 00181010 lea ecx, [esp+0x18]
        CallAt(c, 0x0017F590, 0x00181019);  // 00181014 call 0x0017F590
        c.eax = R32(c.edi);  // 00181019 mov eax, [edi]
        c.ecx = c.esp + 0x10u;  // 0018101B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0018101F push ecx
        c.ecx = c.esp + 0x40u;  // 00181020 lea ecx, [esp+0x40]
        W32(c.esp + 0x70u, 0x0u);  // 00181024 mov dword ptr [esp+0x70], 0x00
        W32(c.esp + 0x3Cu, c.eax);  // 0018102C mov [esp+0x3C], eax
        CallAt(c, 0x00180310, 0x00181035);  // 00181030 call 0x00180310
        c.edx = c.esp + 0x38u;  // 00181035 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00181039 push edx
        c.eax = c.esp + 0xCu;  // 0018103A lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0018103E push eax
        c.ecx = c.esi;  // 0018103F mov ecx, esi
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 00181041 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x00180B30, 0x0018104B);  // 00181046 call 0x00180B30
        c.esi = R32(c.eax);  // 0018104B mov esi, [eax]
        c.ecx = c.esp + 0x3Cu;  // 0018104D lea ecx, [esp+0x3C]
        W8(c.esp + 0x6Cu, uint8_t(0x0u));  // 00181051 mov byte ptr [esp+0x6C], 0x00
        CallAt(c, 0x00463C70, 0x0018105B);  // 00181056 call 0x00463C70
        c.ecx = c.esp + 0x10u;  // 0018105B lea ecx, [esp+0x10]
        W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0018105F mov dword ptr [esp+0x6C], 0xFFFFFFFF
        CallAt(c, 0x00463C70, 0x0018106C);  // 00181067 call 0x00463C70
        c.edi = Pop(c);  // 0018106C pop edi
        c.eax = c.esi + 0xCu;  // 0018106D lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 00181070 pop esi
        c.ecx = R32(c.esp + 0x5Cu);  // 00181071 mov ecx, [esp+0x5C]
        W32(c.fs_base, c.ecx);  // 00181075 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x68u;  // 0018107C add esp, 0x68
        return Ret(c, 0x4);  // 0018107F ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 00181082 lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x64u);  // 00181085 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 00181089 pop edi
    c.esi = Pop(c);  // 0018108A pop esi
    W32(c.fs_base, c.ecx);  // 0018108B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x68u;  // 00181092 add esp, 0x68
    return Ret(c, 0x4);  // 00181095 ret 0x04
}

// IntMap_Insert: a key looked up in an int map (0x1e6330) and, when missing, inserted (0x45c270, 0x1e6a00); the entry's value returned (ret 4)
void IntMap_Insert(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 001E6C50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001E6C56 push 0xFFFFFFFF
    Push(c, 0x372390u);  // 001E6C58 push 0x372390
    Push(c, c.eax);  // 001E6C5D push eax
    W32(c.fs_base, c.esp);  // 001E6C5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 001E6C65 sub esp, 0x24
    Push(c, c.esi);  // 001E6C68 push esi
    Push(c, c.edi);  // 001E6C69 push edi
    c.edi = R32(c.esp + 0x3Cu);  // 001E6C6A mov edi, [esp+0x3C]
    Push(c, c.edi);  // 001E6C6E push edi
    c.eax = c.esp + 0x40u;  // 001E6C6F lea eax, [esp+0x40]
    Push(c, c.eax);  // 001E6C73 push eax
    c.esi = c.ecx;  // 001E6C74 mov esi, ecx
    CallAt(c, 0x001E6330, 0x001E6C7B);  // 001E6C76 call 0x001E6330
    c.eax = R32(c.esi + 0x8u);  // 001E6C7B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x3Cu);  // 001E6C7E mov ecx, [esp+0x3C]
    if (c.ecx == c.eax) {  // 001E6C84 jnz 0x001E6CFD
        Push(c, c.ebx);  // 001E6C86 push ebx
        c.ebx = 0u;  // 001E6C87 xor ebx, ebx
        W32(c.esp + 0x14u, c.ebx);  // 001E6C89 mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 001E6C8D mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebx);  // 001E6C91 mov [esp+0x1C], ebx
        c.ecx = R32(c.edi);  // 001E6C95 mov ecx, [edi]
        c.edx = c.esp + 0x14u;  // 001E6C97 lea edx, [esp+0x14]
        W32(c.esp + 0x20u, c.ecx);  // 001E6C9B mov [esp+0x20], ecx
        Push(c, c.edx);  // 001E6C9F push edx
        c.ecx = c.esp + 0x28u;  // 001E6CA0 lea ecx, [esp+0x28]
        W32(c.esp + 0x3Cu, c.ebx);  // 001E6CA4 mov [esp+0x3C], ebx
        W32(c.esp + 0x28u, c.ebx);  // 001E6CA8 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 001E6CAC mov [esp+0x2C], ebx
        W32(c.esp + 0x30u, c.ebx);  // 001E6CB0 mov [esp+0x30], ebx
        CallAt(c, 0x0045C270, 0x001E6CB9);  // 001E6CB4 call 0x0045C270
        c.eax = c.esp + 0x20u;  // 001E6CB9 lea eax, [esp+0x20]
        Push(c, c.eax);  // 001E6CBD push eax
        c.ecx = c.esp + 0x10u;  // 001E6CBE lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 001E6CC2 push ecx
        c.ecx = c.esi;  // 001E6CC3 mov ecx, esi
        W8(c.esp + 0x40u, uint8_t(0x1u));  // 001E6CC5 mov byte ptr [esp+0x40], 0x01
        CallAt(c, 0x001E6A00, 0x001E6CCF);  // 001E6CCA call 0x001E6A00
        c.esi = R32(c.eax);  // 001E6CCF mov esi, [eax]
        c.eax = R32(c.esp + 0x24u);  // 001E6CD1 mov eax, [esp+0x24]
        W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 001E6CD5 mov byte ptr [esp+0x38], bl
        ua = c.eax; ub = c.ebx;
        c.ebx = Pop(c);  // 001E6CDB pop ebx
        if (ua != ub) {  // 001E6CDC jz 0x001E6CE7
            Push(c, c.eax);  // 001E6CDE push eax
            CallAt(c, 0x002F5E10, 0x001E6CE4);  // 001E6CDF call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 001E6CE4 add esp, 0x04
        }
        c.edi = Pop(c);  // 001E6CE7 pop edi
        c.eax = c.esi + 0xCu;  // 001E6CE8 lea eax, [esi+0x0C]
        c.esi = Pop(c);  // 001E6CEB pop esi
        c.ecx = R32(c.esp + 0x24u);  // 001E6CEC mov ecx, [esp+0x24]
        W32(c.fs_base, c.ecx);  // 001E6CF0 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x30u;  // 001E6CF7 add esp, 0x30
        return Ret(c, 0x4);  // 001E6CFA ret 0x04
    }
    c.eax = c.ecx + 0xCu;  // 001E6CFD lea eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x2Cu);  // 001E6D00 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 001E6D04 pop edi
    c.esi = Pop(c);  // 001E6D05 pop esi
    W32(c.fs_base, c.ecx);  // 001E6D06 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x30u;  // 001E6D0D add esp, 0x30
    return Ret(c, 0x4);  // 001E6D10 ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0017F590) { KeyArrayMap_Construct(ctx); }
DECOMP_FUNC(0017FF50) { KeyArrayMap_Insert(ctx); }
DECOMP_FUNC(00180FD0) { KeyArrayMap_Insert3(ctx); }
DECOMP_FUNC(001E6C50) { IntMap_Insert(ctx); }

// ---- from scr_entfields.cpp ----
// The script's entity field accessors: small functions, one per field, that find an entity by its handle (the low 12
// bits index the handle table 0x97a968, {entity, serial} for 0x540 entities, the bits above must match the serial)
// and read or write one field of it, or of its +0x240 or +0x244 part. When the field callback of the accessor's kind
// is set (0x8d20e8 ... 0x8d2160: a debugger's or a recorder's hook) the value goes through it instead, as
// callback(object, field offset, &value). Also the path node strings of the vehicle paths (0x95c228).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, xmm0 and the x87 stack as the game leaves
// them, pushes land where the game's do, and calls are made at the game's stack depth with its return addresses.
namespace decomp {
namespace {

constexpr uint32_t kHandles = 0x0097A968;  // {entity, serial} for each of the 0x540 handles
constexpr uint32_t kZero = 0x0083EAFC;     // 0.0f
constexpr uint32_t kVecZero = 0x00922EB8;  // vec3_origin's x (0.0f)
constexpr uint32_t kStrInit = 0x0011D5D0;  // the script string made from a text (ecx the string; text, popped)
constexpr uint32_t kStrCopy = 0x0011D5E0;  // the script string made as a copy (ecx the string; source, popped)
constexpr uint32_t kStrSet = 0x0011D600;   // the script string set to another (ecx the string; source, popped)
constexpr uint32_t kStrFree = 0x0011D640;  // the script string released (ecx the string)
constexpr uint32_t kPathNodes = 0x0095C228;  // the vehicle path nodes (pointers)

uint32_t R32_scr_entfields(uint32_t a) { return kernel::R32(a); }
void W32_scr_entfields(uint32_t a, uint32_t v) { kernel::W32(a, v); }

// a call with its arguments pushed below esp and the game's return address; registers as the callee leaves them,
// esp back where it was
uint32_t Raw_scr_entfields(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    for (const uint32_t* p = args.end(); p != args.begin();) {
        c.esp -= 4;
        W32_scr_entfields(c.esp, *--p);
    }
    c.esp -= 4;
    W32_scr_entfields(c.esp, ret);
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
    return c.eax;
}

// the game's jmp to a function in place of its own ret: the function returns to the caller (esp at the return
// address); esp left there for the wrapper's return
void TailJump_scr_entfields(uint32_t fn) {
    X86Context& c = *t_ctx;
    const uint32_t esp = c.esp;
    {
        X86GuestFp guest_fp(c);
        x86_icall(c, kernel::g_base, fn);
    }
    c.esp = esp;
}

// the entity of a handle: eax the entity (true), or the game's registers where it gave up (false). ecx the handle's
// serial bits and edx the table's serial once the index is in range
bool Lookup(X86Context& c, uint32_t handle) {
    c.ecx = handle;
    c.eax = handle & 0xFFF;
    if (c.eax >= 0x540) return false;
    c.edx = R32_scr_entfields(kHandles + 4 + c.eax * 8);
    c.ecx >>= 12;
    if (c.ecx != c.edx) return false;
    c.eax = R32_scr_entfields(kHandles + c.eax * 8);
    return c.eax != 0;
}

// the same in the form the direct setters use: esi saved below esp (the game's push and pop around its compare),
// ecx kept as the handle and edx its serial bits; handle 0 refused
bool LookupKeep(X86Context& c, uint32_t handle, uint32_t esp) {
    c.ecx = handle;
    c.eax = handle & 0xFFF;
    if (c.eax >= 0x540) return false;
    W32_scr_entfields(esp - 4, c.esi);
    c.edx = handle >> 12;
    if (c.edx != R32_scr_entfields(kHandles + 4 + c.eax * 8)) return false;
    c.eax = R32_scr_entfields(kHandles + c.eax * 8);
    if (c.eax == 0) return false;
    return c.ecx != 0;
}

// the entity's part at sub (+0x240 or +0x244) in eax when sub is given; false when it has none
bool Part(X86Context& c, uint32_t sub) {
    if (sub == 0) return true;
    c.eax = R32_scr_entfields(c.eax + sub);
    return c.eax != 0;
}
}  // namespace

// Ent_GetInt (handle): the field's word, 0 for a handle without an entity (or part)
void Ent_GetInt(X86Context& c, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_entfields(esp0 + 4)) || !Part(c, sub)) {
        c.eax = 0;
        return;
    }
    c.ecx = R32_scr_entfields(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 4;
        Raw_scr_entfields(c.ecx, {c.eax, off, c.edx}, ret);
        c.eax = R32_scr_entfields(esp0 + 4);
        return;
    }
    c.eax = R32_scr_entfields(c.eax + off);
}

// Ent_GetFloat (handle): the field's float on the x87 stack, 0 for a handle without an entity (or part)
void Ent_GetFloat(X86Context& c, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_entfields(esp0 + 4)) || !Part(c, sub)) {
        x87_push(c, double(g(kZero)));
        return;
    }
    c.ecx = R32_scr_entfields(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 4;
        Raw_scr_entfields(c.ecx, {c.eax, off, c.edx}, ret);
        x87_push(c, double(kernel::G<float>(esp0 + 4)));
        return;
    }
    x87_push(c, double(kernel::G<float>(c.eax + off)));
}

// Ent_SetInt (handle, value): the field's word set. keep: the direct form (LookupKeep), else the plain lookup
void Ent_SetInt(X86Context& c, bool keep, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    const uint32_t handle = R32_scr_entfields(esp0 + 4);
    if (!(keep ? LookupKeep(c, handle, esp0) : Lookup(c, handle)) || !Part(c, sub)) return;
    c.ecx = R32_scr_entfields(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 8;
        Raw_scr_entfields(c.ecx, {c.eax, off, c.edx}, ret);
        return;
    }
    c.ecx = R32_scr_entfields(esp0 + 8);
    W32_scr_entfields(c.eax + off, c.ecx);
}

// Ent_SetFloat (handle, value): the field's float set (through xmm0, its upper lanes cleared). keep: the direct form
// (LookupKeep), else the plain lookup
void Ent_SetFloat(X86Context& c, bool keep, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    const uint32_t handle = R32_scr_entfields(esp0 + 4);
    if (!(keep ? LookupKeep(c, handle, esp0) : Lookup(c, handle)) || !Part(c, sub)) return;
    c.ecx = R32_scr_entfields(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 8;
        Raw_scr_entfields(c.ecx, {c.eax, off, c.edx}, ret);
        return;
    }
    c.xmm[0].u[0] = R32_scr_entfields(esp0 + 8);
    c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
    W32_scr_entfields(c.eax + off, c.xmm[0].u[0]);
}

// Ent_SetVec (handle, x, y, z): the field's three words set. keep: the direct form (LookupKeep), else the plain lookup
void Ent_SetVec(X86Context& c, bool keep, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    const uint32_t handle = R32_scr_entfields(esp0 + 4);
    if (!(keep ? LookupKeep(c, handle, esp0) : Lookup(c, handle)) || !Part(c, sub)) return;
    c.ecx = R32_scr_entfields(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 8;
        Raw_scr_entfields(c.ecx, {c.eax, off, c.edx}, ret);
        return;
    }
    c.ecx = R32_scr_entfields(esp0 + 8);
    c.eax += off;
    W32_scr_entfields(c.eax, c.ecx);
    c.edx = R32_scr_entfields(esp0 + 0x0C);
    W32_scr_entfields(c.eax + 4, c.edx);
    c.ecx = R32_scr_entfields(esp0 + 0x10);
    W32_scr_entfields(c.eax + 8, c.ecx);
}

// Ent_GetVec (out, handle): the field's three words copied to out (through a frame of three when the callback reads
// them), the zero vector for a handle without an entity (or part); eax out
void Ent_GetVec(X86Context& c, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp, frame = esp0 - 0x0C;
    if (!Lookup(c, R32_scr_entfields(esp0 + 8)) || !Part(c, sub)) {
        c.eax = R32_scr_entfields(esp0 + 4);
        c.xmm[0].u[0] = R32_scr_entfields(kVecZero);
        c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
        W32_scr_entfields(c.eax, c.xmm[0].u[0]);
        W32_scr_entfields(c.eax + 4, c.xmm[0].u[0]);
        W32_scr_entfields(c.eax + 8, c.xmm[0].u[0]);
        return;
    }
    c.ecx = R32_scr_entfields(cb);
    if (c.ecx != 0) {
        c.xmm[0].u[0] = R32_scr_entfields(kVecZero);
        c.xmm[0].u[1] = c.xmm[0].u[2] = c.xmm[0].u[3] = 0;
        c.edx = frame;
        c.esp = frame;
        const uint32_t fn = c.ecx, ent = c.eax;
        // the game pushes the arguments, then fills the frame above them
        W32_scr_entfields(frame - 4, c.edx);
        W32_scr_entfields(frame - 8, off);
        W32_scr_entfields(frame - 12, ent);
        W32_scr_entfields(frame, c.xmm[0].u[0]);
        W32_scr_entfields(frame + 4, c.xmm[0].u[0]);
        W32_scr_entfields(frame + 8, c.xmm[0].u[0]);
        c.esp = frame - 12;
        Raw_scr_entfields(fn, {}, ret);
        c.eax = R32_scr_entfields(esp0 + 4);
        c.edx = R32_scr_entfields(frame);
        c.ecx = c.eax;
        W32_scr_entfields(c.ecx, c.edx);
        c.edx = R32_scr_entfields(frame + 4);
        W32_scr_entfields(c.ecx + 4, c.edx);
        c.edx = R32_scr_entfields(frame + 8);
        W32_scr_entfields(c.ecx + 8, c.edx);
        c.esp = esp0;
        return;
    }
    c.ecx = c.eax + off;
    c.eax = R32_scr_entfields(esp0 + 4);
    W32_scr_entfields(frame - 4, c.esi);
    c.edx = c.eax;
    W32_scr_entfields(c.edx, R32_scr_entfields(c.ecx));
    W32_scr_entfields(c.edx + 4, R32_scr_entfields(c.ecx + 4));
    c.ecx = R32_scr_entfields(c.ecx + 8);
    W32_scr_entfields(c.edx + 8, c.ecx);
}

// Ent_SetString (handle, string by value): the field's script string set to the argument, which is released after
// (the game's tail jump into the string's release). keep: the direct form (LookupKeep)
void Ent_SetString(X86Context& c, bool keep, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret_cb,
                   uint32_t ret_set) {
    const uint32_t esp0 = c.esp;
    const uint32_t handle = R32_scr_entfields(esp0 + 4);
    if ((keep ? LookupKeep(c, handle, esp0) : Lookup(c, handle)) && Part(c, sub)) {
        c.ecx = R32_scr_entfields(cb);
        if (c.ecx != 0) {
            c.edx = esp0 + 8;
            Raw_scr_entfields(c.ecx, {c.eax, off, c.edx}, ret_cb);
        } else {
            c.ecx = esp0 + 8;
            const uint32_t field = c.eax + off;
            c.esp = esp0 - 4;
            W32_scr_entfields(c.esp, c.ecx);
            c.ecx = field;
            Raw_scr_entfields(kStrSet, {}, ret_set);
            c.esp = esp0;
        }
    }
    c.ecx = esp0 + 8;
    TailJump_scr_entfields(kStrFree);
}

// Ent_GetString (out, handle): out made as a copy of the field's script string (through a local string the callback
// fills, in the handle's slot), an empty string for a handle without an entity (or part); eax out.
// rets: the return addresses of the local's making, the callback, the copy, the local's release, the direct copy and
// the empty string's making
void Ent_GetString(X86Context& c, uint32_t sub, uint32_t cb, uint32_t off, const uint32_t (&rets)[6]) {
    const uint32_t esp0 = c.esp, esi0 = c.esi, edi0 = c.edi;
    W32_scr_entfields(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    // the lookup; without a part the game loads the entity into esi and keeps the index in eax
    bool found = false;
    c.ecx = R32_scr_entfields(esp0 + 8);
    c.eax = c.ecx & 0xFFF;
    if (c.eax < 0x540) {
        c.edx = R32_scr_entfields(kHandles + 4 + c.eax * 8);
        c.ecx >>= 12;
        if (c.ecx == c.edx) {
            if (sub != 0) {
                c.eax = R32_scr_entfields(kHandles + c.eax * 8);
                if (c.eax != 0) {
                    c.esi = R32_scr_entfields(c.eax + sub);
                    found = c.esi != 0;
                }
            } else {
                c.esi = R32_scr_entfields(kHandles + c.eax * 8);
                found = c.esi != 0;
            }
        }
    }
    if (!found) {
        c.esi = R32_scr_entfields(esp0 + 4);
        c.esp = esp0 - 8;
        W32_scr_entfields(c.esp, 0);
        c.ecx = c.esi;
        Raw_scr_entfields(kStrInit, {}, rets[5]);
        c.eax = c.esi;
        c.esi = esi0;
        c.esp = esp0;
        return;
    }
    W32_scr_entfields(esp0 - 8, c.edi);
    c.esp = esp0 - 8;
    c.edi = R32_scr_entfields(cb);
    if (c.edi != 0) {
        c.esp = esp0 - 12;
        W32_scr_entfields(c.esp, 0);
        c.ecx = esp0 + 8;
        Raw_scr_entfields(kStrInit, {}, rets[0]);
        c.esp = esp0 - 8;
        c.eax = esp0 + 8;
        Raw_scr_entfields(c.edi, {c.esi, off, c.eax}, rets[1]);
        c.esi = R32_scr_entfields(esp0 + 4);
        c.ecx = esp0 + 8;
        c.esp = esp0 - 12;
        W32_scr_entfields(c.esp, c.ecx);
        c.ecx = c.esi;
        Raw_scr_entfields(kStrCopy, {}, rets[2]);
        c.esp = esp0 - 8;
        c.ecx = esp0 + 8;
        Raw_scr_entfields(kStrFree, {}, rets[3]);
    } else {
        c.esi += off;
        c.esp = esp0 - 12;
        W32_scr_entfields(c.esp, c.esi);
        c.esi = R32_scr_entfields(esp0 + 4);
        c.ecx = c.esi;
        Raw_scr_entfields(kStrCopy, {}, rets[4]);
    }
    c.edi = edi0;
    c.eax = c.esi;
    c.esi = esi0;
    c.esp = esp0;
}

// Ent_GetWord (out, handle): the part's word copied to out (the callback reads it into the handle's slot, cleared
// first), 0 for a handle without an entity or part; eax out
void Ent_GetWord(X86Context& c, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_entfields(esp0 + 8)) || !Part(c, sub)) {
        c.eax = R32_scr_entfields(esp0 + 4);
        W32_scr_entfields(c.eax, 0);
        return;
    }
    c.ecx = R32_scr_entfields(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 8;
        const uint32_t fn = c.ecx, ent = c.eax;
        W32_scr_entfields(esp0 - 4, c.edx);
        W32_scr_entfields(esp0 - 8, off);
        W32_scr_entfields(esp0 - 12, ent);
        W32_scr_entfields(esp0 + 8, 0);
        c.esp = esp0 - 12;
        Raw_scr_entfields(fn, {}, ret);
        c.esp = esp0;
        c.eax = R32_scr_entfields(esp0 + 4);
        c.ecx = R32_scr_entfields(esp0 + 8);
        W32_scr_entfields(c.eax, c.ecx);
        return;
    }
    c.edx = R32_scr_entfields(c.eax + off);
    c.eax = R32_scr_entfields(esp0 + 4);
    W32_scr_entfields(c.eax, c.edx);
}

// Ent_SetNarrow (handle, value): the field's byte (size 1) or 16-bit word (size 2) set from the low part of the
// argument (through cl or cx)
void Ent_SetNarrow(X86Context& c, uint32_t size, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    if (!Lookup(c, R32_scr_entfields(esp0 + 4)) || !Part(c, sub)) return;
    c.ecx = R32_scr_entfields(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 8;
        Raw_scr_entfields(c.ecx, {c.eax, off, c.edx}, ret);
        return;
    }
    if (size == 1) {
        c.ecx = (c.ecx & 0xFFFFFF00u) | kernel::G<uint8_t>(esp0 + 8);
        kernel::G<uint8_t>(c.eax + off) = uint8_t(c.ecx);
    } else {
        c.ecx = (c.ecx & 0xFFFF0000u) | kernel::G<uint16_t>(esp0 + 8);
        kernel::G<uint16_t>(c.eax + off) = uint16_t(c.ecx);
    }
}

// Ent_GetNarrow (handle): the field's byte (size 1) or 16-bit word (size 2) in al or ax, the rest of eax as the game
// leaves it; 0 for a handle without an entity or part. The callback reads the value into the handle's slot
void Ent_GetNarrow(X86Context& c, uint32_t size, uint32_t sub, uint32_t cb, uint32_t off, uint32_t ret) {
    const uint32_t esp0 = c.esp;
    const uint32_t mask = size == 1 ? 0xFFu : 0xFFFFu;
    const auto load = [&](uint32_t a) {
        return size == 1 ? uint32_t(kernel::G<uint8_t>(a)) : uint32_t(kernel::G<uint16_t>(a));
    };
    if (!Lookup(c, R32_scr_entfields(esp0 + 4)) || !Part(c, sub)) {
        c.eax &= ~mask;
        return;
    }
    c.ecx = R32_scr_entfields(cb);
    if (c.ecx != 0) {
        c.edx = esp0 + 4;
        Raw_scr_entfields(c.ecx, {c.eax, off, c.edx}, ret);
        c.eax = (c.eax & ~mask) | load(esp0 + 4);
        return;
    }
    c.eax = (c.eax & ~mask) | load(c.eax + off);
}

// VehPathNode_GetString (out, node index): out made as a copy of the node's script string at off (+4 its name, +0x10
// its target), an empty string for index -1 or a missing node; eax out
void VehPathNode_GetString(X86Context& c, uint32_t off, uint32_t ret_copy, uint32_t ret_empty) {
    const uint32_t esp0 = c.esp, esi0 = c.esi;
    c.ecx = R32_scr_entfields(esp0 + 8);
    c.eax = R32_scr_entfields(c.ecx * 4 + kPathNodes);
    W32_scr_entfields(esp0 - 4, c.esi);
    c.esp = esp0 - 4;
    c.esi = R32_scr_entfields(esp0 + 4);
    if (c.eax != 0 && c.ecx != 0xFFFFFFFFu) {
        c.eax += off;
        c.esp = esp0 - 8;
        W32_scr_entfields(c.esp, c.eax);
        c.ecx = c.esi;
        Raw_scr_entfields(kStrCopy, {}, ret_copy);
    } else {
        c.esp = esp0 - 8;
        W32_scr_entfields(c.esp, 0);
        c.ecx = c.esi;
        Raw_scr_entfields(kStrInit, {}, ret_empty);
    }
    c.eax = c.esi;
    c.esi = esi0;
    c.esp = esp0;
}
}  // namespace
#define ENT_GET_INT(addr, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                      \
        decomp::Ent_GetInt(ctx, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);            \
    }
#define ENT_GET_FLOAT(addr, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                        \
        decomp::Ent_GetFloat(ctx, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);              \
    }
#define ENT_SET_INT(addr, keep, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                            \
        decomp::Ent_SetInt(ctx, keep, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);                  \
    }
#define ENT_SET_FLOAT(addr, keep, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                              \
        decomp::Ent_SetFloat(ctx, keep, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);              \
    }
#define ENT_SET_VEC(addr, keep, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                            \
        decomp::Ent_SetVec(ctx, keep, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);       \
    }
#define ENT_GET_VEC(addr, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                      \
        decomp::Ent_GetVec(ctx, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);       \
    }
#define ENT_SET_STRING(addr, keep, sub, cb, off, ret_cb, ret_set) \
    DECOMP_FUNC(addr) {                                           \
        decomp::Ent_SetString(ctx, keep, sub, cb, off, ret_cb, ret_set); \
        decomp::ReturnCdecl(ctx);                                 \
    }
#define ENT_GET_STRING(addr, sub, cb, off, r0, r1, r2, r3, r4, r5)       \
    DECOMP_FUNC(addr) {                                                  \
        static const uint32_t rets[6] = {r0, r1, r2, r3, r4, r5};        \
        decomp::Ent_GetString(ctx, sub, cb, off, rets);                  \
        decomp::ReturnCdecl(ctx);                                        \
    }
#define ENT_GET_WORD(addr, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                       \
        decomp::Ent_GetWord(ctx, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);             \
    }
#define ENT_SET_NARROW(addr, size, sub, cb, off, ret) \
    DECOMP_FUNC(addr) {                               \
        decomp::Ent_SetNarrow(ctx, size, sub, cb, off, ret); \
        decomp::ReturnCdecl(ctx);                     \
    }
#define ENT_GET_NARROW(addr, size, sub, cb, off, ret) \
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

// ---- from scr_fields.cpp ----
// The script object's named fields (key tables keyed by a name's hash): the small functions the game has one copy of
// for each field, which give a field its "undefined" value when it is missing (an int, a float, a byte, 0, a
// string), and which tell whether a field is set (an int or a float other than the undefined value, a non-empty
// string, a word other than 0). The copies of one kind differ only in the name hash, the undefined value they use and
// their own return addresses, so one function per kind takes those, and the DECOMP_FUNC lines at the bottom are the
// table of copies.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction: registers, pushes and the game's return addresses (each copy's start plus the
// same offsets) as in its code. The callees: GScr_GetEntScriptObject (0x11db20, cdecl: the entity's key table or 0),
// ScriptKeyTable_Find (0x11db70, thiscall (key): the value's address or 0), the key table's set (0x11ea10, thiscall
// (key, value)), the entity test through the pointer at 0x922214 (cdecl (ent)), and for strings the key table's
// string get (0x52bd10, thiscall (out, key): out), the string field's default (0x458da0 or another, thiscall (key))
// and ScriptString_Release (0x11d640, thiscall).
namespace decomp {
namespace {
using namespace regs;

constexpr uint32_t kEmptyKeyTable = 0x00922E94;  // the key table of an entity that has none
constexpr uint32_t kGetScriptObject = 0x0011DB20;
constexpr uint32_t kKeyTableFind = 0x0011DB70;
constexpr uint32_t kKeyTableSet = 0x0011EA10;
constexpr uint32_t kKeyTableGetString = 0x0052BD10;
constexpr uint32_t kScriptStringRelease = 0x0011D640;
constexpr uint32_t kEntityTestPtr = 0x00922214;
constexpr uint32_t kUndefinedFloat = 0x00922EAC;
constexpr uint32_t kUndefinedByte = 0x00922ED0;

// ---- giving a missing field its undefined value (ent) ----

// the entity's key table into esi (0x11db20 on the argument at [esp+arg]), the empty table when it has none
void TableIntoEsi(X86Context& c, uint32_t arg, uint32_t ret) {
    c.eax = R32(c.esp + arg);
    Push(c, c.esi);
    Push(c, c.eax);
    CallAt(c, kGetScriptObject, ret);
    c.esi = c.eax;
    c.esp += 4;
    if (c.esi == 0) c.esi = kEmptyKeyTable;
}

// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt(X86Context& c, uint32_t start, uint32_t hash, uint32_t def) {
    TableIntoEsi(c, 4, start + 0x0B);
    Push(c, hash);
    c.ecx = c.esi;
    CallAt(c, kKeyTableFind, start + 0x25);
    if (c.eax == 0) {
        c.eax = R32(def);
        Push(c, c.eax);
        Push(c, hash);
        c.ecx = c.esi;
        CallAt(c, kKeyTableSet, start + 0x3B);
    }
    c.esi = Pop(c);
    Ret(c);
}

// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero(X86Context& c, uint32_t start, uint32_t hash) {
    TableIntoEsi(c, 4, start + 0x0B);
    Push(c, hash);
    c.ecx = c.esi;
    CallAt(c, kKeyTableFind, start + 0x25);
    if (c.eax == 0) {
        Push(c, c.eax);
        Push(c, hash);
        c.ecx = c.esi;
        CallAt(c, kKeyTableSet, start + 0x36);
    }
    c.esi = Pop(c);
    Ret(c);
}

// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat(X86Context& c, uint32_t start, uint32_t hash) {
    Push(c, c.ecx);
    TableIntoEsi(c, 8, start + 0x0C);
    Push(c, hash);
    c.ecx = c.esi;
    CallAt(c, kKeyTableFind, start + 0x26);
    if (c.eax == 0) {
        LoadSS(c, 0, R32(kUndefinedFloat));
        W32(c.esp + 4, c.xmm[0].u[0]);
        c.ecx = R32(c.esp + 4);
        Push(c, c.ecx);
        Push(c, hash);
        c.ecx = c.esi;
        CallAt(c, kKeyTableSet, start + 0x49);
    }
    c.esi = Pop(c);
    c.ecx = Pop(c);
    Ret(c);
}

// ScrField_InitByte (ent): the same with the undefined byte (0x922ed0), stored into the low byte of a stack slot (the
// pushed ecx) and passed as that whole word
void ScrField_InitByte(X86Context& c, uint32_t start, uint32_t hash) {
    Push(c, c.ecx);
    TableIntoEsi(c, 8, start + 0x0C);
    Push(c, hash);
    c.ecx = c.esi;
    CallAt(c, kKeyTableFind, start + 0x26);
    if (c.eax == 0) {
        SetLow8(c.ecx, R8(kUndefinedByte));
        W8(c.esp + 4, uint8_t(c.ecx));
        c.edx = R32(c.esp + 4);
        Push(c, c.edx);
        Push(c, hash);
        c.ecx = c.esi;
        CallAt(c, kKeyTableSet, start + 0x45);
    }
    c.esi = Pop(c);
    c.ecx = Pop(c);
    Ret(c);
}

// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString(X86Context& c, uint32_t start, uint32_t hash, uint32_t setter) {
    c.eax = R32(c.esp + 4);
    Push(c, c.eax);
    CallAt(c, kGetScriptObject, start + 0x0A);
    c.esp += 4;
    if (c.eax == 0) c.eax = kEmptyKeyTable;
    Push(c, hash);
    c.ecx = c.eax;
    CallAt(c, setter, start + 0x22);
    Ret(c);
}

// ---- whether a field is set (out, ent): out gets the answer, eax out ----

// the start of each test: the entity test (through 0x922214) and the key table, with esi saved (and ecx too when
// keep_ecx: a stack slot); false when either fails (out set to false and the function returned)
bool TestTable(X86Context& c, bool keep_ecx, uint32_t start) {
    const uint32_t d = keep_ecx ? 1 : 0;
    if (keep_ecx) Push(c, c.ecx);
    Push(c, c.esi);
    c.esi = R32(c.esp + 0xC + d * 4);
    Push(c, c.esi);
    CallAt(c, R32(kEntityTestPtr), start + 0x0C + d);
    c.esp += 4;
    if (c.eax != 0) {
        Push(c, c.esi);
        CallAt(c, kGetScriptObject, start + 0x19 + d);
        c.esp += 4;
        if (c.eax != 0) return true;
    }
    c.eax = R32(c.esp + 8 + d * 4);
    W8(c.eax, 0);
    c.esi = Pop(c);
    if (keep_ecx) c.ecx = Pop(c);
    Ret(c);
    return false;
}

// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet(X86Context& c, uint32_t start, uint32_t hash, uint32_t def) {
    if (!TestTable(c, false, start)) return;
    Push(c, hash);
    c.ecx = c.eax;
    CallAt(c, kKeyTableFind, start + 0x35);
    c.ecx = R32(def);
    c.eax = c.eax != 0 ? R32(c.eax) : c.ecx;
    const bool set = c.eax != c.ecx;
    c.eax = R32(c.esp + 8);
    SetLow8(c.ecx, set ? 1 : 0);
    W8(c.eax, uint8_t(c.ecx));
    c.esi = Pop(c);
    Ret(c);
}

// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet(X86Context& c, uint32_t start, uint32_t hash) {
    if (!TestTable(c, true, start)) return;
    Push(c, hash);
    c.ecx = c.eax;
    CallAt(c, kKeyTableFind, start + 0x37);
    LoadSS(c, 0, R32(kUndefinedFloat));
    if (c.eax != 0) {
        c.eax = R32(c.eax);
    } else {
        W32(c.esp + 4, c.xmm[0].u[0]);
        c.eax = R32(c.esp + 4);
    }
    W32(c.esp + 4, c.eax);
    LoadSS(c, 1, R32(c.esp + 4));
    const float v = c.xmm[1].f[0], u = c.xmm[0].f[0];
    const bool equal = v == u;  // ordered and equal: ZF set, PF clear (a NaN sets both: not equal here)
    c.eax = equal ? 0 : 1;
    c.eax = R32(c.esp + 0xC);
    SetLow8(c.ecx, equal ? 0 : 1);
    W8(c.eax, uint8_t(c.ecx));
    c.esi = Pop(c);
    c.ecx = Pop(c);
    Ret(c);
}

// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet(X86Context& c, uint32_t start, uint32_t hash) {
    if (!TestTable(c, true, start)) return;
    Push(c, hash);
    c.ecx = c.esp + 8;
    Push(c, c.ecx);
    c.ecx = c.eax;
    CallAt(c, kKeyTableGetString, start + 0x3C);
    c.ecx = R32(c.eax);
    c.esi = R32(c.esp + 0xC);
    SetLow8(c.edx, c.ecx != 0 ? 1 : 0);
    c.ecx = c.esp + 4;
    W8(c.esi, uint8_t(c.edx));
    CallAt(c, kScriptStringRelease, start + 0x52);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ecx = Pop(c);
    Ret(c);
}

constexpr uint32_t kUndefinedInt = 0x00922EC0;
}  // namespace
}  // namespace

using namespace decomp;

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
DECOMP_FUNC(0012DA10) { ScrField_InitInt(ctx, 0x0012DA10, 0x147BEB00, kUndefinedInt); }
DECOMP_FUNC(0012DC90) { ScrField_InitByte(ctx, 0x0012DC90, 0x0FC14A52); }
DECOMP_FUNC(0012DD40) { ScrField_InitByte(ctx, 0x0012DD40, 0x2EECEFB8); }
DECOMP_FUNC(0012DF40) { ScrField_InitInt(ctx, 0x0012DF40, 0x54E90118, kUndefinedInt); }
DECOMP_FUNC(0012DFE0) { ScrField_InitFloat(ctx, 0x0012DFE0, 0x166FE566); }
DECOMP_FUNC(0012E100) { ScrField_IsIntSet(ctx, 0x0012E100, 0x06F63273, kUndefinedInt); }
DECOMP_FUNC(0012E2A0) { ScrField_InitFloat(ctx, 0x0012E2A0, 0x515816FA); }
DECOMP_FUNC(0012E2F0) { ScrField_IsFloatSet(ctx, 0x0012E2F0, 0x515816FA); }
DECOMP_FUNC(0012E510) { ScrField_IsIntSet(ctx, 0x0012E510, 0xC904BB71, kUndefinedInt); }
DECOMP_FUNC(0012EC30) { ScrField_InitZero(ctx, 0x0012EC30, 0x095A5675); }
DECOMP_FUNC(001469C0) { ScrField_InitString(ctx, 0x001469C0, 0x0030B1C2, 0x0045CD50); }

// ---- from skiplist_find.cpp ----
// Skip list searches of the engine's caches (textures, animations, shaders): 32-byte keys compared word by word.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// nglTextureList_Find: the texture skip list (this+4) searched for the 32-byte key given (ret 4): from the top level down, each node's item compared word by word with its key at +0x54; the item when equal, else 0
void nglTextureList_Find(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx + 0x4u;  // 00063DA0 add ecx, 0x04
    goto loc_00063DB0;  // 00063DA3 jmp 0x00063DB0
loc_00063DB0:
    c.eax = R32(c.ecx + 0x8u);  // 00063DB0 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x8u;  // 00063DB3 sub esp, 0x08
    if (c.eax == 0) {  // 00063DB8 jnz 0x00063DC0
        c.esp = c.esp + 0x8u;  // 00063DBA add esp, 0x08
        return Ret(c, 0x4);  // 00063DBD ret 0x04
    }
    c.ecx = R32(c.ecx + 0xCu);  // 00063DC0 mov ecx, [ecx+0x0C]
    Push(c, c.ebx);  // 00063DC3 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00063DC4 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00063DC8 push ebp
    Push(c, c.esi);  // 00063DC9 push esi
    W32(c.esp + 0x10u, c.eax);  // 00063DCA mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.ecx);  // 00063DCE mov [esp+0x0C], ecx
    Push(c, c.edi);  // 00063DD2 push edi
loc_00063DD3:
    c.eax = R32(c.esp + 0x14u);  // 00063DD3 mov eax, [esp+0x14]
    c.esi = R32(c.eax + c.ecx * 4 + 0x4u);  // 00063DD7 mov esi, [eax+ecx*4+0x04]
    if (c.esi == 0) goto loc_00063E2E;  // 00063DDD jz 0x00063E2E
loc_00063DE0:
    c.ecx = R32(c.esi);  // 00063DE0 mov ecx, [esi]
    c.ecx = c.ecx + 0x54u;  // 00063DE2 add ecx, 0x54
    c.edi = c.ecx;  // 00063DE5 mov edi, ecx
    c.eax = 0u;  // 00063DE7 xor eax, eax
    c.edx = c.ebx;  // 00063DE9 mov edx, ebx
    c.edi = c.edi - c.ebx;  // 00063DEB sub edi, ebx
    c.ecx = c.ecx;  // 00063DED lea ecx, [ecx]
loc_00063DF0:
    c.ebp = R32(c.edi + c.edx * 1);  // 00063DF0 mov ebp, [edi+edx*1]
    if (c.ebp != R32(c.edx)) goto loc_00063E0C;  // 00063DF5 jnz 0x00063E0C
    c.eax = c.eax + 1u;  // 00063DF7 inc eax
    c.edx = c.edx + 0x4u;  // 00063DF8 add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00063DF0;  // 00063DFE jl 0x00063DF0
loc_00063E00:
    c.eax = R32(c.esi);  // 00063E00 mov eax, [esi]
    c.edi = Pop(c);  // 00063E02 pop edi
    c.esi = Pop(c);  // 00063E03 pop esi
    c.ebp = Pop(c);  // 00063E04 pop ebp
    c.ebx = Pop(c);  // 00063E05 pop ebx
    c.esp = c.esp + 0x8u;  // 00063E06 add esp, 0x08
    return Ret(c, 0x4);  // 00063E09 ret 0x04
loc_00063E0C:
    c.ecx = R32(c.ecx + c.eax * 4);  // 00063E0C mov ecx, [ecx+eax*4]
    c.eax = (R32(c.ebx+c.eax*4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 00063E0F cmp [ebx+eax*4], ecx / 00063E12 sbb eax, eax
    c.eax = c.eax & 0x2u;  // 00063E14 and eax, 0x02
    c.eax = c.eax - 1u;  // 00063E17 dec eax
    if (c.eax == 0) goto loc_00063E00;  // 00063E18 jz 0x00063E00
    if (int32_t(c.eax) > 0) goto loc_00063E2E;  // 00063E1C jnle 0x00063E2E
    c.edx = R32(c.esp + 0x10u);  // 00063E1E mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 00063E22 mov [esp+0x14], esi
    c.esi = R32(c.esi + c.edx * 4 + 0x4u);  // 00063E26 mov esi, [esi+edx*4+0x04]
    if (c.esi != 0) goto loc_00063DE0;  // 00063E2C jnz 0x00063DE0
loc_00063E2E:
    c.ecx = R32(c.esp + 0x10u);  // 00063E2E mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00063E32 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00063E33 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) goto loc_00063DD3;  // 00063E37 jns 0x00063DD3
    if (c.esi == 0) goto loc_00063E60;  // 00063E3B jz 0x00063E60
    c.esi = R32(c.esi);  // 00063E3D mov esi, [esi]
    c.ecx = 0u;  // 00063E3F xor ecx, ecx
    c.edx = c.esi + 0x54u;  // 00063E41 lea edx, [esi+0x54]
loc_00063E44:
    c.eax = R32(c.edx);  // 00063E44 mov eax, [edx]
    if (c.eax != R32(c.ebx + c.ecx * 4)) goto loc_00063E60;  // 00063E49 jnz 0x00063E60
    c.ecx = c.ecx + 1u;  // 00063E4B inc ecx
    c.edx = c.edx + 0x4u;  // 00063E4C add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00063E44;  // 00063E52 jl 0x00063E44
    c.edi = Pop(c);  // 00063E54 pop edi
    c.eax = c.esi;  // 00063E55 mov eax, esi
    c.esi = Pop(c);  // 00063E57 pop esi
    c.ebp = Pop(c);  // 00063E58 pop ebp
    c.ebx = Pop(c);  // 00063E59 pop ebx
    c.esp = c.esp + 0x8u;  // 00063E5A add esp, 0x08
    return Ret(c, 0x4);  // 00063E5D ret 0x04
loc_00063E60:
    c.edi = Pop(c);  // 00063E60 pop edi
    c.esi = Pop(c);  // 00063E61 pop esi
    c.ebp = Pop(c);  // 00063E62 pop ebp
    c.eax = 0u;  // 00063E63 xor eax, eax
    c.ebx = Pop(c);  // 00063E65 pop ebx
    c.esp = c.esp + 0x8u;  // 00063E66 add esp, 0x08
    return Ret(c, 0x4);  // 00063E69 ret 0x04
}

// nglSkipList_FindFrom: the rest of a skip list search entered with the head in eax and the list in ecx (ret 4, the caller's 8-byte frame): the item whose 32-byte key at +0x54 equals the key given, else 0
void nglSkipList_FindFrom(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.ecx + 0xCu);  // 00064090 mov ecx, [ecx+0x0C]
    Push(c, c.ebx);  // 00064093 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00064094 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00064098 push ebp
    Push(c, c.esi);  // 00064099 push esi
    W32(c.esp + 0x10u, c.eax);  // 0006409A mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.ecx);  // 0006409E mov [esp+0x0C], ecx
    Push(c, c.edi);  // 000640A2 push edi
loc_000640A3:
    c.eax = R32(c.esp + 0x14u);  // 000640A3 mov eax, [esp+0x14]
    c.edx = R32(c.eax + c.ecx * 4 + 0x4u);  // 000640A7 mov edx, [eax+ecx*4+0x04]
    if (c.edx == 0) goto loc_000640FE;  // 000640AD jz 0x000640FE
loc_000640B0:
    c.edi = R32(c.edx);  // 000640B0 mov edi, [edx]
    c.esi = c.edi;  // 000640B2 mov esi, edi
    c.eax = 0u;  // 000640B4 xor eax, eax
    c.ecx = c.ebx;  // 000640B6 mov ecx, ebx
    c.esi = c.esi - c.ebx;  // 000640B8 sub esi, ebx
    c.ebx = c.ebx;  // 000640BA lea ebx, [ebx]
loc_000640C0:
    c.ebp = R32(c.esi + c.ecx * 1);  // 000640C0 mov ebp, [esi+ecx*1]
    if (c.ebp != R32(c.ecx)) goto loc_000640DC;  // 000640C5 jnz 0x000640DC
    c.eax = c.eax + 1u;  // 000640C7 inc eax
    c.ecx = c.ecx + 0x4u;  // 000640C8 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_000640C0;  // 000640CE jl 0x000640C0
loc_000640D0:
    c.eax = R32(c.edx);  // 000640D0 mov eax, [edx]
    c.edi = Pop(c);  // 000640D2 pop edi
    c.esi = Pop(c);  // 000640D3 pop esi
    c.ebp = Pop(c);  // 000640D4 pop ebp
    c.ebx = Pop(c);  // 000640D5 pop ebx
    c.esp = c.esp + 0x8u;  // 000640D6 add esp, 0x08
    return Ret(c, 0x4);  // 000640D9 ret 0x04
loc_000640DC:
    c.ecx = R32(c.edi + c.eax * 4);  // 000640DC mov ecx, [edi+eax*4]
    c.eax = (R32(c.ebx+c.eax*4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 000640DF cmp [ebx+eax*4], ecx / 000640E2 sbb eax, eax
    c.eax = c.eax & 0x2u;  // 000640E4 and eax, 0x02
    c.eax = c.eax - 1u;  // 000640E7 dec eax
    if (c.eax == 0) goto loc_000640D0;  // 000640E8 jz 0x000640D0
    if (int32_t(c.eax) > 0) goto loc_000640FE;  // 000640EC jnle 0x000640FE
    c.eax = R32(c.esp + 0x10u);  // 000640EE mov eax, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 000640F2 mov [esp+0x14], edx
    c.edx = R32(c.edx + c.eax * 4 + 0x4u);  // 000640F6 mov edx, [edx+eax*4+0x04]
    if (c.edx != 0) goto loc_000640B0;  // 000640FC jnz 0x000640B0
loc_000640FE:
    c.ecx = R32(c.esp + 0x10u);  // 000640FE mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00064102 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00064103 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) goto loc_000640A3;  // 00064107 jns 0x000640A3
    if (c.edx == 0) goto loc_00064131;  // 0006410B jz 0x00064131
    c.edx = R32(c.edx);  // 0006410D mov edx, [edx]
    c.esi = c.edx;  // 0006410F mov esi, edx
    c.ecx = 0u;  // 00064111 xor ecx, ecx
    c.esi = c.esi - c.ebx;  // 00064113 sub esi, ebx
loc_00064115:
    c.eax = R32(c.esi + c.ebx * 1);  // 00064115 mov eax, [esi+ebx*1]
    if (c.eax != R32(c.ebx)) goto loc_00064131;  // 0006411A jnz 0x00064131
    c.ecx = c.ecx + 1u;  // 0006411C inc ecx
    c.ebx = c.ebx + 0x4u;  // 0006411D add ebx, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00064115;  // 00064123 jl 0x00064115
    c.edi = Pop(c);  // 00064125 pop edi
    c.esi = Pop(c);  // 00064126 pop esi
    c.ebp = Pop(c);  // 00064127 pop ebp
    c.eax = c.edx;  // 00064128 mov eax, edx
    c.ebx = Pop(c);  // 0006412A pop ebx
    c.esp = c.esp + 0x8u;  // 0006412B add esp, 0x08
    return Ret(c, 0x4);  // 0006412E ret 0x04
loc_00064131:
    c.edi = Pop(c);  // 00064131 pop edi
    c.esi = Pop(c);  // 00064132 pop esi
    c.ebp = Pop(c);  // 00064133 pop ebp
    c.eax = 0u;  // 00064134 xor eax, eax
    c.ebx = Pop(c);  // 00064136 pop ebx
    c.esp = c.esp + 0x8u;  // 00064137 add esp, 0x08
    return Ret(c, 0x4);  // 0006413A ret 0x04
}

// nglSkipList_FindKeyed: a skip list (this+4) searched for the 32-byte key given (ret 4), each node's item's first word pointing at its key; the bottom candidate confirmed with 0x1b8f0; the item or 0
void nglSkipList_FindKeyed(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx + 0x4u;  // 00069F20 add ecx, 0x04
    goto loc_00069F30;  // 00069F23 jmp 0x00069F30
loc_00069F30:
    c.eax = R32(c.ecx + 0x8u);  // 00069F30 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x8u;  // 00069F33 sub esp, 0x08
    if (c.eax == 0) {  // 00069F38 jnz 0x00069F40
        c.esp = c.esp + 0x8u;  // 00069F3A add esp, 0x08
        return Ret(c, 0x4);  // 00069F3D ret 0x04
    }
    c.ecx = R32(c.ecx + 0xCu);  // 00069F40 mov ecx, [ecx+0x0C]
    Push(c, c.ebx);  // 00069F43 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00069F44 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00069F48 push ebp
    Push(c, c.esi);  // 00069F49 push esi
    W32(c.esp + 0x10u, c.eax);  // 00069F4A mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.ecx);  // 00069F4E mov [esp+0x0C], ecx
    Push(c, c.edi);  // 00069F52 push edi
loc_00069F53:
    c.eax = R32(c.esp + 0x14u);  // 00069F53 mov eax, [esp+0x14]
    c.edx = R32(c.eax + c.ecx * 4 + 0x4u);  // 00069F57 mov edx, [eax+ecx*4+0x04]
    if (c.edx == 0) goto loc_00069FAE;  // 00069F5D jz 0x00069FAE
loc_00069F60:
    c.ecx = R32(c.edx);  // 00069F60 mov ecx, [edx]
    c.edi = R32(c.ecx);  // 00069F62 mov edi, [ecx]
    c.esi = c.edi;  // 00069F64 mov esi, edi
    c.eax = 0u;  // 00069F66 xor eax, eax
    c.ecx = c.ebx;  // 00069F68 mov ecx, ebx
    c.esi = c.esi - c.ebx;  // 00069F6A sub esi, ebx
    c.esp = c.esp;  // 00069F6C lea esp, [esp]
loc_00069F70:
    c.ebp = R32(c.esi + c.ecx * 1);  // 00069F70 mov ebp, [esi+ecx*1]
    if (c.ebp != R32(c.ecx)) goto loc_00069F8C;  // 00069F75 jnz 0x00069F8C
    c.eax = c.eax + 1u;  // 00069F77 inc eax
    c.ecx = c.ecx + 0x4u;  // 00069F78 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00069F70;  // 00069F7E jl 0x00069F70
loc_00069F80:
    c.eax = R32(c.edx);  // 00069F80 mov eax, [edx]
    c.edi = Pop(c);  // 00069F82 pop edi
    c.esi = Pop(c);  // 00069F83 pop esi
    c.ebp = Pop(c);  // 00069F84 pop ebp
    c.ebx = Pop(c);  // 00069F85 pop ebx
    c.esp = c.esp + 0x8u;  // 00069F86 add esp, 0x08
    return Ret(c, 0x4);  // 00069F89 ret 0x04
loc_00069F8C:
    c.ecx = R32(c.edi + c.eax * 4);  // 00069F8C mov ecx, [edi+eax*4]
    c.eax = (R32(c.ebx+c.eax*4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 00069F8F cmp [ebx+eax*4], ecx / 00069F92 sbb eax, eax
    c.eax = c.eax & 0x2u;  // 00069F94 and eax, 0x02
    c.eax = c.eax - 1u;  // 00069F97 dec eax
    if (c.eax == 0) goto loc_00069F80;  // 00069F98 jz 0x00069F80
    if (int32_t(c.eax) > 0) goto loc_00069FAE;  // 00069F9C jnle 0x00069FAE
    c.eax = R32(c.esp + 0x10u);  // 00069F9E mov eax, [esp+0x10]
    W32(c.esp + 0x14u, c.edx);  // 00069FA2 mov [esp+0x14], edx
    c.edx = R32(c.edx + c.eax * 4 + 0x4u);  // 00069FA6 mov edx, [edx+eax*4+0x04]
    if (c.edx != 0) goto loc_00069F60;  // 00069FAC jnz 0x00069F60
loc_00069FAE:
    c.ecx = R32(c.esp + 0x10u);  // 00069FAE mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00069FB2 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00069FB3 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) goto loc_00069F53;  // 00069FB7 jns 0x00069F53
    if (c.edx == 0) goto loc_00069FD7;  // 00069FBB jz 0x00069FD7
    c.esi = R32(c.edx);  // 00069FBD mov esi, [edx]
    c.ecx = R32(c.esi);  // 00069FBF mov ecx, [esi]
    Push(c, c.ebx);  // 00069FC1 push ebx
    CallAt(c, 0x0001B8F0, 0x00069FC7);  // 00069FC2 call 0x0001B8F0
    if ((c.eax & 0xFF) == 0) goto loc_00069FD7;  // 00069FC9 jz 0x00069FD7
    c.edi = Pop(c);  // 00069FCB pop edi
    c.eax = c.esi;  // 00069FCC mov eax, esi
    c.esi = Pop(c);  // 00069FCE pop esi
    c.ebp = Pop(c);  // 00069FCF pop ebp
    c.ebx = Pop(c);  // 00069FD0 pop ebx
    c.esp = c.esp + 0x8u;  // 00069FD1 add esp, 0x08
    return Ret(c, 0x4);  // 00069FD4 ret 0x04
loc_00069FD7:
    c.edi = Pop(c);  // 00069FD7 pop edi
    c.esi = Pop(c);  // 00069FD8 pop esi
    c.ebp = Pop(c);  // 00069FD9 pop ebp
    c.eax = 0u;  // 00069FDA xor eax, eax
    c.ebx = Pop(c);  // 00069FDC pop ebx
    c.esp = c.esp + 0x8u;  // 00069FDD add esp, 0x08
    return Ret(c, 0x4);  // 00069FE0 ret 0x04
}

// AnimManager_SkipListFind10: a skip list (this+4) searched for the 32-byte key given (ret 4), each item's key at +0x10; the item when equal, else 0
void AnimManager_SkipListFind10(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx + 0x4u;  // 00083D10 add ecx, 0x04
    goto loc_00083F70;  // 00083D13 jmp 0x00083F70
loc_00083F70:
    c.eax = R32(c.ecx + 0x8u);  // 00083F70 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x8u;  // 00083F73 sub esp, 0x08
    if (c.eax == 0) {  // 00083F78 jnz 0x00083F80
        c.esp = c.esp + 0x8u;  // 00083F7A add esp, 0x08
        return Ret(c, 0x4);  // 00083F7D ret 0x04
    }
    c.ecx = R32(c.ecx + 0xCu);  // 00083F80 mov ecx, [ecx+0x0C]
    Push(c, c.ebx);  // 00083F83 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 00083F84 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 00083F88 push ebp
    Push(c, c.esi);  // 00083F89 push esi
    W32(c.esp + 0x10u, c.eax);  // 00083F8A mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.ecx);  // 00083F8E mov [esp+0x0C], ecx
    Push(c, c.edi);  // 00083F92 push edi
loc_00083F93:
    c.eax = R32(c.esp + 0x14u);  // 00083F93 mov eax, [esp+0x14]
    c.esi = R32(c.eax + c.ecx * 4 + 0x4u);  // 00083F97 mov esi, [eax+ecx*4+0x04]
    if (c.esi == 0) goto loc_00083FEE;  // 00083F9D jz 0x00083FEE
loc_00083FA0:
    c.ecx = R32(c.esi);  // 00083FA0 mov ecx, [esi]
    c.ecx = c.ecx + 0x10u;  // 00083FA2 add ecx, 0x10
    c.edi = c.ecx;  // 00083FA5 mov edi, ecx
    c.eax = 0u;  // 00083FA7 xor eax, eax
    c.edx = c.ebx;  // 00083FA9 mov edx, ebx
    c.edi = c.edi - c.ebx;  // 00083FAB sub edi, ebx
    c.ecx = c.ecx;  // 00083FAD lea ecx, [ecx]
loc_00083FB0:
    c.ebp = R32(c.edi + c.edx * 1);  // 00083FB0 mov ebp, [edi+edx*1]
    if (c.ebp != R32(c.edx)) goto loc_00083FCC;  // 00083FB5 jnz 0x00083FCC
    c.eax = c.eax + 1u;  // 00083FB7 inc eax
    c.edx = c.edx + 0x4u;  // 00083FB8 add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00083FB0;  // 00083FBE jl 0x00083FB0
loc_00083FC0:
    c.eax = R32(c.esi);  // 00083FC0 mov eax, [esi]
    c.edi = Pop(c);  // 00083FC2 pop edi
    c.esi = Pop(c);  // 00083FC3 pop esi
    c.ebp = Pop(c);  // 00083FC4 pop ebp
    c.ebx = Pop(c);  // 00083FC5 pop ebx
    c.esp = c.esp + 0x8u;  // 00083FC6 add esp, 0x08
    return Ret(c, 0x4);  // 00083FC9 ret 0x04
loc_00083FCC:
    c.ecx = R32(c.ecx + c.eax * 4);  // 00083FCC mov ecx, [ecx+eax*4]
    c.eax = (R32(c.ebx+c.eax*4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 00083FCF cmp [ebx+eax*4], ecx / 00083FD2 sbb eax, eax
    c.eax = c.eax & 0x2u;  // 00083FD4 and eax, 0x02
    c.eax = c.eax - 1u;  // 00083FD7 dec eax
    if (c.eax == 0) goto loc_00083FC0;  // 00083FD8 jz 0x00083FC0
    if (int32_t(c.eax) > 0) goto loc_00083FEE;  // 00083FDC jnle 0x00083FEE
    c.edx = R32(c.esp + 0x10u);  // 00083FDE mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 00083FE2 mov [esp+0x14], esi
    c.esi = R32(c.esi + c.edx * 4 + 0x4u);  // 00083FE6 mov esi, [esi+edx*4+0x04]
    if (c.esi != 0) goto loc_00083FA0;  // 00083FEC jnz 0x00083FA0
loc_00083FEE:
    c.ecx = R32(c.esp + 0x10u);  // 00083FEE mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00083FF2 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00083FF3 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) goto loc_00083F93;  // 00083FF7 jns 0x00083F93
    if (c.esi == 0) goto loc_00084020;  // 00083FFB jz 0x00084020
    c.esi = R32(c.esi);  // 00083FFD mov esi, [esi]
    c.ecx = 0u;  // 00083FFF xor ecx, ecx
    c.edx = c.esi + 0x10u;  // 00084001 lea edx, [esi+0x10]
loc_00084004:
    c.eax = R32(c.edx);  // 00084004 mov eax, [edx]
    if (c.eax != R32(c.ebx + c.ecx * 4)) goto loc_00084020;  // 00084009 jnz 0x00084020
    c.ecx = c.ecx + 1u;  // 0008400B inc ecx
    c.edx = c.edx + 0x4u;  // 0008400C add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00084004;  // 00084012 jl 0x00084004
    c.edi = Pop(c);  // 00084014 pop edi
    c.eax = c.esi;  // 00084015 mov eax, esi
    c.esi = Pop(c);  // 00084017 pop esi
    c.ebp = Pop(c);  // 00084018 pop ebp
    c.ebx = Pop(c);  // 00084019 pop ebx
    c.esp = c.esp + 0x8u;  // 0008401A add esp, 0x08
    return Ret(c, 0x4);  // 0008401D ret 0x04
loc_00084020:
    c.edi = Pop(c);  // 00084020 pop edi
    c.esi = Pop(c);  // 00084021 pop esi
    c.ebp = Pop(c);  // 00084022 pop ebp
    c.eax = 0u;  // 00084023 xor eax, eax
    c.ebx = Pop(c);  // 00084025 pop ebx
    c.esp = c.esp + 0x8u;  // 00084026 add esp, 0x08
    return Ret(c, 0x4);  // 00084029 ret 0x04
}

// AnimManager_SkipListFind8: a skip list (this+4) searched for the 32-byte key given (ret 4), each item's key at +0x08; the item when equal, else 0
void AnimManager_SkipListFind8(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx + 0x4u;  // 00083EE0 add ecx, 0x04
    goto loc_00084090;  // 00083EE3 jmp 0x00084090
loc_00084090:
    c.eax = R32(c.ecx + 0x8u);  // 00084090 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x8u;  // 00084093 sub esp, 0x08
    if (c.eax == 0) {  // 00084098 jnz 0x000840A0
        c.esp = c.esp + 0x8u;  // 0008409A add esp, 0x08
        return Ret(c, 0x4);  // 0008409D ret 0x04
    }
    c.ecx = R32(c.ecx + 0xCu);  // 000840A0 mov ecx, [ecx+0x0C]
    Push(c, c.ebx);  // 000840A3 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000840A4 mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 000840A8 push ebp
    Push(c, c.esi);  // 000840A9 push esi
    W32(c.esp + 0x10u, c.eax);  // 000840AA mov [esp+0x10], eax
    W32(c.esp + 0xCu, c.ecx);  // 000840AE mov [esp+0x0C], ecx
    Push(c, c.edi);  // 000840B2 push edi
loc_000840B3:
    c.eax = R32(c.esp + 0x14u);  // 000840B3 mov eax, [esp+0x14]
    c.esi = R32(c.eax + c.ecx * 4 + 0x4u);  // 000840B7 mov esi, [eax+ecx*4+0x04]
    if (c.esi == 0) goto loc_0008410E;  // 000840BD jz 0x0008410E
loc_000840C0:
    c.ecx = R32(c.esi);  // 000840C0 mov ecx, [esi]
    c.ecx = c.ecx + 0x8u;  // 000840C2 add ecx, 0x08
    c.edi = c.ecx;  // 000840C5 mov edi, ecx
    c.eax = 0u;  // 000840C7 xor eax, eax
    c.edx = c.ebx;  // 000840C9 mov edx, ebx
    c.edi = c.edi - c.ebx;  // 000840CB sub edi, ebx
    c.ecx = c.ecx;  // 000840CD lea ecx, [ecx]
loc_000840D0:
    c.ebp = R32(c.edi + c.edx * 1);  // 000840D0 mov ebp, [edi+edx*1]
    if (c.ebp != R32(c.edx)) goto loc_000840EC;  // 000840D5 jnz 0x000840EC
    c.eax = c.eax + 1u;  // 000840D7 inc eax
    c.edx = c.edx + 0x4u;  // 000840D8 add edx, 0x04
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_000840D0;  // 000840DE jl 0x000840D0
loc_000840E0:
    c.eax = R32(c.esi);  // 000840E0 mov eax, [esi]
    c.edi = Pop(c);  // 000840E2 pop edi
    c.esi = Pop(c);  // 000840E3 pop esi
    c.ebp = Pop(c);  // 000840E4 pop ebp
    c.ebx = Pop(c);  // 000840E5 pop ebx
    c.esp = c.esp + 0x8u;  // 000840E6 add esp, 0x08
    return Ret(c, 0x4);  // 000840E9 ret 0x04
loc_000840EC:
    c.ecx = R32(c.ecx + c.eax * 4);  // 000840EC mov ecx, [ecx+eax*4]
    c.eax = (R32(c.ebx+c.eax*4) < c.ecx) ? 0xFFFFFFFFu : 0u;  // 000840EF cmp [ebx+eax*4], ecx / 000840F2 sbb eax, eax
    c.eax = c.eax & 0x2u;  // 000840F4 and eax, 0x02
    c.eax = c.eax - 1u;  // 000840F7 dec eax
    if (c.eax == 0) goto loc_000840E0;  // 000840F8 jz 0x000840E0
    if (int32_t(c.eax) > 0) goto loc_0008410E;  // 000840FC jnle 0x0008410E
    c.edx = R32(c.esp + 0x10u);  // 000840FE mov edx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 00084102 mov [esp+0x14], esi
    c.esi = R32(c.esi + c.edx * 4 + 0x4u);  // 00084106 mov esi, [esi+edx*4+0x04]
    if (c.esi != 0) goto loc_000840C0;  // 0008410C jnz 0x000840C0
loc_0008410E:
    c.ecx = R32(c.esp + 0x10u);  // 0008410E mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00084112 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00084113 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) goto loc_000840B3;  // 00084117 jns 0x000840B3
    if (c.esi == 0) goto loc_00084140;  // 0008411B jz 0x00084140
    c.esi = R32(c.esi);  // 0008411D mov esi, [esi]
    c.ecx = 0u;  // 0008411F xor ecx, ecx
    c.edx = c.esi + 0x8u;  // 00084121 lea edx, [esi+0x08]
loc_00084124:
    c.eax = R32(c.edx);  // 00084124 mov eax, [edx]
    if (c.eax != R32(c.ebx + c.ecx * 4)) goto loc_00084140;  // 00084129 jnz 0x00084140
    c.ecx = c.ecx + 1u;  // 0008412B inc ecx
    c.edx = c.edx + 0x4u;  // 0008412C add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00084124;  // 00084132 jl 0x00084124
    c.edi = Pop(c);  // 00084134 pop edi
    c.eax = c.esi;  // 00084135 mov eax, esi
    c.esi = Pop(c);  // 00084137 pop esi
    c.ebp = Pop(c);  // 00084138 pop ebp
    c.ebx = Pop(c);  // 00084139 pop ebx
    c.esp = c.esp + 0x8u;  // 0008413A add esp, 0x08
    return Ret(c, 0x4);  // 0008413D ret 0x04
loc_00084140:
    c.edi = Pop(c);  // 00084140 pop edi
    c.esi = Pop(c);  // 00084141 pop esi
    c.ebp = Pop(c);  // 00084142 pop ebp
    c.eax = 0u;  // 00084143 xor eax, eax
    c.ebx = Pop(c);  // 00084145 pop ebx
    c.esp = c.esp + 0x8u;  // 00084146 add esp, 0x08
    return Ret(c, 0x4);  // 00084149 ret 0x04
}

// ShaderCache_Find: the shader cache's skip list (head this+4, top level this+0x10) searched for the 32-byte key given (ret 4), each node's key at its start; the node when equal, else 0
void ShaderCache_Find(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00093F10 sub esp, 0x08
    c.eax = R32(c.ecx + 0x4u);  // 00093F13 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x10u);  // 00093F16 mov ecx, [ecx+0x10]
    Push(c, c.ebx);  // 00093F19 push ebx
    Push(c, c.ebp);  // 00093F1A push ebp
    Push(c, c.esi);  // 00093F1B push esi
    Push(c, c.edi);  // 00093F1C push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00093F1D mov edi, [esp+0x1C]
    W32(c.esp + 0x10u, c.ecx);  // 00093F21 mov [esp+0x10], ecx
    c.ebx = c.ecx * 4 + 0x28u;  // 00093F25 lea ebx, [ecx*4+0x28]
loc_00093F2C:
    W32(c.esp + 0x14u, c.eax);  // 00093F2C mov [esp+0x14], eax
loc_00093F30:
    c.eax = R32(c.ebx + c.eax * 1);  // 00093F30 mov eax, [ebx+eax*1]
    c.esi = c.eax;  // 00093F33 mov esi, eax
    c.ecx = 0u;  // 00093F35 xor ecx, ecx
    c.edx = c.edi;  // 00093F37 mov edx, edi
    c.esi = c.esi - c.edi;  // 00093F39 sub esi, edi
    goto loc_00093F40;  // 00093F3B jmp 0x00093F40
loc_00093F40:
    c.ebp = R32(c.esi + c.edx * 1);  // 00093F40 mov ebp, [esi+edx*1]
    if (c.ebp == R32(c.edx)) {  // 00093F45 jnz 0x00093F5A
        c.ecx = c.ecx + 1u;  // 00093F47 inc ecx
        c.edx = c.edx + 0x4u;  // 00093F48 add edx, 0x04
        if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_00093F40;  // 00093F4E jl 0x00093F40
        c.edi = Pop(c);  // 00093F50 pop edi
        c.esi = Pop(c);  // 00093F51 pop esi
        c.ebp = Pop(c);  // 00093F52 pop ebp
        c.ebx = Pop(c);  // 00093F53 pop ebx
        c.esp = c.esp + 0x8u;  // 00093F54 add esp, 0x08
        return Ret(c, 0x4);  // 00093F57 ret 0x04
    }
    c.edx = R32(c.eax + c.ecx * 4);  // 00093F5A mov edx, [eax+ecx*4]
    c.ecx = (R32(c.edi+c.ecx*4) < c.edx) ? 0xFFFFFFFFu : 0u;  // 00093F5D cmp [edi+ecx*4], edx / 00093F60 sbb ecx, ecx
    c.ecx = c.ecx & 0x2u;  // 00093F62 and ecx, 0x02
    c.ecx = c.ecx - 1u;  // 00093F65 dec ecx
    if (c.ecx == 0) goto loc_00093FAC;  // 00093F66 jz 0x00093FAC
    if (int32_t(c.ecx) <= 0) goto loc_00093F2C;  // 00093F6A jle 0x00093F2C
    c.ecx = R32(c.esp + 0x10u);  // 00093F6C mov ecx, [esp+0x10]
    c.ecx = c.ecx - 1u;  // 00093F70 dec ecx
    c.ebx = c.ebx - 0x4u;  // 00093F71 sub ebx, 0x04
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00093F76 mov [esp+0x10], ecx
    if (int32_t(ua) >= 0) {  // 00093F7A jl 0x00093F82
        c.eax = R32(c.esp + 0x14u);  // 00093F7C mov eax, [esp+0x14]
        goto loc_00093F30;  // 00093F80 jmp 0x00093F30
    }
    c.esi = c.eax;  // 00093F82 mov esi, eax
    c.edx = 0u;  // 00093F84 xor edx, edx
    c.ecx = c.edi;  // 00093F86 mov ecx, edi
    c.esi = c.esi - c.edi;  // 00093F88 sub esi, edi
    c.ebx = c.ebx;  // 00093F8A lea ebx, [ebx]
loc_00093F90:
    c.edi = R32(c.ecx + c.esi * 1);  // 00093F90 mov edi, [ecx+esi*1]
    if (c.edi == R32(c.ecx)) {  // 00093F95 jnz 0x00093FAA
        c.edx = c.edx + 1u;  // 00093F97 inc edx
        c.ecx = c.ecx + 0x4u;  // 00093F98 add ecx, 0x04
        if (int32_t(c.edx) < int32_t(0x8u)) goto loc_00093F90;  // 00093F9E jl 0x00093F90
        c.edi = Pop(c);  // 00093FA0 pop edi
        c.esi = Pop(c);  // 00093FA1 pop esi
        c.ebp = Pop(c);  // 00093FA2 pop ebp
        c.ebx = Pop(c);  // 00093FA3 pop ebx
        c.esp = c.esp + 0x8u;  // 00093FA4 add esp, 0x08
        return Ret(c, 0x4);  // 00093FA7 ret 0x04
    }
    c.eax = 0u;  // 00093FAA xor eax, eax
loc_00093FAC:
    c.edi = Pop(c);  // 00093FAC pop edi
    c.esi = Pop(c);  // 00093FAD pop esi
    c.ebp = Pop(c);  // 00093FAE pop ebp
    c.ebx = Pop(c);  // 00093FAF pop ebx
    c.esp = c.esp + 0x8u;  // 00093FB0 add esp, 0x08
    return Ret(c, 0x4);  // 00093FB3 ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(00063DA0) { nglTextureList_Find(ctx); }
DECOMP_FUNC(00064090) { nglSkipList_FindFrom(ctx); }
DECOMP_FUNC(00069F20) { nglSkipList_FindKeyed(ctx); }
DECOMP_FUNC(00083D10) { AnimManager_SkipListFind10(ctx); }
DECOMP_FUNC(00083EE0) { AnimManager_SkipListFind8(ctx); }
DECOMP_FUNC(00093F10) { ShaderCache_Find(ctx); }

// ---- from std_eh_small.cpp ----
// Small container functions with C++ exception frames: list and vector construction, map tree heads, brush set
// copies. Each keeps the game's SEH frame (fs:[0]) and its state slot as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// NameMap_NewNode: a name map node (0x2c bytes from Z_Malloc) made from the three arguments (0x158e0), under its SEH frame; the node returned (ret 0xc)
void NameMap_NewNode(X86Context& c) {
    Push(c, c.ebp);  // 000155D0 push ebp
    c.ebp = c.esp;  // 000155D1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 000155D3 push 0xFFFFFFFF
    Push(c, 0x372570u);  // 000155D5 push 0x372570
    c.eax = R32(c.fs_base);  // 000155DA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 000155E0 push eax
    W32(c.fs_base, c.esp);  // 000155E1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 000155E8 sub esp, 0x0C
    Push(c, c.ebx);  // 000155EB push ebx
    Push(c, c.esi);  // 000155EC push esi
    Push(c, c.edi);  // 000155ED push edi
    W32(c.ebp - 0x10u, c.esp);  // 000155EE mov [ebp-0x10], esp
    Push(c, 0x2Cu);  // 000155F1 push 0x2C
    CallAt(c, 0x00042C10, 0x000155F8);  // 000155F3 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 000155F8 add esp, 0x04
    c.esi = c.eax;  // 000155FB mov esi, eax
    W32(c.ebp - 0x14u, c.esi);  // 000155FD mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 00015600 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 00015607 mov [ebp-0x18], esi
    if (c.esi != 0) {  // 0001560C jz 0x0001561C
        c.eax = R32(c.ebp + 0x10u);  // 0001560E mov eax, [ebp+0x10]
        c.edx = R32(c.ebp + 0xCu);  // 00015611 mov edx, [ebp+0x0C]
        c.ecx = R32(c.ebp + 0x8u);  // 00015614 mov ecx, [ebp+0x08]
        CallAt(c, 0x000158E0, 0x0001561C);  // 00015617 call 0x000158E0
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0001561C mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = c.esi;  // 00015623 mov eax, esi
    c.ecx = R32(c.ebp - 0xCu);  // 00015625 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00015628 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0001562F pop edi
    c.esi = Pop(c);  // 00015630 pop esi
    c.ebx = Pop(c);  // 00015631 pop ebx
    c.esp = c.ebp;  // 00015632 mov esp, ebp
    c.ebp = Pop(c);  // 00015634 pop ebp
    return Ret(c, 0xC);  // 00015635 ret 0x0C
}

// PtrVector_CopyConstruct: a pointer vector (first argument) made as a copy of the count of words given: storage of count*4 bytes (0x42c10, after the length check 0x156f0) filled by 0x28ed0, under its SEH frame (ret 8)
void PtrVector_CopyConstruct(X86Context& c) {
    Push(c, c.ebp);  // 00015650 push ebp
    c.ebp = c.esp;  // 00015651 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00015653 push 0xFFFFFFFF
    Push(c, 0x372A70u);  // 00015655 push 0x372A70
    c.eax = R32(c.fs_base);  // 0001565A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00015660 push eax
    W32(c.fs_base, c.esp);  // 00015661 mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00015668 push ecx
    Push(c, c.ebx);  // 00015669 push ebx
    Push(c, c.esi);  // 0001566A push esi
    Push(c, c.edi);  // 0001566B push edi
    W32(c.ebp - 0x10u, c.esp);  // 0001566C mov [ebp-0x10], esp
    c.esi = c.ecx;  // 0001566F mov esi, ecx
    c.ebx = R32(c.ebp + 0x8u);  // 00015671 mov ebx, [ebp+0x08]
    c.eax = 0u;  // 00015674 xor eax, eax
    W32(c.ebx + 0x4u, c.eax);  // 00015676 mov [ebx+0x04], eax
    W32(c.ebx + 0x8u, c.eax);  // 00015679 mov [ebx+0x08], eax
    W32(c.ebx + 0xCu, c.eax);  // 0001567C mov [ebx+0x0C], eax
    if (c.esi != c.eax) {  // 00015681 jz 0x000156C1
        if (c.esi > 0x3FFFFFFFu) {  // 00015689 jbe 0x00015690
            CallAt(c, 0x000156F0, 0x00015690);  // 0001568B call 0x000156F0
        }
        c.edi = c.esi * 4;  // 00015690 lea edi, [esi*4]
        Push(c, c.edi);  // 00015697 push edi
        CallAt(c, 0x00042C10, 0x0001569D);  // 00015698 call 0x00042C10
        c.esp = c.esp + 0x4u;  // 0001569D add esp, 0x04
        W32(c.ebx + 0x4u, c.eax);  // 000156A0 mov [ebx+0x04], eax
        W32(c.ebx + 0x8u, c.eax);  // 000156A3 mov [ebx+0x08], eax
        c.edi = c.edi + c.eax;  // 000156A6 add edi, eax
        W32(c.ebx + 0xCu, c.edi);  // 000156A8 mov [ebx+0x0C], edi
        W32(c.ebp - 0x4u, 0x0u);  // 000156AB mov dword ptr [ebp-0x04], 0x00
        Push(c, c.ebx);  // 000156B2 push ebx
        c.edx = R32(c.ebp + 0xCu);  // 000156B3 mov edx, [ebp+0x0C]
        c.edi = R32(c.ebx + 0x4u);  // 000156B6 mov edi, [ebx+0x04]
        CallAt(c, 0x00028ED0, 0x000156BE);  // 000156B9 call 0x00028ED0
        W32(c.ebx + 0x8u, c.eax);  // 000156BE mov [ebx+0x08], eax
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 000156C1 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.ebp - 0xCu);  // 000156C8 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 000156CB mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 000156D2 pop edi
    c.esi = Pop(c);  // 000156D3 pop esi
    c.ebx = Pop(c);  // 000156D4 pop ebx
    c.esp = c.ebp;  // 000156D5 mov esp, ebp
    c.ebp = Pop(c);  // 000156D7 pop ebp
    return Ret(c, 0x8);  // 000156D8 ret 0x08
}

// BrushSet_Assign: a brush set (first argument) made a copy of ecx's: its vector resized (0x28a50), two words, its list cleared and refilled from the source's (0x15810, 0x23260), its flag byte, then its vector copied, under its SEH frame
void BrushSet_Assign(X86Context& c) {
    Push(c, c.ebp);  // 0001FDF0 push ebp
    c.ebp = c.esp;  // 0001FDF1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0001FDF3 push 0xFFFFFFFF
    Push(c, 0x372A60u);  // 0001FDF5 push 0x372A60
    c.eax = R32(c.fs_base);  // 0001FDFA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0001FE00 push eax
    W32(c.fs_base, c.esp);  // 0001FE01 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0001FE08 sub esp, 0x28
    Push(c, c.ebx);  // 0001FE0B push ebx
    Push(c, c.esi);  // 0001FE0C push esi
    Push(c, c.edi);  // 0001FE0D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0001FE0E mov [ebp-0x10], esp
    c.ebx = c.ecx;  // 0001FE11 mov ebx, ecx
    c.edi = R32(c.ebp + 0x8u);  // 0001FE13 mov edi, [ebp+0x08]
    c.esi = R32(c.edi + 0x8u);  // 0001FE16 mov esi, [edi+0x08]
    c.eax = R32(c.ebx + 0x14u);  // 0001FE19 mov eax, [ebx+0x14]
    if (c.eax == 0) {  // 0001FE1E jnz 0x0001FE24
        c.ecx = 0u;  // 0001FE20 xor ecx, ecx
        goto loc_0001FE2C;  // 0001FE22 jmp 0x0001FE2C
    }
    c.ecx = R32(c.ebx + 0x18u);  // 0001FE24 mov ecx, [ebx+0x18]
    c.ecx = c.ecx - c.eax;  // 0001FE27 sub ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0001FE29 sar ecx, 0x02
loc_0001FE2C:
    c.edx = c.edi + 0x10u;  // 0001FE2C lea edx, [edi+0x10]
    Push(c, c.esi);  // 0001FE2F push esi
    CallAt(c, 0x00028A50, 0x0001FE35);  // 0001FE30 call 0x00028A50
    c.eax = R32(c.ebx + 0x20u);  // 0001FE35 mov eax, [ebx+0x20]
    W32(c.edi + 0x20u, c.eax);  // 0001FE38 mov [edi+0x20], eax
    c.ecx = R32(c.ebx + 0x24u);  // 0001FE3B mov ecx, [ebx+0x24]
    W32(c.edi + 0x24u, c.ecx);  // 0001FE3E mov [edi+0x24], ecx
    c.esi = c.edi + 0x4u;  // 0001FE41 lea esi, [edi+0x04]
    CallAt(c, 0x00015810, 0x0001FE49);  // 0001FE44 call 0x00015810
    W32(c.ebp - 0x4u, 0x0u);  // 0001FE49 mov dword ptr [ebp-0x04], 0x00
    c.eax = R32(c.ebx + 0x8u);  // 0001FE50 mov eax, [ebx+0x08]
    c.ecx = c.eax;  // 0001FE53 mov ecx, eax
    W32(c.ebp - 0x1Cu, c.ecx);  // 0001FE55 mov [ebp-0x1C], ecx
    W32(c.ebp - 0x20u, c.ecx);  // 0001FE58 mov [ebp-0x20], ecx
    W32(c.ebp - 0x24u, c.eax);  // 0001FE5B mov [ebp-0x24], eax
    c.eax = R32(c.eax);  // 0001FE5E mov eax, [eax]
    W32(c.ebp - 0x28u, c.eax);  // 0001FE60 mov [ebp-0x28], eax
    W32(c.ebp - 0x2Cu, c.eax);  // 0001FE63 mov [ebp-0x2C], eax
    c.edx = R32(c.edi + 0x8u);  // 0001FE66 mov edx, [edi+0x08]
    W32(c.ebp - 0x30u, c.edx);  // 0001FE69 mov [ebp-0x30], edx
    W32(c.ebp - 0x34u, c.edx);  // 0001FE6C mov [ebp-0x34], edx
    Push(c, c.ecx);  // 0001FE6F push ecx
    Push(c, c.eax);  // 0001FE70 push eax
    Push(c, c.edx);  // 0001FE71 push edx
    Push(c, c.esi);  // 0001FE72 push esi
    CallAt(c, 0x00023260, 0x0001FE78);  // 0001FE73 call 0x00023260
    SetLow8(c.edx, uint32_t(R8(c.ebx)));  // 0001FE78 mov dl, byte ptr [ebx]
    W8(c.edi, uint8_t((c.edx & 0xFF)));  // 0001FE7A mov byte ptr [edi], dl
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0001FE7C mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = R32(c.edi + 0x8u);  // 0001FE83 mov eax, [edi+0x08]
    c.edx = R32(c.ebx + 0x8u);  // 0001FE86 mov edx, [ebx+0x08]
    c.esi = R32(c.edx);  // 0001FE89 mov esi, [edx]
    c.edx = 0u;  // 0001FE8B xor edx, edx
loc_0001FE8D:
    c.ecx = R32(c.eax);  // 0001FE8D mov ecx, [eax]
    W32(c.ebp - 0x14u, c.ecx);  // 0001FE8F mov [ebp-0x14], ecx
loc_0001FE92:
    c.ecx = R32(c.edi + 0x14u);  // 0001FE92 mov ecx, [edi+0x14]
    if (c.ecx == 0) goto loc_0001FEF6;  // 0001FE97 jz 0x0001FEF6
    c.eax = R32(c.edi + 0x18u);  // 0001FE99 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0001FE9C sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0001FE9E sar eax, 0x02
    if (c.edx >= c.eax) goto loc_0001FEF6;  // 0001FEA3 jnb 0x0001FEF6
    c.ecx = c.edx * 4;  // 0001FEA5 lea ecx, [edx*4]
    c.eax = R32(c.ebx + 0x14u);  // 0001FEAC mov eax, [ebx+0x14]
    c.eax = c.eax + c.ecx;  // 0001FEAF add eax, ecx
    if (c.esi == R32(c.eax)) {  // 0001FEB3 jnz 0x0001FEC2
        c.eax = R32(c.edi + 0x14u);  // 0001FEB5 mov eax, [edi+0x14]
        c.eax = c.eax + c.ecx;  // 0001FEB8 add eax, ecx
        c.ecx = R32(c.ebp - 0x14u);  // 0001FEBA mov ecx, [ebp-0x14]
        W32(c.eax, c.ecx);  // 0001FEBD mov [eax], ecx
        c.edx = c.edx + 1u;  // 0001FEBF inc edx
        goto loc_0001FE92;  // 0001FEC0 jmp 0x0001FE92
    }
    c.eax = R32(c.ebp - 0x14u);  // 0001FEC2 mov eax, [ebp-0x14]
    c.esi = R32(c.esi);  // 0001FEC5 mov esi, [esi]
    goto loc_0001FE8D;  // 0001FEC7 jmp 0x0001FE8D
loc_0001FEF6:
    c.ecx = R32(c.ebp - 0xCu);  // 0001FEF6 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0001FEF9 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0001FF00 pop edi
    c.esi = Pop(c);  // 0001FF01 pop esi
    c.ebx = Pop(c);  // 0001FF02 pop ebx
    c.esp = c.ebp;  // 0001FF03 mov esp, ebp
    c.ebp = Pop(c);  // 0001FF05 pop ebp
    return Ret(c, 0x4);  // 0001FF06 ret 0x04
}

// StringMapTree_NewHead: the head node of a string map's tree (0x68 bytes): its three links cleared, colour black (+0x64 = 1) and the nil flag (+0x65) clear, under its SEH frame
void StringMapTree_NewHead(X86Context& c) {
    Push(c, c.ebp);  // 00021A00 push ebp
    c.ebp = c.esp;  // 00021A01 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00021A03 push 0xFFFFFFFF
    Push(c, 0x372540u);  // 00021A05 push 0x372540
    c.eax = R32(c.fs_base);  // 00021A0A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00021A10 push eax
    W32(c.fs_base, c.esp);  // 00021A11 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00021A18 sub esp, 0x24
    Push(c, c.ebx);  // 00021A1B push ebx
    Push(c, c.esi);  // 00021A1C push esi
    Push(c, c.edi);  // 00021A1D push edi
    W32(c.ebp - 0x10u, c.esp);  // 00021A1E mov [ebp-0x10], esp
    Push(c, 0x68u);  // 00021A21 push 0x68
    CallAt(c, 0x00042C10, 0x00021A28);  // 00021A23 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00021A28 add esp, 0x04
    W32(c.ebp - 0x18u, c.eax);  // 00021A2B mov [ebp-0x18], eax
    c.edx = 0u;  // 00021A2E xor edx, edx
    W32(c.ebp - 0x4u, c.edx);  // 00021A30 mov [ebp-0x04], edx
    W32(c.ebp - 0x1Cu, c.edx);  // 00021A33 mov [ebp-0x1C], edx
    W32(c.ebp - 0x20u, c.eax);  // 00021A36 mov [ebp-0x20], eax
    if (c.eax != c.edx) {  // 00021A3B jz 0x00021A3F
        W32(c.eax, c.edx);  // 00021A3D mov [eax], edx
    }
    c.ebx = 0x1u;  // 00021A3F mov ebx, 0x01
    W32(c.ebp - 0x14u, c.ebx);  // 00021A44 mov [ebp-0x14], ebx
    W32(c.ebp - 0x24u, c.edx);  // 00021A47 mov [ebp-0x24], edx
    c.ecx = c.eax + 0x4u;  // 00021A4A lea ecx, [eax+0x04]
    W32(c.ebp - 0x28u, c.ecx);  // 00021A4D mov [ebp-0x28], ecx
    if (c.ecx != c.edx) {  // 00021A52 jz 0x00021A56
        W32(c.ecx, c.edx);  // 00021A54 mov [ecx], edx
    }
    W32(c.ebp - 0x14u, 0x2u);  // 00021A56 mov dword ptr [ebp-0x14], 0x02
    W32(c.ebp - 0x2Cu, c.edx);  // 00021A5D mov [ebp-0x2C], edx
    c.ecx = c.eax + 0x8u;  // 00021A60 lea ecx, [eax+0x08]
    W32(c.ebp - 0x30u, c.ecx);  // 00021A63 mov [ebp-0x30], ecx
    if (c.ecx != c.edx) {  // 00021A68 jz 0x00021A6C
        W32(c.ecx, c.edx);  // 00021A6A mov [ecx], edx
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00021A6C mov dword ptr [ebp-0x04], 0xFFFFFFFF
    W8(c.eax + 0x64u, uint8_t((c.ebx & 0xFF)));  // 00021A73 mov byte ptr [eax+0x64], bl
    W8(c.eax + 0x65u, uint8_t((c.edx & 0xFF)));  // 00021A76 mov byte ptr [eax+0x65], dl
    c.ecx = R32(c.ebp - 0xCu);  // 00021A79 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00021A7C mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00021A83 pop edi
    c.esi = Pop(c);  // 00021A84 pop esi
    c.ebx = Pop(c);  // 00021A85 pop ebx
    c.esp = c.ebp;  // 00021A86 mov esp, ebp
    c.ebp = Pop(c);  // 00021A88 pop ebp
    return Ret(c);  // 00021A89 ret
}

// StringSetTree_NewHead: the same for a string set's tree (0x30 bytes, flags at +0x2c)
void StringSetTree_NewHead(X86Context& c) {
    Push(c, c.ebp);  // 00021EE0 push ebp
    c.ebp = c.esp;  // 00021EE1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00021EE3 push 0xFFFFFFFF
    Push(c, 0x372530u);  // 00021EE5 push 0x372530
    c.eax = R32(c.fs_base);  // 00021EEA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00021EF0 push eax
    W32(c.fs_base, c.esp);  // 00021EF1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00021EF8 sub esp, 0x24
    Push(c, c.ebx);  // 00021EFB push ebx
    Push(c, c.esi);  // 00021EFC push esi
    Push(c, c.edi);  // 00021EFD push edi
    W32(c.ebp - 0x10u, c.esp);  // 00021EFE mov [ebp-0x10], esp
    Push(c, 0x30u);  // 00021F01 push 0x30
    CallAt(c, 0x00042C10, 0x00021F08);  // 00021F03 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00021F08 add esp, 0x04
    W32(c.ebp - 0x18u, c.eax);  // 00021F0B mov [ebp-0x18], eax
    c.edx = 0u;  // 00021F0E xor edx, edx
    W32(c.ebp - 0x4u, c.edx);  // 00021F10 mov [ebp-0x04], edx
    W32(c.ebp - 0x1Cu, c.edx);  // 00021F13 mov [ebp-0x1C], edx
    W32(c.ebp - 0x20u, c.eax);  // 00021F16 mov [ebp-0x20], eax
    if (c.eax != c.edx) {  // 00021F1B jz 0x00021F1F
        W32(c.eax, c.edx);  // 00021F1D mov [eax], edx
    }
    c.ebx = 0x1u;  // 00021F1F mov ebx, 0x01
    W32(c.ebp - 0x14u, c.ebx);  // 00021F24 mov [ebp-0x14], ebx
    W32(c.ebp - 0x24u, c.edx);  // 00021F27 mov [ebp-0x24], edx
    c.ecx = c.eax + 0x4u;  // 00021F2A lea ecx, [eax+0x04]
    W32(c.ebp - 0x28u, c.ecx);  // 00021F2D mov [ebp-0x28], ecx
    if (c.ecx != c.edx) {  // 00021F32 jz 0x00021F36
        W32(c.ecx, c.edx);  // 00021F34 mov [ecx], edx
    }
    W32(c.ebp - 0x14u, 0x2u);  // 00021F36 mov dword ptr [ebp-0x14], 0x02
    W32(c.ebp - 0x2Cu, c.edx);  // 00021F3D mov [ebp-0x2C], edx
    c.ecx = c.eax + 0x8u;  // 00021F40 lea ecx, [eax+0x08]
    W32(c.ebp - 0x30u, c.ecx);  // 00021F43 mov [ebp-0x30], ecx
    if (c.ecx != c.edx) {  // 00021F48 jz 0x00021F4C
        W32(c.ecx, c.edx);  // 00021F4A mov [ecx], edx
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00021F4C mov dword ptr [ebp-0x04], 0xFFFFFFFF
    W8(c.eax + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00021F53 mov byte ptr [eax+0x2C], bl
    W8(c.eax + 0x2Du, uint8_t((c.edx & 0xFF)));  // 00021F56 mov byte ptr [eax+0x2D], dl
    c.ecx = R32(c.ebp - 0xCu);  // 00021F59 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00021F5C mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00021F63 pop edi
    c.esi = Pop(c);  // 00021F64 pop esi
    c.ebx = Pop(c);  // 00021F65 pop ebx
    c.esp = c.ebp;  // 00021F66 mov esp, ebp
    c.ebp = Pop(c);  // 00021F68 pop ebp
    return Ret(c);  // 00021F69 ret
}

// List_InsertRange8: the nodes of a list range (third argument up to the fourth) inserted in turn before the position given (0x15760), under its SEH frame (ret 0x14)
void List_InsertRange8(X86Context& c) {
    Push(c, c.ebp);  // 000233F0 push ebp
    c.ebp = c.esp;  // 000233F1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 000233F3 push 0xFFFFFFFF
    Push(c, 0x372A50u);  // 000233F5 push 0x372A50
    c.eax = R32(c.fs_base);  // 000233FA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00023400 push eax
    W32(c.fs_base, c.esp);  // 00023401 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00023408 sub esp, 0x0C
    Push(c, c.ebx);  // 0002340B push ebx
    Push(c, c.esi);  // 0002340C push esi
    Push(c, c.edi);  // 0002340D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0002340E mov [ebp-0x10], esp
    c.ebx = R32(c.ebp + 0x8u);  // 00023411 mov ebx, [ebp+0x08]
    c.esi = R32(c.ebp + 0x10u);  // 00023414 mov esi, [ebp+0x10]
    W32(c.ebp - 0x14u, c.esi);  // 00023417 mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0002341A mov dword ptr [ebp-0x04], 0x00
    c.edi = R32(c.ebp + 0xCu);  // 00023421 mov edi, [ebp+0x0C]
loc_00023424:
    if (c.esi != R32(c.ebp + 0x14u)) {  // 00023427 jz 0x0002343A
        c.ecx = c.esi + 0x8u;  // 00023429 lea ecx, [esi+0x08]
        Push(c, c.edi);  // 0002342C push edi
        Push(c, c.ebx);  // 0002342D push ebx
        CallAt(c, 0x00015760, 0x00023433);  // 0002342E call 0x00015760
        c.esi = R32(c.esi);  // 00023433 mov esi, [esi]
        W32(c.ebp + 0x10u, c.esi);  // 00023435 mov [ebp+0x10], esi
        goto loc_00023424;  // 00023438 jmp 0x00023424
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0002343A mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.ebp - 0xCu);  // 00023441 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00023444 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0002344B pop edi
    c.esi = Pop(c);  // 0002344C pop esi
    c.ebx = Pop(c);  // 0002344D pop ebx
    c.esp = c.ebp;  // 0002344E mov esp, ebp
    c.ebp = Pop(c);  // 00023450 pop ebp
    return Ret(c, 0x14);  // 00023451 ret 0x14
}

// PtrVector_CopyConstruct2: the same as PtrVector_CopyConstruct, a second copy (ret 8)
void PtrVector_CopyConstruct2(X86Context& c) {
    Push(c, c.ebp);  // 00028BD0 push ebp
    c.ebp = c.esp;  // 00028BD1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00028BD3 push 0xFFFFFFFF
    Push(c, 0x3728D0u);  // 00028BD5 push 0x3728D0
    c.eax = R32(c.fs_base);  // 00028BDA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00028BE0 push eax
    W32(c.fs_base, c.esp);  // 00028BE1 mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00028BE8 push ecx
    Push(c, c.ebx);  // 00028BE9 push ebx
    Push(c, c.esi);  // 00028BEA push esi
    Push(c, c.edi);  // 00028BEB push edi
    W32(c.ebp - 0x10u, c.esp);  // 00028BEC mov [ebp-0x10], esp
    c.esi = c.ecx;  // 00028BEF mov esi, ecx
    c.ebx = R32(c.ebp + 0x8u);  // 00028BF1 mov ebx, [ebp+0x08]
    c.eax = 0u;  // 00028BF4 xor eax, eax
    W32(c.ebx + 0x4u, c.eax);  // 00028BF6 mov [ebx+0x04], eax
    W32(c.ebx + 0x8u, c.eax);  // 00028BF9 mov [ebx+0x08], eax
    W32(c.ebx + 0xCu, c.eax);  // 00028BFC mov [ebx+0x0C], eax
    if (c.esi != c.eax) {  // 00028C01 jz 0x00028C41
        if (c.esi > 0x3FFFFFFFu) {  // 00028C09 jbe 0x00028C10
            CallAt(c, 0x000156F0, 0x00028C10);  // 00028C0B call 0x000156F0
        }
        c.edi = c.esi * 4;  // 00028C10 lea edi, [esi*4]
        Push(c, c.edi);  // 00028C17 push edi
        CallAt(c, 0x00042C10, 0x00028C1D);  // 00028C18 call 0x00042C10
        c.esp = c.esp + 0x4u;  // 00028C1D add esp, 0x04
        W32(c.ebx + 0x4u, c.eax);  // 00028C20 mov [ebx+0x04], eax
        W32(c.ebx + 0x8u, c.eax);  // 00028C23 mov [ebx+0x08], eax
        c.edi = c.edi + c.eax;  // 00028C26 add edi, eax
        W32(c.ebx + 0xCu, c.edi);  // 00028C28 mov [ebx+0x0C], edi
        W32(c.ebp - 0x4u, 0x0u);  // 00028C2B mov dword ptr [ebp-0x04], 0x00
        Push(c, c.ebx);  // 00028C32 push ebx
        c.edx = R32(c.ebp + 0xCu);  // 00028C33 mov edx, [ebp+0x0C]
        c.edi = R32(c.ebx + 0x4u);  // 00028C36 mov edi, [ebx+0x04]
        CallAt(c, 0x00028ED0, 0x00028C3E);  // 00028C39 call 0x00028ED0
        W32(c.ebx + 0x8u, c.eax);  // 00028C3E mov [ebx+0x08], eax
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00028C41 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.ebp - 0xCu);  // 00028C48 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00028C4B mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00028C52 pop edi
    c.esi = Pop(c);  // 00028C53 pop esi
    c.ebx = Pop(c);  // 00028C54 pop ebx
    c.esp = c.ebp;  // 00028C55 mov esp, ebp
    c.ebp = Pop(c);  // 00028C57 pop ebp
    return Ret(c, 0x8);  // 00028C58 ret 0x08
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(000155D0) { NameMap_NewNode(ctx); }
DECOMP_FUNC(00015650) { PtrVector_CopyConstruct(ctx); }
DECOMP_FUNC(0001FDF0) { BrushSet_Assign(ctx); }
DECOMP_FUNC(00021A00) { StringMapTree_NewHead(ctx); }
DECOMP_FUNC(00021EE0) { StringSetTree_NewHead(ctx); }
DECOMP_FUNC(000233F0) { List_InsertRange8(ctx); }
DECOMP_FUNC(00028BD0) { PtrVector_CopyConstruct2(ctx); }

// ---- from stream.cpp ----
// The streaming system's small helpers: a point tested against a zone's bounding boxes and the nearest of a volume's
// points, the load progress, the sorted key maps of the zone managers and their empty key, a memory context's stack
// popped, a zone's reference counts over its children, a zone's unloaded child and its priority, a request stepped to
// its next item, the stream memory's slots in use and its free space, a zone record's memory context, ints, floats
// and strings read from a stream in the disc's byte order, and a memory stream's read; also a zone's raw files, the
// search zones' mesh files and +0xa8 maps, and the zones' string maps looked up by name; assets added to the current
// zone's maps (skeletons, clips, anims, mesh files, meshes, textures) and the zone managers' adds, and the pak's zone
// to unload; the pack's relocation chains and tables, a memory context's id push, allocations and frees, the search
// zones listed, and the stream allocation and its free blocks made heaps; the pak's next zone to load, a zone's cell
// meshes released or loaded, a load's progress from its bit masks, the stream memory's use and its n-th block, and
// the pak's load progress passed to its callback, a stream file type's loader, and slots moved between stream
// memories.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.

using decomp::Arg;
namespace decomp {

// LoadBits_Progress: a load's progress from its two 64-bit masks (eax: words +0/+4 and +8/+0xc): 0x83eb24 (one half)
// added in xmm0 for each bit set in either, bit by bit from 0 to 63, first mask then second. xmm1 the half, ecx 64,
// edx 66 as the game's unrolled loop leaves them
void LoadBits_Progress(X86Context& c, uint32_t bits) {
    const float half = g(0x0083EB24);
    float sum = 0.0f;
    for (uint32_t b = 0; b < 64; b++) {
        const uint32_t word = (b >> 5) * 4, mask = 1u << (b & 31);
        if (at<uint32_t>(bits, word) & mask) sum = sum + half;
        if (at<uint32_t>(bits, word + 8) & mask) sum = sum + half;
    }
    for (int i = 1; i < 4; i++) c.xmm[0].u[i] = c.xmm[1].u[i] = 0;
    c.xmm[0].f[0] = sum;
    c.xmm[1].f[0] = half;
    c.ecx = 0x40, c.edx = 0x42;
}
}  // namespace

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

// ---- from sys_small.cpp ----
// Small system functions: collision pools and trace settings, physics resets, the sound system, the file system and
// its requests, the save device, and the script VM's import calls and string helpers (its result setters, which
// suspend the script thread, are left to the recompiled code).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// PhysBody_Reset: a physics body (ecx) reset: its base reset (0x1c140), two vectors set from 0x7cde20, flag bit 0x10 set and its counters cleared
void PhysBody_Reset(X86Context& c) {
    Push(c, c.esi);  // 000BC0E0 push esi
    c.esi = c.ecx;  // 000BC0E1 mov esi, ecx
    Push(c, c.esi);  // 000BC0E3 push esi
    W32(c.esi + 0x144u, 0x0u);  // 000BC0E4 mov dword ptr [esi+0x144], 0x00
    CallAt(c, 0x0001C140, 0x000BC0F3);  // 000BC0EE call 0x0001C140
    c.ecx = R32(0x7CDE20u);  // 000BC0F3 mov ecx, [0x007CDE20]
    c.eax = c.esi + 0xD0u;  // 000BC0F9 lea eax, [esi+0xD0]
    W32(c.eax, c.ecx);  // 000BC0FF mov [eax], ecx
    c.edx = R32(0x7CDE24u);  // 000BC101 mov edx, [0x007CDE24]
    W32(c.eax + 0x4u, c.edx);  // 000BC107 mov [eax+0x04], edx
    c.ecx = R32(0x7CDE28u);  // 000BC10A mov ecx, [0x007CDE28]
    W32(c.eax + 0x8u, c.ecx);  // 000BC110 mov [eax+0x08], ecx
    c.edx = R32(0x7CDE2Cu);  // 000BC113 mov edx, [0x007CDE2C]
    W32(c.eax + 0xCu, c.edx);  // 000BC119 mov [eax+0x0C], edx
    c.ecx = R32(0x7CDE20u);  // 000BC11C mov ecx, [0x007CDE20]
    c.eax = c.esi + 0xE0u;  // 000BC122 lea eax, [esi+0xE0]
    W32(c.eax, c.ecx);  // 000BC128 mov [eax], ecx
    c.edx = R32(0x7CDE24u);  // 000BC12A mov edx, [0x007CDE24]
    W32(c.eax + 0x4u, c.edx);  // 000BC130 mov [eax+0x04], edx
    c.ecx = R32(0x7CDE28u);  // 000BC133 mov ecx, [0x007CDE28]
    W32(c.eax + 0x8u, c.ecx);  // 000BC139 mov [eax+0x08], ecx
    c.edx = R32(0x7CDE2Cu);  // 000BC13C mov edx, [0x007CDE2C]
    W32(c.eax + 0xCu, c.edx);  // 000BC142 mov [eax+0x0C], edx
    c.eax = R32(c.esi + 0x144u);  // 000BC145 mov eax, [esi+0x144]
    c.eax = c.eax | 0x10u;  // 000BC14B or eax, 0x10
    c.esp = c.esp + 0x4u;  // 000BC14E add esp, 0x04
    W32(c.esi + 0x150u, 0x0u);  // 000BC151 mov dword ptr [esi+0x150], 0x00
    W32(c.esi + 0x154u, 0x0u);  // 000BC15B mov dword ptr [esi+0x154], 0x00
    W32(c.esi + 0x144u, c.eax);  // 000BC165 mov [esi+0x144], eax
    c.esi = Pop(c);  // 000BC16B pop esi
    return Ret(c);  // 000BC16C ret
}

// File_UnlockMutex: the file system's mutex released when the file system is threaded
void File_UnlockMutex(X86Context& c) {
    // cmp dword ptr [0x008BFD80], 0x01
    if (R32(0x8BFD80u) == 0x1u) {  // 000C9237 jnz 0x000C9244
        c.eax = R32(0x920784u);  // 000C9239 mov eax, [0x00920784]
        Push(c, c.eax);  // 000C923E push eax
        CallAt(c, 0x001E85F5, 0x000C9244);  // 000C923F call 0x001E85F5
    }
    return Ret(c);  // 000C9244 ret
}

// File_SetConfig: the file system's settings copied from the argument (when given) and passed on to every open device
void File_SetConfig(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C9880 mov eax, [esp+0x04]
    // test eax, eax
    if (c.eax != 0) {  // 000C9886 jz 0x000C98B3
        c.ecx = R32(c.eax);  // 000C9888 mov ecx, [eax]
        W32(0x8BFD70u, c.ecx);  // 000C988A mov [0x008BFD70], ecx
        c.edx = R32(c.eax + 0x4u);  // 000C9890 mov edx, [eax+0x04]
        W32(0x8BFD74u, c.edx);  // 000C9893 mov [0x008BFD74], edx
        c.ecx = R32(c.eax + 0x8u);  // 000C9899 mov ecx, [eax+0x08]
        W32(0x8BFD78u, c.ecx);  // 000C989C mov [0x008BFD78], ecx
        c.edx = R32(c.eax + 0xCu);  // 000C98A2 mov edx, [eax+0x0C]
        W32(0x8BFD7Cu, c.edx);  // 000C98A5 mov [0x008BFD7C], edx
        c.eax = R32(c.eax + 0x10u);  // 000C98AB mov eax, [eax+0x10]
        W32(0x8BFD80u, c.eax);  // 000C98AE mov [0x008BFD80], eax
    }
    c.eax = R32(0x8BFE7Cu);  // 000C98B3 mov eax, [0x008BFE7C]
    Push(c, c.esi);  // 000C98B8 push esi
    c.esi = 0u;  // 000C98B9 xor esi, esi
    // test eax, eax
    if (int32_t(c.eax) > 0) {  // 000C98BD jle 0x000C9906
        c.eax = R32(0x8BFE80u);  // 000C98BF mov eax, [0x008BFE80]
        do {
            c.ecx = R32(0x8BFD7Cu);  // 000C98C4 mov ecx, [0x008BFD7C]
            // cmp ecx, 0xFFFFFFFF
            if (c.ecx != 0xFFFFFFFFu) {  // 000C98CD jz 0x000C98DC
                c.edx = R32(c.eax + c.esi * 4);  // 000C98CF mov edx, [eax+esi*4]
                c.eax = R32(c.edx + 0x4u);  // 000C98D2 mov eax, [edx+0x04]
                W32(c.eax, c.ecx);  // 000C98D5 mov [eax], ecx
                c.eax = R32(0x8BFE80u);  // 000C98D7 mov eax, [0x008BFE80]
            }
            c.ecx = R32(c.eax + c.esi * 4);  // 000C98DC mov ecx, [eax+esi*4]
            c.edx = R32(c.ecx + 0x4u);  // 000C98DF mov edx, [ecx+0x04]
            c.ecx = R32(c.edx + 0x4u);  // 000C98E2 mov ecx, [edx+0x04]
            // test ecx, ecx
            if (c.ecx != 0) {  // 000C98E7 jz 0x000C98FB
                c.eax = R32(c.eax + c.esi * 4);  // 000C98E9 mov eax, [eax+esi*4]
                c.ecx = R32(c.eax + 0x4u);  // 000C98EC mov ecx, [eax+0x04]
                Push(c, c.eax);  // 000C98EF push eax
                CallAt(c, R32(c.ecx + 0x4u), 0x000C98F3);  // 000C98F0 call [ecx+0x04]
                c.eax = R32(0x8BFE80u);  // 000C98F3 mov eax, [0x008BFE80]
                c.esp = c.esp + 0x4u;  // 000C98F8 add esp, 0x04
            }
            c.ecx = R32(0x8BFE7Cu);  // 000C98FB mov ecx, [0x008BFE7C]
            c.esi = c.esi + 1u;  // 000C9901 inc esi
            // cmp esi, ecx
        } while (int32_t(c.esi) < int32_t(c.ecx));  // 000C9904 jl 0x000C98C4
    }
    c.esi = 0u;  // 000C9906 xor esi, esi
    CallAt(c, 0x000C9530, 0x000C990D);  // 000C9908 call 0x000C9530
    c.esi = Pop(c);  // 000C990D pop esi
    return Ret(c);  // 000C990E ret
}

// File_OpenRead: a file opened to read (0xc9aa0 with mode 1, no flags)
void File_OpenRead(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000C9D40 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000C9D44 mov ecx, [esp+0x04]
    Push(c, 0x0u);  // 000C9D48 push 0x00
    Push(c, 0x1u);  // 000C9D4A push 0x01
    Push(c, c.eax);  // 000C9D4C push eax
    Push(c, c.ecx);  // 000C9D4D push ecx
    CallAt(c, 0x000C9AA0, 0x000C9D53);  // 000C9D4E call 0x000C9AA0
    c.esp = c.esp + 0x10u;  // 000C9D53 add esp, 0x10
    return Ret(c);  // 000C9D56 ret
}

// File_OpenReadEx: a file opened to read with flags (0xc9aa0 with mode 1)
void File_OpenReadEx(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 000C9D60 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 000C9D64 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 000C9D68 mov edx, [esp+0x04]
    Push(c, c.eax);  // 000C9D6C push eax
    Push(c, 0x1u);  // 000C9D6D push 0x01
    Push(c, c.ecx);  // 000C9D6F push ecx
    Push(c, c.edx);  // 000C9D70 push edx
    CallAt(c, 0x000C9AA0, 0x000C9D76);  // 000C9D71 call 0x000C9AA0
    c.esp = c.esp + 0x10u;  // 000C9D76 add esp, 0x10
    return Ret(c);  // 000C9D79 ret
}

// File_GetRequestProgress: a request's size and the bytes read so far written to the argument (returned); the argument as it was for a bad handle
void File_GetRequestProgress(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(c.esp + 0x4u);  // 000C9EA0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C9EA4 push eax
    Push(c, 0x920798u);  // 000C9EA5 push 0x920798
    CallAt(c, 0x000CB440, 0x000C9EAF);  // 000C9EAA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C9EAF add esp, 0x08
    // cmp eax, 0xFFFFFFFF
    if (c.eax != 0xFFFFFFFFu) {  // 000C9EB5 jz 0x000C9EE7
        c.ecx = R32(0x920810u);  // 000C9EB7 mov ecx, [0x00920810]
        c.eax = uint32_t(int32_t(c.eax) * int32_t(0x44u));  // 000C9EBD imul eax, eax, 0x44
        c.eax = c.eax + c.ecx; flags_a = c.eax;  // 000C9EC0 add eax, ecx
        Push(c, c.esi);  // 000C9EC2 push esi
        c.esi = c.eax;  // 000C9EC3 mov esi, eax
        if (flags_a != 0) {  // 000C9EC5 jz 0x000C9EE1
            c.ecx = R32(c.esi + 0x34u);  // 000C9EC7 mov ecx, [esi+0x34]
            Push(c, c.edi);  // 000C9ECA push edi
            c.edi = R32(c.esp + 0x10u);  // 000C9ECB mov edi, [esp+0x10]
            W32(c.edi, c.ecx);  // 000C9ECF mov [edi], ecx
            CallAt(c, 0x000CB200, 0x000C9ED6);  // 000C9ED1 call 0x000CB200
            flags_a = c.eax; c.eax = c.eax - R32(c.esi + 0x18u);  // 000C9ED6 sub eax, [esi+0x18]
            W32(c.edi + 0x4u, c.eax);  // 000C9ED9 mov [edi+0x04], eax
            c.eax = c.edi;  // 000C9EDC mov eax, edi
            c.edi = Pop(c);  // 000C9EDE pop edi
            c.esi = Pop(c);  // 000C9EDF pop esi
            return Ret(c);  // 000C9EE0 ret
        }
        c.eax = R32(c.esp + 0xCu);  // 000C9EE1 mov eax, [esp+0x0C]
        c.esi = Pop(c);  // 000C9EE5 pop esi
        return Ret(c);  // 000C9EE6 ret
    }
    c.eax = R32(c.esp + 0x8u);  // 000C9EE7 mov eax, [esp+0x08]
    return Ret(c);  // 000C9EEB ret
}

// File_AbortRequestsForFile: every queued request of the file aborted (0xca0e0)
void File_AbortRequestsForFile(X86Context& c) {
    Push(c, c.esi);  // 000CAC20 push esi
    Push(c, 0x920798u);  // 000CAC21 push 0x920798
    CallAt(c, 0x000CB5E0, 0x000CAC2B);  // 000CAC26 call 0x000CB5E0
    c.esi = c.eax;  // 000CAC2B mov esi, eax
    c.esp = c.esp + 0x4u;  // 000CAC2D add esp, 0x04
    // cmp esi, 0xFFFFFFFF
    if (c.esi != 0xFFFFFFFFu) {  // 000CAC33 jz 0x000CAC8E
        Push(c, c.ebx);  // 000CAC35 push ebx
        Push(c, c.ebp);  // 000CAC36 push ebp
        c.ebp = R32(c.esp + 0x10u);  // 000CAC37 mov ebp, [esp+0x10]
        Push(c, c.edi);  // 000CAC3B push edi
        // lea esp, [esp]: no change
        do {
            Push(c, c.esi);  // 000CAC40 push esi
            Push(c, 0x920798u);  // 000CAC41 push 0x920798
            c.ebx = c.esi;  // 000CAC46 mov ebx, esi
            CallAt(c, 0x000CB440, 0x000CAC4D);  // 000CAC48 call 0x000CB440
            c.esp = c.esp + 0x8u;  // 000CAC4D add esp, 0x08
            // cmp eax, 0xFFFFFFFF
            if (c.eax != 0xFFFFFFFFu) {  // 000CAC53 jz 0x000CAC64
                c.ecx = R32(0x920810u);  // 000CAC55 mov ecx, [0x00920810]
                c.eax = uint32_t(int32_t(c.eax) * int32_t(0x44u));  // 000CAC5B imul eax, eax, 0x44
                c.eax = c.eax + c.ecx;  // 000CAC5E add eax, ecx
                c.edi = c.eax;  // 000CAC60 mov edi, eax
            } else {
                c.edi = 0u;  // 000CAC64 xor edi, edi
            }
            Push(c, c.esi);  // 000CAC66 push esi
            Push(c, 0x920798u);  // 000CAC67 push 0x920798
            CallAt(c, 0x000CB600, 0x000CAC71);  // 000CAC6C call 0x000CB600
            c.esi = c.eax;  // 000CAC71 mov esi, eax
            c.eax = R32(c.edi + 0xCu);  // 000CAC73 mov eax, [edi+0x0C]
            c.esp = c.esp + 0x8u;  // 000CAC76 add esp, 0x08
            // cmp eax, ebp
            if (c.eax == c.ebp) {  // 000CAC7B jnz 0x000CAC86
                Push(c, c.ebx);  // 000CAC7D push ebx
                CallAt(c, 0x000CA0E0, 0x000CAC83);  // 000CAC7E call 0x000CA0E0
                c.esp = c.esp + 0x4u;  // 000CAC83 add esp, 0x04
            }
            // cmp esi, 0xFFFFFFFF
        } while (c.esi != 0xFFFFFFFFu);  // 000CAC89 jnz 0x000CAC40
        c.edi = Pop(c);  // 000CAC8B pop edi
        c.ebp = Pop(c);  // 000CAC8C pop ebp
        c.ebx = Pop(c);  // 000CAC8D pop ebx
    }
    c.esi = Pop(c);  // 000CAC8E pop esi
    return Ret(c);  // 000CAC8F ret
}

// File_InitSystem: the file system's pools made (requests, files, devices) and its device opened
void File_InitSystem(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.esi);  // 000CAD40 push esi
    c.esi = R32(c.esp + 0x8u);  // 000CAD41 mov esi, [esp+0x08]
    // test esi, esi
    if (c.esi != 0) {  // 000CAD47 jz 0x000CAE09
        CallAt(c, 0x000C9530, 0x000CAD52);  // 000CAD4D call 0x000C9530
        c.eax = R32(0x8BFD78u);  // 000CAD52 mov eax, [0x008BFD78]
        c.ecx = R32(0x920810u);  // 000CAD57 mov ecx, [0x00920810]
        Push(c, 0x44u);  // 000CAD5D push 0x44
        Push(c, c.eax);  // 000CAD5F push eax
        c.ecx = c.ecx + 0x38u;  // 000CAD60 add ecx, 0x38
        Push(c, c.ecx);  // 000CAD63 push ecx
        Push(c, 0x920798u);  // 000CAD64 push 0x920798
        CallAt(c, 0x000CB390, 0x000CAD6E);  // 000CAD69 call 0x000CB390
        c.edx = R32(0x8BFD74u);  // 000CAD6E mov edx, [0x008BFD74]
        c.eax = R32(0x92081Cu);  // 000CAD74 mov eax, [0x0092081C]
        Push(c, 0x10u);  // 000CAD79 push 0x10
        Push(c, c.edx);  // 000CAD7B push edx
        Push(c, c.eax);  // 000CAD7C push eax
        Push(c, 0x9207C0u);  // 000CAD7D push 0x9207C0
        CallAt(c, 0x000CB390, 0x000CAD87);  // 000CAD82 call 0x000CB390
        c.ecx = R32(0x8BFD70u);  // 000CAD87 mov ecx, [0x008BFD70]
        c.edx = R32(0x920820u);  // 000CAD8D mov edx, [0x00920820]
        Push(c, 0x24u);  // 000CAD93 push 0x24
        Push(c, c.ecx);  // 000CAD95 push ecx
        c.edx = c.edx + 0x14u;  // 000CAD96 add edx, 0x14
        Push(c, c.edx);  // 000CAD99 push edx
        Push(c, 0x9207E8u);  // 000CAD9A push 0x9207E8
        CallAt(c, 0x000CB390, 0x000CADA4);  // 000CAD9F call 0x000CB390
        Push(c, 0x9207C0u);  // 000CADA4 push 0x9207C0
        CallAt(c, 0x000CB510, 0x000CADAE);  // 000CADA9 call 0x000CB510
        c.esi = c.eax;  // 000CADAE mov esi, eax
        Push(c, 0x2u);  // 000CADB0 push 0x02
        Push(c, c.esi);  // 000CADB2 push esi
        CallAt(c, 0x000C9980, 0x000CADB8);  // 000CADB3 call 0x000C9980
        c.eax = R32(0x8BFD80u);  // 000CADB8 mov eax, [0x008BFD80]
        c.esp = c.esp + 0x3Cu;  // 000CADBD add esp, 0x3C
        flags_a = c.eax; flags_b = 0x1u;  // 000CADC0 cmp eax, 0x01
        W32(0x8BFD6Cu, c.esi);  // 000CADC3 mov [0x008BFD6C], esi
        if (flags_a != flags_b) {  // 000CADC9 jnz 0x000CAE09
            c.esi = Pop(c);  // 000CAE09 pop esi
            return Ret(c);  // 000CAE0A ret
        }
        Push(c, 0x0u);  // 000CADCB push 0x00
        Push(c, 0x0u);  // 000CADCD push 0x00
        Push(c, 0x0u);  // 000CADCF push 0x00
        CallAt(c, 0x001E859D, 0x000CADD6);  // 000CADD1 call 0x001E859D
        Push(c, 0x0u);  // 000CADD6 push 0x00
        Push(c, 0x0u);  // 000CADD8 push 0x00
        Push(c, 0x0u);  // 000CADDA push 0x00
        Push(c, 0x0u);  // 000CADDC push 0x00
        W32(0x920784u, c.eax);  // 000CADDE mov [0x00920784], eax
        CallAt(c, 0x001E851C, 0x000CADE8);  // 000CADE3 call 0x001E851C
        Push(c, 0x0u);  // 000CADE8 push 0x00
        Push(c, 0x0u);  // 000CADEA push 0x00
        Push(c, 0x0u);  // 000CADEC push 0x00
        Push(c, 0xCA620u);  // 000CADEE push 0xCA620
        Push(c, 0x2000u);  // 000CADF3 push 0x2000
        Push(c, 0x0u);  // 000CADF8 push 0x00
        W32(0x920788u, c.eax);  // 000CADFA mov [0x00920788], eax
        CallAt(c, 0x001E7896, 0x000CAE04);  // 000CADFF call 0x001E7896
        W32(0x920780u, c.eax);  // 000CAE04 mov [0x00920780], eax
    }
    c.esi = Pop(c);  // 000CAE09 pop esi
    return Ret(c);  // 000CAE0A ret
}

// File_Exists: true when the file opens (it is closed again)
void File_Exists(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000CAE10 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000CAE14 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 000CAE18 push esi
    Push(c, c.eax);  // 000CAE19 push eax
    Push(c, c.ecx);  // 000CAE1A push ecx
    CallAt(c, 0x000C9D40, 0x000CAE20);  // 000CAE1B call 0x000C9D40
    c.esi = c.eax;  // 000CAE20 mov esi, eax
    Push(c, c.esi);  // 000CAE22 push esi
    CallAt(c, 0x000CAC90, 0x000CAE28);  // 000CAE23 call 0x000CAC90
    c.esp = c.esp + 0xCu;  // 000CAE28 add esp, 0x0C
    c.eax = 0u;  // 000CAE2B xor eax, eax
    // cmp esi, 0xFFFFFFFF
    SetLow8(c.eax, (c.esi != 0xFFFFFFFFu) ? 1u : 0u);  // 000CAE30 setnz al
    c.esi = Pop(c);  // 000CAE33 pop esi
    return Ret(c);  // 000CAE34 ret
}

// File_QueueRequestEx: a read request built on the stack (file, offset, size, buffer, callback) and queued (0xc9f70)
void File_QueueRequestEx(X86Context& c) {
    c.esp = c.esp - 0x28u;  // 000CAE70 sub esp, 0x28
    c.edx = R32(c.esp + 0x30u);  // 000CAE73 mov edx, [esp+0x30]
    c.ecx = R32(c.esp + 0x2Cu);  // 000CAE77 mov ecx, [esp+0x2C]
    W32(c.esp + 0x14u, c.edx);  // 000CAE7B mov [esp+0x14], edx
    c.edx = R32(c.esp + 0x38u);  // 000CAE7F mov edx, [esp+0x38]
    W32(c.esp, c.ecx);  // 000CAE83 mov [esp], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000CAE86 mov ecx, [esp+0x34]
    c.eax = 0u;  // 000CAE8A xor eax, eax
    W32(c.esp + 0x1Cu, c.edx);  // 000CAE8C mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.ecx);  // 000CAE90 mov [esp+0x18], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 000CAE94 mov ecx, [esp+0x3C]
    c.edx = c.esp;  // 000CAE98 lea edx, [esp]
    Push(c, c.edx);  // 000CAE9B push edx
    W32(c.esp + 0x10u, c.eax);  // 000CAE9C mov [esp+0x10], eax
    W32(c.esp + 0x8u, c.eax);  // 000CAEA0 mov [esp+0x08], eax
    W32(c.esp + 0x14u, 0x2u);  // 000CAEA4 mov dword ptr [esp+0x14], 0x02
    W32(c.esp + 0x24u, c.eax);  // 000CAEAC mov [esp+0x24], eax
    W32(c.esp + 0xCu, c.ecx);  // 000CAEB0 mov [esp+0x0C], ecx
    W32(c.esp + 0x28u, c.eax);  // 000CAEB4 mov [esp+0x28], eax
    CallAt(c, 0x000C9F70, 0x000CAEBD);  // 000CAEB8 call 0x000C9F70
    c.esp = c.esp + 0x2Cu;  // 000CAEBD add esp, 0x2C
    return Ret(c);  // 000CAEC0 ret
}

// File_QueueRequest: a read request without a callback built on the stack and queued (0xc9f70)
void File_QueueRequest(X86Context& c) {
    c.esp = c.esp - 0x28u;  // 000CAED0 sub esp, 0x28
    c.ecx = R32(c.esp + 0x2Cu);  // 000CAED3 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 000CAED7 mov edx, [esp+0x30]
    c.eax = 0u;  // 000CAEDB xor eax, eax
    W32(c.esp + 0xCu, c.eax);  // 000CAEDD mov [esp+0x0C], eax
    W32(c.esp + 0x4u, c.eax);  // 000CAEE1 mov [esp+0x04], eax
    W32(c.esp + 0x20u, c.eax);  // 000CAEE5 mov [esp+0x20], eax
    W32(c.esp + 0x8u, c.eax);  // 000CAEE9 mov [esp+0x08], eax
    W32(c.esp + 0x24u, c.eax);  // 000CAEED mov [esp+0x24], eax
    W32(c.esp, c.ecx);  // 000CAEF1 mov [esp], ecx
    c.ecx = R32(c.esp + 0x34u);  // 000CAEF4 mov ecx, [esp+0x34]
    W32(c.esp + 0x14u, c.edx);  // 000CAEF8 mov [esp+0x14], edx
    c.edx = R32(c.esp + 0x38u);  // 000CAEFC mov edx, [esp+0x38]
    c.eax = c.esp;  // 000CAF00 lea eax, [esp]
    Push(c, c.eax);  // 000CAF03 push eax
    W32(c.esp + 0x14u, 0x2u);  // 000CAF04 mov dword ptr [esp+0x14], 0x02
    W32(c.esp + 0x1Cu, c.ecx);  // 000CAF0C mov [esp+0x1C], ecx
    W32(c.esp + 0x20u, c.edx);  // 000CAF10 mov [esp+0x20], edx
    CallAt(c, 0x000C9F70, 0x000CAF19);  // 000CAF14 call 0x000C9F70
    c.esp = c.esp + 0x2Cu;  // 000CAF19 add esp, 0x2C
    return Ret(c);  // 000CAF1C ret
}

// Save_CloseFileHandles: the save's two open handles closed and cleared
void Save_CloseFileHandles(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(0x920EACu);  // 000D12C0 mov eax, [0x00920EAC]
    flags_a = c.eax;  // 000D12C5 test eax, eax
    W32(0x920EB0u, 0x0u);  // 000D12C7 mov dword ptr [0x00920EB0], 0x00
    if (flags_a != 0) {  // 000D12D1 jz 0x000D12E3
        Push(c, c.eax);  // 000D12D3 push eax
        CallAt(c, 0x001E7B0B, 0x000D12D9);  // 000D12D4 call 0x001E7B0B
        W32(0x920EACu, 0x0u);  // 000D12D9 mov dword ptr [0x00920EAC], 0x00
    }
    c.eax = R32(0x920DA0u);  // 000D12E3 mov eax, [0x00920DA0]
    // test eax, eax
    if (c.eax != 0) {  // 000D12EA jz 0x000D12FC
        Push(c, c.eax);  // 000D12EC push eax
        CallAt(c, 0x001E7B0B, 0x000D12F2);  // 000D12ED call 0x001E7B0B
        W32(0x920DA0u, 0x0u);  // 000D12F2 mov dword ptr [0x00920DA0], 0x00
    }
    return Ret(c);  // 000D12FC ret
}

// Save_CloseDevice: the save's handles closed and its device state cleared
void Save_CloseDevice(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(0x920EACu);  // 000D1300 mov eax, [0x00920EAC]
    Push(c, c.ebx);  // 000D1305 push ebx
    c.ebx = 0u;  // 000D1306 xor ebx, ebx
    flags_a = c.eax; flags_b = c.ebx;  // 000D1308 cmp eax, ebx
    W32(0x920EB0u, c.ebx);  // 000D130A mov [0x00920EB0], ebx
    if (flags_a != flags_b) {  // 000D1310 jz 0x000D131E
        Push(c, c.eax);  // 000D1312 push eax
        CallAt(c, 0x001E7B0B, 0x000D1318);  // 000D1313 call 0x001E7B0B
        W32(0x920EACu, c.ebx);  // 000D1318 mov [0x00920EAC], ebx
    }
    c.eax = R32(0x920DA0u);  // 000D131E mov eax, [0x00920DA0]
    // cmp eax, ebx
    if (c.eax != c.ebx) {  // 000D1325 jz 0x000D132D
        Push(c, c.eax);  // 000D1327 push eax
        CallAt(c, 0x001E7B0B, 0x000D132D);  // 000D1328 call 0x001E7B0B
    }
    W8(0x920DA8u, uint8_t((c.ebx & 0xFF)));  // 000D132D mov [0x00920DA8], bl
    W32(0x920DA0u, c.ebx);  // 000D1333 mov [0x00920DA0], ebx
    W32(0x920D90u, c.ebx);  // 000D1339 mov [0x00920D90], ebx
    W32(0x920D94u, c.ebx);  // 000D133F mov [0x00920D94], ebx
    W32(0x920D98u, c.ebx);  // 000D1345 mov [0x00920D98], ebx
    W32(0x920D9Cu, c.ebx);  // 000D134B mov [0x00920D9C], ebx
    W8(0x8C02D8u, uint8_t((c.ebx & 0xFF)));  // 000D1351 mov [0x008C02D8], bl
    W8(0x8C02D4u, uint8_t(0x3Fu));  // 000D1357 mov byte ptr [0x008C02D4], 0x3F
    c.ebx = Pop(c);  // 000D135E pop ebx
    return Ret(c);  // 000D135F ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(000BC0E0) { PhysBody_Reset(ctx); }
DECOMP_FUNC(000C9230) { File_UnlockMutex(ctx); }
DECOMP_FUNC(000C9880) { File_SetConfig(ctx); }
DECOMP_FUNC(000C9D40) { File_OpenRead(ctx); }
DECOMP_FUNC(000C9D60) { File_OpenReadEx(ctx); }
DECOMP_FUNC(000C9EA0) { File_GetRequestProgress(ctx); }
DECOMP_FUNC(000CAC20) { File_AbortRequestsForFile(ctx); }
DECOMP_FUNC(000CAD40) { File_InitSystem(ctx); }
DECOMP_FUNC(000CAE10) { File_Exists(ctx); }
DECOMP_FUNC(000CAE70) { File_QueueRequestEx(ctx); }
DECOMP_FUNC(000CAED0) { File_QueueRequest(ctx); }
DECOMP_FUNC(000D12C0) { Save_CloseFileHandles(ctx); }
DECOMP_FUNC(000D1300) { Save_CloseDevice(ctx); }

// ---- from sys_small2.cpp ----
// Small system functions, second batch: collision world sizes, physics worlds, sound voices and the file system's
// requests and handles.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// File_ServiceRequests: every reader of the table at 0x8bfe7c/0x8bfe80 polled (0xca150), the requests started or failed (0xca250) and completed (0xca380); whether any is still busy (+0x40)
void File_ServiceRequests(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x110u;  // 000CA500 sub esp, 0x110
    Push(c, c.ebx);  // 000CA506 push ebx
    c.ebx = R32(0x8BFE7Cu);  // 000CA507 mov ebx, [0x008BFE7C]
    Push(c, c.ebp);  // 000CA50D push ebp
    c.ebp = R32(0x8BFE80u);  // 000CA50E mov ebp, [0x008BFE80]
    Push(c, c.esi);  // 000CA514 push esi
    Push(c, c.edi);  // 000CA515 push edi
    c.edi = 0u;  // 000CA516 xor edi, edi
    ua = c.ebx; ub = c.edi;
    W32(c.esp + 0x14u, c.edi);  // 000CA51A mov [esp+0x14], edi
    W32(c.esp + 0x10u, c.ebp);  // 000CA51E mov [esp+0x10], ebp
    if (int32_t(ua) <= int32_t(ub)) goto loc_000CA54A;  // 000CA522 jle 0x000CA54A
    c.eax = c.esp + 0x20u;  // 000CA524 lea eax, [esp+0x20]
    c.ebp = c.ebp - c.eax;  // 000CA528 sub ebp, eax
    c.ebx = c.ebx;  // 000CA52A lea ebx, [ebx]
loc_000CA530:
    c.ecx = c.ebp + c.edi * 4;  // 000CA530 lea ecx, [ebp+edi*4]
    c.esi = R32(c.esp + c.ecx * 1 + 0x20u);  // 000CA534 mov esi, [esp+ecx*1+0x20]
    CallAt(c, 0x000CA150, 0x000CA53D);  // 000CA538 call 0x000CA150
    W32(c.esp + c.edi * 4 + 0x20u, c.eax);  // 000CA53D mov [esp+edi*4+0x20], eax
    c.edi = c.edi + 1u;  // 000CA541 inc edi
    if (int32_t(c.edi) < int32_t(c.ebx)) goto loc_000CA530;  // 000CA544 jl 0x000CA530
    c.ebp = R32(c.esp + 0x10u);  // 000CA546 mov ebp, [esp+0x10]
loc_000CA54A:
    if (int32_t(c.ebx) <= 0) goto loc_000CA5B0;  // 000CA54C jle 0x000CA5B0
    c.ecx = c.esp + 0x20u;  // 000CA54E lea ecx, [esp+0x20]
    c.ecx = c.ecx - c.ebp;  // 000CA552 sub ecx, ebp
    c.edi = c.esp + 0xA0u;  // 000CA554 lea edi, [esp+0xA0]
    c.esi = c.ebp;  // 000CA55B mov esi, ebp
    W32(c.esp + 0x1Cu, c.ecx);  // 000CA55D mov [esp+0x1C], ecx
    c.edi = c.edi - c.ebp;  // 000CA561 sub edi, ebp
    W32(c.esp + 0x18u, c.ebx);  // 000CA563 mov [esp+0x18], ebx
loc_000CA567:
    if (R32(c.ecx + c.esi * 1) != 0x0u) {  // 000CA56B jz 0x000CA59C
        if (c.ebx == 0x1u) {  // 000CA570 jnz 0x000CA587
            c.eax = 0u;  // 000CA572 xor eax, eax
            Push(c, c.eax);  // 000CA574 push eax
            CallAt(c, 0x000CA250, 0x000CA57A);  // 000CA575 call 0x000CA250
            c.ebp = R32(c.esp + 0x14u);  // 000CA57A mov ebp, [esp+0x14]
            c.ecx = R32(c.esp + 0x20u);  // 000CA57E mov ecx, [esp+0x20]
            c.esp = c.esp + 0x4u;  // 000CA582 add esp, 0x04
            goto loc_000CA59F;  // 000CA585 jmp 0x000CA59F
        }
        c.eax = R32(c.esi);  // 000CA587 mov eax, [esi]
        Push(c, c.eax);  // 000CA589 push eax
        CallAt(c, 0x000CA250, 0x000CA58F);  // 000CA58A call 0x000CA250
        c.ebp = R32(c.esp + 0x14u);  // 000CA58F mov ebp, [esp+0x14]
        c.ecx = R32(c.esp + 0x20u);  // 000CA593 mov ecx, [esp+0x20]
        c.esp = c.esp + 0x4u;  // 000CA597 add esp, 0x04
        goto loc_000CA59F;  // 000CA59A jmp 0x000CA59F
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CA59C or eax, 0xFFFFFFFF
loc_000CA59F:
    W32(c.edi + c.esi * 1, c.eax);  // 000CA59F mov [edi+esi*1], eax
    c.eax = R32(c.esp + 0x18u);  // 000CA5A2 mov eax, [esp+0x18]
    c.esi = c.esi + 0x4u;  // 000CA5A6 add esi, 0x04
    c.eax = c.eax - 1u;  // 000CA5A9 dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 000CA5AA mov [esp+0x18], eax
    if (ua != 0) goto loc_000CA567;  // 000CA5AE jnz 0x000CA567
loc_000CA5B0:
    c.esi = 0u;  // 000CA5B0 xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_000CA5E9;  // 000CA5B4 jle 0x000CA5E9
    c.edi = c.ebp;  // 000CA5B6 mov edi, ebp
    c.edx = c.esp + 0xA0u;  // 000CA5B8 lea edx, [esp+0xA0]
    c.edi = c.edi - c.edx;  // 000CA5BF sub edi, edx
loc_000CA5C1:
    c.eax = R32(c.esp + c.esi * 4 + 0xA0u);  // 000CA5C1 mov eax, [esp+esi*4+0xA0]
    if (c.eax != 0xFFFFFFFFu) {  // 000CA5CB jz 0x000CA5E4
        c.ecx = c.edi + c.esi * 4;  // 000CA5CD lea ecx, [edi+esi*4]
        c.edx = R32(c.esp + c.ecx * 1 + 0xA0u);  // 000CA5D0 mov edx, [esp+ecx*1+0xA0]
        Push(c, c.edx);  // 000CA5D7 push edx
        CallAt(c, 0x000CA380, 0x000CA5DD);  // 000CA5D8 call 0x000CA380
        c.ebp = R32(c.esp + 0x14u);  // 000CA5DD mov ebp, [esp+0x14]
        c.esp = c.esp + 0x4u;  // 000CA5E1 add esp, 0x04
    }
    c.esi = c.esi + 1u;  // 000CA5E4 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_000CA5C1;  // 000CA5E7 jl 0x000CA5C1
loc_000CA5E9:
    c.eax = 0u;  // 000CA5E9 xor eax, eax
    if (int32_t(c.ebx) <= 0) goto loc_000CA608;  // 000CA5ED jle 0x000CA608
loc_000CA5F0:
    c.ecx = R32(c.ebp + c.eax * 4);  // 000CA5F0 mov ecx, [ebp+eax*4]
    c.edx = R32(c.ecx + 0x40u);  // 000CA5F4 mov edx, [ecx+0x40]
    if (c.edx != 0) {  // 000CA5F9 jz 0x000CA603
        W32(c.esp + 0x14u, 0x1u);  // 000CA5FB mov dword ptr [esp+0x14], 0x01
    }
    c.eax = c.eax + 1u;  // 000CA603 inc eax
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_000CA5F0;  // 000CA606 jl 0x000CA5F0
loc_000CA608:
    c.eax = R32(c.esp + 0x14u);  // 000CA608 mov eax, [esp+0x14]
    c.edi = Pop(c);  // 000CA60C pop edi
    c.esi = Pop(c);  // 000CA60D pop esi
    c.ebp = Pop(c);  // 000CA60E pop ebp
    c.ebx = Pop(c);  // 000CA60F pop ebx
    c.esp = c.esp + 0x110u;  // 000CA610 add esp, 0x110
    return Ret(c);  // 000CA616 ret
}

// HandlePool_Init: a handle pool over a block of the count and item size given (power-of-two mask, a free and a used list), every item linked on the free list with its index; 0 for a bad count or size
void HandlePool_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000CB390 push esi
    Push(c, c.edi);  // 000CB391 push edi
    c.edi = R32(c.esp + 0x14u);  // 000CB392 mov edi, [esp+0x14]
    if (int32_t(c.edi) <= 0) goto loc_000CB435;  // 000CB398 jle 0x000CB435
    if (c.edi > 0xFFFFFu) goto loc_000CB435;  // 000CB3A4 jnbe 0x000CB435
    c.esi = R32(c.esp + 0x18u);  // 000CB3AA mov esi, [esp+0x18]
    if (c.esi < 0xCu) goto loc_000CB435;  // 000CB3B1 jb 0x000CB435
    c.ecx = 0u;  // 000CB3B7 xor ecx, ecx
    c.eax = c.edi;  // 000CB3B9 mov eax, edi
    goto loc_000CB3C0;  // 000CB3BB jmp 0x000CB3C0
loc_000CB3C0:
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CB3C0 sar eax, 0x01
    c.ecx = c.ecx + 1u;  // 000CB3C2 inc ecx
    if (c.eax != 0) goto loc_000CB3C0;  // 000CB3C5 jnz 0x000CB3C0
    c.edx = R32(c.esp + 0xCu);  // 000CB3C7 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x10u);  // 000CB3CB mov eax, [esp+0x10]
    W32(c.edx, c.eax);  // 000CB3CF mov [edx], eax
    c.eax = 0x1u;  // 000CB3D1 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 000CB3D6 shl eax, cl
    W32(c.edx + 0x1Cu, c.esi);  // 000CB3D8 mov [edx+0x1C], esi
    W32(c.edx + 0x20u, c.edi);  // 000CB3DB mov [edx+0x20], edi
    c.esi = c.esi | 0xFFFFFFFFu;  // 000CB3DE or esi, 0xFFFFFFFF
    c.eax = c.eax - 1u;  // 000CB3E1 dec eax
    W32(c.edx + 0x24u, c.eax);  // 000CB3E2 mov [edx+0x24], eax
    c.ecx = c.edx + 0x4u;  // 000CB3E5 lea ecx, [edx+0x04]
    W32(c.ecx + 0x8u, c.esi);  // 000CB3E8 mov [ecx+0x08], esi
    c.eax = c.edx + 0x10u;  // 000CB3EB lea eax, [edx+0x10]
    W32(c.ecx, c.ecx);  // 000CB3EE mov [ecx], ecx
    W32(c.ecx + 0x4u, c.ecx);  // 000CB3F0 mov [ecx+0x04], ecx
    W32(c.eax + 0x8u, c.esi);  // 000CB3F3 mov [eax+0x08], esi
    c.esi = 0u;  // 000CB3F6 xor esi, esi
    ua = c.edi;
    W32(c.eax, c.eax);  // 000CB3FA mov [eax], eax
    W32(c.eax + 0x4u, c.eax);  // 000CB3FC mov [eax+0x04], eax
    if (int32_t(ua) <= 0) goto loc_000CB42D;  // 000CB3FF jle 0x000CB42D
    Push(c, c.ebx);  // 000CB401 push ebx
loc_000CB402:
    c.eax = R32(c.edx + 0x1Cu);  // 000CB402 mov eax, [edx+0x1C]
    c.ebx = R32(c.edx);  // 000CB405 mov ebx, [edx]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(c.esi));  // 000CB407 imul eax, esi
    c.eax = c.eax + c.ebx;  // 000CB40A add eax, ebx
    c.ebx = c.esi;  // 000CB40C mov ebx, esi
    c.ebx = c.ebx | 0x80000000u;  // 000CB40E or ebx, 0x80000000
    W32(c.eax + 0x8u, c.ebx);  // 000CB414 mov [eax+0x08], ebx
    W32(c.eax, c.ecx);  // 000CB417 mov [eax], ecx
    c.ebx = R32(c.ecx + 0x4u);  // 000CB419 mov ebx, [ecx+0x04]
    W32(c.eax + 0x4u, c.ebx);  // 000CB41C mov [eax+0x04], ebx
    c.ebx = R32(c.ecx + 0x4u);  // 000CB41F mov ebx, [ecx+0x04]
    c.esi = c.esi + 1u;  // 000CB422 inc esi
    ua = c.esi; ub = c.edi;
    W32(c.ebx, c.eax);  // 000CB425 mov [ebx], eax
    W32(c.ecx + 0x4u, c.eax);  // 000CB427 mov [ecx+0x04], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_000CB402;  // 000CB42A jl 0x000CB402
    c.ebx = Pop(c);  // 000CB42C pop ebx
loc_000CB42D:
    c.edi = Pop(c);  // 000CB42D pop edi
    c.eax = 0x1u;  // 000CB42E mov eax, 0x01
    c.esi = Pop(c);  // 000CB433 pop esi
    return Ret(c);  // 000CB434 ret
loc_000CB435:
    c.edi = Pop(c);  // 000CB435 pop edi
    c.eax = 0u;  // 000CB436 xor eax, eax
    c.esi = Pop(c);  // 000CB438 pop esi
    return Ret(c);  // 000CB439 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(000CA500) { File_ServiceRequests(ctx); }
DECOMP_FUNC(000CB390) { HandlePool_Init(ctx); }
