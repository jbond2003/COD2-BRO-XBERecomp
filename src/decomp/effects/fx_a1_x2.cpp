// effects/fx: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// FxParamBlock_Set (0009C330)
// a parameter block (ecx): value index of its array (+4) set
void FxParamBlock_Set(X86Context& c) {
    c.eax = R32(c.ecx + 0x4u);  // 0009C330 mov eax, [ecx+0x04]
    c.ecx = R32(c.esp + 0x4u);  // 0009C333 mov ecx, [esp+0x04]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0009C337 movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + c.ecx * 4, c.xmm[0].u[0]);  // 0009C33D movss [eax+ecx*4], xmm0
    return Ret(c, 0x8);  // 0009C342 ret 0x08
}

// apsPtrVector_Resize (0009C620)
// apsPtrVector_Resize (ecx the vector: +0 its data, +4 its capacity, +6 its count, 16-bit): a size within the
// capacity only sets the count (the old count left in the argument's slot, as the game's code does); else a new
// block of that many pointers allocated with the allocation hook 0x909948 off for the call (0 answered without
// memory), the pointers copied over, the old block freed the same way, and the size made count and capacity
void apsPtrVector_Resize(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0009C620 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0009C621 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 0009C625 push esi
    c.esi = c.ecx;  // 0009C626 mov esi, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x4u)))));  // 0009C628 movsx eax, word ptr [esi+0x04]
    if (int32_t(c.ebp) <= int32_t(c.eax)) {  // 0009C62E jnle 0x0009C646
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 0009C630 movsx ecx, word ptr [esi+0x06]
        W16(c.esi + 0x6u, uint16_t((c.ebp & 0xFFFF)));  // 0009C634 mov word ptr [esi+0x06], bp
        c.esi = Pop(c);  // 0009C638 pop esi
        W32(c.esp + 0x8u, c.ecx);  // 0009C639 mov [esp+0x08], ecx
        c.eax = 0x1u;  // 0009C63D mov eax, 0x01
        c.ebp = Pop(c);  // 0009C642 pop ebp
        return Ret(c, 0x4);  // 0009C643 ret 0x04
    }
    c.ecx = R32(0x8BB760u);  // 0009C646 mov ecx, [0x008BB760]
    Push(c, c.ebx);  // 0009C64C push ebx
    c.ebx = R32(0x909948u);  // 0009C64D mov ebx, [0x00909948]
    Push(c, c.edi);  // 0009C653 push edi
    Push(c, 0x4u);  // 0009C654 push 0x04
    c.eax = c.ebp * 4;  // 0009C656 lea eax, [ebp*4]
    W32(0x909948u, 0x0u);  // 0009C65D mov dword ptr [0x00909948], 0x00
    c.edx = R32(c.ecx);  // 0009C667 mov edx, [ecx]
    Push(c, c.eax);  // 0009C669 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0009C66D);  // 0009C66A call [edx+0x04]
    c.edi = c.eax;  // 0009C66D mov edi, eax
    c.eax = 0u;  // 0009C66F xor eax, eax
    ua = c.edi;
    W32(0x909948u, c.ebx);  // 0009C673 mov [0x00909948], ebx
    if (ua == 0) goto loc_0009C6D6;  // 0009C679 jz 0x0009C6D6
    if (int16_t(uint32_t(R16(c.esi + 0x6u))) <= int16_t((c.eax & 0xFFFF))) goto loc_0009C692;  // 0009C67F jle 0x0009C692
loc_0009C681:
    c.ecx = R32(c.esi);  // 0009C681 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 0009C683 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 0009C686 mov [edi+eax*4], edx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 0009C689 movsx ecx, word ptr [esi+0x06]
    c.eax = c.eax + 1u;  // 0009C68D inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0009C681;  // 0009C690 jl 0x0009C681
loc_0009C692:
    if (R32(c.esi) != 0x0u) {  // 0009C695 jz 0x0009C6C7
        c.ebx = R32(0x909948u);  // 0009C697 mov ebx, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 0009C69D mov ecx, [0x008BB760]
        W32(0x909948u, 0x0u);  // 0009C6A3 mov dword ptr [0x00909948], 0x00
        c.eax = R32(c.esi);  // 0009C6AD mov eax, [esi]
        c.edx = R32(c.ecx);  // 0009C6AF mov edx, [ecx]
        Push(c, c.eax);  // 0009C6B1 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x0009C6B5);  // 0009C6B2 call [edx+0x08]
        c.eax = 0u;  // 0009C6B5 xor eax, eax
        W32(0x909948u, c.ebx);  // 0009C6B7 mov [0x00909948], ebx
        W32(c.esi, c.eax);  // 0009C6BD mov [esi], eax
        W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 0009C6BF mov word ptr [esi+0x04], ax
        W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 0009C6C3 mov word ptr [esi+0x06], ax
    }
    W32(c.esi, c.edi);  // 0009C6C7 mov [esi], edi
    W16(c.esi + 0x6u, uint16_t((c.ebp & 0xFFFF)));  // 0009C6C9 mov word ptr [esi+0x06], bp
    W16(c.esi + 0x4u, uint16_t((c.ebp & 0xFFFF)));  // 0009C6CD mov word ptr [esi+0x04], bp
    c.eax = 0x1u;  // 0009C6D1 mov eax, 0x01
loc_0009C6D6:
    c.edi = Pop(c);  // 0009C6D6 pop edi
    c.ebx = Pop(c);  // 0009C6D7 pop ebx
    c.esi = Pop(c);  // 0009C6D8 pop esi
    c.ebp = Pop(c);  // 0009C6D9 pop ebp
    return Ret(c, 0x4);  // 0009C6DA ret 0x04
}

// FxCurve_Evaluate (0009C6E0)
// a curve (ecx: scale +0, value +4, four keys of (time, value) from +8, in use +0x28) at time t, on the x87 stack:
// the value of the first key past t, else value times scale; 0x83eafc when not in use. eax the key, edx its address
void FxCurve_Evaluate(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 0009C6E0 mov eax, [ecx+0x28]
    if (c.eax == 0) {  // 0009C6E5 jnz 0x0009C6F0
        x87_push(c, double(F(0x83EAFCu)));  // 0009C6E7 fld [0x0083EAFC]
        return Ret(c, 0x4);  // 0009C6ED ret 0x04
    }
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0009C6F0 movss xmm0, dword ptr [esp+0x04]
    c.eax = 0u;  // 0009C6F6 xor eax, eax
    c.edx = c.ecx + 0x8u;  // 0009C6F8 lea edx, [ecx+0x08]
    goto loc_0009C700;  // 0009C6FB jmp 0x0009C700
loc_0009C700:
    LoadSS(c, 1, R32(c.edx));  // 0009C700 movss xmm1, dword ptr [edx]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 0009C707 jnbe 0x0009C71A
        c.eax = c.eax + 1u;  // 0009C709 inc eax
        c.edx = c.edx + 0x8u;  // 0009C70A add edx, 0x08
        if (int32_t(c.eax) < int32_t(0x4u)) goto loc_0009C700;  // 0009C710 jl 0x0009C700
        x87_push(c, double(F(c.ecx + 0x4u)));  // 0009C712 fld [ecx+0x04]
        { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0009C715 fmul [ecx]
        return Ret(c, 0x4);  // 0009C717 ret 0x04
    }
    x87_push(c, double(F(c.ecx + c.eax * 8u + 0xCu)));  // 0009C71A fld [ecx+eax*8+0x0C]
    return Ret(c, 0x4);  // 0009C71E ret 0x04
}

// FxEmitterDef_Finish (0009C730)
// an emitter definition's action (this +0x08) run over an emitter's particles: the particle blocks walked from
// FxEmitter_BeginParticles (0x00097200, the time 0) to its end by 0x00097580, each block given to the action's first
// virtual (begin, end, data, the emitter, 0, 8888.89), then FxEmitter_EndParticles (0x000979d0). The game keeps the
// block in its second argument's slot and the end in its own frame below the return address (esp, at entry), and its
// calls are made from its own stack depths. eax: the last call's answer, or 0
void FxEmitterDef_Finish(X86Context& c) {
    Push(c, c.ecx);  // 0009C730 push ecx
    Push(c, c.edi);  // 0009C731 push edi
    c.edi = c.ecx;  // 0009C732 mov edi, ecx
    c.eax = R32(c.edi + 0x8u);  // 0009C734 mov eax, [edi+0x08]
    if (c.eax == 0) goto loc_0009C7AA;  // 0009C739 jz 0x0009C7AA
    Push(c, c.esi);  // 0009C73B push esi
    c.esi = R32(c.esp + 0x14u);  // 0009C73C mov esi, [esp+0x14]
    Push(c, 0x0u);  // 0009C740 push 0x00
    c.eax = c.esp + 0xCu;  // 0009C742 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0009C746 push eax
    c.ecx = c.esp + 0x1Cu;  // 0009C747 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0009C74B push ecx
    c.ecx = c.esi;  // 0009C74C mov ecx, esi
    CallAt(c, 0x00097200, 0x0009C753);  // 0009C74E call 0x00097200
    if (c.eax == 0) goto loc_0009C7A9;  // 0009C755 jz 0x0009C7A9
    c.eax = R32(c.esp + 0x14u);  // 0009C757 mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x8u);  // 0009C75B mov edx, [esp+0x08]
    if (c.eax == c.edx) goto loc_0009C7A2;  // 0009C761 jz 0x0009C7A2
    Push(c, c.ebx);  // 0009C763 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0009C764 mov ebx, [esp+0x14]
    Push(c, c.ebp);  // 0009C768 push ebp
    // 0009C769 lea esp, [esp] (filler)
loc_0009C770:
    c.ecx = R32(c.edi + 0x8u);  // 0009C770 mov ecx, [edi+0x08]
    c.ebp = R32(c.ecx);  // 0009C773 mov ebp, [ecx]
    Push(c, 0x460AE38Eu);  // 0009C775 push 0x460AE38E
    Push(c, 0x0u);  // 0009C77A push 0x00
    Push(c, c.ebx);  // 0009C77C push ebx
    Push(c, c.esi);  // 0009C77D push esi
    Push(c, c.edx);  // 0009C77E push edx
    Push(c, c.eax);  // 0009C77F push eax
    CallAt(c, R32(c.ebp), 0x0009C783);  // 0009C780 call [ebp]
    c.edx = c.esp + 0x10u;  // 0009C783 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0009C787 push edx
    c.eax = c.esp + 0x20u;  // 0009C788 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0009C78C push eax
    c.ecx = c.esi;  // 0009C78D mov ecx, esi
    CallAt(c, 0x00097580, 0x0009C794);  // 0009C78F call 0x00097580
    c.eax = R32(c.esp + 0x1Cu);  // 0009C794 mov eax, [esp+0x1C]
    c.edx = R32(c.esp + 0x10u);  // 0009C798 mov edx, [esp+0x10]
    if (c.eax != c.edx) goto loc_0009C770;  // 0009C79E jnz 0x0009C770
    c.ebp = Pop(c);  // 0009C7A0 pop ebp
    c.ebx = Pop(c);  // 0009C7A1 pop ebx
loc_0009C7A2:
    c.ecx = c.esi;  // 0009C7A2 mov ecx, esi
    CallAt(c, 0x000979D0, 0x0009C7A9);  // 0009C7A4 call 0x000979D0
loc_0009C7A9:
    c.esi = Pop(c);  // 0009C7A9 pop esi
loc_0009C7AA:
    c.edi = Pop(c);  // 0009C7AA pop edi
    c.ecx = Pop(c);  // 0009C7AB pop ecx
    return Ret(c, 0x8);  // 0009C7AC ret 0x08
}

