// effects/fx_load: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// FxArray16_Reserve (00029760)
// an array of 16-byte entries (ecx: data +0, capacity and count words +4, +6) given room for `capacity`: a new array
// (0x29a40 with the count) with the entries copied and the old data given back to the allocator (its table +8, the
// allocator's flag 0x909948 off around it); 1, or 0 when out of memory. ecx the array when nothing was needed, else
// the count (kept in the slot of the pushed ecx)
void FxArray16_Reserve(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00029760 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00029761 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00029765 push esi
    c.esi = c.ecx;  // 00029766 mov esi, ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x4u)))));  // 00029768 movsx ecx, word ptr [esi+0x04]
    if (int32_t(c.eax) <= int32_t(c.ecx)) {  // 0002976E jnle 0x0002977A
        c.eax = 0x1u;  // 00029770 mov eax, 0x01
        c.esi = Pop(c);  // 00029775 pop esi
        c.ecx = Pop(c);  // 00029776 pop ecx
        return Ret(c, 0x4);  // 00029777 ret 0x04
    }
    Push(c, c.ebx);  // 0002977A push ebx
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 0002977B movsx ebx, word ptr [esi+0x06]
    Push(c, c.edi);  // 0002977F push edi
    Push(c, c.ebx);  // 00029780 push ebx
    Push(c, c.eax);  // 00029781 push eax
    c.ecx = c.esi;  // 00029782 mov ecx, esi
    W32(c.esp + 0x14u, c.ebx);  // 00029784 mov [esp+0x14], ebx
    CallAt(c, 0x00029A40, 0x0002978D);  // 00029788 call 0x00029A40
    c.edi = c.eax;  // 0002978D mov edi, eax
    if (c.edi == 0) goto loc_00029817;  // 00029791 jz 0x00029817
    ua = c.ebx;
    Push(c, c.ebp);  // 00029799 push ebp
    if (int32_t(ua) <= 0) goto loc_000297C7;  // 0002979A jle 0x000297C7
    c.eax = 0u;  // 0002979C xor eax, eax
    c.ecx = c.ebx;  // 0002979E mov ecx, ebx
loc_000297A0:
    c.edx = R32(c.esi);  // 000297A0 mov edx, [esi]
    c.edx = c.edx + c.eax;  // 000297A2 add edx, eax
    c.ebp = R32(c.edx);  // 000297A4 mov ebp, [edx]
    c.ebx = c.eax + c.edi * 1;  // 000297A6 lea ebx, [eax+edi*1]
    W32(c.ebx, c.ebp);  // 000297A9 mov [ebx], ebp
    c.ebp = R32(c.edx + 0x4u);  // 000297AB mov ebp, [edx+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 000297AE mov [ebx+0x04], ebp
    c.ebp = R32(c.edx + 0x8u);  // 000297B1 mov ebp, [edx+0x08]
    W32(c.ebx + 0x8u, c.ebp);  // 000297B4 mov [ebx+0x08], ebp
    c.edx = R32(c.edx + 0xCu);  // 000297B7 mov edx, [edx+0x0C]
    c.eax = c.eax + 0x10u;  // 000297BA add eax, 0x10
    c.ecx = c.ecx - 1u;  // 000297BD dec ecx
    ua = c.ecx;
    W32(c.ebx + 0xCu, c.edx);  // 000297BE mov [ebx+0x0C], edx
    if (ua != 0) goto loc_000297A0;  // 000297C1 jnz 0x000297A0
    c.ebx = R32(c.esp + 0x10u);  // 000297C3 mov ebx, [esp+0x10]
loc_000297C7:
    c.eax = R32(c.esi);  // 000297C7 mov eax, [esi]
    if (c.eax != 0) {  // 000297CB jz 0x000297FB
        c.ecx = R32(0x8BB760u);  // 000297CD mov ecx, [0x008BB760]
        c.ebp = R32(0x909948u);  // 000297D3 mov ebp, [0x00909948]
        c.edx = R32(c.ecx);  // 000297D9 mov edx, [ecx]
        Push(c, c.eax);  // 000297DB push eax
        W32(0x909948u, 0x0u);  // 000297DC mov dword ptr [0x00909948], 0x00
        CallAt(c, R32(c.edx + 0x8u), 0x000297E9);  // 000297E6 call [edx+0x08]
        c.eax = 0u;  // 000297E9 xor eax, eax
        W32(0x909948u, c.ebp);  // 000297EB mov [0x00909948], ebp
        W32(c.esi, c.eax);  // 000297F1 mov [esi], eax
        W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 000297F3 mov word ptr [esi+0x04], ax
        W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 000297F7 mov word ptr [esi+0x06], ax
    }
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x18u)));  // 000297FB mov ax, word ptr [esp+0x18]
    c.ebp = Pop(c);  // 00029800 pop ebp
    W32(c.esi, c.edi);  // 00029801 mov [esi], edi
    c.edi = Pop(c);  // 00029803 pop edi
    W16(c.esi + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 00029804 mov word ptr [esi+0x06], bx
    W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 00029808 mov word ptr [esi+0x04], ax
    c.ebx = Pop(c);  // 0002980C pop ebx
    c.eax = 0x1u;  // 0002980D mov eax, 0x01
    c.esi = Pop(c);  // 00029812 pop esi
    c.ecx = Pop(c);  // 00029813 pop ecx
    return Ret(c, 0x4);  // 00029814 ret 0x04
loc_00029817:
    c.edi = Pop(c);  // 00029817 pop edi
    c.ebx = Pop(c);  // 00029818 pop ebx
    c.eax = 0u;  // 00029819 xor eax, eax
    c.esi = Pop(c);  // 0002981B pop esi
    c.ecx = Pop(c);  // 0002981C pop ecx
    return Ret(c, 0x4);  // 0002981D ret 0x04
}

