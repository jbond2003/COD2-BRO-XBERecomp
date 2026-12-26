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

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Heap_AllocAligned (00042C40)
// Heap_AllocAligned: size bytes at an alignment from the current heap (Heap_MallocAligned 0x00043b70, the heaps set
// up first), counted into its bytes in use and their peak; when it has none, from the heap after it (+0x490), then
// from the default heap's level heaps (0x008ff4a8), each made current for the try; an int3 (when 0x00901aec is set)
// when all fail
void Heap_AllocAligned(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00042C40 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00042C44 push eax
    Push(c, 0x10u);  // 00042C45 push 0x10
    CallAt(c, 0x00042AF0, 0x00042C4C);  // 00042C47 call 0x00042AF0
    c.esp = c.esp + 0x8u;  // 00042C4C add esp, 0x08
    return Ret(c);  // 00042C4F ret
}

// Heap_GetMallInfo (00043020)
// Heap_GetMallInfo: the current heap's summary (dlmalloc's mallinfo) written as 10 words to out, the heap set up
// first when it has no top chunk (+0x2c; Heap_EnsureInit 0x42f00): the system bytes (+0x464), the free chunks (1 for
// the top, plus every chunk of the 127 bins from +0x34), the fast chunks of the 10 fast bins from +4 (linked at +8),
// +0x450, +0x460, +0x470, the fast chunks' bytes, the bytes in use (system bytes less the free ones: the top, the
// fast chunks and the binned ones, sizes +4 without the low two bits), the free bytes and the top's size. eax out,
// ecx 0, edx +0x470
void Heap_GetMallInfo(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x34u;  // 00043020 sub esp, 0x34
    Push(c, c.ebx);  // 00043023 push ebx
    Push(c, c.ebp);  // 00043024 push ebp
    Push(c, c.esi);  // 00043025 push esi
    Push(c, c.edi);  // 00043026 push edi
    CallAt(c, 0x00042860, 0x0004302C);  // 00043027 call 0x00042860
    c.esi = c.eax;  // 0004302C mov esi, eax
    c.eax = R32(c.esi + 0x2Cu);  // 0004302E mov eax, [esi+0x2C]
    if (c.eax == 0) {  // 00043033 jnz 0x0004303E
        Push(c, c.esi);  // 00043035 push esi
        CallAt(c, 0x00042F00, 0x0004303B);  // 00043036 call 0x00042F00
        c.esp = c.esp + 0x4u;  // 0004303B add esp, 0x04
    }
    c.eax = R32(c.esi + 0x2Cu);  // 0004303E mov eax, [esi+0x2C]
    c.ebx = R32(c.eax + 0x4u);  // 00043041 mov ebx, [eax+0x04]
    c.ebp = 0u;  // 00043044 xor ebp, ebp
    c.ecx = c.ebx;  // 00043046 mov ecx, ebx
    c.edx = c.esi + 0x4u;  // 00043048 lea edx, [esi+0x04]
    c.ecx = c.ecx & 0xFFFFFFFCu;  // 0004304B and ecx, 0xFFFFFFFC
    W32(c.esp + 0x18u, c.ebp);  // 0004304E mov [esp+0x18], ebp
    W32(c.esp + 0x14u, 0x1u);  // 00043052 mov dword ptr [esp+0x14], 0x01
    c.edi = 0u;  // 0004305A xor edi, edi
    W32(c.esp + 0x10u, c.edx);  // 0004305C mov [esp+0x10], edx
    W32(c.esp + 0x18u, 0xAu);  // 00043060 mov dword ptr [esp+0x18], 0x0A
loc_00043068:
    c.eax = R32(c.esp + 0x10u);  // 00043068 mov eax, [esp+0x10]
    c.eax = R32(c.eax);  // 0004306C mov eax, [eax]
    if (c.eax == 0) goto loc_00043082;  // 00043070 jz 0x00043082
loc_00043072:
    c.edx = R32(c.eax + 0x4u);  // 00043072 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00043075 mov eax, [eax+0x08]
    c.edx = c.edx & 0xFFFFFFFCu;  // 00043078 and edx, 0xFFFFFFFC
    c.ebp = c.ebp + 1u;  // 0004307B inc ebp
    c.edi = c.edi + c.edx;  // 0004307C add edi, edx
    if (c.eax != 0) goto loc_00043072;  // 00043080 jnz 0x00043072
loc_00043082:
    c.edx = R32(c.esp + 0x10u);  // 00043082 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x18u);  // 00043086 mov eax, [esp+0x18]
    c.edx = c.edx + 0x4u;  // 0004308A add edx, 0x04
    c.eax = c.eax - 1u;  // 0004308D dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.edx);  // 0004308E mov [esp+0x10], edx
    W32(c.esp + 0x18u, c.eax);  // 00043092 mov [esp+0x18], eax
    if (ua != 0) goto loc_00043068;  // 00043096 jnz 0x00043068
    W32(c.esp + 0x18u, c.ebp);  // 00043098 mov [esp+0x18], ebp
    c.ecx = c.ecx + c.edi;  // 0004309C add ecx, edi
    c.edx = c.esi + 0x34u;  // 0004309E lea edx, [esi+0x34]
    W32(c.esp + 0x10u, 0x7Fu);  // 000430A1 mov dword ptr [esp+0x10], 0x7F
    // 000430A9 lea esp, [esp] (filler)
loc_000430B0:
    c.eax = R32(c.edx + 0xCu);  // 000430B0 mov eax, [edx+0x0C]
    if (c.eax == c.edx) goto loc_000430D7;  // 000430B5 jz 0x000430D7
    goto loc_000430C0;  // 000430B7 jmp 0x000430C0
loc_000430C0:
    W32(c.esp + 0x14u, R32(c.esp + 0x14u) + 1u);  // 000430C0 inc [esp+0x14]
    c.ebp = R32(c.eax + 0x4u);  // 000430C4 mov ebp, [eax+0x04]
    c.eax = R32(c.eax + 0xCu);  // 000430C7 mov eax, [eax+0x0C]
    c.ebp = c.ebp & 0xFFFFFFFCu;  // 000430CA and ebp, 0xFFFFFFFC
    c.ecx = c.ecx + c.ebp;  // 000430CD add ecx, ebp
    if (c.eax != c.edx) goto loc_000430C0;  // 000430D1 jnz 0x000430C0
    c.ebp = R32(c.esp + 0x18u);  // 000430D3 mov ebp, [esp+0x18]
loc_000430D7:
    c.eax = R32(c.esp + 0x10u);  // 000430D7 mov eax, [esp+0x10]
    c.edx = c.edx + 0x8u;  // 000430DB add edx, 0x08
    c.eax = c.eax - 1u;  // 000430DE dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 000430DF mov [esp+0x10], eax
    if (ua != 0) goto loc_000430B0;  // 000430E3 jnz 0x000430B0
    c.eax = R32(c.esp + 0x14u);  // 000430E5 mov eax, [esp+0x14]
    W32(c.esp + 0x20u, c.eax);  // 000430E9 mov [esp+0x20], eax
    c.eax = R32(c.esi + 0x464u);  // 000430ED mov eax, [esi+0x464]
    c.edx = c.eax;  // 000430F3 mov edx, eax
    c.edx = c.edx - c.ecx;  // 000430F5 sub edx, ecx
    W32(c.esp + 0x1Cu, c.eax);  // 000430F7 mov [esp+0x1C], eax
    c.eax = R32(c.esi + 0x450u);  // 000430FB mov eax, [esi+0x450]
    W32(c.esp + 0x3Cu, c.ecx);  // 00043101 mov [esp+0x3C], ecx
    c.ecx = R32(c.esi + 0x460u);  // 00043105 mov ecx, [esi+0x460]
    W32(c.esp + 0x28u, c.eax);  // 0004310B mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x48u);  // 0004310F mov eax, [esp+0x48]
    W32(c.esp + 0x38u, c.edx);  // 00043113 mov [esp+0x38], edx
    c.edx = R32(c.esi + 0x470u);  // 00043117 mov edx, [esi+0x470]
    W32(c.esp + 0x34u, c.edi);  // 0004311D mov [esp+0x34], edi
    W32(c.esp + 0x2Cu, c.ecx);  // 00043121 mov [esp+0x2C], ecx
    c.ebx = c.ebx & 0xFFFFFFFCu;  // 00043125 and ebx, 0xFFFFFFFC
    W32(c.esp + 0x24u, c.ebp);  // 00043128 mov [esp+0x24], ebp
    W32(c.esp + 0x40u, c.ebx);  // 0004312C mov [esp+0x40], ebx
    c.ecx = 0xAu;  // 00043130 mov ecx, 0x0A
    c.esi = c.esp + 0x1Cu;  // 00043135 lea esi, [esp+0x1C]
    c.edi = c.eax;  // 00043139 mov edi, eax
    W32(c.esp + 0x30u, c.edx);  // 0004313B mov [esp+0x30], edx
    x86_rep_movs(c, kernel::g_base, 4);  // 0004313F rep movsd
    c.edi = Pop(c);  // 00043141 pop edi
    c.esi = Pop(c);  // 00043142 pop esi
    c.ebp = Pop(c);  // 00043143 pop ebp
    c.ebx = Pop(c);  // 00043144 pop ebx
    c.esp = c.esp + 0x34u;  // 00043145 add esp, 0x34
    return Ret(c);  // 00043148 ret
}

// CallScratch (00043150)
// a call into recompiled code with registers set for it, leaving eax, ecx and edx as the callee leaves them (the
// caller's ebx, esi, edi, ebp and esp kept)
void CallScratch(X86Context& c) {
    c.esp = c.esp - 0x28u;  // 00043150 sub esp, 0x28
    c.eax = c.esp;  // 00043153 lea eax, [esp]
    Push(c, c.eax);  // 00043156 push eax
    CallAt(c, 0x00043020, 0x0004315C);  // 00043157 call 0x00043020
    c.esp = c.esp + 0x2Cu;  // 0004315C add esp, 0x2C
    return Ret(c);  // 0004315F ret
}

// Str_AppendBounded (00044330)
// Str_AppendBounded: src (nothing for none) appended to buf at the length *len, one character at a time while the
// length is below max (signed), the length kept up to date; buf ends in a 0 there. eax the end, ecx and edx as the
// game's loop leaves them
void Str_AppendBounded(X86Context& c) {
    c.ecx = R32(c.esp + 0x10u);  // 00044330 mov ecx, [esp+0x10]
    if (c.ecx == 0) goto loc_0004436B;  // 00044336 jz 0x0004436B
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 00044338 mov dl, byte ptr [ecx]
    Push(c, c.esi);  // 0004433A push esi
    c.esi = R32(c.esp + 0xCu);  // 0004433B mov esi, [esp+0x0C]
    c.eax = R32(c.esi);  // 0004433F mov eax, [esi]
    Push(c, c.edi);  // 00044341 push edi
    c.eax = c.eax + R32(c.esp + 0xCu);  // 00044342 add eax, [esp+0x0C]
    if ((c.edx & 0xFF) == 0) goto loc_00044366;  // 00044348 jz 0x00044366
    c.edi = R32(c.esp + 0x14u);  // 0004434A mov edi, [esp+0x14]
    // 0004434E mov edi, edi (filler)
loc_00044350:
    c.edx = R32(c.esi);  // 00044350 mov edx, [esi]
    if (int32_t(c.edx) >= int32_t(c.edi)) goto loc_00044366;  // 00044354 jnl 0x00044366
    c.edx = c.edx + 1u;  // 00044356 inc edx
    W32(c.esi, c.edx);  // 00044357 mov [esi], edx
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 00044359 mov dl, byte ptr [ecx]
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 0004435B mov byte ptr [eax], dl
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 0004435D mov dl, byte ptr [ecx+0x01]
    c.eax = c.eax + 1u;  // 00044360 inc eax
    c.ecx = c.ecx + 1u;  // 00044361 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_00044350;  // 00044364 jnz 0x00044350
loc_00044366:
    c.edi = Pop(c);  // 00044366 pop edi
    W8(c.eax, uint8_t(0x0u));  // 00044367 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0004436A pop esi
loc_0004436B:
    return Ret(c);  // 0004436B ret
}

// SmallHeap_Destroy (00044810)
// SmallHeap_Destroy: each pool's blocks and the pool itself freed
void SmallHeap_Destroy(X86Context& c) {
    Push(c, c.ebx);  // 00044810 push ebx
    c.ebx = c.ecx;  // 00044811 mov ebx, ecx
    c.eax = R32(c.ebx);  // 00044813 mov eax, [ebx]
    Push(c, c.esi);  // 00044815 push esi
    c.esi = c.ebx + 0x4u;  // 00044816 lea esi, [ebx+0x04]
    c.ecx = c.ebx + c.eax * 4 + 0x4u;  // 00044819 lea ecx, [ebx+eax*4+0x04]
    if (c.esi == c.ecx) goto loc_00044848;  // 0004481F jz 0x00044848
    Push(c, c.edi);  // 00044821 push edi
loc_00044822:
    c.edi = R32(c.esi);  // 00044822 mov edi, [esi]
    if (c.edi != 0) {  // 00044826 jz 0x0004483A
        c.edx = R32(c.edi + 0x18u);  // 00044828 mov edx, [edi+0x18]
        Push(c, c.edx);  // 0004482B push edx
        CallAt(c, 0x000428D0, 0x00044831);  // 0004482C call 0x000428D0
        Push(c, c.edi);  // 00044831 push edi
        CallAt(c, 0x000428D0, 0x00044837);  // 00044832 call 0x000428D0
        c.esp = c.esp + 0x8u;  // 00044837 add esp, 0x08
    }
    c.eax = R32(c.ebx);  // 0004483A mov eax, [ebx]
    c.esi = c.esi + 0x4u;  // 0004483C add esi, 0x04
    c.ecx = c.ebx + c.eax * 4 + 0x4u;  // 0004483F lea ecx, [ebx+eax*4+0x04]
    if (c.esi != c.ecx) goto loc_00044822;  // 00044845 jnz 0x00044822
    c.edi = Pop(c);  // 00044847 pop edi
loc_00044848:
    c.esi = Pop(c);  // 00044848 pop esi
    c.ebx = Pop(c);  // 00044849 pop ebx
    return Ret(c);  // 0004484A ret
}

// KeyList_Contains (00013DF0)
// KeyList_Contains: whether a list (its first node at list +0x10, its end the sentinel at list +0x14; a node's next
// at +0, its key at +8) holds the key at *key. The game stops before the last node (the one whose next is 0), and an
// empty list or a lone node is "no". Returns in al (eax's other bytes as the next link leaves them); edx as the game
// leaves it
void KeyList_Contains(X86Context& c) {
    c.ecx = R32(c.edx + 0x10u);  // 00013DF0 mov ecx, [edx+0x10]
    if (c.ecx != 0) {  // 00013DF5 jz 0x00013DFB
        c.eax = R32(c.ecx);  // 00013DF7 mov eax, [ecx]
        goto loc_00013DFD;  // 00013DF9 jmp 0x00013DFD
    }
    c.eax = 0u;  // 00013DFB xor eax, eax
loc_00013DFD:
    c.edx = c.edx + 0x14u;  // 00013DFD add edx, 0x14
    if (c.ecx == c.edx) goto loc_00013E1D;  // 00013E02 jz 0x00013E1D
    if (c.eax == 0) goto loc_00013E1D;  // 00013E06 jz 0x00013E1D
    c.edx = R32(c.esp + 0x4u);  // 00013E08 mov edx, [esp+0x04]
    c.edx = R32(c.edx);  // 00013E0C mov edx, [edx]
    // 00013E0E mov edi, edi (filler)
loc_00013E10:
    if (R32(c.ecx + 0x8u) == c.edx) goto loc_00013E1F;  // 00013E13 jz 0x00013E1F
    c.ecx = c.eax;  // 00013E15 mov ecx, eax
    c.eax = R32(c.eax);  // 00013E17 mov eax, [eax]
    if (c.eax != 0) goto loc_00013E10;  // 00013E1B jnz 0x00013E10
loc_00013E1D:
    c.ecx = 0u;  // 00013E1D xor ecx, ecx
loc_00013E1F:
    SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);  // 00013E21 setnz al
    return Ret(c, 0x4);  // 00013E24 ret 0x04
}