// apsElementList_Add (0009CB00)
// an element added to a list (ecx): by 0x9cb60, or 0x9f570 when the element has +0x14; an element whose type
// (its table's +4) is 'SpDe' becomes the list's +8 (by the second way only when +8 is empty). The element is
// passed by the address of the argument.
void apsElementList_Add(X86Context& c) {
    Push(c, c.ebx);  // 0009CB00 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0009CB01 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx);  // 0009CB05 mov eax, [ebx]
    Push(c, c.esi);  // 0009CB07 push esi
    Push(c, c.edi);  // 0009CB08 push edi
    c.edi = c.ecx;  // 0009CB09 mov edi, ecx
    c.ecx = c.ebx;  // 0009CB0B mov ecx, ebx
    CallAt(c, R32(c.eax + 0x4u), 0x0009CB10);  // 0009CB0D call [eax+0x04]
    c.esi = c.eax;  // 0009CB10 mov esi, eax
    c.eax = R32(c.ebx + 0x14u);  // 0009CB12 mov eax, [ebx+0x14]
    c.esi = c.esi - 0x53704465u;  // 0009CB15 sub esi, 0x53704465
    c.esi = 0u - c.esi;  // 0009CB1B neg esi
    c.esi = (c.esi != 0) ? 0xFFFFFFFFu : 0u;  // 0009CB1D sbb esi, esi
    c.esi = ~c.esi;  // 0009CB1F not esi
    c.esi = c.esi & c.ebx;  // 0009CB21 and esi, ebx
    if (c.eax == 0) {  // 0009CB25 jnz 0x0009CB40
        c.ecx = c.esp + 0x10u;  // 0009CB27 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0009CB2B push ecx
        c.ecx = c.edi;  // 0009CB2C mov ecx, edi
        CallAt(c, 0x0009CB60, 0x0009CB33);  // 0009CB2E call 0x0009CB60
        if (c.esi == 0) goto loc_0009CB5A;  // 0009CB35 jz 0x0009CB5A
        W32(c.edi + 0x8u, c.esi);  // 0009CB37 mov [edi+0x08], esi
        c.edi = Pop(c);  // 0009CB3A pop edi
        c.esi = Pop(c);  // 0009CB3B pop esi
        c.ebx = Pop(c);  // 0009CB3C pop ebx
        return Ret(c, 0x4);  // 0009CB3D ret 0x04
    }
    c.edx = c.esp + 0x10u;  // 0009CB40 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0009CB44 push edx
    c.ecx = c.edi;  // 0009CB45 mov ecx, edi
    CallAt(c, 0x0009F570, 0x0009CB4C);  // 0009CB47 call 0x0009F570
    if (c.esi == 0) goto loc_0009CB5A;  // 0009CB4E jz 0x0009CB5A
    c.eax = R32(c.edi + 0x8u);  // 0009CB50 mov eax, [edi+0x08]
    if (c.eax != 0) goto loc_0009CB5A;  // 0009CB55 jnz 0x0009CB5A
    W32(c.edi + 0x8u, c.esi);  // 0009CB57 mov [edi+0x08], esi
loc_0009CB5A:
    c.edi = Pop(c);  // 0009CB5A pop edi
    c.esi = Pop(c);  // 0009CB5B pop esi
    c.ebx = Pop(c);  // 0009CB5C pop ebx
    return Ret(c, 0x4);  // 0009CB5D ret 0x04
}

// apsPtrVector_PushFront (0009CB60)
// apsPtrVector_PushFront: with room, the pointers are moved up one place and nothing else is done (the value is not
// stored and the count not changed, as in the game); when full, a new block of count + 1 pointers is made with the
// value first and the old ones after it, the old block freed. eax 1, or 0 when the allocation fails
void apsPtrVector_PushFront(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 0009CB60 push esi
    c.esi = c.ecx;  // 0009CB61 mov esi, ecx
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x6u)));  // 0009CB63 mov ax, word ptr [esi+0x06]
    if (int16_t((c.eax & 0xFFFF)) >= int16_t(uint32_t(R16(c.esi + 0x4u)))) goto loc_0009CB97;  // 0009CB6B jnl 0x0009CB97
    if (int16_t((c.eax & 0xFFFF)) <= 0) goto loc_0009CB8E;  // 0009CB70 jle 0x0009CB8E
    c.ecx = R32(c.esi);  // 0009CB72 mov ecx, [esi]
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0009CB74 movsx eax, ax
    c.eax = c.ecx + c.eax * 4;  // 0009CB77 lea eax, [ecx+eax*4]
    if (c.eax == c.ecx) goto loc_0009CB8E;  // 0009CB7C jz 0x0009CB8E
    // 0009CB7E mov edi, edi (filler)
loc_0009CB80:
    c.ecx = R32(c.eax - 0x4u);  // 0009CB80 mov ecx, [eax-0x04]
    W32(c.eax, c.ecx);  // 0009CB83 mov [eax], ecx
    c.ecx = R32(c.esi);  // 0009CB85 mov ecx, [esi]
    c.eax = c.eax + 0xFFFFFFFCu;  // 0009CB87 add eax, 0xFFFFFFFC
    if (c.eax != c.ecx) goto loc_0009CB80;  // 0009CB8C jnz 0x0009CB80
loc_0009CB8E:
    c.eax = 0x1u;  // 0009CB8E mov eax, 0x01
    c.esi = Pop(c);  // 0009CB93 pop esi
    return Ret(c, 0x4);  // 0009CB94 ret 0x04
loc_0009CB97:
    c.ecx = R32(0x8BB760u);  // 0009CB97 mov ecx, [0x008BB760]
    Push(c, c.ebx);  // 0009CB9D push ebx
    c.ebx = R32(0x909948u);  // 0009CB9E mov ebx, [0x00909948]
    Push(c, c.ebp);  // 0009CBA4 push ebp
    c.ebp = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0009CBA5 movsx ebp, ax
    Push(c, c.edi);  // 0009CBA8 push edi
    c.eax = c.ebp + 0x1u;  // 0009CBA9 lea eax, [ebp+0x01]
    Push(c, 0x4u);  // 0009CBAC push 0x04
    c.eax = c.eax << 2u;  // 0009CBAE shl eax, 0x02
    W32(0x909948u, 0x0u);  // 0009CBB1 mov dword ptr [0x00909948], 0x00
    c.edx = R32(c.ecx);  // 0009CBBB mov edx, [ecx]
    Push(c, c.eax);  // 0009CBBD push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0009CBC1);  // 0009CBBE call [edx+0x04]
    c.edi = c.eax;  // 0009CBC1 mov edi, eax
    c.eax = 0u;  // 0009CBC3 xor eax, eax
    ua = c.edi;
    W32(0x909948u, c.ebx);  // 0009CBC7 mov [0x00909948], ebx
    if (ua == 0) goto loc_0009CC3E;  // 0009CBCD jz 0x0009CC3E
    if (int16_t(uint32_t(R16(c.esi + 0x6u))) <= int16_t((c.eax & 0xFFFF))) goto loc_0009CBEB;  // 0009CBD3 jle 0x0009CBEB
    c.ecx = c.edi + 0x4u;  // 0009CBD5 lea ecx, [edi+0x04]
loc_0009CBD8:
    c.edx = R32(c.esi);  // 0009CBD8 mov edx, [esi]
    c.edx = R32(c.edx + c.eax * 4);  // 0009CBDA mov edx, [edx+eax*4]
    W32(c.ecx, c.edx);  // 0009CBDD mov [ecx], edx
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 0009CBDF movsx edx, word ptr [esi+0x06]
    c.eax = c.eax + 1u;  // 0009CBE3 inc eax
    c.ecx = c.ecx + 0x4u;  // 0009CBE4 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_0009CBD8;  // 0009CBE9 jl 0x0009CBD8
