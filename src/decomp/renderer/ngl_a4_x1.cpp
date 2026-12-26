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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// nglNode_CalcWorldMatrix (000495D0)
// nglNode_CalcWorldMatrix: a mesh node's world matrix (the node's first 0x40 bytes) into `out`; a node whose
// instance (+0x90) has bit 1 set has its scale (the instance's +0x10) divided out of rows 0..2 (the reciprocal
// refined once: (2 - r * s) * r, the 2s at 0x007b4770). Returns out
void nglNode_CalcWorldMatrix(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000495D0 push ebp
    c.ebp = c.esp;  // 000495D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000495D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x88u;  // 000495D6 sub esp, 0x88
    Push(c, c.esi);  // 000495DC push esi
    c.esi = c.ecx;  // 000495DD mov esi, ecx
    c.eax = R32(c.esi + 0x90u);  // 000495DF mov eax, [esi+0x90]
    ua = uint32_t(R8(c.eax)); ub = 0x2u;
    Push(c, c.edi);  // 000495E8 push edi
    if ((ua & ub) != 0) {  // 000495E9 jz 0x00049731
        c.xmm[0] = M128(c.eax + 0x10u);  // 000495EF movaps xmm0, [eax+0x10]
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = 1.0f / b; } }  // 000495F3 rcpps xmm1, xmm0
        c.xmm[2] = c.xmm[1];  // 000495F6 movaps xmm2, xmm1
        MulPs(c.xmm[2], c.xmm[0]);  // 000495F9 mulps xmm2, xmm0
        c.xmm[0] = M128(0x7B4770u);  // 000495FC movaps xmm0, [0x007B4770]
        SubPs(c.xmm[0], c.xmm[2]);  // 00049603 subps xmm0, xmm2
        MulPs(c.xmm[0], c.xmm[1]);  // 00049606 mulps xmm0, xmm1
        M128(c.esp + 0x40u) = c.xmm[0];  // 00049609 movaps [esp+0x40], xmm0
        c.eax = c.esi;  // 0004960E mov eax, esi
        c.ecx = R32(c.eax);  // 00049610 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00049612 mov edx, [eax+0x04]
        W32(c.esp + 0x10u, c.ecx);  // 00049615 mov [esp+0x10], ecx
        c.ecx = R32(c.eax + 0x8u);  // 00049619 mov ecx, [eax+0x08]
        W32(c.esp + 0x14u, c.edx);  // 0004961C mov [esp+0x14], edx
        c.edx = R32(c.eax + 0xCu);  // 00049620 mov edx, [eax+0x0C]
        W32(c.esp + 0x18u, c.ecx);  // 00049623 mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 00049627 mov [esp+0x1C], edx
        c.xmm[2] = M128(c.esp + 0x10u);  // 0004962B movaps xmm2, [esp+0x10]
        c.eax = c.esi + 0x10u;  // 00049630 lea eax, [esi+0x10]
        c.ecx = R32(c.eax);  // 00049633 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00049635 mov edx, [eax+0x04]
        W32(c.esp + 0x10u, c.ecx);  // 00049638 mov [esp+0x10], ecx
        c.ecx = R32(c.eax + 0x8u);  // 0004963C mov ecx, [eax+0x08]
        W32(c.esp + 0x14u, c.edx);  // 0004963F mov [esp+0x14], edx
        c.edx = R32(c.eax + 0xCu);  // 00049643 mov edx, [eax+0x0C]
        W32(c.esp + 0x18u, c.ecx);  // 00049646 mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.edx);  // 0004964A mov [esp+0x1C], edx
        c.eax = c.esi + 0x20u;  // 0004964E lea eax, [esi+0x20]
        c.ecx = R32(c.eax);  // 00049651 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 00049653 mov edx, [eax+0x04]
        c.xmm[1] = c.xmm[0];  // 00049656 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00049659 shufps xmm1, xmm0, 0x00
        MulPs(c.xmm[2], c.xmm[1]);  // 0004965D mulps xmm2, xmm1
        M128(c.esp + 0x20u) = c.xmm[2];  // 00049660 movaps [esp+0x20], xmm2
        c.xmm[2] = M128(c.esp + 0x10u);  // 00049665 movaps xmm2, [esp+0x10]
        W32(c.esp + 0x10u, c.ecx);  // 0004966A mov [esp+0x10], ecx
        c.ecx = R32(c.eax + 0x8u);  // 0004966E mov ecx, [eax+0x08]
        W32(c.esp + 0x14u, c.edx);  // 00049671 mov [esp+0x14], edx
        c.edx = R32(c.eax + 0xCu);  // 00049675 mov edx, [eax+0x0C]
        c.eax = R32(c.esp + 0x20u);  // 00049678 mov eax, [esp+0x20]
        W32(c.esp + 0x18u, c.ecx);  // 0004967C mov [esp+0x18], ecx
        c.ecx = R32(c.esp + 0x24u);  // 00049680 mov ecx, [esp+0x24]
        W32(c.esp + 0x1Cu, c.edx);  // 00049684 mov [esp+0x1C], edx
        c.edx = R32(c.esp + 0x28u);  // 00049688 mov edx, [esp+0x28]
        c.xmm[1] = c.xmm[0];  // 0004968C movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 0004968F shufps xmm1, xmm0, 0x55
        W32(c.esp + 0x50u, c.eax);  // 00049693 mov [esp+0x50], eax
        c.eax = R32(c.esp + 0x2Cu);  // 00049697 mov eax, [esp+0x2C]
        MulPs(c.xmm[2], c.xmm[1]);  // 0004969B mulps xmm2, xmm1
        M128(c.esp + 0x30u) = c.xmm[2];  // 0004969E movaps [esp+0x30], xmm2
        W32(c.esp + 0x54u, c.ecx);  // 000496A3 mov [esp+0x54], ecx
        c.ecx = R32(c.esp + 0x30u);  // 000496A7 mov ecx, [esp+0x30]
        c.xmm[1] = c.xmm[0];  // 000496AB movaps xmm1, xmm0
        W32(c.esp + 0x58u, c.edx);  // 000496AE mov [esp+0x58], edx
        c.edx = R32(c.esp + 0x34u);  // 000496B2 mov edx, [esp+0x34]
        W32(c.esp + 0x5Cu, c.eax);  // 000496B6 mov [esp+0x5C], eax
        c.eax = R32(c.esp + 0x38u);  // 000496BA mov eax, [esp+0x38]
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000496BE shufps xmm1, xmm0, 0xAA
        c.xmm[0] = M128(c.esp + 0x10u);  // 000496C2 movaps xmm0, [esp+0x10]
        W32(c.esp + 0x60u, c.ecx);  // 000496C7 mov [esp+0x60], ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 000496CB mov ecx, [esp+0x3C]
        MulPs(c.xmm[0], c.xmm[1]);  // 000496CF mulps xmm0, xmm1
        M128(c.esp + 0x10u) = c.xmm[0];  // 000496D2 movaps [esp+0x10], xmm0
        W32(c.esp + 0x64u, c.edx);  // 000496D7 mov [esp+0x64], edx
        c.edx = R32(c.esp + 0x10u);  // 000496DB mov edx, [esp+0x10]
        W32(c.esp + 0x68u, c.eax);  // 000496DF mov [esp+0x68], eax
        c.eax = R32(c.esp + 0x14u);  // 000496E3 mov eax, [esp+0x14]
        c.esi = c.esi + 0x30u;  // 000496E7 add esi, 0x30
        W32(c.esp + 0x6Cu, c.ecx);  // 000496EA mov [esp+0x6C], ecx
        c.ecx = R32(c.esp + 0x18u);  // 000496EE mov ecx, [esp+0x18]
        W32(c.esp + 0x70u, c.edx);  // 000496F2 mov [esp+0x70], edx
        c.edx = R32(c.esp + 0x1Cu);  // 000496F6 mov edx, [esp+0x1C]
        W32(c.esp + 0x74u, c.eax);  // 000496FA mov [esp+0x74], eax
        c.eax = R32(c.esi);  // 000496FE mov eax, [esi]
        W32(c.esp + 0x78u, c.ecx);  // 00049700 mov [esp+0x78], ecx
        c.ecx = R32(c.esi + 0x4u);  // 00049704 mov ecx, [esi+0x04]
        W32(c.esp + 0x7Cu, c.edx);  // 00049707 mov [esp+0x7C], edx
        c.edx = R32(c.esi + 0x8u);  // 0004970B mov edx, [esi+0x08]
        W32(c.esp + 0x80u, c.eax);  // 0004970E mov [esp+0x80], eax
        W32(c.esp + 0x84u, c.ecx);  // 00049715 mov [esp+0x84], ecx
        W32(c.esp + 0x88u, c.edx);  // 0004971C mov [esp+0x88], edx
        c.eax = R32(c.esi + 0xCu);  // 00049723 mov eax, [esi+0x0C]
        W32(c.esp + 0x8Cu, c.eax);  // 00049726 mov [esp+0x8C], eax
        c.esi = c.esp + 0x50u;  // 0004972D lea esi, [esp+0x50]
    }
    c.eax = R32(c.ebp + 0x8u);  // 00049731 mov eax, [ebp+0x08]
    c.edi = c.eax;  // 00049734 mov edi, eax
    c.ecx = 0x10u;  // 00049736 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 0004973B rep movsd
    c.edi = Pop(c);  // 0004973D pop edi
    c.esi = Pop(c);  // 0004973E pop esi
    c.esp = c.ebp;  // 0004973F mov esp, ebp
    c.ebp = Pop(c);  // 00049741 pop ebp
    return Ret(c, 0x4);  // 00049742 ret 0x04
}