// FxArray16_Push (00029820)
// a 16-byte item (`item`) pushed on an array of them (ecx: data +0, capacity word +4, count word +6); a full array
// first moved to a new block (0x29a40 with the new capacity, the count +4 above 3 or +1, and the count +1; the
// items copied, a stack counter running down; the old block given back with the allocator's flag 0x909948 off
// around it). 1, or 0 when out of memory
void FxArray16_Push(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00029820 sub esp, 0x08
    Push(c, c.esi);  // 00029823 push esi
    c.esi = c.ecx;  // 00029824 mov esi, ecx
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x6u)));  // 00029826 mov ax, word ptr [esi+0x06]
    if (int16_t((c.eax & 0xFFFF)) < int16_t(uint32_t(R16(c.esi + 0x4u)))) goto loc_00029921;  // 0002982E jl 0x00029921
    Push(c, c.ebx);  // 00029834 push ebx
    c.ebx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00029835 movsx ebx, ax
    if (int32_t(c.ebx) > int32_t(0x3u)) {  // 0002983B jle 0x00029846
        c.eax = c.ebx + 0x4u;  // 0002983D lea eax, [ebx+0x04]
        W32(c.esp + 0x8u, c.eax);  // 00029840 mov [esp+0x08], eax
        goto loc_0002984D;  // 00029844 jmp 0x0002984D
    }
    c.ecx = c.ebx + 0x1u;  // 00029846 lea ecx, [ebx+0x01]
    W32(c.esp + 0x8u, c.ecx);  // 00029849 mov [esp+0x08], ecx
loc_0002984D:
    c.eax = R32(c.esp + 0x8u);  // 0002984D mov eax, [esp+0x08]
    Push(c, c.edi);  // 00029851 push edi
    c.edx = c.ebx + 0x1u;  // 00029852 lea edx, [ebx+0x01]
    Push(c, c.edx);  // 00029855 push edx
    Push(c, c.eax);  // 00029856 push eax
    c.ecx = c.esi;  // 00029857 mov ecx, esi
    CallAt(c, 0x00029A40, 0x0002985E);  // 00029859 call 0x00029A40
    c.edi = c.eax;  // 0002985E mov edi, eax
    if (c.edi == 0) goto loc_00029916;  // 00029862 jz 0x00029916
    ua = c.ebx;
    Push(c, c.ebp);  // 0002986A push ebp
    if (int32_t(ua) <= 0) goto loc_0002989E;  // 0002986B jle 0x0002989E
    c.eax = 0u;  // 0002986D xor eax, eax
    W32(c.esp + 0x14u, c.ebx);  // 0002986F mov [esp+0x14], ebx
loc_00029873:
    c.ecx = R32(c.esi);  // 00029873 mov ecx, [esi]
    c.ecx = c.ecx + c.eax;  // 00029875 add ecx, eax
    c.ebp = R32(c.ecx);  // 00029877 mov ebp, [ecx]
    c.edx = c.eax + c.edi * 1;  // 00029879 lea edx, [eax+edi*1]
    W32(c.edx, c.ebp);  // 0002987C mov [edx], ebp
    c.ebp = R32(c.ecx + 0x4u);  // 0002987E mov ebp, [ecx+0x04]
    W32(c.edx + 0x4u, c.ebp);  // 00029881 mov [edx+0x04], ebp
    c.ebp = R32(c.ecx + 0x8u);  // 00029884 mov ebp, [ecx+0x08]
    W32(c.edx + 0x8u, c.ebp);  // 00029887 mov [edx+0x08], ebp
    c.ecx = R32(c.ecx + 0xCu);  // 0002988A mov ecx, [ecx+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 0002988D mov [edx+0x0C], ecx
    c.ecx = R32(c.esp + 0x14u);  // 00029890 mov ecx, [esp+0x14]
    c.eax = c.eax + 0x10u;  // 00029894 add eax, 0x10
    c.ecx = c.ecx - 1u;  // 00029897 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x14u, c.ecx);  // 00029898 mov [esp+0x14], ecx
    if (ua != 0) goto loc_00029873;  // 0002989C jnz 0x00029873
