// renderer/shaders: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// VertexIter_Clone (0004D910)
// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
void VertexIter_Clone(X86Context& c) {
    Push(c, c.esi);  // 0004D910 push esi
    Push(c, 0xCu);  // 0004D911 push 0x0C
    c.esi = c.ecx;  // 0004D913 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0004D91A);  // 0004D915 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004D91A add esp, 0x04
    if (c.eax != 0) {  // 0004D91F jz 0x0004D93B
        W32(c.eax, 0x7B5DDCu);  // 0004D921 mov dword ptr [eax], 0x7B5DDC
        c.ecx = R32(c.esi + 0x4u);  // 0004D927 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0004D92A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0004D92D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0004D930 mov [eax+0x08], edx
        W32(c.eax, 0x7B5DC0u);  // 0004D933 mov dword ptr [eax], 0x7B5DC0
        c.esi = Pop(c);  // 0004D939 pop esi
        return Ret(c);  // 0004D93A ret
    }
    c.eax = 0u;  // 0004D93B xor eax, eax
    c.esi = Pop(c);  // 0004D93D pop esi
    return Ret(c);  // 0004D93E ret
}

// SetLowByte (0004DC00)
// a register's low byte set, its upper bytes kept
void SetLowByte(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Eu)));  // 0004DC00 mov al, byte ptr [0x00901E8E]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0004DC05 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 2u);  // 0004DC07 shr cl, 0x02
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0004DC0A not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 2u);  // 0004DC0C shl cl, 0x02
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004DC0F xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x4u);  // 0004DC11 and cl, 0x04
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 0004DC14 xor al, cl
    W8(0x901E8Eu, uint8_t((c.eax & 0xFF)));  // 0004DC16 mov byte ptr [0x00901E8E], al
    return Ret(c);  // 0004DC1B ret
}

// Shader_NewVertexIter (0004DFD0)
// a shader class's new vertex iterator over a mesh: an iterator (vtable, mesh, 0) built in the game's frame
// and copied by its vtable's +4 (Clone, ecx the iterator), the copy stored at `out`. Returns `out`. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0004DFD0 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 0004DFD3 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 0004DFD7 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0004DFDA mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B60A0u);  // 0004DFE2 mov dword ptr [esp], 0x7B60A0
    CallAt(c, R32(0x7B60A4u), 0x0004DFEF);  // 0004DFE9 call [0x007B60A4]
    c.ecx = R32(c.esp + 0x10u);  // 0004DFEF mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0004DFF3 mov [ecx], eax
    c.eax = c.ecx;  // 0004DFF5 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 0004DFF7 add esp, 0x0C
    return Ret(c, 0x4);  // 0004DFFA ret 0x04
}

// VertexIter_Clone_0004E000 (0004E000)
// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
void VertexIter_Clone_0004E000(X86Context& c) {
    Push(c, c.esi);  // 0004E000 push esi
    Push(c, 0xCu);  // 0004E001 push 0x0C
    c.esi = c.ecx;  // 0004E003 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0004E00A);  // 0004E005 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004E00A add esp, 0x04
    if (c.eax != 0) {  // 0004E00F jz 0x0004E02B
        W32(c.eax, 0x7B60BCu);  // 0004E011 mov dword ptr [eax], 0x7B60BC
        c.ecx = R32(c.esi + 0x4u);  // 0004E017 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0004E01A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0004E01D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0004E020 mov [eax+0x08], edx
        W32(c.eax, 0x7B60A0u);  // 0004E023 mov dword ptr [eax], 0x7B60A0
        c.esi = Pop(c);  // 0004E029 pop esi
        return Ret(c);  // 0004E02A ret
    }
    c.eax = 0u;  // 0004E02B xor eax, eax
    c.esi = Pop(c);  // 0004E02D pop esi
    return Ret(c);  // 0004E02E ret
}

// Shader_Toggle (0004E2F0)
// a shader class switched on or off: its bit of a switch byte flipped. Returns the new switch byte
void Shader_Toggle(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Du)));  // 0004E2F0 mov al, byte ptr [0x00901E8D]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0004E2F5 mov cl, al
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0004E2F7 not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004E2F9 xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7Fu);  // 0004E2FB and cl, 0x7F
    SetLow8(c.eax, ~(c.eax & 0xFF));  // 0004E2FE not al
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004E300 xor cl, al
    W8(0x901E8Du, uint8_t((c.ecx & 0xFF)));  // 0004E302 mov byte ptr [0x00901E8D], cl
    return Ret(c);  // 0004E308 ret
}

// Shader_NewVertexIter_0004E730 (0004E730)
// a shader class's new vertex iterator over a mesh: an iterator (vtable, mesh, 0) built in the game's frame
// and copied by its vtable's +4 (Clone, ecx the iterator), the copy stored at `out`. Returns `out`. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_0004E730(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0004E730 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 0004E733 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 0004E737 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0004E73A mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B637Cu);  // 0004E742 mov dword ptr [esp], 0x7B637C
    CallAt(c, R32(0x7B6380u), 0x0004E74F);  // 0004E749 call [0x007B6380]
    c.ecx = R32(c.esp + 0x10u);  // 0004E74F mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0004E753 mov [ecx], eax
    c.eax = c.ecx;  // 0004E755 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 0004E757 add esp, 0x0C
    return Ret(c, 0x4);  // 0004E75A ret 0x04
}

// VertexIter_Clone_0004E760 (0004E760)
// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
void VertexIter_Clone_0004E760(X86Context& c) {
    Push(c, c.esi);  // 0004E760 push esi
    Push(c, 0xCu);  // 0004E761 push 0x0C
    c.esi = c.ecx;  // 0004E763 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0004E76A);  // 0004E765 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004E76A add esp, 0x04
    if (c.eax != 0) {  // 0004E76F jz 0x0004E78B
        W32(c.eax, 0x7B6398u);  // 0004E771 mov dword ptr [eax], 0x7B6398
        c.ecx = R32(c.esi + 0x4u);  // 0004E777 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0004E77A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0004E77D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0004E780 mov [eax+0x08], edx
        W32(c.eax, 0x7B637Cu);  // 0004E783 mov dword ptr [eax], 0x7B637C
        c.esi = Pop(c);  // 0004E789 pop esi
        return Ret(c);  // 0004E78A ret
    }
    c.eax = 0u;  // 0004E78B xor eax, eax
    c.esi = Pop(c);  // 0004E78D pop esi
    return Ret(c);  // 0004E78E ret
}

