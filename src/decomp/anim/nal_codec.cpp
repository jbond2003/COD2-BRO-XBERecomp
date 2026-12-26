// anim / nal_codec: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/regs.h"
#include "decomp/decomp.h"
#include <vector>
#undef NAL_SKIP_CACHED
#undef NAL_SKIP_BLOCK
#undef NAL_DECODE_BLOCK
#undef NAL_DECODE_FRAMES
#undef NAL_ENTROPY_DECODE_BLOCK
#undef NAL_ENTROPY_RAW

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

}  // namespace

// first in eax, last in edi, the source in ebx
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// the strings (0x1c bytes) from first (eax) up to last (edi) each assigned from source (ebx); eax as the last
// assignment leaves it
static void AnimStrings_FillFrom(X86Context& c) {
    Push(c, c.esi);  // 000232D0 push esi
    c.esi = c.eax;  // 000232D1 mov esi, eax
    if (c.esi == c.edi) goto loc_000232EA;  // 000232D5 jz 0x000232EA
loc_000232D7:
    Push(c, 0xFFFFFFFFu);  // 000232D7 push 0xFFFFFFFF
    Push(c, 0x0u);  // 000232D9 push 0x00
    Push(c, c.ebx);  // 000232DB push ebx
    c.ecx = c.esi;  // 000232DC mov ecx, esi
    CallAt(c, 0x00014CE0, 0x000232E3);  // 000232DE call 0x00014CE0
    c.esi = c.esi + 0x1Cu;  // 000232E3 add esi, 0x1C
    if (c.esi != c.edi) goto loc_000232D7;  // 000232E8 jnz 0x000232D7
loc_000232EA:
    c.esi = Pop(c);  // 000232EA pop esi
    return Ret(c);  // 000232EB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000232D0) { decomp::exact::AnimStrings_FillFrom(ctx); }

// first in ebx, last in eax, the destination's end in ecx; the new start in eax
namespace decomp::exact {
// copies the strings (0x1c bytes) of [first (ebx), last (eax)) backward to end at dest (ecx); the new start in eax
static void AnimStrings_CopyBackward(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000232F0 push esi
    c.esi = c.eax;  // 000232F1 mov esi, eax
    ua = c.ebx; ub = c.esi;
    Push(c, c.edi);  // 000232F5 push edi
    c.edi = c.ecx;  // 000232F6 mov edi, ecx
    if (ua == ub) goto loc_00023316;  // 000232F8 jz 0x00023316
    c.ebx = c.ebx;  // 000232FA lea ebx, [ebx]
loc_00023300:
    Push(c, 0xFFFFFFFFu);  // 00023300 push 0xFFFFFFFF
    Push(c, 0x0u);  // 00023302 push 0x00
    c.esi = c.esi - 0x1Cu;  // 00023304 sub esi, 0x1C
    c.edi = c.edi - 0x1Cu;  // 00023307 sub edi, 0x1C
    Push(c, c.esi);  // 0002330A push esi
    c.ecx = c.edi;  // 0002330B mov ecx, edi
    CallAt(c, 0x00014CE0, 0x00023312);  // 0002330D call 0x00014CE0
    if (c.esi != c.ebx) goto loc_00023300;  // 00023314 jnz 0x00023300
loc_00023316:
    c.eax = c.edi;  // 00023316 mov eax, edi
    c.edi = Pop(c);  // 00023318 pop edi
    c.esi = Pop(c);  // 00023319 pop esi
    return Ret(c);  // 0002331A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(000232F0) { decomp::exact::AnimStrings_CopyBackward(ctx); }

// the loader and three more arguments popped by the callee
namespace decomp::exact {
// fixes up the stored offsets a loader (the argument: +0 the owner with its bit set at +0x54, +4 the block with
// its first bit +0x24 and count +0x28, +0xc the cursor) reaches: the cursor 4-aligned, then for each of the
// block's bits that is set the cursor follows its stored offset; eax ends at the block
static void AnimLoader_SkipOffsets(X86Context& c) {
    Push(c, c.ebx);  // 00022A00 push ebx
    Push(c, c.esi);  // 00022A01 push esi
    Push(c, c.edi);  // 00022A02 push edi
    c.edi = R32(c.esp + 0x10u);  // 00022A03 mov edi, [esp+0x10]
    c.ebx = R32(c.edi + 0xCu);  // 00022A07 mov ebx, [edi+0x0C]
    c.eax = R32(c.ebx);  // 00022A0A mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 00022A0C add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00022A0F and eax, 0xFFFFFFFC
    W32(c.ebx, c.eax);  // 00022A12 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 00022A14 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00022A17 mov ecx, [eax+0x28]
    c.esi = 0u;  // 00022A1A xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_00022A59;  // 00022A1E jle 0x00022A59
    Push(c, c.ebp);  // 00022A20 push ebp
loc_00022A21:
    c.ecx = R32(c.eax + 0x24u);  // 00022A21 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 00022A24 add ecx, esi
    c.eax = c.ecx;  // 00022A26 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00022A28 cdq
    c.edx = c.edx & 0x1Fu;  // 00022A29 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00022A2C add eax, edx
    c.edx = R32(c.edi);  // 00022A2E mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 00022A30 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00022A33 and ecx, 0x1F
    c.ebp = 0x1u;  // 00022A36 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00022A3B shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00022A3D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00022A43 jz 0x00022A4D
        c.eax = R32(c.ebx);  // 00022A45 mov eax, [ebx]
        c.ecx = R32(c.eax);  // 00022A47 mov ecx, [eax]
        c.ecx = c.ecx + c.eax;  // 00022A49 add ecx, eax
        W32(c.ebx, c.ecx);  // 00022A4B mov [ebx], ecx
    }
    c.eax = R32(c.edi + 0x4u);  // 00022A4D mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00022A50 mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 00022A53 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00022A21;  // 00022A56 jl 0x00022A21
    c.ebp = Pop(c);  // 00022A58 pop ebp
loc_00022A59:
    c.edi = Pop(c);  // 00022A59 pop edi
    c.esi = Pop(c);  // 00022A5A pop esi
    c.ebx = Pop(c);  // 00022A5B pop ebx
    return Ret(c, 0x10);  // 00022A5C ret 0x10
}
}  // namespace decomp::exact
DECOMP_FUNC(00022A00) { decomp::exact::AnimLoader_SkipOffsets(ctx); }

// the loader and six more arguments popped by the callee
namespace decomp::exact {
static void AnimLoader_SkipOffsets_00022A60(X86Context& c) {
    Push(c, c.ebx);  // 00022A60 push ebx
    Push(c, c.esi);  // 00022A61 push esi
    Push(c, c.edi);  // 00022A62 push edi
    c.edi = R32(c.esp + 0x10u);  // 00022A63 mov edi, [esp+0x10]
    c.ebx = R32(c.edi + 0xCu);  // 00022A67 mov ebx, [edi+0x0C]
    c.eax = R32(c.ebx);  // 00022A6A mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 00022A6C add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00022A6F and eax, 0xFFFFFFFC
    W32(c.ebx, c.eax);  // 00022A72 mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 00022A74 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00022A77 mov ecx, [eax+0x28]
    c.esi = 0u;  // 00022A7A xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_00022AB9;  // 00022A7E jle 0x00022AB9
    Push(c, c.ebp);  // 00022A80 push ebp
loc_00022A81:
    c.ecx = R32(c.eax + 0x24u);  // 00022A81 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 00022A84 add ecx, esi
    c.eax = c.ecx;  // 00022A86 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00022A88 cdq
    c.edx = c.edx & 0x1Fu;  // 00022A89 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00022A8C add eax, edx
    c.edx = R32(c.edi);  // 00022A8E mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 00022A90 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00022A93 and ecx, 0x1F
    c.ebp = 0x1u;  // 00022A96 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00022A9B shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00022A9D sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00022AA3 jz 0x00022AAD
        c.eax = R32(c.ebx);  // 00022AA5 mov eax, [ebx]
        c.ecx = R32(c.eax);  // 00022AA7 mov ecx, [eax]
        c.ecx = c.ecx + c.eax;  // 00022AA9 add ecx, eax
        W32(c.ebx, c.ecx);  // 00022AAB mov [ebx], ecx
    }
    c.eax = R32(c.edi + 0x4u);  // 00022AAD mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00022AB0 mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 00022AB3 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00022A81;  // 00022AB6 jl 0x00022A81
    c.ebp = Pop(c);  // 00022AB8 pop ebp
loc_00022AB9:
    c.edi = Pop(c);  // 00022AB9 pop edi
    c.esi = Pop(c);  // 00022ABA pop esi
    c.ebx = Pop(c);  // 00022ABB pop ebx
    return Ret(c, 0x1C);  // 00022ABC ret 0x1C
}
}  // namespace decomp::exact
DECOMP_FUNC(00022A60) { decomp::exact::AnimLoader_SkipOffsets_00022A60(ctx); }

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
uint32_t Sar(uint32_t v, int n) { return uint32_t(int32_t(v) >> n); }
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
}  // namespace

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
namespace decomp::exact {
static void HandleTable_Alloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0001EE70 sub esp, 0x10
    Push(c, c.esi);  // 0001EE73 push esi
    c.esi = c.eax;  // 0001EE74 mov esi, eax
    c.eax = R32(c.esi);  // 0001EE76 mov eax, [esi]
    Push(c, c.edi);  // 0001EE78 push edi
    c.edx = c.esp + 0x8u;  // 0001EE79 lea edx, [esp+0x08]
    W32(c.esp + 0x8u, c.esi);  // 0001EE7D mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.eax);  // 0001EE81 mov [esp+0x0C], eax
    W32(c.esp + 0x10u, 0x0u);  // 0001EE85 mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0001EE8D mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x00021480, 0x0001EE9A);  // 0001EE95 call 0x00021480
    c.edi = R32(c.esp + 0x14u);  // 0001EE9A mov edi, [esp+0x14]
    c.ecx = c.edi;  // 0001EE9E mov ecx, edi
    c.ecx = c.ecx & 0x1Fu;  // 0001EEA0 and ecx, 0x1F
    c.edx = 0x1u;  // 0001EEA3 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 0001EEA8 shl edx, cl
    c.eax = c.edi;  // 0001EEAA mov eax, edi
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0001EEAC sar eax, 0x05
    c.ecx = R32(c.esi + c.eax * 4);  // 0001EEAF mov ecx, [esi+eax*4]
    c.edx = ~c.edx;  // 0001EEB2 not edx
    c.ecx = c.ecx & c.edx;  // 0001EEB4 and ecx, edx
    ua = c.edi; ub = 0xFFFFFFFFu;
    W32(c.esi + c.eax * 4, c.ecx);  // 0001EEB9 mov [esi+eax*4], ecx
    if (ua == ub) {  // 0001EEBC jnz 0x0001EEC3
        CallAt(c, 0x0001FA20, 0x0001EEC3);  // 0001EEBE call 0x0001FA20
    }
    c.esi = R32(c.esi + c.edi * 8 + 0x44u);  // 0001EEC3 mov esi, [esi+edi*8+0x44]
    c.esi = c.esi << 12u;  // 0001EEC7 shl esi, 0x0C
    c.esi = c.esi | c.edi;  // 0001EECA or esi, edi
    c.edi = Pop(c);  // 0001EECC pop edi
    W32(c.ebx, c.esi);  // 0001EECD mov [ebx], esi
    c.eax = c.ebx;  // 0001EECF mov eax, ebx
    c.esi = Pop(c);  // 0001EED1 pop esi
    c.esp = c.esp + 0x10u;  // 0001EED2 add esp, 0x10
    return Ret(c);  // 0001EED5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0001EE70) { decomp::exact::HandleTable_Alloc(ctx); }
DECOMP_FUNC(00027F30) {
    decomp::HandleTable_Alloc(ctx, 0x00014BD0, 0x00027F5A, 0x000299C0, 0x00027F83, 0xAC, 12);
    decomp::ReturnCdecl(ctx);
}
// the destination in eax, the source in edx
DECOMP_FUNC(00014CA0) {
    decomp::EntBits_Complement(ctx);
    decomp::ReturnCdecl(ctx);
}
namespace decomp::exact {
// NAL_CodNote_DecodeBlock (decoder, 4 more; ret 0x14): the read pointer (+0x0c) aligned to 4, then the skip loop
static void NAL_CodNote_DecodeBlock(X86Context& c) {
    Push(c, c.ebx);  // 00022AC0 push ebx
    Push(c, c.esi);  // 00022AC1 push esi
    Push(c, c.edi);  // 00022AC2 push edi
    c.edi = R32(c.esp + 0x10u);  // 00022AC3 mov edi, [esp+0x10]
    c.ebx = R32(c.edi + 0xCu);  // 00022AC7 mov ebx, [edi+0x0C]
    c.eax = R32(c.ebx);  // 00022ACA mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 00022ACC add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00022ACF and eax, 0xFFFFFFFC
    W32(c.ebx, c.eax);  // 00022AD2 mov [ebx], eax
    return Jump(c, 0x00022AD4);  // 00022AD2 runs on into 00022AD4
}
}  // namespace decomp::exact
DECOMP_FUNC(00022AC0) { decomp::exact::NAL_CodNote_DecodeBlock(ctx); }
// entered from 0x22ac0's fall through: edi, ebx and the three saved registers on the stack
namespace decomp::exact {
// the cod note decoder's skip loop (edi the decoder, ebx the read pointer's holder; ebx, esi, edi saved on the stack
// over the return address): for each of the track's channels (+4: first +0x24, count +0x28) whose bit is set in the
// mask (+0 -> +0x54), the read pointer moved on by the block size it points at. Pops the saved registers
static void CodNote_SkipChannels(X86Context& c) {
    c.eax = R32(c.edi + 0x4u);  // 00022AD4 mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00022AD7 mov ecx, [eax+0x28]
    c.esi = 0u;  // 00022ADA xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_00022B19;  // 00022ADE jle 0x00022B19
    Push(c, c.ebp);  // 00022AE0 push ebp
loc_00022AE1:
    c.ecx = R32(c.eax + 0x24u);  // 00022AE1 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 00022AE4 add ecx, esi
    c.eax = c.ecx;  // 00022AE6 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00022AE8 cdq
    c.edx = c.edx & 0x1Fu;  // 00022AE9 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00022AEC add eax, edx
    c.edx = R32(c.edi);  // 00022AEE mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 00022AF0 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00022AF3 and ecx, 0x1F
    c.ebp = 0x1u;  // 00022AF6 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00022AFB shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00022AFD sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00022B03 jz 0x00022B0D
        c.eax = R32(c.ebx);  // 00022B05 mov eax, [ebx]
        c.ecx = R32(c.eax);  // 00022B07 mov ecx, [eax]
        c.ecx = c.ecx + c.eax;  // 00022B09 add ecx, eax
        W32(c.ebx, c.ecx);  // 00022B0B mov [ebx], ecx
    }
    c.eax = R32(c.edi + 0x4u);  // 00022B0D mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00022B10 mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 00022B13 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_00022AE1;  // 00022B16 jl 0x00022AE1
    c.ebp = Pop(c);  // 00022B18 pop ebp
loc_00022B19:
    c.edi = Pop(c);  // 00022B19 pop edi
    c.esi = Pop(c);  // 00022B1A pop esi
    c.ebx = Pop(c);  // 00022B1B pop ebx
    return Ret(c, 0x14);  // 00022B1C ret 0x14
}
}  // namespace decomp::exact
DECOMP_FUNC(00022AD4) { decomp::exact::CodNote_SkipChannels(ctx); }
// the vector in esi
DECOMP_FUNC(000280F0) {
    decomp::PtrVector_Push(ctx);
}
// edi, esi and ecx as the caller leaves them
DECOMP_FUNC(00028ED0) {
    decomp::CopyN_Ret(ctx);
}

// ---- from nal_codec.cpp ----
// The NAL animation library's channel codecs: the channel classes' state, fixup and skip steps and the small
// value conversions they use.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

// a cursor (in its slot) aligned up to `align`, then moved by `step` for each of the group's channels (+0x28, read
// again each time). The slot
uint32_t AlignAndStep(uint32_t group, uint32_t slot, uint32_t align, uint32_t step) {
    at<uint32_t>(slot, 0) = (at<uint32_t>(slot, 0) + align - 1) & ~(align - 1);
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(group, 0x28)); i++) at<uint32_t>(slot, 0) += step;
    return slot;
}

// the static data skip of the context {-, group, &stream A, &stream B}: B aligned to 4 plus 4, then A as
// AlignAndStep. &stream A
uint32_t SkipStaticAB(uint32_t context, uint32_t step) {
    const uint32_t b = at<uint32_t>(context, 0x0C);
    const uint32_t a = at<uint32_t>(context, 0x08);
    at<uint32_t>(b, 0) = ((at<uint32_t>(b, 0) + 3) & ~3u) + 4;
    return AlignAndStep(at<uint32_t>(context, 0x04), a, 4, step);
}

void ClearUpper(int r) { t_ctx->xmm[r].u[1] = t_ctx->xmm[r].u[2] = t_ctx->xmm[r].u[3] = 0; }
}  // namespace

// NAL_Float4_AddTo: out (first argument) = in (second) + self (ecx), four floats
void NAL_Float4_AddTo(uint32_t self, uint32_t out, uint32_t in) {
    auto& x = t_ctx->xmm;
    for (int r = 0; r < 4; r++) {
        const uint32_t off = uint32_t(3 - r) * 4;
        x[r].f[0] = at<float>(in, off);
        ClearUpper(r);
        const float s = x[r].f[0] + at<float>(self, off);
        x[r].f[0] = s;
    }
    at<float>(out, 0x00) = x[3].f[0];
    at<float>(out, 0x04) = x[2].f[0];
    at<float>(out, 0x08) = x[1].f[0];
    at<float>(out, 0x0C) = x[0].f[0];
}

// NAL_SkipPrefixedStreams4: four length-prefixed byte streams skipped at the cursor (the argument's slot)
void NAL_SkipPrefixedStreams4(uint32_t slot) {
    for (int i = 0; i < 4; i++) {
        const uint32_t p = at<uint32_t>(slot, 0);
        at<uint32_t>(slot, 0) = p + at<uint8_t>(p, 0) + 1;
    }
}

// Quat_ToShort4: the quaternion (the argument, aligned) times [0x0083f258], truncated to four shorts at out (ecx)
void Quat_ToShort4(uint32_t out, uint32_t quat) {
    auto& x = t_ctx->xmm;
    const float scale = g(0x0083F258);
    for (int i = 0; i < 4; i++) x[0].f[i] = scale;
    for (int i = 0; i < 4; i++) {
        const float v = at<float>(quat, uint32_t(i) * 4) * x[0].f[i];
        x[1].f[i] = v;
    }
    for (int i = 0; i < 4; i++) at<uint16_t>(out, uint32_t(i) * 2) = uint16_t(sse_cvtt(x[1].f[i]));
}

// a channel state copy: the destination cursor (dst_slot) and then the source cursor (src_slot) aligned up to
// `align`, the group's (+0x28) channels times `size` bytes copied (dwords, then the rest), both cursors moved past
// them. The byte count
uint32_t NAL_CopyChannelState(uint32_t group, uint32_t dst_slot, uint32_t src_slot, uint32_t align, uint32_t size) {
    if (align > 1) {
        at<uint32_t>(dst_slot, 0) = (at<uint32_t>(dst_slot, 0) + align - 1) & ~(align - 1);
        at<uint32_t>(src_slot, 0) = (at<uint32_t>(src_slot, 0) + align - 1) & ~(align - 1);
    }
    const uint32_t n = at<uint32_t>(group, 0x28) * size;
    uint32_t src = at<uint32_t>(src_slot, 0), dst = at<uint32_t>(dst_slot, 0);
    for (uint32_t i = 0; i < n / 4; i++, src += 4, dst += 4) at<uint32_t>(dst, 0) = at<uint32_t>(src, 0);
    for (uint32_t i = 0; i < (n & 3); i++, src++, dst++) at<uint8_t>(dst, 0) = at<uint8_t>(src, 0);
    at<uint32_t>(dst_slot, 0) += n;
    at<uint32_t>(src_slot, 0) += n;
    return n;
}

// NAL_RleReader_ReadBytes: count (third argument) bytes from the RLE reader (ecx: {pointer, run left, value}; the
// stream {count, value} byte pairs) to dst (first), stride (second) apart. eax as the game leaves it
uint32_t NAL_RleReader_ReadBytes(uint32_t reader, uint32_t dst, uint32_t stride, uint32_t count) {
    uint32_t eax = count;
    for (uint32_t n = count; n != 0; n--, dst += stride) {
        if (at<uint8_t>(reader, 0x04) == 0) {
            const uint32_t p = at<uint32_t>(reader, 0);
            at<uint32_t>(reader, 0) = p + 1;
            at<uint8_t>(reader, 0x04) = at<uint8_t>(p, 0);
            at<uint8_t>(reader, 0x05) = at<uint8_t>(p + 1, 0);
            at<uint32_t>(reader, 0) = p + 2;
            eax = p + 2;
        }
        const uint8_t value = at<uint8_t>(reader, 0x05);
        eax = (eax & ~0xFFu) | value;
        at<uint8_t>(dst, 0) = value;
        at<uint8_t>(reader, 0x04) = uint8_t(at<uint8_t>(reader, 0x04) - 1);
    }
    return eax;
}

// NAL_Packed8_DequantizeFloat3 / NAL_Packed16_DequantizeFloat3: three signed bytes (or shorts) times the scale plus
// the bias (the parameters' +8 and +4) into out; xmm0-xmm7 as the game leaves them
void NAL_Packed8_DequantizeFloat3(uint32_t out, uint32_t bytes, uint32_t params, bool shorts) {
    auto& x = t_ctx->xmm;
    auto in = [&](uint32_t i) {
        return shorts ? int32_t(int16_t(at<uint16_t>(bytes, i * 2))) : int32_t(int8_t(at<uint8_t>(bytes, i)));
    };
    x[3].f[0] = at<float>(params, 8);
    ClearUpper(3);
    x[4].f[0] = at<float>(params, 4);
    ClearUpper(4);
    x[7].f[0] = float(in(0));
    x[1].f[0] = float(in(1));
    const float b2 = float(in(2));
    x[0] = x[3];
    x[0].f[0] = x[0].f[0] * x[7].f[0];
    x[0].f[0] = x[0].f[0] + x[4].f[0];
    x[5] = x[4];
    x[2].f[0] = b2;
    x[1].f[0] = x[1].f[0] * x[3].f[0];
    at<float>(out, 0) = x[0].f[0];
    x[1].f[0] = x[1].f[0] + x[5].f[0];
    x[6] = x[4];
    x[2].f[0] = x[2].f[0] * x[3].f[0];
    x[2].f[0] = x[2].f[0] + x[6].f[0];
    at<float>(out, 4) = x[1].f[0];
    at<float>(out, 8) = x[2].f[0];
}

// NAL_SignalCounter_SkipStatic: the context {anim, group, -, &count}: for each channel of the group (+0x28, from
// bit +0x24) whose bit is set in the anim's +0x54 bit table, the count up one. The group
uint32_t NAL_SignalCounter_SkipStatic(uint32_t context) {
    uint32_t group = at<uint32_t>(context, 0x04);
    const uint32_t count = at<uint32_t>(context, 0x0C);
    for (uint32_t i = 0; int32_t(i) < int32_t(at<uint32_t>(group, 0x28)); i++) {
        const int32_t bit = int32_t(at<uint32_t>(group, 0x24) + i);
        const int32_t word = (bit + ((bit >> 31) & 0x1F)) >> 5;
        const uint32_t table = at<uint32_t>(at<uint32_t>(context, 0), 0x54);
        if (at<uint32_t>(table, uint32_t(word) * 4) & (1u << (uint32_t(bit) & 0x1F))) at<uint32_t>(count, 0) += 1;
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}

// Quat_ToByte3: the quaternion (the argument, aligned; negated through the sign mask [0x007c2100] when its w is
// below [0x0083eafc]) times [0x0083ed88], its x, y and z truncated to bytes at out (ecx)
void Quat_ToByte3(uint32_t out, uint32_t quat) {
    auto& x = t_ctx->xmm;
    uint32_t q[4];
    for (int i = 0; i < 4; i++) q[i] = at<uint32_t>(quat, uint32_t(i) * 4);
    x[0].f[0] = at<float>(quat, 0x0C);
    ClearUpper(0);
    if (!(x[0].f[0] >= g(0x0083EAFC))) {
        for (int i = 0; i < 4; i++) q[i] ^= title_global<uint32_t>(0x007C2100 + uint32_t(i) * 4);
    }
    const float scale = g(0x0083ED88);
    for (int i = 0; i < 4; i++) {
        x[0].f[i] = scale;
        const float v = std::bit_cast<float>(q[i]) * scale;
        x[1].f[i] = v;
    }
    for (int i = 0; i < 3; i++) at<uint8_t>(out, uint32_t(i)) = uint8_t(sse_cvtt(x[1].f[i]));
}

// NAL_EntropyReader_DecodeShorts: count (third argument) values decoded by the reader (ecx,
// NAL_EntropyReader_DecodeFloats into the floats at the seventh argument, with the fourth), each (value + bias) *
// scale (sixth, fifth) saturated to a short ([0x007c240c] and [0x0083f258]) at dst (first), stride (second) apart
uint32_t NAL_EntropyReader_DecodeShorts(uint32_t reader, uint32_t args) {
    auto& x = t_ctx->xmm;
    auto arg = [&](uint32_t i) { return at<uint32_t>(args, i * 4); };
    const uint32_t floats = arg(6), count = arg(2);
    uint32_t eax = CallRegs(0x0007CB10, {{&X86Context::ecx, reader}, {&X86Context::eax, floats}}, {floats, 4, count, arg(3)});
    if (count == 0) return eax;
    x[1].f[0] = at<float>(args, 0x14);
    ClearUpper(1);
    x[2].f[0] = at<float>(args, 0x10);
    ClearUpper(2);
    const uint32_t stride = arg(1);
    x[3].f[0] = g(0x007C240C);
    ClearUpper(3);
    x[4].f[0] = g(0x0083F258);
    ClearUpper(4);
    eax = arg(0);
    uint32_t src = floats;
    for (uint32_t n = count; n != 0; n--, src += 4, eax += stride) {
        x[0].f[0] = at<float>(src, 0);
        ClearUpper(0);
        const float s = x[0].f[0] + x[1].f[0];
        x[0].f[0] = s;
        const float m = x[0].f[0] * x[2].f[0];
        x[0].f[0] = m;
        if (x[3].f[0] > m) at<uint16_t>(eax, 0) = 0x8001;
        else if (m > x[4].f[0]) at<uint16_t>(eax, 0) = 0x7FFF;
        else at<uint16_t>(eax, 0) = uint16_t(sse_cvtt(m));
    }
    return eax;
}
namespace {
// the channels of the context's group {anim, group, &stream A, &stream B} that the anim's bit table (+0x54, from
// bit +0x24 of the group) marks: each runs decode(channel A cursor) and stream A moves 12 bytes for every channel;
// the count (+0x28) read again each time. The channels gone through
template <typename Decode>
uint32_t ForMarkedChannels(uint32_t context, Decode decode) {
    int32_t i = 0;
    for (; i < int32_t(at<uint32_t>(at<uint32_t>(context, 4), 0x28)); i++) {
        const int32_t bit = int32_t(at<uint32_t>(at<uint32_t>(context, 4), 0x24) + uint32_t(i));
        const int32_t word = (bit + ((bit >> 31) & 31)) >> 5;  // the division by 32 rounding to zero
        if (at<uint32_t>(at<uint32_t>(at<uint32_t>(context, 0), 0x54), uint32_t(word) * 4) & (1u << (bit & 31))) decode();
        at<uint32_t>(at<uint32_t>(context, 8), 0) += 0x0C;
    }
    return uint32_t(i);
}

// a stream cursor in its slot aligned up to 4; the aligned cursor
uint32_t Align4(uint32_t slot) {
    at<uint32_t>(slot, 0) = (at<uint32_t>(slot, 0) + 3) & ~3u;
    return at<uint32_t>(slot, 0);
}
}  // namespace

// NAL_Packed8EntropyFloat4_DecodeBlock: a block of the packed 8-bit entropy coded float4 channels of the context
// (first argument {anim, group, &stream A, &stream B}): stream B aligned to 4 is the block's base and moves 4, stream
// A aligned to 4 (its cursor before that kept); each marked channel decoded (0x00080590: the output (*second
// argument), the third to fifth arguments, the old A cursor, the base, the A and B cursors) and the output moved 4.
// The game's esp at the return address
uint32_t NAL_Packed8EntropyFloat4_DecodeBlock(uint32_t esp) {
    const uint32_t context = at<uint32_t>(esp, 4), out = at<uint32_t>(esp, 8);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    const uint32_t base = Align4(b);
    const uint32_t old_a = at<uint32_t>(a, 0);
    at<uint32_t>(b, 0) = base + 4;
    Align4(a);
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = esp - 0x1C;
    ForMarkedChannels(context, [&] {
        Call(0x00080590, {at<uint32_t>(out, 0), at<uint32_t>(esp, 0x0C), at<uint32_t>(esp, 0x10), at<uint32_t>(esp, 0x14), old_a,
                          base, at<uint32_t>(a, 0), at<uint32_t>(b, 0)});
        at<uint32_t>(out, 0) += 4;
    });
    t_ctx->esp = saved;
    return at<uint32_t>(context, 4);
}

// NAL_Packed16EntropyFloat3_DecodeFrames: the same for packed 16-bit entropy coded float3 channels, seven arguments:
// the outputs *second (aligned to 2, moved 6 a channel) and *third (aligned to 4, moved 0x30), the fourth to seventh
// passed on (0x0007ecd0); the second argument's slot keeps the base and the third's counts the channels
uint32_t NAL_Packed16EntropyFloat3_DecodeFrames(uint32_t esp) {
    const uint32_t context = at<uint32_t>(esp, 4), out = at<uint32_t>(esp, 8), frames = at<uint32_t>(esp, 0x0C);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    Align4(frames);
    at<uint32_t>(out, 0) = (at<uint32_t>(out, 0) + 1) & ~1u;
    const uint32_t base = Align4(b);
    const uint32_t old_a = at<uint32_t>(a, 0);
    at<uint32_t>(esp, 8) = base;
    at<uint32_t>(b, 0) = base + 4;
    Align4(a);
    at<uint32_t>(esp, 0x0C) = 0;  // the channel counter
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = esp - 0x18;
    at<uint32_t>(esp, 0x0C) = ForMarkedChannels(context, [&] {
        Call(0x0007ECD0, {at<uint32_t>(frames, 0), at<uint32_t>(out, 0), at<uint32_t>(esp, 0x10), at<uint32_t>(esp, 0x14),
                          at<uint32_t>(esp, 0x18), at<uint32_t>(esp, 0x1C), old_a, at<uint32_t>(esp, 8), at<uint32_t>(a, 0), at<uint32_t>(b, 0)});
        at<uint32_t>(frames, 0) += 0x30;
        at<uint32_t>(out, 0) += 6;
    });
    t_ctx->esp = saved;
    return at<uint32_t>(context, 4);
}
namespace {
// the stack pointer set for the calls in a scope (the game's own depth, words it left there for a later call)
struct EspScope {
    uint32_t saved;
    EspScope() : saved(t_ctx->esp) {}
    ~EspScope() { t_ctx->esp = saved; }
    void Set(uint32_t esp) { t_ctx->esp = esp; }
    EspScope(const EspScope&) = delete;
    EspScope& operator=(const EspScope&) = delete;
};

// rotation+translation (a quaternion and a vector, 0x20 bytes) operations of the game (QuatTrans_Inverse, _Concat, _Power), each writing out; out
uint32_t QtInverse(uint32_t src, uint32_t out) { return CallReg(&X86Context::ecx, src, 0x0008D730, {out}); }
uint32_t QtConcat(uint32_t out, uint32_t a, uint32_t b) { return Call(0x0001CAE0, {out, a, b}); }
uint32_t QtPower(uint32_t out, uint32_t src, uint32_t n) { return Call(0x0008D7E0, {out, src, n}); }
}  // namespace

// NAL_Trajectory_AccumulateRoot (and its copy NAL_Trajectory_AccumulateRoot2): unless skipped (the eighth argument's
// byte), the root transform dst (first argument) becomes dst, times the loop transform (seventh) raised to wraps
// (third; its inverse for negative ones), times the inverse of current (second). Done in the game's 16-aligned frame
// (0x1c8 bytes, two saved registers; esp at the return address) with its temporaries where the game has them, and
// the words it leaves on the stack for a later call put there. eax as the game leaves it
uint32_t NAL_Trajectory_AccumulateRoot(uint32_t esp, uint32_t eax) {
    if (at<uint8_t>(esp, 0x20) != 0) return (eax & 0xFFFFFF00u) | at<uint8_t>(esp, 0x20);
    const uint32_t dst = at<uint32_t>(esp, 4), current = at<uint32_t>(esp, 8), loop = at<uint32_t>(esp, 0x1C);
    const int32_t wraps = at<int32_t>(esp, 0x0C);
    const uint32_t f = ((esp - 4) & ~15u) - 0x1C8 - 8;  // esp after the two pushes
    EspScope s;
    s.Set(f);
    uint32_t result;
    if (wraps == 0) {
        const uint32_t inv = QtInverse(current, f + 0x170);
        result = QtConcat(f + 0x1B0, dst, inv);
    } else if (wraps == 1) {
        const uint32_t inv = QtInverse(current, f + 0xB0);
        at<uint32_t>(f - 4, 0) = inv;
        s.Set(f - 4);
        const uint32_t moved = QtConcat(f + 0xF0, dst, loop);
        s.Set(f);
        result = QtConcat(f + 0x130, moved, inv);
    } else if (wraps > 0) {
        const uint32_t inv = QtInverse(current, f + 0x150);
        at<uint32_t>(f - 4, 0) = inv;
        s.Set(f - 4);
        const uint32_t power = QtPower(f + 0x50, loop, uint32_t(wraps));
        s.Set(f - 0x10);  // the power's arguments still on the stack
        const uint32_t moved = QtConcat(f + 0x110, dst, power);
        s.Set(f);
        result = QtConcat(f + 0x90, moved, inv);
    } else {
        const uint32_t inv = QtInverse(current, f + 0x190);
        at<uint32_t>(f - 4, 0) = inv;
        at<uint32_t>(f - 8, 0) = f + 0xD0;
        s.Set(f - 8);
        const uint32_t forward = QtPower(f + 0x10, loop, 0u - uint32_t(wraps));
        s.Set(f - 4);
        const uint32_t power = QtInverse(forward, f + 0xD0);
        const uint32_t moved = QtConcat(f + 0x30, dst, power);
        s.Set(f);
        result = QtConcat(f + 0x70, moved, inv);
    }
    for (uint32_t i = 0; i < 0x20; i += 4) at<uint32_t>(dst, i) = at<uint32_t>(result, i);
    return result;
}
}  // namespace

