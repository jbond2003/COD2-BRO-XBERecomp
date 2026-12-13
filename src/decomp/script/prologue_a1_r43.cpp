// script / PROLOGUE mission section, agent 1 round 43: more of the prologue level script's container helpers (template
// instances of its vector and list code), drafted by tools/decomp/draft.py and reviewed line by line against the game's
// listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames and return addresses
// as the game. Word fill and copy loops, element arrays allocated and filled, vector free, assign, push_back, erase and
// resize, list clear and node making, two thread functor constructors and a two-level map lookup.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// std_fill_u32_PROLOGUE (00458F40): (first, last, value*) each word from first up to last set to *value; returns last
void std_fill_u32_PROLOGUE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00458F40 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00458F44 mov ecx, [esp+0x08]
    if (c.eax == c.ecx) goto loc_00458F5D;  // 00458F4A jz 0x00458F5D
    c.edx = R32(c.esp + 0xCu);  // 00458F4C mov edx, [esp+0x0C]
    Push(c, c.esi);  // 00458F50 push esi
loc_00458F51:
    c.esi = R32(c.edx);  // 00458F51 mov esi, [edx]
    W32(c.eax, c.esi);  // 00458F53 mov [eax], esi
    c.eax = c.eax + 0x4u;  // 00458F55 add eax, 0x04
    if (c.eax != c.ecx) goto loc_00458F51;  // 00458F5A jnz 0x00458F51
    c.esi = Pop(c);  // 00458F5C pop esi
loc_00458F5D:
    return Ret(c);  // 00458F5D ret
}

// AllocVec3s_PROLOGUE (0045A240): (n; ret 4) n 12-byte vectors allocated (0x2FB3D0), each component the float at 0x922EB8 (none written when the block is null); returns the block
void AllocVec3s_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0045A240 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0045A244 push esi
    c.esi = c.eax + c.eax * 2;  // 0045A245 lea esi, [eax+eax*2]
    c.esi = c.esi << 2u;  // 0045A248 shl esi, 0x02
    Push(c, 0x4u);  // 0045A24B push 0x04
    Push(c, c.esi);  // 0045A24D push esi
    CallAt(c, 0x002FB3D0, 0x0045A253);  // 0045A24E call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0045A253 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0045A256 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0045A25B mov ecx, eax
    c.esi = Pop(c);  // 0045A25D pop esi
    if (ua == ub) goto loc_0045A291;  // 0045A25E jz 0x0045A291
loc_0045A260:
    if (c.ecx != 0) {  // 0045A262 jz 0x0045A28A
        LoadSS(c, 0, R32(0x922EB8u));  // 0045A264 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx, c.xmm[0].u[0]);  // 0045A26C movss [ecx], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045A270 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 0045A278 movss [ecx+0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045A27D movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 0045A285 movss [ecx+0x08], xmm0
    }
    c.ecx = c.ecx + 0xCu;  // 0045A28A add ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0045A260;  // 0045A28F jnz 0x0045A260
loc_0045A291:
    return Ret(c, 0x4);  // 0045A291 ret 0x04
}

// AllocVec6s_PROLOGUE (0045A2A0): (n; ret 4) n 24-byte entries allocated (0x2FB3D0), each of their six floats the float at 0x922EB8 (none written when the block is null); returns the block
void AllocVec6s_PROLOGUE(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0045A2A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0045A2A4 push esi
    c.esi = c.eax + c.eax * 2;  // 0045A2A5 lea esi, [eax+eax*2]
    c.esi = c.esi << 3u;  // 0045A2A8 shl esi, 0x03
    Push(c, 0x4u);  // 0045A2AB push 0x04
    Push(c, c.esi);  // 0045A2AD push esi
    CallAt(c, 0x002FB3D0, 0x0045A2B3);  // 0045A2AE call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0045A2B3 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0045A2B6 add esp, 0x08
    if (c.eax == c.edx) goto loc_0045A31E;  // 0045A2BB jz 0x0045A31E
    c.ecx = c.eax + 0x14u;  // 0045A2BD lea ecx, [eax+0x14]
loc_0045A2C0:
    c.esi = c.ecx - 0x14u;  // 0045A2C0 lea esi, [ecx-0x14]
    if (c.esi != 0) {  // 0045A2C5 jz 0x0045A314
        LoadSS(c, 0, R32(0x922EB8u));  // 0045A2C7 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x14u, c.xmm[0].u[0]);  // 0045A2CF movss [ecx-0x14], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045A2D4 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x10u, c.xmm[0].u[0]);  // 0045A2DC movss [ecx-0x10], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045A2E1 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0xCu, c.xmm[0].u[0]);  // 0045A2E9 movss [ecx-0x0C], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045A2EE movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x8u, c.xmm[0].u[0]);  // 0045A2F6 movss [ecx-0x08], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045A2FB movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x4u, c.xmm[0].u[0]);  // 0045A303 movss [ecx-0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045A308 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx, c.xmm[0].u[0]);  // 0045A310 movss [ecx], xmm0
    }
    c.ecx = c.ecx + 0x18u;  // 0045A314 add ecx, 0x18
    c.esi = c.ecx - 0x14u;  // 0045A317 lea esi, [ecx-0x14]
    if (c.esi != c.edx) goto loc_0045A2C0;  // 0045A31C jnz 0x0045A2C0
loc_0045A31E:
    c.esi = Pop(c);  // 0045A31E pop esi
    return Ret(c, 0x4);  // 0045A31F ret 0x04
}

// AllocPairs_PROLOGUE (0045A330): (n; ret 4) n 8-byte entries allocated (0x2FB3D0), each {0, the byte at 0x922ED0} (none written when the block is null); returns the block
void AllocPairs_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0045A330 push esi
    c.esi = R32(c.esp + 0x8u);  // 0045A331 mov esi, [esp+0x08]
    c.esi = c.esi << 3u;  // 0045A335 shl esi, 0x03
    Push(c, 0x4u);  // 0045A338 push 0x04
    Push(c, c.esi);  // 0045A33A push esi
    CallAt(c, 0x002FB3D0, 0x0045A340);  // 0045A33B call 0x002FB3D0
    c.esi = c.esi + c.eax;  // 0045A340 add esi, eax
    c.esp = c.esp + 0x8u;  // 0045A342 add esp, 0x08
    ua = c.eax; ub = c.esi;
    c.ecx = c.eax;  // 0045A347 mov ecx, eax
    if (ua == ub) goto loc_0045A36A;  // 0045A349 jz 0x0045A36A
    goto loc_0045A350;  // 0045A34B jmp 0x0045A350
loc_0045A350:
    if (c.ecx != 0) {  // 0045A352 jz 0x0045A363
        W32(c.ecx, 0x0u);  // 0045A354 mov dword ptr [ecx], 0x00
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0045A35A mov dl, byte ptr [0x00922ED0]
        W8(c.ecx + 0x4u, uint8_t((c.edx & 0xFF)));  // 0045A360 mov byte ptr [ecx+0x04], dl
    }
    c.ecx = c.ecx + 0x8u;  // 0045A363 add ecx, 0x08
    if (c.ecx != c.esi) goto loc_0045A350;  // 0045A368 jnz 0x0045A350
loc_0045A36A:
    c.esi = Pop(c);  // 0045A36A pop esi
    return Ret(c, 0x4);  // 0045A36B ret 0x04
}

// AllocScrStrings_PROLOGUE (0045A380): (n; ret 4) n script strings allocated (0x2FB3D0) and each made empty (0x11D5D0 with 0) in an SEH frame (none made when the block is null); returns the block
void AllocScrStrings_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045A380 push 0xFFFFFFFF
    Push(c, 0x33DEB1u);  // 0045A382 push 0x33DEB1
    c.eax = R32(c.fs_base);  // 0045A387 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045A38D push eax
    W32(c.fs_base, c.esp);  // 0045A38E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045A395 push ecx
    Push(c, c.ebx);  // 0045A396 push ebx
    Push(c, c.esi);  // 0045A397 push esi
    Push(c, c.edi);  // 0045A398 push edi
    c.edi = R32(c.esp + 0x20u);  // 0045A399 mov edi, [esp+0x20]
    c.edi = c.edi << 2u;  // 0045A39D shl edi, 0x02
    Push(c, 0x4u);  // 0045A3A0 push 0x04
    Push(c, c.edi);  // 0045A3A2 push edi
    CallAt(c, 0x002FB3D0, 0x0045A3A8);  // 0045A3A3 call 0x002FB3D0
    c.ebx = c.eax;  // 0045A3A8 mov ebx, eax
    c.edi = c.edi + c.ebx;  // 0045A3AA add edi, ebx
    c.esp = c.esp + 0x8u;  // 0045A3AC add esp, 0x08
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 0045A3B1 mov esi, ebx
    W32(c.esp + 0x20u, c.esi);  // 0045A3B3 mov [esp+0x20], esi
    if (ua == ub) goto loc_0045A3EC;  // 0045A3B7 jz 0x0045A3EC
    c.esp = c.esp;  // 0045A3B9 lea esp, [esp]
loc_0045A3C0:
    W32(c.esp + 0xCu, c.esi);  // 0045A3C0 mov [esp+0x0C], esi
    ua = c.esi;
    W32(c.esp + 0x18u, 0x0u);  // 0045A3C6 mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 0045A3CE jz 0x0045A3D9
        Push(c, 0x0u);  // 0045A3D0 push 0x00
        c.ecx = c.esi;  // 0045A3D2 mov ecx, esi
        CallAt(c, 0x0011D5D0, 0x0045A3D9);  // 0045A3D4 call 0x0011D5D0
    }
    c.esi = c.esi + 0x4u;  // 0045A3D9 add esi, 0x04
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0045A3DE mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(c.esp + 0x20u, c.esi);  // 0045A3E6 mov [esp+0x20], esi
    if (ua != ub) goto loc_0045A3C0;  // 0045A3EA jnz 0x0045A3C0
loc_0045A3EC:
    c.ecx = R32(c.esp + 0x10u);  // 0045A3EC mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0045A3F0 pop edi
    c.esi = Pop(c);  // 0045A3F1 pop esi
    c.eax = c.ebx;  // 0045A3F2 mov eax, ebx
    c.ebx = Pop(c);  // 0045A3F4 pop ebx
    W32(c.fs_base, c.ecx);  // 0045A3F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045A3FC add esp, 0x10
    return Ret(c, 0x4);  // 0045A3FF ret 0x04
}

// AllocWords_FilledMinus1_PROLOGUE (0045A410): (n, unused; ret 8) n words allocated (0x2FB3D0) and each set to -1 (none written when the block is null); returns the block
void AllocWords_FilledMinus1_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0045A410 push esi
    c.esi = R32(c.esp + 0x8u);  // 0045A411 mov esi, [esp+0x08]
    c.esi = c.esi << 2u;  // 0045A415 shl esi, 0x02
    Push(c, 0x4u);  // 0045A418 push 0x04
    Push(c, c.esi);  // 0045A41A push esi
    CallAt(c, 0x002FB3D0, 0x0045A420);  // 0045A41B call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0045A420 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0045A423 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0045A428 mov ecx, eax
    c.esi = Pop(c);  // 0045A42A pop esi
    if (ua == ub) goto loc_0045A441;  // 0045A42B jz 0x0045A441
    c.ecx = c.ecx;  // 0045A42D lea ecx, [ecx]