// Vec3_IsNonZero (00013E30)
// Vec3_IsNonZero: 1 when any of a vector's three floats differs from 0.0 (0x00922eb8) or is not a number, else 0;
// xmm0 the zero and xmm1 the last float read (movss loads), as the game leaves them
void Vec3_IsNonZero(X86Context& c) {
    LoadSS(c, 1, R32(c.ecx));  // 00013E30 movss xmm1, dword ptr [ecx]
    LoadSS(c, 0, R32(0x922EB8u));  // 00013E34 movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00013E3F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00013E64;  // 00013E43 jp 0x00013E64
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 00013E45 movss xmm1, dword ptr [ecx+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00013E4D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00013E64;  // 00013E51 jp 0x00013E64
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 00013E53 movss xmm1, dword ptr [ecx+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00013E5B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00013E64;  // 00013E5F jp 0x00013E64
    c.eax = 0u;  // 00013E61 xor eax, eax
    return Ret(c);  // 00013E63 ret
loc_00013E64:
    c.eax = 0x1u;  // 00013E64 mov eax, 0x01
    return Ret(c);  // 00013E69 ret
}

// HandleTable256_Init (00014780)
// HandleTable256_Init: a table of 256 handles reset: its 256 slots (+0x20, 8 bytes each) set to 0 and 1, the count
// +0x820 to 0 and its 256-bit free mask (+0) all set; ecx the last mask word and edx its index, as the game leaves
// them
void HandleTable256_Init(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00014780 push ebx
    Push(c, c.esi);  // 00014781 push esi
    c.esi = 0u;  // 00014782 xor esi, esi
    W32(c.eax + 0x1Cu, c.esi);  // 00014784 mov [eax+0x1C], esi
    W32(c.eax + 0x18u, c.esi);  // 00014787 mov [eax+0x18], esi
    W32(c.eax + 0x14u, c.esi);  // 0001478A mov [eax+0x14], esi
    W32(c.eax + 0x10u, c.esi);  // 0001478D mov [eax+0x10], esi
    W32(c.eax + 0xCu, c.esi);  // 00014790 mov [eax+0x0C], esi
    W32(c.eax + 0x8u, c.esi);  // 00014793 mov [eax+0x08], esi
    W32(c.eax + 0x4u, c.esi);  // 00014796 mov [eax+0x04], esi
    W32(c.eax, c.esi);  // 00014799 mov [eax], esi
    c.ecx = c.eax + 0x20u;  // 0001479B lea ecx, [eax+0x20]
    c.edx = 0x100u;  // 0001479E mov edx, 0x100
loc_000147A3:
    W32(c.ecx, c.esi);  // 000147A3 mov [ecx], esi
    W32(c.ecx + 0x4u, 0x1u);  // 000147A5 mov dword ptr [ecx+0x04], 0x01
    c.ecx = c.ecx + 0x8u;  // 000147AC add ecx, 0x08
    c.edx = c.edx - 1u;  // 000147AF dec edx
    if (c.edx != 0) goto loc_000147A3;  // 000147B0 jnz 0x000147A3
    W32(c.eax + 0x820u, c.esi);  // 000147B2 mov [eax+0x820], esi
loc_000147B8:
    c.ecx = c.esi;  // 000147B8 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 000147BA and ecx, 0x1F
    c.edx = c.esi;  // 000147BD mov edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 000147BF sar edx, 0x05
    c.ebx = 0x1u;  // 000147C2 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 000147C7 shl ebx, cl
    c.ecx = R32(c.eax + c.edx * 4);  // 000147C9 mov ecx, [eax+edx*4]
    c.ecx = c.ecx | c.ebx;  // 000147CC or ecx, ebx
    c.esi = c.esi + 1u;  // 000147CE inc esi
    ua = c.esi; ub = 0x100u;
    W32(c.eax + c.edx * 4, c.ecx);  // 000147D5 mov [eax+edx*4], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_000147B8;  // 000147D8 jl 0x000147B8
    c.esi = Pop(c);  // 000147DA pop esi
    c.ebx = Pop(c);  // 000147DB pop ebx
    return Ret(c);  // 000147DC ret
}

// HandleTable_Alloc (000147E0)
// a handle table's allocation (the table in eax, the handle written to ebx): the first free bit of its bit set found
// with a stack iterator, cleared, and the handle made from the slot's serial (+off, 8-byte slots) shifted over the
// index; no free bit calls the table's full handler first. Returns ebx
void HandleTable_Alloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x10u;  // 000147E0 sub esp, 0x10
    Push(c, c.esi);  // 000147E3 push esi
    c.esi = c.eax;  // 000147E4 mov esi, eax
    c.eax = R32(c.esi);  // 000147E6 mov eax, [esi]
    Push(c, c.edi);  // 000147E8 push edi
    c.edx = c.esp + 0x8u;  // 000147E9 lea edx, [esp+0x08]
    W32(c.esp + 0x8u, c.esi);  // 000147ED mov [esp+0x08], esi
    W32(c.esp + 0xCu, c.eax);  // 000147F1 mov [esp+0x0C], eax
    W32(c.esp + 0x10u, 0x0u);  // 000147F5 mov dword ptr [esp+0x10], 0x00
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 000147FD mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x000152B0, 0x0001480A);  // 00014805 call 0x000152B0
    c.edi = R32(c.esp + 0x14u);  // 0001480A mov edi, [esp+0x14]
    c.ecx = c.edi;  // 0001480E mov ecx, edi
    c.ecx = c.ecx & 0x1Fu;  // 00014810 and ecx, 0x1F
    c.edx = 0x1u;  // 00014813 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 00014818 shl edx, cl
    c.eax = c.edi;  // 0001481A mov eax, edi
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 0001481C sar eax, 0x05
    c.ecx = R32(c.esi + c.eax * 4);  // 0001481F mov ecx, [esi+eax*4]
    c.edx = ~c.edx;  // 00014822 not edx
    c.ecx = c.ecx & c.edx;  // 00014824 and ecx, edx
    ua = c.edi; ub = 0xFFFFFFFFu;
    W32(c.esi + c.eax * 4, c.ecx);  // 00014829 mov [esi+eax*4], ecx
    if (ua == ub) {  // 0001482C jnz 0x00014833
        CallAt(c, 0x00014DD0, 0x00014833);  // 0001482E call 0x00014DD0
    }
    c.esi = R32(c.esi + c.edi * 8 + 0x24u);  // 00014833 mov esi, [esi+edi*8+0x24]
    c.esi = c.esi << 8u;  // 00014837 shl esi, 0x08
    c.esi = c.esi | c.edi;  // 0001483A or esi, edi
    c.edi = Pop(c);  // 0001483C pop edi
    W32(c.ebx, c.esi);  // 0001483D mov [ebx], esi
    c.eax = c.ebx;  // 0001483F mov eax, ebx
    c.esi = Pop(c);  // 00014841 pop esi
    c.esp = c.esp + 0x10u;  // 00014842 add esp, 0x10
    return Ret(c);  // 00014845 ret
}

// HandleTable256_Free (00014850)
// HandleTable256_Free: a handle (its slot in the low byte, the slot's serial above it) given back when its serial
// matches: the slot's bit set in the free mask (+0), its serial (+0x24) moved on and its value (+0x20) cleared;
// eax, ecx and edx as the game leaves them
void HandleTable256_Free(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00014850 mov eax, [esp+0x04]
    if (c.eax == 0) goto loc_00014895;  // 00014856 jz 0x00014895
    c.edx = c.eax;  // 00014858 mov edx, eax
    c.edx = c.edx & 0xFFu;  // 0001485A and edx, 0xFF
    if (int32_t(c.edx) >= int32_t(0x100u)) goto loc_00014895;  // 00014866 jnl 0x00014895
    c.ecx = R32(c.esi + c.edx * 8 + 0x24u);  // 00014868 mov ecx, [esi+edx*8+0x24]
    c.eax = c.eax >> 8u;  // 0001486C shr eax, 0x08
    if (c.ecx != c.eax) goto loc_00014895;  // 00014871 jnz 0x00014895
    Push(c, c.edi);  // 00014873 push edi
    c.ecx = c.edx;  // 00014874 mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 00014876 and ecx, 0x1F
    c.edi = 0x1u;  // 00014879 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 0001487E shl edi, cl
    c.eax = c.edx;  // 00014880 mov eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 00014882 sar eax, 0x05
    W32(c.esi + c.eax * 4, R32(c.esi + c.eax * 4) | c.edi);  // 00014885 or [esi+eax*4], edi
    W32(c.esi + c.edx * 8 + 0x24u, R32(c.esi + c.edx * 8 + 0x24u) + 1u);  // 00014888 inc [esi+edx*8+0x24]
    W32(c.esi + c.edx * 8 + 0x20u, 0x0u);  // 0001488C mov dword ptr [esi+edx*8+0x20], 0x00
    c.edi = Pop(c);  // 00014894 pop edi
loc_00014895:
    return Ret(c, 0x4);  // 00014895 ret 0x04
}

// Func_00014E40 (00014E40)
// IntHashMap_Find: the map in esi, the key's address in ecx, out in eax
void Func_00014E40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esi + 0x20u);  // 00014E40 mov edx, [esi+0x20]
    c.esp = c.esp - 0x8u;  // 00014E43 sub esp, 0x08
    Push(c, c.ebx);  // 00014E46 push ebx
    c.ebx = R32(c.esi + 0x24u);  // 00014E47 mov ebx, [esi+0x24]
    Push(c, c.edi);  // 00014E4A push edi
    c.edi = R32(c.ecx);  // 00014E4B mov edi, [ecx]
    c.ecx = c.edi;  // 00014E4D mov ecx, edi
    c.ecx = c.ecx ^ 0xDEADBEEFu;  // 00014E4F xor ecx, 0xDEADBEEF
    c.ecx = c.ecx & c.edx;  // 00014E55 and ecx, edx
    if (c.ebx <= c.ecx) {  // 00014E59 jnbe 0x00014E64
        c.edx = c.edx >> 1u;  // 00014E5B shr edx, 0x01
        c.ebx = c.ebx | 0xFFFFFFFFu;  // 00014E5D or ebx, 0xFFFFFFFF
        c.ebx = c.ebx - c.edx;  // 00014E60 sub ebx, edx
        c.ecx = c.ecx + c.ebx;  // 00014E62 add ecx, ebx
    }
    c.edx = R32(c.esi + 0x14u);  // 00014E64 mov edx, [esi+0x14]
    c.ebx = R32(c.edx + c.ecx * 4 + 0x4u);  // 00014E67 mov ebx, [edx+ecx*4+0x04]
    c.edx = c.edx + c.ecx * 4;  // 00014E6B lea edx, [edx+ecx*4]
    c.ecx = R32(c.edx);  // 00014E6E mov ecx, [edx]
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0x8u, c.ecx);  // 00014E72 mov [esp+0x08], ecx
    if (ua == ub) goto loc_00014E8F;  // 00014E76 jz 0x00014E8F
    c.edx = c.ebx;  // 00014E78 mov edx, ebx
    // 00014E7A lea ebx, [ebx] (filler)
loc_00014E80:
    if (int32_t(R32(c.ecx + 0x8u)) >= int32_t(c.edi)) goto loc_00014E9A;  // 00014E83 jnl 0x00014E9A
    c.ecx = R32(c.ecx);  // 00014E85 mov ecx, [ecx]
    if (c.ecx != c.edx) goto loc_00014E80;  // 00014E89 jnz 0x00014E80
    W32(c.esp + 0x8u, c.ecx);  // 00014E8B mov [esp+0x08], ecx
loc_00014E8F:
    c.ecx = R32(c.esi + 0x8u);  // 00014E8F mov ecx, [esi+0x08]
    c.edi = Pop(c);  // 00014E92 pop edi
    W32(c.eax, c.ecx);  // 00014E93 mov [eax], ecx
    c.ebx = Pop(c);  // 00014E95 pop ebx
    c.esp = c.esp + 0x8u;  // 00014E96 add esp, 0x08
    return Ret(c);  // 00014E99 ret
loc_00014E9A:
    ua = c.edi; ub = R32(c.ecx + 0x8u);
    W32(c.esp + 0x8u, c.ecx);  // 00014E9D mov [esp+0x08], ecx
    if (int32_t(ua) < int32_t(ub)) {  // 00014EA1 jnl 0x00014EB8
        c.ecx = R32(c.esi + 0x8u);  // 00014EA3 mov ecx, [esi+0x08]
        W32(c.esp + 0xCu, c.ecx);  // 00014EA6 mov [esp+0x0C], ecx
        c.ecx = c.esp + 0xCu;  // 00014EAA lea ecx, [esp+0x0C]
        c.edx = R32(c.ecx);  // 00014EAE mov edx, [ecx]
        c.edi = Pop(c);  // 00014EB0 pop edi
        W32(c.eax, c.edx);  // 00014EB1 mov [eax], edx
        c.ebx = Pop(c);  // 00014EB3 pop ebx
        c.esp = c.esp + 0x8u;  // 00014EB4 add esp, 0x08
        return Ret(c);  // 00014EB7 ret
    }
    c.ecx = c.esp + 0x8u;  // 00014EB8 lea ecx, [esp+0x08]
    c.edx = R32(c.ecx);  // 00014EBC mov edx, [ecx]
    c.edi = Pop(c);  // 00014EBE pop edi
    W32(c.eax, c.edx);  // 00014EBF mov [eax], edx
    c.ebx = Pop(c);  // 00014EC1 pop ebx
    c.esp = c.esp + 0x8u;  // 00014EC2 add esp, 0x08
    return Ret(c);  // 00014EC5 ret
}

// BitIterNext (000152B0)
// a bit set's iterator (it: the words +0, the word being read +4, its index +8, the bit found +0xc) moved to the next
// set bit, over words 0..last; -1 in +8 and +0xc at the end (and nothing when +8 is already -1). Returns the bit's
// number (or 0 at the end, -1 when already there); ecx the bit (or -1), as the game leaves it
void BitIterNext(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edx + 0x8u);  // 000152B0 mov eax, [edx+0x08]
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 000152B3 or ecx, 0xFFFFFFFF
    c.esp = c.esp - 0x8u;  // 000152B6 sub esp, 0x08
    if (c.eax == c.ecx) goto loc_00015321;  // 000152BB jz 0x00015321
    c.eax = R32(c.edx + 0x4u);  // 000152BD mov eax, [edx+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 000152C2 push esi
    if (ua != 0) goto loc_000152DD;  // 000152C3 jnz 0x000152DD
loc_000152C5:
    c.eax = R32(c.edx + 0x8u);  // 000152C5 mov eax, [edx+0x08]
    if (int32_t(c.eax) >= int32_t(0x7u)) goto loc_000152DD;  // 000152CB jnl 0x000152DD
    c.esi = R32(c.edx);  // 000152CD mov esi, [edx]
    c.eax = c.eax + 1u;  // 000152CF inc eax
    W32(c.edx + 0x8u, c.eax);  // 000152D0 mov [edx+0x08], eax
    c.eax = R32(c.esi + c.eax * 4);  // 000152D3 mov eax, [esi+eax*4]
    ua = c.eax;
    W32(c.edx + 0x4u, c.eax);  // 000152D8 mov [edx+0x04], eax
    if (ua == 0) goto loc_000152C5;  // 000152DB jz 0x000152C5
loc_000152DD:
    c.eax = R32(c.edx + 0x4u);  // 000152DD mov eax, [edx+0x04]
    if (c.eax != 0) {  // 000152E2 jz 0x0001531A
        Push(c, c.ebx);  // 000152E4 push ebx
        W32(c.esp + 0x8u, c.eax);  // 000152E5 mov [esp+0x08], eax
        c.eax = R32(c.esp + 0x8u);  // 000152E9 mov eax, [esp+0x08]
        { uint32_t s = (uint32_t)c.eax; if (s) { c.ebx = (uint32_t)(__builtin_ctz(s)); } }  // 000152ED bsf ebx, eax
        W32(c.esp + 0xCu, c.ebx);  // 000152F0 mov [esp+0x0C], ebx
        c.ecx = R32(c.esp + 0xCu);  // 000152F4 mov ecx, [esp+0x0C]
        c.esi = R32(c.edx + 0x4u);  // 000152F8 mov esi, [edx+0x04]
        c.eax = 0x1u;  // 000152FB mov eax, 0x01
        c.eax = c.eax << (c.ecx & 31);  // 00015300 shl eax, cl
        c.ebx = Pop(c);  // 00015302 pop ebx
        c.eax = ~c.eax;  // 00015303 not eax
        c.esi = c.esi & c.eax;  // 00015305 and esi, eax
        c.eax = R32(c.edx + 0x8u);  // 00015307 mov eax, [edx+0x08]
        c.eax = c.eax << 5u;  // 0001530A shl eax, 0x05
        c.eax = c.eax + c.ecx;  // 0001530D add eax, ecx
        W32(c.edx + 0x4u, c.esi);  // 0001530F mov [edx+0x04], esi
        W32(c.edx + 0xCu, c.eax);  // 00015312 mov [edx+0x0C], eax
        c.esi = Pop(c);  // 00015315 pop esi
        c.esp = c.esp + 0x8u;  // 00015316 add esp, 0x08
        return Ret(c);  // 00015319 ret
    }
    W32(c.edx + 0xCu, c.ecx);  // 0001531A mov [edx+0x0C], ecx
    W32(c.edx + 0x8u, c.ecx);  // 0001531D mov [edx+0x08], ecx
    c.esi = Pop(c);  // 00015320 pop esi
loc_00015321:
    c.esp = c.esp + 0x8u;  // 00015321 add esp, 0x08
    return Ret(c);  // 00015324 ret
}

// BuyHead (00015540)
// a list's head node of `size` bytes from Z_Malloc, linked to itself (next +0, prev +4). ecx the exception list head
// as the game's frame puts it back
void BuyHead(X86Context& c) {
    Push(c, c.ebp);  // 00015540 push ebp
    c.ebp = c.esp;  // 00015541 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00015543 push 0xFFFFFFFF
    Push(c, 0x372580u);  // 00015545 push 0x372580
    c.eax = R32(c.fs_base);  // 0001554A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00015550 push eax
    W32(c.fs_base, c.esp);  // 00015551 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00015558 sub esp, 0x1C
    Push(c, c.ebx);  // 0001555B push ebx
    Push(c, c.esi);  // 0001555C push esi
    Push(c, c.edi);  // 0001555D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0001555E mov [ebp-0x10], esp
    Push(c, 0x2Cu);  // 00015561 push 0x2C
    CallAt(c, 0x00042C10, 0x00015568);  // 00015563 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00015568 add esp, 0x04
    W32(c.ebp - 0x14u, c.eax);  // 0001556B mov [ebp-0x14], eax
    W32(c.ebp - 0x4u, 0x0u);  // 0001556E mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.eax);  // 00015575 mov [ebp-0x18], eax
    W32(c.ebp - 0x1Cu, c.eax);  // 00015578 mov [ebp-0x1C], eax
    if (c.eax != 0) {  // 0001557D jz 0x00015581
        W32(c.eax, c.eax);  // 0001557F mov [eax], eax
    }
    W32(c.ebp - 0x20u, 0x1u);  // 00015581 mov dword ptr [ebp-0x20], 0x01
    c.ecx = c.eax + 0x4u;  // 00015588 lea ecx, [eax+0x04]
    W32(c.ebp - 0x24u, c.ecx);  // 0001558B mov [ebp-0x24], ecx
    W32(c.ebp - 0x28u, c.ecx);  // 0001558E mov [ebp-0x28], ecx
    if (c.ecx != 0) {  // 00015593 jz 0x00015597
        W32(c.ecx, c.eax);  // 00015595 mov [ecx], eax
    }
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 00015597 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    c.ecx = R32(c.ebp - 0xCu);  // 0001559E mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 000155A1 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 000155A8 pop edi
    c.esi = Pop(c);  // 000155A9 pop esi
    c.ebx = Pop(c);  // 000155AA pop ebx
    c.esp = c.ebp;  // 000155AB mov esp, ebp
    c.ebp = Pop(c);  // 000155AD pop ebp
    return Ret(c);  // 000155AE ret
}