loc_0002989E:
    c.eax = R32(c.esi);  // 0002989E mov eax, [esi]
    if (c.eax != 0) {  // 000298A2 jz 0x000298D2
        c.ecx = R32(0x8BB760u);  // 000298A4 mov ecx, [0x008BB760]
        c.ebp = R32(0x909948u);  // 000298AA mov ebp, [0x00909948]
        c.edx = R32(c.ecx);  // 000298B0 mov edx, [ecx]
        Push(c, c.eax);  // 000298B2 push eax
        W32(0x909948u, 0x0u);  // 000298B3 mov dword ptr [0x00909948], 0x00
        CallAt(c, R32(c.edx + 0x8u), 0x000298C0);  // 000298BD call [edx+0x08]
        c.eax = 0u;  // 000298C0 xor eax, eax
        W32(0x909948u, c.ebp);  // 000298C2 mov [0x00909948], ebp
        W32(c.esi, c.eax);  // 000298C8 mov [esi], eax
        W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 000298CA mov word ptr [esi+0x04], ax
        W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 000298CE mov word ptr [esi+0x06], ax
    }
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x10u)));  // 000298D2 mov ax, word ptr [esp+0x10]
    c.edx = R32(c.esp + 0x1Cu);  // 000298D7 mov edx, [esp+0x1C]
    W16(c.esi + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 000298DB mov word ptr [esi+0x06], bx
    W32(c.esi, c.edi);  // 000298DF mov [esi], edi
    W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 000298E1 mov word ptr [esi+0x04], ax
    c.eax = R32(c.edx);  // 000298E5 mov eax, [edx]
    c.ecx = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 000298E7 movsx ecx, bx
    c.ecx = c.ecx << 4u;  // 000298EA shl ecx, 0x04
    c.ecx = c.ecx + c.edi;  // 000298ED add ecx, edi
    W32(c.ecx, c.eax);  // 000298EF mov [ecx], eax
    c.eax = R32(c.edx + 0x4u);  // 000298F1 mov eax, [edx+0x04]
    W32(c.ecx + 0x4u, c.eax);  // 000298F4 mov [ecx+0x04], eax
    c.eax = R32(c.edx + 0x8u);  // 000298F7 mov eax, [edx+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 000298FA mov [ecx+0x08], eax
    c.edx = R32(c.edx + 0xCu);  // 000298FD mov edx, [edx+0x0C]
    c.ebp = Pop(c);  // 00029900 pop ebp
    c.edi = Pop(c);  // 00029901 pop edi
    W32(c.ecx + 0xCu, c.edx);  // 00029902 mov [ecx+0x0C], edx
    W16(c.esi + 0x6u, uint16_t(uint32_t(R16(c.esi + 0x6u)) + 1u));  // 00029905 inc word ptr [esi+0x06]
    c.ebx = Pop(c);  // 00029909 pop ebx
    c.eax = 0x1u;  // 0002990A mov eax, 0x01
    c.esi = Pop(c);  // 0002990F pop esi
    c.esp = c.esp + 0x8u;  // 00029910 add esp, 0x08
    return Ret(c, 0x4);  // 00029913 ret 0x04
loc_00029916:
    c.edi = Pop(c);  // 00029916 pop edi
    c.ebx = Pop(c);  // 00029917 pop ebx
    c.eax = 0u;  // 00029918 xor eax, eax
    c.esi = Pop(c);  // 0002991A pop esi
    c.esp = c.esp + 0x8u;  // 0002991B add esp, 0x08
    return Ret(c, 0x4);  // 0002991E ret 0x04
loc_00029921:
    c.ecx = R32(c.esi);  // 00029921 mov ecx, [esi]
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00029923 movsx eax, ax
    c.eax = c.eax << 4u;  // 00029926 shl eax, 0x04
    c.eax = c.eax + c.ecx;  // 00029929 add eax, ecx
    c.ecx = R32(c.esp + 0x10u);  // 0002992B mov ecx, [esp+0x10]
    c.edx = R32(c.ecx);  // 0002992F mov edx, [ecx]
    W32(c.eax, c.edx);  // 00029931 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00029933 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00029936 mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 00029939 mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0002993C mov [eax+0x08], edx
    c.ecx = R32(c.ecx + 0xCu);  // 0002993F mov ecx, [ecx+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 00029942 mov [eax+0x0C], ecx
    W16(c.esi + 0x6u, uint16_t(uint32_t(R16(c.esi + 0x6u)) + 1u));  // 00029945 inc word ptr [esi+0x06]
    c.eax = 0x1u;  // 00029949 mov eax, 0x01
    c.esi = Pop(c);  // 0002994E pop esi
    c.esp = c.esp + 0x8u;  // 0002994F add esp, 0x08
    return Ret(c, 0x4);  // 00029952 ret 0x04
}

// FxArray16_New (00029A40)
// an array of `capacity` 16-byte entries from the allocator (its table +4, the allocator's flag 0x909948 off around
// it), the first `count` given kind 3 (+0) and 0 (+4); eax the array or 0, ecx and edx its used end
void FxArray16_New(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 00029A40 mov edx, [esp+0x04]
    c.ecx = R32(0x8BB760u);  // 00029A44 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00029A4A mov eax, [ecx]
    Push(c, c.esi);  // 00029A4C push esi
    c.esi = R32(0x909948u);  // 00029A4D mov esi, [0x00909948]
    Push(c, 0x4u);  // 00029A53 push 0x04
    c.edx = c.edx << 4u;  // 00029A55 shl edx, 0x04
    Push(c, c.edx);  // 00029A58 push edx
    W32(0x909948u, 0x0u);  // 00029A59 mov dword ptr [0x00909948], 0x00
    CallAt(c, R32(c.eax + 0x4u), 0x00029A66);  // 00029A63 call [eax+0x04]
    ua = c.eax;
    W32(0x909948u, c.esi);  // 00029A68 mov [0x00909948], esi
    c.esi = Pop(c);  // 00029A6E pop esi
    if (ua == 0) {  // 00029A6F jnz 0x00029A74
        return Ret(c, 0x8);  // 00029A71 ret 0x08
    }
    c.edx = R32(c.esp + 0x8u);  // 00029A74 mov edx, [esp+0x08]
    c.edx = c.edx << 4u;  // 00029A78 shl edx, 0x04
    c.edx = c.edx + c.eax;  // 00029A7B add edx, eax
    ua = c.eax; ub = c.edx;
    c.ecx = c.eax;  // 00029A7F mov ecx, eax
    if (ua == ub) goto loc_00029A9B;  // 00029A81 jz 0x00029A9B
loc_00029A83:
    if (c.ecx != 0) {  // 00029A85 jz 0x00029A94
        W32(c.ecx, 0x3u);  // 00029A87 mov dword ptr [ecx], 0x03
        W32(c.ecx + 0x4u, 0x0u);  // 00029A8D mov dword ptr [ecx+0x04], 0x00
    }
    c.ecx = c.ecx + 0x10u;  // 00029A94 add ecx, 0x10
    if (c.ecx != c.edx) goto loc_00029A83;  // 00029A99 jnz 0x00029A83
loc_00029A9B:
    return Ret(c, 0x8);  // 00029A9B ret 0x08
}

// FxOp_InitShaders (0009EA50)
// an op kind's shaders made: the vertex shader (0x761f0 into `vertex`, from the declaration `decl` and the program
// at `vertex_src`) and the pixel shader (0x76210 into `pixel`, from the program at `pixel_src`); the first call's
// arguments stay on the stack under the second's
void FxOp_InitShaders(X86Context& c) {
    c.eax = R32(0x8BCC74u);  // 0009EA50 mov eax, [0x008BCC74]
    Push(c, c.eax);  // 0009EA55 push eax
    Push(c, 0x8BBFE0u);  // 0009EA56 push 0x8BBFE0
    Push(c, 0x909FE0u);  // 0009EA5B push 0x909FE0
    CallAt(c, 0x000761F0, 0x0009EA65);  // 0009EA60 call 0x000761F0
    c.ecx = R32(0x8BCD68u);  // 0009EA65 mov ecx, [0x008BCD68]
    Push(c, c.ecx);  // 0009EA6B push ecx
    Push(c, 0x909FDCu);  // 0009EA6C push 0x909FDC
    CallAt(c, 0x00076210, 0x0009EA76);  // 0009EA71 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0009EA76 add esp, 0x14
    return Ret(c);  // 0009EA79 ret
}

