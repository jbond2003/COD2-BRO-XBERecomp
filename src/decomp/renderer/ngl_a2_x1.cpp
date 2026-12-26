// renderer/ngl: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// nglVertexWriter_Init (0001F0B0)
// a vertex writer (esi) set up on a mesh's section (edi; its vertex data at +4): the data's vertex buffer (+0x44)
// locked first unless its flags (+0x24) have 0x40000 (already memory); the writer's vtable 0x0083273c, its count 0
// and its section. Returns the writer
void nglVertexWriter_Init(X86Context& c) {
    c.eax = R32(c.edi + 0x4u);  // 0001F0B0 mov eax, [edi+0x04]
    if ((R32(c.eax + 0x24u) & 0x40000u) == 0) {  // 0001F0BA jnz 0x0001F0CE
        Push(c, 0x0u);  // 0001F0BC push 0x00
        Push(c, 0x0u);  // 0001F0BE push 0x00
        c.ecx = c.eax + 0x44u;  // 0001F0C0 lea ecx, [eax+0x44]
        CallAt(c, 0x00066940, 0x0001F0C8);  // 0001F0C3 call 0x00066940
        c.ecx = R32(c.edi + 0x4u);  // 0001F0C8 mov ecx, [edi+0x04]
        W32(c.ecx + 0x44u, c.eax);  // 0001F0CB mov [ecx+0x44], eax
    }
    W32(c.esi + 0x4u, 0x0u);  // 0001F0CE mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, c.edi);  // 0001F0D5 mov [esi+0x08], edi
    W32(c.esi, 0x83273Cu);  // 0001F0D8 mov dword ptr [esi], 0x83273C
    c.eax = c.esi;  // 0001F0DE mov eax, esi
    return Ret(c);  // 0001F0E0 ret
}

// Shader_NewVertexIter (0001F0F0)
// a shader class's new vertex iterator over a mesh: an iterator (vtable, mesh, 0) built in the game's frame
// and copied by its vtable's +4 (Clone, ecx the iterator), the copy stored at `out`. Returns `out`. The position
// material's vertex writer has the two swapped (vtable, 0, mesh): `mesh_at` 8
void Shader_NewVertexIter(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 0001F0F0 sub esp, 0x0C
    W32(c.esp + 0x8u, c.ecx);  // 0001F0F3 mov [esp+0x08], ecx
    c.ecx = c.esp;  // 0001F0F7 lea ecx, [esp]
    W32(c.esp + 0x4u, 0x0u);  // 0001F0FA mov dword ptr [esp+0x04], 0x00
    W32(c.esp, 0x83273Cu);  // 0001F102 mov dword ptr [esp], 0x83273C
    CallAt(c, R32(0x832740u), 0x0001F10F);  // 0001F109 call [0x00832740]
    c.ecx = R32(c.esp + 0x10u);  // 0001F10F mov ecx, [esp+0x10]
    W32(c.ecx, c.eax);  // 0001F113 mov [ecx], eax
    c.eax = c.ecx;  // 0001F115 mov eax, ecx
    c.esp = c.esp + 0xCu;  // 0001F117 add esp, 0x0C
    return Ret(c, 0x4);  // 0001F11A ret 0x04
}

// VertexIter_Clone (0001F1A0)
// a vertex iterator (12 bytes: its vtable, the mesh, a position) copied into new memory (`alloc`, the game's
// operator new, one push deeper): first its base class's vtable, then its own. Returns the copy, 0 when out of memory
void VertexIter_Clone(X86Context& c) {
    Push(c, c.esi);  // 0001F1A0 push esi
    Push(c, 0xCu);  // 0001F1A1 push 0x0C
    c.esi = c.ecx;  // 0001F1A3 mov esi, ecx
    CallAt(c, 0x00042C10, 0x0001F1AA);  // 0001F1A5 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0001F1AA add esp, 0x04
    if (c.eax != 0) {  // 0001F1AF jz 0x0001F1CB
        W32(c.eax, 0x832790u);  // 0001F1B1 mov dword ptr [eax], 0x832790
        c.ecx = R32(c.esi + 0x4u);  // 0001F1B7 mov ecx, [esi+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 0001F1BA mov [eax+0x04], ecx
        c.edx = R32(c.esi + 0x8u);  // 0001F1BD mov edx, [esi+0x08]
        W32(c.eax + 0x8u, c.edx);  // 0001F1C0 mov [eax+0x08], edx
        W32(c.eax, 0x83273Cu);  // 0001F1C3 mov dword ptr [eax], 0x83273C
        c.esi = Pop(c);  // 0001F1C9 pop esi
        return Ret(c);  // 0001F1CA ret
    }
    c.eax = 0u;  // 0001F1CB xor eax, eax
    c.esi = Pop(c);  // 0001F1CD pop esi
    return Ret(c);  // 0001F1CE ret
}

