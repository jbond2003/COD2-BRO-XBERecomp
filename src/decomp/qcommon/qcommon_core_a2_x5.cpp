// qcommon/qcommon_core: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// AllocIntsZeroed (0001B660)
// DynArray_AllocIntsZeroed: count words from the script small heap when they fit its largest class (the class table
// +0x28, its last entry by the class count +0x24), else from the script heap (4-aligned; a failure traps), all 0
void AllocIntsZeroed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F4A4u);  // 0001B660 mov ecx, [0x0095F4A4]
    c.eax = R32(c.ecx + 0x24u);  // 0001B666 mov eax, [ecx+0x24]
    Push(c, c.esi);  // 0001B669 push esi
    c.esi = R32(c.esp + 0x8u);  // 0001B66A mov esi, [esp+0x08]
    c.esi = c.esi << 2u;  // 0001B66E shl esi, 0x02
    c.eax = c.eax - 1u;  // 0001B671 dec eax
    c.edx = 0u;  // 0001B672 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0001B676 setle dl
    c.edx = c.edx - 1u;  // 0001B679 dec edx
    c.eax = c.eax & c.edx;  // 0001B67A and eax, edx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2 + 0x28u)))));  // 0001B67C movsx eax, word ptr [ecx+eax*2+0x28]
    if (c.esi <= c.eax) {  // 0001B683 jnbe 0x0001B691
        Push(c, 0x0u);  // 0001B685 push 0x00
        Push(c, c.esi);  // 0001B687 push esi
        CallAt(c, 0x00044850, 0x0001B68D);  // 0001B688 call 0x00044850
        if (c.eax != 0) goto loc_0001B6A4;  // 0001B68F jnz 0x0001B6A4
    }
    c.ecx = R32(0x95F4A0u);  // 0001B691 mov ecx, [0x0095F4A0]
    Push(c, 0x4u);  // 0001B697 push 0x04
    Push(c, c.esi);  // 0001B699 push esi
    CallAt(c, 0x00042DE0, 0x0001B69F);  // 0001B69A call 0x00042DE0
    if (c.eax != 0) goto loc_0001B6A4;  // 0001B6A1 jnz 0x0001B6A4
    x86_trap(c, 0x1B6A3, "int3");  // 0001B6A3 int3
loc_0001B6A4:
    c.edx = c.esi + c.eax * 1;  // 0001B6A4 lea edx, [esi+eax*1]
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0001B6A9 mov ecx, eax
    c.esi = Pop(c);  // 0001B6AB pop esi
    if (ua == ub) goto loc_0001B6C1;  // 0001B6AC jz 0x0001B6C1
    // 0001B6AE mov edi, edi (filler)
loc_0001B6B0:
    if (c.ecx != 0) {  // 0001B6B2 jz 0x0001B6BA
        W32(c.ecx, 0x0u);  // 0001B6B4 mov dword ptr [ecx], 0x00
    }
    c.ecx = c.ecx + 0x4u;  // 0001B6BA add ecx, 0x04
    if (c.ecx != c.edx) goto loc_0001B6B0;  // 0001B6BF jnz 0x0001B6B0
loc_0001B6C1:
    return Ret(c, 0x8);  // 0001B6C1 ret 0x08
}

// AllocIntsZeroed_0001B6D0 (0001B6D0)
// DynArray_AllocIntsZeroed: count words from the script small heap when they fit its largest class (the class table
// +0x28, its last entry by the class count +0x24), else from the script heap (4-aligned; a failure traps), all 0
void AllocIntsZeroed_0001B6D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F4A4u);  // 0001B6D0 mov ecx, [0x0095F4A4]
    c.eax = R32(c.ecx + 0x24u);  // 0001B6D6 mov eax, [ecx+0x24]
    Push(c, c.esi);  // 0001B6D9 push esi
    c.esi = R32(c.esp + 0x8u);  // 0001B6DA mov esi, [esp+0x08]
    c.esi = c.esi << 2u;  // 0001B6DE shl esi, 0x02
    c.eax = c.eax - 1u;  // 0001B6E1 dec eax
    c.edx = 0u;  // 0001B6E2 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0001B6E6 setle dl
    c.edx = c.edx - 1u;  // 0001B6E9 dec edx
    c.eax = c.eax & c.edx;  // 0001B6EA and eax, edx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + c.eax * 2 + 0x28u)))));  // 0001B6EC movsx eax, word ptr [ecx+eax*2+0x28]
    if (c.esi <= c.eax) {  // 0001B6F3 jnbe 0x0001B701
        Push(c, 0x0u);  // 0001B6F5 push 0x00
        Push(c, c.esi);  // 0001B6F7 push esi
        CallAt(c, 0x00044850, 0x0001B6FD);  // 0001B6F8 call 0x00044850
        if (c.eax != 0) goto loc_0001B714;  // 0001B6FF jnz 0x0001B714
    }
    c.ecx = R32(0x95F4A0u);  // 0001B701 mov ecx, [0x0095F4A0]
    Push(c, 0x4u);  // 0001B707 push 0x04
    Push(c, c.esi);  // 0001B709 push esi
    CallAt(c, 0x00042DE0, 0x0001B70F);  // 0001B70A call 0x00042DE0
    if (c.eax != 0) goto loc_0001B714;  // 0001B711 jnz 0x0001B714
    x86_trap(c, 0x1B713, "int3");  // 0001B713 int3