// eight arguments (cdecl), eax as the caller left it
DECOMP_FUNC(0008D2D0) {
    ctx.eax = decomp::NAL_Trajectory_AccumulateRoot(ctx.esp, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// the same code again
DECOMP_FUNC(0008D3F0) {
    ctx.eax = decomp::NAL_Trajectory_AccumulateRoot(ctx.esp, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// five arguments popped by the callee
DECOMP_FUNC(000804C0) {
    ctx.eax = decomp::NAL_Packed8EntropyFloat4_DecodeBlock(ctx.esp);
    ctx.esp += 0x18;
}

// seven arguments popped by the callee
DECOMP_FUNC(0007EBD0) {
    ctx.eax = decomp::NAL_Packed16EntropyFloat3_DecodeFrames(ctx.esp);
    ctx.esp += 0x20;
}

// type tag of the position+orientation class
DECOMP_FUNC(0007BE80) {
    ctx.eax = 0x00909824;
    decomp::ReturnCdecl(ctx);
}

// group and cursor slot popped by the callee
namespace decomp::exact {
// NAL_PosOri_InitState: the state space of a position+orientation group: the cursor (second argument's slot)
// aligned to 16, then 0x20 per channel (the group's +0x28). The aligned cursor
static void NAL_PosOri_InitState(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00082920 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx);  // 00082924 mov eax, [ecx]
    c.edx = R32(c.esp + 0x4u);  // 00082926 mov edx, [esp+0x04]
    c.eax = c.eax + 0xFu;  // 0008292A add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0008292D and eax, 0xFFFFFFF0
    W32(c.ecx, c.eax);  // 00082930 mov [ecx], eax
    c.edx = R32(c.edx + 0x28u);  // 00082932 mov edx, [edx+0x28]
    c.edx = c.edx << 5u;  // 00082935 shl edx, 0x05
    c.edx = c.edx + c.eax;  // 00082938 add edx, eax
    W32(c.ecx, c.edx);  // 0008293A mov [ecx], edx
    return Ret(c, 0x8);  // 0008293C ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(00082920) { decomp::exact::NAL_PosOri_InitState(ctx); }

// self in ecx, out and in popped by the callee; out in eax
DECOMP_FUNC(00080BE0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::NAL_Float4_AddTo(ctx.ecx, out, decomp::Arg(ctx, 1));
    ctx.eax = out;
    ctx.esp += 4 + 8;
}

// NAL_Float3_Fixup: group, cursor slot and one more popped; the cursor aligned to 4, then 12 per channel
DECOMP_FUNC(0007D700) {
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 4, 0x0C);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 0x0C;
}

// NAL_Quat_Fixup: as NAL_Float3_Fixup, aligned to 16, 16 per channel
namespace decomp::exact {
static void AlignAndStep(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00081C80 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 00081C84 mov ecx, [eax]
    c.edx = R32(c.esp + 0x4u);  // 00081C86 mov edx, [esp+0x04]
    c.ecx = c.ecx + 0xFu;  // 00081C8A add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00081C8D and ecx, 0xFFFFFFF0
    W32(c.eax, c.ecx);  // 00081C90 mov [eax], ecx
    Push(c, c.esi);  // 00081C92 push esi
    c.esi = R32(c.edx + 0x28u);  // 00081C93 mov esi, [edx+0x28]
    c.ecx = 0u;  // 00081C96 xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_00081CAB;  // 00081C9A jle 0x00081CAB
    c.esp = c.esp;  // 00081C9C lea esp, [esp]
loc_00081CA0:
    W32(c.eax, R32(c.eax) + 0x10u);  // 00081CA0 add dword ptr [eax], 0x10
    c.esi = R32(c.edx + 0x28u);  // 00081CA3 mov esi, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 00081CA6 inc ecx
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_00081CA0;  // 00081CA9 jl 0x00081CA0
loc_00081CAB:
    c.esi = Pop(c);  // 00081CAB pop esi
    return Ret(c, 0xC);  // 00081CAC ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(00081C80) { decomp::exact::AlignAndStep(ctx); }

// NAL_PosOri_Fixup: as NAL_Float3_Fixup, aligned to 16, 0x20 per channel
namespace decomp::exact {
static void AlignAndStep_000829C0(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000829C0 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 000829C4 mov ecx, [eax]
    c.edx = R32(c.esp + 0x4u);  // 000829C6 mov edx, [esp+0x04]
    c.ecx = c.ecx + 0xFu;  // 000829CA add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000829CD and ecx, 0xFFFFFFF0
    W32(c.eax, c.ecx);  // 000829D0 mov [eax], ecx
    Push(c, c.esi);  // 000829D2 push esi
    c.esi = R32(c.edx + 0x28u);  // 000829D3 mov esi, [edx+0x28]
    c.ecx = 0u;  // 000829D6 xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_000829EB;  // 000829DA jle 0x000829EB
    c.esp = c.esp;  // 000829DC lea esp, [esp]
loc_000829E0:
    W32(c.eax, R32(c.eax) + 0x20u);  // 000829E0 add dword ptr [eax], 0x20
    c.esi = R32(c.edx + 0x28u);  // 000829E3 mov esi, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 000829E6 inc ecx
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_000829E0;  // 000829E9 jl 0x000829E0
loc_000829EB:
    c.esi = Pop(c);  // 000829EB pop esi
    return Ret(c, 0xC);  // 000829EC ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(000829C0) { decomp::exact::AlignAndStep_000829C0(ctx); }

// the cursor slot on the stack (cdecl); the slot in eax
DECOMP_FUNC(000809D0) {
    const uint32_t slot = decomp::Arg(ctx, 0);
    decomp::NAL_SkipPrefixedStreams4(slot);
    ctx.eax = slot;
    decomp::ReturnCdecl(ctx);
}

// out in ecx, the quaternion popped by the callee; out in eax
DECOMP_FUNC(000866E0) {
    const uint32_t out = ctx.ecx;
    decomp::Quat_ToShort4(out, decomp::Arg(ctx, 0));
    ctx.eax = out;
    ctx.esp += 4 + 4;
}

// NAL_Packed8Float1_SkipStatic: the context {-, group, &stream A} on the stack (cdecl): stream A aligned to 4, then
// 8 per channel ({bias, scale} records); &stream A in eax
DECOMP_FUNC(0007D650) {
    const uint32_t context = decomp::Arg(ctx, 0);
    ctx.eax = decomp::AlignAndStep(decomp::at<uint32_t>(context, 0x04), decomp::at<uint32_t>(context, 0x08), 4, 8);
    ctx.edx = context;
    decomp::ReturnCdecl(ctx);
}

// the shorts in ecx, out popped by the callee; out in eax
namespace decomp::exact {
// Short4_ToQuat: the four shorts (ecx) as floats times [0x007c2410] into out (the argument, unaligned)
static void Short4_ToQuat(X86Context& c) {
    Push(c, c.ebp);  // 000822B0 push ebp
    c.ebp = c.esp;  // 000822B1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000822B3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000822B6 sub esp, 0x10
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 000822B9 movsx eax, word ptr [ecx+0x06]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x4u)))));  // 000822BD movsx edx, word ptr [ecx+0x04]
    LoadSS(c, 0, R32(0x7C2410u));  // 000822C1 movss xmm0, dword ptr [0x007C2410]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 000822C9 cvtsi2ss xmm1, eax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x2u)))));  // 000822CD movsx eax, word ptr [ecx+0x02]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx)))));  // 000822D1 movsx ecx, word ptr [ecx]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 000822D4 movss [esp+0x0C], xmm1
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 000822DA cvtsi2ss xmm1, edx
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000822DE movss [esp+0x08], xmm1
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 000822E4 cvtsi2ss xmm1, eax
    c.eax = R32(c.ebp + 0x8u);  // 000822E8 mov eax, [ebp+0x08]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 000822EB movss [esp+0x04], xmm1
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 000822F1 cvtsi2ss xmm1, ecx
    W32(c.esp, c.xmm[1].u[0]);  // 000822F5 movss [esp], xmm1
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000822FA movaps xmm1, [esp]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000822FE shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00082302 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.eax); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00082305 movups [eax], xmm1
    c.esp = c.ebp;  // 00082308 mov esp, ebp
    c.ebp = Pop(c);  // 0008230A pop ebp
    return Ret(c, 0x4);  // 0008230B ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000822B0) { decomp::exact::Short4_ToQuat(ctx); }

// NAL_Int1_CopyState: the group, destination and source cursor slots on the stack (cdecl), one byte per channel;
// the byte count in eax
DECOMP_FUNC(0007C8E0) {
    ctx.eax = decomp::NAL_CopyChannelState(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 1, 1);
    decomp::ReturnCdecl(ctx);
}

// NAL_Float4_CopyChannels: as NAL_Int1_CopyState, cursors aligned to 4, 16 bytes per channel
DECOMP_FUNC(00080CB0) {
    ctx.eax = decomp::NAL_CopyChannelState(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 4, 0x10);
    decomp::ReturnCdecl(ctx);
}

// NAL_PosOri_CopyState: as NAL_Int1_CopyState, cursors aligned to 16, 0x20 bytes per channel
namespace decomp::exact {
static void NAL_CopyChannelState_00082960(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 00082960 mov edx, [esp+0x08]
    c.eax = R32(c.edx);  // 00082964 mov eax, [edx]
    c.ecx = R32(c.esp + 0x4u);  // 00082966 mov ecx, [esp+0x04]
    Push(c, c.ebx);  // 0008296A push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0008296B mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 0008296F push ebp
    Push(c, c.esi);  // 00082970 push esi
    c.eax = c.eax + 0xFu;  // 00082971 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00082974 and eax, 0xFFFFFFF0
    W32(c.edx, c.eax);  // 00082977 mov [edx], eax
    c.esi = R32(c.ebx);  // 00082979 mov esi, [ebx]
    c.esi = c.esi + 0xFu;  // 0008297B add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 0008297E and esi, 0xFFFFFFF0
    W32(c.ebx, c.esi);  // 00082981 mov [ebx], esi
    c.eax = R32(c.ecx + 0x28u);  // 00082983 mov eax, [ecx+0x28]
    c.eax = c.eax << 5u;  // 00082986 shl eax, 0x05
    Push(c, c.edi);  // 00082989 push edi
    c.edi = R32(c.edx);  // 0008298A mov edi, [edx]
    c.ecx = c.eax;  // 0008298C mov ecx, eax
    c.ebp = c.ecx;  // 0008298E mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 00082990 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00082993 rep movsd
    c.ecx = c.ebp;  // 00082995 mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 00082997 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0008299A rep movsb
    W32(c.edx, R32(c.edx) + c.eax);  // 0008299C add [edx], eax
    c.ecx = R32(c.ebx);  // 0008299E mov ecx, [ebx]
    c.edi = Pop(c);  // 000829A0 pop edi
    c.esi = Pop(c);  // 000829A1 pop esi
    c.ecx = c.ecx + c.eax;  // 000829A2 add ecx, eax
    c.ebp = Pop(c);  // 000829A4 pop ebp
    W32(c.ebx, c.ecx);  // 000829A5 mov [ebx], ecx
    c.ebx = Pop(c);  // 000829A7 pop ebx
    return Ret(c);  // 000829A8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00082960) { decomp::exact::NAL_CopyChannelState_00082960(ctx); }

// NAL_Packed16EntropyIKSpin_Fixup: as NAL_Int1_CopyState, cursors aligned to 16, 0x50 bytes per channel
DECOMP_FUNC(00083BB0) {
    ctx.eax = decomp::NAL_CopyChannelState(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x10, 0x50);
    decomp::ReturnCdecl(ctx);
}

// the reader in ecx, dst, stride and count popped by the callee
DECOMP_FUNC(0007C260) {
    ctx.eax = decomp::NAL_RleReader_ReadBytes(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x0C;
}

// out, the bytes and the parameters (fifth argument) on the stack (cdecl); eax and ecx the last two words written
DECOMP_FUNC(0007E9D0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::NAL_Packed8_DequantizeFloat3(out, decomp::Arg(ctx, 1), decomp::Arg(ctx, 4), false);
    ctx.eax = decomp::at<uint32_t>(out, 8);
    ctx.ecx = decomp::at<uint32_t>(out, 4);
    ctx.edx = out;
    decomp::ReturnCdecl(ctx);
}

// NAL_Float3_SkipFixedBlock: the context on the stack (cdecl): stream B aligned to 4 plus 4, stream A aligned to 4
// plus 12 per channel; &stream A in eax
DECOMP_FUNC(00080C60) {
    ctx.eax = decomp::SkipStaticAB(decomp::Arg(ctx, 0), 0x0C);
    ctx.ecx = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// NAL_Entropy_SkipStatic4: as NAL_Float3_SkipFixedBlock with 4 per channel, four arguments popped by the callee
namespace decomp::exact {
static void SkipStaticAB(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00081E60 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx + 0xCu);  // 00081E64 mov edx, [ecx+0x0C]
    c.eax = R32(c.ecx + 0x8u);  // 00081E67 mov eax, [ecx+0x08]
    Push(c, c.esi);  // 00081E6A push esi
    c.esi = R32(c.edx);  // 00081E6B mov esi, [edx]
    c.esi = c.esi + 0x3u;  // 00081E6D add esi, 0x03
    c.esi = c.esi & 0xFFFFFFFCu;  // 00081E70 and esi, 0xFFFFFFFC
    c.esi = c.esi + 0x4u;  // 00081E73 add esi, 0x04
    W32(c.edx, c.esi);  // 00081E76 mov [edx], esi
    c.edx = R32(c.eax);  // 00081E78 mov edx, [eax]
    c.edx = c.edx + 0x3u;  // 00081E7A add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 00081E7D and edx, 0xFFFFFFFC
    W32(c.eax, c.edx);  // 00081E80 mov [eax], edx
    c.esi = R32(c.ecx + 0x4u);  // 00081E82 mov esi, [ecx+0x04]
    Push(c, c.edi);  // 00081E85 push edi
    c.edi = R32(c.esi + 0x28u);  // 00081E86 mov edi, [esi+0x28]
    c.edx = 0u;  // 00081E89 xor edx, edx
    if (int32_t(c.edi) <= 0) goto loc_00081E9E;  // 00081E8D jle 0x00081E9E
loc_00081E90:
    W32(c.eax, R32(c.eax) + 0x4u);  // 00081E90 add dword ptr [eax], 0x04
    c.esi = R32(c.ecx + 0x4u);  // 00081E93 mov esi, [ecx+0x04]
    c.edi = R32(c.esi + 0x28u);  // 00081E96 mov edi, [esi+0x28]
    c.edx = c.edx + 1u;  // 00081E99 inc edx
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_00081E90;  // 00081E9C jl 0x00081E90
loc_00081E9E:
    c.edi = Pop(c);  // 00081E9E pop edi
    c.esi = Pop(c);  // 00081E9F pop esi
    return Ret(c, 0x10);  // 00081EA0 ret 0x10
}
}  // namespace decomp::exact
DECOMP_FUNC(00081E60) { decomp::exact::SkipStaticAB(ctx); }

// the context on the stack (cdecl); the group in eax
DECOMP_FUNC(0007C570) {
    ctx.eax = decomp::NAL_SignalCounter_SkipStatic(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// out in ecx, the quaternion popped by the callee; out in eax
DECOMP_FUNC(00086010) {
    const uint32_t out = ctx.ecx;
    decomp::Quat_ToByte3(out, decomp::Arg(ctx, 0));
    ctx.eax = out;
    ctx.esp += 4 + 4;
}

// the reader in ecx, seven arguments popped by the callee
DECOMP_FUNC(0008D6B0) {
    ctx.eax = decomp::NAL_EntropyReader_DecodeShorts(ctx.ecx, ctx.esp + 4);
    ctx.esp += 4 + 0x1C;
}

// the channel classes' small slots: type tags and value sizes (no arguments)
DECOMP_FUNC(0007BE30) {
    ctx.eax = 0x00909820;  // type tag of the Float3 classes
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BE70) {
    ctx.eax = 0x00909826;  // type tag of the Float4 classes
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BE40) {
    ctx.eax = 0x0C;  // value size of the Float3 classes
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BE60) {
    ctx.eax = 4;  // alignment of the 4-aligned classes
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BE90) {
    ctx.eax = 0x20;  // value size of the position+orientation class
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007BEC0) {
    ctx.eax = 0x10;  // value size (and alignment) of the 16-aligned classes
    decomp::ReturnCdecl(ctx);
}

// the cursor helpers (stdcall, the cursor's slot; the slot in eax): moved by 8, 4 or 0x20, or aligned to 16 or 4
DECOMP_FUNC(0007D250) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::at<uint32_t>(ctx.eax, 0) += 8;
    ctx.esp += 4 + 4;
}

DECOMP_FUNC(0007DB60) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::at<uint32_t>(ctx.eax, 0) += 4;
    ctx.esp += 4 + 4;
}

namespace decomp::exact {
static void Func_000829B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000829B0 mov eax, [esp+0x04]
    W32(c.eax, R32(c.eax) + 0x20u);  // 000829B4 add dword ptr [eax], 0x20
    return Ret(c, 0x4);  // 000829B7 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000829B0) { decomp::exact::Func_000829B0(ctx); }

namespace decomp::exact {
static void Func_00082FE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00082FE0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 00082FE4 mov ecx, [eax]
    c.ecx = c.ecx + 0xFu;  // 00082FE6 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00082FE9 and ecx, 0xFFFFFFF0
    W32(c.eax, c.ecx);  // 00082FEC mov [eax], ecx
    return Ret(c, 0x4);  // 00082FEE ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(00082FE0) { decomp::exact::Func_00082FE0(ctx); }

namespace decomp::exact {
static void Func_000834B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000834B0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 000834B4 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 000834B6 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 000834B9 and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 000834BC mov [eax], ecx
    return Ret(c, 0x4);  // 000834BE ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(000834B0) { decomp::exact::Func_000834B0(ctx); }

// the FreeState / Fixup slots (stdcall: group, cursor slot[, -]): the cursor aligned, then stepped per channel;
// the slot in eax
DECOMP_FUNC(0007DAD0) {  // NAL_Float3_FreeState: aligned to 4, 12 per channel
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 4, 0x0C);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 8;
}

namespace decomp::exact {
static void AlignAndStep_00081F00(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00081F00 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 00081F04 mov ecx, [eax]
    c.edx = R32(c.esp + 0x4u);  // 00081F06 mov edx, [esp+0x04]
    c.ecx = c.ecx + 0xFu;  // 00081F0A add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00081F0D and ecx, 0xFFFFFFF0
    W32(c.eax, c.ecx);  // 00081F10 mov [eax], ecx
    Push(c, c.esi);  // 00081F12 push esi
    c.esi = R32(c.edx + 0x28u);  // 00081F13 mov esi, [edx+0x28]
    c.ecx = 0u;  // 00081F16 xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_00081F2B;  // 00081F1A jle 0x00081F2B
    c.esp = c.esp;  // 00081F1C lea esp, [esp]
loc_00081F20:
    W32(c.eax, R32(c.eax) + 0x10u);  // 00081F20 add dword ptr [eax], 0x10
    c.esi = R32(c.edx + 0x28u);  // 00081F23 mov esi, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 00081F26 inc ecx
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_00081F20;  // 00081F29 jl 0x00081F20
loc_00081F2B:
    c.esi = Pop(c);  // 00081F2B pop esi
    return Ret(c, 0x8);  // 00081F2C ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(00081F00) { decomp::exact::AlignAndStep_00081F00(ctx); }

namespace decomp::exact {
static void AlignAndStep_00082E80(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00082E80 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 00082E84 mov ecx, [eax]
    c.edx = R32(c.esp + 0x4u);  // 00082E86 mov edx, [esp+0x04]
    c.ecx = c.ecx + 0xFu;  // 00082E8A add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 00082E8D and ecx, 0xFFFFFFF0
    W32(c.eax, c.ecx);  // 00082E90 mov [eax], ecx
    Push(c, c.esi);  // 00082E92 push esi
    c.esi = R32(c.edx + 0x28u);  // 00082E93 mov esi, [edx+0x28]
    c.ecx = 0u;  // 00082E96 xor ecx, ecx
    if (int32_t(c.esi) <= 0) goto loc_00082EAB;  // 00082E9A jle 0x00082EAB
    c.esp = c.esp;  // 00082E9C lea esp, [esp]
loc_00082EA0:
    W32(c.eax, R32(c.eax) + 0x20u);  // 00082EA0 add dword ptr [eax], 0x20
    c.esi = R32(c.edx + 0x28u);  // 00082EA3 mov esi, [edx+0x28]
    c.ecx = c.ecx + 1u;  // 00082EA6 inc ecx
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_00082EA0;  // 00082EA9 jl 0x00082EA0
loc_00082EAB:
    c.esi = Pop(c);  // 00082EAB pop esi
    return Ret(c, 0x8);  // 00082EAC ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(00082E80) { decomp::exact::AlignAndStep_00082E80(ctx); }

DECOMP_FUNC(000834D0) {  // NAL_Packed16EntropyIKSpin_Fixup: aligned to 16, 0x50 per channel, three arguments
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x50);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 0x0C;
}

DECOMP_FUNC(00083B60) {  // NAL_Packed16EntropyIKSpin_FreeState: aligned to 16, 0x50 per channel
    ctx.eax = decomp::AlignAndStep(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 0x10, 0x50);
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.esp += 4 + 8;
}

// the InitState slots (stdcall: group, cursor slot): the cursor aligned, then moved over the channels' state at
// once (the group's +0x28 times the size); eax the new cursor (12-byte Float3) or the aligned start
DECOMP_FUNC(0007DAB0) {  // NAL_Float3_InitState
    const uint32_t slot = decomp::Arg(ctx, 1);
    const uint32_t aligned = (decomp::at<uint32_t>(slot, 0) + 3) & ~3u;
    decomp::at<uint32_t>(slot, 0) = aligned;
    ctx.edx = decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0x28) * 3;
    ctx.eax = aligned + ctx.edx * 4;
    decomp::at<uint32_t>(slot, 0) = ctx.eax;
    ctx.ecx = slot;
    ctx.esp += 4 + 8;
}

namespace decomp::exact {
static void Func_00081EE0(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00081EE0 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx);  // 00081EE4 mov eax, [ecx]
    c.edx = R32(c.esp + 0x4u);  // 00081EE6 mov edx, [esp+0x04]
    c.eax = c.eax + 0xFu;  // 00081EEA add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00081EED and eax, 0xFFFFFFF0
    W32(c.ecx, c.eax);  // 00081EF0 mov [ecx], eax
    c.edx = R32(c.edx + 0x28u);  // 00081EF2 mov edx, [edx+0x28]
    c.edx = c.edx << 4u;  // 00081EF5 shl edx, 0x04
    c.edx = c.edx + c.eax;  // 00081EF8 add edx, eax
    W32(c.ecx, c.edx);  // 00081EFA mov [ecx], edx
    return Ret(c, 0x8);  // 00081EFC ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(00081EE0) { decomp::exact::Func_00081EE0(ctx); }

DECOMP_FUNC(00083CE0) {  // NAL_Packed16EntropyIKSpin_InitState
    const uint32_t slot = decomp::Arg(ctx, 1);
    const uint32_t aligned = (decomp::at<uint32_t>(slot, 0) + 0x0F) & ~0x0Fu;
    decomp::at<uint32_t>(slot, 0) = aligned;
    ctx.edx = ((decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0x28) * 5) << 4) + aligned;
    decomp::at<uint32_t>(slot, 0) = ctx.edx;
    ctx.eax = aligned;
    ctx.ecx = slot;
    ctx.esp += 4 + 8;
}

// the CopyState slot wrappers (stdcall, three arguments) around the cdecl bodies
namespace decomp::exact {
static void Call_00082940(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00082940 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 00082944 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00082948 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0008294C push eax
    Push(c, c.ecx);  // 0008294D push ecx
    Push(c, c.edx);  // 0008294E push edx
    CallAt(c, 0x00082960, 0x00082954);  // 0008294F call 0x00082960
    c.esp = c.esp + 0xCu;  // 00082954 add esp, 0x0C
    return Ret(c, 0xC);  // 00082957 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(00082940) { decomp::exact::Call_00082940(ctx); }

DECOMP_FUNC(00083B90) {
    ctx.eax = decomp::Call(0x00083BB0, {decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2)});
    ctx.esp += 4 + 0x0C;
}
namespace decomp {
namespace {

uint32_t Align(uint32_t v, uint32_t a) { return (v + a - 1) & ~(a - 1); }
void AlignSlot(uint32_t slot, uint32_t a) { at<uint32_t>(slot, 0) = Align(at<uint32_t>(slot, 0), a); }

// the channels of the context's group ({clip, group, &stream A, &stream B}; the group's +0x28 count, read again
// after each channel): active() for each one whose bit (the group's +0x24 plus the index) is set in the clip's
// +0x54 bit table, then always(). The group
template <class A, class B>
uint32_t ForActiveChannels(uint32_t context, A&& active, B&& always) {
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        const int32_t bit = int32_t(at<uint32_t>(group, 0x24) + uint32_t(i));
        const int32_t word = (bit + ((bit >> 31) & 0x1F)) >> 5;
        const uint32_t table = at<uint32_t>(at<uint32_t>(context, 0), 0x54);
        if (at<uint32_t>(table, uint32_t(word) * 4) & (1u << (uint32_t(bit) & 0x1F))) active();
        always();
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}

template <class A>
uint32_t ForActiveChannels(uint32_t context, A&& active) {
    return ForActiveChannels(context, active, [] {});
}

// stream B (the context's +0x0c slot) aligned to 4 plus 4, stream A (+0x08) aligned to 4. Stream A's slot
uint32_t AlignStaticAB(uint32_t context) {
    const uint32_t b = at<uint32_t>(context, 0x0C);
    const uint32_t a = at<uint32_t>(context, 0x08);
    at<uint32_t>(b, 0) = Align(at<uint32_t>(b, 0), 4) + 4;
    AlignSlot(a, 4);
    return a;
}
}  // namespace

// the SkipCachedFrame slots: the cursor aligned (align 1: not at all), then moved by `step` per active channel.
// The group
uint32_t NAL_SkipCachedFrame(uint32_t context, uint32_t cursor, uint32_t align, uint32_t step) {
    if (align > 1) AlignSlot(cursor, align);
    return ForActiveChannels(context, [&] { at<uint32_t>(cursor, 0) += step; });
}

// the SkipBlock slots: the cursor aligned to `cursor_align`; per active channel the stream aligned to
// `stream_align` and moved over `frames` values of `size` bytes, then the cursor moved by `step`. The group
uint32_t NAL_SkipBlock(uint32_t context, uint32_t cursor, uint32_t stream, uint32_t frames, uint32_t cursor_align,
                       uint32_t stream_align, uint32_t size, uint32_t step) {
    AlignSlot(cursor, cursor_align);
    return ForActiveChannels(context, [&] {
        at<uint32_t>(stream, 0) = Align(at<uint32_t>(stream, 0), stream_align) + frames * size;
        at<uint32_t>(cursor, 0) += step;
    });
}

// the trajectory position+orientation SkipBlock: as NAL_SkipBlock (16, 16, 0x20, 0x20) with stream B
// aligned to 16 after the cursor and moved by 0x20 with it; the channel index kept in the context's argument slot
uint32_t NAL_PosOriB_SkipBlock(uint32_t context, uint32_t context_slot, uint32_t cursor, uint32_t stream,
                               uint32_t frames) {
    const uint32_t b = at<uint32_t>(context, 0x0C);
    AlignSlot(cursor, 0x10);
    AlignSlot(b, 0x10);
    at<uint32_t>(context_slot, 0) = 0;
    return ForActiveChannels(context, [&] {
        at<uint32_t>(stream, 0) = Align(at<uint32_t>(stream, 0), 0x10) + (frames << 5);
        at<uint32_t>(cursor, 0) += 0x20;
        at<uint32_t>(b, 0) += 0x20;
    }, [&] { at<uint32_t>(context_slot, 0) += 1; });
}

// the raw BeginBlock slots: the readers' cursor aligned to 4; per active channel the stream aligned to 4, the
// reader at the cursor (when not null) set to it, the stream moved over `frames` values of `size` bytes and the
// cursor on by 4. The group
uint32_t NAL_BeginBlock(uint32_t context, uint32_t readers, uint32_t stream, uint32_t frames, uint32_t size) {
    AlignSlot(readers, 4);
    return ForActiveChannels(context, [&] {
        const uint32_t s = Align(at<uint32_t>(stream, 0), 4);
        at<uint32_t>(stream, 0) = s;
        if (const uint32_t reader = at<uint32_t>(readers, 0)) at<uint32_t>(reader, 0) = s;
        at<uint32_t>(stream, 0) += frames * size;
        at<uint32_t>(readers, 0) += 4;
    });
}

// NAL_RLE8Int1_BeginBlock: the readers' cursor aligned to 4; per active channel the stream's run data ({length,
// bytes}, aligned to 4) given to the reader at the cursor (when not null; its run cleared), the stream moved past
// it and the cursor on by 8. The group
uint32_t NAL_RLE8Int1_BeginBlock(uint32_t context, uint32_t readers, uint32_t stream) {
    AlignSlot(readers, 4);
    return ForActiveChannels(context, [&] {
        uint32_t s = Align(at<uint32_t>(stream, 0), 4);
        at<uint32_t>(stream, 0) = s;
        const uint32_t reader = at<uint32_t>(readers, 0);
        const uint32_t length = at<uint32_t>(s, 0);
        s += 4;
        at<uint32_t>(stream, 0) = s;
        if (reader) {
            at<uint32_t>(reader, 0) = s;
            at<uint8_t>(reader, 4) = 0;
        }
        at<uint32_t>(stream, 0) += length;
        at<uint32_t>(readers, 0) += 8;
    });
}

// NAL_RLE8Int1_DecodeFrames: the readers' cursor aligned to 4; per active channel `count` bytes from its reader to
// the dst cursor, `stride` apart, the readers' cursor on by 8 and dst by one. The group
uint32_t NAL_RLE8Int1_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t count, uint32_t stride) {
    AlignSlot(readers, 4);
    return ForActiveChannels(context, [&] {
        NAL_RleReader_ReadBytes(at<uint32_t>(readers, 0), at<uint32_t>(dst, 0), stride, count);
        at<uint32_t>(readers, 0) += 8;
        at<uint32_t>(dst, 0) += 1;
    });
}

// NAL_RLE8Int1_SkipBlock / NAL_SignalCounter_SkipBlock: per active channel its run data ({length, bytes}, aligned to
// 4) skipped and the dst cursor on by one (and stream B, a slot read once, with it when given). The group
uint32_t NAL_RunData_SkipBlock(uint32_t context, uint32_t dst, uint32_t stream, uint32_t b) {
    return ForActiveChannels(context, [&] {
        const uint32_t s = Align(at<uint32_t>(stream, 0), 4);
        at<uint32_t>(stream, 0) = s;
        at<uint32_t>(stream, 0) = s + at<uint32_t>(s, 0) + 4;
        at<uint32_t>(dst, 0) += 1;
        if (b) at<uint32_t>(b, 0) += 1;
    });
}

// NAL_Packed8Float1_SkipBlock: stream A aligned to 4; per active channel the stream aligned to 4 plus `bytes`, the
// dst cursor on by one; stream A 8 per channel. The group
uint32_t NAL_Packed8Float1_SkipBlock(uint32_t context, uint32_t dst, uint32_t stream, uint32_t bytes) {
    const uint32_t a = at<uint32_t>(context, 0x08);
    AlignSlot(a, 4);
    return ForActiveChannels(context, [&] {
        at<uint32_t>(stream, 0) = Align(at<uint32_t>(stream, 0), 4) + bytes;
        at<uint32_t>(dst, 0) += 1;
    }, [&] { at<uint32_t>(a, 0) += 8; });
}

// NAL_Packed8Quat_SkipBlock / NAL_EntropyQuat_SkipBlock / NAL_Packed16Quat_SkipBlock: the cursor aligned (align
// 1: not at all), the static streams aligned (B + 4); per active channel one byte-length-prefixed stream skipped at
// the stream cursor, the cursor on by `step`; stream A 4 per channel. The group
uint32_t NAL_QuatStream_SkipBlock(uint32_t context, uint32_t dst, uint32_t stream, uint32_t align, uint32_t step) {
    if (align > 1) AlignSlot(dst, align);
    const uint32_t a = AlignStaticAB(context);
    return ForActiveChannels(context, [&] {
        const uint32_t p = at<uint32_t>(stream, 0);
        at<uint32_t>(stream, 0) = at<uint8_t>(p, 0) + p + 1;
        at<uint32_t>(dst, 0) += step;
    }, [&] { at<uint32_t>(a, 0) += 4; });
}

// NAL_Packed16EntropyIKSpin_ApplyStatic / ApplyWraps / SkipBlock (with a cursor): the static streams aligned (B +
// 4; the cursor aligned to 2 before them), the context's argument slot set to &stream B; per active channel the
// cursor on by 0x1a and stream B by one; stream A 0x14 per channel. The group
uint32_t NAL_Packed16EntropyIKSpin_SkipStatic(uint32_t context, uint32_t context_slot, uint32_t cursor) {
    if (cursor) {
        const uint32_t aligned = Align(at<uint32_t>(cursor, 0), 2);
        const uint32_t b = at<uint32_t>(context, 0x0C);
        const uint32_t a = at<uint32_t>(context, 0x08);
        at<uint32_t>(cursor, 0) = aligned;
        at<uint32_t>(b, 0) = Align(at<uint32_t>(b, 0), 4) + 4;
        AlignSlot(a, 4);
    } else {
        AlignStaticAB(context);
    }
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    at<uint32_t>(context_slot, 0) = b;
    return ForActiveChannels(context, [&] {
        if (cursor) at<uint32_t>(cursor, 0) += 0x1A;
        at<uint32_t>(at<uint32_t>(context_slot, 0), 0) += 1;
    }, [&] { at<uint32_t>(a, 0) += 0x14; });
}

// NAL_Packed16_DequantizeFloat4 / NAL_Packed8_DequantizeFloat4 (int16 here): four shorts times the scale plus the
// bias (the parameters' +8 and +4) into out; xmm0-xmm7 as the game leaves them
void NAL_Packed16_DequantizeFloat4(uint32_t out, uint32_t in, uint32_t params) {
    auto& x = t_ctx->xmm;
    auto s = [&](uint32_t i) { return float(int32_t(int16_t(at<uint16_t>(in, i * 2)))); };
    x[1].f[0] = at<float>(params, 8);
    ClearUpper(1);
    x[5].f[0] = at<float>(params, 4);
    ClearUpper(5);
    x[7].f[0] = s(0);
    x[2].f[0] = s(1);
    x[3].f[0] = s(2);
    const float s3 = s(3);
    x[0] = x[1];
    x[0].f[0] = x[0].f[0] * x[7].f[0];
    x[0].f[0] = x[0].f[0] + x[5].f[0];
    at<float>(out, 0) = x[0].f[0];
    x[6] = x[5];
    x[4].f[0] = s3;
    x[2].f[0] = x[2].f[0] * x[1].f[0];
    x[2].f[0] = x[2].f[0] + x[6].f[0];
    x[0] = x[5];
    x[3].f[0] = x[3].f[0] * x[1].f[0];
    at<float>(out, 4) = x[2].f[0];
    x[3].f[0] = x[3].f[0] + x[0].f[0];
    x[4].f[0] = x[4].f[0] * x[1].f[0];
    x[4].f[0] = x[4].f[0] + x[0].f[0];
    at<float>(out, 8) = x[3].f[0];
    at<float>(out, 0x0C) = x[4].f[0];
}

// NAL_Packed8_DequantizeFloat4: four signed bytes times the scale, plus the bias by NAL_Float4_AddTo, in the game's
// frame (frame: the bias at +0, the products at +0x10, the sum at +0x20) and copied to out
void NAL_Packed8_DequantizeFloat4(uint32_t frame, uint32_t out, uint32_t in, uint32_t params) {
    auto& x = t_ctx->xmm;
    auto b = [&](uint32_t i) { return float(int32_t(int8_t(at<uint8_t>(in, i)))); };
    x[0].f[0] = at<float>(params, 4);
    ClearUpper(0);
    x[4].f[0] = b(0);
    x[1].f[0] = b(1);
    x[2].f[0] = b(2);
    const float b3 = b(3);
    for (uint32_t i = 0; i < 4; i++) at<float>(frame, i * 4) = x[0].f[0];
    x[0].f[0] = at<float>(params, 8);
    ClearUpper(0);
    x[3].f[0] = b3;
    x[5] = x[0];
    x[5].f[0] = x[5].f[0] * x[4].f[0];
    x[1].f[0] = x[1].f[0] * x[0].f[0];
    x[2].f[0] = x[2].f[0] * x[0].f[0];
    x[3].f[0] = x[3].f[0] * x[0].f[0];
    at<float>(frame, 0x10) = x[5].f[0];
    at<float>(frame, 0x14) = x[1].f[0];
    at<float>(frame, 0x18) = x[2].f[0];
    at<float>(frame, 0x1C) = x[3].f[0];
    NAL_Float4_AddTo(frame + 0x10, frame + 0x20, frame);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(frame + 0x20, i * 4);
}

// NAL_Quat_Blend / NAL_Quat_BlendWeighted: count quaternions slerped (Quat_Slerp, into the 16-byte local at `tmp`)
// from a to b by t or (weighted) by the next float at the weights' cursor, into dst. The count's local counts
// down; eax as the game leaves it
uint32_t NAL_Quat_Blend(uint32_t count, uint32_t dst, uint32_t a, uint32_t b, uint32_t t, bool weighted, uint32_t weights,
                        uint32_t counter, uint32_t tmp, uint32_t call_esp) {
    if (int32_t(count) <= 0) return count;
    at<uint32_t>(counter, 0) = count;
    uint32_t eax = count;
    for (uint32_t i = 0; eax != 0; i += 0x10) {
        uint32_t w = t;
        if (weighted) {
            const uint32_t p = at<uint32_t>(weights, 0);
            w = at<uint32_t>(p, 0);
            at<uint32_t>(counter, 8) = w;
            at<uint32_t>(weights, 0) = p + 4;
        }
        t_ctx->esp = call_esp;
        const uint32_t r = Call(0x0001C3B0, {tmp, a + i, b + i, w});
        for (uint32_t k = 0; k < 0x10; k += 4) at<uint32_t>(dst + i, k) = at<uint32_t>(r, k);
        eax = at<uint32_t>(counter, 0) - 1;
        at<uint32_t>(counter, 0) = eax;
    }
    return eax;
}
}  // namespace

// NAL_SkipActiveChannelBlocks: the context in edi
namespace decomp::exact {
// NAL_SkipActiveChannelBlocks: stream B aligned to 4, then each active channel's block (its first word the size)
// skipped. The group
static void NAL_SkipActiveChannelBlocks_00023390(X86Context& c) {
    Push(c, c.ebx);  // 00023390 push ebx
    c.ebx = R32(c.edi + 0xCu);  // 00023391 mov ebx, [edi+0x0C]
    c.eax = R32(c.ebx);  // 00023394 mov eax, [ebx]
    c.eax = c.eax + 0x3u;  // 00023396 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00023399 and eax, 0xFFFFFFFC
    W32(c.ebx, c.eax);  // 0002339C mov [ebx], eax
    c.eax = R32(c.edi + 0x4u);  // 0002339E mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000233A1 mov ecx, [eax+0x28]
    Push(c, c.esi);  // 000233A4 push esi
    c.esi = 0u;  // 000233A5 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_000233E8;  // 000233A9 jle 0x000233E8
    Push(c, c.ebp);  // 000233AB push ebp
    c.esp = c.esp;  // 000233AC lea esp, [esp]
loc_000233B0:
    c.ecx = R32(c.eax + 0x24u);  // 000233B0 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.esi;  // 000233B3 add ecx, esi
    c.eax = c.ecx;  // 000233B5 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000233B7 cdq
    c.edx = c.edx & 0x1Fu;  // 000233B8 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000233BB add eax, edx
    c.edx = R32(c.edi);  // 000233BD mov edx, [edi]
    c.edx = R32(c.edx + 0x54u);  // 000233BF mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000233C2 and ecx, 0x1F
    c.ebp = 0x1u;  // 000233C5 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 000233CA shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000233CC sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 000233D2 jz 0x000233DC
        c.eax = R32(c.ebx);  // 000233D4 mov eax, [ebx]
        c.ecx = R32(c.eax);  // 000233D6 mov ecx, [eax]
        c.ecx = c.ecx + c.eax;  // 000233D8 add ecx, eax
        W32(c.ebx, c.ecx);  // 000233DA mov [ebx], ecx
    }
    c.eax = R32(c.edi + 0x4u);  // 000233DC mov eax, [edi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000233DF mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 000233E2 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_000233B0;  // 000233E5 jl 0x000233B0
    c.ebp = Pop(c);  // 000233E7 pop ebp
loc_000233E8:
    c.esi = Pop(c);  // 000233E8 pop esi
    c.ebx = Pop(c);  // 000233E9 pop ebx
    return Ret(c);  // 000233EA ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00023390) { decomp::exact::NAL_SkipActiveChannelBlocks_00023390(ctx); }

// its stdcall wrapper (six arguments, the context first)
namespace decomp::exact {
static void NAL_SkipActiveChannelBlocks(X86Context& c) {
    Push(c, c.edi);  // 00022BA0 push edi
    c.edi = R32(c.esp + 0x8u);  // 00022BA1 mov edi, [esp+0x08]
    CallAt(c, 0x00023390, 0x00022BAA);  // 00022BA5 call 0x00023390
    c.edi = Pop(c);  // 00022BAA pop edi
    return Ret(c, 0x18);  // 00022BAB ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(00022BA0) { decomp::exact::NAL_SkipActiveChannelBlocks(ctx); }

// the stdcall slot wrappers (six arguments) around the cdecl bodies 0x83380 (NAL_EntropyTrajPosOri_ApplyWraps) and
// 0x83ae0 (NAL_Packed16EntropyIKSpin_ApplyWraps)
namespace decomp::exact {
static void Call_00083350(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 00083350 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 00083354 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00083358 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0008335C push eax
    c.eax = R32(c.esp + 0x10u);  // 0008335D mov eax, [esp+0x10]
    Push(c, c.ecx);  // 00083361 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00083362 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 00083366 push edx
    c.edx = R32(c.esp + 0x10u);  // 00083367 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0008336B push eax
    Push(c, c.ecx);  // 0008336C push ecx
    Push(c, c.edx);  // 0008336D push edx
    CallAt(c, 0x00083380, 0x00083373);  // 0008336E call 0x00083380
    c.esp = c.esp + 0x18u;  // 00083373 add esp, 0x18
    return Ret(c, 0x18);  // 00083376 ret 0x18
}
}  // namespace decomp::exact
DECOMP_FUNC(00083350) { decomp::exact::Call_00083350(ctx); }

DECOMP_FUNC(00083AB0) {
    ctx.eax = decomp::Call(0x00083AE0, {decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                        decomp::Arg(ctx, 4), decomp::Arg(ctx, 5)});
    ctx.esp += 4 + 0x18;
}

// NAL_Float2_SkipFixedBlock: as NAL_Float3_SkipFixedBlock with 8 per channel
DECOMP_FUNC(000828D0) {
    ctx.eax = decomp::SkipStaticAB(decomp::Arg(ctx, 0), 8);
    ctx.ecx = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16_DequantizeFloat3: as 0x7e9d0 with shorts
DECOMP_FUNC(0007F440) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::NAL_Packed8_DequantizeFloat3(out, decomp::Arg(ctx, 1), decomp::Arg(ctx, 4), true);
    ctx.eax = decomp::at<uint32_t>(out, 8);
    ctx.ecx = decomp::at<uint32_t>(out, 4);
    ctx.edx = out;
    decomp::ReturnCdecl(ctx);
}

// NAL_Float1_CopyState / NAL_Float3_CopyState / the 16-byte one: as NAL_Int1_CopyState, cursors aligned to 4 (16)
DECOMP_FUNC(0007D1A0) {
    ctx.eax = decomp::NAL_CopyChannelState(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 4, 4);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0007E140) {
    ctx.eax = decomp::NAL_CopyChannelState(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 4, 0x0C);
    decomp::ReturnCdecl(ctx);
}

namespace decomp::exact {
static void NAL_CopyChannelState(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 00082030 mov edx, [esp+0x08]
    c.eax = R32(c.edx);  // 00082034 mov eax, [edx]
    c.ecx = R32(c.esp + 0x4u);  // 00082036 mov ecx, [esp+0x04]
    Push(c, c.ebx);  // 0008203A push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0008203B mov ebx, [esp+0x10]
    Push(c, c.ebp);  // 0008203F push ebp
    Push(c, c.esi);  // 00082040 push esi
    c.eax = c.eax + 0xFu;  // 00082041 add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00082044 and eax, 0xFFFFFFF0
    W32(c.edx, c.eax);  // 00082047 mov [edx], eax
    c.esi = R32(c.ebx);  // 00082049 mov esi, [ebx]
    c.esi = c.esi + 0xFu;  // 0008204B add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 0008204E and esi, 0xFFFFFFF0
    W32(c.ebx, c.esi);  // 00082051 mov [ebx], esi
    c.eax = R32(c.ecx + 0x28u);  // 00082053 mov eax, [ecx+0x28]
    c.eax = c.eax << 4u;  // 00082056 shl eax, 0x04
    Push(c, c.edi);  // 00082059 push edi
    c.edi = R32(c.edx);  // 0008205A mov edi, [edx]
    c.ecx = c.eax;  // 0008205C mov ecx, eax
    c.ebp = c.ecx;  // 0008205E mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 00082060 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00082063 rep movsd
    c.ecx = c.ebp;  // 00082065 mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 00082067 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0008206A rep movsb
    W32(c.edx, R32(c.edx) + c.eax);  // 0008206C add [edx], eax
    c.ecx = R32(c.ebx);  // 0008206E mov ecx, [ebx]
    c.edi = Pop(c);  // 00082070 pop edi
    c.esi = Pop(c);  // 00082071 pop esi
    c.ecx = c.ecx + c.eax;  // 00082072 add ecx, eax
    c.ebp = Pop(c);  // 00082074 pop ebp
    W32(c.ebx, c.ecx);  // 00082075 mov [ebx], ecx
    c.ebx = Pop(c);  // 00082077 pop ebx
    return Ret(c);  // 00082078 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00082030) { decomp::exact::NAL_CopyChannelState(ctx); }

// its stdcall slot wrapper
namespace decomp::exact {
static void Call(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 00081F30 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 00081F34 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 00081F38 mov edx, [esp+0x04]
    Push(c, c.eax);  // 00081F3C push eax
    Push(c, c.ecx);  // 00081F3D push ecx
    Push(c, c.edx);  // 00081F3E push edx
    CallAt(c, 0x00082030, 0x00081F44);  // 00081F3F call 0x00082030
    c.esp = c.esp + 0xCu;  // 00081F44 add esp, 0x0C
    return Ret(c, 0xC);  // 00081F47 ret 0x0C
}
}  // namespace decomp::exact
DECOMP_FUNC(00081F30) { decomp::exact::Call(ctx); }
#define NAL_SKIP_CACHED(addr, align, step)                                                         \
    DECOMP_FUNC(addr) {                                                                            \
        ctx.eax = decomp::NAL_SkipCachedFrame(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), align, step); \
        ctx.esp += 4 + 8;                                                                          \
    }
NAL_SKIP_CACHED(00082080, 1, 3)        // NAL_Packed8Quat_SkipCachedFrame
NAL_SKIP_CACHED(0007F4C0, 2, 6)        // NAL_Packed16 Float3 SkipCachedFrame
NAL_SKIP_CACHED(00081930, 2, 8)        // NAL_Packed16Quat_SkipCachedFrame
NAL_SKIP_CACHED(00083C00, 2, 0x1A)     // NAL_Packed16EntropyIKSpin_SkipCachedFrame
NAL_SKIP_CACHED(0007D1F0, 4, 4)        // NAL_EntropyFloat1_SkipCachedFrame
NAL_SKIP_CACHED(0007DB00, 4, 0x0C)     // NAL_Float3_SkipCachedFrame
NAL_SKIP_CACHED(0007F940, 4, 0x10)     // NAL_Float4_SkipCachedFrame
NAL_SKIP_CACHED(00081F50, 0x10, 0x10)  // NAL_Packed16_SkipCachedFrame
NAL_SKIP_CACHED(000832F0, 0x10, 0x20)  // NAL_PosOri_SkipCachedFrame
#define NAL_SKIP_BLOCK(addr, cursor_align, stream_align, size, step)                                              \
    DECOMP_FUNC(addr) {                                                                                           \
        ctx.eax = decomp::NAL_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), \
                                        cursor_align, stream_align, size, step);                                  \
        ctx.esp += 4 + 0x10;                                                                                      \
    }
NAL_SKIP_BLOCK(0007D940, 4, 4, 0x0C, 0x0C)        // NAL_Float3_SkipBlock
NAL_SKIP_BLOCK(0007F760, 4, 4, 0x10, 0x10)        // NAL_Float4_SkipBlock
NAL_SKIP_BLOCK(00081B10, 0x10, 4, 0x10, 0x10)     // NAL_Quat_SkipBlock
NAL_SKIP_BLOCK(00082500, 0x10, 0x10, 0x20, 0x20)  // NAL_PositionOrientation_SkipBlock

// the trajectory position+orientation SkipBlock (stdcall: context, &cursor, &stream, frames)
DECOMP_FUNC(00082C30) {
    ctx.eax = decomp::NAL_PosOriB_SkipBlock(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                            decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// NAL_Float3_BeginBlock / NAL_Quat_BeginBlock (stdcall: context, &readers, &stream, frames)
DECOMP_FUNC(0007D730) {
    ctx.eax = decomp::NAL_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), 0x0C);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0007F550) {
    ctx.eax = decomp::NAL_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), 0x10);
    ctx.esp += 4 + 0x10;
}

// NAL_RLE8Int1_BeginBlock (stdcall: context, &readers, &stream, -)
DECOMP_FUNC(0007C5F0) {
    ctx.eax = decomp::NAL_RLE8Int1_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x10;
}

// NAL_RLE8Int1_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(0007C680) {
    ctx.eax = decomp::NAL_RLE8Int1_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                decomp::Arg(ctx, 5), decomp::Arg(ctx, 6));
    ctx.esp += 4 + 0x1C;
}

// NAL_RLE8Int1_SkipBlock / NAL_SignalCounter_SkipBlock (stdcall: context, &dst, &stream, -)
DECOMP_FUNC(0007C7A0) {
    ctx.eax = decomp::NAL_RunData_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0007C360) {
    const uint32_t context = decomp::Arg(ctx, 0);
    ctx.eax = decomp::NAL_RunData_SkipBlock(context, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::at<uint32_t>(context, 0x0C));
    ctx.esp += 4 + 0x10;
}

// NAL_Packed8Float1_SkipBlock (stdcall: context, &dst, &stream, bytes)
DECOMP_FUNC(0007D480) {
    ctx.eax = decomp::NAL_Packed8Float1_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.esp += 4 + 0x10;
}

// NAL_Packed8Quat_SkipBlock (stdcall: context, &cursor, &stream, -)
DECOMP_FUNC(00081FB0) {
    ctx.eax = decomp::NAL_QuatStream_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 1, 3);
    ctx.esp += 4 + 0x10;
}

// NAL_Packed16EntropyIKSpin_ApplyStatic (stdcall, four arguments), ApplyWraps (cdecl) and SkipBlock (stdcall:
// context, &cursor, -, -)
DECOMP_FUNC(00083A30) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_SkipStatic(decomp::Arg(ctx, 0), ctx.esp + 4, 0);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(00083AE0) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_SkipStatic(decomp::Arg(ctx, 0), ctx.esp + 4, 0);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00083690) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_SkipStatic(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 0x10;
}

// NAL_Packed8_DequantizeFloat4 (cdecl: out, in, -, -, record): the game's frame 0x30 bytes below the return
// address; eax, ecx and edx as it leaves them
DECOMP_FUNC(00080B30) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::NAL_Packed8_DequantizeFloat4(ctx.esp - 0x30, out, decomp::Arg(ctx, 1), decomp::Arg(ctx, 4));
    ctx.eax = decomp::at<uint32_t>(out, 0x0C);
    ctx.ecx = out;
    ctx.edx = decomp::at<uint32_t>(out, 8);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16_DequantizeFloat4 (cdecl: out, in, -, -, record)
DECOMP_FUNC(00081840) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::NAL_Packed16_DequantizeFloat4(out, decomp::Arg(ctx, 1), decomp::Arg(ctx, 4));
    ctx.eax = decomp::at<uint32_t>(out, 8);
    ctx.ecx = decomp::at<uint32_t>(out, 0x0C);
    ctx.edx = out;
    decomp::ReturnCdecl(ctx);
}

// NAL_Quat_Blend (stdcall: count, dst, a, b, t): the game's frame aligned to 16 below the saved ebp (the counter at
// +0x0c, the slerp's result at +0x10)
DECOMP_FUNC(0008C8E0) {
    const uint32_t esp = ctx.esp;
    const uint32_t frame = ((esp - 4) & ~0x0Fu) - 0x20;
    ctx.eax = decomp::NAL_Quat_Blend(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                     decomp::Arg(ctx, 4), false, 0, frame + 0x0C, frame + 0x10, frame);
    ctx.esp = esp + 4 + 0x14;
}

// NAL_Quat_BlendWeighted (stdcall: count, dst, a, b, &weights): the counter at +0x14, the weight at +0x1c, the
// slerp's result at +0x20
DECOMP_FUNC(0008C950) {
    const uint32_t esp = ctx.esp;
    const uint32_t frame = ((esp - 4) & ~0x0Fu) - 0x30;
    ctx.eax = decomp::NAL_Quat_Blend(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), 0, true,
                                     decomp::Arg(ctx, 4), frame + 0x14, frame + 0x20, frame);
    ctx.esp = esp + 4 + 0x14;
}
namespace decomp {
namespace {

// whether channel `ch` of the context's clip is active (set in the clip's +0x54 bit table)
bool ChannelActive(uint32_t context, uint32_t ch) {
    const int32_t bit = int32_t(ch);
    const int32_t word = (bit + ((bit >> 31) & 0x1F)) >> 5;
    const uint32_t table = at<uint32_t>(at<uint32_t>(context, 0), 0x54);
    return (at<uint32_t>(table, uint32_t(word) * 4) & (1u << (ch & 0x1F))) != 0;
}

void CopyWords(uint32_t dst, uint32_t src, uint32_t size) {
    for (uint32_t k = 0; k < size; k += 4) at<uint32_t>(dst, k) = at<uint32_t>(src, k);
}
}  // namespace

// NAL_EntropyFloat3_InitReaders / NAL_EntropyFloat4_InitReaders: `n` entropy readers (0x10 apart) set up at the
// stream's byte-length-prefixed component streams (each reader {data, 0, 0xff, run 0}; only a null address
// skipped); the four-reader one keeps the second and third lengths in the low byte of `length_slot`. The stream's
// slot
uint32_t NAL_Entropy_InitReaders(uint32_t readers, uint32_t stream, uint32_t n, uint32_t length_slot) {
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint8_t length = at<uint8_t>(p, 0);
        if (length_slot && (i == 1 || i == 2)) at<uint8_t>(length_slot, 0) = length;
        at<uint32_t>(stream, 0) = p + 1;
        if (const uint32_t r = readers + i * 0x10) {
            at<uint32_t>(r, 0) = p + 1;
            at<uint8_t>(r, 4) = 0;
            at<uint8_t>(r, 5) = 0xFF;
            at<uint16_t>(r, 6) = 0;
        }
        at<uint32_t>(stream, 0) += length;
    }
    return stream;
}

// NAL_SignalCounter_DecodeBlock: per active channel its RLE run data ({length, bytes}, aligned to 4) read by a
// reader in the game's frame (`reader`, its run cleared) into the dst cursor's byte column (count bytes, stride
// apart), the stream moved past it, dst and stream B (a slot read once) on by one. The channel index in the frame
// (`counter`). The group
uint32_t NAL_SignalCounter_DecodeBlock(uint32_t context, uint32_t dst, uint32_t stream, uint32_t count, uint32_t stride,
                                       uint32_t reader, uint32_t counter) {
    const uint32_t b = at<uint32_t>(context, 0x0C);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        uint32_t s = Align(at<uint32_t>(stream, 0), 4);
        at<uint32_t>(stream, 0) = s;
        const uint32_t length = at<uint32_t>(s, 0);
        const uint32_t d = at<uint32_t>(dst, 0);
        s += 4;
        at<uint32_t>(stream, 0) = s;
        at<uint32_t>(reader, 0) = s;
        at<uint8_t>(reader, 4) = 0;
        NAL_RleReader_ReadBytes(reader, d, stride, count);
        at<uint32_t>(stream, 0) += length;
        at<uint32_t>(dst, 0) += 1;
        at<uint32_t>(b, 0) += 1;
    }, [&] { at<uint32_t>(counter, 0) += 1; });
}

// NAL_Packed8Float1_DecodeBlock: stream A aligned to 4 (its slot left in the context's argument slot); per active
// channel `frames` bytes from the stream (aligned to 4 first) to the dst cursor's column, `stride` apart, and dst
// on by one; stream A 8 per channel. The group
uint32_t NAL_Packed8Float1_DecodeBlock(uint32_t context, uint32_t context_slot, uint32_t dst, uint32_t stream,
                                       uint32_t frames, uint32_t stride) {
    const uint32_t a = at<uint32_t>(context, 0x08);
    AlignSlot(a, 4);
    at<uint32_t>(context_slot, 0) = a;
    return ForActiveChannels(context, [&] {
        at<uint32_t>(stream, 0) = Align(at<uint32_t>(stream, 0), 4);
        uint32_t d = at<uint32_t>(dst, 0);
        for (int32_t n = int32_t(frames); n > 0; n--, d += stride) {
            at<uint8_t>(d, 0) = at<uint8_t>(at<uint32_t>(stream, 0), 0);
            at<uint32_t>(stream, 0) += 1;
        }
        at<uint32_t>(dst, 0) += 1;
    }, [&] { at<uint32_t>(at<uint32_t>(context_slot, 0), 0) += 8; });
}

// the raw DecodeBlock slots: the data cursor aligned to `data_align`; per active channel the stream aligned to
// `stream_align` and `frames` values of `size` bytes copied from it to the data cursor's column, `stride` apart,
// then the data cursor on by `size`. The channel index in the data cursor's argument slot. The group
uint32_t NAL_DecodeBlock(uint32_t context, uint32_t data, uint32_t stream, uint32_t frames, uint32_t stride,
                         uint32_t data_align, uint32_t stream_align, uint32_t size, uint32_t counter) {
    AlignSlot(data, data_align);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        at<uint32_t>(stream, 0) = Align(at<uint32_t>(stream, 0), stream_align);
        uint32_t d = at<uint32_t>(data, 0);
        for (int32_t n = int32_t(frames); n > 0; n--, d += stride) {
            CopyWords(d, at<uint32_t>(stream, 0), size);
            at<uint32_t>(stream, 0) += size;
        }
        at<uint32_t>(data, 0) += size;
    }, [&] { at<uint32_t>(counter, 0) += 1; });
}

// the raw DecodeFrames slots: the readers' cursor aligned to 4, dst to `dst_align`; per active channel `count`
// values of `size` bytes from its reader (a cursor at the readers' cursor) to the dst column, `stride` apart, the
// readers' cursor on by 4 and dst by `size`. The channel index in the readers' argument slot. The group
uint32_t NAL_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t count, uint32_t stride,
                          uint32_t dst_align, uint32_t size, uint32_t counter) {
    AlignSlot(readers, 4);
    AlignSlot(dst, dst_align);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        uint32_t d = at<uint32_t>(dst, 0);
        const uint32_t reader = at<uint32_t>(readers, 0);
        for (int32_t n = int32_t(count); n > 0; n--, d += stride) {
            CopyWords(d, at<uint32_t>(reader, 0), size);
            at<uint32_t>(reader, 0) += size;
        }
        at<uint32_t>(readers, 0) += 4;
        at<uint32_t>(dst, 0) += size;
    }, [&] { at<uint32_t>(counter, 0) += 1; });
}

