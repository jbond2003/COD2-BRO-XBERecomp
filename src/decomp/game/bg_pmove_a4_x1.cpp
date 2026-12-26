// game/bg_pmove: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline void DivPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] / b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// PM_CancelWeaponStateToIdle (002B4CB0)
// as PM_CancelWeaponState with the legs to the idle animation, and not at all (0) with move flag 0x20 and a weapon
// of class 3
void PM_CancelWeaponStateToIdle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(0x92EFF4u);  // 002B4CB0 mov edx, [0x0092EFF4]
    c.ecx = R32(c.edx);  // 002B4CB6 mov ecx, [edx]
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & 0x20u) != 0) {  // 002B4CBC jz 0x002B4CDC
        c.eax = R32(c.ecx + 0x80u);  // 002B4CBE mov eax, [ecx+0x80]
        Push(c, c.esi);  // 002B4CC4 push esi
        c.esi = R32(0x95F4D8u);  // 002B4CC5 mov esi, [0x0095F4D8]
        c.eax = R32(c.esi + c.eax * 4);  // 002B4CCB mov eax, [esi+eax*4]
        ua = R32(c.eax + 0x98u); ub = 0x3u;
        c.esi = Pop(c);  // 002B4CD5 pop esi
        if (ua == ub) goto loc_002B4D74;  // 002B4CD6 jz 0x002B4D74
    }
    c.eax = R32(c.ecx + 0x84u);  // 002B4CDC mov eax, [ecx+0x84]
    if (c.eax == 0) goto loc_002B4D6E;  // 002B4CE4 jz 0x002B4D6E
    if (c.eax == 0x1u) goto loc_002B4D6E;  // 002B4CED jz 0x002B4D6E
    if (c.eax == 0x2u) goto loc_002B4D6E;  // 002B4CF2 jz 0x002B4D6E
    if (c.eax == 0x5u) goto loc_002B4D6E;  // 002B4CF7 jz 0x002B4D6E
    if (c.eax == 0x7u) goto loc_002B4D6E;  // 002B4CFC jz 0x002B4D6E
    if (c.eax == 0x9u) goto loc_002B4D6E;  // 002B4D01 jz 0x002B4D6E
    if (c.eax == 0x8u) goto loc_002B4D6E;  // 002B4D06 jz 0x002B4D6E
    if (c.eax == 0x6u) goto loc_002B4D6E;  // 002B4D0B jz 0x002B4D6E
    if (c.eax == 0x4u) goto loc_002B4D6E;  // 002B4D10 jz 0x002B4D6E
    if (c.eax == 0x3u) goto loc_002B4D74;  // 002B4D15 jz 0x002B4D74
    if (c.eax == 0xBu) goto loc_002B4D74;  // 002B4D1A jz 0x002B4D74
    W32(c.ecx + 0x34u, 0x0u);  // 002B4D1C mov dword ptr [ecx+0x34], 0x00
    c.ecx = R32(c.edx);  // 002B4D23 mov ecx, [edx]
    W32(c.ecx + 0x38u, 0x0u);  // 002B4D25 mov dword ptr [ecx+0x38], 0x00
    c.eax = R32(c.edx);  // 002B4D2C mov eax, [edx]
    W32(c.eax + 0x84u, 0x0u);  // 002B4D2E mov dword ptr [eax+0x84], 0x00
    SetLow8(c.eax, uint32_t(R8(c.edx + 0xAu)));  // 002B4D38 mov al, byte ptr [edx+0x0A]
    c.ecx = 0u;  // 002B4D3B xor ecx, ecx
    if ((c.eax & 0xFF) == 0) goto loc_002B4D6E;  // 002B4D3F jz 0x002B4D6E
    c.edx = R32(c.edx);  // 002B4D41 mov edx, [edx]
    LoadSS(c, 0, R32(c.edx + 0x88u));  // 002B4D43 movss xmm0, dword ptr [edx+0x88]
    if (c.xmm[0].f[0] > F(0x83EC18u)) {  // 002B4D52 jbe 0x002B4D59
        c.ecx = 0x17u;  // 002B4D54 mov ecx, 0x17
    }
    c.edx = R32(c.edx + 0x4ECu);  // 002B4D59 mov edx, [edx+0x4EC]
    c.edx = c.edx & 0xFFFFFDFFu;  // 002B4D5F and edx, 0xFFFFFDFF
    if (c.edx == c.ecx) goto loc_002B4D6E;  // 002B4D67 jz 0x002B4D6E
    CallAt(c, 0x002AC7E0, 0x002B4D6E);  // 002B4D69 call 0x002AC7E0
loc_002B4D6E:
    c.eax = 0x1u;  // 002B4D6E mov eax, 0x01
    return Ret(c);  // 002B4D73 ret
loc_002B4D74:
    c.eax = 0u;  // 002B4D74 xor eax, eax
    return Ret(c);  // 002B4D76 ret
}

// PM_SetSlotWeapon (002B54C0)
// an owned weapon (its bit in ps +0x3f0) put in an inventory slot (ps +0x3f8 + slot) when its def's slot type
// (+0x9c, 1 to 6) allows it: by the game's jump table 0x002b5518 either slot 1 or 2, or only the slot of its own
// type; 1 when it was put there
void PM_SetSlotWeapon(X86Context& c) {
    c.ecx = c.eax;  // 002B54C0 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002B54C2 and ecx, 0x1F
    c.edx = 0x1u;  // 002B54C5 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002B54CA shl edx, cl
    c.ecx = c.eax;  // 002B54CC mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002B54CE sar ecx, 0x05
    if ((R32(c.edi + c.ecx * 4 + 0x3F0u) & c.edx) == 0) goto loc_002B5502;  // 002B54D8 jz 0x002B5502
    c.edx = R32(0x95F4D8u);  // 002B54DA mov edx, [0x0095F4D8]
    c.ecx = R32(c.edx + c.eax * 4);  // 002B54E0 mov ecx, [edx+eax*4]
    c.ecx = R32(c.ecx + 0x9Cu);  // 002B54E3 mov ecx, [ecx+0x9C]
    c.edx = c.ecx - 0x1u;  // 002B54E9 lea edx, [ecx-0x01]
    if (c.edx > 0x5u) goto loc_002B5502;  // 002B54EF jnbe 0x002B5502
    switch (R32(c.edx * 4 + 0x2B5518u)) {  // 002B54F1 jmp [edx*4+0x2B5518]
    case 0x2B54F8u: goto loc_002B54F8;
    case 0x2B5505u: goto loc_002B5505;
    default: return Jump(c, R32(c.edx * 4 + 0x2B5518u));
    }
loc_002B54F8:
    if (c.esi == 0x1u) goto loc_002B5509;  // 002B54FB jz 0x002B5509
    if (c.esi == 0x2u) goto loc_002B5509;  // 002B5500 jz 0x002B5509
loc_002B5502:
    c.eax = 0u;  // 002B5502 xor eax, eax
    return Ret(c);  // 002B5504 ret
loc_002B5505:
    if (c.esi != c.ecx) goto loc_002B5502;  // 002B5507 jnz 0x002B5502
loc_002B5509:
    W8(c.edi + c.esi * 1 + 0x3F8u, uint8_t((c.eax & 0xFF)));  // 002B5509 mov byte ptr [edi+esi*1+0x3F8], al
    c.eax = 0x1u;  // 002B5510 mov eax, 0x01
    return Ret(c);  // 002B5515 ret
}

// BG_FindItem (002B6A70): an item found by name (in: ECX, ESI)
void BG_FindItem(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 002B6A70 push ebx
    Push(c, c.ebp);  // 002B6A71 push ebp
    Push(c, c.edi);  // 002B6A72 push edi
    c.ebp = 0x1u;  // 002B6A73 mov ebp, 0x01
    c.edi = 0x96BD48u;  // 002B6A78 mov edi, 0x96BD48
    // 002B6A7D lea ecx, [ecx] (filler)
loc_002B6A80:
    if (int32_t(c.ebp) <= int32_t(R32(0x95F4D4u))) {  // 002B6A86 jnle 0x002B6ABC
        ua = c.esi;
        c.eax = R32(0x95F4D8u);  // 002B6A8A mov eax, [0x0095F4D8]
        c.ecx = R32(c.eax + c.ebp * 4);  // 002B6A8F mov ecx, [eax+ebp*4]
        c.eax = R32(c.ecx + 0x8u);  // 002B6A92 mov eax, [ecx+0x08]
        if (ua == 0) goto loc_002B6AFA;  // 002B6A95 jz 0x002B6AFA
        if (c.eax == 0) goto loc_002B6AFA;  // 002B6A99 jz 0x002B6AFA
        Push(c, 0x1869Fu);  // 002B6A9B push 0x1869F
        Push(c, c.eax);  // 002B6AA0 push eax
        Push(c, c.esi);  // 002B6AA1 push esi
        CallAt(c, 0x000441C0, 0x002B6AA7);  // 002B6AA2 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 002B6AA7 add esp, 0x0C
        if (c.eax != 0) goto loc_002B6AFA;  // 002B6AAC jnz 0x002B6AFA
        c.eax = c.ebp;  // 002B6AAE mov eax, ebp
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 002B6AB0 imul eax, eax, 0x34
        c.edi = Pop(c);  // 002B6AB3 pop edi
        c.ebp = Pop(c);  // 002B6AB4 pop ebp
        c.eax = c.eax + 0x96BD10u;  // 002B6AB5 add eax, 0x96BD10
        c.ebx = Pop(c);  // 002B6ABA pop ebx
        return Ret(c);  // 002B6ABB ret
    }
    c.eax = R32(c.edi + 0x18u);  // 002B6ABC mov eax, [edi+0x18]
    ua = c.eax;
    c.ebx = c.edi - 0x4u;  // 002B6AC1 lea ebx, [edi-0x04]
    if (ua == 0) goto loc_002B6ADD;  // 002B6AC4 jz 0x002B6ADD
    if (c.esi == 0) goto loc_002B6ADD;  // 002B6AC8 jz 0x002B6ADD
    Push(c, 0x1869Fu);  // 002B6ACA push 0x1869F
    Push(c, c.esi);  // 002B6ACF push esi
    Push(c, c.eax);  // 002B6AD0 push eax
    CallAt(c, 0x000441C0, 0x002B6AD6);  // 002B6AD1 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B6AD6 add esp, 0x0C
    if (c.eax == 0) goto loc_002B6B10;  // 002B6ADB jz 0x002B6B10
loc_002B6ADD:
    c.eax = R32(c.edi);  // 002B6ADD mov eax, [edi]
    if (c.eax == 0) goto loc_002B6AFA;  // 002B6AE1 jz 0x002B6AFA
    if (c.esi == 0) goto loc_002B6AFA;  // 002B6AE5 jz 0x002B6AFA
    Push(c, 0x1869Fu);  // 002B6AE7 push 0x1869F
    Push(c, c.esi);  // 002B6AEC push esi
    Push(c, c.eax);  // 002B6AED push eax
    CallAt(c, 0x000441C0, 0x002B6AF3);  // 002B6AEE call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B6AF3 add esp, 0x0C
    if (c.eax == 0) goto loc_002B6B10;  // 002B6AF8 jz 0x002B6B10
loc_002B6AFA:
    c.edi = c.edi + 0x34u;  // 002B6AFA add edi, 0x34
    c.ebp = c.ebp + 1u;  // 002B6AFD inc ebp
    if (int32_t(c.edi) < int32_t(0x96D8B4u)) goto loc_002B6A80;  // 002B6B04 jl 0x002B6A80
    c.edi = Pop(c);  // 002B6B0A pop edi
    c.ebp = Pop(c);  // 002B6B0B pop ebp
    c.eax = 0u;  // 002B6B0C xor eax, eax
    c.ebx = Pop(c);  // 002B6B0E pop ebx
    return Ret(c);  // 002B6B0F ret
loc_002B6B10:
    c.edi = Pop(c);  // 002B6B10 pop edi
    c.ebp = Pop(c);  // 002B6B11 pop ebp
    c.eax = c.ebx;  // 002B6B12 mov eax, ebx
    c.ebx = Pop(c);  // 002B6B14 pop ebx
    return Ret(c);  // 002B6B15 ret
}

// PM_UpdateAimDownSightFrac (002AC840)
// the aim down the sights fraction (ps +0x88): 0 for a def without ADS (+0x6dc) outside a scripted view (ps +0xc0
// 0x106000); else aiming wanted with the ADS button (ps +0x2c 0x20) unless reloading or rechambering past the def's
// +0x80c (type 3 defs kept aiming, +0x708 defs blocked in any reload state) or switching (state 4 without +0x6e0),
// or held by a def's +0x6f4 while firing (state 3 with ps +0x38); type 8 defs follow states 0xc (in) and 0xd (out);
// moved to the target: set at once in a scripted view, else by msec times +0x868 in (legs 0x15 leaving 0) or +0x86c
// out (legs 0x16 leaving the top), clamped to 0..0x0083eb20 with torso 0x17 at the top, legs 0 at the bottom
void PM_UpdateAimDownSightFrac(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float with = 0.0f;  // what xmm0 is compared with before the lahf at 002AC95A
    Push(c, c.ebx);  // 002AC840 push ebx
    c.ebx = R32(0x92EFF4u);  // 002AC841 mov ebx, [0x0092EFF4]
    Push(c, c.esi);  // 002AC847 push esi
    c.esi = R32(0x960020u);  // 002AC848 mov esi, [0x00960020]
    c.eax = R32(c.esi + 0x6DCu);  // 002AC84E mov eax, [esi+0x6DC]
    if (c.eax != 0) goto loc_002AC874;  // 002AC856 jnz 0x002AC874
    c.eax = R32(c.ebx);  // 002AC858 mov eax, [ebx]
    if ((R32(c.eax + 0xC0u) & 0x106000u) != 0) goto loc_002AC874;  // 002AC864 jnz 0x002AC874
    c.xmm[0] = X86Xmm{};  // 002AC866 xorps xmm0, xmm0
    c.esi = Pop(c);  // 002AC869 pop esi
    W32(c.eax + 0x88u, c.xmm[0].u[0]);  // 002AC86A movss [eax+0x88], xmm0
    c.ebx = Pop(c);  // 002AC872 pop ebx
    return Ret(c);  // 002AC873 ret
loc_002AC874:
    c.eax = R32(c.esi + 0x708u);  // 002AC874 mov eax, [esi+0x708]
    Push(c, c.edi);  // 002AC87A push edi
    c.edi = 0u;  // 002AC87B xor edi, edi
    if (c.eax != 0) goto loc_002AC8AD;  // 002AC87F jnz 0x002AC8AD
    c.ecx = R32(c.ebx);  // 002AC881 mov ecx, [ebx]
    c.edx = R32(c.ecx + 0x84u);  // 002AC883 mov edx, [ecx+0x84]
    if (c.edx != 0x5u) {  // 002AC88C jz 0x002AC893
        if (c.edx != 0xEu) goto loc_002AC8A9;  // 002AC891 jnz 0x002AC8A9
    }
    c.edx = R32(c.ecx + 0x34u);  // 002AC893 mov edx, [ecx+0x34]
    c.edx = c.edx - R32(c.esi + 0x80Cu);  // 002AC896 sub edx, [esi+0x80C]
    if (int32_t(c.edx) <= 0) goto loc_002AC8A9;  // 002AC89E jle 0x002AC8A9
    if (R32(c.esi + 0x98u) != 0x3u) goto loc_002AC8FE;  // 002AC8A7 jnz 0x002AC8FE
loc_002AC8A9:
    if (c.eax == 0) goto loc_002AC8E9;  // 002AC8AB jz 0x002AC8E9
loc_002AC8AD:
    if (R32(c.esi + 0x98u) == 0x3u) goto loc_002AC8E9;  // 002AC8B4 jz 0x002AC8E9
    c.ecx = R32(c.ebx);  // 002AC8B6 mov ecx, [ebx]
    c.eax = R32(c.ecx + 0x84u);  // 002AC8B8 mov eax, [ecx+0x84]
    if (c.eax == 0x5u) goto loc_002AC8FE;  // 002AC8C1 jz 0x002AC8FE
    if (c.eax == 0x6u) goto loc_002AC8FE;  // 002AC8C6 jz 0x002AC8FE
    if (c.eax == 0xEu) goto loc_002AC8FE;  // 002AC8CB jz 0x002AC8FE
    if (c.eax == 0x7u) goto loc_002AC8FE;  // 002AC8D0 jz 0x002AC8FE
    if (c.eax == 0x8u) goto loc_002AC8FE;  // 002AC8D5 jz 0x002AC8FE
    if (c.eax != 0x9u) goto loc_002AC8E9;  // 002AC8DA jnz 0x002AC8E9
    c.eax = R32(c.ecx + 0x34u);  // 002AC8DC mov eax, [ecx+0x34]
    c.eax = c.eax - R32(c.esi + 0x80Cu);  // 002AC8DF sub eax, [esi+0x80C]
    if (int32_t(c.eax) > 0) goto loc_002AC8FE;  // 002AC8E7 jnle 0x002AC8FE
loc_002AC8E9:
    c.eax = R32(c.esi + 0x6E0u);  // 002AC8E9 mov eax, [esi+0x6E0]
    if (c.eax != 0) goto loc_002AC902;  // 002AC8F1 jnz 0x002AC902
    c.ecx = R32(c.ebx);  // 002AC8F3 mov ecx, [ebx]
    if (R32(c.ecx + 0x84u) != 0x4u) goto loc_002AC902;  // 002AC8FC jnz 0x002AC902
loc_002AC8FE:
    c.edi = 0u;  // 002AC8FE xor edi, edi
    goto loc_002AC90F;  // 002AC900 jmp 0x002AC90F
loc_002AC902:
    c.ecx = R32(c.ebx);  // 002AC902 mov ecx, [ebx]
    if ((uint32_t(R8(c.ecx + 0x2Cu)) & 0x20u) == 0) goto loc_002AC90F;  // 002AC908 jz 0x002AC90F
    c.edi = 0x1u;  // 002AC90A mov edi, 0x01
loc_002AC90F:
    c.eax = R32(c.esi + 0x6F4u);  // 002AC90F mov eax, [esi+0x6F4]
    if (c.eax == 0) goto loc_002AC92E;  // 002AC917 jz 0x002AC92E
    c.eax = R32(c.ecx + 0x38u);  // 002AC919 mov eax, [ecx+0x38]
    if (c.eax == 0) goto loc_002AC92E;  // 002AC91E jz 0x002AC92E
    if (R32(c.ecx + 0x84u) != 0x3u) goto loc_002AC92E;  // 002AC927 jnz 0x002AC92E
    c.edi = 0x1u;  // 002AC929 mov edi, 0x01
loc_002AC92E:
    ua = R32(c.esi + 0x98u); ub = 0x8u;
    c.xmm[2] = X86Xmm{};  // 002AC935 xorps xmm2, xmm2
    LoadSS(c, 1, R32(0x83EB20u));  // 002AC938 movss xmm1, dword ptr [0x0083EB20]
    if (ua != ub) goto loc_002AC998;  // 002AC940 jnz 0x002AC998
    c.eax = R32(c.ecx + 0x84u);  // 002AC942 mov eax, [ecx+0x84]
    if (c.eax != 0xDu) goto loc_002AC981;  // 002AC94B jnz 0x002AC981
    c.edi = 0u;  // 002AC94D xor edi, edi
loc_002AC94F:
    LoadSS(c, 0, R32(c.ecx + 0x88u));  // 002AC94F movss xmm0, dword ptr [ecx+0x88]
    with = c.xmm[2].f[0];  // 002AC957 ucomiss xmm0, xmm2
loc_002AC95A:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], with));  // 002AC95A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002ACA96;  // 002AC95E jnp 0x002ACA96
    if ((R32(c.ecx + 0xC0u) & 0x106000u) == 0) goto loc_002AC9B6;  // 002AC96E jz 0x002AC9B6
    if (c.edi == 0) goto loc_002AC9A9;  // 002AC972 jz 0x002AC9A9
    W32(c.ecx + 0x88u, c.xmm[1].u[0]);  // 002AC974 movss [ecx+0x88], xmm1
    goto loc_002ACA57;  // 002AC97C jmp 0x002ACA57
loc_002AC981:
    if (c.eax != 0xCu) goto loc_002AC998;  // 002AC984 jnz 0x002AC998
    LoadSS(c, 0, R32(c.ecx + 0x88u));  // 002AC986 movss xmm0, dword ptr [ecx+0x88]
    c.edi = 0x1u;  // 002AC98E mov edi, 0x01
    with = c.xmm[1].f[0];  // 002AC993 ucomiss xmm0, xmm1
    goto loc_002AC95A;  // 002AC996 jmp 0x002AC95A
loc_002AC998:
    if (c.edi == 0) goto loc_002AC94F;  // 002AC99A jz 0x002AC94F
    LoadSS(c, 0, R32(c.ecx + 0x88u));  // 002AC99C movss xmm0, dword ptr [ecx+0x88]
    with = c.xmm[1].f[0];  // 002AC9A4 ucomiss xmm0, xmm1
    goto loc_002AC95A;  // 002AC9A7 jmp 0x002AC95A
loc_002AC9A9:
    W32(c.ecx + 0x88u, c.xmm[2].u[0]);  // 002AC9A9 movss [ecx+0x88], xmm2
    goto loc_002ACA57;  // 002AC9B1 jmp 0x002ACA57
loc_002AC9B6:
    ua = c.edi;
    LoadSS(c, 0, R32(c.ecx + 0x88u));  // 002AC9B8 movss xmm0, dword ptr [ecx+0x88]
    if (ua == 0) goto loc_002ACA0F;  // 002AC9C0 jz 0x002ACA0F
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002AC9C5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002AC9EB;  // 002AC9C9 jp 0x002AC9EB
    c.ecx = R32(c.ecx + 0x84u);  // 002AC9CB mov ecx, [ecx+0x84]
    if (c.ecx == 0x7u) goto loc_002AC9EB;  // 002AC9D4 jz 0x002AC9EB
    if (c.ecx == 0xEu) goto loc_002AC9EB;  // 002AC9D9 jz 0x002AC9EB
    c.ecx = 0x15u;  // 002AC9DB mov ecx, 0x15
    CallAt(c, 0x002AC7E0, 0x002AC9E5);  // 002AC9E0 call 0x002AC7E0
    c.esi = R32(0x960020u);  // 002AC9E5 mov esi, [0x00960020]
loc_002AC9EB:
    c.eax = R32(c.ebx);  // 002AC9EB mov eax, [ebx]
    c.xmm[0].f[0] = float(int32_t(R32(0x95FFA8u)));  // 002AC9ED cvtsi2ss xmm0, [0x0095FFA8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x868u));  // 002AC9F5 mulss xmm0, [esi+0x868]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x88u));  // 002AC9FD addss xmm0, [eax+0x88]
    W32(c.eax + 0x88u, c.xmm[0].u[0]);  // 002ACA05 movss [eax+0x88], xmm0
    goto loc_002ACA57;  // 002ACA0D jmp 0x002ACA57
loc_002ACA0F:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002ACA12 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002ACA31;  // 002ACA16 jp 0x002ACA31
    if (R32(c.ecx + 0x84u) == 0x7u) goto loc_002ACA31;  // 002ACA1F jz 0x002ACA31
    c.ecx = 0x16u;  // 002ACA21 mov ecx, 0x16
    CallAt(c, 0x002AC7E0, 0x002ACA2B);  // 002ACA26 call 0x002AC7E0
    c.esi = R32(0x960020u);  // 002ACA2B mov esi, [0x00960020]
loc_002ACA31:
    c.eax = R32(c.ebx);  // 002ACA31 mov eax, [ebx]
    c.xmm[0].f[0] = float(int32_t(R32(0x95FFA8u)));  // 002ACA33 cvtsi2ss xmm0, [0x0095FFA8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x86Cu));  // 002ACA3B mulss xmm0, [esi+0x86C]
    LoadSS(c, 3, R32(c.eax + 0x88u));  // 002ACA43 movss xmm3, dword ptr [eax+0x88]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 002ACA4B subss xmm3, xmm0
    W32(c.eax + 0x88u, c.xmm[3].u[0]);  // 002ACA4F movss [eax+0x88], xmm3
loc_002ACA57:
    c.eax = R32(c.ebx);  // 002ACA57 mov eax, [ebx]
    LoadSS(c, 0, R32(c.eax + 0x88u));  // 002ACA59 movss xmm0, dword ptr [eax+0x88]
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_002ACAB5;  // 002ACA64 jb 0x002ACAB5
    W32(c.eax + 0x88u, c.xmm[1].u[0]);  // 002ACA66 movss [eax+0x88], xmm1
    c.eax = R32(c.ebx);  // 002ACA6E mov eax, [ebx]
    if (int32_t(R32(c.eax + 0x24u)) >= int32_t(0x4u)) goto loc_002ACA96;  // 002ACA74 jnl 0x002ACA96
    SetLow8(c.ecx, uint32_t(R8(c.ebx + 0xAu)));  // 002ACA76 mov cl, byte ptr [ebx+0x0A]
    if ((c.ecx & 0xFF) == 0) goto loc_002ACA96;  // 002ACA7B jz 0x002ACA96
    c.ecx = R32(0x960020u);  // 002ACA7D mov ecx, [0x00960020]
    if (R32(c.ecx + 0x94u) != 0x5u) goto loc_002ACA9A;  // 002ACA8A jnz 0x002ACA9A
    W32(c.eax + 0x4ECu, 0x17u);  // 002ACA8C mov dword ptr [eax+0x4EC], 0x17
loc_002ACA96:
    c.edi = Pop(c);  // 002ACA96 pop edi
    c.esi = Pop(c);  // 002ACA97 pop esi
    c.ebx = Pop(c);  // 002ACA98 pop ebx
    return Ret(c);  // 002ACA99 ret
loc_002ACA9A:
    c.edx = R32(c.eax + 0x4ECu);  // 002ACA9A mov edx, [eax+0x4EC]
    c.edx = ~c.edx;  // 002ACAA0 not edx
    c.edi = Pop(c);  // 002ACAA2 pop edi
    c.edx = c.edx & 0x200u;  // 002ACAA3 and edx, 0x200
    c.edx = c.edx | 0x17u;  // 002ACAA9 or edx, 0x17
    c.esi = Pop(c);  // 002ACAAC pop esi
    W32(c.eax + 0x4ECu, c.edx);  // 002ACAAD mov [eax+0x4EC], edx
    c.ebx = Pop(c);  // 002ACAB3 pop ebx
    return Ret(c);  // 002ACAB4 ret
loc_002ACAB5:
    if (!(c.xmm[2].f[0] >= F(c.eax + 0x88u))) goto loc_002ACA96;  // 002ACABC jb 0x002ACA96
    W32(c.eax + 0x88u, c.xmm[2].u[0]);  // 002ACABE movss [eax+0x88], xmm2
    c.eax = R32(c.ebx);  // 002ACAC6 mov eax, [ebx]
    c.eax = R32(c.eax + 0x84u);  // 002ACAC8 mov eax, [eax+0x84]
    if (c.eax == 0x7u) goto loc_002ACA96;  // 002ACAD1 jz 0x002ACA96
    if (c.eax == 0x5u) goto loc_002ACA96;  // 002ACAD6 jz 0x002ACA96
    c.edi = Pop(c);  // 002ACAD8 pop edi
    c.esi = Pop(c);  // 002ACAD9 pop esi
    c.ecx = 0u;  // 002ACADA xor ecx, ecx
    c.ebx = Pop(c);  // 002ACADC pop ebx
    return Jump(c, 0x002AC7E0);  // 002ACADD jmp 0x002AC7E0
}