// FxOp_InitKind (0009EA80)
// a quad op (ecx) set up by its base (0x9ef00 or the grid's 0x9ed10) from a source, then given its table and its
// kind (+4): `kind`, or `kind_alt` when the source's +0x24 is set; eax the op, ecx the source's +0x24
void FxOp_InitKind(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0009EA80 push esi
    Push(c, c.edi);  // 0009EA81 push edi
    c.edi = R32(c.esp + 0xCu);  // 0009EA82 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0009EA86 push edi
    c.esi = c.ecx;  // 0009EA87 mov esi, ecx
    CallAt(c, 0x0009ED10, 0x0009EA8E);  // 0009EA89 call 0x0009ED10
    W32(c.esi, 0x7C7D20u);  // 0009EA8E mov dword ptr [esi], 0x7C7D20
    c.ecx = R32(c.edi + 0x24u);  // 0009EA94 mov ecx, [edi+0x24]
    ua = c.ecx;
    c.eax = 0x15Bu;  // 0009EA99 mov eax, 0x15B
    if (ua != 0) {  // 0009EA9E jz 0x0009EAA5
        c.eax = 0x95Bu;  // 0009EAA0 mov eax, 0x95B
    }
    W32(c.esi + 0x4u, c.eax);  // 0009EAA5 mov [esi+0x04], eax
    c.edi = Pop(c);  // 0009EAA8 pop edi
    c.eax = c.esi;  // 0009EAA9 mov eax, esi
    c.esi = Pop(c);  // 0009EAAB pop esi
    return Ret(c, 0x4);  // 0009EAAC ret 0x04
}

// FxOp_InitShaders_0009EB90 (0009EB90)
// an op kind's shaders made: the vertex shader (0x761f0 into `vertex`, from the declaration `decl` and the program
// at `vertex_src`) and the pixel shader (0x76210 into `pixel`, from the program at `pixel_src`); the first call's
// arguments stay on the stack under the second's
void FxOp_InitShaders_0009EB90(X86Context& c) {
    c.eax = R32(0x8BCE84u);  // 0009EB90 mov eax, [0x008BCE84]
    Push(c, c.eax);  // 0009EB95 push eax
    Push(c, 0x8BBFE0u);  // 0009EB96 push 0x8BBFE0
    Push(c, 0x909FF0u);  // 0009EB9B push 0x909FF0
    CallAt(c, 0x000761F0, 0x0009EBA5);  // 0009EBA0 call 0x000761F0
    c.ecx = R32(0x8BCF78u);  // 0009EBA5 mov ecx, [0x008BCF78]
    Push(c, c.ecx);  // 0009EBAB push ecx
    Push(c, 0x909FECu);  // 0009EBAC push 0x909FEC
    CallAt(c, 0x00076210, 0x0009EBB6);  // 0009EBB1 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0009EBB6 add esp, 0x14
    return Ret(c);  // 0009EBB9 ret
}

// FxOp_InitShaders_0009ECE0 (0009ECE0)
// an op kind's shaders made: the vertex shader (0x761f0 into `vertex`, from the declaration `decl` and the program
// at `vertex_src`) and the pixel shader (0x76210 into `pixel`, from the program at `pixel_src`); the first call's
// arguments stay on the stack under the second's
void FxOp_InitShaders_0009ECE0(X86Context& c) {
    c.eax = R32(0x8BD094u);  // 0009ECE0 mov eax, [0x008BD094]
    Push(c, c.eax);  // 0009ECE5 push eax
    Push(c, 0x8BBFE0u);  // 0009ECE6 push 0x8BBFE0
    Push(c, 0x90A000u);  // 0009ECEB push 0x90A000
    CallAt(c, 0x000761F0, 0x0009ECF5);  // 0009ECF0 call 0x000761F0
    c.ecx = R32(0x8BD188u);  // 0009ECF5 mov ecx, [0x008BD188]
    Push(c, c.ecx);  // 0009ECFB push ecx
    Push(c, 0x909FFCu);  // 0009ECFC push 0x909FFC
    CallAt(c, 0x00076210, 0x0009ED06);  // 0009ED01 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0009ED06 add esp, 0x14
    return Ret(c);  // 0009ED09 ret
}