// SetLowByte_0004E880 (0004E880)
// a register's low byte set, its upper bytes kept
void SetLowByte_0004E880(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Du)));  // 0004E880 mov al, byte ptr [0x00901E8D]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0004E885 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 4u);  // 0004E887 shr cl, 0x04
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0004E88A not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 4u);  // 0004E88C shl cl, 0x04
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004E88F xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x10u);  // 0004E891 and cl, 0x10
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 0004E894 xor al, cl
    W8(0x901E8Du, uint8_t((c.eax & 0xFF)));  // 0004E896 mov byte ptr [0x00901E8D], al
    return Ret(c);  // 0004E89B ret
}

// Shader_GetName (0004EB60)
// a shader class's name: `out` made the hashed name of the text. Returns `out`
void Shader_GetName(X86Context& c) {
    Push(c, c.esi);  // 0004EB60 push esi
    c.esi = R32(c.esp + 0x8u);  // 0004EB61 mov esi, [esp+0x08]
    Push(c, 0x7B6688u);  // 0004EB65 push 0x7B6688
    c.ecx = c.esi;  // 0004EB6A mov ecx, esi
    CallAt(c, 0x00011060, 0x0004EB71);  // 0004EB6C call 0x00011060
    c.eax = c.esi;  // 0004EB71 mov eax, esi
    c.esi = Pop(c);  // 0004EB73 pop esi
    return Ret(c, 0x4);  // 0004EB74 ret 0x04
}

// Shader_NewVertexIter_0004EB80 (0004EB80)
// a shader class's new vertex iterator over a mesh: an iterator (vtable, mesh, 0) built in the game's frame
// and copied by its vtable's +4 (Clone, ecx the iterator), the copy stored at `out`. Returns `out`. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_0004EB80(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0004EB80 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 0004EB83 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 0004EB87 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0004EB8A mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B66A4u);  // 0004EB92 mov dword ptr [esp], 0x7B66A4
    CallAt(c, R32(0x7B66A8u), 0x0004EB9F);  // 0004EB99 call [0x007B66A8]
    c.ecx = R32(c.esp + 0x10u);  // 0004EB9F mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0004EBA3 mov [ecx], eax
    c.eax = c.ecx;  // 0004EBA5 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 0004EBA7 add esp, 0x0C
    return Ret(c, 0x4);  // 0004EBAA ret 0x04
}

// VertexIter_Clone_0004EBB0 (0004EBB0)
// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
void VertexIter_Clone_0004EBB0(X86Context& c) {
    Push(c, c.esi);  // 0004EBB0 push esi
    Push(c, 0xCu);  // 0004EBB1 push 0x0C
    c.esi = c.ecx;  // 0004EBB3 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0004EBBA);  // 0004EBB5 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0004EBBA add esp, 0x04
    if (c.eax != 0) {  // 0004EBBF jz 0x0004EBDB
        W32(c.eax, 0x7B66C0u);  // 0004EBC1 mov dword ptr [eax], 0x7B66C0
        c.ecx = R32(c.esi + 0x4u);  // 0004EBC7 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0004EBCA mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0004EBCD mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0004EBD0 mov [eax+0x08], edx
        W32(c.eax, 0x7B66A4u);  // 0004EBD3 mov dword ptr [eax], 0x7B66A4
        c.esi = Pop(c);  // 0004EBD9 pop esi
        return Ret(c);  // 0004EBDA ret
    }
    c.eax = 0u;  // 0004EBDB xor eax, eax
    c.esi = Pop(c);  // 0004EBDD pop esi
    return Ret(c);  // 0004EBDE ret
}

// SetLowByte_0004EF60 (0004EF60)
// a register's low byte set, its upper bytes kept
void SetLowByte_0004EF60(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Du)));  // 0004EF60 mov al, byte ptr [0x00901E8D]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 0004EF65 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 2u);  // 0004EF67 shr cl, 0x02
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0004EF6A not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 2u);  // 0004EF6C shl cl, 0x02
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0004EF6F xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x4u);  // 0004EF71 and cl, 0x04
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 0004EF74 xor al, cl
    W8(0x901E8Du, uint8_t((c.eax & 0xFF)));  // 0004EF76 mov byte ptr [0x00901E8D], al
    return Ret(c);  // 0004EF7B ret
}