// Insert8 (00015760)
// std_list_Insert8: a node holding the value read through `value` made before `where`, the list's size (+8) grown,
// the node linked in after its prev
void Insert8(X86Context& c) {
    Push(c, c.esi);  // 00015760 push esi
    Push(c, c.edi);  // 00015761 push edi
    c.edi = R32(c.esp + 0x10u);  // 00015762 mov edi, [esp+0x10]
    c.eax = R32(c.edi + 0x4u);  // 00015766 mov eax, [edi+0x04]
    Push(c, c.eax);  // 00015769 push eax
    Push(c, c.edi);  // 0001576A push edi
    CallAt(c, 0x00015850, 0x00015770);  // 0001576B call 0x00015850
    c.edx = R32(c.esp + 0xCu);  // 00015770 mov edx, [esp+0x0C]
    c.ecx = 0x1u;  // 00015774 mov ecx, 0x01
    c.esi = c.eax;  // 00015779 mov esi, eax
    CallAt(c, 0x00028B40, 0x00015780);  // 0001577B call 0x00028B40
    W32(c.edi + 0x4u, c.esi);  // 00015780 mov [edi+0x04], esi
    c.ecx = R32(c.esi + 0x4u);  // 00015783 mov ecx, [esi+0x04]
    c.edi = Pop(c);  // 00015786 pop edi
    W32(c.ecx, c.esi);  // 00015787 mov [ecx], esi
    c.esi = Pop(c);  // 00015789 pop esi
    return Ret(c, 0x8);  // 0001578A ret 0x08
}

// ResourceManager_Create (00023900)
// ResourceManager_Create (the 0x190-byte managers): a manager allocated, registered, its 0x63 slots cleared and its
// vtable set, then kept in its global (0 if the allocation failed). eax and ecx 0 as the clear leaves them, edx the
// manager (eax and edx 0 and ecx the allocator's when it failed)
void ResourceManager_Create(X86Context& c) {
    Push(c, 0x190u);  // 00023900 push 0x190
    Push(c, 0x4u);  // 00023905 push 0x04
    CallAt(c, 0x00042C60, 0x0002390C);  // 00023907 call 0x00042C60
    c.edx = c.eax;  // 0002390C mov edx, eax
    c.esp = c.esp + 0x8u;  // 0002390E add esp, 0x08
    if (c.edx != 0) {  // 00023913 jz 0x0002394D
        W32(c.edx, 0x838220u);  // 00023915 mov dword ptr [edx], 0x838220
        c.eax = R32(0x9719F8u);  // 0002391B mov eax, [0x009719F8]
        if (int32_t(c.eax) < int32_t(0x14u)) {  // 00023923 jnl 0x00023932
            W32(c.eax * 4 + 0x9719FCu, c.edx);  // 00023925 mov [eax*4+0x9719FC], edx
            W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 0002392C inc [0x009719F8]
        }
        Push(c, c.edi);  // 00023932 push edi
        c.edi = c.edx + 0x4u;  // 00023933 lea edi, [edx+0x04]
        c.ecx = 0x63u;  // 00023936 mov ecx, 0x63
        c.eax = 0u;  // 0002393B xor eax, eax
        x86_rep_stos(c, kernel::g_base, 4);  // 0002393D rep stosd
        W32(c.edx, 0x83BE98u);  // 0002393F mov dword ptr [edx], 0x83BE98
        W32(0x95F6ACu, c.edx);  // 00023945 mov [0x0095F6AC], edx
        c.edi = Pop(c);  // 0002394B pop edi
        return Ret(c);  // 0002394C ret
    }
    W32(0x95F6ACu, 0x0u);  // 0002394D mov dword ptr [0x0095F6AC], 0x00
    return Ret(c);  // 00023957 ret
}

// ResourceManager_Create_00023960 (00023960)
// ResourceManager_Create (the 0x190-byte managers): a manager allocated, registered, its 0x63 slots cleared and its
// vtable set, then kept in its global (0 if the allocation failed). eax and ecx 0 as the clear leaves them, edx the
// manager (eax and edx 0 and ecx the allocator's when it failed)
void ResourceManager_Create_00023960(X86Context& c) {
    Push(c, 0x190u);  // 00023960 push 0x190
    Push(c, 0x4u);  // 00023965 push 0x04
    CallAt(c, 0x00042C60, 0x0002396C);  // 00023967 call 0x00042C60
    c.edx = c.eax;  // 0002396C mov edx, eax
    c.esp = c.esp + 0x8u;  // 0002396E add esp, 0x08
    if (c.edx != 0) {  // 00023973 jz 0x000239AD
        W32(c.edx, 0x838220u);  // 00023975 mov dword ptr [edx], 0x838220
        c.eax = R32(0x9719F8u);  // 0002397B mov eax, [0x009719F8]
        if (int32_t(c.eax) < int32_t(0x14u)) {  // 00023983 jnl 0x00023992
            W32(c.eax * 4 + 0x9719FCu, c.edx);  // 00023985 mov [eax*4+0x9719FC], edx
            W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 0002398C inc [0x009719F8]
        }
        Push(c, c.edi);  // 00023992 push edi
        c.edi = c.edx + 0x4u;  // 00023993 lea edi, [edx+0x04]
        c.ecx = 0x63u;  // 00023996 mov ecx, 0x63
        c.eax = 0u;  // 0002399B xor eax, eax
        x86_rep_stos(c, kernel::g_base, 4);  // 0002399D rep stosd
        W32(c.edx, 0x83BEB0u);  // 0002399F mov dword ptr [edx], 0x83BEB0
        W32(0x95F6B0u, c.edx);  // 000239A5 mov [0x0095F6B0], edx
        c.edi = Pop(c);  // 000239AB pop edi
        return Ret(c);  // 000239AC ret
    }
    W32(0x95F6B0u, 0x0u);  // 000239AD mov dword ptr [0x0095F6B0], 0x00
    return Ret(c);  // 000239B7 ret
}

// ResourceManager_Create_000239C0 (000239C0)
// ResourceManager_Create (the 0x190-byte managers): a manager allocated, registered, its 0x63 slots cleared and its
// vtable set, then kept in its global (0 if the allocation failed). eax and ecx 0 as the clear leaves them, edx the
// manager (eax and edx 0 and ecx the allocator's when it failed)
void ResourceManager_Create_000239C0(X86Context& c) {
    Push(c, 0x190u);  // 000239C0 push 0x190
    Push(c, 0x4u);  // 000239C5 push 0x04
    CallAt(c, 0x00042C60, 0x000239CC);  // 000239C7 call 0x00042C60
    c.edx = c.eax;  // 000239CC mov edx, eax
    c.esp = c.esp + 0x8u;  // 000239CE add esp, 0x08
    if (c.edx != 0) {  // 000239D3 jz 0x00023A0D
        W32(c.edx, 0x838220u);  // 000239D5 mov dword ptr [edx], 0x838220
        c.eax = R32(0x9719F8u);  // 000239DB mov eax, [0x009719F8]
        if (int32_t(c.eax) < int32_t(0x14u)) {  // 000239E3 jnl 0x000239F2
            W32(c.eax * 4 + 0x9719FCu, c.edx);  // 000239E5 mov [eax*4+0x9719FC], edx
            W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 000239EC inc [0x009719F8]
        }
        Push(c, c.edi);  // 000239F2 push edi
        c.edi = c.edx + 0x4u;  // 000239F3 lea edi, [edx+0x04]
        c.ecx = 0x63u;  // 000239F6 mov ecx, 0x63
        c.eax = 0u;  // 000239FB xor eax, eax
        W32(c.edx, 0x83BE70u);  // 000239FD mov dword ptr [edx], 0x83BE70
        x86_rep_stos(c, kernel::g_base, 4);  // 00023A03 rep stosd
        W32(0x95F6A0u, c.edx);  // 00023A05 mov [0x0095F6A0], edx
        c.edi = Pop(c);  // 00023A0B pop edi
        return Ret(c);  // 00023A0C ret
    }
    W32(0x95F6A0u, 0x0u);  // 00023A0D mov dword ptr [0x0095F6A0], 0x00
    return Ret(c);  // 00023A17 ret
}

// ResourceManager_CreateLevel (00023A20)
// ResourceManager_CreateLevel: the level manager (0xc bytes) allocated, registered, its two words cleared and kept
// in its global (0 if the allocation failed). eax the manager, ecx the registry count read, edx 0
void ResourceManager_CreateLevel(X86Context& c) {
    Push(c, 0xCu);  // 00023A20 push 0x0C
    Push(c, 0x4u);  // 00023A22 push 0x04
    CallAt(c, 0x00042C60, 0x00023A29);  // 00023A24 call 0x00042C60
    c.edx = 0u;  // 00023A29 xor edx, edx
    c.esp = c.esp + 0x8u;  // 00023A2B add esp, 0x08
    if (c.eax != c.edx) {  // 00023A30 jz 0x00023A62
        W32(c.eax, 0x838220u);  // 00023A32 mov dword ptr [eax], 0x838220
        c.ecx = R32(0x9719F8u);  // 00023A38 mov ecx, [0x009719F8]
        if (int32_t(c.ecx) < int32_t(0x14u)) {  // 00023A41 jnl 0x00023A50
            W32(c.ecx * 4 + 0x9719FCu, c.eax);  // 00023A43 mov [ecx*4+0x9719FC], eax
            W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 00023A4A inc [0x009719F8]
        }
        W32(c.eax, 0x832614u);  // 00023A50 mov dword ptr [eax], 0x832614
        W32(c.eax + 0x8u, c.edx);  // 00023A56 mov [eax+0x08], edx
        W32(c.eax + 0x4u, c.edx);  // 00023A59 mov [eax+0x04], edx
        W32(0x95F534u, c.eax);  // 00023A5C mov [0x0095F534], eax
        return Ret(c);  // 00023A61 ret
    }
    W32(0x95F534u, c.edx);  // 00023A62 mov [0x0095F534], edx
    return Ret(c);  // 00023A68 ret
}

// ResourceManager_Create_00023D80 (00023D80)
// ResourceManager_Create (the 0x190-byte managers): a manager allocated, registered, its 0x63 slots cleared and its
// vtable set, then kept in its global (0 if the allocation failed). eax and ecx 0 as the clear leaves them, edx the
// manager (eax and edx 0 and ecx the allocator's when it failed)
void ResourceManager_Create_00023D80(X86Context& c) {
    Push(c, 0x190u);  // 00023D80 push 0x190
    Push(c, 0x4u);  // 00023D85 push 0x04
    CallAt(c, 0x00042C60, 0x00023D8C);  // 00023D87 call 0x00042C60
    c.edx = c.eax;  // 00023D8C mov edx, eax
    c.esp = c.esp + 0x8u;  // 00023D8E add esp, 0x08
    if (c.edx != 0) {  // 00023D93 jz 0x00023DCD
        W32(c.edx, 0x838220u);  // 00023D95 mov dword ptr [edx], 0x838220
        c.eax = R32(0x9719F8u);  // 00023D9B mov eax, [0x009719F8]
        if (int32_t(c.eax) < int32_t(0x14u)) {  // 00023DA3 jnl 0x00023DB2
            W32(c.eax * 4 + 0x9719FCu, c.edx);  // 00023DA5 mov [eax*4+0x9719FC], edx
            W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 00023DAC inc [0x009719F8]
        }
        Push(c, c.edi);  // 00023DB2 push edi
        c.edi = c.edx + 0x4u;  // 00023DB3 lea edi, [edx+0x04]
        c.ecx = 0x63u;  // 00023DB6 mov ecx, 0x63
        c.eax = 0u;  // 00023DBB xor eax, eax
        W32(c.edx, 0x83261Cu);  // 00023DBD mov dword ptr [edx], 0x83261C
        x86_rep_stos(c, kernel::g_base, 4);  // 00023DC3 rep stosd
        W32(0x95F524u, c.edx);  // 00023DC5 mov [0x0095F524], edx
        c.edi = Pop(c);  // 00023DCB pop edi
        return Ret(c);  // 00023DCC ret
    }
    W32(0x95F524u, 0x0u);  // 00023DCD mov dword ptr [0x0095F524], 0x00
    return Ret(c);  // 00023DD7 ret
}

// ResourceManager_Create_00023E70 (00023E70)
// ResourceManager_Create (the 0x190-byte managers): a manager allocated, registered, its 0x63 slots cleared and its
// vtable set, then kept in its global (0 if the allocation failed). eax and ecx 0 as the clear leaves them, edx the
// manager (eax and edx 0 and ecx the allocator's when it failed)
void ResourceManager_Create_00023E70(X86Context& c) {
    Push(c, 0x190u);  // 00023E70 push 0x190
    Push(c, 0x4u);  // 00023E75 push 0x04
    CallAt(c, 0x00042C60, 0x00023E7C);  // 00023E77 call 0x00042C60
    c.edx = c.eax;  // 00023E7C mov edx, eax
    c.esp = c.esp + 0x8u;  // 00023E7E add esp, 0x08
    if (c.edx != 0) {  // 00023E83 jz 0x00023EBD
        W32(c.edx, 0x838220u);  // 00023E85 mov dword ptr [edx], 0x838220
        c.eax = R32(0x9719F8u);  // 00023E8B mov eax, [0x009719F8]
        if (int32_t(c.eax) < int32_t(0x14u)) {  // 00023E93 jnl 0x00023EA2
            W32(c.eax * 4 + 0x9719FCu, c.edx);  // 00023E95 mov [eax*4+0x9719FC], edx
            W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 00023E9C inc [0x009719F8]
        }
        Push(c, c.edi);  // 00023EA2 push edi
        c.edi = c.edx + 0x4u;  // 00023EA3 lea edi, [edx+0x04]
        c.ecx = 0x63u;  // 00023EA6 mov ecx, 0x63
        c.eax = 0u;  // 00023EAB xor eax, eax
        x86_rep_stos(c, kernel::g_base, 4);  // 00023EAD rep stosd
        W32(c.edx, 0x837668u);  // 00023EAF mov dword ptr [edx], 0x837668
        W32(0x95F5D8u, c.edx);  // 00023EB5 mov [0x0095F5D8], edx
        c.edi = Pop(c);  // 00023EBB pop edi
        return Ret(c);  // 00023EBC ret
    }
    W32(0x95F5D8u, 0x0u);  // 00023EBD mov dword ptr [0x0095F5D8], 0x00
    return Ret(c);  // 00023EC7 ret
}

// ResourceManager_CreateSoundBanks (00023ED0)
// ResourceManager_CreateSoundBanks: the sound bank manager (0x84c bytes) allocated, registered, its two flags
// cleared, its table reset, then kept in its global (0 if the allocation failed). eax the table, ecx and edx as the
// reset leaves them (eax 0, ecx 0 and edx the allocator's when it failed)
void ResourceManager_CreateSoundBanks(X86Context& c) {
    Push(c, c.esi);  // 00023ED0 push esi
    Push(c, 0x84Cu);  // 00023ED1 push 0x84C
    Push(c, 0x4u);  // 00023ED6 push 0x04
    CallAt(c, 0x00042C60, 0x00023EDD);  // 00023ED8 call 0x00042C60
    c.esi = c.eax;  // 00023EDD mov esi, eax
    c.ecx = 0u;  // 00023EDF xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 00023EE1 add esp, 0x08
    if (c.esi != c.ecx) {  // 00023EE6 jz 0x00023F21
        W32(c.esi, 0x838220u);  // 00023EE8 mov dword ptr [esi], 0x838220
        c.eax = R32(0x9719F8u);  // 00023EEE mov eax, [0x009719F8]
        if (int32_t(c.eax) < int32_t(0x14u)) {  // 00023EF6 jnl 0x00023F05
            W32(c.eax * 4 + 0x9719FCu, c.esi);  // 00023EF8 mov [eax*4+0x9719FC], esi
            W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 00023EFF inc [0x009719F8]
        }
        c.eax = c.esi + 0x8u;  // 00023F05 lea eax, [esi+0x08]
        W32(c.esi, 0x8327A8u);  // 00023F08 mov dword ptr [esi], 0x8327A8
        W8(c.esi + 0x4u, uint8_t((c.ecx & 0xFF)));  // 00023F0E mov byte ptr [esi+0x04], cl
        W8(c.esi + 0x5u, uint8_t((c.ecx & 0xFF)));  // 00023F11 mov byte ptr [esi+0x05], cl
        CallAt(c, 0x0001ED50, 0x00023F19);  // 00023F14 call 0x0001ED50
        W32(0x95F4C0u, c.esi);  // 00023F19 mov [0x0095F4C0], esi
        c.esi = Pop(c);  // 00023F1F pop esi
        return Ret(c);  // 00023F20 ret
    }
    W32(0x95F4C0u, c.ecx);  // 00023F21 mov [0x0095F4C0], ecx
    c.esi = Pop(c);  // 00023F27 pop esi
    return Ret(c);  // 00023F28 ret
}

// ResourceManager_Create_00023F30 (00023F30)
// ResourceManager_Create (the 0x190-byte managers): a manager allocated, registered, its 0x63 slots cleared and its
// vtable set, then kept in its global (0 if the allocation failed). eax and ecx 0 as the clear leaves them, edx the
// manager (eax and edx 0 and ecx the allocator's when it failed)
void ResourceManager_Create_00023F30(X86Context& c) {
    Push(c, 0x190u);  // 00023F30 push 0x190
    Push(c, 0x4u);  // 00023F35 push 0x04
    CallAt(c, 0x00042C60, 0x00023F3C);  // 00023F37 call 0x00042C60
    c.edx = c.eax;  // 00023F3C mov edx, eax
    c.esp = c.esp + 0x8u;  // 00023F3E add esp, 0x08
    if (c.edx != 0) {  // 00023F43 jz 0x00023F7D
        W32(c.edx, 0x838220u);  // 00023F45 mov dword ptr [edx], 0x838220
        c.eax = R32(0x9719F8u);  // 00023F4B mov eax, [0x009719F8]
        if (int32_t(c.eax) < int32_t(0x14u)) {  // 00023F53 jnl 0x00023F62
            W32(c.eax * 4 + 0x9719FCu, c.edx);  // 00023F55 mov [eax*4+0x9719FC], edx
            W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 00023F5C inc [0x009719F8]
        }
        Push(c, c.edi);  // 00023F62 push edi
        c.edi = c.edx + 0x4u;  // 00023F63 lea edi, [edx+0x04]
        c.ecx = 0x63u;  // 00023F66 mov ecx, 0x63
        c.eax = 0u;  // 00023F6B xor eax, eax
        W32(c.edx, 0x837728u);  // 00023F6D mov dword ptr [edx], 0x837728
        x86_rep_stos(c, kernel::g_base, 4);  // 00023F73 rep stosd
        W32(0x95F5ACu, c.edx);  // 00023F75 mov [0x0095F5AC], edx
        c.edi = Pop(c);  // 00023F7B pop edi
        return Ret(c);  // 00023F7C ret
    }
    W32(0x95F5ACu, 0x0u);  // 00023F7D mov dword ptr [0x0095F5AC], 0x00
    return Ret(c);  // 00023F87 ret
}