// NAL_Packed8EntropyFloat4_SkipBlock / NAL_Packed16EntropyFloat4_SkipBlock / NAL_EntropyPosOri_SkipBlock: the
// cursor aligned (align 1: not at all), the static streams aligned (B + 4); per active channel four prefixed streams
// skipped at the stream cursor and the cursor on by `step`; stream A `a_step` per channel. The group
uint32_t NAL_EntropyStreams4_SkipBlock(uint32_t context, uint32_t cursor, uint32_t stream, uint32_t align, uint32_t step,
                                       uint32_t a_step) {
    if (align > 1) AlignSlot(cursor, align);
    const uint32_t a = AlignStaticAB(context);
    return ForActiveChannels(context, [&] {
        NAL_SkipPrefixedStreams4(stream);
        at<uint32_t>(cursor, 0) += step;
    }, [&] { at<uint32_t>(a, 0) += a_step; });
}

// NAL_EntropyFloat3_SkipBlock: the cursor aligned to 4, the static streams aligned (B + 4); per active channel
// three prefixed streams skipped at the stream cursor and the cursor on by 0x0c; stream A 4 per channel. The
// channel index in the context's argument slot. The group
uint32_t NAL_EntropyFloat3_SkipBlock(uint32_t context, uint32_t context_slot, uint32_t cursor, uint32_t stream) {
    AlignSlot(cursor, 4);
    const uint32_t a = AlignStaticAB(context);
    at<uint32_t>(context_slot, 0) = 0;
    return ForActiveChannels(context, [&] {
        for (int k = 0; k < 3; k++) {
            const uint32_t p = at<uint32_t>(stream, 0);
            at<uint32_t>(stream, 0) = at<uint8_t>(p, 0) + p + 1;
        }
        at<uint32_t>(cursor, 0) += 0x0C;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
        at<uint32_t>(context_slot, 0) += 1;
    });
}

// NAL_EntropyFloat1_DecodeFrames / NAL_EntropyQuat_DecodeFrames: the readers' and dst cursors aligned to 4 (16), the static streams aligned (B + 4,
// its first float the scale); per active channel `count` floats decoded by the reader at the readers' cursor
// (`decoder`, NAL_EntropyReader_DecodeFloats or NAL_QuatReader_DecodeFloatFrames, scaled by stream A's value times
// B's scale) to dst, `stride` apart, the readers' and dst cursors on; stream A 4 per channel. The channel index in the readers' argument slot. The group
uint32_t NAL_EntropyFloat1_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t count,
                                        uint32_t stride, uint32_t counter, uint32_t align, uint32_t decoder,
                                        uint32_t reader_step, uint32_t dst_step) {
    AlignSlot(readers, align);
    AlignSlot(dst, align);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        auto& x = t_ctx->xmm;
        x[0].f[0] = at<float>(at<uint32_t>(a, 0), 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        const float v = x[0].f[0] * at<float>(scale, 0);
        x[0].f[0] = v;
        CallRegs(decoder, {{&X86Context::ecx, at<uint32_t>(readers, 0)}}, {at<uint32_t>(dst, 0), stride, count, Bits(v)});
        at<uint32_t>(readers, 0) += reader_step;
        at<uint32_t>(dst, 0) += dst_step;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
        at<uint32_t>(counter, 0) += 1;
    });
}

// the entropy BeginBlock slots: the readers' cursor aligned to 4, the static streams aligned (B + 4); per active
// channel the reader set at the readers' cursor set up at the stream (NAL_Entropy_InitReaders, `n` readers) and
// the cursor on by n * 0x10; stream A `a_step` per channel. The channel index in the readers' argument slot. The group
uint32_t NAL_Entropy_BeginBlock(uint32_t context, uint32_t readers, uint32_t stream, uint32_t n, uint32_t a_step,
                                uint32_t counter) {
    AlignSlot(readers, 4);
    AlignStaticAB(context);
    const uint32_t a = at<uint32_t>(context, 0x08);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        NAL_Entropy_InitReaders(at<uint32_t>(readers, 0), stream, n, 0);
        at<uint32_t>(readers, 0) += n * 0x10;
    }, [&] {
        at<uint32_t>(a, 0) += a_step;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_Packed16Quat_DecodeFrames / NAL_Packed8Quat_DecodeFrames: the readers' cursor aligned to 16, dst to 2 (the
// byte one: not at all), the static streams aligned (B + 4, its first float the scale; the Packed16 one leaves the
// start in dst's argument slot); the decoder NAL_QuatReader_DecodeFrames (DecodeByteFrames, dst on by 3); per active channel `count` quaternions decoded
// by the reader at the readers' cursor (NAL_QuatReader_DecodeFrames, scaled by stream A's value times B's scale,
// with the deltas) to dst, `stride` apart, the readers' cursor on by 0x40 and dst by 8; stream A 4 per channel. The
// channel index in the readers' argument slot. The group
uint32_t NAL_Packed16Quat_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t deltas, uint32_t count,
                                       uint32_t stride, uint32_t dst_slot, uint32_t counter, uint32_t dst_align = 2,
                                       uint32_t decoder = 0x00086280, uint32_t dst_step = 8) {
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    AlignSlot(readers, 0x10);
    if (dst_align > 1) AlignSlot(dst, dst_align);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    if (dst_slot) at<uint32_t>(dst_slot, 0) = scale;
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        auto& x = t_ctx->xmm;
        x[0].f[0] = at<float>(at<uint32_t>(a, 0), 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        const float v = x[0].f[0] * at<float>(dst_slot ? at<uint32_t>(dst_slot, 0) : scale, 0);
        x[0].f[0] = v;
        CallRegs(decoder, {{&X86Context::ecx, at<uint32_t>(readers, 0)}}, {at<uint32_t>(dst, 0), stride, count, Bits(v), deltas});
        at<uint32_t>(readers, 0) += 0x40;
        at<uint32_t>(dst, 0) += dst_step;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_Float3_Evaluate / NAL_Quat_Evaluate / NAL_PositionOrientation_Evaluate: the cursor aligned to `align`; for each channel with an
// offset (>= 0, from the group's first channel) the cached `size` bytes (active: at the cursor, which moves on) or
// the defaults' at that offset copied to the pose at it (defaults + offset left in the context's argument slot, when
// given); an
// active channel without one only moves the cursor. With `a_step`, the static streams aligned first (B + 4; stream
// A's slot left in `a_slot`, when given) and stream A on by a_step per channel; with `b_step` too, B then aligned
// to 16 and on by b_step per active channel. The channel index (+ 1 after each) at `counter`, when given. The group
uint32_t NAL_Raw_Evaluate(uint32_t context, uint32_t context_slot, uint32_t pose, uint32_t cursor, uint32_t defaults,
                          uint32_t offsets, uint32_t align, uint32_t size, uint32_t a_step = 0, uint32_t a_slot = 0,
                          uint32_t b_step = 0, uint32_t counter = 0) {
    AlignSlot(cursor, align);
    const uint32_t a = at<uint32_t>(context, 0x08), b = at<uint32_t>(context, 0x0C);
    if (a_step) {
        AlignStaticAB(context);
        if (a_slot) at<uint32_t>(a_slot, 0) = a;
        if (b_step) AlignSlot(b, 0x10);
    }
    if (counter) at<uint32_t>(counter, 0) = 0;
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        if (int32_t(at<uint32_t>(offsets, (at<uint32_t>(group, 0x24) + uint32_t(i)) * 4)) >= 0) {
            const uint32_t ch = at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i);
            const uint32_t off = at<uint32_t>(offsets, ch * 4);
            if (context_slot) at<uint32_t>(context_slot, 0) = defaults + off;
            if (ChannelActive(context, ch)) {
                CopyWords(off + pose, at<uint32_t>(cursor, 0), size);
                at<uint32_t>(cursor, 0) += size;
                if (b_step) at<uint32_t>(b, 0) += b_step;
            } else {
                CopyWords(off + pose, context_slot ? at<uint32_t>(context_slot, 0) : defaults + off, size);
            }
        } else if (ChannelActive(context, at<uint32_t>(group, 0x24) + uint32_t(i))) {
            at<uint32_t>(cursor, 0) += size;
            if (b_step) at<uint32_t>(b, 0) += b_step;
        }
        if (a_step) at<uint32_t>(a, 0) += a_step;
        if (counter) at<uint32_t>(counter, 0) = uint32_t(i + 1);
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}

// the entropy DecodeBlock slots: the data cursor aligned to `align` (1: not at all), the static streams aligned (B
// + 4; stream A's old cursor kept, then B aligned to `b_align`); per active channel the class's DecodeChannelBlock
// (data cursor, stream, frames, stride, A's old cursor, B's aligned start, A, B), the data cursor on by `data_step`
// and B by `b_step`; stream A `a_step` per
// channel. The channel index at `counter`. The group
uint32_t NAL_Entropy_DecodeBlock(uint32_t context, uint32_t data, uint32_t stream, uint32_t frames, uint32_t stride,
                                 uint32_t align, uint32_t decoder, uint32_t data_step, uint32_t a_step, uint32_t counter,
                                 uint32_t b_align = 1, uint32_t b_step = 0) {
    if (align > 1) AlignSlot(data, align);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    const uint32_t start = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = start;
    const uint32_t old_a = at<uint32_t>(a, 0);
    at<uint32_t>(b, 0) = start + 4;
    AlignSlot(a, 4);
    if (b_align > 1) AlignSlot(b, b_align);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        Call(decoder, {at<uint32_t>(data, 0), stream, frames, stride, old_a, start, at<uint32_t>(a, 0), at<uint32_t>(b, 0)});
        at<uint32_t>(data, 0) += data_step;
        at<uint32_t>(b, 0) += b_step;
    }, [&] {
        at<uint32_t>(a, 0) += a_step;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_EntropyPosOri_BeginBlock / NAL_EntropyTrajPosOri_BeginBlock / NAL_Packed16EntropyIKSpin_BeginBlock: the
// readers' cursor aligned to 16, the static streams aligned (B + 4, stream A's old cursor kept, then B aligned to
// `b_align`); per active channel the class's BeginChannel (the readers at the cursor, stream, frames, A's old cursor,
// B's aligned start, A, B), the cursor on by `step` and B by `b_step`; stream A `a_step` per channel. The channel
// index at `counter`. The group
uint32_t NAL_EntropyPosOri_BeginBlock(uint32_t context, uint32_t readers, uint32_t stream, uint32_t frames,
                                      uint32_t decoder, uint32_t step, uint32_t a_step, uint32_t b_align, uint32_t b_step,
                                      uint32_t counter) {
    AlignSlot(readers, 0x10);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    const uint32_t start = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = start;
    const uint32_t old_a = at<uint32_t>(a, 0);
    at<uint32_t>(b, 0) = start + 4;
    AlignSlot(a, 4);
    if (b_align > 1) AlignSlot(b, b_align);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        Call(decoder, {at<uint32_t>(readers, 0), stream, frames, old_a, start, at<uint32_t>(a, 0), at<uint32_t>(b, 0)});
        at<uint32_t>(readers, 0) += step;
        at<uint32_t>(b, 0) += b_step;
    }, [&] {
        at<uint32_t>(a, 0) += a_step;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_EntropyQuat_BeginBlock: the readers' cursor aligned to 16, the static streams aligned (B + 4, its first float
// the scale); per active channel the byte-length-prefixed stream given to the reader at the cursor (when not null:
// NAL_QuatReader_Init with frames, stream A's value times B's scale, the data and 0), the stream moved past it and
// the cursor on by 0x40; stream A 4 per channel. The channel index at `counter`. The group
uint32_t NAL_EntropyQuat_BeginBlock(uint32_t context, uint32_t readers, uint32_t stream, uint32_t frames, uint32_t counter) {
    AlignSlot(readers, 0x10);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        const uint32_t reader = at<uint32_t>(readers, 0);
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint8_t length = at<uint8_t>(p, 0);
        at<uint32_t>(stream, 0) = p + 1;
        if (reader) {
            auto& x = t_ctx->xmm;
            x[0].f[0] = at<float>(at<uint32_t>(a, 0), 0);
            x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
            const float v = x[0].f[0] * at<float>(scale, 0);
            x[0].f[0] = v;
            CallRegs(0x000843C0, {{&X86Context::ecx, reader}}, {frames, Bits(v), p + 1, 0});
        }
        at<uint32_t>(stream, 0) += length;
        at<uint32_t>(readers, 0) += 0x40;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_EntropyFloat1_Evaluate: the cursor aligned to 4, the static streams aligned (B + 4; stream A's slot left in
// the context's argument slot); for each channel with an offset (>= 0) the cached float (active: at the cursor, which
// moves on) or the default at that offset copied to the pose at it; an active channel without one only moves the
// cursor; stream A 4 per channel. The group
uint32_t NAL_EntropyFloat1_Evaluate(uint32_t context, uint32_t context_slot, uint32_t pose, uint32_t cursor,
                                    uint32_t defaults, uint32_t offsets) {
    const uint32_t aligned = Align(at<uint32_t>(cursor, 0), 4);
    const uint32_t a = at<uint32_t>(context, 0x08), b = at<uint32_t>(context, 0x0C);
    at<uint32_t>(cursor, 0) = aligned;
    at<uint32_t>(b, 0) = Align(at<uint32_t>(b, 0), 4) + 4;
    AlignSlot(a, 4);
    at<uint32_t>(context_slot, 0) = a;
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        if (int32_t(at<uint32_t>(offsets, (at<uint32_t>(group, 0x24) + uint32_t(i)) * 4)) >= 0) {
            const uint32_t ch = at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i);
            const uint32_t off = at<uint32_t>(offsets, ch * 4);
            if (ChannelActive(context, ch)) {
                at<uint32_t>(off + pose, 0) = at<uint32_t>(at<uint32_t>(cursor, 0), 0);
                at<uint32_t>(cursor, 0) += 4;
            } else {
                at<uint32_t>(off + pose, 0) = at<uint32_t>(off + defaults, 0);
            }
        } else if (ChannelActive(context, at<uint32_t>(group, 0x24) + uint32_t(i))) {
            at<uint32_t>(cursor, 0) += 4;
        }
        at<uint32_t>(at<uint32_t>(context_slot, 0), 0) += 4;
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}
}  // namespace

// NAL_EntropyFloat3_InitReaders (cdecl: readers, &stream)
DECOMP_FUNC(0007EB40) {
    ctx.eax = decomp::NAL_Entropy_InitReaders(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 3, 0);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16EntropyIKSpin_DecodeBlock (stdcall: context, &data, -, -, -): as its SkipBlock
DECOMP_FUNC(00083600) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_SkipStatic(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 0x14;
}

// NAL_EntropyQuat_SkipBlock / NAL_Packed16Quat_SkipBlock (stdcall: context, &cursor, &stream, -)
DECOMP_FUNC(00081CB0) {
    ctx.eax = decomp::NAL_QuatStream_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x10, 0x10);
    ctx.esp += 4 + 0x10;
}

namespace decomp::exact {
static void NAL_QuatStream_SkipBlock(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 000820E0 mov ecx, [esp+0x08]
    c.edx = R32(c.ecx);  // 000820E4 mov edx, [ecx]
    Push(c, c.ebx);  // 000820E6 push ebx
    c.edx = c.edx + 1u;  // 000820E7 inc edx
    c.edx = c.edx & 0xFFFFFFFEu;  // 000820E8 and edx, 0xFFFFFFFE
    Push(c, c.esi);  // 000820EB push esi
    c.esi = R32(c.esp + 0xCu);  // 000820EC mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0xCu);  // 000820F0 mov eax, [esi+0x0C]
    Push(c, c.edi);  // 000820F3 push edi
    c.edi = R32(c.esi + 0x8u);  // 000820F4 mov edi, [esi+0x08]
    W32(c.ecx, c.edx);  // 000820F7 mov [ecx], edx
    c.ecx = R32(c.eax);  // 000820F9 mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 000820FB add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 000820FE and ecx, 0xFFFFFFFC
    c.ecx = c.ecx + 0x4u;  // 00082101 add ecx, 0x04
    W32(c.eax, c.ecx);  // 00082104 mov [eax], ecx
    c.edx = R32(c.edi);  // 00082106 mov edx, [edi]
    c.edx = c.edx + 0x3u;  // 00082108 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 0008210B and edx, 0xFFFFFFFC
    W32(c.edi, c.edx);  // 0008210E mov [edi], edx
    c.eax = R32(c.esi + 0x4u);  // 00082110 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082113 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 00082116 xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_00082169;  // 0008211A jle 0x00082169
    Push(c, c.ebp);  // 0008211C push ebp
    c.ecx = c.ecx;  // 0008211D lea ecx, [ecx]
loc_00082120:
    c.ecx = R32(c.eax + 0x24u);  // 00082120 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 00082123 add ecx, ebx
    c.eax = c.ecx;  // 00082125 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082127 cdq
    c.edx = c.edx & 0x1Fu;  // 00082128 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008212B add eax, edx
    c.edx = R32(c.esi);  // 0008212D mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 0008212F mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082132 and ecx, 0x1F
    c.ebp = 0x1u;  // 00082135 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 0008213A shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008213C sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 00082142 jz 0x0008215A
        c.ecx = R32(c.esp + 0x1Cu);  // 00082144 mov ecx, [esp+0x1C]
        c.eax = R32(c.ecx);  // 00082148 mov eax, [ecx]
        c.edx = uint32_t(R8(c.eax));  // 0008214A movzx edx, byte ptr [eax]
        c.eax = c.edx + c.eax * 1 + 0x1u;  // 0008214D lea eax, [edx+eax*1+0x01]
        W32(c.ecx, c.eax);  // 00082151 mov [ecx], eax
        c.eax = R32(c.esp + 0x18u);  // 00082153 mov eax, [esp+0x18]
        W32(c.eax, R32(c.eax) + 0x8u);  // 00082157 add dword ptr [eax], 0x08
    }
    W32(c.edi, R32(c.edi) + 0x4u);  // 0008215A add dword ptr [edi], 0x04
    c.eax = R32(c.esi + 0x4u);  // 0008215D mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082160 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 00082163 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_00082120;  // 00082166 jl 0x00082120
    c.ebp = Pop(c);  // 00082168 pop ebp
loc_00082169:
    c.edi = Pop(c);  // 00082169 pop edi
    c.esi = Pop(c);  // 0008216A pop esi
    c.ebx = Pop(c);  // 0008216B pop ebx
    return Ret(c, 0x10);  // 0008216C ret 0x10
}
}  // namespace decomp::exact
DECOMP_FUNC(000820E0) { decomp::exact::NAL_QuatStream_SkipBlock(ctx); }

// NAL_SignalCounter_DecodeBlock (stdcall: context, &dst, &stream, count, stride): the reader at esp-8, the channel
// index at esp-0x0c (below the return address)
DECOMP_FUNC(0007C2B0) {
    ctx.eax = decomp::NAL_SignalCounter_DecodeBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                    decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), ctx.esp - 8, ctx.esp - 0x0C);
    ctx.esp += 4 + 0x14;
}

