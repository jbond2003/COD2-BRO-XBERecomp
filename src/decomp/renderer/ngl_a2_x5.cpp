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

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// nglMeshBuilder_AddStrip (0001D280)
// nglMeshBuilder_AddStrip: a strip of count indices (first argument) from the builder's next vertex (its vertex
// count divided by the stride, second argument), appended by nglMeshBuilder_AddIndexRun (0x1D230, in anim_script.cpp
// as AnimScript_AppendIndices); after the first strip, joined to the last one by repeated indices (two, or three to
// keep the winding). The count's stack slot ends as the indices added; eax and ecx as the game leaves them
void nglMeshBuilder_AddStrip(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x902960u);  // 0001D280 mov eax, [0x00902960]
    c.edx = 0u;  // 0001D285 xor edx, edx
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)kernel::G<uint32_t>(ea); if (!d) x86_trap(c, 0x1D287, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x1D287, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0001D287 div [esp+0x08]
    c.ecx = R32(0x90296Cu);  // 0001D28B mov ecx, [0x0090296C]
    Push(c, c.ebx);  // 0001D291 push ebx
    Push(c, c.ebp);  // 0001D292 push ebp
    Push(c, c.esi);  // 0001D293 push esi
    c.esi = R32(c.esp + 0x10u);  // 0001D294 mov esi, [esp+0x10]
    Push(c, c.edi);  // 0001D298 push edi
    c.edi = R32(0x902930u);  // 0001D299 mov edi, [0x00902930]
    c.ebp = R32(c.edi + 0x40u);  // 0001D29F mov ebp, [edi+0x40]
    c.edx = R32(c.edi + 0x2Cu);  // 0001D2A2 mov edx, [edi+0x2C]
    c.ebx = c.esi;  // 0001D2A5 mov ebx, esi
    c.eax = c.eax + c.ebp;  // 0001D2A7 add eax, ebp
    if (c.edx == 0) {  // 0001D2AB jnz 0x0001D2B7
        Push(c, c.eax);  // 0001D2AD push eax
        Push(c, c.esi);  // 0001D2AE push esi
        Push(c, c.ecx);  // 0001D2AF push ecx
        CallAt(c, 0x0001D230, 0x0001D2B5);  // 0001D2B0 call 0x0001D230
        goto loc_0001D317;  // 0001D2B5 jmp 0x0001D317
    }
    SetLow8(c.ebx, uint32_t(R8(0x902958u)));  // 0001D2B7 mov bl, byte ptr [0x00902958]
    SetLow8(c.ebx, ~(c.ebx & 0xFF));  // 0001D2BD not bl
    SetLow8(c.ebx, (c.ebx & 0xFF) & 0x1u);  // 0001D2BF and bl, 0x01
    ua = (c.ebx & 0xFF);
    c.edx = c.esi + 0x2u;  // 0001D2C2 lea edx, [esi+0x02]
    if (ua == 0) {  // 0001D2C5 jnz 0x0001D2CA
        c.edx = c.esi + 0x3u;  // 0001D2C7 lea edx, [esi+0x03]
    }
    W32(c.esp + 0x14u, c.edx);  // 0001D2CA mov [esp+0x14], edx
    c.edx = R32(0x902964u);  // 0001D2CE mov edx, [0x00902964]
    SetLow16(c.ebp, uint32_t(R16(c.ecx + c.edx * 2 - 0x2u)));  // 0001D2D4 mov bp, word ptr [ecx+edx*2-0x02]
    W16(c.ecx + c.edx * 2, uint16_t((c.ebp & 0xFFFF)));  // 0001D2D9 mov word ptr [ecx+edx*2], bp
    c.edx = R32(0x902964u);  // 0001D2DD mov edx, [0x00902964]
    c.edx = c.edx + 1u;  // 0001D2E3 inc edx
    W32(0x902964u, c.edx);  // 0001D2E4 mov [0x00902964], edx
    W16(c.ecx + c.edx * 2, uint16_t((c.eax & 0xFFFF)));  // 0001D2EA mov word ptr [ecx+edx*2], ax
    c.ebp = R32(0x902964u);  // 0001D2EE mov ebp, [0x00902964]
    c.ebp = c.ebp + 1u;  // 0001D2F4 inc ebp
    ua = (c.ebx & 0xFF);
    W32(0x902964u, c.ebp);  // 0001D2F7 mov [0x00902964], ebp
    if (ua == 0) {  // 0001D2FD jnz 0x0001D30B
        c.edx = c.ebp;  // 0001D2FF mov edx, ebp
        W16(c.ecx + c.edx * 2, uint16_t((c.eax & 0xFFFF)));  // 0001D301 mov word ptr [ecx+edx*2], ax
        W32(0x902964u, R32(0x902964u) + 1u);  // 0001D305 inc [0x00902964]
    }
    Push(c, c.eax);  // 0001D30B push eax
    Push(c, c.esi);  // 0001D30C push esi
    Push(c, c.ecx);  // 0001D30D push ecx
    CallAt(c, 0x0001D230, 0x0001D313);  // 0001D30E call 0x0001D230
    c.ebx = R32(c.esp + 0x20u);  // 0001D313 mov ebx, [esp+0x20]
loc_0001D317:
    W32(0x902958u, c.esi);  // 0001D317 mov [0x00902958], esi
    c.ecx = R32(c.edi + 0x2Cu);  // 0001D31D mov ecx, [edi+0x2C]
    c.eax = R32(c.edi + 0x40u);  // 0001D320 mov eax, [edi+0x40]
    c.esp = c.esp + 0xCu;  // 0001D323 add esp, 0x0C
    c.ecx = c.ecx + c.ebx;  // 0001D326 add ecx, ebx
    c.eax = c.eax + c.esi;  // 0001D328 add eax, esi
    W32(c.edi + 0x2Cu, c.ecx);  // 0001D32A mov [edi+0x2C], ecx
    W32(c.edi + 0x40u, c.eax);  // 0001D32D mov [edi+0x40], eax
    c.edi = Pop(c);  // 0001D330 pop edi
    c.esi = Pop(c);  // 0001D331 pop esi
    c.ebp = Pop(c);  // 0001D332 pop ebp
    c.ebx = Pop(c);  // 0001D333 pop ebx
    return Ret(c);  // 0001D334 ret
}

// StateCacheSetter (00047E20)
// a state cache setter (thiscall, the value on the stack, ret 4): changed, ecx the method and edx the value pushed and
// eax the push's; unchanged, a word setter leaves the kept value in eax
void StateCacheSetter(X86Context& c) {
    Push(c, c.esi);  // 00047E20 push esi
    c.esi = c.ecx;  // 00047E21 mov esi, ecx
    c.eax = R32(c.esi + 0x58u);  // 00047E23 mov eax, [esi+0x58]
    Push(c, c.edi);  // 00047E26 push edi
    c.edi = R32(c.esp + 0xCu);  // 00047E27 mov edi, [esp+0x0C]
    if (c.eax != c.edi) {  // 00047E2D jz 0x00047E3E
        c.edx = c.edi;  // 00047E2F mov edx, edi
        c.ecx = 0x40340u;  // 00047E31 mov ecx, 0x40340
        CallAt(c, 0x003E89F0, 0x00047E3B);  // 00047E36 call 0x003E89F0
        W32(c.esi + 0x58u, c.edi);  // 00047E3B mov [esi+0x58], edi
    }
    c.edi = Pop(c);  // 00047E3E pop edi
    c.esi = Pop(c);  // 00047E3F pop esi
    return Ret(c, 0x4);  // 00047E40 ret 0x04
}

