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

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// FX_ReleaseEffectHandle (00029560)
// an effect handle (ecx) released: its effect (+4) stopped (FX_StopEffect), with its memory tag (+0x18) set and
// the random index kept around the stop when it has one; eax as the last call leaves it
void FX_ReleaseEffectHandle(X86Context& c) {
    Push(c, c.esi);  // 00029560 push esi
    c.esi = c.ecx;  // 00029561 mov esi, ecx
    c.ecx = R32(c.esi + 0x4u);  // 00029563 mov ecx, [esi+0x04]
    if (c.ecx != 0) {  // 00029568 jz 0x000295C8
        c.eax = R32(c.esi + 0x18u);  // 0002956A mov eax, [esi+0x18]
        if (c.eax != 0xFFFFFFFFu) {  // 00029570 jz 0x000295B6
            W32(0x8BB764u, c.eax);  // 00029572 mov [0x008BB764], eax
            W32(0x909948u, 0x1u);  // 00029577 mov dword ptr [0x00909948], 0x01
            CallAt(c, 0x0009B9C0, 0x00029586);  // 00029581 call 0x0009B9C0
            c.eax = R32(c.esi + 0x4u);  // 00029586 mov eax, [esi+0x04]
            Push(c, 0x0u);  // 00029589 push 0x00
            Push(c, c.eax);  // 0002958B push eax
            CallAt(c, 0x00095210, 0x00029591);  // 0002958C call 0x00095210
            c.esp = c.esp + 0x8u;  // 00029591 add esp, 0x08
            CallAt(c, 0x0009BEC0, 0x00029599);  // 00029594 call 0x0009BEC0
            W32(c.esi + 0x4u, 0x0u);  // 00029599 mov dword ptr [esi+0x04], 0x00
            W32(0x8BB764u, 0xFFFFFFFFu);  // 000295A0 mov dword ptr [0x008BB764], 0xFFFFFFFF
            W32(0x909948u, 0x0u);  // 000295AA mov dword ptr [0x00909948], 0x00
            c.esi = Pop(c);  // 000295B4 pop esi
            return Ret(c);  // 000295B5 ret
        }
        Push(c, 0x0u);  // 000295B6 push 0x00
        Push(c, c.ecx);  // 000295B8 push ecx
        CallAt(c, 0x00095210, 0x000295BE);  // 000295B9 call 0x00095210
        c.esp = c.esp + 0x8u;  // 000295BE add esp, 0x08
        W32(c.esi + 0x4u, 0x0u);  // 000295C1 mov dword ptr [esi+0x04], 0x00
    }
    c.esi = Pop(c);  // 000295C8 pop esi
    return Ret(c);  // 000295C9 ret
}

// FxSystem_FindEmitterByName (00094810)
// a system's (ecx) emitter by name: the name made a 32-byte key in a local (0x11060), looked up in the system's
// definition (+0x48) by 0x964b0
void FxSystem_FindEmitterByName(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00094810 mov eax, [esp+0x04]
    c.esp = c.esp - 0x20u;  // 00094814 sub esp, 0x20
    Push(c, c.esi);  // 00094817 push esi
    c.esi = R32(c.ecx + 0x48u);  // 00094818 mov esi, [ecx+0x48]
    Push(c, c.eax);  // 0009481B push eax
    c.ecx = c.esp + 0x8u;  // 0009481C lea ecx, [esp+0x08]
    CallAt(c, 0x00011060, 0x00094825);  // 00094820 call 0x00011060
    Push(c, c.eax);  // 00094825 push eax
    c.ecx = c.esi;  // 00094826 mov ecx, esi
    CallAt(c, 0x000964B0, 0x0009482D);  // 00094828 call 0x000964B0
    c.esi = Pop(c);  // 0009482D pop esi
    c.esp = c.esp + 0x20u;  // 0009482E add esp, 0x20
    return Ret(c, 0x4);  // 00094831 ret 0x04
}

// FX_HasParticleRoom (00094890)
// whether there is room for a definition's particles (its count at +0x56): the pool 0x909994 not full and the
// particle pool's apsPool_HasRoom (ecx 0x909f60)
void FX_HasParticleRoom(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x909994u);  // 00094890 mov eax, [0x00909994]
    c.ecx = R32(c.eax + 0x8u);  // 00094895 mov ecx, [eax+0x08]
    ua = c.ecx; ub = R32(c.eax + 0xCu);
    c.ecx = c.ecx - R32(c.eax + 0xCu);  // 00094898 sub ecx, [eax+0x0C]
    if (ua == ub) {  // 0009489B jnz 0x000948A0
        c.eax = 0u;  // 0009489D xor eax, eax
        return Ret(c);  // 0009489F ret
    }
    c.edx = R32(c.esp + 0x4u);  // 000948A0 mov edx, [esp+0x04]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0x56u)))));  // 000948A4 movsx eax, word ptr [edx+0x56]
    c.ecx = R32(0x909F60u);  // 000948A8 mov ecx, [0x00909F60]
    Push(c, c.eax);  // 000948AE push eax
    CallAt(c, 0x0009F220, 0x000948B4);  // 000948AF call 0x0009F220
    c.eax = 0u - c.eax;  // 000948B4 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000948B6 sbb eax, eax
    c.eax = 0u - c.eax;  // 000948B8 neg eax
    return Ret(c);  // 000948BA ret
}

// FxSystem_SwapParams (00094990)
// a system's (ecx) saved parameters (+0x5c, 12-byte entries: block, index, value; count +0x62) swapped with their
// blocks' values through FxParamBlock_Set; ecx left with the last value (the slot it was pushed from), eax as the
// game leaves it
void FxSystem_SwapParams(X86Context& c) {
    Push(c, c.ecx);  // 00094990 push ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x62u)))));  // 00094991 movsx eax, word ptr [ecx+0x62]
    Push(c, c.esi);  // 00094995 push esi
    c.esi = R32(c.ecx + 0x5Cu);  // 00094996 mov esi, [ecx+0x5C]
    c.eax = c.eax + c.eax * 2;  // 00094999 lea eax, [eax+eax*2]
    c.ecx = c.esi;  // 0009499C mov ecx, esi
    Push(c, c.edi);  // 0009499E push edi
    c.edi = c.ecx + c.eax * 4;  // 0009499F lea edi, [ecx+eax*4]
    if (c.esi == c.edi) goto loc_000949D5;  // 000949A4 jz 0x000949D5
loc_000949A6:
    c.ecx = R32(c.esi);  // 000949A6 mov ecx, [esi]
    c.eax = R32(c.esi + 0x4u);  // 000949A8 mov eax, [esi+0x04]
    c.edx = R32(c.ecx + 0x4u);  // 000949AB mov edx, [ecx+0x04]
    LoadSS(c, 0, R32(c.edx + c.eax * 4));  // 000949AE movss xmm0, dword ptr [edx+eax*4]
    c.edx = R32(c.esi + 0x8u);  // 000949B3 mov edx, [esi+0x08]
    Push(c, c.edx);  // 000949B6 push edx
    Push(c, c.eax);  // 000949B7 push eax
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000949B8 movss [esp+0x10], xmm0
    CallAt(c, 0x0009C330, 0x000949C3);  // 000949BE call 0x0009C330
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 000949C3 movss xmm0, dword ptr [esp+0x08]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 000949C9 movss [esi+0x08], xmm0
    c.esi = c.esi + 0xCu;  // 000949CE add esi, 0x0C
    if (c.esi != c.edi) goto loc_000949A6;  // 000949D3 jnz 0x000949A6
loc_000949D5:
    c.edi = Pop(c);  // 000949D5 pop edi
    c.esi = Pop(c);  // 000949D6 pop esi
    c.ecx = Pop(c);  // 000949D7 pop ecx
    return Ret(c);  // 000949D8 ret
}

// FxSystem_Destroy (00094AD0)
// FxSystem_Destroy: each emitter of the system's list (+0x54, count +0x5a) released to the emitter pool 0x909F60
// (0x9F350, with the system's +0x4e bit 2), the two arrays (+0x5c, +0x54) freed, the owner's (+0x48) count +0xb0
// taken down (the inlined destructors then find both arrays already freed)
void FxSystem_Destroy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00094AD0 sub esp, 0x08
    c.eax = R32(0x909F60u);  // 00094AD3 mov eax, [0x00909F60]
    Push(c, c.ebx);  // 00094AD8 push ebx
    Push(c, c.ebp);  // 00094AD9 push ebp
    Push(c, c.esi);  // 00094ADA push esi
    c.esi = c.ecx;  // 00094ADB mov esi, ecx
    c.ebx = R32(c.esi + 0x54u);  // 00094ADD mov ebx, [esi+0x54]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x5Au)))));  // 00094AE0 movsx edx, word ptr [esi+0x5A]
    c.ecx = 0u;  // 00094AE4 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x4Eu)));  // 00094AE6 mov cl, byte ptr [esi+0x4E]
    W32(c.esp + 0x10u, c.eax);  // 00094AE9 mov [esp+0x10], eax
    c.eax = c.ebx;  // 00094AED mov eax, ebx
    Push(c, c.edi);  // 00094AEF push edi
    c.ebp = c.eax + c.edx * 4;  // 00094AF0 lea ebp, [eax+edx*4]
    c.edi = 0u;  // 00094AF3 xor edi, edi
    c.ecx = c.ecx & 0x4u;  // 00094AF5 and ecx, 0x04
    ua = c.ebx; ub = c.ebp;
    W32(c.esp + 0x10u, c.ecx);  // 00094AFA mov [esp+0x10], ecx
    if (ua == ub) goto loc_00094B1C;  // 00094AFE jz 0x00094B1C
loc_00094B00:
    c.eax = R32(c.ebx);  // 00094B00 mov eax, [ebx]
    if (c.eax != c.edi) {  // 00094B04 jz 0x00094B15
        c.ecx = R32(c.esp + 0x10u);  // 00094B06 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 00094B0A push ecx
        c.ecx = R32(c.esp + 0x18u);  // 00094B0B mov ecx, [esp+0x18]
        Push(c, c.eax);  // 00094B0F push eax
        CallAt(c, 0x0009F350, 0x00094B15);  // 00094B10 call 0x0009F350
    }
    c.ebx = c.ebx + 0x4u;  // 00094B15 add ebx, 0x04
    if (c.ebx != c.ebp) goto loc_00094B00;  // 00094B1A jnz 0x00094B00
loc_00094B1C:
    if (R32(c.esi + 0x5Cu) != c.edi) {  // 00094B1F jz 0x00094B67
        c.ebx = R32(0x8BB764u);  // 00094B21 mov ebx, [0x008BB764]
        c.ebp = R32(0x909948u);  // 00094B27 mov ebp, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 00094B2D mov ecx, [0x008BB760]
        W32(0x8BB764u, 0xFFFFFFFFu);  // 00094B33 mov dword ptr [0x008BB764], 0xFFFFFFFF
        W32(0x909948u, 0x1u);  // 00094B3D mov dword ptr [0x00909948], 0x01
        c.eax = R32(c.esi + 0x5Cu);  // 00094B47 mov eax, [esi+0x5C]
        c.edx = R32(c.ecx);  // 00094B4A mov edx, [ecx]
        Push(c, c.eax);  // 00094B4C push eax
        CallAt(c, R32(c.edx + 0x8u), 0x00094B50);  // 00094B4D call [edx+0x08]
        W32(0x909948u, c.ebp);  // 00094B50 mov [0x00909948], ebp
        W32(0x8BB764u, c.ebx);  // 00094B56 mov [0x008BB764], ebx
        W32(c.esi + 0x5Cu, c.edi);  // 00094B5C mov [esi+0x5C], edi
        W16(c.esi + 0x60u, uint16_t((c.edi & 0xFFFF)));  // 00094B5F mov word ptr [esi+0x60], di
        W16(c.esi + 0x62u, uint16_t((c.edi & 0xFFFF)));  // 00094B63 mov word ptr [esi+0x62], di
    }
    if (R32(c.esi + 0x54u) != c.edi) {  // 00094B6A jz 0x00094BB2
        c.ebx = R32(0x8BB764u);  // 00094B6C mov ebx, [0x008BB764]
        c.ebp = R32(0x909948u);  // 00094B72 mov ebp, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 00094B78 mov ecx, [0x008BB760]
        W32(0x8BB764u, 0xFFFFFFFFu);  // 00094B7E mov dword ptr [0x008BB764], 0xFFFFFFFF
        W32(0x909948u, 0x1u);  // 00094B88 mov dword ptr [0x00909948], 0x01
        c.eax = R32(c.esi + 0x54u);  // 00094B92 mov eax, [esi+0x54]
        c.edx = R32(c.ecx);  // 00094B95 mov edx, [ecx]
        Push(c, c.eax);  // 00094B97 push eax
        CallAt(c, R32(c.edx + 0x8u), 0x00094B9B);  // 00094B98 call [edx+0x08]
        W32(0x909948u, c.ebp);  // 00094B9B mov [0x00909948], ebp
        W32(0x8BB764u, c.ebx);  // 00094BA1 mov [0x008BB764], ebx
        W32(c.esi + 0x54u, c.edi);  // 00094BA7 mov [esi+0x54], edi
        W16(c.esi + 0x58u, uint16_t((c.edi & 0xFFFF)));  // 00094BAA mov word ptr [esi+0x58], di
        W16(c.esi + 0x5Au, uint16_t((c.edi & 0xFFFF)));  // 00094BAE mov word ptr [esi+0x5A], di
    }
    c.eax = R32(c.esi + 0x48u);  // 00094BB2 mov eax, [esi+0x48]
    if (c.eax != c.edi) {  // 00094BB7 jz 0x00094BBF
        W32(c.eax + 0xB0u, R32(c.eax + 0xB0u) - 1u);  // 00094BB9 dec [eax+0xB0]
    }
    if (R32(c.esi + 0x5Cu) != c.edi) {  // 00094BC2 jz 0x00094C0A
        c.ebx = R32(0x8BB764u);  // 00094BC4 mov ebx, [0x008BB764]
        c.ebp = R32(0x909948u);  // 00094BCA mov ebp, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 00094BD0 mov ecx, [0x008BB760]
        W32(0x8BB764u, 0xFFFFFFFFu);  // 00094BD6 mov dword ptr [0x008BB764], 0xFFFFFFFF
        W32(0x909948u, 0x1u);  // 00094BE0 mov dword ptr [0x00909948], 0x01
        c.eax = R32(c.esi + 0x5Cu);  // 00094BEA mov eax, [esi+0x5C]
        c.edx = R32(c.ecx);  // 00094BED mov edx, [ecx]
        Push(c, c.eax);  // 00094BEF push eax
        CallAt(c, R32(c.edx + 0x8u), 0x00094BF3);  // 00094BF0 call [edx+0x08]
        W32(0x909948u, c.ebp);  // 00094BF3 mov [0x00909948], ebp
        W32(0x8BB764u, c.ebx);  // 00094BF9 mov [0x008BB764], ebx
        W32(c.esi + 0x5Cu, c.edi);  // 00094BFF mov [esi+0x5C], edi
        W16(c.esi + 0x60u, uint16_t((c.edi & 0xFFFF)));  // 00094C02 mov word ptr [esi+0x60], di
        W16(c.esi + 0x62u, uint16_t((c.edi & 0xFFFF)));  // 00094C06 mov word ptr [esi+0x62], di
    }
    if (R32(c.esi + 0x54u) != c.edi) {  // 00094C0D jz 0x00094C55
        c.ebx = R32(0x8BB764u);  // 00094C0F mov ebx, [0x008BB764]
        c.ebp = R32(0x909948u);  // 00094C15 mov ebp, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 00094C1B mov ecx, [0x008BB760]
        W32(0x8BB764u, 0xFFFFFFFFu);  // 00094C21 mov dword ptr [0x008BB764], 0xFFFFFFFF
        W32(0x909948u, 0x1u);  // 00094C2B mov dword ptr [0x00909948], 0x01
        c.eax = R32(c.esi + 0x54u);  // 00094C35 mov eax, [esi+0x54]
        c.edx = R32(c.ecx);  // 00094C38 mov edx, [ecx]
        Push(c, c.eax);  // 00094C3A push eax
        CallAt(c, R32(c.edx + 0x8u), 0x00094C3E);  // 00094C3B call [edx+0x08]
        W32(0x909948u, c.ebp);  // 00094C3E mov [0x00909948], ebp
        W32(0x8BB764u, c.ebx);  // 00094C44 mov [0x008BB764], ebx
        W32(c.esi + 0x54u, c.edi);  // 00094C4A mov [esi+0x54], edi
        W16(c.esi + 0x58u, uint16_t((c.edi & 0xFFFF)));  // 00094C4D mov word ptr [esi+0x58], di
        W16(c.esi + 0x5Au, uint16_t((c.edi & 0xFFFF)));  // 00094C51 mov word ptr [esi+0x5A], di
    }
    c.edi = Pop(c);  // 00094C55 pop edi
    c.esi = Pop(c);  // 00094C56 pop esi
    c.ebp = Pop(c);  // 00094C57 pop ebp
    c.ebx = Pop(c);  // 00094C58 pop ebx
    c.esp = c.esp + 0x8u;  // 00094C59 add esp, 0x08
    return Ret(c);  // 00094C5C ret
}

// FxSystem_Draw (00094F60)
// a system (ecx) drawn: each of its emitters (+0x54, count +0x5a) drawn (0x95e80, ret 4) with the argument, flag 2
// of +0x4e set when one says 1; eax as the last step leaves it
void FxSystem_Draw(X86Context& c) {
    Push(c, c.ebx);  // 00094F60 push ebx
    Push(c, c.esi);  // 00094F61 push esi
    Push(c, c.edi);  // 00094F62 push edi
    c.edi = c.ecx;  // 00094F63 mov edi, ecx
    c.esi = R32(c.edi + 0x54u);  // 00094F65 mov esi, [edi+0x54]
    c.eax = 0u;  // 00094F68 xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x4Eu)));  // 00094F6A mov ax, word ptr [edi+0x4E]
    c.edx = c.esi;  // 00094F6E mov edx, esi
    c.eax = c.eax & 0xFFFFFFFDu;  // 00094F70 and eax, 0xFFFFFFFD
    W16(c.edi + 0x4Eu, uint16_t((c.eax & 0xFFFF)));  // 00094F73 mov word ptr [edi+0x4E], ax
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x5Au)))));  // 00094F77 movsx ecx, word ptr [edi+0x5A]
    c.ebx = c.edx + c.ecx * 4;  // 00094F7B lea ebx, [edx+ecx*4]
    if (c.esi == c.ebx) goto loc_00094FAC;  // 00094F80 jz 0x00094FAC
    Push(c, c.ebp);  // 00094F82 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00094F83 mov ebp, [esp+0x14]
loc_00094F87:
    c.ecx = R32(c.esi);  // 00094F87 mov ecx, [esi]
    if (c.ecx == 0) goto loc_00094FA4;  // 00094F8B jz 0x00094FA4
    Push(c, c.ebp);  // 00094F8D push ebp
    CallAt(c, 0x00095E80, 0x00094F93);  // 00094F8E call 0x00095E80
    if (c.eax != 0x1u) goto loc_00094FA4;  // 00094F96 jnz 0x00094FA4
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x4Eu)));  // 00094F98 mov ax, word ptr [edi+0x4E]
    SetLow16(c.eax, (c.eax & 0xFFFF) | 0x2u);  // 00094F9C or ax, 0x02
    W16(c.edi + 0x4Eu, uint16_t((c.eax & 0xFFFF)));  // 00094FA0 mov word ptr [edi+0x4E], ax
loc_00094FA4:
    c.esi = c.esi + 0x4u;  // 00094FA4 add esi, 0x04
    if (c.esi != c.ebx) goto loc_00094F87;  // 00094FA9 jnz 0x00094F87
    c.ebp = Pop(c);  // 00094FAB pop ebp
loc_00094FAC:
    c.edi = Pop(c);  // 00094FAC pop edi
    c.esi = Pop(c);  // 00094FAD pop esi
    c.ebx = Pop(c);  // 00094FAE pop ebx
    return Ret(c, 0x4);  // 00094FAF ret 0x04
}

// FX_StopEffect (00095210)
// an effect stopped (marked for at once, flag 4 of +0x4e, when asked), its systems stopped (0x94ad0) and the effect
// given back to the effect pool (0x909994 + 8)
void FX_StopEffect(X86Context& c) {
    Push(c, c.esi);  // 00095210 push esi
    c.esi = R32(c.esp + 0x8u);  // 00095211 mov esi, [esp+0x08]
    if (c.esi != 0) {  // 00095217 jz 0x00095243
        c.eax = R32(c.esp + 0xCu);  // 00095219 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 0009521F jz 0x0009522D
            SetLow16(c.eax, uint32_t(R16(c.esi + 0x4Eu)));  // 00095221 mov ax, word ptr [esi+0x4E]
            SetLow16(c.eax, (c.eax & 0xFFFF) | 0x4u);  // 00095225 or ax, 0x04
            W16(c.esi + 0x4Eu, uint16_t((c.eax & 0xFFFF)));  // 00095229 mov word ptr [esi+0x4E], ax
        }
        c.ecx = c.esi;  // 0009522D mov ecx, esi
        CallAt(c, 0x00094AD0, 0x00095234);  // 0009522F call 0x00094AD0
        c.ecx = R32(0x909994u);  // 00095234 mov ecx, [0x00909994]
        Push(c, c.esi);  // 0009523A push esi
        c.ecx = c.ecx + 0x8u;  // 0009523B add ecx, 0x08
        CallAt(c, 0x0009B770, 0x00095243);  // 0009523E call 0x0009B770
    }
    c.esi = Pop(c);  // 00095243 pop esi
    return Ret(c);  // 00095244 ret
}

// FxSystemList_Update (00095250)
// every system in a list (ecx: count +0x1e4, from +4) updated (0x94c60 with the time) with its memory tag (+0x64)
// set and the effects' random numbers reset around it; one that is done is destroyed (0x94ad0), handed back to the
// pool's manager and replaced by the last; eax the count
void FxSystemList_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00095250 push ebx
    Push(c, c.esi);  // 00095251 push esi
    c.esi = c.ecx;  // 00095252 mov esi, ecx
    c.eax = R32(c.esi + 0x1E4u);  // 00095254 mov eax, [esi+0x1E4]
    c.ebx = 0u;  // 0009525A xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_000952FB;  // 0009525E jle 0x000952FB
    Push(c, c.ebp);  // 00095264 push ebp
    Push(c, c.edi);  // 00095265 push edi
    c.ebp = c.esi + 0x4u;  // 00095266 lea ebp, [esi+0x04]
    // 00095269 lea esp, [esp] (filler)