// cdOcean_LoadWaveSet (0004EF90)
// cdOcean_LoadWaveSet: the wave set (eax, 0xd0 bytes each from 0x901b30) copied into the ocean's live parameters:
// each word of the set to its own global (the game's table of 47 moves, in its order)
void cdOcean_LoadWaveSet(X86Context& c) {
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xD0u));  // 0004EF90 imul eax, eax, 0xD0
    c.eax = c.eax + 0x901B30u;  // 0004EF96 add eax, 0x901B30
    LoadSS(c, 0, R32(c.eax));  // 0004EF9B movss xmm0, dword ptr [eax]
    W32(0x902134u, c.xmm[0].u[0]);  // 0004EF9F movss [0x00902134], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0004EFA7 movss xmm0, dword ptr [eax+0x04]
    W32(0x89E6DCu, c.xmm[0].u[0]);  // 0004EFAC movss [0x0089E6DC], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0004EFB4 movss xmm0, dword ptr [eax+0x08]
    W32(0x89E6E0u, c.xmm[0].u[0]);  // 0004EFB9 movss [0x0089E6E0], xmm0
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 0004EFC1 movss xmm0, dword ptr [eax+0x10]
    W32(0x902138u, c.xmm[0].u[0]);  // 0004EFC6 movss [0x00902138], xmm0
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 0004EFCE movss xmm0, dword ptr [eax+0x14]
    W32(0x90213Cu, c.xmm[0].u[0]);  // 0004EFD3 movss [0x0090213C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 0004EFDB movss xmm0, dword ptr [eax+0x18]
    W32(0x902140u, c.xmm[0].u[0]);  // 0004EFE0 movss [0x00902140], xmm0
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 0004EFE8 movss xmm0, dword ptr [eax+0x1C]
    W32(0x902144u, c.xmm[0].u[0]);  // 0004EFED movss [0x00902144], xmm0
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 0004EFF5 movss xmm0, dword ptr [eax+0x20]
    W32(0x902148u, c.xmm[0].u[0]);  // 0004EFFA movss [0x00902148], xmm0
    LoadSS(c, 0, R32(c.eax + 0x24u));  // 0004F002 movss xmm0, dword ptr [eax+0x24]
    W32(0x90214Cu, c.xmm[0].u[0]);  // 0004F007 movss [0x0090214C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x30u));  // 0004F00F movss xmm0, dword ptr [eax+0x30]
    W32(0x89E6E4u, c.xmm[0].u[0]);  // 0004F014 movss [0x0089E6E4], xmm0
    LoadSS(c, 0, R32(c.eax + 0x34u));  // 0004F01C movss xmm0, dword ptr [eax+0x34]
    W32(0x89E6E8u, c.xmm[0].u[0]);  // 0004F021 movss [0x0089E6E8], xmm0
    LoadSS(c, 0, R32(c.eax + 0x38u));  // 0004F029 movss xmm0, dword ptr [eax+0x38]
    W32(0x89E6ECu, c.xmm[0].u[0]);  // 0004F02E movss [0x0089E6EC], xmm0
    LoadSS(c, 0, R32(c.eax + 0x3Cu));  // 0004F036 movss xmm0, dword ptr [eax+0x3C]
    W32(0x89E6F0u, c.xmm[0].u[0]);  // 0004F03B movss [0x0089E6F0], xmm0
    LoadSS(c, 0, R32(c.eax + 0x40u));  // 0004F043 movss xmm0, dword ptr [eax+0x40]
    W32(0x89E6F4u, c.xmm[0].u[0]);  // 0004F048 movss [0x0089E6F4], xmm0
    LoadSS(c, 0, R32(c.eax + 0x44u));  // 0004F050 movss xmm0, dword ptr [eax+0x44]
    W32(0x89E6F8u, c.xmm[0].u[0]);  // 0004F055 movss [0x0089E6F8], xmm0
    LoadSS(c, 0, R32(c.eax + 0x50u));  // 0004F05D movss xmm0, dword ptr [eax+0x50]
    W32(0x902150u, c.xmm[0].u[0]);  // 0004F062 movss [0x00902150], xmm0
    LoadSS(c, 0, R32(c.eax + 0x54u));  // 0004F06A movss xmm0, dword ptr [eax+0x54]
    W32(0x902154u, c.xmm[0].u[0]);  // 0004F06F movss [0x00902154], xmm0
    LoadSS(c, 0, R32(c.eax + 0x58u));  // 0004F077 movss xmm0, dword ptr [eax+0x58]
    W32(0x902158u, c.xmm[0].u[0]);  // 0004F07C movss [0x00902158], xmm0
    LoadSS(c, 0, R32(c.eax + 0x5Cu));  // 0004F084 movss xmm0, dword ptr [eax+0x5C]
    W32(0x90215Cu, c.xmm[0].u[0]);  // 0004F089 movss [0x0090215C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x60u));  // 0004F091 movss xmm0, dword ptr [eax+0x60]
    W32(0x902160u, c.xmm[0].u[0]);  // 0004F096 movss [0x00902160], xmm0
    LoadSS(c, 0, R32(c.eax + 0x64u));  // 0004F09E movss xmm0, dword ptr [eax+0x64]
    W32(0x902164u, c.xmm[0].u[0]);  // 0004F0A3 movss [0x00902164], xmm0
    LoadSS(c, 0, R32(c.eax + 0x68u));  // 0004F0AB movss xmm0, dword ptr [eax+0x68]
    W32(0x902168u, c.xmm[0].u[0]);  // 0004F0B0 movss [0x00902168], xmm0
    LoadSS(c, 0, R32(c.eax + 0x6Cu));  // 0004F0B8 movss xmm0, dword ptr [eax+0x6C]
    W32(0x90216Cu, c.xmm[0].u[0]);  // 0004F0BD movss [0x0090216C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x70u));  // 0004F0C5 movss xmm0, dword ptr [eax+0x70]
    W32(0x902170u, c.xmm[0].u[0]);  // 0004F0CA movss [0x00902170], xmm0
    LoadSS(c, 0, R32(c.eax + 0x74u));  // 0004F0D2 movss xmm0, dword ptr [eax+0x74]
    W32(0x902174u, c.xmm[0].u[0]);  // 0004F0D7 movss [0x00902174], xmm0
    LoadSS(c, 0, R32(c.eax + 0x78u));  // 0004F0DF movss xmm0, dword ptr [eax+0x78]
    W32(0x902178u, c.xmm[0].u[0]);  // 0004F0E4 movss [0x00902178], xmm0
    LoadSS(c, 0, R32(c.eax + 0x7Cu));  // 0004F0EC movss xmm0, dword ptr [eax+0x7C]
    W32(0x90217Cu, c.xmm[0].u[0]);  // 0004F0F1 movss [0x0090217C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x80u));  // 0004F0F9 movss xmm0, dword ptr [eax+0x80]
    W32(0x89E6FCu, c.xmm[0].u[0]);  // 0004F101 movss [0x0089E6FC], xmm0
    LoadSS(c, 0, R32(c.eax + 0x84u));  // 0004F109 movss xmm0, dword ptr [eax+0x84]
    W32(0x89E700u, c.xmm[0].u[0]);  // 0004F111 movss [0x0089E700], xmm0
    LoadSS(c, 0, R32(c.eax + 0x88u));  // 0004F119 movss xmm0, dword ptr [eax+0x88]
    W32(0x89E704u, c.xmm[0].u[0]);  // 0004F121 movss [0x0089E704], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8Cu));  // 0004F129 movss xmm0, dword ptr [eax+0x8C]
    W32(0x89E708u, c.xmm[0].u[0]);  // 0004F131 movss [0x0089E708], xmm0
    LoadSS(c, 0, R32(c.eax + 0x90u));  // 0004F139 movss xmm0, dword ptr [eax+0x90]
    W32(0x89E70Cu, c.xmm[0].u[0]);  // 0004F141 movss [0x0089E70C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x94u));  // 0004F149 movss xmm0, dword ptr [eax+0x94]
    W32(0x89E710u, c.xmm[0].u[0]);  // 0004F151 movss [0x0089E710], xmm0
    LoadSS(c, 0, R32(c.eax + 0x98u));  // 0004F159 movss xmm0, dword ptr [eax+0x98]
    W32(0x89E714u, c.xmm[0].u[0]);  // 0004F161 movss [0x0089E714], xmm0
    LoadSS(c, 0, R32(c.eax + 0x9Cu));  // 0004F169 movss xmm0, dword ptr [eax+0x9C]
    W32(0x89E718u, c.xmm[0].u[0]);  // 0004F171 movss [0x0089E718], xmm0
    LoadSS(c, 0, R32(c.eax + 0xA0u));  // 0004F179 movss xmm0, dword ptr [eax+0xA0]
    W32(0x902180u, c.xmm[0].u[0]);  // 0004F181 movss [0x00902180], xmm0
    LoadSS(c, 0, R32(c.eax + 0xA4u));  // 0004F189 movss xmm0, dword ptr [eax+0xA4]
    W32(0x902184u, c.xmm[0].u[0]);  // 0004F191 movss [0x00902184], xmm0
    LoadSS(c, 0, R32(c.eax + 0xA8u));  // 0004F199 movss xmm0, dword ptr [eax+0xA8]
    W32(0x902188u, c.xmm[0].u[0]);  // 0004F1A1 movss [0x00902188], xmm0
    LoadSS(c, 0, R32(c.eax + 0xACu));  // 0004F1A9 movss xmm0, dword ptr [eax+0xAC]
    W32(0x90218Cu, c.xmm[0].u[0]);  // 0004F1B1 movss [0x0090218C], xmm0
    LoadSS(c, 0, R32(c.eax + 0xB0u));  // 0004F1B9 movss xmm0, dword ptr [eax+0xB0]
    W32(0x902190u, c.xmm[0].u[0]);  // 0004F1C1 movss [0x00902190], xmm0
    LoadSS(c, 0, R32(c.eax + 0xB4u));  // 0004F1C9 movss xmm0, dword ptr [eax+0xB4]
    W32(0x902194u, c.xmm[0].u[0]);  // 0004F1D1 movss [0x00902194], xmm0
    LoadSS(c, 0, R32(c.eax + 0xB8u));  // 0004F1D9 movss xmm0, dword ptr [eax+0xB8]
    W32(0x902198u, c.xmm[0].u[0]);  // 0004F1E1 movss [0x00902198], xmm0
    LoadSS(c, 0, R32(c.eax + 0xBCu));  // 0004F1E9 movss xmm0, dword ptr [eax+0xBC]
    W32(0x90219Cu, c.xmm[0].u[0]);  // 0004F1F1 movss [0x0090219C], xmm0
    LoadSS(c, 0, R32(c.eax + 0xC0u));  // 0004F1F9 movss xmm0, dword ptr [eax+0xC0]
    W32(0x89E71Cu, c.xmm[0].u[0]);  // 0004F201 movss [0x0089E71C], xmm0
    LoadSS(c, 0, R32(c.eax + 0xC4u));  // 0004F209 movss xmm0, dword ptr [eax+0xC4]
    W32(0x89E720u, c.xmm[0].u[0]);  // 0004F211 movss [0x0089E720], xmm0
    LoadSS(c, 0, R32(c.eax + 0xC8u));  // 0004F219 movss xmm0, dword ptr [eax+0xC8]
    W32(0x89E724u, c.xmm[0].u[0]);  // 0004F221 movss [0x0089E724], xmm0
    LoadSS(c, 0, R32(c.eax + 0xCCu));  // 0004F229 movss xmm0, dword ptr [eax+0xCC]
    W32(0x89E728u, c.xmm[0].u[0]);  // 0004F231 movss [0x0089E728], xmm0
    return Ret(c);  // 0004F239 ret
}