// PM_FinishWeaponState (002B4A30)
// the end of a weapon state (raise 1, ADS raise 0xc, ADS drop 0xd): back to ready (0), and the legs, unless dead or
// with no weapon in the command, to the idle animation (none when the weapon def +0x94 is 5) with the animation's
// toggle bit 0x200 flipped; 1 when the state was the one asked, else 0
void PM_FinishWeaponState(X86Context& c) {
    c.ecx = R32(0x92EFF4u);  // 002B4A30 mov ecx, [0x0092EFF4]
    c.eax = R32(c.ecx);  // 002B4A36 mov eax, [ecx]
    if (R32(c.eax + 0x84u) != 0xDu) goto loc_002B4AA3;  // 002B4A3F jnz 0x002B4AA3
    c.edx = 0u;  // 002B4A41 xor edx, edx
    W32(c.eax + 0x84u, c.edx);  // 002B4A43 mov [eax+0x84], edx
    c.eax = R32(c.ecx);  // 002B4A49 mov eax, [ecx]
    if (int32_t(R32(c.eax + 0x24u)) >= int32_t(0x4u)) goto loc_002B4A9D;  // 002B4A4F jnl 0x002B4A9D
    if (uint32_t(R8(c.ecx + 0xAu)) == (c.edx & 0xFF)) goto loc_002B4A9D;  // 002B4A54 jz 0x002B4A9D
    c.ecx = R32(0x960020u);  // 002B4A56 mov ecx, [0x00960020]
    if (R32(c.ecx + 0x94u) == 0x5u) {  // 002B4A63 jnz 0x002B4A71
        W32(c.eax + 0x4ECu, c.edx);  // 002B4A65 mov [eax+0x4EC], edx
        c.eax = 0x1u;  // 002B4A6B mov eax, 0x01
        return Ret(c);  // 002B4A70 ret
    }
    LoadSS(c, 0, R32(c.eax + 0x88u));  // 002B4A71 movss xmm0, dword ptr [eax+0x88]
    if (c.xmm[0].f[0] > F(0x83EC18u)) {  // 002B4A80 jbe 0x002B4A87
        c.edx = 0x17u;  // 002B4A82 mov edx, 0x17
    }
    c.ecx = R32(c.eax + 0x4ECu);  // 002B4A87 mov ecx, [eax+0x4EC]
    c.ecx = ~c.ecx;  // 002B4A8D not ecx
    c.ecx = c.ecx & 0x200u;  // 002B4A8F and ecx, 0x200
    c.ecx = c.ecx | c.edx;  // 002B4A95 or ecx, edx
    W32(c.eax + 0x4ECu, c.ecx);  // 002B4A97 mov [eax+0x4EC], ecx
loc_002B4A9D:
    c.eax = 0x1u;  // 002B4A9D mov eax, 0x01
    return Ret(c);  // 002B4AA2 ret
loc_002B4AA3:
    c.eax = 0u;  // 002B4AA3 xor eax, eax
    return Ret(c);  // 002B4AA5 ret
}

// PM_FinishWeaponState_002B4AB0 (002B4AB0)
// the end of a weapon state (raise 1, ADS raise 0xc, ADS drop 0xd): back to ready (0), and the legs, unless dead or
// with no weapon in the command, to the idle animation (none when the weapon def +0x94 is 5) with the animation's
// toggle bit 0x200 flipped; 1 when the state was the one asked, else 0
void PM_FinishWeaponState_002B4AB0(X86Context& c) {
    c.ecx = R32(0x92EFF4u);  // 002B4AB0 mov ecx, [0x0092EFF4]
    c.eax = R32(c.ecx);  // 002B4AB6 mov eax, [ecx]
    if (R32(c.eax + 0x84u) != 0xCu) goto loc_002B4B23;  // 002B4ABF jnz 0x002B4B23
    c.edx = 0u;  // 002B4AC1 xor edx, edx
    W32(c.eax + 0x84u, c.edx);  // 002B4AC3 mov [eax+0x84], edx
    c.eax = R32(c.ecx);  // 002B4AC9 mov eax, [ecx]
    if (int32_t(R32(c.eax + 0x24u)) >= int32_t(0x4u)) goto loc_002B4B1D;  // 002B4ACF jnl 0x002B4B1D
    if (uint32_t(R8(c.ecx + 0xAu)) == (c.edx & 0xFF)) goto loc_002B4B1D;  // 002B4AD4 jz 0x002B4B1D
    c.ecx = R32(0x960020u);  // 002B4AD6 mov ecx, [0x00960020]
    if (R32(c.ecx + 0x94u) == 0x5u) {  // 002B4AE3 jnz 0x002B4AF1
        W32(c.eax + 0x4ECu, c.edx);  // 002B4AE5 mov [eax+0x4EC], edx
        c.eax = 0x1u;  // 002B4AEB mov eax, 0x01
        return Ret(c);  // 002B4AF0 ret
    }
    LoadSS(c, 0, R32(c.eax + 0x88u));  // 002B4AF1 movss xmm0, dword ptr [eax+0x88]
    if (c.xmm[0].f[0] > F(0x83EC18u)) {  // 002B4B00 jbe 0x002B4B07
        c.edx = 0x17u;  // 002B4B02 mov edx, 0x17
    }
    c.ecx = R32(c.eax + 0x4ECu);  // 002B4B07 mov ecx, [eax+0x4EC]
    c.ecx = ~c.ecx;  // 002B4B0D not ecx
    c.ecx = c.ecx & 0x200u;  // 002B4B0F and ecx, 0x200
    c.ecx = c.ecx | c.edx;  // 002B4B15 or ecx, edx
    W32(c.eax + 0x4ECu, c.ecx);  // 002B4B17 mov [eax+0x4EC], ecx
loc_002B4B1D:
    c.eax = 0x1u;  // 002B4B1D mov eax, 0x01
    return Ret(c);  // 002B4B22 ret
loc_002B4B23:
    c.eax = 0u;  // 002B4B23 xor eax, eax
    return Ret(c);  // 002B4B25 ret
}

// PM_FinishWeaponState_002B4B30 (002B4B30)
// the end of a weapon state (raise 1, ADS raise 0xc, ADS drop 0xd): back to ready (0), and the legs, unless dead or
// with no weapon in the command, to the idle animation (none when the weapon def +0x94 is 5) with the animation's
// toggle bit 0x200 flipped; 1 when the state was the one asked, else 0
void PM_FinishWeaponState_002B4B30(X86Context& c) {
    c.ecx = R32(0x92EFF4u);  // 002B4B30 mov ecx, [0x0092EFF4]
    c.eax = R32(c.ecx);  // 002B4B36 mov eax, [ecx]
    if (R32(c.eax + 0x84u) != 0x1u) goto loc_002B4BA3;  // 002B4B3F jnz 0x002B4BA3
    c.edx = 0u;  // 002B4B41 xor edx, edx
    W32(c.eax + 0x84u, c.edx);  // 002B4B43 mov [eax+0x84], edx
    c.eax = R32(c.ecx);  // 002B4B49 mov eax, [ecx]
    if (int32_t(R32(c.eax + 0x24u)) >= int32_t(0x4u)) goto loc_002B4B9D;  // 002B4B4F jnl 0x002B4B9D
    if (uint32_t(R8(c.ecx + 0xAu)) == (c.edx & 0xFF)) goto loc_002B4B9D;  // 002B4B54 jz 0x002B4B9D
    c.ecx = R32(0x960020u);  // 002B4B56 mov ecx, [0x00960020]
    if (R32(c.ecx + 0x94u) == 0x5u) {  // 002B4B63 jnz 0x002B4B71
        W32(c.eax + 0x4ECu, c.edx);  // 002B4B65 mov [eax+0x4EC], edx
        c.eax = 0x1u;  // 002B4B6B mov eax, 0x01
        return Ret(c);  // 002B4B70 ret
    }
    LoadSS(c, 0, R32(c.eax + 0x88u));  // 002B4B71 movss xmm0, dword ptr [eax+0x88]
    if (c.xmm[0].f[0] > F(0x83EC18u)) {  // 002B4B80 jbe 0x002B4B87
        c.edx = 0x17u;  // 002B4B82 mov edx, 0x17
    }
    c.ecx = R32(c.eax + 0x4ECu);  // 002B4B87 mov ecx, [eax+0x4EC]
    c.ecx = ~c.ecx;  // 002B4B8D not ecx
    c.ecx = c.ecx & 0x200u;  // 002B4B8F and ecx, 0x200
    c.ecx = c.ecx | c.edx;  // 002B4B95 or ecx, edx
    W32(c.eax + 0x4ECu, c.ecx);  // 002B4B97 mov [eax+0x4EC], ecx
loc_002B4B9D:
    c.eax = 0x1u;  // 002B4B9D mov eax, 0x01
    return Ret(c);  // 002B4BA2 ret
loc_002B4BA3:
    c.eax = 0u;  // 002B4BA3 xor eax, eax
    return Ret(c);  // 002B4BA5 ret
}

// PM_SetLegsAnimIfChanged (002B4BB0): with legs animation allowed (+0xA): animation ecx (0x17 for none while the
// view is above 0.9) started when it differs from the current one (in: EDX, ECX)
void PM_SetLegsAnimIfChanged(X86Context& c) {
    c.eax = R32(0x92EFF4u);  // 002B4BB0 mov eax, [0x0092EFF4]
    SetLow8(c.edx, uint32_t(R8(c.eax + 0xAu)));  // 002B4BB5 mov dl, byte ptr [eax+0x0A]
    if ((c.edx & 0xFF) == 0) goto loc_002B4BEF;  // 002B4BBA jz 0x002B4BEF
    if (c.ecx != 0) goto loc_002B4BD8;  // 002B4BBE jnz 0x002B4BD8
    c.edx = R32(c.eax);  // 002B4BC0 mov edx, [eax]
    LoadSS(c, 0, R32(c.edx + 0x88u));  // 002B4BC2 movss xmm0, dword ptr [edx+0x88]
    if (!(c.xmm[0].f[0] > F(0x83EC18u))) goto loc_002B4BD8;  // 002B4BD1 jbe 0x002B4BD8
    c.ecx = 0x17u;  // 002B4BD3 mov ecx, 0x17
loc_002B4BD8:
    c.eax = R32(c.eax);  // 002B4BD8 mov eax, [eax]
    c.edx = R32(c.eax + 0x4ECu);  // 002B4BDA mov edx, [eax+0x4EC]
    c.edx = c.edx & 0xFFFFFDFFu;  // 002B4BE0 and edx, 0xFFFFFDFF
    if (c.edx == c.ecx) goto loc_002B4BEF;  // 002B4BE8 jz 0x002B4BEF
    return Jump(c, 0x002AC7E0);  // 002B4BEA jmp 0x002AC7E0
loc_002B4BEF:
    return Ret(c);  // 002B4BEF ret
}

// BG_GetWeaponField6EC (002B4BF0): +0x6EC of weapon ecx's definition (0x95F4D8) (in: ECX)
void BG_GetWeaponField6EC(X86Context& c) {
    c.eax = R32(0x95F4D8u);  // 002B4BF0 mov eax, [0x0095F4D8]
    c.edx = R32(c.eax + c.ecx * 4);  // 002B4BF5 mov edx, [eax+ecx*4]
    c.eax = R32(c.edx + 0x6ECu);  // 002B4BF8 mov eax, [edx+0x6EC]
    return Ret(c);  // 002B4BFE ret
}

// BG_GetWeaponField598 (002B4C00): +0x598 of weapon ecx's definition (in: ECX)
void BG_GetWeaponField598(X86Context& c) {
    c.eax = R32(0x95F4D8u);  // 002B4C00 mov eax, [0x0095F4D8]
    c.edx = R32(c.eax + c.ecx * 4);  // 002B4C05 mov edx, [eax+ecx*4]
    c.eax = R32(c.edx + 0x598u);  // 002B4C08 mov eax, [edx+0x598]
    return Ret(c);  // 002B4C0E ret
}

// BG_GetWeaponField5A0 (002B4C10): +0x5A0 of weapon ecx's definition (in: ECX)
void BG_GetWeaponField5A0(X86Context& c) {
    c.eax = R32(0x95F4D8u);  // 002B4C10 mov eax, [0x0095F4D8]
    c.edx = R32(c.eax + c.ecx * 4);  // 002B4C15 mov edx, [eax+ecx*4]
    c.eax = R32(c.edx + 0x5A0u);  // 002B4C18 mov eax, [edx+0x5A0]
    return Ret(c);  // 002B4C1E ret
}

// PM_CancelWeaponState (002B4C20)
// with move flag 0x10000: a weapon state other than ready, raising, dropping, firing (3), 4 to 9 and 0xb is ended
// (weapon times cleared, ready, legs to animation 0xa); 0 in states 3 and 0xb, else 1
void PM_CancelWeaponState(X86Context& c) {
    c.ecx = R32(0x92EFF4u);  // 002B4C20 mov ecx, [0x0092EFF4]
    c.edx = R32(c.ecx);  // 002B4C26 mov edx, [ecx]
    c.eax = R32(c.edx + 0x84u);  // 002B4C28 mov eax, [edx+0x84]
    if (c.eax == 0) goto loc_002B4CA4;  // 002B4C30 jz 0x002B4CA4
    if (c.eax == 0x1u) goto loc_002B4CA4;  // 002B4C35 jz 0x002B4CA4
    if (c.eax == 0x2u) goto loc_002B4CA4;  // 002B4C3A jz 0x002B4CA4
    if (c.eax == 0x5u) goto loc_002B4CA4;  // 002B4C3F jz 0x002B4CA4
    if (c.eax == 0x7u) goto loc_002B4CA4;  // 002B4C44 jz 0x002B4CA4
    if (c.eax == 0x9u) goto loc_002B4CA4;  // 002B4C49 jz 0x002B4CA4
    if (c.eax == 0x8u) goto loc_002B4CA4;  // 002B4C4E jz 0x002B4CA4
    if (c.eax == 0x6u) goto loc_002B4CA4;  // 002B4C53 jz 0x002B4CA4
    if (c.eax == 0x4u) goto loc_002B4CA4;  // 002B4C58 jz 0x002B4CA4
    if (c.eax == 0x3u) goto loc_002B4CAA;  // 002B4C5D jz 0x002B4CAA
    if (c.eax == 0xBu) goto loc_002B4CAA;  // 002B4C62 jz 0x002B4CAA
    W32(c.edx + 0x34u, 0x0u);  // 002B4C64 mov dword ptr [edx+0x34], 0x00
    c.eax = R32(c.ecx);  // 002B4C6B mov eax, [ecx]
    W32(c.eax + 0x38u, 0x0u);  // 002B4C6D mov dword ptr [eax+0x38], 0x00
    c.edx = R32(c.ecx);  // 002B4C74 mov edx, [ecx]
    W32(c.edx + 0x84u, 0x0u);  // 002B4C76 mov dword ptr [edx+0x84], 0x00
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xAu)));  // 002B4C80 mov al, byte ptr [ecx+0x0A]
    if ((c.eax & 0xFF) == 0) goto loc_002B4CA4;  // 002B4C85 jz 0x002B4CA4
    c.eax = R32(c.ecx);  // 002B4C87 mov eax, [ecx]
    c.ecx = R32(c.eax + 0x4ECu);  // 002B4C89 mov ecx, [eax+0x4EC]
    c.ecx = c.ecx & 0xFFFFFDFFu;  // 002B4C8F and ecx, 0xFFFFFDFF
    if (c.ecx == 0xAu) goto loc_002B4CA4;  // 002B4C98 jz 0x002B4CA4
    c.ecx = 0xAu;  // 002B4C9A mov ecx, 0x0A
    CallAt(c, 0x002AC7E0, 0x002B4CA4);  // 002B4C9F call 0x002AC7E0
loc_002B4CA4:
    c.eax = 0x1u;  // 002B4CA4 mov eax, 0x01
    return Ret(c);  // 002B4CA9 ret
loc_002B4CAA:
    c.eax = 0u;  // 002B4CAA xor eax, eax
    return Ret(c);  // 002B4CAC ret
}

// BG_GetWeaponSpreadRadians (002B4F90): weapon ecx's +0x860 (argument set) or +0x85C, times pi/180, in xmm0 (in:
// ECX)
void BG_GetWeaponSpreadRadians(X86Context& c) {
    c.eax = R32(0x95F4D8u);  // 002B4F90 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.ecx * 4);  // 002B4F95 mov eax, [eax+ecx*4]
    c.ecx = R32(c.esp + 0x4u);  // 002B4F98 mov ecx, [esp+0x04]
    if (c.ecx != 0) {  // 002B4F9E jz 0x002B4FB1
        LoadSS(c, 0, R32(c.eax + 0x860u));  // 002B4FA0 movss xmm0, dword ptr [eax+0x860]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDA8u));  // 002B4FA8 mulss xmm0, [0x0083EDA8]
        return Ret(c);  // 002B4FB0 ret
    }
    LoadSS(c, 0, R32(c.eax + 0x85Cu));  // 002B4FB1 movss xmm0, dword ptr [eax+0x85C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDA8u));  // 002B4FB9 mulss xmm0, [0x0083EDA8]
    return Ret(c);  // 002B4FC1 ret
}

// BG_GetWeaponField6DC (002B57F0): +0x6DC of weapon ecx's definition (in: ECX)
void BG_GetWeaponField6DC(X86Context& c) {
    c.eax = R32(0x95F4D8u);  // 002B57F0 mov eax, [0x0095F4D8]
    c.edx = R32(c.eax + c.ecx * 4);  // 002B57F5 mov edx, [eax+ecx*4]
    c.eax = R32(c.edx + 0x6DCu);  // 002B57F8 mov eax, [edx+0x6DC]
    return Ret(c);  // 002B57FE ret
}

// BG_FindWeaponByName (002B5800): the index of the weapon named edx (by its hash), 0 for no name (in: EDX)
void BG_FindWeaponByName(X86Context& c) {
    if (c.edx == 0) goto loc_002B5818;  // 002B5802 jz 0x002B5818
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002B5818;  // 002B5807 jz 0x002B5818
    Push(c, c.esi);  // 002B5809 push esi
    CallAt(c, 0x00292FE0, 0x002B580F);  // 002B580A call 0x00292FE0
    c.esi = c.eax;  // 002B580F mov esi, eax
    CallAt(c, 0x002ACB00, 0x002B5816);  // 002B5811 call 0x002ACB00
    c.esi = Pop(c);  // 002B5816 pop esi
    return Ret(c);  // 002B5817 ret
loc_002B5818:
    SetLow8(c.eax, 0u);  // 002B5818 xor al, al
    return Ret(c);  // 002B581A ret
}

// BG_SetupClipIndices (002B5920): each weapon's clip index set up (in: ECX)
void BG_SetupClipIndices(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002B5920 push ecx
    c.ecx = R32(0x95F4D4u);  // 002B5921 mov ecx, [0x0095F4D4]
    c.eax = 0x1u;  // 002B5927 mov eax, 0x01
    ua = c.ecx; ub = c.eax;
    W32(c.esp, c.eax);  // 002B592E mov [esp], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002B5A66;  // 002B5931 jl 0x002B5A66
    Push(c, c.ebx);  // 002B5937 push ebx
    Push(c, c.ebp);  // 002B5938 push ebp
    Push(c, c.esi);  // 002B5939 push esi
    Push(c, c.edi);  // 002B593A push edi
    c.ebp = 0x4u;  // 002B593B mov ebp, 0x04
loc_002B5940:
    c.eax = R32(0x95F4D8u);  // 002B5940 mov eax, [0x0095F4D8]
    c.ebx = R32(c.eax + c.ebp * 1);  // 002B5945 mov ebx, [eax+ebp*1]
    c.esi = R32(c.ebx + 0x59Cu);  // 002B5948 mov esi, [ebx+0x59C]
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002B5969;  // 002B5951 jz 0x002B5969
loc_002B5953:
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 002B5953 movsx ecx, byte ptr [esi]
    Push(c, c.ecx);  // 002B5956 push ecx
    CallAt(c, 0x001EED48, 0x002B595C);  // 002B5957 call 0x001EED48
    c.esp = c.esp + 0x4u;  // 002B595C add esp, 0x04
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 002B595F mov byte ptr [esi], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002B5961 mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 002B5964 inc esi
    if ((c.eax & 0xFF) != 0) goto loc_002B5953;  // 002B5967 jnz 0x002B5953
loc_002B5969:
    c.eax = R32(0x929B14u);  // 002B5969 mov eax, [0x00929B14]
    c.edi = 0u;  // 002B596E xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_002B5A15;  // 002B5972 jle 0x002B5A15
    goto loc_002B5980;  // 002B5978 jmp 0x002B5980
loc_002B5980:
    c.eax = R32(c.edi * 4 + 0x928368u);  // 002B5980 mov eax, [edi*4+0x928368]
    ua = c.eax;
    c.ecx = R32(c.ebx + 0x59Cu);  // 002B5989 mov ecx, [ebx+0x59C]
    if (ua == 0) goto loc_002B59A8;  // 002B598F jz 0x002B59A8
    if (c.ecx == 0) goto loc_002B59A8;  // 002B5993 jz 0x002B59A8
    Push(c, 0x1869Fu);  // 002B5995 push 0x1869F
    Push(c, c.ecx);  // 002B599A push ecx
    Push(c, c.eax);  // 002B599B push eax
    CallAt(c, 0x000441C0, 0x002B59A1);  // 002B599C call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B59A1 add esp, 0x0C
    if (c.eax == 0) goto loc_002B59B4;  // 002B59A6 jz 0x002B59B4
loc_002B59A8:
    c.eax = R32(0x929B14u);  // 002B59A8 mov eax, [0x00929B14]
    c.edi = c.edi + 1u;  // 002B59AD inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002B5980;  // 002B59B0 jl 0x002B5980
    goto loc_002B5A15;  // 002B59B2 jmp 0x002B5A15
loc_002B59B4:
    c.eax = R32(c.ebx + 0x5A8u);  // 002B59B4 mov eax, [ebx+0x5A8]
    W32(c.ebx + 0x5A0u, c.edi);  // 002B59BA mov [ebx+0x5A0], edi
    c.edx = R32(c.edi * 4 + 0x935338u);  // 002B59C0 mov edx, [edi*4+0x935338]
    if (c.edx == c.eax) goto loc_002B5A15;  // 002B59C9 jz 0x002B5A15
    if (c.edi == 0) goto loc_002B5A15;  // 002B59CD jz 0x002B5A15
    ua = c.ebp; ub = 0x4u;
    c.esi = 0x1u;  // 002B59D2 mov esi, 0x01
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5A15;  // 002B59D7 jle 0x002B5A15
    // 002B59D9 lea esp, [esp] (filler)
loc_002B59E0:
    c.eax = R32(0x95F4D8u);  // 002B59E0 mov eax, [0x0095F4D8]
    c.ecx = R32(c.eax + c.esi * 4);  // 002B59E5 mov ecx, [eax+esi*4]
    c.eax = R32(c.edi * 4 + 0x928368u);  // 002B59E8 mov eax, [edi*4+0x928368]
    ua = c.eax;
    c.ecx = R32(c.ecx + 0x59Cu);  // 002B59F1 mov ecx, [ecx+0x59C]
    if (ua == 0) goto loc_002B5A0C;  // 002B59F7 jz 0x002B5A0C
    if (c.ecx == 0) goto loc_002B5A0C;  // 002B59FB jz 0x002B5A0C
    Push(c, 0x1869Fu);  // 002B59FD push 0x1869F
    Push(c, c.ecx);  // 002B5A02 push ecx
    Push(c, c.eax);  // 002B5A03 push eax
    CallAt(c, 0x000441C0, 0x002B5A09);  // 002B5A04 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B5A09 add esp, 0x0C
loc_002B5A0C:
    c.eax = R32(c.esp + 0x10u);  // 002B5A0C mov eax, [esp+0x10]
    c.esi = c.esi + 1u;  // 002B5A10 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002B59E0;  // 002B5A13 jl 0x002B59E0
loc_002B5A15:
    if (c.edi == R32(0x929B14u)) {  // 002B5A1B jnz 0x002B5A48
        c.edx = R32(c.ebx + 0x59Cu);  // 002B5A1D mov edx, [ebx+0x59C]
        W32(c.edi * 4 + 0x928368u, c.edx);  // 002B5A23 mov [edi*4+0x928368], edx
        c.eax = R32(c.ebx + 0x5A8u);  // 002B5A2A mov eax, [ebx+0x5A8]
        W32(c.edi * 4 + 0x935338u, c.eax);  // 002B5A30 mov [edi*4+0x935338], eax
        c.eax = R32(0x929B14u);  // 002B5A37 mov eax, [0x00929B14]
        c.eax = c.eax + 1u;  // 002B5A3C inc eax
        W32(c.ebx + 0x5A0u, c.edi);  // 002B5A3D mov [ebx+0x5A0], edi
        W32(0x929B14u, c.eax);  // 002B5A43 mov [0x00929B14], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 002B5A48 mov eax, [esp+0x10]
    c.ecx = R32(0x95F4D4u);  // 002B5A4C mov ecx, [0x0095F4D4]
    c.eax = c.eax + 1u;  // 002B5A52 inc eax
    c.ebp = c.ebp + 0x4u;  // 002B5A53 add ebp, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 002B5A58 mov [esp+0x10], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5940;  // 002B5A5C jle 0x002B5940
    c.edi = Pop(c);  // 002B5A62 pop edi
    c.esi = Pop(c);  // 002B5A63 pop esi
    c.ebp = Pop(c);  // 002B5A64 pop ebp
    c.ebx = Pop(c);  // 002B5A65 pop ebx
loc_002B5A66:
    c.ecx = Pop(c);  // 002B5A66 pop ecx
    return Ret(c);  // 002B5A67 ret
}

// BG_SetupSharedAmmoCaps (002B5A70): the shared ammo caps set up (in: EBX)
void BG_SetupSharedAmmoCaps(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002B5A70 sub esp, 0x08
    c.ecx = R32(0x95F4D4u);  // 002B5A73 mov ecx, [0x0095F4D4]
    c.eax = 0x1u;  // 002B5A79 mov eax, 0x01
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 002B5A80 mov [esp+0x04], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002B5C38;  // 002B5A84 jl 0x002B5C38
    Push(c, c.ebx);  // 002B5A8A push ebx
    Push(c, c.ebp);  // 002B5A8B push ebp
    Push(c, c.esi);  // 002B5A8C push esi
    W32(c.esp + 0xCu, 0x4u);  // 002B5A8D mov dword ptr [esp+0x0C], 0x04
    Push(c, c.edi);  // 002B5A95 push edi
    goto loc_002B5AA0;  // 002B5A96 jmp 0x002B5AA0
loc_002B5AA0:
    c.eax = R32(0x95F4D8u);  // 002B5AA0 mov eax, [0x0095F4D8]
    c.ecx = R32(c.esp + 0x10u);  // 002B5AA5 mov ecx, [esp+0x10]
    c.edi = R32(c.ecx + c.eax * 1);  // 002B5AA9 mov edi, [ecx+eax*1]
    c.esi = R32(c.edi + 0x5ACu);  // 002B5AAC mov esi, [edi+0x5AC]
    W32(c.edi + 0x5B0u, 0xFFFFFFFFu);  // 002B5AB2 mov dword ptr [edi+0x5B0], 0xFFFFFFFF
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002B5C12;  // 002B5ABF jz 0x002B5C12
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002B5AE6;  // 002B5AC8 jz 0x002B5AE6
    // 002B5ACA lea ebx, [ebx] (filler)
loc_002B5AD0:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 002B5AD0 movsx edx, byte ptr [esi]
    Push(c, c.edx);  // 002B5AD3 push edx
    CallAt(c, 0x001EED48, 0x002B5AD9);  // 002B5AD4 call 0x001EED48
    c.esp = c.esp + 0x4u;  // 002B5AD9 add esp, 0x04
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 002B5ADC mov byte ptr [esi], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002B5ADE mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 002B5AE1 inc esi
    if ((c.eax & 0xFF) != 0) goto loc_002B5AD0;  // 002B5AE4 jnz 0x002B5AD0
loc_002B5AE6:
    c.eax = R32(0x929C1Cu);  // 002B5AE6 mov eax, [0x00929C1C]
    c.ebp = 0u;  // 002B5AEB xor ebp, ebp
    if (int32_t(c.eax) <= 0) goto loc_002B5BDF;  // 002B5AEF jle 0x002B5BDF
    goto loc_002B5B00;  // 002B5AF5 jmp 0x002B5B00
loc_002B5B00:
    c.eax = R32(c.ebp * 4 + 0x929990u);  // 002B5B00 mov eax, [ebp*4+0x929990]
    ua = c.eax;
    c.ecx = R32(c.edi + 0x5ACu);  // 002B5B09 mov ecx, [edi+0x5AC]
    if (ua == 0) goto loc_002B5B28;  // 002B5B0F jz 0x002B5B28
    if (c.ecx == 0) goto loc_002B5B28;  // 002B5B13 jz 0x002B5B28
    Push(c, 0x1869Fu);  // 002B5B15 push 0x1869F
    Push(c, c.ecx);  // 002B5B1A push ecx
    Push(c, c.eax);  // 002B5B1B push eax
    CallAt(c, 0x000441C0, 0x002B5B21);  // 002B5B1C call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B5B21 add esp, 0x0C
    if (c.eax == 0) goto loc_002B5B37;  // 002B5B26 jz 0x002B5B37
loc_002B5B28:
    c.eax = R32(0x929C1Cu);  // 002B5B28 mov eax, [0x00929C1C]
    c.ebp = c.ebp + 1u;  // 002B5B2D inc ebp
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002B5B00;  // 002B5B30 jl 0x002B5B00
    goto loc_002B5BDF;  // 002B5B32 jmp 0x002B5BDF
loc_002B5B37:
    c.ecx = R32(c.edi + 0x5B4u);  // 002B5B37 mov ecx, [edi+0x5B4]
    W32(c.edi + 0x5B0u, c.ebp);  // 002B5B3D mov [edi+0x5B0], ebp
    c.eax = R32(c.ebp * 4 + 0x934A68u);  // 002B5B43 mov eax, [ebp*4+0x934A68]
    if (c.eax == c.ecx) goto loc_002B5BDF;  // 002B5B4C jz 0x002B5BDF
    if (c.ebp == 0) goto loc_002B5BDF;  // 002B5B54 jz 0x002B5BDF
    ua = R32(c.esp + 0x10u); ub = 0x4u;
    c.ebx = 0x1u;  // 002B5B5F mov ebx, 0x01
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5BDF;  // 002B5B64 jle 0x002B5BDF
    goto loc_002B5B70;  // 002B5B66 jmp 0x002B5B70
loc_002B5B70:
    c.ecx = R32(0x95F4D8u);  // 002B5B70 mov ecx, [0x0095F4D8]
    c.eax = R32(c.ebp * 4 + 0x929990u);  // 002B5B76 mov eax, [ebp*4+0x929990]
    ua = c.eax;
    c.esi = R32(c.ecx + c.ebx * 4);  // 002B5B7F mov esi, [ecx+ebx*4]
    c.ecx = R32(c.esi + 0x5ACu);  // 002B5B82 mov ecx, [esi+0x5AC]
    if (ua == 0) goto loc_002B5BD6;  // 002B5B88 jz 0x002B5BD6
    if (c.ecx == 0) goto loc_002B5BD6;  // 002B5B8C jz 0x002B5BD6
    Push(c, 0x1869Fu);  // 002B5B8E push 0x1869F
    Push(c, c.ecx);  // 002B5B93 push ecx
    Push(c, c.eax);  // 002B5B94 push eax
    CallAt(c, 0x000441C0, 0x002B5B9A);  // 002B5B95 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B5B9A add esp, 0x0C
    if (c.eax != 0) goto loc_002B5BD6;  // 002B5B9F jnz 0x002B5BD6
    c.eax = R32(c.esi + 0x5B4u);  // 002B5BA1 mov eax, [esi+0x5B4]
    if (c.eax != R32(c.ebp * 4 + 0x934A68u)) goto loc_002B5BD6;  // 002B5BAE jnz 0x002B5BD6
    c.edx = R32(c.esi + 0x8u);  // 002B5BB0 mov edx, [esi+0x08]
    c.ecx = R32(c.edi + 0x8u);  // 002B5BB3 mov ecx, [edi+0x08]
    Push(c, c.eax);  // 002B5BB6 push eax
    c.eax = R32(c.edi + 0x5B4u);  // 002B5BB7 mov eax, [edi+0x5B4]
    Push(c, c.edx);  // 002B5BBD push edx
    c.edx = R32(c.edi + 0x5ACu);  // 002B5BBE mov edx, [edi+0x5AC]
    Push(c, c.eax);  // 002B5BC4 push eax
    Push(c, c.ecx);  // 002B5BC5 push ecx
    Push(c, c.edx);  // 002B5BC6 push edx
    Push(c, 0x835560u);  // 002B5BC7 push 0x835560
    Push(c, 0x1u);  // 002B5BCC push 0x01
    CallAt(c, 0x002938F0, 0x002B5BD3);  // 002B5BCE call 0x002938F0
    c.esp = c.esp + 0x1Cu;  // 002B5BD3 add esp, 0x1C
loc_002B5BD6:
    c.eax = R32(c.esp + 0x14u);  // 002B5BD6 mov eax, [esp+0x14]
    c.ebx = c.ebx + 1u;  // 002B5BDA inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002B5B70;  // 002B5BDD jl 0x002B5B70
loc_002B5BDF:
    if (c.ebp != R32(0x929C1Cu)) goto loc_002B5C12;  // 002B5BE5 jnz 0x002B5C12
    c.eax = R32(c.edi + 0x5ACu);  // 002B5BE7 mov eax, [edi+0x5AC]
    W32(c.ebp * 4 + 0x929990u, c.eax);  // 002B5BED mov [ebp*4+0x929990], eax
    c.eax = R32(0x929C1Cu);  // 002B5BF4 mov eax, [0x00929C1C]
    c.ecx = R32(c.edi + 0x5B4u);  // 002B5BF9 mov ecx, [edi+0x5B4]
    c.eax = c.eax + 1u;  // 002B5BFF inc eax
    W32(c.ebp * 4 + 0x934A68u, c.ecx);  // 002B5C00 mov [ebp*4+0x934A68], ecx
    W32(c.edi + 0x5B0u, c.ebp);  // 002B5C07 mov [edi+0x5B0], ebp
    W32(0x929C1Cu, c.eax);  // 002B5C0D mov [0x00929C1C], eax
loc_002B5C12:
    c.eax = R32(c.esp + 0x14u);  // 002B5C12 mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 002B5C16 mov edx, [esp+0x10]
    c.ecx = R32(0x95F4D4u);  // 002B5C1A mov ecx, [0x0095F4D4]
    c.eax = c.eax + 1u;  // 002B5C20 inc eax
    c.edx = c.edx + 0x4u;  // 002B5C21 add edx, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 002B5C26 mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.edx);  // 002B5C2A mov [esp+0x10], edx
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5AA0;  // 002B5C2E jle 0x002B5AA0
    c.edi = Pop(c);  // 002B5C34 pop edi
    c.esi = Pop(c);  // 002B5C35 pop esi
    c.ebp = Pop(c);  // 002B5C36 pop ebp
    c.ebx = Pop(c);  // 002B5C37 pop ebx
loc_002B5C38:
    c.esp = c.esp + 0x8u;  // 002B5C38 add esp, 0x08
    return Ret(c);  // 002B5C3B ret
}

// BG_SetupAmmoIndices (002B5C40): each weapon's ammo index set up
void BG_SetupAmmoIndices(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002B5C40 sub esp, 0x08
    c.ecx = R32(0x95F4D4u);  // 002B5C43 mov ecx, [0x0095F4D4]
    c.eax = 0x1u;  // 002B5C49 mov eax, 0x01
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 002B5C50 mov [esp+0x04], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002B5DE8;  // 002B5C54 jl 0x002B5DE8
    Push(c, c.ebx);  // 002B5C5A push ebx
    Push(c, c.ebp);  // 002B5C5B push ebp
    Push(c, c.esi);  // 002B5C5C push esi
    W32(c.esp + 0xCu, 0x4u);  // 002B5C5D mov dword ptr [esp+0x0C], 0x04
    Push(c, c.edi);  // 002B5C65 push edi
    goto loc_002B5C70;  // 002B5C66 jmp 0x002B5C70
loc_002B5C70:
    c.eax = R32(0x95F4D8u);  // 002B5C70 mov eax, [0x0095F4D8]
    c.ecx = R32(c.esp + 0x10u);  // 002B5C75 mov ecx, [esp+0x10]
    c.edi = R32(c.ecx + c.eax * 1);  // 002B5C79 mov edi, [ecx+eax*1]
    c.esi = R32(c.edi + 0x594u);  // 002B5C7C mov esi, [edi+0x594]
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002B5C9D;  // 002B5C85 jz 0x002B5C9D
loc_002B5C87:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.esi)))));  // 002B5C87 movsx edx, byte ptr [esi]
    Push(c, c.edx);  // 002B5C8A push edx
    CallAt(c, 0x001EED48, 0x002B5C90);  // 002B5C8B call 0x001EED48
    c.esp = c.esp + 0x4u;  // 002B5C90 add esp, 0x04
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 002B5C93 mov byte ptr [esi], al
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002B5C95 mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 002B5C98 inc esi
    if ((c.eax & 0xFF) != 0) goto loc_002B5C87;  // 002B5C9B jnz 0x002B5C87