loc_0009CBEB:
    if (R32(c.esi) != 0x0u) {  // 0009CBEE jz 0x0009CC20
        c.ebx = R32(0x909948u);  // 0009CBF0 mov ebx, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 0009CBF6 mov ecx, [0x008BB760]
        W32(0x909948u, 0x0u);  // 0009CBFC mov dword ptr [0x00909948], 0x00
        c.edx = R32(c.esi);  // 0009CC06 mov edx, [esi]
        c.eax = R32(c.ecx);  // 0009CC08 mov eax, [ecx]
        Push(c, c.edx);  // 0009CC0A push edx
        CallAt(c, R32(c.eax + 0x8u), 0x0009CC0E);  // 0009CC0B call [eax+0x08]
        c.eax = 0u;  // 0009CC0E xor eax, eax
        W32(0x909948u, c.ebx);  // 0009CC10 mov [0x00909948], ebx
        W32(c.esi, c.eax);  // 0009CC16 mov [esi], eax
        W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 0009CC18 mov word ptr [esi+0x04], ax
        W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 0009CC1C mov word ptr [esi+0x06], ax
    }
    c.eax = c.ebp + 0x1u;  // 0009CC20 lea eax, [ebp+0x01]
    W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 0009CC23 mov word ptr [esi+0x04], ax
    c.eax = R32(c.esp + 0x14u);  // 0009CC27 mov eax, [esp+0x14]
    W16(c.esi + 0x6u, uint16_t((c.ebp & 0xFFFF)));  // 0009CC2B mov word ptr [esi+0x06], bp
    W32(c.esi, c.edi);  // 0009CC2F mov [esi], edi
    c.ecx = R32(c.eax);  // 0009CC31 mov ecx, [eax]
    W32(c.edi, c.ecx);  // 0009CC33 mov [edi], ecx
    W16(c.esi + 0x6u, uint16_t(uint32_t(R16(c.esi + 0x6u)) + 1u));  // 0009CC35 inc word ptr [esi+0x06]
    c.eax = 0x1u;  // 0009CC39 mov eax, 0x01
loc_0009CC3E:
    c.edi = Pop(c);  // 0009CC3E pop edi
    c.ebp = Pop(c);  // 0009CC3F pop ebp
    c.ebx = Pop(c);  // 0009CC40 pop ebx
    c.esi = Pop(c);  // 0009CC41 pop esi
    return Ret(c, 0x4);  // 0009CC42 ret 0x04
}

// FxBuffers_Flip (0009D2F0)
// the effects' draw buffers flipped (index 0x909f2c of two, the current one 0x909f18[i] into 0x909f3c, the counts
// 0x909f38 and 0x909f48 cleared); the buffer in eax
void FxBuffers_Flip(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x909F2Cu);  // 0009D2F0 mov eax, [0x00909F2C]
    c.eax = c.eax + 1u;  // 0009D2F5 inc eax
    c.ecx = 0u;  // 0009D2F6 xor ecx, ecx
    ua = c.eax; ub = 0x2u;
    W32(0x909F2Cu, c.eax);  // 0009D2FB mov [0x00909F2C], eax
    if (int32_t(ua) >= int32_t(ub)) {  // 0009D300 jl 0x0009D309
        c.eax = 0u;  // 0009D302 xor eax, eax
        W32(0x909F2Cu, c.eax);  // 0009D304 mov [0x00909F2C], eax
    }
    c.eax = R32(c.eax * 4 + 0x909F18u);  // 0009D309 mov eax, [eax*4+0x909F18]
    W32(0x909F3Cu, c.eax);  // 0009D310 mov [0x00909F3C], eax
    W32(0x909F38u, c.ecx);  // 0009D315 mov [0x00909F38], ecx
    W32(0x909F48u, c.ecx);  // 0009D31B mov [0x00909F48], ecx
    return Ret(c);  // 0009D321 ret
}

// FxOp_AddToList (0009E6F0)
// an op (ecx) added to the draw list: when its sphere (the fourth argument, copied to a 16-byte aligned local) is in
// view (0x29200 with its radius), a node (0x90 bytes from the frame's buffer 0x9025a8, aligned 16; table `node_table`,
// +0x7c 0, +0x80 the op) set up (0x9ef90, its depth on the x87 stack) and added to the scene (0x9e490); 1, 0 when out
// of view, 2 when the buffer gives no node
void FxOp_AddToList(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0009E6F0 push ebp
    c.ebp = c.esp;  // 0009E6F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009E6F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0009E6F6 sub esp, 0x14
    Push(c, c.ebx);  // 0009E6F9 push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 0009E6FA mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 0009E6FD push esi
    Push(c, c.edi);  // 0009E6FE push edi
    c.edi = c.ecx;  // 0009E6FF mov edi, ecx
    c.eax = c.ebx;  // 0009E701 mov eax, ebx
    c.ecx = R32(c.eax);  // 0009E703 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009E705 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009E708 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009E70C mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0009E70F mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0009E713 mov edx, [eax+0x0C]
    c.eax = R32(c.ebx + 0xCu);  // 0009E716 mov eax, [ebx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0009E719 mov [esp+0x18], ecx
    Push(c, c.eax);  // 0009E71D push eax
    c.ecx = c.esp + 0x14u;  // 0009E71E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0009E722 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0009E723 mov [esp+0x24], edx
    CallAt(c, 0x00029200, 0x0009E72C);  // 0009E727 call 0x00029200
    c.esp = c.esp + 0x8u;  // 0009E72C add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0009E731 jnz 0x0009E73E
        c.eax = 0u;  // 0009E733 xor eax, eax
        c.edi = Pop(c);  // 0009E735 pop edi
        c.esi = Pop(c);  // 0009E736 pop esi
        c.ebx = Pop(c);  // 0009E737 pop ebx
        c.esp = c.ebp;  // 0009E738 mov esp, ebp
        c.ebp = Pop(c);  // 0009E73A pop ebp
        return Ret(c, 0x18);  // 0009E73B ret 0x18
    }
    c.esi = R32(0x9025A8u);  // 0009E73E mov esi, [0x009025A8]
    c.esi = c.esi + 0xFu;  // 0009E744 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 0009E747 and esi, 0xFFFFFFF0
    ua = c.esi;
    c.edx = c.esi + 0x90u;  // 0009E74A lea edx, [esi+0x90]
    W32(0x9025A8u, c.edx);  // 0009E750 mov [0x009025A8], edx
    if (ua != 0) {  // 0009E756 jz 0x0009E7A7
        c.eax = R32(c.ebp + 0x1Cu);  // 0009E758 mov eax, [ebp+0x1C]
        c.ecx = R32(c.ebp + 0x18u);  // 0009E75B mov ecx, [ebp+0x18]
        c.edx = R32(c.ebp + 0x10u);  // 0009E75E mov edx, [ebp+0x10]
        Push(c, c.eax);  // 0009E761 push eax
        c.eax = R32(c.ebp + 0xCu);  // 0009E762 mov eax, [ebp+0x0C]
        Push(c, c.ecx);  // 0009E765 push ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0009E766 mov ecx, [ebp+0x08]
        Push(c, c.ebx);  // 0009E769 push ebx
        Push(c, c.edx);  // 0009E76A push edx
        Push(c, c.eax);  // 0009E76B push eax
        Push(c, c.ecx);  // 0009E76C push ecx
        W32(c.esi + 0x7Cu, 0x0u);  // 0009E76D mov dword ptr [esi+0x7C], 0x00
        W32(c.esi, 0x7C75C4u);  // 0009E774 mov dword ptr [esi], 0x7C75C4
        Push(c, c.esi);  // 0009E77A push esi
        c.ecx = c.edi;  // 0009E77B mov ecx, edi
        W32(c.esi + 0x80u, c.edi);  // 0009E77D mov [esi+0x80], edi
        CallAt(c, 0x0009EF90, 0x0009E788);  // 0009E783 call 0x0009EF90
        FstpF(c, c.esp + 0xCu);  // 0009E788 fstp [esp+0x0C]
        c.edx = R32(c.esp + 0xCu);  // 0009E78C mov edx, [esp+0x0C]
        Push(c, c.edx);  // 0009E790 push edx
        Push(c, c.esi);  // 0009E791 push esi
        c.ecx = c.edi;  // 0009E792 mov ecx, edi
        CallAt(c, 0x0009E490, 0x0009E799);  // 0009E794 call 0x0009E490
        c.eax = 0x1u;  // 0009E799 mov eax, 0x01
        c.edi = Pop(c);  // 0009E79E pop edi
        c.esi = Pop(c);  // 0009E79F pop esi
        c.ebx = Pop(c);  // 0009E7A0 pop ebx
        c.esp = c.ebp;  // 0009E7A1 mov esp, ebp
        c.ebp = Pop(c);  // 0009E7A3 pop ebp
        return Ret(c, 0x18);  // 0009E7A4 ret 0x18
    }
    c.edi = Pop(c);  // 0009E7A7 pop edi
    c.esi = Pop(c);  // 0009E7A8 pop esi
    c.eax = 0x2u;  // 0009E7A9 mov eax, 0x02
    c.ebx = Pop(c);  // 0009E7AE pop ebx
    c.esp = c.ebp;  // 0009E7AF mov esp, ebp
    c.ebp = Pop(c);  // 0009E7B1 pop ebp
    return Ret(c, 0x18);  // 0009E7B2 ret 0x18
}