// Shader_InitPixelShaders (000508E0)
// a class's shaders made from its programs: `count` pixel shaders (4 bytes each), or vertex shaders (8 bytes each,
// with the vertex declaration)
void Shader_InitPixelShaders(X86Context& c) {
    Push(c, c.esi);  // 000508E0 push esi
    Push(c, c.edi);  // 000508E1 push edi
    c.esi = 0u;  // 000508E2 xor esi, esi
    c.edi = 0x8u;  // 000508E4 mov edi, 0x08
    // 000508E9 lea esp, [esp] (filler)
loc_000508F0:
    c.eax = R32(c.esi + 0x89E588u);  // 000508F0 mov eax, [esi+0x89E588]
    Push(c, c.eax);  // 000508F6 push eax
    c.ecx = c.esi + 0x9020F4u;  // 000508F7 lea ecx, [esi+0x9020F4]
    Push(c, c.ecx);  // 000508FD push ecx
    CallAt(c, 0x00076210, 0x00050903);  // 000508FE call 0x00076210
    c.esp = c.esp + 0x8u;  // 00050903 add esp, 0x08
    c.esi = c.esi + 0x4u;  // 00050906 add esi, 0x04
    c.edi = c.edi - 1u;  // 00050909 dec edi
    if (c.edi != 0) goto loc_000508F0;  // 0005090A jnz 0x000508F0
    c.edi = Pop(c);  // 0005090C pop edi
    c.esi = Pop(c);  // 0005090D pop esi
    return Ret(c);  // 0005090E ret
}

// VertexIter_Clone_00050D80 (00050D80)
// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
void VertexIter_Clone_00050D80(X86Context& c) {
    Push(c, c.esi);  // 00050D80 push esi
    Push(c, 0xCu);  // 00050D81 push 0x0C
    c.esi = c.ecx;  // 00050D83 mov esi, ecx
    CallAt(c, 0x00042C10, 0x00050D8A);  // 00050D85 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00050D8A add esp, 0x04
    if (c.eax != 0) {  // 00050D8F jz 0x00050DAB
        W32(c.eax, 0x7B6960u);  // 00050D91 mov dword ptr [eax], 0x7B6960
        c.ecx = R32(c.esi + 0x4u);  // 00050D97 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 00050D9A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 00050D9D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 00050DA0 mov [eax+0x08], edx
        W32(c.eax, 0x7B6944u);  // 00050DA3 mov dword ptr [eax], 0x7B6944
        c.esi = Pop(c);  // 00050DA9 pop esi
        return Ret(c);  // 00050DAA ret
    }
    c.eax = 0u;  // 00050DAB xor eax, eax
    c.esi = Pop(c);  // 00050DAD pop esi
    return Ret(c);  // 00050DAE ret
}

// Shader_AddOpaqueWater (00051070)
// the water classes: sorted by a fixed key (-2 the river and the ocean, -1 the water), drawn before every class
void Shader_AddOpaqueWater(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Eu)) & 0x20u) != 0) goto loc_000510DB;  // 00051077 jnz 0x000510DB
    c.eax = R32(0x9025A8u);  // 00051079 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 0005107E add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00051081 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 00051084 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 00051087 mov [0x009025A8], ecx
    if (ua != 0) {  // 0005108D jz 0x000510AC
        c.edx = R32(c.esp + 0x4u);  // 0005108F mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 00051093 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 00051097 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 0005109A mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 0005109E mov [eax+0x10], ecx
        W32(c.eax, 0x7B6BD0u);  // 000510A1 mov dword ptr [eax], 0x7B6BD0
        W32(c.eax + 0x14u, c.edx);  // 000510A7 mov [eax+0x14], edx
        goto loc_000510AE;  // 000510AA jmp 0x000510AE
    }
    c.eax = 0u;  // 000510AC xor eax, eax