loc_002B5C9D:
    c.eax = R32(0x92F5ECu);  // 002B5C9D mov eax, [0x0092F5EC]
    c.ebp = 0u;  // 002B5CA2 xor ebp, ebp
    if (int32_t(c.eax) <= 0) goto loc_002B5D8F;  // 002B5CA6 jle 0x002B5D8F
    // 002B5CAC lea esp, [esp] (filler)
loc_002B5CB0:
    c.eax = R32(c.ebp * 4 + 0x935128u);  // 002B5CB0 mov eax, [ebp*4+0x935128]
    ua = c.eax;
    c.ecx = R32(c.edi + 0x594u);  // 002B5CB9 mov ecx, [edi+0x594]
    if (ua == 0) goto loc_002B5CD8;  // 002B5CBF jz 0x002B5CD8
    if (c.ecx == 0) goto loc_002B5CD8;  // 002B5CC3 jz 0x002B5CD8
    Push(c, 0x1869Fu);  // 002B5CC5 push 0x1869F
    Push(c, c.ecx);  // 002B5CCA push ecx
    Push(c, c.eax);  // 002B5CCB push eax
    CallAt(c, 0x000441C0, 0x002B5CD1);  // 002B5CCC call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B5CD1 add esp, 0x0C
    if (c.eax == 0) goto loc_002B5CE7;  // 002B5CD6 jz 0x002B5CE7
loc_002B5CD8:
    c.eax = R32(0x92F5ECu);  // 002B5CD8 mov eax, [0x0092F5EC]
    c.ebp = c.ebp + 1u;  // 002B5CDD inc ebp
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002B5CB0;  // 002B5CE0 jl 0x002B5CB0
    goto loc_002B5D8F;  // 002B5CE2 jmp 0x002B5D8F
loc_002B5CE7:
    c.ecx = R32(c.edi + 0x5A4u);  // 002B5CE7 mov ecx, [edi+0x5A4]
    W32(c.edi + 0x598u, c.ebp);  // 002B5CED mov [edi+0x598], ebp
    c.eax = R32(c.ebp * 4 + 0x929818u);  // 002B5CF3 mov eax, [ebp*4+0x929818]
    if (c.eax == c.ecx) goto loc_002B5D8F;  // 002B5CFC jz 0x002B5D8F
    if (c.ebp == 0) goto loc_002B5D8F;  // 002B5D04 jz 0x002B5D8F
    ua = R32(c.esp + 0x10u); ub = 0x4u;
    c.ebx = 0x1u;  // 002B5D0F mov ebx, 0x01
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5D8F;  // 002B5D14 jle 0x002B5D8F
    goto loc_002B5D20;  // 002B5D16 jmp 0x002B5D20
loc_002B5D20:
    c.ecx = R32(0x95F4D8u);  // 002B5D20 mov ecx, [0x0095F4D8]
    c.eax = R32(c.ebp * 4 + 0x935128u);  // 002B5D26 mov eax, [ebp*4+0x935128]
    ua = c.eax;
    c.esi = R32(c.ecx + c.ebx * 4);  // 002B5D2F mov esi, [ecx+ebx*4]
    c.ecx = R32(c.esi + 0x594u);  // 002B5D32 mov ecx, [esi+0x594]
    if (ua == 0) goto loc_002B5D86;  // 002B5D38 jz 0x002B5D86
    if (c.ecx == 0) goto loc_002B5D86;  // 002B5D3C jz 0x002B5D86
    Push(c, 0x1869Fu);  // 002B5D3E push 0x1869F
    Push(c, c.ecx);  // 002B5D43 push ecx
    Push(c, c.eax);  // 002B5D44 push eax
    CallAt(c, 0x000441C0, 0x002B5D4A);  // 002B5D45 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B5D4A add esp, 0x0C
    if (c.eax != 0) goto loc_002B5D86;  // 002B5D4F jnz 0x002B5D86
    c.eax = R32(c.esi + 0x5A4u);  // 002B5D51 mov eax, [esi+0x5A4]
    if (c.eax != R32(c.ebp * 4 + 0x929818u)) goto loc_002B5D86;  // 002B5D5E jnz 0x002B5D86
    c.edx = R32(c.esi + 0x8u);  // 002B5D60 mov edx, [esi+0x08]
    c.ecx = R32(c.edi + 0x8u);  // 002B5D63 mov ecx, [edi+0x08]
    Push(c, c.eax);  // 002B5D66 push eax
    c.eax = R32(c.edi + 0x5A4u);  // 002B5D67 mov eax, [edi+0x5A4]
    Push(c, c.edx);  // 002B5D6D push edx
    c.edx = R32(c.edi + 0x594u);  // 002B5D6E mov edx, [edi+0x594]
    Push(c, c.eax);  // 002B5D74 push eax
    Push(c, c.ecx);  // 002B5D75 push ecx
    Push(c, c.edx);  // 002B5D76 push edx
    Push(c, 0x8355C8u);  // 002B5D77 push 0x8355C8
    Push(c, 0x1u);  // 002B5D7C push 0x01
    CallAt(c, 0x002938F0, 0x002B5D83);  // 002B5D7E call 0x002938F0
    c.esp = c.esp + 0x1Cu;  // 002B5D83 add esp, 0x1C
loc_002B5D86:
    c.eax = R32(c.esp + 0x14u);  // 002B5D86 mov eax, [esp+0x14]
    c.ebx = c.ebx + 1u;  // 002B5D8A inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_002B5D20;  // 002B5D8D jl 0x002B5D20
loc_002B5D8F:
    if (c.ebp == R32(0x92F5ECu)) {  // 002B5D95 jnz 0x002B5DC2
        c.eax = R32(c.edi + 0x594u);  // 002B5D97 mov eax, [edi+0x594]
        W32(c.ebp * 4 + 0x935128u, c.eax);  // 002B5D9D mov [ebp*4+0x935128], eax
        c.eax = R32(0x92F5ECu);  // 002B5DA4 mov eax, [0x0092F5EC]
        c.ecx = R32(c.edi + 0x5A4u);  // 002B5DA9 mov ecx, [edi+0x5A4]
        c.eax = c.eax + 1u;  // 002B5DAF inc eax
        W32(c.ebp * 4 + 0x929818u, c.ecx);  // 002B5DB0 mov [ebp*4+0x929818], ecx
        W32(c.edi + 0x598u, c.ebp);  // 002B5DB7 mov [edi+0x598], ebp
        W32(0x92F5ECu, c.eax);  // 002B5DBD mov [0x0092F5EC], eax
    }
    c.eax = R32(c.esp + 0x14u);  // 002B5DC2 mov eax, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 002B5DC6 mov edx, [esp+0x10]
    c.ecx = R32(0x95F4D4u);  // 002B5DCA mov ecx, [0x0095F4D4]
    c.eax = c.eax + 1u;  // 002B5DD0 inc eax
    c.edx = c.edx + 0x4u;  // 002B5DD1 add edx, 0x04
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x14u, c.eax);  // 002B5DD6 mov [esp+0x14], eax
    W32(c.esp + 0x10u, c.edx);  // 002B5DDA mov [esp+0x10], edx
    if (int32_t(ua) <= int32_t(ub)) goto loc_002B5C70;  // 002B5DDE jle 0x002B5C70
    c.edi = Pop(c);  // 002B5DE4 pop edi
    c.esi = Pop(c);  // 002B5DE5 pop esi
    c.ebp = Pop(c);  // 002B5DE6 pop ebp
    c.ebx = Pop(c);  // 002B5DE7 pop ebx
loc_002B5DE8:
    c.esp = c.esp + 0x8u;  // 002B5DE8 add esp, 0x08
    return Ret(c);  // 002B5DEB ret
}

// PM_LandEventForSurface (002B5FC0)
// the event of a hard landing on the ground's surface (0x5d plus the surface type)
void PM_LandEventForSurface(X86Context& c) {
    c.eax = R32(0x95FFE4u);  // 002B5FC0 mov eax, [0x0095FFE4]
    if ((((c.eax >> 8) & 0xFF) & 0x20u) != 0) {  // 002B5FC8 jz 0x002B5FD2
        c.eax = 0u;  // 002B5FCA xor eax, eax
        c.eax = 0x5Du;  // 002B5FCC mov eax, 0x5D
        return Ret(c);  // 002B5FD1 ret
    }
    c.eax = uint32_t(int32_t(c.eax) >> 20u);  // 002B5FD2 sar eax, 0x14
    c.eax = c.eax & 0x1Fu;  // 002B5FD5 and eax, 0x1F
    c.eax = c.eax + 0x5Du;  // 002B5FD8 add eax, 0x5D
    return Ret(c);  // 002B5FDB ret
}

// PM_RunStepEventForSurface (002B5FE0)
// the run step event of the ground's surface (its type plus 1), 0 with no surface
void PM_RunStepEventForSurface(X86Context& c) {
    c.eax = R32(0x95FFE4u);  // 002B5FE0 mov eax, [0x0095FFE4]
    if ((((c.eax >> 8) & 0xFF) & 0x20u) == 0) {  // 002B5FE8 jnz 0x002B5FF2
        c.eax = uint32_t(int32_t(c.eax) >> 20u);  // 002B5FEA sar eax, 0x14
        c.eax = c.eax & 0x1Fu;  // 002B5FED and eax, 0x1F
        if (c.eax != 0) goto loc_002B5FF5;  // 002B5FF0 jnz 0x002B5FF5
    }
    c.eax = 0u;  // 002B5FF2 xor eax, eax
    return Ret(c);  // 002B5FF4 ret
loc_002B5FF5:
    c.eax = c.eax + 1u;  // 002B5FF5 inc eax
    return Ret(c);  // 002B5FF6 ret
}

// PM_WalkStepEventForSurface (002B6000)
// the walk step event of the ground's surface (its type plus 0x18), 0 with no surface
void PM_WalkStepEventForSurface(X86Context& c) {
    c.eax = R32(0x95FFE4u);  // 002B6000 mov eax, [0x0095FFE4]
    if ((((c.eax >> 8) & 0xFF) & 0x20u) == 0) {  // 002B6008 jnz 0x002B6012
        c.eax = uint32_t(int32_t(c.eax) >> 20u);  // 002B600A sar eax, 0x14
        c.eax = c.eax & 0x1Fu;  // 002B600D and eax, 0x1F
        if (c.eax != 0) goto loc_002B6015;  // 002B6010 jnz 0x002B6015
    }
    c.eax = 0u;  // 002B6012 xor eax, eax
    return Ret(c);  // 002B6014 ret
loc_002B6015:
    c.eax = c.eax + 0x18u;  // 002B6015 add eax, 0x18
    return Ret(c);  // 002B6018 ret
}

// PM_FootstepEventForSurface (002B6020)
// a footstep's event on the ground's surface by the move flags: prone (bit 1) +0x2f, 0x10000 +0x46, crouched (0x80)
// +0x18, standing +1 unless ps +0x4c is not 0x0083eafc (then +0x18); 0 with no surface
void PM_FootstepEventForSurface(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95FFE4u);  // 002B6020 mov eax, [0x0095FFE4]
    if ((((c.eax >> 8) & 0xFF) & 0x20u) == 0) {  // 002B6028 jnz 0x002B6034
        c.eax = uint32_t(int32_t(c.eax) >> 20u);  // 002B602A sar eax, 0x14
        c.eax = c.eax & 0x1Fu;  // 002B602D and eax, 0x1F
        ua = c.eax;
        c.ecx = c.eax;  // 002B6030 mov ecx, eax
        if (ua != 0) goto loc_002B6037;  // 002B6032 jnz 0x002B6037
    }
    c.eax = 0u;  // 002B6034 xor eax, eax
    return Ret(c);  // 002B6036 ret
loc_002B6037:
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 002B603A jz 0x002B6040
        c.eax = c.ecx + 0x2Fu;  // 002B603C lea eax, [ecx+0x2F]
        return Ret(c);  // 002B603F ret
    }
    if ((c.edx & 0x10000u) != 0) {  // 002B6046 jz 0x002B604C
        c.eax = c.ecx + 0x46u;  // 002B6048 lea eax, [ecx+0x46]
        return Ret(c);  // 002B604B ret
    }
    if (int8_t((c.edx & 0xFF)) >= 0) {  // 002B604E js 0x002B606C
        c.eax = R32(0x92EFF4u);  // 002B6050 mov eax, [0x0092EFF4]
        c.edx = R32(c.eax);  // 002B6055 mov edx, [eax]
        LoadSS(c, 0, R32(c.edx + 0x4Cu));  // 002B6057 movss xmm0, dword ptr [edx+0x4C]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002B6063 lahf
        ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
        c.eax = c.ecx + 0x1u;  // 002B6067 lea eax, [ecx+0x01]
        if (!EvenParity(ua & ub)) goto loc_002B606F;  // 002B606A jnp 0x002B606F
    }
    c.eax = c.ecx + 0x18u;  // 002B606C lea eax, [ecx+0x18]
loc_002B606F:
    return Ret(c);  // 002B606F ret
}

// PM_WalkCmdScale (002B60A0)
// the walk's move scale of a command (Q3 PM_CmdScale for walking): the larger of the forward move (backward ones
// scaled by ps +0x448) and the side move (scaled by ps +0x444), both on the x87; 0 for none; else the speed (ps +0x50)
// times it over the move's length times 0x0083ed88, scaled by the stance speed: ps +0x430 crouched (flag 0x80), with
// ps +0x4c set or in a class 3 weapon's ADS drop, else +0x438 aiming (0x10000) or +0x434; by 0x0083ec9c or 0x0083ecd0
// for pm_type 2 and 3, else by the view height stance (+0x43c standing, +0x440 crouched, lerped while the view
// height changes) and by 1 - pm +0x121 * 0x0083ed74 * 0x0083eb24; and by 0x0083ec44 with the command's 0x400 button
void PM_WalkCmdScale(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.edx = R32(c.esp + 0x4u);  // 002B60A0 mov edx, [esp+0x04]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x14u)));  // 002B60A4 mov al, byte ptr [edx+0x14]
    c.esp = c.esp - 0x8u;  // 002B60A7 sub esp, 0x08
    if (int8_t((c.eax & 0xFF)) < 0) {  // 002B60AC jnl 0x002B60C9
        c.ecx = R32(0x92EFF4u);  // 002B60AE mov ecx, [0x0092EFF4]
        c.ecx = R32(c.ecx);  // 002B60B4 mov ecx, [ecx]
        c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002B60B6 movsx eax, al
        W32(c.esp + 0x4u, c.eax);  // 002B60B9 mov [esp+0x04], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002B60BD fild [esp+0x04]
        { uint32_t ea = (uint32_t)(c.ecx + 0x448u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B60C1 fmul [ecx+0x448]
        goto loc_002B60D4;  // 002B60C7 jmp 0x002B60D4
    }
    c.ecx = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 002B60C9 movsx ecx, al
    W32(c.esp + 0x4u, c.ecx);  // 002B60CC mov [esp+0x04], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002B60D0 fild [esp+0x04]
loc_002B60D4:
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx + 0x15u)))));  // 002B60D4 movsx ecx, byte ptr [edx+0x15]
    c.eax = R32(0x92EFF4u);  // 002B60D8 mov eax, [0x0092EFF4]
    W32(c.esp + 0x4u, c.ecx);  // 002B60DD mov [esp+0x04], ecx
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002B60E1 fabs
    FstpF(c, c.esp);  // 002B60E3 fstp [esp]
    Push(c, c.esi);  // 002B60E6 push esi
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002B60E7 fild [esp+0x08]
    c.esi = R32(c.eax);  // 002B60EB mov esi, [eax]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002B60ED movss xmm0, dword ptr [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esi + 0x444u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B60F3 fmul [esi+0x444]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002B60F9 fabs
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002B60FB fst [esp+0x08]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002B60FF fld [esp+0x04]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002B6103 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002B6105 fstp st0
    if (!(da > db)) {  // 002B6107 jnbe 0x002B610F
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 002B6109 movss xmm0, dword ptr [esp+0x08]
    }
    c.xmm[4] = X86Xmm{};  // 002B610F xorps xmm4, xmm4
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));  // 002B6115 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002B6119 movss [esp+0x08], xmm0
    if (!EvenParity(ua & ub)) {  // 002B611F jp 0x002B6129
        c.xmm[0] = c.xmm[4];  // 002B6121 movaps xmm0, xmm4
        c.esi = Pop(c);  // 002B6124 pop esi
        c.esp = c.esp + 0x8u;  // 002B6125 add esp, 0x08
        return Ret(c);  // 002B6128 ret
    }
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx + 0x14u)))));  // 002B6129 movsx ecx, byte ptr [edx+0x14]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx + 0x15u)))));  // 002B612D movsx eax, byte ptr [edx+0x15]
    W32(c.esp + 0x4u, c.ecx);  // 002B6131 mov [esp+0x04], ecx
    c.ecx = c.eax;  // 002B6135 mov ecx, eax
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(c.eax));  // 002B6137 imul ecx, eax
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002B613A fild [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esi + 0x50u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002B613E fild [esi+0x50]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B6141 fmul [esp+0x08]
    W32(c.esp + 0x8u, c.ecx);  // 002B6145 mov [esp+0x08], ecx
    c.ecx = R32(c.esi + 0x2Cu);  // 002B6149 mov ecx, [esi+0x2C]
    ua = (c.ecx & 0xFF);
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002B614E fild [esp+0x08]
    Push(c, c.edi);  // 002B6152 push edi
    { double v = ST(c, 2); x87_push(c, v); }  // 002B6153 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002B6155 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002B6157 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002B6159 fsqrt
    { ST(c, 2) = ST(c, 0); x87_pop(c); }  // 002B615B fstp st2
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002B615D fxch st1
    { uint32_t ea = (uint32_t)(0x83ED88u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B615F fmul [0x0083ED88]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Div(d, s)); x87_pop(c); }  // 002B6165 fdivp st1, st0
    FstpF(c, c.esp + 0x8u);  // 002B6167 fstp [esp+0x08]
    if (int8_t(ua) < 0) goto loc_002B61B8;  // 002B616B js 0x002B61B8
    LoadSS(c, 0, R32(c.esi + 0x4Cu));  // 002B616D movss xmm0, dword ptr [esi+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));  // 002B6175 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B61B8;  // 002B6179 jp 0x002B61B8
    if (R32(c.esi + 0x84u) == 0xDu) {  // 002B6182 jnz 0x002B619C
        c.edi = R32(0x95F4D8u);  // 002B6184 mov edi, [0x0095F4D8]
        c.eax = R32(c.esi + 0x80u);  // 002B618A mov eax, [esi+0x80]
        c.eax = R32(c.edi + c.eax * 4);  // 002B6190 mov eax, [edi+eax*4]
        if (R32(c.eax + 0x98u) == 0x3u) goto loc_002B61B8;  // 002B619A jz 0x002B61B8
    }
    if ((c.ecx & 0x10000u) != 0) {  // 002B61A2 jz 0x002B61AE
        LoadSS(c, 2, R32(c.esi + 0x438u));  // 002B61A4 movss xmm2, dword ptr [esi+0x438]
        goto loc_002B61C0;  // 002B61AC jmp 0x002B61C0
    }
    LoadSS(c, 2, R32(c.esi + 0x434u));  // 002B61AE movss xmm2, dword ptr [esi+0x434]
    goto loc_002B61C0;  // 002B61B6 jmp 0x002B61C0
loc_002B61B8:
    LoadSS(c, 2, R32(c.esi + 0x430u));  // 002B61B8 movss xmm2, dword ptr [esi+0x430]
loc_002B61C0:
    c.eax = R32(c.esi + 0x24u);  // 002B61C0 mov eax, [esi+0x24]
    ua = c.eax; ub = 0x2u;
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x8u));  // 002B61C6 mulss xmm2, [esp+0x08]
    if (ua == ub) {  // 002B61CC jnz 0x002B61DB
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EC9Cu));  // 002B61CE mulss xmm2, [0x0083EC9C]
        goto loc_002B62CC;  // 002B61D6 jmp 0x002B62CC
    }
    if (c.eax == 0x3u) {  // 002B61DE jnz 0x002B61ED
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83ECD0u));  // 002B61E0 mulss xmm2, [0x0083ECD0]
        goto loc_002B62CC;  // 002B61E8 jmp 0x002B62CC
    }
    Push(c, c.ebx);  // 002B61ED push ebx
    Push(c, c.ebp);  // 002B61EE push ebp
    c.eax = c.esi;  // 002B61EF mov eax, esi
    CallAt(c, 0x002AD6D0, 0x002B61F6);  // 002B61F1 call 0x002AD6D0
    c.edi = R32(c.esi + 0x420u);  // 002B61F6 mov edi, [esi+0x420]
    c.ebx = R32(c.esi + 0x424u);  // 002B61FC mov ebx, [esi+0x424]
    c.ebp = c.eax;  // 002B6202 mov ebp, eax
    c.ecx = c.edi;  // 002B6204 mov ecx, edi
    c.eax = c.ebx;  // 002B6206 mov eax, ebx
    CallAt(c, 0x002B5ED0, 0x002B620D);  // 002B6208 call 0x002B5ED0
    LoadSS(c, 3, R32(0x83EB20u));  // 002B620D movss xmm3, dword ptr [0x0083EB20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));  // 002B6218 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B6246;  // 002B621C jnp 0x002B6246
    LoadSS(c, 4, R32(c.esi + 0x43Cu));  // 002B621E movss xmm4, dword ptr [esi+0x43C]
    c.xmm[1] = c.xmm[3];  // 002B6226 movaps xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002B6229 subss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x440u));  // 002B622D mulss xmm1, [esi+0x440]