// FxOpGrid_Init (0009ED10)
// the grid op (ecx, table 0x7c8220) set up as a 0x53 op (0x9ef00), then its columns (source +0x30) and cells less one
// (columns times rows +0x34) as floats (+0x40, +0x44), one over each (+0x48, +0x4c), its +8 lanes again to +0x10
// (through a 16-byte aligned local) and its kind 0x153, or 0x953 when the source's +0x24 is set; eax the op
void FxOpGrid_Init(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0009ED10 push ebp
    c.ebp = c.esp;  // 0009ED11 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009ED13 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 0009ED16 sub esp, 0x18
    Push(c, c.esi);  // 0009ED19 push esi
    Push(c, c.edi);  // 0009ED1A push edi
    c.edi = R32(c.ebp + 0x8u);  // 0009ED1B mov edi, [ebp+0x08]
    Push(c, c.edi);  // 0009ED1E push edi
    c.esi = c.ecx;  // 0009ED1F mov esi, ecx
    CallAt(c, 0x0009EF00, 0x0009ED26);  // 0009ED21 call 0x0009EF00
    W32(c.esi, 0x7C8220u);  // 0009ED26 mov dword ptr [esi], 0x7C8220
    c.xmm[0].f[0] = float(int32_t(R32(c.edi + 0x30u)));  // 0009ED2C cvtsi2ss xmm0, [edi+0x30]
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0009ED31 movss [esi+0x40], xmm0
    c.eax = R32(c.edi + 0x34u);  // 0009ED36 mov eax, [edi+0x34]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.edi + 0x30u)));  // 0009ED39 imul eax, [edi+0x30]
    c.eax = c.eax - 1u;  // 0009ED3D dec eax
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0009ED3E cvtsi2ss xmm0, eax
    W32(c.esi + 0x44u, c.xmm[0].u[0]);  // 0009ED42 movss [esi+0x44], xmm0
    c.xmm[1].f[0] = float(int32_t(R32(c.edi + 0x30u)));  // 0009ED47 cvtsi2ss xmm1, [edi+0x30]
    LoadSS(c, 0, R32(0x83EB20u));  // 0009ED4C movss xmm0, dword ptr [0x0083EB20]
    c.xmm[2] = c.xmm[0];  // 0009ED54 movaps xmm2, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 0009ED57 divss xmm2, xmm1
    W32(c.esi + 0x48u, c.xmm[2].u[0]);  // 0009ED5B movss [esi+0x48], xmm2
    c.xmm[1].f[0] = float(int32_t(R32(c.edi + 0x34u)));  // 0009ED60 cvtsi2ss xmm1, [edi+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0009ED65 divss xmm0, xmm1
    W32(c.esi + 0x4Cu, c.xmm[0].u[0]);  // 0009ED69 movss [esi+0x4C], xmm0
    c.xmm[0] = M128(c.edi + 0x8u);  // 0009ED6E movups xmm0, [edi+0x08]
    M128(c.esp + 0x10u) = c.xmm[0];  // 0009ED72 movaps [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 0009ED77 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 0009ED7B mov eax, [esp+0x14]
    c.ecx = c.esi + 0x10u;  // 0009ED7F lea ecx, [esi+0x10]
    W32(c.ecx, c.edx);  // 0009ED82 mov [ecx], edx
    c.edx = R32(c.esp + 0x18u);  // 0009ED84 mov edx, [esp+0x18]
    W32(c.ecx + 0x4u, c.eax);  // 0009ED88 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x1Cu);  // 0009ED8B mov eax, [esp+0x1C]
    W32(c.ecx + 0x8u, c.edx);  // 0009ED8F mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 0009ED92 mov [ecx+0x0C], eax
    c.ecx = R32(c.edi + 0x24u);  // 0009ED95 mov ecx, [edi+0x24]
    ua = c.ecx;
    c.eax = 0x153u;  // 0009ED9A mov eax, 0x153
    if (ua != 0) {  // 0009ED9F jz 0x0009EDA6
        c.eax = 0x953u;  // 0009EDA1 mov eax, 0x953
    }
    W32(c.esi + 0x4u, c.eax);  // 0009EDA6 mov [esi+0x04], eax
    c.edi = Pop(c);  // 0009EDA9 pop edi
    c.eax = c.esi;  // 0009EDAA mov eax, esi
    c.esi = Pop(c);  // 0009EDAC pop esi
    c.esp = c.ebp;  // 0009EDAD mov esp, ebp
    c.ebp = Pop(c);  // 0009EDAF pop ebp
    return Ret(c, 0x4);  // 0009EDB0 ret 0x04
}

// FxOp_SetupNode (0009EF90)
// a draw node (`node`) set up for an op (ecx): its texture (+0x70 `a`, +0x74 `b`, +0x78 `c`'s +4; all 0 unless all
// three are set), its sphere (+0x50 from `sphere`), its matrix (+0x10, from `matrix` or the identity 0x1c140), its
// colour (+0x60: the op's +0x20, times 0x9e420 of `scale` for an op of kind (+0x34) 3), and its flags (+0x7c) given 2
// for an op flagged 0x800 (+4), 1 when the op's table +0x10 says so, 8 for an op not of kind 1 or 2 whose sphere's
// far edge (radius plus the view depth, 0x9cf00, stored as a float in a local) lies beyond the scene's limit
// (0x90259c +0x388). The depth is left on the x87 stack; eax the flags
void FxOp_SetupNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0009EF90 push ebp
    c.ebp = c.esp;  // 0009EF91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009EF93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 0009EF96 sub esp, 0x24
    c.eax = R32(c.ebp + 0x14u);  // 0009EF99 mov eax, [ebp+0x14]
    c.eax = R32(c.eax + 0x4u);  // 0009EF9C mov eax, [eax+0x04]
    Push(c, c.ebx);  // 0009EF9F push ebx
    Push(c, c.esi);  // 0009EFA0 push esi
    c.edx = c.ecx;  // 0009EFA1 mov edx, ecx
    c.ecx = R32(c.ebp + 0x10u);  // 0009EFA3 mov ecx, [ebp+0x10]
    Push(c, c.edi);  // 0009EFA6 push edi
    c.edi = 0u;  // 0009EFA7 xor edi, edi
    ua = c.ecx; ub = c.edi;
    W32(c.esp + 0x18u, c.edx);  // 0009EFAB mov [esp+0x18], edx
    if (ua == ub) goto loc_0009EFCA;  // 0009EFAF jz 0x0009EFCA
    c.esi = R32(c.ebp + 0xCu);  // 0009EFB1 mov esi, [ebp+0x0C]
    if (c.esi == c.edi) goto loc_0009EFCA;  // 0009EFB6 jz 0x0009EFCA
    if (c.eax == c.edi) goto loc_0009EFCA;  // 0009EFBA jz 0x0009EFCA
    c.ebx = R32(c.ebp + 0x8u);  // 0009EFBC mov ebx, [ebp+0x08]
    W32(c.ebx + 0x74u, c.ecx);  // 0009EFBF mov [ebx+0x74], ecx
    W32(c.ebx + 0x70u, c.esi);  // 0009EFC2 mov [ebx+0x70], esi
    W32(c.ebx + 0x78u, c.eax);  // 0009EFC5 mov [ebx+0x78], eax
    goto loc_0009EFD6;  // 0009EFC8 jmp 0x0009EFD6