// nglIndexBuffer_Clear (0007A3F0)
void nglIndexBuffer_Clear(X86Context& c) {
    W32(c.ecx, 0x0u);  // 0007A3F0 mov dword ptr [ecx], 0x00
    return Ret(c);  // 0007A3F6 ret
}

// Manager_DeletingDtor (0007AF30)
// a manager's deleting destructor (the NGL and animation managers: thiscall, the flags on the stack): its tree at +4
// destroyed (`tree_dtor`, ecx the tree), its vtable set back to its base class's, and the manager itself freed
// (Mem_AlignedFree 0x939b0, cdecl) when bit 0 of the flags is set. Returns the manager
void Manager_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0007AF30 push esi
    c.esi = c.ecx;  // 0007AF31 mov esi, ecx
    c.ecx = c.esi + 0x4u;  // 0007AF33 lea ecx, [esi+0x04]
    CallAt(c, 0x00069C60, 0x0007AF3B);  // 0007AF36 call 0x00069C60
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x7C1260u);  // 0007AF40 mov dword ptr [esi], 0x7C1260
    if ((ua & ub) != 0) {  // 0007AF46 jz 0x0007AF51
        Push(c, c.esi);  // 0007AF48 push esi
        CallAt(c, 0x000939B0, 0x0007AF4E);  // 0007AF49 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0007AF4E add esp, 0x04
    }
    c.eax = c.esi;  // 0007AF51 mov eax, esi
    c.esi = Pop(c);  // 0007AF53 pop esi
    return Ret(c, 0x4);  // 0007AF54 ret 0x04
}

// Func_0007B1A0 (0007B1A0)
void Func_0007B1A0(X86Context& c) {
    return Ret(c);  // 0007B1A0 ret
}

// nglPaletteSetEntry (0007B1B0)
// a palette's (its entries at +0) entry set
void nglPaletteSetEntry(X86Context& c) {
    c.eax = R32(c.ecx);  // 0007B1B0 mov eax, [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 0007B1B2 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0007B1B6 mov edx, [esp+0x04]
    W32(c.eax + c.edx * 4, c.ecx);  // 0007B1BA mov [eax+edx*4], ecx
    return Ret(c, 0x8);  // 0007B1BD ret 0x08
}

// Func_0007BE10 (0007BE10)
void Func_0007BE10(X86Context& c) {
    c.eax = 0x1u;  // 0007BE10 mov eax, 0x01
    return Ret(c);  // 0007BE15 ret
}

// UintMap_Find (000231F0)
// UintMap_Find: the value slot of key's entry in the map (count +0, 8-byte entries of key and value from +4, laid out
// as a binary tree in an array: the children of i at 2i+1 and 2i+2, the smaller key to the left); 0 when the search
// meets the end or an empty entry. ecx and edx as the game leaves them
void UintMap_Find(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 000231F0 push ebx
    Push(c, c.ebp);  // 000231F1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 000231F2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 000231F6 push esi
    c.esi = R32(c.ebp);  // 000231F7 mov esi, [ebp]
    c.ebx = 0u;  // 000231FA xor ebx, ebx
    ua = c.esi;
    Push(c, c.edi);  // 000231FE push edi
    if (int32_t(ua) == 0) goto loc_00023242;  // 000231FF jbe 0x00023242
loc_00023201:
    c.eax = R32(c.ebp + 0x4u);  // 00023201 mov eax, [ebp+0x04]
    c.edx = R32(c.esp + 0x18u);  // 00023204 mov edx, [esp+0x18]
    c.ecx = R32(c.eax + c.ebx * 8);  // 00023208 mov ecx, [eax+ebx*8]
    c.edx = R32(c.edx);  // 0002320B mov edx, [edx]
    if (c.ecx == c.edx) goto loc_0002324B;  // 0002320F jz 0x0002324B
    if (c.ecx < c.edx) {  // 00023211 jnb 0x00023219
        c.ebx = c.ebx + c.ebx * 1 + 0x2u;  // 00023213 lea ebx, [ebx+ebx*1+0x02]
        goto loc_0002321D;  // 00023217 jmp 0x0002321D
    }
    c.ebx = c.ebx + c.ebx * 1 + 0x1u;  // 00023219 lea ebx, [ebx+ebx*1+0x01]
loc_0002321D:
    if (c.ebx >= c.esi) goto loc_00023242;  // 0002321F jnb 0x00023242
    Push(c, 0x8u);  // 00023221 push 0x08
    c.esi = c.eax + c.ebx * 8;  // 00023223 lea esi, [eax+ebx*8]
    CallAt(c, 0x00055A60, 0x0002322B);  // 00023226 call 0x00055A60
    c.esp = c.esp + 0x4u;  // 0002322B add esp, 0x04
    c.edi = c.eax;  // 0002322E mov edi, eax
    c.ecx = 0x2u;  // 00023230 mov ecx, 0x02
    c.eax = 0u;  // 00023235 xor eax, eax
    ua = c.eax;
    while (c.ecx != 0) {  // 00023237 repe cmpsd
        const uint32_t a = R32(c.esi), b = R32(c.edi);
        c.esi += 4u, c.edi += 4u;
        c.ecx = c.ecx - 1u;
        ua = a - b;
        if (ua != 0) break;
    }
    if (ua == 0) goto loc_00023242;  // 00023239 jz 0x00023242
    c.esi = R32(c.ebp);  // 0002323B mov esi, [ebp]
    if (c.ebx < c.esi) goto loc_00023201;  // 00023240 jb 0x00023201
loc_00023242:
    c.edi = Pop(c);  // 00023242 pop edi
    c.esi = Pop(c);  // 00023243 pop esi
    c.ebp = Pop(c);  // 00023244 pop ebp
    c.eax = 0u;  // 00023245 xor eax, eax
    c.ebx = Pop(c);  // 00023247 pop ebx
    return Ret(c, 0x8);  // 00023248 ret 0x08
loc_0002324B:
    c.ecx = R32(c.ebp + 0x4u);  // 0002324B mov ecx, [ebp+0x04]
    c.edi = Pop(c);  // 0002324E pop edi
    c.esi = Pop(c);  // 0002324F pop esi
    c.ebp = Pop(c);  // 00023250 pop ebp
    c.eax = c.ecx + c.ebx * 8 + 0x4u;  // 00023251 lea eax, [ecx+ebx*8+0x04]
    c.ebx = Pop(c);  // 00023255 pop ebx
    return Ret(c, 0x8);  // 00023256 ret 0x08
}