// ResourceManager_Create_00023F90 (00023F90)
// ResourceManager_Create (the 0x190-byte managers): a manager allocated, registered, its 0x63 slots cleared and its
// vtable set, then kept in its global (0 if the allocation failed). eax and ecx 0 as the clear leaves them, edx the
// manager (eax and edx 0 and ecx the allocator's when it failed)
void ResourceManager_Create_00023F90(X86Context& c) {
    Push(c, 0x190u);  // 00023F90 push 0x190
    Push(c, 0x4u);  // 00023F95 push 0x04
    CallAt(c, 0x00042C60, 0x00023F9C);  // 00023F97 call 0x00042C60
    c.edx = c.eax;  // 00023F9C mov edx, eax
    c.esp = c.esp + 0x8u;  // 00023F9E add esp, 0x08
    if (c.edx != 0) {  // 00023FA3 jz 0x00023FDD
        W32(c.edx, 0x838220u);  // 00023FA5 mov dword ptr [edx], 0x838220
        c.eax = R32(0x9719F8u);  // 00023FAB mov eax, [0x009719F8]
        if (int32_t(c.eax) < int32_t(0x14u)) {  // 00023FB3 jnl 0x00023FC2
            W32(c.eax * 4 + 0x9719FCu, c.edx);  // 00023FB5 mov [eax*4+0x9719FC], edx
            W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 00023FBC inc [0x009719F8]
        }
        Push(c, c.edi);  // 00023FC2 push edi
        c.edi = c.edx + 0x4u;  // 00023FC3 lea edi, [edx+0x04]
        c.ecx = 0x63u;  // 00023FC6 mov ecx, 0x63
        c.eax = 0u;  // 00023FCB xor eax, eax
        x86_rep_stos(c, kernel::g_base, 4);  // 00023FCD rep stosd
        W32(c.edx, 0x83CE48u);  // 00023FCF mov dword ptr [edx], 0x83CE48
        W32(0x95F718u, c.edx);  // 00023FD5 mov [0x0095F718], edx
        c.edi = Pop(c);  // 00023FDB pop edi
        return Ret(c);  // 00023FDC ret
    }
    W32(0x95F718u, 0x0u);  // 00023FDD mov dword ptr [0x0095F718], 0x00
    return Ret(c);  // 00023FE7 ret
}

// ResourceManager_Create_00023FF0 (00023FF0)
// ResourceManager_Create (the 0x190-byte managers): a manager allocated, registered, its 0x63 slots cleared and its
// vtable set, then kept in its global (0 if the allocation failed). eax and ecx 0 as the clear leaves them, edx the
// manager (eax and edx 0 and ecx the allocator's when it failed)
void ResourceManager_Create_00023FF0(X86Context& c) {
    Push(c, 0x190u);  // 00023FF0 push 0x190
    Push(c, 0x4u);  // 00023FF5 push 0x04
    CallAt(c, 0x00042C60, 0x00023FFC);  // 00023FF7 call 0x00042C60
    c.edx = c.eax;  // 00023FFC mov edx, eax
    c.esp = c.esp + 0x8u;  // 00023FFE add esp, 0x08
    if (c.edx != 0) {  // 00024003 jz 0x0002403D
        W32(c.edx, 0x838220u);  // 00024005 mov dword ptr [edx], 0x838220
        c.eax = R32(0x9719F8u);  // 0002400B mov eax, [0x009719F8]
        if (int32_t(c.eax) < int32_t(0x14u)) {  // 00024013 jnl 0x00024022
            W32(c.eax * 4 + 0x9719FCu, c.edx);  // 00024015 mov [eax*4+0x9719FC], edx
            W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 0002401C inc [0x009719F8]
        }
        Push(c, c.edi);  // 00024022 push edi
        c.edi = c.edx + 0x4u;  // 00024023 lea edi, [edx+0x04]
        c.ecx = 0x63u;  // 00024026 mov ecx, 0x63
        c.eax = 0u;  // 0002402B xor eax, eax
        x86_rep_stos(c, kernel::g_base, 4);  // 0002402D rep stosd
        W32(c.edx, 0x8376ACu);  // 0002402F mov dword ptr [edx], 0x8376AC
        W32(0x95F5A8u, c.edx);  // 00024035 mov [0x0095F5A8], edx
        c.edi = Pop(c);  // 0002403B pop edi
        return Ret(c);  // 0002403C ret
    }
    W32(0x95F5A8u, 0x0u);  // 0002403D mov dword ptr [0x0095F5A8], 0x00
    return Ret(c);  // 00024047 ret
}

// ResourceManager_Create_00024050 (00024050)
// ResourceManager_Create (the 0x190-byte managers): a manager allocated, registered, its 0x63 slots cleared and its
// vtable set, then kept in its global (0 if the allocation failed). eax and ecx 0 as the clear leaves them, edx the
// manager (eax and edx 0 and ecx the allocator's when it failed)
void ResourceManager_Create_00024050(X86Context& c) {
    Push(c, 0x190u);  // 00024050 push 0x190
    Push(c, 0x4u);  // 00024055 push 0x04
    CallAt(c, 0x00042C60, 0x0002405C);  // 00024057 call 0x00042C60
    c.edx = c.eax;  // 0002405C mov edx, eax
    c.esp = c.esp + 0x8u;  // 0002405E add esp, 0x08
    if (c.edx != 0) {  // 00024063 jz 0x0002409D
        W32(c.edx, 0x838220u);  // 00024065 mov dword ptr [edx], 0x838220
        c.eax = R32(0x9719F8u);  // 0002406B mov eax, [0x009719F8]
        if (int32_t(c.eax) < int32_t(0x14u)) {  // 00024073 jnl 0x00024082
            W32(c.eax * 4 + 0x9719FCu, c.edx);  // 00024075 mov [eax*4+0x9719FC], edx
            W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 0002407C inc [0x009719F8]
        }
        Push(c, c.edi);  // 00024082 push edi
        c.edi = c.edx + 0x4u;  // 00024083 lea edi, [edx+0x04]
        c.ecx = 0x63u;  // 00024086 mov ecx, 0x63
        c.eax = 0u;  // 0002408B xor eax, eax
        x86_rep_stos(c, kernel::g_base, 4);  // 0002408D rep stosd
        W32(c.edx, 0x837650u);  // 0002408F mov dword ptr [edx], 0x837650
        W32(0x95F5D4u, c.edx);  // 00024095 mov [0x0095F5D4], edx
        c.edi = Pop(c);  // 0002409B pop edi
        return Ret(c);  // 0002409C ret
    }
    W32(0x95F5D4u, 0x0u);  // 0002409D mov dword ptr [0x0095F5D4], 0x00
    return Ret(c);  // 000240A7 ret
}

// Heap_Init (00042470)
// Heap_Init: a heap's record cleared and given the region [start, end) (its break at start, the region's size as
// its free bytes +0x484) and the heap to try after it; nothing when the region is empty (eax, ecx and edx then as
// they were, else the next heap, 0 and the heap as the game leaves them)
void Heap_Init(X86Context& c) {
    Push(c, c.ebx);  // 00042470 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00042471 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 00042475 push esi
    c.esi = R32(c.esp + 0x14u);  // 00042476 mov esi, [esp+0x14]
    if (c.ebx != c.esi) {  // 0004247C jz 0x000424C5
        c.edx = R32(c.esp + 0xCu);  // 0004247E mov edx, [esp+0x0C]
        c.eax = 0u;  // 00042482 xor eax, eax
        Push(c, c.edi);  // 00042484 push edi
        c.ecx = 0x125u;  // 00042485 mov ecx, 0x125
        c.edi = c.edx;  // 0004248A mov edi, edx
        x86_rep_stos(c, kernel::g_base, 4);  // 0004248C rep stosd
        W32(c.edx + 0x480u, c.esi);  // 0004248E mov [edx+0x480], esi
        W32(c.edx + 0x478u, c.esi);  // 00042494 mov [edx+0x478], esi
        W32(c.edx + 0x488u, c.eax);  // 0004249A mov [edx+0x488], eax
        W32(c.edx + 0x48Cu, c.eax);  // 000424A0 mov [edx+0x48C], eax
        c.eax = R32(c.esp + 0x1Cu);  // 000424A6 mov eax, [esp+0x1C]
        c.esi = c.esi - c.ebx;  // 000424AA sub esi, ebx
        W32(c.edx + 0x47Cu, c.ebx);  // 000424AC mov [edx+0x47C], ebx
        W32(c.edx + 0x474u, c.ebx);  // 000424B2 mov [edx+0x474], ebx
        W32(c.edx + 0x484u, c.esi);  // 000424B8 mov [edx+0x484], esi
        W32(c.edx + 0x490u, c.eax);  // 000424BE mov [edx+0x490], eax
        c.edi = Pop(c);  // 000424C4 pop edi
    }
    c.esi = Pop(c);  // 000424C5 pop esi
    c.ebx = Pop(c);  // 000424C6 pop ebx
    return Ret(c);  // 000424C7 ret
}

// Heap_DetachRegion (00042560)
// Heap_DetachRegion: a heap's region, break, top and free bytes forgotten; -4 when it still has bytes in use, else 1
void Heap_DetachRegion(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00042560 mov eax, [esp+0x04]
    c.ecx = 0u;  // 00042564 xor ecx, ecx
    W32(c.eax + 0x474u, c.ecx);  // 00042566 mov [eax+0x474], ecx
    W32(c.eax + 0x478u, c.ecx);  // 0004256C mov [eax+0x478], ecx
    W32(c.eax + 0x47Cu, c.ecx);  // 00042572 mov [eax+0x47C], ecx
    W32(c.eax + 0x480u, c.ecx);  // 00042578 mov [eax+0x480], ecx
    W32(c.eax + 0x484u, c.ecx);  // 0004257E mov [eax+0x484], ecx
    c.eax = R32(c.eax + 0x488u);  // 00042584 mov eax, [eax+0x488]
    c.eax = 0u - c.eax;  // 0004258A neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 0004258C sbb eax, eax
    c.eax = c.eax & 0xFFFFFFFBu;  // 0004258E and eax, 0xFFFFFFFB
    c.eax = c.eax + 1u;  // 00042591 inc eax
    return Ret(c);  // 00042592 ret
}

// Heap_FreeIn (00042710)
// Heap_FreeIn: a block given back to heap (made current for the free)
void Heap_FreeIn(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00042710 mov ecx, [esp+0x08]
    c.eax = R32(c.esp + 0x4u);  // 00042714 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00042718 push esi
    c.esi = R32(0x901AE8u);  // 00042719 mov esi, [0x00901AE8]
    Push(c, c.ecx);  // 0004271F push ecx
    W32(0x901AE8u, c.eax);  // 00042720 mov [0x00901AE8], eax
    CallAt(c, 0x00042680, 0x0004272A);  // 00042725 call 0x00042680
    c.esp = c.esp + 0x4u;  // 0004272A add esp, 0x04
    W32(0x901AE8u, c.esi);  // 0004272D mov [0x00901AE8], esi
    c.esi = Pop(c);  // 00042733 pop esi
    return Ret(c);  // 00042734 ret
}

// Heap_Sbrk (00042830)
// Heap_Sbrk: the current heap's break moved up by size bytes; returns the old break, or -1 when that would reach the
// region's end
void Heap_Sbrk(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x901AE8u);  // 00042830 mov ecx, [0x00901AE8]
    c.eax = R32(c.ecx + 0x47Cu);  // 00042836 mov eax, [ecx+0x47C]
    c.edx = R32(c.esp + 0x4u);  // 0004283C mov edx, [esp+0x04]
    Push(c, c.esi);  // 00042840 push esi
    c.esi = R32(c.ecx + 0x478u);  // 00042841 mov esi, [ecx+0x478]
    c.edx = c.edx + c.eax;  // 00042847 add edx, eax
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 0004284B pop esi
    if (ua < ub) {  // 0004284C jnb 0x00042855
        W32(c.ecx + 0x47Cu, c.edx);  // 0004284E mov [ecx+0x47C], edx
        return Ret(c);  // 00042854 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00042855 or eax, 0xFFFFFFFF
    return Ret(c);  // 00042858 ret
}

// Heap_GetCurrent (00042860)
// Heap_GetCurrent: the current heap
void Heap_GetCurrent(X86Context& c) {
    c.eax = R32(0x901AE8u);  // 00042860 mov eax, [0x00901AE8]
    return Ret(c);  // 00042865 ret
}

// Heap_SelectByIndex (00042AC0)
// Heap_SelectByIndex: the index-th heap made current; returns the one before
void Heap_SelectByIndex(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00042AC0 mov ecx, [esp+0x04]
    c.eax = R32(0x901AE8u);  // 00042AC4 mov eax, [0x00901AE8]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x494u));  // 00042AC9 imul ecx, ecx, 0x494
    c.ecx = c.ecx + 0x8FF638u;  // 00042ACF add ecx, 0x8FF638
    W32(0x901AE8u, c.ecx);  // 00042AD5 mov [0x00901AE8], ecx
    return Ret(c);  // 00042ADB ret
}

// Heap_AllocAligned_00042AF0 (00042AF0)
// Heap_AllocAligned: size bytes at an alignment from the current heap (Heap_MallocAligned 0x00043b70, the heaps set
// up first), counted into its bytes in use and their peak; when it has none, from the heap after it (+0x490), then
// from the default heap's level heaps (0x008ff4a8), each made current for the try; an int3 (when 0x00901aec is set)
// when all fail
void Heap_AllocAligned_00042AF0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x901AD8u);  // 00042AF0 mov eax, [0x00901AD8]
    if (c.eax == 0) {  // 00042AF7 jnz 0x00042AFE
        CallAt(c, 0x00042740, 0x00042AFE);  // 00042AF9 call 0x00042740
    }
    Push(c, c.ebx);  // 00042AFE push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00042AFF mov ebx, [esp+0x08]
    Push(c, c.ebp);  // 00042B03 push ebp
    Push(c, c.esi);  // 00042B04 push esi
    Push(c, c.edi);  // 00042B05 push edi
    c.edi = R32(c.esp + 0x18u);  // 00042B06 mov edi, [esp+0x18]
    Push(c, c.edi);  // 00042B0A push edi
    Push(c, c.ebx);  // 00042B0B push ebx
    CallAt(c, 0x00043B70, 0x00042B11);  // 00042B0C call 0x00043B70
    c.ecx = R32(0x901AE8u);  // 00042B11 mov ecx, [0x00901AE8]
    c.esp = c.esp + 0x8u;  // 00042B17 add esp, 0x08
    if (c.eax != 0) {  // 00042B1C jz 0x00042B55
        c.edx = R32(c.eax - 0x4u);  // 00042B1E mov edx, [eax-0x04]
        c.edi = R32(c.ecx + 0x488u);  // 00042B21 mov edi, [ecx+0x488]
        c.edx = c.edx & 0xFFFFFFFCu;  // 00042B27 and edx, 0xFFFFFFFC
        c.edi = c.edi + c.edx;  // 00042B2A add edi, edx
        W32(c.ecx + 0x488u, c.edi);  // 00042B2C mov [ecx+0x488], edi
        c.ecx = R32(0x901AE8u);  // 00042B32 mov ecx, [0x00901AE8]
        c.edx = R32(c.ecx + 0x488u);  // 00042B38 mov edx, [ecx+0x488]
        if (R32(c.ecx + 0x48Cu) >= c.edx) goto loc_00042BDA;  // 00042B44 jnb 0x00042BDA
        c.edi = Pop(c);  // 00042B4A pop edi
        c.esi = Pop(c);  // 00042B4B pop esi
        c.ebp = Pop(c);  // 00042B4C pop ebp
        W32(c.ecx + 0x48Cu, c.edx);  // 00042B4D mov [ecx+0x48C], edx
        c.ebx = Pop(c);  // 00042B53 pop ebx
        return Ret(c);  // 00042B54 ret
    }
    c.edx = R32(c.ecx + 0x490u);  // 00042B55 mov edx, [ecx+0x490]
    if (c.edx != 0) {  // 00042B5D jz 0x00042B7D
        Push(c, c.edi);  // 00042B5F push edi
        Push(c, c.ebx);  // 00042B60 push ebx
        c.esi = c.ecx;  // 00042B61 mov esi, ecx
        W32(0x901AE8u, c.edx);  // 00042B63 mov [0x00901AE8], edx
        CallAt(c, 0x00042AF0, 0x00042B6E);  // 00042B69 call 0x00042AF0
        c.esp = c.esp + 0x8u;  // 00042B6E add esp, 0x08
        ua = c.eax;
        c.ecx = c.esi;  // 00042B73 mov ecx, esi
        W32(0x901AE8u, c.ecx);  // 00042B75 mov [0x00901AE8], ecx
        if (ua != 0) goto loc_00042BDA;  // 00042B7B jnz 0x00042BDA
    }
    c.edx = R32(0x8FFABCu);  // 00042B7D mov edx, [0x008FFABC]
    c.edx = 0u - c.edx;  // 00042B83 neg edx
    c.edx = (c.edx != 0) ? 0xFFFFFFFFu : 0u;  // 00042B85 sbb edx, edx
    c.edx = c.edx & 0x8FF638u;  // 00042B87 and edx, 0x8FF638
    if (c.ecx != c.edx) goto loc_00042BDA;  // 00042B8F jnz 0x00042BDA
    c.edx = R32(0x8FF5A8u);  // 00042B91 mov edx, [0x008FF5A8]
    c.ebp = 0u;  // 00042B97 xor ebp, ebp
    if (int32_t(c.edx) <= 0) goto loc_00042BCF;  // 00042B9B jle 0x00042BCF
    // 00042B9D lea ecx, [ecx] (filler)