loc_0045A430:
    if (c.ecx != 0) {  // 0045A432 jz 0x0045A43A
        W32(c.ecx, 0xFFFFFFFFu);  // 0045A434 mov dword ptr [ecx], 0xFFFFFFFF
    }
    c.ecx = c.ecx + 0x4u;  // 0045A43A add ecx, 0x04
    if (c.ecx != c.edx) goto loc_0045A430;  // 0045A43F jnz 0x0045A430
loc_0045A441:
    return Ret(c, 0x8);  // 0045A441 ret 0x08
}

// AllocWords_FilledMinus1_PROLOGUE_2 (0045A450): (n; ret 4) n words allocated (0x2FB3D0) and each set to -1 (none written when the block is null); returns the block
void AllocWords_FilledMinus1_PROLOGUE_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0045A450 push esi
    c.esi = R32(c.esp + 0x8u);  // 0045A451 mov esi, [esp+0x08]
    c.esi = c.esi << 2u;  // 0045A455 shl esi, 0x02
    Push(c, 0x4u);  // 0045A458 push 0x04
    Push(c, c.esi);  // 0045A45A push esi
    CallAt(c, 0x002FB3D0, 0x0045A460);  // 0045A45B call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0045A460 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0045A463 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0045A468 mov ecx, eax
    c.esi = Pop(c);  // 0045A46A pop esi
    if (ua == ub) goto loc_0045A481;  // 0045A46B jz 0x0045A481
    c.ecx = c.ecx;  // 0045A46D lea ecx, [ecx]
loc_0045A470:
    if (c.ecx != 0) {  // 0045A472 jz 0x0045A47A
        W32(c.ecx, 0xFFFFFFFFu);  // 0045A474 mov dword ptr [ecx], 0xFFFFFFFF
    }
    c.ecx = c.ecx + 0x4u;  // 0045A47A add ecx, 0x04
    if (c.ecx != c.edx) goto loc_0045A470;  // 0045A47F jnz 0x0045A470
loc_0045A481:
    return Ret(c, 0x4);  // 0045A481 ret 0x04
}

// AllocWords_Filled922EB4_PROLOGUE (0045A490): (n; ret 4) n words allocated (0x2FB3D0) and each set to the word at 0x922EB4 (none written when the block is null); returns the block
void AllocWords_Filled922EB4_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0045A490 push esi
    c.esi = R32(c.esp + 0x8u);  // 0045A491 mov esi, [esp+0x08]
    c.esi = c.esi << 2u;  // 0045A495 shl esi, 0x02
    Push(c, 0x4u);  // 0045A498 push 0x04
    Push(c, c.esi);  // 0045A49A push esi
    CallAt(c, 0x002FB3D0, 0x0045A4A0);  // 0045A49B call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0045A4A0 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0045A4A3 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0045A4A8 mov ecx, eax
    if (ua == ub) goto loc_0045A4C3;  // 0045A4AA jz 0x0045A4C3
    c.esp = c.esp;  // 0045A4AC lea esp, [esp]
loc_0045A4B0:
    if (c.ecx != 0) {  // 0045A4B2 jz 0x0045A4BC
        c.esi = R32(0x922EB4u);  // 0045A4B4 mov esi, [0x00922EB4]
        W32(c.ecx, c.esi);  // 0045A4BA mov [ecx], esi
    }
    c.ecx = c.ecx + 0x4u;  // 0045A4BC add ecx, 0x04
    if (c.ecx != c.edx) goto loc_0045A4B0;  // 0045A4C1 jnz 0x0045A4B0
loc_0045A4C3:
    c.esi = Pop(c);  // 0045A4C3 pop esi
    return Ret(c, 0x4);  // 0045A4C4 ret 0x04
}

// std_copy_backward_u32_PROLOGUE (0045BCA0): (first, last, dest_end) the words of first..last copied backwards to end at dest_end; returns the destination's start
void std_copy_backward_u32_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 0045BCA0 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0045BCA4 mov edx, [esp+0x04]
    ua = c.edx; ub = c.ecx;
    c.eax = R32(c.esp + 0xCu);  // 0045BCAA mov eax, [esp+0x0C]
    if (ua == ub) goto loc_0045BCC1;  // 0045BCAE jz 0x0045BCC1
    Push(c, c.esi);  // 0045BCB0 push esi
loc_0045BCB1:
    c.esi = R32(c.ecx - 0x4u);  // 0045BCB1 mov esi, [ecx-0x04]
    c.ecx = c.ecx - 0x4u;  // 0045BCB4 sub ecx, 0x04
    c.eax = c.eax - 0x4u;  // 0045BCB7 sub eax, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.eax, c.esi);  // 0045BCBC mov [eax], esi
    if (ua != ub) goto loc_0045BCB1;  // 0045BCBE jnz 0x0045BCB1
    c.esi = Pop(c);  // 0045BCC0 pop esi
loc_0045BCC1:
    return Ret(c);  // 0045BCC1 ret
}

// AllocAndConstruct1C_PROLOGUE (0045C120): (n; ret 4) n 0x1C-byte objects allocated (0x2FB3D0) and each built (0x45BCD0) in an SEH frame (none built when the block is null); returns the block
void AllocAndConstruct1C_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0045C120 push 0xFFFFFFFF
    Push(c, 0x33DEB1u);  // 0045C122 push 0x33DEB1
    c.eax = R32(c.fs_base);  // 0045C127 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045C12D push eax
    W32(c.fs_base, c.esp);  // 0045C12E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045C135 push ecx
    Push(c, c.ebx);  // 0045C136 push ebx
    Push(c, c.esi);  // 0045C137 push esi
    Push(c, c.edi);  // 0045C138 push edi
    c.edi = R32(c.esp + 0x20u);  // 0045C139 mov edi, [esp+0x20]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x1Cu));  // 0045C13D imul edi, edi, 0x1C
    Push(c, 0x4u);  // 0045C140 push 0x04
    Push(c, c.edi);  // 0045C142 push edi
    CallAt(c, 0x002FB3D0, 0x0045C148);  // 0045C143 call 0x002FB3D0
    c.ebx = c.eax;  // 0045C148 mov ebx, eax
    c.edi = c.edi + c.ebx;  // 0045C14A add edi, ebx
    c.esp = c.esp + 0x8u;  // 0045C14C add esp, 0x08
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 0045C151 mov esi, ebx
    W32(c.esp + 0x20u, c.esi);  // 0045C153 mov [esp+0x20], esi
    if (ua == ub) goto loc_0045C18A;  // 0045C157 jz 0x0045C18A
    c.esp = c.esp;  // 0045C159 lea esp, [esp]
loc_0045C160:
    W32(c.esp + 0xCu, c.esi);  // 0045C160 mov [esp+0x0C], esi
    ua = c.esi;
    W32(c.esp + 0x18u, 0x0u);  // 0045C166 mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 0045C16E jz 0x0045C177
        c.ecx = c.esi;  // 0045C170 mov ecx, esi
        CallAt(c, 0x0045BCD0, 0x0045C177);  // 0045C172 call 0x0045BCD0
    }
    c.esi = c.esi + 0x1Cu;  // 0045C177 add esi, 0x1C
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0045C17C mov dword ptr [esp+0x18], 0xFFFFFFFF
    W32(c.esp + 0x20u, c.esi);  // 0045C184 mov [esp+0x20], esi
    if (ua != ub) goto loc_0045C160;  // 0045C188 jnz 0x0045C160
loc_0045C18A:
    c.ecx = R32(c.esp + 0x10u);  // 0045C18A mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0045C18E pop edi
    c.esi = Pop(c);  // 0045C18F pop esi
    c.eax = c.ebx;  // 0045C190 mov eax, ebx
    c.ebx = Pop(c);  // 0045C192 pop ebx
    W32(c.fs_base, c.ecx);  // 0045C193 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045C19A add esp, 0x10
    return Ret(c, 0x4);  // 0045C19D ret 0x04
}

// AllocRecords34_PROLOGUE (0045C1A0): (n; ret 4) n 0x34-byte records allocated (0x2FB3D0), each {[0x922EC0], 0, 0, [0x922EB4], three floats [0x922EAC], six floats [0x922EB8]} (none written when the block is null); returns the block
void AllocRecords34_PROLOGUE(X86Context& c) {
    Push(c, c.esi);  // 0045C1A0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0045C1A1 mov esi, [esp+0x08]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x34u));  // 0045C1A5 imul esi, esi, 0x34
    Push(c, 0x4u);  // 0045C1A8 push 0x04
    Push(c, c.esi);  // 0045C1AA push esi
    CallAt(c, 0x002FB3D0, 0x0045C1B0);  // 0045C1AB call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0045C1B0 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0045C1B3 add esp, 0x08
    if (c.eax == c.edx) goto loc_0045C26A;  // 0045C1B8 jz 0x0045C26A
    c.ecx = c.eax + 0x24u;  // 0045C1BE lea ecx, [eax+0x24]
    c.esi = 0u;  // 0045C1C1 xor esi, esi
    Push(c, c.edi);  // 0045C1C3 push edi
loc_0045C1C4:
    c.edi = c.ecx - 0x24u;  // 0045C1C4 lea edi, [ecx-0x24]
    if (c.edi != 0) {  // 0045C1C9 jz 0x0045C25B
        c.edi = R32(0x922EC0u);  // 0045C1CF mov edi, [0x00922EC0]
        W32(c.ecx - 0x24u, c.edi);  // 0045C1D5 mov [ecx-0x24], edi
        W32(c.ecx - 0x20u, c.esi);  // 0045C1D8 mov [ecx-0x20], esi
        W32(c.ecx - 0x1Cu, c.esi);  // 0045C1DB mov [ecx-0x1C], esi
        c.edi = R32(0x922EB4u);  // 0045C1DE mov edi, [0x00922EB4]
        W32(c.ecx - 0x18u, c.edi);  // 0045C1E4 mov [ecx-0x18], edi
        LoadSS(c, 0, R32(0x922EACu));  // 0045C1E7 movss xmm0, dword ptr [0x00922EAC]
        W32(c.ecx - 0x14u, c.xmm[0].u[0]);  // 0045C1EF movss [ecx-0x14], xmm0
        LoadSS(c, 0, R32(0x922EACu));  // 0045C1F4 movss xmm0, dword ptr [0x00922EAC]
        W32(c.ecx - 0x10u, c.xmm[0].u[0]);  // 0045C1FC movss [ecx-0x10], xmm0
        LoadSS(c, 0, R32(0x922EACu));  // 0045C201 movss xmm0, dword ptr [0x00922EAC]
        W32(c.ecx - 0xCu, c.xmm[0].u[0]);  // 0045C209 movss [ecx-0x0C], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045C20E movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x8u, c.xmm[0].u[0]);  // 0045C216 movss [ecx-0x08], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045C21B movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x4u, c.xmm[0].u[0]);  // 0045C223 movss [ecx-0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045C228 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx, c.xmm[0].u[0]);  // 0045C230 movss [ecx], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045C234 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 0045C23C movss [ecx+0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045C241 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 0045C249 movss [ecx+0x08], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0045C24E movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 0045C256 movss [ecx+0x0C], xmm0
    }
    c.ecx = c.ecx + 0x34u;  // 0045C25B add ecx, 0x34
    c.edi = c.ecx - 0x24u;  // 0045C25E lea edi, [ecx-0x24]
    if (c.edi != c.edx) goto loc_0045C1C4;  // 0045C263 jnz 0x0045C1C4
    c.edi = Pop(c);  // 0045C269 pop edi
loc_0045C26A:
    c.esi = Pop(c);  // 0045C26A pop esi
    return Ret(c, 0x4);  // 0045C26B ret 0x04
}