// FxOp_AddToList_0009E830 (0009E830)
// an op (ecx) added to the draw list: when its sphere (the fourth argument, copied to a 16-byte aligned local) is in
// view (0x29200 with its radius), a node (0x90 bytes from the frame's buffer 0x9025a8, aligned 16; table `node_table`,
// +0x7c 0, +0x80 the op) set up (0x9ef90, its depth on the x87 stack) and added to the scene (0x9e490); 1, 0 when out
// of view, 2 when the buffer gives no node
void FxOp_AddToList_0009E830(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0009E830 push ebp
    c.ebp = c.esp;  // 0009E831 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009E833 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0009E836 sub esp, 0x14
    Push(c, c.ebx);  // 0009E839 push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 0009E83A mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 0009E83D push esi
    Push(c, c.edi);  // 0009E83E push edi
    c.edi = c.ecx;  // 0009E83F mov edi, ecx
    c.eax = c.ebx;  // 0009E841 mov eax, ebx
    c.ecx = R32(c.eax);  // 0009E843 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009E845 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009E848 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009E84C mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0009E84F mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0009E853 mov edx, [eax+0x0C]
    c.eax = R32(c.ebx + 0xCu);  // 0009E856 mov eax, [ebx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0009E859 mov [esp+0x18], ecx
    Push(c, c.eax);  // 0009E85D push eax
    c.ecx = c.esp + 0x14u;  // 0009E85E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0009E862 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0009E863 mov [esp+0x24], edx
    CallAt(c, 0x00029200, 0x0009E86C);  // 0009E867 call 0x00029200
    c.esp = c.esp + 0x8u;  // 0009E86C add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0009E871 jnz 0x0009E87E
        c.eax = 0u;  // 0009E873 xor eax, eax
        c.edi = Pop(c);  // 0009E875 pop edi
        c.esi = Pop(c);  // 0009E876 pop esi
        c.ebx = Pop(c);  // 0009E877 pop ebx
        c.esp = c.ebp;  // 0009E878 mov esp, ebp
        c.ebp = Pop(c);  // 0009E87A pop ebp
        return Ret(c, 0x18);  // 0009E87B ret 0x18
    }
    c.esi = R32(0x9025A8u);  // 0009E87E mov esi, [0x009025A8]
    c.esi = c.esi + 0xFu;  // 0009E884 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 0009E887 and esi, 0xFFFFFFF0
    ua = c.esi;
    c.edx = c.esi + 0x90u;  // 0009E88A lea edx, [esi+0x90]
    W32(0x9025A8u, c.edx);  // 0009E890 mov [0x009025A8], edx
    if (ua != 0) {  // 0009E896 jz 0x0009E8E7
        c.eax = R32(c.ebp + 0x1Cu);  // 0009E898 mov eax, [ebp+0x1C]
        c.ecx = R32(c.ebp + 0x18u);  // 0009E89B mov ecx, [ebp+0x18]
        c.edx = R32(c.ebp + 0x10u);  // 0009E89E mov edx, [ebp+0x10]
        Push(c, c.eax);  // 0009E8A1 push eax
        c.eax = R32(c.ebp + 0xCu);  // 0009E8A2 mov eax, [ebp+0x0C]
        Push(c, c.ecx);  // 0009E8A5 push ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0009E8A6 mov ecx, [ebp+0x08]
        Push(c, c.ebx);  // 0009E8A9 push ebx
        Push(c, c.edx);  // 0009E8AA push edx
        Push(c, c.eax);  // 0009E8AB push eax
        Push(c, c.ecx);  // 0009E8AC push ecx
        W32(c.esi + 0x7Cu, 0x0u);  // 0009E8AD mov dword ptr [esi+0x7C], 0x00
        W32(c.esi, 0x7C783Cu);  // 0009E8B4 mov dword ptr [esi], 0x7C783C
        Push(c, c.esi);  // 0009E8BA push esi
        c.ecx = c.edi;  // 0009E8BB mov ecx, edi
        W32(c.esi + 0x80u, c.edi);  // 0009E8BD mov [esi+0x80], edi
        CallAt(c, 0x0009EF90, 0x0009E8C8);  // 0009E8C3 call 0x0009EF90
        FstpF(c, c.esp + 0xCu);  // 0009E8C8 fstp [esp+0x0C]
        c.edx = R32(c.esp + 0xCu);  // 0009E8CC mov edx, [esp+0x0C]
        Push(c, c.edx);  // 0009E8D0 push edx
        Push(c, c.esi);  // 0009E8D1 push esi
        c.ecx = c.edi;  // 0009E8D2 mov ecx, edi
        CallAt(c, 0x0009E490, 0x0009E8D9);  // 0009E8D4 call 0x0009E490
        c.eax = 0x1u;  // 0009E8D9 mov eax, 0x01
        c.edi = Pop(c);  // 0009E8DE pop edi
        c.esi = Pop(c);  // 0009E8DF pop esi
        c.ebx = Pop(c);  // 0009E8E0 pop ebx
        c.esp = c.ebp;  // 0009E8E1 mov esp, ebp
        c.ebp = Pop(c);  // 0009E8E3 pop ebp
        return Ret(c, 0x18);  // 0009E8E4 ret 0x18
    }
    c.edi = Pop(c);  // 0009E8E7 pop edi
    c.esi = Pop(c);  // 0009E8E8 pop esi
    c.eax = 0x2u;  // 0009E8E9 mov eax, 0x02
    c.ebx = Pop(c);  // 0009E8EE pop ebx
    c.esp = c.ebp;  // 0009E8EF mov esp, ebp
    c.ebp = Pop(c);  // 0009E8F1 pop ebp
    return Ret(c, 0x18);  // 0009E8F2 ret 0x18
}

// FxOp_AddToList_0009E970 (0009E970)
// an op (ecx) added to the draw list: when its sphere (the fourth argument, copied to a 16-byte aligned local) is in
// view (0x29200 with its radius), a node (0x90 bytes from the frame's buffer 0x9025a8, aligned 16; table `node_table`,
// +0x7c 0, +0x80 the op) set up (0x9ef90, its depth on the x87 stack) and added to the scene (0x9e490); 1, 0 when out
// of view, 2 when the buffer gives no node
void FxOp_AddToList_0009E970(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0009E970 push ebp
    c.ebp = c.esp;  // 0009E971 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009E973 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0009E976 sub esp, 0x14
    Push(c, c.ebx);  // 0009E979 push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 0009E97A mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 0009E97D push esi
    Push(c, c.edi);  // 0009E97E push edi
    c.edi = c.ecx;  // 0009E97F mov edi, ecx
    c.eax = c.ebx;  // 0009E981 mov eax, ebx
    c.ecx = R32(c.eax);  // 0009E983 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009E985 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009E988 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009E98C mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0009E98F mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0009E993 mov edx, [eax+0x0C]
    c.eax = R32(c.ebx + 0xCu);  // 0009E996 mov eax, [ebx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0009E999 mov [esp+0x18], ecx
    Push(c, c.eax);  // 0009E99D push eax
    c.ecx = c.esp + 0x14u;  // 0009E99E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0009E9A2 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0009E9A3 mov [esp+0x24], edx
    CallAt(c, 0x00029200, 0x0009E9AC);  // 0009E9A7 call 0x00029200
    c.esp = c.esp + 0x8u;  // 0009E9AC add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0009E9B1 jnz 0x0009E9BE
        c.eax = 0u;  // 0009E9B3 xor eax, eax
        c.edi = Pop(c);  // 0009E9B5 pop edi
        c.esi = Pop(c);  // 0009E9B6 pop esi
        c.ebx = Pop(c);  // 0009E9B7 pop ebx
        c.esp = c.ebp;  // 0009E9B8 mov esp, ebp
        c.ebp = Pop(c);  // 0009E9BA pop ebp
        return Ret(c, 0x18);  // 0009E9BB ret 0x18
    }
    c.esi = R32(0x9025A8u);  // 0009E9BE mov esi, [0x009025A8]
    c.esi = c.esi + 0xFu;  // 0009E9C4 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 0009E9C7 and esi, 0xFFFFFFF0
    ua = c.esi;
    c.edx = c.esi + 0x90u;  // 0009E9CA lea edx, [esi+0x90]
    W32(0x9025A8u, c.edx);  // 0009E9D0 mov [0x009025A8], edx
    if (ua != 0) {  // 0009E9D6 jz 0x0009EA27
        c.eax = R32(c.ebp + 0x1Cu);  // 0009E9D8 mov eax, [ebp+0x1C]
        c.ecx = R32(c.ebp + 0x18u);  // 0009E9DB mov ecx, [ebp+0x18]
        c.edx = R32(c.ebp + 0x10u);  // 0009E9DE mov edx, [ebp+0x10]
        Push(c, c.eax);  // 0009E9E1 push eax
        c.eax = R32(c.ebp + 0xCu);  // 0009E9E2 mov eax, [ebp+0x0C]
        Push(c, c.ecx);  // 0009E9E5 push ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0009E9E6 mov ecx, [ebp+0x08]
        Push(c, c.ebx);  // 0009E9E9 push ebx
        Push(c, c.edx);  // 0009E9EA push edx
        Push(c, c.eax);  // 0009E9EB push eax
        Push(c, c.ecx);  // 0009E9EC push ecx
        W32(c.esi + 0x7Cu, 0x0u);  // 0009E9ED mov dword ptr [esi+0x7C], 0x00
        W32(c.esi, 0x7C7ABCu);  // 0009E9F4 mov dword ptr [esi], 0x7C7ABC
        Push(c, c.esi);  // 0009E9FA push esi
        c.ecx = c.edi;  // 0009E9FB mov ecx, edi
        W32(c.esi + 0x80u, c.edi);  // 0009E9FD mov [esi+0x80], edi
        CallAt(c, 0x0009EF90, 0x0009EA08);  // 0009EA03 call 0x0009EF90
        FstpF(c, c.esp + 0xCu);  // 0009EA08 fstp [esp+0x0C]
        c.edx = R32(c.esp + 0xCu);  // 0009EA0C mov edx, [esp+0x0C]
        Push(c, c.edx);  // 0009EA10 push edx
        Push(c, c.esi);  // 0009EA11 push esi
        c.ecx = c.edi;  // 0009EA12 mov ecx, edi
        CallAt(c, 0x0009E490, 0x0009EA19);  // 0009EA14 call 0x0009E490
        c.eax = 0x1u;  // 0009EA19 mov eax, 0x01
        c.edi = Pop(c);  // 0009EA1E pop edi
        c.esi = Pop(c);  // 0009EA1F pop esi
        c.ebx = Pop(c);  // 0009EA20 pop ebx
        c.esp = c.ebp;  // 0009EA21 mov esp, ebp
        c.ebp = Pop(c);  // 0009EA23 pop ebp
        return Ret(c, 0x18);  // 0009EA24 ret 0x18
    }
    c.edi = Pop(c);  // 0009EA27 pop edi
    c.esi = Pop(c);  // 0009EA28 pop esi
    c.eax = 0x2u;  // 0009EA29 mov eax, 0x02
    c.ebx = Pop(c);  // 0009EA2E pop ebx
    c.esp = c.ebp;  // 0009EA2F mov esp, ebp
    c.ebp = Pop(c);  // 0009EA31 pop ebp
    return Ret(c, 0x18);  // 0009EA32 ret 0x18
}

// WeaponModel_GetDObjHandle (00278E30)
// the DObj handle of a weapon's model (cg_weaponInfo 0x00975fa8, 0xc4 bytes each: +0x00 the weapon's model data, its
// handle at +0x8c) into out; 0 for a weapon without one. ecx: the handle (the caller hands eax and ecx on as they are)
void WeaponModel_GetDObjHandle(X86Context& c) {
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0xC4u));  // 00278E30 imul ecx, ecx, 0xC4
    c.ecx = R32(c.ecx + 0x975FA8u);  // 00278E36 mov ecx, [ecx+0x975FA8]
    if (c.ecx == 0) {  // 00278E3E jnz 0x00278E43
        W32(c.eax, c.ecx);  // 00278E40 mov [eax], ecx
        return Ret(c);  // 00278E42 ret
    }
    c.ecx = R32(c.ecx + 0x8Cu);  // 00278E43 mov ecx, [ecx+0x8C]
    W32(c.eax, c.ecx);  // 00278E49 mov [eax], ecx
    return Ret(c);  // 00278E4B ret
}