loc_0009EFCA:
    c.ebx = R32(c.ebp + 0x8u);  // 0009EFCA mov ebx, [ebp+0x08]
    W32(c.ebx + 0x74u, c.edi);  // 0009EFCD mov [ebx+0x74], edi
    W32(c.ebx + 0x70u, c.edi);  // 0009EFD0 mov [ebx+0x70], edi
    W32(c.ebx + 0x78u, c.edi);  // 0009EFD3 mov [ebx+0x78], edi
loc_0009EFD6:
    c.eax = R32(c.ebp + 0x18u);  // 0009EFD6 mov eax, [ebp+0x18]
    c.esi = R32(c.eax);  // 0009EFD9 mov esi, [eax]
    c.ecx = c.ebx + 0x50u;  // 0009EFDB lea ecx, [ebx+0x50]
    W32(c.ecx, c.esi);  // 0009EFDE mov [ecx], esi
    c.esi = R32(c.eax + 0x4u);  // 0009EFE0 mov esi, [eax+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 0009EFE3 mov [ecx+0x04], esi
    c.esi = R32(c.eax + 0x8u);  // 0009EFE6 mov esi, [eax+0x08]
    W32(c.ecx + 0x8u, c.esi);  // 0009EFE9 mov [ecx+0x08], esi
    c.esi = R32(c.ebp + 0x1Cu);  // 0009EFEC mov esi, [ebp+0x1C]
    ua = c.esi; ub = c.edi;
    c.eax = R32(c.eax + 0xCu);  // 0009EFF1 mov eax, [eax+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 0009EFF4 mov [ecx+0x0C], eax
    if (ua != ub) {  // 0009EFF7 jz 0x0009F005
        c.edi = c.ebx + 0x10u;  // 0009EFF9 lea edi, [ebx+0x10]
        c.ecx = 0x10u;  // 0009EFFC mov ecx, 0x10
        x86_rep_movs(c, kernel::g_base, 4);  // 0009F001 rep movsd
        goto loc_0009F015;  // 0009F003 jmp 0x0009F015
    }
    c.ecx = c.ebx + 0x10u;  // 0009F005 lea ecx, [ebx+0x10]
    Push(c, c.ecx);  // 0009F008 push ecx
    CallAt(c, 0x0001C140, 0x0009F00E);  // 0009F009 call 0x0001C140
    c.edx = R32(c.esp + 0x1Cu);  // 0009F00E mov edx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0009F012 add esp, 0x04
loc_0009F015:
    c.eax = R32(c.ebp + 0x20u);  // 0009F015 mov eax, [ebp+0x20]
    if (c.eax == 0) goto loc_0009F067;  // 0009F01A jz 0x0009F067
    if (R32(c.edx + 0x34u) != 0x3u) goto loc_0009F067;  // 0009F020 jnz 0x0009F067
    Push(c, c.eax);  // 0009F022 push eax
    c.edx = c.esp + 0x24u;  // 0009F023 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0009F027 push edx
    CallAt(c, 0x0009E420, 0x0009F02D);  // 0009F028 call 0x0009E420
    c.xmm[1] = M128(c.eax);  // 0009F02D movaps xmm1, [eax]
    c.ecx = R32(c.esp + 0x20u);  // 0009F030 mov ecx, [esp+0x20]
    c.xmm[0] = M128(c.ecx + 0x20u);  // 0009F034 movaps xmm0, [ecx+0x20]
    MulPs(c.xmm[1], c.xmm[0]);  // 0009F038 mulps xmm1, xmm0
    M128(c.esp + 0x28u) = c.xmm[1];  // 0009F03B movaps [esp+0x28], xmm1
    c.eax = R32(c.esp + 0x28u);  // 0009F040 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 0009F044 mov ecx, [esp+0x2C]
    c.edx = c.ebx + 0x60u;  // 0009F048 lea edx, [ebx+0x60]
    W32(c.edx, c.eax);  // 0009F04B mov [edx], eax
    c.eax = R32(c.esp + 0x30u);  // 0009F04D mov eax, [esp+0x30]
    W32(c.edx + 0x4u, c.ecx);  // 0009F051 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x34u);  // 0009F054 mov ecx, [esp+0x34]
    W32(c.edx + 0x8u, c.eax);  // 0009F058 mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.ecx);  // 0009F05B mov [edx+0x0C], ecx
    c.edx = R32(c.esp + 0x20u);  // 0009F05E mov edx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0009F062 add esp, 0x08
    goto loc_0009F083;  // 0009F065 jmp 0x0009F083
loc_0009F067:
    c.eax = c.edx + 0x20u;  // 0009F067 lea eax, [edx+0x20]
    c.esi = R32(c.eax);  // 0009F06A mov esi, [eax]
    c.ecx = c.ebx + 0x60u;  // 0009F06C lea ecx, [ebx+0x60]
    W32(c.ecx, c.esi);  // 0009F06F mov [ecx], esi
    c.esi = R32(c.eax + 0x4u);  // 0009F071 mov esi, [eax+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 0009F074 mov [ecx+0x04], esi
    c.esi = R32(c.eax + 0x8u);  // 0009F077 mov esi, [eax+0x08]
    W32(c.ecx + 0x8u, c.esi);  // 0009F07A mov [ecx+0x08], esi
    c.eax = R32(c.eax + 0xCu);  // 0009F07D mov eax, [eax+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 0009F080 mov [ecx+0x0C], eax
loc_0009F083:
    c.eax = R32(c.edx + 0x4u);  // 0009F083 mov eax, [edx+0x04]
    c.esi = 0u;  // 0009F086 xor esi, esi
    if ((((c.eax >> 8) & 0xFF) & 0x8u) != 0) {  // 0009F08B jz 0x0009F094
        c.esi = 0x2u;  // 0009F08D mov esi, 0x02
        goto loc_0009F0A4;  // 0009F092 jmp 0x0009F0A4
    }
    c.eax = R32(c.edx);  // 0009F094 mov eax, [edx]
    c.ecx = c.edx;  // 0009F096 mov ecx, edx
    CallAt(c, R32(c.eax + 0x10u), 0x0009F09B);  // 0009F098 call [eax+0x10]
    if (c.eax == 0) goto loc_0009F0A4;  // 0009F09D jz 0x0009F0A4
    c.esi = 0x1u;  // 0009F09F mov esi, 0x01