// nglMatrixOrthoOffCenter (0005EEA0)
// nglMatrixOrthoOffCenter: the rectangle left..right, bottom..top mapped to -1..1 (the scale 2 at 0x0083eba8)
void nglMatrixOrthoOffCenter(X86Context& c) {
    Push(c, c.ebp);  // 0005EEA0 push ebp
    c.ebp = c.esp;  // 0005EEA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0005EEA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x40u;  // 0005EEA6 sub esp, 0x40
    c.xmm[0] = X86Xmm{};  // 0005EEA9 xorps xmm0, xmm0
    LoadSS(c, 5, R32(c.ebp + 0x18u));  // 0005EEAC movss xmm5, dword ptr [ebp+0x18]
    LoadSS(c, 1, R32(c.ebp + 0x10u));  // 0005EEB1 movss xmm1, dword ptr [ebp+0x10]
    LoadSS(c, 6, R32(c.ebp + 0x14u));  // 0005EEB6 movss xmm6, dword ptr [ebp+0x14]
    LoadSS(c, 3, R32(c.ebp + 0xCu));  // 0005EEBB movss xmm3, dword ptr [ebp+0x0C]
    LoadSS(c, 7, R32(0x83EB20u));  // 0005EEC0 movss xmm7, dword ptr [0x0083EB20]
    c.eax = R32(c.ebp + 0x8u);  // 0005EEC8 mov eax, [ebp+0x08]
    c.xmm[2] = c.xmm[5];  // 0005EECB movaps xmm2, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0005EECE subss xmm2, xmm1
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0005EED2 addss xmm1, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 0005EED6 divss xmm1, xmm2
    c.xmm[4] = c.xmm[6];  // 0005EEDA movaps xmm4, xmm6
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 0005EEDD subss xmm4, xmm3
    W32(c.esp + 0xCu, c.xmm[7].u[0]);  // 0005EEE1 movss [esp+0x0C], xmm7
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0005EEE7 movss [esp+0x08], xmm0
    c.xmm[5] = c.xmm[0];  // 0005EEED movaps xmm5, xmm0
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[1].f[0];  // 0005EEF0 subss xmm5, xmm1
    W32(c.esp + 0x4u, c.xmm[5].u[0]);  // 0005EEF4 movss [esp+0x04], xmm5
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 0005EEFA addss xmm3, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[4].f[0];  // 0005EEFE divss xmm3, xmm4
    c.xmm[1] = c.xmm[0];  // 0005EF02 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0005EF05 subss xmm1, xmm3
    W32(c.esp, c.xmm[1].u[0]);  // 0005EF09 movss [esp], xmm1
    c.xmm[1] = M128(c.esp);  // 0005EF0E movaps xmm1, [esp]
    M128(c.esp + 0x30u) = c.xmm[1];  // 0005EF12 movaps [esp+0x30], xmm1
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0005EF17 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[7].u[0]);  // 0005EF1D movss [esp+0x08], xmm7
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0005EF23 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 0005EF29 movss [esp], xmm0
    c.xmm[1] = M128(c.esp);  // 0005EF2E movaps xmm1, [esp]
    M128(c.esp + 0x20u) = c.xmm[1];  // 0005EF32 movaps [esp+0x20], xmm1
    LoadSS(c, 1, R32(0x83EBA8u));  // 0005EF37 movss xmm1, dword ptr [0x0083EBA8]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0005EF3F movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0005EF45 movss [esp+0x08], xmm0
    c.xmm[3] = c.xmm[1];  // 0005EF4B movaps xmm3, xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 0005EF4E movss [esp], xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[2].f[0];  // 0005EF53 divss xmm3, xmm2
    W32(c.esp + 0x4u, c.xmm[3].u[0]);  // 0005EF57 movss [esp+0x04], xmm3
    c.xmm[2] = M128(c.esp);  // 0005EF5D movaps xmm2, [esp]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0005EF61 movss [esp+0x0C], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0005EF67 movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0005EF6D movss [esp+0x04], xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[4].f[0];  // 0005EF73 divss xmm1, xmm4
    W32(c.esp, c.xmm[1].u[0]);  // 0005EF77 movss [esp], xmm1
    c.xmm[0] = M128(c.esp);  // 0005EF7C movaps xmm0, [esp]
    M128(c.esp) = c.xmm[0];  // 0005EF80 movaps [esp], xmm0
    c.edx = R32(c.esp);  // 0005EF84 mov edx, [esp]
    c.ecx = c.eax;  // 0005EF87 mov ecx, eax
    W32(c.ecx, c.edx);  // 0005EF89 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0005EF8B mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0005EF8F mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0005EF92 mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0005EF96 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0xCu);  // 0005EF99 mov edx, [esp+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 0005EF9D mov [ecx+0x0C], edx
    M128(c.esp + 0x10u) = c.xmm[2];  // 0005EFA0 movaps [esp+0x10], xmm2
    c.edx = R32(c.esp + 0x10u);  // 0005EFA5 mov edx, [esp+0x10]
    c.ecx = c.eax + 0x10u;  // 0005EFA9 lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 0005EFAC mov [ecx], edx
    c.edx = R32(c.esp + 0x14u);  // 0005EFAE mov edx, [esp+0x14]
    W32(c.ecx + 0x4u, c.edx);  // 0005EFB2 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x18u);  // 0005EFB5 mov edx, [esp+0x18]
    W32(c.ecx + 0x8u, c.edx);  // 0005EFB9 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0005EFBC mov edx, [esp+0x1C]
    W32(c.ecx + 0xCu, c.edx);  // 0005EFC0 mov [ecx+0x0C], edx
    c.edx = R32(c.esp + 0x20u);  // 0005EFC3 mov edx, [esp+0x20]
    c.ecx = c.eax + 0x20u;  // 0005EFC7 lea ecx, [eax+0x20]
    W32(c.ecx, c.edx);  // 0005EFCA mov [ecx], edx
    c.edx = R32(c.esp + 0x24u);  // 0005EFCC mov edx, [esp+0x24]
    W32(c.ecx + 0x4u, c.edx);  // 0005EFD0 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x28u);  // 0005EFD3 mov edx, [esp+0x28]
    W32(c.ecx + 0x8u, c.edx);  // 0005EFD7 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0005EFDA mov edx, [esp+0x2C]
    W32(c.ecx + 0xCu, c.edx);  // 0005EFDE mov [ecx+0x0C], edx
    c.edx = R32(c.esp + 0x30u);  // 0005EFE1 mov edx, [esp+0x30]
    c.ecx = c.eax + 0x30u;  // 0005EFE5 lea ecx, [eax+0x30]
    W32(c.ecx, c.edx);  // 0005EFE8 mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 0005EFEA mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.edx);  // 0005EFEE mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x38u);  // 0005EFF1 mov edx, [esp+0x38]
    W32(c.ecx + 0x8u, c.edx);  // 0005EFF5 mov [ecx+0x08], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0005EFF8 mov edx, [esp+0x3C]
    W32(c.ecx + 0xCu, c.edx);  // 0005EFFC mov [ecx+0x0C], edx
    c.esp = c.ebp;  // 0005EFFF mov esp, ebp
    c.ebp = Pop(c);  // 0005F001 pop ebp
    return Ret(c);  // 0005F002 ret
}