loc_000510AE:
    W32(c.eax + 0x8u, 0xFFFFFFFFu);  // 000510AE mov dword ptr [eax+0x08], 0xFFFFFFFF
    c.ecx = R32(0x90259Cu);  // 000510B5 mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 000510BB mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 000510C1 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 000510C4 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 000510CA mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 000510D0 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 000510D5 inc [eax+0x30C]
loc_000510DB:
    return Ret(c, 0xC);  // 000510DB ret 0x0C
}

// SetLowByte_000510E0 (000510E0)
// a register's low byte set, its upper bytes kept
void SetLowByte_000510E0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Eu)));  // 000510E0 mov al, byte ptr [0x00901E8E]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 000510E5 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 5u);  // 000510E7 shr cl, 0x05
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 000510EA not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 5u);  // 000510EC shl cl, 0x05
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 000510EF xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x20u);  // 000510F1 and cl, 0x20
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 000510F4 xor al, cl
    W8(0x901E8Eu, uint8_t((c.eax & 0xFF)));  // 000510F6 mov byte ptr [0x00901E8E], al
    return Ret(c);  // 000510FB ret
}

// Shader_NewVertexIter_00051570 (00051570)
// a shader class's new vertex iterator over a mesh: an iterator (vtable, mesh, 0) built in the game's frame
// and copied by its vtable's +4 (Clone, ecx the iterator), the copy stored at `out`. Returns `out`. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_00051570(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00051570 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 00051573 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 00051577 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0005157A mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B6C18u);  // 00051582 mov dword ptr [esp], 0x7B6C18
    CallAt(c, R32(0x7B6C1Cu), 0x0005158F);  // 00051589 call [0x007B6C1C]
    c.ecx = R32(c.esp + 0x10u);  // 0005158F mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 00051593 mov [ecx], eax
    c.eax = c.ecx;  // 00051595 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 00051597 add esp, 0x0C
    return Ret(c, 0x4);  // 0005159A ret 0x04
}

// VertexIter_Clone_000515A0 (000515A0)
// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
void VertexIter_Clone_000515A0(X86Context& c) {
    Push(c, c.esi);  // 000515A0 push esi
    Push(c, 0xCu);  // 000515A1 push 0x0C
    c.esi = c.ecx;  // 000515A3 mov esi, ecx
    CallAt(c, 0x00042C10, 0x000515AA);  // 000515A5 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 000515AA add esp, 0x04
    if (c.eax != 0) {  // 000515AF jz 0x000515CB
        W32(c.eax, 0x7B6C34u);  // 000515B1 mov dword ptr [eax], 0x7B6C34
        c.ecx = R32(c.esi + 0x4u);  // 000515B7 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 000515BA mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 000515BD mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 000515C0 mov [eax+0x08], edx
        W32(c.eax, 0x7B6C18u);  // 000515C3 mov dword ptr [eax], 0x7B6C18
        c.esi = Pop(c);  // 000515C9 pop esi
        return Ret(c);  // 000515CA ret
    }
    c.eax = 0u;  // 000515CB xor eax, eax
    c.esi = Pop(c);  // 000515CD pop esi
    return Ret(c);  // 000515CE ret
}

// SetLowByte_00051870 (00051870)
// a register's low byte set, its upper bytes kept
void SetLowByte_00051870(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Eu)));  // 00051870 mov al, byte ptr [0x00901E8E]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00051875 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 6u);  // 00051877 shr cl, 0x06
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 0005187A not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 6u);  // 0005187C shl cl, 0x06
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0005187F xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x40u);  // 00051881 and cl, 0x40
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 00051884 xor al, cl
    W8(0x901E8Eu, uint8_t((c.eax & 0xFF)));  // 00051886 mov byte ptr [0x00901E8E], al
    return Ret(c);  // 0005188B ret
}

// Shader_InitVertexShaders (00052640)
void Shader_InitVertexShaders(X86Context& c) {
    Push(c, c.ebx);  // 00052640 push ebx
    Push(c, c.ebp);  // 00052641 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00052642 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00052646 push esi
    Push(c, c.edi);  // 00052647 push edi
    c.esi = 0x89F084u;  // 00052648 mov esi, 0x89F084
    c.edi = 0x9021C4u;  // 0005264D mov edi, 0x9021C4
    c.ebx = 0x2u;  // 00052652 mov ebx, 0x02
loc_00052657:
    c.eax = R32(c.esi);  // 00052657 mov eax, [esi]
    Push(c, c.eax);  // 00052659 push eax
    Push(c, c.ebp);  // 0005265A push ebp
    Push(c, c.edi);  // 0005265B push edi
    CallAt(c, 0x000761F0, 0x00052661);  // 0005265C call 0x000761F0
    c.esp = c.esp + 0xCu;  // 00052661 add esp, 0x0C
    c.esi = c.esi + 0x4u;  // 00052664 add esi, 0x04
    c.edi = c.edi + 0x8u;  // 00052667 add edi, 0x08
    c.ebx = c.ebx - 1u;  // 0005266A dec ebx
    if (c.ebx != 0) goto loc_00052657;  // 0005266B jnz 0x00052657
    c.edi = Pop(c);  // 0005266D pop edi
    c.esi = Pop(c);  // 0005266E pop esi
    c.ebp = Pop(c);  // 0005266F pop ebp
    c.ebx = Pop(c);  // 00052670 pop ebx
    return Ret(c);  // 00052671 ret
}

// Shader_NewVertexIter_000527B0 (000527B0)
// a shader class's new vertex iterator over a mesh: an iterator (vtable, mesh, 0) built in the game's frame
// and copied by its vtable's +4 (Clone, ecx the iterator), the copy stored at `out`. Returns `out`. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_000527B0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 000527B0 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 000527B3 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 000527B7 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 000527BA mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B6EF0u);  // 000527C2 mov dword ptr [esp], 0x7B6EF0
    CallAt(c, R32(0x7B6EF4u), 0x000527CF);  // 000527C9 call [0x007B6EF4]
    c.ecx = R32(c.esp + 0x10u);  // 000527CF mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 000527D3 mov [ecx], eax
    c.eax = c.ecx;  // 000527D5 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 000527D7 add esp, 0x0C
    return Ret(c, 0x4);  // 000527DA ret 0x04
}