// StateCacheSetter_00047E50 (00047E50)
// a state cache setter (thiscall, the value on the stack, ret 4): changed, ecx the method and edx the value pushed and
// eax the push's; unchanged, a word setter leaves the kept value in eax
void StateCacheSetter_00047E50(X86Context& c) {
    Push(c, c.ebx);  // 00047E50 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x8u)));  // 00047E51 mov bl, byte ptr [esp+0x08]
    Push(c, c.esi);  // 00047E55 push esi
    c.esi = c.ecx;  // 00047E56 mov esi, ecx
    if (uint32_t(R8(c.esi + 0x5Cu)) != (c.ebx & 0xFF)) {  // 00047E5B jz 0x00047E6D
        c.edx = (c.ebx & 0xFF);  // 00047E5D movzx edx, bl
        c.ecx = 0x40304u;  // 00047E60 mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x00047E6A);  // 00047E65 call 0x003E89F0
        W8(c.esi + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00047E6A mov byte ptr [esi+0x5C], bl
    }
    c.esi = Pop(c);  // 00047E6D pop esi
    c.ebx = Pop(c);  // 00047E6E pop ebx
    return Ret(c, 0x4);  // 00047E6F ret 0x04
}

// StateCacheSetter_00048FD0 (00048FD0)
// a state cache setter (thiscall, the value on the stack, ret 4): changed, ecx the method and edx the value pushed and
// eax the push's; unchanged, a word setter leaves the kept value in eax
void StateCacheSetter_00048FD0(X86Context& c) {
    Push(c, c.esi);  // 00048FD0 push esi
    c.esi = c.ecx;  // 00048FD1 mov esi, ecx
    c.eax = R32(c.esi + 0x60u);  // 00048FD3 mov eax, [esi+0x60]
    Push(c, c.edi);  // 00048FD6 push edi
    c.edi = R32(c.esp + 0xCu);  // 00048FD7 mov edi, [esp+0x0C]
    if (c.eax != c.edi) {  // 00048FDD jz 0x00048FEE
        c.edx = c.edi;  // 00048FDF mov edx, edi
        c.ecx = 0x40344u;  // 00048FE1 mov ecx, 0x40344
        CallAt(c, 0x003E89F0, 0x00048FEB);  // 00048FE6 call 0x003E89F0
        W32(c.esi + 0x60u, c.edi);  // 00048FEB mov [esi+0x60], edi
    }
    c.edi = Pop(c);  // 00048FEE pop edi
    c.esi = Pop(c);  // 00048FEF pop esi
    return Ret(c, 0x4);  // 00048FF0 ret 0x04
}

// StateCacheSetter_00049000 (00049000)
// a state cache setter (thiscall, the value on the stack, ret 4): changed, ecx the method and edx the value pushed and
// eax the push's; unchanged, a word setter leaves the kept value in eax
void StateCacheSetter_00049000(X86Context& c) {
    Push(c, c.esi);  // 00049000 push esi
    c.esi = c.ecx;  // 00049001 mov esi, ecx
    c.eax = R32(c.esi + 0x64u);  // 00049003 mov eax, [esi+0x64]
    Push(c, c.edi);  // 00049006 push edi
    c.edi = R32(c.esp + 0xCu);  // 00049007 mov edi, [esp+0x0C]
    if (c.eax != c.edi) {  // 0004900D jz 0x0004901E
        c.edx = c.edi;  // 0004900F mov edx, edi
        c.ecx = 0x40348u;  // 00049011 mov ecx, 0x40348
        CallAt(c, 0x003E89F0, 0x0004901B);  // 00049016 call 0x003E89F0
        W32(c.esi + 0x64u, c.edi);  // 0004901B mov [esi+0x64], edi
    }
    c.edi = Pop(c);  // 0004901E pop edi
    c.esi = Pop(c);  // 0004901F pop esi
    return Ret(c, 0x4);  // 00049020 ret 0x04
}

// StateCacheSetter_00049030 (00049030)
// a state cache setter (thiscall, the value on the stack, ret 4): changed, ecx the method and edx the value pushed and
// eax the push's; unchanged, a word setter leaves the kept value in eax
void StateCacheSetter_00049030(X86Context& c) {
    Push(c, c.esi);  // 00049030 push esi
    c.esi = c.ecx;  // 00049031 mov esi, ecx
    c.eax = R32(c.esi + 0x70u);  // 00049033 mov eax, [esi+0x70]
    Push(c, c.edi);  // 00049036 push edi
    c.edi = R32(c.esp + 0xCu);  // 00049037 mov edi, [esp+0x0C]
    if (c.eax != c.edi) {  // 0004903D jz 0x0004904E
        c.edx = c.edi;  // 0004903F mov edx, edi
        c.ecx = 0x40350u;  // 00049041 mov ecx, 0x40350
        CallAt(c, 0x003E89F0, 0x0004904B);  // 00049046 call 0x003E89F0
        W32(c.esi + 0x70u, c.edi);  // 0004904B mov [esi+0x70], edi
    }
    c.edi = Pop(c);  // 0004904E pop edi
    c.esi = Pop(c);  // 0004904F pop esi
    return Ret(c, 0x4);  // 00049050 ret 0x04
}

// nglNode_GetWorldInverse (00049750)
// nglNode_GetWorldInverse: a mesh node's world inverse into `out`, made once a frame and kept at +0x80 (0x40 bytes
// from the frame memory at 0x009025a8, 64-aligned; the sign mask 0x007b4740). Returns out
void nglNode_GetWorldInverse(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00049750 push ebp
    c.ebp = c.esp;  // 00049751 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00049753 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x114u;  // 00049756 sub esp, 0x114
    Push(c, c.ebx);  // 0004975C push ebx
    c.ebx = c.ecx;  // 0004975D mov ebx, ecx
    c.eax = R32(c.ebx + 0x80u);  // 0004975F mov eax, [ebx+0x80]
    ua = c.eax;
    Push(c, c.esi);  // 00049767 push esi
    Push(c, c.edi);  // 00049768 push edi
    if (ua == 0) {  // 00049769 jnz 0x000498C1
        c.eax = R32(0x9025A8u);  // 0004976F mov eax, [0x009025A8]
        c.eax = c.eax + 0x3Fu;  // 00049774 add eax, 0x3F
        c.eax = c.eax & 0xFFFFFFC0u;  // 00049777 and eax, 0xFFFFFFC0
        c.ecx = c.eax + 0x40u;  // 0004977A lea ecx, [eax+0x40]
        W32(0x9025A8u, c.ecx);  // 0004977D mov [0x009025A8], ecx
        c.edx = c.esp + 0xE0u;  // 00049783 lea edx, [esp+0xE0]
        Push(c, c.edx);  // 0004978A push edx
        c.ecx = c.ebx;  // 0004978B mov ecx, ebx
        W32(c.ebx + 0x80u, c.eax);  // 0004978D mov [ebx+0x80], eax
        CallAt(c, 0x000495D0, 0x00049798);  // 00049793 call 0x000495D0
        c.ecx = 0xCu;  // 00049798 mov ecx, 0x0C
        c.esi = c.eax;  // 0004979D mov esi, eax
        c.edi = c.esp + 0x10u;  // 0004979F lea edi, [esp+0x10]
        x86_rep_movs(c, kernel::g_base, 4);  // 000497A3 rep movsd
        c.xmm[3] = M128(c.esp + 0x20u);  // 000497A5 movaps xmm3, [esp+0x20]
        c.xmm[1] = M128(c.esp + 0x10u);  // 000497AA movaps xmm1, [esp+0x10]
        c.xmm[2] = M128(c.esp + 0x30u);  // 000497AF movaps xmm2, [esp+0x30]
        c.xmm[0] = c.xmm[1];  // 000497B4 movaps xmm0, xmm1
        ShufPs(c.xmm[0], c.xmm[3], 0x44u);  // 000497B7 shufps xmm0, xmm3, 0x44
        c.xmm[4] = c.xmm[0];  // 000497BB movaps xmm4, xmm0
        ShufPs(c.xmm[4], c.xmm[2], 0x08u);  // 000497BE shufps xmm4, xmm2, 0x08
        M128(c.esp + 0x40u) = c.xmm[4];  // 000497C2 movaps [esp+0x40], xmm4
        c.ecx = R32(c.esp + 0x40u);  // 000497C7 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x44u);  // 000497CB mov edx, [esp+0x44]
        W32(c.esp + 0x10u, c.ecx);  // 000497CF mov [esp+0x10], ecx
        c.ecx = R32(c.esp + 0x48u);  // 000497D3 mov ecx, [esp+0x48]
        ShufPs(c.xmm[0], c.xmm[2], 0x5Du);  // 000497D7 shufps xmm0, xmm2, 0x5D
        M128(c.esp + 0x60u) = c.xmm[0];  // 000497DB movaps [esp+0x60], xmm0
        c.xmm[0] = M128(0x7B4740u);  // 000497E0 movaps xmm0, [0x007B4740]
        W32(c.esp + 0x18u, c.ecx);  // 000497E7 mov [esp+0x18], ecx
        c.ecx = R32(c.esp + 0x60u);  // 000497EB mov ecx, [esp+0x60]
        W32(c.esp + 0x14u, c.edx);  // 000497EF mov [esp+0x14], edx
        c.edx = R32(c.esp + 0x4Cu);  // 000497F3 mov edx, [esp+0x4C]
        ShufPs(c.xmm[1], c.xmm[3], 0xEEu);  // 000497F7 shufps xmm1, xmm3, 0xEE
        W32(c.esp + 0x20u, c.ecx);  // 000497FB mov [esp+0x20], ecx
        c.ecx = R32(c.esp + 0x68u);  // 000497FF mov ecx, [esp+0x68]
        ShufPs(c.xmm[1], c.xmm[2], 0xA8u);  // 00049803 shufps xmm1, xmm2, 0xA8
        M128(c.esp + 0x50u) = c.xmm[1];  // 00049807 movaps [esp+0x50], xmm1
        c.xmm[1] = M128(c.eax + 0x30u);  // 0004980C movaps xmm1, [eax+0x30]
        W32(c.esp + 0x1Cu, c.edx);  // 00049810 mov [esp+0x1C], edx
        c.edx = R32(c.esp + 0x64u);  // 00049814 mov edx, [esp+0x64]
        W32(c.esp + 0x28u, c.ecx);  // 00049818 mov [esp+0x28], ecx
        c.ecx = R32(c.esp + 0x50u);  // 0004981C mov ecx, [esp+0x50]
        W32(c.esp + 0x24u, c.edx);  // 00049820 mov [esp+0x24], edx
        c.edx = R32(c.esp + 0x6Cu);  // 00049824 mov edx, [esp+0x6C]
        W32(c.esp + 0x30u, c.ecx);  // 00049828 mov [esp+0x30], ecx
        c.ecx = R32(c.esp + 0x58u);  // 0004982C mov ecx, [esp+0x58]
        W32(c.esp + 0x2Cu, c.edx);  // 00049830 mov [esp+0x2C], edx
        c.edx = R32(c.esp + 0x54u);  // 00049834 mov edx, [esp+0x54]
        W32(c.esp + 0x38u, c.ecx);  // 00049838 mov [esp+0x38], ecx
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = a ^ b; } }  // 0004983C xorps xmm0, xmm1
        W32(c.esp + 0x34u, c.edx);  // 0004983F mov [esp+0x34], edx
        c.edx = R32(c.esp + 0x5Cu);  // 00049843 mov edx, [esp+0x5C]
        W32(c.esp + 0x3Cu, c.edx);  // 00049847 mov [esp+0x3C], edx
        c.ecx = 0xCu;  // 0004984B mov ecx, 0x0C
        c.esi = c.esp + 0x10u;  // 00049850 lea esi, [esp+0x10]
        c.edi = c.esp + 0xA0u;  // 00049854 lea edi, [esp+0xA0]
        x86_rep_movs(c, kernel::g_base, 4);  // 0004985B rep movsd
        c.xmm[1] = c.xmm[0];  // 0004985D movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00049860 shufps xmm1, xmm0, 0xAA
        c.ecx = 0xCu;  // 00049864 mov ecx, 0x0C
        c.esi = c.esp + 0x10u;  // 00049869 lea esi, [esp+0x10]
        c.edi = c.esp + 0x70u;  // 0004986D lea edi, [esp+0x70]
        x86_rep_movs(c, kernel::g_base, 4);  // 00049871 rep movsd
        c.xmm[2] = M128(c.esp + 0x90u);  // 00049873 movaps xmm2, [esp+0x90]
        c.xmm[3] = M128(c.esp + 0x80u);  // 0004987B movaps xmm3, [esp+0x80]
        c.edi = R32(c.ebx + 0x80u);  // 00049883 mov edi, [ebx+0x80]
        MulPs(c.xmm[2], c.xmm[1]);  // 00049889 mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 0004988C movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 0004988F shufps xmm1, xmm0, 0x55
        MulPs(c.xmm[3], c.xmm[1]);  // 00049893 mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 00049896 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00049899 shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(c.esp + 0x70u);  // 0004989D movaps xmm0, [esp+0x70]
        MulPs(c.xmm[0], c.xmm[1]);  // 000498A2 mulps xmm0, xmm1
        AddPs(c.xmm[0], c.xmm[3]);  // 000498A5 addps xmm0, xmm3
        AddPs(c.xmm[0], c.xmm[2]);  // 000498A8 addps xmm0, xmm2
        c.ecx = 0x10u;  // 000498AB mov ecx, 0x10
        c.esi = c.esp + 0xA0u;  // 000498B0 lea esi, [esp+0xA0]
        M128(c.esp + 0xD0u) = c.xmm[0];  // 000498B7 movaps [esp+0xD0], xmm0
        x86_rep_movs(c, kernel::g_base, 4);  // 000498BF rep movsd
    }
    c.eax = R32(c.ebp + 0x8u);  // 000498C1 mov eax, [ebp+0x08]
    c.esi = R32(c.ebx + 0x80u);  // 000498C4 mov esi, [ebx+0x80]
    c.ecx = 0x10u;  // 000498CA mov ecx, 0x10
    c.edi = c.eax;  // 000498CF mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 000498D1 rep movsd
    c.edi = Pop(c);  // 000498D3 pop edi
    c.esi = Pop(c);  // 000498D4 pop esi
    c.ebx = Pop(c);  // 000498D5 pop ebx
    c.esp = c.ebp;  // 000498D6 mov esp, ebp
    c.ebp = Pop(c);  // 000498D8 pop ebp
    return Ret(c, 0x4);  // 000498D9 ret 0x04
}

// Map_EmptyKey (00055A60)
// Map_EmptyKey: the shared block of 32 zero bytes the key maps compare their free slots with (cleared on first use);
// a size over 32 breaks into the debugger when that is set
void Map_EmptyKey(X86Context& c) {
    if (int32_t(R32(c.esp + 0x4u)) > int32_t(0x20u)) {  // 00055A65 jle 0x00055A6C
        CallAt(c, 0x00042460, 0x00055A6C);  // 00055A67 call 0x00042460
    }
    SetLow8(c.eax, uint32_t(R8(0x90228Cu)));  // 00055A6C mov al, byte ptr [0x0090228C]
    if ((c.eax & 0xFF) == 0) {  // 00055A73 jnz 0x00055AA6
        c.eax = 0u;  // 00055A75 xor eax, eax
        W32(0x90226Cu, c.eax);  // 00055A77 mov [0x0090226C], eax
        W32(0x902270u, c.eax);  // 00055A7C mov [0x00902270], eax
        W32(0x902274u, c.eax);  // 00055A81 mov [0x00902274], eax
        W32(0x902278u, c.eax);  // 00055A86 mov [0x00902278], eax
        W32(0x90227Cu, c.eax);  // 00055A8B mov [0x0090227C], eax
        W32(0x902280u, c.eax);  // 00055A90 mov [0x00902280], eax
        W32(0x902284u, c.eax);  // 00055A95 mov [0x00902284], eax
        W8(0x90228Cu, uint8_t(0x1u));  // 00055A9A mov byte ptr [0x0090228C], 0x01
        W32(0x902288u, c.eax);  // 00055AA1 mov [0x00902288], eax
    }
    c.eax = 0x90226Cu;  // 00055AA6 mov eax, 0x90226C
    return Ret(c);  // 00055AAB ret
}

