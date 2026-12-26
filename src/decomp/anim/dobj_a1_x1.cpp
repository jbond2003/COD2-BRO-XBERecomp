// anim/dobj: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// BoneMatrix_Load (0029C790)
// BoneMatrix_Load (source in eax, destination in ecx): the four rows of a bone matrix (x y z, 16 bytes apart) into
// four 16-byte rows {x, y, z, x}. The game leaves the last row in xmm0, its z and y in xmm1 and xmm2, its z in eax,
// its x in edx and the last row's address in ecx
void BoneMatrix_Load(X86Context& c) {
    Push(c, c.ebp);  // 0029C790 push ebp
    c.ebp = c.esp;  // 0029C791 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0029C793 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 0029C796 sub esp, 0x1C
    LoadSS(c, 0, R32(c.eax));  // 0029C799 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0029C79D movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 0029C7A2 movss xmm2, dword ptr [eax+0x04]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0029C7A7 movss [esp+0x18], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0029C7AD movss [esp+0x0C], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0029C7B3 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0029C7B9 movss [esp+0x10], xmm2
    c.xmm[0] = M128(c.esp + 0xCu);  // 0029C7BF movaps xmm0, [esp+0x0C]
    M128(c.ecx) = c.xmm[0];  // 0029C7C4 movups [ecx], xmm0
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 0029C7C7 movss xmm0, dword ptr [eax+0x10]
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 0029C7CC movss xmm1, dword ptr [eax+0x18]
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 0029C7D1 movss xmm2, dword ptr [eax+0x14]
    Push(c, c.esi);  // 0029C7D6 push esi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0029C7D7 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0029C7DD movss [esp+0x10], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0029C7E3 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0029C7E9 movss [esp+0x14], xmm2
    c.xmm[0] = M128(c.esp + 0x10u);  // 0029C7EF movaps xmm0, [esp+0x10]
    M128(c.esp + 0x10u) = c.xmm[0];  // 0029C7F4 movaps [esp+0x10], xmm0
    c.esi = R32(c.esp + 0x10u);  // 0029C7F9 mov esi, [esp+0x10]
    c.edx = c.ecx + 0x10u;  // 0029C7FD lea edx, [ecx+0x10]
    W32(c.edx, c.esi);  // 0029C800 mov [edx], esi
    c.esi = R32(c.esp + 0x14u);  // 0029C802 mov esi, [esp+0x14]
    W32(c.edx + 0x4u, c.esi);  // 0029C806 mov [edx+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 0029C809 mov esi, [esp+0x18]
    W32(c.edx + 0x8u, c.esi);  // 0029C80D mov [edx+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 0029C810 mov esi, [esp+0x1C]
    W32(c.edx + 0xCu, c.esi);  // 0029C814 mov [edx+0x0C], esi
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 0029C817 movss xmm0, dword ptr [eax+0x20]
    LoadSS(c, 1, R32(c.eax + 0x28u));  // 0029C81C movss xmm1, dword ptr [eax+0x28]
    LoadSS(c, 2, R32(c.eax + 0x24u));  // 0029C821 movss xmm2, dword ptr [eax+0x24]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0029C826 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0029C82C movss [esp+0x10], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0029C832 movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0029C838 movss [esp+0x14], xmm2
    c.xmm[0] = M128(c.esp + 0x10u);  // 0029C83E movaps xmm0, [esp+0x10]
    M128(c.esp + 0x10u) = c.xmm[0];  // 0029C843 movaps [esp+0x10], xmm0
    c.esi = R32(c.esp + 0x10u);  // 0029C848 mov esi, [esp+0x10]
    c.edx = c.ecx + 0x20u;  // 0029C84C lea edx, [ecx+0x20]
    W32(c.edx, c.esi);  // 0029C84F mov [edx], esi
    c.esi = R32(c.esp + 0x14u);  // 0029C851 mov esi, [esp+0x14]
    W32(c.edx + 0x4u, c.esi);  // 0029C855 mov [edx+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 0029C858 mov esi, [esp+0x18]
    W32(c.edx + 0x8u, c.esi);  // 0029C85C mov [edx+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 0029C85F mov esi, [esp+0x1C]
    W32(c.edx + 0xCu, c.esi);  // 0029C863 mov [edx+0x0C], esi
    LoadSS(c, 0, R32(c.eax + 0x30u));  // 0029C866 movss xmm0, dword ptr [eax+0x30]
    LoadSS(c, 1, R32(c.eax + 0x38u));  // 0029C86B movss xmm1, dword ptr [eax+0x38]
    LoadSS(c, 2, R32(c.eax + 0x34u));  // 0029C870 movss xmm2, dword ptr [eax+0x34]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0029C875 movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0029C87B movss [esp+0x18], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0029C881 movss [esp+0x14], xmm2
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0029C887 movss [esp+0x10], xmm0
    c.xmm[0] = M128(c.esp + 0x10u);  // 0029C88D movaps xmm0, [esp+0x10]
    M128(c.esp + 0x10u) = c.xmm[0];  // 0029C892 movaps [esp+0x10], xmm0
    c.eax = R32(c.esp + 0x10u);  // 0029C897 mov eax, [esp+0x10]
    c.edx = R32(c.esp + 0x14u);  // 0029C89B mov edx, [esp+0x14]
    c.ecx = c.ecx + 0x30u;  // 0029C89F add ecx, 0x30
    W32(c.ecx, c.eax);  // 0029C8A2 mov [ecx], eax
    c.eax = R32(c.esp + 0x18u);  // 0029C8A4 mov eax, [esp+0x18]
    W32(c.ecx + 0x4u, c.edx);  // 0029C8A8 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0029C8AB mov edx, [esp+0x1C]
    W32(c.ecx + 0x8u, c.eax);  // 0029C8AF mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.edx);  // 0029C8B2 mov [ecx+0x0C], edx
    c.esi = Pop(c);  // 0029C8B5 pop esi
    c.esp = c.ebp;  // 0029C8B6 mov esp, ebp
    c.ebp = Pop(c);  // 0029C8B8 pop ebp
    return Ret(c);  // 0029C8B9 ret
}