// nglMaterial_Relocate4 (0004EA50)
// a material's four texture pointers (+0x1c, +0x24, +0x2c, +0x34) moved by delta where set (a loaded material
// relocated). Returns the last
void nglMaterial_Relocate4(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x1Cu);  // 0004EA50 mov eax, [ecx+0x1C]
    ua = c.eax;
    c.edx = R32(c.esp + 0x4u);  // 0004EA55 mov edx, [esp+0x04]
    if (ua != 0) {  // 0004EA59 jz 0x0004EA60
        c.eax = c.eax + c.edx;  // 0004EA5B add eax, edx
        W32(c.ecx + 0x1Cu, c.eax);  // 0004EA5D mov [ecx+0x1C], eax
    }
    c.eax = R32(c.ecx + 0x24u);  // 0004EA60 mov eax, [ecx+0x24]
    if (c.eax != 0) {  // 0004EA65 jz 0x0004EA6C
        c.eax = c.eax + c.edx;  // 0004EA67 add eax, edx
        W32(c.ecx + 0x24u, c.eax);  // 0004EA69 mov [ecx+0x24], eax
    }
    c.eax = R32(c.ecx + 0x2Cu);  // 0004EA6C mov eax, [ecx+0x2C]
    if (c.eax != 0) {  // 0004EA71 jz 0x0004EA78
        c.eax = c.eax + c.edx;  // 0004EA73 add eax, edx
        W32(c.ecx + 0x2Cu, c.eax);  // 0004EA75 mov [ecx+0x2C], eax
    }
    c.eax = R32(c.ecx + 0x34u);  // 0004EA78 mov eax, [ecx+0x34]
    if (c.eax != 0) {  // 0004EA7D jz 0x0004EA84
        c.eax = c.eax + c.edx;  // 0004EA7F add eax, edx
        W32(c.ecx + 0x34u, c.eax);  // 0004EA81 mov [ecx+0x34], eax
    }
    return Ret(c, 0x4);  // 0004EA84 ret 0x04
}

// nglAddRef (00063520)
// a reference count raised (the count at the pointer)
void nglAddRef(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00063520 mov eax, [esp+0x04]
    W32(c.eax, R32(c.eax) + 1u);  // 00063524 inc [eax]
    return Ret(c);  // 00063526 ret
}

// nglFindTexture (00063530)
// a texture by name, from the texture manager (vtable +8)
void nglFindTexture(X86Context& c) {
    c.ecx = R32(0x9025F0u);  // 00063530 mov ecx, [0x009025F0]
    c.edx = R32(c.esp + 0x4u);  // 00063536 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0006353A mov eax, [ecx]
    Push(c, c.edx);  // 0006353C push edx
    CallAt(c, R32(c.eax + 0x8u), 0x00063540);  // 0006353D call [eax+0x08]
    return Ret(c);  // 00063540 ret
}

// nglReleaseTexture (00063630)
// a texture released by the texture manager (vtable +0x20, (texture, 0, 0))
void nglReleaseTexture(X86Context& c) {
    c.ecx = R32(0x9025F0u);  // 00063630 mov ecx, [0x009025F0]
    c.edx = R32(c.esp + 0x4u);  // 00063636 mov edx, [esp+0x04]
    c.eax = R32(c.ecx);  // 0006363A mov eax, [ecx]
    Push(c, 0x0u);  // 0006363C push 0x00
    Push(c, 0x0u);  // 0006363E push 0x00
    Push(c, c.edx);  // 00063640 push edx
    CallAt(c, R32(c.eax + 0x20u), 0x00063644);  // 00063641 call [eax+0x20]
    return Ret(c);  // 00063644 ret
}

// nglTextCursor_NextToken (00063B80)
// nglTextCursor_NextToken: the cursor (ecx: +0 where it is, +4 the text, +8 its length) moved past spaces (not past
// a newline), the word up to the next space copied to out (at most size - 1 characters) and ended; eax its length
void nglTextCursor_NextToken(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00063B80 push esi
    c.esi = c.ecx;  // 00063B81 mov esi, ecx
    c.eax = R32(c.esi);  // 00063B83 mov eax, [esi]
    c.edx = R32(c.esi + 0x4u);  // 00063B85 mov edx, [esi+0x04]
    c.ecx = R32(c.esi + 0x8u);  // 00063B88 mov ecx, [esi+0x08]
    c.eax = c.eax - c.edx;  // 00063B8B sub eax, edx
    ua = c.eax; ub = c.ecx;
    Push(c, c.edi);  // 00063B8F push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00063BBA;  // 00063B90 jnl 0x00063BBA
loc_00063B92:
    c.ecx = R32(c.esi);  // 00063B92 mov ecx, [esi]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 00063B94 movsx edx, byte ptr [ecx]
    Push(c, c.edx);  // 00063B97 push edx
    CallAt(c, 0x001EEFA0, 0x00063B9D);  // 00063B98 call 0x001EEFA0
    c.esp = c.esp + 0x4u;  // 00063B9D add esp, 0x04
    if (c.eax == 0) goto loc_00063BBA;  // 00063BA2 jz 0x00063BBA
    c.eax = R32(c.esi);  // 00063BA4 mov eax, [esi]
    if (uint32_t(R8(c.eax)) == 0xAu) goto loc_00063BBA;  // 00063BA9 jz 0x00063BBA
    c.eax = c.eax + 1u;  // 00063BAB inc eax
    W32(c.esi, c.eax);  // 00063BAC mov [esi], eax
    c.edx = R32(c.esi + 0x4u);  // 00063BAE mov edx, [esi+0x04]
    c.ecx = R32(c.esi + 0x8u);  // 00063BB1 mov ecx, [esi+0x08]
    c.eax = c.eax - c.edx;  // 00063BB4 sub eax, edx
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_00063B92;  // 00063BB8 jl 0x00063B92
loc_00063BBA:
    c.edi = R32(c.esi);  // 00063BBA mov edi, [esi]
    c.edx = R32(c.esi + 0x4u);  // 00063BBC mov edx, [esi+0x04]
    c.eax = R32(c.esi + 0x8u);  // 00063BBF mov eax, [esi+0x08]
    c.ecx = c.edi;  // 00063BC2 mov ecx, edi
    c.ecx = c.ecx - c.edx;  // 00063BC4 sub ecx, edx
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_00063BF5;  // 00063BC8 jnl 0x00063BF5
    // 00063BCA lea ebx, [ebx] (filler)
loc_00063BD0:
    c.edx = R32(c.esi);  // 00063BD0 mov edx, [esi]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx)))));  // 00063BD2 movsx eax, byte ptr [edx]
    Push(c, c.eax);  // 00063BD5 push eax
    CallAt(c, 0x001EEFA0, 0x00063BDB);  // 00063BD6 call 0x001EEFA0
    c.esp = c.esp + 0x4u;  // 00063BDB add esp, 0x04
    if (c.eax != 0) goto loc_00063BF5;  // 00063BE0 jnz 0x00063BF5
    c.eax = R32(c.esi);  // 00063BE2 mov eax, [esi]
    c.eax = c.eax + 1u;  // 00063BE4 inc eax
    W32(c.esi, c.eax);  // 00063BE5 mov [esi], eax
    c.edx = R32(c.esi + 0x4u);  // 00063BE7 mov edx, [esi+0x04]
    c.ecx = c.eax;  // 00063BEA mov ecx, eax
    c.eax = R32(c.esi + 0x8u);  // 00063BEC mov eax, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 00063BEF sub ecx, edx
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_00063BD0;  // 00063BF3 jl 0x00063BD0
loc_00063BF5:
    c.esi = R32(c.esi);  // 00063BF5 mov esi, [esi]
    c.eax = R32(c.esp + 0x10u);  // 00063BF7 mov eax, [esp+0x10]
    c.eax = c.eax - 1u;  // 00063BFB dec eax
    c.esi = c.esi - c.edi;  // 00063BFC sub esi, edi
    if (int32_t(c.esi) >= int32_t(c.eax)) c.esi = c.eax;  // 00063C00 cmovnl esi, eax
    Push(c, c.esi);  // 00063C03 push esi
    Push(c, c.edi);  // 00063C04 push edi
    c.edi = R32(c.esp + 0x14u);  // 00063C05 mov edi, [esp+0x14]
    Push(c, c.edi);  // 00063C09 push edi
    CallAt(c, 0x001EED80, 0x00063C0F);  // 00063C0A call 0x001EED80
    c.esp = c.esp + 0xCu;  // 00063C0F add esp, 0x0C
    W8(c.esi + c.edi * 1, uint8_t(0x0u));  // 00063C12 mov byte ptr [esi+edi*1], 0x00
    c.edi = Pop(c);  // 00063C16 pop edi
    c.eax = c.esi;  // 00063C17 mov eax, esi
    c.esi = Pop(c);  // 00063C19 pop esi
    return Ret(c, 0x8);  // 00063C1A ret 0x08
}

