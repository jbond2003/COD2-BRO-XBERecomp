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

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// FxParamBlock_SetSlot (0009C350)
// a parameter block's (ecx) slot (its array +0xc) set; eax the array, ecx the value, edx the index
void FxParamBlock_SetSlot(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 0009C350 mov eax, [ecx+0x0C]
    c.ecx = R32(c.esp + 0x8u);  // 0009C353 mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 0009C357 mov edx, [esp+0x04]
    W32(c.eax + c.edx * 4, c.ecx);  // 0009C35B mov [eax+edx*4], ecx
    return Ret(c, 0x8);  // 0009C35E ret 0x08
}

// FxAction_Init (0009C520)
// an action (ecx, table 0x7c6220) set up: its two lists (+4, +0xc) filled (0x9c5a0) with `a` and `b` zeros (a local
// float 0, the slot of `a` cleared in between), +0x14 and +0x18 from `c` and `d`, and the first list's first two
// values 0x83ef2c and 0x7c5000; eax the action
void FxAction_Init(X86Context& c) {
    Push(c, c.ecx);  // 0009C520 push ecx
    c.xmm[0] = X86Xmm{};  // 0009C521 xorps xmm0, xmm0
    Push(c, c.esi);  // 0009C524 push esi
    Push(c, c.edi);  // 0009C525 push edi
    c.esi = c.ecx;  // 0009C526 mov esi, ecx
    c.ecx = R32(c.esp + 0x10u);  // 0009C528 mov ecx, [esp+0x10]
    c.eax = c.esp + 0x8u;  // 0009C52C lea eax, [esp+0x08]
    Push(c, c.eax);  // 0009C530 push eax
    c.edi = c.esi + 0x4u;  // 0009C531 lea edi, [esi+0x04]
    Push(c, c.ecx);  // 0009C534 push ecx
    c.ecx = c.edi;  // 0009C535 mov ecx, edi
    W32(c.esi, 0x7C6220u);  // 0009C537 mov dword ptr [esi], 0x7C6220
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0009C53D movss [esp+0x10], xmm0
    CallAt(c, 0x0009C5A0, 0x0009C548);  // 0009C543 call 0x0009C5A0
    c.eax = R32(c.esp + 0x14u);  // 0009C548 mov eax, [esp+0x14]
    c.edx = c.esp + 0x10u;  // 0009C54C lea edx, [esp+0x10]
    Push(c, c.edx);  // 0009C550 push edx
    Push(c, c.eax);  // 0009C551 push eax
    c.ecx = c.esi + 0xCu;  // 0009C552 lea ecx, [esi+0x0C]
    W32(c.esp + 0x18u, 0x0u);  // 0009C555 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0009C5A0, 0x0009C562);  // 0009C55D call 0x0009C5A0
    c.eax = R32(c.edi);  // 0009C562 mov eax, [edi]
    c.ecx = R32(c.esp + 0x18u);  // 0009C564 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0009C568 mov edx, [esp+0x1C]
    LoadSS(c, 0, R32(0x83EF2Cu));  // 0009C56C movss xmm0, dword ptr [0x0083EF2C]
    W32(c.esi + 0x14u, c.ecx);  // 0009C574 mov [esi+0x14], ecx
    W32(c.esi + 0x18u, c.edx);  // 0009C577 mov [esi+0x18], edx
    W32(c.eax, c.xmm[0].u[0]);  // 0009C57A movss [eax], xmm0
    c.ecx = R32(c.edi);  // 0009C57E mov ecx, [edi]
    LoadSS(c, 0, R32(0x7C5000u));  // 0009C580 movss xmm0, dword ptr [0x007C5000]
    c.edi = Pop(c);  // 0009C588 pop edi
    c.eax = c.esi;  // 0009C589 mov eax, esi
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 0009C58B movss [ecx+0x04], xmm0
    c.esi = Pop(c);  // 0009C590 pop esi
    c.ecx = Pop(c);  // 0009C591 pop ecx
    return Ret(c, 0x10);  // 0009C592 ret 0x10
}

