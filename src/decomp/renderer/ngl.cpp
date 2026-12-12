// renderer / ngl: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/decomp.h"
#include <vector>
#include "decomp/regs.h"
#include <cmath>
#include <utility>
#include <xmmintrin.h>

// ---- from anim_script.cpp ----
// The AI's animation scripts: the per-script weight tables, the script objects and their teardown, the name hash,
// the clip channel lookups and the small containers around them, and the animscript event builder and starter.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// appends count consecutive indices from base to the word list at 0x00902964's count; eax ends at count
uint32_t AnimScript_AppendIndices(uint32_t list, uint32_t count, uint32_t base) {
    uint32_t i = 0;
    for (; i < count; i++) {
        at<uint16_t>(list, title_global<uint32_t>(0x00902964) * 2) = uint16_t(base + i);
        title_global<uint32_t>(0x00902964) += 1;
    }
    return i;
}

// fills the dwords from first up to last with *value; eax ends at last
uint32_t AnimFill32(uint32_t first, uint32_t last, uint32_t value) {
    for (; first != last; first += 4) at<uint32_t>(first, 0) = at<uint32_t>(value, 0);
    return first;
}
}  // namespace

// the list, count and base on the stack
DECOMP_FUNC(0001D230) {
    ctx.eax = decomp::AnimScript_AppendIndices(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// first and last on the stack, the value in edx
DECOMP_FUNC(00023290) {
    ctx.eax = decomp::AnimFill32(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.edx);
    decomp::ReturnCdecl(ctx);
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

// MovieScreen_DeletingDtor: a front-end screen that may play a movie, destroyed: vtable 0x82905c, the movie stopped (0x316320) when one plays (0x95f454) and the flag 0x95f91a cleared, the child at +0x1c deleted, the base destructor (0x314790), and the memory freed (0x428d0) when bit 0 of the argument is set (ret 4)
void MovieScreen_DeletingDtor(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(0x95F454u);  // 00013750 mov eax, [0x0095F454]
    flags_a = c.eax;  // 00013755 test eax, eax
    Push(c, c.esi);  // 00013757 push esi
    c.esi = c.ecx;  // 00013758 mov esi, ecx
    W32(c.esi, 0x82905Cu);  // 0001375A mov dword ptr [esi], 0x82905C
    if (flags_a != 0) {  // 00013760 jz 0x0001376C
        Push(c, 0x1u);  // 00013762 push 0x01
        CallAt(c, 0x00316320, 0x00013769);  // 00013764 call 0x00316320
        c.esp = c.esp + 0x4u;  // 00013769 add esp, 0x04
    }
    W8(0x95F91Au, uint8_t(0x0u));  // 0001376C mov byte ptr [0x0095F91A], 0x00
    c.ecx = R32(c.esi + 0x1Cu);  // 00013773 mov ecx, [esi+0x1C]
    // test ecx, ecx
    if (c.ecx != 0) {  // 00013778 jz 0x00013780
        c.eax = R32(c.ecx);  // 0001377A mov eax, [ecx]
        Push(c, 0x1u);  // 0001377C push 0x01
        CallAt(c, R32(c.eax), 0x00013780);  // 0001377E call [eax]
    }
    c.ecx = c.esi;  // 00013780 mov ecx, esi
    CallAt(c, 0x00314790, 0x00013787);  // 00013782 call 0x00314790
    // test byte ptr [esp+0x08], 0x01
    if (int8_t((uint32_t(R8(c.esp + 0x8u)) & 0x1u)) != 0) {  // 0001378C jz 0x00013797
        Push(c, c.esi);  // 0001378E push esi
        CallAt(c, 0x000428D0, 0x00013794);  // 0001378F call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00013794 add esp, 0x04
    }
    c.eax = c.esi;  // 00013797 mov eax, esi
    c.esi = Pop(c);  // 00013799 pop esi
    return Ret(c, 0x4);  // 0001379A ret 0x04
}

// Forward_000233F0: its four arguments passed on to 0x233f0 in another order (ret 0x10)
void Forward_000233F0(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 00023260 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x10u);  // 00023264 mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 00023268 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0002326C push eax
    c.eax = R32(c.esp + 0xCu);  // 0002326D mov eax, [esp+0x0C]
    Push(c, c.ecx);  // 00023271 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00023272 mov ecx, [esp+0x0C]
    Push(c, c.edx);  // 00023276 push edx
    Push(c, c.eax);  // 00023277 push eax
    Push(c, c.ecx);  // 00023278 push ecx
    CallAt(c, 0x000233F0, 0x0002327E);  // 00023279 call 0x000233F0
    return Ret(c, 0x10);  // 0002327E ret 0x10
}

// RumbleList_EraseRange: queued rumbles from the first argument up to the second unlinked, the name string of each (+0x28) released and the node freed to the pool at 0x95f5c8
void RumbleList_EraseRange(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.ebx);  // 000248F0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 000248F1 mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 000248F5 push ebp
    c.ebp = R32(c.esp + 0x18u);  // 000248F6 mov ebp, [esp+0x18]
    Push(c, c.esi);  // 000248FA push esi
    c.esi = R32(c.esp + 0x14u);  // 000248FB mov esi, [esp+0x14]
    // cmp esi, ebp
    if (c.esi != c.ebp) {  // 00024901 jz 0x00024931
        Push(c, c.edi);  // 00024903 push edi
        do {
            flags_a = c.esi;  // 00024904 test esi, esi
            c.edi = c.ebx;  // 00024906 mov edi, ebx
            c.eax = c.esi;  // 00024908 mov eax, esi
            if (flags_a != 0) {  // 0002490A jz 0x00024910
                c.ebx = c.esi;  // 0002490C mov ebx, esi
                c.esi = R32(c.esi);  // 0002490E mov esi, [esi]
            }
            flags_a = c.edi;  // 00024910 test edi, edi
            W32(c.esp + 0x18u, c.eax);  // 00024912 mov [esp+0x18], eax
            if (flags_a != 0) {  // 00024916 jz 0x0002492C
                c.ecx = c.edi + 0x28u;  // 00024918 lea ecx, [edi+0x28]
                CallAt(c, 0x0011D640, 0x00024920);  // 0002491B call 0x0011D640
                c.ecx = R32(0x95F5C8u);  // 00024920 mov ecx, [0x0095F5C8]
                Push(c, c.edi);  // 00024926 push edi
                CallAt(c, 0x00044910, 0x0002492C);  // 00024927 call 0x00044910
            }
            // cmp esi, ebp
        } while (c.esi != c.ebp);  // 0002492E jnz 0x00024904
        c.edi = Pop(c);  // 00024930 pop edi
    }
    c.esi = Pop(c);  // 00024931 pop esi
    c.ebp = Pop(c);  // 00024932 pop ebp
    c.ebx = Pop(c);  // 00024933 pop ebx
    return Ret(c);  // 00024934 ret
}

// Actor_InitTables: an actor's tables (esi) reset: 0x40 pairs at +0xb4, the block +0xac0..+0xb3c, two script strings (+0xb50, +0xcb8) emptied and 0x100 entries at +0xcfc cleared; esi returned
void Actor_InitTables(X86Context& c) {
    Push(c, c.edi);  // 00026FC0 push edi
    c.eax = c.esi + 0xB4u;  // 00026FC1 lea eax, [esi+0xB4]
    c.ecx = 0x40u;  // 00026FC7 mov ecx, 0x40
    c.edi = 0u;  // 00026FCC xor edi, edi
    c.edi = c.edi;  // 00026FCE mov edi, edi
    do {
        W32(c.eax, c.edi);  // 00026FD0 mov [eax], edi
        W32(c.eax + 0x4u, c.edi);  // 00026FD2 mov [eax+0x04], edi
        c.eax = c.eax + 0x8u;  // 00026FD5 add eax, 0x08
        c.ecx = c.ecx - 1u;  // 00026FD8 dec ecx
    } while (c.ecx != 0);  // 00026FD9 jnz 0x00026FD0
    c.eax = 0u;  // 00026FDB xor eax, eax
    W32(c.esi + 0xAC0u, c.eax);  // 00026FDD mov [esi+0xAC0], eax
    W32(c.esi + 0xAC4u, c.eax);  // 00026FE3 mov [esi+0xAC4], eax
    W32(c.esi + 0xAC8u, c.eax);  // 00026FE9 mov [esi+0xAC8], eax
    W32(c.esi + 0xACCu, c.eax);  // 00026FEF mov [esi+0xACC], eax
    W32(c.esi + 0xAD0u, c.eax);  // 00026FF5 mov [esi+0xAD0], eax
    W32(c.esi + 0xAD4u, c.eax);  // 00026FFB mov [esi+0xAD4], eax
    W32(c.esi + 0xAD8u, c.eax);  // 00027001 mov [esi+0xAD8], eax
    W32(c.esi + 0xADCu, c.eax);  // 00027007 mov [esi+0xADC], eax
    W32(c.esi + 0xAE0u, c.eax);  // 0002700D mov [esi+0xAE0], eax
    W32(c.esi + 0xAE4u, c.eax);  // 00027013 mov [esi+0xAE4], eax
    W32(c.esi + 0xAE8u, c.eax);  // 00027019 mov [esi+0xAE8], eax
    W32(c.esi + 0xAECu, c.eax);  // 0002701F mov [esi+0xAEC], eax
    W32(c.esi + 0xAF0u, c.eax);  // 00027025 mov [esi+0xAF0], eax
    W32(c.esi + 0xAF4u, c.eax);  // 0002702B mov [esi+0xAF4], eax
    W32(c.esi + 0xAF8u, c.eax);  // 00027031 mov [esi+0xAF8], eax
    W32(c.esi + 0xAFCu, c.eax);  // 00027037 mov [esi+0xAFC], eax
    W32(c.esi + 0xB00u, c.eax);  // 0002703D mov [esi+0xB00], eax
    W32(c.esi + 0xB04u, c.eax);  // 00027043 mov [esi+0xB04], eax
    W32(c.esi + 0xB08u, c.eax);  // 00027049 mov [esi+0xB08], eax
    W32(c.esi + 0xB0Cu, c.eax);  // 0002704F mov [esi+0xB0C], eax
    W32(c.esi + 0xB10u, c.eax);  // 00027055 mov [esi+0xB10], eax
    W32(c.esi + 0xB14u, c.eax);  // 0002705B mov [esi+0xB14], eax
    W32(c.esi + 0xB18u, c.eax);  // 00027061 mov [esi+0xB18], eax
    W32(c.esi + 0xB1Cu, c.eax);  // 00027067 mov [esi+0xB1C], eax
    W32(c.esi + 0xB20u, c.eax);  // 0002706D mov [esi+0xB20], eax
    W32(c.esi + 0xB24u, c.eax);  // 00027073 mov [esi+0xB24], eax
    W32(c.esi + 0xB28u, c.eax);  // 00027079 mov [esi+0xB28], eax
    W32(c.esi + 0xB2Cu, c.eax);  // 0002707F mov [esi+0xB2C], eax
    W32(c.esi + 0xB30u, c.eax);  // 00027085 mov [esi+0xB30], eax
    W32(c.esi + 0xB34u, c.eax);  // 0002708B mov [esi+0xB34], eax
    W32(c.esi + 0xB38u, c.eax);  // 00027091 mov [esi+0xB38], eax
    Push(c, c.edi);  // 00027097 push edi
    c.ecx = c.esi + 0xB50u;  // 00027098 lea ecx, [esi+0xB50]
    W32(c.esi + 0xB3Cu, c.eax);  // 0002709E mov [esi+0xB3C], eax
    CallAt(c, 0x0011D5D0, 0x000270A9);  // 000270A4 call 0x0011D5D0
    Push(c, c.edi);  // 000270A9 push edi
    c.ecx = c.esi + 0xCB8u;  // 000270AA lea ecx, [esi+0xCB8]
    W32(c.esi + 0xCB4u, c.edi);  // 000270B0 mov [esi+0xCB4], edi
    CallAt(c, 0x0011D5D0, 0x000270BB);  // 000270B6 call 0x0011D5D0
    c.eax = c.esi + 0xCFCu;  // 000270BB lea eax, [esi+0xCFC]
    c.ecx = 0x100u;  // 000270C1 mov ecx, 0x100
    do {
        W32(c.eax, c.edi);  // 000270C6 mov [eax], edi
        W32(c.eax + 0x4u, c.edi);  // 000270C8 mov [eax+0x04], edi
        c.eax = c.eax + 0x10u;  // 000270CB add eax, 0x10
        c.ecx = c.ecx - 1u;  // 000270CE dec ecx
    } while (c.ecx != 0);  // 000270CF jnz 0x000270C6
    c.eax = c.esi;  // 000270D1 mov eax, esi
    c.edi = Pop(c);  // 000270D3 pop edi
    return Ret(c);  // 000270D4 ret
}

// NotetrackPair_Init: the three script strings of each of two 0x40-byte entries at ebx+0x38 emptied; ebx returned
void NotetrackPair_Init(X86Context& c) {
    Push(c, c.esi);  // 00027CF0 push esi
    Push(c, c.edi);  // 00027CF1 push edi
    c.esi = c.ebx + 0x38u;  // 00027CF2 lea esi, [ebx+0x38]
    c.edi = 0x2u;  // 00027CF5 mov edi, 0x02
    // lea ebx, [ebx]: no change
    do {
        Push(c, 0x0u);  // 00027D00 push 0x00
        c.ecx = c.esi;  // 00027D02 mov ecx, esi
        CallAt(c, 0x0011D5D0, 0x00027D09);  // 00027D04 call 0x0011D5D0
        Push(c, 0x0u);  // 00027D09 push 0x00
        c.ecx = c.esi + 0x4u;  // 00027D0B lea ecx, [esi+0x04]
        CallAt(c, 0x0011D5D0, 0x00027D13);  // 00027D0E call 0x0011D5D0
        Push(c, 0x0u);  // 00027D13 push 0x00
        c.ecx = c.esi + 0x10u;  // 00027D15 lea ecx, [esi+0x10]
        CallAt(c, 0x0011D5D0, 0x00027D1D);  // 00027D18 call 0x0011D5D0
        c.esi = c.esi + 0x40u;  // 00027D1D add esi, 0x40
        c.edi = c.edi - 1u;  // 00027D20 dec edi
    } while (c.edi != 0);  // 00027D21 jnz 0x00027D00
    c.edi = Pop(c);  // 00027D23 pop edi
    c.eax = c.ebx;  // 00027D24 mov eax, ebx
    c.esi = Pop(c);  // 00027D26 pop esi
    return Ret(c);  // 00027D27 ret
}

// NotetrackPair_Release: the three script strings of each of two 0x40-byte entries at eax+0x38 released
void NotetrackPair_Release(X86Context& c) {
    Push(c, c.esi);  // 00027D30 push esi
    c.esi = c.eax;  // 00027D31 mov esi, eax
    Push(c, c.edi);  // 00027D33 push edi
    c.esi = c.esi + 0xB8u;  // 00027D34 add esi, 0xB8
    c.edi = 0x2u;  // 00027D3A mov edi, 0x02
    // nop
    do {
        c.esi = c.esi - 0x40u;  // 00027D40 sub esi, 0x40
        c.ecx = c.esi + 0x10u;  // 00027D43 lea ecx, [esi+0x10]
        CallAt(c, 0x0011D640, 0x00027D4B);  // 00027D46 call 0x0011D640
        c.ecx = c.esi + 0x4u;  // 00027D4B lea ecx, [esi+0x04]
        CallAt(c, 0x0011D640, 0x00027D53);  // 00027D4E call 0x0011D640
        c.ecx = c.esi;  // 00027D53 mov ecx, esi
        CallAt(c, 0x0011D640, 0x00027D5A);  // 00027D55 call 0x0011D640
        c.edi = c.edi - 1u;  // 00027D5A dec edi
    } while (c.edi != 0);  // 00027D5B jnz 0x00027D40
    c.edi = Pop(c);  // 00027D5D pop edi
    c.esi = Pop(c);  // 00027D5E pop esi
    return Ret(c);  // 00027D5F ret
}

// Notetrack_Copy: a 0x40-byte notetrack entry copied from edi to esi: three script strings (0x11d5e0), the words and vectors, and the bit fields of +0x3c merged in turn; esi returned
void Notetrack_Copy(X86Context& c) {
    Push(c, c.edi);  // 00027E60 push edi
    c.ecx = c.esi;  // 00027E61 mov ecx, esi
    CallAt(c, 0x0011D5E0, 0x00027E68);  // 00027E63 call 0x0011D5E0
    c.eax = c.edi + 0x4u;  // 00027E68 lea eax, [edi+0x04]
    Push(c, c.eax);  // 00027E6B push eax
    c.ecx = c.esi + 0x4u;  // 00027E6C lea ecx, [esi+0x04]
    CallAt(c, 0x0011D5E0, 0x00027E74);  // 00027E6F call 0x0011D5E0
    c.ecx = R32(c.edi + 0x8u);  // 00027E74 mov ecx, [edi+0x08]
    W32(c.esi + 0x8u, c.ecx);  // 00027E77 mov [esi+0x08], ecx
    c.edx = R32(c.edi + 0xCu);  // 00027E7A mov edx, [edi+0x0C]
    c.eax = c.edi + 0x10u;  // 00027E7D lea eax, [edi+0x10]
    Push(c, c.eax);  // 00027E80 push eax
    c.ecx = c.esi + 0x10u;  // 00027E81 lea ecx, [esi+0x10]
    W32(c.esi + 0xCu, c.edx);  // 00027E84 mov [esi+0x0C], edx
    CallAt(c, 0x0011D5E0, 0x00027E8C);  // 00027E87 call 0x0011D5E0
    c.ecx = c.edi + 0x14u;  // 00027E8C lea ecx, [edi+0x14]
    c.eax = R32(c.ecx);  // 00027E8F mov eax, [ecx]
    c.edx = c.esi + 0x14u;  // 00027E91 lea edx, [esi+0x14]
    W32(c.edx, c.eax);  // 00027E94 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 00027E96 mov eax, [ecx+0x04]
    W32(c.edx + 0x4u, c.eax);  // 00027E99 mov [edx+0x04], eax
    c.ecx = R32(c.ecx + 0x8u);  // 00027E9C mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00027E9F mov [edx+0x08], ecx
    c.edx = c.edi + 0x20u;  // 00027EA2 lea edx, [edi+0x20]
    c.ecx = R32(c.edx);  // 00027EA5 mov ecx, [edx]
    c.eax = c.esi + 0x20u;  // 00027EA7 lea eax, [esi+0x20]
    W32(c.eax, c.ecx);  // 00027EAA mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00027EAC mov ecx, [edx+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 00027EAF mov [eax+0x04], ecx
    c.edx = R32(c.edx + 0x8u);  // 00027EB2 mov edx, [edx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 00027EB5 mov [eax+0x08], edx
    c.eax = c.edi + 0x2Cu;  // 00027EB8 lea eax, [edi+0x2C]
    c.edx = R32(c.eax);  // 00027EBB mov edx, [eax]
    c.ecx = c.esi + 0x2Cu;  // 00027EBD lea ecx, [esi+0x2C]
    W32(c.ecx, c.edx);  // 00027EC0 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00027EC2 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 00027EC5 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 00027EC8 mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 00027ECB mov [ecx+0x08], eax
    c.ecx = R32(c.edi + 0x38u);  // 00027ECE mov ecx, [edi+0x38]
    c.eax = R32(c.esi + 0x3Cu);  // 00027ED1 mov eax, [esi+0x3C]
    W32(c.esi + 0x38u, c.ecx);  // 00027ED4 mov [esi+0x38], ecx
    c.edx = R32(c.edi + 0x3Cu);  // 00027ED7 mov edx, [edi+0x3C]
    c.edx = c.edx << 0x12u;  // 00027EDA shl edx, 0x12
    c.edx = uint32_t(int32_t(c.edx) >> 0x12u);  // 00027EDD sar edx, 0x12
    c.edx = c.edx ^ c.eax;  // 00027EE0 xor edx, eax
    c.edx = c.edx & 0x3FFFu;  // 00027EE2 and edx, 0x3FFF
    c.eax = c.eax ^ c.edx;  // 00027EE8 xor eax, edx
    W32(c.esi + 0x3Cu, c.eax);  // 00027EEA mov [esi+0x3C], eax
    c.ecx = c.eax;  // 00027EED mov ecx, eax
    c.eax = R32(c.edi + 0x3Cu);  // 00027EEF mov eax, [edi+0x3C]
    c.eax = c.eax << 0x4u;  // 00027EF2 shl eax, 0x04
    c.eax = uint32_t(int32_t(c.eax) >> 0x4u);  // 00027EF5 sar eax, 0x04
    c.eax = c.eax ^ c.ecx;  // 00027EF8 xor eax, ecx
    c.eax = c.eax & 0xFFFC000u;  // 00027EFA and eax, 0xFFFC000
    c.eax = c.eax ^ c.ecx;  // 00027EFF xor eax, ecx
    W32(c.esi + 0x3Cu, c.eax);  // 00027F01 mov [esi+0x3C], eax
    c.ecx = R32(c.edi + 0x3Cu);  // 00027F04 mov ecx, [edi+0x3C]
    c.ecx = c.ecx << 0x2u;  // 00027F07 shl ecx, 0x02
    c.ecx = uint32_t(int32_t(c.ecx) >> 0x2u);  // 00027F0A sar ecx, 0x02
    c.ecx = c.ecx ^ c.eax;  // 00027F0D xor ecx, eax
    c.ecx = c.ecx & 0x30000000u;  // 00027F0F and ecx, 0x30000000
    c.ecx = c.ecx ^ c.eax;  // 00027F15 xor ecx, eax
    W32(c.esi + 0x3Cu, c.ecx);  // 00027F17 mov [esi+0x3C], ecx
    c.eax = R32(c.edi + 0x3Cu);  // 00027F1A mov eax, [edi+0x3C]
    c.eax = c.eax ^ c.ecx;  // 00027F1D xor eax, ecx
    c.ecx = R32(c.edi + 0x3Cu);  // 00027F1F mov ecx, [edi+0x3C]
    c.eax = c.eax & 0x3FFFFFFFu;  // 00027F22 and eax, 0x3FFFFFFF
    c.eax = c.eax ^ c.ecx;  // 00027F27 xor eax, ecx
    W32(c.esi + 0x3Cu, c.eax);  // 00027F29 mov [esi+0x3C], eax
    c.eax = c.esi;  // 00027F2C mov eax, esi
    return Ret(c);  // 00027F2E ret
}

// PtrArray_Reserve: a pointer array (esi: data, capacity, count) grown to ebx entries when larger: a new block (0x28530), the entries copied, the old block freed
void PtrArray_Reserve(X86Context& c) {
    // cmp ebx, [esi+0x04]
    if (int32_t(c.ebx) > int32_t(R32(c.esi + 0x4u))) {  // 000280A3 jle 0x000280EB
        c.eax = R32(c.esi + 0x8u);  // 000280A5 mov eax, [esi+0x08]
        Push(c, c.edi);  // 000280A8 push edi
        Push(c, c.eax);  // 000280A9 push eax
        c.eax = c.ebx;  // 000280AA mov eax, ebx
        CallAt(c, 0x00028530, 0x000280B1);  // 000280AC call 0x00028530
        c.ecx = R32(c.esi + 0x8u);  // 000280B1 mov ecx, [esi+0x08]
        c.edi = c.eax;  // 000280B4 mov edi, eax
        c.eax = 0u;  // 000280B6 xor eax, eax
        // test ecx, ecx
        if (int32_t(c.ecx) > 0) {  // 000280BA jle 0x000280D0
            // lea esp, [esp]: no change
            do {
                c.ecx = R32(c.esi);  // 000280C0 mov ecx, [esi]
                c.edx = R32(c.ecx + c.eax * 4);  // 000280C2 mov edx, [ecx+eax*4]
                W32(c.edi + c.eax * 4, c.edx);  // 000280C5 mov [edi+eax*4], edx
                c.ecx = R32(c.esi + 0x8u);  // 000280C8 mov ecx, [esi+0x08]
                c.eax = c.eax + 1u;  // 000280CB inc eax
                // cmp eax, ecx
            } while (int32_t(c.eax) < int32_t(c.ecx));  // 000280CE jl 0x000280C0
        }
        c.eax = R32(c.esi);  // 000280D0 mov eax, [esi]
        // test eax, eax
        if (c.eax != 0) {  // 000280D4 jz 0x000280E5
            Push(c, c.eax);  // 000280D6 push eax
            CallAt(c, 0x000939B0, 0x000280DC);  // 000280D7 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 000280DC add esp, 0x04
            W32(c.esi, 0x0u);  // 000280DF mov dword ptr [esi], 0x00
        }
        W32(c.esi, c.edi);  // 000280E5 mov [esi], edi
        W32(c.esi + 0x4u, c.ebx);  // 000280E7 mov [esi+0x04], ebx
        c.edi = Pop(c);  // 000280EA pop edi
    }
    return Ret(c);  // 000280EB ret
}

// nglMaterialFindTextureOrDefault: the texture of the name (0x63570), 0 for no name or when none is found
void nglMaterialFindTextureOrDefault(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000456C0 mov eax, [esp+0x04]
    // cmp dword ptr [eax], 0x00
    if (R32(c.eax) != 0x0u) {  // 000456C7 jz 0x000456D4
        Push(c, c.eax);  // 000456C9 push eax
        CallAt(c, 0x00063570, 0x000456CF);  // 000456CA call 0x00063570
        c.esp = c.esp + 0x4u;  // 000456CF add esp, 0x04
    } else {
        c.eax = 0u;  // 000456D4 xor eax, eax
    }
    // cmp eax, [0x009026F8]
    if (c.eax == R32(0x9026F8u)) {  // 000456DC jnz 0x000456E0
        c.eax = 0u;  // 000456DE xor eax, eax
    }
    return Ret(c);  // 000456E0 ret
}

// nglShader_RegisterName: a shader object (ecx) given the next id (0x9028ec) and its name registered in the shader name list (0x902ac0)
void nglShader_RegisterName(X86Context& c) {
    c.eax = R32(0x9028ECu);  // 00046D80 mov eax, [0x009028EC]
    c.esp = c.esp - 0x20u;  // 00046D85 sub esp, 0x20
    Push(c, c.esi);  // 00046D88 push esi
    c.esi = c.ecx;  // 00046D89 mov esi, ecx
    W32(c.esi + 0x8u, c.eax);  // 00046D8B mov [esi+0x08], eax
    c.edx = R32(0x9028ECu);  // 00046D8E mov edx, [0x009028EC]
    c.edx = c.edx + 1u;  // 00046D94 inc edx
    c.eax = c.esp + 0x4u;  // 00046D95 lea eax, [esp+0x04]
    W32(0x9028ECu, c.edx);  // 00046D99 mov [0x009028EC], edx
    c.edx = R32(c.esi);  // 00046D9F mov edx, [esi]
    Push(c, c.eax);  // 00046DA1 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x00046DA5);  // 00046DA2 call [edx+0x04]
    c.edx = R32(c.esi);  // 00046DA5 mov edx, [esi]
    Push(c, c.esi);  // 00046DA7 push esi
    c.eax = c.esp + 0x8u;  // 00046DA8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00046DAC push eax
    c.ecx = c.esi;  // 00046DAD mov ecx, esi
    CallAt(c, R32(c.edx + 0x4u), 0x00046DB2);  // 00046DAF call [edx+0x04]
    Push(c, c.eax);  // 00046DB2 push eax
    c.ecx = 0x902AC0u;  // 00046DB3 mov ecx, 0x902AC0
    CallAt(c, 0x00093C70, 0x00046DBD);  // 00046DB8 call 0x00093C70
    c.esi = Pop(c);  // 00046DBD pop esi
    c.esp = c.esp + 0x20u;  // 00046DBE add esp, 0x20
    return Ret(c);  // 00046DC1 ret
}

// nglMaterial_ReleaseTexture: the material's texture (+0x1c) released and cleared (ret 4)
void nglMaterial_ReleaseTexture(X86Context& c) {
    Push(c, c.esi);  // 000485E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000485E1 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x1Cu);  // 000485E5 mov eax, [esi+0x1C]
    Push(c, c.eax);  // 000485E8 push eax
    CallAt(c, 0x00063630, 0x000485EE);  // 000485E9 call 0x00063630
    c.esp = c.esp + 0x4u;  // 000485EE add esp, 0x04
    W32(c.esi + 0x1Cu, 0x0u);  // 000485F1 mov dword ptr [esi+0x1C], 0x00
    c.esi = Pop(c);  // 000485F8 pop esi
    return Ret(c, 0x4);  // 000485F9 ret 0x04
}

// cdGlass_LoadTextures: the glass material's two textures found (+0x18 to +0x1c, +0x20 to +0x24), the flag bit 2 of +0x30 set when the second is there (ret 4)
void cdGlass_LoadTextures(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.esi);  // 000490F0 push esi
    c.esi = R32(c.esp + 0x8u);  // 000490F1 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x18u);  // 000490F5 mov eax, [esi+0x18]
    Push(c, c.eax);  // 000490F8 push eax
    CallAt(c, 0x000456A0, 0x000490FE);  // 000490F9 call 0x000456A0
    c.ecx = R32(c.esi + 0x20u);  // 000490FE mov ecx, [esi+0x20]
    Push(c, c.ecx);  // 00049101 push ecx
    W32(c.esi + 0x1Cu, c.eax);  // 00049102 mov [esi+0x1C], eax
    CallAt(c, 0x000456A0, 0x0004910A);  // 00049105 call 0x000456A0
    c.esp = c.esp + 0x8u;  // 0004910A add esp, 0x08
    flags_a = c.eax;  // 0004910D test eax, eax
    W32(c.esi + 0x24u, c.eax);  // 0004910F mov [esi+0x24], eax
    if (flags_a != 0) {  // 00049112 jz 0x00049120
        // cmp eax, [0x009026F8]
        if (c.eax == R32(0x9026F8u)) {  // 0004911A jz 0x00049120
            c.esi = Pop(c);  // 00049120 pop esi
            return Ret(c, 0x4);  // 00049121 ret 0x04
        }
        W32(c.esi + 0x30u, R32(c.esi + 0x30u) | 0x2u);  // 0004911C or dword ptr [esi+0x30], 0x02
    }
    c.esi = Pop(c);  // 00049120 pop esi
    return Ret(c, 0x4);  // 00049121 ret 0x04
}

// nglMaterial_ReleaseTwoTextures: the material's two textures (+0x1c, +0x24) released (ret 4)
void nglMaterial_ReleaseTwoTextures(X86Context& c) {
    Push(c, c.esi);  // 00049130 push esi
    c.esi = R32(c.esp + 0x8u);  // 00049131 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x1Cu);  // 00049135 mov eax, [esi+0x1C]
    Push(c, c.eax);  // 00049138 push eax
    CallAt(c, 0x00063630, 0x0004913E);  // 00049139 call 0x00063630
    c.ecx = R32(c.esi + 0x24u);  // 0004913E mov ecx, [esi+0x24]
    Push(c, c.ecx);  // 00049141 push ecx
    CallAt(c, 0x00063630, 0x00049147);  // 00049142 call 0x00063630
    c.esp = c.esp + 0x8u;  // 00049147 add esp, 0x08
    c.esi = Pop(c);  // 0004914A pop esi
    return Ret(c, 0x4);  // 0004914B ret 0x04
}

// nglMaterial_LoadBaseAndOptional: the material's base texture (+0x18) and optional texture (+0x20, 0 when missing) found (ret 4)
void nglMaterial_LoadBaseAndOptional(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.esi);  // 0004C6E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004C6E1 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x18u);  // 0004C6E5 mov eax, [esi+0x18]
    Push(c, c.eax);  // 0004C6E8 push eax
    CallAt(c, 0x000456A0, 0x0004C6EE);  // 0004C6E9 call 0x000456A0
    c.ecx = R32(c.esi + 0x20u);  // 0004C6EE mov ecx, [esi+0x20]
    Push(c, c.ecx);  // 0004C6F1 push ecx
    W32(c.esi + 0x1Cu, c.eax);  // 0004C6F2 mov [esi+0x1C], eax
    CallAt(c, 0x000456C0, 0x0004C6FA);  // 0004C6F5 call 0x000456C0
    c.esp = c.esp + 0x8u;  // 0004C6FA add esp, 0x08
    flags_a = c.eax;  // 0004C6FD test eax, eax
    W32(c.esi + 0x24u, c.eax);  // 0004C6FF mov [esi+0x24], eax
    if (flags_a != 0) {  // 0004C702 jz 0x0004C70C
        // cmp eax, [0x009026F8]
        if (c.eax != R32(0x9026F8u)) {  // 0004C70A jnz 0x0004C713
            c.esi = Pop(c);  // 0004C713 pop esi
            return Ret(c, 0x4);  // 0004C714 ret 0x04
        }
    }
    W32(c.esi + 0x24u, 0x0u);  // 0004C70C mov dword ptr [esi+0x24], 0x00
    c.esi = Pop(c);  // 0004C713 pop esi
    return Ret(c, 0x4);  // 0004C714 ret 0x04
}

// nglMaterial_ReleaseBaseAndOptional: the material's base texture and its optional one (when there) released (ret 4)
void nglMaterial_ReleaseBaseAndOptional(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.esi);  // 0004C720 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004C721 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x1Cu);  // 0004C725 mov eax, [esi+0x1C]
    Push(c, c.eax);  // 0004C728 push eax
    CallAt(c, 0x00063630, 0x0004C72E);  // 0004C729 call 0x00063630
    c.eax = R32(c.esi + 0x24u);  // 0004C72E mov eax, [esi+0x24]
    c.esp = c.esp + 0x4u;  // 0004C731 add esp, 0x04
    flags_a = c.eax;  // 0004C734 test eax, eax
    c.esi = Pop(c);  // 0004C736 pop esi
    if (flags_a != 0) {  // 0004C737 jz 0x0004C740
        Push(c, c.eax);  // 0004C739 push eax
        CallAt(c, 0x00063630, 0x0004C73F);  // 0004C73A call 0x00063630
        c.ecx = Pop(c);  // 0004C73F pop ecx
    }
    return Ret(c, 0x4);  // 0004C740 ret 0x04
}

// nglMaterial_LoadTexture: the material's texture (+0x18) found and kept at +0x1c (ret 4)
void nglMaterial_LoadTexture(X86Context& c) {
    Push(c, c.esi);  // 0004E710 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004E711 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x18u);  // 0004E715 mov eax, [esi+0x18]
    Push(c, c.eax);  // 0004E718 push eax
    CallAt(c, 0x000456A0, 0x0004E71E);  // 0004E719 call 0x000456A0
    c.esp = c.esp + 0x4u;  // 0004E71E add esp, 0x04
    W32(c.esi + 0x1Cu, c.eax);  // 0004E721 mov [esi+0x1C], eax
    c.esi = Pop(c);  // 0004E724 pop esi
    return Ret(c, 0x4);  // 0004E725 ret 0x04
}

// nglMaterial_LoadThreeTexturesAndOptional: the material's three textures (+0x1c, +0x24, +0x2c) found (0 for no name) and the optional one (+0x34 to +0x38)
void nglMaterial_LoadThreeTexturesAndOptional(X86Context& c) {
    Push(c, c.ebx);  // 0004EAA0 push ebx
    Push(c, c.esi);  // 0004EAA1 push esi
    c.ebx = c.ecx;  // 0004EAA2 mov ebx, ecx
    Push(c, c.edi);  // 0004EAA4 push edi
    c.esi = c.ebx + 0x1Cu;  // 0004EAA5 lea esi, [ebx+0x1C]
    c.edi = 0x3u;  // 0004EAA8 mov edi, 0x03
    // lea ecx, [ecx]: no change
    do {
        c.eax = R32(c.esi);  // 0004EAB0 mov eax, [esi]
        // test eax, eax
        if (c.eax != 0) {  // 0004EAB4 jz 0x0004EAC1
            Push(c, c.eax);  // 0004EAB6 push eax
            CallAt(c, 0x000456A0, 0x0004EABC);  // 0004EAB7 call 0x000456A0
            c.esp = c.esp + 0x4u;  // 0004EABC add esp, 0x04
        } else {
            c.eax = 0u;  // 0004EAC1 xor eax, eax
        }
        W32(c.esi + 0x4u, c.eax);  // 0004EAC3 mov [esi+0x04], eax
        c.esi = c.esi + 0x8u;  // 0004EAC6 add esi, 0x08
        c.edi = c.edi - 1u;  // 0004EAC9 dec edi
    } while (c.edi != 0);  // 0004EACA jnz 0x0004EAB0
    c.eax = R32(c.ebx + 0x34u);  // 0004EACC mov eax, [ebx+0x34]
    // test eax, eax
    if (c.eax != 0) {  // 0004EAD1 jz 0x0004EADE
        Push(c, c.eax);  // 0004EAD3 push eax
        CallAt(c, 0x000456C0, 0x0004EAD9);  // 0004EAD4 call 0x000456C0
        c.esp = c.esp + 0x4u;  // 0004EAD9 add esp, 0x04
    } else {
        c.eax = 0u;  // 0004EADE xor eax, eax
    }
    W32(c.ebx + 0x38u, c.eax);  // 0004EAE0 mov [ebx+0x38], eax
    // cmp eax, [0x009026F8]
    if (c.eax == R32(0x9026F8u)) {  // 0004EAE9 jnz 0x0004EAF2
        W32(c.ebx + 0x38u, 0x0u);  // 0004EAEB mov dword ptr [ebx+0x38], 0x00
    }
    c.edi = Pop(c);  // 0004EAF2 pop edi
    c.esi = Pop(c);  // 0004EAF3 pop esi
    c.ebx = Pop(c);  // 0004EAF4 pop ebx
    return Ret(c);  // 0004EAF5 ret
}

// nglMaterial_ReleaseThreeTexturesAndOptional: the material's three textures and the optional one released and cleared
void nglMaterial_ReleaseThreeTexturesAndOptional(X86Context& c) {
    Push(c, c.ebx);  // 0004EB10 push ebx
    Push(c, c.esi);  // 0004EB11 push esi
    c.ebx = c.ecx;  // 0004EB12 mov ebx, ecx
    Push(c, c.edi);  // 0004EB14 push edi
    c.esi = c.ebx + 0x20u;  // 0004EB15 lea esi, [ebx+0x20]
    c.edi = 0x3u;  // 0004EB18 mov edi, 0x03
    // lea ecx, [ecx]: no change
    do {
        c.eax = R32(c.esi);  // 0004EB20 mov eax, [esi]
        // test eax, eax
        if (c.eax != 0) {  // 0004EB24 jz 0x0004EB35
            Push(c, c.eax);  // 0004EB26 push eax
            CallAt(c, 0x00063630, 0x0004EB2C);  // 0004EB27 call 0x00063630
            c.esp = c.esp + 0x4u;  // 0004EB2C add esp, 0x04
            W32(c.esi, 0x0u);  // 0004EB2F mov dword ptr [esi], 0x00
        }
        c.esi = c.esi + 0x8u;  // 0004EB35 add esi, 0x08
        c.edi = c.edi - 1u;  // 0004EB38 dec edi
    } while (c.edi != 0);  // 0004EB39 jnz 0x0004EB20
    c.eax = R32(c.ebx + 0x38u);  // 0004EB3B mov eax, [ebx+0x38]
    // test eax, eax
    if (c.eax != 0) {  // 0004EB40 jz 0x0004EB52
        Push(c, c.eax);  // 0004EB42 push eax
        CallAt(c, 0x00063630, 0x0004EB48);  // 0004EB43 call 0x00063630
        c.esp = c.esp + 0x4u;  // 0004EB48 add esp, 0x04
        W32(c.ebx + 0x38u, 0x0u);  // 0004EB4B mov dword ptr [ebx+0x38], 0x00
    }
    c.edi = Pop(c);  // 0004EB52 pop edi
    c.esi = Pop(c);  // 0004EB53 pop esi
    c.ebx = Pop(c);  // 0004EB54 pop ebx
    return Ret(c);  // 0004EB55 ret
}

// cdWorldBlend_LoadTextures: the world blend material's two textures and its optional third found (ret 4)
void cdWorldBlend_LoadTextures(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.esi);  // 00052730 push esi
    c.esi = R32(c.esp + 0x8u);  // 00052731 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x18u);  // 00052735 mov eax, [esi+0x18]
    Push(c, c.eax);  // 00052738 push eax
    CallAt(c, 0x000456A0, 0x0005273E);  // 00052739 call 0x000456A0
    c.ecx = R32(c.esi + 0x20u);  // 0005273E mov ecx, [esi+0x20]
    Push(c, c.ecx);  // 00052741 push ecx
    W32(c.esi + 0x1Cu, c.eax);  // 00052742 mov [esi+0x1C], eax
    CallAt(c, 0x000456A0, 0x0005274A);  // 00052745 call 0x000456A0
    c.edx = R32(c.esi + 0x28u);  // 0005274A mov edx, [esi+0x28]
    Push(c, c.edx);  // 0005274D push edx
    W32(c.esi + 0x24u, c.eax);  // 0005274E mov [esi+0x24], eax
    CallAt(c, 0x000456C0, 0x00052756);  // 00052751 call 0x000456C0
    c.esp = c.esp + 0xCu;  // 00052756 add esp, 0x0C
    flags_a = c.eax;  // 00052759 test eax, eax
    W32(c.esi + 0x2Cu, c.eax);  // 0005275B mov [esi+0x2C], eax
    if (flags_a != 0) {  // 0005275E jz 0x00052768
        // cmp eax, [0x009026F8]
        if (c.eax != R32(0x9026F8u)) {  // 00052766 jnz 0x0005276F
            c.esi = Pop(c);  // 0005276F pop esi
            return Ret(c, 0x4);  // 00052770 ret 0x04
        }
    }
    W32(c.esi + 0x2Cu, 0x0u);  // 00052768 mov dword ptr [esi+0x2C], 0x00
    c.esi = Pop(c);  // 0005276F pop esi
    return Ret(c, 0x4);  // 00052770 ret 0x04
}

// cdWorldBlend_ReleaseTextures: the world blend material's textures released (ret 4)
void cdWorldBlend_ReleaseTextures(X86Context& c) {
    Push(c, c.esi);  // 00052780 push esi
    c.esi = R32(c.esp + 0x8u);  // 00052781 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x1Cu);  // 00052785 mov eax, [esi+0x1C]
    Push(c, c.eax);  // 00052788 push eax
    CallAt(c, 0x00063630, 0x0005278E);  // 00052789 call 0x00063630
    c.ecx = R32(c.esi + 0x24u);  // 0005278E mov ecx, [esi+0x24]
    Push(c, c.ecx);  // 00052791 push ecx
    CallAt(c, 0x00063630, 0x00052797);  // 00052792 call 0x00063630
    c.esi = R32(c.esi + 0x2Cu);  // 00052797 mov esi, [esi+0x2C]
    c.esp = c.esp + 0x8u;  // 0005279A add esp, 0x08
    // test esi, esi
    if (c.esi != 0) {  // 0005279F jz 0x000527AA
        Push(c, c.esi);  // 000527A1 push esi
        CallAt(c, 0x00063630, 0x000527A7);  // 000527A2 call 0x00063630
        c.esp = c.esp + 0x4u;  // 000527A7 add esp, 0x04
    }
    c.esi = Pop(c);  // 000527AA pop esi
    return Ret(c, 0x4);  // 000527AB ret 0x04
}

// MemStream_IsPastEnd: true when the stream's position (+8) has reached its end (+0xc), signed
void MemStream_IsPastEnd(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 00055510 mov eax, [ecx+0x0C]
    Push(c, c.esi);  // 00055513 push esi
    c.esi = R32(c.ecx + 0x8u);  // 00055514 mov esi, [ecx+0x08]
    c.edx = 0u;  // 00055517 xor edx, edx
    // cmp eax, esi
    SetLow8(c.edx, (int32_t(c.eax) >= int32_t(c.esi)) ? 1u : 0u);  // 0005551B setnl dl
    SetLow8(c.eax, (c.edx & 0xFF));  // 0005551E mov al, dl
    c.esi = Pop(c);  // 00055520 pop esi
    return Ret(c);  // 00055521 ret
}

// nglCallback_Invoke: the callback at +0x10 called with the word at +0x14
void nglCallback_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 00063080 mov eax, [ecx+0x14]
    Push(c, c.eax);  // 00063083 push eax
    CallAt(c, R32(c.ecx + 0x10u), 0x00063087);  // 00063084 call [ecx+0x10]
    c.ecx = Pop(c);  // 00063087 pop ecx
    return Ret(c);  // 00063088 ret
}

// nglScene_GetSize: the two words at +0x18 and +0x1c copied to the argument (ret 4)
void nglScene_GetSize(X86Context& c) {
    c.edx = R32(c.ecx + 0x18u);  // 00063090 mov edx, [ecx+0x18]
    c.eax = R32(c.esp + 0x4u);  // 00063093 mov eax, [esp+0x04]
    W32(c.eax, c.edx);  // 00063097 mov [eax], edx
    c.ecx = R32(c.ecx + 0x1Cu);  // 00063099 mov ecx, [ecx+0x1C]
    W32(c.eax + 0x4u, c.ecx);  // 0006309C mov [eax+0x04], ecx
    return Ret(c, 0x4);  // 0006309F ret 0x04
}

// nglCreateWhiteTexture: the 1x1 white texture made, filled and named
void nglCreateWhiteTexture(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 000633E0 sub esp, 0x20
    Push(c, 0x0u);  // 000633E3 push 0x00
    Push(c, 0x0u);  // 000633E5 push 0x00
    Push(c, 0x1u);  // 000633E7 push 0x01
    Push(c, 0x1u);  // 000633E9 push 0x01
    Push(c, 0x109u);  // 000633EB push 0x109
    CallAt(c, 0x0006EEA0, 0x000633F5);  // 000633F0 call 0x0006EEA0
    Push(c, 0x0u);  // 000633F5 push 0x00
    Push(c, c.eax);  // 000633F7 push eax
    W32(0x902700u, c.eax);  // 000633F8 mov [0x00902700], eax
    CallAt(c, 0x0006A820, 0x00063402);  // 000633FD call 0x0006A820
    c.eax = R32(0x902700u);  // 00063402 mov eax, [0x00902700]
    Push(c, 0xFFu);  // 00063407 push 0xFF
    Push(c, 0x0u);  // 0006340C push 0x00
    Push(c, 0x0u);  // 0006340E push 0x00
    Push(c, c.eax);  // 00063410 push eax
    CallAt(c, 0x0006A900, 0x00063416);  // 00063411 call 0x0006A900
    c.ecx = R32(0x902700u);  // 00063416 mov ecx, [0x00902700]
    Push(c, c.ecx);  // 0006341C push ecx
    CallAt(c, 0x0006A860, 0x00063422);  // 0006341D call 0x0006A860
    c.esp = c.esp + 0x30u;  // 00063422 add esp, 0x30
    Push(c, 0x7BC900u);  // 00063425 push 0x7BC900
    c.ecx = c.esp + 0x4u;  // 0006342A lea ecx, [esp+0x04]
    CallAt(c, 0x00011060, 0x00063433);  // 0006342E call 0x00011060
    c.edx = R32(c.eax);  // 00063433 mov edx, [eax]
    c.ecx = R32(0x902700u);  // 00063435 mov ecx, [0x00902700]
    W32(c.ecx + 0x54u, c.edx);  // 0006343B mov [ecx+0x54], edx
    c.edx = R32(c.eax + 0x4u);  // 0006343E mov edx, [eax+0x04]
    c.ecx = c.ecx + 0x54u;  // 00063441 add ecx, 0x54
    W32(c.ecx + 0x4u, c.edx);  // 00063444 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 00063447 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0006344A mov [ecx+0x08], edx
    c.edx = R32(c.eax + 0xCu);  // 0006344D mov edx, [eax+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 00063450 mov [ecx+0x0C], edx
    c.edx = R32(c.eax + 0x10u);  // 00063453 mov edx, [eax+0x10]
    W32(c.ecx + 0x10u, c.edx);  // 00063456 mov [ecx+0x10], edx
    c.edx = R32(c.eax + 0x14u);  // 00063459 mov edx, [eax+0x14]
    W32(c.ecx + 0x14u, c.edx);  // 0006345C mov [ecx+0x14], edx
    c.edx = R32(c.eax + 0x18u);  // 0006345F mov edx, [eax+0x18]
    W32(c.ecx + 0x18u, c.edx);  // 00063462 mov [ecx+0x18], edx
    c.eax = R32(c.eax + 0x1Cu);  // 00063465 mov eax, [eax+0x1C]
    W32(c.ecx + 0x1Cu, c.eax);  // 00063468 mov [ecx+0x1C], eax
    c.eax = R32(0x902700u);  // 0006346B mov eax, [0x00902700]
    W32(c.eax + 0x28u, R32(c.eax + 0x28u) | 0x2u);  // 00063470 or dword ptr [eax+0x28], 0x02
    c.ecx = R32(0x9025F0u);  // 00063474 mov ecx, [0x009025F0]
    c.eax = R32(0x902700u);  // 0006347A mov eax, [0x00902700]
    c.edx = R32(c.ecx);  // 0006347F mov edx, [ecx]
    Push(c, c.eax);  // 00063481 push eax
    CallAt(c, R32(c.edx + 0xCu), 0x00063485);  // 00063482 call [edx+0x0C]
    c.esp = c.esp + 0x20u;  // 00063485 add esp, 0x20
    return Ret(c);  // 00063488 ret
}

// nglFindTextureAddRef: the texture of the name found in the texture list and its count raised, or the result of the list's miss handler
void nglFindTextureAddRef(X86Context& c) {
    c.ecx = R32(0x9025F0u);  // 00063570 mov ecx, [0x009025F0]
    c.eax = R32(c.ecx);  // 00063576 mov eax, [ecx]
    Push(c, c.esi);  // 00063578 push esi
    c.esi = R32(c.esp + 0x8u);  // 00063579 mov esi, [esp+0x08]
    Push(c, c.esi);  // 0006357D push esi
    CallAt(c, R32(c.eax + 0x8u), 0x00063581);  // 0006357E call [eax+0x08]
    // test eax, eax
    if (c.eax != 0) {  // 00063583 jz 0x00063589
        W32(c.eax, R32(c.eax) + 1u);  // 00063585 inc [eax]
        c.esi = Pop(c);  // 00063587 pop esi
        return Ret(c);  // 00063588 ret
    }
    c.ecx = R32(0x9025F0u);  // 00063589 mov ecx, [0x009025F0]
    c.edx = R32(c.ecx);  // 0006358F mov edx, [ecx]
    Push(c, c.esi);  // 00063591 push esi
    CallAt(c, R32(c.edx + 0x1Cu), 0x00063595);  // 00063592 call [edx+0x1C]
    c.esi = Pop(c);  // 00063595 pop esi
    return Ret(c);  // 00063596 ret
}

// nglLoadTexture: the texture of the name found (count raised) or loaded (0x6b7e0) and added to the list, flag 1 set; the default texture (0x9026f8) when loading fails
void nglLoadTexture(X86Context& c) {
    c.ecx = R32(0x9025F0u);  // 000635A0 mov ecx, [0x009025F0]
    c.eax = R32(c.ecx);  // 000635A6 mov eax, [ecx]
    Push(c, c.esi);  // 000635A8 push esi
    Push(c, c.edi);  // 000635A9 push edi
    c.edi = R32(c.esp + 0xCu);  // 000635AA mov edi, [esp+0x0C]
    Push(c, c.edi);  // 000635AE push edi
    CallAt(c, R32(c.eax + 0x8u), 0x000635B2);  // 000635AF call [eax+0x08]
    c.esi = c.eax;  // 000635B2 mov esi, eax
    // test esi, esi
    if (c.esi != 0) {  // 000635B6 jz 0x000635C3
        W32(c.esi, R32(c.esi) + 1u);  // 000635B8 inc [esi]
        W32(c.esi + 0x28u, R32(c.esi + 0x28u) | 0x1u);  // 000635BA or dword ptr [esi+0x28], 0x01
        c.edi = Pop(c);  // 000635BE pop edi
        c.eax = c.esi;  // 000635BF mov eax, esi
        c.esi = Pop(c);  // 000635C1 pop esi
        return Ret(c);  // 000635C2 ret
    }
    c.ecx = R32(c.esp + 0x18u);  // 000635C3 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 000635C7 mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 000635CB mov eax, [esp+0x10]
    Push(c, c.ecx);  // 000635CF push ecx
    Push(c, c.edx);  // 000635D0 push edx
    Push(c, c.eax);  // 000635D1 push eax
    Push(c, c.edi);  // 000635D2 push edi
    CallAt(c, 0x0006B7E0, 0x000635D8);  // 000635D3 call 0x0006B7E0
    c.esi = c.eax;  // 000635D8 mov esi, eax
    c.esp = c.esp + 0x10u;  // 000635DA add esp, 0x10
    // test esi, esi
    if (c.esi == 0) {  // 000635DF jnz 0x000635E9
        c.eax = R32(0x9026F8u);  // 000635E1 mov eax, [0x009026F8]
        c.edi = Pop(c);  // 000635E6 pop edi
        c.esi = Pop(c);  // 000635E7 pop esi
        return Ret(c);  // 000635E8 ret
    }
    c.ecx = R32(0x9025F0u);  // 000635E9 mov ecx, [0x009025F0]
    c.edx = R32(c.ecx);  // 000635EF mov edx, [ecx]
    Push(c, c.esi);  // 000635F1 push esi
    CallAt(c, R32(c.edx + 0xCu), 0x000635F5);  // 000635F2 call [edx+0x0C]
    W32(c.esi + 0x28u, R32(c.esi + 0x28u) | 0x1u);  // 000635F5 or dword ptr [esi+0x28], 0x01
    c.edi = Pop(c);  // 000635F9 pop edi
    c.eax = c.esi;  // 000635FA mov eax, esi
    c.esi = Pop(c);  // 000635FC pop esi
    return Ret(c);  // 000635FD ret
}

// nglLoadFont: the font of the name found (count raised) or loaded (0x657b0) and added to the list; the default font when loading fails
void nglLoadFont(X86Context& c) {
    c.ecx = R32(0x9028D0u);  // 000658F0 mov ecx, [0x009028D0]
    c.eax = R32(c.ecx);  // 000658F6 mov eax, [ecx]
    Push(c, c.esi);  // 000658F8 push esi
    Push(c, c.edi);  // 000658F9 push edi
    c.edi = R32(c.esp + 0xCu);  // 000658FA mov edi, [esp+0x0C]
    Push(c, c.edi);  // 000658FE push edi
    CallAt(c, R32(c.eax + 0x8u), 0x00065902);  // 000658FF call [eax+0x08]
    c.esi = c.eax;  // 00065902 mov esi, eax
    // test esi, esi
    if (c.esi != 0) {  // 00065906 jz 0x00065910
        W32(c.esi + 0x20u, R32(c.esi + 0x20u) + 1u);  // 00065908 inc [esi+0x20]
        c.edi = Pop(c);  // 0006590B pop edi
        c.eax = c.esi;  // 0006590C mov eax, esi
        c.esi = Pop(c);  // 0006590E pop esi
        return Ret(c);  // 0006590F ret
    }
    c.ecx = R32(c.esp + 0x10u);  // 00065910 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00065914 push ecx
    Push(c, c.edi);  // 00065915 push edi
    CallAt(c, 0x000657B0, 0x0006591B);  // 00065916 call 0x000657B0
    c.esi = c.eax;  // 0006591B mov esi, eax
    c.esp = c.esp + 0x8u;  // 0006591D add esp, 0x08
    // test esi, esi
    if (c.esi == 0) {  // 00065922 jnz 0x0006592C
        c.eax = R32(0x9028D4u);  // 00065924 mov eax, [0x009028D4]
        c.edi = Pop(c);  // 00065929 pop edi
        c.esi = Pop(c);  // 0006592A pop esi
        return Ret(c);  // 0006592B ret
    }
    c.ecx = R32(0x9028D0u);  // 0006592C mov ecx, [0x009028D0]
    c.edx = R32(c.ecx);  // 00065932 mov edx, [ecx]
    Push(c, c.esi);  // 00065934 push esi
    CallAt(c, R32(c.edx + 0xCu), 0x00065938);  // 00065935 call [edx+0x0C]
    c.edi = Pop(c);  // 00065938 pop edi
    c.eax = c.esi;  // 00065939 mov eax, esi
    c.esi = Pop(c);  // 0006593B pop esi
    return Ret(c);  // 0006593C ret
}

// nglReleaseFont: the font released through the font list's vtable
void nglReleaseFont(X86Context& c) {
    c.ecx = R32(0x9028D0u);  // 000659F0 mov ecx, [0x009028D0]
    c.edx = R32(c.esp + 0x4u);  // 000659F6 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 000659FA mov eax, [ecx]
    Push(c, 0x0u);  // 000659FC push 0x00
    Push(c, 0x0u);  // 000659FE push 0x00
    Push(c, c.edx);  // 00065A00 push edx
    CallAt(c, R32(c.eax + 0x20u), 0x00065A04);  // 00065A01 call [eax+0x20]
    return Ret(c);  // 00065A04 ret
}

// nglInitFontManager: the font list made and kept at 0x9028d0 and the default font loaded (an error when it is missing)
void nglInitFontManager(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00066500 sub esp, 0x20
    Push(c, c.esi);  // 00066503 push esi
    Push(c, 0x0u);  // 00066504 push 0x00
    Push(c, 0x4u);  // 00066506 push 0x04
    Push(c, 0x14u);  // 00066508 push 0x14
    CallAt(c, 0x00093950, 0x0006650F);  // 0006650A call 0x00093950
    c.esi = c.eax;  // 0006650F mov esi, eax
    c.esp = c.esp + 0xCu;  // 00066511 add esp, 0x0C
    // test esi, esi
    if (c.esi != 0) {  // 00066516 jz 0x0006653C
        W32(c.esi, 0x7BD0F8u);  // 00066518 mov dword ptr [esi], 0x7BD0F8
        CallAt(c, 0x001EFCC0, 0x00066523);  // 0006651E call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 00066523 mov [esi+0x04], eax
        W32(c.esi + 0x8u, 0x7u);  // 00066526 mov dword ptr [esi+0x08], 0x07
        W32(c.esi + 0xCu, 0x0u);  // 0006652D mov dword ptr [esi+0x0C], 0x00
        W32(0x9028D0u, c.esi);  // 00066534 mov [0x009028D0], esi
    } else {
        W32(0x9028D0u, 0x0u);  // 0006653C mov dword ptr [0x009028D0], 0x00
    }
    CallAt(c, 0x00079F60, 0x0006654B);  // 00066546 call 0x00079F60
    W32(c.eax + 0x28u, R32(c.eax + 0x28u) | 0x2u);  // 0006654B or dword ptr [eax+0x28], 0x02
    Push(c, 0x7BD144u);  // 0006654F push 0x7BD144
    c.ecx = c.esp + 0x8u;  // 00066554 lea ecx, [esp+0x08]
    CallAt(c, 0x00011060, 0x0006655D);  // 00066558 call 0x00011060
    c.ecx = R32(0x9028D0u);  // 0006655D mov ecx, [0x009028D0]
    c.eax = R32(c.ecx);  // 00066563 mov eax, [ecx]
    c.edx = c.esp + 0x4u;  // 00066565 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00066569 push edx
    CallAt(c, R32(c.eax + 0x8u), 0x0006656D);  // 0006656A call [eax+0x08]
    c.esi = c.eax;  // 0006656D mov esi, eax
    // test esi, esi
    if (c.esi != 0) {  // 00066571 jz 0x00066585
        W32(c.esi + 0x20u, R32(c.esi + 0x20u) + 1u);  // 00066573 inc [esi+0x20]
        W32(0x9028D4u, c.esi);  // 00066576 mov [0x009028D4], esi
        W8(c.esi + 0x50u, uint8_t(0x1u));  // 0006657C mov byte ptr [esi+0x50], 0x01
        c.esi = Pop(c);  // 00066580 pop esi
        c.esp = c.esp + 0x20u;  // 00066581 add esp, 0x20
        return Ret(c);  // 00066584 ret
    }
    c.eax = c.esp + 0x4u;  // 00066585 lea eax, [esp+0x04]
    Push(c, 0x8A4690u);  // 00066589 push 0x8A4690
    Push(c, c.eax);  // 0006658E push eax
    CallAt(c, 0x000657B0, 0x00066594);  // 0006658F call 0x000657B0
    c.esi = c.eax;  // 00066594 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00066596 add esp, 0x08
    // test esi, esi
    if (c.esi == 0) {  // 0006659B jnz 0x000665B0
        c.eax = R32(0x9028D4u);  // 0006659D mov eax, [0x009028D4]
        W32(0x9028D4u, c.eax);  // 000665A2 mov [0x009028D4], eax
        W8(c.eax + 0x50u, uint8_t(0x1u));  // 000665A7 mov byte ptr [eax+0x50], 0x01
        c.esi = Pop(c);  // 000665AB pop esi
        c.esp = c.esp + 0x20u;  // 000665AC add esp, 0x20
        return Ret(c);  // 000665AF ret
    }
    c.ecx = R32(0x9028D0u);  // 000665B0 mov ecx, [0x009028D0]
    c.edx = R32(c.ecx);  // 000665B6 mov edx, [ecx]
    Push(c, c.esi);  // 000665B8 push esi
    CallAt(c, R32(c.edx + 0xCu), 0x000665BC);  // 000665B9 call [edx+0x0C]
    W32(0x9028D4u, c.esi);  // 000665BC mov [0x009028D4], esi
    W8(c.esi + 0x50u, uint8_t(0x1u));  // 000665C2 mov byte ptr [esi+0x50], 0x01
    c.esi = Pop(c);  // 000665C6 pop esi
    c.esp = c.esp + 0x20u;  // 000665C7 add esp, 0x20
    return Ret(c);  // 000665CA ret
}

// nglSkipList_InitHead: a skip list's head: 0x44 bytes allocated and its 16 links cleared
void nglSkipList_InitHead(X86Context& c) {
    Push(c, c.esi);  // 00066760 push esi
    Push(c, 0x0u);  // 00066761 push 0x00
    c.esi = c.ecx;  // 00066763 mov esi, ecx
    Push(c, 0x4u);  // 00066765 push 0x04
    Push(c, 0x44u);  // 00066767 push 0x44
    W32(c.esi + 0xCu, 0x0u);  // 00066769 mov dword ptr [esi+0x0C], 0x00
    CallAt(c, 0x00093950, 0x00066775);  // 00066770 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00066775 add esp, 0x0C
    W32(c.esi + 0x8u, c.eax);  // 00066778 mov [esi+0x08], eax
    c.eax = 0u;  // 0006677B xor eax, eax
    // lea ecx, [ecx]: no change
    do {
        c.ecx = R32(c.esi + 0x8u);  // 00066780 mov ecx, [esi+0x08]
        W32(c.ecx + c.eax * 1 + 0x4u, 0x0u);  // 00066783 mov dword ptr [ecx+eax*1+0x04], 0x00
        c.eax = c.eax + 0x4u;  // 0006678B add eax, 0x04
        // cmp eax, 0x3C
    } while (int32_t(c.eax) <= int32_t(0x3Cu));  // 00066791 jle 0x00066780
    c.esi = Pop(c);  // 00066793 pop esi
    return Ret(c);  // 00066794 ret
}

// nglCreateVertexBufferPhysical: a vertex buffer in physical memory: size and flags kept, its header allocated, the memory allocated (when asked) and registered with D3D (ret 0xc)
void nglCreateVertexBufferPhysical(X86Context& c) {
    uint32_t flags_a = 0;
    Push(c, c.ebx);  // 000668D0 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000668D1 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 000668D5 push esi
    Push(c, c.edi);  // 000668D6 push edi
    c.edi = R32(c.esp + 0x10u);  // 000668D7 mov edi, [esp+0x10]
    Push(c, 0x0u);  // 000668DB push 0x00
    c.esi = c.ecx;  // 000668DD mov esi, ecx
    Push(c, 0x4u);  // 000668DF push 0x04
    Push(c, 0xCu);  // 000668E1 push 0x0C
    W32(c.esi, c.edi);  // 000668E3 mov [esi], edi
    W32(c.esi + 0x4u, c.ebx);  // 000668E5 mov [esi+0x04], ebx
    CallAt(c, 0x00093950, 0x000668ED);  // 000668E8 call 0x00093950
    c.esp = c.esp + 0xCu;  // 000668ED add esp, 0x0C
    flags_a = c.eax;  // 000668F0 test eax, eax
    W32(c.esi + 0x8u, c.eax);  // 000668F2 mov [esi+0x08], eax
    if (flags_a == 0) {  // 000668F5 jnz 0x000668FF
        c.edi = Pop(c);  // 000668F7 pop edi
        c.esi = Pop(c);  // 000668F8 pop esi
        SetLow8(c.eax, (0u));  // 000668F9 xor al, al
        c.ebx = Pop(c);  // 000668FB pop ebx
        return Ret(c, 0xC);  // 000668FC ret 0x0C
    }
    c.eax = R32(c.esp + 0x18u);  // 000668FF mov eax, [esp+0x18]
    // test eax, eax
    if (c.eax != 0) {  // 00066905 jz 0x0006690F
        Push(c, c.eax);  // 00066907 push eax
        Push(c, c.ebx);  // 00066908 push ebx
        Push(c, c.edi);  // 00066909 push edi
        CallAt(c, 0x001E76AA, 0x0006690F);  // 0006690A call 0x001E76AA
    }
    c.eax = R32(c.esi + 0x8u);  // 0006690F mov eax, [esi+0x08]
    Push(c, 0x0u);  // 00066912 push 0x00
    Push(c, c.eax);  // 00066914 push eax
    Push(c, 0x0u);  // 00066915 push 0x00
    Push(c, 0x0u);  // 00066917 push 0x00
    Push(c, 0x0u);  // 00066919 push 0x00
    Push(c, 0x0u);  // 0006691B push 0x00
    CallAt(c, 0x003F99E6, 0x00066922);  // 0006691D call 0x003F99E6
    c.ecx = R32(c.esi + 0x8u);  // 00066922 mov ecx, [esi+0x08]
    Push(c, c.edi);  // 00066925 push edi
    Push(c, c.ecx);  // 00066926 push ecx
    CallAt(c, 0x003E7FD0, 0x0006692C);  // 00066927 call 0x003E7FD0
    c.edx = R32(c.esi + 0x8u);  // 0006692C mov edx, [esi+0x08]
    c.edi = Pop(c);  // 0006692F pop edi
    c.esi = Pop(c);  // 00066930 pop esi
    W32(c.edx, 0x1u);  // 00066931 mov dword ptr [edx], 0x01
    SetLow8(c.eax, 0x1u);  // 00066937 mov al, 0x01
    c.ebx = Pop(c);  // 00066939 pop ebx
    return Ret(c, 0xC);  // 0006693A ret 0x0C
}

// nglVertexBuffer_Free: a vertex buffer's D3D resource released, its memory freed when asked and its header freed (ret 4)
void nglVertexBuffer_Free(X86Context& c) {
    Push(c, c.esi);  // 000669A0 push esi
    c.esi = c.ecx;  // 000669A1 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 000669A3 mov eax, [esi+0x08]
    Push(c, c.eax);  // 000669A6 push eax
    CallAt(c, 0x003E8000, 0x000669AC);  // 000669A7 call 0x003E8000
    c.eax = R32(c.esp + 0x8u);  // 000669AC mov eax, [esp+0x08]
    // test eax, eax
    if (c.eax != 0) {  // 000669B2 jz 0x000669C1
        c.ecx = R32(c.esi + 0x4u);  // 000669B4 mov ecx, [esi+0x04]
        c.edx = R32(c.esi);  // 000669B7 mov edx, [esi]
        Push(c, c.eax);  // 000669B9 push eax
        Push(c, c.ecx);  // 000669BA push ecx
        Push(c, c.edx);  // 000669BB push edx
        CallAt(c, 0x001E76AA, 0x000669C1);  // 000669BC call 0x001E76AA
    }
    c.eax = R32(c.esi + 0x8u);  // 000669C1 mov eax, [esi+0x08]
    Push(c, c.eax);  // 000669C4 push eax
    CallAt(c, 0x000939B0, 0x000669CA);  // 000669C5 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 000669CA add esp, 0x04
    W32(c.esi + 0x4u, 0x0u);  // 000669CD mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, 0x0u);  // 000669D4 mov dword ptr [esi+0x08], 0x00
    c.esi = Pop(c);  // 000669DB pop esi
    return Ret(c, 0x4);  // 000669DC ret 0x04
}

// nglDynamicVB_BeginFrame: the dynamic vertex buffer of this frame picked from the ring and locked again when it has to be
void nglDynamicVB_BeginFrame(X86Context& c) {
    c.eax = R32(c.ecx + 0x30u);  // 00066ED0 mov eax, [ecx+0x30]
    Push(c, c.ebx);  // 00066ED3 push ebx
    c.edx = c.eax + c.eax * 2;  // 00066ED4 lea edx, [eax+eax*2]
    c.edx = c.ecx + c.edx * 4;  // 00066ED7 lea edx, [ecx+edx*4]
    c.ebx = R32(c.edx);  // 00066EDA mov ebx, [edx]
    Push(c, c.esi);  // 00066EDC push esi
    Push(c, c.edi);  // 00066EDD push edi
    c.esi = c.ecx + 0x38u;  // 00066EDE lea esi, [ecx+0x38]
    c.edi = c.esi;  // 00066EE1 mov edi, esi
    W32(c.edi, c.ebx);  // 00066EE3 mov [edi], ebx
    c.ebx = R32(c.edx + 0x4u);  // 00066EE5 mov ebx, [edx+0x04]
    W32(c.edi + 0x4u, c.ebx);  // 00066EE8 mov [edi+0x04], ebx
    c.edx = R32(c.edx + 0x8u);  // 00066EEB mov edx, [edx+0x08]
    W32(c.edi + 0x8u, c.edx);  // 00066EEE mov [edi+0x08], edx
    c.eax = R32(c.ecx + c.eax * 4 + 0x18u);  // 00066EF1 mov eax, [ecx+eax*4+0x18]
    W32(c.ecx + 0x34u, c.eax);  // 00066EF5 mov [ecx+0x34], eax
    c.ecx = c.esi;  // 00066EF8 mov ecx, esi
    CallAt(c, 0x00066A10, 0x00066EFF);  // 00066EFA call 0x00066A10
    // test eax, eax
    if (c.eax != 0) {  // 00066F01 jz 0x00066F10
        Push(c, 0x0u);  // 00066F03 push 0x00
        Push(c, 0x0u);  // 00066F05 push 0x00
        c.ecx = c.esi;  // 00066F07 mov ecx, esi
        CallAt(c, 0x00066940, 0x00066F0E);  // 00066F09 call 0x00066940
        W32(c.esi, c.eax);  // 00066F0E mov [esi], eax
    }
    c.edi = Pop(c);  // 00066F10 pop edi
    c.esi = Pop(c);  // 00066F11 pop esi
    c.ebx = Pop(c);  // 00066F12 pop ebx
    return Ret(c);  // 00066F13 ret
}

// nglReleaseMeshFile: the mesh file released through the mesh list's vtable
void nglReleaseMeshFile(X86Context& c) {
    c.ecx = R32(0x902A84u);  // 00067720 mov ecx, [0x00902A84]
    c.edx = R32(c.esp + 0x4u);  // 00067726 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0006772A mov eax, [ecx]
    Push(c, 0x0u);  // 0006772C push 0x00
    Push(c, 0x0u);  // 0006772E push 0x00
    Push(c, c.edx);  // 00067730 push edx
    CallAt(c, R32(c.eax + 0x20u), 0x00067734);  // 00067731 call [eax+0x20]
    return Ret(c);  // 00067734 ret
}

// nglCreateMeshFromFile: a mesh file object (0x148 bytes) made from the name and loaded (0x67d30)
void nglCreateMeshFromFile(X86Context& c) {
    Push(c, c.esi);  // 00068190 push esi
    Push(c, 0x0u);  // 00068191 push 0x00
    Push(c, 0x4u);  // 00068193 push 0x04
    Push(c, 0x148u);  // 00068195 push 0x148
    CallAt(c, 0x00093950, 0x0006819F);  // 0006819A call 0x00093950
    c.esi = c.eax;  // 0006819F mov esi, eax
    c.eax = R32(c.esp + 0x14u);  // 000681A1 mov eax, [esp+0x14]
    W8(c.esi + 0x20u, uint8_t(0x0u));  // 000681A5 mov byte ptr [esi+0x20], 0x00
    c.ecx = R32(c.eax);  // 000681A9 mov ecx, [eax]
    W32(c.esi, c.ecx);  // 000681AB mov [esi], ecx
    c.edx = R32(c.eax + 0x4u);  // 000681AD mov edx, [eax+0x04]
    W32(c.esi + 0x4u, c.edx);  // 000681B0 mov [esi+0x04], edx
    c.ecx = R32(c.eax + 0x8u);  // 000681B3 mov ecx, [eax+0x08]
    W32(c.esi + 0x8u, c.ecx);  // 000681B6 mov [esi+0x08], ecx
    c.edx = R32(c.eax + 0xCu);  // 000681B9 mov edx, [eax+0x0C]
    W32(c.esi + 0xCu, c.edx);  // 000681BC mov [esi+0x0C], edx
    c.ecx = R32(c.eax + 0x10u);  // 000681BF mov ecx, [eax+0x10]
    W32(c.esi + 0x10u, c.ecx);  // 000681C2 mov [esi+0x10], ecx
    c.edx = R32(c.eax + 0x14u);  // 000681C5 mov edx, [eax+0x14]
    W32(c.esi + 0x14u, c.edx);  // 000681C8 mov [esi+0x14], edx
    c.ecx = R32(c.eax + 0x18u);  // 000681CB mov ecx, [eax+0x18]
    W32(c.esi + 0x18u, c.ecx);  // 000681CE mov [esi+0x18], ecx
    c.edx = R32(c.eax + 0x1Cu);  // 000681D1 mov edx, [eax+0x1C]
    W32(c.esi + 0x1Cu, c.edx);  // 000681D4 mov [esi+0x1C], edx
    c.edx = R32(c.esp + 0x1Cu);  // 000681D7 mov edx, [esp+0x1C]
    c.ecx = 0x1u;  // 000681DB mov ecx, 0x01
    Push(c, c.edx);  // 000681E0 push edx
    W32(c.esi + 0x120u, c.ecx);  // 000681E1 mov [esi+0x120], ecx
    W8(c.esi + 0x130u, uint8_t((c.ecx & 0xFF)));  // 000681E7 mov [esi+0x130], cl
    c.ecx = R32(c.esp + 0x1Cu);  // 000681ED mov ecx, [esp+0x1C]
    Push(c, c.esi);  // 000681F1 push esi
    Push(c, c.eax);  // 000681F2 push eax
    W32(c.esi + 0x124u, c.ecx);  // 000681F3 mov [esi+0x124], ecx
    W32(c.esi + 0x128u, 0x0u);  // 000681F9 mov dword ptr [esi+0x128], 0x00
    W32(c.esi + 0x12Cu, 0x0u);  // 00068203 mov dword ptr [esi+0x12C], 0x00
    CallAt(c, 0x00067950, 0x00068212);  // 0006820D call 0x00067950
    c.esp = c.esp + 0x18u;  // 00068212 add esp, 0x18
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) == 0) {  // 00068217 jnz 0x00068226
        Push(c, c.esi);  // 00068219 push esi
        CallAt(c, 0x000939B0, 0x0006821F);  // 0006821A call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0006821F add esp, 0x04
        c.eax = 0u;  // 00068222 xor eax, eax
        c.esi = Pop(c);  // 00068224 pop esi
        return Ret(c);  // 00068225 ret
    }
    c.eax = c.esi;  // 00068226 mov eax, esi
    c.esi = Pop(c);  // 00068228 pop esi
    return Ret(c);  // 00068229 ret
}

// nglLoadMeshFile: the mesh file of the name found (count raised) or made and added to the list
void nglLoadMeshFile(X86Context& c) {
    c.ecx = R32(0x902A84u);  // 00068230 mov ecx, [0x00902A84]
    c.eax = R32(c.ecx);  // 00068236 mov eax, [ecx]
    Push(c, c.esi);  // 00068238 push esi
    Push(c, c.edi);  // 00068239 push edi
    c.edi = R32(c.esp + 0xCu);  // 0006823A mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0006823E push edi
    CallAt(c, R32(c.eax + 0x8u), 0x00068242);  // 0006823F call [eax+0x08]
    c.esi = c.eax;  // 00068242 mov esi, eax
    // test esi, esi
    if (c.esi != 0) {  // 00068246 jz 0x00068253
        W32(c.esi + 0x120u, R32(c.esi + 0x120u) + 1u);  // 00068248 inc [esi+0x120]
        c.edi = Pop(c);  // 0006824E pop edi
        c.eax = c.esi;  // 0006824F mov eax, esi
        c.esi = Pop(c);  // 00068251 pop esi
        return Ret(c);  // 00068252 ret
    }
    c.ecx = R32(c.esp + 0x10u);  // 00068253 mov ecx, [esp+0x10]
    Push(c, 0x8386B8u);  // 00068257 push 0x8386B8
    Push(c, c.ecx);  // 0006825C push ecx
    Push(c, c.edi);  // 0006825D push edi
    CallAt(c, 0x00068190, 0x00068263);  // 0006825E call 0x00068190
    c.esi = c.eax;  // 00068263 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00068265 add esp, 0x0C
    // test esi, esi
    if (c.esi == 0) {  // 0006826A jnz 0x0006826F
        c.edi = Pop(c);  // 0006826C pop edi
        c.esi = Pop(c);  // 0006826D pop esi
        return Ret(c);  // 0006826E ret
    }
    c.ecx = R32(0x902A84u);  // 0006826F mov ecx, [0x00902A84]
    c.edx = R32(c.ecx);  // 00068275 mov edx, [ecx]
    Push(c, c.esi);  // 00068277 push esi
    CallAt(c, R32(c.edx + 0xCu), 0x0006827B);  // 00068278 call [edx+0x0C]
    c.edi = Pop(c);  // 0006827B pop edi
    c.eax = c.esi;  // 0006827C mov eax, esi
    c.esi = Pop(c);  // 0006827E pop esi
    return Ret(c);  // 0006827F ret
}

// nglInitTextureHeader: a texture's D3D header allocated and set up for its kind: cube (bit 0x2000), volume (bit 0x10000000) or 2D
void nglInitTextureHeader(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.esi);  // 0006A410 push esi
    c.esi = c.ecx;  // 0006A411 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0006A413 mov eax, [esi+0x04]
    flags_a = ((c.eax >> 8) & 0xFF); flags_b = 0x20u;  // 0006A416 test ah, 0x20
    Push(c, 0x0u);  // 0006A419 push 0x00
    Push(c, 0x4u);  // 0006A41B push 0x04
    if (int8_t((flags_a & flags_b)) != 0) {  // 0006A41D jz 0x0006A444
        Push(c, 0x18u);  // 0006A41F push 0x18
        CallAt(c, 0x00093950, 0x0006A426);  // 0006A421 call 0x00093950
        c.ecx = R32(c.esi + 0x14u);  // 0006A426 mov ecx, [esi+0x14]
        c.edx = R32(c.esi + 0x10u);  // 0006A429 mov edx, [esi+0x10]
        c.esp = c.esp + 0xCu;  // 0006A42C add esp, 0x0C
        Push(c, 0x0u);  // 0006A42F push 0x00
        Push(c, 0x0u);  // 0006A431 push 0x00
        Push(c, c.eax);  // 0006A433 push eax
        W32(c.esi + 0x34u, c.eax);  // 0006A434 mov [esi+0x34], eax
        c.eax = R32(c.esi + 0x8u);  // 0006A437 mov eax, [esi+0x08]
        Push(c, c.eax);  // 0006A43A push eax
        Push(c, c.ecx);  // 0006A43B push ecx
        Push(c, c.edx);  // 0006A43C push edx
        CallAt(c, 0x003F9953, 0x0006A442);  // 0006A43D call 0x003F9953
        c.esi = Pop(c);  // 0006A442 pop esi
        return Ret(c);  // 0006A443 ret
    }
    flags_a = c.eax; flags_b = 0x10000000u;  // 0006A444 test eax, 0x10000000
    Push(c, 0x14u);  // 0006A449 push 0x14
    if (int32_t((flags_a & flags_b)) != 0) {  // 0006A44B jz 0x0006A474
        CallAt(c, 0x00093950, 0x0006A452);  // 0006A44D call 0x00093950
        c.ecx = R32(c.esi + 0x18u);  // 0006A452 mov ecx, [esi+0x18]
        c.edx = R32(c.esi + 0x10u);  // 0006A455 mov edx, [esi+0x10]
        c.esp = c.esp + 0xCu;  // 0006A458 add esp, 0x0C
        Push(c, 0x0u);  // 0006A45B push 0x00
        Push(c, 0x0u);  // 0006A45D push 0x00
        Push(c, c.eax);  // 0006A45F push eax
        Push(c, 0x0u);  // 0006A460 push 0x00
        W32(c.esi + 0x30u, c.eax);  // 0006A462 mov [esi+0x30], eax
        c.eax = R32(c.esi + 0x8u);  // 0006A465 mov eax, [esi+0x08]
        Push(c, c.eax);  // 0006A468 push eax
        Push(c, 0x0u);  // 0006A469 push 0x00
        Push(c, c.ecx);  // 0006A46B push ecx
        Push(c, c.edx);  // 0006A46C push edx
        CallAt(c, 0x003F99BE, 0x0006A472);  // 0006A46D call 0x003F99BE
        c.esi = Pop(c);  // 0006A472 pop esi
        return Ret(c);  // 0006A473 ret
    }
    CallAt(c, 0x00093950, 0x0006A479);  // 0006A474 call 0x00093950
    c.ecx = R32(c.esi + 0x18u);  // 0006A479 mov ecx, [esi+0x18]
    c.edx = R32(c.esi + 0x14u);  // 0006A47C mov edx, [esi+0x14]
    c.esp = c.esp + 0xCu;  // 0006A47F add esp, 0x0C
    Push(c, 0x0u);  // 0006A482 push 0x00
    Push(c, 0x0u);  // 0006A484 push 0x00
    Push(c, c.eax);  // 0006A486 push eax
    Push(c, 0x0u);  // 0006A487 push 0x00
    W32(c.esi + 0x30u, c.eax);  // 0006A489 mov [esi+0x30], eax
    c.eax = R32(c.esi + 0x8u);  // 0006A48C mov eax, [esi+0x08]
    Push(c, c.eax);  // 0006A48F push eax
    c.eax = R32(c.esi + 0x10u);  // 0006A490 mov eax, [esi+0x10]
    Push(c, 0x0u);  // 0006A493 push 0x00
    Push(c, c.ecx);  // 0006A495 push ecx
    Push(c, c.edx);  // 0006A496 push edx
    Push(c, c.eax);  // 0006A497 push eax
    CallAt(c, 0x003F9994, 0x0006A49D);  // 0006A498 call 0x003F9994
    c.esi = Pop(c);  // 0006A49D pop esi
    return Ret(c);  // 0006A49E ret
}

// nglTexture_FreeHeaders: a texture's two D3D headers (+0x30, +0x34) freed
void nglTexture_FreeHeaders(X86Context& c) {
    Push(c, c.esi);  // 0006A520 push esi
    c.esi = c.ecx;  // 0006A521 mov esi, ecx
    c.eax = R32(c.esi + 0x30u);  // 0006A523 mov eax, [esi+0x30]
    // test eax, eax
    if (c.eax != 0) {  // 0006A528 jz 0x0006A53D
        c.ecx = R32(c.esi + 0x4u);  // 0006A52A mov ecx, [esi+0x04]
        Push(c, c.eax);  // 0006A52D push eax
        CallAt(c, 0x000939B0, 0x0006A533);  // 0006A52E call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0006A533 add esp, 0x04
        W32(c.esi + 0x30u, 0x0u);  // 0006A536 mov dword ptr [esi+0x30], 0x00
    }
    c.eax = R32(c.esi + 0x34u);  // 0006A53D mov eax, [esi+0x34]
    // test eax, eax
    if (c.eax != 0) {  // 0006A542 jz 0x0006A554
        Push(c, c.eax);  // 0006A544 push eax
        CallAt(c, 0x000939B0, 0x0006A54A);  // 0006A545 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0006A54A add esp, 0x04
        W32(c.esi + 0x34u, 0x0u);  // 0006A54D mov dword ptr [esi+0x34], 0x00
    }
    c.esi = Pop(c);  // 0006A554 pop esi
    return Ret(c);  // 0006A555 ret
}

// nglRegisterTexture: a texture's data address (argument) registered with its D3D header (ret 4)
void nglRegisterTexture(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.esi);  // 0006A560 push esi
    c.esi = c.ecx;  // 0006A561 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0006A563 mov eax, [esi+0x04]
    flags_a = ((c.eax >> 8) & 0xFF); flags_b = 0x20u;  // 0006A566 test ah, 0x20
    Push(c, c.edi);  // 0006A569 push edi
    c.edi = R32(c.esp + 0xCu);  // 0006A56A mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0006A56E push edi
    if (int8_t((flags_a & flags_b)) != 0) {  // 0006A56F jz 0x0006A595
        c.eax = R32(c.esi + 0x34u);  // 0006A571 mov eax, [esi+0x34]
        W32(c.eax + 0x8u, 0x0u);  // 0006A574 mov dword ptr [eax+0x08], 0x00
        c.ecx = R32(c.esi + 0x34u);  // 0006A57B mov ecx, [esi+0x34]
        Push(c, c.ecx);  // 0006A57E push ecx
        CallAt(c, 0x003E7FD0, 0x0006A584);  // 0006A57F call 0x003E7FD0
        c.edx = R32(c.esi + 0x34u);  // 0006A584 mov edx, [esi+0x34]
        W32(c.edx, 0x50001u);  // 0006A587 mov dword ptr [edx], 0x50001
        W32(c.esi + 0x24u, c.edi);  // 0006A58D mov [esi+0x24], edi
        c.edi = Pop(c);  // 0006A590 pop edi
        c.esi = Pop(c);  // 0006A591 pop esi
        return Ret(c, 0x4);  // 0006A592 ret 0x04
    }
    c.eax = R32(c.esi + 0x30u);  // 0006A595 mov eax, [esi+0x30]
    W32(c.eax + 0x8u, 0x0u);  // 0006A598 mov dword ptr [eax+0x08], 0x00
    c.ecx = R32(c.esi + 0x30u);  // 0006A59F mov ecx, [esi+0x30]
    Push(c, c.ecx);  // 0006A5A2 push ecx
    CallAt(c, 0x003E7FD0, 0x0006A5A8);  // 0006A5A3 call 0x003E7FD0
    c.edx = R32(c.esi + 0x30u);  // 0006A5A8 mov edx, [esi+0x30]
    W32(c.edx, 0x40001u);  // 0006A5AB mov dword ptr [edx], 0x40001
    W32(c.esi + 0x24u, c.edi);  // 0006A5B1 mov [esi+0x24], edi
    c.edi = Pop(c);  // 0006A5B4 pop edi
    c.esi = Pop(c);  // 0006A5B5 pop esi
    return Ret(c, 0x4);  // 0006A5B6 ret 0x04
}

// nglUnbindTextures: the four texture stages unbound and the texture state cache reset
void nglUnbindTextures(X86Context& c) {
    Push(c, c.esi);  // 0006A6C0 push esi
    c.esi = 0u;  // 0006A6C1 xor esi, esi
    Push(c, c.esi);  // 0006A6C3 push esi
    Push(c, c.esi);  // 0006A6C4 push esi
    CallAt(c, 0x003E6160, 0x0006A6CA);  // 0006A6C5 call 0x003E6160
    Push(c, c.esi);  // 0006A6CA push esi
    Push(c, 0x1u);  // 0006A6CB push 0x01
    CallAt(c, 0x003E6160, 0x0006A6D2);  // 0006A6CD call 0x003E6160
    Push(c, c.esi);  // 0006A6D2 push esi
    Push(c, 0x2u);  // 0006A6D3 push 0x02
    CallAt(c, 0x003E6160, 0x0006A6DA);  // 0006A6D5 call 0x003E6160
    Push(c, c.esi);  // 0006A6DA push esi
    Push(c, 0x3u);  // 0006A6DB push 0x03
    CallAt(c, 0x003E6160, 0x0006A6E2);  // 0006A6DD call 0x003E6160
    Push(c, c.esi);  // 0006A6E2 push esi
    Push(c, c.esi);  // 0006A6E3 push esi
    W32(0x903D48u, c.esi);  // 0006A6E4 mov [0x00903D48], esi
    W32(0x903D4Cu, c.esi);  // 0006A6EA mov [0x00903D4C], esi
    W32(0x903D50u, c.esi);  // 0006A6F0 mov [0x00903D50], esi
    W32(0x903D54u, c.esi);  // 0006A6F6 mov [0x00903D54], esi
    CallAt(c, 0x003E5F70, 0x0006A701);  // 0006A6FC call 0x003E5F70
    Push(c, c.esi);  // 0006A701 push esi
    Push(c, 0x1u);  // 0006A702 push 0x01
    CallAt(c, 0x003E5F70, 0x0006A709);  // 0006A704 call 0x003E5F70
    Push(c, c.esi);  // 0006A709 push esi
    Push(c, 0x2u);  // 0006A70A push 0x02
    CallAt(c, 0x003E5F70, 0x0006A711);  // 0006A70C call 0x003E5F70
    Push(c, c.esi);  // 0006A711 push esi
    Push(c, 0x3u);  // 0006A712 push 0x03
    CallAt(c, 0x003E5F70, 0x0006A719);  // 0006A714 call 0x003E5F70
    c.eax = c.eax | 0xFFFFFFFFu;  // 0006A719 or eax, 0xFFFFFFFF
    W32(0x8A2E60u, c.esi);  // 0006A71C mov [0x008A2E60], esi
    W32(0x8A2E64u, c.esi);  // 0006A722 mov [0x008A2E64], esi
    W32(0x8A2E68u, c.esi);  // 0006A728 mov [0x008A2E68], esi
    W32(0x8A2E6Cu, c.esi);  // 0006A72E mov [0x008A2E6C], esi
    W32(0x8A2E70u, c.eax);  // 0006A734 mov [0x008A2E70], eax
    W32(0x8A2E80u, c.eax);  // 0006A739 mov [0x008A2E80], eax
    W32(0x8A2E74u, c.eax);  // 0006A73E mov [0x008A2E74], eax
    W32(0x8A2E84u, c.eax);  // 0006A743 mov [0x008A2E84], eax
    W32(0x8A2E78u, c.eax);  // 0006A748 mov [0x008A2E78], eax
    W32(0x8A2E88u, c.eax);  // 0006A74D mov [0x008A2E88], eax
    W32(0x8A2E7Cu, c.eax);  // 0006A752 mov [0x008A2E7C], eax
    W32(0x8A2E8Cu, c.eax);  // 0006A757 mov [0x008A2E8C], eax
    c.esi = Pop(c);  // 0006A75C pop esi
    return Ret(c);  // 0006A75D ret
}

// nglReleaseTextureMemory: a texture's memory freed (unbinding first when it is bound) and its header's data cleared
void nglReleaseTextureMemory(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    Push(c, c.esi);  // 0006AB70 push esi
    c.esi = c.ecx;  // 0006AB71 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0006AB73 mov eax, [esi+0x04]
    flags_a = ((c.eax >> 8) & 0xFF); flags_b = 0x20u;  // 0006AB76 test ah, 0x20
    c.eax = R32(c.esi + 0x24u);  // 0006AB79 mov eax, [esi+0x24]
    if (int8_t((flags_a & flags_b)) != 0) {  // 0006AB7C jz 0x0006ABAE
        // test eax, eax
        if (c.eax == 0) {  // 0006AB80 jz 0x0006ABDC
            c.esi = Pop(c);  // 0006ABDC pop esi
            return Ret(c);  // 0006ABDD ret
        }
        CallAt(c, 0x0006A6C0, 0x0006AB87);  // 0006AB82 call 0x0006A6C0
        c.eax = R32(c.esi + 0x4u);  // 0006AB87 mov eax, [esi+0x04]
        // test ah, 0x04
        if (int8_t((((c.eax >> 8) & 0xFF) & 0x4u)) == 0) {  // 0006AB8D jnz 0x0006AB9B
            c.eax = R32(c.esi + 0x24u);  // 0006AB8F mov eax, [esi+0x24]
            Push(c, c.eax);  // 0006AB92 push eax
            CallAt(c, 0x000939B0, 0x0006AB98);  // 0006AB93 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0006AB98 add esp, 0x04
        }
        c.ecx = R32(c.esi + 0x34u);  // 0006AB9B mov ecx, [esi+0x34]
        W32(c.esi + 0x24u, 0x0u);  // 0006AB9E mov dword ptr [esi+0x24], 0x00
        W32(c.ecx + 0x4u, 0x0u);  // 0006ABA5 mov dword ptr [ecx+0x04], 0x00
        c.esi = Pop(c);  // 0006ABAC pop esi
        return Ret(c);  // 0006ABAD ret
    }
    // test eax, eax
    if (c.eax != 0) {  // 0006ABB0 jz 0x0006ABDC
        CallAt(c, 0x0006A6C0, 0x0006ABB7);  // 0006ABB2 call 0x0006A6C0
        c.eax = R32(c.esi + 0x4u);  // 0006ABB7 mov eax, [esi+0x04]
        // test ah, 0x04
        if (int8_t((((c.eax >> 8) & 0xFF) & 0x4u)) == 0) {  // 0006ABBD jnz 0x0006ABCB
            c.edx = R32(c.esi + 0x24u);  // 0006ABBF mov edx, [esi+0x24]
            Push(c, c.edx);  // 0006ABC2 push edx
            CallAt(c, 0x000939B0, 0x0006ABC8);  // 0006ABC3 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0006ABC8 add esp, 0x04
        }
        c.eax = R32(c.esi + 0x30u);  // 0006ABCB mov eax, [esi+0x30]
        W32(c.esi + 0x24u, 0x0u);  // 0006ABCE mov dword ptr [esi+0x24], 0x00
        W32(c.eax + 0x4u, 0x0u);  // 0006ABD5 mov dword ptr [eax+0x04], 0x00
    }
    c.esi = Pop(c);  // 0006ABDC pop esi
    return Ret(c);  // 0006ABDD ret
}

// nglLoadDDSTexture: a DDS texture read (0x6b070) and set up (0x6a340), its index set to -1
void nglLoadDDSTexture(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0006B4F0 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0006B4F4 push esi
    c.esi = R32(c.esp + 0x8u);  // 0006B4F5 mov esi, [esp+0x08]
    Push(c, c.eax);  // 0006B4F9 push eax
    Push(c, c.esi);  // 0006B4FA push esi
    CallAt(c, 0x0006B070, 0x0006B500);  // 0006B4FB call 0x0006B070
    c.esp = c.esp + 0x8u;  // 0006B500 add esp, 0x08
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) == 0) {  // 0006B505 jnz 0x0006B509
        c.esi = Pop(c);  // 0006B507 pop esi
        return Ret(c);  // 0006B508 ret
    }
    c.ecx = c.esi;  // 0006B509 mov ecx, esi
    CallAt(c, 0x0006A340, 0x0006B510);  // 0006B50B call 0x0006A340
    W32(c.esi + 0x2Cu, 0xFFFFFFFFu);  // 0006B510 mov dword ptr [esi+0x2C], 0xFFFFFFFF
    SetLow8(c.eax, 0x1u);  // 0006B517 mov al, 0x01
    c.esi = Pop(c);  // 0006B519 pop esi
    return Ret(c);  // 0006B51A ret
}

// nglInitDepthTextureView: the depth buffer's texture view set up
void nglInitDepthTextureView(X86Context& c) {
    c.eax = R32(0x902DD8u);  // 00072BA0 mov eax, [0x00902DD8]
    c.edx = R32(0x902DFCu);  // 00072BA5 mov edx, [0x00902DFC]
    c.ecx = c.eax * 4;  // 00072BAB lea ecx, [eax*4]
    Push(c, c.ecx);  // 00072BB2 push ecx
    c.ecx = R32(c.edx + 0x4u);  // 00072BB3 mov ecx, [edx+0x04]
    c.edx = R32(0x902DDCu);  // 00072BB6 mov edx, [0x00902DDC]
    Push(c, c.ecx);  // 00072BBC push ecx
    Push(c, 0x902E50u);  // 00072BBD push 0x902E50
    Push(c, 0x0u);  // 00072BC2 push 0x00
    Push(c, 0x12u);  // 00072BC4 push 0x12
    Push(c, 0x0u);  // 00072BC6 push 0x00
    Push(c, 0x1u);  // 00072BC8 push 0x01
    Push(c, c.edx);  // 00072BCA push edx
    Push(c, c.eax);  // 00072BCB push eax
    CallAt(c, 0x003F9994, 0x00072BD1);  // 00072BCC call 0x003F9994
    c.eax = R32(0x902D60u);  // 00072BD1 mov eax, [0x00902D60]
    c.ecx = R32(0x902D64u);  // 00072BD6 mov ecx, [0x00902D64]
    W32(0x902EA8u, 0x902E50u);  // 00072BDC mov dword ptr [0x00902EA8], 0x902E50
    W32(0x902E88u, c.eax);  // 00072BE6 mov [0x00902E88], eax
    W32(0x902E8Cu, c.ecx);  // 00072BEB mov [0x00902E8C], ecx
    return Ret(c);  // 00072BF1 ret
}

// nglCreateFogTextures: the fog textures made and the depth view set up
void nglCreateFogTextures(X86Context& c) {
    uint32_t flags_a = 0;
    uint32_t flags_b = 0;
    c.eax = R32(c.esp + 0x10u);  // 00072C00 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 00072C04 mov ecx, [esp+0x0C]
    Push(c, c.ebx);  // 00072C08 push ebx
    Push(c, c.esi);  // 00072C09 push esi
    Push(c, c.edi);  // 00072C0A push edi
    Push(c, 0x0u);  // 00072C0B push 0x00
    Push(c, 0x0u);  // 00072C0D push 0x00
    Push(c, c.eax);  // 00072C0F push eax
    Push(c, c.ecx);  // 00072C10 push ecx
    Push(c, 0x109u);  // 00072C11 push 0x109
    W32(0x902E7Cu, 0x201u);  // 00072C16 mov dword ptr [0x00902E7C], 0x201
    CallAt(c, 0x0006EEA0, 0x00072C25);  // 00072C20 call 0x0006EEA0
    c.edi = R32(c.esp + 0x28u);  // 00072C25 mov edi, [esp+0x28]
    c.ebx = R32(c.esp + 0x24u);  // 00072C29 mov ebx, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 00072C2D add esp, 0x14
    W32(0x902E70u, c.eax);  // 00072C30 mov [0x00902E70], eax
    c.esi = 0x902E64u;  // 00072C35 mov esi, 0x902E64
    // lea ebx, [ebx]: no change
    do {
        Push(c, 0x0u);  // 00072C40 push 0x00
        Push(c, 0x0u);  // 00072C42 push 0x00
        Push(c, c.edi);  // 00072C44 push edi
        Push(c, c.ebx);  // 00072C45 push ebx
        Push(c, 0x1601u);  // 00072C46 push 0x1601
        CallAt(c, 0x0006EEA0, 0x00072C50);  // 00072C4B call 0x0006EEA0
        W32(c.esi, c.eax);  // 00072C50 mov [esi], eax
        c.edx = R32(c.eax + 0x28u);  // 00072C52 mov edx, [eax+0x28]
        c.edx = c.edx | 0x2u;  // 00072C55 or edx, 0x02
        c.esi = c.esi + 0x4u;  // 00072C58 add esi, 0x04
        c.esp = c.esp + 0x14u;  // 00072C5B add esp, 0x14
        flags_a = c.esi; flags_b = 0x902E6Cu;  // 00072C5E cmp esi, 0x902E6C
        W32(c.eax + 0x28u, c.edx);  // 00072C64 mov [eax+0x28], edx
    } while (int32_t(flags_a) < int32_t(flags_b));  // 00072C67 jl 0x00072C40
    c.eax = R32(0x902DD8u);  // 00072C69 mov eax, [0x00902DD8]
    c.ecx = R32(0x902DFCu);  // 00072C6E mov ecx, [0x00902DFC]
    c.edx = c.eax * 4;  // 00072C74 lea edx, [eax*4]
    Push(c, c.edx);  // 00072C7B push edx
    c.edx = R32(c.ecx + 0x4u);  // 00072C7C mov edx, [ecx+0x04]
    c.ecx = R32(0x902DDCu);  // 00072C7F mov ecx, [0x00902DDC]
    Push(c, c.edx);  // 00072C85 push edx
    Push(c, 0x902E50u);  // 00072C86 push 0x902E50
    Push(c, 0x0u);  // 00072C8B push 0x00
    Push(c, 0x12u);  // 00072C8D push 0x12
    Push(c, 0x0u);  // 00072C8F push 0x00
    Push(c, 0x1u);  // 00072C91 push 0x01
    Push(c, c.ecx);  // 00072C93 push ecx
    Push(c, c.eax);  // 00072C94 push eax
    CallAt(c, 0x003F9994, 0x00072C9A);  // 00072C95 call 0x003F9994
    c.edx = R32(0x902D60u);  // 00072C9A mov edx, [0x00902D60]
    c.eax = R32(0x902D64u);  // 00072CA0 mov eax, [0x00902D64]
    c.edi = Pop(c);  // 00072CA5 pop edi
    c.esi = Pop(c);  // 00072CA6 pop esi
    W32(0x902EA8u, 0x902E50u);  // 00072CA7 mov dword ptr [0x00902EA8], 0x902E50
    W32(0x902E88u, c.edx);  // 00072CB1 mov [0x00902E88], edx
    W32(0x902E8Cu, c.eax);  // 00072CB7 mov [0x00902E8C], eax
    c.ebx = Pop(c);  // 00072CBC pop ebx
    return Ret(c);  // 00072CBD ret
}

// nglFreeFogTextures: the two fog textures released when made
void nglFreeFogTextures(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x902E6Cu)));  // 00073340 mov al, [0x00902E6C]
    // test al, al
    if (int8_t(((c.eax & 0xFF) & (c.eax & 0xFF))) != 0) {  // 00073347 jz 0x0007337A
        c.ecx = R32(0x902E64u);  // 00073349 mov ecx, [0x00902E64]
        Push(c, c.esi);  // 0007334F push esi
        c.esi = c.ecx;  // 00073350 mov esi, ecx
        CallAt(c, 0x0006ABE0, 0x00073357);  // 00073352 call 0x0006ABE0
        c.ecx = c.esi;  // 00073357 mov ecx, esi
        CallAt(c, 0x0006AB70, 0x0007335E);  // 00073359 call 0x0006AB70
        c.ecx = R32(0x902E68u);  // 0007335E mov ecx, [0x00902E68]
        c.esi = c.ecx;  // 00073364 mov esi, ecx
        CallAt(c, 0x0006ABE0, 0x0007336B);  // 00073366 call 0x0006ABE0
        c.ecx = c.esi;  // 0007336B mov ecx, esi
        CallAt(c, 0x0006AB70, 0x00073372);  // 0007336D call 0x0006AB70
        W8(0x902E6Cu, uint8_t(0x0u));  // 00073372 mov byte ptr [0x00902E6C], 0x00
        c.esi = Pop(c);  // 00073379 pop esi
    }
    return Ret(c);  // 0007337A ret
}

// nglRenderOpaqueList: the opaque list copied to a sorted array in frame memory, sorted (0x75280), relinked and drawn
void nglRenderOpaqueList(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(0x9025A8u);  // 00075460 mov eax, [0x009025A8]
    c.ecx = R32(c.esp + 0x4u);  // 00075465 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 00075469 push esi
    c.eax = c.eax + 0xFu;  // 0007546A add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 0007546D and eax, 0xFFFFFFF0
    flags_a = c.ecx;  // 00075470 test ecx, ecx
    Push(c, c.edi);  // 00075472 push edi
    c.edi = R32(c.esp + 0x10u);  // 00075473 mov edi, [esp+0x10]
    c.esi = c.eax + c.edi * 8;  // 00075477 lea esi, [eax+edi*8]
    W32(0x9025A8u, c.esi);  // 0007547A mov [0x009025A8], esi
    c.edx = c.eax;  // 00075480 mov edx, eax
    if (flags_a != 0) {  // 00075482 jz 0x00075498
        Push(c, c.ebx);  // 00075484 push ebx
        do {
            W32(c.edx, c.ecx);  // 00075485 mov [edx], ecx
            c.ebx = R32(c.ecx + 0x8u);  // 00075487 mov ebx, [ecx+0x08]
            W32(c.edx + 0x4u, c.ebx);  // 0007548A mov [edx+0x04], ebx
            c.ecx = R32(c.ecx + 0x4u);  // 0007548D mov ecx, [ecx+0x04]
            c.edx = c.edx + 0x8u;  // 00075490 add edx, 0x08
            // test ecx, ecx
        } while (c.ecx != 0);  // 00075495 jnz 0x00075485
        c.ebx = Pop(c);  // 00075497 pop ebx
    }
    c.ecx = R32(c.esp + 0x14u);  // 00075498 mov ecx, [esp+0x14]
    c.edx = c.esi;  // 0007549C mov edx, esi
    Push(c, c.ecx);  // 0007549E push ecx
    flags_a = c.edx; c.edx = c.edx - c.eax;  // 0007549F sub edx, eax
    c.edx = uint32_t(int32_t(c.edx) >> 0x3u);  // 000754A1 sar edx, 0x03
    Push(c, c.edx);  // 000754A4 push edx
    Push(c, c.esi);  // 000754A5 push esi
    Push(c, c.eax);  // 000754A6 push eax
    CallAt(c, 0x00075280, 0x000754AC);  // 000754A7 call 0x00075280
    c.eax = c.esi - 0x8u;  // 000754AC lea eax, [esi-0x08]
    c.esp = c.esp + 0x10u;  // 000754AF add esp, 0x10
    c.esi = 0u;  // 000754B2 xor esi, esi
    // test edi, edi
    if (c.edi != 0) {  // 000754B6 jz 0x000754C5
        do {
            c.ecx = R32(c.eax);  // 000754B8 mov ecx, [eax]
            W32(c.ecx + 0x4u, c.esi);  // 000754BA mov [ecx+0x04], esi
            c.esi = R32(c.eax);  // 000754BD mov esi, [eax]
            flags_a = c.eax; c.eax = c.eax - 0x8u;  // 000754BF sub eax, 0x08
            c.edi = c.edi - 1u;  // 000754C2 dec edi
        } while (c.edi != 0);  // 000754C3 jnz 0x000754B8
    }
    // test esi, esi
    if (c.esi != 0) {  // 000754C7 jz 0x000754E3
        // lea esp, [esp]: no change
        do {
            c.edx = R32(c.esi);  // 000754D0 mov edx, [esi]
            c.ecx = c.esi;  // 000754D2 mov ecx, esi
            CallAt(c, R32(c.edx), 0x000754D6);  // 000754D4 call [edx]
            W32(0x9025B4u, c.esi);  // 000754D6 mov [0x009025B4], esi
            c.esi = R32(c.esi + 0x4u);  // 000754DC mov esi, [esi+0x04]
            // test esi, esi
        } while (c.esi != 0);  // 000754E1 jnz 0x000754D0
    }
    c.edi = Pop(c);  // 000754E3 pop edi
    c.esi = Pop(c);  // 000754E4 pop esi
    return Ret(c);  // 000754E5 ret
}

// nglRenderTranslucentList: the translucent list copied to a sorted array in frame memory, sorted (0x75370), relinked and drawn
void nglRenderTranslucentList(X86Context& c) {
    uint32_t flags_a = 0;
    c.eax = R32(0x9025A8u);  // 000754F0 mov eax, [0x009025A8]
    c.ecx = R32(c.esp + 0x4u);  // 000754F5 mov ecx, [esp+0x04]
    Push(c, c.esi);  // 000754F9 push esi
    c.eax = c.eax + 0xFu;  // 000754FA add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 000754FD and eax, 0xFFFFFFF0
    flags_a = c.ecx;  // 00075500 test ecx, ecx
    Push(c, c.edi);  // 00075502 push edi
    c.edi = R32(c.esp + 0x10u);  // 00075503 mov edi, [esp+0x10]
    c.esi = c.eax + c.edi * 8;  // 00075507 lea esi, [eax+edi*8]
    W32(0x9025A8u, c.esi);  // 0007550A mov [0x009025A8], esi
    c.edx = c.eax;  // 00075510 mov edx, eax
    if (flags_a != 0) {  // 00075512 jz 0x00075528
        Push(c, c.ebx);  // 00075514 push ebx
        do {
            W32(c.edx, c.ecx);  // 00075515 mov [edx], ecx
            c.ebx = R32(c.ecx + 0x8u);  // 00075517 mov ebx, [ecx+0x08]
            W32(c.edx + 0x4u, c.ebx);  // 0007551A mov [edx+0x04], ebx
            c.ecx = R32(c.ecx + 0x4u);  // 0007551D mov ecx, [ecx+0x04]
            c.edx = c.edx + 0x8u;  // 00075520 add edx, 0x08
            // test ecx, ecx
        } while (c.ecx != 0);  // 00075525 jnz 0x00075515
        c.ebx = Pop(c);  // 00075527 pop ebx
    }
    c.ecx = R32(c.esp + 0x14u);  // 00075528 mov ecx, [esp+0x14]
    c.edx = c.esi;  // 0007552C mov edx, esi
    Push(c, c.ecx);  // 0007552E push ecx
    flags_a = c.edx; c.edx = c.edx - c.eax;  // 0007552F sub edx, eax
    c.edx = uint32_t(int32_t(c.edx) >> 0x3u);  // 00075531 sar edx, 0x03
    Push(c, c.edx);  // 00075534 push edx
    Push(c, c.esi);  // 00075535 push esi
    Push(c, c.eax);  // 00075536 push eax
    CallAt(c, 0x00075370, 0x0007553C);  // 00075537 call 0x00075370
    c.eax = c.esi - 0x8u;  // 0007553C lea eax, [esi-0x08]
    c.esp = c.esp + 0x10u;  // 0007553F add esp, 0x10
    c.esi = 0u;  // 00075542 xor esi, esi
    // test edi, edi
    if (c.edi != 0) {  // 00075546 jz 0x00075555
        do {
            c.ecx = R32(c.eax);  // 00075548 mov ecx, [eax]
            W32(c.ecx + 0x4u, c.esi);  // 0007554A mov [ecx+0x04], esi
            c.esi = R32(c.eax);  // 0007554D mov esi, [eax]
            flags_a = c.eax; c.eax = c.eax - 0x8u;  // 0007554F sub eax, 0x08
            c.edi = c.edi - 1u;  // 00075552 dec edi
        } while (c.edi != 0);  // 00075553 jnz 0x00075548
    }
    // test esi, esi
    if (c.esi != 0) {  // 00075557 jz 0x00075573
        // lea esp, [esp]: no change
        do {
            c.edx = R32(c.esi);  // 00075560 mov edx, [esi]
            c.ecx = c.esi;  // 00075562 mov ecx, esi
            CallAt(c, R32(c.edx), 0x00075566);  // 00075564 call [edx]
            W32(0x9025B4u, c.esi);  // 00075566 mov [0x009025B4], esi
            c.esi = R32(c.esi + 0x4u);  // 0007556C mov esi, [esi+0x04]
            // test esi, esi
        } while (c.esi != 0);  // 00075571 jnz 0x00075560
    }
    c.edi = Pop(c);  // 00075573 pop edi
    c.esi = Pop(c);  // 00075574 pop esi
    return Ret(c);  // 00075575 ret
}

// nglSetObjectLightConstants: an object's light constants computed (0x70200) and copied to the vertex shader constants
void nglSetObjectLightConstants(X86Context& c) {
    Push(c, c.ebp);  // 000765C0 push ebp
    c.ebp = c.esp;  // 000765C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000765C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x88u;  // 000765C6 sub esp, 0x88
    Push(c, c.esi);  // 000765CC push esi
    Push(c, c.edi);  // 000765CD push edi
    c.esi = c.esp + 0x10u;  // 000765CE lea esi, [esp+0x10]
    c.edi = 0x2u;  // 000765D2 mov edi, 0x02
    do {
        Push(c, 0x1B920u);  // 000765D7 push 0x1B920
        Push(c, 0x4u);  // 000765DC push 0x04
        Push(c, 0x10u);  // 000765DE push 0x10
        Push(c, c.esi);  // 000765E0 push esi
        CallAt(c, 0x00011240, 0x000765E6);  // 000765E1 call 0x00011240
        c.esi = c.esi + 0x40u;  // 000765E6 add esi, 0x40
        c.edi = c.edi - 1u;  // 000765E9 dec edi
    } while (c.edi != 0);  // 000765EA jnz 0x000765D7
    c.edx = R32(c.ebp + 0xCu);  // 000765EC mov edx, [ebp+0x0C]
    c.eax = c.esp + 0x50u;  // 000765EF lea eax, [esp+0x50]
    Push(c, c.eax);  // 000765F3 push eax
    c.ecx = c.esp + 0x14u;  // 000765F4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 000765F8 push ecx
    Push(c, c.edx);  // 000765F9 push edx
    CallAt(c, 0x00070200, 0x000765FF);  // 000765FA call 0x00070200
    c.ecx = R32(c.ebp + 0x8u);  // 000765FF mov ecx, [ebp+0x08]
    c.esp = c.esp + 0xCu;  // 00076602 add esp, 0x0C
    Push(c, 0x20u);  // 00076605 push 0x20
    c.ecx = c.ecx + 0x60u;  // 00076607 add ecx, 0x60
    c.edx = c.esp + 0x14u;  // 0007660A lea edx, [esp+0x14]
    CallAt(c, 0x003E7490, 0x00076613);  // 0007660E call 0x003E7490
    c.edi = Pop(c);  // 00076613 pop edi
    c.esi = Pop(c);  // 00076614 pop esi
    c.esp = c.ebp;  // 00076615 mov esp, ebp
    c.ebp = Pop(c);  // 00076617 pop ebp
    return Ret(c);  // 00076618 ret
}

// nglDrawMeshSection: a mesh section's vertex streams set and its triangles drawn (indexed, from an index buffer or as a strip)
void nglDrawMeshSection(X86Context& c) {
    Push(c, c.esi);  // 00078890 push esi
    c.esi = R32(c.esp + 0x8u);  // 00078891 mov esi, [esp+0x08]
    c.eax = R32(c.esi + 0x50u);  // 00078895 mov eax, [esi+0x50]
    Push(c, 0x0u);  // 00078898 push 0x00
    Push(c, c.eax);  // 0007889A push eax
    c.ecx = c.esi + 0x44u;  // 0007889B lea ecx, [esi+0x44]
    Push(c, c.ecx);  // 0007889E push ecx
    CallAt(c, 0x00078790, 0x000788A4);  // 0007889F call 0x00078790
    c.eax = R32(c.esi + 0x2Cu);  // 000788A4 mov eax, [esi+0x2C]
    c.esp = c.esp + 0xCu;  // 000788A7 add esp, 0x0C
    // test eax, eax
    if (c.eax != 0) {  // 000788AC jz 0x000788D2
        c.ecx = R32(c.esi + 0x38u);  // 000788AE mov ecx, [esi+0x38]
        // test ecx, ecx
        if (c.ecx != 0) {  // 000788B3 jz 0x000788C2
            c.edx = R32(c.esi + 0x34u);  // 000788B5 mov edx, [esi+0x34]
            Push(c, 0x0u);  // 000788B8 push 0x00
            Push(c, c.edx);  // 000788BA push edx
            CallAt(c, 0x003EBF10, 0x000788C0);  // 000788BB call 0x003EBF10
            c.esi = Pop(c);  // 000788C0 pop esi
            return Ret(c);  // 000788C1 ret
        }
        c.ecx = R32(c.esi + 0x30u);  // 000788C2 mov ecx, [esi+0x30]
        Push(c, c.ecx);  // 000788C5 push ecx
        Push(c, c.eax);  // 000788C6 push eax
        c.eax = R32(c.esi + 0x28u);  // 000788C7 mov eax, [esi+0x28]
        Push(c, c.eax);  // 000788CA push eax
        CallAt(c, 0x003E9990, 0x000788D0);  // 000788CB call 0x003E9990
        c.esi = Pop(c);  // 000788D0 pop esi
        return Ret(c);  // 000788D1 ret
    }
    c.ecx = R32(c.esi + 0x40u);  // 000788D2 mov ecx, [esi+0x40]
    c.edx = R32(c.esi + 0x28u);  // 000788D5 mov edx, [esi+0x28]
    Push(c, c.ecx);  // 000788D8 push ecx
    Push(c, 0x0u);  // 000788D9 push 0x00
    Push(c, c.edx);  // 000788DB push edx
    CallAt(c, 0x003E98C0, 0x000788E1);  // 000788DC call 0x003E98C0
    c.esi = Pop(c);  // 000788E1 pop esi
    return Ret(c);  // 000788E2 ret
}

// nglDrawQuad_Forward: the object at +0xc passed on to 0x78b90
void nglDrawQuad_Forward(X86Context& c) {
    c.ecx = c.ecx + 0xCu;  // 00079010 add ecx, 0x0C
    Push(c, c.ecx);  // 00079013 push ecx
    CallAt(c, 0x00078B90, 0x00079019);  // 00079014 call 0x00078B90
    c.ecx = Pop(c);  // 00079019 pop ecx
    return Ret(c);  // 0007901A ret
}

// nglIndexBuffer_Alloc: an index buffer's memory allocated; true when it was (ret 4)
void nglIndexBuffer_Alloc(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007A3A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0007A3A4 push esi
    Push(c, 0x0u);  // 0007A3A5 push 0x00
    Push(c, 0x4u);  // 0007A3A7 push 0x04
    Push(c, c.eax);  // 0007A3A9 push eax
    c.esi = c.ecx;  // 0007A3AA mov esi, ecx
    CallAt(c, 0x00093950, 0x0007A3B1);  // 0007A3AC call 0x00093950
    c.esp = c.esp + 0xCu;  // 0007A3B1 add esp, 0x0C
    W32(c.esi, c.eax);  // 0007A3B4 mov [esi], eax
    // test eax, eax
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0007A3B8 setnz al
    c.esi = Pop(c);  // 0007A3BB pop esi
    return Ret(c, 0x4);  // 0007A3BC ret 0x04
}

// nglMeshSection_FreeBuffers: a mesh section's vertex buffer and index buffer freed
void nglMeshSection_FreeBuffers(X86Context& c) {
    Push(c, c.esi);  // 0007A4C0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0007A4C1 mov esi, [esp+0x08]
    Push(c, 0x4u);  // 0007A4C5 push 0x04
    c.ecx = c.esi + 0x44u;  // 0007A4C7 lea ecx, [esi+0x44]
    CallAt(c, 0x000669A0, 0x0007A4CF);  // 0007A4CA call 0x000669A0
    c.eax = R32(c.esi + 0x38u);  // 0007A4CF mov eax, [esi+0x38]
    // test eax, eax
    if (c.eax != 0) {  // 0007A4D4 jz 0x0007A509
        c.eax = R32(c.esi + 0x34u);  // 0007A4D6 mov eax, [esi+0x34]
        Push(c, c.eax);  // 0007A4D9 push eax
        CallAt(c, 0x003E8000, 0x0007A4DF);  // 0007A4DA call 0x003E8000
        c.ecx = R32(c.esi + 0x34u);  // 0007A4DF mov ecx, [esi+0x34]
        Push(c, c.ecx);  // 0007A4E2 push ecx
        CallAt(c, 0x000939B0, 0x0007A4E8);  // 0007A4E3 call 0x000939B0
        c.edx = R32(c.esi + 0x38u);  // 0007A4E8 mov edx, [esi+0x38]
        Push(c, c.edx);  // 0007A4EB push edx
        CallAt(c, 0x000939B0, 0x0007A4F1);  // 0007A4EC call 0x000939B0
        c.esp = c.esp + 0x8u;  // 0007A4F1 add esp, 0x08
        W32(c.esi + 0x34u, 0x0u);  // 0007A4F4 mov dword ptr [esi+0x34], 0x00
        W32(c.esi + 0x38u, 0x0u);  // 0007A4FB mov dword ptr [esi+0x38], 0x00
        W32(c.esi + 0x3Cu, 0x0u);  // 0007A502 mov dword ptr [esi+0x3C], 0x00
    }
    c.esi = Pop(c);  // 0007A509 pop esi
    return Ret(c);  // 0007A50A ret
}

// nglDump_PrintName: the name at +8 printed to the dump (0x903fe0)
void nglDump_PrintName(X86Context& c) {
    Push(c, c.ecx);  // 0007B970 push ecx
    c.ecx = c.ecx + 0x8u;  // 0007B971 add ecx, 0x08
    Push(c, c.ecx);  // 0007B974 push ecx
    c.ecx = 0x903FE0u;  // 0007B975 mov ecx, 0x903FE0
    CallAt(c, 0x00093C70, 0x0007B97F);  // 0007B97A call 0x00093C70
    return Ret(c);  // 0007B97F ret
}

// NAL_IsAnimType10302: true when the type at +4 is 0x10302
void NAL_IsAnimType10302(X86Context& c) {
    c.edx = R32(c.ecx + 0x4u);  // 0007BC30 mov edx, [ecx+0x04]
    c.eax = 0u;  // 0007BC33 xor eax, eax
    // cmp edx, 0x10302
    SetLow8(c.eax, (c.edx == 0x10302u) ? 1u : 0u);  // 0007BC3B setz al
    return Ret(c);  // 0007BC3E ret
}

// NAL_IsAnimType10301: true when the type at +0x2c is 0x10301
void NAL_IsAnimType10301(X86Context& c) {
    c.edx = R32(c.ecx + 0x2Cu);  // 0007BD70 mov edx, [ecx+0x2C]
    c.eax = 0u;  // 0007BD73 xor eax, eax
    // cmp edx, 0x10301
    SetLow8(c.eax, (c.edx == 0x10301u) ? 1u : 0u);  // 0007BD7B setz al
    return Ret(c);  // 0007BD7E ret
}

// NAL_Packed8_DequantizeThunk: its three arguments passed on to 0x7e140 (ret 0xc)
void NAL_Packed8_DequantizeThunk(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0007EA50 mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0007EA54 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0007EA58 mov edx, [esp+0x04]
    Push(c, c.eax);  // 0007EA5C push eax
    Push(c, c.ecx);  // 0007EA5D push ecx
    Push(c, c.edx);  // 0007EA5E push edx
    CallAt(c, 0x0007E140, 0x0007EA64);  // 0007EA5F call 0x0007E140
    c.esp = c.esp + 0xCu;  // 0007EA64 add esp, 0x0C
    return Ret(c, 0xC);  // 0007EA67 ret 0x0C
}

// NAL_Entropy_SkipStatic6: its six arguments passed on to 0x80010 (ret 0x18)
void NAL_Entropy_SkipStatic6(X86Context& c) {
    c.eax = R32(c.esp + 0x18u);  // 00081EB0 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 00081EB4 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00081EB8 mov edx, [esp+0x10]
    Push(c, c.eax);  // 00081EBC push eax
    c.eax = R32(c.esp + 0x10u);  // 00081EBD mov eax, [esp+0x10]
    Push(c, c.ecx);  // 00081EC1 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 00081EC2 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 00081EC6 push edx
    c.edx = R32(c.esp + 0x10u);  // 00081EC7 mov edx, [esp+0x10]
    Push(c, c.eax);  // 00081ECB push eax
    Push(c, c.ecx);  // 00081ECC push ecx
    Push(c, c.edx);  // 00081ECD push edx
    CallAt(c, 0x00080010, 0x00081ED3);  // 00081ECE call 0x00080010
    c.esp = c.esp + 0x18u;  // 00081ED3 add esp, 0x18
    return Ret(c, 0x18);  // 00081ED6 ret 0x18
}

// NAL_GenericAnim_Layout: an animation's data blocks laid out after its header (aligned offsets from the channel counts)
void NAL_GenericAnim_Layout(X86Context& c) {
    Push(c, c.ebx);  // 00087260 push ebx
    c.ebx = R32(c.ecx + 0x4Cu);  // 00087261 mov ebx, [ecx+0x4C]
    Push(c, c.esi);  // 00087264 push esi
    c.esi = c.ecx + 0x73u;  // 00087265 lea esi, [ecx+0x73]
    c.esi = c.esi & 0xFFFFFFFCu;  // 00087268 and esi, 0xFFFFFFFC
    Push(c, c.edi);  // 0008726B push edi
    c.edi = R32(c.ecx + 0x30u);  // 0008726C mov edi, [ecx+0x30]
    W32(c.ecx + 0x54u, c.esi);  // 0008726F mov [ecx+0x54], esi
    c.eax = R32(c.edi + 0x7Cu);  // 00087272 mov eax, [edi+0x7C]
    c.eax = c.eax + 0x1Fu;  // 00087275 add eax, 0x1F
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00087278 cdq
    c.edx = c.edx & 0x1Fu;  // 00087279 and edx, 0x1F
    c.eax = c.eax + c.edx;  // 0008727C add eax, edx
    c.edx = R32(c.ecx + 0x48u);  // 0008727E mov edx, [ecx+0x48]
    c.eax = uint32_t(int32_t(c.eax) >> 0x5u);  // 00087281 sar eax, 0x05
    c.eax = c.esi + c.eax * 4;  // 00087284 lea eax, [esi+eax*4]
    c.eax = c.eax + c.ebx * 1 - 0x1u;  // 00087287 lea eax, [eax+ebx*1-0x01]
    c.ebx = c.ebx - 1u;  // 0008728B dec ebx
    c.ebx = ~c.ebx;  // 0008728C not ebx
    c.eax = c.eax & c.ebx;  // 0008728E and eax, ebx
    W32(c.ecx + 0x50u, c.eax);  // 00087290 mov [ecx+0x50], eax
    c.eax = c.edx + c.eax * 1 + 0x3u;  // 00087293 lea eax, [edx+eax*1+0x03]
    c.eax = c.eax & 0xFFFFFFFCu;  // 00087297 and eax, 0xFFFFFFFC
    W32(c.ecx + 0x5Cu, c.eax);  // 0008729A mov [ecx+0x5C], eax
    c.edx = R32(c.edi + 0x60u);  // 0008729D mov edx, [edi+0x60]
    c.eax = c.eax + c.edx * 4 + 0x3u;  // 000872A0 lea eax, [eax+edx*4+0x03]
    c.edx = R32(c.ecx + 0x64u);  // 000872A4 mov edx, [ecx+0x64]
    c.eax = c.eax & 0xFFFFFFFCu;  // 000872A7 and eax, 0xFFFFFFFC
    W32(c.ecx + 0x60u, c.eax);  // 000872AA mov [ecx+0x60], eax
    c.eax = c.eax + c.edx * 4 + 0x3u;  // 000872AD lea eax, [eax+edx*4+0x03]
    c.eax = c.eax & 0xFFFFFFFCu;  // 000872B1 and eax, 0xFFFFFFFC
    W32(c.ecx + 0x6Cu, c.eax);  // 000872B4 mov [ecx+0x6C], eax
    c.esi = c.eax + c.edx * 4;  // 000872B7 lea esi, [eax+edx*4]
    c.eax = 0u;  // 000872BA xor eax, eax
    // test edx, edx
    if (int32_t(c.edx) > 0) {  // 000872BE jle 0x000872D5
        do {
            c.edx = R32(c.ecx + 0x6Cu);  // 000872C0 mov edx, [ecx+0x6C]
            c.ebx = R32(c.edx + c.eax * 4);  // 000872C3 mov ebx, [edx+eax*4]
            c.edx = c.edx + c.eax * 4;  // 000872C6 lea edx, [edx+eax*4]
            c.ebx = c.ebx + c.esi;  // 000872C9 add ebx, esi
            W32(c.edx, c.ebx);  // 000872CB mov [edx], ebx
            c.edx = R32(c.ecx + 0x64u);  // 000872CD mov edx, [ecx+0x64]
            c.eax = c.eax + 1u;  // 000872D0 inc eax
            // cmp eax, edx
        } while (int32_t(c.eax) < int32_t(c.edx));  // 000872D3 jl 0x000872C0
    }
    c.edi = Pop(c);  // 000872D5 pop edi
    c.esi = Pop(c);  // 000872D6 pop esi
    c.ebx = Pop(c);  // 000872D7 pop ebx
    return Ret(c);  // 000872D8 ret
}

// NAL_IsKind5: true when the kind at +0x1c is 5
void NAL_IsKind5(X86Context& c) {
    c.edx = R32(c.ecx + 0x1Cu);  // 0008E470 mov edx, [ecx+0x1C]
    c.eax = 0u;  // 0008E473 xor eax, eax
    // cmp edx, 0x05
    SetLow8(c.eax, (c.edx == 0x5u) ? 1u : 0u);  // 0008E478 setz al
    return Ret(c);  // 0008E47B ret
}

// FxConst_CopyWords: N words copied from ecx+4 to the first argument, four at a time and the rest one by one (ret 8)
void FxConst_CopyWords(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000995D0 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 000995D4 push ebx
    Push(c, c.edi);  // 000995D5 push edi
    c.edi = R32(c.esp + 0xCu);  // 000995D6 mov edi, [esp+0x0C]
    c.ebx = 0u;  // 000995DA xor ebx, ebx
    // cmp edi, 0x04
    if (int32_t(c.edi) >= int32_t(0x4u)) {  // 000995DF jl 0x00099615
        Push(c, c.ebp);  // 000995E1 push ebp
        Push(c, c.esi);  // 000995E2 push esi
        c.esi = c.edi - 0x4u;  // 000995E3 lea esi, [edi-0x04]
        c.esi = c.esi >> 0x2u;  // 000995E6 shr esi, 0x02
        c.esi = c.esi + 1u;  // 000995E9 inc esi
        c.edx = c.ecx + 0x8u;  // 000995EA lea edx, [ecx+0x08]
        c.ebx = c.esi * 4;  // 000995ED lea ebx, [esi*4]
        do {
            c.ebp = R32(c.edx - 0x4u);  // 000995F4 mov ebp, [edx-0x04]
            W32(c.eax, c.ebp);  // 000995F7 mov [eax], ebp
            c.ebp = R32(c.edx);  // 000995F9 mov ebp, [edx]
            W32(c.eax + 0x4u, c.ebp);  // 000995FB mov [eax+0x04], ebp
            c.ebp = R32(c.edx + 0x4u);  // 000995FE mov ebp, [edx+0x04]
            W32(c.eax + 0x8u, c.ebp);  // 00099601 mov [eax+0x08], ebp
            c.ebp = R32(c.edx + 0x8u);  // 00099604 mov ebp, [edx+0x08]
            W32(c.eax + 0xCu, c.ebp);  // 00099607 mov [eax+0x0C], ebp
            c.eax = c.eax + 0x10u;  // 0009960A add eax, 0x10
            c.edx = c.edx + 0x10u;  // 0009960D add edx, 0x10
            c.esi = c.esi - 1u;  // 00099610 dec esi
        } while (c.esi != 0);  // 00099611 jnz 0x000995F4
        c.esi = Pop(c);  // 00099613 pop esi
        c.ebp = Pop(c);  // 00099614 pop ebp
    }
    // cmp ebx, edi
    if (int32_t(c.ebx) < int32_t(c.edi)) {  // 00099617 jnl 0x0009962D
        c.ecx = c.ecx + c.ebx * 4 + 0x4u;  // 00099619 lea ecx, [ecx+ebx*4+0x04]
        c.edi = c.edi - c.ebx;  // 0009961D sub edi, ebx
        // nop
        do {
            c.edx = R32(c.ecx);  // 00099620 mov edx, [ecx]
            W32(c.eax, c.edx);  // 00099622 mov [eax], edx
            c.eax = c.eax + 0x4u;  // 00099624 add eax, 0x04
            c.ecx = c.ecx + 0x4u;  // 00099627 add ecx, 0x04
            c.edi = c.edi - 1u;  // 0009962A dec edi
        } while (c.edi != 0);  // 0009962B jnz 0x00099620
    }
    c.edi = Pop(c);  // 0009962D pop edi
    c.ebx = Pop(c);  // 0009962E pop ebx
    return Ret(c, 0x8);  // 0009962F ret 0x08
}

// nglQuadBatch_Draw: the quads batched so far drawn and the batch moved on
void nglQuadBatch_Draw(X86Context& c) {
    c.eax = R32(0x909F2Cu);  // 0009D240 mov eax, [0x00909F2C]
    c.ecx = R32(c.eax * 4 + 0x909F20u);  // 0009D245 mov ecx, [eax*4+0x909F20]
    Push(c, 0x0u);  // 0009D24C push 0x00
    Push(c, 0x18u);  // 0009D24E push 0x18
    Push(c, c.ecx);  // 0009D250 push ecx
    CallAt(c, 0x00078790, 0x0009D256);  // 0009D251 call 0x00078790
    c.edx = R32(0x909F28u);  // 0009D256 mov edx, [0x00909F28]
    c.eax = R32(c.edx);  // 0009D25C mov eax, [edx]
    c.ecx = R32(0x909F38u);  // 0009D25E mov ecx, [0x00909F38]
    c.edx = c.eax + c.ecx * 2;  // 0009D264 lea edx, [eax+ecx*2]
    c.eax = R32(0x909F30u);  // 0009D267 mov eax, [0x00909F30]
    c.esp = c.esp + 0xCu;  // 0009D26C add esp, 0x0C
    c.eax = c.eax + c.eax * 2;  // 0009D26F lea eax, [eax+eax*2]
    Push(c, c.edx);  // 0009D272 push edx
    c.eax = c.eax << 0x1u;  // 0009D273 shl eax, 0x01
    Push(c, c.eax);  // 0009D275 push eax
    Push(c, 0x5u);  // 0009D276 push 0x05
    CallAt(c, 0x003E9990, 0x0009D27D);  // 0009D278 call 0x003E9990
    c.eax = R32(0x909F30u);  // 0009D27D mov eax, [0x00909F30]
    c.edx = R32(0x909F38u);  // 0009D282 mov edx, [0x00909F38]
    c.ecx = c.eax + c.eax * 2;  // 0009D288 lea ecx, [eax+eax*2]
    c.ecx = c.edx + c.ecx * 2;  // 0009D28B lea ecx, [edx+ecx*2]
    c.edx = c.eax + c.eax * 2;  // 0009D28E lea edx, [eax+eax*2]
    W32(0x909F38u, c.ecx);  // 0009D291 mov [0x00909F38], ecx
    c.ecx = R32(0x909F48u);  // 0009D297 mov ecx, [0x00909F48]
    c.ecx = c.ecx + c.eax;  // 0009D29D add ecx, eax
    c.eax = R32(0x909F3Cu);  // 0009D29F mov eax, [0x00909F3C]
    c.edx = c.edx << 0x5u;  // 0009D2A4 shl edx, 0x05
    c.eax = c.eax + c.edx;  // 0009D2A7 add eax, edx
    W32(0x909F3Cu, c.eax);  // 0009D2A9 mov [0x00909F3C], eax
    W32(0x909F48u, c.ecx);  // 0009D2AE mov [0x00909F48], ecx
    c.ecx = R32(0x909F2Cu);  // 0009D2B4 mov ecx, [0x00909F2C]
    c.eax = c.eax - R32(c.ecx * 4 + 0x909F18u);  // 0009D2BA sub eax, [ecx*4+0x909F18]
    c.ecx = c.eax;  // 0009D2C1 mov ecx, eax
    c.eax = 0x2AAAAAABu;  // 0009D2C3 mov eax, 0x2AAAAAAB
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0009D2C8 imul ecx
    c.ecx = R32(0x909F40u);  // 0009D2CA mov ecx, [0x00909F40]
    c.edx = uint32_t(int32_t(c.edx) >> 0x2u);  // 0009D2D0 sar edx, 0x02
    c.eax = c.edx;  // 0009D2D3 mov eax, edx
    c.eax = c.eax >> 0x1Fu;  // 0009D2D5 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0009D2D8 add eax, edx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0009D2DA cdq
    c.edx = c.edx & 0x3u;  // 0009D2DB and edx, 0x03
    c.eax = c.eax + c.edx;  // 0009D2DE add eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 0x2u);  // 0009D2E0 sar eax, 0x02
    // cmp eax, ecx
    if (int32_t(c.eax) > int32_t(c.ecx)) {  // 0009D2E5 jle 0x0009D2EC
        W32(0x909F40u, c.eax);  // 0009D2E7 mov [0x00909F40], eax
    }
    return Ret(c);  // 0009D2EC ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(00013750) { MovieScreen_DeletingDtor(ctx); }
DECOMP_FUNC(00023260) { Forward_000233F0(ctx); }
DECOMP_FUNC(000248F0) { RumbleList_EraseRange(ctx); }
DECOMP_FUNC(00026FC0) { Actor_InitTables(ctx); }
DECOMP_FUNC(00027CF0) { NotetrackPair_Init(ctx); }
DECOMP_FUNC(00027D30) { NotetrackPair_Release(ctx); }
DECOMP_FUNC(00027E60) { Notetrack_Copy(ctx); }
DECOMP_FUNC(000280A0) { PtrArray_Reserve(ctx); }
DECOMP_FUNC(000456C0) { nglMaterialFindTextureOrDefault(ctx); }
DECOMP_FUNC(00046D80) { nglShader_RegisterName(ctx); }
DECOMP_FUNC(000485E0) { nglMaterial_ReleaseTexture(ctx); }
DECOMP_FUNC(000490F0) { cdGlass_LoadTextures(ctx); }
DECOMP_FUNC(00049130) { nglMaterial_ReleaseTwoTextures(ctx); }
DECOMP_FUNC(0004C6E0) { nglMaterial_LoadBaseAndOptional(ctx); }
DECOMP_FUNC(0004C720) { nglMaterial_ReleaseBaseAndOptional(ctx); }
DECOMP_FUNC(0004E710) { nglMaterial_LoadTexture(ctx); }
DECOMP_FUNC(0004EAA0) { nglMaterial_LoadThreeTexturesAndOptional(ctx); }
DECOMP_FUNC(0004EB10) { nglMaterial_ReleaseThreeTexturesAndOptional(ctx); }
DECOMP_FUNC(00052730) { cdWorldBlend_LoadTextures(ctx); }
DECOMP_FUNC(00052780) { cdWorldBlend_ReleaseTextures(ctx); }
DECOMP_FUNC(00055510) { MemStream_IsPastEnd(ctx); }
DECOMP_FUNC(00063080) { nglCallback_Invoke(ctx); }
DECOMP_FUNC(00063090) { nglScene_GetSize(ctx); }
DECOMP_FUNC(000633E0) { nglCreateWhiteTexture(ctx); }
DECOMP_FUNC(00063570) { nglFindTextureAddRef(ctx); }
DECOMP_FUNC(000635A0) { nglLoadTexture(ctx); }
DECOMP_FUNC(000658F0) { nglLoadFont(ctx); }
DECOMP_FUNC(000659F0) { nglReleaseFont(ctx); }
DECOMP_FUNC(00066500) { nglInitFontManager(ctx); }
DECOMP_FUNC(00066760) { nglSkipList_InitHead(ctx); }
DECOMP_FUNC(000668D0) { nglCreateVertexBufferPhysical(ctx); }
DECOMP_FUNC(000669A0) { nglVertexBuffer_Free(ctx); }
DECOMP_FUNC(00066ED0) { nglDynamicVB_BeginFrame(ctx); }
DECOMP_FUNC(00067720) { nglReleaseMeshFile(ctx); }
DECOMP_FUNC(00068190) { nglCreateMeshFromFile(ctx); }
DECOMP_FUNC(00068230) { nglLoadMeshFile(ctx); }
DECOMP_FUNC(0006A410) { nglInitTextureHeader(ctx); }
DECOMP_FUNC(0006A520) { nglTexture_FreeHeaders(ctx); }
DECOMP_FUNC(0006A560) { nglRegisterTexture(ctx); }
DECOMP_FUNC(0006A6C0) { nglUnbindTextures(ctx); }
DECOMP_FUNC(0006AB70) { nglReleaseTextureMemory(ctx); }
DECOMP_FUNC(0006B4F0) { nglLoadDDSTexture(ctx); }
DECOMP_FUNC(00072BA0) { nglInitDepthTextureView(ctx); }
DECOMP_FUNC(00072C00) { nglCreateFogTextures(ctx); }
DECOMP_FUNC(00073340) { nglFreeFogTextures(ctx); }
DECOMP_FUNC(00075460) { nglRenderOpaqueList(ctx); }
DECOMP_FUNC(000754F0) { nglRenderTranslucentList(ctx); }
DECOMP_FUNC(000765C0) { nglSetObjectLightConstants(ctx); }
DECOMP_FUNC(00078890) { nglDrawMeshSection(ctx); }
DECOMP_FUNC(00079010) { nglDrawQuad_Forward(ctx); }
DECOMP_FUNC(0007A3A0) { nglIndexBuffer_Alloc(ctx); }
DECOMP_FUNC(0007A4C0) { nglMeshSection_FreeBuffers(ctx); }
DECOMP_FUNC(0007B970) { nglDump_PrintName(ctx); }
DECOMP_FUNC(0007BC30) { NAL_IsAnimType10302(ctx); }
DECOMP_FUNC(0007BD70) { NAL_IsAnimType10301(ctx); }
DECOMP_FUNC(0007EA50) { NAL_Packed8_DequantizeThunk(ctx); }
DECOMP_FUNC(00081EB0) { NAL_Entropy_SkipStatic6(ctx); }
DECOMP_FUNC(00087260) { NAL_GenericAnim_Layout(ctx); }
DECOMP_FUNC(0008E470) { NAL_IsKind5(ctx); }
DECOMP_FUNC(000995D0) { FxConst_CopyWords(ctx); }
DECOMP_FUNC(0009D240) { nglQuadBatch_Draw(ctx); }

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

// MemContext_AllocOrHeap16: 16 bytes from the memory context of slot eax (0x95f638+0x38) through 0x28c0f0, or from the heap (0x42c50) when there is none or it fails
void MemContext_AllocOrHeap16(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0001B988;  // 0001B963 jz 0x0001B988
    if (int32_t(c.eax) < 0) goto loc_0001B97A;  // 0001B967 jl 0x0001B97A
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_0001B97A;  // 0001B96C jnl 0x0001B97A
    c.ecx = R32(0x95F638u);  // 0001B96E mov ecx, [0x0095F638]
    c.ecx = R32(c.ecx + c.eax * 4 + 0x38u);  // 0001B974 mov ecx, [ecx+eax*4+0x38]
    goto loc_0001B97C;  // 0001B978 jmp 0x0001B97C
loc_0001B97A:
    c.ecx = 0u;  // 0001B97A xor ecx, ecx
loc_0001B97C:
    Push(c, c.esi);  // 0001B97C push esi
    Push(c, 0x10u);  // 0001B97D push 0x10
    CallAt(c, 0x0028C0F0, 0x0001B984);  // 0001B97F call 0x0028C0F0
    if (c.eax != 0) goto loc_0001B993;  // 0001B986 jnz 0x0001B993
loc_0001B988:
    Push(c, c.esi);  // 0001B988 push esi
    Push(c, 0x10u);  // 0001B989 push 0x10
    CallAt(c, 0x00042C50, 0x0001B990);  // 0001B98B call 0x00042C50
    c.esp = c.esp + 0x8u;  // 0001B990 add esp, 0x08
loc_0001B993:
    return Ret(c);  // 0001B993 ret
}

// FXCmdSet_Init: fifteen script strings at ecx emptied, fifteen 0x104-byte entries from +0x3c cleared and +0xf98 zeroed; ecx returned
void FXCmdSet_Init(X86Context& c) {
    Push(c, c.ebx);  // 00023AD0 push ebx
    Push(c, c.esi);  // 00023AD1 push esi
    c.ebx = c.ecx;  // 00023AD2 mov ebx, ecx
    Push(c, c.edi);  // 00023AD4 push edi
    c.esi = c.ebx;  // 00023AD5 mov esi, ebx
    c.edi = 0xFu;  // 00023AD7 mov edi, 0x0F
    c.esp = c.esp;  // 00023ADC lea esp, [esp]
loc_00023AE0:
    Push(c, 0x0u);  // 00023AE0 push 0x00
    c.ecx = c.esi;  // 00023AE2 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x00023AE9);  // 00023AE4 call 0x0011D5D0
    c.esi = c.esi + 0x4u;  // 00023AE9 add esi, 0x04
    c.edi = c.edi - 1u;  // 00023AEC dec edi
    if (c.edi != 0) goto loc_00023AE0;  // 00023AED jnz 0x00023AE0
    c.eax = c.ebx + 0x3Cu;  // 00023AEF lea eax, [ebx+0x3C]
    c.ecx = 0xFu;  // 00023AF2 mov ecx, 0x0F
    goto loc_00023B00;  // 00023AF7 jmp 0x00023B00
loc_00023B00:
    W32(c.eax, 0x0u);  // 00023B00 mov dword ptr [eax], 0x00
    c.eax = c.eax + 0x104u;  // 00023B06 add eax, 0x104
    c.ecx = c.ecx - 1u;  // 00023B0B dec ecx
    if (c.ecx != 0) goto loc_00023B00;  // 00023B0C jnz 0x00023B00
    c.edi = Pop(c);  // 00023B0E pop edi
    c.esi = Pop(c);  // 00023B0F pop esi
    W32(c.ebx + 0xF98u, 0x0u);  // 00023B10 mov dword ptr [ebx+0xF98], 0x00
    c.eax = c.ebx;  // 00023B1A mov eax, ebx
    c.ebx = Pop(c);  // 00023B1C pop ebx
    return Ret(c);  // 00023B1D ret
}

// nglMesh_ReleasePass: the same release pass for a mesh resource (0x8dc4f: reference count +0x44, its sections freed through their vtables, the block at +0x38 released) (ret 0xc)
void nglMesh_ReleasePass(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xAu)));  // 00025710 mov al, byte ptr [ecx+0x0A]
    if ((c.eax & 0xFF) != 0) goto loc_00025726;  // 00025715 jnz 0x00025726
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8u)));  // 00025717 mov al, byte ptr [ecx+0x08]
    if ((c.eax & 0xFF) != 0) goto loc_00025726;  // 0002571C jnz 0x00025726
    c.eax = 0x1u;  // 0002571E mov eax, 0x01
    return Ret(c, 0xC);  // 00025723 ret 0x0C
loc_00025726:
    W8(c.ecx + 0xAu, uint8_t(0x0u));  // 00025726 mov byte ptr [ecx+0x0A], 0x00
    W32(c.esp + 0x8u, 0x2u);  // 0002572A mov dword ptr [esp+0x08], 0x02
    goto loc_0008DC40;  // 00025732 jmp 0x0008DC40
loc_0008DC40:
    Push(c, c.edi);  // 0008DC40 push edi
    c.edi = R32(c.esp + 0x8u);  // 0008DC41 mov edi, [esp+0x08]
    if (c.edi == 0) {  // 0008DC47 jnz 0x0008DC4F
        c.eax = 0u;  // 0008DC49 xor eax, eax
        c.edi = Pop(c);  // 0008DC4B pop edi
        return Ret(c, 0xC);  // 0008DC4C ret 0x0C
    }
    c.eax = R32(c.esp + 0xCu);  // 0008DC4F mov eax, [esp+0x0C]
    ua = c.eax;
    Push(c, c.esi);  // 0008DC55 push esi
    if (ua == 0) {  // 0008DC56 jnz 0x0008DC65
        c.esi = R32(c.edi + 0x44u);  // 0008DC58 mov esi, [edi+0x44]
        c.esi = c.esi - 1u;  // 0008DC5B dec esi
        c.eax = c.esi;  // 0008DC5C mov eax, esi
        ua = c.eax;
        W32(c.edi + 0x44u, c.esi);  // 0008DC60 mov [edi+0x44], esi
        if (int32_t(ua) > 0) goto loc_0008DCA4;  // 0008DC63 jnle 0x0008DCA4
    }
    c.eax = R32(c.ecx);  // 0008DC65 mov eax, [ecx]
    Push(c, c.edi);  // 0008DC67 push edi
    CallAt(c, R32(c.eax + 0x10u), 0x0008DC6B);  // 0008DC68 call [eax+0x10]
    c.esi = R32(c.edi + 0x34u);  // 0008DC6B mov esi, [edi+0x34]
    if (c.esi == 0) goto loc_0008DC8C;  // 0008DC70 jz 0x0008DC8C
loc_0008DC72:
    c.edx = R32(c.esi);  // 0008DC72 mov edx, [esi]
    c.ecx = c.esi;  // 0008DC74 mov ecx, esi
    CallAt(c, R32(c.edx + 0x8u), 0x0008DC79);  // 0008DC76 call [edx+0x08]
    c.ecx = R32(0x909830u);  // 0008DC79 mov ecx, [0x00909830]
    c.eax = R32(c.ecx);  // 0008DC7F mov eax, [ecx]
    Push(c, c.esi);  // 0008DC81 push esi
    CallAt(c, R32(c.eax + 0x10u), 0x0008DC85);  // 0008DC82 call [eax+0x10]
    c.esi = R32(c.esi + 0x4u);  // 0008DC85 mov esi, [esi+0x04]
    if (c.esi != 0) goto loc_0008DC72;  // 0008DC8A jnz 0x0008DC72
loc_0008DC8C:
    if ((uint32_t(R8(c.edi + 0x4u)) & 0x4u) == 0) {  // 0008DC90 jnz 0x0008DC9E
        c.ecx = c.edi + 0x38u;  // 0008DC92 lea ecx, [edi+0x38]
        Push(c, c.ecx);  // 0008DC95 push ecx
        CallAt(c, 0x00093B90, 0x0008DC9B);  // 0008DC96 call 0x00093B90
        c.esp = c.esp + 0x4u;  // 0008DC9B add esp, 0x04
    }
    W32(c.edi + 0x4u, R32(c.edi + 0x4u) & 0xFFFFFFF7u);  // 0008DC9E and dword ptr [edi+0x04], 0xFFFFFFF7
    c.eax = 0u;  // 0008DCA2 xor eax, eax
loc_0008DCA4:
    c.esi = Pop(c);  // 0008DCA4 pop esi
    c.edi = Pop(c);  // 0008DCA5 pop edi
    return Ret(c, 0xC);  // 0008DCA6 ret 0x0C
}

// AnimResource_ReleasePass: the same release pass for an animation resource (0x8e270: reference count +0x48, its vtable release, the block at +0x50 released) (ret 0xc)
void AnimResource_ReleasePass(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xAu)));  // 00025850 mov al, byte ptr [ecx+0x0A]
    if ((c.eax & 0xFF) != 0) goto loc_00025866;  // 00025855 jnz 0x00025866
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8u)));  // 00025857 mov al, byte ptr [ecx+0x08]
    if ((c.eax & 0xFF) != 0) goto loc_00025866;  // 0002585C jnz 0x00025866
    c.eax = 0x1u;  // 0002585E mov eax, 0x01
    return Ret(c, 0xC);  // 00025863 ret 0x0C
loc_00025866:
    W8(c.ecx + 0xAu, uint8_t(0x0u));  // 00025866 mov byte ptr [ecx+0x0A], 0x00
    W32(c.esp + 0x8u, 0x2u);  // 0002586A mov dword ptr [esp+0x08], 0x02
    goto loc_0008E270;  // 00025872 jmp 0x0008E270
loc_0008E270:
    Push(c, c.esi);  // 0008E270 push esi
    c.esi = R32(c.esp + 0x8u);  // 0008E271 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_0008E2AC;  // 0008E277 jz 0x0008E2AC
    c.eax = R32(c.esp + 0xCu);  // 0008E279 mov eax, [esp+0x0C]
    if (c.eax == 0) {  // 0008E27F jnz 0x0008E28C
        c.eax = R32(c.esi + 0x48u);  // 0008E281 mov eax, [esi+0x48]
        c.eax = c.eax - 1u;  // 0008E284 dec eax
        ua = c.eax;
        W32(c.esi + 0x48u, c.eax);  // 0008E287 mov [esi+0x48], eax
        if (int32_t(ua) > 0) goto loc_0008E2AE;  // 0008E28A jnle 0x0008E2AE
    }
    c.eax = R32(c.ecx);  // 0008E28C mov eax, [ecx]
    Push(c, c.esi);  // 0008E28E push esi
    CallAt(c, R32(c.eax + 0x10u), 0x0008E292);  // 0008E28F call [eax+0x10]
    c.edx = R32(c.esi);  // 0008E292 mov edx, [esi]
    c.ecx = c.esi;  // 0008E294 mov ecx, esi
    CallAt(c, R32(c.edx + 0xCu), 0x0008E299);  // 0008E296 call [edx+0x0C]
    c.ecx = R32(c.esi + 0x50u);  // 0008E299 mov ecx, [esi+0x50]
    ua = c.ecx;
    c.eax = c.esi + 0x50u;  // 0008E29E lea eax, [esi+0x50]
    if (ua == 0) goto loc_0008E2AC;  // 0008E2A1 jz 0x0008E2AC
    Push(c, c.eax);  // 0008E2A3 push eax
    CallAt(c, 0x00093B90, 0x0008E2A9);  // 0008E2A4 call 0x00093B90
    c.esp = c.esp + 0x4u;  // 0008E2A9 add esp, 0x04
loc_0008E2AC:
    c.eax = 0u;  // 0008E2AC xor eax, eax
loc_0008E2AE:
    c.esi = Pop(c);  // 0008E2AE pop esi
    return Ret(c, 0xC);  // 0008E2AF ret 0x0C
}

// Entity_IsAheadOfPlayer: whether the entity of a handle (index &0xfff in the table 0x97a968, its serial >>12 checked) is in front: the actor's +0x244 / +0x2a4 progress compared with the player's (0x98540c, +0x7c4 / +0x780)
void Entity_IsAheadOfPlayer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 0002BDC0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0002BDC4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0002BDC6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 0002BDD0 push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0002BE16;  // 0002BDD1 jnl 0x0002BE16
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 0002BDD3 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0002BDDA shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_0002BE16;  // 0002BDDF jnz 0x0002BE16
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0002BDE1 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0002BE16;  // 0002BDEA jz 0x0002BE16
    c.ecx = R32(c.eax + 0x244u);  // 0002BDEC mov ecx, [eax+0x244]
    if (c.ecx != 0) {  // 0002BDF4 jz 0x0002BE0B
        c.esi = R32(c.edx + 0x7C4u);  // 0002BDF6 mov esi, [edx+0x7C4]
        c.ecx = R32(0x98540Cu);  // 0002BDFC mov ecx, [0x0098540C]
        c.eax = 0u;  // 0002BE02 xor eax, eax
        SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.esi)) ? 1u : 0u);  // 0002BE06 setl al
        c.esi = Pop(c);  // 0002BE09 pop esi
        return Ret(c);  // 0002BE0A ret
    }
    c.ecx = R32(c.eax + 0x2A4u);  // 0002BE0B mov ecx, [eax+0x2A4]
    if ((((c.ecx >> 8) & 0xFF) & 0x40u) == 0) goto loc_0002BE1A;  // 0002BE14 jz 0x0002BE1A
loc_0002BE16:
    c.eax = 0u;  // 0002BE16 xor eax, eax
    c.esi = Pop(c);  // 0002BE18 pop esi
    return Ret(c);  // 0002BE19 ret
loc_0002BE1A:
    c.esi = R32(c.eax + 0x414u);  // 0002BE1A mov esi, [eax+0x414]
    c.edx = R32(c.edx + 0x780u);  // 0002BE20 mov edx, [edx+0x780]
    c.ecx = 0u;  // 0002BE26 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edx) > int32_t(c.esi)) ? 1u : 0u);  // 0002BE2A setnle cl
    c.esi = Pop(c);  // 0002BE2D pop esi
    c.eax = c.ecx;  // 0002BE2E mov eax, ecx
    return Ret(c);  // 0002BE30 ret
}

// nglMaterialFindTexture: the texture of a name (0x63570, which adds a reference), 0 for a null name
void nglMaterialFindTexture(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000456A0 mov eax, [esp+0x04]
    if (R32(c.eax) != 0x0u) {  // 000456A7 jz 0x000456B2
        W32(c.esp + 0x4u, c.eax);  // 000456A9 mov [esp+0x04], eax
        return Jump(c, 0x00063570);  // 000456AD jmp 0x00063570
    }
    c.eax = 0u;  // 000456B2 xor eax, eax
    return Ret(c);  // 000456B4 ret
}

// nglResourceManager_Find: 0 when the manager's list (+8) is empty, else the lookup of the argument in the list at +4 (0x64080) (ret 4)
void nglResourceManager_Find(X86Context& c) {
    goto loc_000666F0;
loc_00064080:
    c.eax = R32(c.ecx + 0x8u);  // 00064080 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x8u;  // 00064083 sub esp, 0x08
    if (c.eax != 0) return Jump(c, 0x00064090);  // 00064088 jnz 0x00064090
    c.esp = c.esp + 0x8u;  // 0006408A add esp, 0x08
    return Ret(c, 0x4);  // 0006408D ret 0x04
loc_000666F0:
    c.ecx = c.ecx + 0x4u;  // 000666F0 add ecx, 0x04
    goto loc_00064080;  // 000666F3 jmp 0x00064080
}

// nglMeshBuilder_End: for each section of the mesh being built (0x902920), its index buffer allocated, filled from the indices and rebased by the section's first vertex
void nglMeshBuilder_End(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x902920u);  // 00067250 mov eax, [0x00902920]
    c.ecx = R32(c.eax + 0x4u);  // 00067255 mov ecx, [eax+0x04]
    c.esp = c.esp - 0x10u;  // 00067258 sub esp, 0x10
    if ((c.ecx & 0x40000u) != 0) goto loc_0006732A;  // 00067261 jnz 0x0006732A
    c.edx = R32(c.eax + 0xCu);  // 00067267 mov edx, [eax+0x0C]
    c.edx = R32(c.edx + 0x4u);  // 0006726A mov edx, [edx+0x04]
    c.edx = R32(c.edx + 0x30u);  // 0006726D mov edx, [edx+0x30]
    c.ecx = c.eax + 0xCu;  // 00067270 lea ecx, [eax+0x0C]
    W32(c.esp + 0x8u, c.edx);  // 00067273 mov [esp+0x08], edx
    c.edx = c.eax + 0x8u;  // 00067277 lea edx, [eax+0x08]
    Push(c, c.esi);  // 0006727A push esi
    ua = R32(c.edx); ub = 0x0u;
    W32(c.esp + 0x8u, c.ecx);  // 0006727E mov [esp+0x08], ecx
    W32(c.esp + 0x4u, 0x0u);  // 00067282 mov dword ptr [esp+0x04], 0x00
    W32(c.esp + 0x10u, c.edx);  // 0006728A mov [esp+0x10], edx
    if (ua <= ub) goto loc_00067329;  // 0006728E jbe 0x00067329
    Push(c, c.ebx);  // 00067294 push ebx
    Push(c, c.ebp);  // 00067295 push ebp
    Push(c, c.edi);  // 00067296 push edi
    goto loc_000672A0;  // 00067297 jmp 0x000672A0
loc_00067299:
    c.ecx = R32(c.esp + 0x14u);  // 00067299 mov ecx, [esp+0x14]
    c.ecx = c.ecx;  // 0006729D lea ecx, [ecx]
loc_000672A0:
    c.eax = R32(c.ecx);  // 000672A0 mov eax, [ecx]
    c.ecx = R32(c.esp + 0x10u);  // 000672A2 mov ecx, [esp+0x10]
    c.ebx = R32(c.eax + c.ecx * 8 + 0x4u);  // 000672A6 mov ebx, [eax+ecx*8+0x04]
    c.edi = R32(c.ebx + 0x2Cu);  // 000672AA mov edi, [ebx+0x2C]
    c.ebp = R32(c.ebx + 0x30u);  // 000672AD mov ebp, [ebx+0x30]
    c.esi = c.ebx + 0x30u;  // 000672B0 lea esi, [ebx+0x30]
    c.edi = c.edi << 1u;  // 000672B3 shl edi, 0x01
    Push(c, c.edi);  // 000672B5 push edi
    c.ecx = c.esi;  // 000672B6 mov ecx, esi
    CallAt(c, 0x0007A3A0, 0x000672BD);  // 000672B8 call 0x0007A3A0
    Push(c, 0x0u);  // 000672BD push 0x00
    Push(c, 0x0u);  // 000672BF push 0x00
    c.ecx = c.esi;  // 000672C1 mov ecx, esi
    CallAt(c, 0x0007A400, 0x000672C8);  // 000672C3 call 0x0007A400
    Push(c, 0x0u);  // 000672C8 push 0x00
    Push(c, c.edi);  // 000672CA push edi
    Push(c, c.ebp);  // 000672CB push ebp
    c.ecx = c.esi;  // 000672CC mov ecx, esi
    CallAt(c, 0x0007A420, 0x000672D3);  // 000672CE call 0x0007A420
    c.ecx = c.esi;  // 000672D3 mov ecx, esi
    CallAt(c, 0x0007A410, 0x000672DA);  // 000672D5 call 0x0007A410
    Push(c, 0x0u);  // 000672DA push 0x00
    Push(c, 0x0u);  // 000672DC push 0x00
    c.ecx = c.esi;  // 000672DE mov ecx, esi
    CallAt(c, 0x0007A400, 0x000672E5);  // 000672E0 call 0x0007A400
    c.edx = R32(c.ebx + 0x2Cu);  // 000672E5 mov edx, [ebx+0x2C]
    c.ecx = 0u;  // 000672E8 xor ecx, ecx
    if (int32_t(c.edx) == 0) goto loc_00067303;  // 000672EC jbe 0x00067303
    c.edi = c.edi;  // 000672EE mov edi, edi
loc_000672F0:
    c.edx = R32(c.esp + 0x18u);  // 000672F0 mov edx, [esp+0x18]
    SetLow16(c.edx, uint32_t(R16(c.edx)));  // 000672F4 mov dx, word ptr [edx]
    W16(c.eax + c.ecx * 2, uint16_t(uint32_t(R16(c.eax + c.ecx * 2)) - (c.edx & 0xFFFF)));  // 000672F7 sub word ptr [eax+ecx*2], dx
    c.edx = R32(c.ebx + 0x2Cu);  // 000672FB mov edx, [ebx+0x2C]
    c.ecx = c.ecx + 1u;  // 000672FE inc ecx
    if (c.ecx < c.edx) goto loc_000672F0;  // 00067301 jb 0x000672F0
loc_00067303:
    c.ecx = c.esi;  // 00067303 mov ecx, esi
    CallAt(c, 0x0007A410, 0x0006730A);  // 00067305 call 0x0007A410
    c.eax = R32(c.esp + 0x10u);  // 0006730A mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x1Cu);  // 0006730E mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx);  // 00067312 mov edx, [ecx]
    c.eax = c.eax + 1u;  // 00067314 inc eax
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x10u, c.eax);  // 00067317 mov [esp+0x10], eax
    if (ua < ub) goto loc_00067299;  // 0006731B jb 0x00067299
    c.eax = R32(0x902920u);  // 00067321 mov eax, [0x00902920]
    c.edi = Pop(c);  // 00067326 pop edi
    c.ebp = Pop(c);  // 00067327 pop ebp
    c.ebx = Pop(c);  // 00067328 pop ebx
loc_00067329:
    c.esi = Pop(c);  // 00067329 pop esi
loc_0006732A:
    c.esp = c.esp + 0x10u;  // 0006732A add esp, 0x10
    return Ret(c);  // 0006732D ret
}

// nglRelocateMesh: a mesh loaded at a new address: its pointers (+0x14, +0x1c, +0xc and the tables they hold) moved by the difference of the two addresses, each section relocated (0x7a450)
void nglRelocateMesh(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x8u);  // 000677B0 mov edx, [esp+0x08]
    Push(c, c.ebx);  // 000677B4 push ebx
    Push(c, c.ebp);  // 000677B5 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 000677B6 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 000677BA push esi
    c.esi = R32(c.esp + 0x18u);  // 000677BB mov esi, [esp+0x18]
    c.eax = R32(c.esi + 0x14u);  // 000677BF mov eax, [esi+0x14]
    c.ebx = c.ebp;  // 000677C2 mov ebx, ebp
    c.ebx = c.ebx - c.edx;  // 000677C4 sub ebx, edx
    ua = c.eax;
    Push(c, c.edi);  // 000677C8 push edi
    if (ua != 0) {  // 000677C9 jz 0x000677D0
        c.eax = c.eax + c.ebx;  // 000677CB add eax, ebx
        W32(c.esi + 0x14u, c.eax);  // 000677CD mov [esi+0x14], eax
    }
    c.eax = R32(c.esi + 0x1Cu);  // 000677D0 mov eax, [esi+0x1C]
    if (c.eax != 0) {  // 000677D5 jz 0x000677DC
        c.eax = c.eax + c.ebx;  // 000677D7 add eax, ebx
        W32(c.esi + 0x1Cu, c.eax);  // 000677D9 mov [esi+0x1C], eax
    }
    c.eax = R32(c.esi + 0xCu);  // 000677DC mov eax, [esi+0x0C]
    if (c.eax != 0) {  // 000677E1 jz 0x000677E8
        c.eax = c.eax + c.ebx;  // 000677E3 add eax, ebx
        W32(c.esi + 0xCu, c.eax);  // 000677E5 mov [esi+0x0C], eax
    }
    c.eax = R32(c.esi + 0x18u);  // 000677E8 mov eax, [esi+0x18]
    c.ecx = 0u;  // 000677EB xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_0006780A;  // 000677EF jbe 0x0006780A
loc_000677F1:
    c.eax = R32(c.esi + 0x1Cu);  // 000677F1 mov eax, [esi+0x1C]
    c.edx = R32(c.eax + c.ecx * 8);  // 000677F4 mov edx, [eax+ecx*8]
    ua = c.edx;
    c.eax = c.eax + c.ecx * 8;  // 000677F9 lea eax, [eax+ecx*8]
    if (ua != 0) {  // 000677FC jz 0x00067802
        c.edx = c.edx + c.ebx;  // 000677FE add edx, ebx
        W32(c.eax, c.edx);  // 00067800 mov [eax], edx
    }
    c.eax = R32(c.esi + 0x18u);  // 00067802 mov eax, [esi+0x18]
    c.ecx = c.ecx + 1u;  // 00067805 inc ecx
    if (c.ecx < c.eax) goto loc_000677F1;  // 00067808 jb 0x000677F1
loc_0006780A:
    c.eax = R32(c.esi + 0x8u);  // 0006780A mov eax, [esi+0x08]
    c.edi = 0u;  // 0006780D xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00067842;  // 00067811 jbe 0x00067842
loc_00067813:
    c.ecx = R32(c.esi + 0xCu);  // 00067813 mov ecx, [esi+0x0C]
    c.eax = c.ecx + c.edi * 8 + 0x4u;  // 00067816 lea eax, [ecx+edi*8+0x04]
    c.ecx = R32(c.eax);  // 0006781A mov ecx, [eax]
    if (c.ecx != 0) {  // 0006781E jz 0x00067824
        c.ecx = c.ecx + c.ebx;  // 00067820 add ecx, ebx
        W32(c.eax, c.ecx);  // 00067822 mov [eax], ecx
    }
    c.edx = R32(c.esi + 0xCu);  // 00067824 mov edx, [esi+0x0C]
    c.eax = R32(c.edx + c.edi * 8 + 0x4u);  // 00067827 mov eax, [edx+edi*8+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 0006782B mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0006782F push eax
    Push(c, c.ecx);  // 00067830 push ecx
    Push(c, c.ebp);  // 00067831 push ebp
    CallAt(c, 0x0007A450, 0x00067837);  // 00067832 call 0x0007A450
    c.eax = R32(c.esi + 0x8u);  // 00067837 mov eax, [esi+0x08]
    c.esp = c.esp + 0xCu;  // 0006783A add esp, 0x0C
    c.edi = c.edi + 1u;  // 0006783D inc edi
    if (c.edi < c.eax) goto loc_00067813;  // 00067840 jb 0x00067813
loc_00067842:
    c.edi = Pop(c);  // 00067842 pop edi
    c.esi = Pop(c);  // 00067843 pop esi
    c.ebp = Pop(c);  // 00067844 pop ebp
    c.ebx = Pop(c);  // 00067845 pop ebx
    return Ret(c);  // 00067846 ret
}

// nglInitMeshManagers: the three resource lists (0x902a84, 0x902a80, 0x902a88; vtables 0x7bdf84, 0x7bdfd0, 0x7be01c) and the fourth (0x903d40) made, and the two shader caches (0x902ad4, 0x902ac0) set up
void nglInitMeshManagers(X86Context& c) {
    Push(c, c.ebx);  // 00067880 push ebx
    Push(c, c.esi);  // 00067881 push esi
    c.ebx = 0u;  // 00067882 xor ebx, ebx
    Push(c, c.ebx);  // 00067884 push ebx
    Push(c, 0x4u);  // 00067885 push 0x04
    Push(c, 0x14u);  // 00067887 push 0x14
    W8(0x902980u, uint8_t((c.ebx & 0xFF)));  // 00067889 mov byte ptr [0x00902980], bl
    CallAt(c, 0x00093950, 0x00067894);  // 0006788F call 0x00093950
    c.esi = c.eax;  // 00067894 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00067896 add esp, 0x0C
    if (c.esi != c.ebx) {  // 0006789B jz 0x000678BD
        W32(c.esi, 0x7BDF84u);  // 0006789D mov dword ptr [esi], 0x7BDF84
        CallAt(c, 0x001EFCC0, 0x000678A8);  // 000678A3 call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 000678A8 mov [esi+0x04], eax
        W32(c.esi + 0x8u, 0x7u);  // 000678AB mov dword ptr [esi+0x08], 0x07
        W32(c.esi + 0xCu, c.ebx);  // 000678B2 mov [esi+0x0C], ebx
        W32(0x902A84u, c.esi);  // 000678B5 mov [0x00902A84], esi
        goto loc_000678C3;  // 000678BB jmp 0x000678C3
    }
    W32(0x902A84u, c.ebx);  // 000678BD mov [0x00902A84], ebx
loc_000678C3:
    Push(c, c.ebx);  // 000678C3 push ebx
    Push(c, 0x4u);  // 000678C4 push 0x04
    Push(c, 0x14u);  // 000678C6 push 0x14
    CallAt(c, 0x00093950, 0x000678CD);  // 000678C8 call 0x00093950
    c.esi = c.eax;  // 000678CD mov esi, eax
    c.esp = c.esp + 0xCu;  // 000678CF add esp, 0x0C
    if (c.esi != c.ebx) {  // 000678D4 jz 0x000678F6
        W32(c.esi, 0x7BDFD0u);  // 000678D6 mov dword ptr [esi], 0x7BDFD0
        CallAt(c, 0x001EFCC0, 0x000678E1);  // 000678DC call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 000678E1 mov [esi+0x04], eax
        W32(c.esi + 0x8u, 0x7u);  // 000678E4 mov dword ptr [esi+0x08], 0x07
        W32(c.esi + 0xCu, c.ebx);  // 000678EB mov [esi+0x0C], ebx
        W32(0x902A80u, c.esi);  // 000678EE mov [0x00902A80], esi
        goto loc_000678FC;  // 000678F4 jmp 0x000678FC
    }
    W32(0x902A80u, c.ebx);  // 000678F6 mov [0x00902A80], ebx
loc_000678FC:
    Push(c, c.ebx);  // 000678FC push ebx
    Push(c, 0x4u);  // 000678FD push 0x04
    Push(c, 0x14u);  // 000678FF push 0x14
    CallAt(c, 0x00093950, 0x00067906);  // 00067901 call 0x00093950
    c.esi = c.eax;  // 00067906 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00067908 add esp, 0x0C
    if (c.esi != c.ebx) {  // 0006790D jz 0x0006792F
        W32(c.esi, 0x7BE01Cu);  // 0006790F mov dword ptr [esi], 0x7BE01C
        CallAt(c, 0x001EFCC0, 0x0006791A);  // 00067915 call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 0006791A mov [esi+0x04], eax
        W32(c.esi + 0x8u, 0x7u);  // 0006791D mov dword ptr [esi+0x08], 0x07
        W32(c.esi + 0xCu, c.ebx);  // 00067924 mov [esi+0x0C], ebx
        W32(0x902A88u, c.esi);  // 00067927 mov [0x00902A88], esi
        goto loc_00067935;  // 0006792D jmp 0x00067935
    }
    W32(0x902A88u, c.ebx);  // 0006792F mov [0x00902A88], ebx
loc_00067935:
    c.ecx = 0x902AD4u;  // 00067935 mov ecx, 0x902AD4
    CallAt(c, 0x00094070, 0x0006793F);  // 0006793A call 0x00094070
    c.ecx = 0x902AC0u;  // 0006793F mov ecx, 0x902AC0
    CallAt(c, 0x00094070, 0x00067949);  // 00067944 call 0x00094070
    c.esi = Pop(c);  // 00067949 pop esi
    c.ebx = Pop(c);  // 0006794A pop ebx
    goto loc_0007ACF0;  // 0006794B jmp 0x0007ACF0
loc_0007ACF0:
    Push(c, c.esi);  // 0007ACF0 push esi
    Push(c, 0x0u);  // 0007ACF1 push 0x00
    Push(c, 0x4u);  // 0007ACF3 push 0x04
    Push(c, 0x14u);  // 0007ACF5 push 0x14
    CallAt(c, 0x00093950, 0x0007ACFC);  // 0007ACF7 call 0x00093950
    c.esi = c.eax;  // 0007ACFC mov esi, eax
    c.esp = c.esp + 0xCu;  // 0007ACFE add esp, 0x0C
    if (c.esi != 0) {  // 0007AD03 jz 0x0007AD29
        W32(c.esi, 0x7C1284u);  // 0007AD05 mov dword ptr [esi], 0x7C1284
        CallAt(c, 0x001EFCC0, 0x0007AD10);  // 0007AD0B call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 0007AD10 mov [esi+0x04], eax
        W32(c.esi + 0x8u, 0x7u);  // 0007AD13 mov dword ptr [esi+0x08], 0x07
        W32(c.esi + 0xCu, 0x0u);  // 0007AD1A mov dword ptr [esi+0x0C], 0x00
        W32(0x903D40u, c.esi);  // 0007AD21 mov [0x00903D40], esi
        c.esi = Pop(c);  // 0007AD27 pop esi
        return Ret(c);  // 0007AD28 ret
    }
    W32(0x903D40u, 0x0u);  // 0007AD29 mov dword ptr [0x00903D40], 0x00
    c.esi = Pop(c);  // 0007AD33 pop esi
    return Ret(c);  // 0007AD34 ret
}

// nglSetTextureAddressMode: a texture stage's address and filter mode set from the mode argument: the stage's three words in the state block 0x3f5c74 and its dirty bit in 0x3f8320, the mode kept at ecx+0x20+stage*4 (ret 0xc)
void nglSetTextureAddressMode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 0006AD00 mov al, byte ptr [esp+0x08]
    Push(c, c.ebx);  // 0006AD04 push ebx
    Push(c, c.ebp);  // 0006AD05 push ebp
    c.ebx = 0x2u;  // 0006AD06 mov ebx, 0x02
    ua = (c.ebx & 0xFF); ub = (c.eax & 0xFF);
    Push(c, c.esi);  // 0006AD0D push esi
    c.edx = c.ecx;  // 0006AD0E mov edx, ecx
    c.ecx = R32(c.esp + 0x10u);  // 0006AD10 mov ecx, [esp+0x10]
    Push(c, c.edi);  // 0006AD14 push edi
    if ((ua & ub) != 0) {  // 0006AD15 jz 0x0006AD5A
        if (R32(c.edx + c.ecx * 4 + 0x20u) == c.ebx) goto loc_0006AE43;  // 0006AD1B jz 0x0006AE43
        c.ebp = R32(0x3F8320u);  // 0006AD21 mov ebp, [0x003F8320]
        c.esi = 0x1u;  // 0006AD27 mov esi, 0x01
        c.edi = c.esi;  // 0006AD2C mov edi, esi
        c.edi = c.edi << (c.ecx & 31);  // 0006AD2E shl edi, cl
        c.eax = c.ecx;  // 0006AD30 mov eax, ecx
        c.eax = c.eax << 7u;  // 0006AD32 shl eax, 0x07
        W32(c.eax + 0x3F5C74u, c.ebx);  // 0006AD35 mov [eax+0x3F5C74], ebx
        c.ebp = c.ebp | c.edi;  // 0006AD3B or ebp, edi
        W32(c.eax + 0x3F5C78u, c.ebx);  // 0006AD3D mov [eax+0x3F5C78], ebx
        c.edi = Pop(c);  // 0006AD43 pop edi
        W32(c.eax + 0x3F5C7Cu, c.esi);  // 0006AD44 mov [eax+0x3F5C7C], esi
        c.esi = Pop(c);  // 0006AD4A pop esi
        W32(0x3F8320u, c.ebp);  // 0006AD4B mov [0x003F8320], ebp
        c.ebp = Pop(c);  // 0006AD51 pop ebp
        W32(c.edx + c.ecx * 4 + 0x20u, c.ebx);  // 0006AD52 mov [edx+ecx*4+0x20], ebx
        c.ebx = Pop(c);  // 0006AD56 pop ebx
        return Ret(c, 0xC);  // 0006AD57 ret 0x0C
    }
    if (((c.eax & 0xFF) & 0x4u) != 0) {  // 0006AD5C jz 0x0006ADA6
        c.eax = R32(c.edx + c.ecx * 4 + 0x20u);  // 0006AD5E mov eax, [edx+ecx*4+0x20]
        c.esi = 0x4u;  // 0006AD62 mov esi, 0x04
        if (c.eax == c.esi) goto loc_0006AE43;  // 0006AD69 jz 0x0006AE43
        c.ebp = R32(0x3F8320u);  // 0006AD6F mov ebp, [0x003F8320]
        c.edi = 0x1u;  // 0006AD75 mov edi, 0x01
        c.edi = c.edi << (c.ecx & 31);  // 0006AD7A shl edi, cl
        c.eax = c.ecx;  // 0006AD7C mov eax, ecx
        c.eax = c.eax << 7u;  // 0006AD7E shl eax, 0x07
        W32(c.eax + 0x3F5C74u, c.ebx);  // 0006AD81 mov [eax+0x3F5C74], ebx
        c.ebp = c.ebp | c.edi;  // 0006AD87 or ebp, edi
        W32(c.eax + 0x3F5C78u, c.ebx);  // 0006AD89 mov [eax+0x3F5C78], ebx
        c.edi = Pop(c);  // 0006AD8F pop edi
        W32(0x3F8320u, c.ebp);  // 0006AD90 mov [0x003F8320], ebp
        W32(c.eax + 0x3F5C7Cu, c.ebx);  // 0006AD96 mov [eax+0x3F5C7C], ebx
        W32(c.edx + c.ecx * 4 + 0x20u, c.esi);  // 0006AD9C mov [edx+ecx*4+0x20], esi
        c.esi = Pop(c);  // 0006ADA0 pop esi
        c.ebp = Pop(c);  // 0006ADA1 pop ebp
        c.ebx = Pop(c);  // 0006ADA2 pop ebx
        return Ret(c, 0xC);  // 0006ADA3 ret 0x0C
    }
    ua = (c.eax & 0xFF); ub = 0x8u;
    c.eax = R32(c.edx + c.ecx * 4 + 0x20u);  // 0006ADA8 mov eax, [edx+ecx*4+0x20]
    c.esi = 0x1u;  // 0006ADAC mov esi, 0x01
    if ((ua & ub) != 0) {  // 0006ADB1 jz 0x0006AE12
        if (c.eax != 0x8u) {  // 0006ADB6 jz 0x0006ADEE
            c.ebp = R32(0x3F8320u);  // 0006ADB8 mov ebp, [0x003F8320]
            c.eax = c.ecx;  // 0006ADBE mov eax, ecx
            c.eax = c.eax << 7u;  // 0006ADC0 shl eax, 0x07
            c.edi = 0x3u;  // 0006ADC3 mov edi, 0x03
            W32(c.eax + 0x3F5C74u, c.edi);  // 0006ADC8 mov [eax+0x3F5C74], edi
            W32(c.eax + 0x3F5C78u, c.edi);  // 0006ADCE mov [eax+0x3F5C78], edi
            c.edi = c.esi;  // 0006ADD4 mov edi, esi
            c.edi = c.edi << (c.ecx & 31);  // 0006ADD6 shl edi, cl
            W32(c.eax + 0x3F5C7Cu, c.ebx);  // 0006ADD8 mov [eax+0x3F5C7C], ebx
            c.ebp = c.ebp | c.edi;  // 0006ADDE or ebp, edi
            W32(0x3F8320u, c.ebp);  // 0006ADE0 mov [0x003F8320], ebp
            W32(c.edx + c.ecx * 4 + 0x20u, 0x8u);  // 0006ADE6 mov dword ptr [edx+ecx*4+0x20], 0x08
        }
        c.edx = R32(0x3F8320u);  // 0006ADEE mov edx, [0x003F8320]
        c.eax = R32(c.esp + 0x1Cu);  // 0006ADF4 mov eax, [esp+0x1C]
        c.esi = c.esi << (c.ecx & 31);  // 0006ADF8 shl esi, cl
        c.edi = Pop(c);  // 0006ADFA pop edi
        c.edx = c.edx | c.esi;  // 0006ADFB or edx, esi
        c.esi = Pop(c);  // 0006ADFD pop esi
        c.ecx = c.ecx << 7u;  // 0006ADFE shl ecx, 0x07
        c.ebp = Pop(c);  // 0006AE01 pop ebp
        W32(0x3F8320u, c.edx);  // 0006AE02 mov [0x003F8320], edx
        W32(c.ecx + 0x3F5C88u, c.eax);  // 0006AE08 mov [ecx+0x3F5C88], eax
        c.ebx = Pop(c);  // 0006AE0E pop ebx
        return Ret(c, 0xC);  // 0006AE0F ret 0x0C
    }
    if (c.eax == c.esi) goto loc_0006AE43;  // 0006AE14 jz 0x0006AE43
    c.ebx = R32(0x3F8320u);  // 0006AE16 mov ebx, [0x003F8320]
    c.edi = c.esi;  // 0006AE1C mov edi, esi
    c.edi = c.edi << (c.ecx & 31);  // 0006AE1E shl edi, cl
    c.eax = c.ecx;  // 0006AE20 mov eax, ecx
    c.eax = c.eax << 7u;  // 0006AE22 shl eax, 0x07
    W32(c.eax + 0x3F5C74u, c.esi);  // 0006AE25 mov [eax+0x3F5C74], esi
    W32(c.eax + 0x3F5C78u, c.esi);  // 0006AE2B mov [eax+0x3F5C78], esi
    c.ebx = c.ebx | c.edi;  // 0006AE31 or ebx, edi
    W32(0x3F8320u, c.ebx);  // 0006AE33 mov [0x003F8320], ebx
    W32(c.eax + 0x3F5C7Cu, c.esi);  // 0006AE39 mov [eax+0x3F5C7C], esi
    W32(c.edx + c.ecx * 4 + 0x20u, c.esi);  // 0006AE3F mov [edx+ecx*4+0x20], esi
loc_0006AE43:
    c.edi = Pop(c);  // 0006AE43 pop edi
    c.esi = Pop(c);  // 0006AE44 pop esi
    c.ebp = Pop(c);  // 0006AE45 pop ebp
    c.ebx = Pop(c);  // 0006AE46 pop ebx
    return Ret(c, 0xC);  // 0006AE47 ret 0x0C
}

// nglSkipList_RemoveThunk: ecx moved to its +4 and on to nglSkipList_Remove (0x7ad80)
void nglSkipList_RemoveThunk(X86Context& c) {
    c.ecx = c.ecx + 0x4u;  // 0007AEB0 add ecx, 0x04
    return Jump(c, 0x0007AD80);  // 0007AEB3 jmp 0x0007AD80
}

// AnimManager_RemoveKeyThunk: ecx moved to its +4 and on to the skip list's key removal (0x7bff0)
void AnimManager_RemoveKeyThunk(X86Context& c) {
    c.ecx = c.ecx + 0x4u;  // 00083EF0 add ecx, 0x04
    return Jump(c, 0x0007BFF0);  // 00083EF3 jmp 0x0007BFF0
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(0001B960) { MemContext_AllocOrHeap16(ctx); }
DECOMP_FUNC(00023AD0) { FXCmdSet_Init(ctx); }
DECOMP_FUNC(00025710) { nglMesh_ReleasePass(ctx); }
DECOMP_FUNC(00025850) { AnimResource_ReleasePass(ctx); }
DECOMP_FUNC(0002BDC0) { Entity_IsAheadOfPlayer(ctx); }
DECOMP_FUNC(000456A0) { nglMaterialFindTexture(ctx); }
DECOMP_FUNC(000666F0) { nglResourceManager_Find(ctx); }
DECOMP_FUNC(00067250) { nglMeshBuilder_End(ctx); }
DECOMP_FUNC(000677B0) { nglRelocateMesh(ctx); }
DECOMP_FUNC(00067880) { nglInitMeshManagers(ctx); }
DECOMP_FUNC(0006AD00) { nglSetTextureAddressMode(ctx); }
DECOMP_FUNC(0007AEB0) { nglSkipList_RemoveThunk(ctx); }
DECOMP_FUNC(00083EF0) { AnimManager_RemoveKeyThunk(ctx); }

// ---- from lahf_large.cpp ----
// Larger free functions with ucomiss/fucomip + lahf + test ah + jp compares: the script mover's trajectory setup,
// the effects system's view, the renderer's scene start, an effects draw, the subtitles, the anim parameter
// defaults and a script box test (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's. x87 arithmetic is the game's own, at its precision (x87_prec), one operation a line.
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

// nglBeginSceneRender: the renderer's scene start: the depth, stencil and other render states set through the D3D device (ZEnable 0x3E8210, SetRenderState_Simple 0x3E89F0, RopZCmpAlwaysRead 0x3E8650, StencilEnable 0x3E82B0) where they differ from the cached ones (0x902F80, 0x902F84, 0x902F14), nglIsPAL50 (0x64560) checked first
void nglBeginSceneRender(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00073ED0 push ebp
    c.ebp = c.esp;  // 00073ED1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00073ED3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 00073ED6 sub esp, 0x44
    c.ecx = R32(0x90259Cu);  // 00073ED9 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(c.ecx + 0x3CCu));  // 00073EDF movss xmm0, dword ptr [ecx+0x3CC]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    Push(c, c.ebx);  // 00073EEE push ebx
    SetHigh8(c.eax, LahfOf(fa, fb));  // 00073EEF lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 00073EF3 push esi
    Push(c, c.edi);  // 00073EF4 push edi
    if (!EvenParity(ua & ub)) {  // 00073EF5 jp 0x00073F43
        CallAt(c, 0x00064560, 0x00073EFC);  // 00073EF7 call 0x00064560
        ua = (c.eax & 0xFF);
        LoadSS(c, 0, R32(0x83EB5Cu));  // 00073EFE movss xmm0, dword ptr [0x0083EB5C]
        if (ua == 0) {  // 00073F06 jnz 0x00073F10
            LoadSS(c, 0, R32(0x7BC670u));  // 00073F08 movss xmm0, dword ptr [0x007BC670]
        }
        c.eax = R32(0x9028E8u);  // 00073F10 mov eax, [0x009028E8]
        { uint32_t ea = (uint32_t)(0x9028E8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00073F15 fild [0x009028E8]
        ua = c.eax;
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00073F1D movss [esp+0x14], xmm0
        if (int32_t(ua) < 0) {  // 00073F23 jnl 0x00073F2B
            { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00073F25 fadd [0x0083EB2C]
        }
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00073F2B fmul [esp+0x14]
        c.ecx = R32(0x90259Cu);  // 00073F2F mov ecx, [0x0090259C]
        { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00073F35 fmul [0x0083EB4C]
        FstpF(c, c.ecx + 0x3D0u);  // 00073F3B fstp [ecx+0x3D0]
        goto loc_00073F4F;  // 00073F41 jmp 0x00073F4F
    }
    c.edx = R32(c.ecx + 0x3CCu);  // 00073F43 mov edx, [ecx+0x3CC]
    W32(c.ecx + 0x3D0u, c.edx);  // 00073F49 mov [ecx+0x3D0], edx
loc_00073F4F:
    c.esi = R32(c.ebp + 0x8u);  // 00073F4F mov esi, [ebp+0x08]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x384u)));  // 00073F52 mov al, byte ptr [esi+0x384]
    if ((c.eax & 0xFF) != 0) goto loc_00073F89;  // 00073F5A jnz 0x00073F89
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x385u)));  // 00073F5C mov al, byte ptr [esi+0x385]
    if ((c.eax & 0xFF) != 0) goto loc_00073F89;  // 00073F64 jnz 0x00073F89
    c.eax = R32(0x902F80u);  // 00073F66 mov eax, [0x00902F80]
    if (c.eax == 0) goto loc_000740A5;  // 00073F6D jz 0x000740A5
    Push(c, 0x0u);  // 00073F73 push 0x00
    CallAt(c, 0x003E8210, 0x00073F7A);  // 00073F75 call 0x003E8210
    W32(0x902F80u, 0x0u);  // 00073F7A mov dword ptr [0x00902F80], 0x00
    goto loc_000740A5;  // 00073F84 jmp 0x000740A5
loc_00073F89:
    c.eax = R32(0x902F80u);  // 00073F89 mov eax, [0x00902F80]
    c.ebx = 0x1u;  // 00073F8E mov ebx, 0x01
    if (c.eax != c.ebx) {  // 00073F95 jz 0x00073FA3
        Push(c, c.ebx);  // 00073F97 push ebx
        CallAt(c, 0x003E8210, 0x00073F9D);  // 00073F98 call 0x003E8210
        W32(0x902F80u, c.ebx);  // 00073F9D mov [0x00902F80], ebx
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x385u)));  // 00073FA3 mov al, byte ptr [esi+0x385]
    if ((c.eax & 0xFF) != 0) {  // 00073FAB jz 0x00073FE6
        c.eax = R32(0x902F84u);  // 00073FAD mov eax, [0x00902F84]
        c.esi = 0x203u;  // 00073FB2 mov esi, 0x203
        if (c.eax != c.esi) {  // 00073FB9 jz 0x00073FD3
            c.edx = c.esi;  // 00073FBB mov edx, esi
            c.ecx = 0x40354u;  // 00073FBD mov ecx, 0x40354
            CallAt(c, 0x003E89F0, 0x00073FC7);  // 00073FC2 call 0x003E89F0
            W32(0x3F840Cu, c.esi);  // 00073FC7 mov [0x003F840C], esi
            W32(0x902F84u, c.esi);  // 00073FCD mov [0x00902F84], esi
        }
        Push(c, 0x0u);  // 00073FD3 push 0x00
        CallAt(c, 0x003E8650, 0x00073FDA);  // 00073FD5 call 0x003E8650
        W8(0x902FEBu, uint8_t(0x0u));  // 00073FDA mov byte ptr [0x00902FEB], 0x00
        goto loc_000740A5;  // 00073FE1 jmp 0x000740A5
    }
    SetLow8(c.eax, uint32_t(R8(0x902F08u)));  // 00073FE6 mov al, byte ptr [0x00902F08]
    ua = (c.eax & 0xFF);
    c.edi = 0x207u;  // 00073FED mov edi, 0x207
    if (ua == 0) {  // 00073FF2 jnz 0x0007406B
        Push(c, c.ebx);  // 00073FF4 push ebx
        CallAt(c, 0x003E82B0, 0x00073FFA);  // 00073FF5 call 0x003E82B0
        ua = R32(0x902F14u); ub = c.edi;
        W8(0x902F08u, uint8_t((c.ebx & 0xFF)));  // 00074000 mov byte ptr [0x00902F08], bl
        if (ua != ub) {  // 00074006 jz 0x00074020
            c.edx = c.edi;  // 00074008 mov edx, edi
            c.ecx = 0x40364u;  // 0007400A mov ecx, 0x40364
            CallAt(c, 0x003E89F0, 0x00074014);  // 0007400F call 0x003E89F0
            W32(0x3F8440u, c.edi);  // 00074014 mov [0x003F8440], edi
            W32(0x902F14u, c.edi);  // 0007401A mov [0x00902F14], edi
        }
        c.eax = R32(0x902F20u);  // 00074020 mov eax, [0x00902F20]
        c.esi = 0xFFu;  // 00074025 mov esi, 0xFF
        if (c.eax != c.esi) {  // 0007402C jz 0x00074046
            c.edx = c.esi;  // 0007402E mov edx, esi
            c.ecx = 0x4036Cu;  // 00074030 mov ecx, 0x4036C
            CallAt(c, 0x003E89F0, 0x0007403A);  // 00074035 call 0x003E89F0
            W32(0x3F8448u, c.esi);  // 0007403A mov [0x003F8448], esi
            W32(0x902F20u, c.esi);  // 00074040 mov [0x00902F20], esi
        }
        c.eax = R32(0x902F10u);  // 00074046 mov eax, [0x00902F10]
        c.esi = 0u;  // 0007404B xor esi, esi
        if (c.eax == c.esi) goto loc_00074079;  // 0007404F jz 0x00074079
        c.edx = 0u;  // 00074051 xor edx, edx
        c.ecx = 0x40378u;  // 00074053 mov ecx, 0x40378
        CallAt(c, 0x003E89F0, 0x0007405D);  // 00074058 call 0x003E89F0
        W32(0x3F843Cu, c.esi);  // 0007405D mov [0x003F843C], esi
        W32(0x902F10u, c.esi);  // 00074063 mov [0x00902F10], esi
        goto loc_00074079;  // 00074069 jmp 0x00074079
    }
    Push(c, 0x0u);  // 0007406B push 0x00
    CallAt(c, 0x003E82B0, 0x00074072);  // 0007406D call 0x003E82B0
    W8(0x902F08u, uint8_t(0x0u));  // 00074072 mov byte ptr [0x00902F08], 0x00
loc_00074079:
    if (R32(0x902F84u) != c.edi) {  // 0007407F jz 0x00074099
        c.edx = c.edi;  // 00074081 mov edx, edi
        c.ecx = 0x40354u;  // 00074083 mov ecx, 0x40354
        CallAt(c, 0x003E89F0, 0x0007408D);  // 00074088 call 0x003E89F0
        W32(0x3F840Cu, c.edi);  // 0007408D mov [0x003F840C], edi
        W32(0x902F84u, c.edi);  // 00074093 mov [0x00902F84], edi
    }
    Push(c, c.ebx);  // 00074099 push ebx
    CallAt(c, 0x003E8650, 0x0007409F);  // 0007409A call 0x003E8650
    W8(0x902FEBu, uint8_t((c.ebx & 0xFF)));  // 0007409F mov byte ptr [0x00902FEB], bl
loc_000740A5:
    c.eax = R32(0x90259Cu);  // 000740A5 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x8u);  // 000740AA mov ecx, [eax+0x08]
    c.edx = R32(c.eax + 0x2FCu);  // 000740AD mov edx, [eax+0x2FC]
    c.ebx = R32(c.eax + 0x2F8u);  // 000740B3 mov ebx, [eax+0x2F8]
    Push(c, c.ecx);  // 000740B9 push ecx
    Push(c, 0x0u);  // 000740BA push 0x00
    Push(c, c.edx);  // 000740BC push edx
    Push(c, c.ebx);  // 000740BD push ebx
    CallAt(c, 0x00078810, 0x000740C3);  // 000740BE call 0x00078810
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x28u)));  // 000740C3 mov al, byte ptr [ebx+0x28]
    c.esp = c.esp + 0x10u;  // 000740C6 add esp, 0x10
    if (((c.eax & 0xFF) & 0x4u) != 0) {  // 000740CB jz 0x000740ED
        CallAt(c, 0x00064640, 0x000740D2);  // 000740CD call 0x00064640
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 000740D2 cvtsi2ss xmm0, eax
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000740D6 movss [esp+0x10], xmm0
        CallAt(c, 0x00064650, 0x000740E1);  // 000740DC call 0x00064650
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 000740E1 cvtsi2ss xmm0, eax
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000740E5 movss [esp+0x14], xmm0
        goto loc_00074115;  // 000740EB jmp 0x00074115
    }
    c.eax = R32(c.ebx + 0x10u);  // 000740ED mov eax, [ebx+0x10]
    { uint32_t ea = (uint32_t)(c.ebx + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000740F0 fild [ebx+0x10]
    if (int32_t(c.eax) < 0) {  // 000740F5 jnl 0x000740FD
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000740F7 fadd [0x0083EB2C]
    }
    c.ecx = R32(c.ebx + 0x14u);  // 000740FD mov ecx, [ebx+0x14]
    FstpF(c, c.esp + 0x10u);  // 00074100 fstp [esp+0x10]
    ua = c.ecx;
    { uint32_t ea = (uint32_t)(c.ebx + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00074106 fild [ebx+0x14]
    if (int32_t(ua) < 0) {  // 00074109 jnl 0x00074111
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0007410B fadd [0x0083EB2C]
    }
    FstpF(c, c.esp + 0x14u);  // 00074111 fstp [esp+0x14]
loc_00074115:
    c.esi = R32(0x90259Cu);  // 00074115 mov esi, [0x0090259C]
    x87_push(c, double(F(c.esi + 0x338u)));  // 0007411B fld [esi+0x338]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00074121 fadd [0x0083EB20]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00074127 fmul [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0007412D fmul [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00074131 fadd [0x0083EB24]
    CallAt(c, 0x001F0BF4, 0x0007413C);  // 00074137 call 0x001F0BF4
    x87_push(c, double(F(c.esi + 0x33Cu)));  // 0007413C fld [esi+0x33C]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00074142 fadd [0x0083EB20]
    W32(c.esp + 0x18u, c.eax);  // 00074148 mov [esp+0x18], eax
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0007414C fmul [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00074152 fmul [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00074156 fadd [0x0083EB24]
    CallAt(c, 0x001F0BF4, 0x00074161);  // 0007415C call 0x001F0BF4
    x87_push(c, double(F(c.esi + 0x340u)));  // 00074161 fld [esi+0x340]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00074167 fadd [0x0083EB20]
    W32(c.esp + 0x1Cu, c.eax);  // 0007416D mov [esp+0x1C], eax
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00074171 fmul [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00074177 fmul [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0007417B fadd [0x0083EB24]
    CallAt(c, 0x001F0BF4, 0x00074186);  // 00074181 call 0x001F0BF4
    x87_push(c, double(F(c.esi + 0x344u)));  // 00074186 fld [esi+0x344]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0007418C fadd [0x0083EB20]
    c.edi = c.eax;  // 00074192 mov edi, eax
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 00074194 fmul [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }  // 0007419A fmul [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 0007419E fadd [0x0083EB24]
    CallAt(c, 0x001F0BF4, 0x000741A9);  // 000741A4 call 0x001F0BF4
    c.ecx = R32(c.ebx + 0x4u);  // 000741A9 mov ecx, [ebx+0x04]
    if ((((c.ecx >> 8) & 0xFF) & 0x1u) != 0) {  // 000741AF jz 0x000741D3
        x87_push(c, double(F(c.esp + 0x10u)));  // 000741B1 fld [esp+0x10]
        c.eax = 0u;  // 000741B5 xor eax, eax
        W32(c.esp + 0x3Cu, c.eax);  // 000741B7 mov [esp+0x3C], eax
        W32(c.esp + 0x38u, c.eax);  // 000741BB mov [esp+0x38], eax
        CallAt(c, 0x001F0BF4, 0x000741C4);  // 000741BF call 0x001F0BF4
        x87_push(c, double(F(c.esp + 0x14u)));  // 000741C4 fld [esp+0x14]
        W32(c.esp + 0x40u, c.eax);  // 000741C8 mov [esp+0x40], eax
        CallAt(c, 0x001F0BF4, 0x000741D1);  // 000741CC call 0x001F0BF4
        goto loc_000741EB;  // 000741D1 jmp 0x000741EB
    }
    c.ecx = R32(c.esp + 0x18u);  // 000741D3 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 000741D7 mov edx, [esp+0x1C]
    c.edi = c.edi - c.ecx;  // 000741DB sub edi, ecx
    W32(c.esp + 0x38u, c.ecx);  // 000741DD mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 000741E1 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.edi);  // 000741E5 mov [esp+0x40], edi
    c.eax = c.eax - c.edx;  // 000741E9 sub eax, edx
loc_000741EB:
    c.xmm[0] = X86Xmm{};  // 000741EB xorps xmm0, xmm0
    c.edx = c.esp + 0x38u;  // 000741EE lea edx, [esp+0x38]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 000741F2 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 000741F8 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.edx);  // 00074200 push edx
    W32(c.esp + 0x48u, c.eax);  // 00074201 mov [esp+0x48], eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00074205 movss [esp+0x50], xmm0
    CallAt(c, 0x003E5CC0, 0x00074210);  // 0007420B call 0x003E5CC0
    c.esi = R32(0x90259Cu);  // 00074210 mov esi, [0x0090259C]
    c.eax = R32(c.esi + 0x360u);  // 00074216 mov eax, [esi+0x360]
    if (c.eax != 0) {  // 0007421E jz 0x000742C2
        c.eax = R32(0x902FA8u);  // 00074224 mov eax, [0x00902FA8]
        c.edi = 0x1010101u;  // 00074229 mov edi, 0x1010101
        if (c.eax != c.edi) {  // 00074230 jz 0x00074250
            c.edx = c.edi;  // 00074232 mov edx, edi
            c.ecx = 0x40358u;  // 00074234 mov ecx, 0x40358
            CallAt(c, 0x003E89F0, 0x0007423E);  // 00074239 call 0x003E89F0
            c.esi = R32(0x90259Cu);  // 0007423E mov esi, [0x0090259C]
            W32(0x3F8434u, c.edi);  // 00074244 mov [0x003F8434], edi
            W32(0x902FA8u, c.edi);  // 0007424A mov [0x00902FA8], edi
        }
        LoadSS(c, 0, R32(0x83EB8Cu));  // 00074250 movss xmm0, dword ptr [0x0083EB8C]
        c.eax = R32(c.esi + 0x4u);  // 00074258 mov eax, [esi+0x04]
        { uint32_t ea = (uint32_t)(c.esi + 0x370u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0007425B movaps xmm1, [esi+0x370]
        c.ecx = R32(c.esi + 0x364u);  // 00074262 mov ecx, [esi+0x364]
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 00074268 shufps xmm0, xmm0, 0x00
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 0007426C mulps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 0007426F movaps [esp+0x20], xmm1
        x87_push(c, double(F(c.esp + 0x2Cu)));  // 00074274 fld [esp+0x2C]
        Push(c, c.eax);  // 00074278 push eax
        Push(c, c.ecx);  // 00074279 push ecx
        CallAt(c, 0x001F0BF4, 0x0007427F);  // 0007427A call 0x001F0BF4
        x87_push(c, double(F(c.esp + 0x28u)));  // 0007427F fld [esp+0x28]
        c.edi = c.eax;  // 00074283 mov edi, eax
        c.edi = c.edi << 8u;  // 00074285 shl edi, 0x08
        CallAt(c, 0x001F0BF4, 0x0007428D);  // 00074288 call 0x001F0BF4
        x87_push(c, double(F(c.esp + 0x2Cu)));  // 0007428D fld [esp+0x2C]
        c.edi = c.edi | c.eax;  // 00074291 or edi, eax
        c.edi = c.edi << 8u;  // 00074293 shl edi, 0x08
        CallAt(c, 0x001F0BF4, 0x0007429B);  // 00074296 call 0x001F0BF4
        x87_push(c, double(F(c.esp + 0x30u)));  // 0007429B fld [esp+0x30]
        c.edi = c.edi | c.eax;  // 0007429F or edi, eax
        c.edi = c.edi << 8u;  // 000742A1 shl edi, 0x08
        CallAt(c, 0x001F0BF4, 0x000742A9);  // 000742A4 call 0x001F0BF4
        c.edx = R32(c.esi + 0x360u);  // 000742A9 mov edx, [esi+0x360]
        c.edi = c.edi | c.eax;  // 000742AF or edi, eax
        Push(c, c.edi);  // 000742B1 push edi
        Push(c, c.edx);  // 000742B2 push edx
        Push(c, 0x0u);  // 000742B3 push 0x00
        Push(c, 0x0u);  // 000742B5 push 0x00
        CallAt(c, 0x003EAD90, 0x000742BC);  // 000742B7 call 0x003EAD90
        c.esi = R32(0x90259Cu);  // 000742BC mov esi, [0x0090259C]
    }
    c.edi = R32(c.esi + 0x380u);  // 000742C2 mov edi, [esi+0x380]
    if (R32(0x902FA8u) != c.edi) {  // 000742CE jz 0x000742EE
        c.edx = c.edi;  // 000742D0 mov edx, edi
        c.ecx = 0x40358u;  // 000742D2 mov ecx, 0x40358
        CallAt(c, 0x003E89F0, 0x000742DC);  // 000742D7 call 0x003E89F0
        c.esi = R32(0x90259Cu);  // 000742DC mov esi, [0x0090259C]
        W32(0x3F8434u, c.edi);  // 000742E2 mov [0x003F8434], edi
        W32(0x902FA8u, c.edi);  // 000742E8 mov [0x00902FA8], edi
    }
    LoadSS(c, 0, R32(c.esi + 0x3D0u));  // 000742EE movss xmm0, dword ptr [esi+0x3D0]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x8A2978u);  // 000742F6 mulss xmm0, [0x008A2978]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000742FE movss [esp+0x1C], xmm0
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00074304 fld [esp+0x1C]
    { ST(c, 0) = x87_round(c, ST(c, 0)); }  // 00074308 frndint
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<uint32_t>(ea) = (uint32_t)x87_to_i32(c, ST(c, 0)); x87_pop(c); }  // 0007430A fistp [esp+0x18]
    c.eax = R32(0x90259Cu);  // 0007430E mov eax, [0x0090259C]
    c.ecx = R32(c.esp + 0x18u);  // 00074313 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00074317 pop edi
    c.esi = Pop(c);  // 00074318 pop esi
    W32(c.eax + 0x3D4u, c.ecx);  // 00074319 mov [eax+0x3D4], ecx
    c.ebx = Pop(c);  // 0007431F pop ebx
    c.esp = c.ebp;  // 00074320 mov esp, ebp
    c.ebp = Pop(c);  // 00074322 pop ebp
    return Ret(c);  // 00074323 ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(00073ED0) { nglBeginSceneRender(ctx); }

// ---- from mixed_small6.cpp ----
// Small free functions of the engine (ngl matrices and lights, particle actions, bounds), game script builtins, hud
// components and the CRT qsort (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// nglComputeObjectLights: up to four object lights of the current light set for the node, at its bounding sphere's centre (0x6ffc0): directions = -light direction in object space (0x49750, lane 3 0), colours r[4], g[4], b[4] (one lane per light), then the set's ambient; unused slots zero (ret 0xc)
void nglComputeObjectLights(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00070200 push ebp
    c.ebp = c.esp;  // 00070201 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00070203 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xC4u;  // 00070206 sub esp, 0xC4
    Push(c, c.ebx);  // 0007020C push ebx
    Push(c, c.esi);  // 0007020D push esi
    Push(c, c.edi);  // 0007020E push edi
    c.ebx = R32(c.ebp + 0x8u);  // 0007020F mov ebx, [ebp+0x08]
    c.ecx = c.ebx;  // 00070212 mov ecx, ebx
    c.edx = R32(c.ecx);  // 00070214 mov edx, [ecx]
    W32(c.esp + 0x50u, c.edx);  // 00070216 mov [esp+0x50], edx
    c.edx = R32(c.ecx + 0x4u);  // 0007021A mov edx, [ecx+0x04]
    W32(c.esp + 0x54u, c.edx);  // 0007021D mov [esp+0x54], edx
    c.edx = R32(c.ecx + 0x8u);  // 00070221 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00070224 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x58u, c.edx);  // 00070227 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.ecx);  // 0007022B mov [esp+0x5C], ecx
    c.eax = R32(c.ebx + 0x88u);  // 0007022F mov eax, [ebx+0x88]
    { uint32_t ea = (uint32_t)(c.eax + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00070235 movaps xmm0, [eax+0x20]
    c.edx = c.ebx + 0x10u;  // 00070239 lea edx, [ebx+0x10]
    c.ecx = R32(c.edx);  // 0007023C mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 0007023E mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00070242 mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00070245 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00070249 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0007024C mov edx, [edx+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0007024F movaps xmm2, [esp+0x50]
    W32(c.esp + 0x48u, c.ecx);  // 00070254 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00070258 mov [esp+0x4C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 0007025C movaps xmm3, [esp+0x40]
    c.ecx = c.ebx + 0x20u;  // 00070261 lea ecx, [ebx+0x20]
    c.edx = R32(c.ecx);  // 00070264 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 00070266 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0007026A mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0007026D mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 00070271 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00070274 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 00070277 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 0007027B mov [esp+0x3C], ecx
    c.edx = c.ebx + 0x30u;  // 0007027F lea edx, [ebx+0x30]
    c.ecx = R32(c.edx);  // 00070282 mov ecx, [edx]
    W32(c.esp + 0x20u, c.ecx);  // 00070284 mov [esp+0x20], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00070288 mov ecx, [edx+0x04]
    c.eax = c.eax + 0x20u;  // 0007028B add eax, 0x20
    c.eax = R32(0x902E44u);  // 0007028E mov eax, [0x00902E44]
    c.eax = R32(c.eax + 0x20u);  // 00070293 mov eax, [eax+0x20]
    W32(c.esp + 0x24u, c.ecx);  // 00070296 mov [esp+0x24], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0007029A mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0007029D mov edx, [edx+0x0C]
    c.xmm[1] = c.xmm[0];  // 000702A0 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000702A3 shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000702A7 mulps xmm2, xmm1
    W32(c.esp + 0x28u, c.ecx);  // 000702AA mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 000702AE mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000702B2 movaps xmm1, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000702B7 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 000702BA movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000702BD shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000702C1 mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 000702C4 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000702C7 shufps xmm2, xmm0, 0xAA
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000702CB movaps xmm0, [esp+0x30]
    c.esi = 0u;  // 000702D0 xor esi, esi
    ua = c.eax;
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000702D4 addps xmm1, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000702D7 mulps xmm0, xmm2
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000702DA addps xmm1, xmm0
    W32(c.esp + 0x14u, c.esi);  // 000702DD mov [esp+0x14], esi
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000702E1 movaps [esp+0x50], xmm1
    W32(c.esp + 0x18u, c.eax);  // 000702E6 mov [esp+0x18], eax
    if (ua == 0) goto loc_00070460;  // 000702EA jz 0x00070460
    c.ecx = R32(c.ebp + 0xCu);  // 000702F0 mov ecx, [ebp+0x0C]
    c.edi = R32(c.ebp + 0x10u);  // 000702F3 mov edi, [ebp+0x10]
    W32(c.esp + 0x1Cu, c.ecx);  // 000702F6 mov [esp+0x1C], ecx
    c.edi = c.edi + 0x20u;  // 000702FA add edi, 0x20
    goto loc_00070310;  // 000702FD jmp 0x00070310
loc_000702FF:
    c.esi = R32(c.esp + 0x14u);  // 000702FF mov esi, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 00070303 mov eax, [esp+0x18]
    goto loc_00070310;  // 00070307 jmp 0x00070310
loc_00070310:
    if (c.eax == R32(0x902E44u)) goto loc_0007045B;  // 00070316 jz 0x0007045B
    c.ecx = R32(c.eax + 0x28u);  // 0007031C mov ecx, [eax+0x28]
    ua = c.ecx; ub = 0x0u;
    c.ecx = c.ecx - 0x0u;  // 0007031F sub ecx, 0x00
    if (ua != ub) {  // 00070322 jz 0x00070330
        c.ecx = c.ecx - 1u;  // 00070324 dec ecx
        if (c.ecx != 0) {  // 00070325 jz 0x0007032B
            c.esi = 0u;  // 00070327 xor esi, esi
            goto loc_0007034A;  // 00070329 jmp 0x0007034A
        }
        c.esi = R32(c.eax + 0x2Cu);  // 0007032B mov esi, [eax+0x2C]
        goto loc_0007034A;  // 0007032E jmp 0x0007034A
    }
    c.eax = R32(c.eax + 0x2Cu);  // 00070330 mov eax, [eax+0x2C]
    c.edx = c.esp + 0x50u;  // 00070333 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00070337 push edx
    Push(c, c.eax);  // 00070338 push eax
    c.ecx = c.esp + 0x78u;  // 00070339 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0007033D push ecx
    CallAt(c, 0x0006FFC0, 0x00070343);  // 0007033E call 0x0006FFC0
    c.esp = c.esp + 0xCu;  // 00070343 add esp, 0x0C
    c.esi = c.esp + 0x70u;  // 00070346 lea esi, [esp+0x70]
loc_0007034A:
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0007034A movaps xmm1, [esi]
    { uint32_t ea = (uint32_t)(0x7BEAC0u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0007034D movaps xmm0, [0x007BEAC0]
    c.edx = c.esp + 0x90u;  // 00070354 lea edx, [esp+0x90]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 0007035B xorps xmm0, xmm1
    Push(c, c.edx);  // 0007035E push edx
    c.ecx = c.ebx;  // 0007035F mov ecx, ebx
    { uint32_t ea = (uint32_t)(c.esp + 0x64u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00070361 movaps [esp+0x64], xmm0
    CallAt(c, 0x00049750, 0x0007036B);  // 00070366 call 0x00049750
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0007036B movaps xmm0, [esp+0x60]
    c.ecx = c.eax;  // 00070370 mov ecx, eax
    c.edx = R32(c.ecx);  // 00070372 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 00070374 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 00070378 mov edx, [ecx+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0007037B mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 0007037F mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00070382 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 00070385 mov [esp+0x38], edx
    c.edx = c.eax + 0x10u;  // 00070389 lea edx, [eax+0x10]
    W32(c.esp + 0x3Cu, c.ecx);  // 0007038C mov [esp+0x3C], ecx
    c.ecx = R32(c.edx);  // 00070390 mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 00070392 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00070396 mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00070399 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0007039D mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 000703A0 mov edx, [edx+0x0C]
    c.eax = c.eax + 0x20u;  // 000703A3 add eax, 0x20
    W32(c.esp + 0x48u, c.ecx);  // 000703A6 mov [esp+0x48], ecx
    c.ecx = R32(c.eax);  // 000703AA mov ecx, [eax]
    c.xmm[1] = c.xmm[0];  // 000703AC movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000703AF shufps xmm1, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 000703B3 movaps xmm2, xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000703B6 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000703BB mulps xmm1, xmm2
    W32(c.esp + 0x4Cu, c.edx);  // 000703BE mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x4u);  // 000703C2 mov edx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000703C5 movaps xmm3, [esp+0x40]
    W32(c.esp + 0x20u, c.ecx);  // 000703CA mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000703CE mov ecx, [eax+0x08]
    c.xmm[2] = c.xmm[0];  // 000703D1 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 000703D4 shufps xmm2, xmm0, 0x55
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000703D8 mulps xmm3, xmm2
    W32(c.esp + 0x24u, c.edx);  // 000703DB mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 000703DF mov edx, [eax+0x0C]
    c.xmm[2] = c.xmm[0];  // 000703E2 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[2]; c.xmm[2].u[3] = b.u[2]; }  // 000703E5 shufps xmm2, xmm0, 0xAA
    W32(c.esp + 0x28u, c.ecx);  // 000703E9 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000703ED mov ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.edx);  // 000703F1 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000703F5 movaps xmm0, [esp+0x20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000703FA mulps xmm0, xmm2
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 000703FD addps xmm1, xmm3
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 00070400 addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 00070403 movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x7BEB40u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00070406 movaps xmm1, [0x007BEB40]
    c.xmm[2] = c.xmm[0];  // 0007040D movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 00070410 shufps xmm2, xmm1, 0x0A
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 00070414 shufps xmm0, xmm2, 0x84
    { uint32_t ea = (uint32_t)(c.ecx); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00070418 movups [ecx], xmm0
    c.eax = R32(c.esi + 0x10u);  // 0007041B mov eax, [esi+0x10]
    W32(c.edi - 0x20u, c.eax);  // 0007041E mov [edi-0x20], eax
    c.edx = R32(c.esi + 0x14u);  // 00070421 mov edx, [esi+0x14]
    W32(c.edi - 0x10u, c.edx);  // 00070424 mov [edi-0x10], edx
    c.eax = R32(c.esi + 0x18u);  // 00070427 mov eax, [esi+0x18]
    W32(c.edi, c.eax);  // 0007042A mov [edi], eax
    c.eax = R32(c.esp + 0x14u);  // 0007042C mov eax, [esp+0x14]
    c.eax = c.eax + 1u;  // 00070430 inc eax
    c.ecx = c.ecx + 0x10u;  // 00070431 add ecx, 0x10
    c.edi = c.edi + 0x4u;  // 00070434 add edi, 0x04
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x14u, c.eax);  // 0007043A mov [esp+0x14], eax
    W32(c.esp + 0x1Cu, c.ecx);  // 0007043E mov [esp+0x1C], ecx
    if (ua != ub) {  // 00070442 jz 0x00070457
        c.ecx = R32(c.esp + 0x18u);  // 00070444 mov ecx, [esp+0x18]
        c.eax = R32(c.ecx + 0x20u);  // 00070448 mov eax, [ecx+0x20]
        ua = c.eax;
        W32(c.esp + 0x18u, c.eax);  // 0007044D mov [esp+0x18], eax
        if (ua != 0) goto loc_000702FF;  // 00070451 jnz 0x000702FF
    }
    c.esi = R32(c.esp + 0x14u);  // 00070457 mov esi, [esp+0x14]
loc_0007045B:
    if (int32_t(c.esi) >= int32_t(0x4u)) goto loc_000704BC;  // 0007045E jnl 0x000704BC
loc_00070460:
    c.edx = R32(c.ebp + 0x10u);  // 00070460 mov edx, [ebp+0x10]
    c.ebx = R32(c.ebp + 0xCu);  // 00070463 mov ebx, [ebp+0x0C]
    c.xmm[0] = X86Xmm{};  // 00070466 xorps xmm0, xmm0
    c.eax = c.esi;  // 00070469 mov eax, esi
    c.eax = c.eax << 4u;  // 0007046B shl eax, 0x04
    c.ecx = c.edx + c.esi * 4 + 0x20u;  // 0007046E lea ecx, [edx+esi*4+0x20]
    c.edx = 0x4u;  // 00070472 mov edx, 0x04
    c.eax = c.eax + c.ebx;  // 00070477 add eax, ebx
    c.edx = c.edx - c.esi;  // 00070479 sub edx, esi
    goto loc_00070480;  // 0007047B jmp 0x00070480
loc_00070480:
    c.edi = R32(0x7BEB20u);  // 00070480 mov edi, [0x007BEB20]
    c.esi = c.eax;  // 00070486 mov esi, eax
    W32(c.esi, c.edi);  // 00070488 mov [esi], edi
    c.edi = R32(0x7BEB24u);  // 0007048A mov edi, [0x007BEB24]
    W32(c.esi + 0x4u, c.edi);  // 00070490 mov [esi+0x04], edi
    c.edi = R32(0x7BEB28u);  // 00070493 mov edi, [0x007BEB28]
    W32(c.esi + 0x8u, c.edi);  // 00070499 mov [esi+0x08], edi
    c.edi = R32(0x7BEB2Cu);  // 0007049C mov edi, [0x007BEB2C]
    W32(c.esi + 0xCu, c.edi);  // 000704A2 mov [esi+0x0C], edi
    W32(c.ecx - 0x20u, c.xmm[0].u[0]);  // 000704A5 movss [ecx-0x20], xmm0
    W32(c.ecx - 0x10u, c.xmm[0].u[0]);  // 000704AA movss [ecx-0x10], xmm0
    W32(c.ecx, c.xmm[0].u[0]);  // 000704AF movss [ecx], xmm0
    c.eax = c.eax + 0x10u;  // 000704B3 add eax, 0x10
    c.ecx = c.ecx + 0x4u;  // 000704B6 add ecx, 0x04
    c.edx = c.edx - 1u;  // 000704B9 dec edx
    if (c.edx != 0) goto loc_00070480;  // 000704BA jnz 0x00070480
loc_000704BC:
    c.eax = R32(0x902E44u);  // 000704BC mov eax, [0x00902E44]
    c.ecx = R32(c.ebp + 0x10u);  // 000704C1 mov ecx, [ebp+0x10]
    c.eax = c.eax + 0x60u;  // 000704C4 add eax, 0x60
    c.edx = R32(c.eax);  // 000704C7 mov edx, [eax]
    c.ecx = c.ecx + 0x30u;  // 000704C9 add ecx, 0x30
    W32(c.ecx, c.edx);  // 000704CC mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 000704CE mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000704D1 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 000704D4 mov edx, [eax+0x08]
    c.edi = Pop(c);  // 000704D7 pop edi
    W32(c.ecx + 0x8u, c.edx);  // 000704D8 mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 000704DB mov eax, [eax+0x0C]
    c.esi = Pop(c);  // 000704DE pop esi
    W32(c.ecx + 0xCu, c.eax);  // 000704DF mov [ecx+0x0C], eax
    c.ebx = Pop(c);  // 000704E2 pop ebx
    c.esp = c.ebp;  // 000704E3 mov esp, ebp
    c.ebp = Pop(c);  // 000704E5 pop ebp
    return Ret(c);  // 000704E6 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(00070200) { nglComputeObjectLights(ctx); }

// ---- from ngl.cpp ----
// The NGL renderer's small helpers: a quad's fields, the current scene's settings, textures and fonts found and
// released, the managers, index buffers, palettes and shader programs, the lights and light sets, scenes pushed,
// text measured, and the state cache's render states and shaders, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A quad (nglQuad): four vertices of 0x14 bytes (x, y at +0 and +4, u, v at +8 and +0xc, a color at +0x10), its depth
// at +0x50, its flags at +0x54, +0x58 a mode, its texture at +0x60. The current scene is at 0x0090259c: +0x2d0 the
// scene it was pushed over, +0x360 its clear flags, +0x370 its clear color, +0x384 depth enable, +0x385 depth test.
// The texture and font managers (0x009025f0, 0x009028d0) are objects whose methods take their arguments on the stack
// (thiscall).
namespace decomp {
namespace {

constexpr uint32_t kScene = 0x0090259C;          // the current scene
constexpr uint32_t kTextureManager = 0x009025F0;  // the texture manager (vtable +8 find, +0x20 release)
constexpr uint32_t kFontManager = 0x009028D0;     // the font manager (vtable +8 find, +0x1c load)
constexpr uint32_t kProjectPoint = 0x00062310;    // nglProjectPoint (out, point; cdecl; eax the result)

// a quad's vertex (0x14 bytes each)
uint32_t Vertex(uint32_t quad, uint32_t index) { return quad + index * 0x14; }

// a manager's deleting destructor (the NGL and animation managers: thiscall, the flags on the stack): its tree at +4
// destroyed (`tree_dtor`, ecx the tree), its vtable set back to its base class's, and the manager itself freed
// (Mem_AlignedFree 0x939b0, cdecl) when bit 0 of the flags is set. Returns the manager
uint32_t Manager_DeletingDtor(uint32_t self, uint32_t flags, uint32_t tree_dtor, uint32_t base_vtable) {
    CallRegs(tree_dtor, {{&X86Context::ecx, self + 4}, {&X86Context::esi, self}}, {});
    at<uint32_t>(self, 0) = base_vtable;
    if (flags & 1) CallReg(&X86Context::esi, self, 0x000939B0, {self});
    return self;
}
}  // namespace

// a reference count raised (the count at the pointer)
void nglAddRef(uint32_t count) { at<uint32_t>(count, 0) += 1; }

// a quad's texture
void nglSetQuadTexture(uint32_t quad, uint32_t texture) { at<uint32_t>(quad, 0x60) = texture; }

// a quad's flags
void nglSetQuadFlags(uint32_t quad, uint32_t flags) { at<uint32_t>(quad, 0x54) = flags; }

// a quad's depth
void nglSetQuadZ(uint32_t quad, uint32_t z) { at<uint32_t>(quad, 0x50) = z; }

// the current scene's clear flags, depth enable and depth test
void nglSetClearFlags(uint32_t flags) { at<uint32_t>(title_global<uint32_t>(kScene), 0x360) = flags; }
void nglSetSceneDepthEnable(uint8_t on) { at<uint8_t>(title_global<uint32_t>(kScene), 0x384) = on; }
void nglSetSceneDepthTest(uint8_t on) { at<uint8_t>(title_global<uint32_t>(kScene), 0x385) = on; }

// the current scene popped: the one it was pushed over becomes current. Returns the popped scene
uint32_t nglPopScene() {
    const uint32_t scene = title_global<uint32_t>(kScene);
    title_global<uint32_t>(kScene) = at<uint32_t>(scene, 0x2D0);
    return scene;
}

// the callback run at the end of a frame and its argument
void nglSetEndFrameCallback(uint32_t callback, uint32_t data) {
    title_global<uint32_t>(0x009025C8) = callback;
    title_global<uint32_t>(0x009025CC) = data;
}

// one vertex's color, and every vertex's
void nglSetQuadVertexColor(uint32_t quad, uint32_t index, uint32_t color) { at<uint32_t>(Vertex(quad, index), 0x10) = color; }
void nglSetQuadColor(uint32_t quad, uint32_t color) {
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(Vertex(quad, i), 0x10) = color;
}

// one vertex's position, and its texture coordinates
void nglSetQuadVertexPos(uint32_t quad, uint32_t index, uint32_t x, uint32_t y) {
    at<uint32_t>(Vertex(quad, index), 0) = x;
    at<uint32_t>(Vertex(quad, index), 4) = y;
}
void nglSetQuadVertexUV(uint32_t quad, uint32_t index, uint32_t u, uint32_t v) {
    at<uint32_t>(Vertex(quad, index), 8) = u;
    at<uint32_t>(Vertex(quad, index), 0xC) = v;
}

// a quad's corners from a rectangle: vertex 0 top left, 1 top right, 2 bottom left, 3 bottom right
void nglSetQuadRect(uint32_t quad, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1) {
    at<uint32_t>(quad, 0x00) = x0;
    at<uint32_t>(quad, 0x28) = x0;
    at<uint32_t>(quad, 0x04) = y0;
    at<uint32_t>(quad, 0x14) = x1;
    at<uint32_t>(quad, 0x18) = y0;
    at<uint32_t>(quad, 0x2C) = y1;
    at<uint32_t>(quad, 0x3C) = x1;
    at<uint32_t>(quad, 0x40) = y1;
}

// a quad cleared: its first 0x64 bytes zero, every vertex white, texture coordinates (0,0) (1,0) (0,1) (1,1), flags
// 0xc2 and mode 2
void nglInitQuad(uint32_t quad) {
    std::memset(kernel::HostPtr(quad), 0, 0x19 * 4);
    nglSetQuadColor(quad, 0xFFFFFFFF);
    const float one = g(0x0083EB20);
    for (uint32_t i = 0; i < 4; i++) {
        at<float>(Vertex(quad, i), 8) = (i & 1) ? one : 0.0f;
        at<float>(Vertex(quad, i), 0xC) = (i & 2) ? one : 0.0f;
    }
    at<uint32_t>(quad, 0x54) = 0xC2;
    at<uint32_t>(quad, 0x58) = 2;
}

// the current scene's clear color (r, g, b, a)
void nglSetClearColor(uint32_t r, uint32_t gr, uint32_t b, uint32_t a) {
    const uint32_t color = title_global<uint32_t>(kScene) + 0x370;
    at<uint32_t>(color, 0) = r;
    at<uint32_t>(color, 4) = gr;
    at<uint32_t>(color, 8) = b;
    at<uint32_t>(color, 0xC) = a;
}

// a texture by name, from the texture manager (vtable +8)
uint32_t nglFindTexture(uint32_t name) {
    const uint32_t manager = title_global<uint32_t>(kTextureManager);
    const uint32_t vtable = at<uint32_t>(manager, 0);
    return CallRegs(at<uint32_t>(vtable, 8), {{&X86Context::ecx, manager}, {&X86Context::eax, vtable}, {&X86Context::edx, name}}, {name});
}

// a texture released by the texture manager (vtable +0x20, (texture, 0, 0))
uint32_t nglReleaseTexture(uint32_t texture) {
    const uint32_t manager = title_global<uint32_t>(kTextureManager);
    const uint32_t vtable = at<uint32_t>(manager, 0);
    return CallRegs(at<uint32_t>(vtable, 0x20), {{&X86Context::ecx, manager}, {&X86Context::eax, vtable}, {&X86Context::edx, texture}},
                    {texture, 0, 0});
}

// a font by name with its reference count (+0x20) raised; a font not loaded yet is loaded (vtable +0x1c)
uint32_t nglFindFontAddRef(uint32_t name) {
    uint32_t manager = title_global<uint32_t>(kFontManager);
    uint32_t vtable = at<uint32_t>(manager, 0);
    const uint32_t font = CallRegs(at<uint32_t>(vtable, 8), {{&X86Context::ecx, manager}, {&X86Context::eax, vtable}}, {name});
    if (font) {
        at<uint32_t>(font, 0x20) += 1;
        return font;
    }
    manager = title_global<uint32_t>(kFontManager);
    vtable = at<uint32_t>(manager, 0);
    return CallRegs(at<uint32_t>(vtable, 0x1C), {{&X86Context::ecx, manager}, {&X86Context::eax, font}, {&X86Context::edx, vtable}}, {name});
}

// the device's bindings reset: the three bound values cleared, then the device's stream (0x3e75e0, (0, 0, 0)), the
// renderer's state (0x6a6c0) and the device's pixel shader (0x3e6200) reset; the state counter +2. eax the last
// call's
uint32_t nglResetDeviceBindings() {
    title_global<uint32_t>(0x00903C88) = 0;
    title_global<uint32_t>(0x00903C8C) = 0;
    title_global<uint32_t>(0x00903C90) = 0;
    uint32_t eax = CallEax(0x003E75E0, 0, {0, 0, 0});
    eax = CallEax(0x0006A6C0, eax, {});
    eax = CallEax(0x003E6200, eax, {});
    title_global<uint32_t>(0x009028E0) += 2;
    return eax;
}

// a texture locked (the D3D surface +0x30 locked into +0x1c with the given flags); a swizzled texture (+4 bit 8)
// also has its size (+0x10, +0x14) handed to the swizzler at 0x902b38. al 1; eax's upper bytes as the game's code
// leaves them
uint32_t nglTexture_Lock(uint32_t texture, uint32_t flags) {
    CallRegs(0x003EBD40, {{&X86Context::eax, flags}, {&X86Context::ecx, texture + 0x1C}, {&X86Context::edx, at<uint32_t>(texture, 0x30)}},
                            {at<uint32_t>(texture, 0x30), 0, texture + 0x1C, 0, flags});
    uint32_t eax = at<uint32_t>(texture, 4);
    if (eax & 0x100) {
        eax = CallRegs(0x003F9A3E, {{&X86Context::ecx, 0x00902B38}, {&X86Context::eax, at<uint32_t>(texture, 0x14)}},
                       {at<uint32_t>(texture, 0x10), at<uint32_t>(texture, 0x14), 0});
    }
    return (eax & ~0xFFu) | 1;
}

// the renderer's managers (texture 0x009025f0, mesh file 0x00902a84, mesh 0x00902a80), kept and handed out
uint32_t& nglTextureManagerPtr() { return title_global<uint32_t>(kTextureManager); }
uint32_t& nglMeshFileManagerPtr() { return title_global<uint32_t>(0x00902A84); }
uint32_t& nglMeshManagerPtr() { return title_global<uint32_t>(0x00902A80); }

// the current scene's clear depth (+0x364), time (+0x3cc), color write mask (+0x380), light set (+0x314) and flags
// (+4)
void nglSetClearDepth(uint32_t depth) { at<uint32_t>(title_global<uint32_t>(kScene), 0x364) = depth; }
void nglSetSceneTime(uint32_t time) { at<uint32_t>(title_global<uint32_t>(kScene), 0x3CC) = time; }
void nglSetColorWriteMask(uint32_t mask) { at<uint32_t>(title_global<uint32_t>(kScene), 0x380) = mask; }
void nglSetSceneLightSet(uint32_t set) { at<uint32_t>(title_global<uint32_t>(kScene), 0x314) = set; }
void nglSetSceneFlags(uint32_t flags) { at<uint32_t>(title_global<uint32_t>(kScene), 4) = flags; }

// the current scene's render target (+0x2f8); the scene's kind (+8) becomes 6, a scene drawn into a target
void nglSetRenderTarget(uint32_t target) {
    at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8) = target;
    at<uint32_t>(title_global<uint32_t>(kScene), 8) = 6;
}

// a scene made current. Returns the one it replaces
uint32_t nglSetCurrentScene(uint32_t scene) {
    const uint32_t old = title_global<uint32_t>(kScene);
    title_global<uint32_t>(kScene) = scene;
    return old;
}

// the callback run before the buffers are swapped and its argument
void nglSetPreSwapCallback(uint32_t callback, uint32_t data) {
    title_global<uint32_t>(0x009025C0) = callback;
    title_global<uint32_t>(0x009025C4) = data;
}

// a quad's blend mode (+0x58) and its parameter (+0x5c)
void nglSetQuadBlend(uint32_t quad, uint32_t mode, uint32_t param) {
    at<uint32_t>(quad, 0x58) = mode;
    at<uint32_t>(quad, 0x5C) = param;
}

// whether the video mode (0x009028bc) is PAL 50 Hz (1)
uint32_t nglIsPAL50() { return title_global<uint8_t>(0x009028BC) == 1 ? 1 : 0; }

// the next mesh of a mesh file's list (+0x38), and a mesh file's first (+0x138); none for none
uint32_t nglMeshNext(uint32_t mesh) { return mesh ? at<uint32_t>(mesh, 0x38) : 0; }
uint32_t nglMeshFileFirstMesh(uint32_t file) { return file ? at<uint32_t>(file, 0x138) : 0; }

// a node put at the head of the current scene's translucent list (+0x308, its link +4); the count (+0x310) raised
void nglListAddTranslucent(uint32_t node) {
    at<uint32_t>(node, 4) = at<uint32_t>(title_global<uint32_t>(kScene), 0x308);
    at<uint32_t>(title_global<uint32_t>(kScene), 0x308) = node;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x310) += 1;
}

// a shader's program: a pixel shader is its program; a vertex shader its program and its declaration
void nglPixelShader_Init(uint32_t shader, uint32_t program) { at<uint32_t>(shader, 0) = program; }
void nglVertexShader_Init(uint32_t shader, uint32_t declaration, uint32_t program) {
    at<uint32_t>(shader, 0) = program;
    at<uint32_t>(shader, 4) = declaration;
}

// an index buffer (its memory at +0): set, cleared, and locked at a byte offset (the address of that index)
void nglIndexBuffer_Init(uint32_t buffer, uint32_t memory) { at<uint32_t>(buffer, 0) = memory; }
void nglIndexBuffer_Clear(uint32_t buffer) { at<uint32_t>(buffer, 0) = 0; }
uint32_t nglIndexBuffer_Lock(uint32_t buffer, uint32_t offset) { return (offset >> 1) + at<uint32_t>(buffer, 0); }

// a palette's (its entries at +0) entry set
void nglPaletteSetEntry(uint32_t palette, uint32_t index, uint32_t color) { at<uint32_t>(at<uint32_t>(palette, 0), index * 4) = color; }

// the state cache's (ecx) fog enable (+0x8b): when it changes, D3D's fog render state (0x003f8498) is set and its
// dirty bit (0x2000 of 0x003f8320) raised. Returns whether it changed
bool nglStateCache_SetFogEnable(uint32_t cache, uint8_t enable) {
    if (at<uint8_t>(cache, 0x8B) == enable) return false;
    title_global<uint32_t>(0x003F8320) |= 0x2000;
    title_global<uint32_t>(0x003F8498) = enable;
    at<uint8_t>(cache, 0x8B) = enable;
    return true;
}

// a material's texture pointer (+0x18) moved by delta when it is set (a loaded material relocated). Returns it
uint32_t nglMaterial_Relocate(uint32_t material, uint32_t delta) {
    uint32_t texture = at<uint32_t>(material, 0x18);
    if (texture) {
        texture += delta;
        at<uint32_t>(material, 0x18) = texture;
    }
    return texture;
}

// a sphere (its center, three floats, and radius) against the current scene's six frustum planes (+0x270, 16 bytes
// each: the normal and its distance at +0xc): out as soon as it lies wholly behind one. Returns the planes it passed
// (6: in view), and in `last` the last plane's signed distance plus the radius
uint32_t nglSphereInFrustum(const float center[3], float radius, float& last) {
    const uint32_t planes = title_global<uint32_t>(kScene) + 0x270;
    uint32_t i = 0;
    for (; i < 6; i++) {
        const uint32_t plane = planes + i * 0x10;
        const float x = center[0] * at<float>(plane, 0);
        const float y = center[1] * at<float>(plane, 4);
        const float z = center[2] * at<float>(plane, 8);
        float d = x + y;
        d = d + z;
        d = d - at<float>(plane, 0xC);
        d = d + radius;
        last = d;
        if (0.0f > d) break;
    }
    return i;
}

// the scene's matrices marked for working out again (nglUpdateMatrices 0x5fc90 with 1 only sets the scene's +0x3b8),
// or worked out now when marked (with 0)
constexpr uint32_t kUpdateMatrices = 0x0005FC90;

// the current scene's aspect ratio (+0x3bc)
void nglSetAspect(uint32_t aspect) {
    at<uint32_t>(title_global<uint32_t>(kScene), 0x3BC) = aspect;
    Call(kUpdateMatrices, {1});
}

// the current scene's view matrix (+0xd0), worked out first when marked
uint32_t nglGetViewMatrix() {
    if (at<uint8_t>(title_global<uint32_t>(kScene), 0x3B8)) Call(kUpdateMatrices, {0});
    return title_global<uint32_t>(kScene) + 0xD0;
}

// the current scene's camera matrix (+0x150, 16 floats) set
void nglSetViewMatrix(uint32_t matrix) {
    const uint32_t scene = title_global<uint32_t>(kScene);
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(scene, 0x150 + i) = at<uint32_t>(matrix, i);
    Call(kUpdateMatrices, {1});
}

// a quad's texture coordinates: u0, v0 (top left), u1, v1 (bottom right) on its four vertices
void nglSetQuadUV(uint32_t quad, uint32_t u0, uint32_t v0, uint32_t u1, uint32_t v1) {
    at<uint32_t>(quad, 0x08) = u0;
    at<uint32_t>(quad, 0x30) = u0;
    at<uint32_t>(quad, 0x0C) = v0;
    at<uint32_t>(quad, 0x1C) = u1;
    at<uint32_t>(quad, 0x20) = v0;
    at<uint32_t>(quad, 0x34) = v1;
    at<uint32_t>(quad, 0x44) = u1;
    at<uint32_t>(quad, 0x48) = v1;
}

// the current scene's projection made orthographic (+0x300 0, +0x3c0 0) with its near and far planes
void nglSetOrthographic(uint32_t near_plane, uint32_t far_plane) {
    at<uint32_t>(title_global<uint32_t>(kScene), 0x300) = 0;
    at<float>(title_global<uint32_t>(kScene), 0x3C0) = 0.0f;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x3C4) = near_plane;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x3C8) = far_plane;
    Call(kUpdateMatrices, {1});
}

// the current scene's fog: its start (+0x388, at least the near plane +0x3c4), end and two more values
void nglSetFog(float start, uint32_t end, uint32_t b, uint32_t c) {
    const uint32_t scene = title_global<uint32_t>(kScene);
    const float near_plane = at<float>(scene, 0x3C4);
    at<float>(scene, 0x388) = start > near_plane ? start : near_plane;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x38C) = end;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x390) = b;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x394) = c;
}

// the current scene's viewport rectangle (+0x328, four floats)
void nglSetSceneViewportRect(uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1) {
    at<uint32_t>(title_global<uint32_t>(kScene), 0x328) = x0;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x32C) = y0;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x330) = x1;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x334) = y1;
    Call(kUpdateMatrices, {1});
}

// the shaders' clock (0x00901e90) moved on by `dt` (x87), the frame's four shader constants (0x00901ea0) set, and the
// clock made the scene's time. Returns the clock's bits
uint32_t nglAdvanceShaderTime(uint32_t constants, float dt) {
    const float time = float(X87(double(title_global<float>(0x00901E90)) + double(dt)));
    title_global<float>(0x00901E90) = time;
    for (uint32_t i = 0; i < 0x10; i += 4) title_global<uint32_t>(0x00901EA0 + i) = at<uint32_t>(constants, i);
    const uint32_t bits = title_global<uint32_t>(0x00901E90);
    nglSetSceneTime(bits);
    return bits;
}

// a palette's red and blue swapped in each of its `count` 4-byte entries
void nglSwapRedBlue(uint32_t entries, uint32_t count) {
    for (uint32_t i = 0; i < count; i++) {
        const uint8_t r = at<uint8_t>(entries, i * 4);
        at<uint8_t>(entries, i * 4) = at<uint8_t>(entries, i * 4 + 2);
        at<uint8_t>(entries, i * 4 + 2) = r;
    }
}

// the current scene's fog color (+0x3a0, four floats), kept at 0x00901eb0 and copied to `out`. Returns `out`
uint32_t nglGetSceneFogColor(uint32_t out) {
    const uint32_t color = title_global<uint32_t>(kScene) + 0x3A0;
    for (uint32_t i = 0; i < 0x10; i += 4) title_global<uint32_t>(0x00901EB0 + i) = at<uint32_t>(color, i);
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(out, i) = title_global<uint32_t>(0x00901EB0 + i);
    return out;
}

// one of the current scene's matrices (nglGetMatrix 0x61f30: a 16-aligned scratch matrix in the game's frame, the
// matrix's number) copied to `out`. Returns the matrix nglGetMatrix gave
uint32_t nglGetMatrixCopy(uint32_t out, uint32_t which) {
    GuestArray<uint32_t, 16> scratch({});
    const uint32_t matrix = Call(0x00061F30, {scratch.addr(), which});
    for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(out, i) = at<uint32_t>(matrix, i);
    return matrix;
}

// whether a texture is out of date: its frame stamp (+0x2c; for a type 0x10 texture its base's, +0x4c) plus one is
// below the texture manager's frame (0x009028e0, signed). Returns the stamp plus one in `stamp`
bool nglTextureIsStale(uint32_t texture, uint32_t& stamp) {
    if (at<uint8_t>(texture, 4) == 0x10) texture = at<uint32_t>(texture, 0x4C);
    stamp = at<uint32_t>(texture, 0x2C) + 1;
    return int32_t(stamp) < title_global<int32_t>(0x009028E0);
}

// a quad's four vertices turned by `angle` (radians) about (cx, cy): its positions (`field` 0) or texture coordinates
// (8). The sine and cosine are the x87's, stored as floats. Returns the last vertex's c * dy (the game's xmm0)
float nglRotateQuadField(uint32_t quad, uint32_t field, float cx, float cy, float angle) {
    const float s = float(std::sin(double(angle)));
    const float c = float(std::cos(double(angle)));
    float last = 0;
    for (uint32_t i = 0; i < 4; i++) {
        const uint32_t v = quad + i * 0x14 + field;
        const float dx = at<float>(v, 0) - cx;
        const float dy = at<float>(v, 4) - cy;
        float a = c * dx;
        float b = s * dy;
        a = a - b;
        at<float>(v, 0) = a + cx;
        a = s * dx;
        last = c * dy;
        a = a + last;
        at<float>(v, 4) = a + cy;
    }
    return last;
}

// the current scene's fog color (+0x3a0): r, g, b and alpha 1 (the constant at 0x0083eb20)
void nglSetFogColor(uint32_t r, uint32_t g, uint32_t b) {
    const uint32_t color = title_global<uint32_t>(kScene) + 0x3A0;
    at<uint32_t>(color, 0) = r;
    at<uint32_t>(color, 4) = g;
    at<uint32_t>(color, 8) = b;
    at<uint32_t>(color, 0xC) = title_global<uint32_t>(0x0083EB20);
}

// one of the current scene's three callbacks (0 at +0x2e0, 1 at +0x2e8, 2 at +0x2f0) and its argument; any other
// number is ignored
void nglSetSceneCallback(uint32_t which, uint32_t callback, uint32_t data) {
    if (which > 2) return;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x2E0 + which * 8) = callback;
    at<uint32_t>(title_global<uint32_t>(kScene), 0x2E4 + which * 8) = data;
}

// a material's four texture pointers (+0x1c, +0x24, +0x2c, +0x34) moved by delta where set (a loaded material
// relocated). Returns the last
uint32_t nglMaterial_Relocate4(uint32_t material, uint32_t delta) {
    uint32_t p = 0;
    for (uint32_t off = 0x1C; off <= 0x34; off += 8) {
        p = at<uint32_t>(material, off);
        if (p) {
            p += delta;
            at<uint32_t>(material, off) = p;
        }
    }
    return p;
}

// the scene's ambient color (the light state at 0x00902e44, +0x60): r, g, b and alpha the constant at 0x007beb50,
// each clamped between the vectors at 0x007beb20 and 0x007beae0 (maxps, minps). Returns the stored vector
X86Xmm nglSetAmbientColor(uint32_t r, uint32_t gr, uint32_t b) {
    const uint32_t lo = 0x007BEB20, hi = 0x007BEAE0;
    const uint32_t in[4] = {r, gr, b, title_global<uint32_t>(0x007BEB50)};
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) {
        const float f = std::bit_cast<float>(in[i]);
        v.f[i] = sse_min(sse_max(f, at<float>(lo, i * 4)), at<float>(hi, i * 4));
    }
    const uint32_t out = title_global<uint32_t>(0x00902E44) + 0x60;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = v.u[i];
    return v;
}

// a directional light added to a light set: 0x20 bytes of the frame's scratch memory (0x009025a8, 16-aligned): its
// direction (16 bytes copied) and its color with the alpha the constant at 0x007beb50, handed to
// nglLightSetAddLight (0x6f580, type 1). Returns the light (0 when the scratch pointer was 0: nothing added) and the
// eax the game's code leaves in `eax`
uint32_t nglAddDirectionalLight(uint32_t set, uint32_t dir, uint32_t color, uint32_t& eax) {
    X86Context& ctx = *t_ctx;
    const uint32_t light = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = light + 0x20;
    eax = light;
    if (!light) return 0;
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(light, i) = at<uint32_t>(dir, i);
    X86Xmm c;
    for (uint32_t i = 0; i < 4; i++) c.u[i] = at<uint32_t>(color, i * 4);
    const uint32_t alpha = title_global<uint32_t>(0x007BEB50);
    // xmm2: (b, b, alpha, alpha); xmm0: (r, g, b, alpha)
    ctx.xmm[2].u[0] = c.u[2], ctx.xmm[2].u[1] = c.u[2], ctx.xmm[2].u[2] = alpha, ctx.xmm[2].u[3] = alpha;
    c.u[3] = alpha;
    ctx.xmm[0] = c;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = title_global<uint32_t>(0x007BEB50 + i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(light, 0x10 + i * 4) = c.u[i];
    const uint32_t frame = (ctx.esp - 4) & ~15u;
    const uint32_t saved = ctx.esp;
    ctx.esp = frame - 0x20;
    ctx.ecx = at<uint32_t>(color, 0xC), ctx.edx = set;
    eax = Call(0x0006F580, {1, light, set});
    ctx.esp = saved;
    return light;
}

// a packed color (a8r8g8b8) as four floats r, g, b, a, each byte through the x87 times the constant at 0x0083eb30
// (1/255). `out` the four floats (unaligned). Returns the vector (the game's xmm1)
X86Xmm nglColorToVec4(uint32_t out, uint32_t argb) {
    const float scale = g(0x0083EB30);
    const uint32_t bytes[4] = {(argb >> 16) & 0xFF, (argb >> 8) & 0xFF, argb & 0xFF, argb >> 24};
    X86Xmm v;
    for (uint32_t i = 0; i < 4; i++) {
        const float f = float(X87(double(int32_t(bytes[i]))));
        v.f[i] = f * scale;
    }
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = v.u[i];
    return v;
}

// a view depth as the depth buffer's value: clamped to the current scene's near and far planes (+0x3c4, +0x3c8),
// projected by its projection matrix's third and fourth columns (+0x130 the depth's factors, +0x140 the constants),
// z over w, then held between 0 (the constant at 0x0083eafc) and the one at 0x0083eee8. The result is the x87's
float nglDepthToZValue(float depth) {
    const uint32_t scene = title_global<uint32_t>(kScene);
    float d = depth;
    if (at<float>(scene, 0x3C4) > d) d = at<float>(scene, 0x3C4);
    if (d > at<float>(scene, 0x3C8)) d = at<float>(scene, 0x3C8);
    float z = at<float>(scene, 0x138) * d;
    float w = at<float>(scene, 0x13C) * d;
    z = z + at<float>(scene, 0x148);
    w = w + at<float>(scene, 0x14C);
    z = z / w;
    if (0.0f > z) return g(0x0083EAFC);
    if (z > g(0x0083EEE8)) return g(0x0083EEE8);
    return z;
}

// text measured at a size: formatted into 0x400 bytes of the game's frame (vsprintf 0x1eea95, the arguments after
// `fmt` at `va`), then by nglGetTextExtent (0x65f00: font, text, width out, height out, x and y scale). Returns its eax
uint32_t nglMeasureText(uint32_t font, uint32_t w, uint32_t h, uint32_t sx, uint32_t sy, uint32_t fmt, uint32_t va,
                        bool size_order) {
    X86Context& ctx = *t_ctx;
    const uint32_t buf = ctx.esp - 0x400;
    const uint32_t saved = ctx.esp;
    ctx.esp = buf;
    ctx.eax = va, ctx.ecx = fmt, ctx.edx = buf;
    Call(0x001EEA95, {buf, fmt, va});
    ctx.esp = buf - 0xC;
    if (size_order) ctx.eax = w, ctx.ecx = buf, ctx.edx = font;
    else ctx.eax = font, ctx.ecx = w, ctx.edx = buf;
    const uint32_t r = Call(0x00065F00, {font, buf, w, h, sx, sy});
    ctx.esp = saved;
    return r;
}

// a light put on the current light set's lists (0x00902e44: eight list heads): a 0x30-byte node from the frame's
// scratch memory (0x009025a8, 16-aligned; nothing added when the pointer was 0) with the light's type (+0x28), the
// light (+0x2c) and its mask (+0x24); for each of the mask's bits 24 to 31 it goes first on that list (its link at
// +4*i). Returns the node; `edx` the edx the game's code leaves
uint32_t nglLightSetAddLight(uint32_t type, uint32_t light, uint32_t mask, uint32_t& edx) {
    const uint32_t node = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = node + 0x30;
    if (!node) return 0;
    at<uint32_t>(node, 0x2C) = light;
    at<uint32_t>(node, 0x28) = type;
    at<uint32_t>(node, 0x24) = mask;
    for (uint32_t i = 0; i < 8; i++) {
        if (!(mask & (0x01000000u << i))) continue;
        const uint32_t head = at<uint32_t>(title_global<uint32_t>(0x00902E44), i * 4);
        at<uint32_t>(node, i * 4) = head;
        // edx the set, but the old head for the last list (the game's code loads it in edx there)
        edx = i == 7 ? head : title_global<uint32_t>(0x00902E44);
        at<uint32_t>(title_global<uint32_t>(0x00902E44), i * 4) = node;
    }
    return node;
}

// a new light set made current (0x00902e44): 0x70 bytes of the frame's scratch memory (16-aligned; none when the
// pointer was 0) cleared, its eight list heads (+0) pointing at itself, +0x30..+0x4c all pointing at +0x30, its
// ambient color (+0x60) the vector at 0x007beae0. Returns the set
uint32_t nglCreateLightSet() {
    const uint32_t set = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = set + 0x70;
    if (!set) return 0;
    std::memset(kernel::HostPtr(set), 0, 0x70);
    for (uint32_t i = 0; i < 8; i++) at<uint32_t>(set, 0x30 + i * 4) = set + 0x30;
    for (uint32_t i = 0; i < 8; i++) at<uint32_t>(set, i * 4) = set;
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(set, 0x60 + i) = title_global<uint32_t>(0x007BEAE0 + i);
    title_global<uint32_t>(0x00902E44) = set;
    return set;
}

// a light's vector at a world position: a directional light (type 0, +0x28) is its own data (+0x2c, returned, out
// untouched); a point light (type 1) gives out the position minus its data's direction times the constant at
// 0x007bed14, +0x10 the data's next 16 bytes and +0x20, +0x24 the constant at 0x007bed10 (returns out); any other
// type 0
uint32_t nglLightVectorWorld(uint32_t out, uint32_t light, uint32_t pos) {
    const uint32_t type = at<uint32_t>(light, 0x28);
    if (type == 0) return at<uint32_t>(light, 0x2C);
    if (type != 1) return 0;
    const uint32_t data = at<uint32_t>(light, 0x2C);
    const float scale = g(0x007BED14);
    for (uint32_t i = 0; i < 4; i++) {
        const float d = at<float>(data, i * 4) * scale;
        at<float>(out, i * 4) = at<float>(pos, i * 4) - d;
    }
    at<uint32_t>(out, 0x24) = title_global<uint32_t>(0x007BED10);
    at<uint32_t>(out, 0x20) = title_global<uint32_t>(0x007BED10);
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(out, 0x10 + i) = at<uint32_t>(data, 0x10 + i);
    return out;
}

// a point light added to a light set when its sphere (position, radius) is in view (0x29200): 0x30 bytes of the
// frame's scratch memory (16-aligned; none when the pointer was 0): its position (16 bytes copied), its color with
// the alpha the constant at 0x007beb50, its range (+0x20) and radius (+0x24), handed to nglLightSetAddLight (type 0).
// Returns the light, 0 when none was added; `eax` the eax the game's code leaves, `ecx_zero` whether ecx is left
// as the empty scratch pointer's 0x30
uint32_t nglAddPointLight(uint32_t set, uint32_t pos, uint32_t range, uint32_t radius, uint32_t color, uint32_t& eax,
                          bool& ecx_zero) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = (ctx.esp - 4) & ~15u;
    const uint32_t saved = ctx.esp;
    ecx_zero = false;
    ctx.esp = frame - 0x20;
    eax = CallRegs(0x00029200, {{&X86Context::eax, radius}, {&X86Context::esi, pos}}, {pos, radius});
    ctx.esp = saved;
    if (!(eax & 0xFF)) return 0;
    const uint32_t light = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = light + 0x30;
    eax = light;
    if (!light) {
        ecx_zero = true;
        return 0;
    }
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(light, i) = at<uint32_t>(pos, i);
    X86Xmm c;
    for (uint32_t i = 0; i < 4; i++) c.u[i] = at<uint32_t>(color, i * 4);
    const uint32_t alpha = title_global<uint32_t>(0x007BEB50);
    ctx.xmm[2].u[0] = c.u[2], ctx.xmm[2].u[1] = c.u[2], ctx.xmm[2].u[2] = alpha, ctx.xmm[2].u[3] = alpha;
    c.u[3] = alpha;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = title_global<uint32_t>(0x007BEB50 + i * 4);
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(light, 0x10 + i * 4) = c.u[i];
    at<uint32_t>(light, 0x20) = range;
    at<uint32_t>(light, 0x24) = radius;
    ctx.xmm[0].u[0] = radius;
    for (uint32_t i = 1; i < 4; i++) ctx.xmm[0].u[i] = 0;
    ctx.esp = frame - 0x20;
    ctx.ecx = set, ctx.edx = at<uint32_t>(color, 0xC);
    eax = Call(0x0006F580, {0, light, set});
    ctx.esp = saved;
    return light;
}

// a custom node (vtable 0x007bc6a0) put on the current scene's lists: the scene's matrices worked out first
// (nglUpdateMatrices 0x5fc90 with 0), 0x20 bytes of the frame's scratch memory (16-aligned; none when the pointer was
// 0): +0xc 1, +0x10 the draw function, +0x14 its argument, +0x18 and +0x1c the two words at `sort` (the sort key),
// handed to nglListAddNode (0x46cd0). Returns the eax the game's code leaves; `node` the node
uint32_t nglListAddCustomNode(uint32_t fn, uint32_t data, uint32_t sort, uint32_t& node) {
    Call(0x0005FC90, {0});
    node = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = node + 0x20;
    if (!node) return 0;
    at<uint32_t>(node, 0) = 0x007BC6A0;
    at<uint32_t>(node, 0x18) = at<uint32_t>(sort, 0);
    at<uint32_t>(node, 0x1C) = at<uint32_t>(sort, 4);
    at<uint32_t>(node, 0xC) = 1;
    at<uint32_t>(node, 0x10) = fn;
    at<uint32_t>(node, 0x14) = data;
    X86Context& ctx = *t_ctx;
    ctx.eax = node, ctx.ecx = data, ctx.edx = fn;
    return Call(0x00046CD0, {node});
}

// a new scene pushed: 0x3e0 bytes of the frame's scratch memory (16-aligned; none when the pointer was 0), then its
// node list (+0x3d8, 8-aligned after it: two words cleared and a word per list, the count at 0x00902900); linked as
// the current scene's last child (+0x2d8 the first, +0x2dc the last, a child's +0x2d4 the next), or made the root
// (0x009025a0) with no current scene; then set up by nglInitScene (0x62df0, with `kind`). Returns the scene
uint32_t nglPushScene(uint32_t kind) {
    X86Context& ctx = *t_ctx;
    const uint32_t scene = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = scene + 0x3E0;
    if (!scene) return 0;
    const uint32_t list = (scene + 0x3E0 + 7) & ~7u;
    const uint32_t end = list + title_global<uint32_t>(0x00902900) * 4 + 8;
    title_global<uint32_t>(0x009025A8) = end;
    at<uint32_t>(scene, 0x3D8) = list;
    at<uint32_t>(list, 0) = 0;
    at<uint32_t>(list, 4) = 0;
    const uint32_t cur = title_global<uint32_t>(kScene);
    if (cur) {
        const uint32_t last = at<uint32_t>(cur, 0x2DC);
        if (last) at<uint32_t>(last, 0x2D4) = scene;
        else at<uint32_t>(cur, 0x2D8) = scene;
        ctx.eax = title_global<uint32_t>(kScene);
        at<uint32_t>(ctx.eax, 0x2DC) = scene;
    } else {
        ctx.eax = list;
        title_global<uint32_t>(0x009025A0) = scene;
    }
    ctx.ecx = kind, ctx.edx = end;
    const uint32_t saved = ctx.esp;
    ctx.esp -= 4;
    Call(0x00062DF0, {scene, kind});
    ctx.esp = saved;
    return scene;
}

// a point projected (nglProjectPoint 0x62310, into 16 bytes of the game's frame) and its four words copied to `out`.
// Returns the fourth word
uint32_t nglProjectPointCopy(uint32_t out, uint32_t point) {
    X86Context& ctx = *t_ctx;
    const uint32_t local = ((ctx.esp - 4) & ~15u) - 0x10;
    const uint32_t saved = ctx.esp;
    ctx.esp = local;
    ctx.eax = point, ctx.ecx = local;
    const uint32_t p = Call(0x00062310, {local, point});
    ctx.esp = saved;
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(out, i) = at<uint32_t>(p, i);
    return at<uint32_t>(p, 0xC);
}

// the current scene's render target's scale (+0x2f8): its sample scale (nglGetTargetSampleScale 0x73c20, into the
// game's frame) handed with the target to 0x73ce0, which fills `out`. Returns out
uint32_t nglGetSceneTargetScale(uint32_t out) {
    X86Context& ctx = *t_ctx;
    const uint32_t frame = (ctx.esp - 4) & ~15u;
    const uint32_t scene = title_global<uint32_t>(kScene);
    const uint32_t saved = ctx.esp;
    ctx.esp = frame - 0x20;
    ctx.eax = at<uint32_t>(scene, 0x2F8), ctx.ecx = frame - 0x10;
    const uint32_t scale = Call(0x00073C20, {frame - 0x10, ctx.eax});
    ctx.esp = frame - 0x28;
    ctx.eax = scale, ctx.edx = at<uint32_t>(scene, 0x2F8);
    Call(0x00073CE0, {out, ctx.edx, scale});
    ctx.esp = saved;
    return out;
}

// a render state the state cache (thiscall, ecx) keeps at +off (a byte or a word): when the new value differs it is
// put in the push buffer (D3DDevice_SetRenderState_Simple 0x3e89f0: ecx the state's push buffer method, edx the
// value) and kept. Returns whether it changed; `eax` the eax the push leaves
bool nglStateCache_Set(uint32_t cache, uint32_t off, uint32_t method, uint32_t value, bool byte, uint32_t& eax) {
    if (byte ? at<uint8_t>(cache, off) == uint8_t(value) : at<uint32_t>(cache, off) == value) return false;
    const uint32_t v = byte ? uint8_t(value) : value;
    eax = CallRegs(0x003E89F0, {{&X86Context::ecx, method}, {&X86Context::edx, v}}, {});
    if (byte) at<uint8_t>(cache, off) = uint8_t(value);
    else at<uint32_t>(cache, off) = value;
    return true;
}

// a shader's pixel shader program (its first word) set on the device (D3DDevice_SetPixelShader 0x3e77e0, stdcall)
// unless it is the one set last (0x00903c10). Returns the program
uint32_t nglSetPixelShaderProgramCached(uint32_t shader) {
    const uint32_t program = at<uint32_t>(shader, 0);
    if (program == title_global<uint32_t>(0x00903C10)) return program;
    CallEax(0x003E77E0, program, {program});
    title_global<uint32_t>(0x00903C10) = at<uint32_t>(shader, 0);
    return at<uint32_t>(shader, 0);
}

// a shader's vertex shader (+0) and its declaration (+4) set on the device (0x3e6ea0 and 0x3e6f40, stdcall) unless
// both are the ones set last (0x00903c08, 0x00903c0c); the declaration is set again (as 0) when it is the same.
// Returns the vertex shader; `same` whether nothing was set
uint32_t nglSetVertexShaderCached(uint32_t shader, bool& same) {
    const uint32_t vs = at<uint32_t>(shader, 0);
    same = vs == title_global<uint32_t>(0x00903C08) && at<uint32_t>(shader, 4) == title_global<uint32_t>(0x00903C0C);
    if (same) return vs;
    CallEax(0x003E6EA0, vs, {vs, 0});
    const uint32_t decl = at<uint32_t>(shader, 4);
    if (decl == title_global<uint32_t>(0x00903C0C)) {
        CallEax(0x003E6F40, decl, {0, 0});
    } else {
        CallEax(0x003E6F40, decl, {decl, 0});
        title_global<uint32_t>(0x00903C0C) = at<uint32_t>(shader, 4);
    }
    title_global<uint32_t>(0x00903C08) = at<uint32_t>(shader, 0);
    return at<uint32_t>(shader, 0);
}
}  // namespace

// the cdecl ones: the arguments on the stack; eax, ecx and edx as the game's code leaves them
DECOMP_FUNC(00063520) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::nglAddRef(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DE20) {
    ctx.eax = decomp::Arg(ctx, 1), ctx.ecx = decomp::Arg(ctx, 0);
    decomp::nglSetQuadTexture(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DE30) {
    ctx.eax = decomp::Arg(ctx, 1), ctx.ecx = decomp::Arg(ctx, 0);
    decomp::nglSetQuadFlags(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DF20) {
    ctx.eax = decomp::Arg(ctx, 0);
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 1), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::nglSetQuadZ(ctx.eax, decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005E430) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::nglSetClearFlags(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005E490) {
    ctx.eax = (ctx.eax & ~0xFFu) | (decomp::Arg(ctx, 0) & 0xFF), ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::nglSetSceneDepthEnable(uint8_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005E4B0) {
    ctx.eax = (ctx.eax & ~0xFFu) | (decomp::Arg(ctx, 0) & 0xFF), ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::nglSetSceneDepthTest(uint8_t(ctx.eax));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005E730) {
    ctx.eax = decomp::nglPopScene();
    ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005E670) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::Arg(ctx, 1);
    decomp::nglSetEndFrameCallback(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DF90) {
    ctx.eax = decomp::Arg(ctx, 1) * 5, ctx.ecx = decomp::Arg(ctx, 2), ctx.edx = decomp::Arg(ctx, 0);
    decomp::nglSetQuadVertexColor(ctx.edx, decomp::Arg(ctx, 1), ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DEB0) {
    ctx.eax = decomp::Arg(ctx, 1), ctx.ecx = decomp::Arg(ctx, 0);
    decomp::nglSetQuadColor(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DF30) {
    ctx.ecx = decomp::Arg(ctx, 0), ctx.eax = ctx.ecx + decomp::Arg(ctx, 1) * 0x14;
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 3), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::nglSetQuadVertexPos(ctx.ecx, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DF60) {
    ctx.ecx = decomp::Arg(ctx, 0), ctx.eax = ctx.ecx + decomp::Arg(ctx, 1) * 0x14;
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 3), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::nglSetQuadVertexUV(ctx.ecx, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DED0) {
    ctx.eax = decomp::Arg(ctx, 0);
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 4), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.xmm[1].u[0] = decomp::Arg(ctx, 2), ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    ctx.xmm[2].u[0] = decomp::Arg(ctx, 3), ctx.xmm[2].u[1] = ctx.xmm[2].u[2] = ctx.xmm[2].u[3] = 0;
    decomp::nglSetQuadRect(ctx.eax, decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005DDB0) {
    ctx.edx = decomp::Arg(ctx, 0);
    decomp::nglInitQuad(ctx.edx);
    ctx.eax = 0xFFFFFFFF, ctx.ecx = 0;
    ctx.xmm[0] = {};
    ctx.xmm[1].u[0] = decomp::title_global<uint32_t>(0x0083EB20), ctx.xmm[1].u[1] = ctx.xmm[1].u[2] = ctx.xmm[1].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0005EAA0) {
    decomp::nglSetClearColor(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C) + 0x370, ctx.ecx = decomp::Arg(ctx, 2), ctx.edx = decomp::Arg(ctx, 3);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = decomp::Arg(ctx, i);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00063530) {
    ctx.eax = decomp::nglFindTexture(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00063630) {
    ctx.eax = decomp::nglReleaseTexture(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000658C0) {
    ctx.eax = decomp::nglFindFontAddRef(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00064660) {
    ctx.eax = decomp::nglResetDeviceBindings();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(0006A820) {
    ctx.eax = decomp::nglTexture_Lock(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// a texture unlocked: nothing to do on this build
DECOMP_FUNC(0006A860) { decomp::ReturnCdecl(ctx); }

// nothing to do on this build: the renderer's shutdown, the vertex, index and palette buffers' unlocks, the scene
// update and frame begin, and a shader's per-object hook (ret 4)
DECOMP_FUNC(00064570) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00066960) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00073AD0) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(000794A0) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(0007A410) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(0007B1A0) { decomp::ReturnCdecl(ctx); }
DECOMP_FUNC(00080060) { ctx.esp += 4 + 4; }

// the screen's size (640 x 480), and an output wait that is always done (1)
DECOMP_FUNC(00064640) {
    ctx.eax = 0x280;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00064650) {
    ctx.eax = 0x1E0;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0007BE10) {
    ctx.eax = 1;
    decomp::ReturnCdecl(ctx);
}

// the managers: the getters return them in eax; the setters take them on the stack, eax the value
DECOMP_FUNC(000633C0) {
    ctx.eax = decomp::nglTextureManagerPtr();
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000673D0) {
    ctx.eax = decomp::nglMeshFileManagerPtr();
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000673F0) {
    ctx.eax = decomp::nglMeshManagerPtr();
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000633B0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::nglTextureManagerPtr() = ctx.eax;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000673C0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::nglMeshFileManagerPtr() = ctx.eax;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(000673E0) {
    ctx.eax = decomp::Arg(ctx, 0);
    decomp::nglMeshManagerPtr() = ctx.eax;
    decomp::ReturnCdecl(ctx);
}

// the scene's float settings: eax the scene, xmm0 the value as movss leaves it
DECOMP_FUNC(0005E450) {
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C);
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 0), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::nglSetClearDepth(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0005E550) {
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C);
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 0), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    decomp::nglSetSceneTime(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the scene's other settings: eax the value, ecx the scene
DECOMP_FUNC(0005E470) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::nglSetColorWriteMask(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0006F550) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::nglSetSceneLightSet(ctx.eax);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00073AE0) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::nglSetSceneFlags(ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// eax and edx the scene, ecx the target
DECOMP_FUNC(00073A70) {
    ctx.eax = ctx.edx = decomp::title_global<uint32_t>(0x0090259C), ctx.ecx = decomp::Arg(ctx, 0);
    decomp::nglSetRenderTarget(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// ecx the new scene; eax the old one
DECOMP_FUNC(0005E750) {
    ctx.ecx = decomp::Arg(ctx, 0);
    ctx.eax = decomp::nglSetCurrentScene(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// eax the callback, ecx its argument
DECOMP_FUNC(0005E650) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::Arg(ctx, 1);
    decomp::nglSetPreSwapCallback(ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// eax the quad, ecx the mode, edx the parameter
DECOMP_FUNC(0005DE40) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::Arg(ctx, 1), ctx.edx = decomp::Arg(ctx, 2);
    decomp::nglSetQuadBlend(ctx.eax, ctx.ecx, ctx.edx);
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(00064560) {
    ctx.eax = decomp::nglIsPAL50();
    decomp::ReturnCdecl(ctx);
}

DECOMP_FUNC(000674B0) {
    ctx.eax = decomp::nglMeshNext(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00067470) {
    ctx.eax = decomp::nglMeshFileFirstMesh(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// eax the scene, ecx the old head, edx the scene
DECOMP_FUNC(00046CA0) {
    const uint32_t node = decomp::Arg(ctx, 0);
    ctx.ecx = decomp::at<uint32_t>(decomp::title_global<uint32_t>(0x0090259C), 0x308);
    decomp::nglListAddTranslucent(node);
    ctx.eax = ctx.edx = decomp::title_global<uint32_t>(0x0090259C);
    decomp::ReturnCdecl(ctx);
}

// eax the program, ecx the shader
DECOMP_FUNC(00076210) {
    ctx.eax = decomp::Arg(ctx, 1), ctx.ecx = decomp::Arg(ctx, 0);
    decomp::nglPixelShader_Init(ctx.ecx, ctx.eax);
    decomp::ReturnCdecl(ctx);
}
// eax the shader, ecx the program, edx the declaration
DECOMP_FUNC(000761F0) {
    ctx.eax = decomp::Arg(ctx, 0), ctx.ecx = decomp::Arg(ctx, 2), ctx.edx = decomp::Arg(ctx, 1);
    decomp::nglVertexShader_Init(ctx.eax, ctx.edx, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// the index buffer in ecx. Init (memory, size; ret 8): al 1 over the memory's upper bytes; Clear; Lock (offset,
// flags; ret 8): eax the address, edx the memory
DECOMP_FUNC(0007A3C0) {
    ctx.eax = (decomp::Arg(ctx, 0) & ~0xFFu) | 1;
    decomp::nglIndexBuffer_Init(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 8;
}
DECOMP_FUNC(0007A3F0) {
    decomp::nglIndexBuffer_Clear(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0007A400) {
    ctx.edx = decomp::at<uint32_t>(ctx.ecx, 0);
    ctx.eax = decomp::nglIndexBuffer_Lock(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 8;
}

// the palette in ecx, (index, color; ret 8): eax the entries, ecx the color, edx the index
DECOMP_FUNC(0007B1B0) {
    const uint32_t palette = ctx.ecx;
    ctx.eax = decomp::at<uint32_t>(palette, 0), ctx.ecx = decomp::Arg(ctx, 1), ctx.edx = decomp::Arg(ctx, 0);
    decomp::nglPaletteSetEntry(palette, ctx.edx, ctx.ecx);
    ctx.esp += 4 + 8;
}

// the cache in ecx, the flag on the stack (ret 4): al the flag, edx the flag widened when it changed
DECOMP_FUNC(00046D50) {
    const uint8_t enable = uint8_t(decomp::Arg(ctx, 0));
    ctx.eax = (ctx.eax & ~0xFFu) | enable;
    if (decomp::nglStateCache_SetFogEnable(ctx.ecx, enable)) ctx.edx = enable;
    ctx.esp += 4 + 4;
}

// (material, delta; ret 8): ecx the material, eax the pointer, edx the delta when it was moved
DECOMP_FUNC(0004DFB0) {
    ctx.ecx = decomp::Arg(ctx, 0);
    if (decomp::at<uint32_t>(ctx.ecx, 0x18)) ctx.edx = decomp::Arg(ctx, 1);
    ctx.eax = decomp::nglMaterial_Relocate(ctx.ecx, decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// the vertex buffer in ecx: its D3D buffer (+8)
DECOMP_FUNC(00066A10) {
    ctx.eax = decomp::at<uint32_t>(ctx.ecx, 8);
    decomp::ReturnCdecl(ctx);
}

// (center, radius; cdecl): al whether in view (eax 0 or 1), ecx the last plane's distance, edx the center's z,
// xmm0 the last distance plus the radius
DECOMP_FUNC(00029200) {
    const uint32_t center = decomp::Arg(ctx, 0);
    const float c[3] = {decomp::at<float>(center, 0), decomp::at<float>(center, 4), decomp::at<float>(center, 8)};
    float last = 0;
    const uint32_t passed = decomp::nglSphereInFrustum(c, decomp::ArgF(ctx, 1), last);
    ctx.eax = passed == 6 ? 1 : 0;
    ctx.ecx = decomp::title_global<uint32_t>(0x0090259C) + 0x27C + passed * 0x10;
    ctx.edx = decomp::at<uint32_t>(center, 8);
    ctx.xmm[0].u[0] = decomp::Bits(last), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// the managers' deleting destructors: the manager in ecx, the flags on the stack (ret 4); eax the manager
DECOMP_FUNC(000641A0) {  // nglTextureManager_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00063D60, 0x008381CC);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000641D0) {  // nglPaletteManager_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00069C60, 0x007BC91C);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(000667A0) {  // nglFontManager_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00069C60, 0x007BD0D4);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0006A220) {  // nglMeshFileManager_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00069C60, 0x00838270);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0006A250) {  // nglMeshManager_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00069CA0, 0x00838228);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0006A280) {  // nglSection3Manager_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00069CA0, 0x007BDF30);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(0007AF30) {  // nglMeshFileCache_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00069C60, 0x007C1260);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00085A10) {  // AnimManager2c9c_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00083C60, 0x008381F0);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00085A40) {  // AnimManager2ce8_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00083CA0, 0x00838160);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00085A70) {  // AnimManager2d34_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00083C60, 0x008380F4);
    ctx.esp += 4 + 4;
}
DECOMP_FUNC(00085AA0) {  // AnimManager2d80_DeletingDtor
    ctx.eax = decomp::Manager_DeletingDtor(ctx.ecx, decomp::Arg(ctx, 0), 0x00083CA0, 0x00838294);
    ctx.esp += 4 + 4;
}

// the scene setters ending in nglUpdateMatrices(1): the game jumps there with its argument slot made 1; eax the scene
DECOMP_FUNC(00061CC0) {  // nglSetAspect (aspect; cdecl)
    const uint32_t aspect = decomp::Arg(ctx, 0);
    kernel::W32(ctx.esp + 4, 1);
    decomp::nglSetAspect(aspect);
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C);
    ctx.xmm[0].u[0] = aspect, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00061D90) {  // nglSetViewMatrix (matrix; cdecl): ecx 0 after the copy
    const uint32_t matrix = decomp::Arg(ctx, 0);
    kernel::W32(ctx.esp + 4, 1);
    decomp::nglSetViewMatrix(matrix);
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C), ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00061D40) {  // nglSetOrthographic (near, far; cdecl): ecx 1 (its pop), xmm0 the far plane
    decomp::nglSetOrthographic(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C), ctx.ecx = 1;
    ctx.edx = ctx.eax;
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 1), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00061940) {  // nglSetSceneViewportRect (x0, y0, x1, y1; cdecl): ecx 1, edx the scene, xmm0 y1
    decomp::nglSetSceneViewportRect(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C), ctx.ecx = 1, ctx.edx = ctx.eax;
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 3), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// nglGetViewMatrix: eax the matrix
DECOMP_FUNC(00062250) {
    ctx.eax = decomp::nglGetViewMatrix();
    decomp::ReturnCdecl(ctx);
}

// nglSetQuadUV (quad, u0, v0, u1, v1; cdecl): eax the quad, xmm0 v1, xmm1 v0, xmm2 u1
DECOMP_FUNC(0005DE60) {
    decomp::nglSetQuadUV(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3), decomp::Arg(ctx, 4));
    ctx.eax = decomp::Arg(ctx, 0);
    const uint32_t lanes[3] = {decomp::Arg(ctx, 4), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3)};
    for (int r = 0; r < 3; r++) ctx.xmm[r].u[0] = lanes[r], ctx.xmm[r].u[1] = 0, ctx.xmm[r].u[2] = 0, ctx.xmm[r].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// nglSetFog (start, end, b, c; cdecl): eax, ecx and edx the scene, xmm0 c
DECOMP_FUNC(0005E4D0) {
    decomp::nglSetFog(decomp::ArgF(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), decomp::Arg(ctx, 3));
    ctx.eax = ctx.ecx = ctx.edx = decomp::title_global<uint32_t>(0x0090259C);
    ctx.xmm[0].u[0] = decomp::Arg(ctx, 3), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// nglAdvanceShaderTime (constants, dt; cdecl): ecx the clock's bits (its pop), eax the scene and xmm0 the clock (as
// nglSetSceneTime leaves them), edx the last constant
DECOMP_FUNC(00045640) {
    const uint32_t constants = decomp::Arg(ctx, 0);
    const uint32_t bits = decomp::nglAdvanceShaderTime(constants, decomp::ArgF(ctx, 1));
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C), ctx.ecx = bits, ctx.edx = decomp::at<uint32_t>(constants, 0xC);
    ctx.xmm[0].u[0] = bits, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}

// nglSwapRedBlue (entries, count; cdecl): eax the count (0 when none), ecx the entries, dl the last red
DECOMP_FUNC(0007B220) {
    const uint32_t entries = decomp::Arg(ctx, 0), count = decomp::Arg(ctx, 1);
    decomp::nglSwapRedBlue(entries, count);
    ctx.eax = count;
    if (count) {
        ctx.ecx = entries;
        ctx.edx = (ctx.edx & ~0xFFu) | decomp::at<uint8_t>(entries, (count - 1) * 4 + 2);
    }
    decomp::ReturnCdecl(ctx);
}

// nglGetSceneFogColor (out; cdecl): eax and edx `out`, ecx the last value
DECOMP_FUNC(000456F0) {
    ctx.eax = ctx.edx = decomp::nglGetSceneFogColor(decomp::Arg(ctx, 0));
    ctx.ecx = decomp::title_global<uint32_t>(0x00901EBC);
    decomp::ReturnCdecl(ctx);
}

// nglGetMatrixCopy (out, which; cdecl): eax the matrix copied, ecx 0
DECOMP_FUNC(00062D80) {
    ctx.eax = decomp::nglGetMatrixCopy(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.ecx = 0;
    decomp::ReturnCdecl(ctx);
}

// nglTextureIsStale (texture; cdecl): al the answer over the stamp plus one, ecx the answer, edx the manager's frame
DECOMP_FUNC(00063600) {
    uint32_t stamp = 0;
    const bool stale = decomp::nglTextureIsStale(decomp::Arg(ctx, 0), stamp);
    ctx.eax = (stamp & ~0xFFu) | (stale ? 1u : 0u);
    ctx.ecx = stale ? 1 : 0;
    ctx.edx = decomp::title_global<uint32_t>(0x009028E0);
    decomp::ReturnCdecl(ctx);
}

// nglRotateQuadVerts and nglRotateQuad (quad, cx, cy, angle; cdecl): eax past the last vertex's field, ecx 0, xmm0
// the last c * dy
static void RotateQuadWrapper(X86Context& ctx, uint32_t field) {
    const uint32_t quad = decomp::Arg(ctx, 0);
    const float last = decomp::nglRotateQuadField(quad, field, decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3));
    ctx.eax = quad + 4 * 0x14 + (field ? field + 4 : 0), ctx.ecx = 0;
    ctx.xmm[0].u[0] = decomp::Bits(last), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0005DFB0) { RotateQuadWrapper(ctx, 0); }
DECOMP_FUNC(0005E110) { RotateQuadWrapper(ctx, 8); }

// nglSetFogColor (r, g, b; cdecl): eax the color, ecx b, edx alpha, xmm0 the four
DECOMP_FUNC(0005EB60) {
    decomp::nglSetFogColor(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C) + 0x3A0;
    ctx.ecx = decomp::Arg(ctx, 2), ctx.edx = decomp::title_global<uint32_t>(0x0083EB20);
    for (int i = 0; i < 4; i++) ctx.xmm[0].u[i] = decomp::at<uint32_t>(ctx.eax, i * 4);
    decomp::ReturnCdecl(ctx);
}

// nglSetSceneCallback (which, callback, data; cdecl): the registers as each case leaves them; eax which - 2 when ignored
DECOMP_FUNC(0005E5C0) {
    const uint32_t which = decomp::Arg(ctx, 0), callback = decomp::Arg(ctx, 1), data = decomp::Arg(ctx, 2);
    decomp::nglSetSceneCallback(which, callback, data);
    const uint32_t scene = decomp::title_global<uint32_t>(0x0090259C);
    if (which == 0) ctx.edx = scene, ctx.eax = callback, ctx.ecx = data;
    else if (which == 1) ctx.ecx = scene, ctx.edx = callback, ctx.eax = data;
    else if (which == 2) ctx.eax = scene, ctx.ecx = callback, ctx.edx = data;
    else ctx.eax = which - 2;
    decomp::ReturnCdecl(ctx);
}

// nglMaterial_Relocate4 (ecx the material, delta; ret 4): eax the last pointer, edx the delta
DECOMP_FUNC(0004EA50) {
    ctx.edx = decomp::Arg(ctx, 0);
    ctx.eax = decomp::nglMaterial_Relocate4(ctx.ecx, ctx.edx);
    ctx.esp += 4 + 4;
}

// nglSetAmbientColor (r, g, b; cdecl): eax the stored color, ecx and edx its last two lanes, xmm0 the color, xmm1
// the upper bound, xmm2 (b, b, alpha, alpha)
DECOMP_FUNC(0006F8D0) {
    const uint32_t b = decomp::Arg(ctx, 2);
    const X86Xmm v = decomp::nglSetAmbientColor(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), b);
    ctx.eax = decomp::title_global<uint32_t>(0x00902E44) + 0x60;
    ctx.ecx = v.u[2], ctx.edx = v.u[3];
    ctx.xmm[0] = v;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = decomp::title_global<uint32_t>(0x007BEAE0 + i * 4);
    const uint32_t alpha = decomp::title_global<uint32_t>(0x007BEB50);
    ctx.xmm[2].u[0] = b, ctx.xmm[2].u[1] = b, ctx.xmm[2].u[2] = alpha, ctx.xmm[2].u[3] = alpha;
    decomp::ReturnCdecl(ctx);
}

// nglAddDirectionalLight (set, direction, color; cdecl): eax as the game's code leaves it
DECOMP_FUNC(0006F960) {
    uint32_t eax = 0;
    if (!decomp::nglAddDirectionalLight(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2), eax)) ctx.ecx = 0x20;
    ctx.eax = eax;
    decomp::ReturnCdecl(ctx);
}

// nglColorToVec4 (out, color; cdecl): eax the out, ecx and edx the green and blue bytes, xmm0 the scale, xmm1 the
// vector
DECOMP_FUNC(0006E780) {
    const uint32_t out = decomp::Arg(ctx, 0), argb = decomp::Arg(ctx, 1);
    ctx.xmm[1] = decomp::nglColorToVec4(out, argb);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = decomp::title_global<uint32_t>(0x0083EB30);
    ctx.eax = out, ctx.ecx = (argb >> 8) & 0xFF, ctx.edx = argb & 0xFF;
    decomp::ReturnCdecl(ctx);
}

// nglDepthToZValue (depth; cdecl): the result on the x87 stack; eax the scene, xmm0 z over w, xmm1 0
DECOMP_FUNC(0006E860) {
    using decomp::at;
    const float z = decomp::nglDepthToZValue(decomp::ArgF(ctx, 0));
    ctx.eax = decomp::title_global<uint32_t>(0x0090259C);
    float d = decomp::ArgF(ctx, 0);
    if (at<float>(ctx.eax, 0x3C4) > d) d = at<float>(ctx.eax, 0x3C4);
    if (d > at<float>(ctx.eax, 0x3C8)) d = at<float>(ctx.eax, 0x3C8);
    float pz = at<float>(ctx.eax, 0x138) * d;
    float pw = at<float>(ctx.eax, 0x13C) * d;
    pz = pz + at<float>(ctx.eax, 0x148);
    pw = pw + at<float>(ctx.eax, 0x14C);
    ctx.xmm[0].f[0] = pz / pw, ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].u[i] = 0;
    x87_push(ctx, z);
    decomp::ReturnCdecl(ctx);
}

// nglGetTextExtentf (font, width out, height out, fmt, ...; cdecl) at scale 1: eax as nglGetTextExtent leaves it
DECOMP_FUNC(000662C0) {
    using decomp::Arg;
    ctx.eax = decomp::nglMeasureText(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), 0x3F800000, 0x3F800000, Arg(ctx, 3), ctx.esp + 0x14,
                                     false);
    decomp::ReturnCdecl(ctx);
}

// nglGetTextSizef (font, width out, height out, x scale, y scale, fmt, ...; cdecl): eax as nglGetTextExtent leaves it
DECOMP_FUNC(00066310) {
    using decomp::Arg;
    ctx.eax = decomp::nglMeasureText(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), Arg(ctx, 5), ctx.esp + 0x1C,
                                     true);
    decomp::ReturnCdecl(ctx);
}

// nglLightSetAddLight (type, light, mask; cdecl): eax the node, ecx the mask (the light set when bit 31 is set; 0x30
// with no node)
DECOMP_FUNC(0006F580) {
    const uint32_t mask = decomp::Arg(ctx, 2);
    uint32_t edx = decomp::Arg(ctx, 0);
    ctx.eax = decomp::nglLightSetAddLight(edx, decomp::Arg(ctx, 1), mask, edx);
    if (ctx.eax) {
        ctx.ecx = (mask & 0x80000000u) ? decomp::title_global<uint32_t>(0x00902E44) : mask;
        ctx.edx = edx;
    } else {
        ctx.ecx = 0x30;
    }
    decomp::ReturnCdecl(ctx);
}

// nglCreateLightSet: eax and edx the set; ecx the ambient color's second lane (unchanged with none)
DECOMP_FUNC(0006F7C0) {
    ctx.eax = decomp::nglCreateLightSet();
    ctx.edx = ctx.eax;
    if (ctx.eax) ctx.ecx = decomp::title_global<uint32_t>(0x007BEAE4);
    decomp::ReturnCdecl(ctx);
}

// nglLightVectorWorld (out, light, position; cdecl): for a point light ecx its data's last word, edx out + 0x10, xmm0
// the constant at 0x007bed10 and xmm1 the scaled direction
DECOMP_FUNC(0006F850) {
    using decomp::at;
    const uint32_t out = decomp::Arg(ctx, 0), light = decomp::Arg(ctx, 1);
    const uint32_t type = at<uint32_t>(light, 0x28);
    ctx.ecx = light;
    ctx.eax = decomp::nglLightVectorWorld(out, light, decomp::Arg(ctx, 2));
    if (type == 1) {
        const uint32_t data = at<uint32_t>(light, 0x2C);
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[1].f[i] = at<float>(data, i * 4) * decomp::g(0x007BED14);
        ctx.xmm[0].u[0] = decomp::title_global<uint32_t>(0x007BED10), ctx.xmm[0].u[1] = 0, ctx.xmm[0].u[2] = 0, ctx.xmm[0].u[3] = 0;
        ctx.ecx = at<uint32_t>(data, 0x1C);
        ctx.edx = out + 0x10;
    }
    decomp::ReturnCdecl(ctx);
}

// nglAddPointLight (set, position, range, radius, color; cdecl): eax as the game's code leaves it
DECOMP_FUNC(0006F9F0) {
    using decomp::Arg;
    uint32_t eax = 0;
    bool ecx_zero = false;
    decomp::nglAddPointLight(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4), eax, ecx_zero);
    if (ecx_zero) ctx.ecx = 0x30;
    ctx.eax = eax;
    decomp::ReturnCdecl(ctx);
}

// nglListAddCustomNode (draw function, argument, sort key; cdecl): eax as nglListAddNode leaves it (0 with no node,
// ecx 0x20); ecx the node
DECOMP_FUNC(00062A10) {
    using decomp::Arg;
    uint32_t node = 0;
    ctx.eax = decomp::nglListAddCustomNode(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), node);
    ctx.ecx = node ? node : 0x20;
    decomp::ReturnCdecl(ctx);
}

// nglPushScene (kind; cdecl): eax the scene (0 with none)
DECOMP_FUNC(00062FC0) {
    ctx.eax = decomp::nglPushScene(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglProjectPointCopy (out, point; cdecl): eax the fourth word, edx out
DECOMP_FUNC(00062DB0) {
    const uint32_t out = decomp::Arg(ctx, 0);
    ctx.eax = decomp::nglProjectPointCopy(out, decomp::Arg(ctx, 1));
    ctx.edx = out;
    decomp::ReturnCdecl(ctx);
}

// nglGetSceneTargetScale (out; cdecl): eax out
DECOMP_FUNC(00073E90) {
    ctx.eax = decomp::nglGetSceneTargetScale(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
namespace {
// a state cache setter (thiscall, the value on the stack, ret 4): changed, ecx the method and edx the value pushed and
// eax the push's; unchanged, a word setter leaves the kept value in eax
void StateCacheSetter(X86Context& ctx, uint32_t off, uint32_t method, bool byte) {
    const uint32_t value = decomp::Arg(ctx, 0);
    uint32_t eax = ctx.eax;
    if (decomp::nglStateCache_Set(ctx.ecx, off, method, value, byte, eax)) {
        ctx.ecx = method;
        ctx.edx = byte ? uint8_t(value) : value;
    } else if (!byte) {
        eax = value;
    }
    ctx.eax = eax;
    ctx.esp += 4 + 4;
}
}  // namespace

// nglStateCache_SetAlphaTestEnable, SetAlphaFunc, SetAlphaRef, SetBlendEnable, SetSrcBlend, SetDestBlend, SetBlendOp
DECOMP_FUNC(00047DC0) { StateCacheSetter(ctx, 0x50, 0x40300, true); }
DECOMP_FUNC(00047DF0) { StateCacheSetter(ctx, 0x54, 0x4033C, false); }
DECOMP_FUNC(00047E20) { StateCacheSetter(ctx, 0x58, 0x40340, false); }
DECOMP_FUNC(00047E50) { StateCacheSetter(ctx, 0x5C, 0x40304, true); }
DECOMP_FUNC(00048FD0) { StateCacheSetter(ctx, 0x60, 0x40344, false); }
DECOMP_FUNC(00049000) { StateCacheSetter(ctx, 0x64, 0x40348, false); }
DECOMP_FUNC(00049030) { StateCacheSetter(ctx, 0x70, 0x40350, false); }

// nglStateCache_SetBlendColor (thiscall, the color on the stack): also kept at 0x003f8454 when it changes; eax
// unchanged when it does not
DECOMP_FUNC(00076050) {
    const uint32_t value = decomp::Arg(ctx, 0);
    uint32_t eax = ctx.eax;
    if (decomp::nglStateCache_Set(ctx.ecx, 0x6C, 0x4034C, value, false, eax)) {
        decomp::title_global<uint32_t>(0x003F8454) = value;
        ctx.ecx = 0x4034C;
        ctx.edx = value;
    }
    ctx.eax = eax;
    ctx.esp += 4 + 4;
}

// nglSetPixelShaderProgramCached (shader; cdecl): eax the program; ecx the one set last when unchanged
DECOMP_FUNC(000760A0) {
    const uint32_t last = decomp::title_global<uint32_t>(0x00903C10);
    const bool same = decomp::at<uint32_t>(decomp::Arg(ctx, 0), 0) == last;
    ctx.eax = decomp::nglSetPixelShaderProgramCached(decomp::Arg(ctx, 0));
    if (same) ctx.ecx = last;
    decomp::ReturnCdecl(ctx);
}

// nglSetVertexShaderCached (shader; cdecl): eax the vertex shader; ecx the declaration when nothing was set
DECOMP_FUNC(000760C0) {
    bool same = false;
    const uint32_t shader = decomp::Arg(ctx, 0);
    ctx.eax = decomp::nglSetVertexShaderCached(shader, same);
    if (same) ctx.ecx = decomp::at<uint32_t>(shader, 4);
    decomp::ReturnCdecl(ctx);
}
namespace decomp {
namespace {

// a call that leaves eax, ecx and edx as the callee leaves them (the game's code hands them on); esp put back, so a
// callee that removes its own arguments (stdcall) is called the same way
uint32_t CallLeave(uint32_t fn, std::initializer_list<RegArg> regs, std::initializer_list<uint32_t> args) {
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

constexpr uint32_t kVertexBufferUnlock = 0x00066960;  // a dynamic vertex buffer's unlock (thiscall; empty here)
}  // namespace

// a bump allocation from one of the renderer's arenas (its next free address kept at `next`): the address rounded
// up to `align` (a power of two), the arena moved past `size` bytes. Returns the address
uint32_t nglArenaAlloc(uint32_t next, uint32_t size, uint32_t align) {
    const uint32_t p = (title_global<uint32_t>(next) + align - 1) & ~(align - 1);
    title_global<uint32_t>(next) = p + size;
    return p;
}

// the dynamic vertex buffer's frame end (ecx the buffer): its counts (+0x20..+0x2c) cleared, its half (+0x30)
// flipped, and the buffer at +0x38 unlocked
void nglDynamicVB_EndFrame(uint32_t vb) {
    at<uint32_t>(vb, 0x24) = 0;
    at<uint32_t>(vb, 0x28) = 0;
    at<uint32_t>(vb, 0x20) = 0;
    at<uint32_t>(vb, 0x2C) = 0;
    at<uint32_t>(vb, 0x30) ^= 1;
    CallReg(&X86Context::ecx, vb + 0x38, kVertexBufferUnlock, {});
}

// room for `count` more quads in the quad batch (used 0x00909f48, room 0x00909f34): with no room the current vertex
// buffer (0x00909f20, by 0x00909f2c) is unlocked, the batch marked full (0x00909f44) and 0 returned; otherwise the
// count is kept (0x00909f30) and the write pointer (0x00909f3c) returned
uint32_t nglQuadBatch_Reserve(uint32_t count) {
    if (int32_t(title_global<uint32_t>(0x00909F48) + count) > title_global<int32_t>(0x00909F34)) {
        const uint32_t vb = title_global<uint32_t>(0x00909F20 + title_global<uint32_t>(0x00909F2C) * 4);
        CallReg(&X86Context::ecx, vb, kVertexBufferUnlock, {});
        title_global<uint32_t>(0x00909F44) = 1;
        return 0;
    }
    title_global<uint32_t>(0x00909F30) = count;
    return title_global<uint32_t>(0x00909F3C);
}

// `size` bytes copied into an index buffer (its memory at +0) at byte offset `offset` / 2, words first, then the
// last bytes (forward, as rep movsd and rep movsb)
void nglIndexBuffer_Write(uint32_t buffer, uint32_t src, uint32_t size, uint32_t offset) {
    uint32_t dst = (offset >> 1) + at<uint32_t>(buffer, 0);
    for (uint32_t i = size >> 2; i; i--, src += 4, dst += 4) at<uint32_t>(dst, 0) = at<uint32_t>(src, 0);
    for (uint32_t i = size & 3; i; i--, src++, dst++) at<uint8_t>(dst, 0) = at<uint8_t>(src, 0);
}

// a light's value at a position (its type at +0x28, data at +0x2c): a point light (type 0) evaluated into `out` by
// nglEvalPointLight (0x6ffc0, cdecl (out, data, position)) and `out` returned; a constant light (type 1) its data;
// any other 0
uint32_t nglEvalLight(uint32_t out, uint32_t light, uint32_t position) {
    const uint32_t type = at<uint32_t>(light, 0x28);
    if (type == 0) {
        CallLeave(0x0006FFC0, {}, {out, at<uint32_t>(light, 0x2C), position});
        return out;
    }
    if (type == 1) return at<uint32_t>(light, 0x2C);
    return 0;
}
}  // namespace

// the arenas' allocations (size, align; cdecl): the scene arena 0x009025a8, the GPU frame arena 0x00903c50, the
// scratch frame arena 0x00903c34. eax the address, ecx the size, edx the arena's new next
static void ArenaAllocWrapper(X86Context& ctx, uint32_t next) {
    const uint32_t size = decomp::Arg(ctx, 0);
    ctx.eax = decomp::nglArenaAlloc(next, size, decomp::Arg(ctx, 1));
    ctx.ecx = size, ctx.edx = ctx.eax + size;
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0001B930) { ArenaAllocWrapper(ctx, 0x009025A8); }  // nglAllocSceneMemory
DECOMP_FUNC(00066AD0) { ArenaAllocWrapper(ctx, 0x00903C50); }  // nglAllocFrameGpu
DECOMP_FUNC(00077B30) { ArenaAllocWrapper(ctx, 0x00903C34); }  // nglAllocFrameScratch

// nglDynamicVB_EndFrame (ecx the buffer): eax 0, ecx the buffer + 0x38
DECOMP_FUNC(00066F20) {
    const uint32_t vb = ctx.ecx;
    decomp::nglDynamicVB_EndFrame(vb);
    ctx.eax = 0, ctx.ecx = vb + 0x38;
    decomp::ReturnCdecl(ctx);
}

// nglQuadBatch_Reserve (count; cdecl): eax the write pointer or 0; ecx and edx as each path leaves them
DECOMP_FUNC(0009D200) {
    const uint32_t count = decomp::Arg(ctx, 0);
    const uint32_t used = decomp::title_global<uint32_t>(0x00909F48) + count, room = decomp::title_global<uint32_t>(0x00909F34);
    const uint32_t which = decomp::title_global<uint32_t>(0x00909F2C);
    ctx.eax = decomp::nglQuadBatch_Reserve(count);
    if (int32_t(used) > int32_t(room)) {
        ctx.ecx = decomp::title_global<uint32_t>(0x00909F20 + which * 4), ctx.edx = which;
    } else {
        ctx.ecx = used, ctx.edx = room;
    }
    decomp::ReturnCdecl(ctx);
}

// nglIndexBuffer_Write (ecx the buffer; src, size, offset; ret 0xc): eax the size, ecx 0, edx the buffer's memory
DECOMP_FUNC(0007A420) {
    const uint32_t buffer = ctx.ecx, size = decomp::Arg(ctx, 1);
    decomp::nglIndexBuffer_Write(buffer, decomp::Arg(ctx, 0), size, decomp::Arg(ctx, 2));
    ctx.eax = size, ctx.ecx = 0, ctx.edx = decomp::at<uint32_t>(buffer, 0);
    ctx.esp += 4 + 0xC;
}

// nglEvalLight (out, light, position; cdecl): ecx the light unless a point light was evaluated (then as
// nglEvalPointLight leaves ecx and edx)
DECOMP_FUNC(00070120) {
    const uint32_t light = decomp::Arg(ctx, 1);
    ctx.ecx = light;
    ctx.eax = decomp::nglEvalLight(decomp::Arg(ctx, 0), light, decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}
namespace decomp {

// a quad's four vertex positions scaled about (cx, cy) by (sx, sy): x = (x - cx) * sx + cx, y likewise
void nglScaleQuadVerts(uint32_t quad, float cx, float cy, float sx, float sy) {
    for (uint32_t i = 0; i < 4; i++) {
        float x = at<float>(quad, i * 0x14) - cx;
        x = x * sx;
        at<float>(quad, i * 0x14) = x + cx;
        float y = at<float>(quad, i * 0x14 + 4) - cy;
        y = y * sy;
        at<float>(quad, i * 0x14 + 4) = y + cy;
    }
}

// the mesh being built's (0x00902920) bounding sphere: its center (four words) at +0x20 and radius at +0x30, and
// the same into each of its sections (+8 the count, +0xc the list of 8-byte entries, the section at +4: center at
// +0x10, radius at +0x20). Returns the count of sections
uint32_t nglMeshBuilder_SetBounds(uint32_t sphere, uint32_t radius) {
    uint32_t mesh = title_global<uint32_t>(0x00902920);
    for (uint32_t i = 0; i < 0x10; i += 4) at<uint32_t>(mesh, 0x20 + i) = at<uint32_t>(sphere, i);
    at<uint32_t>(title_global<uint32_t>(0x00902920), 0x30) = radius;
    uint32_t i = 0;
    for (; i < at<uint32_t>(title_global<uint32_t>(0x00902920), 8); i++) {
        mesh = title_global<uint32_t>(0x00902920);
        const uint32_t section = at<uint32_t>(at<uint32_t>(mesh, 0xC), i * 8 + 4);
        for (uint32_t k = 0; k < 0x10; k += 4) at<uint32_t>(section, 0x10 + k) = at<uint32_t>(sphere, k);
        at<uint32_t>(at<uint32_t>(at<uint32_t>(title_global<uint32_t>(0x00902920), 0xC), i * 8 + 4), 0x20) = radius;
    }
    return i;
}

// a vertex buffer (ecx; its D3D buffer at +8) locked (0x3ebb30, stdcall (buffer, 0x20)). Returns the address of
// byte `offset`
uint32_t nglLockVertexBuffer(uint32_t vb, uint32_t offset) {
    return CallLeave(0x003EBB30, {}, {at<uint32_t>(vb, 8), 0x20}) + offset;
}

// a vertex writer (esi) set up on a mesh's section (edi; its vertex data at +4): the data's vertex buffer (+0x44)
// locked first unless its flags (+0x24) have 0x40000 (already memory); the writer's vtable 0x0083273c, its count 0
// and its section. Returns the writer
uint32_t nglVertexWriter_Init(uint32_t writer, uint32_t section) {
    const uint32_t data = at<uint32_t>(section, 4);
    if (!(at<uint32_t>(data, 0x24) & 0x40000)) {
        const uint32_t p = CallLeave(0x00066940, {{&X86Context::ecx, data + 0x44}}, {0, 0});
        t_ctx->ecx = at<uint32_t>(section, 4);
        at<uint32_t>(t_ctx->ecx, 0x44) = p;
    }
    at<uint32_t>(writer, 4) = 0;
    at<uint32_t>(writer, 8) = section;
    at<uint32_t>(writer, 0) = 0x0083273C;
    return writer;
}

// a skip list's random level (its random bits at `bits`, the pairs left in them at `left`): one level more for each
// pair of zero bits taken from the bottom, new bits (rand 0x1efcc0, 7 pairs) when they run out; at most 15
uint32_t nglSkipList_RandomLevel(uint32_t bits, uint32_t left) {
    uint32_t level = 0;
    uint32_t pair;
    do {
        const int32_t v = at<int32_t>(bits, 0);
        pair = uint32_t(v) & 3;
        if (pair == 0) level++;
        at<int32_t>(bits, 0) = v >> 2;
        if (--at<uint32_t>(left, 0) == 0) {
            at<uint32_t>(bits, 0) = CallLeave(0x001EFCC0, {}, {});
            at<uint32_t>(left, 0) = 7;
        }
    } while (pair == 0);
    return int32_t(level) > 0xF ? 0xF : level;
}

// the frame statistics (0x00902b60..0x00902c90) cleared; +4 of them 0xff00
void nglResetFrameStats() {
    title_global<uint32_t>(0x00902B70) = 0;
    title_global<uint32_t>(0x00902C08) = 0;
    title_global<uint32_t>(0x00902BFC) = 0;
    for (uint32_t i = 0; i < 0x80; i += 4) title_global<uint32_t>(0x00902B78 + i) = 0;
    for (uint32_t i = 0; i < 0x80; i += 4) title_global<uint32_t>(0x00902C10 + i) = 0;
    title_global<uint32_t>(0x00902B6C) = 0;
    title_global<uint32_t>(0x00902C04) = 0;
    title_global<uint32_t>(0x00902B74) = 0;
    title_global<uint32_t>(0x00902B60) = 0;
    title_global<uint32_t>(0x00902B68) = 0;
    title_global<uint32_t>(0x00902BF8) = 0;
    title_global<uint32_t>(0x00902C00) = 0;
    title_global<uint32_t>(0x00902C0C) = 0;
    title_global<uint32_t>(0x00902B64) = 0xFF00;
}
}  // namespace
namespace {
void Scalar(X86Xmm& x, uint32_t v) { x.u[0] = v, x.u[1] = x.u[2] = x.u[3] = 0; }
}  // namespace

// nglScaleQuadVerts (quad, cx, cy, sx, sy; cdecl): eax the quad, xmm0 the last y, xmm1 cy, xmm2 sx, xmm3 sy, xmm4 the
// last x
DECOMP_FUNC(0005E040) {
    using decomp::Arg;
    const uint32_t quad = Arg(ctx, 0);
    decomp::nglScaleQuadVerts(quad, decomp::ArgF(ctx, 1), decomp::ArgF(ctx, 2), decomp::ArgF(ctx, 3), decomp::ArgF(ctx, 4));
    ctx.eax = quad;
    Scalar(ctx.xmm[0], decomp::at<uint32_t>(quad, 0x40));
    Scalar(ctx.xmm[1], Arg(ctx, 2));
    Scalar(ctx.xmm[2], Arg(ctx, 3));
    Scalar(ctx.xmm[3], Arg(ctx, 4));
    Scalar(ctx.xmm[4], decomp::at<uint32_t>(quad, 0x3C));
    decomp::ReturnCdecl(ctx);
}

// nglMeshBuilder_SetBounds (sphere, radius; cdecl): eax the sections' count, ecx the mesh, edx the sphere, xmm0 the
// radius
DECOMP_FUNC(00066A40) {
    const uint32_t sphere = decomp::Arg(ctx, 0), radius = decomp::Arg(ctx, 1);
    ctx.eax = decomp::nglMeshBuilder_SetBounds(sphere, radius);
    ctx.ecx = decomp::title_global<uint32_t>(0x00902920), ctx.edx = sphere;
    Scalar(ctx.xmm[0], radius);
    decomp::ReturnCdecl(ctx);
}

// nglLockVertexBuffer (ecx the buffer; offset, flags; ret 8): ecx and edx as the lock leaves them
DECOMP_FUNC(00066940) {
    ctx.eax = decomp::nglLockVertexBuffer(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.esp += 4 + 8;
}

// nglVertexWriter_Init (esi the writer, edi the section): eax the writer
DECOMP_FUNC(0001F0B0) {
    ctx.eax = decomp::nglVertexWriter_Init(ctx.esi, ctx.edi);
    decomp::ReturnCdecl(ctx);
}

// nglSkipList_RandomLevel (ecx the list: bits +0, pairs left +4): eax the level
DECOMP_FUNC(00064040) {
    ctx.eax = decomp::nglSkipList_RandomLevel(ctx.ecx, ctx.ecx + 4);
    decomp::ReturnCdecl(ctx);
}

// nglResetFrameStats: eax, ecx and edx 0
DECOMP_FUNC(0006BAD0) {
    decomp::nglResetFrameStats();
    ctx.eax = ctx.ecx = ctx.edx = 0;
    decomp::ReturnCdecl(ctx);
}
namespace decomp {

// a mesh by name, from the mesh manager (0x00902a80, vtable +8)
uint32_t nglFindMesh(uint32_t name) {
    const uint32_t manager = title_global<uint32_t>(0x00902A80);
    const uint32_t vtable = at<uint32_t>(manager, 0);
    return CallRegs(at<uint32_t>(vtable, 8), {{&X86Context::ecx, manager}, {&X86Context::eax, vtable}, {&X86Context::edx, name}}, {name});
}

// a render target texture (one of type 0x10 stands for the texture at its +0x4c) pushed on the current scene's list
// (+0, nodes of {texture, next} from the scene arena 0x009025a8), when its flags (+4) have bit 0x400. Returns the
// node, 0 when there is none
uint32_t nglSceneAddRenderTarget(uint32_t texture) {
    const uint32_t flags = at<uint32_t>(texture, 4);
    if (!(flags & 0x400)) return 0;
    if ((flags & 0xFF) == 0x10) texture = at<uint32_t>(texture, 0x4C);
    const uint32_t node = (title_global<uint32_t>(0x009025A8) + 0xF) & ~0xFu;
    title_global<uint32_t>(0x009025A8) = node + 8;
    if (!node) return 0;
    at<uint32_t>(node, 0) = texture;
    at<uint32_t>(node, 4) = at<uint32_t>(title_global<uint32_t>(kScene), 0);
    at<uint32_t>(title_global<uint32_t>(kScene), 0) = node;
    return node;
}

// the vblank mode (0 .. 4): the interval (0x008a2cb0: 0, 1, 2, 1, 2) and whether to wait for it (0x00902878: 0, 0,
// 0, 1, 1); any other mode is ignored
void nglSetVBlankMode(uint32_t mode) {
    static const uint32_t interval[5] = {0, 1, 2, 1, 2};
    if (mode > 4) return;
    title_global<uint32_t>(0x008A2CB0) = interval[mode];
    title_global<uint32_t>(0x00902878) = mode >= 3 ? 1 : 0;
}

// a mesh of a mesh file by its 32-byte key: the file's mesh list (+0x13c, each node's key at its +0, the next at
// +0xc) searched. Returns the node, 0 when none matches
uint32_t nglMeshFileFindMesh(uint32_t key, uint32_t file) {
    for (uint32_t node = at<uint32_t>(file, 0x13C); node; node = at<uint32_t>(node, 0xC)) {
        const uint32_t k = at<uint32_t>(node, 0);
        uint32_t i = 0;
        while (i < 8 && at<uint32_t>(k, i * 4) == at<uint32_t>(key, i * 4)) i++;
        if (i == 8) return node;
    }
    return 0;
}

// a video mode (0x3c bytes: words at +0, +4, +0xc .. +0x2c, +0x34, +0x38, bytes at +8 .. +0xb and +0x30) copied
// field by field
void nglVideoMode_Copy(uint32_t dst, uint32_t src) {
    for (uint32_t off : {0u, 4u}) at<uint32_t>(dst, off) = at<uint32_t>(src, off);
    for (uint32_t off = 8; off < 0xC; off++) at<uint8_t>(dst, off) = at<uint8_t>(src, off);
    for (uint32_t off = 0xC; off < 0x30; off += 4) at<uint32_t>(dst, off) = at<uint32_t>(src, off);
    at<uint8_t>(dst, 0x30) = at<uint8_t>(src, 0x30);
    at<uint32_t>(dst, 0x34) = at<uint32_t>(src, 0x34);
    at<uint32_t>(dst, 0x38) = at<uint32_t>(src, 0x38);
}

// a video mode filled in from its 14 arguments: words a0 a1 at +0 and +4, bytes a2 a3 a4 at +8 .. +0xa and 0 at +0xb,
// words a5 .. a13 at +0xc .. +0x2c, 0 at +0x30 and 1.0 (0x0083eb20) at +0x34 and +0x38
void nglVideoMode_Init(uint32_t mode, const uint32_t a[14]) {
    for (uint32_t off = 0xC; off < 0x2C; off += 4) at<uint32_t>(mode, off) = 0;
    at<uint32_t>(mode, 0) = a[0];
    at<uint32_t>(mode, 4) = a[1];
    at<uint8_t>(mode, 8) = uint8_t(a[2]);
    at<uint8_t>(mode, 9) = uint8_t(a[3]);
    at<uint8_t>(mode, 0xA) = uint8_t(a[4]);
    at<uint8_t>(mode, 0xB) = 0;
    for (uint32_t i = 5; i < 14; i++) at<uint32_t>(mode, 0xC + (i - 5) * 4) = a[i];
    at<uint8_t>(mode, 0x30) = 0;
    at<float>(mode, 0x34) = g(0x0083EB20);
    at<float>(mode, 0x38) = g(0x0083EB20);
}

// a mesh section's pointers moved from one base to another (each field not 0 gets new - old added: +0xc, +0x44,
// +0x30, +0x38, +4, +0x5c, and the word +0x5c points at). Returns the delta
uint32_t nglRelocateMeshSection(uint32_t new_base, uint32_t old_base, uint32_t section) {
    const uint32_t delta = new_base - old_base;
    for (uint32_t off : {0xCu, 0x44u, 0x30u, 0x38u, 4u, 0x5Cu}) {
        if (at<uint32_t>(section, off)) at<uint32_t>(section, off) += delta;
    }
    const uint32_t p = at<uint32_t>(section, 0x5C);
    if (p && at<uint32_t>(p, 0)) at<uint32_t>(p, 0) += delta;
    return delta;
}

// a material's two texture pointers (+0x18, +0x20) moved by a delta, each when not 0
void nglMaterial_Relocate2(uint32_t material, uint32_t delta) {
    if (at<uint32_t>(material, 0x18)) at<uint32_t>(material, 0x18) += delta;
    if (at<uint32_t>(material, 0x20)) at<uint32_t>(material, 0x20) += delta;
}
}  // namespace

// nglFindMesh (name; cdecl): eax the mesh
DECOMP_FUNC(00067450) {
    ctx.eax = decomp::nglFindMesh(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglSceneAddRenderTarget (texture; cdecl): eax the flags when the texture is no render target, else the node; ecx
// the texture, or the scene when one was added; edx 8 when the arena gave 0, the old head when one was added
DECOMP_FUNC(0005E3F0) {
    const uint32_t arg = decomp::Arg(ctx, 0), flags = decomp::at<uint32_t>(arg, 4);
    const uint32_t texture = (flags & 0xFF) == 0x10 ? decomp::at<uint32_t>(arg, 0x4C) : arg;
    const uint32_t head = decomp::at<uint32_t>(decomp::title_global<uint32_t>(0x0090259C), 0);
    const uint32_t node = decomp::nglSceneAddRenderTarget(arg);
    if (!(flags & 0x400)) {
        ctx.eax = flags, ctx.ecx = arg;
    } else if (!node) {
        ctx.eax = 0, ctx.ecx = texture, ctx.edx = 8;
    } else {
        ctx.eax = node, ctx.ecx = decomp::title_global<uint32_t>(0x0090259C), ctx.edx = head;
    }
    decomp::ReturnCdecl(ctx);
}

// nglSetVBlankMode (mode; cdecl): eax the mode, 1 for mode 3
DECOMP_FUNC(000645C0) {
    const uint32_t mode = decomp::Arg(ctx, 0);
    decomp::nglSetVBlankMode(mode);
    ctx.eax = mode == 3 ? 1 : mode;
    decomp::ReturnCdecl(ctx);
}

// nglMeshFileFindMesh (key, file; cdecl): eax the node or 0
DECOMP_FUNC(00067510) {
    ctx.eax = decomp::nglMeshFileFindMesh(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// nglVideoMode_Copy (ecx the destination; source; ret 4): eax the destination, ecx the source's +0x38, edx its +0x34
DECOMP_FUNC(00065420) {
    const uint32_t dst = ctx.ecx, src = decomp::Arg(ctx, 0);
    decomp::nglVideoMode_Copy(dst, src);
    ctx.eax = dst, ctx.ecx = decomp::at<uint32_t>(src, 0x38), ctx.edx = decomp::at<uint32_t>(src, 0x34);
    ctx.esp += 4 + 4;
}

// nglVideoMode_Init (ecx the mode; 14 arguments; ret 0x38): eax the mode, ecx 0, edx the last argument, xmm0 1.0
DECOMP_FUNC(00065380) {
    uint32_t a[14];
    for (uint32_t i = 0; i < 14; i++) a[i] = decomp::Arg(ctx, i);
    const uint32_t mode = ctx.ecx;
    decomp::nglVideoMode_Init(mode, a);
    ctx.eax = mode, ctx.ecx = 0, ctx.edx = a[13];
    ctx.xmm[0].u[0] = decomp::title_global<uint32_t>(0x0083EB20), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.esp += 4 + 0x38;
}

// nglRelocateMeshSection (new base, old base, section; cdecl): eax the section's +0x5c, ecx the delta, edx the last
// field read
DECOMP_FUNC(0007A450) {
    const uint32_t section = decomp::Arg(ctx, 2);
    ctx.ecx = decomp::nglRelocateMeshSection(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), section);
    ctx.eax = decomp::at<uint32_t>(section, 0x5C);
    ctx.edx = ctx.eax ? decomp::at<uint32_t>(ctx.eax, 0) : decomp::at<uint32_t>(section, 0x5C);
    decomp::ReturnCdecl(ctx);
}

// nglMaterial_Relocate2 (material, delta; ret 8): eax the material, ecx its +0x20, edx the delta
DECOMP_FUNC(0004D0B0) {
    const uint32_t material = decomp::Arg(ctx, 0), delta = decomp::Arg(ctx, 1);
    decomp::nglMaterial_Relocate2(material, delta);
    ctx.eax = material, ctx.ecx = decomp::at<uint32_t>(material, 0x20), ctx.edx = delta;
    ctx.esp += 4 + 8;
}
namespace decomp {
namespace {

// a pair's node and key
uint32_t PairNode(uint32_t p) { return at<uint32_t>(p, 0); }
uint32_t PairKey(uint32_t p) { return at<uint32_t>(p, 4); }

// whether pair a goes before pair b (a node and key given directly for a value held apart)
bool OpaqueLess(uint32_t, uint32_t a_key, uint32_t, uint32_t b_key) { return a_key < b_key; }
bool TranslucentLess(uint32_t a_node, uint32_t a_key, uint32_t b_node, uint32_t b_key) {
    const float a = std::bit_cast<float>(a_key), b = std::bit_cast<float>(b_key);
    if (a > b) return true;
    if (b > a) return false;
    return a_node < b_node;
}
using PairLess = bool (*)(uint32_t, uint32_t, uint32_t, uint32_t);
bool Less(PairLess less, uint32_t a, uint32_t b) { return less(PairNode(a), PairKey(a), PairNode(b), PairKey(b)); }

// pair `to` set from pair `from`, and two pairs swapped (node, then key)
void CopyPair(uint32_t to, uint32_t from) {
    at<uint32_t>(to, 0) = at<uint32_t>(from, 0);
    at<uint32_t>(to, 4) = at<uint32_t>(from, 4);
}
void SwapPair(uint32_t a, uint32_t b) {
    for (uint32_t off : {0u, 4u}) {
        const uint32_t t = at<uint32_t>(a, off);
        at<uint32_t>(a, off) = at<uint32_t>(b, off);
        at<uint32_t>(b, off) = t;
    }
}

uint32_t Elem(uint32_t first, int32_t i) { return first + uint32_t(i) * 8; }
int32_t Count(uint32_t first, uint32_t last) { return int32_t(last - first) >> 3; }

// std::_Push_heap: the value moved up from `hole` while its parent goes after it, no higher than `top`
void PushHeap(PairLess less, uint32_t first, int32_t hole, int32_t top, uint32_t node, uint32_t key) {
    for (int32_t parent = (hole - 1) / 2; top < hole && less(PairNode(Elem(first, parent)), PairKey(Elem(first, parent)), node, key);
         parent = (hole - 1) / 2) {
        CopyPair(Elem(first, hole), Elem(first, parent));
        hole = parent;
    }
    at<uint32_t>(Elem(first, hole), 0) = node;
    at<uint32_t>(Elem(first, hole), 4) = key;
}

// std::_Adjust_heap: the hole moved down to a leaf along the larger children, then the value pushed up from it
void AdjustHeap(PairLess less, uint32_t first, int32_t hole, int32_t len, uint32_t node, uint32_t key) {
    const int32_t top = hole;
    int32_t child = Wrap(uint32_t(hole) * 2 + 2);
    for (; child < len; child = Wrap(uint32_t(child) * 2 + 2)) {
        if (Less(less, Elem(first, child), Elem(first, child - 1))) child--;
        CopyPair(Elem(first, hole), Elem(first, child));
        hole = child;
    }
    if (child == len) {
        CopyPair(Elem(first, hole), Elem(first, len - 1));
        hole = len - 1;
    }
    PushHeap(less, first, hole, top, node, key);
}

// std::make_heap
void MakeHeap(PairLess less, uint32_t first, uint32_t last) {
    const int32_t n = Count(first, last);
    for (int32_t parent = n / 2; parent > 0;) {
        parent--;
        AdjustHeap(less, first, parent, n, PairNode(Elem(first, parent)), PairKey(Elem(first, parent)));
    }
}

// std::sort_heap
void SortHeap(PairLess less, uint32_t first, uint32_t last) {
    for (int32_t bytes = int32_t(last - first); (bytes >> 3) > 1; bytes -= 8) {
        const uint32_t end = first + uint32_t(bytes) - 8;
        const uint32_t node = PairNode(end), key = PairKey(end);
        CopyPair(end, first);
        AdjustHeap(less, first, 0, (bytes - 8) >> 3, node, key);
    }
}

// std::_Med3: the three pairs put in order
void Med3(PairLess less, uint32_t a, uint32_t b, uint32_t c) {
    if (Less(less, b, a)) SwapPair(a, b);
    if (Less(less, c, b)) SwapPair(b, c);
    if (Less(less, b, a)) SwapPair(a, b);
}

// std::_Median: the median of three, of nine (Tukey's ninther) past 40 elements. `slots` are the caller's argument
// words (first, last) the game's code reuses: first + step and last - step are left in them
void Median(PairLess less, uint32_t first, uint32_t mid, uint32_t last, uint32_t slots) {
    const int32_t n = Count(first, last);
    if (n <= 40) {
        Med3(less, first, mid, last);
        return;
    }
    const uint32_t step = uint32_t((n + 1) / 8) * 8;
    if (slots) at<uint32_t>(slots, 0) = first + step;
    Med3(less, first, first + step, first + step * 2);
    Med3(less, mid - step, mid, mid + step);
    if (slots) at<uint32_t>(slots, 8) = last - step;
    Med3(less, last - step * 2, last - step, last);
    Med3(less, first + step, mid, last - step);
}
}  // namespace

// std::_Rotate over the pairs [first, last) so that mid comes first, by cycles (gcd of the length and the shift).
// `slot` is the caller's argument word (mid) the game's code counts the cycles down in: 0 when cycles were run
void std_Rotate_NodeKeys(uint32_t first, uint32_t mid, uint32_t last, uint32_t slot) {
    const int32_t shift = Count(first, mid), count = Count(first, last);
    int32_t cycles = count;
    for (int32_t a = count, b = shift; b != 0;) {
        const int32_t r = a % b;
        a = b, b = r;
        cycles = a;
    }
    if (cycles >= count || cycles <= 0) return;
    uint32_t hole = Elem(first, cycles);
    for (; cycles != 0; cycles--, hole -= 8) {
        if (slot) at<uint32_t>(slot, 0) = uint32_t(cycles);
        const uint32_t node = PairNode(hole), key = PairKey(hole);
        uint32_t to = hole;
        uint32_t from = hole + uint32_t(shift) * 8;
        if (from == last) from = first;
        while (from != hole) {
            CopyPair(to, from);
            to = from;
            const int32_t left = Count(from, last);
            from = shift < left ? from + uint32_t(shift) * 8 : Elem(first, shift - left);
        }
        at<uint32_t>(to, 4) = key;
        at<uint32_t>(to, 0) = node;
    }
    if (slot) at<uint32_t>(slot, 0) = 0;
}
namespace {

// std::_Insertion_sort: each pair rotated into place behind the ones before it
void InsertionSort(PairLess less, uint32_t first, uint32_t last) {
    if (first == last) return;
    for (uint32_t i = first + 8; i != last; i += 8) {
        if (Less(less, i, first)) {
            std_Rotate_NodeKeys(first, i, i + 8, 0);
            continue;
        }
        uint32_t to = i;
        for (uint32_t prev = i - 8; Less(less, i, prev); prev -= 8) to = prev;
        if (to != i) std_Rotate_NodeKeys(to, i, i + 8, 0);
    }
}

// whether neither pair goes before the other
bool Equiv(PairLess less, uint32_t a, uint32_t b) { return !Less(less, a, b) && !Less(less, b, a); }

// std::_Unguarded_partition: the pairs around a median split into those before, equal to and after it. Returns the
// equal range's first and last pairs. The translucent build (`unrolled`) scans the run equal to the median upward
// four pairs at a time while four are left (its end compared signed), then one at a time
void UnguardedPartition(PairLess less, bool unrolled, uint32_t first, uint32_t last, uint32_t& out_first,
                        uint32_t& out_last) {
    const uint32_t mid = Elem(first, Count(first, last) / 2);
    Median(less, first, mid, last - 8, 0);
    uint32_t pfirst = mid, plast = mid + 8;
    while (first < pfirst && Equiv(less, pfirst - 8, pfirst)) pfirst -= 8;
    bool scanned = false;
    if (unrolled && int32_t(last - plast + 7) / 8 >= 4) {
        do {
            uint32_t k = 0;
            while (k < 4 && Equiv(less, plast + k * 8, pfirst)) k++;
            if (k < 4) {
                plast += k * 8;
                scanned = true;
                break;
            }
            plast += 32;
        } while (int32_t(plast) < int32_t(last - 24));
    }
    if (!scanned)
        while (plast < last && Equiv(less, plast, pfirst)) plast += 8;
    uint32_t gfirst = plast, glast = pfirst;
    for (;;) {
        for (; gfirst < last; gfirst += 8) {
            if (Less(less, pfirst, gfirst)) continue;
            if (Less(less, gfirst, pfirst)) break;
            SwapPair(plast, gfirst);
            plast += 8;
        }
        for (; first < glast; glast -= 8) {
            if (Less(less, glast - 8, pfirst)) continue;
            if (Less(less, pfirst, glast - 8)) break;
            pfirst -= 8;
            SwapPair(pfirst, glast - 8);
        }
        if (glast == first && gfirst == last) break;
        if (glast == first) {
            if (plast != gfirst) SwapPair(pfirst, plast);
            plast += 8;
            SwapPair(pfirst, gfirst);
            pfirst += 8;
            gfirst += 8;
        } else if (gfirst == last) {
            glast -= 8;
            pfirst -= 8;
            if (glast != pfirst) SwapPair(glast, pfirst);
            plast -= 8;
            SwapPair(pfirst, plast);
        } else {
            glast -= 8;
            SwapPair(gfirst, glast);
            gfirst += 8;
        }
    }
    out_first = pfirst, out_last = plast;
}

// std::_Sort: partitions while more than 32 pairs are left and the depth budget lasts (the smaller side by
// recursion), a heap sort when it runs out, an insertion sort at the end
void SortNodes(bool opaque, uint32_t first, uint32_t last, int32_t ideal, uint32_t pred) {
    const PairLess less = opaque ? OpaqueLess : TranslucentLess;
    int32_t n = Count(first, last);
    for (; n > 32; n = Count(first, last)) {
        if (ideal <= 0) {
            if (int32_t((last - first) & ~7u) > 8) MakeHeap(less, first, last);
            SortHeap(less, first, last);
            return;
        }
        uint32_t pf, pl;
        UnguardedPartition(less, !opaque, first, last, pf, pl);
        ideal = ideal / 2 + (ideal / 2) / 2;
        if (int32_t((pf - first) & ~7u) < int32_t((last - pl) & ~7u)) {
            SortNodes(opaque, first, pf, ideal, pred);
            first = pl;
        } else {
            SortNodes(opaque, pl, last, ideal, pred);
            last = pf;
        }
    }
    if (n > 1) InsertionSort(less, first, last);
}
}  // namespace
}  // namespace
namespace {
using decomp::Arg;

// std::_Push_heap / std::_Adjust_heap (first, hole, top or length, node, key, pred; cdecl)
void PushHeapWrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::PushHeap(less, Arg(ctx, 0), int32_t(Arg(ctx, 1)), int32_t(Arg(ctx, 2)), Arg(ctx, 3), Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}
void AdjustHeapWrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::AdjustHeap(less, Arg(ctx, 0), int32_t(Arg(ctx, 1)), int32_t(Arg(ctx, 2)), Arg(ctx, 3), Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}
// std::make_heap / std::sort_heap / std::_Insertion_sort (first, last, pred; cdecl)
void MakeHeapWrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::MakeHeap(less, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
void SortHeapWrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::SortHeap(less, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
void InsertionSortWrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::InsertionSort(less, Arg(ctx, 0), Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}
// std::_Med3 (a, b, c, pred; cdecl)
void Med3Wrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::Med3(less, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}
// std::_Median (first, mid, last, pred; cdecl): its first and last argument words reused
void MedianWrapper(X86Context& ctx, decomp::PairLess less) {
    decomp::Median(less, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}
// the introsort's loop (first, last, ideal, pred; cdecl)
void SortWrapper(X86Context& ctx, bool opaque) {
    decomp::SortNodes(opaque, Arg(ctx, 0), Arg(ctx, 1), int32_t(Arg(ctx, 2)), Arg(ctx, 3));
    decomp::ReturnCdecl(ctx);
}
}  // namespace

DECOMP_FUNC(000744F0) { PushHeapWrapper(ctx, decomp::OpaqueLess); }          // std_PushHeap_OpaqueNodes
DECOMP_FUNC(00074600) { PushHeapWrapper(ctx, decomp::TranslucentLess); }     // std_PushHeap_TranslucentNodes
DECOMP_FUNC(00074670) { AdjustHeapWrapper(ctx, decomp::OpaqueLess); }        // std_AdjustHeap_OpaqueNodes
DECOMP_FUNC(000746F0) { AdjustHeapWrapper(ctx, decomp::TranslucentLess); }   // std_AdjustHeap_TranslucentNodes
DECOMP_FUNC(00074790) { MakeHeapWrapper(ctx, decomp::OpaqueLess); }          // std_MakeHeap_OpaqueNodes
DECOMP_FUNC(000747E0) { MakeHeapWrapper(ctx, decomp::TranslucentLess); }     // std_MakeHeap_TranslucentNodes
DECOMP_FUNC(00074A90) { SortHeapWrapper(ctx, decomp::OpaqueLess); }          // std_SortHeap_OpaqueNodes
DECOMP_FUNC(00074AF0) { SortHeapWrapper(ctx, decomp::TranslucentLess); }     // std_SortHeap_TranslucentNodes
DECOMP_FUNC(00074970) { Med3Wrapper(ctx, decomp::OpaqueLess); }              // std_Med3_OpaqueNodes
DECOMP_FUNC(000749E0) { Med3Wrapper(ctx, decomp::TranslucentLess); }         // std_Med3_TranslucentNodes
DECOMP_FUNC(00074B50) { MedianWrapper(ctx, decomp::OpaqueLess); }            // std_Median_OpaqueNodes
DECOMP_FUNC(00074BF0) { MedianWrapper(ctx, decomp::TranslucentLess); }       // std_Median_TranslucentNodes
DECOMP_FUNC(00074830) { InsertionSortWrapper(ctx, decomp::OpaqueLess); }     // std_InsertionSort_OpaqueNodes
DECOMP_FUNC(000748B0) { InsertionSortWrapper(ctx, decomp::TranslucentLess); }  // std_InsertionSort_TranslucentNodes
DECOMP_FUNC(00075280) { SortWrapper(ctx, true); }                            // nglSortOpaqueNodes_r
DECOMP_FUNC(00075370) { SortWrapper(ctx, false); }                           // nglSortTranslucentNodes_r

// std_Rotate_NodeKeys (first, mid, last, pred, 0; cdecl): its mid argument word counts the cycles down
DECOMP_FUNC(00074540) {
    decomp::std_Rotate_NodeKeys(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), ctx.esp + 8);
    decomp::ReturnCdecl(ctx);
}
namespace {
void PartitionWrapper(X86Context& ctx, bool opaque) {
    uint32_t pf = 0, pl = 0;
    decomp::UnguardedPartition(opaque ? decomp::OpaqueLess : decomp::TranslucentLess, !opaque, Arg(ctx, 1), Arg(ctx, 2),
                               pf, pl);
    const uint32_t out = Arg(ctx, 0);
    decomp::at<uint32_t>(out, 4) = pl;
    decomp::at<uint32_t>(out, 0) = pf;
    ctx.eax = out;
    decomp::ReturnCdecl(ctx);
}
}  // namespace
DECOMP_FUNC(00074C90) { PartitionWrapper(ctx, true); }   // std_UnguardedPartition_OpaqueNodes
DECOMP_FUNC(00074E50) { PartitionWrapper(ctx, false); }  // std_UnguardedPartition_TranslucentNodes
namespace decomp {
namespace {

void Vec4(X86Xmm& x, float a, float b, float c, float d) { x.f[0] = a, x.f[1] = b, x.f[2] = c, x.f[3] = d; }
void Splat(X86Xmm& x, float v) { Vec4(x, v, v, v, v); }

// the light toward a position too close to measure (closer than 0x0083f02c): straight up ({0, 1, 0, 0} by
// 0x007beb80 times the 1.0 of 0x007beb50); xmm0 and xmm1 as the game's code leaves them
void UpVector(X86Context& ctx, uint32_t out) {
    const float one = g(0x007BEB50);
    Vec4(ctx.xmm[1], one, one, one, one);
    for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].f[i] = title_global<float>(0x007BEB80 + i * 4) * one;
    for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, i * 4) = ctx.xmm[0].u[i];
}
}  // namespace

// a point light (data: its position +0, colour +0x10, near +0x20 and far +0x24 distances) at a position: `out` +0
// the unit direction from the light (xyzw, by rsqrtss and one Newton step), +0x10 the colour scaled by the falloff
// 1 - (distance - near) / (far - near) clamped to 0 .. 1. Returns whether the falloff was above 0 (a position at
// the light: its colour unscaled, the direction up, and false). The registers are left as the game's code leaves them
bool nglEvalPointLight(X86Context& ctx, uint32_t out, uint32_t data, uint32_t pos) {
    float diff[4], sq[4];
    for (uint32_t i = 0; i < 4; i++) {
        diff[i] = at<float>(pos, i * 4) - at<float>(data, i * 4);
        sq[i] = diff[i] * diff[i];
    }
    float d = sq[0] + sq[1];
    d = d + sq[2];
    Vec4(ctx.xmm[2], diff[0], diff[1], diff[2], diff[3]);
    Splat(ctx.xmm[3], sq[1]);
    if (g(0x0083F02C) > d) {
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, 0x10 + i * 4) = at<uint32_t>(data, 0x10 + i * 4);
        UpVector(ctx, out);
        ctx.ecx = at<uint32_t>(data, 0x1C), ctx.edx = out + 0x10;
        ctx.eax = out & ~0xFFu;
        return false;
    }
    const float three = g(0x007BEB00), half = g(0x007BEB10);
    const float r = 1.0f / std::sqrt(d);
    float rrd = r * r;
    rrd = rrd * d;
    const float n = three - rrd;
    const float nr = n * r;
    const float inv = nr * half;
    const float dist = d * inv;
    float t = dist - at<float>(data, 0x20);
    const float range = at<float>(data, 0x24) - at<float>(data, 0x20);
    t = t / range;
    float v = g(0x0083EB20) - t;
    bool lit = true;
    if (0.0f > v) v = 0.0f, lit = false;
    else if (v > g(0x0083EB20)) v = g(0x0083EB20);
    float color[4];
    for (uint32_t i = 0; i < 4; i++) color[i] = at<float>(data, 0x10 + i * 4) * v;
    for (uint32_t i = 0; i < 4; i++) at<float>(out, 0x10 + i * 4) = color[i];
    for (uint32_t i = 0; i < 4; i++) at<float>(out, i * 4) = diff[i] * inv;
    Splat(ctx.xmm[0], inv);
    Vec4(ctx.xmm[1], inv, three, three, three);
    Vec4(ctx.xmm[2], diff[0] * inv, diff[1] * inv, diff[2] * inv, diff[3] * inv);
    Vec4(ctx.xmm[3], color[0], color[1], color[2], color[3]);
    Vec4(ctx.xmm[4], 0.0f, 0.0f, 0.0f, 0.0f);
    Vec4(ctx.xmm[5], n, three, three, three);
    ctx.ecx = out, ctx.edx = out + 0x10;
    ctx.eax = (pos & ~0xFFu) | (lit ? 1 : 0);
    return lit;
}

// the first light of the object light list (0x00902e44, its first light at +0x20, the list itself when empty) at a
// position, as nglEvalLight: an empty list gives the default ambient (0x007beb20) from straight up. Returns `out`, a
// constant light's data, or 0
uint32_t nglEvalFirstObjectLight(X86Context& ctx, uint32_t out, uint32_t pos) {
    const uint32_t list = title_global<uint32_t>(0x00902E44);
    const uint32_t light = at<uint32_t>(list, 0x20);
    if (light == list) {
        for (uint32_t i = 0; i < 4; i++) at<uint32_t>(out, 0x10 + i * 4) = title_global<uint32_t>(0x007BEB20 + i * 4);
        UpVector(ctx, out);
        ctx.ecx = out + 0x10, ctx.edx = title_global<uint32_t>(0x007BEB2C);
        return out;
    }
    const uint32_t type = at<uint32_t>(light, 0x28);
    if (type == 0) {
        CallLeave(0x0006FFC0, {}, {out, at<uint32_t>(light, 0x2C), pos});
        return out;
    }
    ctx.ecx = type - 1;
    return type == 1 ? at<uint32_t>(light, 0x2C) : 0;
}

// a poly builder's current vertex (the builder's +4 points at an object whose +4 is the mesh: vertices of 0x18 bytes
// at its +0x54 plus +0x44, the builder's +8 the index): x, y, z at +0, +4, +8, the colour at +0x14, u, v at +0xc and
// +0x10 (the address worked out again before each group, as the game's code does). Returns the vertex
uint32_t nglPolyBuilder_SetVertex(uint32_t builder, float x, float y, float z, uint32_t color, float u, float v) {
    auto vertex = [&] {
        const uint32_t mesh = at<uint32_t>(at<uint32_t>(builder, 4), 4);
        return at<uint32_t>(mesh, 0x54) + at<uint32_t>(builder, 8) * 0x18 + at<uint32_t>(mesh, 0x44);
    };
    uint32_t p = vertex();
    at<float>(p, 0) = x;
    at<float>(p, 4) = y;
    at<float>(p, 8) = z;
    p = vertex();
    at<uint32_t>(p, 0x14) = color;
    p = vertex();
    at<float>(p, 0xC) = u;
    at<float>(p, 0x10) = v;
    return p;
}
}  // namespace

// nglEvalPointLight (out, data, position; cdecl): al whether lit (eax's other bits the position's, or out's at the
// light), ecx, edx and xmm0 .. xmm5 as the game's code leaves them
DECOMP_FUNC(0006FFC0) {
    decomp::nglEvalPointLight(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// nglEvalFirstObjectLight (out, position; cdecl): eax the result
DECOMP_FUNC(00070160) {
    ctx.eax = decomp::nglEvalFirstObjectLight(ctx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// nglPolyBuilder_SetVertex (eax the builder, xmm0 x; y, z, colour, u, v; ret 0x14): eax the vertex, ecx the mesh,
// edx the index times 3, xmm0 v
DECOMP_FUNC(000295D0) {
    using decomp::Arg;
    const uint32_t builder = ctx.eax;
    ctx.eax = decomp::nglPolyBuilder_SetVertex(builder, ctx.xmm[0].f[0], decomp::ArgF(ctx, 0), decomp::ArgF(ctx, 1), Arg(ctx, 2),
                                               decomp::ArgF(ctx, 3), decomp::ArgF(ctx, 4));
    ctx.ecx = decomp::at<uint32_t>(decomp::at<uint32_t>(builder, 4), 4);
    ctx.edx = decomp::at<uint32_t>(builder, 8) * 3;
    ctx.xmm[0].u[0] = Arg(ctx, 4), ctx.xmm[0].u[1] = ctx.xmm[0].u[2] = ctx.xmm[0].u[3] = 0;
    ctx.esp += 4 + 0x14;
}
namespace decomp {

// the shader constant table (0x00903c9c ..): each entry the address or the first word of one of the game's shader
// constant blocks (0x008a3xxx ..), a few 0
void nglInitShaderConstantTable() {
    static const uint32_t copies[][2] = {
        {0x00903C9C, 0x008A362C}, {0x00903CD0, 0x008A36AC}, {0x00903CA8, 0x008A3664}, {0x00903CBC, 0x008A3714},
        {0x00903CE8, 0x008A3C14}, {0x00903CF0, 0x008A3C18}, {0x00903CF8, 0x008A3C1C}, {0x00903D00, 0x008A3C20},
        {0x00903CC4, 0x008A3D18}, {0x00903CB4, 0x008A3E10}, {0x00903D08, 0x008A3F08}, {0x00903CD8, 0x008A45B8},
        {0x00903CDC, 0x008A45BC}, {0x00903CE0, 0x008A45C0}, {0x00903CE4, 0x008A45C4}, {0x00903CB0, 0x008A4000},
        {0x00903CB8, 0x008A40F8}, {0x00903CA4, 0x008A41F0},
    };
    for (const auto& c : copies) title_global<uint32_t>(c[0]) = title_global<uint32_t>(c[1]);
    title_global<uint32_t>(0x00903CD4) = 0x008A33A0;
    title_global<uint32_t>(0x00903CAC) = 0x008A33A0;
    title_global<uint32_t>(0x00903CA0) = 0x008A32A0;
    title_global<uint32_t>(0x00903CC0) = 0x008A31A0;
    for (uint32_t a : {0x00903CECu, 0x00903CF4u, 0x00903CFCu, 0x00903D04u}) title_global<uint32_t>(a) = 0;
}

// a render target's sample scale (four floats): a multisampled one's (+0x28 bit 4) the one at 0x00903c70, any other
// the default (0x00902ef0, set once (guard bit 1 of 0x00902f00) to {1, 1, 0x007bf1c0, 0}). Returns true when the
// default was set up now
bool nglGetTargetSampleScale(uint32_t out, uint32_t target) {
    bool init = false;
    if (!(title_global<uint8_t>(0x00902F00) & 1)) {
        title_global<uint32_t>(0x00902F00) |= 1;
        title_global<float>(0x00902EF0) = g(0x0083EB20);
        title_global<float>(0x00902EF4) = g(0x0083EB20);
        title_global<float>(0x00902EF8) = g(0x007BF1C0);
        title_global<float>(0x00902EFC) = 0.0f;
        init = true;
    }
    const uint32_t from = (at<uint8_t>(target, 0x28) & 4) ? 0x00903C70 : 0x00902EF0;
    for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, i) = title_global<uint32_t>(from + i);
    return init;
}
}  // namespace

// nglInitShaderConstantTable: eax, ecx, edx the last three words read
DECOMP_FUNC(00076360) {
    decomp::nglInitShaderConstantTable();
    ctx.eax = decomp::title_global<uint32_t>(0x008A41F0);
    ctx.ecx = decomp::title_global<uint32_t>(0x008A4000);
    ctx.edx = decomp::title_global<uint32_t>(0x008A40F8);
    decomp::ReturnCdecl(ctx);
}

// nglGetTargetSampleScale (out, target; cdecl): eax and ecx out, edx the last word copied, xmm0 the default when it
// was set up now
DECOMP_FUNC(00073C20) {
    const uint32_t out = decomp::Arg(ctx, 0);
    if (decomp::nglGetTargetSampleScale(out, decomp::Arg(ctx, 1))) {
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = decomp::title_global<uint32_t>(0x00902EF0 + i * 4);
    }
    ctx.eax = ctx.ecx = out, ctx.edx = decomp::at<uint32_t>(out, 0xC);
    decomp::ReturnCdecl(ctx);
}

// ---- from ngl_debug.cpp ----
// The renderer's debug drawing: a debug triangle's corners filled in, the debug line and triangle queues (growing
// arrays of 0x30-byte records: +0 the records, +4 the room, +8 the count) and their adds when debug drawing is on,
// decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// nglFlushDebugLineBatch: the debug line batch being filled (0x00902ca0) put on the current scene's list of batches
// (+0x304, counted at +0x30c), the scene brought up to date first when stale (+0x3b8, nglUpdateScene 0x5fc90): its
// +0x14 the line count (0x00902ca4), +0x18 and +0x1c the batch's material and flags (0x008a2f08, 0x008a2f0c), +8
// -1; then no batch. Returns the scene (0 without a batch); `old` the list's head before
uint32_t nglFlushDebugLineBatch(uint32_t& old) {
    uint32_t batch = title_global<uint32_t>(0x00902CA0);
    if (!batch) return 0;
    if (at<uint8_t>(title_global<uint32_t>(0x0090259C), 0x3B8)) {
        Call(0x0005FC90, {0});
        batch = title_global<uint32_t>(0x00902CA0);
    }
    const uint32_t count = title_global<uint32_t>(0x00902CA4), material = title_global<uint32_t>(0x008A2F08);
    at<uint32_t>(batch, 0x14) = count;
    const uint32_t flags = title_global<uint32_t>(0x008A2F0C);
    at<uint32_t>(batch, 0x18) = material;
    at<uint32_t>(batch, 0x1C) = flags;
    at<uint32_t>(batch, 8) = 0xFFFFFFFF;
    old = at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x304);
    at<uint32_t>(batch, 4) = old;
    at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x304) = batch;
    const uint32_t scene = title_global<uint32_t>(0x0090259C);
    at<uint32_t>(scene, 0x30C) += 1;
    title_global<uint32_t>(0x00902CA0) = 0;
    title_global<uint32_t>(0x00902CA4) = 0;
    return scene;
}
}  // namespace

// nglFlushDebugLineBatch: eax the scene (0 without a batch), ecx the scene and edx the old list head
DECOMP_FUNC(0006BF70) {
    uint32_t old = 0;
    const uint32_t scene = decomp::nglFlushDebugLineBatch(old);
    ctx.eax = scene;
    if (scene) ctx.ecx = scene, ctx.edx = old;
    decomp::ReturnCdecl(ctx);
}

// ---- from ngl_lights.cpp ----
// NGL's lights and light sets: a projector added to the current light set, a mesh's light set chosen and its lights
// near the mesh gathered, a simple instance's record added, and a projector's six box planes built, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A light set (the current one at 0x00902e44) keeps eight lists, one per light group, each a list of lights linked
// through the light's own word for that group (+0 .. +0x1c) and ending at the set itself; +0x20 starts the list of the
// lights a mesh uses, linked through +0x20, and +0x30 .. +0x4c start the projector lists. A light has its kind at
// +0x28 (0 a point light, 1 a directional one) and its data at +0x2c (a point light's centre, +0x24 its radius).
namespace decomp {
namespace {

constexpr uint32_t kLightSet = 0x00902E44;    // the current light set
constexpr uint32_t kFrameMemory = 0x009025A8;  // the frame memory's next free byte
}  // namespace

// nglLightSetAddProjector: a projector (0x30 bytes of frame memory, 16-aligned: +0x24 its flags, +0x28 and +0x2c
// the two values given) put at the head of the current set's projector list of each group whose bit (24 + group) is
// set in its flags. eax the projector (0 when frame memory ran out at address 0)
uint32_t nglLightSetAddProjector(uint32_t a, uint32_t b, uint32_t flags) {
    const uint32_t p = (title_global<uint32_t>(kFrameMemory) + 0xF) & ~0xFu;
    title_global<uint32_t>(kFrameMemory) = p + 0x30;
    if (!p) return 0;
    at<uint32_t>(p, 0x2C) = b;
    at<uint32_t>(p, 0x28) = a;
    at<uint32_t>(p, 0x24) = flags;
    for (uint32_t k = 0; k < 8; k++) {
        if (!(flags & (0x1000000u << k))) continue;
        const uint32_t set = title_global<uint32_t>(kLightSet);
        at<uint32_t>(p, k * 4) = at<uint32_t>(set, 0x30 + k * 4);
        at<uint32_t>(title_global<uint32_t>(kLightSet), 0x30 + k * 4) = p;
    }
    return p;
}

// nglSelectMeshLightSet: the light set for a mesh node (its 64-bit light mask at +0x8c: its own set at +8 + index
// when the mask has the current index's bit 0x902914, else the scene's +0x314), made current with its mesh list
// empty; then each light of the node's group (the mesh +0x88, its byte +7 less one) put on that list when it is
// directional, or a point light whose radius plus the mesh's (+0x30) reaches the mesh's centre (+0x20) moved by the
// node's matrix
void nglSelectMeshLightSet(uint32_t node) {
    const uint32_t shift = title_global<uint32_t>(0x00902914);
    const uint32_t lo = 1u << (shift & 31), hi = (lo & 0x80000000u) ? 0xFFFFFFFFu : 0;
    const uint32_t mask = at<uint32_t>(node, 0x8C);
    uint32_t set;
    if ((at<uint32_t>(mask, 0) & lo) == lo && (at<uint32_t>(mask, 4) & hi) == hi)
        set = at<uint32_t>(mask + shift * 4, 8);
    else
        set = at<uint32_t>(title_global<uint32_t>(0x0090259C), 0x314);
    title_global<uint32_t>(kLightSet) = set;
    at<uint32_t>(set, 0x20) = set;
    const uint32_t mesh = at<uint32_t>(node, 0x88);
    const uint32_t group = uint32_t(at<uint8_t>(mesh, 7)) - 1;
    if (group == 0xFFFFFFFF) return;
    const float x = at<float>(mesh, 0x20), y = at<float>(mesh, 0x24), z = at<float>(mesh, 0x28);
    float p[4];
    for (uint32_t i = 0; i < 4; i++) {
        const float tx = at<float>(node, i * 4) * x;
        float s = at<float>(node, 0x30 + i * 4) + tx;
        const float ty = at<float>(node, 0x10 + i * 4) * y;
        s = s + ty;
        const float tz = at<float>(node, 0x20 + i * 4) * z;
        s = s + tz;
        p[i] = s;
    }
    uint32_t head = title_global<uint32_t>(kLightSet);
    for (uint32_t light = at<uint32_t>(head, group * 4); light != head; light = at<uint32_t>(light, group * 4)) {
        const uint32_t kind = at<uint32_t>(light, 0x28);
        if (kind == 0) {
            const uint32_t c = at<uint32_t>(light, 0x2C);
            float d[3];
            for (uint32_t i = 0; i < 3; i++) {
                const float t = at<float>(c, i * 4) - p[i];
                d[i] = t * t;
            }
            float dist = d[0] + d[1];
            dist = dist + d[2];
            const float r = at<float>(c, 0x24) + at<float>(mesh, 0x30);
            const float rr = r * r;
            if (!(rr >= dist)) continue;
        } else if (kind != 1) {
            continue;
        }
        at<uint32_t>(light, 0x20) = at<uint32_t>(head, 0x20);
        at<uint32_t>(title_global<uint32_t>(kLightSet), 0x20) = light;
        head = title_global<uint32_t>(kLightSet);
    }
}
namespace {

// the game's packed SSE lanes (four floats)
struct Lanes {
    float v[4];
};

Lanes Load(uint32_t p) {
    Lanes r;
    for (uint32_t i = 0; i < 4; i++) r.v[i] = at<float>(p, i * 4);
    return r;
}

void Store(uint32_t p, const Lanes& a) {
    for (uint32_t i = 0; i < 4; i++) at<float>(p, i * 4) = a.v[i];
}

// the cross product in the game's shuffled form: t = a * b.yzxw - a.yzxw * b, then t.yzxw (lane 3 a.w b.w - a.w b.w)
Lanes Cross(const Lanes& a, const Lanes& b) {
    static constexpr int kShuf[4] = {1, 2, 0, 3};  // shufps 0xc9
    float t[4];
    for (int i = 0; i < 4; i++) {
        const float q = a.v[i] * b.v[kShuf[i]];
        const float p = a.v[kShuf[i]] * b.v[i];
        t[i] = q - p;
    }
    Lanes r;
    for (int i = 0; i < 4; i++) r.v[i] = t[kShuf[i]];
    return r;
}

// lanes 0 to 2 of a times b, summed ((x + y) + z)
float Dot3(const Lanes& a, const Lanes& b) {
    float s = a.v[0] * b.v[0];
    const float y = a.v[1] * b.v[1];
    const float z = a.v[2] * b.v[2];
    s = s + y;
    s = s + z;
    return s;
}

// one over the length of a's first three lanes: 0x7beb40 when their square is 0, else rsqrtss of the square's
// absolute value (mask 0x7beac0) and one Newton step ((0x7beb00 - (r r) |sq|) r) 0x7beb10
float InverseLength(const Lanes& a) {
    const float sq = Dot3(a, a);
    if (sq == 0.0f) return g(0x007BEB40);
    const float m = std::bit_cast<float>(~title_global<uint32_t>(0x007BEAC0) & Bits(sq));
    const float r = 1.0f / std::sqrt(m);  // rsqrtss, exact as recompiled
    float e = r * r;
    e = e * m;
    float n = g(0x007BEB00) - e;
    n = n * r;
    n = n * g(0x007BEB10);
    return n;
}

// one pair of planes from an edge's raw normal: n the normal made unit, the plane (n.xyz, w 0x7beb40) - K (n . corner)
// and its opposite, the plane's lanes with their bits flipped by the mask 0x7beac0, plus K (n . far); K at 0x7beba0
void PlanePair(const Lanes& raw, const Lanes& corner, const Lanes& far, Lanes& plane, Lanes& opposite) {
    const float s = InverseLength(raw);
    Lanes n;
    for (int i = 0; i < 4; i++) n.v[i] = raw.v[i] * s;
    const float d = Dot3(n, corner);
    const float e = Dot3(n, far);
    const float base[4] = {n.v[0], n.v[1], n.v[2], g(0x007BEB40)};
    for (uint32_t i = 0; i < 4; i++) {
        const float k = g(0x007BEBA0 + i * 4);
        const float kd = k * d;
        plane.v[i] = base[i] - kd;
        const float neg = std::bit_cast<float>(title_global<uint32_t>(0x007BEAC0 + i * 4) ^ Bits(plane.v[i]));
        const float ke = k * e;
        opposite.v[i] = neg + ke;
    }
}
}  // namespace

// nglBuildProjectorPlanes: a projector's box as six planes (out, 0x60 bytes) from its frame (in: three axis rows and
// the corner at +0x30). Each pair of axes gives a normal (row 0 x row 1, row 1 x row 2, row 2 x row 0) made unit; its
// plane goes through the corner and the opposite one through the corner moved along the third axis: +0x40/+0x50
// from rows 0 and 1, +0x20/+0x30 from rows 1 and 2, +0x10/+0x00 from rows 2 and 0
void nglBuildProjectorPlanes(uint32_t out, uint32_t in) {
    const Lanes r0 = Load(in), r1 = Load(in + 0x10), r2 = Load(in + 0x20), r3 = Load(in + 0x30);
    Lanes p01, q01, p12, q12, p20, q20;
    PlanePair(Cross(r0, r1), r3, r2, p01, q01);
    PlanePair(Cross(r1, r2), r3, r0, p12, q12);
    PlanePair(Cross(r2, r0), r3, r1, p20, q20);
    Store(out + 0x40, p01);
    Store(out + 0x50, q01);
    Store(out + 0x20, p12);
    Store(out + 0x30, q12);
    Store(out, q20);
    Store(out + 0x10, p20);
}
}  // namespace

// nglLightSetAddProjector (a, b, flags; cdecl): eax the projector
DECOMP_FUNC(0006F6A0) {
    ctx.eax = decomp::nglLightSetAddProjector(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// nglSelectMeshLightSet (node; cdecl)
DECOMP_FUNC(0006FE00) {
    decomp::nglSelectMeshLightSet(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglBuildProjectorPlanes (out, frame; cdecl): eax out + 0x10
DECOMP_FUNC(00070B00) {
    decomp::nglBuildProjectorPlanes(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.eax = decomp::Arg(ctx, 0) + 0x10;
    decomp::ReturnCdecl(ctx);
}

// ---- from ngl_lists.cpp ----
// The NGL renderer's draw lists and lookups: a quad copied onto the current scene's opaque or translucent list, a mesh
// looked up in its own file first, and one byte of a swizzled texture set.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

uint32_t Scene() { return title_global<uint32_t>(kScene); }

// a coordinate's bits spread over a swizzle mask (each mask bit from the bottom takes the coordinate's next bit;
// `coord` ends shifted up once for each bit not in the mask)
uint32_t Swizzle(uint32_t mask, uint32_t& coord) {
    uint32_t out = 0;
    for (uint32_t bit = 1; bit <= mask; bit <<= 1) {
        if (bit & mask) out |= bit & coord;
        else coord <<= 1;
    }
    return out;
}
}  // namespace

// nglListAddQuad: a quad (0x64 bytes) copied into a list node from the frame memory (0x009025a8, 16-aligned, 0x70
// bytes, its vtable 0x007bc410; the scene first updated when its +0x3b8 is set) and put on the current scene's list:
// a quad whose mode (+0x58) is 0 or 1 on the opaque list (+0x304, its count +0x30c, the node's key its texture +0x60),
// any other on the translucent list (+0x308, +0x310, the key its depth +0x50)
void nglListAddQuad(uint32_t quad) {
    if (!quad) return;
    const uint32_t node = (title_global<uint32_t>(0x009025A8) + 0xF) & 0xFFFFFFF0u;
    title_global<uint32_t>(0x009025A8) = node + 0x70;
    if (!node) return;
    at<uint32_t>(node, 0) = 0x007BC410;
    if (at<uint8_t>(Scene(), 0x3B8)) Call(0x0005FC90, {0});
    for (uint32_t i = 0; i < 0x64; i += 4) at<uint32_t>(node, 0xC + i) = at<uint32_t>(quad, i);
    if ((1u << (at<uint32_t>(quad, 0x58) & 31)) & 3) {
        at<uint32_t>(node, 8) = at<uint32_t>(quad, 0x60);
        at<uint32_t>(node, 4) = at<uint32_t>(Scene(), 0x304);
        at<uint32_t>(Scene(), 0x304) = node;
        at<uint32_t>(Scene(), 0x30C) += 1;
    } else {
        at<uint32_t>(node, 8) = at<uint32_t>(quad, 0x50);
        at<uint32_t>(node, 4) = at<uint32_t>(Scene(), 0x308);
        at<uint32_t>(Scene(), 0x308) = node;
        at<uint32_t>(Scene(), 0x310) += 1;
    }
}

// nglFindMeshPreferFile: a mesh by its 32-byte name (`key`): first among the file's meshes (+0x138, each +0 its name,
// +0x38 the next), else from the mesh manager (0x00902a80, its vtable +8 find, thiscall). Returns the mesh
uint32_t nglFindMeshPreferFile(uint32_t key, uint32_t file) {
    for (uint32_t m = at<uint32_t>(file, 0x138); m; m = at<uint32_t>(m, 0x38)) {
        const uint32_t name = at<uint32_t>(m, 0);
        uint32_t i = 0;
        while (i < 8 && at<uint32_t>(name, i * 4) == at<uint32_t>(key, i * 4)) i++;
        if (i == 8) return m;
    }
    const uint32_t manager = title_global<uint32_t>(0x00902A80);
    return CallReg(&X86Context::ecx, manager, at<uint32_t>(at<uint32_t>(manager, 0), 8), {key});
}

// nglTextureSetPixel: one byte of a swizzled texture (its bits at +0x20) set: x and y spread over the swizzle masks
// (0x00902b44, 0x00902b48), each kept masked (0x00902b50, 0x00902b54), their sum the byte's offset. The game shifts y
// in its first argument's slot (`slot`) as it goes
void nglTextureSetPixel(uint32_t texture, uint32_t x, uint32_t y, uint8_t value, uint32_t slot) {
    const uint32_t bits = at<uint32_t>(texture, 0x20);
    const uint32_t wmask = title_global<uint32_t>(0x00902B44);
    uint32_t sx = Swizzle(wmask, x);
    const uint32_t hmask = title_global<uint32_t>(0x00902B48);
    uint32_t sy = Swizzle(hmask, y);
    at<uint32_t>(slot, 0) = y;
    sy = (0u - sy) & hmask;
    sx = (0u - sx) & wmask;
    sy = (0u - sy) & hmask;
    sx = (0u - sx) & wmask;
    title_global<uint32_t>(0x00902B54) = sy;
    title_global<uint32_t>(0x00902B50) = sx;
    at<uint8_t>(sy | sx, bits) = value;
}
}  // namespace

// nglListAddQuad (quad; cdecl)
DECOMP_FUNC(0005E270) {
    decomp::nglListAddQuad(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglFindMeshPreferFile (key, file; cdecl): eax the mesh
DECOMP_FUNC(000674C0) {
    ctx.eax = decomp::nglFindMeshPreferFile(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// nglTextureSetPixel (texture, x, y, value; cdecl)
DECOMP_FUNC(0006A900) {
    using decomp::Arg;
    decomp::nglTextureSetPixel(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), uint8_t(Arg(ctx, 3)), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// ---- from ngl_matrix.cpp ----
// The NGL renderer's matrices: the orthographic, off-centre, viewport, screen-to-clip and target-scale matrices, a
// mesh node's world matrix (its scale taken out), its cached world inverse and its view depth, the camera matrix and
// the viewport set on the current scene, and a colour packed from four floats.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A matrix is four rows of four floats (0x40 bytes). The current scene is at 0x0090259c: +0x150 its view matrix,
// +0x2f8 its render target (+0x10 and +0x14 the width and height, +0x28 bit 2 the back buffer).
namespace decomp {
namespace {
constexpr uint32_t kOne = 0x0083EB20;    // 1.0f
constexpr uint32_t kHalf = 0x0083EB24;   // 0.5f

struct Vec4_ngl_matrix {
    float v[4];
};

// a row of the matrix at `out`
void Row(uint32_t out, uint32_t row, float a, float b, float c, float d) {
    at<float>(out, row * 16 + 0) = a;
    at<float>(out, row * 16 + 4) = b;
    at<float>(out, row * 16 + 8) = c;
    at<float>(out, row * 16 + 12) = d;
}
void Row(uint32_t out, uint32_t row, const Vec4_ngl_matrix& r) { Row(out, row, r.v[0], r.v[1], r.v[2], r.v[3]); }

Vec4_ngl_matrix Load_ngl_matrix(uint32_t addr) {
    Vec4_ngl_matrix r;
    for (int i = 0; i < 4; i++) r.v[i] = at<float>(addr, i * 4);
    return r;
}

// a row times one value (mulps with a splat), and two rows added (addps)
Vec4_ngl_matrix Mul(const Vec4_ngl_matrix& a, float s) {
    Vec4_ngl_matrix r;
    for (int i = 0; i < 4; i++) r.v[i] = a.v[i] * s;
    return r;
}
Vec4_ngl_matrix Add(const Vec4_ngl_matrix& a, const Vec4_ngl_matrix& b) {
    Vec4_ngl_matrix r;
    for (int i = 0; i < 4; i++) r.v[i] = a.v[i] + b.v[i];
    return r;
}

// a render target's width or height as the game reads it: an unsigned value through the x87 (fild, 2^32 added when
// it reads negative), the result as a float
double TargetSize(uint32_t value) {
    double d = double(int32_t(value));
    if (int32_t(value) < 0) d = X87(d + double(g(0x0083EB2C)));
    return d;
}

// a rigid transform's inverse into `dst`: rows 0..2 the 3x3 transposed (each w the z row's value, as the game's
// shuffles leave it), row 3 the translation negated (xor the sign mask at `mask`) times them
void RigidInverse(const uint32_t world[16], uint32_t mask, uint32_t dst) {
    auto f = [&](int i) { return std::bit_cast<float>(world[i]); };
    const Vec4_ngl_matrix r0 = {{f(0), f(4), f(8), f(8)}};
    const Vec4_ngl_matrix r1 = {{f(1), f(5), f(9), f(9)}};
    const Vec4_ngl_matrix r2 = {{f(2), f(6), f(10), f(10)}};
    Vec4_ngl_matrix n;
    for (int i = 0; i < 4; i++) n.v[i] = std::bit_cast<float>(world[12 + i] ^ title_global<uint32_t>(mask + i * 4));
    const Vec4_ngl_matrix c = Mul(r2, n.v[2]);
    const Vec4_ngl_matrix b = Mul(r1, n.v[1]);
    const Vec4_ngl_matrix t = Add(Add(Mul(r0, n.v[0]), b), c);
    Row(dst, 0, r0);
    Row(dst, 1, r1);
    Row(dst, 2, r2);
    Row(dst, 3, t);
}

// a value clamped to -1 (0x0083eb34) .. 1 as the game compares (a NaN kept)
float ClampUnit(float v) {
    if (g(0x0083EB34) > v) return g(0x0083EB34);
    return v > g(kOne) ? g(kOne) : v;
}

// the current scene's target size as floats: the back buffer's from nglGetScreenWidth and nglGetScreenHeight
// (0x64640, 0x64650), any other's from its fields through the x87
void SceneTargetSize(float& w, float& h) {
    const uint32_t target = at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8);
    if (at<uint8_t>(target, 0x28) & 4) {
        w = float(int32_t(Call(0x00064640, {})));
        h = float(int32_t(Call(0x00064650, {})));
    } else {
        w = float(TargetSize(at<uint32_t>(target, 0x10)));
        h = float(TargetSize(at<uint32_t>(target, 0x14)));
    }
}
}  // namespace

// nglMatrixOrtho: an orthographic projection with x and y scales and the depth range near..far mapped to 0..1
uint32_t nglMatrixOrtho(uint32_t out, float x_scale, float y_scale, float near_z, float far_z) {
    const float one = g(kOne);
    const float depth = far_z - near_z;
    const float a = one / depth;
    const float an = a * near_z;
    const float b = 0.0f - an;
    Row(out, 0, x_scale, 0.0f, 0.0f, 0.0f);
    Row(out, 1, 0.0f, y_scale, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, a, 0.0f);
    Row(out, 3, 0.0f, 0.0f, b, one);
    return out;
}

// nglMatrixOrthoOffCenter: the rectangle left..right, bottom..top mapped to -1..1 (the scale 2 at 0x0083eba8)
uint32_t nglMatrixOrthoOffCenter(uint32_t out, float left, float bottom, float right, float top) {
    const float one = g(kOne);
    const float height = top - bottom;
    const float ysum = bottom + top;
    const float yoff = ysum / height;
    const float width = right - left;
    const float ty = 0.0f - yoff;
    const float xsum = left + right;
    const float xoff = xsum / width;
    const float tx = 0.0f - xoff;
    const float two = g(0x0083EBA8);
    const float sy = two / height;
    const float sx = two / width;
    Row(out, 0, sx, 0.0f, 0.0f, 0.0f);
    Row(out, 1, 0.0f, sy, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, one, 0.0f);
    Row(out, 3, tx, ty, 0.0f, one);
    return out;
}

// nglMatrixViewport: clip space onto the rectangle x0..x1, y0..y1 (y down). The game's own rows: the x scale is also
// in row 0's w and the x centre in row 3's w (not 1)
uint32_t nglMatrixViewport(uint32_t out, float x0, float y0, float x1, float y1) {
    const float half = g(kHalf);
    const float xs = x0 + x1;
    const float cx = xs * half;
    const float ys = y0 + y1;
    const float cy = ys * half;
    const float one = g(kOne);
    const float yd = y0 - y1;
    const float sy = yd * half;
    const float xd = x1 - x0;
    const float sx = xd * half;
    Row(out, 0, sx, 0.0f, 0.0f, sx);
    Row(out, 1, 0.0f, sy, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, one, 0.0f);
    Row(out, 3, cx, cy, 0.0f, cx);
    return out;
}

// nglMatrixScreenToClip: screen pixels to clip space for the current scene's target: half its size (the back buffer's
// fixed half size at 0x0083ec64 and 0x0083eed4), the offset at 0x0083eb34 (-1)
uint32_t nglMatrixScreenToClip(uint32_t out) {
    const uint32_t target = at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8);
    float hw, hh;
    if (at<uint8_t>(target, 0x28) & 4) {
        hw = g(0x0083EC64);
        hh = g(0x0083EED4);
    } else {
        hw = float(X87(TargetSize(at<uint32_t>(target, 0x10)) * double(g(kHalf))));
        hh = float(X87(TargetSize(at<uint32_t>(target, 0x14)) * double(g(kHalf))));
    }
    const float one = g(kOne);
    const float off = g(0x0083EB34);
    const float sy = one / hh;
    const float sx = one / hw;
    Row(out, 0, sx, 0.0f, 0.0f, 0.0f);
    Row(out, 1, 0.0f, sy, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, one, 0.0f);
    Row(out, 3, off, off, 0.0f, one);
    return out;
}

// nglMatrixTargetScale: a target's half size times a scale (x, y; z the offset added to both), the back buffer's
// size from nglGetScreenWidth and nglGetScreenHeight (0x64640, 0x64650). Row 2's z is 0x0083eee8
uint32_t nglMatrixTargetScale(uint32_t out, uint32_t target, uint32_t scale) {
    float w, h;
    if (at<uint8_t>(target, 0x28) & 4) {
        w = float(int32_t(Call(0x00064640, {})));
        h = float(int32_t(Call(0x00064650, {})));
    } else {
        w = float(TargetSize(at<uint32_t>(target, 0x10)));
        h = float(TargetSize(at<uint32_t>(target, 0x14)));
    }
    const float half = g(kHalf);
    float sx = at<float>(scale, 0) * w;
    float sy = at<float>(scale, 4) * h;
    sy = sy * half;
    const float ty = at<float>(scale, 8) + sy;
    sx = sx * half;
    const float tx = at<float>(scale, 8) + sx;
    Row(out, 0, sx, 0.0f, 0.0f, 0.0f);
    Row(out, 1, 0.0f, sy, 0.0f, 0.0f);
    Row(out, 2, 0.0f, 0.0f, g(0x0083EEE8), 0.0f);
    Row(out, 3, tx, ty, 0.0f, g(kOne));
    return out;
}

// nglNode_CalcWorldMatrix: a mesh node's world matrix (the node's first 0x40 bytes) into `out`; a node whose
// instance (+0x90) has bit 1 set has its scale (the instance's +0x10) divided out of rows 0..2 (the reciprocal
// refined once: (2 - r * s) * r, the 2s at 0x007b4770). Returns out
uint32_t nglNode_CalcWorldMatrix(uint32_t node, uint32_t out) {
    const uint32_t inst = at<uint32_t>(node, 0x90);
    uint32_t m[16];
    if (at<uint8_t>(inst, 0) & 2) {
        const Vec4_ngl_matrix s = Load_ngl_matrix(inst + 0x10), two = Load_ngl_matrix(0x007B4770);
        Vec4_ngl_matrix inv;
        for (int i = 0; i < 4; i++) {
            const float r = 1.0f / s.v[i];
            const float rs = r * s.v[i];
            const float d = two.v[i] - rs;
            inv.v[i] = d * r;
        }
        for (int row = 0; row < 3; row++) {
            const Vec4_ngl_matrix v = Mul(Load_ngl_matrix(node + row * 16), inv.v[row]);
            for (int i = 0; i < 4; i++) m[row * 4 + i] = Bits(v.v[i]);
        }
        for (int i = 0; i < 4; i++) m[12 + i] = at<uint32_t>(node, 0x30 + i * 4);
    } else {
        for (int i = 0; i < 16; i++) m[i] = at<uint32_t>(node, i * 4);
    }
    for (int i = 0; i < 16; i++) at<uint32_t>(out, i * 4) = m[i];
    return out;
}

// nglNode_GetWorldInverse: a mesh node's world inverse into `out`, made once a frame and kept at +0x80 (0x40 bytes
// from the frame memory at 0x009025a8, 64-aligned; the sign mask 0x007b4740). Returns out
uint32_t nglNode_GetWorldInverse(uint32_t node, uint32_t out) {
    if (at<uint32_t>(node, 0x80) == 0) {
        const uint32_t p = (title_global<uint32_t>(0x009025A8) + 0x3F) & 0xFFFFFFC0u;
        title_global<uint32_t>(0x009025A8) = p + 0x40;
        at<uint32_t>(node, 0x80) = p;
        uint32_t world[16];
        {
            GuestArray<uint32_t, 16> tmp({});
            nglNode_CalcWorldMatrix(node, tmp.addr());
            for (int i = 0; i < 16; i++) world[i] = at<uint32_t>(tmp.addr(), i * 4);
        }
        RigidInverse(world, 0x007B4740, at<uint32_t>(node, 0x80));
    }
    const uint32_t src = at<uint32_t>(node, 0x80);
    for (int i = 0; i < 16; i++) at<uint32_t>(out, i * 4) = at<uint32_t>(src, i * 4);
    return out;
}

// nglNode_ViewDepth: a node's (ecx) view depth: its position (+0x10's +0x10) through its matrix (+0xc), then the
// scene's view matrix, the z plus its radius (+0x10's +0x20), on the x87 stack. eax, ecx and edx as the game leaves
// them
double nglNode_ViewDepth(uint32_t node, uint32_t& eax, uint32_t& ecx, uint32_t& edx) {
    const uint32_t m = at<uint32_t>(node, 0xC);
    const uint32_t p = at<uint32_t>(node, 0x10);
    const Vec4_ngl_matrix v = Load_ngl_matrix(p + 0x10);
    Vec4_ngl_matrix w = Add(Load_ngl_matrix(m + 0x30), Mul(Load_ngl_matrix(m), v.v[0]));
    w = Add(w, Mul(Load_ngl_matrix(m + 0x10), v.v[1]));
    w = Add(w, Mul(Load_ngl_matrix(m + 0x20), v.v[2]));
    const uint32_t view = title_global<uint32_t>(kScene) + 0x150;
    Vec4_ngl_matrix s = Add(Load_ngl_matrix(view + 0x30), Mul(Load_ngl_matrix(view), w.v[0]));
    s = Add(s, Mul(Load_ngl_matrix(view + 0x10), w.v[1]));
    s = Add(s, Mul(Load_ngl_matrix(view + 0x20), w.v[2]));
    eax = at<uint32_t>(view, 0x3C), ecx = p, edx = at<uint32_t>(view, 0x38);
    return X87(double(s.v[2]) + double(at<float>(p, 0x20)));
}

// nglVec4ToColor: a colour (ecx, r g b a floats) packed as A8R8G8B8: each 255 at 1 or above, 0 at 0 or below, else
// times 255 (0x0083eb8c) plus 0.5 through the C library's _ftol
uint32_t nglVec4ToColor(uint32_t color) {
    X86Context& ctx = *t_ctx;
    uint32_t c[4];
    const uint32_t order[4] = {0, 4, 8, 0xC};
    for (int i = 0; i < 4; i++) {
        const float v = at<float>(color, order[i]);
        if (v >= g(kOne)) {
            c[i] = 0xFF;
        } else if (0.0f >= v) {
            c[i] = 0;
        } else {
            const double x = X87(double(v) * double(g(0x0083EB8C)));
            x87_push(ctx, X87(x + double(g(kHalf))));
            c[i] = Call(0x001F0BF4, {});  // _ftol
        }
    }
    return (((((c[3] << 8) | c[0]) << 8) | c[1]) << 8) | c[2];
}

// nglSetCameraMatrix: the current scene's view matrix (+0x150) the inverse of the camera's (the sign mask
// 0x007bc420), then the scene updated (nglUpdateScene 0x5fc90, 1)
void nglSetCameraMatrix(uint32_t m) {
    uint32_t world[16];
    for (int i = 0; i < 16; i++) world[i] = at<uint32_t>(m, i * 4);
    RigidInverse(world, 0x007BC420, title_global<uint32_t>(kScene) + 0x150);
    Call(0x0005FC90, {1});
}

// nglSetViewportNormalized: the current scene's viewport from -1..1 coordinates: each clamped into +0x338..+0x344,
// the pixel rectangle (+0x318 x0, +0x31c y0, +0x320 x1, +0x324 y1) from the unclamped ones ((v + 1) / 2 times the
// target's size, plus 0.5, truncated), then the scene updated. The game's x87 path leaves the height (a float) in
// the first argument's slot (`arg0`)
void nglSetViewportNormalized(float x0, float y0, float x1, float y1, uint32_t arg0) {
    at<float>(title_global<uint32_t>(kScene), 0x338) = ClampUnit(x0);
    at<float>(title_global<uint32_t>(kScene), 0x33C) = ClampUnit(y0);
    at<float>(title_global<uint32_t>(kScene), 0x340) = ClampUnit(x1);
    at<float>(title_global<uint32_t>(kScene), 0x344) = ClampUnit(y1);
    const uint32_t target = at<uint32_t>(title_global<uint32_t>(kScene), 0x2F8);
    float w, h;
    SceneTargetSize(w, h);
    if (!(at<uint8_t>(target, 0x28) & 4)) at<float>(arg0, 0) = h;
    const float one = g(kOne), half = g(kHalf);
    auto pixel = [&](float v, float size) {
        float r = v + one;
        r = r * half;
        r = r * size;
        r = r + half;
        return sse_cvtt(r);
    };
    const uint32_t scene = title_global<uint32_t>(kScene);
    at<int32_t>(scene, 0x318) = pixel(x0, w);
    at<int32_t>(scene, 0x320) = pixel(x1, w);
    at<int32_t>(scene, 0x31C) = pixel(y0, h);
    at<int32_t>(scene, 0x324) = pixel(y1, h);
    Call(0x0005FC90, {1});
}

// nglSetViewportRect: the current scene's viewport from a pixel rectangle: each edge mapped to -1..1 by the target's
// size (into +0x328..+0x334), the scene updated, then nglSetViewportNormalized on them. The game leaves the mapped
// y1, y0 and x1 in its first three argument slots (`args`)
void nglSetViewportRect(float x0, float y0, float x1, float y1, uint32_t args) {
    float w, h;
    SceneTargetSize(w, h);
    const float one = g(kOne), two = g(0x0083EBA8);
    const float iw = one / w;
    float a = iw * x0;
    float c = x1 + one;
    c = c * iw;
    const float ih = one / h;
    a = a * two;
    a = a - one;
    at<float>(title_global<uint32_t>(kScene), 0x328) = a;
    float b = ih * y0;
    b = b * two;
    b = b - one;
    at<float>(title_global<uint32_t>(kScene), 0x32C) = b;
    float d = y1 + one;
    c = c * two;
    c = c - one;
    d = d * ih;
    at<float>(title_global<uint32_t>(kScene), 0x330) = c;
    d = d * two;
    d = d - one;
    at<float>(args, 0) = d;
    at<float>(args, 4) = b;
    at<float>(args, 8) = c;
    at<float>(title_global<uint32_t>(kScene), 0x334) = d;
    Call(0x0005FC90, {1});
    Call(0x000619A0, {Bits(a), Bits(b), Bits(c), Bits(d)});
}
}  // namespace

// the matrices: cdecl, eax the matrix
DECOMP_FUNC(0005ED60) {
    using decomp::ArgF;
    ctx.eax = decomp::nglMatrixOrtho(decomp::Arg(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0005EEA0) {
    using decomp::ArgF;
    ctx.eax = decomp::nglMatrixOrthoOffCenter(decomp::Arg(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0005F1B0) {
    using decomp::ArgF;
    ctx.eax = decomp::nglMatrixViewport(decomp::Arg(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ArgF(ctx, 4));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(0005F010) {
    ctx.eax = decomp::nglMatrixScreenToClip(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00073CE0) {
    using decomp::Arg;
    ctx.eax = decomp::nglMatrixTargetScale(Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// nglNode_CalcWorldMatrix (ecx the node, out; ret 4): eax out, ecx 0 after the copy
DECOMP_FUNC(000495D0) {
    ctx.eax = decomp::nglNode_CalcWorldMatrix(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.ecx = 0;
    ctx.esp += 4 + 4;
}

// nglNode_GetWorldInverse (ecx the node, out; ret 4): eax out, ecx 0 after the copy
DECOMP_FUNC(00049750) {
    ctx.eax = decomp::nglNode_GetWorldInverse(ctx.ecx, decomp::Arg(ctx, 0));
    ctx.ecx = 0;
    ctx.esp += 4 + 4;
}

// nglNode_ViewDepth (ecx the node): the depth on the x87 stack
DECOMP_FUNC(00046DF0) {
    const double depth = decomp::nglNode_ViewDepth(ctx.ecx, ctx.eax, ctx.ecx, ctx.edx);
    x87_push(ctx, depth);
    decomp::ReturnCdecl(ctx);
}

// nglVec4ToColor (ecx the colour): eax the packed colour
DECOMP_FUNC(00073750) {
    ctx.eax = decomp::nglVec4ToColor(ctx.ecx);
    decomp::ReturnCdecl(ctx);
}

// nglSetCameraMatrix (matrix; cdecl)
DECOMP_FUNC(00061DC0) {
    decomp::nglSetCameraMatrix(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglSetViewportNormalized and nglSetViewportRect (x0, y0, x1, y1; cdecl)
DECOMP_FUNC(000619A0) {
    using decomp::ArgF;
    decomp::nglSetViewportNormalized(ArgF(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00061B70) {
    using decomp::ArgF;
    decomp::nglSetViewportRect(ArgF(ctx, 0), ArgF(ctx, 1), ArgF(ctx, 2), ArgF(ctx, 3), ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}
namespace decomp {

// nglGetMatrix: one of the current scene's matrices copied out, the scene brought up to date first when stale
// (+0x3b8, nglUpdateScene 0x5fc90): 0 its +0xd0 and 2 its +0x150 (the view) as affine matrices (each row's w from
// 0x007bc4a0, the last row's from 0x007bc4b0), 1 its +0x110 and 3 its +0x190 as they are; any other the identity
// (0x007bc4d0..0x007bc4f0 times 1, the last row 0x007bc600). xmm0 left as the game leaves it (the last row moved
// through it)
void nglGetMatrix(uint32_t out, uint32_t which, X86Context& ctx) {
    uint32_t scene = title_global<uint32_t>(kScene);
    if (at<uint8_t>(scene, 0x3B8)) {
        Call(0x0005FC90, {0});
        scene = title_global<uint32_t>(kScene);
    }
    if (which == 0 || which == 2) {
        const uint32_t m = scene + (which == 0 ? 0xD0 : 0x150);
        uint32_t rows[16];
        for (uint32_t i = 0; i < 16; i++) rows[i] = at<uint32_t>(m, i * 4);
        for (uint32_t r = 0; r < 4; r++) {
            for (uint32_t i = 0; i < 3; i++) at<uint32_t>(out, r * 16 + i * 4) = rows[r * 4 + i];
            at<uint32_t>(out, r * 16 + 12) = title_global<uint32_t>(r < 3 ? 0x007BC4A0 : 0x007BC4B0);
        }
        for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = at<uint32_t>(out, 0x30 + i * 4);
    } else if (which == 1 || which == 3) {
        const uint32_t m = scene + (which == 1 ? 0x110 : 0x190);
        for (uint32_t i = 0; i < 0x40; i += 4) at<uint32_t>(out, i) = at<uint32_t>(m, i);
    } else {
        const uint32_t rows[3] = {0x007BC4D0, 0x007BC4E0, 0x007BC4F0};
        for (uint32_t r = 0; r < 3; r++) {
            const float one = g(0x007BC4B0);
            float v[4];
            for (uint32_t i = 0; i < 4; i++) v[i] = g(rows[r] + i * 4) * one;
            for (uint32_t i = 0; i < 4; i++) at<float>(out, r * 16 + i * 4) = v[i];
            for (uint32_t i = 0; i < 4; i++) ctx.xmm[0].u[i] = Bits(v[i]);
        }
        for (uint32_t i = 0; i < 16; i += 4) at<uint32_t>(out, 0x30 + i) = title_global<uint32_t>(0x007BC600 + i);
    }
}
}  // namespace

// nglGetMatrix (out, which; cdecl): eax the matrix
DECOMP_FUNC(00061F30) {
    const uint32_t out = decomp::Arg(ctx, 0);
    decomp::nglGetMatrix(out, decomp::Arg(ctx, 1), ctx);
    ctx.eax = out;
    decomp::ReturnCdecl(ctx);
}

// ---- from ngl_mesh.cpp ----
// The mesh builder's index strips, a mesh's level of detail by its view depth, a mesh matrix with its scale taken
// out and a mesh section's bone matrix palette, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

uint32_t AnimScript_AppendIndices(uint32_t list, uint32_t count, uint32_t base);  // anim_script.cpp

// nglMeshBuilder_AddStrip: a strip of count indices (first argument) from the builder's next vertex (its vertex
// count divided by the stride, second argument), appended by nglMeshBuilder_AddIndexRun (0x1D230, in anim_script.cpp
// as AnimScript_AppendIndices); after the first strip, joined to the last one by repeated indices (two, or three to
// keep the winding). The count's stack slot ends as the indices added; eax and ecx as the game leaves them
void nglMeshBuilder_AddStrip(uint32_t count, uint32_t stride, uint32_t count_slot, uint32_t& eax, uint32_t& ecx) {
    eax = title_global<uint32_t>(0x00902960) / stride;
    const uint32_t buf = title_global<uint32_t>(0x0090296C);
    const uint32_t mesh = title_global<uint32_t>(0x00902930);
    eax += at<uint32_t>(mesh, 0x40);
    uint32_t added = count;
    if (at<uint32_t>(mesh, 0x2C) != 0) {
        const bool even = (~title_global<uint8_t>(0x00902958) & 1) != 0;
        at<uint32_t>(count_slot, 0) = even ? count + 2 : count + 3;
        uint32_t n = title_global<uint32_t>(0x00902964);
        at<uint16_t>(buf, n * 2) = at<uint16_t>(buf, n * 2 - 2);
        n = title_global<uint32_t>(0x00902964) + 1;
        title_global<uint32_t>(0x00902964) = n;
        at<uint16_t>(buf, n * 2) = uint16_t(eax);
        n = title_global<uint32_t>(0x00902964) + 1;
        title_global<uint32_t>(0x00902964) = n;
        if (!even) {
            at<uint16_t>(buf, n * 2) = uint16_t(eax);
            title_global<uint32_t>(0x00902964) += 1;
        }
        AnimScript_AppendIndices(buf, count, eax);
        added = at<uint32_t>(count_slot, 0);
    } else {
        AnimScript_AppendIndices(buf, count, eax);
    }
    title_global<uint32_t>(0x00902958) = count;
    ecx = at<uint32_t>(mesh, 0x2C) + added;
    eax = at<uint32_t>(mesh, 0x40) + count;
    at<uint32_t>(mesh, 0x2C) = ecx;
    at<uint32_t>(mesh, 0x40) = eax;
}
namespace {
// four lanes of a row times a scalar, plus a row, the game's SSE order: row3 + row0*x, + row1*y, + row2*z
void TransformPoint(uint32_t m0, uint32_t m1, uint32_t m2, uint32_t m3, const float v[3], float out[4]) {
    for (uint32_t i = 0; i < 4; i++) {
        const float a = at<float>(m0, i * 4) * v[0];
        float s = at<float>(m3, i * 4) + a;
        const float b = at<float>(m1, i * 4) * v[1];
        s = s + b;
        const float c = at<float>(m2, i * 4) * v[2];
        s = s + c;
        out[i] = s;
    }
}
}  // namespace

// nglSelectMeshLodWithMatrix: the mesh's centre (+0x20) through the matrix and then the scene's view (+0x150); the
// level of detail is one past the last of the mesh's levels (+0x18 their count, +0x1c 8 bytes each, +4 the distance)
// whose distance the view depth is beyond, 0 when none
uint32_t nglSelectMeshLodWithMatrix(uint32_t mesh, uint32_t m) {
    const float c[3] = {at<float>(mesh, 0x20), at<float>(mesh, 0x24), at<float>(mesh, 0x28)};
    float p[4], q[4];
    TransformPoint(m, m + 0x10, m + 0x20, m + 0x30, c, p);
    const uint32_t view = title_global<uint32_t>(0x0090259C) + 0x150;
    TransformPoint(view, view + 0x10, view + 0x20, view + 0x30, p, q);
    const float depth = q[2];
    for (int32_t i = Wrap(at<uint32_t>(mesh, 0x18) - 1); i >= 0; i--)
        if (depth > at<float>(at<uint32_t>(mesh, 0x1C) + uint32_t(i) * 8, 4)) return uint32_t(i) + 1;
    return 0;
}

// nglScaleMeshMatrix: the largest of the scale's (+0x10 of the second matrix) absolute x, y, z (by the game's maxps
// order) to *out, and the static matrix 0x902af0 (its guard bit at 0x902b30) the first matrix with its rows times the
// scale's x, y and z, its last row kept; eax the static matrix
uint32_t nglScaleMeshMatrix(uint32_t m, uint32_t scaled, uint32_t out) {
    uint32_t sb[4];
    float s[4], a[4];
    for (uint32_t i = 0; i < 4; i++) {
        sb[i] = at<uint32_t>(scaled, 0x10 + i * 4);
        s[i] = std::bit_cast<float>(sb[i]);
        a[i] = std::bit_cast<float>(~title_global<uint32_t>(0x007BDCE0 + i * 4) & sb[i]);
    }
    const float zy = a[2] > a[1] ? a[2] : a[1];  // maxps: the second operand when not greater (or NaN)
    const float big = zy > a[0] ? zy : a[0];
    at<float>(out, 0) = big;
    if (!(title_global<uint8_t>(0x00902B30) & 1)) title_global<uint32_t>(0x00902B30) |= 1;
    for (uint32_t r = 0; r < 3; r++)
        for (uint32_t i = 0; i < 4; i++) {
            const float v = at<float>(m, r * 0x10 + i * 4) * s[r];
            title_global<float>(0x00902AF0 + r * 0x10 + i * 4) = v;
        }
    for (uint32_t i = 0; i < 4; i++) title_global<uint32_t>(0x00902B20 + i * 4) = at<uint32_t>(m, 0x30 + i * 4);
    return 0x00902AF0;
}
}  // namespace

// the count and the stride on the stack
DECOMP_FUNC(0001D280) {
    decomp::nglMeshBuilder_AddStrip(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), ctx.esp + 4, ctx.eax, ctx.ecx);
    decomp::ReturnCdecl(ctx);
}


// nglSelectMeshLodWithMatrix (mesh, matrix; cdecl): eax the level
DECOMP_FUNC(000683A0) {
    ctx.eax = decomp::nglSelectMeshLodWithMatrix(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    decomp::ReturnCdecl(ctx);
}

// nglScaleMeshMatrix (matrix, scaled, out; cdecl): eax the static matrix
DECOMP_FUNC(00068680) {
    ctx.eax = decomp::nglScaleMeshMatrix(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1), decomp::Arg(ctx, 2));
    decomp::ReturnCdecl(ctx);
}

// ---- from ngl_parsemesh.cpp ----
// nglParseMesh: a mesh file's data ("XBXM", version 0x601) relocated from the address it was saved at and
// registered with the renderer: its sections (materials, meshes and type-3 records), then each new mesh's bone
// matrices inverted in place, one bounding sphere shared by all of them and their LOD lists resolved. Decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written in the game's own frame: the calls go out at the game's esp with its return addresses and the registers it
// has there (the callees are thiscall methods of objects the file names, so the registers a callee might read are
// the game's), and the buffers the callees get (the 32-byte names, the scratch block) sit at the game's addresses.
// Frame slots only this function reads back are kept in locals. The xmm registers are worked on in place, as the
// game leaves them (the callees in between change them too).
namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kStrncmp = 0x001EEAF0;              // CRT strncmp (cdecl)
constexpr uint32_t kShaderCacheFind = 0x00093F10;      // ShaderCache_Find (thiscall, the 32-byte name)
constexpr uint32_t kRelocateMesh = 0x000677B0;         // nglRelocateMesh (delta, 0, mesh; cdecl)
constexpr uint32_t kMeshFileFindMesh = 0x00067510;     // nglMeshFileFindMesh (name, file; cdecl)
constexpr uint32_t kCreateVertexBuffer = 0x000668D0;   // nglCreateVertexBufferPhysical (thiscall, ret 0xC)
constexpr uint32_t kPhysicalProtect = 0x001E76AA;      // XPhysicalProtect (address, size, protect; stdcall)
constexpr uint32_t kAlignedAlloc = 0x00093950;         // Mem_AlignedAlloc (size, align, flags; cdecl)
constexpr uint32_t kResourceRegister = 0x003E7FD0;     // D3DResource_Register (resource, data; stdcall)
constexpr uint32_t kRelocateSection3 = 0x0007A860;     // nglMeshFile_RelocateSection3 (file, section, delta; cdecl)
constexpr uint32_t kFindMeshPreferFile = 0x000674C0;   // nglFindMeshPreferFile (name, file; cdecl)

constexpr uint32_t kMagic = 0x007BE06C;         // "XBXM"
constexpr uint32_t kMaterialCache = 0x00902AC0;  // material classes by name
constexpr uint32_t kCallbackCache = 0x00902AD4;  // part callbacks by name
constexpr uint32_t kMeshManager = 0x00902A80;
constexpr uint32_t kDefaultMaterial = 0x008A2E20;
constexpr uint32_t kHuge = 0x007BE068;      // the box's starting extent
constexpr uint32_t kSignMask = 0x007BDCE0;  // 0x80000000 in each lane
constexpr uint32_t kZero4 = 0x007BDD40;
constexpr uint32_t kHalf4 = 0x007BDD30;
constexpr uint32_t kThree4 = 0x007BDD20;

// The frame, from S = ((entry esp - 4) & ~15) - 0x1A0 (ebp, then ebx, esi and edi pushed): the buffers callees read
constexpr uint32_t kKeyMesh = 0x40;      // a part's material name, then its callback's name
constexpr uint32_t kKeyMaterial = 0x80;  // a material's class name
constexpr uint32_t kScratch = 0xA0;      // handed to a material that refused a part

// the mesh file's flag that a mesh's matrices and sphere are done
constexpr uint32_t kDone = 0x10000;

// movaps from / to guest memory, dword by dword in address order
X86Xmm LoadX(uint32_t a) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.u[i] = R32(a + i * 4);
    return v;
}
void StoreX(uint32_t a, const X86Xmm& v) {
    for (int i = 0; i < 4; i++) W32(a + i * 4, v.u[i]);
}
X86Xmm LoadSSX(uint32_t bits) {
    X86Xmm v{};
    v.u[0] = bits;
    return v;
}
X86Xmm Splat_ngl_parsemesh(uint32_t bits) {
    X86Xmm v;
    for (int i = 0; i < 4; i++) v.u[i] = bits;
    return v;
}

// shufps a, b, imm: two lanes of a, then two of b
X86Xmm Shuf(const X86Xmm& a, const X86Xmm& b, int imm) {
    X86Xmm r;
    r.u[0] = a.u[imm & 3];
    r.u[1] = a.u[(imm >> 2) & 3];
    r.u[2] = b.u[(imm >> 4) & 3];
    r.u[3] = b.u[(imm >> 6) & 3];
    return r;
}

// the scalar ops with the game's operand order (the first is the destination: when both are NaN its NaN comes
// out, so the host compiler must not swap them)
inline float Mul_ngl_parsemesh(float a, float b) {
    __asm__("mulss %1, %0" : "+x"(a) : "x"(b));
    return a;
}
inline float Add_ngl_parsemesh(float a, float b) {
    __asm__("addss %1, %0" : "+x"(a) : "x"(b));
    return a;
}
inline float Sub(float a, float b) {
    __asm__("subss %1, %0" : "+x"(a) : "x"(b));
    return a;
}
X86Xmm MulPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = Mul_ngl_parsemesh(a.f[i], b.f[i]);
    return r;
}
X86Xmm AddPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = Add_ngl_parsemesh(a.f[i], b.f[i]);
    return r;
}
X86Xmm SubPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = Sub(a.f[i], b.f[i]);
    return r;
}
// minps / maxps: the second operand unless the first is smaller (larger), so the second on a NaN
X86Xmm MinPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_min(a.f[i], b.f[i]);
    return r;
}
X86Xmm MaxPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.f[i] = sse_max(a.f[i], b.f[i]);
    return r;
}
X86Xmm XorPs(const X86Xmm& a, const X86Xmm& b) {
    X86Xmm r;
    for (int i = 0; i < 4; i++) r.u[i] = a.u[i] ^ b.u[i];
    return r;
}

// a 32-byte name copied to the frame for a lookup; edx is left with its last word, as the game's copy leaves it
void CopyKey(X86Context& c, uint32_t dst, uint32_t src) {
    uint32_t v = 0;
    for (uint32_t i = 0; i < 0x20; i += 4) {
        v = R32(src + i);
        W32(dst + i, v);
    }
    c.edx = v;
}

// the game's registers for a call; eax, ecx and edx are set by the caller where the game sets them
struct Regs {
    uint32_t ebx, esi, edi;
};

// a call out of the body: esp at the body's S with the arguments pushed, the game's return address, ebx, esi and
// edi as the game has them. esp is put back at S (the callee pops its own arguments, or the game's add esp does)
uint32_t Out(X86Context& c, uint32_t S, const Regs& r, uint32_t fn, uint32_t ret,
             std::initializer_list<uint32_t> args) {
    c.esp = S;
    for (const uint32_t* p = args.end(); p != args.begin();) Push(c, *--p);
    c.ebx = r.ebx, c.esi = r.esi, c.edi = r.edi;
    CallAt(c, fn, ret);
    c.esp = S;
    return c.eax;
}

// nglParseMesh's sections pass: every section table entry {type byte +3, +4, +8} relocated by delta, then by type
// 1 a material record (its class from the material cache by name when the header's saved address +0x10 is 0, else
// the default material; linked by +0xC, the first in the file's +0x13C), 2 a mesh (registered with the mesh manager,
// linked by +0x38, the first in +0x138, its parts' materials found, vertex and index buffers made, callbacks run), 3
// a record of nglMeshFile_RelocateSection3. ebx and esi carry over from one section to the next as the game's do
void ParseSections(X86Context& c, uint32_t S, uint32_t ebp, uint32_t hdr, uint32_t delta, Regs& r) {
    auto file = [&] { return R32(ebp + 0xC); };  // the argument, read again each time as the game does
    uint32_t prev_material = 0, prev_mesh = 0;
    uint32_t i = 0, off = 0;
    do {
        const uint32_t sec = R32(hdr + 0xC) + off;
        r.edi = delta;
        if (const uint32_t v = R32(sec + 4)) W32(sec + 4, v + delta);
        if (const uint32_t v = R32(sec + 8)) W32(sec + 8, v + delta);
        const uint8_t type = R8(sec + 3);
        if (type == 1) {
            const uint32_t rec = R32(sec + 4);
            r.esi = rec;
            if (const uint32_t v = R32(rec)) W32(rec, v + delta);
            if (const uint32_t v = R32(rec + 4)) W32(rec + 4, v + delta);
            const uint32_t f = file();
            W32(rec + 8, f);
            if (R32(f + 0x13C) == 0) W32(f + 0x13C, rec);
            if (prev_material) W32(prev_material + 0xC, rec);
            c.eax = R32(hdr + 0x10);
            prev_material = rec;
            if (c.eax == 0) {
                // the material's class by its name
                CopyKey(c, S + kKeyMaterial, R32(rec + 4));
                c.eax = S + kKeyMaterial;
                c.ecx = kMaterialCache;
                const uint32_t node = Out(c, S, r, kShaderCacheFind, 0x00067AD9, {S + kKeyMaterial});
                r.ebx = node;
                bool taken = false;
                if (node) {
                    const uint32_t cls = R32(node + 0x20);
                    c.ecx = cls, c.edx = R32(cls), c.eax = node;
                    Out(c, S, r, R32(c.edx + 0x18), 0x00067AE8, {rec});  // accepts this record?
                    if (uint8_t(c.eax) != 0) {
                        c.eax = R32(node + 0x20);
                        W32(rec + 4, c.eax);
                        taken = true;
                    }
                }
                if (!taken) W32(rec + 4, kDefaultMaterial);
            }
            c.ecx = R32(rec + 4), c.edx = R32(c.ecx);
            Out(c, S, r, R32(c.edx + 0x14), 0x00067B05, {rec, delta});  // relocate
            c.ecx = R32(rec + 4), c.eax = R32(c.ecx);
            Out(c, S, r, R32(c.eax + 0xC), 0x00067B0E, {rec});  // register
        } else if (type == 2) {
            const uint32_t mesh = R32(sec + 4);
            r.ebx = mesh;
            c.eax = R32(mesh);
            if (c.eax) {
                c.eax += delta;
                W32(mesh, c.eax);
            }
            c.ecx = R32(kMeshManager), c.edx = R32(c.ecx);
            Out(c, S, r, R32(c.edx + 0xC), 0x00067B35, {mesh});
            const uint32_t f = file();
            W32(mesh + 0x34, f);
            c.ecx = R32(f + 0x138);
            if (c.ecx == 0) W32(f + 0x138, mesh);
            c.eax = prev_mesh;
            if (prev_mesh) W32(prev_mesh + 0x38, mesh);
            prev_mesh = mesh;
            if ((R32(mesh + 4) & kDone) == 0) Out(c, S, r, kRelocateMesh, 0x00067B6C, {delta, 0, mesh});
            if (R32(mesh + 8) != 0) {
                uint32_t j = 0;
                do {
                    r.edi = j;
                    W32(R32(mesh + 0xC) + j * 8, 1);
                    const uint32_t part = R32(R32(mesh + 0xC) + j * 8 + 4);
                    r.esi = part;
                    if (const uint32_t v = R32(part)) W32(part, v + delta);
                    // the part's material, by name from this file first
                    CopyKey(c, S + kKeyMesh, R32(part));
                    c.eax = file(), c.ecx = S + kKeyMesh;
                    const uint32_t found = Out(c, S, r, kMeshFileFindMesh, 0x00067BE6, {S + kKeyMesh, c.eax});
                    W32(part + 4, found);
                    const uint32_t material = R32(found + 4);
                    c.eax = c.ecx = material, c.edx = R32(material);
                    Out(c, S, r, R32(c.edx + 0x1C), 0x00067BF7, {part});  // takes this part?
                    if (uint8_t(c.eax) == 0) {
                        c.ecx = R32(R32(part + 4) + 4), c.edx = R32(c.ecx), c.eax = S + kScratch;
                        Out(c, S, r, R32(c.edx + 4), 0x00067C0E, {S + kScratch});
                        W32(R32(part + 4) + 4, kDefaultMaterial);
                    }
                    // the vertex buffer
                    c.edx = R32(part + 0x48), c.eax = R32(part + 0x44), c.ecx = part + 0x44;
                    Out(c, S, r, kCreateVertexBuffer, 0x00067C2D, {c.eax, c.edx, 0x404});
                    // the index buffer, when the part has one: its memory protected, a D3D resource for it
                    c.eax = R32(part + 0x38);
                    if (c.eax) {
                        c.ecx = R32(part + 0x3C);
                        Out(c, S, r, kPhysicalProtect, 0x00067C43, {c.eax, c.ecx, 0x404});
                        const uint32_t res = Out(c, S, r, kAlignedAlloc, 0x00067C4E, {0x18, 4, 0});
                        W32(part + 0x34, res);
                        for (uint32_t k = 0; k < 0x18; k += 4) W32(res + k, 0);
                        W32(R32(part + 0x34), 0x20001);
                        c.ecx = R32(part + 0x34), c.edx = R32(part + 0x3C);
                        W32(c.ecx + 0xC, c.edx);
                        c.eax = R32(part + 0x34), c.ecx = R32(part + 0x3C);
                        W32(c.eax + 0x10, c.ecx);
                        c.edx = R32(part + 0x38), c.eax = R32(part + 0x34);
                        Out(c, S, r, kResourceRegister, 0x00067C8F, {c.eax, c.edx});
                    }
                    // the part's callback, by name, run on its record; dropped when there is none
                    if (const uint32_t cb = R32(part + 0x5C)) {
                        CopyKey(c, S + kKeyMesh, R32(cb));
                        c.eax = S + kKeyMesh, c.ecx = kCallbackCache;
                        const uint32_t node = Out(c, S, r, kShaderCacheFind, 0x00067CDE, {S + kKeyMesh});
                        if (node) {
                            c.ecx = R32(part + 0x5C);
                            W32(c.ecx + 4, part);
                            c.edx = R32(part + 0x5C);
                            Out(c, S, r, R32(node + 0x20), 0x00067CEF, {c.edx});
                        } else {
                            W32(part + 0x5C, 0);
                        }
                    }
                    // the material told of the part
                    if (const uint32_t m4 = R32(part + 4)) {
                        if (const uint32_t object = R32(m4 + 4)) {
                            c.eax = c.ecx = object, c.edx = R32(object);
                            Out(c, S, r, R32(c.edx + 0x20), 0x00067D11, {part});
                        }
                    }
                    j++;
                } while (j < R32(mesh + 8));
            }
        } else if (type == 3) {
            c.ecx = delta, c.edx = file(), c.eax = sec;
            Out(c, S, r, kRelocateSection3, 0x00067D33, {c.edx, sec, delta});
        }
        i++;
        off += 0xC;
        r.esi = off;
    } while (i < R32(hdr + 8));
    if (prev_mesh) W32(prev_mesh + 0x38, 0);
    if (prev_material) W32(prev_material + 0xC, 0);
}

// nglParseMesh's bounds pass. Each mesh not yet done: its bone matrices (+0x14, count +0x10) inverted in place as
// rigid transforms (rows 0-2 transposed, lane 3 = lane 2, then -t times the transpose), the box of the meshes'
// spheres (+0x20 centre, +0x30 radius) grown; a mesh without matrices is only marked done. Then each mesh's LOD list
// (+0x1C, count +0x18) resolved by name, the names not found dropped. Last, every mesh not done gets the box's
// bounding sphere (radius by sqrt, through the rsqrt and Newton step of the game) and is marked done.
void ParseBounds(X86Context& c, uint32_t S, uint32_t ebp, Regs& r) {
    auto file = [&] { return R32(ebp + 0xC); };
    X86Xmm* x = c.xmm;
    x[0] = LoadSSX(R32(kHuge));
    x[3] = LoadX(kSignMask);
    uint32_t mesh = R32(file() + 0x138);
    X86Xmm lo = Splat_ngl_parsemesh(x[0].u[0]);  // the box's lower corner, kept at S+0x40 by the game
    x[5] = lo;
    x[6] = XorPs(x[3], x[5]);
    X86Xmm hi = x[6];  // its upper corner, at S+0x80
    bool any = false;
    if (mesh == 0) return;
    do {
        const uint32_t flags = R32(mesh + 4);
        if (flags & kDone) {
            mesh = R32(mesh + 0x38);
            continue;
        }
        uint32_t count = R32(mesh + 0x10);
        if (count == 0) {
            W32(mesh + 4, flags | kDone);
            x[3] = LoadX(kSignMask);
            c.ecx = 0;
        } else {
            uint32_t k = 0, off = 0;
            do {
                const uint32_t mat = R32(mesh + 0x14) + off;
                X86Xmm row[3];
                for (int i = 0; i < 3; i++) row[i] = LoadX(mat + i * 16);
                x[1] = row[0], x[4] = row[1], x[2] = row[2];
                x[0] = Shuf(x[1], x[4], 0x44);
                x[7] = Shuf(x[0], x[2], 0x08);
                const X86Xmm col0 = x[7];  // (m00, m10, m20, m20)
                x[0] = Shuf(x[0], x[2], 0x5D);
                const X86Xmm col1 = x[0];  // (m01, m11, m21, m21)
                x[0] = LoadX(mat + 0x30);
                x[1] = Shuf(x[1], x[4], 0xEE);
                x[1] = Shuf(x[1], x[2], 0xA8);
                const X86Xmm col2 = x[1];  // (m02, m12, m22, m22)
                x[3] = XorPs(x[3], x[0]);  // -t
                x[0] = x[3];
                x[1] = Shuf(x[0], x[0], 0xAA);
                x[2] = MulPs(col2, x[1]);
                x[1] = Shuf(x[0], x[0], 0x55);
                x[3] = MulPs(col1, x[1]);
                x[1] = Shuf(x[0], x[0], 0x00);
                x[0] = MulPs(col0, x[1]);
                x[0] = AddPs(x[0], x[3]);
                x[0] = AddPs(x[0], x[2]);
                StoreX(mat, col0);
                StoreX(mat + 0x10, col1);
                StoreX(mat + 0x20, col2);
                StoreX(mat + 0x30, x[0]);
                off += 0x40;
                count = R32(mesh + 0x10);
                x[3] = LoadX(kSignMask);
                k++;
            } while (k < count);
            // the mesh's sphere grows the box
            x[0] = LoadSSX(R32(mesh + 0x30));
            const X86Xmm centre = LoadX(mesh + 0x20);
            c.ecx = centre.u[3];
            x[0] = Splat_ngl_parsemesh(x[0].u[0]);
            x[1] = centre;
            x[2] = SubPs(x[1], x[0]);
            x[2] = MinPs(x[2], x[5]);
            x[0] = AddPs(x[0], x[1]);
            x[0] = MaxPs(x[0], x[6]);
            lo = x[5] = x[2];
            hi = x[6] = x[0];
            any = true;
        }
        // the LOD list: each name resolved to a mesh, this file's first; one not found is dropped and the next
        // takes its place
        if (R32(mesh + 0x18) != 0) {
            uint32_t i = 0;
            r.ebx = mesh;
            do {
                c.eax = R32(mesh + 0x1C);
                r.edi = file();
                r.esi = i;
                c.edx = R32(c.eax + i * 8);
                const uint32_t lod = Out(c, S, r, kFindMeshPreferFile, 0x00068021, {c.edx, r.edi});
                W32(R32(mesh + 0x1C) + i * 8, lod);
                if (R32(R32(mesh + 0x1C) + i * 8) == 0) {
                    i--;
                    W32(mesh + 0x18, R32(mesh + 0x18) - 1);
                }
                c.ecx = R32(mesh + 0x18);
                i++;
            } while (i < c.ecx);
            x[3] = LoadX(kSignMask);
            x[6] = hi;
            x[5] = lo;
        }
        mesh = R32(mesh + 0x38);
    } while (mesh != 0);
    if (!any) return;

    // the sphere around the box: its centre, and the distance to a corner
    x[1] = Splat_ngl_parsemesh(R32(kHalf));
    x[0] = AddPs(x[5], x[6]);
    x[0] = MulPs(x[0], x[1]);
    const X86Xmm centre = x[0];
    x[0] = SubPs(x[0], x[5]);
    x[0] = MulPs(x[0], x[0]);
    x[1] = Shuf(x[0], x[0], 0xAA);
    x[2] = Shuf(x[0], x[0], 0x55);
    x[0].f[0] = Add_ngl_parsemesh(x[0].f[0], x[2].f[0]);
    x[0].f[0] = Add_ngl_parsemesh(x[0].f[0], x[1].f[0]);
    x[1] = LoadX(kZero4);
    X86Xmm radius;
    const float sum = x[0].f[0], zero = x[1].f[0];
    if (sum == zero || sum != sum || zero != zero) {
        radius = x[0];  // 0 (or NaN) as it is
    } else {
        // sqrt(sum) = sum * rs * (3 - sum * rs * rs) * 0.5, rs = rsqrtss (as the recompiled code computes it)
        x[2] = LoadX(kHalf4);
        X86Xmm t = x[0];
        x[1].f[0] = 1.0f / std::sqrt(sum);
        t.u[0] = x[1].u[0];
        x[1] = t;
        x[0].f[0] = Mul_ngl_parsemesh(x[0].f[0], x[1].f[0]);
        x[3] = x[0];
        x[3].f[0] = Mul_ngl_parsemesh(x[3].f[0], x[1].f[0]);
        x[1] = LoadX(kThree4);
        x[1].f[0] = Sub(x[1].f[0], x[3].f[0]);
        x[1].f[0] = Mul_ngl_parsemesh(x[1].f[0], x[0].f[0]);
        x[1].f[0] = Mul_ngl_parsemesh(x[1].f[0], x[2].f[0]);
        radius = x[1];
    }
    mesh = R32(file() + 0x138);
    if (mesh == 0) return;
    x[0] = LoadSSX(radius.u[0]);
    do {
        const uint32_t flags = R32(mesh + 4);
        if ((flags & kDone) == 0) {
            W32(mesh + 0x20, centre.u[0]);
            W32(mesh + 0x24, centre.u[1]);
            W32(mesh + 0x28, centre.u[2]);
            W32(mesh + 0x2C, centre.u[3]);
            W32(mesh + 0x30, x[0].u[0]);
            W32(mesh + 4, flags | kDone);
        }
        mesh = R32(mesh + 0x38);
    } while (mesh != 0);
}
}  // namespace

// nglParseMesh (name, file, extension; cdecl; only the file is read): the file's data (+0x124) checked ("XBXM",
// version 0x601, at least one section), relocated by delta = where it is now - where it was saved (header +0x10),
// its sections parsed and its meshes' bounds made, then the header's saved address set to where it is. al 1 when
// parsed, 0 when the header is wrong. Registers as the game leaves them: on success ecx the file, edx its data and
// eax its data with al = 1; on a wrong header eax, ecx and edx from strncmp, al 0 (eax 0 past it, and edx 0 when
// there are no sections)
void nglParseMesh(X86Context& c) {
    const uint32_t entry_esp = c.esp;
    const uint32_t ebp = entry_esp - 4;
    W32(ebp, c.ebp);
    const uint32_t S = ((ebp & ~15u) - 0x194) - 12;
    W32(S + 8, c.ebx), W32(S + 4, c.esi), W32(S, c.edi);
    c.ebp = ebp;
    auto leave = [&] {  // the pops: the saved registers as the frame holds them
        c.edi = R32(S), c.esi = R32(S + 4), c.ebx = R32(S + 8), c.ebp = R32(ebp);
        c.esp = entry_esp;
    };

    const uint32_t file = R32(ebp + 0xC);
    const uint32_t hdr = R32(file + 0x124);
    W32(file + 0x134, hdr);
    W32(file + 0x144, 0xFFFFFFFFu);
    Regs r{c.ebx, hdr, file};
    Out(c, S, r, kStrncmp, 0x00067989, {hdr, kMagic, 4});
    bool ok = c.eax == 0 && R32(hdr + 4) == 0x601;
    if (ok) {
        c.eax = R32(hdr + 8);
        c.edx = 0;
        ok = c.eax != 0;
    }
    if (!ok) {
        SetLow8(c.eax, 0);
        leave();
        return;
    }

    const uint32_t saved_at = R32(hdr + 0x10);
    const uint32_t delta = R32(file + 0x124) - saved_at;
    if (const uint32_t v = R32(hdr + 0xC)) W32(hdr + 0xC, v + delta);
    W32(file + 0x138, 0);
    W32(file + 0x13C, 0);
    W32(file + 0x140, 0);
    if (R32(hdr + 8) != 0) ParseSections(c, S, ebp, hdr, delta, r);
    ParseBounds(c, S, ebp, r);

    const uint32_t m = R32(ebp + 0xC);
    c.ecx = m;
    c.edx = R32(m + 0x124);
    W32(hdr + 0x10, c.edx);
    c.eax = (hdr & 0xFFFFFF00u) | 1;
    leave();
}
}  // namespace

DECOMP_FUNC(00067950) {
    decomp::nglParseMesh(ctx);
    decomp::ReturnCdecl(ctx);
}

// ---- from shaders.cpp ----
// The NGL shader classes' small methods: their names, their on/off switches, their draws onto the frame's draw lists,
// their vertex iterators, their shader tables, the ocean's wave tables and the debug view mode, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Each shader class (cdSimple, cdWorld, cdGun, ...) has one bit in the four switch bytes at 0x00901e8c..0x00901e8f:
// set, the class draws nothing (its AddToList returns at once). A class's name is a hashed name (0x11060 builds it
// from text into a 32-byte string). The ocean keeps four wave sets of 0xd0 bytes at 0x00901b30: +0 the base height,
// +4 a pair, then from +0x70 six tables of four waves (direction, falloff, length, amplitude, phase, speed).
namespace decomp {
namespace {

constexpr uint32_t kMakeName = 0x00011060;  // a hashed name from text (ecx the name, the text on the stack; ret 4)

// the game's stack depth for the life of the scope (its pushes before a call)
struct StackDepth {
    uint32_t saved;
    explicit StackDepth(uint32_t bytes) : saved(t_ctx->esp) { t_ctx->esp -= bytes; }
    ~StackDepth() { t_ctx->esp = saved; }
};
}  // namespace
uint32_t Shader_GetName(uint32_t out, uint32_t text);
uint32_t PushDrawNode(uint32_t node, uint32_t list, uint32_t count);
uint32_t PushOpaque(uint32_t node);
uint32_t PushTranslucent(uint32_t node);
void nglListAddNode(uint32_t node);
uint32_t VertexIter_Clone(uint32_t iter, uint32_t alloc, uint32_t base_vtable, uint32_t vtable);
uint32_t Shader_NewVertexIter(uint32_t out, uint32_t mesh, uint32_t vtable, uint32_t mesh_at = 4);
}  // namespace
DECOMP_FUNC(00069B00) {  // nglEmpty_GetName
    ctx.eax = decomp::Shader_GetName(decomp::Arg(ctx, 0), 0x007BDF78);
    ctx.esp += 4 + 4;
}

// a node (cdecl) on the list its sort key asks for
DECOMP_FUNC(00046CD0) {
    decomp::nglListAddNode(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the vertex iterators' copies: ecx the iterator; eax the copy (0 when out of memory)
DECOMP_FUNC(0001F1A0) {  // nglVertexWriter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x00832790, 0x0083273C);
    decomp::ReturnCdecl(ctx);
}
DECOMP_FUNC(00029710) {  // nglPolyVertexWriter_Clone
    ctx.eax = decomp::VertexIter_Clone(ctx.ecx, 0x00042C10, 0x0083BE58, 0x0083BE3C);
    decomp::ReturnCdecl(ctx);
}

// the classes' new vertex iterators: ecx the mesh, the iterator pointer's address on the stack (ret 4); eax that address
DECOMP_FUNC(0001F0F0) {  // nglPosMaterial_CreateVertexWriter
    ctx.eax = decomp::Shader_NewVertexIter(decomp::Arg(ctx, 0), ctx.ecx, 0x0083273C, 8);
    ctx.esp += 4 + 4;
}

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
namespace decomp {
uint32_t Map_EmptyKey(int32_t size);
uint32_t UintMap_Find(X86Context& c, uint32_t map, uint32_t key);
}  // namespace

using decomp::Arg;

// Map_EmptyKey: the size on the stack
DECOMP_FUNC(00055A60) {
    ctx.eax = decomp::Map_EmptyKey(int32_t(Arg(ctx, 0)));
    decomp::ReturnCdecl(ctx);
}

// UintMap_Find: the map and the key's address on the stack (removed by the function)
DECOMP_FUNC(000231F0) {
    ctx.eax = decomp::UintMap_Find(ctx, Arg(ctx, 0), Arg(ctx, 1));
    ctx.esp += 12;
}

// ---- from sv_cm_small3.cpp ----
// Small server, collision, script, model and sound helpers, decompiled from drafts of tools/decomp/draft.py and checked against the original with made-up cases
// (tools/decomp/tests/sv_cm_small3.h).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register: callers and callees see eax, ecx, edx, the SSE registers and the guest stack as
// the game leaves them, pushes land where the game's do, and calls are made at the game's stack depth with its
// return addresses. Each function ends with the game's own ret (or its jump into the next function, which returns
// to the caller).
namespace decomp {
namespace {

using namespace decomp::regs;

// nglVertexWriter_ClearSlot (002A8CF0)
void nglVertexWriter_ClearSlot(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    W32(c.ecx + c.eax * 4 + 0x4u, 0x0u);
    return Ret(c, 0x4);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002A8CF0) { decomp::nglVertexWriter_ClearSlot(ctx); }

// ---- from tr_text.cpp ----
// The renderer's text helpers: fonts found by name, text drawn with a shadow, button tokens in a string, the text
// cursor's tokens, a font file's integer keys and the formatted list text, decompiled.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// A font name is held as the game's short string: 31 characters and its length in the last byte (+0x1f).
namespace decomp {
namespace {

constexpr uint32_t kFtol = 0x001F0BF4;         // _ftol (the x87 top popped into eax)
constexpr uint32_t kStrncpy = 0x001EED80;      // strncpy
constexpr uint32_t kIsSpace = 0x001EEFA0;      // isspace
constexpr uint32_t kStrtol = 0x001F0ECF;       // strtol
constexpr uint32_t kVsprintf = 0x001EEA95;     // vsprintf
constexpr uint32_t kListAddText = 0x000661C0;  // nglListAddText
}  // namespace

// nglTextCursor_NextToken: the cursor (ecx: +0 where it is, +4 the text, +8 its length) moved past spaces (not past
// a newline), the word up to the next space copied to out (at most size - 1 characters) and ended; eax its length
uint32_t nglTextCursor_NextToken(uint32_t cursor, uint32_t out, uint32_t size) {
    auto in_text = [&] { return Wrap(at<uint32_t>(cursor, 0) - at<uint32_t>(cursor, 4)) < int32_t(at<uint32_t>(cursor, 8)); };
    while (in_text()) {
        const uint32_t p = at<uint32_t>(cursor, 0);
        if (!Call(kIsSpace, {uint32_t(int32_t(at<int8_t>(p, 0)))})) break;
        if (at<uint8_t>(p, 0) == '\n') break;
        at<uint32_t>(cursor, 0) = p + 1;
    }
    const uint32_t start = at<uint32_t>(cursor, 0);
    while (in_text()) {
        const uint32_t p = at<uint32_t>(cursor, 0);
        if (Call(kIsSpace, {uint32_t(int32_t(at<int8_t>(p, 0)))})) break;
        at<uint32_t>(cursor, 0) = p + 1;
    }
    int32_t n = Wrap(at<uint32_t>(cursor, 0) - start);
    const int32_t max = Wrap(size - 1);
    if (n >= max) n = max;
    Call(kStrncpy, {out, start, uint32_t(n)});
    at<uint8_t>(uint32_t(n) + out, 0) = 0;
    return uint32_t(n);
}

// nglFontParseKeyInt: the text (*cursor, edx) searched for the key (eax); found, the cursor moved past it and the
// number after it read by strtol (the cursor its end, in the given base); eax 0 when the key is not there
uint32_t nglFontParseKeyInt(uint32_t key, uint32_t cursor, uint32_t base) {
    uint32_t len = 0;
    while (at<uint8_t>(key, len)) len++;
    if (!at<uint8_t>(at<uint32_t>(cursor, 0), 0)) return 0;
    for (;;) {
        uint32_t i = 0;
        const uint32_t s = at<uint32_t>(cursor, 0);
        while (i < len) {
            const uint8_t c = at<uint8_t>(s, i);
            if (!c || c != at<uint8_t>(key, i)) break;
            i++;
        }
        if (i == len) {
            const uint32_t p = at<uint32_t>(cursor, 0) + len;
            at<uint32_t>(cursor, 0) = p;
            return Call(kStrtol, {p, cursor, base});
        }
        const uint32_t p = at<uint32_t>(cursor, 0) + 1;
        at<uint32_t>(cursor, 0) = p;
        if (!at<uint8_t>(p, 0)) return 0;
    }
}

// nglListAddTextf: the format (8th argument) printed with the arguments after it into a 1 KB buffer, then added as
// nglListAddText (font, buffer, the six arguments between)
uint32_t nglListAddTextf(uint32_t args) {
    GuestArray<uint8_t, 0x400> buf({});
    Call(kVsprintf, {buf.addr(), at<uint32_t>(args, 0x1C), args + 0x20});
    return Call(kListAddText, {at<uint32_t>(args, 0), buf.addr(), at<uint32_t>(args, 4), at<uint32_t>(args, 8),
                               at<uint32_t>(args, 0xC), at<uint32_t>(args, 0x10), at<uint32_t>(args, 0x14),
                               at<uint32_t>(args, 0x18)});
}

// nglGetTextExtent: a text's width and height in a font (+0x28 the glyphs, 0x1c bytes each from the first character
// +0x38: +8 the left, +0x10 the right, +0x18 the advance; +0x30 the line height), as _ftol'd integers to *width and
// *height when given. Glyph advances times the character scale add up at the x87's precision (unsigned); a tab is
// four spaces; a line ends with its last glyph's overhang and takes the largest width; code 1 skips a hex colour
// (strtol base 16), code 2 a scale (strtod) for both scales, code 3 two (the character and the line's), a line as
// high as its largest line scale. The cursor, both scales and the width go through the argument slots as the game
// leaves them. eax as the game's code leaves it
uint32_t nglGetTextExtent(uint32_t a, uint32_t eax_in) {
    X86Context& ctx = *t_ctx;
    const uint32_t font = at<uint32_t>(a, 0);
    uint32_t p = at<uint32_t>(a, 4);
    float line_scale = at<float>(a, 0x14), w = 0.0f, maxw = 0.0f, h = 0.0f;
    uint8_t last = 0;
    uint32_t eax = (eax_in & ~0xFFu) | at<uint8_t>(p, 0);
    auto glyph = [&](uint32_t c) { return (c - at<uint32_t>(font, 0x38)) * 0x1C + at<uint32_t>(font, 0x28); };
    auto overhang = [&] {
        const uint32_t gl = glyph(last);
        const int32_t d = Wrap(at<uint32_t>(gl, 0x10) - at<uint32_t>(gl, 0x18) + at<uint32_t>(gl, 8));
        const float t = float(d) * at<float>(a, 0x10);
        w = t + w;
        eax = gl;
    };
    auto strtod = [&](uint32_t s) {
        const uint32_t r = Call(0x001F0EFD, {s, a + 4});
        const float v = float(ctx.st[ctx.top]);
        x87_pop(ctx);
        return std::pair<float, uint32_t>(v, r);
    };
    if (at<uint8_t>(p, 0)) {
        do {
            const uint8_t c = at<uint8_t>(p, 0);
            p++;
            at<uint32_t>(a, 4) = p;
            eax = c;
            if (c == 1) {
                p++;
                at<uint32_t>(a, 4) = p;
                eax = Call(0x001F0EE6, {p, a + 4, 0x10});
                p = at<uint32_t>(a, 4) + 1;
                at<uint32_t>(a, 4) = p;
            } else if (c == 2) {
                p++;
                at<uint32_t>(a, 4) = p;
                const float v = strtod(p).first;
                at<float>(a, 0x10) = v;
                p = at<uint32_t>(a, 4) + 1;
                at<uint32_t>(a, 4) = p;
                at<float>(a, 0x14) = v;
                eax = Bits(v);
                if (v > line_scale) line_scale = v;
            } else if (c == 3) {
                p++;
                at<uint32_t>(a, 4) = p;
                at<float>(a, 0x10) = strtod(p).first;
                p = at<uint32_t>(a, 4) + 1;
                at<uint32_t>(a, 4) = p;
                const auto v2 = strtod(p);
                eax = v2.second;
                at<float>(a, 0x14) = v2.first;
                p = at<uint32_t>(a, 4) + 1;
                at<uint32_t>(a, 4) = p;
                if (v2.first > line_scale) line_scale = v2.first;
            } else if (c == 10) {
                if (last) overhang();
                if (w > maxw) maxw = w;
                const float t = float(Wrap(at<uint32_t>(font, 0x30))) * line_scale;
                h = t + h;
                line_scale = at<float>(a, 0x14);
                w = 0.0f;
                last = 0;
            } else {
                double x;
                if (c == 9) {
                    const uint32_t t = at<uint32_t>(at<uint32_t>(font, 0x28) - at<uint32_t>(font, 0x38) * 0x1C, 0x398);
                    eax = t;
                    x = X87(double(t) * double(at<float>(a, 0x10)));
                    x = X87(x * double(g(0x007BD0C8)));
                    last = 0x20;
                } else {
                    const uint32_t t = at<uint32_t>(glyph(c), 0x18);
                    eax = t;
                    x = X87(double(t) * double(at<float>(a, 0x10)));
                    last = c;
                }
                w = float(X87(x + double(w)));
            }
        } while (at<uint8_t>(p, 0));
        if (last) overhang();
    }
    if (const uint32_t out_w = at<uint32_t>(a, 8)) {
        const float v = w > maxw ? w : maxw;
        at<float>(a, 0x14) = v;
        x87_push(ctx, double(v));
        eax = Call(kFtol, {});
        at<uint32_t>(out_w, 0) = eax;
    }
    if (const uint32_t out_h = at<uint32_t>(a, 0xC)) {
        const double t = X87(double(Wrap(at<uint32_t>(font, 0x30))) * double(line_scale));
        x87_push(ctx, X87(t + double(h)));
        eax = Call(kFtol, {});
        at<uint32_t>(out_h, 0) = eax;
    }
    return eax;
}
}  // namespace

// nglTextCursor_NextToken (ecx the cursor; out, size; ret 8): eax the length
DECOMP_FUNC(00063B80) {
    ctx.eax = decomp::nglTextCursor_NextToken(ctx.ecx, decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.esp += 4 + 8;
}

// nglFontParseKeyInt (eax the key, edx the cursor; base; cdecl): eax the number, 0 when not found
DECOMP_FUNC(000654E0) {
    ctx.eax = decomp::nglFontParseKeyInt(ctx.eax, ctx.edx, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// nglListAddTextf (font, x, y, ..., format, ...; cdecl)
DECOMP_FUNC(00066490) {
    ctx.eax = decomp::nglListAddTextf(ctx.esp + 4);
    decomp::ReturnCdecl(ctx);
}

// nglGetTextExtent (font, text, width, height, char scale, scale; cdecl): eax as the game leaves it
DECOMP_FUNC(00065F00) {
    ctx.eax = decomp::nglGetTextExtent(ctx.esp + 4, ctx.eax);
    decomp::ReturnCdecl(ctx);
}

// ---- from ngl_skinning.cpp ----
// The skinning constants of a mesh section (nglSetSkinningConstants): per bone of the section, three rows of a 3x4
// matrix (the 4x4 transposed, its last row dropped) into a function-static array of 64 at 0x00903000, then sent to
// the vertex shader constants from slot + 0x60, after constant 0 = (0x007BF6D4, slot, 0x00903C70, 0x00903C74). Which
// matrix, by the instance's flags (params[0]): 4, mesh bone * instance bone * the node's world inverse; 8, mesh bone
// * instance bone; 0x10, the instance bone; else the scaled identity at 0x007BF4D0.
// Written in the game's own frame (the slots its callees see) with the registers as the game leaves them at each
// call and on return: the stand-ins and the checker see the same registers, the frame words above each call and
// xmm0-7. The packed products and sums keep the game's operand order (a NaN in both operands comes from the first).
// The game's 0x08 path runs on into a split-off part (0x00077088) in its first bone, which finishes the function.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {
namespace {

using namespace decomp::regs;

constexpr uint32_t kMatrices = 0x00903000;         // 64 bones x 3 rows of 4 floats (a function static)
constexpr uint32_t kConstructed = 0x00903C00;      // bit 1: the array constructed
constexpr uint32_t kInfoX = 0x007BF6D4;            // constant 0's x
constexpr uint32_t kInfoZ = 0x00903C70;            // constant 0's z and w
constexpr uint32_t kInfoW = 0x00903C74;
constexpr uint32_t kIdentityScale = 0x007BF4B0;    // its x scales the identity rows
constexpr uint32_t kIdentityRows = 0x007BF4D0;     // three rows of 4 floats
constexpr uint32_t kVectorConstruct = 0x00011240;  // (array, element size, count, constructor), stdcall
constexpr uint32_t kVec4Ctor = 0x0001B920;
constexpr uint32_t kGetWorldInverse = 0x00049750;  // nglNode_GetWorldInverse (ecx node, out; ret 4): eax the inverse
constexpr uint32_t kSetConstant = 0x003E7440;      // one vertex shader constant (ecx register, edx 4 floats)
constexpr uint32_t kSetConstants = 0x003E7490;     // (ecx register, edx floats, dword count; ret 4)

// the frame, from S = esp once ebx, esi and edi are pushed (entry esp - 4, 16-aligned, - 0x2A0)
constexpr uint32_t kCountPtr = 0x10;   // &section->bone_count
constexpr uint32_t kIndex = 0x14;      // the bone counter (paths 4 and 8)
constexpr uint32_t kOut = 0x18;        // the next 3 rows (paths 4 and 8)
constexpr uint32_t kMeshBones = 0x1C;  // the mesh's bones (path 0x10: the next 3 rows)
constexpr uint32_t kInfoCopy = 0x20;   // constant 0 as sent (later scratch)
constexpr uint32_t kA = 0x44;          // this bone's mesh matrix
constexpr uint32_t kB = 0x48;          // this bone's instance matrix (path 4)
constexpr uint32_t kInstanceBones = 0x4C;
constexpr uint32_t kInfo = 0x50;       // constant 0 built
constexpr uint32_t kArray = 0x70;      // the 3 rows of a bone, constructed (paths 8 and 0x10)
constexpr uint32_t kBuffer = 0x260;    // the world inverse's buffer (path 4), the copy of the instance bone (0x10)

using V = X86Xmm;

V Load4(uint32_t a) {
    V v;
    for (uint32_t i = 0; i < 4; i++) v.u[i] = R32(a + i * 4);
    return v;
}
void Store4(uint32_t a, const V& v) {
    for (uint32_t i = 0; i < 4; i++) W32(a + i * 4, v.u[i]);
}

// mulps / addps a, b: a is the destination, so a NaN in both lanes comes from a (the host compiler must not swap
// them)
V Mul_ngl_skinning(V a, const V& b) {
    __m128 x, y;
    std::memcpy(&x, &a, 16);
    std::memcpy(&y, &b, 16);
    __asm__("mulps %1, %0" : "+x"(x) : "x"(y));
    std::memcpy(&a, &x, 16);
    return a;
}
V Add_ngl_skinning(V a, const V& b) {
    __m128 x, y;
    std::memcpy(&x, &a, 16);
    std::memcpy(&y, &b, 16);
    __asm__("addps %1, %0" : "+x"(x) : "x"(y));
    std::memcpy(&a, &x, 16);
    return a;
}

// shufps a, b, imm
V Shuf_ngl_skinning(const V& a, const V& b, uint32_t imm) {
    V r;
    r.u[0] = a.u[imm & 3];
    r.u[1] = a.u[imm >> 2 & 3];
    r.u[2] = b.u[imm >> 4 & 3];
    r.u[3] = b.u[imm >> 6 & 3];
    return r;
}
V Lane(const V& v, uint32_t i) { return Shuf_ngl_skinning(v, v, i * 0x55); }

// m (rows m[0..2]) times the point p, without the translation: ((m0 * p.x + m1 * p.y) + m2 * p.z)
V Rotate(const V m[4], const V& p) {
    const V z = Mul_ngl_skinning(m[2], Lane(p, 2));
    const V y = Mul_ngl_skinning(m[1], Lane(p, 1));
    const V x = Mul_ngl_skinning(m[0], Lane(p, 0));
    return Add_ngl_skinning(Add_ngl_skinning(x, y), z);
}
// with the translation first: ((m3 + m0 * p.x) + m1 * p.y) + m2 * p.z
V Transform(const V m[4], const V& p) {
    const V z = Mul_ngl_skinning(m[2], Lane(p, 2));
    const V y = Mul_ngl_skinning(m[1], Lane(p, 1));
    const V x = Mul_ngl_skinning(m[0], Lane(p, 0));
    return Add_ngl_skinning(Add_ngl_skinning(Add_ngl_skinning(m[3], x), y), z);
}

// the 3 rows of the 3x4 transposed from 4 rows (the columns x, y and z), with the registers the game builds them in:
// lo = (r0.x r0.y r1.x r1.y), hi = (r2.x r2.y r3.x r3.y), zlo = (r0.z r0.z r1.z r1.z), zhi = (r2.z r2.z r3.z r3.z)
struct Transposed {
    V xs, ys, zs, lo, hi, zlo, zhi;
};
Transposed Transpose(const V& r0, const V& r1, const V& r2, const V& r3) {
    Transposed t;
    t.lo = Shuf_ngl_skinning(r0, r1, 0x44);
    t.hi = Shuf_ngl_skinning(r2, r3, 0x44);
    t.xs = Shuf_ngl_skinning(t.lo, t.hi, 0x88);
    t.ys = Shuf_ngl_skinning(t.lo, t.hi, 0xDD);
    t.zhi = Shuf_ngl_skinning(r2, r3, 0xAA);
    t.zlo = Shuf_ngl_skinning(r0, r1, 0xAA);
    t.zs = Shuf_ngl_skinning(t.zlo, t.zhi, 0x88);
    return t;
}

void StoreRows(uint32_t out, const Transposed& t) {
    Store4(out, t.xs);
    Store4(out + 0x10, t.ys);
    Store4(out + 0x20, t.zs);
}

// VectorConstruct(array, 0x10, 3, Vec4 ctor): the 3 rows of a bone constructed
void Construct(X86Context& c, uint32_t array, uint32_t ret) {
    Push(c, kVec4Ctor);
    Push(c, 3);
    Push(c, 0x10);
    Push(c, array);
    CallAt(c, kVectorConstruct, ret);
}

// the arguments, read from their stack slots each time the game reads them (after its callees)
uint32_t Node(const X86Context& c) { return R32(c.ebp + 0xC); }
uint32_t Section(const X86Context& c) { return R32(c.ebp + 0x10); }

// bone i's index into the mesh's and the instance's bones, times 0x40
uint32_t BoneOffset(uint32_t bones, uint32_t i) { return uint32_t(R16(bones + i * 2)) << 6; }

// flags 4: mesh bone * instance bone * the node's world inverse
void SkinWorld(X86Context& c, uint32_t S) {
    const uint32_t count_ptr = Section(c) + 8;
    c.ecx = count_ptr;
    c.eax = 0;
    W32(S + kIndex, 0);
    W32(S + kCountPtr, count_ptr);
    if (R32(count_ptr) == 0) return;
    W32(S + kOut, kMatrices);
    uint32_t i = 0;
    do {
        if (i != 0) c.esi = Node(c);
        const uint32_t bone = BoneOffset(R32(Section(c) + 0xC), i);
        const uint32_t a = bone + R32(S + kMeshBones);
        const uint32_t b = bone + R32(S + kInstanceBones);
        W32(S + kA, a);
        c.edx = S + kBuffer;
        Push(c, c.edx);
        c.ecx = c.esi;
        c.eax = b;
        W32(S + kB, b);
        CallAt(c, kGetWorldInverse, 0x00076731);
        const uint32_t inverse = c.eax;
        const V A[4] = {Load4(a), Load4(a + 0x10), Load4(a + 0x20), Load4(a + 0x30)};
        const V B[4] = {Load4(b), Load4(b + 0x10), Load4(b + 0x20), Load4(b + 0x30)};
        const V I[4] = {Load4(inverse), Load4(inverse + 0x10), Load4(inverse + 0x20), Load4(inverse + 0x30)};
        // the bone: mesh * instance, row by row
        const V r0 = Rotate(B, A[0]);
        const V r1 = Rotate(B, A[1]);
        const V r2 = Rotate(B, A[2]);
        const V r3 = Transform(B, A[3]);
        // times the world inverse
        const V w0 = Rotate(I, r0);
        const V w1 = Rotate(I, r1);
        const V w2 = Rotate(I, r2);
        const V w3 = Transform(I, r3);
        const Transposed t = Transpose(w0, w1, w2, w3);
        const uint32_t out = R32(S + kOut);
        StoreRows(out, t);
        c.ebx = B[0].u[2];
        c.esi = S + kArray + 0x30;
        c.edi = out + 0x30;
        c.edx = out + 0x30;
        c.xmm[0] = t.ys;
        c.xmm[1] = t.zhi;
        c.xmm[2] = w3;
        c.xmm[3] = t.zs;
        c.xmm[4] = w1;
        c.xmm[5] = t.hi;
        c.xmm[6] = t.xs;
        c.ecx = R32(S + kCountPtr);
        c.eax = ++i;
        W32(S + kOut, out + 0x30);
        W32(S + kIndex, i);
    } while (i < R32(c.ecx));
}

// flags 8: mesh bone * instance bone. The game runs on into a split-off part (0x00077088) in the first bone, after
// its row 0: that part does the rest of the bone (constructing the rows twice and reading the instance bone again
// after the first), its own copy of the loop over the bones, the rows sent and the return. Here the first bone up
// to there, with the registers, frame and flags the part reads; true when it ran (the function has returned).
bool SkinBones(X86Context& c, uint32_t S) {
    const uint32_t count_ptr = Section(c) + 8;
    c.ecx = R32(count_ptr);
    c.eax = count_ptr;
    W32(S + kIndex, 0);
    W32(S + kCountPtr, count_ptr);
    if (c.ecx == 0) return false;
    W32(S + kOut, kMatrices);
    const uint32_t bone = BoneOffset(R32(Section(c) + 0xC), R32(S + kIndex));
    const uint32_t a = bone + R32(S + kMeshBones);
    const uint32_t b = bone + R32(S + kInstanceBones);
    const V A0 = Load4(a);
    Store4(S + 0x20, A0);
    const V A1 = Load4(a + 0x10);
    Store4(S + 0x1B0, A1);
    W32(S + kA, a);
    Store4(S + 0x130, Load4(a + 0x20));  // A2
    const V B0 = Load4(b);
    Store4(S + 0x100, B0);
    const V B1 = Load4(b + 0x10);
    Store4(S + 0x60, B1);
    const V B2 = Load4(b + 0x20);
    Store4(S + 0x30, B2);
    // row 0, its terms as the registers hold them at the run-on
    const V z = Mul_ngl_skinning(B2, Lane(A0, 2));
    const V y = Mul_ngl_skinning(B1, Lane(A0, 1));
    const V x = Lane(A0, 0);
    const V r0 = Add_ngl_skinning(Add_ngl_skinning(Mul_ngl_skinning(B0, x), y), z);
    Store4(S + 0x150, Load4(b));       // B0 again
    W32(S + 0x170, R32(b + 0x10));     // B1.x, B1.y (the part copies z and w)
    c.eax = R32(b + 0x14);
    W32(S + 0x174, c.eax);
    c.edx = R32(b + 0x18);
    c.ecx = b + 0x10;
    c.ebx = b + 0x20;
    c.esi = b;
    c.edi = b + 0x10;
    c.xmm[0] = r0;
    c.xmm[1] = x;
    c.xmm[2] = z;
    c.xmm[3] = y;
    // the flags of 00076F72 add eax, 0x20 (eax the mesh bone)
    const uint32_t r = a + 0x20;
    c.cf = r < a;
    c.of = ((a ^ r) & (0x20u ^ r)) >> 31 & 1;
    c.zf = r == 0;
    c.sf = r >> 31 & 1;
    c.pf = X86_PARITY(r);
    Jump(c, 0x00077088);  // 00077081 runs on into 00077088
    return true;
}

// flags 0x10: the instance bone (copied to the frame, then transposed)
void SkinInstance(X86Context& c, uint32_t S) {
    const uint32_t count_ptr = Section(c) + 8;
    c.ecx = R32(count_ptr);
    c.eax = count_ptr;
    c.ebx = 0;
    W32(S + kCountPtr, count_ptr);
    if (c.ecx == 0) return;
    W32(S + kMeshBones, kMatrices);
    do {
        c.eax = R32(Section(c) + 0xC);  // the bones
        c.edx = R32(S + kInstanceBones);
        const uint32_t b = BoneOffset(c.eax, c.ebx) + c.edx;
        const V B[4] = {Load4(b), Load4(b + 0x10), Load4(b + 0x20), Load4(b + 0x30)};
        const Transposed t = Transpose(B[0], B[1], B[2], B[3]);
        c.esi = b + 0x40;
        c.edi = S + kBuffer + 0x40;
        c.ecx = S + kArray;
        c.xmm[0] = t.ys;
        c.xmm[1] = t.hi;
        c.xmm[2] = t.zs;
        c.xmm[3] = t.zhi;
        c.xmm[4] = B[1];
        c.xmm[5] = B[3];
        c.xmm[6] = t.xs;
        Construct(c, c.ecx, 0x0007756C);
        const uint32_t out = R32(S + kMeshBones);
        StoreRows(out, t);
        c.edi = out + 0x30;
        c.esi = S + kArray + 0x30;
        c.ecx = 0;
        W32(S + kMeshBones, out + 0x30);
        c.edx = R32(S + kCountPtr);
        c.eax = R32(c.edx);
        c.ebx++;
    } while (c.ebx < c.eax);
}

// no flag: the identity rows scaled by 0x007BF4B0's x, the same for every bone
void SkinIdentity(X86Context& c, uint32_t S) {
    const uint32_t count_ptr = Section(c) + 8;
    c.edx = R32(count_ptr);
    c.eax = count_ptr;
    c.ecx = 0;
    W32(S + kCountPtr, count_ptr);
    if (c.edx == 0) return;
    const V s = Lane(Load4(kIdentityScale), 0);
    const V row1 = Mul_ngl_skinning(Load4(kIdentityRows + 0x10), s);
    const V row2 = Mul_ngl_skinning(Load4(kIdentityRows + 0x20), s);
    const V row0 = Mul_ngl_skinning(Load4(kIdentityRows), s);
    Store4(S + kInfoCopy, row1);
    Store4(S + kInfoCopy + 0x10, row2);
    c.xmm[0] = s;
    c.xmm[1] = row0;
    c.xmm[2] = row2;
    c.esi = row1.u[2];
    uint32_t out = kMatrices;
    do {
        Store4(out, row0);
        Store4(out + 0x10, row1);
        Store4(out + 0x20, row2);
        c.edi = R32(S + kCountPtr);
        c.ebx = R32(c.edi);
        c.ecx++;
        out += 0x30;
    } while (c.ecx < c.ebx);
}

void nglSetSkinningConstants(X86Context& c) {
    Push(c, c.ebp);  // 00076620 push ebp
    c.ebp = c.esp;
    c.esp = (c.esp & 0xFFFFFFF0u) - 0x294u;
    const bool constructed = (R8(kConstructed) & 1) != 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    const uint32_t S = c.esp;
    if (!constructed) {
        W32(kConstructed, R32(kConstructed) | 1);
        c.esi = kMatrices;
        c.edi = 0x40;
        do {
            Construct(c, c.esi, 0x0007665F);
            c.esi += 0x30;
        } while (--c.edi != 0);
    }
    const int32_t slot = int32_t(R32(c.ebp + 8));
    const uint32_t node = Node(c);
    // constant 0
    V info;
    info.u[3] = R32(kInfoW);
    c.esi = node;
    const uint32_t mesh_bones = R32(R32(node + 0x88) + 0x14);
    c.edi = R32(node + 0x90);  // the instance's params
    const uint32_t instance_bones = R32(c.edi + 8);
    info.u[2] = R32(kInfoZ);
    info.f[1] = float(slot);
    info.u[0] = R32(kInfoX);
    Store4(S + kInfo, info);
    W32(S + kMeshBones, mesh_bones);
    W32(S + kInstanceBones, instance_bones);
    Store4(S + kInfoCopy, info);
    c.xmm[0] = info;
    c.edx = S + kInfoCopy;
    c.ecx = 0;
    c.eax = instance_bones;
    CallAt(c, kSetConstant, 0x000766CC);
    const uint32_t flags = R32(c.edi);
    c.eax = flags;
    if (flags & 4)
        SkinWorld(c, S);
    else if (flags & 8) {
        if (SkinBones(c, S)) return;
    }
    else if (flags & 0x10)
        SkinInstance(c, S);
    else
        SkinIdentity(c, S);
    // the rows sent: one constant per row
    const uint32_t rows = R32(R32(S + kCountPtr)) * 3;
    c.eax = rows;
    c.edx = kMatrices;
    if (rows == 1) {
        c.ecx = R32(c.ebp + 8) + 0x60;
        CallAt(c, kSetConstant, 0x000776C7);
    } else {
        c.ecx = rows * 4;
        Push(c, c.ecx);
        c.ecx = R32(c.ebp + 8) + 0x60;
        CallAt(c, kSetConstants, 0x000776E1);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    Ret(c);
}
}  // namespace
}  // namespace

// nglSetSkinningConstants(slot, node, section), cdecl
DECOMP_FUNC(00076620) { decomp::nglSetSkinningConstants(ctx); }

// ---- a2 round 11 ----
// agent 2, round 11: drafted by tools/decomp/draft.py and reviewed against the game's listing, written register
// for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r11.h), autotest.py and in
// play where reached.
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a2_r11(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a2_r11(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a2_r11(c, 0));
    x87_pop(c);
}

// nglAllocFogTextures (00072B10): makes sure both fog render textures (0x902E64, 0x902E68) have their surfaces: each one without a surface (field 0x24) gets its size (0x6A5C0), its allocation (0x6A560) and its setup (0x6A340); marks the fog textures used (0x902E6C)
void nglAllocFogTextures(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x902E64u);  // 00072B10 mov ecx, [0x00902E64]
    W8(0x902E6Cu, uint8_t(0x1u));  // 00072B16 mov byte ptr [0x00902E6C], 0x01
    c.eax = R32(c.ecx + 0x24u);  // 00072B1D mov eax, [ecx+0x24]
    ua = c.eax;
    Push(c, c.esi);  // 00072B22 push esi
    if (ua == 0) {  // 00072B23 jnz 0x00072B3B
        c.esi = c.ecx;  // 00072B25 mov esi, ecx
        CallAt(c, 0x0006A5C0, 0x00072B2C);  // 00072B27 call 0x0006A5C0
        Push(c, c.eax);  // 00072B2C push eax
        c.ecx = c.esi;  // 00072B2D mov ecx, esi
        CallAt(c, 0x0006A560, 0x00072B34);  // 00072B2F call 0x0006A560
        c.ecx = c.esi;  // 00072B34 mov ecx, esi
        CallAt(c, 0x0006A340, 0x00072B3B);  // 00072B36 call 0x0006A340
    }
    c.ecx = R32(0x902E68u);  // 00072B3B mov ecx, [0x00902E68]
    c.eax = R32(c.ecx + 0x24u);  // 00072B41 mov eax, [ecx+0x24]
    if (c.eax == 0) {  // 00072B46 jnz 0x00072B5F
        c.esi = c.ecx;  // 00072B48 mov esi, ecx
        CallAt(c, 0x0006A5C0, 0x00072B4F);  // 00072B4A call 0x0006A5C0
        Push(c, c.eax);  // 00072B4F push eax
        c.ecx = c.esi;  // 00072B50 mov ecx, esi
        CallAt(c, 0x0006A560, 0x00072B57);  // 00072B52 call 0x0006A560
        c.ecx = c.esi;  // 00072B57 mov ecx, esi
        c.esi = Pop(c);  // 00072B59 pop esi
        return Jump(c, 0x0006A340);  // 00072B5A jmp 0x0006A340
    }
    c.esi = Pop(c);  // 00072B5F pop esi
    return Ret(c);  // 00072B60 ret
}

// nglDrawFogPass (00073380): draws the fog pass: the fog textures made sure of, render states set only where the cached ones differ (0x902F58-0x902FB0), both fog textures bound, the fog colour from the scene's fog (0x90259C+0x3A0, scaled) packed to ARGB and a full screen quad of four vertices drawn (0x3E9710), then the saved states put back
void nglDrawFogPass(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00073380 push ebp
    c.ebp = c.esp;  // 00073381 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00073383 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x84u;  // 00073386 sub esp, 0x84
    Push(c, c.ebx);  // 0007338C push ebx
    Push(c, c.esi);  // 0007338D push esi
    Push(c, c.edi);  // 0007338E push edi
    CallAt(c, 0x00072B10, 0x00073394);  // 0007338F call 0x00072B10
    CallAt(c, 0x000728D0, 0x00073399);  // 00073394 call 0x000728D0
    c.eax = R32(0x902F80u);  // 00073399 mov eax, [0x00902F80]
    c.edi = 0u;  // 0007339E xor edi, edi
    if (c.eax != c.edi) {  // 000733A2 jz 0x000733B0
        Push(c, c.edi);  // 000733A4 push edi
        CallAt(c, 0x003E8210, 0x000733AA);  // 000733A5 call 0x003E8210
        W32(0x902F80u, c.edi);  // 000733AA mov [0x00902F80], edi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F7Cu)));  // 000733B0 mov al, byte ptr [0x00902F7C]
    ua = (c.eax & 0xFF);
    SetLow8(c.ebx, (c.eax & 0xFF));  // 000733B7 mov bl, al
    if (ua != 0) {  // 000733B9 jz 0x000733D4
        c.edx = 0u;  // 000733BB xor edx, edx
        c.ecx = 0x4035Cu;  // 000733BD mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x000733C7);  // 000733C2 call 0x003E89F0
        W32(0x3F8428u, c.edi);  // 000733C7 mov [0x003F8428], edi
        W8(0x902F7Cu, uint8_t(0x0u));  // 000733CD mov byte ptr [0x00902F7C], 0x00
    }
    if (uint32_t(R8(0x902F58u)) != 0x1u) {  // 000733DB jz 0x000733FD
        c.edx = 0x1u;  // 000733DD mov edx, 0x01
        c.ecx = 0x40300u;  // 000733E2 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x000733EC);  // 000733E7 call 0x003E89F0
        W32(0x3F8418u, 0x1u);  // 000733EC mov dword ptr [0x003F8418], 0x01
        W8(0x902F58u, uint8_t(0x1u));  // 000733F6 mov byte ptr [0x00902F58], 0x01
    }
    if (R32(0x902F60u) != c.edi) {  // 00073403 jz 0x0007341D
        c.edx = 0u;  // 00073405 xor edx, edx
        c.ecx = 0x40340u;  // 00073407 mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x00073411);  // 0007340C call 0x003E89F0
        W32(0x3F841Cu, c.edi);  // 00073411 mov [0x003F841C], edi
        W32(0x902F60u, c.edi);  // 00073417 mov [0x00902F60], edi
    }
    c.eax = R32(0x902F5Cu);  // 0007341D mov eax, [0x00902F5C]
    c.esi = 0x204u;  // 00073422 mov esi, 0x204
    if (c.eax != c.esi) {  // 00073429 jz 0x00073443
        c.edx = c.esi;  // 0007342B mov edx, esi
        c.ecx = 0x4033Cu;  // 0007342D mov ecx, 0x4033C
        CallAt(c, 0x003E89F0, 0x00073437);  // 00073432 call 0x003E89F0
        W32(0x3F8410u, c.esi);  // 00073437 mov [0x003F8410], esi
        W32(0x902F5Cu, c.esi);  // 0007343D mov [0x00902F5C], esi
    }
    if (uint32_t(R8(0x902F64u)) != 0x1u) {  // 0007344A jz 0x0007346C
        c.edx = 0x1u;  // 0007344C mov edx, 0x01
        c.ecx = 0x40304u;  // 00073451 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x0007345B);  // 00073456 call 0x003E89F0
        W32(0x3F8414u, 0x1u);  // 0007345B mov dword ptr [0x003F8414], 0x01
        W8(0x902F64u, uint8_t(0x1u));  // 00073465 mov byte ptr [0x00902F64], 0x01
    }
    c.eax = R32(0x902F78u);  // 0007346C mov eax, [0x00902F78]
    c.esi = 0x8006u;  // 00073471 mov esi, 0x8006
    if (c.eax != c.esi) {  // 00073478 jz 0x00073492
        c.edx = c.esi;  // 0007347A mov edx, esi
        c.ecx = 0x40350u;  // 0007347C mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x00073486);  // 00073481 call 0x003E89F0
        W32(0x3F8450u, c.esi);  // 00073486 mov [0x003F8450], esi
        W32(0x902F78u, c.esi);  // 0007348C mov [0x00902F78], esi
    }
    c.eax = R32(0x902F68u);  // 00073492 mov eax, [0x00902F68]
    c.esi = 0x1u;  // 00073497 mov esi, 0x01
    if (c.eax != c.esi) {  // 0007349E jz 0x000734B8
        c.edx = c.esi;  // 000734A0 mov edx, esi
        c.ecx = 0x40344u;  // 000734A2 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x000734AC);  // 000734A7 call 0x003E89F0
        W32(0x3F8420u, c.esi);  // 000734AC mov [0x003F8420], esi
        W32(0x902F68u, c.esi);  // 000734B2 mov [0x00902F68], esi
    }
    c.eax = R32(0x902F6Cu);  // 000734B8 mov eax, [0x00902F6C]
    c.esi = 0x303u;  // 000734BD mov esi, 0x303
    if (c.eax != c.esi) {  // 000734C4 jz 0x000734DE
        c.edx = c.esi;  // 000734C6 mov edx, esi
        c.ecx = 0x40348u;  // 000734C8 mov ecx, 0x40348
        CallAt(c, 0x003E89F0, 0x000734D2);  // 000734CD call 0x003E89F0
        W32(0x3F8424u, c.esi);  // 000734D2 mov [0x003F8424], esi
        W32(0x902F6Cu, c.esi);  // 000734D8 mov [0x00902F6C], esi
    }
    c.eax = R32(0x902FB0u);  // 000734DE mov eax, [0x00902FB0]
    c.esi = 0x1B02u;  // 000734E3 mov esi, 0x1B02
    if (c.eax != c.esi) {  // 000734EA jz 0x000734F8
        Push(c, c.esi);  // 000734EC push esi
        CallAt(c, 0x003E88A0, 0x000734F2);  // 000734ED call 0x003E88A0
        W32(0x902FB0u, c.esi);  // 000734F2 mov [0x00902FB0], esi
    }
    if (R32(0x902FACu) != c.edi) {  // 000734FE jz 0x0007350C
        Push(c, c.edi);  // 00073500 push edi
        CallAt(c, 0x003E80F0, 0x00073506);  // 00073501 call 0x003E80F0
        W32(0x902FACu, c.edi);  // 00073506 mov [0x00902FAC], edi
    }
    c.esi = 0x3u;  // 0007350C mov esi, 0x03
    Push(c, c.esi);  // 00073511 push esi
    Push(c, 0x1u);  // 00073512 push 0x01
    Push(c, 0x902E78u);  // 00073514 push 0x902E78
    Push(c, c.edi);  // 00073519 push edi
    CallAt(c, 0x0006A760, 0x0007351F);  // 0007351A call 0x0006A760
    c.eax = R32(0x902E70u);  // 0007351F mov eax, [0x00902E70]
    Push(c, c.esi);  // 00073524 push esi
    Push(c, 0x1u);  // 00073525 push 0x01
    Push(c, c.eax);  // 00073527 push eax
    Push(c, 0x1u);  // 00073528 push 0x01
    CallAt(c, 0x0006A760, 0x0007352F);  // 0007352A call 0x0006A760
    c.eax = R32(0x3F8320u);  // 0007352F mov eax, [0x003F8320]
    c.eax = c.eax | c.esi;  // 00073534 or eax, esi
    Push(c, 0x903C9Cu);  // 00073536 push 0x903C9C
    W32(0x3F5C68u, c.esi);  // 0007353B mov [0x003F5C68], esi
    W32(0x3F5C6Cu, c.esi);  // 00073541 mov [0x003F5C6C], esi
    W32(0x3F5CE8u, c.esi);  // 00073547 mov [0x003F5CE8], esi
    W32(0x3F8320u, c.eax);  // 0007354D mov [0x003F8320], eax
    W32(0x3F5CECu, c.esi);  // 00073552 mov [0x003F5CEC], esi
    CallAt(c, 0x000760C0, 0x0007355D);  // 00073558 call 0x000760C0
    Push(c, 0x903CB8u);  // 0007355D push 0x903CB8
    CallAt(c, 0x000760A0, 0x00073567);  // 00073562 call 0x000760A0
    { uint32_t ea = (uint32_t)(0x902E88u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00073567 fild [0x00902E88]
    c.ecx = R32(0x902E88u);  // 0007356D mov ecx, [0x00902E88]
    c.esp = c.esp + 0x28u;  // 00073573 add esp, 0x28
    if (int32_t(c.ecx) < 0) {  // 00073578 jnl 0x00073580
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a2_r11(c, 0); ST_a2_r11(c, 0) = x87_prec(c, (d + s)); }  // 0007357A fadd [0x0083EB2C]
    }
    c.edx = R32(0x902E8Cu);  // 00073580 mov edx, [0x00902E8C]
    FstpF_a2_r11(c, c.esp + 0x10u);  // 00073586 fstp [esp+0x10]
    ua = c.edx;
    { uint32_t ea = (uint32_t)(0x902E8Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0007358C fild [0x00902E8C]
    if (int32_t(ua) < 0) {  // 00073592 jnl 0x0007359A
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST_a2_r11(c, 0); ST_a2_r11(c, 0) = x87_prec(c, (d + s)); }  // 00073594 fadd [0x0083EB2C]
    }
    c.eax = R32(0x90259Cu);  // 0007359A mov eax, [0x0090259C]
    FstpF_a2_r11(c, c.esp + 0x14u);  // 0007359F fstp [esp+0x14]
    x87_push(c, double(F(0x8A3510u)));  // 000735A3 fld [0x008A3510]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 000735A9 movss xmm0, dword ptr [0x0083EB8C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST_a2_r11(c, 0); ST_a2_r11(c, 0) = x87_prec(c, (d * s)); }  // 000735B1 fmul [esp+0x10]
    { uint32_t ea = (uint32_t)(c.eax + 0x3A0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000735B5 movaps xmm1, [eax+0x3A0]
    { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 000735BC shufps xmm0, xmm0, 0x00
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a * b; } }  // 000735C0 mulps xmm1, xmm0
    FstpF_a2_r11(c, c.esp + 0x18u);  // 000735C3 fstp [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000735C7 movaps [esp+0x20], xmm1
    x87_push(c, double(F(0x8A3514u)));  // 000735CC fld [0x008A3514]
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST_a2_r11(c, 0); ST_a2_r11(c, 0) = x87_prec(c, (d * s)); }  // 000735D2 fmul [esp+0x14]
    FstpF_a2_r11(c, c.esp + 0x1Cu);  // 000735D6 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 000735DA fld [esp+0x2C]
    CallAt(c, 0x001F0BF4, 0x000735E3);  // 000735DE call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x20u)));  // 000735E3 fld [esp+0x20]
    c.esi = c.eax;  // 000735E7 mov esi, eax
    c.esi = c.esi << 8u;  // 000735E9 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x000735F1);  // 000735EC call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x24u)));  // 000735F1 fld [esp+0x24]
    c.esi = c.esi | c.eax;  // 000735F5 or esi, eax
    c.esi = c.esi << 8u;  // 000735F7 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x000735FF);  // 000735FA call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x28u)));  // 000735FF fld [esp+0x28]
    c.esi = c.esi | c.eax;  // 00073603 or esi, eax
    c.esi = c.esi << 8u;  // 00073605 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0007360D);  // 00073608 call 0x001F0BF4
    c.xmm[0] = X86Xmm{};  // 0007360D xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00073610 movss xmm1, dword ptr [esp+0x10]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 00073616 movss xmm2, dword ptr [esp+0x18]
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 0007361C movss xmm3, dword ptr [esp+0x14]
    LoadSS(c, 4, R32(c.esp + 0x1Cu));  // 00073622 movss xmm4, dword ptr [esp+0x1C]
    Push(c, c.edi);  // 00073628 push edi
    c.esi = c.esi | c.eax;  // 00073629 or esi, eax
    Push(c, c.edi);  // 0007362B push edi
    Push(c, c.edi);  // 0007362C push edi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0007362D movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00073633 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00073639 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.esi);  // 0007363F mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00073643 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00073649 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0007364F movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00073655 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0007365B movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.esi);  // 00073661 mov [esp+0x60], esi
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 00073665 movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0007366B movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00073671 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[3].u[0]);  // 00073677 movss [esp+0x70], xmm3
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0007367D movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.esi);  // 00073683 mov [esp+0x78], esi
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00073687 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[4].u[0]);  // 0007368D movss [esp+0x80], xmm4
    W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 00073696 movss [esp+0x84], xmm1
    W32(c.esp + 0x88u, c.xmm[3].u[0]);  // 0007369F movss [esp+0x88], xmm3
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 000736A8 movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.esi);  // 000736B1 mov [esp+0x90], esi
    W32(c.esp + 0x94u, c.xmm[2].u[0]);  // 000736B8 movss [esp+0x94], xmm2
    W32(c.esp + 0x98u, c.xmm[4].u[0]);  // 000736C1 movss [esp+0x98], xmm4
    W32(0x903C88u, c.edi);  // 000736CA mov [0x00903C88], edi
    W32(0x903C8Cu, c.edi);  // 000736D0 mov [0x00903C8C], edi
    W32(0x903C90u, c.edi);  // 000736D6 mov [0x00903C90], edi
    CallAt(c, 0x003E75E0, 0x000736E1);  // 000736DC call 0x003E75E0
    Push(c, 0x18u);  // 000736E1 push 0x18
    c.ecx = c.esp + 0x34u;  // 000736E3 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 000736E7 push ecx
    Push(c, 0x4u);  // 000736E8 push 0x04
    Push(c, 0x6u);  // 000736EA push 0x06
    CallAt(c, 0x003E9710, 0x000736F1);  // 000736EC call 0x003E9710
    if (uint32_t(R8(0x902F7Cu)) != (c.ebx & 0xFF)) {  // 000736F7 jz 0x00073714
        c.esi = (c.ebx & 0xFF);  // 000736F9 movzx esi, bl
        c.edx = c.esi;  // 000736FC mov edx, esi
        c.ecx = 0x4035Cu;  // 000736FE mov ecx, 0x4035C
        CallAt(c, 0x003E89F0, 0x00073708);  // 00073703 call 0x003E89F0
        W32(0x3F8428u, c.esi);  // 00073708 mov [0x003F8428], esi
        W8(0x902F7Cu, uint8_t((c.ebx & 0xFF)));  // 0007370E mov byte ptr [0x00902F7C], bl
    }
    c.eax = R32(0x902F80u);  // 00073714 mov eax, [0x00902F80]
    c.esi = 0x1u;  // 00073719 mov esi, 0x01
    if (c.eax != c.esi) {  // 00073720 jz 0x0007372E
        Push(c, c.esi);  // 00073722 push esi
        CallAt(c, 0x003E8210, 0x00073728);  // 00073723 call 0x003E8210
        W32(0x902F80u, c.esi);  // 00073728 mov [0x00902F80], esi
    }
    c.edi = Pop(c);  // 0007372E pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 0007372F or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 00073732 pop esi
    W32(0x902FF0u, 0x9u);  // 00073733 mov dword ptr [0x00902FF0], 0x09
    W32(0x902FF4u, c.eax);  // 0007373D mov [0x00902FF4], eax
    W32(0x902FF8u, c.eax);  // 00073742 mov [0x00902FF8], eax
    c.ebx = Pop(c);  // 00073747 pop ebx
    c.esp = c.ebp;  // 00073748 mov esp, ebp
    c.ebp = Pop(c);  // 0007374A pop ebp
    return Ret(c);  // 0007374B ret
}

// nglRestoreRenderStates (00075D90): (ecx state block): puts every cached render state of the block back on the device (blend, alpha, depth, cull, fill, stencil and colour writes) and clears the cached stream and shader slots
void nglRestoreRenderStates(X86Context& c) {
    Push(c, c.esi);  // 00075D90 push esi
    c.esi = c.ecx;  // 00075D91 mov esi, ecx
    c.eax = R32(c.esi + 0xA8u);  // 00075D93 mov eax, [esi+0xA8]
    Push(c, c.edi);  // 00075D99 push edi
    Push(c, c.eax);  // 00075D9A push eax
    CallAt(c, 0x003E88A0, 0x00075DA0);  // 00075D9B call 0x003E88A0
    c.ecx = R32(c.esi + 0xA4u);  // 00075DA0 mov ecx, [esi+0xA4]
    Push(c, c.ecx);  // 00075DA6 push ecx
    CallAt(c, 0x003E80F0, 0x00075DAC);  // 00075DA7 call 0x003E80F0
    c.edi = uint32_t(R8(c.esi + 0xC9u));  // 00075DAC movzx edi, byte ptr [esi+0xC9]
    c.edx = c.edi;  // 00075DB3 mov edx, edi
    c.ecx = 0x40310u;  // 00075DB5 mov ecx, 0x40310
    CallAt(c, 0x003E89F0, 0x00075DBF);  // 00075DBA call 0x003E89F0
    W32(0x3F842Cu, c.edi);  // 00075DBF mov [0x003F842C], edi
    c.edi = uint32_t(R8(c.esi + 0x50u));  // 00075DC5 movzx edi, byte ptr [esi+0x50]
    c.edx = c.edi;  // 00075DC9 mov edx, edi
    c.ecx = 0x40300u;  // 00075DCB mov ecx, 0x40300
    CallAt(c, 0x003E89F0, 0x00075DD5);  // 00075DD0 call 0x003E89F0
    W32(0x3F8418u, c.edi);  // 00075DD5 mov [0x003F8418], edi
    c.edi = uint32_t(R8(c.esi + 0x5Cu));  // 00075DDB movzx edi, byte ptr [esi+0x5C]
    c.edx = c.edi;  // 00075DDF mov edx, edi
    c.ecx = 0x40304u;  // 00075DE1 mov ecx, 0x40304
    CallAt(c, 0x003E89F0, 0x00075DEB);  // 00075DE6 call 0x003E89F0
    W32(0x3F8414u, c.edi);  // 00075DEB mov [0x003F8414], edi
    c.edx = uint32_t(R8(c.esi));  // 00075DF1 movzx edx, byte ptr [esi]
    Push(c, c.edx);  // 00075DF4 push edx
    CallAt(c, 0x003E82B0, 0x00075DFA);  // 00075DF5 call 0x003E82B0
    c.eax = R32(c.esi + 0x4Cu);  // 00075DFA mov eax, [esi+0x4C]
    Push(c, c.eax);  // 00075DFD push eax
    CallAt(c, 0x003E8800, 0x00075E03);  // 00075DFE call 0x003E8800
    c.edi = R32(c.esi + 0xA0u);  // 00075E03 mov edi, [esi+0xA0]
    c.edx = c.edi;  // 00075E09 mov edx, edi
    c.ecx = 0x40358u;  // 00075E0B mov ecx, 0x40358
    CallAt(c, 0x003E89F0, 0x00075E15);  // 00075E10 call 0x003E89F0
    c.ecx = R32(0x3F8320u);  // 00075E15 mov ecx, [0x003F8320]
    W32(0x3F8434u, c.edi);  // 00075E1B mov [0x003F8434], edi
    c.eax = uint32_t(R8(c.esi + 0x8Bu));  // 00075E21 movzx eax, byte ptr [esi+0x8B]
    c.ecx = c.ecx | 0x2000u;  // 00075E28 or ecx, 0x2000
    W32(0x3F8320u, c.ecx);  // 00075E2E mov [0x003F8320], ecx
    W32(0x3F8498u, c.eax);  // 00075E34 mov [0x003F8498], eax
    c.ecx = uint32_t(R8(c.esi + 0xC8u));  // 00075E39 movzx ecx, byte ptr [esi+0xC8]
    Push(c, c.ecx);  // 00075E40 push ecx
    CallAt(c, 0x003E8010, 0x00075E46);  // 00075E41 call 0x003E8010
    c.edx = R32(c.esi + 0xB0u);  // 00075E46 mov edx, [esi+0xB0]
    Push(c, c.edx);  // 00075E4C push edx
    CallAt(c, 0x003E88F0, 0x00075E52);  // 00075E4D call 0x003E88F0
    c.eax = R32(c.esi + 0x68u);  // 00075E52 mov eax, [esi+0x68]
    Push(c, c.eax);  // 00075E55 push eax
    CallAt(c, 0x003E8840, 0x00075E5B);  // 00075E56 call 0x003E8840
    c.ecx = uint32_t(R8(c.esi + 0xB4u));  // 00075E5B movzx ecx, byte ptr [esi+0xB4]
    Push(c, c.ecx);  // 00075E62 push ecx
    CallAt(c, 0x003E8530, 0x00075E68);  // 00075E63 call 0x003E8530
    c.edi = R32(c.esi + 0x84u);  // 00075E68 mov edi, [esi+0x84]
    c.edx = c.edi;  // 00075E6E mov edx, edi
    c.ecx = 0x40384u;  // 00075E70 mov ecx, 0x40384
    CallAt(c, 0x003E89F0, 0x00075E7A);  // 00075E75 call 0x003E89F0
    W32(0x3F845Cu, c.edi);  // 00075E7A mov [0x003F845C], edi
    c.edi = R32(c.esi + 0x80u);  // 00075E80 mov edi, [esi+0x80]
    c.edx = c.edi;  // 00075E86 mov edx, edi
    c.ecx = 0x40388u;  // 00075E88 mov ecx, 0x40388
    CallAt(c, 0x003E89F0, 0x00075E92);  // 00075E8D call 0x003E89F0
    W32(0x3F8460u, c.edi);  // 00075E92 mov [0x003F8460], edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 00075E98 or eax, 0xFFFFFFFF
    W32(c.esi + 0xECu, c.eax);  // 00075E9B mov [esi+0xEC], eax
    W32(c.esi + 0xF0u, c.eax);  // 00075EA1 mov [esi+0xF0], eax
    W32(c.esi + 0xE8u, 0x9u);  // 00075EA7 mov dword ptr [esi+0xE8], 0x09
    c.eax = 0u;  // 00075EB1 xor eax, eax
    c.edi = Pop(c);  // 00075EB3 pop edi
    W32(0x903C08u, c.eax);  // 00075EB4 mov [0x00903C08], eax
    W32(0x903C0Cu, c.eax);  // 00075EB9 mov [0x00903C0C], eax
    W32(0x903C10u, c.eax);  // 00075EBE mov [0x00903C10], eax
    c.esi = Pop(c);  // 00075EC3 pop esi
    return Ret(c);  // 00075EC4 ret
}

// nglInitShaderConstants (00076470): loads the fixed vertex shader constants: the constant mode (0x11) and four constant vectors 1-4 made of the engine's float constants (0x3E7440)
void nglInitShaderConstants(X86Context& c) {
    Push(c, c.ebp);  // 00076470 push ebp
    c.ebp = c.esp;  // 00076471 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00076473 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00076476 sub esp, 0x10
    Push(c, 0x11u);  // 00076479 push 0x11
    CallAt(c, 0x003E7050, 0x00076480);  // 0007647B call 0x003E7050
    LoadSS(c, 0, R32(0x83EBA8u));  // 00076480 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00076488 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0007648E movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00076496 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0007649C movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000764A4 movss [esp+0x04], xmm0
    c.xmm[0] = X86Xmm{};  // 000764AA xorps xmm0, xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 000764AD movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000764B2 movaps xmm0, [esp]
    c.edx = c.esp;  // 000764B6 lea edx, [esp]
    c.ecx = 0x1u;  // 000764B9 mov ecx, 0x01
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000764BE movaps [esp], xmm0
    CallAt(c, 0x003E7440, 0x000764C7);  // 000764C2 call 0x003E7440
    LoadSS(c, 0, R32(0x83F118u));  // 000764C7 movss xmm0, dword ptr [0x0083F118]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 000764CF movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EDACu));  // 000764D5 movss xmm0, dword ptr [0x0083EDAC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000764DD movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 000764E3 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000764EB movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x83ED00u));  // 000764F1 movss xmm0, dword ptr [0x0083ED00]
    W32(c.esp, c.xmm[0].u[0]);  // 000764F9 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000764FE movaps xmm0, [esp]
    c.edx = c.esp;  // 00076502 lea edx, [esp]
    c.ecx = 0x2u;  // 00076505 mov ecx, 0x02
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0007650A movaps [esp], xmm0
    CallAt(c, 0x003E7440, 0x00076513);  // 0007650E call 0x003E7440
    LoadSS(c, 0, R32(0x7BF6D0u));  // 00076513 movss xmm0, dword ptr [0x007BF6D0]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0007651B movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x7BF6CCu));  // 00076521 movss xmm0, dword ptr [0x007BF6CC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00076529 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EB28u));  // 0007652F movss xmm0, dword ptr [0x0083EB28]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00076537 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0007653D movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp, c.xmm[0].u[0]);  // 00076545 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0007654A movaps xmm0, [esp]
    c.edx = c.esp;  // 0007654E lea edx, [esp]
    c.ecx = 0x3u;  // 00076551 mov ecx, 0x03
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00076556 movaps [esp], xmm0
    CallAt(c, 0x003E7440, 0x0007655F);  // 0007655A call 0x003E7440
    LoadSS(c, 0, R32(0x7BF6C8u));  // 0007655F movss xmm0, dword ptr [0x007BF6C8]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00076567 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83ED98u));  // 0007656D movss xmm0, dword ptr [0x0083ED98]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00076575 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x7BF6C4u));  // 0007657B movss xmm0, dword ptr [0x007BF6C4]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00076583 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00076589 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp, c.xmm[0].u[0]);  // 00076591 movss [esp], xmm0
    { uint32_t ea = (uint32_t)(c.esp); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00076596 movaps xmm0, [esp]
    c.edx = c.esp;  // 0007659A lea edx, [esp]
    c.ecx = 0x4u;  // 0007659D mov ecx, 0x04
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000765A2 movaps [esp], xmm0
    CallAt(c, 0x003E7440, 0x000765AB);  // 000765A6 call 0x003E7440
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x8u)));  // 000765AB mov al, byte ptr [ebp+0x08]
    if ((c.eax & 0xFF) != 0) {  // 000765B0 jz 0x000765B7
        CallAt(c, 0x00076360, 0x000765B7);  // 000765B2 call 0x00076360
    }
    c.esp = c.ebp;  // 000765B7 mov esp, ebp
    c.ebp = Pop(c);  // 000765B9 pop ebp
    return Ret(c);  // 000765BA ret
}

// nglSetTransformConstants (000776F0): (state, matrix): the world matrix times the scene's view projection (0x90259C+0x100, 0x49750) with the depth range fixed up, loaded as the eight transform constants at register 0x60 (0x3E7490)
void nglSetTransformConstants(X86Context& c) {
    Push(c, c.ebp);  // 000776F0 push ebp
    c.ebp = c.esp;  // 000776F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000776F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xACu;  // 000776F6 sub esp, 0xAC
    LoadSS(c, 0, R32(c.ebp + 0x18u));  // 000776FC movss xmm0, dword ptr [ebp+0x18]
    LoadSS(c, 1, R32(c.ebp + 0x1Cu));  // 00077701 movss xmm1, dword ptr [ebp+0x1C]
    LoadSS(c, 2, R32(c.ebp + 0x14u));  // 00077706 movss xmm2, dword ptr [ebp+0x14]
    LoadSS(c, 3, R32(0x83EB20u));  // 0007770B movss xmm3, dword ptr [0x0083EB20]
    c.ecx = R32(c.ebp + 0xCu);  // 00077713 mov ecx, [ebp+0x0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00077716 subss xmm1, xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0007771A movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.ebp + 0x10u));  // 00077720 movss xmm1, dword ptr [ebp+0x10]
    Push(c, c.esi);  // 00077725 push esi
    c.esi = R32(0x90259Cu);  // 00077726 mov esi, [0x0090259C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0007772C subss xmm2, xmm1
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[2].f[0];  // 00077730 divss xmm3, xmm2
    c.eax = c.esp + 0x70u;  // 00077734 lea eax, [esp+0x70]
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 00077738 movss [esp+0x18], xmm3
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0007773E movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00077744 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0007774A movaps xmm0, [esp+0x10]
    Push(c, c.eax);  // 0007774F push eax
    { uint32_t ea = (uint32_t)(c.esp + 0x54u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00077750 movaps [esp+0x54], xmm0
    c.esi = c.esi + 0x100u;  // 00077755 add esi, 0x100
    CallAt(c, 0x00049750, 0x00077760);  // 0007775B call 0x00049750
    { uint32_t ea = (uint32_t)(c.esi); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00077760 movaps xmm0, [esi]
    c.ecx = c.eax;  // 00077763 mov ecx, eax
    c.edx = R32(c.ecx);  // 00077765 mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 00077767 mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 0007776B mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0007776E mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 00077772 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00077775 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 00077778 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 0007777C mov [esp+0x2C], ecx
    c.edx = c.eax + 0x10u;  // 00077780 lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 00077783 mov ecx, [edx]
    W32(c.esp + 0x40u, c.ecx);  // 00077785 mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00077789 mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0007778C mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00077790 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00077793 mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 00077796 mov [esp+0x48], ecx
    c.ecx = c.eax + 0x20u;  // 0007779A lea ecx, [eax+0x20]
    W32(c.esp + 0x4Cu, c.edx);  // 0007779D mov [esp+0x4C], edx
    c.edx = R32(c.ecx);  // 000777A1 mov edx, [ecx]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[3] = kernel::G<X86Xmm>(ea); }  // 000777A3 movaps xmm3, [esp+0x40]
    W32(c.esp + 0x10u, c.edx);  // 000777A8 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 000777AC mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 000777AF mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 000777B3 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000777B6 mov ecx, [ecx+0x0C]
    c.xmm[1] = c.xmm[0];  // 000777B9 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 000777BC shufps xmm1, xmm0, 0xAA
    c.eax = c.eax + 0x30u;  // 000777C0 add eax, 0x30
    W32(c.esp + 0x18u, c.edx);  // 000777C3 mov [esp+0x18], edx
    c.edx = R32(c.eax);  // 000777C7 mov edx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 000777C9 mov [esp+0x1C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000777CD mov ecx, [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 000777D0 movaps xmm2, [esp+0x10]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = a * b; } }  // 000777D5 mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000777D8 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[1]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[1]; c.xmm[1].u[3] = b.u[1]; }  // 000777DB shufps xmm1, xmm0, 0x55
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = a * b; } }  // 000777DF mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 000777E2 movaps xmm1, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 000777E5 shufps xmm1, xmm0, 0x00
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000777E9 movaps xmm0, [esp+0x20]
    W32(c.esp + 0x30u, c.edx);  // 000777EE mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 000777F2 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 000777F5 mov eax, [eax+0x0C]
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a * b; } }  // 000777F8 mulps xmm0, xmm1
    W32(c.esp + 0x34u, c.ecx);  // 000777FB mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 000777FF mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 00077803 mov [esp+0x3C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00077807 movaps xmm1, [esp+0x30]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = a + b; } }  // 0007780C addps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0007780F movaps xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x7BF4B0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 00077812 movaps xmm1, [0x007BF4B0]
    { X86Xmm v = c.xmm[3]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 00077819 addps xmm0, xmm3
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a + b; } }  // 0007781C addps xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 0007781F movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 00077822 shufps xmm2, xmm1, 0x0A
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 00077826 shufps xmm0, xmm2, 0x84
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 0007782A movaps [esp+0x60], xmm0
    Push(c, 0x8u);  // 0007782F push 0x08
    c.ecx = R32(c.ebp + 0x8u);  // 00077831 mov ecx, [ebp+0x08]
    c.ecx = c.ecx + 0x60u;  // 00077834 add ecx, 0x60
    c.edx = c.esp + 0x54u;  // 00077837 lea edx, [esp+0x54]
    CallAt(c, 0x003E7490, 0x00077840);  // 0007783B call 0x003E7490
    c.esi = Pop(c);  // 00077840 pop esi
    c.esp = c.ebp;  // 00077841 mov esp, ebp
    c.ebp = Pop(c);  // 00077843 pop ebp
    return Ret(c);  // 00077844 ret
}

// nglSetVertexStreams (00078790): (buffer, stride, offset index): binds a vertex buffer as stream 0 when it, its stride or its offset differ from the cached ones (0x903C88-0x903C90)
void nglSetVertexStreams(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00078790 sub esp, 0x0C
    Push(c, c.ebx);  // 00078793 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 00078794 mov ebx, [esp+0x14]
    Push(c, c.esi);  // 00078798 push esi
    Push(c, c.edi);  // 00078799 push edi
    c.edi = R32(c.esp + 0x20u);  // 0007879A mov edi, [esp+0x20]
    c.esi = c.edi;  // 0007879E mov esi, edi
    c.esi = uint32_t(int32_t(c.esi) * int32_t(R32(c.esp + 0x24u)));  // 000787A0 imul esi, [esp+0x24]
    c.ecx = c.ebx;  // 000787A5 mov ecx, ebx
    CallAt(c, 0x00066A10, 0x000787AC);  // 000787A7 call 0x00066A10
    if (c.eax != R32(0x903C88u)) goto loc_000787C4;  // 000787B2 jnz 0x000787C4
    if (c.edi != R32(0x903C8Cu)) goto loc_000787C4;  // 000787BA jnz 0x000787C4
    if (c.esi == R32(0x903C90u)) goto loc_00078802;  // 000787C2 jz 0x00078802
loc_000787C4:
    c.ecx = c.ebx;  // 000787C4 mov ecx, ebx
    CallAt(c, 0x00066A10, 0x000787CB);  // 000787C6 call 0x00066A10
    c.ecx = R32(0x903C0Cu);  // 000787CB mov ecx, [0x00903C0C]
    W32(c.esp + 0xCu, c.eax);  // 000787D1 mov [esp+0x0C], eax
    c.eax = c.esp + 0xCu;  // 000787D5 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 000787D9 push eax
    Push(c, 0x1u);  // 000787DA push 0x01
    Push(c, c.ecx);  // 000787DC push ecx
    W32(c.esp + 0x1Cu, c.edi);  // 000787DD mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.esi);  // 000787E1 mov [esp+0x20], esi
    CallAt(c, 0x003E75E0, 0x000787EA);  // 000787E5 call 0x003E75E0
    c.ecx = c.ebx;  // 000787EA mov ecx, ebx
    CallAt(c, 0x00066A10, 0x000787F1);  // 000787EC call 0x00066A10
    W32(0x903C88u, c.eax);  // 000787F1 mov [0x00903C88], eax
    W32(0x903C8Cu, c.edi);  // 000787F6 mov [0x00903C8C], edi
    W32(0x903C90u, c.esi);  // 000787FC mov [0x00903C90], esi
loc_00078802:
    c.edi = Pop(c);  // 00078802 pop edi
    c.esi = Pop(c);  // 00078803 pop esi
    c.ebx = Pop(c);  // 00078804 pop ebx
    c.esp = c.esp + 0xCu;  // 00078805 add esp, 0x0C
    return Ret(c);  // 00078808 ret
}

// nglDumpCamera (000795C0): (camera): prints the camera's three axes, origin and field of view to the dump file (0x903D5C) through nglDumpPrintf
void nglDumpCamera(X86Context& c) {
    Push(c, c.ebp);  // 000795C0 push ebp
    c.ebp = c.esp;  // 000795C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000795C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 000795C6 sub esp, 0x3C
    c.eax = R32(0x903D5Cu);  // 000795C9 mov eax, [0x00903D5C]
    Push(c, c.esi);  // 000795CE push esi
    Push(c, 0x7C0800u);  // 000795CF push 0x7C0800
    Push(c, c.eax);  // 000795D4 push eax
    CallAt(c, 0x0007B810, 0x000795DA);  // 000795D5 call 0x0007B810
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 000795DA fld [0x0083ED20]
    c.esi = R32(c.ebp + 0x8u);  // 000795E0 mov esi, [ebp+0x08]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 000795E3 fstp [esp]
    c.ecx = c.esi;  // 000795E6 mov ecx, esi
    c.edx = R32(c.ecx);  // 000795E8 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000795EA mov eax, [ecx+0x04]
    W32(c.esp + 0x18u, c.edx);  // 000795ED mov [esp+0x18], edx
    c.edx = R32(c.ecx + 0x8u);  // 000795F1 mov edx, [ecx+0x08]
    W32(c.esp + 0x1Cu, c.eax);  // 000795F4 mov [esp+0x1C], eax
    c.eax = R32(c.ecx + 0xCu);  // 000795F8 mov eax, [ecx+0x0C]
    W32(c.esp + 0x20u, c.edx);  // 000795FB mov [esp+0x20], edx
    x87_push(c, double(F(c.esp + 0x20u)));  // 000795FF fld [esp+0x20]
    c.edx = R32(c.ecx);  // 00079603 mov edx, [ecx]
    W32(c.esp + 0x24u, c.eax);  // 00079605 mov [esp+0x24], eax
    c.eax = R32(c.ecx + 0x4u);  // 00079609 mov eax, [ecx+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0007960C mov [esp+0x28], edx
    c.edx = R32(c.ecx + 0x8u);  // 00079610 mov edx, [ecx+0x08]
    W32(c.esp + 0x2Cu, c.eax);  // 00079613 mov [esp+0x2C], eax
    c.eax = R32(c.ecx + 0xCu);  // 00079617 mov eax, [ecx+0x0C]
    c.esp = c.esp - 0x18u;  // 0007961A sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 0007961D fstp [esp+0x10]
    W32(c.esp + 0x48u, c.edx);  // 00079621 mov [esp+0x48], edx
    c.edx = R32(c.ecx);  // 00079625 mov edx, [ecx]
    x87_push(c, double(F(c.esp + 0x44u)));  // 00079627 fld [esp+0x44]
    W32(c.esp + 0x4Cu, c.eax);  // 0007962B mov [esp+0x4C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 0007962F fstp [esp+0x08]
    c.eax = R32(c.ecx + 0x4u);  // 00079633 mov eax, [ecx+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00079636 mov [esp+0x50], edx
    x87_push(c, double(F(c.esp + 0x50u)));  // 0007963A fld [esp+0x50]
    c.edx = R32(c.ecx + 0x8u);  // 0007963E mov edx, [ecx+0x08]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 00079641 fstp [esp]
    W32(c.esp + 0x54u, c.eax);  // 00079644 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0xCu);  // 00079648 mov eax, [ecx+0x0C]
    c.ecx = R32(0x903D5Cu);  // 0007964B mov ecx, [0x00903D5C]
    Push(c, 0x7C07ECu);  // 00079651 push 0x7C07EC
    Push(c, c.ecx);  // 00079656 push ecx
    W32(c.esp + 0x60u, c.edx);  // 00079657 mov [esp+0x60], edx
    W32(c.esp + 0x64u, c.eax);  // 0007965B mov [esp+0x64], eax
    CallAt(c, 0x0007B810, 0x00079664);  // 0007965F call 0x0007B810
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 00079664 fld [0x0083ED20]
    c.eax = c.esi + 0x10u;  // 0007966A lea eax, [esi+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 0007966D fstp [esp+0x20]
    c.edx = c.eax;  // 00079671 mov edx, eax
    c.ecx = R32(c.edx);  // 00079673 mov ecx, [edx]
    W32(c.esp + 0x58u, c.ecx);  // 00079675 mov [esp+0x58], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00079679 mov ecx, [edx+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 0007967C mov [esp+0x5C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00079680 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00079683 mov edx, [edx+0x0C]
    W32(c.esp + 0x60u, c.ecx);  // 00079686 mov [esp+0x60], ecx
    x87_push(c, double(F(c.esp + 0x60u)));  // 0007968A fld [esp+0x60]
    W32(c.esp + 0x64u, c.edx);  // 0007968E mov [esp+0x64], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 00079692 fstp [esp+0x18]
    c.ecx = c.eax;  // 00079696 mov ecx, eax
    c.edx = R32(c.ecx);  // 00079698 mov edx, [ecx]
    W32(c.esp + 0x48u, c.edx);  // 0007969A mov [esp+0x48], edx
    c.edx = R32(c.ecx + 0x4u);  // 0007969E mov edx, [ecx+0x04]
    c.esp = c.esp + 0x8u;  // 000796A1 add esp, 0x08
    W32(c.esp + 0x44u, c.edx);  // 000796A4 mov [esp+0x44], edx
    x87_push(c, double(F(c.esp + 0x44u)));  // 000796A8 fld [esp+0x44]
    c.edx = R32(c.ecx + 0x8u);  // 000796AC mov edx, [ecx+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 000796AF fstp [esp+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000796B3 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 000796B6 mov [esp+0x48], edx
    c.edx = R32(c.eax);  // 000796BA mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 000796BC mov [esp+0x30], edx
    x87_push(c, double(F(c.esp + 0x30u)));  // 000796C0 fld [esp+0x30]
    c.edx = R32(c.eax + 0x8u);  // 000796C4 mov edx, [eax+0x08]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 000796C7 fstp [esp]
    W32(c.esp + 0x4Cu, c.ecx);  // 000796CA mov [esp+0x4C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 000796CE mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0xCu);  // 000796D1 mov eax, [eax+0x0C]
    W32(c.esp + 0x34u, c.ecx);  // 000796D4 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 000796D8 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 000796DC mov [esp+0x3C], eax
    Push(c, 0x7C07D8u);  // 000796E0 push 0x7C07D8
    c.ecx = R32(0x903D5Cu);  // 000796E5 mov ecx, [0x00903D5C]
    Push(c, c.ecx);  // 000796EB push ecx
    CallAt(c, 0x0007B810, 0x000796F1);  // 000796EC call 0x0007B810
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 000796F1 fld [0x0083ED20]
    c.eax = c.esi + 0x20u;  // 000796F7 lea eax, [esi+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 000796FA fstp [esp+0x20]
    c.edx = c.eax;  // 000796FE mov edx, eax
    c.ecx = R32(c.edx);  // 00079700 mov ecx, [edx]
    W32(c.esp + 0x58u, c.ecx);  // 00079702 mov [esp+0x58], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00079706 mov ecx, [edx+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 00079709 mov [esp+0x5C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0007970D mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00079710 mov edx, [edx+0x0C]
    W32(c.esp + 0x60u, c.ecx);  // 00079713 mov [esp+0x60], ecx
    x87_push(c, double(F(c.esp + 0x60u)));  // 00079717 fld [esp+0x60]
    W32(c.esp + 0x64u, c.edx);  // 0007971B mov [esp+0x64], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 0007971F fstp [esp+0x18]
    c.ecx = c.eax;  // 00079723 mov ecx, eax
    c.edx = R32(c.ecx);  // 00079725 mov edx, [ecx]
    W32(c.esp + 0x48u, c.edx);  // 00079727 mov [esp+0x48], edx
    c.edx = R32(c.ecx + 0x4u);  // 0007972B mov edx, [ecx+0x04]
    c.esp = c.esp + 0x8u;  // 0007972E add esp, 0x08
    W32(c.esp + 0x44u, c.edx);  // 00079731 mov [esp+0x44], edx
    x87_push(c, double(F(c.esp + 0x44u)));  // 00079735 fld [esp+0x44]
    c.edx = R32(c.ecx + 0x8u);  // 00079739 mov edx, [ecx+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 0007973C fstp [esp+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00079740 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 00079743 mov [esp+0x48], edx
    c.edx = R32(c.eax);  // 00079747 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00079749 mov [esp+0x4C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0007974D mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00079750 mov [esp+0x30], edx
    x87_push(c, double(F(c.esp + 0x30u)));  // 00079754 fld [esp+0x30]
    c.edx = R32(c.eax + 0x8u);  // 00079758 mov edx, [eax+0x08]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 0007975B fstp [esp]
    c.eax = R32(c.eax + 0xCu);  // 0007975E mov eax, [eax+0x0C]
    W32(c.esp + 0x34u, c.ecx);  // 00079761 mov [esp+0x34], ecx
    c.ecx = R32(0x903D5Cu);  // 00079765 mov ecx, [0x00903D5C]
    Push(c, 0x7C07C4u);  // 0007976B push 0x7C07C4
    Push(c, c.ecx);  // 00079770 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00079771 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00079775 mov [esp+0x44], eax
    CallAt(c, 0x0007B810, 0x0007977E);  // 00079779 call 0x0007B810
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 0007977E fld [0x0083EB10]
    c.edx = R32(0x903D5Cu);  // 00079784 mov edx, [0x00903D5C]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 0007978A fstp [esp+0x20]
    x87_push(c, double(F(c.esi + 0x38u)));  // 0007978E fld [esi+0x38]
    c.esp = c.esp + 0x8u;  // 00079791 add esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 00079794 fstp [esp+0x10]
    x87_push(c, double(F(c.esi + 0x34u)));  // 00079798 fld [esi+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 0007979B fstp [esp+0x08]
    x87_push(c, double(F(c.esi + 0x30u)));  // 0007979F fld [esi+0x30]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r11(c, 0); x87_pop(c); }  // 000797A2 fstp [esp]
    Push(c, 0x7C07B0u);  // 000797A5 push 0x7C07B0
    Push(c, c.edx);  // 000797AA push edx
    CallAt(c, 0x0007B810, 0x000797B0);  // 000797AB call 0x0007B810
    c.eax = R32(0x903D5Cu);  // 000797B0 mov eax, [0x00903D5C]
    Push(c, 0x7C07A4u);  // 000797B5 push 0x7C07A4
    Push(c, c.eax);  // 000797BA push eax
    CallAt(c, 0x0007B810, 0x000797C0);  // 000797BB call 0x0007B810
    c.esp = c.esp + 0x30u;  // 000797C0 add esp, 0x30
    c.esi = Pop(c);  // 000797C3 pop esi
    c.esp = c.ebp;  // 000797C4 mov esp, ebp
    c.ebp = Pop(c);  // 000797C6 pop ebp
    return Ret(c);  // 000797C7 ret
}

// nglCreateSysFont (00079F60): copies the built-in system font image (0x8A56E0, 0x155D6 bytes) into an aligned buffer and loads it as the "sysfont" texture (0x635A0)
void nglCreateSysFont(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 00079F60 sub esp, 0x20
    Push(c, c.ebx);  // 00079F63 push ebx
    Push(c, c.esi);  // 00079F64 push esi
    Push(c, c.edi);  // 00079F65 push edi
    Push(c, 0x30000u);  // 00079F66 push 0x30000
    Push(c, 0x80u);  // 00079F6B push 0x80
    Push(c, 0x155D6u);  // 00079F70 push 0x155D6
    CallAt(c, 0x00093950, 0x00079F7A);  // 00079F75 call 0x00093950
    c.ebx = c.eax;  // 00079F7A mov ebx, eax
    c.ecx = 0x5575u;  // 00079F7C mov ecx, 0x5575
    c.esi = 0x8A56E0u;  // 00079F81 mov esi, 0x8A56E0
    c.edi = c.ebx;  // 00079F86 mov edi, ebx
    x86_rep_movs(c, kernel::g_base, 4);  // 00079F88 rep movsd
    c.esp = c.esp + 0xCu;  // 00079F8A add esp, 0x0C
    Push(c, 0x7BD144u);  // 00079F8D push 0x7BD144
    c.ecx = c.esp + 0x10u;  // 00079F92 lea ecx, [esp+0x10]
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = kernel::G<uint16_t>(c.esi); c.esi += d; c.edi += d; }  // 00079F96 movsw
    CallAt(c, 0x00011060, 0x00079F9D);  // 00079F98 call 0x00011060
    Push(c, 0x155D6u);  // 00079F9D push 0x155D6
    Push(c, c.ebx);  // 00079FA2 push ebx
    c.eax = c.esp + 0x14u;  // 00079FA3 lea eax, [esp+0x14]
    Push(c, 0x0u);  // 00079FA7 push 0x00
    Push(c, c.eax);  // 00079FA9 push eax
    CallAt(c, 0x000635A0, 0x00079FAF);  // 00079FAA call 0x000635A0
    c.esp = c.esp + 0x10u;  // 00079FAF add esp, 0x10
    c.edi = Pop(c);  // 00079FB2 pop edi
    c.esi = Pop(c);  // 00079FB3 pop esi
    c.ebx = Pop(c);  // 00079FB4 pop ebx
    c.esp = c.esp + 0x20u;  // 00079FB5 add esp, 0x20
    return Ret(c);  // 00079FB8 ret
}

// nglIndexBuffer_Free (0007A3D0): (ecx index buffer): frees its data (Mem_AlignedFree) and clears the pointer
void nglIndexBuffer_Free(X86Context& c) {
    Push(c, c.esi);  // 0007A3D0 push esi
    c.esi = c.ecx;  // 0007A3D1 mov esi, ecx
    c.eax = R32(c.esi);  // 0007A3D3 mov eax, [esi]
    Push(c, c.eax);  // 0007A3D5 push eax
    CallAt(c, 0x000939B0, 0x0007A3DB);  // 0007A3D6 call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0007A3DB add esp, 0x04
    W32(c.esi, 0x0u);  // 0007A3DE mov dword ptr [esi], 0x00
    c.esi = Pop(c);  // 0007A3E4 pop esi
    return Ret(c);  // 0007A3E5 ret
}

// nglFreePalette (0007B130): (palette): releases its device palette (0x3E8000), waits for the GPU (0x6A6C0), frees its data unless it is not owned (byte 8), its header and the palette itself
void nglFreePalette(X86Context& c) {
    Push(c, c.esi);  // 0007B130 push esi
    c.esi = R32(c.esp + 0x8u);  // 0007B131 mov esi, [esp+0x08]
    if (c.esi != 0) {  // 0007B137 jz 0x0007B178
        c.eax = R32(c.esi + 0xCu);  // 0007B139 mov eax, [esi+0x0C]
        Push(c, c.eax);  // 0007B13C push eax
        CallAt(c, 0x003E8000, 0x0007B142);  // 0007B13D call 0x003E8000
        CallAt(c, 0x0006A6C0, 0x0007B147);  // 0007B142 call 0x0006A6C0
        SetLow8(c.eax, uint32_t(R8(c.esi + 0x8u)));  // 0007B147 mov al, byte ptr [esi+0x08]
        if ((c.eax & 0xFF) == 0) {  // 0007B14C jnz 0x0007B15F
            c.ecx = R32(c.esi);  // 0007B14E mov ecx, [esi]
            Push(c, c.ecx);  // 0007B150 push ecx
            CallAt(c, 0x000939B0, 0x0007B156);  // 0007B151 call 0x000939B0
            c.esp = c.esp + 0x4u;  // 0007B156 add esp, 0x04
            W32(c.esi, 0x0u);  // 0007B159 mov dword ptr [esi], 0x00
        }
        c.edx = R32(c.esi + 0xCu);  // 0007B15F mov edx, [esi+0x0C]
        Push(c, c.edx);  // 0007B162 push edx
        CallAt(c, 0x000939B0, 0x0007B168);  // 0007B163 call 0x000939B0
        Push(c, c.esi);  // 0007B168 push esi
        W32(c.esi + 0xCu, 0x0u);  // 0007B169 mov dword ptr [esi+0x0C], 0x00
        CallAt(c, 0x000939B0, 0x0007B175);  // 0007B170 call 0x000939B0
        c.esp = c.esp + 0x8u;  // 0007B175 add esp, 0x08
    }
    c.esi = Pop(c);  // 0007B178 pop esi
    return Ret(c);  // 0007B179 ret
}

// nglLockPalette (0007B180): (ecx palette): locks its device palette (0x3EBBC0) and keeps the pointer in the palette
void nglLockPalette(X86Context& c) {
    Push(c, c.esi);  // 0007B180 push esi
    c.esi = c.ecx;  // 0007B181 mov esi, ecx
    c.eax = R32(c.esi + 0xCu);  // 0007B183 mov eax, [esi+0x0C]
    Push(c, 0x0u);  // 0007B186 push 0x00
    Push(c, c.eax);  // 0007B188 push eax
    CallAt(c, 0x003EBBC0, 0x0007B18E);  // 0007B189 call 0x003EBBC0
    W32(c.esi, c.eax);  // 0007B18E mov [esi], eax
    c.esi = Pop(c);  // 0007B190 pop esi
    return Ret(c);  // 0007B191 ret
}

// nglCreateDDSPalette (0007B250): (header, -, out): creates a palette of the DDS header's colour count (0x7AF70) and stores it in out
void nglCreateDDSPalette(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0007B250 mov ecx, [esp+0x04]
    c.eax = R32(c.esp + 0xCu);  // 0007B254 mov eax, [esp+0x0C]
    c.edx = uint32_t(R16(c.ecx + 0xCu));  // 0007B258 movzx edx, word ptr [ecx+0x0C]
    Push(c, c.eax);  // 0007B25C push eax
    Push(c, c.edx);  // 0007B25D push edx
    Push(c, 0x0u);  // 0007B25E push 0x00
    CallAt(c, 0x0007AF70, 0x0007B265);  // 0007B260 call 0x0007AF70
    c.ecx = R32(c.esp + 0x14u);  // 0007B265 mov ecx, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 0007B269 add esp, 0x0C
    W32(c.ecx, c.eax);  // 0007B26C mov [ecx], eax
    return Ret(c);  // 0007B26E ret
}

// nglGetFreeMemory (000939F0): the free physical memory (GlobalMemoryStatus, 0x1E7C35)
void nglGetFreeMemory(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 000939F0 sub esp, 0x20
    c.eax = c.esp;  // 000939F3 lea eax, [esp]
    Push(c, c.eax);  // 000939F6 push eax
    CallAt(c, 0x001E7C35, 0x000939FC);  // 000939F7 call 0x001E7C35
    c.eax = R32(c.esp + 0xCu);  // 000939FC mov eax, [esp+0x0C]
    c.esp = c.esp + 0x20u;  // 00093A00 add esp, 0x20
    return Ret(c);  // 00093A03 ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(00072B10) { decomp::nglAllocFogTextures(ctx); }
DECOMP_FUNC(00073380) { decomp::nglDrawFogPass(ctx); }
DECOMP_FUNC(00075D90) { decomp::nglRestoreRenderStates(ctx); }
DECOMP_FUNC(00076470) { decomp::nglInitShaderConstants(ctx); }
DECOMP_FUNC(000776F0) { decomp::nglSetTransformConstants(ctx); }
DECOMP_FUNC(00078790) { decomp::nglSetVertexStreams(ctx); }
DECOMP_FUNC(000795C0) { decomp::nglDumpCamera(ctx); }
DECOMP_FUNC(00079F60) { decomp::nglCreateSysFont(ctx); }
DECOMP_FUNC(0007A3D0) { decomp::nglIndexBuffer_Free(ctx); }
DECOMP_FUNC(0007B130) { decomp::nglFreePalette(ctx); }
DECOMP_FUNC(0007B180) { decomp::nglLockPalette(ctx); }
DECOMP_FUNC(0007B250) { decomp::nglCreateDDSPalette(ctx); }
DECOMP_FUNC(000939F0) { decomp::nglGetFreeMemory(ctx); }

// ---- a1 round 9 ----
// Agent 1, round 9: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// nglMeshBuilder_AddPosSection (0001F120): a position-only section (stride 12) added to the mesh being built: a material made through the allocator hook and nglMeshBuilder_AddSection called
void nglMeshBuilder_AddPosSection(X86Context& c) {
    Push(c, c.esi);  // 0001F120 push esi
    Push(c, 0x0u);  // 0001F121 push 0x00
    Push(c, 0x4u);  // 0001F123 push 0x04
    Push(c, 0x8u);  // 0001F125 push 0x08
    CallAt(c, R32(0x902928u), 0x0001F12D);  // 0001F127 call [0x00902928]
    c.esi = c.eax;  // 0001F12D mov esi, eax
    c.esp = c.esp + 0xCu;  // 0001F12F add esp, 0x0C
    if (c.esi != 0) {  // 0001F134 jz 0x0001F13C
        W32(c.esi, 0x832760u);  // 0001F136 mov dword ptr [esi], 0x832760
    }
    c.eax = R32(c.esp + 0x18u);  // 0001F13C mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x14u);  // 0001F140 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0001F144 mov edx, [esp+0x10]
    Push(c, 0xCu);  // 0001F148 push 0x0C
    Push(c, c.eax);  // 0001F14A push eax
    c.eax = R32(c.esp + 0x14u);  // 0001F14B mov eax, [esp+0x14]
    Push(c, c.ecx);  // 0001F14F push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0001F150 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 0001F154 push edx
    Push(c, c.eax);  // 0001F155 push eax
    Push(c, c.ecx);  // 0001F156 push ecx
    Push(c, c.esi);  // 0001F157 push esi
    CallAt(c, 0x00066F40, 0x0001F15D);  // 0001F158 call 0x00066F40
    c.esp = c.esp + 0x1Cu;  // 0001F15D add esp, 0x1C
    c.eax = c.esi;  // 0001F160 mov eax, esi
    c.esi = Pop(c);  // 0001F162 pop esi
    return Ret(c);  // 0001F163 ret
}

// nglDrawSingleQuadFrame (0005EA10): a frame of one textured quad: a frame begun, the scene reset, the front buffer drawn as a full-screen quad and the frame ended
void nglDrawSingleQuadFrame(X86Context& c) {
    c.esp = c.esp - 0x64u;  // 0005EA10 sub esp, 0x64
    CallAt(c, 0x00064690, 0x0005EA18);  // 0005EA13 call 0x00064690
    c.eax = R32(0x90259Cu);  // 0005EA18 mov eax, [0x0090259C]
    W32(c.eax + 0x360u, 0x0u);  // 0005EA1D mov dword ptr [eax+0x360], 0x00
    c.ecx = R32(0x90259Cu);  // 0005EA27 mov ecx, [0x0090259C]
    W8(c.ecx + 0x385u, uint8_t(0x0u));  // 0005EA2D mov byte ptr [ecx+0x385], 0x00
    c.edx = R32(0x90259Cu);  // 0005EA34 mov edx, [0x0090259C]
    c.eax = c.esp;  // 0005EA3A lea eax, [esp]
    Push(c, c.eax);  // 0005EA3D push eax
    W8(c.edx + 0x384u, uint8_t(0x0u));  // 0005EA3E mov byte ptr [edx+0x384], 0x00
    CallAt(c, 0x0005DDB0, 0x0005EA4A);  // 0005EA45 call 0x0005DDB0
    CallAt(c, 0x0006AAB0, 0x0005EA4F);  // 0005EA4A call 0x0006AAB0
    Push(c, c.eax);  // 0005EA4F push eax
    c.ecx = c.esp + 0x8u;  // 0005EA50 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0005EA54 push ecx
    CallAt(c, 0x0005DE20, 0x0005EA5A);  // 0005EA55 call 0x0005DE20
    CallAt(c, 0x00064650, 0x0005EA5F);  // 0005EA5A call 0x00064650
    c.esp = c.esp + 0x8u;  // 0005EA5F add esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0005EA62 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0005EA66 movss [esp], xmm0
    CallAt(c, 0x00064640, 0x0005EA70);  // 0005EA6B call 0x00064640
    Push(c, c.ecx);  // 0005EA70 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0005EA71 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0005EA75 movss [esp], xmm0
    Push(c, 0x0u);  // 0005EA7A push 0x00
    c.edx = c.esp + 0xCu;  // 0005EA7C lea edx, [esp+0x0C]
    Push(c, 0x0u);  // 0005EA80 push 0x00
    Push(c, c.edx);  // 0005EA82 push edx
    CallAt(c, 0x0005DED0, 0x0005EA88);  // 0005EA83 call 0x0005DED0
    c.eax = c.esp + 0x14u;  // 0005EA88 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0005EA8C push eax
    CallAt(c, 0x0005E270, 0x0005EA92);  // 0005EA8D call 0x0005E270
    CallAt(c, 0x00064EC0, 0x0005EA97);  // 0005EA92 call 0x00064EC0
    c.esp = c.esp + 0x7Cu;  // 0005EA97 add esp, 0x7C
    return Ret(c);  // 0005EA9A ret
}

// nglInitScene (00062DF0): a scene set up: cleared with defaults, or copied from the current or the parent scene, its node mask list allocated and its lists emptied
void nglInitScene(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00062DF0 push ecx
    c.eax = R32(0x90259Cu);  // 00062DF1 mov eax, [0x0090259C]
    Push(c, c.ebx);  // 00062DF6 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00062DF7 mov ebx, [esp+0x0C]
    Push(c, c.ebp);  // 00062DFB push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00062DFC mov ebp, [esp+0x14]
    Push(c, c.esi);  // 00062E00 push esi
    c.esi = 0u;  // 00062E01 xor esi, esi
    ua = c.ebp; ub = c.esi;
    Push(c, c.edi);  // 00062E05 push edi
    W32(c.esp + 0x10u, c.eax);  // 00062E06 mov [esp+0x10], eax
    W32(0x90259Cu, c.ebx);  // 00062E0A mov [0x0090259C], ebx
    if (ua == ub) {  // 00062E10 jnz 0x00062E24
        c.eax = 0u;  // 00062E12 xor eax, eax
        c.ecx = 0xF8u;  // 00062E14 mov ecx, 0xF8
        c.edi = c.ebx;  // 00062E19 mov edi, ebx
        x86_rep_stos(c, kernel::g_base, 4);  // 00062E1B rep stosd
        CallAt(c, 0x00062A70, 0x00062E22);  // 00062E1D call 0x00062A70
        goto loc_00062E43;  // 00062E22 jmp 0x00062E43
    }
    if (c.ebp == 0x1u) {  // 00062E27 jnz 0x00062E2D
        c.esi = c.eax;  // 00062E29 mov esi, eax
        goto loc_00062E38;  // 00062E2B jmp 0x00062E38
    }
    if (c.ebp != 0x2u) goto loc_00062E43;  // 00062E30 jnz 0x00062E43
    c.esi = R32(0x9025A0u);  // 00062E32 mov esi, [0x009025A0]
loc_00062E38:
    c.edi = c.ebx;  // 00062E38 mov edi, ebx
    c.ecx = 0xF8u;  // 00062E3A mov ecx, 0xF8
    x86_rep_movs(c, kernel::g_base, 4);  // 00062E3F rep movsd
    c.esi = 0u;  // 00062E41 xor esi, esi
loc_00062E43:
    c.eax = R32(0x9025A8u);  // 00062E43 mov eax, [0x009025A8]
    c.ecx = R32(0x902900u);  // 00062E48 mov ecx, [0x00902900]
    c.eax = c.eax + 0x7u;  // 00062E4E add eax, 0x07
    c.eax = c.eax & 0xFFFFFFF8u;  // 00062E51 and eax, 0xFFFFFFF8
    ua = c.ebp; ub = 0x1u;
    c.edx = c.eax + c.ecx * 4 + 0x8u;  // 00062E57 lea edx, [eax+ecx*4+0x08]
    W32(0x9025A8u, c.edx);  // 00062E5B mov [0x009025A8], edx
    W32(c.eax, c.esi);  // 00062E61 mov [eax], esi
    W32(c.eax + 0x4u, c.esi);  // 00062E63 mov [eax+0x04], esi
    W32(c.ebx + 0x3D8u, c.eax);  // 00062E66 mov [ebx+0x3D8], eax
    if (ua == ub) {  // 00062E6C jnz 0x00062E74
        c.eax = R32(c.esp + 0x10u);  // 00062E6E mov eax, [esp+0x10]
        goto loc_00062E7E;  // 00062E72 jmp 0x00062E7E
    }
    if (c.ebp != 0x2u) goto loc_00062EA7;  // 00062E77 jnz 0x00062EA7
    c.eax = R32(0x9025A0u);  // 00062E79 mov eax, [0x009025A0]
loc_00062E7E:
    c.ecx = R32(0x902900u);  // 00062E7E mov ecx, [0x00902900]
    c.esi = R32(c.eax + 0x3D8u);  // 00062E84 mov esi, [eax+0x3D8]
    c.edi = R32(c.ebx + 0x3D8u);  // 00062E8A mov edi, [ebx+0x3D8]
    c.ecx = c.ecx * 4 + 0x8u;  // 00062E90 lea ecx, [ecx*4+0x08]
    c.edx = c.ecx;  // 00062E97 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 00062E99 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 00062E9C rep movsd
    c.ecx = c.edx;  // 00062E9E mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 00062EA0 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00062EA3 rep movsb
    c.esi = 0u;  // 00062EA5 xor esi, esi
loc_00062EA7:
    c.eax = R32(c.esp + 0x10u);  // 00062EA7 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 00062EAB pop edi
    W32(c.ebx + 0x2D4u, c.esi);  // 00062EAC mov [ebx+0x2D4], esi
    W32(c.ebx + 0x2D8u, c.esi);  // 00062EB2 mov [ebx+0x2D8], esi
    W32(c.ebx + 0x2DCu, c.esi);  // 00062EB8 mov [ebx+0x2DC], esi
    W32(c.ebx, c.esi);  // 00062EBE mov [ebx], esi
    W32(c.ebx + 0x2E0u, c.esi);  // 00062EC0 mov [ebx+0x2E0], esi
    W32(c.ebx + 0x2E4u, c.esi);  // 00062EC6 mov [ebx+0x2E4], esi
    W32(c.ebx + 0x2E8u, c.esi);  // 00062ECC mov [ebx+0x2E8], esi
    W32(c.ebx + 0x2ECu, c.esi);  // 00062ED2 mov [ebx+0x2EC], esi
    W32(c.ebx + 0x2F0u, c.esi);  // 00062ED8 mov [ebx+0x2F0], esi
    W32(c.ebx + 0x2F4u, c.esi);  // 00062EDE mov [ebx+0x2F4], esi
    W32(c.ebx + 0x304u, c.esi);  // 00062EE4 mov [ebx+0x304], esi
    W32(c.ebx + 0x308u, c.esi);  // 00062EEA mov [ebx+0x308], esi
    W32(c.ebx + 0x30Cu, c.esi);  // 00062EF0 mov [ebx+0x30C], esi
    W32(c.ebx + 0x310u, c.esi);  // 00062EF6 mov [ebx+0x310], esi
    c.esi = Pop(c);  // 00062EFC pop esi
    c.ebp = Pop(c);  // 00062EFD pop ebp
    W32(c.ebx + 0x2D0u, c.eax);  // 00062EFE mov [ebx+0x2D0], eax
    c.ebx = Pop(c);  // 00062F04 pop ebx
    c.ecx = Pop(c);  // 00062F05 pop ecx
    return Ret(c);  // 00062F06 ret
}

// nglSaveScreenshot (000634D0): a screenshot saved: the front buffer written to the given TGA file, or to the next numbered screenshot file
void nglSaveScreenshot(X86Context& c) {
    Push(c, c.esi);  // 000634D0 push esi
    CallAt(c, 0x0006AAB0, 0x000634D6);  // 000634D1 call 0x0006AAB0
    c.esi = c.eax;  // 000634D6 mov esi, eax
    c.eax = R32(c.esp + 0x8u);  // 000634D8 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 000634DE jz 0x000634EC
        Push(c, c.eax);  // 000634E0 push eax
        Push(c, c.esi);  // 000634E1 push esi
        CallAt(c, 0x0006AFE0, 0x000634E7);  // 000634E2 call 0x0006AFE0
        c.esp = c.esp + 0x8u;  // 000634E7 add esp, 0x08
        c.esi = Pop(c);  // 000634EA pop esi
        return Ret(c);  // 000634EB ret
    }
    c.eax = R32(0x902748u);  // 000634EC mov eax, [0x00902748]
    c.ecx = c.eax;  // 000634F1 mov ecx, eax
    Push(c, c.ecx);  // 000634F3 push ecx
    c.eax = c.eax + 1u;  // 000634F4 inc eax
    Push(c, 0x7BC90Cu);  // 000634F5 push 0x7BC90C
    Push(c, 0x902708u);  // 000634FA push 0x902708
    W32(0x902748u, c.eax);  // 000634FF mov [0x00902748], eax
    CallAt(c, 0x001EE901, 0x00063509);  // 00063504 call 0x001EE901
    Push(c, 0x902708u);  // 00063509 push 0x902708
    Push(c, c.esi);  // 0006350E push esi
    CallAt(c, 0x0006AFE0, 0x00063514);  // 0006350F call 0x0006AFE0
    c.esp = c.esp + 0x14u;  // 00063514 add esp, 0x14
    c.esi = Pop(c);  // 00063517 pop esi
    return Ret(c);  // 00063518 ret
}

// nglInitTextureManager (00063A70): the texture manager set up: its two texture skip lists made, the white texture's header copied and the white texture created and loaded
void nglInitTextureManager(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x20u;  // 00063A70 sub esp, 0x20
    Push(c, c.ebx);  // 00063A73 push ebx
    Push(c, c.ebp);  // 00063A74 push ebp
    Push(c, c.esi);  // 00063A75 push esi
    Push(c, c.edi);  // 00063A76 push edi
    c.ebx = 0u;  // 00063A77 xor ebx, ebx
    Push(c, c.ebx);  // 00063A79 push ebx
    Push(c, 0x4u);  // 00063A7A push 0x04
    Push(c, 0x14u);  // 00063A7C push 0x14
    W8(0x9025F8u, uint8_t((c.ebx & 0xFF)));  // 00063A7E mov byte ptr [0x009025F8], bl
    CallAt(c, 0x00093950, 0x00063A89);  // 00063A84 call 0x00093950
    c.esi = c.eax;  // 00063A89 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00063A8B add esp, 0x0C
    ua = c.esi; ub = c.ebx;
    c.edi = 0x7u;  // 00063A90 mov edi, 0x07
    if (ua != ub) {  // 00063A95 jz 0x00063AB3
        W32(c.esi, 0x7BC940u);  // 00063A97 mov dword ptr [esi], 0x7BC940
        CallAt(c, 0x001EFCC0, 0x00063AA2);  // 00063A9D call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 00063AA2 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.edi);  // 00063AA5 mov [esi+0x08], edi
        W32(c.esi + 0xCu, c.ebx);  // 00063AA8 mov [esi+0x0C], ebx
        W32(0x9025F0u, c.esi);  // 00063AAB mov [0x009025F0], esi
        goto loc_00063AB9;  // 00063AB1 jmp 0x00063AB9
    }
    W32(0x9025F0u, c.ebx);  // 00063AB3 mov [0x009025F0], ebx
loc_00063AB9:
    Push(c, c.ebx);  // 00063AB9 push ebx
    Push(c, 0x4u);  // 00063ABA push 0x04
    Push(c, 0x14u);  // 00063ABC push 0x14
    CallAt(c, 0x00093950, 0x00063AC3);  // 00063ABE call 0x00093950
    c.esi = c.eax;  // 00063AC3 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00063AC5 add esp, 0x0C
    if (c.esi != c.ebx) {  // 00063ACA jz 0x00063AE8
        W32(c.esi, 0x7BC98Cu);  // 00063ACC mov dword ptr [esi], 0x7BC98C
        CallAt(c, 0x001EFCC0, 0x00063AD7);  // 00063AD2 call 0x001EFCC0
        W32(c.esi + 0x4u, c.eax);  // 00063AD7 mov [esi+0x04], eax
        W32(c.esi + 0x8u, c.edi);  // 00063ADA mov [esi+0x08], edi
        W32(c.esi + 0xCu, c.ebx);  // 00063ADD mov [esi+0x0C], ebx
        W32(0x903D10u, c.esi);  // 00063AE0 mov [0x00903D10], esi
        goto loc_00063AEE;  // 00063AE6 jmp 0x00063AEE
    }
    W32(0x903D10u, c.ebx);  // 00063AE8 mov [0x00903D10], ebx
loc_00063AEE:
    Push(c, 0x30000u);  // 00063AEE push 0x30000
    Push(c, 0x80u);  // 00063AF3 push 0x80
    Push(c, 0xB38u);  // 00063AF8 push 0xB38
    CallAt(c, 0x00093950, 0x00063B02);  // 00063AFD call 0x00093950
    c.ebp = c.eax;  // 00063B02 mov ebp, eax
    c.esp = c.esp + 0xCu;  // 00063B04 add esp, 0x0C
    c.ecx = 0x2CEu;  // 00063B07 mov ecx, 0x2CE
    c.esi = 0x8A1E40u;  // 00063B0C mov esi, 0x8A1E40
    c.edi = c.ebp;  // 00063B11 mov edi, ebp
    x86_rep_movs(c, kernel::g_base, 4);  // 00063B13 rep movsd
    Push(c, 0x7BC9D8u);  // 00063B15 push 0x7BC9D8
    c.ecx = c.esp + 0x14u;  // 00063B1A lea ecx, [esp+0x14]
    CallAt(c, 0x00011060, 0x00063B23);  // 00063B1E call 0x00011060
    Push(c, 0xB38u);  // 00063B23 push 0xB38
    Push(c, c.ebp);  // 00063B28 push ebp
    c.eax = c.esp + 0x18u;  // 00063B29 lea eax, [esp+0x18]
    Push(c, c.ebx);  // 00063B2D push ebx
    Push(c, c.eax);  // 00063B2E push eax
    CallAt(c, 0x000635A0, 0x00063B34);  // 00063B2F call 0x000635A0
    W32(0x9026F8u, c.eax);  // 00063B34 mov [0x009026F8], eax
    c.ecx = R32(c.eax + 0x28u);  // 00063B39 mov ecx, [eax+0x28]
    c.ecx = c.ecx | 0x2u;  // 00063B3C or ecx, 0x02
    c.esp = c.esp + 0x10u;  // 00063B3F add esp, 0x10
    W32(c.eax + 0x28u, c.ecx);  // 00063B42 mov [eax+0x28], ecx
    CallAt(c, 0x000633E0, 0x00063B4A);  // 00063B45 call 0x000633E0
    c.edi = Pop(c);  // 00063B4A pop edi
    c.esi = Pop(c);  // 00063B4B pop esi
    c.ebp = Pop(c);  // 00063B4C pop ebp
    c.ebx = Pop(c);  // 00063B4D pop ebx
    c.esp = c.esp + 0x20u;  // 00063B4E add esp, 0x20
    return Ret(c);  // 00063B51 ret
}

// nglSkipList_RemoveTexture (00063C40): a texture taken out of the texture skip list: the node found by its 32-byte key level by level, unlinked at each level and freed, the list's level lowered
void nglSkipList_RemoveTexture(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x58u;  // 00063C40 sub esp, 0x58
    c.eax = R32(c.ecx + 0x8u);  // 00063C43 mov eax, [ecx+0x08]
    ua = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 00063C48 mov [esp+0x10], ecx
    if (ua == 0) {  // 00063C4C jnz 0x00063C56
        SetLow8(c.eax, 0u);  // 00063C4E xor al, al
        c.esp = c.esp + 0x58u;  // 00063C50 add esp, 0x58
        return Ret(c, 0x4);  // 00063C53 ret 0x04
    }
    Push(c, c.ebx);  // 00063C56 push ebx
    c.ebx = R32(c.esp + 0x60u);  // 00063C57 mov ebx, [esp+0x60]
    Push(c, c.edi);  // 00063C5B push edi
    c.edi = R32(c.ecx + 0xCu);  // 00063C5C mov edi, [ecx+0x0C]
    c.edx = c.eax;  // 00063C5F mov edx, eax
    c.eax = c.edi * 4;  // 00063C61 lea eax, [edi*4]
    Push(c, c.ebp);  // 00063C68 push ebp
    c.ebx = c.ebx + 0x54u;  // 00063C69 add ebx, 0x54
    W32(c.esp + 0x14u, c.edx);  // 00063C6C mov [esp+0x14], edx
    W32(c.esp + 0xCu, c.edi);  // 00063C70 mov [esp+0x0C], edi
    W32(c.esp + 0x18u, c.edi);  // 00063C74 mov [esp+0x18], edi
    W32(c.esp + 0x10u, c.eax);  // 00063C78 mov [esp+0x10], eax
    Push(c, c.esi);  // 00063C7C push esi
    c.ecx = c.ecx;  // 00063C7D lea ecx, [ecx]
loc_00063C80:
    c.esi = R32(c.eax + c.edx * 1 + 0x4u);  // 00063C80 mov esi, [eax+edx*1+0x04]
    if (c.esi == 0) goto loc_00063CCF;  // 00063C86 jz 0x00063CCF
loc_00063C88:
    c.ecx = R32(c.esi);  // 00063C88 mov ecx, [esi]
    c.ecx = c.ecx + 0x54u;  // 00063C8A add ecx, 0x54
    c.edi = c.ecx;  // 00063C8D mov edi, ecx
    c.eax = 0u;  // 00063C8F xor eax, eax
    c.edx = c.ebx;  // 00063C91 mov edx, ebx
    c.edi = c.edi - c.ebx;  // 00063C93 sub edi, ebx
loc_00063C95:
    c.ebp = R32(c.edi + c.edx * 1);  // 00063C95 mov ebp, [edi+edx*1]
    if (c.ebp == R32(c.edx)) {  // 00063C9A jnz 0x00063CA7
        c.eax = c.eax + 1u;  // 00063C9C inc eax
        c.edx = c.edx + 0x4u;  // 00063C9D add edx, 0x04
        if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00063C95;  // 00063CA3 jl 0x00063C95
        goto loc_00063CCB;  // 00063CA5 jmp 0x00063CCB
    }
    c.edx = R32(c.ebx + c.eax * 4);  // 00063CA7 mov edx, [ebx+eax*4]
    c.ecx = R32(c.ecx + c.eax * 4);  // 00063CAA mov ecx, [ecx+eax*4]
    c.edx = (c.edx < c.ecx) ? 0xFFFFFFFFu : 0u;  // 00063CAF sbb edx, edx
    c.edx = c.edx & 0x2u;  // 00063CB1 and edx, 0x02
    c.edx = c.edx - 1u;  // 00063CB4 dec edx
    ua = c.edx;
    W32(c.esp + 0x24u, c.edx);  // 00063CB5 mov [esp+0x24], edx
    if (int32_t(ua) >= 0) goto loc_00063CCB;  // 00063CB9 jns 0x00063CCB
    c.eax = R32(c.esp + 0x14u);  // 00063CBB mov eax, [esp+0x14]
    W32(c.esp + 0x18u, c.esi);  // 00063CBF mov [esp+0x18], esi
    c.esi = R32(c.eax + c.esi * 1 + 0x4u);  // 00063CC3 mov esi, [eax+esi*1+0x04]
    if (c.esi != 0) goto loc_00063C88;  // 00063CC9 jnz 0x00063C88
loc_00063CCB:
    c.edi = R32(c.esp + 0x10u);  // 00063CCB mov edi, [esp+0x10]
loc_00063CCF:
    c.eax = R32(c.esp + 0x14u);  // 00063CCF mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x1Cu);  // 00063CD3 mov ecx, [esp+0x1C]
    c.edx = R32(c.esp + 0x18u);  // 00063CD7 mov edx, [esp+0x18]
    c.ecx = c.ecx - 1u;  // 00063CDB dec ecx
    W32(c.esp + c.eax * 1 + 0x28u, c.edx);  // 00063CDC mov [esp+eax*1+0x28], edx
    c.eax = c.eax - 0x4u;  // 00063CE0 sub eax, 0x04
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ecx);  // 00063CE5 mov [esp+0x1C], ecx
    W32(c.esp + 0x14u, c.eax);  // 00063CE9 mov [esp+0x14], eax
    if (int32_t(ua) >= 0) goto loc_00063C80;  // 00063CED jnl 0x00063C80
    if (c.esi == 0) goto loc_00063D52;  // 00063CF1 jz 0x00063D52
    c.ecx = R32(c.esp + 0x6Cu);  // 00063CF3 mov ecx, [esp+0x6C]
    if (R32(c.esi) != c.ecx) goto loc_00063D52;  // 00063CF9 jnz 0x00063D52
    c.eax = 0u;  // 00063CFB xor eax, eax
    if (int32_t(c.edi) < 0) goto loc_00063D1C;  // 00063CFF jl 0x00063D1C
    c.edx = c.esi + 0x4u;  // 00063D01 lea edx, [esi+0x04]
loc_00063D04:
    c.ecx = R32(c.esp + c.eax * 4 + 0x28u);  // 00063D04 mov ecx, [esp+eax*4+0x28]
    if (R32(c.ecx + c.eax * 4 + 0x4u) != c.esi) goto loc_00063D1C;  // 00063D0C jnz 0x00063D1C
    c.ebx = R32(c.edx);  // 00063D0E mov ebx, [edx]
    W32(c.ecx + c.eax * 4 + 0x4u, c.ebx);  // 00063D10 mov [ecx+eax*4+0x04], ebx
    c.eax = c.eax + 1u;  // 00063D14 inc eax
    c.edx = c.edx + 0x4u;  // 00063D15 add edx, 0x04
    if (int32_t(c.eax) <= int32_t(c.edi)) goto loc_00063D04;  // 00063D1A jle 0x00063D04
loc_00063D1C:
    Push(c, c.esi);  // 00063D1C push esi
    CallAt(c, 0x000939B0, 0x00063D22);  // 00063D1D call 0x000939B0
    c.eax = R32(c.esp + 0x24u);  // 00063D22 mov eax, [esp+0x24]
    c.edx = R32(c.eax + 0x8u);  // 00063D26 mov edx, [eax+0x08]
    c.ecx = R32(c.edx + c.edi * 4 + 0x4u);  // 00063D29 mov ecx, [edx+edi*4+0x04]
    c.esp = c.esp + 0x4u;  // 00063D2D add esp, 0x04
    if (c.ecx != 0) goto loc_00063D43;  // 00063D32 jnz 0x00063D43
loc_00063D34:
    if (int32_t(c.edi) <= 0) goto loc_00063D43;  // 00063D36 jle 0x00063D43
    c.ecx = R32(c.eax + 0x8u);  // 00063D38 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx + c.edi * 4);  // 00063D3B mov edx, [ecx+edi*4]
    c.edi = c.edi - 1u;  // 00063D3E dec edi
    if (c.edx == 0) goto loc_00063D34;  // 00063D41 jz 0x00063D34
loc_00063D43:
    c.esi = Pop(c);  // 00063D43 pop esi
    c.ebp = Pop(c);  // 00063D44 pop ebp
    W32(c.eax + 0xCu, c.edi);  // 00063D45 mov [eax+0x0C], edi
    c.edi = Pop(c);  // 00063D48 pop edi
    SetLow8(c.eax, 0x1u);  // 00063D49 mov al, 0x01
    c.ebx = Pop(c);  // 00063D4B pop ebx
    c.esp = c.esp + 0x58u;  // 00063D4C add esp, 0x58
    return Ret(c, 0x4);  // 00063D4F ret 0x04
loc_00063D52:
    c.esi = Pop(c);  // 00063D52 pop esi
    c.ebp = Pop(c);  // 00063D53 pop ebp
    c.edi = Pop(c);  // 00063D54 pop edi
    SetLow8(c.eax, 0u);  // 00063D55 xor al, al
    c.ebx = Pop(c);  // 00063D57 pop ebx
    c.esp = c.esp + 0x58u;  // 00063D58 add esp, 0x58
    return Ret(c, 0x4);  // 00063D5B ret 0x04
}

// nglDrawFpsCounter (00064780): the frame time counter drawn: the frame, GPU and CPU times formatted and their text and backing box drawn
void nglDrawFpsCounter(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00064780 push ebp
    c.ebp = c.esp;  // 00064781 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00064783 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x878u;  // 00064786 sub esp, 0x878
    if (uint32_t(R8(0x902C00u)) == 0x1u) {  // 00064793 jnz 0x0006483F
        CallAt(c, 0x000939F0, 0x0006479E);  // 00064799 call 0x000939F0
        x87_push(c, double(F(0x902C20u)));  // 0006479E fld [0x00902C20]
        c.ecx = R32(0x902C18u);  // 000647A4 mov ecx, [0x00902C18]
        c.edx = R32(0x903C44u);  // 000647AA mov edx, [0x00903C44]
        Push(c, c.eax);  // 000647B0 push eax
        c.eax = R32(0x903C1Cu);  // 000647B1 mov eax, [0x00903C1C]
        Push(c, c.eax);  // 000647B6 push eax
        c.eax = R32(0x902C14u);  // 000647B7 mov eax, [0x00902C14]
        Push(c, c.ecx);  // 000647BC push ecx
        c.ecx = R32(0x9025ACu);  // 000647BD mov ecx, [0x009025AC]
        Push(c, c.edx);  // 000647C3 push edx
        c.edx = R32(0x902C10u);  // 000647C4 mov edx, [0x00902C10]
        Push(c, c.eax);  // 000647CA push eax
        c.eax = R32(0x902C88u);  // 000647CB mov eax, [0x00902C88]
        Push(c, c.ecx);  // 000647D0 push ecx
        c.ecx = R32(0x902C80u);  // 000647D1 mov ecx, [0x00902C80]
        Push(c, c.edx);  // 000647D7 push edx
        c.edx = R32(0x902C84u);  // 000647D8 mov edx, [0x00902C84]
        Push(c, c.eax);  // 000647DE push eax
        Push(c, c.ecx);  // 000647DF push ecx
        Push(c, c.edx);  // 000647E0 push edx
        c.esp = c.esp - 0x38u;  // 000647E1 sub esp, 0x38
        { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 000647E4 fstp [esp+0x30]
        c.eax = c.esp + 0xD8u;  // 000647E8 lea eax, [esp+0xD8]
        x87_push(c, double(F(0x902C1Cu)));  // 000647EF fld [0x00902C1C]
        { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 000647F5 fstp [esp+0x28]
        x87_push(c, double(F(0x902C78u)));  // 000647F9 fld [0x00902C78]
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 000647FF fstp [esp+0x20]
        x87_push(c, double(F(0x902C7Cu)));  // 00064803 fld [0x00902C7C]
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00064809 fstp [esp+0x18]
        x87_push(c, double(F(0x902C70u)));  // 0006480D fld [0x00902C70]
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00064813 fstp [esp+0x10]
        x87_push(c, double(F(0x902C6Cu)));  // 00064817 fld [0x00902C6C]
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 0006481D fstp [esp+0x08]
        x87_push(c, double(F(0x902C60u)));  // 00064821 fld [0x00902C60]
        { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00064827 fstp [esp]
        Push(c, 0x7BCD68u);  // 0006482A push 0x7BCD68
        Push(c, 0x7BCC58u);  // 0006482F push 0x7BCC58
        Push(c, c.eax);  // 00064834 push eax
        CallAt(c, 0x001EE901, 0x0006483A);  // 00064835 call 0x001EE901
        c.esp = c.esp + 0x6Cu;  // 0006483A add esp, 0x6C
        goto loc_0006486A;  // 0006483D jmp 0x0006486A
    }
    x87_push(c, double(F(0x902C6Cu)));  // 0006483F fld [0x00902C6C]
    c.esp = c.esp - 0x10u;  // 00064845 sub esp, 0x10
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00064848 fstp [esp+0x08]
    c.ecx = c.esp + 0x88u;  // 0006484C lea ecx, [esp+0x88]
    x87_push(c, double(F(0x902C60u)));  // 00064853 fld [0x00902C60]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00064859 fstp [esp]
    Push(c, 0x7BCC40u);  // 0006485C push 0x7BCC40
    Push(c, c.ecx);  // 00064861 push ecx
    CallAt(c, 0x001EE901, 0x00064867);  // 00064862 call 0x001EE901
    c.esp = c.esp + 0x18u;  // 00064867 add esp, 0x18
loc_0006486A:
    Push(c, 0x3F800000u);  // 0006486A push 0x3F800000
    Push(c, 0x3F800000u);  // 0006486F push 0x3F800000
    c.edx = c.esp + 0x14u;  // 00064874 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00064878 push edx
    c.edx = R32(0x9028D4u);  // 00064879 mov edx, [0x009028D4]
    c.eax = c.esp + 0x14u;  // 0006487F lea eax, [esp+0x14]
    Push(c, c.eax);  // 00064883 push eax
    c.ecx = c.esp + 0x88u;  // 00064884 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 0006488B push ecx
    Push(c, c.edx);  // 0006488C push edx
    CallAt(c, 0x00065F00, 0x00064892);  // 0006488D call 0x00065F00
    c.eax = c.esp + 0x28u;  // 00064892 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00064896 push eax
    CallAt(c, 0x0005DDB0, 0x0006489C);  // 00064897 call 0x0005DDB0
    c.ecx = R32(c.esp + 0x28u);  // 0006489C mov ecx, [esp+0x28]
    c.ecx = c.ecx + 0xAu;  // 000648A0 add ecx, 0x0A
    ua = c.ecx;
    W32(c.esp + 0x20u, c.ecx);  // 000648A5 mov [esp+0x20], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000648A9 fild [esp+0x20]
    if (int32_t(ua) < 0) {  // 000648AD jnl 0x000648B5
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000648AF fadd [0x0083EB2C]
    }
    c.eax = R32(c.esp + 0x24u);  // 000648B5 mov eax, [esp+0x24]
    FstpF(c, c.esp + 0x18u);  // 000648B9 fstp [esp+0x18]
    c.esp = c.esp + 0x18u;  // 000648BD add esp, 0x18
    c.edx = 0x26Cu;  // 000648C0 mov edx, 0x26C
    c.edx = c.edx - c.eax;  // 000648C5 sub edx, eax
    ua = c.edx;
    Push(c, 0x44200000u);  // 000648C9 push 0x44200000
    W32(c.esp + 0xCu, c.edx);  // 000648CE mov [esp+0x0C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 000648D2 fild [esp+0x0C]
    Push(c, 0x41200000u);  // 000648D6 push 0x41200000
    if (int32_t(ua) < 0) {  // 000648DB jnl 0x000648E3
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 000648DD fadd [0x0083EB2C]
    }
    Push(c, c.ecx);  // 000648E3 push ecx
    c.eax = c.esp + 0x20u;  // 000648E4 lea eax, [esp+0x20]
    FstpF(c, c.esp);  // 000648E8 fstp [esp]
    Push(c, c.eax);  // 000648EB push eax
    CallAt(c, 0x0005DED0, 0x000648F1);  // 000648EC call 0x0005DED0
    c.ecx = c.esp + 0x24u;  // 000648F1 lea ecx, [esp+0x24]
    Push(c, 0xC0000000u);  // 000648F5 push 0xC0000000
    Push(c, c.ecx);  // 000648FA push ecx
    CallAt(c, 0x0005DEB0, 0x00064900);  // 000648FB call 0x0005DEB0
    c.edx = c.esp + 0x2Cu;  // 00064900 lea edx, [esp+0x2C]
    Push(c, 0xC61C3C00u);  // 00064904 push 0xC61C3C00
    Push(c, c.edx);  // 00064909 push edx
    CallAt(c, 0x0005DF20, 0x0006490F);  // 0006490A call 0x0005DF20
    c.eax = c.esp + 0x34u;  // 0006490F lea eax, [esp+0x34]
    Push(c, c.eax);  // 00064913 push eax
    CallAt(c, 0x0005E270, 0x00064919);  // 00064914 call 0x0005E270
    c.edx = R32(c.esp + 0x30u);  // 00064919 mov edx, [esp+0x30]
    c.esp = c.esp + 0x28u;  // 0006491D add esp, 0x28
    Push(c, 0x3F800000u);  // 00064920 push 0x3F800000
    Push(c, 0x3F800000u);  // 00064925 push 0x3F800000
    c.ecx = 0x276u;  // 0006492A mov ecx, 0x276
    Push(c, 0xFFFFFFFFu);  // 0006492F push 0xFFFFFFFF
    c.ecx = c.ecx - c.edx;  // 00064931 sub ecx, edx
    ua = c.ecx;
    Push(c, 0xC61C3C00u);  // 00064935 push 0xC61C3C00
    W32(c.esp + 0x14u, c.ecx);  // 0006493A mov [esp+0x14], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0006493E fild [esp+0x14]
    Push(c, 0x41A00000u);  // 00064942 push 0x41A00000
    if (int32_t(ua) < 0) {  // 00064947 jnl 0x0006494F
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00064949 fadd [0x0083EB2C]
    }
    c.eax = R32(0x9028D4u);  // 0006494F mov eax, [0x009028D4]
    Push(c, c.ecx);  // 00064954 push ecx
    c.edx = c.esp + 0x90u;  // 00064955 lea edx, [esp+0x90]
    FstpF(c, c.esp);  // 0006495C fstp [esp]
    Push(c, c.edx);  // 0006495F push edx
    Push(c, c.eax);  // 00064960 push eax
    CallAt(c, 0x000661C0, 0x00064966);  // 00064961 call 0x000661C0
    c.esp = c.esp + 0x20u;  // 00064966 add esp, 0x20
    c.esp = c.ebp;  // 00064969 mov esp, ebp
    c.ebp = Pop(c);  // 0006496B pop ebp
    return Ret(c);  // 0006496C ret
}

// nglLoadFontFile (000657B0): a font made: the font object allocated and set up from its header, its texture found (0x63570) and its glyphs read (0x65590)
void nglLoadFontFile(X86Context& c) {
    Push(c, c.esi);  // 000657B0 push esi
    Push(c, c.edi);  // 000657B1 push edi
    Push(c, 0x0u);  // 000657B2 push 0x00
    Push(c, 0x4u);  // 000657B4 push 0x04
    Push(c, 0x54u);  // 000657B6 push 0x54
    CallAt(c, 0x00093950, 0x000657BD);  // 000657B8 call 0x00093950
    c.esi = c.eax;  // 000657BD mov esi, eax
    c.eax = 0u;  // 000657BF xor eax, eax
    c.ecx = 0x15u;  // 000657C1 mov ecx, 0x15
    c.edi = c.esi;  // 000657C6 mov edi, esi
    x86_rep_stos(c, kernel::g_base, 4);  // 000657C8 rep stosd
    W32(c.esi + 0x20u, 0x1u);  // 000657CA mov dword ptr [esi+0x20], 0x01
    c.eax = 0x2u;  // 000657D1 mov eax, 0x02
    W32(c.esi + 0x40u, c.eax);  // 000657D6 mov [esi+0x40], eax
    W32(c.esi + 0x44u, c.eax);  // 000657D9 mov [esi+0x44], eax
    c.eax = R32(c.esp + 0x18u);  // 000657DC mov eax, [esp+0x18]
    c.ecx = R32(c.eax);  // 000657E0 mov ecx, [eax]
    W32(c.esi, c.ecx);  // 000657E2 mov [esi], ecx
    c.edx = R32(c.eax + 0x4u);  // 000657E4 mov edx, [eax+0x04]
    W32(c.esi + 0x4u, c.edx);  // 000657E7 mov [esi+0x04], edx
    c.ecx = R32(c.eax + 0x8u);  // 000657EA mov ecx, [eax+0x08]
    W32(c.esi + 0x8u, c.ecx);  // 000657ED mov [esi+0x08], ecx
    c.edx = R32(c.eax + 0xCu);  // 000657F0 mov edx, [eax+0x0C]
    W32(c.esi + 0xCu, c.edx);  // 000657F3 mov [esi+0x0C], edx
    c.ecx = R32(c.eax + 0x10u);  // 000657F6 mov ecx, [eax+0x10]
    W32(c.esi + 0x10u, c.ecx);  // 000657F9 mov [esi+0x10], ecx
    c.edx = R32(c.eax + 0x14u);  // 000657FC mov edx, [eax+0x14]
    W32(c.esi + 0x14u, c.edx);  // 000657FF mov [esi+0x14], edx
    c.ecx = R32(c.eax + 0x18u);  // 00065802 mov ecx, [eax+0x18]
    W32(c.esi + 0x18u, c.ecx);  // 00065805 mov [esi+0x18], ecx
    c.edx = R32(c.eax + 0x1Cu);  // 00065808 mov edx, [eax+0x1C]
    Push(c, c.eax);  // 0006580B push eax
    W32(c.esi + 0x1Cu, c.edx);  // 0006580C mov [esi+0x1C], edx
    CallAt(c, 0x00063570, 0x00065814);  // 0006580F call 0x00063570
    W32(c.esi + 0x24u, c.eax);  // 00065814 mov [esi+0x24], eax
    c.eax = R32(c.esp + 0x20u);  // 00065817 mov eax, [esp+0x20]
    Push(c, c.eax);  // 0006581B push eax
    c.edi = c.esi;  // 0006581C mov edi, esi
    CallAt(c, 0x00065590, 0x00065823);  // 0006581E call 0x00065590
    c.esp = c.esp + 0x14u;  // 00065823 add esp, 0x14
    c.edi = Pop(c);  // 00065826 pop edi
    c.eax = c.esi;  // 00065827 mov eax, esi
    c.esi = Pop(c);  // 00065829 pop esi
    return Ret(c);  // 0006582A ret
}

// nglCreateVertexBuffer (00066850): a vertex buffer made: its memory and its D3D header allocated, the header set up and registered; false when either allocation fails
void nglCreateVertexBuffer(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 00066850 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00066854 push esi
    Push(c, 0x30000u);  // 00066855 push 0x30000
    c.esi = c.ecx;  // 0006685A mov esi, ecx
    Push(c, 0x1u);  // 0006685C push 0x01
    Push(c, c.eax);  // 0006685E push eax
    W32(c.esi + 0x4u, c.eax);  // 0006685F mov [esi+0x04], eax
    CallAt(c, 0x00093950, 0x00066867);  // 00066862 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00066867 add esp, 0x0C
    ua = c.eax;
    W32(c.esi, c.eax);  // 0006686C mov [esi], eax
    if (ua != 0) {  // 0006686E jz 0x00066890
        Push(c, 0x0u);  // 00066870 push 0x00
        Push(c, 0x4u);  // 00066872 push 0x04
        Push(c, 0xCu);  // 00066874 push 0x0C
        CallAt(c, 0x00093950, 0x0006687B);  // 00066876 call 0x00093950
        c.esp = c.esp + 0xCu;  // 0006687B add esp, 0x0C
        ua = c.eax;
        W32(c.esi + 0x8u, c.eax);  // 00066880 mov [esi+0x08], eax
        if (ua != 0) goto loc_00066896;  // 00066883 jnz 0x00066896
        c.eax = R32(c.esi);  // 00066885 mov eax, [esi]
        Push(c, c.eax);  // 00066887 push eax
        CallAt(c, 0x000939B0, 0x0006688D);  // 00066888 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0006688D add esp, 0x04
    }
    SetLow8(c.eax, 0u);  // 00066890 xor al, al
    c.esi = Pop(c);  // 00066892 pop esi
    return Ret(c, 0x8);  // 00066893 ret 0x08
loc_00066896:
    Push(c, c.edi);  // 00066896 push edi
    c.edi = R32(c.esi);  // 00066897 mov edi, [esi]
    Push(c, 0x0u);  // 00066899 push 0x00
    Push(c, c.eax);  // 0006689B push eax
    Push(c, 0x0u);  // 0006689C push 0x00
    Push(c, 0x0u);  // 0006689E push 0x00
    Push(c, 0x0u);  // 000668A0 push 0x00
    Push(c, 0x0u);  // 000668A2 push 0x00
    CallAt(c, 0x003F99E6, 0x000668A9);  // 000668A4 call 0x003F99E6
    c.ecx = R32(c.esi + 0x8u);  // 000668A9 mov ecx, [esi+0x08]
    Push(c, c.edi);  // 000668AC push edi
    Push(c, c.ecx);  // 000668AD push ecx
    CallAt(c, 0x003E7FD0, 0x000668B3);  // 000668AE call 0x003E7FD0
    c.edx = R32(c.esi + 0x8u);  // 000668B3 mov edx, [esi+0x08]
    c.edi = Pop(c);  // 000668B6 pop edi
    W32(c.edx, 0x1u);  // 000668B7 mov dword ptr [edx], 0x01
    SetLow8(c.eax, 0x1u);  // 000668BD mov al, 0x01
    c.esi = Pop(c);  // 000668BF pop esi
    return Ret(c, 0x8);  // 000668C0 ret 0x08
}

// nglVertexBuffer_Destroy (000669E0): a vertex buffer freed: its D3D resource released, its header and memory freed and its fields cleared
void nglVertexBuffer_Destroy(X86Context& c) {
    Push(c, c.esi);  // 000669E0 push esi
    c.esi = c.ecx;  // 000669E1 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 000669E3 mov eax, [esi+0x08]
    Push(c, c.eax);  // 000669E6 push eax
    CallAt(c, 0x003E8000, 0x000669EC);  // 000669E7 call 0x003E8000
    c.ecx = R32(c.esi + 0x8u);  // 000669EC mov ecx, [esi+0x08]
    Push(c, c.ecx);  // 000669EF push ecx
    CallAt(c, 0x000939B0, 0x000669F5);  // 000669F0 call 0x000939B0
    c.edx = R32(c.esi);  // 000669F5 mov edx, [esi]
    Push(c, c.edx);  // 000669F7 push edx
    CallAt(c, 0x000939B0, 0x000669FD);  // 000669F8 call 0x000939B0
    c.eax = 0u;  // 000669FD xor eax, eax
    c.esp = c.esp + 0x8u;  // 000669FF add esp, 0x08
    W32(c.esi, c.eax);  // 00066A02 mov [esi], eax
    W32(c.esi + 0x4u, c.eax);  // 00066A04 mov [esi+0x04], eax
    W32(c.esi + 0x8u, c.eax);  // 00066A07 mov [esi+0x08], eax
    c.esi = Pop(c);  // 00066A0A pop esi
    return Ret(c);  // 00066A0B ret
}

// nglTextureGetSurfaces (0006A340): a texture's surfaces gathered: its level count read and each level's surface (and each face's, for a cube) kept in its surface table
void nglTextureGetSurfaces(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0006A340 push esi
    c.esi = c.ecx;  // 0006A341 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0006A343 mov eax, [esi+0x04]
    if ((((c.eax >> 8) & 0xFF) & 0x20u) != 0) goto loc_0006A404;  // 0006A349 jnz 0x0006A404
    c.eax = R32(c.esi + 0x30u);  // 0006A34F mov eax, [esi+0x30]
    Push(c, c.ebx);  // 0006A352 push ebx
    Push(c, c.edi);  // 0006A353 push edi
    Push(c, c.eax);  // 0006A354 push eax
    CallAt(c, 0x003EBCC0, 0x0006A35A);  // 0006A355 call 0x003EBCC0
    ua = R32(c.esi + 0x4u); ub = 0x10000000u;
    Push(c, 0x0u);  // 0006A361 push 0x00
    W32(c.esi + 0x18u, c.eax);  // 0006A363 mov [esi+0x18], eax
    Push(c, 0x4u);  // 0006A366 push 0x04
    if ((ua & ub) == 0) goto loc_0006A3CC;  // 0006A368 jz 0x0006A3CC
    Push(c, 0x18u);  // 0006A36A push 0x18
    CallAt(c, 0x00093950, 0x0006A371);  // 0006A36C call 0x00093950
    c.esp = c.esp + 0xCu;  // 0006A371 add esp, 0x0C
    W32(c.esi + 0x34u, c.eax);  // 0006A374 mov [esi+0x34], eax
    c.ebx = 0u;  // 0006A377 xor ebx, ebx
    Push(c, c.ebp);  // 0006A379 push ebp
    c.ebx = c.ebx;  // 0006A37A lea ebx, [ebx]
loc_0006A380:
    c.eax = R32(c.esi + 0x18u);  // 0006A380 mov eax, [esi+0x18]
    Push(c, 0x0u);  // 0006A383 push 0x00
    c.eax = c.eax << 2u;  // 0006A385 shl eax, 0x02
    Push(c, 0x4u);  // 0006A388 push 0x04
    Push(c, c.eax);  // 0006A38A push eax
    CallAt(c, 0x00093950, 0x0006A390);  // 0006A38B call 0x00093950
    c.ecx = R32(c.esi + 0x34u);  // 0006A390 mov ecx, [esi+0x34]
    W32(c.ecx + c.ebx * 4, c.eax);  // 0006A393 mov [ecx+ebx*4], eax
    c.eax = R32(c.esi + 0x18u);  // 0006A396 mov eax, [esi+0x18]
    c.esp = c.esp + 0xCu;  // 0006A399 add esp, 0x0C
    c.edi = 0u;  // 0006A39C xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_0006A3C1;  // 0006A3A0 jbe 0x0006A3C1
loc_0006A3A2:
    c.edx = R32(c.esi + 0x34u);  // 0006A3A2 mov edx, [esi+0x34]
    c.eax = R32(c.edx + c.ebx * 4);  // 0006A3A5 mov eax, [edx+ebx*4]
    Push(c, c.edi);  // 0006A3A8 push edi
    c.ebp = c.eax + c.edi * 4;  // 0006A3A9 lea ebp, [eax+edi*4]
    c.eax = R32(c.esi + 0x30u);  // 0006A3AC mov eax, [esi+0x30]
    Push(c, c.ebx);  // 0006A3AF push ebx
    Push(c, c.eax);  // 0006A3B0 push eax
    CallAt(c, 0x003EBD70, 0x0006A3B6);  // 0006A3B1 call 0x003EBD70
    W32(c.ebp, c.eax);  // 0006A3B6 mov [ebp], eax
    c.eax = R32(c.esi + 0x18u);  // 0006A3B9 mov eax, [esi+0x18]
    c.edi = c.edi + 1u;  // 0006A3BC inc edi
    if (c.edi < c.eax) goto loc_0006A3A2;  // 0006A3BF jb 0x0006A3A2
loc_0006A3C1:
    c.ebx = c.ebx + 1u;  // 0006A3C1 inc ebx
    if (c.ebx < 0x6u) goto loc_0006A380;  // 0006A3C5 jb 0x0006A380
    c.ebp = Pop(c);  // 0006A3C7 pop ebp
    c.edi = Pop(c);  // 0006A3C8 pop edi
    c.ebx = Pop(c);  // 0006A3C9 pop ebx
    c.esi = Pop(c);  // 0006A3CA pop esi
    return Ret(c);  // 0006A3CB ret
loc_0006A3CC:
    c.ecx = c.eax * 4;  // 0006A3CC lea ecx, [eax*4]
    Push(c, c.ecx);  // 0006A3D3 push ecx
    CallAt(c, 0x00093950, 0x0006A3D9);  // 0006A3D4 call 0x00093950
    W32(c.esi + 0x34u, c.eax);  // 0006A3D9 mov [esi+0x34], eax
    c.eax = R32(c.esi + 0x18u);  // 0006A3DC mov eax, [esi+0x18]
    c.esp = c.esp + 0xCu;  // 0006A3DF add esp, 0x0C
    c.edi = 0u;  // 0006A3E2 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_0006A402;  // 0006A3E6 jbe 0x0006A402
loc_0006A3E8:
    c.eax = R32(c.esi + 0x30u);  // 0006A3E8 mov eax, [esi+0x30]
    c.edx = R32(c.esi + 0x34u);  // 0006A3EB mov edx, [esi+0x34]
    Push(c, c.edi);  // 0006A3EE push edi
    Push(c, c.eax);  // 0006A3EF push eax
    c.ebx = c.edx + c.edi * 4;  // 0006A3F0 lea ebx, [edx+edi*4]
    CallAt(c, 0x003EBCF0, 0x0006A3F8);  // 0006A3F3 call 0x003EBCF0
    W32(c.ebx, c.eax);  // 0006A3F8 mov [ebx], eax
    c.eax = R32(c.esi + 0x18u);  // 0006A3FA mov eax, [esi+0x18]
    c.edi = c.edi + 1u;  // 0006A3FD inc edi
    if (c.edi < c.eax) goto loc_0006A3E8;  // 0006A400 jb 0x0006A3E8
loc_0006A402:
    c.edi = Pop(c);  // 0006A402 pop edi
    c.ebx = Pop(c);  // 0006A403 pop ebx
loc_0006A404:
    c.esi = Pop(c);  // 0006A404 pop esi
    return Ret(c);  // 0006A405 ret
}

// nglAllocTextureMemory (0006A5C0): a texture's memory allocated: the size of all its levels (and faces) summed with alignment and the block taken from the contiguous or the tiled allocator
void nglAllocTextureMemory(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 0006A5C0 sub esp, 0x10
    Push(c, c.esi);  // 0006A5C3 push esi
    c.esi = c.ecx;  // 0006A5C4 mov esi, ecx
    c.ecx = R32(c.esi + 0x4u);  // 0006A5C6 mov ecx, [esi+0x04]
    if ((((c.ecx >> 8) & 0xFF) & 0x20u) != 0) {  // 0006A5CC jz 0x0006A602
        c.eax = R32(c.esi + 0x14u);  // 0006A5CE mov eax, [esi+0x14]
        c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.esi + 0x10u)));  // 0006A5D1 imul eax, [esi+0x10]
        c.eax = c.eax << 2u;  // 0006A5D5 shl eax, 0x02
        if ((((c.ecx >> 8) & 0xFF) & 0x4u) != 0) {  // 0006A5DB jz 0x0006A5ED
            Push(c, 0x40u);  // 0006A5DD push 0x40
            Push(c, c.eax);  // 0006A5DF push eax
            CallAt(c, 0x00077B30, 0x0006A5E5);  // 0006A5E0 call 0x00077B30
            c.esp = c.esp + 0x8u;  // 0006A5E5 add esp, 0x08
            c.esi = Pop(c);  // 0006A5E8 pop esi
            c.esp = c.esp + 0x10u;  // 0006A5E9 add esp, 0x10
            return Ret(c);  // 0006A5EC ret
        }
        Push(c, 0x30000u);  // 0006A5ED push 0x30000
        Push(c, 0x40u);  // 0006A5F2 push 0x40
        Push(c, c.eax);  // 0006A5F4 push eax
        CallAt(c, 0x00093950, 0x0006A5FA);  // 0006A5F5 call 0x00093950
        c.esp = c.esp + 0xCu;  // 0006A5FA add esp, 0x0C
        c.esi = Pop(c);  // 0006A5FD pop esi
        c.esp = c.esp + 0x10u;  // 0006A5FE add esp, 0x10
        return Ret(c);  // 0006A601 ret
    }
    c.eax = R32(c.esi + 0x8u);  // 0006A602 mov eax, [esi+0x08]
    Push(c, c.ebx);  // 0006A605 push ebx
    Push(c, c.ebp);  // 0006A606 push ebp
    Push(c, c.edi);  // 0006A607 push edi
    Push(c, c.eax);  // 0006A608 push eax
    c.edi = 0u;  // 0006A609 xor edi, edi
    CallAt(c, 0x003FA187, 0x0006A610);  // 0006A60B call 0x003FA187
    c.ebx = R32(c.esi + 0x4u);  // 0006A610 mov ebx, [esi+0x04]
    c.ecx = R32(c.esi + 0x14u);  // 0006A613 mov ecx, [esi+0x14]
    c.eax = c.eax << 3u;  // 0006A616 shl eax, 0x03
    c.edx = c.eax;  // 0006A619 mov edx, eax
    c.eax = R32(c.esi + 0x10u);  // 0006A61B mov eax, [esi+0x10]
    c.esi = R32(c.esi + 0x18u);  // 0006A61E mov esi, [esi+0x18]
    c.edx = c.edx >> 3u;  // 0006A621 shr edx, 0x03
    ua = c.ebx; ub = 0x10000000u;
    W32(c.esp + 0x1Cu, c.ebx);  // 0006A62A mov [esp+0x1C], ebx
    if ((ua & ub) == 0) goto loc_0006A674;  // 0006A62E jz 0x0006A674
    W32(c.esp + 0x14u, c.eax);  // 0006A630 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.ecx);  // 0006A634 mov [esp+0x18], ecx
    W32(c.esp + 0x10u, 0x6u);  // 0006A638 mov dword ptr [esp+0x10], 0x06
loc_0006A640:
    ua = c.esi;
    c.eax = R32(c.esp + 0x14u);  // 0006A642 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 0006A646 mov ecx, [esp+0x18]
    if (int32_t(ua) == 0) goto loc_0006A661;  // 0006A64A jbe 0x0006A661
    c.ebx = c.esi;  // 0006A64C mov ebx, esi
    c.edi = c.edi;  // 0006A64E mov edi, edi
loc_0006A650:
    c.ebp = c.ecx;  // 0006A650 mov ebp, ecx
    c.ebp = uint32_t(int32_t(c.ebp) * int32_t(c.eax));  // 0006A652 imul ebp, eax
    c.ebp = uint32_t(int32_t(c.ebp) * int32_t(c.edx));  // 0006A655 imul ebp, edx
    c.edi = c.edi + c.ebp;  // 0006A658 add edi, ebp
    c.eax = c.eax >> 1u;  // 0006A65A shr eax, 0x01
    c.ecx = c.ecx >> 1u;  // 0006A65C shr ecx, 0x01
    c.ebx = c.ebx - 1u;  // 0006A65E dec ebx
    if (c.ebx != 0) goto loc_0006A650;  // 0006A65F jnz 0x0006A650
loc_0006A661:
    c.eax = c.edi;  // 0006A661 mov eax, edi
    c.eax = c.eax & 0x7Fu;  // 0006A663 and eax, 0x7F
    c.edi = c.edi + c.eax;  // 0006A666 add edi, eax
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) - 1u);  // 0006A668 dec [esp+0x10]
    if (R32(c.esp + 0x10u) != 0) goto loc_0006A640;  // 0006A66C jnz 0x0006A640
    c.ebx = R32(c.esp + 0x1Cu);  // 0006A66E mov ebx, [esp+0x1C]
    goto loc_0006A689;  // 0006A672 jmp 0x0006A689
loc_0006A674:
    if (int32_t(c.esi) == 0) goto loc_0006A689;  // 0006A676 jbe 0x0006A689
loc_0006A678:
    c.ebp = c.ecx;  // 0006A678 mov ebp, ecx
    c.ebp = uint32_t(int32_t(c.ebp) * int32_t(c.eax));  // 0006A67A imul ebp, eax
    c.ebp = uint32_t(int32_t(c.ebp) * int32_t(c.edx));  // 0006A67D imul ebp, edx
    c.edi = c.edi + c.ebp;  // 0006A680 add edi, ebp
    c.eax = c.eax >> 1u;  // 0006A682 shr eax, 0x01
    c.ecx = c.ecx >> 1u;  // 0006A684 shr ecx, 0x01
    c.esi = c.esi - 1u;  // 0006A686 dec esi
    if (c.esi != 0) goto loc_0006A678;  // 0006A687 jnz 0x0006A678
loc_0006A689:
    if ((((c.ebx >> 8) & 0xFF) & 0x4u) != 0) {  // 0006A68C jz 0x0006A6A4
        Push(c, 0x80u);  // 0006A68E push 0x80
        Push(c, c.edi);  // 0006A693 push edi
        CallAt(c, 0x00077B30, 0x0006A699);  // 0006A694 call 0x00077B30
        c.esp = c.esp + 0x8u;  // 0006A699 add esp, 0x08
        c.edi = Pop(c);  // 0006A69C pop edi
        c.ebp = Pop(c);  // 0006A69D pop ebp
        c.ebx = Pop(c);  // 0006A69E pop ebx
        c.esi = Pop(c);  // 0006A69F pop esi
        c.esp = c.esp + 0x10u;  // 0006A6A0 add esp, 0x10
        return Ret(c);  // 0006A6A3 ret
    }
    Push(c, 0x30000u);  // 0006A6A4 push 0x30000
    Push(c, 0x80u);  // 0006A6A9 push 0x80
    Push(c, c.edi);  // 0006A6AE push edi
    CallAt(c, 0x00093950, 0x0006A6B4);  // 0006A6AF call 0x00093950
    c.esp = c.esp + 0xCu;  // 0006A6B4 add esp, 0x0C
    c.edi = Pop(c);  // 0006A6B7 pop edi
    c.ebp = Pop(c);  // 0006A6B8 pop ebp
    c.ebx = Pop(c);  // 0006A6B9 pop ebx
    c.esi = Pop(c);  // 0006A6BA pop esi
    c.esp = c.esp + 0x10u;  // 0006A6BB add esp, 0x10
    return Ret(c);  // 0006A6BE ret
}

// nglTextureGetPixel (0006A9A0): one pixel of a texture read: directly for a linear texture, else through the swizzler's offset
void nglTextureGetPixel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0006A9A0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0006A9A4 mov ecx, [eax+0x04]
    ua = ((c.ecx >> 8) & 0xFF); ub = 0x2u;
    Push(c, c.edi);  // 0006A9AA push edi
    c.edi = R32(c.eax + 0x20u);  // 0006A9AB mov edi, [eax+0x20]
    if ((ua & ub) != 0) {  // 0006A9AE jz 0x0006A9C3
        c.eax = R32(c.eax + 0x1Cu);  // 0006A9B0 mov eax, [eax+0x1C]
        c.eax = uint32_t(int32_t(c.eax) * int32_t(R32(c.esp + 0x10u)));  // 0006A9B3 imul eax, [esp+0x10]
        c.ecx = R32(c.esp + 0xCu);  // 0006A9B8 mov ecx, [esp+0x0C]
        c.eax = c.eax + c.edi;  // 0006A9BC add eax, edi
        c.eax = R32(c.eax + c.ecx * 4);  // 0006A9BE mov eax, [eax+ecx*4]
        c.edi = Pop(c);  // 0006A9C1 pop edi
        return Ret(c);  // 0006A9C2 ret
    }
    c.edx = R32(c.esp + 0x10u);  // 0006A9C3 mov edx, [esp+0x10]
    Push(c, c.esi);  // 0006A9C7 push esi
    c.eax = 0u;  // 0006A9C8 xor eax, eax
    Push(c, c.edx);  // 0006A9CA push edx
    c.ecx = 0x902B38u;  // 0006A9CB mov ecx, 0x902B38
    W32(0x902B50u, c.eax);  // 0006A9D0 mov [0x00902B50], eax
    W32(0x902B54u, c.eax);  // 0006A9D5 mov [0x00902B54], eax
    CallAt(c, 0x003F9AC8, 0x0006A9DF);  // 0006A9DA call 0x003F9AC8
    c.esi = c.eax;  // 0006A9DF mov esi, eax
    c.eax = R32(c.esp + 0x10u);  // 0006A9E1 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0006A9E5 push eax
    c.ecx = 0x902B38u;  // 0006A9E6 mov ecx, 0x902B38
    CallAt(c, 0x003F9A9F, 0x0006A9F0);  // 0006A9EB call 0x003F9A9F
    c.ecx = R32(0x902B44u);  // 0006A9F0 mov ecx, [0x00902B44]
    c.eax = 0u - c.eax;  // 0006A9F6 neg eax
    c.eax = c.eax & c.ecx;  // 0006A9F8 and eax, ecx
    c.eax = 0u - c.eax;  // 0006A9FA neg eax
    c.eax = c.eax & c.ecx;  // 0006A9FC and eax, ecx
    c.ecx = R32(0x902B48u);  // 0006A9FE mov ecx, [0x00902B48]
    c.esi = 0u - c.esi;  // 0006AA04 neg esi
    c.esi = c.esi & c.ecx;  // 0006AA06 and esi, ecx
    c.esi = 0u - c.esi;  // 0006AA08 neg esi
    c.esi = c.esi & c.ecx;  // 0006AA0A and esi, ecx
    W32(0x902B54u, c.esi);  // 0006AA0C mov [0x00902B54], esi
    c.esi = c.esi | c.eax;  // 0006AA12 or esi, eax
    W32(0x902B50u, c.eax);  // 0006AA14 mov [0x00902B50], eax
    c.eax = R32(c.edi + c.esi * 4);  // 0006AA19 mov eax, [edi+esi*4]
    c.esi = Pop(c);  // 0006AA1C pop esi
    c.edi = Pop(c);  // 0006AA1D pop edi
    return Ret(c);  // 0006AA1E ret
}

// nglGetFrontBufferTexture (0006AAB0): the front buffer's texture: its surface released and taken again from the device, the front buffer texture returned
void nglGetFrontBufferTexture(X86Context& c) {
    c.eax = R32(0x902D0Cu);  // 0006AAB0 mov eax, [0x00902D0C]
    c.ecx = R32(c.eax);  // 0006AAB5 mov ecx, [eax]
    Push(c, c.esi);  // 0006AAB7 push esi
    Push(c, c.ecx);  // 0006AAB8 push ecx
    CallAt(c, 0x003E7EF0, 0x0006AABE);  // 0006AAB9 call 0x003E7EF0
    c.esi = R32(0x902D0Cu);  // 0006AABE mov esi, [0x00902D0C]
    Push(c, 0xFFFFFFFFu);  // 0006AAC4 push 0xFFFFFFFF
    CallAt(c, 0x003E5720, 0x0006AACB);  // 0006AAC6 call 0x003E5720
    W32(c.esi, c.eax);  // 0006AACB mov [esi], eax
    c.eax = 0x902CD8u;  // 0006AACD mov eax, 0x902CD8
    c.esi = Pop(c);  // 0006AAD2 pop esi
    return Ret(c);  // 0006AAD3 ret
}

// nglAllocSceneRenderTargets (0006AB10): the scene's render target textures given memory and surfaces (and their linked targets too)
void nglAllocSceneRenderTargets(X86Context& c) {
    c.eax = R32(0x90259Cu);  // 0006AB10 mov eax, [0x0090259C]
    Push(c, c.edi);  // 0006AB15 push edi
    c.edi = R32(c.eax);  // 0006AB16 mov edi, [eax]
    if (c.edi == 0) goto loc_0006AB62;  // 0006AB1A jz 0x0006AB62
    Push(c, c.esi);  // 0006AB1C push esi
    c.ecx = c.ecx;  // 0006AB1D lea ecx, [ecx]
loc_0006AB20:
    c.esi = R32(c.edi);  // 0006AB20 mov esi, [edi]
    if (c.esi == 0) goto loc_0006AB5A;  // 0006AB24 jz 0x0006AB5A
    c.ecx = c.esi;  // 0006AB26 mov ecx, esi
    CallAt(c, 0x0006A5C0, 0x0006AB2D);  // 0006AB28 call 0x0006A5C0
    Push(c, c.eax);  // 0006AB2D push eax
    c.ecx = c.esi;  // 0006AB2E mov ecx, esi
    CallAt(c, 0x0006A560, 0x0006AB35);  // 0006AB30 call 0x0006A560
    c.eax = R32(c.esi + 0x4u);  // 0006AB35 mov eax, [esi+0x04]
    if ((((c.eax >> 8) & 0xFF) & 0x10u) == 0) goto loc_0006AB53;  // 0006AB3B jz 0x0006AB53
    if ((((c.eax >> 8) & 0xFF) & 0x40u) == 0) goto loc_0006AB53;  // 0006AB40 jz 0x0006AB53
    c.ecx = R32(c.esi + 0x38u);  // 0006AB42 mov ecx, [esi+0x38]
    CallAt(c, 0x0006A5C0, 0x0006AB4A);  // 0006AB45 call 0x0006A5C0
    c.ecx = R32(c.esi + 0x38u);  // 0006AB4A mov ecx, [esi+0x38]
    Push(c, c.eax);  // 0006AB4D push eax
    CallAt(c, 0x0006A560, 0x0006AB53);  // 0006AB4E call 0x0006A560
loc_0006AB53:
    c.ecx = c.esi;  // 0006AB53 mov ecx, esi
    CallAt(c, 0x0006A340, 0x0006AB5A);  // 0006AB55 call 0x0006A340
loc_0006AB5A:
    c.edi = R32(c.edi + 0x4u);  // 0006AB5A mov edi, [edi+0x04]
    if (c.edi != 0) goto loc_0006AB20;  // 0006AB5F jnz 0x0006AB20
    c.esi = Pop(c);  // 0006AB61 pop esi
loc_0006AB62:
    c.edi = Pop(c);  // 0006AB62 pop edi
    return Ret(c);  // 0006AB63 ret
}

// nglReleaseTextureSurfaces (0006ABE0): a texture's surfaces released and its surface table freed (each face's for a cube); a render target is passed on to 0x6AB70
void nglReleaseTextureSurfaces(X86Context& c) {
    Push(c, c.esi);  // 0006ABE0 push esi
    c.esi = c.ecx;  // 0006ABE1 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0006ABE3 mov eax, [esi+0x04]
    if ((((c.eax >> 8) & 0xFF) & 0x20u) != 0) {  // 0006ABE9 jz 0x0006ABF1
        c.esi = Pop(c);  // 0006ABEB pop esi
        return Jump(c, 0x0006AB70);  // 0006ABEC jmp 0x0006AB70
    }
    Push(c, c.edi);  // 0006ABF1 push edi
    c.edi = 0u;  // 0006ABF2 xor edi, edi
    if ((c.eax & 0x10000000u) == 0) goto loc_0006AC70;  // 0006ABF9 jz 0x0006AC70
    Push(c, c.ebx);  // 0006ABFB push ebx
    c.esp = c.esp;  // 0006ABFC lea esp, [esp]
loc_0006AC00:
    c.eax = R32(c.esi + 0x18u);  // 0006AC00 mov eax, [esi+0x18]
    c.ebx = 0u;  // 0006AC03 xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_0006AC38;  // 0006AC07 jbe 0x0006AC38
    c.esp = c.esp;  // 0006AC09 lea esp, [esp]
loc_0006AC10:
    c.eax = R32(c.esi + 0x34u);  // 0006AC10 mov eax, [esi+0x34]
    c.ecx = R32(c.edi + c.eax * 1);  // 0006AC13 mov ecx, [edi+eax*1]
    c.eax = R32(c.ecx + c.ebx * 4);  // 0006AC16 mov eax, [ecx+ebx*4]
    if (c.eax != 0) {  // 0006AC1B jz 0x0006AC30
        Push(c, c.eax);  // 0006AC1D push eax
        CallAt(c, 0x003E7EF0, 0x0006AC23);  // 0006AC1E call 0x003E7EF0
        c.edx = R32(c.esi + 0x34u);  // 0006AC23 mov edx, [esi+0x34]
        c.eax = R32(c.edi + c.edx * 1);  // 0006AC26 mov eax, [edi+edx*1]
        W32(c.eax + c.ebx * 4, 0x0u);  // 0006AC29 mov dword ptr [eax+ebx*4], 0x00
    }
    c.eax = R32(c.esi + 0x18u);  // 0006AC30 mov eax, [esi+0x18]
    c.ebx = c.ebx + 1u;  // 0006AC33 inc ebx
    if (c.ebx < c.eax) goto loc_0006AC10;  // 0006AC36 jb 0x0006AC10
loc_0006AC38:
    c.ecx = R32(c.esi + 0x34u);  // 0006AC38 mov ecx, [esi+0x34]
    c.edx = R32(c.edi + c.ecx * 1);  // 0006AC3B mov edx, [edi+ecx*1]
    Push(c, c.edx);  // 0006AC3E push edx
    CallAt(c, 0x000939B0, 0x0006AC44);  // 0006AC3F call 0x000939B0
    c.eax = R32(c.esi + 0x34u);  // 0006AC44 mov eax, [esi+0x34]
    W32(c.edi + c.eax * 1, 0x0u);  // 0006AC47 mov dword ptr [edi+eax*1], 0x00
    c.edi = c.edi + 0x4u;  // 0006AC4E add edi, 0x04
    c.esp = c.esp + 0x4u;  // 0006AC51 add esp, 0x04
    if (c.edi < 0x18u) goto loc_0006AC00;  // 0006AC57 jb 0x0006AC00
    c.ecx = R32(c.esi + 0x34u);  // 0006AC59 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 0006AC5C push ecx
    CallAt(c, 0x000939B0, 0x0006AC62);  // 0006AC5D call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0006AC62 add esp, 0x04
    c.ebx = Pop(c);  // 0006AC65 pop ebx
    c.edi = Pop(c);  // 0006AC66 pop edi
    W32(c.esi + 0x34u, 0x0u);  // 0006AC67 mov dword ptr [esi+0x34], 0x00
    c.esi = Pop(c);  // 0006AC6E pop esi
    return Ret(c);  // 0006AC6F ret
loc_0006AC70:
    c.eax = R32(c.esi + 0x18u);  // 0006AC70 mov eax, [esi+0x18]
    if (int32_t(c.eax) == 0) goto loc_0006AC99;  // 0006AC75 jbe 0x0006AC99
loc_0006AC77:
    c.edx = R32(c.esi + 0x34u);  // 0006AC77 mov edx, [esi+0x34]
    c.eax = R32(c.edx + c.edi * 4);  // 0006AC7A mov eax, [edx+edi*4]
    if (c.eax != 0) {  // 0006AC7F jz 0x0006AC91
        Push(c, c.eax);  // 0006AC81 push eax
        CallAt(c, 0x003E7EF0, 0x0006AC87);  // 0006AC82 call 0x003E7EF0
        c.eax = R32(c.esi + 0x34u);  // 0006AC87 mov eax, [esi+0x34]
        W32(c.eax + c.edi * 4, 0x0u);  // 0006AC8A mov dword ptr [eax+edi*4], 0x00
    }
    c.eax = R32(c.esi + 0x18u);  // 0006AC91 mov eax, [esi+0x18]
    c.edi = c.edi + 1u;  // 0006AC94 inc edi
    if (c.edi < c.eax) goto loc_0006AC77;  // 0006AC97 jb 0x0006AC77
loc_0006AC99:
    c.ecx = R32(c.esi + 0x34u);  // 0006AC99 mov ecx, [esi+0x34]
    Push(c, c.ecx);  // 0006AC9C push ecx
    CallAt(c, 0x000939B0, 0x0006ACA2);  // 0006AC9D call 0x000939B0
    c.esp = c.esp + 0x4u;  // 0006ACA2 add esp, 0x04
    c.edi = Pop(c);  // 0006ACA5 pop edi
    W32(c.esi + 0x34u, 0x0u);  // 0006ACA6 mov dword ptr [esi+0x34], 0x00
    c.esi = Pop(c);  // 0006ACAD pop esi
    return Ret(c);  // 0006ACAE ret
}

// nglFreeSceneRenderTargets (0006ACB0): the scene's render target textures' surfaces and memory freed (and their linked targets' too)
void nglFreeSceneRenderTargets(X86Context& c) {
    c.eax = R32(0x90259Cu);  // 0006ACB0 mov eax, [0x0090259C]
    Push(c, c.edi);  // 0006ACB5 push edi
    c.edi = R32(c.eax);  // 0006ACB6 mov edi, [eax]
    if (c.edi == 0) goto loc_0006ACF1;  // 0006ACBA jz 0x0006ACF1
    Push(c, c.esi);  // 0006ACBC push esi
    c.ecx = c.ecx;  // 0006ACBD lea ecx, [ecx]
loc_0006ACC0:
    c.esi = R32(c.edi);  // 0006ACC0 mov esi, [edi]
    if (c.esi == 0) goto loc_0006ACE9;  // 0006ACC4 jz 0x0006ACE9
    c.ecx = c.esi;  // 0006ACC6 mov ecx, esi
    CallAt(c, 0x0006ABE0, 0x0006ACCD);  // 0006ACC8 call 0x0006ABE0
    c.ecx = c.esi;  // 0006ACCD mov ecx, esi
    CallAt(c, 0x0006AB70, 0x0006ACD4);  // 0006ACCF call 0x0006AB70
    c.eax = R32(c.esi + 0x4u);  // 0006ACD4 mov eax, [esi+0x04]
    if ((((c.eax >> 8) & 0xFF) & 0x10u) == 0) goto loc_0006ACE9;  // 0006ACDA jz 0x0006ACE9
    if ((((c.eax >> 8) & 0xFF) & 0x40u) == 0) goto loc_0006ACE9;  // 0006ACDF jz 0x0006ACE9
    c.ecx = R32(c.esi + 0x38u);  // 0006ACE1 mov ecx, [esi+0x38]
    CallAt(c, 0x0006AB70, 0x0006ACE9);  // 0006ACE4 call 0x0006AB70
loc_0006ACE9:
    c.edi = R32(c.edi + 0x4u);  // 0006ACE9 mov edi, [edi+0x04]
    if (c.edi != 0) goto loc_0006ACC0;  // 0006ACEE jnz 0x0006ACC0
    c.esi = Pop(c);  // 0006ACF0 pop esi
loc_0006ACF1:
    c.edi = Pop(c);  // 0006ACF1 pop edi
    return Ret(c);  // 0006ACF2 ret
}

}  // namespace
}  // namespace

// ---- a2 round 12 ----
// agent 2, round 12: drafted by tools/decomp/draft.py and reviewed against the game's listing, written register
// for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r12.h), autotest.py and in
// play where reached.
namespace decomp {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST_a2_r12(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf_a2_r12(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity_a2_r12(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// nglUpdateFogTable (000728D0): rebuilds the fog table when the fog settings changed: the fog distances turned into the table's entries for each step and handed to the device fog setup (0x6A820, 0x6A900, 0x6A860)
void nglUpdateFogTable(X86Context& c) {
    c.ecx = R32(0x90259Cu);  // 000728D0 mov ecx, [0x0090259C]
    LoadSS(c, 0, R32(0x8A30FCu));  // 000728D6 movss xmm0, dword ptr [0x008A30FC]
    c.esp = c.esp - 0x14u;  // 000728DE sub esp, 0x14
    SetHigh8(c.eax, LahfOf_a2_r12(c.xmm[0].f[0], F(c.ecx + 0x388u)));  // 000728E8 lahf
    if (EvenParity_a2_r12(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000728EC jnp 0x00072900
        LoadSS(c, 0, R32(c.ecx + 0x388u));  // 000728EE movss xmm0, dword ptr [ecx+0x388]
        W32(0x8A30FCu, c.xmm[0].u[0]);  // 000728F6 movss [0x008A30FC], xmm0
        goto loc_00072977;  // 000728FE jmp 0x00072977
    }
    LoadSS(c, 0, R32(0x8A3100u));  // 00072900 movss xmm0, dword ptr [0x008A3100]
    SetHigh8(c.eax, LahfOf_a2_r12(c.xmm[0].f[0], F(c.ecx + 0x38Cu)));  // 0007290F lahf
    if (EvenParity_a2_r12(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00072913 jnp 0x00072927
        LoadSS(c, 0, R32(c.ecx + 0x38Cu));  // 00072915 movss xmm0, dword ptr [ecx+0x38C]
        W32(0x8A3100u, c.xmm[0].u[0]);  // 0007291D movss [0x008A3100], xmm0
        goto loc_00072977;  // 00072925 jmp 0x00072977
    }
    LoadSS(c, 0, R32(0x8A3104u));  // 00072927 movss xmm0, dword ptr [0x008A3104]
    SetHigh8(c.eax, LahfOf_a2_r12(c.xmm[0].f[0], F(c.ecx + 0x390u)));  // 00072936 lahf
    if (EvenParity_a2_r12(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0007293A jnp 0x0007294E
        LoadSS(c, 0, R32(c.ecx + 0x390u));  // 0007293C movss xmm0, dword ptr [ecx+0x390]
        W32(0x8A3104u, c.xmm[0].u[0]);  // 00072944 movss [0x008A3104], xmm0
        goto loc_00072977;  // 0007294C jmp 0x00072977
    }
    LoadSS(c, 0, R32(0x8A3108u));  // 0007294E movss xmm0, dword ptr [0x008A3108]
    SetHigh8(c.eax, LahfOf_a2_r12(c.xmm[0].f[0], F(c.ecx + 0x394u)));  // 0007295D lahf
    if (!EvenParity_a2_r12(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00072ACA;  // 00072961 jnp 0x00072ACA
    LoadSS(c, 0, R32(c.ecx + 0x394u));  // 00072967 movss xmm0, dword ptr [ecx+0x394]
    W32(0x8A3108u, c.xmm[0].u[0]);  // 0007296F movss [0x008A3108], xmm0
loc_00072977:
    c.eax = R32(0x902E70u);  // 00072977 mov eax, [0x00902E70]
    LoadSS(c, 0, R32(c.ecx + 0x388u));  // 0007297C movss xmm0, dword ptr [ecx+0x388]
    Push(c, c.ebx);  // 00072984 push ebx
    Push(c, c.ebp);  // 00072985 push ebp
    Push(c, c.esi);  // 00072986 push esi
    Push(c, c.edi);  // 00072987 push edi
    c.edi = R32(c.eax + 0x14u);  // 00072988 mov edi, [eax+0x14]
    c.edi = uint32_t(int32_t(c.edi) * int32_t(R32(c.eax + 0x10u)));  // 0007298B imul edi, [eax+0x10]
    c.esi = 0u;  // 0007298F xor esi, esi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00072991 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x38Cu));  // 00072997 movss xmm0, dword ptr [ecx+0x38C]
    Push(c, c.esi);  // 0007299F push esi
    Push(c, c.eax);  // 000729A0 push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000729A1 movss [esp+0x20], xmm0
    c.ebx = 0u;  // 000729A7 xor ebx, ebx
    CallAt(c, 0x0006A820, 0x000729AE);  // 000729A9 call 0x0006A820
    c.esp = c.esp + 0x8u;  // 000729AE add esp, 0x08
    c.ebp = 0u;  // 000729B1 xor ebp, ebp
    if (int32_t(c.edi) <= 0) goto loc_00072AB7;  // 000729B5 jle 0x00072AB7
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 000729BB cvtsi2ss xmm0, edi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000729BF movss [esp+0x10], xmm0
    goto loc_000729D0;  // 000729C5 jmp 0x000729D0
loc_000729D0:
    c.eax = R32(0x90259Cu);  // 000729D0 mov eax, [0x0090259C]
    LoadSS(c, 0, R32(c.eax + 0x3C8u));  // 000729D5 movss xmm0, dword ptr [eax+0x3C8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x3C4u);  // 000729DD subss xmm0, [eax+0x3C4]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.eax + 0x3C8u);  // 000729E5 divss xmm0, [eax+0x3C8]
    c.xmm[1].f[0] = float(int32_t(c.ebp));  // 000729ED cvtsi2ss xmm1, ebp
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x10u);  // 000729F1 divss xmm1, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 000729F7 mulss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 000729FB movss xmm1, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00072A03 subss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x3C4u));  // 00072A07 movss xmm0, dword ptr [eax+0x3C4]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00072A0F divss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 00072A13 movss xmm1, dword ptr [esp+0x14]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00072A1C jbe 0x00072A28
        LoadSS(c, 0, R32(c.eax + 0x390u));  // 00072A1E movss xmm0, dword ptr [eax+0x390]
        goto loc_00072A65;  // 00072A26 jmp 0x00072A65
    }
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 00072A28 movss xmm2, dword ptr [esp+0x18]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 00072A31 jbe 0x00072A3D
        LoadSS(c, 0, R32(c.eax + 0x394u));  // 00072A33 movss xmm0, dword ptr [eax+0x394]
        goto loc_00072A65;  // 00072A3B jmp 0x00072A65
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00072A3D subss xmm0, xmm1
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00072A41 subss xmm2, xmm1
    LoadSS(c, 1, R32(c.eax + 0x394u));  // 00072A45 movss xmm1, dword ptr [eax+0x394]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x390u);  // 00072A4D subss xmm1, [eax+0x390]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 00072A55 divss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] * c.xmm[1].f[0];  // 00072A59 mulss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.eax + 0x390u);  // 00072A5D addss xmm0, [eax+0x390]
loc_00072A65:
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB8Cu);  // 00072A65 mulss xmm0, [0x0083EB8C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00072A6D movss [esp+0x1C], xmm0
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 00072A73 fld [esp+0x1C]
    { ST_a2_r12(c, 0) = x87_round(c, ST_a2_r12(c, 0)); }  // 00072A77 frndint
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<uint32_t>(ea) = (uint32_t)x87_to_i32(c, ST_a2_r12(c, 0)); x87_pop(c); }  // 00072A79 fistp [esp+0x20]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x20u)));  // 00072A7D mov dl, byte ptr [esp+0x20]
    c.ecx = R32(0x902E70u);  // 00072A81 mov ecx, [0x00902E70]
    c.eax = 0u;  // 00072A87 xor eax, eax
    SetLow8(c.eax, (c.eax & 0xFF) | 0xFFu);  // 00072A89 or al, 0xFF
    SetLow8(c.eax, (c.eax & 0xFF) - (c.edx & 0xFF));  // 00072A8B sub al, dl
    Push(c, c.eax);  // 00072A8D push eax
    Push(c, c.esi);  // 00072A8E push esi
    Push(c, c.ebx);  // 00072A8F push ebx
    Push(c, c.ecx);  // 00072A90 push ecx
    CallAt(c, 0x0006A900, 0x00072A96);  // 00072A91 call 0x0006A900
    c.ecx = R32(0x902E70u);  // 00072A96 mov ecx, [0x00902E70]
    c.esp = c.esp + 0x10u;  // 00072A9C add esp, 0x10
    c.esi = c.esi + 1u;  // 00072A9F inc esi
    c.edx = 0u;  // 00072AA0 xor edx, edx
    c.eax = c.esi;  // 00072AA2 mov eax, esi
    { uint32_t ea = (uint32_t)(c.ecx + 0x14u); uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)kernel::G<uint32_t>(ea); if (!d) x86_trap(c, 0x72AA4, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x72AA4, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00072AA4 div [ecx+0x14]
    if (c.edx == 0) {  // 00072AA9 jnz 0x00072AAE
        c.ebx = c.ebx + 1u;  // 00072AAB inc ebx
        c.esi = 0u;  // 00072AAC xor esi, esi
    }
    c.ebp = c.ebp + 1u;  // 00072AAE inc ebp
    if (int32_t(c.ebp) < int32_t(c.edi)) goto loc_000729D0;  // 00072AB1 jl 0x000729D0
loc_00072AB7:
    c.edx = R32(0x902E70u);  // 00072AB7 mov edx, [0x00902E70]
    Push(c, c.edx);  // 00072ABD push edx
    CallAt(c, 0x0006A860, 0x00072AC3);  // 00072ABE call 0x0006A860
    c.esp = c.esp + 0x4u;  // 00072AC3 add esp, 0x04
    c.edi = Pop(c);  // 00072AC6 pop edi
    c.esi = Pop(c);  // 00072AC7 pop esi
    c.ebp = Pop(c);  // 00072AC8 pop ebp
    c.ebx = Pop(c);  // 00072AC9 pop ebx
loc_00072ACA:
    c.esp = c.esp + 0x14u;  // 00072ACA add esp, 0x14
    return Ret(c);  // 00072ACD ret
}

// nglInitRenderStates (00075ED0): puts the device in the engine's default render state: every render and texture stage state set (0x3E89F0 and the D3D setters) and the cached copies filled to match
void nglInitRenderStates(X86Context& c) {
    goto loc_00075ED0;
loc_00075780:
    Push(c, c.esi);  // 00075780 push esi
    c.esi = c.ecx;  // 00075781 mov esi, ecx
    c.eax = uint32_t(R8(c.esi));  // 00075783 movzx eax, byte ptr [esi]
    Push(c, c.edi);  // 00075786 push edi
    Push(c, c.eax);  // 00075787 push eax
    CallAt(c, 0x003E82B0, 0x0007578D);  // 00075788 call 0x003E82B0
    c.edi = R32(c.esi + 0x4u);  // 0007578D mov edi, [esi+0x04]
    c.edx = c.edi;  // 00075790 mov edx, edi
    c.ecx = 0x40374u;  // 00075792 mov ecx, 0x40374
    CallAt(c, 0x003E89F0, 0x0007579C);  // 00075797 call 0x003E89F0
    W32(0x3F8438u, c.edi);  // 0007579C mov [0x003F8438], edi
    c.edi = R32(c.esi + 0x8u);  // 000757A2 mov edi, [esi+0x08]
    c.edx = c.edi;  // 000757A5 mov edx, edi
    c.ecx = 0x40378u;  // 000757A7 mov ecx, 0x40378
    CallAt(c, 0x003E89F0, 0x000757B1);  // 000757AC call 0x003E89F0
    W32(0x3F843Cu, c.edi);  // 000757B1 mov [0x003F843C], edi
    c.edi = R32(c.esi + 0xCu);  // 000757B7 mov edi, [esi+0x0C]
    c.edx = c.edi;  // 000757BA mov edx, edi
    c.ecx = 0x40364u;  // 000757BC mov ecx, 0x40364
    CallAt(c, 0x003E89F0, 0x000757C6);  // 000757C1 call 0x003E89F0
    W32(0x3F8440u, c.edi);  // 000757C6 mov [0x003F8440], edi
    c.ecx = R32(c.esi + 0x10u);  // 000757CC mov ecx, [esi+0x10]
    Push(c, c.ecx);  // 000757CF push ecx
    CallAt(c, 0x003E8360, 0x000757D5);  // 000757D0 call 0x003E8360
    c.edi = R32(c.esi + 0x14u);  // 000757D5 mov edi, [esi+0x14]
    c.edx = c.edi;  // 000757D8 mov edx, edi
    c.ecx = 0x40368u;  // 000757DA mov ecx, 0x40368
    CallAt(c, 0x003E89F0, 0x000757E4);  // 000757DF call 0x003E89F0
    W32(0x3F8444u, c.edi);  // 000757E4 mov [0x003F8444], edi
    c.edi = R32(c.esi + 0x18u);  // 000757EA mov edi, [esi+0x18]
    c.edx = c.edi;  // 000757ED mov edx, edi
    c.ecx = 0x4036Cu;  // 000757EF mov ecx, 0x4036C
    CallAt(c, 0x003E89F0, 0x000757F9);  // 000757F4 call 0x003E89F0
    W32(0x3F8448u, c.edi);  // 000757F9 mov [0x003F8448], edi
    c.edi = R32(c.esi + 0x1Cu);  // 000757FF mov edi, [esi+0x1C]
    c.edx = c.edi;  // 00075802 mov edx, edi
    c.ecx = 0x40360u;  // 00075804 mov ecx, 0x40360
    CallAt(c, 0x003E89F0, 0x0007580E);  // 00075809 call 0x003E89F0
    W32(0x3F844Cu, c.edi);  // 0007580E mov [0x003F844C], edi
    c.eax = uint32_t(R8(c.esi + 0x20u));  // 00075814 movzx eax, byte ptr [esi+0x20]
    c.edi = R32(0x3F8320u);  // 00075818 mov edi, [0x003F8320]
    c.edi = c.edi | 0x900u;  // 0007581E or edi, 0x900
    W32(0x3F8320u, c.edi);  // 00075824 mov [0x003F8320], edi
    c.ecx = 0x100u;  // 0007582A mov ecx, 0x100
    c.edx = c.edi;  // 0007582F mov edx, edi
    c.edx = c.edx | c.ecx;  // 00075831 or edx, ecx
    W32(0x3F8500u, c.eax);  // 00075833 mov [0x003F8500], eax
    c.eax = uint32_t(R8(c.esi + 0x21u));  // 00075838 movzx eax, byte ptr [esi+0x21]
    W32(0x3F8320u, c.edx);  // 0007583C mov [0x003F8320], edx
    c.edi = c.edx;  // 00075842 mov edi, edx
    c.edi = c.edi | c.ecx;  // 00075844 or edi, ecx
    W32(0x3F8504u, c.eax);  // 00075846 mov [0x003F8504], eax
    c.eax = R32(c.esi + 0x24u);  // 0007584B mov eax, [esi+0x24]
    W32(0x3F8320u, c.edi);  // 0007584E mov [0x003F8320], edi
    c.edx = c.edi;  // 00075854 mov edx, edi
    c.edx = c.edx | c.ecx;  // 00075856 or edx, ecx
    c.edi = c.edx;  // 00075858 mov edi, edx
    W32(0x3F84F8u, c.eax);  // 0007585A mov [0x003F84F8], eax
    c.eax = R32(c.esi + 0x28u);  // 0007585F mov eax, [esi+0x28]
    W32(0x3F8320u, c.edx);  // 00075862 mov [0x003F8320], edx
    c.edi = c.edi | c.ecx;  // 00075868 or edi, ecx
    W32(0x3F84FCu, c.eax);  // 0007586A mov [0x003F84FC], eax
    c.eax = R32(c.esi + 0x2Cu);  // 0007586F mov eax, [esi+0x2C]
    W32(0x3F8320u, c.edi);  // 00075872 mov [0x003F8320], edi
    c.edx = c.edi;  // 00075878 mov edx, edi
    c.edx = c.edx | c.ecx;  // 0007587A or edx, ecx
    W32(0x3F8508u, c.eax);  // 0007587C mov [0x003F8508], eax
    c.eax = R32(c.esi + 0x30u);  // 00075881 mov eax, [esi+0x30]
    W32(0x3F8320u, c.edx);  // 00075884 mov [0x003F8320], edx
    c.edi = c.edx;  // 0007588A mov edi, edx
    W32(0x3F850Cu, c.eax);  // 0007588C mov [0x003F850C], eax
    c.eax = R32(c.esi + 0x34u);  // 00075891 mov eax, [esi+0x34]
    c.edi = c.edi | c.ecx;  // 00075894 or edi, ecx
    W32(0x3F8320u, c.edi);  // 00075896 mov [0x003F8320], edi
    W32(0x3F8510u, c.eax);  // 0007589C mov [0x003F8510], eax
    c.eax = R32(c.esi + 0x38u);  // 000758A1 mov eax, [esi+0x38]
    c.edx = c.edi;  // 000758A4 mov edx, edi
    c.edx = c.edx | c.ecx;  // 000758A6 or edx, ecx
    W32(0x3F8320u, c.edx);  // 000758A8 mov [0x003F8320], edx
    W32(0x3F8514u, c.eax);  // 000758AE mov [0x003F8514], eax
    c.edx = uint32_t(R8(c.esi + 0x3Cu));  // 000758B3 movzx edx, byte ptr [esi+0x3C]
    Push(c, c.edx);  // 000758B7 push edx
    CallAt(c, 0x003E87C0, 0x000758BD);  // 000758B8 call 0x003E87C0
    c.eax = R32(c.esi + 0x4Cu);  // 000758BD mov eax, [esi+0x4C]
    Push(c, c.eax);  // 000758C0 push eax
    CallAt(c, 0x003E8800, 0x000758C6);  // 000758C1 call 0x003E8800
    c.edi = uint32_t(R8(c.esi + 0x50u));  // 000758C6 movzx edi, byte ptr [esi+0x50]
    c.edx = c.edi;  // 000758CA mov edx, edi
    c.ecx = 0x40300u;  // 000758CC mov ecx, 0x40300
    CallAt(c, 0x003E89F0, 0x000758D6);  // 000758D1 call 0x003E89F0
    W32(0x3F8418u, c.edi);  // 000758D6 mov [0x003F8418], edi
    c.edi = R32(c.esi + 0x54u);  // 000758DC mov edi, [esi+0x54]
    c.edx = c.edi;  // 000758DF mov edx, edi
    c.ecx = 0x4033Cu;  // 000758E1 mov ecx, 0x4033C
    CallAt(c, 0x003E89F0, 0x000758EB);  // 000758E6 call 0x003E89F0
    W32(0x3F8410u, c.edi);  // 000758EB mov [0x003F8410], edi
    c.edi = R32(c.esi + 0x58u);  // 000758F1 mov edi, [esi+0x58]
    c.edx = c.edi;  // 000758F4 mov edx, edi
    c.ecx = 0x40340u;  // 000758F6 mov ecx, 0x40340
    CallAt(c, 0x003E89F0, 0x00075900);  // 000758FB call 0x003E89F0
    W32(0x3F841Cu, c.edi);  // 00075900 mov [0x003F841C], edi
    c.edi = uint32_t(R8(c.esi + 0x5Cu));  // 00075906 movzx edi, byte ptr [esi+0x5C]
    c.edx = c.edi;  // 0007590A mov edx, edi
    c.ecx = 0x40304u;  // 0007590C mov ecx, 0x40304
    CallAt(c, 0x003E89F0, 0x00075916);  // 00075911 call 0x003E89F0
    W32(0x3F8414u, c.edi);  // 00075916 mov [0x003F8414], edi
    c.edi = R32(c.esi + 0x60u);  // 0007591C mov edi, [esi+0x60]
    c.edx = c.edi;  // 0007591F mov edx, edi
    c.ecx = 0x40344u;  // 00075921 mov ecx, 0x40344
    CallAt(c, 0x003E89F0, 0x0007592B);  // 00075926 call 0x003E89F0
    W32(0x3F8420u, c.edi);  // 0007592B mov [0x003F8420], edi
    c.edi = R32(c.esi + 0x64u);  // 00075931 mov edi, [esi+0x64]
    c.edx = c.edi;  // 00075934 mov edx, edi
    c.ecx = 0x40348u;  // 00075936 mov ecx, 0x40348
    CallAt(c, 0x003E89F0, 0x00075940);  // 0007593B call 0x003E89F0
    W32(0x3F8424u, c.edi);  // 00075940 mov [0x003F8424], edi
    c.edi = R32(c.esi + 0x70u);  // 00075946 mov edi, [esi+0x70]
    c.edx = c.edi;  // 00075949 mov edx, edi
    c.ecx = 0x40350u;  // 0007594B mov ecx, 0x40350
    CallAt(c, 0x003E89F0, 0x00075955);  // 00075950 call 0x003E89F0
    W32(0x3F8450u, c.edi);  // 00075955 mov [0x003F8450], edi
    c.edi = uint32_t(R8(c.esi + 0x74u));  // 0007595B movzx edi, byte ptr [esi+0x74]
    c.edx = c.edi;  // 0007595F mov edx, edi
    c.ecx = 0x4035Cu;  // 00075961 mov ecx, 0x4035C
    CallAt(c, 0x003E89F0, 0x0007596B);  // 00075966 call 0x003E89F0
    W32(0x3F8428u, c.edi);  // 0007596B mov [0x003F8428], edi
    c.ecx = R32(c.esi + 0x78u);  // 00075971 mov ecx, [esi+0x78]
    Push(c, c.ecx);  // 00075974 push ecx
    CallAt(c, 0x003E8210, 0x0007597A);  // 00075975 call 0x003E8210
    c.edi = R32(c.esi + 0x7Cu);  // 0007597A mov edi, [esi+0x7C]
    c.edx = c.edi;  // 0007597D mov edx, edi
    c.ecx = 0x40354u;  // 0007597F mov ecx, 0x40354
    CallAt(c, 0x003E89F0, 0x00075989);  // 00075984 call 0x003E89F0
    W32(0x3F840Cu, c.edi);  // 00075989 mov [0x003F840C], edi
    c.edi = R32(c.esi + 0x84u);  // 0007598F mov edi, [esi+0x84]
    c.edx = c.edi;  // 00075995 mov edx, edi
    c.ecx = 0x40384u;  // 00075997 mov ecx, 0x40384
    CallAt(c, 0x003E89F0, 0x000759A1);  // 0007599C call 0x003E89F0
    W32(0x3F845Cu, c.edi);  // 000759A1 mov [0x003F845C], edi
    c.edi = R32(c.esi + 0x80u);  // 000759A7 mov edi, [esi+0x80]
    c.edx = c.edi;  // 000759AD mov edx, edi
    c.ecx = 0x40388u;  // 000759AF mov ecx, 0x40388
    CallAt(c, 0x003E89F0, 0x000759B9);  // 000759B4 call 0x003E89F0
    c.ecx = R32(0x3F8320u);  // 000759B9 mov ecx, [0x003F8320]
    W32(0x3F8460u, c.edi);  // 000759BF mov [0x003F8460], edi
    c.eax = uint32_t(R8(c.esi + 0x8Bu));  // 000759C5 movzx eax, byte ptr [esi+0x8B]
    c.ecx = c.ecx | 0x2000u;  // 000759CC or ecx, 0x2000
    W32(0x3F8320u, c.ecx);  // 000759D2 mov [0x003F8320], ecx
    W32(0x3F8498u, c.eax);  // 000759D8 mov [0x003F8498], eax
    c.edx = R32(c.esi + 0x8Cu);  // 000759DD mov edx, [esi+0x8C]
    Push(c, c.edx);  // 000759E3 push edx
    CallAt(c, 0x003E8090, 0x000759E9);  // 000759E4 call 0x003E8090
    c.edi = R32(c.esi + 0xA0u);  // 000759E9 mov edi, [esi+0xA0]
    c.edx = c.edi;  // 000759EF mov edx, edi
    c.ecx = 0x40358u;  // 000759F1 mov ecx, 0x40358
    CallAt(c, 0x003E89F0, 0x000759FB);  // 000759F6 call 0x003E89F0
    W32(0x3F8434u, c.edi);  // 000759FB mov [0x003F8434], edi
    c.eax = R32(c.esi + 0xA4u);  // 00075A01 mov eax, [esi+0xA4]
    Push(c, c.eax);  // 00075A07 push eax
    CallAt(c, 0x003E80F0, 0x00075A0D);  // 00075A08 call 0x003E80F0
    c.ecx = R32(c.esi + 0xA8u);  // 00075A0D mov ecx, [esi+0xA8]
    Push(c, c.ecx);  // 00075A13 push ecx
    CallAt(c, 0x003E88A0, 0x00075A19);  // 00075A14 call 0x003E88A0
    c.edi = R32(c.esi + 0xACu);  // 00075A19 mov edi, [esi+0xAC]
    c.edx = c.edi;  // 00075A1F mov edx, edi
    c.ecx = 0x4037Cu;  // 00075A21 mov ecx, 0x4037C
    CallAt(c, 0x003E89F0, 0x00075A2B);  // 00075A26 call 0x003E89F0
    W32(0x3F8430u, c.edi);  // 00075A2B mov [0x003F8430], edi
    c.edx = uint32_t(R8(c.esi + 0xC8u));  // 00075A31 movzx edx, byte ptr [esi+0xC8]
    Push(c, c.edx);  // 00075A38 push edx
    CallAt(c, 0x003E8010, 0x00075A3E);  // 00075A39 call 0x003E8010
    c.edi = uint32_t(R8(c.esi + 0xC9u));  // 00075A3E movzx edi, byte ptr [esi+0xC9]
    c.edx = c.edi;  // 00075A45 mov edx, edi
    c.ecx = 0x40310u;  // 00075A47 mov ecx, 0x40310
    CallAt(c, 0x003E89F0, 0x00075A51);  // 00075A4C call 0x003E89F0
    c.ecx = R32(0x3F8320u);  // 00075A51 mov ecx, [0x003F8320]
    W32(0x3F842Cu, c.edi);  // 00075A57 mov [0x003F842C], edi
    c.eax = uint32_t(R8(c.esi + 0xE6u));  // 00075A5D movzx eax, byte ptr [esi+0xE6]
    c.ecx = c.ecx | 0x3000u;  // 00075A64 or ecx, 0x3000
    W32(0x3F8320u, c.ecx);  // 00075A6A mov [0x003F8320], ecx
    W32(0x3F84C4u, c.eax);  // 00075A70 mov [0x003F84C4], eax
    c.edi = uint32_t(R8(c.esi + 0x90u));  // 00075A75 movzx edi, byte ptr [esi+0x90]
    c.edx = c.edi;  // 00075A7C mov edx, edi
    c.ecx = 0x40338u;  // 00075A7E mov ecx, 0x40338
    CallAt(c, 0x003E89F0, 0x00075A88);  // 00075A83 call 0x003E89F0
    c.eax = 0u;  // 00075A88 xor eax, eax
    W32(0x903C08u, c.eax);  // 00075A8A mov [0x00903C08], eax
    W32(0x903C0Cu, c.eax);  // 00075A8F mov [0x00903C0C], eax
    W32(0x903C10u, c.eax);  // 00075A94 mov [0x00903C10], eax
    W32(0x3F846Cu, c.edi);  // 00075A99 mov [0x003F846C], edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 00075A9F or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00075AA2 pop edi
    W32(c.esi + 0xE8u, 0x9u);  // 00075AA3 mov dword ptr [esi+0xE8], 0x09
    W32(c.esi + 0xECu, c.eax);  // 00075AAD mov [esi+0xEC], eax
    W32(c.esi + 0xF0u, c.eax);  // 00075AB3 mov [esi+0xF0], eax
    c.esi = Pop(c);  // 00075AB9 pop esi
    return Ret(c);  // 00075ABA ret
loc_00075ED0:
    LoadSS(c, 0, R32(0x83EB20u));  // 00075ED0 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[1] = X86Xmm{};  // 00075ED8 xorps xmm1, xmm1
    c.eax = 0u;  // 00075EDB xor eax, eax
    Push(c, c.esi);  // 00075EDD push esi
    c.esi = c.esi | 0xFFFFFFFFu;  // 00075EDE or esi, 0xFFFFFFFF
    c.edx = 0x1E00u;  // 00075EE1 mov edx, 0x1E00
    W32(c.ecx + 0x18u, c.esi);  // 00075EE6 mov [ecx+0x18], esi
    W32(c.ecx + 0x1Cu, c.esi);  // 00075EE9 mov [ecx+0x1C], esi
    W32(c.ecx + 0x4Cu, c.esi);  // 00075EEC mov [ecx+0x4C], esi
    W32(c.ecx + 0x8Cu, c.esi);  // 00075EEF mov [ecx+0x8C], esi
    c.esi = 0x1B02u;  // 00075EF5 mov esi, 0x1B02
    W32(c.ecx + 0x4u, c.edx);  // 00075EFA mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.edx);  // 00075EFD mov [ecx+0x08], edx
    W32(c.ecx + 0x10u, c.edx);  // 00075F00 mov [ecx+0x10], edx
    c.edx = 0x1u;  // 00075F03 mov edx, 0x01
    W32(c.ecx + 0xB0u, c.esi);  // 00075F08 mov [ecx+0xB0], esi
    W32(c.ecx + 0xA8u, c.esi);  // 00075F0E mov [ecx+0xA8], esi
    W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 00075F14 mov byte ptr [ecx], al
    W32(c.ecx + 0xCu, 0x207u);  // 00075F16 mov dword ptr [ecx+0x0C], 0x207
    W32(c.ecx + 0x14u, c.eax);  // 00075F1D mov [ecx+0x14], eax
    W8(c.ecx + 0x20u, uint8_t((c.eax & 0xFF)));  // 00075F20 mov byte ptr [ecx+0x20], al
    W32(c.ecx + 0x24u, c.xmm[0].u[0]);  // 00075F23 movss [ecx+0x24], xmm0
    W32(c.ecx + 0x28u, c.xmm[1].u[0]);  // 00075F28 movss [ecx+0x28], xmm1
    W32(c.ecx + 0x38u, c.xmm[0].u[0]);  // 00075F2D movss [ecx+0x38], xmm0
    W8(c.ecx + 0x21u, uint8_t((c.eax & 0xFF)));  // 00075F32 mov byte ptr [ecx+0x21], al
    W32(c.ecx + 0x2Cu, c.xmm[0].u[0]);  // 00075F35 movss [ecx+0x2C], xmm0
    W32(c.ecx + 0x30u, c.xmm[0].u[0]);  // 00075F3A movss [ecx+0x30], xmm0
    W32(c.ecx + 0x34u, c.xmm[0].u[0]);  // 00075F3F movss [ecx+0x34], xmm0
    W8(c.ecx + 0x3Cu, uint8_t((c.eax & 0xFF)));  // 00075F44 mov byte ptr [ecx+0x3C], al
    W32(c.ecx + 0x40u, c.eax);  // 00075F47 mov [ecx+0x40], eax
    W32(c.ecx + 0x44u, c.eax);  // 00075F4A mov [ecx+0x44], eax
    W32(c.ecx + 0x48u, c.eax);  // 00075F4D mov [ecx+0x48], eax
    W8(c.ecx + 0x50u, uint8_t((c.eax & 0xFF)));  // 00075F50 mov byte ptr [ecx+0x50], al
    W32(c.ecx + 0x54u, 0x204u);  // 00075F53 mov dword ptr [ecx+0x54], 0x204
    W32(c.ecx + 0x58u, 0x80u);  // 00075F5A mov dword ptr [ecx+0x58], 0x80
    W8(c.ecx + 0x5Cu, uint8_t((c.edx & 0xFF)));  // 00075F61 mov byte ptr [ecx+0x5C], dl
    W32(c.ecx + 0x60u, 0x302u);  // 00075F64 mov dword ptr [ecx+0x60], 0x302
    W32(c.ecx + 0x64u, 0x303u);  // 00075F6B mov dword ptr [ecx+0x64], 0x303
    W32(c.ecx + 0x68u, c.eax);  // 00075F72 mov [ecx+0x68], eax
    W32(c.ecx + 0x6Cu, c.eax);  // 00075F75 mov [ecx+0x6C], eax
    W32(c.ecx + 0x70u, 0x8006u);  // 00075F78 mov dword ptr [ecx+0x70], 0x8006
    W8(c.ecx + 0x74u, uint8_t((c.eax & 0xFF)));  // 00075F7F mov byte ptr [ecx+0x74], al
    W32(c.ecx + 0x78u, c.edx);  // 00075F82 mov [ecx+0x78], edx
    W32(c.ecx + 0x7Cu, 0x203u);  // 00075F85 mov dword ptr [ecx+0x7C], 0x203
    W32(c.ecx + 0x84u, c.xmm[1].u[0]);  // 00075F8C movss [ecx+0x84], xmm1
    W32(c.ecx + 0x80u, c.xmm[1].u[0]);  // 00075F94 movss [ecx+0x80], xmm1
    W8(c.ecx + 0x88u, uint8_t((c.eax & 0xFF)));  // 00075F9C mov byte ptr [ecx+0x88], al
    W8(c.ecx + 0x89u, uint8_t((c.eax & 0xFF)));  // 00075FA2 mov byte ptr [ecx+0x89], al
    W8(c.ecx + 0x8Au, uint8_t((c.eax & 0xFF)));  // 00075FA8 mov byte ptr [ecx+0x8A], al
    W8(c.ecx + 0x8Bu, uint8_t((c.eax & 0xFF)));  // 00075FAE mov byte ptr [ecx+0x8B], al
    W32(c.ecx + 0x94u, c.edx);  // 00075FB4 mov [ecx+0x94], edx
    W32(c.ecx + 0xA0u, 0x1010101u);  // 00075FBA mov dword ptr [ecx+0xA0], 0x1010101
    W8(c.ecx + 0xB4u, uint8_t((c.eax & 0xFF)));  // 00075FC4 mov byte ptr [ecx+0xB4], al
    W32(c.ecx + 0xA4u, c.eax);  // 00075FCA mov [ecx+0xA4], eax
    W32(c.ecx + 0xACu, 0x1D01u);  // 00075FD0 mov dword ptr [ecx+0xAC], 0x1D01
    W32(c.ecx + 0xCCu, 0x900u);  // 00075FDA mov dword ptr [ecx+0xCC], 0x900
    W32(c.ecx + 0xD0u, 0x200u);  // 00075FE4 mov dword ptr [ecx+0xD0], 0x200
    W32(c.ecx + 0xD4u, c.edx);  // 00075FEE mov [ecx+0xD4], edx
    W32(c.ecx + 0xD8u, c.xmm[0].u[0]);  // 00075FF4 movss [ecx+0xD8], xmm0
    W32(c.ecx + 0xDCu, 0x4u);  // 00075FFC mov dword ptr [ecx+0xDC], 0x04
    W8(c.ecx + 0xE0u, uint8_t((c.edx & 0xFF)));  // 00076006 mov byte ptr [ecx+0xE0], dl
    W8(c.ecx + 0xE1u, uint8_t((c.eax & 0xFF)));  // 0007600C mov byte ptr [ecx+0xE1], al
    W8(c.ecx + 0xE2u, uint8_t((c.edx & 0xFF)));  // 00076012 mov byte ptr [ecx+0xE2], dl
    W8(c.ecx + 0xE3u, uint8_t((c.eax & 0xFF)));  // 00076018 mov byte ptr [ecx+0xE3], al
    W8(c.ecx + 0xE4u, uint8_t((c.eax & 0xFF)));  // 0007601E mov byte ptr [ecx+0xE4], al
    W8(c.ecx + 0xE5u, uint8_t((c.edx & 0xFF)));  // 00076024 mov byte ptr [ecx+0xE5], dl
    W8(c.ecx + 0xC8u, uint8_t((c.eax & 0xFF)));  // 0007602A mov byte ptr [ecx+0xC8], al
    W8(c.ecx + 0xC9u, uint8_t((c.edx & 0xFF)));  // 00076030 mov byte ptr [ecx+0xC9], dl
    W8(c.ecx + 0xE6u, uint8_t((c.edx & 0xFF)));  // 00076036 mov byte ptr [ecx+0xE6], dl
    W8(c.ecx + 0x90u, uint8_t((c.edx & 0xFF)));  // 0007603C mov byte ptr [ecx+0x90], dl
    c.esi = Pop(c);  // 00076042 pop esi
    goto loc_00075780;  // 00076043 jmp 0x00075780
}

// nglAssemblePixelShader (00076120): (source, out): assembles a pixel shader from its text (0x4020AA, XGAssembleShader) after copying the text with a line count, and creates it
void nglAssemblePixelShader(X86Context& c) {
    c.eax = 0x2004u;  // 00076120 mov eax, 0x2004
    CallAt(c, 0x001F0FB0, 0x0007612A);  // 00076125 call 0x001F0FB0
    c.ecx = R32(c.esp + 0x200Cu);  // 0007612A mov ecx, [esp+0x200C]
    c.eax = c.esp + 0x2010u;  // 00076131 lea eax, [esp+0x2010]
    Push(c, c.eax);  // 00076138 push eax
    Push(c, c.ecx);  // 00076139 push ecx
    c.edx = c.esp + 0x100Cu;  // 0007613A lea edx, [esp+0x100C]
    Push(c, c.edx);  // 00076141 push edx
    CallAt(c, 0x001EEA95, 0x00076147);  // 00076142 call 0x001EEA95
    c.eax = R32(0x7BF670u);  // 00076147 mov eax, [0x007BF670]
    SetLow8(c.edx, uint32_t(R8(0x7BF678u)));  // 0007614C mov dl, byte ptr [0x007BF678]
    c.ecx = R32(0x7BF674u);  // 00076152 mov ecx, [0x007BF674]
    W32(c.esp + 0x10u, c.eax);  // 00076158 mov [esp+0x10], eax
    c.eax = c.esp + 0x1010u;  // 0007615C lea eax, [esp+0x1010]
    W8(c.esp + 0x18u, uint8_t((c.edx & 0xFF)));  // 00076163 mov byte ptr [esp+0x18], dl
    c.esp = c.esp + 0xCu;  // 00076167 add esp, 0x0C
    W32(c.esp + 0x8u, c.ecx);  // 0007616A mov [esp+0x08], ecx
    c.edx = c.eax;  // 0007616E mov edx, eax
loc_00076170:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00076170 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00076172 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00076170;  // 00076175 jnz 0x00076170
    Push(c, c.esi);  // 00076177 push esi
    Push(c, c.edi);  // 00076178 push edi
    c.edi = c.esp + 0xCu;  // 00076179 lea edi, [esp+0x0C]
    c.eax = c.eax - c.edx;  // 0007617D sub eax, edx
    c.edi = c.edi - 1u;  // 0007617F dec edi
loc_00076180:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 00076180 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 00076183 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_00076180;  // 00076186 jnz 0x00076180
    c.ecx = c.eax;  // 00076188 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 0007618A shr ecx, 0x02
    c.esi = c.edx;  // 0007618D mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 0007618F rep movsd
    c.ecx = c.eax;  // 00076191 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 00076193 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00076196 rep movsb
    c.eax = c.esp + 0xCu;  // 00076198 lea eax, [esp+0x0C]
    c.edi = Pop(c);  // 0007619C pop edi
    c.edx = c.eax + 0x1u;  // 0007619D lea edx, [eax+0x01]
    c.esi = Pop(c);  // 000761A0 pop esi
loc_000761A1:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000761A1 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 000761A3 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_000761A1;  // 000761A6 jnz 0x000761A1
    Push(c, 0x0u);  // 000761A8 push 0x00
    Push(c, 0x0u);  // 000761AA push 0x00
    Push(c, 0x0u);  // 000761AC push 0x00
    Push(c, 0x0u);  // 000761AE push 0x00
    Push(c, 0x0u);  // 000761B0 push 0x00
    c.ecx = c.esp + 0x14u;  // 000761B2 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 000761B6 push ecx
    Push(c, 0x0u);  // 000761B7 push 0x00
    Push(c, 0x20000u);  // 000761B9 push 0x20000
    c.eax = c.eax - c.edx;  // 000761BE sub eax, edx
    Push(c, c.eax);  // 000761C0 push eax
    c.edx = c.esp + 0x28u;  // 000761C1 lea edx, [esp+0x28]
    Push(c, c.edx);  // 000761C5 push edx
    Push(c, 0x82DFEBu);  // 000761C6 push 0x82DFEB
    CallAt(c, 0x004020AA, 0x000761D0);  // 000761CB call 0x004020AA
    c.eax = R32(c.esp);  // 000761D0 mov eax, [esp]
    c.ecx = R32(c.eax + 0x4u);  // 000761D3 mov ecx, [eax+0x04]
    c.edx = R32(c.esp + 0x2008u);  // 000761D6 mov edx, [esp+0x2008]
    W32(c.edx, c.ecx);  // 000761DD mov [edx], ecx
    c.esp = c.esp + 0x2004u;  // 000761DF add esp, 0x2004
    return Ret(c);  // 000761E5 ret
}

// nglAssembleVertexShader (00076220): (source, out): assembles a vertex shader from its text (0x4020AA), with the declaration prefix (0x7BF69C) added, and creates it
void nglAssembleVertexShader(X86Context& c) {
    uint32_t ua = 0;
    c.eax = 0x2084u;  // 00076220 mov eax, 0x2084
    CallAt(c, 0x001F0FB0, 0x0007622A);  // 00076225 call 0x001F0FB0
    Push(c, c.ebx);  // 0007622A push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x2094u)));  // 0007622B mov bl, byte ptr [esp+0x2094]
    ua = (c.ebx & 0xFF);
    Push(c, c.esi);  // 00076234 push esi
    Push(c, c.edi);  // 00076235 push edi
    if (ua != 0) {  // 00076236 jz 0x0007623F
        W8(c.esp + 0x10u, uint8_t(0x0u));  // 00076238 mov byte ptr [esp+0x10], 0x00
        goto loc_00076251;  // 0007623D jmp 0x00076251
    }
    c.eax = c.esp + 0x10u;  // 0007623F lea eax, [esp+0x10]
    Push(c, 0x7BF69Cu);  // 00076243 push 0x7BF69C
    Push(c, c.eax);  // 00076248 push eax
    CallAt(c, 0x001EE901, 0x0007624E);  // 00076249 call 0x001EE901
    c.esp = c.esp + 0x8u;  // 0007624E add esp, 0x08
loc_00076251:
    c.edx = R32(c.esp + 0x20A0u);  // 00076251 mov edx, [esp+0x20A0]
    c.ecx = c.esp + 0x20A4u;  // 00076258 lea ecx, [esp+0x20A4]
    Push(c, c.ecx);  // 0007625F push ecx
    Push(c, c.edx);  // 00076260 push edx
    c.eax = c.esp + 0x1098u;  // 00076261 lea eax, [esp+0x1098]
    Push(c, c.eax);  // 00076268 push eax
    CallAt(c, 0x001EEA95, 0x0007626E);  // 00076269 call 0x001EEA95
    c.ecx = 0x7u;  // 0007626E mov ecx, 0x07
    c.esi = 0x7BF67Cu;  // 00076273 mov esi, 0x7BF67C
    c.edi = c.esp + 0x9Cu;  // 00076278 lea edi, [esp+0x9C]
    x86_rep_movs(c, kernel::g_base, 4);  // 0007627F rep movsd
    c.eax = c.esp + 0x109Cu;  // 00076281 lea eax, [esp+0x109C]
    c.esp = c.esp + 0xCu;  // 00076288 add esp, 0x0C
    { int32_t d = c.df ? -1 : 1; kernel::G<uint8_t>(c.edi) = kernel::G<uint8_t>(c.esi); c.esi += d; c.edi += d; }  // 0007628B movsb
    c.edx = c.eax;  // 0007628C mov edx, eax
    c.edi = c.edi;  // 0007628E mov edi, edi
loc_00076290:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00076290 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00076292 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00076290;  // 00076295 jnz 0x00076290
    c.edi = c.esp + 0x90u;  // 00076297 lea edi, [esp+0x90]
    c.eax = c.eax - c.edx;  // 0007629E sub eax, edx
    c.edi = c.edi - 1u;  // 000762A0 dec edi
loc_000762A1:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 000762A1 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 000762A4 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_000762A1;  // 000762A7 jnz 0x000762A1
    c.ecx = c.eax;  // 000762A9 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 000762AB shr ecx, 0x02
    c.esi = c.edx;  // 000762AE mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 000762B0 rep movsd
    c.ecx = c.eax;  // 000762B2 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 000762B4 and ecx, 0x03
    ua = (c.ebx & 0xFF);
    x86_rep_movs(c, kernel::g_base, 1);  // 000762B9 rep movsb
    if (ua != 0) goto loc_000762EC;  // 000762BB jnz 0x000762EC
    c.eax = c.esp + 0x10u;  // 000762BD lea eax, [esp+0x10]
    c.edx = c.eax;  // 000762C1 mov edx, eax
loc_000762C3:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000762C3 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 000762C5 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_000762C3;  // 000762C8 jnz 0x000762C3
    c.edi = c.esp + 0x90u;  // 000762CA lea edi, [esp+0x90]
    c.eax = c.eax - c.edx;  // 000762D1 sub eax, edx
    c.edi = c.edi - 1u;  // 000762D3 dec edi
loc_000762D4:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 000762D4 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 000762D7 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_000762D4;  // 000762DA jnz 0x000762D4
    c.ecx = c.eax;  // 000762DC mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 000762DE shr ecx, 0x02
    c.esi = c.edx;  // 000762E1 mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 000762E3 rep movsd
    c.ecx = c.eax;  // 000762E5 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 000762E7 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 000762EA rep movsb
loc_000762EC:
    c.edi = Pop(c);  // 000762EC pop edi
    c.eax = c.esp + 0x8Cu;  // 000762ED lea eax, [esp+0x8C]
    c.esi = Pop(c);  // 000762F4 pop esi
    c.edx = c.eax + 0x1u;  // 000762F5 lea edx, [eax+0x01]
    c.ebx = Pop(c);  // 000762F8 pop ebx
    c.esp = c.esp;  // 000762F9 lea esp, [esp]
loc_00076300:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00076300 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00076302 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00076300;  // 00076305 jnz 0x00076300
    Push(c, 0x0u);  // 00076307 push 0x00
    Push(c, 0x0u);  // 00076309 push 0x00
    Push(c, 0x0u);  // 0007630B push 0x00
    Push(c, 0x0u);  // 0007630D push 0x00
    Push(c, 0x0u);  // 0007630F push 0x00
    c.ecx = c.esp + 0x14u;  // 00076311 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00076315 push ecx
    Push(c, 0x0u);  // 00076316 push 0x00
    Push(c, 0x20000u);  // 00076318 push 0x20000
    c.eax = c.eax - c.edx;  // 0007631D sub eax, edx
    Push(c, c.eax);  // 0007631F push eax
    c.edx = c.esp + 0xA8u;  // 00076320 lea edx, [esp+0xA8]
    Push(c, c.edx);  // 00076327 push edx
    Push(c, 0x82DFEBu);  // 00076328 push 0x82DFEB
    CallAt(c, 0x004020AA, 0x00076332);  // 0007632D call 0x004020AA
    c.eax = R32(c.esp);  // 00076332 mov eax, [esp]
    c.ecx = R32(c.eax + 0x4u);  // 00076335 mov ecx, [eax+0x04]
    c.eax = R32(c.esp + 0x208Cu);  // 00076338 mov eax, [esp+0x208C]
    c.edx = R32(c.esp + 0x2088u);  // 0007633F mov edx, [esp+0x2088]
    W32(c.eax, c.ecx);  // 00076346 mov [eax], ecx
    W32(c.eax + 0x4u, c.edx);  // 00076348 mov [eax+0x04], edx
    c.esp = c.esp + 0x2084u;  // 0007634B add esp, 0x2084
    return Ret(c);  // 00076351 ret
}

// nglInitMultisample (00078500): chooses the multisample type from the settings and the screen size and sets the matching render states (0x3E87C0, 0x64300)
void nglInitMultisample(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00078500 push ebp
    c.ebp = c.esp;  // 00078501 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00078503 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 00078506 sub esp, 0x18
    ua = R32(0x902890u); ub = 0x780u;
    Push(c, c.ebx);  // 00078513 push ebx
    Push(c, c.esi);  // 00078514 push esi
    c.esi = R32(c.ebp + 0x8u);  // 00078515 mov esi, [ebp+0x08]
    if (ua != ub) goto loc_00078527;  // 00078518 jnz 0x00078527
    if (c.esi == 0x11u) goto loc_00078527;  // 0007851D jz 0x00078527
    SetLow8(c.eax, 0u);  // 0007851F xor al, al
    c.esi = Pop(c);  // 00078521 pop esi
    c.ebx = Pop(c);  // 00078522 pop ebx
    c.esp = c.ebp;  // 00078523 mov esp, ebp
    c.ebp = Pop(c);  // 00078525 pop ebp
    return Ret(c);  // 00078526 ret
loc_00078527:
    ua = c.esi; ub = 0x1022u;
    c.ebx = 0x1u;  // 0007852D mov ebx, 0x01
    if (int32_t(ua) > int32_t(ub)) goto loc_00078629;  // 00078532 jnle 0x00078629
    if (ua == ub) goto loc_000785F7;  // 00078538 jz 0x000785F7
    if (c.esi != 0x11u) {  // 00078541 jz 0x00078581
        if (c.esi != 0x1021u) goto loc_0007863D;  // 00078549 jnz 0x0007863D
        LoadSS(c, 1, R32(0x83EB20u));  // 0007854F movss xmm1, dword ptr [0x0083EB20]
        LoadSS(c, 0, R32(0x83F004u));  // 00078557 movss xmm0, dword ptr [0x0083F004]
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0007855F movss [esp+0x1C], xmm1
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00078565 movss [esp+0x18], xmm0
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0007856B movss [esp+0x14], xmm1
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00078571 movss [esp+0x10], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00078577 movaps xmm0, [esp+0x10]
        goto loc_00078757;  // 0007857C jmp 0x00078757
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 00078581 movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(0x7BF1C0u));  // 00078589 movss xmm1, dword ptr [0x007BF1C0]
    { uint32_t ea = (uint32_t)(0x7BF9B0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00078591 movaps xmm2, [0x007BF9B0]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00078598 movss [esp+0x18], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0007859E movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000785A4 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000785AA movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000785B0 movaps xmm1, [esp+0x10]
    c.xmm[3] = c.xmm[1];  // 000785B5 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 000785B8 shufps xmm3, xmm2, 0x0A
    { X86Xmm a = c.xmm[1], b = c.xmm[3]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[2]; }  // 000785BC shufps xmm1, xmm3, 0x84
    { uint32_t ea = (uint32_t)(0x903C70u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 000785C0 movaps [0x00903C70], xmm1
    W32(0x8A3510u, c.xmm[0].u[0]);  // 000785C7 movss [0x008A3510], xmm0
    W32(0x8A3514u, c.xmm[0].u[0]);  // 000785CF movss [0x008A3514], xmm0
loc_000785D7:
    SetLow8(c.eax, uint32_t(R8(0x902F44u)));  // 000785D7 mov al, byte ptr [0x00902F44]
    if ((c.eax & 0xFF) == 0) goto loc_00078711;  // 000785DE jz 0x00078711
    Push(c, 0x0u);  // 000785E4 push 0x00
    CallAt(c, 0x003E87C0, 0x000785EB);  // 000785E6 call 0x003E87C0
    W8(0x902F44u, uint8_t(0x0u));  // 000785EB mov byte ptr [0x00902F44], 0x00
    goto loc_00078711;  // 000785F2 jmp 0x00078711
loc_000785F7:
    LoadSS(c, 0, R32(0x83EB20u));  // 000785F7 movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(0x83F004u));  // 000785FF movss xmm1, dword ptr [0x0083F004]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00078607 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0007860D movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00078613 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00078619 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 0007861F movaps xmm0, [esp+0x10]
    goto loc_000786CC;  // 00078624 jmp 0x000786CC
loc_00078629:
    if (c.esi == 0x1121u) goto loc_0007872A;  // 0007862F jz 0x0007872A
    if (c.esi == 0x1222u) goto loc_0007869F;  // 0007863B jz 0x0007869F
loc_0007863D:
    LoadSS(c, 0, R32(0x83EB20u));  // 0007863D movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(0x7BF1C0u));  // 00078645 movss xmm1, dword ptr [0x007BF1C0]
    { uint32_t ea = (uint32_t)(0x7BF9B0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 0007864D movaps xmm2, [0x007BF9B0]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00078654 movss [esp+0x18], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0007865A movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00078660 movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00078666 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 0007866C movaps xmm1, [esp+0x10]
    c.xmm[3] = c.xmm[1];  // 00078671 movaps xmm3, xmm1
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 00078674 shufps xmm3, xmm2, 0x0A
    { X86Xmm a = c.xmm[1], b = c.xmm[3]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[1]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[2]; }  // 00078678 shufps xmm1, xmm3, 0x84
    c.esi = 0x11u;  // 0007867C mov esi, 0x11
    { uint32_t ea = (uint32_t)(0x903C70u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 00078681 movaps [0x00903C70], xmm1
    W32(0x8A3510u, c.xmm[0].u[0]);  // 00078688 movss [0x008A3510], xmm0
    W32(0x8A3514u, c.xmm[0].u[0]);  // 00078690 movss [0x008A3514], xmm0
    SetLow8(c.ebx, 0u);  // 00078698 xor bl, bl
    goto loc_000785D7;  // 0007869A jmp 0x000785D7
loc_0007869F:
    LoadSS(c, 0, R32(0x83EB20u));  // 0007869F movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(0x83F004u));  // 000786A7 movss xmm1, dword ptr [0x0083F004]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 000786AF movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 000786B5 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000786BB movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000786C1 movss [esp+0x10], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 000786C7 movaps xmm0, [esp+0x10]
loc_000786CC:
    { uint32_t ea = (uint32_t)(0x7BF9B0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 000786CC movaps xmm1, [0x007BF9B0]
    c.xmm[2] = c.xmm[0];  // 000786D3 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[1]; c.xmm[2].u[0] = a.u[2]; c.xmm[2].u[1] = a.u[2]; c.xmm[2].u[2] = b.u[0]; c.xmm[2].u[3] = b.u[0]; }  // 000786D6 shufps xmm2, xmm1, 0x0A
    { X86Xmm a = c.xmm[0], b = c.xmm[2]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 000786DA shufps xmm0, xmm2, 0x84
    { uint32_t ea = (uint32_t)(0x903C70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 000786DE movaps [0x00903C70], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 000786E5 movss xmm0, dword ptr [0x0083EBA8]
    W32(0x8A3510u, c.xmm[0].u[0]);  // 000786ED movss [0x008A3510], xmm0
    W32(0x8A3514u, c.xmm[0].u[0]);  // 000786F5 movss [0x008A3514], xmm0
loc_000786FD:
    if (uint32_t(R8(0x902F44u)) == (c.ebx & 0xFF)) goto loc_00078711;  // 00078703 jz 0x00078711
    Push(c, c.ebx);  // 00078705 push ebx
    CallAt(c, 0x003E87C0, 0x0007870B);  // 00078706 call 0x003E87C0
    W8(0x902F44u, uint8_t((c.ebx & 0xFF)));  // 0007870B mov byte ptr [0x00902F44], bl
loc_00078711:
    W32(0x8A3518u, c.esi);  // 00078711 mov [0x008A3518], esi
    W32(0x902760u, c.esi);  // 00078717 mov [0x00902760], esi
    CallAt(c, 0x00064300, 0x00078722);  // 0007871D call 0x00064300
    c.esi = Pop(c);  // 00078722 pop esi
    SetLow8(c.eax, (c.ebx & 0xFF));  // 00078723 mov al, bl
    c.ebx = Pop(c);  // 00078725 pop ebx
    c.esp = c.ebp;  // 00078726 mov esp, ebp
    c.ebp = Pop(c);  // 00078728 pop ebp
    return Ret(c);  // 00078729 ret
loc_0007872A:
    LoadSS(c, 1, R32(0x83EB20u));  // 0007872A movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 0, R32(0x83F004u));  // 00078732 movss xmm0, dword ptr [0x0083F004]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0007873A movss [esp+0x1C], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00078740 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00078746 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 0007874C movss [esp+0x10], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 00078752 movaps xmm0, [esp+0x10]
loc_00078757:
    { uint32_t ea = (uint32_t)(0x7BF9B0u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 00078757 movaps xmm2, [0x007BF9B0]
    c.xmm[3] = c.xmm[0];  // 0007875E movaps xmm3, xmm0
    { X86Xmm a = c.xmm[3], b = c.xmm[2]; c.xmm[3].u[0] = a.u[2]; c.xmm[3].u[1] = a.u[2]; c.xmm[3].u[2] = b.u[0]; c.xmm[3].u[3] = b.u[0]; }  // 00078761 shufps xmm3, xmm2, 0x0A
    { X86Xmm a = c.xmm[0], b = c.xmm[3]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[1]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[2]; }  // 00078765 shufps xmm0, xmm3, 0x84
    { uint32_t ea = (uint32_t)(0x903C70u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 00078769 movaps [0x00903C70], xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 00078770 movss xmm0, dword ptr [0x0083EBA8]
    W32(0x8A3510u, c.xmm[0].u[0]);  // 00078778 movss [0x008A3510], xmm0
    W32(0x8A3514u, c.xmm[1].u[0]);  // 00078780 movss [0x008A3514], xmm1
    goto loc_000786FD;  // 00078788 jmp 0x000786FD
}

// nglParseDDSPalette (00079020): (data, out): reads a DDS file's palette: checks the "DDS " magic (0x7C04C0), allocates the palette (0x93950), copies its entries in a loop and creates the device palette (0x7B220, 0x7B250)
void nglParseDDSPalette(X86Context& c) {
    Push(c, c.ebp);  // 00079020 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00079021 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00079025 push esi
    c.esi = R32(c.ebp + 0x128u);  // 00079026 mov esi, [ebp+0x128]
    Push(c, 0x4u);  // 0007902C push 0x04
    c.eax = c.esi + 0x10u;  // 0007902E lea eax, [esi+0x10]
    Push(c, 0x7C04C0u);  // 00079031 push 0x7C04C0
    Push(c, c.esi);  // 00079036 push esi
    W32(c.ebp + 0x134u, c.esi);  // 00079037 mov [ebp+0x134], esi
    W32(c.ebp + 0x138u, c.eax);  // 0007903D mov [ebp+0x138], eax
    CallAt(c, 0x001EEAF0, 0x00079048);  // 00079043 call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 00079048 add esp, 0x0C
    if (c.eax == 0) {  // 0007904D jnz 0x00079055
        if (R32(c.esi + 0x4u) == 0x1u) goto loc_0007905A;  // 00079053 jz 0x0007905A
    }
    c.esi = Pop(c);  // 00079055 pop esi
    SetLow8(c.eax, 0u);  // 00079056 xor al, al
    c.ebp = Pop(c);  // 00079058 pop ebp
    return Ret(c);  // 00079059 ret
loc_0007905A:
    c.ecx = uint32_t(R16(c.esi + 0x8u));  // 0007905A movzx ecx, word ptr [esi+0x08]
    Push(c, c.ebx);  // 0007905E push ebx
    Push(c, c.edi);  // 0007905F push edi
    Push(c, 0x0u);  // 00079060 push 0x00
    c.ecx = c.ecx << 2u;  // 00079062 shl ecx, 0x02
    Push(c, 0x4u);  // 00079065 push 0x04
    Push(c, c.ecx);  // 00079067 push ecx
    CallAt(c, 0x00093950, 0x0007906D);  // 00079068 call 0x00093950
    W32(c.ebp + 0x13Cu, c.eax);  // 0007906D mov [ebp+0x13C], eax
    c.eax = R32(c.ebp + 0x138u);  // 00079073 mov eax, [ebp+0x138]
    c.ebx = c.eax;  // 00079079 mov ebx, eax
    c.esp = c.esp + 0xCu;  // 0007907B add esp, 0x0C
    c.ebx = c.ebx & 0x3Fu;  // 0007907E and ebx, 0x3F
    if (c.ebx != 0) {  // 00079081 jz 0x0007908C
        c.edx = 0x40u;  // 00079083 mov edx, 0x40
        c.edx = c.edx - c.ebx;  // 00079088 sub edx, ebx
        c.ebx = c.edx;  // 0007908A mov ebx, edx
    }
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0xFu)));  // 0007908C mov cl, byte ptr [esi+0x0F]
    if ((c.ecx & 0xFF) == 0) {  // 00079091 jnz 0x000790AE
        c.ecx = uint32_t(R16(c.esi + 0xCu));  // 00079093 movzx ecx, word ptr [esi+0x0C]
        c.edx = uint32_t(R16(c.esi + 0x8u));  // 00079097 movzx edx, word ptr [esi+0x08]
        c.ecx = uint32_t(int32_t(c.ecx) * int32_t(c.edx));  // 0007909B imul ecx, edx
        Push(c, c.ecx);  // 0007909E push ecx
        c.eax = c.eax + c.ebx;  // 0007909F add eax, ebx
        Push(c, c.eax);  // 000790A1 push eax
        CallAt(c, 0x0007B220, 0x000790A7);  // 000790A2 call 0x0007B220
        c.esp = c.esp + 0x8u;  // 000790A7 add esp, 0x08
        W8(c.esi + 0xFu, uint8_t(0x1u));  // 000790AA mov byte ptr [esi+0x0F], 0x01
    }
    c.edi = 0u;  // 000790AE xor edi, edi
    if (uint32_t(R16(c.esi + 0x8u)) <= (c.edi & 0xFFFF)) goto loc_000790EE;  // 000790B4 jbe 0x000790EE
    goto loc_000790C0;  // 000790B6 jmp 0x000790C0
loc_000790C0:
    c.eax = uint32_t(R16(c.esi + 0xAu));  // 000790C0 movzx eax, word ptr [esi+0x0A]
    c.ecx = R32(c.ebp + 0x138u);  // 000790C4 mov ecx, [ebp+0x138]
    c.eax = uint32_t(int32_t(c.eax) * int32_t(c.edi));  // 000790CA imul eax, edi
    c.eax = c.eax + c.ecx;  // 000790CD add eax, ecx
    c.ecx = R32(c.ebp + 0x13Cu);  // 000790CF mov ecx, [ebp+0x13C]
    c.eax = c.eax + c.ebx;  // 000790D5 add eax, ebx
    Push(c, c.eax);  // 000790D7 push eax
    c.edx = c.ecx + c.edi * 4;  // 000790D8 lea edx, [ecx+edi*4]
    Push(c, c.edx);  // 000790DB push edx
    Push(c, c.esi);  // 000790DC push esi
    CallAt(c, 0x0007B250, 0x000790E2);  // 000790DD call 0x0007B250
    c.eax = uint32_t(R16(c.esi + 0x8u));  // 000790E2 movzx eax, word ptr [esi+0x08]
    c.esp = c.esp + 0xCu;  // 000790E6 add esp, 0x0C
    c.edi = c.edi + 1u;  // 000790E9 inc edi
    if (c.edi < c.eax) goto loc_000790C0;  // 000790EC jb 0x000790C0
loc_000790EE:
    c.edi = Pop(c);  // 000790EE pop edi
    c.ebx = Pop(c);  // 000790EF pop ebx
    c.esi = Pop(c);  // 000790F0 pop esi
    SetLow8(c.eax, 0x1u);  // 000790F1 mov al, 0x01
    c.ebp = Pop(c);  // 000790F3 pop ebp
    return Ret(c);  // 000790F4 ret
}

// nglDumpSceneMeshes (00079950): prints every mesh of the scene list to the dump file (nglDumpPrintf): its name, matrix rows, bounds and sections
void nglDumpSceneMeshes(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00079950 push ebp
    c.ebp = c.esp;  // 00079951 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00079953 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 00079956 sub esp, 0x34
    Push(c, c.ebx);  // 00079959 push ebx
    Push(c, c.esi);  // 0007995A push esi
    c.esi = R32(c.ebp + 0x8u);  // 0007995B mov esi, [ebp+0x08]
    ua = R32(c.esi + 0x4u); ub = 0x20000u;
    Push(c, c.edi);  // 00079965 push edi
    if ((ua & ub) != 0) goto loc_00079CD0;  // 00079966 jnz 0x00079CD0
    c.eax = R32(0x903D5Cu);  // 0007996C mov eax, [0x00903D5C]
    Push(c, 0x82D288u);  // 00079971 push 0x82D288
    Push(c, c.eax);  // 00079976 push eax
    CallAt(c, 0x0007B810, 0x0007997C);  // 00079977 call 0x0007B810
    c.eax = R32(c.esi + 0x34u);  // 0007997C mov eax, [esi+0x34]
    c.edx = R32(0x903D5Cu);  // 0007997F mov edx, [0x00903D5C]
    c.ecx = c.eax + 0x20u;  // 00079985 lea ecx, [eax+0x20]
    Push(c, c.ecx);  // 00079988 push ecx
    c.eax = c.eax + 0x4u;  // 00079989 add eax, 0x04
    Push(c, c.eax);  // 0007998C push eax
    Push(c, 0x7C0900u);  // 0007998D push 0x7C0900
    Push(c, c.edx);  // 00079992 push edx
    CallAt(c, 0x0007B810, 0x00079998);  // 00079993 call 0x0007B810
    c.eax = R32(0x903D5Cu);  // 00079998 mov eax, [0x00903D5C]
    Push(c, 0x82D288u);  // 0007999D push 0x82D288
    Push(c, c.eax);  // 000799A2 push eax
    CallAt(c, 0x0007B810, 0x000799A8);  // 000799A3 call 0x0007B810
    c.ecx = R32(c.esi);  // 000799A8 mov ecx, [esi]
    c.edx = R32(0x903D5Cu);  // 000799AA mov edx, [0x00903D5C]
    c.ecx = c.ecx + 0x4u;  // 000799B0 add ecx, 0x04
    Push(c, c.ecx);  // 000799B3 push ecx
    Push(c, 0x7C08F4u);  // 000799B4 push 0x7C08F4
    Push(c, c.edx);  // 000799B9 push edx
    CallAt(c, 0x0007B810, 0x000799BF);  // 000799BA call 0x0007B810
    c.esi = R32(c.ebp + 0x10u);  // 000799BF mov esi, [ebp+0x10]
    c.esp = c.esp + 0x2Cu;  // 000799C2 add esp, 0x2C
    if (c.esi == 0) goto loc_000799F8;  // 000799C7 jz 0x000799F8
    if ((uint32_t(R8(c.esi)) & 0x2u) == 0) goto loc_000799F8;  // 000799CC jz 0x000799F8
    x87_push(c, double(F(c.esi + 0x18u)));  // 000799CE fld [esi+0x18]
    c.eax = R32(0x903D5Cu);  // 000799D1 mov eax, [0x00903D5C]
    c.esp = c.esp - 0x18u;  // 000799D6 sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 000799D9 fstp [esp+0x10]
    x87_push(c, double(F(c.esi + 0x14u)));  // 000799DD fld [esi+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 000799E0 fstp [esp+0x08]
    x87_push(c, double(F(c.esi + 0x10u)));  // 000799E4 fld [esi+0x10]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 000799E7 fstp [esp]
    Push(c, 0x7C08E0u);  // 000799EA push 0x7C08E0
    Push(c, c.eax);  // 000799EF push eax
    CallAt(c, 0x0007B810, 0x000799F5);  // 000799F0 call 0x0007B810
    c.esp = c.esp + 0x20u;  // 000799F5 add esp, 0x20
loc_000799F8:
    c.edi = R32(c.ebp + 0xCu);  // 000799F8 mov edi, [ebp+0x0C]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 000799FB fld [0x0083ED20]
    c.ecx = c.edi;  // 00079A01 mov ecx, edi
    c.edx = R32(c.ecx);  // 00079A03 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 00079A05 mov eax, [ecx+0x04]
    W32(c.esp + 0x10u, c.edx);  // 00079A08 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 00079A0C mov edx, [ecx+0x08]
    W32(c.esp + 0x14u, c.eax);  // 00079A0F mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0xCu);  // 00079A13 mov eax, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 00079A16 mov [esp+0x18], edx
    c.edx = R32(c.ecx);  // 00079A1A mov edx, [ecx]
    W32(c.esp + 0x1Cu, c.eax);  // 00079A1C mov [esp+0x1C], eax
    c.eax = R32(c.ecx + 0x4u);  // 00079A20 mov eax, [ecx+0x04]
    c.esp = c.esp - 0x20u;  // 00079A23 sub esp, 0x20
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079A26 fstp [esp+0x18]
    W32(c.esp + 0x40u, c.edx);  // 00079A2A mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x8u);  // 00079A2E mov edx, [ecx+0x08]
    x87_push(c, double(F(c.esp + 0x38u)));  // 00079A31 fld [esp+0x38]
    W32(c.esp + 0x44u, c.eax);  // 00079A35 mov [esp+0x44], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079A39 fstp [esp+0x10]
    c.eax = R32(c.ecx + 0xCu);  // 00079A3D mov eax, [ecx+0x0C]
    x87_push(c, double(F(c.esp + 0x44u)));  // 00079A40 fld [esp+0x44]
    W32(c.esp + 0x48u, c.edx);  // 00079A44 mov [esp+0x48], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079A48 fstp [esp+0x08]
    c.edx = R32(c.ecx);  // 00079A4C mov edx, [ecx]
    W32(c.esp + 0x4Cu, c.eax);  // 00079A4E mov [esp+0x4C], eax
    c.eax = R32(c.ecx + 0x4u);  // 00079A52 mov eax, [ecx+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00079A55 mov [esp+0x50], edx
    x87_push(c, double(F(c.esp + 0x50u)));  // 00079A59 fld [esp+0x50]
    c.edx = R32(c.ecx + 0x8u);  // 00079A5D mov edx, [ecx+0x08]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079A60 fstp [esp]
    W32(c.esp + 0x54u, c.eax);  // 00079A63 mov [esp+0x54], eax
    c.eax = R32(c.ecx + 0xCu);  // 00079A67 mov eax, [ecx+0x0C]
    c.ecx = R32(0x903D5Cu);  // 00079A6A mov ecx, [0x00903D5C]
    Push(c, 0x7C07ECu);  // 00079A70 push 0x7C07EC
    Push(c, c.ecx);  // 00079A75 push ecx
    W32(c.esp + 0x60u, c.edx);  // 00079A76 mov [esp+0x60], edx
    W32(c.esp + 0x64u, c.eax);  // 00079A7A mov [esp+0x64], eax
    CallAt(c, 0x0007B810, 0x00079A83);  // 00079A7E call 0x0007B810
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 00079A83 fld [0x0083ED20]
    c.eax = c.edi + 0x10u;  // 00079A89 lea eax, [edi+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079A8C fstp [esp+0x20]
    c.edx = c.eax;  // 00079A90 mov edx, eax
    c.ecx = R32(c.edx);  // 00079A92 mov ecx, [edx]
    W32(c.esp + 0x58u, c.ecx);  // 00079A94 mov [esp+0x58], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00079A98 mov ecx, [edx+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 00079A9B mov [esp+0x5C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00079A9F mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00079AA2 mov edx, [edx+0x0C]
    W32(c.esp + 0x60u, c.ecx);  // 00079AA5 mov [esp+0x60], ecx
    x87_push(c, double(F(c.esp + 0x60u)));  // 00079AA9 fld [esp+0x60]
    W32(c.esp + 0x64u, c.edx);  // 00079AAD mov [esp+0x64], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079AB1 fstp [esp+0x18]
    c.ecx = c.eax;  // 00079AB5 mov ecx, eax
    c.edx = R32(c.ecx);  // 00079AB7 mov edx, [ecx]
    c.esp = c.esp + 0x8u;  // 00079AB9 add esp, 0x08
    W32(c.esp + 0x40u, c.edx);  // 00079ABC mov [esp+0x40], edx
    c.edx = R32(c.ecx + 0x4u);  // 00079AC0 mov edx, [ecx+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00079AC3 mov [esp+0x44], edx
    x87_push(c, double(F(c.esp + 0x44u)));  // 00079AC7 fld [esp+0x44]
    c.edx = R32(c.ecx + 0x8u);  // 00079ACB mov edx, [ecx+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079ACE fstp [esp+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00079AD2 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 00079AD5 mov [esp+0x48], edx
    c.edx = R32(c.eax);  // 00079AD9 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00079ADB mov [esp+0x4C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00079ADF mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00079AE2 mov [esp+0x30], edx
    x87_push(c, double(F(c.esp + 0x30u)));  // 00079AE6 fld [esp+0x30]
    c.edx = R32(c.eax + 0x8u);  // 00079AEA mov edx, [eax+0x08]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079AED fstp [esp]
    c.eax = R32(c.eax + 0xCu);  // 00079AF0 mov eax, [eax+0x0C]
    W32(c.esp + 0x34u, c.ecx);  // 00079AF3 mov [esp+0x34], ecx
    c.ecx = R32(0x903D5Cu);  // 00079AF7 mov ecx, [0x00903D5C]
    Push(c, 0x7C07D8u);  // 00079AFD push 0x7C07D8
    Push(c, c.ecx);  // 00079B02 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00079B03 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00079B07 mov [esp+0x44], eax
    CallAt(c, 0x0007B810, 0x00079B10);  // 00079B0B call 0x0007B810
    c.eax = c.edi + 0x20u;  // 00079B10 lea eax, [edi+0x20]
    c.edx = c.eax;  // 00079B13 mov edx, eax
    c.ecx = R32(c.edx);  // 00079B15 mov ecx, [edx]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 00079B17 fld [0x0083ED20]
    W32(c.esp + 0x58u, c.ecx);  // 00079B1D mov [esp+0x58], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079B21 fstp [esp+0x20]
    c.ecx = R32(c.edx + 0x4u);  // 00079B25 mov ecx, [edx+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 00079B28 mov [esp+0x5C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 00079B2C mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00079B2F mov edx, [edx+0x0C]
    W32(c.esp + 0x60u, c.ecx);  // 00079B32 mov [esp+0x60], ecx
    x87_push(c, double(F(c.esp + 0x60u)));  // 00079B36 fld [esp+0x60]
    W32(c.esp + 0x64u, c.edx);  // 00079B3A mov [esp+0x64], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079B3E fstp [esp+0x18]
    c.ecx = c.eax;  // 00079B42 mov ecx, eax
    c.edx = R32(c.ecx);  // 00079B44 mov edx, [ecx]
    W32(c.esp + 0x48u, c.edx);  // 00079B46 mov [esp+0x48], edx
    c.edx = R32(c.ecx + 0x4u);  // 00079B4A mov edx, [ecx+0x04]
    c.esp = c.esp + 0x8u;  // 00079B4D add esp, 0x08
    W32(c.esp + 0x44u, c.edx);  // 00079B50 mov [esp+0x44], edx
    x87_push(c, double(F(c.esp + 0x44u)));  // 00079B54 fld [esp+0x44]
    c.edx = R32(c.ecx + 0x8u);  // 00079B58 mov edx, [ecx+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079B5B fstp [esp+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00079B5F mov ecx, [ecx+0x0C]
    W32(c.esp + 0x48u, c.edx);  // 00079B62 mov [esp+0x48], edx
    c.edx = R32(c.eax);  // 00079B66 mov edx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00079B68 mov [esp+0x4C], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00079B6C mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00079B6F mov [esp+0x30], edx
    x87_push(c, double(F(c.esp + 0x30u)));  // 00079B73 fld [esp+0x30]
    c.edx = R32(c.eax + 0x8u);  // 00079B77 mov edx, [eax+0x08]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079B7A fstp [esp]
    c.eax = R32(c.eax + 0xCu);  // 00079B7D mov eax, [eax+0x0C]
    W32(c.esp + 0x34u, c.ecx);  // 00079B80 mov [esp+0x34], ecx
    c.ecx = R32(0x903D5Cu);  // 00079B84 mov ecx, [0x00903D5C]
    Push(c, 0x7C07C4u);  // 00079B8A push 0x7C07C4
    Push(c, c.ecx);  // 00079B8F push ecx
    W32(c.esp + 0x40u, c.edx);  // 00079B90 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00079B94 mov [esp+0x44], eax
    CallAt(c, 0x0007B810, 0x00079B9D);  // 00079B98 call 0x0007B810
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 00079B9D fld [0x0083EB10]
    c.edx = R32(0x903D5Cu);  // 00079BA3 mov edx, [0x00903D5C]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079BA9 fstp [esp+0x20]
    x87_push(c, double(F(c.edi + 0x38u)));  // 00079BAD fld [edi+0x38]
    c.esp = c.esp + 0x8u;  // 00079BB0 add esp, 0x08
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079BB3 fstp [esp+0x10]
    x87_push(c, double(F(c.edi + 0x34u)));  // 00079BB7 fld [edi+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079BBA fstp [esp+0x08]
    x87_push(c, double(F(c.edi + 0x30u)));  // 00079BBE fld [edi+0x30]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079BC1 fstp [esp]
    Push(c, 0x7C07B0u);  // 00079BC4 push 0x7C07B0
    Push(c, c.edx);  // 00079BC9 push edx
    CallAt(c, 0x0007B810, 0x00079BCF);  // 00079BCA call 0x0007B810
    c.esp = c.esp + 0x28u;  // 00079BCF add esp, 0x28
    if (c.esi == 0) goto loc_00079CBC;  // 00079BD4 jz 0x00079CBC
    if ((uint32_t(R8(c.esi)) & 0x3Cu) == 0) goto loc_00079CBC;  // 00079BDD jz 0x00079CBC
    c.eax = R32(c.esi + 0x4u);  // 00079BE3 mov eax, [esi+0x04]
    c.ecx = R32(0x903D5Cu);  // 00079BE6 mov ecx, [0x00903D5C]
    Push(c, c.eax);  // 00079BEC push eax
    Push(c, 0x7C08D0u);  // 00079BED push 0x7C08D0
    Push(c, c.ecx);  // 00079BF2 push ecx
    CallAt(c, 0x0007B810, 0x00079BF8);  // 00079BF3 call 0x0007B810
    c.eax = R32(c.esi + 0x4u);  // 00079BF8 mov eax, [esi+0x04]
    c.esp = c.esp + 0xCu;  // 00079BFB add esp, 0x0C
    c.edi = 0u;  // 00079BFE xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00079CBC;  // 00079C02 jbe 0x00079CBC
    c.ebx = 0u;  // 00079C08 xor ebx, ebx
    c.ebx = c.ebx;  // 00079C0A lea ebx, [ebx]
loc_00079C10:
    c.edx = R32(c.esi + 0x8u);  // 00079C10 mov edx, [esi+0x08]
    { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 00079C13 fld [0x0083EB10]
    c.esp = c.esp - 0x80u;  // 00079C19 sub esp, 0x80
    { uint32_t ea = (uint32_t)(c.esp + 0x78u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C1F fstp [esp+0x78]
    c.eax = c.edx + c.ebx * 1;  // 00079C23 lea eax, [edx+ebx*1]
    x87_push(c, double(F(c.eax + 0x38u)));  // 00079C26 fld [eax+0x38]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C29 fstp [esp+0x70]
    x87_push(c, double(F(c.eax + 0x34u)));  // 00079C2D fld [eax+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x68u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C30 fstp [esp+0x68]
    x87_push(c, double(F(c.eax + 0x30u)));  // 00079C34 fld [eax+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C37 fstp [esp+0x60]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 00079C3B fld [0x0083ED20]
    { uint32_t ea = (uint32_t)(c.esp + 0x58u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C41 fstp [esp+0x58]
    x87_push(c, double(F(c.eax + 0x28u)));  // 00079C45 fld [eax+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C48 fstp [esp+0x50]
    x87_push(c, double(F(c.eax + 0x24u)));  // 00079C4C fld [eax+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C4F fstp [esp+0x48]
    x87_push(c, double(F(c.eax + 0x20u)));  // 00079C53 fld [eax+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C56 fstp [esp+0x40]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 00079C5A fld [0x0083ED20]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C60 fstp [esp+0x38]
    x87_push(c, double(F(c.eax + 0x18u)));  // 00079C64 fld [eax+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C67 fstp [esp+0x30]
    x87_push(c, double(F(c.eax + 0x14u)));  // 00079C6B fld [eax+0x14]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C6E fstp [esp+0x28]
    x87_push(c, double(F(c.eax + 0x10u)));  // 00079C72 fld [eax+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C75 fstp [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 00079C79 fld [0x0083ED20]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C7F fstp [esp+0x18]
    x87_push(c, double(F(c.eax + 0x8u)));  // 00079C83 fld [eax+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C86 fstp [esp+0x10]
    x87_push(c, double(F(c.eax + 0x4u)));  // 00079C8A fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C8D fstp [esp+0x08]
    x87_push(c, double(F(c.eax)));  // 00079C91 fld [eax]
    c.eax = R32(0x903D5Cu);  // 00079C93 mov eax, [0x00903D5C]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST_a2_r12(c, 0); x87_pop(c); }  // 00079C98 fstp [esp]
    Push(c, c.edi);  // 00079C9B push edi
    Push(c, 0x7C0894u);  // 00079C9C push 0x7C0894
    Push(c, c.eax);  // 00079CA1 push eax
    CallAt(c, 0x0007B810, 0x00079CA7);  // 00079CA2 call 0x0007B810
    c.eax = R32(c.esi + 0x4u);  // 00079CA7 mov eax, [esi+0x04]
    c.esp = c.esp + 0x8Cu;  // 00079CAA add esp, 0x8C
    c.edi = c.edi + 1u;  // 00079CB0 inc edi
    c.ebx = c.ebx + 0x40u;  // 00079CB1 add ebx, 0x40
    if (c.edi < c.eax) goto loc_00079C10;  // 00079CB6 jb 0x00079C10
loc_00079CBC:
    c.ecx = R32(0x903D5Cu);  // 00079CBC mov ecx, [0x00903D5C]
    Push(c, 0x7C0888u);  // 00079CC2 push 0x7C0888
    Push(c, c.ecx);  // 00079CC7 push ecx
    CallAt(c, 0x0007B810, 0x00079CCD);  // 00079CC8 call 0x0007B810
    c.esp = c.esp + 0x8u;  // 00079CCD add esp, 0x08
loc_00079CD0:
    c.edi = Pop(c);  // 00079CD0 pop edi
    c.esi = Pop(c);  // 00079CD1 pop esi
    c.ebx = Pop(c);  // 00079CD2 pop ebx
    c.esp = c.ebp;  // 00079CD3 mov esp, ebp
    c.ebp = Pop(c);  // 00079CD5 pop ebp
    return Ret(c);  // 00079CD6 ret
}

// nglDumpPrintf (0007B810): (file, format, ...): formats a line (vsprintf) and writes it to the dump file, a character at a time
void nglDumpPrintf(X86Context& c) {
    c.eax = 0x1004u;  // 0007B810 mov eax, 0x1004
    CallAt(c, 0x001F0FB0, 0x0007B81A);  // 0007B815 call 0x001F0FB0
    c.ecx = R32(c.esp + 0x100Cu);  // 0007B81A mov ecx, [esp+0x100C]
    Push(c, c.esi);  // 0007B821 push esi
    c.eax = c.esp + 0x1014u;  // 0007B822 lea eax, [esp+0x1014]
    Push(c, c.eax);  // 0007B829 push eax
    Push(c, c.ecx);  // 0007B82A push ecx
    c.edx = c.esp + 0x10u;  // 0007B82B lea edx, [esp+0x10]
    Push(c, c.edx);  // 0007B82F push edx
    CallAt(c, 0x001EEA95, 0x0007B835);  // 0007B830 call 0x001EEA95
    c.esi = R32(c.esp + 0x1018u);  // 0007B835 mov esi, [esp+0x1018]
    c.esp = c.esp + 0xCu;  // 0007B83C add esp, 0x0C
    if (int32_t(c.esi) == 0) goto loc_0007B876;  // 0007B841 jbe 0x0007B876
    c.eax = c.esp + 0x8u;  // 0007B843 lea eax, [esp+0x08]
    c.edx = c.eax + 0x1u;  // 0007B847 lea edx, [eax+0x01]
    c.ebx = c.ebx;  // 0007B84A lea ebx, [ebx]
loc_0007B850:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0007B850 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0007B852 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0007B850;  // 0007B855 jnz 0x0007B850
    Push(c, 0x0u);  // 0007B857 push 0x00
    c.ecx = c.esp + 0x8u;  // 0007B859 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0007B85D push ecx
    c.eax = c.eax - c.edx;  // 0007B85E sub eax, edx
    Push(c, c.eax);  // 0007B860 push eax
    c.edx = c.esp + 0x14u;  // 0007B861 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0007B865 push edx
    Push(c, c.esi);  // 0007B866 push esi
    CallAt(c, 0x001E8017, 0x0007B86C);  // 0007B867 call 0x001E8017
    if (c.eax != 0) goto loc_0007B876;  // 0007B86E jnz 0x0007B876
    Push(c, c.esi);  // 0007B870 push esi
    CallAt(c, 0x001E7B0B, 0x0007B876);  // 0007B871 call 0x001E7B0B
loc_0007B876:
    c.esi = Pop(c);  // 0007B876 pop esi
    c.esp = c.esp + 0x1004u;  // 0007B877 add esp, 0x1004
    return Ret(c);  // 0007B87D ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(0001F120) { decomp::nglMeshBuilder_AddPosSection(ctx); }
DECOMP_FUNC(0005EA10) { decomp::nglDrawSingleQuadFrame(ctx); }
DECOMP_FUNC(00062DF0) { decomp::nglInitScene(ctx); }
DECOMP_FUNC(000634D0) { decomp::nglSaveScreenshot(ctx); }
DECOMP_FUNC(00063A70) { decomp::nglInitTextureManager(ctx); }
DECOMP_FUNC(00063C40) { decomp::nglSkipList_RemoveTexture(ctx); }
DECOMP_FUNC(00064780) { decomp::nglDrawFpsCounter(ctx); }
DECOMP_FUNC(000657B0) { decomp::nglLoadFontFile(ctx); }
DECOMP_FUNC(00066850) { decomp::nglCreateVertexBuffer(ctx); }
DECOMP_FUNC(000669E0) { decomp::nglVertexBuffer_Destroy(ctx); }
DECOMP_FUNC(0006A340) { decomp::nglTextureGetSurfaces(ctx); }
DECOMP_FUNC(0006A5C0) { decomp::nglAllocTextureMemory(ctx); }
DECOMP_FUNC(0006A9A0) { decomp::nglTextureGetPixel(ctx); }
DECOMP_FUNC(0006AAB0) { decomp::nglGetFrontBufferTexture(ctx); }
DECOMP_FUNC(0006AB10) { decomp::nglAllocSceneRenderTargets(ctx); }
DECOMP_FUNC(0006ABE0) { decomp::nglReleaseTextureSurfaces(ctx); }
DECOMP_FUNC(0006ACB0) { decomp::nglFreeSceneRenderTargets(ctx); }
DECOMP_FUNC(000728D0) { decomp::nglUpdateFogTable(ctx); }
DECOMP_FUNC(00075ED0) { decomp::nglInitRenderStates(ctx); }
DECOMP_FUNC(00076120) { decomp::nglAssemblePixelShader(ctx); }
DECOMP_FUNC(00076220) { decomp::nglAssembleVertexShader(ctx); }
DECOMP_FUNC(00078500) { decomp::nglInitMultisample(ctx); }
DECOMP_FUNC(00079020) { decomp::nglParseDDSPalette(ctx); }
DECOMP_FUNC(00079950) { decomp::nglDumpSceneMeshes(ctx); }
DECOMP_FUNC(0007B810) { decomp::nglDumpPrintf(ctx); }

// ---- a2 round 13 ----
// agent 2, round 13: drafted by tools/decomp/draft.py and reviewed against the game's listing, written register
// for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r13.h), autotest.py and in
// play where reached.
namespace decomp {
namespace {

using namespace decomp::regs;

// nglFreeFileBuffer (00093B90): (buffer): frees a file buffer: physical memory (XPhysicalFree) or the heap (free), by where it was allocated
void nglFreeFileBuffer(X86Context& c) {
    c.eax = R32(0x9098DCu);  // 00093B90 mov eax, [0x009098DC]
    if (c.eax != 0) {  // 00093B97 jz 0x00093B9B
        return Jump(c, c.eax);  // 00093B99 jmp eax
    }
    c.ecx = R32(0x9098C4u);  // 00093B9B mov ecx, [0x009098C4]
    c.edx = R32(c.esp + 0x4u);  // 00093BA1 mov edx, [esp+0x04]
    c.eax = R32(c.edx);  // 00093BA5 mov eax, [edx]
    c.ecx = c.ecx - 1u;  // 00093BA7 dec ecx
    W32(0x9098C4u, c.ecx);  // 00093BA8 mov [0x009098C4], ecx
    c.ecx = R32(0x9098ECu);  // 00093BAE mov ecx, [0x009098EC]
    if (c.ecx != 0) {  // 00093BB6 jz 0x00093BBE
        W32(c.esp + 0x4u, c.eax);  // 00093BB8 mov [esp+0x04], eax
        return Jump(c, c.ecx);  // 00093BBC jmp ecx
    }
    if (int32_t(c.eax) < 0) {  // 00093BC0 jns 0x00093BC9
        Push(c, c.eax);  // 00093BC2 push eax
        CallAt(c, 0x001E76BA, 0x00093BC8);  // 00093BC3 call 0x001E76BA
        return Ret(c);  // 00093BC8 ret
    }
    W32(c.esp + 0x4u, c.eax);  // 00093BC9 mov [esp+0x04], eax
    goto loc_001F113A;  // 00093BCD jmp 0x001F113A
loc_001F113A:
    c.eax = R32(c.esp + 0x4u);  // 001F113A mov eax, [esp+0x04]
    if (c.eax != 0) {  // 001F1140 jz 0x001F114E
        c.eax = c.eax & 0xFFFFFFFCu;  // 001F1142 and eax, 0xFFFFFFFC
        Push(c, R32(c.eax - 0x4u));  // 001F1145 push [eax-0x04]
        CallAt(c, 0x001F0C69, 0x001F114D);  // 001F1148 call 0x001F0C69
        c.ecx = Pop(c);  // 001F114D pop ecx
    }
    return Ret(c);  // 001F114E ret
}

}  // namespace
}  // namespace
DECOMP_FUNC(00093B90) { decomp::nglFreeFileBuffer(ctx); }