// nglSkipList_RandomLevel (00064040)
// a skip list's random level (its random bits at `bits`, the pairs left in them at `left`): one level more for each
// pair of zero bits taken from the bottom, new bits (rand 0x1efcc0, 7 pairs) when they run out; at most 15
void nglSkipList_RandomLevel(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00064040 push ebx
    Push(c, c.esi);  // 00064041 push esi
    c.esi = c.ecx;  // 00064042 mov esi, ecx
    c.ebx = 0u;  // 00064044 xor ebx, ebx
    Push(c, c.edi);  // 00064046 push edi
loc_00064047:
    c.eax = R32(c.esi);  // 00064047 mov eax, [esi]
    c.edi = c.eax;  // 00064049 mov edi, eax
    c.edi = c.edi & 0x3u;  // 0006404B and edi, 0x03
    if (c.edi == 0) {  // 0006404E jnz 0x00064051
        c.ebx = c.ebx + 1u;  // 00064050 inc ebx
    }
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00064051 sar eax, 0x02
    W32(c.esi, c.eax);  // 00064054 mov [esi], eax
    W32(c.esi + 0x4u, R32(c.esi + 0x4u) - 1u);  // 00064056 dec [esi+0x04]
    if (R32(c.esi + 0x4u) == 0) {  // 00064059 jnz 0x00064069
        CallAt(c, 0x001EFCC0, 0x00064060);  // 0006405B call 0x001EFCC0
        W32(c.esi, c.eax);  // 00064060 mov [esi], eax
        W32(c.esi + 0x4u, 0x7u);  // 00064062 mov dword ptr [esi+0x04], 0x07
    }
    if (c.edi == 0) goto loc_00064047;  // 0006406B jz 0x00064047
    ua = c.ebx; ub = 0xFu;
    c.edi = Pop(c);  // 00064070 pop edi
    c.eax = 0xFu;  // 00064071 mov eax, 0x0F
    if (int32_t(ua) <= int32_t(ub)) {  // 00064076 jnle 0x0006407A
        c.eax = c.ebx;  // 00064078 mov eax, ebx
    }
    c.esi = Pop(c);  // 0006407A pop esi
    c.ebx = Pop(c);  // 0006407B pop ebx
    return Ret(c);  // 0006407C ret
}

// nglIsPAL50 (00064560)
// whether the video mode (0x009028bc) is PAL 50 Hz (1)
void nglIsPAL50(X86Context& c) {
    c.eax = R32(0x9028BCu);  // 00064560 mov eax, [0x009028BC]
    SetLow8(c.eax, (c.eax & 0xFF) - 1u);  // 00064565 dec al
    SetLow8(c.eax, 0u - (c.eax & 0xFF));  // 00064567 neg al
    c.eax = (c.eax & 0xFF) != 0 ? 0xFFFFFFFFu : 0u;  // 00064569 sbb eax, eax
    c.eax = c.eax + 1u;  // 0006456B inc eax
    return Ret(c);  // 0006456C ret
}

// nglSetVBlankMode (000645C0)
// the vblank mode (0 .. 4): the interval (0x008a2cb0: 0, 1, 2, 1, 2) and whether to wait for it (0x00902878: 0, 0,
// 0, 1, 1); any other mode is ignored
void nglSetVBlankMode(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000645C0 mov eax, [esp+0x04]
    if (c.eax > 0x4u) goto loc_0006462B;  // 000645C7 jnbe 0x0006462B
    switch (R32(c.eax * 4 + 0x6462Cu)) {  // 000645C9 jmp [eax*4+0x6462C]
    case 0x645D0u: goto loc_000645D0;
    case 0x645DDu: goto loc_000645DD;
    case 0x645F2u: goto loc_000645F2;
    case 0x64607u: goto loc_00064607;
    case 0x64617u: goto loc_00064617;
    default: return Jump(c, R32(c.eax * 4 + 0x6462Cu));
    }
loc_000645D0:
    c.eax = 0u;  // 000645D0 xor eax, eax
    W32(0x8A2CB0u, c.eax);  // 000645D2 mov [0x008A2CB0], eax
    W32(0x902878u, c.eax);  // 000645D7 mov [0x00902878], eax
    return Ret(c);  // 000645DC ret
loc_000645DD:
    W32(0x8A2CB0u, 0x1u);  // 000645DD mov dword ptr [0x008A2CB0], 0x01
    W32(0x902878u, 0x0u);  // 000645E7 mov dword ptr [0x00902878], 0x00
    return Ret(c);  // 000645F1 ret
loc_000645F2:
    W32(0x902878u, 0x0u);  // 000645F2 mov dword ptr [0x00902878], 0x00
    W32(0x8A2CB0u, 0x2u);  // 000645FC mov dword ptr [0x008A2CB0], 0x02
    return Ret(c);  // 00064606 ret
loc_00064607:
    c.eax = 0x1u;  // 00064607 mov eax, 0x01
    W32(0x8A2CB0u, c.eax);  // 0006460C mov [0x008A2CB0], eax
    W32(0x902878u, c.eax);  // 00064611 mov [0x00902878], eax
    return Ret(c);  // 00064616 ret
loc_00064617:
    W32(0x902878u, 0x1u);  // 00064617 mov dword ptr [0x00902878], 0x01
    W32(0x8A2CB0u, 0x2u);  // 00064621 mov dword ptr [0x008A2CB0], 0x02
loc_0006462B:
    return Ret(c);  // 0006462B ret
}

// Func_00064640 (00064640)
// the screen's size (640 x 480), and an output wait that is always done (1)
void Func_00064640(X86Context& c) {
    c.eax = 0x280u;  // 00064640 mov eax, 0x280
    return Ret(c);  // 00064645 ret
}

// Func_00064650 (00064650)
void Func_00064650(X86Context& c) {
    c.eax = 0x1E0u;  // 00064650 mov eax, 0x1E0
    return Ret(c);  // 00064655 ret
}

// nglResetDeviceBindings (00064660)
// the device's bindings reset: the three bound values cleared, then the device's stream (0x3e75e0, (0, 0, 0)), the
// renderer's state (0x6a6c0) and the device's pixel shader (0x3e6200) reset; the state counter +2. eax the last
// call's
void nglResetDeviceBindings(X86Context& c) {
    c.eax = 0u;  // 00064660 xor eax, eax
    Push(c, c.eax);  // 00064662 push eax
    Push(c, c.eax);  // 00064663 push eax
    Push(c, c.eax);  // 00064664 push eax
    W32(0x903C88u, c.eax);  // 00064665 mov [0x00903C88], eax
    W32(0x903C8Cu, c.eax);  // 0006466A mov [0x00903C8C], eax
    W32(0x903C90u, c.eax);  // 0006466F mov [0x00903C90], eax
    CallAt(c, 0x003E75E0, 0x00064679);  // 00064674 call 0x003E75E0
    CallAt(c, 0x0006A6C0, 0x0006467E);  // 00064679 call 0x0006A6C0
    CallAt(c, 0x003E6200, 0x00064683);  // 0006467E call 0x003E6200
    W32(0x9028E0u, R32(0x9028E0u) + 0x2u);  // 00064683 add dword ptr [0x009028E0], 0x02
    return Ret(c);  // 0006468A ret
}