// FxPtrArray_InitFill (0009C5A0)
// a pointer array (ecx: data +0, capacity and count words +4, +6) made with `count` copies of a value: the data from
// the allocator (its table +4, the allocator's flag 0x909948 off around it); both words 0 when out of memory; eax
// the array
void FxPtrArray_InitFill(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0009C5A0 push ebx
    c.ebx = R32(0x909948u);  // 0009C5A1 mov ebx, [0x00909948]
    Push(c, c.esi);  // 0009C5A7 push esi
    Push(c, c.edi);  // 0009C5A8 push edi
    c.edi = R32(c.esp + 0x10u);  // 0009C5A9 mov edi, [esp+0x10]
    c.esi = c.ecx;  // 0009C5AD mov esi, ecx
    c.ecx = R32(0x8BB760u);  // 0009C5AF mov ecx, [0x008BB760]
    Push(c, 0x4u);  // 0009C5B5 push 0x04
    c.edx = c.edi * 4;  // 0009C5B7 lea edx, [edi*4]
    W32(0x909948u, 0x0u);  // 0009C5BE mov dword ptr [0x00909948], 0x00
    c.eax = R32(c.ecx);  // 0009C5C8 mov eax, [ecx]
    Push(c, c.edx);  // 0009C5CA push edx
    CallAt(c, R32(c.eax + 0x4u), 0x0009C5CE);  // 0009C5CB call [eax+0x04]
    ua = c.eax;
    W32(0x909948u, c.ebx);  // 0009C5D0 mov [0x00909948], ebx
    W32(c.esi, c.eax);  // 0009C5D6 mov [esi], eax
    if (ua == 0) goto loc_0009C608;  // 0009C5D8 jz 0x0009C608
    c.eax = 0u;  // 0009C5DA xor eax, eax
    ua = (c.edi & 0xFFFF);
    W16(c.esi + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 0009C5DF mov word ptr [esi+0x06], di
    W16(c.esi + 0x4u, uint16_t((c.edi & 0xFFFF)));  // 0009C5E3 mov word ptr [esi+0x04], di
    if (int16_t(ua) <= 0) goto loc_0009C614;  // 0009C5E7 jle 0x0009C614
    c.ecx = R32(c.esp + 0x14u);  // 0009C5E9 mov ecx, [esp+0x14]
    // 0009C5ED lea ecx, [ecx] (filler)
loc_0009C5F0:
    c.edx = R32(c.esi);  // 0009C5F0 mov edx, [esi]
    c.edi = R32(c.ecx);  // 0009C5F2 mov edi, [ecx]
    W32(c.edx + c.eax * 4, c.edi);  // 0009C5F4 mov [edx+eax*4], edi
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 0009C5F7 movsx edx, word ptr [esi+0x06]
    c.eax = c.eax + 1u;  // 0009C5FB inc eax
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_0009C5F0;  // 0009C5FE jl 0x0009C5F0
    c.edi = Pop(c);  // 0009C600 pop edi
    c.eax = c.esi;  // 0009C601 mov eax, esi
    c.esi = Pop(c);  // 0009C603 pop esi
    c.ebx = Pop(c);  // 0009C604 pop ebx
    return Ret(c, 0x8);  // 0009C605 ret 0x08
loc_0009C608:
    W16(c.esi + 0x6u, uint16_t(0x0u));  // 0009C608 mov word ptr [esi+0x06], 0x00
    W16(c.esi + 0x4u, uint16_t(0x0u));  // 0009C60E mov word ptr [esi+0x04], 0x00
loc_0009C614:
    c.edi = Pop(c);  // 0009C614 pop edi
    c.eax = c.esi;  // 0009C615 mov eax, esi
    c.esi = Pop(c);  // 0009C617 pop esi
    c.ebx = Pop(c);  // 0009C618 pop ebx
    return Ret(c, 0x8);  // 0009C619 ret 0x08
}

// FxActionList_CollectFormat (0009C9B0)
// an action list's (ecx: actions +0, count word +6) vertex formats (each action's +0x18) added to `format`
// (0xa0860); eax what the last add leaves, or the count
void FxActionList_CollectFormat(X86Context& c) {
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009C9B0 movsx eax, word ptr [ecx+0x06]
    Push(c, c.esi);  // 0009C9B4 push esi
    c.esi = R32(c.ecx);  // 0009C9B5 mov esi, [ecx]
    Push(c, c.edi);  // 0009C9B7 push edi
    c.edi = c.esi + c.eax * 4;  // 0009C9B8 lea edi, [esi+eax*4]
    if (c.esi == c.edi) goto loc_0009C9D9;  // 0009C9BD jz 0x0009C9D9
    Push(c, c.ebx);  // 0009C9BF push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0009C9C0 mov ebx, [esp+0x10]
loc_0009C9C4:
    c.ecx = R32(c.esi);  // 0009C9C4 mov ecx, [esi]
    c.edx = R32(c.ecx + 0x18u);  // 0009C9C6 mov edx, [ecx+0x18]
    Push(c, c.edx);  // 0009C9C9 push edx
    c.ecx = c.ebx;  // 0009C9CA mov ecx, ebx
    CallAt(c, 0x000A0860, 0x0009C9D1);  // 0009C9CC call 0x000A0860
    c.esi = c.esi + 0x4u;  // 0009C9D1 add esi, 0x04
    if (c.esi != c.edi) goto loc_0009C9C4;  // 0009C9D6 jnz 0x0009C9C4
    c.ebx = Pop(c);  // 0009C9D8 pop ebx
loc_0009C9D9:
    c.edi = Pop(c);  // 0009C9D9 pop edi
    c.esi = Pop(c);  // 0009C9DA pop esi
    return Ret(c, 0x4);  // 0009C9DB ret 0x04
}

// FxElementList_Init (0009CA70)
// an element list (ecx) emptied: data, capacity and count words, and +8; eax the list, ecx 0
void FxElementList_Init(X86Context& c) {
    c.eax = c.ecx;  // 0009CA70 mov eax, ecx
    c.ecx = 0u;  // 0009CA72 xor ecx, ecx
    W32(c.eax, c.ecx);  // 0009CA74 mov [eax], ecx
    W16(c.eax + 0x4u, uint16_t((c.ecx & 0xFFFF)));  // 0009CA76 mov word ptr [eax+0x04], cx
    W16(c.eax + 0x6u, uint16_t((c.ecx & 0xFFFF)));  // 0009CA7A mov word ptr [eax+0x06], cx
    W32(c.eax + 0x8u, c.ecx);  // 0009CA7E mov [eax+0x08], ecx
    return Ret(c);  // 0009CA81 ret
}

// FxOp_SetInstances (0009CC50)
// an op's (ecx) instance data (+0x70, +0x74, +0x78) set from three values, or all cleared when any is 0
void FxOp_SetInstances(X86Context& c) {
    Push(c, c.esi);  // 0009CC50 push esi
    c.esi = R32(c.esp + 0x8u);  // 0009CC51 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_0009CC76;  // 0009CC57 jz 0x0009CC76
    c.edx = R32(c.esp + 0xCu);  // 0009CC59 mov edx, [esp+0x0C]
    if (c.edx == 0) goto loc_0009CC76;  // 0009CC5F jz 0x0009CC76
    c.eax = R32(c.esp + 0x10u);  // 0009CC61 mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_0009CC76;  // 0009CC67 jz 0x0009CC76
    W32(c.ecx + 0x74u, c.esi);  // 0009CC69 mov [ecx+0x74], esi
    W32(c.ecx + 0x70u, c.edx);  // 0009CC6C mov [ecx+0x70], edx
    W32(c.ecx + 0x78u, c.eax);  // 0009CC6F mov [ecx+0x78], eax
    c.esi = Pop(c);  // 0009CC72 pop esi
    return Ret(c, 0xC);  // 0009CC73 ret 0x0C
loc_0009CC76:
    W32(c.ecx + 0x74u, 0x0u);  // 0009CC76 mov dword ptr [ecx+0x74], 0x00
    W32(c.ecx + 0x70u, 0x0u);  // 0009CC7D mov dword ptr [ecx+0x70], 0x00
    W32(c.ecx + 0x78u, 0x0u);  // 0009CC84 mov dword ptr [ecx+0x78], 0x00
    c.esi = Pop(c);  // 0009CC8B pop esi
    return Ret(c, 0xC);  // 0009CC8C ret 0x0C
}

// FxOp_InitShaders (0009CCA0)
// an op kind's shaders made: the vertex shader (0x761f0 into `vertex`, from the declaration `decl` and the program
// at `vertex_src`) and the pixel shader (0x76210 into `pixel`, from the program at `pixel_src`); the first call's
// arguments stay on the stack under the second's
void FxOp_InitShaders(X86Context& c) {
    c.eax = R32(0x8BBEB4u);  // 0009CCA0 mov eax, [0x008BBEB4]
    Push(c, c.eax);  // 0009CCA5 push eax
    Push(c, 0x8BBC90u);  // 0009CCA6 push 0x8BBC90
    Push(c, 0x909F7Cu);  // 0009CCAB push 0x909F7C
    CallAt(c, 0x000761F0, 0x0009CCB5);  // 0009CCB0 call 0x000761F0
    c.ecx = R32(0x8BBFA8u);  // 0009CCB5 mov ecx, [0x008BBFA8]
    Push(c, c.ecx);  // 0009CCBB push ecx
    Push(c, 0x909F84u);  // 0009CCBC push 0x909F84
    CallAt(c, 0x00076210, 0x0009CCC6);  // 0009CCC1 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0009CCC6 add esp, 0x14
    return Ret(c);  // 0009CCC9 ret
}

// FxOp31_Init (0009CCD0)
// the 0x31 op (ecx, table 0x7c6724) set up from a source's two words (+0 to +0x10, +4 to +0xc); eax the op, ecx and
// edx the words
void FxOp31_Init(X86Context& c) {
    c.eax = c.ecx;  // 0009CCD0 mov eax, ecx
    c.ecx = 0u;  // 0009CCD2 xor ecx, ecx
    W32(c.eax + 0x4u, c.ecx);  // 0009CCD4 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 0009CCD7 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x4u);  // 0009CCDA mov ecx, [esp+0x04]
    W32(c.eax, 0x7C6724u);  // 0009CCDE mov dword ptr [eax], 0x7C6724
    c.edx = R32(c.ecx + 0x4u);  // 0009CCE4 mov edx, [ecx+0x04]
    W32(c.eax + 0xCu, c.edx);  // 0009CCE7 mov [eax+0x0C], edx
    c.ecx = R32(c.ecx);  // 0009CCEA mov ecx, [ecx]
    W32(c.eax + 0x10u, c.ecx);  // 0009CCEC mov [eax+0x10], ecx
    W32(c.eax + 0x4u, 0x31u);  // 0009CCEF mov dword ptr [eax+0x04], 0x31
    return Ret(c, 0x4);  // 0009CCF6 ret 0x04
}

// FxOp31_AddToList (0009CD30)
// the op in ecx; six arguments, the fourth the sphere, on the stack (ret 0x18)
void FxOp31_AddToList(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0009CD30 push ebp
    c.ebp = c.esp;  // 0009CD31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009CD33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0009CD36 sub esp, 0x14
    Push(c, c.ebx);  // 0009CD39 push ebx
    Push(c, c.esi);  // 0009CD3A push esi
    Push(c, c.edi);  // 0009CD3B push edi
    c.edi = c.ecx;  // 0009CD3C mov edi, ecx
    c.eax = R32(c.edi + 0xCu);  // 0009CD3E mov eax, [edi+0x0C]
    ua = c.eax;
    W32(c.esp + 0xCu, c.edi);  // 0009CD43 mov [esp+0x0C], edi
    if (ua == 0) goto loc_0009CE00;  // 0009CD47 jz 0x0009CE00
    c.esi = R32(c.ebp + 0x14u);  // 0009CD4D mov esi, [ebp+0x14]
    c.eax = c.esi;  // 0009CD50 mov eax, esi
    c.ecx = R32(c.eax);  // 0009CD52 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009CD54 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009CD57 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009CD5B mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0009CD5E mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0009CD62 mov edx, [eax+0x0C]
    c.eax = R32(c.esi + 0xCu);  // 0009CD65 mov eax, [esi+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0009CD68 mov [esp+0x18], ecx
    Push(c, c.eax);  // 0009CD6C push eax
    c.ecx = c.esp + 0x14u;  // 0009CD6D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0009CD71 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0009CD72 mov [esp+0x24], edx
    CallAt(c, 0x00029200, 0x0009CD7B);  // 0009CD76 call 0x00029200
    c.esp = c.esp + 0x8u;  // 0009CD7B add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0009CD80 jnz 0x0009CD8D
        c.eax = 0u;  // 0009CD82 xor eax, eax
        c.edi = Pop(c);  // 0009CD84 pop edi
        c.esi = Pop(c);  // 0009CD85 pop esi
        c.ebx = Pop(c);  // 0009CD86 pop ebx
        c.esp = c.ebp;  // 0009CD87 mov esp, ebp
        c.ebp = Pop(c);  // 0009CD89 pop ebp
        return Ret(c, 0x18);  // 0009CD8A ret 0x18
    }
    c.ebx = R32(0x9025A8u);  // 0009CD8D mov ebx, [0x009025A8]
    c.ebx = c.ebx + 0xFu;  // 0009CD93 add ebx, 0x0F
    c.ebx = c.ebx & 0xFFFFFFF0u;  // 0009CD96 and ebx, 0xFFFFFFF0
    ua = c.ebx;
    c.edx = c.ebx + 0x90u;  // 0009CD99 lea edx, [ebx+0x90]
    W32(0x9025A8u, c.edx);  // 0009CD9F mov [0x009025A8], edx
    if (ua == 0) goto loc_0009CE00;  // 0009CDA5 jz 0x0009CE00
    c.eax = R32(c.ebp + 0x10u);  // 0009CDA7 mov eax, [ebp+0x10]
    c.edx = R32(c.ebp + 0x8u);  // 0009CDAA mov edx, [ebp+0x08]
    W32(c.ebx + 0x7Cu, 0x0u);  // 0009CDAD mov dword ptr [ebx+0x7C], 0x00
    W32(c.ebx, 0x7C6740u);  // 0009CDB4 mov dword ptr [ebx], 0x7C6740
    W32(c.ebx + 0x80u, c.edi);  // 0009CDBA mov [ebx+0x80], edi
    c.ecx = R32(c.eax + 0x4u);  // 0009CDC0 mov ecx, [eax+0x04]
    c.eax = R32(c.ebp + 0xCu);  // 0009CDC3 mov eax, [ebp+0x0C]
    Push(c, c.ecx);  // 0009CDC6 push ecx
    Push(c, c.edx);  // 0009CDC7 push edx
    Push(c, c.eax);  // 0009CDC8 push eax
    c.ecx = c.ebx;  // 0009CDC9 mov ecx, ebx
    CallAt(c, 0x0009CC50, 0x0009CDD0);  // 0009CDCB call 0x0009CC50
    c.edx = R32(c.esi);  // 0009CDD0 mov edx, [esi]
    c.ecx = c.ebx + 0x50u;  // 0009CDD2 lea ecx, [ebx+0x50]
    W32(c.ecx, c.edx);  // 0009CDD5 mov [ecx], edx
    c.eax = R32(c.esi + 0x4u);  // 0009CDD7 mov eax, [esi+0x04]
    W32(c.ecx + 0x4u, c.eax);  // 0009CDDA mov [ecx+0x04], eax
    c.edx = R32(c.esi + 0x8u);  // 0009CDDD mov edx, [esi+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0009CDE0 mov [ecx+0x08], edx
    c.eax = R32(c.esi + 0xCu);  // 0009CDE3 mov eax, [esi+0x0C]
    c.esi = R32(c.ebp + 0x18u);  // 0009CDE6 mov esi, [ebp+0x18]
    ua = c.esi;
    W32(c.ecx + 0xCu, c.eax);  // 0009CDEB mov [ecx+0x0C], eax
    if (ua == 0) goto loc_0009CE0E;  // 0009CDEE jz 0x0009CE0E
    c.edi = c.ebx + 0x10u;  // 0009CDF0 lea edi, [ebx+0x10]
    c.ecx = 0x10u;  // 0009CDF3 mov ecx, 0x10
    x86_rep_movs(c, kernel::g_base, 4);  // 0009CDF8 rep movsd
    c.edi = R32(c.esp + 0xCu);  // 0009CDFA mov edi, [esp+0x0C]
    goto loc_0009CE1A;  // 0009CDFE jmp 0x0009CE1A
loc_0009CE00:
    c.eax = 0x2u;  // 0009CE00 mov eax, 0x02
    c.edi = Pop(c);  // 0009CE05 pop edi
    c.esi = Pop(c);  // 0009CE06 pop esi
    c.ebx = Pop(c);  // 0009CE07 pop ebx
    c.esp = c.ebp;  // 0009CE08 mov esp, ebp
    c.ebp = Pop(c);  // 0009CE0A pop ebp
    return Ret(c, 0x18);  // 0009CE0B ret 0x18
loc_0009CE0E:
    c.ecx = c.ebx + 0x10u;  // 0009CE0E lea ecx, [ebx+0x10]
    Push(c, c.ecx);  // 0009CE11 push ecx
    CallAt(c, 0x0001C140, 0x0009CE17);  // 0009CE12 call 0x0001C140
    c.esp = c.esp + 0x4u;  // 0009CE17 add esp, 0x04
loc_0009CE1A:
    c.eax = R32(c.ebp + 0x1Cu);  // 0009CE1A mov eax, [ebp+0x1C]
    if (c.eax == 0) c.eax = R32(0x902E40u);  // 0009CE1F cmovz eax, [0x00902E40]
    W32(c.ebx + 0x84u, c.eax);  // 0009CE26 mov [ebx+0x84], eax
    c.eax = R32(c.edi + 0x4u);  // 0009CE2C mov eax, [edi+0x04]
    c.esi = 0u;  // 0009CE2F xor esi, esi
    if ((((c.eax >> 8) & 0xFF) & 0x8u) != 0) {  // 0009CE34 jz 0x0009CE3D
        c.esi = 0x2u;  // 0009CE36 mov esi, 0x02
        goto loc_0009CE4D;  // 0009CE3B jmp 0x0009CE4D
    }
    c.edx = R32(c.edi);  // 0009CE3D mov edx, [edi]
    c.ecx = c.edi;  // 0009CE3F mov ecx, edi
    CallAt(c, R32(c.edx + 0x10u), 0x0009CE44);  // 0009CE41 call [edx+0x10]
    if (c.eax == 0) goto loc_0009CE4D;  // 0009CE46 jz 0x0009CE4D
    c.esi = 0x1u;  // 0009CE48 mov esi, 0x01
loc_0009CE4D:
    c.ecx = c.ebx;  // 0009CE4D mov ecx, ebx
    CallAt(c, 0x0009CF00, 0x0009CE54);  // 0009CE4F call 0x0009CF00
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 0009CE54 fst [esp+0x0C]
    c.eax = R32(c.ebp + 0x14u);  // 0009CE58 mov eax, [ebp+0x14]
    { uint32_t ea = (uint32_t)(c.eax + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0009CE5B fadd [eax+0x0C]
    c.ecx = R32(0x90259Cu);  // 0009CE5E mov ecx, [0x0090259C]
    x87_push(c, double(F(c.ecx + 0x388u)));  // 0009CE64 fld [ecx+0x388]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0009CE6A fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0009CE6C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0009CE6E fstp st0
    if (da > db) {  // 0009CE70 jbe 0x0009CE75
        c.esi = c.esi | 0x8u;  // 0009CE72 or esi, 0x08
    }
    c.edx = R32(c.ebx + 0x7Cu);  // 0009CE75 mov edx, [ebx+0x7C]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0009CE78 movss xmm0, dword ptr [esp+0x0C]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 0009CE7E movss [ebx+0x08], xmm0
    c.edx = c.edx | c.esi;  // 0009CE83 or edx, esi
    W32(c.ebx + 0x7Cu, c.edx);  // 0009CE85 mov [ebx+0x7C], edx
    c.edx = R32(0x90259Cu);  // 0009CE88 mov edx, [0x0090259C]
    c.eax = R32(c.edx + 0x308u);  // 0009CE8E mov eax, [edx+0x308]
    W32(c.ebx + 0x4u, c.eax);  // 0009CE94 mov [ebx+0x04], eax
    c.ecx = R32(0x90259Cu);  // 0009CE97 mov ecx, [0x0090259C]
    W32(c.ecx + 0x308u, c.ebx);  // 0009CE9D mov [ecx+0x308], ebx
    c.eax = R32(0x90259Cu);  // 0009CEA3 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x310u);  // 0009CEA8 mov ecx, [eax+0x310]
    c.edi = Pop(c);  // 0009CEAE pop edi
    c.ecx = c.ecx + 1u;  // 0009CEAF inc ecx
    c.esi = Pop(c);  // 0009CEB0 pop esi
    W32(c.eax + 0x310u, c.ecx);  // 0009CEB1 mov [eax+0x310], ecx
    c.eax = 0x1u;  // 0009CEB7 mov eax, 0x01
    c.ebx = Pop(c);  // 0009CEBC pop ebx
    c.esp = c.ebp;  // 0009CEBD mov esp, ebp
    c.ebp = Pop(c);  // 0009CEBF pop ebp
    return Ret(c, 0x18);  // 0009CEC0 ret 0x18
}

// FxSimpleShader_GetName (0009CED0)
// the simple shader's name: the string `out` given the text at 0x7c6718 (0x11060); eax `out`
void FxSimpleShader_GetName(X86Context& c) {
    Push(c, c.esi);  // 0009CED0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0009CED1 mov esi, [esp+0x08]
    Push(c, 0x7C6718u);  // 0009CED5 push 0x7C6718
    c.ecx = c.esi;  // 0009CEDA mov ecx, esi
    CallAt(c, 0x00011060, 0x0009CEE1);  // 0009CEDC call 0x00011060
    c.eax = c.esi;  // 0009CEE1 mov eax, esi
    c.esi = Pop(c);  // 0009CEE3 pop esi
    return Ret(c, 0x4);  // 0009CEE4 ret 0x04
}

// FxEffect_ViewDepth (0009CF00)
// an effect's (ecx) view depth, on the x87 stack: its position (+0x50) through the view matrix (0x90259c, rows
// +0x150 to +0x180, through 16-byte aligned locals), the third lane; eax the view's +0x180, ecx and edx its +0x188
// and +0x18c, xmm0 to xmm3 as the code leaves them
void FxEffect_ViewDepth(X86Context& c) {
    Push(c, c.ebp);  // 0009CF00 push ebp
    c.ebp = c.esp;  // 0009CF01 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009CF03 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x50u;  // 0009CF06 sub esp, 0x50
    c.ecx = c.ecx + 0x50u;  // 0009CF09 add ecx, 0x50
    c.eax = R32(c.ecx);  // 0009CF0C mov eax, [ecx]
    c.edx = R32(c.ecx + 0x4u);  // 0009CF0E mov edx, [ecx+0x04]
    W32(c.esp + 0x4u, c.edx);  // 0009CF11 mov [esp+0x04], edx
    W32(c.esp, c.eax);  // 0009CF15 mov [esp], eax
    c.eax = R32(c.ecx + 0x8u);  // 0009CF18 mov eax, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009CF1B mov ecx, [ecx+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0009CF1E mov [esp+0x0C], ecx
    W32(c.esp + 0x8u, c.eax);  // 0009CF22 mov [esp+0x08], eax
    c.eax = R32(0x90259Cu);  // 0009CF26 mov eax, [0x0090259C]
    c.eax = c.eax + 0x150u;  // 0009CF2B add eax, 0x150
    c.edx = c.eax;  // 0009CF30 mov edx, eax
    c.ecx = R32(c.edx);  // 0009CF32 mov ecx, [edx]
    W32(c.esp + 0x10u, c.ecx);  // 0009CF34 mov [esp+0x10], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009CF38 mov ecx, [edx+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0009CF3B mov [esp+0x14], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009CF3F mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009CF42 mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0009CF45 mov [esp+0x18], ecx
    c.xmm[0] = M128(c.esp);  // 0009CF49 movaps xmm0, [esp]
    W32(c.esp + 0x1Cu, c.edx);  // 0009CF4D mov [esp+0x1C], edx
    c.ecx = c.eax + 0x10u;  // 0009CF51 lea ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 0009CF54 mov edx, [ecx]
    W32(c.esp + 0x30u, c.edx);  // 0009CF56 mov [esp+0x30], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009CF5A mov edx, [ecx+0x04]
    c.xmm[2] = M128(c.esp + 0x10u);  // 0009CF5D movaps xmm2, [esp+0x10]
    W32(c.esp + 0x34u, c.edx);  // 0009CF62 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x8u);  // 0009CF66 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0009CF69 mov ecx, [ecx+0x0C]
    W32(c.esp + 0x38u, c.edx);  // 0009CF6C mov [esp+0x38], edx
    c.edx = c.eax + 0x20u;  // 0009CF70 lea edx, [eax+0x20]
    W32(c.esp + 0x3Cu, c.ecx);  // 0009CF73 mov [esp+0x3C], ecx
    c.ecx = R32(c.edx);  // 0009CF77 mov ecx, [edx]
    c.xmm[3] = M128(c.esp + 0x30u);  // 0009CF79 movaps xmm3, [esp+0x30]
    W32(c.esp + 0x40u, c.ecx);  // 0009CF7E mov [esp+0x40], ecx
    c.ecx = R32(c.edx + 0x4u);  // 0009CF82 mov ecx, [edx+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 0009CF85 mov [esp+0x44], ecx
    c.ecx = R32(c.edx + 0x8u);  // 0009CF89 mov ecx, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 0009CF8C mov edx, [edx+0x0C]
    W32(c.esp + 0x48u, c.ecx);  // 0009CF8F mov [esp+0x48], ecx
    c.eax = c.eax + 0x30u;  // 0009CF93 add eax, 0x30
    c.ecx = R32(c.eax);  // 0009CF96 mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 0009CF98 mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x4u);  // 0009CF9C mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0009CF9F mov [esp+0x20], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009CFA3 mov ecx, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 0009CFA6 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0xCu);  // 0009CFAA mov edx, [eax+0x0C]
    c.xmm[1] = c.xmm[0];  // 0009CFAD movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 0009CFB0 shufps xmm1, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 0009CFB4 mulps xmm2, xmm1
    W32(c.esp + 0x28u, c.ecx);  // 0009CFB7 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.edx);  // 0009CFBB mov [esp+0x2C], edx
    c.xmm[1] = M128(c.esp + 0x20u);  // 0009CFBF movaps xmm1, [esp+0x20]
    AddPs(c.xmm[1], c.xmm[2]);  // 0009CFC4 addps xmm1, xmm2
    c.xmm[2] = c.xmm[0];  // 0009CFC7 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 0009CFCA shufps xmm2, xmm0, 0x55
    MulPs(c.xmm[3], c.xmm[2]);  // 0009CFCE mulps xmm3, xmm2
    c.xmm[2] = c.xmm[0];  // 0009CFD1 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 0009CFD4 shufps xmm2, xmm0, 0xAA
    c.xmm[0] = M128(c.esp + 0x40u);  // 0009CFD8 movaps xmm0, [esp+0x40]
    AddPs(c.xmm[1], c.xmm[3]);  // 0009CFDD addps xmm1, xmm3
    MulPs(c.xmm[0], c.xmm[2]);  // 0009CFE0 mulps xmm0, xmm2
    AddPs(c.xmm[1], c.xmm[0]);  // 0009CFE3 addps xmm1, xmm0
    M128(c.esp + 0x40u) = c.xmm[1];  // 0009CFE6 movaps [esp+0x40], xmm1
    x87_push(c, double(F(c.esp + 0x48u)));  // 0009CFEB fld [esp+0x48]
    c.esp = c.ebp;  // 0009CFEF mov esp, ebp
    c.ebp = Pop(c);  // 0009CFF1 pop ebp
    return Ret(c);  // 0009CFF2 ret
}

// FxLog_Init (0009D040)
// a log (ecx) set up as the current one (0x909908): no lines (+0), its eight lines (0x104 bytes each, 0x820 bytes of
// the allocator, +4) each with code 0 and empty text; eax the log
void FxLog_Init(X86Context& c) {
    Push(c, c.ebx);  // 0009D040 push ebx
    Push(c, c.esi);  // 0009D041 push esi
    c.esi = c.ecx;  // 0009D042 mov esi, ecx
    W32(0x909908u, c.esi);  // 0009D044 mov [0x00909908], esi
    c.ebx = 0u;  // 0009D04A xor ebx, ebx
    W32(c.esi, c.ebx);  // 0009D04C mov [esi], ebx
    c.ecx = R32(0x8BB760u);  // 0009D04E mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009D054 mov eax, [ecx]
    Push(c, 0x4u);  // 0009D056 push 0x04
    Push(c, 0x820u);  // 0009D058 push 0x820
    CallAt(c, R32(c.eax + 0x4u), 0x0009D060);  // 0009D05D call [eax+0x04]
    if (c.eax != c.ebx) {  // 0009D062 jz 0x0009D069
        W32(c.eax, c.ebx);  // 0009D064 mov [eax], ebx
        W8(c.eax + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0009D066 mov byte ptr [eax+0x04], bl
    }
    c.ecx = c.eax + 0x104u;  // 0009D069 lea ecx, [eax+0x104]
    if (c.ecx != c.ebx) {  // 0009D071 jz 0x0009D078
        W32(c.ecx, c.ebx);  // 0009D073 mov [ecx], ebx
        W8(c.ecx + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0009D075 mov byte ptr [ecx+0x04], bl
    }
    c.ecx = c.eax + 0x208u;  // 0009D078 lea ecx, [eax+0x208]
    if (c.ecx != c.ebx) {  // 0009D080 jz 0x0009D087
        W32(c.ecx, c.ebx);  // 0009D082 mov [ecx], ebx
        W8(c.ecx + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0009D084 mov byte ptr [ecx+0x04], bl
    }
    c.ecx = c.eax + 0x30Cu;  // 0009D087 lea ecx, [eax+0x30C]
    if (c.ecx != c.ebx) {  // 0009D08F jz 0x0009D096
        W32(c.ecx, c.ebx);  // 0009D091 mov [ecx], ebx
        W8(c.ecx + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0009D093 mov byte ptr [ecx+0x04], bl
    }
    c.ecx = c.eax + 0x410u;  // 0009D096 lea ecx, [eax+0x410]
    if (c.ecx != c.ebx) {  // 0009D09E jz 0x0009D0A5
        W32(c.ecx, c.ebx);  // 0009D0A0 mov [ecx], ebx
        W8(c.ecx + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0009D0A2 mov byte ptr [ecx+0x04], bl
    }
    c.ecx = c.eax + 0x514u;  // 0009D0A5 lea ecx, [eax+0x514]
    if (c.ecx != c.ebx) {  // 0009D0AD jz 0x0009D0B4
        W32(c.ecx, c.ebx);  // 0009D0AF mov [ecx], ebx
        W8(c.ecx + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0009D0B1 mov byte ptr [ecx+0x04], bl
    }
    c.ecx = c.eax + 0x618u;  // 0009D0B4 lea ecx, [eax+0x618]
    if (c.ecx != c.ebx) {  // 0009D0BC jz 0x0009D0C3
        W32(c.ecx, c.ebx);  // 0009D0BE mov [ecx], ebx
        W8(c.ecx + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0009D0C0 mov byte ptr [ecx+0x04], bl
    }
    c.ecx = c.eax + 0x71Cu;  // 0009D0C3 lea ecx, [eax+0x71C]
    if (c.ecx != c.ebx) {  // 0009D0CB jz 0x0009D0D2
        W32(c.ecx, c.ebx);  // 0009D0CD mov [ecx], ebx
        W8(c.ecx + 0x4u, uint8_t((c.ebx & 0xFF)));  // 0009D0CF mov byte ptr [ecx+0x04], bl
    }
    W32(c.esi + 0x4u, c.eax);  // 0009D0D2 mov [esi+0x04], eax
    c.eax = c.esi;  // 0009D0D5 mov eax, esi
    c.esi = Pop(c);  // 0009D0D7 pop esi
    c.ebx = Pop(c);  // 0009D0D8 pop ebx
    return Ret(c);  // 0009D0D9 ret
}

// FxParticleBuffers_Init (0009D110)
// the particle buffers set up for `quads` quads (0x909f34): two vertex buffers (12-byte objects of the allocator, +0
// cleared, at 0x909f20; 0x66850 with quads*96 bytes and 0x208; their data +0 at 0x909f18), and an index buffer (a
// 4-byte object, 0x909f28) of quads*12 bytes (0x7a3a0) filled from its start (0x7a400 with 0) with 0, 1, 2, 2, 1, 3
// for each quad, +4 a quad. ecx the index buffer, eax past the last index
void FxParticleBuffers_Init(X86Context& c) {
    Push(c, c.ebx);  // 0009D110 push ebx
    Push(c, c.esi);  // 0009D111 push esi
    Push(c, c.edi);  // 0009D112 push edi
    c.edi = R32(c.esp + 0x10u);  // 0009D113 mov edi, [esp+0x10]
    c.ebx = c.edi + c.edi * 2;  // 0009D117 lea ebx, [edi+edi*2]
    c.ebx = c.ebx << 5u;  // 0009D11A shl ebx, 0x05
    W32(0x909F34u, c.edi);  // 0009D11D mov [0x00909F34], edi
    c.esi = 0u;  // 0009D123 xor esi, esi
loc_0009D125:
    c.ecx = R32(0x8BB760u);  // 0009D125 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009D12B mov eax, [ecx]
    Push(c, 0x4u);  // 0009D12D push 0x04
    Push(c, 0xCu);  // 0009D12F push 0x0C
    CallAt(c, R32(c.eax + 0x4u), 0x0009D134);  // 0009D131 call [eax+0x04]
    if (c.eax != 0) {  // 0009D136 jz 0x0009D142
        W32(c.eax, 0x0u);  // 0009D138 mov dword ptr [eax], 0x00
        c.ecx = c.eax;  // 0009D13E mov ecx, eax
        goto loc_0009D144;  // 0009D140 jmp 0x0009D144
    }
    c.ecx = 0u;  // 0009D142 xor ecx, ecx
loc_0009D144:
    Push(c, 0x208u);  // 0009D144 push 0x208
    Push(c, c.ebx);  // 0009D149 push ebx
    W32(c.esi + 0x909F20u, c.ecx);  // 0009D14A mov [esi+0x909F20], ecx
    CallAt(c, 0x00066850, 0x0009D155);  // 0009D150 call 0x00066850
    c.ecx = R32(c.esi + 0x909F20u);  // 0009D155 mov ecx, [esi+0x909F20]
    c.edx = R32(c.ecx);  // 0009D15B mov edx, [ecx]
    W32(c.esi + 0x909F18u, c.edx);  // 0009D15D mov [esi+0x909F18], edx
    c.esi = c.esi + 0x4u;  // 0009D163 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x8u)) goto loc_0009D125;  // 0009D169 jl 0x0009D125
    c.ecx = R32(0x8BB760u);  // 0009D16B mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009D171 mov eax, [ecx]
    Push(c, 0x4u);  // 0009D173 push 0x04
    Push(c, 0x4u);  // 0009D175 push 0x04
    CallAt(c, R32(c.eax + 0x4u), 0x0009D17A);  // 0009D177 call [eax+0x04]
    if (c.eax != 0) {  // 0009D17C jz 0x0009D186
        W32(c.eax, 0x0u);  // 0009D17E mov dword ptr [eax], 0x00
        goto loc_0009D188;  // 0009D184 jmp 0x0009D188
    }
    c.eax = 0u;  // 0009D186 xor eax, eax
loc_0009D188:
    c.esi = c.edi + c.edi * 2;  // 0009D188 lea esi, [edi+edi*2]
    c.esi = c.esi << 2u;  // 0009D18B shl esi, 0x02
    Push(c, c.esi);  // 0009D18E push esi
    c.ecx = c.eax;  // 0009D18F mov ecx, eax
    W32(0x909F28u, c.eax);  // 0009D191 mov [0x00909F28], eax
    CallAt(c, 0x0007A3A0, 0x0009D19B);  // 0009D196 call 0x0007A3A0
    c.ecx = R32(0x909F28u);  // 0009D19B mov ecx, [0x00909F28]
    Push(c, c.esi);  // 0009D1A1 push esi
    Push(c, 0x0u);  // 0009D1A2 push 0x00
    CallAt(c, 0x0007A400, 0x0009D1A9);  // 0009D1A4 call 0x0007A400
    if (int32_t(c.edi) <= 0) goto loc_0009D1E3;  // 0009D1AB jle 0x0009D1E3
    c.ecx = 0u;  // 0009D1AD xor ecx, ecx
loc_0009D1B0:
    W16(c.eax, uint16_t((c.ecx & 0xFFFF)));  // 0009D1B0 mov word ptr [eax], cx
    c.eax = c.eax + 0x2u;  // 0009D1B3 add eax, 0x02
    c.edx = c.ecx + 0x1u;  // 0009D1B6 lea edx, [ecx+0x01]
    W16(c.eax, uint16_t((c.edx & 0xFFFF)));  // 0009D1B9 mov word ptr [eax], dx
    c.eax = c.eax + 0x2u;  // 0009D1BC add eax, 0x02
    c.esi = c.ecx + 0x2u;  // 0009D1BF lea esi, [ecx+0x02]
    W16(c.eax, uint16_t((c.esi & 0xFFFF)));  // 0009D1C2 mov word ptr [eax], si
    c.eax = c.eax + 0x2u;  // 0009D1C5 add eax, 0x02
    W16(c.eax, uint16_t((c.esi & 0xFFFF)));  // 0009D1C8 mov word ptr [eax], si
    c.eax = c.eax + 0x2u;  // 0009D1CB add eax, 0x02
    W16(c.eax, uint16_t((c.edx & 0xFFFF)));  // 0009D1CE mov word ptr [eax], dx
    c.eax = c.eax + 0x2u;  // 0009D1D1 add eax, 0x02
    c.edx = c.ecx + 0x3u;  // 0009D1D4 lea edx, [ecx+0x03]
    W16(c.eax, uint16_t((c.edx & 0xFFFF)));  // 0009D1D7 mov word ptr [eax], dx
    c.eax = c.eax + 0x2u;  // 0009D1DA add eax, 0x02
    c.ecx = c.ecx + 0x4u;  // 0009D1DD add ecx, 0x04
    c.edi = c.edi - 1u;  // 0009D1E0 dec edi
    if (c.edi != 0) goto loc_0009D1B0;  // 0009D1E1 jnz 0x0009D1B0
loc_0009D1E3:
    c.ecx = R32(0x909F28u);  // 0009D1E3 mov ecx, [0x00909F28]
    c.edi = Pop(c);  // 0009D1E9 pop edi
    c.esi = Pop(c);  // 0009D1EA pop esi
    c.ebx = Pop(c);  // 0009D1EB pop ebx
    return Jump(c, 0x0007A410);  // 0009D1EC jmp 0x0007A410
}

// Func_0009D5A0 (0009D5A0)
void Func_0009D5A0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009D5A0 mov eax, [esp+0x04]
    W32(0x8BB990u, c.eax);  // 0009D5A4 mov [0x008BB990], eax
    return Ret(c);  // 0009D5A9 ret
}

// FxLightSet_SelectObjectLights (0009D840)
// the lights of a light set (cdecl `set`) that touch a sphere (x, y, z, radius) linked into the set's list (+0x20,
// the set itself ending it): the set's ring is walked through the link at index (int8)[0x8bb993]-1; a light of kind
// (+0x28) 1 is always linked, one of kind 0 (its point +0x2c: centre +0, radius +0x24) when its distance squared to
// the sphere's centre (through a 16-byte aligned local) is not above the sum of the radii squared. eax the set,
// xmm0 to xmm4 as the code leaves them
void FxLightSet_SelectObjectLights(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0009D840 push ebp
    c.ebp = c.esp;  // 0009D841 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009D843 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 0009D846 sub esp, 0x18
    c.ecx = R32(c.ebp + 0x8u);  // 0009D849 mov ecx, [ebp+0x08]
    Push(c, c.esi);  // 0009D84C push esi
    c.esi = uint32_t(int32_t(int8_t(uint32_t(R8(0x8BB993u)))));  // 0009D84D movsx esi, byte ptr [0x008BB993]
    W32(c.ecx + 0x20u, c.ecx);  // 0009D854 mov [ecx+0x20], ecx
    c.eax = R32(c.ecx + c.esi * 4 - 0x4u);  // 0009D857 mov eax, [ecx+esi*4-0x04]
    Push(c, c.edi);  // 0009D85B push edi
    c.edi = R32(c.ebp + 0xCu);  // 0009D85C mov edi, [ebp+0x0C]
    LoadSS(c, 0, R32(c.edi));  // 0009D85F movss xmm0, dword ptr [edi]
    c.esi = c.esi - 1u;  // 0009D863 dec esi
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 0009D866 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 0009D86C movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0009D871 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.edi + 0x8u));  // 0009D877 movss xmm0, dword ptr [edi+0x08]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0009D87C movss [esp+0x18], xmm0
    if (ua == ub) goto loc_0009D8EC;  // 0009D882 jz 0x0009D8EC
    c.xmm[2] = M128(c.esp + 0x10u);  // 0009D884 movaps xmm2, [esp+0x10]
    // 0009D889 lea esp, [esp] (filler)
loc_0009D890:
    c.edx = R32(c.eax + 0x28u);  // 0009D890 mov edx, [eax+0x28]
    ua = c.edx; ub = 0x0u;
    c.edx = c.edx - 0x0u;  // 0009D893 sub edx, 0x00
    if (ua != ub) {  // 0009D896 jz 0x0009D89D
        c.edx = c.edx - 1u;  // 0009D898 dec edx
        if (c.edx == 0) goto loc_0009D8DC;  // 0009D899 jz 0x0009D8DC
        goto loc_0009D8E5;  // 0009D89B jmp 0x0009D8E5
    }
    c.edx = R32(c.eax + 0x2Cu);  // 0009D89D mov edx, [eax+0x2C]
    c.xmm[0] = M128(c.edx);  // 0009D8A0 movaps xmm0, [edx]
    LoadSS(c, 1, R32(c.edx + 0x24u));  // 0009D8A3 movss xmm1, dword ptr [edx+0x24]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.edi + 0xCu));  // 0009D8A8 addss xmm1, [edi+0x0C]
    SubPs(c.xmm[0], c.xmm[2]);  // 0009D8AD subps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[0]);  // 0009D8B0 mulps xmm0, xmm0
    c.xmm[3] = c.xmm[0];  // 0009D8B3 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 0009D8B6 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 0009D8B9 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0009D8BD shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0009D8C1 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0009D8C5 addss xmm0, xmm3
    M128(c.esp + 0x10u) = c.xmm[0];  // 0009D8C9 movaps [esp+0x10], xmm0
    c.xmm[0] = c.xmm[1];  // 0009D8CE movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0009D8D1 mulss xmm0, xmm1
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x10u))) goto loc_0009D8E5;  // 0009D8DA jb 0x0009D8E5
loc_0009D8DC:
    c.edx = R32(c.ecx + 0x20u);  // 0009D8DC mov edx, [ecx+0x20]
    W32(c.eax + 0x20u, c.edx);  // 0009D8DF mov [eax+0x20], edx
    W32(c.ecx + 0x20u, c.eax);  // 0009D8E2 mov [ecx+0x20], eax
loc_0009D8E5:
    c.eax = R32(c.eax + c.esi * 4);  // 0009D8E5 mov eax, [eax+esi*4]
    if (c.eax != c.ecx) goto loc_0009D890;  // 0009D8EA jnz 0x0009D890
loc_0009D8EC:
    c.edi = Pop(c);  // 0009D8EC pop edi
    c.esi = Pop(c);  // 0009D8ED pop esi
    c.esp = c.ebp;  // 0009D8EE mov esp, ebp
    c.ebp = Pop(c);  // 0009D8F0 pop ebp
    return Ret(c);  // 0009D8F1 ret
}

// FxCamera_BillboardAxes (0009D900)
// the billboard axes from the view direction (0x90259c +0x260): `forward` that direction, `right` its x and y swapped
// and signed (0x7c6de0) made unit length, scaled by 0x909984, `up` their cross product made unit length (unit
// lengths by rsqrtss and one Newton step, 0x7c6bf0, 0x7c6c30, 0x7c6c40; 0x7c6c70 for a zero length), all through
// 16-byte aligned locals. eax and edx the up axis' fourth and third values, xmm0 to xmm7 as the code leaves them
void FxCamera_BillboardAxes(X86Context& c) {
    Push(c, c.ebp);  // 0009D900 push ebp
    c.ebp = c.esp;  // 0009D901 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009D903 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 0009D906 sub esp, 0x24
    c.eax = R32(0x90259Cu);  // 0009D909 mov eax, [0x0090259C]
    c.xmm[0] = M128(0x7C6DE0u);  // 0009D90E movaps xmm0, [0x007C6DE0]
    c.xmm[6] = X86Xmm{};  // 0009D915 xorps xmm6, xmm6
    c.eax = c.eax + 0x260u;  // 0009D918 add eax, 0x260
    c.ecx = R32(c.eax);  // 0009D91D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009D91F mov edx, [eax+0x04]
    c.xmm[5] = M128(0x7C6C30u);  // 0009D922 movaps xmm5, [0x007C6C30]
    Push(c, c.ebx);  // 0009D929 push ebx
    Push(c, c.esi);  // 0009D92A push esi
    c.esi = R32(c.eax + 0x8u);  // 0009D92B mov esi, [eax+0x08]
    Push(c, c.edi);  // 0009D92E push edi
    c.edi = R32(c.eax + 0xCu);  // 0009D92F mov edi, [eax+0x0C]
    W32(c.esp + 0x10u, c.ecx);  // 0009D932 mov [esp+0x10], ecx
    W32(c.esp + 0x14u, c.edx);  // 0009D936 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.esi);  // 0009D93A mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.edi);  // 0009D93E mov [esp+0x1C], edi
    c.xmm[2] = M128(c.esp + 0x10u);  // 0009D942 movaps xmm2, [esp+0x10]
    c.xmm[1] = c.xmm[2];  // 0009D947 movaps xmm1, xmm2
    ShufPs(c.xmm[1], c.xmm[2], 0xE1u);  // 0009D94A shufps xmm1, xmm2, 0xE1
    MulPs(c.xmm[1], c.xmm[0]);  // 0009D94E mulps xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 0009D951 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 0009D954 mulps xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 0009D957 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 0009D95A movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 0009D95D shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0009D961 shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0009D965 addss xmm0, xmm4
    c.xmm[4] = M128(0x7C6BF0u);  // 0009D969 movaps xmm4, [0x007C6BF0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0009D970 addss xmm0, xmm3
    M128(c.esp + 0x20u) = c.xmm[0];  // 0009D974 movaps [esp+0x20], xmm0
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 0009D979 movss xmm3, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[6].f[0]));  // 0009D982 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0009D986 jnp 0x0009D9CB
        c.xmm[3] = c.xmm[4];  // 0009D988 movaps xmm3, xmm4
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[3].u[i], b = v.u[i]; c.xmm[3].u[i] = ~a & b; } }  // 0009D98B andnps xmm3, xmm0
        M128(c.esp + 0x20u) = c.xmm[3];  // 0009D98E movaps [esp+0x20], xmm3
        { float a = c.xmm[0].f[0], b = c.xmm[3].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 0009D993 rsqrtss xmm0, xmm3
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0009D997 movss [esp+0x20], xmm0
        c.xmm[0] = M128(c.esp + 0x20u);  // 0009D99D movaps xmm0, [esp+0x20]
        c.xmm[7] = c.xmm[0];  // 0009D9A2 movaps xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0009D9A5 mulss xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 0009D9A9 mulss xmm7, xmm3
        c.xmm[3] = c.xmm[5];  // 0009D9AD movaps xmm3, xmm5
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 0009D9B0 subss xmm3, xmm7
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0009D9B4 mulss xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x7C6C40u));  // 0009D9B8 mulss xmm3, [0x007C6C40]
        M128(c.esp + 0x20u) = c.xmm[3];  // 0009D9C0 movaps [esp+0x20], xmm3
        c.eax = c.esp + 0x20u;  // 0009D9C5 lea eax, [esp+0x20]
        goto loc_0009D9D0;  // 0009D9C9 jmp 0x0009D9D0
    }
    c.eax = 0x7C6C70u;  // 0009D9CB mov eax, 0x7C6C70