// Vec3Vector_Assign_PROLOGUE (0045C410): (ecx vector {data, capacity, count}, source*; ret 4) the old data freed (0x2F5E10) when set; when the source has entries: a buffer for its capacity (AllocVec3s_PROLOGUE), the count 12-byte entries copied and data, count and capacity taken from the source; else all three zeroed
void Vec3Vector_Assign_PROLOGUE(X86Context& c) {
    Push(c, c.ebx);  // 0045C410 push ebx
    Push(c, c.esi);  // 0045C411 push esi
    Push(c, c.edi);  // 0045C412 push edi
    c.edi = c.ecx;  // 0045C413 mov edi, ecx
    c.eax = R32(c.edi);  // 0045C415 mov eax, [edi]
    c.ebx = 0u;  // 0045C417 xor ebx, ebx
    if (c.eax != c.ebx) {  // 0045C41B jz 0x0045C426
        Push(c, c.eax);  // 0045C41D push eax
        CallAt(c, 0x002F5E10, 0x0045C423);  // 0045C41E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045C423 add esp, 0x04
    }
    c.esi = R32(c.esp + 0x10u);  // 0045C426 mov esi, [esp+0x10]
    if (R32(c.esi + 0x8u) == c.ebx) goto loc_0045C48E;  // 0045C42D jz 0x0045C48E
    c.eax = R32(c.esi + 0x4u);  // 0045C42F mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045C432 push eax
    c.ecx = c.edi;  // 0045C433 mov ecx, edi
    CallAt(c, 0x0045A240, 0x0045C43A);  // 0045C435 call 0x0045A240
    W32(c.esp + 0x10u, c.eax);  // 0045C43A mov [esp+0x10], eax
    c.eax = R32(c.esi + 0x8u);  // 0045C43E mov eax, [esi+0x08]
    c.edx = 0u;  // 0045C441 xor edx, edx
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_0045C476;  // 0045C445 jle 0x0045C476
    c.ecx = 0u;  // 0045C447 xor ecx, ecx
    Push(c, c.ebp);  // 0045C449 push ebp
    c.ebx = c.ebx;  // 0045C44A lea ebx, [ebx]
loc_0045C450:
    c.eax = R32(c.esi);  // 0045C450 mov eax, [esi]
    c.ebx = R32(c.esp + 0x14u);  // 0045C452 mov ebx, [esp+0x14]
    c.eax = c.eax + c.ecx;  // 0045C456 add eax, ecx
    c.ebp = R32(c.eax);  // 0045C458 mov ebp, [eax]
    c.ebx = c.ebx + c.ecx;  // 0045C45A add ebx, ecx
    W32(c.ebx, c.ebp);  // 0045C45C mov [ebx], ebp
    c.ebp = R32(c.eax + 0x4u);  // 0045C45E mov ebp, [eax+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 0045C461 mov [ebx+0x04], ebp
    c.eax = R32(c.eax + 0x8u);  // 0045C464 mov eax, [eax+0x08]
    W32(c.ebx + 0x8u, c.eax);  // 0045C467 mov [ebx+0x08], eax
    c.eax = R32(c.esi + 0x8u);  // 0045C46A mov eax, [esi+0x08]
    c.edx = c.edx + 1u;  // 0045C46D inc edx
    c.ecx = c.ecx + 0xCu;  // 0045C46E add ecx, 0x0C
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_0045C450;  // 0045C473 jl 0x0045C450
    c.ebp = Pop(c);  // 0045C475 pop ebp
loc_0045C476:
    c.ecx = R32(c.esp + 0x10u);  // 0045C476 mov ecx, [esp+0x10]
    W32(c.edi, c.ecx);  // 0045C47A mov [edi], ecx
    c.edx = R32(c.esi + 0x8u);  // 0045C47C mov edx, [esi+0x08]
    W32(c.edi + 0x8u, c.edx);  // 0045C47F mov [edi+0x08], edx
    c.eax = R32(c.esi + 0x4u);  // 0045C482 mov eax, [esi+0x04]
    W32(c.edi + 0x4u, c.eax);  // 0045C485 mov [edi+0x04], eax
    c.edi = Pop(c);  // 0045C488 pop edi
    c.esi = Pop(c);  // 0045C489 pop esi
    c.ebx = Pop(c);  // 0045C48A pop ebx
    return Ret(c, 0x4);  // 0045C48B ret 0x04
loc_0045C48E:
    W32(c.edi, c.ebx);  // 0045C48E mov [edi], ebx
    W32(c.edi + 0x8u, c.ebx);  // 0045C490 mov [edi+0x08], ebx
    W32(c.edi + 0x4u, c.ebx);  // 0045C493 mov [edi+0x04], ebx
    c.edi = Pop(c);  // 0045C496 pop edi
    c.esi = Pop(c);  // 0045C497 pop esi
    c.ebx = Pop(c);  // 0045C498 pop ebx
    return Ret(c, 0x4);  // 0045C499 ret 0x04
}

// PtrVector_PushBack_PROLOGUE (0045C550): (ecx vector {data, capacity, count}, value*; ret 4) when count has reached capacity: a buffer of count+4 words got (AllocWords_FilledMinus1_PROLOGUE), the words copied, the old data freed (0x2F5E10) and capacity set to count+4; then data[count] = *value and count raised
void PtrVector_PushBack_PROLOGUE(X86Context& c) {
    Push(c, c.esi);  // 0045C550 push esi
    c.esi = c.ecx;  // 0045C551 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0045C553 mov eax, [esi+0x08]
    if (c.eax < R32(c.esi + 0x4u)) goto loc_0045C59B;  // 0045C559 jb 0x0045C59B
    Push(c, c.ebx);  // 0045C55B push ebx
    c.ebx = c.eax + 0x4u;  // 0045C55C lea ebx, [eax+0x04]
    Push(c, c.edi);  // 0045C55F push edi
    c.eax = c.eax + 1u;  // 0045C560 inc eax
    Push(c, c.eax);  // 0045C561 push eax
    Push(c, c.ebx);  // 0045C562 push ebx
    c.ecx = c.esi;  // 0045C563 mov ecx, esi
    CallAt(c, 0x0045A410, 0x0045C56A);  // 0045C565 call 0x0045A410
    c.ecx = R32(c.esi + 0x8u);  // 0045C56A mov ecx, [esi+0x08]
    c.edi = c.eax;  // 0045C56D mov edi, eax
    c.eax = 0u;  // 0045C56F xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0045C585;  // 0045C573 jbe 0x0045C585
loc_0045C575:
    c.ecx = R32(c.esi);  // 0045C575 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 0045C577 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 0045C57A mov [edi+eax*4], edx
    c.ecx = R32(c.esi + 0x8u);  // 0045C57D mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 0045C580 inc eax
    if (c.eax < c.ecx) goto loc_0045C575;  // 0045C583 jb 0x0045C575
loc_0045C585:
    c.eax = R32(c.esi);  // 0045C585 mov eax, [esi]
    if (c.eax != 0) {  // 0045C589 jz 0x0045C594
        Push(c, c.eax);  // 0045C58B push eax
        CallAt(c, 0x002F5E10, 0x0045C591);  // 0045C58C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045C591 add esp, 0x04
    }
    W32(c.esi, c.edi);  // 0045C594 mov [esi], edi
    c.edi = Pop(c);  // 0045C596 pop edi
    W32(c.esi + 0x4u, c.ebx);  // 0045C597 mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 0045C59A pop ebx
loc_0045C59B:
    c.eax = R32(c.esi + 0x8u);  // 0045C59B mov eax, [esi+0x08]
    c.edx = R32(c.esp + 0x8u);  // 0045C59E mov edx, [esp+0x08]
    c.ecx = R32(c.esi);  // 0045C5A2 mov ecx, [esi]
    c.edx = R32(c.edx);  // 0045C5A4 mov edx, [edx]
    W32(c.ecx + c.eax * 4, c.edx);  // 0045C5A6 mov [ecx+eax*4], edx
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 0045C5A9 inc [esi+0x08]
    c.esi = Pop(c);  // 0045C5AC pop esi
    return Ret(c, 0x4);  // 0045C5AD ret 0x04
}

// Record34Vector_Assign_PROLOGUE (0045C6B0): (ecx vector {data, capacity, count}, source*; ret 4) the old data freed (0x2F5E10) when set; when the source has entries: a buffer for its capacity (AllocRecords34_PROLOGUE), the count 0x34-byte records copied (rep movsd) and data, count and capacity taken from the source; else all three zeroed
void Record34Vector_Assign_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0045C6B0 push ecx
    Push(c, c.ebx);  // 0045C6B1 push ebx
    Push(c, c.esi);  // 0045C6B2 push esi
    c.esi = c.ecx;  // 0045C6B3 mov esi, ecx
    c.eax = R32(c.esi);  // 0045C6B5 mov eax, [esi]
    Push(c, c.edi);  // 0045C6B7 push edi
    c.edi = 0u;  // 0045C6B8 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xCu, c.esi);  // 0045C6BC mov [esp+0x0C], esi
    if (ua != ub) {  // 0045C6C0 jz 0x0045C6CB
        Push(c, c.eax);  // 0045C6C2 push eax
        CallAt(c, 0x002F5E10, 0x0045C6C8);  // 0045C6C3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045C6C8 add esp, 0x04
    }
    c.ebx = R32(c.esp + 0x14u);  // 0045C6CB mov ebx, [esp+0x14]
    if (R32(c.ebx + 0x8u) == c.edi) goto loc_0045C723;  // 0045C6D2 jz 0x0045C723
    c.eax = R32(c.ebx + 0x4u);  // 0045C6D4 mov eax, [ebx+0x04]
    Push(c, c.ebp);  // 0045C6D7 push ebp
    Push(c, c.eax);  // 0045C6D8 push eax
    c.ecx = c.esi;  // 0045C6D9 mov ecx, esi
    CallAt(c, 0x0045C1A0, 0x0045C6E0);  // 0045C6DB call 0x0045C1A0
    c.ecx = R32(c.ebx + 0x8u);  // 0045C6E0 mov ecx, [ebx+0x08]
    c.ebp = c.eax;  // 0045C6E3 mov ebp, eax
    c.eax = 0u;  // 0045C6E5 xor eax, eax
    if (int32_t(c.ecx) <= int32_t(c.edi)) goto loc_0045C70D;  // 0045C6E9 jle 0x0045C70D
    c.edx = 0u;  // 0045C6EB xor edx, edx
    c.ecx = c.ecx;  // 0045C6ED lea ecx, [ecx]
loc_0045C6F0:
    c.esi = R32(c.ebx);  // 0045C6F0 mov esi, [ebx]
    c.esi = c.esi + c.edx;  // 0045C6F2 add esi, edx
    c.edi = c.edx + c.ebp * 1;  // 0045C6F4 lea edi, [edx+ebp*1]
    c.ecx = 0xDu;  // 0045C6F7 mov ecx, 0x0D
    x86_rep_movs(c, kernel::g_base, 4);  // 0045C6FC rep movsd
    c.ecx = R32(c.ebx + 0x8u);  // 0045C6FE mov ecx, [ebx+0x08]
    c.eax = c.eax + 1u;  // 0045C701 inc eax
    c.edx = c.edx + 0x34u;  // 0045C702 add edx, 0x34
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0045C6F0;  // 0045C707 jl 0x0045C6F0
    c.esi = R32(c.esp + 0x10u);  // 0045C709 mov esi, [esp+0x10]