loc_002B6235:
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002B6235 mulss xmm4, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002B6239 addss xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002B623D mulss xmm1, xmm2
    c.xmm[2] = c.xmm[1];  // 002B6241 movaps xmm2, xmm1
    goto loc_002B6294;  // 002B6244 jmp 0x002B6294
loc_002B6246:
    c.ecx = c.ebx;  // 002B6246 mov ecx, ebx
    c.eax = c.edi;  // 002B6248 mov eax, edi
    CallAt(c, 0x002B5ED0, 0x002B624F);  // 002B624A call 0x002B5ED0
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));  // 002B6252 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002B6256 jnp 0x002B6271
        LoadSS(c, 4, R32(c.esi + 0x440u));  // 002B6258 movss xmm4, dword ptr [esi+0x440]
        c.xmm[1] = c.xmm[3];  // 002B6260 movaps xmm1, xmm3
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002B6263 subss xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esi + 0x43Cu));  // 002B6267 mulss xmm1, [esi+0x43C]
        goto loc_002B6235;  // 002B626F jmp 0x002B6235
    }
    if (c.ebp == 0x1u) {  // 002B6274 jnz 0x002B6280
        LoadSS(c, 0, R32(c.esi + 0x43Cu));  // 002B6276 movss xmm0, dword ptr [esi+0x43C]
        goto loc_002B628D;  // 002B627E jmp 0x002B628D
    }
    if (c.ebp != 0x2u) goto loc_002B6294;  // 002B6283 jnz 0x002B6294
    LoadSS(c, 0, R32(c.esi + 0x440u));  // 002B6285 movss xmm0, dword ptr [esi+0x440]
loc_002B628D:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002B628D mulss xmm0, xmm2
    c.xmm[2] = c.xmm[0];  // 002B6291 movaps xmm2, xmm0
loc_002B6294:
    c.ecx = R32(0x92EFF4u);  // 002B6294 mov ecx, [0x0092EFF4]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x121u)));  // 002B629A mov al, byte ptr [ecx+0x121]
    ua = (c.eax & 0xFF);
    c.ebp = Pop(c);  // 002B62A2 pop ebp
    c.ebx = Pop(c);  // 002B62A3 pop ebx
    if (ua != 0) {  // 002B62A4 jz 0x002B62C8
        c.edx = (c.eax & 0xFF);  // 002B62A6 movzx edx, al
        c.xmm[0].f[0] = float(int32_t(c.edx));  // 002B62A9 cvtsi2ss xmm0, edx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED74u));  // 002B62AD mulss xmm0, [0x0083ED74]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 002B62B5 mulss xmm0, [0x0083EB24]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 002B62BD subss xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002B62C1 mulss xmm3, xmm2
        c.xmm[2] = c.xmm[3];  // 002B62C5 movaps xmm2, xmm3
    }
    c.edx = R32(c.esp + 0x14u);  // 002B62C8 mov edx, [esp+0x14]
loc_002B62CC:
    ua = uint32_t(R8(c.edx + 0x5u)); ub = 0x4u;
    c.edi = Pop(c);  // 002B62D0 pop edi
    if ((ua & ub) != 0) {  // 002B62D1 jz 0x002B62DB
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EC44u));  // 002B62D3 mulss xmm2, [0x0083EC44]
    }
    c.xmm[0] = c.xmm[2];  // 002B62DB movaps xmm0, xmm2
    c.esi = Pop(c);  // 002B62DE pop esi
    c.esp = c.esp + 0x8u;  // 002B62DF add esp, 0x08
    return Ret(c);  // 002B62E2 ret
}

// PM_CheckAimDownSight (002E27D0)
// the aim down the sights button (pm +0x8 0x10) for a standing, crouched or prone player (ps +0x24 below 4): sets
// ps +0x2c 0x20 in a scripted view; with an ADS def (+0x6dc) outside a raise, drop or throw, on the ground or
// prone: a type 3 (bipod) def sets up: a mounted one (ps +0x47c 7) takes the view's yaw (+0x450), 0x20, 2 with ps
// +0x480, clears 1; on a ladder or with the prone feet fitting (BG_CheckProneFeet, 30 and 60 units) 1 and 0x20 (the
// yaw kept from before 0x21); else 0x8000 and event 0x8f (prone) or 0x8e unless the button was held (pm +0x9 2);
// another def aims (0x20, 0x400) on a ladder unless pm +0x34 0x10 with a move, or when not on a ladder; else 0x20
// cleared
void PM_CheckAimDownSight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002E27D0 push ebp
    c.ebp = c.esp;  // 002E27D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E27D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x8u;  // 002E27D6 sub esp, 0x08
    c.ecx = R32(0x92EFF4u);  // 002E27D9 mov ecx, [0x0092EFF4]
    c.eax = R32(c.ecx);  // 002E27DF mov eax, [ecx]
    Push(c, c.ebx);  // 002E27E1 push ebx
    Push(c, c.esi);  // 002E27E2 push esi
    c.esi = R32(c.eax + 0x24u);  // 002E27E3 mov esi, [eax+0x24]
    ua = c.esi; ub = 0x4u;
    SetLow8(c.ebx, 0x10u);  // 002E27E9 mov bl, 0x10
    if (int32_t(ua) >= int32_t(ub)) goto loc_002E2A21;  // 002E27EB jnl 0x002E2A21
    if ((uint32_t(R8(c.ecx + 0x8u)) & (c.ebx & 0xFF)) != 0) {  // 002E27F4 jz 0x002E2806
        if ((R32(c.eax + 0xC0u) & 0x106000u) != 0) goto loc_002E2A17;  // 002E2800 jnz 0x002E2A17
    }
    if (int32_t(c.esi) >= int32_t(0x4u)) goto loc_002E2A21;  // 002E2809 jnl 0x002E2A21
    if ((uint32_t(R8(c.ecx + 0x8u)) & (c.ebx & 0xFF)) == 0) goto loc_002E2A21;  // 002E2812 jz 0x002E2A21
    c.edx = R32(0x960020u);  // 002E2818 mov edx, [0x00960020]
    if (R32(c.edx + 0x6DCu) == 0x0u) goto loc_002E2A21;  // 002E2825 jz 0x002E2A21
    c.edx = R32(c.eax + 0x84u);  // 002E282B mov edx, [eax+0x84]
    if (c.edx == 0x2u) goto loc_002E2A21;  // 002E2834 jz 0x002E2A21
    if (c.edx == 0x1u) goto loc_002E2A21;  // 002E283D jz 0x002E2A21
    if (c.edx == 0xAu) goto loc_002E2A21;  // 002E2846 jz 0x002E2A21
    if (c.edx == 0xBu) goto loc_002E2A21;  // 002E284F jz 0x002E2A21
    c.edx = R32(0x95FFB0u);  // 002E2855 mov edx, [0x0095FFB0]
    if (c.edx == 0) {  // 002E285D jnz 0x002E2868
        if (c.esi != 0x1u) goto loc_002E2A21;  // 002E2862 jnz 0x002E2A21
    }
    c.esi = R32(0x95F4D8u);  // 002E2868 mov esi, [0x0095F4D8]
    c.edx = R32(c.eax + 0x80u);  // 002E286E mov edx, [eax+0x80]
    c.edx = R32(c.esi + c.edx * 4);  // 002E2874 mov edx, [esi+edx*4]
    if (R32(c.edx + 0x98u) != 0x3u) goto loc_002E29EB;  // 002E287E jnz 0x002E29EB
    c.edx = R32(c.eax + 0x2Cu);  // 002E2884 mov edx, [eax+0x2C]
    c.ebx = 0x20u;  // 002E2887 mov ebx, 0x20
    if (((c.ebx & 0xFF) & (c.edx & 0xFF)) != 0) goto loc_002E2A25;  // 002E288E jnz 0x002E2A25
    if (R32(c.eax + 0x47Cu) == 0x7u) {  // 002E289B jnz 0x002E28E1
        c.edx = R32(c.eax + 0xA0u);  // 002E289D mov edx, [eax+0xA0]
        W32(c.eax + 0x450u, c.edx);  // 002E28A3 mov [eax+0x450], edx
        c.eax = R32(c.ecx);  // 002E28A9 mov eax, [ecx]
        W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | c.ebx);  // 002E28AB or [eax+0x2C], ebx
        c.eax = R32(c.ecx);  // 002E28AE mov eax, [ecx]
        c.edx = R32(c.eax + 0x480u);  // 002E28B0 mov edx, [eax+0x480]
        ua = c.edx;
        c.edx = R32(c.eax + 0x2Cu);  // 002E28B8 mov edx, [eax+0x2C]
        if (ua != 0) {  // 002E28BB jz 0x002E28CF
            c.edx = c.edx | 0x2u;  // 002E28BD or edx, 0x02
            W32(c.eax + 0x2Cu, c.edx);  // 002E28C0 mov [eax+0x2C], edx
            c.ecx = R32(c.ecx);  // 002E28C3 mov ecx, [ecx]
            W32(c.ecx + 0x2Cu, R32(c.ecx + 0x2Cu) & 0xFFFFFFFEu);  // 002E28C5 and dword ptr [ecx+0x2C], 0xFFFFFFFE
            c.esi = Pop(c);  // 002E28C9 pop esi
            c.ebx = Pop(c);  // 002E28CA pop ebx
            c.esp = c.ebp;  // 002E28CB mov esp, ebp
            c.ebp = Pop(c);  // 002E28CD pop ebp
            return Ret(c);  // 002E28CE ret
        }
        c.edx = c.edx & 0xFFFFFFFDu;  // 002E28CF and edx, 0xFFFFFFFD
        W32(c.eax + 0x2Cu, c.edx);  // 002E28D2 mov [eax+0x2C], edx
        c.ecx = R32(c.ecx);  // 002E28D5 mov ecx, [ecx]
        W32(c.ecx + 0x2Cu, R32(c.ecx + 0x2Cu) & 0xFFFFFFFEu);  // 002E28D7 and dword ptr [ecx+0x2C], 0xFFFFFFFE
        c.esi = Pop(c);  // 002E28DB pop esi
        c.ebx = Pop(c);  // 002E28DC pop ebx
        c.esp = c.ebp;  // 002E28DD mov esp, ebp
        c.ebp = Pop(c);  // 002E28DF pop ebp
        return Ret(c);  // 002E28E0 ret
    }
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_002E29C6;  // 002E28E4 jnz 0x002E29C6
    c.edx = R32(c.eax + 0x60u);  // 002E28EA mov edx, [eax+0x60]
    if (c.edx != 0) {  // 002E28EF jz 0x002E293F
        c.ecx = R32(c.ecx + 0x138u);  // 002E28F1 mov ecx, [ecx+0x138]
        Push(c, 0x42700000u);  // 002E28F7 push 0x42700000
        Push(c, c.ecx);  // 002E28FC push ecx
        W32(c.esp + 0x14u, c.edx);  // 002E28FD mov [esp+0x14], edx
        c.edx = c.eax + 0x4E0u;  // 002E2901 lea edx, [eax+0x4E0]
        Push(c, c.edx);  // 002E2907 push edx
        c.ecx = c.eax + 0x4DCu;  // 002E2908 lea ecx, [eax+0x4DC]
        Push(c, c.ecx);  // 002E290E push ecx
        c.ecx = R32(c.eax + 0xA0u);  // 002E290F mov ecx, [eax+0xA0]
        c.edx = c.eax + 0x4D8u;  // 002E2915 lea edx, [eax+0x4D8]
        Push(c, c.edx);  // 002E291B push edx
        c.edx = R32(c.eax + 0x7Cu);  // 002E291C mov edx, [eax+0x7C]
        Push(c, c.ecx);  // 002E291F push ecx
        Push(c, 0x41F00000u);  // 002E2920 push 0x41F00000
        Push(c, c.eax);  // 002E2925 push eax
        Push(c, c.edx);  // 002E2926 push edx
        c.eax = 0u;  // 002E2927 xor eax, eax
        CallAt(c, 0x002DC6F0, 0x002E292E);  // 002E2929 call 0x002DC6F0
        c.ecx = R32(0x92EFF4u);  // 002E292E mov ecx, [0x0092EFF4]
        c.esp = c.esp + 0x24u;  // 002E2934 add esp, 0x24
        if (c.eax != 0) goto loc_002E29C6;  // 002E2939 jnz 0x002E29C6
    }
    c.eax = R32(c.ecx);  // 002E293F mov eax, [ecx]
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x1u) != 0) goto loc_002E2A25;  // 002E2945 jnz 0x002E2A25
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x8000u);  // 002E294B or dword ptr [eax+0x2C], 0x8000
    if ((uint32_t(R8(c.ecx + 0x9u)) & 0x2u) != 0) goto loc_002E2A25;  // 002E2956 jnz 0x002E2A25
    c.ecx = R32(c.ecx);  // 002E295C mov ecx, [ecx]
    ua = uint32_t(R8(c.ecx + 0x2Cu)); ub = 0x2u;
    c.eax = R32(c.ecx + 0xC4u);  // 002E2962 mov eax, [ecx+0xC4]
    if ((ua & ub) != 0) {  // 002E2968 jz 0x002E2998
        c.eax = c.eax & 0x3u;  // 002E296A and eax, 0x03
        W32(c.ecx + c.eax * 4 + 0xC8u, 0x8Fu);  // 002E296D mov dword ptr [ecx+eax*4+0xC8], 0x8F
        c.edx = R32(c.ecx + 0xC4u);  // 002E2978 mov edx, [ecx+0xC4]
        c.edx = c.edx & 0x3u;  // 002E297E and edx, 0x03
        W32(c.ecx + c.edx * 4 + 0xD8u, 0x0u);  // 002E2981 mov dword ptr [ecx+edx*4+0xD8], 0x00
        W32(c.ecx + 0xC4u, R32(c.ecx + 0xC4u) + 1u);  // 002E298C inc [ecx+0xC4]
        c.esi = Pop(c);  // 002E2992 pop esi
        c.ebx = Pop(c);  // 002E2993 pop ebx
        c.esp = c.ebp;  // 002E2994 mov esp, ebp
        c.ebp = Pop(c);  // 002E2996 pop ebp
        return Ret(c);  // 002E2997 ret
    }
    c.eax = c.eax & 0x3u;  // 002E2998 and eax, 0x03
    W32(c.ecx + c.eax * 4 + 0xC8u, 0x8Eu);  // 002E299B mov dword ptr [ecx+eax*4+0xC8], 0x8E
    c.edx = R32(c.ecx + 0xC4u);  // 002E29A6 mov edx, [ecx+0xC4]
    c.edx = c.edx & 0x3u;  // 002E29AC and edx, 0x03
    W32(c.ecx + c.edx * 4 + 0xD8u, 0x0u);  // 002E29AF mov dword ptr [ecx+edx*4+0xD8], 0x00
    W32(c.ecx + 0xC4u, R32(c.ecx + 0xC4u) + 1u);  // 002E29BA inc [ecx+0xC4]
    c.esi = Pop(c);  // 002E29C0 pop esi
    c.ebx = Pop(c);  // 002E29C1 pop ebx
    c.esp = c.ebp;  // 002E29C2 mov esp, ebp
    c.ebp = Pop(c);  // 002E29C4 pop ebp
    return Ret(c);  // 002E29C5 ret
loc_002E29C6:
    c.eax = R32(c.ecx);  // 002E29C6 mov eax, [ecx]
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x21u) == 0) {  // 002E29CC jnz 0x002E29DA
        c.edx = R32(c.eax + 0xA0u);  // 002E29CE mov edx, [eax+0xA0]
        W32(c.eax + 0x450u, c.edx);  // 002E29D4 mov [eax+0x450], edx
    }
    c.eax = R32(c.ecx);  // 002E29DA mov eax, [ecx]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x1u);  // 002E29DC or dword ptr [eax+0x2C], 0x01
    c.ecx = R32(c.ecx);  // 002E29E0 mov ecx, [ecx]
    W32(c.ecx + 0x2Cu, R32(c.ecx + 0x2Cu) | c.ebx);  // 002E29E2 or [ecx+0x2C], ebx
    c.esi = Pop(c);  // 002E29E5 pop esi
    c.ebx = Pop(c);  // 002E29E6 pop ebx
    c.esp = c.ebp;  // 002E29E7 mov esp, ebp
    c.ebp = Pop(c);  // 002E29E9 pop ebp
    return Ret(c);  // 002E29EA ret
loc_002E29EB:
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x1u) == 0) goto loc_002E2A17;  // 002E29EF jz 0x002E2A17
    if ((uint32_t(R8(c.ecx + 0x34u)) & (c.ebx & 0xFF)) != 0) {  // 002E29F4 jz 0x002E2A04
        SetLow8(c.edx, uint32_t(R8(c.ecx + 0x18u)));  // 002E29F6 mov dl, byte ptr [ecx+0x18]
        if ((c.edx & 0xFF) != 0) goto loc_002E2A25;  // 002E29FB jnz 0x002E2A25
        SetLow8(c.edx, uint32_t(R8(c.ecx + 0x19u)));  // 002E29FD mov dl, byte ptr [ecx+0x19]
        if ((c.edx & 0xFF) != 0) goto loc_002E2A25;  // 002E2A02 jnz 0x002E2A25
    }
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x20u);  // 002E2A04 or dword ptr [eax+0x2C], 0x20
    c.ecx = R32(c.ecx);  // 002E2A08 mov ecx, [ecx]
    W32(c.ecx + 0x2Cu, R32(c.ecx + 0x2Cu) | 0x400u);  // 002E2A0A or dword ptr [ecx+0x2C], 0x400
    c.esi = Pop(c);  // 002E2A11 pop esi
    c.ebx = Pop(c);  // 002E2A12 pop ebx
    c.esp = c.ebp;  // 002E2A13 mov esp, ebp
    c.ebp = Pop(c);  // 002E2A15 pop ebp
    return Ret(c);  // 002E2A16 ret
loc_002E2A17:
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x20u);  // 002E2A17 or dword ptr [eax+0x2C], 0x20
    c.esi = Pop(c);  // 002E2A1B pop esi
    c.ebx = Pop(c);  // 002E2A1C pop ebx
    c.esp = c.ebp;  // 002E2A1D mov esp, ebp
    c.ebp = Pop(c);  // 002E2A1F pop ebp
    return Ret(c);  // 002E2A20 ret
loc_002E2A21:
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFDFu);  // 002E2A21 and dword ptr [eax+0x2C], 0xFFFFFFDF
loc_002E2A25:
    c.esi = Pop(c);  // 002E2A25 pop esi
    c.ebx = Pop(c);  // 002E2A26 pop ebx
    c.esp = c.ebp;  // 002E2A27 mov esp, ebp
    c.ebp = Pop(c);  // 002E2A29 pop ebp
    return Ret(c);  // 002E2A2A ret
}

// PM_ProneUndoBlockedMove (002E2A30)
// prone: the feet checked at the new origin (BG_CheckProneFeet 0x002dc6f0, 30 units, 60 degrees); where they do not
// fit the origin and velocity are put back from saved_origin and saved_velocity; the check's answer, 1 when not prone
void PM_ProneUndoBlockedMove(X86Context& c) {
    c.ecx = R32(0x92EFF4u);  // 002E2A30 mov ecx, [0x0092EFF4]
    Push(c, c.ebx);  // 002E2A36 push ebx
    Push(c, c.edi);  // 002E2A37 push edi
    c.edi = c.eax;  // 002E2A38 mov edi, eax
    c.eax = R32(c.ecx);  // 002E2A3A mov eax, [ecx]
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x1u) != 0) {  // 002E2A40 jz 0x002E2AB8
        c.ecx = R32(c.ecx + 0x138u);  // 002E2A42 mov ecx, [ecx+0x138]
        Push(c, 0x42700000u);  // 002E2A48 push 0x42700000
        Push(c, c.ecx);  // 002E2A4D push ecx
        c.edx = c.eax + 0x4E0u;  // 002E2A4E lea edx, [eax+0x4E0]
        Push(c, c.edx);  // 002E2A54 push edx
        c.ecx = c.eax + 0x4DCu;  // 002E2A55 lea ecx, [eax+0x4DC]
        Push(c, c.ecx);  // 002E2A5B push ecx
        c.ecx = R32(c.eax + 0x450u);  // 002E2A5C mov ecx, [eax+0x450]
        c.edx = c.eax + 0x4D8u;  // 002E2A62 lea edx, [eax+0x4D8]
        Push(c, c.edx);  // 002E2A68 push edx
        c.edx = R32(c.eax + 0x7Cu);  // 002E2A69 mov edx, [eax+0x7C]
        Push(c, c.ecx);  // 002E2A6C push ecx
        Push(c, 0x41F00000u);  // 002E2A6D push 0x41F00000
        Push(c, c.eax);  // 002E2A72 push eax
        Push(c, c.edx);  // 002E2A73 push edx
        c.eax = 0u;  // 002E2A74 xor eax, eax
        CallAt(c, 0x002DC6F0, 0x002E2A7B);  // 002E2A76 call 0x002DC6F0
        c.esp = c.esp + 0x24u;  // 002E2A7B add esp, 0x24
        if (c.eax != 0) goto loc_002E2ABD;  // 002E2A80 jnz 0x002E2ABD
        c.ebx = R32(c.edi);  // 002E2A82 mov ebx, [edi]
        c.ecx = R32(0x92EFF4u);  // 002E2A84 mov ecx, [0x0092EFF4]
        c.edx = R32(c.ecx);  // 002E2A8A mov edx, [ecx]
        W32(c.edx, c.ebx);  // 002E2A8C mov [edx], ebx
        c.ebx = R32(c.edi + 0x4u);  // 002E2A8E mov ebx, [edi+0x04]
        c.edx = R32(c.ecx);  // 002E2A91 mov edx, [ecx]
        W32(c.edx + 0x4u, c.ebx);  // 002E2A93 mov [edx+0x04], ebx
        c.edx = R32(c.ecx);  // 002E2A96 mov edx, [ecx]
        c.edi = R32(c.edi + 0x8u);  // 002E2A98 mov edi, [edi+0x08]
        W32(c.edx + 0x8u, c.edi);  // 002E2A9B mov [edx+0x08], edi
        c.edx = R32(c.ecx);  // 002E2A9E mov edx, [ecx]
        c.edi = R32(c.esi);  // 002E2AA0 mov edi, [esi]
        W32(c.edx + 0x10u, c.edi);  // 002E2AA2 mov [edx+0x10], edi
        c.edx = R32(c.ecx);  // 002E2AA5 mov edx, [ecx]
        c.edi = R32(c.esi + 0x4u);  // 002E2AA7 mov edi, [esi+0x04]
        W32(c.edx + 0x14u, c.edi);  // 002E2AAA mov [edx+0x14], edi
        c.ecx = R32(c.ecx);  // 002E2AAD mov ecx, [ecx]
        c.edx = R32(c.esi + 0x8u);  // 002E2AAF mov edx, [esi+0x08]
        W32(c.ecx + 0x18u, c.edx);  // 002E2AB2 mov [ecx+0x18], edx
        c.edi = Pop(c);  // 002E2AB5 pop edi
        c.ebx = Pop(c);  // 002E2AB6 pop ebx
        return Ret(c);  // 002E2AB7 ret
    }
    c.eax = 0x1u;  // 002E2AB8 mov eax, 0x01
loc_002E2ABD:
    c.edi = Pop(c);  // 002E2ABD pop edi
    c.ebx = Pop(c);  // 002E2ABE pop ebx
    return Ret(c);  // 002E2ABF ret
}