// NAL_Packed8Float1_DecodeBlock (stdcall: context, &dst, &stream, frames, stride)
DECOMP_FUNC(0007D3E0) {
    ctx.eax = decomp::NAL_Packed8Float1_DecodeBlock(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                    decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    ctx.esp += 4 + 0x14;
}
#define NAL_DECODE_BLOCK(addr, data_align, stream_align, size)                                                    \
    DECOMP_FUNC(addr) {                                                                                           \
        ctx.eax = decomp::NAL_DecodeBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), \
                                          decomp::Arg(ctx, 4), data_align, stream_align, size, ctx.esp + 8);       \
        ctx.esp += 4 + 0x14;                                                                                      \
    }
NAL_DECODE_BLOCK(0007D880, 4, 4, 0x0C)        // NAL_Float3_DecodeBlock
NAL_DECODE_BLOCK(00081A50, 0x10, 4, 0x10)     // NAL_Quat_DecodeBlock
NAL_DECODE_BLOCK(00082450, 0x10, 0x10, 0x20)  // NAL_PositionOrientation_DecodeBlock
#define NAL_DECODE_FRAMES(addr, dst_align, size)                                                                  \
    DECOMP_FUNC(addr) {                                                                                           \
        ctx.eax = decomp::NAL_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 5), \
                                           decomp::Arg(ctx, 6), dst_align, size, ctx.esp + 0x0C);                 \
        ctx.esp += 4 + 0x1C;                                                                                      \
    }
NAL_DECODE_FRAMES(0007D7C0, 4, 0x0C)     // NAL_Float3_DecodeFrames
NAL_DECODE_FRAMES(00081990, 0x10, 0x10)  // NAL_Quat_DecodeFrames
NAL_DECODE_FRAMES(000823A0, 0x10, 0x20)  // NAL_PositionOrientation_DecodeFrames

// NAL_Packed8EntropyFloat4_SkipBlock / NAL_Packed16EntropyFloat4_SkipBlock / NAL_EntropyPosOri_SkipBlock (stdcall:
// context, &cursor, &stream, -)
DECOMP_FUNC(00080910) {
    ctx.eax = decomp::NAL_EntropyStreams4_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 1, 4, 0x0C);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(00081630) {
    ctx.eax = decomp::NAL_EntropyStreams4_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 2, 8, 0x0C);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0007FE20) {  // NAL_EntropyFloat4_SkipBlock
    ctx.eax = decomp::NAL_EntropyStreams4_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 4, 0x10, 4);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(00082680) {
    ctx.eax = decomp::NAL_EntropyStreams4_SkipBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 0x10, 0x20, 8);
    ctx.esp += 4 + 0x10;
}

// NAL_EntropyFloat4_InitReaders (cdecl: readers, &stream; the lengths in the second argument's low byte)
DECOMP_FUNC(00080D60) {
    ctx.eax = decomp::NAL_Entropy_InitReaders(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), 4, ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyFloat3_SkipBlock (stdcall: context, &cursor, &stream, -)
DECOMP_FUNC(0007DF70) {
    ctx.eax = decomp::NAL_EntropyFloat3_SkipBlock(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x10;
}

// NAL_EntropyFloat1_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(0007CA40) {
    ctx.eax = decomp::NAL_EntropyFloat1_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 5), decomp::Arg(ctx, 6), ctx.esp + 0x0C, 4, 0x0007CB10,
                                                     0x10, 4);
    ctx.esp += 4 + 0x1C;
}

// NAL_Packed16Quat_DecodeFrames (stdcall: context, &dst, &readers, deltas, -, count, stride)
DECOMP_FUNC(000861B0) {
    ctx.eax = decomp::NAL_Packed16Quat_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                    decomp::Arg(ctx, 3), decomp::Arg(ctx, 5), decomp::Arg(ctx, 6),
                                                    ctx.esp + 8, ctx.esp + 0x0C);
    ctx.esp += 4 + 0x1C;
}

// the entropy BeginBlock slots (stdcall: context, &readers, &stream, -)
DECOMP_FUNC(0007DB70) {  // NAL_EntropyFloat3_BeginBlock
    ctx.eax = decomp::NAL_Entropy_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 3, 4, ctx.esp + 8);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0007EA70) {  // NAL_Packed8EntropyFloat3_BeginBlock
    ctx.eax = decomp::NAL_Entropy_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 3, 0x0C, ctx.esp + 8);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(0007F9A0) {  // NAL_EntropyFloat4_BeginBlock
    ctx.eax = decomp::NAL_Entropy_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), 4, 4, ctx.esp + 8);
    ctx.esp += 4 + 0x10;
}

// NAL_EntropyQuat_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(000848A0) {
    ctx.eax = decomp::NAL_EntropyFloat1_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 5), decomp::Arg(ctx, 6), ctx.esp + 0x0C, 0x10,
                                                     0x00084970, 0x40, 0x10);
    ctx.esp += 4 + 0x1C;
}
#define NAL_ENTROPY_DECODE_BLOCK(addr, align, decoder, data_step, a_step, counter)                                \
    DECOMP_FUNC(addr) {                                                                                           \
        ctx.eax = decomp::NAL_Entropy_DecodeBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),    \
                                                  decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), align, decoder, data_step, \
                                                  a_step, counter);                                               \
        ctx.esp += 4 + 0x14;                                                                                      \
    }
NAL_ENTROPY_DECODE_BLOCK(0007E480, 1, 0x0007E550, 3, 0x0C, ctx.esp - 8)        // NAL_Packed8EntropyFloat3_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(0007DD80, 4, 0x0007DE50, 0x0C, 4, ctx.esp + 8)        // NAL_EntropyFloat3_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(0007EED0, 2, 0x0007EFA0, 6, 0x0C, ctx.esp + 8)        // NAL_Packed16EntropyFloat3_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(0007FBE0, 4, 0x0007FCB0, 0x10, 4, ctx.esp + 8)        // NAL_EntropyFloat4_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(000811C0, 2, 0x00081290, 8, 0x0C, ctx.esp + 8)        // NAL_Packed16EntropyFloat4_DecodeBlock
NAL_ENTROPY_DECODE_BLOCK(000853B0, 0x10, 0x00085480, 0x20, 8, ctx.esp + 8)     // NAL_EntropyPosOri_DecodeBlock

// NAL_EntropyTrajPosOri_SkipBlock (stdcall: context, &cursor, &stream, -); the index a local 8 below the return
// address
namespace decomp::exact {
// NAL_EntropyTrajPosOri_SkipBlock: the cursor aligned to 16, the static streams aligned (B + 4, then B to 16); per
// active channel four prefixed streams skipped at the stream cursor, the cursor and B on by 0x20; stream A 8 per
// channel. The channel index at `counter`. The group
static void NAL_EntropyTrajPosOri_SkipBlock(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00083000 sub esp, 0x08
    c.eax = R32(c.esp + 0x10u);  // 00083003 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 00083007 mov ecx, [eax]
    Push(c, c.ebx);  // 00083009 push ebx
    c.ecx = c.ecx + 0xFu;  // 0008300A add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 0008300D and ecx, 0xFFFFFFF0
    Push(c, c.ebp);  // 00083010 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00083011 mov ebp, [esp+0x14]
    c.ebx = R32(c.ebp + 0x8u);  // 00083015 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 00083018 push esi
    c.esi = R32(c.ebp + 0xCu);  // 00083019 mov esi, [ebp+0x0C]
    W32(c.eax, c.ecx);  // 0008301C mov [eax], ecx
    Push(c, c.edi);  // 0008301E push edi
    c.edi = R32(c.esi);  // 0008301F mov edi, [esi]
    c.edi = c.edi + 0x3u;  // 00083021 add edi, 0x03
    c.edi = c.edi & 0xFFFFFFFCu;  // 00083024 and edi, 0xFFFFFFFC
    W32(c.esi, c.edi);  // 00083027 mov [esi], edi
    c.edx = R32(c.ebx);  // 00083029 mov edx, [ebx]
    c.eax = c.edi + 0x4u;  // 0008302B lea eax, [edi+0x04]
    W32(c.esi, c.eax);  // 0008302E mov [esi], eax
    c.ecx = R32(c.ebx);  // 00083030 mov ecx, [ebx]
    c.ecx = c.ecx + 0x3u;  // 00083032 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00083035 and ecx, 0xFFFFFFFC
    W32(c.esp + 0x14u, c.edx);  // 00083038 mov [esp+0x14], edx
    W32(c.ebx, c.ecx);  // 0008303C mov [ebx], ecx
    c.edx = R32(c.esi);  // 0008303E mov edx, [esi]
    c.edx = c.edx + 0xFu;  // 00083040 add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 00083043 and edx, 0xFFFFFFF0
    W32(c.esi, c.edx);  // 00083046 mov [esi], edx
    c.eax = R32(c.ebp + 0x4u);  // 00083048 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 0008304B mov ecx, [eax+0x28]
    c.edx = 0u;  // 0008304E xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 00083052 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_000830C7;  // 00083056 jle 0x000830C7
loc_00083058:
    c.ecx = R32(c.eax + 0x24u);  // 00083058 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.edx;  // 0008305B add ecx, edx
    c.eax = c.ecx;  // 0008305D mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008305F cdq
    c.edx = c.edx & 0x1Fu;  // 00083060 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00083063 add eax, edx
    c.edx = R32(c.ebp);  // 00083065 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 00083068 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0008306B and ecx, 0x1F
    c.ebp = 0x1u;  // 0008306E mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00083073 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00083075 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0008307B jz 0x000830A9
        c.eax = R32(c.esi);  // 0008307D mov eax, [esi]
        c.ecx = R32(c.ebx);  // 0008307F mov ecx, [ebx]
        c.edx = R32(c.esp + 0x14u);  // 00083081 mov edx, [esp+0x14]
        Push(c, c.eax);  // 00083085 push eax
        c.eax = R32(c.esp + 0x2Cu);  // 00083086 mov eax, [esp+0x2C]
        Push(c, c.ecx);  // 0008308A push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0008308B mov ecx, [esp+0x2C]
        Push(c, c.edi);  // 0008308F push edi
        Push(c, c.edx);  // 00083090 push edx
        Push(c, c.eax);  // 00083091 push eax
        Push(c, c.ecx);  // 00083092 push ecx
        CallAt(c, 0x000809D0, 0x00083098);  // 00083093 call 0x000809D0
        c.eax = R32(c.esp + 0x38u);  // 00083098 mov eax, [esp+0x38]
        W32(c.eax, R32(c.eax) + 0x20u);  // 0008309C add dword ptr [eax], 0x20
        c.eax = R32(c.esi);  // 0008309F mov eax, [esi]
        c.esp = c.esp + 0x18u;  // 000830A1 add esp, 0x18
        c.eax = c.eax + 0x20u;  // 000830A4 add eax, 0x20
        W32(c.esi, c.eax);  // 000830A7 mov [esi], eax
    }
    c.eax = R32(c.ebx);  // 000830A9 mov eax, [ebx]
    c.ebp = R32(c.esp + 0x1Cu);  // 000830AB mov ebp, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 000830AF mov edx, [esp+0x10]
    c.eax = c.eax + 0x8u;  // 000830B3 add eax, 0x08
    W32(c.ebx, c.eax);  // 000830B6 mov [ebx], eax
    c.eax = R32(c.ebp + 0x4u);  // 000830B8 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000830BB mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 000830BE inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 000830C1 mov [esp+0x10], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00083058;  // 000830C5 jl 0x00083058
loc_000830C7:
    c.edi = Pop(c);  // 000830C7 pop edi
    c.esi = Pop(c);  // 000830C8 pop esi
    c.ebp = Pop(c);  // 000830C9 pop ebp
    c.ebx = Pop(c);  // 000830CA pop ebx
    c.esp = c.esp + 0x8u;  // 000830CB add esp, 0x08
    return Ret(c, 0x10);  // 000830CE ret 0x10
}
}  // namespace decomp::exact
DECOMP_FUNC(00083000) { decomp::exact::NAL_EntropyTrajPosOri_SkipBlock(ctx); }

// NAL_EntropyPosOri_BeginBlock / NAL_EntropyTrajPosOri_BeginBlock (stdcall: context, &readers, stream, frames); the
// index in &readers' slot (the trajectory one: a local 8 below the return address)
DECOMP_FUNC(00085170) {
    ctx.eax = decomp::NAL_EntropyPosOri_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                                   0x000856E0, 0x70, 8, 1, 0, ctx.esp + 8);
    ctx.esp += 4 + 0x10;
}

DECOMP_FUNC(00085600) {
    ctx.eax = decomp::NAL_EntropyPosOri_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                                   0x000856E0, 0x70, 8, 0x10, 0x20, ctx.esp - 8);
    ctx.esp += 4 + 0x10;
}

// NAL_Packed16EntropyIKSpin_BeginBlock (stdcall: context, &readers, stream, frames); the index a local 8 below the
// return address
DECOMP_FUNC(00086850) {
    ctx.eax = decomp::NAL_EntropyPosOri_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                                   0x00086920, 0xC0, 0x14, 1, 1, ctx.esp - 8);
    ctx.esp += 4 + 0x10;
}

// NAL_EntropyTrajPosOri_ApplyStatic (stdcall: context, pose, flag, offsets)
namespace decomp::exact {
// NAL_EntropyTrajPosOri_ApplyStatic: the static streams aligned (B + 4, then to 16); for each channel its offset
// (from the group's first channel) left in the context's argument slot; an active one with an offset (>= 0) gets
// the 0x20 bytes at B copied to the pose at it unless the flag is set; B on by 0x20 per active channel, stream A 8
// per channel. The group
static void NAL_EntropyTrajPosOri_ApplyStatic(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00083200 sub esp, 0x08
    Push(c, c.ebx);  // 00083203 push ebx
    Push(c, c.ebp);  // 00083204 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00083205 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp + 0x8u);  // 00083209 mov eax, [ebp+0x08]
    Push(c, c.edi);  // 0008320C push edi
    c.edi = R32(c.ebp + 0xCu);  // 0008320D mov edi, [ebp+0x0C]
    c.ecx = R32(c.edi);  // 00083210 mov ecx, [edi]
    c.ecx = c.ecx + 0x3u;  // 00083212 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00083215 and ecx, 0xFFFFFFFC
    c.ecx = c.ecx + 0x4u;  // 00083218 add ecx, 0x04
    W32(c.edi, c.ecx);  // 0008321B mov [edi], ecx
    c.edx = R32(c.eax);  // 0008321D mov edx, [eax]
    c.edx = c.edx + 0x3u;  // 0008321F add edx, 0x03
    W32(c.esp + 0x10u, c.eax);  // 00083222 mov [esp+0x10], eax
    c.edx = c.edx & 0xFFFFFFFCu;  // 00083226 and edx, 0xFFFFFFFC
    W32(c.eax, c.edx);  // 00083229 mov [eax], edx
    c.eax = R32(c.edi);  // 0008322B mov eax, [edi]
    c.eax = c.eax + 0xFu;  // 0008322D add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00083230 and eax, 0xFFFFFFF0
    W32(c.edi, c.eax);  // 00083233 mov [edi], eax
    c.eax = R32(c.ebp + 0x4u);  // 00083235 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083238 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 0008323B xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0xCu, c.edi);  // 0008323F mov [esp+0x0C], edi
    if (int32_t(ua) <= 0) goto loc_000832E6;  // 00083243 jle 0x000832E6
    Push(c, c.esi);  // 00083249 push esi
    c.ebx = c.ebx;  // 0008324A lea ebx, [ebx]
loc_00083250:
    c.ecx = R32(c.eax + 0x24u);  // 00083250 mov ecx, [eax+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00083253 mov edx, [esp+0x28]
    c.ecx = c.ecx + c.ebx;  // 00083257 add ecx, ebx
    c.eax = R32(c.edx + c.ecx * 4);  // 00083259 mov eax, [edx+ecx*4]
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.eax);  // 0008325E mov [esp+0x1C], eax
    if (int32_t(ua) < 0) goto loc_000832A4;  // 00083262 jl 0x000832A4
    c.eax = c.ecx;  // 00083264 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00083266 cdq
    c.edx = c.edx & 0x1Fu;  // 00083267 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008326A add eax, edx
    c.edx = R32(c.ebp);  // 0008326C mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 0008326F mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00083272 and ecx, 0x1F
    c.esi = 0x1u;  // 00083275 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0008327A shl esi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008327C sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.esi) == 0) goto loc_000832A4;  // 00083282 jz 0x000832A4
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x24u)));  // 00083284 mov al, byte ptr [esp+0x24]
    ua = (c.eax & 0xFF);
    c.esi = R32(c.edi);  // 0008328A mov esi, [edi]
    if (ua != 0) goto loc_000832A4;  // 0008328C jnz 0x000832A4
    c.ecx = R32(c.esp + 0x1Cu);  // 0008328E mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 00083292 mov eax, [esp+0x20]
    c.edi = c.ecx + c.eax * 1;  // 00083296 lea edi, [ecx+eax*1]
    c.ecx = 0x8u;  // 00083299 mov ecx, 0x08
    x86_rep_movs(c, kernel::g_base, 4);  // 0008329E rep movsd
    c.edi = R32(c.esp + 0x10u);  // 000832A0 mov edi, [esp+0x10]
loc_000832A4:
    c.edx = R32(c.ebp + 0x4u);  // 000832A4 mov edx, [ebp+0x04]
    c.ecx = R32(c.edx + 0x24u);  // 000832A7 mov ecx, [edx+0x24]
    c.ecx = c.ecx + c.ebx;  // 000832AA add ecx, ebx
    c.eax = c.ecx;  // 000832AC mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000832AE cdq
    c.edx = c.edx & 0x1Fu;  // 000832AF and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000832B2 add eax, edx
    c.edx = R32(c.ebp);  // 000832B4 mov edx, [ebp]
    c.edx = R32(c.edx + 0x54u);  // 000832B7 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000832BA and ecx, 0x1F
    c.esi = 0x1u;  // 000832BD mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 000832C2 shl esi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000832C4 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.esi) != 0) {  // 000832CA jz 0x000832CF
        W32(c.edi, R32(c.edi) + 0x20u);  // 000832CC add dword ptr [edi], 0x20
    }
    c.eax = R32(c.esp + 0x14u);  // 000832CF mov eax, [esp+0x14]
    W32(c.eax, R32(c.eax) + 0x8u);  // 000832D3 add dword ptr [eax], 0x08
    c.eax = R32(c.ebp + 0x4u);  // 000832D6 mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000832D9 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 000832DC inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_00083250;  // 000832DF jl 0x00083250
    c.esi = Pop(c);  // 000832E5 pop esi
loc_000832E6:
    c.edi = Pop(c);  // 000832E6 pop edi
    c.ebp = Pop(c);  // 000832E7 pop ebp
    c.ebx = Pop(c);  // 000832E8 pop ebx
    c.esp = c.esp + 0x8u;  // 000832E9 add esp, 0x08
    return Ret(c, 0x10);  // 000832EC ret 0x10
}
}  // namespace decomp::exact
DECOMP_FUNC(00083200) { decomp::exact::NAL_EntropyTrajPosOri_ApplyStatic(ctx); }

// NAL_EntropyQuat_BeginBlock (stdcall: context, &readers, &stream, frames); the index a local 4 below the return
// address
DECOMP_FUNC(000842E0) {
    ctx.eax = decomp::NAL_EntropyQuat_BeginBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                                 ctx.esp - 4);
    ctx.esp += 4 + 0x10;
}

// NAL_EntropyFloat1_Evaluate (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(0007D0B0) {
    ctx.eax = decomp::NAL_EntropyFloat1_Evaluate(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                 decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    ctx.esp += 4 + 0x14;
}

// NAL_PositionOrientation_Evaluate (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(00082580) {
    ctx.eax = decomp::NAL_Raw_Evaluate(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                       decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), 0x10, 0x20);
    ctx.esp += 4 + 0x14;
}

// NAL_Float3_Evaluate (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(0007D9C0) {
    ctx.eax = decomp::NAL_Raw_Evaluate(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                       decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), 4, 0x0C);
    ctx.esp += 4 + 0x14;
}
namespace decomp {
namespace {

// shufps: lanes 0-1 from a, 2-3 from b, by the two-bit fields of imm
X86Xmm Shufps(const X86Xmm& a, const X86Xmm& b, uint32_t imm) {
    X86Xmm r;
    r.u[0] = a.u[imm & 3];
    r.u[1] = a.u[(imm >> 2) & 3];
    r.u[2] = b.u[(imm >> 4) & 3];
    r.u[3] = b.u[(imm >> 6) & 3];
    return r;
}

X86Xmm Vec(uint32_t addr) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = at<uint32_t>(addr, uint32_t(i) * 4);
    return r;
}
}  // namespace

// Byte3_ToQuat: x, y, z = the signed bytes (ecx) times [0x0083ec60], w = sqrt(|[0x007c2190] - x*x - y*y - z*z|)
// (exactly 1 when that is [0x007c2160]: the value itself, else through 1/sqrt and one Newton step with [0x007c2140]
// and [0x007c2150]), written aligned to out; `frame` is the game's 16-aligned frame (two vectors). xmm0-xmm4 as the
// game leaves them
void Byte3_ToQuat(uint32_t in, uint32_t out, uint32_t frame) {
    auto& x = t_ctx->xmm;
    const float b0 = float(int32_t(int8_t(at<uint8_t>(in, 0))));
    const float b2 = float(int32_t(int8_t(at<uint8_t>(in, 2))));
    x[0].f[0] = g(0x0083EC60);
    x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    x[1].f[0] = b0;
    const float b1 = float(int32_t(int8_t(at<uint8_t>(in, 1))));
    x[0] = Shufps(x[0], x[0], 0x00);
    x[2].f[0] = b2;
    at<float>(frame, 8) = x[2].f[0];
    at<float>(frame, 0x0C) = x[1].f[0];
    x[2].f[0] = b1;
    at<float>(frame, 4) = x[2].f[0];
    at<float>(frame, 0) = x[1].f[0];
    x[1] = Vec(frame);
    for (int i = 0; i < 4; i++) {
        const float v = x[1].f[i] * x[0].f[i];
        x[1].f[i] = v;
    }
    x[0] = x[1];
    for (int i = 0; i < 4; i++) {
        const float v = x[0].f[i] * x[1].f[i];
        x[0].f[i] = v;
    }
    x[2] = Shufps(x[0], x[0], 0xAA);
    x[3] = Shufps(x[0], x[0], 0x55);
    const float s1 = x[0].f[0] + x[3].f[0];
    x[0].f[0] = s1;
    const float s2 = x[0].f[0] + x[2].f[0];
    x[0].f[0] = s2;
    x[2] = Vec(0x007C2190);
    const float d = x[2].f[0] - x[0].f[0];
    x[2].f[0] = d;
    x[0] = Vec(0x007C2100);
    for (int i = 0; i < 4; i++) x[0].u[i] = ~x[0].u[i] & x[2].u[i];
    x[2] = Vec(0x007C2160);
    const bool equal = x[0].f[0] == x[2].f[0] || std::isnan(x[0].f[0]) || std::isnan(x[2].f[0]);
    for (int i = 0; i < 4; i++) at<uint32_t>(frame, uint32_t(i) * 4) = x[0].u[i];
    if (equal) {
        for (uint32_t k = 0; k < 0x10; k += 4) at<uint32_t>(frame + 0x10, k) = at<uint32_t>(frame, k);
        x[0] = Vec(frame + 0x10);
    } else {
        x[3] = Vec(0x007C2150);
        for (int i = 0; i < 4; i++) at<uint32_t>(frame + 0x10, uint32_t(i) * 4) = x[0].u[i];
        x[2].f[0] = 1.0f / std::sqrt(x[0].f[0]);
        at<float>(frame + 0x10, 0) = x[2].f[0];
        x[2] = Vec(frame + 0x10);
        const float m1 = x[0].f[0] * x[2].f[0];
        x[0].f[0] = m1;
        x[4] = x[0];
        const float m2 = x[4].f[0] * x[2].f[0];
        x[4].f[0] = m2;
        x[2] = Vec(0x007C2140);
        const float m3 = x[2].f[0] - x[4].f[0];
        x[2].f[0] = m3;
        const float m4 = x[2].f[0] * x[0].f[0];
        x[2].f[0] = m4;
        x[0] = x[2];
        const float m5 = x[0].f[0] * x[3].f[0];
        x[0].f[0] = m5;
    }
    x[2] = Shufps(x[1], x[0], 0x02);
    x[0] = Shufps(x[1], x[1], 0x10);
    x[0] = Shufps(x[0], x[2], 0x88);
    for (int i = 0; i < 4; i++) at<uint32_t>(out, uint32_t(i) * 4) = x[0].u[i];
}

// NAL_EntropyPosOri_BeginChannel: three entropy readers at r + 0x40 set up at the stream's first three prefixed
// streams, then the quaternion reader at r (when r is not null) at the fourth (NAL_QuatReader_Init: frames, the
// scale (*A + 4) * *B, the data, 0), the stream moved past it. eax as the game leaves it (the fourth length, or the
// stream when r is null)
uint32_t NAL_EntropyPosOri_BeginChannel(uint32_t r, uint32_t stream, uint32_t frames, uint32_t b_start, uint32_t a) {
    NAL_Entropy_InitReaders(r + 0x40, stream, 3, 0);
    const uint32_t p = at<uint32_t>(stream, 0);
    const uint8_t length = at<uint8_t>(p, 0);
    at<uint32_t>(stream, 0) = p + 1;
    if (r == 0) {
        at<uint32_t>(stream, 0) += length;
        return at<uint32_t>(stream, 0);
    }
    auto& x = t_ctx->xmm;
    x[0].f[0] = at<float>(a, 4);
    x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    const float v = x[0].f[0] * at<float>(b_start, 0);
    x[0].f[0] = v;
    CallRegs(0x000843C0, {{&X86Context::ecx, r}}, {frames, Bits(v), p + 1, 0});
    at<uint32_t>(stream, 0) += length;
    return length;
}