loc_0009D9D0:
    c.ebx = R32(c.eax);  // 0009D9D0 mov ebx, [eax]
    W32(c.esp + 0x10u, c.ebx);  // 0009D9D2 mov [esp+0x10], ebx
    c.ebx = R32(c.eax + 0x4u);  // 0009D9D6 mov ebx, [eax+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 0009D9D9 mov [esp+0x14], ebx
    c.ebx = R32(c.eax + 0x8u);  // 0009D9DD mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009D9E0 mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 0009D9E3 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.ebx);  // 0009D9E7 mov [esp+0x18], ebx
    c.xmm[0] = M128(c.esp + 0x10u);  // 0009D9EB movaps xmm0, [esp+0x10]
    c.xmm[3] = c.xmm[0];  // 0009D9F0 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 0009D9F3 shufps xmm3, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[3]);  // 0009D9F7 mulps xmm1, xmm3
    c.xmm[3] = c.xmm[2];  // 0009D9FA movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 0009D9FD shufps xmm3, xmm2, 0xC9
    c.xmm[0] = c.xmm[1];  // 0009DA01 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0xC9u);  // 0009DA04 shufps xmm0, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[2]);  // 0009DA08 mulps xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 0009DA0B movaps xmm2, xmm1
    MulPs(c.xmm[2], c.xmm[3]);  // 0009DA0E mulps xmm2, xmm3
    SubPs(c.xmm[2], c.xmm[0]);  // 0009DA11 subps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[2], 0xC9u);  // 0009DA14 shufps xmm2, xmm2, 0xC9
    c.xmm[0] = c.xmm[2];  // 0009DA18 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 0009DA1B mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 0009DA1E movaps xmm3, xmm0
    c.xmm[7] = c.xmm[0];  // 0009DA21 movaps xmm7, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 0009DA24 shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 0009DA28 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0009DA2C addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0009DA30 addss xmm0, xmm3
    M128(c.esp + 0x20u) = c.xmm[0];  // 0009DA34 movaps [esp+0x20], xmm0
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 0009DA39 movss xmm3, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[6].f[0]));  // 0009DA42 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0009DA46 jnp 0x0009DA88
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = ~a & b; } }  // 0009DA48 andnps xmm4, xmm0
        c.xmm[0] = c.xmm[4];  // 0009DA4B movaps xmm0, xmm4
        M128(c.esp + 0x20u) = c.xmm[0];  // 0009DA4E movaps [esp+0x20], xmm0
        { float a = c.xmm[3].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 0009DA53 rsqrtss xmm3, xmm0
        W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0009DA57 movss [esp+0x20], xmm3
        c.xmm[3] = M128(c.esp + 0x20u);  // 0009DA5D movaps xmm3, [esp+0x20]
        c.xmm[4] = c.xmm[3];  // 0009DA62 movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0009DA65 mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0009DA69 mulss xmm4, xmm0
        c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[4].f[0];  // 0009DA6D subss xmm5, xmm4
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 0009DA71 mulss xmm5, xmm3
        c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(0x7C6C40u));  // 0009DA75 mulss xmm5, [0x007C6C40]
        M128(c.esp + 0x20u) = c.xmm[5];  // 0009DA7D movaps [esp+0x20], xmm5
        c.eax = c.esp + 0x20u;  // 0009DA82 lea eax, [esp+0x20]
        goto loc_0009DA8D;  // 0009DA86 jmp 0x0009DA8D
    }
    c.eax = 0x7C6C70u;  // 0009DA88 mov eax, 0x7C6C70