// PM_UpdateViewAngles (002E5530)
// PM_UpdateViewAngles(eax ps; cmd, old cmd, trace). Unless the player is dead or further (pm_type >= 4: then only
// the lean): the pitch is the command's plus delta_angles[0] (+0x54) as shorts, kept within 16000 (on a turret or in
// a vehicle, eFlags 0x100000: 12000, 6000 with +0x4e8 == 2) by moving the delta; the view angles (+0x9c) from the
// shorts. On a turret each angle with an arc of 1 or more (pm +0x70) is kept within it of the arc's centre (pm +0x64)
// by the delta; on a ladder (pm_flags 0x10, +0x60 zero) the yaw within the ladder arc of the ladder's facing
// (vectoyaw of +0x64, + 180). Then, off a turret and vehicle (eFlags 0x106000) and when prone (pm_flags 1, or 0x20
// with a weapon of class 3): a debug line along the view, then the prone yaw (+0x450) turned toward the view when the
// view is near the arc's end or the stick is held, each step checked with PM_CheckProneTurn and BG_CheckProneValid;
// the view yaw brought back toward it while the body cannot turn; the view yaw kept within the prone arc of it; if
// anything moved, pm_flags 0x8000 and 98% of a reversal back; and the pitch kept within 45 of the prone pitch
// (+0x458). Last the sticky aim and, but for pm_types 2 and 3, the lean. Every change of the view moves the matching
// delta angle by the same amount in shorts.
void PM_UpdateViewAngles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002E5530 push ebp
    c.ebp = c.esp;  // 002E5531 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E5533 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 002E5536 sub esp, 0x34
    Push(c, c.ebx);  // 002E5539 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002E553A mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 002E553D push esi
    Push(c, c.edi);  // 002E553E push edi
    c.edi = c.eax;  // 002E553F mov edi, eax
    if (int32_t(R32(c.edi + 0x24u)) >= int32_t(0x4u)) {  // 002E5545 jl 0x002E555C
        c.eax = R32(c.ebp + 0x10u);  // 002E5547 mov eax, [ebp+0x10]
        Push(c, c.eax);  // 002E554A push eax
        c.eax = c.ebx;  // 002E554B mov eax, ebx
        CallAt(c, 0x002DC3B0, 0x002E5552);  // 002E554D call 0x002DC3B0
        c.esp = c.esp + 0x4u;  // 002E5552 add esp, 0x04
        c.edi = Pop(c);  // 002E5555 pop edi
        c.esi = Pop(c);  // 002E5556 pop esi
        c.ebx = Pop(c);  // 002E5557 pop ebx
        c.esp = c.ebp;  // 002E5558 mov esp, ebp
        c.ebp = Pop(c);  // 002E555A pop ebp
        return Ret(c);  // 002E555B ret
    }
    SetLow16(c.ecx, uint32_t(R16(c.ebx + 0x8u)));  // 002E555C mov cx, word ptr [ebx+0x08]
    c.edx = R32(c.edi + 0xC0u);  // 002E5560 mov edx, [edi+0xC0]
    SetLow16(c.ecx, (c.ecx & 0xFFFF) + uint32_t(R16(c.edi + 0x54u)));  // 002E5566 add cx, word ptr [edi+0x54]
    LoadSS(c, 0, R32(c.edi + 0xA0u));  // 002E556A movss xmm0, dword ptr [edi+0xA0]
    c.esi = 0x100000u;  // 002E5572 mov esi, 0x100000
    ua = c.esi; ub = c.edx;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002E5579 movss [esp+0x20], xmm0
    c.eax = 0x3E80u;  // 002E557F mov eax, 0x3E80
    if ((ua & ub) == 0) goto loc_002E5599;  // 002E5584 jz 0x002E5599
    ua = R32(c.edi + 0x4E8u); ub = 0x2u;
    c.eax = 0x2EE0u;  // 002E558D mov eax, 0x2EE0
    if (ua != ub) goto loc_002E5599;  // 002E5592 jnz 0x002E5599
    c.eax = 0x1770u;  // 002E5594 mov eax, 0x1770
loc_002E5599:
    c.edx = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 002E5599 movsx edx, cx
    if (int32_t(c.edx) > int32_t(c.eax)) {  // 002E559E jle 0x002E55A9
        c.edx = R32(c.ebx + 0x8u);  // 002E55A0 mov edx, [ebx+0x08]
        c.ecx = c.eax;  // 002E55A3 mov ecx, eax
        c.ecx = c.ecx - c.edx;  // 002E55A5 sub ecx, edx
        goto loc_002E55BD;  // 002E55A7 jmp 0x002E55BD
    }
    c.ebx = c.eax;  // 002E55A9 mov ebx, eax
    c.ebx = 0u - c.ebx;  // 002E55AB neg ebx
    if (int32_t(c.edx) >= int32_t(c.ebx)) goto loc_002E55C2;  // 002E55AF jnl 0x002E55C2
    c.edx = R32(c.ebp + 0x8u);  // 002E55B1 mov edx, [ebp+0x08]
    c.ecx = R32(c.edx + 0x8u);  // 002E55B4 mov ecx, [edx+0x08]
    c.ecx = c.ecx + c.eax;  // 002E55B7 add ecx, eax
    c.ecx = 0u - c.ecx;  // 002E55B9 neg ecx
    c.eax = 0u - c.eax;  // 002E55BB neg eax
loc_002E55BD:
    W32(c.edi + 0x54u, c.ecx);  // 002E55BD mov [edi+0x54], ecx
    c.ecx = c.eax;  // 002E55C0 mov ecx, eax
loc_002E55C2:
    LoadSS(c, 5, R32(0x83EBD4u));  // 002E55C2 movss xmm5, dword ptr [0x0083EBD4]
    c.edx = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));  // 002E55CA movsx edx, cx
    c.ecx = R32(c.ebp + 0x8u);  // 002E55CD mov ecx, [ebp+0x08]
    c.ebx = c.edi + 0x9Cu;  // 002E55D0 lea ebx, [edi+0x9C]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002E55D6 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002E55DA mulss xmm0, xmm5
    W32(c.ebx, c.xmm[0].u[0]);  // 002E55DE movss [ebx], xmm0
    SetLow16(c.eax, uint32_t(R16(c.ecx + 0xCu)));  // 002E55E2 mov ax, word ptr [ecx+0x0C]
    SetLow16(c.eax, (c.eax & 0xFFFF) + uint32_t(R16(c.edi + 0x58u)));  // 002E55E6 add ax, word ptr [edi+0x58]
    c.eax = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002E55EA movsx eax, ax
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002E55ED cvtsi2ss xmm0, eax
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x5Cu)));  // 002E55F1 mov ax, word ptr [edi+0x5C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002E55F5 mulss xmm0, xmm5
    W32(c.edi + 0xA0u, c.xmm[0].u[0]);  // 002E55F9 movss [edi+0xA0], xmm0
    SetLow16(c.eax, (c.eax & 0xFFFF) + uint32_t(R16(c.ecx + 0x10u)));  // 002E5601 add ax, word ptr [ecx+0x10]
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002E5605 movsx ecx, ax
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002E5608 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002E560C mulss xmm0, xmm5
    W32(c.edi + 0xA4u, c.xmm[0].u[0]);  // 002E5610 movss [edi+0xA4], xmm0
    ua = R32(c.edi + 0xC0u); ub = c.esi;
    LoadSS(c, 0, R32(c.edi + 0xA0u));  // 002E561E movss xmm0, dword ptr [edi+0xA0]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002E5626 movss [esp+0x24], xmm0
    if ((ua & ub) == 0) goto loc_002E57BF;  // 002E562C jz 0x002E57BF
    c.ecx = R32(0x92EFF4u);  // 002E5632 mov ecx, [0x0092EFF4]
    if (c.ecx == 0) goto loc_002E58E6;  // 002E563A jz 0x002E58E6
    LoadSS(c, 0, R32(c.ecx + 0x70u));  // 002E5640 movss xmm0, dword ptr [ecx+0x70]
    c.xmm[3] = X86Xmm{};  // 002E5645 xorps xmm3, xmm3
    c.edx = c.ecx + 0x70u;  // 002E5648 lea edx, [ecx+0x70]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002E564E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E5674;  // 002E5652 jp 0x002E5674
    LoadSS(c, 0, R32(c.ecx + 0x74u));  // 002E5654 movss xmm0, dword ptr [ecx+0x74]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002E565C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E5674;  // 002E5660 jp 0x002E5674
    LoadSS(c, 0, R32(c.ecx + 0x78u));  // 002E5662 movss xmm0, dword ptr [ecx+0x78]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002E566A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E58E9;  // 002E566E jnp 0x002E58E9
loc_002E5674:
    c.eax = c.edx;  // 002E5674 mov eax, edx
    c.ecx = c.ebx;  // 002E5676 mov ecx, ebx
    c.edx = 0x3u;  // 002E5678 mov edx, 0x03
    // 002E567D lea ecx, [ecx] (filler)
loc_002E5680:
    c.esi = R32(c.eax);  // 002E5680 mov esi, [eax]
    W32(c.esp + 0x14u, c.esi);  // 002E5682 mov [esp+0x14], esi
    x87_push(c, double(F(c.esp + 0x14u)));  // 002E5686 fld [esp+0x14]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002E568A fabs
    FstpF(c, c.esp + 0x10u);  // 002E568C fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002E5690 fld [esp+0x10]
    x87_push(c, double(F(0x83EB20u)));  // 002E5694 fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002E569A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002E569C fstp st0
    if (da > db) goto loc_002E57AD;  // 002E569E jnbe 0x002E57AD
    LoadSS(c, 0, R32(c.eax - 0xCu));  // 002E56A4 movss xmm0, dword ptr [eax-0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);  // 002E56A9 subss xmm0, [ecx]
    LoadSS(c, 4, R32(0x83EBD8u));  // 002E56AD movss xmm4, dword ptr [0x0083EBD8]
    LoadSS(c, 1, R32(0x83EBCCu));  // 002E56B5 movss xmm1, dword ptr [0x0083EBCC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002E56BD mulss xmm0, xmm4
    c.esi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002E56C1 cvttss2si esi, xmm0
    c.esi = c.esi & 0xFFFFu;  // 002E56C5 and esi, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 002E56CB cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002E56CF mulss xmm0, xmm5
    fa = c.xmm[0].f[0]; fb = F(0x83EB60u);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002E56DA movss [esp+0x18], xmm0
    if (fa > fb) {  // 002E56E0 jbe 0x002E56EC
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E56E2 subss xmm0, xmm1
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002E56E6 movss [esp+0x18], xmm0
    }
    c.esi = R32(c.eax);  // 002E56EC mov esi, [eax]
    W32(c.esp + 0xCu, c.esi);  // 002E56EE mov [esp+0x0C], esi
    x87_push(c, double(F(c.esp + 0xCu)));  // 002E56F2 fld [esp+0x0C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002E56F6 fabs
    FstpF(c, c.esp + 0x10u);  // 002E56F8 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002E56FC fld [esp+0x10]
    FstpF(c, c.esp + 0x1Cu);  // 002E5700 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002E5704 fld [esp+0x18]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002E5708 fabs
    FstpF(c, c.esp + 0x10u);  // 002E570A fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002E570E fld [esp+0x10]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002E5712 fld [esp+0x1C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002E5716 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002E5718 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002E571A fstp st0
    if (!(da > db)) goto loc_002E57AD;  // 002E571C jbe 0x002E57AD
    if (c.xmm[0].f[0] > F(c.eax)) {  // 002E5725 jbe 0x002E5730
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 002E5727 subss xmm0, [eax]
        c.xmm[2] = c.xmm[0];  // 002E572B movaps xmm2, xmm0
        goto loc_002E5738;  // 002E572E jmp 0x002E5738
    }
    LoadSS(c, 2, R32(c.eax));  // 002E5730 movss xmm2, dword ptr [eax]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002E5734 addss xmm2, xmm0
loc_002E5738:
    c.ebx = R32(c.ecx - 0x48u);  // 002E5738 mov ebx, [ecx-0x48]
    c.xmm[0] = c.xmm[2];  // 002E573B movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002E573E mulss xmm0, xmm4
    c.esi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002E5742 cvttss2si esi, xmm0
    c.esi = c.esi & 0xFFFFu;  // 002E5746 and esi, 0xFFFF
    c.ebx = c.ebx + c.esi;  // 002E574C add ebx, esi
    fa = c.xmm[2].f[0]; fb = c.xmm[3].f[0];
    W32(c.ecx - 0x48u, c.ebx);  // 002E5751 mov [ecx-0x48], ebx
    if (!(fa > fb)) goto loc_002E577F;  // 002E5754 jbe 0x002E577F
    LoadSS(c, 0, R32(c.eax - 0xCu));  // 002E5756 movss xmm0, dword ptr [eax-0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax);  // 002E575B subss xmm0, [eax]
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_002E576F;  // 002E5762 jbe 0x002E576F
loc_002E5764:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E5764 addss xmm0, xmm1
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_002E5764;  // 002E576B jnbe 0x002E5764
    goto loc_002E57A9;  // 002E576D jmp 0x002E57A9
loc_002E576F:
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_002E57A9;  // 002E5772 jb 0x002E57A9
loc_002E5774:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E5774 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_002E5774;  // 002E577B jnb 0x002E5774
    goto loc_002E57A9;  // 002E577D jmp 0x002E57A9
loc_002E577F:
    LoadSS(c, 0, R32(c.eax));  // 002E577F movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax - 0xCu));  // 002E5783 addss xmm0, [eax-0x0C]
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_002E579B;  // 002E578B jbe 0x002E579B
    // 002E578D lea ecx, [ecx] (filler)
loc_002E5790:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E5790 addss xmm0, xmm1
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_002E5790;  // 002E5797 jnbe 0x002E5790
    goto loc_002E57A9;  // 002E5799 jmp 0x002E57A9
loc_002E579B:
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_002E57A9;  // 002E579E jb 0x002E57A9
loc_002E57A0:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E57A0 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_002E57A0;  // 002E57A7 jnb 0x002E57A0
loc_002E57A9:
    W32(c.ecx, c.xmm[0].u[0]);  // 002E57A9 movss [ecx], xmm0
loc_002E57AD:
    c.eax = c.eax + 0x4u;  // 002E57AD add eax, 0x04
    c.ecx = c.ecx + 0x4u;  // 002E57B0 add ecx, 0x04
    c.edx = c.edx - 1u;  // 002E57B3 dec edx
    if (c.edx != 0) goto loc_002E5680;  // 002E57B4 jnz 0x002E5680
    goto loc_002E58E9;  // 002E57BA jmp 0x002E58E9
loc_002E57BF:
    if ((uint32_t(R8(c.edi + 0x2Cu)) & 0x10u) == 0) goto loc_002E58E6;  // 002E57C3 jz 0x002E58E6
    c.eax = R32(c.edi + 0x60u);  // 002E57C9 mov eax, [edi+0x60]
    if (c.eax != 0) goto loc_002E58E6;  // 002E57CE jnz 0x002E58E6
    c.esi = R32(0x9352A4u);  // 002E57D4 mov esi, [0x009352A4]
    if (c.esi == 0) goto loc_002E58E6;  // 002E57DC jz 0x002E58E6
    c.ecx = c.edi + 0x64u;  // 002E57E2 lea ecx, [edi+0x64]
    CallAt(c, 0x002A1830, 0x002E57EA);  // 002E57E5 call 0x002A1830
    LoadSS(c, 5, R32(0x83EB60u));  // 002E57EA movss xmm5, dword ptr [0x0083EB60]
    LoadSS(c, 4, R32(0x83EBD8u));  // 002E57F2 movss xmm4, dword ptr [0x0083EBD8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002E57FA addss xmm0, xmm5
    c.xmm[1] = c.xmm[0];  // 002E57FE movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0xA0u);  // 002E5801 subss xmm1, [edi+0xA0]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002E5809 mulss xmm1, xmm4
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002E580D cvttss2si edx, xmm1
    LoadSS(c, 1, R32(0x83EBCCu));  // 002E5811 movss xmm1, dword ptr [0x0083EBCC]
    c.edx = c.edx & 0xFFFFu;  // 002E5819 and edx, 0xFFFF
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 002E581F cvtsi2ss xmm2, edx
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBD4u));  // 002E5823 mulss xmm2, [0x0083EBD4]
    if (c.xmm[2].f[0] > c.xmm[5].f[0]) {  // 002E582E jbe 0x002E5834
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002E5830 subss xmm2, xmm1
    }
    c.xmm[3].f[0] = float(int32_t(c.esi));  // 002E5834 cvtsi2ss xmm3, esi
    if (!(c.xmm[2].f[0] > c.xmm[3].f[0])) {  // 002E583B jnbe 0x002E584C
        c.esi = 0u - c.esi;  // 002E583D neg esi
        c.xmm[6].f[0] = float(int32_t(c.esi));  // 002E583F cvtsi2ss xmm6, esi
        if (!(c.xmm[6].f[0] > c.xmm[2].f[0])) goto loc_002E58E1;  // 002E5846 jbe 0x002E58E1
    }
    if (c.xmm[2].f[0] > c.xmm[3].f[0]) {  // 002E584F jbe 0x002E5857
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 002E5851 subss xmm2, xmm3
        goto loc_002E585E;  // 002E5855 jmp 0x002E585E
    }
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002E5857 addss xmm3, xmm2
    c.xmm[2] = c.xmm[3];  // 002E585B movaps xmm2, xmm3
loc_002E585E:
    c.ecx = R32(c.edi + 0x58u);  // 002E585E mov ecx, [edi+0x58]
    c.xmm[3] = c.xmm[2];  // 002E5861 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002E5864 mulss xmm3, xmm4
    c.eax = uint32_t(sse_cvtt(c.xmm[3].f[0]));  // 002E5868 cvttss2si eax, xmm3
    c.xmm[3] = X86Xmm{};  // 002E586C xorps xmm3, xmm3
    c.eax = c.eax & 0xFFFFu;  // 002E586F and eax, 0xFFFF
    c.ecx = c.ecx + c.eax;  // 002E5874 add ecx, eax
    W32(c.edi + 0x58u, c.ecx);  // 002E5876 mov [edi+0x58], ecx
    fa = c.xmm[2].f[0]; fb = c.xmm[3].f[0];
    c.xmm[2].f[0] = float(int32_t(R32(0x9352A4u)));  // 002E587C cvtsi2ss xmm2, [0x009352A4]
    if (!(fa > fb)) goto loc_002E58B6;  // 002E5884 jbe 0x002E58B6
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002E5886 subss xmm0, xmm2
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_002E589B;  // 002E588D jbe 0x002E589B
loc_002E5890:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E5890 addss xmm0, xmm1
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_002E5890;  // 002E5897 jnbe 0x002E5890
    goto loc_002E58A9;  // 002E5899 jmp 0x002E58A9
loc_002E589B:
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_002E58A9;  // 002E589E jb 0x002E58A9
loc_002E58A0:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E58A0 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_002E58A0;  // 002E58A7 jnb 0x002E58A0
loc_002E58A9:
    c.xmm[3] = X86Xmm{};  // 002E58A9 xorps xmm3, xmm3
    W32(c.edi + 0xA0u, c.xmm[0].u[0]);  // 002E58AC movss [edi+0xA0], xmm0
    goto loc_002E58F9;  // 002E58B4 jmp 0x002E58F9
loc_002E58B6:
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002E58B6 addss xmm2, xmm0
    if (!(c.xmm[3].f[0] > c.xmm[2].f[0])) goto loc_002E58CB;  // 002E58BD jbe 0x002E58CB
loc_002E58C0:
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002E58C0 addss xmm2, xmm1
    if (c.xmm[3].f[0] > c.xmm[2].f[0]) goto loc_002E58C0;  // 002E58C7 jnbe 0x002E58C0
    goto loc_002E58D9;  // 002E58C9 jmp 0x002E58D9
loc_002E58CB:
    if (!(c.xmm[2].f[0] >= c.xmm[1].f[0])) goto loc_002E58D9;  // 002E58CE jb 0x002E58D9
loc_002E58D0:
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002E58D0 subss xmm2, xmm1
    if (c.xmm[2].f[0] >= c.xmm[1].f[0]) goto loc_002E58D0;  // 002E58D7 jnb 0x002E58D0
loc_002E58D9:
    W32(c.edi + 0xA0u, c.xmm[2].u[0]);  // 002E58D9 movss [edi+0xA0], xmm2
loc_002E58E1:
    c.xmm[3] = X86Xmm{};  // 002E58E1 xorps xmm3, xmm3
    goto loc_002E58F9;  // 002E58E4 jmp 0x002E58F9
loc_002E58E6:
    c.xmm[3] = X86Xmm{};  // 002E58E6 xorps xmm3, xmm3
loc_002E58E9:
    LoadSS(c, 1, R32(0x83EBCCu));  // 002E58E9 movss xmm1, dword ptr [0x0083EBCC]
    LoadSS(c, 5, R32(0x83EB60u));  // 002E58F1 movss xmm5, dword ptr [0x0083EB60]
loc_002E58F9:
    if ((R32(c.edi + 0xC0u) & 0x106000u) != 0) goto loc_002E6221;  // 002E5903 jnz 0x002E6221
    c.eax = R32(c.edi + 0x2Cu);  // 002E5909 mov eax, [edi+0x2C]
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 002E590E jnz 0x002E5934
        if (((c.eax & 0xFF) & 0x20u) == 0) goto loc_002E6221;  // 002E5912 jz 0x002E6221
        c.ecx = R32(c.edi + 0x80u);  // 002E5918 mov ecx, [edi+0x80]
        c.edx = R32(0x95F4D8u);  // 002E591E mov edx, [0x0095F4D8]
        c.eax = R32(c.edx + c.ecx * 4);  // 002E5924 mov eax, [edx+ecx*4]
        if (R32(c.eax + 0x98u) != 0x3u) goto loc_002E6221;  // 002E592E jnz 0x002E6221
    }
    c.eax = R32(0x950BCCu);  // 002E5934 mov eax, [0x00950BCC]
    if (c.eax != 0) {  // 002E593B jz 0x002E5A39
        LoadSS(c, 0, R32(c.edi));  // 002E5941 movss xmm0, dword ptr [edi]
        LoadSS(c, 1, R32(c.edi + 0x8u));  // 002E5945 movss xmm1, dword ptr [edi+0x08]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002E594A movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(c.edi + 0x4u));  // 002E5950 movss xmm0, dword ptr [edi+0x04]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002E5955 movss [esp+0x2C], xmm0
        c.xmm[0].f[0] = float(int32_t(R32(c.edi + 0x420u)));  // 002E595B cvtsi2ss xmm0, [edi+0x420]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E5963 addss xmm0, xmm1
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002E5967 movss [esp+0x30], xmm0
        LoadSS(c, 0, R32(c.edi + 0xA0u));  // 002E596D movss xmm0, dword ptr [edi+0xA0]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 002E5975 mulss xmm0, [0x0083EDD8]
        Push(c, c.ecx);  // 002E597D push ecx
        c.ecx = c.esp + 0x1Cu;  // 002E597E lea ecx, [esp+0x1C]
        c.eax = c.esp + 0x18u;  // 002E5982 lea eax, [esp+0x18]
        W32(c.esp, c.xmm[0].u[0]);  // 002E5986 movss [esp], xmm0
        CallAt(c, 0x000110F0, 0x002E5990);  // 002E598B call 0x000110F0
        LoadSS(c, 0, R32(c.edi + 0x9Cu));  // 002E5990 movss xmm0, dword ptr [edi+0x9C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDD8u));  // 002E5998 mulss xmm0, [0x0083EDD8]
        c.ecx = c.esp + 0x20u;  // 002E59A0 lea ecx, [esp+0x20]
        c.eax = c.esp + 0x14u;  // 002E59A4 lea eax, [esp+0x14]
        W32(c.esp, c.xmm[0].u[0]);  // 002E59A8 movss [esp], xmm0
        CallAt(c, 0x000110F0, 0x002E59B2);  // 002E59AD call 0x000110F0
        LoadSS(c, 2, R32(c.esp + 0x20u));  // 002E59B2 movss xmm2, dword ptr [esp+0x20]
        LoadSS(c, 3, R32(0x83EB00u));  // 002E59B8 movss xmm3, dword ptr [0x0083EB00]
        c.xmm[1] = X86Xmm{};  // 002E59C0 xorps xmm1, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x14u);  // 002E59C3 subss xmm1, [esp+0x14]
        Push(c, 0x0u);  // 002E59C9 push 0x00
        Push(c, 0x1u);  // 002E59CB push 0x01
        Push(c, 0x1u);  // 002E59CD push 0x01
        c.xmm[0] = c.xmm[2];  // 002E59CF movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 002E59D2 mulss xmm0, [esp+0x28]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x24u));  // 002E59D8 mulss xmm2, [esp+0x24]
        Push(c, 0x1u);  // 002E59DE push 0x01
        c.ecx = c.esp + 0x3Cu;  // 002E59E0 lea ecx, [esp+0x3C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002E59E4 mulss xmm0, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 002E59E8 addss xmm0, [esp+0x3C]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002E59EE mulss xmm2, xmm3
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x40u));  // 002E59F2 addss xmm2, [esp+0x40]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002E59F8 mulss xmm1, xmm3
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x44u));  // 002E59FC addss xmm1, [esp+0x44]
        Push(c, 0x82EB9Cu);  // 002E5A02 push 0x82EB9C
        Push(c, c.ecx);  // 002E5A07 push ecx
        c.eax = c.esp + 0x50u;  // 002E5A08 lea eax, [esp+0x50]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002E5A0C movss [esp+0x50], xmm0
        W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 002E5A12 movss [esp+0x54], xmm2
        W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 002E5A18 movss [esp+0x58], xmm1
        CallAt(c, 0x002B2F20, 0x002E5A23);  // 002E5A1E call 0x002B2F20
        LoadSS(c, 1, R32(0x83EBCCu));  // 002E5A23 movss xmm1, dword ptr [0x0083EBCC]
        LoadSS(c, 5, R32(0x83EB60u));  // 002E5A2B movss xmm5, dword ptr [0x0083EB60]
        c.xmm[3] = X86Xmm{};  // 002E5A33 xorps xmm3, xmm3
        c.esp = c.esp + 0x1Cu;  // 002E5A36 add esp, 0x1C
    }
    LoadSS(c, 0, R32(c.edi + 0x450u));  // 002E5A39 movss xmm0, dword ptr [edi+0x450]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xA0u);  // 002E5A41 subss xmm0, [edi+0xA0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 002E5A49 mulss xmm0, [0x0083EBD8]
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002E5A51 cvttss2si edx, xmm0
    c.edx = c.edx & 0xFFFFu;  // 002E5A55 and edx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002E5A5B cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002E5A5F mulss xmm0, [0x0083EBD4]
    fa = c.xmm[0].f[0]; fb = c.xmm[5].f[0];
    W32(c.esp + 0x18u, 0x0u);  // 002E5A6A mov dword ptr [esp+0x18], 0x00
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E5A72 movss [esp+0x0C], xmm0
    if (fa > fb) {  // 002E5A78 jbe 0x002E5A84
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E5A7A subss xmm0, xmm1
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E5A7E movss [esp+0x0C], xmm0
    }
    c.ecx = R32(0x95F4D8u);  // 002E5A84 mov ecx, [0x0095F4D8]
    c.eax = R32(c.edi + 0x80u);  // 002E5A8A mov eax, [edi+0x80]
    c.edx = R32(c.ecx + c.eax * 4);  // 002E5A90 mov edx, [ecx+eax*4]
    c.ecx = R32(c.edx + 0x98u);  // 002E5A93 mov ecx, [edx+0x98]
    ua = c.ecx; ub = 0x3u;
    c.xmm[4].f[0] = float(int32_t(R32(0x92E95Cu)));  // 002E5A9C cvtsi2ss xmm4, [0x0092E95C]
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 002E5AA4 movss [esp+0x14], xmm4
    if (ua == ub) {  // 002E5AAA jnz 0x002E5ABD
        c.xmm[2].f[0] = float(int32_t(R32(0x927DFCu)));  // 002E5AAC cvtsi2ss xmm2, [0x00927DFC]
        W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002E5AB4 movss [esp+0x14], xmm2
        c.xmm[4] = c.xmm[2];  // 002E5ABA movaps xmm4, xmm2
    }
    c.eax = R32(c.edi + 0x2Cu);  // 002E5ABD mov eax, [edi+0x2C]
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_002E5D05;  // 002E5AC2 jz 0x002E5D05
    if (c.ecx == 0x3u) {  // 002E5ACB jnz 0x002E5AD5
        if (((c.eax & 0xFF) & 0x20u) != 0) goto loc_002E5D05;  // 002E5ACF jnz 0x002E5D05
    }
    c.xmm[2] = c.xmm[4];  // 002E5AD5 movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x83ECE8u);  // 002E5AD8 subss xmm2, [0x0083ECE8]
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) goto loc_002E5B13;  // 002E5AE3 jnbe 0x002E5B13
    c.xmm[6] = c.xmm[3];  // 002E5AE5 movaps xmm6, xmm3
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[2].f[0];  // 002E5AE8 subss xmm6, xmm2
    if (c.xmm[6].f[0] > c.xmm[0].f[0]) goto loc_002E5B13;  // 002E5AEF jnbe 0x002E5B13
    c.eax = R32(c.ebp + 0x8u);  // 002E5AF1 mov eax, [ebp+0x08]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x14u)));  // 002E5AF4 mov cl, byte ptr [eax+0x14]
    if ((c.ecx & 0xFF) == 0) {  // 002E5AF9 jnz 0x002E5B06
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x15u)));  // 002E5AFB mov cl, byte ptr [eax+0x15]
        if ((c.ecx & 0xFF) == 0) goto loc_002E5D05;  // 002E5B00 jz 0x002E5D05
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002E5B09 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E5D05;  // 002E5B0D jnp 0x002E5D05
loc_002E5B13:
    x87_push(c, double(F(0x95FFA4u)));  // 002E5B13 fld [0x0095FFA4]
    { uint32_t ea = (uint32_t)(0x83F14Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002E5B19 fmul [0x0083F14C]
    FstpF(c, c.esp + 0x10u);  // 002E5B1F fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002E5B23 fld [esp+0x0C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002E5B27 fabs
    FstpF(c, c.esp + 0x1Cu);  // 002E5B29 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002E5B2D fld [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002E5B31 fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002E5B35 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002E5B37 fstp st0
    if (da > db) {  // 002E5B39 jbe 0x002E5B45
        LoadSS(c, 0, R32(c.edi + 0xA0u));  // 002E5B3B movss xmm0, dword ptr [edi+0xA0]
        goto loc_002E5B68;  // 002E5B43 jmp 0x002E5B68
    }
    if (c.xmm[0].f[0] > c.xmm[3].f[0]) {  // 002E5B48 jbe 0x002E5B5A
        LoadSS(c, 0, R32(c.edi + 0x450u));  // 002E5B4A movss xmm0, dword ptr [edi+0x450]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 002E5B52 subss xmm0, [esp+0x10]
        goto loc_002E5B68;  // 002E5B58 jmp 0x002E5B68
    }
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002E5B5A movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x450u));  // 002E5B60 addss xmm0, [edi+0x450]
loc_002E5B68:
    c.ebx = R32(c.ebp + 0x10u);  // 002E5B68 mov ebx, [ebp+0x10]
    Push(c, c.ebx);  // 002E5B6B push ebx
    c.eax = c.edi;  // 002E5B6C mov eax, edi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002E5B6E movss [esp+0x10], xmm0
    c.esi = 0x1u;  // 002E5B74 mov esi, 0x01
    CallAt(c, 0x002E2E40, 0x002E5B7E);  // 002E5B79 call 0x002E2E40
    c.esp = c.esp + 0x4u;  // 002E5B7E add esp, 0x04
    if (c.eax != 0) goto loc_002E5C72;  // 002E5B83 jnz 0x002E5C72
    // 002E5B89 lea esp, [esp] (filler)