// VertexIter_Clone_000527E0 (000527E0)
// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
void VertexIter_Clone_000527E0(X86Context& c) {
    Push(c, c.esi);  // 000527E0 push esi
    Push(c, 0xCu);  // 000527E1 push 0x0C
    c.esi = c.ecx;  // 000527E3 mov esi, ecx
    CallAt(c, 0x00042C10, 0x000527EA);  // 000527E5 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 000527EA add esp, 0x04
    if (c.eax != 0) {  // 000527EF jz 0x0005280B
        W32(c.eax, 0x7B6F0Cu);  // 000527F1 mov dword ptr [eax], 0x7B6F0C
        c.ecx = R32(c.esi + 0x4u);  // 000527F7 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 000527FA mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 000527FD mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 00052800 mov [eax+0x08], edx
        W32(c.eax, 0x7B6EF0u);  // 00052803 mov dword ptr [eax], 0x7B6EF0
        c.esi = Pop(c);  // 00052809 pop esi
        return Ret(c);  // 0005280A ret
    }
    c.eax = 0u;  // 0005280B xor eax, eax
    c.esi = Pop(c);  // 0005280D pop esi
    return Ret(c);  // 0005280E ret
}

// SetLowByte_00052AF0 (00052AF0)
// a register's low byte set, its upper bytes kept
void SetLowByte_00052AF0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Fu)));  // 00052AF0 mov al, byte ptr [0x00901E8F]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00052AF5 mov cl, al
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 00052AF7 not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 00052AF9 xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 00052AFB and cl, 0x01
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 00052AFE xor al, cl
    W8(0x901E8Fu, uint8_t((c.eax & 0xFF)));  // 00052B00 mov byte ptr [0x00901E8F], al
    return Ret(c);  // 00052B05 ret
}

// Shader_AddOpaqueByClass (00052B10)
// a shader class's draw: unless the class is switched off (bit of a switch byte), a node of its vtable for the mesh
// node, section and material, sorted by the class's number (its class object's +8, with the top bit set for decals)
// on the opaque list
void Shader_AddOpaqueByClass(X86Context& c) {
    uint32_t ua = 0;
    if ((uint32_t(R8(0x901E8Fu)) & 0x1u) != 0) goto loc_00052B80;  // 00052B17 jnz 0x00052B80
    c.eax = R32(0x9025A8u);  // 00052B19 mov eax, [0x009025A8]
    c.eax = c.eax + 0xFu;  // 00052B1E add eax, 0x0F
    c.eax = c.eax & 0xFFFFFFF0u;  // 00052B21 and eax, 0xFFFFFFF0
    ua = c.eax;
    c.ecx = c.eax + 0x18u;  // 00052B24 lea ecx, [eax+0x18]
    W32(0x9025A8u, c.ecx);  // 00052B27 mov [0x009025A8], ecx
    if (ua != 0) {  // 00052B2D jz 0x00052B4C
        c.edx = R32(c.esp + 0x4u);  // 00052B2F mov edx, [esp+0x04]
        c.ecx = R32(c.esp + 0x8u);  // 00052B33 mov ecx, [esp+0x08]
        W32(c.eax + 0xCu, c.edx);  // 00052B37 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0xCu);  // 00052B3A mov edx, [esp+0x0C]
        W32(c.eax + 0x10u, c.ecx);  // 00052B3E mov [eax+0x10], ecx
        W32(c.eax, 0x7B7190u);  // 00052B41 mov dword ptr [eax], 0x7B7190
        W32(c.eax + 0x14u, c.edx);  // 00052B47 mov [eax+0x14], edx
        goto loc_00052B4E;  // 00052B4A jmp 0x00052B4E
    }
    c.eax = 0u;  // 00052B4C xor eax, eax
loc_00052B4E:
    c.ecx = R32(0x901F60u);  // 00052B4E mov ecx, [0x00901F60]
    c.edx = R32(c.ecx + 0x8u);  // 00052B54 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 00052B57 mov [eax+0x08], edx
    c.ecx = R32(0x90259Cu);  // 00052B5A mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x304u);  // 00052B60 mov edx, [ecx+0x304]
    W32(c.eax + 0x4u, c.edx);  // 00052B66 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 00052B69 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.eax);  // 00052B6F mov [ecx+0x304], eax
    c.eax = R32(0x90259Cu);  // 00052B75 mov eax, [0x0090259C]
    W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 00052B7A inc [eax+0x30C]
loc_00052B80:
    return Ret(c, 0xC);  // 00052B80 ret 0x0C
}

// Shader_NewVertexIter_00052EA0 (00052EA0)
// a shader class's new vertex iterator over a mesh: an iterator (vtable, mesh, 0) built in the game's frame
// and copied by its vtable's +4 (Clone, ecx the iterator), the copy stored at `out`. Returns `out`. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_00052EA0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00052EA0 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 00052EA3 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 00052EA7 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 00052EAA mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B71E4u);  // 00052EB2 mov dword ptr [esp], 0x7B71E4
    CallAt(c, R32(0x7B71E8u), 0x00052EBF);  // 00052EB9 call [0x007B71E8]
    c.ecx = R32(c.esp + 0x10u);  // 00052EBF mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 00052EC3 mov [ecx], eax
    c.eax = c.ecx;  // 00052EC5 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 00052EC7 add esp, 0x0C
    return Ret(c, 0x4);  // 00052ECA ret 0x04
}

// VertexIter_Clone_00052ED0 (00052ED0)
// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
void VertexIter_Clone_00052ED0(X86Context& c) {
    Push(c, c.esi);  // 00052ED0 push esi
    Push(c, 0xCu);  // 00052ED1 push 0x0C
    c.esi = c.ecx;  // 00052ED3 mov esi, ecx
    CallAt(c, 0x00042C10, 0x00052EDA);  // 00052ED5 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00052EDA add esp, 0x04
    if (c.eax != 0) {  // 00052EDF jz 0x00052EFB
        W32(c.eax, 0x7B7200u);  // 00052EE1 mov dword ptr [eax], 0x7B7200
        c.ecx = R32(c.esi + 0x4u);  // 00052EE7 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 00052EEA mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 00052EED mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 00052EF0 mov [eax+0x08], edx
        W32(c.eax, 0x7B71E4u);  // 00052EF3 mov dword ptr [eax], 0x7B71E4
        c.esi = Pop(c);  // 00052EF9 pop esi
        return Ret(c);  // 00052EFA ret
    }
    c.eax = 0u;  // 00052EFB xor eax, eax
    c.esi = Pop(c);  // 00052EFD pop esi
    return Ret(c);  // 00052EFE ret
}