loc_00095270:
    c.edi = R32(c.ebp);  // 00095270 mov edi, [ebp]
    c.eax = R32(c.edi + 0x64u);  // 00095273 mov eax, [edi+0x64]
    W32(0x8BB764u, c.eax);  // 00095276 mov [0x008BB764], eax
    W32(0x909948u, 0x1u);  // 0009527B mov dword ptr [0x00909948], 0x01
    CallAt(c, 0x0009B9C0, 0x0009528A);  // 00095285 call 0x0009B9C0
    c.ecx = R32(c.esp + 0x14u);  // 0009528A mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0009528E push ecx
    c.ecx = c.edi;  // 0009528F mov ecx, edi
    CallAt(c, 0x00094C60, 0x00095296);  // 00095291 call 0x00094C60
    if (c.eax == 0) {  // 00095298 jnz 0x000952CE
        c.ecx = c.edi;  // 0009529A mov ecx, edi
        CallAt(c, 0x00094AD0, 0x000952A1);  // 0009529C call 0x00094AD0
        c.ecx = R32(0x909994u);  // 000952A1 mov ecx, [0x00909994]
        Push(c, c.edi);  // 000952A7 push edi
        c.ecx = c.ecx + 0x8u;  // 000952A8 add ecx, 0x08
        CallAt(c, 0x0009B770, 0x000952B0);  // 000952AB call 0x0009B770
        c.edx = R32(c.esi + 0x1E4u);  // 000952B0 mov edx, [esi+0x1E4]
        c.edx = c.edx - 1u;  // 000952B6 dec edx
        c.eax = c.edx;  // 000952B7 mov eax, edx
        ua = c.ebx; ub = c.eax;
        W32(c.esi + 0x1E4u, c.edx);  // 000952BB mov [esi+0x1E4], edx
        if (ua != ub) {  // 000952C1 jz 0x000952CA
            c.edx = R32(c.esi + c.eax * 4 + 0x4u);  // 000952C3 mov edx, [esi+eax*4+0x04]
            W32(c.ebp, c.edx);  // 000952C7 mov [ebp], edx
        }
        c.ebx = c.ebx - 1u;  // 000952CA dec ebx
        c.ebp = c.ebp - 0x4u;  // 000952CB sub ebp, 0x04
    }
    CallAt(c, 0x0009BEC0, 0x000952D3);  // 000952CE call 0x0009BEC0
    W32(0x8BB764u, 0xFFFFFFFFu);  // 000952D3 mov dword ptr [0x008BB764], 0xFFFFFFFF
    W32(0x909948u, 0x0u);  // 000952DD mov dword ptr [0x00909948], 0x00
    c.eax = R32(c.esi + 0x1E4u);  // 000952E7 mov eax, [esi+0x1E4]
    c.ebx = c.ebx + 1u;  // 000952ED inc ebx
    c.ebp = c.ebp + 0x4u;  // 000952EE add ebp, 0x04
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00095270;  // 000952F3 jl 0x00095270
    c.edi = Pop(c);  // 000952F9 pop edi
    c.ebp = Pop(c);  // 000952FA pop ebp
loc_000952FB:
    c.esi = Pop(c);  // 000952FB pop esi
    c.ebx = Pop(c);  // 000952FC pop ebx
    return Ret(c, 0x4);  // 000952FD ret 0x04
}

// FxSystem_SetMatrix (00095600)
// a system's (ecx) matrix set (0x95fd0 with its definition +0x48) and passed to each of its emitters (+0x54, count
// +0x5a) through FxEmitter_SetMatrix; eax as the last call leaves it
void FxSystem_SetMatrix(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00095600 mov eax, [esp+0x04]
    Push(c, c.ebx);  // 00095604 push ebx
    Push(c, c.esi);  // 00095605 push esi
    Push(c, c.edi);  // 00095606 push edi
    c.edi = c.ecx;  // 00095607 mov edi, ecx
    c.ecx = R32(c.edi + 0x48u);  // 00095609 mov ecx, [edi+0x48]
    Push(c, c.eax);  // 0009560C push eax
    Push(c, c.ecx);  // 0009560D push ecx
    Push(c, c.edi);  // 0009560E push edi
    CallAt(c, 0x00095FD0, 0x00095614);  // 0009560F call 0x00095FD0
    c.esi = R32(c.edi + 0x54u);  // 00095614 mov esi, [edi+0x54]
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x5Au)))));  // 00095617 movsx edx, word ptr [edi+0x5A]
    c.eax = c.esi;  // 0009561B mov eax, esi
    c.ebx = c.eax + c.edx * 4;  // 0009561D lea ebx, [eax+edx*4]
    c.esp = c.esp + 0xCu;  // 00095620 add esp, 0x0C
    if (c.esi == c.ebx) goto loc_0009563A;  // 00095625 jz 0x0009563A
loc_00095627:
    c.ecx = R32(c.esi);  // 00095627 mov ecx, [esi]
    if (c.ecx != 0) {  // 0009562B jz 0x00095633
        Push(c, c.edi);  // 0009562D push edi
        CallAt(c, 0x000972C0, 0x00095633);  // 0009562E call 0x000972C0
    }
    c.esi = c.esi + 0x4u;  // 00095633 add esi, 0x04
    if (c.esi != c.ebx) goto loc_00095627;  // 00095638 jnz 0x00095627
loc_0009563A:
    c.edi = Pop(c);  // 0009563A pop edi
    c.esi = Pop(c);  // 0009563B pop esi
    c.ebx = Pop(c);  // 0009563C pop ebx
    return Ret(c, 0x4);  // 0009563D ret 0x04
}

// apsEffect_Create (00095670)
// an effect system made from a definition: a system from the pool (0x909994 +8, 0x9ba90) set up (0x95470); on
// failure a log line (0x9d000 on 0x909908) and 0, the system destroyed when the set-up failed
void apsEffect_Create(X86Context& c) {
    c.ecx = R32(0x909994u);  // 00095670 mov ecx, [0x00909994]
    Push(c, c.esi);  // 00095676 push esi
    Push(c, c.edi);  // 00095677 push edi
    Push(c, 0x70u);  // 00095678 push 0x70
    c.ecx = c.ecx + 0x8u;  // 0009567A add ecx, 0x08
    CallAt(c, 0x0009BA90, 0x00095682);  // 0009567D call 0x0009BA90
    c.esi = c.eax;  // 00095682 mov esi, eax
    if (c.esi != 0) {  // 00095686 jz 0x000956C3
        c.eax = R32(c.esp + 0x10u);  // 00095688 mov eax, [esp+0x10]
        c.edi = R32(c.esp + 0xCu);  // 0009568C mov edi, [esp+0x0C]
        Push(c, c.eax);  // 00095690 push eax
        Push(c, c.edi);  // 00095691 push edi
        c.ecx = c.esi;  // 00095692 mov ecx, esi
        CallAt(c, 0x00095470, 0x00095699);  // 00095694 call 0x00095470
        if (c.eax != 0) goto loc_000956D9;  // 0009569B jnz 0x000956D9
        c.ecx = R32(0x909908u);  // 0009569D mov ecx, [0x00909908]
        c.edi = c.edi + 0x6Cu;  // 000956A3 add edi, 0x6C
        Push(c, c.edi);  // 000956A6 push edi
        Push(c, 0x7C504Cu);  // 000956A7 push 0x7C504C
        Push(c, 0x1u);  // 000956AC push 0x01
        Push(c, c.ecx);  // 000956AE push ecx
        CallAt(c, 0x0009D000, 0x000956B4);  // 000956AF call 0x0009D000
        c.esp = c.esp + 0x10u;  // 000956B4 add esp, 0x10
        c.ecx = c.esi;  // 000956B7 mov ecx, esi
        CallAt(c, 0x00094AD0, 0x000956BE);  // 000956B9 call 0x00094AD0
        c.edi = Pop(c);  // 000956BE pop edi
        c.eax = 0u;  // 000956BF xor eax, eax
        c.esi = Pop(c);  // 000956C1 pop esi
        return Ret(c);  // 000956C2 ret
    }
    c.edx = R32(0x909908u);  // 000956C3 mov edx, [0x00909908]
    Push(c, 0x7C5030u);  // 000956C9 push 0x7C5030
    Push(c, 0x1u);  // 000956CE push 0x01
    Push(c, c.edx);  // 000956D0 push edx
    CallAt(c, 0x0009D000, 0x000956D6);  // 000956D1 call 0x0009D000
    c.esp = c.esp + 0xCu;  // 000956D6 add esp, 0x0C
loc_000956D9:
    c.edi = Pop(c);  // 000956D9 pop edi
    c.eax = c.esi;  // 000956DA mov eax, esi
    c.esi = Pop(c);  // 000956DC pop esi
    return Ret(c);  // 000956DD ret
}

// apsEffect_Spawn (000956E0)
// apsEffect_Spawn: unless 0x78 effects were spawned already, an effect of the template (a2, a3) made
// (apsEffect_Create 0x95670); when spawning is shut (0x9099a8) or the list is full it is marked dead (+0x4e bit 4),
// destroyed and given back to the pool (0x909994 + 8), and 0 is answered. Else it is listed and placed: its 64-byte
// matrix copied, multiplied by the given matrix and point (0x9fa80) when there is one, else only moved to the point
// (four words), then set (0x95600). Answers the effect
void apsEffect_Spawn(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000956E0 push ebp
    c.ebp = c.esp;  // 000956E1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000956E3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 000956E6 sub esp, 0x44
    ua = R32(0x909B8Cu); ub = 0x78u;
    Push(c, c.ebx);  // 000956F0 push ebx
    Push(c, c.esi);  // 000956F1 push esi
    Push(c, c.edi);  // 000956F2 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0009578C;  // 000956F3 jnl 0x0009578C
    c.eax = R32(c.ebp + 0x14u);  // 000956F9 mov eax, [ebp+0x14]
    c.ecx = R32(c.ebp + 0x10u);  // 000956FC mov ecx, [ebp+0x10]
    Push(c, c.eax);  // 000956FF push eax
    Push(c, c.ecx);  // 00095700 push ecx
    CallAt(c, 0x00095670, 0x00095706);  // 00095701 call 0x00095670
    c.ebx = c.eax;  // 00095706 mov ebx, eax
    c.esp = c.esp + 0x8u;  // 00095708 add esp, 0x08
    if (c.ebx == 0) goto loc_0009578C;  // 0009570D jz 0x0009578C
    c.eax = R32(0x9099A8u);  // 0009570F mov eax, [0x009099A8]
    if (c.eax != 0) goto loc_0009576A;  // 00095716 jnz 0x0009576A
    c.eax = R32(0x909B8Cu);  // 00095718 mov eax, [0x00909B8C]
    if (c.eax == 0x78u) goto loc_0009576A;  // 00095720 jz 0x0009576A
    W32(c.eax * 4 + 0x9099ACu, c.ebx);  // 00095722 mov [eax*4+0x9099AC], ebx
    W32(0x909B8Cu, R32(0x909B8Cu) + 1u);  // 00095729 inc [0x00909B8C]
    c.eax = R32(c.ebp + 0x8u);  // 0009572F mov eax, [ebp+0x08]
    ua = c.eax;
    c.ecx = 0x10u;  // 00095734 mov ecx, 0x10
    c.esi = c.ebx;  // 00095739 mov esi, ebx
    c.edi = c.esp + 0x10u;  // 0009573B lea edi, [esp+0x10]
    x86_rep_movs(c, kernel::g_base, 4);  // 0009573F rep movsd
    if (ua == 0) goto loc_00095795;  // 00095741 jz 0x00095795
    c.ecx = R32(c.ebp + 0xCu);  // 00095743 mov ecx, [ebp+0x0C]
    Push(c, c.ecx);  // 00095746 push ecx
    Push(c, c.eax);  // 00095747 push eax
    c.edx = c.esp + 0x18u;  // 00095748 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0009574C push edx
    CallAt(c, 0x0009FA80, 0x00095752);  // 0009574D call 0x0009FA80
    c.esp = c.esp + 0xCu;  // 00095752 add esp, 0x0C
    c.eax = c.esp + 0x10u;  // 00095755 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00095759 push eax
    c.ecx = c.ebx;  // 0009575A mov ecx, ebx
    CallAt(c, 0x00095600, 0x00095761);  // 0009575C call 0x00095600
    c.eax = c.ebx;  // 00095761 mov eax, ebx
    c.edi = Pop(c);  // 00095763 pop edi
    c.esi = Pop(c);  // 00095764 pop esi
    c.ebx = Pop(c);  // 00095765 pop ebx
    c.esp = c.ebp;  // 00095766 mov esp, ebp
    c.ebp = Pop(c);  // 00095768 pop ebp
    return Ret(c);  // 00095769 ret
loc_0009576A:
    SetLow16(c.edx, uint32_t(R16(c.ebx + 0x4Eu)));  // 0009576A mov dx, word ptr [ebx+0x4E]
    SetLow16(c.edx, (c.edx & 0xFFFF) | 0x4u);  // 0009576E or dx, 0x04
    c.ecx = c.ebx;  // 00095772 mov ecx, ebx
    W16(c.ebx + 0x4Eu, uint16_t((c.edx & 0xFFFF)));  // 00095774 mov word ptr [ebx+0x4E], dx
    CallAt(c, 0x00094AD0, 0x0009577D);  // 00095778 call 0x00094AD0
    c.ecx = R32(0x909994u);  // 0009577D mov ecx, [0x00909994]
    Push(c, c.ebx);  // 00095783 push ebx
    c.ecx = c.ecx + 0x8u;  // 00095784 add ecx, 0x08
    CallAt(c, 0x0009B770, 0x0009578C);  // 00095787 call 0x0009B770
loc_0009578C:
    c.eax = 0u;  // 0009578C xor eax, eax
    c.edi = Pop(c);  // 0009578E pop edi
    c.esi = Pop(c);  // 0009578F pop esi
    c.ebx = Pop(c);  // 00095790 pop ebx
    c.esp = c.ebp;  // 00095791 mov esp, ebp
    c.ebp = Pop(c);  // 00095793 pop ebp
    return Ret(c);  // 00095794 ret
loc_00095795:
    c.eax = R32(c.ebp + 0xCu);  // 00095795 mov eax, [ebp+0x0C]
    c.ecx = R32(c.eax);  // 00095798 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009579A mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0009579D mov [esp+0x40], ecx
    c.ecx = R32(c.eax + 0x8u);  // 000957A1 mov ecx, [eax+0x08]
    W32(c.esp + 0x44u, c.edx);  // 000957A4 mov [esp+0x44], edx
    c.edx = R32(c.eax + 0xCu);  // 000957A8 mov edx, [eax+0x0C]
    c.eax = c.esp + 0x10u;  // 000957AB lea eax, [esp+0x10]
    W32(c.esp + 0x48u, c.ecx);  // 000957AF mov [esp+0x48], ecx
    Push(c, c.eax);  // 000957B3 push eax
    c.ecx = c.ebx;  // 000957B4 mov ecx, ebx
    W32(c.esp + 0x50u, c.edx);  // 000957B6 mov [esp+0x50], edx
    CallAt(c, 0x00095600, 0x000957BF);  // 000957BA call 0x00095600
    c.edi = Pop(c);  // 000957BF pop edi
    c.esi = Pop(c);  // 000957C0 pop esi
    c.eax = c.ebx;  // 000957C1 mov eax, ebx
    c.ebx = Pop(c);  // 000957C3 pop ebx
    c.esp = c.ebp;  // 000957C4 mov esp, ebp
    c.ebp = Pop(c);  // 000957C6 pop ebp
    return Ret(c);  // 000957C7 ret
}

// apsArray_Free (000957D0)
// an array (ecx: data, then two 16-bit counts) freed through the allocator's +8, tag and flag set for the call; eax
// as the allocator leaves it
void apsArray_Free(X86Context& c) {
    Push(c, c.esi);  // 000957D0 push esi
    c.esi = c.ecx;  // 000957D1 mov esi, ecx
    if (R32(c.esi) != 0x0u) {  // 000957D6 jz 0x00095828
        c.ecx = R32(0x8BB760u);  // 000957D8 mov ecx, [0x008BB760]
        Push(c, c.ebx);  // 000957DE push ebx
        c.ebx = R32(0x909948u);  // 000957DF mov ebx, [0x00909948]
        Push(c, c.edi);  // 000957E5 push edi
        c.edi = R32(0x8BB764u);  // 000957E6 mov edi, [0x008BB764]
        W32(0x8BB764u, 0xFFFFFFFFu);  // 000957EC mov dword ptr [0x008BB764], 0xFFFFFFFF
        W32(0x909948u, 0x1u);  // 000957F6 mov dword ptr [0x00909948], 0x01
        c.edx = R32(c.esi);  // 00095800 mov edx, [esi]
        c.eax = R32(c.ecx);  // 00095802 mov eax, [ecx]
        Push(c, c.edx);  // 00095804 push edx
        CallAt(c, R32(c.eax + 0x8u), 0x00095808);  // 00095805 call [eax+0x08]
        W32(0x8BB764u, c.edi);  // 00095808 mov [0x008BB764], edi
        W32(0x909948u, c.ebx);  // 0009580E mov [0x00909948], ebx
        c.edi = Pop(c);  // 00095814 pop edi
        W32(c.esi, 0x0u);  // 00095815 mov dword ptr [esi], 0x00
        W16(c.esi + 0x4u, uint16_t(0x0u));  // 0009581B mov word ptr [esi+0x04], 0x00
        W16(c.esi + 0x6u, uint16_t(0x0u));  // 00095821 mov word ptr [esi+0x06], 0x00
        c.ebx = Pop(c);  // 00095827 pop ebx
    }
    c.esi = Pop(c);  // 00095828 pop esi
    return Ret(c);  // 00095829 ret
}

// apsPtrArray_Alloc (00095830)
// an array of `count` pointers
void apsPtrArray_Alloc(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00095830 mov edx, [esp+0x04]
    c.ecx = R32(0x8BB760u);  // 00095834 mov ecx, [0x008BB760]
    Push(c, c.esi);  // 0009583A push esi
    c.esi = R32(0x8BB764u);  // 0009583B mov esi, [0x008BB764]
    Push(c, c.edi);  // 00095841 push edi
    c.edi = R32(0x909948u);  // 00095842 mov edi, [0x00909948]
    Push(c, 0x4u);  // 00095848 push 0x04
    c.edx = c.edx << 2u;  // 0009584A shl edx, 0x02
    W32(0x8BB764u, 0xFFFFFFFFu);  // 0009584D mov dword ptr [0x008BB764], 0xFFFFFFFF
    W32(0x909948u, 0x1u);  // 00095857 mov dword ptr [0x00909948], 0x01
    c.eax = R32(c.ecx);  // 00095861 mov eax, [ecx]
    Push(c, c.edx);  // 00095863 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x00095867);  // 00095864 call [eax+0x04]
    W32(0x909948u, c.edi);  // 00095867 mov [0x00909948], edi
    c.edi = Pop(c);  // 0009586D pop edi
    W32(0x8BB764u, c.esi);  // 0009586E mov [0x008BB764], esi
    c.esi = Pop(c);  // 00095874 pop esi
    return Ret(c, 0x8);  // 00095875 ret 0x08
}

// ArrayResize (00095880)
// an array (ecx) resized to `count` elements of `size` bytes through the allocator's +0xc (data, bytes, alignment
// 4), tag and flag set for the call; 0 when it has no data. The array keeps its old pointer. (The two callers keep
// the size and the allocator's table in edx and ebx the other way round.)
void ArrayResize(X86Context& c) {
    if (R32(c.ecx) == 0x0u) {  // 00095883 jnz 0x0009588A
        c.eax = 0u;  // 00095885 xor eax, eax
        return Ret(c, 0x8);  // 00095887 ret 0x08
    }
    c.eax = R32(0x8BB760u);  // 0009588A mov eax, [0x008BB760]
    Push(c, c.ebx);  // 0009588F push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00095890 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 00095894 push esi
    c.esi = R32(0x8BB764u);  // 00095895 mov esi, [0x008BB764]
    Push(c, c.edi);  // 0009589B push edi
    c.edi = R32(0x909948u);  // 0009589C mov edi, [0x00909948]
    Push(c, 0x4u);  // 000958A2 push 0x04
    W32(0x8BB764u, 0xFFFFFFFFu);  // 000958A4 mov dword ptr [0x008BB764], 0xFFFFFFFF
    W32(0x909948u, 0x1u);  // 000958AE mov dword ptr [0x00909948], 0x01
    c.ecx = R32(c.ecx);  // 000958B8 mov ecx, [ecx]
    c.edx = R32(c.eax);  // 000958BA mov edx, [eax]
    c.ebx = c.ebx << 2u;  // 000958BC shl ebx, 0x02
    Push(c, c.ebx);  // 000958BF push ebx
    Push(c, c.ecx);  // 000958C0 push ecx
    c.ecx = c.eax;  // 000958C1 mov ecx, eax
    CallAt(c, R32(c.edx + 0xCu), 0x000958C6);  // 000958C3 call [edx+0x0C]
    W32(0x909948u, c.edi);  // 000958C6 mov [0x00909948], edi
    c.edi = Pop(c);  // 000958CC pop edi
    W32(0x8BB764u, c.esi);  // 000958CD mov [0x008BB764], esi
    c.esi = Pop(c);  // 000958D3 pop esi
    c.ebx = Pop(c);  // 000958D4 pop ebx
    return Ret(c, 0x8);  // 000958D5 ret 0x08
}

// apsParamArray_Alloc (000958E0)
// an array of `count` 12-byte parameters
void apsParamArray_Alloc(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000958E0 mov eax, [esp+0x04]
    c.ecx = R32(0x8BB760u);  // 000958E4 mov ecx, [0x008BB760]
    Push(c, c.esi);  // 000958EA push esi
    c.esi = R32(0x8BB764u);  // 000958EB mov esi, [0x008BB764]
    Push(c, c.edi);  // 000958F1 push edi
    c.edi = R32(0x909948u);  // 000958F2 mov edi, [0x00909948]
    c.eax = c.eax + c.eax * 2;  // 000958F8 lea eax, [eax+eax*2]
    Push(c, 0x4u);  // 000958FB push 0x04
    c.eax = c.eax << 2u;  // 000958FD shl eax, 0x02
    W32(0x8BB764u, 0xFFFFFFFFu);  // 00095900 mov dword ptr [0x008BB764], 0xFFFFFFFF
    W32(0x909948u, 0x1u);  // 0009590A mov dword ptr [0x00909948], 0x01
    c.edx = R32(c.ecx);  // 00095914 mov edx, [ecx]
    Push(c, c.eax);  // 00095916 push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0009591A);  // 00095917 call [edx+0x04]
    W32(0x909948u, c.edi);  // 0009591A mov [0x00909948], edi
    c.edi = Pop(c);  // 00095920 pop edi
    W32(0x8BB764u, c.esi);  // 00095921 mov [0x008BB764], esi
    c.esi = Pop(c);  // 00095927 pop esi
    return Ret(c, 0x8);  // 00095928 ret 0x08
}

// ArrayResize_00095930 (00095930)
// an array (ecx) resized to `count` elements of `size` bytes through the allocator's +0xc (data, bytes, alignment
// 4), tag and flag set for the call; 0 when it has no data. The array keeps its old pointer. (The two callers keep
// the size and the allocator's table in edx and ebx the other way round.)
void ArrayResize_00095930(X86Context& c) {
    if (R32(c.ecx) == 0x0u) {  // 00095933 jnz 0x0009593A
        c.eax = 0u;  // 00095935 xor eax, eax
        return Ret(c, 0x8);  // 00095937 ret 0x08
    }
    c.edx = R32(c.esp + 0x4u);  // 0009593A mov edx, [esp+0x04]
    c.eax = R32(0x8BB760u);  // 0009593E mov eax, [0x008BB760]
    Push(c, c.ebx);  // 00095943 push ebx
    Push(c, c.esi);  // 00095944 push esi
    c.esi = R32(0x8BB764u);  // 00095945 mov esi, [0x008BB764]
    Push(c, c.edi);  // 0009594B push edi
    c.edi = R32(0x909948u);  // 0009594C mov edi, [0x00909948]
    c.edx = c.edx + c.edx * 2;  // 00095952 lea edx, [edx+edx*2]
    Push(c, 0x4u);  // 00095955 push 0x04
    W32(0x8BB764u, 0xFFFFFFFFu);  // 00095957 mov dword ptr [0x008BB764], 0xFFFFFFFF
    W32(0x909948u, 0x1u);  // 00095961 mov dword ptr [0x00909948], 0x01
    c.ecx = R32(c.ecx);  // 0009596B mov ecx, [ecx]
    c.ebx = R32(c.eax);  // 0009596D mov ebx, [eax]
    c.edx = c.edx << 2u;  // 0009596F shl edx, 0x02
    Push(c, c.edx);  // 00095972 push edx
    Push(c, c.ecx);  // 00095973 push ecx
    c.ecx = c.eax;  // 00095974 mov ecx, eax
    CallAt(c, R32(c.ebx + 0xCu), 0x00095979);  // 00095976 call [ebx+0x0C]
    W32(0x909948u, c.edi);  // 00095979 mov [0x00909948], edi
    c.edi = Pop(c);  // 0009597F pop edi
    W32(0x8BB764u, c.esi);  // 00095980 mov [0x008BB764], esi
    c.esi = Pop(c);  // 00095986 pop esi
    c.ebx = Pop(c);  // 00095987 pop ebx
    return Ret(c, 0x8);  // 00095988 ret 0x08
}