// FX_StopEffectById (00296AB0)
// the first effect in a list (ecx: count +0, effects from +4) with the id (+0x4c, eax) stopped: each of its
// components (count +0, from +4) told to stop (its table's +0xc); eax the effect's component count as last read,
// or the list's count when none has the id
void FX_StopEffectById(X86Context& c) {
    Push(c, c.esi);  // 00296AB0 push esi
    c.esi = c.ecx;  // 00296AB1 mov esi, ecx
    c.ecx = R32(c.esi);  // 00296AB3 mov ecx, [esi]
    Push(c, c.edi);  // 00296AB5 push edi
    c.edi = c.eax;  // 00296AB6 mov edi, eax
    c.eax = 0u;  // 00296AB8 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_00296AF6;  // 00296ABC jbe 0x00296AF6
    Push(c, c.ebx);  // 00296ABE push ebx
    c.edx = c.esi + 0x4u;  // 00296ABF lea edx, [esi+0x04]
loc_00296AC2:
    c.ebx = R32(c.edx);  // 00296AC2 mov ebx, [edx]
    if (R32(c.ebx + 0x4Cu) != c.edi) {  // 00296AC7 jz 0x00296AD5
        c.eax = c.eax + 1u;  // 00296AC9 inc eax
        c.edx = c.edx + 0x4u;  // 00296ACA add edx, 0x04
        if (c.eax < c.ecx) goto loc_00296AC2;  // 00296ACF jb 0x00296AC2
        c.ebx = Pop(c);  // 00296AD1 pop ebx
        c.edi = Pop(c);  // 00296AD2 pop edi
        c.esi = Pop(c);  // 00296AD3 pop esi
        return Ret(c);  // 00296AD4 ret
    }
    c.ebx = R32(c.esi + c.eax * 4 + 0x4u);  // 00296AD5 mov ebx, [esi+eax*4+0x04]
    c.eax = R32(c.ebx);  // 00296AD9 mov eax, [ebx]
    c.esi = 0u;  // 00296ADB xor esi, esi
    if (int32_t(c.eax) == 0) goto loc_00296AF5;  // 00296ADF jbe 0x00296AF5
    c.edi = c.ebx + 0x4u;  // 00296AE1 lea edi, [ebx+0x04]
loc_00296AE4:
    c.ecx = R32(c.edi);  // 00296AE4 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 00296AE6 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0xCu), 0x00296AEB);  // 00296AE8 call [eax+0x0C]
    c.eax = R32(c.ebx);  // 00296AEB mov eax, [ebx]
    c.esi = c.esi + 1u;  // 00296AED inc esi
    c.edi = c.edi + 0x4u;  // 00296AEE add edi, 0x04
    if (c.esi < c.eax) goto loc_00296AE4;  // 00296AF3 jb 0x00296AE4
loc_00296AF5:
    c.ebx = Pop(c);  // 00296AF5 pop ebx
loc_00296AF6:
    c.edi = Pop(c);  // 00296AF6 pop edi
    c.esi = Pop(c);  // 00296AF7 pop esi
    return Ret(c);  // 00296AF8 ret
}

// FX_CallComponentsById (00296B00)
// every effect in a list with the id (+0x4c) has each of its components called through their table (+0x14 with
// one argument, or +8 with two); the two locals keep the index and the place in the list; eax the list
void FX_CallComponentsById(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00296B00 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 00296B03 mov eax, [esp+0x0C]
    ua = R32(c.eax); ub = 0x0u;
    W32(c.esp + 0x4u, 0x0u);  // 00296B0A mov dword ptr [esp+0x04], 0x00
    if (ua <= ub) goto loc_00296B74;  // 00296B12 jbe 0x00296B74
    Push(c, c.ebx);  // 00296B14 push ebx
    Push(c, c.ebp);  // 00296B15 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 00296B16 mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 00296B1A push esi
    c.ecx = c.eax + 0x4u;  // 00296B1B lea ecx, [eax+0x04]
    Push(c, c.edi);  // 00296B1E push edi
    W32(c.esp + 0x10u, c.ecx);  // 00296B1F mov [esp+0x10], ecx
loc_00296B23:
    c.edx = R32(c.esp + 0x10u);  // 00296B23 mov edx, [esp+0x10]
    c.ebx = R32(c.edx);  // 00296B27 mov ebx, [edx]
    c.ecx = R32(c.esp + 0x20u);  // 00296B29 mov ecx, [esp+0x20]
    if (R32(c.ebx + 0x4Cu) != c.ecx) goto loc_00296B56;  // 00296B30 jnz 0x00296B56
    c.ecx = R32(c.ebx);  // 00296B32 mov ecx, [ebx]
    c.esi = 0u;  // 00296B34 xor esi, esi
    if (int32_t(c.ecx) == 0) goto loc_00296B56;  // 00296B38 jbe 0x00296B56
    c.edi = c.ebx + 0x4u;  // 00296B3A lea edi, [ebx+0x04]
    // 00296B3D lea ecx, [ecx] (filler)
loc_00296B40:
    c.ecx = R32(c.edi);  // 00296B40 mov ecx, [edi]
    c.edx = R32(c.ecx);  // 00296B42 mov edx, [ecx]
    Push(c, c.ebp);  // 00296B44 push ebp
    CallAt(c, R32(c.edx + 0x14u), 0x00296B48);  // 00296B45 call [edx+0x14]
    c.eax = R32(c.ebx);  // 00296B48 mov eax, [ebx]
    c.esi = c.esi + 1u;  // 00296B4A inc esi
    c.edi = c.edi + 0x4u;  // 00296B4B add edi, 0x04
    if (c.esi < c.eax) goto loc_00296B40;  // 00296B50 jb 0x00296B40
    c.eax = R32(c.esp + 0x1Cu);  // 00296B52 mov eax, [esp+0x1C]
loc_00296B56:
    c.ecx = R32(c.esp + 0x14u);  // 00296B56 mov ecx, [esp+0x14]
    c.esi = R32(c.esp + 0x10u);  // 00296B5A mov esi, [esp+0x10]
    c.edx = R32(c.eax);  // 00296B5E mov edx, [eax]
    c.ecx = c.ecx + 1u;  // 00296B60 inc ecx
    c.esi = c.esi + 0x4u;  // 00296B61 add esi, 0x04
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x14u, c.ecx);  // 00296B66 mov [esp+0x14], ecx
    W32(c.esp + 0x10u, c.esi);  // 00296B6A mov [esp+0x10], esi
    if (ua < ub) goto loc_00296B23;  // 00296B6E jb 0x00296B23
    c.edi = Pop(c);  // 00296B70 pop edi
    c.esi = Pop(c);  // 00296B71 pop esi
    c.ebp = Pop(c);  // 00296B72 pop ebp
    c.ebx = Pop(c);  // 00296B73 pop ebx
loc_00296B74:
    c.esp = c.esp + 0x8u;  // 00296B74 add esp, 0x08
    return Ret(c, 0xC);  // 00296B77 ret 0x0C
}

// FX_UpdateFadingComponents (00296C00)
// the fading components of a list (edi: +0x808, count +0x804) updated (their table's +4 with the argument) and,
// once faded out (flag 1 of +0x2a and the fade +0x1c under 0x83eb4c), deleted (their table's +0, flags 1) and
// replaced by the last one; eax the count
void FX_UpdateFadingComponents(X86Context& c) {
    c.eax = R32(c.edi + 0x804u);  // 00296C00 mov eax, [edi+0x804]
    Push(c, c.ebp);  // 00296C06 push ebp
    c.ebp = 0u;  // 00296C07 xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_00296C83;  // 00296C0B jbe 0x00296C83
    Push(c, c.ebx);  // 00296C0D push ebx
    Push(c, c.esi);  // 00296C0E push esi
    c.esi = c.edi + 0x808u;  // 00296C0F lea esi, [edi+0x808]
    c.ebx = 0x1u;  // 00296C15 mov ebx, 0x01
    // 00296C1A lea ebx, [ebx] (filler)
loc_00296C20:
    c.ecx = R32(c.esi);  // 00296C20 mov ecx, [esi]
    if ((uint32_t(R8(c.ecx + 0x2Au)) & (c.ebx & 0xFF)) == 0) goto loc_00296C73;  // 00296C25 jz 0x00296C73
    c.edx = R32(c.esp + 0x10u);  // 00296C27 mov edx, [esp+0x10]
    c.eax = R32(c.ecx);  // 00296C2B mov eax, [ecx]
    Push(c, c.edx);  // 00296C2D push edx
    CallAt(c, R32(c.eax + 0x4u), 0x00296C31);  // 00296C2E call [eax+0x04]
    c.ecx = R32(c.esi);  // 00296C31 mov ecx, [esi]
    if ((uint32_t(R8(c.ecx + 0x2Au)) & (c.ebx & 0xFF)) == 0) goto loc_00296C73;  // 00296C36 jz 0x00296C73
    LoadSS(c, 0, R32(0x83EB4Cu));  // 00296C38 movss xmm0, dword ptr [0x0083EB4C]
    if (!(c.xmm[0].f[0] > F(c.ecx + 0x1Cu))) goto loc_00296C73;  // 00296C44 jbe 0x00296C73
    if (c.ecx != 0) {  // 00296C48 jz 0x00296C4F
        c.eax = R32(c.ecx);  // 00296C4A mov eax, [ecx]
        Push(c, c.ebx);  // 00296C4C push ebx
        CallAt(c, R32(c.eax), 0x00296C4F);  // 00296C4D call [eax]
    }
    c.ecx = R32(c.edi + 0x804u);  // 00296C4F mov ecx, [edi+0x804]
    c.edx = R32(c.edi + c.ecx * 4 + 0x804u);  // 00296C55 mov edx, [edi+ecx*4+0x804]
    W32(c.esi, c.edx);  // 00296C5C mov [esi], edx
    c.eax = R32(c.edi + 0x804u);  // 00296C5E mov eax, [edi+0x804]
    if (c.eax != 0) {  // 00296C66 jz 0x00296C6F
        c.eax = c.eax - 1u;  // 00296C68 dec eax
        W32(c.edi + 0x804u, c.eax);  // 00296C69 mov [edi+0x804], eax
    }
    c.ebp = c.ebp - 1u;  // 00296C6F dec ebp
    c.esi = c.esi - 0x4u;  // 00296C70 sub esi, 0x04
loc_00296C73:
    c.eax = R32(c.edi + 0x804u);  // 00296C73 mov eax, [edi+0x804]
    c.ebp = c.ebp + 1u;  // 00296C79 inc ebp
    c.esi = c.esi + 0x4u;  // 00296C7A add esi, 0x04
    if (c.ebp < c.eax) goto loc_00296C20;  // 00296C7F jb 0x00296C20
    c.esi = Pop(c);  // 00296C81 pop esi
    c.ebx = Pop(c);  // 00296C82 pop ebx
loc_00296C83:
    c.ebp = Pop(c);  // 00296C83 pop ebp
    return Ret(c, 0x4);  // 00296C84 ret 0x04
}