loc_0045C70D:
    W32(c.esi, c.ebp);  // 0045C70D mov [esi], ebp
    c.eax = R32(c.ebx + 0x8u);  // 0045C70F mov eax, [ebx+0x08]
    c.ebp = Pop(c);  // 0045C712 pop ebp
    W32(c.esi + 0x8u, c.eax);  // 0045C713 mov [esi+0x08], eax
    c.ecx = R32(c.ebx + 0x4u);  // 0045C716 mov ecx, [ebx+0x04]
    c.edi = Pop(c);  // 0045C719 pop edi
    W32(c.esi + 0x4u, c.ecx);  // 0045C71A mov [esi+0x04], ecx
    c.esi = Pop(c);  // 0045C71D pop esi
    c.ebx = Pop(c);  // 0045C71E pop ebx
    c.ecx = Pop(c);  // 0045C71F pop ecx
    return Ret(c, 0x4);  // 0045C720 ret 0x04
loc_0045C723:
    W32(c.esi, c.edi);  // 0045C723 mov [esi], edi
    W32(c.esi + 0x8u, c.edi);  // 0045C725 mov [esi+0x08], edi
    W32(c.esi + 0x4u, c.edi);  // 0045C728 mov [esi+0x04], edi
    c.edi = Pop(c);  // 0045C72B pop edi
    c.esi = Pop(c);  // 0045C72C pop esi
    c.ebx = Pop(c);  // 0045C72D pop ebx
    c.ecx = Pop(c);  // 0045C72E pop ecx
    return Ret(c, 0x4);  // 0045C72F ret 0x04
}

// WordVector_Assign_PROLOGUE (0045C740): (ecx vector {data, capacity, count}, source*; ret 4) the old data freed (0x2F5E10) when set; when the source has entries: a buffer of its capacity in words allocated (0x2FB3D0), the count words copied and data, count and capacity taken from the source; else all three zeroed
void WordVector_Assign_PROLOGUE(X86Context& c) {
    Push(c, c.esi);  // 0045C740 push esi
    Push(c, c.edi);  // 0045C741 push edi
    c.edi = c.ecx;  // 0045C742 mov edi, ecx
    c.eax = R32(c.edi);  // 0045C744 mov eax, [edi]
    if (c.eax != 0) {  // 0045C748 jz 0x0045C753
        Push(c, c.eax);  // 0045C74A push eax
        CallAt(c, 0x002F5E10, 0x0045C750);  // 0045C74B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045C750 add esp, 0x04
    }
    c.esi = R32(c.esp + 0xCu);  // 0045C753 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x8u);  // 0045C757 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0045C79B;  // 0045C75C jz 0x0045C79B
    c.eax = R32(c.esi + 0x4u);  // 0045C75E mov eax, [esi+0x04]
    c.eax = c.eax << 2u;  // 0045C761 shl eax, 0x02
    Push(c, 0x4u);  // 0045C764 push 0x04
    Push(c, c.eax);  // 0045C766 push eax
    CallAt(c, 0x002FB3D0, 0x0045C76C);  // 0045C767 call 0x002FB3D0
    c.edx = R32(c.esi + 0x8u);  // 0045C76C mov edx, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 0045C76F add esp, 0x08
    c.ecx = 0u;  // 0045C772 xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0045C788;  // 0045C776 jle 0x0045C788
loc_0045C778:
    c.edx = R32(c.esi);  // 0045C778 mov edx, [esi]
    c.edx = R32(c.edx + c.ecx * 4);  // 0045C77A mov edx, [edx+ecx*4]
    W32(c.eax + c.ecx * 4, c.edx);  // 0045C77D mov [eax+ecx*4], edx
    c.edx = R32(c.esi + 0x8u);  // 0045C780 mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0045C783 inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0045C778;  // 0045C786 jl 0x0045C778
loc_0045C788:
    W32(c.edi, c.eax);  // 0045C788 mov [edi], eax
    c.eax = R32(c.esi + 0x8u);  // 0045C78A mov eax, [esi+0x08]
    W32(c.edi + 0x8u, c.eax);  // 0045C78D mov [edi+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 0045C790 mov ecx, [esi+0x04]
    W32(c.edi + 0x4u, c.ecx);  // 0045C793 mov [edi+0x04], ecx
    c.edi = Pop(c);  // 0045C796 pop edi
    c.esi = Pop(c);  // 0045C797 pop esi
    return Ret(c, 0x4);  // 0045C798 ret 0x04
loc_0045C79B:
    W32(c.edi, 0x0u);  // 0045C79B mov dword ptr [edi], 0x00
    W32(c.edi + 0x8u, 0x0u);  // 0045C7A1 mov dword ptr [edi+0x08], 0x00
    W32(c.edi + 0x4u, 0x0u);  // 0045C7A8 mov dword ptr [edi+0x04], 0x00
    c.edi = Pop(c);  // 0045C7AF pop edi
    c.esi = Pop(c);  // 0045C7B0 pop esi
    return Ret(c, 0x4);  // 0045C7B1 ret 0x04
}

// Vec6Vector_Assign_PROLOGUE (0045C7C0): (ecx vector {data, capacity, count}, source*; ret 4) the old data freed (0x2F5E10) when set; when the source has entries: a buffer for its capacity (AllocVec6s_PROLOGUE), the count 24-byte entries copied and data, count and capacity taken from the source; else all three zeroed
void Vec6Vector_Assign_PROLOGUE(X86Context& c) {
    Push(c, c.ebx);  // 0045C7C0 push ebx
    Push(c, c.esi);  // 0045C7C1 push esi
    Push(c, c.edi);  // 0045C7C2 push edi
    c.edi = c.ecx;  // 0045C7C3 mov edi, ecx
    c.eax = R32(c.edi);  // 0045C7C5 mov eax, [edi]
    c.ebx = 0u;  // 0045C7C7 xor ebx, ebx
    if (c.eax != c.ebx) {  // 0045C7CB jz 0x0045C7D6
        Push(c, c.eax);  // 0045C7CD push eax
        CallAt(c, 0x002F5E10, 0x0045C7D3);  // 0045C7CE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045C7D3 add esp, 0x04
    }
    c.esi = R32(c.esp + 0x10u);  // 0045C7D6 mov esi, [esp+0x10]
    if (R32(c.esi + 0x8u) == c.ebx) goto loc_0045C850;  // 0045C7DD jz 0x0045C850
    c.eax = R32(c.esi + 0x4u);  // 0045C7DF mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045C7E2 push eax
    c.ecx = c.edi;  // 0045C7E3 mov ecx, edi
    CallAt(c, 0x0045A2A0, 0x0045C7EA);  // 0045C7E5 call 0x0045A2A0
    W32(c.esp + 0x10u, c.eax);  // 0045C7EA mov [esp+0x10], eax
    c.eax = R32(c.esi + 0x8u);  // 0045C7EE mov eax, [esi+0x08]
    c.edx = 0u;  // 0045C7F1 xor edx, edx
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_0045C838;  // 0045C7F5 jle 0x0045C838
    c.ecx = 0u;  // 0045C7F7 xor ecx, ecx
    Push(c, c.ebp);  // 0045C7F9 push ebp
    c.ebx = c.ebx;  // 0045C7FA lea ebx, [ebx]
loc_0045C800:
    c.eax = R32(c.esi);  // 0045C800 mov eax, [esi]
    c.ebx = R32(c.esp + 0x14u);  // 0045C802 mov ebx, [esp+0x14]
    c.eax = c.eax + c.ecx;  // 0045C806 add eax, ecx
    c.ebp = R32(c.eax);  // 0045C808 mov ebp, [eax]
    c.ebx = c.ebx + c.ecx;  // 0045C80A add ebx, ecx
    W32(c.ebx, c.ebp);  // 0045C80C mov [ebx], ebp
    c.ebp = R32(c.eax + 0x4u);  // 0045C80E mov ebp, [eax+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 0045C811 mov [ebx+0x04], ebp
    c.ebp = R32(c.eax + 0x8u);  // 0045C814 mov ebp, [eax+0x08]
    W32(c.ebx + 0x8u, c.ebp);  // 0045C817 mov [ebx+0x08], ebp
    c.ebp = R32(c.eax + 0xCu);  // 0045C81A mov ebp, [eax+0x0C]
    W32(c.ebx + 0xCu, c.ebp);  // 0045C81D mov [ebx+0x0C], ebp
    c.ebp = R32(c.eax + 0x10u);  // 0045C820 mov ebp, [eax+0x10]
    W32(c.ebx + 0x10u, c.ebp);  // 0045C823 mov [ebx+0x10], ebp
    c.eax = R32(c.eax + 0x14u);  // 0045C826 mov eax, [eax+0x14]
    W32(c.ebx + 0x14u, c.eax);  // 0045C829 mov [ebx+0x14], eax
    c.eax = R32(c.esi + 0x8u);  // 0045C82C mov eax, [esi+0x08]
    c.edx = c.edx + 1u;  // 0045C82F inc edx
    c.ecx = c.ecx + 0x18u;  // 0045C830 add ecx, 0x18
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_0045C800;  // 0045C835 jl 0x0045C800
    c.ebp = Pop(c);  // 0045C837 pop ebp
loc_0045C838:
    c.ecx = R32(c.esp + 0x10u);  // 0045C838 mov ecx, [esp+0x10]
    W32(c.edi, c.ecx);  // 0045C83C mov [edi], ecx
    c.edx = R32(c.esi + 0x8u);  // 0045C83E mov edx, [esi+0x08]
    W32(c.edi + 0x8u, c.edx);  // 0045C841 mov [edi+0x08], edx
    c.eax = R32(c.esi + 0x4u);  // 0045C844 mov eax, [esi+0x04]
    W32(c.edi + 0x4u, c.eax);  // 0045C847 mov [edi+0x04], eax
    c.edi = Pop(c);  // 0045C84A pop edi
    c.esi = Pop(c);  // 0045C84B pop esi
    c.ebx = Pop(c);  // 0045C84C pop ebx
    return Ret(c, 0x4);  // 0045C84D ret 0x04
loc_0045C850:
    W32(c.edi, c.ebx);  // 0045C850 mov [edi], ebx
    W32(c.edi + 0x8u, c.ebx);  // 0045C852 mov [edi+0x08], ebx
    W32(c.edi + 0x4u, c.ebx);  // 0045C855 mov [edi+0x04], ebx
    c.edi = Pop(c);  // 0045C858 pop edi
    c.esi = Pop(c);  // 0045C859 pop esi
    c.ebx = Pop(c);  // 0045C85A pop ebx
    return Ret(c, 0x4);  // 0045C85B ret 0x04
}