loc_0009DA8D:
    c.ebx = R32(c.eax);  // 0009DA8D mov ebx, [eax]
    W32(c.esp + 0x10u, c.ebx);  // 0009DA8F mov [esp+0x10], ebx
    c.ebx = R32(c.eax + 0x4u);  // 0009DA93 mov ebx, [eax+0x04]
    W32(c.esp + 0x14u, c.ebx);  // 0009DA96 mov [esp+0x14], ebx
    c.ebx = R32(c.eax + 0x8u);  // 0009DA9A mov ebx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0009DA9D mov eax, [eax+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 0009DAA0 mov [esp+0x1C], eax
    c.eax = R32(c.ebp + 0x8u);  // 0009DAA4 mov eax, [ebp+0x08]
    W32(c.esp + 0x18u, c.ebx);  // 0009DAA7 mov [esp+0x18], ebx
    c.xmm[0] = M128(c.esp + 0x10u);  // 0009DAAB movaps xmm0, [esp+0x10]
    c.xmm[3] = c.xmm[0];  // 0009DAB0 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 0009DAB3 shufps xmm3, xmm0, 0x00
    LoadSS(c, 0, R32(0x909984u));  // 0009DAB7 movss xmm0, dword ptr [0x00909984]
    W32(c.eax, c.ecx);  // 0009DABF mov [eax], ecx
    c.ecx = R32(c.ebp + 0xCu);  // 0009DAC1 mov ecx, [ebp+0x0C]
    W32(c.eax + 0x4u, c.edx);  // 0009DAC4 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.esi);  // 0009DAC7 mov [eax+0x08], esi
    W32(c.eax + 0xCu, c.edi);  // 0009DACA mov [eax+0x0C], edi
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0009DACD shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 0009DAD1 mulps xmm1, xmm0
    M128(c.esp + 0x10u) = c.xmm[1];  // 0009DAD4 movaps [esp+0x10], xmm1
    c.edx = R32(c.esp + 0x10u);  // 0009DAD9 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0x14u);  // 0009DADD mov eax, [esp+0x14]
    W32(c.ecx, c.edx);  // 0009DAE1 mov [ecx], edx
    c.edx = R32(c.esp + 0x18u);  // 0009DAE3 mov edx, [esp+0x18]
    W32(c.ecx + 0x4u, c.eax);  // 0009DAE7 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x1Cu);  // 0009DAEA mov eax, [esp+0x1C]
    W32(c.ecx + 0x8u, c.edx);  // 0009DAEE mov [ecx+0x08], edx
    W32(c.ecx + 0xCu, c.eax);  // 0009DAF1 mov [ecx+0x0C], eax
    c.ecx = R32(c.ebp + 0x10u);  // 0009DAF4 mov ecx, [ebp+0x10]
    MulPs(c.xmm[2], c.xmm[3]);  // 0009DAF7 mulps xmm2, xmm3
    M128(c.esp + 0x20u) = c.xmm[2];  // 0009DAFA movaps [esp+0x20], xmm2
    c.edx = R32(c.esp + 0x20u);  // 0009DAFF mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 0009DB03 mov eax, [esp+0x24]
    W32(c.ecx, c.edx);  // 0009DB07 mov [ecx], edx
    c.edx = R32(c.esp + 0x28u);  // 0009DB09 mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 0009DB0D mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x2Cu);  // 0009DB10 mov eax, [esp+0x2C]
    c.edi = Pop(c);  // 0009DB14 pop edi
    W32(c.ecx + 0x8u, c.edx);  // 0009DB15 mov [ecx+0x08], edx
    c.esi = Pop(c);  // 0009DB18 pop esi
    W32(c.ecx + 0xCu, c.eax);  // 0009DB19 mov [ecx+0x0C], eax
    c.ebx = Pop(c);  // 0009DB1C pop ebx
    c.esp = c.ebp;  // 0009DB1D mov esp, ebp
    c.ebp = Pop(c);  // 0009DB1F pop ebp
    return Ret(c);  // 0009DB20 ret
}

// FxShader_SetFadeConstant (0009DB30)
// a fade constant: with s = ((1 - far alpha) - (1 - near alpha)) / (far - near, or 1 when that is 0), the constant
// (s, (1 - near alpha) - s * near, 0, 0)
void FxShader_SetFadeConstant(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0009DB30 push ebp
    c.ebp = c.esp;  // 0009DB31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009DB33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 0009DB36 sub esp, 0x10
    LoadSS(c, 2, R32(c.ebp + 0x10u));  // 0009DB39 movss xmm2, dword ptr [ebp+0x10]
    LoadSS(c, 5, R32(c.ebp + 0xCu));  // 0009DB3E movss xmm5, dword ptr [ebp+0x0C]
    c.xmm[3] = X86Xmm{};  // 0009DB43 xorps xmm3, xmm3
    LoadSS(c, 4, R32(0x83EB20u));  // 0009DB46 movss xmm4, dword ptr [0x0083EB20]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[5].f[0];  // 0009DB4E subss xmm2, xmm5
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[2].f[0]));  // 0009DB55 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.xmm[0] = c.xmm[4];  // 0009DB59 movaps xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0x14u);  // 0009DB5C subss xmm0, [ebp+0x14]
    c.xmm[1] = c.xmm[4];  // 0009DB61 movaps xmm1, xmm4
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebp + 0x18u);  // 0009DB64 subss xmm1, [ebp+0x18]
    if (!EvenParity(ua & ub)) {  // 0009DB69 jp 0x0009DB6E
        c.xmm[2] = c.xmm[4];  // 0009DB6B movaps xmm2, xmm4
    }
    c.ecx = R32(c.ebp + 0x8u);  // 0009DB6E mov ecx, [ebp+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0009DB71 subss xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 0009DB75 divss xmm1, xmm2
    W32(c.esp, c.xmm[1].u[0]);  // 0009DB79 movss [esp], xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0009DB7E mulss xmm1, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0009DB82 subss xmm0, xmm1
    c.ecx = c.ecx + 0x60u;  // 0009DB86 add ecx, 0x60
    c.edx = c.esp;  // 0009DB89 lea edx, [esp]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0009DB8C movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[3].u[0]);  // 0009DB92 movss [esp+0x08], xmm3
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 0009DB98 movss [esp+0x0C], xmm3
    CallAt(c, 0x003E7440, 0x0009DBA3);  // 0009DB9E call 0x003E7440
    c.esp = c.ebp;  // 0009DBA3 mov esp, ebp
    c.ebp = Pop(c);  // 0009DBA5 pop ebp
    return Ret(c);  // 0009DBA6 ret
}

// FxShader_SetDepthRangeConstant (0009DBB0)
// a depth range constant: near and far scaled by 0x83f2a0, s = 1 / (far - near, or 1 when that is 0), the constant
// (s, 0 - s * near, 0, 0)
void FxShader_SetDepthRangeConstant(X86Context& c) {
    Push(c, c.ebp);  // 0009DBB0 push ebp
    c.ebp = c.esp;  // 0009DBB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009DBB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 0009DBB6 sub esp, 0x10
    LoadSS(c, 2, R32(0x83F2A0u));  // 0009DBB9 movss xmm2, dword ptr [0x0083F2A0]
    LoadSS(c, 1, R32(c.ebp + 0xCu));  // 0009DBC1 movss xmm1, dword ptr [ebp+0x0C]
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 0009DBC6 movss xmm0, dword ptr [ebp+0x10]
    LoadSS(c, 3, R32(0x83EB20u));  // 0009DBCB movss xmm3, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0009DBD3 mulss xmm1, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0009DBD7 mulss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 0009DBDB xorps xmm2, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0009DBDE subss xmm0, xmm1
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0009DBE5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0009DBE9 jp 0x0009DBEE
        c.xmm[0] = c.xmm[3];  // 0009DBEB movaps xmm0, xmm3
    }
    c.ecx = R32(c.ebp + 0x8u);  // 0009DBEE mov ecx, [ebp+0x08]
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[0].f[0];  // 0009DBF1 divss xmm3, xmm0
    c.xmm[0] = c.xmm[3];  // 0009DBF5 movaps xmm0, xmm3
    W32(c.esp, c.xmm[0].u[0]);  // 0009DBF8 movss [esp], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0009DBFD mulss xmm0, xmm1
    c.xmm[1] = c.xmm[2];  // 0009DC01 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0009DC04 subss xmm1, xmm0
    c.ecx = c.ecx + 0x60u;  // 0009DC08 add ecx, 0x60
    c.edx = c.esp;  // 0009DC0B lea edx, [esp]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0009DC0E movss [esp+0x04], xmm1
    W32(c.esp + 0x8u, c.xmm[2].u[0]);  // 0009DC14 movss [esp+0x08], xmm2
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 0009DC1A movss [esp+0x0C], xmm2
    CallAt(c, 0x003E7440, 0x0009DC25);  // 0009DC20 call 0x003E7440
    c.esp = c.ebp;  // 0009DC25 mov esp, ebp
    c.ebp = Pop(c);  // 0009DC27 pop ebp
    return Ret(c);  // 0009DC28 ret
}

