// qcommon/qcommon_fs: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void DivPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] / b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Alloc24Fill (0017AB70)
// DynArray_Alloc24_FillUndefined: count 24-byte slots from Scr_Alloc, each of their six floats the undefined value
void Alloc24Fill(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0017AB70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0017AB74 push esi
    c.esi = c.eax + c.eax * 2;  // 0017AB75 lea esi, [eax+eax*2]
    c.esi = c.esi << 3u;  // 0017AB78 shl esi, 0x03
    Push(c, 0x4u);  // 0017AB7B push 0x04
    Push(c, c.esi);  // 0017AB7D push esi
    CallAt(c, 0x002FB3D0, 0x0017AB83);  // 0017AB7E call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0017AB83 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0017AB86 add esp, 0x08
    if (c.eax == c.edx) goto loc_0017ABEE;  // 0017AB8B jz 0x0017ABEE
    c.ecx = c.eax + 0x14u;  // 0017AB8D lea ecx, [eax+0x14]
loc_0017AB90:
    c.esi = c.ecx - 0x14u;  // 0017AB90 lea esi, [ecx-0x14]
    if (c.esi != 0) {  // 0017AB95 jz 0x0017ABE4
        LoadSS(c, 0, R32(0x922EB8u));  // 0017AB97 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x14u, c.xmm[0].u[0]);  // 0017AB9F movss [ecx-0x14], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0017ABA4 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x10u, c.xmm[0].u[0]);  // 0017ABAC movss [ecx-0x10], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0017ABB1 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0xCu, c.xmm[0].u[0]);  // 0017ABB9 movss [ecx-0x0C], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0017ABBE movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x8u, c.xmm[0].u[0]);  // 0017ABC6 movss [ecx-0x08], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0017ABCB movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x4u, c.xmm[0].u[0]);  // 0017ABD3 movss [ecx-0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0017ABD8 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx, c.xmm[0].u[0]);  // 0017ABE0 movss [ecx], xmm0
    }
    c.ecx = c.ecx + 0x18u;  // 0017ABE4 add ecx, 0x18
    c.esi = c.ecx - 0x14u;  // 0017ABE7 lea esi, [ecx-0x14]
    if (c.esi != c.edx) goto loc_0017AB90;  // 0017ABEC jnz 0x0017AB90
loc_0017ABEE:
    c.esi = Pop(c);  // 0017ABEE pop esi
    return Ret(c, 0x8);  // 0017ABEF ret 0x08
}

// DynArray_AllocInt_FillUndefined (0017AC00)
// DynArray_AllocInt_FillUndefined: count words from Scr_Alloc, each set to the undefined value
void DynArray_AllocInt_FillUndefined(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0017AC00 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017AC01 mov esi, [esp+0x08]
    c.esi = c.esi << 2u;  // 0017AC05 shl esi, 0x02
    Push(c, 0x4u);  // 0017AC08 push 0x04
    Push(c, c.esi);  // 0017AC0A push esi
    CallAt(c, 0x002FB3D0, 0x0017AC10);  // 0017AC0B call 0x002FB3D0
    c.edx = c.esi + c.eax * 1;  // 0017AC10 lea edx, [esi+eax*1]
    c.esp = c.esp + 0x8u;  // 0017AC13 add esp, 0x08
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 0017AC18 mov ecx, eax
    if (ua == ub) goto loc_0017AC33;  // 0017AC1A jz 0x0017AC33
    // 0017AC1C lea esp, [esp] (filler)
loc_0017AC20:
    if (c.ecx != 0) {  // 0017AC22 jz 0x0017AC2C
        c.esi = R32(0x922EC0u);  // 0017AC24 mov esi, [0x00922EC0]
        W32(c.ecx, c.esi);  // 0017AC2A mov [ecx], esi
    }
    c.ecx = c.ecx + 0x4u;  // 0017AC2C add ecx, 0x04
    if (c.ecx != c.edx) goto loc_0017AC20;  // 0017AC31 jnz 0x0017AC20
loc_0017AC33:
    c.esi = Pop(c);  // 0017AC33 pop esi
    return Ret(c, 0x4);  // 0017AC34 ret 0x04
}

// AllocBoolFill (0017AC40)
// DynArray_AllocBool_FillUndefined: count bytes from Scr_Alloc, each the undefined byte
void AllocBoolFill(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0017AC40 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017AC41 mov esi, [esp+0x08]
    Push(c, 0x4u);  // 0017AC45 push 0x04
    Push(c, c.esi);  // 0017AC47 push esi
    CallAt(c, 0x002FB3D0, 0x0017AC4D);  // 0017AC48 call 0x002FB3D0
    c.esi = c.esi + c.eax;  // 0017AC4D add esi, eax
    c.esp = c.esp + 0x8u;  // 0017AC4F add esp, 0x08
    ua = c.eax; ub = c.esi;
    c.ecx = c.eax;  // 0017AC54 mov ecx, eax
    if (ua == ub) goto loc_0017AC69;  // 0017AC56 jz 0x0017AC69
loc_0017AC58:
    if (c.ecx != 0) {  // 0017AC5A jz 0x0017AC64
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0017AC5C mov dl, byte ptr [0x00922ED0]
        W8(c.ecx, uint8_t((c.edx & 0xFF)));  // 0017AC62 mov byte ptr [ecx], dl
    }
    c.ecx = c.ecx + 1u;  // 0017AC64 inc ecx
    if (c.ecx != c.esi) goto loc_0017AC58;  // 0017AC67 jnz 0x0017AC58
loc_0017AC69:
    c.esi = Pop(c);  // 0017AC69 pop esi
    return Ret(c, 0x4);  // 0017AC6A ret 0x04
}

// std_Fill4 (0017B630)
// std::fill of words: [first, last) set to *value. eax and ecx last, edx value when anything is filled
void std_Fill4(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0017B630 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 0017B634 mov ecx, [esp+0x08]
    if (c.eax == c.ecx) goto loc_0017B64D;  // 0017B63A jz 0x0017B64D
    c.edx = R32(c.esp + 0xCu);  // 0017B63C mov edx, [esp+0x0C]
    Push(c, c.esi);  // 0017B640 push esi
loc_0017B641:
    c.esi = R32(c.edx);  // 0017B641 mov esi, [edx]
    W32(c.eax, c.esi);  // 0017B643 mov [eax], esi
    c.eax = c.eax + 0x4u;  // 0017B645 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0017B641;  // 0017B64A jnz 0x0017B641
    c.esi = Pop(c);  // 0017B64C pop esi
loc_0017B64D:
    return Ret(c);  // 0017B64D ret
}

// std_CopyBackward4 (0017B650)
// std::copy_backward of words (first, last and dest on the stack): returns the copy's start in eax; ecx first and edx
// first too when anything is copied, else ecx last and edx first
void std_CopyBackward4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 0017B650 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0017B654 mov edx, [esp+0x04]
    ua = c.edx; ub = c.ecx;
    c.eax = R32(c.esp + 0xCu);  // 0017B65A mov eax, [esp+0x0C]
    if (ua == ub) goto loc_0017B671;  // 0017B65E jz 0x0017B671
    Push(c, c.esi);  // 0017B660 push esi
loc_0017B661:
    c.esi = R32(c.ecx - 0x4u);  // 0017B661 mov esi, [ecx-0x04]
    c.ecx = c.ecx - 0x4u;  // 0017B664 sub ecx, 0x04
    c.eax = c.eax - 0x4u;  // 0017B667 sub eax, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.eax, c.esi);  // 0017B66C mov [eax], esi
    if (ua != ub) goto loc_0017B661;  // 0017B66E jnz 0x0017B661
    c.esi = Pop(c);  // 0017B670 pop esi
loc_0017B671:
    return Ret(c);  // 0017B671 ret
}

// DynArray_ResizeInt (0017B9A0)
// DynArray_ResizeInt: the count set to n: new slots set to the undefined value; past the capacity, new data of the
// given capacity (filled), the old words copied over and the old data freed
void DynArray_ResizeInt(X86Context& c) {
    Push(c, c.esi);  // 0017B9A0 push esi
    c.esi = c.ecx;  // 0017B9A1 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0017B9A3 mov eax, [esi+0x04]
    Push(c, c.edi);  // 0017B9A6 push edi
    c.edi = R32(c.esp + 0xCu);  // 0017B9A7 mov edi, [esp+0x0C]
    if (c.edi > c.eax) goto loc_0017B9DD;  // 0017B9AD jnbe 0x0017B9DD
    c.eax = R32(c.esi + 0x8u);  // 0017B9AF mov eax, [esi+0x08]
    if (c.edi <= c.eax) goto loc_0017BA1D;  // 0017B9B4 jbe 0x0017BA1D
    c.ecx = R32(c.esi);  // 0017B9B6 mov ecx, [esi]
    c.eax = c.ecx + c.eax * 4;  // 0017B9B8 lea eax, [ecx+eax*4]
    c.ecx = c.ecx + c.edi * 4;  // 0017B9BB lea ecx, [ecx+edi*4]
    if (c.eax == c.ecx) goto loc_0017BA1D;  // 0017B9C0 jz 0x0017BA1D
loc_0017B9C2:
    if (c.eax != 0) {  // 0017B9C4 jz 0x0017B9CE
        c.edx = R32(0x922EC0u);  // 0017B9C6 mov edx, [0x00922EC0]
        W32(c.eax, c.edx);  // 0017B9CC mov [eax], edx
    }
    c.eax = c.eax + 0x4u;  // 0017B9CE add eax, 0x04
    if (c.eax != c.ecx) goto loc_0017B9C2;  // 0017B9D3 jnz 0x0017B9C2
    W32(c.esi + 0x8u, c.edi);  // 0017B9D5 mov [esi+0x08], edi
    c.edi = Pop(c);  // 0017B9D8 pop edi
    c.esi = Pop(c);  // 0017B9D9 pop esi
    return Ret(c, 0x8);  // 0017B9DA ret 0x08
loc_0017B9DD:
    Push(c, c.ebx);  // 0017B9DD push ebx
    Push(c, c.ebp);  // 0017B9DE push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0017B9DF mov ebp, [esp+0x18]
    Push(c, c.ebp);  // 0017B9E3 push ebp
    c.ecx = c.esi;  // 0017B9E4 mov ecx, esi
    CallAt(c, 0x0017AC00, 0x0017B9EB);  // 0017B9E6 call 0x0017AC00
    c.ebx = c.eax;  // 0017B9EB mov ebx, eax
    c.eax = 0u;  // 0017B9ED xor eax, eax
loc_0017B9F0:
    c.ecx = R32(c.esi + 0x8u);  // 0017B9F0 mov ecx, [esi+0x08]
    if (c.ecx >= c.edi) c.ecx = c.edi;  // 0017B9F5 cmovnb ecx, edi
    if (c.eax < c.ecx) {  // 0017B9FA jnb 0x0017BA07
        c.ecx = R32(c.esi);  // 0017B9FC mov ecx, [esi]
        c.edx = R32(c.ecx + c.eax * 4);  // 0017B9FE mov edx, [ecx+eax*4]
        W32(c.ebx + c.eax * 4, c.edx);  // 0017BA01 mov [ebx+eax*4], edx
        c.eax = c.eax + 1u;  // 0017BA04 inc eax
        goto loc_0017B9F0;  // 0017BA05 jmp 0x0017B9F0
    }
    c.eax = R32(c.esi);  // 0017BA07 mov eax, [esi]
    if (c.eax != 0) {  // 0017BA0B jz 0x0017BA16
        Push(c, c.eax);  // 0017BA0D push eax
        CallAt(c, 0x002F5E10, 0x0017BA13);  // 0017BA0E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017BA13 add esp, 0x04
    }
    W32(c.esi + 0x4u, c.ebp);  // 0017BA16 mov [esi+0x04], ebp
    c.ebp = Pop(c);  // 0017BA19 pop ebp
    W32(c.esi, c.ebx);  // 0017BA1A mov [esi], ebx
    c.ebx = Pop(c);  // 0017BA1C pop ebx
loc_0017BA1D:
    W32(c.esi + 0x8u, c.edi);  // 0017BA1D mov [esi+0x08], edi
    c.edi = Pop(c);  // 0017BA20 pop edi
    c.esi = Pop(c);  // 0017BA21 pop esi
    return Ret(c, 0x8);  // 0017BA22 ret 0x08
}

// DynArray_ResizeBytes (0017BAA0)
// DynArray_ResizeBytes: the same for a byte array: new data from Scr_Alloc, all of it set to the undefined byte
void DynArray_ResizeBytes(X86Context& c) {
    Push(c, c.ebp);  // 0017BAA0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0017BAA1 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 0017BAA5 push esi
    c.esi = c.ecx;  // 0017BAA6 mov esi, ecx
    if (c.ebp > R32(c.esi + 0x4u)) goto loc_0017BAD9;  // 0017BAAB jnbe 0x0017BAD9
    c.eax = R32(c.esi + 0x8u);  // 0017BAAD mov eax, [esi+0x08]
    if (c.ebp <= c.eax) goto loc_0017BB33;  // 0017BAB2 jbe 0x0017BB33
    c.ecx = R32(c.esi);  // 0017BAB4 mov ecx, [esi]
    c.eax = c.eax + c.ecx;  // 0017BAB6 add eax, ecx
    c.ecx = c.ecx + c.ebp;  // 0017BAB8 add ecx, ebp
    if (c.eax == c.ecx) goto loc_0017BB33;  // 0017BABC jz 0x0017BB33
    // 0017BABE mov edi, edi (filler)
loc_0017BAC0:
    if (c.eax != 0) {  // 0017BAC2 jz 0x0017BACC
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0017BAC4 mov dl, byte ptr [0x00922ED0]
        W8(c.eax, uint8_t((c.edx & 0xFF)));  // 0017BACA mov byte ptr [eax], dl
    }
    c.eax = c.eax + 1u;  // 0017BACC inc eax
    if (c.eax != c.ecx) goto loc_0017BAC0;  // 0017BACF jnz 0x0017BAC0
    W32(c.esi + 0x8u, c.ebp);  // 0017BAD1 mov [esi+0x08], ebp
    c.esi = Pop(c);  // 0017BAD4 pop esi
    c.ebp = Pop(c);  // 0017BAD5 pop ebp
    return Ret(c, 0x8);  // 0017BAD6 ret 0x08
loc_0017BAD9:
    Push(c, c.ebx);  // 0017BAD9 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0017BADA mov ebx, [esp+0x14]
    Push(c, c.edi);  // 0017BADE push edi
    Push(c, 0x4u);  // 0017BADF push 0x04
    Push(c, c.ebx);  // 0017BAE1 push ebx
    CallAt(c, 0x002FB3D0, 0x0017BAE7);  // 0017BAE2 call 0x002FB3D0
    c.edi = c.eax;  // 0017BAE7 mov edi, eax
    c.ecx = c.edi + c.ebx * 1;  // 0017BAE9 lea ecx, [edi+ebx*1]
    c.esp = c.esp + 0x8u;  // 0017BAEC add esp, 0x08
    if (c.edi == c.ecx) goto loc_0017BB04;  // 0017BAF1 jz 0x0017BB04
loc_0017BAF3:
    if (c.eax != 0) {  // 0017BAF5 jz 0x0017BAFF
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0017BAF7 mov dl, byte ptr [0x00922ED0]
        W8(c.eax, uint8_t((c.edx & 0xFF)));  // 0017BAFD mov byte ptr [eax], dl
    }
    c.eax = c.eax + 1u;  // 0017BAFF inc eax
    if (c.eax != c.ecx) goto loc_0017BAF3;  // 0017BB02 jnz 0x0017BAF3
loc_0017BB04:
    c.eax = 0u;  // 0017BB04 xor eax, eax
loc_0017BB06:
    c.ecx = R32(c.esi + 0x8u);  // 0017BB06 mov ecx, [esi+0x08]
    if (c.ecx >= c.ebp) c.ecx = c.ebp;  // 0017BB0B cmovnb ecx, ebp
    if (c.eax < c.ecx) {  // 0017BB10 jnb 0x0017BB1D
        c.ecx = R32(c.esi);  // 0017BB12 mov ecx, [esi]
        SetLow8(c.edx, uint32_t(R8(c.eax + c.ecx * 1)));  // 0017BB14 mov dl, byte ptr [eax+ecx*1]
        W8(c.edi + c.eax * 1, uint8_t((c.edx & 0xFF)));  // 0017BB17 mov byte ptr [edi+eax*1], dl
        c.eax = c.eax + 1u;  // 0017BB1A inc eax
        goto loc_0017BB06;  // 0017BB1B jmp 0x0017BB06
    }
    c.eax = R32(c.esi);  // 0017BB1D mov eax, [esi]
    if (c.eax != 0) {  // 0017BB21 jz 0x0017BB2C
        Push(c, c.eax);  // 0017BB23 push eax
        CallAt(c, 0x002F5E10, 0x0017BB29);  // 0017BB24 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017BB29 add esp, 0x04
    }
    W32(c.esi, c.edi);  // 0017BB2C mov [esi], edi
    c.edi = Pop(c);  // 0017BB2E pop edi
    W32(c.esi + 0x4u, c.ebx);  // 0017BB2F mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 0017BB32 pop ebx
loc_0017BB33:
    W32(c.esi + 0x8u, c.ebp);  // 0017BB33 mov [esi+0x08], ebp
    c.esi = Pop(c);  // 0017BB36 pop esi
    c.ebp = Pop(c);  // 0017BB37 pop ebp
    return Ret(c, 0x8);  // 0017BB38 ret 0x08
}

// Assign (0017BB40)
// DynArray_Assign4 / DynArray_AssignBytes: the array's data given back to Scr_Free, then a copy of `other`: new data
// of its capacity (filled), its count's elements copied; an empty `other` leaves the array cleared
void Assign(X86Context& c) {
    Push(c, c.esi);  // 0017BB40 push esi
    Push(c, c.edi);  // 0017BB41 push edi
    c.edi = c.ecx;  // 0017BB42 mov edi, ecx
    c.eax = R32(c.edi);  // 0017BB44 mov eax, [edi]
    if (c.eax != 0) {  // 0017BB48 jz 0x0017BB53
        Push(c, c.eax);  // 0017BB4A push eax
        CallAt(c, 0x002F5E10, 0x0017BB50);  // 0017BB4B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017BB50 add esp, 0x04
    }
    c.esi = R32(c.esp + 0xCu);  // 0017BB53 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x8u);  // 0017BB57 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0017BB95;  // 0017BB5C jz 0x0017BB95
    c.eax = R32(c.esi + 0x4u);  // 0017BB5E mov eax, [esi+0x04]
    Push(c, c.eax);  // 0017BB61 push eax
    c.ecx = c.edi;  // 0017BB62 mov ecx, edi
    CallAt(c, 0x0017AC40, 0x0017BB69);  // 0017BB64 call 0x0017AC40
    c.edx = R32(c.esi + 0x8u);  // 0017BB69 mov edx, [esi+0x08]
    c.ecx = 0u;  // 0017BB6C xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0017BB82;  // 0017BB70 jle 0x0017BB82
loc_0017BB72:
    c.edx = R32(c.esi);  // 0017BB72 mov edx, [esi]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.edx * 1)));  // 0017BB74 mov dl, byte ptr [ecx+edx*1]
    W8(c.ecx + c.eax * 1, uint8_t((c.edx & 0xFF)));  // 0017BB77 mov byte ptr [ecx+eax*1], dl
    c.edx = R32(c.esi + 0x8u);  // 0017BB7A mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0017BB7D inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0017BB72;  // 0017BB80 jl 0x0017BB72
loc_0017BB82:
    W32(c.edi, c.eax);  // 0017BB82 mov [edi], eax
    c.eax = R32(c.esi + 0x8u);  // 0017BB84 mov eax, [esi+0x08]
    W32(c.edi + 0x8u, c.eax);  // 0017BB87 mov [edi+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 0017BB8A mov ecx, [esi+0x04]
    W32(c.edi + 0x4u, c.ecx);  // 0017BB8D mov [edi+0x04], ecx
    c.edi = Pop(c);  // 0017BB90 pop edi
    c.esi = Pop(c);  // 0017BB91 pop esi
    return Ret(c, 0x4);  // 0017BB92 ret 0x04
loc_0017BB95:
    W32(c.edi, 0x0u);  // 0017BB95 mov dword ptr [edi], 0x00
    W32(c.edi + 0x8u, 0x0u);  // 0017BB9B mov dword ptr [edi+0x08], 0x00
    W32(c.edi + 0x4u, 0x0u);  // 0017BBA2 mov dword ptr [edi+0x04], 0x00
    c.edi = Pop(c);  // 0017BBA9 pop edi
    c.esi = Pop(c);  // 0017BBAA pop esi
    return Ret(c, 0x4);  // 0017BBAB ret 0x04
}

// BuyNode16 (0017BC40)
// std_list_BuyNode16: a node (next, prev, then the 16-byte value read through `value`) from Scr_Alloc
void BuyNode16(X86Context& c) {
    Push(c, 0x4u);  // 0017BC40 push 0x04
    Push(c, 0x18u);  // 0017BC42 push 0x18
    CallAt(c, 0x002FB3D0, 0x0017BC49);  // 0017BC44 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0017BC49 add esp, 0x08
    if (c.eax != 0) {  // 0017BC4E jz 0x0017BC7C
        c.edx = R32(c.esp + 0x8u);  // 0017BC50 mov edx, [esp+0x08]
        c.ecx = R32(c.esp + 0x4u);  // 0017BC54 mov ecx, [esp+0x04]
        W32(c.eax, c.ecx);  // 0017BC58 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 0017BC5A mov [eax+0x04], edx
        c.edx = R32(c.esp + 0xCu);  // 0017BC5D mov edx, [esp+0x0C]
        Push(c, c.esi);  // 0017BC61 push esi
        c.esi = R32(c.edx);  // 0017BC62 mov esi, [edx]
        c.ecx = c.eax + 0x8u;  // 0017BC64 lea ecx, [eax+0x08]
        W32(c.ecx, c.esi);  // 0017BC67 mov [ecx], esi
        c.esi = R32(c.edx + 0x4u);  // 0017BC69 mov esi, [edx+0x04]
        W32(c.ecx + 0x4u, c.esi);  // 0017BC6C mov [ecx+0x04], esi
        c.esi = R32(c.edx + 0x8u);  // 0017BC6F mov esi, [edx+0x08]
        W32(c.ecx + 0x8u, c.esi);  // 0017BC72 mov [ecx+0x08], esi
        c.edx = R32(c.edx + 0xCu);  // 0017BC75 mov edx, [edx+0x0C]
        W32(c.ecx + 0xCu, c.edx);  // 0017BC78 mov [ecx+0x0C], edx
        c.esi = Pop(c);  // 0017BC7B pop esi
    }
    return Ret(c, 0xC);  // 0017BC7C ret 0x0C
}

// Resize4 (0017BCA0)
// DynArray_Resize4: the count set to n; past the capacity, new (unfilled) data of the given capacity from Scr_Alloc,
// the old words copied over and the old data freed; within it, the old count left in the first argument's slot
void Resize4(X86Context& c) {
    Push(c, c.esi);  // 0017BCA0 push esi
    c.esi = c.ecx;  // 0017BCA1 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0017BCA3 mov eax, [esi+0x04]
    Push(c, c.edi);  // 0017BCA6 push edi
    c.edi = R32(c.esp + 0xCu);  // 0017BCA7 mov edi, [esp+0x0C]
    if (c.edi <= c.eax) {  // 0017BCAD jnbe 0x0017BCBE
        c.eax = R32(c.esi + 0x8u);  // 0017BCAF mov eax, [esi+0x08]
        W32(c.esi + 0x8u, c.edi);  // 0017BCB2 mov [esi+0x08], edi
        c.edi = Pop(c);  // 0017BCB5 pop edi
        W32(c.esp + 0x8u, c.eax);  // 0017BCB6 mov [esp+0x08], eax
        c.esi = Pop(c);  // 0017BCBA pop esi
        return Ret(c, 0x8);  // 0017BCBB ret 0x08
    }
    Push(c, c.ebx);  // 0017BCBE push ebx
    Push(c, c.ebp);  // 0017BCBF push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0017BCC0 mov ebp, [esp+0x18]
    c.ecx = c.ebp * 4;  // 0017BCC4 lea ecx, [ebp*4]
    Push(c, 0x4u);  // 0017BCCB push 0x04
    Push(c, c.ecx);  // 0017BCCD push ecx
    CallAt(c, 0x002FB3D0, 0x0017BCD3);  // 0017BCCE call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0017BCD3 add esp, 0x08
    c.ebx = c.eax;  // 0017BCD6 mov ebx, eax
    c.eax = 0u;  // 0017BCD8 xor eax, eax
    // 0017BCDA lea ebx, [ebx] (filler)
loc_0017BCE0:
    c.ecx = R32(c.esi + 0x8u);  // 0017BCE0 mov ecx, [esi+0x08]
    if (c.ecx >= c.edi) c.ecx = c.edi;  // 0017BCE5 cmovnb ecx, edi
    if (c.eax < c.ecx) {  // 0017BCEA jnb 0x0017BCF7
        c.edx = R32(c.esi);  // 0017BCEC mov edx, [esi]
        c.ecx = R32(c.edx + c.eax * 4);  // 0017BCEE mov ecx, [edx+eax*4]
        W32(c.ebx + c.eax * 4, c.ecx);  // 0017BCF1 mov [ebx+eax*4], ecx
        c.eax = c.eax + 1u;  // 0017BCF4 inc eax
        goto loc_0017BCE0;  // 0017BCF5 jmp 0x0017BCE0
    }
    c.eax = R32(c.esi);  // 0017BCF7 mov eax, [esi]
    if (c.eax != 0) {  // 0017BCFB jz 0x0017BD06
        Push(c, c.eax);  // 0017BCFD push eax
        CallAt(c, 0x002F5E10, 0x0017BD03);  // 0017BCFE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017BD03 add esp, 0x04
    }
    W32(c.esi + 0x4u, c.ebp);  // 0017BD06 mov [esi+0x04], ebp
    c.ebp = Pop(c);  // 0017BD09 pop ebp
    W32(c.esi, c.ebx);  // 0017BD0A mov [esi], ebx
    c.ebx = Pop(c);  // 0017BD0C pop ebx
    W32(c.esi + 0x8u, c.edi);  // 0017BD0D mov [esi+0x08], edi
    c.edi = Pop(c);  // 0017BD10 pop edi
    c.esi = Pop(c);  // 0017BD11 pop esi
    return Ret(c, 0x8);  // 0017BD12 ret 0x08
}

// PushBackWords (0017BE80)
// DynArray_PushBack12_2, DynArray_PushBack24, DynArray_PushBack24_2: a slot of n words copied in at the end (eax, ecx
// as the game leaves them: the slot's last word, the new capacity when it grew or else the array)
void PushBackWords(X86Context& c) {
    Push(c, c.ecx);  // 0017BE80 push ecx
    Push(c, c.esi);  // 0017BE81 push esi
    c.esi = c.ecx;  // 0017BE82 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0017BE84 mov eax, [esi+0x08]
    if (c.eax < R32(c.esi + 0x4u)) goto loc_0017BEFF;  // 0017BE8A jb 0x0017BEFF
    Push(c, c.ebx);  // 0017BE8C push ebx
    c.ebx = c.eax + 0x4u;  // 0017BE8D lea ebx, [eax+0x04]
    Push(c, c.edi);  // 0017BE90 push edi
    c.eax = c.eax + 1u;  // 0017BE91 inc eax
    Push(c, c.eax);  // 0017BE92 push eax
    Push(c, c.ebx);  // 0017BE93 push ebx
    c.ecx = c.esi;  // 0017BE94 mov ecx, esi
    W32(c.esp + 0x14u, c.ebx);  // 0017BE96 mov [esp+0x14], ebx
    CallAt(c, 0x0017AB70, 0x0017BE9F);  // 0017BE9A call 0x0017AB70
    c.edi = c.eax;  // 0017BE9F mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0017BEA1 mov eax, [esi+0x08]
    c.ecx = 0u;  // 0017BEA4 xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_0017BEE9;  // 0017BEA8 jbe 0x0017BEE9
    c.eax = 0u;  // 0017BEAA xor eax, eax
    Push(c, c.ebp);  // 0017BEAC push ebp
    // 0017BEAD lea ecx, [ecx] (filler)
loc_0017BEB0:
    c.edx = R32(c.esi);  // 0017BEB0 mov edx, [esi]
    c.edx = c.edx + c.eax;  // 0017BEB2 add edx, eax
    c.ebp = R32(c.edx);  // 0017BEB4 mov ebp, [edx]
    c.ebx = c.eax + c.edi * 1;  // 0017BEB6 lea ebx, [eax+edi*1]
    W32(c.ebx, c.ebp);  // 0017BEB9 mov [ebx], ebp
    c.ebp = R32(c.edx + 0x4u);  // 0017BEBB mov ebp, [edx+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 0017BEBE mov [ebx+0x04], ebp
    c.ebp = R32(c.edx + 0x8u);  // 0017BEC1 mov ebp, [edx+0x08]
    W32(c.ebx + 0x8u, c.ebp);  // 0017BEC4 mov [ebx+0x08], ebp
    c.ebp = R32(c.edx + 0xCu);  // 0017BEC7 mov ebp, [edx+0x0C]
    W32(c.ebx + 0xCu, c.ebp);  // 0017BECA mov [ebx+0x0C], ebp
    c.ebp = R32(c.edx + 0x10u);  // 0017BECD mov ebp, [edx+0x10]
    W32(c.ebx + 0x10u, c.ebp);  // 0017BED0 mov [ebx+0x10], ebp
    c.edx = R32(c.edx + 0x14u);  // 0017BED3 mov edx, [edx+0x14]
    W32(c.ebx + 0x14u, c.edx);  // 0017BED6 mov [ebx+0x14], edx
    c.edx = R32(c.esi + 0x8u);  // 0017BED9 mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0017BEDC inc ecx
    c.eax = c.eax + 0x18u;  // 0017BEDD add eax, 0x18
    if (c.ecx < c.edx) goto loc_0017BEB0;  // 0017BEE2 jb 0x0017BEB0
    c.ebx = R32(c.esp + 0x10u);  // 0017BEE4 mov ebx, [esp+0x10]
    c.ebp = Pop(c);  // 0017BEE8 pop ebp
loc_0017BEE9:
    c.eax = R32(c.esi);  // 0017BEE9 mov eax, [esi]
    if (c.eax != 0) {  // 0017BEED jz 0x0017BEF8
        Push(c, c.eax);  // 0017BEEF push eax
        CallAt(c, 0x002F5E10, 0x0017BEF5);  // 0017BEF0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017BEF5 add esp, 0x04
    }
    W32(c.esi, c.edi);  // 0017BEF8 mov [esi], edi
    c.edi = Pop(c);  // 0017BEFA pop edi
    W32(c.esi + 0x4u, c.ebx);  // 0017BEFB mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 0017BEFE pop ebx
loc_0017BEFF:
    c.eax = R32(c.esi + 0x8u);  // 0017BEFF mov eax, [esi+0x08]
    c.ecx = R32(c.esi);  // 0017BF02 mov ecx, [esi]
    c.eax = c.eax + c.eax * 2;  // 0017BF04 lea eax, [eax+eax*2]
    c.edx = c.ecx + c.eax * 8;  // 0017BF07 lea edx, [ecx+eax*8]
    c.eax = R32(c.esp + 0xCu);  // 0017BF0A mov eax, [esp+0x0C]
    c.ecx = R32(c.eax);  // 0017BF0E mov ecx, [eax]
    W32(c.edx, c.ecx);  // 0017BF10 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0017BF12 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0017BF15 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0017BF18 mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0017BF1B mov [edx+0x08], ecx
    c.ecx = R32(c.eax + 0xCu);  // 0017BF1E mov ecx, [eax+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 0017BF21 mov [edx+0x0C], ecx
    c.ecx = R32(c.eax + 0x10u);  // 0017BF24 mov ecx, [eax+0x10]
    W32(c.edx + 0x10u, c.ecx);  // 0017BF27 mov [edx+0x10], ecx
    c.eax = R32(c.eax + 0x14u);  // 0017BF2A mov eax, [eax+0x14]
    W32(c.edx + 0x14u, c.eax);  // 0017BF2D mov [edx+0x14], eax
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 0017BF30 inc [esi+0x08]
    c.esi = Pop(c);  // 0017BF33 pop esi
    c.ecx = Pop(c);  // 0017BF34 pop ecx
    return Ret(c, 0x4);  // 0017BF35 ret 0x04
}

// DynArray_ResizeBytesNoFill (0017BF40)
// DynArray_ResizeBytesNoFill: the count set to n, new data (unfilled) past the capacity; within it, the old count is
// left in the first argument's slot (the game's reuse of it)
void DynArray_ResizeBytesNoFill(X86Context& c) {
    Push(c, c.esi);  // 0017BF40 push esi
    c.esi = c.ecx;  // 0017BF41 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 0017BF43 mov eax, [esi+0x04]
    Push(c, c.edi);  // 0017BF46 push edi
    c.edi = R32(c.esp + 0xCu);  // 0017BF47 mov edi, [esp+0x0C]
    if (c.edi <= c.eax) {  // 0017BF4D jnbe 0x0017BF5E
        c.eax = R32(c.esi + 0x8u);  // 0017BF4F mov eax, [esi+0x08]
        W32(c.esi + 0x8u, c.edi);  // 0017BF52 mov [esi+0x08], edi
        c.edi = Pop(c);  // 0017BF55 pop edi
        W32(c.esp + 0x8u, c.eax);  // 0017BF56 mov [esp+0x08], eax
        c.esi = Pop(c);  // 0017BF5A pop esi
        return Ret(c, 0x8);  // 0017BF5B ret 0x08
    }
    Push(c, c.ebx);  // 0017BF5E push ebx
    Push(c, c.ebp);  // 0017BF5F push ebp
    c.ebp = R32(c.esp + 0x18u);  // 0017BF60 mov ebp, [esp+0x18]
    Push(c, 0x4u);  // 0017BF64 push 0x04
    Push(c, c.ebp);  // 0017BF66 push ebp
    CallAt(c, 0x002FB3D0, 0x0017BF6C);  // 0017BF67 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0017BF6C add esp, 0x08
    c.ebx = c.eax;  // 0017BF6F mov ebx, eax
    c.eax = 0u;  // 0017BF71 xor eax, eax
loc_0017BF73:
    c.ecx = R32(c.esi + 0x8u);  // 0017BF73 mov ecx, [esi+0x08]
    if (c.ecx >= c.edi) c.ecx = c.edi;  // 0017BF78 cmovnb ecx, edi
    if (c.eax < c.ecx) {  // 0017BF7D jnb 0x0017BF8A
        c.ecx = R32(c.esi);  // 0017BF7F mov ecx, [esi]
        SetLow8(c.edx, uint32_t(R8(c.eax + c.ecx * 1)));  // 0017BF81 mov dl, byte ptr [eax+ecx*1]
        W8(c.ebx + c.eax * 1, uint8_t((c.edx & 0xFF)));  // 0017BF84 mov byte ptr [ebx+eax*1], dl
        c.eax = c.eax + 1u;  // 0017BF87 inc eax
        goto loc_0017BF73;  // 0017BF88 jmp 0x0017BF73
    }
    c.eax = R32(c.esi);  // 0017BF8A mov eax, [esi]
    if (c.eax != 0) {  // 0017BF8E jz 0x0017BF99
        Push(c, c.eax);  // 0017BF90 push eax
        CallAt(c, 0x002F5E10, 0x0017BF96);  // 0017BF91 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017BF96 add esp, 0x04
    }
    W32(c.esi + 0x4u, c.ebp);  // 0017BF99 mov [esi+0x04], ebp
    c.ebp = Pop(c);  // 0017BF9C pop ebp
    W32(c.esi, c.ebx);  // 0017BF9D mov [esi], ebx
    c.ebx = Pop(c);  // 0017BF9F pop ebx
    W32(c.esi + 0x8u, c.edi);  // 0017BFA0 mov [esi+0x08], edi
    c.edi = Pop(c);  // 0017BFA3 pop edi
    c.esi = Pop(c);  // 0017BFA4 pop esi
    return Ret(c, 0x8);  // 0017BFA5 ret 0x08
}

// std_UninitializedFillN4 (0017CBE0)
// std::uninitialized_fill_n of words: count words at dest set to *value (no stores through a null dest); returns
// dest's end, or 0 for no words. ecx 0 and edx value when anything is filled
void std_UninitializedFillN4(X86Context& c) {
    c.eax = R32(c.esp + 0xCu);  // 0017CBE0 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 0017CBE4 push esi
    c.esi = R32(c.esp + 0xCu);  // 0017CBE5 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0017CBE9 push edi
    c.edi = R32(c.esp + 0xCu);  // 0017CBEA mov edi, [esp+0x0C]
    Push(c, c.eax);  // 0017CBEE push eax
    Push(c, c.ecx);  // 0017CBEF push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0017CBF0 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0017CBF4 push ecx
    Push(c, c.esi);  // 0017CBF5 push esi
    Push(c, c.edi);  // 0017CBF6 push edi
    CallAt(c, 0x0017C180, 0x0017CBFC);  // 0017CBF7 call 0x0017C180
    c.esp = c.esp + 0x14u;  // 0017CBFC add esp, 0x14
    c.eax = c.edi + c.esi * 4;  // 0017CBFF lea eax, [edi+esi*4]
    c.edi = Pop(c);  // 0017CC02 pop edi
    c.esi = Pop(c);  // 0017CC03 pop esi
    return Ret(c, 0xC);  // 0017CC04 ret 0x0C
}

// std_vector_Erase4 (0017CD50)
// std_vector_Erase4: words [first, last) taken out of a vector of words (this in ecx, +0x08 its end), the rest moved
// down; the iterator to where they were, at out
void std_vector_Erase4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 0017CD50 mov eax, [esp+0x0C]
    Push(c, c.edi);  // 0017CD54 push edi
    c.edi = R32(c.esp + 0xCu);  // 0017CD55 mov edi, [esp+0x0C]
    if (c.edi == c.eax) goto loc_0017CD7B;  // 0017CD5B jz 0x0017CD7B
    Push(c, c.esi);  // 0017CD5D push esi
    c.esi = R32(c.ecx + 0x8u);  // 0017CD5E mov esi, [ecx+0x08]
    ua = c.eax; ub = c.esi;
    c.edx = c.edi;  // 0017CD63 mov edx, edi
    if (ua == ub) goto loc_0017CD77;  // 0017CD65 jz 0x0017CD77
    Push(c, c.ebx);  // 0017CD67 push ebx
loc_0017CD68:
    c.ebx = R32(c.eax);  // 0017CD68 mov ebx, [eax]
    W32(c.edx, c.ebx);  // 0017CD6A mov [edx], ebx
    c.eax = c.eax + 0x4u;  // 0017CD6C add eax, 0x04
    c.edx = c.edx + 0x4u;  // 0017CD6F add edx, 0x04
    if (c.eax != c.esi) goto loc_0017CD68;  // 0017CD74 jnz 0x0017CD68
    c.ebx = Pop(c);  // 0017CD76 pop ebx
loc_0017CD77:
    W32(c.ecx + 0x8u, c.edx);  // 0017CD77 mov [ecx+0x08], edx
    c.esi = Pop(c);  // 0017CD7A pop esi
loc_0017CD7B:
    c.eax = R32(c.esp + 0x8u);  // 0017CD7B mov eax, [esp+0x08]
    W32(c.eax, c.edi);  // 0017CD7F mov [eax], edi
    c.edi = Pop(c);  // 0017CD81 pop edi
    return Ret(c, 0xC);  // 0017CD82 ret 0x0C
}

// Pak_ReportProgress (0028BD30)
// Pak_ReportProgress: the pak's progress callback (+0x35c; nothing without one) called with its share of the load:
// 1 - done - start (0x0083eb20, 0x008d9d40, 0x008d9d3c) plus done times fraction, the callback's float argument in
// the slot of the game's push ecx; ecx back from that slot, eax and edx as the callback leaves them, xmm0 and xmm1 as
// the game leaves them
void Pak_ReportProgress(X86Context& c) {
    c.eax = R32(c.eax + 0x35Cu);  // 0028BD30 mov eax, [eax+0x35C]
    if (c.eax != 0) {  // 0028BD38 jz 0x0028BD69
        LoadSS(c, 0, R32(0x8D9D40u));  // 0028BD3A movss xmm0, dword ptr [0x008D9D40]
        LoadSS(c, 1, R32(0x83EB20u));  // 0028BD42 movss xmm1, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0028BD4A subss xmm1, xmm0
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x8D9D3Cu);  // 0028BD4E subss xmm1, [0x008D9D3C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 0028BD56 mulss xmm0, [esp+0x04]
        Push(c, c.ecx);  // 0028BD5C push ecx
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0028BD5D addss xmm1, xmm0
        W32(c.esp, c.xmm[1].u[0]);  // 0028BD61 movss [esp], xmm1
        CallAt(c, c.eax, 0x0028BD68);  // 0028BD66 call eax
        c.ecx = Pop(c);  // 0028BD68 pop ecx
    }
    return Ret(c, 0x4);  // 0028BD69 ret 0x04
}

// Pak_CountActiveSlots (0028E040)
// Pak_CountActiveSlots: the stream memory slots in use (StreamMem_CountUsed 0x0028d480 of the slot mask at +0x54,
// over the stream memory 0x0095f62c) summed over the pak's zone records (list at +0x368, its head node +0x36c) whose
// priority (Zone_UpdatePriority 0x0028c870 of the record's memory context +0x78, found by its id +0x74 with
// MemContext_FindById over 0x0095f638 the first time) is not 0x0083eafc; the walk stops at a record with no next.
// The calls go at the game's esp
void Pak_CountActiveSlots(X86Context& c) {
    Push(c, c.ebx);  // 0028E040 push ebx
    Push(c, c.ebp);  // 0028E041 push ebp
    Push(c, c.esi);  // 0028E042 push esi
    c.esi = R32(c.eax + 0x368u);  // 0028E043 mov esi, [eax+0x368]
    c.ebp = 0u;  // 0028E049 xor ebp, ebp
    if (c.esi != 0) {  // 0028E04D jz 0x0028E053
        c.ebx = R32(c.esi);  // 0028E04F mov ebx, [esi]
        goto loc_0028E055;  // 0028E051 jmp 0x0028E055
    }
    c.ebx = 0u;  // 0028E053 xor ebx, ebx
loc_0028E055:
    c.eax = c.eax + 0x36Cu;  // 0028E055 add eax, 0x36C
    if (c.esi == c.eax) goto loc_0028E0AA;  // 0028E05C jz 0x0028E0AA
    if (c.ebx == 0) goto loc_0028E0AA;  // 0028E060 jz 0x0028E0AA
    Push(c, c.edi);  // 0028E062 push edi
loc_0028E063:
    c.eax = R32(c.esi + 0x78u);  // 0028E063 mov eax, [esi+0x78]
    if (c.eax == 0) {  // 0028E068 jnz 0x0028E07C
        c.eax = R32(c.esi + 0x74u);  // 0028E06A mov eax, [esi+0x74]
        c.ecx = R32(0x95F638u);  // 0028E06D mov ecx, [0x0095F638]
        Push(c, c.eax);  // 0028E073 push eax
        CallAt(c, 0x0028E550, 0x0028E079);  // 0028E074 call 0x0028E550
        W32(c.esi + 0x78u, c.eax);  // 0028E079 mov [esi+0x78], eax
    }
    c.ecx = R32(c.esi + 0x78u);  // 0028E07C mov ecx, [esi+0x78]
    CallAt(c, 0x0028C870, 0x0028E084);  // 0028E07F call 0x0028C870
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0028E08B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0028E08F jnp 0x0028E0A1
        c.ecx = R32(0x95F62Cu);  // 0028E091 mov ecx, [0x0095F62C]
        c.edi = c.esi + 0x54u;  // 0028E097 lea edi, [esi+0x54]
        CallAt(c, 0x0028D480, 0x0028E09F);  // 0028E09A call 0x0028D480
        c.ebp = c.ebp + c.eax;  // 0028E09F add ebp, eax
    }
    c.esi = c.ebx;  // 0028E0A1 mov esi, ebx
    c.ebx = R32(c.ebx);  // 0028E0A3 mov ebx, [ebx]
    if (c.ebx != 0) goto loc_0028E063;  // 0028E0A7 jnz 0x0028E063
    c.edi = Pop(c);  // 0028E0A9 pop edi
loc_0028E0AA:
    c.esi = Pop(c);  // 0028E0AA pop esi
    c.eax = c.ebp;  // 0028E0AB mov eax, ebp
    c.ebp = Pop(c);  // 0028E0AD pop ebp
    c.ebx = Pop(c);  // 0028E0AE pop ebx
    return Ret(c);  // 0028E0AF ret
}

// Pak_UpdateLoadProgress (0028E180)
// Pak_UpdateLoadProgress: the pak's (edx) load progress passed to its callback (+0x35c, none: nothing): over its
// requests (from +0x368 linked by +0, the list's own head +0x36c meaning none; the last one is not counted), a request
// not in state 1 (+0xdc) counts its load bits (LoadBits_Progress of +0x54); one in state 1 reading (+0xe0 2 or 3)
// counts its file entry's items (the 24-byte entry +0x80 of +0x7c's +8: count +0xc, 28-byte items +0x10) flagged 4
// whose size (+0x18) is the stream memory's slot size (0x95f62c +0x14, 1) or half of it (one half). The total over
// the slot count (+0x10, unsigned, x87) times 1 - 0x8d9d3c - 0x8d9d40 is the callback's argument. The registers as the
// callback leaves them
void Pak_UpdateLoadProgress(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x1Cu;  // 0028E180 sub esp, 0x1C
    Push(c, c.esi);  // 0028E183 push esi
    c.esi = R32(c.edx + 0x35Cu);  // 0028E184 mov esi, [edx+0x35C]
    ua = c.esi;
    W32(c.esp + 0x10u, c.esi);  // 0028E18C mov [esp+0x10], esi
    if (ua == 0) goto loc_0028E3D1;  // 0028E190 jz 0x0028E3D1
    Push(c, c.ebx);  // 0028E196 push ebx
    c.ebx = R32(0x95F62Cu);  // 0028E197 mov ebx, [0x0095F62C]
    c.eax = R32(c.ebx + 0x10u);  // 0028E19D mov eax, [ebx+0x10]
    { uint32_t ea = (uint32_t)(c.ebx + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0028E1A0 fild [ebx+0x10]
    if (int32_t(c.eax) < 0) {  // 0028E1A5 jnl 0x0028E1AD
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028E1A7 fadd [0x0083EB2C]
    }
    c.eax = R32(c.edx + 0x368u);  // 0028E1AD mov eax, [edx+0x368]
    FstpF(c, c.esp + 0x18u);  // 0028E1B3 fstp [esp+0x18]
    ua = c.eax;
    c.xmm[0] = X86Xmm{};  // 0028E1B9 xorps xmm0, xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0028E1BC movss [esp+0x08], xmm0
    if (ua != 0) {  // 0028E1C2 jz 0x0028E1C8
        c.ecx = R32(c.eax);  // 0028E1C4 mov ecx, [eax]
        goto loc_0028E1CA;  // 0028E1C6 jmp 0x0028E1CA
    }
    c.ecx = 0u;  // 0028E1C8 xor ecx, ecx
loc_0028E1CA:
    c.edx = c.edx + 0x36Cu;  // 0028E1CA add edx, 0x36C
    if (c.eax == c.edx) {  // 0028E1D2 jnz 0x0028E1D8
        c.ecx = 0u;  // 0028E1D4 xor ecx, ecx
        c.eax = 0u;  // 0028E1D6 xor eax, eax
    }
    ua = c.ecx;
    W32(c.esp + 0x20u, c.ecx);  // 0028E1DA mov [esp+0x20], ecx
    if (ua == 0) goto loc_0028E3A3;  // 0028E1DE jz 0x0028E3A3
    Push(c, c.ebp);  // 0028E1E4 push ebp
    Push(c, c.edi);  // 0028E1E5 push edi
    goto loc_0028E1F0;  // 0028E1E6 jmp 0x0028E1F0
loc_0028E1F0:
    if (R32(c.eax + 0xDCu) != 0x1u) goto loc_0028E377;  // 0028E1F7 jnz 0x0028E377
    c.ecx = R32(c.eax + 0xE0u);  // 0028E1FD mov ecx, [eax+0xE0]
    if (c.ecx != 0x2u) {  // 0028E206 jz 0x0028E211
        if (c.ecx != 0x3u) goto loc_0028E38B;  // 0028E20B jnz 0x0028E38B
    }
    c.ecx = R32(c.eax + 0x80u);  // 0028E211 mov ecx, [eax+0x80]
    c.eax = R32(c.eax + 0x7Cu);  // 0028E217 mov eax, [eax+0x7C]
    c.eax = R32(c.eax + 0x8u);  // 0028E21A mov eax, [eax+0x08]
    c.ecx = c.ecx + c.ecx * 2;  // 0028E21D lea ecx, [ecx+ecx*2]
    c.edi = uint32_t(R16(c.eax + c.ecx * 8 + 0xCu));  // 0028E220 movzx edi, word ptr [eax+ecx*8+0x0C]
    c.eax = c.eax + c.ecx * 8;  // 0028E225 lea eax, [eax+ecx*8]
    c.edx = 0u;  // 0028E228 xor edx, edx
    ua = c.edi; ub = 0x4u;
    W32(c.esp + 0x18u, c.eax);  // 0028E22D mov [esp+0x18], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0028E32E;  // 0028E231 jl 0x0028E32E
    c.eax = R32(c.eax + 0x10u);  // 0028E237 mov eax, [eax+0x10]
    c.esi = c.edi - 0x4u;  // 0028E23A lea esi, [edi-0x04]
    c.ebp = c.eax + 0x18u;  // 0028E23D lea ebp, [eax+0x18]
    c.esi = c.esi >> 2u;  // 0028E240 shr esi, 0x02
    c.eax = c.eax + 0x34u;  // 0028E243 add eax, 0x34
    c.esi = c.esi + 1u;  // 0028E246 inc esi
    c.ecx = c.esi * 4;  // 0028E247 lea ecx, [esi*4]
    W32(c.esp + 0x14u, c.ecx);  // 0028E24E mov [esp+0x14], ecx
loc_0028E252:
    if ((uint32_t(R8(c.ebp - 0xCu)) & 0x4u) == 0) goto loc_0028E298;  // 0028E256 jz 0x0028E298
    c.ecx = R32(c.ebx + 0x14u);  // 0028E258 mov ecx, [ebx+0x14]
    c.edx = R32(c.ebp);  // 0028E25B mov edx, [ebp]
    if (c.edx == c.ecx) {  // 0028E260 jnz 0x0028E276
        LoadSS(c, 2, R32(0x83EB20u));  // 0028E262 movss xmm2, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0028E26A addss xmm0, xmm2
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0028E26E movss [esp+0x10], xmm0
        goto loc_0028E2A0;  // 0028E274 jmp 0x0028E2A0
    }
    c.ecx = c.ecx >> 1u;  // 0028E276 shr ecx, 0x01
    if (c.edx != c.ecx) goto loc_0028E298;  // 0028E27A jnz 0x0028E298
    LoadSS(c, 1, R32(0x83EB24u));  // 0028E27C movss xmm1, dword ptr [0x0083EB24]
    LoadSS(c, 2, R32(0x83EB20u));  // 0028E284 movss xmm2, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0028E28C addss xmm0, xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0028E290 movss [esp+0x10], xmm0
    goto loc_0028E2A8;  // 0028E296 jmp 0x0028E2A8
loc_0028E298:
    LoadSS(c, 2, R32(0x83EB20u));  // 0028E298 movss xmm2, dword ptr [0x0083EB20]
loc_0028E2A0:
    LoadSS(c, 1, R32(0x83EB24u));  // 0028E2A0 movss xmm1, dword ptr [0x0083EB24]
loc_0028E2A8:
    if ((uint32_t(R8(c.eax - 0xCu)) & 0x4u) == 0) goto loc_0028E2CD;  // 0028E2AC jz 0x0028E2CD
    c.ecx = R32(c.ebx + 0x14u);  // 0028E2AE mov ecx, [ebx+0x14]
    c.edx = R32(c.eax);  // 0028E2B1 mov edx, [eax]
    if (c.edx == c.ecx) {  // 0028E2B5 jnz 0x0028E2BD
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0028E2B7 addss xmm0, xmm2
        goto loc_0028E2C7;  // 0028E2BB jmp 0x0028E2C7
    }
    c.ecx = c.ecx >> 1u;  // 0028E2BD shr ecx, 0x01
    if (c.edx != c.ecx) goto loc_0028E2CD;  // 0028E2C1 jnz 0x0028E2CD
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0028E2C3 addss xmm0, xmm1
loc_0028E2C7:
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0028E2C7 movss [esp+0x10], xmm0
loc_0028E2CD:
    if ((uint32_t(R8(c.eax + 0x10u)) & 0x4u) == 0) goto loc_0028E2F3;  // 0028E2D1 jz 0x0028E2F3
    c.ecx = R32(c.ebx + 0x14u);  // 0028E2D3 mov ecx, [ebx+0x14]
    c.edx = R32(c.eax + 0x1Cu);  // 0028E2D6 mov edx, [eax+0x1C]
    if (c.edx == c.ecx) {  // 0028E2DB jnz 0x0028E2E3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0028E2DD addss xmm0, xmm2
        goto loc_0028E2ED;  // 0028E2E1 jmp 0x0028E2ED
    }
    c.ecx = c.ecx >> 1u;  // 0028E2E3 shr ecx, 0x01
    if (c.edx != c.ecx) goto loc_0028E2F3;  // 0028E2E7 jnz 0x0028E2F3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0028E2E9 addss xmm0, xmm1
loc_0028E2ED:
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0028E2ED movss [esp+0x10], xmm0
loc_0028E2F3:
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x4u) == 0) goto loc_0028E319;  // 0028E2F7 jz 0x0028E319
    c.ecx = R32(c.ebx + 0x14u);  // 0028E2F9 mov ecx, [ebx+0x14]
    c.edx = R32(c.eax + 0x38u);  // 0028E2FC mov edx, [eax+0x38]
    if (c.edx == c.ecx) {  // 0028E301 jnz 0x0028E309
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0028E303 addss xmm0, xmm2
        goto loc_0028E313;  // 0028E307 jmp 0x0028E313
    }
    c.ecx = c.ecx >> 1u;  // 0028E309 shr ecx, 0x01
    if (c.edx != c.ecx) goto loc_0028E319;  // 0028E30D jnz 0x0028E319
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0028E30F addss xmm0, xmm1
loc_0028E313:
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0028E313 movss [esp+0x10], xmm0
loc_0028E319:
    c.ebp = c.ebp + 0x70u;  // 0028E319 add ebp, 0x70
    c.eax = c.eax + 0x70u;  // 0028E31C add eax, 0x70
    c.esi = c.esi - 1u;  // 0028E31F dec esi
    if (c.esi != 0) goto loc_0028E252;  // 0028E320 jnz 0x0028E252
    c.edx = R32(c.esp + 0x14u);  // 0028E326 mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x18u);  // 0028E32A mov eax, [esp+0x18]
loc_0028E32E:
    if (int32_t(c.edx) >= int32_t(c.edi)) goto loc_0028E38B;  // 0028E330 jnl 0x0028E38B
    c.eax = R32(c.eax + 0x10u);  // 0028E332 mov eax, [eax+0x10]
    c.ecx = c.edx;  // 0028E335 mov ecx, edx
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 0028E337 imul ecx, ecx, 0x1C
    c.edi = c.edi - c.edx;  // 0028E33A sub edi, edx
    c.ecx = c.eax + c.ecx * 1 + 0x18u;  // 0028E33C lea ecx, [eax+ecx*1+0x18]
    c.esi = c.edi;  // 0028E340 mov esi, edi
loc_0028E342:
    if ((uint32_t(R8(c.ecx - 0xCu)) & 0x4u) == 0) goto loc_0028E36F;  // 0028E346 jz 0x0028E36F
    c.eax = R32(c.ebx + 0x14u);  // 0028E348 mov eax, [ebx+0x14]
    c.edx = R32(c.ecx);  // 0028E34B mov edx, [ecx]
    if (c.edx == c.eax) {  // 0028E34F jnz 0x0028E35B
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB20u));  // 0028E351 addss xmm0, [0x0083EB20]
        goto loc_0028E369;  // 0028E359 jmp 0x0028E369
    }
    c.eax = c.eax >> 1u;  // 0028E35B shr eax, 0x01
    if (c.edx != c.eax) goto loc_0028E36F;  // 0028E35F jnz 0x0028E36F
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 0028E361 addss xmm0, [0x0083EB24]
loc_0028E369:
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0028E369 movss [esp+0x10], xmm0
loc_0028E36F:
    c.ecx = c.ecx + 0x1Cu;  // 0028E36F add ecx, 0x1C
    c.esi = c.esi - 1u;  // 0028E372 dec esi
    if (c.esi != 0) goto loc_0028E342;  // 0028E373 jnz 0x0028E342
    goto loc_0028E38B;  // 0028E375 jmp 0x0028E38B
loc_0028E377:
    c.eax = c.eax + 0x54u;  // 0028E377 add eax, 0x54
    CallAt(c, 0x00024A30, 0x0028E37F);  // 0028E37A call 0x00024A30
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0028E37F addss xmm0, [esp+0x10]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0028E385 movss [esp+0x10], xmm0
loc_0028E38B:
    c.eax = R32(c.esp + 0x28u);  // 0028E38B mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 0028E38F mov ecx, [eax]
    ua = c.ecx;
    W32(c.esp + 0x28u, c.ecx);  // 0028E393 mov [esp+0x28], ecx
    if (ua != 0) goto loc_0028E1F0;  // 0028E397 jnz 0x0028E1F0
    c.esi = R32(c.esp + 0x1Cu);  // 0028E39D mov esi, [esp+0x1C]
    c.edi = Pop(c);  // 0028E3A1 pop edi
    c.ebp = Pop(c);  // 0028E3A2 pop ebp
loc_0028E3A3:
    LoadSS(c, 1, R32(0x83EB20u));  // 0028E3A3 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x8D9D3Cu);  // 0028E3AB subss xmm1, [0x008D9D3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x8D9D40u);  // 0028E3B3 subss xmm1, [0x008D9D40]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x18u);  // 0028E3BB divss xmm0, [esp+0x18]
    Push(c, c.ecx);  // 0028E3C1 push ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0028E3C2 mulss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 0028E3C6 movss [esp], xmm1
    CallAt(c, c.esi, 0x0028E3CD);  // 0028E3CB call esi
    c.esp = c.esp + 0x4u;  // 0028E3CD add esp, 0x04
    c.ebx = Pop(c);  // 0028E3D0 pop ebx
loc_0028E3D1:
    c.esi = Pop(c);  // 0028E3D1 pop esi
    c.esp = c.esp + 0x1Cu;  // 0028E3D2 add esp, 0x1C
    return Ret(c);  // 0028E3D5 ret
}

// Pak_FindZone (0028FAD0)
// Pak_FindZone: the zone of the pak (in eax) for the key in ecx: its zone map (+0x18; 0 for none) looked up by the
// key's address (0x000249a0, stdcall, the map's +8 in ebx; the key in the game's frame local, the call at the game's
// esp), the found index (0 when not below the map's +0x10) into the map's zones (+0x14); 0 when not found. ecx the
// key back from that local, edx as the lookup leaves it
void Pak_FindZone(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0028FAD0 push ecx
    Push(c, c.esi);  // 0028FAD1 push esi
    c.esi = R32(c.eax + 0x18u);  // 0028FAD2 mov esi, [eax+0x18]
    if (c.esi != 0) {  // 0028FAD7 jz 0x0028FAF0
        Push(c, c.ebx);  // 0028FAD9 push ebx
        c.edx = c.esp + 0x8u;  // 0028FADA lea edx, [esp+0x08]
        Push(c, c.edx);  // 0028FADE push edx
        c.ebx = c.esi + 0x8u;  // 0028FADF lea ebx, [esi+0x08]
        W32(c.esp + 0xCu, c.ecx);  // 0028FAE2 mov [esp+0x0C], ecx
        CallAt(c, 0x000249A0, 0x0028FAEB);  // 0028FAE6 call 0x000249A0
        ua = c.eax;
        c.ebx = Pop(c);  // 0028FAED pop ebx
        if (ua != 0) goto loc_0028FAF5;  // 0028FAEE jnz 0x0028FAF5
    }
    c.eax = 0u;  // 0028FAF0 xor eax, eax
    c.esi = Pop(c);  // 0028FAF2 pop esi
    c.ecx = Pop(c);  // 0028FAF3 pop ecx
    return Ret(c);  // 0028FAF4 ret
loc_0028FAF5:
    c.eax = R32(c.eax);  // 0028FAF5 mov eax, [eax]
    if (c.eax >= R32(c.esi + 0x10u)) {  // 0028FAFA jb 0x0028FAFE
        c.eax = 0u;  // 0028FAFC xor eax, eax
    }
    c.ecx = R32(c.esi + 0x14u);  // 0028FAFE mov ecx, [esi+0x14]
    c.eax = R32(c.ecx + c.eax * 4);  // 0028FB01 mov eax, [ecx+eax*4]
    c.esi = Pop(c);  // 0028FB04 pop esi
    c.ecx = Pop(c);  // 0028FB05 pop ecx
    return Ret(c);  // 0028FB06 ret
}

// Com_Prefetch (002939D0)
// Com_Prefetch: for the read modes (0 and 2), a block of up to 0x1000 bytes touched one 0x20-byte line at a time (the
// reads only warm the cache, so nothing is read here). eax 0 for those modes, else mode - 2; ecx 0 after the loop
void Com_Prefetch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002939D0 push ebp
    c.ebp = c.esp;  // 002939D1 mov ebp, esp
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 002939D3 sub eax, 0x00
    if (ua != ub) {  // 002939D6 jz 0x002939DD
        ua = c.eax; ub = 0x2u;
        c.eax = c.eax - 0x2u;  // 002939D8 sub eax, 0x02
        if (ua != ub) goto loc_00293A09;  // 002939DB jnz 0x00293A09
    }
    Push(c, c.ebx);  // 002939DD push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002939DE mov ebx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0xCu);  // 002939E1 mov ecx, [ebp+0x0C]
    if (int32_t(c.ecx) > int32_t(0x1000u)) {  // 002939EA jle 0x002939F1
        c.ecx = 0x1000u;  // 002939EC mov ecx, 0x1000
    }
    c.ecx = c.ecx + 0x1Fu;  // 002939F1 add ecx, 0x1F
    c.ecx = c.ecx >> 5u;  // 002939F4 shr ecx, 0x05
    if (c.ecx == 0) goto loc_00293A08;  // 002939F7 jz 0x00293A08
    goto loc_00293A00;  // 002939F9 jmp 0x00293A00
loc_00293A00:
    c.ebx = c.ebx + 0x20u;  // 00293A02 add ebx, 0x20
    c.ecx = c.ecx - 1u;  // 00293A05 dec ecx
    if (c.ecx != 0) goto loc_00293A00;  // 00293A06 jnz 0x00293A00
loc_00293A08:
    c.ebx = Pop(c);  // 00293A08 pop ebx
loc_00293A09:
    c.ebp = Pop(c);  // 00293A09 pop ebp
    return Ret(c);  // 00293A0A ret
}

// Com_MemcpyPrefetch (00293AB0)
// Com_MemcpyPrefetch: n bytes from src to dst: the source's first 4 KiB touched a cache line at a time, then the
// 32-byte blocks copied from the last one down, then the rest (16, 8, 4, 2 and 1 bytes) forward, as the game's
// copy does it (so overlapping blocks come out as the game's do). eax, ecx and edx as the copy leaves them
void Com_MemcpyPrefetch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00293AB0 push ebp
    c.ebp = c.esp;  // 00293AB1 mov ebp, esp
    Push(c, c.ebx);  // 00293AB3 push ebx
    Push(c, c.esi);  // 00293AB4 push esi
    Push(c, c.edi);  // 00293AB5 push edi
    c.ebx = R32(c.ebp + 0xCu);  // 00293AB6 mov ebx, [ebp+0x0C]
    c.ecx = R32(c.ebp + 0x10u);  // 00293AB9 mov ecx, [ebp+0x10]
    if (int32_t(c.ecx) > int32_t(0x1000u)) {  // 00293AC2 jle 0x00293AC9
        c.ecx = 0x1000u;  // 00293AC4 mov ecx, 0x1000
    }
    c.ecx = c.ecx + 0x1Fu;  // 00293AC9 add ecx, 0x1F
    c.ecx = c.ecx >> 5u;  // 00293ACC shr ecx, 0x05
    if (c.ecx == 0) goto loc_00293AE8;  // 00293ACF jz 0x00293AE8
    goto loc_00293AE0;  // 00293AD1 jmp 0x00293AE0
loc_00293AE0:
    c.ebx = c.ebx + 0x20u;  // 00293AE2 add ebx, 0x20
    c.ecx = c.ecx - 1u;  // 00293AE5 dec ecx
    if (c.ecx != 0) goto loc_00293AE0;  // 00293AE6 jnz 0x00293AE0
loc_00293AE8:
    Push(c, c.edi);  // 00293AE8 push edi
    Push(c, c.esi);  // 00293AE9 push esi
    c.ecx = R32(c.ebp + 0x10u);  // 00293AEA mov ecx, [ebp+0x10]
    if (c.ecx == 0x0u) goto loc_00293BD0;  // 00293AF0 jz 0x00293BD0
    c.edx = R32(c.ebp + 0x8u);  // 00293AF6 mov edx, [ebp+0x08]
    c.ebx = R32(c.ebp + 0xCu);  // 00293AF9 mov ebx, [ebp+0x0C]
    if (int32_t(c.ecx) < int32_t(0x20u)) goto loc_00293B61;  // 00293AFF jl 0x00293B61
    c.edi = c.ecx;  // 00293B01 mov edi, ecx
    c.edi = c.edi & 0xFFFFFFE0u;  // 00293B03 and edi, 0xFFFFFFE0
    c.edi = c.edi - 0x20u;  // 00293B06 sub edi, 0x20
    // 00293B09 lea esp, [esp] (filler)
loc_00293B10:
    c.eax = R32(c.ebx + c.edi * 1);  // 00293B10 mov eax, [ebx+edi*1]
    c.esi = R32(c.ebx + c.edi * 1 + 0x4u);  // 00293B13 mov esi, [ebx+edi*1+0x04]
    W32(c.edx + c.edi * 1, c.eax);  // 00293B17 mov [edx+edi*1], eax
    W32(c.edx + c.edi * 1 + 0x4u, c.esi);  // 00293B1A mov [edx+edi*1+0x04], esi
    c.eax = R32(c.ebx + c.edi * 1 + 0x8u);  // 00293B1E mov eax, [ebx+edi*1+0x08]
    c.esi = R32(c.ebx + c.edi * 1 + 0xCu);  // 00293B22 mov esi, [ebx+edi*1+0x0C]
    W32(c.edx + c.edi * 1 + 0x8u, c.eax);  // 00293B26 mov [edx+edi*1+0x08], eax
    W32(c.edx + c.edi * 1 + 0xCu, c.esi);  // 00293B2A mov [edx+edi*1+0x0C], esi
    c.eax = R32(c.ebx + c.edi * 1 + 0x10u);  // 00293B2E mov eax, [ebx+edi*1+0x10]
    c.esi = R32(c.ebx + c.edi * 1 + 0x14u);  // 00293B32 mov esi, [ebx+edi*1+0x14]
    W32(c.edx + c.edi * 1 + 0x10u, c.eax);  // 00293B36 mov [edx+edi*1+0x10], eax
    W32(c.edx + c.edi * 1 + 0x14u, c.esi);  // 00293B3A mov [edx+edi*1+0x14], esi
    c.eax = R32(c.ebx + c.edi * 1 + 0x18u);  // 00293B3E mov eax, [ebx+edi*1+0x18]
    c.esi = R32(c.ebx + c.edi * 1 + 0x1Cu);  // 00293B42 mov esi, [ebx+edi*1+0x1C]
    W32(c.edx + c.edi * 1 + 0x18u, c.eax);  // 00293B46 mov [edx+edi*1+0x18], eax
    W32(c.edx + c.edi * 1 + 0x1Cu, c.esi);  // 00293B4A mov [edx+edi*1+0x1C], esi
    ua = c.edi; ub = 0x20u;
    c.edi = c.edi - 0x20u;  // 00293B4E sub edi, 0x20
    if (int32_t(ua) >= int32_t(ub)) goto loc_00293B10;  // 00293B51 jnl 0x00293B10
    c.edi = c.ecx;  // 00293B53 mov edi, ecx
    c.edi = c.edi & 0xFFFFFFE0u;  // 00293B55 and edi, 0xFFFFFFE0
    c.ebx = c.ebx + c.edi;  // 00293B58 add ebx, edi
    c.edx = c.edx + c.edi;  // 00293B5A add edx, edi
    c.ecx = c.ecx & 0x1Fu;  // 00293B5C and ecx, 0x1F
    if (c.ecx == 0) goto loc_00293BD0;  // 00293B5F jz 0x00293BD0
loc_00293B61:
    if (int32_t(c.ecx) >= int32_t(0x10u)) {  // 00293B64 jl 0x00293B85
        c.eax = R32(c.ebx);  // 00293B66 mov eax, [ebx]
        W32(c.edx, c.eax);  // 00293B68 mov [edx], eax
        c.eax = R32(c.ebx + 0x4u);  // 00293B6A mov eax, [ebx+0x04]
        W32(c.edx + 0x4u, c.eax);  // 00293B6D mov [edx+0x04], eax
        c.eax = R32(c.ebx + 0x8u);  // 00293B70 mov eax, [ebx+0x08]
        W32(c.edx + 0x8u, c.eax);  // 00293B73 mov [edx+0x08], eax
        c.eax = R32(c.ebx + 0xCu);  // 00293B76 mov eax, [ebx+0x0C]
        W32(c.edx + 0xCu, c.eax);  // 00293B79 mov [edx+0x0C], eax
        c.ecx = c.ecx - 0x10u;  // 00293B7C sub ecx, 0x10
        c.ebx = c.ebx + 0x10u;  // 00293B7F add ebx, 0x10
        c.edx = c.edx + 0x10u;  // 00293B82 add edx, 0x10
    }
    if (int32_t(c.ecx) >= int32_t(0x8u)) {  // 00293B88 jl 0x00293B9D
        c.eax = R32(c.ebx);  // 00293B8A mov eax, [ebx]
        W32(c.edx, c.eax);  // 00293B8C mov [edx], eax
        c.eax = R32(c.ebx + 0x4u);  // 00293B8E mov eax, [ebx+0x04]
        c.ecx = c.ecx - 0x8u;  // 00293B91 sub ecx, 0x08
        W32(c.edx + 0x4u, c.eax);  // 00293B94 mov [edx+0x04], eax
        c.ebx = c.ebx + 0x8u;  // 00293B97 add ebx, 0x08
        c.edx = c.edx + 0x8u;  // 00293B9A add edx, 0x08
    }
    if (int32_t(c.ecx) >= int32_t(0x4u)) {  // 00293BA0 jl 0x00293BAF
        c.eax = R32(c.ebx);  // 00293BA2 mov eax, [ebx]
        c.ebx = c.ebx + 0x4u;  // 00293BA4 add ebx, 0x04
        c.ecx = c.ecx - 0x4u;  // 00293BA7 sub ecx, 0x04
        W32(c.edx, c.eax);  // 00293BAA mov [edx], eax
        c.edx = c.edx + 0x4u;  // 00293BAC add edx, 0x04
    }
    if (int32_t(c.ecx) >= int32_t(0x2u)) {  // 00293BB2 jl 0x00293BC7
        SetLow16(c.eax, uint32_t(R16(c.ebx)));  // 00293BB4 mov ax, word ptr [ebx]
        ua = c.ecx; ub = 0x3u;
        W16(c.edx, uint16_t((c.eax & 0xFFFF)));  // 00293BBA mov word ptr [edx], ax
        if (int32_t(ua) < int32_t(ub)) goto loc_00293BD0;  // 00293BBD jl 0x00293BD0
        SetLow8(c.eax, uint32_t(R8(c.ebx + 0x2u)));  // 00293BBF mov al, byte ptr [ebx+0x02]
        W8(c.edx + 0x2u, uint8_t((c.eax & 0xFF)));  // 00293BC2 mov byte ptr [edx+0x02], al
        goto loc_00293BD0;  // 00293BC5 jmp 0x00293BD0
    }
    if (int32_t(c.ecx) < int32_t(0x1u)) goto loc_00293BD0;  // 00293BCA jl 0x00293BD0
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 00293BCC mov al, byte ptr [ebx]
    W8(c.edx, uint8_t((c.eax & 0xFF)));  // 00293BCE mov byte ptr [edx], al
loc_00293BD0:
    c.esi = Pop(c);  // 00293BD0 pop esi
    c.edi = Pop(c);  // 00293BD1 pop edi
    c.edi = Pop(c);  // 00293BD2 pop edi
    c.esi = Pop(c);  // 00293BD3 pop esi
    c.ebx = Pop(c);  // 00293BD4 pop ebx
    c.ebp = Pop(c);  // 00293BD5 pop ebp
    return Ret(c);  // 00293BD6 ret
}

// Loc_ReadLine (002AF930)
// Loc_ReadLine: the next line of a localization file's text (the cursor at cursor) copied into out: up to its line
// end (the C library's strchr and strncpy, 0x1ef5e0 and 0x1eed80), the cursor moved to the line end and on past the
// characters of 0x008333a8; or, with no line end, the rest copied and the cursor moved to its end. A copied line has
// its trailing white space (isspace) cleared and its comment cut (Loc_StripLineComment). 0 when the text is used up,
// else 1; ecx and edx as the game leaves them. Its stack argument is not read
void Loc_ReadLine(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 002AF930 push esi
    c.esi = c.eax;  // 002AF931 mov esi, eax
    c.eax = R32(c.esi);  // 002AF933 mov eax, [esi]
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002AFA09;  // 002AF938 jz 0x002AFA09
    Push(c, c.edi);  // 002AF93E push edi
    Push(c, 0xAu);  // 002AF93F push 0x0A
    Push(c, c.eax);  // 002AF941 push eax
    CallAt(c, 0x001EF5E0, 0x002AF947);  // 002AF942 call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002AF947 add esp, 0x08
    if (c.eax == 0) goto loc_002AF998;  // 002AF94C jz 0x002AF998
    c.ecx = R32(c.esi);  // 002AF94E mov ecx, [esi]
    c.eax = c.eax - c.ecx;  // 002AF950 sub eax, ecx
    c.edi = c.eax;  // 002AF952 mov edi, eax
    Push(c, c.edi);  // 002AF954 push edi
    c.eax = c.ecx;  // 002AF955 mov eax, ecx
    Push(c, c.eax);  // 002AF957 push eax
    Push(c, c.ebx);  // 002AF958 push ebx
    CallAt(c, 0x001EED80, 0x002AF95E);  // 002AF959 call 0x001EED80
    W8(c.edi + c.ebx * 1, uint8_t(0x0u));  // 002AF95E mov byte ptr [edi+ebx*1], 0x00
    c.edx = R32(c.esi);  // 002AF962 mov edx, [esi]
    c.edx = c.edx + c.edi;  // 002AF964 add edx, edi
    c.eax = c.edx;  // 002AF966 mov eax, edx
    W32(c.esi, c.edx);  // 002AF968 mov [esi], edx
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AF96A mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 002AF96C add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_002AF9BE;  // 002AF971 jz 0x002AF9BE
loc_002AF973:
    c.ecx = R32(c.esi);  // 002AF973 mov ecx, [esi]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx)))));  // 002AF975 movsx edx, byte ptr [ecx]
    Push(c, c.edx);  // 002AF978 push edx
    Push(c, 0x8333A8u);  // 002AF979 push 0x8333A8
    CallAt(c, 0x001EF5E0, 0x002AF983);  // 002AF97E call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 002AF983 add esp, 0x08
    if (c.eax == 0) goto loc_002AF9BE;  // 002AF988 jz 0x002AF9BE
    c.edx = R32(c.esi);  // 002AF98A mov edx, [esi]
    c.edx = c.edx + 1u;  // 002AF98C inc edx
    c.eax = c.edx;  // 002AF98D mov eax, edx
    W32(c.esi, c.edx);  // 002AF98F mov [esi], edx
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_002AF973;  // 002AF994 jnz 0x002AF973
    goto loc_002AF9BE;  // 002AF996 jmp 0x002AF9BE
loc_002AF998:
    c.ecx = R32(c.esi);  // 002AF998 mov ecx, [esi]
    c.edx = c.ebx;  // 002AF99A mov edx, ebx
    // 002AF99C lea esp, [esp] (filler)
loc_002AF9A0:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 002AF9A0 mov al, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002AF9A2 inc ecx
    W8(c.edx, uint8_t((c.eax & 0xFF)));  // 002AF9A3 mov byte ptr [edx], al
    c.edx = c.edx + 1u;  // 002AF9A5 inc edx
    if ((c.eax & 0xFF) != 0) goto loc_002AF9A0;  // 002AF9A8 jnz 0x002AF9A0
    c.edx = R32(c.esi);  // 002AF9AA mov edx, [esi]
    c.eax = c.edx;  // 002AF9AC mov eax, edx
    c.edi = c.eax + 0x1u;  // 002AF9AE lea edi, [eax+0x01]
loc_002AF9B1:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AF9B1 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AF9B3 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AF9B1;  // 002AF9B6 jnz 0x002AF9B1
    c.eax = c.eax - c.edi;  // 002AF9B8 sub eax, edi
    c.edx = c.edx + c.eax;  // 002AF9BA add edx, eax
    W32(c.esi, c.edx);  // 002AF9BC mov [esi], edx
loc_002AF9BE:
    ua = uint32_t(R8(c.ebx)); ub = 0x0u;
    c.edi = Pop(c);  // 002AF9C1 pop edi
    if (ua == ub) goto loc_002AFA00;  // 002AF9C2 jz 0x002AFA00
    c.eax = c.ebx;  // 002AF9C4 mov eax, ebx
    c.edx = c.eax + 0x1u;  // 002AF9C6 lea edx, [eax+0x01]
    // 002AF9C9 lea esp, [esp] (filler)
loc_002AF9D0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AF9D0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AF9D2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AF9D0;  // 002AF9D5 jnz 0x002AF9D0
    c.eax = c.eax - c.edx;  // 002AF9D7 sub eax, edx
    c.esi = c.eax - 0x1u;  // 002AF9D9 lea esi, [eax-0x01]
    if (int32_t(c.esi) < 0) goto loc_002AF9F9;  // 002AF9DE jl 0x002AF9F9
loc_002AF9E0:
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi + c.ebx * 1)))));  // 002AF9E0 movsx ecx, byte ptr [esi+ebx*1]
    Push(c, c.ecx);  // 002AF9E4 push ecx
    CallAt(c, 0x001EEFA0, 0x002AF9EA);  // 002AF9E5 call 0x001EEFA0
    c.esp = c.esp + 0x4u;  // 002AF9EA add esp, 0x04
    if (c.eax == 0) goto loc_002AF9F9;  // 002AF9EF jz 0x002AF9F9
    c.esi = c.esi - 1u;  // 002AF9F1 dec esi
    ua = c.esi;
    W8(c.esi + c.ebx * 1 + 0x1u, uint8_t(0x0u));  // 002AF9F2 mov byte ptr [esi+ebx*1+0x01], 0x00
    if (int32_t(ua) >= 0) goto loc_002AF9E0;  // 002AF9F7 jns 0x002AF9E0
loc_002AF9F9:
    c.eax = c.ebx;  // 002AF9F9 mov eax, ebx
    CallAt(c, 0x002A8960, 0x002AFA00);  // 002AF9FB call 0x002A8960
loc_002AFA00:
    c.eax = 0x1u;  // 002AFA00 mov eax, 0x01
    c.esi = Pop(c);  // 002AFA05 pop esi
    return Ret(c, 0x4);  // 002AFA06 ret 0x04
loc_002AFA09:
    c.eax = 0u;  // 002AFA09 xor eax, eax
    c.esi = Pop(c);  // 002AFA0B pop esi
    return Ret(c, 0x4);  // 002AFA0C ret 0x04
}

// Loc_IsGb2312Char (002AFA40)
// Loc_IsGb2312Char: a GB 2312 pair (the character's high byte the lead): lead 0xa1 to 0xf7, trail 0xa1 to 0xfe
void Loc_IsGb2312Char(X86Context& c) {
    c.eax = c.ecx;  // 002AFA40 mov eax, ecx
    c.eax = c.eax >> 8u;  // 002AFA42 shr eax, 0x08
    if ((c.eax & 0xFF) < 0xA1u) goto loc_002AFA5D;  // 002AFA47 jb 0x002AFA5D
    if ((c.eax & 0xFF) > 0xF7u) goto loc_002AFA5D;  // 002AFA4B jnbe 0x002AFA5D
    if ((c.ecx & 0xFF) <= 0xA0u) goto loc_002AFA5D;  // 002AFA50 jbe 0x002AFA5D
    if ((c.ecx & 0xFF) >= 0xFFu) goto loc_002AFA5D;  // 002AFA55 jnb 0x002AFA5D
    c.eax = 0x1u;  // 002AFA57 mov eax, 0x01
    return Ret(c);  // 002AFA5C ret
loc_002AFA5D:
    c.eax = 0u;  // 002AFA5D xor eax, eax
    return Ret(c);  // 002AFA5F ret
}

// vtos (002B78B0)
// vtos: a vector printed as three whole numbers (truncated) into the next of eight static buffers of 0x20 bytes
// (0x0098ba68, the next one's index at 0x0098bb68) and returned; ecx and edx as Com_sprintf leaves them
void vtos(X86Context& c) {
    c.ecx = R32(0x98BB68u);  // 002B78B0 mov ecx, [0x0098BB68]
    c.edx = uint32_t(sse_cvtt(F(c.eax + 0x4u)));  // 002B78B6 cvttss2si edx, [eax+0x04]
    Push(c, c.esi);  // 002B78BB push esi
    Push(c, c.edi);  // 002B78BC push edi
    c.edi = c.ecx;  // 002B78BD mov edi, ecx
    c.edi = c.edi << 5u;  // 002B78BF shl edi, 0x05
    c.edi = c.edi + 0x98BA68u;  // 002B78C2 add edi, 0x98BA68
    c.ecx = c.ecx + 1u;  // 002B78C8 inc ecx
    c.ecx = c.ecx & 0x7u;  // 002B78C9 and ecx, 0x07
    W32(0x98BB68u, c.ecx);  // 002B78CC mov [0x0098BB68], ecx
    c.ecx = uint32_t(sse_cvtt(F(c.eax + 0x8u)));  // 002B78D2 cvttss2si ecx, [eax+0x08]
    c.eax = uint32_t(sse_cvtt(F(c.eax)));  // 002B78D7 cvttss2si eax, [eax]
    Push(c, c.ecx);  // 002B78DB push ecx
    Push(c, c.edx);  // 002B78DC push edx
    Push(c, c.eax);  // 002B78DD push eax
    Push(c, 0x832864u);  // 002B78DE push 0x832864
    c.esi = 0x20u;  // 002B78E3 mov esi, 0x20
    CallAt(c, 0x002A9460, 0x002B78ED);  // 002B78E8 call 0x002A9460
    c.esp = c.esp + 0x10u;  // 002B78ED add esp, 0x10
    c.eax = c.edi;  // 002B78F0 mov eax, edi
    c.edi = Pop(c);  // 002B78F2 pop edi
    c.esi = Pop(c);  // 002B78F3 pop esi
    return Ret(c);  // 002B78F4 ret
}

// Com_ParseOnLine (002B9080)
// Com_ParseOnLine: the parser's next token on this line: a token put back is given again (its position restored
// when it was saved), else COM_ParseExt without line breaks
void Com_ParseOnLine(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x8D4CA0u);  // 002B9080 mov eax, [0x008D4CA0]
    c.edx = R32(c.eax + 0x84u);  // 002B9085 mov edx, [eax+0x84]
    if (c.edx != 0) {  // 002B908D jz 0x002B90B7
        c.edx = R32(c.eax + 0x88u);  // 002B908F mov edx, [eax+0x88]
        ua = c.edx;
        W32(c.eax + 0x84u, 0x0u);  // 002B9097 mov dword ptr [eax+0x84], 0x00
        if (ua == 0) goto loc_002B90C2;  // 002B90A1 jz 0x002B90C2
        c.edx = R32(c.eax + 0x98u);  // 002B90A3 mov edx, [eax+0x98]
        W32(c.ecx, c.edx);  // 002B90A9 mov [ecx], edx
        c.edx = R32(c.eax + 0x94u);  // 002B90AB mov edx, [eax+0x94]
        W32(c.eax + 0x80u, c.edx);  // 002B90B1 mov [eax+0x80], edx
    }
    Push(c, 0x0u);  // 002B90B7 push 0x00
    Push(c, c.ecx);  // 002B90B9 push ecx
    CallAt(c, 0x002B0250, 0x002B90BF);  // 002B90BA call 0x002B0250
    c.esp = c.esp + 0x8u;  // 002B90BF add esp, 0x08
loc_002B90C2:
    return Ret(c);  // 002B90C2 ret
}

// Assign_0017BA30 (0017BA30)
// DynArray_Assign4 / DynArray_AssignBytes: the array's data given back to Scr_Free, then a copy of `other`: new data
// of its capacity (filled), its count's elements copied; an empty `other` leaves the array cleared
void Assign_0017BA30(X86Context& c) {
    Push(c, c.esi);  // 0017BA30 push esi
    Push(c, c.edi);  // 0017BA31 push edi
    c.edi = c.ecx;  // 0017BA32 mov edi, ecx
    c.eax = R32(c.edi);  // 0017BA34 mov eax, [edi]
    if (c.eax != 0) {  // 0017BA38 jz 0x0017BA43
        Push(c, c.eax);  // 0017BA3A push eax
        CallAt(c, 0x002F5E10, 0x0017BA40);  // 0017BA3B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017BA40 add esp, 0x04
    }
    c.esi = R32(c.esp + 0xCu);  // 0017BA43 mov esi, [esp+0x0C]
    c.eax = R32(c.esi + 0x8u);  // 0017BA47 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0017BA85;  // 0017BA4C jz 0x0017BA85
    c.eax = R32(c.esi + 0x4u);  // 0017BA4E mov eax, [esi+0x04]
    Push(c, c.eax);  // 0017BA51 push eax
    c.ecx = c.edi;  // 0017BA52 mov ecx, edi
    CallAt(c, 0x0017AC00, 0x0017BA59);  // 0017BA54 call 0x0017AC00
    c.edx = R32(c.esi + 0x8u);  // 0017BA59 mov edx, [esi+0x08]
    c.ecx = 0u;  // 0017BA5C xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0017BA72;  // 0017BA60 jle 0x0017BA72
loc_0017BA62:
    c.edx = R32(c.esi);  // 0017BA62 mov edx, [esi]
    c.edx = R32(c.edx + c.ecx * 4);  // 0017BA64 mov edx, [edx+ecx*4]
    W32(c.eax + c.ecx * 4, c.edx);  // 0017BA67 mov [eax+ecx*4], edx
    c.edx = R32(c.esi + 0x8u);  // 0017BA6A mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 0017BA6D inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0017BA62;  // 0017BA70 jl 0x0017BA62
loc_0017BA72:
    W32(c.edi, c.eax);  // 0017BA72 mov [edi], eax
    c.eax = R32(c.esi + 0x8u);  // 0017BA74 mov eax, [esi+0x08]
    W32(c.edi + 0x8u, c.eax);  // 0017BA77 mov [edi+0x08], eax
    c.ecx = R32(c.esi + 0x4u);  // 0017BA7A mov ecx, [esi+0x04]
    W32(c.edi + 0x4u, c.ecx);  // 0017BA7D mov [edi+0x04], ecx
    c.edi = Pop(c);  // 0017BA80 pop edi
    c.esi = Pop(c);  // 0017BA81 pop esi
    return Ret(c, 0x4);  // 0017BA82 ret 0x04
loc_0017BA85:
    W32(c.edi, 0x0u);  // 0017BA85 mov dword ptr [edi], 0x00
    W32(c.edi + 0x8u, 0x0u);  // 0017BA8B mov dword ptr [edi+0x08], 0x00
    W32(c.edi + 0x4u, 0x0u);  // 0017BA92 mov dword ptr [edi+0x04], 0x00
    c.edi = Pop(c);  // 0017BA99 pop edi
    c.esi = Pop(c);  // 0017BA9A pop esi
    return Ret(c, 0x4);  // 0017BA9B ret 0x04
}

// std_UninitializedCopy4 (0017BBB0)
// std::uninitialized_copy of words: [first, last) to dest (no stores through a null dest, which still moves on);
// returns dest's end. ecx last and edx last
void std_UninitializedCopy4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 0017BBB0 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 0017BBB4 mov edx, [esp+0x08]
    ua = c.ecx; ub = c.edx;
    c.eax = R32(c.esp + 0xCu);  // 0017BBBA mov eax, [esp+0x0C]
    if (ua == ub) goto loc_0017BBD4;  // 0017BBBE jz 0x0017BBD4
    Push(c, c.esi);  // 0017BBC0 push esi
loc_0017BBC1:
    if (c.eax != 0) {  // 0017BBC3 jz 0x0017BBC9
        c.esi = R32(c.ecx);  // 0017BBC5 mov esi, [ecx]
        W32(c.eax, c.esi);  // 0017BBC7 mov [eax], esi
    }
    c.ecx = c.ecx + 0x4u;  // 0017BBC9 add ecx, 0x04
    c.eax = c.eax + 0x4u;  // 0017BBCC add eax, 0x04
    if (c.ecx != c.edx) goto loc_0017BBC1;  // 0017BBD1 jnz 0x0017BBC1
    c.esi = Pop(c);  // 0017BBD3 pop esi
loc_0017BBD4:
    return Ret(c);  // 0017BBD4 ret
}

// std_list_BuyHead (0017BC80)
// std_list_BuyHead: a list's head node (0x18 bytes from Scr_Alloc) linked to itself
void std_list_BuyHead(X86Context& c) {
    Push(c, 0x4u);  // 0017BC80 push 0x04
    Push(c, 0x18u);  // 0017BC82 push 0x18
    CallAt(c, 0x002FB3D0, 0x0017BC89);  // 0017BC84 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0017BC89 add esp, 0x08
    if (c.eax != 0) {  // 0017BC8E jz 0x0017BC92
        W32(c.eax, c.eax);  // 0017BC90 mov [eax], eax
    }
    c.ecx = c.eax + 0x4u;  // 0017BC92 lea ecx, [eax+0x04]
    if (c.ecx != 0) {  // 0017BC97 jz 0x0017BC9B
        W32(c.ecx, c.eax);  // 0017BC99 mov [ecx], eax
    }
    return Ret(c);  // 0017BC9B ret
}

// std_UninitializedFillN4_0017C180 (0017C180)
// std::uninitialized_fill_n of words: count words at dest set to *value (no stores through a null dest); returns
// dest's end, or 0 for no words. ecx 0 and edx value when anything is filled
void std_UninitializedFillN4_0017C180(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0017C180 mov eax, [esp+0x08]
    if (int32_t(c.eax) == 0) goto loc_0017C1A2;  // 0017C186 jbe 0x0017C1A2
    c.edx = R32(c.esp + 0xCu);  // 0017C188 mov edx, [esp+0x0C]
    c.ecx = c.eax;  // 0017C18C mov ecx, eax
    c.eax = R32(c.esp + 0x4u);  // 0017C18E mov eax, [esp+0x04]
    Push(c, c.esi);  // 0017C192 push esi
loc_0017C193:
    if (c.eax != 0) {  // 0017C195 jz 0x0017C19B
        c.esi = R32(c.edx);  // 0017C197 mov esi, [edx]
        W32(c.eax, c.esi);  // 0017C199 mov [eax], esi
    }
    c.eax = c.eax + 0x4u;  // 0017C19B add eax, 0x04
    c.ecx = c.ecx - 1u;  // 0017C19E dec ecx
    if (c.ecx != 0) goto loc_0017C193;  // 0017C19F jnz 0x0017C193
    c.esi = Pop(c);  // 0017C1A1 pop esi
loc_0017C1A2:
    return Ret(c);  // 0017C1A2 ret
}

// Func_0017CB40 (0017CB40)
// HashMap_Find: this in ecx, out and the key's address on the stack (removed by the function)
void Func_0017CB40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0017CB40 push ecx
    c.eax = R32(c.esp + 0xCu);  // 0017CB41 mov eax, [esp+0x0C]
    c.edx = R32(c.ecx + 0x20u);  // 0017CB45 mov edx, [ecx+0x20]
    Push(c, c.esi);  // 0017CB48 push esi
    c.esi = R32(c.eax);  // 0017CB49 mov esi, [eax]
    c.eax = c.esi;  // 0017CB4B mov eax, esi
    c.eax = c.eax ^ 0xDEADBEEFu;  // 0017CB4D xor eax, 0xDEADBEEF
    Push(c, c.edi);  // 0017CB52 push edi
    c.edi = R32(c.ecx + 0x24u);  // 0017CB53 mov edi, [ecx+0x24]
    c.eax = c.eax & c.edx;  // 0017CB56 and eax, edx
    if (c.edi <= c.eax) {  // 0017CB5A jnbe 0x0017CB65
        c.edx = c.edx >> 1u;  // 0017CB5C shr edx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 0017CB5E or edi, 0xFFFFFFFF
        c.edi = c.edi - c.edx;  // 0017CB61 sub edi, edx
        c.eax = c.eax + c.edi;  // 0017CB63 add eax, edi
    }
    c.edx = R32(c.ecx + 0x14u);  // 0017CB65 mov edx, [ecx+0x14]
    c.edi = R32(c.edx + c.eax * 4 + 0x4u);  // 0017CB68 mov edi, [edx+eax*4+0x04]
    c.edx = c.edx + c.eax * 4;  // 0017CB6C lea edx, [edx+eax*4]
    c.eax = R32(c.edx);  // 0017CB6F mov eax, [edx]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 0017CB73 mov [esp+0x14], eax
    if (ua == ub) goto loc_0017CB8F;  // 0017CB77 jz 0x0017CB8F
    c.edx = c.edi;  // 0017CB79 mov edx, edi
    goto loc_0017CB80;  // 0017CB7B jmp 0x0017CB80
loc_0017CB80:
    if (R32(c.eax + 0x8u) >= c.esi) goto loc_0017CB9E;  // 0017CB83 jnb 0x0017CB9E
    c.eax = R32(c.eax);  // 0017CB85 mov eax, [eax]
    if (c.eax != c.edx) goto loc_0017CB80;  // 0017CB89 jnz 0x0017CB80
    W32(c.esp + 0x14u, c.eax);  // 0017CB8B mov [esp+0x14], eax
loc_0017CB8F:
    c.edx = R32(c.ecx + 0x8u);  // 0017CB8F mov edx, [ecx+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0017CB92 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0017CB96 pop edi
    W32(c.eax, c.edx);  // 0017CB97 mov [eax], edx
    c.esi = Pop(c);  // 0017CB99 pop esi
    c.ecx = Pop(c);  // 0017CB9A pop ecx
    return Ret(c, 0x8);  // 0017CB9B ret 0x08
loc_0017CB9E:
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 0017CBA1 mov [esp+0x14], eax
    if (ua < ub) {  // 0017CBA5 jnb 0x0017CBC0
        c.eax = R32(c.ecx + 0x8u);  // 0017CBA7 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 0017CBAA mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 0017CBAE lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 0017CBB2 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 0017CBB4 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 0017CBB8 pop edi
        W32(c.eax, c.ecx);  // 0017CBB9 mov [eax], ecx
        c.esi = Pop(c);  // 0017CBBB pop esi
        c.ecx = Pop(c);  // 0017CBBC pop ecx
        return Ret(c, 0x8);  // 0017CBBD ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 0017CBC0 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0017CBC4 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 0017CBC6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0017CBCA pop edi
    W32(c.eax, c.ecx);  // 0017CBCB mov [eax], ecx
    c.esi = Pop(c);  // 0017CBCD pop esi
    c.ecx = Pop(c);  // 0017CBCE pop ecx
    return Ret(c, 0x8);  // 0017CBCF ret 0x08
}

// ScrField_IsStringSet (001906A0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet(X86Context& c) {
    Push(c, c.ecx);  // 001906A0 push ecx
    Push(c, c.esi);  // 001906A1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001906A2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001906A6 push esi
    CallAt(c, R32(0x922214u), 0x001906AD);  // 001906A7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001906AD add esp, 0x04
    if (c.eax != 0) {  // 001906B2 jz 0x001906C1
        Push(c, c.esi);  // 001906B4 push esi
        CallAt(c, 0x0011DB20, 0x001906BA);  // 001906B5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001906BA add esp, 0x04
        if (c.eax != 0) goto loc_001906CB;  // 001906BF jnz 0x001906CB
    }
    c.eax = R32(c.esp + 0xCu);  // 001906C1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001906C5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001906C8 pop esi
    c.ecx = Pop(c);  // 001906C9 pop ecx
    return Ret(c);  // 001906CA ret
loc_001906CB:
    Push(c, 0xEC0BD591u);  // 001906CB push 0xEC0BD591
    c.ecx = c.esp + 0x8u;  // 001906D0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001906D4 push ecx
    c.ecx = c.eax;  // 001906D5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001906DC);  // 001906D7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001906DC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001906DE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001906E4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001906E7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001906EB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x001906F2);  // 001906ED call 0x0011D640
    c.eax = c.esi;  // 001906F2 mov eax, esi
    c.esi = Pop(c);  // 001906F4 pop esi
    c.ecx = Pop(c);  // 001906F5 pop ecx
    return Ret(c);  // 001906F6 ret
}

// ScrField_InitString (00190700)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190700 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00190704 push eax
    CallAt(c, 0x0011DB20, 0x0019070A);  // 00190705 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019070A add esp, 0x04
    if (c.eax == 0) {  // 0019070F jnz 0x00190716
        c.eax = 0x922E94u;  // 00190711 mov eax, 0x922E94
    }
    Push(c, 0x81047339u);  // 00190716 push 0x81047339
    c.ecx = c.eax;  // 0019071B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00190722);  // 0019071D call 0x00458DA0
    return Ret(c);  // 00190722 ret
}

// ScrField_IsStringSet_00190730 (00190730)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00190730(X86Context& c) {
    Push(c, c.ecx);  // 00190730 push ecx
    Push(c, c.esi);  // 00190731 push esi
    c.esi = R32(c.esp + 0x10u);  // 00190732 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00190736 push esi
    CallAt(c, R32(0x922214u), 0x0019073D);  // 00190737 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019073D add esp, 0x04
    if (c.eax != 0) {  // 00190742 jz 0x00190751
        Push(c, c.esi);  // 00190744 push esi
        CallAt(c, 0x0011DB20, 0x0019074A);  // 00190745 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019074A add esp, 0x04
        if (c.eax != 0) goto loc_0019075B;  // 0019074F jnz 0x0019075B
    }
    c.eax = R32(c.esp + 0xCu);  // 00190751 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00190755 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190758 pop esi
    c.ecx = Pop(c);  // 00190759 pop ecx
    return Ret(c);  // 0019075A ret
loc_0019075B:
    Push(c, 0x81047339u);  // 0019075B push 0x81047339
    c.ecx = c.esp + 0x8u;  // 00190760 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00190764 push ecx
    c.ecx = c.eax;  // 00190765 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019076C);  // 00190767 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019076C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019076E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00190774 setnz dl
    c.ecx = c.esp + 0x4u;  // 00190777 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019077B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00190782);  // 0019077D call 0x0011D640
    c.eax = c.esi;  // 00190782 mov eax, esi
    c.esi = Pop(c);  // 00190784 pop esi
    c.ecx = Pop(c);  // 00190785 pop ecx
    return Ret(c);  // 00190786 ret
}

// ScrField_InitString_00190790 (00190790)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00190790(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190790 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00190794 push eax
    CallAt(c, 0x0011DB20, 0x0019079A);  // 00190795 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019079A add esp, 0x04
    if (c.eax == 0) {  // 0019079F jnz 0x001907A6
        c.eax = 0x922E94u;  // 001907A1 mov eax, 0x922E94
    }
    Push(c, 0xAEDCB08u);  // 001907A6 push 0xAEDCB08
    c.ecx = c.eax;  // 001907AB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001907B2);  // 001907AD call 0x00458DA0
    return Ret(c);  // 001907B2 ret
}

// ScrField_IsStringSet_001907C0 (001907C0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_001907C0(X86Context& c) {
    Push(c, c.ecx);  // 001907C0 push ecx
    Push(c, c.esi);  // 001907C1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001907C2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001907C6 push esi
    CallAt(c, R32(0x922214u), 0x001907CD);  // 001907C7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001907CD add esp, 0x04
    if (c.eax != 0) {  // 001907D2 jz 0x001907E1
        Push(c, c.esi);  // 001907D4 push esi
        CallAt(c, 0x0011DB20, 0x001907DA);  // 001907D5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001907DA add esp, 0x04
        if (c.eax != 0) goto loc_001907EB;  // 001907DF jnz 0x001907EB
    }
    c.eax = R32(c.esp + 0xCu);  // 001907E1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001907E5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001907E8 pop esi
    c.ecx = Pop(c);  // 001907E9 pop ecx
    return Ret(c);  // 001907EA ret
loc_001907EB:
    Push(c, 0xAEDCB08u);  // 001907EB push 0xAEDCB08
    c.ecx = c.esp + 0x8u;  // 001907F0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001907F4 push ecx
    c.ecx = c.eax;  // 001907F5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001907FC);  // 001907F7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001907FC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001907FE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00190804 setnz dl
    c.ecx = c.esp + 0x4u;  // 00190807 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019080B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00190812);  // 0019080D call 0x0011D640
    c.eax = c.esi;  // 00190812 mov eax, esi
    c.esi = Pop(c);  // 00190814 pop esi
    c.ecx = Pop(c);  // 00190815 pop ecx
    return Ret(c);  // 00190816 ret
}

// ScrField_InitInt (00190820)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190820 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00190824 push esi
    Push(c, c.eax);  // 00190825 push eax
    CallAt(c, 0x0011DB20, 0x0019082B);  // 00190826 call 0x0011DB20
    c.esi = c.eax;  // 0019082B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019082D add esp, 0x04
    if (c.esi == 0) {  // 00190832 jnz 0x00190839
        c.esi = 0x922E94u;  // 00190834 mov esi, 0x922E94
    }
    Push(c, 0xCAEBA6A6u);  // 00190839 push 0xCAEBA6A6
    c.ecx = c.esi;  // 0019083E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190845);  // 00190840 call 0x0011DB70
    if (c.eax == 0) {  // 00190847 jnz 0x0019085B
        c.eax = R32(0x922EB4u);  // 00190849 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019084E push eax
        Push(c, 0xCAEBA6A6u);  // 0019084F push 0xCAEBA6A6
        c.ecx = c.esi;  // 00190854 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019085B);  // 00190856 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019085B pop esi
    return Ret(c);  // 0019085C ret
}

// ScrField_IsIntSet_00190860 (00190860)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00190860(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00190860 push esi
    c.esi = R32(c.esp + 0xCu);  // 00190861 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00190865 push esi
    CallAt(c, R32(0x922214u), 0x0019086C);  // 00190866 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019086C add esp, 0x04
    if (c.eax != 0) {  // 00190871 jz 0x00190880
        Push(c, c.esi);  // 00190873 push esi
        CallAt(c, 0x0011DB20, 0x00190879);  // 00190874 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190879 add esp, 0x04
        if (c.eax != 0) goto loc_00190889;  // 0019087E jnz 0x00190889
    }
    c.eax = R32(c.esp + 0x8u);  // 00190880 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00190884 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190887 pop esi
    return Ret(c);  // 00190888 ret
loc_00190889:
    Push(c, 0xCAEBA6A6u);  // 00190889 push 0xCAEBA6A6
    c.ecx = c.eax;  // 0019088E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00190895);  // 00190890 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00190897 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0019089D jz 0x001908AE
        c.eax = R32(c.eax);  // 0019089F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001908A3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001908A7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001908AA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001908AC pop esi
        return Ret(c);  // 001908AD ret
    }
    c.eax = c.ecx;  // 001908AE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001908B2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001908B6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001908B9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001908BB pop esi
    return Ret(c);  // 001908BC ret
}

// ScrField_InitInt_001908C0 (001908C0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001908C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001908C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001908C4 push esi
    Push(c, c.eax);  // 001908C5 push eax
    CallAt(c, 0x0011DB20, 0x001908CB);  // 001908C6 call 0x0011DB20
    c.esi = c.eax;  // 001908CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001908CD add esp, 0x04
    if (c.esi == 0) {  // 001908D2 jnz 0x001908D9
        c.esi = 0x922E94u;  // 001908D4 mov esi, 0x922E94
    }
    Push(c, 0x3FD9BE84u);  // 001908D9 push 0x3FD9BE84
    c.ecx = c.esi;  // 001908DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001908E5);  // 001908E0 call 0x0011DB70
    if (c.eax == 0) {  // 001908E7 jnz 0x001908FB
        c.eax = R32(0x922EB4u);  // 001908E9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001908EE push eax
        Push(c, 0x3FD9BE84u);  // 001908EF push 0x3FD9BE84
        c.ecx = c.esi;  // 001908F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001908FB);  // 001908F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001908FB pop esi
    return Ret(c);  // 001908FC ret
}

// ScrField_IsIntSet_00190900 (00190900)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00190900(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00190900 push esi
    c.esi = R32(c.esp + 0xCu);  // 00190901 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00190905 push esi
    CallAt(c, R32(0x922214u), 0x0019090C);  // 00190906 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019090C add esp, 0x04
    if (c.eax != 0) {  // 00190911 jz 0x00190920
        Push(c, c.esi);  // 00190913 push esi
        CallAt(c, 0x0011DB20, 0x00190919);  // 00190914 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190919 add esp, 0x04
        if (c.eax != 0) goto loc_00190929;  // 0019091E jnz 0x00190929
    }
    c.eax = R32(c.esp + 0x8u);  // 00190920 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00190924 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190927 pop esi
    return Ret(c);  // 00190928 ret
loc_00190929:
    Push(c, 0x3FD9BE84u);  // 00190929 push 0x3FD9BE84
    c.ecx = c.eax;  // 0019092E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00190935);  // 00190930 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00190937 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0019093D jz 0x0019094E
        c.eax = R32(c.eax);  // 0019093F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00190943 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190947 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019094A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019094C pop esi
        return Ret(c);  // 0019094D ret
    }
    c.eax = c.ecx;  // 0019094E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00190952 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190956 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190959 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019095B pop esi
    return Ret(c);  // 0019095C ret
}

// ScrField_InitInt_00190960 (00190960)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00190960(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190960 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00190964 push esi
    Push(c, c.eax);  // 00190965 push eax
    CallAt(c, 0x0011DB20, 0x0019096B);  // 00190966 call 0x0011DB20
    c.esi = c.eax;  // 0019096B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019096D add esp, 0x04
    if (c.esi == 0) {  // 00190972 jnz 0x00190979
        c.esi = 0x922E94u;  // 00190974 mov esi, 0x922E94
    }
    Push(c, 0xB7F3F874u);  // 00190979 push 0xB7F3F874
    c.ecx = c.esi;  // 0019097E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190985);  // 00190980 call 0x0011DB70
    if (c.eax == 0) {  // 00190987 jnz 0x0019099B
        c.eax = R32(0x922EB4u);  // 00190989 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019098E push eax
        Push(c, 0xB7F3F874u);  // 0019098F push 0xB7F3F874
        c.ecx = c.esi;  // 00190994 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019099B);  // 00190996 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019099B pop esi
    return Ret(c);  // 0019099C ret
}

// ScrField_IsIntSet_001909A0 (001909A0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001909A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001909A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001909A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001909A5 push esi
    CallAt(c, R32(0x922214u), 0x001909AC);  // 001909A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001909AC add esp, 0x04
    if (c.eax != 0) {  // 001909B1 jz 0x001909C0
        Push(c, c.esi);  // 001909B3 push esi
        CallAt(c, 0x0011DB20, 0x001909B9);  // 001909B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001909B9 add esp, 0x04
        if (c.eax != 0) goto loc_001909C9;  // 001909BE jnz 0x001909C9
    }
    c.eax = R32(c.esp + 0x8u);  // 001909C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001909C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001909C7 pop esi
    return Ret(c);  // 001909C8 ret
loc_001909C9:
    Push(c, 0xB7F3F874u);  // 001909C9 push 0xB7F3F874
    c.ecx = c.eax;  // 001909CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001909D5);  // 001909D0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 001909D7 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 001909DD jz 0x001909EE
        c.eax = R32(c.eax);  // 001909DF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001909E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001909E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001909EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001909EC pop esi
        return Ret(c);  // 001909ED ret
    }
    c.eax = c.ecx;  // 001909EE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001909F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001909F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001909F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001909FB pop esi
    return Ret(c);  // 001909FC ret
}

// ScrField_InitInt_00190A00 (00190A00)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00190A00(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190A00 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00190A04 push esi
    Push(c, c.eax);  // 00190A05 push eax
    CallAt(c, 0x0011DB20, 0x00190A0B);  // 00190A06 call 0x0011DB20
    c.esi = c.eax;  // 00190A0B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00190A0D add esp, 0x04
    if (c.esi == 0) {  // 00190A12 jnz 0x00190A19
        c.esi = 0x922E94u;  // 00190A14 mov esi, 0x922E94
    }
    Push(c, 0x460BF109u);  // 00190A19 push 0x460BF109
    c.ecx = c.esi;  // 00190A1E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190A25);  // 00190A20 call 0x0011DB70
    if (c.eax == 0) {  // 00190A27 jnz 0x00190A3B
        c.eax = R32(0x922EC0u);  // 00190A29 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00190A2E push eax
        Push(c, 0x460BF109u);  // 00190A2F push 0x460BF109
        c.ecx = c.esi;  // 00190A34 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00190A3B);  // 00190A36 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00190A3B pop esi
    return Ret(c);  // 00190A3C ret
}

// ScrField_IsIntSet_00190A40 (00190A40)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00190A40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00190A40 push esi
    c.esi = R32(c.esp + 0xCu);  // 00190A41 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00190A45 push esi
    CallAt(c, R32(0x922214u), 0x00190A4C);  // 00190A46 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00190A4C add esp, 0x04
    if (c.eax != 0) {  // 00190A51 jz 0x00190A60
        Push(c, c.esi);  // 00190A53 push esi
        CallAt(c, 0x0011DB20, 0x00190A59);  // 00190A54 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190A59 add esp, 0x04
        if (c.eax != 0) goto loc_00190A69;  // 00190A5E jnz 0x00190A69
    }
    c.eax = R32(c.esp + 0x8u);  // 00190A60 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00190A64 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190A67 pop esi
    return Ret(c);  // 00190A68 ret
loc_00190A69:
    Push(c, 0x460BF109u);  // 00190A69 push 0x460BF109
    c.ecx = c.eax;  // 00190A6E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00190A75);  // 00190A70 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00190A77 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00190A7D jz 0x00190A8E
        c.eax = R32(c.eax);  // 00190A7F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00190A83 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190A87 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190A8A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00190A8C pop esi
        return Ret(c);  // 00190A8D ret
    }
    c.eax = c.ecx;  // 00190A8E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00190A92 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190A96 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190A99 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00190A9B pop esi
    return Ret(c);  // 00190A9C ret
}

// ScrField_InitString_00190AA0 (00190AA0)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00190AA0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190AA0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00190AA4 push eax
    CallAt(c, 0x0011DB20, 0x00190AAA);  // 00190AA5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00190AAA add esp, 0x04
    if (c.eax == 0) {  // 00190AAF jnz 0x00190AB6
        c.eax = 0x922E94u;  // 00190AB1 mov eax, 0x922E94
    }
    Push(c, 0xC4D3FA0u);  // 00190AB6 push 0xC4D3FA0
    c.ecx = c.eax;  // 00190ABB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00190AC2);  // 00190ABD call 0x00458DA0
    return Ret(c);  // 00190AC2 ret
}

// ScrField_IsStringSet_00190AD0 (00190AD0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00190AD0(X86Context& c) {
    Push(c, c.ecx);  // 00190AD0 push ecx
    Push(c, c.esi);  // 00190AD1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00190AD2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00190AD6 push esi
    CallAt(c, R32(0x922214u), 0x00190ADD);  // 00190AD7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00190ADD add esp, 0x04
    if (c.eax != 0) {  // 00190AE2 jz 0x00190AF1
        Push(c, c.esi);  // 00190AE4 push esi
        CallAt(c, 0x0011DB20, 0x00190AEA);  // 00190AE5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190AEA add esp, 0x04
        if (c.eax != 0) goto loc_00190AFB;  // 00190AEF jnz 0x00190AFB
    }
    c.eax = R32(c.esp + 0xCu);  // 00190AF1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00190AF5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190AF8 pop esi
    c.ecx = Pop(c);  // 00190AF9 pop ecx
    return Ret(c);  // 00190AFA ret
loc_00190AFB:
    Push(c, 0xC4D3FA0u);  // 00190AFB push 0xC4D3FA0
    c.ecx = c.esp + 0x8u;  // 00190B00 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00190B04 push ecx
    c.ecx = c.eax;  // 00190B05 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x00190B0C);  // 00190B07 call 0x0052BD10
    c.ecx = R32(c.eax);  // 00190B0C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 00190B0E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00190B14 setnz dl
    c.ecx = c.esp + 0x4u;  // 00190B17 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00190B1B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00190B22);  // 00190B1D call 0x0011D640
    c.eax = c.esi;  // 00190B22 mov eax, esi
    c.esi = Pop(c);  // 00190B24 pop esi
    c.ecx = Pop(c);  // 00190B25 pop ecx
    return Ret(c);  // 00190B26 ret
}

// ScrField_InitString_00190B30 (00190B30)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00190B30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190B30 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00190B34 push eax
    CallAt(c, 0x0011DB20, 0x00190B3A);  // 00190B35 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00190B3A add esp, 0x04
    if (c.eax == 0) {  // 00190B3F jnz 0x00190B46
        c.eax = 0x922E94u;  // 00190B41 mov eax, 0x922E94
    }
    Push(c, 0x3BFCF651u);  // 00190B46 push 0x3BFCF651
    c.ecx = c.eax;  // 00190B4B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00190B52);  // 00190B4D call 0x00458DA0
    return Ret(c);  // 00190B52 ret
}

// ScrField_IsStringSet_00190B60 (00190B60)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00190B60(X86Context& c) {
    Push(c, c.ecx);  // 00190B60 push ecx
    Push(c, c.esi);  // 00190B61 push esi
    c.esi = R32(c.esp + 0x10u);  // 00190B62 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00190B66 push esi
    CallAt(c, R32(0x922214u), 0x00190B6D);  // 00190B67 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00190B6D add esp, 0x04
    if (c.eax != 0) {  // 00190B72 jz 0x00190B81
        Push(c, c.esi);  // 00190B74 push esi
        CallAt(c, 0x0011DB20, 0x00190B7A);  // 00190B75 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190B7A add esp, 0x04
        if (c.eax != 0) goto loc_00190B8B;  // 00190B7F jnz 0x00190B8B
    }
    c.eax = R32(c.esp + 0xCu);  // 00190B81 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00190B85 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190B88 pop esi
    c.ecx = Pop(c);  // 00190B89 pop ecx
    return Ret(c);  // 00190B8A ret
loc_00190B8B:
    Push(c, 0x3BFCF651u);  // 00190B8B push 0x3BFCF651
    c.ecx = c.esp + 0x8u;  // 00190B90 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00190B94 push ecx
    c.ecx = c.eax;  // 00190B95 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x00190B9C);  // 00190B97 call 0x0052BD10
    c.ecx = R32(c.eax);  // 00190B9C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 00190B9E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00190BA4 setnz dl
    c.ecx = c.esp + 0x4u;  // 00190BA7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00190BAB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00190BB2);  // 00190BAD call 0x0011D640
    c.eax = c.esi;  // 00190BB2 mov eax, esi
    c.esi = Pop(c);  // 00190BB4 pop esi
    c.ecx = Pop(c);  // 00190BB5 pop ecx
    return Ret(c);  // 00190BB6 ret
}

// ScrField_InitString_00190BC0 (00190BC0)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00190BC0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190BC0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00190BC4 push eax
    CallAt(c, 0x0011DB20, 0x00190BCA);  // 00190BC5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00190BCA add esp, 0x04
    if (c.eax == 0) {  // 00190BCF jnz 0x00190BD6
        c.eax = 0x922E94u;  // 00190BD1 mov eax, 0x922E94
    }
    Push(c, 0x33197128u);  // 00190BD6 push 0x33197128
    c.ecx = c.eax;  // 00190BDB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00190BE2);  // 00190BDD call 0x00458DA0
    return Ret(c);  // 00190BE2 ret
}

// ScrField_IsStringSet_00190BF0 (00190BF0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00190BF0(X86Context& c) {
    Push(c, c.ecx);  // 00190BF0 push ecx
    Push(c, c.esi);  // 00190BF1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00190BF2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00190BF6 push esi
    CallAt(c, R32(0x922214u), 0x00190BFD);  // 00190BF7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00190BFD add esp, 0x04
    if (c.eax != 0) {  // 00190C02 jz 0x00190C11
        Push(c, c.esi);  // 00190C04 push esi
        CallAt(c, 0x0011DB20, 0x00190C0A);  // 00190C05 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190C0A add esp, 0x04
        if (c.eax != 0) goto loc_00190C1B;  // 00190C0F jnz 0x00190C1B
    }
    c.eax = R32(c.esp + 0xCu);  // 00190C11 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00190C15 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190C18 pop esi
    c.ecx = Pop(c);  // 00190C19 pop ecx
    return Ret(c);  // 00190C1A ret
loc_00190C1B:
    Push(c, 0x33197128u);  // 00190C1B push 0x33197128
    c.ecx = c.esp + 0x8u;  // 00190C20 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00190C24 push ecx
    c.ecx = c.eax;  // 00190C25 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x00190C2C);  // 00190C27 call 0x0052BD10
    c.ecx = R32(c.eax);  // 00190C2C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 00190C2E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00190C34 setnz dl
    c.ecx = c.esp + 0x4u;  // 00190C37 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00190C3B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00190C42);  // 00190C3D call 0x0011D640
    c.eax = c.esi;  // 00190C42 mov eax, esi
    c.esi = Pop(c);  // 00190C44 pop esi
    c.ecx = Pop(c);  // 00190C45 pop ecx
    return Ret(c);  // 00190C46 ret
}

// ScrField_InitFloat_00190C50 (00190C50)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00190C50(X86Context& c) {
    Push(c, c.ecx);  // 00190C50 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00190C51 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00190C55 push esi
    Push(c, c.eax);  // 00190C56 push eax
    CallAt(c, 0x0011DB20, 0x00190C5C);  // 00190C57 call 0x0011DB20
    c.esi = c.eax;  // 00190C5C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00190C5E add esp, 0x04
    if (c.esi == 0) {  // 00190C63 jnz 0x00190C6A
        c.esi = 0x922E94u;  // 00190C65 mov esi, 0x922E94
    }
    Push(c, 0x1666E7CFu);  // 00190C6A push 0x1666E7CF
    c.ecx = c.esi;  // 00190C6F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190C76);  // 00190C71 call 0x0011DB70
    if (c.eax == 0) {  // 00190C78 jnz 0x00190C99
        LoadSS(c, 0, R32(0x922EACu));  // 00190C7A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00190C82 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00190C88 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00190C8C push ecx
        Push(c, 0x1666E7CFu);  // 00190C8D push 0x1666E7CF
        c.ecx = c.esi;  // 00190C92 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00190C99);  // 00190C94 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00190C99 pop esi
    c.ecx = Pop(c);  // 00190C9A pop ecx
    return Ret(c);  // 00190C9B ret
}

// ScrField_IsFloatSet_00190CA0 (00190CA0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00190CA0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00190CA0 push ecx
    Push(c, c.esi);  // 00190CA1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00190CA2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00190CA6 push esi
    CallAt(c, R32(0x922214u), 0x00190CAD);  // 00190CA7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00190CAD add esp, 0x04
    if (c.eax != 0) {  // 00190CB2 jz 0x00190CC1
        Push(c, c.esi);  // 00190CB4 push esi
        CallAt(c, 0x0011DB20, 0x00190CBA);  // 00190CB5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190CBA add esp, 0x04
        if (c.eax != 0) goto loc_00190CCB;  // 00190CBF jnz 0x00190CCB
    }
    c.eax = R32(c.esp + 0xCu);  // 00190CC1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00190CC5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190CC8 pop esi
    c.ecx = Pop(c);  // 00190CC9 pop ecx
    return Ret(c);  // 00190CCA ret
loc_00190CCB:
    Push(c, 0x1666E7CFu);  // 00190CCB push 0x1666E7CF
    c.ecx = c.eax;  // 00190CD0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00190CD7);  // 00190CD2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00190CD9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00190CE1 jz 0x00190CE7
        c.eax = R32(c.eax);  // 00190CE3 mov eax, [eax]
        goto loc_00190CF1;  // 00190CE5 jmp 0x00190CF1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00190CE7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 00190CED mov eax, [esp+0x04]
loc_00190CF1:
    W32(c.esp + 0x4u, c.eax);  // 00190CF1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00190CF5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00190CFE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00190D02 jnp 0x00190D17
        c.eax = 0x1u;  // 00190D04 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 00190D0B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00190D0F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190D12 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00190D14 pop esi
        c.ecx = Pop(c);  // 00190D15 pop ecx
        return Ret(c);  // 00190D16 ret
    }
    c.eax = 0u;  // 00190D17 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 00190D1B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00190D1F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190D22 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00190D24 pop esi
    c.ecx = Pop(c);  // 00190D25 pop ecx
    return Ret(c);  // 00190D26 ret
}

// ScrField_InitInt_00190D30 (00190D30)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00190D30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190D30 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00190D34 push esi
    Push(c, c.eax);  // 00190D35 push eax
    CallAt(c, 0x0011DB20, 0x00190D3B);  // 00190D36 call 0x0011DB20
    c.esi = c.eax;  // 00190D3B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00190D3D add esp, 0x04
    if (c.esi == 0) {  // 00190D42 jnz 0x00190D49
        c.esi = 0x922E94u;  // 00190D44 mov esi, 0x922E94
    }
    Push(c, 0x1AA720D8u);  // 00190D49 push 0x1AA720D8
    c.ecx = c.esi;  // 00190D4E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190D55);  // 00190D50 call 0x0011DB70
    if (c.eax == 0) {  // 00190D57 jnz 0x00190D6B
        c.eax = R32(0x922EC0u);  // 00190D59 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00190D5E push eax
        Push(c, 0x1AA720D8u);  // 00190D5F push 0x1AA720D8
        c.ecx = c.esi;  // 00190D64 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00190D6B);  // 00190D66 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00190D6B pop esi
    return Ret(c);  // 00190D6C ret
}

// ScrField_IsIntSet_00190D70 (00190D70)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00190D70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00190D70 push esi
    c.esi = R32(c.esp + 0xCu);  // 00190D71 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00190D75 push esi
    CallAt(c, R32(0x922214u), 0x00190D7C);  // 00190D76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00190D7C add esp, 0x04
    if (c.eax != 0) {  // 00190D81 jz 0x00190D90
        Push(c, c.esi);  // 00190D83 push esi
        CallAt(c, 0x0011DB20, 0x00190D89);  // 00190D84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190D89 add esp, 0x04
        if (c.eax != 0) goto loc_00190D99;  // 00190D8E jnz 0x00190D99
    }
    c.eax = R32(c.esp + 0x8u);  // 00190D90 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00190D94 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190D97 pop esi
    return Ret(c);  // 00190D98 ret
loc_00190D99:
    Push(c, 0x1AA720D8u);  // 00190D99 push 0x1AA720D8
    c.ecx = c.eax;  // 00190D9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00190DA5);  // 00190DA0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00190DA7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00190DAD jz 0x00190DBE
        c.eax = R32(c.eax);  // 00190DAF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00190DB3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190DB7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190DBA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00190DBC pop esi
        return Ret(c);  // 00190DBD ret
    }
    c.eax = c.ecx;  // 00190DBE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00190DC2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190DC6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190DC9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00190DCB pop esi
    return Ret(c);  // 00190DCC ret
}

// ScrField_InitInt_00190DD0 (00190DD0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00190DD0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190DD0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00190DD4 push esi
    Push(c, c.eax);  // 00190DD5 push eax
    CallAt(c, 0x0011DB20, 0x00190DDB);  // 00190DD6 call 0x0011DB20
    c.esi = c.eax;  // 00190DDB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00190DDD add esp, 0x04
    if (c.esi == 0) {  // 00190DE2 jnz 0x00190DE9
        c.esi = 0x922E94u;  // 00190DE4 mov esi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 00190DE9 push 0xCCEE5C1
    c.ecx = c.esi;  // 00190DEE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190DF5);  // 00190DF0 call 0x0011DB70
    if (c.eax == 0) {  // 00190DF7 jnz 0x00190E0B
        c.eax = R32(0x922EB4u);  // 00190DF9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00190DFE push eax
        Push(c, 0xCCEE5C1u);  // 00190DFF push 0xCCEE5C1
        c.ecx = c.esi;  // 00190E04 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00190E0B);  // 00190E06 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00190E0B pop esi
    return Ret(c);  // 00190E0C ret
}

// ScrField_IsIntSet_00190E10 (00190E10)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00190E10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00190E10 push esi
    c.esi = R32(c.esp + 0xCu);  // 00190E11 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00190E15 push esi
    CallAt(c, R32(0x922214u), 0x00190E1C);  // 00190E16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00190E1C add esp, 0x04
    if (c.eax != 0) {  // 00190E21 jz 0x00190E30
        Push(c, c.esi);  // 00190E23 push esi
        CallAt(c, 0x0011DB20, 0x00190E29);  // 00190E24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190E29 add esp, 0x04
        if (c.eax != 0) goto loc_00190E39;  // 00190E2E jnz 0x00190E39
    }
    c.eax = R32(c.esp + 0x8u);  // 00190E30 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00190E34 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190E37 pop esi
    return Ret(c);  // 00190E38 ret
loc_00190E39:
    Push(c, 0xCCEE5C1u);  // 00190E39 push 0xCCEE5C1
    c.ecx = c.eax;  // 00190E3E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00190E45);  // 00190E40 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00190E47 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 00190E4D jz 0x00190E5E
        c.eax = R32(c.eax);  // 00190E4F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00190E53 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190E57 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190E5A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00190E5C pop esi
        return Ret(c);  // 00190E5D ret
    }
    c.eax = c.ecx;  // 00190E5E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00190E62 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190E66 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190E69 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00190E6B pop esi
    return Ret(c);  // 00190E6C ret
}

// ScrField_InitFloat_00190E70 (00190E70)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00190E70(X86Context& c) {
    Push(c, c.ecx);  // 00190E70 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00190E71 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00190E75 push esi
    Push(c, c.eax);  // 00190E76 push eax
    CallAt(c, 0x0011DB20, 0x00190E7C);  // 00190E77 call 0x0011DB20
    c.esi = c.eax;  // 00190E7C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00190E7E add esp, 0x04
    if (c.esi == 0) {  // 00190E83 jnz 0x00190E8A
        c.esi = 0x922E94u;  // 00190E85 mov esi, 0x922E94
    }
    Push(c, 0x807116C4u);  // 00190E8A push 0x807116C4
    c.ecx = c.esi;  // 00190E8F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190E96);  // 00190E91 call 0x0011DB70
    if (c.eax == 0) {  // 00190E98 jnz 0x00190EB9
        LoadSS(c, 0, R32(0x922EACu));  // 00190E9A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00190EA2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00190EA8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00190EAC push ecx
        Push(c, 0x807116C4u);  // 00190EAD push 0x807116C4
        c.ecx = c.esi;  // 00190EB2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00190EB9);  // 00190EB4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00190EB9 pop esi
    c.ecx = Pop(c);  // 00190EBA pop ecx
    return Ret(c);  // 00190EBB ret
}

// ScrField_IsFloatSet_00190EC0 (00190EC0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00190EC0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00190EC0 push ecx
    Push(c, c.esi);  // 00190EC1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00190EC2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00190EC6 push esi
    CallAt(c, R32(0x922214u), 0x00190ECD);  // 00190EC7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00190ECD add esp, 0x04
    if (c.eax != 0) {  // 00190ED2 jz 0x00190EE1
        Push(c, c.esi);  // 00190ED4 push esi
        CallAt(c, 0x0011DB20, 0x00190EDA);  // 00190ED5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190EDA add esp, 0x04
        if (c.eax != 0) goto loc_00190EEB;  // 00190EDF jnz 0x00190EEB
    }
    c.eax = R32(c.esp + 0xCu);  // 00190EE1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00190EE5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190EE8 pop esi
    c.ecx = Pop(c);  // 00190EE9 pop ecx
    return Ret(c);  // 00190EEA ret
loc_00190EEB:
    Push(c, 0x807116C4u);  // 00190EEB push 0x807116C4
    c.ecx = c.eax;  // 00190EF0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00190EF7);  // 00190EF2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00190EF9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00190F01 jz 0x00190F07
        c.eax = R32(c.eax);  // 00190F03 mov eax, [eax]
        goto loc_00190F11;  // 00190F05 jmp 0x00190F11
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00190F07 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 00190F0D mov eax, [esp+0x04]
loc_00190F11:
    W32(c.esp + 0x4u, c.eax);  // 00190F11 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00190F15 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00190F1E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00190F22 jnp 0x00190F37
        c.eax = 0x1u;  // 00190F24 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 00190F2B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00190F2F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190F32 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00190F34 pop esi
        c.ecx = Pop(c);  // 00190F35 pop ecx
        return Ret(c);  // 00190F36 ret
    }
    c.eax = 0u;  // 00190F37 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 00190F3B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00190F3F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190F42 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00190F44 pop esi
    c.ecx = Pop(c);  // 00190F45 pop ecx
    return Ret(c);  // 00190F46 ret
}

// ScrField_InitFloat_00190F50 (00190F50)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00190F50(X86Context& c) {
    Push(c, c.ecx);  // 00190F50 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00190F51 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00190F55 push esi
    Push(c, c.eax);  // 00190F56 push eax
    CallAt(c, 0x0011DB20, 0x00190F5C);  // 00190F57 call 0x0011DB20
    c.esi = c.eax;  // 00190F5C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00190F5E add esp, 0x04
    if (c.esi == 0) {  // 00190F63 jnz 0x00190F6A
        c.esi = 0x922E94u;  // 00190F65 mov esi, 0x922E94
    }
    Push(c, 0x838D6A89u);  // 00190F6A push 0x838D6A89
    c.ecx = c.esi;  // 00190F6F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190F76);  // 00190F71 call 0x0011DB70
    if (c.eax == 0) {  // 00190F78 jnz 0x00190F99
        LoadSS(c, 0, R32(0x922EACu));  // 00190F7A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00190F82 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00190F88 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00190F8C push ecx
        Push(c, 0x838D6A89u);  // 00190F8D push 0x838D6A89
        c.ecx = c.esi;  // 00190F92 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00190F99);  // 00190F94 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00190F99 pop esi
    c.ecx = Pop(c);  // 00190F9A pop ecx
    return Ret(c);  // 00190F9B ret
}

// ScrField_IsFloatSet_00190FA0 (00190FA0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00190FA0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00190FA0 push ecx
    Push(c, c.esi);  // 00190FA1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00190FA2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00190FA6 push esi
    CallAt(c, R32(0x922214u), 0x00190FAD);  // 00190FA7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00190FAD add esp, 0x04
    if (c.eax != 0) {  // 00190FB2 jz 0x00190FC1
        Push(c, c.esi);  // 00190FB4 push esi
        CallAt(c, 0x0011DB20, 0x00190FBA);  // 00190FB5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190FBA add esp, 0x04
        if (c.eax != 0) goto loc_00190FCB;  // 00190FBF jnz 0x00190FCB
    }
    c.eax = R32(c.esp + 0xCu);  // 00190FC1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00190FC5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190FC8 pop esi
    c.ecx = Pop(c);  // 00190FC9 pop ecx
    return Ret(c);  // 00190FCA ret
loc_00190FCB:
    Push(c, 0x838D6A89u);  // 00190FCB push 0x838D6A89
    c.ecx = c.eax;  // 00190FD0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00190FD7);  // 00190FD2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00190FD9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00190FE1 jz 0x00190FE7
        c.eax = R32(c.eax);  // 00190FE3 mov eax, [eax]
        goto loc_00190FF1;  // 00190FE5 jmp 0x00190FF1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00190FE7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 00190FED mov eax, [esp+0x04]
loc_00190FF1:
    W32(c.esp + 0x4u, c.eax);  // 00190FF1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00190FF5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00190FFE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00191002 jnp 0x00191017
        c.eax = 0x1u;  // 00191004 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0019100B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019100F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191012 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00191014 pop esi
        c.ecx = Pop(c);  // 00191015 pop ecx
        return Ret(c);  // 00191016 ret
    }
    c.eax = 0u;  // 00191017 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0019101B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019101F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191022 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00191024 pop esi
    c.ecx = Pop(c);  // 00191025 pop ecx
    return Ret(c);  // 00191026 ret
}

// ScrField_InitString_00191030 (00191030)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00191030(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191030 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00191034 push eax
    CallAt(c, 0x0011DB20, 0x0019103A);  // 00191035 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019103A add esp, 0x04
    if (c.eax == 0) {  // 0019103F jnz 0x00191046
        c.eax = 0x922E94u;  // 00191041 mov eax, 0x922E94
    }
    Push(c, 0x75F8CAEAu);  // 00191046 push 0x75F8CAEA
    c.ecx = c.eax;  // 0019104B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00191052);  // 0019104D call 0x00458DA0
    return Ret(c);  // 00191052 ret
}

// ScrField_IsStringSet_00191060 (00191060)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00191060(X86Context& c) {
    Push(c, c.ecx);  // 00191060 push ecx
    Push(c, c.esi);  // 00191061 push esi
    c.esi = R32(c.esp + 0x10u);  // 00191062 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00191066 push esi
    CallAt(c, R32(0x922214u), 0x0019106D);  // 00191067 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019106D add esp, 0x04
    if (c.eax != 0) {  // 00191072 jz 0x00191081
        Push(c, c.esi);  // 00191074 push esi
        CallAt(c, 0x0011DB20, 0x0019107A);  // 00191075 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019107A add esp, 0x04
        if (c.eax != 0) goto loc_0019108B;  // 0019107F jnz 0x0019108B
    }
    c.eax = R32(c.esp + 0xCu);  // 00191081 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00191085 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191088 pop esi
    c.ecx = Pop(c);  // 00191089 pop ecx
    return Ret(c);  // 0019108A ret
loc_0019108B:
    Push(c, 0x75F8CAEAu);  // 0019108B push 0x75F8CAEA
    c.ecx = c.esp + 0x8u;  // 00191090 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00191094 push ecx
    c.ecx = c.eax;  // 00191095 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019109C);  // 00191097 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019109C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019109E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001910A4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001910A7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001910AB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x001910B2);  // 001910AD call 0x0011D640
    c.eax = c.esi;  // 001910B2 mov eax, esi
    c.esi = Pop(c);  // 001910B4 pop esi
    c.ecx = Pop(c);  // 001910B5 pop ecx
    return Ret(c);  // 001910B6 ret
}

// ScrField_InitString_001910C0 (001910C0)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_001910C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001910C0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001910C4 push eax
    CallAt(c, 0x0011DB20, 0x001910CA);  // 001910C5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001910CA add esp, 0x04
    if (c.eax == 0) {  // 001910CF jnz 0x001910D6
        c.eax = 0x922E94u;  // 001910D1 mov eax, 0x922E94
    }
    Push(c, 0x22950D34u);  // 001910D6 push 0x22950D34
    c.ecx = c.eax;  // 001910DB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001910E2);  // 001910DD call 0x00458DA0
    return Ret(c);  // 001910E2 ret
}

// ScrField_IsStringSet_001910F0 (001910F0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_001910F0(X86Context& c) {
    Push(c, c.ecx);  // 001910F0 push ecx
    Push(c, c.esi);  // 001910F1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001910F2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001910F6 push esi
    CallAt(c, R32(0x922214u), 0x001910FD);  // 001910F7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001910FD add esp, 0x04
    if (c.eax != 0) {  // 00191102 jz 0x00191111
        Push(c, c.esi);  // 00191104 push esi
        CallAt(c, 0x0011DB20, 0x0019110A);  // 00191105 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019110A add esp, 0x04
        if (c.eax != 0) goto loc_0019111B;  // 0019110F jnz 0x0019111B
    }
    c.eax = R32(c.esp + 0xCu);  // 00191111 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00191115 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191118 pop esi
    c.ecx = Pop(c);  // 00191119 pop ecx
    return Ret(c);  // 0019111A ret
loc_0019111B:
    Push(c, 0x22950D34u);  // 0019111B push 0x22950D34
    c.ecx = c.esp + 0x8u;  // 00191120 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00191124 push ecx
    c.ecx = c.eax;  // 00191125 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019112C);  // 00191127 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019112C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019112E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00191134 setnz dl
    c.ecx = c.esp + 0x4u;  // 00191137 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019113B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00191142);  // 0019113D call 0x0011D640
    c.eax = c.esi;  // 00191142 mov eax, esi
    c.esi = Pop(c);  // 00191144 pop esi
    c.ecx = Pop(c);  // 00191145 pop ecx
    return Ret(c);  // 00191146 ret
}

// ScrField_InitInt_00191150 (00191150)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00191150(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191150 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00191154 push esi
    Push(c, c.eax);  // 00191155 push eax
    CallAt(c, 0x0011DB20, 0x0019115B);  // 00191156 call 0x0011DB20
    c.esi = c.eax;  // 0019115B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019115D add esp, 0x04
    if (c.esi == 0) {  // 00191162 jnz 0x00191169
        c.esi = 0x922E94u;  // 00191164 mov esi, 0x922E94
    }
    Push(c, 0x6067ECE3u);  // 00191169 push 0x6067ECE3
    c.ecx = c.esi;  // 0019116E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191175);  // 00191170 call 0x0011DB70
    if (c.eax == 0) {  // 00191177 jnz 0x0019118B
        c.eax = R32(0x922EC0u);  // 00191179 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019117E push eax
        Push(c, 0x6067ECE3u);  // 0019117F push 0x6067ECE3
        c.ecx = c.esi;  // 00191184 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019118B);  // 00191186 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019118B pop esi
    return Ret(c);  // 0019118C ret
}

// ScrField_IsIntSet_00191190 (00191190)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00191190(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00191190 push esi
    c.esi = R32(c.esp + 0xCu);  // 00191191 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00191195 push esi
    CallAt(c, R32(0x922214u), 0x0019119C);  // 00191196 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019119C add esp, 0x04
    if (c.eax != 0) {  // 001911A1 jz 0x001911B0
        Push(c, c.esi);  // 001911A3 push esi
        CallAt(c, 0x0011DB20, 0x001911A9);  // 001911A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001911A9 add esp, 0x04
        if (c.eax != 0) goto loc_001911B9;  // 001911AE jnz 0x001911B9
    }
    c.eax = R32(c.esp + 0x8u);  // 001911B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001911B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001911B7 pop esi
    return Ret(c);  // 001911B8 ret
loc_001911B9:
    Push(c, 0x6067ECE3u);  // 001911B9 push 0x6067ECE3
    c.ecx = c.eax;  // 001911BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001911C5);  // 001911C0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001911C7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001911CD jz 0x001911DE
        c.eax = R32(c.eax);  // 001911CF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001911D3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001911D7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001911DA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001911DC pop esi
        return Ret(c);  // 001911DD ret
    }
    c.eax = c.ecx;  // 001911DE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001911E2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001911E6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001911E9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001911EB pop esi
    return Ret(c);  // 001911EC ret
}

// ScrField_InitInt_001911F0 (001911F0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001911F0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001911F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001911F4 push esi
    Push(c, c.eax);  // 001911F5 push eax
    CallAt(c, 0x0011DB20, 0x001911FB);  // 001911F6 call 0x0011DB20
    c.esi = c.eax;  // 001911FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001911FD add esp, 0x04
    if (c.esi == 0) {  // 00191202 jnz 0x00191209
        c.esi = 0x922E94u;  // 00191204 mov esi, 0x922E94
    }
    Push(c, 0x5A82FEDu);  // 00191209 push 0x5A82FED
    c.ecx = c.esi;  // 0019120E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191215);  // 00191210 call 0x0011DB70
    if (c.eax == 0) {  // 00191217 jnz 0x0019122B
        c.eax = R32(0x922EC0u);  // 00191219 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019121E push eax
        Push(c, 0x5A82FEDu);  // 0019121F push 0x5A82FED
        c.ecx = c.esi;  // 00191224 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019122B);  // 00191226 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019122B pop esi
    return Ret(c);  // 0019122C ret
}

// ScrField_IsIntSet_00191230 (00191230)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00191230(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00191230 push esi
    c.esi = R32(c.esp + 0xCu);  // 00191231 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00191235 push esi
    CallAt(c, R32(0x922214u), 0x0019123C);  // 00191236 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019123C add esp, 0x04
    if (c.eax != 0) {  // 00191241 jz 0x00191250
        Push(c, c.esi);  // 00191243 push esi
        CallAt(c, 0x0011DB20, 0x00191249);  // 00191244 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191249 add esp, 0x04
        if (c.eax != 0) goto loc_00191259;  // 0019124E jnz 0x00191259
    }
    c.eax = R32(c.esp + 0x8u);  // 00191250 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00191254 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191257 pop esi
    return Ret(c);  // 00191258 ret
loc_00191259:
    Push(c, 0x5A82FEDu);  // 00191259 push 0x5A82FED
    c.ecx = c.eax;  // 0019125E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00191265);  // 00191260 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00191267 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019126D jz 0x0019127E
        c.eax = R32(c.eax);  // 0019126F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00191273 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191277 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019127A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019127C pop esi
        return Ret(c);  // 0019127D ret
    }
    c.eax = c.ecx;  // 0019127E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00191282 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191286 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191289 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019128B pop esi
    return Ret(c);  // 0019128C ret
}

// ScrField_InitByte (00191290)
// ScrField_InitByte (ent): the same with the undefined byte (0x922ed0), stored into the low byte of a stack slot (the
// pushed ecx) and passed as that whole word
void ScrField_InitByte(X86Context& c) {
    Push(c, c.ecx);  // 00191290 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00191291 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00191295 push esi
    Push(c, c.eax);  // 00191296 push eax
    CallAt(c, 0x0011DB20, 0x0019129C);  // 00191297 call 0x0011DB20
    c.esi = c.eax;  // 0019129C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019129E add esp, 0x04
    if (c.esi == 0) {  // 001912A3 jnz 0x001912AA
        c.esi = 0x922E94u;  // 001912A5 mov esi, 0x922E94
    }
    Push(c, 0xEC299128u);  // 001912AA push 0xEC299128
    c.ecx = c.esi;  // 001912AF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001912B6);  // 001912B1 call 0x0011DB70
    if (c.eax == 0) {  // 001912B8 jnz 0x001912D5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001912BA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 001912C0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 001912C4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 001912C8 push edx
        Push(c, 0xEC299128u);  // 001912C9 push 0xEC299128
        c.ecx = c.esi;  // 001912CE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001912D5);  // 001912D0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001912D5 pop esi
    c.ecx = Pop(c);  // 001912D6 pop ecx
    return Ret(c);  // 001912D7 ret
}

// ScrField_InitInt_00191340 (00191340)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00191340(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191340 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00191344 push esi
    Push(c, c.eax);  // 00191345 push eax
    CallAt(c, 0x0011DB20, 0x0019134B);  // 00191346 call 0x0011DB20
    c.esi = c.eax;  // 0019134B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019134D add esp, 0x04
    if (c.esi == 0) {  // 00191352 jnz 0x00191359
        c.esi = 0x922E94u;  // 00191354 mov esi, 0x922E94
    }
    Push(c, 0x2D62A20u);  // 00191359 push 0x2D62A20
    c.ecx = c.esi;  // 0019135E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191365);  // 00191360 call 0x0011DB70
    if (c.eax == 0) {  // 00191367 jnz 0x0019137B
        c.eax = R32(0x922EC0u);  // 00191369 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019136E push eax
        Push(c, 0x2D62A20u);  // 0019136F push 0x2D62A20
        c.ecx = c.esi;  // 00191374 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019137B);  // 00191376 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019137B pop esi
    return Ret(c);  // 0019137C ret
}

// ScrField_IsIntSet_00191380 (00191380)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00191380(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00191380 push esi
    c.esi = R32(c.esp + 0xCu);  // 00191381 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00191385 push esi
    CallAt(c, R32(0x922214u), 0x0019138C);  // 00191386 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019138C add esp, 0x04
    if (c.eax != 0) {  // 00191391 jz 0x001913A0
        Push(c, c.esi);  // 00191393 push esi
        CallAt(c, 0x0011DB20, 0x00191399);  // 00191394 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191399 add esp, 0x04
        if (c.eax != 0) goto loc_001913A9;  // 0019139E jnz 0x001913A9
    }
    c.eax = R32(c.esp + 0x8u);  // 001913A0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001913A4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001913A7 pop esi
    return Ret(c);  // 001913A8 ret
loc_001913A9:
    Push(c, 0x2D62A20u);  // 001913A9 push 0x2D62A20
    c.ecx = c.eax;  // 001913AE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001913B5);  // 001913B0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001913B7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001913BD jz 0x001913CE
        c.eax = R32(c.eax);  // 001913BF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001913C3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001913C7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001913CA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001913CC pop esi
        return Ret(c);  // 001913CD ret
    }
    c.eax = c.ecx;  // 001913CE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001913D2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001913D6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001913D9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001913DB pop esi
    return Ret(c);  // 001913DC ret
}

// ScrField_InitInt_001913E0 (001913E0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001913E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001913E0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001913E4 push esi
    Push(c, c.eax);  // 001913E5 push eax
    CallAt(c, 0x0011DB20, 0x001913EB);  // 001913E6 call 0x0011DB20
    c.esi = c.eax;  // 001913EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001913ED add esp, 0x04
    if (c.esi == 0) {  // 001913F2 jnz 0x001913F9
        c.esi = 0x922E94u;  // 001913F4 mov esi, 0x922E94
    }
    Push(c, 0x7599373Du);  // 001913F9 push 0x7599373D
    c.ecx = c.esi;  // 001913FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191405);  // 00191400 call 0x0011DB70
    if (c.eax == 0) {  // 00191407 jnz 0x0019141B
        c.eax = R32(0x922EC0u);  // 00191409 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019140E push eax
        Push(c, 0x7599373Du);  // 0019140F push 0x7599373D
        c.ecx = c.esi;  // 00191414 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019141B);  // 00191416 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019141B pop esi
    return Ret(c);  // 0019141C ret
}

// ScrField_IsIntSet_00191420 (00191420)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00191420(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00191420 push esi
    c.esi = R32(c.esp + 0xCu);  // 00191421 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00191425 push esi
    CallAt(c, R32(0x922214u), 0x0019142C);  // 00191426 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019142C add esp, 0x04
    if (c.eax != 0) {  // 00191431 jz 0x00191440
        Push(c, c.esi);  // 00191433 push esi
        CallAt(c, 0x0011DB20, 0x00191439);  // 00191434 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191439 add esp, 0x04
        if (c.eax != 0) goto loc_00191449;  // 0019143E jnz 0x00191449
    }
    c.eax = R32(c.esp + 0x8u);  // 00191440 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00191444 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191447 pop esi
    return Ret(c);  // 00191448 ret
loc_00191449:
    Push(c, 0x7599373Du);  // 00191449 push 0x7599373D
    c.ecx = c.eax;  // 0019144E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00191455);  // 00191450 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00191457 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019145D jz 0x0019146E
        c.eax = R32(c.eax);  // 0019145F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00191463 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191467 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019146A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019146C pop esi
        return Ret(c);  // 0019146D ret
    }
    c.eax = c.ecx;  // 0019146E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00191472 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191476 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191479 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019147B pop esi
    return Ret(c);  // 0019147C ret
}

// ScrField_InitString_00191480 (00191480)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00191480(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191480 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00191484 push eax
    CallAt(c, 0x0011DB20, 0x0019148A);  // 00191485 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019148A add esp, 0x04
    if (c.eax == 0) {  // 0019148F jnz 0x00191496
        c.eax = 0x922E94u;  // 00191491 mov eax, 0x922E94
    }
    Push(c, 0xD8DBB2BBu);  // 00191496 push 0xD8DBB2BB
    c.ecx = c.eax;  // 0019149B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001914A2);  // 0019149D call 0x00458DA0
    return Ret(c);  // 001914A2 ret
}

// ScrField_IsStringSet_001914B0 (001914B0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_001914B0(X86Context& c) {
    Push(c, c.ecx);  // 001914B0 push ecx
    Push(c, c.esi);  // 001914B1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001914B2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001914B6 push esi
    CallAt(c, R32(0x922214u), 0x001914BD);  // 001914B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001914BD add esp, 0x04
    if (c.eax != 0) {  // 001914C2 jz 0x001914D1
        Push(c, c.esi);  // 001914C4 push esi
        CallAt(c, 0x0011DB20, 0x001914CA);  // 001914C5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001914CA add esp, 0x04
        if (c.eax != 0) goto loc_001914DB;  // 001914CF jnz 0x001914DB
    }
    c.eax = R32(c.esp + 0xCu);  // 001914D1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001914D5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001914D8 pop esi
    c.ecx = Pop(c);  // 001914D9 pop ecx
    return Ret(c);  // 001914DA ret
loc_001914DB:
    Push(c, 0xD8DBB2BBu);  // 001914DB push 0xD8DBB2BB
    c.ecx = c.esp + 0x8u;  // 001914E0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001914E4 push ecx
    c.ecx = c.eax;  // 001914E5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001914EC);  // 001914E7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001914EC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001914EE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001914F4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001914F7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001914FB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00191502);  // 001914FD call 0x0011D640
    c.eax = c.esi;  // 00191502 mov eax, esi
    c.esi = Pop(c);  // 00191504 pop esi
    c.ecx = Pop(c);  // 00191505 pop ecx
    return Ret(c);  // 00191506 ret
}

// ScrField_InitString_00191510 (00191510)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00191510(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191510 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00191514 push eax
    CallAt(c, 0x0011DB20, 0x0019151A);  // 00191515 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019151A add esp, 0x04
    if (c.eax == 0) {  // 0019151F jnz 0x00191526
        c.eax = 0x922E94u;  // 00191521 mov eax, 0x922E94
    }
    Push(c, 0x35F3ABC6u);  // 00191526 push 0x35F3ABC6
    c.ecx = c.eax;  // 0019152B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00191532);  // 0019152D call 0x00458DA0
    return Ret(c);  // 00191532 ret
}

// ScrField_IsStringSet_00191540 (00191540)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00191540(X86Context& c) {
    Push(c, c.ecx);  // 00191540 push ecx
    Push(c, c.esi);  // 00191541 push esi
    c.esi = R32(c.esp + 0x10u);  // 00191542 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00191546 push esi
    CallAt(c, R32(0x922214u), 0x0019154D);  // 00191547 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019154D add esp, 0x04
    if (c.eax != 0) {  // 00191552 jz 0x00191561
        Push(c, c.esi);  // 00191554 push esi
        CallAt(c, 0x0011DB20, 0x0019155A);  // 00191555 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019155A add esp, 0x04
        if (c.eax != 0) goto loc_0019156B;  // 0019155F jnz 0x0019156B
    }
    c.eax = R32(c.esp + 0xCu);  // 00191561 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00191565 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191568 pop esi
    c.ecx = Pop(c);  // 00191569 pop ecx
    return Ret(c);  // 0019156A ret
loc_0019156B:
    Push(c, 0x35F3ABC6u);  // 0019156B push 0x35F3ABC6
    c.ecx = c.esp + 0x8u;  // 00191570 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00191574 push ecx
    c.ecx = c.eax;  // 00191575 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019157C);  // 00191577 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019157C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019157E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00191584 setnz dl
    c.ecx = c.esp + 0x4u;  // 00191587 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019158B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00191592);  // 0019158D call 0x0011D640
    c.eax = c.esi;  // 00191592 mov eax, esi
    c.esi = Pop(c);  // 00191594 pop esi
    c.ecx = Pop(c);  // 00191595 pop ecx
    return Ret(c);  // 00191596 ret
}

// ScrField_InitInt_001915A0 (001915A0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001915A0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001915A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001915A4 push esi
    Push(c, c.eax);  // 001915A5 push eax
    CallAt(c, 0x0011DB20, 0x001915AB);  // 001915A6 call 0x0011DB20
    c.esi = c.eax;  // 001915AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001915AD add esp, 0x04
    if (c.esi == 0) {  // 001915B2 jnz 0x001915B9
        c.esi = 0x922E94u;  // 001915B4 mov esi, 0x922E94
    }
    Push(c, 0xD82F7174u);  // 001915B9 push 0xD82F7174
    c.ecx = c.esi;  // 001915BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001915C5);  // 001915C0 call 0x0011DB70
    if (c.eax == 0) {  // 001915C7 jnz 0x001915DB
        c.eax = R32(0x922EB4u);  // 001915C9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001915CE push eax
        Push(c, 0xD82F7174u);  // 001915CF push 0xD82F7174
        c.ecx = c.esi;  // 001915D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001915DB);  // 001915D6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001915DB pop esi
    return Ret(c);  // 001915DC ret
}

// ScrField_IsIntSet_001915E0 (001915E0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001915E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001915E0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001915E1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001915E5 push esi
    CallAt(c, R32(0x922214u), 0x001915EC);  // 001915E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001915EC add esp, 0x04
    if (c.eax != 0) {  // 001915F1 jz 0x00191600
        Push(c, c.esi);  // 001915F3 push esi
        CallAt(c, 0x0011DB20, 0x001915F9);  // 001915F4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001915F9 add esp, 0x04
        if (c.eax != 0) goto loc_00191609;  // 001915FE jnz 0x00191609
    }
    c.eax = R32(c.esp + 0x8u);  // 00191600 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00191604 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191607 pop esi
    return Ret(c);  // 00191608 ret
loc_00191609:
    Push(c, 0xD82F7174u);  // 00191609 push 0xD82F7174
    c.ecx = c.eax;  // 0019160E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00191615);  // 00191610 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00191617 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0019161D jz 0x0019162E
        c.eax = R32(c.eax);  // 0019161F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00191623 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191627 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019162A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019162C pop esi
        return Ret(c);  // 0019162D ret
    }
    c.eax = c.ecx;  // 0019162E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00191632 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00191636 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00191639 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019163B pop esi
    return Ret(c);  // 0019163C ret
}

// ScrField_InitInt_00191640 (00191640)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00191640(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191640 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00191644 push esi
    Push(c, c.eax);  // 00191645 push eax
    CallAt(c, 0x0011DB20, 0x0019164B);  // 00191646 call 0x0011DB20
    c.esi = c.eax;  // 0019164B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019164D add esp, 0x04
    if (c.esi == 0) {  // 00191652 jnz 0x00191659
        c.esi = 0x922E94u;  // 00191654 mov esi, 0x922E94
    }
    Push(c, 0x33A4EA6Cu);  // 00191659 push 0x33A4EA6C
    c.ecx = c.esi;  // 0019165E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191665);  // 00191660 call 0x0011DB70
    if (c.eax == 0) {  // 00191667 jnz 0x0019167B
        c.eax = R32(0x922EC0u);  // 00191669 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019166E push eax
        Push(c, 0x33A4EA6Cu);  // 0019166F push 0x33A4EA6C
        c.ecx = c.esi;  // 00191674 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019167B);  // 00191676 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019167B pop esi
    return Ret(c);  // 0019167C ret
}

// ScrField_IsIntSet_00191680 (00191680)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00191680(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00191680 push esi
    c.esi = R32(c.esp + 0xCu);  // 00191681 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00191685 push esi
    CallAt(c, R32(0x922214u), 0x0019168C);  // 00191686 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019168C add esp, 0x04
    if (c.eax != 0) {  // 00191691 jz 0x001916A0
        Push(c, c.esi);  // 00191693 push esi
        CallAt(c, 0x0011DB20, 0x00191699);  // 00191694 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00191699 add esp, 0x04
        if (c.eax != 0) goto loc_001916A9;  // 0019169E jnz 0x001916A9
    }
    c.eax = R32(c.esp + 0x8u);  // 001916A0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001916A4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001916A7 pop esi
    return Ret(c);  // 001916A8 ret
loc_001916A9:
    Push(c, 0x33A4EA6Cu);  // 001916A9 push 0x33A4EA6C
    c.ecx = c.eax;  // 001916AE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001916B5);  // 001916B0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001916B7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001916BD jz 0x001916CE
        c.eax = R32(c.eax);  // 001916BF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001916C3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001916C7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001916CA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001916CC pop esi
        return Ret(c);  // 001916CD ret
    }
    c.eax = c.ecx;  // 001916CE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001916D2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001916D6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001916D9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001916DB pop esi
    return Ret(c);  // 001916DC ret
}

// ScrField_InitString_001916E0 (001916E0)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_001916E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001916E0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001916E4 push eax
    CallAt(c, 0x0011DB20, 0x001916EA);  // 001916E5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001916EA add esp, 0x04
    if (c.eax == 0) {  // 001916EF jnz 0x001916F6
        c.eax = 0x922E94u;  // 001916F1 mov eax, 0x922E94
    }
    Push(c, 0x16E6CF7Eu);  // 001916F6 push 0x16E6CF7E
    c.ecx = c.eax;  // 001916FB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00191702);  // 001916FD call 0x00458DA0
    return Ret(c);  // 00191702 ret
}

// ScrField_IsStringSet_00191710 (00191710)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00191710(X86Context& c) {
    Push(c, c.ecx);  // 00191710 push ecx
    Push(c, c.esi);  // 00191711 push esi
    c.esi = R32(c.esp + 0x10u);  // 00191712 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00191716 push esi
    CallAt(c, R32(0x922214u), 0x0019171D);  // 00191717 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019171D add esp, 0x04
    if (c.eax != 0) {  // 00191722 jz 0x00191731
        Push(c, c.esi);  // 00191724 push esi
        CallAt(c, 0x0011DB20, 0x0019172A);  // 00191725 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019172A add esp, 0x04
        if (c.eax != 0) goto loc_0019173B;  // 0019172F jnz 0x0019173B
    }
    c.eax = R32(c.esp + 0xCu);  // 00191731 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00191735 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191738 pop esi
    c.ecx = Pop(c);  // 00191739 pop ecx
    return Ret(c);  // 0019173A ret
loc_0019173B:
    Push(c, 0x16E6CF7Eu);  // 0019173B push 0x16E6CF7E
    c.ecx = c.esp + 0x8u;  // 00191740 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00191744 push ecx
    c.ecx = c.eax;  // 00191745 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019174C);  // 00191747 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019174C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019174E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00191754 setnz dl
    c.ecx = c.esp + 0x4u;  // 00191757 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019175B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00191762);  // 0019175D call 0x0011D640
    c.eax = c.esi;  // 00191762 mov eax, esi
    c.esi = Pop(c);  // 00191764 pop esi
    c.ecx = Pop(c);  // 00191765 pop ecx
    return Ret(c);  // 00191766 ret
}

// ScrField_InitString_00191770 (00191770)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00191770(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191770 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00191774 push eax
    CallAt(c, 0x0011DB20, 0x0019177A);  // 00191775 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019177A add esp, 0x04
    if (c.eax == 0) {  // 0019177F jnz 0x00191786
        c.eax = 0x922E94u;  // 00191781 mov eax, 0x922E94
    }
    Push(c, 0xE5D3774Fu);  // 00191786 push 0xE5D3774F
    c.ecx = c.eax;  // 0019178B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00191792);  // 0019178D call 0x00458DA0
    return Ret(c);  // 00191792 ret
}

// ScrField_IsStringSet_001917A0 (001917A0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_001917A0(X86Context& c) {
    Push(c, c.ecx);  // 001917A0 push ecx
    Push(c, c.esi);  // 001917A1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001917A2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001917A6 push esi
    CallAt(c, R32(0x922214u), 0x001917AD);  // 001917A7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001917AD add esp, 0x04
    if (c.eax != 0) {  // 001917B2 jz 0x001917C1
        Push(c, c.esi);  // 001917B4 push esi
        CallAt(c, 0x0011DB20, 0x001917BA);  // 001917B5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001917BA add esp, 0x04
        if (c.eax != 0) goto loc_001917CB;  // 001917BF jnz 0x001917CB
    }
    c.eax = R32(c.esp + 0xCu);  // 001917C1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001917C5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001917C8 pop esi
    c.ecx = Pop(c);  // 001917C9 pop ecx
    return Ret(c);  // 001917CA ret
loc_001917CB:
    Push(c, 0xE5D3774Fu);  // 001917CB push 0xE5D3774F
    c.ecx = c.esp + 0x8u;  // 001917D0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001917D4 push ecx
    c.ecx = c.eax;  // 001917D5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001917DC);  // 001917D7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001917DC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001917DE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001917E4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001917E7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001917EB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x001917F2);  // 001917ED call 0x0011D640
    c.eax = c.esi;  // 001917F2 mov eax, esi
    c.esi = Pop(c);  // 001917F4 pop esi
    c.ecx = Pop(c);  // 001917F5 pop ecx
    return Ret(c);  // 001917F6 ret
}

// ScrField_InitFloat_00191920 (00191920)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00191920(X86Context& c) {
    Push(c, c.ecx);  // 00191920 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00191921 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00191925 push esi
    Push(c, c.eax);  // 00191926 push eax
    CallAt(c, 0x0011DB20, 0x0019192C);  // 00191927 call 0x0011DB20
    c.esi = c.eax;  // 0019192C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019192E add esp, 0x04
    if (c.esi == 0) {  // 00191933 jnz 0x0019193A
        c.esi = 0x922E94u;  // 00191935 mov esi, 0x922E94
    }
    Push(c, 0x1757A0Eu);  // 0019193A push 0x1757A0E
    c.ecx = c.esi;  // 0019193F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00191946);  // 00191941 call 0x0011DB70
    if (c.eax == 0) {  // 00191948 jnz 0x00191969
        LoadSS(c, 0, R32(0x922EACu));  // 0019194A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00191952 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00191958 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0019195C push ecx
        Push(c, 0x1757A0Eu);  // 0019195D push 0x1757A0E
        c.ecx = c.esi;  // 00191962 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00191969);  // 00191964 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00191969 pop esi
    c.ecx = Pop(c);  // 0019196A pop ecx
    return Ret(c);  // 0019196B ret
}

// ScrField_IsFloatSet_00191970 (00191970)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00191970(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00191970 push ecx
    Push(c, c.esi);  // 00191971 push esi
    c.esi = R32(c.esp + 0x10u);  // 00191972 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00191976 push esi
    CallAt(c, R32(0x922214u), 0x0019197D);  // 00191977 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019197D add esp, 0x04
    if (c.eax != 0) {  // 00191982 jz 0x00191991
        Push(c, c.esi);  // 00191984 push esi
        CallAt(c, 0x0011DB20, 0x0019198A);  // 00191985 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019198A add esp, 0x04
        if (c.eax != 0) goto loc_0019199B;  // 0019198F jnz 0x0019199B
    }
    c.eax = R32(c.esp + 0xCu);  // 00191991 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00191995 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00191998 pop esi
    c.ecx = Pop(c);  // 00191999 pop ecx
    return Ret(c);  // 0019199A ret
loc_0019199B:
    Push(c, 0x1757A0Eu);  // 0019199B push 0x1757A0E
    c.ecx = c.eax;  // 001919A0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001919A7);  // 001919A2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 001919A9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 001919B1 jz 0x001919B7
        c.eax = R32(c.eax);  // 001919B3 mov eax, [eax]
        goto loc_001919C1;  // 001919B5 jmp 0x001919C1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001919B7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 001919BD mov eax, [esp+0x04]
loc_001919C1:
    W32(c.esp + 0x4u, c.eax);  // 001919C1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 001919C5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001919CE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001919D2 jnp 0x001919E7
        c.eax = 0x1u;  // 001919D4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 001919DB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001919DF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001919E2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001919E4 pop esi
        c.ecx = Pop(c);  // 001919E5 pop ecx
        return Ret(c);  // 001919E6 ret
    }
    c.eax = 0u;  // 001919E7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 001919EB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001919EF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001919F2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001919F4 pop esi
    c.ecx = Pop(c);  // 001919F5 pop ecx
    return Ret(c);  // 001919F6 ret
}

// ScrField_InitString_00191A00 (00191A00)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00191A00(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00191A00 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00191A04 push eax
    CallAt(c, 0x0011DB20, 0x00191A0A);  // 00191A05 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00191A0A add esp, 0x04
    if (c.eax == 0) {  // 00191A0F jnz 0x00191A16
        c.eax = 0x922E94u;  // 00191A11 mov eax, 0x922E94
    }
    Push(c, 0x9C1519ACu);  // 00191A16 push 0x9C1519AC
    c.ecx = c.eax;  // 00191A1B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00191A22);  // 00191A1D call 0x00458DA0
    return Ret(c);  // 00191A22 ret
}

// ScrField_IsIntSet_001954A0 (001954A0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001954A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001954A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001954A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001954A5 push esi
    CallAt(c, R32(0x922214u), 0x001954AC);  // 001954A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001954AC add esp, 0x04
    if (c.eax != 0) {  // 001954B1 jz 0x001954C0
        Push(c, c.esi);  // 001954B3 push esi
        CallAt(c, 0x0011DB20, 0x001954B9);  // 001954B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001954B9 add esp, 0x04
        if (c.eax != 0) goto loc_001954C9;  // 001954BE jnz 0x001954C9
    }
    c.eax = R32(c.esp + 0x8u);  // 001954C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001954C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001954C7 pop esi
    return Ret(c);  // 001954C8 ret
loc_001954C9:
    Push(c, 0x77F1E6FAu);  // 001954C9 push 0x77F1E6FA
    c.ecx = c.eax;  // 001954CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001954D5);  // 001954D0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001954D7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001954DD jz 0x001954EE
        c.eax = R32(c.eax);  // 001954DF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001954E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001954E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001954EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001954EC pop esi
        return Ret(c);  // 001954ED ret
    }
    c.eax = c.ecx;  // 001954EE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001954F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001954F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001954F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001954FB pop esi
    return Ret(c);  // 001954FC ret
}

// ScrField_InitString_00195500 (00195500)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00195500(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195500 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00195504 push eax
    CallAt(c, 0x0011DB20, 0x0019550A);  // 00195505 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019550A add esp, 0x04
    if (c.eax == 0) {  // 0019550F jnz 0x00195516
        c.eax = 0x922E94u;  // 00195511 mov eax, 0x922E94
    }
    Push(c, 0x1E0D2E88u);  // 00195516 push 0x1E0D2E88
    c.ecx = c.eax;  // 0019551B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00195522);  // 0019551D call 0x00458DA0
    return Ret(c);  // 00195522 ret
}

// ScrField_IsStringSet_00195530 (00195530)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00195530(X86Context& c) {
    Push(c, c.ecx);  // 00195530 push ecx
    Push(c, c.esi);  // 00195531 push esi
    c.esi = R32(c.esp + 0x10u);  // 00195532 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00195536 push esi
    CallAt(c, R32(0x922214u), 0x0019553D);  // 00195537 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019553D add esp, 0x04
    if (c.eax != 0) {  // 00195542 jz 0x00195551
        Push(c, c.esi);  // 00195544 push esi
        CallAt(c, 0x0011DB20, 0x0019554A);  // 00195545 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019554A add esp, 0x04
        if (c.eax != 0) goto loc_0019555B;  // 0019554F jnz 0x0019555B
    }
    c.eax = R32(c.esp + 0xCu);  // 00195551 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00195555 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195558 pop esi
    c.ecx = Pop(c);  // 00195559 pop ecx
    return Ret(c);  // 0019555A ret
loc_0019555B:
    Push(c, 0x1E0D2E88u);  // 0019555B push 0x1E0D2E88
    c.ecx = c.esp + 0x8u;  // 00195560 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00195564 push ecx
    c.ecx = c.eax;  // 00195565 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019556C);  // 00195567 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019556C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019556E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00195574 setnz dl
    c.ecx = c.esp + 0x4u;  // 00195577 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019557B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00195582);  // 0019557D call 0x0011D640
    c.eax = c.esi;  // 00195582 mov eax, esi
    c.esi = Pop(c);  // 00195584 pop esi
    c.ecx = Pop(c);  // 00195585 pop ecx
    return Ret(c);  // 00195586 ret
}

// ScrField_InitInt_00195590 (00195590)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00195590(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195590 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00195594 push esi
    Push(c, c.eax);  // 00195595 push eax
    CallAt(c, 0x0011DB20, 0x0019559B);  // 00195596 call 0x0011DB20
    c.esi = c.eax;  // 0019559B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019559D add esp, 0x04
    if (c.esi == 0) {  // 001955A2 jnz 0x001955A9
        c.esi = 0x922E94u;  // 001955A4 mov esi, 0x922E94
    }
    Push(c, 0xEE885A52u);  // 001955A9 push 0xEE885A52
    c.ecx = c.esi;  // 001955AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001955B5);  // 001955B0 call 0x0011DB70
    if (c.eax == 0) {  // 001955B7 jnz 0x001955CB
        c.eax = R32(0x922EC0u);  // 001955B9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001955BE push eax
        Push(c, 0xEE885A52u);  // 001955BF push 0xEE885A52
        c.ecx = c.esi;  // 001955C4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001955CB);  // 001955C6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001955CB pop esi
    return Ret(c);  // 001955CC ret
}

// ScrField_IsIntSet_001955D0 (001955D0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001955D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001955D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001955D1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001955D5 push esi
    CallAt(c, R32(0x922214u), 0x001955DC);  // 001955D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001955DC add esp, 0x04
    if (c.eax != 0) {  // 001955E1 jz 0x001955F0
        Push(c, c.esi);  // 001955E3 push esi
        CallAt(c, 0x0011DB20, 0x001955E9);  // 001955E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001955E9 add esp, 0x04
        if (c.eax != 0) goto loc_001955F9;  // 001955EE jnz 0x001955F9
    }
    c.eax = R32(c.esp + 0x8u);  // 001955F0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001955F4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001955F7 pop esi
    return Ret(c);  // 001955F8 ret
loc_001955F9:
    Push(c, 0xEE885A52u);  // 001955F9 push 0xEE885A52
    c.ecx = c.eax;  // 001955FE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195605);  // 00195600 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00195607 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019560D jz 0x0019561E
        c.eax = R32(c.eax);  // 0019560F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00195613 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195617 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019561A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019561C pop esi
        return Ret(c);  // 0019561D ret
    }
    c.eax = c.ecx;  // 0019561E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00195622 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195626 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195629 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019562B pop esi
    return Ret(c);  // 0019562C ret
}

// ScrField_InitString_00195630 (00195630)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00195630(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195630 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00195634 push eax
    CallAt(c, 0x0011DB20, 0x0019563A);  // 00195635 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019563A add esp, 0x04
    if (c.eax == 0) {  // 0019563F jnz 0x00195646
        c.eax = 0x922E94u;  // 00195641 mov eax, 0x922E94
    }
    Push(c, 0x1CC76848u);  // 00195646 push 0x1CC76848
    c.ecx = c.eax;  // 0019564B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00195652);  // 0019564D call 0x00458DA0
    return Ret(c);  // 00195652 ret
}

// ScrField_IsStringSet_00195660 (00195660)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00195660(X86Context& c) {
    Push(c, c.ecx);  // 00195660 push ecx
    Push(c, c.esi);  // 00195661 push esi
    c.esi = R32(c.esp + 0x10u);  // 00195662 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00195666 push esi
    CallAt(c, R32(0x922214u), 0x0019566D);  // 00195667 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019566D add esp, 0x04
    if (c.eax != 0) {  // 00195672 jz 0x00195681
        Push(c, c.esi);  // 00195674 push esi
        CallAt(c, 0x0011DB20, 0x0019567A);  // 00195675 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019567A add esp, 0x04
        if (c.eax != 0) goto loc_0019568B;  // 0019567F jnz 0x0019568B
    }
    c.eax = R32(c.esp + 0xCu);  // 00195681 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00195685 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195688 pop esi
    c.ecx = Pop(c);  // 00195689 pop ecx
    return Ret(c);  // 0019568A ret
loc_0019568B:
    Push(c, 0x1CC76848u);  // 0019568B push 0x1CC76848
    c.ecx = c.esp + 0x8u;  // 00195690 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00195694 push ecx
    c.ecx = c.eax;  // 00195695 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019569C);  // 00195697 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019569C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019569E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001956A4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001956A7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001956AB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x001956B2);  // 001956AD call 0x0011D640
    c.eax = c.esi;  // 001956B2 mov eax, esi
    c.esi = Pop(c);  // 001956B4 pop esi
    c.ecx = Pop(c);  // 001956B5 pop ecx
    return Ret(c);  // 001956B6 ret
}

// ScrField_InitString_001956C0 (001956C0)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_001956C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001956C0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001956C4 push eax
    CallAt(c, 0x0011DB20, 0x001956CA);  // 001956C5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001956CA add esp, 0x04
    if (c.eax == 0) {  // 001956CF jnz 0x001956D6
        c.eax = 0x922E94u;  // 001956D1 mov eax, 0x922E94
    }
    Push(c, 0x6CFAD87Au);  // 001956D6 push 0x6CFAD87A
    c.ecx = c.eax;  // 001956DB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001956E2);  // 001956DD call 0x00458DA0
    return Ret(c);  // 001956E2 ret
}

// ScrField_IsStringSet_001956F0 (001956F0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_001956F0(X86Context& c) {
    Push(c, c.ecx);  // 001956F0 push ecx
    Push(c, c.esi);  // 001956F1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001956F2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001956F6 push esi
    CallAt(c, R32(0x922214u), 0x001956FD);  // 001956F7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001956FD add esp, 0x04
    if (c.eax != 0) {  // 00195702 jz 0x00195711
        Push(c, c.esi);  // 00195704 push esi
        CallAt(c, 0x0011DB20, 0x0019570A);  // 00195705 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019570A add esp, 0x04
        if (c.eax != 0) goto loc_0019571B;  // 0019570F jnz 0x0019571B
    }
    c.eax = R32(c.esp + 0xCu);  // 00195711 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00195715 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195718 pop esi
    c.ecx = Pop(c);  // 00195719 pop ecx
    return Ret(c);  // 0019571A ret
loc_0019571B:
    Push(c, 0x6CFAD87Au);  // 0019571B push 0x6CFAD87A
    c.ecx = c.esp + 0x8u;  // 00195720 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00195724 push ecx
    c.ecx = c.eax;  // 00195725 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019572C);  // 00195727 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019572C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019572E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00195734 setnz dl
    c.ecx = c.esp + 0x4u;  // 00195737 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019573B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00195742);  // 0019573D call 0x0011D640
    c.eax = c.esi;  // 00195742 mov eax, esi
    c.esi = Pop(c);  // 00195744 pop esi
    c.ecx = Pop(c);  // 00195745 pop ecx
    return Ret(c);  // 00195746 ret
}

// ScrField_InitString_00195750 (00195750)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00195750(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195750 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00195754 push eax
    CallAt(c, 0x0011DB20, 0x0019575A);  // 00195755 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019575A add esp, 0x04
    if (c.eax == 0) {  // 0019575F jnz 0x00195766
        c.eax = 0x922E94u;  // 00195761 mov eax, 0x922E94
    }
    Push(c, 0x9F19950Cu);  // 00195766 push 0x9F19950C
    c.ecx = c.eax;  // 0019576B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00195772);  // 0019576D call 0x00458DA0
    return Ret(c);  // 00195772 ret
}

// ScrField_IsStringSet_00195780 (00195780)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00195780(X86Context& c) {
    Push(c, c.ecx);  // 00195780 push ecx
    Push(c, c.esi);  // 00195781 push esi
    c.esi = R32(c.esp + 0x10u);  // 00195782 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00195786 push esi
    CallAt(c, R32(0x922214u), 0x0019578D);  // 00195787 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019578D add esp, 0x04
    if (c.eax != 0) {  // 00195792 jz 0x001957A1
        Push(c, c.esi);  // 00195794 push esi
        CallAt(c, 0x0011DB20, 0x0019579A);  // 00195795 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019579A add esp, 0x04
        if (c.eax != 0) goto loc_001957AB;  // 0019579F jnz 0x001957AB
    }
    c.eax = R32(c.esp + 0xCu);  // 001957A1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001957A5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001957A8 pop esi
    c.ecx = Pop(c);  // 001957A9 pop ecx
    return Ret(c);  // 001957AA ret
loc_001957AB:
    Push(c, 0x9F19950Cu);  // 001957AB push 0x9F19950C
    c.ecx = c.esp + 0x8u;  // 001957B0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001957B4 push ecx
    c.ecx = c.eax;  // 001957B5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001957BC);  // 001957B7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001957BC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001957BE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001957C4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001957C7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001957CB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x001957D2);  // 001957CD call 0x0011D640
    c.eax = c.esi;  // 001957D2 mov eax, esi
    c.esi = Pop(c);  // 001957D4 pop esi
    c.ecx = Pop(c);  // 001957D5 pop ecx
    return Ret(c);  // 001957D6 ret
}

// ScrField_InitInt_001957E0 (001957E0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001957E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001957E0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001957E4 push esi
    Push(c, c.eax);  // 001957E5 push eax
    CallAt(c, 0x0011DB20, 0x001957EB);  // 001957E6 call 0x0011DB20
    c.esi = c.eax;  // 001957EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001957ED add esp, 0x04
    if (c.esi == 0) {  // 001957F2 jnz 0x001957F9
        c.esi = 0x922E94u;  // 001957F4 mov esi, 0x922E94
    }
    Push(c, 0xC786FA48u);  // 001957F9 push 0xC786FA48
    c.ecx = c.esi;  // 001957FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195805);  // 00195800 call 0x0011DB70
    if (c.eax == 0) {  // 00195807 jnz 0x0019581B
        c.eax = R32(0x922EC0u);  // 00195809 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019580E push eax
        Push(c, 0xC786FA48u);  // 0019580F push 0xC786FA48
        c.ecx = c.esi;  // 00195814 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019581B);  // 00195816 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019581B pop esi
    return Ret(c);  // 0019581C ret
}

// ScrField_IsIntSet_00195820 (00195820)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00195820(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00195820 push esi
    c.esi = R32(c.esp + 0xCu);  // 00195821 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00195825 push esi
    CallAt(c, R32(0x922214u), 0x0019582C);  // 00195826 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019582C add esp, 0x04
    if (c.eax != 0) {  // 00195831 jz 0x00195840
        Push(c, c.esi);  // 00195833 push esi
        CallAt(c, 0x0011DB20, 0x00195839);  // 00195834 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00195839 add esp, 0x04
        if (c.eax != 0) goto loc_00195849;  // 0019583E jnz 0x00195849
    }
    c.eax = R32(c.esp + 0x8u);  // 00195840 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00195844 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195847 pop esi
    return Ret(c);  // 00195848 ret
loc_00195849:
    Push(c, 0xC786FA48u);  // 00195849 push 0xC786FA48
    c.ecx = c.eax;  // 0019584E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195855);  // 00195850 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00195857 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019585D jz 0x0019586E
        c.eax = R32(c.eax);  // 0019585F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00195863 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195867 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019586A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019586C pop esi
        return Ret(c);  // 0019586D ret
    }
    c.eax = c.ecx;  // 0019586E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00195872 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195876 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195879 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019587B pop esi
    return Ret(c);  // 0019587C ret
}

// ScrField_InitString_00195880 (00195880)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00195880(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195880 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00195884 push eax
    CallAt(c, 0x0011DB20, 0x0019588A);  // 00195885 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019588A add esp, 0x04
    if (c.eax == 0) {  // 0019588F jnz 0x00195896
        c.eax = 0x922E94u;  // 00195891 mov eax, 0x922E94
    }
    Push(c, 0xEC05B8E0u);  // 00195896 push 0xEC05B8E0
    c.ecx = c.eax;  // 0019589B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001958A2);  // 0019589D call 0x00458DA0
    return Ret(c);  // 001958A2 ret
}

// ScrField_IsStringSet_001958B0 (001958B0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_001958B0(X86Context& c) {
    Push(c, c.ecx);  // 001958B0 push ecx
    Push(c, c.esi);  // 001958B1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001958B2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001958B6 push esi
    CallAt(c, R32(0x922214u), 0x001958BD);  // 001958B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001958BD add esp, 0x04
    if (c.eax != 0) {  // 001958C2 jz 0x001958D1
        Push(c, c.esi);  // 001958C4 push esi
        CallAt(c, 0x0011DB20, 0x001958CA);  // 001958C5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001958CA add esp, 0x04
        if (c.eax != 0) goto loc_001958DB;  // 001958CF jnz 0x001958DB
    }
    c.eax = R32(c.esp + 0xCu);  // 001958D1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001958D5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001958D8 pop esi
    c.ecx = Pop(c);  // 001958D9 pop ecx
    return Ret(c);  // 001958DA ret
loc_001958DB:
    Push(c, 0xEC05B8E0u);  // 001958DB push 0xEC05B8E0
    c.ecx = c.esp + 0x8u;  // 001958E0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001958E4 push ecx
    c.ecx = c.eax;  // 001958E5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001958EC);  // 001958E7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001958EC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001958EE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001958F4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001958F7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001958FB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00195902);  // 001958FD call 0x0011D640
    c.eax = c.esi;  // 00195902 mov eax, esi
    c.esi = Pop(c);  // 00195904 pop esi
    c.ecx = Pop(c);  // 00195905 pop ecx
    return Ret(c);  // 00195906 ret
}

// ScrField_InitString_00195910 (00195910)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00195910(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195910 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00195914 push eax
    CallAt(c, 0x0011DB20, 0x0019591A);  // 00195915 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019591A add esp, 0x04
    if (c.eax == 0) {  // 0019591F jnz 0x00195926
        c.eax = 0x922E94u;  // 00195921 mov eax, 0x922E94
    }
    Push(c, 0xC25F482Cu);  // 00195926 push 0xC25F482C
    c.ecx = c.eax;  // 0019592B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00195932);  // 0019592D call 0x00458DA0
    return Ret(c);  // 00195932 ret
}

// ScrField_IsStringSet_00195940 (00195940)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00195940(X86Context& c) {
    Push(c, c.ecx);  // 00195940 push ecx
    Push(c, c.esi);  // 00195941 push esi
    c.esi = R32(c.esp + 0x10u);  // 00195942 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00195946 push esi
    CallAt(c, R32(0x922214u), 0x0019594D);  // 00195947 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019594D add esp, 0x04
    if (c.eax != 0) {  // 00195952 jz 0x00195961
        Push(c, c.esi);  // 00195954 push esi
        CallAt(c, 0x0011DB20, 0x0019595A);  // 00195955 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019595A add esp, 0x04
        if (c.eax != 0) goto loc_0019596B;  // 0019595F jnz 0x0019596B
    }
    c.eax = R32(c.esp + 0xCu);  // 00195961 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00195965 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195968 pop esi
    c.ecx = Pop(c);  // 00195969 pop ecx
    return Ret(c);  // 0019596A ret
loc_0019596B:
    Push(c, 0xC25F482Cu);  // 0019596B push 0xC25F482C
    c.ecx = c.esp + 0x8u;  // 00195970 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00195974 push ecx
    c.ecx = c.eax;  // 00195975 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019597C);  // 00195977 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019597C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019597E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00195984 setnz dl
    c.ecx = c.esp + 0x4u;  // 00195987 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019598B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00195992);  // 0019598D call 0x0011D640
    c.eax = c.esi;  // 00195992 mov eax, esi
    c.esi = Pop(c);  // 00195994 pop esi
    c.ecx = Pop(c);  // 00195995 pop ecx
    return Ret(c);  // 00195996 ret
}

// ScrField_InitInt_001959A0 (001959A0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001959A0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001959A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001959A4 push esi
    Push(c, c.eax);  // 001959A5 push eax
    CallAt(c, 0x0011DB20, 0x001959AB);  // 001959A6 call 0x0011DB20
    c.esi = c.eax;  // 001959AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001959AD add esp, 0x04
    if (c.esi == 0) {  // 001959B2 jnz 0x001959B9
        c.esi = 0x922E94u;  // 001959B4 mov esi, 0x922E94
    }
    Push(c, 0x8CB5047Au);  // 001959B9 push 0x8CB5047A
    c.ecx = c.esi;  // 001959BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001959C5);  // 001959C0 call 0x0011DB70
    if (c.eax == 0) {  // 001959C7 jnz 0x001959DB
        c.eax = R32(0x922EB4u);  // 001959C9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001959CE push eax
        Push(c, 0x8CB5047Au);  // 001959CF push 0x8CB5047A
        c.ecx = c.esi;  // 001959D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001959DB);  // 001959D6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001959DB pop esi
    return Ret(c);  // 001959DC ret
}

// ScrField_IsIntSet_001959E0 (001959E0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001959E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001959E0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001959E1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001959E5 push esi
    CallAt(c, R32(0x922214u), 0x001959EC);  // 001959E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001959EC add esp, 0x04
    if (c.eax != 0) {  // 001959F1 jz 0x00195A00
        Push(c, c.esi);  // 001959F3 push esi
        CallAt(c, 0x0011DB20, 0x001959F9);  // 001959F4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001959F9 add esp, 0x04
        if (c.eax != 0) goto loc_00195A09;  // 001959FE jnz 0x00195A09
    }
    c.eax = R32(c.esp + 0x8u);  // 00195A00 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00195A04 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195A07 pop esi
    return Ret(c);  // 00195A08 ret
loc_00195A09:
    Push(c, 0x8CB5047Au);  // 00195A09 push 0x8CB5047A
    c.ecx = c.eax;  // 00195A0E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195A15);  // 00195A10 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00195A17 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 00195A1D jz 0x00195A2E
        c.eax = R32(c.eax);  // 00195A1F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00195A23 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195A27 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195A2A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00195A2C pop esi
        return Ret(c);  // 00195A2D ret
    }
    c.eax = c.ecx;  // 00195A2E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00195A32 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195A36 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195A39 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00195A3B pop esi
    return Ret(c);  // 00195A3C ret
}

// ScrField_InitInt_00195A40 (00195A40)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00195A40(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195A40 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00195A44 push esi
    Push(c, c.eax);  // 00195A45 push eax
    CallAt(c, 0x0011DB20, 0x00195A4B);  // 00195A46 call 0x0011DB20
    c.esi = c.eax;  // 00195A4B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00195A4D add esp, 0x04
    if (c.esi == 0) {  // 00195A52 jnz 0x00195A59
        c.esi = 0x922E94u;  // 00195A54 mov esi, 0x922E94
    }
    Push(c, 0xF865995u);  // 00195A59 push 0xF865995
    c.ecx = c.esi;  // 00195A5E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195A65);  // 00195A60 call 0x0011DB70
    if (c.eax == 0) {  // 00195A67 jnz 0x00195A7B
        c.eax = R32(0x922EC0u);  // 00195A69 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00195A6E push eax
        Push(c, 0xF865995u);  // 00195A6F push 0xF865995
        c.ecx = c.esi;  // 00195A74 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00195A7B);  // 00195A76 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00195A7B pop esi
    return Ret(c);  // 00195A7C ret
}

// ScrField_IsIntSet_00195A80 (00195A80)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00195A80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00195A80 push esi
    c.esi = R32(c.esp + 0xCu);  // 00195A81 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00195A85 push esi
    CallAt(c, R32(0x922214u), 0x00195A8C);  // 00195A86 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00195A8C add esp, 0x04
    if (c.eax != 0) {  // 00195A91 jz 0x00195AA0
        Push(c, c.esi);  // 00195A93 push esi
        CallAt(c, 0x0011DB20, 0x00195A99);  // 00195A94 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00195A99 add esp, 0x04
        if (c.eax != 0) goto loc_00195AA9;  // 00195A9E jnz 0x00195AA9
    }
    c.eax = R32(c.esp + 0x8u);  // 00195AA0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00195AA4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195AA7 pop esi
    return Ret(c);  // 00195AA8 ret
loc_00195AA9:
    Push(c, 0xF865995u);  // 00195AA9 push 0xF865995
    c.ecx = c.eax;  // 00195AAE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195AB5);  // 00195AB0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00195AB7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00195ABD jz 0x00195ACE
        c.eax = R32(c.eax);  // 00195ABF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00195AC3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195AC7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195ACA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00195ACC pop esi
        return Ret(c);  // 00195ACD ret
    }
    c.eax = c.ecx;  // 00195ACE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00195AD2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195AD6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195AD9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00195ADB pop esi
    return Ret(c);  // 00195ADC ret
}

// ScrField_InitInt_00195AE0 (00195AE0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00195AE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195AE0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00195AE4 push esi
    Push(c, c.eax);  // 00195AE5 push eax
    CallAt(c, 0x0011DB20, 0x00195AEB);  // 00195AE6 call 0x0011DB20
    c.esi = c.eax;  // 00195AEB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00195AED add esp, 0x04
    if (c.esi == 0) {  // 00195AF2 jnz 0x00195AF9
        c.esi = 0x922E94u;  // 00195AF4 mov esi, 0x922E94
    }
    Push(c, 0xBC3EFC4u);  // 00195AF9 push 0xBC3EFC4
    c.ecx = c.esi;  // 00195AFE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195B05);  // 00195B00 call 0x0011DB70
    if (c.eax == 0) {  // 00195B07 jnz 0x00195B1B
        c.eax = R32(0x922EC0u);  // 00195B09 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00195B0E push eax
        Push(c, 0xBC3EFC4u);  // 00195B0F push 0xBC3EFC4
        c.ecx = c.esi;  // 00195B14 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00195B1B);  // 00195B16 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00195B1B pop esi
    return Ret(c);  // 00195B1C ret
}

// ScrField_IsIntSet_00195B20 (00195B20)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00195B20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00195B20 push esi
    c.esi = R32(c.esp + 0xCu);  // 00195B21 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00195B25 push esi
    CallAt(c, R32(0x922214u), 0x00195B2C);  // 00195B26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00195B2C add esp, 0x04
    if (c.eax != 0) {  // 00195B31 jz 0x00195B40
        Push(c, c.esi);  // 00195B33 push esi
        CallAt(c, 0x0011DB20, 0x00195B39);  // 00195B34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00195B39 add esp, 0x04
        if (c.eax != 0) goto loc_00195B49;  // 00195B3E jnz 0x00195B49
    }
    c.eax = R32(c.esp + 0x8u);  // 00195B40 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00195B44 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195B47 pop esi
    return Ret(c);  // 00195B48 ret
loc_00195B49:
    Push(c, 0xBC3EFC4u);  // 00195B49 push 0xBC3EFC4
    c.ecx = c.eax;  // 00195B4E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195B55);  // 00195B50 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00195B57 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00195B5D jz 0x00195B6E
        c.eax = R32(c.eax);  // 00195B5F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00195B63 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195B67 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195B6A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00195B6C pop esi
        return Ret(c);  // 00195B6D ret
    }
    c.eax = c.ecx;  // 00195B6E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00195B72 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195B76 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195B79 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00195B7B pop esi
    return Ret(c);  // 00195B7C ret
}

// ScrField_InitFloat_00195B80 (00195B80)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00195B80(X86Context& c) {
    Push(c, c.ecx);  // 00195B80 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00195B81 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00195B85 push esi
    Push(c, c.eax);  // 00195B86 push eax
    CallAt(c, 0x0011DB20, 0x00195B8C);  // 00195B87 call 0x0011DB20
    c.esi = c.eax;  // 00195B8C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00195B8E add esp, 0x04
    if (c.esi == 0) {  // 00195B93 jnz 0x00195B9A
        c.esi = 0x922E94u;  // 00195B95 mov esi, 0x922E94
    }
    Push(c, 0xCE8A66F4u);  // 00195B9A push 0xCE8A66F4
    c.ecx = c.esi;  // 00195B9F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195BA6);  // 00195BA1 call 0x0011DB70
    if (c.eax == 0) {  // 00195BA8 jnz 0x00195BC9
        LoadSS(c, 0, R32(0x922EACu));  // 00195BAA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00195BB2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00195BB8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00195BBC push ecx
        Push(c, 0xCE8A66F4u);  // 00195BBD push 0xCE8A66F4
        c.ecx = c.esi;  // 00195BC2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00195BC9);  // 00195BC4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00195BC9 pop esi
    c.ecx = Pop(c);  // 00195BCA pop ecx
    return Ret(c);  // 00195BCB ret
}

// ScrField_IsFloatSet_00195BD0 (00195BD0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00195BD0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00195BD0 push ecx
    Push(c, c.esi);  // 00195BD1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00195BD2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00195BD6 push esi
    CallAt(c, R32(0x922214u), 0x00195BDD);  // 00195BD7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00195BDD add esp, 0x04
    if (c.eax != 0) {  // 00195BE2 jz 0x00195BF1
        Push(c, c.esi);  // 00195BE4 push esi
        CallAt(c, 0x0011DB20, 0x00195BEA);  // 00195BE5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00195BEA add esp, 0x04
        if (c.eax != 0) goto loc_00195BFB;  // 00195BEF jnz 0x00195BFB
    }
    c.eax = R32(c.esp + 0xCu);  // 00195BF1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00195BF5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195BF8 pop esi
    c.ecx = Pop(c);  // 00195BF9 pop ecx
    return Ret(c);  // 00195BFA ret
loc_00195BFB:
    Push(c, 0xCE8A66F4u);  // 00195BFB push 0xCE8A66F4
    c.ecx = c.eax;  // 00195C00 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195C07);  // 00195C02 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00195C09 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00195C11 jz 0x00195C17
        c.eax = R32(c.eax);  // 00195C13 mov eax, [eax]
        goto loc_00195C21;  // 00195C15 jmp 0x00195C21
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00195C17 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 00195C1D mov eax, [esp+0x04]
loc_00195C21:
    W32(c.esp + 0x4u, c.eax);  // 00195C21 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00195C25 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00195C2E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00195C32 jnp 0x00195C47
        c.eax = 0x1u;  // 00195C34 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 00195C3B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00195C3F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195C42 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00195C44 pop esi
        c.ecx = Pop(c);  // 00195C45 pop ecx
        return Ret(c);  // 00195C46 ret
    }
    c.eax = 0u;  // 00195C47 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 00195C4B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00195C4F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195C52 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00195C54 pop esi
    c.ecx = Pop(c);  // 00195C55 pop ecx
    return Ret(c);  // 00195C56 ret
}

// ScrField_InitInt_00195C60 (00195C60)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00195C60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195C60 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00195C64 push esi
    Push(c, c.eax);  // 00195C65 push eax
    CallAt(c, 0x0011DB20, 0x00195C6B);  // 00195C66 call 0x0011DB20
    c.esi = c.eax;  // 00195C6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00195C6D add esp, 0x04
    if (c.esi == 0) {  // 00195C72 jnz 0x00195C79
        c.esi = 0x922E94u;  // 00195C74 mov esi, 0x922E94
    }
    Push(c, 0x7790B9A1u);  // 00195C79 push 0x7790B9A1
    c.ecx = c.esi;  // 00195C7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195C85);  // 00195C80 call 0x0011DB70
    if (c.eax == 0) {  // 00195C87 jnz 0x00195C9B
        c.eax = R32(0x922EC0u);  // 00195C89 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00195C8E push eax
        Push(c, 0x7790B9A1u);  // 00195C8F push 0x7790B9A1
        c.ecx = c.esi;  // 00195C94 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00195C9B);  // 00195C96 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00195C9B pop esi
    return Ret(c);  // 00195C9C ret
}

// ScrField_IsIntSet_00195CA0 (00195CA0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00195CA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00195CA0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00195CA1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00195CA5 push esi
    CallAt(c, R32(0x922214u), 0x00195CAC);  // 00195CA6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00195CAC add esp, 0x04
    if (c.eax != 0) {  // 00195CB1 jz 0x00195CC0
        Push(c, c.esi);  // 00195CB3 push esi
        CallAt(c, 0x0011DB20, 0x00195CB9);  // 00195CB4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00195CB9 add esp, 0x04
        if (c.eax != 0) goto loc_00195CC9;  // 00195CBE jnz 0x00195CC9
    }
    c.eax = R32(c.esp + 0x8u);  // 00195CC0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00195CC4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195CC7 pop esi
    return Ret(c);  // 00195CC8 ret
loc_00195CC9:
    Push(c, 0x7790B9A1u);  // 00195CC9 push 0x7790B9A1
    c.ecx = c.eax;  // 00195CCE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195CD5);  // 00195CD0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00195CD7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00195CDD jz 0x00195CEE
        c.eax = R32(c.eax);  // 00195CDF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00195CE3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195CE7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195CEA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00195CEC pop esi
        return Ret(c);  // 00195CED ret
    }
    c.eax = c.ecx;  // 00195CEE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00195CF2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195CF6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195CF9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00195CFB pop esi
    return Ret(c);  // 00195CFC ret
}

// ScrField_InitFloat_00195D00 (00195D00)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00195D00(X86Context& c) {
    Push(c, c.ecx);  // 00195D00 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00195D01 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00195D05 push esi
    Push(c, c.eax);  // 00195D06 push eax
    CallAt(c, 0x0011DB20, 0x00195D0C);  // 00195D07 call 0x0011DB20
    c.esi = c.eax;  // 00195D0C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00195D0E add esp, 0x04
    if (c.esi == 0) {  // 00195D13 jnz 0x00195D1A
        c.esi = 0x922E94u;  // 00195D15 mov esi, 0x922E94
    }
    Push(c, 0x93655872u);  // 00195D1A push 0x93655872
    c.ecx = c.esi;  // 00195D1F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195D26);  // 00195D21 call 0x0011DB70
    if (c.eax == 0) {  // 00195D28 jnz 0x00195D49
        LoadSS(c, 0, R32(0x922EACu));  // 00195D2A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00195D32 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00195D38 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00195D3C push ecx
        Push(c, 0x93655872u);  // 00195D3D push 0x93655872
        c.ecx = c.esi;  // 00195D42 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00195D49);  // 00195D44 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00195D49 pop esi
    c.ecx = Pop(c);  // 00195D4A pop ecx
    return Ret(c);  // 00195D4B ret
}

// ScrField_IsFloatSet_00195D50 (00195D50)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00195D50(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00195D50 push ecx
    Push(c, c.esi);  // 00195D51 push esi
    c.esi = R32(c.esp + 0x10u);  // 00195D52 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00195D56 push esi
    CallAt(c, R32(0x922214u), 0x00195D5D);  // 00195D57 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00195D5D add esp, 0x04
    if (c.eax != 0) {  // 00195D62 jz 0x00195D71
        Push(c, c.esi);  // 00195D64 push esi
        CallAt(c, 0x0011DB20, 0x00195D6A);  // 00195D65 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00195D6A add esp, 0x04
        if (c.eax != 0) goto loc_00195D7B;  // 00195D6F jnz 0x00195D7B
    }
    c.eax = R32(c.esp + 0xCu);  // 00195D71 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00195D75 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195D78 pop esi
    c.ecx = Pop(c);  // 00195D79 pop ecx
    return Ret(c);  // 00195D7A ret
loc_00195D7B:
    Push(c, 0x93655872u);  // 00195D7B push 0x93655872
    c.ecx = c.eax;  // 00195D80 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195D87);  // 00195D82 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00195D89 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00195D91 jz 0x00195D97
        c.eax = R32(c.eax);  // 00195D93 mov eax, [eax]
        goto loc_00195DA1;  // 00195D95 jmp 0x00195DA1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00195D97 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 00195D9D mov eax, [esp+0x04]
loc_00195DA1:
    W32(c.esp + 0x4u, c.eax);  // 00195DA1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00195DA5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00195DAE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00195DB2 jnp 0x00195DC7
        c.eax = 0x1u;  // 00195DB4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 00195DBB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00195DBF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195DC2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00195DC4 pop esi
        c.ecx = Pop(c);  // 00195DC5 pop ecx
        return Ret(c);  // 00195DC6 ret
    }
    c.eax = 0u;  // 00195DC7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 00195DCB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00195DCF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195DD2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00195DD4 pop esi
    c.ecx = Pop(c);  // 00195DD5 pop ecx
    return Ret(c);  // 00195DD6 ret
}

// ScrField_InitString_00195DE0 (00195DE0)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00195DE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195DE0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00195DE4 push eax
    CallAt(c, 0x0011DB20, 0x00195DEA);  // 00195DE5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00195DEA add esp, 0x04
    if (c.eax == 0) {  // 00195DEF jnz 0x00195DF6
        c.eax = 0x922E94u;  // 00195DF1 mov eax, 0x922E94
    }
    Push(c, 0xEC2BCFDDu);  // 00195DF6 push 0xEC2BCFDD
    c.ecx = c.eax;  // 00195DFB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00195E02);  // 00195DFD call 0x00458DA0
    return Ret(c);  // 00195E02 ret
}

// ScrField_IsStringSet_00195E10 (00195E10)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00195E10(X86Context& c) {
    Push(c, c.ecx);  // 00195E10 push ecx
    Push(c, c.esi);  // 00195E11 push esi
    c.esi = R32(c.esp + 0x10u);  // 00195E12 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00195E16 push esi
    CallAt(c, R32(0x922214u), 0x00195E1D);  // 00195E17 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00195E1D add esp, 0x04
    if (c.eax != 0) {  // 00195E22 jz 0x00195E31
        Push(c, c.esi);  // 00195E24 push esi
        CallAt(c, 0x0011DB20, 0x00195E2A);  // 00195E25 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00195E2A add esp, 0x04
        if (c.eax != 0) goto loc_00195E3B;  // 00195E2F jnz 0x00195E3B
    }
    c.eax = R32(c.esp + 0xCu);  // 00195E31 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00195E35 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195E38 pop esi
    c.ecx = Pop(c);  // 00195E39 pop ecx
    return Ret(c);  // 00195E3A ret
loc_00195E3B:
    Push(c, 0xEC2BCFDDu);  // 00195E3B push 0xEC2BCFDD
    c.ecx = c.esp + 0x8u;  // 00195E40 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00195E44 push ecx
    c.ecx = c.eax;  // 00195E45 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x00195E4C);  // 00195E47 call 0x0052BD10
    c.ecx = R32(c.eax);  // 00195E4C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 00195E4E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00195E54 setnz dl
    c.ecx = c.esp + 0x4u;  // 00195E57 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00195E5B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00195E62);  // 00195E5D call 0x0011D640
    c.eax = c.esi;  // 00195E62 mov eax, esi
    c.esi = Pop(c);  // 00195E64 pop esi
    c.ecx = Pop(c);  // 00195E65 pop ecx
    return Ret(c);  // 00195E66 ret
}

// ScrField_InitInt_00195F20 (00195F20)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00195F20(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195F20 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00195F24 push esi
    Push(c, c.eax);  // 00195F25 push eax
    CallAt(c, 0x0011DB20, 0x00195F2B);  // 00195F26 call 0x0011DB20
    c.esi = c.eax;  // 00195F2B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00195F2D add esp, 0x04
    if (c.esi == 0) {  // 00195F32 jnz 0x00195F39
        c.esi = 0x922E94u;  // 00195F34 mov esi, 0x922E94
    }
    Push(c, 0x2F2D9764u);  // 00195F39 push 0x2F2D9764
    c.ecx = c.esi;  // 00195F3E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195F45);  // 00195F40 call 0x0011DB70
    if (c.eax == 0) {  // 00195F47 jnz 0x00195F5B
        c.eax = R32(0x922EC0u);  // 00195F49 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00195F4E push eax
        Push(c, 0x2F2D9764u);  // 00195F4F push 0x2F2D9764
        c.ecx = c.esi;  // 00195F54 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00195F5B);  // 00195F56 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00195F5B pop esi
    return Ret(c);  // 00195F5C ret
}

// ScrField_IsIntSet_00195F60 (00195F60)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00195F60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00195F60 push esi
    c.esi = R32(c.esp + 0xCu);  // 00195F61 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00195F65 push esi
    CallAt(c, R32(0x922214u), 0x00195F6C);  // 00195F66 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00195F6C add esp, 0x04
    if (c.eax != 0) {  // 00195F71 jz 0x00195F80
        Push(c, c.esi);  // 00195F73 push esi
        CallAt(c, 0x0011DB20, 0x00195F79);  // 00195F74 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00195F79 add esp, 0x04
        if (c.eax != 0) goto loc_00195F89;  // 00195F7E jnz 0x00195F89
    }
    c.eax = R32(c.esp + 0x8u);  // 00195F80 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00195F84 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195F87 pop esi
    return Ret(c);  // 00195F88 ret
loc_00195F89:
    Push(c, 0x2F2D9764u);  // 00195F89 push 0x2F2D9764
    c.ecx = c.eax;  // 00195F8E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195F95);  // 00195F90 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00195F97 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00195F9D jz 0x00195FAE
        c.eax = R32(c.eax);  // 00195F9F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00195FA3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195FA7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195FAA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00195FAC pop esi
        return Ret(c);  // 00195FAD ret
    }
    c.eax = c.ecx;  // 00195FAE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00195FB2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195FB6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195FB9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00195FBB pop esi
    return Ret(c);  // 00195FBC ret
}

// ScrField_InitInt_00195FC0 (00195FC0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00195FC0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195FC0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00195FC4 push esi
    Push(c, c.eax);  // 00195FC5 push eax
    CallAt(c, 0x0011DB20, 0x00195FCB);  // 00195FC6 call 0x0011DB20
    c.esi = c.eax;  // 00195FCB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00195FCD add esp, 0x04
    if (c.esi == 0) {  // 00195FD2 jnz 0x00195FD9
        c.esi = 0x922E94u;  // 00195FD4 mov esi, 0x922E94
    }
    Push(c, 0xFA79D674u);  // 00195FD9 push 0xFA79D674
    c.ecx = c.esi;  // 00195FDE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195FE5);  // 00195FE0 call 0x0011DB70
    if (c.eax == 0) {  // 00195FE7 jnz 0x00195FFB
        c.eax = R32(0x922EB4u);  // 00195FE9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00195FEE push eax
        Push(c, 0xFA79D674u);  // 00195FEF push 0xFA79D674
        c.ecx = c.esi;  // 00195FF4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00195FFB);  // 00195FF6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00195FFB pop esi
    return Ret(c);  // 00195FFC ret
}

// ScrField_IsIntSet_00196000 (00196000)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00196000(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00196000 push esi
    c.esi = R32(c.esp + 0xCu);  // 00196001 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00196005 push esi
    CallAt(c, R32(0x922214u), 0x0019600C);  // 00196006 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019600C add esp, 0x04
    if (c.eax != 0) {  // 00196011 jz 0x00196020
        Push(c, c.esi);  // 00196013 push esi
        CallAt(c, 0x0011DB20, 0x00196019);  // 00196014 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00196019 add esp, 0x04
        if (c.eax != 0) goto loc_00196029;  // 0019601E jnz 0x00196029
    }
    c.eax = R32(c.esp + 0x8u);  // 00196020 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00196024 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196027 pop esi
    return Ret(c);  // 00196028 ret
loc_00196029:
    Push(c, 0xFA79D674u);  // 00196029 push 0xFA79D674
    c.ecx = c.eax;  // 0019602E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196035);  // 00196030 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00196037 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0019603D jz 0x0019604E
        c.eax = R32(c.eax);  // 0019603F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00196043 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196047 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019604A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019604C pop esi
        return Ret(c);  // 0019604D ret
    }
    c.eax = c.ecx;  // 0019604E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00196052 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196056 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196059 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019605B pop esi
    return Ret(c);  // 0019605C ret
}

// ScrField_InitInt_00196060 (00196060)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00196060(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00196060 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00196064 push esi
    Push(c, c.eax);  // 00196065 push eax
    CallAt(c, 0x0011DB20, 0x0019606B);  // 00196066 call 0x0011DB20
    c.esi = c.eax;  // 0019606B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019606D add esp, 0x04
    if (c.esi == 0) {  // 00196072 jnz 0x00196079
        c.esi = 0x922E94u;  // 00196074 mov esi, 0x922E94
    }
    Push(c, 0x1DE0C645u);  // 00196079 push 0x1DE0C645
    c.ecx = c.esi;  // 0019607E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196085);  // 00196080 call 0x0011DB70
    if (c.eax == 0) {  // 00196087 jnz 0x0019609B
        c.eax = R32(0x922EB4u);  // 00196089 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019608E push eax
        Push(c, 0x1DE0C645u);  // 0019608F push 0x1DE0C645
        c.ecx = c.esi;  // 00196094 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019609B);  // 00196096 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019609B pop esi
    return Ret(c);  // 0019609C ret
}

// ScrField_IsIntSet_001960A0 (001960A0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001960A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001960A0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001960A1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001960A5 push esi
    CallAt(c, R32(0x922214u), 0x001960AC);  // 001960A6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001960AC add esp, 0x04
    if (c.eax != 0) {  // 001960B1 jz 0x001960C0
        Push(c, c.esi);  // 001960B3 push esi
        CallAt(c, 0x0011DB20, 0x001960B9);  // 001960B4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001960B9 add esp, 0x04
        if (c.eax != 0) goto loc_001960C9;  // 001960BE jnz 0x001960C9
    }
    c.eax = R32(c.esp + 0x8u);  // 001960C0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001960C4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001960C7 pop esi
    return Ret(c);  // 001960C8 ret
loc_001960C9:
    Push(c, 0x1DE0C645u);  // 001960C9 push 0x1DE0C645
    c.ecx = c.eax;  // 001960CE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001960D5);  // 001960D0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 001960D7 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 001960DD jz 0x001960EE
        c.eax = R32(c.eax);  // 001960DF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001960E3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001960E7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001960EA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001960EC pop esi
        return Ret(c);  // 001960ED ret
    }
    c.eax = c.ecx;  // 001960EE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001960F2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001960F6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001960F9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001960FB pop esi
    return Ret(c);  // 001960FC ret
}

// ScrField_InitInt_00196100 (00196100)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00196100(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00196100 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00196104 push esi
    Push(c, c.eax);  // 00196105 push eax
    CallAt(c, 0x0011DB20, 0x0019610B);  // 00196106 call 0x0011DB20
    c.esi = c.eax;  // 0019610B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019610D add esp, 0x04
    if (c.esi == 0) {  // 00196112 jnz 0x00196119
        c.esi = 0x922E94u;  // 00196114 mov esi, 0x922E94
    }
    Push(c, 0x80CAB64Fu);  // 00196119 push 0x80CAB64F
    c.ecx = c.esi;  // 0019611E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196125);  // 00196120 call 0x0011DB70
    if (c.eax == 0) {  // 00196127 jnz 0x0019613B
        c.eax = R32(0x922EC0u);  // 00196129 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019612E push eax
        Push(c, 0x80CAB64Fu);  // 0019612F push 0x80CAB64F
        c.ecx = c.esi;  // 00196134 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019613B);  // 00196136 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019613B pop esi
    return Ret(c);  // 0019613C ret
}

// ScrField_IsIntSet_00196140 (00196140)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00196140(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00196140 push esi
    c.esi = R32(c.esp + 0xCu);  // 00196141 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00196145 push esi
    CallAt(c, R32(0x922214u), 0x0019614C);  // 00196146 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019614C add esp, 0x04
    if (c.eax != 0) {  // 00196151 jz 0x00196160
        Push(c, c.esi);  // 00196153 push esi
        CallAt(c, 0x0011DB20, 0x00196159);  // 00196154 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00196159 add esp, 0x04
        if (c.eax != 0) goto loc_00196169;  // 0019615E jnz 0x00196169
    }
    c.eax = R32(c.esp + 0x8u);  // 00196160 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00196164 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196167 pop esi
    return Ret(c);  // 00196168 ret
loc_00196169:
    Push(c, 0x80CAB64Fu);  // 00196169 push 0x80CAB64F
    c.ecx = c.eax;  // 0019616E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196175);  // 00196170 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00196177 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019617D jz 0x0019618E
        c.eax = R32(c.eax);  // 0019617F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00196183 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196187 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019618A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019618C pop esi
        return Ret(c);  // 0019618D ret
    }
    c.eax = c.ecx;  // 0019618E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00196192 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196196 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196199 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019619B pop esi
    return Ret(c);  // 0019619C ret
}

// ScrField_InitInt_001961A0 (001961A0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001961A0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001961A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001961A4 push esi
    Push(c, c.eax);  // 001961A5 push eax
    CallAt(c, 0x0011DB20, 0x001961AB);  // 001961A6 call 0x0011DB20
    c.esi = c.eax;  // 001961AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001961AD add esp, 0x04
    if (c.esi == 0) {  // 001961B2 jnz 0x001961B9
        c.esi = 0x922E94u;  // 001961B4 mov esi, 0x922E94
    }
    Push(c, 0xB66101F1u);  // 001961B9 push 0xB66101F1
    c.ecx = c.esi;  // 001961BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001961C5);  // 001961C0 call 0x0011DB70
    if (c.eax == 0) {  // 001961C7 jnz 0x001961DB
        c.eax = R32(0x922EC0u);  // 001961C9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001961CE push eax
        Push(c, 0xB66101F1u);  // 001961CF push 0xB66101F1
        c.ecx = c.esi;  // 001961D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001961DB);  // 001961D6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001961DB pop esi
    return Ret(c);  // 001961DC ret
}

// ScrField_IsIntSet_001961E0 (001961E0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001961E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001961E0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001961E1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001961E5 push esi
    CallAt(c, R32(0x922214u), 0x001961EC);  // 001961E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001961EC add esp, 0x04
    if (c.eax != 0) {  // 001961F1 jz 0x00196200
        Push(c, c.esi);  // 001961F3 push esi
        CallAt(c, 0x0011DB20, 0x001961F9);  // 001961F4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001961F9 add esp, 0x04
        if (c.eax != 0) goto loc_00196209;  // 001961FE jnz 0x00196209
    }
    c.eax = R32(c.esp + 0x8u);  // 00196200 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00196204 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196207 pop esi
    return Ret(c);  // 00196208 ret
loc_00196209:
    Push(c, 0xB66101F1u);  // 00196209 push 0xB66101F1
    c.ecx = c.eax;  // 0019620E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196215);  // 00196210 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00196217 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019621D jz 0x0019622E
        c.eax = R32(c.eax);  // 0019621F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00196223 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196227 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019622A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019622C pop esi
        return Ret(c);  // 0019622D ret
    }
    c.eax = c.ecx;  // 0019622E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00196232 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196236 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196239 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019623B pop esi
    return Ret(c);  // 0019623C ret
}

// ScrField_InitFloat_00196240 (00196240)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00196240(X86Context& c) {
    Push(c, c.ecx);  // 00196240 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00196241 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00196245 push esi
    Push(c, c.eax);  // 00196246 push eax
    CallAt(c, 0x0011DB20, 0x0019624C);  // 00196247 call 0x0011DB20
    c.esi = c.eax;  // 0019624C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019624E add esp, 0x04
    if (c.esi == 0) {  // 00196253 jnz 0x0019625A
        c.esi = 0x922E94u;  // 00196255 mov esi, 0x922E94
    }
    Push(c, 0xA171373Fu);  // 0019625A push 0xA171373F
    c.ecx = c.esi;  // 0019625F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196266);  // 00196261 call 0x0011DB70
    if (c.eax == 0) {  // 00196268 jnz 0x00196289
        LoadSS(c, 0, R32(0x922EACu));  // 0019626A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00196272 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00196278 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0019627C push ecx
        Push(c, 0xA171373Fu);  // 0019627D push 0xA171373F
        c.ecx = c.esi;  // 00196282 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00196289);  // 00196284 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00196289 pop esi
    c.ecx = Pop(c);  // 0019628A pop ecx
    return Ret(c);  // 0019628B ret
}

// ScrField_IsFloatSet_00196290 (00196290)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00196290(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00196290 push ecx
    Push(c, c.esi);  // 00196291 push esi
    c.esi = R32(c.esp + 0x10u);  // 00196292 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00196296 push esi
    CallAt(c, R32(0x922214u), 0x0019629D);  // 00196297 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019629D add esp, 0x04
    if (c.eax != 0) {  // 001962A2 jz 0x001962B1
        Push(c, c.esi);  // 001962A4 push esi
        CallAt(c, 0x0011DB20, 0x001962AA);  // 001962A5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001962AA add esp, 0x04
        if (c.eax != 0) goto loc_001962BB;  // 001962AF jnz 0x001962BB
    }
    c.eax = R32(c.esp + 0xCu);  // 001962B1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001962B5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001962B8 pop esi
    c.ecx = Pop(c);  // 001962B9 pop ecx
    return Ret(c);  // 001962BA ret
loc_001962BB:
    Push(c, 0xA171373Fu);  // 001962BB push 0xA171373F
    c.ecx = c.eax;  // 001962C0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001962C7);  // 001962C2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 001962C9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 001962D1 jz 0x001962D7
        c.eax = R32(c.eax);  // 001962D3 mov eax, [eax]
        goto loc_001962E1;  // 001962D5 jmp 0x001962E1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001962D7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 001962DD mov eax, [esp+0x04]
loc_001962E1:
    W32(c.esp + 0x4u, c.eax);  // 001962E1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 001962E5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001962EE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001962F2 jnp 0x00196307
        c.eax = 0x1u;  // 001962F4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 001962FB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001962FF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196302 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00196304 pop esi
        c.ecx = Pop(c);  // 00196305 pop ecx
        return Ret(c);  // 00196306 ret
    }
    c.eax = 0u;  // 00196307 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0019630B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019630F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196312 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00196314 pop esi
    c.ecx = Pop(c);  // 00196315 pop ecx
    return Ret(c);  // 00196316 ret
}

// ScrField_InitInt_00196320 (00196320)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00196320(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00196320 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00196324 push esi
    Push(c, c.eax);  // 00196325 push eax
    CallAt(c, 0x0011DB20, 0x0019632B);  // 00196326 call 0x0011DB20
    c.esi = c.eax;  // 0019632B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019632D add esp, 0x04
    if (c.esi == 0) {  // 00196332 jnz 0x00196339
        c.esi = 0x922E94u;  // 00196334 mov esi, 0x922E94
    }
    Push(c, 0x7B1E85BAu);  // 00196339 push 0x7B1E85BA
    c.ecx = c.esi;  // 0019633E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196345);  // 00196340 call 0x0011DB70
    if (c.eax == 0) {  // 00196347 jnz 0x0019635B
        c.eax = R32(0x922EC0u);  // 00196349 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019634E push eax
        Push(c, 0x7B1E85BAu);  // 0019634F push 0x7B1E85BA
        c.ecx = c.esi;  // 00196354 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019635B);  // 00196356 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019635B pop esi
    return Ret(c);  // 0019635C ret
}

// ScrField_IsIntSet_00196360 (00196360)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00196360(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00196360 push esi
    c.esi = R32(c.esp + 0xCu);  // 00196361 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00196365 push esi
    CallAt(c, R32(0x922214u), 0x0019636C);  // 00196366 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019636C add esp, 0x04
    if (c.eax != 0) {  // 00196371 jz 0x00196380
        Push(c, c.esi);  // 00196373 push esi
        CallAt(c, 0x0011DB20, 0x00196379);  // 00196374 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00196379 add esp, 0x04
        if (c.eax != 0) goto loc_00196389;  // 0019637E jnz 0x00196389
    }
    c.eax = R32(c.esp + 0x8u);  // 00196380 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00196384 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196387 pop esi
    return Ret(c);  // 00196388 ret
loc_00196389:
    Push(c, 0x7B1E85BAu);  // 00196389 push 0x7B1E85BA
    c.ecx = c.eax;  // 0019638E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196395);  // 00196390 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00196397 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019639D jz 0x001963AE
        c.eax = R32(c.eax);  // 0019639F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001963A3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001963A7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001963AA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001963AC pop esi
        return Ret(c);  // 001963AD ret
    }
    c.eax = c.ecx;  // 001963AE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001963B2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001963B6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001963B9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001963BB pop esi
    return Ret(c);  // 001963BC ret
}

// ScrField_InitString_001963C0 (001963C0)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_001963C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001963C0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001963C4 push eax
    CallAt(c, 0x0011DB20, 0x001963CA);  // 001963C5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001963CA add esp, 0x04
    if (c.eax == 0) {  // 001963CF jnz 0x001963D6
        c.eax = 0x922E94u;  // 001963D1 mov eax, 0x922E94
    }
    Push(c, 0xA1763CC1u);  // 001963D6 push 0xA1763CC1
    c.ecx = c.eax;  // 001963DB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001963E2);  // 001963DD call 0x00458DA0
    return Ret(c);  // 001963E2 ret
}

// ScrField_IsStringSet_001963F0 (001963F0)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_001963F0(X86Context& c) {
    Push(c, c.ecx);  // 001963F0 push ecx
    Push(c, c.esi);  // 001963F1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001963F2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001963F6 push esi
    CallAt(c, R32(0x922214u), 0x001963FD);  // 001963F7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001963FD add esp, 0x04
    if (c.eax != 0) {  // 00196402 jz 0x00196411
        Push(c, c.esi);  // 00196404 push esi
        CallAt(c, 0x0011DB20, 0x0019640A);  // 00196405 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019640A add esp, 0x04
        if (c.eax != 0) goto loc_0019641B;  // 0019640F jnz 0x0019641B
    }
    c.eax = R32(c.esp + 0xCu);  // 00196411 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00196415 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196418 pop esi
    c.ecx = Pop(c);  // 00196419 pop ecx
    return Ret(c);  // 0019641A ret
loc_0019641B:
    Push(c, 0xA1763CC1u);  // 0019641B push 0xA1763CC1
    c.ecx = c.esp + 0x8u;  // 00196420 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00196424 push ecx
    c.ecx = c.eax;  // 00196425 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019642C);  // 00196427 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019642C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019642E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00196434 setnz dl
    c.ecx = c.esp + 0x4u;  // 00196437 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019643B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00196442);  // 0019643D call 0x0011D640
    c.eax = c.esi;  // 00196442 mov eax, esi
    c.esi = Pop(c);  // 00196444 pop esi
    c.ecx = Pop(c);  // 00196445 pop ecx
    return Ret(c);  // 00196446 ret
}

// ScrField_InitString_00196450 (00196450)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_00196450(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00196450 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00196454 push eax
    CallAt(c, 0x0011DB20, 0x0019645A);  // 00196455 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019645A add esp, 0x04
    if (c.eax == 0) {  // 0019645F jnz 0x00196466
        c.eax = 0x922E94u;  // 00196461 mov eax, 0x922E94
    }
    Push(c, 0x64D387A6u);  // 00196466 push 0x64D387A6
    c.ecx = c.eax;  // 0019646B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00196472);  // 0019646D call 0x00458DA0
    return Ret(c);  // 00196472 ret
}

// ScrField_IsStringSet_00196480 (00196480)
// ScrField_IsStringSet (out, ent): whether the string field is a non-empty string: the key table's string get
// (0x52bd10) into a script string in the stack slot of the pushed ecx, its rep tested, the string released; dl the
// answer
void ScrField_IsStringSet_00196480(X86Context& c) {
    Push(c, c.ecx);  // 00196480 push ecx
    Push(c, c.esi);  // 00196481 push esi
    c.esi = R32(c.esp + 0x10u);  // 00196482 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00196486 push esi
    CallAt(c, R32(0x922214u), 0x0019648D);  // 00196487 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019648D add esp, 0x04
    if (c.eax != 0) {  // 00196492 jz 0x001964A1
        Push(c, c.esi);  // 00196494 push esi
        CallAt(c, 0x0011DB20, 0x0019649A);  // 00196495 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019649A add esp, 0x04
        if (c.eax != 0) goto loc_001964AB;  // 0019649F jnz 0x001964AB
    }
    c.eax = R32(c.esp + 0xCu);  // 001964A1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001964A5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001964A8 pop esi
    c.ecx = Pop(c);  // 001964A9 pop ecx
    return Ret(c);  // 001964AA ret
loc_001964AB:
    Push(c, 0x64D387A6u);  // 001964AB push 0x64D387A6
    c.ecx = c.esp + 0x8u;  // 001964B0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001964B4 push ecx
    c.ecx = c.eax;  // 001964B5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001964BC);  // 001964B7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001964BC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001964BE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001964C4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001964C7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001964CB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x001964D2);  // 001964CD call 0x0011D640
    c.eax = c.esi;  // 001964D2 mov eax, esi
    c.esi = Pop(c);  // 001964D4 pop esi
    c.ecx = Pop(c);  // 001964D5 pop ecx
    return Ret(c);  // 001964D6 ret
}

// ScrField_InitInt_00196600 (00196600)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00196600(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00196600 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00196604 push esi
    Push(c, c.eax);  // 00196605 push eax
    CallAt(c, 0x0011DB20, 0x0019660B);  // 00196606 call 0x0011DB20
    c.esi = c.eax;  // 0019660B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019660D add esp, 0x04
    if (c.esi == 0) {  // 00196612 jnz 0x00196619
        c.esi = 0x922E94u;  // 00196614 mov esi, 0x922E94
    }
    Push(c, 0x747CDE6Cu);  // 00196619 push 0x747CDE6C
    c.ecx = c.esi;  // 0019661E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196625);  // 00196620 call 0x0011DB70
    if (c.eax == 0) {  // 00196627 jnz 0x0019663B
        c.eax = R32(0x922EC0u);  // 00196629 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019662E push eax
        Push(c, 0x747CDE6Cu);  // 0019662F push 0x747CDE6C
        c.ecx = c.esi;  // 00196634 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019663B);  // 00196636 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019663B pop esi
    return Ret(c);  // 0019663C ret
}

// ScrField_IsIntSet_00196640 (00196640)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00196640(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00196640 push esi
    c.esi = R32(c.esp + 0xCu);  // 00196641 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00196645 push esi
    CallAt(c, R32(0x922214u), 0x0019664C);  // 00196646 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019664C add esp, 0x04
    if (c.eax != 0) {  // 00196651 jz 0x00196660
        Push(c, c.esi);  // 00196653 push esi
        CallAt(c, 0x0011DB20, 0x00196659);  // 00196654 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00196659 add esp, 0x04
        if (c.eax != 0) goto loc_00196669;  // 0019665E jnz 0x00196669
    }
    c.eax = R32(c.esp + 0x8u);  // 00196660 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00196664 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196667 pop esi
    return Ret(c);  // 00196668 ret
loc_00196669:
    Push(c, 0x747CDE6Cu);  // 00196669 push 0x747CDE6C
    c.ecx = c.eax;  // 0019666E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196675);  // 00196670 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00196677 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019667D jz 0x0019668E
        c.eax = R32(c.eax);  // 0019667F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00196683 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196687 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019668A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019668C pop esi
        return Ret(c);  // 0019668D ret
    }
    c.eax = c.ecx;  // 0019668E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00196692 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196696 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196699 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019669B pop esi
    return Ret(c);  // 0019669C ret
}

// ScrField_InitInt_001966A0 (001966A0)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_001966A0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001966A0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001966A4 push esi
    Push(c, c.eax);  // 001966A5 push eax
    CallAt(c, 0x0011DB20, 0x001966AB);  // 001966A6 call 0x0011DB20
    c.esi = c.eax;  // 001966AB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001966AD add esp, 0x04
    if (c.esi == 0) {  // 001966B2 jnz 0x001966B9
        c.esi = 0x922E94u;  // 001966B4 mov esi, 0x922E94
    }
    Push(c, 0x4DE32B74u);  // 001966B9 push 0x4DE32B74
    c.ecx = c.esi;  // 001966BE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001966C5);  // 001966C0 call 0x0011DB70
    if (c.eax == 0) {  // 001966C7 jnz 0x001966DB
        c.eax = R32(0x922EB4u);  // 001966C9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001966CE push eax
        Push(c, 0x4DE32B74u);  // 001966CF push 0x4DE32B74
        c.ecx = c.esi;  // 001966D4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001966DB);  // 001966D6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001966DB pop esi
    return Ret(c);  // 001966DC ret
}

// ScrField_IsIntSet_001966E0 (001966E0)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_001966E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001966E0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001966E1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001966E5 push esi
    CallAt(c, R32(0x922214u), 0x001966EC);  // 001966E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001966EC add esp, 0x04
    if (c.eax != 0) {  // 001966F1 jz 0x00196700
        Push(c, c.esi);  // 001966F3 push esi
        CallAt(c, 0x0011DB20, 0x001966F9);  // 001966F4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001966F9 add esp, 0x04
        if (c.eax != 0) goto loc_00196709;  // 001966FE jnz 0x00196709
    }
    c.eax = R32(c.esp + 0x8u);  // 00196700 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00196704 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00196707 pop esi
    return Ret(c);  // 00196708 ret
loc_00196709:
    Push(c, 0x4DE32B74u);  // 00196709 push 0x4DE32B74
    c.ecx = c.eax;  // 0019670E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00196715);  // 00196710 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00196717 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0019671D jz 0x0019672E
        c.eax = R32(c.eax);  // 0019671F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00196723 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196727 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019672A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019672C pop esi
        return Ret(c);  // 0019672D ret
    }
    c.eax = c.ecx;  // 0019672E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00196732 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00196736 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00196739 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019673B pop esi
    return Ret(c);  // 0019673C ret
}

// ScrField_InitInt_00196740 (00196740)
// ScrField_InitInt (ent): the int field hash set to the undefined int at def (0x922ec0, for some fields 0x922eb4)
// when the entity's key table does not have it
void ScrField_InitInt_00196740(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00196740 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00196744 push esi
    Push(c, c.eax);  // 00196745 push eax
    CallAt(c, 0x0011DB20, 0x0019674B);  // 00196746 call 0x0011DB20
    c.esi = c.eax;  // 0019674B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019674D add esp, 0x04
    if (c.esi == 0) {  // 00196752 jnz 0x00196759
        c.esi = 0x922E94u;  // 00196754 mov esi, 0x922E94
    }
    Push(c, 0x16246D58u);  // 00196759 push 0x16246D58
    c.ecx = c.esi;  // 0019675E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196765);  // 00196760 call 0x0011DB70
    if (c.eax == 0) {  // 00196767 jnz 0x0019677B
        c.eax = R32(0x922EC0u);  // 00196769 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019676E push eax
        Push(c, 0x16246D58u);  // 0019676F push 0x16246D58
        c.ecx = c.esi;  // 00196774 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019677B);  // 00196776 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019677B pop esi
    return Ret(c);  // 0019677C ret
}

// ScrField_IsIntSet_00196780 (00196780)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet_00196780(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00196780 push esi
    c.esi = R32(c.esp + 0xCu);  // 00196781 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00196785 push esi
    CallAt(c, R32(0x922214u), 0x0019678C);  // 00196786 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019678C add esp, 0x04
    if (c.eax != 0) {  // 00196791 jz 0x001967A0
        Push(c, c.esi);  // 00196793 push esi
        CallAt(c, 0x0011DB20, 0x00196799);  // 00196794 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00196799 add esp, 0x04
        if (c.eax != 0) goto loc_001967A9;  // 0019679E jnz 0x001967A9
    }
    c.eax = R32(c.esp + 0x8u);  // 001967A0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001967A4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001967A7 pop esi
    return Ret(c);  // 001967A8 ret
loc_001967A9:
    Push(c, 0x16246D58u);  // 001967A9 push 0x16246D58
    c.ecx = c.eax;  // 001967AE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001967B5);  // 001967B0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001967B7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001967BD jz 0x001967CE
        c.eax = R32(c.eax);  // 001967BF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001967C3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001967C7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001967CA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001967CC pop esi
        return Ret(c);  // 001967CD ret
    }
    c.eax = c.ecx;  // 001967CE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001967D2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001967D6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001967D9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001967DB pop esi
    return Ret(c);  // 001967DC ret
}

// ScrField_InitFloat_001967E0 (001967E0)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_001967E0(X86Context& c) {
    Push(c, c.ecx);  // 001967E0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 001967E1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 001967E5 push esi
    Push(c, c.eax);  // 001967E6 push eax
    CallAt(c, 0x0011DB20, 0x001967EC);  // 001967E7 call 0x0011DB20
    c.esi = c.eax;  // 001967EC mov esi, eax
    c.esp = c.esp + 0x4u;  // 001967EE add esp, 0x04
    if (c.esi == 0) {  // 001967F3 jnz 0x001967FA
        c.esi = 0x922E94u;  // 001967F5 mov esi, 0x922E94
    }
    Push(c, 0x66DB43F0u);  // 001967FA push 0x66DB43F0
    c.ecx = c.esi;  // 001967FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00196806);  // 00196801 call 0x0011DB70
    if (c.eax == 0) {  // 00196808 jnz 0x00196829
        LoadSS(c, 0, R32(0x922EACu));  // 0019680A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00196812 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00196818 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0019681C push ecx
        Push(c, 0x66DB43F0u);  // 0019681D push 0x66DB43F0
        c.ecx = c.esi;  // 00196822 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00196829);  // 00196824 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00196829 pop esi
    c.ecx = Pop(c);  // 0019682A pop ecx
    return Ret(c);  // 0019682B ret
}

// ScrField_InitZero_001A3D90 (001A3D90)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero_001A3D90(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A3D90 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001A3D94 push esi
    Push(c, c.eax);  // 001A3D95 push eax
    CallAt(c, 0x0011DB20, 0x001A3D9B);  // 001A3D96 call 0x0011DB20
    c.esi = c.eax;  // 001A3D9B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A3D9D add esp, 0x04
    if (c.esi == 0) {  // 001A3DA2 jnz 0x001A3DA9
        c.esi = 0x922E94u;  // 001A3DA4 mov esi, 0x922E94
    }
    Push(c, 0xB8E86881u);  // 001A3DA9 push 0xB8E86881
    c.ecx = c.esi;  // 001A3DAE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A3DB5);  // 001A3DB0 call 0x0011DB70
    if (c.eax == 0) {  // 001A3DB7 jnz 0x001A3DC6
        Push(c, c.eax);  // 001A3DB9 push eax
        Push(c, 0xB8E86881u);  // 001A3DBA push 0xB8E86881
        c.ecx = c.esi;  // 001A3DBF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A3DC6);  // 001A3DC1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001A3DC6 pop esi
    return Ret(c);  // 001A3DC7 ret
}

// ScrField_IsTrue (001A3DD0)
// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001A3DD0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A3DD1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A3DD5 push esi
    CallAt(c, R32(0x922214u), 0x001A3DDC);  // 001A3DD6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A3DDC add esp, 0x04
    if (c.eax != 0) {  // 001A3DE1 jz 0x001A3DF0
        Push(c, c.esi);  // 001A3DE3 push esi
        CallAt(c, 0x0011DB20, 0x001A3DE9);  // 001A3DE4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001A3DE9 add esp, 0x04
        if (c.eax != 0) goto loc_001A3DF9;  // 001A3DEE jnz 0x001A3DF9
    }
    c.eax = R32(c.esp + 0x8u);  // 001A3DF0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001A3DF4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001A3DF7 pop esi
    return Ret(c);  // 001A3DF8 ret
loc_001A3DF9:
    Push(c, 0xB8E86881u);  // 001A3DF9 push 0xB8E86881
    c.ecx = c.eax;  // 001A3DFE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A3E05);  // 001A3E00 call 0x0011DB70
    if (c.eax != 0) {  // 001A3E07 jz 0x001A3E18
        c.eax = R32(c.eax);  // 001A3E09 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001A3E0D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A3E11 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A3E14 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001A3E16 pop esi
        return Ret(c);  // 001A3E17 ret
    }
    c.eax = 0u;  // 001A3E18 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001A3E1C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A3E20 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A3E23 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001A3E25 pop esi
    return Ret(c);  // 001A3E26 ret
}

// ScrField_InitZero_001A3E30 (001A3E30)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero_001A3E30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A3E30 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001A3E34 push esi
    Push(c, c.eax);  // 001A3E35 push eax
    CallAt(c, 0x0011DB20, 0x001A3E3B);  // 001A3E36 call 0x0011DB20
    c.esi = c.eax;  // 001A3E3B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A3E3D add esp, 0x04
    if (c.esi == 0) {  // 001A3E42 jnz 0x001A3E49
        c.esi = 0x922E94u;  // 001A3E44 mov esi, 0x922E94
    }
    Push(c, 0x66A44409u);  // 001A3E49 push 0x66A44409
    c.ecx = c.esi;  // 001A3E4E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A3E55);  // 001A3E50 call 0x0011DB70
    if (c.eax == 0) {  // 001A3E57 jnz 0x001A3E66
        Push(c, c.eax);  // 001A3E59 push eax
        Push(c, 0x66A44409u);  // 001A3E5A push 0x66A44409
        c.ecx = c.esi;  // 001A3E5F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A3E66);  // 001A3E61 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001A3E66 pop esi
    return Ret(c);  // 001A3E67 ret
}

// ScrField_IsTrue_001A3E70 (001A3E70)
// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue_001A3E70(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001A3E70 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A3E71 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A3E75 push esi
    CallAt(c, R32(0x922214u), 0x001A3E7C);  // 001A3E76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A3E7C add esp, 0x04
    if (c.eax != 0) {  // 001A3E81 jz 0x001A3E90
        Push(c, c.esi);  // 001A3E83 push esi
        CallAt(c, 0x0011DB20, 0x001A3E89);  // 001A3E84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001A3E89 add esp, 0x04
        if (c.eax != 0) goto loc_001A3E99;  // 001A3E8E jnz 0x001A3E99
    }
    c.eax = R32(c.esp + 0x8u);  // 001A3E90 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001A3E94 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001A3E97 pop esi
    return Ret(c);  // 001A3E98 ret
loc_001A3E99:
    Push(c, 0x66A44409u);  // 001A3E99 push 0x66A44409
    c.ecx = c.eax;  // 001A3E9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A3EA5);  // 001A3EA0 call 0x0011DB70
    if (c.eax != 0) {  // 001A3EA7 jz 0x001A3EB8
        c.eax = R32(c.eax);  // 001A3EA9 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001A3EAD mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A3EB1 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A3EB4 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001A3EB6 pop esi
        return Ret(c);  // 001A3EB7 ret
    }
    c.eax = 0u;  // 001A3EB8 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001A3EBC mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A3EC0 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A3EC3 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001A3EC5 pop esi
    return Ret(c);  // 001A3EC6 ret
}

// ScrField_InitZero_001A3ED0 (001A3ED0)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero_001A3ED0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A3ED0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001A3ED4 push esi
    Push(c, c.eax);  // 001A3ED5 push eax
    CallAt(c, 0x0011DB20, 0x001A3EDB);  // 001A3ED6 call 0x0011DB20
    c.esi = c.eax;  // 001A3EDB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A3EDD add esp, 0x04
    if (c.esi == 0) {  // 001A3EE2 jnz 0x001A3EE9
        c.esi = 0x922E94u;  // 001A3EE4 mov esi, 0x922E94
    }
    Push(c, 0xAEB1527Du);  // 001A3EE9 push 0xAEB1527D
    c.ecx = c.esi;  // 001A3EEE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A3EF5);  // 001A3EF0 call 0x0011DB70
    if (c.eax == 0) {  // 001A3EF7 jnz 0x001A3F06
        Push(c, c.eax);  // 001A3EF9 push eax
        Push(c, 0xAEB1527Du);  // 001A3EFA push 0xAEB1527D
        c.ecx = c.esi;  // 001A3EFF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A3F06);  // 001A3F01 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001A3F06 pop esi
    return Ret(c);  // 001A3F07 ret
}

// ScrField_IsTrue_001A3F10 (001A3F10)
// ScrField_IsTrue (out, ent): whether the field is there with a word other than 0
void ScrField_IsTrue_001A3F10(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 001A3F10 push esi
    c.esi = R32(c.esp + 0xCu);  // 001A3F11 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001A3F15 push esi
    CallAt(c, R32(0x922214u), 0x001A3F1C);  // 001A3F16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001A3F1C add esp, 0x04
    if (c.eax != 0) {  // 001A3F21 jz 0x001A3F30
        Push(c, c.esi);  // 001A3F23 push esi
        CallAt(c, 0x0011DB20, 0x001A3F29);  // 001A3F24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001A3F29 add esp, 0x04
        if (c.eax != 0) goto loc_001A3F39;  // 001A3F2E jnz 0x001A3F39
    }
    c.eax = R32(c.esp + 0x8u);  // 001A3F30 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001A3F34 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001A3F37 pop esi
    return Ret(c);  // 001A3F38 ret
loc_001A3F39:
    Push(c, 0xAEB1527Du);  // 001A3F39 push 0xAEB1527D
    c.ecx = c.eax;  // 001A3F3E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001A3F45);  // 001A3F40 call 0x0011DB70
    if (c.eax != 0) {  // 001A3F47 jz 0x001A3F58
        c.eax = R32(c.eax);  // 001A3F49 mov eax, [eax]
        ua = c.eax;
        c.eax = R32(c.esp + 0x8u);  // 001A3F4D mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A3F51 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A3F54 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001A3F56 pop esi
        return Ret(c);  // 001A3F57 ret
    }
    c.eax = 0u;  // 001A3F58 xor eax, eax
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 001A3F5C mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001A3F60 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001A3F63 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001A3F65 pop esi
    return Ret(c);  // 001A3F66 ret
}

// ScrField_InitZero_001A3F70 (001A3F70)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero_001A3F70(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001A3F70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001A3F74 push esi
    Push(c, c.eax);  // 001A3F75 push eax
    CallAt(c, 0x0011DB20, 0x001A3F7B);  // 001A3F76 call 0x0011DB20
    c.esi = c.eax;  // 001A3F7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 001A3F7D add esp, 0x04
    if (c.esi == 0) {  // 001A3F82 jnz 0x001A3F89
        c.esi = 0x922E94u;  // 001A3F84 mov esi, 0x922E94
    }
    Push(c, 0x66973BEEu);  // 001A3F89 push 0x66973BEE
    c.ecx = c.esi;  // 001A3F8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001A3F95);  // 001A3F90 call 0x0011DB70
    if (c.eax == 0) {  // 001A3F97 jnz 0x001A3FA6
        Push(c, c.eax);  // 001A3F99 push eax
        Push(c, 0x66973BEEu);  // 001A3F9A push 0x66973BEE
        c.ecx = c.esi;  // 001A3F9F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001A3FA6);  // 001A3FA1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001A3FA6 pop esi
    return Ret(c);  // 001A3FA7 ret
}

// ScrField_InitString_001BBF70 (001BBF70)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_001BBF70(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001BBF70 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001BBF74 push eax
    CallAt(c, 0x0011DB20, 0x001BBF7A);  // 001BBF75 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BBF7A add esp, 0x04
    if (c.eax == 0) {  // 001BBF7F jnz 0x001BBF86
        c.eax = 0x922E94u;  // 001BBF81 mov eax, 0x922E94
    }
    Push(c, 0x53FE992u);  // 001BBF86 push 0x53FE992
    c.ecx = c.eax;  // 001BBF8B mov ecx, eax
    CallAt(c, 0x001E6070, 0x001BBF92);  // 001BBF8D call 0x001E6070
    return Ret(c);  // 001BBF92 ret
}

// ScrField_InitString_001BC010 (001BC010)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_001BC010(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001BC010 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001BC014 push eax
    CallAt(c, 0x0011DB20, 0x001BC01A);  // 001BC015 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BC01A add esp, 0x04
    if (c.eax == 0) {  // 001BC01F jnz 0x001BC026
        c.eax = 0x922E94u;  // 001BC021 mov eax, 0x922E94
    }
    Push(c, 0x9EF08B23u);  // 001BC026 push 0x9EF08B23
    c.ecx = c.eax;  // 001BC02B mov ecx, eax
    CallAt(c, 0x001E6250, 0x001BC032);  // 001BC02D call 0x001E6250
    return Ret(c);  // 001BC032 ret
}

// ScrField_InitString_001BC0B0 (001BC0B0)
// ScrField_InitString (ent): the entity's key table (or the empty one) passed to the field's own default setter
// (thiscall (hash))
void ScrField_InitString_001BC0B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001BC0B0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001BC0B4 push eax
    CallAt(c, 0x0011DB20, 0x001BC0BA);  // 001BC0B5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001BC0BA add esp, 0x04
    if (c.eax == 0) {  // 001BC0BF jnz 0x001BC0C6
        c.eax = 0x922E94u;  // 001BC0C1 mov eax, 0x922E94
    }
    Push(c, 0x1791F035u);  // 001BC0C6 push 0x1791F035
    c.ecx = c.eax;  // 001BC0CB mov ecx, eax
    CallAt(c, 0x001E61F0, 0x001BC0D2);  // 001BC0CD call 0x001E61F0
    return Ret(c);  // 001BC0D2 ret
}

// Cmd_God_f (00251640)
// Cmd_God_f: the entity's god flag (1) toggled, the global god byte set to match, with its message
void Cmd_God_f(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x954F34u);  // 00251640 mov eax, [0x00954F34]
    ua = c.eax;
    c.eax = R32(c.esp + 0x4u);  // 00251647 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0025164B push esi
    if (ua == 0) {  // 0025164C jnz 0x00251669
        c.esi = R32(c.eax + 0x224u);  // 0025164E mov esi, [eax+0x224]
        Push(c, 0x83BD78u);  // 00251654 push 0x83BD78
        CallAt(c, 0x002A93D0, 0x0025165E);  // 00251659 call 0x002A93D0
        Push(c, c.esi);  // 0025165E push esi
        CallAt(c, 0x002BFFD0, 0x00251664);  // 0025165F call 0x002BFFD0
        c.esp = c.esp + 0x8u;  // 00251664 add esp, 0x08
        c.esi = Pop(c);  // 00251667 pop esi
        return Ret(c);  // 00251668 ret
    }
    c.ecx = R32(c.eax + 0x350u);  // 00251669 mov ecx, [eax+0x350]
    if (int32_t(c.ecx) <= 0) {  // 00251671 jnle 0x0025168E
        c.esi = R32(c.eax + 0x224u);  // 00251673 mov esi, [eax+0x224]
        Push(c, 0x83BD58u);  // 00251679 push 0x83BD58
        CallAt(c, 0x002A93D0, 0x00251683);  // 0025167E call 0x002A93D0
        Push(c, c.esi);  // 00251683 push esi
        CallAt(c, 0x002BFFD0, 0x00251689);  // 00251684 call 0x002BFFD0
        c.esp = c.esp + 0x8u;  // 00251689 add esp, 0x08
        c.esi = Pop(c);  // 0025168C pop esi
        return Ret(c);  // 0025168D ret
    }
    c.esi = R32(c.eax + 0x2A4u);  // 0025168E mov esi, [eax+0x2A4]
    c.edx = 0x1u;  // 00251694 mov edx, 0x01
    c.esi = c.esi ^ c.edx;  // 00251699 xor esi, edx
    W32(c.eax + 0x2A4u, c.esi);  // 0025169B mov [eax+0x2A4], esi
    if ((uint32_t(R8(c.eax + 0x2A4u)) & (c.edx & 0xFF)) == 0) {  // 002516A7 jnz 0x002516B7
        c.ecx = 0x83BD14u;  // 002516A9 mov ecx, 0x83BD14
        W8(0x95F678u, uint8_t(0x0u));  // 002516AE mov byte ptr [0x0095F678], 0x00
        goto loc_002516C2;  // 002516B5 jmp 0x002516C2
    }
    c.ecx = 0x83BD04u;  // 002516B7 mov ecx, 0x83BD04
    W8(0x95F678u, uint8_t((c.edx & 0xFF)));  // 002516BC mov byte ptr [0x0095F678], dl
loc_002516C2:
    c.esi = R32(c.eax + 0x224u);  // 002516C2 mov esi, [eax+0x224]
    Push(c, c.ecx);  // 002516C8 push ecx
    Push(c, 0x831D5Cu);  // 002516C9 push 0x831D5C
    CallAt(c, 0x002A93D0, 0x002516D3);  // 002516CE call 0x002A93D0
    Push(c, c.esi);  // 002516D3 push esi
    CallAt(c, 0x002BFFD0, 0x002516D9);  // 002516D4 call 0x002BFFD0
    c.esp = c.esp + 0xCu;  // 002516D9 add esp, 0x0C
    c.esi = Pop(c);  // 002516DC pop esi
    return Ret(c);  // 002516DD ret
}

// ClientConnect (00251730): a client connects: its client cleared and its sentient allocated (an error when there is
// none)
void ClientConnect(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00251730 mov ecx, [esp+0x04]
    Push(c, c.ebx);  // 00251734 push ebx
    Push(c, c.esi);  // 00251735 push esi
    c.eax = c.ecx;  // 00251736 mov eax, ecx
    Push(c, c.edi);  // 00251738 push edi
    c.eax = c.eax & 0xFFFu;  // 00251739 and eax, 0xFFF
    c.edi = 0u;  // 0025173E xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0025175C;  // 00251745 jnl 0x0025175C
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00251747 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0025174E shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0025175C;  // 00251753 jnz 0x0025175C
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00251755 mov edi, [eax*8+0x97A968]
loc_0025175C:
    c.esi = R32(c.edi + 0x23Cu);  // 0025175C mov esi, [edi+0x23C]
    CallAt(c, 0x00026B60, 0x00251767);  // 00251762 call 0x00026B60
    W32(c.esi + 0x520u, 0x1u);  // 00251767 mov dword ptr [esi+0x520], 0x01
    LoadSS(c, 0, R32(0x950CE8u));  // 00251771 movss xmm0, dword ptr [0x00950CE8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 00251779 addss xmm0, [0x0083EB24]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00251781 cvttss2si eax, xmm0
    W32(c.esi + 0x580u, c.eax);  // 00251785 mov [esi+0x580], eax
    W32(c.esi + 0x108u, c.eax);  // 0025178B mov [esi+0x108], eax
    c.eax = R32(c.edi + 0x224u);  // 00251791 mov eax, [edi+0x224]
    W32(c.esi + 0x7Cu, c.eax);  // 00251797 mov [esi+0x7C], eax
    W32(c.edi + 0x338u, 0x2u);  // 0025179A mov dword ptr [edi+0x338], 0x02
    W32(c.edi + 0x340u, 0x0u);  // 002517A4 mov dword ptr [edi+0x340], 0x00
    W32(c.edi + 0x23Cu, c.esi);  // 002517AE mov [edi+0x23C], esi
    CallAt(c, 0x001FC2F0, 0x002517B9);  // 002517B4 call 0x001FC2F0
    c.ebx = c.eax;  // 002517B9 mov ebx, eax
    if (c.ebx == 0) {  // 002517BD jnz 0x002517CC
        Push(c, 0x83BD98u);  // 002517BF push 0x83BD98
        CallAt(c, 0x00248AF0, 0x002517C9);  // 002517C4 call 0x00248AF0
        c.esp = c.esp + 0x4u;  // 002517C9 add esp, 0x04
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002517CC movss xmm0, dword ptr [0x0083EB20]
    W32(c.edi + 0x244u, c.ebx);  // 002517D4 mov [edi+0x244], ebx
    W32(c.ebx, c.edi);  // 002517DA mov [ebx], edi
    W32(c.ebx + 0x4u, 0x2u);  // 002517DC mov dword ptr [ebx+0x04], 0x02
    W32(c.ebx + 0x2Cu, c.xmm[0].u[0]);  // 002517E3 movss [ebx+0x2C], xmm0
    W32(c.esi + 0xC0u, 0x10u);  // 002517E8 mov dword ptr [esi+0xC0], 0x10
    W32(c.edi + 0xD4u, 0x200u);  // 002517F2 mov dword ptr [edi+0xD4], 0x200
    c.edi = Pop(c);  // 002517FC pop edi
    c.esi = Pop(c);  // 002517FD pop esi
    c.eax = 0u;  // 002517FE xor eax, eax
    c.ebx = Pop(c);  // 00251800 pop ebx
    return Ret(c);  // 00251801 ret
}

// ClientDeathReload (002518A0): death reload - fade out, g_reloading 1, reload time in 2 s (unless 0x0095bf9c).
void ClientDeathReload(X86Context& c) {
    c.eax = R32(0x95BF9Cu);  // 002518A0 mov eax, [0x0095BF9C]
    if (c.eax == 0) {  // 002518A7 jnz 0x00251911
        c.eax = R32(0x98540Cu);  // 002518A9 mov eax, [0x0098540C]
        c.eax = c.eax + 0x3E8u;  // 002518AE add eax, 0x3E8
        Push(c, c.eax);  // 002518B3 push eax
        Push(c, 0x83BDC4u);  // 002518B4 push 0x83BDC4
        CallAt(c, 0x002A93D0, 0x002518BE);  // 002518B9 call 0x002A93D0
        c.esp = c.esp + 0x4u;  // 002518BE add esp, 0x04
        c.ecx = c.esp;  // 002518C1 mov ecx, esp
        W32(c.ecx, 0x0u);  // 002518C3 mov dword ptr [ecx], 0x00
        CallAt(c, 0x002BFFD0, 0x002518CE);  // 002518C9 call 0x002BFFD0
        Push(c, 0x1u);  // 002518CE push 0x01
        Push(c, 0x82E058u);  // 002518D0 push 0x82E058
        Push(c, 0x82C89Cu);  // 002518D5 push 0x82C89C
        CallAt(c, 0x0029C030, 0x002518DF);  // 002518DA call 0x0029C030
        c.ecx = R32(0x98540Cu);  // 002518DF mov ecx, [0x0098540C]
        c.ecx = c.ecx + 0x7D0u;  // 002518E5 add ecx, 0x7D0
        Push(c, 0x7D0u);  // 002518EB push 0x7D0
        Push(c, 0x83BDB4u);  // 002518F0 push 0x83BDB4
        W32(0x985E28u, c.ecx);  // 002518F5 mov [0x00985E28], ecx
        CallAt(c, 0x002A93D0, 0x00251900);  // 002518FB call 0x002A93D0
        c.esp = c.esp + 0x14u;  // 00251900 add esp, 0x14
        c.ecx = c.esp;  // 00251903 mov ecx, esp
        W32(c.ecx, 0x0u);  // 00251905 mov dword ptr [ecx], 0x00
        CallAt(c, 0x002BFFD0, 0x00251910);  // 0025190B call 0x002BFFD0
        c.ecx = Pop(c);  // 00251910 pop ecx
    }
    return Ret(c);  // 00251911 ret
}

// MemContext_FreeInSlot (0028C530): a block (esi) freed in the memory context of slot eax (MemContext_Free_r), or
// with Z_Free when none takes it (in: EAX, ECX)
void MemContext_FreeInSlot(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0028C552;  // 0028C533 jz 0x0028C552
    if (int32_t(c.eax) < 0) goto loc_0028C544;  // 0028C537 jl 0x0028C544
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_0028C544;  // 0028C53C jnl 0x0028C544
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 0028C53E mov eax, [ecx+eax*4+0x38]
    goto loc_0028C546;  // 0028C542 jmp 0x0028C546
loc_0028C544:
    c.eax = 0u;  // 0028C544 xor eax, eax
loc_0028C546:
    Push(c, c.esi);  // 0028C546 push esi
    c.ecx = c.eax;  // 0028C547 mov ecx, eax
    CallAt(c, 0x0028BFC0, 0x0028C54E);  // 0028C549 call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_0028C559;  // 0028C550 jnz 0x0028C559
loc_0028C552:
    Push(c, c.esi);  // 0028C552 push esi
    CallAt(c, 0x000428D0, 0x0028C558);  // 0028C553 call 0x000428D0
    c.ecx = Pop(c);  // 0028C558 pop ecx
loc_0028C559:
    return Ret(c);  // 0028C559 ret
}

// MemContext_AllocOrHeap (0028C560)
// MemContext_AllocOrHeap: a block from the zone's memory context (id -1 for none; an id outside 0..0x62 asks a null
// context) or, when that gives nothing, from the zone heap. Returns the block; ecx and edx as the last call leaves
// them
void MemContext_AllocOrHeap(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0028C581;  // 0028C563 jz 0x0028C581
    if (int32_t(c.eax) < 0) goto loc_0028C574;  // 0028C567 jl 0x0028C574
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_0028C574;  // 0028C56C jnl 0x0028C574
    c.ecx = R32(c.ecx + c.eax * 4 + 0x38u);  // 0028C56E mov ecx, [ecx+eax*4+0x38]
    goto loc_0028C576;  // 0028C572 jmp 0x0028C576
loc_0028C574:
    c.ecx = 0u;  // 0028C574 xor ecx, ecx
loc_0028C576:
    Push(c, c.esi);  // 0028C576 push esi
    Push(c, c.edi);  // 0028C577 push edi
    CallAt(c, 0x0028C0F0, 0x0028C57D);  // 0028C578 call 0x0028C0F0
    if (c.eax != 0) goto loc_0028C58B;  // 0028C57F jnz 0x0028C58B
loc_0028C581:
    Push(c, c.esi);  // 0028C581 push esi
    Push(c, c.edi);  // 0028C582 push edi
    CallAt(c, 0x00042C50, 0x0028C588);  // 0028C583 call 0x00042C50
    c.esp = c.esp + 0x8u;  // 0028C588 add esp, 0x08
loc_0028C58B:
    return Ret(c);  // 0028C58B ret
}

// MemContext_AllocInSlot (0028C590): esi bytes allocated 16-aligned in the memory context of slot eax
// (MemContext_Alloc_r), or from the heap (0x42C50) when it has no room (in: EAX, ECX)
void MemContext_AllocInSlot(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0028C5B2;  // 0028C593 jz 0x0028C5B2
    if (int32_t(c.eax) < 0) goto loc_0028C5A4;  // 0028C597 jl 0x0028C5A4
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_0028C5A4;  // 0028C59C jnl 0x0028C5A4
    c.ecx = R32(c.ecx + c.eax * 4 + 0x38u);  // 0028C59E mov ecx, [ecx+eax*4+0x38]
    goto loc_0028C5A6;  // 0028C5A2 jmp 0x0028C5A6
loc_0028C5A4:
    c.ecx = 0u;  // 0028C5A4 xor ecx, ecx
loc_0028C5A6:
    Push(c, c.esi);  // 0028C5A6 push esi
    Push(c, 0x10u);  // 0028C5A7 push 0x10
    CallAt(c, 0x0028C0F0, 0x0028C5AE);  // 0028C5A9 call 0x0028C0F0
    if (c.eax != 0) goto loc_0028C5BD;  // 0028C5B0 jnz 0x0028C5BD
loc_0028C5B2:
    Push(c, c.esi);  // 0028C5B2 push esi
    Push(c, 0x10u);  // 0028C5B3 push 0x10
    CallAt(c, 0x00042C50, 0x0028C5BA);  // 0028C5B5 call 0x00042C50
    c.esp = c.esp + 0x8u;  // 0028C5BA add esp, 0x08
loc_0028C5BD:
    return Ret(c);  // 0028C5BD ret
}

// Pak_TopZoneId (0028C700)
// Pak_TopZoneId: the last of the pak's zone stack (its count +0x374, the ids from +0x378), -1 when it is empty; edx
// the game's mask (0 when the count is 1)
void Pak_TopZoneId(X86Context& c) {
    c.eax = R32(c.ecx + 0x374u);  // 0028C700 mov eax, [ecx+0x374]
    if (c.eax == 0) {  // 0028C708 jnz 0x0028C70E
        c.eax = c.eax | 0xFFFFFFFFu;  // 0028C70A or eax, 0xFFFFFFFF
        return Ret(c);  // 0028C70D ret
    }
    c.eax = R32(c.ecx + 0x374u);  // 0028C70E mov eax, [ecx+0x374]
    c.eax = c.eax - 1u;  // 0028C714 dec eax
    c.edx = 0u;  // 0028C715 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) <= 0) ? 1u : 0u);  // 0028C719 setle dl
    c.edx = c.edx - 1u;  // 0028C71C dec edx
    c.eax = c.eax & c.edx;  // 0028C71D and eax, edx
    c.eax = R32(c.ecx + c.eax * 4 + 0x378u);  // 0028C71F mov eax, [ecx+eax*4+0x378]
    return Ret(c);  // 0028C726 ret
}

// MemContext_IsState3 (0028C730): 1 when the context eax (in ecx's table +0x38) is missing or in state 3 (+0xDC),
// else 0 (in: EAX, ECX)
void MemContext_IsState3(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0028C74E;  // 0028C733 jz 0x0028C74E
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);  // 0028C735 mov eax, [ecx+eax*4+0x38]
    if (c.eax == 0) goto loc_0028C74E;  // 0028C73B jz 0x0028C74E
    c.ecx = R32(c.eax + 0xDCu);  // 0028C73D mov ecx, [eax+0xDC]
    c.edx = 0u;  // 0028C743 xor edx, edx
    SetLow8(c.edx, (c.ecx == 0x3u) ? 1u : 0u);  // 0028C748 setz dl
    SetLow8(c.eax, (c.edx & 0xFF));  // 0028C74B mov al, dl
    return Ret(c);  // 0028C74D ret
loc_0028C74E:
    SetLow8(c.eax, 0x1u);  // 0028C74E mov al, 0x01
    return Ret(c);  // 0028C750 ret
}

// Pak_AssignZoneIdsByName (0028CB00)
// Pak_AssignZoneIdsByName: for each name of the zone manager's list (+0x368, ended at +0x36c; walked while a node
// has a next one: its id +0x74, its name +8), every zone (the vector at +0x10 of the manager's +0x18 record) whose
// name (+8) holds it gets that id (+0x28) and its use count (+0x2c) made 1 when it was 0
void Pak_AssignZoneIdsByName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x368u);  // 0028CB00 mov eax, [edi+0x368]
    c.esp = c.esp - 0x8u;  // 0028CB06 sub esp, 0x08
    if (c.eax != 0) {  // 0028CB0B jz 0x0028CB11
        c.ecx = R32(c.eax);  // 0028CB0D mov ecx, [eax]
        goto loc_0028CB13;  // 0028CB0F jmp 0x0028CB13
    }
    c.ecx = 0u;  // 0028CB11 xor ecx, ecx
loc_0028CB13:
    c.edx = c.edi + 0x36Cu;  // 0028CB13 lea edx, [edi+0x36C]
    if (c.eax == c.edx) {  // 0028CB1B jnz 0x0028CB21
        c.ecx = 0u;  // 0028CB1D xor ecx, ecx
        c.eax = 0u;  // 0028CB1F xor eax, eax
    }
    ua = c.ecx;
    W32(c.esp + 0x4u, c.ecx);  // 0028CB23 mov [esp+0x04], ecx
    if (ua == 0) goto loc_0028CBCC;  // 0028CB27 jz 0x0028CBCC
    Push(c, c.ebx);  // 0028CB2D push ebx
    Push(c, c.ebp);  // 0028CB2E push ebp
    Push(c, c.esi);  // 0028CB2F push esi
loc_0028CB30:
    c.ebx = R32(c.eax + 0x74u);  // 0028CB30 mov ebx, [eax+0x74]
    c.ebp = c.eax + 0x8u;  // 0028CB33 lea ebp, [eax+0x08]
    c.eax = R32(c.edi + 0x18u);  // 0028CB36 mov eax, [edi+0x18]
    c.ecx = R32(c.eax + 0x10u);  // 0028CB39 mov ecx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 0028CB3C add eax, 0x10
    c.esi = 0u;  // 0028CB3F xor esi, esi
    if (int32_t(c.ecx) == 0) goto loc_0028CBB7;  // 0028CB43 jbe 0x0028CBB7
loc_0028CB45:
    ua = c.esi; ub = R32(c.eax);
    c.ecx = c.esi;  // 0028CB47 mov ecx, esi
    if (ua >= ub) {  // 0028CB49 jb 0x0028CB4D
        c.ecx = 0u;  // 0028CB4B xor ecx, ecx
    }
    c.eax = R32(c.eax + 0x4u);  // 0028CB4D mov eax, [eax+0x04]
    c.ecx = R32(c.eax + c.ecx * 4);  // 0028CB50 mov ecx, [eax+ecx*4]
    c.eax = R32(c.ecx + 0x8u);  // 0028CB53 mov eax, [ecx+0x08]
    Push(c, c.ebp);  // 0028CB56 push ebp
    Push(c, c.eax);  // 0028CB57 push eax
    CallAt(c, 0x001EFB10, 0x0028CB5D);  // 0028CB58 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 0028CB5D add esp, 0x08
    if (c.eax == 0) goto loc_0028CBA9;  // 0028CB62 jz 0x0028CBA9
    c.eax = R32(c.edi + 0x18u);  // 0028CB64 mov eax, [edi+0x18]
    c.edx = R32(c.eax + 0x10u);  // 0028CB67 mov edx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 0028CB6A add eax, 0x10
    ua = c.esi; ub = c.edx;
    c.ecx = c.esi;  // 0028CB6F mov ecx, esi
    if (ua >= ub) {  // 0028CB71 jb 0x0028CB75
        c.ecx = 0u;  // 0028CB73 xor ecx, ecx
    }
    c.edx = R32(c.eax + 0x4u);  // 0028CB75 mov edx, [eax+0x04]
    c.eax = R32(c.edx + c.ecx * 4);  // 0028CB78 mov eax, [edx+ecx*4]
    W32(c.eax + 0x28u, c.ebx);  // 0028CB7B mov [eax+0x28], ebx
    c.eax = R32(c.edi + 0x18u);  // 0028CB7E mov eax, [edi+0x18]
    ua = c.esi; ub = R32(c.eax + 0x10u);
    c.ecx = c.esi;  // 0028CB84 mov ecx, esi
    if (ua >= ub) {  // 0028CB86 jb 0x0028CB8A
        c.ecx = 0u;  // 0028CB88 xor ecx, ecx
    }
    c.edx = R32(c.eax + 0x14u);  // 0028CB8A mov edx, [eax+0x14]
    c.ecx = R32(c.edx + c.ecx * 4);  // 0028CB8D mov ecx, [edx+ecx*4]
    c.edx = R32(c.ecx + 0x2Cu);  // 0028CB90 mov edx, [ecx+0x2C]
    if (c.edx != 0) goto loc_0028CBA9;  // 0028CB95 jnz 0x0028CBA9
    ua = c.esi; ub = R32(c.eax + 0x10u);
    c.ecx = c.esi;  // 0028CB9A mov ecx, esi
    if (ua >= ub) {  // 0028CB9C jb 0x0028CBA0
        c.ecx = 0u;  // 0028CB9E xor ecx, ecx
    }
    c.edx = R32(c.eax + 0x14u);  // 0028CBA0 mov edx, [eax+0x14]
    c.eax = R32(c.edx + c.ecx * 4);  // 0028CBA3 mov eax, [edx+ecx*4]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) + 1u);  // 0028CBA6 inc [eax+0x2C]
loc_0028CBA9:
    c.eax = R32(c.edi + 0x18u);  // 0028CBA9 mov eax, [edi+0x18]
    c.ecx = R32(c.eax + 0x10u);  // 0028CBAC mov ecx, [eax+0x10]
    c.eax = c.eax + 0x10u;  // 0028CBAF add eax, 0x10
    c.esi = c.esi + 1u;  // 0028CBB2 inc esi
    if (c.esi < c.ecx) goto loc_0028CB45;  // 0028CBB5 jb 0x0028CB45
loc_0028CBB7:
    c.eax = R32(c.esp + 0x10u);  // 0028CBB7 mov eax, [esp+0x10]
    c.ecx = R32(c.eax);  // 0028CBBB mov ecx, [eax]
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 0028CBBF mov [esp+0x10], ecx
    if (ua != 0) goto loc_0028CB30;  // 0028CBC3 jnz 0x0028CB30
    c.esi = Pop(c);  // 0028CBC9 pop esi
    c.ebp = Pop(c);  // 0028CBCA pop ebp
    c.ebx = Pop(c);  // 0028CBCB pop ebx
loc_0028CBCC:
    c.esp = c.esp + 0x8u;  // 0028CBCC add esp, 0x08
    return Ret(c);  // 0028CBCF ret
}

// MemContext_GetCurrent (0028CCD0): +0x34 of the context manager (0x95F638)
void MemContext_GetCurrent(X86Context& c) {
    c.eax = R32(0x95F638u);  // 0028CCD0 mov eax, [0x0095F638]
    c.eax = R32(c.eax + 0x34u);  // 0028CCD5 mov eax, [eax+0x34]
    return Ret(c);  // 0028CCD8 ret
}

// Pak_CollectLoadedZoneIds (0028CCF0)
// Pak_CollectLoadedZoneIds: the zone ids (+0x74) of the zone manager's (0x0095f638) loaded zones (its list from
// +0x368, the end at +0x36c; each zone's next at +0) appended to list (count +0, at most 32 ids from +4), stopping at
// the zone whose next is 0 (that one not taken). eax, ecx and edx as the game's walk leaves them
void Pak_CollectLoadedZoneIds(X86Context& c) {
    c.ecx = R32(0x95F638u);  // 0028CCF0 mov ecx, [0x0095F638]
    if (c.ecx == 0) goto loc_0028CD30;  // 0028CCF8 jz 0x0028CD30
    c.edx = R32(c.ecx + 0x368u);  // 0028CCFA mov edx, [ecx+0x368]
    if (c.edx != 0) {  // 0028CD02 jz 0x0028CD08
        c.eax = R32(c.edx);  // 0028CD04 mov eax, [edx]
        goto loc_0028CD0A;  // 0028CD06 jmp 0x0028CD0A
    }
    c.eax = 0u;  // 0028CD08 xor eax, eax
loc_0028CD0A:
    c.ecx = c.ecx + 0x36Cu;  // 0028CD0A add ecx, 0x36C
    if (c.edx == c.ecx) goto loc_0028CD30;  // 0028CD12 jz 0x0028CD30
    if (c.eax == 0) goto loc_0028CD30;  // 0028CD16 jz 0x0028CD30
loc_0028CD18:
    c.ecx = R32(c.esi);  // 0028CD18 mov ecx, [esi]
    if (int32_t(c.ecx) < int32_t(0x20u)) {  // 0028CD1D jnl 0x0028CD28
        c.edx = R32(c.edx + 0x74u);  // 0028CD1F mov edx, [edx+0x74]
        W32(c.esi + c.ecx * 4 + 0x4u, c.edx);  // 0028CD22 mov [esi+ecx*4+0x04], edx
        W32(c.esi, R32(c.esi) + 1u);  // 0028CD26 inc [esi]
    }
    c.edx = c.eax;  // 0028CD28 mov edx, eax
    c.eax = R32(c.eax);  // 0028CD2A mov eax, [eax]
    if (c.eax != 0) goto loc_0028CD18;  // 0028CD2E jnz 0x0028CD18
loc_0028CD30:
    return Ret(c);  // 0028CD30 ret
}

// Plane_Negate (002942C0): the plane at ecx negated (normal and copy of the distance word) into eax (in: ECX, EAX)
void Plane_Negate(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 002942C0 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002942C3 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);  // 002942C6 subss xmm1, [ecx]
    W32(c.eax, c.xmm[1].u[0]);  // 002942CA movss [eax], xmm1
    c.xmm[1] = c.xmm[0];  // 002942CE movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x4u);  // 002942D1 subss xmm1, [ecx+0x04]
    W32(c.eax + 0x4u, c.xmm[1].u[0]);  // 002942D6 movss [eax+0x04], xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 002942DB subss xmm0, [ecx+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002942E0 movss [eax+0x08], xmm0
    c.ecx = R32(c.ecx + 0xCu);  // 002942E5 mov ecx, [ecx+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 002942E8 mov [eax+0x0C], ecx
    return Ret(c);  // 002942EB ret
}

// QuatMultiply (002942F0): the quaternion product of eax and ecx stored at edx (in: EAX, ECX, EDX)
void QuatMultiply(X86Context& c) {
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 002942F0 movss xmm0, dword ptr [eax+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 002942F5 mulss xmm0, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002942F9 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002942FE mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294303 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 00294307 movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 0029430C mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294310 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 00294314 movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 00294319 mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0029431E subss xmm0, xmm1
    W32(c.edx, c.xmm[0].u[0]);  // 00294322 movss [edx], xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 00294326 movss xmm0, dword ptr [eax+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 0029432B mulss xmm0, [ecx+0x04]
    LoadSS(c, 1, R32(c.eax));  // 00294330 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 00294334 mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00294339 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0029433D movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx));  // 00294342 mulss xmm1, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294346 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 0029434A movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 0029434F mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294354 addss xmm0, xmm1
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 00294358 movss [edx+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 0029435D movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 00294362 mulss xmm0, [eax]
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 00294366 movss xmm1, dword ptr [eax+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 0029436B mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294370 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 00294374 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00294378 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0029437D subss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 00294381 movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 00294386 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029438B addss xmm0, xmm1
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 0029438F movss [edx+0x08], xmm0
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 00294394 movss xmm0, dword ptr [eax+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0xCu));  // 00294399 mulss xmm0, [ecx+0x0C]
    LoadSS(c, 1, R32(c.ecx));  // 0029439E movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 002943A2 mulss xmm1, [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002943A6 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 002943AA movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 002943AF mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002943B4 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002943B8 movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002943BD mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002943C2 subss xmm0, xmm1
    W32(c.edx + 0xCu, c.xmm[0].u[0]);  // 002943C6 movss [edx+0x0C], xmm0
    return Ret(c);  // 002943CB ret
}

// InvTransformPoint (002943D0): the point at edx less the origin +0x24 through the transposed axis at eax, into ecx
// (in: EDX, EAX, ECX)
void InvTransformPoint(X86Context& c) {
    LoadSS(c, 1, R32(c.edx + 0x4u));  // 002943D0 movss xmm1, dword ptr [edx+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x28u);  // 002943D5 subss xmm1, [eax+0x28]
    LoadSS(c, 2, R32(c.edx + 0x8u));  // 002943DA movss xmm2, dword ptr [edx+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x2Cu);  // 002943DF subss xmm2, [eax+0x2C]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 002943E4 movss xmm3, dword ptr [eax+0x08]
    LoadSS(c, 4, R32(c.eax + 0x4u));  // 002943E9 movss xmm4, dword ptr [eax+0x04]
    LoadSS(c, 0, R32(c.edx));  // 002943EE movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x24u);  // 002943F2 subss xmm0, [eax+0x24]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002943F7 mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002943FB mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002943FF addss xmm3, xmm4
    LoadSS(c, 4, R32(c.eax));  // 00294403 movss xmm4, dword ptr [eax]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 00294407 mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0029440B addss xmm3, xmm4
    W32(c.ecx, c.xmm[3].u[0]);  // 0029440F movss [ecx], xmm3
    LoadSS(c, 3, R32(c.eax + 0x14u));  // 00294413 movss xmm3, dword ptr [eax+0x14]
    LoadSS(c, 4, R32(c.eax + 0x10u));  // 00294418 movss xmm4, dword ptr [eax+0x10]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0029441D mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 00294421 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00294425 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.eax + 0xCu));  // 00294429 movss xmm4, dword ptr [eax+0x0C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0029442E mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00294432 addss xmm3, xmm4
    W32(c.ecx + 0x4u, c.xmm[3].u[0]);  // 00294436 movss [ecx+0x04], xmm3
    LoadSS(c, 3, R32(c.eax + 0x20u));  // 0029443B movss xmm3, dword ptr [eax+0x20]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00294440 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.eax + 0x1Cu));  // 00294444 movss xmm2, dword ptr [eax+0x1C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00294449 mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 0029444D movss xmm1, dword ptr [eax+0x18]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 00294452 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00294456 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0029445A addss xmm3, xmm1
    W32(c.ecx + 0x8u, c.xmm[3].u[0]);  // 0029445E movss [ecx+0x08], xmm3
    return Ret(c);  // 00294463 ret
}

// MatrixTranspose (00295020)
// MatrixTranspose: a 3x3 matrix transposed into out (copied in the game's order); ecx the last float and edx the one
// before it, as the game leaves them
void MatrixTranspose(X86Context& c) {
    c.edx = R32(c.ecx);  // 00295020 mov edx, [ecx]
    W32(c.eax, c.edx);  // 00295022 mov [eax], edx
    c.edx = R32(c.ecx + 0xCu);  // 00295024 mov edx, [ecx+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 00295027 mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x18u);  // 0029502A mov edx, [ecx+0x18]
    W32(c.eax + 0x8u, c.edx);  // 0029502D mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0x4u);  // 00295030 mov edx, [ecx+0x04]
    W32(c.eax + 0xCu, c.edx);  // 00295033 mov [eax+0x0C], edx
    c.edx = R32(c.ecx + 0x10u);  // 00295036 mov edx, [ecx+0x10]
    W32(c.eax + 0x10u, c.edx);  // 00295039 mov [eax+0x10], edx
    c.edx = R32(c.ecx + 0x1Cu);  // 0029503C mov edx, [ecx+0x1C]
    W32(c.eax + 0x14u, c.edx);  // 0029503F mov [eax+0x14], edx
    c.edx = R32(c.ecx + 0x8u);  // 00295042 mov edx, [ecx+0x08]
    W32(c.eax + 0x18u, c.edx);  // 00295045 mov [eax+0x18], edx
    c.edx = R32(c.ecx + 0x14u);  // 00295048 mov edx, [ecx+0x14]
    W32(c.eax + 0x1Cu, c.edx);  // 0029504B mov [eax+0x1C], edx
    c.ecx = R32(c.ecx + 0x20u);  // 0029504E mov ecx, [ecx+0x20]
    W32(c.eax + 0x20u, c.ecx);  // 00295051 mov [eax+0x20], ecx
    return Ret(c);  // 00295054 ret
}

// MatrixMultiply43 (002954A0)
// MatrixMultiply43: out = a * b for 4x3 matrices (three rows of axes, then the translation row: b's translation
// added), each element the sum of its three products in the game's order, element by element in the game's order
// (so out may be one of the inputs as the game allows it); xmm0 and xmm1 the last sum and product
void MatrixMultiply43(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002954A0 mov ecx, [esp+0x04]
    LoadSS(c, 0, R32(c.ecx));  // 002954A4 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 002954A8 mulss xmm0, [eax]
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 002954AC movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0xCu));  // 002954B1 mulss xmm1, [eax+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002954B6 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002954BA movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002954BF mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002954C4 addss xmm0, xmm1
    W32(c.edx, c.xmm[0].u[0]);  // 002954C8 movss [edx], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x10u));  // 002954CC movss xmm0, dword ptr [ecx+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 002954D1 mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 002954D6 movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 002954DB mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002954DF addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 002954E3 movss xmm1, dword ptr [ecx+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002954E8 mulss xmm1, [eax+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002954ED addss xmm0, xmm1
    W32(c.edx + 0xCu, c.xmm[0].u[0]);  // 002954F1 movss [edx+0x0C], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 002954F6 movss xmm0, dword ptr [ecx+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 002954FB mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 00295500 movss xmm1, dword ptr [ecx+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00295505 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295509 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x20u));  // 0029550D movss xmm1, dword ptr [ecx+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 00295512 mulss xmm1, [eax+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295517 addss xmm0, xmm1
    W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 0029551B movss [edx+0x18], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 00295520 movss xmm0, dword ptr [ecx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x10u));  // 00295525 mulss xmm0, [eax+0x10]
    LoadSS(c, 1, R32(c.eax + 0x1Cu));  // 0029552A movss xmm1, dword ptr [eax+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 0029552F mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295534 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00295538 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx));  // 0029553D mulss xmm1, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295541 addss xmm0, xmm1
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 00295545 movss [edx+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 0029554A movss xmm0, dword ptr [ecx+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x1Cu));  // 0029554F mulss xmm0, [eax+0x1C]
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 00295554 movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 00295559 mulss xmm1, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029555E addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 00295562 movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00295567 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0029556C addss xmm0, xmm1
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 00295570 movss [edx+0x10], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x20u));  // 00295575 movss xmm0, dword ptr [ecx+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x1Cu));  // 0029557A mulss xmm0, [eax+0x1C]
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 0029557F movss xmm1, dword ptr [ecx+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 00295584 mulss xmm1, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295589 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 0029558D movss xmm1, dword ptr [ecx+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00295592 mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295597 addss xmm0, xmm1
    W32(c.edx + 0x1Cu, c.xmm[0].u[0]);  // 0029559B movss [edx+0x1C], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 002955A0 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 002955A4 mulss xmm0, [eax+0x08]
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 002955A9 movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 002955AE mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002955B3 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x20u));  // 002955B7 movss xmm1, dword ptr [eax+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x8u));  // 002955BC mulss xmm1, [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002955C1 addss xmm0, xmm1
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 002955C5 movss [edx+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 002955CA movss xmm0, dword ptr [ecx+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x20u));  // 002955CF mulss xmm0, [eax+0x20]
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 002955D4 movss xmm1, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 002955D9 mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002955DE addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0xCu));  // 002955E2 movss xmm1, dword ptr [ecx+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002955E7 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002955EC addss xmm0, xmm1
    W32(c.edx + 0x14u, c.xmm[0].u[0]);  // 002955F0 movss [edx+0x14], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x20u));  // 002955F5 movss xmm0, dword ptr [ecx+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x20u));  // 002955FA mulss xmm0, [eax+0x20]
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 002955FF movss xmm1, dword ptr [ecx+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 00295604 mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295609 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 0029560D movss xmm1, dword ptr [ecx+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 00295612 mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295617 addss xmm0, xmm1
    W32(c.edx + 0x20u, c.xmm[0].u[0]);  // 0029561B movss [edx+0x20], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x28u));  // 00295620 movss xmm0, dword ptr [ecx+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 00295625 mulss xmm0, [eax+0x0C]
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 0029562A movss xmm1, dword ptr [ecx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 0029562F mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295633 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x2Cu));  // 00295637 movss xmm1, dword ptr [ecx+0x2C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 0029563C mulss xmm1, [eax+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295641 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x24u));  // 00295645 addss xmm0, [eax+0x24]
    W32(c.edx + 0x24u, c.xmm[0].u[0]);  // 0029564A movss [edx+0x24], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x2Cu));  // 0029564F movss xmm0, dword ptr [ecx+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x1Cu));  // 00295654 mulss xmm0, [eax+0x1C]
    LoadSS(c, 1, R32(c.ecx + 0x28u));  // 00295659 movss xmm1, dword ptr [ecx+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 0029565E mulss xmm1, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295663 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 00295667 movss xmm1, dword ptr [ecx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 0029566C mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295671 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x28u));  // 00295675 addss xmm0, [eax+0x28]
    W32(c.edx + 0x28u, c.xmm[0].u[0]);  // 0029567A movss [edx+0x28], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x2Cu));  // 0029567F movss xmm0, dword ptr [ecx+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x20u));  // 00295684 mulss xmm0, [eax+0x20]
    LoadSS(c, 1, R32(c.ecx + 0x28u));  // 00295689 movss xmm1, dword ptr [ecx+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 0029568E mulss xmm1, [eax+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00295693 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 00295697 movss xmm1, dword ptr [ecx+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 0029569C mulss xmm1, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002956A1 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x2Cu));  // 002956A5 addss xmm0, [eax+0x2C]
    W32(c.edx + 0x2Cu, c.xmm[0].u[0]);  // 002956AA movss [edx+0x2C], xmm0
    return Ret(c);  // 002956AF ret
}

// Vec2DistanceSquared (00295970): the 2D squared distance of eax and ecx in xmm0 (in: EAX, ECX)
void Vec2DistanceSquared(X86Context& c) {
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 00295970 movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);  // 00295975 subss xmm2, [ecx+0x04]
    LoadSS(c, 1, R32(c.eax));  // 0029597A movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);  // 0029597E subss xmm1, [ecx]
    c.xmm[0] = c.xmm[2];  // 00295982 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00295985 mulss xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 00295989 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0029598C mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00295990 addss xmm0, xmm2
    return Ret(c);  // 00295994 ret
}

// DistanceSquared (002959A0): the squared distance of eax and ecx in xmm0 (in: EAX, ECX)
void DistanceSquared(X86Context& c) {
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 002959A0 movss xmm3, dword ptr [eax+0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] - F(c.ecx + 0x8u);  // 002959A5 subss xmm3, [ecx+0x08]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 002959AA movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ecx + 0x4u);  // 002959AF subss xmm2, [ecx+0x04]
    LoadSS(c, 1, R32(c.eax));  // 002959B4 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx);  // 002959B8 subss xmm1, [ecx]
    c.xmm[0] = c.xmm[3];  // 002959BC movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002959BF mulss xmm0, xmm3
    c.xmm[3] = c.xmm[2];  // 002959C3 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002959C6 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002959CA movaps xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002959CD addss xmm0, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002959D1 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002959D5 addss xmm0, xmm2
    return Ret(c);  // 002959D9 ret
}

// ByteToDir (00295B40)
// ByteToDir: one of the 162 normals of the direction table (0x008d52d8) copied to out, 0 0 0 for a byte out of range
// (xmm0 cleared); eax and edx as the game leaves them
void ByteToDir(X86Context& c) {
    if (int32_t(c.eax) < 0) goto loc_00295B6C;  // 00295B42 jl 0x00295B6C
    if (int32_t(c.eax) >= int32_t(0xA2u)) goto loc_00295B6C;  // 00295B49 jnl 0x00295B6C
    c.eax = c.eax + c.eax * 2;  // 00295B4B lea eax, [eax+eax*2]
    c.eax = c.eax << 2u;  // 00295B4E shl eax, 0x02
    c.edx = R32(c.eax + 0x8D52D8u);  // 00295B51 mov edx, [eax+0x8D52D8]
    W32(c.ecx, c.edx);  // 00295B57 mov [ecx], edx
    c.edx = R32(c.eax + 0x8D52DCu);  // 00295B59 mov edx, [eax+0x8D52DC]
    W32(c.ecx + 0x4u, c.edx);  // 00295B5F mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8D52E0u);  // 00295B62 mov eax, [eax+0x8D52E0]
    W32(c.ecx + 0x8u, c.eax);  // 00295B68 mov [ecx+0x08], eax
    return Ret(c);  // 00295B6B ret
loc_00295B6C:
    c.xmm[0] = X86Xmm{};  // 00295B6C xorps xmm0, xmm0
    W32(c.ecx, c.xmm[0].u[0]);  // 00295B6F movss [ecx], xmm0
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 00295B73 movss [ecx+0x04], xmm0
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 00295B78 movss [ecx+0x08], xmm0
    return Ret(c);  // 00295B7D ret
}

// Rand_NextSeed (00295BE0): the seed at ecx times 0x10DCD plus 1 (in: ECX)
void Rand_NextSeed(X86Context& c) {
    c.eax = R32(c.ecx);  // 00295BE0 mov eax, [ecx]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x10DCDu));  // 00295BE2 imul eax, eax, 0x10DCD
    c.eax = c.eax + 1u;  // 00295BE8 inc eax
    W32(c.ecx, c.eax);  // 00295BE9 mov [ecx], eax
    return Ret(c);  // 00295BEB ret
}

// FS_Flush (00295BF0): (f in EAX): fflush of the handle's FILE.
void FS_Flush(X86Context& c) {
    c.eax = c.eax + c.eax * 8;  // 00295BF0 lea eax, [eax+eax*8]
    c.eax = c.eax << 5u;  // 00295BF3 shl eax, 0x05
    c.ecx = R32(c.eax + 0x9477A0u);  // 00295BF6 mov ecx, [eax+0x9477A0]
    Push(c, c.ecx);  // 00295BFC push ecx
    CallAt(c, 0x001EFEFE, 0x00295C02);  // 00295BFD call 0x001EFEFE
    c.ecx = Pop(c);  // 00295C02 pop ecx
    return Ret(c);  // 00295C03 ret
}

// FS_Tell (00295C10): the position of file eax: unztell in a pak file, else 0x1F062B on its handle (in: EAX)
void FS_Tell(X86Context& c) {
    c.eax = c.eax + c.eax * 8;  // 00295C10 lea eax, [eax+eax*8]
    c.eax = c.eax << 5u;  // 00295C13 shl eax, 0x05
    c.ecx = R32(c.eax + 0x9477B8u);  // 00295C16 mov ecx, [eax+0x9477B8]
    if (c.ecx != 0) {  // 00295C1E jz 0x00295C30
        c.eax = R32(c.eax + 0x9477A0u);  // 00295C20 mov eax, [eax+0x9477A0]
        Push(c, c.eax);  // 00295C26 push eax
        CallAt(c, 0x00057810, 0x00295C2C);  // 00295C27 call 0x00057810
        c.esp = c.esp + 0x4u;  // 00295C2C add esp, 0x04
        return Ret(c);  // 00295C2F ret
    }
    c.ecx = R32(c.eax + 0x9477A0u);  // 00295C30 mov ecx, [eax+0x9477A0]
    Push(c, c.ecx);  // 00295C36 push ecx
    CallAt(c, 0x001F062B, 0x00295C3C);  // 00295C37 call 0x001F062B
    c.esp = c.esp + 0x4u;  // 00295C3C add esp, 0x04
    return Ret(c);  // 00295C3F ret
}

// FS_ClearLoadStack (00295DF0): the open file load count (fs_loadStack, 0x940A0C) cleared
void FS_ClearLoadStack(X86Context& c) {
    W32(0x940A0Cu, 0x0u);  // 00295DF0 mov dword ptr [0x00940A0C], 0x00
    return Ret(c);  // 00295DFA ret
}

// FS_EmptyUnused_295EA0 (00295EA0)
void FS_EmptyUnused_295EA0(X86Context& c) {
    return Ret(c);  // 00295EA0 ret
}

// FS_GetHandleFile (00295F20): the file word of handle eax (288-byte entries at 0x9477A0) (in: EAX)
void FS_GetHandleFile(X86Context& c) {
    c.eax = c.eax + c.eax * 8;  // 00295F20 lea eax, [eax+eax*8]
    c.eax = c.eax << 5u;  // 00295F23 shl eax, 0x05
    c.eax = R32(c.eax + 0x9477A0u);  // 00295F26 mov eax, [eax+0x9477A0]
    return Ret(c);  // 00295F2C ret
}

// FS_GetLoadStack (00296020): the open file load count (fs_loadStack, 0x940A0C)
void FS_GetLoadStack(X86Context& c) {
    c.eax = R32(0x940A0Cu);  // 00296020 mov eax, [0x00940A0C]
    return Ret(c);  // 00296025 ret
}

// FS_EmptyUnused_296030 (00296030)
void FS_EmptyUnused_296030(X86Context& c) {
    return Ret(c);  // 00296030 ret
}

// FS_TouchFile_f (002A2440): console command (exactly one argument) that sets 0x00940280 and opens and closes the
// named file: Q3's FS_TouchFile_f.
void FS_TouchFile_f(X86Context& c) {
    Push(c, c.ecx);  // 002A2440 push ecx
    if (R32(0x934248u) != 0x2u) goto loc_002A247D;  // 002A2448 jnz 0x002A247D
    c.ecx = R32(0x92DF94u);  // 002A244A mov ecx, [0x0092DF94]
    Push(c, 0x0u);  // 002A2450 push 0x00
    Push(c, 0x0u);  // 002A2452 push 0x00
    c.eax = c.esp + 0x8u;  // 002A2454 lea eax, [esp+0x08]
    Push(c, c.eax);  // 002A2458 push eax
    Push(c, c.ecx);  // 002A2459 push ecx
    W32(0x940280u, 0x1u);  // 002A245A mov dword ptr [0x00940280], 0x01
    CallAt(c, 0x0029CDE0, 0x002A2469);  // 002A2464 call 0x0029CDE0
    c.eax = R32(c.esp + 0x10u);  // 002A2469 mov eax, [esp+0x10]
    c.esp = c.esp + 0x10u;  // 002A246D add esp, 0x10
    if (c.eax == 0) goto loc_002A247D;  // 002A2472 jz 0x002A247D
    Push(c, c.eax);  // 002A2474 push eax
    CallAt(c, 0x00297D70, 0x002A247A);  // 002A2475 call 0x00297D70
    c.esp = c.esp + 0x4u;  // 002A247A add esp, 0x04
loc_002A247D:
    c.ecx = Pop(c);  // 002A247D pop ecx
    return Ret(c);  // 002A247E ret
}

// MatrixToAngles (002A26A0)
// MatrixToAngles and AxisToAngles: the angles of a rotation's axes (the forward axis at m, the left axis at
// m + left): pitch and yaw from the forward axis (vectoangles 0x002a0850), then the roll from the left axis turned
// back by the yaw and the pitch (FastSinCos of each in radians, x87, as the game passes them through its frame) and
// its pitch (vectopitch 0x002a0ea0, in xmm0), flipped through 180 when the turned axis points down. eax, ecx and edx
// as vectopitch leaves them
void MatrixToAngles(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x1Cu;  // 002A26A0 sub esp, 0x1C
    Push(c, c.esi);  // 002A26A3 push esi
    Push(c, c.edi);  // 002A26A4 push edi
    c.edi = c.eax;  // 002A26A5 mov edi, eax
    c.esi = c.ecx;  // 002A26A7 mov esi, ecx
    CallAt(c, 0x002A0850, 0x002A26AE);  // 002A26A9 call 0x002A0850
    x87_push(c, double(F(c.edi + 0x4u)));  // 002A26AE fld [edi+0x04]
    { ST(c, 0) = -ST(c, 0); }  // 002A26B1 fchs
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 002A26B3 movss xmm0, dword ptr [esi+0x10]
    { uint32_t ea = (uint32_t)(0x83ED00u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A26B8 fmul [0x0083ED00]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002A26BE movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esi + 0x14u));  // 002A26C4 movss xmm0, dword ptr [esi+0x14]
    { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A26C9 fdiv [0x0083EB60]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002A26CF movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 002A26D5 movss xmm0, dword ptr [esi+0x18]
    c.ecx = c.esp + 0xCu;  // 002A26DA lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A26DE movss [esp+0x20], xmm0
    FstpF(c, c.esp + 0x8u);  // 002A26E4 fstp [esp+0x08]
    c.eax = R32(c.esp + 0x8u);  // 002A26E8 mov eax, [esp+0x08]
    Push(c, c.eax);  // 002A26EC push eax
    c.eax = c.esp + 0x14u;  // 002A26ED lea eax, [esp+0x14]
    CallAt(c, 0x000110F0, 0x002A26F6);  // 002A26F1 call 0x000110F0
    x87_push(c, double(F(c.edi)));  // 002A26F6 fld [edi]
    { ST(c, 0) = -ST(c, 0); }  // 002A26F8 fchs
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002A26FA movss xmm0, dword ptr [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83ED00u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2700 fmul [0x0083ED00]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 002A2706 movss xmm2, dword ptr [esp+0x14]
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 002A270C movss xmm4, dword ptr [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2712 fdiv [0x0083EB60]
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 002A2718 movss xmm3, dword ptr [esp+0x1C]
    c.xmm[1] = c.xmm[0];  // 002A271E movaps xmm1, xmm0
    c.xmm[5] = c.xmm[2];  // 002A2721 movaps xmm5, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A2724 mulss xmm1, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 002A2728 mulss xmm5, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A272C mulss xmm0, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002A2730 mulss xmm2, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 002A2734 subss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A2738 addss xmm0, xmm2
    c.eax = c.esp + 0x14u;  // 002A273C lea eax, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002A2740 movss [esp+0x18], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A2746 movss [esp+0x20], xmm0
    FstpF(c, c.esp + 0xCu);  // 002A274C fstp [esp+0x0C]
    c.ecx = R32(c.esp + 0xCu);  // 002A2750 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002A2754 push ecx
    c.ecx = c.esp + 0x14u;  // 002A2755 lea ecx, [esp+0x14]
    CallAt(c, 0x000110F0, 0x002A275E);  // 002A2759 call 0x000110F0
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 002A275E movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 002A2764 movss xmm3, dword ptr [esp+0x18]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 002A276A movss xmm2, dword ptr [esp+0x28]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002A2770 movss xmm0, dword ptr [esp+0x14]
    c.xmm[4] = c.xmm[1];  // 002A2776 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002A2779 mulss xmm4, xmm0
    c.xmm[5] = c.xmm[3];  // 002A277D movaps xmm5, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 002A2780 mulss xmm5, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A2784 mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A2788 mulss xmm1, xmm3
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002A278C addss xmm4, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002A2790 subss xmm0, xmm1
    c.esp = c.esp + 0x8u;  // 002A2794 add esp, 0x08
    c.esi = c.esp + 0x18u;  // 002A2797 lea esi, [esp+0x18]
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 002A279B movss [esp+0x18], xmm4
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A27A1 movss [esp+0x20], xmm0
    CallAt(c, 0x002A0EA0, 0x002A27AC);  // 002A27A7 call 0x002A0EA0
    c.xmm[1] = X86Xmm{};  // 002A27AC xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp + 0x1Cu)) {  // 002A27B4 jbe 0x002A27DA
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        LoadSS(c, 1, R32(0x83EB60u));  // 002A27B9 movss xmm1, dword ptr [0x0083EB60]
        if (!(fa > fb)) {  // 002A27C1 jnbe 0x002A27CB
            LoadSS(c, 1, R32(0x83EBD0u));  // 002A27C3 movss xmm1, dword ptr [0x0083EBD0]
        }
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A27CB addss xmm1, xmm0
        W32(c.edi + 0x8u, c.xmm[1].u[0]);  // 002A27CF movss [edi+0x08], xmm1
        c.edi = Pop(c);  // 002A27D4 pop edi
        c.esi = Pop(c);  // 002A27D5 pop esi
        c.esp = c.esp + 0x1Cu;  // 002A27D6 add esp, 0x1C
        return Ret(c);  // 002A27D9 ret
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A27DA subss xmm1, xmm0
    W32(c.edi + 0x8u, c.xmm[1].u[0]);  // 002A27DE movss [edi+0x08], xmm1
    c.edi = Pop(c);  // 002A27E3 pop edi
    c.esi = Pop(c);  // 002A27E4 pop esi
    c.esp = c.esp + 0x1Cu;  // 002A27E5 add esp, 0x1C
    return Ret(c);  // 002A27E8 ret
}

// MatrixToAngles_002A27F0 (002A27F0)
// MatrixToAngles and AxisToAngles: the angles of a rotation's axes (the forward axis at m, the left axis at
// m + left): pitch and yaw from the forward axis (vectoangles 0x002a0850), then the roll from the left axis turned
// back by the yaw and the pitch (FastSinCos of each in radians, x87, as the game passes them through its frame) and
// its pitch (vectopitch 0x002a0ea0, in xmm0), flipped through 180 when the turned axis points down. eax, ecx and edx
// as vectopitch leaves them
void MatrixToAngles_002A27F0(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x1Cu;  // 002A27F0 sub esp, 0x1C
    Push(c, c.esi);  // 002A27F3 push esi
    Push(c, c.edi);  // 002A27F4 push edi
    c.edi = c.eax;  // 002A27F5 mov edi, eax
    c.esi = c.ecx;  // 002A27F7 mov esi, ecx
    CallAt(c, 0x002A0850, 0x002A27FE);  // 002A27F9 call 0x002A0850
    x87_push(c, double(F(c.edi + 0x4u)));  // 002A27FE fld [edi+0x04]
    { ST(c, 0) = -ST(c, 0); }  // 002A2801 fchs
    LoadSS(c, 0, R32(c.esi + 0xCu));  // 002A2803 movss xmm0, dword ptr [esi+0x0C]
    { uint32_t ea = (uint32_t)(0x83ED00u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2808 fmul [0x0083ED00]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002A280E movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 002A2814 movss xmm0, dword ptr [esi+0x10]
    { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2819 fdiv [0x0083EB60]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002A281F movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.esi + 0x14u));  // 002A2825 movss xmm0, dword ptr [esi+0x14]
    c.ecx = c.esp + 0xCu;  // 002A282A lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A282E movss [esp+0x20], xmm0
    FstpF(c, c.esp + 0x8u);  // 002A2834 fstp [esp+0x08]
    c.eax = R32(c.esp + 0x8u);  // 002A2838 mov eax, [esp+0x08]
    Push(c, c.eax);  // 002A283C push eax
    c.eax = c.esp + 0x14u;  // 002A283D lea eax, [esp+0x14]
    CallAt(c, 0x000110F0, 0x002A2846);  // 002A2841 call 0x000110F0
    x87_push(c, double(F(c.edi)));  // 002A2846 fld [edi]
    { ST(c, 0) = -ST(c, 0); }  // 002A2848 fchs
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002A284A movss xmm0, dword ptr [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83ED00u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2850 fmul [0x0083ED00]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 002A2856 movss xmm2, dword ptr [esp+0x14]
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 002A285C movss xmm4, dword ptr [esp+0x20]
    { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2862 fdiv [0x0083EB60]
    LoadSS(c, 3, R32(c.esp + 0x1Cu));  // 002A2868 movss xmm3, dword ptr [esp+0x1C]
    c.xmm[1] = c.xmm[0];  // 002A286E movaps xmm1, xmm0
    c.xmm[5] = c.xmm[2];  // 002A2871 movaps xmm5, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A2874 mulss xmm1, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 002A2878 mulss xmm5, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A287C mulss xmm0, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002A2880 mulss xmm2, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[5].f[0];  // 002A2884 subss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A2888 addss xmm0, xmm2
    c.eax = c.esp + 0x14u;  // 002A288C lea eax, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002A2890 movss [esp+0x18], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A2896 movss [esp+0x20], xmm0
    FstpF(c, c.esp + 0xCu);  // 002A289C fstp [esp+0x0C]
    c.ecx = R32(c.esp + 0xCu);  // 002A28A0 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002A28A4 push ecx
    c.ecx = c.esp + 0x14u;  // 002A28A5 lea ecx, [esp+0x14]
    CallAt(c, 0x000110F0, 0x002A28AE);  // 002A28A9 call 0x000110F0
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 002A28AE movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 002A28B4 movss xmm3, dword ptr [esp+0x18]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 002A28BA movss xmm2, dword ptr [esp+0x28]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002A28C0 movss xmm0, dword ptr [esp+0x14]
    c.xmm[4] = c.xmm[1];  // 002A28C6 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002A28C9 mulss xmm4, xmm0
    c.xmm[5] = c.xmm[3];  // 002A28CD movaps xmm5, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 002A28D0 mulss xmm5, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A28D4 mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A28D8 mulss xmm1, xmm3
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002A28DC addss xmm4, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002A28E0 subss xmm0, xmm1
    c.esp = c.esp + 0x8u;  // 002A28E4 add esp, 0x08
    c.esi = c.esp + 0x18u;  // 002A28E7 lea esi, [esp+0x18]
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 002A28EB movss [esp+0x18], xmm4
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002A28F1 movss [esp+0x20], xmm0
    CallAt(c, 0x002A0EA0, 0x002A28FC);  // 002A28F7 call 0x002A0EA0
    c.xmm[1] = X86Xmm{};  // 002A28FC xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp + 0x1Cu)) {  // 002A2904 jbe 0x002A292A
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        LoadSS(c, 1, R32(0x83EB60u));  // 002A2909 movss xmm1, dword ptr [0x0083EB60]
        if (!(fa > fb)) {  // 002A2911 jnbe 0x002A291B
            LoadSS(c, 1, R32(0x83EBD0u));  // 002A2913 movss xmm1, dword ptr [0x0083EBD0]
        }
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A291B addss xmm1, xmm0
        W32(c.edi + 0x8u, c.xmm[1].u[0]);  // 002A291F movss [edi+0x08], xmm1
        c.edi = Pop(c);  // 002A2924 pop edi
        c.esi = Pop(c);  // 002A2925 pop esi
        c.esp = c.esp + 0x1Cu;  // 002A2926 add esp, 0x1C
        return Ret(c);  // 002A2929 ret
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A292A subss xmm1, xmm0
    W32(c.edi + 0x8u, c.xmm[1].u[0]);  // 002A292E movss [edi+0x08], xmm1
    c.edi = Pop(c);  // 002A2933 pop edi
    c.esi = Pop(c);  // 002A2934 pop esi
    c.esp = c.esp + 0x1Cu;  // 002A2935 add esp, 0x1C
    return Ret(c);  // 002A2938 ret
}

// vectoangles_ToOut (002A2C40)
// vectoangles_ToOut: vectoangles (0x002a0850: the vector in esi, passed on, the angles through edi) into the game's
// frame local at its esp, then copied to out; xmm0 the last angle (movss), eax, ecx and edx as vectoangles leaves them
void vectoangles_ToOut(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 002A2C40 sub esp, 0x0C
    Push(c, c.ebx);  // 002A2C43 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 002A2C44 mov ebx, [esp+0x14]
    Push(c, c.edi);  // 002A2C48 push edi
    c.edi = c.esp + 0x8u;  // 002A2C49 lea edi, [esp+0x08]
    CallAt(c, 0x002A0850, 0x002A2C52);  // 002A2C4D call 0x002A0850
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002A2C52 movss xmm0, dword ptr [esp+0x08]
    W32(c.ebx, c.xmm[0].u[0]);  // 002A2C58 movss [ebx], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002A2C5C movss xmm0, dword ptr [esp+0x0C]
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 002A2C62 movss [ebx+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002A2C67 movss xmm0, dword ptr [esp+0x10]
    c.edi = Pop(c);  // 002A2C6D pop edi
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 002A2C6E movss [ebx+0x08], xmm0
    c.ebx = Pop(c);  // 002A2C73 pop ebx
    c.esp = c.esp + 0xCu;  // 002A2C74 add esp, 0x0C
    return Ret(c);  // 002A2C77 ret
}

// Vec3NormalizeSimd (002A3180)
// Vec3NormalizeSimd: an aligned vector divided by its length (all four lanes), left alone when the length is 0; the
// length in xmm0 (the game's stack frame written as it does)
void Vec3NormalizeSimd(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002A3180 push ebp
    c.ebp = c.esp;  // 002A3181 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002A3183 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 002A3186 sub esp, 0x20
    c.xmm[2] = M128(c.ecx);  // 002A3189 movaps xmm2, [ecx]
    c.xmm[0] = c.xmm[2];  // 002A318C movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 002A318F mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 002A3192 movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 002A3195 movaps xmm3, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002A3198 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002A319C shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002A31A0 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A31A4 addss xmm0, xmm1
    c.xmm[1] = M128(0x82E680u);  // 002A31A8 movaps xmm1, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    M128(c.esp + 0x10u) = c.xmm[0];  // 002A31B2 movaps [esp+0x10], xmm0
    if (!((fa < fb || fa > fb))) {  // 002A31B7 jnz 0x002A31DE
        c.eax = R32(c.esp + 0x10u);  // 002A31B9 mov eax, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 002A31BD mov edx, [esp+0x14]
        W32(c.esp, c.eax);  // 002A31C1 mov [esp], eax
        c.eax = R32(c.esp + 0x18u);  // 002A31C4 mov eax, [esp+0x18]
        W32(c.esp + 0x4u, c.edx);  // 002A31C8 mov [esp+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 002A31CC mov edx, [esp+0x1C]
        W32(c.esp + 0x8u, c.eax);  // 002A31D0 mov [esp+0x08], eax
        W32(c.esp + 0xCu, c.edx);  // 002A31D4 mov [esp+0x0C], edx
        c.xmm[1] = M128(c.esp);  // 002A31D8 movaps xmm1, [esp]
        goto loc_002A321B;  // 002A31DC jmp 0x002A321B
    }
    c.xmm[3] = M128(0x82E670u);  // 002A31DE movaps xmm3, [0x0082E670]
    M128(c.esp + 0x10u) = c.xmm[0];  // 002A31E5 movaps [esp+0x10], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 002A31EA rsqrtss xmm1, xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002A31EE movss [esp+0x10], xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 002A31F4 movaps xmm1, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A31F9 mulss xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 002A31FD movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002A3200 mulss xmm4, xmm1
    c.xmm[1] = M128(0x82E660u);  // 002A3204 movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 002A320B subss xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A320F mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A3213 mulss xmm1, xmm3
    M128(c.esp) = c.xmm[1];  // 002A3217 movaps [esp], xmm1
loc_002A321B:
    LoadSS(c, 0, R32(c.esp));  // 002A321B movss xmm0, dword ptr [esp]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002A3227 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002A322B jnp 0x002A323A
        c.xmm[3] = c.xmm[1];  // 002A322D movaps xmm3, xmm1
        ShufPs(c.xmm[3], c.xmm[1], 0x00u);  // 002A3230 shufps xmm3, xmm1, 0x00
        DivPs(c.xmm[2], c.xmm[3]);  // 002A3234 divps xmm2, xmm3
        M128(c.ecx) = c.xmm[2];  // 002A3237 movaps [ecx], xmm2
    }
    c.esp = c.ebp;  // 002A323A mov esp, ebp
    c.ebp = Pop(c);  // 002A323C pop ebp
    return Ret(c);  // 002A323D ret
}

// FS_InitFilesystem (002A3490): Q3's FS_InitFilesystem: the startup variables fs_cdpath, fs_basepath, fs_homepath,
// fs_game, fs_copyfiles, fs_restrict, fs_usewolf and cl_language taken, the localisation cvars made (Loc_InitCvars),
// the file system started (0x2A1C50), default.cfg checked (an error when missing), and the last valid base and game
// paths kept (0x940360, 0x947718)
void FS_InitFilesystem(X86Context& c) {
    Push(c, 0x837EC0u);  // 002A3490 push 0x837EC0
    CallAt(c, 0x0029E930, 0x002A349A);  // 002A3495 call 0x0029E930
    Push(c, 0x837EB4u);  // 002A349A push 0x837EB4
    CallAt(c, 0x0029E930, 0x002A34A4);  // 002A349F call 0x0029E930
    Push(c, 0x837E9Cu);  // 002A34A4 push 0x837E9C
    CallAt(c, 0x0029E930, 0x002A34AE);  // 002A34A9 call 0x0029E930
    Push(c, 0x837E94u);  // 002A34AE push 0x837E94
    CallAt(c, 0x0029E930, 0x002A34B8);  // 002A34B3 call 0x0029E930
    Push(c, 0x837ECCu);  // 002A34B8 push 0x837ECC
    CallAt(c, 0x0029E930, 0x002A34C2);  // 002A34BD call 0x0029E930
    Push(c, 0x837E88u);  // 002A34C2 push 0x837E88
    CallAt(c, 0x0029E930, 0x002A34CC);  // 002A34C7 call 0x0029E930
    Push(c, 0x837E68u);  // 002A34CC push 0x837E68
    CallAt(c, 0x0029E930, 0x002A34D6);  // 002A34D1 call 0x0029E930
    Push(c, 0x83349Cu);  // 002A34D6 push 0x83349C
    CallAt(c, 0x0029E930, 0x002A34E0);  // 002A34DB call 0x0029E930
    CallAt(c, 0x002C5BB0, 0x002A34E5);  // 002A34E0 call 0x002C5BB0
    Push(c, 0x82DFEBu);  // 002A34E5 push 0x82DFEB
    CallAt(c, 0x002A1C50, 0x002A34EF);  // 002A34EA call 0x002A1C50
    Push(c, 0x0u);  // 002A34EF push 0x00
    Push(c, 0x837E5Cu);  // 002A34F1 push 0x837E5C
    CallAt(c, 0x002A1FD0, 0x002A34FB);  // 002A34F6 call 0x002A1FD0
    c.esp = c.esp + 0x2Cu;  // 002A34FB add esp, 0x2C
    if (int32_t(c.eax) <= 0) {  // 002A3500 jnle 0x002A3516
        Push(c, 0x837E5Cu);  // 002A3502 push 0x837E5C
        Push(c, 0x837E10u);  // 002A3507 push 0x837E10
        Push(c, 0x0u);  // 002A350C push 0x00
        CallAt(c, 0x002938F0, 0x002A3513);  // 002A350E call 0x002938F0
        c.esp = c.esp + 0xCu;  // 002A3513 add esp, 0x0C
    }
    c.eax = R32(0x9403E4u);  // 002A3516 mov eax, [0x009403E4]
    c.ecx = R32(c.eax + 0x4u);  // 002A351B mov ecx, [eax+0x04]
    Push(c, c.edi);  // 002A351E push edi
    Push(c, 0x7Fu);  // 002A351F push 0x7F
    Push(c, c.ecx);  // 002A3521 push ecx
    Push(c, 0x940360u);  // 002A3522 push 0x940360
    CallAt(c, 0x001EED80, 0x002A352C);  // 002A3527 call 0x001EED80
    c.edx = R32(0x940A08u);  // 002A352C mov edx, [0x00940A08]
    W8(0x9403DFu, uint8_t(0x0u));  // 002A3532 mov byte ptr [0x009403DF], 0x00
    c.eax = R32(c.edx + 0x4u);  // 002A3539 mov eax, [edx+0x04]
    Push(c, 0x7Fu);  // 002A353C push 0x7F
    Push(c, c.eax);  // 002A353E push eax
    Push(c, 0x947718u);  // 002A353F push 0x947718
    CallAt(c, 0x001EED80, 0x002A3549);  // 002A3544 call 0x001EED80
    c.ecx = 0x20u;  // 002A3549 mov ecx, 0x20
    c.eax = 0u;  // 002A354E xor eax, eax
    c.edi = 0x940200u;  // 002A3550 mov edi, 0x940200
    c.esp = c.esp + 0x18u;  // 002A3555 add esp, 0x18
    x86_rep_stos(c, kernel::g_base, 4);  // 002A3558 rep stosd
    W8(0x947797u, uint8_t(0x0u));  // 002A355A mov byte ptr [0x00947797], 0x00
    c.edi = Pop(c);  // 002A3561 pop edi
    return Ret(c);  // 002A3562 ret
}

// AnglesToAxisLeft (002A45B0)
// AnglesToAxisLeft: angles made into an axis by AngleVectors (forward, right into the game's frame, up), the axis's
// second row the right vector negated (0 - each); xmm0 and xmm1 hold the last two negations as the game leaves them,
// eax, ecx and edx as AngleVectors leaves them
void AnglesToAxisLeft(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 002A45B0 sub esp, 0x0C
    Push(c, c.ebx);  // 002A45B3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 002A45B4 mov ebx, [esp+0x14]
    Push(c, c.esi);  // 002A45B8 push esi
    Push(c, c.edi);  // 002A45B9 push edi
    Push(c, c.ebx);  // 002A45BA push ebx
    c.esi = c.ebx + 0x18u;  // 002A45BB lea esi, [ebx+0x18]
    Push(c, c.eax);  // 002A45BE push eax
    c.edi = c.esp + 0x14u;  // 002A45BF lea edi, [esp+0x14]
    CallAt(c, 0x002A2AF0, 0x002A45C8);  // 002A45C3 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 002A45C8 xorps xmm0, xmm0
    c.esp = c.esp + 0x8u;  // 002A45CB add esp, 0x08
    c.xmm[1] = c.xmm[0];  // 002A45CE movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xCu);  // 002A45D1 subss xmm1, [esp+0x0C]
    W32(c.ebx + 0xCu, c.xmm[1].u[0]);  // 002A45D7 movss [ebx+0x0C], xmm1
    c.edi = Pop(c);  // 002A45DC pop edi
    c.xmm[1] = c.xmm[0];  // 002A45DD movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xCu);  // 002A45E0 subss xmm1, [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 002A45E6 subss xmm0, [esp+0x10]
    c.esi = Pop(c);  // 002A45EC pop esi
    W32(c.ebx + 0x10u, c.xmm[1].u[0]);  // 002A45ED movss [ebx+0x10], xmm1
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);  // 002A45F2 movss [ebx+0x14], xmm0
    c.ebx = Pop(c);  // 002A45F7 pop ebx
    c.esp = c.esp + 0xCu;  // 002A45F8 add esp, 0x0C
    return Ret(c);  // 002A45FB ret
}

// AnglesToAxisLeft_002A4610 (002A4610)
// AnglesToAxisLeft: angles made into an axis by AngleVectors (forward, right into the game's frame, up), the axis's
// second row the right vector negated (0 - each); xmm0 and xmm1 hold the last two negations as the game leaves them,
// eax, ecx and edx as AngleVectors leaves them
void AnglesToAxisLeft_002A4610(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 002A4610 sub esp, 0x0C
    Push(c, c.ebx);  // 002A4613 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 002A4614 mov ebx, [esp+0x14]
    Push(c, c.esi);  // 002A4618 push esi
    Push(c, c.edi);  // 002A4619 push edi
    Push(c, c.ebx);  // 002A461A push ebx
    c.esi = c.ebx + 0x18u;  // 002A461B lea esi, [ebx+0x18]
    Push(c, c.eax);  // 002A461E push eax
    c.edi = c.esp + 0x14u;  // 002A461F lea edi, [esp+0x14]
    CallAt(c, 0x002A2AF0, 0x002A4628);  // 002A4623 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 002A4628 xorps xmm0, xmm0
    c.esp = c.esp + 0x8u;  // 002A462B add esp, 0x08
    c.xmm[1] = c.xmm[0];  // 002A462E movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xCu);  // 002A4631 subss xmm1, [esp+0x0C]
    W32(c.ebx + 0xCu, c.xmm[1].u[0]);  // 002A4637 movss [ebx+0x0C], xmm1
    c.edi = Pop(c);  // 002A463C pop edi
    c.xmm[1] = c.xmm[0];  // 002A463D movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xCu);  // 002A4640 subss xmm1, [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 002A4646 subss xmm0, [esp+0x10]
    c.esi = Pop(c);  // 002A464C pop esi
    W32(c.ebx + 0x10u, c.xmm[1].u[0]);  // 002A464D movss [ebx+0x10], xmm1
    W32(c.ebx + 0x14u, c.xmm[0].u[0]);  // 002A4652 movss [ebx+0x14], xmm0
    c.ebx = Pop(c);  // 002A4657 pop ebx
    c.esp = c.esp + 0xCu;  // 002A4658 add esp, 0x0C
    return Ret(c);  // 002A465B ret
}

// SpgManager_Construct (002B6FC0)
// SpgManager_Construct: the spg manager registered, its vtable, its 0x20 slots of 0xc bytes emptied (id -1, data 0),
// and its unload function set. ecx past the last slot, edx 0
void SpgManager_Construct(X86Context& c) {
    W32(c.eax, 0x838220u);  // 002B6FC0 mov dword ptr [eax], 0x838220
    c.ecx = R32(0x9719F8u);  // 002B6FC6 mov ecx, [0x009719F8]
    if (int32_t(c.ecx) < int32_t(0x14u)) {  // 002B6FCF jnl 0x002B6FDE
        W32(c.ecx * 4 + 0x9719FCu, c.eax);  // 002B6FD1 mov [ecx*4+0x9719FC], eax
        W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 002B6FD8 inc [0x009719F8]
    }
    W32(c.eax, 0x832660u);  // 002B6FDE mov dword ptr [eax], 0x832660
    c.ecx = c.eax + 0x4u;  // 002B6FE4 lea ecx, [eax+0x04]
    c.edx = 0x20u;  // 002B6FE7 mov edx, 0x20
    // 002B6FEC lea esp, [esp] (filler)
loc_002B6FF0:
    W32(c.ecx, 0xFFFFFFFFu);  // 002B6FF0 mov dword ptr [ecx], 0xFFFFFFFF
    W32(c.ecx + 0x8u, 0x0u);  // 002B6FF6 mov dword ptr [ecx+0x08], 0x00
    c.ecx = c.ecx + 0xCu;  // 002B6FFD add ecx, 0x0C
    c.edx = c.edx - 1u;  // 002B7000 dec edx
    if (c.edx != 0) goto loc_002B6FF0;  // 002B7001 jnz 0x002B6FF0
    W32(0x909940u, 0x2AE1B0u);  // 002B7003 mov dword ptr [0x00909940], 0x2AE1B0
    return Ret(c);  // 002B700D ret
}

// Loc_InitCvars (002C5BB0)
// Loc_InitCvars: the localization cvars (Cvar_Get 0x29c2d0 of a name, a value and flags; each call's arguments left
// on the stack below the one before, as the game pushes them): the language (0x83349c, kept at 0x93f7fc, and fetched
// once more at the end, its answer dropped) and four more (kept at 0x92efe8, 0x929b4c, 0x93f804, 0x927b2c). Double-byte
// text (0x93e750) is on for a language of 8 to 12. eax the language, ecx and edx as the last Cvar_Get leaves them
void Loc_InitCvars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0x21u);  // 002C5BB0 push 0x21
    Push(c, 0x82E098u);  // 002C5BB2 push 0x82E098
    Push(c, 0x83349Cu);  // 002C5BB7 push 0x83349C
    CallAt(c, 0x0029C2D0, 0x002C5BC1);  // 002C5BBC call 0x0029C2D0
    Push(c, 0x0u);  // 002C5BC1 push 0x00
    Push(c, 0x82E098u);  // 002C5BC3 push 0x82E098
    Push(c, 0x833484u);  // 002C5BC8 push 0x833484
    W32(0x93F7FCu, c.eax);  // 002C5BCD mov [0x0093F7FC], eax
    CallAt(c, 0x0029C2D0, 0x002C5BD7);  // 002C5BD2 call 0x0029C2D0
    Push(c, 0x20u);  // 002C5BD7 push 0x20
    Push(c, 0x82E058u);  // 002C5BD9 push 0x82E058
    Push(c, 0x83346Cu);  // 002C5BDE push 0x83346C
    W32(0x92EFE8u, c.eax);  // 002C5BE3 mov [0x0092EFE8], eax
    CallAt(c, 0x0029C2D0, 0x002C5BED);  // 002C5BE8 call 0x0029C2D0
    Push(c, 0x0u);  // 002C5BED push 0x00
    Push(c, 0x82E098u);  // 002C5BEF push 0x82E098
    Push(c, 0x833458u);  // 002C5BF4 push 0x833458
    W32(0x929B4Cu, c.eax);  // 002C5BF9 mov [0x00929B4C], eax
    CallAt(c, 0x0029C2D0, 0x002C5C03);  // 002C5BFE call 0x0029C2D0
    Push(c, 0x0u);  // 002C5C03 push 0x00
    Push(c, 0x82E098u);  // 002C5C05 push 0x82E098
    Push(c, 0x83343Cu);  // 002C5C0A push 0x83343C
    W32(0x93F804u, c.eax);  // 002C5C0F mov [0x0093F804], eax
    CallAt(c, 0x0029C2D0, 0x002C5C19);  // 002C5C14 call 0x0029C2D0
    Push(c, 0x21u);  // 002C5C19 push 0x21
    Push(c, 0x82E098u);  // 002C5C1B push 0x82E098
    Push(c, 0x83349Cu);  // 002C5C20 push 0x83349C
    W32(0x927B2Cu, c.eax);  // 002C5C25 mov [0x00927B2C], eax
    CallAt(c, 0x0029C2D0, 0x002C5C2F);  // 002C5C2A call 0x0029C2D0
    c.eax = R32(0x93F7FCu);  // 002C5C2F mov eax, [0x0093F7FC]
    c.eax = R32(c.eax + 0x20u);  // 002C5C34 mov eax, [eax+0x20]
    c.esp = c.esp + 0x48u;  // 002C5C37 add esp, 0x48
    if (int32_t(c.eax) >= int32_t(0x8u)) {  // 002C5C3D jl 0x002C5C4E
        ua = c.eax; ub = 0xCu;
        W32(0x93E750u, 0x1u);  // 002C5C42 mov dword ptr [0x0093E750], 0x01
        if (int32_t(ua) <= int32_t(ub)) goto loc_002C5C58;  // 002C5C4C jle 0x002C5C58
    }
    W32(0x93E750u, 0x0u);  // 002C5C4E mov dword ptr [0x0093E750], 0x00
loc_002C5C58:
    return Ret(c);  // 002C5C58 ret
}

// Save_CheckVersion (0030C240)
// Save_CheckVersion: whether a save's header (edi) is this game's: its first 0x19 characters against the magic
// (0x0082ab00 when 0x0095e7f8 is set, else 0x0082aaf8; the C library's strncmp, called with the game's registers),
// then its version (+0x3c0) against the game's (0x000d0c80); al 1 when both match. eax, ecx and edx as the game's
// compares leave them
void Save_CheckVersion(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95E7F8u)));  // 0030C240 mov al, byte ptr [0x0095E7F8]
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 0030C247 push ebx
    Push(c, c.esi);  // 0030C248 push esi
    Push(c, 0x19u);  // 0030C249 push 0x19
    if (ua == 0) goto loc_0030C298;  // 0030C24B jz 0x0030C298
    Push(c, 0x82AB00u);  // 0030C24D push 0x82AB00
    Push(c, c.edi);  // 0030C252 push edi
    CallAt(c, 0x001EEAF0, 0x0030C258);  // 0030C253 call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 0030C258 add esp, 0x0C
    if (c.eax != 0) goto loc_0030C2ED;  // 0030C25D jnz 0x0030C2ED
    CallAt(c, 0x000D0C80, 0x0030C268);  // 0030C263 call 0x000D0C80
    c.esi = c.eax;  // 0030C268 mov esi, eax
    c.ecx = c.edi + 0x3C0u;  // 0030C26A lea ecx, [edi+0x3C0]
loc_0030C270:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0030C270 mov dl, byte ptr [ecx]
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 0030C272 mov bl, byte ptr [esi]
    SetLow8(c.eax, (c.edx & 0xFF));  // 0030C274 mov al, dl
    fa = (c.edx & 0xFF); fb = (c.ebx & 0xFF);  // 0030C276 cmp dl, bl
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_0030C2DF;  // 0030C278 jnz 0x0030C2DF
    if ((c.eax & 0xFF) != 0) {  // 0030C27C jz 0x0030C294
        SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 0030C27E mov dl, byte ptr [ecx+0x01]
        SetLow8(c.ebx, uint32_t(R8(c.esi + 0x1u)));  // 0030C281 mov bl, byte ptr [esi+0x01]
        SetLow8(c.eax, (c.edx & 0xFF));  // 0030C284 mov al, dl
        fa = (c.edx & 0xFF); fb = (c.ebx & 0xFF);  // 0030C286 cmp dl, bl
        if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_0030C2DF;  // 0030C288 jnz 0x0030C2DF
        c.ecx = c.ecx + 0x2u;  // 0030C28A add ecx, 0x02
        c.esi = c.esi + 0x2u;  // 0030C28D add esi, 0x02
        if ((c.eax & 0xFF) != 0) goto loc_0030C270;  // 0030C292 jnz 0x0030C270
    }
    c.eax = 0u;  // 0030C294 xor eax, eax
    goto loc_0030C2E4;  // 0030C296 jmp 0x0030C2E4
loc_0030C298:
    Push(c, 0x82AAF8u);  // 0030C298 push 0x82AAF8
    Push(c, c.edi);  // 0030C29D push edi
    CallAt(c, 0x001EEAF0, 0x0030C2A3);  // 0030C29E call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 0030C2A3 add esp, 0x0C
    if (c.eax != 0) goto loc_0030C2ED;  // 0030C2A8 jnz 0x0030C2ED
    CallAt(c, 0x000D0C80, 0x0030C2AF);  // 0030C2AA call 0x000D0C80
    c.esi = c.eax;  // 0030C2AF mov esi, eax
    c.ecx = c.edi + 0x3C0u;  // 0030C2B1 lea ecx, [edi+0x3C0]
loc_0030C2B7:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 0030C2B7 mov dl, byte ptr [ecx]
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 0030C2B9 mov bl, byte ptr [esi]
    SetLow8(c.eax, (c.edx & 0xFF));  // 0030C2BB mov al, dl
    fa = (c.edx & 0xFF); fb = (c.ebx & 0xFF);  // 0030C2BD cmp dl, bl
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_0030C2DF;  // 0030C2BF jnz 0x0030C2DF
    if ((c.eax & 0xFF) != 0) {  // 0030C2C3 jz 0x0030C2DB
        SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 0030C2C5 mov dl, byte ptr [ecx+0x01]
        SetLow8(c.ebx, uint32_t(R8(c.esi + 0x1u)));  // 0030C2C8 mov bl, byte ptr [esi+0x01]
        SetLow8(c.eax, (c.edx & 0xFF));  // 0030C2CB mov al, dl
        fa = (c.edx & 0xFF); fb = (c.ebx & 0xFF);  // 0030C2CD cmp dl, bl
        if ((c.edx & 0xFF) != (c.ebx & 0xFF)) goto loc_0030C2DF;  // 0030C2CF jnz 0x0030C2DF
        c.ecx = c.ecx + 0x2u;  // 0030C2D1 add ecx, 0x02
        c.esi = c.esi + 0x2u;  // 0030C2D4 add esi, 0x02
        if ((c.eax & 0xFF) != 0) goto loc_0030C2B7;  // 0030C2D9 jnz 0x0030C2B7
    }
    c.eax = 0u;  // 0030C2DB xor eax, eax
    goto loc_0030C2E4;  // 0030C2DD jmp 0x0030C2E4
loc_0030C2DF:
    c.eax = fa < fb ? 0xFFFFFFFFu : 0u;  // 0030C2DF sbb eax, eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 1u;  // 0030C2E1 sbb eax, 0xFFFFFFFF
loc_0030C2E4:
    if (c.eax != 0) goto loc_0030C2ED;  // 0030C2E6 jnz 0x0030C2ED
    c.esi = Pop(c);  // 0030C2E8 pop esi
    SetLow8(c.eax, 0x1u);  // 0030C2E9 mov al, 0x01
    c.ebx = Pop(c);  // 0030C2EB pop ebx
    return Ret(c);  // 0030C2EC ret
loc_0030C2ED:
    c.esi = Pop(c);  // 0030C2ED pop esi
    SetLow8(c.eax, 0u);  // 0030C2EE xor al, al
    c.ebx = Pop(c);  // 0030C2F0 pop ebx
    return Ret(c);  // 0030C2F1 ret
}

// Loc_AppendLanguageSuffix (0030F3F0)
// Loc_AppendLanguageSuffix: once only, "_" and the language's name (0x008d5a80 by the language index 0x0095f5dc)
// appended to the localization file name (0x0095f828, 31 bytes, its length byte at 0x0095f847) through
// Str_AppendBounded (0x00044330), the length kept in the game's stack slot; the call goes at the game's esp
void Loc_AppendLanguageSuffix(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0030F3F0 push ecx
    SetLow8(c.eax, uint32_t(R8(0x98AD11u)));  // 0030F3F1 mov al, byte ptr [0x0098AD11]
    if ((c.eax & 0xFF) == 0) {  // 0030F3F8 jnz 0x0030F460
        SetLow8(c.eax, uint32_t(R8(0x95F847u)));  // 0030F3FA mov al, byte ptr [0x0095F847]
        ua = (c.eax & 0xFF); ub = 0x1Eu;
        W8(0x98AD11u, uint8_t(0x1u));  // 0030F401 mov byte ptr [0x0098AD11], 0x01
        if (ua < ub) {  // 0030F408 jnb 0x0030F42F
            c.eax = (c.eax & 0xFF);  // 0030F40A movzx eax, al
            W8(c.eax + 0x95F828u, uint8_t(0x5Fu));  // 0030F40D mov byte ptr [eax+0x95F828], 0x5F
            SetLow8(c.eax, uint32_t(R8(0x95F847u)));  // 0030F414 mov al, byte ptr [0x0095F847]
            SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 0030F419 inc al
            c.ecx = (c.eax & 0xFF);  // 0030F41B movzx ecx, al
            W8(0x95F847u, uint8_t((c.eax & 0xFF)));  // 0030F41E mov byte ptr [0x0095F847], al
            W8(c.ecx + 0x95F828u, uint8_t(0x0u));  // 0030F423 mov byte ptr [ecx+0x95F828], 0x00
            SetLow8(c.eax, uint32_t(R8(0x95F847u)));  // 0030F42A mov al, byte ptr [0x0095F847]
        }
        c.edx = (c.eax & 0xFF);  // 0030F42F movzx edx, al
        c.eax = R32(0x95F5DCu);  // 0030F432 mov eax, [0x0095F5DC]
        c.ecx = R32(c.eax * 4 + 0x8D5A80u);  // 0030F437 mov ecx, [eax*4+0x8D5A80]
        Push(c, c.ecx);  // 0030F43E push ecx
        W32(c.esp + 0x4u, c.edx);  // 0030F43F mov [esp+0x04], edx
        Push(c, 0x1Fu);  // 0030F443 push 0x1F
        c.edx = c.esp + 0x8u;  // 0030F445 lea edx, [esp+0x08]
        Push(c, c.edx);  // 0030F449 push edx
        Push(c, 0x95F828u);  // 0030F44A push 0x95F828
        CallAt(c, 0x00044330, 0x0030F454);  // 0030F44F call 0x00044330
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 0030F454 mov al, byte ptr [esp+0x10]
        c.esp = c.esp + 0x10u;  // 0030F458 add esp, 0x10
        W8(0x95F847u, uint8_t((c.eax & 0xFF)));  // 0030F45B mov byte ptr [0x0095F847], al
    }
    c.ecx = Pop(c);  // 0030F460 pop ecx
    return Ret(c);  // 0030F461 ret
}

// Profile_ApplySkill (003304F0)
// Profile_ApplySkill: the skill cvars of the profile's difficulty (+0x20: 0, 1 or 2) set, the difficulty read again
// after each
void Profile_ApplySkill(X86Context& c) {
    c.eax = R32(c.esi + 0x20u);  // 003304F0 mov eax, [esi+0x20]
    if (c.eax == 0) {  // 003304F5 jnz 0x003304FC
        CallAt(c, 0x002C5200, 0x003304FC);  // 003304F7 call 0x002C5200
    }
    if (R32(c.esi + 0x20u) == 0x1u) {  // 00330500 jnz 0x00330507
        CallAt(c, 0x002C51A0, 0x00330507);  // 00330502 call 0x002C51A0
    }
    if (R32(c.esi + 0x20u) == 0x2u) {  // 0033050B jnz 0x00330512
        return Jump(c, 0x002C5140);  // 0033050D jmp 0x002C5140
    }
    return Ret(c);  // 00330512 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0017AB70) { decomp::exact::Alloc24Fill(ctx); }
DECOMP_FUNC(0017AC00) { decomp::exact::DynArray_AllocInt_FillUndefined(ctx); }
DECOMP_FUNC(0017AC40) { decomp::exact::AllocBoolFill(ctx); }
DECOMP_FUNC(0017B630) { decomp::exact::std_Fill4(ctx); }
DECOMP_FUNC(0017B650) { decomp::exact::std_CopyBackward4(ctx); }
DECOMP_FUNC(0017B9A0) { decomp::exact::DynArray_ResizeInt(ctx); }
DECOMP_FUNC(0017BAA0) { decomp::exact::DynArray_ResizeBytes(ctx); }
DECOMP_FUNC(0017BB40) { decomp::exact::Assign(ctx); }
DECOMP_FUNC(0017BC40) { decomp::exact::BuyNode16(ctx); }
DECOMP_FUNC(0017BCA0) { decomp::exact::Resize4(ctx); }
DECOMP_FUNC(0017BE80) { decomp::exact::PushBackWords(ctx); }
DECOMP_FUNC(0017BF40) { decomp::exact::DynArray_ResizeBytesNoFill(ctx); }
DECOMP_FUNC(0017CBE0) { decomp::exact::std_UninitializedFillN4(ctx); }
DECOMP_FUNC(0017CD50) { decomp::exact::std_vector_Erase4(ctx); }
DECOMP_FUNC(0028BD30) { decomp::exact::Pak_ReportProgress(ctx); }
DECOMP_FUNC(0028E040) { decomp::exact::Pak_CountActiveSlots(ctx); }
DECOMP_FUNC(0028E180) { decomp::exact::Pak_UpdateLoadProgress(ctx); }
DECOMP_FUNC(0028FAD0) { decomp::exact::Pak_FindZone(ctx); }
DECOMP_FUNC(002939D0) { decomp::exact::Com_Prefetch(ctx); }
DECOMP_FUNC(00293AB0) { decomp::exact::Com_MemcpyPrefetch(ctx); }
DECOMP_FUNC(002AF930) { decomp::exact::Loc_ReadLine(ctx); }
DECOMP_FUNC(002AFA40) { decomp::exact::Loc_IsGb2312Char(ctx); }
DECOMP_FUNC(002B78B0) { decomp::exact::vtos(ctx); }
DECOMP_FUNC(002B9080) { decomp::exact::Com_ParseOnLine(ctx); }
DECOMP_FUNC(0017BA30) { decomp::exact::Assign_0017BA30(ctx); }
DECOMP_FUNC(0017BBB0) { decomp::exact::std_UninitializedCopy4(ctx); }
DECOMP_FUNC(0017BC80) { decomp::exact::std_list_BuyHead(ctx); }
DECOMP_FUNC(0017C180) { decomp::exact::std_UninitializedFillN4_0017C180(ctx); }
DECOMP_FUNC(0017CB40) { decomp::exact::Func_0017CB40(ctx); }
DECOMP_FUNC(001906A0) { decomp::exact::ScrField_IsStringSet(ctx); }
DECOMP_FUNC(00190700) { decomp::exact::ScrField_InitString(ctx); }
DECOMP_FUNC(00190730) { decomp::exact::ScrField_IsStringSet_00190730(ctx); }
DECOMP_FUNC(00190790) { decomp::exact::ScrField_InitString_00190790(ctx); }
DECOMP_FUNC(001907C0) { decomp::exact::ScrField_IsStringSet_001907C0(ctx); }
DECOMP_FUNC(00190820) { decomp::exact::ScrField_InitInt(ctx); }
DECOMP_FUNC(00190860) { decomp::exact::ScrField_IsIntSet_00190860(ctx); }
DECOMP_FUNC(001908C0) { decomp::exact::ScrField_InitInt_001908C0(ctx); }
DECOMP_FUNC(00190900) { decomp::exact::ScrField_IsIntSet_00190900(ctx); }
DECOMP_FUNC(00190960) { decomp::exact::ScrField_InitInt_00190960(ctx); }
DECOMP_FUNC(001909A0) { decomp::exact::ScrField_IsIntSet_001909A0(ctx); }
DECOMP_FUNC(00190A00) { decomp::exact::ScrField_InitInt_00190A00(ctx); }
DECOMP_FUNC(00190A40) { decomp::exact::ScrField_IsIntSet_00190A40(ctx); }
DECOMP_FUNC(00190AA0) { decomp::exact::ScrField_InitString_00190AA0(ctx); }
DECOMP_FUNC(00190AD0) { decomp::exact::ScrField_IsStringSet_00190AD0(ctx); }
DECOMP_FUNC(00190B30) { decomp::exact::ScrField_InitString_00190B30(ctx); }
DECOMP_FUNC(00190B60) { decomp::exact::ScrField_IsStringSet_00190B60(ctx); }
DECOMP_FUNC(00190BC0) { decomp::exact::ScrField_InitString_00190BC0(ctx); }
DECOMP_FUNC(00190BF0) { decomp::exact::ScrField_IsStringSet_00190BF0(ctx); }
DECOMP_FUNC(00190C50) { decomp::exact::ScrField_InitFloat_00190C50(ctx); }
DECOMP_FUNC(00190CA0) { decomp::exact::ScrField_IsFloatSet_00190CA0(ctx); }
DECOMP_FUNC(00190D30) { decomp::exact::ScrField_InitInt_00190D30(ctx); }
DECOMP_FUNC(00190D70) { decomp::exact::ScrField_IsIntSet_00190D70(ctx); }
DECOMP_FUNC(00190DD0) { decomp::exact::ScrField_InitInt_00190DD0(ctx); }
DECOMP_FUNC(00190E10) { decomp::exact::ScrField_IsIntSet_00190E10(ctx); }
DECOMP_FUNC(00190E70) { decomp::exact::ScrField_InitFloat_00190E70(ctx); }
DECOMP_FUNC(00190EC0) { decomp::exact::ScrField_IsFloatSet_00190EC0(ctx); }
DECOMP_FUNC(00190F50) { decomp::exact::ScrField_InitFloat_00190F50(ctx); }
DECOMP_FUNC(00190FA0) { decomp::exact::ScrField_IsFloatSet_00190FA0(ctx); }
DECOMP_FUNC(00191030) { decomp::exact::ScrField_InitString_00191030(ctx); }
DECOMP_FUNC(00191060) { decomp::exact::ScrField_IsStringSet_00191060(ctx); }
DECOMP_FUNC(001910C0) { decomp::exact::ScrField_InitString_001910C0(ctx); }
DECOMP_FUNC(001910F0) { decomp::exact::ScrField_IsStringSet_001910F0(ctx); }
DECOMP_FUNC(00191150) { decomp::exact::ScrField_InitInt_00191150(ctx); }
DECOMP_FUNC(00191190) { decomp::exact::ScrField_IsIntSet_00191190(ctx); }
DECOMP_FUNC(001911F0) { decomp::exact::ScrField_InitInt_001911F0(ctx); }
DECOMP_FUNC(00191230) { decomp::exact::ScrField_IsIntSet_00191230(ctx); }
DECOMP_FUNC(00191290) { decomp::exact::ScrField_InitByte(ctx); }
DECOMP_FUNC(00191340) { decomp::exact::ScrField_InitInt_00191340(ctx); }
DECOMP_FUNC(00191380) { decomp::exact::ScrField_IsIntSet_00191380(ctx); }
DECOMP_FUNC(001913E0) { decomp::exact::ScrField_InitInt_001913E0(ctx); }
DECOMP_FUNC(00191420) { decomp::exact::ScrField_IsIntSet_00191420(ctx); }
DECOMP_FUNC(00191480) { decomp::exact::ScrField_InitString_00191480(ctx); }
DECOMP_FUNC(001914B0) { decomp::exact::ScrField_IsStringSet_001914B0(ctx); }
DECOMP_FUNC(00191510) { decomp::exact::ScrField_InitString_00191510(ctx); }
DECOMP_FUNC(00191540) { decomp::exact::ScrField_IsStringSet_00191540(ctx); }
DECOMP_FUNC(001915A0) { decomp::exact::ScrField_InitInt_001915A0(ctx); }
DECOMP_FUNC(001915E0) { decomp::exact::ScrField_IsIntSet_001915E0(ctx); }
DECOMP_FUNC(00191640) { decomp::exact::ScrField_InitInt_00191640(ctx); }
DECOMP_FUNC(00191680) { decomp::exact::ScrField_IsIntSet_00191680(ctx); }
DECOMP_FUNC(001916E0) { decomp::exact::ScrField_InitString_001916E0(ctx); }
DECOMP_FUNC(00191710) { decomp::exact::ScrField_IsStringSet_00191710(ctx); }
DECOMP_FUNC(00191770) { decomp::exact::ScrField_InitString_00191770(ctx); }
DECOMP_FUNC(001917A0) { decomp::exact::ScrField_IsStringSet_001917A0(ctx); }
DECOMP_FUNC(00191920) { decomp::exact::ScrField_InitFloat_00191920(ctx); }
DECOMP_FUNC(00191970) { decomp::exact::ScrField_IsFloatSet_00191970(ctx); }
DECOMP_FUNC(00191A00) { decomp::exact::ScrField_InitString_00191A00(ctx); }
DECOMP_FUNC(001954A0) { decomp::exact::ScrField_IsIntSet_001954A0(ctx); }
DECOMP_FUNC(00195500) { decomp::exact::ScrField_InitString_00195500(ctx); }
DECOMP_FUNC(00195530) { decomp::exact::ScrField_IsStringSet_00195530(ctx); }
DECOMP_FUNC(00195590) { decomp::exact::ScrField_InitInt_00195590(ctx); }
DECOMP_FUNC(001955D0) { decomp::exact::ScrField_IsIntSet_001955D0(ctx); }
DECOMP_FUNC(00195630) { decomp::exact::ScrField_InitString_00195630(ctx); }
DECOMP_FUNC(00195660) { decomp::exact::ScrField_IsStringSet_00195660(ctx); }
DECOMP_FUNC(001956C0) { decomp::exact::ScrField_InitString_001956C0(ctx); }
DECOMP_FUNC(001956F0) { decomp::exact::ScrField_IsStringSet_001956F0(ctx); }
DECOMP_FUNC(00195750) { decomp::exact::ScrField_InitString_00195750(ctx); }
DECOMP_FUNC(00195780) { decomp::exact::ScrField_IsStringSet_00195780(ctx); }
DECOMP_FUNC(001957E0) { decomp::exact::ScrField_InitInt_001957E0(ctx); }
DECOMP_FUNC(00195820) { decomp::exact::ScrField_IsIntSet_00195820(ctx); }
DECOMP_FUNC(00195880) { decomp::exact::ScrField_InitString_00195880(ctx); }
DECOMP_FUNC(001958B0) { decomp::exact::ScrField_IsStringSet_001958B0(ctx); }
DECOMP_FUNC(00195910) { decomp::exact::ScrField_InitString_00195910(ctx); }
DECOMP_FUNC(00195940) { decomp::exact::ScrField_IsStringSet_00195940(ctx); }
DECOMP_FUNC(001959A0) { decomp::exact::ScrField_InitInt_001959A0(ctx); }
DECOMP_FUNC(001959E0) { decomp::exact::ScrField_IsIntSet_001959E0(ctx); }
DECOMP_FUNC(00195A40) { decomp::exact::ScrField_InitInt_00195A40(ctx); }
DECOMP_FUNC(00195A80) { decomp::exact::ScrField_IsIntSet_00195A80(ctx); }
DECOMP_FUNC(00195AE0) { decomp::exact::ScrField_InitInt_00195AE0(ctx); }
DECOMP_FUNC(00195B20) { decomp::exact::ScrField_IsIntSet_00195B20(ctx); }
DECOMP_FUNC(00195B80) { decomp::exact::ScrField_InitFloat_00195B80(ctx); }
DECOMP_FUNC(00195BD0) { decomp::exact::ScrField_IsFloatSet_00195BD0(ctx); }
DECOMP_FUNC(00195C60) { decomp::exact::ScrField_InitInt_00195C60(ctx); }
DECOMP_FUNC(00195CA0) { decomp::exact::ScrField_IsIntSet_00195CA0(ctx); }
DECOMP_FUNC(00195D00) { decomp::exact::ScrField_InitFloat_00195D00(ctx); }
DECOMP_FUNC(00195D50) { decomp::exact::ScrField_IsFloatSet_00195D50(ctx); }
DECOMP_FUNC(00195DE0) { decomp::exact::ScrField_InitString_00195DE0(ctx); }
DECOMP_FUNC(00195E10) { decomp::exact::ScrField_IsStringSet_00195E10(ctx); }
DECOMP_FUNC(00195F20) { decomp::exact::ScrField_InitInt_00195F20(ctx); }
DECOMP_FUNC(00195F60) { decomp::exact::ScrField_IsIntSet_00195F60(ctx); }
DECOMP_FUNC(00195FC0) { decomp::exact::ScrField_InitInt_00195FC0(ctx); }
DECOMP_FUNC(00196000) { decomp::exact::ScrField_IsIntSet_00196000(ctx); }
DECOMP_FUNC(00196060) { decomp::exact::ScrField_InitInt_00196060(ctx); }
DECOMP_FUNC(001960A0) { decomp::exact::ScrField_IsIntSet_001960A0(ctx); }
DECOMP_FUNC(00196100) { decomp::exact::ScrField_InitInt_00196100(ctx); }
DECOMP_FUNC(00196140) { decomp::exact::ScrField_IsIntSet_00196140(ctx); }
DECOMP_FUNC(001961A0) { decomp::exact::ScrField_InitInt_001961A0(ctx); }
DECOMP_FUNC(001961E0) { decomp::exact::ScrField_IsIntSet_001961E0(ctx); }
DECOMP_FUNC(00196240) { decomp::exact::ScrField_InitFloat_00196240(ctx); }
DECOMP_FUNC(00196290) { decomp::exact::ScrField_IsFloatSet_00196290(ctx); }
DECOMP_FUNC(00196320) { decomp::exact::ScrField_InitInt_00196320(ctx); }
DECOMP_FUNC(00196360) { decomp::exact::ScrField_IsIntSet_00196360(ctx); }
DECOMP_FUNC(001963C0) { decomp::exact::ScrField_InitString_001963C0(ctx); }
DECOMP_FUNC(001963F0) { decomp::exact::ScrField_IsStringSet_001963F0(ctx); }
DECOMP_FUNC(00196450) { decomp::exact::ScrField_InitString_00196450(ctx); }
DECOMP_FUNC(00196480) { decomp::exact::ScrField_IsStringSet_00196480(ctx); }
DECOMP_FUNC(00196600) { decomp::exact::ScrField_InitInt_00196600(ctx); }
DECOMP_FUNC(00196640) { decomp::exact::ScrField_IsIntSet_00196640(ctx); }
DECOMP_FUNC(001966A0) { decomp::exact::ScrField_InitInt_001966A0(ctx); }
DECOMP_FUNC(001966E0) { decomp::exact::ScrField_IsIntSet_001966E0(ctx); }
DECOMP_FUNC(00196740) { decomp::exact::ScrField_InitInt_00196740(ctx); }
DECOMP_FUNC(00196780) { decomp::exact::ScrField_IsIntSet_00196780(ctx); }
DECOMP_FUNC(001967E0) { decomp::exact::ScrField_InitFloat_001967E0(ctx); }
DECOMP_FUNC(001A3D90) { decomp::exact::ScrField_InitZero_001A3D90(ctx); }
DECOMP_FUNC(001A3DD0) { decomp::exact::ScrField_IsTrue(ctx); }
DECOMP_FUNC(001A3E30) { decomp::exact::ScrField_InitZero_001A3E30(ctx); }
DECOMP_FUNC(001A3E70) { decomp::exact::ScrField_IsTrue_001A3E70(ctx); }
DECOMP_FUNC(001A3ED0) { decomp::exact::ScrField_InitZero_001A3ED0(ctx); }
DECOMP_FUNC(001A3F10) { decomp::exact::ScrField_IsTrue_001A3F10(ctx); }
DECOMP_FUNC(001A3F70) { decomp::exact::ScrField_InitZero_001A3F70(ctx); }
DECOMP_FUNC(001BBF70) { decomp::exact::ScrField_InitString_001BBF70(ctx); }
DECOMP_FUNC(001BC010) { decomp::exact::ScrField_InitString_001BC010(ctx); }
DECOMP_FUNC(001BC0B0) { decomp::exact::ScrField_InitString_001BC0B0(ctx); }
DECOMP_FUNC(00251640) { decomp::exact::Cmd_God_f(ctx); }
DECOMP_FUNC(00251730) { decomp::exact::ClientConnect(ctx); }
DECOMP_FUNC(002518A0) { decomp::exact::ClientDeathReload(ctx); }
DECOMP_FUNC(0028C530) { decomp::exact::MemContext_FreeInSlot(ctx); }
DECOMP_FUNC(0028C560) { decomp::exact::MemContext_AllocOrHeap(ctx); }
DECOMP_FUNC(0028C590) { decomp::exact::MemContext_AllocInSlot(ctx); }
DECOMP_FUNC(0028C700) { decomp::exact::Pak_TopZoneId(ctx); }
DECOMP_FUNC(0028C730) { decomp::exact::MemContext_IsState3(ctx); }
DECOMP_FUNC(0028CB00) { decomp::exact::Pak_AssignZoneIdsByName(ctx); }
DECOMP_FUNC(0028CCD0) { decomp::exact::MemContext_GetCurrent(ctx); }
DECOMP_FUNC(0028CCF0) { decomp::exact::Pak_CollectLoadedZoneIds(ctx); }
DECOMP_FUNC(002942C0) { decomp::exact::Plane_Negate(ctx); }
DECOMP_FUNC(002942F0) { decomp::exact::QuatMultiply(ctx); }
DECOMP_FUNC(002943D0) { decomp::exact::InvTransformPoint(ctx); }
DECOMP_FUNC(00295020) { decomp::exact::MatrixTranspose(ctx); }
DECOMP_FUNC(002954A0) { decomp::exact::MatrixMultiply43(ctx); }
DECOMP_FUNC(00295970) { decomp::exact::Vec2DistanceSquared(ctx); }
DECOMP_FUNC(002959A0) { decomp::exact::DistanceSquared(ctx); }
DECOMP_FUNC(00295B40) { decomp::exact::ByteToDir(ctx); }
DECOMP_FUNC(00295BE0) { decomp::exact::Rand_NextSeed(ctx); }
DECOMP_FUNC(00295BF0) { decomp::exact::FS_Flush(ctx); }
DECOMP_FUNC(00295C10) { decomp::exact::FS_Tell(ctx); }
DECOMP_FUNC(00295DF0) { decomp::exact::FS_ClearLoadStack(ctx); }
DECOMP_FUNC(00295EA0) { decomp::exact::FS_EmptyUnused_295EA0(ctx); }
DECOMP_FUNC(00295F20) { decomp::exact::FS_GetHandleFile(ctx); }
DECOMP_FUNC(00296020) { decomp::exact::FS_GetLoadStack(ctx); }
DECOMP_FUNC(00296030) { decomp::exact::FS_EmptyUnused_296030(ctx); }
DECOMP_FUNC(002A2440) { decomp::exact::FS_TouchFile_f(ctx); }
DECOMP_FUNC(002A26A0) { decomp::exact::MatrixToAngles(ctx); }
DECOMP_FUNC(002A27F0) { decomp::exact::MatrixToAngles_002A27F0(ctx); }
DECOMP_FUNC(002A2C40) { decomp::exact::vectoangles_ToOut(ctx); }
DECOMP_FUNC(002A3180) { decomp::exact::Vec3NormalizeSimd(ctx); }
DECOMP_FUNC(002A3490) { decomp::exact::FS_InitFilesystem(ctx); }
DECOMP_FUNC(002A45B0) { decomp::exact::AnglesToAxisLeft(ctx); }
DECOMP_FUNC(002A4610) { decomp::exact::AnglesToAxisLeft_002A4610(ctx); }
DECOMP_FUNC(002B6FC0) { decomp::exact::SpgManager_Construct(ctx); }
DECOMP_FUNC(002C5BB0) { decomp::exact::Loc_InitCvars(ctx); }
DECOMP_FUNC(0030C240) { decomp::exact::Save_CheckVersion(ctx); }
DECOMP_FUNC(0030F3F0) { decomp::exact::Loc_AppendLanguageSuffix(ctx); }
DECOMP_FUNC(003304F0) { decomp::exact::Profile_ApplySkill(ctx); }