// apsPtrArray_Reserve (00095A90)
// a pointer array (ecx: data +0, capacity word +4, count word +6) made to hold `capacity`: resized in place
// (0x95880), else a new block (0x95830) with the pointers copied and the old one freed (0x957d0); 0 when out of
// memory, else 1
void apsPtrArray_Reserve(X86Context& c) {
    Push(c, c.ebp);  // 00095A90 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00095A91 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 00095A95 push esi
    c.esi = c.ecx;  // 00095A96 mov esi, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x4u)))));  // 00095A98 movsx eax, word ptr [esi+0x04]
    if (int32_t(c.ebp) <= int32_t(c.eax)) {  // 00095A9E jnle 0x00095AAA
        c.esi = Pop(c);  // 00095AA0 pop esi
        c.eax = 0x1u;  // 00095AA1 mov eax, 0x01
        c.ebp = Pop(c);  // 00095AA6 pop ebp
        return Ret(c, 0x4);  // 00095AA7 ret 0x04
    }
    Push(c, c.edi);  // 00095AAA push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 00095AAB movsx edi, word ptr [esi+0x06]
    Push(c, c.edi);  // 00095AAF push edi
    Push(c, c.ebp);  // 00095AB0 push ebp
    c.ecx = c.esi;  // 00095AB1 mov ecx, esi
    CallAt(c, 0x00095880, 0x00095AB8);  // 00095AB3 call 0x00095880
    if (c.eax != 0) goto loc_00095AFC;  // 00095ABA jnz 0x00095AFC
    Push(c, c.ebx);  // 00095ABC push ebx
    Push(c, c.edi);  // 00095ABD push edi
    Push(c, c.ebp);  // 00095ABE push ebp
    c.ecx = c.esi;  // 00095ABF mov ecx, esi
    CallAt(c, 0x00095830, 0x00095AC6);  // 00095AC1 call 0x00095830
    c.ebx = c.eax;  // 00095AC6 mov ebx, eax
    c.eax = 0u;  // 00095AC8 xor eax, eax
    if (c.ebx == 0) goto loc_00095AF5;  // 00095ACC jz 0x00095AF5
    if (int32_t(c.edi) <= 0) goto loc_00095ADF;  // 00095AD0 jle 0x00095ADF
loc_00095AD2:
    c.ecx = R32(c.esi);  // 00095AD2 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 00095AD4 mov edx, [ecx+eax*4]
    W32(c.ebx + c.eax * 4, c.edx);  // 00095AD7 mov [ebx+eax*4], edx
    c.eax = c.eax + 1u;  // 00095ADA inc eax
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00095AD2;  // 00095ADD jl 0x00095AD2
loc_00095ADF:
    c.ecx = c.esi;  // 00095ADF mov ecx, esi
    CallAt(c, 0x000957D0, 0x00095AE6);  // 00095AE1 call 0x000957D0
    W32(c.esi, c.ebx);  // 00095AE6 mov [esi], ebx
    W16(c.esi + 0x4u, uint16_t((c.ebp & 0xFFFF)));  // 00095AE8 mov word ptr [esi+0x04], bp
    W16(c.esi + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 00095AEC mov word ptr [esi+0x06], di
    c.eax = 0x1u;  // 00095AF0 mov eax, 0x01
loc_00095AF5:
    c.ebx = Pop(c);  // 00095AF5 pop ebx
    c.edi = Pop(c);  // 00095AF6 pop edi
    c.esi = Pop(c);  // 00095AF7 pop esi
    c.ebp = Pop(c);  // 00095AF8 pop ebp
    return Ret(c, 0x4);  // 00095AF9 ret 0x04
loc_00095AFC:
    c.edi = Pop(c);  // 00095AFC pop edi
    W16(c.esi + 0x4u, uint16_t((c.ebp & 0xFFFF)));  // 00095AFD mov word ptr [esi+0x04], bp
    c.esi = Pop(c);  // 00095B01 pop esi
    c.eax = 0x1u;  // 00095B02 mov eax, 0x01
    c.ebp = Pop(c);  // 00095B07 pop ebp
    return Ret(c, 0x4);  // 00095B08 ret 0x04
}

// apsPtrArray_PushBack (00095B10)
// apsPtrArray_PushBack: a pointer (read through value) added at the end, the array grown first when full (in place
// by 0x95880, else into a new block from 0x95830 with the old one freed by 0x957D0). eax 1, or 0 without data
void apsPtrArray_PushBack(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00095B10 push ebx
    Push(c, c.ebp);  // 00095B11 push ebp
    Push(c, c.esi);  // 00095B12 push esi
    c.esi = c.ecx;  // 00095B13 mov esi, ecx
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x6u)));  // 00095B15 mov ax, word ptr [esi+0x06]
    ua = (c.eax & 0xFFFF); ub = uint32_t(R16(c.esi + 0x4u));
    Push(c, c.edi);  // 00095B1D push edi
    if (int16_t(ua) < int16_t(ub)) goto loc_00095B91;  // 00095B1E jl 0x00095B91
    c.edi = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00095B20 movsx edi, ax
    ua = c.edi; ub = 0x3u;
    c.ebp = c.edi + 0x4u;  // 00095B26 lea ebp, [edi+0x04]
    if (int32_t(ua) <= int32_t(ub)) {  // 00095B29 jnle 0x00095B2E
        c.ebp = c.edi + 0x1u;  // 00095B2B lea ebp, [edi+0x01]
    }
    c.ebx = c.edi + 0x1u;  // 00095B2E lea ebx, [edi+0x01]
    Push(c, c.ebx);  // 00095B31 push ebx
    Push(c, c.ebp);  // 00095B32 push ebp
    c.ecx = c.esi;  // 00095B33 mov ecx, esi
    CallAt(c, 0x00095880, 0x00095B3A);  // 00095B35 call 0x00095880
    if (c.eax != 0) goto loc_00095B8D;  // 00095B3C jnz 0x00095B8D
    Push(c, c.ebx);  // 00095B3E push ebx
    Push(c, c.ebp);  // 00095B3F push ebp
    c.ecx = c.esi;  // 00095B40 mov ecx, esi
    CallAt(c, 0x00095830, 0x00095B47);  // 00095B42 call 0x00095830
    c.ebx = c.eax;  // 00095B47 mov ebx, eax
    c.eax = 0u;  // 00095B49 xor eax, eax
    if (c.ebx == 0) goto loc_00095BB6;  // 00095B4D jz 0x00095BB6
    if (int32_t(c.edi) <= 0) goto loc_00095B60;  // 00095B51 jle 0x00095B60
loc_00095B53:
    c.ecx = R32(c.esi);  // 00095B53 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 00095B55 mov edx, [ecx+eax*4]
    W32(c.ebx + c.eax * 4, c.edx);  // 00095B58 mov [ebx+eax*4], edx
    c.eax = c.eax + 1u;  // 00095B5B inc eax
    if (int32_t(c.eax) < int32_t(c.edi)) goto loc_00095B53;  // 00095B5E jl 0x00095B53
loc_00095B60:
    c.ecx = c.esi;  // 00095B60 mov ecx, esi
    CallAt(c, 0x000957D0, 0x00095B67);  // 00095B62 call 0x000957D0
    c.ecx = R32(c.esp + 0x14u);  // 00095B67 mov ecx, [esp+0x14]
    W16(c.esi + 0x6u, uint16_t((c.edi & 0xFFFF)));  // 00095B6B mov word ptr [esi+0x06], di
    W32(c.esi, c.ebx);  // 00095B6F mov [esi], ebx
    W16(c.esi + 0x4u, uint16_t((c.ebp & 0xFFFF)));  // 00095B71 mov word ptr [esi+0x04], bp
    c.edx = R32(c.ecx);  // 00095B75 mov edx, [ecx]
    c.eax = uint32_t(int32_t(int16_t((c.edi & 0xFFFF))));  // 00095B77 movsx eax, di
    W32(c.ebx + c.eax * 4, c.edx);  // 00095B7A mov [ebx+eax*4], edx
    W16(c.esi + 0x6u, uint16_t(uint32_t(R16(c.esi + 0x6u)) + 1u));  // 00095B7D inc word ptr [esi+0x06]
    c.edi = Pop(c);  // 00095B81 pop edi
    c.esi = Pop(c);  // 00095B82 pop esi
    c.ebp = Pop(c);  // 00095B83 pop ebp
    c.eax = 0x1u;  // 00095B84 mov eax, 0x01
    c.ebx = Pop(c);  // 00095B89 pop ebx
    return Ret(c, 0x4);  // 00095B8A ret 0x04
loc_00095B8D:
    W16(c.esi + 0x4u, uint16_t((c.ebp & 0xFFFF)));  // 00095B8D mov word ptr [esi+0x04], bp
loc_00095B91:
    c.eax = R32(c.esi);  // 00095B91 mov eax, [esi]
    if (c.eax != 0) {  // 00095B95 jz 0x00095BB4
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 00095B97 movsx ecx, word ptr [esi+0x06]
        c.edx = R32(c.esp + 0x14u);  // 00095B9B mov edx, [esp+0x14]
        c.edx = R32(c.edx);  // 00095B9F mov edx, [edx]
        c.edi = Pop(c);  // 00095BA1 pop edi
        W32(c.eax + c.ecx * 4, c.edx);  // 00095BA2 mov [eax+ecx*4], edx
        W16(c.esi + 0x6u, uint16_t(uint32_t(R16(c.esi + 0x6u)) + 1u));  // 00095BA5 inc word ptr [esi+0x06]
        c.esi = Pop(c);  // 00095BA9 pop esi
        c.ebp = Pop(c);  // 00095BAA pop ebp
        c.eax = 0x1u;  // 00095BAB mov eax, 0x01
        c.ebx = Pop(c);  // 00095BB0 pop ebx
        return Ret(c, 0x4);  // 00095BB1 ret 0x04
    }
    c.eax = 0u;  // 00095BB4 xor eax, eax
loc_00095BB6:
    c.edi = Pop(c);  // 00095BB6 pop edi
    c.esi = Pop(c);  // 00095BB7 pop esi
    c.ebp = Pop(c);  // 00095BB8 pop ebp
    c.ebx = Pop(c);  // 00095BB9 pop ebx
    return Ret(c, 0x4);  // 00095BBA ret 0x04
}

// apsParamArray_Reserve (00095BC0)
// apsParamArray_Reserve: room for size parameters (12 bytes each): nothing when the capacity is enough, else grown
// in place (0x95930) or moved to a new block (0x958E0, the old one freed by 0x957D0). eax 1, or 0 when that fails
void apsParamArray_Reserve(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00095BC0 push ecx
    Push(c, c.ebp);  // 00095BC1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00095BC2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 00095BC6 push esi
    c.esi = c.ecx;  // 00095BC7 mov esi, ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x4u)))));  // 00095BC9 movsx eax, word ptr [esi+0x04]
    if (int32_t(c.ebp) <= int32_t(c.eax)) {  // 00095BCF jnle 0x00095BDC
        c.esi = Pop(c);  // 00095BD1 pop esi
        c.eax = 0x1u;  // 00095BD2 mov eax, 0x01
        c.ebp = Pop(c);  // 00095BD7 pop ebp
        c.ecx = Pop(c);  // 00095BD8 pop ecx
        return Ret(c, 0x4);  // 00095BD9 ret 0x04
    }
    Push(c, c.ebx);  // 00095BDC push ebx
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 00095BDD movsx ebx, word ptr [esi+0x06]
    Push(c, c.ebx);  // 00095BE1 push ebx
    Push(c, c.ebp);  // 00095BE2 push ebp
    c.ecx = c.esi;  // 00095BE3 mov ecx, esi
    CallAt(c, 0x00095930, 0x00095BEA);  // 00095BE5 call 0x00095930
    if (c.eax != 0) goto loc_00095C59;  // 00095BEC jnz 0x00095C59
    Push(c, c.edi);  // 00095BEE push edi
    Push(c, c.ebx);  // 00095BEF push ebx
    Push(c, c.ebp);  // 00095BF0 push ebp
    c.ecx = c.esi;  // 00095BF1 mov ecx, esi
    CallAt(c, 0x000958E0, 0x00095BF8);  // 00095BF3 call 0x000958E0
    c.edi = c.eax;  // 00095BF8 mov edi, eax
    if (c.edi == 0) goto loc_00095C4F;  // 00095BFC jz 0x00095C4F
    if (int32_t(c.ebx) <= 0) goto loc_00095C31;  // 00095C00 jle 0x00095C31
    c.eax = 0u;  // 00095C02 xor eax, eax
    W32(c.esp + 0x10u, c.ebx);  // 00095C04 mov [esp+0x10], ebx
loc_00095C08:
    c.ecx = R32(c.esi);  // 00095C08 mov ecx, [esi]
    c.ecx = c.ecx + c.eax;  // 00095C0A add ecx, eax
    c.ebp = R32(c.ecx);  // 00095C0C mov ebp, [ecx]
    c.edx = c.eax + c.edi * 1;  // 00095C0E lea edx, [eax+edi*1]
    W32(c.edx, c.ebp);  // 00095C11 mov [edx], ebp
    c.ebp = R32(c.ecx + 0x4u);  // 00095C13 mov ebp, [ecx+0x04]
    W32(c.edx + 0x4u, c.ebp);  // 00095C16 mov [edx+0x04], ebp
    c.ecx = R32(c.ecx + 0x8u);  // 00095C19 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00095C1C mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x10u);  // 00095C1F mov ecx, [esp+0x10]
    c.eax = c.eax + 0xCu;  // 00095C23 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 00095C26 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00095C27 mov [esp+0x10], ecx
    if (ua != 0) goto loc_00095C08;  // 00095C2B jnz 0x00095C08
    c.ebp = R32(c.esp + 0x18u);  // 00095C2D mov ebp, [esp+0x18]
loc_00095C31:
    c.ecx = c.esi;  // 00095C31 mov ecx, esi
    CallAt(c, 0x000957D0, 0x00095C38);  // 00095C33 call 0x000957D0
    W32(c.esi, c.edi);  // 00095C38 mov [esi], edi
    c.edi = Pop(c);  // 00095C3A pop edi
    W16(c.esi + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 00095C3B mov word ptr [esi+0x06], bx
    c.ebx = Pop(c);  // 00095C3F pop ebx
    W16(c.esi + 0x4u, uint16_t((c.ebp & 0xFFFF)));  // 00095C40 mov word ptr [esi+0x04], bp
    c.esi = Pop(c);  // 00095C44 pop esi
    c.eax = 0x1u;  // 00095C45 mov eax, 0x01
    c.ebp = Pop(c);  // 00095C4A pop ebp
    c.ecx = Pop(c);  // 00095C4B pop ecx
    return Ret(c, 0x4);  // 00095C4C ret 0x04
loc_00095C4F:
    c.edi = Pop(c);  // 00095C4F pop edi
    c.ebx = Pop(c);  // 00095C50 pop ebx
    c.esi = Pop(c);  // 00095C51 pop esi
    c.eax = 0u;  // 00095C52 xor eax, eax
    c.ebp = Pop(c);  // 00095C54 pop ebp
    c.ecx = Pop(c);  // 00095C55 pop ecx
    return Ret(c, 0x4);  // 00095C56 ret 0x04
loc_00095C59:
    c.ebx = Pop(c);  // 00095C59 pop ebx
    W16(c.esi + 0x4u, uint16_t((c.ebp & 0xFFFF)));  // 00095C5A mov word ptr [esi+0x04], bp
    c.esi = Pop(c);  // 00095C5E pop esi
    c.eax = 0x1u;  // 00095C5F mov eax, 0x01
    c.ebp = Pop(c);  // 00095C64 pop ebp
    c.ecx = Pop(c);  // 00095C65 pop ecx
    return Ret(c, 0x4);  // 00095C66 ret 0x04
}

// apsParamArray_PushBack (00095C70)
// apsParamArray_PushBack: a parameter (12 bytes, read through value) added at the end, the array grown first when
// full as apsPtrArray_PushBack does. eax 1, or 0 without data
void apsParamArray_PushBack(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 00095C70 sub esp, 0x08
    Push(c, c.ebx);  // 00095C73 push ebx
    Push(c, c.ebp);  // 00095C74 push ebp
    Push(c, c.esi);  // 00095C75 push esi
    c.esi = c.ecx;  // 00095C76 mov esi, ecx
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x6u)));  // 00095C78 mov ax, word ptr [esi+0x06]
    ua = (c.eax & 0xFFFF); ub = uint32_t(R16(c.esi + 0x4u));
    Push(c, c.edi);  // 00095C80 push edi
    if (int16_t(ua) < int16_t(ub)) goto loc_00095D0F;  // 00095C81 jl 0x00095D0F
    c.ebx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00095C87 movsx ebx, ax
    ua = c.ebx; ub = 0x3u;
    c.ebp = c.ebx + 0x4u;  // 00095C8D lea ebp, [ebx+0x04]
    if (int32_t(ua) <= int32_t(ub)) {  // 00095C90 jnle 0x00095C95
        c.ebp = c.ebx + 0x1u;  // 00095C92 lea ebp, [ebx+0x01]
    }
    c.edi = c.ebx + 0x1u;  // 00095C95 lea edi, [ebx+0x01]
    Push(c, c.edi);  // 00095C98 push edi
    Push(c, c.ebp);  // 00095C99 push ebp
    c.ecx = c.esi;  // 00095C9A mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebp);  // 00095C9C mov [esp+0x1C], ebp
    CallAt(c, 0x00095930, 0x00095CA5);  // 00095CA0 call 0x00095930
    if (c.eax != 0) goto loc_00095D0B;  // 00095CA7 jnz 0x00095D0B
    Push(c, c.edi);  // 00095CA9 push edi
    Push(c, c.ebp);  // 00095CAA push ebp
    c.ecx = c.esi;  // 00095CAB mov ecx, esi
    CallAt(c, 0x000958E0, 0x00095CB2);  // 00095CAD call 0x000958E0
    c.edi = c.eax;  // 00095CB2 mov edi, eax
    if (c.edi == 0) goto loc_00095D46;  // 00095CB6 jz 0x00095D46
    if (int32_t(c.ebx) <= 0) goto loc_00095CEF;  // 00095CBE jle 0x00095CEF
    c.eax = 0u;  // 00095CC0 xor eax, eax
    W32(c.esp + 0x10u, c.ebx);  // 00095CC2 mov [esp+0x10], ebx
loc_00095CC6:
    c.ecx = R32(c.esi);  // 00095CC6 mov ecx, [esi]
    c.ecx = c.ecx + c.eax;  // 00095CC8 add ecx, eax
    c.ebp = R32(c.ecx);  // 00095CCA mov ebp, [ecx]
    c.edx = c.eax + c.edi * 1;  // 00095CCC lea edx, [eax+edi*1]
    W32(c.edx, c.ebp);  // 00095CCF mov [edx], ebp
    c.ebp = R32(c.ecx + 0x4u);  // 00095CD1 mov ebp, [ecx+0x04]
    W32(c.edx + 0x4u, c.ebp);  // 00095CD4 mov [edx+0x04], ebp
    c.ecx = R32(c.ecx + 0x8u);  // 00095CD7 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 00095CDA mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x10u);  // 00095CDD mov ecx, [esp+0x10]
    c.eax = c.eax + 0xCu;  // 00095CE1 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 00095CE4 dec ecx
    ua = c.ecx;
    W32(c.esp + 0x10u, c.ecx);  // 00095CE5 mov [esp+0x10], ecx
    if (ua != 0) goto loc_00095CC6;  // 00095CE9 jnz 0x00095CC6
    c.ebp = R32(c.esp + 0x14u);  // 00095CEB mov ebp, [esp+0x14]
loc_00095CEF:
    c.ecx = c.esi;  // 00095CEF mov ecx, esi
    CallAt(c, 0x000957D0, 0x00095CF6);  // 00095CF1 call 0x000957D0
    c.eax = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 00095CF6 movsx eax, bx
    c.edx = c.eax + c.eax * 2;  // 00095CF9 lea edx, [eax+eax*2]
    W32(c.esi, c.edi);  // 00095CFC mov [esi], edi
    W16(c.esi + 0x4u, uint16_t((c.ebp & 0xFFFF)));  // 00095CFE mov word ptr [esi+0x04], bp
    W16(c.esi + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 00095D02 mov word ptr [esi+0x06], bx
    c.eax = c.edi + c.edx * 4;  // 00095D06 lea eax, [edi+edx*4]
    goto loc_00095D1F;  // 00095D09 jmp 0x00095D1F
loc_00095D0B:
    W16(c.esi + 0x4u, uint16_t((c.ebp & 0xFFFF)));  // 00095D0B mov word ptr [esi+0x04], bp
loc_00095D0F:
    c.ecx = R32(c.esi);  // 00095D0F mov ecx, [esi]
    if (c.ecx == 0) goto loc_00095D46;  // 00095D13 jz 0x00095D46
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x6u)))));  // 00095D15 movsx eax, word ptr [esi+0x06]
    c.edx = c.eax + c.eax * 2;  // 00095D19 lea edx, [eax+eax*2]
    c.eax = c.ecx + c.edx * 4;  // 00095D1C lea eax, [ecx+edx*4]
loc_00095D1F:
    c.ecx = R32(c.esp + 0x1Cu);  // 00095D1F mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx);  // 00095D23 mov edx, [ecx]
    W32(c.eax, c.edx);  // 00095D25 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00095D27 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00095D2A mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 00095D2D mov ecx, [ecx+0x08]
    c.edi = Pop(c);  // 00095D30 pop edi
    W32(c.eax + 0x8u, c.ecx);  // 00095D31 mov [eax+0x08], ecx
    W16(c.esi + 0x6u, uint16_t(uint32_t(R16(c.esi + 0x6u)) + 1u));  // 00095D34 inc word ptr [esi+0x06]
    c.esi = Pop(c);  // 00095D38 pop esi
    c.ebp = Pop(c);  // 00095D39 pop ebp
    c.eax = 0x1u;  // 00095D3A mov eax, 0x01
    c.ebx = Pop(c);  // 00095D3F pop ebx
    c.esp = c.esp + 0x8u;  // 00095D40 add esp, 0x08
    return Ret(c, 0x4);  // 00095D43 ret 0x04
loc_00095D46:
    c.edi = Pop(c);  // 00095D46 pop edi
    c.esi = Pop(c);  // 00095D47 pop esi
    c.ebp = Pop(c);  // 00095D48 pop ebp
    c.eax = 0u;  // 00095D49 xor eax, eax
    c.ebx = Pop(c);  // 00095D4B pop ebx
    c.esp = c.esp + 0x8u;  // 00095D4C add esp, 0x08
    return Ret(c, 0x4);  // 00095D4F ret 0x04
}

// FxBox_Sphere (00095E20)
// a box's (ecx) bounding sphere into out (centre, then the radius at +0xc): FxBox_Center (0x95990) into an aligned
// local, FxBox_Radius (0x95d60) on the x87 stack
void FxBox_Sphere(X86Context& c) {
    Push(c, c.ebp);  // 00095E20 push ebp
    c.ebp = c.esp;  // 00095E21 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00095E23 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 00095E26 sub esp, 0x1C
    Push(c, c.esi);  // 00095E29 push esi
    c.eax = c.esp + 0x10u;  // 00095E2A lea eax, [esp+0x10]
    Push(c, c.eax);  // 00095E2E push eax
    c.esi = c.ecx;  // 00095E2F mov esi, ecx
    CallAt(c, 0x00095990, 0x00095E36);  // 00095E31 call 0x00095990
    c.xmm[0] = M128(c.eax);  // 00095E36 movaps xmm0, [eax]
    c.ecx = c.esp + 0x10u;  // 00095E39 lea ecx, [esp+0x10]
    M128(c.ecx) = c.xmm[0];  // 00095E3D movups [ecx], xmm0
    c.ecx = c.esi;  // 00095E40 mov ecx, esi
    CallAt(c, 0x00095D60, 0x00095E47);  // 00095E42 call 0x00095D60
    c.eax = R32(c.ebp + 0x8u);  // 00095E47 mov eax, [ebp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00095E4A movss xmm0, dword ptr [esp+0x10]
    FstpF(c, c.eax + 0xCu);  // 00095E50 fstp [eax+0x0C]
    W32(c.eax, c.xmm[0].u[0]);  // 00095E53 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00095E57 movss xmm0, dword ptr [esp+0x14]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 00095E5D movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00095E62 movss xmm0, dword ptr [esp+0x18]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 00095E68 movss [eax+0x08], xmm0
    c.esi = Pop(c);  // 00095E6D pop esi
    c.esp = c.ebp;  // 00095E6E mov esp, ebp
    c.ebp = Pop(c);  // 00095E70 pop ebp
    return Ret(c, 0x4);  // 00095E71 ret 0x04
}