// NAL_EntropyFloat1_DecodeBlock: the data cursor aligned to 4, the static streams aligned (B + 4, its first float
// the scale, kept in the frame at -0x14); per active channel the prefixed stream read by an entropy reader in the
// game's frame (at -0x10: {data, 0, 0xff, run 0}, its previous values left as they are) through
// NAL_EntropyReader_DecodeFloats (frames floats to the data cursor, stride apart, scaled by stream A's value times
// B's scale), the stream moved past it and the data cursor on by 4; stream A 4 per channel. The channel index in
// &data's argument slot. `frame` is the game's esp at entry. The group
uint32_t NAL_EntropyFloat1_DecodeBlock(uint32_t context, uint32_t data, uint32_t stream, uint32_t frames, uint32_t stride,
                                       uint32_t frame, uint32_t counter) {
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    AlignSlot(data, 4);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(frame - 0x14, 0) = scale;
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    at<uint32_t>(counter, 0) = 0;
    const uint32_t reader = frame - 0x10;
    return ForActiveChannels(context, [&] {
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint8_t length = at<uint8_t>(p, 0);
        const uint32_t d = at<uint32_t>(data, 0);
        at<uint32_t>(stream, 0) = p + 1;
        auto& x = t_ctx->xmm;
        x[0].f[0] = at<float>(at<uint32_t>(a, 0), 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        at<uint32_t>(reader, 0) = p + 1;
        at<uint8_t>(reader, 4) = 0;
        at<uint16_t>(reader, 6) = 0;
        const float v = x[0].f[0] * at<float>(scale, 0);
        x[0].f[0] = v;
        at<uint8_t>(reader, 5) = 0xFF;
        const uint32_t esp = t_ctx->esp;
        t_ctx->esp = frame - 0x24;
        CallRegs(0x0007CB10, {{&X86Context::ecx, reader}}, {d, stride, frames, Bits(v)});
        t_ctx->esp = esp;
        at<uint32_t>(stream, 0) += length;
        at<uint32_t>(data, 0) += 4;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_Packed8EntropyFloat3_DecodeFrames: the readers' cursor aligned to 4, the static streams aligned (B + 4, its
// first float the block scale; stream A's unaligned start kept); per active channel NAL_Packed8EntropyFloat3_
// DecodeChannelFrames (`channel`: reader, dst, buffer, arg5, count, stride, A's start, block scale, A, B), the readers'
// cursor on by `reader_step` and dst by `dst_step`; stream A 12 per channel. The channel index in the readers' argument slot.
// The int16 ones align dst to `dst_align` first and keep the block scale in dst's argument slot; the IK spin one
// aligns the readers to 16, moves stream B on by `b_step` per active channel and A by `a_step`. The group
uint32_t NAL_PackedEntropyFloat3_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t buffer,
                                              uint32_t arg5, uint32_t count, uint32_t stride, uint32_t counter,
                                              uint32_t channel, uint32_t dst_step, uint32_t reader_step = 0x30,
                                              uint32_t dst_align = 1, uint32_t scale_slot = 0, uint32_t reader_align = 4,
                                              uint32_t a_step = 0x0C, uint32_t b_step = 0) {
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    AlignSlot(readers, reader_align);
    if (dst_align > 1) AlignSlot(dst, dst_align);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale;
    const uint32_t a_start = at<uint32_t>(a, 0);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    if (scale_slot) at<uint32_t>(scale_slot, 0) = scale;
    at<uint32_t>(counter, 0) = 0;
    return ForActiveChannels(context, [&] {
        Call(channel, {at<uint32_t>(readers, 0), at<uint32_t>(dst, 0), buffer, arg5, count, stride, a_start, scale,
                       at<uint32_t>(a, 0), at<uint32_t>(b, 0)});
        at<uint32_t>(readers, 0) += reader_step;
        at<uint32_t>(dst, 0) += dst_step;
        if (b_step) at<uint32_t>(b, 0) += b_step;
    }, [&] {
        at<uint32_t>(a, 0) += a_step;
        at<uint32_t>(counter, 0) += 1;
    });
}

// NAL_PosOri_Blend / NAL_PosOri_BlendWeighted (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp):
// per 32-byte value the position a * (1 - t) + b * t, the quaternion Quat_Slerp(a, b, t) into the game's frame (16
// aligned) and copied; the a and b argument slots move on by 0x20, the weighted one takes t from *weights (on by 4).
// eax as the game leaves it
uint32_t NAL_PosOri_Blend(uint32_t esp, bool weighted) {
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    if (!weighted) {
        const float t0 = at<float>(esp, 0x14);
        const float omt0 = g(0x0083EB20) - t0;
        set(2, omt0);
        set(5, t0);
    }
    if (count <= 0) return uint32_t(count);
    const uint32_t frame = ((esp - 4) & ~0x0Fu) - 0x40;  // the game's esp after its pushes
    uint32_t dst = at<uint32_t>(esp, 8);
    for (int32_t n = count; n != 0; n--) {
        const uint32_t a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
        float t;
        if (weighted) {
            const uint32_t w = at<uint32_t>(esp, 0x14);
            const uint32_t p = at<uint32_t>(w, 0);
            t = at<float>(p, 0);
            at<uint32_t>(w, 0) = p + 4;
            const float omt = g(0x0083EB20) - t;
            const float px = at<float>(a, 0x10) * omt;
            const float qx = at<float>(b, 0x10) * t;
            const float py = at<float>(a, 0x14) * omt;
            const float pz = omt * at<float>(a, 0x18);
            const float qy = at<float>(b, 0x14) * t;
            const float x0 = px + qx;
            const float qz = t * at<float>(b, 0x18);
            const float y0 = py + qy;
            const float z0 = pz + qz;
            set(0, z0), set(1, qz), set(2, x0), set(3, y0), set(4, qx), set(5, qy);
            at<float>(dst, 0x10) = x0;
            at<float>(dst, 0x14) = y0;
            at<float>(dst, 0x18) = z0;
        } else {
            t = at<float>(esp, 0x14);
            const float omt = g(0x0083EB20) - t;
            const float px = at<float>(a, 0x10) * omt;
            const float qx = at<float>(b, 0x10) * t;
            const float py = at<float>(a, 0x14) * omt;
            const float pz = omt * at<float>(a, 0x18);
            const float qy = at<float>(b, 0x14) * t;
            const float qz = t * at<float>(b, 0x18);
            const float x0 = px + qx;
            const float y0 = py + qy;
            const float z0 = pz + qz;
            set(0, x0), set(1, y0), set(2, z0), set(3, qx), set(4, qy), set(5, qz);
            at<float>(dst, 0x10) = x0;
            at<float>(dst, 0x14) = y0;
            at<float>(dst, 0x18) = z0;
        }
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = frame;
        const uint32_t q = Call(0x0001C3B0, {frame + 0x30, a, b, Bits(t)});
        t_ctx->esp = saved;
        for (uint32_t k = 0; k < 4; k++) at<uint32_t>(dst, k * 4) = at<uint32_t>(q, k * 4);
        at<uint32_t>(esp, 0x0C) = a + 0x20;
        at<uint32_t>(esp, 0x10) = b + 0x20;
        dst += 0x20;
    }
    return 0;
}

// NAL_TrajPosOri_ApplyWraps (cdecl: context, dst, current, wraps, skip, offsets; `esp` the entry esp): stream B
// aligned to 16 (its and A's old cursors kept); per active channel with an offset (>= 0) NAL_Trajectory_
// AccumulateRoot2 (dst + offset, current + offset, wraps, A's start, B's start, A, B, skip), then B on by 0x20 per
// active channel. Stream A's slot left in the context's argument slot. The entropy one (NAL_EntropyTrajPosOri_
// ApplyWraps) first aligns the static streams (B + 4: its aligned start passed for B's; A's start before its
// alignment), calls NAL_Trajectory_AccumulateRoot and moves A on by 8 per channel. The group
uint32_t NAL_TrajPosOri_ApplyWraps(uint32_t esp, bool entropy = false) {
    const uint32_t context = at<uint32_t>(esp, 4);
    const uint32_t a = at<uint32_t>(context, 0x08), b = at<uint32_t>(context, 0x0C);
    uint32_t a_start, b_start;
    if (entropy) {
        b_start = Align(at<uint32_t>(b, 0), 4);
        at<uint32_t>(b, 0) = b_start;
        a_start = at<uint32_t>(a, 0);
        at<uint32_t>(b, 0) = b_start + 4;
        AlignSlot(a, 4);
        at<uint32_t>(esp, 4) = a;
    } else {
        at<uint32_t>(esp, 4) = a;
        a_start = at<uint32_t>(a, 0);
        b_start = at<uint32_t>(b, 0);
    }
    at<uint32_t>(b, 0) = Align(at<uint32_t>(b, 0), 0x10);
    at<uint32_t>(esp - 4, 0) = a_start;
    at<uint32_t>(esp - 8, 0) = b_start;
    const uint32_t offsets = at<uint32_t>(esp, 0x18);
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        const uint32_t ch = at<uint32_t>(group, 0x24) + uint32_t(i);
        if (int32_t(at<uint32_t>(offsets, ch * 4)) >= 0 && ChannelActive(context, ch)) {
            const uint32_t off = at<uint32_t>(offsets, (at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i)) * 4);
            // the game's esp (its frame's temporaries feed the callee's never-written w)
            const uint32_t saved = t_ctx->esp;
            t_ctx->esp = esp - 0x18;
            Call(entropy ? 0x0008D3F0 : 0x0008D2D0, {at<uint32_t>(esp, 8) + off, at<uint32_t>(esp, 0x0C) + off, at<uint32_t>(esp, 0x10), a_start,
                              b_start, at<uint32_t>(a, 0), at<uint32_t>(b, 0), at<uint32_t>(esp, 0x14)});
            t_ctx->esp = saved;
        }
        if (ChannelActive(context, at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i))) at<uint32_t>(b, 0) += 0x20;
        if (entropy) at<uint32_t>(a, 0) += 8;
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}

// NAL_EntropyFloat3_DecodeChannelBlock (cdecl: dst, &stream, count, stride, -, block_scale, channel_scale, -; `esp`
// the entry esp): `n` components (dst + 4k, `stride` apart), each from a length-prefixed stream read by an entropy
// reader in the game's frame (k-th at esp - 0x10 * (n - k): {data, 0, 0xff, run 0}, its other bytes left as they are)
// through NAL_EntropyReader_DecodeFloats scaled by *block_scale * *channel_scale; each length kept in the low byte
// of &stream's argument slot. Returns the last length (the Float4 one: the stream)
uint32_t NAL_EntropyFloat3_DecodeChannelBlock(uint32_t esp, uint32_t n) {
    const uint32_t stream = at<uint32_t>(esp, 8);
    const uint32_t count = at<uint32_t>(esp, 0x0C), block = at<uint32_t>(esp, 0x18), channel = at<uint32_t>(esp, 0x1C);
    uint32_t length = 0;
    for (uint32_t k = 0; k < n; k++) {
        const uint32_t p = at<uint32_t>(stream, 0) + length;
        at<uint32_t>(stream, 0) = p;
        const uint8_t len = at<uint8_t>(p, 0);
        at<uint32_t>(stream, 0) = p + 1;
        auto& x = t_ctx->xmm;
        x[0].f[0] = at<float>(block, 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        const float v = x[0].f[0] * at<float>(channel, 0);
        x[0].f[0] = v;
        const uint32_t reader = esp - 0x10 * (n - k);
        at<uint32_t>(reader, 0) = p + 1;
        at<uint8_t>(esp, 8) = len;
        at<uint8_t>(reader, 4) = 0;
        at<uint8_t>(reader, 5) = 0xFF;
        at<uint16_t>(reader, 6) = 0;
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = esp - 0x10 * n - 0x10;
        CallRegs(0x0007CB10, {{&X86Context::ecx, reader}}, {at<uint32_t>(esp, 4) + k * 4, at<uint32_t>(esp, 0x10), count, Bits(v)});
        t_ctx->esp = saved;
        length = at<uint8_t>(esp, 8);
    }
    at<uint32_t>(stream, 0) += length;
    return n == 4 ? at<uint32_t>(stream, 0) : length;
}

// NAL_Packed16Quat_DecodeBlock / NAL_Packed8Quat_DecodeBlock (stdcall: context, &data, &stream, frames, stride; `esp`
// the entry esp): the data cursor aligned to `dst_align` (1: not at all), the static streams aligned (B + 4, its first
// float the scale); per active channel a quaternion reader in the game's frame (16 aligned, 0x40 below the saved
// ebp) set up on the byte-length-prefixed stream (NAL_QuatReader_Init: frames, stream A's value times B's scale, the
// data, 0) and decoded to the data cursor (`decoder`: frames quaternions, stride apart, the same scale, the shared
// deltas at 0x00906820; NAL_EntropyQuat_DecodeBlock's float decoder takes none), the stream moved past it and the data cursor on by `dst_step`; stream A 4 per channel. The
// group
uint32_t NAL_PackedQuat_DecodeBlock(uint32_t esp, uint32_t dst_align, uint32_t decoder, uint32_t dst_step,
                                    bool deltas = true) {
    const uint32_t context = at<uint32_t>(esp, 4), data = at<uint32_t>(esp, 8), stream = at<uint32_t>(esp, 0x0C);
    const uint32_t frames = at<uint32_t>(esp, 0x10), stride = at<uint32_t>(esp, 0x14);
    const uint32_t frame = ((esp - 4) & ~0x0Fu) - 0x60;  // the game's esp after its pushes
    const uint32_t reader = frame + 0x20;
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    if (dst_align > 1) AlignSlot(data, dst_align);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    return ForActiveChannels(context, [&] {
        const uint32_t va = at<uint32_t>(a, 0);
        const uint32_t d = at<uint32_t>(data, 0);
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint8_t length = at<uint8_t>(p, 0);
        at<uint32_t>(stream, 0) = p + 1;
        auto& x = t_ctx->xmm;
        x[0].f[0] = at<float>(va, 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        float v = x[0].f[0] * at<float>(scale, 0);
        x[0].f[0] = v;
        at<uint32_t>(frame, 0x1C) = d;
        at<uint8_t>(frame, 0x13) = length;
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = frame;
        CallRegs(0x000843C0, {{&X86Context::ecx, reader}}, {frames, Bits(v), p + 1, 0});
        x[0].f[0] = at<float>(va, 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        v = x[0].f[0] * at<float>(scale, 0);
        x[0].f[0] = v;
        if (deltas) {
            CallRegs(decoder, {{&X86Context::ecx, reader}}, {at<uint32_t>(frame, 0x1C), stride, frames, Bits(v), 0x00906820});
        } else {
            CallRegs(decoder, {{&X86Context::ecx, reader}}, {at<uint32_t>(frame, 0x1C), stride, frames, Bits(v)});
        }
        t_ctx->esp = saved;
        at<uint32_t>(stream, 0) += at<uint8_t>(frame, 0x13);
        at<uint32_t>(data, 0) += dst_step;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
    });
}

// NAL_Packed8Quat_Evaluate / NAL_Packed16Quat_Evaluate (stdcall: context, pose, &cursor, defaults, offsets; `esp`
// the entry esp): the cursor aligned to `align` (1: not at all), the static streams aligned (B + 4); for each channel with an offset (>= 0) the cached three bytes at the cursor (active:
// `decoder`, Byte3_ToQuat or Short4_ToQuat, into the game's frame, 16 aligned, 0x10 below the saved ebp, the
// cursor on by `step`) or the default
// quaternion at that offset copied to the pose at it; an active channel without one only moves the cursor; stream A
// 4 per channel. The group
uint32_t NAL_Packed8Quat_Evaluate(uint32_t esp, uint32_t align = 1, uint32_t step = 3, uint32_t decoder = 0x00085060) {
    const uint32_t context = at<uint32_t>(esp, 4), pose = at<uint32_t>(esp, 8), cursor = at<uint32_t>(esp, 0x0C);
    const uint32_t defaults = at<uint32_t>(esp, 0x10), offsets = at<uint32_t>(esp, 0x14);
    const uint32_t frame = ((esp - 4) & ~0x0Fu) - 0x30;  // the game's esp after its pushes
    if (align > 1) AlignSlot(cursor, align);
    const uint32_t a = at<uint32_t>(context, 0x08);
    AlignStaticAB(context);
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        if (int32_t(at<uint32_t>(offsets, (at<uint32_t>(group, 0x24) + uint32_t(i)) * 4)) >= 0) {
            const uint32_t ch = at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i);
            const uint32_t off = at<uint32_t>(offsets, ch * 4);
            if (ChannelActive(context, ch)) {
                const uint32_t saved = t_ctx->esp;
                t_ctx->esp = frame;
                CallRegs(decoder, {{&X86Context::ecx, at<uint32_t>(cursor, 0)}}, {frame + 0x20});
                t_ctx->esp = saved;
                CopyWords(off + pose, frame + 0x20, 0x10);
                at<uint32_t>(cursor, 0) += step;
            } else {
                CopyWords(off + pose, defaults + off, 0x10);
            }
        } else if (ChannelActive(context, at<uint32_t>(group, 0x24) + uint32_t(i))) {
            at<uint32_t>(cursor, 0) += step;
        }
        at<uint32_t>(a, 0) += 4;
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}

// NAL_Packed8/16EntropyFloat3/4_Evaluate (stdcall: context, pose, &cursor, defaults, offsets; `esp` the entry esp):
// the cursor aligned to `align` (1: not at all), the static streams aligned (B + 4, its first float the block
// scale; stream A's start kept); for each channel with an offset (>= 0) the cached value at the cursor (active:
// `decoder` (pose + offset, cursor, A's start, block scale, A, B), the cursor on by `step`) or the `size`-byte
// default at that offset copied to the pose at it; an active channel without one only moves the cursor; stream A 12
// per channel. The channel index (+ 1 after each) in the context's argument slot. The group
uint32_t NAL_PackedEntropyFloat_Evaluate(uint32_t esp, uint32_t align, uint32_t step, uint32_t size, uint32_t decoder) {
    const uint32_t context = at<uint32_t>(esp, 4), pose = at<uint32_t>(esp, 8), cursor = at<uint32_t>(esp, 0x0C);
    const uint32_t defaults = at<uint32_t>(esp, 0x10), offsets = at<uint32_t>(esp, 0x14);
    if (align > 1) AlignSlot(cursor, align);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale;
    const uint32_t a_start = at<uint32_t>(a, 0);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    at<uint32_t>(esp, 4) = 0;
    uint32_t group = at<uint32_t>(context, 0x04);
    for (int32_t i = 0; i < int32_t(at<uint32_t>(group, 0x28)); i++) {
        if (int32_t(at<uint32_t>(offsets, (at<uint32_t>(group, 0x24) + uint32_t(i)) * 4)) >= 0) {
            const uint32_t ch = at<uint32_t>(at<uint32_t>(context, 0x04), 0x24) + uint32_t(i);
            const uint32_t off = at<uint32_t>(offsets, ch * 4);
            if (ChannelActive(context, ch)) {
                Call(decoder, {off + pose, at<uint32_t>(cursor, 0), a_start, scale, at<uint32_t>(a, 0), at<uint32_t>(b, 0)});
                at<uint32_t>(cursor, 0) += step;
            } else {
                CopyWords(off + pose, defaults + off, size);
            }
        } else if (ChannelActive(context, at<uint32_t>(group, 0x24) + uint32_t(i))) {
            at<uint32_t>(cursor, 0) += step;
        }
        at<uint32_t>(a, 0) += 0x0C;
        at<uint32_t>(esp, 4) = uint32_t(i + 1);
        group = at<uint32_t>(context, 0x04);
    }
    return group;
}

// NAL_EntropyFloat3_DecodeFrames / NAL_EntropyFloat4_DecodeFrames: the readers' and dst cursors aligned to 4, the
// static streams aligned (B + 4, its first float the block scale); per active channel `n` components (dst + 4k)
// each decoded by its reader (the readers' cursor + 0x10k: NAL_EntropyReader_DecodeFloats, count floats `stride` apart, scaled by B's scale times stream
// A's value), the readers' cursor on by 0x10n and dst by 4n; stream A 4 per channel. The group
uint32_t NAL_EntropyFloat3_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t count, uint32_t stride,
                                        uint32_t n = 3) {
    AlignSlot(readers, 4);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    AlignSlot(dst, 4);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    return ForActiveChannels(context, [&] {
        const uint32_t va = at<uint32_t>(a, 0);
        const uint32_t d = at<uint32_t>(dst, 0);
        const uint32_t r = at<uint32_t>(readers, 0);
        auto& x = t_ctx->xmm;
        for (uint32_t k = 0; k < n; k++) {
            x[0].f[0] = at<float>(scale, 0);
            x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
            const float v = x[0].f[0] * at<float>(va, 0);
            x[0].f[0] = v;
            CallRegs(0x0007CB10, {{&X86Context::ecx, r + k * 0x10}}, {d + k * 4, stride, count, Bits(v)});
        }
        at<uint32_t>(readers, 0) += n * 0x10;
        at<uint32_t>(dst, 0) += n * 4;
    }, [&] {
        at<uint32_t>(a, 0) += 4;
    });
}

// NAL_EntropyPosOri_DecodeFrames: the readers' and dst cursors aligned to 16, the static streams aligned (B + 4, its
// first float the block scale); per active channel the position (dst + 0x10/0x14/0x18) from the entropy readers at
// the readers' cursor + 0x40/0x50/0x60 (NAL_EntropyReader_DecodeFloats, scaled by B's scale times stream A's first
// value) and the quaternion (dst) from the quaternion reader at the cursor (NAL_QuatReader_DecodeFloatFrames, scaled
// by A's second value times B's scale), count values `stride` apart; the readers' cursor on by 0x70 and dst by 0x20;
// stream A 8 per channel. The trajectory one (NAL_EntropyTrajPosOri_DecodeFrames) then aligns B to 16 and moves it
// on by 0x20 per active channel. The group
uint32_t NAL_EntropyPosOri_DecodeFrames(uint32_t context, uint32_t dst, uint32_t readers, uint32_t count, uint32_t stride,
                                        bool traj = false) {
    AlignSlot(readers, 0x10);
    const uint32_t b = at<uint32_t>(context, 0x0C), a = at<uint32_t>(context, 0x08);
    AlignSlot(dst, 0x10);
    const uint32_t scale = Align(at<uint32_t>(b, 0), 4);
    at<uint32_t>(b, 0) = scale + 4;
    AlignSlot(a, 4);
    if (traj) AlignSlot(b, 0x10);
    return ForActiveChannels(context, [&] {
        const uint32_t va = at<uint32_t>(a, 0);
        const uint32_t d = at<uint32_t>(dst, 0);
        const uint32_t r = at<uint32_t>(readers, 0);
        auto& x = t_ctx->xmm;
        for (uint32_t k = 0; k < 3; k++) {
            x[0].f[0] = at<float>(scale, 0);
            x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
            const float v = x[0].f[0] * at<float>(va, 0);
            x[0].f[0] = v;
            CallRegs(0x0007CB10, {{&X86Context::ecx, r + 0x40 + k * 0x10}}, {d + 0x10 + k * 4, stride, count, Bits(v)});
        }
        x[0].f[0] = at<float>(va, 4);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        const float q = x[0].f[0] * at<float>(scale, 0);
        x[0].f[0] = q;
        CallRegs(0x00084970, {{&X86Context::ecx, r}}, {d, stride, count, Bits(q)});
        at<uint32_t>(readers, 0) += 0x70;
        at<uint32_t>(dst, 0) += 0x20;
        if (traj) at<uint32_t>(b, 0) += 0x20;
    }, [&] {
        at<uint32_t>(a, 0) += 8;
    });
}

// NAL_EntropyPosOri_DecodeChannelBlock (cdecl: out, &stream, frames, stride, -, &block scale, ranges, -; `esp` the
// entry esp): the position (out + 0x10/0x14/0x18) from three length-prefixed streams, each read by an entropy
// reader in the game's frame (16 aligned below the saved ebp, 0x70/0x60/0x50 down: {data, 0, 0xff, run 0}, its other
// bytes left as they are) through NAL_EntropyReader_DecodeFloats scaled by *block scale * ranges[0]; then the
// quaternion (out) from the fourth by a quaternion reader there (0x40 down: NAL_QuatReader_Init and
// NAL_QuatReader_DecodeFloatFrames, ranges[1] * *block scale). Each length kept in the frame. Returns the last length
uint32_t NAL_EntropyPosOri_DecodeChannelBlock(uint32_t esp) {
    const uint32_t out = at<uint32_t>(esp, 4), stream = at<uint32_t>(esp, 8);
    const uint32_t frames = at<uint32_t>(esp, 0x0C), stride = at<uint32_t>(esp, 0x10);
    const uint32_t block = at<uint32_t>(esp, 0x18), ranges = at<uint32_t>(esp, 0x1C);
    const uint32_t frame = ((esp - 4) & ~0x0Fu) - 0x80;  // the game's esp after its pushes
    auto& x = t_ctx->xmm;
    auto set = [&](float v) {
        x[0].f[0] = v;
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
    };
    // the callees see the game's registers (they save them in frames later calls read)
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = frame;
    uint32_t length = 0;
    for (uint32_t k = 0; k < 3; k++) {
        const uint32_t p = at<uint32_t>(stream, 0) + length;
        at<uint32_t>(stream, 0) = p;
        const uint8_t len = at<uint8_t>(p, 0);
        at<uint32_t>(stream, 0) = p + 1;
        set(at<float>(block, 0));
        const float v = x[0].f[0] * at<float>(ranges, 0);
        set(v);
        const uint32_t reader = frame + 0x10 + k * 0x10;
        at<uint8_t>(frame, 0x0F) = len;
        at<uint32_t>(reader, 0) = p + 1;
        at<uint8_t>(reader, 4) = 0;
        at<uint8_t>(reader, 5) = 0xFF;
        at<uint16_t>(reader, 6) = 0;
        CallRegs(0x0007CB10, {{&X86Context::ecx, reader}, {&X86Context::ebx, ranges}, {&X86Context::esi, stream}, {&X86Context::edi, block},
                  {&X86Context::ebp, esp - 4}}, {out + 0x10 + k * 4, stride, frames, Bits(v)});
        length = at<uint8_t>(frame, 0x0F);
    }
    const uint32_t p = at<uint32_t>(stream, 0) + length;
    at<uint32_t>(stream, 0) = p;
    const uint8_t len = at<uint8_t>(p, 0);
    at<uint32_t>(stream, 0) = p + 1;
    set(at<float>(ranges, 4));
    float v = x[0].f[0] * at<float>(block, 0);
    set(v);
    at<uint8_t>(frame, 0x0F) = len;
    CallRegs(0x000843C0, {{&X86Context::ecx, frame + 0x40}, {&X86Context::ebx, ranges}, {&X86Context::esi, stream}, {&X86Context::edi, block},
                  {&X86Context::ebp, esp - 4}}, {frames, Bits(v), p + 1, 0});
    set(at<float>(ranges, 4));
    v = x[0].f[0] * at<float>(block, 0);
    set(v);
    CallRegs(0x00084970, {{&X86Context::ecx, frame + 0x40}, {&X86Context::ebx, ranges}, {&X86Context::esi, stream}, {&X86Context::edi, block},
                  {&X86Context::ebp, esp - 4}}, {out, stride, frames, Bits(v)});
    t_ctx->esp = saved;
    length = at<uint8_t>(frame, 0x0F);
    at<uint32_t>(stream, 0) += length;
    return length;
}

// NAL_Packed8/16EntropyFloat3/4_DecodeChannelFrames (cdecl: readers, out, buffer, -, count, stride, -, &block scale,
// ranges, -; `esp` the entry esp): per component k (`n` of them) count floats decoded to the buffer by the k-th
// entropy reader (NAL_EntropyReader_DecodeFloats, 4 apart, scale *block scale * ranges[0]), each then
// (v + ranges[1]) * ranges[2] clamped to the `wide` (int16) or int8 range and truncated to out + k (+ 2k), `stride`
// apart. The original keeps ranges[1], ranges[2] and the buffer cursor in its buffer, count and ranges argument
// slots; those writes are reproduced. eax as the game leaves it (the last decoder's)
uint32_t NAL_PackedEntropyFloat_DecodeChannelFrames(uint32_t esp, uint32_t n, bool wide) {
    const uint32_t readers = at<uint32_t>(esp, 4), out = at<uint32_t>(esp, 8), buffer = at<uint32_t>(esp, 0x0C);
    const uint32_t count = at<uint32_t>(esp, 0x14), block = at<uint32_t>(esp, 0x20), ranges = at<uint32_t>(esp, 0x24);
    const uint32_t elem = wide ? 2 : 1;
    const float lo = wide ? g(0x007C240C) : g(0x0083ED84), hi = wide ? g(0x0083F258) : g(0x0083ED88);
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    uint32_t eax = 0;
    for (uint32_t k = 0; k < n; k++) {
        const bool last = k == n - 1;
        const float r1 = at<float>(ranges, 4), r2 = at<float>(ranges, 8);
        uint32_t r1_at = 0, r2_at = 0;  // the slots the loop reads them from (0: the game's locals)
        if (k == 0) {
        } else if (!last) {
            at<float>(esp, 0x0C) = r1;
            at<float>(esp, 0x14) = r2;
            r1_at = esp + 0x0C, r2_at = esp + 0x14;
        } else {
            at<float>(esp, 0x24) = r1;
            at<float>(esp, 0x0C) = r2;
            r1_at = esp + 0x24, r2_at = esp + 0x0C;
        }
        set(0, at<float>(block, 0));
        const float v = x[0].f[0] * at<float>(ranges, 0);
        set(0, v);
        if (!last) at<uint32_t>(esp, 0x24) = buffer;
        eax = CallRegs(0x0007CB10, {{&X86Context::ecx, readers + k * 0x10}}, {buffer, 4, count, Bits(v)});
        uint32_t dst = out + k * elem;
        uint32_t cursor = buffer;
        for (uint32_t m = count; m != 0; m--) {
            const uint32_t src = last ? cursor : at<uint32_t>(esp, 0x24);
            const float add = r1_at ? at<float>(r1_at, 0) : r1;
            const float mul = r2_at ? at<float>(r2_at, 0) : r2;
            float s;
            if (last && n == 4) s = add + at<float>(src, 0);
            else s = at<float>(src, 0) + add;
            const float y = s * mul;
            set(0, y);
            set(1, lo);
            if (lo > y) {
                if (wide) at<uint16_t>(dst, 0) = 0x8001; else at<uint8_t>(dst, 0) = 0x81;
            } else if (y > hi) {
                if (wide) at<uint16_t>(dst, 0) = 0x7FFF; else at<uint8_t>(dst, 0) = 0x7F;
            } else {
                const int32_t t = sse_cvtt(y);
                if (wide) at<uint16_t>(dst, 0) = uint16_t(t); else at<uint8_t>(dst, 0) = uint8_t(t);
            }
            if (last) cursor += 4;
            else at<uint32_t>(esp, 0x24) = src + 4;
            dst += at<uint32_t>(esp, 0x18);
        }
    }
    return eax;
}

// NAL_Packed16EntropyIKSpin_DecodeChannel (cdecl: readers, out, deltas, -, count, stride, -, &block scale, ranges,
// &flag): flag set: the quaternion (out + 8: NAL_QuatReader_DecodeFrames at the readers, scale ranges[4] * block)
// and three position words (out + 0x10/0x12/0x14: NAL_EntropyReader_DecodeShorts at readers + 0x80/0x90/0xa0, scale
// block * ranges[0], ranges[2] and ranges[1]); flag clear: two quaternions (out, out + 8: readers + 0/0x40). Both:
// the word at out + 0x16 from the next reader (+0xb0 / +0x80), scale ranges[3] * block, 5215.1 and 9.6e-5. eax as
// the game leaves it (the last decoder's)
uint32_t NAL_Packed16EntropyIKSpin_DecodeChannel(uint32_t readers, uint32_t out, uint32_t deltas, uint32_t count,
                                                 uint32_t stride, uint32_t block, uint32_t ranges, uint32_t flag) {
    auto& x = t_ctx->xmm;
    auto scale = [&](uint32_t first, uint32_t second) {
        x[0].f[0] = at<float>(first, 0);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        const float v = x[0].f[0] * at<float>(second, 0);
        x[0].f[0] = v;
        return Bits(v);
    };
    const bool set = at<uint8_t>(flag, 0) != 0;
    const uint32_t q = scale(ranges + 0x10, block);
    uint32_t last;
    if (set) {
        CallRegs(0x00086280, {{&X86Context::ecx, readers}}, {out + 8, stride, count, q, deltas});
        for (uint32_t k = 0; k < 3; k++) {
            const uint32_t r1 = at<uint32_t>(ranges, 4), r2 = at<uint32_t>(ranges, 8);
            const uint32_t v = scale(block, ranges);
            CallRegs(0x0008D6B0, {{&X86Context::ecx, readers + 0x80 + k * 0x10}}, {out + 0x10 + k * 2, stride, count, v, r2, r1, deltas});
        }
        last = readers + 0xB0;
    } else {
        CallRegs(0x00086280, {{&X86Context::ecx, readers}}, {out, stride, count, q, deltas});
        const uint32_t q2 = scale(ranges + 0x10, block);
        CallRegs(0x00086280, {{&X86Context::ecx, readers + 0x40}}, {out + 8, stride, count, q2, deltas});
        last = readers + 0x80;
    }
    const uint32_t w = scale(ranges + 0x0C, block);
    return CallRegs(0x0008D6B0, {{&X86Context::ecx, last}}, {out + 0x16, stride, count, w, 0x45A2F8E0, 0x38C910A4, deltas});
}

// NAL_Packed16EntropyIKSpin_BeginChannel (cdecl: reader, &stream, frames, -, &scale, block, &flag): byte-length-prefixed
// streams at the stream cursor, each length kept in the flag's argument slot. The first goes to NAL_QuatReader_Init
// (when the reader is not null: frames, the block's +0x10 times the scale, the data and 0); with the flag set, four
// entropy readers at +0x80..+0xB0 get the next four, else a second quaternion reader at +0x40 and one entropy reader
// at +0x80. The callees run at the game's esp. Returns the cursor
uint32_t NAL_Packed16EntropyIKSpin_BeginChannel(uint32_t esp, uint32_t ebp) {
    const uint32_t reader = at<uint32_t>(esp, 4), stream = at<uint32_t>(esp, 8), frames = at<uint32_t>(esp, 0x0C);
    const uint32_t scale = at<uint32_t>(esp, 0x14), block = at<uint32_t>(esp, 0x18);
    const bool flag = at<uint8_t>(at<uint32_t>(esp, 0x1C), 0) != 0;
    const uint32_t saved = t_ctx->esp;
    auto init = [&](uint32_t r, uint32_t data, uint32_t game_ebp) {
        auto& x = t_ctx->xmm;
        x[0].f[0] = at<float>(block, 0x10);
        x[0].u[1] = x[0].u[2] = x[0].u[3] = 0;
        const float v = x[0].f[0] * at<float>(scale, 0);
        x[0].f[0] = v;
        t_ctx->esp = esp - 0x10;
        CallRegs(0x000843C0, {{&X86Context::ecx, r}, {&X86Context::ebx, 0}, {&X86Context::esi, stream}, {&X86Context::edi, reader},
                              {&X86Context::ebp, game_ebp}}, {frames, Bits(v), data, 0});
        t_ctx->esp = saved;
    };
    // a length-prefixed stream: its length kept, the cursor past the length byte
    auto next = [&](bool keep) {
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint8_t length = at<uint8_t>(p, 0);
        if (keep) at<uint8_t>(esp, 0x1C) = length;
        at<uint32_t>(stream, 0) = p + 1;
        return length;
    };
    auto entropy = [&](uint32_t off) {
        const uint8_t length = next(false);
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint32_t r = reader + off;
        if (r != 0) {
            at<uint32_t>(r, 0) = p;
            at<uint8_t>(r, 4) = 0;
            at<uint8_t>(r, 5) = 0xFF;
            at<uint16_t>(r, 6) = 0;
        }
        at<uint32_t>(stream, 0) += length;
    };
    next(true);
    if (reader != 0) init(reader, at<uint32_t>(stream, 0), flag ? ebp : block);
    at<uint32_t>(stream, 0) += at<uint8_t>(esp, 0x1C);
    if (flag) {
        for (uint32_t off = 0x80; off <= 0xB0; off += 0x10) entropy(off);
    } else {
        next(true);
        if (reader + 0x40 != 0) init(reader + 0x40, at<uint32_t>(stream, 0), block);
        at<uint32_t>(stream, 0) += at<uint8_t>(esp, 0x1C);
        entropy(0x80);
    }
    return at<uint32_t>(stream, 0);
}

// NAL_Float3_Blend / NAL_Float4_Blend (stdcall: count, dst, a, b, t; `esp` the entry esp): count vectors of n floats
// a * (1 - t) + b * t into dst. From four on the game unrolls by four and keeps its loop state in the argument slots
// (dst on by four vectors a pass, the pass count down to 0, a - b, and the vectors done). xmm0 1 - t, xmm1 t, xmm2..
// the last vector's sums, then its b * t terms; eax as the game leaves it
uint32_t NAL_Float_Blend(uint32_t esp, uint32_t n) {
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    const uint32_t dst = at<uint32_t>(esp, 8), a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
    const float t = at<float>(esp, 0x14);
    set(0, g(0x0083EB20));
    set(1, t);
    const float omt = x[0].f[0] - t;
    set(0, omt);
    uint32_t eax = uint32_t(count);
    if (count >= 4) {
        const uint32_t passes = ((uint32_t(count) - 4) >> 2) + 1;
        at<uint32_t>(esp, 0x10) = a - b;
        at<uint32_t>(esp, 0x14) = passes * 4;
        at<uint32_t>(esp, 0x0C) = 0;  // the channel counter
        at<uint32_t>(esp, 8) = dst + passes * 0x10 * n;
        if (passes * 4 != uint32_t(count)) eax = 0;
    } else if (count > 0) {
        eax = 0;
    }
    for (int32_t i = 0; i < count; i++) {
        const uint32_t pa = a + uint32_t(i) * 4 * n, pb = b + uint32_t(i) * 4 * n, pd = dst + uint32_t(i) * 4 * n;
        float bt[4], r[4];
        for (uint32_t k = 0; k < n; k++) {
            bt[k] = at<float>(pb, k * 4) * t;
            const float p = at<float>(pa, k * 4) * omt;
            r[k] = p + bt[k];
        }
        for (uint32_t k = 0; k < n; k++) at<float>(pd, k * 4) = r[k];
        for (uint32_t k = 0; k < n; k++) set(2 + int(k), r[k]);
        set(2 + int(n), bt[0]);
        set(3 + int(n), bt[1]);
        if (n == 3) set(7, bt[2]);
    }
    return eax;
}

// NAL_Float3_BlendWeighted / NAL_Float4_BlendWeighted (stdcall: count, dst, a, b, &weights; `esp` the entry esp):
// count vectors of n floats a * (1 - w) + b * w into dst, w the float at the weights' cursor, which moves on by 4 per
// vector. From four on the game unrolls by four with its loop state in the argument slots. xmm0 1 - w, xmm1.. the
// last vector's sums, then its b * w terms (xmm5 1). eax the cursor after a vector outside the unrolled passes, else
// the count
uint32_t NAL_Float_BlendWeighted(uint32_t esp, uint32_t n) {
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    const uint32_t dst = at<uint32_t>(esp, 8), a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
    const uint32_t weights = at<uint32_t>(esp, 0x14);
    set(5, g(0x0083EB20));
    uint32_t eax = uint32_t(count), done = 0;
    if (count >= 4) {
        const uint32_t passes = ((uint32_t(count) - 4) >> 2) + 1;
        done = passes * 4;
        if (n == 3) {
            at<uint32_t>(esp, 8) = dst + passes * 0x30;
            at<uint32_t>(esp, 0x0C) = b + passes * 0x30;
            at<uint32_t>(esp, 0x10) = 0;
            at<uint32_t>(esp, 0x14) = a - b;
        } else {
            at<uint32_t>(esp, 8) = dst + 0x20 + passes * 0x40;
            at<uint32_t>(esp, 0x0C) = 0;  // the channel counter
            at<uint32_t>(esp, 0x10) = a - b;
            at<uint32_t>(esp, 0x14) = done;
        }
    } else if (n == 3) {
        at<uint32_t>(esp, 0x0C) = b;
    }
    for (int32_t i = 0; i < count; i++) {
        const uint32_t pa = a + uint32_t(i) * 4 * n, pb = b + uint32_t(i) * 4 * n, pd = dst + uint32_t(i) * 4 * n;
        const uint32_t p = at<uint32_t>(weights, 0);
        const float w = at<float>(p, 0);
        float bw[4], r[4];
        for (uint32_t k = 0; k < n; k++) bw[k] = at<float>(pb, k * 4) * w;
        const float omw = x[5].f[0] - at<float>(p, 0);
        for (uint32_t k = 0; k < n; k++) {
            const float q = at<float>(pa, k * 4) * omw;
            r[k] = q + bw[k];
        }
        for (uint32_t k = 0; k < n; k++) at<float>(pd, k * 4) = r[k];
        const uint32_t cursor = at<uint32_t>(weights, 0) + 4;
        at<uint32_t>(weights, 0) = cursor;
        if (uint32_t(i) >= done) eax = cursor;
        set(0, omw);
        for (uint32_t k = 0; k < n; k++) set(1 + int(k), r[k]);
        if (n == 3) {
            set(4, bw[0]), set(6, bw[1]), set(7, bw[2]);
        } else {
            set(6, bw[0]), set(7, bw[1]);
        }
    }
    return eax;
}

// NAL_Packed8EntropyFloat3/4_DecodeChannelBlock, NAL_Packed16EntropyFloat4_DecodeChannelBlock (cdecl: out, &stream,
// count, stride, -, &scale, ranges; `esp` the entry esp): per component a byte-length-prefixed entropy stream at the
// stream cursor, read by a reader on the game's frame (0x10 each, the last just below the entry esp) with
// NAL_EntropyReader_DecodeFloats (into the buffer at 0x906820, count values, scale times ranges[0]); each value
// (v + ranges[1]) * ranges[2] saturated to a byte or short (`width`) at out + component, stride apart. The game keeps
// the length in the &stream slot's low byte, the buffer cursor in the ranges slot (the out slot for the last
// component) and later components' bias and scale in the count and ranges slots. eax the cursor, or the last length
// for count 0
uint32_t NAL_PackedEntropyFloat_DecodeChannelBlock(uint32_t esp, uint32_t n, uint32_t width) {
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    const uint32_t out = at<uint32_t>(esp, 4), stream = at<uint32_t>(esp, 8), count = at<uint32_t>(esp, 0x0C);
    const uint32_t stride = at<uint32_t>(esp, 0x10), scale = at<uint32_t>(esp, 0x18), ranges = at<uint32_t>(esp, 0x1C);
    const uint32_t frame = 0x10 * n + 8;
    const uint32_t buffer = 0x00906820;
    const float lo = g(width == 1 ? 0x0083ED84 : 0x007C240C), hi = g(width == 1 ? 0x0083ED88 : 0x0083F258);
    const uint32_t saved = t_ctx->esp;
    for (uint32_t k = 0; k < n; k++) {
        const bool last = k + 1 == n;
        if (k != 0) at<uint32_t>(stream, 0) += at<uint8_t>(esp, 8);
        const uint32_t p = at<uint32_t>(stream, 0);
        const uint8_t length = at<uint8_t>(p, 0);
        at<uint32_t>(stream, 0) = p + 1;
        // the bias and scale slots: locals for the first, then the count slot, the last in the ranges and count slots
        uint32_t bias_at = esp + 0x0C, scale_at = esp - frame + 4, cursor_at = esp + 0x1C;
        if (k == 0) bias_at = esp - frame;
        if (last) bias_at = esp + 0x1C, scale_at = esp + 0x0C, cursor_at = esp + 4;
        at<uint32_t>(bias_at, 0) = at<uint32_t>(ranges, 4);
        at<uint32_t>(scale_at, 0) = at<uint32_t>(ranges, 8);
        set(0, at<float>(scale, 0));
        const float s = x[0].f[0] * at<float>(ranges, 0);
        x[0].f[0] = s;
        at<uint8_t>(esp, 8) = length;
        const uint32_t reader = esp - 0x10 * (n - k);
        at<uint32_t>(reader, 0) = p + 1;
        at<uint8_t>(reader, 4) = 0;
        at<uint8_t>(reader, 5) = 0xFF;
        at<uint16_t>(reader, 6) = 0;
        at<uint32_t>(cursor_at, 0) = buffer;
        t_ctx->esp = esp - frame - 0x10;
        CallRegs(0x0007CB10, {{&X86Context::ecx, reader}, {&X86Context::eax, p + 1}, {&X86Context::ebx, out + k * width},
                              {&X86Context::ebp, count}, {&X86Context::esi, stream}, {&X86Context::edi, last ? 4 : ranges}},
                 {buffer, 4, count, Bits(s)});
        t_ctx->esp = saved;
        uint32_t dst = out + k * width;
        for (uint32_t m = count; m != 0; m--) {
            const uint32_t c = at<uint32_t>(cursor_at, 0);
            set(0, at<float>(c, 0));
            const float v = x[0].f[0] + at<float>(bias_at, 0);
            x[0].f[0] = v;
            const float w = x[0].f[0] * at<float>(scale_at, 0);
            x[0].f[0] = w;
            set(1, lo);
            if (width == 1) {
                if (lo > w) at<uint8_t>(dst, 0) = 0x81;
                else if (w > hi) at<uint8_t>(dst, 0) = 0x7F;
                else at<uint8_t>(dst, 0) = uint8_t(sse_cvtt(w));
            } else {
                if (lo > w) at<uint16_t>(dst, 0) = 0x8001;
                else if (w > hi) at<uint16_t>(dst, 0) = 0x7FFF;
                else at<uint16_t>(dst, 0) = uint16_t(sse_cvtt(w));
            }
            dst += stride;
            at<uint32_t>(cursor_at, 0) = c + 4;
        }
    }
    const uint8_t length = at<uint8_t>(esp, 8);
    at<uint32_t>(stream, 0) += length;
    return count != 0 ? at<uint32_t>(stream, 0) : length;
}

// NAL_Float1_Blend / NAL_Float1_BlendWeighted (stdcall: count, dst, a, b, t or &weights; `esp` the entry esp): count
// floats a * (1 - t) + b * t (SSE) into dst, t from the weights' cursor (on by 4 per float) for the weighted one.
// From four on the game unrolls by four, its loop state in the argument slots. xmm0 1 - t (weighted: 1), xmm1 t
// (weighted: the last sum), then the last sum and term in xmm2 and xmm3 as the game leaves them. eax as the game
// leaves it
uint32_t NAL_Float1_Blend(uint32_t esp, bool weighted) {
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    const int32_t count = int32_t(at<uint32_t>(esp, 4));
    const uint32_t dst = at<uint32_t>(esp, 8), a = at<uint32_t>(esp, 0x0C), b = at<uint32_t>(esp, 0x10);
    const uint32_t weights = at<uint32_t>(esp, 0x14);
    float t = 0.0f, omt = 0.0f;
    set(0, g(0x0083EB20));
    if (!weighted) {
        t = at<float>(esp, 0x14);
        set(1, t);
        omt = x[0].f[0] - t;
        set(0, omt);
    }
    uint32_t passes = 0;
    if (count >= 4) {
        passes = ((uint32_t(count) - 4) >> 2) + 1;
        if (weighted) {
            at<uint32_t>(esp, 0x14) = dst - b;
            at<uint32_t>(esp, 0x0C) = a - dst;
            at<uint32_t>(esp, 0x10) = a - b;
        } else {
            at<uint32_t>(esp, 0x10) = a - dst;
        }
        at<uint32_t>(esp, 8) = passes * 4;
    }
    for (int32_t i = 0; i < count; i++) {
        const uint32_t o = uint32_t(i) * 4;
        const bool first = uint32_t(i) >= passes * 4 || (i & 3) == 0;
        float sum;
        if (weighted) {
            const uint32_t p = at<uint32_t>(weights, 0);
            const float wb = at<float>(p, 0) * at<float>(b + o, 0);
            const float omw = x[0].f[0] - at<float>(p, 0);
            const float wa = omw * at<float>(a + o, 0);
            sum = wa + wb;
            at<float>(dst + o, 0) = sum;
            at<uint32_t>(weights, 0) += 4;
            set(1, sum);
            set(2, wb);
        } else {
            const float bt = at<float>(b + o, 0) * t;
            const float at_ = omt * at<float>(a + o, 0);
            sum = bt + at_;
            at<float>(dst + o, 0) = sum;
            set(2, sum);
            set(3, first ? at_ : bt);
        }
    }
    if (weighted) return weights;
    return b + uint32_t(count > 0 ? count : 0) * 4;
}
}  // namespace

// Byte3_ToQuat (in in ecx, out popped by the callee): the game's frame aligned to 16 below the saved ebp, 0x20 down
DECOMP_FUNC(00085060) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::Byte3_ToQuat(ctx.ecx, out, ((ctx.esp - 4) & ~0x0Fu) - 0x20);
    ctx.eax = out;
    ctx.esp += 4 + 4;
}