// BoneMatrix_Store (0029C9E0)
// BoneMatrix_Store (destination in eax, source in ecx): x y z of four 16-byte rows into a bone matrix, the fourth
// dwords left. The game leaves the last row's z in xmm0 and edx, its w in ecx, {z, z, k, k} in xmm2 and k (16 bytes
// at 0x82ecb0) in xmm1
void BoneMatrix_Store(X86Context& c) {
    Push(c, c.ebp);  // 0029C9E0 push ebp
    c.ebp = c.esp;  // 0029C9E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0029C9E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 0029C9E6 sub esp, 0x1C
    c.xmm[1] = M128(0x82ECA0u);  // 0029C9E9 movaps xmm1, [0x0082ECA0]
    Push(c, c.esi);  // 0029C9F0 push esi
    c.edx = c.ecx;  // 0029C9F1 mov edx, ecx
    c.esi = R32(c.edx);  // 0029C9F3 mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 0029C9F5 mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 0029C9F9 mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0029C9FC mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 0029CA00 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0029CA03 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0029CA06 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.esi);  // 0029CA0A mov [esp+0x18], esi
    c.xmm[0] = M128(c.esp + 0x10u);  // 0029CA0E movaps xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 0029CA13 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0029CA16 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0029CA1A shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x10u) = c.xmm[0];  // 0029CA1E movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0029CA23 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax, c.xmm[0].u[0]);  // 0029CA29 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0029CA2D movss xmm0, dword ptr [esp+0x14]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 0029CA33 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0029CA38 movss xmm0, dword ptr [esp+0x18]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0029CA3E movss [eax+0x08], xmm0
    c.xmm[1] = M128(0x82ECA0u);  // 0029CA43 movaps xmm1, [0x0082ECA0]
    c.edx = c.ecx + 0x10u;  // 0029CA4A lea edx, [ecx+0x10]
    c.esi = R32(c.edx);  // 0029CA4D mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 0029CA4F mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 0029CA53 mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0029CA56 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 0029CA5A mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0029CA5D mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0029CA60 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.esi);  // 0029CA64 mov [esp+0x18], esi
    c.xmm[0] = M128(c.esp + 0x10u);  // 0029CA68 movaps xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 0029CA6D movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0029CA70 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0029CA74 shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x10u) = c.xmm[0];  // 0029CA78 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0029CA7D movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 0029CA83 movss [eax+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0029CA88 movss xmm0, dword ptr [esp+0x14]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0029CA8E movss [eax+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0029CA93 movss xmm0, dword ptr [esp+0x18]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 0029CA99 movss [eax+0x18], xmm0
    c.xmm[1] = M128(0x82ECA0u);  // 0029CA9E movaps xmm1, [0x0082ECA0]
    c.edx = c.ecx + 0x20u;  // 0029CAA5 lea edx, [ecx+0x20]
    c.esi = R32(c.edx);  // 0029CAA8 mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 0029CAAA mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 0029CAAE mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0029CAB1 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 0029CAB5 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0029CAB8 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0029CABB mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.esi);  // 0029CABF mov [esp+0x18], esi
    c.xmm[0] = M128(c.esp + 0x10u);  // 0029CAC3 movaps xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 0029CAC8 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0029CACB shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0029CACF shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x10u) = c.xmm[0];  // 0029CAD3 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0029CAD8 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x20u, c.xmm[0].u[0]);  // 0029CADE movss [eax+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0029CAE3 movss xmm0, dword ptr [esp+0x14]
    W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 0029CAE9 movss [eax+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0029CAEE movss xmm0, dword ptr [esp+0x18]
    W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 0029CAF4 movss [eax+0x28], xmm0
    c.xmm[1] = M128(0x82ECB0u);  // 0029CAF9 movaps xmm1, [0x0082ECB0]
    c.ecx = c.ecx + 0x30u;  // 0029CB00 add ecx, 0x30
    c.edx = R32(c.ecx);  // 0029CB03 mov edx, [ecx]
    W32(c.esp + 0x10u, c.edx);  // 0029CB05 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x4u);  // 0029CB09 mov edx, [ecx+0x04]
    W32(c.esp + 0x14u, c.edx);  // 0029CB0C mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 0029CB10 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0029CB13 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x18u, c.edx);  // 0029CB16 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ecx);  // 0029CB1A mov [esp+0x1C], ecx
    c.xmm[0] = M128(c.esp + 0x10u);  // 0029CB1E movaps xmm0, [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 0029CB23 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[1], 0x0Au);  // 0029CB26 shufps xmm2, xmm1, 0x0A
    ShufPs(c.xmm[0], c.xmm[2], 0x84u);  // 0029CB2A shufps xmm0, xmm2, 0x84
    M128(c.esp + 0x10u) = c.xmm[0];  // 0029CB2E movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0029CB33 movss xmm0, dword ptr [esp+0x10]
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 0029CB39 movss [eax+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0029CB3E movss xmm0, dword ptr [esp+0x14]
    W32(c.eax + 0x34u, c.xmm[0].u[0]);  // 0029CB44 movss [eax+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0029CB49 movss xmm0, dword ptr [esp+0x18]
    W32(c.eax + 0x38u, c.xmm[0].u[0]);  // 0029CB4F movss [eax+0x38], xmm0
    c.esi = Pop(c);  // 0029CB54 pop esi
    c.esp = c.ebp;  // 0029CB55 mov esp, ebp
    c.ebp = Pop(c);  // 0029CB57 pop ebp
    return Ret(c);  // 0029CB58 ret
}

// XModel_FreeAnimStates (002BE7C0)
// XModel_FreeAnimStates (object in ebx): its anim states (+0x68 on, count +0x2e) released and their slots emptied,
// in its memory context. eax as the game leaves it
void XModel_FreeAnimStates(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 002BE7C0 sub esp, 0x0C
    Push(c, c.ebp);  // 002BE7C3 push ebp
    c.ebp = R32(c.ebx + 0x34u);  // 002BE7C4 mov ebp, [ebx+0x34]
    ua = c.ebp; ub = 0xFFFFFFFFu;
    Push(c, c.esi);  // 002BE7CA push esi
    Push(c, c.edi);  // 002BE7CB push edi
    W32(c.esp + 0xCu, c.ebp);  // 002BE7CC mov [esp+0x0C], ebp
    if (ua != ub) {  // 002BE7D0 jz 0x002BE7F6
        SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 002BE7D2 mov al, byte ptr [0x0095F5D0]
        c.esi = R32(0x95F638u);  // 002BE7D7 mov esi, [0x0095F638]
        c.edi = c.ebp;  // 002BE7DD mov edi, ebp
        W8(0x95F5D1u, uint8_t(0x0u));  // 002BE7DF mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t(0x1u));  // 002BE7E6 mov byte ptr [0x0095F5D0], 0x01
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 002BE7ED mov byte ptr [esp+0x14], al
        CallAt(c, 0x0028F6C0, 0x002BE7F6);  // 002BE7F1 call 0x0028F6C0
    }
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x2Eu)));  // 002BE7F6 mov al, byte ptr [ebx+0x2E]
    c.edi = 0u;  // 002BE7F9 xor edi, edi
    if (int8_t((c.eax & 0xFF)) == 0) goto loc_002BE830;  // 002BE7FD jbe 0x002BE830
    c.ebp = c.ebx + 0x68u;  // 002BE7FF lea ebp, [ebx+0x68]