// nglGetMatrixCopy (00062D80)
// one of the current scene's matrices (nglGetMatrix 0x61f30: a 16-aligned scratch matrix in the game's frame, the
// matrix's number) copied to `out`. Returns the matrix nglGetMatrix gave
void nglGetMatrixCopy(X86Context& c) {
    Push(c, c.ebp);  // 00062D80 push ebp
    c.ebp = c.esp;  // 00062D81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00062D83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x48u;  // 00062D86 sub esp, 0x48
    c.eax = R32(c.ebp + 0xCu);  // 00062D89 mov eax, [ebp+0x0C]
    Push(c, c.esi);  // 00062D8C push esi
    Push(c, c.edi);  // 00062D8D push edi
    Push(c, c.eax);  // 00062D8E push eax
    c.ecx = c.esp + 0x14u;  // 00062D8F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00062D93 push ecx
    CallAt(c, 0x00061F30, 0x00062D99);  // 00062D94 call 0x00061F30
    c.edi = R32(c.ebp + 0x8u);  // 00062D99 mov edi, [ebp+0x08]
    c.esp = c.esp + 0x8u;  // 00062D9C add esp, 0x08
    c.ecx = 0x10u;  // 00062D9F mov ecx, 0x10
    c.esi = c.eax;  // 00062DA4 mov esi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 00062DA6 rep movsd
    c.edi = Pop(c);  // 00062DA8 pop edi
    c.esi = Pop(c);  // 00062DA9 pop esi
    c.esp = c.ebp;  // 00062DAA mov esp, ebp
    c.ebp = Pop(c);  // 00062DAC pop ebp
    return Ret(c);  // 00062DAD ret
}