// nglVideoMode_Init (00065380)
// a video mode filled in from its 14 arguments: words a0 a1 at +0 and +4, bytes a2 a3 a4 at +8 .. +0xa and 0 at +0xb,
// words a5 .. a13 at +0xc .. +0x2c, 0 at +0x30 and 1.0 (0x0083eb20) at +0x34 and +0x38
void nglVideoMode_Init(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00065380 mov edx, [esp+0x04]
    c.eax = c.ecx;  // 00065384 mov eax, ecx
    c.ecx = 0u;  // 00065386 xor ecx, ecx
    W32(c.eax + 0xCu, c.ecx);  // 00065388 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ecx);  // 0006538B mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.ecx);  // 0006538E mov [eax+0x14], ecx
    W32(c.eax + 0x18u, c.ecx);  // 00065391 mov [eax+0x18], ecx
    W32(c.eax + 0x1Cu, c.ecx);  // 00065394 mov [eax+0x1C], ecx
    W32(c.eax + 0x20u, c.ecx);  // 00065397 mov [eax+0x20], ecx
    W32(c.eax + 0x24u, c.ecx);  // 0006539A mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.ecx);  // 0006539D mov [eax+0x28], ecx
    W32(c.eax, c.edx);  // 000653A0 mov [eax], edx
    c.edx = R32(c.esp + 0x8u);  // 000653A2 mov edx, [esp+0x08]
    W32(c.eax + 0x4u, c.edx);  // 000653A6 mov [eax+0x04], edx
    SetLow8(c.edx, uint32_t(R8(c.esp + 0xCu)));  // 000653A9 mov dl, byte ptr [esp+0x0C]
    W8(c.eax + 0x8u, uint8_t((c.edx & 0xFF)));  // 000653AD mov byte ptr [eax+0x08], dl
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x10u)));  // 000653B0 mov dl, byte ptr [esp+0x10]
    W8(c.eax + 0x9u, uint8_t((c.edx & 0xFF)));  // 000653B4 mov byte ptr [eax+0x09], dl
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x14u)));  // 000653B7 mov dl, byte ptr [esp+0x14]
    W8(c.eax + 0xAu, uint8_t((c.edx & 0xFF)));  // 000653BB mov byte ptr [eax+0x0A], dl
    c.edx = R32(c.esp + 0x18u);  // 000653BE mov edx, [esp+0x18]
    LoadSS(c, 0, R32(0x83EB20u));  // 000653C2 movss xmm0, dword ptr [0x0083EB20]
    W8(c.eax + 0xBu, uint8_t((c.ecx & 0xFF)));  // 000653CA mov byte ptr [eax+0x0B], cl
    W32(c.eax + 0xCu, c.edx);  // 000653CD mov [eax+0x0C], edx
    c.edx = R32(c.esp + 0x1Cu);  // 000653D0 mov edx, [esp+0x1C]
    W32(c.eax + 0x10u, c.edx);  // 000653D4 mov [eax+0x10], edx
    c.edx = R32(c.esp + 0x20u);  // 000653D7 mov edx, [esp+0x20]
    W32(c.eax + 0x14u, c.edx);  // 000653DB mov [eax+0x14], edx
    c.edx = R32(c.esp + 0x24u);  // 000653DE mov edx, [esp+0x24]
    W32(c.eax + 0x18u, c.edx);  // 000653E2 mov [eax+0x18], edx
    c.edx = R32(c.esp + 0x28u);  // 000653E5 mov edx, [esp+0x28]
    W32(c.eax + 0x1Cu, c.edx);  // 000653E9 mov [eax+0x1C], edx
    c.edx = R32(c.esp + 0x2Cu);  // 000653EC mov edx, [esp+0x2C]
    W32(c.eax + 0x20u, c.edx);  // 000653F0 mov [eax+0x20], edx
    c.edx = R32(c.esp + 0x30u);  // 000653F3 mov edx, [esp+0x30]
    W32(c.eax + 0x24u, c.edx);  // 000653F7 mov [eax+0x24], edx
    c.edx = R32(c.esp + 0x34u);  // 000653FA mov edx, [esp+0x34]
    W32(c.eax + 0x28u, c.edx);  // 000653FE mov [eax+0x28], edx
    c.edx = R32(c.esp + 0x38u);  // 00065401 mov edx, [esp+0x38]
    W32(c.eax + 0x2Cu, c.edx);  // 00065405 mov [eax+0x2C], edx
    W8(c.eax + 0x30u, uint8_t((c.ecx & 0xFF)));  // 00065408 mov byte ptr [eax+0x30], cl
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 0006540B movss [eax+0x34], xmm0
    W32(c.eax + 0x38u, c.xmm[0].u[0]);  // 00065410 movss [eax+0x38], xmm0
    return Ret(c, 0x38);  // 00065415 ret 0x38
}

// nglVideoMode_Copy (00065420)
// a video mode (0x3c bytes: words at +0, +4, +0xc .. +0x2c, +0x34, +0x38, bytes at +8 .. +0xb and +0x30) copied
// field by field
void nglVideoMode_Copy(X86Context& c) {
    c.eax = c.ecx;  // 00065420 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 00065422 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx);  // 00065426 mov edx, [ecx]
    W32(c.eax, c.edx);  // 00065428 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 0006542A mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0006542D mov [eax+0x04], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x8u)));  // 00065430 mov dl, byte ptr [ecx+0x08]
    W8(c.eax + 0x8u, uint8_t((c.edx & 0xFF)));  // 00065433 mov byte ptr [eax+0x08], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x9u)));  // 00065436 mov dl, byte ptr [ecx+0x09]
    W8(c.eax + 0x9u, uint8_t((c.edx & 0xFF)));  // 00065439 mov byte ptr [eax+0x09], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0xAu)));  // 0006543C mov dl, byte ptr [ecx+0x0A]
    W8(c.eax + 0xAu, uint8_t((c.edx & 0xFF)));  // 0006543F mov byte ptr [eax+0x0A], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0xBu)));  // 00065442 mov dl, byte ptr [ecx+0x0B]
    W8(c.eax + 0xBu, uint8_t((c.edx & 0xFF)));  // 00065445 mov byte ptr [eax+0x0B], dl
    c.edx = R32(c.ecx + 0xCu);  // 00065448 mov edx, [ecx+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 0006544B mov [eax+0x0C], edx
    c.edx = R32(c.ecx + 0x10u);  // 0006544E mov edx, [ecx+0x10]
    W32(c.eax + 0x10u, c.edx);  // 00065451 mov [eax+0x10], edx
    c.edx = R32(c.ecx + 0x14u);  // 00065454 mov edx, [ecx+0x14]
    W32(c.eax + 0x14u, c.edx);  // 00065457 mov [eax+0x14], edx
    c.edx = R32(c.ecx + 0x18u);  // 0006545A mov edx, [ecx+0x18]
    W32(c.eax + 0x18u, c.edx);  // 0006545D mov [eax+0x18], edx
    c.edx = R32(c.ecx + 0x1Cu);  // 00065460 mov edx, [ecx+0x1C]
    W32(c.eax + 0x1Cu, c.edx);  // 00065463 mov [eax+0x1C], edx
    c.edx = R32(c.ecx + 0x20u);  // 00065466 mov edx, [ecx+0x20]
    W32(c.eax + 0x20u, c.edx);  // 00065469 mov [eax+0x20], edx
    c.edx = R32(c.ecx + 0x24u);  // 0006546C mov edx, [ecx+0x24]
    W32(c.eax + 0x24u, c.edx);  // 0006546F mov [eax+0x24], edx
    c.edx = R32(c.ecx + 0x28u);  // 00065472 mov edx, [ecx+0x28]
    W32(c.eax + 0x28u, c.edx);  // 00065475 mov [eax+0x28], edx
    c.edx = R32(c.ecx + 0x2Cu);  // 00065478 mov edx, [ecx+0x2C]
    W32(c.eax + 0x2Cu, c.edx);  // 0006547B mov [eax+0x2C], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x30u)));  // 0006547E mov dl, byte ptr [ecx+0x30]
    W8(c.eax + 0x30u, uint8_t((c.edx & 0xFF)));  // 00065481 mov byte ptr [eax+0x30], dl
    c.edx = R32(c.ecx + 0x34u);  // 00065484 mov edx, [ecx+0x34]
    W32(c.eax + 0x34u, c.edx);  // 00065487 mov [eax+0x34], edx
    c.ecx = R32(c.ecx + 0x38u);  // 0006548A mov ecx, [ecx+0x38]
    W32(c.eax + 0x38u, c.ecx);  // 0006548D mov [eax+0x38], ecx
    return Ret(c, 0x4);  // 00065490 ret 0x04
}