loc_002BE802:
    c.esi = R32(c.ebp);  // 002BE802 mov esi, [ebp]
    if (c.esi != 0) {  // 002BE807 jz 0x002BE820
        c.ecx = c.esi;  // 002BE809 mov ecx, esi
        CallAt(c, 0x00086DA0, 0x002BE810);  // 002BE80B call 0x00086DA0
        Push(c, c.esi);  // 002BE810 push esi
        CallAt(c, 0x000939B0, 0x002BE816);  // 002BE811 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 002BE816 add esp, 0x04
        W32(c.ebp, 0x0u);  // 002BE819 mov dword ptr [ebp], 0x00
    }
    c.eax = uint32_t(R8(c.ebx + 0x2Eu));  // 002BE820 movzx eax, byte ptr [ebx+0x2E]
    c.edi = c.edi + 1u;  // 002BE824 inc edi
    c.ebp = c.ebp + 0x4u;  // 002BE825 add ebp, 0x04
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002BE802;  // 002BE82A jl 0x002BE802
    c.ebp = R32(c.esp + 0xCu);  // 002BE82C mov ebp, [esp+0x0C]
loc_002BE830:
    c.edi = Pop(c);  // 002BE830 pop edi
    c.esi = Pop(c);  // 002BE831 pop esi
    ua = c.ebp; ub = 0xFFFFFFFFu;
    c.ebp = Pop(c);  // 002BE835 pop ebp
    if (ua != ub) {  // 002BE836 jz 0x002BE857
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 002BE838 mov cl, byte ptr [esp+0x08]
        c.edx = R32(0x95F638u);  // 002BE83C mov edx, [0x0095F638]
        W8(0x95F5D1u, uint8_t(0x0u));  // 002BE842 mov byte ptr [0x0095F5D1], 0x00
        W8(0x95F5D0u, uint8_t((c.ecx & 0xFF)));  // 002BE849 mov byte ptr [0x0095F5D0], cl
        c.esp = c.esp + 0xCu;  // 002BE84F add esp, 0x0C
        return Jump(c, 0x0028C690);  // 002BE852 jmp 0x0028C690
    }
    c.esp = c.esp + 0xCu;  // 002BE857 add esp, 0x0C
    return Ret(c);  // 002BE85A ret
}