// nglParseMesh (00067950)
// nglParseMesh (name, file, extension; cdecl; only the file is read): the file's data (+0x124) checked ("XBXM",
// version 0x601, at least one section), relocated by delta = where it is now - where it was saved (header +0x10),
// its sections parsed and its meshes' bounds made, then the header's saved address set to where it is. al 1 when
// parsed, 0 when the header is wrong. Registers as the game leaves them: on success ecx the file, edx its data and
// eax its data with al = 1; on a wrong header eax, ecx and edx from strncmp, al 0 (eax 0 past it, and edx 0 when
// there are no sections)
void nglParseMesh(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 00067950 push ebp
    c.ebp = c.esp;  // 00067951 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00067953 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x194u;  // 00067956 sub esp, 0x194
    Push(c, c.ebx);  // 0006795C push ebx
    Push(c, c.esi);  // 0006795D push esi
    Push(c, c.edi);  // 0006795E push edi
    c.edi = R32(c.ebp + 0xCu);  // 0006795F mov edi, [ebp+0x0C]
    c.esi = R32(c.edi + 0x124u);  // 00067962 mov esi, [edi+0x124]
    Push(c, 0x4u);  // 00067968 push 0x04
    Push(c, 0x7BE06Cu);  // 0006796A push 0x7BE06C
    Push(c, c.esi);  // 0006796F push esi
    W32(c.esp + 0x28u, c.esi);  // 00067970 mov [esp+0x28], esi
    W32(c.edi + 0x134u, c.esi);  // 00067974 mov [edi+0x134], esi
    W32(c.edi + 0x144u, 0xFFFFFFFFu);  // 0006797A mov dword ptr [edi+0x144], 0xFFFFFFFF
    CallAt(c, 0x001EEAF0, 0x00067989);  // 00067984 call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 00067989 add esp, 0x0C
    if (c.eax != 0) goto loc_000679A2;  // 0006798E jnz 0x000679A2
    if (R32(c.esi + 0x4u) != 0x601u) goto loc_000679A2;  // 00067997 jnz 0x000679A2
    c.eax = R32(c.esi + 0x8u);  // 00067999 mov eax, [esi+0x08]
    c.edx = 0u;  // 0006799C xor edx, edx
    if (c.eax != c.edx) goto loc_000679AB;  // 000679A0 jnz 0x000679AB
loc_000679A2:
    SetLow8(c.eax, 0u);  // 000679A2 xor al, al
    c.edi = Pop(c);  // 000679A4 pop edi
    c.esi = Pop(c);  // 000679A5 pop esi
    c.ebx = Pop(c);  // 000679A6 pop ebx
    c.esp = c.ebp;  // 000679A7 mov esp, ebp
    c.ebp = Pop(c);  // 000679A9 pop ebp
    return Ret(c);  // 000679AA ret
loc_000679AB:
    c.eax = R32(c.esi + 0x10u);  // 000679AB mov eax, [esi+0x10]
    c.ecx = R32(c.edi + 0x124u);  // 000679AE mov ecx, [edi+0x124]
    c.ecx = c.ecx - c.eax;  // 000679B4 sub ecx, eax
    c.eax = R32(c.esi + 0xCu);  // 000679B6 mov eax, [esi+0x0C]
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x18u, c.ecx);  // 000679BB mov [esp+0x18], ecx
    if (ua != ub) {  // 000679BF jz 0x000679C6
        c.eax = c.eax + c.ecx;  // 000679C1 add eax, ecx
        W32(c.esi + 0xCu, c.eax);  // 000679C3 mov [esi+0x0C], eax
    }
    W32(c.edi + 0x138u, c.edx);  // 000679C6 mov [edi+0x138], edx
    W32(c.edi + 0x13Cu, c.edx);  // 000679CC mov [edi+0x13C], edx
    W32(c.edi + 0x140u, c.edx);  // 000679D2 mov [edi+0x140], edx
    ua = R32(c.esi + 0x8u); ub = c.edx;
    W32(c.esp + 0x38u, c.edx);  // 000679DB mov [esp+0x38], edx
    W32(c.esp + 0x14u, c.edx);  // 000679DF mov [esp+0x14], edx
    W32(c.esp + 0x6Cu, c.edx);  // 000679E3 mov [esp+0x6C], edx
    if (ua <= ub) goto loc_00067D71;  // 000679E7 jbe 0x00067D71
    W32(c.esp + 0x3Cu, 0x0u);  // 000679ED mov dword ptr [esp+0x3C], 0x00
loc_000679F5:
    c.edx = R32(c.esp + 0x1Cu);  // 000679F5 mov edx, [esp+0x1C]
    c.edi = R32(c.esp + 0x3Cu);  // 000679F9 mov edi, [esp+0x3C]
    c.eax = R32(c.edx + 0xCu);  // 000679FD mov eax, [edx+0x0C]
    c.ecx = R32(c.eax + c.edi * 1 + 0x4u);  // 00067A00 mov ecx, [eax+edi*1+0x04]
    c.eax = c.eax + c.edi;  // 00067A04 add eax, edi
    ua = c.ecx;
    c.edi = R32(c.esp + 0x18u);  // 00067A08 mov edi, [esp+0x18]
    if (ua != 0) {  // 00067A0C jz 0x00067A13
        c.ecx = c.ecx + c.edi;  // 00067A0E add ecx, edi
        W32(c.eax + 0x4u, c.ecx);  // 00067A10 mov [eax+0x04], ecx
    }
    c.ecx = R32(c.eax + 0x8u);  // 00067A13 mov ecx, [eax+0x08]
    if (c.ecx != 0) {  // 00067A18 jz 0x00067A1F
        c.ecx = c.ecx + c.edi;  // 00067A1A add ecx, edi
        W32(c.eax + 0x8u, c.ecx);  // 00067A1C mov [eax+0x08], ecx
    }
    c.ecx = uint32_t(R8(c.eax + 0x3u));  // 00067A1F movzx ecx, byte ptr [eax+0x03]
    if (c.ecx != 0x1u) goto loc_00067B13;  // 00067A26 jnz 0x00067B13
    c.esi = R32(c.eax + 0x4u);  // 00067A2C mov esi, [eax+0x04]
    c.eax = R32(c.esi);  // 00067A2F mov eax, [esi]
    if (c.eax != 0) {  // 00067A33 jz 0x00067A39
        c.eax = c.eax + c.edi;  // 00067A35 add eax, edi
        W32(c.esi, c.eax);  // 00067A37 mov [esi], eax
    }
    c.eax = R32(c.esi + 0x4u);  // 00067A39 mov eax, [esi+0x04]
    if (c.eax != 0) {  // 00067A3E jz 0x00067A45
        c.eax = c.eax + c.edi;  // 00067A40 add eax, edi
        W32(c.esi + 0x4u, c.eax);  // 00067A42 mov [esi+0x04], eax
    }
    c.eax = R32(c.ebp + 0xCu);  // 00067A45 mov eax, [ebp+0x0C]
    W32(c.esi + 0x8u, c.eax);  // 00067A48 mov [esi+0x08], eax
    c.ecx = R32(c.eax + 0x13Cu);  // 00067A4B mov ecx, [eax+0x13C]
    if (c.ecx == 0) {  // 00067A53 jnz 0x00067A5B
        W32(c.eax + 0x13Cu, c.esi);  // 00067A55 mov [eax+0x13C], esi
    }
    c.eax = R32(c.esp + 0x14u);  // 00067A5B mov eax, [esp+0x14]
    if (c.eax != 0) {  // 00067A61 jz 0x00067A66
        W32(c.eax + 0xCu, c.esi);  // 00067A63 mov [eax+0x0C], esi
    }
    c.eax = R32(c.edx + 0x10u);  // 00067A66 mov eax, [edx+0x10]
    ua = c.eax;
    W32(c.esp + 0x14u, c.esi);  // 00067A6B mov [esp+0x14], esi
    if (ua != 0) goto loc_00067AFB;  // 00067A6F jnz 0x00067AFB
    c.eax = R32(c.esi + 0x4u);  // 00067A75 mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 00067A78 mov ecx, [eax]
    W32(c.esp + 0x80u, c.ecx);  // 00067A7A mov [esp+0x80], ecx
    c.edx = R32(c.eax + 0x4u);  // 00067A81 mov edx, [eax+0x04]
    W32(c.esp + 0x84u, c.edx);  // 00067A84 mov [esp+0x84], edx
    c.ecx = R32(c.eax + 0x8u);  // 00067A8B mov ecx, [eax+0x08]
    W32(c.esp + 0x88u, c.ecx);  // 00067A8E mov [esp+0x88], ecx
    c.edx = R32(c.eax + 0xCu);  // 00067A95 mov edx, [eax+0x0C]
    W32(c.esp + 0x8Cu, c.edx);  // 00067A98 mov [esp+0x8C], edx
    c.ecx = R32(c.eax + 0x10u);  // 00067A9F mov ecx, [eax+0x10]
    W32(c.esp + 0x90u, c.ecx);  // 00067AA2 mov [esp+0x90], ecx
    c.edx = R32(c.eax + 0x14u);  // 00067AA9 mov edx, [eax+0x14]
    W32(c.esp + 0x94u, c.edx);  // 00067AAC mov [esp+0x94], edx
    c.ecx = R32(c.eax + 0x18u);  // 00067AB3 mov ecx, [eax+0x18]
    W32(c.esp + 0x98u, c.ecx);  // 00067AB6 mov [esp+0x98], ecx
    c.edx = R32(c.eax + 0x1Cu);  // 00067ABD mov edx, [eax+0x1C]
    c.eax = c.esp + 0x80u;  // 00067AC0 lea eax, [esp+0x80]
    Push(c, c.eax);  // 00067AC7 push eax
    c.ecx = 0x902AC0u;  // 00067AC8 mov ecx, 0x902AC0
    W32(c.esp + 0xA0u, c.edx);  // 00067ACD mov [esp+0xA0], edx
    CallAt(c, 0x00093F10, 0x00067AD9);  // 00067AD4 call 0x00093F10
    c.ebx = c.eax;  // 00067AD9 mov ebx, eax
    if (c.ebx == 0) goto loc_00067AF4;  // 00067ADD jz 0x00067AF4
    c.ecx = R32(c.ebx + 0x20u);  // 00067ADF mov ecx, [ebx+0x20]
    c.edx = R32(c.ecx);  // 00067AE2 mov edx, [ecx]
    Push(c, c.esi);  // 00067AE4 push esi
    CallAt(c, R32(c.edx + 0x18u), 0x00067AE8);  // 00067AE5 call [edx+0x18]
    if ((c.eax & 0xFF) == 0) goto loc_00067AF4;  // 00067AEA jz 0x00067AF4
    c.eax = R32(c.ebx + 0x20u);  // 00067AEC mov eax, [ebx+0x20]
    W32(c.esi + 0x4u, c.eax);  // 00067AEF mov [esi+0x04], eax
    goto loc_00067AFB;  // 00067AF2 jmp 0x00067AFB
loc_00067AF4:
    W32(c.esi + 0x4u, 0x8A2E20u);  // 00067AF4 mov dword ptr [esi+0x04], 0x8A2E20