loc_0001B714:
    c.edx = c.esi + c.eax * 1;  // 0001B714 lea edx, [esi+eax*1]
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0001B719 mov ecx, eax
    c.esi = Pop(c);  // 0001B71B pop esi
    if (ua == ub) goto loc_0001B731;  // 0001B71C jz 0x0001B731
    // 0001B71E mov edi, edi (filler)
loc_0001B720:
    if (c.ecx != 0) {  // 0001B722 jz 0x0001B72A
        W32(c.ecx, 0x0u);  // 0001B724 mov dword ptr [ecx], 0x00
    }
    c.ecx = c.ecx + 0x4u;  // 0001B72A add ecx, 0x04
    if (c.ecx != c.edx) goto loc_0001B720;  // 0001B72F jnz 0x0001B720
loc_0001B731:
    return Ret(c, 0x4);  // 0001B731 ret 0x04
}

// AnimScript_HashName (0001D830)
// the case-folded hash of a name: h = rotl(h, 5) ^ c for each character, upper case folded through the C library
void AnimScript_HashName(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0001D830 push esi
    c.esi = c.eax;  // 0001D831 mov esi, eax
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0001D833 mov al, byte ptr [esi]
    Push(c, c.edi);  // 0001D835 push edi
    c.edi = 0u;  // 0001D836 xor edi, edi
    if ((c.eax & 0xFF) == 0) goto loc_0001D879;  // 0001D83A jz 0x0001D879
    // 0001D83C lea esp, [esp] (filler)
loc_0001D840:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 0001D840 movsx eax, byte ptr [esi]
    Push(c, c.eax);  // 0001D843 push eax
    CallAt(c, 0x001EEF49, 0x0001D849);  // 0001D844 call 0x001EEF49
    c.esp = c.esp + 0x4u;  // 0001D849 add esp, 0x04
    if (c.eax != 0) {  // 0001D84E jz 0x0001D85E
        c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 0001D850 movsx ecx, byte ptr [esi]
        Push(c, c.ecx);  // 0001D853 push ecx
        CallAt(c, 0x001EED48, 0x0001D859);  // 0001D854 call 0x001EED48
        c.esp = c.esp + 0x4u;  // 0001D859 add esp, 0x04
        goto loc_0001D860;  // 0001D85C jmp 0x0001D860
    }
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 0001D85E mov al, byte ptr [esi]
loc_0001D860:
    c.edx = c.edi;  // 0001D860 mov edx, edi
    c.edx = c.edx >> 27u;  // 0001D862 shr edx, 0x1B
    c.edi = c.edi << 5u;  // 0001D865 shl edi, 0x05
    c.edx = c.edx | c.edi;  // 0001D868 or edx, edi
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0001D86A movsx eax, al
    c.edx = c.edx ^ c.eax;  // 0001D86D xor edx, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 0001D86F mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 0001D872 inc esi
    ua = (c.eax & 0xFF);
    c.edi = c.edx;  // 0001D875 mov edi, edx
    if (ua != 0) goto loc_0001D840;  // 0001D877 jnz 0x0001D840
loc_0001D879:
    c.eax = c.edi;  // 0001D879 mov eax, edi
    c.edi = Pop(c);  // 0001D87B pop edi
    c.esi = Pop(c);  // 0001D87C pop esi
    return Ret(c);  // 0001D87D ret
}

