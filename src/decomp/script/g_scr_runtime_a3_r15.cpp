// script / g_scr_runtime, agent 3 round 15: two more script runtime container helpers (a vector of 0x34-byte elements'
// resize, a word vector's insert) (0x1E5CE0, 0x1E6510).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with made-up cases (tools/decomp/tests/a3_n15.h) and autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// DynArray_Resize52 (001E5CE0): a vector {first, capacity, count} of 0x34-byte elements (ecx) resized to the first
// argument (ret 8): grown in place with default elements (0x2F5E10) or shrunk while it fits the capacity, else moved
// into a new block of the second argument's capacity (0x45C1A0, the elements copied with rep movsd)
void DynArray_Resize52(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 001E5CE0 push ebx
    Push(c, c.ebp);  // 001E5CE1 push ebp
    Push(c, c.esi);  // 001E5CE2 push esi
    c.esi = R32(c.esp + 0x10u);  // 001E5CE3 mov esi, [esp+0x10]
    c.ebx = c.ecx;  // 001E5CE7 mov ebx, ecx
    ua = c.esi; ub = R32(c.ebx + 0x4u);
    Push(c, c.edi);  // 001E5CEC push edi
    if (ua > ub) goto loc_001E5DCD;  // 001E5CED jnbe 0x001E5DCD
    c.ecx = R32(c.ebx + 0x8u);  // 001E5CF3 mov ecx, [ebx+0x08]
    if (c.esi <= c.ecx) goto loc_001E5E1C;  // 001E5CF8 jbe 0x001E5E1C
    c.eax = R32(c.ebx);  // 001E5CFE mov eax, [ebx]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x34u));  // 001E5D00 imul ecx, ecx, 0x34
    c.edx = c.esi;  // 001E5D03 mov edx, esi
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x34u));  // 001E5D05 imul edx, edx, 0x34
    c.ecx = c.ecx + c.eax;  // 001E5D08 add ecx, eax
    c.edx = c.edx + c.eax;  // 001E5D0A add edx, eax
    if (c.ecx == c.edx) goto loc_001E5E1C;  // 001E5D0E jz 0x001E5E1C
    c.eax = c.ecx + 0x24u;  // 001E5D14 lea eax, [ecx+0x24]
    goto loc_001E5D20;  // 001E5D17 jmp 0x001E5D20