loc_00042BA0:
    c.eax = R32(c.ebp * 4 + 0x8FF4A8u);  // 00042BA0 mov eax, [ebp*4+0x8FF4A8]
    Push(c, c.edi);  // 00042BA7 push edi
    Push(c, c.ebx);  // 00042BA8 push ebx
    c.esi = c.ecx;  // 00042BA9 mov esi, ecx
    W32(0x901AE8u, c.eax);  // 00042BAB mov [0x00901AE8], eax
    CallAt(c, 0x00042AF0, 0x00042BB5);  // 00042BB0 call 0x00042AF0
    c.esp = c.esp + 0x8u;  // 00042BB5 add esp, 0x08
    ua = c.eax;
    c.ecx = c.esi;  // 00042BBA mov ecx, esi
    W32(0x901AE8u, c.ecx);  // 00042BBC mov [0x00901AE8], ecx
    if (ua != 0) goto loc_00042BDA;  // 00042BC2 jnz 0x00042BDA
    c.edx = R32(0x8FF5A8u);  // 00042BC4 mov edx, [0x008FF5A8]
    c.ebp = c.ebp + 1u;  // 00042BCA inc ebp
    if (int32_t(c.ebp) < int32_t(c.edx)) goto loc_00042BA0;  // 00042BCD jl 0x00042BA0
loc_00042BCF:
    SetLow8(c.ecx, uint32_t(R8(0x901AECu)));  // 00042BCF mov cl, byte ptr [0x00901AEC]
    if ((c.ecx & 0xFF) == 0) goto loc_00042BDA;  // 00042BD7 jz 0x00042BDA
    x86_trap(c, 0x42BD9, "int3");  // 00042BD9 int3
loc_00042BDA:
    c.edi = Pop(c);  // 00042BDA pop edi
    c.esi = Pop(c);  // 00042BDB pop esi
    c.ebp = Pop(c);  // 00042BDC pop ebp
    c.ebx = Pop(c);  // 00042BDD pop ebx
    return Ret(c);  // 00042BDE ret
}

// Heap_AllocAligned_00042C30 (00042C30)
// Heap_AllocAligned: size bytes at an alignment from the current heap (Heap_MallocAligned 0x00043b70, the heaps set
// up first), counted into its bytes in use and their peak; when it has none, from the heap after it (+0x490), then
// from the default heap's level heaps (0x008ff4a8), each made current for the try; an int3 (when 0x00901aec is set)
// when all fail
void Heap_AllocAligned_00042C30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00042C30 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00042C34 push eax
    Push(c, 0x10u);  // 00042C35 push 0x10
    CallAt(c, 0x00042AF0, 0x00042C3C);  // 00042C37 call 0x00042AF0
    c.esp = c.esp + 0x8u;  // 00042C3C add esp, 0x08
    return Ret(c);  // 00042C3F ret
}

// Heap_SetCurrent (00042CA0)
// Heap_SetCurrent: heap made current; returns the one before
void Heap_SetCurrent(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00042CA0 mov ecx, [esp+0x04]
    c.eax = R32(0x901AE8u);  // 00042CA4 mov eax, [0x00901AE8]
    W32(0x901AE8u, c.ecx);  // 00042CA9 mov [0x00901AE8], ecx
    return Ret(c);  // 00042CAF ret
}

// Heap_CreateFromZone (00042DA0)
// Heap_CreateFromZone: a heap (this) set up over size bytes taken from the zone heaps; this back
void Heap_CreateFromZone(X86Context& c) {
    Push(c, c.esi);  // 00042DA0 push esi
    Push(c, c.edi);  // 00042DA1 push edi
    c.edi = R32(c.esp + 0xCu);  // 00042DA2 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00042DA6 push edi
    c.esi = c.ecx;  // 00042DA7 mov esi, ecx
    CallAt(c, 0x00042C10, 0x00042DAE);  // 00042DA9 call 0x00042C10
    Push(c, 0x0u);  // 00042DAE push 0x00
    c.ecx = c.eax + c.edi * 1;  // 00042DB0 lea ecx, [eax+edi*1]
    Push(c, c.ecx);  // 00042DB3 push ecx
    Push(c, c.eax);  // 00042DB4 push eax
    Push(c, c.esi);  // 00042DB5 push esi
    CallAt(c, 0x00042470, 0x00042DBB);  // 00042DB6 call 0x00042470
    c.esp = c.esp + 0x14u;  // 00042DBB add esp, 0x14
    c.edi = Pop(c);  // 00042DBE pop edi
    c.eax = c.esi;  // 00042DBF mov eax, esi
    c.esi = Pop(c);  // 00042DC1 pop esi
    return Ret(c, 0x4);  // 00042DC2 ret 0x04
}

// Heap_AllocFromHeap (00042DE0)
// Heap_AllocFromHeap: size bytes at the alignment from the heap (thiscall): 0 when the heap's use (+0x488) would pass
// its limit (+0x484), else Heap_AllocAligned (0x00042af0) with the heap made current (Heap_SetCurrent 0x00042ca0)
// for the call and the previous one put back
void Heap_AllocFromHeap(X86Context& c) {
    c.eax = R32(c.ecx + 0x488u);  // 00042DE0 mov eax, [ecx+0x488]
    c.edx = R32(c.ecx + 0x484u);  // 00042DE6 mov edx, [ecx+0x484]
    Push(c, c.edi);  // 00042DEC push edi
    c.edi = R32(c.esp + 0x8u);  // 00042DED mov edi, [esp+0x08]
    c.eax = c.eax + c.edi;  // 00042DF1 add eax, edi
    if (c.eax > c.edx) {  // 00042DF5 jbe 0x00042DFD
        c.eax = 0u;  // 00042DF7 xor eax, eax
        c.edi = Pop(c);  // 00042DF9 pop edi
        return Ret(c, 0x8);  // 00042DFA ret 0x08
    }
    Push(c, c.esi);  // 00042DFD push esi
    Push(c, c.ecx);  // 00042DFE push ecx
    CallAt(c, 0x00042CA0, 0x00042E04);  // 00042DFF call 0x00042CA0
    c.ecx = R32(c.esp + 0x14u);  // 00042E04 mov ecx, [esp+0x14]
    Push(c, c.edi);  // 00042E08 push edi
    Push(c, c.ecx);  // 00042E09 push ecx
    c.esi = c.eax;  // 00042E0A mov esi, eax
    CallAt(c, 0x00042AF0, 0x00042E11);  // 00042E0C call 0x00042AF0
    Push(c, c.esi);  // 00042E11 push esi
    c.edi = c.eax;  // 00042E12 mov edi, eax
    CallAt(c, 0x00042CA0, 0x00042E19);  // 00042E14 call 0x00042CA0
    c.esp = c.esp + 0x10u;  // 00042E19 add esp, 0x10
    c.esi = Pop(c);  // 00042E1C pop esi
    c.eax = c.edi;  // 00042E1D mov eax, edi
    c.edi = Pop(c);  // 00042E1F pop edi
    return Ret(c, 0x8);  // 00042E20 ret 0x08
}

// Heap_FreeIn_00042E30 (00042E30)
// Heap_FreeIn: a block given back to heap (made current for the free)
void Heap_FreeIn_00042E30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00042E30 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00042E34 push eax
    Push(c, c.ecx);  // 00042E35 push ecx
    CallAt(c, 0x00042710, 0x00042E3B);  // 00042E36 call 0x00042710
    c.esp = c.esp + 0x8u;  // 00042E3B add esp, 0x08
    return Ret(c, 0x4);  // 00042E3E ret 0x04
}

// FixedStr_Copy (00044370)
// FixedStr_Copy: at most max of n bytes of a string copied into a fixed string (words, then the bytes left), its
// length stored and a terminator written; returns the terminator's address
void FixedStr_Copy(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x14u);  // 00044370 mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0xCu);  // 00044374 mov eax, [esp+0x0C]
    if (int32_t(c.eax) >= int32_t(c.ecx)) c.eax = c.ecx;  // 0004437A cmovnl eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0004437D mov ecx, [esp+0x04]
    Push(c, c.esi);  // 00044381 push esi
    c.esi = R32(c.esp + 0x14u);  // 00044382 mov esi, [esp+0x14]
    Push(c, c.edi);  // 00044386 push edi
    c.edi = R32(c.esp + 0x10u);  // 00044387 mov edi, [esp+0x10]
    W32(c.edi, c.eax);  // 0004438B mov [edi], eax
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0004438D cdq
    c.edx = c.edx & 0x3u;  // 0004438E and edx, 0x03
    c.eax = c.eax + c.edx;  // 00044391 add eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 00044393 sar eax, 0x02
    if (c.eax == 0) goto loc_000443AD;  // 00044398 jz 0x000443AD
    // 0004439A lea ebx, [ebx] (filler)
loc_000443A0:
    c.edx = R32(c.esi);  // 000443A0 mov edx, [esi]
    W32(c.ecx, c.edx);  // 000443A2 mov [ecx], edx
    c.ecx = c.ecx + 0x4u;  // 000443A4 add ecx, 0x04
    c.esi = c.esi + 0x4u;  // 000443A7 add esi, 0x04
    c.eax = c.eax - 1u;  // 000443AA dec eax
    if (c.eax != 0) goto loc_000443A0;  // 000443AB jnz 0x000443A0
loc_000443AD:
    c.edx = R32(c.edi);  // 000443AD mov edx, [edi]
    c.edx = c.edx & 0x80000003u;  // 000443AF and edx, 0x80000003
    ua = c.edx;
    c.eax = c.ecx;  // 000443B5 mov eax, ecx
    if (int32_t(ua) < 0) {  // 000443B7 jns 0x000443BE
        c.edx = c.edx - 1u;  // 000443B9 dec edx
        c.edx = c.edx | 0xFFFFFFFCu;  // 000443BA or edx, 0xFFFFFFFC
        c.edx = c.edx + 1u;  // 000443BD inc edx
    }
    if (c.edx == 0) goto loc_000443CB;  // 000443BE jz 0x000443CB
    c.esi = c.esi - c.ecx;  // 000443C0 sub esi, ecx
loc_000443C2:
    SetLow8(c.ecx, uint32_t(R8(c.esi + c.eax * 1)));  // 000443C2 mov cl, byte ptr [esi+eax*1]
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 000443C5 mov byte ptr [eax], cl
    c.eax = c.eax + 1u;  // 000443C7 inc eax
    c.edx = c.edx - 1u;  // 000443C8 dec edx
    if (c.edx != 0) goto loc_000443C2;  // 000443C9 jnz 0x000443C2
loc_000443CB:
    c.edi = Pop(c);  // 000443CB pop edi
    W8(c.eax, uint8_t(0x0u));  // 000443CC mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 000443CF pop esi
    return Ret(c);  // 000443D0 ret
}

// SmallHeap_Init (00044770)
// SmallHeap_Init: a small heap's pools made from a table (its count +0, then 12-byte entries: base, size, block
// count), each pool 0x28 bytes from the zone heaps (0 when there is none), with the two flags; this back
void SmallHeap_Init(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 00044770 mov al, byte ptr [esp+0x08]
    Push(c, c.ebx);  // 00044774 push ebx
    Push(c, c.ebp);  // 00044775 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00044776 mov ebp, [esp+0x0C]
    c.ebx = 0u;  // 0004477A xor ebx, ebx
    Push(c, c.esi);  // 0004477C push esi
    c.esi = c.ecx;  // 0004477D mov esi, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x18u)));  // 0004477F mov cl, byte ptr [esp+0x18]
    W32(c.esi, c.ebx);  // 00044783 mov [esi], ebx
    W32(c.esi + 0x24u, c.ebx);  // 00044785 mov [esi+0x24], ebx
    W8(c.esi + 0x38u, uint8_t((c.eax & 0xFF)));  // 00044788 mov byte ptr [esi+0x38], al
    W8(c.esi + 0x39u, uint8_t((c.ebx & 0xFF)));  // 0004478B mov byte ptr [esi+0x39], bl
    W8(c.esi + 0x3Au, uint8_t((c.ecx & 0xFF)));  // 0004478E mov byte ptr [esi+0x3A], cl
    c.eax = R32(c.ebp);  // 00044791 mov eax, [ebp]
    c.edx = c.eax + c.eax * 2;  // 00044794 lea edx, [eax+eax*2]
    Push(c, c.edi);  // 00044797 push edi
    c.edi = c.ebp + 0x4u;  // 00044798 lea edi, [ebp+0x04]
    c.eax = c.ebp + c.edx * 4 + 0x4u;  // 0004479B lea eax, [ebp+edx*4+0x04]
    if (c.edi == c.eax) goto loc_000447FD;  // 000447A1 jz 0x000447FD
loc_000447A3:
    Push(c, 0x28u);  // 000447A3 push 0x28
    CallAt(c, 0x00042C10, 0x000447AA);  // 000447A5 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 000447AA add esp, 0x04
    if (c.eax != 0) {  // 000447AF jz 0x000447C9
        c.ecx = R32(c.edi + 0x4u);  // 000447B1 mov ecx, [edi+0x04]
        Push(c, c.ecx);  // 000447B4 push ecx
        c.ecx = R32(c.edi + 0x8u);  // 000447B5 mov ecx, [edi+0x08]
        c.edx = (c.ebx & 0xFFFF);  // 000447B8 movzx edx, bx
        Push(c, c.edx);  // 000447BB push edx
        c.edx = R32(c.edi);  // 000447BC mov edx, [edi]
        Push(c, c.ecx);  // 000447BE push ecx
        Push(c, c.edx);  // 000447BF push edx
        c.ecx = c.eax;  // 000447C0 mov ecx, eax
        CallAt(c, 0x00044620, 0x000447C7);  // 000447C2 call 0x00044620
        goto loc_000447CB;  // 000447C7 jmp 0x000447CB
    }
    c.eax = 0u;  // 000447C9 xor eax, eax
loc_000447CB:
    c.ecx = R32(c.esi);  // 000447CB mov ecx, [esi]
    if (int32_t(c.ecx) < int32_t(0x8u)) {  // 000447D0 jnl 0x000447D8
        W32(c.esi + c.ecx * 4 + 0x4u, c.eax);  // 000447D2 mov [esi+ecx*4+0x04], eax
        W32(c.esi, R32(c.esi) + 1u);  // 000447D6 inc [esi]
    }
    c.eax = R32(c.esi + 0x24u);  // 000447D8 mov eax, [esi+0x24]
    if (int32_t(c.eax) < int32_t(0x8u)) {  // 000447DE jnl 0x000447EB
        SetLow16(c.ecx, uint32_t(R16(c.edi)));  // 000447E0 mov cx, word ptr [edi]
        W16(c.esi + c.eax * 2 + 0x28u, uint16_t((c.ecx & 0xFFFF)));  // 000447E3 mov word ptr [esi+eax*2+0x28], cx
        W32(c.esi + 0x24u, R32(c.esi + 0x24u) + 1u);  // 000447E8 inc [esi+0x24]
    }
    c.eax = R32(c.ebp);  // 000447EB mov eax, [ebp]
    c.edx = c.eax + c.eax * 2;  // 000447EE lea edx, [eax+eax*2]
    c.edi = c.edi + 0xCu;  // 000447F1 add edi, 0x0C
    c.eax = c.ebp + c.edx * 4 + 0x4u;  // 000447F4 lea eax, [ebp+edx*4+0x04]
    c.ebx = c.ebx + 1u;  // 000447F8 inc ebx
    if (c.edi != c.eax) goto loc_000447A3;  // 000447FB jnz 0x000447A3
loc_000447FD:
    c.edi = Pop(c);  // 000447FD pop edi
    c.eax = c.esi;  // 000447FE mov eax, esi
    c.esi = Pop(c);  // 00044800 pop esi
    c.ebp = Pop(c);  // 00044801 pop ebp
    c.ebx = Pop(c);  // 00044802 pop ebx
    return Ret(c, 0xC);  // 00044803 ret 0x0C
}

// SmallHeap_Alloc (00044850)
// SmallHeap_Alloc: a block of size bytes from the small-block heap (thiscall): unless nosmall, or the heap is closed
// (+0x39), the first pool (pointers from +4, their count at +0x24) whose block size (int16s from +0x28) fits and that
// has a free block (its count of free blocks +8, the free list +0x24) gives one (the free count less one, the most in
// use +0x14 raised to the blocks +4 less the free); else Z_Malloc (0x00042c50) unless +0x3a forbids it (0). The game
// keeps its place in the size list in nosmall's slot (arg1 here: that slot's address)
void SmallHeap_Alloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));  // 00044850 mov al, byte ptr [esp+0x08]
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 00044856 push ebx
    Push(c, c.ebp);  // 00044857 push ebp
    Push(c, c.esi);  // 00044858 push esi
    Push(c, c.edi);  // 00044859 push edi
    if (ua != 0) goto loc_000448E3;  // 0004485A jnz 0x000448E3
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x39u)));  // 00044860 mov al, byte ptr [ecx+0x39]
    if ((c.eax & 0xFF) != 0) goto loc_000448E3;  // 00044865 jnz 0x000448E3
    c.eax = R32(c.ecx + 0x24u);  // 0004486B mov eax, [ecx+0x24]
    c.ebp = 0u;  // 0004486E xor ebp, ebp
    if (int32_t(c.eax) <= 0) goto loc_000448E3;  // 00044872 jle 0x000448E3
    c.eax = c.ecx + 0x28u;  // 00044874 lea eax, [ecx+0x28]
    c.ebx = c.ecx + 0x4u;  // 00044877 lea ebx, [ecx+0x04]
    W32(c.esp + 0x18u, c.eax);  // 0004487A mov [esp+0x18], eax
    // 0004487E mov edi, edi (filler)
loc_00044880:
    c.edx = R32(c.esp + 0x18u);  // 00044880 mov edx, [esp+0x18]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx)))));  // 00044884 movsx edx, word ptr [edx]
    c.eax = uint32_t(R16(c.esp + 0x14u));  // 00044887 movzx eax, word ptr [esp+0x14]
    if (int32_t(c.eax) > int32_t(c.edx)) goto loc_000448CD;  // 0004488E jnle 0x000448CD
    c.edx = R32(c.ebx);  // 00044890 mov edx, [ebx]
    c.eax = R32(c.edx + 0x8u);  // 00044892 mov eax, [edx+0x08]
    if (c.eax == 0) goto loc_000448CD;  // 00044897 jz 0x000448CD
    c.eax = R32(c.edx + 0x24u);  // 00044899 mov eax, [edx+0x24]
    if (c.eax == 0) goto loc_000448CD;  // 0004489E jz 0x000448CD
    if (c.eax != 0) {  // 000448A2 jz 0x000448AE
        c.esi = R32(c.eax);  // 000448A4 mov esi, [eax]
        W32(c.edx + 0x24u, c.esi);  // 000448A6 mov [edx+0x24], esi
        c.eax = c.eax + 0xFFFFFFFCu;  // 000448A9 add eax, 0xFFFFFFFC
        goto loc_000448B0;  // 000448AC jmp 0x000448B0
    }
    c.eax = 0u;  // 000448AE xor eax, eax