// FxEmitter_Draw (00095E80)
// an emitter (ecx) drawn: 3 when it has no definition (+0), 2 when it has no particles (+0xc0) or is hidden (flag
// 1 of +0xae clear or flag 4 set); else its bounding sphere (0x95e20 on its bounds +0x60, into a 16-byte aligned
// local) and its definition's draw (its table's +4) with its block (+0xbc), count, render data (+0x84), the sphere,
// its matrix (+0x10, when flag 2) and the view. The matrix and the view are pushed once for both calls: the
// sphere call takes only its first argument off.
void FxEmitter_Draw(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00095E80 push ebp
    c.ebp = c.esp;  // 00095E81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00095E83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 00095E86 sub esp, 0x24
    Push(c, c.ebx);  // 00095E89 push ebx
    Push(c, c.esi);  // 00095E8A push esi
    c.esi = c.ecx;  // 00095E8B mov esi, ecx
    c.ecx = R32(c.esi);  // 00095E8D mov ecx, [esi]
    ua = c.ecx;
    Push(c, c.edi);  // 00095E91 push edi
    W32(c.esp + 0x1Cu, c.ecx);  // 00095E92 mov [esp+0x1C], ecx
    if (ua == 0) {  // 00095E96 jnz 0x00095EA6
        c.eax = 0x3u;  // 00095E98 mov eax, 0x03
        c.edi = Pop(c);  // 00095E9D pop edi
        c.esi = Pop(c);  // 00095E9E pop esi
        c.ebx = Pop(c);  // 00095E9F pop ebx
        c.esp = c.ebp;  // 00095EA0 mov esp, ebp
        c.ebp = Pop(c);  // 00095EA2 pop ebp
        return Ret(c, 0x4);  // 00095EA3 ret 0x04
    }
    c.eax = R32(c.esi + 0xC0u);  // 00095EA6 mov eax, [esi+0xC0]
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 00095EAE mov [esp+0x18], eax
    if (ua == 0) goto loc_00095EC9;  // 00095EB2 jz 0x00095EC9
    SetLow16(c.eax, uint32_t(R16(c.esi + 0xAEu)));  // 00095EB4 mov ax, word ptr [esi+0xAE]
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00095EC9;  // 00095EBD jz 0x00095EC9
    SetLow8(c.edx, (c.eax & 0xFF));  // 00095EBF mov dl, al
    SetLow8(c.edx, (c.edx & 0xFF) >> 2u);  // 00095EC1 shr dl, 0x02
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_00095ED7;  // 00095EC7 jz 0x00095ED7
loc_00095EC9:
    c.eax = 0x2u;  // 00095EC9 mov eax, 0x02
    c.edi = Pop(c);  // 00095ECE pop edi
    c.esi = Pop(c);  // 00095ECF pop esi
    c.ebx = Pop(c);  // 00095ED0 pop ebx
    c.esp = c.ebp;  // 00095ED1 mov esp, ebp
    c.ebp = Pop(c);  // 00095ED3 pop ebp
    return Ret(c, 0x4);  // 00095ED4 ret 0x04
loc_00095ED7:
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 00095ED9 jz 0x00095EE0
        c.eax = c.esi + 0x10u;  // 00095EDB lea eax, [esi+0x10]
        goto loc_00095EE2;  // 00095EDE jmp 0x00095EE2
    }
    c.eax = 0u;  // 00095EE0 xor eax, eax
loc_00095EE2:
    c.ebx = R32(c.ecx);  // 00095EE2 mov ebx, [ecx]
    c.ecx = R32(c.ebp + 0x8u);  // 00095EE4 mov ecx, [ebp+0x08]
    c.edi = R32(c.esi + 0xBCu);  // 00095EE7 mov edi, [esi+0xBC]
    Push(c, c.ecx);  // 00095EED push ecx
    Push(c, c.eax);  // 00095EEE push eax
    c.edx = c.esp + 0x28u;  // 00095EEF lea edx, [esp+0x28]
    Push(c, c.edx);  // 00095EF3 push edx
    c.ecx = c.esi + 0x60u;  // 00095EF4 lea ecx, [esi+0x60]
    CallAt(c, 0x00095E20, 0x00095EFC);  // 00095EF7 call 0x00095E20
    c.ecx = R32(c.esp + 0x24u);  // 00095EFC mov ecx, [esp+0x24]
    Push(c, c.eax);  // 00095F00 push eax
    c.eax = R32(c.esp + 0x24u);  // 00095F01 mov eax, [esp+0x24]
    c.esi = c.esi + 0x84u;  // 00095F05 add esi, 0x84
    Push(c, c.esi);  // 00095F0B push esi
    Push(c, c.eax);  // 00095F0C push eax
    Push(c, c.edi);  // 00095F0D push edi
    CallAt(c, R32(c.ebx + 0x4u), 0x00095F11);  // 00095F0E call [ebx+0x04]
    c.edi = Pop(c);  // 00095F11 pop edi
    c.esi = Pop(c);  // 00095F12 pop esi
    c.ebx = Pop(c);  // 00095F13 pop ebx
    c.esp = c.ebp;  // 00095F14 mov esp, ebp
    c.ebp = Pop(c);  // 00095F16 pop ebp
    return Ret(c, 0x4);  // 00095F17 ret 0x04
}

// FxOp_AddToList (0009EAB0)
// an op (ecx) added to the draw list: when its sphere (the fourth argument, copied to a 16-byte aligned local) is in
// view (0x29200 with its radius), a node (0x90 bytes from the frame's buffer 0x9025a8, aligned 16; table `node_table`,
// +0x7c 0, +0x80 the op) set up (0x9ef90, its depth on the x87 stack) and added to the scene (0x9e490); 1, 0 when out
// of view, 2 when the buffer gives no node
void FxOp_AddToList(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0009EAB0 push ebp
    c.ebp = c.esp;  // 0009EAB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009EAB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0009EAB6 sub esp, 0x14
    Push(c, c.ebx);  // 0009EAB9 push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 0009EABA mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 0009EABD push esi
    Push(c, c.edi);  // 0009EABE push edi
    c.edi = c.ecx;  // 0009EABF mov edi, ecx
    c.eax = c.ebx;  // 0009EAC1 mov eax, ebx
    c.ecx = R32(c.eax);  // 0009EAC3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009EAC5 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009EAC8 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009EACC mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0009EACF mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0009EAD3 mov edx, [eax+0x0C]
    c.eax = R32(c.ebx + 0xCu);  // 0009EAD6 mov eax, [ebx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0009EAD9 mov [esp+0x18], ecx
    Push(c, c.eax);  // 0009EADD push eax
    c.ecx = c.esp + 0x14u;  // 0009EADE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0009EAE2 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0009EAE3 mov [esp+0x24], edx
    CallAt(c, 0x00029200, 0x0009EAEC);  // 0009EAE7 call 0x00029200
    c.esp = c.esp + 0x8u;  // 0009EAEC add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0009EAF1 jnz 0x0009EAFE
        c.eax = 0u;  // 0009EAF3 xor eax, eax
        c.edi = Pop(c);  // 0009EAF5 pop edi
        c.esi = Pop(c);  // 0009EAF6 pop esi
        c.ebx = Pop(c);  // 0009EAF7 pop ebx
        c.esp = c.ebp;  // 0009EAF8 mov esp, ebp
        c.ebp = Pop(c);  // 0009EAFA pop ebp
        return Ret(c, 0x18);  // 0009EAFB ret 0x18
    }
    c.esi = R32(0x9025A8u);  // 0009EAFE mov esi, [0x009025A8]
    c.esi = c.esi + 0xFu;  // 0009EB04 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 0009EB07 and esi, 0xFFFFFFF0
    ua = c.esi;
    c.edx = c.esi + 0x90u;  // 0009EB0A lea edx, [esi+0x90]
    W32(0x9025A8u, c.edx);  // 0009EB10 mov [0x009025A8], edx
    if (ua != 0) {  // 0009EB16 jz 0x0009EB67
        c.eax = R32(c.ebp + 0x1Cu);  // 0009EB18 mov eax, [ebp+0x1C]
        c.ecx = R32(c.ebp + 0x18u);  // 0009EB1B mov ecx, [ebp+0x18]
        c.edx = R32(c.ebp + 0x10u);  // 0009EB1E mov edx, [ebp+0x10]
        Push(c, c.eax);  // 0009EB21 push eax
        c.eax = R32(c.ebp + 0xCu);  // 0009EB22 mov eax, [ebp+0x0C]
        Push(c, c.ecx);  // 0009EB25 push ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0009EB26 mov ecx, [ebp+0x08]
        Push(c, c.ebx);  // 0009EB29 push ebx
        Push(c, c.edx);  // 0009EB2A push edx
        Push(c, c.eax);  // 0009EB2B push eax
        Push(c, c.ecx);  // 0009EB2C push ecx
        W32(c.esi + 0x7Cu, 0x0u);  // 0009EB2D mov dword ptr [esi+0x7C], 0x00
        W32(c.esi, 0x7C7D3Cu);  // 0009EB34 mov dword ptr [esi], 0x7C7D3C
        Push(c, c.esi);  // 0009EB3A push esi
        c.ecx = c.edi;  // 0009EB3B mov ecx, edi
        W32(c.esi + 0x80u, c.edi);  // 0009EB3D mov [esi+0x80], edi
        CallAt(c, 0x0009EF90, 0x0009EB48);  // 0009EB43 call 0x0009EF90
        FstpF(c, c.esp + 0xCu);  // 0009EB48 fstp [esp+0x0C]
        c.edx = R32(c.esp + 0xCu);  // 0009EB4C mov edx, [esp+0x0C]
        Push(c, c.edx);  // 0009EB50 push edx
        Push(c, c.esi);  // 0009EB51 push esi
        c.ecx = c.edi;  // 0009EB52 mov ecx, edi
        CallAt(c, 0x0009E490, 0x0009EB59);  // 0009EB54 call 0x0009E490
        c.eax = 0x1u;  // 0009EB59 mov eax, 0x01
        c.edi = Pop(c);  // 0009EB5E pop edi
        c.esi = Pop(c);  // 0009EB5F pop esi
        c.ebx = Pop(c);  // 0009EB60 pop ebx
        c.esp = c.ebp;  // 0009EB61 mov esp, ebp
        c.ebp = Pop(c);  // 0009EB63 pop ebp
        return Ret(c, 0x18);  // 0009EB64 ret 0x18
    }
    c.edi = Pop(c);  // 0009EB67 pop edi
    c.esi = Pop(c);  // 0009EB68 pop esi
    c.eax = 0x2u;  // 0009EB69 mov eax, 0x02
    c.ebx = Pop(c);  // 0009EB6E pop ebx
    c.esp = c.ebp;  // 0009EB6F mov esp, ebp
    c.ebp = Pop(c);  // 0009EB71 pop ebp
    return Ret(c, 0x18);  // 0009EB72 ret 0x18
}

// FxOp_AddToList_0009EDC0 (0009EDC0)
// an op (ecx) added to the draw list: when its sphere (the fourth argument, copied to a 16-byte aligned local) is in
// view (0x29200 with its radius), a node (0x90 bytes from the frame's buffer 0x9025a8, aligned 16; table `node_table`,
// +0x7c 0, +0x80 the op) set up (0x9ef90, its depth on the x87 stack) and added to the scene (0x9e490); 1, 0 when out
// of view, 2 when the buffer gives no node
void FxOp_AddToList_0009EDC0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0009EDC0 push ebp
    c.ebp = c.esp;  // 0009EDC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009EDC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0009EDC6 sub esp, 0x14
    Push(c, c.ebx);  // 0009EDC9 push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 0009EDCA mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 0009EDCD push esi
    Push(c, c.edi);  // 0009EDCE push edi
    c.edi = c.ecx;  // 0009EDCF mov edi, ecx
    c.eax = c.ebx;  // 0009EDD1 mov eax, ebx
    c.ecx = R32(c.eax);  // 0009EDD3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009EDD5 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009EDD8 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009EDDC mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0009EDDF mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0009EDE3 mov edx, [eax+0x0C]
    c.eax = R32(c.ebx + 0xCu);  // 0009EDE6 mov eax, [ebx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0009EDE9 mov [esp+0x18], ecx
    Push(c, c.eax);  // 0009EDED push eax
    c.ecx = c.esp + 0x14u;  // 0009EDEE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0009EDF2 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0009EDF3 mov [esp+0x24], edx
    CallAt(c, 0x00029200, 0x0009EDFC);  // 0009EDF7 call 0x00029200
    c.esp = c.esp + 0x8u;  // 0009EDFC add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0009EE01 jnz 0x0009EE0E
        c.eax = 0u;  // 0009EE03 xor eax, eax
        c.edi = Pop(c);  // 0009EE05 pop edi
        c.esi = Pop(c);  // 0009EE06 pop esi
        c.ebx = Pop(c);  // 0009EE07 pop ebx
        c.esp = c.ebp;  // 0009EE08 mov esp, ebp
        c.ebp = Pop(c);  // 0009EE0A pop ebp
        return Ret(c, 0x18);  // 0009EE0B ret 0x18
    }
    c.esi = R32(0x9025A8u);  // 0009EE0E mov esi, [0x009025A8]
    c.esi = c.esi + 0xFu;  // 0009EE14 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 0009EE17 and esi, 0xFFFFFFF0
    ua = c.esi;
    c.edx = c.esi + 0x90u;  // 0009EE1A lea edx, [esi+0x90]
    W32(0x9025A8u, c.edx);  // 0009EE20 mov [0x009025A8], edx
    if (ua != 0) {  // 0009EE26 jz 0x0009EE77
        c.eax = R32(c.ebp + 0x1Cu);  // 0009EE28 mov eax, [ebp+0x1C]
        c.ecx = R32(c.ebp + 0x18u);  // 0009EE2B mov ecx, [ebp+0x18]
        c.edx = R32(c.ebp + 0x10u);  // 0009EE2E mov edx, [ebp+0x10]
        Push(c, c.eax);  // 0009EE31 push eax
        c.eax = R32(c.ebp + 0xCu);  // 0009EE32 mov eax, [ebp+0x0C]
        Push(c, c.ecx);  // 0009EE35 push ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0009EE36 mov ecx, [ebp+0x08]
        Push(c, c.ebx);  // 0009EE39 push ebx
        Push(c, c.edx);  // 0009EE3A push edx
        Push(c, c.eax);  // 0009EE3B push eax
        Push(c, c.ecx);  // 0009EE3C push ecx
        W32(c.esi + 0x7Cu, 0x0u);  // 0009EE3D mov dword ptr [esi+0x7C], 0x00
        W32(c.esi, 0x7C75BCu);  // 0009EE44 mov dword ptr [esi], 0x7C75BC
        Push(c, c.esi);  // 0009EE4A push esi
        c.ecx = c.edi;  // 0009EE4B mov ecx, edi
        W32(c.esi + 0x80u, c.edi);  // 0009EE4D mov [esi+0x80], edi
        CallAt(c, 0x0009EF90, 0x0009EE58);  // 0009EE53 call 0x0009EF90
        FstpF(c, c.esp + 0xCu);  // 0009EE58 fstp [esp+0x0C]
        c.edx = R32(c.esp + 0xCu);  // 0009EE5C mov edx, [esp+0x0C]
        Push(c, c.edx);  // 0009EE60 push edx
        Push(c, c.esi);  // 0009EE61 push esi
        c.ecx = c.edi;  // 0009EE62 mov ecx, edi
        CallAt(c, 0x0009E490, 0x0009EE69);  // 0009EE64 call 0x0009E490
        c.eax = 0x1u;  // 0009EE69 mov eax, 0x01
        c.edi = Pop(c);  // 0009EE6E pop edi
        c.esi = Pop(c);  // 0009EE6F pop esi
        c.ebx = Pop(c);  // 0009EE70 pop ebx
        c.esp = c.ebp;  // 0009EE71 mov esp, ebp
        c.ebp = Pop(c);  // 0009EE73 pop ebp
        return Ret(c, 0x18);  // 0009EE74 ret 0x18
    }
    c.edi = Pop(c);  // 0009EE77 pop edi
    c.esi = Pop(c);  // 0009EE78 pop esi
    c.eax = 0x2u;  // 0009EE79 mov eax, 0x02
    c.ebx = Pop(c);  // 0009EE7E pop ebx
    c.esp = c.ebp;  // 0009EE7F mov esp, ebp
    c.ebp = Pop(c);  // 0009EE81 pop ebp
    return Ret(c, 0x18);  // 0009EE82 ret 0x18
}

// FxOp_AddToList_0009F0F0 (0009F0F0)
// an op (ecx) added to the draw list: when its sphere (the fourth argument, copied to a 16-byte aligned local) is in
// view (0x29200 with its radius), a node (0x90 bytes from the frame's buffer 0x9025a8, aligned 16; table `node_table`,
// +0x7c 0, +0x80 the op) set up (0x9ef90, its depth on the x87 stack) and added to the scene (0x9e490); 1, 0 when out
// of view, 2 when the buffer gives no node
void FxOp_AddToList_0009F0F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0009F0F0 push ebp
    c.ebp = c.esp;  // 0009F0F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009F0F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 0009F0F6 sub esp, 0x14
    Push(c, c.ebx);  // 0009F0F9 push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 0009F0FA mov ebx, [ebp+0x14]
    Push(c, c.esi);  // 0009F0FD push esi
    Push(c, c.edi);  // 0009F0FE push edi
    c.edi = c.ecx;  // 0009F0FF mov edi, ecx
    c.eax = c.ebx;  // 0009F101 mov eax, ebx
    c.ecx = R32(c.eax);  // 0009F103 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0009F105 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 0009F108 mov [esp+0x10], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0009F10C mov ecx, [eax+0x08]
    W32(c.esp + 0x14u, c.edx);  // 0009F10F mov [esp+0x14], edx
    c.edx = R32(c.eax + 0xCu);  // 0009F113 mov edx, [eax+0x0C]
    c.eax = R32(c.ebx + 0xCu);  // 0009F116 mov eax, [ebx+0x0C]
    W32(c.esp + 0x18u, c.ecx);  // 0009F119 mov [esp+0x18], ecx
    Push(c, c.eax);  // 0009F11D push eax
    c.ecx = c.esp + 0x14u;  // 0009F11E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0009F122 push ecx
    W32(c.esp + 0x24u, c.edx);  // 0009F123 mov [esp+0x24], edx
    CallAt(c, 0x00029200, 0x0009F12C);  // 0009F127 call 0x00029200
    c.esp = c.esp + 0x8u;  // 0009F12C add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0009F131 jnz 0x0009F13E
        c.eax = 0u;  // 0009F133 xor eax, eax
        c.edi = Pop(c);  // 0009F135 pop edi
        c.esi = Pop(c);  // 0009F136 pop esi
        c.ebx = Pop(c);  // 0009F137 pop ebx
        c.esp = c.ebp;  // 0009F138 mov esp, ebp
        c.ebp = Pop(c);  // 0009F13A pop ebp
        return Ret(c, 0x18);  // 0009F13B ret 0x18
    }
    c.esi = R32(0x9025A8u);  // 0009F13E mov esi, [0x009025A8]
    c.esi = c.esi + 0xFu;  // 0009F144 add esi, 0x0F
    c.esi = c.esi & 0xFFFFFFF0u;  // 0009F147 and esi, 0xFFFFFFF0
    ua = c.esi;
    c.edx = c.esi + 0x90u;  // 0009F14A lea edx, [esi+0x90]
    W32(0x9025A8u, c.edx);  // 0009F150 mov [0x009025A8], edx
    if (ua != 0) {  // 0009F156 jz 0x0009F1A7
        c.eax = R32(c.ebp + 0x1Cu);  // 0009F158 mov eax, [ebp+0x1C]
        c.ecx = R32(c.ebp + 0x18u);  // 0009F15B mov ecx, [ebp+0x18]
        c.edx = R32(c.ebp + 0x10u);  // 0009F15E mov edx, [ebp+0x10]
        Push(c, c.eax);  // 0009F161 push eax
        c.eax = R32(c.ebp + 0xCu);  // 0009F162 mov eax, [ebp+0x0C]
        Push(c, c.ecx);  // 0009F165 push ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0009F166 mov ecx, [ebp+0x08]
        Push(c, c.ebx);  // 0009F169 push ebx
        Push(c, c.edx);  // 0009F16A push edx
        Push(c, c.eax);  // 0009F16B push eax
        Push(c, c.ecx);  // 0009F16C push ecx
        W32(c.esi + 0x7Cu, 0x0u);  // 0009F16D mov dword ptr [esi+0x7C], 0x00
        W32(c.esi, 0x7C733Cu);  // 0009F174 mov dword ptr [esi], 0x7C733C
        Push(c, c.esi);  // 0009F17A push esi
        c.ecx = c.edi;  // 0009F17B mov ecx, edi
        W32(c.esi + 0x80u, c.edi);  // 0009F17D mov [esi+0x80], edi
        CallAt(c, 0x0009EF90, 0x0009F188);  // 0009F183 call 0x0009EF90
        FstpF(c, c.esp + 0xCu);  // 0009F188 fstp [esp+0x0C]
        c.edx = R32(c.esp + 0xCu);  // 0009F18C mov edx, [esp+0x0C]
        Push(c, c.edx);  // 0009F190 push edx
        Push(c, c.esi);  // 0009F191 push esi
        c.ecx = c.edi;  // 0009F192 mov ecx, edi
        CallAt(c, 0x0009E490, 0x0009F199);  // 0009F194 call 0x0009E490
        c.eax = 0x1u;  // 0009F199 mov eax, 0x01
        c.edi = Pop(c);  // 0009F19E pop edi
        c.esi = Pop(c);  // 0009F19F pop esi
        c.ebx = Pop(c);  // 0009F1A0 pop ebx
        c.esp = c.ebp;  // 0009F1A1 mov esp, ebp
        c.ebp = Pop(c);  // 0009F1A3 pop ebp
        return Ret(c, 0x18);  // 0009F1A4 ret 0x18
    }
    c.edi = Pop(c);  // 0009F1A7 pop edi
    c.esi = Pop(c);  // 0009F1A8 pop esi
    c.eax = 0x2u;  // 0009F1A9 mov eax, 0x02
    c.ebx = Pop(c);  // 0009F1AE pop ebx
    c.esp = c.ebp;  // 0009F1AF mov esp, ebp
    c.ebp = Pop(c);  // 0009F1B1 pop ebp
    return Ret(c, 0x18);  // 0009F1B2 ret 0x18
}