// nglFontParseKeyInt (000654E0)
// nglFontParseKeyInt: the text (*cursor, edx) searched for the key (eax); found, the cursor moved past it and the
// number after it read by strtol (the cursor its end, in the given base); eax 0 when the key is not there
void nglFontParseKeyInt(X86Context& c) {
    Push(c, c.ebx);  // 000654E0 push ebx
    Push(c, c.esi);  // 000654E1 push esi
    Push(c, c.edi);  // 000654E2 push edi
    c.ebx = c.eax;  // 000654E3 mov ebx, eax
    c.esi = c.eax + 0x1u;  // 000654E5 lea esi, [eax+0x01]
loc_000654E8:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 000654E8 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 000654EA inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_000654E8;  // 000654ED jnz 0x000654E8
    c.eax = c.eax - c.esi;  // 000654EF sub eax, esi
    c.edi = c.eax;  // 000654F1 mov edi, eax
    c.eax = R32(c.edx);  // 000654F3 mov eax, [edx]
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00065527;  // 000654F8 jz 0x00065527
    // 000654FA lea ebx, [ebx] (filler)
loc_00065500:
    c.eax = 0u;  // 00065500 xor eax, eax
    if (int32_t(c.edi) == 0) goto loc_00065519;  // 00065504 jbe 0x00065519
    c.esi = R32(c.edx);  // 00065506 mov esi, [edx]
loc_00065508:
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1)));  // 00065508 mov cl, byte ptr [esi+eax*1]
    if ((c.ecx & 0xFF) == 0) goto loc_00065519;  // 0006550D jz 0x00065519
    if ((c.ecx & 0xFF) != uint32_t(R8(c.eax + c.ebx * 1))) goto loc_00065519;  // 00065512 jnz 0x00065519
    c.eax = c.eax + 1u;  // 00065514 inc eax
    if (c.eax < c.edi) goto loc_00065508;  // 00065517 jb 0x00065508
loc_00065519:
    if (c.eax == c.edi) goto loc_0006552D;  // 0006551B jz 0x0006552D
    c.ecx = R32(c.edx);  // 0006551D mov ecx, [edx]
    c.ecx = c.ecx + 1u;  // 0006551F inc ecx
    W32(c.edx, c.ecx);  // 00065520 mov [edx], ecx
    if (uint32_t(R8(c.ecx)) != 0x0u) goto loc_00065500;  // 00065525 jnz 0x00065500
loc_00065527:
    c.edi = Pop(c);  // 00065527 pop edi
    c.esi = Pop(c);  // 00065528 pop esi
    c.eax = 0u;  // 00065529 xor eax, eax
    c.ebx = Pop(c);  // 0006552B pop ebx
    return Ret(c);  // 0006552C ret
loc_0006552D:
    c.ebx = R32(c.edx);  // 0006552D mov ebx, [edx]
    c.ecx = R32(c.esp + 0x10u);  // 0006552F mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00065533 push ecx
    c.ebx = c.ebx + c.edi;  // 00065534 add ebx, edi
    c.eax = c.ebx;  // 00065536 mov eax, ebx
    Push(c, c.edx);  // 00065538 push edx
    Push(c, c.eax);  // 00065539 push eax
    W32(c.edx, c.ebx);  // 0006553A mov [edx], ebx
    CallAt(c, 0x001F0ECF, 0x00065541);  // 0006553C call 0x001F0ECF
    c.esp = c.esp + 0xCu;  // 00065541 add esp, 0x0C
    c.edi = Pop(c);  // 00065544 pop edi
    c.esi = Pop(c);  // 00065545 pop esi
    c.ebx = Pop(c);  // 00065546 pop ebx
    return Ret(c);  // 00065547 ret
}

// nglStateCache_Set (00076050)
// a render state the state cache (thiscall, ecx) keeps at +off (a byte or a word): when the new value differs it is
// put in the push buffer (D3DDevice_SetRenderState_Simple 0x3e89f0: ecx the state's push buffer method, edx the
// value) and kept. Returns whether it changed; `eax` the eax the push leaves
void nglStateCache_Set(X86Context& c) {
    Push(c, c.esi);  // 00076050 push esi
    c.esi = R32(c.esp + 0x8u);  // 00076051 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00076055 push edi
    c.edi = c.ecx;  // 00076056 mov edi, ecx
    if (R32(c.edi + 0x6Cu) != c.esi) {  // 0007605B jz 0x00076072
        c.edx = c.esi;  // 0007605D mov edx, esi
        c.ecx = 0x4034Cu;  // 0007605F mov ecx, 0x4034C
        CallAt(c, 0x003E89F0, 0x00076069);  // 00076064 call 0x003E89F0
        W32(0x3F8454u, c.esi);  // 00076069 mov [0x003F8454], esi
        W32(c.edi + 0x6Cu, c.esi);  // 0007606F mov [edi+0x6C], esi
    }
    c.edi = Pop(c);  // 00076072 pop edi
    c.esi = Pop(c);  // 00076073 pop esi
    return Ret(c, 0x4);  // 00076074 ret 0x04
}

// nglSetPixelShaderProgramCached (000760A0)
// a shader's pixel shader program (its first word) set on the device (D3DDevice_SetPixelShader 0x3e77e0, stdcall)
// unless it is the one set last (0x00903c10). Returns the program
void nglSetPixelShaderProgramCached(X86Context& c) {
    c.ecx = R32(0x903C10u);  // 000760A0 mov ecx, [0x00903C10]
    Push(c, c.esi);  // 000760A6 push esi
    c.esi = R32(c.esp + 0x8u);  // 000760A7 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 000760AB mov eax, [esi]
    if (c.eax != c.ecx) {  // 000760AF jz 0x000760BE
        Push(c, c.eax);  // 000760B1 push eax
        CallAt(c, 0x003E77E0, 0x000760B7);  // 000760B2 call 0x003E77E0
        c.eax = R32(c.esi);  // 000760B7 mov eax, [esi]
        W32(0x903C10u, c.eax);  // 000760B9 mov [0x00903C10], eax
    }
    c.esi = Pop(c);  // 000760BE pop esi
    return Ret(c);  // 000760BF ret
}

// nglSetVertexShaderCached (000760C0)
// a shader's vertex shader (+0) and its declaration (+4) set on the device (0x3e6ea0 and 0x3e6f40, stdcall) unless
// both are the ones set last (0x00903c08, 0x00903c0c); the declaration is set again (as 0) when it is the same.
// Returns the vertex shader; `same` whether nothing was set
void nglSetVertexShaderCached(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x903C08u);  // 000760C0 mov ecx, [0x00903C08]
    Push(c, c.esi);  // 000760C6 push esi
    c.esi = R32(c.esp + 0x8u);  // 000760C7 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 000760CB mov eax, [esi]
    if (c.eax == c.ecx) {  // 000760CF jnz 0x000760DC
        c.ecx = R32(c.esi + 0x4u);  // 000760D1 mov ecx, [esi+0x04]
        if (c.ecx == R32(0x903C0Cu)) goto loc_00076117;  // 000760DA jz 0x00076117
    }
    Push(c, 0x0u);  // 000760DC push 0x00
    Push(c, c.eax);  // 000760DE push eax
    CallAt(c, 0x003E6EA0, 0x000760E4);  // 000760DF call 0x003E6EA0
    c.eax = R32(c.esi + 0x4u);  // 000760E4 mov eax, [esi+0x04]
    ua = c.eax; ub = R32(0x903C0Cu);
    Push(c, 0x0u);  // 000760ED push 0x00
    if (ua == ub) {  // 000760EF jnz 0x00076101
        Push(c, 0x0u);  // 000760F1 push 0x00
        CallAt(c, 0x003E6F40, 0x000760F8);  // 000760F3 call 0x003E6F40
        c.eax = R32(c.esi);  // 000760F8 mov eax, [esi]
        W32(0x903C08u, c.eax);  // 000760FA mov [0x00903C08], eax
        c.esi = Pop(c);  // 000760FF pop esi
        return Ret(c);  // 00076100 ret
    }
    Push(c, c.eax);  // 00076101 push eax
    CallAt(c, 0x003E6F40, 0x00076107);  // 00076102 call 0x003E6F40
    c.edx = R32(c.esi + 0x4u);  // 00076107 mov edx, [esi+0x04]
    W32(0x903C0Cu, c.edx);  // 0007610A mov [0x00903C0C], edx
    c.eax = R32(c.esi);  // 00076110 mov eax, [esi]
    W32(0x903C08u, c.eax);  // 00076112 mov [0x00903C08], eax