// FxNode_ComputeObjectLights (0009DC30)
// a node's (`node`) object lights: the light set's (`set`) lights touching the sphere (x, y, z, radius) selected
// (FxLightSet_SelectObjectLights), and for each of the first four in its list (+0x20, ending at the set or 0) a light
// made for the sphere's centre (0x70120, the centre through a 16-byte aligned local) and its direction (0x9e0c0 with
// `axis`) put in `out` with its signs flipped (0x7c6bf0), the light's colour (+0x10, +0x14, +0x18) in the columns of
// `lights` (+0, +0x10, +0x20 at the light's index); the slots left zeroed, and the set's ambient (+0x60) to
// `lights` +0x30. eax the ambient's third value
void FxNode_ComputeObjectLights(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0009DC30 push ebp
    c.ebp = c.esp;  // 0009DC31 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009DC33 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 0009DC36 sub esp, 0x54
    Push(c, c.ebx);  // 0009DC39 push ebx
    Push(c, c.esi);  // 0009DC3A push esi
    c.esi = R32(c.ebp + 0x18u);  // 0009DC3B mov esi, [ebp+0x18]
    Push(c, c.edi);  // 0009DC3E push edi
    c.edi = R32(c.ebp + 0x14u);  // 0009DC3F mov edi, [ebp+0x14]
    Push(c, c.esi);  // 0009DC42 push esi
    Push(c, c.edi);  // 0009DC43 push edi
    CallAt(c, 0x0009D840, 0x0009DC49);  // 0009DC44 call 0x0009D840
    LoadSS(c, 0, R32(c.esi));  // 0009DC49 movss xmm0, dword ptr [esi]
    c.eax = R32(c.edi + 0x20u);  // 0009DC4D mov eax, [edi+0x20]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0009DC50 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0009DC56 movss xmm0, dword ptr [esi+0x04]
    c.esp = c.esp + 0x8u;  // 0009DC5B add esp, 0x08
    c.ebx = 0u;  // 0009DC5E xor ebx, ebx
    ua = c.eax;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0009DC62 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0009DC68 movss xmm0, dword ptr [esi+0x08]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0009DC6D movss [esp+0x28], xmm0
    W32(c.esp + 0x18u, c.eax);  // 0009DC73 mov [esp+0x18], eax
    if (ua == 0) goto loc_0009DCFD;  // 0009DC77 jz 0x0009DCFD
    c.ecx = R32(c.ebp + 0x8u);  // 0009DC7D mov ecx, [ebp+0x08]
    c.edi = R32(c.ebp + 0xCu);  // 0009DC80 mov edi, [ebp+0x0C]
    W32(c.esp + 0x1Cu, c.ecx);  // 0009DC83 mov [esp+0x1C], ecx
    c.edi = c.edi + 0x20u;  // 0009DC87 add edi, 0x20
    goto loc_0009DC90;  // 0009DC8A jmp 0x0009DC90
loc_0009DC8C:
    c.eax = R32(c.esp + 0x18u);  // 0009DC8C mov eax, [esp+0x18]
loc_0009DC90:
    if (c.eax == R32(c.ebp + 0x14u)) goto loc_0009DCFD;  // 0009DC93 jz 0x0009DCFD
    c.edx = c.esp + 0x20u;  // 0009DC95 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0009DC99 push edx
    Push(c, c.eax);  // 0009DC9A push eax
    c.eax = c.esp + 0x48u;  // 0009DC9B lea eax, [esp+0x48]
    Push(c, c.eax);  // 0009DC9F push eax
    CallAt(c, 0x00070120, 0x0009DCA5);  // 0009DCA0 call 0x00070120
    c.ecx = R32(c.ebp + 0x10u);  // 0009DCA5 mov ecx, [ebp+0x10]
    c.esi = c.eax;  // 0009DCA8 mov esi, eax
    Push(c, c.esi);  // 0009DCAA push esi
    Push(c, c.ecx);  // 0009DCAB push ecx
    c.edx = c.esp + 0x44u;  // 0009DCAC lea edx, [esp+0x44]
    Push(c, c.edx);  // 0009DCB0 push edx
    CallAt(c, 0x0009E0C0, 0x0009DCB6);  // 0009DCB1 call 0x0009E0C0
    c.xmm[0] = M128(c.eax);  // 0009DCB6 movaps xmm0, [eax]
    c.xmm[1] = M128(0x7C6BF0u);  // 0009DCB9 movaps xmm1, [0x007C6BF0]
    c.eax = R32(c.esp + 0x34u);  // 0009DCC0 mov eax, [esp+0x34]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = a ^ b; } }  // 0009DCC4 xorps xmm1, xmm0
    M128(c.eax) = c.xmm[1];  // 0009DCC7 movaps [eax], xmm1
    c.ecx = R32(c.esi + 0x10u);  // 0009DCCA mov ecx, [esi+0x10]
    W32(c.edi - 0x20u, c.ecx);  // 0009DCCD mov [edi-0x20], ecx
    c.edx = R32(c.esi + 0x14u);  // 0009DCD0 mov edx, [esi+0x14]
    W32(c.edi - 0x10u, c.edx);  // 0009DCD3 mov [edi-0x10], edx
    c.ecx = R32(c.esi + 0x18u);  // 0009DCD6 mov ecx, [esi+0x18]
    c.esp = c.esp + 0x18u;  // 0009DCD9 add esp, 0x18
    W32(c.edi, c.ecx);  // 0009DCDC mov [edi], ecx
    c.ebx = c.ebx + 1u;  // 0009DCDE inc ebx
    c.eax = c.eax + 0x10u;  // 0009DCDF add eax, 0x10
    c.edi = c.edi + 0x4u;  // 0009DCE2 add edi, 0x04
    ua = c.ebx; ub = 0x4u;
    W32(c.esp + 0x1Cu, c.eax);  // 0009DCE8 mov [esp+0x1C], eax
    if (ua == ub) goto loc_0009DCFD;  // 0009DCEC jz 0x0009DCFD
    c.edx = R32(c.esp + 0x18u);  // 0009DCEE mov edx, [esp+0x18]
    c.eax = R32(c.edx + 0x20u);  // 0009DCF2 mov eax, [edx+0x20]
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 0009DCF7 mov [esp+0x18], eax
    if (ua != 0) goto loc_0009DC8C;  // 0009DCFB jnz 0x0009DC8C
loc_0009DCFD:
    ua = c.ebx; ub = 0x4u;
    c.xmm[0] = X86Xmm{};  // 0009DD00 xorps xmm0, xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0009DD03 movss [esp+0x2C], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0009DD09 movss [esp+0x28], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0009DD0F movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0009DD15 movss [esp+0x20], xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 0009DD1B movaps xmm0, [esp+0x20]
    M128(c.esp + 0x20u) = c.xmm[0];  // 0009DD20 movaps [esp+0x20], xmm0
    if (int32_t(ua) >= int32_t(ub)) goto loc_0009DD85;  // 0009DD25 jnl 0x0009DD85
    c.edi = R32(c.ebp + 0x8u);  // 0009DD27 mov edi, [ebp+0x08]
    c.eax = R32(c.ebp + 0xCu);  // 0009DD2A mov eax, [ebp+0x0C]
    c.esi = R32(c.esp + 0x2Cu);  // 0009DD2D mov esi, [esp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0009DD31 movss xmm0, dword ptr [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0009DD37 movss xmm1, dword ptr [esp+0x24]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 0009DD3D movss xmm2, dword ptr [esp+0x20]
    c.ecx = c.ebx;  // 0009DD43 mov ecx, ebx
    c.ecx = c.ecx << 4u;  // 0009DD45 shl ecx, 0x04
    c.edx = 0x4u;  // 0009DD48 mov edx, 0x04
    c.ecx = c.ecx + c.edi;  // 0009DD4D add ecx, edi
    c.eax = c.eax + c.ebx * 4 + 0x20u;  // 0009DD4F lea eax, [eax+ebx*4+0x20]
    c.edx = c.edx - c.ebx;  // 0009DD53 sub edx, ebx
loc_0009DD55:
    c.ebx = R32(c.esp + 0x20u);  // 0009DD55 mov ebx, [esp+0x20]
    c.edi = c.ecx;  // 0009DD59 mov edi, ecx
    W32(c.edi, c.ebx);  // 0009DD5B mov [edi], ebx
    c.ebx = R32(c.esp + 0x24u);  // 0009DD5D mov ebx, [esp+0x24]
    W32(c.edi + 0x4u, c.ebx);  // 0009DD61 mov [edi+0x04], ebx
    c.ebx = R32(c.esp + 0x28u);  // 0009DD64 mov ebx, [esp+0x28]
    W32(c.edi + 0x8u, c.ebx);  // 0009DD68 mov [edi+0x08], ebx
    W32(c.edi + 0xCu, c.esi);  // 0009DD6B mov [edi+0x0C], esi
    W32(c.eax - 0x20u, c.xmm[2].u[0]);  // 0009DD6E movss [eax-0x20], xmm2
    W32(c.eax - 0x10u, c.xmm[1].u[0]);  // 0009DD73 movss [eax-0x10], xmm1
    W32(c.eax, c.xmm[0].u[0]);  // 0009DD78 movss [eax], xmm0
    c.ecx = c.ecx + 0x10u;  // 0009DD7C add ecx, 0x10
    c.eax = c.eax + 0x4u;  // 0009DD7F add eax, 0x04
    c.edx = c.edx - 1u;  // 0009DD82 dec edx
    if (c.edx != 0) goto loc_0009DD55;  // 0009DD83 jnz 0x0009DD55
loc_0009DD85:
    c.ecx = R32(c.ebp + 0x14u);  // 0009DD85 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0xCu);  // 0009DD88 mov edx, [ebp+0x0C]
    c.ecx = c.ecx + 0x60u;  // 0009DD8B add ecx, 0x60
    c.eax = R32(c.ecx);  // 0009DD8E mov eax, [ecx]
    c.edx = c.edx + 0x30u;  // 0009DD90 add edx, 0x30
    W32(c.edx, c.eax);  // 0009DD93 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 0009DD95 mov eax, [ecx+0x04]
    W32(c.edx + 0x4u, c.eax);  // 0009DD98 mov [edx+0x04], eax
    c.eax = R32(c.ecx + 0x8u);  // 0009DD9B mov eax, [ecx+0x08]
    c.edi = Pop(c);  // 0009DD9E pop edi
    W32(c.edx + 0x8u, c.eax);  // 0009DD9F mov [edx+0x08], eax
    c.ecx = R32(c.ecx + 0xCu);  // 0009DDA2 mov ecx, [ecx+0x0C]
    c.esi = Pop(c);  // 0009DDA5 pop esi
    W32(c.edx + 0xCu, c.ecx);  // 0009DDA6 mov [edx+0x0C], ecx
    c.ebx = Pop(c);  // 0009DDA9 pop ebx
    c.esp = c.ebp;  // 0009DDAA mov esp, ebp
    c.ebp = Pop(c);  // 0009DDAC pop ebp
    return Ret(c);  // 0009DDAD ret
}

// FxAxis_Frame (0009DDB0)
// an axis frame from a direction (`dir`, 16-byte aligned): `forward` the direction made unit length, `right` the
// cross product with a helper axis (the forward's lanes turned (y, z, x) when its |z| is above 0x83f148, else
// 0x7c6cb0 times 0x7c6c80) made unit length and scaled by 0x909984, `up` their cross product made unit length (unit
// lengths by rsqrtss and one Newton step, 0x7c6bf0, 0x7c6c30, 0x7c6c40; 0x7c6c70 for a length squared equal to
// 0x83eafc), all through 16-byte aligned locals. eax `up`, xmm0 to xmm7 as the code leaves them
void FxAxis_Frame(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0009DDB0 push ebp
    c.ebp = c.esp;  // 0009DDB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009DDB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 0009DDB6 sub esp, 0x30
    c.eax = R32(c.ebp + 0x8u);  // 0009DDB9 mov eax, [ebp+0x08]
    c.xmm[2] = M128(c.eax);  // 0009DDBC movaps xmm2, [eax]
    c.xmm[5] = M128(0x7C6BF0u);  // 0009DDBF movaps xmm5, [0x007C6BF0]
    c.xmm[6] = M128(0x7C6C30u);  // 0009DDC6 movaps xmm6, [0x007C6C30]
    c.xmm[0] = c.xmm[2];  // 0009DDCD movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 0009DDD0 mulps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 0009DDD3 movaps xmm1, xmm0
    c.xmm[3] = c.xmm[0];  // 0009DDD6 movaps xmm3, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 0009DDD9 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 0009DDDD shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0009DDE1 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0009DDE5 addss xmm0, xmm1
    M128(c.esp + 0x20u) = c.xmm[0];  // 0009DDE9 movaps [esp+0x20], xmm0
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0009DDEE movss xmm1, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EAFCu)));  // 0009DDFB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0009DDFF jnp 0x0009DE44
        c.xmm[1] = c.xmm[5];  // 0009DE01 movaps xmm1, xmm5
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = ~a & b; } }  // 0009DE04 andnps xmm1, xmm0
        M128(c.esp + 0x20u) = c.xmm[1];  // 0009DE07 movaps [esp+0x20], xmm1
        { float a = c.xmm[0].f[0], b = c.xmm[1].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 0009DE0C rsqrtss xmm0, xmm1
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0009DE10 movss [esp+0x20], xmm0
        c.xmm[0] = M128(c.esp + 0x20u);  // 0009DE16 movaps xmm0, [esp+0x20]
        c.xmm[3] = c.xmm[0];  // 0009DE1B movaps xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0009DE1E mulss xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0009DE22 mulss xmm3, xmm1
        c.xmm[1] = c.xmm[6];  // 0009DE26 movaps xmm1, xmm6
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0009DE29 subss xmm1, xmm3
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0009DE2D mulss xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x7C6C40u));  // 0009DE31 mulss xmm1, [0x007C6C40]
        M128(c.esp + 0x20u) = c.xmm[1];  // 0009DE39 movaps [esp+0x20], xmm1
        c.eax = c.esp + 0x20u;  // 0009DE3E lea eax, [esp+0x20]
        goto loc_0009DE49;  // 0009DE42 jmp 0x0009DE49
    }
    c.eax = 0x7C6C70u;  // 0009DE44 mov eax, 0x7C6C70
loc_0009DE49:
    c.ecx = R32(c.eax);  // 0009DE49 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009DE4B mov edx, [eax+0x04]
    W32(c.esp, c.ecx);  // 0009DE4E mov [esp], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009DE51 mov ecx, [eax+0x08]
    W32(c.esp + 0x4u, c.edx);  // 0009DE54 mov [esp+0x04], edx
    c.edx = R32(c.eax + 0xCu);  // 0009DE58 mov edx, [eax+0x0C]
    W32(c.esp + 0x8u, c.ecx);  // 0009DE5B mov [esp+0x08], ecx
    W32(c.esp + 0xCu, c.edx);  // 0009DE5F mov [esp+0x0C], edx
    c.xmm[0] = M128(c.esp);  // 0009DE63 movaps xmm0, [esp]
    c.xmm[1] = c.xmm[0];  // 0009DE67 movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 0009DE6A shufps xmm1, xmm0, 0x00
    MulPs(c.xmm[2], c.xmm[1]);  // 0009DE6E mulps xmm2, xmm1
    c.xmm[0] = c.xmm[2];  // 0009DE71 movaps xmm0, xmm2
    ShufPs(c.xmm[0], c.xmm[2], 0xAAu);  // 0009DE74 shufps xmm0, xmm2, 0xAA
    c.xmm[1] = c.xmm[5];  // 0009DE78 movaps xmm1, xmm5
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[1].u[i], b = v.u[i]; c.xmm[1].u[i] = ~a & b; } }  // 0009DE7B andnps xmm1, xmm0
    M128(c.esp + 0x20u) = c.xmm[1];  // 0009DE7E movaps [esp+0x20], xmm1
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0009DE83 movss xmm0, dword ptr [esp+0x20]
    fa = c.xmm[0].f[0]; fb = F(0x83F148u);
    M128(c.esp + 0x10u) = c.xmm[2];  // 0009DE90 movaps [esp+0x10], xmm2
    if (fa > fb) {  // 0009DE95 jbe 0x0009DEA4
        c.xmm[0] = c.xmm[2];  // 0009DE97 movaps xmm0, xmm2
        ShufPs(c.xmm[0], c.xmm[2], 0x21u);  // 0009DE9A shufps xmm0, xmm2, 0x21
        ShufPs(c.xmm[0], c.xmm[2], 0x08u);  // 0009DE9E shufps xmm0, xmm2, 0x08
        goto loc_0009DEBC;  // 0009DEA2 jmp 0x0009DEBC
    }
    c.xmm[0] = M128(0x7C6C80u);  // 0009DEA4 movaps xmm0, [0x007C6C80]
    c.xmm[1] = c.xmm[0];  // 0009DEAB movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 0009DEAE shufps xmm1, xmm0, 0x00
    c.xmm[0] = M128(0x7C6CB0u);  // 0009DEB2 movaps xmm0, [0x007C6CB0]
    MulPs(c.xmm[0], c.xmm[1]);  // 0009DEB9 mulps xmm0, xmm1