// NAL_Packed8Quat_DecodeFrames (stdcall: context, &dst, &readers, deltas, -, count, stride)
DECOMP_FUNC(00085AD0) {
    ctx.eax = decomp::NAL_Packed16Quat_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                    decomp::Arg(ctx, 3), decomp::Arg(ctx, 5), decomp::Arg(ctx, 6), 0,
                                                    ctx.esp + 0x0C, 1, 0x00085BA0, 3);
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyPosOri_BeginChannel (cdecl: readers, &stream, frames, -, &B start, A)
DECOMP_FUNC(000856E0) {
    ctx.eax = decomp::NAL_EntropyPosOri_BeginChannel(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 4), decomp::Arg(ctx, 5));
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyTrajPosOri_DecodeBlock (stdcall: context, &data, stream, frames, stride); the index a local 8 below the
// return address
DECOMP_FUNC(00085930) {
    ctx.eax = decomp::NAL_Entropy_DecodeBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                              decomp::Arg(ctx, 4), 0x10, 0x00085480, 0x20, 8, ctx.esp - 8, 0x10, 0x20);
    ctx.esp += 4 + 0x14;
}

// NAL_EntropyFloat1_DecodeBlock (stdcall: context, &data, &stream, frames, stride)
DECOMP_FUNC(0007CF20) {
    ctx.eax = decomp::NAL_EntropyFloat1_DecodeBlock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                    decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), ctx.esp, ctx.esp + 8);
    ctx.esp += 4 + 0x14;
}

// NAL_Quat_Evaluate (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(00081B90) {
    ctx.eax = decomp::NAL_Raw_Evaluate(decomp::Arg(ctx, 0), 0, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                       decomp::Arg(ctx, 4), 0x10, 0x10);
    ctx.esp += 4 + 0x14;
}

// NAL_Packed8EntropyFloat3_DecodeFrames (stdcall: context, &dst, &readers, buffer, arg5, count, stride)
DECOMP_FUNC(0007E1A0) {
    ctx.eax = decomp::NAL_PackedEntropyFloat3_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                           decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                                           decomp::Arg(ctx, 6), ctx.esp + 0x0C, 0x0007E290, 3);
    ctx.esp += 4 + 0x1C;
}

// NAL_Packed8EntropyFloat4_DecodeFrames: the Float3 one with NAL_Packed8EntropyFloat4_DecodeChannelFrames, readers 0x40
DECOMP_FUNC(00080140) {
    ctx.eax = decomp::NAL_PackedEntropyFloat3_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                           decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                                           decomp::Arg(ctx, 6), ctx.esp + 0x0C, 0x00080230, 4, 0x40);
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyPosOri_Evaluate (stdcall: context, pose, &cursor, defaults, offsets); stream A's slot left in the
// context's argument slot
DECOMP_FUNC(00082750) {
    ctx.eax = decomp::NAL_Raw_Evaluate(decomp::Arg(ctx, 0), 0, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                       decomp::Arg(ctx, 4), 0x10, 0x20, 8, ctx.esp + 4);
    ctx.esp += 4 + 0x14;
}

// NAL_PosOri_Blend (stdcall: count, dst, a, b, t)
DECOMP_FUNC(0008C9E0) {
    ctx.eax = decomp::NAL_PosOri_Blend(ctx.esp, false);
    ctx.esp += 4 + 0x14;
}

// NAL_PosOri_BlendWeighted (stdcall: count, dst, a, b, &weights)
DECOMP_FUNC(0008CB10) {
    ctx.eax = decomp::NAL_PosOri_Blend(ctx.esp, true);
    ctx.esp += 4 + 0x14;
}

// NAL_TrajPosOri_ApplyWraps (cdecl: context, dst, current, wraps, skip, offsets)
DECOMP_FUNC(00082EE0) {
    ctx.eax = decomp::NAL_TrajPosOri_ApplyWraps(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyFloat3_DecodeChannelBlock (cdecl: dst, &stream, count, stride, -, block_scale, channel_scale, -)
DECOMP_FUNC(0007DE50) {
    ctx.eax = decomp::NAL_EntropyFloat3_DecodeChannelBlock(ctx.esp, 3);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16EntropyFloat4_DecodeFrames: the Float4 one with dst aligned to 2, the int16 decoder and dst 8 apart
DECOMP_FUNC(00080E20) {
    ctx.eax = decomp::NAL_PackedEntropyFloat3_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                           decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                                           decomp::Arg(ctx, 6), ctx.esp + 0x0C, 0x00080F20, 8, 0x40, 2,
                                                           ctx.esp + 8);
    ctx.esp += 4 + 0x1C;
}

// NAL_Packed16EntropyIKSpin_DecodeFrames (stdcall: context, &dst, &readers, deltas, -, count, stride)
DECOMP_FUNC(00083500) {
    ctx.eax = decomp::NAL_PackedEntropyFloat3_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                           decomp::Arg(ctx, 3), decomp::Arg(ctx, 4), decomp::Arg(ctx, 5),
                                                           decomp::Arg(ctx, 6), ctx.esp + 0x0C, 0x0008D510, 0x1A, 0xC0, 2, 0,
                                                           0x10, 0x14, 1);
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyFloat3_Evaluate (stdcall: context, pose, &cursor, defaults, offsets); defaults + offset left in the
// context's argument slot
DECOMP_FUNC(0007E030) {
    ctx.eax = decomp::NAL_Raw_Evaluate(decomp::Arg(ctx, 0), ctx.esp + 4, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3),
                                       decomp::Arg(ctx, 4), 4, 0x0C, 4);
    ctx.esp += 4 + 0x14;
}

// NAL_Packed8Quat_DecodeBlock (stdcall: context, &data, &stream, frames, stride)
DECOMP_FUNC(000860A0) {
    ctx.eax = decomp::NAL_PackedQuat_DecodeBlock(ctx.esp, 1, 0x00085BA0, 3);
    ctx.esp += 4 + 0x14;
}

// NAL_Packed16Quat_DecodeBlock (stdcall: context, &data, &stream, frames, stride)
DECOMP_FUNC(00086730) {
    ctx.eax = decomp::NAL_PackedQuat_DecodeBlock(ctx.esp, 2, 0x00086280, 8);
    ctx.esp += 4 + 0x14;
}

// NAL_EntropyTrajPosOri_Evaluate (stdcall: context, pose, &cursor, defaults, offsets); the index in the context's
// argument slot
namespace decomp::exact {
static void NAL_Raw_Evaluate_000830E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 000830E0 sub esp, 0x08
    c.ecx = R32(c.esp + 0x14u);  // 000830E3 mov ecx, [esp+0x14]
    c.edx = R32(c.ecx);  // 000830E7 mov edx, [ecx]
    c.edx = c.edx + 0xFu;  // 000830E9 add edx, 0x0F
    Push(c, c.ebx);  // 000830EC push ebx
    c.ebx = R32(c.esp + 0x10u);  // 000830ED mov ebx, [esp+0x10]
    c.eax = R32(c.ebx + 0x8u);  // 000830F1 mov eax, [ebx+0x08]
    c.edx = c.edx & 0xFFFFFFF0u;  // 000830F4 and edx, 0xFFFFFFF0
    Push(c, c.ebp);  // 000830F7 push ebp
    c.ebp = R32(c.ebx + 0xCu);  // 000830F8 mov ebp, [ebx+0x0C]
    W32(c.ecx, c.edx);  // 000830FB mov [ecx], edx
    c.ecx = R32(c.ebp);  // 000830FD mov ecx, [ebp]
    c.ecx = c.ecx + 0x3u;  // 00083100 add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00083103 and ecx, 0xFFFFFFFC
    c.ecx = c.ecx + 0x4u;  // 00083106 add ecx, 0x04
    W32(c.ebp, c.ecx);  // 00083109 mov [ebp], ecx
    c.edx = R32(c.eax);  // 0008310C mov edx, [eax]
    c.edx = c.edx + 0x3u;  // 0008310E add edx, 0x03
    W32(c.esp + 0xCu, c.eax);  // 00083111 mov [esp+0x0C], eax
    c.edx = c.edx & 0xFFFFFFFCu;  // 00083115 and edx, 0xFFFFFFFC
    W32(c.eax, c.edx);  // 00083118 mov [eax], edx
    c.eax = R32(c.ebp);  // 0008311A mov eax, [ebp]
    c.eax = c.eax + 0xFu;  // 0008311D add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00083120 and eax, 0xFFFFFFF0
    W32(c.ebp, c.eax);  // 00083123 mov [ebp], eax
    c.eax = R32(c.ebx + 0x4u);  // 00083126 mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083129 mov ecx, [eax+0x28]
    Push(c, c.esi);  // 0008312C push esi
    c.esi = 0u;  // 0008312D xor esi, esi
    ua = c.ecx;
    W32(c.esp + 0x18u, c.esi);  // 00083131 mov [esp+0x18], esi
    if (int32_t(ua) <= 0) goto loc_000831EE;  // 00083135 jle 0x000831EE
    Push(c, c.edi);  // 0008313B push edi
    c.esp = c.esp;  // 0008313C lea esp, [esp]
loc_00083140:
    c.ecx = R32(c.eax + 0x24u);  // 00083140 mov ecx, [eax+0x24]
    c.eax = R32(c.esp + 0x2Cu);  // 00083143 mov eax, [esp+0x2C]
    c.ecx = c.ecx + c.esi;  // 00083147 add ecx, esi
    if (int32_t(R32(c.eax + c.ecx * 4)) >= int32_t(0x0u)) {  // 0008314D jl 0x000831A9
        c.edx = R32(c.ebx + 0x4u);  // 0008314F mov edx, [ebx+0x04]
        c.ecx = R32(c.edx + 0x24u);  // 00083152 mov ecx, [edx+0x24]
        c.edx = R32(c.esp + 0x28u);  // 00083155 mov edx, [esp+0x28]
        c.ecx = c.ecx + c.esi;  // 00083159 add ecx, esi
        c.eax = R32(c.eax + c.ecx * 4);  // 0008315B mov eax, [eax+ecx*4]
        c.edx = c.edx + c.eax;  // 0008315E add edx, eax
        W32(c.esp + 0x10u, c.edx);  // 00083160 mov [esp+0x10], edx
        c.edx = R32(c.esp + 0x20u);  // 00083164 mov edx, [esp+0x20]
        c.edi = c.eax + c.edx * 1;  // 00083168 lea edi, [eax+edx*1]
        c.eax = c.ecx;  // 0008316B mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008316D cdq
        c.edx = c.edx & 0x1Fu;  // 0008316E and edx, 0x1F
        c.eax = c.eax + c.edx;  // 00083171 add eax, edx
        c.edx = R32(c.ebx);  // 00083173 mov edx, [ebx]
        c.edx = R32(c.edx + 0x54u);  // 00083175 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 00083178 and ecx, 0x1F
        c.esi = 0x1u;  // 0008317B mov esi, 0x01
        c.esi = c.esi << (c.ecx & 31);  // 00083180 shl esi, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00083182 sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.esi;
        c.ecx = 0x8u;  // 00083188 mov ecx, 0x08
        if ((ua & ub) != 0) {  // 0008318D jz 0x0008319D
            c.eax = R32(c.esp + 0x24u);  // 0008318F mov eax, [esp+0x24]
            c.esi = R32(c.eax);  // 00083193 mov esi, [eax]
            x86_rep_movs(c, kernel::g_base, 4);  // 00083195 rep movsd
            c.esi = R32(c.esp + 0x1Cu);  // 00083197 mov esi, [esp+0x1C]
            goto loc_000831C8;  // 0008319B jmp 0x000831C8
        }
        c.esi = R32(c.esp + 0x10u);  // 0008319D mov esi, [esp+0x10]
        x86_rep_movs(c, kernel::g_base, 4);  // 000831A1 rep movsd
        c.esi = R32(c.esp + 0x1Cu);  // 000831A3 mov esi, [esp+0x1C]
        goto loc_000831D3;  // 000831A7 jmp 0x000831D3
    }
    c.eax = c.ecx;  // 000831A9 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000831AB cdq
    c.edx = c.edx & 0x1Fu;  // 000831AC and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000831AF add eax, edx
    c.edx = R32(c.ebx);  // 000831B1 mov edx, [ebx]
    c.edx = R32(c.edx + 0x54u);  // 000831B3 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000831B6 and ecx, 0x1F
    c.edi = 0x1u;  // 000831B9 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 000831BE shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000831C0 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_000831D3;  // 000831C6 jz 0x000831D3
loc_000831C8:
    c.eax = R32(c.esp + 0x24u);  // 000831C8 mov eax, [esp+0x24]
    W32(c.eax, R32(c.eax) + 0x20u);  // 000831CC add dword ptr [eax], 0x20
    W32(c.ebp, R32(c.ebp) + 0x20u);  // 000831CF add dword ptr [ebp], 0x20
loc_000831D3:
    c.eax = R32(c.esp + 0x14u);  // 000831D3 mov eax, [esp+0x14]
    W32(c.eax, R32(c.eax) + 0x8u);  // 000831D7 add dword ptr [eax], 0x08
    c.eax = R32(c.ebx + 0x4u);  // 000831DA mov eax, [ebx+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000831DD mov ecx, [eax+0x28]
    c.esi = c.esi + 1u;  // 000831E0 inc esi
    ua = c.esi; ub = c.ecx;
    W32(c.esp + 0x1Cu, c.esi);  // 000831E3 mov [esp+0x1C], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_00083140;  // 000831E7 jl 0x00083140
    c.edi = Pop(c);  // 000831ED pop edi
loc_000831EE:
    c.esi = Pop(c);  // 000831EE pop esi
    c.ebp = Pop(c);  // 000831EF pop ebp
    c.ebx = Pop(c);  // 000831F0 pop ebx
    c.esp = c.esp + 0x8u;  // 000831F1 add esp, 0x08
    return Ret(c, 0x14);  // 000831F4 ret 0x14
}
}  // namespace decomp::exact
DECOMP_FUNC(000830E0) { decomp::exact::NAL_Raw_Evaluate_000830E0(ctx); }

// NAL_EntropyQuat_Evaluate (stdcall: context, pose, &cursor, defaults, offsets); defaults + offset left in the
// context's argument slot
namespace decomp::exact {
static void NAL_Raw_Evaluate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00081D40 push ecx
    Push(c, c.ebx);  // 00081D41 push ebx
    Push(c, c.ebp);  // 00081D42 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 00081D43 mov ebp, [esp+0x18]
    c.edx = R32(c.ebp);  // 00081D47 mov edx, [ebp]
    c.edx = c.edx + 0xFu;  // 00081D4A add edx, 0x0F
    c.edx = c.edx & 0xFFFFFFF0u;  // 00081D4D and edx, 0xFFFFFFF0
    Push(c, c.esi);  // 00081D50 push esi
    c.esi = R32(c.esp + 0x14u);  // 00081D51 mov esi, [esp+0x14]
    c.eax = R32(c.esi + 0x8u);  // 00081D55 mov eax, [esi+0x08]
    c.ecx = R32(c.esi + 0xCu);  // 00081D58 mov ecx, [esi+0x0C]
    W32(c.ebp, c.edx);  // 00081D5B mov [ebp], edx
    c.edx = R32(c.ecx);  // 00081D5E mov edx, [ecx]
    c.edx = c.edx + 0x3u;  // 00081D60 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 00081D63 and edx, 0xFFFFFFFC
    c.edx = c.edx + 0x4u;  // 00081D66 add edx, 0x04
    W32(c.ecx, c.edx);  // 00081D69 mov [ecx], edx
    c.ecx = R32(c.eax);  // 00081D6B mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 00081D6D add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 00081D70 and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 00081D73 mov [eax], ecx
    W32(c.esp + 0xCu, c.eax);  // 00081D75 mov [esp+0x0C], eax
    c.eax = R32(c.esi + 0x4u);  // 00081D79 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081D7C mov ecx, [eax+0x28]
    c.ebx = 0u;  // 00081D7F xor ebx, ebx
    if (int32_t(c.ecx) <= 0) goto loc_00081E4B;  // 00081D83 jle 0x00081E4B
    Push(c, c.edi);  // 00081D89 push edi
loc_00081D8A:
    c.eax = R32(c.eax + 0x24u);  // 00081D8A mov eax, [eax+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00081D8D mov edx, [esp+0x28]
    c.ecx = c.eax + c.ebx * 1;  // 00081D91 lea ecx, [eax+ebx*1]
    if (int32_t(R32(c.edx + c.ecx * 4)) >= int32_t(0x0u)) {  // 00081D98 jl 0x00081E11
        c.ecx = R32(c.esi + 0x4u);  // 00081D9A mov ecx, [esi+0x04]
        c.eax = R32(c.ecx + 0x24u);  // 00081D9D mov eax, [ecx+0x24]
        c.ecx = c.eax + c.ebx * 1;  // 00081DA0 lea ecx, [eax+ebx*1]
        c.eax = R32(c.edx + c.ecx * 4);  // 00081DA3 mov eax, [edx+ecx*4]
        c.edx = R32(c.esp + 0x24u);  // 00081DA6 mov edx, [esp+0x24]
        c.edx = c.edx + c.eax;  // 00081DAA add edx, eax
        W32(c.esp + 0x18u, c.edx);  // 00081DAC mov [esp+0x18], edx
        c.edx = R32(c.esp + 0x1Cu);  // 00081DB0 mov edx, [esp+0x1C]
        c.edi = c.eax + c.edx * 1;  // 00081DB4 lea edi, [eax+edx*1]
        c.eax = c.ecx;  // 00081DB7 mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081DB9 cdq
        c.edx = c.edx & 0x1Fu;  // 00081DBA and edx, 0x1F
        c.eax = c.eax + c.edx;  // 00081DBD add eax, edx
        c.edx = R32(c.esi);  // 00081DBF mov edx, [esi]
        c.edx = R32(c.edx + 0x54u);  // 00081DC1 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 00081DC4 and ecx, 0x1F
        c.ebp = 0x1u;  // 00081DC7 mov ebp, 0x01
        c.ebp = c.ebp << (c.ecx & 31);  // 00081DCC shl ebp, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00081DCE sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.ebp;
        c.ebp = R32(c.esp + 0x20u);  // 00081DD4 mov ebp, [esp+0x20]
        if ((ua & ub) != 0) {  // 00081DD8 jz 0x00081DF5
            c.eax = R32(c.ebp);  // 00081DDA mov eax, [ebp]
            c.ecx = R32(c.eax);  // 00081DDD mov ecx, [eax]
            W32(c.edi, c.ecx);  // 00081DDF mov [edi], ecx
            c.edx = R32(c.eax + 0x4u);  // 00081DE1 mov edx, [eax+0x04]
            W32(c.edi + 0x4u, c.edx);  // 00081DE4 mov [edi+0x04], edx
            c.ecx = R32(c.eax + 0x8u);  // 00081DE7 mov ecx, [eax+0x08]
            W32(c.edi + 0x8u, c.ecx);  // 00081DEA mov [edi+0x08], ecx
            c.edx = R32(c.eax + 0xCu);  // 00081DED mov edx, [eax+0x0C]
            W32(c.edi + 0xCu, c.edx);  // 00081DF0 mov [edi+0x0C], edx
            goto loc_00081E30;  // 00081DF3 jmp 0x00081E30
        }
        c.eax = R32(c.esp + 0x18u);  // 00081DF5 mov eax, [esp+0x18]
        c.ecx = R32(c.eax);  // 00081DF9 mov ecx, [eax]
        W32(c.edi, c.ecx);  // 00081DFB mov [edi], ecx
        c.edx = R32(c.eax + 0x4u);  // 00081DFD mov edx, [eax+0x04]
        W32(c.edi + 0x4u, c.edx);  // 00081E00 mov [edi+0x04], edx
        c.ecx = R32(c.eax + 0x8u);  // 00081E03 mov ecx, [eax+0x08]
        W32(c.edi + 0x8u, c.ecx);  // 00081E06 mov [edi+0x08], ecx
        c.edx = R32(c.eax + 0xCu);  // 00081E09 mov edx, [eax+0x0C]
        W32(c.edi + 0xCu, c.edx);  // 00081E0C mov [edi+0x0C], edx
        goto loc_00081E34;  // 00081E0F jmp 0x00081E34
    }
    c.eax = c.ecx;  // 00081E11 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00081E13 cdq
    c.edx = c.edx & 0x1Fu;  // 00081E14 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00081E17 add eax, edx
    c.edx = R32(c.esi);  // 00081E19 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00081E1B mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00081E1E and ecx, 0x1F
    c.edi = 0x1u;  // 00081E21 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00081E26 shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00081E28 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_00081E34;  // 00081E2E jz 0x00081E34
loc_00081E30:
    W32(c.ebp, R32(c.ebp) + 0x10u);  // 00081E30 add dword ptr [ebp], 0x10
loc_00081E34:
    c.eax = R32(c.esp + 0x10u);  // 00081E34 mov eax, [esp+0x10]
    W32(c.eax, R32(c.eax) + 0x4u);  // 00081E38 add dword ptr [eax], 0x04
    c.eax = R32(c.esi + 0x4u);  // 00081E3B mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00081E3E mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 00081E41 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_00081D8A;  // 00081E44 jl 0x00081D8A
    c.edi = Pop(c);  // 00081E4A pop edi
loc_00081E4B:
    c.esi = Pop(c);  // 00081E4B pop esi
    c.ebp = Pop(c);  // 00081E4C pop ebp
    c.ebx = Pop(c);  // 00081E4D pop ebx
    c.ecx = Pop(c);  // 00081E4E pop ecx
    return Ret(c, 0x14);  // 00081E4F ret 0x14
}
}  // namespace decomp::exact
DECOMP_FUNC(00081D40) { decomp::exact::NAL_Raw_Evaluate(ctx); }

// NAL_EntropyQuat_DecodeBlock (stdcall: context, &data, &stream, frames, stride)
DECOMP_FUNC(00084E10) {
    ctx.eax = decomp::NAL_PackedQuat_DecodeBlock(ctx.esp, 0x10, 0x00084970, 0x10, false);
    ctx.esp += 4 + 0x14;
}

// NAL_EntropyTrajPosOri_ApplyWraps (cdecl: context, dst, current, wraps, skip, offsets)
namespace decomp::exact {
static void NAL_TrajPosOri_ApplyWraps(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00083380 sub esp, 0x08
    Push(c, c.ebx);  // 00083383 push ebx
    Push(c, c.esi);  // 00083384 push esi
    c.esi = R32(c.esp + 0x14u);  // 00083385 mov esi, [esp+0x14]
    c.ecx = R32(c.esi + 0x8u);  // 00083389 mov ecx, [esi+0x08]
    Push(c, c.edi);  // 0008338C push edi
    c.edi = R32(c.esi + 0xCu);  // 0008338D mov edi, [esi+0x0C]
    c.eax = R32(c.edi);  // 00083390 mov eax, [edi]
    c.eax = c.eax + 0x3u;  // 00083392 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 00083395 and eax, 0xFFFFFFFC
    W32(c.edi, c.eax);  // 00083398 mov [edi], eax
    c.edx = R32(c.ecx);  // 0008339A mov edx, [ecx]
    W32(c.esp + 0xCu, c.eax);  // 0008339C mov [esp+0x0C], eax
    c.eax = c.eax + 0x4u;  // 000833A0 add eax, 0x04
    W32(c.edi, c.eax);  // 000833A3 mov [edi], eax
    c.eax = R32(c.ecx);  // 000833A5 mov eax, [ecx]
    c.eax = c.eax + 0x3u;  // 000833A7 add eax, 0x03
    c.eax = c.eax & 0xFFFFFFFCu;  // 000833AA and eax, 0xFFFFFFFC
    W32(c.ecx, c.eax);  // 000833AD mov [ecx], eax
    W32(c.esp + 0x18u, c.ecx);  // 000833AF mov [esp+0x18], ecx
    c.ecx = R32(c.edi);  // 000833B3 mov ecx, [edi]
    c.ecx = c.ecx + 0xFu;  // 000833B5 add ecx, 0x0F
    c.ecx = c.ecx & 0xFFFFFFF0u;  // 000833B8 and ecx, 0xFFFFFFF0
    W32(c.edi, c.ecx);  // 000833BB mov [edi], ecx
    c.eax = R32(c.esi + 0x4u);  // 000833BD mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000833C0 mov ecx, [eax+0x28]
    c.ebx = 0u;  // 000833C3 xor ebx, ebx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 000833C7 mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_00083486;  // 000833CB jle 0x00083486
    Push(c, c.ebp);  // 000833D1 push ebp
loc_000833D2:
    c.edx = R32(c.eax + 0x24u);  // 000833D2 mov edx, [eax+0x24]
    c.eax = R32(c.esp + 0x30u);  // 000833D5 mov eax, [esp+0x30]
    c.ecx = c.edx + c.ebx * 1;  // 000833D9 lea ecx, [edx+ebx*1]
    if (int32_t(R32(c.eax + c.ecx * 4)) < int32_t(0x0u)) goto loc_00083445;  // 000833E0 jl 0x00083445
    c.eax = c.ecx;  // 000833E2 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000833E4 cdq
    c.edx = c.edx & 0x1Fu;  // 000833E5 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 000833E8 add eax, edx
    c.edx = R32(c.esi);  // 000833EA mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 000833EC mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 000833EF and ecx, 0x1F
    c.ebp = 0x1u;  // 000833F2 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 000833F7 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 000833F9 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) == 0) goto loc_00083445;  // 000833FF jz 0x00083445
    c.eax = R32(c.esi + 0x4u);  // 00083401 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 00083404 mov ecx, [eax+0x24]
    c.edx = R32(c.esp + 0x30u);  // 00083407 mov edx, [esp+0x30]
    c.ecx = c.ecx + c.ebx;  // 0008340B add ecx, ebx
    c.eax = R32(c.edx + c.ecx * 4);  // 0008340D mov eax, [edx+ecx*4]
    c.ecx = R32(c.esp + 0x2Cu);  // 00083410 mov ecx, [esp+0x2C]
    c.edx = R32(c.edi);  // 00083414 mov edx, [edi]
    Push(c, c.ecx);  // 00083416 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00083417 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0008341B push edx
    c.edx = R32(c.ecx);  // 0008341C mov edx, [ecx]
    c.ecx = R32(c.esp + 0x18u);  // 0008341E mov ecx, [esp+0x18]
    Push(c, c.edx);  // 00083422 push edx
    c.edx = R32(c.esp + 0x20u);  // 00083423 mov edx, [esp+0x20]
    Push(c, c.ecx);  // 00083427 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 00083428 mov ecx, [esp+0x38]
    Push(c, c.edx);  // 0008342C push edx
    c.edx = R32(c.esp + 0x38u);  // 0008342D mov edx, [esp+0x38]
    Push(c, c.ecx);  // 00083431 push ecx
    c.ecx = c.eax + c.edx * 1;  // 00083432 lea ecx, [eax+edx*1]
    c.edx = R32(c.esp + 0x38u);  // 00083435 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 00083439 push ecx
    c.eax = c.eax + c.edx;  // 0008343A add eax, edx
    Push(c, c.eax);  // 0008343C push eax
    CallAt(c, 0x0008D3F0, 0x00083442);  // 0008343D call 0x0008D3F0
    c.esp = c.esp + 0x20u;  // 00083442 add esp, 0x20
loc_00083445:
    c.eax = R32(c.esi + 0x4u);  // 00083445 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x24u);  // 00083448 mov ecx, [eax+0x24]
    c.ecx = c.ecx + c.ebx;  // 0008344B add ecx, ebx
    c.eax = c.ecx;  // 0008344D mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0008344F cdq
    c.edx = c.edx & 0x1Fu;  // 00083450 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 00083453 add eax, edx
    c.edx = R32(c.esi);  // 00083455 mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 00083457 mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 0008345A and ecx, 0x1F
    c.ebp = 0x1u;  // 0008345D mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00083462 shl ebp, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00083464 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.ebp) != 0) {  // 0008346A jz 0x0008346F
        W32(c.edi, R32(c.edi) + 0x20u);  // 0008346C add dword ptr [edi], 0x20
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0008346F mov eax, [esp+0x1C]
    W32(c.eax, R32(c.eax) + 0x8u);  // 00083473 add dword ptr [eax], 0x08
    c.eax = R32(c.esi + 0x4u);  // 00083476 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00083479 mov ecx, [eax+0x28]
    c.ebx = c.ebx + 1u;  // 0008347C inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_000833D2;  // 0008347F jl 0x000833D2
    c.ebp = Pop(c);  // 00083485 pop ebp
loc_00083486:
    c.edi = Pop(c);  // 00083486 pop edi
    c.esi = Pop(c);  // 00083487 pop esi
    c.ebx = Pop(c);  // 00083488 pop ebx
    c.esp = c.esp + 0x8u;  // 00083489 add esp, 0x08
    return Ret(c);  // 0008348C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00083380) { decomp::exact::NAL_TrajPosOri_ApplyWraps(ctx); }

// NAL_Packed8Quat_Evaluate (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(00084F30) {
    ctx.eax = decomp::NAL_Packed8Quat_Evaluate(ctx.esp);
    ctx.esp += 4 + 0x14;
}

// the packed entropy Evaluate slots (stdcall: context, pose, &cursor, defaults, offsets)
DECOMP_FUNC(0007E8A0) {  // NAL_Packed8EntropyFloat3_Evaluate
    ctx.eax = decomp::NAL_PackedEntropyFloat_Evaluate(ctx.esp, 1, 3, 0x0C, 0x0007E9D0);
    ctx.esp += 4 + 0x14;
}
DECOMP_FUNC(0007F310) {  // NAL_Packed16EntropyFloat3_Evaluate
    ctx.eax = decomp::NAL_PackedEntropyFloat_Evaluate(ctx.esp, 2, 6, 0x0C, 0x0007F440);
    ctx.esp += 4 + 0x14;
}
DECOMP_FUNC(00080A00) {  // NAL_Packed8EntropyFloat4_Evaluate
    ctx.eax = decomp::NAL_PackedEntropyFloat_Evaluate(ctx.esp, 1, 4, 0x10, 0x00080B30);
    ctx.esp += 4 + 0x14;
}
DECOMP_FUNC(00081700) {  // NAL_Packed16EntropyFloat4_Evaluate
    ctx.eax = decomp::NAL_PackedEntropyFloat_Evaluate(ctx.esp, 2, 8, 0x10, 0x00081840);
    ctx.esp += 4 + 0x14;
}

// NAL_Packed16Quat_Evaluate (stdcall: context, pose, &cursor, defaults, offsets)
namespace decomp::exact {
static void NAL_Packed8Quat_Evaluate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00082170 push ebp
    c.ebp = c.esp;  // 00082171 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00082173 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 00082176 sub esp, 0x24
    Push(c, c.ebx);  // 00082179 push ebx
    Push(c, c.esi);  // 0008217A push esi
    Push(c, c.edi);  // 0008217B push edi
    c.ebx = R32(c.ebp + 0x10u);  // 0008217C mov ebx, [ebp+0x10]
    c.edx = R32(c.ebx);  // 0008217F mov edx, [ebx]
    c.edx = c.edx + 1u;  // 00082181 inc edx
    c.edx = c.edx & 0xFFFFFFFEu;  // 00082182 and edx, 0xFFFFFFFE
    c.esi = R32(c.ebp + 0x8u);  // 00082185 mov esi, [ebp+0x08]
    c.eax = R32(c.esi + 0x8u);  // 00082188 mov eax, [esi+0x08]
    c.ecx = R32(c.esi + 0xCu);  // 0008218B mov ecx, [esi+0x0C]
    W32(c.ebx, c.edx);  // 0008218E mov [ebx], edx
    c.edx = R32(c.ecx);  // 00082190 mov edx, [ecx]
    c.edx = c.edx + 0x3u;  // 00082192 add edx, 0x03
    c.edx = c.edx & 0xFFFFFFFCu;  // 00082195 and edx, 0xFFFFFFFC
    c.edx = c.edx + 0x4u;  // 00082198 add edx, 0x04
    W32(c.ecx, c.edx);  // 0008219B mov [ecx], edx
    c.ecx = R32(c.eax);  // 0008219D mov ecx, [eax]
    c.ecx = c.ecx + 0x3u;  // 0008219F add ecx, 0x03
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 000821A2 and ecx, 0xFFFFFFFC
    W32(c.eax, c.ecx);  // 000821A5 mov [eax], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 000821A7 mov [esp+0x1C], eax
    c.eax = R32(c.esi + 0x4u);  // 000821AB mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 000821AE mov ecx, [eax+0x28]
    c.edx = 0u;  // 000821B1 xor edx, edx
    ua = c.ecx;
    W32(c.esp + 0x14u, c.edx);  // 000821B5 mov [esp+0x14], edx
    if (int32_t(ua) <= 0) goto loc_00082298;  // 000821B9 jle 0x00082298
loc_000821BF:
    c.eax = R32(c.eax + 0x24u);  // 000821BF mov eax, [eax+0x24]
    c.edi = R32(c.ebp + 0x18u);  // 000821C2 mov edi, [ebp+0x18]
    c.ecx = c.eax + c.edx * 1;  // 000821C5 lea ecx, [eax+edx*1]
    if (int32_t(R32(c.edi + c.ecx * 4)) >= int32_t(0x0u)) {  // 000821CC jl 0x00082254
        c.ecx = R32(c.esi + 0x4u);  // 000821D2 mov ecx, [esi+0x04]
        c.eax = R32(c.ecx + 0x24u);  // 000821D5 mov eax, [ecx+0x24]
        c.ecx = c.eax + c.edx * 1;  // 000821D8 lea ecx, [eax+edx*1]
        c.eax = R32(c.edi + c.ecx * 4);  // 000821DB mov eax, [edi+ecx*4]
        c.edx = R32(c.ebp + 0x14u);  // 000821DE mov edx, [ebp+0x14]
        c.edx = c.edx + c.eax;  // 000821E1 add edx, eax
        W32(c.esp + 0x18u, c.edx);  // 000821E3 mov [esp+0x18], edx
        c.edx = R32(c.ebp + 0xCu);  // 000821E7 mov edx, [ebp+0x0C]
        c.edi = c.eax + c.edx * 1;  // 000821EA lea edi, [eax+edx*1]
        c.eax = c.ecx;  // 000821ED mov eax, ecx
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000821EF cdq
        c.edx = c.edx & 0x1Fu;  // 000821F0 and edx, 0x1F
        c.eax = c.eax + c.edx;  // 000821F3 add eax, edx
        c.edx = R32(c.esi);  // 000821F5 mov edx, [esi]
        c.edx = R32(c.edx + 0x54u);  // 000821F7 mov edx, [edx+0x54]
        c.ecx = c.ecx & 0x1Fu;  // 000821FA and ecx, 0x1F
        c.ebx = 0x1u;  // 000821FD mov ebx, 0x01
        c.ebx = c.ebx << (c.ecx & 31);  // 00082202 shl ebx, cl
        c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00082204 sar eax, 0x05
        ua = R32(c.edx + c.eax * 4); ub = c.ebx;
        c.ebx = R32(c.ebp + 0x10u);  // 0008220A mov ebx, [ebp+0x10]
        if ((ua & ub) != 0) {  // 0008220D jz 0x00082238
            c.ecx = R32(c.ebx);  // 0008220F mov ecx, [ebx]
            c.eax = c.esp + 0x20u;  // 00082211 lea eax, [esp+0x20]
            Push(c, c.eax);  // 00082215 push eax
            CallAt(c, 0x000822B0, 0x0008221B);  // 00082216 call 0x000822B0
            c.ecx = R32(c.esp + 0x20u);  // 0008221B mov ecx, [esp+0x20]
            c.edx = R32(c.esp + 0x24u);  // 0008221F mov edx, [esp+0x24]
            c.eax = R32(c.esp + 0x28u);  // 00082223 mov eax, [esp+0x28]
            W32(c.edi, c.ecx);  // 00082227 mov [edi], ecx
            c.ecx = R32(c.esp + 0x2Cu);  // 00082229 mov ecx, [esp+0x2C]
            W32(c.edi + 0x4u, c.edx);  // 0008222D mov [edi+0x04], edx
            W32(c.edi + 0x8u, c.eax);  // 00082230 mov [edi+0x08], eax
            W32(c.edi + 0xCu, c.ecx);  // 00082233 mov [edi+0x0C], ecx
            goto loc_00082273;  // 00082236 jmp 0x00082273
        }
        c.eax = R32(c.esp + 0x18u);  // 00082238 mov eax, [esp+0x18]
        c.edx = R32(c.eax);  // 0008223C mov edx, [eax]
        W32(c.edi, c.edx);  // 0008223E mov [edi], edx
        c.ecx = R32(c.eax + 0x4u);  // 00082240 mov ecx, [eax+0x04]
        W32(c.edi + 0x4u, c.ecx);  // 00082243 mov [edi+0x04], ecx
        c.edx = R32(c.eax + 0x8u);  // 00082246 mov edx, [eax+0x08]
        W32(c.edi + 0x8u, c.edx);  // 00082249 mov [edi+0x08], edx
        c.eax = R32(c.eax + 0xCu);  // 0008224C mov eax, [eax+0x0C]
        W32(c.edi + 0xCu, c.eax);  // 0008224F mov [edi+0x0C], eax
        goto loc_00082276;  // 00082252 jmp 0x00082276
    }
    c.eax = c.ecx;  // 00082254 mov eax, ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00082256 cdq
    c.edx = c.edx & 0x1Fu;  // 00082257 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008225A add eax, edx
    c.edx = R32(c.esi);  // 0008225C mov edx, [esi]
    c.edx = R32(c.edx + 0x54u);  // 0008225E mov edx, [edx+0x54]
    c.ecx = c.ecx & 0x1Fu;  // 00082261 and ecx, 0x1F
    c.edi = 0x1u;  // 00082264 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00082269 shl edi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0008226B sar eax, 0x05
    if ((R32(c.edx + c.eax * 4) & c.edi) == 0) goto loc_00082276;  // 00082271 jz 0x00082276
loc_00082273:
    W32(c.ebx, R32(c.ebx) + 0x8u);  // 00082273 add dword ptr [ebx], 0x08
loc_00082276:
    c.eax = R32(c.esp + 0x1Cu);  // 00082276 mov eax, [esp+0x1C]
    c.ecx = R32(c.eax);  // 0008227A mov ecx, [eax]
    c.edx = R32(c.esp + 0x14u);  // 0008227C mov edx, [esp+0x14]
    c.ecx = c.ecx + 0x4u;  // 00082280 add ecx, 0x04
    W32(c.eax, c.ecx);  // 00082283 mov [eax], ecx
    c.eax = R32(c.esi + 0x4u);  // 00082285 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x28u);  // 00082288 mov ecx, [eax+0x28]
    c.edx = c.edx + 1u;  // 0008228B inc edx
    ua = c.edx; ub = c.ecx;
    W32(c.esp + 0x14u, c.edx);  // 0008228E mov [esp+0x14], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_000821BF;  // 00082292 jl 0x000821BF
loc_00082298:
    c.edi = Pop(c);  // 00082298 pop edi
    c.esi = Pop(c);  // 00082299 pop esi
    c.ebx = Pop(c);  // 0008229A pop ebx
    c.esp = c.ebp;  // 0008229B mov esp, ebp
    c.ebp = Pop(c);  // 0008229D pop ebp
    return Ret(c, 0x14);  // 0008229E ret 0x14
}
}  // namespace decomp::exact
DECOMP_FUNC(00082170) { decomp::exact::NAL_Packed8Quat_Evaluate(ctx); }