loc_00076117:
    c.esi = Pop(c);  // 00076117 pop esi
    return Ret(c);  // 00076118 ret
}

// nglVertexShader_Init (000761F0)
// eax the shader, ecx the program, edx the declaration
void nglVertexShader_Init(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000761F0 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0xCu);  // 000761F4 mov ecx, [esp+0x0C]
    c.edx = R32(c.esp + 0x8u);  // 000761F8 mov edx, [esp+0x08]
    W32(c.eax, c.ecx);  // 000761FC mov [eax], ecx
    W32(c.eax + 0x4u, c.edx);  // 000761FE mov [eax+0x04], edx
    return Ret(c);  // 00076201 ret
}

// nglPixelShader_Init (00076210)
// a shader's program: a pixel shader is its program; a vertex shader its program and its declaration
void nglPixelShader_Init(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00076210 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 00076214 mov ecx, [esp+0x04]
    W32(c.ecx, c.eax);  // 00076218 mov [ecx], eax
    return Ret(c);  // 0007621A ret
}

// nglInitShaderConstantTable (00076360)
// the shader constant table (0x00903c9c ..): each entry the address or the first word of one of the game's shader
// constant blocks (0x008a3xxx ..), a few 0
void nglInitShaderConstantTable(X86Context& c) {
    c.eax = R32(0x8A362Cu);  // 00076360 mov eax, [0x008A362C]
    c.ecx = R32(0x8A36ACu);  // 00076365 mov ecx, [0x008A36AC]
    c.edx = R32(0x8A3664u);  // 0007636B mov edx, [0x008A3664]
    W32(0x903C9Cu, c.eax);  // 00076371 mov [0x00903C9C], eax
    c.eax = 0x8A33A0u;  // 00076376 mov eax, 0x8A33A0
    W32(0x903CD4u, c.eax);  // 0007637B mov [0x00903CD4], eax
    W32(0x903CACu, c.eax);  // 00076380 mov [0x00903CAC], eax
    c.eax = R32(0x8A3714u);  // 00076385 mov eax, [0x008A3714]
    W32(0x903CD0u, c.ecx);  // 0007638A mov [0x00903CD0], ecx
    c.ecx = R32(0x8A3C14u);  // 00076390 mov ecx, [0x008A3C14]
    W32(0x903CA8u, c.edx);  // 00076396 mov [0x00903CA8], edx
    c.edx = R32(0x8A3C18u);  // 0007639C mov edx, [0x008A3C18]
    W32(0x903CBCu, c.eax);  // 000763A2 mov [0x00903CBC], eax
    c.eax = 0u;  // 000763A7 xor eax, eax
    W32(0x903CE8u, c.ecx);  // 000763A9 mov [0x00903CE8], ecx
    c.ecx = R32(0x8A3C1Cu);  // 000763AF mov ecx, [0x008A3C1C]
    W32(0x903CECu, c.eax);  // 000763B5 mov [0x00903CEC], eax
    W32(0x903CF0u, c.edx);  // 000763BA mov [0x00903CF0], edx
    c.edx = R32(0x8A3C20u);  // 000763C0 mov edx, [0x008A3C20]
    W32(0x903CF4u, c.eax);  // 000763C6 mov [0x00903CF4], eax
    W32(0x903CFCu, c.eax);  // 000763CB mov [0x00903CFC], eax
    W32(0x903D04u, c.eax);  // 000763D0 mov [0x00903D04], eax
    c.eax = R32(0x8A3D18u);  // 000763D5 mov eax, [0x008A3D18]
    W32(0x903CF8u, c.ecx);  // 000763DA mov [0x00903CF8], ecx
    c.ecx = R32(0x8A3E10u);  // 000763E0 mov ecx, [0x008A3E10]
    W32(0x903D00u, c.edx);  // 000763E6 mov [0x00903D00], edx
    c.edx = R32(0x8A3F08u);  // 000763EC mov edx, [0x008A3F08]
    W32(0x903CC4u, c.eax);  // 000763F2 mov [0x00903CC4], eax
    c.eax = R32(0x8A45B8u);  // 000763F7 mov eax, [0x008A45B8]
    W32(0x903CB4u, c.ecx);  // 000763FC mov [0x00903CB4], ecx
    c.ecx = R32(0x8A45BCu);  // 00076402 mov ecx, [0x008A45BC]
    W32(0x903D08u, c.edx);  // 00076408 mov [0x00903D08], edx
    c.edx = R32(0x8A45C0u);  // 0007640E mov edx, [0x008A45C0]
    W32(0x903CD8u, c.eax);  // 00076414 mov [0x00903CD8], eax
    c.eax = R32(0x8A45C4u);  // 00076419 mov eax, [0x008A45C4]
    W32(0x903CDCu, c.ecx);  // 0007641E mov [0x00903CDC], ecx
    c.ecx = R32(0x8A4000u);  // 00076424 mov ecx, [0x008A4000]
    W32(0x903CE0u, c.edx);  // 0007642A mov [0x00903CE0], edx
    c.edx = R32(0x8A40F8u);  // 00076430 mov edx, [0x008A40F8]
    W32(0x903CE4u, c.eax);  // 00076436 mov [0x00903CE4], eax
    c.eax = R32(0x8A41F0u);  // 0007643B mov eax, [0x008A41F0]
    W32(0x903CA0u, 0x8A32A0u);  // 00076440 mov dword ptr [0x00903CA0], 0x8A32A0
    W32(0x903CC0u, 0x8A31A0u);  // 0007644A mov dword ptr [0x00903CC0], 0x8A31A0
    W32(0x903CB0u, c.ecx);  // 00076454 mov [0x00903CB0], ecx
    W32(0x903CB8u, c.edx);  // 0007645A mov [0x00903CB8], edx
    W32(0x903CA4u, c.eax);  // 00076460 mov [0x00903CA4], eax
    return Ret(c);  // 00076465 ret
}

// ArenaAllocWrapper (00077B30)
// the arenas' allocations (size, align; cdecl): the scene arena 0x009025a8, the GPU frame arena 0x00903c50, the
// scratch frame arena 0x00903c34. eax the address, ecx the size, edx the arena's new next
void ArenaAllocWrapper(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00077B30 mov ecx, [esp+0x08]
    c.eax = R32(0x903C34u);  // 00077B34 mov eax, [0x00903C34]
    c.eax = c.eax + c.ecx * 1 - 0x1u;  // 00077B39 lea eax, [eax+ecx*1-0x01]
    c.ecx = c.ecx - 1u;  // 00077B3D dec ecx
    c.ecx = ~c.ecx;  // 00077B3E not ecx
    c.eax = c.eax & c.ecx;  // 00077B40 and eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 00077B42 mov ecx, [esp+0x04]
    c.edx = c.eax + c.ecx * 1;  // 00077B46 lea edx, [eax+ecx*1]
    W32(0x903C34u, c.edx);  // 00077B49 mov [0x00903C34], edx
    return Ret(c);  // 00077B4F ret
}

// Func_000794A0 (000794A0)
void Func_000794A0(X86Context& c) {
    return Ret(c);  // 000794A0 ret
}

// nglIndexBuffer_Init (0007A3C0)
// an index buffer (its memory at +0): set, cleared, and locked at a byte offset (the address of that index)
void nglIndexBuffer_Init(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007A3C0 mov eax, [esp+0x04]
    W32(c.ecx, c.eax);  // 0007A3C4 mov [ecx], eax
    SetLow8(c.eax, 0x1u);  // 0007A3C6 mov al, 0x01
    return Ret(c, 0x8);  // 0007A3C8 ret 0x08
}

// nglIndexBuffer_Lock (0007A400)
void nglIndexBuffer_Lock(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0007A400 mov eax, [esp+0x04]
    c.edx = R32(c.ecx);  // 0007A404 mov edx, [ecx]
    c.eax = c.eax >> 1u;  // 0007A406 shr eax, 0x01
    c.eax = c.eax + c.edx;  // 0007A408 add eax, edx
    return Ret(c, 0x8);  // 0007A40A ret 0x08
}

// Func_0007A410 (0007A410)
void Func_0007A410(X86Context& c) {
    return Ret(c);  // 0007A410 ret
}