loc_002E5B90:
    if (c.esi == 0) goto loc_002E5CEC;  // 002E5B92 jz 0x002E5CEC
    LoadSS(c, 1, R32(c.edi + 0x450u));  // 002E5B98 movss xmm1, dword ptr [edi+0x450]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002E5BA0 movss xmm0, dword ptr [esp+0x0C]
    LoadSS(c, 2, R32(0x83EBCCu));  // 002E5BA6 movss xmm2, dword ptr [0x0083EBCC]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002E5BAE subss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBD8u));  // 002E5BB2 mulss xmm1, [0x0083EBD8]
    c.eax = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002E5BBA cvttss2si eax, xmm1
    c.eax = c.eax & 0xFFFFu;  // 002E5BBE and eax, 0xFFFF
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 002E5BC3 cvtsi2ss xmm1, eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EBD4u));  // 002E5BC7 mulss xmm1, [0x0083EBD4]
    fa = c.xmm[1].f[0]; fb = F(0x83EB60u);
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002E5BD6 movss [esp+0x10], xmm1
    if (fa > fb) {  // 002E5BDC jbe 0x002E5BE8
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002E5BDE subss xmm1, xmm2
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002E5BE2 movss [esp+0x10], xmm1
    }
    x87_push(c, double(F(c.esp + 0x10u)));  // 002E5BE8 fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002E5BEC fabs
    FstpF(c, c.esp + 0x1Cu);  // 002E5BEE fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002E5BF2 fld [esp+0x1C]
    x87_push(c, double(F(0x83EB20u)));  // 002E5BF6 fld [0x0083EB20]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002E5BFC fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002E5BFE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002E5C00 fstp st0
    if (da > db) {  // 002E5C02 jbe 0x002E5C1B
        c.xmm[3] = X86Xmm{};  // 002E5C04 xorps xmm3, xmm3
        fa = c.xmm[1].f[0]; fb = c.xmm[3].f[0];
        c.esi = 0x1u;  // 002E5C0A mov esi, 0x01
        if (!(fa > fb)) goto loc_002E5C3C;  // 002E5C0F jbe 0x002E5C3C
        LoadSS(c, 1, R32(0x83EB20u));  // 002E5C11 movss xmm1, dword ptr [0x0083EB20]
        goto loc_002E5C28;  // 002E5C19 jmp 0x002E5C28
    }
    c.xmm[3] = X86Xmm{};  // 002E5C1B xorps xmm3, xmm3
    c.esi = 0u;  // 002E5C1E xor esi, esi
    W32(c.esp + 0x18u, 0x1u);  // 002E5C20 mov dword ptr [esp+0x18], 0x01
loc_002E5C28:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E5C28 addss xmm0, xmm1
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_002E5C46;  // 002E5C2F jbe 0x002E5C46
loc_002E5C31:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E5C31 addss xmm0, xmm2
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_002E5C31;  // 002E5C38 jnbe 0x002E5C31
    goto loc_002E5C59;  // 002E5C3A jmp 0x002E5C59
loc_002E5C3C:
    LoadSS(c, 1, R32(0x83EB34u));  // 002E5C3C movss xmm1, dword ptr [0x0083EB34]
    goto loc_002E5C28;  // 002E5C44 jmp 0x002E5C28
loc_002E5C46:
    if (!(c.xmm[0].f[0] >= c.xmm[2].f[0])) goto loc_002E5C59;  // 002E5C49 jb 0x002E5C59
    goto loc_002E5C50;  // 002E5C4B jmp 0x002E5C50
loc_002E5C50:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002E5C50 subss xmm0, xmm2
    if (c.xmm[0].f[0] >= c.xmm[2].f[0]) goto loc_002E5C50;  // 002E5C57 jnb 0x002E5C50
loc_002E5C59:
    Push(c, c.ebx);  // 002E5C59 push ebx
    c.eax = c.edi;  // 002E5C5A mov eax, edi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002E5C5C movss [esp+0x10], xmm0
    CallAt(c, 0x002E2E40, 0x002E5C67);  // 002E5C62 call 0x002E2E40
    c.esp = c.esp + 0x4u;  // 002E5C67 add esp, 0x04
    if (c.eax == 0) goto loc_002E5B90;  // 002E5C6C jz 0x002E5B90
loc_002E5C72:
    c.edx = R32(c.edi + 0xA0u);  // 002E5C72 mov edx, [edi+0xA0]
    c.eax = R32(c.edi + 0x7Cu);  // 002E5C78 mov eax, [edi+0x7C]
    c.ecx = R32(c.edi + 0x60u);  // 002E5C7B mov ecx, [edi+0x60]
    Push(c, 0x42340000u);  // 002E5C7E push 0x42340000
    Push(c, c.ebx);  // 002E5C83 push ebx
    Push(c, 0x0u);  // 002E5C84 push 0x00
    Push(c, 0x0u);  // 002E5C86 push 0x00
    Push(c, 0x0u);  // 002E5C88 push 0x00
    Push(c, c.edx);  // 002E5C8A push edx
    Push(c, 0x41F00000u);  // 002E5C8B push 0x41F00000
    Push(c, c.edi);  // 002E5C90 push edi
    Push(c, c.eax);  // 002E5C91 push eax
    c.eax = 0u;  // 002E5C92 xor eax, eax
    W32(c.esp + 0x40u, c.ecx);  // 002E5C94 mov [esp+0x40], ecx
    CallAt(c, 0x002DC6F0, 0x002E5C9D);  // 002E5C98 call 0x002DC6F0
    c.esp = c.esp + 0x24u;  // 002E5C9D add esp, 0x24
    if (c.eax == 0) goto loc_002E5CE4;  // 002E5CA2 jz 0x002E5CE4
    c.edx = R32(c.esp + 0xCu);  // 002E5CA4 mov edx, [esp+0x0C]
    c.eax = R32(c.edi + 0x7Cu);  // 002E5CA8 mov eax, [edi+0x7C]
    c.ecx = R32(c.edi + 0x60u);  // 002E5CAB mov ecx, [edi+0x60]
    Push(c, 0x42340000u);  // 002E5CAE push 0x42340000
    Push(c, c.ebx);  // 002E5CB3 push ebx
    Push(c, 0x0u);  // 002E5CB4 push 0x00
    Push(c, 0x0u);  // 002E5CB6 push 0x00
    Push(c, 0x0u);  // 002E5CB8 push 0x00
    Push(c, c.edx);  // 002E5CBA push edx
    Push(c, 0x41F00000u);  // 002E5CBB push 0x41F00000
    Push(c, c.edi);  // 002E5CC0 push edi
    Push(c, c.eax);  // 002E5CC1 push eax
    c.eax = 0u;  // 002E5CC2 xor eax, eax
    W32(c.esp + 0x40u, c.ecx);  // 002E5CC4 mov [esp+0x40], ecx
    CallAt(c, 0x002DC6F0, 0x002E5CCD);  // 002E5CC8 call 0x002DC6F0
    c.esp = c.esp + 0x24u;  // 002E5CCD add esp, 0x24
    if (c.eax == 0) goto loc_002E5CE4;  // 002E5CD2 jz 0x002E5CE4
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002E5CD4 movss xmm0, dword ptr [esp+0x0C]
    W32(c.edi + 0x450u, c.xmm[0].u[0]);  // 002E5CDA movss [edi+0x450], xmm0
    goto loc_002E5CEC;  // 002E5CE2 jmp 0x002E5CEC
loc_002E5CE4:
    W32(c.esp + 0x18u, 0x1u);  // 002E5CE4 mov dword ptr [esp+0x18], 0x01
loc_002E5CEC:
    LoadSS(c, 1, R32(0x83EBCCu));  // 002E5CEC movss xmm1, dword ptr [0x0083EBCC]
    LoadSS(c, 5, R32(0x83EB60u));  // 002E5CF4 movss xmm5, dword ptr [0x0083EB60]
    c.xmm[3] = X86Xmm{};  // 002E5CFC xorps xmm3, xmm3
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 002E5CFF movss xmm4, dword ptr [esp+0x14]
loc_002E5D05:
    LoadSS(c, 0, R32(c.edi + 0x450u));  // 002E5D05 movss xmm0, dword ptr [edi+0x450]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xA0u);  // 002E5D0D subss xmm0, [edi+0xA0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD8u));  // 002E5D15 mulss xmm0, [0x0083EBD8]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002E5D1D cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 002E5D21 and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002E5D27 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002E5D2B mulss xmm0, [0x0083EBD4]
    if (c.xmm[0].f[0] > c.xmm[5].f[0]) {  // 002E5D36 jbe 0x002E5D3C
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E5D38 subss xmm0, xmm1
    }
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002E5D3F lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002E5D43 movss [esp+0x10], xmm0
    if (!EvenParity(ua & ub)) goto loc_002E5F5E;  // 002E5D49 jnp 0x002E5F5E
    if ((uint32_t(R8(c.edi + 0x2Cu)) & 0x1u) == 0) goto loc_002E5F5E;  // 002E5D53 jz 0x002E5F5E
    c.eax = R32(0x95F4D8u);  // 002E5D59 mov eax, [0x0095F4D8]
    c.edx = R32(c.edi + 0x80u);  // 002E5D5E mov edx, [edi+0x80]
    c.ecx = R32(c.eax + c.edx * 4);  // 002E5D64 mov ecx, [eax+edx*4]
    if (R32(c.ecx + 0x98u) == 0x3u) goto loc_002E5F5E;  // 002E5D6E jz 0x002E5F5E
    LoadSS(c, 0, R32(c.edi + 0x450u));  // 002E5D74 movss xmm0, dword ptr [edi+0x450]
    c.ebx = 0x1u;  // 002E5D7C mov ebx, 0x01
loc_002E5D81:
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E5D81 movss [esp+0x0C], xmm0
    goto loc_002E5D90;  // 002E5D87 jmp 0x002E5D90
loc_002E5D90:
    c.eax = R32(c.ebp + 0x10u);  // 002E5D90 mov eax, [ebp+0x10]
    c.ecx = R32(c.esp + 0xCu);  // 002E5D93 mov ecx, [esp+0x0C]
    c.edx = R32(c.edi + 0x60u);  // 002E5D97 mov edx, [edi+0x60]
    Push(c, 0x42340000u);  // 002E5D9A push 0x42340000
    Push(c, c.eax);  // 002E5D9F push eax
    Push(c, 0x0u);  // 002E5DA0 push 0x00
    Push(c, 0x0u);  // 002E5DA2 push 0x00
    Push(c, 0x0u);  // 002E5DA4 push 0x00
    Push(c, c.ecx);  // 002E5DA6 push ecx
    Push(c, 0x41F00000u);  // 002E5DA7 push 0x41F00000
    W32(c.esp + 0x38u, c.edx);  // 002E5DAC mov [esp+0x38], edx
    c.edx = R32(c.edi + 0x7Cu);  // 002E5DB0 mov edx, [edi+0x7C]
    Push(c, c.edi);  // 002E5DB3 push edi
    Push(c, c.edx);  // 002E5DB4 push edx
    c.eax = 0u;  // 002E5DB5 xor eax, eax
    CallAt(c, 0x002DC6F0, 0x002E5DBC);  // 002E5DB7 call 0x002DC6F0
    c.esi = c.eax;  // 002E5DBC mov esi, eax
    c.esp = c.esp + 0x24u;  // 002E5DBE add esp, 0x24
    if (c.esi != 0) {  // 002E5DC3 jz 0x002E5DE1
        c.eax = R32(c.ebp + 0x10u);  // 002E5DC5 mov eax, [ebp+0x10]
        LoadSS(c, 0, R32(c.esp + 0xCu));  // 002E5DC8 movss xmm0, dword ptr [esp+0x0C]
        Push(c, c.eax);  // 002E5DCE push eax
        c.eax = c.edi;  // 002E5DCF mov eax, edi
        CallAt(c, 0x002E2E40, 0x002E5DD6);  // 002E5DD1 call 0x002E2E40
        c.esp = c.esp + 0x4u;  // 002E5DD6 add esp, 0x04
        if (c.eax != 0) goto loc_002E5F31;  // 002E5DDB jnz 0x002E5F31
    }
    if (c.ebx == 0) goto loc_002E5F3F;  // 002E5DE3 jz 0x002E5F3F
    x87_push(c, double(F(c.esp + 0x10u)));  // 002E5DE9 fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002E5DED fabs
    FstpF(c, c.esp + 0x1Cu);  // 002E5DEF fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002E5DF3 fld [esp+0x1C]
    x87_push(c, double(F(0x83EB20u)));  // 002E5DF7 fld [0x0083EB20]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002E5DFD fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002E5DFF fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002E5E01 fstp st0
    if (da > db) {  // 002E5E03 jbe 0x002E5E22
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 002E5E05 movss xmm0, dword ptr [esp+0x10]
        c.xmm[1] = X86Xmm{};  // 002E5E0B xorps xmm1, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
        c.ebx = 0x1u;  // 002E5E11 mov ebx, 0x01
        if (!(fa > fb)) goto loc_002E5E29;  // 002E5E16 jbe 0x002E5E29
        LoadSS(c, 0, R32(0x83EB20u));  // 002E5E18 movss xmm0, dword ptr [0x0083EB20]
        goto loc_002E5E3D;  // 002E5E20 jmp 0x002E5E3D
    }
    c.xmm[1] = X86Xmm{};  // 002E5E22 xorps xmm1, xmm1
    c.ebx = 0u;  // 002E5E25 xor ebx, ebx
    goto loc_002E5E37;  // 002E5E27 jmp 0x002E5E37
loc_002E5E29:
    LoadSS(c, 0, R32(0x83EB34u));  // 002E5E29 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002E5E31 movss [esp+0x10], xmm0
loc_002E5E37:
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002E5E37 movss xmm0, dword ptr [esp+0x10]
loc_002E5E3D:
    LoadSS(c, 2, R32(0x83EBD8u));  // 002E5E3D movss xmm2, dword ptr [0x0083EBD8]
    c.eax = R32(c.edi + 0x58u);  // 002E5E45 mov eax, [edi+0x58]
    c.xmm[3] = c.xmm[0];  // 002E5E48 movaps xmm3, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0xA0u));  // 002E5E4B addss xmm0, [edi+0xA0]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002E5E53 mulss xmm3, xmm2
    c.ecx = uint32_t(sse_cvtt(c.xmm[3].f[0]));  // 002E5E57 cvttss2si ecx, xmm3
    c.ecx = c.ecx & 0xFFFFu;  // 002E5E5B and ecx, 0xFFFF
    c.eax = c.eax + c.ecx;  // 002E5E61 add eax, ecx
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x18u, 0x1u);  // 002E5E66 mov dword ptr [esp+0x18], 0x01
    W32(c.edi + 0x58u, c.eax);  // 002E5E6E mov [edi+0x58], eax
    if (!(fa > fb)) goto loc_002E5E8A;  // 002E5E71 jbe 0x002E5E8A
loc_002E5E73:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 002E5E73 addss xmm0, [0x0083EBCC]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002E5E73;  // 002E5E7E jnbe 0x002E5E73
    LoadSS(c, 1, R32(0x83EBCCu));  // 002E5E80 movss xmm1, dword ptr [0x0083EBCC]
    goto loc_002E5EA0;  // 002E5E88 jmp 0x002E5EA0
loc_002E5E8A:
    LoadSS(c, 1, R32(0x83EBCCu));  // 002E5E8A movss xmm1, dword ptr [0x0083EBCC]
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_002E5EA0;  // 002E5E95 jb 0x002E5EA0
loc_002E5E97:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E5E97 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_002E5E97;  // 002E5E9E jnb 0x002E5E97
loc_002E5EA0:
    LoadSS(c, 3, R32(c.edi + 0x450u));  // 002E5EA0 movss xmm3, dword ptr [edi+0x450]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 002E5EA8 subss xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002E5EAC mulss xmm3, xmm2
    c.edx = uint32_t(sse_cvtt(c.xmm[3].f[0]));  // 002E5EB0 cvttss2si edx, xmm3
    c.edx = c.edx & 0xFFFFu;  // 002E5EB4 and edx, 0xFFFF
    W32(c.edi + 0xA0u, c.xmm[0].u[0]);  // 002E5EBA movss [edi+0xA0], xmm0
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002E5EC2 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002E5EC6 mulss xmm0, [0x0083EBD4]
    if (c.xmm[0].f[0] > F(0x83EB60u)) {  // 002E5ED5 jbe 0x002E5EDB
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E5ED7 subss xmm0, xmm1
    }
    ua = c.esi;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002E5EDD movss [esp+0x10], xmm0
    if (ua != 0) goto loc_002E5D90;  // 002E5EE3 jnz 0x002E5D90
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 002E5EE9 addss xmm0, [esp+0x0C]
    c.xmm[1] = X86Xmm{};  // 002E5EEF xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002E5F12;  // 002E5EF5 jbe 0x002E5F12
    goto loc_002E5F00;  // 002E5EF7 jmp 0x002E5F00
loc_002E5F00:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 002E5F00 addss xmm0, [0x0083EBCC]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_002E5F00;  // 002E5F0B jnbe 0x002E5F00
    goto loc_002E5D81;  // 002E5F0D jmp 0x002E5D81
loc_002E5F12:
    LoadSS(c, 1, R32(0x83EBCCu));  // 002E5F12 movss xmm1, dword ptr [0x0083EBCC]
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_002E5D81;  // 002E5F1D jb 0x002E5D81
loc_002E5F23:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E5F23 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_002E5F23;  // 002E5F2A jnb 0x002E5F23
    goto loc_002E5D81;  // 002E5F2C jmp 0x002E5D81
loc_002E5F31:
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002E5F31 movss xmm0, dword ptr [esp+0x0C]
    W32(c.edi + 0x450u, c.xmm[0].u[0]);  // 002E5F37 movss [edi+0x450], xmm0
loc_002E5F3F:
    LoadSS(c, 1, R32(0x83EBCCu));  // 002E5F3F movss xmm1, dword ptr [0x0083EBCC]
    LoadSS(c, 5, R32(0x83EB60u));  // 002E5F47 movss xmm5, dword ptr [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002E5F4F movss xmm0, dword ptr [esp+0x10]
    c.xmm[3] = X86Xmm{};  // 002E5F55 xorps xmm3, xmm3
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 002E5F58 movss xmm4, dword ptr [esp+0x14]
loc_002E5F5E:
    if (!(c.xmm[0].f[0] > c.xmm[4].f[0])) {  // 002E5F61 jnbe 0x002E5F73
        c.xmm[2] = c.xmm[3];  // 002E5F63 movaps xmm2, xmm3
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 002E5F66 subss xmm2, xmm4
        if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_002E6033;  // 002E5F6D jbe 0x002E6033
    }
    if (c.xmm[0].f[0] > c.xmm[4].f[0]) {  // 002E5F76 jbe 0x002E5F81
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002E5F78 subss xmm0, xmm4
        c.xmm[2] = c.xmm[0];  // 002E5F7C movaps xmm2, xmm0
        goto loc_002E5F88;  // 002E5F7F jmp 0x002E5F88
    }
    c.xmm[2] = c.xmm[4];  // 002E5F81 movaps xmm2, xmm4
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002E5F84 addss xmm2, xmm0
loc_002E5F88:
    LoadSS(c, 6, R32(0x83EBD8u));  // 002E5F88 movss xmm6, dword ptr [0x0083EBD8]
    c.ecx = R32(c.edi + 0x58u);  // 002E5F90 mov ecx, [edi+0x58]
    c.xmm[0] = c.xmm[2];  // 002E5F93 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002E5F96 mulss xmm0, xmm6
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002E5F9A cvttss2si eax, xmm0
    LoadSS(c, 0, R32(c.edi + 0x450u));  // 002E5F9E movss xmm0, dword ptr [edi+0x450]
    c.eax = c.eax & 0xFFFFu;  // 002E5FA6 and eax, 0xFFFF
    c.ecx = c.ecx + c.eax;  // 002E5FAB add ecx, eax
    fa = c.xmm[2].f[0]; fb = c.xmm[3].f[0];
    W32(c.edi + 0x58u, c.ecx);  // 002E5FB0 mov [edi+0x58], ecx
    if (!(fa > fb)) goto loc_002E5FF3;  // 002E5FB3 jbe 0x002E5FF3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002E5FB5 subss xmm0, xmm4
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_002E5FD3;  // 002E5FBC jbe 0x002E5FD3
    // 002E5FBE mov edi, edi (filler)
loc_002E5FC0:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E5FC0 addss xmm0, xmm1
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_002E5FC0;  // 002E5FC7 jnbe 0x002E5FC0
    W32(c.edi + 0xA0u, c.xmm[0].u[0]);  // 002E5FC9 movss [edi+0xA0], xmm0
    goto loc_002E603B;  // 002E5FD1 jmp 0x002E603B
loc_002E5FD3:
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_002E5FE9;  // 002E5FD6 jb 0x002E5FE9
    goto loc_002E5FE0;  // 002E5FD8 jmp 0x002E5FE0
loc_002E5FE0:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E5FE0 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_002E5FE0;  // 002E5FE7 jnb 0x002E5FE0
loc_002E5FE9:
    W32(c.edi + 0xA0u, c.xmm[0].u[0]);  // 002E5FE9 movss [edi+0xA0], xmm0
    goto loc_002E603B;  // 002E5FF1 jmp 0x002E603B
loc_002E5FF3:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002E5FF3 addss xmm0, xmm4
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_002E6013;  // 002E5FFA jbe 0x002E6013
    // 002E5FFC lea esp, [esp] (filler)
loc_002E6000:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E6000 addss xmm0, xmm1
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_002E6000;  // 002E6007 jnbe 0x002E6000
    W32(c.edi + 0xA0u, c.xmm[0].u[0]);  // 002E6009 movss [edi+0xA0], xmm0
    goto loc_002E603B;  // 002E6011 jmp 0x002E603B
loc_002E6013:
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_002E6029;  // 002E6016 jb 0x002E6029
    goto loc_002E6020;  // 002E6018 jmp 0x002E6020
loc_002E6020:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E6020 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_002E6020;  // 002E6027 jnb 0x002E6020
loc_002E6029:
    W32(c.edi + 0xA0u, c.xmm[0].u[0]);  // 002E6029 movss [edi+0xA0], xmm0
    goto loc_002E603B;  // 002E6031 jmp 0x002E603B
loc_002E6033:
    LoadSS(c, 6, R32(0x83EBD8u));  // 002E6033 movss xmm6, dword ptr [0x0083EBD8]
loc_002E603B:
    c.eax = R32(c.esp + 0x18u);  // 002E603B mov eax, [esp+0x18]
    ua = c.eax;
    LoadSS(c, 4, R32(0x83EBD4u));  // 002E6041 movss xmm4, dword ptr [0x0083EBD4]
    if (ua == 0) goto loc_002E6136;  // 002E6049 jz 0x002E6136
    c.ecx = R32(c.edi + 0x2Cu);  // 002E604F mov ecx, [edi+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002E6052 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0xA0u);  // 002E6058 subss xmm0, [edi+0xA0]
    c.ecx = c.ecx | 0x8000u;  // 002E6060 or ecx, 0x8000
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002E6066 mulss xmm0, xmm6
    W32(c.edi + 0x2Cu, c.ecx);  // 002E606A mov [edi+0x2C], ecx
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002E606D cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 002E6071 and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002E6077 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002E607B mulss xmm0, xmm4
    fa = c.xmm[0].f[0]; fb = c.xmm[5].f[0];
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002E6082 movss [esp+0x18], xmm0
    if (fa > fb) {  // 002E6088 jbe 0x002E6094
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E608A subss xmm0, xmm1
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002E608E movss [esp+0x18], xmm0
    }
    x87_push(c, double(F(c.esp + 0x18u)));  // 002E6094 fld [esp+0x18]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002E6098 fabs
    FstpF(c, c.esp + 0x20u);  // 002E609A fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002E609E fld [esp+0x20]
    x87_push(c, double(F(0x83EB20u)));  // 002E60A2 fld [0x0083EB20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002E60A8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002E60AA fstp st0
    if (!(da >= db)) goto loc_002E6136;  // 002E60AC jb 0x002E6136
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 002E60B2 movss xmm2, dword ptr [esp+0x24]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0xA0u);  // 002E60B8 subss xmm2, [edi+0xA0]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 002E60C0 mulss xmm2, xmm6
    c.edx = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 002E60C4 cvttss2si edx, xmm2
    c.edx = c.edx & 0xFFFFu;  // 002E60C8 and edx, 0xFFFF
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 002E60CE cvtsi2ss xmm2, edx
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002E60D2 mulss xmm2, xmm4
    if (c.xmm[2].f[0] > c.xmm[5].f[0]) {  // 002E60D9 jbe 0x002E60DF
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002E60DB subss xmm2, xmm1
    }
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002E60DF mulss xmm2, xmm0
    if (!(c.xmm[2].f[0] > c.xmm[3].f[0])) goto loc_002E6136;  // 002E60E6 jbe 0x002E6136
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F148u));  // 002E60E8 mulss xmm0, [0x0083F148]
    c.xmm[2] = c.xmm[0];  // 002E60F0 movaps xmm2, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0xA0u));  // 002E60F3 addss xmm0, [edi+0xA0]
    if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_002E610B;  // 002E60FE jbe 0x002E610B