// Shader_Toggle_000531A0 (000531A0)
// a shader class switched on or off: its bit of a switch byte flipped. Returns the new switch byte
void Shader_Toggle_000531A0(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Eu)));  // 000531A0 mov al, byte ptr [0x00901E8E]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 000531A5 mov cl, al
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 000531A7 not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 000531A9 xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x7Fu);  // 000531AB and cl, 0x7F
    SetLow8(c.eax, ~(c.eax & 0xFF));  // 000531AE not al
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 000531B0 xor cl, al
    W8(0x901E8Eu, uint8_t((c.ecx & 0xFF)));  // 000531B2 mov byte ptr [0x00901E8E], cl
    return Ret(c);  // 000531B8 ret
}

// Shader_InitVertexShaders_00053F60 (00053F60)
void Shader_InitVertexShaders_00053F60(X86Context& c) {
    Push(c, c.ebx);  // 00053F60 push ebx
    Push(c, c.ebp);  // 00053F61 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00053F62 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00053F66 push esi
    Push(c, c.edi);  // 00053F67 push edi
    c.esi = 0x8A0094u;  // 00053F68 mov esi, 0x8A0094
    c.edi = 0x90221Cu;  // 00053F6D mov edi, 0x90221C
    c.ebx = 0x2u;  // 00053F72 mov ebx, 0x02
loc_00053F77:
    c.eax = R32(c.esi);  // 00053F77 mov eax, [esi]
    Push(c, c.eax);  // 00053F79 push eax
    Push(c, c.ebp);  // 00053F7A push ebp
    Push(c, c.edi);  // 00053F7B push edi
    CallAt(c, 0x000761F0, 0x00053F81);  // 00053F7C call 0x000761F0
    c.esp = c.esp + 0xCu;  // 00053F81 add esp, 0x0C
    c.esi = c.esi + 0x4u;  // 00053F84 add esi, 0x04
    c.edi = c.edi + 0x8u;  // 00053F87 add edi, 0x08
    c.ebx = c.ebx - 1u;  // 00053F8A dec ebx
    if (c.ebx != 0) goto loc_00053F77;  // 00053F8B jnz 0x00053F77
    c.edi = Pop(c);  // 00053F8D pop edi
    c.esi = Pop(c);  // 00053F8E pop esi
    c.ebp = Pop(c);  // 00053F8F pop ebp
    c.ebx = Pop(c);  // 00053F90 pop ebx
    return Ret(c);  // 00053F91 ret
}

// Shader_NewVertexIter_00054020 (00054020)
// a shader class's new vertex iterator over a mesh: an iterator (vtable, mesh, 0) built in the game's frame
// and copied by its vtable's +4 (Clone, ecx the iterator), the copy stored at `out`. Returns `out`. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_00054020(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00054020 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 00054023 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 00054027 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0005402A mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B74B8u);  // 00054032 mov dword ptr [esp], 0x7B74B8
    CallAt(c, R32(0x7B74BCu), 0x0005403F);  // 00054039 call [0x007B74BC]
    c.ecx = R32(c.esp + 0x10u);  // 0005403F mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 00054043 mov [ecx], eax
    c.eax = c.ecx;  // 00054045 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 00054047 add esp, 0x0C
    return Ret(c, 0x4);  // 0005404A ret 0x04
}

// VertexIter_Clone_00054050 (00054050)
// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
void VertexIter_Clone_00054050(X86Context& c) {
    Push(c, c.esi);  // 00054050 push esi
    Push(c, 0xCu);  // 00054051 push 0x0C
    c.esi = c.ecx;  // 00054053 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0005405A);  // 00054055 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0005405A add esp, 0x04
    if (c.eax != 0) {  // 0005405F jz 0x0005407B
        W32(c.eax, 0x7B74D4u);  // 00054061 mov dword ptr [eax], 0x7B74D4
        c.ecx = R32(c.esi + 0x4u);  // 00054067 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0005406A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0005406D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 00054070 mov [eax+0x08], edx
        W32(c.eax, 0x7B74B8u);  // 00054073 mov dword ptr [eax], 0x7B74B8
        c.esi = Pop(c);  // 00054079 pop esi
        return Ret(c);  // 0005407A ret
    }
    c.eax = 0u;  // 0005407B xor eax, eax
    c.esi = Pop(c);  // 0005407D pop esi
    return Ret(c);  // 0005407E ret
}

// SetLowByte_00054340 (00054340)
// a register's low byte set, its upper bytes kept
void SetLowByte_00054340(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Cu)));  // 00054340 mov al, byte ptr [0x00901E8C]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00054345 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 1u);  // 00054347 shr cl, 0x01
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 00054349 not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 1u);  // 0005434B shl cl, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 0005434D xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x2u);  // 0005434F and cl, 0x02
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 00054352 xor al, cl
    W8(0x901E8Cu, uint8_t((c.eax & 0xFF)));  // 00054354 mov byte ptr [0x00901E8C], al
    return Ret(c);  // 00054359 ret
}

// Shader_NewVertexIter_00054700 (00054700)
// a shader class's new vertex iterator over a mesh: an iterator (vtable, mesh, 0) built in the game's frame
// and copied by its vtable's +4 (Clone, ecx the iterator), the copy stored at `out`. Returns `out`. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter_00054700(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00054700 sub esp, 0x0C
    W32(c.esp + 0x4u, c.ecx);  // 00054703 mov [esp+0x04], ecx
    c.ecx = c.esp;  // 00054707 lea ecx, [esp]
    W32(c.esp + 0x8u, 0x0u);  // 0005470A mov dword ptr [esp+0x08], 0x00
    W32(c.esp, 0x7B7790u);  // 00054712 mov dword ptr [esp], 0x7B7790
    CallAt(c, R32(0x7B7794u), 0x0005471F);  // 00054719 call [0x007B7794]
    c.ecx = R32(c.esp + 0x10u);  // 0005471F mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 00054723 mov [ecx], eax
    c.eax = c.ecx;  // 00054725 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 00054727 add esp, 0x0C
    return Ret(c, 0x4);  // 0005472A ret 0x04
}

// VertexIter_Clone_00054730 (00054730)
// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
void VertexIter_Clone_00054730(X86Context& c) {
    Push(c, c.esi);  // 00054730 push esi
    Push(c, 0xCu);  // 00054731 push 0x0C
    c.esi = c.ecx;  // 00054733 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0005473A);  // 00054735 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0005473A add esp, 0x04
    if (c.eax != 0) {  // 0005473F jz 0x0005475B
        W32(c.eax, 0x7B77ACu);  // 00054741 mov dword ptr [eax], 0x7B77AC
        c.ecx = R32(c.esi + 0x4u);  // 00054747 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0005474A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0005474D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 00054750 mov [eax+0x08], edx
        W32(c.eax, 0x7B7790u);  // 00054753 mov dword ptr [eax], 0x7B7790
        c.esi = Pop(c);  // 00054759 pop esi
        return Ret(c);  // 0005475A ret
    }
    c.eax = 0u;  // 0005475B xor eax, eax
    c.esi = Pop(c);  // 0005475D pop esi
    return Ret(c);  // 0005475E ret
}