loc_000448B0:
    c.esi = R32(c.edx + 0x8u);  // 000448B0 mov esi, [edx+0x08]
    c.esi = c.esi - 1u;  // 000448B3 dec esi
    W32(c.edx + 0x8u, c.esi);  // 000448B4 mov [edx+0x08], esi
    c.edi = c.esi;  // 000448B7 mov edi, esi
    c.esi = R32(c.edx + 0x4u);  // 000448B9 mov esi, [edx+0x04]
    c.esi = c.esi - c.edi;  // 000448BC sub esi, edi
    c.edi = R32(c.edx + 0x14u);  // 000448BE mov edi, [edx+0x14]
    if (c.edi > c.esi) c.esi = c.edi;  // 000448C3 cmovnbe esi, edi
    ua = c.eax;
    W32(c.edx + 0x14u, c.esi);  // 000448C8 mov [edx+0x14], esi
    if (ua != 0) goto loc_00044902;  // 000448CB jnz 0x00044902
loc_000448CD:
    c.esi = R32(c.esp + 0x18u);  // 000448CD mov esi, [esp+0x18]
    c.eax = R32(c.ecx + 0x24u);  // 000448D1 mov eax, [ecx+0x24]
    c.ebp = c.ebp + 1u;  // 000448D4 inc ebp
    c.esi = c.esi + 0x2u;  // 000448D5 add esi, 0x02
    c.ebx = c.ebx + 0x4u;  // 000448D8 add ebx, 0x04
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x18u, c.esi);  // 000448DD mov [esp+0x18], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_00044880;  // 000448E1 jl 0x00044880
loc_000448E3:
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x3Au)));  // 000448E3 mov al, byte ptr [ecx+0x3A]
    if ((c.eax & 0xFF) == 0) {  // 000448E8 jnz 0x00044900
        c.eax = R32(c.esp + 0x14u);  // 000448EA mov eax, [esp+0x14]
        Push(c, c.eax);  // 000448EE push eax
        Push(c, 0x10u);  // 000448EF push 0x10
        CallAt(c, 0x00042C50, 0x000448F6);  // 000448F1 call 0x00042C50
        c.esp = c.esp + 0x8u;  // 000448F6 add esp, 0x08
        c.edi = Pop(c);  // 000448F9 pop edi
        c.esi = Pop(c);  // 000448FA pop esi
        c.ebp = Pop(c);  // 000448FB pop ebp
        c.ebx = Pop(c);  // 000448FC pop ebx
        return Ret(c, 0x8);  // 000448FD ret 0x08
    }
    c.eax = 0u;  // 00044900 xor eax, eax
loc_00044902:
    c.edi = Pop(c);  // 00044902 pop edi
    c.esi = Pop(c);  // 00044903 pop esi
    c.ebp = Pop(c);  // 00044904 pop ebp
    c.ebx = Pop(c);  // 00044905 pop ebx
    return Ret(c, 0x8);  // 00044906 ret 0x08
}

// SmallHeap_Free (00044910)
// SmallHeap_Free: a block put back on the free list of the pool that holds it (its free count up), else freed to
// the zone heaps; nothing for 0
void SmallHeap_Free(X86Context& c) {
    Push(c, c.esi);  // 00044910 push esi
    c.esi = R32(c.esp + 0x8u);  // 00044911 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_00044942;  // 00044917 jz 0x00044942
    c.eax = R32(c.ecx);  // 00044919 mov eax, [ecx]
    c.edx = c.ecx + 0x4u;  // 0004491B lea edx, [ecx+0x04]
    c.ecx = c.ecx + c.eax * 4 + 0x4u;  // 0004491E lea ecx, [ecx+eax*4+0x04]
    if (c.edx == c.ecx) goto loc_00044939;  // 00044924 jz 0x00044939
loc_00044926:
    c.eax = R32(c.edx);  // 00044926 mov eax, [edx]
    if (c.esi >= R32(c.eax + 0x18u)) {  // 0004492B jb 0x00044932
        if (c.esi <= R32(c.eax + 0x1Cu)) goto loc_00044946;  // 00044930 jbe 0x00044946
    }
    c.edx = c.edx + 0x4u;  // 00044932 add edx, 0x04
    if (c.edx != c.ecx) goto loc_00044926;  // 00044937 jnz 0x00044926
loc_00044939:
    Push(c, c.esi);  // 00044939 push esi
    CallAt(c, 0x000428D0, 0x0004493F);  // 0004493A call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0004493F add esp, 0x04
loc_00044942:
    c.esi = Pop(c);  // 00044942 pop esi
    return Ret(c, 0x4);  // 00044943 ret 0x04
loc_00044946:
    W32(c.eax + 0x8u, R32(c.eax + 0x8u) + 1u);  // 00044946 inc [eax+0x08]
    c.edx = R32(c.eax + 0x24u);  // 00044949 mov edx, [eax+0x24]
    c.ecx = c.esi + 0x4u;  // 0004494C lea ecx, [esi+0x04]
    W32(c.ecx, c.edx);  // 0004494F mov [ecx], edx
    W32(c.eax + 0x24u, c.ecx);  // 00044951 mov [eax+0x24], ecx
    c.esi = Pop(c);  // 00044954 pop esi
    return Ret(c, 0x4);  // 00044955 ret 0x04
}

// SmallHeap_Owns (00044960)
// SmallHeap_Owns: whether the small-block heap holds block: one of its pools (count at +0, pool pointers from +4)
// spans it (the pool's first and last block at +0x18 and +0x1c, both included). The answer in al, the rest of eax the
// pool slot reached; ecx the last pool looked at, edx the block, as the game leaves them
void SmallHeap_Owns(X86Context& c) {
    c.edx = R32(c.ecx);  // 00044960 mov edx, [ecx]
    Push(c, c.esi);  // 00044962 push esi
    c.eax = c.ecx + 0x4u;  // 00044963 lea eax, [ecx+0x04]
    c.esi = c.ecx + c.edx * 4 + 0x4u;  // 00044966 lea esi, [ecx+edx*4+0x04]
    if (c.eax == c.esi) goto loc_00044985;  // 0004496C jz 0x00044985
    c.edx = R32(c.esp + 0x8u);  // 0004496E mov edx, [esp+0x08]
loc_00044972:
    c.ecx = R32(c.eax);  // 00044972 mov ecx, [eax]
    if (c.edx >= R32(c.ecx + 0x18u)) {  // 00044977 jb 0x0004497E
        if (c.edx <= R32(c.ecx + 0x1Cu)) goto loc_0004498B;  // 0004497C jbe 0x0004498B
    }
    c.eax = c.eax + 0x4u;  // 0004497E add eax, 0x04
    if (c.eax != c.esi) goto loc_00044972;  // 00044983 jnz 0x00044972
loc_00044985:
    SetLow8(c.eax, 0u);  // 00044985 xor al, al
    c.esi = Pop(c);  // 00044987 pop esi
    return Ret(c, 0x4);  // 00044988 ret 0x04
loc_0004498B:
    SetLow8(c.eax, 0x1u);  // 0004498B mov al, 0x01
    c.esi = Pop(c);  // 0004498D pop esi
    return Ret(c, 0x4);  // 0004498E ret 0x04
}

// FastAcos (000A7570)
// FastAcos: the arc cosine of x by the game's polynomials: below 0x0083eb24 in size the odd series in |x|, else the
// one in sqrt((1 - |x|) / 2) (x87); the series (negated for a negative x) kept in x's stack slot and taken from
// 0x0083ed0c in x87, which is the answer; xmm0 the series, xmm1 its negation or 0
void FastAcos(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 000A7570 push ecx
    x87_push(c, double(F(c.esp + 0x8u)));  // 000A7571 fld [esp+0x08]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000A7575 fabs
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000A7577 fst [esp]
    x87_push(c, double(F(0x83EB24u)));  // 000A757A fld [0x0083EB24]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000A7580 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000A7582 fstp st0
    if (da > db) {  // 000A7584 jbe 0x000A75CD
        LoadSS(c, 4, R32(c.esp));  // 000A7586 movss xmm4, dword ptr [esp]
        c.xmm[3] = c.xmm[4];  // 000A758B movaps xmm3, xmm4
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 000A758E mulss xmm3, xmm4
        c.xmm[1] = c.xmm[3];  // 000A7592 movaps xmm1, xmm3
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 000A7595 mulss xmm1, xmm4
        c.xmm[2] = c.xmm[1];  // 000A7599 movaps xmm2, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE9Cu));  // 000A759C mulss xmm1, [0x0083EE9C]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000A75A4 mulss xmm2, xmm3
        c.xmm[0] = c.xmm[2];  // 000A75A8 movaps xmm0, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EE98u));  // 000A75AB mulss xmm2, [0x0083EE98]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A75B3 mulss xmm0, xmm3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE94u));  // 000A75B7 mulss xmm0, [0x0083EE94]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000A75BF addss xmm0, xmm2
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000A75C3 addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000A75C7 addss xmm0, xmm4
        goto loc_000A7638;  // 000A75CB jmp 0x000A7638
    }
    x87_push(c, double(F(0x83EB20u)));  // 000A75CD fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000A75D3 fsub [esp]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000A75D6 fmul [0x0083EB24]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000A75DC fabs
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000A75DE fsqrt
    FstpF(c, c.esp);  // 000A75E0 fstp [esp]
    LoadSS(c, 3, R32(c.esp));  // 000A75E3 movss xmm3, dword ptr [esp]
    c.xmm[4] = c.xmm[3];  // 000A75E8 movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 000A75EB mulss xmm4, xmm3
    c.xmm[1] = c.xmm[4];  // 000A75EF movaps xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000A75F2 mulss xmm1, xmm3
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EBA8u));  // 000A75F6 mulss xmm3, [0x0083EBA8]
    c.xmm[2] = c.xmm[1];  // 000A75FE movaps xmm2, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE90u));  // 000A7601 mulss xmm1, [0x0083EE90]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 000A7609 mulss xmm2, xmm4
    c.xmm[0] = c.xmm[2];  // 000A760D movaps xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83ED2Cu));  // 000A7610 mulss xmm2, [0x0083ED2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000A7618 mulss xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE8Cu));  // 000A761C mulss xmm0, [0x0083EE8C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000A7624 subss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A7628 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 000A762C subss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EE88u));  // 000A7630 addss xmm0, [0x0083EE88]
loc_000A7638:
    c.xmm[1] = X86Xmm{};  // 000A7638 xorps xmm1, xmm1
    x87_push(c, double(F(0x83ED0Cu)));  // 000A763B fld [0x0083ED0C]
    if (c.xmm[1].f[0] > F(c.esp + 0x8u)) {  // 000A7646 jbe 0x000A7658
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 000A7648 subss xmm1, xmm0
        W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 000A764C movss [esp+0x08], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000A7652 fsub [esp+0x08]
        c.ecx = Pop(c);  // 000A7656 pop ecx
        return Ret(c);  // 000A7657 ret
    }
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000A7658 movss [esp+0x08], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000A765E fsub [esp+0x08]
    c.ecx = Pop(c);  // 000A7662 pop ecx
    return Ret(c);  // 000A7663 ret
}

// apsColor_PackScaled (000A7670)
// apsColor_PackScaled: a colour (r, g, b and an alpha of 1, the colour's own alpha unused) times a scale vector
// (16-byte aligned) times 255, clamped to [0, 255] lane by lane (maxps then minps), packed as ARGB bytes by _ftol;
// xmm0..xmm3 as the game leaves them
void apsColor_PackScaled(X86Context& c) {
    Push(c, c.ebp);  // 000A7670 push ebp
    c.ebp = c.esp;  // 000A7671 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A7673 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 000A7676 sub esp, 0x1C
    Push(c, c.esi);  // 000A7679 push esi
    c.eax = R32(c.ebp + 0xCu);  // 000A767A mov eax, [ebp+0x0C]
    c.xmm[1] = M128(c.eax);  // 000A767D movaps xmm1, [eax]
    c.ecx = R32(c.ebp + 0x8u);  // 000A7680 mov ecx, [ebp+0x08]
    c.edx = R32(c.ecx);  // 000A7683 mov edx, [ecx]
    c.eax = R32(c.ecx + 0x4u);  // 000A7685 mov eax, [ecx+0x04]
    LoadSS(c, 2, R32(0x83EB20u));  // 000A7688 movss xmm2, dword ptr [0x0083EB20]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 000A7690 movss xmm0, dword ptr [0x0083EB8C]
    W32(c.esp + 0x10u, c.edx);  // 000A7698 mov [esp+0x10], edx
    c.edx = R32(c.ecx + 0x8u);  // 000A769C mov edx, [ecx+0x08]
    W32(c.esp + 0x14u, c.eax);  // 000A769F mov [esp+0x14], eax
    c.eax = R32(c.ecx + 0xCu);  // 000A76A3 mov eax, [ecx+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 000A76A6 mov [esp+0x1C], eax
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 000A76AA movss [esp+0x1C], xmm2
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000A76B0 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000A76B4 mulps xmm1, xmm0
    W32(c.esp + 0x18u, c.edx);  // 000A76B7 mov [esp+0x18], edx
    c.xmm[2] = M128(c.esp + 0x10u);  // 000A76BB movaps xmm2, [esp+0x10]
    MulPs(c.xmm[1], c.xmm[2]);  // 000A76C0 mulps xmm1, xmm2
    LoadSS(c, 2, R32(0x83EAFCu));  // 000A76C3 movss xmm2, dword ptr [0x0083EAFC]
    ShufPs(c.xmm[2], c.xmm[2], 0x00u);  // 000A76CB shufps xmm2, xmm2, 0x00
    c.xmm[3] = c.xmm[2];  // 000A76CF movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0x00u);  // 000A76D2 shufps xmm3, xmm2, 0x00
    c.xmm[2] = c.xmm[3];  // 000A76D6 movaps xmm2, xmm3
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[2].f[i], b = v.f[i]; (void)a; c.xmm[2].f[i] = sse_max(a, b); } }  // 000A76D9 maxps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000A76DC movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000A76DF shufps xmm1, xmm0, 0x00
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 000A76E3 minps xmm1, xmm2
    M128(c.esp + 0x10u) = c.xmm[1];  // 000A76E6 movaps [esp+0x10], xmm1
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 000A76EB fld [esp+0x1C]
    CallAt(c, 0x001F0BF4, 0x000A76F4);  // 000A76EF call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 000A76F4 fld [esp+0x10]
    c.esi = c.eax;  // 000A76F8 mov esi, eax
    c.esi = c.esi << 8u;  // 000A76FA shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x000A7702);  // 000A76FD call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 000A7702 fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 000A7706 or esi, eax
    c.esi = c.esi << 8u;  // 000A7708 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x000A7710);  // 000A770B call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 000A7710 fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 000A7714 or esi, eax
    c.esi = c.esi << 8u;  // 000A7716 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x000A771E);  // 000A7719 call 0x001F0BF4
    c.eax = c.eax | c.esi;  // 000A771E or eax, esi
    c.esi = Pop(c);  // 000A7720 pop esi
    c.esp = c.ebp;  // 000A7721 mov esp, ebp
    c.ebp = Pop(c);  // 000A7723 pop ebp
    return Ret(c);  // 000A7724 ret
}

// RayPlaneIntersectFrac (000AFF30)
// RayPlaneIntersectFrac: the ray's fraction for the plane through q with normal n (16 bytes each), as the game takes
// it: n.(p - q) over n.dir; the constant 0x007cc950 when |n.dir| is below 0x0083ed50
void RayPlaneIntersectFrac(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ebp);  // 000AFF30 push ebp
    c.ebp = c.esp;  // 000AFF31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000AFF33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 000AFF36 sub esp, 0x10
    c.eax = R32(c.ebp + 0xCu);  // 000AFF39 mov eax, [ebp+0x0C]
    c.ecx = R32(c.ebp + 0x14u);  // 000AFF3C mov ecx, [ebp+0x14]
    c.xmm[0] = M128(c.eax);  // 000AFF3F movaps xmm0, [eax]
    c.xmm[2] = M128(c.ecx);  // 000AFF42 movaps xmm2, [ecx]
    c.xmm[1] = c.xmm[0];  // 000AFF45 movaps xmm1, xmm0
    MulPs(c.xmm[1], c.xmm[2]);  // 000AFF48 mulps xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 000AFF4B movaps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 000AFF4E movaps xmm3, xmm1
    ShufPs(c.xmm[2], c.xmm[1], 0xAAu);  // 000AFF51 shufps xmm2, xmm1, 0xAA
    ShufPs(c.xmm[3], c.xmm[1], 0x55u);  // 000AFF55 shufps xmm3, xmm1, 0x55
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 000AFF59 addss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000AFF5D addss xmm1, xmm2
    M128(c.esp) = c.xmm[1];  // 000AFF61 movaps [esp], xmm1
    x87_push(c, double(F(c.esp)));  // 000AFF65 fld [esp]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 000AFF68 fabs
    x87_push(c, double(F(0x83ED50u)));  // 000AFF6A fld [0x0083ED50]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 000AFF70 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000AFF72 fstp st0
    if (da > db) {  // 000AFF74 jbe 0x000AFF80
        x87_push(c, double(F(0x7CC950u)));  // 000AFF76 fld [0x007CC950]
        c.esp = c.ebp;  // 000AFF7C mov esp, ebp
        c.ebp = Pop(c);  // 000AFF7E pop ebp
        return Ret(c);  // 000AFF7F ret
    }
    c.edx = R32(c.ebp + 0x10u);  // 000AFF80 mov edx, [ebp+0x10]
    c.eax = R32(c.ebp + 0x8u);  // 000AFF83 mov eax, [ebp+0x08]
    c.xmm[2] = M128(c.edx);  // 000AFF86 movaps xmm2, [edx]
    c.xmm[1] = M128(c.eax);  // 000AFF89 movaps xmm1, [eax]
    SubPs(c.xmm[1], c.xmm[2]);  // 000AFF8C subps xmm1, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 000AFF8F mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 000AFF92 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000AFF95 shufps xmm1, xmm0, 0xAA
    c.xmm[2] = c.xmm[0];  // 000AFF99 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000AFF9C shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000AFFA0 addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000AFFA4 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp));  // 000AFFA8 movss xmm1, dword ptr [esp]
    ShufPs(c.xmm[1], c.xmm[1], 0x00u);  // 000AFFAD shufps xmm1, xmm1, 0x00
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000AFFB1 divss xmm0, xmm1
    M128(c.esp) = c.xmm[0];  // 000AFFB5 movaps [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 000AFFB9 fld [esp]
    c.esp = c.ebp;  // 000AFFBC mov esp, ebp
    c.ebp = Pop(c);  // 000AFFBE pop ebp
    return Ret(c);  // 000AFFBF ret
}