loc_002E6100:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E6100 addss xmm0, xmm1
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) goto loc_002E6100;  // 002E6107 jnbe 0x002E6100
    goto loc_002E6119;  // 002E6109 jmp 0x002E6119
loc_002E610B:
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_002E6119;  // 002E610E jb 0x002E6119
loc_002E6110:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E6110 subss xmm0, xmm1
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_002E6110;  // 002E6117 jnb 0x002E6110
loc_002E6119:
    c.ecx = R32(c.edi + 0x58u);  // 002E6119 mov ecx, [edi+0x58]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 002E611C mulss xmm2, xmm6
    c.eax = uint32_t(sse_cvtt(c.xmm[2].f[0]));  // 002E6120 cvttss2si eax, xmm2
    c.eax = c.eax & 0xFFFFu;  // 002E6124 and eax, 0xFFFF
    c.ecx = c.ecx + c.eax;  // 002E6129 add ecx, eax
    W32(c.edi + 0xA0u, c.xmm[0].u[0]);  // 002E612B movss [edi+0xA0], xmm0
    W32(c.edi + 0x58u, c.ecx);  // 002E6133 mov [edi+0x58], ecx
loc_002E6136:
    LoadSS(c, 0, R32(c.edi + 0x458u));  // 002E6136 movss xmm0, dword ptr [edi+0x458]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x9Cu);  // 002E613E subss xmm0, [edi+0x9C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002E6146 mulss xmm0, xmm6
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002E614A cvttss2si ecx, xmm0
    c.ecx = c.ecx & 0xFFFFu;  // 002E614E and ecx, 0xFFFF
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002E6154 cvtsi2ss xmm0, ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002E6158 mulss xmm0, xmm4
    if (c.xmm[0].f[0] > c.xmm[5].f[0]) {  // 002E615F jbe 0x002E6165
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E6161 subss xmm0, xmm1
    }
    LoadSS(c, 2, R32(0x83EF1Cu));  // 002E6165 movss xmm2, dword ptr [0x0083EF1C]
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) {  // 002E6170 jnbe 0x002E6183
        LoadSS(c, 4, R32(0x83EF18u));  // 002E6172 movss xmm4, dword ptr [0x0083EF18]
        if (!(c.xmm[4].f[0] > c.xmm[0].f[0])) goto loc_002E6221;  // 002E617D jbe 0x002E6221
    }
    if (c.xmm[0].f[0] > c.xmm[2].f[0]) {  // 002E6186 jbe 0x002E618E
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002E6188 subss xmm0, xmm2
        goto loc_002E6192;  // 002E618C jmp 0x002E6192
    }
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E618E addss xmm0, xmm2
loc_002E6192:
    c.eax = R32(c.edi + 0x54u);  // 002E6192 mov eax, [edi+0x54]
    c.xmm[4] = c.xmm[0];  // 002E6195 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[6].f[0]);  // 002E6198 mulss xmm4, xmm6
    c.edx = uint32_t(sse_cvtt(c.xmm[4].f[0]));  // 002E619C cvttss2si edx, xmm4
    c.edx = c.edx & 0xFFFFu;  // 002E61A0 and edx, 0xFFFF
    c.eax = c.eax + c.edx;  // 002E61A6 add eax, edx
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    LoadSS(c, 0, R32(c.edi + 0x458u));  // 002E61AB movss xmm0, dword ptr [edi+0x458]
    W32(c.edi + 0x54u, c.eax);  // 002E61B3 mov [edi+0x54], eax
    if (!(fa > fb)) goto loc_002E61EB;  // 002E61B6 jbe 0x002E61EB
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002E61B8 subss xmm0, xmm2
    LoadSS(c, 2, R32(0x83EBD0u));  // 002E61BC movss xmm2, dword ptr [0x0083EBD0]
    if (!(c.xmm[2].f[0] >= c.xmm[0].f[0])) goto loc_002E61DB;  // 002E61C7 jb 0x002E61DB
    // 002E61C9 lea esp, [esp] (filler)
loc_002E61D0:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E61D0 addss xmm0, xmm1
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) goto loc_002E61D0;  // 002E61D7 jnb 0x002E61D0
    goto loc_002E6219;  // 002E61D9 jmp 0x002E6219
loc_002E61DB:
    if (!(c.xmm[0].f[0] > c.xmm[5].f[0])) goto loc_002E6219;  // 002E61DE jbe 0x002E6219
loc_002E61E0:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E61E0 subss xmm0, xmm1
    if (c.xmm[0].f[0] > c.xmm[5].f[0]) goto loc_002E61E0;  // 002E61E7 jnbe 0x002E61E0
    goto loc_002E6219;  // 002E61E9 jmp 0x002E6219
loc_002E61EB:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002E61EB addss xmm0, xmm2
    LoadSS(c, 2, R32(0x83EBD0u));  // 002E61EF movss xmm2, dword ptr [0x0083EBD0]
    if (!(c.xmm[2].f[0] >= c.xmm[0].f[0])) goto loc_002E620B;  // 002E61FA jb 0x002E620B
    // 002E61FC lea esp, [esp] (filler)
loc_002E6200:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E6200 addss xmm0, xmm1
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) goto loc_002E6200;  // 002E6207 jnb 0x002E6200
    goto loc_002E6219;  // 002E6209 jmp 0x002E6219
loc_002E620B:
    if (!(c.xmm[0].f[0] > c.xmm[5].f[0])) goto loc_002E6219;  // 002E620E jbe 0x002E6219
loc_002E6210:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E6210 subss xmm0, xmm1
    if (c.xmm[0].f[0] > c.xmm[5].f[0]) goto loc_002E6210;  // 002E6217 jnbe 0x002E6210
loc_002E6219:
    W32(c.edi + 0x9Cu, c.xmm[0].u[0]);  // 002E6219 movss [edi+0x9C], xmm0
loc_002E6221:
    c.eax = R32(c.ebp + 0xCu);  // 002E6221 mov eax, [ebp+0x0C]
    c.esi = R32(c.ebp + 0x8u);  // 002E6224 mov esi, [ebp+0x08]
    Push(c, c.eax);  // 002E6227 push eax
    Push(c, c.esi);  // 002E6228 push esi
    c.ecx = c.edi;  // 002E6229 mov ecx, edi
    CallAt(c, 0x002DB7D0, 0x002E6230);  // 002E622B call 0x002DB7D0
    c.eax = R32(c.edi + 0x24u);  // 002E6230 mov eax, [edi+0x24]
    c.esp = c.esp + 0x8u;  // 002E6233 add esp, 0x08
    if (c.eax == 0x3u) goto loc_002E624E;  // 002E6239 jz 0x002E624E
    if (c.eax == 0x2u) goto loc_002E624E;  // 002E623E jz 0x002E624E
    c.ecx = R32(c.ebp + 0x10u);  // 002E6240 mov ecx, [ebp+0x10]
    Push(c, c.ecx);  // 002E6243 push ecx
    c.eax = c.esi;  // 002E6244 mov eax, esi
    CallAt(c, 0x002DC3B0, 0x002E624B);  // 002E6246 call 0x002DC3B0
    c.esp = c.esp + 0x4u;  // 002E624B add esp, 0x04
loc_002E624E:
    c.edi = Pop(c);  // 002E624E pop edi
    c.esi = Pop(c);  // 002E624F pop esi
    c.ebx = Pop(c);  // 002E6250 pop ebx
    c.esp = c.ebp;  // 002E6251 mov esp, ebp
    c.ebp = Pop(c);  // 002E6253 pop ebp
    return Ret(c);  // 002E6254 ret
}

// PM_SlideMove (002EAC90)
// the player slid along what it hits in this frame's move (Q3 PM_SlideMove): with gravity the end velocity falls by
// ps +0x48 times pml.frametime (0x0095ffa4) and the velocity by half that, clipped to pml.groundPlane's normal
// (0x0095ffd0); up to 4 traces (0x002ea190) from the origin by velocity times the time left, each touch reported
// (0x002bcda0), each plane hit (up to 8, the first the ground's and the velocity's direction) clipped against in
// turn, a crease of two planes followed along their cross product and a third plane stopping the player; the end
// velocity kept with gravity, the first velocity with a move timer (ps +0x30); nonzero when it hit something
void PM_SlideMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002EAC90 push ebp
    c.ebp = c.esp;  // 002EAC91 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002EAC93 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x164u;  // 002EAC96 sub esp, 0x164
    c.ecx = R32(c.ebp + 0x8u);  // 002EAC9C mov ecx, [ebp+0x08]
    Push(c, c.ebx);  // 002EAC9F push ebx
    Push(c, c.esi);  // 002EACA0 push esi
    Push(c, c.edi);  // 002EACA1 push edi
    c.edi = R32(0x92EFF4u);  // 002EACA2 mov edi, [0x0092EFF4]
    c.eax = R32(c.edi);  // 002EACA8 mov eax, [edi]
    c.ebx = 0u;  // 002EACAA xor ebx, ebx
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0xC0u, c.ebx);  // 002EACAE mov [esp+0xC0], ebx
    W32(c.esp + 0xC4u, c.ebx);  // 002EACB5 mov [esp+0xC4], ebx
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002EACBC movss xmm0, dword ptr [eax+0x10]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002EACC1 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002EACC7 movss xmm0, dword ptr [eax+0x14]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002EACCC movss [esp+0x54], xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 002EACD2 movss xmm0, dword ptr [eax+0x18]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 002EACD7 movss [esp+0x58], xmm0
    if (ua == ub) goto loc_002EADD0;  // 002EACDD jz 0x002EADD0
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002EACE3 movss xmm0, dword ptr [eax+0x10]
    c.xmm[1].f[0] = float(int32_t(R32(c.eax + 0x48u)));  // 002EACE8 cvtsi2ss xmm1, [eax+0x48]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95FFA4u));  // 002EACED mulss xmm1, [0x0095FFA4]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002EACF5 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002EACFB movss xmm0, dword ptr [eax+0x14]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002EAD00 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 002EAD06 movss xmm0, dword ptr [eax+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002EAD0B subss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002EAD0F movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EAD14 addss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB24u));  // 002EAD18 mulss xmm1, [0x0083EB24]
    W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002EAD20 movss [eax+0x18], xmm1
    ua = R32(0x95FFB0u); ub = c.ebx;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002EAD2B movss [esp+0x28], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 002EAD31 movss [esp+0x58], xmm0
    if (ua == ub) goto loc_002EADD0;  // 002EAD37 jz 0x002EADD0
    c.eax = R32(c.edi);  // 002EAD3D mov eax, [edi]
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002EAD3F movss xmm0, dword ptr [eax+0x10]
    LoadSS(c, 1, R32(0x95FFD0u));  // 002EAD44 movss xmm1, dword ptr [0x0095FFD0]
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 002EAD4C movss xmm2, dword ptr [eax+0x14]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x95FFD4u));  // 002EAD51 mulss xmm2, [0x0095FFD4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EAD59 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EAD5D addss xmm0, xmm2
    LoadSS(c, 2, R32(c.eax + 0x18u));  // 002EAD61 movss xmm2, dword ptr [eax+0x18]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x95FFD8u));  // 002EAD66 mulss xmm2, [0x0095FFD8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EAD6E addss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 002EAD72 xorps xmm2, xmm2
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 002EAD78 jbe 0x002EAD84
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1BCu));  // 002EAD7A mulss xmm0, [0x0083F1BC]
        goto loc_002EAD8C;  // 002EAD82 jmp 0x002EAD8C
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1B8u));  // 002EAD84 mulss xmm0, [0x0083F1B8]
loc_002EAD8C:
    c.xmm[2] = c.xmm[0];  // 002EAD8C movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002EAD8F mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 002EAD93 movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002EAD98 subss xmm1, xmm2
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 002EAD9C movss [eax+0x10], xmm1
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 002EADA1 movss xmm2, dword ptr [eax+0x14]
    c.xmm[1] = c.xmm[0];  // 002EADA6 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95FFD4u));  // 002EADA9 mulss xmm1, [0x0095FFD4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002EADB1 subss xmm2, xmm1
    W32(c.eax + 0x14u, c.xmm[2].u[0]);  // 002EADB5 movss [eax+0x14], xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95FFD8u));  // 002EADBA mulss xmm0, [0x0095FFD8]
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002EADC2 movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002EADC7 subss xmm1, xmm0
    W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002EADCB movss [eax+0x18], xmm1
loc_002EADD0:
    ua = R32(0x95FFB0u); ub = c.ebx;
    LoadSS(c, 0, R32(0x95FFA4u));  // 002EADD6 movss xmm0, dword ptr [0x0095FFA4]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002EADDE movss [esp+0x14], xmm0
    if (ua != ub) {  // 002EADE4 jz 0x002EAE1E
        LoadSS(c, 0, R32(0x95FFD0u));  // 002EADE6 movss xmm0, dword ptr [0x0095FFD0]
        W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 002EADEE movss [esp+0xF0], xmm0
        LoadSS(c, 0, R32(0x95FFD4u));  // 002EADF7 movss xmm0, dword ptr [0x0095FFD4]
        W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 002EADFF movss [esp+0xF4], xmm0
        LoadSS(c, 0, R32(0x95FFD8u));  // 002EAE08 movss xmm0, dword ptr [0x0095FFD8]
        W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 002EAE10 movss [esp+0xF8], xmm0
        c.ebx = 0x1u;  // 002EAE19 mov ebx, 0x01
    }
    c.eax = c.ebx;  // 002EAE1E mov eax, ebx
    c.eax = c.eax << 4u;  // 002EAE20 shl eax, 0x04
    c.esi = c.esp + c.eax * 1 + 0xF0u;  // 002EAE23 lea esi, [esp+eax*1+0xF0]
    c.eax = R32(c.edi);  // 002EAE2A mov eax, [edi]
    c.eax = c.eax + 0x10u;  // 002EAE2C add eax, 0x10
    CallAt(c, 0x002A3240, 0x002EAE34);  // 002EAE2F call 0x002A3240
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002EAE34 fstp st0
    c.ebx = c.ebx + 1u;  // 002EAE36 inc ebx
    c.ecx = c.ebx;  // 002EAE37 mov ecx, ebx
    c.ecx = c.ecx << 4u;  // 002EAE39 shl ecx, 0x04
    W32(c.esp + 0x1Cu, 0x0u);  // 002EAE3C mov dword ptr [esp+0x1C], 0x00
    c.esi = c.esp + c.ecx * 1 + 0xF4u;  // 002EAE44 lea esi, [esp+ecx*1+0xF4]
    goto loc_002EAE50;  // 002EAE4B jmp 0x002EAE50
loc_002EAE50:
    c.eax = R32(c.edi);  // 002EAE50 mov eax, [edi]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 002EAE52 movss xmm1, dword ptr [eax+0x10]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002EAE57 movss xmm0, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EAE5D mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax));  // 002EAE61 addss xmm1, [eax]
    W32(c.esp + 0xD0u, c.xmm[1].u[0]);  // 002EAE65 movss [esp+0xD0], xmm1
    c.eax = R32(c.edi);  // 002EAE6E mov eax, [edi]
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 002EAE70 movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EAE75 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 002EAE79 addss xmm1, [eax+0x04]
    W32(c.esp + 0xD4u, c.xmm[1].u[0]);  // 002EAE7E movss [esp+0xD4], xmm1
    c.eax = R32(c.edi);  // 002EAE87 mov eax, [edi]
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002EAE89 movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EAE8E mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 002EAE92 addss xmm1, [eax+0x08]
    W32(c.esp + 0xD8u, c.xmm[1].u[0]);  // 002EAE97 movss [esp+0xD8], xmm1
    c.eax = R32(c.edi);  // 002EAEA0 mov eax, [edi]
    c.edx = R32(c.edi + 0x5Cu);  // 002EAEA2 mov edx, [edi+0x5C]
    c.ecx = R32(c.eax + 0x7Cu);  // 002EAEA5 mov ecx, [eax+0x7C]
    Push(c, c.edx);  // 002EAEA8 push edx
    Push(c, c.ecx);  // 002EAEA9 push ecx
    c.edx = c.esp + 0xD8u;  // 002EAEAA lea edx, [esp+0xD8]
    Push(c, c.edx);  // 002EAEB1 push edx
    c.ecx = c.edi + 0x110u;  // 002EAEB2 lea ecx, [edi+0x110]
    Push(c, c.ecx);  // 002EAEB8 push ecx
    c.edi = c.edi + 0x100u;  // 002EAEB9 add edi, 0x100
    Push(c, c.edi);  // 002EAEBF push edi
    Push(c, c.eax);  // 002EAEC0 push eax
    c.edx = c.esp + 0xA8u;  // 002EAEC1 lea edx, [esp+0xA8]
    Push(c, c.edx);  // 002EAEC8 push edx
    CallAt(c, 0x002EA190, 0x002EAECE);  // 002EAEC9 call 0x002EA190
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xE8u)));  // 002EAECE mov al, byte ptr [esp+0xE8]
    c.esp = c.esp + 0x1Cu;  // 002EAED5 add esp, 0x1C
    if ((c.eax & 0xFF) != 0) goto loc_002EB5A1;  // 002EAEDA jnz 0x002EB5A1
    c.xmm[3] = X86Xmm{};  // 002EAEE0 xorps xmm3, xmm3
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 002EAEE3 movss xmm0, dword ptr [esp+0xB0]
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    c.edi = R32(0x92EFF4u);  // 002EAEEF mov edi, [0x0092EFF4]
    if (fa > fb) {  // 002EAEF5 jbe 0x002EAF26
        c.eax = R32(c.edi);  // 002EAEF7 mov eax, [edi]
        LoadSS(c, 0, R32(c.esp + 0x90u));  // 002EAEF9 movss xmm0, dword ptr [esp+0x90]
        W32(c.eax, c.xmm[0].u[0]);  // 002EAF02 movss [eax], xmm0
        c.ecx = R32(c.edi);  // 002EAF06 mov ecx, [edi]
        LoadSS(c, 0, R32(c.esp + 0x94u));  // 002EAF08 movss xmm0, dword ptr [esp+0x94]
        W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 002EAF11 movss [ecx+0x04], xmm0
        c.edx = R32(c.edi);  // 002EAF16 mov edx, [edi]
        LoadSS(c, 0, R32(c.esp + 0x98u));  // 002EAF18 movss xmm0, dword ptr [esp+0x98]
        W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 002EAF21 movss [edx+0x08], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0xB0u));  // 002EAF26 movss xmm0, dword ptr [esp+0xB0]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002EAF36 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002EB533;  // 002EAF3A jnp 0x002EB533
    c.eax = R32(c.esp + 0xC0u);  // 002EAF40 mov eax, [esp+0xC0]
    Push(c, c.eax);  // 002EAF47 push eax
    CallAt(c, 0x002BCDA0, 0x002EAF4D);  // 002EAF48 call 0x002BCDA0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002EAF4D movss xmm0, dword ptr [esp+0x18]
    LoadSS(c, 1, R32(c.esp + 0xB4u));  // 002EAF53 movss xmm1, dword ptr [esp+0xB4]
    c.esp = c.esp + 0x4u;  // 002EAF5C add esp, 0x04
    ua = c.ebx; ub = 0x8u;
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EAF62 mulss xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002EAF66 subss xmm0, xmm1
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002EAF6A movss [esp+0x14], xmm0
    if (int32_t(ua) >= int32_t(ub)) goto loc_002EB5BC;  // 002EAF70 jnl 0x002EB5BC
    c.eax = 0u;  // 002EAF76 xor eax, eax
    if (int32_t(c.ebx) <= 0) goto loc_002EB014;  // 002EAF7A jle 0x002EB014
    LoadSS(c, 1, R32(c.esp + 0xA8u));  // 002EAF80 movss xmm1, dword ptr [esp+0xA8]
    LoadSS(c, 2, R32(c.esp + 0xA4u));  // 002EAF89 movss xmm2, dword ptr [esp+0xA4]
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 002EAF92 movss xmm0, dword ptr [esp+0xA0]
    c.ecx = c.esp + 0xF8u;  // 002EAF9B lea ecx, [esp+0xF8]
loc_002EAFA2:
    LoadSS(c, 4, R32(c.ecx - 0x8u));  // 002EAFA2 movss xmm4, dword ptr [ecx-0x08]
    LoadSS(c, 5, R32(c.ecx - 0x4u));  // 002EAFA7 movss xmm5, dword ptr [ecx-0x04]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 002EAFAC mulss xmm5, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002EAFB0 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002EAFB4 addss xmm4, xmm5
    c.xmm[5] = c.xmm[1];  // 002EAFB8 movaps xmm5, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.ecx));  // 002EAFBB mulss xmm5, [ecx]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002EAFBF addss xmm4, xmm5
    if (!(c.xmm[4].f[0] > F(0x83EE20u))) {  // 002EAFCA jnbe 0x002EAFD6
        c.eax = c.eax + 1u;  // 002EAFCC inc eax
        c.ecx = c.ecx + 0x10u;  // 002EAFCD add ecx, 0x10
        if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_002EAFA2;  // 002EAFD2 jl 0x002EAFA2
        goto loc_002EB02F;  // 002EAFD4 jmp 0x002EB02F
    }
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(c.edi);  // 002EAFD8 mov ecx, [edi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x10u));  // 002EAFDA addss xmm0, [ecx+0x10]
    W32(c.ecx + 0x10u, c.xmm[0].u[0]);  // 002EAFDF movss [ecx+0x10], xmm0
    c.ecx = R32(c.edi);  // 002EAFE4 mov ecx, [edi]
    LoadSS(c, 0, R32(c.ecx + 0x14u));  // 002EAFE6 movss xmm0, dword ptr [ecx+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xA4u));  // 002EAFEB addss xmm0, [esp+0xA4]
    W32(c.ecx + 0x14u, c.xmm[0].u[0]);  // 002EAFF4 movss [ecx+0x14], xmm0
    c.ecx = R32(c.edi);  // 002EAFF9 mov ecx, [edi]
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 002EAFFB movss xmm0, dword ptr [ecx+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xA8u));  // 002EB000 addss xmm0, [esp+0xA8]
    W32(c.ecx + 0x18u, c.xmm[0].u[0]);  // 002EB009 movss [ecx+0x18], xmm0
    if (int32_t(ua) < int32_t(ub)) goto loc_002EB521;  // 002EB00E jl 0x002EB521
loc_002EB014:
    LoadSS(c, 1, R32(c.esp + 0xA8u));  // 002EB014 movss xmm1, dword ptr [esp+0xA8]
    LoadSS(c, 2, R32(c.esp + 0xA4u));  // 002EB01D movss xmm2, dword ptr [esp+0xA4]
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 002EB026 movss xmm0, dword ptr [esp+0xA0]
loc_002EB02F:
    W32(c.esi - 0x4u, c.xmm[0].u[0]);  // 002EB02F movss [esi-0x04], xmm0
    W32(c.esi, c.xmm[2].u[0]);  // 002EB034 movss [esi], xmm2
    W32(c.esi + 0x4u, c.xmm[1].u[0]);  // 002EB038 movss [esi+0x04], xmm1
    c.esi = c.esi + 0x10u;  // 002EB03D add esi, 0x10
    c.ebx = c.ebx + 1u;  // 002EB040 inc ebx
    W32(c.esp + 0x18u, c.esi);  // 002EB041 mov [esp+0x18], esi
    c.esi = 0u;  // 002EB045 xor esi, esi
    ua = c.ebx;
    W32(c.esp + 0x44u, c.ebx);  // 002EB049 mov [esp+0x44], ebx
    W32(c.esp + 0x10u, c.esi);  // 002EB04D mov [esp+0x10], esi
    if (int32_t(ua) <= 0) goto loc_002EB51D;  // 002EB051 jle 0x002EB51D
    c.ecx = R32(c.edi);  // 002EB057 mov ecx, [edi]
    c.eax = c.esp + 0xF4u;  // 002EB059 lea eax, [esp+0xF4]
loc_002EB060:
    x87_push(c, double(F(c.eax + 0x4u)));  // 002EB060 fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.ecx + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EB063 fmul [ecx+0x18]
    x87_push(c, double(F(c.eax + 0xFFFFFFFCu)));  // 002EB066 fld [eax-0x04]
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EB069 fmul [ecx+0x10]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002EB06C faddp st1, st0
    x87_push(c, double(F(c.eax)));  // 002EB06E fld [eax]
    { uint32_t ea = (uint32_t)(c.ecx + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EB070 fmul [ecx+0x14]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002EB073 faddp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002EB075 fst [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83F1B0u); x87_push(c, kernel::G<double>(ea)); }  // 002EB079 fld [0x0083F1B0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002EB07F fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002EB081 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002EB083 fstp st0
    if (da >= db) {  // 002EB085 jb 0x002EB098
        c.esi = c.esi + 1u;  // 002EB087 inc esi
        c.eax = c.eax + 0x10u;  // 002EB088 add eax, 0x10
        if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_002EB060;  // 002EB08D jl 0x002EB060
        W32(c.esp + 0x10u, c.esi);  // 002EB08F mov [esp+0x10], esi
        goto loc_002EB51D;  // 002EB093 jmp 0x002EB51D
    }
    c.xmm[0] = c.xmm[3];  // 002EB098 movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xCu);  // 002EB09B subss xmm0, [esp+0x0C]
    fa = c.xmm[0].f[0]; fb = F(0x960000u);
    W32(c.esp + 0x10u, c.esi);  // 002EB0A8 mov [esp+0x10], esi
    if (fa > fb) {  // 002EB0AC jbe 0x002EB0B6
        W32(0x960000u, c.xmm[0].u[0]);  // 002EB0AE movss [0x00960000], xmm0
    }
    c.ecx = R32(c.edi);  // 002EB0B6 mov ecx, [edi]
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 002EB0B8 movss xmm0, dword ptr [ecx+0x18]
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 002EB0BD movss xmm1, dword ptr [ecx+0x10]
    c.eax = c.esi;  // 002EB0C2 mov eax, esi
    c.eax = c.eax << 4u;  // 002EB0C4 shl eax, 0x04
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + c.eax * 1 + 0xF0u));  // 002EB0C7 mulss xmm1, [esp+eax*1+0xF0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + c.eax * 1 + 0xF8u));  // 002EB0D0 mulss xmm0, [esp+eax*1+0xF8]
    c.edx = c.esp + c.eax * 1 + 0xF0u;  // 002EB0D9 lea edx, [esp+eax*1+0xF0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EB0E0 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 002EB0E4 movss xmm1, dword ptr [ecx+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x4u));  // 002EB0E9 mulss xmm1, [edx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EB0EE addss xmm0, xmm1
    if (c.xmm[3].f[0] > c.xmm[0].f[0]) {  // 002EB0F5 jbe 0x002EB101
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1BCu));  // 002EB0F7 mulss xmm0, [0x0083F1BC]
        goto loc_002EB109;  // 002EB0FF jmp 0x002EB109
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1B8u));  // 002EB101 mulss xmm0, [0x0083F1B8]
loc_002EB109:
    LoadSS(c, 2, R32(c.edx));  // 002EB109 movss xmm2, dword ptr [edx]
    LoadSS(c, 1, R32(c.ecx + 0x10u));  // 002EB10D movss xmm1, dword ptr [ecx+0x10]
    LoadSS(c, 4, R32(c.edx + 0x8u));  // 002EB112 movss xmm4, dword ptr [edx+0x08]
    LoadSS(c, 6, R32(c.esp + 0x20u));  // 002EB117 movss xmm6, dword ptr [esp+0x20]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002EB11D mulss xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002EB121 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.edx + 0x4u));  // 002EB124 mulss xmm3, [edx+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002EB129 subss xmm1, xmm2
    LoadSS(c, 2, R32(c.ecx + 0x14u));  // 002EB12D movss xmm2, dword ptr [ecx+0x14]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002EB132 mulss xmm4, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 002EB136 subss xmm2, xmm3
    LoadSS(c, 3, R32(c.ecx + 0x18u));  // 002EB13A movss xmm3, dword ptr [ecx+0x18]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 002EB13F subss xmm3, xmm4
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 002EB143 movss xmm4, dword ptr [esp+0x24]
    c.xmm[0] = c.xmm[6];  // 002EB149 movaps xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx));  // 002EB14C mulss xmm0, [edx]
    c.xmm[5] = c.xmm[4];  // 002EB150 movaps xmm5, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.edx + 0x4u));  // 002EB153 mulss xmm5, [edx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002EB158 addss xmm0, xmm5
    LoadSS(c, 5, R32(c.esp + 0x28u));  // 002EB15C movss xmm5, dword ptr [esp+0x28]
    c.xmm[7] = c.xmm[5];  // 002EB162 movaps xmm7, xmm5
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.edx + 0x8u));  // 002EB165 mulss xmm7, [edx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002EB16A addss xmm0, xmm7
    c.xmm[7] = X86Xmm{};  // 002EB16E xorps xmm7, xmm7
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002EB174 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 002EB17A movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[3].u[0]);  // 002EB180 movss [esp+0x38], xmm3
    if (fa > fb) {  // 002EB186 jbe 0x002EB192
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1BCu));  // 002EB188 mulss xmm0, [0x0083F1BC]
        goto loc_002EB19A;  // 002EB190 jmp 0x002EB19A
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1B8u));  // 002EB192 mulss xmm0, [0x0083F1B8]
loc_002EB19A:
    c.xmm[7] = c.xmm[0];  // 002EB19A movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.edx));  // 002EB19D mulss xmm7, [edx]
    c.ecx = c.esp + c.eax * 1 + 0xF4u;  // 002EB1A1 lea ecx, [esp+eax*1+0xF4]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 002EB1A8 subss xmm6, xmm7
    c.xmm[7] = c.xmm[0];  // 002EB1AC movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.edx + 0x4u));  // 002EB1AF mulss xmm7, [edx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x8u));  // 002EB1B4 mulss xmm0, [edx+0x08]
    c.eax = c.esp + c.eax * 1 + 0xF8u;  // 002EB1B9 lea eax, [esp+eax*1+0xF8]
    W32(c.esp + 0x48u, c.ecx);  // 002EB1C0 mov [esp+0x48], ecx
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 002EB1C4 subss xmm4, xmm7
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[0].f[0];  // 002EB1C8 subss xmm5, xmm0
    W32(c.esp + 0xCu, 0x0u);  // 002EB1CC mov dword ptr [esp+0x0C], 0x00
    W32(c.esp + 0x4Cu, c.eax);  // 002EB1D4 mov [esp+0x4C], eax
    c.ecx = c.esp + 0xF8u;  // 002EB1D8 lea ecx, [esp+0xF8]