// ByteVector_Assign_PROLOGUE (0045C860): (ecx vector {data, capacity, count}, source*; ret 4) the old data freed (0x2F5E10) when set; when the source has entries: a buffer of its capacity in bytes allocated (0x2FB3D0), the count bytes copied and data, count and capacity taken from the source; else all three zeroed
void ByteVector_Assign_PROLOGUE(X86Context& c) {
    Push(c, c.esi);  // 0045C860 push esi
    Push(c, c.edi);  // 0045C861 push edi
    c.edi = c.ecx;  // 0045C862 mov edi, ecx
    c.eax = R32(c.edi);  // 0045C864 mov eax, [edi]
    if (c.eax != 0) {  // 0045C868 jz 0x0045C873
        Push(c, c.eax);  // 0045C86A push eax
        CallAt(c, 0x002F5E10, 0x0045C870);  // 0045C86B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045C870 add esp, 0x04
    }
    c.esi = R32(c.esp + 0xCu);  // 0045C873 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x8u);  // 0045C877 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0045C8B8;  // 0045C87C jz 0x0045C8B8
    c.eax = R32(c.esi + 0x4u);  // 0045C87E mov eax, [esi+0x04]
    Push(c, 0x4u);  // 0045C881 push 0x04
    Push(c, c.eax);  // 0045C883 push eax
    CallAt(c, 0x002FB3D0, 0x0045C889);  // 0045C884 call 0x002FB3D0
    c.edx = R32(c.esi + 0x8u);  // 0045C889 mov edx, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 0045C88C add esp, 0x08
    c.ecx = 0u;  // 0045C88F xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0045C8A5;  // 0045C893 jle 0x0045C8A5
loc_0045C895:
    c.edx = R32(c.esi);  // 0045C895 mov edx, [esi]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.edx * 1)));  // 0045C897 mov dl, byte ptr [ecx+edx*1]
    W8(c.eax + c.ecx * 1, uint8_t((c.edx & 0xFF)));  // 0045C89A mov byte ptr [eax+ecx*1], dl
    c.edx = R32(c.esi + 0x8u);  // 0045C89D mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0045C8A0 inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0045C895;  // 0045C8A3 jl 0x0045C895
loc_0045C8A5:
    W32(c.edi, c.eax);  // 0045C8A5 mov [edi], eax
    c.eax = R32(c.esi + 0x8u);  // 0045C8A7 mov eax, [esi+0x08]
    W32(c.edi + 0x8u, c.eax);  // 0045C8AA mov [edi+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 0045C8AD mov ecx, [esi+0x04]
    W32(c.edi + 0x4u, c.ecx);  // 0045C8B0 mov [edi+0x04], ecx
    c.edi = Pop(c);  // 0045C8B3 pop edi
    c.esi = Pop(c);  // 0045C8B4 pop esi
    return Ret(c, 0x4);  // 0045C8B5 ret 0x04
loc_0045C8B8:
    W32(c.edi, 0x0u);  // 0045C8B8 mov dword ptr [edi], 0x00
    W32(c.edi + 0x8u, 0x0u);  // 0045C8BE mov dword ptr [edi+0x08], 0x00
    W32(c.edi + 0x4u, 0x0u);  // 0045C8C5 mov dword ptr [edi+0x04], 0x00
    c.edi = Pop(c);  // 0045C8CC pop edi
    c.esi = Pop(c);  // 0045C8CD pop esi
    return Ret(c, 0x4);  // 0045C8CE ret 0x04
}

// PairVector_Assign_PROLOGUE (0045C8E0): (ecx vector {data, capacity, count}, source*; ret 4) the old data freed (0x2F5E10) when set; when the source has entries: a buffer for its capacity (AllocPairs_PROLOGUE), the count 8-byte entries copied and data, count and capacity taken from the source; else all three zeroed
void PairVector_Assign_PROLOGUE(X86Context& c) {
    Push(c, c.ebx);  // 0045C8E0 push ebx
    Push(c, c.esi);  // 0045C8E1 push esi
    Push(c, c.edi);  // 0045C8E2 push edi
    c.edi = c.ecx;  // 0045C8E3 mov edi, ecx
    c.eax = R32(c.edi);  // 0045C8E5 mov eax, [edi]
    c.ebx = 0u;  // 0045C8E7 xor ebx, ebx
    if (c.eax != c.ebx) {  // 0045C8EB jz 0x0045C8F6
        Push(c, c.eax);  // 0045C8ED push eax
        CallAt(c, 0x002F5E10, 0x0045C8F3);  // 0045C8EE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0045C8F3 add esp, 0x04
    }
    c.esi = R32(c.esp + 0x10u);  // 0045C8F6 mov esi, [esp+0x10]
    if (R32(c.esi + 0x8u) == c.ebx) goto loc_0045C93F;  // 0045C8FD jz 0x0045C93F
    c.eax = R32(c.esi + 0x4u);  // 0045C8FF mov eax, [esi+0x04]
    Push(c, c.eax);  // 0045C902 push eax
    c.ecx = c.edi;  // 0045C903 mov ecx, edi
    CallAt(c, 0x0045A330, 0x0045C90A);  // 0045C905 call 0x0045A330
    c.edx = R32(c.esi + 0x8u);  // 0045C90A mov edx, [esi+0x08]
    c.ecx = 0u;  // 0045C90D xor ecx, ecx
    if (int32_t(c.edx) <= int32_t(c.ebx)) goto loc_0045C92B;  // 0045C911 jle 0x0045C92B
loc_0045C913:
    c.edx = R32(c.esi);  // 0045C913 mov edx, [esi]
    c.ebx = R32(c.edx + c.ecx * 8);  // 0045C915 mov ebx, [edx+ecx*8]
    W32(c.eax + c.ecx * 8, c.ebx);  // 0045C918 mov [eax+ecx*8], ebx
    c.edx = R32(c.edx + c.ecx * 8 + 0x4u);  // 0045C91B mov edx, [edx+ecx*8+0x04]
    W32(c.eax + c.ecx * 8 + 0x4u, c.edx);  // 0045C91F mov [eax+ecx*8+0x04], edx
    c.edx = R32(c.esi + 0x8u);  // 0045C923 mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0045C926 inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0045C913;  // 0045C929 jl 0x0045C913
loc_0045C92B:
    W32(c.edi, c.eax);  // 0045C92B mov [edi], eax
    c.eax = R32(c.esi + 0x8u);  // 0045C92D mov eax, [esi+0x08]
    W32(c.edi + 0x8u, c.eax);  // 0045C930 mov [edi+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 0045C933 mov ecx, [esi+0x04]
    W32(c.edi + 0x4u, c.ecx);  // 0045C936 mov [edi+0x04], ecx
    c.edi = Pop(c);  // 0045C939 pop edi
    c.esi = Pop(c);  // 0045C93A pop esi
    c.ebx = Pop(c);  // 0045C93B pop ebx
    return Ret(c, 0x4);  // 0045C93C ret 0x04
loc_0045C93F:
    W32(c.edi, c.ebx);  // 0045C93F mov [edi], ebx
    W32(c.edi + 0x8u, c.ebx);  // 0045C941 mov [edi+0x08], ebx
    W32(c.edi + 0x4u, c.ebx);  // 0045C944 mov [edi+0x04], ebx
    c.edi = Pop(c);  // 0045C947 pop edi
    c.esi = Pop(c);  // 0045C948 pop esi
    c.ebx = Pop(c);  // 0045C949 pop ebx
    return Ret(c, 0x4);  // 0045C94A ret 0x04
}

// AllocWords_Zeroed_PROLOGUE (0045C950): (n; ret 4) n words allocated (0x2FB3D0) and each set to 0 (none written when the block is null); returns the block
void AllocWords_Zeroed_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0045C950 push esi
    c.esi = R32(c.esp + 0x8u);  // 0045C951 mov esi, [esp+0x08]
    c.esi = c.esi << 2u;  // 0045C955 shl esi, 0x02
    Push(c, 0x4u);  // 0045C958 push 0x04
    Push(c, c.esi);  // 0045C95A push esi
    CallAt(c, 0x002FB3D0, 0x0045C960);  // 0045C95B call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0045C960 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0045C963 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0045C968 mov ecx, eax
    c.esi = Pop(c);  // 0045C96A pop esi
    if (ua == ub) goto loc_0045C981;  // 0045C96B jz 0x0045C981
    c.ecx = c.ecx;  // 0045C96D lea ecx, [ecx]
loc_0045C970:
    if (c.ecx != 0) {  // 0045C972 jz 0x0045C97A
        W32(c.ecx, 0x0u);  // 0045C974 mov dword ptr [ecx], 0x00
    }
    c.ecx = c.ecx + 0x4u;  // 0045C97A add ecx, 0x04
    if (c.ecx != c.edx) goto loc_0045C970;  // 0045C97F jnz 0x0045C970
loc_0045C981:
    return Ret(c, 0x4);  // 0045C981 ret 0x04
}

// std_uninitialized_copy_u32_PROLOGUE (0045C990): (first, last, dest) the words of first..last copied to dest, a word written only while dest is not null; returns the end of the destination
void std_uninitialized_copy_u32_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 0045C990 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 0045C994 mov edx, [esp+0x08]
    ua = c.ecx; ub = c.edx;
    c.eax = R32(c.esp + 0xCu);  // 0045C99A mov eax, [esp+0x0C]
    if (ua == ub) goto loc_0045C9B4;  // 0045C99E jz 0x0045C9B4
    Push(c, c.esi);  // 0045C9A0 push esi
loc_0045C9A1:
    if (c.eax != 0) {  // 0045C9A3 jz 0x0045C9A9
        c.esi = R32(c.ecx);  // 0045C9A5 mov esi, [ecx]
        W32(c.eax, c.esi);  // 0045C9A7 mov [eax], esi
    }
    c.ecx = c.ecx + 0x4u;  // 0045C9A9 add ecx, 0x04
    c.eax = c.eax + 0x4u;  // 0045C9AC add eax, 0x04
    if (c.ecx != c.edx) goto loc_0045C9A1;  // 0045C9B1 jnz 0x0045C9A1
    c.esi = Pop(c);  // 0045C9B3 pop esi
loc_0045C9B4:
    return Ret(c);  // 0045C9B4 ret
}

// ScrStringVector_Free_PROLOGUE (0045C9C0): (ecx vector {data, capacity, count}) when data is set: each of its count script strings released (0x11D640), then data freed (0x2F5E10)
void ScrStringVector_Free_PROLOGUE(X86Context& c) {
    Push(c, c.ebx);  // 0045C9C0 push ebx
    c.ebx = c.ecx;  // 0045C9C1 mov ebx, ecx
    Push(c, c.esi);  // 0045C9C3 push esi
    c.esi = R32(c.ebx);  // 0045C9C4 mov esi, [ebx]
    if (c.esi == 0) goto loc_0045C9EF;  // 0045C9C8 jz 0x0045C9EF
    c.eax = R32(c.ebx + 0x8u);  // 0045C9CA mov eax, [ebx+0x08]
    Push(c, c.edi);  // 0045C9CD push edi
    c.edi = c.esi + c.eax * 4;  // 0045C9CE lea edi, [esi+eax*4]
    if (c.esi == c.edi) goto loc_0045C9E3;  // 0045C9D3 jz 0x0045C9E3
loc_0045C9D5:
    c.ecx = c.esi;  // 0045C9D5 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0045C9DC);  // 0045C9D7 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0045C9DC add esi, 0x04
    if (c.esi != c.edi) goto loc_0045C9D5;  // 0045C9E1 jnz 0x0045C9D5
loc_0045C9E3:
    c.ecx = R32(c.ebx);  // 0045C9E3 mov ecx, [ebx]
    Push(c, c.ecx);  // 0045C9E5 push ecx
    CallAt(c, 0x002F5E10, 0x0045C9EB);  // 0045C9E6 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045C9EB add esp, 0x04
    c.edi = Pop(c);  // 0045C9EE pop edi
loc_0045C9EF:
    c.esi = Pop(c);  // 0045C9EF pop esi
    c.ebx = Pop(c);  // 0045C9F0 pop ebx
    return Ret(c);  // 0045C9F1 ret
}