loc_0009DEBC:
    c.xmm[3] = c.xmm[2];  // 0009DEBC movaps xmm3, xmm2
    ShufPs(c.xmm[3], c.xmm[2], 0xC9u);  // 0009DEBF shufps xmm3, xmm2, 0xC9
    c.xmm[1] = c.xmm[3];  // 0009DEC3 movaps xmm1, xmm3
    MulPs(c.xmm[1], c.xmm[0]);  // 0009DEC6 mulps xmm1, xmm0
    c.xmm[4] = c.xmm[1];  // 0009DEC9 movaps xmm4, xmm1
    c.xmm[1] = c.xmm[0];  // 0009DECC movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xC9u);  // 0009DECF shufps xmm1, xmm0, 0xC9
    c.xmm[0] = c.xmm[2];  // 0009DED3 movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[1]);  // 0009DED6 mulps xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 0009DED9 movaps xmm1, xmm0
    SubPs(c.xmm[1], c.xmm[4]);  // 0009DEDC subps xmm1, xmm4
    ShufPs(c.xmm[1], c.xmm[1], 0xC9u);  // 0009DEDF shufps xmm1, xmm1, 0xC9
    c.xmm[0] = c.xmm[1];  // 0009DEE3 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 0009DEE6 mulps xmm0, xmm1
    c.xmm[4] = c.xmm[0];  // 0009DEE9 movaps xmm4, xmm0
    c.xmm[7] = c.xmm[0];  // 0009DEEC movaps xmm7, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0xAAu);  // 0009DEEF shufps xmm4, xmm0, 0xAA
    ShufPs(c.xmm[7], c.xmm[0], 0x55u);  // 0009DEF3 shufps xmm7, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 0009DEF7 addss xmm0, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0009DEFB addss xmm0, xmm4
    M128(c.esp + 0x20u) = c.xmm[0];  // 0009DEFF movaps [esp+0x20], xmm0
    LoadSS(c, 4, R32(c.esp + 0x20u));  // 0009DF04 movss xmm4, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[4].f[0], F(0x83EAFCu)));  // 0009DF11 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0009DF15 jnp 0x0009DF5A
        c.xmm[4] = c.xmm[5];  // 0009DF17 movaps xmm4, xmm5
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[4].u[i], b = v.u[i]; c.xmm[4].u[i] = ~a & b; } }  // 0009DF1A andnps xmm4, xmm0
        M128(c.esp + 0x20u) = c.xmm[4];  // 0009DF1D movaps [esp+0x20], xmm4
        { float a = c.xmm[0].f[0], b = c.xmm[4].f[0]; (void)a; c.xmm[0].f[0] = 1.0f / std::sqrt(b); }  // 0009DF22 rsqrtss xmm0, xmm4
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0009DF26 movss [esp+0x20], xmm0
        c.xmm[0] = M128(c.esp + 0x20u);  // 0009DF2C movaps xmm0, [esp+0x20]
        c.xmm[7] = c.xmm[0];  // 0009DF31 movaps xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 0009DF34 mulss xmm7, xmm0
        c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 0009DF38 mulss xmm7, xmm4
        c.xmm[4] = c.xmm[6];  // 0009DF3C movaps xmm4, xmm6
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 0009DF3F subss xmm4, xmm7
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0009DF43 mulss xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x7C6C40u));  // 0009DF47 mulss xmm4, [0x007C6C40]
        M128(c.esp + 0x20u) = c.xmm[4];  // 0009DF4F movaps [esp+0x20], xmm4
        c.eax = c.esp + 0x20u;  // 0009DF54 lea eax, [esp+0x20]
        goto loc_0009DF5F;  // 0009DF58 jmp 0x0009DF5F
    }
    c.eax = 0x7C6C70u;  // 0009DF5A mov eax, 0x7C6C70
loc_0009DF5F:
    c.ecx = R32(c.eax);  // 0009DF5F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009DF61 mov edx, [eax+0x04]
    W32(c.esp, c.ecx);  // 0009DF64 mov [esp], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009DF67 mov ecx, [eax+0x08]
    W32(c.esp + 0x4u, c.edx);  // 0009DF6A mov [esp+0x04], edx
    c.edx = R32(c.eax + 0xCu);  // 0009DF6E mov edx, [eax+0x0C]
    W32(c.esp + 0x8u, c.ecx);  // 0009DF71 mov [esp+0x08], ecx
    W32(c.esp + 0xCu, c.edx);  // 0009DF75 mov [esp+0x0C], edx
    c.xmm[0] = M128(c.esp);  // 0009DF79 movaps xmm0, [esp]
    c.xmm[4] = c.xmm[0];  // 0009DF7D movaps xmm4, xmm0
    ShufPs(c.xmm[4], c.xmm[0], 0x00u);  // 0009DF80 shufps xmm4, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[4]);  // 0009DF84 mulps xmm1, xmm4
    c.xmm[0] = c.xmm[1];  // 0009DF87 movaps xmm0, xmm1
    ShufPs(c.xmm[0], c.xmm[1], 0xC9u);  // 0009DF8A shufps xmm0, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[2]);  // 0009DF8E mulps xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 0009DF91 movaps xmm2, xmm1
    MulPs(c.xmm[2], c.xmm[3]);  // 0009DF94 mulps xmm2, xmm3
    SubPs(c.xmm[2], c.xmm[0]);  // 0009DF97 subps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[2], 0xC9u);  // 0009DF9A shufps xmm2, xmm2, 0xC9
    c.xmm[0] = c.xmm[2];  // 0009DF9E movaps xmm0, xmm2
    MulPs(c.xmm[0], c.xmm[2]);  // 0009DFA1 mulps xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 0009DFA4 movaps xmm3, xmm0
    c.xmm[4] = c.xmm[0];  // 0009DFA7 movaps xmm4, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0xAAu);  // 0009DFAA shufps xmm3, xmm0, 0xAA
    ShufPs(c.xmm[4], c.xmm[0], 0x55u);  // 0009DFAE shufps xmm4, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0009DFB2 addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0009DFB6 addss xmm0, xmm3
    M128(c.esp + 0x20u) = c.xmm[0];  // 0009DFBA movaps [esp+0x20], xmm0
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 0009DFBF movss xmm3, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], F(0x83EAFCu)));  // 0009DFCC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0009DFD0 jnp 0x0009E012
        { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { uint32_t a = c.xmm[5].u[i], b = v.u[i]; c.xmm[5].u[i] = ~a & b; } }  // 0009DFD2 andnps xmm5, xmm0
        c.xmm[0] = c.xmm[5];  // 0009DFD5 movaps xmm0, xmm5
        M128(c.esp + 0x20u) = c.xmm[0];  // 0009DFD8 movaps [esp+0x20], xmm0
        { float a = c.xmm[3].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[3].f[0] = 1.0f / std::sqrt(b); }  // 0009DFDD rsqrtss xmm3, xmm0
        W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0009DFE1 movss [esp+0x20], xmm3
        c.xmm[3] = M128(c.esp + 0x20u);  // 0009DFE7 movaps xmm3, [esp+0x20]
        c.xmm[4] = c.xmm[3];  // 0009DFEC movaps xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0009DFEF mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 0009DFF3 mulss xmm4, xmm0
        c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[4].f[0];  // 0009DFF7 subss xmm6, xmm4
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[3].f[0]);  // 0009DFFB mulss xmm6, xmm3
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(0x7C6C40u));  // 0009DFFF mulss xmm6, [0x007C6C40]
        M128(c.esp + 0x20u) = c.xmm[6];  // 0009E007 movaps [esp+0x20], xmm6
        c.eax = c.esp + 0x20u;  // 0009E00C lea eax, [esp+0x20]
        goto loc_0009E017;  // 0009E010 jmp 0x0009E017
    }
    c.eax = 0x7C6C70u;  // 0009E012 mov eax, 0x7C6C70
loc_0009E017:
    c.ecx = R32(c.eax);  // 0009E017 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009E019 mov edx, [eax+0x04]
    W32(c.esp, c.ecx);  // 0009E01C mov [esp], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009E01F mov ecx, [eax+0x08]
    W32(c.esp + 0x4u, c.edx);  // 0009E022 mov [esp+0x04], edx
    c.edx = R32(c.eax + 0xCu);  // 0009E026 mov edx, [eax+0x0C]
    c.eax = R32(c.ebp + 0xCu);  // 0009E029 mov eax, [ebp+0x0C]
    W32(c.esp + 0x8u, c.ecx);  // 0009E02C mov [esp+0x08], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0009E030 mov ecx, [esp+0x10]
    W32(c.esp + 0xCu, c.edx);  // 0009E034 mov [esp+0x0C], edx
    c.xmm[0] = M128(c.esp);  // 0009E038 movaps xmm0, [esp]
    c.edx = R32(c.esp + 0x14u);  // 0009E03C mov edx, [esp+0x14]
    c.xmm[3] = c.xmm[0];  // 0009E040 movaps xmm3, xmm0
    ShufPs(c.xmm[3], c.xmm[0], 0x00u);  // 0009E043 shufps xmm3, xmm0, 0x00
    LoadSS(c, 0, R32(0x909984u));  // 0009E047 movss xmm0, dword ptr [0x00909984]
    W32(c.eax, c.ecx);  // 0009E04F mov [eax], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0009E051 mov ecx, [esp+0x18]
    W32(c.eax + 0x4u, c.edx);  // 0009E055 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0009E058 mov edx, [esp+0x1C]
    W32(c.eax + 0x8u, c.ecx);  // 0009E05C mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0009E05F mov [eax+0x0C], edx
    c.eax = R32(c.ebp + 0x10u);  // 0009E062 mov eax, [ebp+0x10]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0009E065 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 0009E069 mulps xmm1, xmm0
    M128(c.esp) = c.xmm[1];  // 0009E06C movaps [esp], xmm1
    c.ecx = R32(c.esp);  // 0009E070 mov ecx, [esp]
    c.edx = R32(c.esp + 0x4u);  // 0009E073 mov edx, [esp+0x04]
    W32(c.eax, c.ecx);  // 0009E077 mov [eax], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0009E079 mov ecx, [esp+0x08]
    W32(c.eax + 0x4u, c.edx);  // 0009E07D mov [eax+0x04], edx
    c.edx = R32(c.esp + 0xCu);  // 0009E080 mov edx, [esp+0x0C]
    W32(c.eax + 0x8u, c.ecx);  // 0009E084 mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0009E087 mov [eax+0x0C], edx
    c.eax = R32(c.ebp + 0x14u);  // 0009E08A mov eax, [ebp+0x14]
    MulPs(c.xmm[2], c.xmm[3]);  // 0009E08D mulps xmm2, xmm3
    M128(c.esp + 0x20u) = c.xmm[2];  // 0009E090 movaps [esp+0x20], xmm2
    c.ecx = R32(c.esp + 0x20u);  // 0009E095 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0009E099 mov edx, [esp+0x24]
    W32(c.eax, c.ecx);  // 0009E09D mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0009E09F mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0009E0A3 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0009E0A6 mov edx, [esp+0x2C]
    W32(c.eax + 0x8u, c.ecx);  // 0009E0AA mov [eax+0x08], ecx
    W32(c.eax + 0xCu, c.edx);  // 0009E0AD mov [eax+0x0C], edx
    c.esp = c.ebp;  // 0009E0B0 mov esp, ebp
    c.ebp = Pop(c);  // 0009E0B2 pop ebp
    return Ret(c);  // 0009E0B3 ret
}

// FxOp_InitShaders_0009E190 (0009E190)
// an op kind's shaders made: the vertex shader (0x761f0 into `vertex`, from the declaration `decl` and the program
// at `vertex_src`) and the pixel shader (0x76210 into `pixel`, from the program at `pixel_src`); the first call's
// arguments stay on the stack under the second's
void FxOp_InitShaders_0009E190(X86Context& c) {
    c.eax = R32(0x8BC1C4u);  // 0009E190 mov eax, [0x008BC1C4]
    Push(c, c.eax);  // 0009E195 push eax
    Push(c, 0x8BBFE0u);  // 0009E196 push 0x8BBFE0
    Push(c, 0x909F8Cu);  // 0009E19B push 0x909F8C
    CallAt(c, 0x000761F0, 0x0009E1A5);  // 0009E1A0 call 0x000761F0
    c.ecx = R32(0x8BC2B8u);  // 0009E1A5 mov ecx, [0x008BC2B8]
    Push(c, c.ecx);  // 0009E1AB push ecx
    Push(c, 0x909F94u);  // 0009E1AC push 0x909F94
    CallAt(c, 0x00076210, 0x0009E1B6);  // 0009E1B1 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0009E1B6 add esp, 0x14
    return Ret(c);  // 0009E1B9 ret
}

// FxOp1d5_Init (0009E1C0)
// the 0x1d5 op (ecx, table 0x7c70a0) set up from a source: its +0x24 lanes to +0x10, two words (+0, +4) to +0x20,
// and seven half-words (+8 to +0x20, every 4 bytes) to +0x28; eax the op
void FxOp1d5_Init(X86Context& c) {
    Push(c, c.ebp);  // 0009E1C0 push ebp
    c.ebp = c.esp;  // 0009E1C1 mov ebp, esp
    c.eax = c.ecx;  // 0009E1C3 mov eax, ecx
    W32(c.eax, 0x7C70A0u);  // 0009E1C5 mov dword ptr [eax], 0x7C70A0
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009E1CB and esp, 0xFFFFFFF0
    c.ecx = 0u;  // 0009E1CE xor ecx, ecx
    W32(c.eax + 0x4u, c.ecx);  // 0009E1D0 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 0009E1D3 mov [eax+0x08], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 0009E1D6 mov ecx, [ebp+0x08]
    c.xmm[0] = M128(c.ecx + 0x24u);  // 0009E1D9 movups xmm0, [ecx+0x24]
    M128(c.eax + 0x10u) = c.xmm[0];  // 0009E1DD movaps [eax+0x10], xmm0
    c.edx = R32(c.ecx);  // 0009E1E1 mov edx, [ecx]
    W32(c.eax + 0x20u, c.edx);  // 0009E1E3 mov [eax+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 0009E1E6 mov edx, [ecx+0x04]
    W32(c.eax + 0x24u, c.edx);  // 0009E1E9 mov [eax+0x24], edx
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x8u)));  // 0009E1EC mov dx, word ptr [ecx+0x08]
    W16(c.eax + 0x28u, uint16_t((c.edx & 0xFFFF)));  // 0009E1F0 mov word ptr [eax+0x28], dx
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0xCu)));  // 0009E1F4 mov dx, word ptr [ecx+0x0C]
    W16(c.eax + 0x2Au, uint16_t((c.edx & 0xFFFF)));  // 0009E1F8 mov word ptr [eax+0x2A], dx
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x10u)));  // 0009E1FC mov dx, word ptr [ecx+0x10]
    W16(c.eax + 0x2Cu, uint16_t((c.edx & 0xFFFF)));  // 0009E200 mov word ptr [eax+0x2C], dx
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x14u)));  // 0009E204 mov dx, word ptr [ecx+0x14]
    W16(c.eax + 0x2Eu, uint16_t((c.edx & 0xFFFF)));  // 0009E208 mov word ptr [eax+0x2E], dx
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x18u)));  // 0009E20C mov dx, word ptr [ecx+0x18]
    W16(c.eax + 0x30u, uint16_t((c.edx & 0xFFFF)));  // 0009E210 mov word ptr [eax+0x30], dx
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x1Cu)));  // 0009E214 mov dx, word ptr [ecx+0x1C]
    W16(c.eax + 0x32u, uint16_t((c.edx & 0xFFFF)));  // 0009E218 mov word ptr [eax+0x32], dx
    SetLow16(c.ecx, uint32_t(R16(c.ecx + 0x20u)));  // 0009E21C mov cx, word ptr [ecx+0x20]
    W16(c.eax + 0x34u, uint16_t((c.ecx & 0xFFFF)));  // 0009E220 mov word ptr [eax+0x34], cx
    W32(c.eax + 0x4u, 0x1D5u);  // 0009E224 mov dword ptr [eax+0x04], 0x1D5
    c.esp = c.ebp;  // 0009E22B mov esp, ebp
    c.ebp = Pop(c);  // 0009E22D pop ebp
    return Ret(c, 0x4);  // 0009E22E ret 0x04
}

