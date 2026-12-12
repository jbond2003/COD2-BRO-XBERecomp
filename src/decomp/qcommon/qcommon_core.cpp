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

// ---- from a1_r28.cpp ----
// Agent 1, round 28: small functions from 0x103780 to 0x11FFF0: the spectrum analysis helpers the sound code calls
// (band tables, fast log2 and exp2, peak picking, bit reversal copies for the FFT, a Park-Miller generator), and the
// mission script runtime: calls through the script interface (the function pointers at 0x922150..0x922F00 the
// mission sections use), script string formatting, key table callbacks, waits, and the per mission Level classes'
// destructors (their names come from the game's own RTTI, e.g. tunisia_wad::Level).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. x87 code keeps the game's stack and precision
// steps (x87_prec) as the recompiled code does. Script strings hold a pointer to their rep, whose text starts at +6.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// AnimWad_Thunk45EBE0 (0011AA90): tail jump to 0x45EBE0
void AnimWad_Thunk45EBE0(X86Context& c) {
    return Jump(c, 0x0045EBE0);  // 0011AA90 jmp 0x0045EBE0
}

// ScrObjRef_Construct (0011FA40): stores a handle, clears a flag and passes the text at 0x7FC050 as a script string to the script interface (0x922B54)
void ScrObjRef_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0011FA40 push 0xFFFFFFFF
    Push(c, 0x36B0E8u);  // 0011FA42 push 0x36B0E8
    c.eax = R32(c.fs_base);  // 0011FA47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011FA4D push eax
    W32(c.fs_base, c.esp);  // 0011FA4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0011FA55 push ecx
    c.eax = R32(c.esp + 0x14u);  // 0011FA56 mov eax, [esp+0x14]
    Push(c, c.esi);  // 0011FA5A push esi
    c.esi = c.ecx;  // 0011FA5B mov esi, ecx
    W32(c.esi, c.eax);  // 0011FA5D mov [esi], eax
    Push(c, 0x7FC050u);  // 0011FA5F push 0x7FC050
    c.ecx = c.esp + 0x1Cu;  // 0011FA64 lea ecx, [esp+0x1C]
    W8(c.esi + 0x4u, uint8_t(0x0u));  // 0011FA68 mov byte ptr [esi+0x04], 0x00
    CallAt(c, 0x0011EB50, 0x0011FA71);  // 0011FA6C call 0x0011EB50   <<ScriptString_FromText*
    Push(c, c.ecx);  // 0011FA71 push ecx
    c.edx = c.esp + 0x1Cu;  // 0011FA72 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 0011FA76 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0011FA78 mov [esp+0x08], esp
    Push(c, c.edx);  // 0011FA7C push edx
    W32(c.esp + 0x18u, 0x0u);  // 0011FA7D mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0011FA8A);  // 0011FA85 call 0x0011D5E0   <<ScriptString_Copy
    c.eax = R32(c.esi);  // 0011FA8A mov eax, [esi]
    Push(c, c.eax);  // 0011FA8C push eax
    CallAt(c, R32(0x922B54u), 0x0011FA93);  // 0011FA8D call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0011FA93 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0011FA96 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0011FA9A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0011FAA7);  // 0011FAA2 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0011FAA7 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0011FAAB mov eax, esi
    W32(c.fs_base, c.ecx);  // 0011FAAD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0011FAB4 pop esi
    c.esp = c.esp + 0x10u;  // 0011FAB5 add esp, 0x10
    return Ret(c, 0x4);  // 0011FAB8 ret 0x04
}

// ScrNotify_Callback6730AE8 (0011FBF0): waits on the key 0x6730AE8, then the script interface's 0x922540 with the argument
void ScrNotify_Callback6730AE8(X86Context& c) {
    c.eax = 0x6730AE8u;  // 0011FBF0 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0011FBF5 push eax
    Push(c, c.ecx);  // 0011FBF6 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0011FBF7 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 0011FBFB mov eax, esp
    W32(c.eax, c.ecx);  // 0011FBFD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0011FC04);  // 0011FBFF call 0x0011E570
    c.edx = R32(c.esp + 0x14u);  // 0011FC04 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0011FC08 push edx
    CallAt(c, R32(0x922540u), 0x0011FC0F);  // 0011FC09 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0011FC0F add esp, 0x0C
    return Ret(c);  // 0011FC12 ret
}

// Nop_0011FC60 (0011FC60): an empty function (ret)
void Nop_0011FC60(X86Context& c) {
    return Ret(c);  // 0011FC60 ret
}

// Nop_0011FC70 (0011FC70): an empty function (ret)
void Nop_0011FC70(X86Context& c) {
    return Ret(c);  // 0011FC70 ret
}

// ScrNative_DistanceCheck (0011FC80): a float result: 0 for two names (0x823530, 0x82352C), else from two vectors (0x922B20) compared against a limit
void ScrNative_DistanceCheck(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0011FC80 push 0xFFFFFFFF
    Push(c, 0x36B108u);  // 0011FC82 push 0x36B108
    c.eax = R32(c.fs_base);  // 0011FC87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0011FC8D push eax
    W32(c.fs_base, c.esp);  // 0011FC8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0011FC95 sub esp, 0x34
    c.xmm[0] = X86Xmm{};  // 0011FC98 xorps xmm0, xmm0
    c.eax = c.esp + 0x4Cu;  // 0011FC9B lea eax, [esp+0x4C]
    Push(c, 0x823530u);  // 0011FC9F push 0x823530
    Push(c, c.eax);  // 0011FCA4 push eax
    W32(c.esp + 0x44u, 0x0u);  // 0011FCA5 mov dword ptr [esp+0x44], 0x00
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0011FCAD movss [esp+0x08], xmm0
    CallAt(c, 0x0011D7C0, 0x0011FCB8);  // 0011FCB3 call 0x0011D7C0   <<ScriptString_Equals
    c.esp = c.esp + 0x8u;  // 0011FCB8 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0011FD48;  // 0011FCBD jnz 0x0011FD48
    c.ecx = c.esp + 0x4Cu;  // 0011FCC3 lea ecx, [esp+0x4C]
    Push(c, 0x82352Cu);  // 0011FCC7 push 0x82352C
    Push(c, c.ecx);  // 0011FCCC push ecx
    CallAt(c, 0x0011D7C0, 0x0011FCD2);  // 0011FCCD call 0x0011D7C0   <<ScriptString_Equals
    c.esp = c.esp + 0x8u;  // 0011FCD2 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0011FD48;  // 0011FCD7 jnz 0x0011FD48
    c.edx = R32(c.esp + 0x48u);  // 0011FCD9 mov edx, [esp+0x48]
    Push(c, c.edx);  // 0011FCDD push edx
    c.eax = c.esp + 0x20u;  // 0011FCDE lea eax, [esp+0x20]
    Push(c, c.eax);  // 0011FCE2 push eax
    CallAt(c, R32(0x922B20u), 0x0011FCE9);  // 0011FCE3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0011FCE9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0011FCEB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0011FCEE mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 0011FCF1 mov [esp+0x18], ecx
    c.ecx = R32(0x922EECu);  // 0011FCF5 mov ecx, [0x00922EEC]
    W32(c.esp + 0x1Cu, c.edx);  // 0011FCFB mov [esp+0x1C], edx
    Push(c, c.ecx);  // 0011FCFF push ecx
    c.edx = c.esp + 0x34u;  // 0011FD00 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0011FD04 push edx
    W32(c.esp + 0x28u, c.eax);  // 0011FD05 mov [esp+0x28], eax
    CallAt(c, R32(0x922B20u), 0x0011FD0F);  // 0011FD09 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0011FD0F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0011FD11 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0011FD14 mov eax, [eax+0x08]
    W32(c.esp + 0x14u, c.ecx);  // 0011FD17 mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0011FD1B movss xmm0, dword ptr [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0011FD21 add esp, 0x10
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x10u);
    LoadSS(c, 0, R32(0x7F6A08u));  // 0011FD29 movss xmm0, dword ptr [0x007F6A08]
    W32(c.esp + 0x8u, c.edx);  // 0011FD31 mov [esp+0x08], edx
    W32(c.esp + 0xCu, c.eax);  // 0011FD35 mov [esp+0x0C], eax
    if (!(fa > fb)) {  // 0011FD39 jnbe 0x0011FD43
        LoadSS(c, 0, R32(0x83EE38u));  // 0011FD3B movss xmm0, dword ptr [0x0083EE38]
    }
    W32(c.esp, c.xmm[0].u[0]);  // 0011FD43 movss [esp], xmm0
loc_0011FD48:
    c.ecx = R32(c.esp);  // 0011FD48 mov ecx, [esp]
    Push(c, c.esi);  // 0011FD4B push esi
    c.esi = R32(c.esp + 0x48u);  // 0011FD4C mov esi, [esp+0x48]
    W32(c.esi, c.ecx);  // 0011FD50 mov [esi], ecx
    c.ecx = c.esp + 0x50u;  // 0011FD52 lea ecx, [esp+0x50]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0011FD56 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0011FD63);  // 0011FD5E call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0011FD63 mov ecx, [esp+0x38]
    c.eax = c.esi;  // 0011FD67 mov eax, esi
    c.esi = Pop(c);  // 0011FD69 pop esi
    W32(c.fs_base, c.ecx);  // 0011FD6A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 0011FD71 add esp, 0x40
    return Ret(c);  // 0011FD74 ret
}

// Nop_0011FF80 (0011FF80): an empty function (ret)
void Nop_0011FF80(X86Context& c) {
    return Ret(c);  // 0011FF80 ret
}

// Nop_0011FF90 (0011FF90): an empty function (ret)
void Nop_0011FF90(X86Context& c) {
    return Ret(c);  // 0011FF90 ret
}

// ScrString_ReleaseTwoArgs (0011FFA0): releases two script strings passed by value
void ScrString_ReleaseTwoArgs(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0011FFA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0011FFA6 push 0xFFFFFFFF
    Push(c, 0x36B156u);  // 0011FFA8 push 0x36B156
    Push(c, c.eax);  // 0011FFAD push eax
    W32(c.fs_base, c.esp);  // 0011FFAE mov fs:[0x00000000], esp
    c.ecx = c.esp + 0x14u;  // 0011FFB5 lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0x0u);  // 0011FFB9 mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x0011FFC6);  // 0011FFC1 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0011FFC6 lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0011FFCA mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0011FFD7);  // 0011FFD2 call 0x0011D640
    c.ecx = R32(c.esp);  // 0011FFD7 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0011FFDA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0011FFE1 add esp, 0x0C
    return Ret(c);  // 0011FFE4 ret
}

// Nop_0011FFF0 (0011FFF0): an empty function (ret)
void Nop_0011FFF0(X86Context& c) {
    return Ret(c);  // 0011FFF0 ret
}
}  // namespace
DECOMP_FUNC(0011AA90) { decomp::AnimWad_Thunk45EBE0(ctx); }
DECOMP_FUNC(0011FA40) { decomp::ScrObjRef_Construct(ctx); }
DECOMP_FUNC(0011FBF0) { decomp::ScrNotify_Callback6730AE8(ctx); }
DECOMP_FUNC(0011FC60) { decomp::Nop_0011FC60(ctx); }
DECOMP_FUNC(0011FC70) { decomp::Nop_0011FC70(ctx); }
DECOMP_FUNC(0011FC80) { decomp::ScrNative_DistanceCheck(ctx); }
DECOMP_FUNC(0011FF80) { decomp::Nop_0011FF80(ctx); }
DECOMP_FUNC(0011FF90) { decomp::Nop_0011FF90(ctx); }
DECOMP_FUNC(0011FFA0) { decomp::ScrString_ReleaseTwoArgs(ctx); }
DECOMP_FUNC(0011FFF0) { decomp::Nop_0011FFF0(ctx); }

// ---- from a1_r29.cpp ----
// Agent 1, round 29: small functions from 0x120000 to 0x12A670, the mission script code of the first missions:
// empty script callbacks, unwind funclets that release script strings, script field defaults and tests (keys added
// to an entity's script table with an undefined value when missing), turret and flak helpers (fire while alive,
// wait for "turret_fire"), waits for "trigger" and other names (0x11E750), small vector builders and the getters
// and setters of the tank tuning globals at 0x8CD3F8..0x8CD4DC.
// Names follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where it names
// them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Script strings hold a pointer to their rep,
// whose text starts at +6. Calls through the script interface (the function pointers at 0x922150..0x922F00) are
// indirect calls, as in the game.
//
namespace decomp {
namespace {
using namespace regs;
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
}  // namespace

// Nop_00120330 (00120330): an empty function (ret)
void Nop_00120330(X86Context& c) {
    return Ret(c);  // 00120330 ret
}

// Unwind_ReleaseStr_00120350 (00120350): an unwind funclet: releases the script string at esp+0x14 (tail jump to the release, 0x11D640)
void Unwind_ReleaseStr_00120350(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 00120350 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 00120354 jmp 0x0011D640
}

// Unwind_ReleaseStr_00120360 (00120360): an unwind funclet: releases the script string at esp+0x14 (tail jump to the release, 0x11D640)
void Unwind_ReleaseStr_00120360(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 00120360 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 00120364 jmp 0x0011D640
}

// Unwind_ReleaseStr_00120370 (00120370): an unwind funclet: releases the script string at esp+0x14 (tail jump to the release, 0x11D640)
void Unwind_ReleaseStr_00120370(X86Context& c) {
    c.ecx = c.esp + 0x14u;  // 00120370 lea ecx, [esp+0x14]
    return Jump(c, 0x0011D640);  // 00120374 jmp 0x0011D640
}

// ScrField_Slot_E6F61FA4 (00129180): the slot of key 0xE6F61FA4 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_E6F61FA4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129180 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00129184 push eax
    CallAt(c, 0x0011DB20, 0x0012918A);  // 00129185 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012918A add esp, 0x04
    if (c.eax == 0) {  // 0012918F jnz 0x00129196
        c.eax = 0x922E94u;  // 00129191 mov eax, 0x922E94
    }
    Push(c, 0xE6F61FA4u);  // 00129196 push 0xE6F61FA4
    c.ecx = c.eax;  // 0012919B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001291A2);  // 0012919D call 0x00458DA0
    return Ret(c);  // 001291A2 ret
}

// ScrField_IsSet_E6F61FA4 (001291B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE6F61FA4 there holds a defined value
void ScrField_IsSet_E6F61FA4(X86Context& c) {
    Push(c, c.ecx);  // 001291B0 push ecx
    Push(c, c.esi);  // 001291B1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001291B2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001291B6 push esi
    CallAt(c, R32(0x922214u), 0x001291BD);  // 001291B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001291BD add esp, 0x04
    if (c.eax != 0) {  // 001291C2 jz 0x001291D1
        Push(c, c.esi);  // 001291C4 push esi
        CallAt(c, 0x0011DB20, 0x001291CA);  // 001291C5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001291CA add esp, 0x04
        if (c.eax != 0) goto loc_001291DB;  // 001291CF jnz 0x001291DB
    }
    c.eax = R32(c.esp + 0xCu);  // 001291D1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001291D5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001291D8 pop esi
    c.ecx = Pop(c);  // 001291D9 pop ecx
    return Ret(c);  // 001291DA ret
loc_001291DB:
    Push(c, 0xE6F61FA4u);  // 001291DB push 0xE6F61FA4
    c.ecx = c.esp + 0x8u;  // 001291E0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001291E4 push ecx
    c.ecx = c.eax;  // 001291E5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001291EC);  // 001291E7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001291EC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001291EE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001291F4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001291F7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001291FB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00129202);  // 001291FD call 0x0011D640
    c.eax = c.esi;  // 00129202 mov eax, esi
    c.esi = Pop(c);  // 00129204 pop esi
    c.ecx = Pop(c);  // 00129205 pop ecx
    return Ret(c);  // 00129206 ret
}

// ScrField_IsSet_7F3C9F90 (001292F0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x7F3C9F90 there holds a defined value
void ScrField_IsSet_7F3C9F90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001292F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001292F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001292F5 push esi
    CallAt(c, R32(0x922214u), 0x001292FC);  // 001292F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001292FC add esp, 0x04
    if (c.eax != 0) {  // 00129301 jz 0x00129310
        Push(c, c.esi);  // 00129303 push esi
        CallAt(c, 0x0011DB20, 0x00129309);  // 00129304 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129309 add esp, 0x04
        if (c.eax != 0) goto loc_00129319;  // 0012930E jnz 0x00129319
    }
    c.eax = R32(c.esp + 0x8u);  // 00129310 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129314 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129317 pop esi
    return Ret(c);  // 00129318 ret
loc_00129319:
    Push(c, 0x7F3C9F90u);  // 00129319 push 0x7F3C9F90
    c.ecx = c.eax;  // 0012931E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129325);  // 00129320 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00129327 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012932D jz 0x0012933E
        c.eax = R32(c.eax);  // 0012932F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129333 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129337 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012933A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012933C pop esi
        return Ret(c);  // 0012933D ret
    }
    c.eax = c.ecx;  // 0012933E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129342 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129346 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129349 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012934B pop esi
    return Ret(c);  // 0012934C ret
}

// ScrField_IsSet_19738AF8 (001293A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x19738AF8 there holds a defined value
void ScrField_IsSet_19738AF8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001293A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001293A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001293A5 push esi
    CallAt(c, R32(0x922214u), 0x001293AC);  // 001293A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001293AC add esp, 0x04
    if (c.eax != 0) {  // 001293B1 jz 0x001293C0
        Push(c, c.esi);  // 001293B3 push esi
        CallAt(c, 0x0011DB20, 0x001293B9);  // 001293B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001293B9 add esp, 0x04
        if (c.eax != 0) goto loc_001293C9;  // 001293BE jnz 0x001293C9
    }
    c.eax = R32(c.esp + 0x8u);  // 001293C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001293C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001293C7 pop esi
    return Ret(c);  // 001293C8 ret
loc_001293C9:
    Push(c, 0x19738AF8u);  // 001293C9 push 0x19738AF8
    c.ecx = c.eax;  // 001293CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001293D5);  // 001293D0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001293D7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 001293DD jz 0x001293EE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001293DF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 001293E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001293E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001293EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001293EC pop esi
        return Ret(c);  // 001293ED ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 001293EE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 001293F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001293F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001293F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001293FB pop esi
    return Ret(c);  // 001293FC ret
}

// ScrField_Default_59CB9DD1 (00129400): adds key 0x59CB9DD1 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int (0x922EB4) when missing
void ScrField_Default_59CB9DD1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129400 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00129404 push esi
    Push(c, c.eax);  // 00129405 push eax
    CallAt(c, 0x0011DB20, 0x0012940B);  // 00129406 call 0x0011DB20
    c.esi = c.eax;  // 0012940B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012940D add esp, 0x04
    if (c.esi == 0) {  // 00129412 jnz 0x00129419
        c.esi = 0x922E94u;  // 00129414 mov esi, 0x922E94
    }
    Push(c, 0x59CB9DD1u);  // 00129419 push 0x59CB9DD1
    c.ecx = c.esi;  // 0012941E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129425);  // 00129420 call 0x0011DB70
    if (c.eax == 0) {  // 00129427 jnz 0x0012943B
        c.eax = R32(0x922EB4u);  // 00129429 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0012942E push eax
        Push(c, 0x59CB9DD1u);  // 0012942F push 0x59CB9DD1
        c.ecx = c.esi;  // 00129434 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012943B);  // 00129436 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012943B pop esi
    return Ret(c);  // 0012943C ret
}

// ScrField_IsSet_59CB9DD1 (00129440): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x59CB9DD1 there holds a defined value
void ScrField_IsSet_59CB9DD1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129440 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129441 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129445 push esi
    CallAt(c, R32(0x922214u), 0x0012944C);  // 00129446 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012944C add esp, 0x04
    if (c.eax != 0) {  // 00129451 jz 0x00129460
        Push(c, c.esi);  // 00129453 push esi
        CallAt(c, 0x0011DB20, 0x00129459);  // 00129454 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129459 add esp, 0x04
        if (c.eax != 0) goto loc_00129469;  // 0012945E jnz 0x00129469
    }
    c.eax = R32(c.esp + 0x8u);  // 00129460 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129464 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129467 pop esi
    return Ret(c);  // 00129468 ret
loc_00129469:
    Push(c, 0x59CB9DD1u);  // 00129469 push 0x59CB9DD1
    c.ecx = c.eax;  // 0012946E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129475);  // 00129470 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00129477 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0012947D jz 0x0012948E
        c.eax = R32(c.eax);  // 0012947F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129483 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129487 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012948A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012948C pop esi
        return Ret(c);  // 0012948D ret
    }
    c.eax = c.ecx;  // 0012948E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129492 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129496 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129499 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012949B pop esi
    return Ret(c);  // 0012949C ret
}

// ScrField_Slot_46861906 (001294A0): the slot of key 0x46861906 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_46861906(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001294A0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001294A4 push eax
    CallAt(c, 0x0011DB20, 0x001294AA);  // 001294A5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001294AA add esp, 0x04
    if (c.eax == 0) {  // 001294AF jnz 0x001294B6
        c.eax = 0x922E94u;  // 001294B1 mov eax, 0x922E94
    }
    Push(c, 0x46861906u);  // 001294B6 push 0x46861906
    c.ecx = c.eax;  // 001294BB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001294C2);  // 001294BD call 0x00458DA0
    return Ret(c);  // 001294C2 ret
}

// ScrField_IsSet_46861906 (001294D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x46861906 there holds a defined value
void ScrField_IsSet_46861906(X86Context& c) {
    Push(c, c.ecx);  // 001294D0 push ecx
    Push(c, c.esi);  // 001294D1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001294D2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001294D6 push esi
    CallAt(c, R32(0x922214u), 0x001294DD);  // 001294D7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001294DD add esp, 0x04
    if (c.eax != 0) {  // 001294E2 jz 0x001294F1
        Push(c, c.esi);  // 001294E4 push esi
        CallAt(c, 0x0011DB20, 0x001294EA);  // 001294E5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001294EA add esp, 0x04
        if (c.eax != 0) goto loc_001294FB;  // 001294EF jnz 0x001294FB
    }
    c.eax = R32(c.esp + 0xCu);  // 001294F1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001294F5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001294F8 pop esi
    c.ecx = Pop(c);  // 001294F9 pop ecx
    return Ret(c);  // 001294FA ret
loc_001294FB:
    Push(c, 0x46861906u);  // 001294FB push 0x46861906
    c.ecx = c.esp + 0x8u;  // 00129500 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00129504 push ecx
    c.ecx = c.eax;  // 00129505 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012950C);  // 00129507 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012950C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012950E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00129514 setnz dl
    c.ecx = c.esp + 0x4u;  // 00129517 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012951B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00129522);  // 0012951D call 0x0011D640
    c.eax = c.esi;  // 00129522 mov eax, esi
    c.esi = Pop(c);  // 00129524 pop esi
    c.ecx = Pop(c);  // 00129525 pop ecx
    return Ret(c);  // 00129526 ret
}

// ScrField_Default_25BF26C6 (00129530): adds key 0x25BF26C6 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined float when missing
void ScrField_Default_25BF26C6(X86Context& c) {
    Push(c, c.ecx);  // 00129530 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00129531 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00129535 push esi
    Push(c, c.eax);  // 00129536 push eax
    CallAt(c, 0x0011DB20, 0x0012953C);  // 00129537 call 0x0011DB20
    c.esi = c.eax;  // 0012953C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012953E add esp, 0x04
    if (c.esi == 0) {  // 00129543 jnz 0x0012954A
        c.esi = 0x922E94u;  // 00129545 mov esi, 0x922E94
    }
    Push(c, 0x25BF26C6u);  // 0012954A push 0x25BF26C6
    c.ecx = c.esi;  // 0012954F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129556);  // 00129551 call 0x0011DB70
    if (c.eax == 0) {  // 00129558 jnz 0x00129579
        LoadSS(c, 0, R32(0x922EACu));  // 0012955A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00129562 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00129568 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012956C push ecx
        Push(c, 0x25BF26C6u);  // 0012956D push 0x25BF26C6
        c.ecx = c.esi;  // 00129572 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129579);  // 00129574 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129579 pop esi
    c.ecx = Pop(c);  // 0012957A pop ecx
    return Ret(c);  // 0012957B ret
}

// ScrField_IsSet_25BF26C6 (00129580): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x25BF26C6 there holds a defined value
void ScrField_IsSet_25BF26C6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00129580 push ecx
    Push(c, c.esi);  // 00129581 push esi
    c.esi = R32(c.esp + 0x10u);  // 00129582 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00129586 push esi
    CallAt(c, R32(0x922214u), 0x0012958D);  // 00129587 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012958D add esp, 0x04
    if (c.eax != 0) {  // 00129592 jz 0x001295A1
        Push(c, c.esi);  // 00129594 push esi
        CallAt(c, 0x0011DB20, 0x0012959A);  // 00129595 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012959A add esp, 0x04
        if (c.eax != 0) goto loc_001295AB;  // 0012959F jnz 0x001295AB
    }
    c.eax = R32(c.esp + 0xCu);  // 001295A1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001295A5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001295A8 pop esi
    c.ecx = Pop(c);  // 001295A9 pop ecx
    return Ret(c);  // 001295AA ret
loc_001295AB:
    Push(c, 0x25BF26C6u);  // 001295AB push 0x25BF26C6
    c.ecx = c.eax;  // 001295B0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001295B7);  // 001295B2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 001295B9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 001295C1 jz 0x001295C7
        c.eax = R32(c.eax);  // 001295C3 mov eax, [eax]
        goto loc_001295D1;  // 001295C5 jmp 0x001295D1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001295C7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 001295CD mov eax, [esp+0x04]
loc_001295D1:
    W32(c.esp + 0x4u, c.eax);  // 001295D1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 001295D5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001295DE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001295E2 jnp 0x001295F7
        c.eax = 0x1u;  // 001295E4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 001295EB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001295EF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001295F2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001295F4 pop esi
        c.ecx = Pop(c);  // 001295F5 pop ecx
        return Ret(c);  // 001295F6 ret
    }
    c.eax = 0u;  // 001295F7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 001295FB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001295FF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129602 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129604 pop esi
    c.ecx = Pop(c);  // 00129605 pop ecx
    return Ret(c);  // 00129606 ret
}

// ScrField_Slot_55576ED6 (00129610): the slot of key 0x55576ED6 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_55576ED6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129610 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00129614 push eax
    CallAt(c, 0x0011DB20, 0x0012961A);  // 00129615 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012961A add esp, 0x04
    if (c.eax == 0) {  // 0012961F jnz 0x00129626
        c.eax = 0x922E94u;  // 00129621 mov eax, 0x922E94
    }
    Push(c, 0x55576ED6u);  // 00129626 push 0x55576ED6
    c.ecx = c.eax;  // 0012962B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00129632);  // 0012962D call 0x00458DA0
    return Ret(c);  // 00129632 ret
}

// ScrField_IsSet_55576ED6 (00129640): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x55576ED6 there holds a defined value
void ScrField_IsSet_55576ED6(X86Context& c) {
    Push(c, c.ecx);  // 00129640 push ecx
    Push(c, c.esi);  // 00129641 push esi
    c.esi = R32(c.esp + 0x10u);  // 00129642 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00129646 push esi
    CallAt(c, R32(0x922214u), 0x0012964D);  // 00129647 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012964D add esp, 0x04
    if (c.eax != 0) {  // 00129652 jz 0x00129661
        Push(c, c.esi);  // 00129654 push esi
        CallAt(c, 0x0011DB20, 0x0012965A);  // 00129655 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012965A add esp, 0x04
        if (c.eax != 0) goto loc_0012966B;  // 0012965F jnz 0x0012966B
    }
    c.eax = R32(c.esp + 0xCu);  // 00129661 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00129665 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129668 pop esi
    c.ecx = Pop(c);  // 00129669 pop ecx
    return Ret(c);  // 0012966A ret
loc_0012966B:
    Push(c, 0x55576ED6u);  // 0012966B push 0x55576ED6
    c.ecx = c.esp + 0x8u;  // 00129670 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00129674 push ecx
    c.ecx = c.eax;  // 00129675 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012967C);  // 00129677 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012967C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012967E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00129684 setnz dl
    c.ecx = c.esp + 0x4u;  // 00129687 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012968B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00129692);  // 0012968D call 0x0011D640
    c.eax = c.esi;  // 00129692 mov eax, esi
    c.esi = Pop(c);  // 00129694 pop esi
    c.ecx = Pop(c);  // 00129695 pop ecx
    return Ret(c);  // 00129696 ret
}

// ScrField_Default_846E35F4 (001296A0): adds key 0x846E35F4 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_846E35F4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001296A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001296A4 push esi
    Push(c, c.eax);  // 001296A5 push eax
    CallAt(c, 0x0011DB20, 0x001296AB);  // 001296A6 call 0x0011DB20
    c.esi = c.eax;  // 001296AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001296AD add esp, 0x04
    if (c.esi == 0) {  // 001296B2 jnz 0x001296B9
        c.esi = 0x922E94u;  // 001296B4 mov esi, 0x922E94
    }
    Push(c, 0x846E35F4u);  // 001296B9 push 0x846E35F4
    c.ecx = c.esi;  // 001296BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001296C5);  // 001296C0 call 0x0011DB70
    if (c.eax == 0) {  // 001296C7 jnz 0x001296DB
        c.eax = R32(0x922EC0u);  // 001296C9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001296CE push eax
        Push(c, 0x846E35F4u);  // 001296CF push 0x846E35F4
        c.ecx = c.esi;  // 001296D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001296DB);  // 001296D6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001296DB pop esi
    return Ret(c);  // 001296DC ret
}

// ScrField_Default_C0F54BD4 (00129740): adds key 0xC0F54BD4 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_C0F54BD4(X86Context& c) {
    Push(c, c.ecx);  // 00129740 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00129741 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00129745 push esi
    Push(c, c.eax);  // 00129746 push eax
    CallAt(c, 0x0011DB20, 0x0012974C);  // 00129747 call 0x0011DB20
    c.esi = c.eax;  // 0012974C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012974E add esp, 0x04
    if (c.esi == 0) {  // 00129753 jnz 0x0012975A
        c.esi = 0x922E94u;  // 00129755 mov esi, 0x922E94
    }
    Push(c, 0xC0F54BD4u);  // 0012975A push 0xC0F54BD4
    c.ecx = c.esi;  // 0012975F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129766);  // 00129761 call 0x0011DB70
    if (c.eax == 0) {  // 00129768 jnz 0x00129785
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012976A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00129770 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00129774 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00129778 push edx
        Push(c, 0xC0F54BD4u);  // 00129779 push 0xC0F54BD4
        c.ecx = c.esi;  // 0012977E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129785);  // 00129780 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129785 pop esi
    c.ecx = Pop(c);  // 00129786 pop ecx
    return Ret(c);  // 00129787 ret
}

// ScrField_IsSet_C0F54BD4 (00129790): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xC0F54BD4 there holds a defined value
void ScrField_IsSet_C0F54BD4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129790 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129791 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129795 push esi
    CallAt(c, R32(0x922214u), 0x0012979C);  // 00129796 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012979C add esp, 0x04
    if (c.eax != 0) {  // 001297A1 jz 0x001297B0
        Push(c, c.esi);  // 001297A3 push esi
        CallAt(c, 0x0011DB20, 0x001297A9);  // 001297A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001297A9 add esp, 0x04
        if (c.eax != 0) goto loc_001297B9;  // 001297AE jnz 0x001297B9
    }
    c.eax = R32(c.esp + 0x8u);  // 001297B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001297B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001297B7 pop esi
    return Ret(c);  // 001297B8 ret
loc_001297B9:
    Push(c, 0xC0F54BD4u);  // 001297B9 push 0xC0F54BD4
    c.ecx = c.eax;  // 001297BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001297C5);  // 001297C0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001297C7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 001297CD jz 0x001297DE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001297CF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 001297D3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001297D7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001297DA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001297DC pop esi
        return Ret(c);  // 001297DD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 001297DE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 001297E2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001297E6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001297E9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001297EB pop esi
    return Ret(c);  // 001297EC ret
}

// ScrField_Default_9A652FCD (001297F0): adds key 0x9A652FCD to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_9A652FCD(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001297F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001297F4 push esi
    Push(c, c.eax);  // 001297F5 push eax
    CallAt(c, 0x0011DB20, 0x001297FB);  // 001297F6 call 0x0011DB20
    c.esi = c.eax;  // 001297FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001297FD add esp, 0x04
    if (c.esi == 0) {  // 00129802 jnz 0x00129809
        c.esi = 0x922E94u;  // 00129804 mov esi, 0x922E94
    }
    Push(c, 0x9A652FCDu);  // 00129809 push 0x9A652FCD
    c.ecx = c.esi;  // 0012980E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129815);  // 00129810 call 0x0011DB70
    if (c.eax == 0) {  // 00129817 jnz 0x0012982B
        c.eax = R32(0x922EC0u);  // 00129819 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012981E push eax
        Push(c, 0x9A652FCDu);  // 0012981F push 0x9A652FCD
        c.ecx = c.esi;  // 00129824 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012982B);  // 00129826 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012982B pop esi
    return Ret(c);  // 0012982C ret
}

// ScrField_Default_DE065107 (00129890): adds key 0xDE065107 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_DE065107(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129890 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00129894 push esi
    Push(c, c.eax);  // 00129895 push eax
    CallAt(c, 0x0011DB20, 0x0012989B);  // 00129896 call 0x0011DB20
    c.esi = c.eax;  // 0012989B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012989D add esp, 0x04
    if (c.esi == 0) {  // 001298A2 jnz 0x001298A9
        c.esi = 0x922E94u;  // 001298A4 mov esi, 0x922E94
    }
    Push(c, 0xDE065107u);  // 001298A9 push 0xDE065107
    c.ecx = c.esi;  // 001298AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001298B5);  // 001298B0 call 0x0011DB70
    if (c.eax == 0) {  // 001298B7 jnz 0x001298CB
        c.eax = R32(0x922EC0u);  // 001298B9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001298BE push eax
        Push(c, 0xDE065107u);  // 001298BF push 0xDE065107
        c.ecx = c.esi;  // 001298C4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001298CB);  // 001298C6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001298CB pop esi
    return Ret(c);  // 001298CC ret
}

// ScrField_IsSet_DE065107 (001298D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xDE065107 there holds a defined value
void ScrField_IsSet_DE065107(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001298D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001298D1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001298D5 push esi
    CallAt(c, R32(0x922214u), 0x001298DC);  // 001298D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001298DC add esp, 0x04
    if (c.eax != 0) {  // 001298E1 jz 0x001298F0
        Push(c, c.esi);  // 001298E3 push esi
        CallAt(c, 0x0011DB20, 0x001298E9);  // 001298E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001298E9 add esp, 0x04
        if (c.eax != 0) goto loc_001298F9;  // 001298EE jnz 0x001298F9
    }
    c.eax = R32(c.esp + 0x8u);  // 001298F0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001298F4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001298F7 pop esi
    return Ret(c);  // 001298F8 ret
loc_001298F9:
    Push(c, 0xDE065107u);  // 001298F9 push 0xDE065107
    c.ecx = c.eax;  // 001298FE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129905);  // 00129900 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00129907 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012990D jz 0x0012991E
        c.eax = R32(c.eax);  // 0012990F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129913 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129917 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012991A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012991C pop esi
        return Ret(c);  // 0012991D ret
    }
    c.eax = c.ecx;  // 0012991E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129922 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129926 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129929 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012992B pop esi
    return Ret(c);  // 0012992C ret
}

// ScrField_Default_96F9883F (00129930): adds key 0x96F9883F to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_96F9883F(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129930 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00129934 push esi
    Push(c, c.eax);  // 00129935 push eax
    CallAt(c, 0x0011DB20, 0x0012993B);  // 00129936 call 0x0011DB20
    c.esi = c.eax;  // 0012993B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012993D add esp, 0x04
    if (c.esi == 0) {  // 00129942 jnz 0x00129949
        c.esi = 0x922E94u;  // 00129944 mov esi, 0x922E94
    }
    Push(c, 0x96F9883Fu);  // 00129949 push 0x96F9883F
    c.ecx = c.esi;  // 0012994E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129955);  // 00129950 call 0x0011DB70
    if (c.eax == 0) {  // 00129957 jnz 0x0012996B
        c.eax = R32(0x922EC0u);  // 00129959 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012995E push eax
        Push(c, 0x96F9883Fu);  // 0012995F push 0x96F9883F
        c.ecx = c.esi;  // 00129964 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012996B);  // 00129966 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012996B pop esi
    return Ret(c);  // 0012996C ret
}

// ScrField_IsSet_96F9883F (00129970): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x96F9883F there holds a defined value
void ScrField_IsSet_96F9883F(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129970 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129971 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129975 push esi
    CallAt(c, R32(0x922214u), 0x0012997C);  // 00129976 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012997C add esp, 0x04
    if (c.eax != 0) {  // 00129981 jz 0x00129990
        Push(c, c.esi);  // 00129983 push esi
        CallAt(c, 0x0011DB20, 0x00129989);  // 00129984 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129989 add esp, 0x04
        if (c.eax != 0) goto loc_00129999;  // 0012998E jnz 0x00129999
    }
    c.eax = R32(c.esp + 0x8u);  // 00129990 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129994 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129997 pop esi
    return Ret(c);  // 00129998 ret
loc_00129999:
    Push(c, 0x96F9883Fu);  // 00129999 push 0x96F9883F
    c.ecx = c.eax;  // 0012999E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001299A5);  // 001299A0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001299A7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001299AD jz 0x001299BE
        c.eax = R32(c.eax);  // 001299AF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001299B3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001299B7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001299BA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001299BC pop esi
        return Ret(c);  // 001299BD ret
    }
    c.eax = c.ecx;  // 001299BE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001299C2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001299C6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001299C9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001299CB pop esi
    return Ret(c);  // 001299CC ret
}

// ScrField_Default_AA7E54B7 (001299D0): adds key 0xAA7E54B7 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_AA7E54B7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001299D0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001299D4 push esi
    Push(c, c.eax);  // 001299D5 push eax
    CallAt(c, 0x0011DB20, 0x001299DB);  // 001299D6 call 0x0011DB20
    c.esi = c.eax;  // 001299DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001299DD add esp, 0x04
    if (c.esi == 0) {  // 001299E2 jnz 0x001299E9
        c.esi = 0x922E94u;  // 001299E4 mov esi, 0x922E94
    }
    Push(c, 0xAA7E54B7u);  // 001299E9 push 0xAA7E54B7
    c.ecx = c.esi;  // 001299EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001299F5);  // 001299F0 call 0x0011DB70
    if (c.eax == 0) {  // 001299F7 jnz 0x00129A0B
        c.eax = R32(0x922EC0u);  // 001299F9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001299FE push eax
        Push(c, 0xAA7E54B7u);  // 001299FF push 0xAA7E54B7
        c.ecx = c.esi;  // 00129A04 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129A0B);  // 00129A06 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129A0B pop esi
    return Ret(c);  // 00129A0C ret
}

// ScrField_IsSet_AA7E54B7 (00129A10): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xAA7E54B7 there holds a defined value
void ScrField_IsSet_AA7E54B7(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129A10 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129A11 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129A15 push esi
    CallAt(c, R32(0x922214u), 0x00129A1C);  // 00129A16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129A1C add esp, 0x04
    if (c.eax != 0) {  // 00129A21 jz 0x00129A30
        Push(c, c.esi);  // 00129A23 push esi
        CallAt(c, 0x0011DB20, 0x00129A29);  // 00129A24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129A29 add esp, 0x04
        if (c.eax != 0) goto loc_00129A39;  // 00129A2E jnz 0x00129A39
    }
    c.eax = R32(c.esp + 0x8u);  // 00129A30 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129A34 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129A37 pop esi
    return Ret(c);  // 00129A38 ret
loc_00129A39:
    Push(c, 0xAA7E54B7u);  // 00129A39 push 0xAA7E54B7
    c.ecx = c.eax;  // 00129A3E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129A45);  // 00129A40 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00129A47 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00129A4D jz 0x00129A5E
        c.eax = R32(c.eax);  // 00129A4F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129A53 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129A57 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129A5A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129A5C pop esi
        return Ret(c);  // 00129A5D ret
    }
    c.eax = c.ecx;  // 00129A5E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129A62 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129A66 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129A69 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129A6B pop esi
    return Ret(c);  // 00129A6C ret
}

// ScrField_Default_DEDBF624 (00129A70): adds key 0xDEDBF624 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_DEDBF624(X86Context& c) {
    Push(c, c.ecx);  // 00129A70 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00129A71 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00129A75 push esi
    Push(c, c.eax);  // 00129A76 push eax
    CallAt(c, 0x0011DB20, 0x00129A7C);  // 00129A77 call 0x0011DB20
    c.esi = c.eax;  // 00129A7C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129A7E add esp, 0x04
    if (c.esi == 0) {  // 00129A83 jnz 0x00129A8A
        c.esi = 0x922E94u;  // 00129A85 mov esi, 0x922E94
    }
    Push(c, 0xDEDBF624u);  // 00129A8A push 0xDEDBF624
    c.ecx = c.esi;  // 00129A8F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129A96);  // 00129A91 call 0x0011DB70
    if (c.eax == 0) {  // 00129A98 jnz 0x00129AB5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00129A9A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00129AA0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00129AA4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00129AA8 push edx
        Push(c, 0xDEDBF624u);  // 00129AA9 push 0xDEDBF624
        c.ecx = c.esi;  // 00129AAE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129AB5);  // 00129AB0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129AB5 pop esi
    c.ecx = Pop(c);  // 00129AB6 pop ecx
    return Ret(c);  // 00129AB7 ret
}

// ScrField_IsSet_DEDBF624 (00129AC0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xDEDBF624 there holds a defined value
void ScrField_IsSet_DEDBF624(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129AC0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129AC1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129AC5 push esi
    CallAt(c, R32(0x922214u), 0x00129ACC);  // 00129AC6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129ACC add esp, 0x04
    if (c.eax != 0) {  // 00129AD1 jz 0x00129AE0
        Push(c, c.esi);  // 00129AD3 push esi
        CallAt(c, 0x0011DB20, 0x00129AD9);  // 00129AD4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129AD9 add esp, 0x04
        if (c.eax != 0) goto loc_00129AE9;  // 00129ADE jnz 0x00129AE9
    }
    c.eax = R32(c.esp + 0x8u);  // 00129AE0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129AE4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129AE7 pop esi
    return Ret(c);  // 00129AE8 ret
loc_00129AE9:
    Push(c, 0xDEDBF624u);  // 00129AE9 push 0xDEDBF624
    c.ecx = c.eax;  // 00129AEE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129AF5);  // 00129AF0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00129AF7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 00129AFD jz 0x00129B0E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00129AFF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 00129B03 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129B07 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129B0A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129B0C pop esi
        return Ret(c);  // 00129B0D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 00129B0E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 00129B12 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129B16 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129B19 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129B1B pop esi
    return Ret(c);  // 00129B1C ret
}

// ScrField_Default_B5B3A1F8 (00129B20): adds key 0xB5B3A1F8 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_B5B3A1F8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129B20 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00129B24 push esi
    Push(c, c.eax);  // 00129B25 push eax
    CallAt(c, 0x0011DB20, 0x00129B2B);  // 00129B26 call 0x0011DB20
    c.esi = c.eax;  // 00129B2B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129B2D add esp, 0x04
    if (c.esi == 0) {  // 00129B32 jnz 0x00129B39
        c.esi = 0x922E94u;  // 00129B34 mov esi, 0x922E94
    }
    Push(c, 0xB5B3A1F8u);  // 00129B39 push 0xB5B3A1F8
    c.ecx = c.esi;  // 00129B3E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129B45);  // 00129B40 call 0x0011DB70
    if (c.eax == 0) {  // 00129B47 jnz 0x00129B5B
        c.eax = R32(0x922EC0u);  // 00129B49 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00129B4E push eax
        Push(c, 0xB5B3A1F8u);  // 00129B4F push 0xB5B3A1F8
        c.ecx = c.esi;  // 00129B54 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129B5B);  // 00129B56 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129B5B pop esi
    return Ret(c);  // 00129B5C ret
}

// ScrField_IsSet_B5B3A1F8 (00129B60): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB5B3A1F8 there holds a defined value
void ScrField_IsSet_B5B3A1F8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129B60 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129B61 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129B65 push esi
    CallAt(c, R32(0x922214u), 0x00129B6C);  // 00129B66 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129B6C add esp, 0x04
    if (c.eax != 0) {  // 00129B71 jz 0x00129B80
        Push(c, c.esi);  // 00129B73 push esi
        CallAt(c, 0x0011DB20, 0x00129B79);  // 00129B74 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129B79 add esp, 0x04
        if (c.eax != 0) goto loc_00129B89;  // 00129B7E jnz 0x00129B89
    }
    c.eax = R32(c.esp + 0x8u);  // 00129B80 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129B84 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129B87 pop esi
    return Ret(c);  // 00129B88 ret
loc_00129B89:
    Push(c, 0xB5B3A1F8u);  // 00129B89 push 0xB5B3A1F8
    c.ecx = c.eax;  // 00129B8E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129B95);  // 00129B90 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00129B97 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00129B9D jz 0x00129BAE
        c.eax = R32(c.eax);  // 00129B9F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129BA3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129BA7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129BAA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129BAC pop esi
        return Ret(c);  // 00129BAD ret
    }
    c.eax = c.ecx;  // 00129BAE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129BB2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129BB6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129BB9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129BBB pop esi
    return Ret(c);  // 00129BBC ret
}

// ScrField_Default_2297B461 (00129CA0): adds key 0x2297B461 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined float when missing
void ScrField_Default_2297B461(X86Context& c) {
    Push(c, c.ecx);  // 00129CA0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00129CA1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00129CA5 push esi
    Push(c, c.eax);  // 00129CA6 push eax
    CallAt(c, 0x0011DB20, 0x00129CAC);  // 00129CA7 call 0x0011DB20
    c.esi = c.eax;  // 00129CAC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129CAE add esp, 0x04
    if (c.esi == 0) {  // 00129CB3 jnz 0x00129CBA
        c.esi = 0x922E94u;  // 00129CB5 mov esi, 0x922E94
    }
    Push(c, 0x2297B461u);  // 00129CBA push 0x2297B461
    c.ecx = c.esi;  // 00129CBF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129CC6);  // 00129CC1 call 0x0011DB70
    if (c.eax == 0) {  // 00129CC8 jnz 0x00129CE9
        LoadSS(c, 0, R32(0x922EACu));  // 00129CCA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00129CD2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00129CD8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00129CDC push ecx
        Push(c, 0x2297B461u);  // 00129CDD push 0x2297B461
        c.ecx = c.esi;  // 00129CE2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129CE9);  // 00129CE4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129CE9 pop esi
    c.ecx = Pop(c);  // 00129CEA pop ecx
    return Ret(c);  // 00129CEB ret
}

// ScrField_Default_C0F54BD1 (00129D80): adds key 0xC0F54BD1 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_C0F54BD1(X86Context& c) {
    Push(c, c.ecx);  // 00129D80 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00129D81 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00129D85 push esi
    Push(c, c.eax);  // 00129D86 push eax
    CallAt(c, 0x0011DB20, 0x00129D8C);  // 00129D87 call 0x0011DB20
    c.esi = c.eax;  // 00129D8C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129D8E add esp, 0x04
    if (c.esi == 0) {  // 00129D93 jnz 0x00129D9A
        c.esi = 0x922E94u;  // 00129D95 mov esi, 0x922E94
    }
    Push(c, 0xC0F54BD1u);  // 00129D9A push 0xC0F54BD1
    c.ecx = c.esi;  // 00129D9F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129DA6);  // 00129DA1 call 0x0011DB70
    if (c.eax == 0) {  // 00129DA8 jnz 0x00129DC5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00129DAA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00129DB0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 00129DB4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 00129DB8 push edx
        Push(c, 0xC0F54BD1u);  // 00129DB9 push 0xC0F54BD1
        c.ecx = c.esi;  // 00129DBE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129DC5);  // 00129DC0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129DC5 pop esi
    c.ecx = Pop(c);  // 00129DC6 pop ecx
    return Ret(c);  // 00129DC7 ret
}

// ScrField_IsSet_C0F54BD1 (00129DD0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xC0F54BD1 there holds a defined value
void ScrField_IsSet_C0F54BD1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129DD0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129DD1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129DD5 push esi
    CallAt(c, R32(0x922214u), 0x00129DDC);  // 00129DD6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129DDC add esp, 0x04
    if (c.eax != 0) {  // 00129DE1 jz 0x00129DF0
        Push(c, c.esi);  // 00129DE3 push esi
        CallAt(c, 0x0011DB20, 0x00129DE9);  // 00129DE4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129DE9 add esp, 0x04
        if (c.eax != 0) goto loc_00129DF9;  // 00129DEE jnz 0x00129DF9
    }
    c.eax = R32(c.esp + 0x8u);  // 00129DF0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129DF4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129DF7 pop esi
    return Ret(c);  // 00129DF8 ret
loc_00129DF9:
    Push(c, 0xC0F54BD1u);  // 00129DF9 push 0xC0F54BD1
    c.ecx = c.eax;  // 00129DFE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129E05);  // 00129E00 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00129E07 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 00129E0D jz 0x00129E1E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00129E0F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 00129E13 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129E17 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129E1A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129E1C pop esi
        return Ret(c);  // 00129E1D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 00129E1E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 00129E22 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129E26 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129E29 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129E2B pop esi
    return Ret(c);  // 00129E2C ret
}

// ScrField_Default_56AED3DA (00129E30): adds key 0x56AED3DA to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_56AED3DA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129E30 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00129E34 push esi
    Push(c, c.eax);  // 00129E35 push eax
    CallAt(c, 0x0011DB20, 0x00129E3B);  // 00129E36 call 0x0011DB20
    c.esi = c.eax;  // 00129E3B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129E3D add esp, 0x04
    if (c.esi == 0) {  // 00129E42 jnz 0x00129E49
        c.esi = 0x922E94u;  // 00129E44 mov esi, 0x922E94
    }
    Push(c, 0x56AED3DAu);  // 00129E49 push 0x56AED3DA
    c.ecx = c.esi;  // 00129E4E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129E55);  // 00129E50 call 0x0011DB70
    if (c.eax == 0) {  // 00129E57 jnz 0x00129E6B
        c.eax = R32(0x922EC0u);  // 00129E59 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00129E5E push eax
        Push(c, 0x56AED3DAu);  // 00129E5F push 0x56AED3DA
        c.ecx = c.esi;  // 00129E64 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129E6B);  // 00129E66 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129E6B pop esi
    return Ret(c);  // 00129E6C ret
}

// ScrField_IsSet_56AED3DA (00129E70): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x56AED3DA there holds a defined value
void ScrField_IsSet_56AED3DA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129E70 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129E71 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129E75 push esi
    CallAt(c, R32(0x922214u), 0x00129E7C);  // 00129E76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129E7C add esp, 0x04
    if (c.eax != 0) {  // 00129E81 jz 0x00129E90
        Push(c, c.esi);  // 00129E83 push esi
        CallAt(c, 0x0011DB20, 0x00129E89);  // 00129E84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129E89 add esp, 0x04
        if (c.eax != 0) goto loc_00129E99;  // 00129E8E jnz 0x00129E99
    }
    c.eax = R32(c.esp + 0x8u);  // 00129E90 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129E94 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129E97 pop esi
    return Ret(c);  // 00129E98 ret
loc_00129E99:
    Push(c, 0x56AED3DAu);  // 00129E99 push 0x56AED3DA
    c.ecx = c.eax;  // 00129E9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129EA5);  // 00129EA0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00129EA7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00129EAD jz 0x00129EBE
        c.eax = R32(c.eax);  // 00129EAF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129EB3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129EB7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129EBA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129EBC pop esi
        return Ret(c);  // 00129EBD ret
    }
    c.eax = c.ecx;  // 00129EBE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129EC2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129EC6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129EC9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129ECB pop esi
    return Ret(c);  // 00129ECC ret
}

// ScrField_Default_4AF51227 (00129FB0): adds key 0x4AF51227 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_4AF51227(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00129FB0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00129FB4 push esi
    Push(c, c.eax);  // 00129FB5 push eax
    CallAt(c, 0x0011DB20, 0x00129FBB);  // 00129FB6 call 0x0011DB20
    c.esi = c.eax;  // 00129FBB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129FBD add esp, 0x04
    if (c.esi == 0) {  // 00129FC2 jnz 0x00129FC9
        c.esi = 0x922E94u;  // 00129FC4 mov esi, 0x922E94
    }
    Push(c, 0x4AF51227u);  // 00129FC9 push 0x4AF51227
    c.ecx = c.esi;  // 00129FCE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129FD5);  // 00129FD0 call 0x0011DB70
    if (c.eax == 0) {  // 00129FD7 jnz 0x00129FEB
        c.eax = R32(0x922EC0u);  // 00129FD9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00129FDE push eax
        Push(c, 0x4AF51227u);  // 00129FDF push 0x4AF51227
        c.ecx = c.esi;  // 00129FE4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129FEB);  // 00129FE6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129FEB pop esi
    return Ret(c);  // 00129FEC ret
}

// ScrField_IsSet_4AF51227 (00129FF0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x4AF51227 there holds a defined value
void ScrField_IsSet_4AF51227(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129FF0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129FF1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129FF5 push esi
    CallAt(c, R32(0x922214u), 0x00129FFC);  // 00129FF6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129FFC add esp, 0x04
    if (c.eax != 0) {  // 0012A001 jz 0x0012A010
        Push(c, c.esi);  // 0012A003 push esi
        CallAt(c, 0x0011DB20, 0x0012A009);  // 0012A004 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A009 add esp, 0x04
        if (c.eax != 0) goto loc_0012A019;  // 0012A00E jnz 0x0012A019
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A010 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A014 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A017 pop esi
    return Ret(c);  // 0012A018 ret
loc_0012A019:
    Push(c, 0x4AF51227u);  // 0012A019 push 0x4AF51227
    c.ecx = c.eax;  // 0012A01E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A025);  // 0012A020 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012A027 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012A02D jz 0x0012A03E
        c.eax = R32(c.eax);  // 0012A02F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012A033 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A037 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A03A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012A03C pop esi
        return Ret(c);  // 0012A03D ret
    }
    c.eax = c.ecx;  // 0012A03E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012A042 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A046 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A049 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A04B pop esi
    return Ret(c);  // 0012A04C ret
}

// ScrField_Default_4C9E9556 (0012A050): adds key 0x4C9E9556 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_4C9E9556(X86Context& c) {
    Push(c, c.ecx);  // 0012A050 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012A051 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012A055 push esi
    Push(c, c.eax);  // 0012A056 push eax
    CallAt(c, 0x0011DB20, 0x0012A05C);  // 0012A057 call 0x0011DB20
    c.esi = c.eax;  // 0012A05C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A05E add esp, 0x04
    if (c.esi == 0) {  // 0012A063 jnz 0x0012A06A
        c.esi = 0x922E94u;  // 0012A065 mov esi, 0x922E94
    }
    Push(c, 0x4C9E9556u);  // 0012A06A push 0x4C9E9556
    c.ecx = c.esi;  // 0012A06F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A076);  // 0012A071 call 0x0011DB70
    if (c.eax == 0) {  // 0012A078 jnz 0x0012A08F
        c.ecx = c.esp + 0x4u;  // 0012A07A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012A07E push ecx
        Push(c, 0x4C9E9556u);  // 0012A07F push 0x4C9E9556
        c.ecx = c.esi;  // 0012A084 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012A086 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012A08F);  // 0012A08A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012A08F pop esi
    c.ecx = Pop(c);  // 0012A090 pop ecx
    return Ret(c);  // 0012A091 ret
}

// ScrField_IsSet_4C9E9556 (0012A0A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x4C9E9556 there holds a defined value
void ScrField_IsSet_4C9E9556(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012A0A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A0A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A0A5 push esi
    CallAt(c, R32(0x922214u), 0x0012A0AC);  // 0012A0A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A0AC add esp, 0x04
    if (c.eax != 0) {  // 0012A0B1 jz 0x0012A0C0
        Push(c, c.esi);  // 0012A0B3 push esi
        CallAt(c, 0x0011DB20, 0x0012A0B9);  // 0012A0B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A0B9 add esp, 0x04
        if (c.eax != 0) goto loc_0012A0C9;  // 0012A0BE jnz 0x0012A0C9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A0C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A0C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A0C7 pop esi
    return Ret(c);  // 0012A0C8 ret
loc_0012A0C9:
    Push(c, 0x4C9E9556u);  // 0012A0C9 push 0x4C9E9556
    c.ecx = c.eax;  // 0012A0CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A0D5);  // 0012A0D0 call 0x0011DB70
    if (c.eax != 0) {  // 0012A0D7 jz 0x0012A0DD
        c.eax = R32(c.eax);  // 0012A0D9 mov eax, [eax]
        goto loc_0012A0DF;  // 0012A0DB jmp 0x0012A0DF
    }
    c.eax = 0u;  // 0012A0DD xor eax, eax
loc_0012A0DF:
    Push(c, c.eax);  // 0012A0DF push eax
    CallAt(c, R32(0x922214u), 0x0012A0E6);  // 0012A0E0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A0E6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012A0EB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A0EF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A0F2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A0F4 pop esi
    return Ret(c);  // 0012A0F5 ret
}

// ScrField_Default_78063481 (0012A100): adds key 0x78063481 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_78063481(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A100 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012A104 push esi
    Push(c, c.eax);  // 0012A105 push eax
    CallAt(c, 0x0011DB20, 0x0012A10B);  // 0012A106 call 0x0011DB20
    c.esi = c.eax;  // 0012A10B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A10D add esp, 0x04
    if (c.esi == 0) {  // 0012A112 jnz 0x0012A119
        c.esi = 0x922E94u;  // 0012A114 mov esi, 0x922E94
    }
    Push(c, 0x78063481u);  // 0012A119 push 0x78063481
    c.ecx = c.esi;  // 0012A11E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A125);  // 0012A120 call 0x0011DB70
    if (c.eax == 0) {  // 0012A127 jnz 0x0012A13B
        c.eax = R32(0x922EC0u);  // 0012A129 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012A12E push eax
        Push(c, 0x78063481u);  // 0012A12F push 0x78063481
        c.ecx = c.esi;  // 0012A134 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012A13B);  // 0012A136 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012A13B pop esi
    return Ret(c);  // 0012A13C ret
}

// ScrField_IsSet_78063481 (0012A140): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x78063481 there holds a defined value
void ScrField_IsSet_78063481(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012A140 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A141 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A145 push esi
    CallAt(c, R32(0x922214u), 0x0012A14C);  // 0012A146 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A14C add esp, 0x04
    if (c.eax != 0) {  // 0012A151 jz 0x0012A160
        Push(c, c.esi);  // 0012A153 push esi
        CallAt(c, 0x0011DB20, 0x0012A159);  // 0012A154 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A159 add esp, 0x04
        if (c.eax != 0) goto loc_0012A169;  // 0012A15E jnz 0x0012A169
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A160 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A164 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A167 pop esi
    return Ret(c);  // 0012A168 ret
loc_0012A169:
    Push(c, 0x78063481u);  // 0012A169 push 0x78063481
    c.ecx = c.eax;  // 0012A16E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A175);  // 0012A170 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012A177 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012A17D jz 0x0012A18E
        c.eax = R32(c.eax);  // 0012A17F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012A183 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A187 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A18A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012A18C pop esi
        return Ret(c);  // 0012A18D ret
    }
    c.eax = c.ecx;  // 0012A18E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012A192 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A196 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A199 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A19B pop esi
    return Ret(c);  // 0012A19C ret
}

// ScrField_Default_846E4EEA (0012A1A0): adds key 0x846E4EEA to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined vector when missing
void ScrField_Default_846E4EEA(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A1A0 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0012A1A4 sub esp, 0x0C
    Push(c, c.esi);  // 0012A1A7 push esi
    Push(c, c.eax);  // 0012A1A8 push eax
    CallAt(c, 0x0011DB20, 0x0012A1AE);  // 0012A1A9 call 0x0011DB20
    c.esi = c.eax;  // 0012A1AE mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A1B0 add esp, 0x04
    if (c.esi == 0) {  // 0012A1B5 jnz 0x0012A1BC
        c.esi = 0x922E94u;  // 0012A1B7 mov esi, 0x922E94
    }
    Push(c, 0x846E4EEAu);  // 0012A1BC push 0x846E4EEA
    c.ecx = c.esi;  // 0012A1C1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A1C8);  // 0012A1C3 call 0x0011DB70
    if (c.eax == 0) {  // 0012A1CA jnz 0x0012A1F7
        LoadSS(c, 0, R32(0x922EB8u));  // 0012A1CC movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0012A1D4 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012A1D8 push ecx
        Push(c, 0x846E4EEAu);  // 0012A1D9 push 0x846E4EEA
        c.ecx = c.esi;  // 0012A1DE mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0012A1E0 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0012A1E6 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0012A1EC movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0012A1F7);  // 0012A1F2 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0012A1F7 mov eax, [eax]
    c.esi = Pop(c);  // 0012A1F9 pop esi
    c.esp = c.esp + 0xCu;  // 0012A1FA add esp, 0x0C
    return Ret(c);  // 0012A1FD ret
}

// ScrField_IsSet_846E4EEA (0012A200): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x846E4EEA there holds a defined value
void ScrField_IsSet_846E4EEA(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0012A200 sub esp, 0x0C
    Push(c, c.esi);  // 0012A203 push esi
    c.esi = R32(c.esp + 0x18u);  // 0012A204 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0012A208 push esi
    CallAt(c, R32(0x922214u), 0x0012A20F);  // 0012A209 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A20F add esp, 0x04
    if (c.eax != 0) {  // 0012A214 jz 0x0012A223
        Push(c, c.esi);  // 0012A216 push esi
        CallAt(c, 0x0011DB20, 0x0012A21C);  // 0012A217 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A21C add esp, 0x04
        if (c.eax != 0) goto loc_0012A22F;  // 0012A221 jnz 0x0012A22F
    }
    c.eax = R32(c.esp + 0x14u);  // 0012A223 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 0012A227 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A22A pop esi
    c.esp = c.esp + 0xCu;  // 0012A22B add esp, 0x0C
    return Ret(c);  // 0012A22E ret
loc_0012A22F:
    Push(c, 0x846E4EEAu);  // 0012A22F push 0x846E4EEA
    c.ecx = c.eax;  // 0012A234 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A23B);  // 0012A236 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EB8u));  // 0012A23D movss xmm0, dword ptr [0x00922EB8]
    if (ua != 0) {  // 0012A245 jz 0x0012A271
        c.eax = R32(c.eax);  // 0012A247 mov eax, [eax]
        c.ecx = R32(c.eax);  // 0012A249 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0012A24B mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0012A24E mov eax, [eax+0x08]
        W32(c.esp + 0x4u, c.ecx);  // 0012A251 mov [esp+0x04], ecx
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012A255 movss xmm1, dword ptr [esp+0x04]
        W32(c.esp + 0x8u, c.edx);  // 0012A25B mov [esp+0x08], edx
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 0012A25F movss xmm2, dword ptr [esp+0x08]
        W32(c.esp + 0xCu, c.eax);  // 0012A265 mov [esp+0x0C], eax
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 0012A269 movss xmm3, dword ptr [esp+0x0C]
        goto loc_0012A27A;  // 0012A26F jmp 0x0012A27A
    }
    c.xmm[1] = c.xmm[0];  // 0012A271 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0012A274 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0012A277 movaps xmm3, xmm0
loc_0012A27A:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012A27D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A2A7;  // 0012A281 jp 0x0012A2A7
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0012A286 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A2A7;  // 0012A28A jp 0x0012A2A7
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 0012A28F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A2A7;  // 0012A293 jp 0x0012A2A7
    c.eax = 0u;  // 0012A295 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A299 mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A29D setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A2A0 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A2A2 pop esi
    c.esp = c.esp + 0xCu;  // 0012A2A3 add esp, 0x0C
    return Ret(c);  // 0012A2A6 ret
loc_0012A2A7:
    c.eax = 0x1u;  // 0012A2A7 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A2AE mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A2B2 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A2B5 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A2B7 pop esi
    c.esp = c.esp + 0xCu;  // 0012A2B8 add esp, 0x0C
    return Ret(c);  // 0012A2BB ret
}

// ScrField_Default_CC045C84 (0012A2C0): adds key 0xCC045C84 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined vector when missing
void ScrField_Default_CC045C84(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A2C0 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0012A2C4 sub esp, 0x0C
    Push(c, c.esi);  // 0012A2C7 push esi
    Push(c, c.eax);  // 0012A2C8 push eax
    CallAt(c, 0x0011DB20, 0x0012A2CE);  // 0012A2C9 call 0x0011DB20
    c.esi = c.eax;  // 0012A2CE mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A2D0 add esp, 0x04
    if (c.esi == 0) {  // 0012A2D5 jnz 0x0012A2DC
        c.esi = 0x922E94u;  // 0012A2D7 mov esi, 0x922E94
    }
    Push(c, 0xCC045C84u);  // 0012A2DC push 0xCC045C84
    c.ecx = c.esi;  // 0012A2E1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A2E8);  // 0012A2E3 call 0x0011DB70
    if (c.eax == 0) {  // 0012A2EA jnz 0x0012A317
        LoadSS(c, 0, R32(0x922EB8u));  // 0012A2EC movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0012A2F4 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012A2F8 push ecx
        Push(c, 0xCC045C84u);  // 0012A2F9 push 0xCC045C84
        c.ecx = c.esi;  // 0012A2FE mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0012A300 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0012A306 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0012A30C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0012A317);  // 0012A312 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0012A317 mov eax, [eax]
    c.esi = Pop(c);  // 0012A319 pop esi
    c.esp = c.esp + 0xCu;  // 0012A31A add esp, 0x0C
    return Ret(c);  // 0012A31D ret
}

// ScrField_IsSet_CC045C84 (0012A320): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xCC045C84 there holds a defined value
void ScrField_IsSet_CC045C84(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0012A320 sub esp, 0x0C
    Push(c, c.esi);  // 0012A323 push esi
    c.esi = R32(c.esp + 0x18u);  // 0012A324 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0012A328 push esi
    CallAt(c, R32(0x922214u), 0x0012A32F);  // 0012A329 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A32F add esp, 0x04
    if (c.eax != 0) {  // 0012A334 jz 0x0012A343
        Push(c, c.esi);  // 0012A336 push esi
        CallAt(c, 0x0011DB20, 0x0012A33C);  // 0012A337 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A33C add esp, 0x04
        if (c.eax != 0) goto loc_0012A34F;  // 0012A341 jnz 0x0012A34F
    }
    c.eax = R32(c.esp + 0x14u);  // 0012A343 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 0012A347 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A34A pop esi
    c.esp = c.esp + 0xCu;  // 0012A34B add esp, 0x0C
    return Ret(c);  // 0012A34E ret
loc_0012A34F:
    Push(c, 0xCC045C84u);  // 0012A34F push 0xCC045C84
    c.ecx = c.eax;  // 0012A354 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A35B);  // 0012A356 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EB8u));  // 0012A35D movss xmm0, dword ptr [0x00922EB8]
    if (ua != 0) {  // 0012A365 jz 0x0012A391
        c.eax = R32(c.eax);  // 0012A367 mov eax, [eax]
        c.ecx = R32(c.eax);  // 0012A369 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0012A36B mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0012A36E mov eax, [eax+0x08]
        W32(c.esp + 0x4u, c.ecx);  // 0012A371 mov [esp+0x04], ecx
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012A375 movss xmm1, dword ptr [esp+0x04]
        W32(c.esp + 0x8u, c.edx);  // 0012A37B mov [esp+0x08], edx
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 0012A37F movss xmm2, dword ptr [esp+0x08]
        W32(c.esp + 0xCu, c.eax);  // 0012A385 mov [esp+0x0C], eax
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 0012A389 movss xmm3, dword ptr [esp+0x0C]
        goto loc_0012A39A;  // 0012A38F jmp 0x0012A39A
    }
    c.xmm[1] = c.xmm[0];  // 0012A391 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0012A394 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0012A397 movaps xmm3, xmm0
loc_0012A39A:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012A39D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A3C7;  // 0012A3A1 jp 0x0012A3C7
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0012A3A6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A3C7;  // 0012A3AA jp 0x0012A3C7
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 0012A3AF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A3C7;  // 0012A3B3 jp 0x0012A3C7
    c.eax = 0u;  // 0012A3B5 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A3B9 mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A3BD setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A3C0 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A3C2 pop esi
    c.esp = c.esp + 0xCu;  // 0012A3C3 add esp, 0x0C
    return Ret(c);  // 0012A3C6 ret
loc_0012A3C7:
    c.eax = 0x1u;  // 0012A3C7 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A3CE mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A3D2 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A3D5 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A3D7 pop esi
    c.esp = c.esp + 0xCu;  // 0012A3D8 add esp, 0x0C
    return Ret(c);  // 0012A3DB ret
}

// ScrField_Default_B9766E80 (0012A3E0): adds key 0xB9766E80 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined vector when missing
void ScrField_Default_B9766E80(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A3E0 mov eax, [esp+0x04]
    c.esp = c.esp - 0xCu;  // 0012A3E4 sub esp, 0x0C
    Push(c, c.esi);  // 0012A3E7 push esi
    Push(c, c.eax);  // 0012A3E8 push eax
    CallAt(c, 0x0011DB20, 0x0012A3EE);  // 0012A3E9 call 0x0011DB20
    c.esi = c.eax;  // 0012A3EE mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A3F0 add esp, 0x04
    if (c.esi == 0) {  // 0012A3F5 jnz 0x0012A3FC
        c.esi = 0x922E94u;  // 0012A3F7 mov esi, 0x922E94
    }
    Push(c, 0xB9766E80u);  // 0012A3FC push 0xB9766E80
    c.ecx = c.esi;  // 0012A401 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A408);  // 0012A403 call 0x0011DB70
    if (c.eax == 0) {  // 0012A40A jnz 0x0012A437
        LoadSS(c, 0, R32(0x922EB8u));  // 0012A40C movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x4u;  // 0012A414 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012A418 push ecx
        Push(c, 0xB9766E80u);  // 0012A419 push 0xB9766E80
        c.ecx = c.esi;  // 0012A41E mov ecx, esi
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0012A420 movss [esp+0x0C], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0012A426 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0012A42C movss [esp+0x14], xmm0
        CallAt(c, 0x005B41B0, 0x0012A437);  // 0012A432 call 0x005B41B0
    }
    c.eax = R32(c.eax);  // 0012A437 mov eax, [eax]
    c.esi = Pop(c);  // 0012A439 pop esi
    c.esp = c.esp + 0xCu;  // 0012A43A add esp, 0x0C
    return Ret(c);  // 0012A43D ret
}

// ScrField_IsSet_B9766E80 (0012A440): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB9766E80 there holds a defined value
void ScrField_IsSet_B9766E80(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0012A440 sub esp, 0x0C
    Push(c, c.esi);  // 0012A443 push esi
    c.esi = R32(c.esp + 0x18u);  // 0012A444 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0012A448 push esi
    CallAt(c, R32(0x922214u), 0x0012A44F);  // 0012A449 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A44F add esp, 0x04
    if (c.eax != 0) {  // 0012A454 jz 0x0012A463
        Push(c, c.esi);  // 0012A456 push esi
        CallAt(c, 0x0011DB20, 0x0012A45C);  // 0012A457 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A45C add esp, 0x04
        if (c.eax != 0) goto loc_0012A46F;  // 0012A461 jnz 0x0012A46F
    }
    c.eax = R32(c.esp + 0x14u);  // 0012A463 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 0012A467 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A46A pop esi
    c.esp = c.esp + 0xCu;  // 0012A46B add esp, 0x0C
    return Ret(c);  // 0012A46E ret
loc_0012A46F:
    Push(c, 0xB9766E80u);  // 0012A46F push 0xB9766E80
    c.ecx = c.eax;  // 0012A474 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A47B);  // 0012A476 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EB8u));  // 0012A47D movss xmm0, dword ptr [0x00922EB8]
    if (ua != 0) {  // 0012A485 jz 0x0012A4B1
        c.eax = R32(c.eax);  // 0012A487 mov eax, [eax]
        c.ecx = R32(c.eax);  // 0012A489 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0012A48B mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0012A48E mov eax, [eax+0x08]
        W32(c.esp + 0x4u, c.ecx);  // 0012A491 mov [esp+0x04], ecx
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012A495 movss xmm1, dword ptr [esp+0x04]
        W32(c.esp + 0x8u, c.edx);  // 0012A49B mov [esp+0x08], edx
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 0012A49F movss xmm2, dword ptr [esp+0x08]
        W32(c.esp + 0xCu, c.eax);  // 0012A4A5 mov [esp+0x0C], eax
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 0012A4A9 movss xmm3, dword ptr [esp+0x0C]
        goto loc_0012A4BA;  // 0012A4AF jmp 0x0012A4BA
    }
    c.xmm[1] = c.xmm[0];  // 0012A4B1 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0012A4B4 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0012A4B7 movaps xmm3, xmm0
loc_0012A4BA:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012A4BD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A4E7;  // 0012A4C1 jp 0x0012A4E7
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0012A4C6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A4E7;  // 0012A4CA jp 0x0012A4E7
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 0012A4CF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A4E7;  // 0012A4D3 jp 0x0012A4E7
    c.eax = 0u;  // 0012A4D5 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A4D9 mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A4DD setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A4E0 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A4E2 pop esi
    c.esp = c.esp + 0xCu;  // 0012A4E3 add esp, 0x0C
    return Ret(c);  // 0012A4E6 ret
loc_0012A4E7:
    c.eax = 0x1u;  // 0012A4E7 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A4EE mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A4F2 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A4F5 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A4F7 pop esi
    c.esp = c.esp + 0xCu;  // 0012A4F8 add esp, 0x0C
    return Ret(c);  // 0012A4FB ret
}

// ScrField_IsSet_6FF72745 (0012A560): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x6FF72745 there holds a defined value
void ScrField_IsSet_6FF72745(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0012A560 sub esp, 0x0C
    Push(c, c.esi);  // 0012A563 push esi
    c.esi = R32(c.esp + 0x18u);  // 0012A564 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0012A568 push esi
    CallAt(c, R32(0x922214u), 0x0012A56F);  // 0012A569 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A56F add esp, 0x04
    if (c.eax != 0) {  // 0012A574 jz 0x0012A583
        Push(c, c.esi);  // 0012A576 push esi
        CallAt(c, 0x0011DB20, 0x0012A57C);  // 0012A577 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A57C add esp, 0x04
        if (c.eax != 0) goto loc_0012A58F;  // 0012A581 jnz 0x0012A58F
    }
    c.eax = R32(c.esp + 0x14u);  // 0012A583 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 0012A587 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A58A pop esi
    c.esp = c.esp + 0xCu;  // 0012A58B add esp, 0x0C
    return Ret(c);  // 0012A58E ret
loc_0012A58F:
    Push(c, 0x6FF72745u);  // 0012A58F push 0x6FF72745
    c.ecx = c.eax;  // 0012A594 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A59B);  // 0012A596 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EB8u));  // 0012A59D movss xmm0, dword ptr [0x00922EB8]
    if (ua != 0) {  // 0012A5A5 jz 0x0012A5D1
        c.eax = R32(c.eax);  // 0012A5A7 mov eax, [eax]
        c.ecx = R32(c.eax);  // 0012A5A9 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0012A5AB mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0012A5AE mov eax, [eax+0x08]
        W32(c.esp + 0x4u, c.ecx);  // 0012A5B1 mov [esp+0x04], ecx
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012A5B5 movss xmm1, dword ptr [esp+0x04]
        W32(c.esp + 0x8u, c.edx);  // 0012A5BB mov [esp+0x08], edx
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 0012A5BF movss xmm2, dword ptr [esp+0x08]
        W32(c.esp + 0xCu, c.eax);  // 0012A5C5 mov [esp+0x0C], eax
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 0012A5C9 movss xmm3, dword ptr [esp+0x0C]
        goto loc_0012A5DA;  // 0012A5CF jmp 0x0012A5DA
    }
    c.xmm[1] = c.xmm[0];  // 0012A5D1 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0012A5D4 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0012A5D7 movaps xmm3, xmm0
loc_0012A5DA:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012A5DD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A607;  // 0012A5E1 jp 0x0012A607
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0012A5E6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A607;  // 0012A5EA jp 0x0012A607
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[0].f[0]));  // 0012A5EF lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012A607;  // 0012A5F3 jp 0x0012A607
    c.eax = 0u;  // 0012A5F5 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A5F9 mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A5FD setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A600 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A602 pop esi
    c.esp = c.esp + 0xCu;  // 0012A603 add esp, 0x0C
    return Ret(c);  // 0012A606 ret
loc_0012A607:
    c.eax = 0x1u;  // 0012A607 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012A60E mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A612 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A615 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A617 pop esi
    c.esp = c.esp + 0xCu;  // 0012A618 add esp, 0x0C
    return Ret(c);  // 0012A61B ret
}

// ScrField_Default_6E688ECD (0012A620): adds key 0x6E688ECD to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_6E688ECD(X86Context& c) {
    Push(c, c.ecx);  // 0012A620 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012A621 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012A625 push esi
    Push(c, c.eax);  // 0012A626 push eax
    CallAt(c, 0x0011DB20, 0x0012A62C);  // 0012A627 call 0x0011DB20
    c.esi = c.eax;  // 0012A62C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A62E add esp, 0x04
    if (c.esi == 0) {  // 0012A633 jnz 0x0012A63A
        c.esi = 0x922E94u;  // 0012A635 mov esi, 0x922E94
    }
    Push(c, 0x6E688ECDu);  // 0012A63A push 0x6E688ECD
    c.ecx = c.esi;  // 0012A63F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A646);  // 0012A641 call 0x0011DB70
    if (c.eax == 0) {  // 0012A648 jnz 0x0012A65F
        c.ecx = c.esp + 0x4u;  // 0012A64A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012A64E push ecx
        Push(c, 0x6E688ECDu);  // 0012A64F push 0x6E688ECD
        c.ecx = c.esi;  // 0012A654 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012A656 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012A65F);  // 0012A65A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012A65F pop esi
    c.ecx = Pop(c);  // 0012A660 pop ecx
    return Ret(c);  // 0012A661 ret
}

// ScrField_IsSet_6E688ECD (0012A670): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x6E688ECD there holds a defined value
void ScrField_IsSet_6E688ECD(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012A670 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A671 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A675 push esi
    CallAt(c, R32(0x922214u), 0x0012A67C);  // 0012A676 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A67C add esp, 0x04
    if (c.eax != 0) {  // 0012A681 jz 0x0012A690
        Push(c, c.esi);  // 0012A683 push esi
        CallAt(c, 0x0011DB20, 0x0012A689);  // 0012A684 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A689 add esp, 0x04
        if (c.eax != 0) goto loc_0012A699;  // 0012A68E jnz 0x0012A699
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A690 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A694 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A697 pop esi
    return Ret(c);  // 0012A698 ret
loc_0012A699:
    Push(c, 0x6E688ECDu);  // 0012A699 push 0x6E688ECD
    c.ecx = c.eax;  // 0012A69E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A6A5);  // 0012A6A0 call 0x0011DB70
    if (c.eax != 0) {  // 0012A6A7 jz 0x0012A6AD
        c.eax = R32(c.eax);  // 0012A6A9 mov eax, [eax]
        goto loc_0012A6AF;  // 0012A6AB jmp 0x0012A6AF
    }
    c.eax = 0u;  // 0012A6AD xor eax, eax
loc_0012A6AF:
    Push(c, c.eax);  // 0012A6AF push eax
    CallAt(c, R32(0x922214u), 0x0012A6B6);  // 0012A6B0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A6B6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012A6BB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012A6BF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A6C2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A6C4 pop esi
    return Ret(c);  // 0012A6C5 ret
}
}  // namespace
DECOMP_FUNC(00120330) { decomp::Nop_00120330(ctx); }
DECOMP_FUNC(00120350) { decomp::Unwind_ReleaseStr_00120350(ctx); }
DECOMP_FUNC(00120360) { decomp::Unwind_ReleaseStr_00120360(ctx); }
DECOMP_FUNC(00120370) { decomp::Unwind_ReleaseStr_00120370(ctx); }
DECOMP_FUNC(00129180) { decomp::ScrField_Slot_E6F61FA4(ctx); }
DECOMP_FUNC(001291B0) { decomp::ScrField_IsSet_E6F61FA4(ctx); }
DECOMP_FUNC(001292F0) { decomp::ScrField_IsSet_7F3C9F90(ctx); }
DECOMP_FUNC(001293A0) { decomp::ScrField_IsSet_19738AF8(ctx); }
DECOMP_FUNC(00129400) { decomp::ScrField_Default_59CB9DD1(ctx); }
DECOMP_FUNC(00129440) { decomp::ScrField_IsSet_59CB9DD1(ctx); }
DECOMP_FUNC(001294A0) { decomp::ScrField_Slot_46861906(ctx); }
DECOMP_FUNC(001294D0) { decomp::ScrField_IsSet_46861906(ctx); }
DECOMP_FUNC(00129530) { decomp::ScrField_Default_25BF26C6(ctx); }
DECOMP_FUNC(00129580) { decomp::ScrField_IsSet_25BF26C6(ctx); }
DECOMP_FUNC(00129610) { decomp::ScrField_Slot_55576ED6(ctx); }
DECOMP_FUNC(00129640) { decomp::ScrField_IsSet_55576ED6(ctx); }
DECOMP_FUNC(001296A0) { decomp::ScrField_Default_846E35F4(ctx); }
DECOMP_FUNC(00129740) { decomp::ScrField_Default_C0F54BD4(ctx); }
DECOMP_FUNC(00129790) { decomp::ScrField_IsSet_C0F54BD4(ctx); }
DECOMP_FUNC(001297F0) { decomp::ScrField_Default_9A652FCD(ctx); }
DECOMP_FUNC(00129890) { decomp::ScrField_Default_DE065107(ctx); }
DECOMP_FUNC(001298D0) { decomp::ScrField_IsSet_DE065107(ctx); }
DECOMP_FUNC(00129930) { decomp::ScrField_Default_96F9883F(ctx); }
DECOMP_FUNC(00129970) { decomp::ScrField_IsSet_96F9883F(ctx); }
DECOMP_FUNC(001299D0) { decomp::ScrField_Default_AA7E54B7(ctx); }
DECOMP_FUNC(00129A10) { decomp::ScrField_IsSet_AA7E54B7(ctx); }
DECOMP_FUNC(00129A70) { decomp::ScrField_Default_DEDBF624(ctx); }
DECOMP_FUNC(00129AC0) { decomp::ScrField_IsSet_DEDBF624(ctx); }
DECOMP_FUNC(00129B20) { decomp::ScrField_Default_B5B3A1F8(ctx); }
DECOMP_FUNC(00129B60) { decomp::ScrField_IsSet_B5B3A1F8(ctx); }
DECOMP_FUNC(00129CA0) { decomp::ScrField_Default_2297B461(ctx); }
DECOMP_FUNC(00129D80) { decomp::ScrField_Default_C0F54BD1(ctx); }
DECOMP_FUNC(00129DD0) { decomp::ScrField_IsSet_C0F54BD1(ctx); }
DECOMP_FUNC(00129E30) { decomp::ScrField_Default_56AED3DA(ctx); }
DECOMP_FUNC(00129E70) { decomp::ScrField_IsSet_56AED3DA(ctx); }
DECOMP_FUNC(00129FB0) { decomp::ScrField_Default_4AF51227(ctx); }
DECOMP_FUNC(00129FF0) { decomp::ScrField_IsSet_4AF51227(ctx); }
DECOMP_FUNC(0012A050) { decomp::ScrField_Default_4C9E9556(ctx); }
DECOMP_FUNC(0012A0A0) { decomp::ScrField_IsSet_4C9E9556(ctx); }
DECOMP_FUNC(0012A100) { decomp::ScrField_Default_78063481(ctx); }
DECOMP_FUNC(0012A140) { decomp::ScrField_IsSet_78063481(ctx); }
DECOMP_FUNC(0012A1A0) { decomp::ScrField_Default_846E4EEA(ctx); }
DECOMP_FUNC(0012A200) { decomp::ScrField_IsSet_846E4EEA(ctx); }
DECOMP_FUNC(0012A2C0) { decomp::ScrField_Default_CC045C84(ctx); }
DECOMP_FUNC(0012A320) { decomp::ScrField_IsSet_CC045C84(ctx); }
DECOMP_FUNC(0012A3E0) { decomp::ScrField_Default_B9766E80(ctx); }
DECOMP_FUNC(0012A440) { decomp::ScrField_IsSet_B9766E80(ctx); }
DECOMP_FUNC(0012A560) { decomp::ScrField_IsSet_6FF72745(ctx); }
DECOMP_FUNC(0012A620) { decomp::ScrField_Default_6E688ECD(ctx); }
DECOMP_FUNC(0012A670) { decomp::ScrField_IsSet_6E688ECD(ctx); }

// ---- from a1_r30.cpp ----
// Agent 1, round 30: small functions from 0x12A6D0 to 0x12E0C0, the script field accessors of the first missions'
// script classes: for each key, a default (the key added to the entity's script table, or the level table 0x922E94
// when the entity has none, with the undefined int, byte, handle, 0 or -1 when it is missing), a test (whether the
// entity is valid, has a table and the key there holds a defined value) and a slot getter (0x458DA0 finds or adds
// the key).
// Named from what the code does; the keys are the hashes of the field names, which the code does not keep.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) are indirect calls, as in the game.
//
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a1_r30(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a1_r30(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
}  // namespace

// ScrField_Default_7212D405 (0012A6D0): adds key 0x7212D405 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_7212D405(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A6D0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012A6D4 push esi
    Push(c, c.eax);  // 0012A6D5 push eax
    CallAt(c, 0x0011DB20, 0x0012A6DB);  // 0012A6D6 call 0x0011DB20
    c.esi = c.eax;  // 0012A6DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A6DD add esp, 0x04
    if (c.esi == 0) {  // 0012A6E2 jnz 0x0012A6E9
        c.esi = 0x922E94u;  // 0012A6E4 mov esi, 0x922E94
    }
    Push(c, 0x7212D405u);  // 0012A6E9 push 0x7212D405
    c.ecx = c.esi;  // 0012A6EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A6F5);  // 0012A6F0 call 0x0011DB70
    if (c.eax == 0) {  // 0012A6F7 jnz 0x0012A70B
        c.eax = R32(0x922EC0u);  // 0012A6F9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012A6FE push eax
        Push(c, 0x7212D405u);  // 0012A6FF push 0x7212D405
        c.ecx = c.esi;  // 0012A704 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012A70B);  // 0012A706 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012A70B pop esi
    return Ret(c);  // 0012A70C ret
}

// ScrField_IsSet_7212D405 (0012A710): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x7212D405 there holds a defined value
void ScrField_IsSet_7212D405(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012A710 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A711 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A715 push esi
    CallAt(c, R32(0x922214u), 0x0012A71C);  // 0012A716 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A71C add esp, 0x04
    if (c.eax != 0) {  // 0012A721 jz 0x0012A730
        Push(c, c.esi);  // 0012A723 push esi
        CallAt(c, 0x0011DB20, 0x0012A729);  // 0012A724 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A729 add esp, 0x04
        if (c.eax != 0) goto loc_0012A739;  // 0012A72E jnz 0x0012A739
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A730 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A734 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A737 pop esi
    return Ret(c);  // 0012A738 ret
loc_0012A739:
    Push(c, 0x7212D405u);  // 0012A739 push 0x7212D405
    c.ecx = c.eax;  // 0012A73E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A745);  // 0012A740 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012A747 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012A74D jz 0x0012A75E
        c.eax = R32(c.eax);  // 0012A74F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012A753 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A757 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A75A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012A75C pop esi
        return Ret(c);  // 0012A75D ret
    }
    c.eax = c.ecx;  // 0012A75E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012A762 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A766 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A769 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A76B pop esi
    return Ret(c);  // 0012A76C ret
}

// ScrField_Default_A027AABF (0012A770): adds key 0xA027AABF to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_A027AABF(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A770 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012A774 push esi
    Push(c, c.eax);  // 0012A775 push eax
    CallAt(c, 0x0011DB20, 0x0012A77B);  // 0012A776 call 0x0011DB20
    c.esi = c.eax;  // 0012A77B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A77D add esp, 0x04
    if (c.esi == 0) {  // 0012A782 jnz 0x0012A789
        c.esi = 0x922E94u;  // 0012A784 mov esi, 0x922E94
    }
    Push(c, 0xA027AABFu);  // 0012A789 push 0xA027AABF
    c.ecx = c.esi;  // 0012A78E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A795);  // 0012A790 call 0x0011DB70
    if (c.eax == 0) {  // 0012A797 jnz 0x0012A7AB
        c.eax = R32(0x922EC0u);  // 0012A799 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012A79E push eax
        Push(c, 0xA027AABFu);  // 0012A79F push 0xA027AABF
        c.ecx = c.esi;  // 0012A7A4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012A7AB);  // 0012A7A6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012A7AB pop esi
    return Ret(c);  // 0012A7AC ret
}

// ScrField_IsSet_A027AABF (0012A7B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xA027AABF there holds a defined value
void ScrField_IsSet_A027AABF(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012A7B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A7B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A7B5 push esi
    CallAt(c, R32(0x922214u), 0x0012A7BC);  // 0012A7B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A7BC add esp, 0x04
    if (c.eax != 0) {  // 0012A7C1 jz 0x0012A7D0
        Push(c, c.esi);  // 0012A7C3 push esi
        CallAt(c, 0x0011DB20, 0x0012A7C9);  // 0012A7C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A7C9 add esp, 0x04
        if (c.eax != 0) goto loc_0012A7D9;  // 0012A7CE jnz 0x0012A7D9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A7D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A7D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A7D7 pop esi
    return Ret(c);  // 0012A7D8 ret
loc_0012A7D9:
    Push(c, 0xA027AABFu);  // 0012A7D9 push 0xA027AABF
    c.ecx = c.eax;  // 0012A7DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A7E5);  // 0012A7E0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012A7E7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012A7ED jz 0x0012A7FE
        c.eax = R32(c.eax);  // 0012A7EF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012A7F3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A7F7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A7FA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012A7FC pop esi
        return Ret(c);  // 0012A7FD ret
    }
    c.eax = c.ecx;  // 0012A7FE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012A802 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A806 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A809 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A80B pop esi
    return Ret(c);  // 0012A80C ret
}

// ScrField_Slot_22CB4CDD (0012A810): the slot of key 0x22CB4CDD in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_22CB4CDD(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A810 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012A814 push eax
    CallAt(c, 0x0011DB20, 0x0012A81A);  // 0012A815 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012A81A add esp, 0x04
    if (c.eax == 0) {  // 0012A81F jnz 0x0012A826
        c.eax = 0x922E94u;  // 0012A821 mov eax, 0x922E94
    }
    Push(c, 0x22CB4CDDu);  // 0012A826 push 0x22CB4CDD
    c.ecx = c.eax;  // 0012A82B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012A832);  // 0012A82D call 0x00458DA0
    return Ret(c);  // 0012A832 ret
}

// ScrField_IsSet_22CB4CDD (0012A840): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x22CB4CDD there holds a defined value
void ScrField_IsSet_22CB4CDD(X86Context& c) {
    Push(c, c.ecx);  // 0012A840 push ecx
    Push(c, c.esi);  // 0012A841 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012A842 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012A846 push esi
    CallAt(c, R32(0x922214u), 0x0012A84D);  // 0012A847 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A84D add esp, 0x04
    if (c.eax != 0) {  // 0012A852 jz 0x0012A861
        Push(c, c.esi);  // 0012A854 push esi
        CallAt(c, 0x0011DB20, 0x0012A85A);  // 0012A855 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A85A add esp, 0x04
        if (c.eax != 0) goto loc_0012A86B;  // 0012A85F jnz 0x0012A86B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012A861 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012A865 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A868 pop esi
    c.ecx = Pop(c);  // 0012A869 pop ecx
    return Ret(c);  // 0012A86A ret
loc_0012A86B:
    Push(c, 0x22CB4CDDu);  // 0012A86B push 0x22CB4CDD
    c.ecx = c.esp + 0x8u;  // 0012A870 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012A874 push ecx
    c.ecx = c.eax;  // 0012A875 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012A87C);  // 0012A877 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012A87C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012A87E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012A884 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012A887 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012A88B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012A892);  // 0012A88D call 0x0011D640
    c.eax = c.esi;  // 0012A892 mov eax, esi
    c.esi = Pop(c);  // 0012A894 pop esi
    c.ecx = Pop(c);  // 0012A895 pop ecx
    return Ret(c);  // 0012A896 ret
}

// ScrField_Default_93C3CF6C (0012A8A0): adds key 0x93C3CF6C to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_93C3CF6C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A8A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012A8A4 push esi
    Push(c, c.eax);  // 0012A8A5 push eax
    CallAt(c, 0x0011DB20, 0x0012A8AB);  // 0012A8A6 call 0x0011DB20
    c.esi = c.eax;  // 0012A8AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A8AD add esp, 0x04
    if (c.esi == 0) {  // 0012A8B2 jnz 0x0012A8B9
        c.esi = 0x922E94u;  // 0012A8B4 mov esi, 0x922E94
    }
    Push(c, 0x93C3CF6Cu);  // 0012A8B9 push 0x93C3CF6C
    c.ecx = c.esi;  // 0012A8BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A8C5);  // 0012A8C0 call 0x0011DB70
    if (c.eax == 0) {  // 0012A8C7 jnz 0x0012A8DB
        c.eax = R32(0x922EC0u);  // 0012A8C9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012A8CE push eax
        Push(c, 0x93C3CF6Cu);  // 0012A8CF push 0x93C3CF6C
        c.ecx = c.esi;  // 0012A8D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012A8DB);  // 0012A8D6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012A8DB pop esi
    return Ret(c);  // 0012A8DC ret
}

// ScrField_IsSet_93C3CF6C (0012A8E0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x93C3CF6C there holds a defined value
void ScrField_IsSet_93C3CF6C(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012A8E0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A8E1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A8E5 push esi
    CallAt(c, R32(0x922214u), 0x0012A8EC);  // 0012A8E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A8EC add esp, 0x04
    if (c.eax != 0) {  // 0012A8F1 jz 0x0012A900
        Push(c, c.esi);  // 0012A8F3 push esi
        CallAt(c, 0x0011DB20, 0x0012A8F9);  // 0012A8F4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A8F9 add esp, 0x04
        if (c.eax != 0) goto loc_0012A909;  // 0012A8FE jnz 0x0012A909
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A900 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A904 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A907 pop esi
    return Ret(c);  // 0012A908 ret
loc_0012A909:
    Push(c, 0x93C3CF6Cu);  // 0012A909 push 0x93C3CF6C
    c.ecx = c.eax;  // 0012A90E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A915);  // 0012A910 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012A917 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012A91D jz 0x0012A92E
        c.eax = R32(c.eax);  // 0012A91F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012A923 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A927 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A92A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012A92C pop esi
        return Ret(c);  // 0012A92D ret
    }
    c.eax = c.ecx;  // 0012A92E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012A932 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A936 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A939 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A93B pop esi
    return Ret(c);  // 0012A93C ret
}

// ScrField_Default_D553F35A (0012A940): adds key 0xD553F35A to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_D553F35A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012A940 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012A944 push esi
    Push(c, c.eax);  // 0012A945 push eax
    CallAt(c, 0x0011DB20, 0x0012A94B);  // 0012A946 call 0x0011DB20
    c.esi = c.eax;  // 0012A94B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A94D add esp, 0x04
    if (c.esi == 0) {  // 0012A952 jnz 0x0012A959
        c.esi = 0x922E94u;  // 0012A954 mov esi, 0x922E94
    }
    Push(c, 0xD553F35Au);  // 0012A959 push 0xD553F35A
    c.ecx = c.esi;  // 0012A95E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012A965);  // 0012A960 call 0x0011DB70
    if (c.eax == 0) {  // 0012A967 jnz 0x0012A97B
        c.eax = R32(0x922EC0u);  // 0012A969 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012A96E push eax
        Push(c, 0xD553F35Au);  // 0012A96F push 0xD553F35A
        c.ecx = c.esi;  // 0012A974 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012A97B);  // 0012A976 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012A97B pop esi
    return Ret(c);  // 0012A97C ret
}

// ScrField_IsSet_D553F35A (0012A980): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD553F35A there holds a defined value
void ScrField_IsSet_D553F35A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012A980 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012A981 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012A985 push esi
    CallAt(c, R32(0x922214u), 0x0012A98C);  // 0012A986 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012A98C add esp, 0x04
    if (c.eax != 0) {  // 0012A991 jz 0x0012A9A0
        Push(c, c.esi);  // 0012A993 push esi
        CallAt(c, 0x0011DB20, 0x0012A999);  // 0012A994 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012A999 add esp, 0x04
        if (c.eax != 0) goto loc_0012A9A9;  // 0012A99E jnz 0x0012A9A9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012A9A0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012A9A4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012A9A7 pop esi
    return Ret(c);  // 0012A9A8 ret
loc_0012A9A9:
    Push(c, 0xD553F35Au);  // 0012A9A9 push 0xD553F35A
    c.ecx = c.eax;  // 0012A9AE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012A9B5);  // 0012A9B0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012A9B7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012A9BD jz 0x0012A9CE
        c.eax = R32(c.eax);  // 0012A9BF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012A9C3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A9C7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A9CA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012A9CC pop esi
        return Ret(c);  // 0012A9CD ret
    }
    c.eax = c.ecx;  // 0012A9CE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012A9D2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012A9D6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012A9D9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012A9DB pop esi
    return Ret(c);  // 0012A9DC ret
}

// ScrField_Default_484FD687 (0012AAC0): adds key 0x484FD687 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_484FD687(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012AAC0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012AAC4 push esi
    Push(c, c.eax);  // 0012AAC5 push eax
    CallAt(c, 0x0011DB20, 0x0012AACB);  // 0012AAC6 call 0x0011DB20
    c.esi = c.eax;  // 0012AACB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012AACD add esp, 0x04
    if (c.esi == 0) {  // 0012AAD2 jnz 0x0012AAD9
        c.esi = 0x922E94u;  // 0012AAD4 mov esi, 0x922E94
    }
    Push(c, 0x484FD687u);  // 0012AAD9 push 0x484FD687
    c.ecx = c.esi;  // 0012AADE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012AAE5);  // 0012AAE0 call 0x0011DB70
    if (c.eax == 0) {  // 0012AAE7 jnz 0x0012AAFB
        c.eax = R32(0x922EC0u);  // 0012AAE9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012AAEE push eax
        Push(c, 0x484FD687u);  // 0012AAEF push 0x484FD687
        c.ecx = c.esi;  // 0012AAF4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012AAFB);  // 0012AAF6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012AAFB pop esi
    return Ret(c);  // 0012AAFC ret
}

// ScrField_IsSet_484FD687 (0012AB00): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x484FD687 there holds a defined value
void ScrField_IsSet_484FD687(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012AB00 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012AB01 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012AB05 push esi
    CallAt(c, R32(0x922214u), 0x0012AB0C);  // 0012AB06 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AB0C add esp, 0x04
    if (c.eax != 0) {  // 0012AB11 jz 0x0012AB20
        Push(c, c.esi);  // 0012AB13 push esi
        CallAt(c, 0x0011DB20, 0x0012AB19);  // 0012AB14 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AB19 add esp, 0x04
        if (c.eax != 0) goto loc_0012AB29;  // 0012AB1E jnz 0x0012AB29
    }
    c.eax = R32(c.esp + 0x8u);  // 0012AB20 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012AB24 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AB27 pop esi
    return Ret(c);  // 0012AB28 ret
loc_0012AB29:
    Push(c, 0x484FD687u);  // 0012AB29 push 0x484FD687
    c.ecx = c.eax;  // 0012AB2E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012AB35);  // 0012AB30 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012AB37 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012AB3D jz 0x0012AB4E
        c.eax = R32(c.eax);  // 0012AB3F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012AB43 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012AB47 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AB4A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012AB4C pop esi
        return Ret(c);  // 0012AB4D ret
    }
    c.eax = c.ecx;  // 0012AB4E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012AB52 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012AB56 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AB59 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012AB5B pop esi
    return Ret(c);  // 0012AB5C ret
}

// ScrField_Default_5553515D (0012AB60): adds key 0x5553515D to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_5553515D(X86Context& c) {
    Push(c, c.ecx);  // 0012AB60 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012AB61 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012AB65 push esi
    Push(c, c.eax);  // 0012AB66 push eax
    CallAt(c, 0x0011DB20, 0x0012AB6C);  // 0012AB67 call 0x0011DB20
    c.esi = c.eax;  // 0012AB6C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012AB6E add esp, 0x04
    if (c.esi == 0) {  // 0012AB73 jnz 0x0012AB7A
        c.esi = 0x922E94u;  // 0012AB75 mov esi, 0x922E94
    }
    Push(c, 0x5553515Du);  // 0012AB7A push 0x5553515D
    c.ecx = c.esi;  // 0012AB7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012AB86);  // 0012AB81 call 0x0011DB70
    if (c.eax == 0) {  // 0012AB88 jnz 0x0012AB9F
        c.ecx = c.esp + 0x4u;  // 0012AB8A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012AB8E push ecx
        Push(c, 0x5553515Du);  // 0012AB8F push 0x5553515D
        c.ecx = c.esi;  // 0012AB94 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012AB96 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012AB9F);  // 0012AB9A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012AB9F pop esi
    c.ecx = Pop(c);  // 0012ABA0 pop ecx
    return Ret(c);  // 0012ABA1 ret
}

// ScrField_IsSet_5553515D (0012ABB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x5553515D there holds a defined value
void ScrField_IsSet_5553515D(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012ABB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012ABB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012ABB5 push esi
    CallAt(c, R32(0x922214u), 0x0012ABBC);  // 0012ABB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012ABBC add esp, 0x04
    if (c.eax != 0) {  // 0012ABC1 jz 0x0012ABD0
        Push(c, c.esi);  // 0012ABC3 push esi
        CallAt(c, 0x0011DB20, 0x0012ABC9);  // 0012ABC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012ABC9 add esp, 0x04
        if (c.eax != 0) goto loc_0012ABD9;  // 0012ABCE jnz 0x0012ABD9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012ABD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012ABD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012ABD7 pop esi
    return Ret(c);  // 0012ABD8 ret
loc_0012ABD9:
    Push(c, 0x5553515Du);  // 0012ABD9 push 0x5553515D
    c.ecx = c.eax;  // 0012ABDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012ABE5);  // 0012ABE0 call 0x0011DB70
    if (c.eax != 0) {  // 0012ABE7 jz 0x0012ABED
        c.eax = R32(c.eax);  // 0012ABE9 mov eax, [eax]
        goto loc_0012ABEF;  // 0012ABEB jmp 0x0012ABEF
    }
    c.eax = 0u;  // 0012ABED xor eax, eax
loc_0012ABEF:
    Push(c, c.eax);  // 0012ABEF push eax
    CallAt(c, R32(0x922214u), 0x0012ABF6);  // 0012ABF0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012ABF6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012ABFB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012ABFF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AC02 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012AC04 pop esi
    return Ret(c);  // 0012AC05 ret
}

// ScrField_Default_4225D5C5 (0012AC10): adds key 0x4225D5C5 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_4225D5C5(X86Context& c) {
    Push(c, c.ecx);  // 0012AC10 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012AC11 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012AC15 push esi
    Push(c, c.eax);  // 0012AC16 push eax
    CallAt(c, 0x0011DB20, 0x0012AC1C);  // 0012AC17 call 0x0011DB20
    c.esi = c.eax;  // 0012AC1C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012AC1E add esp, 0x04
    if (c.esi == 0) {  // 0012AC23 jnz 0x0012AC2A
        c.esi = 0x922E94u;  // 0012AC25 mov esi, 0x922E94
    }
    Push(c, 0x4225D5C5u);  // 0012AC2A push 0x4225D5C5
    c.ecx = c.esi;  // 0012AC2F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012AC36);  // 0012AC31 call 0x0011DB70
    if (c.eax == 0) {  // 0012AC38 jnz 0x0012AC4F
        c.ecx = c.esp + 0x4u;  // 0012AC3A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012AC3E push ecx
        Push(c, 0x4225D5C5u);  // 0012AC3F push 0x4225D5C5
        c.ecx = c.esi;  // 0012AC44 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012AC46 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012AC4F);  // 0012AC4A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012AC4F pop esi
    c.ecx = Pop(c);  // 0012AC50 pop ecx
    return Ret(c);  // 0012AC51 ret
}

// ScrField_IsSet_4225D5C5 (0012AC60): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x4225D5C5 there holds a defined value
void ScrField_IsSet_4225D5C5(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012AC60 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012AC61 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012AC65 push esi
    CallAt(c, R32(0x922214u), 0x0012AC6C);  // 0012AC66 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AC6C add esp, 0x04
    if (c.eax != 0) {  // 0012AC71 jz 0x0012AC80
        Push(c, c.esi);  // 0012AC73 push esi
        CallAt(c, 0x0011DB20, 0x0012AC79);  // 0012AC74 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AC79 add esp, 0x04
        if (c.eax != 0) goto loc_0012AC89;  // 0012AC7E jnz 0x0012AC89
    }
    c.eax = R32(c.esp + 0x8u);  // 0012AC80 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012AC84 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AC87 pop esi
    return Ret(c);  // 0012AC88 ret
loc_0012AC89:
    Push(c, 0x4225D5C5u);  // 0012AC89 push 0x4225D5C5
    c.ecx = c.eax;  // 0012AC8E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012AC95);  // 0012AC90 call 0x0011DB70
    if (c.eax != 0) {  // 0012AC97 jz 0x0012AC9D
        c.eax = R32(c.eax);  // 0012AC99 mov eax, [eax]
        goto loc_0012AC9F;  // 0012AC9B jmp 0x0012AC9F
    }
    c.eax = 0u;  // 0012AC9D xor eax, eax
loc_0012AC9F:
    Push(c, c.eax);  // 0012AC9F push eax
    CallAt(c, R32(0x922214u), 0x0012ACA6);  // 0012ACA0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012ACA6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012ACAB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012ACAF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012ACB2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012ACB4 pop esi
    return Ret(c);  // 0012ACB5 ret
}

// ScrField_Default_C511E266 (0012ACC0): adds key 0xC511E266 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_C511E266(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012ACC0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012ACC4 push esi
    Push(c, c.eax);  // 0012ACC5 push eax
    CallAt(c, 0x0011DB20, 0x0012ACCB);  // 0012ACC6 call 0x0011DB20
    c.esi = c.eax;  // 0012ACCB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012ACCD add esp, 0x04
    if (c.esi == 0) {  // 0012ACD2 jnz 0x0012ACD9
        c.esi = 0x922E94u;  // 0012ACD4 mov esi, 0x922E94
    }
    Push(c, 0xC511E266u);  // 0012ACD9 push 0xC511E266
    c.ecx = c.esi;  // 0012ACDE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012ACE5);  // 0012ACE0 call 0x0011DB70
    if (c.eax == 0) {  // 0012ACE7 jnz 0x0012ACF6
        Push(c, c.eax);  // 0012ACE9 push eax
        Push(c, 0xC511E266u);  // 0012ACEA push 0xC511E266
        c.ecx = c.esi;  // 0012ACEF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012ACF6);  // 0012ACF1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012ACF6 pop esi
    return Ret(c);  // 0012ACF7 ret
}

// ScrField_Slot_B6ABDC5E (0012AD40): the slot of key 0xB6ABDC5E in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_B6ABDC5E(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012AD40 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012AD44 push eax
    CallAt(c, 0x0011DB20, 0x0012AD4A);  // 0012AD45 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012AD4A add esp, 0x04
    if (c.eax == 0) {  // 0012AD4F jnz 0x0012AD56
        c.eax = 0x922E94u;  // 0012AD51 mov eax, 0x922E94
    }
    Push(c, 0xB6ABDC5Eu);  // 0012AD56 push 0xB6ABDC5E
    c.ecx = c.eax;  // 0012AD5B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012AD62);  // 0012AD5D call 0x00458DA0
    return Ret(c);  // 0012AD62 ret
}

// ScrField_IsSet_B6ABDC5E (0012AD70): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB6ABDC5E there holds a defined value
void ScrField_IsSet_B6ABDC5E(X86Context& c) {
    Push(c, c.ecx);  // 0012AD70 push ecx
    Push(c, c.esi);  // 0012AD71 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012AD72 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012AD76 push esi
    CallAt(c, R32(0x922214u), 0x0012AD7D);  // 0012AD77 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AD7D add esp, 0x04
    if (c.eax != 0) {  // 0012AD82 jz 0x0012AD91
        Push(c, c.esi);  // 0012AD84 push esi
        CallAt(c, 0x0011DB20, 0x0012AD8A);  // 0012AD85 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AD8A add esp, 0x04
        if (c.eax != 0) goto loc_0012AD9B;  // 0012AD8F jnz 0x0012AD9B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012AD91 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012AD95 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AD98 pop esi
    c.ecx = Pop(c);  // 0012AD99 pop ecx
    return Ret(c);  // 0012AD9A ret
loc_0012AD9B:
    Push(c, 0xB6ABDC5Eu);  // 0012AD9B push 0xB6ABDC5E
    c.ecx = c.esp + 0x8u;  // 0012ADA0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012ADA4 push ecx
    c.ecx = c.eax;  // 0012ADA5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012ADAC);  // 0012ADA7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012ADAC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012ADAE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012ADB4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012ADB7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012ADBB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012ADC2);  // 0012ADBD call 0x0011D640
    c.eax = c.esi;  // 0012ADC2 mov eax, esi
    c.esi = Pop(c);  // 0012ADC4 pop esi
    c.ecx = Pop(c);  // 0012ADC5 pop ecx
    return Ret(c);  // 0012ADC6 ret
}

// ScrField_Default_B42C3B83 (0012ADD0): adds key 0xB42C3B83 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_B42C3B83(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012ADD0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012ADD4 push esi
    Push(c, c.eax);  // 0012ADD5 push eax
    CallAt(c, 0x0011DB20, 0x0012ADDB);  // 0012ADD6 call 0x0011DB20
    c.esi = c.eax;  // 0012ADDB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012ADDD add esp, 0x04
    if (c.esi == 0) {  // 0012ADE2 jnz 0x0012ADE9
        c.esi = 0x922E94u;  // 0012ADE4 mov esi, 0x922E94
    }
    Push(c, 0xB42C3B83u);  // 0012ADE9 push 0xB42C3B83
    c.ecx = c.esi;  // 0012ADEE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012ADF5);  // 0012ADF0 call 0x0011DB70
    if (c.eax == 0) {  // 0012ADF7 jnz 0x0012AE0B
        c.eax = R32(0x922EC0u);  // 0012ADF9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012ADFE push eax
        Push(c, 0xB42C3B83u);  // 0012ADFF push 0xB42C3B83
        c.ecx = c.esi;  // 0012AE04 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012AE0B);  // 0012AE06 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012AE0B pop esi
    return Ret(c);  // 0012AE0C ret
}

// ScrField_IsSet_B42C3B83 (0012AE10): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB42C3B83 there holds a defined value
void ScrField_IsSet_B42C3B83(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012AE10 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012AE11 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012AE15 push esi
    CallAt(c, R32(0x922214u), 0x0012AE1C);  // 0012AE16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AE1C add esp, 0x04
    if (c.eax != 0) {  // 0012AE21 jz 0x0012AE30
        Push(c, c.esi);  // 0012AE23 push esi
        CallAt(c, 0x0011DB20, 0x0012AE29);  // 0012AE24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AE29 add esp, 0x04
        if (c.eax != 0) goto loc_0012AE39;  // 0012AE2E jnz 0x0012AE39
    }
    c.eax = R32(c.esp + 0x8u);  // 0012AE30 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012AE34 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AE37 pop esi
    return Ret(c);  // 0012AE38 ret
loc_0012AE39:
    Push(c, 0xB42C3B83u);  // 0012AE39 push 0xB42C3B83
    c.ecx = c.eax;  // 0012AE3E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012AE45);  // 0012AE40 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012AE47 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012AE4D jz 0x0012AE5E
        c.eax = R32(c.eax);  // 0012AE4F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012AE53 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012AE57 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AE5A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012AE5C pop esi
        return Ret(c);  // 0012AE5D ret
    }
    c.eax = c.ecx;  // 0012AE5E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012AE62 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012AE66 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AE69 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012AE6B pop esi
    return Ret(c);  // 0012AE6C ret
}

// ScrField_Default_65637EE2 (0012AE70): adds key 0x65637EE2 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_65637EE2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012AE70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012AE74 push esi
    Push(c, c.eax);  // 0012AE75 push eax
    CallAt(c, 0x0011DB20, 0x0012AE7B);  // 0012AE76 call 0x0011DB20
    c.esi = c.eax;  // 0012AE7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012AE7D add esp, 0x04
    if (c.esi == 0) {  // 0012AE82 jnz 0x0012AE89
        c.esi = 0x922E94u;  // 0012AE84 mov esi, 0x922E94
    }
    Push(c, 0x65637EE2u);  // 0012AE89 push 0x65637EE2
    c.ecx = c.esi;  // 0012AE8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012AE95);  // 0012AE90 call 0x0011DB70
    if (c.eax == 0) {  // 0012AE97 jnz 0x0012AEA6
        Push(c, c.eax);  // 0012AE99 push eax
        Push(c, 0x65637EE2u);  // 0012AE9A push 0x65637EE2
        c.ecx = c.esi;  // 0012AE9F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012AEA6);  // 0012AEA1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012AEA6 pop esi
    return Ret(c);  // 0012AEA7 ret
}

// ScrField_IsSet_65637EE2 (0012AEB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x65637EE2 there holds a defined value
void ScrField_IsSet_65637EE2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012AEB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012AEB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012AEB5 push esi
    CallAt(c, R32(0x922214u), 0x0012AEBC);  // 0012AEB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AEBC add esp, 0x04
    if (c.eax != 0) {  // 0012AEC1 jz 0x0012AED0
        Push(c, c.esi);  // 0012AEC3 push esi
        CallAt(c, 0x0011DB20, 0x0012AEC9);  // 0012AEC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AEC9 add esp, 0x04
        if (c.eax != 0) goto loc_0012AED9;  // 0012AECE jnz 0x0012AED9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012AED0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012AED4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AED7 pop esi
    return Ret(c);  // 0012AED8 ret
loc_0012AED9:
    Push(c, 0x65637EE2u);  // 0012AED9 push 0x65637EE2
    c.ecx = c.eax;  // 0012AEDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012AEE5);  // 0012AEE0 call 0x0011DB70
    if (c.eax != 0) {  // 0012AEE7 jz 0x0012AEFB
        c.eax = R32(c.eax);  // 0012AEE9 mov eax, [eax]
        ua = c.eax; ub = 0xFEFEFEFEu;
        c.eax = R32(c.esp + 0x8u);  // 0012AEF0 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012AEF4 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AEF7 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012AEF9 pop esi
        return Ret(c);  // 0012AEFA ret
    }
    c.eax = 0u;  // 0012AEFB xor eax, eax
    ua = c.eax; ub = 0xFEFEFEFEu;
    c.eax = R32(c.esp + 0x8u);  // 0012AF02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012AF06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AF09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012AF0B pop esi
    return Ret(c);  // 0012AF0C ret
}

// ScrField_Slot_22282CA0 (0012AF10): the slot of key 0x22282CA0 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_22282CA0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012AF10 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012AF14 push eax
    CallAt(c, 0x0011DB20, 0x0012AF1A);  // 0012AF15 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012AF1A add esp, 0x04
    if (c.eax == 0) {  // 0012AF1F jnz 0x0012AF26
        c.eax = 0x922E94u;  // 0012AF21 mov eax, 0x922E94
    }
    Push(c, 0x22282CA0u);  // 0012AF26 push 0x22282CA0
    c.ecx = c.eax;  // 0012AF2B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012AF32);  // 0012AF2D call 0x00458DA0
    return Ret(c);  // 0012AF32 ret
}

// ScrField_IsSet_22282CA0 (0012AF40): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x22282CA0 there holds a defined value
void ScrField_IsSet_22282CA0(X86Context& c) {
    Push(c, c.ecx);  // 0012AF40 push ecx
    Push(c, c.esi);  // 0012AF41 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012AF42 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012AF46 push esi
    CallAt(c, R32(0x922214u), 0x0012AF4D);  // 0012AF47 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AF4D add esp, 0x04
    if (c.eax != 0) {  // 0012AF52 jz 0x0012AF61
        Push(c, c.esi);  // 0012AF54 push esi
        CallAt(c, 0x0011DB20, 0x0012AF5A);  // 0012AF55 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AF5A add esp, 0x04
        if (c.eax != 0) goto loc_0012AF6B;  // 0012AF5F jnz 0x0012AF6B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012AF61 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012AF65 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AF68 pop esi
    c.ecx = Pop(c);  // 0012AF69 pop ecx
    return Ret(c);  // 0012AF6A ret
loc_0012AF6B:
    Push(c, 0x22282CA0u);  // 0012AF6B push 0x22282CA0
    c.ecx = c.esp + 0x8u;  // 0012AF70 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012AF74 push ecx
    c.ecx = c.eax;  // 0012AF75 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012AF7C);  // 0012AF77 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012AF7C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012AF7E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012AF84 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012AF87 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012AF8B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012AF92);  // 0012AF8D call 0x0011D640
    c.eax = c.esi;  // 0012AF92 mov eax, esi
    c.esi = Pop(c);  // 0012AF94 pop esi
    c.ecx = Pop(c);  // 0012AF95 pop ecx
    return Ret(c);  // 0012AF96 ret
}

// ScrField_Default_382B25 (0012AFA0): adds key 0x382B25 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_382B25(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012AFA0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012AFA4 push esi
    Push(c, c.eax);  // 0012AFA5 push eax
    CallAt(c, 0x0011DB20, 0x0012AFAB);  // 0012AFA6 call 0x0011DB20
    c.esi = c.eax;  // 0012AFAB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012AFAD add esp, 0x04
    if (c.esi == 0) {  // 0012AFB2 jnz 0x0012AFB9
        c.esi = 0x922E94u;  // 0012AFB4 mov esi, 0x922E94
    }
    Push(c, 0x382B25u);  // 0012AFB9 push 0x382B25
    c.ecx = c.esi;  // 0012AFBE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012AFC5);  // 0012AFC0 call 0x0011DB70
    if (c.eax == 0) {  // 0012AFC7 jnz 0x0012AFDB
        c.eax = R32(0x922EC0u);  // 0012AFC9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012AFCE push eax
        Push(c, 0x382B25u);  // 0012AFCF push 0x382B25
        c.ecx = c.esi;  // 0012AFD4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012AFDB);  // 0012AFD6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012AFDB pop esi
    return Ret(c);  // 0012AFDC ret
}

// ScrField_IsSet_382B25 (0012AFE0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x382B25 there holds a defined value
void ScrField_IsSet_382B25(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012AFE0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012AFE1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012AFE5 push esi
    CallAt(c, R32(0x922214u), 0x0012AFEC);  // 0012AFE6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AFEC add esp, 0x04
    if (c.eax != 0) {  // 0012AFF1 jz 0x0012B000
        Push(c, c.esi);  // 0012AFF3 push esi
        CallAt(c, 0x0011DB20, 0x0012AFF9);  // 0012AFF4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AFF9 add esp, 0x04
        if (c.eax != 0) goto loc_0012B009;  // 0012AFFE jnz 0x0012B009
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B000 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B004 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B007 pop esi
    return Ret(c);  // 0012B008 ret
loc_0012B009:
    Push(c, 0x382B25u);  // 0012B009 push 0x382B25
    c.ecx = c.eax;  // 0012B00E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B015);  // 0012B010 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012B017 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012B01D jz 0x0012B02E
        c.eax = R32(c.eax);  // 0012B01F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012B023 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B027 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B02A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B02C pop esi
        return Ret(c);  // 0012B02D ret
    }
    c.eax = c.ecx;  // 0012B02E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012B032 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B036 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B039 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B03B pop esi
    return Ret(c);  // 0012B03C ret
}

// ScrField_Default_98D8D171 (0012B040): adds key 0x98D8D171 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_98D8D171(X86Context& c) {
    Push(c, c.ecx);  // 0012B040 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012B041 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012B045 push esi
    Push(c, c.eax);  // 0012B046 push eax
    CallAt(c, 0x0011DB20, 0x0012B04C);  // 0012B047 call 0x0011DB20
    c.esi = c.eax;  // 0012B04C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B04E add esp, 0x04
    if (c.esi == 0) {  // 0012B053 jnz 0x0012B05A
        c.esi = 0x922E94u;  // 0012B055 mov esi, 0x922E94
    }
    Push(c, 0x98D8D171u);  // 0012B05A push 0x98D8D171
    c.ecx = c.esi;  // 0012B05F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B066);  // 0012B061 call 0x0011DB70
    if (c.eax == 0) {  // 0012B068 jnz 0x0012B085
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012B06A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012B070 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012B074 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012B078 push edx
        Push(c, 0x98D8D171u);  // 0012B079 push 0x98D8D171
        c.ecx = c.esi;  // 0012B07E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B085);  // 0012B080 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B085 pop esi
    c.ecx = Pop(c);  // 0012B086 pop ecx
    return Ret(c);  // 0012B087 ret
}

// ScrField_IsSet_98D8D171 (0012B090): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x98D8D171 there holds a defined value
void ScrField_IsSet_98D8D171(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B090 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B091 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B095 push esi
    CallAt(c, R32(0x922214u), 0x0012B09C);  // 0012B096 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B09C add esp, 0x04
    if (c.eax != 0) {  // 0012B0A1 jz 0x0012B0B0
        Push(c, c.esi);  // 0012B0A3 push esi
        CallAt(c, 0x0011DB20, 0x0012B0A9);  // 0012B0A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B0A9 add esp, 0x04
        if (c.eax != 0) goto loc_0012B0B9;  // 0012B0AE jnz 0x0012B0B9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B0B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B0B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B0B7 pop esi
    return Ret(c);  // 0012B0B8 ret
loc_0012B0B9:
    Push(c, 0x98D8D171u);  // 0012B0B9 push 0x98D8D171
    c.ecx = c.eax;  // 0012B0BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B0C5);  // 0012B0C0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012B0C7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012B0CD jz 0x0012B0DE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012B0CF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012B0D3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B0D7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B0DA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B0DC pop esi
        return Ret(c);  // 0012B0DD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012B0DE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012B0E2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B0E6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B0E9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B0EB pop esi
    return Ret(c);  // 0012B0EC ret
}

// ScrField_Default_D850F89E (0012B0F0): adds key 0xD850F89E to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_D850F89E(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B0F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B0F4 push esi
    Push(c, c.eax);  // 0012B0F5 push eax
    CallAt(c, 0x0011DB20, 0x0012B0FB);  // 0012B0F6 call 0x0011DB20
    c.esi = c.eax;  // 0012B0FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B0FD add esp, 0x04
    if (c.esi == 0) {  // 0012B102 jnz 0x0012B109
        c.esi = 0x922E94u;  // 0012B104 mov esi, 0x922E94
    }
    Push(c, 0xD850F89Eu);  // 0012B109 push 0xD850F89E
    c.ecx = c.esi;  // 0012B10E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B115);  // 0012B110 call 0x0011DB70
    if (c.eax == 0) {  // 0012B117 jnz 0x0012B126
        Push(c, c.eax);  // 0012B119 push eax
        Push(c, 0xD850F89Eu);  // 0012B11A push 0xD850F89E
        c.ecx = c.esi;  // 0012B11F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B126);  // 0012B121 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B126 pop esi
    return Ret(c);  // 0012B127 ret
}

// ScrField_IsSet_D850F89E (0012B130): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD850F89E there holds a defined value
void ScrField_IsSet_D850F89E(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B130 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B131 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B135 push esi
    CallAt(c, R32(0x922214u), 0x0012B13C);  // 0012B136 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B13C add esp, 0x04
    if (c.eax != 0) {  // 0012B141 jz 0x0012B150
        Push(c, c.esi);  // 0012B143 push esi
        CallAt(c, 0x0011DB20, 0x0012B149);  // 0012B144 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B149 add esp, 0x04
        if (c.eax != 0) goto loc_0012B159;  // 0012B14E jnz 0x0012B159
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B150 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B154 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B157 pop esi
    return Ret(c);  // 0012B158 ret
loc_0012B159:
    Push(c, 0xD850F89Eu);  // 0012B159 push 0xD850F89E
    c.ecx = c.eax;  // 0012B15E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B165);  // 0012B160 call 0x0011DB70
    if (c.eax != 0) {  // 0012B167 jz 0x0012B17B
        c.eax = R32(c.eax);  // 0012B169 mov eax, [eax]
        ua = c.eax; ub = 0xFEFEFEFEu;
        c.eax = R32(c.esp + 0x8u);  // 0012B170 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B174 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B177 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B179 pop esi
        return Ret(c);  // 0012B17A ret
    }
    c.eax = 0u;  // 0012B17B xor eax, eax
    ua = c.eax; ub = 0xFEFEFEFEu;
    c.eax = R32(c.esp + 0x8u);  // 0012B182 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B186 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B189 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B18B pop esi
    return Ret(c);  // 0012B18C ret
}

// ScrField_Slot_2A11980E (0012B190): the slot of key 0x2A11980E in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_2A11980E(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B190 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012B194 push eax
    CallAt(c, 0x0011DB20, 0x0012B19A);  // 0012B195 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012B19A add esp, 0x04
    if (c.eax == 0) {  // 0012B19F jnz 0x0012B1A6
        c.eax = 0x922E94u;  // 0012B1A1 mov eax, 0x922E94
    }
    Push(c, 0x2A11980Eu);  // 0012B1A6 push 0x2A11980E
    c.ecx = c.eax;  // 0012B1AB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012B1B2);  // 0012B1AD call 0x00458DA0
    return Ret(c);  // 0012B1B2 ret
}

// ScrField_IsSet_2A11980E (0012B1C0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x2A11980E there holds a defined value
void ScrField_IsSet_2A11980E(X86Context& c) {
    Push(c, c.ecx);  // 0012B1C0 push ecx
    Push(c, c.esi);  // 0012B1C1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012B1C2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012B1C6 push esi
    CallAt(c, R32(0x922214u), 0x0012B1CD);  // 0012B1C7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B1CD add esp, 0x04
    if (c.eax != 0) {  // 0012B1D2 jz 0x0012B1E1
        Push(c, c.esi);  // 0012B1D4 push esi
        CallAt(c, 0x0011DB20, 0x0012B1DA);  // 0012B1D5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B1DA add esp, 0x04
        if (c.eax != 0) goto loc_0012B1EB;  // 0012B1DF jnz 0x0012B1EB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012B1E1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012B1E5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B1E8 pop esi
    c.ecx = Pop(c);  // 0012B1E9 pop ecx
    return Ret(c);  // 0012B1EA ret
loc_0012B1EB:
    Push(c, 0x2A11980Eu);  // 0012B1EB push 0x2A11980E
    c.ecx = c.esp + 0x8u;  // 0012B1F0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012B1F4 push ecx
    c.ecx = c.eax;  // 0012B1F5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012B1FC);  // 0012B1F7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012B1FC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012B1FE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012B204 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012B207 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012B20B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012B212);  // 0012B20D call 0x0011D640
    c.eax = c.esi;  // 0012B212 mov eax, esi
    c.esi = Pop(c);  // 0012B214 pop esi
    c.ecx = Pop(c);  // 0012B215 pop ecx
    return Ret(c);  // 0012B216 ret
}

// ScrField_Slot_B8EAFADD (0012B220): the slot of key 0xB8EAFADD in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_B8EAFADD(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B220 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012B224 push eax
    CallAt(c, 0x0011DB20, 0x0012B22A);  // 0012B225 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012B22A add esp, 0x04
    if (c.eax == 0) {  // 0012B22F jnz 0x0012B236
        c.eax = 0x922E94u;  // 0012B231 mov eax, 0x922E94
    }
    Push(c, 0xB8EAFADDu);  // 0012B236 push 0xB8EAFADD
    c.ecx = c.eax;  // 0012B23B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012B242);  // 0012B23D call 0x00458DA0
    return Ret(c);  // 0012B242 ret
}

// ScrField_IsSet_B8EAFADD (0012B250): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB8EAFADD there holds a defined value
void ScrField_IsSet_B8EAFADD(X86Context& c) {
    Push(c, c.ecx);  // 0012B250 push ecx
    Push(c, c.esi);  // 0012B251 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012B252 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012B256 push esi
    CallAt(c, R32(0x922214u), 0x0012B25D);  // 0012B257 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B25D add esp, 0x04
    if (c.eax != 0) {  // 0012B262 jz 0x0012B271
        Push(c, c.esi);  // 0012B264 push esi
        CallAt(c, 0x0011DB20, 0x0012B26A);  // 0012B265 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B26A add esp, 0x04
        if (c.eax != 0) goto loc_0012B27B;  // 0012B26F jnz 0x0012B27B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012B271 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012B275 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B278 pop esi
    c.ecx = Pop(c);  // 0012B279 pop ecx
    return Ret(c);  // 0012B27A ret
loc_0012B27B:
    Push(c, 0xB8EAFADDu);  // 0012B27B push 0xB8EAFADD
    c.ecx = c.esp + 0x8u;  // 0012B280 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012B284 push ecx
    c.ecx = c.eax;  // 0012B285 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012B28C);  // 0012B287 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012B28C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012B28E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012B294 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012B297 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012B29B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012B2A2);  // 0012B29D call 0x0011D640
    c.eax = c.esi;  // 0012B2A2 mov eax, esi
    c.esi = Pop(c);  // 0012B2A4 pop esi
    c.ecx = Pop(c);  // 0012B2A5 pop ecx
    return Ret(c);  // 0012B2A6 ret
}

// ScrField_Default_C0F54BD3 (0012B2B0): adds key 0xC0F54BD3 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_C0F54BD3(X86Context& c) {
    Push(c, c.ecx);  // 0012B2B0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012B2B1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012B2B5 push esi
    Push(c, c.eax);  // 0012B2B6 push eax
    CallAt(c, 0x0011DB20, 0x0012B2BC);  // 0012B2B7 call 0x0011DB20
    c.esi = c.eax;  // 0012B2BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B2BE add esp, 0x04
    if (c.esi == 0) {  // 0012B2C3 jnz 0x0012B2CA
        c.esi = 0x922E94u;  // 0012B2C5 mov esi, 0x922E94
    }
    Push(c, 0xC0F54BD3u);  // 0012B2CA push 0xC0F54BD3
    c.ecx = c.esi;  // 0012B2CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B2D6);  // 0012B2D1 call 0x0011DB70
    if (c.eax == 0) {  // 0012B2D8 jnz 0x0012B2F5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012B2DA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012B2E0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012B2E4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012B2E8 push edx
        Push(c, 0xC0F54BD3u);  // 0012B2E9 push 0xC0F54BD3
        c.ecx = c.esi;  // 0012B2EE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B2F5);  // 0012B2F0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B2F5 pop esi
    c.ecx = Pop(c);  // 0012B2F6 pop ecx
    return Ret(c);  // 0012B2F7 ret
}

// ScrField_IsSet_C0F54BD3 (0012B300): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xC0F54BD3 there holds a defined value
void ScrField_IsSet_C0F54BD3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B300 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B301 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B305 push esi
    CallAt(c, R32(0x922214u), 0x0012B30C);  // 0012B306 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B30C add esp, 0x04
    if (c.eax != 0) {  // 0012B311 jz 0x0012B320
        Push(c, c.esi);  // 0012B313 push esi
        CallAt(c, 0x0011DB20, 0x0012B319);  // 0012B314 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B319 add esp, 0x04
        if (c.eax != 0) goto loc_0012B329;  // 0012B31E jnz 0x0012B329
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B320 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B324 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B327 pop esi
    return Ret(c);  // 0012B328 ret
loc_0012B329:
    Push(c, 0xC0F54BD3u);  // 0012B329 push 0xC0F54BD3
    c.ecx = c.eax;  // 0012B32E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B335);  // 0012B330 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012B337 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012B33D jz 0x0012B34E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012B33F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012B343 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B347 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B34A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B34C pop esi
        return Ret(c);  // 0012B34D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012B34E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012B352 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B356 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B359 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B35B pop esi
    return Ret(c);  // 0012B35C ret
}

// ScrField_Default_70C2E5BB (0012B360): adds key 0x70C2E5BB to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_70C2E5BB(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B360 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B364 push esi
    Push(c, c.eax);  // 0012B365 push eax
    CallAt(c, 0x0011DB20, 0x0012B36B);  // 0012B366 call 0x0011DB20
    c.esi = c.eax;  // 0012B36B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B36D add esp, 0x04
    if (c.esi == 0) {  // 0012B372 jnz 0x0012B379
        c.esi = 0x922E94u;  // 0012B374 mov esi, 0x922E94
    }
    Push(c, 0x70C2E5BBu);  // 0012B379 push 0x70C2E5BB
    c.ecx = c.esi;  // 0012B37E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B385);  // 0012B380 call 0x0011DB70
    if (c.eax == 0) {  // 0012B387 jnz 0x0012B39B
        c.eax = R32(0x922EC0u);  // 0012B389 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012B38E push eax
        Push(c, 0x70C2E5BBu);  // 0012B38F push 0x70C2E5BB
        c.ecx = c.esi;  // 0012B394 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B39B);  // 0012B396 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B39B pop esi
    return Ret(c);  // 0012B39C ret
}

// ScrField_IsSet_70C2E5BB (0012B3A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x70C2E5BB there holds a defined value
void ScrField_IsSet_70C2E5BB(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B3A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B3A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B3A5 push esi
    CallAt(c, R32(0x922214u), 0x0012B3AC);  // 0012B3A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B3AC add esp, 0x04
    if (c.eax != 0) {  // 0012B3B1 jz 0x0012B3C0
        Push(c, c.esi);  // 0012B3B3 push esi
        CallAt(c, 0x0011DB20, 0x0012B3B9);  // 0012B3B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B3B9 add esp, 0x04
        if (c.eax != 0) goto loc_0012B3C9;  // 0012B3BE jnz 0x0012B3C9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B3C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B3C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B3C7 pop esi
    return Ret(c);  // 0012B3C8 ret
loc_0012B3C9:
    Push(c, 0x70C2E5BBu);  // 0012B3C9 push 0x70C2E5BB
    c.ecx = c.eax;  // 0012B3CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B3D5);  // 0012B3D0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012B3D7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012B3DD jz 0x0012B3EE
        c.eax = R32(c.eax);  // 0012B3DF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012B3E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B3E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B3EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B3EC pop esi
        return Ret(c);  // 0012B3ED ret
    }
    c.eax = c.ecx;  // 0012B3EE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012B3F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B3F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B3F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B3FB pop esi
    return Ret(c);  // 0012B3FC ret
}

// ScrField_Default_398AE8 (0012B4E0): adds key 0x398AE8 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with -1 when missing
void ScrField_Default_398AE8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B4E0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B4E4 push esi
    Push(c, c.eax);  // 0012B4E5 push eax
    CallAt(c, 0x0011DB20, 0x0012B4EB);  // 0012B4E6 call 0x0011DB20
    c.esi = c.eax;  // 0012B4EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B4ED add esp, 0x04
    if (c.esi == 0) {  // 0012B4F2 jnz 0x0012B4F9
        c.esi = 0x922E94u;  // 0012B4F4 mov esi, 0x922E94
    }
    Push(c, 0x398AE8u);  // 0012B4F9 push 0x398AE8
    c.ecx = c.esi;  // 0012B4FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B505);  // 0012B500 call 0x0011DB70
    if (c.eax == 0) {  // 0012B507 jnz 0x0012B517
        Push(c, 0xFFFFFFFFu);  // 0012B509 push 0xFFFFFFFF
        Push(c, 0x398AE8u);  // 0012B50B push 0x398AE8
        c.ecx = c.esi;  // 0012B510 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B517);  // 0012B512 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B517 pop esi
    return Ret(c);  // 0012B518 ret
}

// ScrField_IsSet_398AE8 (0012B520): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x398AE8 there holds a defined value
void ScrField_IsSet_398AE8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B520 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B521 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B525 push esi
    CallAt(c, R32(0x922214u), 0x0012B52C);  // 0012B526 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B52C add esp, 0x04
    if (c.eax != 0) {  // 0012B531 jz 0x0012B540
        Push(c, c.esi);  // 0012B533 push esi
        CallAt(c, 0x0011DB20, 0x0012B539);  // 0012B534 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B539 add esp, 0x04
        if (c.eax != 0) goto loc_0012B549;  // 0012B53E jnz 0x0012B549
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B540 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B544 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B547 pop esi
    return Ret(c);  // 0012B548 ret
loc_0012B549:
    Push(c, 0x398AE8u);  // 0012B549 push 0x398AE8
    c.ecx = c.eax;  // 0012B54E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B555);  // 0012B550 call 0x0011DB70
    if (c.eax != 0) {  // 0012B557 jz 0x0012B569
        c.eax = R32(c.eax);  // 0012B559 mov eax, [eax]
        ua = c.eax; ub = 0xFFFFFFFFu;
        c.eax = R32(c.esp + 0x8u);  // 0012B55E mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B562 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B565 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B567 pop esi
        return Ret(c);  // 0012B568 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0012B569 or eax, 0xFFFFFFFF
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.eax = R32(c.esp + 0x8u);  // 0012B56F mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B573 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B576 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B578 pop esi
    return Ret(c);  // 0012B579 ret
}

// ScrField_IsSet_3873520A (0012B5D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x3873520A there holds a defined value
void ScrField_IsSet_3873520A(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0012B5D0 push ecx
    Push(c, c.esi);  // 0012B5D1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012B5D2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012B5D6 push esi
    CallAt(c, R32(0x922214u), 0x0012B5DD);  // 0012B5D7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B5DD add esp, 0x04
    if (c.eax != 0) {  // 0012B5E2 jz 0x0012B5F1
        Push(c, c.esi);  // 0012B5E4 push esi
        CallAt(c, 0x0011DB20, 0x0012B5EA);  // 0012B5E5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B5EA add esp, 0x04
        if (c.eax != 0) goto loc_0012B5FB;  // 0012B5EF jnz 0x0012B5FB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012B5F1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012B5F5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B5F8 pop esi
    c.ecx = Pop(c);  // 0012B5F9 pop ecx
    return Ret(c);  // 0012B5FA ret
loc_0012B5FB:
    Push(c, 0x3873520Au);  // 0012B5FB push 0x3873520A
    c.ecx = c.eax;  // 0012B600 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B607);  // 0012B602 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0012B609 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0012B611 jz 0x0012B617
        c.eax = R32(c.eax);  // 0012B613 mov eax, [eax]
        goto loc_0012B621;  // 0012B615 jmp 0x0012B621
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012B617 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0012B61D mov eax, [esp+0x04]
loc_0012B621:
    W32(c.esp + 0x4u, c.eax);  // 0012B621 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012B625 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf_a1_r30(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012B62E lahf
    if (EvenParity_a1_r30(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012B632 jnp 0x0012B647
        c.eax = 0x1u;  // 0012B634 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0012B63B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012B63F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B642 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B644 pop esi
        c.ecx = Pop(c);  // 0012B645 pop ecx
        return Ret(c);  // 0012B646 ret
    }
    c.eax = 0u;  // 0012B647 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0012B64B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012B64F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B652 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B654 pop esi
    c.ecx = Pop(c);  // 0012B655 pop ecx
    return Ret(c);  // 0012B656 ret
}

// ScrField_Default_5F01D656 (0012B6F0): adds key 0x5F01D656 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_5F01D656(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B6F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B6F4 push esi
    Push(c, c.eax);  // 0012B6F5 push eax
    CallAt(c, 0x0011DB20, 0x0012B6FB);  // 0012B6F6 call 0x0011DB20
    c.esi = c.eax;  // 0012B6FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B6FD add esp, 0x04
    if (c.esi == 0) {  // 0012B702 jnz 0x0012B709
        c.esi = 0x922E94u;  // 0012B704 mov esi, 0x922E94
    }
    Push(c, 0x5F01D656u);  // 0012B709 push 0x5F01D656
    c.ecx = c.esi;  // 0012B70E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B715);  // 0012B710 call 0x0011DB70
    if (c.eax == 0) {  // 0012B717 jnz 0x0012B72B
        c.eax = R32(0x922EC0u);  // 0012B719 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012B71E push eax
        Push(c, 0x5F01D656u);  // 0012B71F push 0x5F01D656
        c.ecx = c.esi;  // 0012B724 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B72B);  // 0012B726 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B72B pop esi
    return Ret(c);  // 0012B72C ret
}

// ScrField_IsSet_5F01D656 (0012B730): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x5F01D656 there holds a defined value
void ScrField_IsSet_5F01D656(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B730 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B731 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B735 push esi
    CallAt(c, R32(0x922214u), 0x0012B73C);  // 0012B736 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B73C add esp, 0x04
    if (c.eax != 0) {  // 0012B741 jz 0x0012B750
        Push(c, c.esi);  // 0012B743 push esi
        CallAt(c, 0x0011DB20, 0x0012B749);  // 0012B744 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B749 add esp, 0x04
        if (c.eax != 0) goto loc_0012B759;  // 0012B74E jnz 0x0012B759
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B750 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B754 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B757 pop esi
    return Ret(c);  // 0012B758 ret
loc_0012B759:
    Push(c, 0x5F01D656u);  // 0012B759 push 0x5F01D656
    c.ecx = c.eax;  // 0012B75E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B765);  // 0012B760 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012B767 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012B76D jz 0x0012B77E
        c.eax = R32(c.eax);  // 0012B76F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012B773 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B777 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B77A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B77C pop esi
        return Ret(c);  // 0012B77D ret
    }
    c.eax = c.ecx;  // 0012B77E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012B782 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B786 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B789 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B78B pop esi
    return Ret(c);  // 0012B78C ret
}

// ScrField_Default_C3F4BDFC (0012B790): adds key 0xC3F4BDFC to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_C3F4BDFC(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B790 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B794 push esi
    Push(c, c.eax);  // 0012B795 push eax
    CallAt(c, 0x0011DB20, 0x0012B79B);  // 0012B796 call 0x0011DB20
    c.esi = c.eax;  // 0012B79B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B79D add esp, 0x04
    if (c.esi == 0) {  // 0012B7A2 jnz 0x0012B7A9
        c.esi = 0x922E94u;  // 0012B7A4 mov esi, 0x922E94
    }
    Push(c, 0xC3F4BDFCu);  // 0012B7A9 push 0xC3F4BDFC
    c.ecx = c.esi;  // 0012B7AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B7B5);  // 0012B7B0 call 0x0011DB70
    if (c.eax == 0) {  // 0012B7B7 jnz 0x0012B7C6
        Push(c, c.eax);  // 0012B7B9 push eax
        Push(c, 0xC3F4BDFCu);  // 0012B7BA push 0xC3F4BDFC
        c.ecx = c.esi;  // 0012B7BF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B7C6);  // 0012B7C1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B7C6 pop esi
    return Ret(c);  // 0012B7C7 ret
}

// ScrField_IsSet_C3F4BDFC (0012B7D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xC3F4BDFC there holds a defined value
void ScrField_IsSet_C3F4BDFC(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B7D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B7D1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B7D5 push esi
    CallAt(c, R32(0x922214u), 0x0012B7DC);  // 0012B7D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B7DC add esp, 0x04
    if (c.eax != 0) {  // 0012B7E1 jz 0x0012B7F0
        Push(c, c.esi);  // 0012B7E3 push esi
        CallAt(c, 0x0011DB20, 0x0012B7E9);  // 0012B7E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B7E9 add esp, 0x04
        if (c.eax != 0) goto loc_0012B7F9;  // 0012B7EE jnz 0x0012B7F9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B7F0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B7F4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B7F7 pop esi
    return Ret(c);  // 0012B7F8 ret
loc_0012B7F9:
    Push(c, 0xC3F4BDFCu);  // 0012B7F9 push 0xC3F4BDFC
    c.ecx = c.eax;  // 0012B7FE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B805);  // 0012B800 call 0x0011DB70
    if (c.eax != 0) {  // 0012B807 jz 0x0012B81B
        c.eax = R32(c.eax);  // 0012B809 mov eax, [eax]
        ua = c.eax; ub = 0xFEFEFEFEu;
        c.eax = R32(c.esp + 0x8u);  // 0012B810 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B814 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B817 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B819 pop esi
        return Ret(c);  // 0012B81A ret
    }
    c.eax = 0u;  // 0012B81B xor eax, eax
    ua = c.eax; ub = 0xFEFEFEFEu;
    c.eax = R32(c.esp + 0x8u);  // 0012B822 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B826 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B829 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B82B pop esi
    return Ret(c);  // 0012B82C ret
}

// ScrField_Default_8473DD9D (0012B830): adds key 0x8473DD9D to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_8473DD9D(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B830 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B834 push esi
    Push(c, c.eax);  // 0012B835 push eax
    CallAt(c, 0x0011DB20, 0x0012B83B);  // 0012B836 call 0x0011DB20
    c.esi = c.eax;  // 0012B83B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B83D add esp, 0x04
    if (c.esi == 0) {  // 0012B842 jnz 0x0012B849
        c.esi = 0x922E94u;  // 0012B844 mov esi, 0x922E94
    }
    Push(c, 0x8473DD9Du);  // 0012B849 push 0x8473DD9D
    c.ecx = c.esi;  // 0012B84E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B855);  // 0012B850 call 0x0011DB70
    if (c.eax == 0) {  // 0012B857 jnz 0x0012B86B
        c.eax = R32(0x922EC0u);  // 0012B859 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012B85E push eax
        Push(c, 0x8473DD9Du);  // 0012B85F push 0x8473DD9D
        c.ecx = c.esi;  // 0012B864 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B86B);  // 0012B866 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B86B pop esi
    return Ret(c);  // 0012B86C ret
}

// ScrField_Default_B8826C68 (0012B8D0): adds key 0xB8826C68 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_B8826C68(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B8D0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B8D4 push esi
    Push(c, c.eax);  // 0012B8D5 push eax
    CallAt(c, 0x0011DB20, 0x0012B8DB);  // 0012B8D6 call 0x0011DB20
    c.esi = c.eax;  // 0012B8DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B8DD add esp, 0x04
    if (c.esi == 0) {  // 0012B8E2 jnz 0x0012B8E9
        c.esi = 0x922E94u;  // 0012B8E4 mov esi, 0x922E94
    }
    Push(c, 0xB8826C68u);  // 0012B8E9 push 0xB8826C68
    c.ecx = c.esi;  // 0012B8EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B8F5);  // 0012B8F0 call 0x0011DB70
    if (c.eax == 0) {  // 0012B8F7 jnz 0x0012B90B
        c.eax = R32(0x922EC0u);  // 0012B8F9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012B8FE push eax
        Push(c, 0xB8826C68u);  // 0012B8FF push 0xB8826C68
        c.ecx = c.esi;  // 0012B904 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B90B);  // 0012B906 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B90B pop esi
    return Ret(c);  // 0012B90C ret
}

// ScrField_IsSet_B8826C68 (0012B910): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB8826C68 there holds a defined value
void ScrField_IsSet_B8826C68(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B910 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B911 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B915 push esi
    CallAt(c, R32(0x922214u), 0x0012B91C);  // 0012B916 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B91C add esp, 0x04
    if (c.eax != 0) {  // 0012B921 jz 0x0012B930
        Push(c, c.esi);  // 0012B923 push esi
        CallAt(c, 0x0011DB20, 0x0012B929);  // 0012B924 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012B929 add esp, 0x04
        if (c.eax != 0) goto loc_0012B939;  // 0012B92E jnz 0x0012B939
    }
    c.eax = R32(c.esp + 0x8u);  // 0012B930 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012B934 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012B937 pop esi
    return Ret(c);  // 0012B938 ret
loc_0012B939:
    Push(c, 0xB8826C68u);  // 0012B939 push 0xB8826C68
    c.ecx = c.eax;  // 0012B93E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012B945);  // 0012B940 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012B947 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012B94D jz 0x0012B95E
        c.eax = R32(c.eax);  // 0012B94F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012B953 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B957 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B95A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012B95C pop esi
        return Ret(c);  // 0012B95D ret
    }
    c.eax = c.ecx;  // 0012B95E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012B962 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012B966 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012B969 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012B96B pop esi
    return Ret(c);  // 0012B96C ret
}

// ScrField_Default_5903940 (0012B9B0): adds key 0x5903940 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_5903940(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012B9B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012B9B4 push esi
    Push(c, c.eax);  // 0012B9B5 push eax
    CallAt(c, 0x0011DB20, 0x0012B9BB);  // 0012B9B6 call 0x0011DB20
    c.esi = c.eax;  // 0012B9BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B9BD add esp, 0x04
    if (c.esi == 0) {  // 0012B9C2 jnz 0x0012B9C9
        c.esi = 0x922E94u;  // 0012B9C4 mov esi, 0x922E94
    }
    Push(c, 0x5903940u);  // 0012B9C9 push 0x5903940
    c.ecx = c.esi;  // 0012B9CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B9D5);  // 0012B9D0 call 0x0011DB70
    if (c.eax == 0) {  // 0012B9D7 jnz 0x0012B9EB
        c.eax = R32(0x922EC0u);  // 0012B9D9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012B9DE push eax
        Push(c, 0x5903940u);  // 0012B9DF push 0x5903940
        c.ecx = c.esi;  // 0012B9E4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B9EB);  // 0012B9E6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B9EB pop esi
    return Ret(c);  // 0012B9EC ret
}

// ScrField_IsSet_5903940 (0012B9F0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x5903940 there holds a defined value
void ScrField_IsSet_5903940(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012B9F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012B9F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012B9F5 push esi
    CallAt(c, R32(0x922214u), 0x0012B9FC);  // 0012B9F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012B9FC add esp, 0x04
    if (c.eax != 0) {  // 0012BA01 jz 0x0012BA10
        Push(c, c.esi);  // 0012BA03 push esi
        CallAt(c, 0x0011DB20, 0x0012BA09);  // 0012BA04 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BA09 add esp, 0x04
        if (c.eax != 0) goto loc_0012BA19;  // 0012BA0E jnz 0x0012BA19
    }
    c.eax = R32(c.esp + 0x8u);  // 0012BA10 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012BA14 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BA17 pop esi
    return Ret(c);  // 0012BA18 ret
loc_0012BA19:
    Push(c, 0x5903940u);  // 0012BA19 push 0x5903940
    c.ecx = c.eax;  // 0012BA1E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BA25);  // 0012BA20 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012BA27 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012BA2D jz 0x0012BA3E
        c.eax = R32(c.eax);  // 0012BA2F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012BA33 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BA37 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BA3A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012BA3C pop esi
        return Ret(c);  // 0012BA3D ret
    }
    c.eax = c.ecx;  // 0012BA3E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012BA42 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BA46 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BA49 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BA4B pop esi
    return Ret(c);  // 0012BA4C ret
}

// ScrField_Default_B31E91B0 (0012BA50): adds key 0xB31E91B0 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_B31E91B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012BA50 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012BA54 push esi
    Push(c, c.eax);  // 0012BA55 push eax
    CallAt(c, 0x0011DB20, 0x0012BA5B);  // 0012BA56 call 0x0011DB20
    c.esi = c.eax;  // 0012BA5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012BA5D add esp, 0x04
    if (c.esi == 0) {  // 0012BA62 jnz 0x0012BA69
        c.esi = 0x922E94u;  // 0012BA64 mov esi, 0x922E94
    }
    Push(c, 0xB31E91B0u);  // 0012BA69 push 0xB31E91B0
    c.ecx = c.esi;  // 0012BA6E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012BA75);  // 0012BA70 call 0x0011DB70
    if (c.eax == 0) {  // 0012BA77 jnz 0x0012BA8B
        c.eax = R32(0x922EC0u);  // 0012BA79 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012BA7E push eax
        Push(c, 0xB31E91B0u);  // 0012BA7F push 0xB31E91B0
        c.ecx = c.esi;  // 0012BA84 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012BA8B);  // 0012BA86 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012BA8B pop esi
    return Ret(c);  // 0012BA8C ret
}

// ScrField_IsSet_B31E91B0 (0012BA90): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB31E91B0 there holds a defined value
void ScrField_IsSet_B31E91B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012BA90 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012BA91 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012BA95 push esi
    CallAt(c, R32(0x922214u), 0x0012BA9C);  // 0012BA96 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BA9C add esp, 0x04
    if (c.eax != 0) {  // 0012BAA1 jz 0x0012BAB0
        Push(c, c.esi);  // 0012BAA3 push esi
        CallAt(c, 0x0011DB20, 0x0012BAA9);  // 0012BAA4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BAA9 add esp, 0x04
        if (c.eax != 0) goto loc_0012BAB9;  // 0012BAAE jnz 0x0012BAB9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012BAB0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012BAB4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BAB7 pop esi
    return Ret(c);  // 0012BAB8 ret
loc_0012BAB9:
    Push(c, 0xB31E91B0u);  // 0012BAB9 push 0xB31E91B0
    c.ecx = c.eax;  // 0012BABE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BAC5);  // 0012BAC0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012BAC7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012BACD jz 0x0012BADE
        c.eax = R32(c.eax);  // 0012BACF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012BAD3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BAD7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BADA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012BADC pop esi
        return Ret(c);  // 0012BADD ret
    }
    c.eax = c.ecx;  // 0012BADE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012BAE2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BAE6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BAE9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BAEB pop esi
    return Ret(c);  // 0012BAEC ret
}

// ScrField_IsSet_5D2529A (0012BB20): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x5D2529A there holds a defined value
void ScrField_IsSet_5D2529A(X86Context& c) {
    Push(c, c.ecx);  // 0012BB20 push ecx
    Push(c, c.esi);  // 0012BB21 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012BB22 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012BB26 push esi
    CallAt(c, R32(0x922214u), 0x0012BB2D);  // 0012BB27 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BB2D add esp, 0x04
    if (c.eax != 0) {  // 0012BB32 jz 0x0012BB41
        Push(c, c.esi);  // 0012BB34 push esi
        CallAt(c, 0x0011DB20, 0x0012BB3A);  // 0012BB35 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BB3A add esp, 0x04
        if (c.eax != 0) goto loc_0012BB4B;  // 0012BB3F jnz 0x0012BB4B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012BB41 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012BB45 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BB48 pop esi
    c.ecx = Pop(c);  // 0012BB49 pop ecx
    return Ret(c);  // 0012BB4A ret
loc_0012BB4B:
    Push(c, 0x5D2529Au);  // 0012BB4B push 0x5D2529A
    c.ecx = c.esp + 0x8u;  // 0012BB50 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012BB54 push ecx
    c.ecx = c.eax;  // 0012BB55 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012BB5C);  // 0012BB57 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012BB5C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012BB5E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012BB64 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012BB67 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012BB6B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012BB72);  // 0012BB6D call 0x0011D640
    c.eax = c.esi;  // 0012BB72 mov eax, esi
    c.esi = Pop(c);  // 0012BB74 pop esi
    c.ecx = Pop(c);  // 0012BB75 pop ecx
    return Ret(c);  // 0012BB76 ret
}

// ScrField_Slot_CC2BACA1 (0012BC60): the slot of key 0xCC2BACA1 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_CC2BACA1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012BC60 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012BC64 push eax
    CallAt(c, 0x0011DB20, 0x0012BC6A);  // 0012BC65 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012BC6A add esp, 0x04
    if (c.eax == 0) {  // 0012BC6F jnz 0x0012BC76
        c.eax = 0x922E94u;  // 0012BC71 mov eax, 0x922E94
    }
    Push(c, 0xCC2BACA1u);  // 0012BC76 push 0xCC2BACA1
    c.ecx = c.eax;  // 0012BC7B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012BC82);  // 0012BC7D call 0x00458DA0
    return Ret(c);  // 0012BC82 ret
}

// ScrField_IsSet_CC2BACA1 (0012BC90): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xCC2BACA1 there holds a defined value
void ScrField_IsSet_CC2BACA1(X86Context& c) {
    Push(c, c.ecx);  // 0012BC90 push ecx
    Push(c, c.esi);  // 0012BC91 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012BC92 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012BC96 push esi
    CallAt(c, R32(0x922214u), 0x0012BC9D);  // 0012BC97 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BC9D add esp, 0x04
    if (c.eax != 0) {  // 0012BCA2 jz 0x0012BCB1
        Push(c, c.esi);  // 0012BCA4 push esi
        CallAt(c, 0x0011DB20, 0x0012BCAA);  // 0012BCA5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BCAA add esp, 0x04
        if (c.eax != 0) goto loc_0012BCBB;  // 0012BCAF jnz 0x0012BCBB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012BCB1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012BCB5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BCB8 pop esi
    c.ecx = Pop(c);  // 0012BCB9 pop ecx
    return Ret(c);  // 0012BCBA ret
loc_0012BCBB:
    Push(c, 0xCC2BACA1u);  // 0012BCBB push 0xCC2BACA1
    c.ecx = c.esp + 0x8u;  // 0012BCC0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012BCC4 push ecx
    c.ecx = c.eax;  // 0012BCC5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012BCCC);  // 0012BCC7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012BCCC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012BCCE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012BCD4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012BCD7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012BCDB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012BCE2);  // 0012BCDD call 0x0011D640
    c.eax = c.esi;  // 0012BCE2 mov eax, esi
    c.esi = Pop(c);  // 0012BCE4 pop esi
    c.ecx = Pop(c);  // 0012BCE5 pop ecx
    return Ret(c);  // 0012BCE6 ret
}

// ScrField_IsSet_E2E8D8A5 (0012BD50): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE2E8D8A5 there holds a defined value
void ScrField_IsSet_E2E8D8A5(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 0012BD50 sub esp, 0x0C
    Push(c, c.esi);  // 0012BD53 push esi
    c.esi = R32(c.esp + 0x18u);  // 0012BD54 mov esi, [esp+0x18]
    Push(c, c.esi);  // 0012BD58 push esi
    CallAt(c, R32(0x922214u), 0x0012BD5F);  // 0012BD59 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BD5F add esp, 0x04
    if (c.eax != 0) {  // 0012BD64 jz 0x0012BD73
        Push(c, c.esi);  // 0012BD66 push esi
        CallAt(c, 0x0011DB20, 0x0012BD6C);  // 0012BD67 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BD6C add esp, 0x04
        if (c.eax != 0) goto loc_0012BD7F;  // 0012BD71 jnz 0x0012BD7F
    }
    c.eax = R32(c.esp + 0x14u);  // 0012BD73 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 0012BD77 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BD7A pop esi
    c.esp = c.esp + 0xCu;  // 0012BD7B add esp, 0x0C
    return Ret(c);  // 0012BD7E ret
loc_0012BD7F:
    Push(c, 0xE2E8D8A5u);  // 0012BD7F push 0xE2E8D8A5
    c.ecx = c.eax;  // 0012BD84 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BD8B);  // 0012BD86 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EB8u));  // 0012BD8D movss xmm0, dword ptr [0x00922EB8]
    if (ua != 0) {  // 0012BD95 jz 0x0012BDC1
        c.eax = R32(c.eax);  // 0012BD97 mov eax, [eax]
        c.ecx = R32(c.eax);  // 0012BD99 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 0012BD9B mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0012BD9E mov eax, [eax+0x08]
        W32(c.esp + 0x4u, c.ecx);  // 0012BDA1 mov [esp+0x04], ecx
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012BDA5 movss xmm1, dword ptr [esp+0x04]
        W32(c.esp + 0x8u, c.edx);  // 0012BDAB mov [esp+0x08], edx
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 0012BDAF movss xmm2, dword ptr [esp+0x08]
        W32(c.esp + 0xCu, c.eax);  // 0012BDB5 mov [esp+0x0C], eax
        LoadSS(c, 3, R32(c.esp + 0xCu));  // 0012BDB9 movss xmm3, dword ptr [esp+0x0C]
        goto loc_0012BDCA;  // 0012BDBF jmp 0x0012BDCA
    }
    c.xmm[1] = c.xmm[0];  // 0012BDC1 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0012BDC4 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0012BDC7 movaps xmm3, xmm0
loc_0012BDCA:
    SetHigh8(c.eax, LahfOf_a1_r30(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012BDCD lahf
    if (EvenParity_a1_r30(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012BDF7;  // 0012BDD1 jp 0x0012BDF7
    SetHigh8(c.eax, LahfOf_a1_r30(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0012BDD6 lahf
    if (EvenParity_a1_r30(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012BDF7;  // 0012BDDA jp 0x0012BDF7
    SetHigh8(c.eax, LahfOf_a1_r30(c.xmm[3].f[0], c.xmm[0].f[0]));  // 0012BDDF lahf
    if (EvenParity_a1_r30(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012BDF7;  // 0012BDE3 jp 0x0012BDF7
    c.eax = 0u;  // 0012BDE5 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012BDE9 mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012BDED setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BDF0 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BDF2 pop esi
    c.esp = c.esp + 0xCu;  // 0012BDF3 add esp, 0x0C
    return Ret(c);  // 0012BDF6 ret
loc_0012BDF7:
    c.eax = 0x1u;  // 0012BDF7 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x14u);  // 0012BDFE mov eax, [esp+0x14]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012BE02 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BE05 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BE07 pop esi
    c.esp = c.esp + 0xCu;  // 0012BE08 add esp, 0x0C
    return Ret(c);  // 0012BE0B ret
}

// ScrField_IsSet_380A75C4 (0012BE50): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x380A75C4 there holds a defined value
void ScrField_IsSet_380A75C4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012BE50 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012BE51 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012BE55 push esi
    CallAt(c, R32(0x922214u), 0x0012BE5C);  // 0012BE56 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BE5C add esp, 0x04
    if (c.eax != 0) {  // 0012BE61 jz 0x0012BE70
        Push(c, c.esi);  // 0012BE63 push esi
        CallAt(c, 0x0011DB20, 0x0012BE69);  // 0012BE64 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BE69 add esp, 0x04
        if (c.eax != 0) goto loc_0012BE79;  // 0012BE6E jnz 0x0012BE79
    }
    c.eax = R32(c.esp + 0x8u);  // 0012BE70 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012BE74 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BE77 pop esi
    return Ret(c);  // 0012BE78 ret
loc_0012BE79:
    Push(c, 0x380A75C4u);  // 0012BE79 push 0x380A75C4
    c.ecx = c.eax;  // 0012BE7E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BE85);  // 0012BE80 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012BE87 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012BE8D jz 0x0012BE9E
        c.eax = R32(c.eax);  // 0012BE8F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012BE93 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BE97 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BE9A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012BE9C pop esi
        return Ret(c);  // 0012BE9D ret
    }
    c.eax = c.ecx;  // 0012BE9E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012BEA2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BEA6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BEA9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BEAB pop esi
    return Ret(c);  // 0012BEAC ret
}

// ScrField_Default_C0F54BD2 (0012BEB0): adds key 0xC0F54BD2 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_C0F54BD2(X86Context& c) {
    Push(c, c.ecx);  // 0012BEB0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012BEB1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012BEB5 push esi
    Push(c, c.eax);  // 0012BEB6 push eax
    CallAt(c, 0x0011DB20, 0x0012BEBC);  // 0012BEB7 call 0x0011DB20
    c.esi = c.eax;  // 0012BEBC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012BEBE add esp, 0x04
    if (c.esi == 0) {  // 0012BEC3 jnz 0x0012BECA
        c.esi = 0x922E94u;  // 0012BEC5 mov esi, 0x922E94
    }
    Push(c, 0xC0F54BD2u);  // 0012BECA push 0xC0F54BD2
    c.ecx = c.esi;  // 0012BECF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012BED6);  // 0012BED1 call 0x0011DB70
    if (c.eax == 0) {  // 0012BED8 jnz 0x0012BEF5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012BEDA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012BEE0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012BEE4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012BEE8 push edx
        Push(c, 0xC0F54BD2u);  // 0012BEE9 push 0xC0F54BD2
        c.ecx = c.esi;  // 0012BEEE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012BEF5);  // 0012BEF0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012BEF5 pop esi
    c.ecx = Pop(c);  // 0012BEF6 pop ecx
    return Ret(c);  // 0012BEF7 ret
}

// ScrField_IsSet_C0F54BD2 (0012BF00): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xC0F54BD2 there holds a defined value
void ScrField_IsSet_C0F54BD2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012BF00 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012BF01 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012BF05 push esi
    CallAt(c, R32(0x922214u), 0x0012BF0C);  // 0012BF06 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BF0C add esp, 0x04
    if (c.eax != 0) {  // 0012BF11 jz 0x0012BF20
        Push(c, c.esi);  // 0012BF13 push esi
        CallAt(c, 0x0011DB20, 0x0012BF19);  // 0012BF14 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BF19 add esp, 0x04
        if (c.eax != 0) goto loc_0012BF29;  // 0012BF1E jnz 0x0012BF29
    }
    c.eax = R32(c.esp + 0x8u);  // 0012BF20 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012BF24 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BF27 pop esi
    return Ret(c);  // 0012BF28 ret
loc_0012BF29:
    Push(c, 0xC0F54BD2u);  // 0012BF29 push 0xC0F54BD2
    c.ecx = c.eax;  // 0012BF2E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BF35);  // 0012BF30 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012BF37 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012BF3D jz 0x0012BF4E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012BF3F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012BF43 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BF47 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BF4A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012BF4C pop esi
        return Ret(c);  // 0012BF4D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012BF4E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012BF52 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BF56 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BF59 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012BF5B pop esi
    return Ret(c);  // 0012BF5C ret
}

// ScrField_Default_DDFA2C42 (0012BF60): adds key 0xDDFA2C42 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_DDFA2C42(X86Context& c) {
    Push(c, c.ecx);  // 0012BF60 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012BF61 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012BF65 push esi
    Push(c, c.eax);  // 0012BF66 push eax
    CallAt(c, 0x0011DB20, 0x0012BF6C);  // 0012BF67 call 0x0011DB20
    c.esi = c.eax;  // 0012BF6C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012BF6E add esp, 0x04
    if (c.esi == 0) {  // 0012BF73 jnz 0x0012BF7A
        c.esi = 0x922E94u;  // 0012BF75 mov esi, 0x922E94
    }
    Push(c, 0xDDFA2C42u);  // 0012BF7A push 0xDDFA2C42
    c.ecx = c.esi;  // 0012BF7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012BF86);  // 0012BF81 call 0x0011DB70
    if (c.eax == 0) {  // 0012BF88 jnz 0x0012BFA5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012BF8A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012BF90 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012BF94 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012BF98 push edx
        Push(c, 0xDDFA2C42u);  // 0012BF99 push 0xDDFA2C42
        c.ecx = c.esi;  // 0012BF9E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012BFA5);  // 0012BFA0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012BFA5 pop esi
    c.ecx = Pop(c);  // 0012BFA6 pop ecx
    return Ret(c);  // 0012BFA7 ret
}

// ScrField_IsSet_DDFA2C42 (0012BFB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xDDFA2C42 there holds a defined value
void ScrField_IsSet_DDFA2C42(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012BFB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012BFB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012BFB5 push esi
    CallAt(c, R32(0x922214u), 0x0012BFBC);  // 0012BFB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012BFBC add esp, 0x04
    if (c.eax != 0) {  // 0012BFC1 jz 0x0012BFD0
        Push(c, c.esi);  // 0012BFC3 push esi
        CallAt(c, 0x0011DB20, 0x0012BFC9);  // 0012BFC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012BFC9 add esp, 0x04
        if (c.eax != 0) goto loc_0012BFD9;  // 0012BFCE jnz 0x0012BFD9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012BFD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012BFD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012BFD7 pop esi
    return Ret(c);  // 0012BFD8 ret
loc_0012BFD9:
    Push(c, 0xDDFA2C42u);  // 0012BFD9 push 0xDDFA2C42
    c.ecx = c.eax;  // 0012BFDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012BFE5);  // 0012BFE0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012BFE7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012BFED jz 0x0012BFFE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012BFEF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012BFF3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012BFF7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012BFFA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012BFFC pop esi
        return Ret(c);  // 0012BFFD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012BFFE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012C002 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C006 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C009 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C00B pop esi
    return Ret(c);  // 0012C00C ret
}

// ScrField_IsSet_B873524F (0012C060): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB873524F there holds a defined value
void ScrField_IsSet_B873524F(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0012C060 push ecx
    Push(c, c.esi);  // 0012C061 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012C062 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012C066 push esi
    CallAt(c, R32(0x922214u), 0x0012C06D);  // 0012C067 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C06D add esp, 0x04
    if (c.eax != 0) {  // 0012C072 jz 0x0012C081
        Push(c, c.esi);  // 0012C074 push esi
        CallAt(c, 0x0011DB20, 0x0012C07A);  // 0012C075 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C07A add esp, 0x04
        if (c.eax != 0) goto loc_0012C08B;  // 0012C07F jnz 0x0012C08B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012C081 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012C085 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C088 pop esi
    c.ecx = Pop(c);  // 0012C089 pop ecx
    return Ret(c);  // 0012C08A ret
loc_0012C08B:
    Push(c, 0xB873524Fu);  // 0012C08B push 0xB873524F
    c.ecx = c.eax;  // 0012C090 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C097);  // 0012C092 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0012C099 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0012C0A1 jz 0x0012C0A7
        c.eax = R32(c.eax);  // 0012C0A3 mov eax, [eax]
        goto loc_0012C0B1;  // 0012C0A5 jmp 0x0012C0B1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012C0A7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0012C0AD mov eax, [esp+0x04]
loc_0012C0B1:
    W32(c.esp + 0x4u, c.eax);  // 0012C0B1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012C0B5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf_a1_r30(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012C0BE lahf
    if (EvenParity_a1_r30(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012C0C2 jnp 0x0012C0D7
        c.eax = 0x1u;  // 0012C0C4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0012C0CB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012C0CF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C0D2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C0D4 pop esi
        c.ecx = Pop(c);  // 0012C0D5 pop ecx
        return Ret(c);  // 0012C0D6 ret
    }
    c.eax = 0u;  // 0012C0D7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0012C0DB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012C0DF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C0E2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C0E4 pop esi
    c.ecx = Pop(c);  // 0012C0E5 pop ecx
    return Ret(c);  // 0012C0E6 ret
}

// ScrField_Default_9AEC9C1A (0012C0F0): adds key 0x9AEC9C1A to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_9AEC9C1A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C0F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012C0F4 push esi
    Push(c, c.eax);  // 0012C0F5 push eax
    CallAt(c, 0x0011DB20, 0x0012C0FB);  // 0012C0F6 call 0x0011DB20
    c.esi = c.eax;  // 0012C0FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C0FD add esp, 0x04
    if (c.esi == 0) {  // 0012C102 jnz 0x0012C109
        c.esi = 0x922E94u;  // 0012C104 mov esi, 0x922E94
    }
    Push(c, 0x9AEC9C1Au);  // 0012C109 push 0x9AEC9C1A
    c.ecx = c.esi;  // 0012C10E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C115);  // 0012C110 call 0x0011DB70
    if (c.eax == 0) {  // 0012C117 jnz 0x0012C12B
        c.eax = R32(0x922EC0u);  // 0012C119 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012C11E push eax
        Push(c, 0x9AEC9C1Au);  // 0012C11F push 0x9AEC9C1A
        c.ecx = c.esi;  // 0012C124 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C12B);  // 0012C126 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C12B pop esi
    return Ret(c);  // 0012C12C ret
}

// ScrField_IsSet_9AEC9C1A (0012C130): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x9AEC9C1A there holds a defined value
void ScrField_IsSet_9AEC9C1A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C130 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C131 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C135 push esi
    CallAt(c, R32(0x922214u), 0x0012C13C);  // 0012C136 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C13C add esp, 0x04
    if (c.eax != 0) {  // 0012C141 jz 0x0012C150
        Push(c, c.esi);  // 0012C143 push esi
        CallAt(c, 0x0011DB20, 0x0012C149);  // 0012C144 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C149 add esp, 0x04
        if (c.eax != 0) goto loc_0012C159;  // 0012C14E jnz 0x0012C159
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C150 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C154 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C157 pop esi
    return Ret(c);  // 0012C158 ret
loc_0012C159:
    Push(c, 0x9AEC9C1Au);  // 0012C159 push 0x9AEC9C1A
    c.ecx = c.eax;  // 0012C15E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C165);  // 0012C160 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012C167 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012C16D jz 0x0012C17E
        c.eax = R32(c.eax);  // 0012C16F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012C173 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C177 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C17A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C17C pop esi
        return Ret(c);  // 0012C17D ret
    }
    c.eax = c.ecx;  // 0012C17E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012C182 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C186 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C189 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C18B pop esi
    return Ret(c);  // 0012C18C ret
}

// ScrField_Default_EDC6DDD3 (0012C270): adds key 0xEDC6DDD3 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with -1 when missing
void ScrField_Default_EDC6DDD3(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C270 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012C274 push esi
    Push(c, c.eax);  // 0012C275 push eax
    CallAt(c, 0x0011DB20, 0x0012C27B);  // 0012C276 call 0x0011DB20
    c.esi = c.eax;  // 0012C27B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C27D add esp, 0x04
    if (c.esi == 0) {  // 0012C282 jnz 0x0012C289
        c.esi = 0x922E94u;  // 0012C284 mov esi, 0x922E94
    }
    Push(c, 0xEDC6DDD3u);  // 0012C289 push 0xEDC6DDD3
    c.ecx = c.esi;  // 0012C28E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C295);  // 0012C290 call 0x0011DB70
    if (c.eax == 0) {  // 0012C297 jnz 0x0012C2A7
        Push(c, 0xFFFFFFFFu);  // 0012C299 push 0xFFFFFFFF
        Push(c, 0xEDC6DDD3u);  // 0012C29B push 0xEDC6DDD3
        c.ecx = c.esi;  // 0012C2A0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C2A7);  // 0012C2A2 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C2A7 pop esi
    return Ret(c);  // 0012C2A8 ret
}

// ScrField_IsSet_EDC6DDD3 (0012C2B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xEDC6DDD3 there holds a defined value
void ScrField_IsSet_EDC6DDD3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C2B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C2B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C2B5 push esi
    CallAt(c, R32(0x922214u), 0x0012C2BC);  // 0012C2B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C2BC add esp, 0x04
    if (c.eax != 0) {  // 0012C2C1 jz 0x0012C2D0
        Push(c, c.esi);  // 0012C2C3 push esi
        CallAt(c, 0x0011DB20, 0x0012C2C9);  // 0012C2C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C2C9 add esp, 0x04
        if (c.eax != 0) goto loc_0012C2D9;  // 0012C2CE jnz 0x0012C2D9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C2D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C2D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C2D7 pop esi
    return Ret(c);  // 0012C2D8 ret
loc_0012C2D9:
    Push(c, 0xEDC6DDD3u);  // 0012C2D9 push 0xEDC6DDD3
    c.ecx = c.eax;  // 0012C2DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C2E5);  // 0012C2E0 call 0x0011DB70
    if (c.eax != 0) {  // 0012C2E7 jz 0x0012C2F9
        c.eax = R32(c.eax);  // 0012C2E9 mov eax, [eax]
        ua = c.eax; ub = 0xFFFFFFFFu;
        c.eax = R32(c.esp + 0x8u);  // 0012C2EE mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C2F2 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C2F5 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C2F7 pop esi
        return Ret(c);  // 0012C2F8 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0012C2F9 or eax, 0xFFFFFFFF
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.eax = R32(c.esp + 0x8u);  // 0012C2FF mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C303 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C306 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C308 pop esi
    return Ret(c);  // 0012C309 ret
}

// ScrField_Default_AA3CDDDE (0012C310): adds key 0xAA3CDDDE to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_AA3CDDDE(X86Context& c) {
    Push(c, c.ecx);  // 0012C310 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C311 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C315 push esi
    Push(c, c.eax);  // 0012C316 push eax
    CallAt(c, 0x0011DB20, 0x0012C31C);  // 0012C317 call 0x0011DB20
    c.esi = c.eax;  // 0012C31C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C31E add esp, 0x04
    if (c.esi == 0) {  // 0012C323 jnz 0x0012C32A
        c.esi = 0x922E94u;  // 0012C325 mov esi, 0x922E94
    }
    Push(c, 0xAA3CDDDEu);  // 0012C32A push 0xAA3CDDDE
    c.ecx = c.esi;  // 0012C32F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C336);  // 0012C331 call 0x0011DB70
    if (c.eax == 0) {  // 0012C338 jnz 0x0012C355
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012C33A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012C340 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012C344 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012C348 push edx
        Push(c, 0xAA3CDDDEu);  // 0012C349 push 0xAA3CDDDE
        c.ecx = c.esi;  // 0012C34E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C355);  // 0012C350 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C355 pop esi
    c.ecx = Pop(c);  // 0012C356 pop ecx
    return Ret(c);  // 0012C357 ret
}

// ScrField_IsSet_AA3CDDDE (0012C360): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xAA3CDDDE there holds a defined value
void ScrField_IsSet_AA3CDDDE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C360 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C361 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C365 push esi
    CallAt(c, R32(0x922214u), 0x0012C36C);  // 0012C366 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C36C add esp, 0x04
    if (c.eax != 0) {  // 0012C371 jz 0x0012C380
        Push(c, c.esi);  // 0012C373 push esi
        CallAt(c, 0x0011DB20, 0x0012C379);  // 0012C374 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C379 add esp, 0x04
        if (c.eax != 0) goto loc_0012C389;  // 0012C37E jnz 0x0012C389
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C380 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C384 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C387 pop esi
    return Ret(c);  // 0012C388 ret
loc_0012C389:
    Push(c, 0xAA3CDDDEu);  // 0012C389 push 0xAA3CDDDE
    c.ecx = c.eax;  // 0012C38E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C395);  // 0012C390 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012C397 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012C39D jz 0x0012C3AE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012C39F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012C3A3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C3A7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C3AA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C3AC pop esi
        return Ret(c);  // 0012C3AD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012C3AE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012C3B2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C3B6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C3B9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C3BB pop esi
    return Ret(c);  // 0012C3BC ret
}

// ScrField_Default_4C7E3571 (0012C3C0): adds key 0x4C7E3571 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_4C7E3571(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C3C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012C3C4 push esi
    Push(c, c.eax);  // 0012C3C5 push eax
    CallAt(c, 0x0011DB20, 0x0012C3CB);  // 0012C3C6 call 0x0011DB20
    c.esi = c.eax;  // 0012C3CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C3CD add esp, 0x04
    if (c.esi == 0) {  // 0012C3D2 jnz 0x0012C3D9
        c.esi = 0x922E94u;  // 0012C3D4 mov esi, 0x922E94
    }
    Push(c, 0x4C7E3571u);  // 0012C3D9 push 0x4C7E3571
    c.ecx = c.esi;  // 0012C3DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C3E5);  // 0012C3E0 call 0x0011DB70
    if (c.eax == 0) {  // 0012C3E7 jnz 0x0012C3FB
        c.eax = R32(0x922EC0u);  // 0012C3E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012C3EE push eax
        Push(c, 0x4C7E3571u);  // 0012C3EF push 0x4C7E3571
        c.ecx = c.esi;  // 0012C3F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C3FB);  // 0012C3F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C3FB pop esi
    return Ret(c);  // 0012C3FC ret
}

// ScrField_IsSet_4C7E3571 (0012C400): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x4C7E3571 there holds a defined value
void ScrField_IsSet_4C7E3571(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C400 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C401 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C405 push esi
    CallAt(c, R32(0x922214u), 0x0012C40C);  // 0012C406 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C40C add esp, 0x04
    if (c.eax != 0) {  // 0012C411 jz 0x0012C420
        Push(c, c.esi);  // 0012C413 push esi
        CallAt(c, 0x0011DB20, 0x0012C419);  // 0012C414 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C419 add esp, 0x04
        if (c.eax != 0) goto loc_0012C429;  // 0012C41E jnz 0x0012C429
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C420 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C424 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C427 pop esi
    return Ret(c);  // 0012C428 ret
loc_0012C429:
    Push(c, 0x4C7E3571u);  // 0012C429 push 0x4C7E3571
    c.ecx = c.eax;  // 0012C42E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C435);  // 0012C430 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012C437 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012C43D jz 0x0012C44E
        c.eax = R32(c.eax);  // 0012C43F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012C443 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C447 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C44A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C44C pop esi
        return Ret(c);  // 0012C44D ret
    }
    c.eax = c.ecx;  // 0012C44E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012C452 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C456 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C459 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C45B pop esi
    return Ret(c);  // 0012C45C ret
}

// ScrField_Default_916AA46C (0012C460): adds key 0x916AA46C to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_916AA46C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C460 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012C464 push esi
    Push(c, c.eax);  // 0012C465 push eax
    CallAt(c, 0x0011DB20, 0x0012C46B);  // 0012C466 call 0x0011DB20
    c.esi = c.eax;  // 0012C46B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C46D add esp, 0x04
    if (c.esi == 0) {  // 0012C472 jnz 0x0012C479
        c.esi = 0x922E94u;  // 0012C474 mov esi, 0x922E94
    }
    Push(c, 0x916AA46Cu);  // 0012C479 push 0x916AA46C
    c.ecx = c.esi;  // 0012C47E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C485);  // 0012C480 call 0x0011DB70
    if (c.eax == 0) {  // 0012C487 jnz 0x0012C49B
        c.eax = R32(0x922EC0u);  // 0012C489 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012C48E push eax
        Push(c, 0x916AA46Cu);  // 0012C48F push 0x916AA46C
        c.ecx = c.esi;  // 0012C494 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C49B);  // 0012C496 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C49B pop esi
    return Ret(c);  // 0012C49C ret
}

// ScrField_IsSet_916AA46C (0012C4A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x916AA46C there holds a defined value
void ScrField_IsSet_916AA46C(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C4A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C4A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C4A5 push esi
    CallAt(c, R32(0x922214u), 0x0012C4AC);  // 0012C4A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C4AC add esp, 0x04
    if (c.eax != 0) {  // 0012C4B1 jz 0x0012C4C0
        Push(c, c.esi);  // 0012C4B3 push esi
        CallAt(c, 0x0011DB20, 0x0012C4B9);  // 0012C4B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C4B9 add esp, 0x04
        if (c.eax != 0) goto loc_0012C4C9;  // 0012C4BE jnz 0x0012C4C9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C4C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C4C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C4C7 pop esi
    return Ret(c);  // 0012C4C8 ret
loc_0012C4C9:
    Push(c, 0x916AA46Cu);  // 0012C4C9 push 0x916AA46C
    c.ecx = c.eax;  // 0012C4CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C4D5);  // 0012C4D0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012C4D7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012C4DD jz 0x0012C4EE
        c.eax = R32(c.eax);  // 0012C4DF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012C4E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C4E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C4EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C4EC pop esi
        return Ret(c);  // 0012C4ED ret
    }
    c.eax = c.ecx;  // 0012C4EE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012C4F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C4F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C4F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C4FB pop esi
    return Ret(c);  // 0012C4FC ret
}

// ScrField_Default_7AB1FDF4 (0012C500): adds key 0x7AB1FDF4 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_7AB1FDF4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C500 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012C504 push esi
    Push(c, c.eax);  // 0012C505 push eax
    CallAt(c, 0x0011DB20, 0x0012C50B);  // 0012C506 call 0x0011DB20
    c.esi = c.eax;  // 0012C50B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C50D add esp, 0x04
    if (c.esi == 0) {  // 0012C512 jnz 0x0012C519
        c.esi = 0x922E94u;  // 0012C514 mov esi, 0x922E94
    }
    Push(c, 0x7AB1FDF4u);  // 0012C519 push 0x7AB1FDF4
    c.ecx = c.esi;  // 0012C51E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C525);  // 0012C520 call 0x0011DB70
    if (c.eax == 0) {  // 0012C527 jnz 0x0012C53B
        c.eax = R32(0x922EC0u);  // 0012C529 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012C52E push eax
        Push(c, 0x7AB1FDF4u);  // 0012C52F push 0x7AB1FDF4
        c.ecx = c.esi;  // 0012C534 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C53B);  // 0012C536 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C53B pop esi
    return Ret(c);  // 0012C53C ret
}

// ScrField_IsSet_7AB1FDF4 (0012C540): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x7AB1FDF4 there holds a defined value
void ScrField_IsSet_7AB1FDF4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C540 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C541 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C545 push esi
    CallAt(c, R32(0x922214u), 0x0012C54C);  // 0012C546 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C54C add esp, 0x04
    if (c.eax != 0) {  // 0012C551 jz 0x0012C560
        Push(c, c.esi);  // 0012C553 push esi
        CallAt(c, 0x0011DB20, 0x0012C559);  // 0012C554 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C559 add esp, 0x04
        if (c.eax != 0) goto loc_0012C569;  // 0012C55E jnz 0x0012C569
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C560 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C564 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C567 pop esi
    return Ret(c);  // 0012C568 ret
loc_0012C569:
    Push(c, 0x7AB1FDF4u);  // 0012C569 push 0x7AB1FDF4
    c.ecx = c.eax;  // 0012C56E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C575);  // 0012C570 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012C577 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012C57D jz 0x0012C58E
        c.eax = R32(c.eax);  // 0012C57F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012C583 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C587 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C58A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C58C pop esi
        return Ret(c);  // 0012C58D ret
    }
    c.eax = c.ecx;  // 0012C58E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012C592 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C596 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C599 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C59B pop esi
    return Ret(c);  // 0012C59C ret
}

// ScrField_Default_339844 (0012C5A0): adds key 0x339844 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_339844(X86Context& c) {
    Push(c, c.ecx);  // 0012C5A0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C5A1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C5A5 push esi
    Push(c, c.eax);  // 0012C5A6 push eax
    CallAt(c, 0x0011DB20, 0x0012C5AC);  // 0012C5A7 call 0x0011DB20
    c.esi = c.eax;  // 0012C5AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C5AE add esp, 0x04
    if (c.esi == 0) {  // 0012C5B3 jnz 0x0012C5BA
        c.esi = 0x922E94u;  // 0012C5B5 mov esi, 0x922E94
    }
    Push(c, 0x339844u);  // 0012C5BA push 0x339844
    c.ecx = c.esi;  // 0012C5BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C5C6);  // 0012C5C1 call 0x0011DB70
    if (c.eax == 0) {  // 0012C5C8 jnz 0x0012C5E5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012C5CA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012C5D0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012C5D4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012C5D8 push edx
        Push(c, 0x339844u);  // 0012C5D9 push 0x339844
        c.ecx = c.esi;  // 0012C5DE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C5E5);  // 0012C5E0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C5E5 pop esi
    c.ecx = Pop(c);  // 0012C5E6 pop ecx
    return Ret(c);  // 0012C5E7 ret
}

// ScrField_IsSet_339844 (0012C5F0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x339844 there holds a defined value
void ScrField_IsSet_339844(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C5F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C5F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C5F5 push esi
    CallAt(c, R32(0x922214u), 0x0012C5FC);  // 0012C5F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C5FC add esp, 0x04
    if (c.eax != 0) {  // 0012C601 jz 0x0012C610
        Push(c, c.esi);  // 0012C603 push esi
        CallAt(c, 0x0011DB20, 0x0012C609);  // 0012C604 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C609 add esp, 0x04
        if (c.eax != 0) goto loc_0012C619;  // 0012C60E jnz 0x0012C619
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C610 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C614 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C617 pop esi
    return Ret(c);  // 0012C618 ret
loc_0012C619:
    Push(c, 0x339844u);  // 0012C619 push 0x339844
    c.ecx = c.eax;  // 0012C61E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C625);  // 0012C620 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012C627 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012C62D jz 0x0012C63E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012C62F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012C633 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C637 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C63A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C63C pop esi
        return Ret(c);  // 0012C63D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012C63E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012C642 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C646 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C649 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C64B pop esi
    return Ret(c);  // 0012C64C ret
}

// ScrField_Default_1EA97196 (0012C650): adds key 0x1EA97196 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_1EA97196(X86Context& c) {
    Push(c, c.ecx);  // 0012C650 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C651 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C655 push esi
    Push(c, c.eax);  // 0012C656 push eax
    CallAt(c, 0x0011DB20, 0x0012C65C);  // 0012C657 call 0x0011DB20
    c.esi = c.eax;  // 0012C65C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C65E add esp, 0x04
    if (c.esi == 0) {  // 0012C663 jnz 0x0012C66A
        c.esi = 0x922E94u;  // 0012C665 mov esi, 0x922E94
    }
    Push(c, 0x1EA97196u);  // 0012C66A push 0x1EA97196
    c.ecx = c.esi;  // 0012C66F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C676);  // 0012C671 call 0x0011DB70
    if (c.eax == 0) {  // 0012C678 jnz 0x0012C695
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012C67A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012C680 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012C684 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012C688 push edx
        Push(c, 0x1EA97196u);  // 0012C689 push 0x1EA97196
        c.ecx = c.esi;  // 0012C68E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012C695);  // 0012C690 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012C695 pop esi
    c.ecx = Pop(c);  // 0012C696 pop ecx
    return Ret(c);  // 0012C697 ret
}

// ScrField_IsSet_1EA97196 (0012C6A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x1EA97196 there holds a defined value
void ScrField_IsSet_1EA97196(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012C6A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C6A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C6A5 push esi
    CallAt(c, R32(0x922214u), 0x0012C6AC);  // 0012C6A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C6AC add esp, 0x04
    if (c.eax != 0) {  // 0012C6B1 jz 0x0012C6C0
        Push(c, c.esi);  // 0012C6B3 push esi
        CallAt(c, 0x0011DB20, 0x0012C6B9);  // 0012C6B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C6B9 add esp, 0x04
        if (c.eax != 0) goto loc_0012C6C9;  // 0012C6BE jnz 0x0012C6C9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C6C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C6C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C6C7 pop esi
    return Ret(c);  // 0012C6C8 ret
loc_0012C6C9:
    Push(c, 0x1EA97196u);  // 0012C6C9 push 0x1EA97196
    c.ecx = c.eax;  // 0012C6CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C6D5);  // 0012C6D0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012C6D7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012C6DD jz 0x0012C6EE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012C6DF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012C6E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C6E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C6EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012C6EC pop esi
        return Ret(c);  // 0012C6ED ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012C6EE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012C6F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012C6F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C6F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C6FB pop esi
    return Ret(c);  // 0012C6FC ret
}

// ScrField_Default_6671D055 (0012C700): adds key 0x6671D055 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_6671D055(X86Context& c) {
    Push(c, c.ecx);  // 0012C700 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C701 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C705 push esi
    Push(c, c.eax);  // 0012C706 push eax
    CallAt(c, 0x0011DB20, 0x0012C70C);  // 0012C707 call 0x0011DB20
    c.esi = c.eax;  // 0012C70C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C70E add esp, 0x04
    if (c.esi == 0) {  // 0012C713 jnz 0x0012C71A
        c.esi = 0x922E94u;  // 0012C715 mov esi, 0x922E94
    }
    Push(c, 0x6671D055u);  // 0012C71A push 0x6671D055
    c.ecx = c.esi;  // 0012C71F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C726);  // 0012C721 call 0x0011DB70
    if (c.eax == 0) {  // 0012C728 jnz 0x0012C73F
        c.ecx = c.esp + 0x4u;  // 0012C72A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012C72E push ecx
        Push(c, 0x6671D055u);  // 0012C72F push 0x6671D055
        c.ecx = c.esi;  // 0012C734 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012C736 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012C73F);  // 0012C73A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012C73F pop esi
    c.ecx = Pop(c);  // 0012C740 pop ecx
    return Ret(c);  // 0012C741 ret
}

// ScrField_IsSet_6671D055 (0012C750): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x6671D055 there holds a defined value
void ScrField_IsSet_6671D055(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012C750 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C751 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C755 push esi
    CallAt(c, R32(0x922214u), 0x0012C75C);  // 0012C756 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C75C add esp, 0x04
    if (c.eax != 0) {  // 0012C761 jz 0x0012C770
        Push(c, c.esi);  // 0012C763 push esi
        CallAt(c, 0x0011DB20, 0x0012C769);  // 0012C764 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C769 add esp, 0x04
        if (c.eax != 0) goto loc_0012C779;  // 0012C76E jnz 0x0012C779
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C770 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C774 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C777 pop esi
    return Ret(c);  // 0012C778 ret
loc_0012C779:
    Push(c, 0x6671D055u);  // 0012C779 push 0x6671D055
    c.ecx = c.eax;  // 0012C77E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C785);  // 0012C780 call 0x0011DB70
    if (c.eax != 0) {  // 0012C787 jz 0x0012C78D
        c.eax = R32(c.eax);  // 0012C789 mov eax, [eax]
        goto loc_0012C78F;  // 0012C78B jmp 0x0012C78F
    }
    c.eax = 0u;  // 0012C78D xor eax, eax
loc_0012C78F:
    Push(c, c.eax);  // 0012C78F push eax
    CallAt(c, R32(0x922214u), 0x0012C796);  // 0012C790 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C796 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012C79B mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012C79F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C7A2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C7A4 pop esi
    return Ret(c);  // 0012C7A5 ret
}

// ScrField_Slot_E6F61FA7 (0012C7B0): the slot of key 0xE6F61FA7 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_E6F61FA7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C7B0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012C7B4 push eax
    CallAt(c, 0x0011DB20, 0x0012C7BA);  // 0012C7B5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012C7BA add esp, 0x04
    if (c.eax == 0) {  // 0012C7BF jnz 0x0012C7C6
        c.eax = 0x922E94u;  // 0012C7C1 mov eax, 0x922E94
    }
    Push(c, 0xE6F61FA7u);  // 0012C7C6 push 0xE6F61FA7
    c.ecx = c.eax;  // 0012C7CB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012C7D2);  // 0012C7CD call 0x00458DA0
    return Ret(c);  // 0012C7D2 ret
}

// ScrField_IsSet_E6F61FA7 (0012C7E0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE6F61FA7 there holds a defined value
void ScrField_IsSet_E6F61FA7(X86Context& c) {
    Push(c, c.ecx);  // 0012C7E0 push ecx
    Push(c, c.esi);  // 0012C7E1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012C7E2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012C7E6 push esi
    CallAt(c, R32(0x922214u), 0x0012C7ED);  // 0012C7E7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C7ED add esp, 0x04
    if (c.eax != 0) {  // 0012C7F2 jz 0x0012C801
        Push(c, c.esi);  // 0012C7F4 push esi
        CallAt(c, 0x0011DB20, 0x0012C7FA);  // 0012C7F5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C7FA add esp, 0x04
        if (c.eax != 0) goto loc_0012C80B;  // 0012C7FF jnz 0x0012C80B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012C801 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012C805 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C808 pop esi
    c.ecx = Pop(c);  // 0012C809 pop ecx
    return Ret(c);  // 0012C80A ret
loc_0012C80B:
    Push(c, 0xE6F61FA7u);  // 0012C80B push 0xE6F61FA7
    c.ecx = c.esp + 0x8u;  // 0012C810 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012C814 push ecx
    c.ecx = c.eax;  // 0012C815 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012C81C);  // 0012C817 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012C81C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012C81E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012C824 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012C827 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012C82B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012C832);  // 0012C82D call 0x0011D640
    c.eax = c.esi;  // 0012C832 mov eax, esi
    c.esi = Pop(c);  // 0012C834 pop esi
    c.ecx = Pop(c);  // 0012C835 pop ecx
    return Ret(c);  // 0012C836 ret
}

// ScrField_Slot_62BEA65 (0012C840): the slot of key 0x62BEA65 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_62BEA65(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012C840 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012C844 push eax
    CallAt(c, 0x0011DB20, 0x0012C84A);  // 0012C845 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012C84A add esp, 0x04
    if (c.eax == 0) {  // 0012C84F jnz 0x0012C856
        c.eax = 0x922E94u;  // 0012C851 mov eax, 0x922E94
    }
    Push(c, 0x62BEA65u);  // 0012C856 push 0x62BEA65
    c.ecx = c.eax;  // 0012C85B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012C862);  // 0012C85D call 0x00458DA0
    return Ret(c);  // 0012C862 ret
}

// ScrField_IsSet_62BEA65 (0012C870): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x62BEA65 there holds a defined value
void ScrField_IsSet_62BEA65(X86Context& c) {
    Push(c, c.ecx);  // 0012C870 push ecx
    Push(c, c.esi);  // 0012C871 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012C872 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012C876 push esi
    CallAt(c, R32(0x922214u), 0x0012C87D);  // 0012C877 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C87D add esp, 0x04
    if (c.eax != 0) {  // 0012C882 jz 0x0012C891
        Push(c, c.esi);  // 0012C884 push esi
        CallAt(c, 0x0011DB20, 0x0012C88A);  // 0012C885 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C88A add esp, 0x04
        if (c.eax != 0) goto loc_0012C89B;  // 0012C88F jnz 0x0012C89B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012C891 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012C895 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C898 pop esi
    c.ecx = Pop(c);  // 0012C899 pop ecx
    return Ret(c);  // 0012C89A ret
loc_0012C89B:
    Push(c, 0x62BEA65u);  // 0012C89B push 0x62BEA65
    c.ecx = c.esp + 0x8u;  // 0012C8A0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012C8A4 push ecx
    c.ecx = c.eax;  // 0012C8A5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012C8AC);  // 0012C8A7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012C8AC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012C8AE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012C8B4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012C8B7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012C8BB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012C8C2);  // 0012C8BD call 0x0011D640
    c.eax = c.esi;  // 0012C8C2 mov eax, esi
    c.esi = Pop(c);  // 0012C8C4 pop esi
    c.ecx = Pop(c);  // 0012C8C5 pop ecx
    return Ret(c);  // 0012C8C6 ret
}

// ScrField_Default_CC043125 (0012C8D0): adds key 0xCC043125 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_CC043125(X86Context& c) {
    Push(c, c.ecx);  // 0012C8D0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012C8D1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012C8D5 push esi
    Push(c, c.eax);  // 0012C8D6 push eax
    CallAt(c, 0x0011DB20, 0x0012C8DC);  // 0012C8D7 call 0x0011DB20
    c.esi = c.eax;  // 0012C8DC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012C8DE add esp, 0x04
    if (c.esi == 0) {  // 0012C8E3 jnz 0x0012C8EA
        c.esi = 0x922E94u;  // 0012C8E5 mov esi, 0x922E94
    }
    Push(c, 0xCC043125u);  // 0012C8EA push 0xCC043125
    c.ecx = c.esi;  // 0012C8EF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012C8F6);  // 0012C8F1 call 0x0011DB70
    if (c.eax == 0) {  // 0012C8F8 jnz 0x0012C90F
        c.ecx = c.esp + 0x4u;  // 0012C8FA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012C8FE push ecx
        Push(c, 0xCC043125u);  // 0012C8FF push 0xCC043125
        c.ecx = c.esi;  // 0012C904 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012C906 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012C90F);  // 0012C90A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012C90F pop esi
    c.ecx = Pop(c);  // 0012C910 pop ecx
    return Ret(c);  // 0012C911 ret
}

// ScrField_IsSet_CC043125 (0012C920): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xCC043125 there holds a defined value
void ScrField_IsSet_CC043125(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012C920 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012C921 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012C925 push esi
    CallAt(c, R32(0x922214u), 0x0012C92C);  // 0012C926 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C92C add esp, 0x04
    if (c.eax != 0) {  // 0012C931 jz 0x0012C940
        Push(c, c.esi);  // 0012C933 push esi
        CallAt(c, 0x0011DB20, 0x0012C939);  // 0012C934 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C939 add esp, 0x04
        if (c.eax != 0) goto loc_0012C949;  // 0012C93E jnz 0x0012C949
    }
    c.eax = R32(c.esp + 0x8u);  // 0012C940 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012C944 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C947 pop esi
    return Ret(c);  // 0012C948 ret
loc_0012C949:
    Push(c, 0xCC043125u);  // 0012C949 push 0xCC043125
    c.ecx = c.eax;  // 0012C94E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012C955);  // 0012C950 call 0x0011DB70
    if (c.eax != 0) {  // 0012C957 jz 0x0012C95D
        c.eax = R32(c.eax);  // 0012C959 mov eax, [eax]
        goto loc_0012C95F;  // 0012C95B jmp 0x0012C95F
    }
    c.eax = 0u;  // 0012C95D xor eax, eax
loc_0012C95F:
    Push(c, c.eax);  // 0012C95F push eax
    CallAt(c, R32(0x922214u), 0x0012C966);  // 0012C960 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C966 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012C96B mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012C96F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012C972 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012C974 pop esi
    return Ret(c);  // 0012C975 ret
}

// ScrField_IsSet_766FE577 (0012C9D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x766FE577 there holds a defined value
void ScrField_IsSet_766FE577(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0012C9D0 push ecx
    Push(c, c.esi);  // 0012C9D1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012C9D2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012C9D6 push esi
    CallAt(c, R32(0x922214u), 0x0012C9DD);  // 0012C9D7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012C9DD add esp, 0x04
    if (c.eax != 0) {  // 0012C9E2 jz 0x0012C9F1
        Push(c, c.esi);  // 0012C9E4 push esi
        CallAt(c, 0x0011DB20, 0x0012C9EA);  // 0012C9E5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012C9EA add esp, 0x04
        if (c.eax != 0) goto loc_0012C9FB;  // 0012C9EF jnz 0x0012C9FB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012C9F1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012C9F5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012C9F8 pop esi
    c.ecx = Pop(c);  // 0012C9F9 pop ecx
    return Ret(c);  // 0012C9FA ret
loc_0012C9FB:
    Push(c, 0x766FE577u);  // 0012C9FB push 0x766FE577
    c.ecx = c.eax;  // 0012CA00 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CA07);  // 0012CA02 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0012CA09 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0012CA11 jz 0x0012CA17
        c.eax = R32(c.eax);  // 0012CA13 mov eax, [eax]
        goto loc_0012CA21;  // 0012CA15 jmp 0x0012CA21
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012CA17 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0012CA1D mov eax, [esp+0x04]
loc_0012CA21:
    W32(c.esp + 0x4u, c.eax);  // 0012CA21 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012CA25 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf_a1_r30(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012CA2E lahf
    if (EvenParity_a1_r30(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012CA32 jnp 0x0012CA47
        c.eax = 0x1u;  // 0012CA34 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0012CA3B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012CA3F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CA42 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CA44 pop esi
        c.ecx = Pop(c);  // 0012CA45 pop ecx
        return Ret(c);  // 0012CA46 ret
    }
    c.eax = 0u;  // 0012CA47 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0012CA4B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012CA4F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CA52 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CA54 pop esi
    c.ecx = Pop(c);  // 0012CA55 pop ecx
    return Ret(c);  // 0012CA56 ret
}

// ScrField_Default_2CDBAAD4 (0012CA60): adds key 0x2CDBAAD4 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_2CDBAAD4(X86Context& c) {
    Push(c, c.ecx);  // 0012CA60 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012CA61 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012CA65 push esi
    Push(c, c.eax);  // 0012CA66 push eax
    CallAt(c, 0x0011DB20, 0x0012CA6C);  // 0012CA67 call 0x0011DB20
    c.esi = c.eax;  // 0012CA6C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012CA6E add esp, 0x04
    if (c.esi == 0) {  // 0012CA73 jnz 0x0012CA7A
        c.esi = 0x922E94u;  // 0012CA75 mov esi, 0x922E94
    }
    Push(c, 0x2CDBAAD4u);  // 0012CA7A push 0x2CDBAAD4
    c.ecx = c.esi;  // 0012CA7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012CA86);  // 0012CA81 call 0x0011DB70
    if (c.eax == 0) {  // 0012CA88 jnz 0x0012CAA5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CA8A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012CA90 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012CA94 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012CA98 push edx
        Push(c, 0x2CDBAAD4u);  // 0012CA99 push 0x2CDBAAD4
        c.ecx = c.esi;  // 0012CA9E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012CAA5);  // 0012CAA0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012CAA5 pop esi
    c.ecx = Pop(c);  // 0012CAA6 pop ecx
    return Ret(c);  // 0012CAA7 ret
}

// ScrField_IsSet_2CDBAAD4 (0012CAB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x2CDBAAD4 there holds a defined value
void ScrField_IsSet_2CDBAAD4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012CAB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012CAB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012CAB5 push esi
    CallAt(c, R32(0x922214u), 0x0012CABC);  // 0012CAB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CABC add esp, 0x04
    if (c.eax != 0) {  // 0012CAC1 jz 0x0012CAD0
        Push(c, c.esi);  // 0012CAC3 push esi
        CallAt(c, 0x0011DB20, 0x0012CAC9);  // 0012CAC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CAC9 add esp, 0x04
        if (c.eax != 0) goto loc_0012CAD9;  // 0012CACE jnz 0x0012CAD9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012CAD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012CAD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CAD7 pop esi
    return Ret(c);  // 0012CAD8 ret
loc_0012CAD9:
    Push(c, 0x2CDBAAD4u);  // 0012CAD9 push 0x2CDBAAD4
    c.ecx = c.eax;  // 0012CADE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CAE5);  // 0012CAE0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CAE7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012CAED jz 0x0012CAFE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012CAEF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012CAF3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CAF7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CAFA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CAFC pop esi
        return Ret(c);  // 0012CAFD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012CAFE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012CB02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CB06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CB09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CB0B pop esi
    return Ret(c);  // 0012CB0C ret
}

// ScrField_Default_9C0E3C3D (0012CB10): adds key 0x9C0E3C3D to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_9C0E3C3D(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012CB10 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012CB14 push esi
    Push(c, c.eax);  // 0012CB15 push eax
    CallAt(c, 0x0011DB20, 0x0012CB1B);  // 0012CB16 call 0x0011DB20
    c.esi = c.eax;  // 0012CB1B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012CB1D add esp, 0x04
    if (c.esi == 0) {  // 0012CB22 jnz 0x0012CB29
        c.esi = 0x922E94u;  // 0012CB24 mov esi, 0x922E94
    }
    Push(c, 0x9C0E3C3Du);  // 0012CB29 push 0x9C0E3C3D
    c.ecx = c.esi;  // 0012CB2E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012CB35);  // 0012CB30 call 0x0011DB70
    if (c.eax == 0) {  // 0012CB37 jnz 0x0012CB4B
        c.eax = R32(0x922EC0u);  // 0012CB39 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012CB3E push eax
        Push(c, 0x9C0E3C3Du);  // 0012CB3F push 0x9C0E3C3D
        c.ecx = c.esi;  // 0012CB44 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012CB4B);  // 0012CB46 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012CB4B pop esi
    return Ret(c);  // 0012CB4C ret
}

// ScrField_IsSet_9C0E3C3D (0012CB50): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x9C0E3C3D there holds a defined value
void ScrField_IsSet_9C0E3C3D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012CB50 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012CB51 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012CB55 push esi
    CallAt(c, R32(0x922214u), 0x0012CB5C);  // 0012CB56 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CB5C add esp, 0x04
    if (c.eax != 0) {  // 0012CB61 jz 0x0012CB70
        Push(c, c.esi);  // 0012CB63 push esi
        CallAt(c, 0x0011DB20, 0x0012CB69);  // 0012CB64 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CB69 add esp, 0x04
        if (c.eax != 0) goto loc_0012CB79;  // 0012CB6E jnz 0x0012CB79
    }
    c.eax = R32(c.esp + 0x8u);  // 0012CB70 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012CB74 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CB77 pop esi
    return Ret(c);  // 0012CB78 ret
loc_0012CB79:
    Push(c, 0x9C0E3C3Du);  // 0012CB79 push 0x9C0E3C3D
    c.ecx = c.eax;  // 0012CB7E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CB85);  // 0012CB80 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012CB87 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012CB8D jz 0x0012CB9E
        c.eax = R32(c.eax);  // 0012CB8F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012CB93 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CB97 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CB9A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CB9C pop esi
        return Ret(c);  // 0012CB9D ret
    }
    c.eax = c.ecx;  // 0012CB9E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012CBA2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CBA6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CBA9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CBAB pop esi
    return Ret(c);  // 0012CBAC ret
}

// ScrField_Slot_D91E5C5B (0012CBB0): the slot of key 0xD91E5C5B in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_D91E5C5B(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012CBB0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012CBB4 push eax
    CallAt(c, 0x0011DB20, 0x0012CBBA);  // 0012CBB5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012CBBA add esp, 0x04
    if (c.eax == 0) {  // 0012CBBF jnz 0x0012CBC6
        c.eax = 0x922E94u;  // 0012CBC1 mov eax, 0x922E94
    }
    Push(c, 0xD91E5C5Bu);  // 0012CBC6 push 0xD91E5C5B
    c.ecx = c.eax;  // 0012CBCB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012CBD2);  // 0012CBCD call 0x00458DA0
    return Ret(c);  // 0012CBD2 ret
}

// ScrField_IsSet_D91E5C5B (0012CBE0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD91E5C5B there holds a defined value
void ScrField_IsSet_D91E5C5B(X86Context& c) {
    Push(c, c.ecx);  // 0012CBE0 push ecx
    Push(c, c.esi);  // 0012CBE1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012CBE2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012CBE6 push esi
    CallAt(c, R32(0x922214u), 0x0012CBED);  // 0012CBE7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CBED add esp, 0x04
    if (c.eax != 0) {  // 0012CBF2 jz 0x0012CC01
        Push(c, c.esi);  // 0012CBF4 push esi
        CallAt(c, 0x0011DB20, 0x0012CBFA);  // 0012CBF5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CBFA add esp, 0x04
        if (c.eax != 0) goto loc_0012CC0B;  // 0012CBFF jnz 0x0012CC0B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012CC01 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012CC05 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CC08 pop esi
    c.ecx = Pop(c);  // 0012CC09 pop ecx
    return Ret(c);  // 0012CC0A ret
loc_0012CC0B:
    Push(c, 0xD91E5C5Bu);  // 0012CC0B push 0xD91E5C5B
    c.ecx = c.esp + 0x8u;  // 0012CC10 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012CC14 push ecx
    c.ecx = c.eax;  // 0012CC15 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012CC1C);  // 0012CC17 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012CC1C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012CC1E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012CC24 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012CC27 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012CC2B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012CC32);  // 0012CC2D call 0x0011D640
    c.eax = c.esi;  // 0012CC32 mov eax, esi
    c.esi = Pop(c);  // 0012CC34 pop esi
    c.ecx = Pop(c);  // 0012CC35 pop ecx
    return Ret(c);  // 0012CC36 ret
}

// ScrField_Slot_1CC418A4 (0012CC40): the slot of key 0x1CC418A4 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_1CC418A4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012CC40 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012CC44 push eax
    CallAt(c, 0x0011DB20, 0x0012CC4A);  // 0012CC45 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012CC4A add esp, 0x04
    if (c.eax == 0) {  // 0012CC4F jnz 0x0012CC56
        c.eax = 0x922E94u;  // 0012CC51 mov eax, 0x922E94
    }
    Push(c, 0x1CC418A4u);  // 0012CC56 push 0x1CC418A4
    c.ecx = c.eax;  // 0012CC5B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012CC62);  // 0012CC5D call 0x00458DA0
    return Ret(c);  // 0012CC62 ret
}

// ScrField_IsSet_1CC418A4 (0012CC70): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x1CC418A4 there holds a defined value
void ScrField_IsSet_1CC418A4(X86Context& c) {
    Push(c, c.ecx);  // 0012CC70 push ecx
    Push(c, c.esi);  // 0012CC71 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012CC72 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012CC76 push esi
    CallAt(c, R32(0x922214u), 0x0012CC7D);  // 0012CC77 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CC7D add esp, 0x04
    if (c.eax != 0) {  // 0012CC82 jz 0x0012CC91
        Push(c, c.esi);  // 0012CC84 push esi
        CallAt(c, 0x0011DB20, 0x0012CC8A);  // 0012CC85 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CC8A add esp, 0x04
        if (c.eax != 0) goto loc_0012CC9B;  // 0012CC8F jnz 0x0012CC9B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012CC91 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012CC95 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CC98 pop esi
    c.ecx = Pop(c);  // 0012CC99 pop ecx
    return Ret(c);  // 0012CC9A ret
loc_0012CC9B:
    Push(c, 0x1CC418A4u);  // 0012CC9B push 0x1CC418A4
    c.ecx = c.esp + 0x8u;  // 0012CCA0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012CCA4 push ecx
    c.ecx = c.eax;  // 0012CCA5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012CCAC);  // 0012CCA7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012CCAC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012CCAE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012CCB4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012CCB7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012CCBB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012CCC2);  // 0012CCBD call 0x0011D640
    c.eax = c.esi;  // 0012CCC2 mov eax, esi
    c.esi = Pop(c);  // 0012CCC4 pop esi
    c.ecx = Pop(c);  // 0012CCC5 pop ecx
    return Ret(c);  // 0012CCC6 ret
}

// ScrField_Default_D57E151D (0012CCD0): adds key 0xD57E151D to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_D57E151D(X86Context& c) {
    Push(c, c.ecx);  // 0012CCD0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012CCD1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012CCD5 push esi
    Push(c, c.eax);  // 0012CCD6 push eax
    CallAt(c, 0x0011DB20, 0x0012CCDC);  // 0012CCD7 call 0x0011DB20
    c.esi = c.eax;  // 0012CCDC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012CCDE add esp, 0x04
    if (c.esi == 0) {  // 0012CCE3 jnz 0x0012CCEA
        c.esi = 0x922E94u;  // 0012CCE5 mov esi, 0x922E94
    }
    Push(c, 0xD57E151Du);  // 0012CCEA push 0xD57E151D
    c.ecx = c.esi;  // 0012CCEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012CCF6);  // 0012CCF1 call 0x0011DB70
    if (c.eax == 0) {  // 0012CCF8 jnz 0x0012CD15
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CCFA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012CD00 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012CD04 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012CD08 push edx
        Push(c, 0xD57E151Du);  // 0012CD09 push 0xD57E151D
        c.ecx = c.esi;  // 0012CD0E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012CD15);  // 0012CD10 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012CD15 pop esi
    c.ecx = Pop(c);  // 0012CD16 pop ecx
    return Ret(c);  // 0012CD17 ret
}

// ScrField_IsSet_D57E151D (0012CD20): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD57E151D there holds a defined value
void ScrField_IsSet_D57E151D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012CD20 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012CD21 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012CD25 push esi
    CallAt(c, R32(0x922214u), 0x0012CD2C);  // 0012CD26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CD2C add esp, 0x04
    if (c.eax != 0) {  // 0012CD31 jz 0x0012CD40
        Push(c, c.esi);  // 0012CD33 push esi
        CallAt(c, 0x0011DB20, 0x0012CD39);  // 0012CD34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CD39 add esp, 0x04
        if (c.eax != 0) goto loc_0012CD49;  // 0012CD3E jnz 0x0012CD49
    }
    c.eax = R32(c.esp + 0x8u);  // 0012CD40 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012CD44 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CD47 pop esi
    return Ret(c);  // 0012CD48 ret
loc_0012CD49:
    Push(c, 0xD57E151Du);  // 0012CD49 push 0xD57E151D
    c.ecx = c.eax;  // 0012CD4E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CD55);  // 0012CD50 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CD57 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012CD5D jz 0x0012CD6E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012CD5F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012CD63 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CD67 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CD6A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CD6C pop esi
        return Ret(c);  // 0012CD6D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012CD6E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012CD72 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CD76 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CD79 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CD7B pop esi
    return Ret(c);  // 0012CD7C ret
}

// ScrField_Default_872C50BF (0012CD80): adds key 0x872C50BF to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_872C50BF(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012CD80 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012CD84 push esi
    Push(c, c.eax);  // 0012CD85 push eax
    CallAt(c, 0x0011DB20, 0x0012CD8B);  // 0012CD86 call 0x0011DB20
    c.esi = c.eax;  // 0012CD8B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012CD8D add esp, 0x04
    if (c.esi == 0) {  // 0012CD92 jnz 0x0012CD99
        c.esi = 0x922E94u;  // 0012CD94 mov esi, 0x922E94
    }
    Push(c, 0x872C50BFu);  // 0012CD99 push 0x872C50BF
    c.ecx = c.esi;  // 0012CD9E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012CDA5);  // 0012CDA0 call 0x0011DB70
    if (c.eax == 0) {  // 0012CDA7 jnz 0x0012CDBB
        c.eax = R32(0x922EC0u);  // 0012CDA9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012CDAE push eax
        Push(c, 0x872C50BFu);  // 0012CDAF push 0x872C50BF
        c.ecx = c.esi;  // 0012CDB4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012CDBB);  // 0012CDB6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012CDBB pop esi
    return Ret(c);  // 0012CDBC ret
}

// ScrField_IsSet_872C50BF (0012CDC0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x872C50BF there holds a defined value
void ScrField_IsSet_872C50BF(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012CDC0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012CDC1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012CDC5 push esi
    CallAt(c, R32(0x922214u), 0x0012CDCC);  // 0012CDC6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CDCC add esp, 0x04
    if (c.eax != 0) {  // 0012CDD1 jz 0x0012CDE0
        Push(c, c.esi);  // 0012CDD3 push esi
        CallAt(c, 0x0011DB20, 0x0012CDD9);  // 0012CDD4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CDD9 add esp, 0x04
        if (c.eax != 0) goto loc_0012CDE9;  // 0012CDDE jnz 0x0012CDE9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012CDE0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012CDE4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CDE7 pop esi
    return Ret(c);  // 0012CDE8 ret
loc_0012CDE9:
    Push(c, 0x872C50BFu);  // 0012CDE9 push 0x872C50BF
    c.ecx = c.eax;  // 0012CDEE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CDF5);  // 0012CDF0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012CDF7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012CDFD jz 0x0012CE0E
        c.eax = R32(c.eax);  // 0012CDFF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012CE03 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CE07 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CE0A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CE0C pop esi
        return Ret(c);  // 0012CE0D ret
    }
    c.eax = c.ecx;  // 0012CE0E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012CE12 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CE16 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CE19 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CE1B pop esi
    return Ret(c);  // 0012CE1C ret
}

// ScrField_Default_718B2C3 (0012CE20): adds key 0x718B2C3 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_718B2C3(X86Context& c) {
    Push(c, c.ecx);  // 0012CE20 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012CE21 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012CE25 push esi
    Push(c, c.eax);  // 0012CE26 push eax
    CallAt(c, 0x0011DB20, 0x0012CE2C);  // 0012CE27 call 0x0011DB20
    c.esi = c.eax;  // 0012CE2C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012CE2E add esp, 0x04
    if (c.esi == 0) {  // 0012CE33 jnz 0x0012CE3A
        c.esi = 0x922E94u;  // 0012CE35 mov esi, 0x922E94
    }
    Push(c, 0x718B2C3u);  // 0012CE3A push 0x718B2C3
    c.ecx = c.esi;  // 0012CE3F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012CE46);  // 0012CE41 call 0x0011DB70
    if (c.eax == 0) {  // 0012CE48 jnz 0x0012CE65
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CE4A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012CE50 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012CE54 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012CE58 push edx
        Push(c, 0x718B2C3u);  // 0012CE59 push 0x718B2C3
        c.ecx = c.esi;  // 0012CE5E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012CE65);  // 0012CE60 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012CE65 pop esi
    c.ecx = Pop(c);  // 0012CE66 pop ecx
    return Ret(c);  // 0012CE67 ret
}

// ScrField_IsSet_718B2C3 (0012CE70): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x718B2C3 there holds a defined value
void ScrField_IsSet_718B2C3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012CE70 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012CE71 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012CE75 push esi
    CallAt(c, R32(0x922214u), 0x0012CE7C);  // 0012CE76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CE7C add esp, 0x04
    if (c.eax != 0) {  // 0012CE81 jz 0x0012CE90
        Push(c, c.esi);  // 0012CE83 push esi
        CallAt(c, 0x0011DB20, 0x0012CE89);  // 0012CE84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CE89 add esp, 0x04
        if (c.eax != 0) goto loc_0012CE99;  // 0012CE8E jnz 0x0012CE99
    }
    c.eax = R32(c.esp + 0x8u);  // 0012CE90 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012CE94 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CE97 pop esi
    return Ret(c);  // 0012CE98 ret
loc_0012CE99:
    Push(c, 0x718B2C3u);  // 0012CE99 push 0x718B2C3
    c.ecx = c.eax;  // 0012CE9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CEA5);  // 0012CEA0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CEA7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012CEAD jz 0x0012CEBE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012CEAF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012CEB3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CEB7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CEBA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CEBC pop esi
        return Ret(c);  // 0012CEBD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012CEBE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012CEC2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CEC6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CEC9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CECB pop esi
    return Ret(c);  // 0012CECC ret
}

// ScrField_Default_34314719 (0012CED0): adds key 0x34314719 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_34314719(X86Context& c) {
    Push(c, c.ecx);  // 0012CED0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012CED1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012CED5 push esi
    Push(c, c.eax);  // 0012CED6 push eax
    CallAt(c, 0x0011DB20, 0x0012CEDC);  // 0012CED7 call 0x0011DB20
    c.esi = c.eax;  // 0012CEDC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012CEDE add esp, 0x04
    if (c.esi == 0) {  // 0012CEE3 jnz 0x0012CEEA
        c.esi = 0x922E94u;  // 0012CEE5 mov esi, 0x922E94
    }
    Push(c, 0x34314719u);  // 0012CEEA push 0x34314719
    c.ecx = c.esi;  // 0012CEEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012CEF6);  // 0012CEF1 call 0x0011DB70
    if (c.eax == 0) {  // 0012CEF8 jnz 0x0012CF15
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CEFA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012CF00 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012CF04 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012CF08 push edx
        Push(c, 0x34314719u);  // 0012CF09 push 0x34314719
        c.ecx = c.esi;  // 0012CF0E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012CF15);  // 0012CF10 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012CF15 pop esi
    c.ecx = Pop(c);  // 0012CF16 pop ecx
    return Ret(c);  // 0012CF17 ret
}

// ScrField_IsSet_34314719 (0012CF20): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x34314719 there holds a defined value
void ScrField_IsSet_34314719(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012CF20 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012CF21 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012CF25 push esi
    CallAt(c, R32(0x922214u), 0x0012CF2C);  // 0012CF26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CF2C add esp, 0x04
    if (c.eax != 0) {  // 0012CF31 jz 0x0012CF40
        Push(c, c.esi);  // 0012CF33 push esi
        CallAt(c, 0x0011DB20, 0x0012CF39);  // 0012CF34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CF39 add esp, 0x04
        if (c.eax != 0) goto loc_0012CF49;  // 0012CF3E jnz 0x0012CF49
    }
    c.eax = R32(c.esp + 0x8u);  // 0012CF40 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012CF44 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CF47 pop esi
    return Ret(c);  // 0012CF48 ret
loc_0012CF49:
    Push(c, 0x34314719u);  // 0012CF49 push 0x34314719
    c.ecx = c.eax;  // 0012CF4E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012CF55);  // 0012CF50 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012CF57 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012CF5D jz 0x0012CF6E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012CF5F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012CF63 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CF67 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CF6A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012CF6C pop esi
        return Ret(c);  // 0012CF6D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012CF6E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012CF72 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012CF76 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012CF79 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012CF7B pop esi
    return Ret(c);  // 0012CF7C ret
}

// ScrField_Slot_D6EAFAD9 (0012CF80): the slot of key 0xD6EAFAD9 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_D6EAFAD9(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012CF80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012CF84 push eax
    CallAt(c, 0x0011DB20, 0x0012CF8A);  // 0012CF85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012CF8A add esp, 0x04
    if (c.eax == 0) {  // 0012CF8F jnz 0x0012CF96
        c.eax = 0x922E94u;  // 0012CF91 mov eax, 0x922E94
    }
    Push(c, 0xD6EAFAD9u);  // 0012CF96 push 0xD6EAFAD9
    c.ecx = c.eax;  // 0012CF9B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012CFA2);  // 0012CF9D call 0x00458DA0
    return Ret(c);  // 0012CFA2 ret
}

// ScrField_IsSet_D6EAFAD9 (0012CFB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD6EAFAD9 there holds a defined value
void ScrField_IsSet_D6EAFAD9(X86Context& c) {
    Push(c, c.ecx);  // 0012CFB0 push ecx
    Push(c, c.esi);  // 0012CFB1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012CFB2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012CFB6 push esi
    CallAt(c, R32(0x922214u), 0x0012CFBD);  // 0012CFB7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012CFBD add esp, 0x04
    if (c.eax != 0) {  // 0012CFC2 jz 0x0012CFD1
        Push(c, c.esi);  // 0012CFC4 push esi
        CallAt(c, 0x0011DB20, 0x0012CFCA);  // 0012CFC5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012CFCA add esp, 0x04
        if (c.eax != 0) goto loc_0012CFDB;  // 0012CFCF jnz 0x0012CFDB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012CFD1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012CFD5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012CFD8 pop esi
    c.ecx = Pop(c);  // 0012CFD9 pop ecx
    return Ret(c);  // 0012CFDA ret
loc_0012CFDB:
    Push(c, 0xD6EAFAD9u);  // 0012CFDB push 0xD6EAFAD9
    c.ecx = c.esp + 0x8u;  // 0012CFE0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012CFE4 push ecx
    c.ecx = c.eax;  // 0012CFE5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012CFEC);  // 0012CFE7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012CFEC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012CFEE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012CFF4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012CFF7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012CFFB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012D002);  // 0012CFFD call 0x0011D640
    c.eax = c.esi;  // 0012D002 mov eax, esi
    c.esi = Pop(c);  // 0012D004 pop esi
    c.ecx = Pop(c);  // 0012D005 pop ecx
    return Ret(c);  // 0012D006 ret
}

// ScrField_Default_90E6CDC7 (0012D010): adds key 0x90E6CDC7 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_90E6CDC7(X86Context& c) {
    Push(c, c.ecx);  // 0012D010 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D011 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D015 push esi
    Push(c, c.eax);  // 0012D016 push eax
    CallAt(c, 0x0011DB20, 0x0012D01C);  // 0012D017 call 0x0011DB20
    c.esi = c.eax;  // 0012D01C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D01E add esp, 0x04
    if (c.esi == 0) {  // 0012D023 jnz 0x0012D02A
        c.esi = 0x922E94u;  // 0012D025 mov esi, 0x922E94
    }
    Push(c, 0x90E6CDC7u);  // 0012D02A push 0x90E6CDC7
    c.ecx = c.esi;  // 0012D02F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D036);  // 0012D031 call 0x0011DB70
    if (c.eax == 0) {  // 0012D038 jnz 0x0012D04F
        c.ecx = c.esp + 0x4u;  // 0012D03A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012D03E push ecx
        Push(c, 0x90E6CDC7u);  // 0012D03F push 0x90E6CDC7
        c.ecx = c.esi;  // 0012D044 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012D046 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012D04F);  // 0012D04A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012D04F pop esi
    c.ecx = Pop(c);  // 0012D050 pop ecx
    return Ret(c);  // 0012D051 ret
}

// ScrField_IsSet_90E6CDC7 (0012D060): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x90E6CDC7 there holds a defined value
void ScrField_IsSet_90E6CDC7(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012D060 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D061 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D065 push esi
    CallAt(c, R32(0x922214u), 0x0012D06C);  // 0012D066 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D06C add esp, 0x04
    if (c.eax != 0) {  // 0012D071 jz 0x0012D080
        Push(c, c.esi);  // 0012D073 push esi
        CallAt(c, 0x0011DB20, 0x0012D079);  // 0012D074 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D079 add esp, 0x04
        if (c.eax != 0) goto loc_0012D089;  // 0012D07E jnz 0x0012D089
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D080 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D084 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D087 pop esi
    return Ret(c);  // 0012D088 ret
loc_0012D089:
    Push(c, 0x90E6CDC7u);  // 0012D089 push 0x90E6CDC7
    c.ecx = c.eax;  // 0012D08E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D095);  // 0012D090 call 0x0011DB70
    if (c.eax != 0) {  // 0012D097 jz 0x0012D09D
        c.eax = R32(c.eax);  // 0012D099 mov eax, [eax]
        goto loc_0012D09F;  // 0012D09B jmp 0x0012D09F
    }
    c.eax = 0u;  // 0012D09D xor eax, eax
loc_0012D09F:
    Push(c, c.eax);  // 0012D09F push eax
    CallAt(c, R32(0x922214u), 0x0012D0A6);  // 0012D0A0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D0A6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012D0AB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012D0AF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D0B2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D0B4 pop esi
    return Ret(c);  // 0012D0B5 ret
}

// ScrField_Default_5CD3D8B8 (0012D0C0): adds key 0x5CD3D8B8 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_5CD3D8B8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012D0C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012D0C4 push esi
    Push(c, c.eax);  // 0012D0C5 push eax
    CallAt(c, 0x0011DB20, 0x0012D0CB);  // 0012D0C6 call 0x0011DB20
    c.esi = c.eax;  // 0012D0CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D0CD add esp, 0x04
    if (c.esi == 0) {  // 0012D0D2 jnz 0x0012D0D9
        c.esi = 0x922E94u;  // 0012D0D4 mov esi, 0x922E94
    }
    Push(c, 0x5CD3D8B8u);  // 0012D0D9 push 0x5CD3D8B8
    c.ecx = c.esi;  // 0012D0DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D0E5);  // 0012D0E0 call 0x0011DB70
    if (c.eax == 0) {  // 0012D0E7 jnz 0x0012D0FB
        c.eax = R32(0x922EC0u);  // 0012D0E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012D0EE push eax
        Push(c, 0x5CD3D8B8u);  // 0012D0EF push 0x5CD3D8B8
        c.ecx = c.esi;  // 0012D0F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D0FB);  // 0012D0F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D0FB pop esi
    return Ret(c);  // 0012D0FC ret
}

// ScrField_IsSet_5CD3D8B8 (0012D100): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x5CD3D8B8 there holds a defined value
void ScrField_IsSet_5CD3D8B8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D100 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D101 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D105 push esi
    CallAt(c, R32(0x922214u), 0x0012D10C);  // 0012D106 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D10C add esp, 0x04
    if (c.eax != 0) {  // 0012D111 jz 0x0012D120
        Push(c, c.esi);  // 0012D113 push esi
        CallAt(c, 0x0011DB20, 0x0012D119);  // 0012D114 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D119 add esp, 0x04
        if (c.eax != 0) goto loc_0012D129;  // 0012D11E jnz 0x0012D129
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D120 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D124 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D127 pop esi
    return Ret(c);  // 0012D128 ret
loc_0012D129:
    Push(c, 0x5CD3D8B8u);  // 0012D129 push 0x5CD3D8B8
    c.ecx = c.eax;  // 0012D12E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D135);  // 0012D130 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012D137 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012D13D jz 0x0012D14E
        c.eax = R32(c.eax);  // 0012D13F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012D143 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D147 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D14A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D14C pop esi
        return Ret(c);  // 0012D14D ret
    }
    c.eax = c.ecx;  // 0012D14E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012D152 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D156 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D159 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D15B pop esi
    return Ret(c);  // 0012D15C ret
}

// ScrField_Default_D952B5CF (0012D160): adds key 0xD952B5CF to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_D952B5CF(X86Context& c) {
    Push(c, c.ecx);  // 0012D160 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D161 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D165 push esi
    Push(c, c.eax);  // 0012D166 push eax
    CallAt(c, 0x0011DB20, 0x0012D16C);  // 0012D167 call 0x0011DB20
    c.esi = c.eax;  // 0012D16C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D16E add esp, 0x04
    if (c.esi == 0) {  // 0012D173 jnz 0x0012D17A
        c.esi = 0x922E94u;  // 0012D175 mov esi, 0x922E94
    }
    Push(c, 0xD952B5CFu);  // 0012D17A push 0xD952B5CF
    c.ecx = c.esi;  // 0012D17F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D186);  // 0012D181 call 0x0011DB70
    if (c.eax == 0) {  // 0012D188 jnz 0x0012D19F
        c.ecx = c.esp + 0x4u;  // 0012D18A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012D18E push ecx
        Push(c, 0xD952B5CFu);  // 0012D18F push 0xD952B5CF
        c.ecx = c.esi;  // 0012D194 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012D196 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012D19F);  // 0012D19A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012D19F pop esi
    c.ecx = Pop(c);  // 0012D1A0 pop ecx
    return Ret(c);  // 0012D1A1 ret
}

// ScrField_IsSet_D952B5CF (0012D1B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD952B5CF there holds a defined value
void ScrField_IsSet_D952B5CF(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012D1B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D1B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D1B5 push esi
    CallAt(c, R32(0x922214u), 0x0012D1BC);  // 0012D1B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D1BC add esp, 0x04
    if (c.eax != 0) {  // 0012D1C1 jz 0x0012D1D0
        Push(c, c.esi);  // 0012D1C3 push esi
        CallAt(c, 0x0011DB20, 0x0012D1C9);  // 0012D1C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D1C9 add esp, 0x04
        if (c.eax != 0) goto loc_0012D1D9;  // 0012D1CE jnz 0x0012D1D9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D1D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D1D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D1D7 pop esi
    return Ret(c);  // 0012D1D8 ret
loc_0012D1D9:
    Push(c, 0xD952B5CFu);  // 0012D1D9 push 0xD952B5CF
    c.ecx = c.eax;  // 0012D1DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D1E5);  // 0012D1E0 call 0x0011DB70
    if (c.eax != 0) {  // 0012D1E7 jz 0x0012D1ED
        c.eax = R32(c.eax);  // 0012D1E9 mov eax, [eax]
        goto loc_0012D1EF;  // 0012D1EB jmp 0x0012D1EF
    }
    c.eax = 0u;  // 0012D1ED xor eax, eax
loc_0012D1EF:
    Push(c, c.eax);  // 0012D1EF push eax
    CallAt(c, R32(0x922214u), 0x0012D1F6);  // 0012D1F0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D1F6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012D1FB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012D1FF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D202 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D204 pop esi
    return Ret(c);  // 0012D205 ret
}

// ScrField_Default_DBCF23C0 (0012D210): adds key 0xDBCF23C0 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_DBCF23C0(X86Context& c) {
    Push(c, c.ecx);  // 0012D210 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D211 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D215 push esi
    Push(c, c.eax);  // 0012D216 push eax
    CallAt(c, 0x0011DB20, 0x0012D21C);  // 0012D217 call 0x0011DB20
    c.esi = c.eax;  // 0012D21C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D21E add esp, 0x04
    if (c.esi == 0) {  // 0012D223 jnz 0x0012D22A
        c.esi = 0x922E94u;  // 0012D225 mov esi, 0x922E94
    }
    Push(c, 0xDBCF23C0u);  // 0012D22A push 0xDBCF23C0
    c.ecx = c.esi;  // 0012D22F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D236);  // 0012D231 call 0x0011DB70
    if (c.eax == 0) {  // 0012D238 jnz 0x0012D255
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D23A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012D240 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012D244 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012D248 push edx
        Push(c, 0xDBCF23C0u);  // 0012D249 push 0xDBCF23C0
        c.ecx = c.esi;  // 0012D24E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D255);  // 0012D250 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D255 pop esi
    c.ecx = Pop(c);  // 0012D256 pop ecx
    return Ret(c);  // 0012D257 ret
}

// ScrField_IsSet_DBCF23C0 (0012D260): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xDBCF23C0 there holds a defined value
void ScrField_IsSet_DBCF23C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D260 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D261 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D265 push esi
    CallAt(c, R32(0x922214u), 0x0012D26C);  // 0012D266 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D26C add esp, 0x04
    if (c.eax != 0) {  // 0012D271 jz 0x0012D280
        Push(c, c.esi);  // 0012D273 push esi
        CallAt(c, 0x0011DB20, 0x0012D279);  // 0012D274 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D279 add esp, 0x04
        if (c.eax != 0) goto loc_0012D289;  // 0012D27E jnz 0x0012D289
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D280 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D284 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D287 pop esi
    return Ret(c);  // 0012D288 ret
loc_0012D289:
    Push(c, 0xDBCF23C0u);  // 0012D289 push 0xDBCF23C0
    c.ecx = c.eax;  // 0012D28E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D295);  // 0012D290 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D297 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012D29D jz 0x0012D2AE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012D29F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012D2A3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D2A7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D2AA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D2AC pop esi
        return Ret(c);  // 0012D2AD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012D2AE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012D2B2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D2B6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D2B9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D2BB pop esi
    return Ret(c);  // 0012D2BC ret
}

// ScrField_Default_5374CC6 (0012D2C0): adds key 0x5374CC6 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_5374CC6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012D2C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012D2C4 push esi
    Push(c, c.eax);  // 0012D2C5 push eax
    CallAt(c, 0x0011DB20, 0x0012D2CB);  // 0012D2C6 call 0x0011DB20
    c.esi = c.eax;  // 0012D2CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D2CD add esp, 0x04
    if (c.esi == 0) {  // 0012D2D2 jnz 0x0012D2D9
        c.esi = 0x922E94u;  // 0012D2D4 mov esi, 0x922E94
    }
    Push(c, 0x5374CC6u);  // 0012D2D9 push 0x5374CC6
    c.ecx = c.esi;  // 0012D2DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D2E5);  // 0012D2E0 call 0x0011DB70
    if (c.eax == 0) {  // 0012D2E7 jnz 0x0012D2F6
        Push(c, c.eax);  // 0012D2E9 push eax
        Push(c, 0x5374CC6u);  // 0012D2EA push 0x5374CC6
        c.ecx = c.esi;  // 0012D2EF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D2F6);  // 0012D2F1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D2F6 pop esi
    return Ret(c);  // 0012D2F7 ret
}

// ScrField_IsSet_5374CC6 (0012D300): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x5374CC6 there holds a defined value
void ScrField_IsSet_5374CC6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012D300 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D301 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D305 push esi
    CallAt(c, R32(0x922214u), 0x0012D30C);  // 0012D306 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D30C add esp, 0x04
    if (c.eax != 0) {  // 0012D311 jz 0x0012D320
        Push(c, c.esi);  // 0012D313 push esi
        CallAt(c, 0x0011DB20, 0x0012D319);  // 0012D314 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D319 add esp, 0x04
        if (c.eax != 0) goto loc_0012D329;  // 0012D31E jnz 0x0012D329
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D320 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D324 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D327 pop esi
    return Ret(c);  // 0012D328 ret
loc_0012D329:
    Push(c, 0x5374CC6u);  // 0012D329 push 0x5374CC6
    c.ecx = c.eax;  // 0012D32E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D335);  // 0012D330 call 0x0011DB70
    if (c.eax == 0) goto loc_0012D356;  // 0012D337 jz 0x0012D356
    c.eax = R32(c.eax);  // 0012D339 mov eax, [eax]
    if (c.eax == 0) goto loc_0012D356;  // 0012D33D jz 0x0012D356
    if (c.eax == 0xFFFFFFFFu) goto loc_0012D356;  // 0012D342 jz 0x0012D356
    c.eax = 0x1u;  // 0012D344 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012D34B mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012D34F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D352 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D354 pop esi
    return Ret(c);  // 0012D355 ret
loc_0012D356:
    c.eax = 0u;  // 0012D356 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012D35A mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012D35E setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D361 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D363 pop esi
    return Ret(c);  // 0012D364 ret
}

// ScrField_Default_7212D513 (0012D370): adds key 0x7212D513 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_7212D513(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012D370 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012D374 push esi
    Push(c, c.eax);  // 0012D375 push eax
    CallAt(c, 0x0011DB20, 0x0012D37B);  // 0012D376 call 0x0011DB20
    c.esi = c.eax;  // 0012D37B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D37D add esp, 0x04
    if (c.esi == 0) {  // 0012D382 jnz 0x0012D389
        c.esi = 0x922E94u;  // 0012D384 mov esi, 0x922E94
    }
    Push(c, 0x7212D513u);  // 0012D389 push 0x7212D513
    c.ecx = c.esi;  // 0012D38E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D395);  // 0012D390 call 0x0011DB70
    if (c.eax == 0) {  // 0012D397 jnz 0x0012D3AB
        c.eax = R32(0x922EC0u);  // 0012D399 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012D39E push eax
        Push(c, 0x7212D513u);  // 0012D39F push 0x7212D513
        c.ecx = c.esi;  // 0012D3A4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D3AB);  // 0012D3A6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D3AB pop esi
    return Ret(c);  // 0012D3AC ret
}

// ScrField_IsSet_7212D513 (0012D3B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x7212D513 there holds a defined value
void ScrField_IsSet_7212D513(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D3B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D3B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D3B5 push esi
    CallAt(c, R32(0x922214u), 0x0012D3BC);  // 0012D3B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D3BC add esp, 0x04
    if (c.eax != 0) {  // 0012D3C1 jz 0x0012D3D0
        Push(c, c.esi);  // 0012D3C3 push esi
        CallAt(c, 0x0011DB20, 0x0012D3C9);  // 0012D3C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D3C9 add esp, 0x04
        if (c.eax != 0) goto loc_0012D3D9;  // 0012D3CE jnz 0x0012D3D9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D3D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D3D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D3D7 pop esi
    return Ret(c);  // 0012D3D8 ret
loc_0012D3D9:
    Push(c, 0x7212D513u);  // 0012D3D9 push 0x7212D513
    c.ecx = c.eax;  // 0012D3DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D3E5);  // 0012D3E0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012D3E7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012D3ED jz 0x0012D3FE
        c.eax = R32(c.eax);  // 0012D3EF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012D3F3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D3F7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D3FA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D3FC pop esi
        return Ret(c);  // 0012D3FD ret
    }
    c.eax = c.ecx;  // 0012D3FE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012D402 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D406 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D409 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D40B pop esi
    return Ret(c);  // 0012D40C ret
}

// ScrField_Default_EA4A313A (0012D410): adds key 0xEA4A313A to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_EA4A313A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012D410 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012D414 push esi
    Push(c, c.eax);  // 0012D415 push eax
    CallAt(c, 0x0011DB20, 0x0012D41B);  // 0012D416 call 0x0011DB20
    c.esi = c.eax;  // 0012D41B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D41D add esp, 0x04
    if (c.esi == 0) {  // 0012D422 jnz 0x0012D429
        c.esi = 0x922E94u;  // 0012D424 mov esi, 0x922E94
    }
    Push(c, 0xEA4A313Au);  // 0012D429 push 0xEA4A313A
    c.ecx = c.esi;  // 0012D42E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D435);  // 0012D430 call 0x0011DB70
    if (c.eax == 0) {  // 0012D437 jnz 0x0012D44B
        c.eax = R32(0x922EC0u);  // 0012D439 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012D43E push eax
        Push(c, 0xEA4A313Au);  // 0012D43F push 0xEA4A313A
        c.ecx = c.esi;  // 0012D444 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D44B);  // 0012D446 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D44B pop esi
    return Ret(c);  // 0012D44C ret
}

// ScrField_IsSet_EA4A313A (0012D450): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xEA4A313A there holds a defined value
void ScrField_IsSet_EA4A313A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D450 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D451 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D455 push esi
    CallAt(c, R32(0x922214u), 0x0012D45C);  // 0012D456 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D45C add esp, 0x04
    if (c.eax != 0) {  // 0012D461 jz 0x0012D470
        Push(c, c.esi);  // 0012D463 push esi
        CallAt(c, 0x0011DB20, 0x0012D469);  // 0012D464 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D469 add esp, 0x04
        if (c.eax != 0) goto loc_0012D479;  // 0012D46E jnz 0x0012D479
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D470 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D474 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D477 pop esi
    return Ret(c);  // 0012D478 ret
loc_0012D479:
    Push(c, 0xEA4A313Au);  // 0012D479 push 0xEA4A313A
    c.ecx = c.eax;  // 0012D47E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D485);  // 0012D480 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012D487 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012D48D jz 0x0012D49E
        c.eax = R32(c.eax);  // 0012D48F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012D493 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D497 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D49A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D49C pop esi
        return Ret(c);  // 0012D49D ret
    }
    c.eax = c.ecx;  // 0012D49E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012D4A2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D4A6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D4A9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D4AB pop esi
    return Ret(c);  // 0012D4AC ret
}

// ScrField_Default_AEE44119 (0012D4B0): adds key 0xAEE44119 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_AEE44119(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012D4B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012D4B4 push esi
    Push(c, c.eax);  // 0012D4B5 push eax
    CallAt(c, 0x0011DB20, 0x0012D4BB);  // 0012D4B6 call 0x0011DB20
    c.esi = c.eax;  // 0012D4BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D4BD add esp, 0x04
    if (c.esi == 0) {  // 0012D4C2 jnz 0x0012D4C9
        c.esi = 0x922E94u;  // 0012D4C4 mov esi, 0x922E94
    }
    Push(c, 0xAEE44119u);  // 0012D4C9 push 0xAEE44119
    c.ecx = c.esi;  // 0012D4CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D4D5);  // 0012D4D0 call 0x0011DB70
    if (c.eax == 0) {  // 0012D4D7 jnz 0x0012D4E6
        Push(c, c.eax);  // 0012D4D9 push eax
        Push(c, 0xAEE44119u);  // 0012D4DA push 0xAEE44119
        c.ecx = c.esi;  // 0012D4DF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D4E6);  // 0012D4E1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D4E6 pop esi
    return Ret(c);  // 0012D4E7 ret
}

// ScrField_IsSet_AEE44119 (0012D4F0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xAEE44119 there holds a defined value
void ScrField_IsSet_AEE44119(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D4F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D4F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D4F5 push esi
    CallAt(c, R32(0x922214u), 0x0012D4FC);  // 0012D4F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D4FC add esp, 0x04
    if (c.eax != 0) {  // 0012D501 jz 0x0012D510
        Push(c, c.esi);  // 0012D503 push esi
        CallAt(c, 0x0011DB20, 0x0012D509);  // 0012D504 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D509 add esp, 0x04
        if (c.eax != 0) goto loc_0012D519;  // 0012D50E jnz 0x0012D519
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D510 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D514 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D517 pop esi
    return Ret(c);  // 0012D518 ret
loc_0012D519:
    Push(c, 0xAEE44119u);  // 0012D519 push 0xAEE44119
    c.ecx = c.eax;  // 0012D51E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D525);  // 0012D520 call 0x0011DB70
    if (c.eax != 0) {  // 0012D527 jz 0x0012D53B
        c.eax = R32(c.eax);  // 0012D529 mov eax, [eax]
        ua = c.eax; ub = 0xFEFEFEFEu;
        c.eax = R32(c.esp + 0x8u);  // 0012D530 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D534 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D537 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D539 pop esi
        return Ret(c);  // 0012D53A ret
    }
    c.eax = 0u;  // 0012D53B xor eax, eax
    ua = c.eax; ub = 0xFEFEFEFEu;
    c.eax = R32(c.esp + 0x8u);  // 0012D542 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D546 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D549 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D54B pop esi
    return Ret(c);  // 0012D54C ret
}

// ScrField_Default_D60FB3D (0012D550): adds key 0xD60FB3D to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_D60FB3D(X86Context& c) {
    Push(c, c.ecx);  // 0012D550 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D551 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D555 push esi
    Push(c, c.eax);  // 0012D556 push eax
    CallAt(c, 0x0011DB20, 0x0012D55C);  // 0012D557 call 0x0011DB20
    c.esi = c.eax;  // 0012D55C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D55E add esp, 0x04
    if (c.esi == 0) {  // 0012D563 jnz 0x0012D56A
        c.esi = 0x922E94u;  // 0012D565 mov esi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 0012D56A push 0xD60FB3D
    c.ecx = c.esi;  // 0012D56F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D576);  // 0012D571 call 0x0011DB70
    if (c.eax == 0) {  // 0012D578 jnz 0x0012D58F
        c.ecx = c.esp + 0x4u;  // 0012D57A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012D57E push ecx
        Push(c, 0xD60FB3Du);  // 0012D57F push 0xD60FB3D
        c.ecx = c.esi;  // 0012D584 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012D586 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012D58F);  // 0012D58A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012D58F pop esi
    c.ecx = Pop(c);  // 0012D590 pop ecx
    return Ret(c);  // 0012D591 ret
}

// ScrField_IsSet_D60FB3D (0012D5A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD60FB3D there holds a defined value
void ScrField_IsSet_D60FB3D(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012D5A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D5A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D5A5 push esi
    CallAt(c, R32(0x922214u), 0x0012D5AC);  // 0012D5A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D5AC add esp, 0x04
    if (c.eax != 0) {  // 0012D5B1 jz 0x0012D5C0
        Push(c, c.esi);  // 0012D5B3 push esi
        CallAt(c, 0x0011DB20, 0x0012D5B9);  // 0012D5B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D5B9 add esp, 0x04
        if (c.eax != 0) goto loc_0012D5C9;  // 0012D5BE jnz 0x0012D5C9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D5C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D5C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D5C7 pop esi
    return Ret(c);  // 0012D5C8 ret
loc_0012D5C9:
    Push(c, 0xD60FB3Du);  // 0012D5C9 push 0xD60FB3D
    c.ecx = c.eax;  // 0012D5CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D5D5);  // 0012D5D0 call 0x0011DB70
    if (c.eax != 0) {  // 0012D5D7 jz 0x0012D5DD
        c.eax = R32(c.eax);  // 0012D5D9 mov eax, [eax]
        goto loc_0012D5DF;  // 0012D5DB jmp 0x0012D5DF
    }
    c.eax = 0u;  // 0012D5DD xor eax, eax
loc_0012D5DF:
    Push(c, c.eax);  // 0012D5DF push eax
    CallAt(c, R32(0x922214u), 0x0012D5E6);  // 0012D5E0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D5E6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012D5EB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012D5EF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D5F2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D5F4 pop esi
    return Ret(c);  // 0012D5F5 ret
}

// ScrField_Default_8903EF3C (0012D600): adds key 0x8903EF3C to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_8903EF3C(X86Context& c) {
    Push(c, c.ecx);  // 0012D600 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D601 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D605 push esi
    Push(c, c.eax);  // 0012D606 push eax
    CallAt(c, 0x0011DB20, 0x0012D60C);  // 0012D607 call 0x0011DB20
    c.esi = c.eax;  // 0012D60C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D60E add esp, 0x04
    if (c.esi == 0) {  // 0012D613 jnz 0x0012D61A
        c.esi = 0x922E94u;  // 0012D615 mov esi, 0x922E94
    }
    Push(c, 0x8903EF3Cu);  // 0012D61A push 0x8903EF3C
    c.ecx = c.esi;  // 0012D61F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D626);  // 0012D621 call 0x0011DB70
    if (c.eax == 0) {  // 0012D628 jnz 0x0012D645
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D62A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012D630 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012D634 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012D638 push edx
        Push(c, 0x8903EF3Cu);  // 0012D639 push 0x8903EF3C
        c.ecx = c.esi;  // 0012D63E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D645);  // 0012D640 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D645 pop esi
    c.ecx = Pop(c);  // 0012D646 pop ecx
    return Ret(c);  // 0012D647 ret
}

// ScrField_IsSet_8903EF3C (0012D650): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x8903EF3C there holds a defined value
void ScrField_IsSet_8903EF3C(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D650 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D651 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D655 push esi
    CallAt(c, R32(0x922214u), 0x0012D65C);  // 0012D656 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D65C add esp, 0x04
    if (c.eax != 0) {  // 0012D661 jz 0x0012D670
        Push(c, c.esi);  // 0012D663 push esi
        CallAt(c, 0x0011DB20, 0x0012D669);  // 0012D664 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D669 add esp, 0x04
        if (c.eax != 0) goto loc_0012D679;  // 0012D66E jnz 0x0012D679
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D670 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D674 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D677 pop esi
    return Ret(c);  // 0012D678 ret
loc_0012D679:
    Push(c, 0x8903EF3Cu);  // 0012D679 push 0x8903EF3C
    c.ecx = c.eax;  // 0012D67E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D685);  // 0012D680 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D687 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012D68D jz 0x0012D69E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012D68F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012D693 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D697 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D69A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D69C pop esi
        return Ret(c);  // 0012D69D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012D69E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012D6A2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D6A6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D6A9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D6AB pop esi
    return Ret(c);  // 0012D6AC ret
}

// ScrField_Default_788065EB (0012D6B0): adds key 0x788065EB to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_788065EB(X86Context& c) {
    Push(c, c.ecx);  // 0012D6B0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D6B1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D6B5 push esi
    Push(c, c.eax);  // 0012D6B6 push eax
    CallAt(c, 0x0011DB20, 0x0012D6BC);  // 0012D6B7 call 0x0011DB20
    c.esi = c.eax;  // 0012D6BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D6BE add esp, 0x04
    if (c.esi == 0) {  // 0012D6C3 jnz 0x0012D6CA
        c.esi = 0x922E94u;  // 0012D6C5 mov esi, 0x922E94
    }
    Push(c, 0x788065EBu);  // 0012D6CA push 0x788065EB
    c.ecx = c.esi;  // 0012D6CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D6D6);  // 0012D6D1 call 0x0011DB70
    if (c.eax == 0) {  // 0012D6D8 jnz 0x0012D6F5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D6DA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012D6E0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012D6E4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012D6E8 push edx
        Push(c, 0x788065EBu);  // 0012D6E9 push 0x788065EB
        c.ecx = c.esi;  // 0012D6EE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D6F5);  // 0012D6F0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D6F5 pop esi
    c.ecx = Pop(c);  // 0012D6F6 pop ecx
    return Ret(c);  // 0012D6F7 ret
}

// ScrField_IsSet_788065EB (0012D700): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x788065EB there holds a defined value
void ScrField_IsSet_788065EB(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D700 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D701 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D705 push esi
    CallAt(c, R32(0x922214u), 0x0012D70C);  // 0012D706 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D70C add esp, 0x04
    if (c.eax != 0) {  // 0012D711 jz 0x0012D720
        Push(c, c.esi);  // 0012D713 push esi
        CallAt(c, 0x0011DB20, 0x0012D719);  // 0012D714 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D719 add esp, 0x04
        if (c.eax != 0) goto loc_0012D729;  // 0012D71E jnz 0x0012D729
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D720 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D724 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D727 pop esi
    return Ret(c);  // 0012D728 ret
loc_0012D729:
    Push(c, 0x788065EBu);  // 0012D729 push 0x788065EB
    c.ecx = c.eax;  // 0012D72E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D735);  // 0012D730 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D737 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012D73D jz 0x0012D74E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012D73F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012D743 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D747 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D74A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D74C pop esi
        return Ret(c);  // 0012D74D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012D74E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012D752 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D756 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D759 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D75B pop esi
    return Ret(c);  // 0012D75C ret
}

// ScrField_Default_1CCAAAF3 (0012D760): adds key 0x1CCAAAF3 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_1CCAAAF3(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012D760 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012D764 push esi
    Push(c, c.eax);  // 0012D765 push eax
    CallAt(c, 0x0011DB20, 0x0012D76B);  // 0012D766 call 0x0011DB20
    c.esi = c.eax;  // 0012D76B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D76D add esp, 0x04
    if (c.esi == 0) {  // 0012D772 jnz 0x0012D779
        c.esi = 0x922E94u;  // 0012D774 mov esi, 0x922E94
    }
    Push(c, 0x1CCAAAF3u);  // 0012D779 push 0x1CCAAAF3
    c.ecx = c.esi;  // 0012D77E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D785);  // 0012D780 call 0x0011DB70
    if (c.eax == 0) {  // 0012D787 jnz 0x0012D79B
        c.eax = R32(0x922EC0u);  // 0012D789 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012D78E push eax
        Push(c, 0x1CCAAAF3u);  // 0012D78F push 0x1CCAAAF3
        c.ecx = c.esi;  // 0012D794 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D79B);  // 0012D796 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D79B pop esi
    return Ret(c);  // 0012D79C ret
}

// ScrField_IsSet_1CCAAAF3 (0012D7A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x1CCAAAF3 there holds a defined value
void ScrField_IsSet_1CCAAAF3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D7A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D7A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D7A5 push esi
    CallAt(c, R32(0x922214u), 0x0012D7AC);  // 0012D7A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D7AC add esp, 0x04
    if (c.eax != 0) {  // 0012D7B1 jz 0x0012D7C0
        Push(c, c.esi);  // 0012D7B3 push esi
        CallAt(c, 0x0011DB20, 0x0012D7B9);  // 0012D7B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D7B9 add esp, 0x04
        if (c.eax != 0) goto loc_0012D7C9;  // 0012D7BE jnz 0x0012D7C9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D7C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D7C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D7C7 pop esi
    return Ret(c);  // 0012D7C8 ret
loc_0012D7C9:
    Push(c, 0x1CCAAAF3u);  // 0012D7C9 push 0x1CCAAAF3
    c.ecx = c.eax;  // 0012D7CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D7D5);  // 0012D7D0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012D7D7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012D7DD jz 0x0012D7EE
        c.eax = R32(c.eax);  // 0012D7DF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012D7E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D7E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D7EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D7EC pop esi
        return Ret(c);  // 0012D7ED ret
    }
    c.eax = c.ecx;  // 0012D7EE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012D7F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D7F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D7F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D7FB pop esi
    return Ret(c);  // 0012D7FC ret
}

// ScrField_Default_88260B0D (0012D800): adds key 0x88260B0D to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_88260B0D(X86Context& c) {
    Push(c, c.ecx);  // 0012D800 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D801 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D805 push esi
    Push(c, c.eax);  // 0012D806 push eax
    CallAt(c, 0x0011DB20, 0x0012D80C);  // 0012D807 call 0x0011DB20
    c.esi = c.eax;  // 0012D80C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D80E add esp, 0x04
    if (c.esi == 0) {  // 0012D813 jnz 0x0012D81A
        c.esi = 0x922E94u;  // 0012D815 mov esi, 0x922E94
    }
    Push(c, 0x88260B0Du);  // 0012D81A push 0x88260B0D
    c.ecx = c.esi;  // 0012D81F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D826);  // 0012D821 call 0x0011DB70
    if (c.eax == 0) {  // 0012D828 jnz 0x0012D845
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D82A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012D830 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012D834 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012D838 push edx
        Push(c, 0x88260B0Du);  // 0012D839 push 0x88260B0D
        c.ecx = c.esi;  // 0012D83E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D845);  // 0012D840 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D845 pop esi
    c.ecx = Pop(c);  // 0012D846 pop ecx
    return Ret(c);  // 0012D847 ret
}

// ScrField_IsSet_88260B0D (0012D850): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x88260B0D there holds a defined value
void ScrField_IsSet_88260B0D(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D850 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D851 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D855 push esi
    CallAt(c, R32(0x922214u), 0x0012D85C);  // 0012D856 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D85C add esp, 0x04
    if (c.eax != 0) {  // 0012D861 jz 0x0012D870
        Push(c, c.esi);  // 0012D863 push esi
        CallAt(c, 0x0011DB20, 0x0012D869);  // 0012D864 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D869 add esp, 0x04
        if (c.eax != 0) goto loc_0012D879;  // 0012D86E jnz 0x0012D879
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D870 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D874 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D877 pop esi
    return Ret(c);  // 0012D878 ret
loc_0012D879:
    Push(c, 0x88260B0Du);  // 0012D879 push 0x88260B0D
    c.ecx = c.eax;  // 0012D87E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D885);  // 0012D880 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D887 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012D88D jz 0x0012D89E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012D88F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012D893 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D897 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D89A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D89C pop esi
        return Ret(c);  // 0012D89D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012D89E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012D8A2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D8A6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D8A9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D8AB pop esi
    return Ret(c);  // 0012D8AC ret
}

// ScrField_IsSet_2F68C7A5 (0012D900): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x2F68C7A5 there holds a defined value
void ScrField_IsSet_2F68C7A5(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012D900 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D901 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D905 push esi
    CallAt(c, R32(0x922214u), 0x0012D90C);  // 0012D906 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D90C add esp, 0x04
    if (c.eax != 0) {  // 0012D911 jz 0x0012D920
        Push(c, c.esi);  // 0012D913 push esi
        CallAt(c, 0x0011DB20, 0x0012D919);  // 0012D914 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D919 add esp, 0x04
        if (c.eax != 0) goto loc_0012D929;  // 0012D91E jnz 0x0012D929
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D920 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D924 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D927 pop esi
    return Ret(c);  // 0012D928 ret
loc_0012D929:
    Push(c, 0x2F68C7A5u);  // 0012D929 push 0x2F68C7A5
    c.ecx = c.eax;  // 0012D92E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D935);  // 0012D930 call 0x0011DB70
    if (c.eax != 0) {  // 0012D937 jz 0x0012D93D
        c.eax = R32(c.eax);  // 0012D939 mov eax, [eax]
        goto loc_0012D93F;  // 0012D93B jmp 0x0012D93F
    }
    c.eax = 0u;  // 0012D93D xor eax, eax
loc_0012D93F:
    Push(c, c.eax);  // 0012D93F push eax
    CallAt(c, R32(0x922214u), 0x0012D946);  // 0012D940 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D946 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012D94B mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012D94F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D952 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012D954 pop esi
    return Ret(c);  // 0012D955 ret
}

// ScrField_Default_AC835695 (0012D960): adds key 0xAC835695 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_AC835695(X86Context& c) {
    Push(c, c.ecx);  // 0012D960 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012D961 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012D965 push esi
    Push(c, c.eax);  // 0012D966 push eax
    CallAt(c, 0x0011DB20, 0x0012D96C);  // 0012D967 call 0x0011DB20
    c.esi = c.eax;  // 0012D96C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012D96E add esp, 0x04
    if (c.esi == 0) {  // 0012D973 jnz 0x0012D97A
        c.esi = 0x922E94u;  // 0012D975 mov esi, 0x922E94
    }
    Push(c, 0xAC835695u);  // 0012D97A push 0xAC835695
    c.ecx = c.esi;  // 0012D97F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012D986);  // 0012D981 call 0x0011DB70
    if (c.eax == 0) {  // 0012D988 jnz 0x0012D9A5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D98A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012D990 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012D994 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012D998 push edx
        Push(c, 0xAC835695u);  // 0012D999 push 0xAC835695
        c.ecx = c.esi;  // 0012D99E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012D9A5);  // 0012D9A0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012D9A5 pop esi
    c.ecx = Pop(c);  // 0012D9A6 pop ecx
    return Ret(c);  // 0012D9A7 ret
}

// ScrField_IsSet_AC835695 (0012D9B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xAC835695 there holds a defined value
void ScrField_IsSet_AC835695(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012D9B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012D9B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012D9B5 push esi
    CallAt(c, R32(0x922214u), 0x0012D9BC);  // 0012D9B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012D9BC add esp, 0x04
    if (c.eax != 0) {  // 0012D9C1 jz 0x0012D9D0
        Push(c, c.esi);  // 0012D9C3 push esi
        CallAt(c, 0x0011DB20, 0x0012D9C9);  // 0012D9C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012D9C9 add esp, 0x04
        if (c.eax != 0) goto loc_0012D9D9;  // 0012D9CE jnz 0x0012D9D9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012D9D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012D9D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012D9D7 pop esi
    return Ret(c);  // 0012D9D8 ret
loc_0012D9D9:
    Push(c, 0xAC835695u);  // 0012D9D9 push 0xAC835695
    c.ecx = c.eax;  // 0012D9DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012D9E5);  // 0012D9E0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012D9E7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012D9ED jz 0x0012D9FE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012D9EF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012D9F3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012D9F7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012D9FA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012D9FC pop esi
        return Ret(c);  // 0012D9FD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012D9FE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012DA02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DA06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DA09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DA0B pop esi
    return Ret(c);  // 0012DA0C ret
}

// ScrField_IsSet_147BEB00 (0012DA50): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x147BEB00 there holds a defined value
void ScrField_IsSet_147BEB00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DA50 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DA51 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DA55 push esi
    CallAt(c, R32(0x922214u), 0x0012DA5C);  // 0012DA56 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DA5C add esp, 0x04
    if (c.eax != 0) {  // 0012DA61 jz 0x0012DA70
        Push(c, c.esi);  // 0012DA63 push esi
        CallAt(c, 0x0011DB20, 0x0012DA69);  // 0012DA64 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DA69 add esp, 0x04
        if (c.eax != 0) goto loc_0012DA79;  // 0012DA6E jnz 0x0012DA79
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DA70 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DA74 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DA77 pop esi
    return Ret(c);  // 0012DA78 ret
loc_0012DA79:
    Push(c, 0x147BEB00u);  // 0012DA79 push 0x147BEB00
    c.ecx = c.eax;  // 0012DA7E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DA85);  // 0012DA80 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012DA87 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012DA8D jz 0x0012DA9E
        c.eax = R32(c.eax);  // 0012DA8F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012DA93 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DA97 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DA9A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DA9C pop esi
        return Ret(c);  // 0012DA9D ret
    }
    c.eax = c.ecx;  // 0012DA9E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012DAA2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DAA6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DAA9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DAAB pop esi
    return Ret(c);  // 0012DAAC ret
}

// ScrField_Default_4D917BA7 (0012DAB0): adds key 0x4D917BA7 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_4D917BA7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012DAB0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012DAB4 push esi
    Push(c, c.eax);  // 0012DAB5 push eax
    CallAt(c, 0x0011DB20, 0x0012DABB);  // 0012DAB6 call 0x0011DB20
    c.esi = c.eax;  // 0012DABB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012DABD add esp, 0x04
    if (c.esi == 0) {  // 0012DAC2 jnz 0x0012DAC9
        c.esi = 0x922E94u;  // 0012DAC4 mov esi, 0x922E94
    }
    Push(c, 0x4D917BA7u);  // 0012DAC9 push 0x4D917BA7
    c.ecx = c.esi;  // 0012DACE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012DAD5);  // 0012DAD0 call 0x0011DB70
    if (c.eax == 0) {  // 0012DAD7 jnz 0x0012DAEB
        c.eax = R32(0x922EC0u);  // 0012DAD9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012DADE push eax
        Push(c, 0x4D917BA7u);  // 0012DADF push 0x4D917BA7
        c.ecx = c.esi;  // 0012DAE4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012DAEB);  // 0012DAE6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012DAEB pop esi
    return Ret(c);  // 0012DAEC ret
}

// ScrField_IsSet_4D917BA7 (0012DAF0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x4D917BA7 there holds a defined value
void ScrField_IsSet_4D917BA7(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DAF0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DAF1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DAF5 push esi
    CallAt(c, R32(0x922214u), 0x0012DAFC);  // 0012DAF6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DAFC add esp, 0x04
    if (c.eax != 0) {  // 0012DB01 jz 0x0012DB10
        Push(c, c.esi);  // 0012DB03 push esi
        CallAt(c, 0x0011DB20, 0x0012DB09);  // 0012DB04 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DB09 add esp, 0x04
        if (c.eax != 0) goto loc_0012DB19;  // 0012DB0E jnz 0x0012DB19
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DB10 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DB14 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DB17 pop esi
    return Ret(c);  // 0012DB18 ret
loc_0012DB19:
    Push(c, 0x4D917BA7u);  // 0012DB19 push 0x4D917BA7
    c.ecx = c.eax;  // 0012DB1E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DB25);  // 0012DB20 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012DB27 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012DB2D jz 0x0012DB3E
        c.eax = R32(c.eax);  // 0012DB2F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012DB33 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DB37 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DB3A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DB3C pop esi
        return Ret(c);  // 0012DB3D ret
    }
    c.eax = c.ecx;  // 0012DB3E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012DB42 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DB46 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DB49 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DB4B pop esi
    return Ret(c);  // 0012DB4C ret
}

// ScrField_Slot_F203DF5E (0012DB50): the slot of key 0xF203DF5E in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_F203DF5E(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012DB50 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012DB54 push eax
    CallAt(c, 0x0011DB20, 0x0012DB5A);  // 0012DB55 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012DB5A add esp, 0x04
    if (c.eax == 0) {  // 0012DB5F jnz 0x0012DB66
        c.eax = 0x922E94u;  // 0012DB61 mov eax, 0x922E94
    }
    Push(c, 0xF203DF5Eu);  // 0012DB66 push 0xF203DF5E
    c.ecx = c.eax;  // 0012DB6B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012DB72);  // 0012DB6D call 0x00458DA0
    return Ret(c);  // 0012DB72 ret
}

// ScrField_IsSet_F203DF5E (0012DB80): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xF203DF5E there holds a defined value
void ScrField_IsSet_F203DF5E(X86Context& c) {
    Push(c, c.ecx);  // 0012DB80 push ecx
    Push(c, c.esi);  // 0012DB81 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012DB82 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012DB86 push esi
    CallAt(c, R32(0x922214u), 0x0012DB8D);  // 0012DB87 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DB8D add esp, 0x04
    if (c.eax != 0) {  // 0012DB92 jz 0x0012DBA1
        Push(c, c.esi);  // 0012DB94 push esi
        CallAt(c, 0x0011DB20, 0x0012DB9A);  // 0012DB95 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DB9A add esp, 0x04
        if (c.eax != 0) goto loc_0012DBAB;  // 0012DB9F jnz 0x0012DBAB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012DBA1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012DBA5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DBA8 pop esi
    c.ecx = Pop(c);  // 0012DBA9 pop ecx
    return Ret(c);  // 0012DBAA ret
loc_0012DBAB:
    Push(c, 0xF203DF5Eu);  // 0012DBAB push 0xF203DF5E
    c.ecx = c.esp + 0x8u;  // 0012DBB0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012DBB4 push ecx
    c.ecx = c.eax;  // 0012DBB5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012DBBC);  // 0012DBB7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012DBBC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012DBBE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012DBC4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012DBC7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012DBCB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012DBD2);  // 0012DBCD call 0x0011D640
    c.eax = c.esi;  // 0012DBD2 mov eax, esi
    c.esi = Pop(c);  // 0012DBD4 pop esi
    c.ecx = Pop(c);  // 0012DBD5 pop ecx
    return Ret(c);  // 0012DBD6 ret
}

// ScrField_Default_1E46F957 (0012DBE0): adds key 0x1E46F957 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_1E46F957(X86Context& c) {
    Push(c, c.ecx);  // 0012DBE0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012DBE1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012DBE5 push esi
    Push(c, c.eax);  // 0012DBE6 push eax
    CallAt(c, 0x0011DB20, 0x0012DBEC);  // 0012DBE7 call 0x0011DB20
    c.esi = c.eax;  // 0012DBEC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012DBEE add esp, 0x04
    if (c.esi == 0) {  // 0012DBF3 jnz 0x0012DBFA
        c.esi = 0x922E94u;  // 0012DBF5 mov esi, 0x922E94
    }
    Push(c, 0x1E46F957u);  // 0012DBFA push 0x1E46F957
    c.ecx = c.esi;  // 0012DBFF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012DC06);  // 0012DC01 call 0x0011DB70
    if (c.eax == 0) {  // 0012DC08 jnz 0x0012DC25
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012DC0A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012DC10 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012DC14 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012DC18 push edx
        Push(c, 0x1E46F957u);  // 0012DC19 push 0x1E46F957
        c.ecx = c.esi;  // 0012DC1E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012DC25);  // 0012DC20 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012DC25 pop esi
    c.ecx = Pop(c);  // 0012DC26 pop ecx
    return Ret(c);  // 0012DC27 ret
}

// ScrField_IsSet_FC14A52 (0012DCE0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xFC14A52 there holds a defined value
void ScrField_IsSet_FC14A52(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DCE0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DCE1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DCE5 push esi
    CallAt(c, R32(0x922214u), 0x0012DCEC);  // 0012DCE6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DCEC add esp, 0x04
    if (c.eax != 0) {  // 0012DCF1 jz 0x0012DD00
        Push(c, c.esi);  // 0012DCF3 push esi
        CallAt(c, 0x0011DB20, 0x0012DCF9);  // 0012DCF4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DCF9 add esp, 0x04
        if (c.eax != 0) goto loc_0012DD09;  // 0012DCFE jnz 0x0012DD09
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DD00 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DD04 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DD07 pop esi
    return Ret(c);  // 0012DD08 ret
loc_0012DD09:
    Push(c, 0xFC14A52u);  // 0012DD09 push 0xFC14A52
    c.ecx = c.eax;  // 0012DD0E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DD15);  // 0012DD10 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012DD17 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012DD1D jz 0x0012DD2E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012DD1F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012DD23 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DD27 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DD2A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DD2C pop esi
        return Ret(c);  // 0012DD2D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012DD2E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012DD32 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DD36 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DD39 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DD3B pop esi
    return Ret(c);  // 0012DD3C ret
}

// ScrField_IsSet_2EECEFB8 (0012DD90): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x2EECEFB8 there holds a defined value
void ScrField_IsSet_2EECEFB8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DD90 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DD91 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DD95 push esi
    CallAt(c, R32(0x922214u), 0x0012DD9C);  // 0012DD96 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DD9C add esp, 0x04
    if (c.eax != 0) {  // 0012DDA1 jz 0x0012DDB0
        Push(c, c.esi);  // 0012DDA3 push esi
        CallAt(c, 0x0011DB20, 0x0012DDA9);  // 0012DDA4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DDA9 add esp, 0x04
        if (c.eax != 0) goto loc_0012DDB9;  // 0012DDAE jnz 0x0012DDB9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DDB0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DDB4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DDB7 pop esi
    return Ret(c);  // 0012DDB8 ret
loc_0012DDB9:
    Push(c, 0x2EECEFB8u);  // 0012DDB9 push 0x2EECEFB8
    c.ecx = c.eax;  // 0012DDBE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DDC5);  // 0012DDC0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012DDC7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012DDCD jz 0x0012DDDE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012DDCF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012DDD3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DDD7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DDDA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DDDC pop esi
        return Ret(c);  // 0012DDDD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012DDDE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012DDE2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DDE6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DDE9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DDEB pop esi
    return Ret(c);  // 0012DDEC ret
}

// ScrField_Default_D8E13E71 (0012DDF0): adds key 0xD8E13E71 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_D8E13E71(X86Context& c) {
    Push(c, c.ecx);  // 0012DDF0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012DDF1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012DDF5 push esi
    Push(c, c.eax);  // 0012DDF6 push eax
    CallAt(c, 0x0011DB20, 0x0012DDFC);  // 0012DDF7 call 0x0011DB20
    c.esi = c.eax;  // 0012DDFC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012DDFE add esp, 0x04
    if (c.esi == 0) {  // 0012DE03 jnz 0x0012DE0A
        c.esi = 0x922E94u;  // 0012DE05 mov esi, 0x922E94
    }
    Push(c, 0xD8E13E71u);  // 0012DE0A push 0xD8E13E71
    c.ecx = c.esi;  // 0012DE0F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012DE16);  // 0012DE11 call 0x0011DB70
    if (c.eax == 0) {  // 0012DE18 jnz 0x0012DE35
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012DE1A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012DE20 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012DE24 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012DE28 push edx
        Push(c, 0xD8E13E71u);  // 0012DE29 push 0xD8E13E71
        c.ecx = c.esi;  // 0012DE2E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012DE35);  // 0012DE30 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012DE35 pop esi
    c.ecx = Pop(c);  // 0012DE36 pop ecx
    return Ret(c);  // 0012DE37 ret
}

// ScrField_IsSet_D8E13E71 (0012DE40): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD8E13E71 there holds a defined value
void ScrField_IsSet_D8E13E71(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DE40 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DE41 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DE45 push esi
    CallAt(c, R32(0x922214u), 0x0012DE4C);  // 0012DE46 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DE4C add esp, 0x04
    if (c.eax != 0) {  // 0012DE51 jz 0x0012DE60
        Push(c, c.esi);  // 0012DE53 push esi
        CallAt(c, 0x0011DB20, 0x0012DE59);  // 0012DE54 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DE59 add esp, 0x04
        if (c.eax != 0) goto loc_0012DE69;  // 0012DE5E jnz 0x0012DE69
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DE60 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DE64 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DE67 pop esi
    return Ret(c);  // 0012DE68 ret
loc_0012DE69:
    Push(c, 0xD8E13E71u);  // 0012DE69 push 0xD8E13E71
    c.ecx = c.eax;  // 0012DE6E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DE75);  // 0012DE70 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012DE77 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012DE7D jz 0x0012DE8E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012DE7F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012DE83 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DE87 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DE8A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DE8C pop esi
        return Ret(c);  // 0012DE8D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012DE8E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012DE92 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DE96 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DE99 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DE9B pop esi
    return Ret(c);  // 0012DE9C ret
}

// ScrField_Default_8C05EF86 (0012DEA0): adds key 0x8C05EF86 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_8C05EF86(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012DEA0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012DEA4 push esi
    Push(c, c.eax);  // 0012DEA5 push eax
    CallAt(c, 0x0011DB20, 0x0012DEAB);  // 0012DEA6 call 0x0011DB20
    c.esi = c.eax;  // 0012DEAB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012DEAD add esp, 0x04
    if (c.esi == 0) {  // 0012DEB2 jnz 0x0012DEB9
        c.esi = 0x922E94u;  // 0012DEB4 mov esi, 0x922E94
    }
    Push(c, 0x8C05EF86u);  // 0012DEB9 push 0x8C05EF86
    c.ecx = c.esi;  // 0012DEBE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012DEC5);  // 0012DEC0 call 0x0011DB70
    if (c.eax == 0) {  // 0012DEC7 jnz 0x0012DEDB
        c.eax = R32(0x922EC0u);  // 0012DEC9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012DECE push eax
        Push(c, 0x8C05EF86u);  // 0012DECF push 0x8C05EF86
        c.ecx = c.esi;  // 0012DED4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012DEDB);  // 0012DED6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012DEDB pop esi
    return Ret(c);  // 0012DEDC ret
}

// ScrField_IsSet_8C05EF86 (0012DEE0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x8C05EF86 there holds a defined value
void ScrField_IsSet_8C05EF86(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DEE0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DEE1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DEE5 push esi
    CallAt(c, R32(0x922214u), 0x0012DEEC);  // 0012DEE6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DEEC add esp, 0x04
    if (c.eax != 0) {  // 0012DEF1 jz 0x0012DF00
        Push(c, c.esi);  // 0012DEF3 push esi
        CallAt(c, 0x0011DB20, 0x0012DEF9);  // 0012DEF4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DEF9 add esp, 0x04
        if (c.eax != 0) goto loc_0012DF09;  // 0012DEFE jnz 0x0012DF09
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DF00 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DF04 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DF07 pop esi
    return Ret(c);  // 0012DF08 ret
loc_0012DF09:
    Push(c, 0x8C05EF86u);  // 0012DF09 push 0x8C05EF86
    c.ecx = c.eax;  // 0012DF0E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DF15);  // 0012DF10 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012DF17 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012DF1D jz 0x0012DF2E
        c.eax = R32(c.eax);  // 0012DF1F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012DF23 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DF27 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DF2A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DF2C pop esi
        return Ret(c);  // 0012DF2D ret
    }
    c.eax = c.ecx;  // 0012DF2E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012DF32 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DF36 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DF39 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DF3B pop esi
    return Ret(c);  // 0012DF3C ret
}

// ScrField_IsSet_54E90118 (0012DF80): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x54E90118 there holds a defined value
void ScrField_IsSet_54E90118(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DF80 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DF81 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DF85 push esi
    CallAt(c, R32(0x922214u), 0x0012DF8C);  // 0012DF86 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DF8C add esp, 0x04
    if (c.eax != 0) {  // 0012DF91 jz 0x0012DFA0
        Push(c, c.esi);  // 0012DF93 push esi
        CallAt(c, 0x0011DB20, 0x0012DF99);  // 0012DF94 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DF99 add esp, 0x04
        if (c.eax != 0) goto loc_0012DFA9;  // 0012DF9E jnz 0x0012DFA9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DFA0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DFA4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DFA7 pop esi
    return Ret(c);  // 0012DFA8 ret
loc_0012DFA9:
    Push(c, 0x54E90118u);  // 0012DFA9 push 0x54E90118
    c.ecx = c.eax;  // 0012DFAE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DFB5);  // 0012DFB0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012DFB7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012DFBD jz 0x0012DFCE
        c.eax = R32(c.eax);  // 0012DFBF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012DFC3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DFC7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DFCA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DFCC pop esi
        return Ret(c);  // 0012DFCD ret
    }
    c.eax = c.ecx;  // 0012DFCE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012DFD2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DFD6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DFD9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DFDB pop esi
    return Ret(c);  // 0012DFDC ret
}

// ScrField_IsSet_166FE566 (0012E030): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x166FE566 there holds a defined value
void ScrField_IsSet_166FE566(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0012E030 push ecx
    Push(c, c.esi);  // 0012E031 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012E032 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012E036 push esi
    CallAt(c, R32(0x922214u), 0x0012E03D);  // 0012E037 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E03D add esp, 0x04
    if (c.eax != 0) {  // 0012E042 jz 0x0012E051
        Push(c, c.esi);  // 0012E044 push esi
        CallAt(c, 0x0011DB20, 0x0012E04A);  // 0012E045 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E04A add esp, 0x04
        if (c.eax != 0) goto loc_0012E05B;  // 0012E04F jnz 0x0012E05B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012E051 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012E055 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E058 pop esi
    c.ecx = Pop(c);  // 0012E059 pop ecx
    return Ret(c);  // 0012E05A ret
loc_0012E05B:
    Push(c, 0x166FE566u);  // 0012E05B push 0x166FE566
    c.ecx = c.eax;  // 0012E060 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E067);  // 0012E062 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0012E069 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0012E071 jz 0x0012E077
        c.eax = R32(c.eax);  // 0012E073 mov eax, [eax]
        goto loc_0012E081;  // 0012E075 jmp 0x0012E081
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012E077 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0012E07D mov eax, [esp+0x04]
loc_0012E081:
    W32(c.esp + 0x4u, c.eax);  // 0012E081 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012E085 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf_a1_r30(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012E08E lahf
    if (EvenParity_a1_r30(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012E092 jnp 0x0012E0A7
        c.eax = 0x1u;  // 0012E094 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0012E09B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012E09F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E0A2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E0A4 pop esi
        c.ecx = Pop(c);  // 0012E0A5 pop ecx
        return Ret(c);  // 0012E0A6 ret
    }
    c.eax = 0u;  // 0012E0A7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0012E0AB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012E0AF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E0B2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E0B4 pop esi
    c.ecx = Pop(c);  // 0012E0B5 pop ecx
    return Ret(c);  // 0012E0B6 ret
}

// ScrField_Default_6F63273 (0012E0C0): adds key 0x6F63273 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_6F63273(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E0C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E0C4 push esi
    Push(c, c.eax);  // 0012E0C5 push eax
    CallAt(c, 0x0011DB20, 0x0012E0CB);  // 0012E0C6 call 0x0011DB20
    c.esi = c.eax;  // 0012E0CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E0CD add esp, 0x04
    if (c.esi == 0) {  // 0012E0D2 jnz 0x0012E0D9
        c.esi = 0x922E94u;  // 0012E0D4 mov esi, 0x922E94
    }
    Push(c, 0x6F63273u);  // 0012E0D9 push 0x6F63273
    c.ecx = c.esi;  // 0012E0DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E0E5);  // 0012E0E0 call 0x0011DB70
    if (c.eax == 0) {  // 0012E0E7 jnz 0x0012E0FB
        c.eax = R32(0x922EC0u);  // 0012E0E9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012E0EE push eax
        Push(c, 0x6F63273u);  // 0012E0EF push 0x6F63273
        c.ecx = c.esi;  // 0012E0F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E0FB);  // 0012E0F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E0FB pop esi
    return Ret(c);  // 0012E0FC ret
}
}  // namespace

DECOMP_FUNC(0012A6D0) { decomp::ScrField_Default_7212D405(ctx); }
DECOMP_FUNC(0012A710) { decomp::ScrField_IsSet_7212D405(ctx); }
DECOMP_FUNC(0012A770) { decomp::ScrField_Default_A027AABF(ctx); }
DECOMP_FUNC(0012A7B0) { decomp::ScrField_IsSet_A027AABF(ctx); }
DECOMP_FUNC(0012A810) { decomp::ScrField_Slot_22CB4CDD(ctx); }
DECOMP_FUNC(0012A840) { decomp::ScrField_IsSet_22CB4CDD(ctx); }
DECOMP_FUNC(0012A8A0) { decomp::ScrField_Default_93C3CF6C(ctx); }
DECOMP_FUNC(0012A8E0) { decomp::ScrField_IsSet_93C3CF6C(ctx); }
DECOMP_FUNC(0012A940) { decomp::ScrField_Default_D553F35A(ctx); }
DECOMP_FUNC(0012A980) { decomp::ScrField_IsSet_D553F35A(ctx); }
DECOMP_FUNC(0012AAC0) { decomp::ScrField_Default_484FD687(ctx); }
DECOMP_FUNC(0012AB00) { decomp::ScrField_IsSet_484FD687(ctx); }
DECOMP_FUNC(0012AB60) { decomp::ScrField_Default_5553515D(ctx); }
DECOMP_FUNC(0012ABB0) { decomp::ScrField_IsSet_5553515D(ctx); }
DECOMP_FUNC(0012AC10) { decomp::ScrField_Default_4225D5C5(ctx); }
DECOMP_FUNC(0012AC60) { decomp::ScrField_IsSet_4225D5C5(ctx); }
DECOMP_FUNC(0012ACC0) { decomp::ScrField_Default_C511E266(ctx); }
DECOMP_FUNC(0012AD40) { decomp::ScrField_Slot_B6ABDC5E(ctx); }
DECOMP_FUNC(0012AD70) { decomp::ScrField_IsSet_B6ABDC5E(ctx); }
DECOMP_FUNC(0012ADD0) { decomp::ScrField_Default_B42C3B83(ctx); }
DECOMP_FUNC(0012AE10) { decomp::ScrField_IsSet_B42C3B83(ctx); }
DECOMP_FUNC(0012AE70) { decomp::ScrField_Default_65637EE2(ctx); }
DECOMP_FUNC(0012AEB0) { decomp::ScrField_IsSet_65637EE2(ctx); }
DECOMP_FUNC(0012AF10) { decomp::ScrField_Slot_22282CA0(ctx); }
DECOMP_FUNC(0012AF40) { decomp::ScrField_IsSet_22282CA0(ctx); }
DECOMP_FUNC(0012AFA0) { decomp::ScrField_Default_382B25(ctx); }
DECOMP_FUNC(0012AFE0) { decomp::ScrField_IsSet_382B25(ctx); }
DECOMP_FUNC(0012B040) { decomp::ScrField_Default_98D8D171(ctx); }
DECOMP_FUNC(0012B090) { decomp::ScrField_IsSet_98D8D171(ctx); }
DECOMP_FUNC(0012B0F0) { decomp::ScrField_Default_D850F89E(ctx); }
DECOMP_FUNC(0012B130) { decomp::ScrField_IsSet_D850F89E(ctx); }
DECOMP_FUNC(0012B190) { decomp::ScrField_Slot_2A11980E(ctx); }
DECOMP_FUNC(0012B1C0) { decomp::ScrField_IsSet_2A11980E(ctx); }
DECOMP_FUNC(0012B220) { decomp::ScrField_Slot_B8EAFADD(ctx); }
DECOMP_FUNC(0012B250) { decomp::ScrField_IsSet_B8EAFADD(ctx); }
DECOMP_FUNC(0012B2B0) { decomp::ScrField_Default_C0F54BD3(ctx); }
DECOMP_FUNC(0012B300) { decomp::ScrField_IsSet_C0F54BD3(ctx); }
DECOMP_FUNC(0012B360) { decomp::ScrField_Default_70C2E5BB(ctx); }
DECOMP_FUNC(0012B3A0) { decomp::ScrField_IsSet_70C2E5BB(ctx); }
DECOMP_FUNC(0012B4E0) { decomp::ScrField_Default_398AE8(ctx); }
DECOMP_FUNC(0012B520) { decomp::ScrField_IsSet_398AE8(ctx); }
DECOMP_FUNC(0012B5D0) { decomp::ScrField_IsSet_3873520A(ctx); }
DECOMP_FUNC(0012B6F0) { decomp::ScrField_Default_5F01D656(ctx); }
DECOMP_FUNC(0012B730) { decomp::ScrField_IsSet_5F01D656(ctx); }
DECOMP_FUNC(0012B790) { decomp::ScrField_Default_C3F4BDFC(ctx); }
DECOMP_FUNC(0012B7D0) { decomp::ScrField_IsSet_C3F4BDFC(ctx); }
DECOMP_FUNC(0012B830) { decomp::ScrField_Default_8473DD9D(ctx); }
DECOMP_FUNC(0012B8D0) { decomp::ScrField_Default_B8826C68(ctx); }
DECOMP_FUNC(0012B910) { decomp::ScrField_IsSet_B8826C68(ctx); }
DECOMP_FUNC(0012B9B0) { decomp::ScrField_Default_5903940(ctx); }
DECOMP_FUNC(0012B9F0) { decomp::ScrField_IsSet_5903940(ctx); }
DECOMP_FUNC(0012BA50) { decomp::ScrField_Default_B31E91B0(ctx); }
DECOMP_FUNC(0012BA90) { decomp::ScrField_IsSet_B31E91B0(ctx); }
DECOMP_FUNC(0012BB20) { decomp::ScrField_IsSet_5D2529A(ctx); }
DECOMP_FUNC(0012BC60) { decomp::ScrField_Slot_CC2BACA1(ctx); }
DECOMP_FUNC(0012BC90) { decomp::ScrField_IsSet_CC2BACA1(ctx); }
DECOMP_FUNC(0012BD50) { decomp::ScrField_IsSet_E2E8D8A5(ctx); }
DECOMP_FUNC(0012BE50) { decomp::ScrField_IsSet_380A75C4(ctx); }
DECOMP_FUNC(0012BEB0) { decomp::ScrField_Default_C0F54BD2(ctx); }
DECOMP_FUNC(0012BF00) { decomp::ScrField_IsSet_C0F54BD2(ctx); }
DECOMP_FUNC(0012BF60) { decomp::ScrField_Default_DDFA2C42(ctx); }
DECOMP_FUNC(0012BFB0) { decomp::ScrField_IsSet_DDFA2C42(ctx); }
DECOMP_FUNC(0012C060) { decomp::ScrField_IsSet_B873524F(ctx); }
DECOMP_FUNC(0012C0F0) { decomp::ScrField_Default_9AEC9C1A(ctx); }
DECOMP_FUNC(0012C130) { decomp::ScrField_IsSet_9AEC9C1A(ctx); }
DECOMP_FUNC(0012C270) { decomp::ScrField_Default_EDC6DDD3(ctx); }
DECOMP_FUNC(0012C2B0) { decomp::ScrField_IsSet_EDC6DDD3(ctx); }
DECOMP_FUNC(0012C310) { decomp::ScrField_Default_AA3CDDDE(ctx); }
DECOMP_FUNC(0012C360) { decomp::ScrField_IsSet_AA3CDDDE(ctx); }
DECOMP_FUNC(0012C3C0) { decomp::ScrField_Default_4C7E3571(ctx); }
DECOMP_FUNC(0012C400) { decomp::ScrField_IsSet_4C7E3571(ctx); }
DECOMP_FUNC(0012C460) { decomp::ScrField_Default_916AA46C(ctx); }
DECOMP_FUNC(0012C4A0) { decomp::ScrField_IsSet_916AA46C(ctx); }
DECOMP_FUNC(0012C500) { decomp::ScrField_Default_7AB1FDF4(ctx); }
DECOMP_FUNC(0012C540) { decomp::ScrField_IsSet_7AB1FDF4(ctx); }
DECOMP_FUNC(0012C5A0) { decomp::ScrField_Default_339844(ctx); }
DECOMP_FUNC(0012C5F0) { decomp::ScrField_IsSet_339844(ctx); }
DECOMP_FUNC(0012C650) { decomp::ScrField_Default_1EA97196(ctx); }
DECOMP_FUNC(0012C6A0) { decomp::ScrField_IsSet_1EA97196(ctx); }
DECOMP_FUNC(0012C700) { decomp::ScrField_Default_6671D055(ctx); }
DECOMP_FUNC(0012C750) { decomp::ScrField_IsSet_6671D055(ctx); }
DECOMP_FUNC(0012C7B0) { decomp::ScrField_Slot_E6F61FA7(ctx); }
DECOMP_FUNC(0012C7E0) { decomp::ScrField_IsSet_E6F61FA7(ctx); }
DECOMP_FUNC(0012C840) { decomp::ScrField_Slot_62BEA65(ctx); }
DECOMP_FUNC(0012C870) { decomp::ScrField_IsSet_62BEA65(ctx); }
DECOMP_FUNC(0012C8D0) { decomp::ScrField_Default_CC043125(ctx); }
DECOMP_FUNC(0012C920) { decomp::ScrField_IsSet_CC043125(ctx); }
DECOMP_FUNC(0012C9D0) { decomp::ScrField_IsSet_766FE577(ctx); }
DECOMP_FUNC(0012CA60) { decomp::ScrField_Default_2CDBAAD4(ctx); }
DECOMP_FUNC(0012CAB0) { decomp::ScrField_IsSet_2CDBAAD4(ctx); }
DECOMP_FUNC(0012CB10) { decomp::ScrField_Default_9C0E3C3D(ctx); }
DECOMP_FUNC(0012CB50) { decomp::ScrField_IsSet_9C0E3C3D(ctx); }
DECOMP_FUNC(0012CBB0) { decomp::ScrField_Slot_D91E5C5B(ctx); }
DECOMP_FUNC(0012CBE0) { decomp::ScrField_IsSet_D91E5C5B(ctx); }
DECOMP_FUNC(0012CC40) { decomp::ScrField_Slot_1CC418A4(ctx); }
DECOMP_FUNC(0012CC70) { decomp::ScrField_IsSet_1CC418A4(ctx); }
DECOMP_FUNC(0012CCD0) { decomp::ScrField_Default_D57E151D(ctx); }
DECOMP_FUNC(0012CD20) { decomp::ScrField_IsSet_D57E151D(ctx); }
DECOMP_FUNC(0012CD80) { decomp::ScrField_Default_872C50BF(ctx); }
DECOMP_FUNC(0012CDC0) { decomp::ScrField_IsSet_872C50BF(ctx); }
DECOMP_FUNC(0012CE20) { decomp::ScrField_Default_718B2C3(ctx); }
DECOMP_FUNC(0012CE70) { decomp::ScrField_IsSet_718B2C3(ctx); }
DECOMP_FUNC(0012CED0) { decomp::ScrField_Default_34314719(ctx); }
DECOMP_FUNC(0012CF20) { decomp::ScrField_IsSet_34314719(ctx); }
DECOMP_FUNC(0012CF80) { decomp::ScrField_Slot_D6EAFAD9(ctx); }
DECOMP_FUNC(0012CFB0) { decomp::ScrField_IsSet_D6EAFAD9(ctx); }
DECOMP_FUNC(0012D010) { decomp::ScrField_Default_90E6CDC7(ctx); }
DECOMP_FUNC(0012D060) { decomp::ScrField_IsSet_90E6CDC7(ctx); }
DECOMP_FUNC(0012D0C0) { decomp::ScrField_Default_5CD3D8B8(ctx); }
DECOMP_FUNC(0012D100) { decomp::ScrField_IsSet_5CD3D8B8(ctx); }
DECOMP_FUNC(0012D160) { decomp::ScrField_Default_D952B5CF(ctx); }
DECOMP_FUNC(0012D1B0) { decomp::ScrField_IsSet_D952B5CF(ctx); }
DECOMP_FUNC(0012D210) { decomp::ScrField_Default_DBCF23C0(ctx); }
DECOMP_FUNC(0012D260) { decomp::ScrField_IsSet_DBCF23C0(ctx); }
DECOMP_FUNC(0012D2C0) { decomp::ScrField_Default_5374CC6(ctx); }
DECOMP_FUNC(0012D300) { decomp::ScrField_IsSet_5374CC6(ctx); }
DECOMP_FUNC(0012D370) { decomp::ScrField_Default_7212D513(ctx); }
DECOMP_FUNC(0012D3B0) { decomp::ScrField_IsSet_7212D513(ctx); }
DECOMP_FUNC(0012D410) { decomp::ScrField_Default_EA4A313A(ctx); }
DECOMP_FUNC(0012D450) { decomp::ScrField_IsSet_EA4A313A(ctx); }
DECOMP_FUNC(0012D4B0) { decomp::ScrField_Default_AEE44119(ctx); }
DECOMP_FUNC(0012D4F0) { decomp::ScrField_IsSet_AEE44119(ctx); }
DECOMP_FUNC(0012D550) { decomp::ScrField_Default_D60FB3D(ctx); }
DECOMP_FUNC(0012D5A0) { decomp::ScrField_IsSet_D60FB3D(ctx); }
DECOMP_FUNC(0012D600) { decomp::ScrField_Default_8903EF3C(ctx); }
DECOMP_FUNC(0012D650) { decomp::ScrField_IsSet_8903EF3C(ctx); }
DECOMP_FUNC(0012D6B0) { decomp::ScrField_Default_788065EB(ctx); }
DECOMP_FUNC(0012D700) { decomp::ScrField_IsSet_788065EB(ctx); }
DECOMP_FUNC(0012D760) { decomp::ScrField_Default_1CCAAAF3(ctx); }
DECOMP_FUNC(0012D7A0) { decomp::ScrField_IsSet_1CCAAAF3(ctx); }
DECOMP_FUNC(0012D800) { decomp::ScrField_Default_88260B0D(ctx); }
DECOMP_FUNC(0012D850) { decomp::ScrField_IsSet_88260B0D(ctx); }
DECOMP_FUNC(0012D900) { decomp::ScrField_IsSet_2F68C7A5(ctx); }
DECOMP_FUNC(0012D960) { decomp::ScrField_Default_AC835695(ctx); }
DECOMP_FUNC(0012D9B0) { decomp::ScrField_IsSet_AC835695(ctx); }
DECOMP_FUNC(0012DA50) { decomp::ScrField_IsSet_147BEB00(ctx); }
DECOMP_FUNC(0012DAB0) { decomp::ScrField_Default_4D917BA7(ctx); }
DECOMP_FUNC(0012DAF0) { decomp::ScrField_IsSet_4D917BA7(ctx); }
DECOMP_FUNC(0012DB50) { decomp::ScrField_Slot_F203DF5E(ctx); }
DECOMP_FUNC(0012DB80) { decomp::ScrField_IsSet_F203DF5E(ctx); }
DECOMP_FUNC(0012DBE0) { decomp::ScrField_Default_1E46F957(ctx); }
DECOMP_FUNC(0012DCE0) { decomp::ScrField_IsSet_FC14A52(ctx); }
DECOMP_FUNC(0012DD90) { decomp::ScrField_IsSet_2EECEFB8(ctx); }
DECOMP_FUNC(0012DDF0) { decomp::ScrField_Default_D8E13E71(ctx); }
DECOMP_FUNC(0012DE40) { decomp::ScrField_IsSet_D8E13E71(ctx); }
DECOMP_FUNC(0012DEA0) { decomp::ScrField_Default_8C05EF86(ctx); }
DECOMP_FUNC(0012DEE0) { decomp::ScrField_IsSet_8C05EF86(ctx); }
DECOMP_FUNC(0012DF80) { decomp::ScrField_IsSet_54E90118(ctx); }
DECOMP_FUNC(0012E030) { decomp::ScrField_IsSet_166FE566(ctx); }
DECOMP_FUNC(0012E0C0) { decomp::ScrField_Default_6F63273(ctx); }

// ---- from a1_r31.cpp ----
// Agent 1, round 31: small functions from 0x12E160 to 0x13F550, the rest of the first missions' script classes: the
// script field accessors (defaults, tests, slot getters and a string setter, as in a1_r30.cpp), script array helpers
// (free, release, random pick, a call on each element) and small mission callbacks that find an entity by name or
// build script values and vectors for a callee.
// Named from what the code does.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) are indirect calls, as in the game.
//
namespace decomp {
namespace {
using namespace regs;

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
}  // namespace

// ScrField_Default_EF6522F9 (0012E160): adds key 0xEF6522F9 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_EF6522F9(X86Context& c) {
    Push(c, c.ecx);  // 0012E160 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012E161 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012E165 push esi
    Push(c, c.eax);  // 0012E166 push eax
    CallAt(c, 0x0011DB20, 0x0012E16C);  // 0012E167 call 0x0011DB20
    c.esi = c.eax;  // 0012E16C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E16E add esp, 0x04
    if (c.esi == 0) {  // 0012E173 jnz 0x0012E17A
        c.esi = 0x922E94u;  // 0012E175 mov esi, 0x922E94
    }
    Push(c, 0xEF6522F9u);  // 0012E17A push 0xEF6522F9
    c.ecx = c.esi;  // 0012E17F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E186);  // 0012E181 call 0x0011DB70
    if (c.eax == 0) {  // 0012E188 jnz 0x0012E19F
        c.ecx = c.esp + 0x4u;  // 0012E18A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012E18E push ecx
        Push(c, 0xEF6522F9u);  // 0012E18F push 0xEF6522F9
        c.ecx = c.esi;  // 0012E194 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012E196 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012E19F);  // 0012E19A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012E19F pop esi
    c.ecx = Pop(c);  // 0012E1A0 pop ecx
    return Ret(c);  // 0012E1A1 ret
}

// ScrField_IsSet_EF6522F9 (0012E1B0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xEF6522F9 there holds a defined value
void ScrField_IsSet_EF6522F9(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012E1B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E1B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E1B5 push esi
    CallAt(c, R32(0x922214u), 0x0012E1BC);  // 0012E1B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E1BC add esp, 0x04
    if (c.eax != 0) {  // 0012E1C1 jz 0x0012E1D0
        Push(c, c.esi);  // 0012E1C3 push esi
        CallAt(c, 0x0011DB20, 0x0012E1C9);  // 0012E1C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E1C9 add esp, 0x04
        if (c.eax != 0) goto loc_0012E1D9;  // 0012E1CE jnz 0x0012E1D9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E1D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E1D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E1D7 pop esi
    return Ret(c);  // 0012E1D8 ret
loc_0012E1D9:
    Push(c, 0xEF6522F9u);  // 0012E1D9 push 0xEF6522F9
    c.ecx = c.eax;  // 0012E1DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E1E5);  // 0012E1E0 call 0x0011DB70
    if (c.eax != 0) {  // 0012E1E7 jz 0x0012E1ED
        c.eax = R32(c.eax);  // 0012E1E9 mov eax, [eax]
        goto loc_0012E1EF;  // 0012E1EB jmp 0x0012E1EF
    }
    c.eax = 0u;  // 0012E1ED xor eax, eax
loc_0012E1EF:
    Push(c, c.eax);  // 0012E1EF push eax
    CallAt(c, R32(0x922214u), 0x0012E1F6);  // 0012E1F0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E1F6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012E1FB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012E1FF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E202 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E204 pop esi
    return Ret(c);  // 0012E205 ret
}

// ScrField_Slot_E86F599A (0012E210): the slot of key 0xE86F599A in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_E86F599A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E210 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012E214 push eax
    CallAt(c, 0x0011DB20, 0x0012E21A);  // 0012E215 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012E21A add esp, 0x04
    if (c.eax == 0) {  // 0012E21F jnz 0x0012E226
        c.eax = 0x922E94u;  // 0012E221 mov eax, 0x922E94
    }
    Push(c, 0xE86F599Au);  // 0012E226 push 0xE86F599A
    c.ecx = c.eax;  // 0012E22B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012E232);  // 0012E22D call 0x00458DA0
    return Ret(c);  // 0012E232 ret
}

// ScrField_IsSet_E86F599A (0012E240): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE86F599A there holds a defined value
void ScrField_IsSet_E86F599A(X86Context& c) {
    Push(c, c.ecx);  // 0012E240 push ecx
    Push(c, c.esi);  // 0012E241 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012E242 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012E246 push esi
    CallAt(c, R32(0x922214u), 0x0012E24D);  // 0012E247 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E24D add esp, 0x04
    if (c.eax != 0) {  // 0012E252 jz 0x0012E261
        Push(c, c.esi);  // 0012E254 push esi
        CallAt(c, 0x0011DB20, 0x0012E25A);  // 0012E255 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E25A add esp, 0x04
        if (c.eax != 0) goto loc_0012E26B;  // 0012E25F jnz 0x0012E26B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012E261 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012E265 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E268 pop esi
    c.ecx = Pop(c);  // 0012E269 pop ecx
    return Ret(c);  // 0012E26A ret
loc_0012E26B:
    Push(c, 0xE86F599Au);  // 0012E26B push 0xE86F599A
    c.ecx = c.esp + 0x8u;  // 0012E270 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012E274 push ecx
    c.ecx = c.eax;  // 0012E275 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012E27C);  // 0012E277 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012E27C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012E27E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012E284 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012E287 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012E28B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012E292);  // 0012E28D call 0x0011D640
    c.eax = c.esi;  // 0012E292 mov eax, esi
    c.esi = Pop(c);  // 0012E294 pop esi
    c.ecx = Pop(c);  // 0012E295 pop ecx
    return Ret(c);  // 0012E296 ret
}

// ScrField_Default_18B0887B (0012E380): adds key 0x18B0887B to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_18B0887B(X86Context& c) {
    Push(c, c.ecx);  // 0012E380 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012E381 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012E385 push esi
    Push(c, c.eax);  // 0012E386 push eax
    CallAt(c, 0x0011DB20, 0x0012E38C);  // 0012E387 call 0x0011DB20
    c.esi = c.eax;  // 0012E38C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E38E add esp, 0x04
    if (c.esi == 0) {  // 0012E393 jnz 0x0012E39A
        c.esi = 0x922E94u;  // 0012E395 mov esi, 0x922E94
    }
    Push(c, 0x18B0887Bu);  // 0012E39A push 0x18B0887B
    c.ecx = c.esi;  // 0012E39F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E3A6);  // 0012E3A1 call 0x0011DB70
    if (c.eax == 0) {  // 0012E3A8 jnz 0x0012E3C5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012E3AA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012E3B0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012E3B4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012E3B8 push edx
        Push(c, 0x18B0887Bu);  // 0012E3B9 push 0x18B0887B
        c.ecx = c.esi;  // 0012E3BE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E3C5);  // 0012E3C0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E3C5 pop esi
    c.ecx = Pop(c);  // 0012E3C6 pop ecx
    return Ret(c);  // 0012E3C7 ret
}

// ScrField_IsSet_18B0887B (0012E3D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x18B0887B there holds a defined value
void ScrField_IsSet_18B0887B(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012E3D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E3D1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E3D5 push esi
    CallAt(c, R32(0x922214u), 0x0012E3DC);  // 0012E3D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E3DC add esp, 0x04
    if (c.eax != 0) {  // 0012E3E1 jz 0x0012E3F0
        Push(c, c.esi);  // 0012E3E3 push esi
        CallAt(c, 0x0011DB20, 0x0012E3E9);  // 0012E3E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E3E9 add esp, 0x04
        if (c.eax != 0) goto loc_0012E3F9;  // 0012E3EE jnz 0x0012E3F9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E3F0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E3F4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E3F7 pop esi
    return Ret(c);  // 0012E3F8 ret
loc_0012E3F9:
    Push(c, 0x18B0887Bu);  // 0012E3F9 push 0x18B0887B
    c.ecx = c.eax;  // 0012E3FE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E405);  // 0012E400 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012E407 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012E40D jz 0x0012E41E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012E40F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012E413 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E417 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E41A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E41C pop esi
        return Ret(c);  // 0012E41D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012E41E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012E422 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E426 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E429 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E42B pop esi
    return Ret(c);  // 0012E42C ret
}

// ScrField_Default_2F66B4D8 (0012E430): adds key 0x2F66B4D8 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_2F66B4D8(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E430 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E434 push esi
    Push(c, c.eax);  // 0012E435 push eax
    CallAt(c, 0x0011DB20, 0x0012E43B);  // 0012E436 call 0x0011DB20
    c.esi = c.eax;  // 0012E43B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E43D add esp, 0x04
    if (c.esi == 0) {  // 0012E442 jnz 0x0012E449
        c.esi = 0x922E94u;  // 0012E444 mov esi, 0x922E94
    }
    Push(c, 0x2F66B4D8u);  // 0012E449 push 0x2F66B4D8
    c.ecx = c.esi;  // 0012E44E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E455);  // 0012E450 call 0x0011DB70
    if (c.eax == 0) {  // 0012E457 jnz 0x0012E46B
        c.eax = R32(0x922EC0u);  // 0012E459 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012E45E push eax
        Push(c, 0x2F66B4D8u);  // 0012E45F push 0x2F66B4D8
        c.ecx = c.esi;  // 0012E464 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E46B);  // 0012E466 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E46B pop esi
    return Ret(c);  // 0012E46C ret
}

// ScrField_IsSet_2F66B4D8 (0012E470): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x2F66B4D8 there holds a defined value
void ScrField_IsSet_2F66B4D8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012E470 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E471 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E475 push esi
    CallAt(c, R32(0x922214u), 0x0012E47C);  // 0012E476 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E47C add esp, 0x04
    if (c.eax != 0) {  // 0012E481 jz 0x0012E490
        Push(c, c.esi);  // 0012E483 push esi
        CallAt(c, 0x0011DB20, 0x0012E489);  // 0012E484 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E489 add esp, 0x04
        if (c.eax != 0) goto loc_0012E499;  // 0012E48E jnz 0x0012E499
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E490 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E494 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E497 pop esi
    return Ret(c);  // 0012E498 ret
loc_0012E499:
    Push(c, 0x2F66B4D8u);  // 0012E499 push 0x2F66B4D8
    c.ecx = c.eax;  // 0012E49E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E4A5);  // 0012E4A0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012E4A7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012E4AD jz 0x0012E4BE
        c.eax = R32(c.eax);  // 0012E4AF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012E4B3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E4B7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E4BA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E4BC pop esi
        return Ret(c);  // 0012E4BD ret
    }
    c.eax = c.ecx;  // 0012E4BE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012E4C2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E4C6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E4C9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E4CB pop esi
    return Ret(c);  // 0012E4CC ret
}

// ScrField_Default_C904BB71 (0012E4D0): adds key 0xC904BB71 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_C904BB71(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E4D0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E4D4 push esi
    Push(c, c.eax);  // 0012E4D5 push eax
    CallAt(c, 0x0011DB20, 0x0012E4DB);  // 0012E4D6 call 0x0011DB20
    c.esi = c.eax;  // 0012E4DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E4DD add esp, 0x04
    if (c.esi == 0) {  // 0012E4E2 jnz 0x0012E4E9
        c.esi = 0x922E94u;  // 0012E4E4 mov esi, 0x922E94
    }
    Push(c, 0xC904BB71u);  // 0012E4E9 push 0xC904BB71
    c.ecx = c.esi;  // 0012E4EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E4F5);  // 0012E4F0 call 0x0011DB70
    if (c.eax == 0) {  // 0012E4F7 jnz 0x0012E50B
        c.eax = R32(0x922EC0u);  // 0012E4F9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012E4FE push eax
        Push(c, 0xC904BB71u);  // 0012E4FF push 0xC904BB71
        c.ecx = c.esi;  // 0012E504 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E50B);  // 0012E506 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E50B pop esi
    return Ret(c);  // 0012E50C ret
}

// ScrField_Slot_D70ABFB1 (0012E570): the slot of key 0xD70ABFB1 in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_D70ABFB1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E570 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012E574 push eax
    CallAt(c, 0x0011DB20, 0x0012E57A);  // 0012E575 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012E57A add esp, 0x04
    if (c.eax == 0) {  // 0012E57F jnz 0x0012E586
        c.eax = 0x922E94u;  // 0012E581 mov eax, 0x922E94
    }
    Push(c, 0xD70ABFB1u);  // 0012E586 push 0xD70ABFB1
    c.ecx = c.eax;  // 0012E58B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012E592);  // 0012E58D call 0x00458DA0
    return Ret(c);  // 0012E592 ret
}

// ScrField_IsSet_D70ABFB1 (0012E5A0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xD70ABFB1 there holds a defined value
void ScrField_IsSet_D70ABFB1(X86Context& c) {
    Push(c, c.ecx);  // 0012E5A0 push ecx
    Push(c, c.esi);  // 0012E5A1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012E5A2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012E5A6 push esi
    CallAt(c, R32(0x922214u), 0x0012E5AD);  // 0012E5A7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E5AD add esp, 0x04
    if (c.eax != 0) {  // 0012E5B2 jz 0x0012E5C1
        Push(c, c.esi);  // 0012E5B4 push esi
        CallAt(c, 0x0011DB20, 0x0012E5BA);  // 0012E5B5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E5BA add esp, 0x04
        if (c.eax != 0) goto loc_0012E5CB;  // 0012E5BF jnz 0x0012E5CB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012E5C1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012E5C5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E5C8 pop esi
    c.ecx = Pop(c);  // 0012E5C9 pop ecx
    return Ret(c);  // 0012E5CA ret
loc_0012E5CB:
    Push(c, 0xD70ABFB1u);  // 0012E5CB push 0xD70ABFB1
    c.ecx = c.esp + 0x8u;  // 0012E5D0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012E5D4 push ecx
    c.ecx = c.eax;  // 0012E5D5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012E5DC);  // 0012E5D7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012E5DC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012E5DE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012E5E4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012E5E7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012E5EB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012E5F2);  // 0012E5ED call 0x0011D640
    c.eax = c.esi;  // 0012E5F2 mov eax, esi
    c.esi = Pop(c);  // 0012E5F4 pop esi
    c.ecx = Pop(c);  // 0012E5F5 pop ecx
    return Ret(c);  // 0012E5F6 ret
}

// ScrField_Default_185CAC5B (0012E600): adds key 0x185CAC5B to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_185CAC5B(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E600 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E604 push esi
    Push(c, c.eax);  // 0012E605 push eax
    CallAt(c, 0x0011DB20, 0x0012E60B);  // 0012E606 call 0x0011DB20
    c.esi = c.eax;  // 0012E60B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E60D add esp, 0x04
    if (c.esi == 0) {  // 0012E612 jnz 0x0012E619
        c.esi = 0x922E94u;  // 0012E614 mov esi, 0x922E94
    }
    Push(c, 0x185CAC5Bu);  // 0012E619 push 0x185CAC5B
    c.ecx = c.esi;  // 0012E61E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E625);  // 0012E620 call 0x0011DB70
    if (c.eax == 0) {  // 0012E627 jnz 0x0012E63B
        c.eax = R32(0x922EC0u);  // 0012E629 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012E62E push eax
        Push(c, 0x185CAC5Bu);  // 0012E62F push 0x185CAC5B
        c.ecx = c.esi;  // 0012E634 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E63B);  // 0012E636 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E63B pop esi
    return Ret(c);  // 0012E63C ret
}

// ScrField_IsSet_185CAC5B (0012E640): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x185CAC5B there holds a defined value
void ScrField_IsSet_185CAC5B(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012E640 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E641 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E645 push esi
    CallAt(c, R32(0x922214u), 0x0012E64C);  // 0012E646 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E64C add esp, 0x04
    if (c.eax != 0) {  // 0012E651 jz 0x0012E660
        Push(c, c.esi);  // 0012E653 push esi
        CallAt(c, 0x0011DB20, 0x0012E659);  // 0012E654 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E659 add esp, 0x04
        if (c.eax != 0) goto loc_0012E669;  // 0012E65E jnz 0x0012E669
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E660 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E664 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E667 pop esi
    return Ret(c);  // 0012E668 ret
loc_0012E669:
    Push(c, 0x185CAC5Bu);  // 0012E669 push 0x185CAC5B
    c.ecx = c.eax;  // 0012E66E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E675);  // 0012E670 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012E677 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012E67D jz 0x0012E68E
        c.eax = R32(c.eax);  // 0012E67F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012E683 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E687 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E68A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E68C pop esi
        return Ret(c);  // 0012E68D ret
    }
    c.eax = c.ecx;  // 0012E68E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012E692 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E696 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E699 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E69B pop esi
    return Ret(c);  // 0012E69C ret
}

// ScrField_Default_185DADCA (0012E6A0): adds key 0x185DADCA to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_185DADCA(X86Context& c) {
    Push(c, c.ecx);  // 0012E6A0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012E6A1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012E6A5 push esi
    Push(c, c.eax);  // 0012E6A6 push eax
    CallAt(c, 0x0011DB20, 0x0012E6AC);  // 0012E6A7 call 0x0011DB20
    c.esi = c.eax;  // 0012E6AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E6AE add esp, 0x04
    if (c.esi == 0) {  // 0012E6B3 jnz 0x0012E6BA
        c.esi = 0x922E94u;  // 0012E6B5 mov esi, 0x922E94
    }
    Push(c, 0x185DADCAu);  // 0012E6BA push 0x185DADCA
    c.ecx = c.esi;  // 0012E6BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E6C6);  // 0012E6C1 call 0x0011DB70
    if (c.eax == 0) {  // 0012E6C8 jnz 0x0012E6E5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012E6CA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012E6D0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012E6D4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012E6D8 push edx
        Push(c, 0x185DADCAu);  // 0012E6D9 push 0x185DADCA
        c.ecx = c.esi;  // 0012E6DE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E6E5);  // 0012E6E0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E6E5 pop esi
    c.ecx = Pop(c);  // 0012E6E6 pop ecx
    return Ret(c);  // 0012E6E7 ret
}

// ScrField_IsSet_185DADCA (0012E6F0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x185DADCA there holds a defined value
void ScrField_IsSet_185DADCA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012E6F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E6F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E6F5 push esi
    CallAt(c, R32(0x922214u), 0x0012E6FC);  // 0012E6F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E6FC add esp, 0x04
    if (c.eax != 0) {  // 0012E701 jz 0x0012E710
        Push(c, c.esi);  // 0012E703 push esi
        CallAt(c, 0x0011DB20, 0x0012E709);  // 0012E704 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E709 add esp, 0x04
        if (c.eax != 0) goto loc_0012E719;  // 0012E70E jnz 0x0012E719
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E710 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E714 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E717 pop esi
    return Ret(c);  // 0012E718 ret
loc_0012E719:
    Push(c, 0x185DADCAu);  // 0012E719 push 0x185DADCA
    c.ecx = c.eax;  // 0012E71E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E725);  // 0012E720 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012E727 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012E72D jz 0x0012E73E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012E72F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012E733 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E737 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E73A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E73C pop esi
        return Ret(c);  // 0012E73D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012E73E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012E742 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E746 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E749 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E74B pop esi
    return Ret(c);  // 0012E74C ret
}

// ScrField_Default_6DCB7C56 (0012E750): adds key 0x6DCB7C56 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_6DCB7C56(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E750 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E754 push esi
    Push(c, c.eax);  // 0012E755 push eax
    CallAt(c, 0x0011DB20, 0x0012E75B);  // 0012E756 call 0x0011DB20
    c.esi = c.eax;  // 0012E75B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E75D add esp, 0x04
    if (c.esi == 0) {  // 0012E762 jnz 0x0012E769
        c.esi = 0x922E94u;  // 0012E764 mov esi, 0x922E94
    }
    Push(c, 0x6DCB7C56u);  // 0012E769 push 0x6DCB7C56
    c.ecx = c.esi;  // 0012E76E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E775);  // 0012E770 call 0x0011DB70
    if (c.eax == 0) {  // 0012E777 jnz 0x0012E786
        Push(c, c.eax);  // 0012E779 push eax
        Push(c, 0x6DCB7C56u);  // 0012E77A push 0x6DCB7C56
        c.ecx = c.esi;  // 0012E77F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E786);  // 0012E781 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E786 pop esi
    return Ret(c);  // 0012E787 ret
}

// ScrField_IsSet_6DCB7C56 (0012E790): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x6DCB7C56 there holds a defined value
void ScrField_IsSet_6DCB7C56(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012E790 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E791 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E795 push esi
    CallAt(c, R32(0x922214u), 0x0012E79C);  // 0012E796 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E79C add esp, 0x04
    if (c.eax != 0) {  // 0012E7A1 jz 0x0012E7B0
        Push(c, c.esi);  // 0012E7A3 push esi
        CallAt(c, 0x0011DB20, 0x0012E7A9);  // 0012E7A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E7A9 add esp, 0x04
        if (c.eax != 0) goto loc_0012E7B9;  // 0012E7AE jnz 0x0012E7B9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E7B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E7B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E7B7 pop esi
    return Ret(c);  // 0012E7B8 ret
loc_0012E7B9:
    Push(c, 0x6DCB7C56u);  // 0012E7B9 push 0x6DCB7C56
    c.ecx = c.eax;  // 0012E7BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E7C5);  // 0012E7C0 call 0x0011DB70
    if (c.eax == 0) goto loc_0012E7E6;  // 0012E7C7 jz 0x0012E7E6
    c.eax = R32(c.eax);  // 0012E7C9 mov eax, [eax]
    if (c.eax == 0) goto loc_0012E7E6;  // 0012E7CD jz 0x0012E7E6
    if (c.eax == 0xFFFFFFFFu) goto loc_0012E7E6;  // 0012E7D2 jz 0x0012E7E6
    c.eax = 0x1u;  // 0012E7D4 mov eax, 0x01
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012E7DB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012E7DF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E7E2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E7E4 pop esi
    return Ret(c);  // 0012E7E5 ret
loc_0012E7E6:
    c.eax = 0u;  // 0012E7E6 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012E7EA mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012E7EE setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E7F1 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E7F3 pop esi
    return Ret(c);  // 0012E7F4 ret
}

// ScrField_Default_2F31323B (0012E800): adds key 0x2F31323B to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_2F31323B(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E800 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E804 push esi
    Push(c, c.eax);  // 0012E805 push eax
    CallAt(c, 0x0011DB20, 0x0012E80B);  // 0012E806 call 0x0011DB20
    c.esi = c.eax;  // 0012E80B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E80D add esp, 0x04
    if (c.esi == 0) {  // 0012E812 jnz 0x0012E819
        c.esi = 0x922E94u;  // 0012E814 mov esi, 0x922E94
    }
    Push(c, 0x2F31323Bu);  // 0012E819 push 0x2F31323B
    c.ecx = c.esi;  // 0012E81E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E825);  // 0012E820 call 0x0011DB70
    if (c.eax == 0) {  // 0012E827 jnz 0x0012E836
        Push(c, c.eax);  // 0012E829 push eax
        Push(c, 0x2F31323Bu);  // 0012E82A push 0x2F31323B
        c.ecx = c.esi;  // 0012E82F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E836);  // 0012E831 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E836 pop esi
    return Ret(c);  // 0012E837 ret
}

// ScrField_Default_B330B301 (0012E840): adds key 0xB330B301 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_B330B301(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E840 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012E844 push esi
    Push(c, c.eax);  // 0012E845 push eax
    CallAt(c, 0x0011DB20, 0x0012E84B);  // 0012E846 call 0x0011DB20
    c.esi = c.eax;  // 0012E84B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E84D add esp, 0x04
    if (c.esi == 0) {  // 0012E852 jnz 0x0012E859
        c.esi = 0x922E94u;  // 0012E854 mov esi, 0x922E94
    }
    Push(c, 0xB330B301u);  // 0012E859 push 0xB330B301
    c.ecx = c.esi;  // 0012E85E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E865);  // 0012E860 call 0x0011DB70
    if (c.eax == 0) {  // 0012E867 jnz 0x0012E87B
        c.eax = R32(0x922EC0u);  // 0012E869 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012E86E push eax
        Push(c, 0xB330B301u);  // 0012E86F push 0xB330B301
        c.ecx = c.esi;  // 0012E874 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E87B);  // 0012E876 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E87B pop esi
    return Ret(c);  // 0012E87C ret
}

// ScrField_IsSet_B330B301 (0012E880): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xB330B301 there holds a defined value
void ScrField_IsSet_B330B301(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012E880 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E881 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E885 push esi
    CallAt(c, R32(0x922214u), 0x0012E88C);  // 0012E886 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E88C add esp, 0x04
    if (c.eax != 0) {  // 0012E891 jz 0x0012E8A0
        Push(c, c.esi);  // 0012E893 push esi
        CallAt(c, 0x0011DB20, 0x0012E899);  // 0012E894 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E899 add esp, 0x04
        if (c.eax != 0) goto loc_0012E8A9;  // 0012E89E jnz 0x0012E8A9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E8A0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E8A4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E8A7 pop esi
    return Ret(c);  // 0012E8A8 ret
loc_0012E8A9:
    Push(c, 0xB330B301u);  // 0012E8A9 push 0xB330B301
    c.ecx = c.eax;  // 0012E8AE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E8B5);  // 0012E8B0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012E8B7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012E8BD jz 0x0012E8CE
        c.eax = R32(c.eax);  // 0012E8BF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012E8C3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E8C7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E8CA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E8CC pop esi
        return Ret(c);  // 0012E8CD ret
    }
    c.eax = c.ecx;  // 0012E8CE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012E8D2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E8D6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E8D9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E8DB pop esi
    return Ret(c);  // 0012E8DC ret
}

// ScrField_Default_217D7784 (0012E8E0): adds key 0x217D7784 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_217D7784(X86Context& c) {
    Push(c, c.ecx);  // 0012E8E0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012E8E1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012E8E5 push esi
    Push(c, c.eax);  // 0012E8E6 push eax
    CallAt(c, 0x0011DB20, 0x0012E8EC);  // 0012E8E7 call 0x0011DB20
    c.esi = c.eax;  // 0012E8EC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012E8EE add esp, 0x04
    if (c.esi == 0) {  // 0012E8F3 jnz 0x0012E8FA
        c.esi = 0x922E94u;  // 0012E8F5 mov esi, 0x922E94
    }
    Push(c, 0x217D7784u);  // 0012E8FA push 0x217D7784
    c.ecx = c.esi;  // 0012E8FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012E906);  // 0012E901 call 0x0011DB70
    if (c.eax == 0) {  // 0012E908 jnz 0x0012E925
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012E90A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012E910 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012E914 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012E918 push edx
        Push(c, 0x217D7784u);  // 0012E919 push 0x217D7784
        c.ecx = c.esi;  // 0012E91E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012E925);  // 0012E920 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012E925 pop esi
    c.ecx = Pop(c);  // 0012E926 pop ecx
    return Ret(c);  // 0012E927 ret
}

// ScrField_IsSet_217D7784 (0012E930): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x217D7784 there holds a defined value
void ScrField_IsSet_217D7784(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012E930 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012E931 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012E935 push esi
    CallAt(c, R32(0x922214u), 0x0012E93C);  // 0012E936 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E93C add esp, 0x04
    if (c.eax != 0) {  // 0012E941 jz 0x0012E950
        Push(c, c.esi);  // 0012E943 push esi
        CallAt(c, 0x0011DB20, 0x0012E949);  // 0012E944 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E949 add esp, 0x04
        if (c.eax != 0) goto loc_0012E959;  // 0012E94E jnz 0x0012E959
    }
    c.eax = R32(c.esp + 0x8u);  // 0012E950 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012E954 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E957 pop esi
    return Ret(c);  // 0012E958 ret
loc_0012E959:
    Push(c, 0x217D7784u);  // 0012E959 push 0x217D7784
    c.ecx = c.eax;  // 0012E95E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012E965);  // 0012E960 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012E967 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012E96D jz 0x0012E97E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012E96F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012E973 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E977 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E97A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012E97C pop esi
        return Ret(c);  // 0012E97D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012E97E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012E982 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012E986 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012E989 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012E98B pop esi
    return Ret(c);  // 0012E98C ret
}

// ScrField_Slot_DFE2186C (0012E990): the slot of key 0xDFE2186C in the entity's script table (0x458DA0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_DFE2186C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012E990 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0012E994 push eax
    CallAt(c, 0x0011DB20, 0x0012E99A);  // 0012E995 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012E99A add esp, 0x04
    if (c.eax == 0) {  // 0012E99F jnz 0x0012E9A6
        c.eax = 0x922E94u;  // 0012E9A1 mov eax, 0x922E94
    }
    Push(c, 0xDFE2186Cu);  // 0012E9A6 push 0xDFE2186C
    c.ecx = c.eax;  // 0012E9AB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012E9B2);  // 0012E9AD call 0x00458DA0
    return Ret(c);  // 0012E9B2 ret
}

// ScrField_IsSet_DFE2186C (0012E9C0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xDFE2186C there holds a defined value
void ScrField_IsSet_DFE2186C(X86Context& c) {
    Push(c, c.ecx);  // 0012E9C0 push ecx
    Push(c, c.esi);  // 0012E9C1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012E9C2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012E9C6 push esi
    CallAt(c, R32(0x922214u), 0x0012E9CD);  // 0012E9C7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012E9CD add esp, 0x04
    if (c.eax != 0) {  // 0012E9D2 jz 0x0012E9E1
        Push(c, c.esi);  // 0012E9D4 push esi
        CallAt(c, 0x0011DB20, 0x0012E9DA);  // 0012E9D5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012E9DA add esp, 0x04
        if (c.eax != 0) goto loc_0012E9EB;  // 0012E9DF jnz 0x0012E9EB
    }
    c.eax = R32(c.esp + 0xCu);  // 0012E9E1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012E9E5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012E9E8 pop esi
    c.ecx = Pop(c);  // 0012E9E9 pop ecx
    return Ret(c);  // 0012E9EA ret
loc_0012E9EB:
    Push(c, 0xDFE2186Cu);  // 0012E9EB push 0xDFE2186C
    c.ecx = c.esp + 0x8u;  // 0012E9F0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0012E9F4 push ecx
    c.ecx = c.eax;  // 0012E9F5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0012E9FC);  // 0012E9F7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0012E9FC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0012E9FE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0012EA04 setnz dl
    c.ecx = c.esp + 0x4u;  // 0012EA07 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0012EA0B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0012EA12);  // 0012EA0D call 0x0011D640
    c.eax = c.esi;  // 0012EA12 mov eax, esi
    c.esi = Pop(c);  // 0012EA14 pop esi
    c.ecx = Pop(c);  // 0012EA15 pop ecx
    return Ret(c);  // 0012EA16 ret
}

// ScrField_Default_DA24DBE7 (0012EA20): adds key 0xDA24DBE7 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_DA24DBE7(X86Context& c) {
    Push(c, c.ecx);  // 0012EA20 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012EA21 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012EA25 push esi
    Push(c, c.eax);  // 0012EA26 push eax
    CallAt(c, 0x0011DB20, 0x0012EA2C);  // 0012EA27 call 0x0011DB20
    c.esi = c.eax;  // 0012EA2C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EA2E add esp, 0x04
    if (c.esi == 0) {  // 0012EA33 jnz 0x0012EA3A
        c.esi = 0x922E94u;  // 0012EA35 mov esi, 0x922E94
    }
    Push(c, 0xDA24DBE7u);  // 0012EA3A push 0xDA24DBE7
    c.ecx = c.esi;  // 0012EA3F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EA46);  // 0012EA41 call 0x0011DB70
    if (c.eax == 0) {  // 0012EA48 jnz 0x0012EA5F
        c.ecx = c.esp + 0x4u;  // 0012EA4A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012EA4E push ecx
        Push(c, 0xDA24DBE7u);  // 0012EA4F push 0xDA24DBE7
        c.ecx = c.esi;  // 0012EA54 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012EA56 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012EA5F);  // 0012EA5A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012EA5F pop esi
    c.ecx = Pop(c);  // 0012EA60 pop ecx
    return Ret(c);  // 0012EA61 ret
}

// ScrField_IsSet_DA24DBE7 (0012EA70): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xDA24DBE7 there holds a defined value
void ScrField_IsSet_DA24DBE7(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012EA70 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012EA71 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012EA75 push esi
    CallAt(c, R32(0x922214u), 0x0012EA7C);  // 0012EA76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EA7C add esp, 0x04
    if (c.eax != 0) {  // 0012EA81 jz 0x0012EA90
        Push(c, c.esi);  // 0012EA83 push esi
        CallAt(c, 0x0011DB20, 0x0012EA89);  // 0012EA84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012EA89 add esp, 0x04
        if (c.eax != 0) goto loc_0012EA99;  // 0012EA8E jnz 0x0012EA99
    }
    c.eax = R32(c.esp + 0x8u);  // 0012EA90 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012EA94 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012EA97 pop esi
    return Ret(c);  // 0012EA98 ret
loc_0012EA99:
    Push(c, 0xDA24DBE7u);  // 0012EA99 push 0xDA24DBE7
    c.ecx = c.eax;  // 0012EA9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012EAA5);  // 0012EAA0 call 0x0011DB70
    if (c.eax != 0) {  // 0012EAA7 jz 0x0012EAAD
        c.eax = R32(c.eax);  // 0012EAA9 mov eax, [eax]
        goto loc_0012EAAF;  // 0012EAAB jmp 0x0012EAAF
    }
    c.eax = 0u;  // 0012EAAD xor eax, eax
loc_0012EAAF:
    Push(c, c.eax);  // 0012EAAF push eax
    CallAt(c, R32(0x922214u), 0x0012EAB6);  // 0012EAB0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EAB6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012EABB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012EABF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EAC2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EAC4 pop esi
    return Ret(c);  // 0012EAC5 ret
}

// ScrField_Default_262B2A4B (0012EAD0): adds key 0x262B2A4B to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_262B2A4B(X86Context& c) {
    Push(c, c.ecx);  // 0012EAD0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012EAD1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012EAD5 push esi
    Push(c, c.eax);  // 0012EAD6 push eax
    CallAt(c, 0x0011DB20, 0x0012EADC);  // 0012EAD7 call 0x0011DB20
    c.esi = c.eax;  // 0012EADC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EADE add esp, 0x04
    if (c.esi == 0) {  // 0012EAE3 jnz 0x0012EAEA
        c.esi = 0x922E94u;  // 0012EAE5 mov esi, 0x922E94
    }
    Push(c, 0x262B2A4Bu);  // 0012EAEA push 0x262B2A4B
    c.ecx = c.esi;  // 0012EAEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EAF6);  // 0012EAF1 call 0x0011DB70
    if (c.eax == 0) {  // 0012EAF8 jnz 0x0012EB15
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EAFA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012EB00 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012EB04 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012EB08 push edx
        Push(c, 0x262B2A4Bu);  // 0012EB09 push 0x262B2A4B
        c.ecx = c.esi;  // 0012EB0E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012EB15);  // 0012EB10 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012EB15 pop esi
    c.ecx = Pop(c);  // 0012EB16 pop ecx
    return Ret(c);  // 0012EB17 ret
}

// ScrField_IsSet_262B2A4B (0012EB20): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x262B2A4B there holds a defined value
void ScrField_IsSet_262B2A4B(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012EB20 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012EB21 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012EB25 push esi
    CallAt(c, R32(0x922214u), 0x0012EB2C);  // 0012EB26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EB2C add esp, 0x04
    if (c.eax != 0) {  // 0012EB31 jz 0x0012EB40
        Push(c, c.esi);  // 0012EB33 push esi
        CallAt(c, 0x0011DB20, 0x0012EB39);  // 0012EB34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012EB39 add esp, 0x04
        if (c.eax != 0) goto loc_0012EB49;  // 0012EB3E jnz 0x0012EB49
    }
    c.eax = R32(c.esp + 0x8u);  // 0012EB40 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012EB44 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012EB47 pop esi
    return Ret(c);  // 0012EB48 ret
loc_0012EB49:
    Push(c, 0x262B2A4Bu);  // 0012EB49 push 0x262B2A4B
    c.ecx = c.eax;  // 0012EB4E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012EB55);  // 0012EB50 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EB57 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012EB5D jz 0x0012EB6E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012EB5F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012EB63 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EB67 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EB6A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012EB6C pop esi
        return Ret(c);  // 0012EB6D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012EB6E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012EB72 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EB76 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EB79 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EB7B pop esi
    return Ret(c);  // 0012EB7C ret
}

// ScrField_Default_B2F8556F (0012EB80): adds key 0xB2F8556F to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_B2F8556F(X86Context& c) {
    Push(c, c.ecx);  // 0012EB80 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012EB81 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012EB85 push esi
    Push(c, c.eax);  // 0012EB86 push eax
    CallAt(c, 0x0011DB20, 0x0012EB8C);  // 0012EB87 call 0x0011DB20
    c.esi = c.eax;  // 0012EB8C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EB8E add esp, 0x04
    if (c.esi == 0) {  // 0012EB93 jnz 0x0012EB9A
        c.esi = 0x922E94u;  // 0012EB95 mov esi, 0x922E94
    }
    Push(c, 0xB2F8556Fu);  // 0012EB9A push 0xB2F8556F
    c.ecx = c.esi;  // 0012EB9F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EBA6);  // 0012EBA1 call 0x0011DB70
    if (c.eax == 0) {  // 0012EBA8 jnz 0x0012EBC5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EBAA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012EBB0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012EBB4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012EBB8 push edx
        Push(c, 0xB2F8556Fu);  // 0012EBB9 push 0xB2F8556F
        c.ecx = c.esi;  // 0012EBBE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012EBC5);  // 0012EBC0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012EBC5 pop esi
    c.ecx = Pop(c);  // 0012EBC6 pop ecx
    return Ret(c);  // 0012EBC7 ret
}

// ScrField_Default_86550BE (0012EC70): adds key 0x86550BE to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_86550BE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012EC70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012EC74 push esi
    Push(c, c.eax);  // 0012EC75 push eax
    CallAt(c, 0x0011DB20, 0x0012EC7B);  // 0012EC76 call 0x0011DB20
    c.esi = c.eax;  // 0012EC7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EC7D add esp, 0x04
    if (c.esi == 0) {  // 0012EC82 jnz 0x0012EC89
        c.esi = 0x922E94u;  // 0012EC84 mov esi, 0x922E94
    }
    Push(c, 0x86550BEu);  // 0012EC89 push 0x86550BE
    c.ecx = c.esi;  // 0012EC8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EC95);  // 0012EC90 call 0x0011DB70
    if (c.eax == 0) {  // 0012EC97 jnz 0x0012ECAB
        c.eax = R32(0x922EC0u);  // 0012EC99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012EC9E push eax
        Push(c, 0x86550BEu);  // 0012EC9F push 0x86550BE
        c.ecx = c.esi;  // 0012ECA4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012ECAB);  // 0012ECA6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012ECAB pop esi
    return Ret(c);  // 0012ECAC ret
}

// ScrField_IsSet_86550BE (0012ECB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x86550BE there holds a defined value
void ScrField_IsSet_86550BE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012ECB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012ECB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012ECB5 push esi
    CallAt(c, R32(0x922214u), 0x0012ECBC);  // 0012ECB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012ECBC add esp, 0x04
    if (c.eax != 0) {  // 0012ECC1 jz 0x0012ECD0
        Push(c, c.esi);  // 0012ECC3 push esi
        CallAt(c, 0x0011DB20, 0x0012ECC9);  // 0012ECC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012ECC9 add esp, 0x04
        if (c.eax != 0) goto loc_0012ECD9;  // 0012ECCE jnz 0x0012ECD9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012ECD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012ECD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012ECD7 pop esi
    return Ret(c);  // 0012ECD8 ret
loc_0012ECD9:
    Push(c, 0x86550BEu);  // 0012ECD9 push 0x86550BE
    c.ecx = c.eax;  // 0012ECDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012ECE5);  // 0012ECE0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012ECE7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012ECED jz 0x0012ECFE
        c.eax = R32(c.eax);  // 0012ECEF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012ECF3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012ECF7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012ECFA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012ECFC pop esi
        return Ret(c);  // 0012ECFD ret
    }
    c.eax = c.ecx;  // 0012ECFE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012ED02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012ED06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012ED09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012ED0B pop esi
    return Ret(c);  // 0012ED0C ret
}

// ScrField_Default_EEAD8089 (0012ED10): adds key 0xEEAD8089 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_EEAD8089(X86Context& c) {
    Push(c, c.ecx);  // 0012ED10 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012ED11 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012ED15 push esi
    Push(c, c.eax);  // 0012ED16 push eax
    CallAt(c, 0x0011DB20, 0x0012ED1C);  // 0012ED17 call 0x0011DB20
    c.esi = c.eax;  // 0012ED1C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012ED1E add esp, 0x04
    if (c.esi == 0) {  // 0012ED23 jnz 0x0012ED2A
        c.esi = 0x922E94u;  // 0012ED25 mov esi, 0x922E94
    }
    Push(c, 0xEEAD8089u);  // 0012ED2A push 0xEEAD8089
    c.ecx = c.esi;  // 0012ED2F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012ED36);  // 0012ED31 call 0x0011DB70
    if (c.eax == 0) {  // 0012ED38 jnz 0x0012ED4F
        c.ecx = c.esp + 0x4u;  // 0012ED3A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012ED3E push ecx
        Push(c, 0xEEAD8089u);  // 0012ED3F push 0xEEAD8089
        c.ecx = c.esi;  // 0012ED44 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012ED46 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012ED4F);  // 0012ED4A call 0x00458E10
    }
    c.esi = Pop(c);  // 0012ED4F pop esi
    c.ecx = Pop(c);  // 0012ED50 pop ecx
    return Ret(c);  // 0012ED51 ret
}

// ScrField_IsSet_EEAD8089 (0012ED60): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xEEAD8089 there holds a defined value
void ScrField_IsSet_EEAD8089(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012ED60 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012ED61 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012ED65 push esi
    CallAt(c, R32(0x922214u), 0x0012ED6C);  // 0012ED66 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012ED6C add esp, 0x04
    if (c.eax != 0) {  // 0012ED71 jz 0x0012ED80
        Push(c, c.esi);  // 0012ED73 push esi
        CallAt(c, 0x0011DB20, 0x0012ED79);  // 0012ED74 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012ED79 add esp, 0x04
        if (c.eax != 0) goto loc_0012ED89;  // 0012ED7E jnz 0x0012ED89
    }
    c.eax = R32(c.esp + 0x8u);  // 0012ED80 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012ED84 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012ED87 pop esi
    return Ret(c);  // 0012ED88 ret
loc_0012ED89:
    Push(c, 0xEEAD8089u);  // 0012ED89 push 0xEEAD8089
    c.ecx = c.eax;  // 0012ED8E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012ED95);  // 0012ED90 call 0x0011DB70
    if (c.eax != 0) {  // 0012ED97 jz 0x0012ED9D
        c.eax = R32(c.eax);  // 0012ED99 mov eax, [eax]
        goto loc_0012ED9F;  // 0012ED9B jmp 0x0012ED9F
    }
    c.eax = 0u;  // 0012ED9D xor eax, eax
loc_0012ED9F:
    Push(c, c.eax);  // 0012ED9F push eax
    CallAt(c, R32(0x922214u), 0x0012EDA6);  // 0012EDA0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EDA6 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012EDAB mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012EDAF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EDB2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EDB4 pop esi
    return Ret(c);  // 0012EDB5 ret
}

// ScrField_Default_28667A5B (0012EDC0): adds key 0x28667A5B to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_28667A5B(X86Context& c) {
    Push(c, c.ecx);  // 0012EDC0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012EDC1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012EDC5 push esi
    Push(c, c.eax);  // 0012EDC6 push eax
    CallAt(c, 0x0011DB20, 0x0012EDCC);  // 0012EDC7 call 0x0011DB20
    c.esi = c.eax;  // 0012EDCC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EDCE add esp, 0x04
    if (c.esi == 0) {  // 0012EDD3 jnz 0x0012EDDA
        c.esi = 0x922E94u;  // 0012EDD5 mov esi, 0x922E94
    }
    Push(c, 0x28667A5Bu);  // 0012EDDA push 0x28667A5B
    c.ecx = c.esi;  // 0012EDDF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EDE6);  // 0012EDE1 call 0x0011DB70
    if (c.eax == 0) {  // 0012EDE8 jnz 0x0012EDFF
        c.ecx = c.esp + 0x4u;  // 0012EDEA lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012EDEE push ecx
        Push(c, 0x28667A5Bu);  // 0012EDEF push 0x28667A5B
        c.ecx = c.esi;  // 0012EDF4 mov ecx, esi
        W32(c.esp + 0xCu, c.eax);  // 0012EDF6 mov [esp+0x0C], eax
        CallAt(c, 0x00458E10, 0x0012EDFF);  // 0012EDFA call 0x00458E10
    }
    c.esi = Pop(c);  // 0012EDFF pop esi
    c.ecx = Pop(c);  // 0012EE00 pop ecx
    return Ret(c);  // 0012EE01 ret
}

// ScrField_IsSet_28667A5B (0012EE10): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x28667A5B there holds a defined value
void ScrField_IsSet_28667A5B(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0012EE10 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012EE11 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012EE15 push esi
    CallAt(c, R32(0x922214u), 0x0012EE1C);  // 0012EE16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EE1C add esp, 0x04
    if (c.eax != 0) {  // 0012EE21 jz 0x0012EE30
        Push(c, c.esi);  // 0012EE23 push esi
        CallAt(c, 0x0011DB20, 0x0012EE29);  // 0012EE24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012EE29 add esp, 0x04
        if (c.eax != 0) goto loc_0012EE39;  // 0012EE2E jnz 0x0012EE39
    }
    c.eax = R32(c.esp + 0x8u);  // 0012EE30 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012EE34 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012EE37 pop esi
    return Ret(c);  // 0012EE38 ret
loc_0012EE39:
    Push(c, 0x28667A5Bu);  // 0012EE39 push 0x28667A5B
    c.ecx = c.eax;  // 0012EE3E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012EE45);  // 0012EE40 call 0x0011DB70
    if (c.eax != 0) {  // 0012EE47 jz 0x0012EE4D
        c.eax = R32(c.eax);  // 0012EE49 mov eax, [eax]
        goto loc_0012EE4F;  // 0012EE4B jmp 0x0012EE4F
    }
    c.eax = 0u;  // 0012EE4D xor eax, eax
loc_0012EE4F:
    Push(c, c.eax);  // 0012EE4F push eax
    CallAt(c, R32(0x922214u), 0x0012EE56);  // 0012EE50 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EE56 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0012EE5B mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012EE5F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EE62 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EE64 pop esi
    return Ret(c);  // 0012EE65 ret
}

// ScrField_Default_CD84C908 (0012EE70): adds key 0xCD84C908 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_CD84C908(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012EE70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012EE74 push esi
    Push(c, c.eax);  // 0012EE75 push eax
    CallAt(c, 0x0011DB20, 0x0012EE7B);  // 0012EE76 call 0x0011DB20
    c.esi = c.eax;  // 0012EE7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EE7D add esp, 0x04
    if (c.esi == 0) {  // 0012EE82 jnz 0x0012EE89
        c.esi = 0x922E94u;  // 0012EE84 mov esi, 0x922E94
    }
    Push(c, 0xCD84C908u);  // 0012EE89 push 0xCD84C908
    c.ecx = c.esi;  // 0012EE8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EE95);  // 0012EE90 call 0x0011DB70
    if (c.eax == 0) {  // 0012EE97 jnz 0x0012EEAB
        c.eax = R32(0x922EC0u);  // 0012EE99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012EE9E push eax
        Push(c, 0xCD84C908u);  // 0012EE9F push 0xCD84C908
        c.ecx = c.esi;  // 0012EEA4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012EEAB);  // 0012EEA6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012EEAB pop esi
    return Ret(c);  // 0012EEAC ret
}

// ScrField_IsSet_CD84C908 (0012EEB0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xCD84C908 there holds a defined value
void ScrField_IsSet_CD84C908(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012EEB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012EEB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012EEB5 push esi
    CallAt(c, R32(0x922214u), 0x0012EEBC);  // 0012EEB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EEBC add esp, 0x04
    if (c.eax != 0) {  // 0012EEC1 jz 0x0012EED0
        Push(c, c.esi);  // 0012EEC3 push esi
        CallAt(c, 0x0011DB20, 0x0012EEC9);  // 0012EEC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012EEC9 add esp, 0x04
        if (c.eax != 0) goto loc_0012EED9;  // 0012EECE jnz 0x0012EED9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012EED0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012EED4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012EED7 pop esi
    return Ret(c);  // 0012EED8 ret
loc_0012EED9:
    Push(c, 0xCD84C908u);  // 0012EED9 push 0xCD84C908
    c.ecx = c.eax;  // 0012EEDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012EEE5);  // 0012EEE0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012EEE7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012EEED jz 0x0012EEFE
        c.eax = R32(c.eax);  // 0012EEEF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012EEF3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EEF7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EEFA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012EEFC pop esi
        return Ret(c);  // 0012EEFD ret
    }
    c.eax = c.ecx;  // 0012EEFE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012EF02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EF06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EF09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EF0B pop esi
    return Ret(c);  // 0012EF0C ret
}

// ScrField_Default_E29137E5 (0012EF10): adds key 0xE29137E5 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_E29137E5(X86Context& c) {
    Push(c, c.ecx);  // 0012EF10 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012EF11 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012EF15 push esi
    Push(c, c.eax);  // 0012EF16 push eax
    CallAt(c, 0x0011DB20, 0x0012EF1C);  // 0012EF17 call 0x0011DB20
    c.esi = c.eax;  // 0012EF1C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EF1E add esp, 0x04
    if (c.esi == 0) {  // 0012EF23 jnz 0x0012EF2A
        c.esi = 0x922E94u;  // 0012EF25 mov esi, 0x922E94
    }
    Push(c, 0xE29137E5u);  // 0012EF2A push 0xE29137E5
    c.ecx = c.esi;  // 0012EF2F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EF36);  // 0012EF31 call 0x0011DB70
    if (c.eax == 0) {  // 0012EF38 jnz 0x0012EF55
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EF3A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012EF40 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012EF44 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012EF48 push edx
        Push(c, 0xE29137E5u);  // 0012EF49 push 0xE29137E5
        c.ecx = c.esi;  // 0012EF4E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012EF55);  // 0012EF50 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012EF55 pop esi
    c.ecx = Pop(c);  // 0012EF56 pop ecx
    return Ret(c);  // 0012EF57 ret
}

// ScrField_IsSet_E29137E5 (0012EF60): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE29137E5 there holds a defined value
void ScrField_IsSet_E29137E5(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012EF60 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012EF61 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012EF65 push esi
    CallAt(c, R32(0x922214u), 0x0012EF6C);  // 0012EF66 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EF6C add esp, 0x04
    if (c.eax != 0) {  // 0012EF71 jz 0x0012EF80
        Push(c, c.esi);  // 0012EF73 push esi
        CallAt(c, 0x0011DB20, 0x0012EF79);  // 0012EF74 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012EF79 add esp, 0x04
        if (c.eax != 0) goto loc_0012EF89;  // 0012EF7E jnz 0x0012EF89
    }
    c.eax = R32(c.esp + 0x8u);  // 0012EF80 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012EF84 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012EF87 pop esi
    return Ret(c);  // 0012EF88 ret
loc_0012EF89:
    Push(c, 0xE29137E5u);  // 0012EF89 push 0xE29137E5
    c.ecx = c.eax;  // 0012EF8E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012EF95);  // 0012EF90 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EF97 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012EF9D jz 0x0012EFAE
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012EF9F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012EFA3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EFA7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EFAA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012EFAC pop esi
        return Ret(c);  // 0012EFAD ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012EFAE mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012EFB2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EFB6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EFB9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EFBB pop esi
    return Ret(c);  // 0012EFBC ret
}

// ScrField_Default_75C85F71 (0012EFC0): adds key 0x75C85F71 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_75C85F71(X86Context& c) {
    Push(c, c.ecx);  // 0012EFC0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012EFC1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012EFC5 push esi
    Push(c, c.eax);  // 0012EFC6 push eax
    CallAt(c, 0x0011DB20, 0x0012EFCC);  // 0012EFC7 call 0x0011DB20
    c.esi = c.eax;  // 0012EFCC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012EFCE add esp, 0x04
    if (c.esi == 0) {  // 0012EFD3 jnz 0x0012EFDA
        c.esi = 0x922E94u;  // 0012EFD5 mov esi, 0x922E94
    }
    Push(c, 0x75C85F71u);  // 0012EFDA push 0x75C85F71
    c.ecx = c.esi;  // 0012EFDF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012EFE6);  // 0012EFE1 call 0x0011DB70
    if (c.eax == 0) {  // 0012EFE8 jnz 0x0012F005
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EFEA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012EFF0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012EFF4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012EFF8 push edx
        Push(c, 0x75C85F71u);  // 0012EFF9 push 0x75C85F71
        c.ecx = c.esi;  // 0012EFFE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012F005);  // 0012F000 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012F005 pop esi
    c.ecx = Pop(c);  // 0012F006 pop ecx
    return Ret(c);  // 0012F007 ret
}

// ScrField_IsSet_75C85F71 (0012F010): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x75C85F71 there holds a defined value
void ScrField_IsSet_75C85F71(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012F010 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012F011 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012F015 push esi
    CallAt(c, R32(0x922214u), 0x0012F01C);  // 0012F016 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012F01C add esp, 0x04
    if (c.eax != 0) {  // 0012F021 jz 0x0012F030
        Push(c, c.esi);  // 0012F023 push esi
        CallAt(c, 0x0011DB20, 0x0012F029);  // 0012F024 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012F029 add esp, 0x04
        if (c.eax != 0) goto loc_0012F039;  // 0012F02E jnz 0x0012F039
    }
    c.eax = R32(c.esp + 0x8u);  // 0012F030 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012F034 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012F037 pop esi
    return Ret(c);  // 0012F038 ret
loc_0012F039:
    Push(c, 0x75C85F71u);  // 0012F039 push 0x75C85F71
    c.ecx = c.eax;  // 0012F03E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012F045);  // 0012F040 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012F047 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012F04D jz 0x0012F05E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012F04F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012F053 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012F057 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012F05A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012F05C pop esi
        return Ret(c);  // 0012F05D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012F05E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012F062 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012F066 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012F069 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012F06B pop esi
    return Ret(c);  // 0012F06C ret
}

// ScrField_Default_C54B0523 (0012F070): adds key 0xC54B0523 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_C54B0523(X86Context& c) {
    Push(c, c.ecx);  // 0012F070 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012F071 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012F075 push esi
    Push(c, c.eax);  // 0012F076 push eax
    CallAt(c, 0x0011DB20, 0x0012F07C);  // 0012F077 call 0x0011DB20
    c.esi = c.eax;  // 0012F07C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012F07E add esp, 0x04
    if (c.esi == 0) {  // 0012F083 jnz 0x0012F08A
        c.esi = 0x922E94u;  // 0012F085 mov esi, 0x922E94
    }
    Push(c, 0xC54B0523u);  // 0012F08A push 0xC54B0523
    c.ecx = c.esi;  // 0012F08F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012F096);  // 0012F091 call 0x0011DB70
    if (c.eax == 0) {  // 0012F098 jnz 0x0012F0B5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012F09A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0012F0A0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0012F0A4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0012F0A8 push edx
        Push(c, 0xC54B0523u);  // 0012F0A9 push 0xC54B0523
        c.ecx = c.esi;  // 0012F0AE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012F0B5);  // 0012F0B0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012F0B5 pop esi
    c.ecx = Pop(c);  // 0012F0B6 pop ecx
    return Ret(c);  // 0012F0B7 ret
}

// ScrField_IsSet_C54B0523 (0012F0C0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xC54B0523 there holds a defined value
void ScrField_IsSet_C54B0523(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012F0C0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012F0C1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012F0C5 push esi
    CallAt(c, R32(0x922214u), 0x0012F0CC);  // 0012F0C6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012F0CC add esp, 0x04
    if (c.eax != 0) {  // 0012F0D1 jz 0x0012F0E0
        Push(c, c.esi);  // 0012F0D3 push esi
        CallAt(c, 0x0011DB20, 0x0012F0D9);  // 0012F0D4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012F0D9 add esp, 0x04
        if (c.eax != 0) goto loc_0012F0E9;  // 0012F0DE jnz 0x0012F0E9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012F0E0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012F0E4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012F0E7 pop esi
    return Ret(c);  // 0012F0E8 ret
loc_0012F0E9:
    Push(c, 0xC54B0523u);  // 0012F0E9 push 0xC54B0523
    c.ecx = c.eax;  // 0012F0EE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012F0F5);  // 0012F0F0 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012F0F7 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012F0FD jz 0x0012F10E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012F0FF mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012F103 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012F107 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012F10A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012F10C pop esi
        return Ret(c);  // 0012F10D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012F10E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012F112 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012F116 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012F119 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012F11B pop esi
    return Ret(c);  // 0012F11C ret
}

// ScrField_Default_A8CE4655 (0012F120): adds key 0xA8CE4655 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_A8CE4655(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012F120 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012F124 push esi
    Push(c, c.eax);  // 0012F125 push eax
    CallAt(c, 0x0011DB20, 0x0012F12B);  // 0012F126 call 0x0011DB20
    c.esi = c.eax;  // 0012F12B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012F12D add esp, 0x04
    if (c.esi == 0) {  // 0012F132 jnz 0x0012F139
        c.esi = 0x922E94u;  // 0012F134 mov esi, 0x922E94
    }
    Push(c, 0xA8CE4655u);  // 0012F139 push 0xA8CE4655
    c.ecx = c.esi;  // 0012F13E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012F145);  // 0012F140 call 0x0011DB70
    if (c.eax == 0) {  // 0012F147 jnz 0x0012F15B
        c.eax = R32(0x922EC0u);  // 0012F149 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0012F14E push eax
        Push(c, 0xA8CE4655u);  // 0012F14F push 0xA8CE4655
        c.ecx = c.esi;  // 0012F154 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012F15B);  // 0012F156 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012F15B pop esi
    return Ret(c);  // 0012F15C ret
}

// ScrField_IsSet_A8CE4655 (0012F160): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xA8CE4655 there holds a defined value
void ScrField_IsSet_A8CE4655(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012F160 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012F161 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012F165 push esi
    CallAt(c, R32(0x922214u), 0x0012F16C);  // 0012F166 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012F16C add esp, 0x04
    if (c.eax != 0) {  // 0012F171 jz 0x0012F180
        Push(c, c.esi);  // 0012F173 push esi
        CallAt(c, 0x0011DB20, 0x0012F179);  // 0012F174 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012F179 add esp, 0x04
        if (c.eax != 0) goto loc_0012F189;  // 0012F17E jnz 0x0012F189
    }
    c.eax = R32(c.esp + 0x8u);  // 0012F180 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012F184 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012F187 pop esi
    return Ret(c);  // 0012F188 ret
loc_0012F189:
    Push(c, 0xA8CE4655u);  // 0012F189 push 0xA8CE4655
    c.ecx = c.eax;  // 0012F18E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012F195);  // 0012F190 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0012F197 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012F19D jz 0x0012F1AE
        c.eax = R32(c.eax);  // 0012F19F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0012F1A3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012F1A7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012F1AA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012F1AC pop esi
        return Ret(c);  // 0012F1AD ret
    }
    c.eax = c.ecx;  // 0012F1AE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0012F1B2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012F1B6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012F1B9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012F1BB pop esi
    return Ret(c);  // 0012F1BC ret
}

// ScrField_SetString_46861906 (0012F990): sets key 0x46861906 of the entity's script table (the level table 0x922E94 when it has none; slot from 0x458DA0) to the string argument (0x11D600) and releases it
void ScrField_SetString_46861906(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0012F990 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0012F996 push 0xFFFFFFFF
    Push(c, 0x36B80Bu);  // 0012F998 push 0x36B80B
    Push(c, c.eax);  // 0012F99D push eax
    W32(c.fs_base, c.esp);  // 0012F99E mov fs:[0x00000000], esp
    c.ecx = R32(c.esp + 0x10u);  // 0012F9A5 mov ecx, [esp+0x10]
    c.eax = c.esp + 0x14u;  // 0012F9A9 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0012F9AD push eax
    Push(c, c.ecx);  // 0012F9AE push ecx
    W32(c.esp + 0x10u, 0x0u);  // 0012F9AF mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011DB20, 0x0012F9BC);  // 0012F9B7 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0012F9BC add esp, 0x04
    if (c.eax == 0) {  // 0012F9C1 jnz 0x0012F9C8
        c.eax = 0x922E94u;  // 0012F9C3 mov eax, 0x922E94
    }
    Push(c, 0x46861906u);  // 0012F9C8 push 0x46861906
    c.ecx = c.eax;  // 0012F9CD mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0012F9D4);  // 0012F9CF call 0x00458DA0
    c.ecx = c.eax;  // 0012F9D4 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0012F9DB);  // 0012F9D6 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0012F9DB lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0012F9DF mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0012F9EC);  // 0012F9E7 call 0x0011D640
    c.ecx = R32(c.esp);  // 0012F9EC mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0012F9EF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0012F9F6 add esp, 0x0C
    return Ret(c);  // 0012F9F9 ret
}

// ScrField_Default_185DADCA_12FD50 (0012FD50): adds key 0x185DADCA to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_185DADCA_12FD50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012FD50 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012FD54 push esi
    Push(c, c.eax);  // 0012FD55 push eax
    CallAt(c, 0x0011DB20, 0x0012FD5B);  // 0012FD56 call 0x0011DB20
    c.esi = c.eax;  // 0012FD5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012FD5D add esp, 0x04
    if (c.esi == 0) {  // 0012FD62 jnz 0x0012FD69
        c.esi = 0x922E94u;  // 0012FD64 mov esi, 0x922E94
    }
    Push(c, 0x185DADCAu);  // 0012FD69 push 0x185DADCA
    c.ecx = c.esi;  // 0012FD6E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012FD75);  // 0012FD70 call 0x0011DB70
    if (c.eax == 0) {  // 0012FD77 jnz 0x0012FD9C
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012FD79 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 0012FD7F mov byte ptr [esp+0x08], cl
        c.edx = R32(c.esp + 0x8u);  // 0012FD83 mov edx, [esp+0x08]
        Push(c, c.edx);  // 0012FD87 push edx
        Push(c, 0x185DADCAu);  // 0012FD88 push 0x185DADCA
        c.ecx = c.esi;  // 0012FD8D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012FD94);  // 0012FD8F call 0x0011EA10
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0xCu)));  // 0012FD94 mov cl, byte ptr [esp+0x0C]
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012FD98 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012FD9A pop esi
        return Ret(c);  // 0012FD9B ret
    }
    SetLow8(c.edx, uint32_t(R8(c.esp + 0xCu)));  // 0012FD9C mov dl, byte ptr [esp+0x0C]
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 0012FDA0 mov byte ptr [eax], dl
    c.esi = Pop(c);  // 0012FDA2 pop esi
    return Ret(c);  // 0012FDA3 ret
}

// ScrField_Default_D952B5CF_1327E0 (001327E0): adds key 0xD952B5CF to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_D952B5CF_1327E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001327E0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001327E4 push esi
    Push(c, c.eax);  // 001327E5 push eax
    CallAt(c, 0x0011DB20, 0x001327EB);  // 001327E6 call 0x0011DB20
    c.esi = c.eax;  // 001327EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001327ED add esp, 0x04
    if (c.esi == 0) {  // 001327F2 jnz 0x001327F9
        c.esi = 0x922E94u;  // 001327F4 mov esi, 0x922E94
    }
    Push(c, 0xD952B5CFu);  // 001327F9 push 0xD952B5CF
    c.ecx = c.esi;  // 001327FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00132805);  // 00132800 call 0x0011DB70
    if (c.eax == 0) {  // 00132807 jnz 0x00132826
        c.ecx = c.esp + 0x8u;  // 00132809 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0013280D push ecx
        Push(c, 0xD952B5CFu);  // 0013280E push 0xD952B5CF
        c.ecx = c.esi;  // 00132813 mov ecx, esi
        W32(c.esp + 0x10u, c.eax);  // 00132815 mov [esp+0x10], eax
        CallAt(c, 0x00458E10, 0x0013281E);  // 00132819 call 0x00458E10
        c.edx = R32(c.esp + 0xCu);  // 0013281E mov edx, [esp+0x0C]
        W32(c.eax, c.edx);  // 00132822 mov [eax], edx
        c.esi = Pop(c);  // 00132824 pop esi
        return Ret(c);  // 00132825 ret
    }
    c.ecx = R32(c.esp + 0xCu);  // 00132826 mov ecx, [esp+0x0C]
    W32(c.eax, c.ecx);  // 0013282A mov [eax], ecx
    c.esi = Pop(c);  // 0013282C pop esi
    return Ret(c);  // 0013282D ret
}

// ScrField_Default_5CD3D8B8_132A00 (00132A00): adds key 0x5CD3D8B8 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_5CD3D8B8_132A00(X86Context& c) {
    Push(c, c.esi);  // 00132A00 push esi
    Push(c, c.edi);  // 00132A01 push edi
    c.edi = R32(c.esp + 0x10u);  // 00132A02 mov edi, [esp+0x10]
    if (int32_t(c.edi) < 0) {  // 00132A08 jnl 0x00132A0C
        c.edi = 0u;  // 00132A0A xor edi, edi
    }
    c.eax = R32(c.esp + 0xCu);  // 00132A0C mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00132A10 push eax
    CallAt(c, 0x0011DB20, 0x00132A16);  // 00132A11 call 0x0011DB20
    c.esi = c.eax;  // 00132A16 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00132A18 add esp, 0x04
    if (c.esi == 0) {  // 00132A1D jnz 0x00132A24
        c.esi = 0x922E94u;  // 00132A1F mov esi, 0x922E94
    }
    Push(c, 0x5CD3D8B8u);  // 00132A24 push 0x5CD3D8B8
    c.ecx = c.esi;  // 00132A29 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00132A30);  // 00132A2B call 0x0011DB70
    if (c.eax == 0) {  // 00132A32 jnz 0x00132A46
        c.eax = R32(0x922EC0u);  // 00132A34 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00132A39 push eax
        Push(c, 0x5CD3D8B8u);  // 00132A3A push 0x5CD3D8B8
        c.ecx = c.esi;  // 00132A3F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00132A46);  // 00132A41 call 0x0011EA10
    }
    W32(c.eax, c.edi);  // 00132A46 mov [eax], edi
    c.edi = Pop(c);  // 00132A48 pop edi
    c.esi = Pop(c);  // 00132A49 pop esi
    return Ret(c);  // 00132A4A ret
}

// ScrField_Default_217D7784_132A50 (00132A50): adds key 0x217D7784 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined byte when missing
void ScrField_Default_217D7784_132A50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00132A50 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00132A54 push esi
    Push(c, c.eax);  // 00132A55 push eax
    CallAt(c, 0x0011DB20, 0x00132A5B);  // 00132A56 call 0x0011DB20
    c.esi = c.eax;  // 00132A5B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00132A5D add esp, 0x04
    if (c.esi == 0) {  // 00132A62 jnz 0x00132A69
        c.esi = 0x922E94u;  // 00132A64 mov esi, 0x922E94
    }
    Push(c, 0x217D7784u);  // 00132A69 push 0x217D7784
    c.ecx = c.esi;  // 00132A6E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00132A75);  // 00132A70 call 0x0011DB70
    if (c.eax == 0) {  // 00132A77 jnz 0x00132A9C
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00132A79 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 00132A7F mov byte ptr [esp+0x08], cl
        c.edx = R32(c.esp + 0x8u);  // 00132A83 mov edx, [esp+0x08]
        Push(c, c.edx);  // 00132A87 push edx
        Push(c, 0x217D7784u);  // 00132A88 push 0x217D7784
        c.ecx = c.esi;  // 00132A8D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00132A94);  // 00132A8F call 0x0011EA10
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0xCu)));  // 00132A94 mov cl, byte ptr [esp+0x0C]
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00132A98 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00132A9A pop esi
        return Ret(c);  // 00132A9B ret
    }
    SetLow8(c.edx, uint32_t(R8(c.esp + 0xCu)));  // 00132A9C mov dl, byte ptr [esp+0x0C]
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 00132AA0 mov byte ptr [eax], dl
    c.esi = Pop(c);  // 00132AA2 pop esi
    return Ret(c);  // 00132AA3 ret
}

// ScrField_Default_7AB1FDF4_134BE0 (00134BE0): adds key 0x7AB1FDF4 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined int when missing
void ScrField_Default_7AB1FDF4_134BE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00134BE0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00134BE4 push esi
    Push(c, c.eax);  // 00134BE5 push eax
    CallAt(c, 0x0011DB20, 0x00134BEB);  // 00134BE6 call 0x0011DB20
    c.esi = c.eax;  // 00134BEB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00134BED add esp, 0x04
    if (c.esi == 0) {  // 00134BF2 jnz 0x00134BF9
        c.esi = 0x922E94u;  // 00134BF4 mov esi, 0x922E94
    }
    Push(c, 0x7AB1FDF4u);  // 00134BF9 push 0x7AB1FDF4
    c.ecx = c.esi;  // 00134BFE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00134C05);  // 00134C00 call 0x0011DB70
    if (c.eax == 0) {  // 00134C07 jnz 0x00134C1B
        c.eax = R32(0x922EC0u);  // 00134C09 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00134C0E push eax
        Push(c, 0x7AB1FDF4u);  // 00134C0F push 0x7AB1FDF4
        c.ecx = c.esi;  // 00134C14 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00134C1B);  // 00134C16 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x14u);  // 00134C1B mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 00134C1F push ecx
    W32(c.eax, 0x1u);  // 00134C20 mov dword ptr [eax], 0x01
    CallAt(c, R32(0x922214u), 0x00134C2C);  // 00134C26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00134C2C add esp, 0x04
    c.esi = Pop(c);  // 00134C2F pop esi
    return Ret(c);  // 00134C30 ret
}

// ScrField_Default_2F68C7A5 (00134E60): adds key 0x2F68C7A5 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with the undefined handle when missing
void ScrField_Default_2F68C7A5(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00134E60 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00134E64 push esi
    Push(c, c.eax);  // 00134E65 push eax
    CallAt(c, 0x0011DB20, 0x00134E6B);  // 00134E66 call 0x0011DB20
    c.esi = c.eax;  // 00134E6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00134E6D add esp, 0x04
    if (c.esi == 0) {  // 00134E72 jnz 0x00134E79
        c.esi = 0x922E94u;  // 00134E74 mov esi, 0x922E94
    }
    Push(c, 0x2F68C7A5u);  // 00134E79 push 0x2F68C7A5
    c.ecx = c.esi;  // 00134E7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00134E85);  // 00134E80 call 0x0011DB70
    if (c.eax == 0) {  // 00134E87 jnz 0x00134E9E
        c.ecx = c.esp + 0x8u;  // 00134E89 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00134E8D push ecx
        Push(c, 0x2F68C7A5u);  // 00134E8E push 0x2F68C7A5
        c.ecx = c.esi;  // 00134E93 mov ecx, esi
        W32(c.esp + 0x10u, c.eax);  // 00134E95 mov [esp+0x10], eax
        CallAt(c, 0x00458E10, 0x00134E9E);  // 00134E99 call 0x00458E10
    }
    c.edx = R32(c.eax);  // 00134E9E mov edx, [eax]
    Push(c, 0xDC26D84Cu);  // 00134EA0 push 0xDC26D84C
    Push(c, c.edx);  // 00134EA5 push edx
    CallAt(c, R32(0x922584u), 0x00134EAC);  // 00134EA6 call [0x00922584]
    c.esp = c.esp + 0x8u;  // 00134EAC add esp, 0x08
    c.esi = Pop(c);  // 00134EAF pop esi
    return Ret(c);  // 00134EB0 ret
}

// ScrField_Default_E0B632E1 (00135150): adds key 0xE0B632E1 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_E0B632E1(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00135150 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00135154 push esi
    Push(c, c.eax);  // 00135155 push eax
    CallAt(c, 0x0011DB20, 0x0013515B);  // 00135156 call 0x0011DB20
    c.esi = c.eax;  // 0013515B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0013515D add esp, 0x04
    if (c.esi == 0) {  // 00135162 jnz 0x00135169
        c.esi = 0x922E94u;  // 00135164 mov esi, 0x922E94
    }
    Push(c, 0xE0B632E1u);  // 00135169 push 0xE0B632E1
    c.ecx = c.esi;  // 0013516E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00135175);  // 00135170 call 0x0011DB70
    if (c.eax == 0) {  // 00135177 jnz 0x00135186
        Push(c, c.eax);  // 00135179 push eax
        Push(c, 0xE0B632E1u);  // 0013517A push 0xE0B632E1
        c.ecx = c.esi;  // 0013517F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00135186);  // 00135181 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00135186 pop esi
    return Ret(c);  // 00135187 ret
}

// ScrField_IsSet_E0B632E1 (00135190): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE0B632E1 there holds a defined value
void ScrField_IsSet_E0B632E1(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00135190 push esi
    c.esi = R32(c.esp + 0xCu);  // 00135191 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00135195 push esi
    CallAt(c, R32(0x922214u), 0x0013519C);  // 00135196 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013519C add esp, 0x04
    if (c.eax != 0) {  // 001351A1 jz 0x001351B0
        Push(c, c.esi);  // 001351A3 push esi
        CallAt(c, 0x0011DB20, 0x001351A9);  // 001351A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001351A9 add esp, 0x04
        if (c.eax != 0) goto loc_001351B9;  // 001351AE jnz 0x001351B9
    }
    c.eax = R32(c.esp + 0x8u);  // 001351B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001351B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001351B7 pop esi
    return Ret(c);  // 001351B8 ret
loc_001351B9:
    Push(c, 0xE0B632E1u);  // 001351B9 push 0xE0B632E1
    c.ecx = c.eax;  // 001351BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001351C5);  // 001351C0 call 0x0011DB70
    if (c.eax != 0) {  // 001351C7 jz 0x001351D8
        c.eax = R32(c.eax);  // 001351C9 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001351CD mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001351D1 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001351D4 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001351D6 pop esi
        return Ret(c);  // 001351D7 ret
    }
    c.eax = 0u;  // 001351D8 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001351DC mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001351E0 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001351E3 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001351E5 pop esi
    return Ret(c);  // 001351E6 ret
}

// ScrField_Default_E0B632E2 (001351F0): adds key 0xE0B632E2 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_E0B632E2(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001351F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001351F4 push esi
    Push(c, c.eax);  // 001351F5 push eax
    CallAt(c, 0x0011DB20, 0x001351FB);  // 001351F6 call 0x0011DB20
    c.esi = c.eax;  // 001351FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001351FD add esp, 0x04
    if (c.esi == 0) {  // 00135202 jnz 0x00135209
        c.esi = 0x922E94u;  // 00135204 mov esi, 0x922E94
    }
    Push(c, 0xE0B632E2u);  // 00135209 push 0xE0B632E2
    c.ecx = c.esi;  // 0013520E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00135215);  // 00135210 call 0x0011DB70
    if (c.eax == 0) {  // 00135217 jnz 0x00135226
        Push(c, c.eax);  // 00135219 push eax
        Push(c, 0xE0B632E2u);  // 0013521A push 0xE0B632E2
        c.ecx = c.esi;  // 0013521F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00135226);  // 00135221 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00135226 pop esi
    return Ret(c);  // 00135227 ret
}

// ScrField_IsSet_E0B632E2 (00135230): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0xE0B632E2 there holds a defined value
void ScrField_IsSet_E0B632E2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00135230 push esi
    c.esi = R32(c.esp + 0xCu);  // 00135231 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00135235 push esi
    CallAt(c, R32(0x922214u), 0x0013523C);  // 00135236 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013523C add esp, 0x04
    if (c.eax != 0) {  // 00135241 jz 0x00135250
        Push(c, c.esi);  // 00135243 push esi
        CallAt(c, 0x0011DB20, 0x00135249);  // 00135244 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00135249 add esp, 0x04
        if (c.eax != 0) goto loc_00135259;  // 0013524E jnz 0x00135259
    }
    c.eax = R32(c.esp + 0x8u);  // 00135250 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00135254 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00135257 pop esi
    return Ret(c);  // 00135258 ret
loc_00135259:
    Push(c, 0xE0B632E2u);  // 00135259 push 0xE0B632E2
    c.ecx = c.eax;  // 0013525E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00135265);  // 00135260 call 0x0011DB70
    if (c.eax != 0) {  // 00135267 jz 0x00135278
        c.eax = R32(c.eax);  // 00135269 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 0013526D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00135271 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00135274 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00135276 pop esi
        return Ret(c);  // 00135277 ret
    }
    c.eax = 0u;  // 00135278 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0013527C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00135280 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00135283 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00135285 pop esi
    return Ret(c);  // 00135286 ret
}

// ScrField_Default_9AF3E4C4 (00135290): adds key 0x9AF3E4C4 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_9AF3E4C4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00135290 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00135294 push esi
    Push(c, c.eax);  // 00135295 push eax
    CallAt(c, 0x0011DB20, 0x0013529B);  // 00135296 call 0x0011DB20
    c.esi = c.eax;  // 0013529B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0013529D add esp, 0x04
    if (c.esi == 0) {  // 001352A2 jnz 0x001352A9
        c.esi = 0x922E94u;  // 001352A4 mov esi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 001352A9 push 0x9AF3E4C4
    c.ecx = c.esi;  // 001352AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001352B5);  // 001352B0 call 0x0011DB70
    if (c.eax == 0) {  // 001352B7 jnz 0x001352C6
        Push(c, c.eax);  // 001352B9 push eax
        Push(c, 0x9AF3E4C4u);  // 001352BA push 0x9AF3E4C4
        c.ecx = c.esi;  // 001352BF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001352C6);  // 001352C1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001352C6 pop esi
    return Ret(c);  // 001352C7 ret
}

// ScrField_IsSet_9AF3E4C4 (001352D0): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x9AF3E4C4 there holds a defined value
void ScrField_IsSet_9AF3E4C4(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001352D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001352D1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001352D5 push esi
    CallAt(c, R32(0x922214u), 0x001352DC);  // 001352D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001352DC add esp, 0x04
    if (c.eax != 0) {  // 001352E1 jz 0x001352F0
        Push(c, c.esi);  // 001352E3 push esi
        CallAt(c, 0x0011DB20, 0x001352E9);  // 001352E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001352E9 add esp, 0x04
        if (c.eax != 0) goto loc_001352F9;  // 001352EE jnz 0x001352F9
    }
    c.eax = R32(c.esp + 0x8u);  // 001352F0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001352F4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001352F7 pop esi
    return Ret(c);  // 001352F8 ret
loc_001352F9:
    Push(c, 0x9AF3E4C4u);  // 001352F9 push 0x9AF3E4C4
    c.ecx = c.eax;  // 001352FE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00135305);  // 00135300 call 0x0011DB70
    if (c.eax != 0) {  // 00135307 jz 0x00135318
        c.eax = R32(c.eax);  // 00135309 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 0013530D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00135311 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00135314 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00135316 pop esi
        return Ret(c);  // 00135317 ret
    }
    c.eax = 0u;  // 00135318 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0013531C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00135320 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00135323 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00135325 pop esi
    return Ret(c);  // 00135326 ret
}

// ScrField_Default_38B194 (00135330): adds key 0x38B194 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_38B194(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00135330 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00135334 push esi
    Push(c, c.eax);  // 00135335 push eax
    CallAt(c, 0x0011DB20, 0x0013533B);  // 00135336 call 0x0011DB20
    c.esi = c.eax;  // 0013533B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0013533D add esp, 0x04
    if (c.esi == 0) {  // 00135342 jnz 0x00135349
        c.esi = 0x922E94u;  // 00135344 mov esi, 0x922E94
    }
    Push(c, 0x38B194u);  // 00135349 push 0x38B194
    c.ecx = c.esi;  // 0013534E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00135355);  // 00135350 call 0x0011DB70
    if (c.eax == 0) {  // 00135357 jnz 0x00135366
        Push(c, c.eax);  // 00135359 push eax
        Push(c, 0x38B194u);  // 0013535A push 0x38B194
        c.ecx = c.esi;  // 0013535F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00135366);  // 00135361 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00135366 pop esi
    return Ret(c);  // 00135367 ret
}

// ScrField_IsSet_38B194 (00135370): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x38B194 there holds a defined value
void ScrField_IsSet_38B194(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00135370 push esi
    c.esi = R32(c.esp + 0xCu);  // 00135371 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00135375 push esi
    CallAt(c, R32(0x922214u), 0x0013537C);  // 00135376 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013537C add esp, 0x04
    if (c.eax != 0) {  // 00135381 jz 0x00135390
        Push(c, c.esi);  // 00135383 push esi
        CallAt(c, 0x0011DB20, 0x00135389);  // 00135384 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00135389 add esp, 0x04
        if (c.eax != 0) goto loc_00135399;  // 0013538E jnz 0x00135399
    }
    c.eax = R32(c.esp + 0x8u);  // 00135390 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00135394 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00135397 pop esi
    return Ret(c);  // 00135398 ret
loc_00135399:
    Push(c, 0x38B194u);  // 00135399 push 0x38B194
    c.ecx = c.eax;  // 0013539E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001353A5);  // 001353A0 call 0x0011DB70
    if (c.eax != 0) {  // 001353A7 jz 0x001353B8
        c.eax = R32(c.eax);  // 001353A9 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001353AD mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001353B1 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001353B4 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001353B6 pop esi
        return Ret(c);  // 001353B7 ret
    }
    c.eax = 0u;  // 001353B8 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001353BC mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001353C0 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001353C3 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001353C5 pop esi
    return Ret(c);  // 001353C6 ret
}

// ScrField_Default_2D7DB3F6 (001353D0): adds key 0x2D7DB3F6 to the entity's script table (0x11DB20; the level table 0x922E94 when it has none) with 0 (eax, the failed lookup) when missing
void ScrField_Default_2D7DB3F6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001353D0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001353D4 push esi
    Push(c, c.eax);  // 001353D5 push eax
    CallAt(c, 0x0011DB20, 0x001353DB);  // 001353D6 call 0x0011DB20
    c.esi = c.eax;  // 001353DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001353DD add esp, 0x04
    if (c.esi == 0) {  // 001353E2 jnz 0x001353E9
        c.esi = 0x922E94u;  // 001353E4 mov esi, 0x922E94
    }
    Push(c, 0x2D7DB3F6u);  // 001353E9 push 0x2D7DB3F6
    c.ecx = c.esi;  // 001353EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001353F5);  // 001353F0 call 0x0011DB70
    if (c.eax == 0) {  // 001353F7 jnz 0x00135406
        Push(c, c.eax);  // 001353F9 push eax
        Push(c, 0x2D7DB3F6u);  // 001353FA push 0x2D7DB3F6
        c.ecx = c.esi;  // 001353FF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00135406);  // 00135401 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00135406 pop esi
    return Ret(c);  // 00135407 ret
}

// ScrField_IsSet_2D7DB3F6 (00135410): writes to the result whether the entity is valid (0x922214), has a script table (0x11DB20) and key 0x2D7DB3F6 there holds a defined value
void ScrField_IsSet_2D7DB3F6(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00135410 push esi
    c.esi = R32(c.esp + 0xCu);  // 00135411 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00135415 push esi
    CallAt(c, R32(0x922214u), 0x0013541C);  // 00135416 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013541C add esp, 0x04
    if (c.eax != 0) {  // 00135421 jz 0x00135430
        Push(c, c.esi);  // 00135423 push esi
        CallAt(c, 0x0011DB20, 0x00135429);  // 00135424 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00135429 add esp, 0x04
        if (c.eax != 0) goto loc_00135439;  // 0013542E jnz 0x00135439
    }
    c.eax = R32(c.esp + 0x8u);  // 00135430 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00135434 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00135437 pop esi
    return Ret(c);  // 00135438 ret
loc_00135439:
    Push(c, 0x2D7DB3F6u);  // 00135439 push 0x2D7DB3F6
    c.ecx = c.eax;  // 0013543E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00135445);  // 00135440 call 0x0011DB70
    if (c.eax != 0) {  // 00135447 jz 0x00135458
        c.eax = R32(c.eax);  // 00135449 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 0013544D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00135451 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00135454 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00135456 pop esi
        return Ret(c);  // 00135457 ret
    }
    c.eax = 0u;  // 00135458 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0013545C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00135460 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00135463 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00135465 pop esi
    return Ret(c);  // 00135466 ret
}

// Array_PickRandom (00135470): picks a random element of a script array (0x92222C, grown by 0x17BCA0 when short) and frees the array (0x2F5E10)
void Array_PickRandom(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00135470 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00135476 push 0xFFFFFFFF
    Push(c, 0x36BAFCu);  // 00135478 push 0x36BAFC
    Push(c, c.eax);  // 0013547D push eax
    W32(c.fs_base, c.esp);  // 0013547E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00135485 push esi
    Push(c, c.edi);  // 00135486 push edi
    c.edi = R32(c.esp + 0x24u);  // 00135487 mov edi, [esp+0x24]
    Push(c, c.edi);  // 0013548B push edi
    W32(c.esp + 0x14u, 0x0u);  // 0013548C mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x92222Cu), 0x0013549A);  // 00135494 call [0x0092222C]
    c.esi = c.eax;  // 0013549A mov esi, eax
    c.esp = c.esp + 0x4u;  // 0013549C add esp, 0x04
    if (c.esi >= c.edi) {  // 001354A1 jb 0x001354B4
        c.eax = c.esi + 0x4u;  // 001354A3 lea eax, [esi+0x04]
        Push(c, c.eax);  // 001354A6 push eax
        c.ecx = c.esi + 0x1u;  // 001354A7 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 001354AA push ecx
        c.ecx = c.esp + 0x24u;  // 001354AB lea ecx, [esp+0x24]
        CallAt(c, 0x0017BCA0, 0x001354B4);  // 001354AF call 0x0017BCA0
    }
    c.eax = R32(c.esp + 0x1Cu);  // 001354B4 mov eax, [esp+0x1C]
    ua = c.eax;
    c.edx = R32(c.eax + c.esi * 4);  // 001354BA mov edx, [eax+esi*4]
    c.ecx = c.eax + c.esi * 4;  // 001354BD lea ecx, [eax+esi*4]
    c.esi = R32(c.esp + 0x18u);  // 001354C0 mov esi, [esp+0x18]
    W32(c.esi, c.edx);  // 001354C4 mov [esi], edx
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 001354C6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    if (ua != 0) {  // 001354CE jz 0x001354D9
        Push(c, c.eax);  // 001354D0 push eax
        CallAt(c, 0x002F5E10, 0x001354D6);  // 001354D1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001354D6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 001354D9 mov ecx, [esp+0x08]
    c.edi = Pop(c);  // 001354DD pop edi
    c.eax = c.esi;  // 001354DE mov eax, esi
    W32(c.fs_base, c.ecx);  // 001354E0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001354E7 pop esi
    c.esp = c.esp + 0xCu;  // 001354E8 add esp, 0x0C
    return Ret(c);  // 001354EB ret
}

// Array_SetFlag0 (001354F0): calls 0x922790 with 0 on each element of a script array and frees it
void Array_SetFlag0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 001354F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001354F6 push 0xFFFFFFFF
    Push(c, 0x36BB0Eu);  // 001354F8 push 0x36BB0E
    Push(c, c.eax);  // 001354FD push eax
    W32(c.fs_base, c.esp);  // 001354FE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00135505 push ebx
    Push(c, c.esi);  // 00135506 push esi
    Push(c, c.edi);  // 00135507 push edi
    c.edi = R32(c.esp + 0x24u);  // 00135508 mov edi, [esp+0x24]
    c.ebx = R32(c.esp + 0x1Cu);  // 0013550C mov ebx, [esp+0x1C]
    c.eax = 0u;  // 00135510 xor eax, eax
    c.esi = 0u;  // 00135512 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 00135516 setnle al
    W32(c.esp + 0x14u, 0x0u);  // 00135519 mov dword ptr [esp+0x14], 0x00
    if (c.eax == 0) goto loc_0013555D;  // 00135523 jz 0x0013555D
loc_00135525:
    if (c.esi >= c.edi) {  // 00135527 jb 0x00135542
        c.eax = c.esi + 0x1u;  // 00135529 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0013552C lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0013552F push ecx
        Push(c, c.eax);  // 00135530 push eax
        c.ecx = c.esp + 0x24u;  // 00135531 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0013553A);  // 00135535 call 0x00015A90
        c.ebx = R32(c.esp + 0x1Cu);  // 0013553A mov ebx, [esp+0x1C]
        c.edi = R32(c.esp + 0x24u);  // 0013553E mov edi, [esp+0x24]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 00135542 mov eax, [ebx+esi*4]
    Push(c, 0x0u);  // 00135545 push 0x00
    Push(c, c.eax);  // 00135547 push eax
    CallAt(c, R32(0x922790u), 0x0013554E);  // 00135548 call [0x00922790]
    c.esp = c.esp + 0x8u;  // 0013554E add esp, 0x08
    c.esi = c.esi + 1u;  // 00135551 inc esi
    c.eax = 0u;  // 00135552 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 00135556 setl al
    if (c.eax != 0) goto loc_00135525;  // 0013555B jnz 0x00135525
loc_0013555D:
    ua = c.ebx;
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0013555F mov dword ptr [esp+0x14], 0xFFFFFFFF
    if (ua != 0) {  // 00135567 jz 0x00135572
        Push(c, c.ebx);  // 00135569 push ebx
        CallAt(c, 0x002F5E10, 0x0013556F);  // 0013556A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013556F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 00135572 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 00135576 pop edi
    c.esi = Pop(c);  // 00135577 pop esi
    W32(c.fs_base, c.ecx);  // 00135578 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0013557F pop ebx
    c.esp = c.esp + 0xCu;  // 00135580 add esp, 0x0C
    return Ret(c);  // 00135583 ret
}

// Array_SetFlag1 (00135590): calls 0x922790 with 1 on each element of a script array and frees it
void Array_SetFlag1(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00135590 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00135596 push 0xFFFFFFFF
    Push(c, 0x36BB20u);  // 00135598 push 0x36BB20
    Push(c, c.eax);  // 0013559D push eax
    W32(c.fs_base, c.esp);  // 0013559E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 001355A5 push ebx
    Push(c, c.esi);  // 001355A6 push esi
    Push(c, c.edi);  // 001355A7 push edi
    c.edi = R32(c.esp + 0x24u);  // 001355A8 mov edi, [esp+0x24]
    c.ebx = R32(c.esp + 0x1Cu);  // 001355AC mov ebx, [esp+0x1C]
    c.eax = 0u;  // 001355B0 xor eax, eax
    c.esi = 0u;  // 001355B2 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 001355B6 setnle al
    W32(c.esp + 0x14u, 0x0u);  // 001355B9 mov dword ptr [esp+0x14], 0x00
    if (c.eax == 0) goto loc_001355FD;  // 001355C3 jz 0x001355FD
loc_001355C5:
    if (c.esi >= c.edi) {  // 001355C7 jb 0x001355E2
        c.eax = c.esi + 0x1u;  // 001355C9 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 001355CC lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001355CF push ecx
        Push(c, c.eax);  // 001355D0 push eax
        c.ecx = c.esp + 0x24u;  // 001355D1 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x001355DA);  // 001355D5 call 0x00015A90
        c.ebx = R32(c.esp + 0x1Cu);  // 001355DA mov ebx, [esp+0x1C]
        c.edi = R32(c.esp + 0x24u);  // 001355DE mov edi, [esp+0x24]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 001355E2 mov eax, [ebx+esi*4]
    Push(c, 0x1u);  // 001355E5 push 0x01
    Push(c, c.eax);  // 001355E7 push eax
    CallAt(c, R32(0x922790u), 0x001355EE);  // 001355E8 call [0x00922790]
    c.esp = c.esp + 0x8u;  // 001355EE add esp, 0x08
    c.esi = c.esi + 1u;  // 001355F1 inc esi
    c.eax = 0u;  // 001355F2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 001355F6 setl al
    if (c.eax != 0) goto loc_001355C5;  // 001355FB jnz 0x001355C5
loc_001355FD:
    ua = c.ebx;
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 001355FF mov dword ptr [esp+0x14], 0xFFFFFFFF
    if (ua != 0) {  // 00135607 jz 0x00135612
        Push(c, c.ebx);  // 00135609 push ebx
        CallAt(c, 0x002F5E10, 0x0013560F);  // 0013560A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013560F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 00135612 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 00135616 pop edi
    c.esi = Pop(c);  // 00135617 pop esi
    W32(c.fs_base, c.ecx);  // 00135618 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0013561F pop ebx
    c.esp = c.esp + 0xCu;  // 00135620 add esp, 0x0C
    return Ret(c);  // 00135623 ret
}

// Array_ReleaseStrings (00135FB0): releases each script string of an array (0x11D640), frees it (0x2F5E10) and releases the string argument
void Array_ReleaseStrings(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00135FB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00135FB6 push 0xFFFFFFFF
    Push(c, 0x36BB8Au);  // 00135FB8 push 0x36BB8A
    Push(c, c.eax);  // 00135FBD push eax
    W32(c.fs_base, c.esp);  // 00135FBE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00135FC5 push ebx
    Push(c, c.esi);  // 00135FC6 push esi
    Push(c, c.edi);  // 00135FC7 push edi
    c.ebx = R32(c.esp + 0x20u);  // 00135FC8 mov ebx, [esp+0x20]
    ua = c.ebx;
    W32(c.esp + 0x14u, 0x0u);  // 00135FCE mov dword ptr [esp+0x14], 0x00
    if (ua == 0) goto loc_00135FFC;  // 00135FD6 jz 0x00135FFC
    c.eax = R32(c.esp + 0x28u);  // 00135FD8 mov eax, [esp+0x28]
    c.edi = c.ebx + c.eax * 4;  // 00135FDC lea edi, [ebx+eax*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 00135FE1 mov esi, ebx
    if (ua == ub) goto loc_00135FF3;  // 00135FE3 jz 0x00135FF3
loc_00135FE5:
    c.ecx = c.esi;  // 00135FE5 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00135FEC);  // 00135FE7 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00135FEC add esi, 0x04
    if (c.esi != c.edi) goto loc_00135FE5;  // 00135FF1 jnz 0x00135FE5
loc_00135FF3:
    Push(c, c.ebx);  // 00135FF3 push ebx
    CallAt(c, 0x002F5E10, 0x00135FF9);  // 00135FF4 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00135FF9 add esp, 0x04
loc_00135FFC:
    c.ecx = c.esp + 0x2Cu;  // 00135FFC lea ecx, [esp+0x2C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00136000 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013600D);  // 00136008 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0013600D mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 00136011 pop edi
    c.esi = Pop(c);  // 00136012 pop esi
    W32(c.fs_base, c.ecx);  // 00136013 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0013601A pop ebx
    c.esp = c.esp + 0xCu;  // 0013601B add esp, 0x0C
    return Ret(c);  // 0013601E ret
}

// Array_FreeAndRelease_136020 (00136020): frees the array argument (0x2F5E10) when set and releases the string argument at +0x20
void Array_FreeAndRelease_136020(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00136020 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00136026 push 0xFFFFFFFF
    Push(c, 0x36BB9Cu);  // 00136028 push 0x36BB9C
    Push(c, c.eax);  // 0013602D push eax
    W32(c.fs_base, c.esp);  // 0013602E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x14u);  // 00136035 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x8u, 0x0u);  // 0013603B mov dword ptr [esp+0x08], 0x00
    if (ua != 0) {  // 00136043 jz 0x0013604E
        Push(c, c.eax);  // 00136045 push eax
        CallAt(c, 0x002F5E10, 0x0013604B);  // 00136046 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013604B add esp, 0x04
    }
    c.ecx = c.esp + 0x20u;  // 0013604E lea ecx, [esp+0x20]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00136052 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013605F);  // 0013605A call 0x0011D640
    c.ecx = R32(c.esp);  // 0013605F mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00136062 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00136069 add esp, 0x0C
    return Ret(c);  // 0013606C ret
}

// Array_FreeAndRelease_136070 (00136070): frees the array argument (0x2F5E10) when set and releases the string argument at +0x2C
void Array_FreeAndRelease_136070(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00136070 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00136076 push 0xFFFFFFFF
    Push(c, 0x36BBAEu);  // 00136078 push 0x36BBAE
    Push(c, c.eax);  // 0013607D push eax
    W32(c.fs_base, c.esp);  // 0013607E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x14u);  // 00136085 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x8u, 0x0u);  // 0013608B mov dword ptr [esp+0x08], 0x00
    if (ua != 0) {  // 00136093 jz 0x0013609E
        Push(c, c.eax);  // 00136095 push eax
        CallAt(c, 0x002F5E10, 0x0013609B);  // 00136096 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013609B add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 0013609E lea ecx, [esp+0x2C]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 001360A2 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001360AF);  // 001360AA call 0x0011D640
    c.ecx = R32(c.esp);  // 001360AF mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 001360B2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 001360B9 add esp, 0x0C
    return Ret(c);  // 001360BC ret
}

// Array_Free (001360C0): frees the array argument (0x2F5E10) when set
void Array_Free(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001360C0 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 001360C6 jz 0x001360CF
        Push(c, c.eax);  // 001360C8 push eax
        CallAt(c, 0x002F5E10, 0x001360CE);  // 001360C9 call 0x002F5E10
        c.ecx = Pop(c);  // 001360CE pop ecx
    }
    return Ret(c);  // 001360CF ret
}

// Array_FreeAndRelease_1360D0 (001360D0): frees the array argument (0x2F5E10) when set and releases the string argument at +0x38
void Array_FreeAndRelease_1360D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 001360D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001360D6 push 0xFFFFFFFF
    Push(c, 0x36BBC0u);  // 001360D8 push 0x36BBC0
    Push(c, c.eax);  // 001360DD push eax
    W32(c.fs_base, c.esp);  // 001360DE mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x14u);  // 001360E5 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x8u, 0x0u);  // 001360EB mov dword ptr [esp+0x08], 0x00
    if (ua != 0) {  // 001360F3 jz 0x001360FE
        Push(c, c.eax);  // 001360F5 push eax
        CallAt(c, 0x002F5E10, 0x001360FB);  // 001360F6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001360FB add esp, 0x04
    }
    c.ecx = c.esp + 0x38u;  // 001360FE lea ecx, [esp+0x38]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00136102 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013610F);  // 0013610A call 0x0011D640
    c.ecx = R32(c.esp);  // 0013610F mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00136112 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00136119 add esp, 0x0C
    return Ret(c);  // 0013611C ret
}

// Array_MoveToRandomOrigins (0013DF20): moves each entity of the first script array (0x922684) to the origin (0x922B20) of a random entity of the second (0x92222C picks)
void Array_MoveToRandomOrigins(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 0013DF20 sub esp, 0x18
    Push(c, c.ebx);  // 0013DF23 push ebx
    c.ebx = R32(c.esp + 0x20u);  // 0013DF24 mov ebx, [esp+0x20]
    c.eax = R32(c.ebx + 0x8u);  // 0013DF28 mov eax, [ebx+0x08]
    Push(c, c.edi);  // 0013DF2B push edi
    c.edi = 0u;  // 0013DF2C xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0013DFD2;  // 0013DF30 jle 0x0013DFD2
    Push(c, c.ebp);  // 0013DF36 push ebp
    c.ebp = R32(c.esp + 0x2Cu);  // 0013DF37 mov ebp, [esp+0x2C]
    Push(c, c.esi);  // 0013DF3B push esi
    c.esp = c.esp;  // 0013DF3C lea esp, [esp]
loc_0013DF40:
    c.eax = R32(c.ebp + 0x8u);  // 0013DF40 mov eax, [ebp+0x08]
    Push(c, c.eax);  // 0013DF43 push eax
    CallAt(c, R32(0x92222Cu), 0x0013DF4A);  // 0013DF44 call [0x0092222C]
    c.esi = c.eax;  // 0013DF4A mov esi, eax
    c.eax = R32(c.ebp + 0x8u);  // 0013DF4C mov eax, [ebp+0x08]
    c.esp = c.esp + 0x4u;  // 0013DF4F add esp, 0x04
    if (c.esi >= c.eax) {  // 0013DF54 jb 0x0013DF65
        c.ecx = c.esi + 0x4u;  // 0013DF56 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0013DF59 push ecx
        c.edx = c.esi + 0x1u;  // 0013DF5A lea edx, [esi+0x01]
        Push(c, c.edx);  // 0013DF5D push edx
        c.ecx = c.ebp;  // 0013DF5E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0013DF65);  // 0013DF60 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0013DF65 mov eax, [ebp]
    c.ecx = R32(c.eax + c.esi * 4);  // 0013DF68 mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 0013DF6B lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 0013DF6E push ecx
    c.edx = c.esp + 0x20u;  // 0013DF6F lea edx, [esp+0x20]
    Push(c, c.edx);  // 0013DF73 push edx
    CallAt(c, R32(0x922B20u), 0x0013DF7A);  // 0013DF74 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0013DF7A mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0013DF7C mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 0013DF80 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0013DF83 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 0013DF87 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.eax);  // 0013DF8A mov [esp+0x20], eax
    c.eax = R32(c.ebx + 0x8u);  // 0013DF8E mov eax, [ebx+0x08]
    c.esp = c.esp + 0x8u;  // 0013DF91 add esp, 0x08
    if (c.edi < c.eax) {  // 0013DF96 jnb 0x0013DF9F
        c.ecx = R32(c.ebx);  // 0013DF98 mov ecx, [ebx]
        c.eax = c.ecx + c.edi * 4;  // 0013DF9A lea eax, [ecx+edi*4]
        goto loc_0013DFB3;  // 0013DF9D jmp 0x0013DFB3
    }
    c.eax = c.edi + 0x1u;  // 0013DF9F lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 0013DFA2 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0013DFA5 push edx
    Push(c, c.eax);  // 0013DFA6 push eax
    c.ecx = c.ebx;  // 0013DFA7 mov ecx, ebx
    CallAt(c, 0x00015A90, 0x0013DFAE);  // 0013DFA9 call 0x00015A90
    c.eax = R32(c.ebx);  // 0013DFAE mov eax, [ebx]
    c.eax = c.eax + c.edi * 4;  // 0013DFB0 lea eax, [eax+edi*4]
loc_0013DFB3:
    c.edx = R32(c.eax);  // 0013DFB3 mov edx, [eax]
    c.ecx = c.esp + 0x10u;  // 0013DFB5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0013DFB9 push ecx
    Push(c, c.edx);  // 0013DFBA push edx
    CallAt(c, R32(0x922684u), 0x0013DFC1);  // 0013DFBB call [0x00922684]
    c.eax = R32(c.ebx + 0x8u);  // 0013DFC1 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x8u;  // 0013DFC4 add esp, 0x08
    c.edi = c.edi + 1u;  // 0013DFC7 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0013DF40;  // 0013DFCA jl 0x0013DF40
    c.esi = Pop(c);  // 0013DFD0 pop esi
    c.ebp = Pop(c);  // 0013DFD1 pop ebp
loc_0013DFD2:
    c.edi = Pop(c);  // 0013DFD2 pop edi
    c.ebx = Pop(c);  // 0013DFD3 pop ebx
    c.esp = c.esp + 0x18u;  // 0013DFD4 add esp, 0x18
    return Ret(c);  // 0013DFD7 ret
}
}  // namespace

DECOMP_FUNC(0012E160) { decomp::ScrField_Default_EF6522F9(ctx); }
DECOMP_FUNC(0012E1B0) { decomp::ScrField_IsSet_EF6522F9(ctx); }
DECOMP_FUNC(0012E210) { decomp::ScrField_Slot_E86F599A(ctx); }
DECOMP_FUNC(0012E240) { decomp::ScrField_IsSet_E86F599A(ctx); }
DECOMP_FUNC(0012E380) { decomp::ScrField_Default_18B0887B(ctx); }
DECOMP_FUNC(0012E3D0) { decomp::ScrField_IsSet_18B0887B(ctx); }
DECOMP_FUNC(0012E430) { decomp::ScrField_Default_2F66B4D8(ctx); }
DECOMP_FUNC(0012E470) { decomp::ScrField_IsSet_2F66B4D8(ctx); }
DECOMP_FUNC(0012E4D0) { decomp::ScrField_Default_C904BB71(ctx); }
DECOMP_FUNC(0012E570) { decomp::ScrField_Slot_D70ABFB1(ctx); }
DECOMP_FUNC(0012E5A0) { decomp::ScrField_IsSet_D70ABFB1(ctx); }
DECOMP_FUNC(0012E600) { decomp::ScrField_Default_185CAC5B(ctx); }
DECOMP_FUNC(0012E640) { decomp::ScrField_IsSet_185CAC5B(ctx); }
DECOMP_FUNC(0012E6A0) { decomp::ScrField_Default_185DADCA(ctx); }
DECOMP_FUNC(0012E6F0) { decomp::ScrField_IsSet_185DADCA(ctx); }
DECOMP_FUNC(0012E750) { decomp::ScrField_Default_6DCB7C56(ctx); }
DECOMP_FUNC(0012E790) { decomp::ScrField_IsSet_6DCB7C56(ctx); }
DECOMP_FUNC(0012E800) { decomp::ScrField_Default_2F31323B(ctx); }
DECOMP_FUNC(0012E840) { decomp::ScrField_Default_B330B301(ctx); }
DECOMP_FUNC(0012E880) { decomp::ScrField_IsSet_B330B301(ctx); }
DECOMP_FUNC(0012E8E0) { decomp::ScrField_Default_217D7784(ctx); }
DECOMP_FUNC(0012E930) { decomp::ScrField_IsSet_217D7784(ctx); }
DECOMP_FUNC(0012E990) { decomp::ScrField_Slot_DFE2186C(ctx); }
DECOMP_FUNC(0012E9C0) { decomp::ScrField_IsSet_DFE2186C(ctx); }
DECOMP_FUNC(0012EA20) { decomp::ScrField_Default_DA24DBE7(ctx); }
DECOMP_FUNC(0012EA70) { decomp::ScrField_IsSet_DA24DBE7(ctx); }
DECOMP_FUNC(0012EAD0) { decomp::ScrField_Default_262B2A4B(ctx); }
DECOMP_FUNC(0012EB20) { decomp::ScrField_IsSet_262B2A4B(ctx); }
DECOMP_FUNC(0012EB80) { decomp::ScrField_Default_B2F8556F(ctx); }
DECOMP_FUNC(0012EC70) { decomp::ScrField_Default_86550BE(ctx); }
DECOMP_FUNC(0012ECB0) { decomp::ScrField_IsSet_86550BE(ctx); }
DECOMP_FUNC(0012ED10) { decomp::ScrField_Default_EEAD8089(ctx); }
DECOMP_FUNC(0012ED60) { decomp::ScrField_IsSet_EEAD8089(ctx); }
DECOMP_FUNC(0012EDC0) { decomp::ScrField_Default_28667A5B(ctx); }
DECOMP_FUNC(0012EE10) { decomp::ScrField_IsSet_28667A5B(ctx); }
DECOMP_FUNC(0012EE70) { decomp::ScrField_Default_CD84C908(ctx); }
DECOMP_FUNC(0012EEB0) { decomp::ScrField_IsSet_CD84C908(ctx); }
DECOMP_FUNC(0012EF10) { decomp::ScrField_Default_E29137E5(ctx); }
DECOMP_FUNC(0012EF60) { decomp::ScrField_IsSet_E29137E5(ctx); }
DECOMP_FUNC(0012EFC0) { decomp::ScrField_Default_75C85F71(ctx); }
DECOMP_FUNC(0012F010) { decomp::ScrField_IsSet_75C85F71(ctx); }
DECOMP_FUNC(0012F070) { decomp::ScrField_Default_C54B0523(ctx); }
DECOMP_FUNC(0012F0C0) { decomp::ScrField_IsSet_C54B0523(ctx); }
DECOMP_FUNC(0012F120) { decomp::ScrField_Default_A8CE4655(ctx); }
DECOMP_FUNC(0012F160) { decomp::ScrField_IsSet_A8CE4655(ctx); }
DECOMP_FUNC(0012F990) { decomp::ScrField_SetString_46861906(ctx); }
DECOMP_FUNC(0012FD50) { decomp::ScrField_Default_185DADCA_12FD50(ctx); }
DECOMP_FUNC(001327E0) { decomp::ScrField_Default_D952B5CF_1327E0(ctx); }
DECOMP_FUNC(00132A00) { decomp::ScrField_Default_5CD3D8B8_132A00(ctx); }
DECOMP_FUNC(00132A50) { decomp::ScrField_Default_217D7784_132A50(ctx); }
DECOMP_FUNC(00134BE0) { decomp::ScrField_Default_7AB1FDF4_134BE0(ctx); }
DECOMP_FUNC(00134E60) { decomp::ScrField_Default_2F68C7A5(ctx); }
DECOMP_FUNC(00135150) { decomp::ScrField_Default_E0B632E1(ctx); }
DECOMP_FUNC(00135190) { decomp::ScrField_IsSet_E0B632E1(ctx); }
DECOMP_FUNC(001351F0) { decomp::ScrField_Default_E0B632E2(ctx); }
DECOMP_FUNC(00135230) { decomp::ScrField_IsSet_E0B632E2(ctx); }
DECOMP_FUNC(00135290) { decomp::ScrField_Default_9AF3E4C4(ctx); }
DECOMP_FUNC(001352D0) { decomp::ScrField_IsSet_9AF3E4C4(ctx); }
DECOMP_FUNC(00135330) { decomp::ScrField_Default_38B194(ctx); }
DECOMP_FUNC(00135370) { decomp::ScrField_IsSet_38B194(ctx); }
DECOMP_FUNC(001353D0) { decomp::ScrField_Default_2D7DB3F6(ctx); }
DECOMP_FUNC(00135410) { decomp::ScrField_IsSet_2D7DB3F6(ctx); }
DECOMP_FUNC(00135470) { decomp::Array_PickRandom(ctx); }
DECOMP_FUNC(001354F0) { decomp::Array_SetFlag0(ctx); }
DECOMP_FUNC(00135590) { decomp::Array_SetFlag1(ctx); }
DECOMP_FUNC(00135FB0) { decomp::Array_ReleaseStrings(ctx); }
DECOMP_FUNC(00136020) { decomp::Array_FreeAndRelease_136020(ctx); }
DECOMP_FUNC(00136070) { decomp::Array_FreeAndRelease_136070(ctx); }
DECOMP_FUNC(001360C0) { decomp::Array_Free(ctx); }
DECOMP_FUNC(001360D0) { decomp::Array_FreeAndRelease_1360D0(ctx); }
DECOMP_FUNC(0013DF20) { decomp::Array_MoveToRandomOrigins(ctx); }

// ---- from a1_r32.cpp ----
// Agent 1, round 32: small functions from 0x140090 to 0x15FEF0, more of the first missions' script code: script
// field slot getters and setters, vehicle set ups (the class name, health by skill, functor threads), script thread
// starts, and small callbacks that find an entity by name or forward undefined values to a callee.
// Named from what the code does.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) are indirect calls, as in the game.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ScrField_Slot_C4813666 (00140090): the slot of key 0xC4813666 in the entity's script table (0x17C080 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_C4813666(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00140090 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00140094 push eax
    CallAt(c, 0x0011DB20, 0x0014009A);  // 00140095 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014009A add esp, 0x04
    if (c.eax == 0) {  // 0014009F jnz 0x001400A6
        c.eax = 0x922E94u;  // 001400A1 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 001400A6 push 0xC4813666
    c.ecx = c.eax;  // 001400AB mov ecx, eax
    CallAt(c, 0x0017C080, 0x001400B2);  // 001400AD call 0x0017C080
    return Ret(c);  // 001400B2 ret
}

// Mission_NamedEntSpawnSetLevelName (001417A0): finds the entity by name (0x1366B0) and, when valid (0x922214), runs Mission_SpawnSetLevelName (0x136900) with a string
void Mission_NamedEntSpawnSetLevelName(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001417A0 push 0xFFFFFFFF
    Push(c, 0x36C518u);  // 001417A2 push 0x36C518
    c.eax = R32(c.fs_base);  // 001417A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001417AD push eax
    W32(c.fs_base, c.esp);  // 001417AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001417B5 push ecx
    Push(c, c.esi);  // 001417B6 push esi
    Push(c, c.ecx);  // 001417B7 push ecx
    c.eax = c.esp + 0x1Cu;  // 001417B8 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 001417BC mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 001417BE mov [esp+0x08], esp
    Push(c, c.eax);  // 001417C2 push eax
    W32(c.esp + 0x18u, 0x1u);  // 001417C3 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011D5E0, 0x001417D0);  // 001417CB call 0x0011D5E0
    c.ecx = c.esp + 0x8u;  // 001417D0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001417D4 push ecx
    CallAt(c, 0x001366B0, 0x001417DA);  // 001417D5 call 0x001366B0
    c.esi = R32(c.esp + 0xCu);  // 001417DA mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001417DE push esi
    CallAt(c, R32(0x922214u), 0x001417E5);  // 001417DF call [0x00922214]
    c.esp = c.esp + 0xCu;  // 001417E5 add esp, 0x0C
    if (c.eax != 0) {  // 001417EA jz 0x0014180E
        Push(c, c.ecx);  // 001417EC push ecx
        c.edx = c.esp + 0x20u;  // 001417ED lea edx, [esp+0x20]
        c.ecx = c.esp;  // 001417F1 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 001417F3 mov [esp+0x08], esp
        Push(c, c.edx);  // 001417F7 push edx
        CallAt(c, 0x0011D5E0, 0x001417FD);  // 001417F8 call 0x0011D5E0
        Push(c, c.ecx);  // 001417FD push ecx
        c.eax = c.esp;  // 001417FE mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 00141800 mov [esp+0x0C], esp
        W32(c.eax, c.esi);  // 00141804 mov [eax], esi
        CallAt(c, 0x00136900, 0x0014180B);  // 00141806 call 0x00136900
        c.esp = c.esp + 0x8u;  // 0014180B add esp, 0x08
    }
    c.ecx = c.esp + 0x18u;  // 0014180E lea ecx, [esp+0x18]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00141812 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0014181C);  // 00141817 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0014181C lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00141820 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0014182D);  // 00141828 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0014182D mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00141831 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00141838 pop esi
    c.esp = c.esp + 0x10u;  // 00141839 add esp, 0x10
    return Ret(c);  // 0014183C ret
}

// ScrField_Slot_677E856B (00146420): the slot of key 0x677E856B in the entity's script table (0x17C280 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_677E856B(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146420 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146424 push eax
    CallAt(c, 0x0011DB20, 0x0014642A);  // 00146425 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014642A add esp, 0x04
    if (c.eax == 0) {  // 0014642F jnz 0x00146436
        c.eax = 0x922E94u;  // 00146431 mov eax, 0x922E94
    }
    Push(c, 0x677E856Bu);  // 00146436 push 0x677E856B
    c.ecx = c.eax;  // 0014643B mov ecx, eax
    CallAt(c, 0x0017C280, 0x00146442);  // 0014643D call 0x0017C280
    return Ret(c);  // 00146442 ret
}

// ScrField_Slot_DECA7F50 (001464C0): the slot of key 0xDECA7F50 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_DECA7F50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001464C0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001464C4 push eax
    CallAt(c, 0x0011DB20, 0x001464CA);  // 001464C5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001464CA add esp, 0x04
    if (c.eax == 0) {  // 001464CF jnz 0x001464D6
        c.eax = 0x922E94u;  // 001464D1 mov eax, 0x922E94
    }
    Push(c, 0xDECA7F50u);  // 001464D6 push 0xDECA7F50
    c.ecx = c.eax;  // 001464DB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001464E2);  // 001464DD call 0x0045CD50
    return Ret(c);  // 001464E2 ret
}

// ScrField_Slot_4F7C0A56 (00146560): the slot of key 0x4F7C0A56 in the entity's script table (0x602A40 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_4F7C0A56(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146560 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146564 push eax
    CallAt(c, 0x0011DB20, 0x0014656A);  // 00146565 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014656A add esp, 0x04
    if (c.eax == 0) {  // 0014656F jnz 0x00146576
        c.eax = 0x922E94u;  // 00146571 mov eax, 0x922E94
    }
    Push(c, 0x4F7C0A56u);  // 00146576 push 0x4F7C0A56
    c.ecx = c.eax;  // 0014657B mov ecx, eax
    CallAt(c, 0x00602A40, 0x00146582);  // 0014657D call 0x00602A40
    return Ret(c);  // 00146582 ret
}

// ScrField_Slot_C548BCB7 (00146600): the slot of key 0xC548BCB7 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_C548BCB7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146600 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146604 push eax
    CallAt(c, 0x0011DB20, 0x0014660A);  // 00146605 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014660A add esp, 0x04
    if (c.eax == 0) {  // 0014660F jnz 0x00146616
        c.eax = 0x922E94u;  // 00146611 mov eax, 0x922E94
    }
    Push(c, 0xC548BCB7u);  // 00146616 push 0xC548BCB7
    c.ecx = c.eax;  // 0014661B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146622);  // 0014661D call 0x0045CD50
    return Ret(c);  // 00146622 ret
}

// ScrField_Slot_512D9463 (001466A0): the slot of key 0x512D9463 in the entity's script table (0x17C280 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_512D9463(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001466A0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001466A4 push eax
    CallAt(c, 0x0011DB20, 0x001466AA);  // 001466A5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001466AA add esp, 0x04
    if (c.eax == 0) {  // 001466AF jnz 0x001466B6
        c.eax = 0x922E94u;  // 001466B1 mov eax, 0x922E94
    }
    Push(c, 0x512D9463u);  // 001466B6 push 0x512D9463
    c.ecx = c.eax;  // 001466BB mov ecx, eax
    CallAt(c, 0x0017C280, 0x001466C2);  // 001466BD call 0x0017C280
    return Ret(c);  // 001466C2 ret
}

// ScrField_Slot_B89AEC99 (00146740): the slot of key 0xB89AEC99 in the entity's script table (0x602A40 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_B89AEC99(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146740 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146744 push eax
    CallAt(c, 0x0011DB20, 0x0014674A);  // 00146745 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014674A add esp, 0x04
    if (c.eax == 0) {  // 0014674F jnz 0x00146756
        c.eax = 0x922E94u;  // 00146751 mov eax, 0x922E94
    }
    Push(c, 0xB89AEC99u);  // 00146756 push 0xB89AEC99
    c.ecx = c.eax;  // 0014675B mov ecx, eax
    CallAt(c, 0x00602A40, 0x00146762);  // 0014675D call 0x00602A40
    return Ret(c);  // 00146762 ret
}

// ScrField_Slot_AEAE4E0B (00146880): the slot of key 0xAEAE4E0B in the entity's script table (0x17C400 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_AEAE4E0B(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146880 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146884 push eax
    CallAt(c, 0x0011DB20, 0x0014688A);  // 00146885 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014688A add esp, 0x04
    if (c.eax == 0) {  // 0014688F jnz 0x00146896
        c.eax = 0x922E94u;  // 00146891 mov eax, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 00146896 push 0xAEAE4E0B
    c.ecx = c.eax;  // 0014689B mov ecx, eax
    CallAt(c, 0x0017C400, 0x001468A2);  // 0014689D call 0x0017C400
    return Ret(c);  // 001468A2 ret
}

// ScrField_Slot_325B53 (00146920): the slot of key 0x325B53 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_325B53(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146920 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146924 push eax
    CallAt(c, 0x0011DB20, 0x0014692A);  // 00146925 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014692A add esp, 0x04
    if (c.eax == 0) {  // 0014692F jnz 0x00146936
        c.eax = 0x922E94u;  // 00146931 mov eax, 0x922E94
    }
    Push(c, 0x325B53u);  // 00146936 push 0x325B53
    c.ecx = c.eax;  // 0014693B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146942);  // 0014693D call 0x0045CD50
    return Ret(c);  // 00146942 ret
}

// ScrField_Slot_E337F297 (00146A60): the slot of key 0xE337F297 in the entity's script table (0x17C6C0 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_E337F297(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146A60 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146A64 push eax
    CallAt(c, 0x0011DB20, 0x00146A6A);  // 00146A65 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146A6A add esp, 0x04
    if (c.eax == 0) {  // 00146A6F jnz 0x00146A76
        c.eax = 0x922E94u;  // 00146A71 mov eax, 0x922E94
    }
    Push(c, 0xE337F297u);  // 00146A76 push 0xE337F297
    c.ecx = c.eax;  // 00146A7B mov ecx, eax
    CallAt(c, 0x0017C6C0, 0x00146A82);  // 00146A7D call 0x0017C6C0
    return Ret(c);  // 00146A82 ret
}

// ScrField_Slot_4CED49F6 (00146B00): the slot of key 0x4CED49F6 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_4CED49F6(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146B00 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146B04 push eax
    CallAt(c, 0x0011DB20, 0x00146B0A);  // 00146B05 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146B0A add esp, 0x04
    if (c.eax == 0) {  // 00146B0F jnz 0x00146B16
        c.eax = 0x922E94u;  // 00146B11 mov eax, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 00146B16 push 0x4CED49F6
    c.ecx = c.eax;  // 00146B1B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146B22);  // 00146B1D call 0x0045CD50
    return Ret(c);  // 00146B22 ret
}

// ScrField_Slot_EF260D98 (00146BA0): the slot of key 0xEF260D98 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_EF260D98(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146BA0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146BA4 push eax
    CallAt(c, 0x0011DB20, 0x00146BAA);  // 00146BA5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146BAA add esp, 0x04
    if (c.eax == 0) {  // 00146BAF jnz 0x00146BB6
        c.eax = 0x922E94u;  // 00146BB1 mov eax, 0x922E94
    }
    Push(c, 0xEF260D98u);  // 00146BB6 push 0xEF260D98
    c.ecx = c.eax;  // 00146BBB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146BC2);  // 00146BBD call 0x0045CD50
    return Ret(c);  // 00146BC2 ret
}

// ScrField_Slot_E2A39A33 (00146C40): the slot of key 0xE2A39A33 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_E2A39A33(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146C40 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146C44 push eax
    CallAt(c, 0x0011DB20, 0x00146C4A);  // 00146C45 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146C4A add esp, 0x04
    if (c.eax == 0) {  // 00146C4F jnz 0x00146C56
        c.eax = 0x922E94u;  // 00146C51 mov eax, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 00146C56 push 0xE2A39A33
    c.ecx = c.eax;  // 00146C5B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146C62);  // 00146C5D call 0x0045CD50
    return Ret(c);  // 00146C62 ret
}

// ScrField_Slot_E104FD5C (00146CE0): the slot of key 0xE104FD5C in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_E104FD5C(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146CE0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146CE4 push eax
    CallAt(c, 0x0011DB20, 0x00146CEA);  // 00146CE5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146CEA add esp, 0x04
    if (c.eax == 0) {  // 00146CEF jnz 0x00146CF6
        c.eax = 0x922E94u;  // 00146CF1 mov eax, 0x922E94
    }
    Push(c, 0xE104FD5Cu);  // 00146CF6 push 0xE104FD5C
    c.ecx = c.eax;  // 00146CFB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146D02);  // 00146CFD call 0x0045CD50
    return Ret(c);  // 00146D02 ret
}

// ScrField_Slot_5C4CEB7 (00146D80): the slot of key 0x5C4CEB7 in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_5C4CEB7(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146D80 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146D84 push eax
    CallAt(c, 0x0011DB20, 0x00146D8A);  // 00146D85 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146D8A add esp, 0x04
    if (c.eax == 0) {  // 00146D8F jnz 0x00146D96
        c.eax = 0x922E94u;  // 00146D91 mov eax, 0x922E94
    }
    Push(c, 0x5C4CEB7u);  // 00146D96 push 0x5C4CEB7
    c.ecx = c.eax;  // 00146D9B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146DA2);  // 00146D9D call 0x0045CD50
    return Ret(c);  // 00146DA2 ret
}

// ScrField_Slot_9ECCE58A (00146E20): the slot of key 0x9ECCE58A in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_9ECCE58A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146E20 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146E24 push eax
    CallAt(c, 0x0011DB20, 0x00146E2A);  // 00146E25 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146E2A add esp, 0x04
    if (c.eax == 0) {  // 00146E2F jnz 0x00146E36
        c.eax = 0x922E94u;  // 00146E31 mov eax, 0x922E94
    }
    Push(c, 0x9ECCE58Au);  // 00146E36 push 0x9ECCE58A
    c.ecx = c.eax;  // 00146E3B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146E42);  // 00146E3D call 0x0045CD50
    return Ret(c);  // 00146E42 ret
}

// ScrField_Slot_2CD69A2A (00146EC0): the slot of key 0x2CD69A2A in the entity's script table (0x17C660 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_2CD69A2A(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146EC0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146EC4 push eax
    CallAt(c, 0x0011DB20, 0x00146ECA);  // 00146EC5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146ECA add esp, 0x04
    if (c.eax == 0) {  // 00146ECF jnz 0x00146ED6
        c.eax = 0x922E94u;  // 00146ED1 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00146ED6 push 0x2CD69A2A
    c.ecx = c.eax;  // 00146EDB mov ecx, eax
    CallAt(c, 0x0017C660, 0x00146EE2);  // 00146EDD call 0x0017C660
    return Ret(c);  // 00146EE2 ret
}

// ScrField_Slot_B0996BDC (00146F60): the slot of key 0xB0996BDC in the entity's script table (0x45CD50 finds or adds it; the level table 0x922E94 when it has none)
void ScrField_Slot_B0996BDC(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00146F60 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00146F64 push eax
    CallAt(c, 0x0011DB20, 0x00146F6A);  // 00146F65 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00146F6A add esp, 0x04
    if (c.eax == 0) {  // 00146F6F jnz 0x00146F76
        c.eax = 0x922E94u;  // 00146F71 mov eax, 0x922E94
    }
    Push(c, 0xB0996BDCu);  // 00146F76 push 0xB0996BDC
    c.ecx = c.eax;  // 00146F7B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00146F82);  // 00146F7D call 0x0045CD50
    return Ret(c);  // 00146F82 ret
}

// ScrField_SetHandle_E104FD5C (00149A80): sets key 0xE104FD5C of the entity's script table (0x45CD50 slot; the level table 0x922E94 when it has none) to the argument (0x15B50)
void ScrField_SetHandle_E104FD5C(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00149A80 mov ecx, [esp+0x04]
    c.eax = c.esp + 0x8u;  // 00149A84 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00149A88 push eax
    Push(c, c.ecx);  // 00149A89 push ecx
    CallAt(c, 0x0011DB20, 0x00149A8F);  // 00149A8A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00149A8F add esp, 0x04
    if (c.eax == 0) {  // 00149A94 jnz 0x00149A9B
        c.eax = 0x922E94u;  // 00149A96 mov eax, 0x922E94
    }
    Push(c, 0xE104FD5Cu);  // 00149A9B push 0xE104FD5C
    c.ecx = c.eax;  // 00149AA0 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00149AA7);  // 00149AA2 call 0x0045CD50
    c.ecx = c.eax;  // 00149AA7 mov ecx, eax
    CallAt(c, 0x00015B50, 0x00149AAE);  // 00149AA9 call 0x00015B50
    return Ret(c);  // 00149AAE ret
}
}  // namespace

DECOMP_FUNC(00140090) { decomp::ScrField_Slot_C4813666(ctx); }
DECOMP_FUNC(001417A0) { decomp::Mission_NamedEntSpawnSetLevelName(ctx); }
DECOMP_FUNC(00146420) { decomp::ScrField_Slot_677E856B(ctx); }
DECOMP_FUNC(001464C0) { decomp::ScrField_Slot_DECA7F50(ctx); }
DECOMP_FUNC(00146560) { decomp::ScrField_Slot_4F7C0A56(ctx); }
DECOMP_FUNC(00146600) { decomp::ScrField_Slot_C548BCB7(ctx); }
DECOMP_FUNC(001466A0) { decomp::ScrField_Slot_512D9463(ctx); }
DECOMP_FUNC(00146740) { decomp::ScrField_Slot_B89AEC99(ctx); }
DECOMP_FUNC(00146880) { decomp::ScrField_Slot_AEAE4E0B(ctx); }
DECOMP_FUNC(00146920) { decomp::ScrField_Slot_325B53(ctx); }
DECOMP_FUNC(00146A60) { decomp::ScrField_Slot_E337F297(ctx); }
DECOMP_FUNC(00146B00) { decomp::ScrField_Slot_4CED49F6(ctx); }
DECOMP_FUNC(00146BA0) { decomp::ScrField_Slot_EF260D98(ctx); }
DECOMP_FUNC(00146C40) { decomp::ScrField_Slot_E2A39A33(ctx); }
DECOMP_FUNC(00146CE0) { decomp::ScrField_Slot_E104FD5C(ctx); }
DECOMP_FUNC(00146D80) { decomp::ScrField_Slot_5C4CEB7(ctx); }
DECOMP_FUNC(00146E20) { decomp::ScrField_Slot_9ECCE58A(ctx); }
DECOMP_FUNC(00146EC0) { decomp::ScrField_Slot_2CD69A2A(ctx); }
DECOMP_FUNC(00146F60) { decomp::ScrField_Slot_B0996BDC(ctx); }
DECOMP_FUNC(00149A80) { decomp::ScrField_SetHandle_E104FD5C(ctx); }

// ---- from a1_r34.cpp ----
// Agent 1, round 34: small functions from 0x17A550 to 0x17F490, the script runtime's containers: the script
// functors (each a vtable with a constructor that stores the function and its arguments, a run that calls the
// function with copies of them and a destructor that releases them), argument slot sets, script arrays' element
// access, the typed script tables' find-or-add and find-and-copy, and list node erases.
// Named from what the code does; a functor class is named after its vtable.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) and through a functor's function pointer are indirect calls, as in the
// game.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ScrTable_GetVecOrAdd (0017ED70): finds a key (0x17CB40) or adds it with the undefined vector (0x17E680); returns its entry
void ScrTable_GetVecOrAdd(X86Context& c) {
    c.esp = c.esp - 0x24u;  // 0017ED70 sub esp, 0x24
    Push(c, c.esi);  // 0017ED73 push esi
    Push(c, c.edi);  // 0017ED74 push edi
    c.edi = R32(c.esp + 0x30u);  // 0017ED75 mov edi, [esp+0x30]
    Push(c, c.edi);  // 0017ED79 push edi
    c.eax = c.esp + 0x34u;  // 0017ED7A lea eax, [esp+0x34]
    Push(c, c.eax);  // 0017ED7E push eax
    c.esi = c.ecx;  // 0017ED7F mov esi, ecx
    CallAt(c, 0x0017CB40, 0x0017ED86);  // 0017ED81 call 0x0017CB40
    c.eax = R32(c.esp + 0x30u);  // 0017ED86 mov eax, [esp+0x30]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0017ED8D jnz 0x0017EDDA
        LoadSS(c, 0, R32(0x922EB8u));  // 0017ED8F movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.edi);  // 0017ED97 mov ecx, [edi]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0017ED99 movss [esp+0x10], xmm0
        c.edx = R32(c.esp + 0x10u);  // 0017ED9F mov edx, [esp+0x10]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0017EDA3 movss [esp+0x14], xmm0
        c.eax = R32(c.esp + 0x14u);  // 0017EDA9 mov eax, [esp+0x14]
        W32(c.esp + 0x1Cu, c.ecx);  // 0017EDAD mov [esp+0x1C], ecx
        W32(c.esp + 0x20u, c.edx);  // 0017EDB1 mov [esp+0x20], edx
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0017EDB5 movss [esp+0x18], xmm0
        c.ecx = R32(c.esp + 0x18u);  // 0017EDBB mov ecx, [esp+0x18]
        c.edx = c.esp + 0x1Cu;  // 0017EDBF lea edx, [esp+0x1C]
        W32(c.esp + 0x24u, c.eax);  // 0017EDC3 mov [esp+0x24], eax
        Push(c, c.edx);  // 0017EDC7 push edx
        c.eax = c.esp + 0xCu;  // 0017EDC8 lea eax, [esp+0x0C]
        W32(c.esp + 0x2Cu, c.ecx);  // 0017EDCC mov [esp+0x2C], ecx
        Push(c, c.eax);  // 0017EDD0 push eax
        c.ecx = c.esi;  // 0017EDD1 mov ecx, esi
        CallAt(c, 0x0017E680, 0x0017EDD8);  // 0017EDD3 call 0x0017E680
        c.eax = R32(c.eax);  // 0017EDD8 mov eax, [eax]
    }
    c.edi = Pop(c);  // 0017EDDA pop edi
    c.eax = c.eax + 0xCu;  // 0017EDDB add eax, 0x0C
    c.esi = Pop(c);  // 0017EDDE pop esi
    c.esp = c.esp + 0x24u;  // 0017EDDF add esp, 0x24
    return Ret(c, 0x4);  // 0017EDE2 ret 0x04
}
}  // namespace
DECOMP_FUNC(0017ED70) { decomp::ScrTable_GetVecOrAdd(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: static initializers of a handle table and the vehicle physics pool.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r1.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// StaticInit_HandleTable_8dda2c (003731E0): static init: the handle table at 0x8DD208 (HandleTable256_Init) and the three words at 0x8DDA2C cleared
void StaticInit_HandleTable_8dda2c(X86Context& c) {
    c.eax = 0x8DD208u;  // 003731E0 mov eax, 0x8DD208
    CallAt(c, 0x00014780, 0x003731EA);  // 003731E5 call 0x00014780
    c.eax = 0u;  // 003731EA xor eax, eax
    W32(0x8DDA2Cu, c.eax);  // 003731EC mov [0x008DDA2C], eax
    W32(0x8DDA30u, c.eax);  // 003731F1 mov [0x008DDA30], eax
    W32(0x8DDA34u, c.eax);  // 003731F6 mov [0x008DDA34], eax
    return Ret(c);  // 003731FB ret
}

// StaticInit_VehiclePhysPool (00377A30): static init: the vehicle physics pool 0x8FE0D0 reset and its at-exit (0x379D40) registered
void StaticInit_VehiclePhysPool(X86Context& c) {
    c.eax = 0x8FE0D0u;  // 00377A30 mov eax, 0x8FE0D0
    CallAt(c, 0x0002B8C0, 0x00377A3A);  // 00377A35 call 0x0002B8C0
    Push(c, 0x379D40u);  // 00377A3A push 0x379D40
    CallAt(c, 0x001EED36, 0x00377A44);  // 00377A3F call 0x001EED36
    c.ecx = Pop(c);  // 00377A44 pop ecx
    return Ret(c);  // 00377A45 ret
}
}  // namespace decomp

DECOMP_FUNC(003731E0) { decomp::StaticInit_HandleTable_8dda2c(ctx); }
DECOMP_FUNC(00377A30) { decomp::StaticInit_VehiclePhysPool(ctx); }
// ---- a1 round 1 ----
// Agent 1, round 1: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// std_exception_CtorString (00013D90): an exception with a message string (vtable 0x7F6748): the base built (0x1EF700) and the string at +0xC copied from the argument
void std_exception_CtorString(X86Context& c) {
    Push(c, c.esi);  // 00013D90 push esi
    c.esi = c.ecx;  // 00013D91 mov esi, ecx
    CallAt(c, 0x001EF700, 0x00013D98);  // 00013D93 call 0x001EF700
    c.eax = 0u;  // 00013D98 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 00013D9A lea ecx, [esi+0x0C]
    W32(c.esi, 0x7F6748u);  // 00013D9D mov dword ptr [esi], 0x7F6748
    Push(c, 0xFFFFFFFFu);  // 00013DA3 push 0xFFFFFFFF
    W32(c.ecx + 0x14u, c.eax);  // 00013DA5 mov [ecx+0x14], eax
    W32(c.ecx + 0x18u, 0xFu);  // 00013DA8 mov dword ptr [ecx+0x18], 0x0F
    Push(c, c.eax);  // 00013DAF push eax
    W8(c.ecx + 0x4u, uint8_t((c.eax & 0xFF)));  // 00013DB0 mov byte ptr [ecx+0x04], al
    c.eax = R32(c.esp + 0x10u);  // 00013DB3 mov eax, [esp+0x10]
    Push(c, c.eax);  // 00013DB7 push eax
    CallAt(c, 0x00014CE0, 0x00013DBD);  // 00013DB8 call 0x00014CE0
    c.eax = c.esi;  // 00013DBD mov eax, esi
    c.esi = Pop(c);  // 00013DBF pop esi
    return Ret(c, 0x4);  // 00013DC0 ret 0x04
}

// std_string_CtorCStr (000153B0): a std::string (ecx) built empty and assigned the C string argument (0x15920 with its length)
void std_string_CtorCStr(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 000153B0 mov edx, [esp+0x04]
    Push(c, c.esi);  // 000153B4 push esi
    c.esi = c.ecx;  // 000153B5 mov esi, ecx
    c.eax = c.edx;  // 000153B7 mov eax, edx
    Push(c, c.edi);  // 000153B9 push edi
    W32(c.esi + 0x18u, 0xFu);  // 000153BA mov dword ptr [esi+0x18], 0x0F
    W32(c.esi + 0x14u, 0x0u);  // 000153C1 mov dword ptr [esi+0x14], 0x00
    W8(c.esi + 0x4u, uint8_t(0x0u));  // 000153C8 mov byte ptr [esi+0x04], 0x00
    c.edi = c.eax + 0x1u;  // 000153CC lea edi, [eax+0x01]
loc_000153D0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000153D0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 000153D2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_000153D0;  // 000153D5 jnz 0x000153D0
    c.eax = c.eax - c.edi;  // 000153D7 sub eax, edi
    Push(c, c.eax);  // 000153D9 push eax
    Push(c, c.edx);  // 000153DA push edx
    c.ecx = c.esi;  // 000153DB mov ecx, esi
    CallAt(c, 0x00015920, 0x000153E2);  // 000153DD call 0x00015920
    c.edi = Pop(c);  // 000153E2 pop edi
    c.eax = c.esi;  // 000153E3 mov eax, esi
    c.esi = Pop(c);  // 000153E5 pop esi
    return Ret(c, 0x4);  // 000153E6 ret 0x04
}

// StringException_Dtor (0001C290): an exception with a message string (vtable 0x7F6748): the string's heap text freed when it has one, the string emptied, then the base destructor (0x1EF760)
void StringException_Dtor(X86Context& c) {
    Push(c, c.esi);  // 0001C290 push esi
    c.esi = c.ecx;  // 0001C291 mov esi, ecx
    W32(c.esi, 0x7F6748u);  // 0001C293 mov dword ptr [esi], 0x7F6748
    if (R32(c.esi + 0x24u) >= 0x10u) {  // 0001C29D jb 0x0001C2AB
        c.eax = R32(c.esi + 0x10u);  // 0001C29F mov eax, [esi+0x10]
        Push(c, c.eax);  // 0001C2A2 push eax
        CallAt(c, 0x000428D0, 0x0001C2A8);  // 0001C2A3 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001C2A8 add esp, 0x04
    }
    c.eax = 0u;  // 0001C2AB xor eax, eax
    W32(c.esi + 0x24u, 0xFu);  // 0001C2AD mov dword ptr [esi+0x24], 0x0F
    W32(c.esi + 0x20u, c.eax);  // 0001C2B4 mov [esi+0x20], eax
    W8(c.esi + 0x10u, uint8_t((c.eax & 0xFF)));  // 0001C2B7 mov byte ptr [esi+0x10], al
    c.ecx = c.esi;  // 0001C2BA mov ecx, esi
    c.esi = Pop(c);  // 0001C2BC pop esi
    return Jump(c, 0x001EF760);  // 0001C2BD jmp 0x001EF760
}

// StringException_DeletingDtor (0001C2D0): the same, then the object freed when bit 0 of the flag is set (ret 4)
void StringException_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0001C2D0 push esi
    c.esi = c.ecx;  // 0001C2D1 mov esi, ecx
    W32(c.esi, 0x7F6748u);  // 0001C2D3 mov dword ptr [esi], 0x7F6748
    if (R32(c.esi + 0x24u) >= 0x10u) {  // 0001C2DD jb 0x0001C2EB
        c.eax = R32(c.esi + 0x10u);  // 0001C2DF mov eax, [esi+0x10]
        Push(c, c.eax);  // 0001C2E2 push eax
        CallAt(c, 0x000428D0, 0x0001C2E8);  // 0001C2E3 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001C2E8 add esp, 0x04
    }
    c.eax = 0u;  // 0001C2EB xor eax, eax
    W32(c.esi + 0x24u, 0xFu);  // 0001C2ED mov dword ptr [esi+0x24], 0x0F
    W32(c.esi + 0x20u, c.eax);  // 0001C2F4 mov [esi+0x20], eax
    c.ecx = c.esi;  // 0001C2F7 mov ecx, esi
    W8(c.esi + 0x10u, uint8_t((c.eax & 0xFF)));  // 0001C2F9 mov byte ptr [esi+0x10], al
    CallAt(c, 0x001EF760, 0x0001C301);  // 0001C2FC call 0x001EF760
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001C306 jz 0x0001C311
        Push(c, c.esi);  // 0001C308 push esi
        CallAt(c, 0x000428D0, 0x0001C30E);  // 0001C309 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001C30E add esp, 0x04
    }
    c.eax = c.esi;  // 0001C311 mov eax, esi
    c.esi = Pop(c);  // 0001C313 pop esi
    return Ret(c, 0x4);  // 0001C314 ret 0x04
}

// ResourceManager_DeletingDtor (0001EC40): a resource manager (vtable 0x832614) destructed (ResourceManager_Destruct) and freed when bit 0 of the flag is set
void ResourceManager_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0001EC40 push esi
    c.esi = c.ecx;  // 0001EC41 mov esi, ecx
    W32(c.esi, 0x832614u);  // 0001EC43 mov dword ptr [esi], 0x832614
    CallAt(c, 0x0028D7D0, 0x0001EC4E);  // 0001EC49 call 0x0028D7D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0001EC53 jz 0x0001EC5E
        Push(c, c.esi);  // 0001EC55 push esi
        CallAt(c, 0x000428D0, 0x0001EC5B);  // 0001EC56 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001EC5B add esp, 0x04
    }
    c.eax = c.esi;  // 0001EC5E mov eax, esi
    c.esi = Pop(c);  // 0001EC60 pop esi
    return Ret(c, 0x4);  // 0001EC61 ret 0x04
}

// std_string_AssignCStr (0001EDD0): the std::string argument assigned the C string in edx (0x15920 with its length)
void std_string_AssignCStr(X86Context& c) {
    c.eax = c.edx;  // 0001EDD0 mov eax, edx
    Push(c, c.esi);  // 0001EDD2 push esi
    c.esi = c.eax + 0x1u;  // 0001EDD3 lea esi, [eax+0x01]
loc_0001EDD6:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0001EDD6 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0001EDD8 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0001EDD6;  // 0001EDDB jnz 0x0001EDD6
    c.ecx = R32(c.esp + 0x8u);  // 0001EDDD mov ecx, [esp+0x08]
    c.eax = c.eax - c.esi;  // 0001EDE1 sub eax, esi
    Push(c, c.eax);  // 0001EDE3 push eax
    Push(c, c.edx);  // 0001EDE4 push edx
    CallAt(c, 0x00015920, 0x0001EDEA);  // 0001EDE5 call 0x00015920
    c.esi = Pop(c);  // 0001EDEA pop esi
    return Ret(c, 0x4);  // 0001EDEB ret 0x04
}

// std_string_AppendCStr (0001EDF0): the C string in ecx and its length handed to 0x20890 with edx the argument (an append)
void std_string_AppendCStr(X86Context& c) {
    c.eax = c.ecx;  // 0001EDF0 mov eax, ecx
    Push(c, c.esi);  // 0001EDF2 push esi
    c.esi = c.eax + 0x1u;  // 0001EDF3 lea esi, [eax+0x01]
loc_0001EDF6:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0001EDF6 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0001EDF8 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_0001EDF6;  // 0001EDFB jnz 0x0001EDF6
    c.edx = R32(c.esp + 0x8u);  // 0001EDFD mov edx, [esp+0x08]
    c.eax = c.eax - c.esi;  // 0001EE01 sub eax, esi
    CallAt(c, 0x00020890, 0x0001EE08);  // 0001EE03 call 0x00020890
    c.esi = Pop(c);  // 0001EE08 pop esi
    return Ret(c, 0x4);  // 0001EE09 ret 0x04
}

// std_string_KeyLess (00020120): al 1 when the std::string key at ecx compares below the one at eax (0x23320)
void std_string_KeyLess(X86Context& c) {
    c.edx = R32(c.eax + 0x14u);  // 00020120 mov edx, [eax+0x14]
    if (R32(c.eax + 0x18u) >= 0x10u) {  // 00020127 jb 0x0002012E
        c.eax = R32(c.eax + 0x4u);  // 00020129 mov eax, [eax+0x04]
        goto loc_00020131;  // 0002012C jmp 0x00020131
    }
    c.eax = c.eax + 0x4u;  // 0002012E add eax, 0x04
loc_00020131:
    Push(c, c.edx);  // 00020131 push edx
    Push(c, c.eax);  // 00020132 push eax
    c.eax = R32(c.ecx + 0x14u);  // 00020133 mov eax, [ecx+0x14]
    Push(c, 0x0u);  // 00020136 push 0x00
    CallAt(c, 0x00023320, 0x0002013D);  // 00020138 call 0x00023320
    c.ecx = 0u;  // 0002013D xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < 0) ? 1u : 0u);  // 00020141 setl cl
    SetLow8(c.eax, (c.ecx & 0xFF));  // 00020144 mov al, cl
    return Ret(c);  // 00020146 ret
}

// std_vector_string_Ufill (00020470): 0x23480 run on the arguments; returns edi + esi * 0x1C (the end of the filled range)
void std_vector_string_Ufill(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00020470 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00020474 push eax
    Push(c, c.ecx);  // 00020475 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00020476 mov ecx, [esp+0x0C]
    Push(c, c.esi);  // 0002047A push esi
    Push(c, c.edi);  // 0002047B push edi
    CallAt(c, 0x00023480, 0x00020481);  // 0002047C call 0x00023480
    c.eax = c.esi;  // 00020481 mov eax, esi
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x1Cu));  // 00020483 imul eax, eax, 0x1C
    c.esp = c.esp + 0x10u;  // 00020486 add esp, 0x10
    c.eax = c.eax + c.edi;  // 00020489 add eax, edi
    return Ret(c, 0x4);  // 0002048B ret 0x04
}

// std_tree_NodeCtor29 (00022560): a map node (esi) of links eax, ecx, edx, its std::string key at +0xC copied from the argument, its colour byte (+0x28) from the second, +0x29 cleared
void std_tree_NodeCtor29(X86Context& c) {
    W32(c.esi, c.eax);  // 00022560 mov [esi], eax
    c.eax = R32(c.esp + 0x4u);  // 00022562 mov eax, [esp+0x04]
    W32(c.esi + 0x4u, c.ecx);  // 00022566 mov [esi+0x04], ecx
    Push(c, 0xFFFFFFFFu);  // 00022569 push 0xFFFFFFFF
    c.ecx = c.esi + 0xCu;  // 0002256B lea ecx, [esi+0x0C]
    W32(c.esi + 0x8u, c.edx);  // 0002256E mov [esi+0x08], edx
    Push(c, 0x0u);  // 00022571 push 0x00
    W32(c.ecx + 0x18u, 0xFu);  // 00022573 mov dword ptr [ecx+0x18], 0x0F
    W32(c.ecx + 0x14u, 0x0u);  // 0002257A mov dword ptr [ecx+0x14], 0x00
    Push(c, c.eax);  // 00022581 push eax
    W8(c.ecx + 0x4u, uint8_t(0x0u));  // 00022582 mov byte ptr [ecx+0x04], 0x00
    CallAt(c, 0x00014CE0, 0x0002258B);  // 00022586 call 0x00014CE0
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 0002258B mov cl, byte ptr [esp+0x08]
    W8(c.esi + 0x28u, uint8_t((c.ecx & 0xFF)));  // 0002258F mov byte ptr [esi+0x28], cl
    W8(c.esi + 0x29u, uint8_t(0x0u));  // 00022592 mov byte ptr [esi+0x29], 0x00
    c.eax = c.esi;  // 00022596 mov eax, esi
    return Ret(c, 0x8);  // 00022598 ret 0x08
}

// std_vector_string_Ucopy (000232B0): the copy (0x235B0) with the arguments and ecx, edx reordered (ret 8)
void std_vector_string_Ucopy(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000232B0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000232B4 push eax
    c.eax = R32(c.esp + 0x8u);  // 000232B5 mov eax, [esp+0x08]
    Push(c, c.ecx);  // 000232B9 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 000232BA mov ecx, [esp+0x10]
    Push(c, c.edx);  // 000232BE push edx
    Push(c, c.eax);  // 000232BF push eax
    CallAt(c, 0x000235B0, 0x000232C5);  // 000232C0 call 0x000235B0
    c.esp = c.esp + 0x10u;  // 000232C5 add esp, 0x10
    return Ret(c, 0x8);  // 000232C8 ret 0x08
}

// std_string_ConstructCopy (00023550): when ecx is set, a std::string built empty there and assigned the argument string (0x14CE0, whole)
void std_string_ConstructCopy(X86Context& c) {
    c.eax = 0u;  // 00023550 xor eax, eax
    if (c.ecx != c.eax) {  // 00023554 jz 0x00023570
        Push(c, 0xFFFFFFFFu);  // 00023556 push 0xFFFFFFFF
        W32(c.ecx + 0x14u, c.eax);  // 00023558 mov [ecx+0x14], eax
        W32(c.ecx + 0x18u, 0xFu);  // 0002355B mov dword ptr [ecx+0x18], 0x0F
        Push(c, c.eax);  // 00023562 push eax
        W8(c.ecx + 0x4u, uint8_t((c.eax & 0xFF)));  // 00023563 mov byte ptr [ecx+0x04], al
        c.eax = R32(c.esp + 0xCu);  // 00023566 mov eax, [esp+0x0C]
        Push(c, c.eax);  // 0002356A push eax
        CallAt(c, 0x00014CE0, 0x00023570);  // 0002356B call 0x00014CE0
    }
    return Ret(c, 0x4);  // 00023570 ret 0x04
}

// SlotTable32_Reset (0002BE40): the 32 slots of 0x1C bytes from eax+0x18 marked free (their word cleared) and the count (+0x38C) cleared
void SlotTable32_Reset(X86Context& c) {
    c.ecx = c.eax + 0x18u;  // 0002BE40 lea ecx, [eax+0x18]
    c.edx = 0x20u;  // 0002BE43 mov edx, 0x20
    goto loc_0002BE50;  // 0002BE48 jmp 0x0002BE50
loc_0002BE50:
    W16(c.ecx, uint16_t(0x0u));  // 0002BE50 mov word ptr [ecx], 0x00
    c.ecx = c.ecx + 0x1Cu;  // 0002BE55 add ecx, 0x1C
    c.edx = c.edx - 1u;  // 0002BE58 dec edx
    if (c.edx != 0) goto loc_0002BE50;  // 0002BE59 jnz 0x0002BE50
    W32(c.eax + 0x38Cu, 0x0u);  // 0002BE5B mov dword ptr [eax+0x38C], 0x00
    return Ret(c);  // 0002BE65 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(00013D90) { decomp::std_exception_CtorString(ctx); }
DECOMP_FUNC(000153B0) { decomp::std_string_CtorCStr(ctx); }
DECOMP_FUNC(0001C290) { decomp::StringException_Dtor(ctx); }
DECOMP_FUNC(0001C2D0) { decomp::StringException_DeletingDtor(ctx); }
DECOMP_FUNC(0001EC40) { decomp::ResourceManager_DeletingDtor(ctx); }
DECOMP_FUNC(0001EDD0) { decomp::std_string_AssignCStr(ctx); }
DECOMP_FUNC(0001EDF0) { decomp::std_string_AppendCStr(ctx); }
DECOMP_FUNC(00020120) { decomp::std_string_KeyLess(ctx); }
DECOMP_FUNC(00020470) { decomp::std_vector_string_Ufill(ctx); }
DECOMP_FUNC(00022560) { decomp::std_tree_NodeCtor29(ctx); }
DECOMP_FUNC(000232B0) { decomp::std_vector_string_Ucopy(ctx); }
DECOMP_FUNC(00023550) { decomp::std_string_ConstructCopy(ctx); }
DECOMP_FUNC(0002BE40) { decomp::SlotTable32_Reset(ctx); }

// ---- a3 round 2 ----
// Agent 3, round 2: small functions of 0x1E0000 and above: a list static initializer.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r2.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// StaticInit_List_95fe00 (00373230): static init: the name map list 0x95FE00 (its head node and a 9-entry table built, two 1 words) and its at-exit (0x3798B0) registered
void StaticInit_List_95fe00(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00373230 sub esp, 0x08
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3u)));  // 00373233 mov al, byte ptr [esp+0x03]
    W8(0x95FE00u, uint8_t((c.eax & 0xFF)));  // 00373237 mov byte ptr [0x0095FE00], al
    CallAt(c, 0x00015540, 0x00373241);  // 0037323C call 0x00015540
    c.ecx = c.esp + 0x4u;  // 00373241 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00373245 push ecx
    Push(c, 0x95FE10u);  // 00373246 push 0x95FE10
    c.ecx = 0x9u;  // 0037324B mov ecx, 0x09
    W32(0x95FE08u, c.eax);  // 00373250 mov [0x0095FE08], eax
    W32(0x95FE0Cu, 0x0u);  // 00373255 mov dword ptr [0x0095FE0C], 0x00
    W32(c.esp + 0xCu, c.eax);  // 0037325F mov [esp+0x0C], eax
    CallAt(c, 0x00015650, 0x00373268);  // 00373263 call 0x00015650
    c.eax = 0x1u;  // 00373268 mov eax, 0x01
    Push(c, 0x3798B0u);  // 0037326D push 0x3798B0
    W32(0x95FE20u, c.eax);  // 00373272 mov [0x0095FE20], eax
    W32(0x95FE24u, c.eax);  // 00373277 mov [0x0095FE24], eax
    CallAt(c, 0x001EED36, 0x00373281);  // 0037327C call 0x001EED36
    c.esp = c.esp + 0xCu;  // 00373281 add esp, 0x0C
    return Ret(c);  // 00373284 ret
}
}  // namespace decomp

DECOMP_FUNC(00373230) { decomp::StaticInit_List_95fe00(ctx); }

// ---- a3 round 4 ----
// Agent 3, round 4: game functions of 0x1E0000 and above: a UI colour table static init.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r4.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// StaticInit_UIColors_95fd30 (00372EF0): static init: the UI colour table at 0x95FD30
void StaticInit_UIColors_95fd30(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00372EF0 sub esp, 0x08
    SetLow8(c.eax, 0xFFu);  // 00372EF3 mov al, 0xFF
    SetLow8(c.ecx, 0xB4u);  // 00372EF5 mov cl, 0xB4
    SetLow8(c.edx, 0x8Cu);  // 00372EF7 mov dl, 0x8C
    W8(c.esp, uint8_t((c.ecx & 0xFF)));  // 00372EF9 mov byte ptr [esp], cl
    W8(c.esp + 0x1u, uint8_t((c.ecx & 0xFF)));  // 00372EFC mov byte ptr [esp+0x01], cl
    W8(c.esp + 0x2u, uint8_t((c.ecx & 0xFF)));  // 00372F00 mov byte ptr [esp+0x02], cl
    W8(c.esp + 0x3u, uint8_t((c.eax & 0xFF)));  // 00372F04 mov byte ptr [esp+0x03], al
    Push(c, c.ebx);  // 00372F08 push ebx
    Push(c, c.esi);  // 00372F09 push esi
    c.esi = R32(c.esp + 0x8u);  // 00372F0A mov esi, [esp+0x08]
    W32(0x95FD30u, c.esi);  // 00372F0E mov [0x0095FD30], esi
    SetLow8(c.ebx, 0x32u);  // 00372F14 mov bl, 0x32
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00372F16 mov byte ptr [esp+0x0C], bl
    W8(c.esp + 0xDu, uint8_t((c.ebx & 0xFF)));  // 00372F1A mov byte ptr [esp+0x0D], bl
    W8(c.esp + 0xEu, uint8_t((c.edx & 0xFF)));  // 00372F1E mov byte ptr [esp+0x0E], dl
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 00372F22 mov byte ptr [esp+0x0F], al
    c.esi = R32(c.esp + 0xCu);  // 00372F26 mov esi, [esp+0x0C]
    W32(0x95FD34u, c.esi);  // 00372F2A mov [0x0095FD34], esi
    W32(0x95FD38u, c.esi);  // 00372F30 mov [0x0095FD38], esi
    W8(c.esp + 0xCu, uint8_t((c.edx & 0xFF)));  // 00372F36 mov byte ptr [esp+0x0C], dl
    W8(c.esp + 0xDu, uint8_t((c.edx & 0xFF)));  // 00372F3A mov byte ptr [esp+0x0D], dl
    W8(c.esp + 0xEu, uint8_t((c.edx & 0xFF)));  // 00372F3E mov byte ptr [esp+0x0E], dl
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 00372F42 mov byte ptr [esp+0x0F], dl
    c.esi = R32(c.esp + 0xCu);  // 00372F46 mov esi, [esp+0x0C]
    W32(0x95FD40u, c.esi);  // 00372F4A mov [0x0095FD40], esi
    W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 00372F50 mov byte ptr [esp+0x08], cl
    W8(c.esp + 0x9u, uint8_t((c.ecx & 0xFF)));  // 00372F54 mov byte ptr [esp+0x09], cl
    W8(c.esp + 0xAu, uint8_t((c.ecx & 0xFF)));  // 00372F58 mov byte ptr [esp+0x0A], cl
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 00372F5C mov byte ptr [esp+0x0B], al
    c.esi = R32(c.esp + 0x8u);  // 00372F60 mov esi, [esp+0x08]
    W32(0x95FD44u, c.esi);  // 00372F64 mov [0x0095FD44], esi
    W32(0x95FD48u, c.esi);  // 00372F6A mov [0x0095FD48], esi
    W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 00372F70 mov byte ptr [esp+0x0C], cl
    W8(c.esp + 0xDu, uint8_t((c.ecx & 0xFF)));  // 00372F74 mov byte ptr [esp+0x0D], cl
    W8(c.esp + 0xEu, uint8_t((c.ecx & 0xFF)));  // 00372F78 mov byte ptr [esp+0x0E], cl
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 00372F7C mov byte ptr [esp+0x0F], al
    c.esi = R32(c.esp + 0xCu);  // 00372F80 mov esi, [esp+0x0C]
    W32(0x95FD50u, c.esi);  // 00372F84 mov [0x0095FD50], esi
    W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 00372F8A mov byte ptr [esp+0x08], al
    W8(c.esp + 0x9u, uint8_t((c.eax & 0xFF)));  // 00372F8E mov byte ptr [esp+0x09], al
    W8(c.esp + 0xAu, uint8_t((c.eax & 0xFF)));  // 00372F92 mov byte ptr [esp+0x0A], al
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 00372F96 mov byte ptr [esp+0x0B], al
    c.esi = R32(c.esp + 0x8u);  // 00372F9A mov esi, [esp+0x08]
    W32(0x95FD54u, c.esi);  // 00372F9E mov [0x0095FD54], esi
    W32(0x95FD58u, c.esi);  // 00372FA4 mov [0x0095FD58], esi
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 00372FAA mov byte ptr [esp+0x0C], 0x00
    W8(c.esp + 0xDu, uint8_t(0x0u));  // 00372FAF mov byte ptr [esp+0x0D], 0x00
    W8(c.esp + 0xEu, uint8_t(0x0u));  // 00372FB4 mov byte ptr [esp+0x0E], 0x00
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 00372FB9 mov byte ptr [esp+0x0F], al
    c.esi = R32(c.esp + 0xCu);  // 00372FBD mov esi, [esp+0x0C]
    W8(c.esp + 0x8u, uint8_t((c.ebx & 0xFF)));  // 00372FC1 mov byte ptr [esp+0x08], bl
    W8(c.esp + 0x9u, uint8_t((c.ebx & 0xFF)));  // 00372FC5 mov byte ptr [esp+0x09], bl
    W32(0x95FD60u, c.esi);  // 00372FC9 mov [0x0095FD60], esi
    W8(c.esp + 0xAu, uint8_t((c.edx & 0xFF)));  // 00372FCF mov byte ptr [esp+0x0A], dl
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 00372FD3 mov byte ptr [esp+0x0B], al
    c.esi = R32(c.esp + 0x8u);  // 00372FD7 mov esi, [esp+0x08]
    W32(0x95FD64u, c.esi);  // 00372FDB mov [0x0095FD64], esi
    W32(0x95FD68u, c.esi);  // 00372FE1 mov [0x0095FD68], esi
    W8(c.esp + 0xCu, uint8_t((c.eax & 0xFF)));  // 00372FE7 mov byte ptr [esp+0x0C], al
    W8(c.esp + 0xDu, uint8_t((c.eax & 0xFF)));  // 00372FEB mov byte ptr [esp+0x0D], al
    W8(c.esp + 0xEu, uint8_t((c.eax & 0xFF)));  // 00372FEF mov byte ptr [esp+0x0E], al
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 00372FF3 mov byte ptr [esp+0x0F], al
    c.esi = R32(c.esp + 0xCu);  // 00372FF7 mov esi, [esp+0x0C]
    W8(c.esp + 0x8u, uint8_t((c.ebx & 0xFF)));  // 00372FFB mov byte ptr [esp+0x08], bl
    W8(c.esp + 0x9u, uint8_t((c.ebx & 0xFF)));  // 00372FFF mov byte ptr [esp+0x09], bl
    W8(c.esp + 0xAu, uint8_t((c.edx & 0xFF)));  // 00373003 mov byte ptr [esp+0x0A], dl
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 00373007 mov byte ptr [esp+0x0B], al
    W32(0x95FD70u, c.esi);  // 0037300B mov [0x0095FD70], esi
    c.esi = R32(c.esp + 0x8u);  // 00373011 mov esi, [esp+0x08]
    SetLow8(c.ebx, 0x28u);  // 00373015 mov bl, 0x28
    W32(0x95FD74u, c.esi);  // 00373017 mov [0x0095FD74], esi
    W32(0x95FD78u, c.esi);  // 0037301D mov [0x0095FD78], esi
    W8(c.esp + 0xCu, uint8_t(0x19u));  // 00373023 mov byte ptr [esp+0x0C], 0x19
    W8(c.esp + 0xDu, uint8_t(0x21u));  // 00373028 mov byte ptr [esp+0x0D], 0x21
    W8(c.esp + 0xEu, uint8_t((c.ebx & 0xFF)));  // 0037302D mov byte ptr [esp+0x0E], bl
    W8(c.esp + 0xFu, uint8_t(0xAAu));  // 00373031 mov byte ptr [esp+0x0F], 0xAA
    c.esi = R32(c.esp + 0xCu);  // 00373036 mov esi, [esp+0x0C]
    W8(c.esp + 0x8u, uint8_t(0x19u));  // 0037303A mov byte ptr [esp+0x08], 0x19
    W8(c.esp + 0x9u, uint8_t(0x21u));  // 0037303F mov byte ptr [esp+0x09], 0x21
    W8(c.esp + 0xAu, uint8_t((c.ebx & 0xFF)));  // 00373044 mov byte ptr [esp+0x0A], bl
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 00373048 mov byte ptr [esp+0x0B], al
    SetLow8(c.ebx, 0x2Cu);  // 0037304C mov bl, 0x2C
    W8(c.esp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0037304E mov byte ptr [esp+0x0C], bl
    W8(c.esp + 0xDu, uint8_t((c.ebx & 0xFF)));  // 00373052 mov byte ptr [esp+0x0D], bl
    W32(0x95FD80u, c.esi);  // 00373056 mov [0x0095FD80], esi
    c.esi = R32(c.esp + 0x8u);  // 0037305C mov esi, [esp+0x08]
    W8(c.esp + 0x8u, uint8_t((c.ebx & 0xFF)));  // 00373060 mov byte ptr [esp+0x08], bl
    W8(c.esp + 0x9u, uint8_t((c.ebx & 0xFF)));  // 00373064 mov byte ptr [esp+0x09], bl
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 00373068 mov byte ptr [esp+0x0F], dl
    W8(c.esp + 0xEu, uint8_t(0x1Fu));  // 0037306C mov byte ptr [esp+0x0E], 0x1F
    W32(0x95FD84u, c.esi);  // 00373071 mov [0x0095FD84], esi
    W32(0x95FD88u, c.esi);  // 00373077 mov [0x0095FD88], esi
    c.esi = R32(c.esp + 0xCu);  // 0037307D mov esi, [esp+0x0C]
    SetLow8(c.ebx, 0x49u);  // 00373081 mov bl, 0x49
    W8(c.esp + 0xEu, uint8_t((c.ebx & 0xFF)));  // 00373083 mov byte ptr [esp+0x0E], bl
    W8(c.esp + 0xFu, uint8_t((c.edx & 0xFF)));  // 00373087 mov byte ptr [esp+0x0F], dl
    W8(c.esp + 0xAu, uint8_t(0x1Fu));  // 0037308B mov byte ptr [esp+0x0A], 0x1F
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 00373090 mov byte ptr [esp+0x0B], al
    W8(c.esp + 0xCu, uint8_t(0x1Bu));  // 00373094 mov byte ptr [esp+0x0C], 0x1B
    W8(c.esp + 0xDu, uint8_t(0x1Cu));  // 00373099 mov byte ptr [esp+0x0D], 0x1C
    c.edx = R32(c.esp + 0xCu);  // 0037309E mov edx, [esp+0x0C]
    W32(0x95FD90u, c.esi);  // 003730A2 mov [0x0095FD90], esi
    c.esi = R32(c.esp + 0x8u);  // 003730A8 mov esi, [esp+0x08]
    W8(c.esp + 0xAu, uint8_t((c.ebx & 0xFF)));  // 003730AC mov byte ptr [esp+0x0A], bl
    W8(c.esp + 0x8u, uint8_t(0x1Bu));  // 003730B0 mov byte ptr [esp+0x08], 0x1B
    W8(c.esp + 0x9u, uint8_t(0x1Cu));  // 003730B5 mov byte ptr [esp+0x09], 0x1C
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 003730BA mov byte ptr [esp+0x0B], al
    W32(0x95FDA0u, c.edx);  // 003730BE mov [0x0095FDA0], edx
    c.edx = R32(c.esp + 0x8u);  // 003730C4 mov edx, [esp+0x08]
    W8(c.esp + 0x8u, uint8_t((c.ecx & 0xFF)));  // 003730C8 mov byte ptr [esp+0x08], cl
    W8(c.esp + 0x9u, uint8_t((c.ecx & 0xFF)));  // 003730CC mov byte ptr [esp+0x09], cl
    W8(c.esp + 0xAu, uint8_t((c.ecx & 0xFF)));  // 003730D0 mov byte ptr [esp+0x0A], cl
    W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 003730D4 mov byte ptr [esp+0x0C], cl
    W8(c.esp + 0xDu, uint8_t((c.ecx & 0xFF)));  // 003730D8 mov byte ptr [esp+0x0D], cl
    W8(c.esp + 0xEu, uint8_t((c.ecx & 0xFF)));  // 003730DC mov byte ptr [esp+0x0E], cl
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 003730E0 mov byte ptr [esp+0x0F], al
    c.ecx = R32(c.esp + 0xCu);  // 003730E4 mov ecx, [esp+0x0C]
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 003730E8 mov byte ptr [esp+0x0B], al
    W32(0x95FDB0u, c.ecx);  // 003730EC mov [0x0095FDB0], ecx
    c.ecx = R32(c.esp + 0x8u);  // 003730F2 mov ecx, [esp+0x08]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 003730F6 mov byte ptr [esp+0x0F], al
    W32(0x95FD94u, c.esi);  // 003730FA mov [0x0095FD94], esi
    W32(0x95FD98u, c.esi);  // 00373100 mov [0x0095FD98], esi
    W32(0x95FDA4u, c.edx);  // 00373106 mov [0x0095FDA4], edx
    W32(0x95FDA8u, c.edx);  // 0037310C mov [0x0095FDA8], edx
    W8(c.esp + 0x8u, uint8_t(0x50u));  // 00373112 mov byte ptr [esp+0x08], 0x50
    W8(c.esp + 0x9u, uint8_t(0xBAu));  // 00373117 mov byte ptr [esp+0x09], 0xBA
    W8(c.esp + 0xAu, uint8_t(0xEBu));  // 0037311C mov byte ptr [esp+0x0A], 0xEB
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 00373121 mov byte ptr [esp+0x0B], al
    c.eax = R32(c.esp + 0x8u);  // 00373125 mov eax, [esp+0x08]
    W8(c.esp + 0xCu, uint8_t(0x8Du));  // 00373129 mov byte ptr [esp+0x0C], 0x8D
    W8(c.esp + 0xDu, uint8_t(0x9Cu));  // 0037312E mov byte ptr [esp+0x0D], 0x9C
    W8(c.esp + 0xEu, uint8_t(0xA8u));  // 00373133 mov byte ptr [esp+0x0E], 0xA8
    c.edx = R32(c.esp + 0xCu);  // 00373138 mov edx, [esp+0x0C]
    c.esi = Pop(c);  // 0037313C pop esi
    W32(0x95FDB4u, c.ecx);  // 0037313D mov [0x0095FDB4], ecx
    W32(0x95FDB8u, c.ecx);  // 00373143 mov [0x0095FDB8], ecx
    W32(0x95FDC0u, c.edx);  // 00373149 mov [0x0095FDC0], edx
    W32(0x95FDC4u, c.eax);  // 0037314F mov [0x0095FDC4], eax
    W32(0x95FDC8u, c.eax);  // 00373154 mov [0x0095FDC8], eax
    c.ebx = Pop(c);  // 00373159 pop ebx
    c.esp = c.esp + 0x8u;  // 0037315A add esp, 0x08
    return Ret(c);  // 0037315D ret
}
}  // namespace decomp

DECOMP_FUNC(00372EF0) { decomp::StaticInit_UIColors_95fd30(ctx); }

// ---- a1 round 5 ----
// Agent 1, round 5: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// ScrRecordA0_Clear (0001D9D0): a record's contents released (ret 4): 0x2C5AC0, its two trees (0x20FD0, 0x20B80) emptied and their heads freed (Z_Free), its string vector destroyed (std_string_DestroyRange) and freed, and its four strings (+0x08, +0x24, +0x40, +0x5C) reset to empty
void ScrRecordA0_Clear(X86Context& c) {
    Push(c, c.ebx);  // 0001D9D0 push ebx
    Push(c, c.ebp);  // 0001D9D1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0001D9D2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0001D9D6 push esi
    Push(c, c.edi);  // 0001D9D7 push edi
    Push(c, 0x0u);  // 0001D9D8 push 0x00
    c.ebx = c.ebp;  // 0001D9DA mov ebx, ebp
    CallAt(c, 0x002C5AC0, 0x0001D9E1);  // 0001D9DC call 0x002C5AC0
    c.eax = R32(c.ebp + 0x9Cu);  // 0001D9E1 mov eax, [ebp+0x9C]
    c.ecx = R32(c.eax);  // 0001D9E7 mov ecx, [eax]
    c.esi = c.ebp + 0x98u;  // 0001D9E9 lea esi, [ebp+0x98]
    Push(c, c.eax);  // 0001D9EF push eax
    Push(c, c.ecx);  // 0001D9F0 push ecx
    c.eax = c.esp + 0x1Cu;  // 0001D9F1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0001D9F5 push eax
    CallAt(c, 0x00020FD0, 0x0001D9FB);  // 0001D9F6 call 0x00020FD0
    c.ecx = R32(c.esi + 0x4u);  // 0001D9FB mov ecx, [esi+0x04]
    Push(c, c.ecx);  // 0001D9FE push ecx
    CallAt(c, 0x000428D0, 0x0001DA04);  // 0001D9FF call 0x000428D0
    c.ebx = 0u;  // 0001DA04 xor ebx, ebx
    W32(c.esi + 0x4u, c.ebx);  // 0001DA06 mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 0001DA09 mov [esi+0x08], ebx
    c.eax = R32(c.ebp + 0x8Cu);  // 0001DA0C mov eax, [ebp+0x8C]
    c.esp = c.esp + 0x4u;  // 0001DA12 add esp, 0x04
    if (c.eax != c.ebx) {  // 0001DA17 jz 0x0001DA38
        c.edx = R32(c.esp + 0x14u);  // 0001DA19 mov edx, [esp+0x14]
        c.edi = R32(c.ebp + 0x90u);  // 0001DA1D mov edi, [ebp+0x90]
        Push(c, c.edx);  // 0001DA23 push edx
        CallAt(c, 0x00023510, 0x0001DA29);  // 0001DA24 call 0x00023510
        c.eax = R32(c.ebp + 0x8Cu);  // 0001DA29 mov eax, [ebp+0x8C]
        Push(c, c.eax);  // 0001DA2F push eax
        CallAt(c, 0x000428D0, 0x0001DA35);  // 0001DA30 call 0x000428D0
        c.esp = c.esp + 0x8u;  // 0001DA35 add esp, 0x08
    }
    W32(c.ebp + 0x8Cu, c.ebx);  // 0001DA38 mov [ebp+0x8C], ebx
    W32(c.ebp + 0x90u, c.ebx);  // 0001DA3E mov [ebp+0x90], ebx
    W32(c.ebp + 0x94u, c.ebx);  // 0001DA44 mov [ebp+0x94], ebx
    c.eax = R32(c.ebp + 0x7Cu);  // 0001DA4A mov eax, [ebp+0x7C]
    c.ecx = R32(c.eax);  // 0001DA4D mov ecx, [eax]
    c.esi = c.ebp + 0x78u;  // 0001DA4F lea esi, [ebp+0x78]
    Push(c, c.eax);  // 0001DA52 push eax
    Push(c, c.ecx);  // 0001DA53 push ecx
    c.ecx = c.esp + 0x1Cu;  // 0001DA54 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0001DA58 push ecx
    CallAt(c, 0x00020B80, 0x0001DA5E);  // 0001DA59 call 0x00020B80
    c.edx = R32(c.esi + 0x4u);  // 0001DA5E mov edx, [esi+0x04]
    Push(c, c.edx);  // 0001DA61 push edx
    CallAt(c, 0x000428D0, 0x0001DA67);  // 0001DA62 call 0x000428D0
    W32(c.esi + 0x4u, c.ebx);  // 0001DA67 mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 0001DA6A mov [esi+0x08], ebx
    c.eax = R32(c.ebp + 0x70u);  // 0001DA6D mov eax, [ebp+0x70]
    c.esi = 0x10u;  // 0001DA70 mov esi, 0x10
    c.esp = c.esp + 0x4u;  // 0001DA75 add esp, 0x04
    if (c.eax >= c.esi) {  // 0001DA7A jb 0x0001DA88
        c.eax = R32(c.ebp + 0x5Cu);  // 0001DA7C mov eax, [ebp+0x5C]
        Push(c, c.eax);  // 0001DA7F push eax
        CallAt(c, 0x000428D0, 0x0001DA85);  // 0001DA80 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001DA85 add esp, 0x04
    }
    c.edi = 0xFu;  // 0001DA88 mov edi, 0x0F
    W32(c.ebp + 0x70u, c.edi);  // 0001DA8D mov [ebp+0x70], edi
    W32(c.ebp + 0x6Cu, c.ebx);  // 0001DA90 mov [ebp+0x6C], ebx
    W8(c.ebp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0001DA93 mov byte ptr [ebp+0x5C], bl
    if (R32(c.ebp + 0x54u) >= c.esi) {  // 0001DA99 jb 0x0001DAA7
        c.ecx = R32(c.ebp + 0x40u);  // 0001DA9B mov ecx, [ebp+0x40]
        Push(c, c.ecx);  // 0001DA9E push ecx
        CallAt(c, 0x000428D0, 0x0001DAA4);  // 0001DA9F call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001DAA4 add esp, 0x04
    }
    W32(c.ebp + 0x54u, c.edi);  // 0001DAA7 mov [ebp+0x54], edi
    W32(c.ebp + 0x50u, c.ebx);  // 0001DAAA mov [ebp+0x50], ebx
    W8(c.ebp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0001DAAD mov byte ptr [ebp+0x40], bl
    if (R32(c.ebp + 0x38u) >= c.esi) {  // 0001DAB3 jb 0x0001DAC1
        c.edx = R32(c.ebp + 0x24u);  // 0001DAB5 mov edx, [ebp+0x24]
        Push(c, c.edx);  // 0001DAB8 push edx
        CallAt(c, 0x000428D0, 0x0001DABE);  // 0001DAB9 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001DABE add esp, 0x04
    }
    W32(c.ebp + 0x38u, c.edi);  // 0001DAC1 mov [ebp+0x38], edi
    W32(c.ebp + 0x34u, c.ebx);  // 0001DAC4 mov [ebp+0x34], ebx
    W8(c.ebp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0001DAC7 mov byte ptr [ebp+0x24], bl
    if (R32(c.ebp + 0x1Cu) >= c.esi) {  // 0001DACD jb 0x0001DADB
        c.eax = R32(c.ebp + 0x8u);  // 0001DACF mov eax, [ebp+0x08]
        Push(c, c.eax);  // 0001DAD2 push eax
        CallAt(c, 0x000428D0, 0x0001DAD8);  // 0001DAD3 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001DAD8 add esp, 0x04
    }
    W32(c.ebp + 0x1Cu, c.edi);  // 0001DADB mov [ebp+0x1C], edi
    c.edi = Pop(c);  // 0001DADE pop edi
    W32(c.ebp + 0x18u, c.ebx);  // 0001DADF mov [ebp+0x18], ebx
    c.esi = Pop(c);  // 0001DAE2 pop esi
    W8(c.ebp + 0x8u, uint8_t((c.ebx & 0xFF)));  // 0001DAE3 mov byte ptr [ebp+0x08], bl
    c.ebp = Pop(c);  // 0001DAE6 pop ebp
    c.ebx = Pop(c);  // 0001DAE7 pop ebx
    return Ret(c, 0x4);  // 0001DAE8 ret 0x04
}

// StdTree_BuyHeadNode2C (00022460): a 0x2C-byte tree head node from Z_Malloc with its three links cleared, its colour byte (+0x28) 1 and its nil byte (+0x29) 0, under its SEH frame
void StdTree_BuyHeadNode2C(X86Context& c) {
    Push(c, c.ebp);  // 00022460 push ebp
    c.ebp = c.esp;  // 00022461 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00022463 push 0xFFFFFFFF
    Push(c, 0x372520u);  // 00022465 push 0x372520
    c.eax = R32(c.fs_base);  // 0002246A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00022470 push eax
    W32(c.fs_base, c.esp);  // 00022471 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00022478 sub esp, 0x24
    Push(c, c.ebx);  // 0002247B push ebx
    Push(c, c.esi);  // 0002247C push esi
    Push(c, c.edi);  // 0002247D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0002247E mov [ebp-0x10], esp
    Push(c, 0x2Cu);  // 00022481 push 0x2C
    CallAt(c, 0x00042C10, 0x00022488);  // 00022483 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00022488 add esp, 0x04
    W32(c.ebp - 0x18u, c.eax);  // 0002248B mov [ebp-0x18], eax
    c.edx = 0u;  // 0002248E xor edx, edx
    W32(c.ebp - 0x4u, c.edx);  // 00022490 mov [ebp-0x04], edx
    W32(c.ebp - 0x1Cu, c.edx);  // 00022493 mov [ebp-0x1C], edx
    W32(c.ebp - 0x20u, c.eax);  // 00022496 mov [ebp-0x20], eax
    if (c.eax != c.edx) {  // 0002249B jz 0x0002249F
        W32(c.eax, c.edx);  // 0002249D mov [eax], edx
    }
    c.ebx = 0x1u;  // 0002249F mov ebx, 0x01
    W32(c.ebp - 0x14u, c.ebx);  // 000224A4 mov [ebp-0x14], ebx
    W32(c.ebp - 0x24u, c.edx);  // 000224A7 mov [ebp-0x24], edx
    c.ecx = c.eax + 0x4u;  // 000224AA lea ecx, [eax+0x04]
    W32(c.ebp - 0x28u, c.ecx);  // 000224AD mov [ebp-0x28], ecx
    if (c.ecx != c.edx) {  // 000224B2 jz 0x000224B6
        W32(c.ecx, c.edx);  // 000224B4 mov [ecx], edx
    }
    W32(c.ebp - 0x14u, 0x2u);  // 000224B6 mov dword ptr [ebp-0x14], 0x02
    W32(c.ebp - 0x2Cu, c.edx);  // 000224BD mov [ebp-0x2C], edx
    c.ecx = c.eax + 0x8u;  // 000224C0 lea ecx, [eax+0x08]
    W32(c.ebp - 0x30u, c.ecx);  // 000224C3 mov [ebp-0x30], ecx
    if (c.ecx != c.edx) {  // 000224C8 jz 0x000224CC
        W32(c.ecx, c.edx);  // 000224CA mov [ecx], edx
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 000224CC mov dword ptr [ebp-0x04], 0xFFFFFFFF
    W8(c.eax + 0x28u, uint8_t((c.ebx & 0xFF)));  // 000224D3 mov byte ptr [eax+0x28], bl
    W8(c.eax + 0x29u, uint8_t((c.edx & 0xFF)));  // 000224D6 mov byte ptr [eax+0x29], dl
    c.ecx = R32(c.ebp - 0xCu);  // 000224D9 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 000224DC mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 000224E3 pop edi
    c.esi = Pop(c);  // 000224E4 pop esi
    c.ebx = Pop(c);  // 000224E5 pop ebx
    c.esp = c.ebp;  // 000224E6 mov esp, ebp
    c.ebp = Pop(c);  // 000224E8 pop ebp
    return Ret(c);  // 000224E9 ret
}

// Quat_RotationBetween (00029FF0): the quaternion turning one direction into another (both normalized with Vec3A_Normalize)
void Quat_RotationBetween(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00029FF0 push ebp
    c.ebp = c.esp;  // 00029FF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00029FF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x84u;  // 00029FF6 sub esp, 0x84
    Push(c, c.ebx);  // 00029FFC push ebx
    Push(c, c.esi);  // 00029FFD push esi
    Push(c, c.edi);  // 00029FFE push edi
    c.ebx = R32(c.ebp + 0x8u);  // 00029FFF mov ebx, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0002A002 movaps xmm1, [eax]
    { uint32_t ea = (uint32_t)(c.ecx); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0002A005 movaps xmm2, [ecx]
    c.xmm[0] = c.xmm[1];  // 0002A008 movaps xmm0, xmm1
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 0002A00B shufps xmm0, xmm1, 0xC9
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0002A00F mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 0002A012 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[1];  // 0002A015 movaps xmm4, xmm1
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0002A018 mulps xmm1, xmm2
    c.xmm[0] = c.xmm[2];  // 0002A01B movaps xmm0, xmm2
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 0002A01E shufps xmm0, xmm2, 0xC9
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[4].f[i], b = v.f[i]; (void)a; c.xmm[4].f[i] = a * b; } }  // 0002A022 mulps xmm4, xmm0
    c.xmm[2] = c.xmm[1];  // 0002A025 movaps xmm2, xmm1
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 0002A028 shufps xmm2, xmm1, 0xAA
    c.xmm[0] = c.xmm[4];  // 0002A02C movaps xmm0, xmm4
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a - b; } }  // 0002A02F subps xmm0, xmm3
    c.xmm[3] = c.xmm[1];  // 0002A032 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[1]; c.xmm[3].u[1] = a.u[1]; c.xmm[3].u[2] = b.u[1]; c.xmm[3].u[3] = b.u[1]; }  // 0002A035 shufps xmm3, xmm1, 0x55
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[1]; c.xmm[0].u[1] = a.u[2]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[3]; }  // 0002A039 shufps xmm0, xmm0, 0xC9
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[3].f[0];  // 0002A03D addss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 0002A041 addss xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0002A045 movaps [esp+0x40], xmm0
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 0002A04A mulps xmm0, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0002A04D movaps [esp+0x50], xmm1
    c.xmm[1] = c.xmm[0];  // 0002A052 movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 0002A055 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 0002A058 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0002A05C shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[2].f[0];  // 0002A060 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] + c.xmm[1].f[0];  // 0002A064 addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0002A068 movaps xmm1, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0002A072 movaps [esp+0x20], xmm0
    if (!((fa < fb || fa > fb))) {  // 0002A077 jnz 0x0002A09B
        c.edx = R32(c.esp + 0x20u);  // 0002A079 mov edx, [esp+0x20]
        c.eax = R32(c.esp + 0x24u);  // 0002A07D mov eax, [esp+0x24]
        c.ecx = R32(c.esp + 0x28u);  // 0002A081 mov ecx, [esp+0x28]
        W32(c.esp + 0x10u, c.edx);  // 0002A085 mov [esp+0x10], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0002A089 mov edx, [esp+0x2C]
        W32(c.esp + 0x14u, c.eax);  // 0002A08D mov [esp+0x14], eax
        W32(c.esp + 0x18u, c.ecx);  // 0002A091 mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 0002A095 mov [esp+0x1C], edx
        goto loc_0002A0DC;  // 0002A099 jmp 0x0002A0DC
    }
    { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0002A09B movaps xmm2, [0x0082E670]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0002A0A2 movaps [esp+0x30], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 0002A0A7 rsqrtss xmm1, xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0002A0AB movss [esp+0x30], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0002A0B1 movaps xmm1, [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 0002A0B6 mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 0002A0BA movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[1].f[0];  // 0002A0BD mulss xmm3, xmm1
    { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0002A0C1 movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0002A0C8 subss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 0002A0CC mulss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0002A0D0 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[2].f[0];  // 0002A0D3 mulss xmm0, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0002A0D7 movaps [esp+0x10], xmm0
loc_0002A0DC:
    c.eax = c.esp + 0x40u;  // 0002A0DC lea eax, [esp+0x40]
    Push(c, c.eax);  // 0002A0E0 push eax
    c.ecx = c.esp + 0x34u;  // 0002A0E1 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0002A0E5 push ecx
    CallAt(c, 0x00029AA0, 0x0002A0EB);  // 0002A0E6 call 0x00029AA0
    { uint32_t ea = (uint32_t)(c.eax); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0002A0EB movaps xmm0, [eax]
    { uint32_t ea = (uint32_t)(c.esp + 0x58u); c.xmm[4] = kernel::G<X86Xmm>(ea); }  // 0002A0EE movaps xmm4, [esp+0x58]
    c.xmm[1] = c.xmm[4];  // 0002A0F3 movaps xmm1, xmm4
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0002A0F6 shufps xmm1, xmm4, 0x00
    c.xmm[2] = c.xmm[0];  // 0002A0FA movaps xmm2, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0002A0FD mulps xmm2, xmm1
    c.xmm[1] = c.xmm[2];  // 0002A100 movaps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0002A103 movaps xmm2, xmm0
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a - b; } }  // 0002A106 subps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0002A109 movaps xmm1, [esp+0x18]
    c.xmm[3] = c.xmm[1];  // 0002A10E movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[1]; c.xmm[3].u[0] = a.u[0]; c.xmm[3].u[1] = a.u[0]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 0002A111 shufps xmm3, xmm1, 0x00
    c.xmm[5] = c.xmm[0];  // 0002A115 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0002A118 shufps xmm5, xmm0, 0x00
    c.xmm[6] = c.xmm[2];  // 0002A11C movaps xmm6, xmm2
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0002A11F mulps xmm6, xmm5
    c.xmm[1] = c.xmm[0];  // 0002A122 movaps xmm1, xmm0
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0002A125 mulps xmm1, xmm3
    { uint32_t ea = (uint32_t)(0x82E0B0u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0002A128 movaps xmm3, [0x0082E0B0]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 0002A12F xorps xmm3, xmm1
    c.xmm[5] = c.xmm[4];  // 0002A132 movaps xmm5, xmm4
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[0]; }  // 0002A135 shufps xmm5, xmm1, 0x20
    { X86Xmm a = c.xmm[5], b = c.xmm[3]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 0002A139 shufps xmm5, xmm3, 0x58
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a + b; } }  // 0002A13D addps xmm5, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 0002A140 movaps [esp+0x28], xmm5
    c.ecx = R32(c.esp + 0x30u);  // 0002A145 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 0002A149 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0002A14D mov eax, [esp+0x2C]
    c.xmm[5] = c.xmm[0];  // 0002A151 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[1]; c.xmm[5].u[1] = a.u[1]; c.xmm[5].u[2] = b.u[1]; c.xmm[5].u[3] = b.u[1]; }  // 0002A154 shufps xmm5, xmm0, 0x55
    c.xmm[6] = c.xmm[2];  // 0002A158 movaps xmm6, xmm2
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[6].f[i], b = v.f[i]; (void)a; c.xmm[6].f[i] = a * b; } }  // 0002A15B mulps xmm6, xmm5
    c.xmm[5] = c.xmm[3];  // 0002A15E movaps xmm5, xmm3
    { X86Xmm a = c.xmm[5], b = c.xmm[4]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[0]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0002A161 shufps xmm5, xmm4, 0x02
    { X86Xmm a = c.xmm[5], b = c.xmm[1]; c.xmm[5].u[0] = a.u[0]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[0]; c.xmm[5].u[3] = b.u[0]; }  // 0002A165 shufps xmm5, xmm1, 0x08
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[5].f[i], b = v.f[i]; (void)a; c.xmm[5].f[i] = a + b; } }  // 0002A169 addps xmm5, xmm6
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<X86Xmm>(ea) = c.xmm[5]; }  // 0002A16C movaps [esp+0x18], xmm5
    W32(c.esp + 0x70u, c.ecx);  // 0002A171 mov [esp+0x70], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0002A175 mov ecx, [esp+0x1C]
    W32(c.esp + 0x68u, c.edx);  // 0002A179 mov [esp+0x68], edx
    c.edx = R32(c.esp + 0x34u);  // 0002A17D mov edx, [esp+0x34]
    W32(c.esp + 0x6Cu, c.eax);  // 0002A181 mov [esp+0x6C], eax
    c.eax = R32(c.esp + 0x18u);  // 0002A185 mov eax, [esp+0x18]
    c.xmm[5] = c.xmm[0];  // 0002A189 movaps xmm5, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[3]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0002A18C shufps xmm1, xmm3, 0x01
    W32(c.esp + 0x7Cu, c.ecx);  // 0002A190 mov [esp+0x7C], ecx
    { X86Xmm a = c.xmm[5], b = c.xmm[0]; c.xmm[5].u[0] = a.u[2]; c.xmm[5].u[1] = a.u[2]; c.xmm[5].u[2] = b.u[2]; c.xmm[5].u[3] = b.u[2]; }  // 0002A194 shufps xmm5, xmm0, 0xAA
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 0002A198 mulps xmm2, xmm5
    { X86Xmm a = c.xmm[1], b = c.xmm[4]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 0002A19B shufps xmm1, xmm4, 0x08
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0002A19F addps xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0002A1A2 movaps [esp+0x38], xmm1
    c.ecx = R32(c.esp + 0x38u);  // 0002A1A7 mov ecx, [esp+0x38]
    W32(c.esp + 0x74u, c.edx);  // 0002A1AB mov [esp+0x74], edx
    c.edx = R32(c.esp + 0x20u);  // 0002A1AF mov edx, [esp+0x20]
    W32(c.esp + 0x78u, c.eax);  // 0002A1B3 mov [esp+0x78], eax
    c.eax = R32(c.esp + 0x24u);  // 0002A1B7 mov eax, [esp+0x24]
    W32(c.esp + 0x88u, c.ecx);  // 0002A1BB mov [esp+0x88], ecx
    c.ecx = R32(c.esp + 0x44u);  // 0002A1C2 mov ecx, [esp+0x44]
    W32(c.esp + 0x80u, c.edx);  // 0002A1C6 mov [esp+0x80], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0002A1CD mov edx, [esp+0x3C]
    W32(c.esp + 0x84u, c.eax);  // 0002A1D1 mov [esp+0x84], eax
    c.eax = R32(c.esp + 0x40u);  // 0002A1D8 mov eax, [esp+0x40]
    W32(c.esp + 0x94u, c.ecx);  // 0002A1DC mov [esp+0x94], ecx
    c.edi = c.ebx;  // 0002A1E3 mov edi, ebx
    W32(c.esp + 0x8Cu, c.edx);  // 0002A1E5 mov [esp+0x8C], edx
    W32(c.esp + 0x90u, c.eax);  // 0002A1EC mov [esp+0x90], eax
    c.ecx = 0xCu;  // 0002A1F3 mov ecx, 0x0C
    c.esi = c.esp + 0x68u;  // 0002A1F8 lea esi, [esp+0x68]
    x86_rep_movs(c, kernel::g_base, 4);  // 0002A1FC rep movsd
    c.edx = R32(0x82E290u);  // 0002A1FE mov edx, [0x0082E290]
    c.esp = c.esp + 0x8u;  // 0002A204 add esp, 0x08
    c.ebx = c.ebx + 0x30u;  // 0002A207 add ebx, 0x30
    W32(c.ebx, c.edx);  // 0002A20A mov [ebx], edx
    c.eax = R32(0x82E294u);  // 0002A20C mov eax, [0x0082E294]
    W32(c.ebx + 0x4u, c.eax);  // 0002A211 mov [ebx+0x04], eax
    c.ecx = R32(0x82E298u);  // 0002A214 mov ecx, [0x0082E298]
    W32(c.ebx + 0x8u, c.ecx);  // 0002A21A mov [ebx+0x08], ecx
    c.edx = R32(0x82E29Cu);  // 0002A21D mov edx, [0x0082E29C]
    c.edi = Pop(c);  // 0002A223 pop edi
    c.esi = Pop(c);  // 0002A224 pop esi
    W32(c.ebx + 0xCu, c.edx);  // 0002A225 mov [ebx+0x0C], edx
    c.ebx = Pop(c);  // 0002A228 pop ebx
    c.esp = c.ebp;  // 0002A229 mov esp, ebp
    c.ebp = Pop(c);  // 0002A22B pop ebp
    return Ret(c);  // 0002A22C ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0001D9D0) { decomp::ScrRecordA0_Clear(ctx); }
DECOMP_FUNC(00022460) { decomp::StdTree_BuyHeadNode2C(ctx); }
DECOMP_FUNC(00029FF0) { decomp::Quat_RotationBetween(ctx); }

// ---- a1 round 7 ----
// Agent 1, round 7: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// PakRender_Shutdown (00023E00): the pak renderer's console command removed (Cmd_RemoveCommand) and its two buffers freed (Z_Free)
void PakRender_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F638u);  // 00023E00 mov eax, [0x0095F638]
    Push(c, c.esi);  // 00023E05 push esi
    Push(c, c.edi);  // 00023E06 push edi
    c.edi = 0u;  // 00023E07 xor edi, edi
    ua = c.eax; ub = c.edi;
    c.esi = c.eax;  // 00023E0B mov esi, eax
    if (ua != ub) {  // 00023E0D jz 0x00023E43
        Push(c, 0x8383A0u);  // 00023E0F push 0x8383A0
        CallAt(c, 0x002B1DC0, 0x00023E19);  // 00023E14 call 0x002B1DC0
        c.eax = R32(0x95F608u);  // 00023E19 mov eax, [0x0095F608]
        c.esp = c.esp + 0x4u;  // 00023E1E add esp, 0x04
        ua = c.eax; ub = c.edi;
        W32(0x95F60Cu, c.edi);  // 00023E23 mov [0x0095F60C], edi
        W32(0x95F608u, c.edi);  // 00023E29 mov [0x0095F608], edi
        if (ua != ub) {  // 00023E2F jz 0x00023E3A
            Push(c, c.eax);  // 00023E31 push eax
            CallAt(c, 0x000428D0, 0x00023E37);  // 00023E32 call 0x000428D0
            c.esp = c.esp + 0x4u;  // 00023E37 add esp, 0x04
        }
        Push(c, c.esi);  // 00023E3A push esi
        CallAt(c, 0x000428D0, 0x00023E40);  // 00023E3B call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00023E40 add esp, 0x04
    }
    W32(0x95F638u, c.edi);  // 00023E43 mov [0x0095F638], edi
    c.edi = Pop(c);  // 00023E49 pop edi
    c.esi = Pop(c);  // 00023E4A pop esi
    return Ret(c);  // 00023E4B ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(00023E00) { decomp::PakRender_Shutdown(ctx); }

// ---- a1 round 8 ----
// Agent 1, round 8: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// DynArray_PushBack12 (0001EF30): a 12-byte element appended to a dynamic array, the array grown into a new block (DynArray_Alloc12, Mem_AlignedFree) when full
void DynArray_PushBack12(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0001EF30 push ecx
    c.eax = R32(c.edi + 0x8u);  // 0001EF31 mov eax, [edi+0x08]
    ua = c.eax; ub = R32(c.edi + 0x4u);
    Push(c, c.ebp);  // 0001EF37 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0001EF38 mov ebp, [esp+0x0C]
    if (int32_t(ua) < int32_t(ub)) goto loc_0001EFAC;  // 0001EF3C jl 0x0001EFAC
    ua = c.eax; ub = 0x3u;
    Push(c, c.ebx);  // 0001EF41 push ebx
    Push(c, c.esi);  // 0001EF42 push esi
    c.ebx = c.eax + 0x4u;  // 0001EF43 lea ebx, [eax+0x04]
    if (int32_t(ua) <= int32_t(ub)) {  // 0001EF46 jnle 0x0001EF4B
        c.ebx = c.eax + 0x1u;  // 0001EF48 lea ebx, [eax+0x01]
    }
    c.esi = c.eax + 0x1u;  // 0001EF4B lea esi, [eax+0x01]
    c.eax = c.ebx;  // 0001EF4E mov eax, ebx
    W32(c.esp + 0xCu, c.ebx);  // 0001EF50 mov [esp+0x0C], ebx
    CallAt(c, 0x0001FF10, 0x0001EF59);  // 0001EF54 call 0x0001FF10
    c.esi = c.eax;  // 0001EF59 mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 0001EF5B mov eax, [edi+0x08]
    c.ecx = 0u;  // 0001EF5E xor ecx, ecx
    if (int32_t(c.eax) <= 0) goto loc_0001EF90;  // 0001EF62 jle 0x0001EF90
    c.eax = 0u;  // 0001EF64 xor eax, eax
loc_0001EF66:
    c.edx = R32(c.edi);  // 0001EF66 mov edx, [edi]
    c.edx = c.edx + c.eax;  // 0001EF68 add edx, eax
    c.ebp = R32(c.edx);  // 0001EF6A mov ebp, [edx]
    c.ebx = c.eax + c.esi * 1;  // 0001EF6C lea ebx, [eax+esi*1]
    W32(c.ebx, c.ebp);  // 0001EF6F mov [ebx], ebp
    c.ebp = R32(c.edx + 0x4u);  // 0001EF71 mov ebp, [edx+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 0001EF74 mov [ebx+0x04], ebp
    c.edx = R32(c.edx + 0x8u);  // 0001EF77 mov edx, [edx+0x08]
    W32(c.ebx + 0x8u, c.edx);  // 0001EF7A mov [ebx+0x08], edx
    c.edx = R32(c.edi + 0x8u);  // 0001EF7D mov edx, [edi+0x08]
    c.ecx = c.ecx + 1u;  // 0001EF80 inc ecx
    c.eax = c.eax + 0xCu;  // 0001EF81 add eax, 0x0C
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0001EF66;  // 0001EF86 jl 0x0001EF66
    c.ebx = R32(c.esp + 0xCu);  // 0001EF88 mov ebx, [esp+0x0C]
    c.ebp = R32(c.esp + 0x14u);  // 0001EF8C mov ebp, [esp+0x14]
loc_0001EF90:
    c.eax = R32(c.edi);  // 0001EF90 mov eax, [edi]
    if (c.eax != 0) {  // 0001EF94 jz 0x0001EFA5
        Push(c, c.eax);  // 0001EF96 push eax
        CallAt(c, 0x000939B0, 0x0001EF9C);  // 0001EF97 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0001EF9C add esp, 0x04
        W32(c.edi, 0x0u);  // 0001EF9F mov dword ptr [edi], 0x00
    }
    W32(c.edi, c.esi);  // 0001EFA5 mov [edi], esi
    c.esi = Pop(c);  // 0001EFA7 pop esi
    W32(c.edi + 0x4u, c.ebx);  // 0001EFA8 mov [edi+0x04], ebx
    c.ebx = Pop(c);  // 0001EFAB pop ebx
loc_0001EFAC:
    c.eax = R32(c.edi + 0x8u);  // 0001EFAC mov eax, [edi+0x08]
    c.ecx = R32(c.edi);  // 0001EFAF mov ecx, [edi]
    c.eax = c.eax + c.eax * 2;  // 0001EFB1 lea eax, [eax+eax*2]
    c.edx = c.ecx + c.eax * 4;  // 0001EFB4 lea edx, [ecx+eax*4]
    c.eax = R32(c.ebp);  // 0001EFB7 mov eax, [ebp]
    W32(c.edx, c.eax);  // 0001EFBA mov [edx], eax
    c.ecx = R32(c.ebp + 0x4u);  // 0001EFBC mov ecx, [ebp+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0001EFBF mov [edx+0x04], ecx
    c.eax = R32(c.ebp + 0x8u);  // 0001EFC2 mov eax, [ebp+0x08]
    W32(c.edx + 0x8u, c.eax);  // 0001EFC5 mov [edx+0x08], eax
    W32(c.edi + 0x8u, R32(c.edi + 0x8u) + 1u);  // 0001EFC8 inc [edi+0x08]
    c.ebp = Pop(c);  // 0001EFCB pop ebp
    c.ecx = Pop(c);  // 0001EFCC pop ecx
    return Ret(c, 0x4);  // 0001EFCD ret 0x04
}

}  // namespace
}  // namespace
DECOMP_FUNC(0001EF30) { decomp::DynArray_PushBack12(ctx); }

// ---- a1 round 9 ----
// Agent 1, round 9: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// std_vector_Xlen_2 (000156F0): a vector's length error thrown: the "vector<T> too long" string made into a length_error and thrown (_CxxThrowException)
void std_vector_Xlen_2(X86Context& c) {
    c.esp = c.esp - 0x44u;  // 000156F0 sub esp, 0x44
    Push(c, c.ebx);  // 000156F3 push ebx
    Push(c, 0x12u);  // 000156F4 push 0x12
    c.ebx = 0u;  // 000156F6 xor ebx, ebx
    Push(c, 0x831834u);  // 000156F8 push 0x831834
    c.ecx = c.esp + 0xCu;  // 000156FD lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFu);  // 00015701 mov dword ptr [esp+0x24], 0x0F
    W32(c.esp + 0x20u, c.ebx);  // 00015709 mov [esp+0x20], ebx
    W8(c.esp + 0x10u, uint8_t((c.ebx & 0xFF)));  // 0001570D mov byte ptr [esp+0x10], bl
    CallAt(c, 0x00015920, 0x00015716);  // 00015711 call 0x00015920
    c.ecx = c.esp + 0x20u;  // 00015716 lea ecx, [esp+0x20]
    CallAt(c, 0x001EF700, 0x0001571F);  // 0001571A call 0x001EF700
    Push(c, 0xFFFFFFFFu);  // 0001571F push 0xFFFFFFFF
    Push(c, c.ebx);  // 00015721 push ebx
    c.eax = c.esp + 0xCu;  // 00015722 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00015726 push eax
    c.ecx = c.esp + 0x38u;  // 00015727 lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, 0x7F6748u);  // 0001572B mov dword ptr [esp+0x2C], 0x7F6748
    W32(c.esp + 0x50u, 0xFu);  // 00015733 mov dword ptr [esp+0x50], 0x0F
    W32(c.esp + 0x4Cu, c.ebx);  // 0001573B mov [esp+0x4C], ebx
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0001573F mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x00014CE0, 0x00015748);  // 00015743 call 0x00014CE0
    Push(c, 0x895AF4u);  // 00015748 push 0x895AF4
    c.ecx = c.esp + 0x24u;  // 0001574D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00015751 push ecx
    W32(c.esp + 0x28u, 0x7F7784u);  // 00015752 mov dword ptr [esp+0x28], 0x7F7784
    CallAt(c, 0x001F2302, 0x0001575F);  // 0001575A call 0x001F2302
    c.ebx = Pop(c);  // 0001575F pop ebx
    return Jump(c, 0x00015760);  // 0001575F runs on into 00015760
}

// ScrPathNode_SetAngles (00016530): a path node's angles set from three words: through the node handler hook (0x8D2164) when there is one, else stored at the node's 0x50
void ScrPathNode_SetAngles(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x4u);  // 00016530 mov edx, [esp+0x04]
    if ((c.edx & 0xFFFF) == 0) goto loc_000165A2;  // 00016537 jz 0x000165A2
    if ((c.edx & 0xFFFF) == 0xFFFFu) goto loc_000165A2;  // 0001653E jz 0x000165A2
    c.ecx = R32(0x95F4F4u);  // 00016540 mov ecx, [0x0095F4F4]
    c.eax = 0u;  // 00016546 xor eax, eax
    SetLow16(c.eax, (c.edx & 0xFFFF));  // 00016548 mov ax, dx
    SetLow16(c.eax, (c.eax & 0xFFFF) >> 9u);  // 0001654B shr ax, 0x09
    c.eax = c.eax - 1u;  // 0001654F dec eax
    c.eax = (c.eax & 0xFFFF);  // 00016550 movzx eax, ax
    c.ecx = R32(c.ecx + c.eax * 4 + 0x8u);  // 00016553 mov ecx, [ecx+eax*4+0x08]
    if (c.ecx == 0) goto loc_000165A2;  // 00016559 jz 0x000165A2
    c.eax = c.edx;  // 0001655B mov eax, edx
    c.eax = c.eax & 0x1FFu;  // 0001655D and eax, 0x1FF
    Push(c, c.esi);  // 00016562 push esi
    c.esi = R32(c.ecx + 0x10u);  // 00016563 mov esi, [ecx+0x10]
    c.eax = c.eax << 7u;  // 00016566 shl eax, 0x07
    c.eax = c.eax + c.esi;  // 00016569 add eax, esi
    ua = c.eax;
    c.esi = Pop(c);  // 0001656B pop esi
    if (ua == 0) goto loc_000165A2;  // 0001656C jz 0x000165A2
    if (c.edx == 0xFFFFFFFFu) goto loc_000165A2;  // 00016571 jz 0x000165A2
    c.ecx = R32(0x8D2164u);  // 00016573 mov ecx, [0x008D2164]
    if (c.ecx != 0) {  // 0001657B jz 0x0001658B
        c.edx = c.esp + 0x8u;  // 0001657D lea edx, [esp+0x08]
        Push(c, c.edx);  // 00016581 push edx
        Push(c, 0x50u);  // 00016582 push 0x50
        Push(c, c.eax);  // 00016584 push eax
        CallAt(c, c.ecx, 0x00016587);  // 00016585 call ecx
        c.esp = c.esp + 0xCu;  // 00016587 add esp, 0x0C
        return Ret(c);  // 0001658A ret
    }
    c.ecx = R32(c.esp + 0x8u);  // 0001658B mov ecx, [esp+0x08]
    c.eax = c.eax + 0x50u;  // 0001658F add eax, 0x50
    W32(c.eax, c.ecx);  // 00016592 mov [eax], ecx
    c.edx = R32(c.esp + 0xCu);  // 00016594 mov edx, [esp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 00016598 mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x10u);  // 0001659B mov ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.ecx);  // 0001659F mov [eax+0x08], ecx
loc_000165A2:
    return Ret(c);  // 000165A2 ret
}

// std_map_string_Subscript (0001F1F0): map<string,T>::operator[]: the key found (lower bound and compare), or a default pair made and inserted at the hint; the value returned
void std_map_string_Subscript(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x98u;  // 0001F1F0 sub esp, 0x98
    Push(c, c.ebx);  // 0001F1F6 push ebx
    Push(c, c.ebp);  // 0001F1F7 push ebp
    c.ebp = R32(c.esp + 0xA4u);  // 0001F1F8 mov ebp, [esp+0xA4]
    Push(c, c.esi);  // 0001F1FF push esi
    Push(c, c.edi);  // 0001F200 push edi
    c.edi = c.eax;  // 0001F201 mov edi, eax
    c.ecx = c.edi;  // 0001F203 mov ecx, edi
    c.eax = c.ebp;  // 0001F205 mov eax, ebp
    CallAt(c, 0x00020DB0, 0x0001F20C);  // 0001F207 call 0x00020DB0
    c.esi = c.eax;  // 0001F20C mov esi, eax
    c.eax = R32(c.ebp + 0x4u);  // 0001F20E mov eax, [ebp+0x04]
    c.ebx = 0u;  // 0001F211 xor ebx, ebx
    if (c.esi == c.eax) goto loc_0001F23D;  // 0001F215 jz 0x0001F23D
    ua = R32(c.esi + 0x24u); ub = 0x10u;
    c.ecx = R32(c.esi + 0x20u);  // 0001F21B mov ecx, [esi+0x20]
    if (ua >= ub) {  // 0001F21E jb 0x0001F225
        c.eax = R32(c.esi + 0x10u);  // 0001F220 mov eax, [esi+0x10]
        goto loc_0001F228;  // 0001F223 jmp 0x0001F228
    }
    c.eax = c.esi + 0x10u;  // 0001F225 lea eax, [esi+0x10]
loc_0001F228:
    Push(c, c.ecx);  // 0001F228 push ecx
    Push(c, c.eax);  // 0001F229 push eax
    c.eax = R32(c.edi + 0x14u);  // 0001F22A mov eax, [edi+0x14]
    Push(c, c.ebx);  // 0001F22D push ebx
    c.ecx = c.edi;  // 0001F22E mov ecx, edi
    CallAt(c, 0x00023320, 0x0001F235);  // 0001F230 call 0x00023320
    if (int32_t(c.eax) >= 0) goto loc_0001F2C4;  // 0001F237 jnl 0x0001F2C4
loc_0001F23D:
    c.eax = 0xFu;  // 0001F23D mov eax, 0x0F
    W32(c.esp + 0x2Cu, c.eax);  // 0001F242 mov [esp+0x2C], eax
    W32(c.esp + 0x48u, c.eax);  // 0001F246 mov [esp+0x48], eax
    c.eax = c.esp + 0x14u;  // 0001F24A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0001F24E push eax
    c.eax = c.edi;  // 0001F24F mov eax, edi
    c.edi = c.esp + 0x54u;  // 0001F251 lea edi, [esp+0x54]
    W32(c.esp + 0x2Cu, c.ebx);  // 0001F255 mov [esp+0x2C], ebx
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 0001F259 mov byte ptr [esp+0x1C], bl
    W32(c.esp + 0x48u, c.ebx);  // 0001F25D mov [esp+0x48], ebx
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0001F261 mov byte ptr [esp+0x38], bl
    W32(c.esp + 0x50u, c.ebx);  // 0001F265 mov [esp+0x50], ebx
    CallAt(c, 0x00020670, 0x0001F26E);  // 0001F269 call 0x00020670
    Push(c, c.esi);  // 0001F26E push esi
    c.edi = c.eax;  // 0001F26F mov edi, eax
    c.esi = c.esp + 0x14u;  // 0001F271 lea esi, [esp+0x14]
    c.ebx = c.ebp;  // 0001F275 mov ebx, ebp
    CallAt(c, 0x0001FF50, 0x0001F27C);  // 0001F277 call 0x0001FF50
    c.edi = R32(c.eax);  // 0001F27C mov edi, [eax]
    c.esi = c.esp + 0x50u;  // 0001F27E lea esi, [esp+0x50]
    CallAt(c, 0x0001F810, 0x0001F287);  // 0001F282 call 0x0001F810
    c.eax = R32(c.esp + 0x48u);  // 0001F287 mov eax, [esp+0x48]
    c.esi = 0x10u;  // 0001F28B mov esi, 0x10
    if (c.eax >= c.esi) {  // 0001F292 jb 0x0001F2A1
        c.ecx = R32(c.esp + 0x34u);  // 0001F294 mov ecx, [esp+0x34]
        Push(c, c.ecx);  // 0001F298 push ecx
        CallAt(c, 0x000428D0, 0x0001F29E);  // 0001F299 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001F29E add esp, 0x04
    }
    if (R32(c.esp + 0x2Cu) >= c.esi) {  // 0001F2A5 jb 0x0001F2B4
        c.edx = R32(c.esp + 0x18u);  // 0001F2A7 mov edx, [esp+0x18]
        Push(c, c.edx);  // 0001F2AB push edx
        CallAt(c, 0x000428D0, 0x0001F2B1);  // 0001F2AC call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001F2B1 add esp, 0x04
    }
    c.eax = c.edi + 0x28u;  // 0001F2B4 lea eax, [edi+0x28]
    c.edi = Pop(c);  // 0001F2B7 pop edi
    c.esi = Pop(c);  // 0001F2B8 pop esi
    c.ebp = Pop(c);  // 0001F2B9 pop ebp
    c.ebx = Pop(c);  // 0001F2BA pop ebx
    c.esp = c.esp + 0x98u;  // 0001F2BB add esp, 0x98
    return Ret(c, 0x4);  // 0001F2C1 ret 0x04
loc_0001F2C4:
    c.edi = Pop(c);  // 0001F2C4 pop edi
    c.eax = c.esi + 0x28u;  // 0001F2C5 lea eax, [esi+0x28]
    c.esi = Pop(c);  // 0001F2C8 pop esi
    c.ebp = Pop(c);  // 0001F2C9 pop ebp
    c.ebx = Pop(c);  // 0001F2CA pop ebx
    c.esp = c.esp + 0x98u;  // 0001F2CB add esp, 0x98
    return Ret(c, 0x4);  // 0001F2D1 ret 0x04
}

// std_map_string_Find (0001F2E0): map<string,T>::find: the lower bound compared with the key, end when it is not equal
void std_map_string_Find(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0001F2E0 sub esp, 0x08
    c.ecx = c.esi;  // 0001F2E3 mov ecx, esi
    c.eax = c.edi;  // 0001F2E5 mov eax, edi
    CallAt(c, 0x00020DB0, 0x0001F2EC);  // 0001F2E7 call 0x00020DB0
    ua = c.eax; ub = R32(c.edi + 0x4u);
    W32(c.esp, c.eax);  // 0001F2EF mov [esp], eax
    if (ua == ub) goto loc_0001F324;  // 0001F2F2 jz 0x0001F324
    ua = R32(c.eax + 0x24u); ub = 0x10u;
    c.ecx = R32(c.eax + 0x20u);  // 0001F2F8 mov ecx, [eax+0x20]
    if (ua >= ub) {  // 0001F2FB jb 0x0001F302
        c.eax = R32(c.eax + 0x10u);  // 0001F2FD mov eax, [eax+0x10]
        goto loc_0001F305;  // 0001F300 jmp 0x0001F305
    }
    c.eax = c.eax + 0x10u;  // 0001F302 add eax, 0x10
loc_0001F305:
    Push(c, c.ecx);  // 0001F305 push ecx
    Push(c, c.eax);  // 0001F306 push eax
    c.eax = R32(c.esi + 0x14u);  // 0001F307 mov eax, [esi+0x14]
    Push(c, 0x0u);  // 0001F30A push 0x00
    c.ecx = c.esi;  // 0001F30C mov ecx, esi
    CallAt(c, 0x00023320, 0x0001F313);  // 0001F30E call 0x00023320
    if (int32_t(c.eax) < 0) goto loc_0001F324;  // 0001F315 jl 0x0001F324
    c.eax = c.esp;  // 0001F317 lea eax, [esp]
    c.ecx = R32(c.eax);  // 0001F31A mov ecx, [eax]
    W32(c.ebx, c.ecx);  // 0001F31C mov [ebx], ecx
    c.eax = c.ebx;  // 0001F31E mov eax, ebx
    c.esp = c.esp + 0x8u;  // 0001F320 add esp, 0x08
    return Ret(c);  // 0001F323 ret
loc_0001F324:
    c.eax = R32(c.edi + 0x4u);  // 0001F324 mov eax, [edi+0x04]
    W32(c.esp + 0x4u, c.eax);  // 0001F327 mov [esp+0x04], eax
    c.eax = c.esp + 0x4u;  // 0001F32B lea eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 0001F32F mov ecx, [eax]
    W32(c.ebx, c.ecx);  // 0001F331 mov [ebx], ecx
    c.eax = c.ebx;  // 0001F333 mov eax, ebx
    c.esp = c.esp + 0x8u;  // 0001F335 add esp, 0x08
    return Ret(c);  // 0001F338 ret
}

// std_vector_string_PushBack (0001F370): vector<string>::push_back: the string copied in place when there is room, else inserted at the end (std_vector_string_InsertOne)
void std_vector_string_PushBack(X86Context& c) {
    Push(c, c.ecx);  // 0001F370 push ecx
    Push(c, c.ebx);  // 0001F371 push ebx
    Push(c, c.ebp);  // 0001F372 push ebp
    Push(c, c.esi);  // 0001F373 push esi
    Push(c, c.edi);  // 0001F374 push edi
    c.edi = c.eax;  // 0001F375 mov edi, eax
    c.ebp = R32(c.edi + 0x4u);  // 0001F377 mov ebp, [edi+0x04]
    if (c.ebp == 0) {  // 0001F37C jnz 0x0001F382
        c.ebx = 0u;  // 0001F37E xor ebx, ebx
        goto loc_0001F39A;  // 0001F380 jmp 0x0001F39A
    }
    c.esi = R32(c.edi + 0x8u);  // 0001F382 mov esi, [edi+0x08]
    c.esi = c.esi - c.ebp;  // 0001F385 sub esi, ebp
    c.eax = 0x92492493u;  // 0001F387 mov eax, 0x92492493
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0001F38C imul esi
    c.edx = c.edx + c.esi;  // 0001F38E add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0001F390 sar edx, 0x04
    c.ebx = c.edx;  // 0001F393 mov ebx, edx
    c.ebx = c.ebx >> 31u;  // 0001F395 shr ebx, 0x1F
    c.ebx = c.ebx + c.edx;  // 0001F398 add ebx, edx
loc_0001F39A:
    if (c.ebp == 0) goto loc_0001F3DA;  // 0001F39C jz 0x0001F3DA
    c.esi = R32(c.edi + 0xCu);  // 0001F39E mov esi, [edi+0x0C]
    c.esi = c.esi - c.ebp;  // 0001F3A1 sub esi, ebp
    c.eax = 0x92492493u;  // 0001F3A3 mov eax, 0x92492493
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.esi); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0001F3A8 imul esi
    c.edx = c.edx + c.esi;  // 0001F3AA add edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0001F3AC sar edx, 0x04
    c.eax = c.edx;  // 0001F3AF mov eax, edx
    c.eax = c.eax >> 31u;  // 0001F3B1 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0001F3B4 add eax, edx
    if (c.ebx >= c.eax) goto loc_0001F3DA;  // 0001F3B8 jnb 0x0001F3DA
    c.eax = R32(c.esp + 0x10u);  // 0001F3BA mov eax, [esp+0x10]
    c.esi = R32(c.edi + 0x8u);  // 0001F3BE mov esi, [edi+0x08]
    Push(c, c.eax);  // 0001F3C1 push eax
    Push(c, c.edi);  // 0001F3C2 push edi
    Push(c, 0x1u);  // 0001F3C3 push 0x01
    Push(c, c.esi);  // 0001F3C5 push esi
    CallAt(c, 0x00023480, 0x0001F3CB);  // 0001F3C6 call 0x00023480
    c.esp = c.esp + 0x10u;  // 0001F3CB add esp, 0x10
    c.esi = c.esi + 0x1Cu;  // 0001F3CE add esi, 0x1C
    W32(c.edi + 0x8u, c.esi);  // 0001F3D1 mov [edi+0x08], esi
    c.edi = Pop(c);  // 0001F3D4 pop edi
    c.esi = Pop(c);  // 0001F3D5 pop esi
    c.ebp = Pop(c);  // 0001F3D6 pop ebp
    c.ebx = Pop(c);  // 0001F3D7 pop ebx
    c.ecx = Pop(c);  // 0001F3D8 pop ecx
    return Ret(c);  // 0001F3D9 ret
loc_0001F3DA:
    c.eax = R32(c.edi + 0x8u);  // 0001F3DA mov eax, [edi+0x08]
    Push(c, c.ecx);  // 0001F3DD push ecx
    Push(c, c.eax);  // 0001F3DE push eax
    c.ecx = c.esp + 0x18u;  // 0001F3DF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0001F3E3 push ecx
    CallAt(c, 0x0001F3F0, 0x0001F3E9);  // 0001F3E4 call 0x0001F3F0
    c.edi = Pop(c);  // 0001F3E9 pop edi
    c.esi = Pop(c);  // 0001F3EA pop esi
    c.ebp = Pop(c);  // 0001F3EB pop ebp
    c.ebx = Pop(c);  // 0001F3EC pop ebx
    c.ecx = Pop(c);  // 0001F3ED pop ecx
    return Ret(c);  // 0001F3EE ret
}

// std_vector_string_InsertOne (0001F3F0): vector<string>::insert of one element at a position (std_vector_string_InsertN), the iterator to it returned
void std_vector_string_InsertOne(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0001F3F0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0001F3F1 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 0001F3F5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0001F3F6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0001F3FA push esi
    c.esi = R32(c.edi + 0x4u);  // 0001F3FB mov esi, [edi+0x04]
    if (c.esi != 0) {  // 0001F400 jz 0x0001F420
        c.ecx = R32(c.edi + 0x8u);  // 0001F402 mov ecx, [edi+0x08]
        c.ecx = c.ecx - c.esi;  // 0001F405 sub ecx, esi
        c.eax = 0x92492493u;  // 0001F407 mov eax, 0x92492493
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0001F40C imul ecx
        c.edx = c.edx + c.ecx;  // 0001F40E add edx, ecx
        c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0001F410 sar edx, 0x04
        c.eax = c.edx;  // 0001F413 mov eax, edx
        c.eax = c.eax >> 31u;  // 0001F415 shr eax, 0x1F
        c.eax = c.eax + c.edx;  // 0001F418 add eax, edx
        ua = c.eax;
        W32(c.esp + 0x10u, c.eax);  // 0001F41A mov [esp+0x10], eax
        if (ua != 0) goto loc_0001F424;  // 0001F41E jnz 0x0001F424
    }
    c.esi = 0u;  // 0001F420 xor esi, esi
    goto loc_0001F43B;  // 0001F422 jmp 0x0001F43B
loc_0001F424:
    c.ecx = c.ebx;  // 0001F424 mov ecx, ebx
    c.ecx = c.ecx - c.esi;  // 0001F426 sub ecx, esi
    c.eax = 0x92492493u;  // 0001F428 mov eax, 0x92492493
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0001F42D imul ecx
    c.edx = c.edx + c.ecx;  // 0001F42F add edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 4u);  // 0001F431 sar edx, 0x04
    c.esi = c.edx;  // 0001F434 mov esi, edx
    c.esi = c.esi >> 31u;  // 0001F436 shr esi, 0x1F
    c.esi = c.esi + c.edx;  // 0001F439 add esi, edx
loc_0001F43B:
    c.ecx = R32(c.esp + 0x18u);  // 0001F43B mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 0001F43F push ecx
    Push(c, 0x1u);  // 0001F440 push 0x01
    Push(c, c.ebx);  // 0001F442 push ebx
    Push(c, c.edi);  // 0001F443 push edi
    CallAt(c, 0x00020150, 0x0001F449);  // 0001F444 call 0x00020150
    c.esi = uint32_t(int32_t(c.esi) * int32_t(0x1Cu));  // 0001F449 imul esi, esi, 0x1C
    c.esi = c.esi + R32(c.edi + 0x4u);  // 0001F44C add esi, [edi+0x04]
    W32(c.ebp, c.esi);  // 0001F44F mov [ebp], esi
    c.esi = Pop(c);  // 0001F452 pop esi
    c.eax = c.ebp;  // 0001F453 mov eax, ebp
    c.ebp = Pop(c);  // 0001F455 pop ebp
    c.ebx = Pop(c);  // 0001F456 pop ebx
    return Ret(c, 0xC);  // 0001F457 ret 0x0C
}

// std_set_string_Subscript (0001F460): set<string> lookup that inserts: the key found, or a node made from a default string and inserted at the hint
void std_set_string_Subscript(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;  // 0001F460 sub esp, 0x20
    Push(c, c.ebx);  // 0001F463 push ebx
    Push(c, c.ebp);  // 0001F464 push ebp
    c.ebp = R32(c.esp + 0x2Cu);  // 0001F465 mov ebp, [esp+0x2C]
    Push(c, c.esi);  // 0001F469 push esi
    Push(c, c.edi);  // 0001F46A push edi
    c.edi = c.eax;  // 0001F46B mov edi, eax
    c.ecx = c.edi;  // 0001F46D mov ecx, edi
    c.eax = c.ebp;  // 0001F46F mov eax, ebp
    CallAt(c, 0x00021200, 0x0001F476);  // 0001F471 call 0x00021200
    c.esi = c.eax;  // 0001F476 mov esi, eax
    c.eax = R32(c.ebp + 0x4u);  // 0001F478 mov eax, [ebp+0x04]
    c.ebx = 0u;  // 0001F47B xor ebx, ebx
    if (c.esi == c.eax) goto loc_0001F4A3;  // 0001F47F jz 0x0001F4A3
    ua = R32(c.esi + 0x24u); ub = 0x10u;
    c.ecx = R32(c.esi + 0x20u);  // 0001F485 mov ecx, [esi+0x20]
    if (ua >= ub) {  // 0001F488 jb 0x0001F48F
        c.eax = R32(c.esi + 0x10u);  // 0001F48A mov eax, [esi+0x10]
        goto loc_0001F492;  // 0001F48D jmp 0x0001F492
    }
    c.eax = c.esi + 0x10u;  // 0001F48F lea eax, [esi+0x10]
loc_0001F492:
    Push(c, c.ecx);  // 0001F492 push ecx
    Push(c, c.eax);  // 0001F493 push eax
    c.eax = R32(c.edi + 0x14u);  // 0001F494 mov eax, [edi+0x14]
    Push(c, c.ebx);  // 0001F497 push ebx
    c.ecx = c.edi;  // 0001F498 mov ecx, edi
    CallAt(c, 0x00023320, 0x0001F49F);  // 0001F49A call 0x00023320
    if (int32_t(c.eax) >= 0) goto loc_0001F4EA;  // 0001F4A1 jnl 0x0001F4EA
loc_0001F4A3:
    Push(c, 0xFFFFFFFFu);  // 0001F4A3 push 0xFFFFFFFF
    Push(c, c.ebx);  // 0001F4A5 push ebx
    Push(c, c.edi);  // 0001F4A6 push edi
    c.ecx = c.esp + 0x1Cu;  // 0001F4A7 lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, 0xFu);  // 0001F4AB mov dword ptr [esp+0x34], 0x0F
    W32(c.esp + 0x30u, c.ebx);  // 0001F4B3 mov [esp+0x30], ebx
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0001F4B7 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x00014CE0, 0x0001F4C0);  // 0001F4BB call 0x00014CE0
    W32(c.esp + 0x2Cu, c.ebx);  // 0001F4C0 mov [esp+0x2C], ebx
    Push(c, c.esi);  // 0001F4C4 push esi
    c.edi = c.esp + 0x14u;  // 0001F4C5 lea edi, [esp+0x14]
    c.esi = c.esp + 0x38u;  // 0001F4C9 lea esi, [esp+0x38]
    c.ebx = c.ebp;  // 0001F4CD mov ebx, ebp
    CallAt(c, 0x00020490, 0x0001F4D4);  // 0001F4CF call 0x00020490
    c.esi = R32(c.eax);  // 0001F4D4 mov esi, [eax]
    if (R32(c.esp + 0x28u) < 0x10u) goto loc_0001F4EA;  // 0001F4DB jb 0x0001F4EA
    c.eax = R32(c.esp + 0x14u);  // 0001F4DD mov eax, [esp+0x14]
    Push(c, c.eax);  // 0001F4E1 push eax
    CallAt(c, 0x000428D0, 0x0001F4E7);  // 0001F4E2 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0001F4E7 add esp, 0x04
loc_0001F4EA:
    c.edi = Pop(c);  // 0001F4EA pop edi
    c.eax = c.esi + 0x28u;  // 0001F4EB lea eax, [esi+0x28]
    c.esi = Pop(c);  // 0001F4EE pop esi
    c.ebp = Pop(c);  // 0001F4EF pop ebp
    c.ebx = Pop(c);  // 0001F4F0 pop ebx
    c.esp = c.esp + 0x20u;  // 0001F4F1 add esp, 0x20
    return Ret(c, 0x4);  // 0001F4F4 ret 0x04
}

// std_set_string_Find (0001F500): set<string>::find: the lower bound compared with the key, end when it is not equal
void std_set_string_Find(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0001F500 sub esp, 0x08
    c.ecx = c.esi;  // 0001F503 mov ecx, esi
    c.eax = c.edi;  // 0001F505 mov eax, edi
    CallAt(c, 0x00021200, 0x0001F50C);  // 0001F507 call 0x00021200
    ua = c.eax; ub = R32(c.edi + 0x4u);
    W32(c.esp, c.eax);  // 0001F50F mov [esp], eax
    if (ua == ub) goto loc_0001F544;  // 0001F512 jz 0x0001F544
    ua = R32(c.eax + 0x24u); ub = 0x10u;
    c.ecx = R32(c.eax + 0x20u);  // 0001F518 mov ecx, [eax+0x20]
    if (ua >= ub) {  // 0001F51B jb 0x0001F522
        c.eax = R32(c.eax + 0x10u);  // 0001F51D mov eax, [eax+0x10]
        goto loc_0001F525;  // 0001F520 jmp 0x0001F525
    }
    c.eax = c.eax + 0x10u;  // 0001F522 add eax, 0x10
loc_0001F525:
    Push(c, c.ecx);  // 0001F525 push ecx
    Push(c, c.eax);  // 0001F526 push eax
    c.eax = R32(c.esi + 0x14u);  // 0001F527 mov eax, [esi+0x14]
    Push(c, 0x0u);  // 0001F52A push 0x00
    c.ecx = c.esi;  // 0001F52C mov ecx, esi
    CallAt(c, 0x00023320, 0x0001F533);  // 0001F52E call 0x00023320
    if (int32_t(c.eax) < 0) goto loc_0001F544;  // 0001F535 jl 0x0001F544
    c.eax = c.esp;  // 0001F537 lea eax, [esp]
    c.ecx = R32(c.eax);  // 0001F53A mov ecx, [eax]
    W32(c.ebx, c.ecx);  // 0001F53C mov [ebx], ecx
    c.eax = c.ebx;  // 0001F53E mov eax, ebx
    c.esp = c.esp + 0x8u;  // 0001F540 add esp, 0x08
    return Ret(c);  // 0001F543 ret
loc_0001F544:
    c.eax = R32(c.edi + 0x4u);  // 0001F544 mov eax, [edi+0x04]
    W32(c.esp + 0x4u, c.eax);  // 0001F547 mov [esp+0x04], eax
    c.eax = c.esp + 0x4u;  // 0001F54B lea eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 0001F54F mov ecx, [eax]
    W32(c.ebx, c.ecx);  // 0001F551 mov [ebx], ecx
    c.eax = c.ebx;  // 0001F553 mov eax, ebx
    c.esp = c.esp + 0x8u;  // 0001F555 add esp, 0x08
    return Ret(c);  // 0001F558 ret
}

// std_map_string_InsertHint (0001FF50): map<string,T>::insert with a hint: the hint, its neighbour or a full insert (std_map_string_Insert) chosen by comparing keys
void std_map_string_InsertHint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.ebx + 0x8u);  // 0001FF50 mov eax, [ebx+0x08]
    c.esp = c.esp - 0x8u;  // 0001FF53 sub esp, 0x08
    ua = c.eax;
    c.eax = R32(c.ebx + 0x4u);  // 0001FF58 mov eax, [ebx+0x04]
    if (ua == 0) {  // 0001FF5B jnz 0x0001FF70
        Push(c, c.edi);  // 0001FF5D push edi
        Push(c, 0x1u);  // 0001FF5E push 0x01
        Push(c, c.esi);  // 0001FF60 push esi
        c.ecx = c.ebx;  // 0001FF61 mov ecx, ebx
        CallAt(c, 0x00020C00, 0x0001FF68);  // 0001FF63 call 0x00020C00
        c.eax = c.esi;  // 0001FF68 mov eax, esi
        c.esp = c.esp + 0x8u;  // 0001FF6A add esp, 0x08
        return Ret(c, 0x4);  // 0001FF6D ret 0x04
    }
    c.ecx = R32(c.eax);  // 0001FF70 mov ecx, [eax]
    Push(c, c.ebp);  // 0001FF72 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 0001FF73 mov ebp, [esp+0x10]
    if (c.ebp != c.ecx) goto loc_0001FFB8;  // 0001FF79 jnz 0x0001FFB8
    ua = R32(c.ebp + 0x24u); ub = 0x10u;
    c.ecx = R32(c.ebp + 0x20u);  // 0001FF7F mov ecx, [ebp+0x20]
    if (ua >= ub) {  // 0001FF82 jb 0x0001FF89
        c.eax = R32(c.ebp + 0x10u);  // 0001FF84 mov eax, [ebp+0x10]
        goto loc_0001FF8C;  // 0001FF87 jmp 0x0001FF8C
    }
    c.eax = c.ebp + 0x10u;  // 0001FF89 lea eax, [ebp+0x10]
loc_0001FF8C:
    Push(c, c.ecx);  // 0001FF8C push ecx
    Push(c, c.eax);  // 0001FF8D push eax
    c.eax = R32(c.edi + 0x14u);  // 0001FF8E mov eax, [edi+0x14]
    Push(c, 0x0u);  // 0001FF91 push 0x00
    c.ecx = c.edi;  // 0001FF93 mov ecx, edi
    CallAt(c, 0x00023320, 0x0001FF9A);  // 0001FF95 call 0x00023320
    if (int32_t(c.eax) >= 0) return Jump(c, 0x000200B4);  // 0001FF9C jnl 0x000200B4
    Push(c, c.edi);  // 0001FFA2 push edi
    Push(c, 0x1u);  // 0001FFA3 push 0x01
    Push(c, c.esi);  // 0001FFA5 push esi
    c.eax = c.ebp;  // 0001FFA6 mov eax, ebp
    c.ecx = c.ebx;  // 0001FFA8 mov ecx, ebx
    CallAt(c, 0x00020C00, 0x0001FFAF);  // 0001FFAA call 0x00020C00
    c.ebp = Pop(c);  // 0001FFAF pop ebp
    c.eax = c.esi;  // 0001FFB0 mov eax, esi
    c.esp = c.esp + 0x8u;  // 0001FFB2 add esp, 0x08
    return Ret(c, 0x4);  // 0001FFB5 ret 0x04
loc_0001FFB8:
    if (c.ebp == c.eax) {  // 0001FFBA jnz 0x0001FFEB
        c.ecx = R32(c.eax + 0x8u);  // 0001FFBC mov ecx, [eax+0x08]
        c.ecx = c.ecx + 0xCu;  // 0001FFBF add ecx, 0x0C
        c.eax = c.edi;  // 0001FFC2 mov eax, edi
        CallAt(c, 0x00020120, 0x0001FFC9);  // 0001FFC4 call 0x00020120
        if ((c.eax & 0xFF) == 0) return Jump(c, 0x000200B4);  // 0001FFCB jz 0x000200B4
        c.eax = R32(c.ebx + 0x4u);  // 0001FFD1 mov eax, [ebx+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0001FFD4 mov eax, [eax+0x08]
        Push(c, c.edi);  // 0001FFD7 push edi
        Push(c, 0x0u);  // 0001FFD8 push 0x00
        Push(c, c.esi);  // 0001FFDA push esi
        c.ecx = c.ebx;  // 0001FFDB mov ecx, ebx
        CallAt(c, 0x00020C00, 0x0001FFE2);  // 0001FFDD call 0x00020C00
        c.ebp = Pop(c);  // 0001FFE2 pop ebp
        c.eax = c.esi;  // 0001FFE3 mov eax, esi
        c.esp = c.esp + 0x8u;  // 0001FFE5 add esp, 0x08
        return Ret(c, 0x4);  // 0001FFE8 ret 0x04
    }
    c.eax = c.ebp + 0xCu;  // 0001FFEB lea eax, [ebp+0x0C]
    c.ecx = c.edi;  // 0001FFEE mov ecx, edi
    CallAt(c, 0x00020120, 0x0001FFF5);  // 0001FFF0 call 0x00020120
    if ((c.eax & 0xFF) == 0) goto loc_0002004D;  // 0001FFF7 jz 0x0002004D
    c.edx = c.esp + 0x10u;  // 0001FFF9 lea edx, [esp+0x10]
    W32(c.esp + 0x10u, c.ebp);  // 0001FFFD mov [esp+0x10], ebp
    CallAt(c, 0x00022720, 0x00020006);  // 00020001 call 0x00022720
    c.ecx = R32(c.esp + 0x10u);  // 00020006 mov ecx, [esp+0x10]
    c.ecx = c.ecx + 0xCu;  // 0002000A add ecx, 0x0C
    c.eax = c.edi;  // 0002000D mov eax, edi
    CallAt(c, 0x00020120, 0x00020014);  // 0002000F call 0x00020120
    if ((c.eax & 0xFF) == 0) goto loc_0002004D;  // 00020016 jz 0x0002004D
    c.eax = R32(c.esp + 0x10u);  // 00020018 mov eax, [esp+0x10]
    c.ecx = R32(c.eax + 0x8u);  // 0002001C mov ecx, [eax+0x08]
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x65u)));  // 0002001F mov dl, byte ptr [ecx+0x65]
    ua = (c.edx & 0xFF);
    c.ecx = c.ebx;  // 00020024 mov ecx, ebx
    Push(c, c.edi);  // 00020026 push edi
    if (ua == 0) return Jump(c, 0x0002003A);  // 00020027 jz 0x0002003A
    Push(c, 0x0u);  // 00020029 push 0x00
    Push(c, c.esi);  // 0002002B push esi
    CallAt(c, 0x00020C00, 0x00020031);  // 0002002C call 0x00020C00
    c.ebp = Pop(c);  // 00020031 pop ebp
    c.eax = c.esi;  // 00020032 mov eax, esi
    c.esp = c.esp + 0x8u;  // 00020034 add esp, 0x08
    return Ret(c, 0x4);  // 00020037 ret 0x04
loc_0002004D:
    c.eax = c.edi;  // 0002004D mov eax, edi
    c.ecx = c.ebp + 0xCu;  // 0002004F lea ecx, [ebp+0x0C]
    CallAt(c, 0x00020120, 0x00020057);  // 00020052 call 0x00020120
    if ((c.eax & 0xFF) == 0) return Jump(c, 0x000200B4);  // 00020059 jz 0x000200B4
    c.edx = c.esp + 0x10u;  // 0002005B lea edx, [esp+0x10]
    W32(c.esp + 0x10u, c.ebp);  // 0002005F mov [esp+0x10], ebp
    CallAt(c, 0x00022780, 0x00020068);  // 00020063 call 0x00022780
    c.eax = R32(c.esp + 0x10u);  // 00020068 mov eax, [esp+0x10]
    if (c.eax != R32(c.ebx + 0x4u)) {  // 0002006F jz 0x00020083
        c.eax = c.eax + 0xCu;  // 00020071 add eax, 0x0C
        c.ecx = c.edi;  // 00020074 mov ecx, edi
        CallAt(c, 0x00020120, 0x0002007B);  // 00020076 call 0x00020120
        if ((c.eax & 0xFF) == 0) return Jump(c, 0x000200B4);  // 0002007D jz 0x000200B4
        c.eax = R32(c.esp + 0x10u);  // 0002007F mov eax, [esp+0x10]
    }
    c.edx = R32(c.ebp + 0x8u);  // 00020083 mov edx, [ebp+0x08]
    SetLow8(c.ecx, uint32_t(R8(c.edx + 0x65u)));  // 00020086 mov cl, byte ptr [edx+0x65]
    ua = (c.ecx & 0xFF);
    Push(c, c.edi);  // 0002008B push edi
    c.ecx = c.ebx;  // 0002008C mov ecx, ebx
    if (ua == 0) return Jump(c, 0x000200A3);  // 0002008E jz 0x000200A3
    Push(c, 0x0u);  // 00020090 push 0x00
    Push(c, c.esi);  // 00020092 push esi
    c.eax = c.ebp;  // 00020093 mov eax, ebp
    CallAt(c, 0x00020C00, 0x0002009A);  // 00020095 call 0x00020C00
    c.ebp = Pop(c);  // 0002009A pop ebp
    c.eax = c.esi;  // 0002009B mov eax, esi
    c.esp = c.esp + 0x8u;  // 0002009D add esp, 0x08
    return Ret(c, 0x4);  // 000200A0 ret 0x04
}

// std_map_string_MakePair (00020670): a map<string,string,T> value made: the two strings copied (std_string_AssignSubstr) and the trailing word copied
void std_map_string_MakePair(X86Context& c) {
    Push(c, c.ebx);  // 00020670 push ebx
    Push(c, c.ebp);  // 00020671 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00020672 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00020676 push esi
    c.ebx = 0u;  // 00020677 xor ebx, ebx
    Push(c, 0xFFFFFFFFu);  // 00020679 push 0xFFFFFFFF
    Push(c, c.ebx);  // 0002067B push ebx
    W32(c.edi + 0x18u, 0xFu);  // 0002067C mov dword ptr [edi+0x18], 0x0F
    W32(c.edi + 0x14u, c.ebx);  // 00020683 mov [edi+0x14], ebx
    Push(c, c.eax);  // 00020686 push eax
    c.ecx = c.edi;  // 00020687 mov ecx, edi
    W8(c.edi + 0x4u, uint8_t((c.ebx & 0xFF)));  // 00020689 mov byte ptr [edi+0x04], bl
    CallAt(c, 0x00014CE0, 0x00020691);  // 0002068C call 0x00014CE0
    Push(c, 0xFFFFFFFFu);  // 00020691 push 0xFFFFFFFF
    c.esi = c.edi + 0x1Cu;  // 00020693 lea esi, [edi+0x1C]
    Push(c, c.ebx);  // 00020696 push ebx
    W32(c.esi + 0x18u, 0xFu);  // 00020697 mov dword ptr [esi+0x18], 0x0F
    W32(c.esi + 0x14u, c.ebx);  // 0002069E mov [esi+0x14], ebx
    Push(c, c.ebp);  // 000206A1 push ebp
    c.ecx = c.esi;  // 000206A2 mov ecx, esi
    W8(c.esi + 0x4u, uint8_t((c.ebx & 0xFF)));  // 000206A4 mov byte ptr [esi+0x04], bl
    CallAt(c, 0x00014CE0, 0x000206AC);  // 000206A7 call 0x00014CE0
    Push(c, 0xFFFFFFFFu);  // 000206AC push 0xFFFFFFFF
    c.ecx = c.esi + 0x1Cu;  // 000206AE lea ecx, [esi+0x1C]
    Push(c, c.ebx);  // 000206B1 push ebx
    c.edx = c.ebp + 0x1Cu;  // 000206B2 lea edx, [ebp+0x1C]
    W32(c.ecx + 0x18u, 0xFu);  // 000206B5 mov dword ptr [ecx+0x18], 0x0F
    W32(c.ecx + 0x14u, c.ebx);  // 000206BC mov [ecx+0x14], ebx
    Push(c, c.edx);  // 000206BF push edx
    W8(c.ecx + 0x4u, uint8_t((c.ebx & 0xFF)));  // 000206C0 mov byte ptr [ecx+0x04], bl
    CallAt(c, 0x00014CE0, 0x000206C8);  // 000206C3 call 0x00014CE0
    c.eax = R32(c.ebp + 0x38u);  // 000206C8 mov eax, [ebp+0x38]
    W32(c.esi + 0x38u, c.eax);  // 000206CB mov [esi+0x38], eax
    c.esi = Pop(c);  // 000206CE pop esi
    c.ebp = Pop(c);  // 000206CF pop ebp
    c.eax = c.edi;  // 000206D0 mov eax, edi
    c.ebx = Pop(c);  // 000206D2 pop ebx
    return Ret(c, 0x4);  // 000206D3 ret 0x04
}

// std_vector_ClearAndPush4 (000209C0): a vector of words emptied (its end moved back to its start) and one word pushed (0x28C70)
void std_vector_ClearAndPush4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 000209C0 push ecx
    c.ecx = R32(c.eax);  // 000209C1 mov ecx, [eax]
    c.eax = R32(c.edx + 0x8u);  // 000209C3 mov eax, [edx+0x08]
    Push(c, c.esi);  // 000209C6 push esi
    c.esi = R32(c.edx + 0x4u);  // 000209C7 mov esi, [edx+0x04]
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x4u, c.ecx);  // 000209CC mov [esp+0x04], ecx
    if (ua == ub) goto loc_000209F2;  // 000209D0 jz 0x000209F2
    ua = c.eax; ub = c.eax;
    c.ecx = c.eax;  // 000209D4 mov ecx, eax
    if (ua == ub) goto loc_000209EF;  // 000209D6 jz 0x000209EF
    Push(c, c.edi);  // 000209D8 push edi
    c.esp = c.esp;  // 000209D9 lea esp, [esp]
loc_000209E0:
    c.edi = R32(c.ecx);  // 000209E0 mov edi, [ecx]
    W32(c.esi, c.edi);  // 000209E2 mov [esi], edi
    c.ecx = c.ecx + 0x4u;  // 000209E4 add ecx, 0x04
    c.esi = c.esi + 0x4u;  // 000209E7 add esi, 0x04
    if (c.ecx != c.eax) goto loc_000209E0;  // 000209EC jnz 0x000209E0
    c.edi = Pop(c);  // 000209EE pop edi
loc_000209EF:
    W32(c.edx + 0x8u, c.esi);  // 000209EF mov [edx+0x08], esi
loc_000209F2:
    c.eax = R32(c.edx + 0x4u);  // 000209F2 mov eax, [edx+0x04]
    c.ecx = c.esp + 0x4u;  // 000209F5 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 000209F9 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 000209FA mov ecx, [esp+0x10]
    Push(c, c.eax);  // 000209FE push eax
    CallAt(c, 0x00028C70, 0x00020A04);  // 000209FF call 0x00028C70
    c.esi = Pop(c);  // 00020A04 pop esi
    c.ecx = Pop(c);  // 00020A05 pop ecx
    return Ret(c, 0x4);  // 00020A06 ret 0x04
}

// std_tree_BuyNode29 (000213F0): a 0x2C-byte tree node allocated (Z_Malloc) and filled from its links and value (0x22560), inside an exception frame
void std_tree_BuyNode29(X86Context& c) {
    Push(c, c.ebp);  // 000213F0 push ebp
    c.ebp = c.esp;  // 000213F1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 000213F3 push 0xFFFFFFFF
    Push(c, 0x3726A0u);  // 000213F5 push 0x3726A0
    c.eax = R32(c.fs_base);  // 000213FA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00021400 push eax
    W32(c.fs_base, c.esp);  // 00021401 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00021408 sub esp, 0x0C
    Push(c, c.ebx);  // 0002140B push ebx
    Push(c, c.esi);  // 0002140C push esi
    Push(c, c.edi);  // 0002140D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0002140E mov [ebp-0x10], esp
    Push(c, 0x2Cu);  // 00021411 push 0x2C
    CallAt(c, 0x00042C10, 0x00021418);  // 00021413 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00021418 add esp, 0x04
    c.esi = c.eax;  // 0002141B mov esi, eax
    W32(c.ebp - 0x14u, c.esi);  // 0002141D mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 00021420 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 00021427 mov [ebp-0x18], esi
    if (c.esi != 0) {  // 0002142C jz 0x00021444
        c.eax = R32(c.ebp + 0x18u);  // 0002142E mov eax, [ebp+0x18]
        Push(c, c.eax);  // 00021431 push eax
        c.ecx = R32(c.ebp + 0x14u);  // 00021432 mov ecx, [ebp+0x14]
        Push(c, c.ecx);  // 00021435 push ecx
        c.edx = R32(c.ebp + 0x10u);  // 00021436 mov edx, [ebp+0x10]
        c.ecx = R32(c.ebp + 0xCu);  // 00021439 mov ecx, [ebp+0x0C]
        c.eax = R32(c.ebp + 0x8u);  // 0002143C mov eax, [ebp+0x08]
        CallAt(c, 0x00022560, 0x00021444);  // 0002143F call 0x00022560
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00021444 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = c.esi;  // 0002144B mov eax, esi
    c.ecx = R32(c.ebp - 0xCu);  // 0002144D mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00021450 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00021457 pop edi
    c.esi = Pop(c);  // 00021458 pop esi
    c.ebx = Pop(c);  // 00021459 pop ebx
    c.esp = c.ebp;  // 0002145A mov esp, ebp
    c.ebp = Pop(c);  // 0002145C pop ebp
    return Ret(c, 0x14);  // 0002145D ret 0x14
}

// std_set_string_BuyNode (00021F80): a 0x30-byte set<string> node allocated (Z_Malloc) and filled from its links and value (0x228B0), inside an exception frame
void std_set_string_BuyNode(X86Context& c) {
    Push(c, c.ebp);  // 00021F80 push ebp
    c.ebp = c.esp;  // 00021F81 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00021F83 push 0xFFFFFFFF
    Push(c, 0x372690u);  // 00021F85 push 0x372690
    c.eax = R32(c.fs_base);  // 00021F8A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00021F90 push eax
    W32(c.fs_base, c.esp);  // 00021F91 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00021F98 sub esp, 0x0C
    Push(c, c.ebx);  // 00021F9B push ebx
    Push(c, c.esi);  // 00021F9C push esi
    Push(c, c.edi);  // 00021F9D push edi
    W32(c.ebp - 0x10u, c.esp);  // 00021F9E mov [ebp-0x10], esp
    Push(c, 0x30u);  // 00021FA1 push 0x30
    CallAt(c, 0x00042C10, 0x00021FA8);  // 00021FA3 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00021FA8 add esp, 0x04
    c.esi = c.eax;  // 00021FAB mov esi, eax
    W32(c.ebp - 0x14u, c.esi);  // 00021FAD mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 00021FB0 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 00021FB7 mov [ebp-0x18], esi
    if (c.esi != 0) {  // 00021FBC jz 0x00021FD4
        c.eax = R32(c.ebp + 0x18u);  // 00021FBE mov eax, [ebp+0x18]
        Push(c, c.eax);  // 00021FC1 push eax
        c.ecx = R32(c.ebp + 0x14u);  // 00021FC2 mov ecx, [ebp+0x14]
        Push(c, c.ecx);  // 00021FC5 push ecx
        c.edx = R32(c.ebp + 0x10u);  // 00021FC6 mov edx, [ebp+0x10]
        c.ecx = R32(c.ebp + 0xCu);  // 00021FC9 mov ecx, [ebp+0x0C]
        c.eax = R32(c.ebp + 0x8u);  // 00021FCC mov eax, [ebp+0x08]
        CallAt(c, 0x000228B0, 0x00021FD4);  // 00021FCF call 0x000228B0
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00021FD4 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = c.esi;  // 00021FDB mov eax, esi
    c.ecx = R32(c.ebp - 0xCu);  // 00021FDD mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00021FE0 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00021FE7 pop edi
    c.esi = Pop(c);  // 00021FE8 pop esi
    c.ebx = Pop(c);  // 00021FE9 pop ebx
    c.esp = c.ebp;  // 00021FEA mov esp, ebp
    c.ebp = Pop(c);  // 00021FEC pop ebp
    return Ret(c, 0x14);  // 00021FED ret 0x14
}

// std_string_UninitializedFillN (00023480): n strings copy-constructed from one value into raw memory (0x23550), inside an exception frame
void std_string_UninitializedFillN(X86Context& c) {
    Push(c, c.ebp);  // 00023480 push ebp
    c.ebp = c.esp;  // 00023481 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00023483 push 0xFFFFFFFF
    Push(c, 0x372680u);  // 00023485 push 0x372680
    c.eax = R32(c.fs_base);  // 0002348A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00023490 push eax
    W32(c.fs_base, c.esp);  // 00023491 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00023498 sub esp, 0x08
    Push(c, c.ebx);  // 0002349B push ebx
    Push(c, c.esi);  // 0002349C push esi
    Push(c, c.edi);  // 0002349D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0002349E mov [ebp-0x10], esp
    c.ebx = c.ecx;  // 000234A1 mov ebx, ecx
    c.edi = R32(c.ebp + 0xCu);  // 000234A3 mov edi, [ebp+0x0C]
    c.esi = R32(c.ebp + 0x8u);  // 000234A6 mov esi, [ebp+0x08]
    W32(c.ebp - 0x14u, c.esi);  // 000234A9 mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 000234AC mov dword ptr [ebp-0x04], 0x00
loc_000234B3:
    if (int32_t(c.edi) != 0) {  // 000234B5 jbe 0x000234CB
        Push(c, c.ebx);  // 000234B7 push ebx
        c.ecx = c.esi;  // 000234B8 mov ecx, esi
        CallAt(c, 0x00023550, 0x000234BF);  // 000234BA call 0x00023550
        c.edi = c.edi - 1u;  // 000234BF dec edi
        W32(c.ebp + 0xCu, c.edi);  // 000234C0 mov [ebp+0x0C], edi
        c.esi = c.esi + 0x1Cu;  // 000234C3 add esi, 0x1C
        W32(c.ebp + 0x8u, c.esi);  // 000234C6 mov [ebp+0x08], esi
        goto loc_000234B3;  // 000234C9 jmp 0x000234B3
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 000234CB mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.ebp - 0xCu);  // 000234D2 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 000234D5 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 000234DC pop edi
    c.esi = Pop(c);  // 000234DD pop esi
    c.ebx = Pop(c);  // 000234DE pop ebx
    c.esp = c.ebp;  // 000234DF mov esp, ebp
    c.ebp = Pop(c);  // 000234E1 pop ebp
    return Ret(c);  // 000234E2 ret
}

// std_string_UninitializedCopy (000235B0): a range of strings copy-constructed into raw memory (0x23550), the end returned, inside an exception frame
void std_string_UninitializedCopy(X86Context& c) {
    Push(c, c.ebp);  // 000235B0 push ebp
    c.ebp = c.esp;  // 000235B1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 000235B3 push 0xFFFFFFFF
    Push(c, 0x3728E0u);  // 000235B5 push 0x3728E0
    c.eax = R32(c.fs_base);  // 000235BA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 000235C0 push eax
    W32(c.fs_base, c.esp);  // 000235C1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 000235C8 sub esp, 0x08
    Push(c, c.ebx);  // 000235CB push ebx
    Push(c, c.esi);  // 000235CC push esi
    Push(c, c.edi);  // 000235CD push edi
    W32(c.ebp - 0x10u, c.esp);  // 000235CE mov [ebp-0x10], esp
    c.edi = R32(c.ebp + 0xCu);  // 000235D1 mov edi, [ebp+0x0C]
    c.ebx = c.ecx;  // 000235D4 mov ebx, ecx
    c.esi = R32(c.ebp + 0x8u);  // 000235D6 mov esi, [ebp+0x08]
    W32(c.ebp - 0x14u, c.edi);  // 000235D9 mov [ebp-0x14], edi
    W32(c.ebp - 0x4u, 0x0u);  // 000235DC mov dword ptr [ebp-0x04], 0x00
loc_000235E3:
    if (c.esi != c.ebx) {  // 000235E5 jz 0x000235FD
        Push(c, c.esi);  // 000235E7 push esi
        c.ecx = c.edi;  // 000235E8 mov ecx, edi
        CallAt(c, 0x00023550, 0x000235EF);  // 000235EA call 0x00023550
        c.edi = c.edi + 0x1Cu;  // 000235EF add edi, 0x1C
        W32(c.ebp + 0xCu, c.edi);  // 000235F2 mov [ebp+0x0C], edi
        c.esi = c.esi + 0x1Cu;  // 000235F5 add esi, 0x1C
        W32(c.ebp + 0x8u, c.esi);  // 000235F8 mov [ebp+0x08], esi
        goto loc_000235E3;  // 000235FB jmp 0x000235E3
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 000235FD mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = c.edi;  // 00023604 mov eax, edi
    c.ecx = R32(c.ebp - 0xCu);  // 00023606 mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 00023609 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00023610 pop edi
    c.esi = Pop(c);  // 00023611 pop esi
    c.ebx = Pop(c);  // 00023612 pop ebx
    c.esp = c.ebp;  // 00023613 mov esp, ebp
    c.ebp = Pop(c);  // 00023615 pop ebp
    return Ret(c);  // 00023616 ret
}

// LiveMgr_DeletingDtor (0002BCE0): the Live manager's deleting destructor: its vtable set, its base destroyed (0x2248B0) and the object freed when asked
void LiveMgr_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0002BCE0 push esi
    c.esi = c.ecx;  // 0002BCE1 mov esi, ecx
    c.eax = c.esi;  // 0002BCE3 mov eax, esi
    W32(c.esi, 0x83C788u);  // 0002BCE5 mov dword ptr [esi], 0x83C788
    CallAt(c, 0x002248B0, 0x0002BCF0);  // 0002BCEB call 0x002248B0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0002BCF5 jz 0x0002BD00
        Push(c, c.esi);  // 0002BCF7 push esi
        CallAt(c, 0x000428D0, 0x0002BCFD);  // 0002BCF8 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0002BCFD add esp, 0x04
    }
    c.eax = c.esi;  // 0002BD00 mov eax, esi
    c.esi = Pop(c);  // 0002BD02 pop esi
    return Ret(c, 0x4);  // 0002BD03 ret 0x04
}

// Sys_DebugBreak (00042460): a debugger break (int3) when the debug-break flag 0x901AEC is set
void Sys_DebugBreak(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901AECu)));  // 00042460 mov al, byte ptr [0x00901AEC]
    if ((c.eax & 0xFF) != 0) {  // 00042467 jz 0x0004246A
        x86_trap(c, 0x42469, "int3");  // 00042469 int3
    }
    return Ret(c);  // 0004246A ret
}

// Heap_Valloc (00043EF0): valloc: the heap made ready (0x42F00) and a block aligned to the page size allocated (Heap_MallocAligned)
void Heap_Valloc(X86Context& c) {
    Push(c, c.esi);  // 00043EF0 push esi
    CallAt(c, 0x00042860, 0x00043EF6);  // 00043EF1 call 0x00042860
    c.esi = c.eax;  // 00043EF6 mov esi, eax
    if ((uint32_t(R8(c.esi)) & 0x1u) == 0) {  // 00043EFB jnz 0x00043F06
        Push(c, c.esi);  // 00043EFD push esi
        CallAt(c, 0x00042F00, 0x00043F03);  // 00043EFE call 0x00042F00
        c.esp = c.esp + 0x4u;  // 00043F03 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x8u);  // 00043F06 mov eax, [esp+0x08]
    c.ecx = R32(c.esi + 0x45Cu);  // 00043F0A mov ecx, [esi+0x45C]
    Push(c, c.eax);  // 00043F10 push eax
    Push(c, c.ecx);  // 00043F11 push ecx
    CallAt(c, 0x00043B70, 0x00043F17);  // 00043F12 call 0x00043B70
    c.esp = c.esp + 0x8u;  // 00043F17 add esp, 0x08
    c.esi = Pop(c);  // 00043F1A pop esi
    return Ret(c);  // 00043F1B ret
}

// Heap_Pvalloc (00043F20): pvalloc: the size rounded up to the page size and a page-aligned block allocated (Heap_MallocAligned)
void Heap_Pvalloc(X86Context& c) {
    Push(c, c.esi);  // 00043F20 push esi
    CallAt(c, 0x00042860, 0x00043F26);  // 00043F21 call 0x00042860
    c.esi = c.eax;  // 00043F26 mov esi, eax
    if ((uint32_t(R8(c.esi)) & 0x1u) == 0) {  // 00043F2B jnz 0x00043F36
        Push(c, c.esi);  // 00043F2D push esi
        CallAt(c, 0x00042F00, 0x00043F33);  // 00043F2E call 0x00042F00
        c.esp = c.esp + 0x4u;  // 00043F33 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x45Cu);  // 00043F36 mov eax, [esi+0x45C]
    c.ecx = R32(c.esp + 0x8u);  // 00043F3C mov ecx, [esp+0x08]
    c.edx = c.eax + c.ecx * 1 - 0x1u;  // 00043F40 lea edx, [eax+ecx*1-0x01]
    c.ecx = c.eax - 0x1u;  // 00043F44 lea ecx, [eax-0x01]
    c.ecx = ~c.ecx;  // 00043F47 not ecx
    c.edx = c.edx & c.ecx;  // 00043F49 and edx, ecx
    Push(c, c.edx);  // 00043F4B push edx
    Push(c, c.eax);  // 00043F4C push eax
    CallAt(c, 0x00043B70, 0x00043F52);  // 00043F4D call 0x00043B70
    c.esp = c.esp + 0x8u;  // 00043F52 add esp, 0x08
    c.esi = Pop(c);  // 00043F55 pop esi
    return Ret(c);  // 00043F56 ret
}

// Heap_IndependentCalloc (00043F60): independent_calloc: n cleared elements of one size allocated together (Heap_IndependentAlloc, option 3)
void Heap_IndependentCalloc(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00043F60 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00043F64 mov edx, [esp+0x04]
    Push(c, 0x3u);  // 00043F68 push 0x03
    c.ecx = c.esp + 0xCu;  // 00043F6A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00043F6E push ecx
    W32(c.esp + 0x10u, c.eax);  // 00043F6F mov [esp+0x10], eax
    c.eax = R32(c.esp + 0x14u);  // 00043F73 mov eax, [esp+0x14]
    Push(c, c.edx);  // 00043F77 push edx
    CallAt(c, 0x00043D30, 0x00043F7D);  // 00043F78 call 0x00043D30
    c.esp = c.esp + 0xCu;  // 00043F7D add esp, 0x0C
    return Ret(c);  // 00043F80 ret
}

// Heap_IndependentComalloc (00043F90): independent_comalloc: n elements of the given sizes allocated together (Heap_IndependentAlloc, option 0)
void Heap_IndependentComalloc(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00043F90 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 00043F94 mov ecx, [esp+0x04]
    Push(c, 0x0u);  // 00043F98 push 0x00
    Push(c, c.eax);  // 00043F9A push eax
    c.eax = R32(c.esp + 0x14u);  // 00043F9B mov eax, [esp+0x14]
    Push(c, c.ecx);  // 00043F9F push ecx
    CallAt(c, 0x00043D30, 0x00043FA5);  // 00043FA0 call 0x00043D30
    c.esp = c.esp + 0xCu;  // 00043FA5 add esp, 0x0C
    return Ret(c);  // 00043FA8 ret
}

// Mem_GetDebugPoolEnd (00044080): the debug pool's end, found once (0x43FB0) and kept at 0x901B00
void Mem_GetDebugPoolEnd(X86Context& c) {
    c.eax = R32(0x901B00u);  // 00044080 mov eax, [0x00901B00]
    if (c.eax == 0) {  // 00044087 jnz 0x00044093
        CallAt(c, 0x00043FB0, 0x0004408E);  // 00044089 call 0x00043FB0
        c.eax = R32(0x901B00u);  // 0004408E mov eax, [0x00901B00]
    }
    return Ret(c);  // 00044093 ret
}

// Mem_DebugPrintf (00044160): a heap debug message formatted (vsprintf) and written to the given file (fprintf) or the debugger (OutputDebugString)
void Mem_DebugPrintf(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00044160 mov ecx, [esp+0x08]
    c.esp = c.esp - 0x200u;  // 00044164 sub esp, 0x200
    c.eax = c.esp + 0x20Cu;  // 0004416A lea eax, [esp+0x20C]
    Push(c, c.eax);  // 00044171 push eax
    Push(c, c.ecx);  // 00044172 push ecx
    c.edx = c.esp + 0x8u;  // 00044173 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00044177 push edx
    CallAt(c, 0x001EEA95, 0x0004417D);  // 00044178 call 0x001EEA95
    c.eax = R32(c.esp + 0x210u);  // 0004417D mov eax, [esp+0x210]
    c.esp = c.esp + 0xCu;  // 00044184 add esp, 0x0C
    if (c.eax != 0) {  // 00044189 jz 0x000441A4
        c.ecx = c.esp;  // 0004418B lea ecx, [esp]
        Push(c, c.ecx);  // 0004418E push ecx
        Push(c, 0x82DDD4u);  // 0004418F push 0x82DDD4
        Push(c, c.eax);  // 00044194 push eax
        CallAt(c, 0x001F0B4A, 0x0004419A);  // 00044195 call 0x001F0B4A
        c.esp = c.esp + 0xCu;  // 0004419A add esp, 0x0C
        c.esp = c.esp + 0x200u;  // 0004419D add esp, 0x200
        return Ret(c);  // 000441A3 ret
    }
    c.edx = c.esp;  // 000441A4 lea edx, [esp]
    Push(c, c.edx);  // 000441A7 push edx
    CallAt(c, 0x001E7608, 0x000441AD);  // 000441A8 call 0x001E7608
    c.eax = 0u;  // 000441AD xor eax, eax
    c.esp = c.esp + 0x200u;  // 000441AF add esp, 0x200
    return Ret(c);  // 000441B5 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(000156F0) { decomp::std_vector_Xlen_2(ctx); }
DECOMP_FUNC(00016530) { decomp::ScrPathNode_SetAngles(ctx); }
DECOMP_FUNC(0001F1F0) { decomp::std_map_string_Subscript(ctx); }
DECOMP_FUNC(0001F2E0) { decomp::std_map_string_Find(ctx); }
DECOMP_FUNC(0001F370) { decomp::std_vector_string_PushBack(ctx); }
DECOMP_FUNC(0001F3F0) { decomp::std_vector_string_InsertOne(ctx); }
DECOMP_FUNC(0001F460) { decomp::std_set_string_Subscript(ctx); }
DECOMP_FUNC(0001F500) { decomp::std_set_string_Find(ctx); }
DECOMP_FUNC(0001FF50) { decomp::std_map_string_InsertHint(ctx); }
DECOMP_FUNC(00020670) { decomp::std_map_string_MakePair(ctx); }
DECOMP_FUNC(000209C0) { decomp::std_vector_ClearAndPush4(ctx); }
DECOMP_FUNC(000213F0) { decomp::std_tree_BuyNode29(ctx); }
DECOMP_FUNC(00021F80) { decomp::std_set_string_BuyNode(ctx); }
DECOMP_FUNC(00023480) { decomp::std_string_UninitializedFillN(ctx); }
DECOMP_FUNC(000235B0) { decomp::std_string_UninitializedCopy(ctx); }
DECOMP_FUNC(0002BCE0) { decomp::LiveMgr_DeletingDtor(ctx); }
DECOMP_FUNC(00042460) { decomp::Sys_DebugBreak(ctx); }
DECOMP_FUNC(00043EF0) { decomp::Heap_Valloc(ctx); }
DECOMP_FUNC(00043F20) { decomp::Heap_Pvalloc(ctx); }
DECOMP_FUNC(00043F60) { decomp::Heap_IndependentCalloc(ctx); }
DECOMP_FUNC(00043F90) { decomp::Heap_IndependentComalloc(ctx); }
DECOMP_FUNC(00044080) { decomp::Mem_GetDebugPoolEnd(ctx); }
DECOMP_FUNC(00044160) { decomp::Mem_DebugPrintf(ctx); }