loc_00067AFB:
    c.ecx = R32(c.esi + 0x4u);  // 00067AFB mov ecx, [esi+0x04]
    c.edx = R32(c.ecx);  // 00067AFE mov edx, [ecx]
    Push(c, c.edi);  // 00067B00 push edi
    Push(c, c.esi);  // 00067B01 push esi
    CallAt(c, R32(c.edx + 0x14u), 0x00067B05);  // 00067B02 call [edx+0x14]
    c.ecx = R32(c.esi + 0x4u);  // 00067B05 mov ecx, [esi+0x04]
    c.eax = R32(c.ecx);  // 00067B08 mov eax, [ecx]
    Push(c, c.esi);  // 00067B0A push esi
    CallAt(c, R32(c.eax + 0xCu), 0x00067B0E);  // 00067B0B call [eax+0x0C]
    goto loc_00067D36;  // 00067B0E jmp 0x00067D36
loc_00067B13:
    if (c.ecx != 0x2u) goto loc_00067D1F;  // 00067B16 jnz 0x00067D1F
    c.ebx = R32(c.eax + 0x4u);  // 00067B1C mov ebx, [eax+0x04]
    c.eax = R32(c.ebx);  // 00067B1F mov eax, [ebx]
    if (c.eax != 0) {  // 00067B23 jz 0x00067B29
        c.eax = c.eax + c.edi;  // 00067B25 add eax, edi
        W32(c.ebx, c.eax);  // 00067B27 mov [ebx], eax
    }
    c.ecx = R32(0x902A80u);  // 00067B29 mov ecx, [0x00902A80]
    c.edx = R32(c.ecx);  // 00067B2F mov edx, [ecx]
    Push(c, c.ebx);  // 00067B31 push ebx
    CallAt(c, R32(c.edx + 0xCu), 0x00067B35);  // 00067B32 call [edx+0x0C]
    c.eax = R32(c.ebp + 0xCu);  // 00067B35 mov eax, [ebp+0x0C]
    W32(c.ebx + 0x34u, c.eax);  // 00067B38 mov [ebx+0x34], eax
    c.ecx = R32(c.eax + 0x138u);  // 00067B3B mov ecx, [eax+0x138]
    if (c.ecx == 0) {  // 00067B43 jnz 0x00067B4B
        W32(c.eax + 0x138u, c.ebx);  // 00067B45 mov [eax+0x138], ebx
    }
    c.eax = R32(c.esp + 0x38u);  // 00067B4B mov eax, [esp+0x38]
    if (c.eax != 0) {  // 00067B51 jz 0x00067B56
        W32(c.eax + 0x38u, c.ebx);  // 00067B53 mov [eax+0x38], ebx
    }
    ua = R32(c.ebx + 0x4u); ub = 0x10000u;
    W32(c.esp + 0x38u, c.ebx);  // 00067B5D mov [esp+0x38], ebx
    if ((ua & ub) == 0) {  // 00067B61 jnz 0x00067B6F
        Push(c, c.ebx);  // 00067B63 push ebx
        Push(c, 0x0u);  // 00067B64 push 0x00
        Push(c, c.edi);  // 00067B66 push edi
        CallAt(c, 0x000677B0, 0x00067B6C);  // 00067B67 call 0x000677B0
        c.esp = c.esp + 0xCu;  // 00067B6C add esp, 0x0C
    }
    c.eax = R32(c.ebx + 0x8u);  // 00067B6F mov eax, [ebx+0x08]
    c.edi = 0u;  // 00067B72 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00067D36;  // 00067B76 jbe 0x00067D36
    // 00067B7C lea esp, [esp] (filler)
loc_00067B80:
    c.eax = R32(c.ebx + 0xCu);  // 00067B80 mov eax, [ebx+0x0C]
    W32(c.eax + c.edi * 8, 0x1u);  // 00067B83 mov dword ptr [eax+edi*8], 0x01
    c.ecx = R32(c.ebx + 0xCu);  // 00067B8A mov ecx, [ebx+0x0C]
    c.esi = R32(c.ecx + c.edi * 8 + 0x4u);  // 00067B8D mov esi, [ecx+edi*8+0x04]
    c.eax = R32(c.esi);  // 00067B91 mov eax, [esi]
    if (c.eax != 0) {  // 00067B95 jz 0x00067B9F
        c.edx = R32(c.esp + 0x18u);  // 00067B97 mov edx, [esp+0x18]
        c.eax = c.eax + c.edx;  // 00067B9B add eax, edx
        W32(c.esi, c.eax);  // 00067B9D mov [esi], eax
    }
    c.eax = R32(c.esi);  // 00067B9F mov eax, [esi]
    c.ecx = R32(c.eax);  // 00067BA1 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00067BA3 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00067BA7 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00067BAA mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x8u);  // 00067BAE mov ecx, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 00067BB1 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0xCu);  // 00067BB5 mov edx, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 00067BB8 mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x10u);  // 00067BBC mov ecx, [eax+0x10]
    W32(c.esp + 0x50u, c.ecx);  // 00067BBF mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x14u);  // 00067BC3 mov edx, [eax+0x14]
    W32(c.esp + 0x54u, c.edx);  // 00067BC6 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x18u);  // 00067BCA mov ecx, [eax+0x18]
    W32(c.esp + 0x58u, c.ecx);  // 00067BCD mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x1Cu);  // 00067BD1 mov edx, [eax+0x1C]
    c.eax = R32(c.ebp + 0xCu);  // 00067BD4 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 00067BD7 push eax
    c.ecx = c.esp + 0x44u;  // 00067BD8 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00067BDC push ecx
    W32(c.esp + 0x64u, c.edx);  // 00067BDD mov [esp+0x64], edx
    CallAt(c, 0x00067510, 0x00067BE6);  // 00067BE1 call 0x00067510
    W32(c.esi + 0x4u, c.eax);  // 00067BE6 mov [esi+0x04], eax
    c.eax = R32(c.eax + 0x4u);  // 00067BE9 mov eax, [eax+0x04]
    c.edx = R32(c.eax);  // 00067BEC mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 00067BEE add esp, 0x08
    Push(c, c.esi);  // 00067BF1 push esi
    c.ecx = c.eax;  // 00067BF2 mov ecx, eax
    CallAt(c, R32(c.edx + 0x1Cu), 0x00067BF7);  // 00067BF4 call [edx+0x1C]
    if ((c.eax & 0xFF) == 0) {  // 00067BF9 jnz 0x00067C18
        c.eax = R32(c.esi + 0x4u);  // 00067BFB mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x4u);  // 00067BFE mov ecx, [eax+0x04]
        c.edx = R32(c.ecx);  // 00067C01 mov edx, [ecx]
        c.eax = c.esp + 0xA0u;  // 00067C03 lea eax, [esp+0xA0]
        Push(c, c.eax);  // 00067C0A push eax
        CallAt(c, R32(c.edx + 0x4u), 0x00067C0E);  // 00067C0B call [edx+0x04]
        c.ecx = R32(c.esi + 0x4u);  // 00067C0E mov ecx, [esi+0x04]
        W32(c.ecx + 0x4u, 0x8A2E20u);  // 00067C11 mov dword ptr [ecx+0x04], 0x8A2E20
    }
    c.edx = R32(c.esi + 0x48u);  // 00067C18 mov edx, [esi+0x48]
    c.eax = R32(c.esi + 0x44u);  // 00067C1B mov eax, [esi+0x44]
    Push(c, 0x404u);  // 00067C1E push 0x404
    c.ecx = c.esi + 0x44u;  // 00067C23 lea ecx, [esi+0x44]
    Push(c, c.edx);  // 00067C26 push edx
    Push(c, c.eax);  // 00067C27 push eax
    CallAt(c, 0x000668D0, 0x00067C2D);  // 00067C28 call 0x000668D0
    c.eax = R32(c.esi + 0x38u);  // 00067C2D mov eax, [esi+0x38]
    if (c.eax != 0) {  // 00067C32 jz 0x00067C8F
        c.ecx = R32(c.esi + 0x3Cu);  // 00067C34 mov ecx, [esi+0x3C]
        Push(c, 0x404u);  // 00067C37 push 0x404
        Push(c, c.ecx);  // 00067C3C push ecx
        Push(c, c.eax);  // 00067C3D push eax
        CallAt(c, 0x001E76AA, 0x00067C43);  // 00067C3E call 0x001E76AA
        Push(c, 0x0u);  // 00067C43 push 0x00
        Push(c, 0x4u);  // 00067C45 push 0x04
        Push(c, 0x18u);  // 00067C47 push 0x18
        CallAt(c, 0x00093950, 0x00067C4E);  // 00067C49 call 0x00093950
        W32(c.esi + 0x34u, c.eax);  // 00067C4E mov [esi+0x34], eax
        c.edx = 0u;  // 00067C51 xor edx, edx
        W32(c.eax, c.edx);  // 00067C53 mov [eax], edx
        W32(c.eax + 0x4u, c.edx);  // 00067C55 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.edx);  // 00067C58 mov [eax+0x08], edx
        W32(c.eax + 0xCu, c.edx);  // 00067C5B mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.edx);  // 00067C5E mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.edx);  // 00067C61 mov [eax+0x14], edx
        c.eax = R32(c.esi + 0x34u);  // 00067C64 mov eax, [esi+0x34]
        W32(c.eax, 0x20001u);  // 00067C67 mov dword ptr [eax], 0x20001
        c.ecx = R32(c.esi + 0x34u);  // 00067C6D mov ecx, [esi+0x34]
        c.edx = R32(c.esi + 0x3Cu);  // 00067C70 mov edx, [esi+0x3C]
        W32(c.ecx + 0xCu, c.edx);  // 00067C73 mov [ecx+0x0C], edx
        c.eax = R32(c.esi + 0x34u);  // 00067C76 mov eax, [esi+0x34]
        c.ecx = R32(c.esi + 0x3Cu);  // 00067C79 mov ecx, [esi+0x3C]
        W32(c.eax + 0x10u, c.ecx);  // 00067C7C mov [eax+0x10], ecx
        c.edx = R32(c.esi + 0x38u);  // 00067C7F mov edx, [esi+0x38]
        c.eax = R32(c.esi + 0x34u);  // 00067C82 mov eax, [esi+0x34]
        c.esp = c.esp + 0xCu;  // 00067C85 add esp, 0x0C
        Push(c, c.edx);  // 00067C88 push edx
        Push(c, c.eax);  // 00067C89 push eax
        CallAt(c, 0x003E7FD0, 0x00067C8F);  // 00067C8A call 0x003E7FD0
    }
    c.eax = R32(c.esi + 0x5Cu);  // 00067C8F mov eax, [esi+0x5C]
    if (c.eax == 0) goto loc_00067CFB;  // 00067C94 jz 0x00067CFB
    c.eax = R32(c.eax);  // 00067C96 mov eax, [eax]
    c.ecx = R32(c.eax);  // 00067C98 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00067C9A mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00067C9E mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 00067CA1 mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x8u);  // 00067CA5 mov ecx, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 00067CA8 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0xCu);  // 00067CAC mov edx, [eax+0x0C]
    W32(c.esp + 0x4Cu, c.edx);  // 00067CAF mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x10u);  // 00067CB3 mov ecx, [eax+0x10]
    W32(c.esp + 0x50u, c.ecx);  // 00067CB6 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x14u);  // 00067CBA mov edx, [eax+0x14]
    W32(c.esp + 0x54u, c.edx);  // 00067CBD mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x18u);  // 00067CC1 mov ecx, [eax+0x18]
    W32(c.esp + 0x58u, c.ecx);  // 00067CC4 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x1Cu);  // 00067CC8 mov edx, [eax+0x1C]
    c.eax = c.esp + 0x40u;  // 00067CCB lea eax, [esp+0x40]
    Push(c, c.eax);  // 00067CCF push eax
    c.ecx = 0x902AD4u;  // 00067CD0 mov ecx, 0x902AD4
    W32(c.esp + 0x60u, c.edx);  // 00067CD5 mov [esp+0x60], edx
    CallAt(c, 0x00093F10, 0x00067CDE);  // 00067CD9 call 0x00093F10
    if (c.eax != 0) {  // 00067CE0 jz 0x00067CF4
        c.ecx = R32(c.esi + 0x5Cu);  // 00067CE2 mov ecx, [esi+0x5C]
        W32(c.ecx + 0x4u, c.esi);  // 00067CE5 mov [ecx+0x04], esi
        c.edx = R32(c.esi + 0x5Cu);  // 00067CE8 mov edx, [esi+0x5C]
        Push(c, c.edx);  // 00067CEB push edx
        CallAt(c, R32(c.eax + 0x20u), 0x00067CEF);  // 00067CEC call [eax+0x20]
        c.esp = c.esp + 0x4u;  // 00067CEF add esp, 0x04
        goto loc_00067CFB;  // 00067CF2 jmp 0x00067CFB
    }
    W32(c.esi + 0x5Cu, 0x0u);  // 00067CF4 mov dword ptr [esi+0x5C], 0x00