// FX_FreeEffectComponents (00296D10)
// an effect's components (count +0, from +4) let go: those to be recycled (bit 3 of +0x10) told so (their table's
// +0x1c with 0x40000000) and kept in the recycle list of 0x95f5b4 (+0x808, count +0x804, at most 64), the others
// deleted (their table's +0, flags 1); eax the count
void FX_FreeEffectComponents(X86Context& c) {
    Push(c, c.ebx);  // 00296D10 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00296D11 mov ebx, [esp+0x08]
    c.eax = R32(c.ebx);  // 00296D15 mov eax, [ebx]
    Push(c, c.ebp);  // 00296D17 push ebp
    c.ebp = 0u;  // 00296D18 xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_00296D77;  // 00296D1C jbe 0x00296D77
    Push(c, c.esi);  // 00296D1E push esi
    c.ebx = c.ebx + 0x4u;  // 00296D1F add ebx, 0x04
    Push(c, c.edi);  // 00296D22 push edi
loc_00296D23:
    c.esi = R32(c.ebx);  // 00296D23 mov esi, [ebx]
    c.eax = R32(c.esi + 0x10u);  // 00296D25 mov eax, [esi+0x10]
    c.eax = c.eax >> 3u;  // 00296D28 shr eax, 0x03
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00296D2D jz 0x00296D5B
        c.edx = R32(c.esi);  // 00296D2F mov edx, [esi]
        c.edi = R32(0x95F5B4u);  // 00296D31 mov edi, [0x0095F5B4]
        Push(c, 0x40000000u);  // 00296D37 push 0x40000000
        c.ecx = c.esi;  // 00296D3C mov ecx, esi
        CallAt(c, R32(c.edx + 0x1Cu), 0x00296D41);  // 00296D3E call [edx+0x1C]
        c.eax = R32(c.edi + 0x804u);  // 00296D41 mov eax, [edi+0x804]
        if (int32_t(c.eax) >= int32_t(0x40u)) goto loc_00296D67;  // 00296D4A jnl 0x00296D67
        W32(c.edi + c.eax * 4 + 0x808u, c.esi);  // 00296D4C mov [edi+eax*4+0x808], esi
        W32(c.edi + 0x804u, R32(c.edi + 0x804u) + 1u);  // 00296D53 inc [edi+0x804]
        goto loc_00296D67;  // 00296D59 jmp 0x00296D67
    }
    if (c.esi == 0) goto loc_00296D67;  // 00296D5D jz 0x00296D67
    c.eax = R32(c.esi);  // 00296D5F mov eax, [esi]
    Push(c, 0x1u);  // 00296D61 push 0x01
    c.ecx = c.esi;  // 00296D63 mov ecx, esi
    CallAt(c, R32(c.eax), 0x00296D67);  // 00296D65 call [eax]
loc_00296D67:
    c.ecx = R32(c.esp + 0x14u);  // 00296D67 mov ecx, [esp+0x14]
    c.eax = R32(c.ecx);  // 00296D6B mov eax, [ecx]
    c.ebp = c.ebp + 1u;  // 00296D6D inc ebp
    c.ebx = c.ebx + 0x4u;  // 00296D6E add ebx, 0x04
    if (c.ebp < c.eax) goto loc_00296D23;  // 00296D73 jb 0x00296D23
    c.edi = Pop(c);  // 00296D75 pop edi
    c.esi = Pop(c);  // 00296D76 pop esi
loc_00296D77:
    c.ebp = Pop(c);  // 00296D77 pop ebp
    c.ebx = Pop(c);  // 00296D78 pop ebx
    return Ret(c, 0x4);  // 00296D79 ret 0x04
}

// FxSoundComponent_IsBusy (002986E0)
void FxSoundComponent_IsBusy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x2Au)));  // 002986E0 mov al, byte ptr [ecx+0x2A]
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 002986E3 shr al, 0x01
    ua = (c.eax & 0xFF); ub = 0x1u;
    Push(c, c.esi);  // 002986E7 push esi
    if ((ua & ub) == 0) goto loc_0029874B;  // 002986E8 jz 0x0029874B
    c.ecx = R32(c.ecx + 0x64u);  // 002986EA mov ecx, [ecx+0x64]
    c.eax = c.ecx;  // 002986ED mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002986EF and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029874B;  // 002986F9 jnl 0x0029874B
    c.esi = R32(c.eax * 8 + 0x962864u);  // 002986FB mov esi, [eax*8+0x962864]
    c.edx = c.ecx;  // 00298702 mov edx, ecx
    c.edx = c.edx >> 12u;  // 00298704 shr edx, 0x0C
    if (c.edx != c.esi) goto loc_0029874B;  // 00298709 jnz 0x0029874B
    c.edx = R32(c.eax * 8 + 0x962860u);  // 0029870B mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_0029874B;  // 00298714 jz 0x0029874B
    c.eax = c.ecx;  // 00298716 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00298718 and eax, 0xFFF
    c.esi = 0u;  // 0029871D xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_0029873B;  // 00298724 jnl 0x0029873B
    c.edx = R32(c.eax * 8 + 0x962864u);  // 00298726 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 0029872D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0029873B;  // 00298732 jnz 0x0029873B
    c.esi = R32(c.eax * 8 + 0x962860u);  // 00298734 mov esi, [eax*8+0x962860]
loc_0029873B:
    CallAt(c, 0x002B6C80, 0x00298740);  // 0029873B call 0x002B6C80
    if ((c.eax & 0xFF) == 0) goto loc_0029874B;  // 00298742 jz 0x0029874B
    c.eax = 0x1u;  // 00298744 mov eax, 0x01
    c.esi = Pop(c);  // 00298749 pop esi
    return Ret(c);  // 0029874A ret
loc_0029874B:
    c.eax = 0u;  // 0029874B xor eax, eax
    c.esi = Pop(c);  // 0029874D pop esi
    return Ret(c);  // 0029874E ret
}

// FxSoundComponent_IsState3 (00298750): (sound vtable +0x28): 1 without a live channel, 0 without a voice, else
// voice state 3.
void FxSoundComponent_IsState3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.ecx + 0x64u);  // 00298750 mov ecx, [ecx+0x64]
    c.eax = c.ecx;  // 00298753 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00298755 and eax, 0xFFF
    ua = c.eax; ub = 0x200u;
    Push(c, c.esi);  // 0029875F push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002987BE;  // 00298760 jnl 0x002987BE
    c.esi = R32(c.eax * 8 + 0x962864u);  // 00298762 mov esi, [eax*8+0x962864]
    c.edx = c.ecx;  // 00298769 mov edx, ecx
    c.edx = c.edx >> 12u;  // 0029876B shr edx, 0x0C
    if (c.edx != c.esi) goto loc_002987BE;  // 00298770 jnz 0x002987BE
    c.eax = R32(c.eax * 8 + 0x962860u);  // 00298772 mov eax, [eax*8+0x962860]
    if (c.eax == 0) goto loc_002987BE;  // 0029877B jz 0x002987BE
    c.eax = c.ecx;  // 0029877D mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0029877F and eax, 0xFFF
    c.edx = 0u;  // 00298784 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002987A2;  // 0029878B jnl 0x002987A2
    c.esi = R32(c.eax * 8 + 0x962864u);  // 0029878D mov esi, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 00298794 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_002987A2;  // 00298799 jnz 0x002987A2
    c.edx = R32(c.eax * 8 + 0x962860u);  // 0029879B mov edx, [eax*8+0x962860]
loc_002987A2:
    c.edx = R32(c.edx);  // 002987A2 mov edx, [edx]
    if (c.edx == 0xFFFFFFFFu) {  // 002987A7 jnz 0x002987AD
        SetLow8(c.eax, 0u);  // 002987A9 xor al, al
        c.esi = Pop(c);  // 002987AB pop esi
        return Ret(c);  // 002987AC ret
    }
    Push(c, c.edx);  // 002987AD push edx
    CallAt(c, 0x000C4400, 0x002987B3);  // 002987AE call 0x000C4400
    c.esp = c.esp + 0x4u;  // 002987B3 add esp, 0x04
    SetLow8(c.eax, (c.eax == 0x3u) ? 1u : 0u);  // 002987B9 setz al
    c.esi = Pop(c);  // 002987BC pop esi
    return Ret(c);  // 002987BD ret
loc_002987BE:
    SetLow8(c.eax, 0x1u);  // 002987BE mov al, 0x01
    c.esi = Pop(c);  // 002987C0 pop esi
    return Ret(c);  // 002987C1 ret
}