loc_001E5D20:
    c.edi = 0u;  // 001E5D20 xor edi, edi
    if (c.ecx != c.edi) {  // 001E5D24 jz 0x001E5DB5
        c.ebp = R32(0x922EC0u);  // 001E5D2A mov ebp, [0x00922EC0]
        W32(c.ecx, c.ebp);  // 001E5D30 mov [ecx], ebp
        W32(c.eax - 0x20u, c.edi);  // 001E5D32 mov [eax-0x20], edi
        W32(c.eax - 0x1Cu, c.edi);  // 001E5D35 mov [eax-0x1C], edi
        c.edi = R32(0x922EB4u);  // 001E5D38 mov edi, [0x00922EB4]
        W32(c.eax - 0x18u, c.edi);  // 001E5D3E mov [eax-0x18], edi
        LoadSS(c, 0, R32(0x922EACu));  // 001E5D41 movss xmm0, dword ptr [0x00922EAC]
        W32(c.eax - 0x14u, c.xmm[0].u[0]);  // 001E5D49 movss [eax-0x14], xmm0
        LoadSS(c, 0, R32(0x922EACu));  // 001E5D4E movss xmm0, dword ptr [0x00922EAC]
        W32(c.eax - 0x10u, c.xmm[0].u[0]);  // 001E5D56 movss [eax-0x10], xmm0
        LoadSS(c, 0, R32(0x922EACu));  // 001E5D5B movss xmm0, dword ptr [0x00922EAC]
        W32(c.eax - 0xCu, c.xmm[0].u[0]);  // 001E5D63 movss [eax-0x0C], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001E5D68 movss xmm0, dword ptr [0x00922EB8]
        W32(c.eax - 0x8u, c.xmm[0].u[0]);  // 001E5D70 movss [eax-0x08], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001E5D75 movss xmm0, dword ptr [0x00922EB8]
        W32(c.eax - 0x4u, c.xmm[0].u[0]);  // 001E5D7D movss [eax-0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001E5D82 movss xmm0, dword ptr [0x00922EB8]
        W32(c.eax, c.xmm[0].u[0]);  // 001E5D8A movss [eax], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001E5D8E movss xmm0, dword ptr [0x00922EB8]
        W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 001E5D96 movss [eax+0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001E5D9B movss xmm0, dword ptr [0x00922EB8]
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 001E5DA3 movss [eax+0x08], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001E5DA8 movss xmm0, dword ptr [0x00922EB8]
        W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 001E5DB0 movss [eax+0x0C], xmm0
    }
    c.ecx = c.ecx + 0x34u;  // 001E5DB5 add ecx, 0x34
    c.eax = c.eax + 0x34u;  // 001E5DB8 add eax, 0x34
    if (c.ecx != c.edx) goto loc_001E5D20;  // 001E5DBD jnz 0x001E5D20
    c.edi = Pop(c);  // 001E5DC3 pop edi
    W32(c.ebx + 0x8u, c.esi);  // 001E5DC4 mov [ebx+0x08], esi
    c.esi = Pop(c);  // 001E5DC7 pop esi
    c.ebp = Pop(c);  // 001E5DC8 pop ebp
    c.ebx = Pop(c);  // 001E5DC9 pop ebx
    return Ret(c, 0x8);  // 001E5DCA ret 0x08
loc_001E5DCD:
    c.eax = R32(c.esp + 0x18u);  // 001E5DCD mov eax, [esp+0x18]
    Push(c, c.eax);  // 001E5DD1 push eax
    c.ecx = c.ebx;  // 001E5DD2 mov ecx, ebx
    CallAt(c, 0x0045C1A0, 0x001E5DD9);  // 001E5DD4 call 0x0045C1A0
    c.ebp = c.eax;  // 001E5DD9 mov ebp, eax
    c.edx = 0u;  // 001E5DDB xor edx, edx
    c.eax = 0u;  // 001E5DDD xor eax, eax
loc_001E5DE0:
    c.ecx = R32(c.ebx + 0x8u);  // 001E5DE0 mov ecx, [ebx+0x08]
    if (c.ecx >= c.esi) c.ecx = c.esi;  // 001E5DE3 cmp ecx, esi; 001E5DE5 cmovnb ecx, esi
    if (c.edx < c.ecx) {  // 001E5DEA jnb 0x001E5E04
        c.esi = R32(c.ebx);  // 001E5DEC mov esi, [ebx]
        c.esi = c.esi + c.eax;  // 001E5DEE add esi, eax
        c.edi = c.eax + c.ebp * 1;  // 001E5DF0 lea edi, [eax+ebp*1]
        c.ecx = 0xDu;  // 001E5DF3 mov ecx, 0x0D
        x86_rep_movs(c, kernel::g_base, 4);  // 001E5DF8 rep movsd
        c.esi = R32(c.esp + 0x14u);  // 001E5DFA mov esi, [esp+0x14]
        c.edx = c.edx + 1u;  // 001E5DFE inc edx
        c.eax = c.eax + 0x34u;  // 001E5DFF add eax, 0x34
        goto loc_001E5DE0;  // 001E5E02 jmp 0x001E5DE0
    }
    c.eax = R32(c.ebx);  // 001E5E04 mov eax, [ebx]
    if (c.eax != 0) {  // 001E5E08 jz 0x001E5E13
        Push(c, c.eax);  // 001E5E0A push eax
        CallAt(c, 0x002F5E10, 0x001E5E10);  // 001E5E0B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001E5E10 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 001E5E13 mov ecx, [esp+0x18]
    W32(c.ebx, c.ebp);  // 001E5E17 mov [ebx], ebp
    W32(c.ebx + 0x4u, c.ecx);  // 001E5E19 mov [ebx+0x04], ecx
loc_001E5E1C:
    c.edi = Pop(c);  // 001E5E1C pop edi
    W32(c.ebx + 0x8u, c.esi);  // 001E5E1D mov [ebx+0x08], esi
    c.esi = Pop(c);  // 001E5E20 pop esi
    c.ebp = Pop(c);  // 001E5E21 pop ebp
    c.ebx = Pop(c);  // 001E5E22 pop ebx
    return Ret(c, 0x8);  // 001E5E23 ret 0x08
}

// std_vector_InsertN4_7 (001E6510): std::vector<4-byte>::insert(where, count, value) (ecx the vector: +4 first, +8
// last, +0xC end; ret 0xC): the length check (0x17B630 .. 0x45EB70 throw), in place when the room is enough (the tail
// moved up, the value filled in), else a new block (0x2FB3D0) the old parts are copied into and the old one freed
// (0x45D6E0); its SEH frame (fs:[0]) is the game's
void std_vector_InsertN4_7(X86Context& c) {
    // a C++ throw out of a callee resumes in the game's handler (X86Resume), as in the translated code
    const uint32_t x86_frame = c.esp;
    try {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001E6510 push ebp
    c.ebp = c.esp;  // 001E6511 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 001E6513 push 0xFFFFFFFF
    Push(c, 0x372330u);  // 001E6515 push 0x372330
    c.eax = R32(c.fs_base);  // 001E651A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E6520 push eax
    W32(c.fs_base, c.esp);  // 001E6521 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 001E6528 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 001E652B mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 001E652E push ebx
    Push(c, c.esi);  // 001E652F push esi
    c.esi = c.ecx;  // 001E6530 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 001E6532 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 001E6537 mov ecx, [eax]
    Push(c, c.edi);  // 001E6539 push edi
    W32(c.ebp - 0x10u, c.esp);  // 001E653A mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 001E653D mov [ebp+0x10], ecx
    if (ua == 0) {  // 001E6540 jnz 0x001E6546
        c.eax = 0u;  // 001E6542 xor eax, eax
        goto loc_001E654E;  // 001E6544 jmp 0x001E654E
    }
    c.eax = R32(c.esi + 0xCu);  // 001E6546 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 001E6549 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001E654B sar eax, 0x02
loc_001E654E:
    c.ebx = R32(c.ebp + 0xCu);  // 001E654E mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_001E6743;  // 001E6553 jz 0x001E6743
    if (c.edx == 0) {  // 001E655B jnz 0x001E6561
        c.ecx = 0u;  // 001E655D xor ecx, ecx
        goto loc_001E6569;  // 001E655F jmp 0x001E6569
    }
    c.ecx = R32(c.esi + 0x8u);  // 001E6561 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 001E6564 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 001E6566 sar ecx, 0x02
loc_001E6569:
    c.edi = 0x3FFFFFFFu;  // 001E6569 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 001E656E sub edi, ecx
    if (c.edi < c.ebx) {  // 001E6572 jnb 0x001E657B
        c.ecx = c.esi;  // 001E6574 mov ecx, esi
        CallAt(c, 0x0045EB70, 0x001E657B);  // 001E6576 call 0x0045EB70
    }
    if (c.edx == 0) {  // 001E657D jnz 0x001E6583
        c.ecx = 0u;  // 001E657F xor ecx, ecx
        goto loc_001E658B;  // 001E6581 jmp 0x001E658B
    }
    c.ecx = R32(c.esi + 0x8u);  // 001E6583 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 001E6586 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 001E6588 sar ecx, 0x02
loc_001E658B:
    c.ecx = c.ecx + c.ebx;  // 001E658B add ecx, ebx
    if (c.eax >= c.ecx) goto loc_001E6696;  // 001E658F jnb 0x001E6696
    c.ecx = c.eax;  // 001E6595 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 001E6597 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 001E6599 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 001E659E sub edi, ecx
    if (c.edi < c.eax) {  // 001E65A2 jnb 0x001E65A8
        c.eax = 0u;  // 001E65A4 xor eax, eax
        goto loc_001E65AA;  // 001E65A6 jmp 0x001E65AA
    }
    c.eax = c.eax + c.ecx;  // 001E65A8 add eax, ecx
loc_001E65AA:
    if (c.edx == 0) {  // 001E65AC jnz 0x001E65B2
        c.ecx = 0u;  // 001E65AE xor ecx, ecx
        goto loc_001E65BA;  // 001E65B0 jmp 0x001E65BA
    }
    c.ecx = R32(c.esi + 0x8u);  // 001E65B2 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 001E65B5 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 001E65B7 sar ecx, 0x02
loc_001E65BA:
    c.ecx = c.ecx + c.ebx;  // 001E65BA add ecx, ebx
    if (c.eax >= c.ecx) goto loc_001E65D2;  // 001E65BE jnb 0x001E65D2
    if (c.edx == 0) {  // 001E65C2 jnz 0x001E65C8
        c.eax = 0u;  // 001E65C4 xor eax, eax
        goto loc_001E65D0;  // 001E65C6 jmp 0x001E65D0
    }
    c.eax = R32(c.esi + 0x8u);  // 001E65C8 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 001E65CB sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001E65CD sar eax, 0x02
loc_001E65D0:
    c.eax = c.eax + c.ebx;  // 001E65D0 add eax, ebx
loc_001E65D2:
    c.eax = c.eax << 2u;  // 001E65D2 shl eax, 0x02
    Push(c, 0x4u);  // 001E65D5 push 0x04
    Push(c, c.eax);  // 001E65D7 push eax
    W32(c.ebp - 0x14u, c.eax);  // 001E65D8 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x001E65E0);  // 001E65DB call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 001E65E0 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 001E65E3 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 001E65E6 push edx
    c.edi = c.eax;  // 001E65E7 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 001E65E9 mov eax, [esi+0x04]
    Push(c, c.esi);  // 001E65EC push esi
    Push(c, c.edi);  // 001E65ED push edi
    Push(c, c.ecx);  // 001E65EE push ecx
    Push(c, c.eax);  // 001E65EF push eax
    W32(c.ebp - 0x18u, c.edi);  // 001E65F0 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 001E65F3 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017BBB0, 0x001E65FF);  // 001E65FA call 0x0017BBB0
    c.edx = R32(c.ebp + 0x8u);  // 001E65FF mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 001E6602 add esp, 0x1C
    Push(c, c.edx);  // 001E6605 push edx
    Push(c, c.esi);  // 001E6606 push esi
    c.ecx = c.ebp + 0x10u;  // 001E6607 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 001E660A push ecx
    Push(c, c.ebx);  // 001E660B push ebx
    Push(c, c.eax);  // 001E660C push eax
    W32(c.ebp + 0xCu, c.eax);  // 001E660D mov [ebp+0x0C], eax
    CallAt(c, 0x0045D6E0, 0x001E6615);  // 001E6610 call 0x0045D6E0
    c.edx = R32(c.ebp + 0xCu);  // 001E6615 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 001E6618 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 001E661B add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 001E661E lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 001E6621 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 001E6624 push edx
    Push(c, c.esi);  // 001E6625 push esi
    Push(c, c.eax);  // 001E6626 push eax
    c.eax = R32(c.ebp + 0x8u);  // 001E6627 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 001E662A push ecx
    Push(c, c.eax);  // 001E662B push eax
    CallAt(c, 0x0017BBB0, 0x001E6631);  // 001E662C call 0x0017BBB0
    c.ecx = R32(c.esi + 0x4u);  // 001E6631 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 001E6634 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 001E6639 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 001E6640 jnz 0x001E6646
        c.eax = 0u;  // 001E6642 xor eax, eax
        goto loc_001E664E;  // 001E6644 jmp 0x001E664E
    }
    c.eax = R32(c.esi + 0x8u);  // 001E6646 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 001E6649 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 001E664B sar eax, 0x02
loc_001E664E:
    c.ebx = c.ebx + c.eax;  // 001E664E add ebx, eax
    if (c.ecx != 0) {  // 001E6652 jz 0x001E665D
        Push(c, c.ecx);  // 001E6654 push ecx
        CallAt(c, 0x002F5E10, 0x001E665A);  // 001E6655 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001E665A add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 001E665D mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 001E6660 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 001E6662 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 001E6665 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 001E6668 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 001E666B mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 001E666E mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 001E6671 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 001E6678 pop edi
    c.esi = Pop(c);  // 001E6679 pop esi
    c.ebx = Pop(c);  // 001E667A pop ebx
    c.esp = c.ebp;  // 001E667B mov esp, ebp
    c.ebp = Pop(c);  // 001E667D pop ebp
    return Ret(c, 0xC);  // 001E667E ret 0x0C
loc_001E6696:
    c.eax = R32(c.esi + 0x8u);  // 001E6696 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 001E6699 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 001E669C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 001E669E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 001E66A0 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 001E66A5 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 001E66AC mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 001E66AF mov edx, [ebp+0x08]
    Push(c, c.edx);  // 001E66B2 push edx
    W32(c.ebp + 0xCu, c.eax);  // 001E66B3 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 001E66B6 push esi
    if (ua < ub) {  // 001E66B7 jnb 0x001E6716
        c.ecx = c.ecx + c.edi;  // 001E66B9 add ecx, edi
        Push(c, c.ecx);  // 001E66BB push ecx
        Push(c, c.eax);  // 001E66BC push eax
        Push(c, c.edi);  // 001E66BD push edi
        CallAt(c, 0x0017BBB0, 0x001E66C3);  // 001E66BE call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 001E66C3 mov eax, [esi+0x08]
        c.edx = c.eax;  // 001E66C6 mov edx, eax
        c.esp = c.esp + 0x14u;  // 001E66C8 add esp, 0x14
        c.edx = c.edx - c.edi;  // 001E66CB sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 001E66CD lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 001E66D0 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 001E66D1 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 001E66D4 sub ebx, edx
        Push(c, c.ebx);  // 001E66D6 push ebx
        Push(c, c.eax);  // 001E66D7 push eax
        c.ecx = c.esi;  // 001E66D8 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 001E66DA mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x001E66E6);  // 001E66E1 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 001E66E6 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 001E66E9 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 001E66EC add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 001E66EE mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 001E66F1 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 001E66F4 mov esi, ebx
        Push(c, c.ecx);  // 001E66F6 push ecx
        c.esi = c.esi - c.eax;  // 001E66F7 sub esi, eax
        Push(c, c.esi);  // 001E66F9 push esi
        Push(c, c.edi);  // 001E66FA push edi
        CallAt(c, 0x0017B630, 0x001E6700);  // 001E66FB call 0x0017B630
        c.esp = c.esp + 0xCu;  // 001E6700 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 001E6703 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 001E6706 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 001E670D pop edi
        c.esi = Pop(c);  // 001E670E pop esi
        c.ebx = Pop(c);  // 001E670F pop ebx
        c.esp = c.ebp;  // 001E6710 mov esp, ebp
        c.ebp = Pop(c);  // 001E6712 pop ebp
        return Ret(c, 0xC);  // 001E6713 ret 0x0C
    }
    Push(c, c.eax);  // 001E6716 push eax
    c.ebx = c.eax;  // 001E6717 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 001E6719 sub ebx, ecx
    Push(c, c.eax);  // 001E671B push eax
    Push(c, c.ebx);  // 001E671C push ebx
    CallAt(c, 0x0017BBB0, 0x001E6722);  // 001E671D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 001E6722 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 001E6725 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 001E6728 push eax
    Push(c, c.ebx);  // 001E6729 push ebx
    Push(c, c.edi);  // 001E672A push edi
    CallAt(c, 0x0017B650, 0x001E6730);  // 001E672B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 001E6730 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 001E6733 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 001E6736 push ecx
    c.edx = c.edx + c.edi;  // 001E6737 add edx, edi
    Push(c, c.edx);  // 001E6739 push edx
    Push(c, c.edi);  // 001E673A push edi
    CallAt(c, 0x0017B630, 0x001E6740);  // 001E673B call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 001E6740 add esp, 0x2C
loc_001E6743:
    c.ecx = R32(c.ebp - 0xCu);  // 001E6743 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001E6746 pop edi
    c.esi = Pop(c);  // 001E6747 pop esi
    W32(c.fs_base, c.ecx);  // 001E6748 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E674F pop ebx
    c.esp = c.ebp;  // 001E6750 mov esp, ebp
    c.ebp = Pop(c);  // 001E6752 pop ebp
    return Ret(c, 0xC);  // 001E6753 ret 0x0C
    } catch (const X86Resume& r) {
        if (r.esp >= x86_frame) throw;
        x86_resume(c, kernel::g_base, r);
    }
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001E5CE0) { decomp::DynArray_Resize52(ctx); }
DECOMP_FUNC(001E6510) { decomp::std_vector_InsertN4_7(ctx); }