// FxEmitterList_Add (0009F2D0)
// an emitter added to a list (ecx): 0xd0 bytes from the particle pool's manager (0x909f64 +8, 0x9ba90), set up
// (0x97a10 with the four arguments), given the list's count as its index (+0xac) and pushed (0x9f570 on +4); when
// the set-up fails it is released (0x971a0) and its slot handed back; eax the emitter or 0
void FxEmitterList_Add(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0009F2D0 push ecx
    Push(c, c.esi);  // 0009F2D1 push esi
    Push(c, c.edi);  // 0009F2D2 push edi
    c.edi = c.ecx;  // 0009F2D3 mov edi, ecx
    c.ecx = R32(0x909F64u);  // 0009F2D5 mov ecx, [0x00909F64]
    Push(c, 0xD0u);  // 0009F2DB push 0xD0
    c.ecx = c.ecx + 0x8u;  // 0009F2E0 add ecx, 0x08
    CallAt(c, 0x0009BA90, 0x0009F2E8);  // 0009F2E3 call 0x0009BA90
    c.esi = c.eax;  // 0009F2E8 mov esi, eax
    ua = c.esi;
    W32(c.esp + 0x8u, c.esi);  // 0009F2EC mov [esp+0x08], esi
    if (ua != 0) {  // 0009F2F0 jz 0x0009F328
        c.eax = R32(c.esp + 0x1Cu);  // 0009F2F2 mov eax, [esp+0x1C]
        c.ecx = R32(c.esp + 0x18u);  // 0009F2F6 mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x14u);  // 0009F2FA mov edx, [esp+0x14]
        Push(c, c.eax);  // 0009F2FE push eax
        c.eax = R32(c.esp + 0x14u);  // 0009F2FF mov eax, [esp+0x14]
        Push(c, c.ecx);  // 0009F303 push ecx
        Push(c, c.edx);  // 0009F304 push edx
        Push(c, c.eax);  // 0009F305 push eax
        c.ecx = c.esi;  // 0009F306 mov ecx, esi
        CallAt(c, 0x00097A10, 0x0009F30D);  // 0009F308 call 0x00097A10
        if (c.eax != 0) goto loc_0009F330;  // 0009F30F jnz 0x0009F330
        Push(c, c.eax);  // 0009F311 push eax
        c.ecx = c.esi;  // 0009F312 mov ecx, esi
        CallAt(c, 0x000971A0, 0x0009F319);  // 0009F314 call 0x000971A0
        c.ecx = R32(0x909F64u);  // 0009F319 mov ecx, [0x00909F64]
        Push(c, c.esi);  // 0009F31F push esi
        c.ecx = c.ecx + 0x8u;  // 0009F320 add ecx, 0x08
        CallAt(c, 0x0009B770, 0x0009F328);  // 0009F323 call 0x0009B770
    }
    c.edi = Pop(c);  // 0009F328 pop edi
    c.eax = 0u;  // 0009F329 xor eax, eax
    c.esi = Pop(c);  // 0009F32B pop esi
    c.ecx = Pop(c);  // 0009F32C pop ecx
    return Ret(c, 0x10);  // 0009F32D ret 0x10
loc_0009F330:
    SetLow16(c.ecx, uint32_t(R16(c.edi + 0xAu)));  // 0009F330 mov cx, word ptr [edi+0x0A]
    c.edx = c.esp + 0x8u;  // 0009F334 lea edx, [esp+0x08]
    W16(c.esi + 0xACu, uint16_t((c.ecx & 0xFFFF)));  // 0009F338 mov word ptr [esi+0xAC], cx
    Push(c, c.edx);  // 0009F33F push edx
    c.ecx = c.edi + 0x4u;  // 0009F340 lea ecx, [edi+0x04]
    CallAt(c, 0x0009F570, 0x0009F348);  // 0009F343 call 0x0009F570
    c.edi = Pop(c);  // 0009F348 pop edi
    c.eax = c.esi;  // 0009F349 mov eax, esi
    c.esi = Pop(c);  // 0009F34B pop esi
    c.ecx = Pop(c);  // 0009F34C pop ecx
    return Ret(c, 0x10);  // 0009F34D ret 0x10
}

// FxEmitterList_Remove (0009F350)
// an emitter taken out of a list (ecx: emitters +4, count word +0xa): released (0x971a0 with the argument) and its
// slot handed back to the particle pool's manager (0x909f64 +8, 0x9b770), the list's last emitter moved into its
// index (+0xac, then none), the count lowered; eax the count as a word less one
void FxEmitterList_Remove(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0009F350 mov eax, [esp+0x08]
    Push(c, c.ebx);  // 0009F354 push ebx
    Push(c, c.esi);  // 0009F355 push esi
    Push(c, c.edi);  // 0009F356 push edi
    c.edi = R32(c.esp + 0x10u);  // 0009F357 mov edi, [esp+0x10]
    c.ebx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0xACu)))));  // 0009F35B movsx ebx, word ptr [edi+0xAC]
    c.esi = c.ecx;  // 0009F362 mov esi, ecx
    Push(c, c.eax);  // 0009F364 push eax
    c.ecx = c.edi;  // 0009F365 mov ecx, edi
    CallAt(c, 0x000971A0, 0x0009F36C);  // 0009F367 call 0x000971A0
    c.ecx = R32(0x909F64u);  // 0009F36C mov ecx, [0x00909F64]
    Push(c, c.edi);  // 0009F372 push edi
    c.ecx = c.ecx + 0x8u;  // 0009F373 add ecx, 0x08
    CallAt(c, 0x0009B770, 0x0009F37B);  // 0009F376 call 0x0009B770
    W16(c.edi + 0xACu, uint16_t(0xFFFFu));  // 0009F37B mov word ptr [edi+0xAC], 0xFFFF
    if (int16_t(uint32_t(R16(c.esi + 0xAu))) > int16_t(0x1u)) {  // 0009F389 jle 0x0009F3A8
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0xAu)))));  // 0009F38B movsx ecx, word ptr [esi+0x0A]
        c.edx = R32(c.esi + 0x4u);  // 0009F38F mov edx, [esi+0x04]
        c.ecx = R32(c.edx + c.ecx * 4 - 0x4u);  // 0009F392 mov ecx, [edx+ecx*4-0x04]
        c.eax = c.edx;  // 0009F396 mov eax, edx
        W32(c.eax + c.ebx * 4, c.ecx);  // 0009F398 mov [eax+ebx*4], ecx
        c.edx = R32(c.esi + 0x4u);  // 0009F39B mov edx, [esi+0x04]
        c.eax = R32(c.edx + c.ebx * 4);  // 0009F39E mov eax, [edx+ebx*4]
        W16(c.eax + 0xACu, uint16_t((c.ebx & 0xFFFF)));  // 0009F3A1 mov word ptr [eax+0xAC], bx
    }
    c.eax = 0u;  // 0009F3A8 xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.esi + 0xAu)));  // 0009F3AA mov ax, word ptr [esi+0x0A]
    if ((c.eax & 0xFFFF) != 0) {  // 0009F3B1 jz 0x0009F3B8
        c.eax = c.eax - 1u;  // 0009F3B3 dec eax
        W16(c.esi + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 0009F3B4 mov word ptr [esi+0x0A], ax
    }
    c.edi = Pop(c);  // 0009F3B8 pop edi
    c.esi = Pop(c);  // 0009F3B9 pop esi
    c.ebx = Pop(c);  // 0009F3BA pop ebx
    return Ret(c, 0x8);  // 0009F3BB ret 0x08
}

// apsPtrVector_PushBack (0009F570)
// apsPtrVector_PushBack: a pointer (read through value) added at the end; when full the vector moves to a new block
// (one more pointer up to 3, then four more), the old block freed. eax 1, or 0 when the allocation fails
void apsPtrVector_PushBack(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0009F570 push ecx
    Push(c, c.esi);  // 0009F571 push esi
    c.esi = c.ecx;  // 0009F572 mov esi, ecx
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x6u)));  // 0009F574 mov ax, word ptr [esi+0x06]
    if (int16_t((c.eax & 0xFFFF)) < int16_t(uint32_t(R16(c.esi + 0x4u)))) goto loc_0009F642;  // 0009F57C jl 0x0009F642
    Push(c, c.ebx);  // 0009F582 push ebx
    c.ebx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0009F583 movsx ebx, ax
    if (int32_t(c.ebx) > int32_t(0x3u)) {  // 0009F589 jle 0x0009F594
        c.eax = c.ebx + 0x4u;  // 0009F58B lea eax, [ebx+0x04]
        W32(c.esp + 0x8u, c.eax);  // 0009F58E mov [esp+0x08], eax
        goto loc_0009F59B;  // 0009F592 jmp 0x0009F59B
    }
    c.ecx = c.ebx + 0x1u;  // 0009F594 lea ecx, [ebx+0x01]
    W32(c.esp + 0x8u, c.ecx);  // 0009F597 mov [esp+0x08], ecx
loc_0009F59B:
    c.eax = R32(c.esp + 0x8u);  // 0009F59B mov eax, [esp+0x08]
    c.ecx = R32(0x8BB760u);  // 0009F59F mov ecx, [0x008BB760]
    Push(c, c.ebp);  // 0009F5A5 push ebp
    c.ebp = R32(0x909948u);  // 0009F5A6 mov ebp, [0x00909948]
    Push(c, c.edi);  // 0009F5AC push edi
    Push(c, 0x4u);  // 0009F5AD push 0x04
    c.eax = c.eax << 2u;  // 0009F5AF shl eax, 0x02
    W32(0x909948u, 0x0u);  // 0009F5B2 mov dword ptr [0x00909948], 0x00
    c.edx = R32(c.ecx);  // 0009F5BC mov edx, [ecx]
    Push(c, c.eax);  // 0009F5BE push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0009F5C2);  // 0009F5BF call [edx+0x04]
    c.edi = c.eax;  // 0009F5C2 mov edi, eax
    c.eax = 0u;  // 0009F5C4 xor eax, eax
    ua = c.edi;
    W32(0x909948u, c.ebp);  // 0009F5C8 mov [0x00909948], ebp
    if (ua == 0) goto loc_0009F63A;  // 0009F5CE jz 0x0009F63A
    if (int32_t(c.ebx) <= 0) goto loc_0009F5E1;  // 0009F5D2 jle 0x0009F5E1
loc_0009F5D4:
    c.ecx = R32(c.esi);  // 0009F5D4 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 0009F5D6 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 0009F5D9 mov [edi+eax*4], edx
    c.eax = c.eax + 1u;  // 0009F5DC inc eax
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_0009F5D4;  // 0009F5DF jl 0x0009F5D4
loc_0009F5E1:
    if (R32(c.esi) != 0x0u) {  // 0009F5E4 jz 0x0009F616
        c.ebp = R32(0x909948u);  // 0009F5E6 mov ebp, [0x00909948]
        c.ecx = R32(0x8BB760u);  // 0009F5EC mov ecx, [0x008BB760]
        W32(0x909948u, 0x0u);  // 0009F5F2 mov dword ptr [0x00909948], 0x00
        c.edx = R32(c.esi);  // 0009F5FC mov edx, [esi]
        c.eax = R32(c.ecx);  // 0009F5FE mov eax, [ecx]
        Push(c, c.edx);  // 0009F600 push edx
        CallAt(c, R32(c.eax + 0x8u), 0x0009F604);  // 0009F601 call [eax+0x08]
        c.eax = 0u;  // 0009F604 xor eax, eax
        W32(0x909948u, c.ebp);  // 0009F606 mov [0x00909948], ebp
        W32(c.esi, c.eax);  // 0009F60C mov [esi], eax
        W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 0009F60E mov word ptr [esi+0x04], ax
        W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 0009F612 mov word ptr [esi+0x06], ax
    }
    SetLow16(c.eax, uint32_t(R16(c.esp + 0x10u)));  // 0009F616 mov ax, word ptr [esp+0x10]
    c.edx = R32(c.esp + 0x18u);  // 0009F61B mov edx, [esp+0x18]
    W16(c.esi + 0x4u, uint16_t((c.eax & 0xFFFF)));  // 0009F61F mov word ptr [esi+0x04], ax
    W16(c.esi + 0x6u, uint16_t((c.ebx & 0xFFFF)));  // 0009F623 mov word ptr [esi+0x06], bx
    W32(c.esi, c.edi);  // 0009F627 mov [esi], edi
    c.eax = R32(c.edx);  // 0009F629 mov eax, [edx]
    c.ecx = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 0009F62B movsx ecx, bx
    W32(c.edi + c.ecx * 4, c.eax);  // 0009F62E mov [edi+ecx*4], eax
    W16(c.esi + 0x6u, uint16_t(uint32_t(R16(c.esi + 0x6u)) + 1u));  // 0009F631 inc word ptr [esi+0x06]
    c.eax = 0x1u;  // 0009F635 mov eax, 0x01
loc_0009F63A:
    c.edi = Pop(c);  // 0009F63A pop edi
    c.ebp = Pop(c);  // 0009F63B pop ebp
    c.ebx = Pop(c);  // 0009F63C pop ebx
    c.esi = Pop(c);  // 0009F63D pop esi
    c.ecx = Pop(c);  // 0009F63E pop ecx
    return Ret(c, 0x4);  // 0009F63F ret 0x04
loc_0009F642:
    c.edx = R32(c.esi);  // 0009F642 mov edx, [esi]
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 0009F644 movsx ecx, ax
    c.eax = R32(c.esp + 0xCu);  // 0009F647 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 0009F64B mov eax, [eax]
    W32(c.edx + c.ecx * 4, c.eax);  // 0009F64D mov [edx+ecx*4], eax
    W16(c.esi + 0x6u, uint16_t(uint32_t(R16(c.esi + 0x6u)) + 1u));  // 0009F650 inc word ptr [esi+0x06]
    c.eax = 0x1u;  // 0009F654 mov eax, 0x01
    c.esi = Pop(c);  // 0009F659 pop esi
    c.ecx = Pop(c);  // 0009F65A pop ecx
    return Ret(c, 0x4);  // 0009F65B ret 0x04
}

// Quat_RotateVector (0009F6C0)
// Quat_RotateVector: the vector (three floats, in place) rotated by the quaternion q (x, y, z, w): q * (v, 0) * the
// conjugate of q, the conjugate's parts taken as 0 - each. The game leaves the second result (before its last sum) in
// its argument's slot (arg_slot). edx the quaternion's w bits
void Quat_RotateVector(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0009F6C0 sub esp, 0x10
    c.xmm[6] = X86Xmm{};  // 0009F6C3 xorps xmm6, xmm6
    c.eax = R32(c.esp + 0x14u);  // 0009F6C6 mov eax, [esp+0x14]
    LoadSS(c, 7, R32(c.eax));  // 0009F6CA movss xmm7, dword ptr [eax]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0009F6CE movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 5, R32(c.eax + 0x4u));  // 0009F6D3 movss xmm5, dword ptr [eax+0x04]
    LoadSS(c, 3, R32(c.ecx));  // 0009F6D8 movss xmm3, dword ptr [ecx]
    c.xmm[1] = c.xmm[6];  // 0009F6DC movaps xmm1, xmm6
    Push(c, c.esi);  // 0009F6DF push esi
    c.edx = c.ecx;  // 0009F6E0 mov edx, ecx
    c.esi = R32(c.edx);  // 0009F6E2 mov esi, [edx]
    W32(c.esp + 0x4u, c.esi);  // 0009F6E4 mov [esp+0x04], esi
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x4u);  // 0009F6E8 subss xmm1, [esp+0x04]
    c.esi = R32(c.edx + 0x4u);  // 0009F6EE mov esi, [edx+0x04]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 0009F6F1 movss [esp+0x04], xmm1
    c.xmm[1] = c.xmm[6];  // 0009F6F7 movaps xmm1, xmm6
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0009F6FA mulss xmm3, xmm0
    W32(c.esp + 0x8u, c.esi);  // 0009F6FE mov [esp+0x08], esi
    c.esi = R32(c.edx + 0x8u);  // 0009F702 mov esi, [edx+0x08]
    W32(c.esp + 0xCu, c.esi);  // 0009F705 mov [esp+0x0C], esi
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xCu);  // 0009F709 subss xmm1, [esp+0x0C]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0009F70F movss [esp+0x0C], xmm1
    c.xmm[1] = c.xmm[0];  // 0009F715 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 0009F718 mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0xCu));  // 0009F71D mulss xmm0, [ecx+0x0C]
    c.xmm[2] = c.xmm[7];  // 0009F722 movaps xmm2, xmm7
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx + 0xCu));  // 0009F725 mulss xmm2, [ecx+0x0C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0009F72A addss xmm2, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 0009F72E movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 0009F732 mulss xmm1, xmm6
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0009F736 addss xmm2, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 0009F73A movss xmm1, dword ptr [ecx+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0009F73F mulss xmm1, xmm5
    c.edx = R32(c.edx + 0xCu);  // 0009F743 mov edx, [edx+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0009F746 subss xmm2, xmm1
    c.xmm[1] = c.xmm[5];  // 0009F74A movaps xmm1, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0xCu));  // 0009F74D mulss xmm1, [ecx+0x0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 0009F752 subss xmm1, xmm3
    LoadSS(c, 3, R32(c.ecx + 0x8u));  // 0009F756 movss xmm3, dword ptr [ecx+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0009F75B mulss xmm3, xmm7
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0009F75F addss xmm1, xmm3
    LoadSS(c, 3, R32(c.ecx + 0x4u));  // 0009F763 movss xmm3, dword ptr [ecx+0x04]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 0009F768 mulss xmm3, xmm6
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0009F76C addss xmm1, xmm3
    LoadSS(c, 3, R32(c.ecx));  // 0009F770 movss xmm3, dword ptr [ecx]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 0009F774 mulss xmm3, xmm5
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.ecx + 0x4u));  // 0009F778 mulss xmm5, [ecx+0x04]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0009F77D addss xmm3, xmm0
    c.xmm[4] = c.xmm[6];  // 0009F781 movaps xmm4, xmm6
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(c.esp + 0x8u);  // 0009F784 subss xmm4, [esp+0x08]
    c.xmm[0] = c.xmm[7];  // 0009F78A movaps xmm0, xmm7
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 0009F78D mulss xmm0, [ecx+0x04]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 0009F792 subss xmm3, xmm0
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 0009F796 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0009F79B mulss xmm0, xmm6
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0009F79F addss xmm3, xmm0
    LoadSS(c, 0, R32(c.ecx + 0xCu));  // 0009F7A3 movss xmm0, dword ptr [ecx+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 0009F7A8 mulss xmm0, xmm6
    LoadSS(c, 6, R32(c.ecx));  // 0009F7AC movss xmm6, dword ptr [ecx]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 0009F7B0 mulss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0xCu));  // 0009F7B4 movss xmm7, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 0009F7BA subss xmm0, xmm6
    LoadSS(c, 6, R32(c.ecx + 0x8u));  // 0009F7BE movss xmm6, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[5].f[0];  // 0009F7C3 subss xmm0, xmm5
    LoadSS(c, 5, R32(c.eax + 0x8u));  // 0009F7C7 movss xmm5, dword ptr [eax+0x08]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 0009F7CC mulss xmm6, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[6].f[0];  // 0009F7D0 subss xmm0, xmm6
    W32(c.esp + 0x10u, c.edx);  // 0009F7D4 mov [esp+0x10], edx
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 0009F7D8 movss xmm6, dword ptr [esp+0x10]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 0009F7DE mulss xmm6, xmm2
    c.xmm[5] = c.xmm[1];  // 0009F7E2 movaps xmm5, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0xCu));  // 0009F7E5 mulss xmm5, [esp+0x0C]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0009F7EB addss xmm5, xmm6
    c.xmm[6] = c.xmm[0];  // 0009F7EF movaps xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x4u));  // 0009F7F2 mulss xmm6, [esp+0x04]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0009F7F8 addss xmm5, xmm6
    c.xmm[6] = c.xmm[3];  // 0009F7FC movaps xmm6, xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 0009F7FF mulss xmm6, xmm4
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[6].f[0];  // 0009F803 subss xmm5, xmm6
    c.xmm[6] = c.xmm[0];  // 0009F807 movaps xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 0009F80A mulss xmm6, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 0009F80E mulss xmm7, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 0009F812 mulss xmm0, [esp+0x0C]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 0009F818 subss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x10u));  // 0009F81C movss xmm7, dword ptr [esp+0x10]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 0009F822 mulss xmm7, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x4u));  // 0009F826 mulss xmm1, [esp+0x04]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 0009F82C addss xmm6, xmm7
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0009F830 mulss xmm4, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0009F834 addss xmm0, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0009F838 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0009F83C movss xmm1, dword ptr [esp+0x10]
    c.xmm[7] = c.xmm[3];  // 0009F842 movaps xmm7, xmm3
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x4u));  // 0009F845 mulss xmm7, [esp+0x04]
    W32(c.esp + 0x18u, c.xmm[6].u[0]);  // 0009F84B movss [esp+0x18], xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0009F851 mulss xmm1, xmm3
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 0009F855 addss xmm6, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0009F859 addss xmm0, xmm1
    W32(c.eax, c.xmm[5].u[0]);  // 0009F85D movss [eax], xmm5
    W32(c.eax + 0x4u, c.xmm[6].u[0]);  // 0009F861 movss [eax+0x04], xmm6
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 0009F866 movss [eax+0x08], xmm0
    c.esi = Pop(c);  // 0009F86B pop esi
    c.esp = c.esp + 0x10u;  // 0009F86C add esp, 0x10
    return Ret(c, 0x4);  // 0009F86F ret 0x04
}

// Quat_FromAxisAngle (0009FE70)
// a unit quaternion (x, y, z, w into out) for a turn of angle about axis (16-byte aligned): the half angle (by
// 0x0083eb24) through apsSinCos, the axis times its first answer, w its second, then all four divided by their length
// on the x87 (z, y, x, w squares summed; 0x0083eb20 over the root). The game's aligned frame below the return
// address (esp, at entry) takes the answers. eax: out, ecx: the second answer's slot; xmm0..xmm6 as the code leaves them
void Quat_FromAxisAngle(X86Context& c) {
    Push(c, c.ebp);  // 0009FE70 push ebp
    c.ebp = c.esp;  // 0009FE71 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0009FE73 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x3Cu;  // 0009FE76 sub esp, 0x3C
    LoadSS(c, 0, R32(c.ebp + 0xCu));  // 0009FE79 movss xmm0, dword ptr [ebp+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0009FE7E mulss xmm0, [0x0083EB24]
    Push(c, c.esi);  // 0009FE86 push esi
    c.eax = c.esp + 0x8u;  // 0009FE87 lea eax, [esp+0x08]
    c.esi = c.ecx;  // 0009FE8B mov esi, ecx
    Push(c, c.eax);  // 0009FE8D push eax
    c.ecx = c.esp + 0x10u;  // 0009FE8E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0009FE92 push ecx
    Push(c, c.ecx);  // 0009FE93 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 0009FE94 movss [esp], xmm0
    CallAt(c, 0x000A06E0, 0x0009FE9E);  // 0009FE99 call 0x000A06E0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0009FE9E movss xmm0, dword ptr [esp+0x14]
    c.eax = R32(c.ebp + 0x8u);  // 0009FEA4 mov eax, [ebp+0x08]
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 0009FEA7 movss [esi+0x0C], xmm0
    c.xmm[1] = M128(c.eax);  // 0009FEAC movaps xmm1, [eax]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0009FEAF movss xmm0, dword ptr [esp+0x18]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0009FEB5 shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[0];  // 0009FEB9 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[1]);  // 0009FEBC mulps xmm2, xmm1
    M128(c.esp + 0x1Cu) = c.xmm[2];  // 0009FEBF movaps [esp+0x1C], xmm2
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0009FEC4 movss xmm1, dword ptr [esp+0x1C]
    W32(c.esi, c.xmm[1].u[0]);  // 0009FECA movss [esi], xmm1
    c.xmm[1] = M128(c.eax);  // 0009FECE movaps xmm1, [eax]
    c.xmm[2] = c.xmm[0];  // 0009FED1 movaps xmm2, xmm0
    MulPs(c.xmm[2], c.xmm[1]);  // 0009FED4 mulps xmm2, xmm1
    M128(c.esp + 0x2Cu) = c.xmm[2];  // 0009FED7 movaps [esp+0x2C], xmm2
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0009FEDC movss xmm1, dword ptr [esp+0x30]
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 0009FEE2 movss [esi+0x04], xmm1
    c.xmm[1] = M128(c.eax);  // 0009FEE7 movaps xmm1, [eax]
    MulPs(c.xmm[0], c.xmm[1]);  // 0009FEEA mulps xmm0, xmm1
    M128(c.esp + 0x3Cu) = c.xmm[0];  // 0009FEED movaps [esp+0x3C], xmm0
    x87_push(c, double(F(c.esp + 0x44u)));  // 0009FEF2 fld [esp+0x44]
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0009FEF6 fmul [esp+0x44]
    c.esp = c.esp + 0xCu;  // 0009FEFA add esp, 0x0C
    x87_push(c, double(F(c.esp + 0x24u)));  // 0009FEFD fld [esp+0x24]
    c.eax = c.esi;  // 0009FF01 mov eax, esi
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0009FF03 fmul [esp+0x24]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0009FF07 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x10u)));  // 0009FF09 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0009FF0D fmul [esp+0x10]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0009FF11 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x8u)));  // 0009FF13 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0009FF17 fmul [esp+0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0009FF1B faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0009FF1D fsqrt
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0009FF1F fdivr [0x0083EB20]
    x87_push(c, double(F(c.esp + 0x10u)));  // 0009FF25 fld [esp+0x10]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0009FF29 fmul st0, st1
    FstpF(c, c.esi);  // 0009FF2B fstp [esi]
    x87_push(c, double(F(c.esp + 0x24u)));  // 0009FF2D fld [esp+0x24]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0009FF31 fmul st0, st1
    FstpF(c, c.esi + 0x4u);  // 0009FF33 fstp [esi+0x04]
    x87_push(c, double(F(c.esp + 0x38u)));  // 0009FF36 fld [esp+0x38]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0009FF3A fmul st0, st1
    FstpF(c, c.esi + 0x8u);  // 0009FF3C fstp [esi+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0009FF3F fmul [esp+0x08]
    FstpF(c, c.esi + 0xCu);  // 0009FF43 fstp [esi+0x0C]
    c.esi = Pop(c);  // 0009FF46 pop esi
    c.esp = c.ebp;  // 0009FF47 mov esp, ebp
    c.ebp = Pop(c);  // 0009FF49 pop ebp
    return Ret(c, 0x8);  // 0009FF4A ret 0x08
}