// FxComponent_Init (002987D0): the component (eax) given vtable 0x837624, edx at +8, the two arguments at +0xC and
// +0x10, xmm0 at +0x20, the rest zero (ret 8) (in: EAX, EDX, XMM0)
void FxComponent_Init(X86Context& c) {
    c.ecx = 0u;  // 002987D0 xor ecx, ecx
    W32(c.eax, 0x837624u);  // 002987D2 mov dword ptr [eax], 0x837624
    W32(c.eax + 0xCu, c.ecx);  // 002987D8 mov [eax+0x0C], ecx
    W16(c.eax + 0x2Au, uint16_t((c.ecx & 0xFFFF)));  // 002987DB mov word ptr [eax+0x2A], cx
    W32(c.eax + 0x8u, c.edx);  // 002987DF mov [eax+0x08], edx
    c.edx = R32(c.esp + 0x4u);  // 002987E2 mov edx, [esp+0x04]
    W32(c.eax + 0xCu, c.edx);  // 002987E6 mov [eax+0x0C], edx
    c.edx = R32(c.esp + 0x8u);  // 002987E9 mov edx, [esp+0x08]
    W32(c.eax + 0x20u, c.xmm[0].u[0]);  // 002987ED movss [eax+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 002987F2 xorps xmm0, xmm0
    W32(c.eax + 0x10u, c.edx);  // 002987F5 mov [eax+0x10], edx
    W32(c.eax + 0x14u, c.ecx);  // 002987F8 mov [eax+0x14], ecx
    W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 002987FB movss [eax+0x24], xmm0
    W16(c.eax + 0x28u, uint16_t((c.ecx & 0xFFFF)));  // 00298800 mov word ptr [eax+0x28], cx
    W32(c.eax + 0x4u, c.ecx);  // 00298804 mov [eax+0x04], ecx
    W16(c.eax + 0x2Au, uint16_t((c.ecx & 0xFFFF)));  // 00298807 mov word ptr [eax+0x2A], cx
    return Ret(c, 0x8);  // 0029880B ret 0x08
}

// Rumble_SetScale (00298BA0)
// a rumble's (edx) two lists (+8 and +0x18, each a head and an end marker after it) searched for the entry with
// the id (+8); its scale (+0x10) set to xmm0. The walk stops before an entry with no next one.
void Rumble_SetScale(X86Context& c) {
    Push(c, c.ebx);  // 00298BA0 push ebx
    Push(c, c.esi);  // 00298BA1 push esi
    c.esi = R32(c.esp + 0xCu);  // 00298BA2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00298BA6 push edi
    c.edx = c.edx + 0x8u;  // 00298BA7 add edx, 0x08
    c.edi = 0x2u;  // 00298BAA mov edi, 0x02
loc_00298BB0:
    c.ecx = R32(c.edx);  // 00298BB0 mov ecx, [edx]
    if (c.ecx != 0) {  // 00298BB4 jz 0x00298BBA
        c.eax = R32(c.ecx);  // 00298BB6 mov eax, [ecx]
        goto loc_00298BBC;  // 00298BB8 jmp 0x00298BBC
    }
    c.eax = 0u;  // 00298BBA xor eax, eax
loc_00298BBC:
    c.ebx = c.edx + 0x4u;  // 00298BBC lea ebx, [edx+0x04]
    if (c.ecx == c.ebx) goto loc_00298BDF;  // 00298BC1 jz 0x00298BDF
    if (c.eax == 0) goto loc_00298BDF;  // 00298BC5 jz 0x00298BDF
loc_00298BC7:
    if (R32(c.ecx + 0x8u) != c.esi) {  // 00298BCA jz 0x00298BDA
        if (c.eax == 0) goto loc_00298BDF;  // 00298BCE jz 0x00298BDF
        c.ecx = c.eax;  // 00298BD0 mov ecx, eax
        c.eax = R32(c.eax);  // 00298BD2 mov eax, [eax]
        if (c.eax != 0) goto loc_00298BC7;  // 00298BD6 jnz 0x00298BC7
        goto loc_00298BDF;  // 00298BD8 jmp 0x00298BDF
    }
    W32(c.ecx + 0x10u, c.xmm[0].u[0]);  // 00298BDA movss [ecx+0x10], xmm0
loc_00298BDF:
    c.edx = c.edx + 0x10u;  // 00298BDF add edx, 0x10
    c.edi = c.edi - 1u;  // 00298BE2 dec edi
    if (c.edi != 0) goto loc_00298BB0;  // 00298BE3 jnz 0x00298BB0
    c.edi = Pop(c);  // 00298BE5 pop edi
    c.esi = Pop(c);  // 00298BE6 pop esi
    c.ebx = Pop(c);  // 00298BE7 pop ebx
    return Ret(c, 0x4);  // 00298BE8 ret 0x04
}

// FX_StopEffectById_95F5B4 (00298DA0): FX_StopEffectById of the effects at 0x95F5B4
void FX_StopEffectById_95F5B4(X86Context& c) {
    c.ecx = R32(0x95F5B4u);  // 00298DA0 mov ecx, [0x0095F5B4]
    return Jump(c, 0x00296AB0);  // 00298DA6 jmp 0x00296AB0
}

// CameraShake_SetDistanceScale (002C94D0)
// CameraShake_SetDistanceScale (ebx the shake's origin or none; the shake and a range, ret 8): the shake's scale
// (+0x2c) is the global shake scale (0x964b80) over a distance: without an origin twice the scale (0x83eba8); else
// the camera's distance (the view matrix 0x62250's translation less the origin; the length by rsqrtss and one
// Newton step, a zero or NaN square kept as is) times the range, at least twice the scale; a distance of 0 gives the
// scale itself. Its frame is 16-aligned below the entry; answers the shake
void CameraShake_SetDistanceScale(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002C94D0 push ebp
    c.ebp = c.esp;  // 002C94D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002C94D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x68u;  // 002C94D6 sub esp, 0x68
    ua = c.ebx;
    LoadSS(c, 1, R32(0x964B80u));  // 002C94DB movss xmm1, dword ptr [0x00964B80]
    Push(c, c.esi);  // 002C94E3 push esi
    Push(c, c.edi);  // 002C94E4 push edi
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002C94E5 movss [esp+0x0C], xmm1
    if (ua == 0) {  // 002C94EB jnz 0x002C94FD
        c.xmm[0] = c.xmm[1];  // 002C94ED movaps xmm0, xmm1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 002C94F0 mulss xmm0, [0x0083EBA8]
        goto loc_002C95CB;  // 002C94F8 jmp 0x002C95CB
    }
    CallAt(c, 0x00062250, 0x002C9502);  // 002C94FD call 0x00062250
    c.xmm[1] = M128(c.ebx);  // 002C9502 movaps xmm1, [ebx]
    c.ecx = 0x10u;  // 002C9505 mov ecx, 0x10
    c.esi = c.eax;  // 002C950A mov esi, eax
    c.edi = c.esp + 0x30u;  // 002C950C lea edi, [esp+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 002C9510 rep movsd
    c.xmm[0] = M128(c.esp + 0x60u);  // 002C9512 movaps xmm0, [esp+0x60]
    SubPs(c.xmm[0], c.xmm[1]);  // 002C9517 subps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[0]);  // 002C951A mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002C951D movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002C9520 movaps xmm2, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xAAu);  // 002C9523 shufps xmm1, xmm0, 0xAA
    ShufPs(c.xmm[2], c.xmm[0], 0x55u);  // 002C9527 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C952B addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C952F addss xmm0, xmm1
    c.xmm[1] = M128(0x82E680u);  // 002C9533 movaps xmm1, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    M128(c.esp + 0x20u) = c.xmm[0];  // 002C953D movaps [esp+0x20], xmm0
    if (!((fa < fb || fa > fb))) {  // 002C9542 jnz 0x002C9566
        c.eax = R32(c.esp + 0x20u);  // 002C9544 mov eax, [esp+0x20]
        c.ecx = R32(c.esp + 0x24u);  // 002C9548 mov ecx, [esp+0x24]
        c.edx = R32(c.esp + 0x28u);  // 002C954C mov edx, [esp+0x28]
        W32(c.esp + 0x10u, c.eax);  // 002C9550 mov [esp+0x10], eax
        c.eax = R32(c.esp + 0x2Cu);  // 002C9554 mov eax, [esp+0x2C]
        W32(c.esp + 0x14u, c.ecx);  // 002C9558 mov [esp+0x14], ecx
        W32(c.esp + 0x18u, c.edx);  // 002C955C mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.eax);  // 002C9560 mov [esp+0x1C], eax
        goto loc_002C95A4;  // 002C9564 jmp 0x002C95A4
    }
    c.xmm[2] = M128(0x82E670u);  // 002C9566 movaps xmm2, [0x0082E670]
    M128(c.esp + 0x20u) = c.xmm[0];  // 002C956D movaps [esp+0x20], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 002C9572 rsqrtss xmm1, xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002C9576 movss [esp+0x20], xmm1
    c.xmm[1] = M128(c.esp + 0x20u);  // 002C957C movaps xmm1, [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C9581 mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002C9585 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002C9588 mulss xmm3, xmm1
    c.xmm[1] = M128(0x82E660u);  // 002C958C movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002C9593 subss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C9597 mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002C959B mulss xmm1, xmm2
    M128(c.esp + 0x10u) = c.xmm[1];  // 002C959F movaps [esp+0x10], xmm1
loc_002C95A4:
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002C95A4 movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002C95AA movss xmm1, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebp + 0xCu));  // 002C95B0 mulss xmm0, [ebp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBA8u));  // 002C95B5 mulss xmm1, [0x0083EBA8]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002C95C0 jbe 0x002C95C5
        c.xmm[0] = c.xmm[1];  // 002C95C2 movaps xmm0, xmm1
    }
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002C95C5 movss xmm1, dword ptr [esp+0x0C]
loc_002C95CB:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002C95D2 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = R32(c.ebp + 0x8u);  // 002C95D6 mov eax, [ebp+0x08]
    if (EvenParity(ua & ub)) {  // 002C95D9 jnp 0x002C95FD
        LoadSS(c, 2, R32(0x83EB20u));  // 002C95DB movss xmm2, dword ptr [0x0083EB20]
        c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[0].f[0];  // 002C95E3 divss xmm2, xmm0
        W32(c.eax + 0x2Cu, c.xmm[2].u[0]);  // 002C95E7 movss [eax+0x2C], xmm2
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002C95EC mulss xmm1, xmm2
        W32(c.eax + 0x2Cu, c.xmm[1].u[0]);  // 002C95F0 movss [eax+0x2C], xmm1
        c.edi = Pop(c);  // 002C95F5 pop edi
        c.esi = Pop(c);  // 002C95F6 pop esi
        c.esp = c.ebp;  // 002C95F7 mov esp, ebp
        c.ebp = Pop(c);  // 002C95F9 pop ebp
        return Ret(c, 0x8);  // 002C95FA ret 0x08
    }
    c.ecx = R32(c.ebp + 0x8u);  // 002C95FD mov ecx, [ebp+0x08]
    LoadSS(c, 0, R32(0x83EB20u));  // 002C9600 movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x2Cu, c.xmm[0].u[0]);  // 002C9608 movss [ecx+0x2C], xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x2Cu));  // 002C960D mulss xmm1, [eax+0x2C]
    c.edi = Pop(c);  // 002C9612 pop edi
    W32(c.eax + 0x2Cu, c.xmm[1].u[0]);  // 002C9613 movss [eax+0x2C], xmm1
    c.esi = Pop(c);  // 002C9618 pop esi
    c.esp = c.ebp;  // 002C9619 mov esp, ebp
    c.ebp = Pop(c);  // 002C961B pop ebp
    return Ret(c, 0x8);  // 002C961C ret 0x08
}