// NAL_EntropyFloat3_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(0007DC40) {
    ctx.eax = decomp::NAL_EntropyFloat3_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 5), decomp::Arg(ctx, 6));
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyFloat4_DecodeChannelBlock (cdecl: dst, &stream, count, stride, -, block_scale, channel_scale, -)
DECOMP_FUNC(0007FCB0) {
    ctx.eax = decomp::NAL_EntropyFloat3_DecodeChannelBlock(ctx.esp, 4);
    decomp::ReturnCdecl(ctx);
}

// NAL_EntropyFloat4_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(0007FA70) {
    ctx.eax = decomp::NAL_EntropyFloat3_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 5), decomp::Arg(ctx, 6), 4);
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyPosOri_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(00085240) {
    ctx.eax = decomp::NAL_EntropyPosOri_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 5), decomp::Arg(ctx, 6));
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyTrajPosOri_DecodeFrames (stdcall: context, &dst, &readers, -, -, count, stride)
DECOMP_FUNC(000857B0) {
    ctx.eax = decomp::NAL_EntropyPosOri_DecodeFrames(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                     decomp::Arg(ctx, 5), decomp::Arg(ctx, 6), true);
    ctx.esp += 4 + 0x1C;
}

// NAL_EntropyPosOri_DecodeChannelBlock (cdecl: out, &stream, frames, stride, -, &block scale, ranges, -)
DECOMP_FUNC(00085480) {
    ctx.eax = decomp::NAL_EntropyPosOri_DecodeChannelBlock(ctx.esp);
    decomp::ReturnCdecl(ctx);
}

// the packed entropy DecodeChannelFrames (cdecl: readers, out, buffer, -, count, stride, -, &block scale, ranges, -)
DECOMP_FUNC(0007E290) {  // NAL_Packed8EntropyFloat3_DecodeChannelFrames
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelFrames(ctx.esp, 3, false);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0007ECD0) {  // NAL_Packed16EntropyFloat3_DecodeChannelFrames
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelFrames(ctx.esp, 3, true);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00080230) {  // NAL_Packed8EntropyFloat4_DecodeChannelFrames
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelFrames(ctx.esp, 4, false);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00080F20) {  // NAL_Packed16EntropyFloat4_DecodeChannelFrames
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelFrames(ctx.esp, 4, true);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16EntropyIKSpin_DecodeChannel (cdecl: readers, out, deltas, -, count, stride, -, &block scale, ranges, &flag)
DECOMP_FUNC(0008D510) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_DecodeChannel(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2),
                                                              decomp::Arg(ctx, 4), decomp::Arg(ctx, 5), decomp::Arg(ctx, 7),
                                                              decomp::Arg(ctx, 8), decomp::Arg(ctx, 9));
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16EntropyIKSpin_BeginChannel (cdecl: reader, &stream, frames, -, &scale, block, &flag)
DECOMP_FUNC(00086920) {
    ctx.eax = decomp::NAL_Packed16EntropyIKSpin_BeginChannel(ctx.esp, ctx.ebp);
    decomp::ReturnCdecl(ctx);
}

// NAL_Float3_Blend (stdcall: count, dst, a, b, t)
DECOMP_FUNC(0008BAB0) {
    ctx.eax = decomp::NAL_Float_Blend(ctx.esp, 3);
    ctx.esp += 4 + 0x14;
}

// NAL_Float4_Blend (stdcall: count, dst, a, b, t)
DECOMP_FUNC(0008C0C0) {
    ctx.eax = decomp::NAL_Float_Blend(ctx.esp, 4);
    ctx.esp += 4 + 0x14;
}

// NAL_Float3_BlendWeighted (stdcall: count, dst, a, b, &weights)
DECOMP_FUNC(0008BD80) {
    ctx.eax = decomp::NAL_Float_BlendWeighted(ctx.esp, 3);
    ctx.esp += 4 + 0x14;
}

// NAL_Float4_BlendWeighted (stdcall: count, dst, a, b, &weights)
DECOMP_FUNC(0008C4A0) {
    ctx.eax = decomp::NAL_Float_BlendWeighted(ctx.esp, 4);
    ctx.esp += 4 + 0x14;
}

// NAL_Packed8EntropyFloat3_DecodeChannelBlock (cdecl: out, &stream, count, stride, -, &scale, ranges)
DECOMP_FUNC(0007E550) {
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelBlock(ctx.esp, 3, 1);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed8EntropyFloat4_DecodeChannelBlock (cdecl: out, &stream, count, stride, -, &scale, ranges)
DECOMP_FUNC(00080590) {
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelBlock(ctx.esp, 4, 1);
    decomp::ReturnCdecl(ctx);
}

// NAL_Packed16EntropyFloat4_DecodeChannelBlock (cdecl: out, &stream, count, stride, -, &scale, ranges)
DECOMP_FUNC(00081290) {
    ctx.eax = decomp::NAL_PackedEntropyFloat_DecodeChannelBlock(ctx.esp, 4, 2);
    decomp::ReturnCdecl(ctx);
}

// NAL_Float1_Blend (stdcall: count, dst, a, b, t)
DECOMP_FUNC(0008B830) {
    ctx.eax = decomp::NAL_Float1_Blend(ctx.esp, false);
    ctx.esp += 4 + 0x14;
}

// NAL_Float1_BlendWeighted (stdcall: count, dst, a, b, &weights)
DECOMP_FUNC(0008B950) {
    ctx.eax = decomp::NAL_Float1_Blend(ctx.esp, true);
    ctx.esp += 4 + 0x14;
}

// ---- from nal_entropy.cpp ----
// The NAL animation library's entropy decoding modes.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// NAL_EntropyReader_Decode: count values (words, stride bytes apart) to dst: the reader's pending zero run (+6)
// first, the rest from its mode's decoder (+5, the table at 0x008bb4a0; cdecl: reader, dst, stride, count), which
// returns the new zero run. eax as the game leaves it
uint32_t NAL_EntropyReader_Decode(uint32_t reader, uint32_t dst, uint32_t stride, uint32_t count) {
    uint32_t rest = count, eax = dst;
    const uint32_t run = at<uint16_t>(reader, 6);
    if (run != 0) {
        uint32_t n = run;
        if (count < run) {
            n = count;
            rest = 0;
            at<uint16_t>(reader, 6) = uint16_t(run - count);
        } else {
            rest = count - run;
            at<uint16_t>(reader, 6) = 0;
        }
        for (uint32_t k = n & 0xFFFF; k != 0; k--, eax += stride) at<uint32_t>(eax, 0) = 0;
    }
    if (rest != 0) {
        const uint32_t decoder = title_global<uint32_t>(0x008BB4A0 + uint32_t(at<uint8_t>(reader, 5)) * 4);
        eax = Call(decoder, {reader, eax, stride, rest});
        at<uint16_t>(reader, 6) = uint16_t(eax);
    }
    return eax;
}

// NAL_EntropyReader_DecodeFloats' header reader: the game's registers (cur edi, next esi, the word pointer ebp, the
// bits left in cur eax), each read as the game does it. Shifts are x86 shifts (count & 31)
struct HeaderBits {
    uint32_t cur, next, ptr, left;
    explicit HeaderBits(uint32_t reader) {
        const uint32_t p = at<uint32_t>(reader, 0);
        const uint32_t shift = uint32_t(at<uint8_t>(reader, 4)) + (p & 3) * 8;
        ptr = p & ~3u;
        cur = at<uint32_t>(ptr, 0) >> (shift & 31);
        next = at<uint32_t>(ptr, 4);
        ptr += 8;
        left = 32 - shift;
    }
    // n bits (n < 32)
    uint32_t Read(uint32_t n) {
        const uint32_t mask = (1u << n) - 1;
        if (left >= n) {
            const uint32_t v = cur & mask;
            cur >>= n;
            left -= n;
            return v;
        }
        const uint32_t v = ((next << (left & 31)) | cur) & mask;
        cur = next >> ((n - left) & 31);
        ptr += 4;
        next = at<uint32_t>(ptr - 4, 0);
        left += 32 - n;
        return v;
    }
    // 32 bits
    uint32_t Read32() {
        if (left == 32) {
            const uint32_t v = cur;
            cur = 0;
            left = 0;
            return v;
        }
        const uint32_t v = (next << (left & 31)) | cur;
        cur = (next >> 1) >> ((31 - left) & 31);
        ptr += 4;
        next = at<uint32_t>(ptr - 4, 0);
        return v;
    }
    // the last read, which only moves the pointer and the bits left
    void Skip(uint32_t n) {
        if (left >= n) left -= n;
        else ptr += 4, left += 32 - n;
    }
    uint32_t Peek(uint32_t n) const { return (left >= n ? cur : (next << (left & 31)) | cur) & ((1u << n) - 1); }
};

// NAL_EntropyReader_DecodeFloats (reader in ecx; stdcall: dst, stride, count, scale): count floats, stride bytes
// apart. A fresh reader (mode 0xff) reads its header: five bits of mode (+0x20 when the scale is negative, which is
// then negated in its slot), a base value (a flag bit, then 32 bits or 16 - 0x8000) kept at +8, and a delta to the
// second value at +0xc (with +0x20: the same form; else a 12-bit prefix code); the base is the first float and the
// second the next, or, for a count of 1, kept pending (mode | 0x80) for the next call. The rest are decoded as ints
// by NAL_EntropyReader_Decode and turned into second differences from +8 and +0xc, times the scale. The count slot
// counts what is left; eax as the game leaves it
uint32_t NAL_EntropyReader_DecodeFloats(uint32_t reader, uint32_t esp) {
    auto& x = t_ctx->xmm;
    auto set = [&](int r, float v) {
        x[r].f[0] = v;
        x[r].u[1] = x[r].u[2] = x[r].u[3] = 0;
    };
    uint32_t count = at<uint32_t>(esp, 0x0C);
    if (count == 0) return 0;
    const uint32_t dst = at<uint32_t>(esp, 4), stride = at<uint32_t>(esp, 8);
    uint32_t cur = dst;
    // the scale made positive in its slot; xmm1 the positive scale
    auto positive = [&]() {
        set(0, 0.0f);
        set(1, at<float>(esp, 0x10));
        if (x[0].f[0] > x[1].f[0]) {
            const float m = x[0].f[0] - x[1].f[0];
            x[0].f[0] = m;
            at<float>(esp, 0x10) = m;
            set(1, m);
            return true;
        }
        return false;
    };
    const uint8_t mode = at<uint8_t>(reader, 5);
    if ((mode & 0x80) == 0) {
        set(0, 0.0f);
        set(1, at<float>(esp, 0x10));
        if (x[0].f[0] > x[1].f[0]) {
            const float m = x[0].f[0] - x[1].f[0];
            x[0].f[0] = m;
            at<float>(esp, 0x10) = m;
        }
    } else if (mode != 0xFF) {
        positive();
        x[0].f[0] = float(int32_t(at<uint32_t>(reader, 0x0C)));
        const float v = x[0].f[0] * x[1].f[0];
        x[0].f[0] = v;
        at<float>(cur, 0) = v;
        at<uint8_t>(reader, 5) = mode & 0x7F;
        cur += stride;
        count--;
        at<uint32_t>(esp, 0x0C) = count;
        if (count == 0) return 0;
    } else {
        HeaderBits b(reader);
        uint8_t m = uint8_t(b.Read(5));
        at<uint8_t>(reader, 5) = m;
        set(0, 0.0f);
        set(1, at<float>(esp, 0x10));
        if (x[0].f[0] > x[1].f[0]) {
            m = uint8_t(m + 0x20);
            const float s = x[0].f[0] - x[1].f[0];
            x[0].f[0] = s;
            at<uint8_t>(reader, 5) = m;
            at<float>(esp, 0x10) = s;
            set(1, s);
        }
        uint32_t base;
        if (b.Read(1)) base = b.Read32();
        else base = b.Read(16) - 0x8000;
        at<uint32_t>(reader, 8) = base;
        uint32_t delta;
        if ((at<uint8_t>(reader, 5) & 0x20) != 0) {
            if (b.Read(1)) {
                if (b.left == 32) {
                    delta = b.cur;
                    b.left = 0;
                } else {
                    delta = (b.next << (b.left & 31)) | b.cur;
                    b.ptr += 4;
                }
            } else {
                delta = b.Peek(16) - 0x8000;
                b.Skip(16);
            }
        } else {
            const uint32_t c = b.Peek(12);
            if ((c & 0x1F) == 0) {
                const uint32_t sh = ((c >> 5) & 0x0F) + 0x11;
                int32_t t = int32_t(c) >> 9;
                if ((t & 4) == 0) t -= 7;
                delta = uint32_t(t) << (sh & 31);
                b.Skip(12);
            } else if ((c & 1) != 0) {
                const uint32_t sh = ((c >> 1) & 0x0F) + 1;
                int32_t t = int32_t((c >> 5) & 7);
                if ((t & 4) == 0) t -= 7;
                delta = uint32_t(t) << sh;
                b.Skip(8);
            } else {
                delta = ((c >> 1) & 0x0F) - 8;
                b.Skip(5);
            }
        }
        const uint32_t base2 = at<uint32_t>(reader, 8);
        at<uint32_t>(reader, 0x0C) = delta + base2;
        at<uint32_t>(reader, 0) = ((32 - b.left) >> 3) + b.ptr - 8;
        at<uint8_t>(reader, 4) = uint8_t(-uint8_t(b.left)) & 7;
        x[0].f[0] = float(int32_t(base2));
        const float v0 = x[0].f[0] * x[1].f[0];
        x[0].f[0] = v0;
        at<float>(cur, 0) = v0;
        if (count == 1) {
            const uint8_t pending = at<uint8_t>(reader, 5) | 0x80;
            at<uint8_t>(reader, 5) = pending;
            return pending;
        }
        x[0].f[0] = float(int32_t(at<uint32_t>(reader, 0x0C)));
        const float v1 = x[0].f[0] * x[1].f[0];
        x[0].f[0] = v1;
        cur += stride;
        at<float>(cur, 0) = v1;
        cur += stride;
        count -= 2;
        at<uint32_t>(esp, 0x0C) = count;
        if (count == 0) return 0;
    }
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = esp - 0x10;
    CallRegs(0x0007CEA0, {{&X86Context::ecx, reader}, {&X86Context::ebx, reader}, {&X86Context::esi, cur}, {&X86Context::edi, stride},
                          {&X86Context::eax, count}}, {cur, stride, count});
    t_ctx->esp = saved;
    uint32_t n = at<uint32_t>(esp, 0x0C), prev = at<uint32_t>(reader, 8), last = at<uint32_t>(reader, 0x0C), eax = 0;
    for (; n != 0; n--, cur += stride) {
        eax = last + last - prev + at<uint32_t>(cur, 0);
        x[0].f[0] = float(int32_t(eax));
        const float v = x[0].f[0] * at<float>(esp, 0x10);
        x[0].f[0] = v;
        at<float>(cur, 0) = v;
        prev = last;
        last = eax;
    }
    at<uint32_t>(reader, 8) = prev;
    at<uint32_t>(reader, 0x0C) = last;
    return eax;
}

// NAL_QuatReader_Init (reader in ecx; stdcall: frames, scale, data, bit offset; `esp` the entry esp): three 8-byte
// entropy readers at +0x10 (fresh: mode 0xff, no run), the first at the data and bit offset. Per reader a header:
// (the first two) a flag bit and 11 bits + 0x100 of stream length in bits; five bits of mode (+0x20 for a negative
// scale); a width index (2 bits, widths at 0x8bb490) and a sign-folded value, times |scale| and 0x83ec24, the
// quaternion component; then a delta at +0x28 (negative scale: the same form; else a 12-bit prefix code). The reader
// starts after its header; the next starts at the length (none: where frames - 2 values decoded through a scratch
// local end, the reader rewound). The quaternion (x, y, z, sqrt |1 - x^2 - y^2 - z^2| by rsqrtss and one Newton step)
// at +0, the first reader's mode | 0x80. The game's 16-byte aligned frame holds the components, lane 3 never
// written; xmm0..xmm4 as the game leaves them. Returns the reader
uint32_t NAL_QuatReader_Init(uint32_t r, uint32_t esp) {
    auto& x = t_ctx->xmm;
    const uint32_t frames = at<uint32_t>(esp, 4), data = at<uint32_t>(esp, 0x0C);
    const float scale = at<float>(esp, 8);
    const uint32_t aligned = (esp - 4) & ~0x0Fu;
    for (uint32_t k = 0; k < 3; k++) {
        at<uint8_t>(r, 0x15 + k * 8) = 0xFF;
        at<uint16_t>(r, 0x16 + k * 8) = 0;
    }
    at<uint32_t>(r, 0x10) = data;
    at<uint8_t>(r, 0x14) = at<uint8_t>(esp, 0x10);
    float v[3];
    for (uint32_t k = 0; k < 3; k++) {
        const uint32_t reader = r + 0x10 + k * 8, next = reader + 8;
        HeaderBits b(reader);
        uint32_t length = 0;
        if (k < 2 && b.Read(1)) length = b.Read(11) + 0x100;
        uint8_t mode = uint8_t(b.Read(5));
        at<uint8_t>(reader, 5) = mode;
        const bool negative = 0.0f > scale;
        float s = scale;
        if (negative) {
            mode = uint8_t(mode + 0x20);
            at<uint8_t>(reader, 5) = mode;
            s = 0.0f - scale;
        }
        const uint32_t width = title_global<uint32_t>(0x008BB490 + b.Read(2) * 4);
        const uint32_t raw = b.Read(width);
        const int32_t value = (raw & 1) ? -int32_t(raw >> 1) : int32_t(raw >> 1);
        const float m = s * g(0x0083EC24);
        x[3].f[0] = float(value);
        v[k] = m * x[3].f[0];
        uint32_t delta;
        if (negative) {
            const uint32_t w = title_global<uint32_t>(0x008BB490 + b.Read(2) * 4);
            const uint32_t d = b.Peek(w);
            b.Skip(w);
            delta = (d & 1) ? uint32_t(-int32_t(d >> 1)) : d >> 1;
        } else {
            const uint32_t c = b.Peek(12);
            if ((c & 0x1F) == 0) {
                const uint32_t sh = ((c >> 5) & 0x0F) + 9;
                int32_t t = int32_t(c) >> 9;
                if ((t & 4) == 0) t -= 7;
                delta = uint32_t(t) << sh;
                b.Skip(12);
            } else if ((c & 1) != 0) {
                const uint32_t sh = ((c >> 1) & 7) + 1;
                int32_t t = int32_t((c >> 4) & 7);
                if ((t & 4) == 0) t -= 7;
                delta = uint32_t(t) << sh;
                b.Skip(7);
            } else {
                delta = ((c >> 1) & 0x0F) - 8;
                b.Skip(5);
            }
        }
        at<uint32_t>(r, 0x28 + k * 4) = delta;
        const uint32_t start = ((32 - b.left) >> 3) + b.ptr - 8;
        const uint8_t bit = uint8_t(-uint8_t(b.left)) & 7;
        at<uint8_t>(reader, 4) = bit;
        at<uint32_t>(reader, 0) = start;
        if (length != 0) {
            uint32_t p = (length >> 3) + start;
            uint8_t o = uint8_t((length & 7) + bit);
            if (o >= 8) p++, o = uint8_t(o - 8);
            at<uint32_t>(next, 0) = p;
            at<uint8_t>(next, 4) = o;
        } else if (k < 2) {
            if (frames > 2) {
                const uint32_t saved = t_ctx->esp;
                t_ctx->esp = aligned - 0x50;
                CallRegs(0x0007CEA0, {{&X86Context::ecx, reader}, {&X86Context::eax, aligned - 0x24}, {&X86Context::ebx, next},
                                      {&X86Context::esi, reader}, {&X86Context::edi, start}, {&X86Context::ebp, esp - 4}},
                         {aligned - 0x24, 0, frames - 2});
                t_ctx->esp = saved;
            }
            const uint32_t p = at<uint32_t>(reader, 0);
            const uint8_t o = at<uint8_t>(reader, 4);
            at<uint32_t>(reader, 0) = start;
            at<uint8_t>(reader, 4) = bit;
            at<uint16_t>(reader, 6) = 0;
            at<uint32_t>(next, 0) = p;
            at<uint8_t>(next, 4) = o;
        }
    }
    // the components with the frame's lane 3
    const float V[3] = {v[0], v[1], v[2]};
    const float s0 = V[0] * V[0];
    const float s1 = V[1] * V[1];
    const float s2 = V[2] * V[2];
    const float sum = s0 + s1;
    const float sq = sum + s2;
    const float d = g(0x007C2190) - sq;
    const float a = std::bit_cast<float>(std::bit_cast<uint32_t>(d) & 0x7FFFFFFFu);
    float w = a;
    // the game's aligned locals: the components (lane 3 kept), then |1 - sum| and its square root's estimate
    const uint32_t lane3 = at<uint32_t>(aligned - 4, 0);
    for (uint32_t i = 0; i < 3; i++) at<float>(aligned - 0x10, i * 4) = V[i];
    auto local = [&](uint32_t at_, float lane0) {
        at<float>(at_, 0) = lane0;
        for (uint32_t i = 1; i < 4; i++) at<uint32_t>(at_, i * 4) = 0;
    };
    local(aligned - 0x20, a);
    if (!(a == 0.0f || a != a)) {
        // the game's sqrt by rsqrtss and one Newton step; the recompiled rsqrtss is exact, and so is this one
        const float rs = 1.0f / std::sqrt(a);
        local(aligned - 0x10, rs);
        const float ar = a * rs;
        const float arr = ar * rs;
        const float c = g(0x007C2140) - arr;
        const float m = c * ar;
        w = m * g(0x007C2150);
        for (int i = 0; i < 4; i++) x[3].f[i] = g(0x007C2150);
        x[4].f[0] = arr;
        x[4].u[1] = x[4].u[2] = x[4].u[3] = 0;
    } else {
        local(aligned - 0x30, a);
        local(aligned - 0x10, a);
        for (int i = 0; i < 4; i++) x[3].f[i] = s1;
    }
    for (int i = 0; i < 3; i++) x[2].f[i] = V[i];
    x[2].u[3] = lane3;
    x[1].f[0] = V[2], x[1].f[1] = V[0], x[1].f[2] = w, x[1].f[3] = w;
    x[0].f[0] = V[0], x[0].f[1] = V[1], x[0].f[2] = V[2], x[0].f[3] = w;
    for (uint32_t i = 0; i < 4; i++) at<float>(r, i * 4) = x[0].f[i];
    at<uint8_t>(r, 0x15) = at<uint8_t>(r, 0x15) | 0x80;
    return r;
}
namespace {

// four SSE lanes, as the quaternion readers' movaps/shufps/mulps code keeps them
struct V4 {
    uint32_t u[4] = {0, 0, 0, 0};
    float f(int i) const { return std::bit_cast<float>(u[i]); }
    void set(int i, float v) { u[i] = std::bit_cast<uint32_t>(v); }
    static V4 Load(uint32_t addr) {
        V4 v;
        for (int i = 0; i < 4; i++) v.u[i] = at<uint32_t>(addr, uint32_t(i) * 4);
        return v;
    }
    static V4 Reg(int r) {
        V4 v;
        for (int i = 0; i < 4; i++) v.u[i] = t_ctx->xmm[r].u[i];
        return v;
    }
    void Store(uint32_t addr) const {
        for (int i = 0; i < 4; i++) at<uint32_t>(addr, uint32_t(i) * 4) = u[i];
    }
    void ToReg(int r) const {
        for (int i = 0; i < 4; i++) t_ctx->xmm[r].u[i] = u[i];
    }
};
V4 Shuf(const V4& d, const V4& s, uint32_t imm) {
    V4 r;
    r.u[0] = d.u[imm & 3];
    r.u[1] = d.u[(imm >> 2) & 3];
    r.u[2] = s.u[(imm >> 4) & 3];
    r.u[3] = s.u[(imm >> 6) & 3];
    return r;
}
V4 Add(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f(i) + b.f(i);
        r.set(i, x);
    }
    return r;
}
V4 Sub(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f(i) - b.f(i);
        r.set(i, x);
    }
    return r;
}
V4 Mul(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) {
        const float x = a.f(i) * b.f(i);
        r.set(i, x);
    }
    return r;
}

V4 Andn(const V4& a, const V4& b) {
    V4 r;
    for (int i = 0; i < 4; i++) r.u[i] = ~a.u[i] & b.u[i];
    return r;
}
// the scalar ops (lane 0; the rest of the destination kept)
V4 AddS(V4 a, const V4& b) {
    const float x = a.f(0) + b.f(0);
    a.set(0, x);
    return a;
}
V4 SubS(V4 a, const V4& b) {
    const float x = a.f(0) - b.f(0);
    a.set(0, x);
    return a;
}
V4 MulS(V4 a, const V4& b) {
    const float x = a.f(0) * b.f(0);
    a.set(0, x);
    return a;
}
// rsqrtss: the recompiled one is exact 1 / sqrt, and so is this one
V4 RsqrtS(V4 a, const V4& b) {
    const float x = 1.0f / std::sqrt(b.f(0));
    a.set(0, x);
    return a;
}
V4 CvtS(V4 a, uint32_t v) {
    a.set(0, float(int32_t(v)));
    return a;
}
// ucomiss: equal or unordered
bool EqS(const V4& a, const V4& b) { return !(a.f(0) < b.f(0) || a.f(0) > b.f(0)); }
}  // namespace

// the quaternion readers' rotation by a delta, every register as the game leaves it: the ints d0, d1, d2 (through
// the 16-byte local `local` as x, y, z, x) times the scale broadcast in x2; w = sqrt |1 - x^2 - y^2 - z^2| by
// rsqrtss and one Newton step (0 or NaN kept as is) through the locals `andn`, `copy` and `est`; then the
// quaternion at `from` times (x, y, z, w) by the game's shuffles into x1, stored at `to`. `ta` and `tb` are the
// temporaries the game uses
void QuatRotate(V4* x, uint32_t from, uint32_t to, uint32_t d0, uint32_t d1, uint32_t d2, uint32_t local, uint32_t andn,
                uint32_t copy, uint32_t est, int ta, int tb) {
    x[0] = CvtS(x[0], d0);
    x[1] = CvtS(x[1], d2);
    at<uint32_t>(local, 0x0C) = x[0].u[0];
    at<uint32_t>(local, 0) = x[0].u[0];
    at<uint32_t>(local, 8) = x[1].u[0];
    x[1] = CvtS(x[1], d1);
    at<uint32_t>(local, 4) = x[1].u[0];
    x[1] = V4::Load(local);
    x[1] = Mul(x[1], x[2]);
    x[0] = Mul(x[1], x[1]);
    x[2] = Shuf(x[0], x[0], 0xAA);
    x[3] = Shuf(x[0], x[0], 0x55);
    x[0] = AddS(x[0], x[3]);
    x[0] = AddS(x[0], x[2]);
    x[2] = V4::Load(0x007C2190);
    x[2] = SubS(x[2], x[0]);
    x[0] = Andn(V4::Load(0x007C2100), x[2]);
    x[2] = V4::Load(0x007C2160);
    x[0].Store(andn);
    if (EqS(x[0], x[2])) {
        x[0].Store(copy);
    } else {
        x[3] = V4::Load(0x007C2150);
        x[0].Store(est);
        x[2] = RsqrtS(x[2], x[0]);
        at<uint32_t>(est, 0) = x[2].u[0];
        x[2] = V4::Load(est);
        x[0] = MulS(x[0], x[2]);
        x[ta] = MulS(x[0], x[2]);
        x[2] = V4::Load(0x007C2140);
        x[2] = SubS(x[2], x[ta]);
        x[2] = MulS(x[2], x[0]);
        x[0] = MulS(x[2], x[3]);
        x[0].Store(copy);
    }
    x[2] = Shuf(x[1], x[0], 0x02);
    x[0] = Shuf(x[1], x[1], 0x10);
    x[1] = V4::Load(from);
    x[0] = Shuf(x[0], x[2], 0x88);
    x[2] = Mul(x[0], x[1]);
    x[3] = Shuf(x[2], x[2], 0x4E);
    x[3] = Add(x[3], x[2]);
    x[2] = Shuf(x[0], x[0], 0xC9);
    x[2] = Mul(x[2], x[1]);
    x[ta] = x[2];
    x[2] = Shuf(x[1], x[1], 0xC9);
    x[tb] = Mul(x[0], x[2]);
    x[2] = Sub(x[tb], x[ta]);
    x[ta] = V4::Load(0x008375D0);
    x[tb] = Shuf(x[3], x[3], 0x11);
    x[tb] = Add(x[tb], x[3]);
    x[3] = Shuf(x[2], x[2], 0xC9);
    x[2] = Shuf(x[1], x[1], 0xFF);
    x[tb] = Mul(x[tb], x[ta]);
    x[ta] = Mul(x[0], x[2]);
    x[2] = Shuf(x[0], x[0], 0xFF);
    x[1] = Mul(x[1], x[2]);
    x[1] = Add(x[1], x[ta]);
    x[1] = Add(x[1], x[3]);
    x[1] = Sub(x[1], x[tb]);
    x[1].Store(to);
}