// DObj_DebugDrawAnimTrees (002C9B30)
// DObj_DebugDrawAnimTrees: an object's (edi) anim trees printed to the console: with its first slot set, the print
// (0x2ab560) started, then each set tree (the object's +0, as many as the byte +0x2e) dumped (0x2c4310) with a line count
// kept in the game's own frame
void DObj_DebugDrawAnimTrees(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 002C9B30 push ecx
    if (R32(c.edi) == 0x0u) goto loc_002C9B75;  // 002C9B34 jz 0x002C9B75
    Push(c, c.esi);  // 002C9B36 push esi
    Push(c, 0x0u);  // 002C9B37 push 0x00
    CallAt(c, 0x002AB560, 0x002C9B3E);  // 002C9B39 call 0x002AB560
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x2Eu)));  // 002C9B3E mov al, byte ptr [edi+0x2E]
    c.esp = c.esp + 0x4u;  // 002C9B41 add esp, 0x04
    c.esi = 0u;  // 002C9B44 xor esi, esi
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x4u, 0x0u);  // 002C9B48 mov dword ptr [esp+0x04], 0x00
    if (int8_t(ua) == 0) goto loc_002C9B74;  // 002C9B50 jbe 0x002C9B74
loc_002C9B52:
    c.eax = R32(c.edi + c.esi * 4);  // 002C9B52 mov eax, [edi+esi*4]
    if (c.eax != 0) {  // 002C9B57 jz 0x002C9B6B
        c.ecx = c.esp + 0x4u;  // 002C9B59 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 002C9B5D push ecx
        Push(c, 0x0u);  // 002C9B5E push 0x00
        Push(c, 0x0u);  // 002C9B60 push 0x00
        Push(c, c.eax);  // 002C9B62 push eax
        CallAt(c, 0x002C4310, 0x002C9B68);  // 002C9B63 call 0x002C4310
        c.esp = c.esp + 0x10u;  // 002C9B68 add esp, 0x10
    }
    c.edx = uint32_t(R8(c.edi + 0x2Eu));  // 002C9B6B movzx edx, byte ptr [edi+0x2E]
    c.esi = c.esi + 1u;  // 002C9B6F inc esi
    if (int32_t(c.esi) < int32_t(c.edx)) goto loc_002C9B52;  // 002C9B72 jl 0x002C9B52
loc_002C9B74:
    c.esi = Pop(c);  // 002C9B74 pop esi
loc_002C9B75:
    c.ecx = Pop(c);  // 002C9B75 pop ecx
    return Ret(c);  // 002C9B76 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0029C790) { decomp::exact::BoneMatrix_Load(ctx); }
DECOMP_FUNC(0029C9E0) { decomp::exact::BoneMatrix_Store(ctx); }
DECOMP_FUNC(002BE7C0) { decomp::exact::XModel_FreeAnimStates(ctx); }
DECOMP_FUNC(002C9B30) { decomp::exact::DObj_DebugDrawAnimTrees(ctx); }