// Mat34_FromRotationVector (000B9080)
// Mat34_FromRotationVector: the rotation about v (16 bytes) by its length times scale (x87): the identity
// (Matrix_Identity) when the length is below 0x0083effc; else the axis v over its length and the sine and cosine of
// the angle (the recompiled fsin and fcos)
void Mat34_FromRotationVector(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000B9080 push ebp
    c.ebp = c.esp;  // 000B9081 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B9083 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 000B9086 sub esp, 0x20
    c.eax = R32(c.ebp + 0xCu);  // 000B9089 mov eax, [ebp+0x0C]
    c.xmm[1] = M128(c.eax);  // 000B908C movaps xmm1, [eax]
    c.xmm[0] = c.xmm[1];  // 000B908F movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000B9092 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 000B9095 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 000B9098 movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 000B909B shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 000B909F shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000B90A3 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B90A7 addss xmm0, xmm2
    c.xmm[2] = M128(0x7CD650u);  // 000B90AB movaps xmm2, [0x007CD650]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    M128(c.esp + 0x10u) = c.xmm[0];  // 000B90B5 movaps [esp+0x10], xmm0
    if (!((fa < fb || fa > fb))) {  // 000B90BA jnz 0x000B90DD
        c.ecx = R32(c.esp + 0x10u);  // 000B90BC mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 000B90C0 mov edx, [esp+0x14]
        c.eax = R32(c.esp + 0x18u);  // 000B90C4 mov eax, [esp+0x18]
        W32(c.esp, c.ecx);  // 000B90C8 mov [esp], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 000B90CB mov ecx, [esp+0x1C]
        W32(c.esp + 0x4u, c.edx);  // 000B90CF mov [esp+0x04], edx
        W32(c.esp + 0x8u, c.eax);  // 000B90D3 mov [esp+0x08], eax
        W32(c.esp + 0xCu, c.ecx);  // 000B90D7 mov [esp+0x0C], ecx
        goto loc_000B911A;  // 000B90DB jmp 0x000B911A
    }
    c.xmm[3] = M128(0x7CD640u);  // 000B90DD movaps xmm3, [0x007CD640]
    M128(c.esp + 0x10u) = c.xmm[0];  // 000B90E4 movaps [esp+0x10], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 000B90E9 rsqrtss xmm2, xmm0
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 000B90ED movss [esp+0x10], xmm2
    c.xmm[2] = M128(c.esp + 0x10u);  // 000B90F3 movaps xmm2, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B90F8 mulss xmm0, xmm2
    c.xmm[4] = c.xmm[0];  // 000B90FC movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 000B90FF mulss xmm4, xmm2
    c.xmm[2] = M128(0x7CD630u);  // 000B9103 movaps xmm2, [0x007CD630]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 000B910A subss xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 000B910E mulss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000B9112 mulss xmm2, xmm3
    M128(c.esp) = c.xmm[2];  // 000B9116 movaps [esp], xmm2
loc_000B911A:
    LoadSS(c, 0, R32(0x83EFFCu));  // 000B911A movss xmm0, dword ptr [0x0083EFFC]
    LoadSS(c, 2, R32(c.esp));  // 000B9122 movss xmm2, dword ptr [esp]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 000B912A jbe 0x000B913C
        c.edx = R32(c.ebp + 0x8u);  // 000B912C mov edx, [ebp+0x08]
        Push(c, c.edx);  // 000B912F push edx
        CallAt(c, 0x0001C140, 0x000B9135);  // 000B9130 call 0x0001C140
        c.esp = c.esp + 0x4u;  // 000B9135 add esp, 0x04
        c.esp = c.ebp;  // 000B9138 mov esp, ebp
        c.ebp = Pop(c);  // 000B913A pop ebp
        return Ret(c);  // 000B913B ret
    }
    x87_push(c, double(F(c.esp)));  // 000B913C fld [esp]
    c.esp = c.esp - 0x8u;  // 000B913F sub esp, 0x08
    { uint32_t ea = (uint32_t)(c.ebp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000B9142 fmul [ebp+0x10]
    LoadSS(c, 0, R32(0x83EB20u));  // 000B9145 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = R32(c.ebp + 0x8u);  // 000B914D mov ecx, [ebp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 000B9150 divss xmm0, xmm2
    { double v = ST(c, 0); x87_push(c, v); }  // 000B9154 fld st0
    c.eax = c.esp + 0x18u;  // 000B9156 lea eax, [esp+0x18]
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 000B915A fcos
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B915C shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[1]);  // 000B9160 mulps xmm0, xmm1
    M128(c.esp + 0x18u) = c.xmm[0];  // 000B9163 movaps [esp+0x18], xmm0
    FstpF(c, c.esp + 0x4u);  // 000B9168 fstp [esp+0x04]
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 000B916C fsin
    FstpF(c, c.esp);  // 000B916E fstp [esp]
    Push(c, c.eax);  // 000B9171 push eax
    Push(c, c.ecx);  // 000B9172 push ecx
    CallAt(c, 0x000B8ED0, 0x000B9178);  // 000B9173 call 0x000B8ED0
    c.esp = c.esp + 0x10u;  // 000B9178 add esp, 0x10
    c.esp = c.ebp;  // 000B917B mov esp, ebp
    c.ebp = Pop(c);  // 000B917D pop ebp
    return Ret(c);  // 000B917E ret
}

// Mat34_RotationBetweenVectors (000B9180)
// Mat34_RotationBetweenVectors: the rotation taking a to b (16 bytes each): about their cross product, the identity
// (Matrix_Identity) when its squared length is below 0x0083effc; the sine and cosine from the cross product's length
// and the dot product over their joint length (x87)
void Mat34_RotationBetweenVectors(X86Context& c) {
    Push(c, c.ebp);  // 000B9180 push ebp
    c.ebp = c.esp;  // 000B9181 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000B9183 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 000B9186 sub esp, 0x30
    c.ecx = R32(c.ebp + 0x10u);  // 000B9189 mov ecx, [ebp+0x10]
    c.xmm[3] = M128(c.ecx);  // 000B918C movaps xmm3, [ecx]
    c.eax = R32(c.ebp + 0xCu);  // 000B918F mov eax, [ebp+0x0C]
    c.xmm[2] = M128(c.eax);  // 000B9192 movaps xmm2, [eax]
    c.xmm[1] = c.xmm[3];  // 000B9195 movaps xmm1, xmm3
    ShufPs(c.xmm[1], c.xmm[3], 0xC9u);  // 000B9198 shufps xmm1, xmm3, 0xC9
    c.xmm[0] = c.xmm[2];  // 000B919C movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0xC9u);  // 000B919F shufps xmm0, xmm2, 0xC9
    MulPs(c.xmm[0], c.xmm[3]);  // 000B91A3 mulps xmm0, xmm3
    c.xmm[4] = c.xmm[2];  // 000B91A6 movaps xmm4, xmm2
    MulPs(c.xmm[4], c.xmm[1]);  // 000B91A9 mulps xmm4, xmm1
    c.xmm[1] = c.xmm[4];  // 000B91AC movaps xmm1, xmm4
    SubPs(c.xmm[1], c.xmm[0]);  // 000B91AF subps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 000B91B2 shufps xmm1, xmm1, 0xC9
    c.xmm[0] = c.xmm[1];  // 000B91B6 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 000B91B9 mulps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 000B91BC movaps xmm4, xmm0
    c.xmm[5] = c.xmm[0];  // 000B91BF movaps xmm5, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 000B91C2 shufps xmm4, xmm0, 0xAA
    ShufPs(c.xmm[5], c.xmm[0], 0x55u);  // 000B91C6 shufps xmm5, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 000B91CA addss xmm0, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000B91CE addss xmm0, xmm4
    M128(c.esp + 0x10u) = c.xmm[0];  // 000B91D2 movaps [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83EFFCu));  // 000B91D7 movss xmm0, dword ptr [0x0083EFFC]
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 000B91E4 jbe 0x000B91F6
        c.edx = R32(c.ebp + 0x8u);  // 000B91E6 mov edx, [ebp+0x08]
        Push(c, c.edx);  // 000B91E9 push edx
        CallAt(c, 0x0001C140, 0x000B91EF);  // 000B91EA call 0x0001C140
        c.esp = c.esp + 0x4u;  // 000B91EF add esp, 0x04
        c.esp = c.ebp;  // 000B91F2 mov esp, ebp
        c.ebp = Pop(c);  // 000B91F4 pop ebp
        return Ret(c);  // 000B91F5 ret
    }
    x87_push(c, double(F(c.esp + 0x10u)));  // 000B91F6 fld [esp+0x10]
    MulPs(c.xmm[2], c.xmm[3]);  // 000B91FA mulps xmm2, xmm3
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000B91FD fsqrt
    c.ecx = R32(c.ebp + 0x8u);  // 000B91FF mov ecx, [ebp+0x08]
    c.esp = c.esp - 0x8u;  // 000B9202 sub esp, 0x08
    c.eax = c.esp + 0x28u;  // 000B9205 lea eax, [esp+0x28]
    FstpF(c, c.esp + 0x10u);  // 000B9209 fstp [esp+0x10]
    x87_push(c, double(F(0x83EB20u)));  // 000B920D fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000B9213 fdiv [esp+0x10]
    FstpF(c, c.esp + 0x14u);  // 000B9217 fstp [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000B921B movss xmm0, dword ptr [esp+0x14]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000B9221 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 000B9225 mulps xmm1, xmm0
    M128(c.esp + 0x28u) = c.xmm[1];  // 000B9228 movaps [esp+0x28], xmm1
    c.xmm[0] = c.xmm[2];  // 000B922D movaps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 000B9230 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 000B9233 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 000B9237 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000B923B addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000B923F addss xmm0, xmm1
    M128(c.esp + 0x18u) = c.xmm[0];  // 000B9243 movaps [esp+0x18], xmm0
    x87_push(c, double(F(c.esp + 0x18u)));  // 000B9248 fld [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000B924C fmul [esp+0x18]
    LoadSS(c, 0, R32(0x83EB20u));  // 000B9250 movss xmm0, dword ptr [0x0083EB20]
    x87_push(c, double(F(c.esp + 0x10u)));  // 000B9258 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000B925C fmul [esp+0x10]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 000B9260 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000B9262 fsqrt
    FstpF(c, c.esp + 0x14u);  // 000B9264 fstp [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x14u);  // 000B9268 divss xmm0, [esp+0x14]
    c.xmm[1] = c.xmm[0];  // 000B926E movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x18u));  // 000B9271 mulss xmm1, [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 000B9277 mulss xmm0, [esp+0x10]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 000B927D movss [esp+0x04], xmm1
    W32(c.esp, c.xmm[0].u[0]);  // 000B9283 movss [esp], xmm0
    Push(c, c.eax);  // 000B9288 push eax
    Push(c, c.ecx);  // 000B9289 push ecx
    CallAt(c, 0x000B8ED0, 0x000B928F);  // 000B928A call 0x000B8ED0
    c.esp = c.esp + 0x10u;  // 000B928F add esp, 0x10
    c.esp = c.ebp;  // 000B9292 mov esp, ebp
    c.ebp = Pop(c);  // 000B9294 pop ebp
    return Ret(c);  // 000B9295 ret
}

// ScrField_IsIntSet (00129830)
// ScrField_IsIntSet (out, ent): whether the int field is there with a value other than the undefined int at def
// (0x922ec0, for some 0x922eb4); a missing field reads as undefined. ecx is left with the undefined int, its low byte
// the answer
void ScrField_IsIntSet(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00129830 push esi
    c.esi = R32(c.esp + 0xCu);  // 00129831 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00129835 push esi
    CallAt(c, R32(0x922214u), 0x0012983C);  // 00129836 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012983C add esp, 0x04
    if (c.eax != 0) {  // 00129841 jz 0x00129850
        Push(c, c.esi);  // 00129843 push esi
        CallAt(c, 0x0011DB20, 0x00129849);  // 00129844 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129849 add esp, 0x04
        if (c.eax != 0) goto loc_00129859;  // 0012984E jnz 0x00129859
    }
    c.eax = R32(c.esp + 0x8u);  // 00129850 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00129854 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129857 pop esi
    return Ret(c);  // 00129858 ret
loc_00129859:
    Push(c, 0x9A652FCDu);  // 00129859 push 0x9A652FCD
    c.ecx = c.eax;  // 0012985E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129865);  // 00129860 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00129867 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0012986D jz 0x0012987E
        c.eax = R32(c.eax);  // 0012986F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00129873 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129877 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012987A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012987C pop esi
        return Ret(c);  // 0012987D ret
    }
    c.eax = c.ecx;  // 0012987E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00129882 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00129886 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129889 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012988B pop esi
    return Ret(c);  // 0012988C ret
}

// ScrField_InitFloat (00129BC0)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat(X86Context& c) {
    Push(c, c.ecx);  // 00129BC0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00129BC1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00129BC5 push esi
    Push(c, c.eax);  // 00129BC6 push eax
    CallAt(c, 0x0011DB20, 0x00129BCC);  // 00129BC7 call 0x0011DB20
    c.esi = c.eax;  // 00129BCC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129BCE add esp, 0x04
    if (c.esi == 0) {  // 00129BD3 jnz 0x00129BDA
        c.esi = 0x922E94u;  // 00129BD5 mov esi, 0x922E94
    }
    Push(c, 0x8166D37Cu);  // 00129BDA push 0x8166D37C
    c.ecx = c.esi;  // 00129BDF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129BE6);  // 00129BE1 call 0x0011DB70
    if (c.eax == 0) {  // 00129BE8 jnz 0x00129C09
        LoadSS(c, 0, R32(0x922EACu));  // 00129BEA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00129BF2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00129BF8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00129BFC push ecx
        Push(c, 0x8166D37Cu);  // 00129BFD push 0x8166D37C
        c.ecx = c.esi;  // 00129C02 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129C09);  // 00129C04 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129C09 pop esi
    c.ecx = Pop(c);  // 00129C0A pop ecx
    return Ret(c);  // 00129C0B ret
}

// ScrField_IsFloatSet (00129C10)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00129C10 push ecx
    Push(c, c.esi);  // 00129C11 push esi
    c.esi = R32(c.esp + 0x10u);  // 00129C12 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00129C16 push esi
    CallAt(c, R32(0x922214u), 0x00129C1D);  // 00129C17 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129C1D add esp, 0x04
    if (c.eax != 0) {  // 00129C22 jz 0x00129C31
        Push(c, c.esi);  // 00129C24 push esi
        CallAt(c, 0x0011DB20, 0x00129C2A);  // 00129C25 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129C2A add esp, 0x04
        if (c.eax != 0) goto loc_00129C3B;  // 00129C2F jnz 0x00129C3B
    }
    c.eax = R32(c.esp + 0xCu);  // 00129C31 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00129C35 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129C38 pop esi
    c.ecx = Pop(c);  // 00129C39 pop ecx
    return Ret(c);  // 00129C3A ret
loc_00129C3B:
    Push(c, 0x8166D37Cu);  // 00129C3B push 0x8166D37C
    c.ecx = c.eax;  // 00129C40 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129C47);  // 00129C42 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00129C49 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00129C51 jz 0x00129C57
        c.eax = R32(c.eax);  // 00129C53 mov eax, [eax]
        goto loc_00129C61;  // 00129C55 jmp 0x00129C61
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00129C57 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 00129C5D mov eax, [esp+0x04]
loc_00129C61:
    W32(c.esp + 0x4u, c.eax);  // 00129C61 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00129C65 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00129C6E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00129C72 jnp 0x00129C87
        c.eax = 0x1u;  // 00129C74 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 00129C7B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00129C7F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129C82 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129C84 pop esi
        c.ecx = Pop(c);  // 00129C85 pop ecx
        return Ret(c);  // 00129C86 ret
    }
    c.eax = 0u;  // 00129C87 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 00129C8B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00129C8F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129C92 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129C94 pop esi
    c.ecx = Pop(c);  // 00129C95 pop ecx
    return Ret(c);  // 00129C96 ret
}

// ScrField_IsFloatSet_00129CF0 (00129CF0)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00129CF0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00129CF0 push ecx
    Push(c, c.esi);  // 00129CF1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00129CF2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00129CF6 push esi
    CallAt(c, R32(0x922214u), 0x00129CFD);  // 00129CF7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129CFD add esp, 0x04
    if (c.eax != 0) {  // 00129D02 jz 0x00129D11
        Push(c, c.esi);  // 00129D04 push esi
        CallAt(c, 0x0011DB20, 0x00129D0A);  // 00129D05 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129D0A add esp, 0x04
        if (c.eax != 0) goto loc_00129D1B;  // 00129D0F jnz 0x00129D1B
    }
    c.eax = R32(c.esp + 0xCu);  // 00129D11 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00129D15 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129D18 pop esi
    c.ecx = Pop(c);  // 00129D19 pop ecx
    return Ret(c);  // 00129D1A ret