// Quat_FromEuler (000A00F0)
// Quat_FromEuler: three angles to a quaternion: each made by Quat_FromAxisAngle (0x9fe70) about its axis (0x7c87b0,
// 0x7c87c0, 0x7c87d0, each times 0x7c8790 lane by lane), z first, then x, then y, all in the game's 16-aligned frame
// below the entry esp, at the game's esp for each call; then y * (x * z), every product and sum in the game's order
void Quat_FromEuler(X86Context& c) {
    Push(c, c.ebp);  // 000A00F0 push ebp
    c.ebp = c.esp;  // 000A00F1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A00F3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x40u;  // 000A00F6 sub esp, 0x40
    c.eax = R32(c.ebp + 0x14u);  // 000A00F9 mov eax, [ebp+0x14]
    c.xmm[0] = M128(0x7C8790u);  // 000A00FC movaps xmm0, [0x007C8790]
    c.xmm[1] = M128(0x7C87D0u);  // 000A0103 movaps xmm1, [0x007C87D0]
    Push(c, c.eax);  // 000A010A push eax
    c.ecx = c.esp + 0x24u;  // 000A010B lea ecx, [esp+0x24]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000A010F shufps xmm0, xmm0, 0x00
    Push(c, c.ecx);  // 000A0113 push ecx
    MulPs(c.xmm[1], c.xmm[0]);  // 000A0114 mulps xmm1, xmm0
    c.ecx = c.esp + 0x8u;  // 000A0117 lea ecx, [esp+0x08]
    M128(c.esp + 0x18u) = c.xmm[0];  // 000A011B movaps [esp+0x18], xmm0
    M128(c.esp + 0x28u) = c.xmm[1];  // 000A0120 movaps [esp+0x28], xmm1
    CallAt(c, 0x0009FE70, 0x000A012A);  // 000A0125 call 0x0009FE70
    c.edx = R32(c.ebp + 0xCu);  // 000A012A mov edx, [ebp+0x0C]
    c.xmm[0] = M128(0x7C87B0u);  // 000A012D movaps xmm0, [0x007C87B0]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); MulPS(c.xmm[0], kernel::G<X86Xmm>(ea)); }  // 000A0134 mulps xmm0, [esp+0x10]
    Push(c, c.edx);  // 000A0139 push edx
    c.eax = c.esp + 0x34u;  // 000A013A lea eax, [esp+0x34]
    Push(c, c.eax);  // 000A013E push eax
    c.ecx = c.esp + 0x28u;  // 000A013F lea ecx, [esp+0x28]
    M128(c.esp + 0x38u) = c.xmm[0];  // 000A0143 movaps [esp+0x38], xmm0
    CallAt(c, 0x0009FE70, 0x000A014D);  // 000A0148 call 0x0009FE70
    c.ecx = R32(c.ebp + 0x10u);  // 000A014D mov ecx, [ebp+0x10]
    c.xmm[0] = M128(0x7C87C0u);  // 000A0150 movaps xmm0, [0x007C87C0]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); MulPS(c.xmm[0], kernel::G<X86Xmm>(ea)); }  // 000A0157 mulps xmm0, [esp+0x10]
    Push(c, c.ecx);  // 000A015C push ecx
    c.edx = c.esp + 0x34u;  // 000A015D lea edx, [esp+0x34]
    Push(c, c.edx);  // 000A0161 push edx
    c.ecx = c.esp + 0x18u;  // 000A0162 lea ecx, [esp+0x18]
    M128(c.esp + 0x38u) = c.xmm[0];  // 000A0166 movaps [esp+0x38], xmm0
    CallAt(c, 0x0009FE70, 0x000A0170);  // 000A016B call 0x0009FE70
    LoadSS(c, 4, R32(c.esp + 0x28u));  // 000A0170 movss xmm4, dword ptr [esp+0x28]
    LoadSS(c, 7, R32(c.esp + 0xCu));  // 000A0176 movss xmm7, dword ptr [esp+0x0C]
    LoadSS(c, 5, R32(c.esp + 0x20u));  // 000A017C movss xmm5, dword ptr [esp+0x20]
    LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 000A0182 movss xmm3, dword ptr [esp+0x2C]
    LoadSS(c, 6, R32(c.esp));  // 000A0188 movss xmm6, dword ptr [esp]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 000A018D movss xmm2, dword ptr [esp+0x08]
    c.xmm[1] = c.xmm[7];  // 000A0193 movaps xmm1, xmm7
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 000A0196 mulss xmm1, xmm5
    c.xmm[0] = c.xmm[4];  // 000A019A movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 000A019D mulss xmm0, [esp+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000A01A3 addss xmm0, xmm1
    c.xmm[1] = c.xmm[3];  // 000A01A7 movaps xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 000A01AA mulss xmm1, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000A01AE addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 000A01B2 movss xmm1, dword ptr [esp+0x24]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 000A01B8 mulss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000A01BC subss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 000A01C0 mulss xmm1, xmm7
    c.xmm[2] = c.xmm[4];  // 000A01C4 movaps xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 000A01C7 mulss xmm2, xmm6
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000A01CB subss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x4u));  // 000A01CF movss xmm2, dword ptr [esp+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 000A01D5 mulss xmm2, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000A01D9 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 000A01DD movss xmm2, dword ptr [esp+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 000A01E3 mulss xmm2, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 000A01E7 addss xmm1, xmm2
    c.xmm[2] = c.xmm[4];  // 000A01EB movaps xmm2, xmm4
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x8u));  // 000A01EE mulss xmm4, [esp+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 000A01F4 mulss xmm2, xmm7
    LoadSS(c, 7, R32(c.esp + 0x24u));  // 000A01F8 movss xmm7, dword ptr [esp+0x24]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 000A01FE mulss xmm7, xmm6
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 000A0202 addss xmm2, xmm7
    LoadSS(c, 7, R32(c.esp + 0x4u));  // 000A0206 movss xmm7, dword ptr [esp+0x04]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 000A020C mulss xmm7, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[7].f[0];  // 000A0210 subss xmm2, xmm7
    LoadSS(c, 7, R32(c.esp + 0x8u));  // 000A0214 movss xmm7, dword ptr [esp+0x08]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 000A021A mulss xmm7, xmm3
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0xCu));  // 000A021E mulss xmm3, [esp+0x0C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 000A0224 mulss xmm5, xmm6
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[5].f[0];  // 000A0228 subss xmm3, xmm5
    LoadSS(c, 5, R32(c.esp + 0x24u));  // 000A022C movss xmm5, dword ptr [esp+0x24]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x4u));  // 000A0232 mulss xmm5, [esp+0x04]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[5].f[0];  // 000A0238 subss xmm3, xmm5
    LoadSS(c, 5, R32(c.esp + 0x18u));  // 000A023C movss xmm5, dword ptr [esp+0x18]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 000A0242 subss xmm3, xmm4
    LoadSS(c, 4, R32(c.esp + 0x1Cu));  // 000A0246 movss xmm4, dword ptr [esp+0x1C]
    c.xmm[6] = c.xmm[5];  // 000A024C movaps xmm6, xmm5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[7].f[0]);  // 000A024F addss xmm2, xmm7
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 000A0253 movss [esp+0x2C], xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 000A0259 mulss xmm6, xmm1
    c.eax = R32(c.ebp + 0x8u);  // 000A025D mov eax, [ebp+0x08]
    c.xmm[7] = c.xmm[4];  // 000A0260 movaps xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 000A0263 mulss xmm7, xmm0
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 000A0267 addss xmm6, xmm7
    c.xmm[7] = c.xmm[3];  // 000A026B movaps xmm7, xmm3
    LoadSS(c, 3, R32(c.esp + 0x10u));  // 000A026E movss xmm3, dword ptr [esp+0x10]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 000A0274 mulss xmm7, xmm3
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 000A0278 addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x14u));  // 000A027C movss xmm7, dword ptr [esp+0x14]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 000A0282 mulss xmm7, xmm2
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 000A0286 subss xmm6, xmm7
    W32(c.esp, c.xmm[6].u[0]);  // 000A028A movss [esp], xmm6
    LoadSS(c, 6, R32(c.esp + 0x14u));  // 000A028F movss xmm6, dword ptr [esp+0x14]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x2Cu));  // 000A0295 mulss xmm6, [esp+0x2C]
    c.edx = R32(c.esp);  // 000A029B mov edx, [esp]
    c.xmm[7] = c.xmm[5];  // 000A029E movaps xmm7, xmm5
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 000A02A1 mulss xmm7, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 000A02A5 subss xmm6, xmm7
    c.xmm[7] = c.xmm[4];  // 000A02A9 movaps xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 000A02AC mulss xmm7, xmm1
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 000A02B0 addss xmm6, xmm7
    c.xmm[7] = c.xmm[2];  // 000A02B4 movaps xmm7, xmm2
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 000A02B7 mulss xmm7, xmm3
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 000A02BB addss xmm6, xmm7
    LoadSS(c, 7, R32(c.esp + 0x14u));  // 000A02BF movss xmm7, dword ptr [esp+0x14]
    W32(c.esp + 0x4u, c.xmm[6].u[0]);  // 000A02C5 movss [esp+0x04], xmm6
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 000A02CB mulss xmm7, xmm0
    c.xmm[6] = c.xmm[5];  // 000A02CF movaps xmm6, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x2Cu));  // 000A02D2 mulss xmm6, [esp+0x2C]
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 000A02D8 addss xmm6, xmm7
    c.xmm[7] = c.xmm[1];  // 000A02DC movaps xmm7, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 000A02DF mulss xmm7, xmm3
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 000A02E3 subss xmm6, xmm7
    c.xmm[7] = c.xmm[4];  // 000A02E7 movaps xmm7, xmm4
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x2Cu));  // 000A02EA mulss xmm4, [esp+0x2C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A02F0 mulss xmm0, xmm3
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 000A02F4 subss xmm4, xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000A02F8 movss xmm0, dword ptr [esp+0x14]
    c.ecx = c.eax;  // 000A02FE mov ecx, eax
    W32(c.ecx, c.edx);  // 000A0300 mov [ecx], edx
    c.edx = R32(c.esp + 0x4u);  // 000A0302 mov edx, [esp+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000A0306 mov [ecx+0x04], edx
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 000A0309 mulss xmm7, xmm2
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 000A030D addss xmm6, xmm7
    W32(c.esp + 0x8u, c.xmm[6].u[0]);  // 000A0311 movss [esp+0x08], xmm6
    c.edx = R32(c.esp + 0x8u);  // 000A0317 mov edx, [esp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000A031B mulss xmm0, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 000A031F subss xmm4, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 000A0323 mulss xmm5, xmm2
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[5].f[0];  // 000A0327 subss xmm4, xmm5
    W32(c.ecx + 0x8u, c.edx);  // 000A032B mov [ecx+0x08], edx
    W32(c.esp + 0xCu, c.xmm[4].u[0]);  // 000A032E movss [esp+0x0C], xmm4
    c.edx = R32(c.esp + 0xCu);  // 000A0334 mov edx, [esp+0x0C]
    W32(c.ecx + 0xCu, c.edx);  // 000A0338 mov [ecx+0x0C], edx
    c.esp = c.ebp;  // 000A033B mov esp, ebp
    c.ebp = Pop(c);  // 000A033D pop ebp
    return Ret(c);  // 000A033E ret
}

// apsActionRandomSpawn_Count (000A0EC0)
// a random spawn action (ecx: its generator +0xc → +0x40): the time left (the data's +0x80) run down by `time`, and
// one particle counted per interval the generator draws (its table +4: 1, the time slot) until it is above 0; the
// two argument slots reused for the running values, as the game does; the count in eax
void apsActionRandomSpawn_Count(X86Context& c) {
    float fa = 0, fb = 0;
    c.eax = R32(c.ecx + 0xCu);  // 000A0EC0 mov eax, [ecx+0x0C]
    c.xmm[1] = X86Xmm{};  // 000A0EC3 xorps xmm1, xmm1
    Push(c, c.ebx);  // 000A0EC6 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 000A0EC7 mov ebx, [esp+0x08]
    LoadSS(c, 0, R32(c.ebx + 0x80u));  // 000A0ECB movss xmm0, dword ptr [ebx+0x80]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 000A0ED3 subss xmm0, [esp+0x0C]
    Push(c, c.esi);  // 000A0ED9 push esi
    c.esi = R32(c.eax + 0x40u);  // 000A0EDA mov esi, [eax+0x40]
    Push(c, c.edi);  // 000A0EDD push edi
    c.edi = 0u;  // 000A0EDE xor edi, edi
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000A0EE3 movss [esp+0x10], xmm0
    if (!(fa >= fb)) goto loc_000A0F19;  // 000A0EE9 jb 0x000A0F19
    goto loc_000A0EF0;  // 000A0EEB jmp 0x000A0EF0
loc_000A0EF0:
    c.edx = R32(c.esi);  // 000A0EF0 mov edx, [esi]
    c.eax = c.esp + 0x14u;  // 000A0EF2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 000A0EF6 push eax
    Push(c, 0x1u);  // 000A0EF7 push 0x01
    c.ecx = c.esi;  // 000A0EF9 mov ecx, esi
    c.edi = c.edi + 1u;  // 000A0EFB inc edi
    CallAt(c, R32(c.edx + 0x4u), 0x000A0EFF);  // 000A0EFC call [edx+0x04]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000A0EFF movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 000A0F05 addss xmm0, [esp+0x10]
    c.xmm[1] = X86Xmm{};  // 000A0F0B xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000A0F11 movss [esp+0x10], xmm0
    if (fa >= fb) goto loc_000A0EF0;  // 000A0F17 jnb 0x000A0EF0
loc_000A0F19:
    c.eax = c.edi;  // 000A0F19 mov eax, edi
    c.edi = Pop(c);  // 000A0F1B pop edi
    c.esi = Pop(c);  // 000A0F1C pop esi
    W32(c.ebx + 0x80u, c.xmm[0].u[0]);  // 000A0F1D movss [ebx+0x80], xmm0
    c.ebx = Pop(c);  // 000A0F25 pop ebx
    return Ret(c, 0x8);  // 000A0F26 ret 0x08
}

// apsActionAlphaFade_Apply (000A0F30)
// an alpha fade action (ecx: its params +4 → +8 the alpha, +0xc the fade-out point): each particle's alpha (byte
// +0x90) from its age (byte +0x95) and life (byte +0x96): full until the age passes life times the fade-out point,
// then falling to 0 at the end of its life
void apsActionAlphaFade_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 000A0F30 push ecx
    c.eax = R32(c.ecx + 0x4u);  // 000A0F31 mov eax, [ecx+0x04]
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 000A0F34 movss xmm3, dword ptr [eax+0x08]
    LoadSS(c, 4, R32(c.eax + 0xCu));  // 000A0F39 movss xmm4, dword ptr [eax+0x0C]
    c.eax = R32(c.esp + 0x10u);  // 000A0F3E mov eax, [esp+0x10]
    LoadSS(c, 5, R32(0x83EB20u));  // 000A0F42 movss xmm5, dword ptr [0x0083EB20]
    c.edx = R32(c.esp + 0x8u);  // 000A0F4A mov edx, [esp+0x08]
    Push(c, c.ebx);  // 000A0F4E push ebx
    c.ebx = uint32_t(R8(c.eax + 0x95u));  // 000A0F4F movzx ebx, byte ptr [eax+0x95]
    Push(c, c.ebp);  // 000A0F56 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 000A0F57 mov ebp, [esp+0x14]
    ua = c.edx; ub = c.ebp;
    Push(c, c.esi);  // 000A0F5D push esi
    c.esi = uint32_t(R8(c.eax + 0x96u));  // 000A0F5E movzx esi, byte ptr [eax+0x96]
    Push(c, c.edi);  // 000A0F65 push edi
    c.edi = uint32_t(R8(c.eax + 0x90u));  // 000A0F66 movzx edi, byte ptr [eax+0x90]
    c.eax = R32(c.eax + 0x88u);  // 000A0F6D mov eax, [eax+0x88]
    c.xmm[0] = c.xmm[5];  // 000A0F73 movaps xmm0, xmm5
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 000A0F76 movss [esp+0x10], xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 000A0F7C subss xmm0, xmm4
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[0].f[0];  // 000A0F80 divss xmm3, xmm0
    if (ua == ub) goto loc_000A0FD1;  // 000A0F84 jz 0x000A0FD1
    c.xmm[6] = X86Xmm{};  // 000A0F86 xorps xmm6, xmm6
    c.ebx = c.ebx - c.esi;  // 000A0F89 sub ebx, esi
    c.ecx = c.esi + c.edx * 1;  // 000A0F8B lea ecx, [esi+edx*1]
    c.edi = c.edi - c.esi;  // 000A0F8E sub edi, esi
loc_000A0F90:
    LoadSS(c, 2, R32(c.ecx));  // 000A0F90 movss xmm2, dword ptr [ecx]
    LoadSS(c, 1, R32(c.ebx + c.ecx * 1));  // 000A0F94 movss xmm1, dword ptr [ebx+ecx*1]
    c.xmm[7] = c.xmm[2];  // 000A0F99 movaps xmm7, xmm2
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 000A0F9C mulss xmm7, xmm4
    fa = c.xmm[7].f[0]; fb = c.xmm[1].f[0];
    c.xmm[0] = c.xmm[6];  // 000A0FA3 movaps xmm0, xmm6
    if (fa > fb) {  // 000A0FA6 jbe 0x000A0FB0
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 000A0FA8 movss xmm0, dword ptr [esp+0x10]
        goto loc_000A0FC4;  // 000A0FAE jmp 0x000A0FC4
    }
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_000A0FC4;  // 000A0FB3 jbe 0x000A0FC4
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 000A0FB5 divss xmm1, xmm2
    c.xmm[0] = c.xmm[5];  // 000A0FB9 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A0FBC subss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A0FC0 mulss xmm0, xmm3
loc_000A0FC4:
    W32(c.edi + c.ecx * 1, c.xmm[0].u[0]);  // 000A0FC4 movss [edi+ecx*1], xmm0
    c.edx = c.edx + c.eax;  // 000A0FC9 add edx, eax
    c.ecx = c.ecx + c.eax;  // 000A0FCB add ecx, eax
    if (c.edx != c.ebp) goto loc_000A0F90;  // 000A0FCF jnz 0x000A0F90
loc_000A0FD1:
    c.edi = Pop(c);  // 000A0FD1 pop edi
    c.esi = Pop(c);  // 000A0FD2 pop esi
    c.ebp = Pop(c);  // 000A0FD3 pop ebp
    c.ebx = Pop(c);  // 000A0FD4 pop ebx
    c.ecx = Pop(c);  // 000A0FD5 pop ecx
    return Ret(c, 0x18);  // 000A0FD6 ret 0x18
}

// LinearScale (000A1190)
// a linear scale action (ecx: its rate +4 → +8): the float at byte `offset` of each particle from `begin` to `end`
// (the stride the data's +0x88) raised by rate times the time; eax and ecx left at the end, xmm0 the step
void LinearScale(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.ecx + 0x4u);  // 000A1190 mov ecx, [ecx+0x04]
    c.eax = R32(c.esp + 0xCu);  // 000A1193 mov eax, [esp+0x0C]
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 000A1197 movss xmm0, dword ptr [ecx+0x08]
    c.ecx = uint32_t(R8(c.eax + 0x8Du));  // 000A119C movzx ecx, byte ptr [eax+0x8D]
    c.edx = R32(c.eax + 0x88u);  // 000A11A3 mov edx, [eax+0x88]
    c.eax = R32(c.esp + 0x4u);  // 000A11A9 mov eax, [esp+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 000A11AD mulss xmm0, [esp+0x18]
    Push(c, c.esi);  // 000A11B3 push esi
    c.esi = R32(c.esp + 0xCu);  // 000A11B4 mov esi, [esp+0x0C]
    c.eax = c.eax + c.ecx;  // 000A11B8 add eax, ecx
    c.ecx = c.ecx + c.esi;  // 000A11BA add ecx, esi
    ua = c.eax; ub = c.ecx;
    c.esi = Pop(c);  // 000A11BE pop esi
    if (ua == ub) goto loc_000A11D3;  // 000A11BF jz 0x000A11D3
loc_000A11C1:
    LoadSS(c, 1, R32(c.eax));  // 000A11C1 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000A11C5 addss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 000A11C9 movss [eax], xmm1
    c.eax = c.eax + c.edx;  // 000A11CD add eax, edx
    if (c.eax != c.ecx) goto loc_000A11C1;  // 000A11D1 jnz 0x000A11C1
loc_000A11D3:
    return Ret(c, 0x18);  // 000A11D3 ret 0x18
}

// ExpScale (000A11E0)
// an exponential scale action (ecx: its rate +4 → +8): the float at byte `offset` of each particle from `begin` to
// `end` (the stride the data's +0x88) multiplied by e^(ln(rate) * time), taken as 1 + x + x*x/2 on the x87 stack as
// the game does; the factor is left in the data argument's slot
void ExpScale(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.ecx + 0x4u);  // 000A11E0 mov ecx, [ecx+0x04]
    x87_push(c, double(F(c.ecx + 0x8u)));  // 000A11E3 fld [ecx+0x08]
    c.eax = R32(c.esp + 0xCu);  // 000A11E6 mov eax, [esp+0x0C]
    { x87_push(c, 0.693147180559945309417); }  // 000A11EA fldln2
    c.ecx = uint32_t(R8(c.eax + 0x8Du));  // 000A11EC movzx ecx, byte ptr [eax+0x8D]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 000A11F3 fxch st1
    c.edx = R32(c.eax + 0x88u);  // 000A11F5 mov edx, [eax+0x88]
    c.eax = R32(c.esp + 0x4u);  // 000A11FB mov eax, [esp+0x04]
    Push(c, c.esi);  // 000A11FF push esi
    c.esi = R32(c.esp + 0xCu);  // 000A1200 mov esi, [esp+0x0C]
    { double v = ST(c, 1) * std::log2(ST(c, 0)); x87_pop(c); ST(c, 0) = v; }  // 000A1204 fyl2x
    c.eax = c.eax + c.ecx;  // 000A1206 add eax, ecx
    c.ecx = c.ecx + c.esi;  // 000A1208 add ecx, esi
    ua = c.eax; ub = c.ecx;
    c.esi = Pop(c);  // 000A120C pop esi
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000A120D fmul [esp+0x18]
    x87_push(c, double(F(0x83EB24u)));  // 000A1211 fld [0x0083EB24]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 000A1217 fmul st0, st1
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000A1219 fadd [0x0083EB20]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 000A121F fmul st0, st1
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000A1221 fadd [0x0083EB20]
    FstpF(c, c.esp + 0xCu);  // 000A1227 fstp [esp+0x0C]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000A122B fstp st0
    if (ua == ub) goto loc_000A1252;  // 000A122D jz 0x000A1252
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000A122F movss xmm0, dword ptr [esp+0x0C]
    goto loc_000A1240;  // 000A1235 jmp 0x000A1240