// NAL_QuatReader_DecodeFloatFrames (reader in ecx; stdcall: dst, stride, count, scale; `esp` the entry esp): count
// quaternions (4 floats) stride apart. The reader's pending frames first (mode bit 7: its quaternion as is; bit 6:
// rotated by its delta at +0x28 first; the mode + 0xc0 per frame); then its three entropy readers decode the frames'
// int deltas into dst itself (NAL_EntropyReader_Decode), each summed into +0x28..+0x30, made a unit quaternion
// (scaled by |scale|), multiplied with the running one and renormalized (rsqrtss and one Newton step), and stored.
// The game's 16-byte aligned locals and xmm0..xmm7 as it leaves them; eax as the game leaves it
uint32_t NAL_QuatReader_DecodeFloatFrames(uint32_t q, uint32_t esp, uint32_t eax) {
    V4 x[8];
    for (int i = 0; i < 8; i++) x[i] = V4::Reg(i);
    const uint32_t L = ((esp - 4) & ~0x0Fu) - 0x80;  // the game's esp after its pushes
    uint32_t dst = at<uint32_t>(esp, 4);
    const uint32_t stride = at<uint32_t>(esp, 8);
    uint32_t count = at<uint32_t>(esp, 0x0C);
    if (count == 0) return eax;
    auto out = [&] {
        for (int i = 0; i < 8; i++) x[i].ToReg(i);
    };
    x[0] = V4{};
    x[4] = V4{};
    x[4].u[0] = at<uint32_t>(esp, 0x10);
    if (x[0].f(0) > x[4].f(0)) {
        x[0] = SubS(x[0], x[4]);
        x[4] = x[0];
    }
    x[4] = Shuf(x[4], x[4], 0);
    x[4].Store(L + 0x60);
    if ((at<uint8_t>(q, 0x15) & 0xC0) != 0) {
        for (;;) {
            if ((at<uint8_t>(q, 0x15) & 0x40) != 0) {
                x[1] = Shuf(x[4], x[4], 0);
                x[2] = x[1];
                QuatRotate(x, q, q, at<uint32_t>(q, 0x28), at<uint32_t>(q, 0x2C), at<uint32_t>(q, 0x30), L + 0x30, L + 0x40,
                           L + 0x20, L + 0x50, 5, 6);
            }
            for (uint32_t i = 0; i < 4; i++) at<uint32_t>(dst, i * 4) = at<uint32_t>(q, i * 4);
            eax = at<uint32_t>(q, 8);
            const uint8_t mode = uint8_t(at<uint8_t>(q, 0x15) + 0xC0);
            dst += stride;
            eax = (eax & ~0xFFu) | 0xC0;
            count--;
            at<uint8_t>(q, 0x15) = mode;
            if (count == 0) {
                out();
                return eax;
            }
            if ((mode & 0xC0) == 0) break;
        }
    }
    const uint32_t saved = t_ctx->esp;
    t_ctx->esp = L;
    for (uint32_t k = 0; k < 3; k++)
        CallRegs(0x0007CEA0, {{&X86Context::ecx, q + 0x10 + k * 8}, {&X86Context::ebx, count}, {&X86Context::esi, q},
                              {&X86Context::edi, dst}, {&X86Context::ebp, esp - 4}}, {dst + k * 4, stride, count});
    t_ctx->esp = saved;
    uint32_t a1 = at<uint32_t>(q, 0x2C), a2 = at<uint32_t>(q, 0x30);
    x[2] = V4::Load(L + 0x60);
    uint32_t a0 = at<uint32_t>(q, 0x28);
    at<uint32_t>(L, 0x1C) = a1;
    at<uint32_t>(L, 0x14) = a2;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(L + 0x20, i * 4) = at<uint32_t>(q, i * 4);
    x[1] = V4::Load(L + 0x20);
    x[2] = Shuf(x[2], x[2], 0);
    x[2].Store(L + 0x70);
    at<uint32_t>(L, 0x18) = count;
    for (uint32_t n = count; n != 0; n--) {
        x[2] = V4::Load(L + 0x70);
        x[5] = V4::Load(0x007C2150);
        a0 += at<uint32_t>(dst, 0);
        a1 += at<uint32_t>(dst, 4);
        a2 += at<uint32_t>(dst, 8);
        x[3] = CvtS(x[3], a2);
        at<uint32_t>(L, 0x48) = x[3].u[0];
        x[0] = CvtS(x[0], a0);
        x[3] = CvtS(x[3], a1);
        at<uint32_t>(L, 0x44) = x[3].u[0];
        at<uint32_t>(L, 0x4C) = x[0].u[0];
        at<uint32_t>(L, 0x40) = x[0].u[0];
        x[0] = V4::Load(L + 0x40);
        x[0] = Mul(x[0], x[2]);
        x[2] = Mul(x[0], x[0]);
        x[3] = Shuf(x[2], x[2], 0xAA);
        x[4] = Shuf(x[2], x[2], 0x55);
        x[2] = AddS(x[2], x[4]);
        x[4] = V4::Load(0x007C2140);
        x[2] = AddS(x[2], x[3]);
        x[3] = V4::Load(0x007C2190);
        x[3] = SubS(x[3], x[2]);
        x[2] = Andn(V4::Load(0x007C2100), x[3]);
        x[3] = V4::Load(0x007C2160);
        at<uint32_t>(L, 0x14) = a2;
        x[2].Store(L + 0x50);
        if (EqS(x[2], x[3])) {
            x[2].Store(L + 0x30);
        } else {
            x[2].Store(L + 0x60);
            x[3] = RsqrtS(x[3], x[2]);
            at<uint32_t>(L, 0x60) = x[3].u[0];
            x[3] = V4::Load(L + 0x60);
            x[2] = MulS(x[2], x[3]);
            x[6] = MulS(x[2], x[3]);
            x[3] = SubS(x[4], x[6]);
            x[3] = MulS(x[3], x[2]);
            x[2] = MulS(x[3], x[5]);
            x[2].Store(L + 0x30);
        }
        x[3] = Shuf(x[0], x[2], 0x02);
        x[2] = Shuf(x[0], x[0], 0x10);
        x[0] = Shuf(x[2], x[3], 0x88);
        x[2] = Mul(x[0], x[1]);
        x[3] = Shuf(x[2], x[2], 0x4E);
        x[3] = Add(x[3], x[2]);
        x[2] = Shuf(x[0], x[0], 0xC9);
        x[2] = Mul(x[2], x[1]);
        x[6] = x[2];
        x[2] = Shuf(x[1], x[1], 0xC9);
        x[7] = Mul(x[0], x[2]);
        x[2] = Sub(x[7], x[6]);
        x[6] = V4::Load(0x008375D0);
        x[7] = Shuf(x[3], x[3], 0x11);
        x[7] = Add(x[7], x[3]);
        x[3] = Shuf(x[2], x[2], 0xC9);
        x[2] = Shuf(x[1], x[1], 0xFF);
        x[7] = Mul(x[7], x[6]);
        x[6] = Mul(x[0], x[2]);
        x[2] = Shuf(x[0], x[0], 0xFF);
        x[1] = Mul(x[1], x[2]);
        x[1] = Add(x[1], x[6]);
        x[0] = Add(x[1], x[3]);
        x[0] = Sub(x[0], x[7]);
        // renormalized
        x[1] = Mul(x[0], x[0]);
        x[2] = Shuf(x[1], x[1], 0x0E);
        x[1] = Add(x[1], x[2]);
        x[2] = Shuf(x[1], x[1], 0x01);
        x[1] = AddS(x[1], x[2]);
        x[1].Store(L + 0x60);
        x[2] = RsqrtS(x[2], x[1]);
        at<uint32_t>(L, 0x60) = x[2].u[0];
        x[2] = V4::Load(L + 0x60);
        x[3] = MulS(x[2], x[2]);
        x[3] = MulS(x[3], x[1]);
        x[4] = SubS(x[4], x[3]);
        x[4] = MulS(x[4], x[2]);
        x[1] = MulS(x[4], x[5]);
        x[2] = Shuf(x[1], x[1], 0);
        x[0] = Mul(x[0], x[2]);
        x[1] = x[0];
        x[1].Store(L + 0x20);
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(dst, i * 4) = x[1].u[i];
        dst += stride;
        at<uint32_t>(L, 0x18) = n - 1;
    }
    at<uint32_t>(q, 0x28) = a0;
    at<uint32_t>(q, 0x2C) = a1;
    at<uint32_t>(q, 0) = at<uint32_t>(L, 0x20);
    at<uint32_t>(q, 0x30) = at<uint32_t>(L, 0x14);
    at<uint32_t>(q, 4) = at<uint32_t>(L, 0x24);
    at<uint32_t>(q, 8) = at<uint32_t>(L, 0x28);
    at<uint32_t>(q, 0x0C) = at<uint32_t>(L, 0x2C);
    out();
    return at<uint32_t>(L, 0x24);
}

// where NAL_QuatReader_DecodeFrames / DecodeByteFrames keep things on their 16-byte aligned frames (offsets from the
// game's esp after its pushes): the frame size, the quaternion's converter and its bytes, and per part (the pending
// frames, the decoded ones) the converter's object and the rotation's locals
struct QuatFramesLayout {
    uint32_t frame, convert, bytes;
    uint32_t p_this, p_local, p_andn, p_copy, p_est;
    uint32_t this_, local, andn, copy, est, quat, bcast, a0, a1, a2;
};

// NAL_QuatReader_DecodeFrames / DecodeByteFrames (reader in ecx; stdcall: dst, stride, count, scale, buffer; `esp` the
// entry esp): count quaternions converted (Quat_ToShort4: 8 bytes, Quat_ToByte3: 3) to dst, stride apart (dst kept
// in its argument slot). The reader's pending frames first (as NAL_QuatReader_DecodeFloatFrames, its quaternion
// rotated in place); then its three entropy readers decode the frames' int deltas into the buffer (12 bytes a frame),
// each summed into +0x28..+0x30, made a unit quaternion (scaled by |scale|) and multiplied with the running one (not
// renormalized), which is converted. The game's locals and xmm0..xmm7 as it leaves them; eax as the game leaves it
uint32_t NAL_QuatReader_DecodeFixedFrames(uint32_t q, uint32_t esp, uint32_t eax, const QuatFramesLayout& f) {
    V4 x[8];
    for (int i = 0; i < 8; i++) x[i] = V4::Reg(i);
    const uint32_t L = ((esp - 4) & ~0x0Fu) - f.frame;  // the game's esp after its pushes
    const uint32_t stride = at<uint32_t>(esp, 8);
    uint32_t count = at<uint32_t>(esp, 0x0C);
    if (count == 0) return eax;
    auto out = [&] {
        for (int i = 0; i < 8; i++) x[i].ToReg(i);
    };
    // the converter at the game's esp, its result copied to dst and dst moved on in its slot
    auto convert = [&](uint32_t object, uint32_t quat) {
        out();
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = L;
        const uint32_t r = CallRegs(f.convert, {{&X86Context::ecx, object}, {&X86Context::esi, q}}, {quat});
        t_ctx->esp = saved;
        for (int i = 0; i < 8; i++) x[i] = V4::Reg(i);
        const uint32_t dst = at<uint32_t>(esp, 4);
        if (f.bytes == 8) {
            at<uint32_t>(dst, 0) = at<uint32_t>(r, 0);
            eax = at<uint32_t>(r, 4);
            at<uint32_t>(dst, 4) = eax;
        } else {
            at<uint16_t>(dst, 0) = at<uint16_t>(r, 0);
            eax = (r & ~0xFFu) | at<uint8_t>(r, 2);
            at<uint8_t>(dst, 2) = at<uint8_t>(r, 2);
        }
        at<uint32_t>(esp, 4) = dst + stride;
    };
    x[0] = V4{};
    x[1] = V4{};
    x[1].u[0] = at<uint32_t>(esp, 0x10);
    if (x[0].f(0) > x[1].f(0)) {
        x[0] = SubS(x[0], x[1]);
        x[1] = x[0];
    }
    x[1] = Shuf(x[1], x[1], 0);
    x[1].Store(L + 0x70);
    if ((at<uint8_t>(q, 0x15) & 0xC0) != 0) {
        for (bool first = true;; first = false) {
            if (!first) x[1] = V4::Load(L + 0x70);
            if ((at<uint8_t>(q, 0x15) & 0x40) != 0) {
                x[2] = Shuf(x[1], x[1], 0);
                QuatRotate(x, q, q, at<uint32_t>(q, 0x28), at<uint32_t>(q, 0x2C), at<uint32_t>(q, 0x30), L + f.p_local,
                           L + f.p_andn, L + f.p_copy, L + f.p_est, 4, 5);
            }
            convert(L + f.p_this, q);
            const uint8_t mode = uint8_t(at<uint8_t>(q, 0x15) + 0xC0);
            count--;
            at<uint8_t>(q, 0x15) = mode;
            if (count == 0) {
                out();
                return eax;
            }
            if ((mode & 0xC0) == 0) break;
        }
    }
    uint32_t buffer = at<uint32_t>(esp, 0x14);
    {
        const uint32_t saved = t_ctx->esp;
        t_ctx->esp = L;
        for (uint32_t k = 0; k < 3; k++)
            CallRegs(0x0007CEA0, {{&X86Context::ecx, q + 0x10 + k * 8}, {&X86Context::ebx, count}, {&X86Context::esi, q},
                                  {&X86Context::edi, buffer}, {&X86Context::ebp, esp - 4}}, {buffer + k * 4, 0x0C, count});
        t_ctx->esp = saved;
    }
    uint32_t a1 = at<uint32_t>(q, 0x2C), a2 = at<uint32_t>(q, 0x30);
    x[2] = V4::Load(L + 0x70);
    uint32_t a0 = at<uint32_t>(q, 0x28);
    at<uint32_t>(L, f.a1) = a1;
    at<uint32_t>(L, f.a2) = a2;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(L + f.quat, i * 4) = at<uint32_t>(q, i * 4);
    x[2] = Shuf(x[2], x[2], 0);
    x[2].Store(L + f.bcast);
    for (uint32_t n = count; n != 0; n--) {
        if (n != count) x[2] = V4::Load(L + f.bcast);
        a0 += at<uint32_t>(buffer, 0);
        a1 = at<uint32_t>(L, f.a1) + at<uint32_t>(buffer, 4);
        a2 = at<uint32_t>(L, f.a2) + at<uint32_t>(buffer, 8);
        buffer += 0x0C;
        at<uint32_t>(L, f.a0) = a0;
        at<uint32_t>(L, f.a1) = a1;
        at<uint32_t>(L, f.a2) = a2;
        QuatRotate(x, L + f.quat, L + f.quat, a0, a1, a2, L + f.local, L + f.andn, L + f.copy, L + f.est, 4, 5);
        convert(L + f.this_, L + f.quat);
    }
    at<uint32_t>(q, 0x28) = at<uint32_t>(L, f.a0);
    at<uint32_t>(q, 0) = at<uint32_t>(L, f.quat);
    at<uint32_t>(q, 0x2C) = at<uint32_t>(L, f.a1);
    at<uint32_t>(q, 0x30) = at<uint32_t>(L, f.a2);
    at<uint32_t>(q, 4) = at<uint32_t>(L, f.quat + 4);
    at<uint32_t>(q, 8) = at<uint32_t>(L, f.quat + 8);
    at<uint32_t>(q, 0x0C) = at<uint32_t>(L, f.quat + 0x0C);
    out();
    return at<uint32_t>(L, f.quat + 8);
}
}  // namespace

// the reader in ecx, dst, stride and count popped by the callee
DECOMP_FUNC(0007CEA0) {
    ctx.eax = decomp::NAL_EntropyReader_Decode(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.esp += 4 + 0x0C;
}

// NAL_EntropyReader_DecodeFloats: the reader in ecx; dst, stride, count and scale popped by the callee
DECOMP_FUNC(0007CB10) {
    ctx.eax = decomp::NAL_EntropyReader_DecodeFloats(ctx.ecx, ctx.esp);
    ctx.esp += 4 + 0x10;
}

// NAL_QuatReader_Init: the reader in ecx; frames, scale, data and bit offset popped by the callee
DECOMP_FUNC(000843C0) {
    ctx.eax = decomp::NAL_QuatReader_Init(ctx.ecx, ctx.esp);
    ctx.esp += 4 + 0x10;
}

// NAL_QuatReader_DecodeFloatFrames: the reader in ecx; dst, stride, count and scale popped by the callee
DECOMP_FUNC(00084970) {
    ctx.eax = decomp::NAL_QuatReader_DecodeFloatFrames(ctx.ecx, ctx.esp, ctx.eax);
    ctx.esp += 4 + 0x10;
}

// NAL_QuatReader_DecodeFrames: the reader in ecx; dst, stride, count, scale and buffer popped by the callee
DECOMP_FUNC(00086280) {
    static const decomp::QuatFramesLayout f = {0x90, 0x000866E0, 8, 0x18, 0x40, 0x50, 0x20, 0x60,
                                               0x20, 0x50, 0x60, 0x40, 0x70, 0x30, 0x80, 0x18, 0x10, 0x14};
    ctx.eax = decomp::NAL_QuatReader_DecodeFixedFrames(ctx.ecx, ctx.esp, ctx.eax, f);
    ctx.esp += 4 + 0x14;
}

// NAL_QuatReader_DecodeByteFrames: the reader in ecx; dst, stride, count, scale and buffer popped by the callee
DECOMP_FUNC(00085BA0) {
    static const decomp::QuatFramesLayout f = {0x80, 0x00086010, 3, 0x0D, 0x40, 0x50, 0x30, 0x60,
                                               0x0D, 0x50, 0x40, 0x30, 0x70, 0x20, 0x60, 0x1C, 0x10, 0x14};
    ctx.eax = decomp::NAL_QuatReader_DecodeFixedFrames(ctx.ecx, ctx.esp, ctx.eax, f);
    ctx.esp += 4 + 0x14;
}

// ---- a2 round 11 ----
// agent 2, round 11: drafted by tools/decomp/draft.py and reviewed against the game's listing, written register
// for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r11.h), autotest.py and in
// play where reached.
namespace decomp {
namespace {

using namespace decomp::regs;

// NAL_Packed16EntropyIKSpin_Dequantize (00083860): (out, key, -, -, scale, flags): one packed 16-bit IK spin key made into floats: the quantized words times the scale (with or without the 8-word layout, by the flag byte), the last word kept, and the result copied to out
void NAL_Packed16EntropyIKSpin_Dequantize(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00083860 push ebp
    c.ebp = c.esp;  // 00083861 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00083863 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x78u;  // 00083866 sub esp, 0x78
    c.eax = R32(c.ebp + 0x1Cu);  // 00083869 mov eax, [ebp+0x1C]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0008386C mov cl, byte ptr [eax]
    c.eax = R32(c.ebp + 0xCu);  // 0008386E mov eax, [ebp+0x0C]
    LoadSS(c, 0, R32(0x7C2410u));  // 00083871 movss xmm0, dword ptr [0x007C2410]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0xCu)))));  // 00083879 movsx edx, word ptr [eax+0x0C]
    ua = (c.ecx & 0xFF);
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0xEu)))));  // 0008387F movsx ecx, word ptr [eax+0x0E]
    Push(c, c.esi);  // 00083883 push esi
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 00083884 cvtsi2ss xmm1, ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0xAu)))));  // 00083888 movsx ecx, word ptr [eax+0x0A]
    Push(c, c.edi);  // 0008388C push edi
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 0008388D shufps xmm0, xmm0, 0x00
    if (ua != 0) {  // 00083891 jz 0x00083962
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00083897 movss [esp+0x1C], xmm1
        c.xmm[1].f[0] = float(int32_t(c.edx));  // 0008389D cvtsi2ss xmm1, edx
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x8u)))));  // 000838A1 movsx edx, word ptr [eax+0x08]
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 000838A5 movss [esp+0x18], xmm1
        c.xmm[1].f[0] = float(int32_t(c.ecx));  // 000838AB cvtsi2ss xmm1, ecx
        c.ecx = R32(c.ebp + 0x18u);  // 000838AF mov ecx, [ebp+0x18]
        LoadSS(c, 4, R32(c.ecx + 0x4u));  // 000838B2 movss xmm4, dword ptr [ecx+0x04]
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 000838B7 movss [esp+0x14], xmm1
        c.xmm[1].f[0] = float(int32_t(c.edx));  // 000838BD cvtsi2ss xmm1, edx
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x10u)))));  // 000838C1 movsx edx, word ptr [eax+0x10]
        c.xmm[7].f[0] = float(int32_t(c.edx));  // 000838C5 cvtsi2ss xmm7, edx
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x12u)))));  // 000838C9 movsx edx, word ptr [eax+0x12]
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 000838CD movss [esp+0x10], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000838D3 movaps xmm1, [esp+0x10]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000838D8 mulps xmm1, xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 000838DB movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.ecx + 0x8u);  // 000838E3 divss xmm0, [ecx+0x08]
        c.xmm[2].f[0] = float(int32_t(c.edx));  // 000838E8 cvtsi2ss xmm2, edx
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x14u)))));  // 000838EC movsx edx, word ptr [eax+0x14]
        SetLow16(c.eax, uint32_t(R16(c.eax + 0x16u)));  // 000838F0 mov ax, word ptr [eax+0x16]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000838F4 movaps [esp+0x10], xmm1
        c.ecx = R32(c.esp + 0x10u);  // 000838F9 mov ecx, [esp+0x10]
        c.xmm[3].f[0] = float(int32_t(c.edx));  // 000838FD cvtsi2ss xmm3, edx
        c.edx = R32(c.esp + 0x14u);  // 00083901 mov edx, [esp+0x14]
        c.xmm[1] = c.xmm[0];  // 00083905 movaps xmm1, xmm0
        c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00083908 mulss xmm2, xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[0].f[0];  // 0008390C mulss xmm3, xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 00083910 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x50u, c.ecx);  // 00083918 mov [esp+0x50], ecx
        c.ecx = R32(c.esp + 0x18u);  // 0008391C mov ecx, [esp+0x18]
        W32(c.esp + 0x54u, c.edx);  // 00083920 mov [esp+0x54], edx
        c.edx = R32(c.esp + 0x1Cu);  // 00083924 mov edx, [esp+0x1C]
        c.xmm[5] = c.xmm[4];  // 00083928 movaps xmm5, xmm4
        c.xmm[6] = c.xmm[4];  // 0008392B movaps xmm6, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[7].f[0];  // 0008392E mulss xmm1, xmm7
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 00083932 subss xmm1, xmm4
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 00083936 subss xmm2, xmm5
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[6].f[0];  // 0008393A subss xmm3, xmm6
        W32(c.esp + 0x58u, c.ecx);  // 0008393E mov [esp+0x58], ecx
        W32(c.esp + 0x5Cu, c.edx);  // 00083942 mov [esp+0x5C], edx
        W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 00083946 movss [esp+0x60], xmm1
        W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 0008394C movss [esp+0x64], xmm2
        W32(c.esp + 0x68u, c.xmm[3].u[0]);  // 00083952 movss [esp+0x68], xmm3
        W16(c.esp + 0x72u, uint16_t((c.eax & 0xFFFF)));  // 00083958 mov word ptr [esp+0x72], ax
        goto loc_00083A07;  // 0008395D jmp 0x00083A07
    }
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00083962 movss [esp+0x1C], xmm1
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 00083968 cvtsi2ss xmm1, edx
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x8u)))));  // 0008396C movsx edx, word ptr [eax+0x08]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00083970 movss [esp+0x18], xmm1
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 00083976 cvtsi2ss xmm1, ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x6u)))));  // 0008397A movsx ecx, word ptr [eax+0x06]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0008397E movss [esp+0x14], xmm1
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 00083984 cvtsi2ss xmm1, edx
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x4u)))));  // 00083988 movsx edx, word ptr [eax+0x04]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0008398C movss [esp+0x10], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00083992 movaps xmm1, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 00083997 mulps xmm1, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0008399A movaps [esp+0x20], xmm1
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0008399F cvtsi2ss xmm1, ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2u)))));  // 000839A3 movsx ecx, word ptr [eax+0x02]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 000839A7 movss [esp+0x1C], xmm1
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 000839AD cvtsi2ss xmm1, edx
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax)))));  // 000839B1 movsx edx, word ptr [eax]
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x16u)));  // 000839B4 mov ax, word ptr [eax+0x16]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 000839B8 movss [esp+0x18], xmm1
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 000839BE cvtsi2ss xmm1, ecx
    c.ecx = R32(c.esp + 0x20u);  // 000839C2 mov ecx, [esp+0x20]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 000839C6 movss [esp+0x14], xmm1
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 000839CC cvtsi2ss xmm1, edx
    c.edx = R32(c.esp + 0x24u);  // 000839D0 mov edx, [esp+0x24]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 000839D4 movss [esp+0x10], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000839DA movaps xmm1, [esp+0x10]
    W32(c.esp + 0x40u, c.ecx);  // 000839DF mov [esp+0x40], ecx
    c.ecx = R32(c.esp + 0x28u);  // 000839E3 mov ecx, [esp+0x28]
    W32(c.esp + 0x44u, c.edx);  // 000839E7 mov [esp+0x44], edx
    c.edx = R32(c.esp + 0x2Cu);  // 000839EB mov edx, [esp+0x2C]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000839EF mulps xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 000839F2 xorps xmm0, xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000839F5 movaps [esp+0x30], xmm1
    W32(c.esp + 0x48u, c.ecx);  // 000839FA mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 000839FE mov [esp+0x4C], edx
    W16(c.esp + 0x70u, uint16_t((c.eax & 0xFFFF)));  // 00083A02 mov word ptr [esp+0x70], ax
loc_00083A07:
    c.edi = R32(c.ebp + 0x8u);  // 00083A07 mov edi, [ebp+0x08]
    c.esi = c.esp + 0x30u;  // 00083A0A lea esi, [esp+0x30]
    c.ecx = 0x14u;  // 00083A0E mov ecx, 0x14
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00083A13 movss [esp+0x6C], xmm0
    x86_rep_movs(c, kernel::g_base, 4);  // 00083A19 rep movsd
    c.edi = Pop(c);  // 00083A1B pop edi
    c.esi = Pop(c);  // 00083A1C pop esi
    c.esp = c.ebp;  // 00083A1D mov esp, ebp
    c.ebp = Pop(c);  // 00083A1F pop ebp
    return Ret(c);  // 00083A20 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(00083860) { decomp::NAL_Packed16EntropyIKSpin_Dequantize(ctx); }

// ---- a2 round 12 ----
// agent 2, round 12: drafted by tools/decomp/draft.py and reviewed against the game's listing, written register
// for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r12.h), autotest.py and in
// play where reached.
namespace decomp {
namespace {

using namespace decomp::regs;

// NAL_Packed16EntropyFloat3_DecodeChannelBlock (0007EFA0): decodes one block of a packed 16-bit entropy float3 channel: the block's bit reader (0x906820, 0x7CB10) and the deltas added up over the block
void NAL_Packed16EntropyFloat3_DecodeChannelBlock(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x38u;  // 0007EFA0 sub esp, 0x38
    Push(c, c.ebx);  // 0007EFA3 push ebx
    c.ebx = R32(c.esp + 0x40u);  // 0007EFA4 mov ebx, [esp+0x40]
    Push(c, c.ebp);  // 0007EFA8 push ebp
    c.ebp = R32(c.esp + 0x4Cu);  // 0007EFA9 mov ebp, [esp+0x4C]
    Push(c, c.esi);  // 0007EFAD push esi
    c.esi = R32(c.esp + 0x4Cu);  // 0007EFAE mov esi, [esp+0x4C]
    c.eax = R32(c.esi);  // 0007EFB2 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007EFB4 mov cl, byte ptr [eax]
    Push(c, c.edi);  // 0007EFB6 push edi
    c.edi = R32(c.esp + 0x64u);  // 0007EFB7 mov edi, [esp+0x64]
    c.edx = c.eax;  // 0007EFBB mov edx, eax
    c.edx = c.edx + 1u;  // 0007EFBD inc edx
    W32(c.esi, c.edx);  // 0007EFBE mov [esi], edx
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0007EFC0 movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0007EFC5 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0007EFCB movss xmm0, dword ptr [edi+0x08]
    c.eax = c.edx;  // 0007EFD0 mov eax, edx
    c.edx = R32(c.esp + 0x60u);  // 0007EFD2 mov edx, [esp+0x60]
    Push(c, c.ecx);  // 0007EFD6 push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0007EFD7 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.edx));  // 0007EFDD movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.edi);  // 0007EFE1 mulss xmm0, [edi]
    W32(c.esp, c.xmm[0].u[0]);  // 0007EFE5 movss [esp], xmm0
    Push(c, c.ebp);  // 0007EFEA push ebp
    Push(c, 0x4u);  // 0007EFEB push 0x04
    W8(c.esp + 0x5Cu, uint8_t((c.ecx & 0xFF)));  // 0007EFED mov byte ptr [esp+0x5C], cl
    Push(c, 0x906820u);  // 0007EFF1 push 0x906820
    c.ecx = c.esp + 0x28u;  // 0007EFF6 lea ecx, [esp+0x28]
    W32(c.esp + 0x28u, c.eax);  // 0007EFFA mov [esp+0x28], eax
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0007EFFE mov byte ptr [esp+0x2C], 0x00
    W8(c.esp + 0x2Du, uint8_t(0xFFu));  // 0007F003 mov byte ptr [esp+0x2D], 0xFF
    W16(c.esp + 0x2Eu, uint16_t(0x0u));  // 0007F008 mov word ptr [esp+0x2E], 0x00
    W32(c.esp + 0x74u, 0x906820u);  // 0007F00F mov dword ptr [esp+0x74], 0x906820
    CallAt(c, 0x0007CB10, 0x0007F01C);  // 0007F017 call 0x0007CB10
    if (c.ebp == 0) goto loc_0007F075;  // 0007F01E jz 0x0007F075
    c.eax = c.ebp;  // 0007F020 mov eax, ebp
loc_0007F022:
    c.ecx = R32(c.esp + 0x64u);  // 0007F022 mov ecx, [esp+0x64]
    LoadSS(c, 0, R32(c.ecx));  // 0007F026 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x10u);  // 0007F02A addss xmm0, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x14u);  // 0007F030 mulss xmm0, [esp+0x14]
    LoadSS(c, 1, R32(0x7C240Cu));  // 0007F036 movss xmm1, dword ptr [0x007C240C]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0007F041 jbe 0x0007F04A
        W16(c.ebx, uint16_t(0x8001u));  // 0007F043 mov word ptr [ebx], 0x8001
        goto loc_0007F061;  // 0007F048 jmp 0x0007F061
    }
    if (c.xmm[0].f[0] > F(0x83F258u)) {  // 0007F051 jbe 0x0007F05A
        W16(c.ebx, uint16_t(0x7FFFu));  // 0007F053 mov word ptr [ebx], 0x7FFF
        goto loc_0007F061;  // 0007F058 jmp 0x0007F061
    }
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0007F05A cvttss2si edx, xmm0
    W16(c.ebx, uint16_t((c.edx & 0xFFFF)));  // 0007F05E mov word ptr [ebx], dx
loc_0007F061:
    c.ecx = R32(c.esp + 0x64u);  // 0007F061 mov ecx, [esp+0x64]
    c.edx = R32(c.esp + 0x58u);  // 0007F065 mov edx, [esp+0x58]
    c.ecx = c.ecx + 0x4u;  // 0007F069 add ecx, 0x04
    c.ebx = c.ebx + c.edx;  // 0007F06C add ebx, edx
    c.eax = c.eax - 1u;  // 0007F06E dec eax
    ua = c.eax;
    W32(c.esp + 0x64u, c.ecx);  // 0007F06F mov [esp+0x64], ecx
    if (ua != 0) goto loc_0007F022;  // 0007F073 jnz 0x0007F022
loc_0007F075:
    c.eax = uint32_t(R8(c.esp + 0x50u));  // 0007F075 movzx eax, byte ptr [esp+0x50]
    c.ebx = R32(c.esi);  // 0007F07A mov ebx, [esi]
    c.ebx = c.ebx + c.eax;  // 0007F07C add ebx, eax
    W32(c.esi, c.ebx);  // 0007F07E mov [esi], ebx
    c.eax = c.ebx;  // 0007F080 mov eax, ebx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007F082 mov cl, byte ptr [eax]
    return Jump(c, 0x0007F084);  // 0007F082 runs on into 0007F084
}

// AnimManager_SkipListClear (00083C60): (ecx list): removes every node of the animation manager's skip list (0x7BED0) and frees its head
void AnimManager_SkipListClear(X86Context& c) {
    Push(c, c.esi);  // 00083C60 push esi
    c.esi = c.ecx;  // 00083C61 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 00083C63 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_00083C98;  // 00083C68 jz 0x00083C98
    c.eax = R32(c.eax + 0x4u);  // 00083C6A mov eax, [eax+0x04]
    if (c.eax == 0) goto loc_00083C85;  // 00083C6F jz 0x00083C85
loc_00083C71:
    c.eax = R32(c.eax);  // 00083C71 mov eax, [eax]
    Push(c, c.eax);  // 00083C73 push eax
    c.ecx = c.esi;  // 00083C74 mov ecx, esi
    CallAt(c, 0x0007BED0, 0x00083C7B);  // 00083C76 call 0x0007BED0
    c.ecx = R32(c.esi + 0x8u);  // 00083C7B mov ecx, [esi+0x08]
    c.eax = R32(c.ecx + 0x4u);  // 00083C7E mov eax, [ecx+0x04]
    if (c.eax != 0) goto loc_00083C71;  // 00083C83 jnz 0x00083C71
loc_00083C85:
    c.edx = R32(c.esi + 0x8u);  // 00083C85 mov edx, [esi+0x08]
    Push(c, c.edx);  // 00083C88 push edx
    CallAt(c, 0x000939B0, 0x00083C8E);  // 00083C89 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 00083C8E add esp, 0x04
    W32(c.esi + 0x8u, 0x0u);  // 00083C91 mov dword ptr [esi+0x08], 0x00
loc_00083C98:
    c.esi = Pop(c);  // 00083C98 pop esi
    return Ret(c);  // 00083C99 ret
}

// NalManager_SkipListClearKey8 (00083CA0): (ecx list): removes every node of the NAL manager's skip list (0x7BFF0) and frees its head
void NalManager_SkipListClearKey8(X86Context& c) {
    Push(c, c.esi);  // 00083CA0 push esi
    c.esi = c.ecx;  // 00083CA1 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 00083CA3 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_00083CD8;  // 00083CA8 jz 0x00083CD8
    c.eax = R32(c.eax + 0x4u);  // 00083CAA mov eax, [eax+0x04]
    if (c.eax == 0) goto loc_00083CC5;  // 00083CAF jz 0x00083CC5
loc_00083CB1:
    c.eax = R32(c.eax);  // 00083CB1 mov eax, [eax]
    Push(c, c.eax);  // 00083CB3 push eax
    c.ecx = c.esi;  // 00083CB4 mov ecx, esi
    CallAt(c, 0x0007BFF0, 0x00083CBB);  // 00083CB6 call 0x0007BFF0
    c.ecx = R32(c.esi + 0x8u);  // 00083CBB mov ecx, [esi+0x08]
    c.eax = R32(c.ecx + 0x4u);  // 00083CBE mov eax, [ecx+0x04]
    if (c.eax != 0) goto loc_00083CB1;  // 00083CC3 jnz 0x00083CB1
loc_00083CC5:
    c.edx = R32(c.esi + 0x8u);  // 00083CC5 mov edx, [esi+0x08]
    Push(c, c.edx);  // 00083CC8 push edx
    CallAt(c, 0x000939B0, 0x00083CCE);  // 00083CC9 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 00083CCE add esp, 0x04
    W32(c.esi + 0x8u, 0x0u);  // 00083CD1 mov dword ptr [esi+0x08], 0x00
loc_00083CD8:
    c.esi = Pop(c);  // 00083CD8 pop esi
    return Ret(c);  // 00083CD9 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0007EFA0) { decomp::NAL_Packed16EntropyFloat3_DecodeChannelBlock(ctx); }
DECOMP_FUNC(00083C60) { decomp::AnimManager_SkipListClear(ctx); }
DECOMP_FUNC(00083CA0) { decomp::NalManager_SkipListClearKey8(ctx); }