loc_00067CFB:
    c.eax = R32(c.esi + 0x4u);  // 00067CFB mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_00067D11;  // 00067D00 jz 0x00067D11
    c.ecx = R32(c.eax + 0x4u);  // 00067D02 mov ecx, [eax+0x04]
    if (c.ecx == 0) goto loc_00067D11;  // 00067D07 jz 0x00067D11
    c.eax = c.ecx;  // 00067D09 mov eax, ecx
    c.edx = R32(c.eax);  // 00067D0B mov edx, [eax]
    Push(c, c.esi);  // 00067D0D push esi
    CallAt(c, R32(c.edx + 0x20u), 0x00067D11);  // 00067D0E call [edx+0x20]
loc_00067D11:
    c.eax = R32(c.ebx + 0x8u);  // 00067D11 mov eax, [ebx+0x08]
    c.edi = c.edi + 1u;  // 00067D14 inc edi
    if (c.edi < c.eax) goto loc_00067B80;  // 00067D17 jb 0x00067B80
    goto loc_00067D36;  // 00067D1D jmp 0x00067D36
loc_00067D1F:
    if (c.ecx != 0x3u) goto loc_00067D36;  // 00067D22 jnz 0x00067D36
    c.ecx = R32(c.esp + 0x18u);  // 00067D24 mov ecx, [esp+0x18]
    c.edx = R32(c.ebp + 0xCu);  // 00067D28 mov edx, [ebp+0x0C]
    Push(c, c.ecx);  // 00067D2B push ecx
    Push(c, c.eax);  // 00067D2C push eax
    Push(c, c.edx);  // 00067D2D push edx
    CallAt(c, 0x0007A860, 0x00067D33);  // 00067D2E call 0x0007A860
    c.esp = c.esp + 0xCu;  // 00067D33 add esp, 0x0C
loc_00067D36:
    c.eax = R32(c.esp + 0x6Cu);  // 00067D36 mov eax, [esp+0x6C]
    c.esi = R32(c.esp + 0x3Cu);  // 00067D3A mov esi, [esp+0x3C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00067D3E mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx + 0x8u);  // 00067D42 mov edx, [ecx+0x08]
    c.eax = c.eax + 1u;  // 00067D45 inc eax
    c.esi = c.esi + 0xCu;  // 00067D46 add esi, 0x0C
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x6Cu, c.eax);  // 00067D4B mov [esp+0x6C], eax
    W32(c.esp + 0x3Cu, c.esi);  // 00067D4F mov [esp+0x3C], esi
    if (ua < ub) goto loc_000679F5;  // 00067D53 jb 0x000679F5
    c.eax = R32(c.esp + 0x38u);  // 00067D59 mov eax, [esp+0x38]
    c.ecx = 0u;  // 00067D5D xor ecx, ecx
    if (c.eax != c.ecx) {  // 00067D61 jz 0x00067D66
        W32(c.eax + 0x38u, c.ecx);  // 00067D63 mov [eax+0x38], ecx
    }
    c.eax = R32(c.esp + 0x14u);  // 00067D66 mov eax, [esp+0x14]
    if (c.eax == c.ecx) goto loc_00067D71;  // 00067D6C jz 0x00067D71
    W32(c.eax + 0xCu, c.ecx);  // 00067D6E mov [eax+0x0C], ecx
loc_00067D71:
    LoadSS(c, 0, R32(0x7BE068u));  // 00067D71 movss xmm0, dword ptr [0x007BE068]
    c.edx = R32(c.ebp + 0xCu);  // 00067D79 mov edx, [ebp+0x0C]
    c.xmm[3] = M128(0x7BDCE0u);  // 00067D7C movaps xmm3, [0x007BDCE0]
    c.ebx = R32(c.edx + 0x138u);  // 00067D83 mov ebx, [edx+0x138]
    ua = c.ebx;
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00067D8B movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00067D91 movss [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00067D97 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00067D9D movss [esp+0x20], xmm0
    c.xmm[5] = M128(c.esp + 0x20u);  // 00067DA3 movaps xmm5, [esp+0x20]
    c.xmm[6] = c.xmm[3];  // 00067DA8 movaps xmm6, xmm3
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[6].u[i], b = v.u[i]; c.xmm[6].u[i] = a ^ b; } }  // 00067DAB xorps xmm6, xmm5
    M128(c.esp + 0x40u) = c.xmm[5];  // 00067DAE movaps [esp+0x40], xmm5
    M128(c.esp + 0x80u) = c.xmm[6];  // 00067DB3 movaps [esp+0x80], xmm6
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 00067DBB mov byte ptr [esp+0x13], 0x00
    if (ua == 0) goto loc_00068176;  // 00067DC0 jz 0x00068176
    goto loc_00067DD0;  // 00067DC6 jmp 0x00067DD0
loc_00067DD0:
    c.eax = R32(c.ebx + 0x4u);  // 00067DD0 mov eax, [ebx+0x04]
    if ((c.eax & 0x10000u) != 0) goto loc_00068058;  // 00067DD8 jnz 0x00068058
    c.ecx = R32(c.ebx + 0x10u);  // 00067DDE mov ecx, [ebx+0x10]
    if (c.ecx == 0) goto loc_00067FF9;  // 00067DE3 jz 0x00067FF9
    c.edx = 0u;  // 00067DE9 xor edx, edx
    if (int32_t(c.ecx) == 0) goto loc_00067F8A;  // 00067DED jbe 0x00067F8A
    W32(c.esp + 0x14u, c.edx);  // 00067DF3 mov [esp+0x14], edx
loc_00067DF7:
    c.ecx = R32(c.esp + 0x14u);  // 00067DF7 mov ecx, [esp+0x14]
    c.eax = R32(c.ebx + 0x14u);  // 00067DFB mov eax, [ebx+0x14]
    c.eax = c.eax + c.ecx;  // 00067DFE add eax, ecx
    c.esi = c.eax;  // 00067E00 mov esi, eax
    c.ecx = 0xCu;  // 00067E02 mov ecx, 0x0C
    c.edi = c.esp + 0x100u;  // 00067E07 lea edi, [esp+0x100]
    x86_rep_movs(c, kernel::g_base, 4);  // 00067E0E rep movsd
    c.xmm[1] = M128(c.esp + 0x100u);  // 00067E10 movaps xmm1, [esp+0x100]
    c.xmm[4] = M128(c.esp + 0x110u);  // 00067E18 movaps xmm4, [esp+0x110]
    c.xmm[2] = M128(c.esp + 0x120u);  // 00067E20 movaps xmm2, [esp+0x120]
    c.xmm[0] = c.xmm[1];  // 00067E28 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[4], 0x44u);  // 00067E2B shufps xmm0, xmm4, 0x44
    c.xmm[7] = c.xmm[0];  // 00067E2F movaps xmm7, xmm0
    ShufPs(c.xmm[7], c.xmm[2], 0x08u);  // 00067E32 shufps xmm7, xmm2, 0x08
    M128(c.esp + 0x20u) = c.xmm[7];  // 00067E36 movaps [esp+0x20], xmm7
    c.ecx = R32(c.esp + 0x20u);  // 00067E3B mov ecx, [esp+0x20]
    W32(c.esp + 0xD0u, c.ecx);  // 00067E3F mov [esp+0xD0], ecx
    c.ecx = R32(c.esp + 0x24u);  // 00067E46 mov ecx, [esp+0x24]
    W32(c.esp + 0xD4u, c.ecx);  // 00067E4A mov [esp+0xD4], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00067E51 mov ecx, [esp+0x28]
    W32(c.esp + 0xD8u, c.ecx);  // 00067E55 mov [esp+0xD8], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00067E5C mov ecx, [esp+0x2C]
    W32(c.esp + 0xDCu, c.ecx);  // 00067E60 mov [esp+0xDC], ecx
    ShufPs(c.xmm[0], c.xmm[2], 0x5Du);  // 00067E67 shufps xmm0, xmm2, 0x5D
    M128(c.esp + 0xC0u) = c.xmm[0];  // 00067E6B movaps [esp+0xC0], xmm0
    c.ecx = R32(c.esp + 0xC0u);  // 00067E73 mov ecx, [esp+0xC0]
    W32(c.esp + 0xE0u, c.ecx);  // 00067E7A mov [esp+0xE0], ecx
    c.ecx = R32(c.esp + 0xC4u);  // 00067E81 mov ecx, [esp+0xC4]
    c.xmm[0] = M128(c.eax + 0x30u);  // 00067E88 movaps xmm0, [eax+0x30]
    W32(c.esp + 0xE4u, c.ecx);  // 00067E8C mov [esp+0xE4], ecx
    c.ecx = R32(c.esp + 0xC8u);  // 00067E93 mov ecx, [esp+0xC8]
    W32(c.esp + 0xE8u, c.ecx);  // 00067E9A mov [esp+0xE8], ecx
    c.ecx = R32(c.esp + 0xCCu);  // 00067EA1 mov ecx, [esp+0xCC]
    W32(c.esp + 0xECu, c.ecx);  // 00067EA8 mov [esp+0xEC], ecx
    ShufPs(c.xmm[1], c.xmm[4], 0xEEu);  // 00067EAF shufps xmm1, xmm4, 0xEE
    ShufPs(c.xmm[1], c.xmm[2], 0xA8u);  // 00067EB3 shufps xmm1, xmm2, 0xA8
    M128(c.esp + 0x70u) = c.xmm[1];  // 00067EB7 movaps [esp+0x70], xmm1
    c.ecx = R32(c.esp + 0x70u);  // 00067EBC mov ecx, [esp+0x70]
    W32(c.esp + 0xF0u, c.ecx);  // 00067EC0 mov [esp+0xF0], ecx
    c.ecx = R32(c.esp + 0x74u);  // 00067EC7 mov ecx, [esp+0x74]
    W32(c.esp + 0xF4u, c.ecx);  // 00067ECB mov [esp+0xF4], ecx
    c.ecx = R32(c.esp + 0x78u);  // 00067ED2 mov ecx, [esp+0x78]
    W32(c.esp + 0xF8u, c.ecx);  // 00067ED6 mov [esp+0xF8], ecx
    c.ecx = R32(c.esp + 0x7Cu);  // 00067EDD mov ecx, [esp+0x7C]
    W32(c.esp + 0xFCu, c.ecx);  // 00067EE1 mov [esp+0xFC], ecx
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = a ^ b; } }  // 00067EE8 xorps xmm3, xmm0
    c.xmm[0] = c.xmm[3];  // 00067EEB movaps xmm0, xmm3
    c.ecx = 0xCu;  // 00067EEE mov ecx, 0x0C
    c.esi = c.esp + 0xD0u;  // 00067EF3 lea esi, [esp+0xD0]
    c.edi = c.esp + 0x160u;  // 00067EFA lea edi, [esp+0x160]
    x86_rep_movs(c, kernel::g_base, 4);  // 00067F01 rep movsd
    c.xmm[1] = c.xmm[0];  // 00067F03 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00067F06 shufps xmm1, xmm0, 0xAA
    c.ecx = 0xCu;  // 00067F0A mov ecx, 0x0C
    c.esi = c.esp + 0xD0u;  // 00067F0F lea esi, [esp+0xD0]
    c.edi = c.esp + 0x130u;  // 00067F16 lea edi, [esp+0x130]
    x86_rep_movs(c, kernel::g_base, 4);  // 00067F1D rep movsd
    c.xmm[2] = M128(c.esp + 0x150u);  // 00067F1F movaps xmm2, [esp+0x150]
    c.xmm[3] = M128(c.esp + 0x140u);  // 00067F27 movaps xmm3, [esp+0x140]
    MulPs(c.xmm[2], c.xmm[1]);  // 00067F2F mulps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 00067F32 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 00067F35 shufps xmm1, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[1]);  // 00067F39 mulps xmm3, xmm1
    c.xmm[1] = c.xmm[0];  // 00067F3C movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00067F3F shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(c.esp + 0x130u);  // 00067F43 movaps xmm0, [esp+0x130]
    MulPs(c.xmm[0], c.xmm[1]);  // 00067F4B mulps xmm0, xmm1
    AddPs(c.xmm[0], c.xmm[3]);  // 00067F4E addps xmm0, xmm3
    c.edi = c.eax;  // 00067F51 mov edi, eax
    AddPs(c.xmm[0], c.xmm[2]);  // 00067F53 addps xmm0, xmm2
    c.ecx = 0x10u;  // 00067F56 mov ecx, 0x10
    c.esi = c.esp + 0x160u;  // 00067F5B lea esi, [esp+0x160]
    M128(c.esp + 0x190u) = c.xmm[0];  // 00067F62 movaps [esp+0x190], xmm0
    x86_rep_movs(c, kernel::g_base, 4);  // 00067F6A rep movsd
    c.ecx = R32(c.esp + 0x14u);  // 00067F6C mov ecx, [esp+0x14]
    c.eax = R32(c.ebx + 0x10u);  // 00067F70 mov eax, [ebx+0x10]
    c.xmm[3] = M128(0x7BDCE0u);  // 00067F73 movaps xmm3, [0x007BDCE0]
    c.ecx = c.ecx + 0x40u;  // 00067F7A add ecx, 0x40
    c.edx = c.edx + 1u;  // 00067F7D inc edx
    W32(c.esp + 0x14u, c.ecx);  // 00067F7E mov [esp+0x14], ecx
    if (c.edx < c.eax) goto loc_00067DF7;  // 00067F84 jb 0x00067DF7