// nglIndexBuffer_Write (0007A420)
// `size` bytes copied into an index buffer (its memory at +0) at byte offset `offset` / 2, words first, then the
// last bytes (forward, as rep movsd and rep movsb)
void nglIndexBuffer_Write(X86Context& c) {
    Push(c, c.esi);  // 0007A420 push esi
    c.esi = R32(c.esp + 0x8u);  // 0007A421 mov esi, [esp+0x08]
    c.eax = c.ecx;  // 0007A425 mov eax, ecx
    c.edx = R32(c.eax);  // 0007A427 mov edx, [eax]
    c.ecx = R32(c.esp + 0xCu);  // 0007A429 mov ecx, [esp+0x0C]
    Push(c, c.edi);  // 0007A42D push edi
    c.edi = R32(c.esp + 0x14u);  // 0007A42E mov edi, [esp+0x14]
    c.eax = c.ecx;  // 0007A432 mov eax, ecx
    c.edi = c.edi >> 1u;  // 0007A434 shr edi, 0x01
    c.ecx = c.ecx >> 2u;  // 0007A436 shr ecx, 0x02
    c.edi = c.edi + c.edx;  // 0007A439 add edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 0007A43B rep movsd
    c.ecx = c.eax;  // 0007A43D mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 0007A43F and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 0007A442 rep movsb
    c.edi = Pop(c);  // 0007A444 pop edi
    c.esi = Pop(c);  // 0007A445 pop esi
    return Ret(c, 0xC);  // 0007A446 ret 0x0C
}

// nglRelocateMeshSection (0007A450)
// a mesh section's pointers moved from one base to another (each field not 0 gets new - old added: +0xc, +0x44,
// +0x30, +0x38, +4, +0x5c, and the word +0x5c points at). Returns the delta
void nglRelocateMeshSection(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0007A450 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0007A454 mov ecx, [esp+0x04]
    c.ecx = c.ecx - c.eax;  // 0007A458 sub ecx, eax
    c.eax = R32(c.esp + 0xCu);  // 0007A45A mov eax, [esp+0x0C]
    c.edx = R32(c.eax + 0xCu);  // 0007A45E mov edx, [eax+0x0C]
    if (c.edx != 0) {  // 0007A463 jz 0x0007A46A
        c.edx = c.edx + c.ecx;  // 0007A465 add edx, ecx
        W32(c.eax + 0xCu, c.edx);  // 0007A467 mov [eax+0x0C], edx
    }
    c.edx = R32(c.eax + 0x44u);  // 0007A46A mov edx, [eax+0x44]
    if (c.edx != 0) {  // 0007A46F jz 0x0007A476
        c.edx = c.edx + c.ecx;  // 0007A471 add edx, ecx
        W32(c.eax + 0x44u, c.edx);  // 0007A473 mov [eax+0x44], edx
    }
    c.edx = R32(c.eax + 0x30u);  // 0007A476 mov edx, [eax+0x30]
    if (c.edx != 0) {  // 0007A47B jz 0x0007A482
        c.edx = c.edx + c.ecx;  // 0007A47D add edx, ecx
        W32(c.eax + 0x30u, c.edx);  // 0007A47F mov [eax+0x30], edx
    }
    c.edx = R32(c.eax + 0x38u);  // 0007A482 mov edx, [eax+0x38]
    if (c.edx != 0) {  // 0007A487 jz 0x0007A48E
        c.edx = c.edx + c.ecx;  // 0007A489 add edx, ecx
        W32(c.eax + 0x38u, c.edx);  // 0007A48B mov [eax+0x38], edx
    }
    c.edx = R32(c.eax + 0x4u);  // 0007A48E mov edx, [eax+0x04]
    if (c.edx != 0) {  // 0007A493 jz 0x0007A49A
        c.edx = c.edx + c.ecx;  // 0007A495 add edx, ecx
        W32(c.eax + 0x4u, c.edx);  // 0007A497 mov [eax+0x04], edx
    }
    c.edx = R32(c.eax + 0x5Cu);  // 0007A49A mov edx, [eax+0x5C]
    if (c.edx != 0) {  // 0007A49F jz 0x0007A4A6
        c.edx = c.edx + c.ecx;  // 0007A4A1 add edx, ecx
        W32(c.eax + 0x5Cu, c.edx);  // 0007A4A3 mov [eax+0x5C], edx
    }
    c.eax = R32(c.eax + 0x5Cu);  // 0007A4A6 mov eax, [eax+0x5C]
    if (c.eax == 0) goto loc_0007A4B7;  // 0007A4AB jz 0x0007A4B7
    c.edx = R32(c.eax);  // 0007A4AD mov edx, [eax]
    if (c.edx == 0) goto loc_0007A4B7;  // 0007A4B1 jz 0x0007A4B7
    c.edx = c.edx + c.ecx;  // 0007A4B3 add edx, ecx
    W32(c.eax, c.edx);  // 0007A4B5 mov [eax], edx
loc_0007A4B7:
    return Ret(c);  // 0007A4B7 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000495D0) { decomp::exact::nglNode_CalcWorldMatrix(ctx); }
DECOMP_FUNC(0007A3F0) { decomp::exact::nglIndexBuffer_Clear(ctx); }
DECOMP_FUNC(0007AF30) { decomp::exact::Manager_DeletingDtor(ctx); }
DECOMP_FUNC(0007B1A0) { decomp::exact::Func_0007B1A0(ctx); }
DECOMP_FUNC(0007B1B0) { decomp::exact::nglPaletteSetEntry(ctx); }
DECOMP_FUNC(0007BE10) { decomp::exact::Func_0007BE10(ctx); }
DECOMP_FUNC(000231F0) { decomp::exact::UintMap_Find(ctx); }
DECOMP_FUNC(0004EA50) { decomp::exact::nglMaterial_Relocate4(ctx); }
DECOMP_FUNC(00063520) { decomp::exact::nglAddRef(ctx); }
DECOMP_FUNC(00063530) { decomp::exact::nglFindTexture(ctx); }
DECOMP_FUNC(00063630) { decomp::exact::nglReleaseTexture(ctx); }
DECOMP_FUNC(00063B80) { decomp::exact::nglTextCursor_NextToken(ctx); }
DECOMP_FUNC(00064040) { decomp::exact::nglSkipList_RandomLevel(ctx); }
DECOMP_FUNC(00064560) { decomp::exact::nglIsPAL50(ctx); }
DECOMP_FUNC(000645C0) { decomp::exact::nglSetVBlankMode(ctx); }
DECOMP_FUNC(00064640) { decomp::exact::Func_00064640(ctx); }
DECOMP_FUNC(00064650) { decomp::exact::Func_00064650(ctx); }
DECOMP_FUNC(00064660) { decomp::exact::nglResetDeviceBindings(ctx); }
DECOMP_FUNC(00065380) { decomp::exact::nglVideoMode_Init(ctx); }
DECOMP_FUNC(00065420) { decomp::exact::nglVideoMode_Copy(ctx); }
DECOMP_FUNC(000654E0) { decomp::exact::nglFontParseKeyInt(ctx); }
DECOMP_FUNC(00076050) { decomp::exact::nglStateCache_Set(ctx); }
DECOMP_FUNC(000760A0) { decomp::exact::nglSetPixelShaderProgramCached(ctx); }
DECOMP_FUNC(000760C0) { decomp::exact::nglSetVertexShaderCached(ctx); }
DECOMP_FUNC(000761F0) { decomp::exact::nglVertexShader_Init(ctx); }
DECOMP_FUNC(00076210) { decomp::exact::nglPixelShader_Init(ctx); }
DECOMP_FUNC(00076360) { decomp::exact::nglInitShaderConstantTable(ctx); }
DECOMP_FUNC(00077B30) { decomp::exact::ArenaAllocWrapper(ctx); }
DECOMP_FUNC(000794A0) { decomp::exact::Func_000794A0(ctx); }
DECOMP_FUNC(0007A3C0) { decomp::exact::nglIndexBuffer_Init(ctx); }
DECOMP_FUNC(0007A400) { decomp::exact::nglIndexBuffer_Lock(ctx); }
DECOMP_FUNC(0007A410) { decomp::exact::Func_0007A410(ctx); }
DECOMP_FUNC(0007A420) { decomp::exact::nglIndexBuffer_Write(ctx); }
DECOMP_FUNC(0007A450) { decomp::exact::nglRelocateMeshSection(ctx); }