loc_0009F0A4:
    c.ecx = c.ebx;  // 0009F0A4 mov ecx, ebx
    CallAt(c, 0x0009CF00, 0x0009F0AB);  // 0009F0A6 call 0x0009CF00
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0009F0AB fst [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 0009F0AF mov ecx, [esp+0x18]
    c.eax = R32(c.ecx + 0x34u);  // 0009F0B3 mov eax, [ecx+0x34]
    if (int32_t(c.eax) > 0) {  // 0009F0B8 jle 0x0009F0BF
        if (int32_t(c.eax) <= int32_t(0x2u)) goto loc_0009F0DE;  // 0009F0BD jle 0x0009F0DE
    }
    c.edx = R32(c.ebp + 0x18u);  // 0009F0BF mov edx, [ebp+0x18]
    LoadSS(c, 0, R32(c.edx + 0xCu));  // 0009F0C2 movss xmm0, dword ptr [edx+0x0C]
    c.eax = R32(0x90259Cu);  // 0009F0C7 mov eax, [0x0090259C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 0009F0CC addss xmm0, [esp+0x1C]
    if (!(c.xmm[0].f[0] > F(c.eax + 0x388u))) goto loc_0009F0DE;  // 0009F0D9 jbe 0x0009F0DE
    c.esi = c.esi | 0x8u;  // 0009F0DB or esi, 0x08
loc_0009F0DE:
    c.eax = R32(c.ebx + 0x7Cu);  // 0009F0DE mov eax, [ebx+0x7C]
    c.edi = Pop(c);  // 0009F0E1 pop edi
    c.eax = c.eax | c.esi;  // 0009F0E2 or eax, esi
    c.esi = Pop(c);  // 0009F0E4 pop esi
    W32(c.ebx + 0x7Cu, c.eax);  // 0009F0E5 mov [ebx+0x7C], eax
    c.ebx = Pop(c);  // 0009F0E8 pop ebx
    c.esp = c.ebp;  // 0009F0E9 mov esp, ebp
    c.ebp = Pop(c);  // 0009F0EB pop ebp
    return Ret(c, 0x1C);  // 0009F0EC ret 0x1C
}

// FxSystems_New (0009F1D0)
// `count` systems (0xd0 bytes each) from the allocator (0x8bb760, its table +4) with an alignment, each one's bounds
// set up (0x97500); eax the block
void FxSystems_New(X86Context& c) {
    uint32_t ua = 0;
    c.edx = R32(c.esp + 0x8u);  // 0009F1D0 mov edx, [esp+0x08]
    c.ecx = R32(0x8BB760u);  // 0009F1D4 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009F1DA mov eax, [ecx]
    Push(c, c.ebx);  // 0009F1DC push ebx
    Push(c, c.edi);  // 0009F1DD push edi
    c.edi = R32(c.esp + 0xCu);  // 0009F1DE mov edi, [esp+0x0C]
    Push(c, c.edx);  // 0009F1E2 push edx
    c.edx = c.edi;  // 0009F1E3 mov edx, edi
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0xD0u));  // 0009F1E5 imul edx, edx, 0xD0
    Push(c, c.edx);  // 0009F1EB push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0009F1EF);  // 0009F1EC call [eax+0x04]
    ua = c.edi;
    c.ebx = c.eax;  // 0009F1F1 mov ebx, eax
    if (int32_t(ua) <= 0) goto loc_0009F20D;  // 0009F1F3 jle 0x0009F20D
    Push(c, c.esi);  // 0009F1F5 push esi
    c.esi = c.ebx;  // 0009F1F6 mov esi, ebx
loc_0009F1F8:
    if (c.esi != 0) {  // 0009F1FA jz 0x0009F203
        c.ecx = c.esi;  // 0009F1FC mov ecx, esi
        CallAt(c, 0x00097500, 0x0009F203);  // 0009F1FE call 0x00097500
    }
    c.esi = c.esi + 0xD0u;  // 0009F203 add esi, 0xD0
    c.edi = c.edi - 1u;  // 0009F209 dec edi
    if (c.edi != 0) goto loc_0009F1F8;  // 0009F20A jnz 0x0009F1F8
    c.esi = Pop(c);  // 0009F20C pop esi
loc_0009F20D:
    c.edi = Pop(c);  // 0009F20D pop edi
    c.eax = c.ebx;  // 0009F20E mov eax, ebx
    c.ebx = Pop(c);  // 0009F210 pop ebx
    return Ret(c);  // 0009F211 ret
}

