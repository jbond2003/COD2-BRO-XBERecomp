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
#include "decomp/decomp.h"

namespace decomp {
namespace {

uint32_t Raw(uint32_t fn, std::initializer_list<uint32_t> args, uint32_t ret) {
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

uint32_t R32(uint32_t a) { return kernel::R32(a); }
void W32(uint32_t a, uint32_t v) { kernel::W32(a, v); }
uint8_t R8(uint32_t a) { return kernel::G<uint8_t>(a); }
void W8(uint32_t a, uint8_t v) { kernel::G<uint8_t>(a) = v; }
uint32_t SetLow(uint32_t reg, uint8_t b) { return (reg & ~0xFFu) | b; }
uint32_t Sar(uint32_t v, int n) { return uint32_t(int32_t(v) >> n); }

constexpr uint32_t kZFree = 0x000428D0;        // Z_Free (cdecl)
constexpr uint32_t kAlignedAlloc = 0x00093950;  // Mem_AlignedAlloc (size, align, flags; cdecl)
constexpr uint32_t kAlignedFree = 0x000939B0;   // Mem_AlignedFree (cdecl)

// Rand_IntRange's tail (0x14370 falls into it): the new seed (eax) stored, its top 15 bits scaled into the range
// between ecx and edx (either way round)
void Rand_IntRangeTail(X86Context& c) {
    W32(0x008D5A70, c.eax);
    c.eax >>= 17;
    if (int32_t(c.ecx) <= int32_t(c.edx)) {
        c.edx -= c.ecx;
        c.eax *= c.edx;
        c.eax = Sar(c.eax, 15);
        c.eax += c.ecx;
    } else {
        c.ecx -= c.edx;
        c.eax *= c.ecx;
        c.eax = Sar(c.eax, 15);
        c.eax += c.edx;
    }
}

// EntBits_IterBegin: an iterator (esi) over the set eax {set, current word, word index 0, bit -1} stepped to the
// first set bit (EntBits_IterNext). Returns the iterator
void EntBits_IterBegin(X86Context& c) {
    W32(c.esi, c.eax);
    c.eax = R32(c.eax);
    c.edx = c.esi;
    W32(c.esi + 4, c.eax);
    W32(c.esi + 8, 0);
    W32(c.esi + 0x0C, 0xFFFFFFFFu);
    Raw(0x00014BD0, {}, 0x0001474C);
    c.eax = c.esi;
}

// a handle table's allocation (the table in eax, the handle written to ebx): the first free bit of its bit set found
// with a stack iterator, cleared, and the handle made from the slot's serial (+off, 8-byte slots) shifted over the
// index; no free bit calls the table's full handler first. Returns ebx
void HandleTable_Alloc(X86Context& c, uint32_t next, uint32_t next_ret, uint32_t full, uint32_t full_ret, uint32_t off,
                       int shift) {
    const uint32_t esp0 = c.esp, s = esp0 - 0x18;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32(esp0 - 0x14, c.esi);
    c.esi = c.eax;
    c.eax = R32(c.esi);
    W32(s, c.edi);
    c.esp = s;
    c.edx = s + 8;
    W32(s + 8, c.esi);
    W32(s + 0x0C, c.eax);
    W32(s + 0x10, 0);
    W32(s + 0x14, 0xFFFFFFFFu);
    Raw(next, {}, next_ret);
    c.edi = R32(s + 0x14);
    c.ecx = c.edi & 0x1F;
    c.edx = 1u << c.ecx;
    c.eax = Sar(c.edi, 5);
    c.ecx = R32(c.esi + c.eax * 4);
    c.edx = ~c.edx;
    c.ecx &= c.edx;
    W32(c.esi + c.eax * 4, c.ecx);
    if (c.edi == 0xFFFFFFFFu) Raw(full, {}, full_ret);
    c.esi = R32(c.esi + c.edi * 8 + off);
    c.esi <<= shift;
    c.esi |= c.edi;
    W32(c.ebx, c.esi);
    c.eax = c.ebx;
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}

// EntBits_Complement: the 42-word set at edx complemented into eax, through a stack copy (ecx left 0)
void EntBits_Complement(X86Context& c) {
    const uint32_t esp0 = c.esp, s = esp0 - 0xB0;
    W32(esp0 - 0xAC, c.esi);
    W32(s, c.edi);
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    c.ecx = 0x29;
    for (;;) {
        c.ecx--;
        c.esi = ~R32(c.edx + c.ecx * 4 + 4);
        W32(s + c.ecx * 4 + 0x0C, c.esi);
        if (int32_t(c.ecx) < 0) break;
    }
    c.ecx = 0x2A;
    c.esi = s + 8;
    c.edi = c.eax;
    for (; c.ecx != 0; c.ecx--, c.esi += 4, c.edi += 4) W32(c.edi, R32(c.esi));
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}

// the cod note decoder's skip loop (edi the decoder, ebx the read pointer's holder; ebx, esi, edi saved on the stack
// over the return address): for each of the track's channels (+4: first +0x24, count +0x28) whose bit is set in the
// mask (+0 -> +0x54), the read pointer moved on by the block size it points at. Pops the saved registers
void CodNote_SkipChannels(X86Context& c) {
    c.eax = R32(c.edi + 4);
    c.ecx = R32(c.eax + 0x28);
    c.esi = 0;
    if (int32_t(c.ecx) > 0) {
        W32(c.esp - 4, c.ebp);
        do {
            c.ecx = R32(c.eax + 0x24);
            c.ecx += c.esi;
            c.eax = c.ecx;
            c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0;
            c.edx &= 0x1F;
            c.eax += c.edx;
            c.edx = R32(c.edi);
            c.edx = R32(c.edx + 0x54);
            c.ecx &= 0x1F;
            c.ebp = 1u << c.ecx;
            c.eax = Sar(c.eax, 5);
            if (R32(c.edx + c.eax * 4) & c.ebp) {
                c.eax = R32(c.ebx);
                c.ecx = R32(c.eax);
                c.ecx += c.eax;
                W32(c.ebx, c.ecx);
            }
            c.eax = R32(c.edi + 4);
            c.ecx = R32(c.eax + 0x28);
            c.esi++;
        } while (int32_t(c.esi) < int32_t(c.ecx));
        c.ebp = R32(c.esp - 4);
    }
    c.edi = R32(c.esp);
    c.esi = R32(c.esp + 4);
    c.ebx = R32(c.esp + 8);
    c.esp += 12;
}

// NAL_CodNote_DecodeBlock (decoder, 4 more; ret 0x14): the read pointer (+0x0c) aligned to 4, then the skip loop
void NAL_CodNote_DecodeBlock(X86Context& c) {
    const uint32_t esp0 = c.esp;
    W32(esp0 - 4, c.ebx);
    W32(esp0 - 8, c.esi);
    W32(esp0 - 0x0C, c.edi);
    c.esp = esp0 - 0x0C;
    c.edi = R32(esp0 + 4);
    c.ebx = R32(c.edi + 0x0C);
    c.eax = R32(c.ebx);
    c.eax += 3;
    c.eax &= 0xFFFFFFFCu;
    W32(c.ebx, c.eax);
    CodNote_SkipChannels(c);
}

// NAL_CodNote_SkipBlock (decoder, _, _, _, channel table; ret 0x14): as the decode, a channel's index read through the
// table entry test the game makes (both ways give the same index)
void NAL_CodNote_SkipBlock(X86Context& c) {
    const uint32_t esp0 = c.esp;
    W32(esp0 - 4, c.ebx);
    W32(esp0 - 8, c.esi);
    c.esi = R32(esp0 + 4);
    c.ebx = R32(c.esi + 0x0C);
    c.eax = R32(c.ebx);
    c.eax += 3;
    c.eax &= 0xFFFFFFFCu;
    W32(c.ebx, c.eax);
    c.eax = R32(c.esi + 4);
    c.ecx = R32(c.eax + 0x28);
    W32(esp0 - 0x0C, c.edi);
    c.edi = 0;
    if (int32_t(c.ecx) > 0) {
        W32(esp0 - 0x10, c.ebp);
        do {
            c.ecx = R32(c.eax + 0x24);
            c.edx = R32(esp0 + 0x14);
            c.ecx += c.edi;
            const bool neg = int32_t(R32(c.edx + c.ecx * 4)) < 0;
            c.ebp = 1;
            if (!neg) {
                c.eax = R32(c.esi + 4);
                c.ecx = R32(c.eax + 0x24);
                c.ecx += c.edi;
            }
            c.eax = c.ecx;
            c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0;
            c.edx &= 0x1F;
            c.eax += c.edx;
            c.edx = R32(c.esi);
            c.edx = R32(c.edx + 0x54);
            c.ecx &= 0x1F;
            c.ebp <<= c.ecx;
            c.eax = Sar(c.eax, 5);
            if (R32(c.edx + c.eax * 4) & c.ebp) {
                c.eax = R32(c.ebx);
                c.ecx = R32(c.eax);
                c.ecx += c.eax;
                W32(c.ebx, c.ecx);
            }
            c.eax = R32(c.esi + 4);
            c.ecx = R32(c.eax + 0x28);
            c.edi++;
        } while (int32_t(c.edi) < int32_t(c.ecx));
        c.ebp = R32(esp0 - 0x10);
    }
    c.edi = R32(esp0 - 0x0C);
    c.esi = R32(esp0 - 8);
    c.ebx = R32(esp0 - 4);
    c.esp = esp0;
}

// String_HashNoCase (eax the string): rotate-left-5 xor hash of its characters, upper case ones folded to lower case
// (the C library's isupper/tolower)
void String_HashNoCase(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32(esp0 - 4, c.esi);
    c.esi = c.eax;
    c.eax = SetLow(c.eax, R8(c.esi));
    W32(esp0 - 8, c.edi);
    c.edi = 0;
    c.esp = esp0 - 8;
    if (c.eax & 0xFF) {
        do {
            c.eax = R8(c.esi);
            Raw(0x001EEF49, {c.eax}, 0x00024459);
            if (c.eax != 0) {
                c.ecx = R8(c.esi);
                Raw(0x001EED48, {c.ecx}, 0x00024469);
            } else {
                c.eax = SetLow(c.eax, R8(c.esi));
            }
            c.edx = c.edi >> 27;
            c.edi <<= 5;
            c.edx |= c.edi;
            c.eax &= 0xFF;
            c.edx ^= c.eax;
            c.eax = SetLow(c.eax, R8(c.esi + 1));
            c.esi++;
            c.edi = c.edx;
        } while (c.eax & 0xFF);
    }
    c.eax = c.edi;
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0;
}

// NameTable_Find (ebx the table {count, 8-byte entries kept as a binary heap by name}; the key's holder; ret 4): the
// entry's value (+4) whose name compares equal (0x1f1443), walking left or right by the compare; stops at the end or
// at an empty (all zero) entry. Returns 0 when not found
void NameTable_Find(X86Context& c) {
    const uint32_t esp0 = c.esp, s = esp0 - 0x0C;
    const uint32_t ebp0 = c.ebp, esi0 = c.esi, edi0 = c.edi;
    c.eax = R32(c.ebx);
    W32(esp0 - 4, c.ebp);
    W32(esp0 - 8, c.esi);
    c.ebp = 0;
    W32(s, c.edi);
    c.esp = s;
    if (c.eax != 0) {
        for (;;) {
            c.eax = R32(c.ebx + 4);
            c.edi = R32(s + 0x10);
            c.ecx = R32(c.edi);
            c.esi = c.ebp * 8;
            c.eax += c.esi;
            c.eax = R32(c.eax);
            Raw(0x001F1443, {c.eax, c.ecx}, 0x000249CB);
            if (c.eax == 0) {
                c.ecx = R32(c.ebx + 4);
                c.edi = edi0, c.esi = esi0;
                c.eax = c.ecx + c.ebp * 8 + 4;
                c.ebp = ebp0;
                c.esp = esp0 + 8;
                return;
            }
            c.eax = R32(c.ebx + 4);
            c.edi = R32(c.edi);
            c.ecx = R32(c.eax + c.esi);
            c.eax += c.esi;
            Raw(0x001F1443, {c.ecx, c.edi}, 0x000249E3);
            if (int32_t(c.eax) < 0) c.ebp = c.ebp + c.ebp + 2;
            else c.ebp = c.ebp + c.ebp + 1;
            if (c.ebp >= R32(c.ebx)) break;
            c.edx = R32(c.ebx + 4);
            c.esi = c.edx + c.ebp * 8;
            Raw(0x00055A60, {8}, 0x00024A05);
            c.edi = c.eax;
            c.ecx = 2;
            c.eax = 0;
            bool equal;
            do {
                equal = R32(c.esi) == R32(c.edi);
                c.esi += 4, c.edi += 4;
                c.ecx--;
            } while (c.ecx != 0 && equal);
            if (equal) break;
            if (c.ebp >= R32(c.ebx)) break;
        }
    }
    c.edi = edi0, c.esi = esi0;
    c.eax = 0;
    c.ebp = ebp0;
    c.esp = esp0 + 8;
}

// SlotTable_Release (ecx the table, the slot; ret 4): the object in the slot (+4 on) released through its own
// virtual (+8) and the slot cleared
void SlotTable_Release(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const uint32_t esi0 = c.esi, edi0 = c.edi;
    W32(esp0 - 4, c.esi);
    W32(esp0 - 8, c.edi);
    c.esp = esp0 - 8;
    c.edi = R32(esp0 + 4);
    c.esi = c.ecx;
    c.eax = R32(c.esi + c.edi * 4 + 4);
    if (c.eax != 0) {
        c.edx = R32(c.esi);
        Raw(R32(c.edx + 8), {c.eax}, 0x00025216);
        W32(c.esi + c.edi * 4 + 4, 0);
    }
    c.edi = edi0, c.esi = esi0;
    c.esp = esp0 + 8;
}

// a deleting destructor (ecx this, flags; ret 4): its base vtable (0x7f48c4) put back and, with flag 1, the object
// given back to its pool (0x95f574). Returns this
void PoolObject_DeletingDtor(X86Context& c) {
    const uint32_t esp0 = c.esp;
    const bool del = R8(esp0 + 4) & 1;
    W32(esp0 - 4, c.esi);
    c.esi = c.ecx;
    W32(c.esi, 0x007F48C4);
    c.esp = esp0 - 4;
    if (del) {
        c.ecx = R32(0x0095F574);
        Raw(0x00044910, {c.esi}, 0x0002845C);
    }
    c.eax = c.esi;
    c.esi = R32(esp0 - 4);
    c.esp = esp0 + 8;
}

// PtrVector_Push (esi the vector {data, capacity, size}; the value's holder; ret 4): grown when full (to size + 1
// up to 3, else size + 4; a new zeroed block 0x28530, the old copied and freed), then the value appended
void PtrVector_Push(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(c.esi + 8);
    if (!(int32_t(c.eax) < int32_t(R32(c.esi + 4)))) {
        W32(esp0 - 4, c.ebx);
        W32(esp0 - 8, c.edi);
        c.esp = esp0 - 8;
        c.ebx = c.eax + 4;
        if (int32_t(c.eax) <= 3) c.ebx = c.eax + 1;
        c.eax++;
        const uint32_t n = c.eax;
        c.eax = c.ebx;
        Raw(0x00028530, {n}, 0x0002810E);
        c.ecx = R32(c.esi + 8);
        c.edi = c.eax;
        c.eax = 0;
        if (int32_t(c.ecx) > 0) {
            do {
                c.ecx = R32(c.esi);
                c.edx = R32(c.ecx + c.eax * 4);
                W32(c.edi + c.eax * 4, c.edx);
                c.ecx = R32(c.esi + 8);
                c.eax++;
            } while (int32_t(c.eax) < int32_t(c.ecx));
        }
        c.eax = R32(c.esi);
        if (c.eax != 0) {
            Raw(kAlignedFree, {c.eax}, 0x0002813C);
            W32(c.esi, 0);
        }
        W32(c.esi, c.edi);
        c.edi = R32(esp0 - 8);
        W32(c.esi + 4, c.ebx);
        c.ebx = R32(esp0 - 4);
    }
    c.eax = R32(c.esi + 8);
    c.edx = R32(esp0 + 4);
    c.edx = R32(c.edx);
    c.ecx = R32(c.esi);
    W32(c.ecx + c.eax * 4, c.edx);
    W32(c.esi + 8, R32(c.esi + 8) + 1);
    c.esp = esp0 + 8;
}

// PtrVector_Resize (edi the vector, the new size; ret 4): within the capacity, new entries cleared; beyond it a new
// zeroed block of exactly that size (Mem_AlignedAlloc), the old entries copied and the old block freed
void PtrVector_Resize(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(c.edi + 4);
    W32(esp0 - 4, c.ebp);
    c.ebp = R32(esp0 + 4);
    if (int32_t(c.ebp) <= int32_t(c.eax)) {
        c.eax = R32(c.edi + 8);
        if (int32_t(c.ebp) > int32_t(c.eax)) {
            c.ecx = R32(c.edi);
            c.eax = c.ecx + c.eax * 4;
            c.ecx = c.ecx + c.ebp * 4;
            if (c.eax != c.ecx) {
                do {
                    if (c.eax != 0) W32(c.eax, 0);
                    c.eax += 4;
                } while (c.eax != c.ecx);
                W32(c.edi + 8, c.ebp);
                c.ebp = R32(esp0 - 4);
                c.esp = esp0 + 8;
                return;
            }
        }
    } else {
        W32(esp0 - 8, c.ebx);
        W32(esp0 - 0x0C, c.esi);
        c.esp = esp0 - 0x0C;
        c.ebx = c.ebp * 4;
        Raw(kAlignedAlloc, {c.ebx, 4, 0}, 0x000284C2);
        c.esi = c.eax;
        c.ecx = c.ebx + c.esi;
        if (c.esi != c.ecx) {
            do {
                if (c.eax != 0) W32(c.eax, 0);
                c.eax += 4;
            } while (c.eax != c.ecx);
        }
        c.ecx = R32(c.edi + 8);
        c.eax = 0;
        if (int32_t(c.ecx) > 0) {
            do {
                c.ecx = R32(c.edi);
                c.edx = R32(c.ecx + c.eax * 4);
                W32(c.esi + c.eax * 4, c.edx);
                c.ecx = R32(c.edi + 8);
                c.eax++;
            } while (int32_t(c.eax) < int32_t(c.ecx));
        }
        c.eax = R32(c.edi);
        if (c.eax != 0) {
            Raw(kAlignedFree, {c.eax}, 0x0002850C);
            W32(c.edi, 0);
        }
        W32(c.edi, c.esi);
        c.esi = R32(esp0 - 0x0C);
        W32(c.edi + 4, c.ebp);
        c.ebx = R32(esp0 - 8);
    }
    W32(c.edi + 8, c.ebp);
    c.ebp = R32(esp0 - 4);
    c.esp = esp0 + 8;
}

// std_vector_Resize (edx the vector {_, first, last, end}, ecx the new size, the fill value's holder at the argument;
// ret 4): grown by inserting copies of the value at the end (0x28c70), or shrunk by erasing the tail (0x15790)
void std_vector_Resize(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = R32(c.edx + 4);
    W32(esp0 - 4, c.esi);
    W32(esp0 - 8, c.edi);
    c.esp = esp0 - 8;
    if (c.eax == 0) c.esi = 0;
    else c.esi = Sar(R32(c.edx + 8) - c.eax, 2);
    if (c.esi < c.ecx) {
        if (c.eax == 0) {
            c.eax = R32(c.edx + 8);
            c.edi = esp0 + 4;
            c.esi = 0;
            c.ecx -= c.esi;
            Raw(0x00028C70, {c.eax, c.edi}, 0x00028A7F);
        } else {
            c.esi = R32(c.edx + 8);
            c.esi -= c.eax;
            c.eax = R32(c.edx + 8);
            c.edi = esp0 + 4;
            c.esi = Sar(c.esi, 2);
            c.ecx -= c.esi;
            Raw(0x00028C70, {c.eax, c.edi}, 0x00028A9C);
        }
    } else if (c.eax != 0) {
        c.edi = R32(c.edx + 8);
        c.esi = c.edi;
        c.esi -= c.eax;
        c.esi = Sar(c.esi, 2);
        if (c.ecx < c.esi) {
            W32(esp0 - 0x0C, c.ebx);
            c.esp = esp0 - 0x0C;
            c.eax = c.eax + c.ecx * 4;
            const uint32_t first = c.eax;
            c.eax = esp0 + 4;
            c.ebx = c.edx;
            Raw(0x00015790, {first, c.edi}, 0x00028AC4);
            c.ebx = R32(esp0 - 0x0C);
            c.esp = esp0 - 8;
        }
    }
    c.edi = R32(esp0 - 8);
    c.esi = R32(esp0 - 4);
    c.esp = esp0 + 8;
}

// a small object's constructor (ecx this): vtable 0x83c8c0, a 3-word and an 8-word block cleared, a flag cleared, mode
// 2, two words and eight bytes cleared. Returns this (ecx past the bytes, edx 0)
void SmallObject_Construct(X86Context& c) {
    const uint32_t esp0 = c.esp;
    c.eax = c.ecx;
    c.ecx = c.eax + 4;
    W32(esp0 - 4, c.ebx);
    W32(esp0 - 8, c.esi);
    for (uint32_t i = 0; i < 3; i++) W32(c.ecx + i * 4, 0);
    c.edx = c.eax + 0x10;
    W32(esp0 - 0x0C, c.edi);
    for (uint32_t i = 0; i < 8; i++) W32(c.edx + i * 4, 0);
    W32(c.eax, 0x0083C8C0);
    for (uint32_t i = 0; i < 3; i++) W32(c.ecx + i * 4, 0);
    for (uint32_t i = 0; i < 8; i++) W32(c.edx + i * 4, 0);
    c.ecx = 0;
    W8(c.eax + 0x30, 0);
    W32(c.eax + 0x34, 2);
    W32(c.eax + 0x3C, 0);
    W32(c.eax + 0x38, 0);
    c.ecx = c.eax + 0x44;
    c.edx = 4;
    do {
        W8(c.ecx - 4, 0);
        W8(c.ecx, 0);
        c.ecx++;
        c.edx--;
    } while (c.edx != 0);
}

// std_map_Erase (ecx the tree, the node; ret 4): a subtree freed, right side by recursion and down the left; each
// node's value destroyed (0x1f810, esi the value at +0x0c) and the node given to Z_Free. Nodes' head byte at +0x65
void std_map_Erase65(X86Context& c) {
    const uint32_t esp0 = c.esp;
    W32(esp0 - 4, c.ebx);
    c.ebx = R32(esp0 + 4);
    c.eax = SetLow(c.eax, R8(c.ebx + 0x65));
    W32(esp0 - 8, c.ebp);
    W32(esp0 - 0x0C, c.edi);
    c.ebp = c.ecx;
    c.edi = c.ebx;
    c.esp = esp0 - 0x0C;
    if (!(c.eax & 0xFF)) {
        W32(esp0 - 0x10, c.esi);
        c.esp = esp0 - 0x10;
        do {
            c.eax = R32(c.edi + 8);
            c.ecx = c.ebp;
            Raw(0x000200D0, {c.eax}, 0x000200EE);
            c.edi = R32(c.edi);
            c.esi = c.ebx + 0x0C;
            Raw(0x0001F810, {}, 0x000200F8);
            Raw(kZFree, {c.ebx}, 0x000200FE);
            c.eax = SetLow(c.eax, R8(c.edi + 0x65));
            c.ebx = c.edi;
        } while (!(c.eax & 0xFF));
        c.esi = R32(esp0 - 0x10);
    }
    c.edi = R32(esp0 - 0x0C);
    c.ebp = R32(esp0 - 8);
    c.ebx = R32(esp0 - 4);
    c.esp = esp0 + 8;
}

// std_set_string_Erase (ecx the tree, the node; ret 4): as above for nodes holding a std::string (+0x0c: text +0x10,
// size +0x20, capacity +0x24; its own buffer freed from capacity 16), head byte at +0x2d
void std_set_string_Erase(X86Context& c) {
    const uint32_t esp0 = c.esp;
    W32(esp0 - 4, c.ebx);
    W32(esp0 - 8, c.ebp);
    W32(esp0 - 0x0C, c.esi);
    c.esi = R32(esp0 + 4);
    c.eax = SetLow(c.eax, R8(c.esi + 0x2D));
    c.ebx = 0;
    W32(esp0 - 0x10, c.edi);
    c.esp = esp0 - 0x10;
    c.ebp = c.ecx;
    c.edi = c.esi;
    if ((c.eax & 0xFF) == 0) {
        do {
            c.eax = R32(c.edi + 8);
            c.ecx = c.ebp;
            Raw(0x00020610, {c.eax}, 0x00020630);
            const bool own = R32(c.esi + 0x24) >= 0x10;
            c.edi = R32(c.edi);
            if (own) {
                c.ecx = R32(c.esi + 0x10);
                Raw(kZFree, {c.ecx}, 0x00020641);
            }
            W32(c.esi + 0x24, 0x0F);
            W32(c.esi + 0x20, c.ebx);
            W8(c.esi + 0x10, uint8_t(c.ebx));
            Raw(kZFree, {c.esi}, 0x00020657);
            c.eax = SetLow(c.eax, R8(c.edi + 0x2D));
            c.esi = c.edi;
        } while ((c.eax & 0xFF) == (c.ebx & 0xFF));
    }
    c.edi = R32(esp0 - 0x10);
    c.esi = R32(esp0 - 0x0C);
    c.ebp = R32(esp0 - 8);
    c.ebx = R32(esp0 - 4);
    c.esp = esp0 + 8;
}

// a copy helper's tail (esi count, edi destination, ecx the source; ret 4): 0x1b810 (edi, esi, ecx, ecx) and the end
// of the destination returned
void CopyN_Ret(X86Context& c) {
    const uint32_t esp0 = c.esp;
    W32(esp0 - 4, c.ecx);
    c.esp = esp0 - 4;
    c.eax = R32(esp0 - 4);
    Raw(0x0001B810, {c.edi, c.esi, c.eax}, 0x00028EDC);
    c.eax = c.edi + c.esi * 4;
    c.esp = esp0 + 8;
}

}  // namespace
}  // namespace decomp

// the seed in eax, the bounds in ecx and edx
DECOMP_FUNC(00014388) {
    decomp::Rand_IntRangeTail(ctx);
    decomp::ReturnCdecl(ctx);
}
// the iterator in esi, the set in eax
DECOMP_FUNC(00014730) {
    decomp::EntBits_IterBegin(ctx);
    decomp::ReturnCdecl(ctx);
}
// HandleTable256_Alloc: the table in eax, the handle's place in ebx
DECOMP_FUNC(000147E0) {
    decomp::HandleTable_Alloc(ctx, 0x000152B0, 0x0001480A, 0x00014DD0, 0x00014833, 0x24, 8);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0001EE70) {
    decomp::HandleTable_Alloc(ctx, 0x00021480, 0x0001EE9A, 0x0001FA20, 0x0001EEC3, 0x44, 12);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00027F30) {
    decomp::HandleTable_Alloc(ctx, 0x00014BD0, 0x00027F5A, 0x000299C0, 0x00027F83, 0xAC, 12);
    decomp::ReturnCdecl(ctx);
}
// the destination in eax, the source in edx
DECOMP_FUNC(00014CA0) {
    decomp::EntBits_Complement(ctx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00022AC0) {
    decomp::NAL_CodNote_DecodeBlock(ctx);
    ctx.esp += 4 + 0x14;
}
// entered from 0x22ac0's fall through: edi, ebx and the three saved registers on the stack
DECOMP_FUNC(00022AD4) {
    decomp::CodNote_SkipChannels(ctx);
    ctx.esp += 4 + 0x14;
}
DECOMP_FUNC(00022B20) {
    decomp::NAL_CodNote_SkipBlock(ctx);
    ctx.esp += 4 + 0x14;
}
// the string in eax
DECOMP_FUNC(00024440) {
    decomp::String_HashNoCase(ctx);
    decomp::ReturnCdecl(ctx);
}
// the table in ebx
DECOMP_FUNC(000249A0) {
    decomp::NameTable_Find(ctx);
}
DECOMP_FUNC(00025200) {
    decomp::SlotTable_Release(ctx);
}
DECOMP_FUNC(00028440) {
    decomp::PoolObject_DeletingDtor(ctx);
}
// the vector in esi
DECOMP_FUNC(000280F0) {
    decomp::PtrVector_Push(ctx);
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
// edi, esi and ecx as the caller leaves them
DECOMP_FUNC(00028ED0) {
    decomp::CopyN_Ret(ctx);
}