// FxOp1d5_AddToList (0009E240)
// the op in ecx; six arguments, the fourth the sphere, on the stack (ret 0x18)
void FxOp1d5_AddToList(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0009E240 push ebp
    c.ebp = c.esp;  // 0009E241 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009E243 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0009E246 sub esp, 0x14
    Push(c, c.ebx);  // 0009E249 push ebx
    Push(c, c.esi);  // 0009E24A push esi
    c.esi = R32(c.ebp + 0x14u);  // 0009E24B mov esi, [ebp+0x14]
    Push(c, c.edi);  // 0009E24E push edi
    c.edi = c.ecx;  // 0009E24F mov edi, ecx
    c.eax = c.esi;  // 0009E251 mov eax, esi
    c.ecx = R32(c.eax);  // 0009E253 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009E255 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009E258 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009E25C mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0009E25F mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0009E263 mov edx, [eax+0x0C]
    c.eax = R32(c.esi + 0xCu);  // 0009E266 mov eax, [esi+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0009E269 mov [esp+0x18], ecx
    Push(c, c.eax);  // 0009E26D push eax
    c.ecx = c.esp + 0x14u;  // 0009E26E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0009E272 push ecx
    W32(c.esp + 0x14u, c.edi);  // 0009E273 mov [esp+0x14], edi
    W32(c.esp + 0x24u, c.edx);  // 0009E277 mov [esp+0x24], edx
    CallAt(c, 0x00029200, 0x0009E280);  // 0009E27B call 0x00029200
    c.esp = c.esp + 0x8u;  // 0009E280 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0009E285 jnz 0x0009E292
        c.eax = 0u;  // 0009E287 xor eax, eax
        c.edi = Pop(c);  // 0009E289 pop edi
        c.esi = Pop(c);  // 0009E28A pop esi
        c.ebx = Pop(c);  // 0009E28B pop ebx
        c.esp = c.ebp;  // 0009E28C mov esp, ebp
        c.ebp = Pop(c);  // 0009E28E pop ebp
        return Ret(c, 0x18);  // 0009E28F ret 0x18
    }
    c.ebx = R32(0x9025A8u);  // 0009E292 mov ebx, [0x009025A8]
    c.ebx = c.ebx + 0xFu;  // 0009E298 add ebx, 0x0F
    c.ebx = c.ebx & 0xFFFFFFF0u;  // 0009E29B and ebx, 0xFFFFFFF0
    ua = c.ebx;
    c.edx = c.ebx + 0x90u;  // 0009E29E lea edx, [ebx+0x90]
    W32(0x9025A8u, c.edx);  // 0009E2A4 mov [0x009025A8], edx
    if (ua != 0) {  // 0009E2AA jz 0x0009E305
        c.eax = R32(c.ebp + 0x10u);  // 0009E2AC mov eax, [ebp+0x10]
        c.edx = R32(c.ebp + 0x8u);  // 0009E2AF mov edx, [ebp+0x08]
        W32(c.ebx + 0x7Cu, 0x0u);  // 0009E2B2 mov dword ptr [ebx+0x7C], 0x00
        W32(c.ebx, 0x7C70BCu);  // 0009E2B9 mov dword ptr [ebx], 0x7C70BC
        W32(c.ebx + 0x80u, c.edi);  // 0009E2BF mov [ebx+0x80], edi
        c.ecx = R32(c.eax + 0x4u);  // 0009E2C5 mov ecx, [eax+0x04]
        c.eax = R32(c.ebp + 0xCu);  // 0009E2C8 mov eax, [ebp+0x0C]
        Push(c, c.ecx);  // 0009E2CB push ecx
        Push(c, c.edx);  // 0009E2CC push edx
        Push(c, c.eax);  // 0009E2CD push eax
        c.ecx = c.ebx;  // 0009E2CE mov ecx, ebx
        CallAt(c, 0x0009CC50, 0x0009E2D5);  // 0009E2D0 call 0x0009CC50
        c.edx = R32(c.esi);  // 0009E2D5 mov edx, [esi]
        c.ecx = c.ebx + 0x50u;  // 0009E2D7 lea ecx, [ebx+0x50]
        W32(c.ecx, c.edx);  // 0009E2DA mov [ecx], edx
        c.eax = R32(c.esi + 0x4u);  // 0009E2DC mov eax, [esi+0x04]
        W32(c.ecx + 0x4u, c.eax);  // 0009E2DF mov [ecx+0x04], eax
        c.edx = R32(c.esi + 0x8u);  // 0009E2E2 mov edx, [esi+0x08]
        W32(c.ecx + 0x8u, c.edx);  // 0009E2E5 mov [ecx+0x08], edx
        c.eax = R32(c.esi + 0xCu);  // 0009E2E8 mov eax, [esi+0x0C]
        c.esi = R32(c.ebp + 0x18u);  // 0009E2EB mov esi, [ebp+0x18]
        ua = c.esi;
        W32(c.ecx + 0xCu, c.eax);  // 0009E2F0 mov [ecx+0x0C], eax
        if (ua == 0) goto loc_0009E313;  // 0009E2F3 jz 0x0009E313
        c.edi = c.ebx + 0x10u;  // 0009E2F5 lea edi, [ebx+0x10]
        c.ecx = 0x10u;  // 0009E2F8 mov ecx, 0x10
        x86_rep_movs(c, kernel::g_base, 4);  // 0009E2FD rep movsd
        c.edi = R32(c.esp + 0xCu);  // 0009E2FF mov edi, [esp+0x0C]
        goto loc_0009E31F;  // 0009E303 jmp 0x0009E31F
    }
    c.eax = 0x2u;  // 0009E305 mov eax, 0x02
    c.edi = Pop(c);  // 0009E30A pop edi
    c.esi = Pop(c);  // 0009E30B pop esi
    c.ebx = Pop(c);  // 0009E30C pop ebx
    c.esp = c.ebp;  // 0009E30D mov esp, ebp
    c.ebp = Pop(c);  // 0009E30F pop ebp
    return Ret(c, 0x18);  // 0009E310 ret 0x18
loc_0009E313:
    c.ecx = c.ebx + 0x10u;  // 0009E313 lea ecx, [ebx+0x10]
    Push(c, c.ecx);  // 0009E316 push ecx
    CallAt(c, 0x0001C140, 0x0009E31C);  // 0009E317 call 0x0001C140
    c.esp = c.esp + 0x4u;  // 0009E31C add esp, 0x04
loc_0009E31F:
    c.eax = R32(c.ebp + 0x1Cu);  // 0009E31F mov eax, [ebp+0x1C]
    if (c.eax == 0) goto loc_0009E369;  // 0009E324 jz 0x0009E369
    if (R32(c.edi + 0x24u) != 0x3u) goto loc_0009E369;  // 0009E32A jnz 0x0009E369
    Push(c, c.eax);  // 0009E32C push eax
    c.edx = c.esp + 0x14u;  // 0009E32D lea edx, [esp+0x14]
    Push(c, c.edx);  // 0009E331 push edx
    CallAt(c, 0x0009E420, 0x0009E337);  // 0009E332 call 0x0009E420
    c.xmm[1] = M128(c.eax);  // 0009E337 movaps xmm1, [eax]
    c.xmm[0] = M128(c.edi + 0x10u);  // 0009E33A movaps xmm0, [edi+0x10]
    MulPs(c.xmm[1], c.xmm[0]);  // 0009E33E mulps xmm1, xmm0
    M128(c.esp + 0x18u) = c.xmm[1];  // 0009E341 movaps [esp+0x18], xmm1
    c.ecx = R32(c.esp + 0x18u);  // 0009E346 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0009E34A mov edx, [esp+0x1C]
    c.eax = c.ebx + 0x60u;  // 0009E34E lea eax, [ebx+0x60]
    W32(c.eax, c.ecx);  // 0009E351 mov [eax], ecx
    c.ecx = R32(c.esp + 0x20u);  // 0009E353 mov ecx, [esp+0x20]
    W32(c.eax + 0x4u, c.edx);  // 0009E357 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x24u);  // 0009E35A mov edx, [esp+0x24]
    W32(c.eax + 0x8u, c.ecx);  // 0009E35E mov [eax+0x08], ecx
    c.esp = c.esp + 0x8u;  // 0009E361 add esp, 0x08
    W32(c.eax + 0xCu, c.edx);  // 0009E364 mov [eax+0x0C], edx
    goto loc_0009E385;  // 0009E367 jmp 0x0009E385
loc_0009E369:
    c.eax = c.edi + 0x10u;  // 0009E369 lea eax, [edi+0x10]
    c.edx = R32(c.eax);  // 0009E36C mov edx, [eax]
    c.ecx = c.ebx + 0x60u;  // 0009E36E lea ecx, [ebx+0x60]
    W32(c.ecx, c.edx);  // 0009E371 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0009E373 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0009E376 mov [ecx+0x04], edx
    c.edx = R32(c.eax + 0x8u);  // 0009E379 mov edx, [eax+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0009E37C mov [ecx+0x08], edx
    c.eax = R32(c.eax + 0xCu);  // 0009E37F mov eax, [eax+0x0C]
    W32(c.ecx + 0xCu, c.eax);  // 0009E382 mov [ecx+0x0C], eax
loc_0009E385:
    c.eax = R32(c.edi + 0x4u);  // 0009E385 mov eax, [edi+0x04]
    c.esi = 0u;  // 0009E388 xor esi, esi
    if ((((c.eax >> 8) & 0xFF) & 0x8u) != 0) {  // 0009E38D jz 0x0009E396
        c.esi = 0x2u;  // 0009E38F mov esi, 0x02
        goto loc_0009E3A6;  // 0009E394 jmp 0x0009E3A6
    }
    c.edx = R32(c.edi);  // 0009E396 mov edx, [edi]
    c.ecx = c.edi;  // 0009E398 mov ecx, edi
    CallAt(c, R32(c.edx + 0x10u), 0x0009E39D);  // 0009E39A call [edx+0x10]
    if (c.eax == 0) goto loc_0009E3A6;  // 0009E39F jz 0x0009E3A6
    c.esi = 0x1u;  // 0009E3A1 mov esi, 0x01