// apsPtrVector_Reserve (0009F4C0)
// a pointer vector (ecx: data +0, capacity and count words +4, +6) given room for `capacity`: a new block from the
// allocator (its table +4, the allocator's flag 0x909948 off around it) with the pointers copied and the old block
// given back; 1, or 0 when out of memory
void apsPtrVector_Reserve(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0009F4C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0009F4C4 push esi
    c.esi = c.ecx;  // 0009F4C5 mov esi, ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x4u)))));  // 0009F4C7 movsx ecx, word ptr [esi+0x04]
    if (int32_t(c.eax) <= int32_t(c.ecx)) {  // 0009F4CD jnle 0x0009F4D8
        c.eax = 0x1u;  // 0009F4CF mov eax, 0x01
        c.esi = Pop(c);  // 0009F4D4 pop esi
        return Ret(c, 0x4);  // 0009F4D5 ret 0x04
    }
    c.ecx = R32(0x8BB760u);  // 0009F4D8 mov ecx, [0x008BB760]
    Push(c, c.ebx);  // 0009F4DE push ebx
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 0009F4DF movsx ebx, word ptr [esi+0x06]
    Push(c, c.ebp);  // 0009F4E3 push ebp
    c.ebp = R32(0x909948u);  // 0009F4E4 mov ebp, [0x00909948]
    Push(c, c.edi);  // 0009F4EA push edi
    Push(c, 0x4u);  // 0009F4EB push 0x04
    c.eax = c.eax << 2u;  // 0009F4ED shl eax, 0x02
    W32(0x909948u, 0x0u);  // 0009F4F0 mov dword ptr [0x00909948], 0x00
    c.edx = R32(c.ecx);  // 0009F4FA mov edx, [ecx]
    Push(c, c.eax);  // 0009F4FC push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0009F500);  // 0009F4FD call [edx+0x04]
    c.edi = c.eax;  // 0009F500 mov edi, eax
    c.eax = 0u;  // 0009F502 xor eax, eax
    ua = c.edi;
    W32(0x909948u, c.ebp);  // 0009F506 mov [0x00909948], ebp
    if (ua == 0) goto loc_0009F568;  // 0009F50C jz 0x0009F568
    if (int32_t(c.ebx) <= 0) goto loc_0009F51F;  // 0009F510 jle 0x0009F51F
loc_0009F512:
    c.ecx = R32(c.esi);  // 0009F512 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 0009F514 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 0009F517 mov [edi+eax*4], edx
    c.eax = c.eax + 1u;  // 0009F51A inc eax
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0009F512;  // 0009F51D jl 0x0009F512
loc_0009F51F:
    if (R32(c.esi) != 0x0u) {  // 0009F522 jz 0x0009F554
        c.ebp = R32(0x909948u);  // 0009F524 mov ebp, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 0009F52A mov ecx, [0x008BB760]
        W32(0x909948u, 0x0u);  // 0009F530 mov dword ptr [0x00909948], 0x00
        c.edx = R32(c.esi);  // 0009F53A mov edx, [esi]
        c.eax = R32(c.ecx);  // 0009F53C mov eax, [ecx]
        Push(c, c.edx);  // 0009F53E push edx
        CallAt(c, R32(c.eax + 0x8u), 0x0009F542);  // 0009F53F call [eax+0x08]
        c.eax = 0u;  // 0009F542 xor eax, eax
        W32(0x909948u, c.ebp);  // 0009F544 mov [0x00909948], ebp
        W32(c.esi, c.eax);  // 0009F54A mov [esi], eax
        W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 0009F54C mov word ptr [esi+0x04], ax
        W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 0009F550 mov word ptr [esi+0x06], ax
    }
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x14u)));  // 0009F554 mov ax, word ptr [esp+0x14]
    W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 0009F559 mov word ptr [esi+0x04], ax
    W32(c.esi, c.edi);  // 0009F55D mov [esi], edi
    W16(c.esi + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 0009F55F mov word ptr [esi+0x06], bx
    c.eax = 0x1u;  // 0009F563 mov eax, 0x01
loc_0009F568:
    c.edi = Pop(c);  // 0009F568 pop edi
    c.ebp = Pop(c);  // 0009F569 pop ebp
    c.ebx = Pop(c);  // 0009F56A pop ebx
    c.esi = Pop(c);  // 0009F56B pop esi
    return Ret(c, 0x4);  // 0009F56C ret 0x04
}

// FxVertexFormat_Init (000A0840)
// a vertex format (ecx) with no bits, its layout worked out (0xa07f0); eax the format
void FxVertexFormat_Init(X86Context& c) {
    Push(c, c.esi);  // 000A0840 push esi
    c.esi = c.ecx;  // 000A0841 mov esi, ecx
    W32(c.esi, 0x0u);  // 000A0843 mov dword ptr [esi], 0x00
    CallAt(c, 0x000A07F0, 0x000A084E);  // 000A0849 call 0x000A07F0
    c.eax = c.esi;  // 000A084E mov eax, esi
    c.esi = Pop(c);  // 000A0850 pop esi
    return Ret(c);  // 000A0851 ret
}

// FxVertexFormat_Add (000A0860)
// a vertex format (ecx: its bits +0) given more bits, and its layout worked out again (0xa07f0)
void FxVertexFormat_Add(X86Context& c) {
    c.edx = R32(c.ecx);  // 000A0860 mov edx, [ecx]
    c.eax = R32(c.esp + 0x4u);  // 000A0862 mov eax, [esp+0x04]
    c.edx = c.edx | c.eax;  // 000A0866 or edx, eax
    W32(c.ecx, c.edx);  // 000A0868 mov [ecx], edx
    CallAt(c, 0x000A07F0, 0x000A086F);  // 000A086A call 0x000A07F0
    return Ret(c, 0x4);  // 000A086F ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00029760) { decomp::exact::FxArray16_Reserve(ctx); }
DECOMP_FUNC(00029820) { decomp::exact::FxArray16_Push(ctx); }
DECOMP_FUNC(00029A40) { decomp::exact::FxArray16_New(ctx); }
DECOMP_FUNC(0009EA50) { decomp::exact::FxOp_InitShaders(ctx); }
DECOMP_FUNC(0009EA80) { decomp::exact::FxOp_InitKind(ctx); }
DECOMP_FUNC(0009EB90) { decomp::exact::FxOp_InitShaders_0009EB90(ctx); }
DECOMP_FUNC(0009ECE0) { decomp::exact::FxOp_InitShaders_0009ECE0(ctx); }
DECOMP_FUNC(0009ED10) { decomp::exact::FxOpGrid_Init(ctx); }
DECOMP_FUNC(0009EF90) { decomp::exact::FxOp_SetupNode(ctx); }
DECOMP_FUNC(0009F1D0) { decomp::exact::FxSystems_New(ctx); }
DECOMP_FUNC(0009F4C0) { decomp::exact::apsPtrVector_Reserve(ctx); }
DECOMP_FUNC(000A0840) { decomp::exact::FxVertexFormat_Init(ctx); }
DECOMP_FUNC(000A0860) { decomp::exact::FxVertexFormat_Add(ctx); }