// AllocAlignedZeroed (00028530)
// a run of 12-byte (or 4-byte) slots from Mem_AlignedAlloc for `capacity`, the first `count` set to 0
void AllocAlignedZeroed(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x0u);  // 00028530 push 0x00
    c.ecx = c.eax * 4;  // 00028532 lea ecx, [eax*4]
    Push(c, 0x4u);  // 00028539 push 0x04
    Push(c, c.ecx);  // 0002853B push ecx
    CallAt(c, 0x00093950, 0x00028541);  // 0002853C call 0x00093950
    c.edx = R32(c.esp + 0x10u);  // 00028541 mov edx, [esp+0x10]
    c.edx = c.eax + c.edx * 4;  // 00028545 lea edx, [eax+edx*4]
    c.esp = c.esp + 0xCu;  // 00028548 add esp, 0x0C
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0002854D mov ecx, eax
    if (ua == ub) goto loc_00028562;  // 0002854F jz 0x00028562
loc_00028551:
    if (c.ecx != 0) {  // 00028553 jz 0x0002855B
        W32(c.ecx, 0x0u);  // 00028555 mov dword ptr [ecx], 0x00
    }
    c.ecx = c.ecx + 0x4u;  // 0002855B add ecx, 0x04
    if (c.ecx != c.edx) goto loc_00028551;  // 00028560 jnz 0x00028551
loc_00028562:
    return Ret(c, 0x4);  // 00028562 ret 0x04
}