loc_000A1240:
    LoadSS(c, 1, R32(c.eax));  // 000A1240 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000A1244 mulss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 000A1248 movss [eax], xmm1
    c.eax = c.eax + c.edx;  // 000A124C add eax, edx
    if (c.eax != c.ecx) goto loc_000A1240;  // 000A1250 jnz 0x000A1240
loc_000A1252:
    return Ret(c, 0x18);  // 000A1252 ret 0x18
}

// LinearScale_000A1330 (000A1330)
// a linear scale action (ecx: its rate +4 → +8): the float at byte `offset` of each particle from `begin` to `end`
// (the stride the data's +0x88) raised by rate times the time; eax and ecx left at the end, xmm0 the step
void LinearScale_000A1330(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.ecx + 0x4u);  // 000A1330 mov ecx, [ecx+0x04]
    c.eax = R32(c.esp + 0xCu);  // 000A1333 mov eax, [esp+0x0C]
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 000A1337 movss xmm0, dword ptr [ecx+0x08]
    c.ecx = uint32_t(R8(c.eax + 0x93u));  // 000A133C movzx ecx, byte ptr [eax+0x93]
    c.edx = R32(c.eax + 0x88u);  // 000A1343 mov edx, [eax+0x88]
    c.eax = R32(c.esp + 0x4u);  // 000A1349 mov eax, [esp+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 000A134D mulss xmm0, [esp+0x18]
    Push(c, c.esi);  // 000A1353 push esi
    c.esi = R32(c.esp + 0xCu);  // 000A1354 mov esi, [esp+0x0C]
    c.eax = c.eax + c.ecx;  // 000A1358 add eax, ecx
    c.ecx = c.ecx + c.esi;  // 000A135A add ecx, esi
    ua = c.eax; ub = c.ecx;
    c.esi = Pop(c);  // 000A135E pop esi
    if (ua == ub) goto loc_000A1373;  // 000A135F jz 0x000A1373
loc_000A1361:
    LoadSS(c, 1, R32(c.eax));  // 000A1361 movss xmm1, dword ptr [eax]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000A1365 addss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 000A1369 movss [eax], xmm1
    c.eax = c.eax + c.edx;  // 000A136D add eax, edx
    if (c.eax != c.ecx) goto loc_000A1361;  // 000A1371 jnz 0x000A1361
loc_000A1373:
    return Ret(c, 0x18);  // 000A1373 ret 0x18
}

// apsActionUVFrame_Apply (000A16B0)
// a UV frame action (ecx: its rate +4 → +0x10, range +8 to +0xc): the float at byte +0x94 of each particle from
// `begin` to `end` (the stride the data's +0x88) advanced by rate times the time and wrapped into the range
void apsActionUVFrame_Apply(X86Context& c) {
    c.eax = R32(c.ecx + 0x4u);  // 000A16B0 mov eax, [ecx+0x04]
    c.edx = R32(c.esp + 0xCu);  // 000A16B3 mov edx, [esp+0x0C]
    c.ecx = uint32_t(R8(c.edx + 0x94u));  // 000A16B7 movzx ecx, byte ptr [edx+0x94]
    LoadSS(c, 3, R32(c.eax + 0x10u));  // 000A16BE movss xmm3, dword ptr [eax+0x10]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 000A16C3 movss xmm2, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0xCu));  // 000A16C8 movss xmm1, dword ptr [eax+0x0C]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x18u));  // 000A16CD mulss xmm3, [esp+0x18]
    Push(c, c.esi);  // 000A16D3 push esi
    c.esi = R32(c.edx + 0x88u);  // 000A16D4 mov esi, [edx+0x88]
    c.edx = R32(c.esp + 0x8u);  // 000A16DA mov edx, [esp+0x08]
    c.eax = c.ecx + c.edx * 1;  // 000A16DE lea eax, [ecx+edx*1]
    c.edx = R32(c.esp + 0xCu);  // 000A16E1 mov edx, [esp+0x0C]
    c.ecx = c.ecx + c.edx;  // 000A16E5 add ecx, edx
    if (c.eax == c.ecx) goto loc_000A1722;  // 000A16E9 jz 0x000A1722
    goto loc_000A16F0;  // 000A16EB jmp 0x000A16F0
loc_000A16F0:
    LoadSS(c, 0, R32(c.eax));  // 000A16F0 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000A16F4 addss xmm0, xmm3
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 000A16FB jb 0x000A1705
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A16FD subss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000A1701 addss xmm0, xmm2
    }
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 000A1708 jbe 0x000A1718
        c.xmm[4] = c.xmm[2];  // 000A170A movaps xmm4, xmm2
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 000A170D subss xmm4, xmm0
        c.xmm[0] = c.xmm[1];  // 000A1711 movaps xmm0, xmm1
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 000A1714 subss xmm0, xmm4
    }
    W32(c.eax, c.xmm[0].u[0]);  // 000A1718 movss [eax], xmm0
    c.eax = c.eax + c.esi;  // 000A171C add eax, esi
    if (c.eax != c.ecx) goto loc_000A16F0;  // 000A1720 jnz 0x000A16F0
loc_000A1722:
    c.esi = Pop(c);  // 000A1722 pop esi
    return Ret(c, 0x18);  // 000A1723 ret 0x18
}

// apsActionSpawnTimed_Apply (000A1730)
// apsActionSpawnTimed_Apply (ecx the action, its definition at +4: +8 the period, +0xc the effect, +0x10 the first
// delay): for each particle from first to end (the pool's +0x88 the stride) its timer (the byte offset +0xa0) gets
// the first delay while its age (offset +0x95) is 0, then counts down by the time step; when it runs out it starts
// again (the period added, and at least the period) and the effect is spawned at the particle's position, with the
// particle's matrix (offset +0x91) when the pool has one (+0x84 bit 0x20)
void apsActionSpawnTimed_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 000A1730 push ebp
    c.ebp = c.esp;  // 000A1731 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A1733 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 000A1736 sub esp, 0x24
    c.eax = R32(c.ebp + 0x10u);  // 000A1739 mov eax, [ebp+0x10]
    W32(c.esp + 0x8u, c.ecx);  // 000A173C mov [esp+0x08], ecx
    c.ecx = R32(c.ecx + 0x4u);  // 000A1740 mov ecx, [ecx+0x04]
    LoadSS(c, 2, R32(c.ecx + 0x8u));  // 000A1743 movss xmm2, dword ptr [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 000A1748 mov ecx, [ecx+0x0C]
    ua = c.ecx;
    Push(c, c.ebx);  // 000A174D push ebx
    c.ebx = R32(c.eax + 0x88u);  // 000A174E mov ebx, [eax+0x88]
    Push(c, c.esi);  // 000A1754 push esi
    Push(c, c.edi);  // 000A1755 push edi
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 000A1756 movss [esp+0x1C], xmm2
    W32(c.esp + 0x18u, c.ecx);  // 000A175C mov [esp+0x18], ecx
    if (ua == 0) goto loc_000A183A;  // 000A1760 jz 0x000A183A
    c.edx = R32(c.ebp + 0x8u);  // 000A1766 mov edx, [ebp+0x08]
    c.ecx = uint32_t(R8(c.eax + 0x95u));  // 000A1769 movzx ecx, byte ptr [eax+0x95]
    c.esi = uint32_t(R8(c.eax + 0xA0u));  // 000A1770 movzx esi, byte ptr [eax+0xA0]
    c.ecx = c.ecx + c.edx;  // 000A1777 add ecx, edx
    W32(c.esp + 0xCu, c.ecx);  // 000A1779 mov [esp+0x0C], ecx
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x84u)));  // 000A177D mov cl, byte ptr [eax+0x84]
    c.esi = c.esi + c.edx;  // 000A1783 add esi, edx
    c.edi = 0u;  // 000A1785 xor edi, edi
    ua = (c.ecx & 0xFF); ub = 0x20u;
    W32(c.esp + 0x10u, c.edx);  // 000A178A mov [esp+0x10], edx
    if ((ua & ub) != 0) {  // 000A178E jz 0x000A1799
        c.edi = uint32_t(R8(c.eax + 0x91u));  // 000A1790 movzx edi, byte ptr [eax+0x91]
        c.edi = c.edi + c.edx;  // 000A1797 add edi, edx
    }
    if (c.edx == R32(c.ebp + 0xCu)) goto loc_000A183A;  // 000A179C jz 0x000A183A
loc_000A17A2:
    c.eax = R32(c.esp + 0xCu);  // 000A17A2 mov eax, [esp+0x0C]
    LoadSS(c, 0, R32(c.eax));  // 000A17A6 movss xmm0, dword ptr [eax]
    c.xmm[1] = X86Xmm{};  // 000A17AA xorps xmm1, xmm1
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 000A17B0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000A17B4 jp 0x000A17CA
        c.ecx = R32(c.esp + 0x14u);  // 000A17B6 mov ecx, [esp+0x14]
        c.eax = R32(c.ecx + 0x4u);  // 000A17BA mov eax, [ecx+0x04]
        LoadSS(c, 0, R32(c.eax + 0x10u));  // 000A17BD movss xmm0, dword ptr [eax+0x10]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi));  // 000A17C2 addss xmm0, [esi]
        W32(c.esi, c.xmm[0].u[0]);  // 000A17C6 movss [esi], xmm0
    }
    LoadSS(c, 0, R32(c.esi));  // 000A17CA movss xmm0, dword ptr [esi]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0x1Cu);  // 000A17CE subss xmm0, [ebp+0x1C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi, c.xmm[0].u[0]);  // 000A17D6 movss [esi], xmm0
    if (fa >= fb) {  // 000A17DA jb 0x000A1819
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000A17DC addss xmm0, xmm2
        fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
        W32(c.esi, c.xmm[0].u[0]);  // 000A17E3 movss [esi], xmm0
        if (fa >= fb) {  // 000A17E7 jb 0x000A17ED
            W32(c.esi, c.xmm[2].u[0]);  // 000A17E9 movss [esi], xmm2
        }
        c.xmm[0] = M128(c.edx);  // 000A17ED movups xmm0, [edx]
        c.ecx = R32(0x909998u);  // 000A17F0 mov ecx, [0x00909998]
        c.edx = R32(c.esp + 0x18u);  // 000A17F6 mov edx, [esp+0x18]
        Push(c, c.ecx);  // 000A17FA push ecx
        Push(c, c.edx);  // 000A17FB push edx
        c.eax = c.esp + 0x28u;  // 000A17FC lea eax, [esp+0x28]
        Push(c, c.eax);  // 000A1800 push eax
        Push(c, c.edi);  // 000A1801 push edi
        M128(c.esp + 0x30u) = c.xmm[0];  // 000A1802 movaps [esp+0x30], xmm0
        CallAt(c, 0x000956E0, 0x000A180C);  // 000A1807 call 0x000956E0
        LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 000A180C movss xmm2, dword ptr [esp+0x2C]
        c.edx = R32(c.esp + 0x20u);  // 000A1812 mov edx, [esp+0x20]
        c.esp = c.esp + 0x10u;  // 000A1816 add esp, 0x10
    }
    c.ecx = R32(c.esp + 0xCu);  // 000A1819 mov ecx, [esp+0x0C]
    c.edx = c.edx + c.ebx;  // 000A181D add edx, ebx
    c.ecx = c.ecx + c.ebx;  // 000A181F add ecx, ebx
    c.esi = c.esi + c.ebx;  // 000A1821 add esi, ebx
    ua = c.edi;
    W32(c.esp + 0x10u, c.edx);  // 000A1825 mov [esp+0x10], edx
    W32(c.esp + 0xCu, c.ecx);  // 000A1829 mov [esp+0x0C], ecx
    if (ua != 0) {  // 000A182D jz 0x000A1831
        c.edi = c.edi + c.ebx;  // 000A182F add edi, ebx
    }
    if (c.edx != R32(c.ebp + 0xCu)) goto loc_000A17A2;  // 000A1834 jnz 0x000A17A2
loc_000A183A:
    c.edi = Pop(c);  // 000A183A pop edi
    c.esi = Pop(c);  // 000A183B pop esi
    c.ebx = Pop(c);  // 000A183C pop ebx
    c.esp = c.ebp;  // 000A183D mov esp, ebp
    c.ebp = Pop(c);  // 000A183F pop ebp
    return Ret(c, 0x18);  // 000A1840 ret 0x18
}

// apsActionColorShift_Apply (000A1BC0)
// apsActionColorShift_Apply: between the start (def +8) and end (def +0x18) fractions of each particle's life its
// colour (three floats) goes from the definition's first colour (+0xc) to its second (+0x1c), clamped to 0x83eafc
// and 0x83eb20; the colour's fourth float kept. eax the end, ecx and edx as the game's loop leaves them
void apsActionColorShift_Apply(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000A1BC0 push ebp
    c.ebp = c.esp;  // 000A1BC1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000A1BC3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 000A1BC6 sub esp, 0x24
    Push(c, c.ebx);  // 000A1BC9 push ebx
    Push(c, c.esi);  // 000A1BCA push esi
    Push(c, c.edi);  // 000A1BCB push edi
    c.eax = R32(c.ecx + 0x4u);  // 000A1BCC mov eax, [ecx+0x04]
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 000A1BCF movss xmm0, dword ptr [eax+0x0C]
    c.edx = R32(c.ebp + 0x10u);  // 000A1BD4 mov edx, [ebp+0x10]
    LoadSS(c, 7, R32(c.eax + 0x8u));  // 000A1BD7 movss xmm7, dword ptr [eax+0x08]
    LoadSS(c, 6, R32(c.eax + 0x18u));  // 000A1BDC movss xmm6, dword ptr [eax+0x18]
    c.ecx = R32(c.ebp + 0xCu);  // 000A1BE1 mov ecx, [ebp+0x0C]
    LoadSS(c, 4, R32(0x83EB20u));  // 000A1BE4 movss xmm4, dword ptr [0x0083EB20]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 000A1BEC movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 000A1BF2 movss xmm0, dword ptr [eax+0x10]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000A1BF7 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 000A1BFD movss xmm0, dword ptr [eax+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 000A1C02 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 000A1C08 movss xmm0, dword ptr [eax+0x1C]
    c.xmm[5] = M128(c.esp + 0x10u);  // 000A1C0D movaps xmm5, [esp+0x10]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 000A1C12 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 000A1C18 movss xmm0, dword ptr [eax+0x20]
    c.ebx = uint32_t(R8(c.edx + 0x95u));  // 000A1C1D movzx ebx, byte ptr [edx+0x95]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 000A1C24 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.eax + 0x24u));  // 000A1C2A movss xmm0, dword ptr [eax+0x24]
    c.eax = R32(c.ebp + 0x8u);  // 000A1C2F mov eax, [ebp+0x08]
    ua = c.eax; ub = c.ecx;
    c.esi = R32(c.edx + 0x88u);  // 000A1C34 mov esi, [edx+0x88]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 000A1C3A movss [esp+0x28], xmm0
    c.xmm[3] = M128(c.esp + 0x20u);  // 000A1C40 movaps xmm3, [esp+0x20]
    c.edi = uint32_t(R8(c.edx + 0x96u));  // 000A1C45 movzx edi, byte ptr [edx+0x96]
    c.edx = uint32_t(R8(c.edx + 0x8Fu));  // 000A1C4C movzx edx, byte ptr [edx+0x8F]
    c.xmm[0] = c.xmm[6];  // 000A1C53 movaps xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 000A1C56 subss xmm0, xmm7
    W32(c.esp + 0xCu, c.xmm[7].u[0]);  // 000A1C5A movss [esp+0x0C], xmm7
    SubPs(c.xmm[3], c.xmm[5]);  // 000A1C60 subps xmm3, xmm5
    c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[0].f[0];  // 000A1C63 divss xmm4, xmm0
    if (ua == ub) goto loc_000A1D0B;  // 000A1C67 jz 0x000A1D0B
    c.ecx = c.edi + c.eax * 1;  // 000A1C6D lea ecx, [edi+eax*1]
    c.ebx = c.ebx - c.edi;  // 000A1C70 sub ebx, edi
    c.edi = R32(c.ebp + 0xCu);  // 000A1C72 mov edi, [ebp+0x0C]
    c.edx = c.edx + c.eax * 1 + 0xCu;  // 000A1C75 lea edx, [edx+eax*1+0x0C]
    goto loc_000A1C81;  // 000A1C79 jmp 0x000A1C81
loc_000A1C7B:
    LoadSS(c, 7, R32(c.esp + 0xCu));  // 000A1C7B movss xmm7, dword ptr [esp+0x0C]
loc_000A1C81:
    LoadSS(c, 2, R32(c.ecx));  // 000A1C81 movss xmm2, dword ptr [ecx]
    LoadSS(c, 0, R32(c.ebx + c.ecx * 1));  // 000A1C85 movss xmm0, dword ptr [ebx+ecx*1]
    c.xmm[1] = c.xmm[2];  // 000A1C8A movaps xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 000A1C8D mulss xmm1, xmm7
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_000A1CFD;  // 000A1C94 jb 0x000A1CFD
    c.xmm[7] = c.xmm[2];  // 000A1C96 movaps xmm7, xmm2
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 000A1C99 mulss xmm7, xmm6
    if (!(c.xmm[7].f[0] >= c.xmm[0].f[0])) goto loc_000A1CFD;  // 000A1CA0 jb 0x000A1CFD
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000A1CA2 subss xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[2].f[0];  // 000A1CA6 divss xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000A1CAA mulss xmm0, xmm4
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 000A1CAE movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000A1CB2 shufps xmm0, xmm0, 0x00
    c.xmm[1] = c.xmm[3];  // 000A1CB6 movaps xmm1, xmm3
    MulPs(c.xmm[1], c.xmm[0]);  // 000A1CB9 mulps xmm1, xmm0
    LoadSS(c, 0, R32(0x83EAFCu));  // 000A1CBC movss xmm0, dword ptr [0x0083EAFC]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000A1CC4 shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[5];  // 000A1CC8 movaps xmm2, xmm5
    AddPs(c.xmm[2], c.xmm[1]);  // 000A1CCB addps xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 000A1CCE movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x00u);  // 000A1CD1 shufps xmm1, xmm0, 0x00
    LoadSS(c, 0, R32(0x83EB20u));  // 000A1CD5 movss xmm0, dword ptr [0x0083EB20]
    { X86Xmm v = c.xmm[2]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 000A1CDD maxps xmm1, xmm2
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 000A1CE0 shufps xmm0, xmm0, 0x00
    c.xmm[2] = c.xmm[0];  // 000A1CE4 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 000A1CE7 shufps xmm2, xmm0, 0x00
    c.xmm[0] = c.xmm[2];  // 000A1CEB movaps xmm0, xmm2
    { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = sse_min(a, b); } }  // 000A1CEE minps xmm0, xmm1
    LoadSS(c, 1, R32(c.edx));  // 000A1CF1 movss xmm1, dword ptr [edx]
    M128(c.edx + 0xFFFFFFF4u) = c.xmm[0];  // 000A1CF5 movups [edx-0x0C], xmm0
    W32(c.edx, c.xmm[1].u[0]);  // 000A1CF9 movss [edx], xmm1
loc_000A1CFD:
    c.eax = c.eax + c.esi;  // 000A1CFD add eax, esi
    c.ecx = c.ecx + c.esi;  // 000A1CFF add ecx, esi
    c.edx = c.edx + c.esi;  // 000A1D01 add edx, esi
    if (c.eax != c.edi) goto loc_000A1C7B;  // 000A1D05 jnz 0x000A1C7B
loc_000A1D0B:
    c.edi = Pop(c);  // 000A1D0B pop edi
    c.esi = Pop(c);  // 000A1D0C pop esi
    c.ebx = Pop(c);  // 000A1D0D pop ebx
    c.esp = c.ebp;  // 000A1D0E mov esp, ebp
    c.ebp = Pop(c);  // 000A1D10 pop ebp
    return Ret(c, 0x18);  // 000A1D11 ret 0x18
}

// FX_FreeAllEffectLights (00236AA0)
// the effect lights (0x988714, count 0x98871c) each freed (0x428d0) and the list emptied (0x13970: ebx 0, esi the
// list)
void FX_FreeAllEffectLights(X86Context& c) {
    c.eax = R32(0x98871Cu);  // 00236AA0 mov eax, [0x0098871C]
    Push(c, c.ebx);  // 00236AA5 push ebx
    Push(c, c.esi);  // 00236AA6 push esi
    c.esi = R32(0x988714u);  // 00236AA7 mov esi, [0x00988714]
    Push(c, c.edi);  // 00236AAD push edi
    c.edi = c.esi + c.eax * 4;  // 00236AAE lea edi, [esi+eax*4]
    if (c.esi == c.edi) goto loc_00236ACB;  // 00236AB3 jz 0x00236ACB
loc_00236AB5:
    c.eax = R32(c.esi);  // 00236AB5 mov eax, [esi]
    if (c.eax != 0) {  // 00236AB9 jz 0x00236AC4
        Push(c, c.eax);  // 00236ABB push eax
        CallAt(c, 0x000428D0, 0x00236AC1);  // 00236ABC call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00236AC1 add esp, 0x04
    }
    c.esi = c.esi + 0x4u;  // 00236AC4 add esi, 0x04
    if (c.esi != c.edi) goto loc_00236AB5;  // 00236AC9 jnz 0x00236AB5
loc_00236ACB:
    c.ebx = 0u;  // 00236ACB xor ebx, ebx
    c.esi = 0x988714u;  // 00236ACD mov esi, 0x988714
    CallAt(c, 0x00013970, 0x00236AD7);  // 00236AD2 call 0x00013970
    c.edi = Pop(c);  // 00236AD7 pop edi
    c.esi = Pop(c);  // 00236AD8 pop esi
    c.ebx = Pop(c);  // 00236AD9 pop ebx
    return Ret(c);  // 00236ADA ret
}

// FX_DrawGlobalSystems (00236AE0)
// the global effect systems (0x9099ac, count 0x909b8c) drawn: the list prepared (0x95250 on 0x9099a8 with
// 0x95f6e0), the lights (0x6f7c0) set to 0.4 grey (0x6f8d0) and each system drawn with them (FxSystem_Draw); eax
// the count
void FX_DrawGlobalSystems(X86Context& c) {
    c.eax = R32(0x95F6E0u);  // 00236AE0 mov eax, [0x0095F6E0]
    Push(c, c.esi);  // 00236AE5 push esi
    Push(c, c.edi);  // 00236AE6 push edi
    Push(c, c.eax);  // 00236AE7 push eax
    c.ecx = 0x9099A8u;  // 00236AE8 mov ecx, 0x9099A8
    CallAt(c, 0x00095250, 0x00236AF2);  // 00236AED call 0x00095250
    CallAt(c, 0x0006F7C0, 0x00236AF7);  // 00236AF2 call 0x0006F7C0
    Push(c, 0x3ECCCCCDu);  // 00236AF7 push 0x3ECCCCCD
    Push(c, 0x3ECCCCCDu);  // 00236AFC push 0x3ECCCCCD
    Push(c, 0x3ECCCCCDu);  // 00236B01 push 0x3ECCCCCD
    c.edi = c.eax;  // 00236B06 mov edi, eax
    CallAt(c, 0x0006F8D0, 0x00236B0D);  // 00236B08 call 0x0006F8D0
    c.eax = R32(0x909B8Cu);  // 00236B0D mov eax, [0x00909B8C]
    c.esp = c.esp + 0xCu;  // 00236B12 add esp, 0x0C
    c.esi = 0u;  // 00236B15 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_00236B37;  // 00236B19 jle 0x00236B37
    goto loc_00236B20;  // 00236B1B jmp 0x00236B20
loc_00236B20:
    c.ecx = R32(c.esi * 4 + 0x9099ACu);  // 00236B20 mov ecx, [esi*4+0x9099AC]
    Push(c, c.edi);  // 00236B27 push edi
    CallAt(c, 0x00094F60, 0x00236B2D);  // 00236B28 call 0x00094F60
    c.eax = R32(0x909B8Cu);  // 00236B2D mov eax, [0x00909B8C]
    c.esi = c.esi + 1u;  // 00236B32 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00236B20;  // 00236B35 jl 0x00236B20
loc_00236B37:
    c.edi = Pop(c);  // 00236B37 pop edi
    c.esi = Pop(c);  // 00236B38 pop esi
    return Ret(c);  // 00236B39 ret
}