loc_00067F8A:
    LoadSS(c, 0, R32(c.ebx + 0x30u));  // 00067F8A movss xmm0, dword ptr [ebx+0x30]
    c.edx = c.ebx + 0x20u;  // 00067F8F lea edx, [ebx+0x20]
    c.eax = R32(c.edx);  // 00067F92 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 00067F94 mov ecx, [edx+0x04]
    W32(c.esp + 0xA0u, c.eax);  // 00067F97 mov [esp+0xA0], eax
    c.eax = R32(c.edx + 0x8u);  // 00067F9E mov eax, [edx+0x08]
    W32(c.esp + 0xA4u, c.ecx);  // 00067FA1 mov [esp+0xA4], ecx
    c.ecx = R32(c.edx + 0xCu);  // 00067FA8 mov ecx, [edx+0x0C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00067FAB shufps xmm0, xmm0, 0x00
    W32(c.esp + 0xA8u, c.eax);  // 00067FAF mov [esp+0xA8], eax
    W32(c.esp + 0xACu, c.ecx);  // 00067FB6 mov [esp+0xAC], ecx
    c.xmm[1] = M128(c.esp + 0xA0u);  // 00067FBD movaps xmm1, [esp+0xA0]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 00067FC5 shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[1];  // 00067FC9 movaps xmm2, xmm1
    SubPs(c.xmm[2], c.xmm[0]);  // 00067FCC subps xmm2, xmm0
    { X86Xmm v = c.xmm[5]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_min(a, b); } }  // 00067FCF minps xmm2, xmm5
    AddPs(c.xmm[0], c.xmm[1]);  // 00067FD2 addps xmm0, xmm1
    { X86Xmm v = c.xmm[6]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_max(a, b); } }  // 00067FD5 maxps xmm0, xmm6
    M128(c.esp + 0x40u) = c.xmm[2];  // 00067FD8 movaps [esp+0x40], xmm2
    c.xmm[5] = M128(c.esp + 0x40u);  // 00067FDD movaps xmm5, [esp+0x40]
    M128(c.esp + 0x80u) = c.xmm[0];  // 00067FE2 movaps [esp+0x80], xmm0
    c.xmm[6] = M128(c.esp + 0x80u);  // 00067FEA movaps xmm6, [esp+0x80]
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 00067FF2 mov byte ptr [esp+0x13], 0x01
    goto loc_00068008;  // 00067FF7 jmp 0x00068008
loc_00067FF9:
    c.eax = c.eax | 0x10000u;  // 00067FF9 or eax, 0x10000
    W32(c.ebx + 0x4u, c.eax);  // 00067FFE mov [ebx+0x04], eax
    c.xmm[3] = M128(0x7BDCE0u);  // 00068001 movaps xmm3, [0x007BDCE0]
loc_00068008:
    c.eax = R32(c.ebx + 0x18u);  // 00068008 mov eax, [ebx+0x18]
    c.esi = 0u;  // 0006800B xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00068058;  // 0006800F jbe 0x00068058
    c.eax = R32(c.ebx + 0x1Cu);  // 00068011 mov eax, [ebx+0x1C]
    c.edi = R32(c.ebp + 0xCu);  // 00068014 mov edi, [ebp+0x0C]
loc_00068017:
    c.edx = R32(c.eax + c.esi * 8);  // 00068017 mov edx, [eax+esi*8]
    Push(c, c.edi);  // 0006801A push edi
    Push(c, c.edx);  // 0006801B push edx
    CallAt(c, 0x000674C0, 0x00068021);  // 0006801C call 0x000674C0
    c.ecx = R32(c.ebx + 0x1Cu);  // 00068021 mov ecx, [ebx+0x1C]
    W32(c.ecx + c.esi * 8, c.eax);  // 00068024 mov [ecx+esi*8], eax
    c.eax = R32(c.ebx + 0x1Cu);  // 00068027 mov eax, [ebx+0x1C]
    c.ecx = R32(c.eax + c.esi * 8);  // 0006802A mov ecx, [eax+esi*8]
    c.esp = c.esp + 0x8u;  // 0006802D add esp, 0x08
    if (c.ecx == 0) {  // 00068032 jnz 0x0006803C
        c.ecx = R32(c.ebx + 0x18u);  // 00068034 mov ecx, [ebx+0x18]
        c.esi = c.esi - 1u;  // 00068037 dec esi
        c.ecx = c.ecx - 1u;  // 00068038 dec ecx
        W32(c.ebx + 0x18u, c.ecx);  // 00068039 mov [ebx+0x18], ecx
    }
    c.ecx = R32(c.ebx + 0x18u);  // 0006803C mov ecx, [ebx+0x18]
    c.esi = c.esi + 1u;  // 0006803F inc esi
    if (c.esi < c.ecx) goto loc_00068017;  // 00068042 jb 0x00068017
    c.xmm[3] = M128(0x7BDCE0u);  // 00068044 movaps xmm3, [0x007BDCE0]
    c.xmm[6] = M128(c.esp + 0x80u);  // 0006804B movaps xmm6, [esp+0x80]
    c.xmm[5] = M128(c.esp + 0x40u);  // 00068053 movaps xmm5, [esp+0x40]
loc_00068058:
    c.ebx = R32(c.ebx + 0x38u);  // 00068058 mov ebx, [ebx+0x38]
    if (c.ebx != 0) goto loc_00067DD0;  // 0006805D jnz 0x00067DD0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00068063 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_00068176;  // 00068069 jz 0x00068176
    LoadSS(c, 1, R32(0x83EB24u));  // 0006806F movss xmm1, dword ptr [0x0083EB24]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 00068077 shufps xmm1, xmm1, 0x00
    c.xmm[0] = c.xmm[5];  // 0006807B movaps xmm0, xmm5
    AddPs(c.xmm[0], c.xmm[6]);  // 0006807E addps xmm0, xmm6
    MulPs(c.xmm[0], c.xmm[1]);  // 00068081 mulps xmm0, xmm1
    M128(c.esp + 0x70u) = c.xmm[0];  // 00068084 movaps [esp+0x70], xmm0
    SubPs(c.xmm[0], c.xmm[5]);  // 00068089 subps xmm0, xmm5
    MulPs(c.xmm[0], c.xmm[0]);  // 0006808C mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 0006808F movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 00068092 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00068095 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 00068099 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0006809D addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000680A1 addss xmm0, xmm1
    c.xmm[1] = M128(0x7BDD40u);  // 000680A5 movaps xmm1, [0x007BDD40]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    M128(c.esp + 0xA0u) = c.xmm[0];  // 000680AF movaps [esp+0xA0], xmm0
    if (!((fa < fb || fa > fb))) {  // 000680B7 jnz 0x000680E7
        c.edx = R32(c.esp + 0xA0u);  // 000680B9 mov edx, [esp+0xA0]
        c.eax = R32(c.esp + 0xA4u);  // 000680C0 mov eax, [esp+0xA4]
        c.ecx = R32(c.esp + 0xA8u);  // 000680C7 mov ecx, [esp+0xA8]
        W32(c.esp + 0x20u, c.edx);  // 000680CE mov [esp+0x20], edx
        c.edx = R32(c.esp + 0xACu);  // 000680D2 mov edx, [esp+0xAC]
        W32(c.esp + 0x24u, c.eax);  // 000680D9 mov [esp+0x24], eax
        W32(c.esp + 0x28u, c.ecx);  // 000680DD mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 000680E1 mov [esp+0x2C], edx
        goto loc_00068125;  // 000680E5 jmp 0x00068125
    }
    c.xmm[2] = M128(0x7BDD30u);  // 000680E7 movaps xmm2, [0x007BDD30]
    M128(c.esp + 0x40u) = c.xmm[0];  // 000680EE movaps [esp+0x40], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 000680F3 rsqrtss xmm1, xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 000680F7 movss [esp+0x40], xmm1
    c.xmm[1] = M128(c.esp + 0x40u);  // 000680FD movaps xmm1, [esp+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00068102 mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 00068106 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00068109 mulss xmm3, xmm1
    c.xmm[1] = M128(0x7BDD20u);  // 0006810D movaps xmm1, [0x007BDD20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 00068114 subss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00068118 mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0006811C mulss xmm1, xmm2
    M128(c.esp + 0x20u) = c.xmm[1];  // 00068120 movaps [esp+0x20], xmm1