loc_002EB1E0:
    if (R32(c.esp + 0xCu) == c.esi) goto loc_002EB4E2;  // 002EB1E4 jz 0x002EB4E2
    x87_push(c, double(F(c.esp + 0x30u)));  // 002EB1EA fld [esp+0x30]
    { uint32_t ea = (uint32_t)(c.ecx + 0xFFFFFFF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EB1EE fmul [ecx-0x08]
    x87_push(c, double(F(c.esp + 0x34u)));  // 002EB1F1 fld [esp+0x34]
    { uint32_t ea = (uint32_t)(c.ecx + 0xFFFFFFFCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EB1F5 fmul [ecx-0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002EB1F8 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x38u)));  // 002EB1FA fld [esp+0x38]
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EB1FE fmul [ecx]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002EB200 faddp st1, st0
    { uint32_t ea = (uint32_t)(0x83F1B0u); x87_push(c, kernel::G<double>(ea)); }  // 002EB202 fld [0x0083F1B0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002EB208 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002EB20A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002EB20C fstp st0
    if (da >= db) goto loc_002EB4E2;  // 002EB20E jnb 0x002EB4E2
    c.xmm[0] = c.xmm[1];  // 002EB214 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx - 0x8u));  // 002EB217 mulss xmm0, [ecx-0x08]
    c.xmm[7] = c.xmm[2];  // 002EB21C movaps xmm7, xmm2
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.ecx - 0x4u));  // 002EB21F mulss xmm7, [ecx-0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002EB224 addss xmm0, xmm7
    c.xmm[7] = c.xmm[3];  // 002EB228 movaps xmm7, xmm3
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.ecx));  // 002EB22B mulss xmm7, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002EB22F addss xmm0, xmm7
    c.xmm[7] = X86Xmm{};  // 002EB233 xorps xmm7, xmm7
    if (c.xmm[7].f[0] > c.xmm[0].f[0]) {  // 002EB239 jbe 0x002EB245
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1BCu));  // 002EB23B mulss xmm0, [0x0083F1BC]
        goto loc_002EB24D;  // 002EB243 jmp 0x002EB24D
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1B8u));  // 002EB245 mulss xmm0, [0x0083F1B8]
loc_002EB24D:
    c.xmm[7] = c.xmm[0];  // 002EB24D movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.ecx - 0x8u));  // 002EB250 mulss xmm7, [ecx-0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 002EB255 subss xmm1, xmm7
    LoadSS(c, 7, R32(c.ecx - 0x4u));  // 002EB259 movss xmm7, dword ptr [ecx-0x04]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 002EB25E mulss xmm7, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[7].f[0];  // 002EB262 subss xmm2, xmm7
    LoadSS(c, 7, R32(c.ecx));  // 002EB266 movss xmm7, dword ptr [ecx]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[0].f[0]);  // 002EB26A mulss xmm7, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[7].f[0];  // 002EB26E subss xmm3, xmm7
    c.xmm[0] = c.xmm[6];  // 002EB272 movaps xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx - 0x8u));  // 002EB275 mulss xmm0, [ecx-0x08]
    c.xmm[7] = c.xmm[4];  // 002EB27A movaps xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.ecx - 0x4u));  // 002EB27D mulss xmm7, [ecx-0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002EB282 addss xmm0, xmm7
    c.xmm[7] = c.xmm[5];  // 002EB286 movaps xmm7, xmm5
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.ecx));  // 002EB289 mulss xmm7, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002EB28D addss xmm0, xmm7
    c.xmm[7] = X86Xmm{};  // 002EB291 xorps xmm7, xmm7
    fa = c.xmm[7].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002EB297 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 002EB29D movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[3].u[0]);  // 002EB2A3 movss [esp+0x38], xmm3
    if (fa > fb) {  // 002EB2A9 jbe 0x002EB2B5
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1BCu));  // 002EB2AB mulss xmm0, [0x0083F1BC]
        goto loc_002EB2BD;  // 002EB2B3 jmp 0x002EB2BD
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1B8u));  // 002EB2B5 mulss xmm0, [0x0083F1B8]
loc_002EB2BD:
    c.eax = R32(c.esp + 0x48u);  // 002EB2BD mov eax, [esp+0x48]
    c.xmm[7] = c.xmm[0];  // 002EB2C1 movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.ecx - 0x8u));  // 002EB2C4 mulss xmm7, [ecx-0x08]
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[7].f[0];  // 002EB2C9 subss xmm6, xmm7
    c.xmm[7] = c.xmm[0];  // 002EB2CD movaps xmm7, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 002EB2D0 mulss xmm0, [ecx]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.ecx - 0x4u));  // 002EB2D4 mulss xmm7, [ecx-0x04]
    c.xmm[5].f[0] = c.xmm[5].f[0] - c.xmm[0].f[0];  // 002EB2D9 subss xmm5, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[7].f[0];  // 002EB2DD subss xmm4, xmm7
    c.xmm[0] = c.xmm[2];  // 002EB2E1 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 002EB2E4 mulss xmm0, [eax]
    c.eax = R32(c.esp + 0x4Cu);  // 002EB2E8 mov eax, [esp+0x4C]
    c.xmm[7] = c.xmm[3];  // 002EB2EC movaps xmm7, xmm3
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.eax));  // 002EB2EF mulss xmm7, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002EB2F3 addss xmm0, xmm7
    c.xmm[7] = c.xmm[1];  // 002EB2F7 movaps xmm7, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.edx));  // 002EB2FA mulss xmm7, [edx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002EB2FE addss xmm0, xmm7
    c.xmm[7] = X86Xmm{};  // 002EB302 xorps xmm7, xmm7
    if (c.xmm[0].f[0] >= c.xmm[7].f[0]) goto loc_002EB4E2;  // 002EB308 jnb 0x002EB4E2
    c.xmm[1] = M128(c.ecx + 0xFFFFFFF8u);  // 002EB30E movaps xmm1, [ecx-0x08]
    c.xmm[0] = M128(c.edx);  // 002EB312 movaps xmm0, [edx]
    c.xmm[2] = c.xmm[0];  // 002EB315 movaps xmm2, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xC9u);  // 002EB318 shufps xmm2, xmm0, 0xC9
    MulPs(c.xmm[2], c.xmm[1]);  // 002EB31C mulps xmm2, xmm1
    c.xmm[3] = c.xmm[1];  // 002EB31F movaps xmm3, xmm1
    ShufPs(c.xmm[3], c.xmm[1], 0xC9u);  // 002EB322 shufps xmm3, xmm1, 0xC9
    MulPs(c.xmm[0], c.xmm[3]);  // 002EB326 mulps xmm0, xmm3
    SubPs(c.xmm[0], c.xmm[2]);  // 002EB329 subps xmm0, xmm2
    c.xmm[1] = c.xmm[0];  // 002EB32C movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0xC9u);  // 002EB32F shufps xmm1, xmm0, 0xC9
    c.xmm[0] = c.xmm[1];  // 002EB333 movaps xmm0, xmm1
    MulPs(c.xmm[0], c.xmm[1]);  // 002EB336 mulps xmm0, xmm1
    c.xmm[2] = c.xmm[0];  // 002EB339 movaps xmm2, xmm0
    c.xmm[3] = c.xmm[0];  // 002EB33C movaps xmm3, xmm0
    ShufPs(c.xmm[2], c.xmm[0], 0xAAu);  // 002EB33F shufps xmm2, xmm0, 0xAA
    ShufPs(c.xmm[3], c.xmm[0], 0x55u);  // 002EB343 shufps xmm3, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002EB347 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EB34B addss xmm0, xmm2
    fa = c.xmm[0].f[0]; fb = F(0x82E680u);
    M128(c.esp + 0x60u) = c.xmm[1];  // 002EB356 movaps [esp+0x60], xmm1
    M128(c.esp + 0x80u) = c.xmm[0];  // 002EB35B movaps [esp+0x80], xmm0
    if (!((fa < fb || fa > fb))) {  // 002EB363 jnz 0x002EB393
        c.eax = R32(c.esp + 0x80u);  // 002EB365 mov eax, [esp+0x80]
        W32(c.esp + 0x70u, c.eax);  // 002EB36C mov [esp+0x70], eax
        c.eax = R32(c.esp + 0x84u);  // 002EB370 mov eax, [esp+0x84]
        W32(c.esp + 0x74u, c.eax);  // 002EB377 mov [esp+0x74], eax
        c.eax = R32(c.esp + 0x88u);  // 002EB37B mov eax, [esp+0x88]
        W32(c.esp + 0x78u, c.eax);  // 002EB382 mov [esp+0x78], eax
        c.eax = R32(c.esp + 0x8Cu);  // 002EB386 mov eax, [esp+0x8C]
        W32(c.esp + 0x7Cu, c.eax);  // 002EB38D mov [esp+0x7C], eax
        goto loc_002EB3D7;  // 002EB391 jmp 0x002EB3D7
    }
    M128(c.esp + 0xE0u) = c.xmm[0];  // 002EB393 movaps [esp+0xE0], xmm0
    { float a = c.xmm[2].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[2].f[0] = 1.0f / std::sqrt(b); }  // 002EB39B rsqrtss xmm2, xmm0
    W32(c.esp + 0xE0u, c.xmm[2].u[0]);  // 002EB39F movss [esp+0xE0], xmm2
    c.xmm[2] = M128(c.esp + 0xE0u);  // 002EB3A8 movaps xmm2, [esp+0xE0]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EB3B0 mulss xmm0, xmm2
    c.xmm[3] = c.xmm[0];  // 002EB3B4 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002EB3B7 mulss xmm3, xmm2
    c.xmm[2] = M128(0x82E660u);  // 002EB3BB movaps xmm2, [0x0082E660]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 002EB3C2 subss xmm2, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002EB3C6 mulss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x82E670u));  // 002EB3CA mulss xmm2, [0x0082E670]
    M128(c.esp + 0x70u) = c.xmm[2];  // 002EB3D2 movaps [esp+0x70], xmm2
loc_002EB3D7:
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 002EB3D7 movss xmm0, dword ptr [esp+0x70]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[7].f[0]));  // 002EB3E0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002EB3E4 jnp 0x002EB3FD
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 002EB3E6 movss xmm0, xmm0
        ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002EB3EA shufps xmm0, xmm0, 0x00
        c.xmm[2] = c.xmm[0];  // 002EB3EE movaps xmm2, xmm0
        ShufPs(c.xmm[2], c.xmm[0], 0x00u);  // 002EB3F1 shufps xmm2, xmm0, 0x00
        DivPs(c.xmm[1], c.xmm[2]);  // 002EB3F5 divps xmm1, xmm2
        M128(c.esp + 0x60u) = c.xmm[1];  // 002EB3F8 movaps [esp+0x60], xmm1
    }
    c.eax = R32(c.edi);  // 002EB3FD mov eax, [edi]
    LoadSS(c, 4, R32(c.esp + 0x64u));  // 002EB3FF movss xmm4, dword ptr [esp+0x64]
    LoadSS(c, 5, R32(c.esp + 0x68u));  // 002EB405 movss xmm5, dword ptr [esp+0x68]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002EB40B movss xmm0, dword ptr [eax+0x14]
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002EB410 movss xmm1, dword ptr [eax+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002EB415 mulss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002EB419 mulss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EB41D addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 002EB421 movss xmm1, dword ptr [esp+0x60]
    c.xmm[2] = c.xmm[1];  // 002EB427 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x10u));  // 002EB42A mulss xmm2, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EB42F addss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EB433 mulss xmm1, xmm0
    c.xmm[2] = c.xmm[4];  // 002EB437 movaps xmm2, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002EB43A mulss xmm2, xmm0
    c.xmm[3] = c.xmm[5];  // 002EB43E movaps xmm3, xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002EB441 mulss xmm3, xmm0
    c.xmm[0] = c.xmm[4];  // 002EB445 movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 002EB448 mulss xmm0, [esp+0x24]
    c.xmm[6] = c.xmm[5];  // 002EB44E movaps xmm6, xmm5
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x28u));  // 002EB451 mulss xmm6, [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002EB457 addss xmm0, xmm6
    LoadSS(c, 6, R32(c.esp + 0x60u));  // 002EB45B movss xmm6, dword ptr [esp+0x60]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x20u));  // 002EB461 mulss xmm6, [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002EB467 addss xmm0, xmm6
    LoadSS(c, 6, R32(c.esp + 0x60u));  // 002EB46B movss xmm6, dword ptr [esp+0x60]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002EB471 movss [esp+0x30], xmm1
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 002EB477 movss [esp+0x34], xmm2
    W32(c.esp + 0x38u, c.xmm[3].u[0]);  // 002EB47D movss [esp+0x38], xmm3
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 002EB483 mulss xmm6, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002EB487 mulss xmm4, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 002EB48B mulss xmm5, xmm0
    c.eax = 0u;  // 002EB48F xor eax, eax
    c.esi = c.esp + 0xF8u;  // 002EB491 lea esi, [esp+0xF8]
loc_002EB498:
    if (c.eax == R32(c.esp + 0x10u)) goto loc_002EB4D2;  // 002EB49C jz 0x002EB4D2
    if (c.eax == R32(c.esp + 0xCu)) goto loc_002EB4D2;  // 002EB4A2 jz 0x002EB4D2
    LoadSS(c, 0, R32(c.esi - 0x8u));  // 002EB4A4 movss xmm0, dword ptr [esi-0x08]
    LoadSS(c, 7, R32(c.esi - 0x4u));  // 002EB4A9 movss xmm7, dword ptr [esi-0x04]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 002EB4AE mulss xmm7, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EB4B2 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002EB4B6 addss xmm0, xmm7
    c.xmm[7] = c.xmm[3];  // 002EB4BA movaps xmm7, xmm3
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esi));  // 002EB4BD mulss xmm7, [esi]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002EB4C1 addss xmm0, xmm7
    if (!(c.xmm[0].f[0] >= F(0x83EBF8u))) goto loc_002EB5DD;  // 002EB4CC jb 0x002EB5DD
loc_002EB4D2:
    c.ebx = R32(c.esp + 0x44u);  // 002EB4D2 mov ebx, [esp+0x44]
    c.eax = c.eax + 1u;  // 002EB4D6 inc eax
    c.esi = c.esi + 0x10u;  // 002EB4D7 add esi, 0x10
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_002EB498;  // 002EB4DC jl 0x002EB498
    c.esi = R32(c.esp + 0x10u);  // 002EB4DE mov esi, [esp+0x10]
loc_002EB4E2:
    c.eax = R32(c.esp + 0xCu);  // 002EB4E2 mov eax, [esp+0x0C]
    c.eax = c.eax + 1u;  // 002EB4E6 inc eax
    c.ecx = c.ecx + 0x10u;  // 002EB4E7 add ecx, 0x10
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0xCu, c.eax);  // 002EB4EC mov [esp+0x0C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002EB1E0;  // 002EB4F0 jl 0x002EB1E0
    c.eax = R32(c.edi);  // 002EB4F6 mov eax, [edi]
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 002EB4F8 movss [eax+0x10], xmm1
    c.ecx = R32(c.edi);  // 002EB4FD mov ecx, [edi]
    W32(c.ecx + 0x14u, c.xmm[2].u[0]);  // 002EB4FF movss [ecx+0x14], xmm2
    c.edx = R32(c.edi);  // 002EB504 mov edx, [edi]
    W32(c.edx + 0x18u, c.xmm[3].u[0]);  // 002EB506 movss [edx+0x18], xmm3
    W32(c.esp + 0x20u, c.xmm[6].u[0]);  // 002EB50B movss [esp+0x20], xmm6
    W32(c.esp + 0x24u, c.xmm[4].u[0]);  // 002EB511 movss [esp+0x24], xmm4
    W32(c.esp + 0x28u, c.xmm[5].u[0]);  // 002EB517 movss [esp+0x28], xmm5
loc_002EB51D:
    c.esi = R32(c.esp + 0x18u);  // 002EB51D mov esi, [esp+0x18]
loc_002EB521:
    c.eax = R32(c.esp + 0x1Cu);  // 002EB521 mov eax, [esp+0x1C]
    c.eax = c.eax + 1u;  // 002EB525 inc eax
    ua = c.eax; ub = 0x4u;
    W32(c.esp + 0x1Cu, c.eax);  // 002EB529 mov [esp+0x1C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002EAE50;  // 002EB52D jl 0x002EAE50
loc_002EB533:
    c.eax = R32(c.ebp + 0x8u);  // 002EB533 mov eax, [ebp+0x08]
    if (c.eax != 0) {  // 002EB538 jz 0x002EB561
        c.edx = R32(c.edi);  // 002EB53A mov edx, [edi]
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 002EB53C movss xmm0, dword ptr [esp+0x20]
        W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 002EB542 movss [edx+0x10], xmm0
        c.eax = R32(c.edi);  // 002EB547 mov eax, [edi]
        LoadSS(c, 0, R32(c.esp + 0x24u));  // 002EB549 movss xmm0, dword ptr [esp+0x24]
        W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002EB54F movss [eax+0x14], xmm0
        c.ecx = R32(c.edi);  // 002EB554 mov ecx, [edi]
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 002EB556 movss xmm0, dword ptr [esp+0x28]
        W32(c.ecx + 0x18u, c.xmm[0].u[0]);  // 002EB55C movss [ecx+0x18], xmm0
    }
    c.eax = R32(c.edi);  // 002EB561 mov eax, [edi]
    c.ecx = R32(c.eax + 0x30u);  // 002EB563 mov ecx, [eax+0x30]
    if (c.ecx != 0) {  // 002EB568 jz 0x002EB58F
        LoadSS(c, 0, R32(c.esp + 0x50u));  // 002EB56A movss xmm0, dword ptr [esp+0x50]
        W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 002EB570 movss [eax+0x10], xmm0
        c.edx = R32(c.edi);  // 002EB575 mov edx, [edi]
        LoadSS(c, 0, R32(c.esp + 0x54u));  // 002EB577 movss xmm0, dword ptr [esp+0x54]
        W32(c.edx + 0x14u, c.xmm[0].u[0]);  // 002EB57D movss [edx+0x14], xmm0
        c.eax = R32(c.edi);  // 002EB582 mov eax, [edi]
        LoadSS(c, 0, R32(c.esp + 0x58u));  // 002EB584 movss xmm0, dword ptr [esp+0x58]
        W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002EB58A movss [eax+0x18], xmm0
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 002EB58F mov ecx, [esp+0x1C]
    c.eax = 0u;  // 002EB593 xor eax, eax
    SetLow8(c.eax, (c.ecx != 0) ? 1u : 0u);  // 002EB597 setnz al
    c.edi = Pop(c);  // 002EB59A pop edi
    c.esi = Pop(c);  // 002EB59B pop esi
    c.ebx = Pop(c);  // 002EB59C pop ebx
    c.esp = c.ebp;  // 002EB59D mov esp, ebp
    c.ebp = Pop(c);  // 002EB59F pop ebp
    return Ret(c);  // 002EB5A0 ret
loc_002EB5A1:
    c.eax = R32(0x92EFF4u);  // 002EB5A1 mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002EB5A6 mov ecx, [eax]
    c.xmm[0] = X86Xmm{};  // 002EB5A8 xorps xmm0, xmm0
    W32(c.ecx + 0x18u, c.xmm[0].u[0]);  // 002EB5AB movss [ecx+0x18], xmm0
    c.eax = 0x1u;  // 002EB5B0 mov eax, 0x01
    c.edi = Pop(c);  // 002EB5B5 pop edi
    c.esi = Pop(c);  // 002EB5B6 pop esi
    c.ebx = Pop(c);  // 002EB5B7 pop ebx
    c.esp = c.ebp;  // 002EB5B8 mov esp, ebp
    c.ebp = Pop(c);  // 002EB5BA pop ebp
    return Ret(c);  // 002EB5BB ret
loc_002EB5BC:
    c.edx = R32(c.edi);  // 002EB5BC mov edx, [edi]
    W32(c.edx + 0x18u, c.xmm[3].u[0]);  // 002EB5BE movss [edx+0x18], xmm3
    c.eax = R32(c.edi);  // 002EB5C3 mov eax, [edi]
    W32(c.eax + 0x14u, c.xmm[3].u[0]);  // 002EB5C5 movss [eax+0x14], xmm3
    c.ecx = R32(c.edi);  // 002EB5CA mov ecx, [edi]
    W32(c.ecx + 0x10u, c.xmm[3].u[0]);  // 002EB5CC movss [ecx+0x10], xmm3
    c.eax = 0x1u;  // 002EB5D1 mov eax, 0x01
    c.edi = Pop(c);  // 002EB5D6 pop edi
    c.esi = Pop(c);  // 002EB5D7 pop esi
    c.ebx = Pop(c);  // 002EB5D8 pop ebx
    c.esp = c.ebp;  // 002EB5D9 mov esp, ebp
    c.ebp = Pop(c);  // 002EB5DB pop ebp
    return Ret(c);  // 002EB5DC ret
loc_002EB5DD:
    c.edx = R32(c.edi);  // 002EB5DD mov edx, [edi]
    c.xmm[0] = X86Xmm{};  // 002EB5DF xorps xmm0, xmm0
    W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 002EB5E2 movss [edx+0x18], xmm0
    c.eax = R32(c.edi);  // 002EB5E7 mov eax, [edi]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002EB5E9 movss [eax+0x14], xmm0
    c.ecx = R32(c.edi);  // 002EB5EE mov ecx, [edi]
    c.edi = Pop(c);  // 002EB5F0 pop edi
    c.esi = Pop(c);  // 002EB5F1 pop esi
    W32(c.ecx + 0x10u, c.xmm[0].u[0]);  // 002EB5F2 movss [ecx+0x10], xmm0
    c.eax = 0x1u;  // 002EB5F7 mov eax, 0x01
    c.ebx = Pop(c);  // 002EB5FC pop ebx
    c.esp = c.ebp;  // 002EB5FD mov esp, ebp
    c.ebp = Pop(c);  // 002EB5FF pop ebp
    return Ret(c);  // 002EB600 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002B4CB0) { decomp::exact::PM_CancelWeaponStateToIdle(ctx); }
DECOMP_FUNC(002B54C0) { decomp::exact::PM_SetSlotWeapon(ctx); }
DECOMP_FUNC(002B6A70) { decomp::exact::BG_FindItem(ctx); }
DECOMP_FUNC(002AC840) { decomp::exact::PM_UpdateAimDownSightFrac(ctx); }
DECOMP_FUNC(002B4A30) { decomp::exact::PM_FinishWeaponState(ctx); }
DECOMP_FUNC(002B4AB0) { decomp::exact::PM_FinishWeaponState_002B4AB0(ctx); }
DECOMP_FUNC(002B4B30) { decomp::exact::PM_FinishWeaponState_002B4B30(ctx); }
DECOMP_FUNC(002B4BB0) { decomp::exact::PM_SetLegsAnimIfChanged(ctx); }
DECOMP_FUNC(002B4BF0) { decomp::exact::BG_GetWeaponField6EC(ctx); }
DECOMP_FUNC(002B4C00) { decomp::exact::BG_GetWeaponField598(ctx); }
DECOMP_FUNC(002B4C10) { decomp::exact::BG_GetWeaponField5A0(ctx); }
DECOMP_FUNC(002B4C20) { decomp::exact::PM_CancelWeaponState(ctx); }
DECOMP_FUNC(002B4F90) { decomp::exact::BG_GetWeaponSpreadRadians(ctx); }
DECOMP_FUNC(002B57F0) { decomp::exact::BG_GetWeaponField6DC(ctx); }
DECOMP_FUNC(002B5800) { decomp::exact::BG_FindWeaponByName(ctx); }
DECOMP_FUNC(002B5920) { decomp::exact::BG_SetupClipIndices(ctx); }
DECOMP_FUNC(002B5A70) { decomp::exact::BG_SetupSharedAmmoCaps(ctx); }
DECOMP_FUNC(002B5C40) { decomp::exact::BG_SetupAmmoIndices(ctx); }
DECOMP_FUNC(002B5FC0) { decomp::exact::PM_LandEventForSurface(ctx); }
DECOMP_FUNC(002B5FE0) { decomp::exact::PM_RunStepEventForSurface(ctx); }
DECOMP_FUNC(002B6000) { decomp::exact::PM_WalkStepEventForSurface(ctx); }
DECOMP_FUNC(002B6020) { decomp::exact::PM_FootstepEventForSurface(ctx); }
DECOMP_FUNC(002B60A0) { decomp::exact::PM_WalkCmdScale(ctx); }
DECOMP_FUNC(002E27D0) { decomp::exact::PM_CheckAimDownSight(ctx); }
DECOMP_FUNC(002E2A30) { decomp::exact::PM_ProneUndoBlockedMove(ctx); }
DECOMP_FUNC(002E5530) { decomp::exact::PM_UpdateViewAngles(ctx); }
DECOMP_FUNC(002EAC90) { decomp::exact::PM_SlideMove(ctx); }