// std_list_Clear_Plain_PROLOGUE (0045CA00): (ecx list) every node unlinked: the head made to point at itself, the size (+8) zeroed, then each node freed (0x2F5E10), walking until the head comes round
void std_list_Clear_Plain_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0045CA00 push esi
    c.esi = c.ecx;  // 0045CA01 mov esi, ecx
    c.ecx = R32(c.esi + 0x4u);  // 0045CA03 mov ecx, [esi+0x04]
    c.eax = R32(c.ecx);  // 0045CA06 mov eax, [ecx]
    W32(c.ecx, c.ecx);  // 0045CA08 mov [ecx], ecx
    c.ecx = R32(c.esi + 0x4u);  // 0045CA0A mov ecx, [esi+0x04]
    W32(c.ecx + 0x4u, c.ecx);  // 0045CA0D mov [ecx+0x04], ecx
    ua = c.eax; ub = R32(c.esi + 0x4u);
    W32(c.esi + 0x8u, 0x0u);  // 0045CA13 mov dword ptr [esi+0x08], 0x00
    if (ua == ub) goto loc_0045CA35;  // 0045CA1A jz 0x0045CA35
    Push(c, c.edi);  // 0045CA1C push edi
    c.ecx = c.ecx;  // 0045CA1D lea ecx, [ecx]
loc_0045CA20:
    c.edi = R32(c.eax);  // 0045CA20 mov edi, [eax]
    Push(c, c.eax);  // 0045CA22 push eax
    CallAt(c, 0x002F5E10, 0x0045CA28);  // 0045CA23 call 0x002F5E10
    c.ecx = R32(c.esi + 0x4u);  // 0045CA28 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x4u;  // 0045CA2B add esp, 0x04
    ua = c.edi; ub = c.ecx;
    c.eax = c.edi;  // 0045CA30 mov eax, edi
    if (ua != ub) goto loc_0045CA20;  // 0045CA32 jnz 0x0045CA20
    c.edi = Pop(c);  // 0045CA34 pop edi
loc_0045CA35:
    c.esi = Pop(c);  // 0045CA35 pop esi
    return Ret(c);  // 0045CA36 ret
}

// AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Ctor (0045D090): (ecx functor, body, ent*, arrent*, str*, i*, f*, f*, b*; ret 0x20) vtable 0x7F5F54, body at +4, the entity at +8, the entity array copied to +0xC (PtrVector_Assign_PROLOGUE_45C270, on a zeroed vector), the string copied to +0x18 (0x11D5E0), the words at +0x1C, +0x20, +0x24 and the byte at +0x28, in an SEH frame; returns the functor
void AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045D090 push 0xFFFFFFFF
    Push(c, 0x33DF73u);  // 0045D092 push 0x33DF73
    c.eax = R32(c.fs_base);  // 0045D097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045D09D push eax
    W32(c.fs_base, c.esp);  // 0045D09E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045D0A5 push ecx
    Push(c, c.esi);  // 0045D0A6 push esi
    c.esi = c.ecx;  // 0045D0A7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045D0A9 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0045D0AD mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0045D0B1 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0045D0B5 mov [esi+0x04], ecx
    W32(c.esi, 0x7F5F54u);  // 0045D0B8 mov dword ptr [esi], 0x7F5F54
    c.ecx = R32(c.edx);  // 0045D0BE mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0045D0C0 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0045D0C4 mov [esi+0x08], ecx
    c.eax = 0u;  // 0045D0C7 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0045D0C9 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0045D0CC push edx
    W32(c.esp + 0x14u, c.eax);  // 0045D0CD mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0045D0D1 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0045D0D3 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0045D0D6 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0045D0DE);  // 0045D0D9 call 0x0045C270
    c.eax = R32(c.esp + 0x24u);  // 0045D0DE mov eax, [esp+0x24]
    Push(c, c.eax);  // 0045D0E2 push eax
    c.ecx = c.esi + 0x18u;  // 0045D0E3 lea ecx, [esi+0x18]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0045D0E6 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0045D0F0);  // 0045D0EB call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 0045D0F0 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 0045D0F4 mov edx, [ecx]
    c.eax = R32(c.esp + 0x2Cu);  // 0045D0F6 mov eax, [esp+0x2C]
    W32(c.esi + 0x1Cu, c.edx);  // 0045D0FA mov [esi+0x1C], edx
    c.ecx = R32(c.eax);  // 0045D0FD mov ecx, [eax]
    c.edx = R32(c.esp + 0x30u);  // 0045D0FF mov edx, [esp+0x30]
    W32(c.esi + 0x20u, c.ecx);  // 0045D103 mov [esi+0x20], ecx
    c.eax = R32(c.edx);  // 0045D106 mov eax, [edx]
    c.ecx = R32(c.esp + 0x34u);  // 0045D108 mov ecx, [esp+0x34]
    W32(c.esi + 0x24u, c.eax);  // 0045D10C mov [esi+0x24], eax
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0045D10F mov dl, byte ptr [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 0045D111 mov ecx, [esp+0x08]
    W8(c.esi + 0x28u, uint8_t((c.edx & 0xFF)));  // 0045D115 mov byte ptr [esi+0x28], dl
    c.eax = c.esi;  // 0045D118 mov eax, esi
    c.esi = Pop(c);  // 0045D11A pop esi
    W32(c.fs_base, c.ecx);  // 0045D11B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045D122 add esp, 0x10
    return Ret(c, 0x20);  // 0045D125 ret 0x20
}

// AeThreadFunctor4_ent_arrent_vec_i_PROLOGUE_Ctor (0045D130): (ecx functor, body, ent*, arrent*, vec*, i*; ret 0x14) vtable 0x7F5F60, body at +4, the entity at +8, the entity array copied to +0xC (PtrVector_Assign_PROLOGUE_45C270, on a zeroed vector), the vector at +0x18 and the word at +0x24, in an SEH frame; returns the functor
void AeThreadFunctor4_ent_arrent_vec_i_PROLOGUE_Ctor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045D130 push 0xFFFFFFFF
    Push(c, 0x33E018u);  // 0045D132 push 0x33E018
    c.eax = R32(c.fs_base);  // 0045D137 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045D13D push eax
    W32(c.fs_base, c.esp);  // 0045D13E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045D145 push ecx
    Push(c, c.esi);  // 0045D146 push esi
    c.esi = c.ecx;  // 0045D147 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0045D149 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0045D14D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0045D151 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0045D155 mov [esi+0x04], ecx
    W32(c.esi, 0x7F5F60u);  // 0045D158 mov dword ptr [esi], 0x7F5F60
    c.ecx = R32(c.edx);  // 0045D15E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0045D160 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0045D164 mov [esi+0x08], ecx
    c.eax = 0u;  // 0045D167 xor eax, eax
    c.ecx = c.esi + 0xCu;  // 0045D169 lea ecx, [esi+0x0C]
    Push(c, c.edx);  // 0045D16C push edx
    W32(c.esp + 0x14u, c.eax);  // 0045D16D mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0045D171 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0045D173 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0045D176 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0045D17E);  // 0045D179 call 0x0045C270
    c.ecx = R32(c.esp + 0x24u);  // 0045D17E mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0045D182 mov edx, [ecx]
    c.eax = c.esi + 0x18u;  // 0045D184 lea eax, [esi+0x18]
    W32(c.eax, c.edx);  // 0045D187 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 0045D189 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0045D18C mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 0045D18F mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x28u);  // 0045D192 mov edx, [esp+0x28]
    W32(c.eax + 0x8u, c.ecx);  // 0045D196 mov [eax+0x08], ecx
    c.eax = R32(c.edx);  // 0045D199 mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0045D19B mov ecx, [esp+0x08]
    W32(c.esi + 0x24u, c.eax);  // 0045D19F mov [esi+0x24], eax
    c.eax = c.esi;  // 0045D1A2 mov eax, esi
    c.esi = Pop(c);  // 0045D1A4 pop esi
    W32(c.fs_base, c.ecx);  // 0045D1A5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045D1AC add esp, 0x10
    return Ret(c, 0x14);  // 0045D1AF ret 0x14
}

// std_list_BuyNodeScrString_PROLOGUE (0045D3B0): (next, prev, pair*; ret 0xC) a 0x10-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the script string at pair+4 copied to +0xC (0x11D5E0); returns the node
void std_list_BuyNodeScrString_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0045D3B0 push ebp
    c.ebp = c.esp;  // 0045D3B1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0045D3B3 push 0xFFFFFFFF
    Push(c, 0x33DEF1u);  // 0045D3B5 push 0x33DEF1
    c.eax = R32(c.fs_base);  // 0045D3BA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045D3C0 push eax
    W32(c.fs_base, c.esp);  // 0045D3C1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0045D3C8 sub esp, 0x0C
    Push(c, c.ebx);  // 0045D3CB push ebx
    Push(c, c.esi);  // 0045D3CC push esi
    Push(c, c.edi);  // 0045D3CD push edi
    W32(c.ebp - 0x10u, c.esp);  // 0045D3CE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0045D3D1 push 0x04
    Push(c, 0x10u);  // 0045D3D3 push 0x10
    CallAt(c, 0x002FB3D0, 0x0045D3DA);  // 0045D3D5 call 0x002FB3D0
    c.esi = c.eax;  // 0045D3DA mov esi, eax
    c.esp = c.esp + 0x8u;  // 0045D3DC add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0045D3DF mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0045D3E2 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 0045D3E9 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0045D3EE mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 0045D3F2 jz 0x0045D413
        c.eax = R32(c.ebp + 0x8u);  // 0045D3F4 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0045D3F7 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0045D3FA mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0045D3FC mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0045D3FF mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 0045D402 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 0045D404 add eax, 0x04
        Push(c, c.eax);  // 0045D407 push eax
        c.ecx = c.esi + 0xCu;  // 0045D408 lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.edx);  // 0045D40B mov [esi+0x08], edx
        CallAt(c, 0x0011D5E0, 0x0045D413);  // 0045D40E call 0x0011D5E0
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0045D413 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045D416 pop edi
    c.eax = c.esi;  // 0045D417 mov eax, esi
    c.esi = Pop(c);  // 0045D419 pop esi
    W32(c.fs_base, c.ecx);  // 0045D41A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045D421 pop ebx
    c.esp = c.ebp;  // 0045D422 mov esp, ebp
    c.ebp = Pop(c);  // 0045D424 pop ebp
    return Ret(c, 0xC);  // 0045D425 ret 0x0C
}

// std_uninitialized_fill_n_u32_PROLOGUE (0045D6E0): (dest, n, value*) n words from dest set to *value, a word written only while dest is not null
void std_uninitialized_fill_n_u32_PROLOGUE(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0045D6E0 mov eax, [esp+0x08]
    if (int32_t(c.eax) == 0) goto loc_0045D702;  // 0045D6E6 jbe 0x0045D702
    c.edx = R32(c.esp + 0xCu);  // 0045D6E8 mov edx, [esp+0x0C]
    c.ecx = c.eax;  // 0045D6EC mov ecx, eax
    c.eax = R32(c.esp + 0x4u);  // 0045D6EE mov eax, [esp+0x04]
    Push(c, c.esi);  // 0045D6F2 push esi
loc_0045D6F3:
    if (c.eax != 0) {  // 0045D6F5 jz 0x0045D6FB
        c.esi = R32(c.edx);  // 0045D6F7 mov esi, [edx]
        W32(c.eax, c.esi);  // 0045D6F9 mov [eax], esi
    }
    c.eax = c.eax + 0x4u;  // 0045D6FB add eax, 0x04
    c.ecx = c.ecx - 1u;  // 0045D6FE dec ecx
    if (c.ecx != 0) goto loc_0045D6F3;  // 0045D6FF jnz 0x0045D6F3
    c.esi = Pop(c);  // 0045D701 pop esi
loc_0045D702:
    return Ret(c);  // 0045D702 ret
}