loc_00068125:
    c.eax = R32(c.ebp + 0xCu);  // 00068125 mov eax, [ebp+0x0C]
    c.eax = R32(c.eax + 0x138u);  // 00068128 mov eax, [eax+0x138]
    if (c.eax == 0) goto loc_00068176;  // 00068130 jz 0x00068176
    c.edx = R32(c.esp + 0x7Cu);  // 00068132 mov edx, [esp+0x7C]
    c.esi = R32(c.esp + 0x78u);  // 00068136 mov esi, [esp+0x78]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0006813A movss xmm0, dword ptr [esp+0x20]
loc_00068140:
    c.ecx = R32(c.eax + 0x4u);  // 00068140 mov ecx, [eax+0x04]
    if ((c.ecx & 0x10000u) == 0) {  // 00068149 jnz 0x0006816F
        c.ebx = R32(c.esp + 0x70u);  // 0006814B mov ebx, [esp+0x70]
        c.edi = c.eax + 0x20u;  // 0006814F lea edi, [eax+0x20]
        W32(c.edi, c.ebx);  // 00068152 mov [edi], ebx
        c.ebx = R32(c.esp + 0x74u);  // 00068154 mov ebx, [esp+0x74]
        W32(c.edi + 0x4u, c.ebx);  // 00068158 mov [edi+0x04], ebx
        W32(c.edi + 0x8u, c.esi);  // 0006815B mov [edi+0x08], esi
        c.ecx = c.ecx | 0x10000u;  // 0006815E or ecx, 0x10000
        W32(c.edi + 0xCu, c.edx);  // 00068164 mov [edi+0x0C], edx
        W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 00068167 movss [eax+0x30], xmm0
        W32(c.eax + 0x4u, c.ecx);  // 0006816C mov [eax+0x04], ecx
    }
    c.eax = R32(c.eax + 0x38u);  // 0006816F mov eax, [eax+0x38]
    if (c.eax != 0) goto loc_00068140;  // 00068174 jnz 0x00068140
loc_00068176:
    c.ecx = R32(c.ebp + 0xCu);  // 00068176 mov ecx, [ebp+0x0C]
    c.eax = R32(c.esp + 0x1Cu);  // 00068179 mov eax, [esp+0x1C]
    c.edx = R32(c.ecx + 0x124u);  // 0006817D mov edx, [ecx+0x124]
    c.edi = Pop(c);  // 00068183 pop edi
    c.esi = Pop(c);  // 00068184 pop esi
    W32(c.eax + 0x10u, c.edx);  // 00068185 mov [eax+0x10], edx
    SetLow8(c.eax, 0x1u);  // 00068188 mov al, 0x01
    c.ebx = Pop(c);  // 0006818A pop ebx
    c.esp = c.ebp;  // 0006818B mov esp, ebp
    c.ebp = Pop(c);  // 0006818D pop ebp
    return Ret(c);  // 0006818E ret
}

// nglScaleMeshMatrix (00068680)
// nglScaleMeshMatrix: the largest of the scale's (+0x10 of the second matrix) absolute x, y, z (by the game's maxps
// order) to *out, and the static matrix 0x902af0 (its guard bit at 0x902b30) the first matrix with its rows times the
// scale's x, y and z, its last row kept; eax the static matrix
void nglScaleMeshMatrix(X86Context& c) {
    Push(c, c.ebp);  // 00068680 push ebp
    c.ebp = c.esp;  // 00068681 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00068683 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 00068686 sub esp, 0x74
    c.eax = R32(c.ebp + 0xCu);  // 00068689 mov eax, [ebp+0x0C]
    c.xmm[0] = M128(0x7BDCE0u);  // 0006868C movaps xmm0, [0x007BDCE0]
    c.eax = c.eax + 0x10u;  // 00068693 add eax, 0x10
    c.edx = c.eax;  // 00068696 mov edx, eax
    c.eax = R32(c.edx);  // 00068698 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0006869A mov ecx, [edx+0x04]
    Push(c, c.ebx);  // 0006869D push ebx
    SetLow8(c.ebx, uint32_t(R8(0x902B30u)));  // 0006869E mov bl, byte ptr [0x00902B30]
    Push(c, c.esi);  // 000686A4 push esi
    c.esi = R32(c.edx + 0x8u);  // 000686A5 mov esi, [edx+0x08]
    Push(c, c.edi);  // 000686A8 push edi
    c.edi = R32(c.edx + 0xCu);  // 000686A9 mov edi, [edx+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000686AC mov edx, [ebp+0x10]
    W32(c.esp + 0x10u, c.eax);  // 000686AF mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.ecx);  // 000686B3 mov [esp+0x14], ecx
    W32(c.esp + 0x18u, c.esi);  // 000686B7 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.edi);  // 000686BB mov [esp+0x1C], edi
    c.xmm[2] = M128(c.esp + 0x10u);  // 000686BF movaps xmm2, [esp+0x10]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[0].u[i], b = v.u[i]; c.xmm[0].u[i] = ~a & b; } }  // 000686C4 andnps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000686C7 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000686CA shufps xmm1, xmm0, 0xAA
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 000686CE maxps xmm1, xmm0
    c.xmm[3] = c.xmm[1];  // 000686D1 movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0x55u);  // 000686D4 shufps xmm3, xmm1, 0x55
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[3].f[i], b = v.f[i]; (void)a; c.xmm[3].f[i] = sse_max(a, b); } }  // 000686D8 maxps xmm3, xmm0
    M128(c.esp + 0x40u) = c.xmm[3];  // 000686DB movaps [esp+0x40], xmm3
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 000686E0 movss xmm0, dword ptr [esp+0x40]
    W32(c.edx, c.xmm[0].u[0]);  // 000686E6 movss [edx], xmm0
    c.edx = 0x1u;  // 000686EA mov edx, 0x01
    if (((c.edx & 0xFF) & (c.ebx & 0xFF)) == 0) {  // 000686F1 jnz 0x000686F9
        W32(0x902B30u, R32(0x902B30u) | c.edx);  // 000686F3 or [0x00902B30], edx
    }
    W32(c.esp + 0x44u, c.ecx);  // 000686F9 mov [esp+0x44], ecx
    W32(c.esp + 0x40u, c.eax);  // 000686FD mov [esp+0x40], eax
    c.eax = R32(c.ebp + 0x8u);  // 00068701 mov eax, [ebp+0x08]
    W32(c.esp + 0x48u, c.esi);  // 00068704 mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.edi);  // 00068708 mov [esp+0x4C], edi
    c.ecx = c.eax;  // 0006870C mov ecx, eax
    c.edx = R32(c.ecx);  // 0006870E mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 00068710 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 00068714 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 00068717 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 0006871B mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0006871E mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 00068721 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 00068725 mov [esp+0x1C], ecx
    c.xmm[1] = M128(c.esp + 0x10u);  // 00068729 movaps xmm1, [esp+0x10]
    c.edx = c.eax + 0x10u;  // 0006872E lea edx, [eax+0x10]
    c.ecx = R32(c.edx);  // 00068731 mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 00068733 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00068737 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0006873A mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0006873E mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 00068741 mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 00068744 mov [esp+0x18], ecx
    W32(c.esp + 0x1Cu, c.edx);  // 00068748 mov [esp+0x1C], edx
    c.ecx = c.eax + 0x20u;  // 0006874C lea ecx, [eax+0x20]
    c.edx = R32(c.ecx);  // 0006874F mov edx, [ecx]
    c.xmm[0] = c.xmm[2];  // 00068751 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0x00u);  // 00068754 shufps xmm0, xmm2, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 00068758 mulps xmm1, xmm0
    M128(c.esp + 0x20u) = c.xmm[1];  // 0006875B movaps [esp+0x20], xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 00068760 movaps xmm1, [esp+0x10]
    W32(c.esp + 0x10u, c.edx);  // 00068765 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 00068769 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0006876C mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 00068770 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 00068773 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 00068776 mov [esp+0x1C], ecx
    c.ecx = R32(c.esp + 0x24u);  // 0006877A mov ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.edx);  // 0006877E mov [esp+0x18], edx
    c.edx = R32(c.esp + 0x20u);  // 00068782 mov edx, [esp+0x20]
    W32(c.esp + 0x54u, c.ecx);  // 00068786 mov [esp+0x54], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0006878A mov ecx, [esp+0x2C]
    W32(c.esp + 0x50u, c.edx);  // 0006878E mov [esp+0x50], edx
    c.edx = R32(c.esp + 0x28u);  // 00068792 mov edx, [esp+0x28]
    W32(c.esp + 0x5Cu, c.ecx);  // 00068796 mov [esp+0x5C], ecx
    W32(c.esp + 0x58u, c.edx);  // 0006879A mov [esp+0x58], edx
    c.xmm[0] = c.xmm[2];  // 0006879E movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0x55u);  // 000687A1 shufps xmm0, xmm2, 0x55
    MulPs(c.xmm[1], c.xmm[0]);  // 000687A5 mulps xmm1, xmm0
    M128(c.esp + 0x30u) = c.xmm[1];  // 000687A8 movaps [esp+0x30], xmm1
    c.ecx = R32(c.esp + 0x34u);  // 000687AD mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x30u);  // 000687B1 mov edx, [esp+0x30]
    c.xmm[1] = M128(c.esp + 0x10u);  // 000687B5 movaps xmm1, [esp+0x10]
    W32(c.esp + 0x64u, c.ecx);  // 000687BA mov [esp+0x64], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 000687BE mov ecx, [esp+0x3C]
    W32(c.esp + 0x60u, c.edx);  // 000687C2 mov [esp+0x60], edx
    c.edx = R32(c.esp + 0x38u);  // 000687C6 mov edx, [esp+0x38]
    W32(c.esp + 0x6Cu, c.ecx);  // 000687CA mov [esp+0x6C], ecx
    c.xmm[0] = c.xmm[2];  // 000687CE movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0xAAu);  // 000687D1 shufps xmm0, xmm2, 0xAA
    W32(c.esp + 0x68u, c.edx);  // 000687D5 mov [esp+0x68], edx
    MulPs(c.xmm[1], c.xmm[0]);  // 000687D9 mulps xmm1, xmm0
    M128(c.esp + 0x10u) = c.xmm[1];  // 000687DC movaps [esp+0x10], xmm1
    c.ecx = R32(c.esp + 0x14u);  // 000687E1 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 000687E5 mov edx, [esp+0x10]
    W32(c.esp + 0x74u, c.ecx);  // 000687E9 mov [esp+0x74], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 000687ED mov ecx, [esp+0x1C]
    W32(c.esp + 0x70u, c.edx);  // 000687F1 mov [esp+0x70], edx
    c.edx = R32(c.esp + 0x18u);  // 000687F5 mov edx, [esp+0x18]
    W32(c.esp + 0x7Cu, c.ecx);  // 000687F9 mov [esp+0x7C], ecx
    W32(c.esp + 0x78u, c.edx);  // 000687FD mov [esp+0x78], edx
    c.eax = c.eax + 0x30u;  // 00068801 add eax, 0x30
    c.ecx = 0xCu;  // 00068804 mov ecx, 0x0C
    c.esi = c.esp + 0x50u;  // 00068809 lea esi, [esp+0x50]
    c.edi = 0x902AF0u;  // 0006880D mov edi, 0x902AF0
    x86_rep_movs(c, kernel::g_base, 4);  // 00068812 rep movsd
    c.edx = R32(c.eax);  // 00068814 mov edx, [eax]
    W32(0x902B20u, c.edx);  // 00068816 mov [0x00902B20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0006881C mov ecx, [eax+0x04]
    W32(0x902B24u, c.ecx);  // 0006881F mov [0x00902B24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00068825 mov edx, [eax+0x08]
    c.edi = Pop(c);  // 00068828 pop edi
    W32(0x902B28u, c.edx);  // 00068829 mov [0x00902B28], edx
    c.eax = R32(c.eax + 0xCu);  // 0006882F mov eax, [eax+0x0C]
    c.esi = Pop(c);  // 00068832 pop esi
    W32(0x902B2Cu, c.eax);  // 00068833 mov [0x00902B2C], eax
    c.eax = 0x902AF0u;  // 00068838 mov eax, 0x902AF0
    c.ebx = Pop(c);  // 0006883D pop ebx
    c.esp = c.ebp;  // 0006883E mov esp, ebp
    c.ebp = Pop(c);  // 00068840 pop ebp
    return Ret(c);  // 00068841 ret
}