loc_00129D1B:
    Push(c, 0x2297B461u);  // 00129D1B push 0x2297B461
    c.ecx = c.eax;  // 00129D20 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129D27);  // 00129D22 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00129D29 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00129D31 jz 0x00129D37
        c.eax = R32(c.eax);  // 00129D33 mov eax, [eax]
        goto loc_00129D41;  // 00129D35 jmp 0x00129D41
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00129D37 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 00129D3D mov eax, [esp+0x04]
loc_00129D41:
    W32(c.esp + 0x4u, c.eax);  // 00129D41 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00129D45 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00129D4E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00129D52 jnp 0x00129D67
        c.eax = 0x1u;  // 00129D54 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 00129D5B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00129D5F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129D62 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129D64 pop esi
        c.ecx = Pop(c);  // 00129D65 pop ecx
        return Ret(c);  // 00129D66 ret
    }
    c.eax = 0u;  // 00129D67 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 00129D6B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00129D6F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129D72 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129D74 pop esi
    c.ecx = Pop(c);  // 00129D75 pop ecx
    return Ret(c);  // 00129D76 ret
}

// ScrField_InitFloat_00129ED0 (00129ED0)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_00129ED0(X86Context& c) {
    Push(c, c.ecx);  // 00129ED0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00129ED1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00129ED5 push esi
    Push(c, c.eax);  // 00129ED6 push eax
    CallAt(c, 0x0011DB20, 0x00129EDC);  // 00129ED7 call 0x0011DB20
    c.esi = c.eax;  // 00129EDC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00129EDE add esp, 0x04
    if (c.esi == 0) {  // 00129EE3 jnz 0x00129EEA
        c.esi = 0x922E94u;  // 00129EE5 mov esi, 0x922E94
    }
    Push(c, 0xA22FA6BAu);  // 00129EEA push 0xA22FA6BA
    c.ecx = c.esi;  // 00129EEF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00129EF6);  // 00129EF1 call 0x0011DB70
    if (c.eax == 0) {  // 00129EF8 jnz 0x00129F19
        LoadSS(c, 0, R32(0x922EACu));  // 00129EFA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00129F02 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00129F08 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00129F0C push ecx
        Push(c, 0xA22FA6BAu);  // 00129F0D push 0xA22FA6BA
        c.ecx = c.esi;  // 00129F12 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00129F19);  // 00129F14 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00129F19 pop esi
    c.ecx = Pop(c);  // 00129F1A pop ecx
    return Ret(c);  // 00129F1B ret
}

// ScrField_IsFloatSet_00129F20 (00129F20)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_00129F20(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00129F20 push ecx
    Push(c, c.esi);  // 00129F21 push esi
    c.esi = R32(c.esp + 0x10u);  // 00129F22 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00129F26 push esi
    CallAt(c, R32(0x922214u), 0x00129F2D);  // 00129F27 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00129F2D add esp, 0x04
    if (c.eax != 0) {  // 00129F32 jz 0x00129F41
        Push(c, c.esi);  // 00129F34 push esi
        CallAt(c, 0x0011DB20, 0x00129F3A);  // 00129F35 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00129F3A add esp, 0x04
        if (c.eax != 0) goto loc_00129F4B;  // 00129F3F jnz 0x00129F4B
    }
    c.eax = R32(c.esp + 0xCu);  // 00129F41 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00129F45 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00129F48 pop esi
    c.ecx = Pop(c);  // 00129F49 pop ecx
    return Ret(c);  // 00129F4A ret
loc_00129F4B:
    Push(c, 0xA22FA6BAu);  // 00129F4B push 0xA22FA6BA
    c.ecx = c.eax;  // 00129F50 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00129F57);  // 00129F52 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00129F59 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00129F61 jz 0x00129F67
        c.eax = R32(c.eax);  // 00129F63 mov eax, [eax]
        goto loc_00129F71;  // 00129F65 jmp 0x00129F71
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00129F67 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 00129F6D mov eax, [esp+0x04]
loc_00129F71:
    W32(c.esp + 0x4u, c.eax);  // 00129F71 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00129F75 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00129F7E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00129F82 jnp 0x00129F97
        c.eax = 0x1u;  // 00129F84 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 00129F8B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00129F8F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129F92 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00129F94 pop esi
        c.ecx = Pop(c);  // 00129F95 pop ecx
        return Ret(c);  // 00129F96 ret
    }
    c.eax = 0u;  // 00129F97 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 00129F9B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00129F9F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00129FA2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00129FA4 pop esi
    c.ecx = Pop(c);  // 00129FA5 pop ecx
    return Ret(c);  // 00129FA6 ret
}

// ScrField_InitFloat_0012A9E0 (0012A9E0)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_0012A9E0(X86Context& c) {
    Push(c, c.ecx);  // 0012A9E0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012A9E1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012A9E5 push esi
    Push(c, c.eax);  // 0012A9E6 push eax
    CallAt(c, 0x0011DB20, 0x0012A9EC);  // 0012A9E7 call 0x0011DB20
    c.esi = c.eax;  // 0012A9EC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012A9EE add esp, 0x04
    if (c.esi == 0) {  // 0012A9F3 jnz 0x0012A9FA
        c.esi = 0x922E94u;  // 0012A9F5 mov esi, 0x922E94
    }
    Push(c, 0x35EE66AFu);  // 0012A9FA push 0x35EE66AF
    c.ecx = c.esi;  // 0012A9FF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012AA06);  // 0012AA01 call 0x0011DB70
    if (c.eax == 0) {  // 0012AA08 jnz 0x0012AA29
        LoadSS(c, 0, R32(0x922EACu));  // 0012AA0A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012AA12 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0012AA18 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012AA1C push ecx
        Push(c, 0x35EE66AFu);  // 0012AA1D push 0x35EE66AF
        c.ecx = c.esi;  // 0012AA22 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012AA29);  // 0012AA24 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012AA29 pop esi
    c.ecx = Pop(c);  // 0012AA2A pop ecx
    return Ret(c);  // 0012AA2B ret
}

// ScrField_IsFloatSet_0012AA30 (0012AA30)
// ScrField_IsFloatSet (out, ent): whether the float field is there with a value other than the undefined float
// (0x922eac; a NaN counts as set: ucomiss, then lahf and the parity test of ZF and PF); the value passes through a
// stack slot (the pushed ecx) into xmm1, xmm0 the undefined float
void ScrField_IsFloatSet_0012AA30(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0012AA30 push ecx
    Push(c, c.esi);  // 0012AA31 push esi
    c.esi = R32(c.esp + 0x10u);  // 0012AA32 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0012AA36 push esi
    CallAt(c, R32(0x922214u), 0x0012AA3D);  // 0012AA37 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012AA3D add esp, 0x04
    if (c.eax != 0) {  // 0012AA42 jz 0x0012AA51
        Push(c, c.esi);  // 0012AA44 push esi
        CallAt(c, 0x0011DB20, 0x0012AA4A);  // 0012AA45 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012AA4A add esp, 0x04
        if (c.eax != 0) goto loc_0012AA5B;  // 0012AA4F jnz 0x0012AA5B
    }
    c.eax = R32(c.esp + 0xCu);  // 0012AA51 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0012AA55 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012AA58 pop esi
    c.ecx = Pop(c);  // 0012AA59 pop ecx
    return Ret(c);  // 0012AA5A ret
loc_0012AA5B:
    Push(c, 0x35EE66AFu);  // 0012AA5B push 0x35EE66AF
    c.ecx = c.eax;  // 0012AA60 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012AA67);  // 0012AA62 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0012AA69 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0012AA71 jz 0x0012AA77
        c.eax = R32(c.eax);  // 0012AA73 mov eax, [eax]
        goto loc_0012AA81;  // 0012AA75 jmp 0x0012AA81
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012AA77 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0012AA7D mov eax, [esp+0x04]
loc_0012AA81:
    W32(c.esp + 0x4u, c.eax);  // 0012AA81 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0012AA85 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012AA8E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012AA92 jnp 0x0012AAA7
        c.eax = 0x1u;  // 0012AA94 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0012AA9B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012AA9F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AAA2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012AAA4 pop esi
        c.ecx = Pop(c);  // 0012AAA5 pop ecx
        return Ret(c);  // 0012AAA6 ret
    }
    c.eax = 0u;  // 0012AAA7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0012AAAB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0012AAAF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012AAB2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012AAB4 pop esi
    c.ecx = Pop(c);  // 0012AAB5 pop ecx
    return Ret(c);  // 0012AAB6 ret
}

// ScrField_InitZero (0012AD00)
// ScrField_InitZero (ent): the same with 0 (a null object or entity field)
void ScrField_InitZero(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0012AD00 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0012AD04 push esi
    Push(c, c.eax);  // 0012AD05 push eax
    CallAt(c, 0x0011DB20, 0x0012AD0B);  // 0012AD06 call 0x0011DB20
    c.esi = c.eax;  // 0012AD0B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012AD0D add esp, 0x04
    if (c.esi == 0) {  // 0012AD12 jnz 0x0012AD19
        c.esi = 0x922E94u;  // 0012AD14 mov esi, 0x922E94
    }
    Push(c, 0x6BD99ABBu);  // 0012AD19 push 0x6BD99ABB
    c.ecx = c.esi;  // 0012AD1E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012AD25);  // 0012AD20 call 0x0011DB70
    if (c.eax == 0) {  // 0012AD27 jnz 0x0012AD36
        Push(c, c.eax);  // 0012AD29 push eax
        Push(c, 0x6BD99ABBu);  // 0012AD2A push 0x6BD99ABB
        c.ecx = c.esi;  // 0012AD2F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012AD36);  // 0012AD31 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012AD36 pop esi
    return Ret(c);  // 0012AD37 ret
}

// ScrField_InitFloat_0012B400 (0012B400)
// ScrField_InitFloat (ent): the same with the undefined float (0x922eac), passed through a stack slot (the pushed ecx)
void ScrField_InitFloat_0012B400(X86Context& c) {
    Push(c, c.ecx);  // 0012B400 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0012B401 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0012B405 push esi
    Push(c, c.eax);  // 0012B406 push eax
    CallAt(c, 0x0011DB20, 0x0012B40C);  // 0012B407 call 0x0011DB20
    c.esi = c.eax;  // 0012B40C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0012B40E add esp, 0x04
    if (c.esi == 0) {  // 0012B413 jnz 0x0012B41A
        c.esi = 0x922E94u;  // 0012B415 mov esi, 0x922E94
    }
    Push(c, 0xDF09FD77u);  // 0012B41A push 0xDF09FD77
    c.ecx = c.esi;  // 0012B41F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0012B426);  // 0012B421 call 0x0011DB70
    if (c.eax == 0) {  // 0012B428 jnz 0x0012B449
        LoadSS(c, 0, R32(0x922EACu));  // 0012B42A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0012B432 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0012B438 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012B43C push ecx
        Push(c, 0xDF09FD77u);  // 0012B43D push 0xDF09FD77
        c.ecx = c.esi;  // 0012B442 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0012B449);  // 0012B444 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0012B449 pop esi
    c.ecx = Pop(c);  // 0012B44A pop ecx
    return Ret(c);  // 0012B44B ret
}

// StringMap_LookupInto (00202990): a string map lookup (0x2BF80) of the argument's key in the table past ecx+6; the
// found word stored at esi, which is returned (ret 8) (in: ECX, ESI)
void StringMap_LookupInto(X86Context& c) {
    Push(c, c.ecx);  // 00202990 push ecx
    Push(c, 0x0u);  // 00202991 push 0x00
    W8(c.esp + 0x4u, uint8_t(0x0u));  // 00202993 mov byte ptr [esp+0x04], 0x00
    c.eax = R32(c.esp + 0x4u);  // 00202998 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0020299C push eax
    c.eax = R32(c.esp + 0x10u);  // 0020299D mov eax, [esp+0x10]
    c.ecx = c.ecx + 0x6u;  // 002029A1 add ecx, 0x06
    Push(c, c.ecx);  // 002029A4 push ecx
    c.edx = c.esp + 0x14u;  // 002029A5 lea edx, [esp+0x14]
    Push(c, c.edx);  // 002029A9 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 002029AA mov edx, [esp+0x1C]
    Push(c, c.eax);  // 002029AE push eax
    CallAt(c, 0x0002BF80, 0x002029B4);  // 002029AF call 0x0002BF80
    c.ecx = R32(c.esp + 0x8u);  // 002029B4 mov ecx, [esp+0x08]
    W32(c.esi, c.ecx);  // 002029B8 mov [esi], ecx
    c.eax = c.esi;  // 002029BA mov eax, esi
    c.ecx = Pop(c);  // 002029BC pop ecx
    return Ret(c, 0x8);  // 002029BD ret 0x08
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00042C40) { decomp::exact::Heap_AllocAligned(ctx); }
DECOMP_FUNC(00043020) { decomp::exact::Heap_GetMallInfo(ctx); }
DECOMP_FUNC(00043150) { decomp::exact::CallScratch(ctx); }
DECOMP_FUNC(00044330) { decomp::exact::Str_AppendBounded(ctx); }
DECOMP_FUNC(00044810) { decomp::exact::SmallHeap_Destroy(ctx); }
DECOMP_FUNC(00013DF0) { decomp::exact::KeyList_Contains(ctx); }
DECOMP_FUNC(00013E30) { decomp::exact::Vec3_IsNonZero(ctx); }
DECOMP_FUNC(00014780) { decomp::exact::HandleTable256_Init(ctx); }
DECOMP_FUNC(000147E0) { decomp::exact::HandleTable_Alloc(ctx); }
DECOMP_FUNC(00014850) { decomp::exact::HandleTable256_Free(ctx); }
DECOMP_FUNC(00014E40) { decomp::exact::Func_00014E40(ctx); }
DECOMP_FUNC(000152B0) { decomp::exact::BitIterNext(ctx); }
DECOMP_FUNC(00015540) { decomp::exact::BuyHead(ctx); }
DECOMP_FUNC(00015760) { decomp::exact::Insert8(ctx); }
DECOMP_FUNC(00023900) { decomp::exact::ResourceManager_Create(ctx); }
DECOMP_FUNC(00023960) { decomp::exact::ResourceManager_Create_00023960(ctx); }
DECOMP_FUNC(000239C0) { decomp::exact::ResourceManager_Create_000239C0(ctx); }
DECOMP_FUNC(00023A20) { decomp::exact::ResourceManager_CreateLevel(ctx); }
DECOMP_FUNC(00023D80) { decomp::exact::ResourceManager_Create_00023D80(ctx); }
DECOMP_FUNC(00023E70) { decomp::exact::ResourceManager_Create_00023E70(ctx); }
DECOMP_FUNC(00023ED0) { decomp::exact::ResourceManager_CreateSoundBanks(ctx); }
DECOMP_FUNC(00023F30) { decomp::exact::ResourceManager_Create_00023F30(ctx); }
DECOMP_FUNC(00023F90) { decomp::exact::ResourceManager_Create_00023F90(ctx); }
DECOMP_FUNC(00023FF0) { decomp::exact::ResourceManager_Create_00023FF0(ctx); }
DECOMP_FUNC(00024050) { decomp::exact::ResourceManager_Create_00024050(ctx); }
DECOMP_FUNC(00042470) { decomp::exact::Heap_Init(ctx); }
DECOMP_FUNC(00042560) { decomp::exact::Heap_DetachRegion(ctx); }
DECOMP_FUNC(00042710) { decomp::exact::Heap_FreeIn(ctx); }
DECOMP_FUNC(00042830) { decomp::exact::Heap_Sbrk(ctx); }
DECOMP_FUNC(00042860) { decomp::exact::Heap_GetCurrent(ctx); }
DECOMP_FUNC(00042AC0) { decomp::exact::Heap_SelectByIndex(ctx); }
DECOMP_FUNC(00042AF0) { decomp::exact::Heap_AllocAligned_00042AF0(ctx); }
DECOMP_FUNC(00042C30) { decomp::exact::Heap_AllocAligned_00042C30(ctx); }
DECOMP_FUNC(00042CA0) { decomp::exact::Heap_SetCurrent(ctx); }
DECOMP_FUNC(00042DA0) { decomp::exact::Heap_CreateFromZone(ctx); }
DECOMP_FUNC(00042DE0) { decomp::exact::Heap_AllocFromHeap(ctx); }
DECOMP_FUNC(00042E30) { decomp::exact::Heap_FreeIn_00042E30(ctx); }
DECOMP_FUNC(00044370) { decomp::exact::FixedStr_Copy(ctx); }
DECOMP_FUNC(00044770) { decomp::exact::SmallHeap_Init(ctx); }
DECOMP_FUNC(00044850) { decomp::exact::SmallHeap_Alloc(ctx); }
DECOMP_FUNC(00044910) { decomp::exact::SmallHeap_Free(ctx); }
DECOMP_FUNC(00044960) { decomp::exact::SmallHeap_Owns(ctx); }
DECOMP_FUNC(000A7570) { decomp::exact::FastAcos(ctx); }
DECOMP_FUNC(000A7670) { decomp::exact::apsColor_PackScaled(ctx); }
DECOMP_FUNC(000AFF30) { decomp::exact::RayPlaneIntersectFrac(ctx); }
DECOMP_FUNC(000B9080) { decomp::exact::Mat34_FromRotationVector(ctx); }
DECOMP_FUNC(000B9180) { decomp::exact::Mat34_RotationBetweenVectors(ctx); }
DECOMP_FUNC(00129830) { decomp::exact::ScrField_IsIntSet(ctx); }
DECOMP_FUNC(00129BC0) { decomp::exact::ScrField_InitFloat(ctx); }
DECOMP_FUNC(00129C10) { decomp::exact::ScrField_IsFloatSet(ctx); }
DECOMP_FUNC(00129CF0) { decomp::exact::ScrField_IsFloatSet_00129CF0(ctx); }
DECOMP_FUNC(00129ED0) { decomp::exact::ScrField_InitFloat_00129ED0(ctx); }
DECOMP_FUNC(00129F20) { decomp::exact::ScrField_IsFloatSet_00129F20(ctx); }
DECOMP_FUNC(0012A9E0) { decomp::exact::ScrField_InitFloat_0012A9E0(ctx); }
DECOMP_FUNC(0012AA30) { decomp::exact::ScrField_IsFloatSet_0012AA30(ctx); }
DECOMP_FUNC(0012AD00) { decomp::exact::ScrField_InitZero(ctx); }
DECOMP_FUNC(0012B400) { decomp::exact::ScrField_InitFloat_0012B400(ctx); }
DECOMP_FUNC(00202990) { decomp::exact::StringMap_LookupInto(ctx); }