// nglProjectPointCopy (00062DB0)
// a point projected (nglProjectPoint 0x62310, into 16 bytes of the game's frame) and its four words copied to `out`.
// Returns the fourth word
void nglProjectPointCopy(X86Context& c) {
    Push(c, c.ebp);  // 00062DB0 push ebp
    c.ebp = c.esp;  // 00062DB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00062DB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00062DB6 sub esp, 0x10
    c.eax = R32(c.ebp + 0xCu);  // 00062DB9 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 00062DBC push eax
    c.ecx = c.esp + 0x4u;  // 00062DBD lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00062DC1 push ecx
    CallAt(c, 0x00062310, 0x00062DC7);  // 00062DC2 call 0x00062310
    c.ecx = R32(c.eax);  // 00062DC7 mov ecx, [eax]
    c.edx = R32(c.ebp + 0x8u);  // 00062DC9 mov edx, [ebp+0x08]
    W32(c.edx, c.ecx);  // 00062DCC mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00062DCE mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 00062DD1 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 00062DD4 mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00062DD7 mov [edx+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 00062DDA mov eax, [eax+0x0C]
    c.esp = c.esp + 0x8u;  // 00062DDD add esp, 0x08
    W32(c.edx + 0xCu, c.eax);  // 00062DE0 mov [edx+0x0C], eax
    c.esp = c.ebp;  // 00062DE3 mov esp, ebp
    c.ebp = Pop(c);  // 00062DE5 pop ebp
    return Ret(c);  // 00062DE6 ret
}

// Manager_DeletingDtor (000641A0)
// a manager's deleting destructor (the NGL and animation managers: thiscall, the flags on the stack): its tree at +4
// destroyed (`tree_dtor`, ecx the tree), its vtable set back to its base class's, and the manager itself freed
// (Mem_AlignedFree 0x939b0, cdecl) when bit 0 of the flags is set. Returns the manager
void Manager_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000641A0 push esi
    c.esi = c.ecx;  // 000641A1 mov esi, ecx
    c.ecx = c.esi + 0x4u;  // 000641A3 lea ecx, [esi+0x04]
    CallAt(c, 0x00063D60, 0x000641AB);  // 000641A6 call 0x00063D60
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x8381CCu);  // 000641B0 mov dword ptr [esi], 0x8381CC
    if ((ua & ub) != 0) {  // 000641B6 jz 0x000641C1
        Push(c, c.esi);  // 000641B8 push esi
        CallAt(c, 0x000939B0, 0x000641BE);  // 000641B9 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000641BE add esp, 0x04
    }
    c.eax = c.esi;  // 000641C1 mov eax, esi
    c.esi = Pop(c);  // 000641C3 pop esi
    return Ret(c, 0x4);  // 000641C4 ret 0x04
}