// Vector1C_Free_PROLOGUE (0045DB80): (ecx vector {data, capacity, count} of 0x1C-byte objects) when data is set: each destroyed (0x458FD0), then data freed (0x2F5E10)
void Vector1C_Free_PROLOGUE(X86Context& c) {
    Push(c, c.ebx);  // 0045DB80 push ebx
    c.ebx = c.ecx;  // 0045DB81 mov ebx, ecx
    Push(c, c.esi);  // 0045DB83 push esi
    c.esi = R32(c.ebx);  // 0045DB84 mov esi, [ebx]
    if (c.esi == 0) goto loc_0045DBB1;  // 0045DB88 jz 0x0045DBB1
    Push(c, c.edi);  // 0045DB8A push edi
    c.edi = R32(c.ebx + 0x8u);  // 0045DB8B mov edi, [ebx+0x08]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x1Cu));  // 0045DB8E imul edi, edi, 0x1C
    c.edi = c.edi + c.esi;  // 0045DB91 add edi, esi
    if (c.esi == c.edi) goto loc_0045DBA5;  // 0045DB95 jz 0x0045DBA5
loc_0045DB97:
    c.ecx = c.esi;  // 0045DB97 mov ecx, esi
    CallAt(c, 0x00458FD0, 0x0045DB9E);  // 0045DB99 call 0x00458FD0
    c.esi = c.esi + 0x1Cu;  // 0045DB9E add esi, 0x1C
    if (c.esi != c.edi) goto loc_0045DB97;  // 0045DBA3 jnz 0x0045DB97
loc_0045DBA5:
    c.eax = R32(c.ebx);  // 0045DBA5 mov eax, [ebx]
    Push(c, c.eax);  // 0045DBA7 push eax
    CallAt(c, 0x002F5E10, 0x0045DBAD);  // 0045DBA8 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045DBAD add esp, 0x04
    c.edi = Pop(c);  // 0045DBB0 pop edi
loc_0045DBB1:
    c.esi = Pop(c);  // 0045DBB1 pop esi
    c.ebx = Pop(c);  // 0045DBB2 pop ebx
    return Ret(c);  // 0045DBB3 ret
}

// ScrStringVector_FreeAtC_PROLOGUE (0045E4F0): (ecx object, a script string vector at +0xC {data, capacity, count}) when data is set: each string released (0x11D640), then data freed (0x2F5E10)
void ScrStringVector_FreeAtC_PROLOGUE(X86Context& c) {
    Push(c, c.ebx);  // 0045E4F0 push ebx
    c.ebx = c.ecx;  // 0045E4F1 mov ebx, ecx
    Push(c, c.esi);  // 0045E4F3 push esi
    c.esi = R32(c.ebx + 0xCu);  // 0045E4F4 mov esi, [ebx+0x0C]
    if (c.esi == 0) goto loc_0045E521;  // 0045E4F9 jz 0x0045E521
    c.eax = R32(c.ebx + 0x14u);  // 0045E4FB mov eax, [ebx+0x14]
    Push(c, c.edi);  // 0045E4FE push edi
    c.edi = c.esi + c.eax * 4;  // 0045E4FF lea edi, [esi+eax*4]
    if (c.esi == c.edi) goto loc_0045E514;  // 0045E504 jz 0x0045E514
loc_0045E506:
    c.ecx = c.esi;  // 0045E506 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0045E50D);  // 0045E508 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0045E50D add esi, 0x04
    if (c.esi != c.edi) goto loc_0045E506;  // 0045E512 jnz 0x0045E506
loc_0045E514:
    c.ecx = R32(c.ebx + 0xCu);  // 0045E514 mov ecx, [ebx+0x0C]
    Push(c, c.ecx);  // 0045E517 push ecx
    CallAt(c, 0x002F5E10, 0x0045E51D);  // 0045E518 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045E51D add esp, 0x04
    c.edi = Pop(c);  // 0045E520 pop edi
loc_0045E521:
    c.esi = Pop(c);  // 0045E521 pop esi
    c.ebx = Pop(c);  // 0045E522 pop ebx
    return Ret(c);  // 0045E523 ret
}

// Vector1C_Delete_PROLOGUE (0045E660): (vector*) when the vector is not null: when its data is set each 0x1C-byte object destroyed (0x458FD0) and data freed, then the vector itself freed (0x2F5E10)
void Vector1C_Delete_PROLOGUE(X86Context& c) {
    Push(c, c.ebx);  // 0045E660 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0045E661 mov ebx, [esp+0x08]
    if (c.ebx == 0) goto loc_0045E6A4;  // 0045E667 jz 0x0045E6A4
    Push(c, c.esi);  // 0045E669 push esi
    c.esi = R32(c.ebx);  // 0045E66A mov esi, [ebx]
    if (c.esi == 0) goto loc_0045E69A;  // 0045E66E jz 0x0045E69A
    Push(c, c.edi);  // 0045E670 push edi
    c.edi = R32(c.ebx + 0x8u);  // 0045E671 mov edi, [ebx+0x08]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x1Cu));  // 0045E674 imul edi, edi, 0x1C
    c.edi = c.edi + c.esi;  // 0045E677 add edi, esi
    if (c.esi == c.edi) goto loc_0045E68E;  // 0045E67B jz 0x0045E68E
    c.ecx = c.ecx;  // 0045E67D lea ecx, [ecx]
loc_0045E680:
    c.ecx = c.esi;  // 0045E680 mov ecx, esi
    CallAt(c, 0x00458FD0, 0x0045E687);  // 0045E682 call 0x00458FD0
    c.esi = c.esi + 0x1Cu;  // 0045E687 add esi, 0x1C
    if (c.esi != c.edi) goto loc_0045E680;  // 0045E68C jnz 0x0045E680
loc_0045E68E:
    c.eax = R32(c.ebx);  // 0045E68E mov eax, [ebx]
    Push(c, c.eax);  // 0045E690 push eax
    CallAt(c, 0x002F5E10, 0x0045E696);  // 0045E691 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045E696 add esp, 0x04
    c.edi = Pop(c);  // 0045E699 pop edi
loc_0045E69A:
    Push(c, c.ebx);  // 0045E69A push ebx
    CallAt(c, 0x002F5E10, 0x0045E6A0);  // 0045E69B call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0045E6A0 add esp, 0x04
    c.esi = Pop(c);  // 0045E6A3 pop esi
loc_0045E6A4:
    c.ebx = Pop(c);  // 0045E6A4 pop ebx
    return Ret(c);  // 0045E6A5 ret
}

// MapOfStringMaps_Get_PROLOGUE (0045E7B0): (ecx map, out*, key0, key1; ret 0xC) with key0 not -1 and found in the map (0x45E450) and key1 found in that entry's inner map (0x45E6D0): out a copy of the string there (0x11D5E0); else out an empty string (0x11D5D0 with 0); returns out
void MapOfStringMaps_Get_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0045E7B0 push ecx
    W32(c.esp, 0x0u);  // 0045E7B1 mov dword ptr [esp], 0x00
    ua = R32(c.esp + 0xCu); ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 0045E7BD push esi
    c.esi = c.ecx;  // 0045E7BE mov esi, ecx
    if (ua != ub) {  // 0045E7C0 jz 0x0045E7DC
        c.eax = c.esp + 0x10u;  // 0045E7C2 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0045E7C6 push eax
        c.ecx = c.esp + 0x8u;  // 0045E7C7 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0045E7CB push ecx
        c.ecx = c.esi;  // 0045E7CC mov ecx, esi
        CallAt(c, 0x0045E450, 0x0045E7D3);  // 0045E7CE call 0x0045E450
        c.eax = R32(c.esp + 0x4u);  // 0045E7D3 mov eax, [esp+0x04]
        if (c.eax != R32(c.esi + 0x8u)) goto loc_0045E7F0;  // 0045E7DA jnz 0x0045E7F0
    }
    c.esi = R32(c.esp + 0xCu);  // 0045E7DC mov esi, [esp+0x0C]
    Push(c, 0x0u);  // 0045E7E0 push 0x00
    c.ecx = c.esi;  // 0045E7E2 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x0045E7E9);  // 0045E7E4 call 0x0011D5D0
    c.eax = c.esi;  // 0045E7E9 mov eax, esi
    c.esi = Pop(c);  // 0045E7EB pop esi
    c.ecx = Pop(c);  // 0045E7EC pop ecx
    return Ret(c, 0xC);  // 0045E7ED ret 0x0C
loc_0045E7F0:
    c.esi = c.eax + 0xCu;  // 0045E7F0 lea esi, [eax+0x0C]
    c.edx = c.esp + 0x14u;  // 0045E7F3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0045E7F7 push edx
    c.eax = c.esp + 0x14u;  // 0045E7F8 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0045E7FC push eax
    c.ecx = c.esi;  // 0045E7FD mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0045E804);  // 0045E7FF call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0045E804 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0045E807 mov eax, [esp+0x10]
    c.esi = R32(c.esp + 0xCu);  // 0045E80B mov esi, [esp+0x0C]
    ua = c.eax; ub = c.ecx;
    c.ecx = c.esi;  // 0045E811 mov ecx, esi
    if (ua == ub) {  // 0045E813 jnz 0x0045E823
        Push(c, 0x0u);  // 0045E815 push 0x00
        CallAt(c, 0x0011D5D0, 0x0045E81C);  // 0045E817 call 0x0011D5D0
        c.eax = c.esi;  // 0045E81C mov eax, esi
        c.esi = Pop(c);  // 0045E81E pop esi
        c.ecx = Pop(c);  // 0045E81F pop ecx
        return Ret(c, 0xC);  // 0045E820 ret 0x0C
    }
    c.eax = c.eax + 0xCu;  // 0045E823 add eax, 0x0C
    Push(c, c.eax);  // 0045E826 push eax
    CallAt(c, 0x0011D5E0, 0x0045E82C);  // 0045E827 call 0x0011D5E0
    c.eax = c.esi;  // 0045E82C mov eax, esi
    c.esi = Pop(c);  // 0045E82E pop esi
    c.ecx = Pop(c);  // 0045E82F pop ecx
    return Ret(c, 0xC);  // 0045E830 ret 0x0C
}

// PtrVector_Erase_PROLOGUE (0045E9D0): (ecx vector, out*, first, last; ret 0xC) erase: the words from last to the end (+8) moved down to first and the end set after them; *out = first; returns out
void PtrVector_Erase_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 0045E9D0 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0045E9D4 push edi
    c.edi = R32(c.esp + 0xCu);  // 0045E9D5 mov edi, [esp+0x0C]
    if (c.edi == c.eax) goto loc_0045E9FB;  // 0045E9DB jz 0x0045E9FB
    Push(c, c.esi);  // 0045E9DD push esi
    c.esi = R32(c.ecx + 0x8u);  // 0045E9DE mov esi, [ecx+0x08]
    ua = c.eax; ub = c.esi;
    c.edx = c.edi;  // 0045E9E3 mov edx, edi
    if (ua == ub) goto loc_0045E9F7;  // 0045E9E5 jz 0x0045E9F7
    Push(c, c.ebx);  // 0045E9E7 push ebx