// SetLowByte_00054A00 (00054A00)
// a register's low byte set, its upper bytes kept
void SetLowByte_00054A00(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x901E8Eu)));  // 00054A00 mov al, byte ptr [0x00901E8E]
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00054A05 mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 4u);  // 00054A07 shr cl, 0x04
    SetLow8(c.ecx, ~(c.ecx & 0xFF));  // 00054A0A not cl
    SetLow8(c.ecx, (c.ecx & 0xFF) << 4u);  // 00054A0C shl cl, 0x04
    SetLow8(c.ecx, (c.ecx & 0xFF) ^ (c.eax & 0xFF));  // 00054A0F xor cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x10u);  // 00054A11 and cl, 0x10
    SetLow8(c.eax, (c.eax & 0xFF) ^ (c.ecx & 0xFF));  // 00054A14 xor al, cl
    W8(0x901E8Eu, uint8_t((c.eax & 0xFF)));  // 00054A16 mov byte ptr [0x00901E8E], al
    return Ret(c);  // 00054A1B ret
}

// VertexIter_Clone_00055400 (00055400)
// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
void VertexIter_Clone_00055400(X86Context& c) {
    Push(c, c.esi);  // 00055400 push esi
    Push(c, 0xCu);  // 00055401 push 0x0C
    c.esi = c.ecx;  // 00055403 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0005540A);  // 00055405 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0005540A add esp, 0x04
    if (c.eax != 0) {  // 0005540F jz 0x0005542B
        W32(c.eax, 0x7B7A88u);  // 00055411 mov dword ptr [eax], 0x7B7A88
        c.ecx = R32(c.esi + 0x4u);  // 00055417 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0005541A mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0005541D mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 00055420 mov [eax+0x08], edx
        W32(c.eax, 0x7B7A6Cu);  // 00055423 mov dword ptr [eax], 0x7B7A6C
        c.esi = Pop(c);  // 00055429 pop esi
        return Ret(c);  // 0005542A ret
    }
    c.eax = 0u;  // 0005542B xor eax, eax
    c.esi = Pop(c);  // 0005542D pop esi
    return Ret(c);  // 0005542E ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0004D910) { decomp::exact::VertexIter_Clone(ctx); }
DECOMP_FUNC(0004DC00) { decomp::exact::SetLowByte(ctx); }
DECOMP_FUNC(0004DFD0) { decomp::exact::Shader_NewVertexIter(ctx); }
DECOMP_FUNC(0004E000) { decomp::exact::VertexIter_Clone_0004E000(ctx); }
DECOMP_FUNC(0004E2F0) { decomp::exact::Shader_Toggle(ctx); }
DECOMP_FUNC(0004E730) { decomp::exact::Shader_NewVertexIter_0004E730(ctx); }
DECOMP_FUNC(0004E760) { decomp::exact::VertexIter_Clone_0004E760(ctx); }
DECOMP_FUNC(0004E880) { decomp::exact::SetLowByte_0004E880(ctx); }
DECOMP_FUNC(0004EB60) { decomp::exact::Shader_GetName(ctx); }
DECOMP_FUNC(0004EB80) { decomp::exact::Shader_NewVertexIter_0004EB80(ctx); }
DECOMP_FUNC(0004EBB0) { decomp::exact::VertexIter_Clone_0004EBB0(ctx); }
DECOMP_FUNC(0004EF60) { decomp::exact::SetLowByte_0004EF60(ctx); }
DECOMP_FUNC(0004EF90) { decomp::exact::cdOcean_LoadWaveSet(ctx); }
DECOMP_FUNC(000508E0) { decomp::exact::Shader_InitPixelShaders(ctx); }
DECOMP_FUNC(00050D80) { decomp::exact::VertexIter_Clone_00050D80(ctx); }
DECOMP_FUNC(00051070) { decomp::exact::Shader_AddOpaqueWater(ctx); }
DECOMP_FUNC(000510E0) { decomp::exact::SetLowByte_000510E0(ctx); }
DECOMP_FUNC(00051570) { decomp::exact::Shader_NewVertexIter_00051570(ctx); }
DECOMP_FUNC(000515A0) { decomp::exact::VertexIter_Clone_000515A0(ctx); }
DECOMP_FUNC(00051870) { decomp::exact::SetLowByte_00051870(ctx); }
DECOMP_FUNC(00052640) { decomp::exact::Shader_InitVertexShaders(ctx); }
DECOMP_FUNC(000527B0) { decomp::exact::Shader_NewVertexIter_000527B0(ctx); }
DECOMP_FUNC(000527E0) { decomp::exact::VertexIter_Clone_000527E0(ctx); }
DECOMP_FUNC(00052AF0) { decomp::exact::SetLowByte_00052AF0(ctx); }
DECOMP_FUNC(00052B10) { decomp::exact::Shader_AddOpaqueByClass(ctx); }
DECOMP_FUNC(00052EA0) { decomp::exact::Shader_NewVertexIter_00052EA0(ctx); }
DECOMP_FUNC(00052ED0) { decomp::exact::VertexIter_Clone_00052ED0(ctx); }
DECOMP_FUNC(000531A0) { decomp::exact::Shader_Toggle_000531A0(ctx); }
DECOMP_FUNC(00053F60) { decomp::exact::Shader_InitVertexShaders_00053F60(ctx); }
DECOMP_FUNC(00054020) { decomp::exact::Shader_NewVertexIter_00054020(ctx); }
DECOMP_FUNC(00054050) { decomp::exact::VertexIter_Clone_00054050(ctx); }
DECOMP_FUNC(00054340) { decomp::exact::SetLowByte_00054340(ctx); }
DECOMP_FUNC(00054700) { decomp::exact::Shader_NewVertexIter_00054700(ctx); }
DECOMP_FUNC(00054730) { decomp::exact::VertexIter_Clone_00054730(ctx); }
DECOMP_FUNC(00054A00) { decomp::exact::SetLowByte_00054A00(ctx); }
DECOMP_FUNC(00055400) { decomp::exact::VertexIter_Clone_00055400(ctx); }