// Manager_DeletingDtor_000641D0 (000641D0)
// a manager's deleting destructor (the NGL and animation managers: thiscall, the flags on the stack): its tree at +4
// destroyed (`tree_dtor`, ecx the tree), its vtable set back to its base class's, and the manager itself freed
// (Mem_AlignedFree 0x939b0, cdecl) when bit 0 of the flags is set. Returns the manager
void Manager_DeletingDtor_000641D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000641D0 push esi
    c.esi = c.ecx;  // 000641D1 mov esi, ecx
    c.ecx = c.esi + 0x4u;  // 000641D3 lea ecx, [esi+0x04]
    CallAt(c, 0x00069C60, 0x000641DB);  // 000641D6 call 0x00069C60
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x7BC91Cu);  // 000641E0 mov dword ptr [esi], 0x7BC91C
    if ((ua & ub) != 0) {  // 000641E6 jz 0x000641F1
        Push(c, c.esi);  // 000641E8 push esi
        CallAt(c, 0x000939B0, 0x000641EE);  // 000641E9 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000641EE add esp, 0x04
    }
    c.eax = c.esi;  // 000641F1 mov eax, esi
    c.esi = Pop(c);  // 000641F3 pop esi
    return Ret(c, 0x4);  // 000641F4 ret 0x04
}

// nglFindFontAddRef (000658C0)
// a font by name with its reference count (+0x20) raised; a font not loaded yet is loaded (vtable +0x1c)
void nglFindFontAddRef(X86Context& c) {
    c.ecx = R32(0x9028D0u);  // 000658C0 mov ecx, [0x009028D0]
    c.eax = R32(c.ecx);  // 000658C6 mov eax, [ecx]
    Push(c, c.esi);  // 000658C8 push esi
    c.esi = R32(c.esp + 0x8u);  // 000658C9 mov esi, [esp+0x08]
    Push(c, c.esi);  // 000658CD push esi
    CallAt(c, R32(c.eax + 0x8u), 0x000658D1);  // 000658CE call [eax+0x08]
    if (c.eax != 0) {  // 000658D3 jz 0x000658DA
        W32(c.eax + 0x20u, R32(c.eax + 0x20u) + 1u);  // 000658D5 inc [eax+0x20]
        c.esi = Pop(c);  // 000658D8 pop esi
        return Ret(c);  // 000658D9 ret
    }
    c.ecx = R32(0x9028D0u);  // 000658DA mov ecx, [0x009028D0]
    c.edx = R32(c.ecx);  // 000658E0 mov edx, [ecx]
    Push(c, c.esi);  // 000658E2 push esi
    CallAt(c, R32(c.edx + 0x1Cu), 0x000658E6);  // 000658E3 call [edx+0x1C]
    c.esi = Pop(c);  // 000658E6 pop esi
    return Ret(c);  // 000658E7 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001F0B0) { decomp::exact::nglVertexWriter_Init(ctx); }
DECOMP_FUNC(0001F0F0) { decomp::exact::Shader_NewVertexIter(ctx); }
DECOMP_FUNC(0001F1A0) { decomp::exact::VertexIter_Clone(ctx); }
DECOMP_FUNC(0005EEA0) { decomp::exact::nglMatrixOrthoOffCenter(ctx); }
DECOMP_FUNC(00062D80) { decomp::exact::nglGetMatrixCopy(ctx); }
DECOMP_FUNC(00062DB0) { decomp::exact::nglProjectPointCopy(ctx); }
DECOMP_FUNC(000641A0) { decomp::exact::Manager_DeletingDtor(ctx); }
DECOMP_FUNC(000641D0) { decomp::exact::Manager_DeletingDtor_000641D0(ctx); }
DECOMP_FUNC(000658C0) { decomp::exact::nglFindFontAddRef(ctx); }