// nglTexture_Lock (0006A820)
// a texture locked (the D3D surface +0x30 locked into +0x1c with the given flags); a swizzled texture (+4 bit 8)
// also has its size (+0x10, +0x14) handed to the swizzler at 0x902b38. al 1; eax's upper bytes as the game's code
// leaves them
void nglTexture_Lock(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0006A820 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0006A824 push esi
    c.esi = R32(c.esp + 0x8u);  // 0006A825 mov esi, [esp+0x08]
    c.edx = R32(c.esi + 0x30u);  // 0006A829 mov edx, [esi+0x30]
    Push(c, c.eax);  // 0006A82C push eax
    Push(c, 0x0u);  // 0006A82D push 0x00
    c.ecx = c.esi + 0x1Cu;  // 0006A82F lea ecx, [esi+0x1C]
    Push(c, c.ecx);  // 0006A832 push ecx
    Push(c, 0x0u);  // 0006A833 push 0x00
    Push(c, c.edx);  // 0006A835 push edx
    CallAt(c, 0x003EBD40, 0x0006A83B);  // 0006A836 call 0x003EBD40
    c.eax = R32(c.esi + 0x4u);  // 0006A83B mov eax, [esi+0x04]
    if ((((c.eax >> 8) & 0xFF) & 0x1u) != 0) {  // 0006A841 jz 0x0006A857
        c.eax = R32(c.esi + 0x14u);  // 0006A843 mov eax, [esi+0x14]
        c.ecx = R32(c.esi + 0x10u);  // 0006A846 mov ecx, [esi+0x10]
        Push(c, 0x0u);  // 0006A849 push 0x00
        Push(c, c.eax);  // 0006A84B push eax
        Push(c, c.ecx);  // 0006A84C push ecx
        c.ecx = 0x902B38u;  // 0006A84D mov ecx, 0x902B38
        CallAt(c, 0x003F9A3E, 0x0006A857);  // 0006A852 call 0x003F9A3E
    }
    SetLow8(c.eax, 0x1u);  // 0006A857 mov al, 0x01
    c.esi = Pop(c);  // 0006A859 pop esi
    return Ret(c);  // 0006A85A ret
}

// nglTextureSetPixel (0006A900)
// nglTextureSetPixel: one byte of a swizzled texture (its bits at +0x20) set: x and y spread over the swizzle masks
// (0x00902b44, 0x00902b48), each kept masked (0x00902b50, 0x00902b54), their sum the byte's offset. The game shifts y
// in its first argument's slot (`slot`) as it goes
void nglTextureSetPixel(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0006A900 mov eax, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 0006A904 mov edx, [esp+0x08]
    Push(c, c.ebx);  // 0006A908 push ebx
    c.ebx = R32(c.eax + 0x20u);  // 0006A909 mov ebx, [eax+0x20]
    Push(c, c.esi);  // 0006A90C push esi
    Push(c, c.edi);  // 0006A90D push edi
    c.edi = R32(0x902B44u);  // 0006A90E mov edi, [0x00902B44]
    c.eax = 0x1u;  // 0006A914 mov eax, 0x01
    c.ecx = 0u;  // 0006A919 xor ecx, ecx
    if (c.edi < c.eax) goto loc_0006A934;  // 0006A91D jb 0x0006A934
loc_0006A920:
    if ((c.eax & c.edi) != 0) {  // 0006A922 jz 0x0006A92C
        c.esi = c.eax;  // 0006A924 mov esi, eax
        c.esi = c.esi & c.edx;  // 0006A926 and esi, edx
        c.ecx = c.ecx | c.esi;  // 0006A928 or ecx, esi
        goto loc_0006A92E;  // 0006A92A jmp 0x0006A92E
    }
    c.edx = c.edx << 1u;  // 0006A92C shl edx, 0x01
loc_0006A92E:
    c.eax = c.eax << 1u;  // 0006A92E shl eax, 0x01
    if (c.eax <= c.edi) goto loc_0006A920;  // 0006A932 jbe 0x0006A920
loc_0006A934:
    c.edx = R32(c.esp + 0x18u);  // 0006A934 mov edx, [esp+0x18]
    W32(c.esp + 0x10u, c.edx);  // 0006A938 mov [esp+0x10], edx
    c.edx = R32(0x902B48u);  // 0006A93C mov edx, [0x00902B48]
    c.esi = 0x1u;  // 0006A942 mov esi, 0x01
    c.eax = 0u;  // 0006A947 xor eax, eax
    if (c.edx < c.esi) goto loc_0006A969;  // 0006A94B jb 0x0006A969
    Push(c, c.ebp);  // 0006A94D push ebp
    // 0006A94E mov edi, edi (filler)
loc_0006A950:
    if ((c.esi & c.edx) != 0) {  // 0006A952 jz 0x0006A95E
        c.ebp = c.esi;  // 0006A954 mov ebp, esi
        c.ebp = c.ebp & R32(c.esp + 0x14u);  // 0006A956 and ebp, [esp+0x14]
        c.eax = c.eax | c.ebp;  // 0006A95A or eax, ebp
        goto loc_0006A962;  // 0006A95C jmp 0x0006A962
    }
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) << 1u);  // 0006A95E shl dword ptr [esp+0x14], 0x01
loc_0006A962:
    c.esi = c.esi << 1u;  // 0006A962 shl esi, 0x01
    if (c.esi <= c.edx) goto loc_0006A950;  // 0006A966 jbe 0x0006A950
    c.ebp = Pop(c);  // 0006A968 pop ebp
loc_0006A969:
    c.eax = 0u - c.eax;  // 0006A969 neg eax
    c.ecx = 0u - c.ecx;  // 0006A96B neg ecx
    c.ecx = c.ecx & c.edi;  // 0006A96D and ecx, edi
    c.eax = c.eax & c.edx;  // 0006A96F and eax, edx
    c.eax = 0u - c.eax;  // 0006A971 neg eax
    c.ecx = 0u - c.ecx;  // 0006A973 neg ecx
    c.ecx = c.ecx & c.edi;  // 0006A975 and ecx, edi
    c.eax = c.eax & c.edx;  // 0006A977 and eax, edx
    W32(0x902B54u, c.eax);  // 0006A979 mov [0x00902B54], eax
    W32(0x902B50u, c.ecx);  // 0006A97E mov [0x00902B50], ecx
    c.eax = c.eax | c.ecx;  // 0006A984 or eax, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Cu)));  // 0006A986 mov cl, byte ptr [esp+0x1C]
    c.edi = Pop(c);  // 0006A98A pop edi
    c.esi = Pop(c);  // 0006A98B pop esi
    W8(c.eax + c.ebx * 1, uint8_t((c.ecx & 0xFF)));  // 0006A98C mov byte ptr [eax+ebx*1], cl
    c.ebx = Pop(c);  // 0006A98F pop ebx
    return Ret(c);  // 0006A990 ret
}

// nglFlushDebugLineBatch (0006BF70)
// nglFlushDebugLineBatch: eax the scene (0 without a batch), ecx the scene and edx the old list head
void nglFlushDebugLineBatch(X86Context& c) {
    c.eax = R32(0x902CA0u);  // 0006BF70 mov eax, [0x00902CA0]
    if (c.eax != 0) {  // 0006BF77 jz 0x0006BFF4
        c.ecx = R32(0x90259Cu);  // 0006BF79 mov ecx, [0x0090259C]
        SetLow8(c.edx, uint32_t(R8(c.ecx + 0x3B8u)));  // 0006BF7F mov dl, byte ptr [ecx+0x3B8]
        if ((c.edx & 0xFF) != 0) {  // 0006BF87 jz 0x0006BF98
            Push(c, 0x0u);  // 0006BF89 push 0x00
            CallAt(c, 0x0005FC90, 0x0006BF90);  // 0006BF8B call 0x0005FC90
            c.eax = R32(0x902CA0u);  // 0006BF90 mov eax, [0x00902CA0]
            c.esp = c.esp + 0x4u;  // 0006BF95 add esp, 0x04
        }
        c.edx = R32(0x902CA4u);  // 0006BF98 mov edx, [0x00902CA4]
        c.ecx = R32(0x8A2F08u);  // 0006BF9E mov ecx, [0x008A2F08]
        W32(c.eax + 0x14u, c.edx);  // 0006BFA4 mov [eax+0x14], edx
        c.edx = R32(0x8A2F0Cu);  // 0006BFA7 mov edx, [0x008A2F0C]
        W32(c.eax + 0x18u, c.ecx);  // 0006BFAD mov [eax+0x18], ecx
        W32(c.eax + 0x1Cu, c.edx);  // 0006BFB0 mov [eax+0x1C], edx
        W32(c.eax + 0x8u, 0xFFFFFFFFu);  // 0006BFB3 mov dword ptr [eax+0x08], 0xFFFFFFFF
        c.ecx = R32(0x90259Cu);  // 0006BFBA mov ecx, [0x0090259C]
        c.edx = R32(c.ecx + 0x304u);  // 0006BFC0 mov edx, [ecx+0x304]
        W32(c.eax + 0x4u, c.edx);  // 0006BFC6 mov [eax+0x04], edx
        c.ecx = R32(0x90259Cu);  // 0006BFC9 mov ecx, [0x0090259C]
        W32(c.ecx + 0x304u, c.eax);  // 0006BFCF mov [ecx+0x304], eax
        c.eax = R32(0x90259Cu);  // 0006BFD5 mov eax, [0x0090259C]
        W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 0006BFDA inc [eax+0x30C]
        W32(0x902CA0u, 0x0u);  // 0006BFE0 mov dword ptr [0x00902CA0], 0x00
        W32(0x902CA4u, 0x0u);  // 0006BFEA mov dword ptr [0x00902CA4], 0x00
    }
    return Ret(c);  // 0006BFF4 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001D280) { decomp::exact::nglMeshBuilder_AddStrip(ctx); }
DECOMP_FUNC(00047E20) { decomp::exact::StateCacheSetter(ctx); }
DECOMP_FUNC(00047E50) { decomp::exact::StateCacheSetter_00047E50(ctx); }
DECOMP_FUNC(00048FD0) { decomp::exact::StateCacheSetter_00048FD0(ctx); }
DECOMP_FUNC(00049000) { decomp::exact::StateCacheSetter_00049000(ctx); }
DECOMP_FUNC(00049030) { decomp::exact::StateCacheSetter_00049030(ctx); }
DECOMP_FUNC(00049750) { decomp::exact::nglNode_GetWorldInverse(ctx); }
DECOMP_FUNC(00055A60) { decomp::exact::Map_EmptyKey(ctx); }
DECOMP_FUNC(00067950) { decomp::exact::nglParseMesh(ctx); }
DECOMP_FUNC(00068680) { decomp::exact::nglScaleMeshMatrix(ctx); }
DECOMP_FUNC(0006A820) { decomp::exact::nglTexture_Lock(ctx); }
DECOMP_FUNC(0006A900) { decomp::exact::nglTextureSetPixel(ctx); }
DECOMP_FUNC(0006BF70) { decomp::exact::nglFlushDebugLineBatch(ctx); }