// FxMem_Free (00236BA0)
// memory freed (edi, the tag in esi): back to the aps manager (0x9bea0), else the tag's pool (0x28bfc0, the
// pools 0x95f638 + 0x38, 0..0x62), else the general heap 0x95f6d8 (0x42e30); eax as the last call leaves it
void FxMem_Free(X86Context& c) {
    if (c.edi == 0) goto loc_00236BE2;  // 00236BA2 jz 0x00236BE2
    Push(c, c.edi);  // 00236BA4 push edi
    CallAt(c, 0x0009BEA0, 0x00236BAA);  // 00236BA5 call 0x0009BEA0
    c.esp = c.esp + 0x4u;  // 00236BAA add esp, 0x04
    if (c.eax != 0) goto loc_00236BE2;  // 00236BAF jnz 0x00236BE2
    if (c.esi == 0xFFFFFFFFu) goto loc_00236BD6;  // 00236BB4 jz 0x00236BD6
    if (int32_t(c.esi) < 0) goto loc_00236BCA;  // 00236BB8 jl 0x00236BCA
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_00236BCA;  // 00236BBD jnl 0x00236BCA
    c.eax = R32(0x95F638u);  // 00236BBF mov eax, [0x0095F638]
    c.ecx = R32(c.eax + c.esi * 4 + 0x38u);  // 00236BC4 mov ecx, [eax+esi*4+0x38]
    goto loc_00236BCC;  // 00236BC8 jmp 0x00236BCC
loc_00236BCA:
    c.ecx = 0u;  // 00236BCA xor ecx, ecx
loc_00236BCC:
    Push(c, c.edi);  // 00236BCC push edi
    CallAt(c, 0x0028BFC0, 0x00236BD2);  // 00236BCD call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_00236BE2;  // 00236BD4 jnz 0x00236BE2
loc_00236BD6:
    c.ecx = R32(0x95F6D8u);  // 00236BD6 mov ecx, [0x0095F6D8]
    Push(c, c.edi);  // 00236BDC push edi
    CallAt(c, 0x00042E30, 0x00236BE2);  // 00236BDD call 0x00042E30
loc_00236BE2:
    return Ret(c);  // 00236BE2 ret
}

// FxMem_Alloc (00236BF0)
// memory allocated (size esi, alignment edi, the tag in ebx): from the aps manager (apsAlloc), else the tag's pool
// (0x28c0f0), else the general heap 0x95f6d8 (0x42de0)
void FxMem_Alloc(X86Context& c) {
    Push(c, c.edi);  // 00236BF0 push edi
    Push(c, c.esi);  // 00236BF1 push esi
    CallAt(c, 0x0009BE80, 0x00236BF7);  // 00236BF2 call 0x0009BE80
    c.esp = c.esp + 0x8u;  // 00236BF7 add esp, 0x08
    if (c.eax != 0) goto loc_00236C31;  // 00236BFC jnz 0x00236C31
    if (c.ebx == 0xFFFFFFFFu) goto loc_00236C24;  // 00236C01 jz 0x00236C24
    if (int32_t(c.ebx) < 0) goto loc_00236C17;  // 00236C05 jl 0x00236C17
    if (int32_t(c.ebx) >= int32_t(0x63u)) goto loc_00236C17;  // 00236C0A jnl 0x00236C17
    c.eax = R32(0x95F638u);  // 00236C0C mov eax, [0x0095F638]
    c.ecx = R32(c.eax + c.ebx * 4 + 0x38u);  // 00236C11 mov ecx, [eax+ebx*4+0x38]
    goto loc_00236C19;  // 00236C15 jmp 0x00236C19
loc_00236C17:
    c.ecx = 0u;  // 00236C17 xor ecx, ecx
loc_00236C19:
    Push(c, c.esi);  // 00236C19 push esi
    Push(c, c.edi);  // 00236C1A push edi
    CallAt(c, 0x0028C0F0, 0x00236C20);  // 00236C1B call 0x0028C0F0
    if (c.eax != 0) goto loc_00236C31;  // 00236C22 jnz 0x00236C31
loc_00236C24:
    c.ecx = R32(0x95F6D8u);  // 00236C24 mov ecx, [0x0095F6D8]
    Push(c, c.edi);  // 00236C2A push edi
    Push(c, c.esi);  // 00236C2B push esi
    CallAt(c, 0x00042DE0, 0x00236C31);  // 00236C2C call 0x00042DE0
loc_00236C31:
    return Ret(c);  // 00236C31 ret
}

// FX_FreeFinishedEffects (0023B420)
// FX_FreeFinishedEffects: each effect marker of the list 0x988714 (count 0x98871C) still marked (+0xc) drawn as a
// sphere of radius 2 at its position (0x6F9F0, colour 1, 0x83EB58, 0, 1) and unmarked; the others freed and taken
// out of the list, which is closed up
void FX_FreeFinishedEffects(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0023B420 push ebp
    c.ebp = c.esp;  // 0023B421 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023B423 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 0023B426 sub esp, 0x44
    c.eax = R32(0x98871Cu);  // 0023B429 mov eax, [0x0098871C]
    Push(c, c.ebx);  // 0023B42E push ebx
    Push(c, c.esi);  // 0023B42F push esi
    Push(c, c.edi);  // 0023B430 push edi
    c.edi = R32(0x988714u);  // 0023B431 mov edi, [0x00988714]
    c.eax = c.edi + c.eax * 4;  // 0023B437 lea eax, [edi+eax*4]
    SetLow8(c.ebx, 0u);  // 0023B43A xor bl, bl
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0xCu, c.eax);  // 0023B43E mov [esp+0x0C], eax
    if (ua == ub) goto loc_0023B59E;  // 0023B442 jz 0x0023B59E
loc_0023B448:
    c.esi = R32(c.edi);  // 0023B448 mov esi, [edi]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0xCu)));  // 0023B44A mov al, byte ptr [esi+0x0C]
    if ((c.eax & 0xFF) != 0) {  // 0023B44F jz 0x0023B4E4
        LoadSS(c, 0, R32(c.esi));  // 0023B455 movss xmm0, dword ptr [esi]
        LoadSS(c, 1, R32(c.esi + 0x8u));  // 0023B459 movss xmm1, dword ptr [esi+0x08]
        LoadSS(c, 2, R32(c.esi + 0x4u));  // 0023B45E movss xmm2, dword ptr [esi+0x04]
        c.edx = R32(0x8DB380u);  // 0023B463 mov edx, [0x008DB380]
        c.eax = R32(0x95F6ECu);  // 0023B469 mov eax, [0x0095F6EC]
        c.ecx = c.esp + 0x30u;  // 0023B46E lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0023B472 push ecx
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0023B473 movss [esp+0x20], xmm0
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0023B479 movss [esp+0x1C], xmm1
        c.xmm[1] = X86Xmm{};  // 0023B47F xorps xmm1, xmm1
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0023B482 movss [esp+0x14], xmm0
        Push(c, c.edx);  // 0023B488 push edx
        W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 0023B489 movss [esp+0x1C], xmm2
        c.xmm[0] = M128(c.esp + 0x18u);  // 0023B48F movaps xmm0, [esp+0x18]
        M128(c.esp + 0x48u) = c.xmm[0];  // 0023B494 movaps [esp+0x48], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 0023B499 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0023B4A1 movss [esp+0x30], xmm1
        LoadSS(c, 1, R32(0x83EB58u));  // 0023B4A7 movss xmm1, dword ptr [0x0083EB58]
        Push(c, c.eax);  // 0023B4AF push eax
        c.ecx = c.esp + 0x4Cu;  // 0023B4B0 lea ecx, [esp+0x4C]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0023B4B4 movss [esp+0x38], xmm0
        W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0023B4BA movss [esp+0x30], xmm1
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0023B4C0 movss [esp+0x2C], xmm0
        c.xmm[0] = M128(c.esp + 0x2Cu);  // 0023B4C6 movaps xmm0, [esp+0x2C]
        Push(c, c.ecx);  // 0023B4CB push ecx
        Push(c, 0x40000000u);  // 0023B4CC push 0x40000000
        M128(c.esp + 0x44u) = c.xmm[0];  // 0023B4D1 movaps [esp+0x44], xmm0
        CallAt(c, 0x0006F9F0, 0x0023B4DB);  // 0023B4D6 call 0x0006F9F0
        c.esp = c.esp + 0x14u;  // 0023B4DB add esp, 0x14
        W8(c.esi + 0xCu, uint8_t(0x0u));  // 0023B4DE mov byte ptr [esi+0x0C], 0x00
        goto loc_0023B4F5;  // 0023B4E2 jmp 0x0023B4F5
    }
    Push(c, c.esi);  // 0023B4E4 push esi
    W32(c.edi, 0x0u);  // 0023B4E5 mov dword ptr [edi], 0x00
    CallAt(c, 0x000428D0, 0x0023B4F0);  // 0023B4EB call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0023B4F0 add esp, 0x04
    SetLow8(c.ebx, 0x1u);  // 0023B4F3 mov bl, 0x01
loc_0023B4F5:
    c.eax = R32(c.esp + 0xCu);  // 0023B4F5 mov eax, [esp+0x0C]
    c.edi = c.edi + 0x4u;  // 0023B4F9 add edi, 0x04
    if (c.edi != c.eax) goto loc_0023B448;  // 0023B4FE jnz 0x0023B448
    if ((c.ebx & 0xFF) == 0) goto loc_0023B59E;  // 0023B506 jz 0x0023B59E
    c.edi = R32(0x988714u);  // 0023B50C mov edi, [0x00988714]
    c.edx = R32(0x98871Cu);  // 0023B512 mov edx, [0x0098871C]
    c.esi = c.edi + c.edx * 4;  // 0023B518 lea esi, [edi+edx*4]
    ua = c.edi; ub = c.esi;
    c.eax = c.edi;  // 0023B51D mov eax, edi
    if (ua == ub) goto loc_0023B55A;  // 0023B51F jz 0x0023B55A
loc_0023B521:
    if (R32(c.eax) != 0x0u) {  // 0023B524 jz 0x0023B52F
        c.eax = c.eax + 0x4u;  // 0023B526 add eax, 0x04
        if (c.eax != c.esi) goto loc_0023B521;  // 0023B52B jnz 0x0023B521
        goto loc_0023B55A;  // 0023B52D jmp 0x0023B55A
    }
    if (c.eax == c.esi) goto loc_0023B55A;  // 0023B531 jz 0x0023B55A
    c.ecx = c.eax + 0x4u;  // 0023B533 lea ecx, [eax+0x04]
    ua = c.ecx; ub = c.esi;
    c.edx = c.eax;  // 0023B538 mov edx, eax
    if (ua == ub) goto loc_0023B558;  // 0023B53A jz 0x0023B558
    // 0023B53C lea esp, [esp] (filler)
loc_0023B540:
    c.eax = R32(c.ecx);  // 0023B540 mov eax, [ecx]
    if (c.eax != 0) {  // 0023B544 jz 0x0023B551
        W32(c.edx, c.eax);  // 0023B546 mov [edx], eax
        c.edi = R32(0x988714u);  // 0023B548 mov edi, [0x00988714]
        c.edx = c.edx + 0x4u;  // 0023B54E add edx, 0x04
    }
    c.ecx = c.ecx + 0x4u;  // 0023B551 add ecx, 0x04
    if (c.ecx != c.esi) goto loc_0023B540;  // 0023B556 jnz 0x0023B540
loc_0023B558:
    c.eax = c.edx;  // 0023B558 mov eax, edx
loc_0023B55A:
    c.ecx = R32(0x98871Cu);  // 0023B55A mov ecx, [0x0098871C]
    c.esi = c.edi + c.ecx * 4;  // 0023B560 lea esi, [edi+ecx*4]
    if (c.eax == c.esi) goto loc_0023B59E;  // 0023B565 jz 0x0023B59E
    c.ecx = c.esi - 0x4u;  // 0023B567 lea ecx, [esi-0x04]
    c.edx = c.ecx + 0x4u;  // 0023B56A lea edx, [ecx+0x04]
    if (c.esi == c.edx) goto loc_0023B582;  // 0023B56F jz 0x0023B582
loc_0023B571:
    c.edi = R32(c.edx);  // 0023B571 mov edi, [edx]
    W32(c.eax, c.edi);  // 0023B573 mov [eax], edi
    c.edx = c.edx + 0x4u;  // 0023B575 add edx, 0x04
    c.eax = c.eax + 0x4u;  // 0023B578 add eax, 0x04
    c.ecx = c.ecx + 0x4u;  // 0023B57B add ecx, 0x04
    if (c.edx != c.esi) goto loc_0023B571;  // 0023B580 jnz 0x0023B571
loc_0023B582:
    c.ecx = c.ecx + 0x4u;  // 0023B582 add ecx, 0x04
    if (c.eax == c.ecx) goto loc_0023B59E;  // 0023B587 jz 0x0023B59E
    c.edx = R32(0x98871Cu);  // 0023B589 mov edx, [0x0098871C]
loc_0023B590:
    c.eax = c.eax + 0x4u;  // 0023B590 add eax, 0x04
    c.edx = c.edx - 1u;  // 0023B593 dec edx
    if (c.eax != c.ecx) goto loc_0023B590;  // 0023B596 jnz 0x0023B590
    W32(0x98871Cu, c.edx);  // 0023B598 mov [0x0098871C], edx
loc_0023B59E:
    c.edi = Pop(c);  // 0023B59E pop edi
    c.esi = Pop(c);  // 0023B59F pop esi
    c.ebx = Pop(c);  // 0023B5A0 pop ebx
    c.esp = c.ebp;  // 0023B5A1 mov esp, ebp
    c.ebp = Pop(c);  // 0023B5A3 pop ebp
    return Ret(c);  // 0023B5A4 ret
}

// FX_ClearEffects (0023B6D0)
// every effect handle (0x988ce8, count 0x988cf0) released (0x29560) and its slot put back on the free list
// (0x988814, count 0x988810, at most 240); both effect vectors emptied (0x13970) and freed (0x939b0), and cleared
void FX_ClearEffects(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x988CF0u);  // 0023B6D0 mov eax, [0x00988CF0]
    Push(c, c.ebx);  // 0023B6D5 push ebx
    Push(c, c.ebp);  // 0023B6D6 push ebp
    Push(c, c.esi);  // 0023B6D7 push esi
    Push(c, c.edi);  // 0023B6D8 push edi
    c.edi = R32(0x988CE8u);  // 0023B6D9 mov edi, [0x00988CE8]
    c.ebx = c.edi + c.eax * 4;  // 0023B6DF lea ebx, [edi+eax*4]
    c.ebp = 0u;  // 0023B6E2 xor ebp, ebp
    if (c.edi == c.ebx) goto loc_0023B721;  // 0023B6E6 jz 0x0023B721
loc_0023B6E8:
    c.esi = R32(c.edi);  // 0023B6E8 mov esi, [edi]
    if (c.esi == c.ebp) goto loc_0023B71A;  // 0023B6EC jz 0x0023B71A
    c.ecx = c.esi;  // 0023B6EE mov ecx, esi
    CallAt(c, 0x00029560, 0x0023B6F5);  // 0023B6F0 call 0x00029560
    SetLow16(c.ecx, uint32_t(R16(0x988810u)));  // 0023B6F5 mov cx, word ptr [0x00988810]
    W16(c.esi, uint16_t((c.ecx & 0xFFFF)));  // 0023B6FC mov word ptr [esi], cx
    c.eax = R32(0x988810u);  // 0023B6FF mov eax, [0x00988810]
    if (int32_t(c.eax) >= int32_t(0xF0u)) goto loc_0023B71A;  // 0023B709 jnl 0x0023B71A
    c.edx = R32(c.esi);  // 0023B70B mov edx, [esi]
    W32(c.eax * 4 + 0x988814u, c.edx);  // 0023B70D mov [eax*4+0x988814], edx
    W32(0x988810u, R32(0x988810u) + 1u);  // 0023B714 inc [0x00988810]
loc_0023B71A:
    c.edi = c.edi + 0x4u;  // 0023B71A add edi, 0x04
    if (c.edi != c.ebx) goto loc_0023B6E8;  // 0023B71F jnz 0x0023B6E8
loc_0023B721:
    c.ebx = 0u;  // 0023B721 xor ebx, ebx
    c.esi = 0x988CE8u;  // 0023B723 mov esi, 0x988CE8
    CallAt(c, 0x00013970, 0x0023B72D);  // 0023B728 call 0x00013970
    c.esi = 0x988804u;  // 0023B72D mov esi, 0x988804
    CallAt(c, 0x00013970, 0x0023B737);  // 0023B732 call 0x00013970
    c.eax = R32(0x988CE8u);  // 0023B737 mov eax, [0x00988CE8]
    if (c.eax != c.ebp) {  // 0023B73E jz 0x0023B749
        Push(c, c.eax);  // 0023B740 push eax
        CallAt(c, 0x000939B0, 0x0023B746);  // 0023B741 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0023B746 add esp, 0x04
    }
    c.eax = R32(0x988804u);  // 0023B749 mov eax, [0x00988804]
    ua = c.eax; ub = c.ebp;
    W32(0x988CE8u, c.ebp);  // 0023B750 mov [0x00988CE8], ebp
    W32(0x988CECu, c.ebp);  // 0023B756 mov [0x00988CEC], ebp
    W32(0x988CF0u, c.ebp);  // 0023B75C mov [0x00988CF0], ebp
    if (ua != ub) {  // 0023B762 jz 0x0023B76D
        Push(c, c.eax);  // 0023B764 push eax
        CallAt(c, 0x000939B0, 0x0023B76A);  // 0023B765 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 0023B76A add esp, 0x04
    }
    c.edi = Pop(c);  // 0023B76D pop edi
    c.esi = Pop(c);  // 0023B76E pop esi
    W32(0x988804u, c.ebp);  // 0023B76F mov [0x00988804], ebp
    W32(0x988808u, c.ebp);  // 0023B775 mov [0x00988808], ebp
    W32(0x98880Cu, c.ebp);  // 0023B77B mov [0x0098880C], ebp
    c.ebp = Pop(c);  // 0023B781 pop ebp
    c.ebx = Pop(c);  // 0023B782 pop ebx
    return Ret(c);  // 0023B783 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00029560) { decomp::exact::FX_ReleaseEffectHandle(ctx); }
DECOMP_FUNC(00094810) { decomp::exact::FxSystem_FindEmitterByName(ctx); }
DECOMP_FUNC(00094890) { decomp::exact::FX_HasParticleRoom(ctx); }
DECOMP_FUNC(00094990) { decomp::exact::FxSystem_SwapParams(ctx); }
DECOMP_FUNC(00094AD0) { decomp::exact::FxSystem_Destroy(ctx); }
DECOMP_FUNC(00094F60) { decomp::exact::FxSystem_Draw(ctx); }
DECOMP_FUNC(00095210) { decomp::exact::FX_StopEffect(ctx); }
DECOMP_FUNC(00095250) { decomp::exact::FxSystemList_Update(ctx); }
DECOMP_FUNC(00095600) { decomp::exact::FxSystem_SetMatrix(ctx); }
DECOMP_FUNC(00095670) { decomp::exact::apsEffect_Create(ctx); }
DECOMP_FUNC(000956E0) { decomp::exact::apsEffect_Spawn(ctx); }
DECOMP_FUNC(000957D0) { decomp::exact::apsArray_Free(ctx); }
DECOMP_FUNC(00095830) { decomp::exact::apsPtrArray_Alloc(ctx); }
DECOMP_FUNC(00095880) { decomp::exact::ArrayResize(ctx); }
DECOMP_FUNC(000958E0) { decomp::exact::apsParamArray_Alloc(ctx); }
DECOMP_FUNC(00095930) { decomp::exact::ArrayResize_00095930(ctx); }
DECOMP_FUNC(00095A90) { decomp::exact::apsPtrArray_Reserve(ctx); }
DECOMP_FUNC(00095B10) { decomp::exact::apsPtrArray_PushBack(ctx); }
DECOMP_FUNC(00095BC0) { decomp::exact::apsParamArray_Reserve(ctx); }
DECOMP_FUNC(00095C70) { decomp::exact::apsParamArray_PushBack(ctx); }
DECOMP_FUNC(00095E20) { decomp::exact::FxBox_Sphere(ctx); }
DECOMP_FUNC(00095E80) { decomp::exact::FxEmitter_Draw(ctx); }
DECOMP_FUNC(0009EAB0) { decomp::exact::FxOp_AddToList(ctx); }
DECOMP_FUNC(0009EDC0) { decomp::exact::FxOp_AddToList_0009EDC0(ctx); }
DECOMP_FUNC(0009F0F0) { decomp::exact::FxOp_AddToList_0009F0F0(ctx); }
DECOMP_FUNC(0009F2D0) { decomp::exact::FxEmitterList_Add(ctx); }
DECOMP_FUNC(0009F350) { decomp::exact::FxEmitterList_Remove(ctx); }
DECOMP_FUNC(0009F570) { decomp::exact::apsPtrVector_PushBack(ctx); }
DECOMP_FUNC(0009F6C0) { decomp::exact::Quat_RotateVector(ctx); }
DECOMP_FUNC(0009FE70) { decomp::exact::Quat_FromAxisAngle(ctx); }
DECOMP_FUNC(000A00F0) { decomp::exact::Quat_FromEuler(ctx); }
DECOMP_FUNC(000A0EC0) { decomp::exact::apsActionRandomSpawn_Count(ctx); }
DECOMP_FUNC(000A0F30) { decomp::exact::apsActionAlphaFade_Apply(ctx); }
DECOMP_FUNC(000A1190) { decomp::exact::LinearScale(ctx); }
DECOMP_FUNC(000A11E0) { decomp::exact::ExpScale(ctx); }
DECOMP_FUNC(000A1330) { decomp::exact::LinearScale_000A1330(ctx); }
DECOMP_FUNC(000A16B0) { decomp::exact::apsActionUVFrame_Apply(ctx); }
DECOMP_FUNC(000A1730) { decomp::exact::apsActionSpawnTimed_Apply(ctx); }
DECOMP_FUNC(000A1BC0) { decomp::exact::apsActionColorShift_Apply(ctx); }
DECOMP_FUNC(00236AA0) { decomp::exact::FX_FreeAllEffectLights(ctx); }
DECOMP_FUNC(00236AE0) { decomp::exact::FX_DrawGlobalSystems(ctx); }
DECOMP_FUNC(00236BA0) { decomp::exact::FxMem_Free(ctx); }
DECOMP_FUNC(00236BF0) { decomp::exact::FxMem_Alloc(ctx); }
DECOMP_FUNC(0023B420) { decomp::exact::FX_FreeFinishedEffects(ctx); }
DECOMP_FUNC(0023B6D0) { decomp::exact::FX_ClearEffects(ctx); }