// Mat44_InverseRigid_2 (00029E30)
// Mat44_InverseRigid_2: the inverse of a rigid 4x4 matrix (rows of four floats): the rotation transposed (each row's
// fourth float the third row's matching one) and the translation the transposed rows times the old one, its signs
// flipped by the mask 0x0082e0b0; an out that is in goes through a frame copy. eax, ecx and edx the translation's
// last three words (ecx 0 after the copy)
void Mat44_InverseRigid_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00029E30 push ebp
    c.ebp = c.esp;  // 00029E31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00029E33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x74u;  // 00029E36 sub esp, 0x74
    c.eax = R32(c.ebp + 0xCu);  // 00029E39 mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 00029E3C push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 00029E3D mov ebx, [ebp+0x08]
    ua = c.ebx; ub = c.eax;
    Push(c, c.esi);  // 00029E42 push esi
    Push(c, c.edi);  // 00029E43 push edi
    if (ua != ub) {  // 00029E44 jz 0x00029FC0
        c.ecx = 0xCu;  // 00029E4A mov ecx, 0x0C
        c.esi = c.eax;  // 00029E4F mov esi, eax
        c.edi = c.esp + 0x40u;  // 00029E51 lea edi, [esp+0x40]
        x86_rep_movs(c, kernel::g_base, 4);  // 00029E55 rep movsd
        c.xmm[3] = M128(c.esp + 0x50u);  // 00029E57 movaps xmm3, [esp+0x50]
        c.xmm[1] = M128(c.esp + 0x40u);  // 00029E5C movaps xmm1, [esp+0x40]
        c.xmm[2] = M128(c.esp + 0x60u);  // 00029E61 movaps xmm2, [esp+0x60]
        c.xmm[0] = c.xmm[1];  // 00029E66 movaps xmm0, xmm1
        ShufPs(c.xmm[0], c.xmm[3], 0x44u);  // 00029E69 shufps xmm0, xmm3, 0x44
        c.xmm[4] = c.xmm[0];  // 00029E6D movaps xmm4, xmm0
        ShufPs(c.xmm[4], c.xmm[2], 0x08u);  // 00029E70 shufps xmm4, xmm2, 0x08
        M128(c.esp + 0x10u) = c.xmm[4];  // 00029E74 movaps [esp+0x10], xmm4
        c.ecx = R32(c.esp + 0x10u);  // 00029E79 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 00029E7D mov edx, [esp+0x14]
        W32(c.esp + 0x40u, c.ecx);  // 00029E81 mov [esp+0x40], ecx
        c.ecx = R32(c.esp + 0x18u);  // 00029E85 mov ecx, [esp+0x18]
        W32(c.esp + 0x48u, c.ecx);  // 00029E89 mov [esp+0x48], ecx
        W32(c.esp + 0x44u, c.edx);  // 00029E8D mov [esp+0x44], edx
        c.edx = R32(c.esp + 0x1Cu);  // 00029E91 mov edx, [esp+0x1C]
        W32(c.esp + 0x4Cu, c.edx);  // 00029E95 mov [esp+0x4C], edx
        ShufPs(c.xmm[0], c.xmm[2], 0x5Du);  // 00029E99 shufps xmm0, xmm2, 0x5D
        M128(c.esp + 0x20u) = c.xmm[0];  // 00029E9D movaps [esp+0x20], xmm0
        c.ecx = R32(c.esp + 0x20u);  // 00029EA2 mov ecx, [esp+0x20]
        c.edx = R32(c.esp + 0x24u);  // 00029EA6 mov edx, [esp+0x24]
        W32(c.esp + 0x50u, c.ecx);  // 00029EAA mov [esp+0x50], ecx
        c.ecx = R32(c.esp + 0x28u);  // 00029EAE mov ecx, [esp+0x28]
        W32(c.esp + 0x58u, c.ecx);  // 00029EB2 mov [esp+0x58], ecx
        W32(c.esp + 0x54u, c.edx);  // 00029EB6 mov [esp+0x54], edx
        c.edx = R32(c.esp + 0x2Cu);  // 00029EBA mov edx, [esp+0x2C]
        W32(c.esp + 0x5Cu, c.edx);  // 00029EBE mov [esp+0x5C], edx
        ShufPs(c.xmm[1], c.xmm[3], 0xEEu);  // 00029EC2 shufps xmm1, xmm3, 0xEE
        ShufPs(c.xmm[1], c.xmm[2], 0xA8u);  // 00029EC6 shufps xmm1, xmm2, 0xA8
        M128(c.esp + 0x30u) = c.xmm[1];  // 00029ECA movaps [esp+0x30], xmm1
        c.ecx = R32(c.esp + 0x30u);  // 00029ECF mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x34u);  // 00029ED3 mov edx, [esp+0x34]
        W32(c.esp + 0x60u, c.ecx);  // 00029ED7 mov [esp+0x60], ecx
        c.ecx = R32(c.esp + 0x38u);  // 00029EDB mov ecx, [esp+0x38]
        W32(c.esp + 0x68u, c.ecx);  // 00029EDF mov [esp+0x68], ecx
        W32(c.esp + 0x64u, c.edx);  // 00029EE3 mov [esp+0x64], edx
        c.edx = R32(c.esp + 0x3Cu);  // 00029EE7 mov edx, [esp+0x3C]
        W32(c.esp + 0x6Cu, c.edx);  // 00029EEB mov [esp+0x6C], edx
        c.ecx = 0xCu;  // 00029EEF mov ecx, 0x0C
        c.esi = c.esp + 0x40u;  // 00029EF4 lea esi, [esp+0x40]
        c.edi = c.ebx;  // 00029EF8 mov edi, ebx
        x86_rep_movs(c, kernel::g_base, 4);  // 00029EFA rep movsd
        c.xmm[0] = M128(c.eax + 0x30u);  // 00029EFC movaps xmm0, [eax+0x30]
        c.ecx = c.ebx;  // 00029F00 mov ecx, ebx
        c.edx = R32(c.ecx);  // 00029F02 mov edx, [ecx]
        W32(c.esp + 0x10u, c.edx);  // 00029F04 mov [esp+0x10], edx
        c.edx = R32(c.ecx + 0x4u);  // 00029F08 mov edx, [ecx+0x04]
        W32(c.esp + 0x14u, c.edx);  // 00029F0B mov [esp+0x14], edx
        c.edx = R32(c.ecx + 0x8u);  // 00029F0F mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 00029F12 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x18u, c.edx);  // 00029F15 mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.ecx);  // 00029F19 mov [esp+0x1C], ecx
        c.edx = c.ebx + 0x10u;  // 00029F1D lea edx, [ebx+0x10]
        c.ecx = R32(c.edx);  // 00029F20 mov ecx, [edx]
        W32(c.esp + 0x20u, c.ecx);  // 00029F22 mov [esp+0x20], ecx
        c.ecx = R32(c.edx + 0x4u);  // 00029F26 mov ecx, [edx+0x04]
        W32(c.esp + 0x24u, c.ecx);  // 00029F29 mov [esp+0x24], ecx
        c.ecx = R32(c.edx + 0x8u);  // 00029F2D mov ecx, [edx+0x08]
        c.edx = R32(c.edx + 0xCu);  // 00029F30 mov edx, [edx+0x0C]
        W32(c.esp + 0x28u, c.ecx);  // 00029F33 mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 00029F37 mov [esp+0x2C], edx
        c.xmm[3] = M128(c.esp + 0x20u);  // 00029F3B movaps xmm3, [esp+0x20]
        c.ecx = c.ebx + 0x20u;  // 00029F40 lea ecx, [ebx+0x20]
        c.edx = R32(c.ecx);  // 00029F43 mov edx, [ecx]
        W32(c.esp + 0x30u, c.edx);  // 00029F45 mov [esp+0x30], edx
        c.edx = R32(c.ecx + 0x4u);  // 00029F49 mov edx, [ecx+0x04]
        W32(c.esp + 0x34u, c.edx);  // 00029F4C mov [esp+0x34], edx
        c.edx = R32(c.ecx + 0x8u);  // 00029F50 mov edx, [ecx+0x08]
        c.ecx = R32(c.ecx + 0xCu);  // 00029F53 mov ecx, [ecx+0x0C]
        W32(c.esp + 0x38u, c.edx);  // 00029F56 mov [esp+0x38], edx
        W32(c.esp + 0x3Cu, c.ecx);  // 00029F5A mov [esp+0x3C], ecx
        c.xmm[2] = M128(c.esp + 0x30u);  // 00029F5E movaps xmm2, [esp+0x30]
        c.xmm[1] = c.xmm[0];  // 00029F63 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 00029F66 shufps xmm1, xmm0, 0xAA
        MulPs(c.xmm[2], c.xmm[1]);  // 00029F6A mulps xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 00029F6D movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x55u);  // 00029F70 shufps xmm1, xmm0, 0x55
        MulPs(c.xmm[3], c.xmm[1]);  // 00029F74 mulps xmm3, xmm1
        c.xmm[1] = c.xmm[0];  // 00029F77 movaps xmm1, xmm0
        ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 00029F7A shufps xmm1, xmm0, 0x00
        c.xmm[0] = M128(c.esp + 0x10u);  // 00029F7E movaps xmm0, [esp+0x10]
        MulPs(c.xmm[0], c.xmm[1]);  // 00029F83 mulps xmm0, xmm1
        c.xmm[1] = M128(0x82E0B0u);  // 00029F86 movaps xmm1, [0x0082E0B0]
        AddPs(c.xmm[0], c.xmm[3]);  // 00029F8D addps xmm0, xmm3
        AddPs(c.xmm[0], c.xmm[2]);  // 00029F90 addps xmm0, xmm2
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 00029F93 xorps xmm1, xmm0
        M128(c.esp + 0x30u) = c.xmm[1];  // 00029F96 movaps [esp+0x30], xmm1
        c.edx = R32(c.esp + 0x30u);  // 00029F9B mov edx, [esp+0x30]
        c.eax = R32(c.esp + 0x34u);  // 00029F9F mov eax, [esp+0x34]
        c.ecx = R32(c.esp + 0x38u);  // 00029FA3 mov ecx, [esp+0x38]
        c.ebx = c.ebx + 0x30u;  // 00029FA7 add ebx, 0x30
        W32(c.ebx, c.edx);  // 00029FAA mov [ebx], edx
        c.edx = R32(c.esp + 0x3Cu);  // 00029FAC mov edx, [esp+0x3C]
        W32(c.ebx + 0x4u, c.eax);  // 00029FB0 mov [ebx+0x04], eax
        W32(c.ebx + 0x8u, c.ecx);  // 00029FB3 mov [ebx+0x08], ecx
        W32(c.ebx + 0xCu, c.edx);  // 00029FB6 mov [ebx+0x0C], edx
        c.edi = Pop(c);  // 00029FB9 pop edi
        c.esi = Pop(c);  // 00029FBA pop esi
        c.ebx = Pop(c);  // 00029FBB pop ebx
        c.esp = c.ebp;  // 00029FBC mov esp, ebp
        c.ebp = Pop(c);  // 00029FBE pop ebp
        return Ret(c);  // 00029FBF ret
    }
    Push(c, c.eax);  // 00029FC0 push eax
    c.eax = c.esp + 0x44u;  // 00029FC1 lea eax, [esp+0x44]
    Push(c, c.eax);  // 00029FC5 push eax
    CallAt(c, 0x00029E30, 0x00029FCB);  // 00029FC6 call 0x00029E30
    c.esp = c.esp + 0x8u;  // 00029FCB add esp, 0x08
    c.edi = c.ebx;  // 00029FCE mov edi, ebx
    c.ecx = 0x10u;  // 00029FD0 mov ecx, 0x10
    c.esi = c.esp + 0x40u;  // 00029FD5 lea esi, [esp+0x40]
    x86_rep_movs(c, kernel::g_base, 4);  // 00029FD9 rep movsd
    c.edi = Pop(c);  // 00029FDB pop edi
    c.esi = Pop(c);  // 00029FDC pop esi
    c.ebx = Pop(c);  // 00029FDD pop ebx
    c.esp = c.ebp;  // 00029FDE mov esp, ebp
    c.ebp = Pop(c);  // 00029FE0 pop ebp
    return Ret(c);  // 00029FE1 ret
}