loc_0045E9E8:
    c.ebx = R32(c.eax);  // 0045E9E8 mov ebx, [eax]
    W32(c.edx, c.ebx);  // 0045E9EA mov [edx], ebx
    c.eax = c.eax + 0x4u;  // 0045E9EC add eax, 0x04
    c.edx = c.edx + 0x4u;  // 0045E9EF add edx, 0x04
    if (c.eax != c.esi) goto loc_0045E9E8;  // 0045E9F4 jnz 0x0045E9E8
    c.ebx = Pop(c);  // 0045E9F6 pop ebx
loc_0045E9F7:
    W32(c.ecx + 0x8u, c.edx);  // 0045E9F7 mov [ecx+0x08], edx
    c.esi = Pop(c);  // 0045E9FA pop esi
loc_0045E9FB:
    c.eax = R32(c.esp + 0x8u);  // 0045E9FB mov eax, [esp+0x08]
    W32(c.eax, c.edi);  // 0045E9FF mov [eax], edi
    c.edi = Pop(c);  // 0045EA01 pop edi
    return Ret(c, 0xC);  // 0045EA02 ret 0x0C
}

// std_list_BuyNodeEntArray_PROLOGUE (0045EA30): (next, prev, pair*; ret 0xC) a 0x18-byte list node allocated (0x2FB3D0, in an SEH frame); when it is not null: next and prev stored, the key word copied to +8 and the vector at pair+4 copied to +0xC (PtrVector_Assign_PROLOGUE_45D530, on a zeroed vector); returns the node
void std_list_BuyNodeEntArray_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0045EA30 push ebp
    c.ebp = c.esp;  // 0045EA31 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0045EA33 push 0xFFFFFFFF
    Push(c, 0x33E041u);  // 0045EA35 push 0x33E041
    c.eax = R32(c.fs_base);  // 0045EA3A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045EA40 push eax
    W32(c.fs_base, c.esp);  // 0045EA41 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0045EA48 sub esp, 0x0C
    Push(c, c.ebx);  // 0045EA4B push ebx
    Push(c, c.esi);  // 0045EA4C push esi
    Push(c, c.edi);  // 0045EA4D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0045EA4E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0045EA51 push 0x04
    Push(c, 0x18u);  // 0045EA53 push 0x18
    CallAt(c, 0x002FB3D0, 0x0045EA5A);  // 0045EA55 call 0x002FB3D0
    c.esi = c.eax;  // 0045EA5A mov esi, eax
    c.edx = 0u;  // 0045EA5C xor edx, edx
    c.esp = c.esp + 0x8u;  // 0045EA5E add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0045EA61 mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, c.edx);  // 0045EA64 mov [ebp-0x04], edx
    W32(c.ebp - 0x18u, c.esi);  // 0045EA67 mov [ebp-0x18], esi
    ua = c.esi; ub = c.edx;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0045EA6C mov byte ptr [ebp-0x04], 0x01
    if (ua != ub) {  // 0045EA70 jz 0x0045EA99
        c.eax = R32(c.ebp + 0x8u);  // 0045EA72 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0045EA75 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0045EA78 mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0045EA7A mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0045EA7D mov [esi+0x04], ecx
        c.ecx = R32(c.eax);  // 0045EA80 mov ecx, [eax]
        W32(c.esi + 0x8u, c.ecx);  // 0045EA82 mov [esi+0x08], ecx
        c.ecx = c.esi + 0xCu;  // 0045EA85 lea ecx, [esi+0x0C]
        c.eax = c.eax + 0x4u;  // 0045EA88 add eax, 0x04
        Push(c, c.eax);  // 0045EA8B push eax
        W32(c.ecx, c.edx);  // 0045EA8C mov [ecx], edx
        W32(c.ecx + 0x4u, c.edx);  // 0045EA8E mov [ecx+0x04], edx
        W32(c.ecx + 0x8u, c.edx);  // 0045EA91 mov [ecx+0x08], edx
        CallAt(c, 0x0045D530, 0x0045EA99);  // 0045EA94 call 0x0045D530
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0045EA99 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0045EA9C pop edi
    c.eax = c.esi;  // 0045EA9D mov eax, esi
    c.esi = Pop(c);  // 0045EA9F pop esi
    W32(c.fs_base, c.ecx);  // 0045EAA0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0045EAA7 pop ebx
    c.esp = c.ebp;  // 0045EAA8 mov esp, ebp
    c.ebp = Pop(c);  // 0045EAAA pop ebp
    return Ret(c, 0xC);  // 0045EAAB ret 0x0C
}

// WordVector_Resize_PROLOGUE (0045F250): (ecx vector {?, begin, end}, n, value; ret 8) resize: a size under n grown by n-size copies of value at the end (0x45ECC0); a size over n cut back to n (PtrVector_Erase_PROLOGUE)
void WordVector_Resize_PROLOGUE(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0045F250 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0045F255 jnz 0x0045F25B
        c.eax = 0u;  // 0045F257 xor eax, eax
        goto loc_0045F263;  // 0045F259 jmp 0x0045F263
    }
    c.eax = R32(c.ecx + 0x8u);  // 0045F25B mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0045F25E sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0045F260 sar eax, 0x02
loc_0045F263:
    Push(c, c.esi);  // 0045F263 push esi
    c.esi = R32(c.esp + 0x8u);  // 0045F264 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0045F26A push edi
    if (ua >= ub) goto loc_0045F293;  // 0045F26B jnb 0x0045F293
    if (c.edx == 0) {  // 0045F26F jnz 0x0045F275
        c.eax = 0u;  // 0045F271 xor eax, eax
        goto loc_0045F27D;  // 0045F273 jmp 0x0045F27D
    }
    c.eax = R32(c.ecx + 0x8u);  // 0045F275 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0045F278 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0045F27A sar eax, 0x02
loc_0045F27D:
    c.edx = R32(c.ecx + 0x8u);  // 0045F27D mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 0045F280 lea edi, [esp+0x10]
    Push(c, c.edi);  // 0045F284 push edi
    c.esi = c.esi - c.eax;  // 0045F285 sub esi, eax
    Push(c, c.esi);  // 0045F287 push esi
    Push(c, c.edx);  // 0045F288 push edx
    CallAt(c, 0x0045ECC0, 0x0045F28E);  // 0045F289 call 0x0045ECC0
    c.edi = Pop(c);  // 0045F28E pop edi
    c.esi = Pop(c);  // 0045F28F pop esi
    return Ret(c, 0x8);  // 0045F290 ret 0x08
loc_0045F293:
    if (c.edx == 0) goto loc_0045F2B4;  // 0045F295 jz 0x0045F2B4
    c.edi = R32(c.ecx + 0x8u);  // 0045F297 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 0045F29A mov eax, edi
    c.eax = c.eax - c.edx;  // 0045F29C sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0045F29E sar eax, 0x02
    if (c.esi >= c.eax) goto loc_0045F2B4;  // 0045F2A3 jnb 0x0045F2B4
    c.eax = c.edx + c.esi * 4;  // 0045F2A5 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 0045F2A8 push edi
    Push(c, c.eax);  // 0045F2A9 push eax
    c.eax = c.esp + 0x14u;  // 0045F2AA lea eax, [esp+0x14]
    Push(c, c.eax);  // 0045F2AE push eax
    CallAt(c, 0x0045E9D0, 0x0045F2B4);  // 0045F2AF call 0x0045E9D0
loc_0045F2B4:
    c.edi = Pop(c);  // 0045F2B4 pop edi
    c.esi = Pop(c);  // 0045F2B5 pop esi
    return Ret(c, 0x8);  // 0045F2B6 ret 0x08
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00458F40) { decomp::std_fill_u32_PROLOGUE(ctx); }
DECOMP_FUNC(0045A240) { decomp::AllocVec3s_PROLOGUE(ctx); }
DECOMP_FUNC(0045A2A0) { decomp::AllocVec6s_PROLOGUE(ctx); }
DECOMP_FUNC(0045A330) { decomp::AllocPairs_PROLOGUE(ctx); }
DECOMP_FUNC(0045A380) { decomp::AllocScrStrings_PROLOGUE(ctx); }
DECOMP_FUNC(0045A410) { decomp::AllocWords_FilledMinus1_PROLOGUE(ctx); }
DECOMP_FUNC(0045A450) { decomp::AllocWords_FilledMinus1_PROLOGUE_2(ctx); }
DECOMP_FUNC(0045A490) { decomp::AllocWords_Filled922EB4_PROLOGUE(ctx); }
DECOMP_FUNC(0045BCA0) { decomp::std_copy_backward_u32_PROLOGUE(ctx); }
DECOMP_FUNC(0045C120) { decomp::AllocAndConstruct1C_PROLOGUE(ctx); }
DECOMP_FUNC(0045C1A0) { decomp::AllocRecords34_PROLOGUE(ctx); }
DECOMP_FUNC(0045C410) { decomp::Vec3Vector_Assign_PROLOGUE(ctx); }
DECOMP_FUNC(0045C550) { decomp::PtrVector_PushBack_PROLOGUE(ctx); }
DECOMP_FUNC(0045C6B0) { decomp::Record34Vector_Assign_PROLOGUE(ctx); }
DECOMP_FUNC(0045C740) { decomp::WordVector_Assign_PROLOGUE(ctx); }
DECOMP_FUNC(0045C7C0) { decomp::Vec6Vector_Assign_PROLOGUE(ctx); }
DECOMP_FUNC(0045C860) { decomp::ByteVector_Assign_PROLOGUE(ctx); }
DECOMP_FUNC(0045C8E0) { decomp::PairVector_Assign_PROLOGUE(ctx); }
DECOMP_FUNC(0045C950) { decomp::AllocWords_Zeroed_PROLOGUE(ctx); }
DECOMP_FUNC(0045C990) { decomp::std_uninitialized_copy_u32_PROLOGUE(ctx); }
DECOMP_FUNC(0045C9C0) { decomp::ScrStringVector_Free_PROLOGUE(ctx); }
DECOMP_FUNC(0045CA00) { decomp::std_list_Clear_Plain_PROLOGUE(ctx); }
DECOMP_FUNC(0045D090) { decomp::AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(0045D130) { decomp::AeThreadFunctor4_ent_arrent_vec_i_PROLOGUE_Ctor(ctx); }
DECOMP_FUNC(0045D3B0) { decomp::std_list_BuyNodeScrString_PROLOGUE(ctx); }
DECOMP_FUNC(0045D6E0) { decomp::std_uninitialized_fill_n_u32_PROLOGUE(ctx); }
DECOMP_FUNC(0045DB80) { decomp::Vector1C_Free_PROLOGUE(ctx); }
DECOMP_FUNC(0045E4F0) { decomp::ScrStringVector_FreeAtC_PROLOGUE(ctx); }
DECOMP_FUNC(0045E660) { decomp::Vector1C_Delete_PROLOGUE(ctx); }
DECOMP_FUNC(0045E7B0) { decomp::MapOfStringMaps_Get_PROLOGUE(ctx); }
DECOMP_FUNC(0045E9D0) { decomp::PtrVector_Erase_PROLOGUE(ctx); }
DECOMP_FUNC(0045EA30) { decomp::std_list_BuyNodeEntArray_PROLOGUE(ctx); }
DECOMP_FUNC(0045F250) { decomp::WordVector_Resize_PROLOGUE(ctx); }