loc_0009E3A6:
    c.ecx = c.ebx;  // 0009E3A6 mov ecx, ebx
    CallAt(c, 0x0009CF00, 0x0009E3AD);  // 0009E3A8 call 0x0009CF00
    c.eax = R32(c.ebp + 0x14u);  // 0009E3AD mov eax, [ebp+0x14]
    c.ecx = R32(0x90259Cu);  // 0009E3B0 mov ecx, [0x0090259C]
    { uint32_t ea = (uint32_t)(c.eax + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0009E3B6 fadd [eax+0x0C]
    x87_push(c, double(F(c.ecx + 0x388u)));  // 0009E3B9 fld [ecx+0x388]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0009E3BF fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0009E3C1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0009E3C3 fstp st0
    if (da > db) {  // 0009E3C5 jbe 0x0009E3CA
        c.esi = c.esi | 0x8u;  // 0009E3C7 or esi, 0x08
    }
    c.edx = R32(c.ebx + 0x7Cu);  // 0009E3CA mov edx, [ebx+0x7C]
    W32(c.ebx + 0x8u, 0xFFFFFFFFu);  // 0009E3CD mov dword ptr [ebx+0x08], 0xFFFFFFFF
    c.edx = c.edx | c.esi;  // 0009E3D4 or edx, esi
    W32(c.ebx + 0x7Cu, c.edx);  // 0009E3D6 mov [ebx+0x7C], edx
    c.edx = R32(0x90259Cu);  // 0009E3D9 mov edx, [0x0090259C]
    c.eax = R32(c.edx + 0x304u);  // 0009E3DF mov eax, [edx+0x304]
    W32(c.ebx + 0x4u, c.eax);  // 0009E3E5 mov [ebx+0x04], eax
    c.ecx = R32(0x90259Cu);  // 0009E3E8 mov ecx, [0x0090259C]
    W32(c.ecx + 0x304u, c.ebx);  // 0009E3EE mov [ecx+0x304], ebx
    c.eax = R32(0x90259Cu);  // 0009E3F4 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x30Cu);  // 0009E3F9 mov ecx, [eax+0x30C]
    c.edi = Pop(c);  // 0009E3FF pop edi
    c.ecx = c.ecx + 1u;  // 0009E400 inc ecx
    c.esi = Pop(c);  // 0009E401 pop esi
    W32(c.eax + 0x30Cu, c.ecx);  // 0009E402 mov [eax+0x30C], ecx
    c.eax = 0x1u;  // 0009E408 mov eax, 0x01
    c.ebx = Pop(c);  // 0009E40D pop ebx
    c.esp = c.ebp;  // 0009E40E mov esp, ebp
    c.ebp = Pop(c);  // 0009E410 pop ebp
    return Ret(c, 0x18);  // 0009E411 ret 0x18
}

// FxVec3_ScaledHalfExtent (0009E420)
// an object's bounds (+0x60, four lanes) scaled by 0x83eaf4 into `out`, its fourth lane 1 (through a 16-byte aligned
// local); eax and ecx `out`, edx the 1's bits, xmm0 1, xmm1 the scaled lanes
void FxVec3_ScaledHalfExtent(X86Context& c) {
    Push(c, c.ebp);  // 0009E420 push ebp
    c.ebp = c.esp;  // 0009E421 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009E423 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 0009E426 sub esp, 0x10
    c.eax = R32(c.ebp + 0xCu);  // 0009E429 mov eax, [ebp+0x0C]
    c.xmm[1] = M128(c.eax + 0x60u);  // 0009E42C movaps xmm1, [eax+0x60]
    LoadSS(c, 0, R32(0x83EAF4u));  // 0009E430 movss xmm0, dword ptr [0x0083EAF4]
    c.eax = R32(c.ebp + 0x8u);  // 0009E438 mov eax, [ebp+0x08]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0009E43B shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 0009E43F mulps xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0009E442 movss xmm0, dword ptr [0x0083EB20]
    M128(c.esp) = c.xmm[1];  // 0009E44A movaps [esp], xmm1
    c.edx = R32(c.esp);  // 0009E44E mov edx, [esp]
    c.ecx = c.eax;  // 0009E451 mov ecx, eax
    W32(c.ecx, c.edx);  // 0009E453 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 0009E455 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 0009E459 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0009E45C mov edx, [esp+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 0009E460 mov [ecx+0x08], edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0009E463 movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 0009E469 mov edx, [esp+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 0009E46D mov [ecx+0x0C], edx
    c.esp = c.ebp;  // 0009E470 mov esp, ebp
    c.ebp = Pop(c);  // 0009E472 pop ebp
    return Ret(c);  // 0009E473 ret
}

// FxNode_AddToScene (0009E490)
// a node added to the scene (0x90259c): with the op's (ecx) +8 negative, to the list +0x304 (count +0x30c) with
// that negated as its +8; else to the list +0x308 (count +0x310) with the depth as its +8
void FxNode_AddToScene(X86Context& c) {
    c.eax = R32(c.ecx + 0x8u);  // 0009E490 mov eax, [ecx+0x08]
    if (int32_t(c.eax) < 0) {  // 0009E495 jnl 0x0009E4C7
        c.ecx = R32(c.esp + 0x4u);  // 0009E497 mov ecx, [esp+0x04]
        c.eax = 0u - c.eax;  // 0009E49B neg eax
        W32(c.ecx + 0x8u, c.eax);  // 0009E49D mov [ecx+0x08], eax
        c.eax = R32(0x90259Cu);  // 0009E4A0 mov eax, [0x0090259C]
        c.edx = R32(c.eax + 0x304u);  // 0009E4A5 mov edx, [eax+0x304]
        W32(c.ecx + 0x4u, c.edx);  // 0009E4AB mov [ecx+0x04], edx
        c.eax = R32(0x90259Cu);  // 0009E4AE mov eax, [0x0090259C]
        W32(c.eax + 0x304u, c.ecx);  // 0009E4B3 mov [eax+0x304], ecx
        c.eax = R32(0x90259Cu);  // 0009E4B9 mov eax, [0x0090259C]
        W32(c.eax + 0x30Cu, R32(c.eax + 0x30Cu) + 1u);  // 0009E4BE inc [eax+0x30C]
        return Ret(c, 0x8);  // 0009E4C4 ret 0x08
    }
    c.eax = R32(c.esp + 0x4u);  // 0009E4C7 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0009E4CB movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0009E4D1 movss [eax+0x08], xmm0
    c.ecx = R32(0x90259Cu);  // 0009E4D6 mov ecx, [0x0090259C]
    c.edx = R32(c.ecx + 0x308u);  // 0009E4DC mov edx, [ecx+0x308]
    W32(c.eax + 0x4u, c.edx);  // 0009E4E2 mov [eax+0x04], edx
    c.ecx = R32(0x90259Cu);  // 0009E4E5 mov ecx, [0x0090259C]
    W32(c.ecx + 0x308u, c.eax);  // 0009E4EB mov [ecx+0x308], eax
    c.eax = R32(0x90259Cu);  // 0009E4F1 mov eax, [0x0090259C]
    W32(c.eax + 0x310u, R32(c.eax + 0x310u) + 1u);  // 0009E4F6 inc [eax+0x310]
    return Ret(c, 0x8);  // 0009E4FC ret 0x08
}

// FxOp_InitShaders_0009E500 (0009E500)
// an op kind's shaders made: the vertex shader (0x761f0 into `vertex`, from the declaration `decl` and the program
// at `vertex_src`) and the pixel shader (0x76210 into `pixel`, from the program at `pixel_src`); the first call's
// arguments stay on the stack under the second's
void FxOp_InitShaders_0009E500(X86Context& c) {
    c.eax = R32(0x8BC3D4u);  // 0009E500 mov eax, [0x008BC3D4]
    Push(c, c.eax);  // 0009E505 push eax
    Push(c, 0x8BBFE0u);  // 0009E506 push 0x8BBFE0
    Push(c, 0x909FA0u);  // 0009E50B push 0x909FA0
    CallAt(c, 0x000761F0, 0x0009E515);  // 0009E510 call 0x000761F0
    c.ecx = R32(0x8BC4C8u);  // 0009E515 mov ecx, [0x008BC4C8]
    Push(c, c.ecx);  // 0009E51B push ecx
    Push(c, 0x909F9Cu);  // 0009E51C push 0x909F9C
    CallAt(c, 0x00076210, 0x0009E526);  // 0009E521 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0009E526 add esp, 0x14
    return Ret(c);  // 0009E529 ret
}

// FxOp_InitKind (0009E530)
// a quad op (ecx) set up by its base (0x9ef00 or the grid's 0x9ed10) from a source, then given its table and its
// kind (+4): `kind`, or `kind_alt` when the source's +0x24 is set; eax the op, ecx the source's +0x24
void FxOp_InitKind(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0009E530 push esi
    Push(c, c.edi);  // 0009E531 push edi
    c.edi = R32(c.esp + 0xCu);  // 0009E532 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0009E536 push edi
    c.esi = c.ecx;  // 0009E537 mov esi, ecx
    CallAt(c, 0x0009EF00, 0x0009E53E);  // 0009E539 call 0x0009EF00
    W32(c.esi, 0x7C7320u);  // 0009E53E mov dword ptr [esi], 0x7C7320
    c.ecx = R32(c.edi + 0x24u);  // 0009E544 mov ecx, [edi+0x24]
    ua = c.ecx;
    c.eax = 0xDDu;  // 0009E549 mov eax, 0xDD
    if (ua != 0) {  // 0009E54E jz 0x0009E555
        c.eax = 0x8DDu;  // 0009E550 mov eax, 0x8DD
    }
    W32(c.esi + 0x4u, c.eax);  // 0009E555 mov [esi+0x04], eax
    c.edi = Pop(c);  // 0009E558 pop edi
    c.eax = c.esi;  // 0009E559 mov eax, esi
    c.esi = Pop(c);  // 0009E55B pop esi
    return Ret(c, 0x4);  // 0009E55C ret 0x04
}

// FxOp_InitShaders_0009E690 (0009E690)
// an op kind's shaders made: the vertex shader (0x761f0 into `vertex`, from the declaration `decl` and the program
// at `vertex_src`) and the pixel shader (0x76210 into `pixel`, from the program at `pixel_src`); the first call's
// arguments stay on the stack under the second's
void FxOp_InitShaders_0009E690(X86Context& c) {
    c.eax = R32(0x8BC614u);  // 0009E690 mov eax, [0x008BC614]
    Push(c, c.eax);  // 0009E695 push eax
    Push(c, 0x8BBFE0u);  // 0009E696 push 0x8BBFE0
    Push(c, 0x909FB0u);  // 0009E69B push 0x909FB0
    CallAt(c, 0x000761F0, 0x0009E6A5);  // 0009E6A0 call 0x000761F0
    c.ecx = R32(0x8BC708u);  // 0009E6A5 mov ecx, [0x008BC708]
    Push(c, c.ecx);  // 0009E6AB push ecx
    Push(c, 0x909FACu);  // 0009E6AC push 0x909FAC
    CallAt(c, 0x00076210, 0x0009E6B6);  // 0009E6B1 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0009E6B6 add esp, 0x14
    return Ret(c);  // 0009E6B9 ret
}

// FxOp_InitKind_0009E6C0 (0009E6C0)
// a quad op (ecx) set up by its base (0x9ef00 or the grid's 0x9ed10) from a source, then given its table and its
// kind (+4): `kind`, or `kind_alt` when the source's +0x24 is set; eax the op, ecx the source's +0x24
void FxOp_InitKind_0009E6C0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0009E6C0 push esi
    Push(c, c.edi);  // 0009E6C1 push edi
    c.edi = R32(c.esp + 0xCu);  // 0009E6C2 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0009E6C6 push edi
    c.esi = c.ecx;  // 0009E6C7 mov esi, ecx
    CallAt(c, 0x0009ED10, 0x0009E6CE);  // 0009E6C9 call 0x0009ED10
    W32(c.esi, 0x7C75A0u);  // 0009E6CE mov dword ptr [esi], 0x7C75A0
    c.ecx = R32(c.edi + 0x24u);  // 0009E6D4 mov ecx, [edi+0x24]
    ua = c.ecx;
    c.eax = 0x1DDu;  // 0009E6D9 mov eax, 0x1DD
    if (ua != 0) {  // 0009E6DE jz 0x0009E6E5
        c.eax = 0x9DDu;  // 0009E6E0 mov eax, 0x9DD
    }
    W32(c.esi + 0x4u, c.eax);  // 0009E6E5 mov [esi+0x04], eax
    c.edi = Pop(c);  // 0009E6E8 pop edi
    c.eax = c.esi;  // 0009E6E9 mov eax, esi
    c.esi = Pop(c);  // 0009E6EB pop esi
    return Ret(c, 0x4);  // 0009E6EC ret 0x04
}

// FxOp_InitShaders_0009E7D0 (0009E7D0)
// an op kind's shaders made: the vertex shader (0x761f0 into `vertex`, from the declaration `decl` and the program
// at `vertex_src`) and the pixel shader (0x76210 into `pixel`, from the program at `pixel_src`); the first call's
// arguments stay on the stack under the second's
void FxOp_InitShaders_0009E7D0(X86Context& c) {
    c.eax = R32(0x8BC854u);  // 0009E7D0 mov eax, [0x008BC854]
    Push(c, c.eax);  // 0009E7D5 push eax
    Push(c, 0x8BBFE0u);  // 0009E7D6 push 0x8BBFE0
    Push(c, 0x909FBCu);  // 0009E7DB push 0x909FBC
    CallAt(c, 0x000761F0, 0x0009E7E5);  // 0009E7E0 call 0x000761F0
    c.ecx = R32(0x8BC948u);  // 0009E7E5 mov ecx, [0x008BC948]
    Push(c, c.ecx);  // 0009E7EB push ecx
    Push(c, 0x909FC4u);  // 0009E7EC push 0x909FC4
    CallAt(c, 0x00076210, 0x0009E7F6);  // 0009E7F1 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0009E7F6 add esp, 0x14
    return Ret(c);  // 0009E7F9 ret
}

// FxOp_InitKind_0009E800 (0009E800)
// a quad op (ecx) set up by its base (0x9ef00 or the grid's 0x9ed10) from a source, then given its table and its
// kind (+4): `kind`, or `kind_alt` when the source's +0x24 is set; eax the op, ecx the source's +0x24
void FxOp_InitKind_0009E800(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0009E800 push esi
    Push(c, c.edi);  // 0009E801 push edi
    c.edi = R32(c.esp + 0xCu);  // 0009E802 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0009E806 push edi
    c.esi = c.ecx;  // 0009E807 mov esi, ecx
    CallAt(c, 0x0009ED10, 0x0009E80E);  // 0009E809 call 0x0009ED10
    W32(c.esi, 0x7C7820u);  // 0009E80E mov dword ptr [esi], 0x7C7820
    c.ecx = R32(c.edi + 0x24u);  // 0009E814 mov ecx, [edi+0x24]
    ua = c.ecx;
    c.eax = 0x1D5u;  // 0009E819 mov eax, 0x1D5
    if (ua != 0) {  // 0009E81E jz 0x0009E825
        c.eax = 0x9D5u;  // 0009E820 mov eax, 0x9D5
    }
    W32(c.esi + 0x4u, c.eax);  // 0009E825 mov [esi+0x04], eax
    c.edi = Pop(c);  // 0009E828 pop edi
    c.eax = c.esi;  // 0009E829 mov eax, esi
    c.esi = Pop(c);  // 0009E82B pop esi
    return Ret(c, 0x4);  // 0009E82C ret 0x04
}

// FxOp_InitShaders_0009E910 (0009E910)
// an op kind's shaders made: the vertex shader (0x761f0 into `vertex`, from the declaration `decl` and the program
// at `vertex_src`) and the pixel shader (0x76210 into `pixel`, from the program at `pixel_src`); the first call's
// arguments stay on the stack under the second's
void FxOp_InitShaders_0009E910(X86Context& c) {
    c.eax = R32(0x8BCA64u);  // 0009E910 mov eax, [0x008BCA64]
    Push(c, c.eax);  // 0009E915 push eax
    Push(c, 0x8BBFE0u);  // 0009E916 push 0x8BBFE0
    Push(c, 0x909FD0u);  // 0009E91B push 0x909FD0
    CallAt(c, 0x000761F0, 0x0009E925);  // 0009E920 call 0x000761F0
    c.ecx = R32(0x8BCB58u);  // 0009E925 mov ecx, [0x008BCB58]
    Push(c, c.ecx);  // 0009E92B push ecx
    Push(c, 0x909FCCu);  // 0009E92C push 0x909FCC
    CallAt(c, 0x00076210, 0x0009E936);  // 0009E931 call 0x00076210
    c.esp = c.esp + 0x14u;  // 0009E936 add esp, 0x14
    return Ret(c);  // 0009E939 ret
}

// FxOp_InitKind_0009E940 (0009E940)
// a quad op (ecx) set up by its base (0x9ef00 or the grid's 0x9ed10) from a source, then given its table and its
// kind (+4): `kind`, or `kind_alt` when the source's +0x24 is set; eax the op, ecx the source's +0x24
void FxOp_InitKind_0009E940(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0009E940 push esi
    Push(c, c.edi);  // 0009E941 push edi
    c.edi = R32(c.esp + 0xCu);  // 0009E942 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 0009E946 push edi
    c.esi = c.ecx;  // 0009E947 mov esi, ecx
    CallAt(c, 0x0009EF00, 0x0009E94E);  // 0009E949 call 0x0009EF00
    W32(c.esi, 0x7C7AA0u);  // 0009E94E mov dword ptr [esi], 0x7C7AA0
    c.ecx = R32(c.edi + 0x24u);  // 0009E954 mov ecx, [edi+0x24]
    ua = c.ecx;
    c.eax = 0xD5u;  // 0009E959 mov eax, 0xD5
    if (ua != 0) {  // 0009E95E jz 0x0009E965
        c.eax = 0x8D5u;  // 0009E960 mov eax, 0x8D5
    }
    W32(c.esi + 0x4u, c.eax);  // 0009E965 mov [esi+0x04], eax
    c.edi = Pop(c);  // 0009E968 pop edi
    c.eax = c.esi;  // 0009E969 mov eax, esi
    c.esi = Pop(c);  // 0009E96B pop esi
    return Ret(c, 0x4);  // 0009E96C ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0009C350) { decomp::exact::FxParamBlock_SetSlot(ctx); }
DECOMP_FUNC(0009C520) { decomp::exact::FxAction_Init(ctx); }
DECOMP_FUNC(0009C5A0) { decomp::exact::FxPtrArray_InitFill(ctx); }
DECOMP_FUNC(0009C9B0) { decomp::exact::FxActionList_CollectFormat(ctx); }
DECOMP_FUNC(0009CA70) { decomp::exact::FxElementList_Init(ctx); }
DECOMP_FUNC(0009CC50) { decomp::exact::FxOp_SetInstances(ctx); }
DECOMP_FUNC(0009CCA0) { decomp::exact::FxOp_InitShaders(ctx); }
DECOMP_FUNC(0009CCD0) { decomp::exact::FxOp31_Init(ctx); }
DECOMP_FUNC(0009CD30) { decomp::exact::FxOp31_AddToList(ctx); }
DECOMP_FUNC(0009CED0) { decomp::exact::FxSimpleShader_GetName(ctx); }
DECOMP_FUNC(0009CF00) { decomp::exact::FxEffect_ViewDepth(ctx); }
DECOMP_FUNC(0009D040) { decomp::exact::FxLog_Init(ctx); }
DECOMP_FUNC(0009D110) { decomp::exact::FxParticleBuffers_Init(ctx); }
DECOMP_FUNC(0009D5A0) { decomp::exact::Func_0009D5A0(ctx); }
DECOMP_FUNC(0009D840) { decomp::exact::FxLightSet_SelectObjectLights(ctx); }
DECOMP_FUNC(0009D900) { decomp::exact::FxCamera_BillboardAxes(ctx); }
DECOMP_FUNC(0009DB30) { decomp::exact::FxShader_SetFadeConstant(ctx); }
DECOMP_FUNC(0009DBB0) { decomp::exact::FxShader_SetDepthRangeConstant(ctx); }
DECOMP_FUNC(0009DC30) { decomp::exact::FxNode_ComputeObjectLights(ctx); }
DECOMP_FUNC(0009DDB0) { decomp::exact::FxAxis_Frame(ctx); }
DECOMP_FUNC(0009E190) { decomp::exact::FxOp_InitShaders_0009E190(ctx); }
DECOMP_FUNC(0009E1C0) { decomp::exact::FxOp1d5_Init(ctx); }
DECOMP_FUNC(0009E240) { decomp::exact::FxOp1d5_AddToList(ctx); }
DECOMP_FUNC(0009E420) { decomp::exact::FxVec3_ScaledHalfExtent(ctx); }
DECOMP_FUNC(0009E490) { decomp::exact::FxNode_AddToScene(ctx); }
DECOMP_FUNC(0009E500) { decomp::exact::FxOp_InitShaders_0009E500(ctx); }
DECOMP_FUNC(0009E530) { decomp::exact::FxOp_InitKind(ctx); }
DECOMP_FUNC(0009E690) { decomp::exact::FxOp_InitShaders_0009E690(ctx); }
DECOMP_FUNC(0009E6C0) { decomp::exact::FxOp_InitKind_0009E6C0(ctx); }
DECOMP_FUNC(0009E7D0) { decomp::exact::FxOp_InitShaders_0009E7D0(ctx); }
DECOMP_FUNC(0009E800) { decomp::exact::FxOp_InitKind_0009E800(ctx); }
DECOMP_FUNC(0009E910) { decomp::exact::FxOp_InitShaders_0009E910(ctx); }
DECOMP_FUNC(0009E940) { decomp::exact::FxOp_InitKind_0009E940(ctx); }