// Sphere_Merge (0002A230)
// Sphere_Merge: the sphere (centre a, 16 bytes aligned, radius *ra) grown to hold the sphere b, rb: b replaces it when
// it holds a and is larger, nothing changes when a holds b; else the new radius is half the distance plus both radii
// (x87) and the centre half of a + b plus the distance's step (the radius difference over the distance) along a to
// b. eax and edx as the game leaves them
void Sphere_Merge(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0002A230 push ebp
    c.ebp = c.esp;  // 0002A231 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0002A233 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x2Cu;  // 0002A236 sub esp, 0x2C
    c.xmm[0] = M128(c.ecx);  // 0002A239 movaps xmm0, [ecx]
    c.xmm[1] = M128(c.eax);  // 0002A23C movaps xmm1, [eax]
    SubPs(c.xmm[1], c.xmm[0]);  // 0002A23F subps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0002A242 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 0002A245 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 0002A248 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 0002A24B movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 0002A24E shufps xmm3, xmm0, 0x55
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 0002A252 shufps xmm2, xmm0, 0xAA
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0002A256 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0002A25A addss xmm0, xmm2
    LoadSS(c, 2, R32(c.ebp + 0x8u));  // 0002A25E movss xmm2, dword ptr [ebp+0x08]
    M128(c.esp + 0x1Cu) = c.xmm[0];  // 0002A263 movaps [esp+0x1C], xmm0
    c.xmm[0] = c.xmm[2];  // 0002A268 movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx);  // 0002A26B subss xmm0, [edx]
    c.xmm[3] = c.xmm[0];  // 0002A26F movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0002A272 mulss xmm3, xmm0
    fa = c.xmm[3].f[0]; fb = F(c.esp + 0x1Cu);
    Push(c, c.esi);  // 0002A27B push esi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0002A27C movss [esp+0x0C], xmm0
    if (fa >= fb) {  // 0002A282 jb 0x0002A2AC
        if (!(c.xmm[2].f[0] > F(c.edx))) goto loc_0002A334;  // 0002A287 jbe 0x0002A334
        c.esi = R32(c.eax);  // 0002A28D mov esi, [eax]
        W32(c.ecx, c.esi);  // 0002A28F mov [ecx], esi
        c.esi = R32(c.eax + 0x4u);  // 0002A291 mov esi, [eax+0x04]
        W32(c.ecx + 0x4u, c.esi);  // 0002A294 mov [ecx+0x04], esi
        c.esi = R32(c.eax + 0x8u);  // 0002A297 mov esi, [eax+0x08]
        W32(c.ecx + 0x8u, c.esi);  // 0002A29A mov [ecx+0x08], esi
        c.eax = R32(c.eax + 0xCu);  // 0002A29D mov eax, [eax+0x0C]
        W32(c.ecx + 0xCu, c.eax);  // 0002A2A0 mov [ecx+0x0C], eax
        W32(c.edx, c.xmm[2].u[0]);  // 0002A2A3 movss [edx], xmm2
        c.esi = Pop(c);  // 0002A2A7 pop esi
        c.esp = c.ebp;  // 0002A2A8 mov esp, ebp
        c.ebp = Pop(c);  // 0002A2AA pop ebp
        return Ret(c);  // 0002A2AB ret
    }
    x87_push(c, double(F(c.esp + 0x20u)));  // 0002A2AC fld [esp+0x20]
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0002A2B0 fsqrt
    { double v = ST(c, 0); x87_push(c, v); }  // 0002A2B2 fld st0
    { uint32_t ea = (uint32_t)(c.edx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0002A2B4 fadd [edx]
    { uint32_t ea = (uint32_t)(c.ebp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0002A2B6 fadd [ebp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0002A2B9 fmul [0x0083EB24]
    FstpF(c, c.edx);  // 0002A2BF fstp [edx]
    c.edx = c.ecx;  // 0002A2C1 mov edx, ecx
    x87_push(c, double(F(c.esp + 0xCu)));  // 0002A2C3 fld [esp+0x0C]
    c.esi = R32(c.edx);  // 0002A2C7 mov esi, [edx]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s)); }  // 0002A2C9 fdiv st0, st1
    W32(c.esp + 0x10u, c.esi);  // 0002A2CB mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 0002A2CF mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 0002A2D2 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 0002A2D6 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0002A2D9 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.edx);  // 0002A2DC mov [esp+0x1C], edx
    c.edx = R32(c.eax);  // 0002A2E0 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0002A2E2 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x4u);  // 0002A2E6 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0002A2E9 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 0002A2ED mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0002A2F0 mov eax, [eax+0x0C]
    W32(c.esp + 0x18u, c.esi);  // 0002A2F3 mov [esp+0x18], esi
    c.xmm[2] = M128(c.esp + 0x10u);  // 0002A2F7 movaps xmm2, [esp+0x10]
    W32(c.esp + 0x28u, c.edx);  // 0002A2FC mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 0002A300 mov [esp+0x2C], eax
    FstpF(c, c.esp + 0xCu);  // 0002A304 fstp [esp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0002A308 movss xmm0, dword ptr [esp+0x0C]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0002A30E shufps xmm0, xmm0, 0x00
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0002A312 fstp st0
    MulPs(c.xmm[0], c.xmm[1]);  // 0002A314 mulps xmm0, xmm1
    c.xmm[1] = M128(c.esp + 0x20u);  // 0002A317 movaps xmm1, [esp+0x20]
    AddPs(c.xmm[1], c.xmm[2]);  // 0002A31C addps xmm1, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 0002A31F addps xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 0002A322 movss xmm0, dword ptr [0x0083EB24]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0002A32A shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 0002A32E mulps xmm0, xmm1
    M128(c.ecx) = c.xmm[0];  // 0002A331 movaps [ecx], xmm0
loc_0002A334:
    c.esi = Pop(c);  // 0002A334 pop esi
    c.esp = c.ebp;  // 0002A335 mov esp, ebp
    c.ebp = Pop(c);  // 0002A337 pop ebp
    return Ret(c);  // 0002A338 ret
}

// AlignedAllocator_Alloc (00094120)
// AlignedAllocator_Alloc: Mem_AlignedAlloc with no flags, 0 for 0 bytes; size and alignment on the stack (removed by
// the function)
void AlignedAllocator_Alloc(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00094120 mov eax, [esp+0x04]
    if (c.eax == 0) {  // 00094126 jnz 0x0009412B
        return Ret(c, 0x8);  // 00094128 ret 0x08
    }
    c.ecx = R32(c.esp + 0x8u);  // 0009412B mov ecx, [esp+0x08]
    Push(c, 0x0u);  // 0009412F push 0x00
    Push(c, c.ecx);  // 00094131 push ecx
    Push(c, c.eax);  // 00094132 push eax
    CallAt(c, 0x00093950, 0x00094138);  // 00094133 call 0x00093950
    c.esp = c.esp + 0xCu;  // 00094138 add esp, 0x0C
    return Ret(c, 0x8);  // 0009413B ret 0x08
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001B660) { decomp::exact::AllocIntsZeroed(ctx); }
DECOMP_FUNC(0001B6D0) { decomp::exact::AllocIntsZeroed_0001B6D0(ctx); }
DECOMP_FUNC(0001D830) { decomp::exact::AnimScript_HashName(ctx); }
DECOMP_FUNC(00028530) { decomp::exact::AllocAlignedZeroed(ctx); }
DECOMP_FUNC(00029E30) { decomp::exact::Mat44_InverseRigid_2(ctx); }
DECOMP_FUNC(0002A230) { decomp::exact::Sphere_Merge(ctx); }
DECOMP_FUNC(00094120) { decomp::exact::AlignedAllocator_Alloc(ctx); }