// CameraShake_Start (002C9620): a camera shake of a type (row of 0x8D5138) started unless its cooldown has not
// passed: a slot (CameraShake_AllocSlot) with the strength and duration (the row's unless given), scaled by the
// manager's +4 for the player
void CameraShake_Start(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002C9620 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002C9621 mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 002C9625 push edi
    c.edi = 0x8D5138u;  // 002C9626 mov edi, 0x8D5138
    goto loc_002C9630;  // 002C962B jmp 0x002C9630
loc_002C9630:
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi)))));  // 002C9630 movsx eax, word ptr [edi]
    if (c.eax != c.ebp) {  // 002C9635 jz 0x002C963C
        c.edi = c.edi + 0x20u;  // 002C9637 add edi, 0x20
        goto loc_002C9630;  // 002C963A jmp 0x002C9630
    }
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002C963C movss xmm0, dword ptr [esp+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB34u)));  // 002C9649 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C964D jnp 0x002C9654
        W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 002C964F movss [edi+0x18], xmm0
    }
    c.xmm[0].f[0] = float(int32_t(R32(0x97253Cu)));  // 002C9654 cvtsi2ss xmm0, [0x0097253C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 002C965C mulss xmm0, [0x0083EB4C]
    LoadSS(c, 2, R32(c.edi + 0x18u));  // 002C9664 movss xmm2, dword ptr [edi+0x18]
    c.xmm[1] = c.xmm[0];  // 002C9669 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x1Cu);  // 002C966C subss xmm1, [edi+0x1C]
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) {  // 002C9674 jbe 0x002C967D
        c.edi = Pop(c);  // 002C9676 pop edi
        c.eax = 0u;  // 002C9677 xor eax, eax
        c.ebp = Pop(c);  // 002C9679 pop ebp
        return Ret(c, 0x18);  // 002C967A ret 0x18
    }
    c.xmm[1] = X86Xmm{};  // 002C967D xorps xmm1, xmm1
    W32(c.edi + 0x1Cu, c.xmm[0].u[0]);  // 002C9680 movss [edi+0x1C], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 002C9685 movss xmm0, dword ptr [edi+0x04]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002C968A movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002C9690 movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002C9699 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C969D jnp 0x002C96A5
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002C969F movss [esp+0x10], xmm0
    }
    ua = uint32_t(R16(c.edi + 0x2u)); ub = 0x0u;
    Push(c, c.esi);  // 002C96AA push esi
    if (ua == ub) {  // 002C96AB jnz 0x002C96FB
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002C96AD movss xmm0, dword ptr [esp+0x1C]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002C96B6 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C96BA jp 0x002C96C4
            LoadSS(c, 0, R32(0x83EB20u));  // 002C96BC movss xmm0, dword ptr [0x0083EB20]
        }
        c.edx = R32(c.esp + 0x10u);  // 002C96C4 mov edx, [esp+0x10]
        CallAt(c, 0x002A7F70, 0x002C96CD);  // 002C96C8 call 0x002A7F70
        c.esi = c.eax;  // 002C96CD mov esi, eax
        if (c.esi == 0) {  // 002C96D1 jnz 0x002C96D9
            c.esi = Pop(c);  // 002C96D3 pop esi
            c.edi = Pop(c);  // 002C96D4 pop edi
            c.ebp = Pop(c);  // 002C96D5 pop ebp
            return Ret(c, 0x18);  // 002C96D6 ret 0x18
        }
        Push(c, c.ebx);  // 002C96D9 push ebx
        c.ebx = R32(c.esp + 0x1Cu);  // 002C96DA mov ebx, [esp+0x1C]
        W32(c.esi, c.ebp);  // 002C96DE mov [esi], ebp
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 002C96E0 movss [esi+0x04], xmm0
        W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 002C96E5 movss [esi+0x08], xmm1
        c.ecx = R32(c.edi + 0x10u);  // 002C96EA mov ecx, [edi+0x10]
        Push(c, c.ecx);  // 002C96ED push ecx
        Push(c, c.esi);  // 002C96EE push esi
        CallAt(c, 0x002C94D0, 0x002C96F4);  // 002C96EF call 0x002C94D0
        c.edi = R32(c.esp + 0x14u);  // 002C96F4 mov edi, [esp+0x14]
        c.ebx = Pop(c);  // 002C96F8 pop ebx
        goto loc_002C971A;  // 002C96F9 jmp 0x002C971A
    }
    c.edi = R32(c.esp + 0x10u);  // 002C96FB mov edi, [esp+0x10]
    c.edx = c.edi;  // 002C96FF mov edx, edi
    CallAt(c, 0x002A7F70, 0x002C9706);  // 002C9701 call 0x002A7F70
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002C9706 movss xmm0, dword ptr [esp+0x1C]
    c.esi = c.eax;  // 002C970C mov esi, eax
    W32(c.esi, c.ebp);  // 002C970E mov [esi], ebp
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 002C9710 movss [esi+0x04], xmm0
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 002C9715 movss [esi+0x08], xmm1
loc_002C971A:
    c.edx = R32(0x95F534u);  // 002C971A mov edx, [0x0095F534]
    c.eax = R32(c.edx + 0x4u);  // 002C9720 mov eax, [edx+0x04]
    ua = c.eax;
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 002C9725 movss xmm0, dword ptr [edi+0x04]
    if (ua == 0) goto loc_002C9747;  // 002C972A jz 0x002C9747
    c.eax = R32(c.eax + 0x23Cu);  // 002C972C mov eax, [eax+0x23C]
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x20u) != 0) goto loc_002C9747;  // 002C9736 jnz 0x002C9747
    c.eax = R32(c.edi + 0x8u);  // 002C9738 mov eax, [edi+0x08]
    if (c.eax == 0) goto loc_002C9747;  // 002C973D jz 0x002C9747
    LoadSS(c, 0, R32(0x83EB20u));  // 002C973F movss xmm0, dword ptr [0x0083EB20]
loc_002C9747:
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 002C9747 movss xmm1, dword ptr [esi+0x04]
    c.ecx = R32(c.esp + 0x14u);  // 002C974C mov ecx, [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C9750 mulss xmm1, xmm0
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 002C9754 movss [esi+0x04], xmm1
    LoadSS(c, 1, R32(c.esi + 0x34u));  // 002C9759 movss xmm1, dword ptr [esi+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C975E mulss xmm1, xmm0
    Push(c, c.ecx);  // 002C9762 push ecx
    c.eax = c.ebp;  // 002C9763 mov eax, ebp
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 002C9765 movss [esi+0x34], xmm1
    CallAt(c, 0x002AE780, 0x002C976F);  // 002C976A call 0x002AE780
    c.eax = c.esi;  // 002C976F mov eax, esi
    c.esi = Pop(c);  // 002C9771 pop esi
    c.edi = Pop(c);  // 002C9772 pop edi
    c.ebp = Pop(c);  // 002C9773 pop ebp
    return Ret(c, 0x18);  // 002C9774 ret 0x18
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0009C330) { decomp::exact::FxParamBlock_Set(ctx); }
DECOMP_FUNC(0009C620) { decomp::exact::apsPtrVector_Resize(ctx); }
DECOMP_FUNC(0009C6E0) { decomp::exact::FxCurve_Evaluate(ctx); }
DECOMP_FUNC(0009C730) { decomp::exact::FxEmitterDef_Finish(ctx); }
DECOMP_FUNC(0009CB00) { decomp::exact::apsElementList_Add(ctx); }
DECOMP_FUNC(0009CB60) { decomp::exact::apsPtrVector_PushFront(ctx); }
DECOMP_FUNC(0009D2F0) { decomp::exact::FxBuffers_Flip(ctx); }
DECOMP_FUNC(0009E6F0) { decomp::exact::FxOp_AddToList(ctx); }
DECOMP_FUNC(0009E830) { decomp::exact::FxOp_AddToList_0009E830(ctx); }
DECOMP_FUNC(0009E970) { decomp::exact::FxOp_AddToList_0009E970(ctx); }
DECOMP_FUNC(00278E30) { decomp::exact::WeaponModel_GetDObjHandle(ctx); }
DECOMP_FUNC(00296AB0) { decomp::exact::FX_StopEffectById(ctx); }
DECOMP_FUNC(00296B00) { decomp::exact::FX_CallComponentsById(ctx); }
DECOMP_FUNC(00296C00) { decomp::exact::FX_UpdateFadingComponents(ctx); }
DECOMP_FUNC(00296D10) { decomp::exact::FX_FreeEffectComponents(ctx); }
DECOMP_FUNC(002986E0) { decomp::exact::FxSoundComponent_IsBusy(ctx); }
DECOMP_FUNC(00298750) { decomp::exact::FxSoundComponent_IsState3(ctx); }
DECOMP_FUNC(002987D0) { decomp::exact::FxComponent_Init(ctx); }
DECOMP_FUNC(00298BA0) { decomp::exact::Rumble_SetScale(ctx); }
DECOMP_FUNC(00298DA0) { decomp::exact::FX_StopEffectById_95F5B4(ctx); }
DECOMP_FUNC(002C94D0) { decomp::exact::CameraShake_SetDistanceScale(ctx); }
DECOMP_FUNC(002C9620) { decomp::exact::CameraShake_Start(ctx); }
