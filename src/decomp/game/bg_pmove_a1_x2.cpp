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

// BG_GetSharedAmmoCap (002ACB90): the shared ammo cap of group eax (0x934A68) (in: EAX)
void BG_GetSharedAmmoCap(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x934A68u);  // 002ACB90 mov eax, [eax*4+0x934A68]
    return Ret(c);  // 002ACB97 ret
}

// BG_GetMaxAmmo (002ACBC0): the most ammo of weapon eax (0x929818) (in: EAX)
void BG_GetMaxAmmo(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x929818u);  // 002ACBC0 mov eax, [eax*4+0x929818]
    return Ret(c);  // 002ACBC7 ret
}

// BG_SetupWeaponItems (002ACDB0): each weapon's item set up (in: ECX, EDX)
void BG_SetupWeaponItems(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002ACDB0 push ecx
    c.ecx = R32(0x95F4D4u);  // 002ACDB1 mov ecx, [0x0095F4D4]
    Push(c, c.ebx);  // 002ACDB7 push ebx
    Push(c, c.ebp);  // 002ACDB8 push ebp
    c.ebx = 0x1u;  // 002ACDB9 mov ebx, 0x01
    ua = c.ecx; ub = c.ebx;
    Push(c, c.esi);  // 002ACDC0 push esi
    Push(c, c.edi);  // 002ACDC1 push edi
    c.eax = 0x96BD44u;  // 002ACDC2 mov eax, 0x96BD44
    if (int32_t(ua) < int32_t(ub)) goto loc_002ACE92;  // 002ACDC7 jl 0x002ACE92
    // 002ACDCD lea ecx, [ecx] (filler)
loc_002ACDD0:
    c.ecx = R32(0x95F4D8u);  // 002ACDD0 mov ecx, [0x0095F4D8]
    c.ecx = R32(c.ecx + c.ebx * 4);  // 002ACDD6 mov ecx, [ecx+ebx*4]
    c.edi = R32(c.ecx + 0x578u);  // 002ACDD9 mov edi, [ecx+0x578]
    c.esi = 0u;  // 002ACDDF xor esi, esi
    ua = c.edi;
    W32(c.eax + 0x4u, c.edi);  // 002ACDE3 mov [eax+0x04], edi
    if (ua == 0) goto loc_002ACE16;  // 002ACDE6 jz 0x002ACE16
    SetLow8(c.edx, uint32_t(R8(c.edi)));  // 002ACDE8 mov dl, byte ptr [edi]
    if ((c.edx & 0xFF) == 0) goto loc_002ACE16;  // 002ACDEC jz 0x002ACE16
    // 002ACDEE mov edi, edi (filler)
loc_002ACDF0:
    if (int8_t((c.edx & 0xFF)) < int8_t(0x41u)) goto loc_002ACDFD;  // 002ACDF3 jl 0x002ACDFD
    if (int8_t((c.edx & 0xFF)) > int8_t(0x5Au)) goto loc_002ACDFD;  // 002ACDF8 jnle 0x002ACDFD
    SetLow8(c.edx, (c.edx & 0xFF) + 0x20u);  // 002ACDFA add dl, 0x20
loc_002ACDFD:
    c.ebp = c.esi;  // 002ACDFD mov ebp, esi
    c.ebp = c.ebp >> 27u;  // 002ACDFF shr ebp, 0x1B
    c.esi = c.esi << 5u;  // 002ACE02 shl esi, 0x05
    c.ebp = c.ebp | c.esi;  // 002ACE05 or ebp, esi
    c.edx = uint32_t(int32_t(int8_t((c.edx & 0xFF))));  // 002ACE07 movsx edx, dl
    c.ebp = c.ebp ^ c.edx;  // 002ACE0A xor ebp, edx
    SetLow8(c.edx, uint32_t(R8(c.edi + 0x1u)));  // 002ACE0C mov dl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 002ACE0F inc edi
    ua = (c.edx & 0xFF);
    c.esi = c.ebp;  // 002ACE12 mov esi, ebp
    if (ua != 0) goto loc_002ACDF0;  // 002ACE14 jnz 0x002ACDF0
loc_002ACE16:
    W32(c.eax, c.esi);  // 002ACE16 mov [eax], esi
    c.edx = R32(c.ecx + 0x580u);  // 002ACE18 mov edx, [ecx+0x580]
    if (c.edx != 0) {  // 002ACE20 jz 0x002ACE27
        if (uint32_t(R8(c.edx)) != 0x0u) goto loc_002ACE2D;  // 002ACE25 jnz 0x002ACE2D
    }
    c.edx = R32(c.ecx + 0x57Cu);  // 002ACE27 mov edx, [ecx+0x57C]
loc_002ACE2D:
    W32(c.eax + 0xCu, c.edx);  // 002ACE2D mov [eax+0x0C], edx
    W32(c.eax + 0x10u, 0x0u);  // 002ACE30 mov dword ptr [eax+0x10], 0x00
    c.edx = R32(c.ecx + 0x584u);  // 002ACE37 mov edx, [ecx+0x584]
    W32(c.eax + 0x14u, c.edx);  // 002ACE3D mov [eax+0x14], edx
    c.edx = R32(c.ecx + 0x58Cu);  // 002ACE40 mov edx, [ecx+0x58C]
    W32(c.eax + 0x18u, c.edx);  // 002ACE46 mov [eax+0x18], edx
    c.edx = R32(c.ecx + 0xCu);  // 002ACE49 mov edx, [ecx+0x0C]
    W32(c.eax + 0x1Cu, c.edx);  // 002ACE4C mov [eax+0x1C], edx
    c.edx = R32(c.ecx + 0x590u);  // 002ACE4F mov edx, [ecx+0x590]
    W32(c.eax + 0x28u, c.ebx);  // 002ACE55 mov [eax+0x28], ebx
    W32(c.eax + 0x20u, c.edx);  // 002ACE58 mov [eax+0x20], edx
    W32(c.eax + 0x24u, 0x1u);  // 002ACE5B mov dword ptr [eax+0x24], 0x01
    c.edx = R32(c.ecx + 0x598u);  // 002ACE62 mov edx, [ecx+0x598]
    W32(c.eax + 0x2Cu, c.edx);  // 002ACE68 mov [eax+0x2C], edx
    c.ecx = R32(c.ecx + 0x5A0u);  // 002ACE6B mov ecx, [ecx+0x5A0]
    W32(c.eax + 0x30u, c.ecx);  // 002ACE71 mov [eax+0x30], ecx
    c.ecx = R32(0x95F4D4u);  // 002ACE74 mov ecx, [0x0095F4D4]
    c.ebx = c.ebx + 1u;  // 002ACE7A inc ebx
    c.eax = c.eax + 0x34u;  // 002ACE7B add eax, 0x34
    if (int32_t(c.ebx) <= int32_t(c.ecx)) goto loc_002ACDD0;  // 002ACE80 jle 0x002ACDD0
    if (int32_t(c.ebx) >= int32_t(0x88u)) goto loc_002ACF44;  // 002ACE8C jnl 0x002ACF44
loc_002ACE92:
    c.esi = c.eax + 0x28u;  // 002ACE92 lea esi, [eax+0x28]
    c.eax = 0x88u;  // 002ACE95 mov eax, 0x88
    c.eax = c.eax - c.ebx;  // 002ACE9A sub eax, ebx
    W32(c.esp + 0x10u, c.eax);  // 002ACE9C mov [esp+0x10], eax
loc_002ACEA0:
    if (R32(c.esi - 0x4u) != 0x2u) goto loc_002ACF32;  // 002ACEA4 jnz 0x002ACF32
    c.eax = R32(0x95F4D4u);  // 002ACEAA mov eax, [0x0095F4D4]
    c.ebx = 0x1u;  // 002ACEAF mov ebx, 0x01
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_002ACF0C;  // 002ACEB6 jl 0x002ACF0C
    goto loc_002ACEC0;  // 002ACEB8 jmp 0x002ACEC0
loc_002ACEC0:
    c.edx = R32(0x95F4D8u);  // 002ACEC0 mov edx, [0x0095F4D8]
    c.edi = R32(c.edx + c.ebx * 4);  // 002ACEC6 mov edi, [edx+ebx*4]
    c.ecx = R32(c.edi + 0x8u);  // 002ACEC9 mov ecx, [edi+0x08]
    c.eax = c.ecx;  // 002ACECC mov eax, ecx
    c.ebp = c.eax + 0x1u;  // 002ACECE lea ebp, [eax+0x01]
loc_002ACED1:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002ACED1 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002ACED3 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_002ACED1;  // 002ACED6 jnz 0x002ACED1
    c.edx = R32(c.esi - 0xCu);  // 002ACED8 mov edx, [esi-0x0C]
    c.eax = c.eax - c.ebp;  // 002ACEDB sub eax, ebp
    Push(c, c.eax);  // 002ACEDD push eax
    Push(c, c.ecx);  // 002ACEDE push ecx
    Push(c, c.edx);  // 002ACEDF push edx
    CallAt(c, 0x000441C0, 0x002ACEE5);  // 002ACEE0 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002ACEE5 add esp, 0x0C
    if (c.eax != 0) {  // 002ACEEA jz 0x002ACEF8
        c.eax = R32(0x95F4D4u);  // 002ACEEC mov eax, [0x0095F4D4]
        c.ebx = c.ebx + 1u;  // 002ACEF1 inc ebx
        if (int32_t(c.ebx) <= int32_t(c.eax)) goto loc_002ACEC0;  // 002ACEF4 jle 0x002ACEC0
        goto loc_002ACF0C;  // 002ACEF6 jmp 0x002ACF0C
    }
    W32(c.esi, c.ebx);  // 002ACEF8 mov [esi], ebx
    c.eax = R32(c.edi + 0x598u);  // 002ACEFA mov eax, [edi+0x598]
    W32(c.esi + 0x4u, c.eax);  // 002ACF00 mov [esi+0x04], eax
    c.ecx = R32(c.edi + 0x5A0u);  // 002ACF03 mov ecx, [edi+0x5A0]
    W32(c.esi + 0x8u, c.ecx);  // 002ACF09 mov [esi+0x08], ecx
loc_002ACF0C:
    if (R32(c.esi) != 0xFFFFFFFFu) goto loc_002ACF32;  // 002ACF0F jnz 0x002ACF32
    c.edx = R32(0x95F4D8u);  // 002ACF11 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + 0x4u);  // 002ACF17 mov eax, [edx+0x04]
    W32(c.esi, 0x1u);  // 002ACF1A mov dword ptr [esi], 0x01
    c.ecx = R32(c.eax + 0x598u);  // 002ACF20 mov ecx, [eax+0x598]
    W32(c.esi + 0x4u, c.ecx);  // 002ACF26 mov [esi+0x04], ecx
    c.edx = R32(c.eax + 0x5A0u);  // 002ACF29 mov edx, [eax+0x5A0]
    W32(c.esi + 0x8u, c.edx);  // 002ACF2F mov [esi+0x08], edx
loc_002ACF32:
    c.eax = R32(c.esp + 0x10u);  // 002ACF32 mov eax, [esp+0x10]
    c.esi = c.esi + 0x34u;  // 002ACF36 add esi, 0x34
    c.eax = c.eax - 1u;  // 002ACF39 dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 002ACF3A mov [esp+0x10], eax
    if (ua != 0) goto loc_002ACEA0;  // 002ACF3E jnz 0x002ACEA0
loc_002ACF44:
    c.edi = Pop(c);  // 002ACF44 pop edi
    c.esi = Pop(c);  // 002ACF45 pop esi
    c.ebp = Pop(c);  // 002ACF46 pop ebp
    c.ebx = Pop(c);  // 002ACF47 pop ebx
    c.ecx = Pop(c);  // 002ACF48 pop ecx
    return Ret(c);  // 002ACF49 ret
}

// BG_SetupWeaponTransitionRates (002ACF50): each weapon's transition rates set up
void BG_SetupWeaponTransitionRates(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    LoadSS(c, 0, R32(0x83EB20u));  // 002ACF50 movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 1, R32(0x83EC20u));  // 002ACF58 movss xmm1, dword ptr [0x0083EC20]
    LoadSS(c, 2, R32(0x83EC1Cu));  // 002ACF60 movss xmm2, dword ptr [0x0083EC1C]
    Push(c, c.ebx);  // 002ACF68 push ebx
    c.ebx = R32(0x95F4D8u);  // 002ACF69 mov ebx, [0x0095F4D8]
    Push(c, c.ebp);  // 002ACF6F push ebp
    c.ebp = R32(0x95F4D4u);  // 002ACF70 mov ebp, [0x0095F4D4]
    ua = c.ebp; ub = 0x4u;
    Push(c, c.edi);  // 002ACF79 push edi
    c.edi = 0x1u;  // 002ACF7A mov edi, 0x01
    if (int32_t(ua) < int32_t(ub)) goto loc_002AD0E3;  // 002ACF7F jl 0x002AD0E3
    Push(c, c.esi);  // 002ACF85 push esi
    c.esi = c.ebp;  // 002ACF86 mov esi, ebp
    c.esi = c.esi >> 2u;  // 002ACF88 shr esi, 0x02
    c.edx = c.ebx + 0xCu;  // 002ACF8B lea edx, [ebx+0x0C]
    c.edi = c.esi * 4 + 0x1u;  // 002ACF8E lea edi, [esi*4+0x01]
loc_002ACF95:
    c.eax = R32(c.edx - 0x8u);  // 002ACF95 mov eax, [edx-0x08]
    c.ecx = R32(c.eax + 0x678u);  // 002ACF98 mov ecx, [eax+0x678]
    if (int32_t(c.ecx) > 0) {  // 002ACFA0 jle 0x002ACFB7
        c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002ACFA2 cvtsi2ss xmm3, ecx
        c.xmm[4] = c.xmm[0];  // 002ACFA6 movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 002ACFA9 divss xmm4, xmm3
        W32(c.eax + 0x868u, c.xmm[4].u[0]);  // 002ACFAD movss [eax+0x868], xmm4
        goto loc_002ACFBF;  // 002ACFB5 jmp 0x002ACFBF
    }
    W32(c.eax + 0x868u, c.xmm[1].u[0]);  // 002ACFB7 movss [eax+0x868], xmm1
loc_002ACFBF:
    c.ecx = R32(c.eax + 0x67Cu);  // 002ACFBF mov ecx, [eax+0x67C]
    if (int32_t(c.ecx) > 0) {  // 002ACFC7 jle 0x002ACFDE
        c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002ACFC9 cvtsi2ss xmm3, ecx
        c.xmm[4] = c.xmm[0];  // 002ACFCD movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 002ACFD0 divss xmm4, xmm3
        W32(c.eax + 0x86Cu, c.xmm[4].u[0]);  // 002ACFD4 movss [eax+0x86C], xmm4
        goto loc_002ACFE6;  // 002ACFDC jmp 0x002ACFE6
    }
    W32(c.eax + 0x86Cu, c.xmm[2].u[0]);  // 002ACFDE movss [eax+0x86C], xmm2
loc_002ACFE6:
    c.eax = R32(c.edx - 0x4u);  // 002ACFE6 mov eax, [edx-0x04]
    c.ecx = R32(c.eax + 0x678u);  // 002ACFE9 mov ecx, [eax+0x678]
    if (int32_t(c.ecx) > 0) {  // 002ACFF1 jle 0x002AD008
        c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002ACFF3 cvtsi2ss xmm3, ecx
        c.xmm[4] = c.xmm[0];  // 002ACFF7 movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 002ACFFA divss xmm4, xmm3
        W32(c.eax + 0x868u, c.xmm[4].u[0]);  // 002ACFFE movss [eax+0x868], xmm4
        goto loc_002AD010;  // 002AD006 jmp 0x002AD010
    }
    W32(c.eax + 0x868u, c.xmm[1].u[0]);  // 002AD008 movss [eax+0x868], xmm1
loc_002AD010:
    c.ecx = R32(c.eax + 0x67Cu);  // 002AD010 mov ecx, [eax+0x67C]
    if (int32_t(c.ecx) > 0) {  // 002AD018 jle 0x002AD02F
        c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002AD01A cvtsi2ss xmm3, ecx
        c.xmm[4] = c.xmm[0];  // 002AD01E movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 002AD021 divss xmm4, xmm3
        W32(c.eax + 0x86Cu, c.xmm[4].u[0]);  // 002AD025 movss [eax+0x86C], xmm4
        goto loc_002AD037;  // 002AD02D jmp 0x002AD037
    }
    W32(c.eax + 0x86Cu, c.xmm[2].u[0]);  // 002AD02F movss [eax+0x86C], xmm2
loc_002AD037:
    c.eax = R32(c.edx);  // 002AD037 mov eax, [edx]
    c.ecx = R32(c.eax + 0x678u);  // 002AD039 mov ecx, [eax+0x678]
    if (int32_t(c.ecx) > 0) {  // 002AD041 jle 0x002AD058
        c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002AD043 cvtsi2ss xmm3, ecx
        c.xmm[4] = c.xmm[0];  // 002AD047 movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 002AD04A divss xmm4, xmm3
        W32(c.eax + 0x868u, c.xmm[4].u[0]);  // 002AD04E movss [eax+0x868], xmm4
        goto loc_002AD060;  // 002AD056 jmp 0x002AD060
    }
    W32(c.eax + 0x868u, c.xmm[1].u[0]);  // 002AD058 movss [eax+0x868], xmm1
loc_002AD060:
    c.ecx = R32(c.eax + 0x67Cu);  // 002AD060 mov ecx, [eax+0x67C]
    if (int32_t(c.ecx) > 0) {  // 002AD068 jle 0x002AD07F
        c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002AD06A cvtsi2ss xmm3, ecx
        c.xmm[4] = c.xmm[0];  // 002AD06E movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 002AD071 divss xmm4, xmm3
        W32(c.eax + 0x86Cu, c.xmm[4].u[0]);  // 002AD075 movss [eax+0x86C], xmm4
        goto loc_002AD087;  // 002AD07D jmp 0x002AD087
    }
    W32(c.eax + 0x86Cu, c.xmm[2].u[0]);  // 002AD07F movss [eax+0x86C], xmm2
loc_002AD087:
    c.eax = R32(c.edx + 0x4u);  // 002AD087 mov eax, [edx+0x04]
    c.ecx = R32(c.eax + 0x678u);  // 002AD08A mov ecx, [eax+0x678]
    if (int32_t(c.ecx) > 0) {  // 002AD092 jle 0x002AD0A9
        c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002AD094 cvtsi2ss xmm3, ecx
        c.xmm[4] = c.xmm[0];  // 002AD098 movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 002AD09B divss xmm4, xmm3
        W32(c.eax + 0x868u, c.xmm[4].u[0]);  // 002AD09F movss [eax+0x868], xmm4
        goto loc_002AD0B1;  // 002AD0A7 jmp 0x002AD0B1
    }
    W32(c.eax + 0x868u, c.xmm[1].u[0]);  // 002AD0A9 movss [eax+0x868], xmm1
loc_002AD0B1:
    c.ecx = R32(c.eax + 0x67Cu);  // 002AD0B1 mov ecx, [eax+0x67C]
    if (int32_t(c.ecx) > 0) {  // 002AD0B9 jle 0x002AD0D0
        c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002AD0BB cvtsi2ss xmm3, ecx
        c.xmm[4] = c.xmm[0];  // 002AD0BF movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 002AD0C2 divss xmm4, xmm3
        W32(c.eax + 0x86Cu, c.xmm[4].u[0]);  // 002AD0C6 movss [eax+0x86C], xmm4
        goto loc_002AD0D8;  // 002AD0CE jmp 0x002AD0D8
    }
    W32(c.eax + 0x86Cu, c.xmm[2].u[0]);  // 002AD0D0 movss [eax+0x86C], xmm2
loc_002AD0D8:
    c.edx = c.edx + 0x10u;  // 002AD0D8 add edx, 0x10
    c.esi = c.esi - 1u;  // 002AD0DB dec esi
    if (c.esi != 0) goto loc_002ACF95;  // 002AD0DC jnz 0x002ACF95
    c.esi = Pop(c);  // 002AD0E2 pop esi
loc_002AD0E3:
    if (int32_t(c.edi) > int32_t(c.ebp)) goto loc_002AD146;  // 002AD0E5 jnle 0x002AD146
    goto loc_002AD0F0;  // 002AD0E7 jmp 0x002AD0F0
loc_002AD0F0:
    c.eax = R32(c.ebx + c.edi * 4);  // 002AD0F0 mov eax, [ebx+edi*4]
    c.ecx = R32(c.eax + 0x678u);  // 002AD0F3 mov ecx, [eax+0x678]
    if (int32_t(c.ecx) > 0) {  // 002AD0FB jle 0x002AD112
        c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002AD0FD cvtsi2ss xmm3, ecx
        c.xmm[4] = c.xmm[0];  // 002AD101 movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 002AD104 divss xmm4, xmm3
        W32(c.eax + 0x868u, c.xmm[4].u[0]);  // 002AD108 movss [eax+0x868], xmm4
        goto loc_002AD11A;  // 002AD110 jmp 0x002AD11A
    }
    W32(c.eax + 0x868u, c.xmm[1].u[0]);  // 002AD112 movss [eax+0x868], xmm1
loc_002AD11A:
    c.ecx = R32(c.eax + 0x67Cu);  // 002AD11A mov ecx, [eax+0x67C]
    if (int32_t(c.ecx) > 0) {  // 002AD122 jle 0x002AD139
        c.xmm[3].f[0] = float(int32_t(c.ecx));  // 002AD124 cvtsi2ss xmm3, ecx
        c.xmm[4] = c.xmm[0];  // 002AD128 movaps xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] / c.xmm[3].f[0];  // 002AD12B divss xmm4, xmm3
        W32(c.eax + 0x86Cu, c.xmm[4].u[0]);  // 002AD12F movss [eax+0x86C], xmm4
        goto loc_002AD141;  // 002AD137 jmp 0x002AD141
    }
    W32(c.eax + 0x86Cu, c.xmm[2].u[0]);  // 002AD139 movss [eax+0x86C], xmm2
loc_002AD141:
    c.edi = c.edi + 1u;  // 002AD141 inc edi
    if (int32_t(c.edi) <= int32_t(c.ebp)) goto loc_002AD0F0;  // 002AD144 jle 0x002AD0F0
loc_002AD146:
    c.edi = Pop(c);  // 002AD146 pop edi
    c.ebp = Pop(c);  // 002AD147 pop ebp
    c.ebx = Pop(c);  // 002AD148 pop ebx
    return Ret(c);  // 002AD149 ret
}

// PM_UpdateAimDownSightFlag (002AD430)
// aiming down the sights: move flag 0x10000 cleared, then set again while the ADS button (8) is held by a living
// player with ps +0x45c above 0 (above 0x0083ec24 to start aiming), move flags 0x23 clear, pm +0x18 or +0x19 set,
// none of eFlags 0x106000, not in the ADS drop (0xd);
// a weapon of def type 1 only when neither fire (button 1) is held nor it is firing (state 3), and not while its
// ps +0x3c counts below the def's +0x618 with the def's +0x6e4 and the weapon's bit set in ps +0x3f0
void PM_UpdateAimDownSightFlag(X86Context& c) {
    Push(c, c.esi);  // 002AD430 push esi
    Push(c, c.edi);  // 002AD431 push edi
    c.edi = R32(0x92EFF4u);  // 002AD432 mov edi, [0x0092EFF4]
    c.edx = R32(c.edi);  // 002AD438 mov edx, [edi]
    c.eax = R32(c.edx + 0x2Cu);  // 002AD43A mov eax, [edx+0x2C]
    c.ecx = c.eax;  // 002AD43D mov ecx, eax
    c.eax = c.eax & 0xFFFEFFFFu;  // 002AD43F and eax, 0xFFFEFFFF
    W32(c.edx + 0x2Cu, c.eax);  // 002AD444 mov [edx+0x2C], eax
    c.esi = R32(c.edi);  // 002AD447 mov esi, [edi]
    c.eax = R32(c.esi + 0x24u);  // 002AD449 mov eax, [esi+0x24]
    c.ecx = c.ecx & 0x10000u;  // 002AD44C and ecx, 0x10000
    if (int32_t(c.eax) >= int32_t(0x4u)) goto loc_002AD51C;  // 002AD455 jnl 0x002AD51C
    Push(c, c.ebx);  // 002AD45B push ebx
    SetLow8(c.ebx, uint32_t(R8(c.edi + 0x8u)));  // 002AD45C mov bl, byte ptr [edi+0x08]
    if (((c.ebx & 0xFF) & 0x8u) == 0) goto loc_002AD51B;  // 002AD462 jz 0x002AD51B
    c.xmm[0] = X86Xmm{};  // 002AD468 xorps xmm0, xmm0
    if (c.xmm[0].f[0] >= F(c.esi + 0x45Cu)) goto loc_002AD51B;  // 002AD472 jnb 0x002AD51B
    if (c.ecx == 0) {  // 002AD47A jnz 0x002AD491
        LoadSS(c, 0, R32(0x83EC24u));  // 002AD47C movss xmm0, dword ptr [0x0083EC24]
        if (c.xmm[0].f[0] >= F(c.esi + 0x45Cu)) goto loc_002AD51B;  // 002AD48B jnb 0x002AD51B
    }
    if ((uint32_t(R8(c.esi + 0x2Cu)) & 0x23u) != 0) goto loc_002AD51B;  // 002AD495 jnz 0x002AD51B
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x18u)));  // 002AD49B mov al, byte ptr [edi+0x18]
    if ((c.eax & 0xFF) == 0) {  // 002AD4A0 jnz 0x002AD4A9
        SetLow8(c.eax, uint32_t(R8(c.edi + 0x19u)));  // 002AD4A2 mov al, byte ptr [edi+0x19]
        if ((c.eax & 0xFF) == 0) goto loc_002AD51B;  // 002AD4A7 jz 0x002AD51B
    }
    if ((R32(c.esi + 0xC0u) & 0x106000u) != 0) goto loc_002AD51B;  // 002AD4B3 jnz 0x002AD51B
    Push(c, c.ebp);  // 002AD4B5 push ebp
    c.ebp = R32(c.esi + 0x84u);  // 002AD4B6 mov ebp, [esi+0x84]
    if (c.ebp == 0xDu) goto loc_002AD51A;  // 002AD4BF jz 0x002AD51A
    c.ecx = R32(0x960020u);  // 002AD4C1 mov ecx, [0x00960020]
    c.edi = R32(c.ecx + 0x94u);  // 002AD4C7 mov edi, [ecx+0x94]
    if (c.edi != 0x1u) goto loc_002AD513;  // 002AD4D0 jnz 0x002AD513
    c.eax = R32(c.ecx + 0x6E4u);  // 002AD4D2 mov eax, [ecx+0x6E4]
    if (c.eax == 0) goto loc_002AD504;  // 002AD4DA jz 0x002AD504
    c.eax = R32(c.esi + 0x3Cu);  // 002AD4DC mov eax, [esi+0x3C]
    if (int32_t(c.eax) >= int32_t(R32(c.ecx + 0x618u))) goto loc_002AD504;  // 002AD4E5 jnl 0x002AD504
    if (c.eax == 0) goto loc_002AD504;  // 002AD4E9 jz 0x002AD504
    c.edx = R32(c.esi + 0x80u);  // 002AD4EB mov edx, [esi+0x80]
    c.eax = c.esi + 0x3F0u;  // 002AD4F1 lea eax, [esi+0x3F0]
    Push(c, c.eax);  // 002AD4F7 push eax
    CallAt(c, 0x002A9890, 0x002AD4FD);  // 002AD4F8 call 0x002A9890
    c.esp = c.esp + 0x4u;  // 002AD4FD add esp, 0x04
    if (c.eax != 0) goto loc_002AD51A;  // 002AD502 jnz 0x002AD51A
loc_002AD504:
    if (c.edi != 0x1u) goto loc_002AD513;  // 002AD507 jnz 0x002AD513
    if (((c.ebx & 0xFF) & 0x1u) != 0) goto loc_002AD51A;  // 002AD50C jnz 0x002AD51A
    if (c.ebp == 0x3u) goto loc_002AD51A;  // 002AD511 jz 0x002AD51A
loc_002AD513:
    W32(c.esi + 0x2Cu, R32(c.esi + 0x2Cu) | 0x10000u);  // 002AD513 or dword ptr [esi+0x2C], 0x10000
loc_002AD51A:
    c.ebp = Pop(c);  // 002AD51A pop ebp
loc_002AD51B:
    c.ebx = Pop(c);  // 002AD51B pop ebx
loc_002AD51C:
    c.edi = Pop(c);  // 002AD51C pop edi
    c.esi = Pop(c);  // 002AD51D pop esi
    return Ret(c);  // 002AD51E ret
}

// PM_UpdateButtonFlag (002AD520)
// move flag 0x80 cleared, then set again while the button 0x10 is held, the player is alive (pm_type below 4), not
// prone (flag 1), flag 0x20 is set, not in a vehicle (eFlags 0x100000) and the weapon state is not 5 to 9
void PM_UpdateButtonFlag(X86Context& c) {
    c.ecx = R32(0x92EFF4u);  // 002AD520 mov ecx, [0x0092EFF4]
    c.eax = R32(c.ecx);  // 002AD526 mov eax, [ecx]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFF7Fu);  // 002AD528 and dword ptr [eax+0x2C], 0xFFFFFF7F
    c.eax = R32(c.ecx);  // 002AD52F mov eax, [ecx]
    if (int32_t(R32(c.eax + 0x24u)) >= int32_t(0x4u)) goto loc_002AD57C;  // 002AD535 jnl 0x002AD57C
    if ((uint32_t(R8(c.ecx + 0x8u)) & 0x10u) == 0) goto loc_002AD57C;  // 002AD53B jz 0x002AD57C
    c.ecx = R32(c.eax + 0x2Cu);  // 002AD53D mov ecx, [eax+0x2C]
    if (((c.ecx & 0xFF) & 0x1u) != 0) goto loc_002AD57C;  // 002AD543 jnz 0x002AD57C
    if (((c.ecx & 0xFF) & 0x20u) == 0) goto loc_002AD57C;  // 002AD548 jz 0x002AD57C
    if ((R32(c.eax + 0xC0u) & 0x100000u) != 0) goto loc_002AD57C;  // 002AD554 jnz 0x002AD57C
    c.ecx = R32(c.eax + 0x84u);  // 002AD556 mov ecx, [eax+0x84]
    if (c.ecx == 0x5u) goto loc_002AD57C;  // 002AD55F jz 0x002AD57C
    if (c.ecx == 0x7u) goto loc_002AD57C;  // 002AD564 jz 0x002AD57C
    if (c.ecx == 0x9u) goto loc_002AD57C;  // 002AD569 jz 0x002AD57C
    if (c.ecx == 0x8u) goto loc_002AD57C;  // 002AD56E jz 0x002AD57C
    if (c.ecx == 0x6u) goto loc_002AD57C;  // 002AD573 jz 0x002AD57C
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) | 0x80u);  // 002AD575 or dword ptr [eax+0x2C], 0x80
loc_002AD57C:
    return Ret(c);  // 002AD57C ret
}

// PM_EvalLerpCurve (002AD5E0)
// a value read off a curve of rows {time, value, height} (12 bytes, ended by time -1) at time t: the height (as a
// float) into out and the value returned, both straight from the row of that time or lerped between the rows around
// it; t 0, or a t past the last row, gives the first row
void PM_EvalLerpCurve(X86Context& c) {
    Push(c, c.esi);  // 002AD5E0 push esi
    c.esi = c.eax;  // 002AD5E1 mov esi, eax
    if (c.esi == 0) goto loc_002AD604;  // 002AD5E5 jz 0x002AD604
    c.ecx = R32(c.edi + 0xCu);  // 002AD5E7 mov ecx, [edi+0x0C]
    c.eax = c.edi + 0xCu;  // 002AD5EA lea eax, [edi+0x0C]
    c.edx = 0x1u;  // 002AD5ED mov edx, 0x01
loc_002AD5F2:
    if (c.ecx == c.esi) goto loc_002AD614;  // 002AD5F4 jz 0x002AD614
    if (int32_t(c.ecx) > int32_t(c.esi)) goto loc_002AD624;  // 002AD5F6 jnle 0x002AD624
    c.ecx = R32(c.eax + 0xCu);  // 002AD5F8 mov ecx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 002AD5FB add eax, 0x0C
    c.edx = c.edx + 1u;  // 002AD5FE inc edx
    if (c.ecx != 0xFFFFFFFFu) goto loc_002AD5F2;  // 002AD602 jnz 0x002AD5F2
loc_002AD604:
    c.xmm[0].f[0] = float(int32_t(R32(c.edi + 0x8u)));  // 002AD604 cvtsi2ss xmm0, [edi+0x08]
    W32(c.ebx, c.xmm[0].u[0]);  // 002AD609 movss [ebx], xmm0
    LoadSS(c, 0, R32(c.edi + 0x4u));  // 002AD60D movss xmm0, dword ptr [edi+0x04]
    c.esi = Pop(c);  // 002AD612 pop esi
    return Ret(c);  // 002AD613 ret
loc_002AD614:
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x8u)));  // 002AD614 cvtsi2ss xmm0, [eax+0x08]
    W32(c.ebx, c.xmm[0].u[0]);  // 002AD619 movss [ebx], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002AD61D movss xmm0, dword ptr [eax+0x04]
    c.esi = Pop(c);  // 002AD622 pop esi
    return Ret(c);  // 002AD623 ret
loc_002AD624:
    c.ecx = c.edx + c.edx * 2;  // 002AD624 lea ecx, [edx+edx*2]
    c.edx = R32(c.edi + c.ecx * 4 - 0xCu);  // 002AD627 mov edx, [edi+ecx*4-0x0C]
    c.ecx = c.edi + c.ecx * 4 - 0xCu;  // 002AD62B lea ecx, [edi+ecx*4-0x0C]
    c.esi = c.esi - c.edx;  // 002AD62F sub esi, edx
    c.xmm[1].f[0] = float(int32_t(c.esi));  // 002AD631 cvtsi2ss xmm1, esi
    c.esi = R32(c.eax);  // 002AD635 mov esi, [eax]
    c.esi = c.esi - c.edx;  // 002AD637 sub esi, edx
    c.edx = R32(c.ecx + 0x8u);  // 002AD639 mov edx, [ecx+0x08]
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 002AD63C cvtsi2ss xmm0, esi
    c.esi = R32(c.eax + 0x8u);  // 002AD640 mov esi, [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 002AD643 divss xmm1, xmm0
    c.esi = c.esi - c.edx;  // 002AD647 sub esi, edx
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 002AD649 cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002AD64D mulss xmm0, xmm1
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 002AD651 cvtsi2ss xmm2, edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002AD655 addss xmm0, xmm2
    W32(c.ebx, c.xmm[0].u[0]);  // 002AD659 movss [ebx], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002AD65D movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);  // 002AD662 subss xmm0, [ecx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002AD667 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 002AD66B addss xmm0, [ecx+0x04]
    c.esi = Pop(c);  // 002AD670 pop esi
    return Ret(c);  // 002AD671 ret
}

// PM_ViewHeightLerpTime (002AD680)
// how long the view takes to reach a height: 400 ms to the standing height (ps +0x420), to the crouched one (+0x424)
// 400 ms, or 200 with fast set, any other 200 ms
void PM_ViewHeightLerpTime(X86Context& c) {
    if (c.eax == R32(c.ecx + 0x420u)) {  // 002AD686 jnz 0x002AD68E
        c.eax = 0x190u;  // 002AD688 mov eax, 0x190
        return Ret(c);  // 002AD68D ret
    }
    if (c.eax == R32(c.ecx + 0x424u)) {  // 002AD694 jnz 0x002AD6A9
        c.eax = R32(c.esp + 0x4u);  // 002AD696 mov eax, [esp+0x04]
        c.eax = 0u - c.eax;  // 002AD69A neg eax
        c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 002AD69C sbb eax, eax
        c.eax = c.eax & 0xFFFFFF38u;  // 002AD69E and eax, 0xFFFFFF38
        c.eax = c.eax + 0x190u;  // 002AD6A3 add eax, 0x190
        return Ret(c);  // 002AD6A8 ret
    }
    c.eax = 0xC8u;  // 002AD6A9 mov eax, 0xC8
    return Ret(c);  // 002AD6AE ret
}

// PM_FoliageSounds (002EBAF0)
// the foliage sounds: below bg_foliagesnd_minspeed (0x00927ecc) of the move's speed (pm +0x124) the last one (ps +0x40)
// forgotten after bg_foliagesnd_resetinterval (0x0092f00c); above it, at an interval lerped from the slow
// (0x0092f0ac) to the fast one (0x00929c44) by the speed up to bg_foliagesnd_maxspeed (0x0093e6cc), a trace of the
// player's box (0x0083eb58 of its size, 0x0083ec18 of its height) with contents 2 at the origin, and event 0x8b when
// it starts in foliage
void PM_FoliageSounds(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002EBAF0 push ebp
    c.ebp = c.esp;  // 002EBAF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002EBAF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x68u;  // 002EBAF6 sub esp, 0x68
    c.ecx = R32(0x927ECCu);  // 002EBAF9 mov ecx, [0x00927ECC]
    c.eax = R32(0x92EFF4u);  // 002EBAFF mov eax, [0x0092EFF4]
    Push(c, c.ebx);  // 002EBB04 push ebx
    c.ebx = 0u;  // 002EBB05 xor ebx, ebx
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 002EBB07 cvtsi2ss xmm1, ecx
    fa = c.xmm[1].f[0]; fb = F(c.eax + 0x124u);
    Push(c, c.esi);  // 002EBB12 push esi
    W32(c.esp + 0x60u, c.ebx);  // 002EBB13 mov [esp+0x60], ebx
    W32(c.esp + 0x64u, c.ebx);  // 002EBB17 mov [esp+0x64], ebx
    if (fa > fb) {  // 002EBB1B jbe 0x002EBB3C
        c.ecx = R32(c.eax);  // 002EBB1D mov ecx, [eax]
        c.esi = R32(0x92F00Cu);  // 002EBB1F mov esi, [0x0092F00C]
        c.edx = R32(c.ecx + 0x40u);  // 002EBB25 mov edx, [ecx+0x40]
        c.edx = c.edx + c.esi;  // 002EBB28 add edx, esi
        if (int32_t(c.edx) >= int32_t(R32(c.eax + 0x4u))) goto loc_002EBC76;  // 002EBB2D jnl 0x002EBC76
        W32(c.ecx + 0x40u, c.ebx);  // 002EBB33 mov [ecx+0x40], ebx
        c.esi = Pop(c);  // 002EBB36 pop esi
        c.ebx = Pop(c);  // 002EBB37 pop ebx
        c.esp = c.ebp;  // 002EBB38 mov esp, ebp
        c.ebp = Pop(c);  // 002EBB3A pop ebp
        return Ret(c);  // 002EBB3B ret
    }
    c.edx = R32(0x93E6CCu);  // 002EBB3C mov edx, [0x0093E6CC]
    LoadSS(c, 0, R32(c.eax + 0x124u));  // 002EBB42 movss xmm0, dword ptr [eax+0x124]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002EBB4A subss xmm0, xmm1
    c.edx = c.edx - c.ecx;  // 002EBB4E sub edx, ecx
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 002EBB50 cvtsi2ss xmm1, edx
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002EBB54 divss xmm0, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 002EBB58 movss xmm1, dword ptr [0x0083EB20]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 002EBB63 jbe 0x002EBB68
        c.xmm[0] = c.xmm[1];  // 002EBB65 movaps xmm0, xmm1
    }
    c.edx = R32(0x92F0ACu);  // 002EBB68 mov edx, [0x0092F0AC]
    c.esi = R32(0x929C44u);  // 002EBB6E mov esi, [0x00929C44]
    c.ecx = R32(c.eax);  // 002EBB74 mov ecx, [eax]
    c.esi = c.esi - c.edx;  // 002EBB76 sub esi, edx
    c.xmm[1].f[0] = float(int32_t(c.esi));  // 002EBB78 cvtsi2ss xmm1, esi
    c.esi = R32(c.ecx + 0x40u);  // 002EBB7C mov esi, [ecx+0x40]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EBB7F mulss xmm1, xmm0
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002EBB83 cvtsi2ss xmm0, edx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EBB87 addss xmm1, xmm0
    c.edx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002EBB8B cvttss2si edx, xmm1
    c.edx = c.edx + c.esi;  // 002EBB8F add edx, esi
    if (int32_t(c.edx) >= int32_t(R32(c.eax + 0x4u))) goto loc_002EBC76;  // 002EBB94 jnl 0x002EBC76
    LoadSS(c, 0, R32(0x83EB58u));  // 002EBB9A movss xmm0, dword ptr [0x0083EB58]
    LoadSS(c, 1, R32(c.eax + 0x100u));  // 002EBBA2 movss xmm1, dword ptr [eax+0x100]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EBBAA mulss xmm1, xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002EBBAE movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.eax + 0x104u));  // 002EBBB4 movss xmm1, dword ptr [eax+0x104]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EBBBC mulss xmm1, xmm0
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002EBBC0 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(c.eax + 0x108u));  // 002EBBC6 movss xmm1, dword ptr [eax+0x108]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EBBCE mulss xmm1, xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002EBBD2 movss [esp+0x28], xmm1
    LoadSS(c, 1, R32(c.eax + 0x110u));  // 002EBBD8 movss xmm1, dword ptr [eax+0x110]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EBBE0 mulss xmm1, xmm0
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002EBBE4 movss [esp+0x10], xmm1
    LoadSS(c, 1, R32(c.eax + 0x114u));  // 002EBBEA movss xmm1, dword ptr [eax+0x114]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EBBF2 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x118u));  // 002EBBF6 movss xmm0, dword ptr [eax+0x118]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC18u));  // 002EBBFE mulss xmm0, [0x0083EC18]
    Push(c, 0x2u);  // 002EBC06 push 0x02
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002EBC08 movss [esp+0x18], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002EBC0E movss [esp+0x1C], xmm0
    c.eax = R32(c.ecx + 0x7Cu);  // 002EBC14 mov eax, [ecx+0x7C]
    Push(c, c.eax);  // 002EBC17 push eax
    Push(c, c.ecx);  // 002EBC18 push ecx
    c.edx = c.esp + 0x1Cu;  // 002EBC19 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002EBC1D push edx
    c.eax = c.esp + 0x30u;  // 002EBC1E lea eax, [esp+0x30]
    Push(c, c.eax);  // 002EBC22 push eax
    Push(c, c.ecx);  // 002EBC23 push ecx
    c.ecx = c.esp + 0x48u;  // 002EBC24 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 002EBC28 push ecx
    CallAt(c, 0x002EA190, 0x002EBC2E);  // 002EBC29 call 0x002EA190
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x89u)));  // 002EBC2E mov al, byte ptr [esp+0x89]
    c.esp = c.esp + 0x1Cu;  // 002EBC35 add esp, 0x1C
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_002EBC76;  // 002EBC3A jz 0x002EBC76
    c.ecx = R32(0x92EFF4u);  // 002EBC3C mov ecx, [0x0092EFF4]
    c.eax = R32(c.ecx);  // 002EBC42 mov eax, [ecx]
    c.edx = R32(c.eax + 0xC4u);  // 002EBC44 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002EBC4A and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xC8u, 0x8Bu);  // 002EBC4D mov dword ptr [eax+edx*4+0xC8], 0x8B
    c.edx = R32(c.eax + 0xC4u);  // 002EBC58 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002EBC5E and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, c.ebx);  // 002EBC61 mov [eax+edx*4+0xD8], ebx
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002EBC68 inc [eax+0xC4]
    c.eax = R32(c.ecx);  // 002EBC6E mov eax, [ecx]
    c.ecx = R32(c.ecx + 0x4u);  // 002EBC70 mov ecx, [ecx+0x04]
    W32(c.eax + 0x40u, c.ecx);  // 002EBC73 mov [eax+0x40], ecx
loc_002EBC76:
    c.esi = Pop(c);  // 002EBC76 pop esi
    c.ebx = Pop(c);  // 002EBC77 pop ebx
    c.esp = c.ebp;  // 002EBC78 mov esp, ebp
    c.ebp = Pop(c);  // 002EBC7A pop ebp
    return Ret(c);  // 002EBC7B ret
}

// PM_FootstepEvent (002EBC80)
// a footstep when the bob cycle crosses a half (bit 7 of old + 0x40 and now + 0x40 differ): with pm +0x121 0 on
// the ground (ps +0x60) the surface's step event (0x002b6020) when step is set; in the air while mantling (ps +0x2c
// 0x10) a trace down along the velocity (0x0083f1c0 back) with the box shrunk by 0x0083ecd0 and floored at
// 0x0083ed78, and event 0xe on nothing or no surface, else the surface type plus 1; with pm +0x121 1 or 2 (water)
// event 0x43 on a ladder, 0x2c when the stance moves (ps +0x2c bit 7, or ps +0x4c not 0x0083eafc), else 0x5a
// crouched (0x10000) or 0x15
void PM_FootstepEvent(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002EBC80 push ebp
    c.ebp = c.esp;  // 002EBC81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002EBC83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x78u;  // 002EBC86 sub esp, 0x78
    c.ecx = R32(c.ebp + 0x8u);  // 002EBC89 mov ecx, [ebp+0x08]
    c.eax = c.eax + 0x40u;  // 002EBC8C add eax, 0x40
    c.ecx = c.ecx + 0x40u;  // 002EBC8F add ecx, 0x40
    c.eax = c.eax ^ c.ecx;  // 002EBC92 xor eax, ecx
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 002EBC96 push ebx
    Push(c, c.esi);  // 002EBC97 push esi
    if (int8_t(ua) >= 0) goto loc_002EBEE1;  // 002EBC98 jns 0x002EBEE1
    c.ecx = R32(0x92EFF4u);  // 002EBC9E mov ecx, [0x0092EFF4]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x121u)));  // 002EBCA4 mov al, byte ptr [ecx+0x121]
    c.ebx = 0u;  // 002EBCAA xor ebx, ebx
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_002EBE4A;  // 002EBCAE jnz 0x002EBE4A
    c.eax = R32(c.ecx);  // 002EBCB4 mov eax, [ecx]
    if (R32(c.eax + 0x60u) != c.ebx) goto loc_002EBE2D;  // 002EBCB9 jnz 0x002EBE2D
    if (c.edx == c.ebx) goto loc_002EBEE1;  // 002EBCC1 jz 0x002EBEE1
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x10u) == 0) goto loc_002EBEE1;  // 002EBCCB jz 0x002EBEE1
    LoadSS(c, 0, R32(0x83ECD0u));  // 002EBCD1 movss xmm0, dword ptr [0x0083ECD0]
    c.edx = c.ecx + 0x100u;  // 002EBCD9 lea edx, [ecx+0x100]
    c.esi = R32(c.edx);  // 002EBCDF mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 002EBCE1 mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 002EBCE5 mov esi, [edx+0x04]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 002EBCE8 movss xmm1, dword ptr [esp+0x20]
    W32(c.esp + 0x24u, c.esi);  // 002EBCEE mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 002EBCF2 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002EBCF5 mov edx, [edx+0x0C]
    W32(c.esp + 0x2Cu, c.edx);  // 002EBCF8 mov [esp+0x2C], edx
    W32(c.esp + 0x28u, c.esi);  // 002EBCFC mov [esp+0x28], esi
    c.edx = c.ecx + 0x110u;  // 002EBD00 lea edx, [ecx+0x110]
    c.esi = R32(c.edx);  // 002EBD06 mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 002EBD08 mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 002EBD0C mov esi, [edx+0x04]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 002EBD0F movss xmm2, dword ptr [esp+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EBD15 addss xmm1, xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002EBD19 movss [esp+0x20], xmm1
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 002EBD1F movss xmm1, dword ptr [esp+0x24]
    W32(c.esp + 0x14u, c.esi);  // 002EBD25 mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 002EBD29 mov esi, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002EBD2C mov edx, [edx+0x0C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002EBD2F subss xmm2, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EBD33 addss xmm1, xmm0
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002EBD37 movss [esp+0x10], xmm2
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 002EBD3D movss xmm2, dword ptr [esp+0x14]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002EBD43 movss [esp+0x24], xmm1
    LoadSS(c, 1, R32(0x83ED78u));  // 002EBD49 movss xmm1, dword ptr [0x0083ED78]
    W32(c.esp + 0x18u, c.esi);  // 002EBD51 mov [esp+0x18], esi
    fa = c.xmm[1].f[0]; fb = F(c.esp + 0x18u);
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002EBD5A subss xmm2, xmm0
    W32(c.esp + 0x1Cu, c.edx);  // 002EBD5E mov [esp+0x1C], edx
    W32(c.esp + 0x70u, c.ebx);  // 002EBD62 mov [esp+0x70], ebx
    W32(c.esp + 0x74u, c.ebx);  // 002EBD66 mov [esp+0x74], ebx
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 002EBD6A movss [esp+0x28], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002EBD70 movss [esp+0x14], xmm2
    if (fa > fb) {  // 002EBD76 jbe 0x002EBD7E
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002EBD78 movss [esp+0x18], xmm1
    }
    LoadSS(c, 1, R32(c.eax + 0x64u));  // 002EBD7E movss xmm1, dword ptr [eax+0x64]
    LoadSS(c, 0, R32(0x83F1C0u));  // 002EBD83 movss xmm0, dword ptr [0x0083F1C0]
    LoadSS(c, 2, R32(c.eax));  // 002EBD8B movss xmm2, dword ptr [eax]
    c.ecx = R32(c.ecx + 0x5Cu);  // 002EBD8F mov ecx, [ecx+0x5C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EBD92 mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002EBD96 subss xmm2, xmm1
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 002EBD9A movss [esp+0x30], xmm2
    LoadSS(c, 1, R32(c.eax + 0x68u));  // 002EBDA0 movss xmm1, dword ptr [eax+0x68]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 002EBDA5 movss xmm2, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EBDAA mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002EBDAE subss xmm2, xmm1
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 002EBDB2 movss [esp+0x34], xmm2
    LoadSS(c, 1, R32(c.eax + 0x6Cu));  // 002EBDB8 movss xmm1, dword ptr [eax+0x6C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EBDBD mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002EBDC1 movss xmm0, dword ptr [eax+0x08]
    c.ecx = c.ecx & 0xFDFEFFFFu;  // 002EBDC6 and ecx, 0xFDFEFFFF
    Push(c, c.ecx);  // 002EBDCC push ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002EBDCD subss xmm0, xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002EBDD1 movss [esp+0x3C], xmm0
    c.edx = R32(c.eax + 0x7Cu);  // 002EBDD7 mov edx, [eax+0x7C]
    Push(c, c.edx);  // 002EBDDA push edx
    c.ecx = c.esp + 0x38u;  // 002EBDDB lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 002EBDDF push ecx
    c.edx = c.esp + 0x1Cu;  // 002EBDE0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002EBDE4 push edx
    c.ecx = c.esp + 0x30u;  // 002EBDE5 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 002EBDE9 push ecx
    Push(c, c.eax);  // 002EBDEA push eax
    c.edx = c.esp + 0x58u;  // 002EBDEB lea edx, [esp+0x58]
    Push(c, c.edx);  // 002EBDEF push edx
    CallAt(c, 0x002EA190, 0x002EBDF5);  // 002EBDF0 call 0x002EA190
    c.ecx = R32(c.esp + 0x80u);  // 002EBDF5 mov ecx, [esp+0x80]
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 002EBDFC movss xmm0, dword ptr [esp+0x7C]
    c.ecx = uint32_t(int32_t(c.ecx) >> 20u);  // 002EBE02 sar ecx, 0x14
    c.esp = c.esp + 0x1Cu;  // 002EBE05 add esp, 0x1C
    c.ecx = c.ecx & 0x1Fu;  // 002EBE08 and ecx, 0x1F
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002EBE12 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002EBE16 jnp 0x002EBE1C
        if (c.ecx != c.ebx) goto loc_002EBE21;  // 002EBE1A jnz 0x002EBE21
    }
    c.ecx = 0xDu;  // 002EBE1C mov ecx, 0x0D
loc_002EBE21:
    c.ecx = c.ecx + 1u;  // 002EBE21 inc ecx
    CallAt(c, 0x002B63F0, 0x002EBE27);  // 002EBE22 call 0x002B63F0
    c.esi = Pop(c);  // 002EBE27 pop esi
    c.ebx = Pop(c);  // 002EBE28 pop ebx
    c.esp = c.ebp;  // 002EBE29 mov esp, ebp
    c.ebp = Pop(c);  // 002EBE2B pop ebp
    return Ret(c);  // 002EBE2C ret
loc_002EBE2D:
    if (c.edx == c.ebx) goto loc_002EBEE1;  // 002EBE2F jz 0x002EBEE1
    c.edx = R32(c.eax + 0x2Cu);  // 002EBE35 mov edx, [eax+0x2C]
    CallAt(c, 0x002B6020, 0x002EBE3D);  // 002EBE38 call 0x002B6020
    c.ecx = c.eax;  // 002EBE3D mov ecx, eax
    CallAt(c, 0x002B63F0, 0x002EBE44);  // 002EBE3F call 0x002B63F0
    c.esi = Pop(c);  // 002EBE44 pop esi
    c.ebx = Pop(c);  // 002EBE45 pop ebx
    c.esp = c.ebp;  // 002EBE46 mov esp, ebp
    c.ebp = Pop(c);  // 002EBE48 pop ebp
    return Ret(c);  // 002EBE49 ret
loc_002EBE4A:
    if ((c.eax & 0xFF) != 0x1u) {  // 002EBE4C jz 0x002EBE56
        if ((c.eax & 0xFF) != 0x2u) goto loc_002EBEE1;  // 002EBE50 jnz 0x002EBEE1
    }
    c.ecx = R32(c.ecx);  // 002EBE56 mov ecx, [ecx]
    c.edx = R32(c.ecx + 0x2Cu);  // 002EBE58 mov edx, [ecx+0x2C]
    if (((c.edx & 0xFF) & 0x1u) != 0) {  // 002EBE5E jz 0x002EBE76
        c.eax = R32(c.ecx + 0xC4u);  // 002EBE60 mov eax, [ecx+0xC4]
        c.eax = c.eax & 0x3u;  // 002EBE66 and eax, 0x03
        W32(c.ecx + c.eax * 4 + 0xC8u, 0x43u);  // 002EBE69 mov dword ptr [ecx+eax*4+0xC8], 0x43
        goto loc_002EBECB;  // 002EBE74 jmp 0x002EBECB
    }
    if (int8_t((c.edx & 0xFF)) < 0) goto loc_002EBEB7;  // 002EBE78 js 0x002EBEB7
    LoadSS(c, 0, R32(c.ecx + 0x4Cu));  // 002EBE7A movss xmm0, dword ptr [ecx+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002EBE86 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002EBEB7;  // 002EBE8A jp 0x002EBEB7
    c.eax = R32(c.ecx + 0xC4u);  // 002EBE8C mov eax, [ecx+0xC4]
    c.eax = c.eax & 0x3u;  // 002EBE92 and eax, 0x03
    if ((c.edx & 0x10000u) != 0) {  // 002EBE9B jz 0x002EBEAA
        W32(c.ecx + c.eax * 4 + 0xC8u, 0x5Au);  // 002EBE9D mov dword ptr [ecx+eax*4+0xC8], 0x5A
        goto loc_002EBECB;  // 002EBEA8 jmp 0x002EBECB
    }
    W32(c.ecx + c.eax * 4 + 0xC8u, 0x15u);  // 002EBEAA mov dword ptr [ecx+eax*4+0xC8], 0x15
    goto loc_002EBECB;  // 002EBEB5 jmp 0x002EBECB
loc_002EBEB7:
    c.eax = R32(c.ecx + 0xC4u);  // 002EBEB7 mov eax, [ecx+0xC4]
    c.eax = c.eax & 0x3u;  // 002EBEBD and eax, 0x03
    W32(c.ecx + c.eax * 4 + 0xC8u, 0x2Cu);  // 002EBEC0 mov dword ptr [ecx+eax*4+0xC8], 0x2C
loc_002EBECB:
    c.edx = R32(c.ecx + 0xC4u);  // 002EBECB mov edx, [ecx+0xC4]
    c.edx = c.edx & 0x3u;  // 002EBED1 and edx, 0x03
    W32(c.ecx + c.edx * 4 + 0xD8u, c.ebx);  // 002EBED4 mov [ecx+edx*4+0xD8], ebx
    W32(c.ecx + 0xC4u, R32(c.ecx + 0xC4u) + 1u);  // 002EBEDB inc [ecx+0xC4]
loc_002EBEE1:
    c.esi = Pop(c);  // 002EBEE1 pop esi
    c.ebx = Pop(c);  // 002EBEE2 pop ebx
    c.esp = c.ebp;  // 002EBEE3 mov esp, ebp
    c.ebp = Pop(c);  // 002EBEE5 pop ebp
    return Ret(c);  // 002EBEE6 ret
}

// PM_GroundTrace (002EBEF0)
// the ground under the player (Q3 PM_GroundTrace): a trace down from the origin into pml.groundTrace (0x0095ffc0);
// stuck in solid (+0x3c) the player is nudged up (0x002e2f50) by steps of 0x0083eba8 from 0x0083ec78 and traced
// again, given up past 0x0083ebc4 (in the air, flag 0x2000 and ps +0x74 cleared); a trace that starts in solid
// (+0x3d) is retried from 0x0083eba8 above the origin and leaves the player in the air when it still does; nothing
// hit, moving away from a sloped plane (not mantling) or a plane steeper than 0x0083ed28 is the air; else walking,
// a landing (PM_CrashLand) from the air, the ground entity (+0x30) and its touch (0x002bcda0)
void PM_GroundTrace(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002EBEF0 push ebp
    c.ebp = c.esp;  // 002EBEF1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002EBEF3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 002EBEF6 sub esp, 0x64
    Push(c, c.ebx);  // 002EBEF9 push ebx
    Push(c, c.esi);  // 002EBEFA push esi
    Push(c, c.edi);  // 002EBEFB push edi
    c.eax = 0u;  // 002EBEFC xor eax, eax
    W32(c.esp + 0x60u, c.eax);  // 002EBEFE mov [esp+0x60], eax
    W32(c.esp + 0x64u, c.eax);  // 002EBF02 mov [esp+0x64], eax
    c.eax = R32(0x92EFF4u);  // 002EBF06 mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002EBF0B mov ecx, [eax]
    c.ebx = R32(c.eax + 0x5Cu);  // 002EBF0D mov ebx, [eax+0x5C]
    c.edx = c.ecx;  // 002EBF10 mov edx, ecx
    c.esi = R32(c.edx);  // 002EBF12 mov esi, [edx]
    W32(c.esp + 0x10u, c.esi);  // 002EBF14 mov [esp+0x10], esi
    c.esi = R32(c.edx + 0x4u);  // 002EBF18 mov esi, [edx+0x04]
    W32(c.esp + 0x14u, c.esi);  // 002EBF1B mov [esp+0x14], esi
    c.esi = R32(c.edx + 0x8u);  // 002EBF1F mov esi, [edx+0x08]
    W32(c.esp + 0x18u, c.esi);  // 002EBF22 mov [esp+0x18], esi
    c.edx = R32(c.edx + 0xCu);  // 002EBF26 mov edx, [edx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002EBF29 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EF10u));  // 002EBF2F addss xmm0, [0x0083EF10]
    W32(c.esp + 0x1Cu, c.edx);  // 002EBF37 mov [esp+0x1C], edx
    c.edx = c.ecx;  // 002EBF3B mov edx, ecx
    c.esi = R32(c.edx);  // 002EBF3D mov esi, [edx]
    W32(c.esp + 0x20u, c.esi);  // 002EBF3F mov [esp+0x20], esi
    c.esi = R32(c.edx + 0x4u);  // 002EBF43 mov esi, [edx+0x04]
    W32(c.esp + 0x24u, c.esi);  // 002EBF46 mov [esp+0x24], esi
    c.esi = R32(c.edx + 0x8u);  // 002EBF4A mov esi, [edx+0x08]
    W32(c.esp + 0x28u, c.esi);  // 002EBF4D mov [esp+0x28], esi
    c.edx = R32(c.edx + 0xCu);  // 002EBF51 mov edx, [edx+0x0C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002EBF54 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002EBF5A movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 002EBF60 subss xmm0, [0x0083EB20]
    Push(c, c.ebx);  // 002EBF68 push ebx
    W32(c.esp + 0x30u, c.edx);  // 002EBF69 mov [esp+0x30], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002EBF6D movss [esp+0x2C], xmm0
    c.ecx = R32(c.ecx + 0x7Cu);  // 002EBF73 mov ecx, [ecx+0x7C]
    Push(c, c.ecx);  // 002EBF76 push ecx
    c.edx = c.esp + 0x28u;  // 002EBF77 lea edx, [esp+0x28]
    Push(c, c.edx);  // 002EBF7B push edx
    c.ecx = c.eax + 0x110u;  // 002EBF7C lea ecx, [eax+0x110]
    Push(c, c.ecx);  // 002EBF82 push ecx
    c.eax = c.eax + 0x100u;  // 002EBF83 add eax, 0x100
    Push(c, c.eax);  // 002EBF88 push eax
    c.edx = c.esp + 0x24u;  // 002EBF89 lea edx, [esp+0x24]
    Push(c, c.edx);  // 002EBF8D push edx
    c.eax = c.esp + 0x48u;  // 002EBF8E lea eax, [esp+0x48]
    Push(c, c.eax);  // 002EBF92 push eax
    CallAt(c, 0x002EA190, 0x002EBF98);  // 002EBF93 call 0x002EA190
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x88u)));  // 002EBF98 mov al, byte ptr [esp+0x88]
    LoadSS(c, 0, R32(0x83EC78u));  // 002EBF9F movss xmm0, dword ptr [0x0083EC78]
    c.esp = c.esp + 0x1Cu;  // 002EBFA7 add esp, 0x1C
    ua = (c.eax & 0xFF);
    c.ecx = 0x10u;  // 002EBFAC mov ecx, 0x10
    c.esi = c.esp + 0x30u;  // 002EBFB1 lea esi, [esp+0x30]
    c.edi = 0x95FFC0u;  // 002EBFB5 mov edi, 0x95FFC0
    x86_rep_movs(c, kernel::g_base, 4);  // 002EBFBA rep movsd
    if (ua != 0) goto loc_002EC050;  // 002EBFBC jnz 0x002EC050
loc_002EBFC2:
    c.esi = R32(0x92EFF4u);  // 002EBFC2 mov esi, [0x0092EFF4]
    c.ebx = 0u;  // 002EBFC8 xor ebx, ebx
loc_002EBFCA:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x6Du)));  // 002EBFCA mov al, byte ptr [esp+0x6D]
    if ((c.eax & 0xFF) == 0) goto loc_002EC178;  // 002EBFD0 jz 0x002EC178
    c.ecx = R32(c.esi);  // 002EBFD6 mov ecx, [esi]
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 002EBFD8 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBA8u));  // 002EBFDD addss xmm0, [0x0083EBA8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002EBFE5 movss [esp+0x18], xmm0
    c.edx = R32(c.esi + 0x5Cu);  // 002EBFEB mov edx, [esi+0x5C]
    c.eax = R32(c.esi);  // 002EBFEE mov eax, [esi]
    c.ecx = R32(c.eax + 0x7Cu);  // 002EBFF0 mov ecx, [eax+0x7C]
    Push(c, c.edx);  // 002EBFF3 push edx
    Push(c, c.ecx);  // 002EBFF4 push ecx
    c.edx = c.esp + 0x28u;  // 002EBFF5 lea edx, [esp+0x28]
    Push(c, c.edx);  // 002EBFF9 push edx
    c.eax = c.esi + 0x110u;  // 002EBFFA lea eax, [esi+0x110]
    Push(c, c.eax);  // 002EC000 push eax
    c.esi = c.esi + 0x100u;  // 002EC001 add esi, 0x100
    Push(c, c.esi);  // 002EC007 push esi
    c.ecx = c.esp + 0x24u;  // 002EC008 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 002EC00C push ecx
    c.edx = c.esp + 0x48u;  // 002EC00D lea edx, [esp+0x48]
    Push(c, c.edx);  // 002EC011 push edx
    CallAt(c, 0x002EA190, 0x002EC017);  // 002EC012 call 0x002EA190
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x89u)));  // 002EC017 mov al, byte ptr [esp+0x89]
    c.esp = c.esp + 0x1Cu;  // 002EC01E add esp, 0x1C
    if ((c.eax & 0xFF) == 0) goto loc_002EC162;  // 002EC023 jz 0x002EC162
    c.eax = R32(0x92EFF4u);  // 002EC029 mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002EC02E mov ecx, [eax]
    W32(c.ecx + 0x60u, c.ebx);  // 002EC030 mov [ecx+0x60], ebx
    W32(0x95FFB0u, c.ebx);  // 002EC033 mov [0x0095FFB0], ebx
    W32(0x95FFACu, c.ebx);  // 002EC039 mov [0x0095FFAC], ebx
    c.edi = Pop(c);  // 002EC03F pop edi
    c.esi = Pop(c);  // 002EC040 pop esi
    c.ebx = Pop(c);  // 002EC041 pop ebx
    c.esp = c.ebp;  // 002EC042 mov esp, ebp
    c.ebp = Pop(c);  // 002EC044 pop ebp
    return Ret(c);  // 002EC045 ret
loc_002EC046:
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002EC046 movss xmm0, dword ptr [esp+0x0C]
    // 002EC04C lea esp, [esp] (filler)
loc_002EC050:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBA8u));  // 002EC050 addss xmm0, [0x0083EBA8]
    c.edx = R32(0x92EFF4u);  // 002EC058 mov edx, [0x0092EFF4]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002EC05E movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 002EC064 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002EC068 push ecx
    Push(c, c.edx);  // 002EC069 push edx
    CallAt(c, 0x002E2F50, 0x002EC06F);  // 002EC06A call 0x002E2F50
    c.eax = R32(0x92EFF4u);  // 002EC06F mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002EC074 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 002EC076 mov edx, [ecx]
    W32(c.esp + 0x18u, c.edx);  // 002EC078 mov [esp+0x18], edx
    c.edx = R32(c.ecx + 0x4u);  // 002EC07C mov edx, [ecx+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 002EC07F mov [esp+0x1C], edx
    c.edx = R32(c.ecx + 0x8u);  // 002EC083 mov edx, [ecx+0x08]
    W32(c.esp + 0x20u, c.edx);  // 002EC086 mov [esp+0x20], edx
    c.ecx = R32(c.ecx + 0xCu);  // 002EC08A mov ecx, [ecx+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002EC08D movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EF10u));  // 002EC093 addss xmm0, [0x0083EF10]
    W32(c.esp + 0x24u, c.ecx);  // 002EC09B mov [esp+0x24], ecx
    c.edx = R32(c.eax);  // 002EC09F mov edx, [eax]
    c.ecx = R32(c.edx);  // 002EC0A1 mov ecx, [edx]
    W32(c.esp + 0x28u, c.ecx);  // 002EC0A3 mov [esp+0x28], ecx
    c.ecx = R32(c.edx + 0x4u);  // 002EC0A7 mov ecx, [edx+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 002EC0AA mov [esp+0x2C], ecx
    c.ecx = R32(c.edx + 0x8u);  // 002EC0AE mov ecx, [edx+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 002EC0B1 mov [esp+0x30], ecx
    c.edx = R32(c.edx + 0xCu);  // 002EC0B5 mov edx, [edx+0x0C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002EC0B8 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002EC0BE movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 002EC0C4 subss xmm0, [0x0083EB20]
    W32(c.esp + 0x34u, c.edx);  // 002EC0CC mov [esp+0x34], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002EC0D0 movss [esp+0x30], xmm0
    c.ecx = R32(c.eax);  // 002EC0D6 mov ecx, [eax]
    c.edx = R32(c.ecx + 0x7Cu);  // 002EC0D8 mov edx, [ecx+0x7C]
    Push(c, c.ebx);  // 002EC0DB push ebx
    Push(c, c.edx);  // 002EC0DC push edx
    c.ecx = c.esp + 0x30u;  // 002EC0DD lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 002EC0E1 push ecx
    c.edx = c.eax + 0x110u;  // 002EC0E2 lea edx, [eax+0x110]
    Push(c, c.edx);  // 002EC0E8 push edx
    c.eax = c.eax + 0x100u;  // 002EC0E9 add eax, 0x100
    Push(c, c.eax);  // 002EC0EE push eax
    c.eax = c.esp + 0x2Cu;  // 002EC0EF lea eax, [esp+0x2C]
    Push(c, c.eax);  // 002EC0F3 push eax
    c.ecx = c.esp + 0x50u;  // 002EC0F4 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 002EC0F8 push ecx
    CallAt(c, 0x002EA190, 0x002EC0FE);  // 002EC0F9 call 0x002EA190
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002EC0FE movss xmm0, dword ptr [esp+0x30]
    c.esp = c.esp + 0x24u;  // 002EC104 add esp, 0x24
    fa = c.xmm[0].f[0]; fb = F(0x83EBC4u);
    c.ecx = 0x10u;  // 002EC10E mov ecx, 0x10
    c.esi = c.esp + 0x30u;  // 002EC113 lea esi, [esp+0x30]
    c.edi = 0x95FFC0u;  // 002EC117 mov edi, 0x95FFC0
    x86_rep_movs(c, kernel::g_base, 4);  // 002EC11C rep movsd
    if (!(fa > fb)) {  // 002EC11E jnbe 0x002EC131
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x6Cu)));  // 002EC120 mov al, byte ptr [esp+0x6C]
        if ((c.eax & 0xFF) != 0) goto loc_002EC046;  // 002EC126 jnz 0x002EC046
        goto loc_002EBFC2;  // 002EC12C jmp 0x002EBFC2
    }
    c.esi = R32(0x92EFF4u);  // 002EC131 mov esi, [0x0092EFF4]
    c.edx = R32(c.esi);  // 002EC137 mov edx, [esi]
    c.xmm[0] = X86Xmm{};  // 002EC139 xorps xmm0, xmm0
    c.ebx = 0u;  // 002EC13C xor ebx, ebx
    W32(c.edx + 0x60u, c.ebx);  // 002EC13E mov [edx+0x60], ebx
    W32(0x95FFB0u, c.ebx);  // 002EC141 mov [0x0095FFB0], ebx
    W32(0x95FFACu, c.ebx);  // 002EC147 mov [0x0095FFAC], ebx
    c.eax = R32(c.esi);  // 002EC14D mov eax, [esi]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFDFFFu);  // 002EC14F and dword ptr [eax+0x2C], 0xFFFFDFFF
    c.eax = R32(c.esi);  // 002EC156 mov eax, [esi]
    W32(c.eax + 0x74u, c.xmm[0].u[0]);  // 002EC158 movss [eax+0x74], xmm0
    goto loc_002EBFCA;  // 002EC15D jmp 0x002EBFCA
loc_002EC162:
    c.ecx = 0x10u;  // 002EC162 mov ecx, 0x10
    c.esi = c.esp + 0x30u;  // 002EC167 lea esi, [esp+0x30]
    c.edi = 0x95FFC0u;  // 002EC16B mov edi, 0x95FFC0
    x86_rep_movs(c, kernel::g_base, 4);  // 002EC170 rep movsd
    c.esi = R32(0x92EFF4u);  // 002EC172 mov esi, [0x0092EFF4]
loc_002EC178:
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 002EC178 movss xmm0, dword ptr [esp+0x50]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002EC185 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002EC189 jp 0x002EC1A3
        c.edx = R32(c.esi);  // 002EC18B mov edx, [esi]
        W32(c.edx + 0x60u, c.ebx);  // 002EC18D mov [edx+0x60], ebx
        W32(0x95FFB0u, c.ebx);  // 002EC190 mov [0x0095FFB0], ebx
        W32(0x95FFACu, c.ebx);  // 002EC196 mov [0x0095FFAC], ebx
        c.edi = Pop(c);  // 002EC19C pop edi
        c.esi = Pop(c);  // 002EC19D pop esi
        c.ebx = Pop(c);  // 002EC19E pop ebx
        c.esp = c.ebp;  // 002EC19F mov esp, ebp
        c.ebp = Pop(c);  // 002EC1A1 pop ebp
        return Ret(c);  // 002EC1A2 ret
    }
    c.eax = R32(c.esi);  // 002EC1A3 mov eax, [esi]
    ua = uint32_t(R8(c.eax + 0x2Cu)); ub = 0x10u;
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 002EC1A9 movss xmm0, dword ptr [esp+0x48]
    if ((ua & ub) != 0) goto loc_002EC205;  // 002EC1AF jnz 0x002EC205
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002EC1B1 movss xmm1, dword ptr [eax+0x18]
    if (!(c.xmm[1].f[0] > F(0x83EAFCu))) goto loc_002EC205;  // 002EC1BD jbe 0x002EC205
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 002EC1BF movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x40u));  // 002EC1C4 mulss xmm1, [esp+0x40]
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 002EC1CA movss xmm2, dword ptr [eax+0x14]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x44u));  // 002EC1CF mulss xmm2, [esp+0x44]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002EC1D5 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.eax + 0x18u));  // 002EC1D9 movss xmm2, dword ptr [eax+0x18]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002EC1DE mulss xmm2, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002EC1E2 addss xmm1, xmm2
    if (!(c.xmm[1].f[0] > F(0x83EB98u))) goto loc_002EC205;  // 002EC1ED jbe 0x002EC205
    W32(c.eax + 0x60u, c.ebx);  // 002EC1EF mov [eax+0x60], ebx
    W32(0x95FFB0u, c.ebx);  // 002EC1F2 mov [0x0095FFB0], ebx
    W32(0x95FFACu, c.ebx);  // 002EC1F8 mov [0x0095FFAC], ebx
    c.edi = Pop(c);  // 002EC1FE pop edi
    c.esi = Pop(c);  // 002EC1FF pop esi
    c.ebx = Pop(c);  // 002EC200 pop ebx
    c.esp = c.ebp;  // 002EC201 mov esp, ebp
    c.ebp = Pop(c);  // 002EC203 pop ebp
    return Ret(c);  // 002EC204 ret
loc_002EC205:
    LoadSS(c, 1, R32(0x83ED28u));  // 002EC205 movss xmm1, dword ptr [0x0083ED28]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002EC210 jbe 0x002EC23F
        c.xmm[0] = X86Xmm{};  // 002EC212 xorps xmm0, xmm0
        W32(c.eax + 0x60u, c.ebx);  // 002EC215 mov [eax+0x60], ebx
        W32(0x95FFB0u, 0x1u);  // 002EC218 mov dword ptr [0x0095FFB0], 0x01
        W32(0x95FFACu, c.ebx);  // 002EC222 mov [0x0095FFAC], ebx
        c.eax = R32(c.esi);  // 002EC228 mov eax, [esi]
        W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFDFFFu);  // 002EC22A and dword ptr [eax+0x2C], 0xFFFFDFFF
        c.eax = R32(c.esi);  // 002EC231 mov eax, [esi]
        W32(c.eax + 0x74u, c.xmm[0].u[0]);  // 002EC233 movss [eax+0x74], xmm0
        c.edi = Pop(c);  // 002EC238 pop edi
        c.esi = Pop(c);  // 002EC239 pop esi
        c.ebx = Pop(c);  // 002EC23A pop ebx
        c.esp = c.ebp;  // 002EC23B mov esp, ebp
        c.ebp = Pop(c);  // 002EC23D pop ebp
        return Ret(c);  // 002EC23E ret
    }
    c.eax = 0x1u;  // 002EC23F mov eax, 0x01
    W32(0x95FFB0u, c.eax);  // 002EC244 mov [0x0095FFB0], eax
    W32(0x95FFACu, c.eax);  // 002EC249 mov [0x0095FFAC], eax
    c.ecx = R32(c.esi);  // 002EC24E mov ecx, [esi]
    if (R32(c.ecx + 0x60u) == c.ebx) {  // 002EC253 jnz 0x002EC25A
        CallAt(c, 0x002BC990, 0x002EC25A);  // 002EC255 call 0x002BC990
    }
    c.edx = R32(c.esi);  // 002EC25A mov edx, [esi]
    c.eax = R32(c.esp + 0x60u);  // 002EC25C mov eax, [esp+0x60]
    W32(c.edx + 0x60u, c.eax);  // 002EC260 mov [edx+0x60], eax
    c.ecx = R32(c.esp + 0x60u);  // 002EC263 mov ecx, [esp+0x60]
    Push(c, c.ecx);  // 002EC267 push ecx
    CallAt(c, 0x002BCDA0, 0x002EC26D);  // 002EC268 call 0x002BCDA0
    c.esp = c.esp + 0x4u;  // 002EC26D add esp, 0x04
    c.edi = Pop(c);  // 002EC270 pop edi
    c.esi = Pop(c);  // 002EC271 pop esi
    c.ebx = Pop(c);  // 002EC272 pop ebx
    c.esp = c.ebp;  // 002EC273 mov esp, ebp
    c.ebp = Pop(c);  // 002EC275 pop ebp
    return Ret(c);  // 002EC276 ret
}

// PM_StepSlideMove (002EC330)
// the move with steps (Q3 PM_StepSlideMove): PM_SlideMove; when it hit something on the ground, or mantling
// (flag 0x2000, up to ps +0x74 plus 0x0083f05c), the move is tried again from a step up (0x0083eb00, 0x0083eb98
// with flag 1) and stepped back down (and 0x0083eef8 more on the ground), kept when it went further (by
// 0x0083eb88) than the plain one or the mantle is not done; a step onto an entity with +0x23c set is undone; a
// mantle's rise is limited to its height (the speed of a jump to it); a step of more than half a unit, unless
// prone or blocked (0x002e2a30), is the event 0x91 with its height clamped to -16..24, slows the velocity and with
// more than 3 units on the ground and a footstep sound advances the bob cycle (ps +0x28) with its footstep event
void PM_StepSlideMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002EC330 push ebp
    c.ebp = c.esp;  // 002EC331 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002EC333 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB4u;  // 002EC336 sub esp, 0xB4
    c.edx = R32(0x92EFF4u);  // 002EC33C mov edx, [0x0092EFF4]
    c.eax = R32(c.edx);  // 002EC342 mov eax, [edx]
    c.xmm[0] = X86Xmm{};  // 002EC344 xorps xmm0, xmm0
    Push(c, c.ebx);  // 002EC347 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002EC348 mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 002EC34B push esi
    c.esi = 0u;  // 002EC34C xor esi, esi
    W32(c.esp + 0x9Cu, c.esi);  // 002EC34E mov [esp+0x9C], esi
    W32(c.esp + 0xA0u, c.esi);  // 002EC355 mov [esp+0xA0], esi
    c.ecx = R32(c.eax + 0x2Cu);  // 002EC35C mov ecx, [eax+0x2C]
    ua = (c.ecx & 0xFF); ub = 0x10u;
    Push(c, c.edi);  // 002EC362 push edi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002EC363 movss [esp+0x18], xmm0
    W32(c.esp + 0xCu, c.esi);  // 002EC369 mov [esp+0x0C], esi
    c.edi = 0xFFFFDFFFu;  // 002EC36D mov edi, 0xFFFFDFFF
    if ((ua & ub) != 0) {  // 002EC372 jz 0x002EC386
        c.ecx = c.ecx & c.edi;  // 002EC374 and ecx, edi
        W32(c.eax + 0x2Cu, c.ecx);  // 002EC376 mov [eax+0x2C], ecx
        c.eax = R32(c.edx);  // 002EC379 mov eax, [edx]
        W32(c.esp + 0x1Cu, c.esi);  // 002EC37B mov [esp+0x1C], esi
        W32(c.eax + 0x74u, c.xmm[0].u[0]);  // 002EC37F movss [eax+0x74], xmm0
        goto loc_002EC3B6;  // 002EC384 jmp 0x002EC3B6
    }
    if (R32(0x95FFB0u) != c.esi) {  // 002EC38C jz 0x002EC398
        W32(c.esp + 0x1Cu, 0x1u);  // 002EC38E mov dword ptr [esp+0x1C], 0x01
        goto loc_002EC3B6;  // 002EC396 jmp 0x002EC3B6
    }
    ua = ((c.ecx >> 8) & 0xFF); ub = 0x20u;
    W32(c.esp + 0x1Cu, 0x0u);  // 002EC39B mov dword ptr [esp+0x1C], 0x00
    if ((ua & ub) == 0) goto loc_002EC3B6;  // 002EC3A3 jz 0x002EC3B6
    c.ecx = R32(c.eax + 0x30u);  // 002EC3A5 mov ecx, [eax+0x30]
    if (c.ecx == 0) goto loc_002EC3B6;  // 002EC3AA jz 0x002EC3B6
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & c.edi);  // 002EC3AC and [eax+0x2C], edi
    c.ecx = R32(c.edx);  // 002EC3AF mov ecx, [edx]
    W32(c.ecx + 0x74u, c.xmm[0].u[0]);  // 002EC3B1 movss [ecx+0x74], xmm0
loc_002EC3B6:
    c.eax = R32(c.edx);  // 002EC3B6 mov eax, [edx]
    LoadSS(c, 0, R32(c.eax));  // 002EC3B8 movss xmm0, dword ptr [eax]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002EC3BC movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002EC3C2 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002EC3C7 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002EC3CD movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002EC3D2 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002EC3D8 movss xmm0, dword ptr [eax+0x10]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 002EC3DD movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002EC3E3 movss xmm0, dword ptr [eax+0x14]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 002EC3E8 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 002EC3EE movss xmm0, dword ptr [eax+0x18]
    Push(c, c.ebx);  // 002EC3F3 push ebx
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 002EC3F4 movss [esp+0x6C], xmm0
    CallAt(c, 0x002EAC90, 0x002EC3FF);  // 002EC3FA call 0x002EAC90
    c.ecx = R32(0x92EFF4u);  // 002EC3FF mov ecx, [0x0092EFF4]
    c.edx = R32(c.ecx);  // 002EC405 mov edx, [ecx]
    LoadSS(c, 2, R32(0x83EB00u));  // 002EC407 movss xmm2, dword ptr [0x0083EB00]
    c.esi = c.eax;  // 002EC40F mov esi, eax
    c.eax = R32(c.edx + 0x2Cu);  // 002EC411 mov eax, [edx+0x2C]
    c.esp = c.esp + 0x4u;  // 002EC414 add esp, 0x04
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 002EC419 jz 0x002EC42B
        LoadSS(c, 0, R32(0x83EB98u));  // 002EC41B movss xmm0, dword ptr [0x0083EB98]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002EC423 movss [esp+0x14], xmm0
        goto loc_002EC431;  // 002EC429 jmp 0x002EC431
    }
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002EC42B movss [esp+0x14], xmm2
loc_002EC431:
    if (R32(c.edx + 0x60u) != 0x0u) goto loc_002EC4D4;  // 002EC435 jnz 0x002EC4D4
    if ((((c.eax >> 8) & 0xFF) & 0x20u) == 0) goto loc_002EC459;  // 002EC43E jz 0x002EC459
    c.eax = R32(c.edx + 0x30u);  // 002EC440 mov eax, [edx+0x30]
    if (c.eax == 0) goto loc_002EC459;  // 002EC445 jz 0x002EC459
    c.eax = R32(c.edx + 0x2Cu);  // 002EC447 mov eax, [edx+0x2C]
    c.xmm[0] = X86Xmm{};  // 002EC44A xorps xmm0, xmm0
    c.eax = c.eax & c.edi;  // 002EC44D and eax, edi
    W32(c.edx + 0x2Cu, c.eax);  // 002EC44F mov [edx+0x2C], eax
    c.edx = R32(c.ecx);  // 002EC452 mov edx, [ecx]
    W32(c.edx + 0x74u, c.xmm[0].u[0]);  // 002EC454 movss [edx+0x74], xmm0
loc_002EC459:
    ua = c.esi;
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002EC45B movss xmm0, dword ptr [esp+0x28]
    if (ua == 0) goto loc_002EC4B3;  // 002EC461 jz 0x002EC4B3
    c.edx = R32(c.ecx);  // 002EC463 mov edx, [ecx]
    c.eax = R32(c.edx + 0x2Cu);  // 002EC465 mov eax, [edx+0x2C]
    if ((((c.eax >> 8) & 0xFF) & 0x20u) == 0) goto loc_002EC4B3;  // 002EC46B jz 0x002EC4B3
    LoadSS(c, 1, R32(c.edx + 0x74u));  // 002EC46D movss xmm1, dword ptr [edx+0x74]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83F05Cu));  // 002EC472 addss xmm1, [0x0083F05C]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002EC4B3;  // 002EC47D jbe 0x002EC4B3
    c.xmm[3] = c.xmm[0];  // 002EC47F movaps xmm3, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002EC482 addss xmm3, xmm2
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002EC489 movss [esp+0x14], xmm2
    if (fa > fb) {  // 002EC48F jbe 0x002EC4AC
        LoadSS(c, 2, R32(0x83EB20u));  // 002EC491 movss xmm2, dword ptr [0x0083EB20]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002EC499 subss xmm1, xmm0
        fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002EC4A0 movss [esp+0x14], xmm1
        if (fa > fb) goto loc_002ECC6E;  // 002EC4A6 jnbe 0x002ECC6E
    }
    c.edi = 0x1u;  // 002EC4AC mov edi, 0x01
    goto loc_002EC4DE;  // 002EC4B1 jmp 0x002EC4DE
loc_002EC4B3:
    c.edx = R32(c.ecx);  // 002EC4B3 mov edx, [ecx]
    if ((uint32_t(R8(c.edx + 0x2Cu)) & 0x10u) == 0) goto loc_002ECC6E;  // 002EC4B9 jz 0x002ECC6E
    LoadSS(c, 1, R32(c.edx + 0x18u));  // 002EC4BF movss xmm1, dword ptr [edx+0x18]
    if (c.xmm[1].f[0] > F(0x83EAFCu)) goto loc_002EC4DA;  // 002EC4CB jnbe 0x002EC4DA
    c.edi = Pop(c);  // 002EC4CD pop edi
    c.esi = Pop(c);  // 002EC4CE pop esi
    c.ebx = Pop(c);  // 002EC4CF pop ebx
    c.esp = c.ebp;  // 002EC4D0 mov esp, ebp
    c.ebp = Pop(c);  // 002EC4D2 pop ebp
    return Ret(c);  // 002EC4D3 ret
loc_002EC4D4:
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002EC4D4 movss xmm0, dword ptr [esp+0x28]
loc_002EC4DA:
    c.edi = R32(c.esp + 0xCu);  // 002EC4DA mov edi, [esp+0x0C]
loc_002EC4DE:
    ua = c.esi;
    LoadSS(c, 3, R32(c.edx + 0x8u));  // 002EC4E0 movss xmm3, dword ptr [edx+0x08]
    LoadSS(c, 1, R32(c.edx));  // 002EC4E5 movss xmm1, dword ptr [edx]
    LoadSS(c, 2, R32(c.edx + 0x4u));  // 002EC4E9 movss xmm2, dword ptr [edx+0x04]
    W32(c.esp + 0x38u, c.xmm[3].u[0]);  // 002EC4EE movss [esp+0x38], xmm3
    LoadSS(c, 3, R32(c.edx + 0x10u));  // 002EC4F4 movss xmm3, dword ptr [edx+0x10]
    W32(c.esp + 0x40u, c.xmm[3].u[0]);  // 002EC4F9 movss [esp+0x40], xmm3
    LoadSS(c, 3, R32(c.edx + 0x14u));  // 002EC4FF movss xmm3, dword ptr [edx+0x14]
    W32(c.esp + 0x44u, c.xmm[3].u[0]);  // 002EC504 movss [esp+0x44], xmm3
    LoadSS(c, 3, R32(c.edx + 0x18u));  // 002EC50A movss xmm3, dword ptr [edx+0x18]
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002EC50F movss [esp+0x30], xmm1
    W32(c.esp + 0x48u, c.xmm[3].u[0]);  // 002EC515 movss [esp+0x48], xmm3
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 002EC51B movss xmm3, dword ptr [esp+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002EC521 subss xmm1, xmm3
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002EC525 movss [esp+0x0C], xmm1
    c.xmm[1] = c.xmm[2];  // 002EC52B movaps xmm1, xmm2
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 002EC52E movss [esp+0x34], xmm2
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 002EC534 movss xmm2, dword ptr [esp+0x24]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002EC53A subss xmm1, xmm2
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002EC53E movss [esp+0x10], xmm1
    if (ua == 0) goto loc_002EC648;  // 002EC544 jz 0x002EC648
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 002EC54A addss xmm0, [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB20u));  // 002EC550 addss xmm0, [0x0083EB20]
    W32(c.esp + 0xB0u, c.xmm[3].u[0]);  // 002EC558 movss [esp+0xB0], xmm3
    W32(c.esp + 0xB4u, c.xmm[2].u[0]);  // 002EC561 movss [esp+0xB4], xmm2
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 002EC56A movss [esp+0xB8], xmm0
    c.eax = R32(c.ecx + 0x5Cu);  // 002EC573 mov eax, [ecx+0x5C]
    c.edx = R32(c.ecx);  // 002EC576 mov edx, [ecx]
    Push(c, c.eax);  // 002EC578 push eax
    c.eax = R32(c.edx + 0x7Cu);  // 002EC579 mov eax, [edx+0x7C]
    Push(c, c.eax);  // 002EC57C push eax
    c.edx = c.esp + 0xB8u;  // 002EC57D lea edx, [esp+0xB8]
    Push(c, c.edx);  // 002EC584 push edx
    c.eax = c.ecx + 0x110u;  // 002EC585 lea eax, [ecx+0x110]
    Push(c, c.eax);  // 002EC58B push eax
    c.ecx = c.ecx + 0x100u;  // 002EC58C add ecx, 0x100
    Push(c, c.ecx);  // 002EC592 push ecx
    c.ecx = c.esp + 0x34u;  // 002EC593 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 002EC597 push ecx
    c.edx = c.esp + 0x88u;  // 002EC598 lea edx, [esp+0x88]
    Push(c, c.edx);  // 002EC59F push edx
    CallAt(c, 0x002EA190, 0x002EC5A5);  // 002EC5A0 call 0x002EA190
    LoadSS(c, 1, R32(0x83EB20u));  // 002EC5A5 movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002EC5AD movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EC5B3 addss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xACu));  // 002EC5B7 mulss xmm0, [esp+0xAC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002EC5C0 subss xmm0, xmm1
    c.esp = c.esp + 0x1Cu;  // 002EC5C4 add esp, 0x1C
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002EC5CA movss [esp+0x18], xmm0
    if (fa > fb) {  // 002EC5D0 jbe 0x002EC5DD
        c.xmm[0] = X86Xmm{};  // 002EC5D2 xorps xmm0, xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002EC5D5 movss [esp+0x18], xmm0
        goto loc_002EC642;  // 002EC5DB jmp 0x002EC642
    }
    c.eax = R32(0x92EFF4u);  // 002EC5DD mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002EC5E2 mov ecx, [eax]
    LoadSS(c, 1, R32(c.esp + 0xB0u));  // 002EC5E4 movss xmm1, dword ptr [esp+0xB0]
    W32(c.ecx, c.xmm[1].u[0]);  // 002EC5ED movss [ecx], xmm1
    c.edx = R32(c.eax);  // 002EC5F1 mov edx, [eax]
    LoadSS(c, 1, R32(c.esp + 0xB4u));  // 002EC5F3 movss xmm1, dword ptr [esp+0xB4]
    W32(c.edx + 0x4u, c.xmm[1].u[0]);  // 002EC5FC movss [edx+0x04], xmm1
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 002EC601 movss xmm1, dword ptr [esp+0x28]
    c.ecx = R32(c.eax);  // 002EC607 mov ecx, [eax]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EC609 addss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 002EC60D movss xmm0, dword ptr [esp+0x60]
    W32(c.ecx + 0x8u, c.xmm[1].u[0]);  // 002EC613 movss [ecx+0x08], xmm1
    c.edx = R32(c.eax);  // 002EC618 mov edx, [eax]
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 002EC61A movss [edx+0x10], xmm0
    c.ecx = R32(c.eax);  // 002EC61F mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 002EC621 movss xmm0, dword ptr [esp+0x64]
    W32(c.ecx + 0x14u, c.xmm[0].u[0]);  // 002EC627 movss [ecx+0x14], xmm0
    c.edx = R32(c.eax);  // 002EC62C mov edx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 002EC62E movss xmm0, dword ptr [esp+0x68]
    Push(c, c.ebx);  // 002EC634 push ebx
    W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 002EC635 movss [edx+0x18], xmm0
    CallAt(c, 0x002EAC90, 0x002EC63F);  // 002EC63A call 0x002EAC90
    c.esp = c.esp + 0x4u;  // 002EC63F add esp, 0x04
loc_002EC642:
    c.ecx = R32(0x92EFF4u);  // 002EC642 mov ecx, [0x0092EFF4]
loc_002EC648:
    c.esi = R32(c.esp + 0x1Cu);  // 002EC648 mov esi, [esp+0x1C]
    if (c.esi == 0) {  // 002EC64E jnz 0x002EC667
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 002EC650 movss xmm0, dword ptr [esp+0x18]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002EC65D lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002EC86A;  // 002EC661 jnp 0x002EC86A
    }
    ua = c.esi;
    c.eax = R32(c.ecx);  // 002EC669 mov eax, [ecx]
    LoadSS(c, 0, R32(c.eax));  // 002EC66B movss xmm0, dword ptr [eax]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002EC66F movss [esp+0x50], xmm0
    c.edx = R32(c.ecx);  // 002EC675 mov edx, [ecx]
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 002EC677 movss xmm0, dword ptr [edx+0x04]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002EC67C movss [esp+0x54], xmm0
    c.eax = R32(c.ecx);  // 002EC682 mov eax, [ecx]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002EC684 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 002EC689 subss xmm0, [esp+0x18]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 002EC68F movss [esp+0x58], xmm0
    if (ua != 0) {  // 002EC695 jz 0x002EC6A5
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EEF8u);  // 002EC697 subss xmm0, [0x0083EEF8]
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 002EC69F movss [esp+0x58], xmm0
    }
    c.eax = R32(c.ecx);  // 002EC6A5 mov eax, [ecx]
    c.edx = R32(c.ecx + 0x5Cu);  // 002EC6A7 mov edx, [ecx+0x5C]
    Push(c, c.edx);  // 002EC6AA push edx
    c.edx = R32(c.eax + 0x7Cu);  // 002EC6AB mov edx, [eax+0x7C]
    Push(c, c.edx);  // 002EC6AE push edx
    c.edx = c.esp + 0x58u;  // 002EC6AF lea edx, [esp+0x58]
    Push(c, c.edx);  // 002EC6B3 push edx
    c.edx = c.ecx + 0x110u;  // 002EC6B4 lea edx, [ecx+0x110]
    Push(c, c.edx);  // 002EC6BA push edx
    c.ecx = c.ecx + 0x100u;  // 002EC6BB add ecx, 0x100
    Push(c, c.ecx);  // 002EC6C1 push ecx
    Push(c, c.eax);  // 002EC6C2 push eax
    c.eax = c.esp + 0x88u;  // 002EC6C3 lea eax, [esp+0x88]
    Push(c, c.eax);  // 002EC6CA push eax
    CallAt(c, 0x002EA190, 0x002EC6D0);  // 002EC6CB call 0x002EA190
    c.ecx = R32(c.esp + 0xBCu);  // 002EC6D0 mov ecx, [esp+0xBC]
    c.esp = c.esp + 0x1Cu;  // 002EC6D7 add esp, 0x1C
    if (c.ecx == 0) goto loc_002EC76A;  // 002EC6DC jz 0x002EC76A
    c.eax = c.ecx;  // 002EC6E2 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002EC6E4 and eax, 0xFFF
    c.edx = 0u;  // 002EC6E9 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002EC707;  // 002EC6F0 jnl 0x002EC707
    c.ebx = R32(c.eax * 8 + 0x97A96Cu);  // 002EC6F2 mov ebx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002EC6F9 shr ecx, 0x0C
    if (c.ecx != c.ebx) goto loc_002EC707;  // 002EC6FE jnz 0x002EC707
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 002EC700 mov edx, [eax*8+0x97A968]
loc_002EC707:
    c.eax = R32(c.edx + 0x23Cu);  // 002EC707 mov eax, [edx+0x23C]
    if (c.eax == 0) goto loc_002EC76A;  // 002EC70F jz 0x002EC76A
    c.eax = R32(0x92EFF4u);  // 002EC711 mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002EC716 mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002EC718 movss xmm0, dword ptr [esp+0x30]
    W32(c.ecx, c.xmm[0].u[0]);  // 002EC71E movss [ecx], xmm0
    c.edx = R32(c.eax);  // 002EC722 mov edx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002EC724 movss xmm0, dword ptr [esp+0x34]
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 002EC72A movss [edx+0x04], xmm0
    c.ecx = R32(c.eax);  // 002EC72F mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002EC731 movss xmm0, dword ptr [esp+0x38]
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002EC737 movss [ecx+0x08], xmm0
    c.edx = R32(c.eax);  // 002EC73C mov edx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002EC73E movss xmm0, dword ptr [esp+0x40]
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 002EC744 movss [edx+0x10], xmm0
    c.ecx = R32(c.eax);  // 002EC749 mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 002EC74B movss xmm0, dword ptr [esp+0x44]
    W32(c.ecx + 0x14u, c.xmm[0].u[0]);  // 002EC751 movss [ecx+0x14], xmm0
    c.edx = R32(c.eax);  // 002EC756 mov edx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 002EC758 movss xmm0, dword ptr [esp+0x48]
    W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 002EC75E movss [edx+0x18], xmm0
    c.edi = Pop(c);  // 002EC763 pop edi
    c.esi = Pop(c);  // 002EC764 pop esi
    c.ebx = Pop(c);  // 002EC765 pop ebx
    c.esp = c.ebp;  // 002EC766 mov esp, ebp
    c.ebp = Pop(c);  // 002EC768 pop ebp
    return Ret(c);  // 002EC769 ret
loc_002EC76A:
    LoadSS(c, 0, R32(0x83EB20u));  // 002EC76A movss xmm0, dword ptr [0x0083EB20]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x90u);
    c.ecx = R32(0x92EFF4u);  // 002EC77A mov ecx, [0x0092EFF4]
    if (!(fa > fb)) goto loc_002EC847;  // 002EC780 jbe 0x002EC847
    c.eax = R32(c.ecx);  // 002EC786 mov eax, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 002EC788 movss xmm0, dword ptr [esp+0x70]
    W32(c.eax, c.xmm[0].u[0]);  // 002EC78E movss [eax], xmm0
    c.edx = R32(c.ecx);  // 002EC792 mov edx, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 002EC794 movss xmm0, dword ptr [esp+0x74]
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 002EC79A movss [edx+0x04], xmm0
    c.eax = R32(c.ecx);  // 002EC79F mov eax, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 002EC7A1 movss xmm0, dword ptr [esp+0x78]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002EC7A7 movss [eax+0x08], xmm0
    c.eax = R32(c.ecx);  // 002EC7AC mov eax, [ecx]
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 002EC7AE movss xmm1, dword ptr [esp+0x80]
    LoadSS(c, 2, R32(c.esp + 0x84u));  // 002EC7B7 movss xmm2, dword ptr [esp+0x84]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x14u));  // 002EC7C0 mulss xmm2, [eax+0x14]
    c.xmm[0] = c.xmm[1];  // 002EC7C5 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x10u));  // 002EC7C8 mulss xmm0, [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EC7CD addss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + 0x88u));  // 002EC7D1 movss xmm2, dword ptr [esp+0x88]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x18u));  // 002EC7DA mulss xmm2, [eax+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EC7DF addss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 002EC7E3 xorps xmm2, xmm2
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 002EC7E9 jbe 0x002EC7F5
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1BCu));  // 002EC7EB mulss xmm0, [0x0083F1BC]
        goto loc_002EC7FD;  // 002EC7F3 jmp 0x002EC7FD
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1B8u));  // 002EC7F5 mulss xmm0, [0x0083F1B8]
loc_002EC7FD:
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 002EC7FD movss xmm2, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EC802 mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002EC806 subss xmm2, xmm1
    W32(c.eax + 0x10u, c.xmm[2].u[0]);  // 002EC80A movss [eax+0x10], xmm2
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 002EC80F movss xmm1, dword ptr [esp+0x84]
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 002EC818 movss xmm2, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EC81D mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002EC821 subss xmm2, xmm1
    W32(c.eax + 0x14u, c.xmm[2].u[0]);  // 002EC825 movss [eax+0x14], xmm2
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 002EC82A movss xmm1, dword ptr [esp+0x88]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EC833 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 002EC837 movss xmm0, dword ptr [eax+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002EC83C subss xmm0, xmm1
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002EC840 movss [eax+0x18], xmm0
    goto loc_002EC86A;  // 002EC845 jmp 0x002EC86A
loc_002EC847:
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002EC847 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002EC854 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002EC86A;  // 002EC858 jnp 0x002EC86A
    c.eax = R32(c.ecx);  // 002EC85A mov eax, [ecx]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002EC85C movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002EC861 subss xmm1, xmm0
    W32(c.eax + 0x8u, c.xmm[1].u[0]);  // 002EC865 movss [eax+0x08], xmm1
loc_002EC86A:
    c.eax = R32(c.ecx);  // 002EC86A mov eax, [ecx]
    LoadSS(c, 0, R32(c.eax));  // 002EC86C movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 002EC870 subss xmm0, [esp+0x20]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002EC876 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x24u);  // 002EC87B subss xmm1, [esp+0x24]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x10u));  // 002EC881 mulss xmm0, [eax+0x10]
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 002EC886 movss xmm2, dword ptr [eax+0x14]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002EC88B mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 002EC88F movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x10u));  // 002EC894 mulss xmm1, [esp+0x10]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002EC89A addss xmm2, xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002EC89E movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x10u));  // 002EC8A4 mulss xmm0, [eax+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EC8A9 addss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EB88u));  // 002EC8AD addss xmm1, [0x0083EB88]
    if (!(c.xmm[1].f[0] >= c.xmm[2].f[0])) {  // 002EC8B8 jnb 0x002EC8DD
        if (c.edi == 0) goto loc_002ECAD2;  // 002EC8BC jz 0x002ECAD2
        LoadSS(c, 0, R32(c.eax + 0x74u));  // 002EC8C2 movss xmm0, dword ptr [eax+0x74]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F05Cu));  // 002EC8C7 addss xmm0, [0x0083F05C]
        LoadSS(c, 1, R32(c.eax + 0x8u));  // 002EC8CF movss xmm1, dword ptr [eax+0x08]
        if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002ECA68;  // 002EC8D7 jb 0x002ECA68
    }
    ua = c.esi;
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002EC8DF movss xmm0, dword ptr [esp+0x30]
    W32(c.eax, c.xmm[0].u[0]);  // 002EC8E5 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 002EC8E9 mov edx, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002EC8EB movss xmm0, dword ptr [esp+0x34]
    W32(c.edx + 0x4u, c.xmm[0].u[0]);  // 002EC8F1 movss [edx+0x04], xmm0
    c.eax = R32(c.ecx);  // 002EC8F6 mov eax, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002EC8F8 movss xmm0, dword ptr [esp+0x38]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002EC8FE movss [eax+0x08], xmm0
    c.edx = R32(c.ecx);  // 002EC903 mov edx, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 002EC905 movss xmm0, dword ptr [esp+0x40]
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 002EC90B movss [edx+0x10], xmm0
    c.eax = R32(c.ecx);  // 002EC910 mov eax, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 002EC912 movss xmm0, dword ptr [esp+0x44]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002EC918 movss [eax+0x14], xmm0
    c.edx = R32(c.ecx);  // 002EC91D mov edx, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 002EC91F movss xmm0, dword ptr [esp+0x48]
    W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 002EC925 movss [edx+0x18], xmm0
    if (ua == 0) goto loc_002ECA68;  // 002EC92A jz 0x002ECA68
    c.eax = R32(c.ecx);  // 002EC930 mov eax, [ecx]
    LoadSS(c, 0, R32(c.eax));  // 002EC932 movss xmm0, dword ptr [eax]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 002EC936 movss [esp+0x50], xmm0
    c.edx = R32(c.ecx);  // 002EC93C mov edx, [ecx]
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 002EC93E movss xmm0, dword ptr [edx+0x04]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 002EC943 movss [esp+0x54], xmm0
    c.eax = R32(c.ecx);  // 002EC949 mov eax, [ecx]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002EC94B movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EEF8u);  // 002EC950 subss xmm0, [0x0083EEF8]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 002EC958 movss [esp+0x58], xmm0
    c.eax = R32(c.ecx);  // 002EC95E mov eax, [ecx]
    c.edx = R32(c.ecx + 0x5Cu);  // 002EC960 mov edx, [ecx+0x5C]
    Push(c, c.edx);  // 002EC963 push edx
    c.edx = R32(c.eax + 0x7Cu);  // 002EC964 mov edx, [eax+0x7C]
    Push(c, c.edx);  // 002EC967 push edx
    c.edx = c.esp + 0x58u;  // 002EC968 lea edx, [esp+0x58]
    Push(c, c.edx);  // 002EC96C push edx
    c.edx = c.ecx + 0x110u;  // 002EC96D lea edx, [ecx+0x110]
    Push(c, c.edx);  // 002EC973 push edx
    c.ecx = c.ecx + 0x100u;  // 002EC974 add ecx, 0x100
    Push(c, c.ecx);  // 002EC97A push ecx
    Push(c, c.eax);  // 002EC97B push eax
    c.eax = c.esp + 0x88u;  // 002EC97C lea eax, [esp+0x88]
    Push(c, c.eax);  // 002EC983 push eax
    CallAt(c, 0x002EA190, 0x002EC989);  // 002EC984 call 0x002EA190
    LoadSS(c, 0, R32(0x83EB20u));  // 002EC989 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = R32(0x92EFF4u);  // 002EC991 mov ecx, [0x0092EFF4]
    c.esp = c.esp + 0x1Cu;  // 002EC997 add esp, 0x1C
    if (!(c.xmm[0].f[0] > F(c.esp + 0x90u))) goto loc_002ECA68;  // 002EC9A2 jbe 0x002ECA68
    c.edx = R32(c.ecx);  // 002EC9A8 mov edx, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 002EC9AA movss xmm0, dword ptr [esp+0x70]
    W32(c.edx, c.xmm[0].u[0]);  // 002EC9B0 movss [edx], xmm0
    c.eax = R32(c.ecx);  // 002EC9B4 mov eax, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 002EC9B6 movss xmm0, dword ptr [esp+0x74]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002EC9BC movss [eax+0x04], xmm0
    c.edx = R32(c.ecx);  // 002EC9C1 mov edx, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x78u));  // 002EC9C3 movss xmm0, dword ptr [esp+0x78]
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 002EC9C9 movss [edx+0x08], xmm0
    c.eax = R32(c.ecx);  // 002EC9CE mov eax, [ecx]
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 002EC9D0 movss xmm0, dword ptr [esp+0x84]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x14u));  // 002EC9D9 mulss xmm0, [eax+0x14]
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 002EC9DE movss xmm1, dword ptr [esp+0x88]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002EC9E7 mulss xmm1, [eax+0x18]
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 002EC9EC movss xmm2, dword ptr [eax+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EC9F1 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 002EC9F5 movss xmm1, dword ptr [esp+0x80]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002EC9FE mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002ECA02 addss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 002ECA06 xorps xmm2, xmm2
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 002ECA0C jbe 0x002ECA18
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1BCu));  // 002ECA0E mulss xmm0, [0x0083F1BC]
        goto loc_002ECA20;  // 002ECA16 jmp 0x002ECA20
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1B8u));  // 002ECA18 mulss xmm0, [0x0083F1B8]
loc_002ECA20:
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 002ECA20 movss xmm2, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ECA25 mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002ECA29 subss xmm2, xmm1
    W32(c.eax + 0x10u, c.xmm[2].u[0]);  // 002ECA2D movss [eax+0x10], xmm2
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 002ECA32 movss xmm1, dword ptr [esp+0x84]
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 002ECA3B movss xmm2, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ECA40 mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002ECA44 subss xmm2, xmm1
    W32(c.eax + 0x14u, c.xmm[2].u[0]);  // 002ECA48 movss [eax+0x14], xmm2
    LoadSS(c, 1, R32(c.esp + 0x88u));  // 002ECA4D movss xmm1, dword ptr [esp+0x88]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ECA56 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 002ECA5A movss xmm0, dword ptr [eax+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002ECA5F subss xmm0, xmm1
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002ECA63 movss [eax+0x18], xmm0
loc_002ECA68:
    if (c.edi == 0) goto loc_002ECAD2;  // 002ECA6A jz 0x002ECAD2
    c.eax = R32(c.ecx);  // 002ECA6C mov eax, [ecx]
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002ECA6E movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 002ECA73 subss xmm0, [esp+0x38]
    c.xmm[1] = X86Xmm{};  // 002ECA79 xorps xmm1, xmm1
    if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_002ECAD2;  // 002ECA7F jbe 0x002ECAD2
    LoadSS(c, 0, R32(c.eax + 0x74u));  // 002ECA81 movss xmm0, dword ptr [eax+0x74]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F05Cu));  // 002ECA86 addss xmm0, [0x0083F05C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x8u);  // 002ECA8E subss xmm0, [eax+0x08]
    LoadSS(c, 2, R32(0x83EBF8u));  // 002ECA93 movss xmm2, dword ptr [0x0083EBF8]
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002ECA9E movss [esp+0x0C], xmm0
    if (fa > fb) {  // 002ECAA4 jbe 0x002ECAAD
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002ECAA6 movss [eax+0x18], xmm1
        goto loc_002ECAD2;  // 002ECAAB jmp 0x002ECAD2
    }
    { uint32_t ea = (uint32_t)(c.eax + 0x48u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002ECAAD fild [eax+0x48]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002ECAB0 fld [esp+0x0C]
    { double s = ST(c, 0); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 002ECAB4 fadd st0, st0
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 002ECAB6 fmulp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002ECAB8 fsqrt
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002ECABA fst [esp+0x0C]
    x87_push(c, double(F(c.eax + 0x18u)));  // 002ECABE fld [eax+0x18]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002ECAC1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002ECAC3 fstp st0
    if (!(da > db)) goto loc_002ECAD2;  // 002ECAC5 jbe 0x002ECAD2
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002ECAC7 movss xmm0, dword ptr [esp+0x0C]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002ECACD movss [eax+0x18], xmm0
loc_002ECAD2:
    if (c.esi == 0) goto loc_002ECC6E;  // 002ECAD4 jz 0x002ECC6E
    c.eax = R32(c.ecx);  // 002ECADA mov eax, [ecx]
    if (int32_t(R32(c.eax + 0x24u)) >= int32_t(0x4u)) goto loc_002ECC6E;  // 002ECAE0 jnl 0x002ECC6E
    c.esi = c.esp + 0x60u;  // 002ECAE6 lea esi, [esp+0x60]
    c.eax = c.esp + 0x20u;  // 002ECAEA lea eax, [esp+0x20]
    CallAt(c, 0x002E2A30, 0x002ECAF3);  // 002ECAEE call 0x002E2A30
    if (c.eax == 0) goto loc_002ECC6E;  // 002ECAF5 jz 0x002ECC6E
    c.edi = R32(0x92EFF4u);  // 002ECAFB mov edi, [0x0092EFF4]
    c.ecx = R32(c.edi);  // 002ECB01 mov ecx, [edi]
    x87_push(c, double(F(c.ecx + 0x8u)));  // 002ECB03 fld [ecx+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002ECB06 fsub [esp+0x38]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002ECB0A fst [esp+0x0C]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002ECB0E fabs
    x87_push(c, double(F(0x83EB24u)));  // 002ECB10 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002ECB16 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002ECB18 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002ECB1A fstp st0
    if (!(da > db)) goto loc_002ECC6E;  // 002ECB1C jbe 0x002ECC6E
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002ECB22 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 002ECB28 addss xmm0, [0x0083EB24]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002ECB30 cvttss2si eax, xmm0
    if (c.eax == 0) goto loc_002ECC6E;  // 002ECB36 jz 0x002ECC6E
    if (int32_t(c.eax) < int32_t(0xFFFFFFF0u)) {  // 002ECB3F jnl 0x002ECB48
        c.eax = 0xFFFFFFF0u;  // 002ECB41 mov eax, 0xFFFFFFF0
        goto loc_002ECB52;  // 002ECB46 jmp 0x002ECB52
    }
    if (int32_t(c.eax) <= int32_t(0x18u)) goto loc_002ECB52;  // 002ECB4B jle 0x002ECB52
    c.eax = 0x18u;  // 002ECB4D mov eax, 0x18
loc_002ECB52:
    c.edx = R32(c.ecx + 0xC4u);  // 002ECB52 mov edx, [ecx+0xC4]
    c.edx = c.edx & 0x3u;  // 002ECB58 and edx, 0x03
    W32(c.ecx + c.edx * 4 + 0xC8u, 0x91u);  // 002ECB5B mov dword ptr [ecx+edx*4+0xC8], 0x91
    c.esi = R32(c.ecx + 0xC4u);  // 002ECB66 mov esi, [ecx+0xC4]
    c.eax = c.eax + 0x80u;  // 002ECB6C add eax, 0x80
    c.edx = (c.eax & 0xFF);  // 002ECB71 movzx edx, al
    c.esi = c.esi & 0x3u;  // 002ECB74 and esi, 0x03
    W32(c.ecx + c.esi * 4 + 0xD8u, c.edx);  // 002ECB77 mov [ecx+esi*4+0xD8], edx
    W32(c.ecx + 0xC4u, R32(c.ecx + 0xC4u) + 1u);  // 002ECB7E inc [ecx+0xC4]
    c.ecx = R32(c.edi);  // 002ECB84 mov ecx, [edi]
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 002ECB86 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 002ECB8B subss xmm0, [esp+0x28]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002ECB91 movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 002ECB97 mov edx, [esp+0x0C]
    LoadSS(c, 0, R32(0x83EB20u));  // 002ECB9B movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.edx & 0x7FFFFFFFu;  // 002ECBA3 and edx, 0x7FFFFFFF
    W32(c.esp + 0xCu, c.edx);  // 002ECBA9 mov [esp+0x0C], edx
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002ECBAD movss xmm1, dword ptr [esp+0x0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esp + 0x14u);  // 002ECBB3 divss xmm1, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002ECBB9 subss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBC0u));  // 002ECBBD mulss xmm0, [0x0083EBC0]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F200u));  // 002ECBC5 addss xmm0, [0x0083F200]
    c.eax = c.eax - 0x80u;  // 002ECBCD sub eax, 0x80
    c.xmm[1] = c.xmm[0];  // 002ECBD2 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x10u));  // 002ECBD5 mulss xmm1, [ecx+0x10]
    W32(c.ecx + 0x10u, c.xmm[1].u[0]);  // 002ECBDA movss [ecx+0x10], xmm1
    c.ecx = R32(c.edi);  // 002ECBDF mov ecx, [edi]
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 002ECBE1 movss xmm1, dword ptr [ecx+0x14]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002ECBE6 cdq
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ECBE7 mulss xmm1, xmm0
    W32(c.ecx + 0x14u, c.xmm[1].u[0]);  // 002ECBEB movss [ecx+0x14], xmm1
    c.ecx = R32(c.edi);  // 002ECBF0 mov ecx, [edi]
    LoadSS(c, 1, R32(c.ecx + 0x18u));  // 002ECBF2 movss xmm1, dword ptr [ecx+0x18]
    c.esi = c.eax;  // 002ECBF7 mov esi, eax
    c.esi = c.esi ^ c.edx;  // 002ECBF9 xor esi, edx
    c.esi = c.esi - c.edx;  // 002ECBFB sub esi, edx
    ua = c.esi; ub = 0x3u;
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ECC00 mulss xmm1, xmm0
    W32(c.ecx + 0x18u, c.xmm[1].u[0]);  // 002ECC04 movss [ecx+0x18], xmm1
    if (int32_t(ua) <= int32_t(ub)) goto loc_002ECC6E;  // 002ECC09 jle 0x002ECC6E
    c.ebx = R32(c.edi);  // 002ECC0B mov ebx, [edi]
    c.eax = R32(c.ebx + 0x60u);  // 002ECC0D mov eax, [ebx+0x60]
    if (c.eax == 0) goto loc_002ECC6E;  // 002ECC12 jz 0x002ECC6E
    CallAt(c, 0x002B5EA0, 0x002ECC19);  // 002ECC14 call 0x002B5EA0
    if (c.eax == 0) goto loc_002ECC6E;  // 002ECC1B jz 0x002ECC6E
    c.eax = c.esi;  // 002ECC1D mov eax, esi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002ECC1F cdq
    c.eax = c.eax - c.edx;  // 002ECC20 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 002ECC22 sar eax, 0x01
    if (int32_t(c.eax) > int32_t(0x4u)) {  // 002ECC27 jle 0x002ECC2E
        c.eax = 0x4u;  // 002ECC29 mov eax, 0x04
    }
    c.ecx = R32(c.ebx + 0x28u);  // 002ECC2E mov ecx, [ebx+0x28]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002ECC31 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1FCu));  // 002ECC35 mulss xmm0, [0x0083F1FC]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F1F8u));  // 002ECC3D addss xmm0, [0x0083F1F8]
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 002ECC45 cvtsi2ss xmm1, ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002ECC49 addss xmm0, xmm1
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002ECC4D cvttss2si eax, xmm0
    c.eax = c.eax & 0xFFu;  // 002ECC51 and eax, 0xFF
    W32(c.ebx + 0x28u, c.eax);  // 002ECC56 mov [ebx+0x28], eax
    c.edx = R32(c.edi);  // 002ECC59 mov edx, [edi]
    c.eax = R32(c.edx + 0x28u);  // 002ECC5B mov eax, [edx+0x28]
    Push(c, c.eax);  // 002ECC5E push eax
    c.edx = 0x1u;  // 002ECC5F mov edx, 0x01
    c.eax = c.ecx;  // 002ECC64 mov eax, ecx
    CallAt(c, 0x002EBC80, 0x002ECC6B);  // 002ECC66 call 0x002EBC80
    c.esp = c.esp + 0x4u;  // 002ECC6B add esp, 0x04
loc_002ECC6E:
    c.edi = Pop(c);  // 002ECC6E pop edi
    c.esi = Pop(c);  // 002ECC6F pop esi
    c.ebx = Pop(c);  // 002ECC70 pop ebx
    c.esp = c.ebp;  // 002ECC71 mov esp, ebp
    c.ebp = Pop(c);  // 002ECC73 pop ebp
    return Ret(c);  // 002ECC74 ret
}

// PM_Footsteps (002ECC80)
// the footsteps (Q3 PM_Footsteps), not for a dead player (ps +0x24 4 or more): the speed along the ground (pm
// +0x124, on the x87); none in a scripted view; mantling in the air the cycle runs from the climb speed, otherwise in
// the air it waits for the stance to change; standing still (below 0x0083eb98) or on a ladder it is cleared below
// 0x0083eb20; else the cycle runs by the speed over the move's speed (strafe and backward scales, the stance's speed
// lerped while the view height moves) by a rate for the stance and crouch, with step events (PM_FootstepEvent)
void PM_Footsteps(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x8u;  // 002ECC80 sub esp, 0x08
    Push(c, c.edi);  // 002ECC83 push edi
    c.edi = R32(0x92EFF4u);  // 002ECC84 mov edi, [0x0092EFF4]
    c.ecx = R32(c.edi);  // 002ECC8A mov ecx, [edi]
    if (int32_t(R32(c.ecx + 0x24u)) >= int32_t(0x4u)) goto loc_002ED07D;  // 002ECC90 jnl 0x002ED07D
    x87_push(c, double(F(c.ecx + 0x14u)));  // 002ECC96 fld [ecx+0x14]
    x87_push(c, double(F(c.ecx + 0x10u)));  // 002ECC99 fld [ecx+0x10]
    { double v = ST(c, 0); x87_push(c, v); }  // 002ECC9C fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002ECC9E fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 002ECCA0 fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 002ECCA2 fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002ECCA4 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 002ECCA6 fsqrt
    { ST(c, 2) = ST(c, 0); x87_pop(c); }  // 002ECCA8 fstp st2
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002ECCAA fstp st0
    FstpF(c, c.edi + 0x124u);  // 002ECCAC fstp [edi+0x124]
    if ((R32(c.ecx + 0xC0u) & 0x106000u) != 0) goto loc_002ED07D;  // 002ECCBC jnz 0x002ED07D
    c.eax = R32(c.ecx + 0xA8u);  // 002ECCC2 mov eax, [ecx+0xA8]
    ua = c.eax; ub = R32(c.ecx + 0x424u);
    Push(c, c.esi);  // 002ECCCE push esi
    if (ua == ub) {  // 002ECCCF jnz 0x002ECCDB
        W32(c.esp + 0x8u, 0x2u);  // 002ECCD1 mov dword ptr [esp+0x08], 0x02
        goto loc_002ECCEC;  // 002ECCD9 jmp 0x002ECCEC
    }
    c.esi = R32(c.ecx + 0x420u);  // 002ECCDB mov esi, [ecx+0x420]
    c.edx = 0u;  // 002ECCE1 xor edx, edx
    SetLow8(c.edx, (c.eax == c.esi) ? 1u : 0u);  // 002ECCE5 setz dl
    W32(c.esp + 0x8u, c.edx);  // 002ECCE8 mov [esp+0x08], edx
loc_002ECCEC:
    c.eax = R32(c.ecx + 0x60u);  // 002ECCEC mov eax, [ecx+0x60]
    ua = c.eax;
    Push(c, c.ebp);  // 002ECCF1 push ebp
    if (ua != 0) goto loc_002ECDC6;  // 002ECCF2 jnz 0x002ECDC6
    c.eax = R32(c.ecx + 0x24u);  // 002ECCF8 mov eax, [ecx+0x24]
    c.edx = 0x1u;  // 002ECCFB mov edx, 0x01
    if (c.eax == c.edx) goto loc_002ECDC6;  // 002ECD02 jz 0x002ECDC6
    c.eax = R32(c.ecx + 0x2Cu);  // 002ECD08 mov eax, [ecx+0x2C]
    if (((c.eax & 0xFF) & 0x10u) == 0) goto loc_002ECDB2;  // 002ECD0D jz 0x002ECDB2
    c.esi = R32(c.edi + 0x4u);  // 002ECD13 mov esi, [edi+0x04]
    c.esi = c.esi - R32(c.ecx + 0x70u);  // 002ECD16 sub esi, [ecx+0x70]
    if (int32_t(c.esi) < int32_t(0x12Cu)) goto loc_002ED07B;  // 002ECD1F jl 0x002ED07B
    ua = (c.eax & 0xFF);
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 002ECD27 movss xmm0, dword ptr [ecx+0x18]
    if (int8_t(ua) < 0) goto loc_002ECD5E;  // 002ECD2C js 0x002ECD5E
    LoadSS(c, 1, R32(c.ecx + 0x4Cu));  // 002ECD2E movss xmm1, dword ptr [ecx+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EAFCu)));  // 002ECD3A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002ECD5E;  // 002ECD3E jp 0x002ECD5E
    LoadSS(c, 1, R32(c.ecx + 0x434u));  // 002ECD40 movss xmm1, dword ptr [ecx+0x434]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83F21Cu));  // 002ECD48 mulss xmm1, [0x0083F21C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002ECD50 divss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F034u));  // 002ECD54 mulss xmm0, [0x0083F034]
    goto loc_002ECD7A;  // 002ECD5C jmp 0x002ECD7A
loc_002ECD5E:
    LoadSS(c, 1, R32(c.ecx + 0x430u));  // 002ECD5E movss xmm1, dword ptr [ecx+0x430]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83F21Cu));  // 002ECD66 mulss xmm1, [0x0083F21C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002ECD6E divss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F064u));  // 002ECD72 mulss xmm0, [0x0083F064]
loc_002ECD7A:
    c.eax = R32(c.ecx + 0x28u);  // 002ECD7A mov eax, [ecx+0x28]
    c.xmm[1].f[0] = float(int32_t(R32(0x95FFA8u)));  // 002ECD7D cvtsi2ss xmm1, [0x0095FFA8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ECD85 mulss xmm1, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002ECD89 cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ECD8D addss xmm1, xmm0
    c.esi = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002ECD91 cvttss2si esi, xmm1
    c.esi = c.esi & 0xFFu;  // 002ECD95 and esi, 0xFF
    W32(c.ecx + 0x28u, c.esi);  // 002ECD9B mov [ecx+0x28], esi
    c.ecx = R32(c.edi);  // 002ECD9E mov ecx, [edi]
    c.ecx = R32(c.ecx + 0x28u);  // 002ECDA0 mov ecx, [ecx+0x28]
    Push(c, c.ecx);  // 002ECDA3 push ecx
    CallAt(c, 0x002EBC80, 0x002ECDA9);  // 002ECDA4 call 0x002EBC80
    c.edi = R32(0x92EFF4u);  // 002ECDA9 mov edi, [0x0092EFF4]
    c.esp = c.esp + 0x4u;  // 002ECDAF add esp, 0x04
loc_002ECDB2:
    c.edx = R32(c.edi);  // 002ECDB2 mov edx, [edi]
    c.eax = R32(c.edx + 0x2Cu);  // 002ECDB4 mov eax, [edx+0x2C]
    c.ecx = R32(c.esp + 0xCu);  // 002ECDB7 mov ecx, [esp+0x0C]
    c.eax = c.eax & 0x3u;  // 002ECDBB and eax, 0x03
    if (c.ecx == c.eax) goto loc_002ED07B;  // 002ECDC0 jz 0x002ED07B
loc_002ECDC6:
    c.esi = R32(c.edi);  // 002ECDC6 mov esi, [edi]
    c.eax = R32(c.esi + 0x2Cu);  // 002ECDC8 mov eax, [esi+0x2C]
    LoadSS(c, 0, R32(0x83EB98u));  // 002ECDCB movss xmm0, dword ptr [0x0083EB98]
    c.edx = c.eax;  // 002ECDD3 mov edx, eax
    c.edx = c.edx & 0x80u;  // 002ECDD5 and edx, 0x80
    c.eax = c.eax & 0x10000u;  // 002ECDDB and eax, 0x10000
    fa = c.xmm[0].f[0]; fb = F(c.edi + 0x124u);
    W32(c.esp + 0x10u, c.edx);  // 002ECDE7 mov [esp+0x10], edx
    if (fa > fb) goto loc_002ED063;  // 002ECDEB jnbe 0x002ED063
    if (R32(c.esi + 0x24u) == 0x1u) goto loc_002ED063;  // 002ECDF5 jz 0x002ED063
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x18u)));  // 002ECDFB mov cl, byte ptr [edi+0x18]
    ua = (c.ecx & 0xFF);
    c.xmm[0].f[0] = float(int32_t(R32(c.esi + 0x50u)));  // 002ECE00 cvtsi2ss xmm0, [esi+0x50]
    LoadSS(c, 2, R32(0x83EB20u));  // 002ECE05 movss xmm2, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 002ECE0D push ebx
    if (ua != 0) {  // 002ECE0E jz 0x002ECE71
        SetLow8(c.ebx, uint32_t(R8(c.edi + 0x19u)));  // 002ECE10 mov bl, byte ptr [edi+0x19]
        if ((c.ebx & 0xFF) != 0) {  // 002ECE15 jz 0x002ECE63
            ua = (c.ecx & 0xFF);
            LoadSS(c, 3, R32(c.esi + 0x444u));  // 002ECE19 movss xmm3, dword ptr [esi+0x444]
            LoadSS(c, 1, R32(0x83EB24u));  // 002ECE21 movss xmm1, dword ptr [0x0083EB24]
            c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 002ECE29 subss xmm3, xmm2
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EB58u));  // 002ECE2D mulss xmm3, [0x0083EB58]
            c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002ECE35 addss xmm3, xmm2
            c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002ECE39 addss xmm3, xmm2
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002ECE3D mulss xmm3, xmm0
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002ECE41 mulss xmm3, xmm1
            c.xmm[0] = c.xmm[3];  // 002ECE45 movaps xmm0, xmm3
            if (int8_t(ua) >= 0) goto loc_002ECE97;  // 002ECE48 jnl 0x002ECE97
            LoadSS(c, 3, R32(c.esi + 0x448u));  // 002ECE4A movss xmm3, dword ptr [esi+0x448]
            c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002ECE52 addss xmm3, xmm2
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002ECE56 mulss xmm3, xmm0
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002ECE5A mulss xmm3, xmm1
            c.xmm[0] = c.xmm[3];  // 002ECE5E movaps xmm0, xmm3
            goto loc_002ECE97;  // 002ECE61 jmp 0x002ECE97
        }
        if (int8_t((c.ecx & 0xFF)) >= 0) goto loc_002ECE97;  // 002ECE65 jnl 0x002ECE97
        LoadSS(c, 1, R32(c.esi + 0x448u));  // 002ECE67 movss xmm1, dword ptr [esi+0x448]
        goto loc_002ECE90;  // 002ECE6F jmp 0x002ECE90
    }
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x19u)));  // 002ECE71 mov cl, byte ptr [edi+0x19]
    if ((c.ecx & 0xFF) == 0) goto loc_002ECE97;  // 002ECE76 jz 0x002ECE97
    LoadSS(c, 1, R32(c.esi + 0x444u));  // 002ECE78 movss xmm1, dword ptr [esi+0x444]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002ECE80 subss xmm1, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB58u));  // 002ECE84 mulss xmm1, [0x0083EB58]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002ECE8C addss xmm1, xmm2
loc_002ECE90:
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ECE90 mulss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002ECE94 movaps xmm0, xmm1
loc_002ECE97:
    if (c.edx != 0) {  // 002ECE99 jz 0x002ECEA5
        LoadSS(c, 3, R32(c.esi + 0x430u));  // 002ECE9B movss xmm3, dword ptr [esi+0x430]
        goto loc_002ECEBB;  // 002ECEA3 jmp 0x002ECEBB
    }
    if (c.eax != 0) {  // 002ECEA7 jz 0x002ECEB3
        LoadSS(c, 3, R32(c.esi + 0x438u));  // 002ECEA9 movss xmm3, dword ptr [esi+0x438]
        goto loc_002ECEBB;  // 002ECEB1 jmp 0x002ECEBB
    }
    LoadSS(c, 3, R32(c.esi + 0x434u));  // 002ECEB3 movss xmm3, dword ptr [esi+0x434]
loc_002ECEBB:
    c.ebx = R32(c.esi + 0x420u);  // 002ECEBB mov ebx, [esi+0x420]
    c.ebp = R32(c.esi + 0x424u);  // 002ECEC1 mov ebp, [esi+0x424]
    c.ecx = c.ebx;  // 002ECEC7 mov ecx, ebx
    c.eax = c.ebp;  // 002ECEC9 mov eax, ebp
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002ECECB mulss xmm3, xmm0
    CallAt(c, 0x002B5ED0, 0x002ECED4);  // 002ECECF call 0x002B5ED0
    c.xmm[4] = X86Xmm{};  // 002ECED4 xorps xmm4, xmm4
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));  // 002ECEDA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002ECF31;  // 002ECEDE jnp 0x002ECF31
    LoadSS(c, 1, R32(c.esi + 0x43Cu));  // 002ECEE0 movss xmm1, dword ptr [esi+0x43C]
    c.eax = R32(c.esp + 0x10u);  // 002ECEE8 mov eax, [esp+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002ECEEC subss xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi + 0x440u));  // 002ECEF0 mulss xmm2, [esi+0x440]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ECEF8 mulss xmm1, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002ECEFC addss xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002ECF00 mulss xmm2, xmm3
    c.xmm[3] = c.xmm[2];  // 002ECF04 movaps xmm3, xmm2
loc_002ECF07:
    if (c.eax != 0x1u) goto loc_002ECFA2;  // 002ECF0A jnz 0x002ECFA2
loc_002ECF10:
    c.eax = R32(c.esp + 0x14u);  // 002ECF10 mov eax, [esp+0x14]
    ua = c.eax;
    LoadSS(c, 0, R32(c.edi + 0x124u));  // 002ECF16 movss xmm0, dword ptr [edi+0x124]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 002ECF1E divss xmm0, xmm3
    if (ua == 0) goto loc_002ECF98;  // 002ECF22 jz 0x002ECF98
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F218u));  // 002ECF24 mulss xmm0, [0x0083F218]
    goto loc_002ED014;  // 002ECF2C jmp 0x002ED014
loc_002ECF31:
    c.ecx = c.ebp;  // 002ECF31 mov ecx, ebp
    c.eax = c.ebx;  // 002ECF33 mov eax, ebx
    CallAt(c, 0x002B5ED0, 0x002ECF3A);  // 002ECF35 call 0x002B5ED0
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[4].f[0]));  // 002ECF3D lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = R32(c.esp + 0x10u);  // 002ECF41 mov eax, [esp+0x10]
    if (EvenParity(ua & ub)) {  // 002ECF45 jnp 0x002ECF6C
        LoadSS(c, 1, R32(c.esi + 0x440u));  // 002ECF47 movss xmm1, dword ptr [esi+0x440]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002ECF4F subss xmm2, xmm0
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esi + 0x43Cu));  // 002ECF53 mulss xmm2, [esi+0x43C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ECF5B mulss xmm1, xmm0
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002ECF5F addss xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002ECF63 mulss xmm2, xmm3
        c.xmm[3] = c.xmm[2];  // 002ECF67 movaps xmm3, xmm2
        goto loc_002ECF07;  // 002ECF6A jmp 0x002ECF07
    }
    if (c.eax == 0x1u) {  // 002ECF6F jnz 0x002ECF82
        LoadSS(c, 0, R32(c.esi + 0x43Cu));  // 002ECF71 movss xmm0, dword ptr [esi+0x43C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002ECF79 mulss xmm0, xmm3
        c.xmm[3] = c.xmm[0];  // 002ECF7D movaps xmm3, xmm0
        goto loc_002ECF10;  // 002ECF80 jmp 0x002ECF10
    }
    if (c.eax != 0x2u) goto loc_002ECF07;  // 002ECF85 jnz 0x002ECF07
    LoadSS(c, 0, R32(c.esi + 0x440u));  // 002ECF87 movss xmm0, dword ptr [esi+0x440]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002ECF8F mulss xmm0, xmm3
    c.xmm[3] = c.xmm[0];  // 002ECF93 movaps xmm3, xmm0
    goto loc_002ECFA7;  // 002ECF96 jmp 0x002ECFA7
loc_002ECF98:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC24u));  // 002ECF98 mulss xmm0, [0x0083EC24]
    goto loc_002ED014;  // 002ECFA0 jmp 0x002ED014
loc_002ECFA2:
    if (c.eax != 0x2u) goto loc_002ECFCF;  // 002ECFA5 jnz 0x002ECFCF
loc_002ECFA7:
    c.eax = R32(c.esp + 0x14u);  // 002ECFA7 mov eax, [esp+0x14]
    ua = c.eax;
    LoadSS(c, 0, R32(c.edi + 0x124u));  // 002ECFAD movss xmm0, dword ptr [edi+0x124]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 002ECFB5 divss xmm0, xmm3
    if (ua != 0) {  // 002ECFB9 jz 0x002ECFC5
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F214u));  // 002ECFBB mulss xmm0, [0x0083F214]
        goto loc_002ED014;  // 002ECFC3 jmp 0x002ED014
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F0C8u));  // 002ECFC5 mulss xmm0, [0x0083F0C8]
    goto loc_002ED014;  // 002ECFCD jmp 0x002ED014
loc_002ECFCF:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x2Cu)));  // 002ECFCF mov al, byte ptr [esi+0x2C]
    LoadSS(c, 0, R32(c.edi + 0x124u));  // 002ECFD2 movss xmm0, dword ptr [edi+0x124]
    ua = (c.eax & 0xFF); ub = 0x40u;
    c.eax = R32(c.esp + 0x14u);  // 002ECFDC mov eax, [esp+0x14]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 002ECFE0 divss xmm0, xmm3
    if ((ua & ub) != 0) {  // 002ECFE4 jz 0x002ECFFE
        if (c.eax != 0) {  // 002ECFE8 jz 0x002ECFF4
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F210u));  // 002ECFEA mulss xmm0, [0x0083F210]
            goto loc_002ED014;  // 002ECFF2 jmp 0x002ED014
        }
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F20Cu));  // 002ECFF4 mulss xmm0, [0x0083F20C]
        goto loc_002ED014;  // 002ECFFC jmp 0x002ED014
    }
    if (c.eax != 0) {  // 002ED000 jz 0x002ED00C
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F208u));  // 002ED002 mulss xmm0, [0x0083F208]
        goto loc_002ED014;  // 002ED00A jmp 0x002ED014
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F204u));  // 002ED00C mulss xmm0, [0x0083F204]
loc_002ED014:
    CallAt(c, 0x002B5EA0, 0x002ED019);  // 002ED014 call 0x002B5EA0
    c.xmm[1].f[0] = float(int32_t(R32(0x95FFA8u)));  // 002ED019 cvtsi2ss xmm1, [0x0095FFA8]
    c.edx = c.eax;  // 002ED021 mov edx, eax
    c.eax = R32(c.esi + 0x28u);  // 002ED023 mov eax, [esi+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ED026 mulss xmm1, xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002ED02A cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ED02E addss xmm1, xmm0
    c.ecx = uint32_t(sse_cvtt(c.xmm[1].f[0]));  // 002ED032 cvttss2si ecx, xmm1
    c.ecx = c.ecx & 0xFFu;  // 002ED036 and ecx, 0xFF
    W32(c.esi + 0x28u, c.ecx);  // 002ED03C mov [esi+0x28], ecx
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x18u)));  // 002ED03F mov cl, byte ptr [edi+0x18]
    ua = (c.ecx & 0xFF);
    c.ebx = Pop(c);  // 002ED044 pop ebx
    if (ua == 0) {  // 002ED045 jnz 0x002ED04E
        SetLow8(c.ecx, uint32_t(R8(c.edi + 0x19u)));  // 002ED047 mov cl, byte ptr [edi+0x19]
        if ((c.ecx & 0xFF) == 0) goto loc_002ED07B;  // 002ED04C jz 0x002ED07B
    }
    c.ecx = R32(c.edi);  // 002ED04E mov ecx, [edi]
    c.ecx = R32(c.ecx + 0x28u);  // 002ED050 mov ecx, [ecx+0x28]
    Push(c, c.ecx);  // 002ED053 push ecx
    CallAt(c, 0x002EBC80, 0x002ED059);  // 002ED054 call 0x002EBC80
    c.esp = c.esp + 0x4u;  // 002ED059 add esp, 0x04
    c.ebp = Pop(c);  // 002ED05C pop ebp
    c.esi = Pop(c);  // 002ED05D pop esi
    c.edi = Pop(c);  // 002ED05E pop edi
    c.esp = c.esp + 0x8u;  // 002ED05F add esp, 0x08
    return Ret(c);  // 002ED062 ret
loc_002ED063:
    LoadSS(c, 0, R32(0x83EB20u));  // 002ED063 movss xmm0, dword ptr [0x0083EB20]
    if (!(c.xmm[0].f[0] > F(c.edi + 0x124u))) goto loc_002ED07B;  // 002ED072 jbe 0x002ED07B
    W32(c.esi + 0x28u, 0x0u);  // 002ED074 mov dword ptr [esi+0x28], 0x00
loc_002ED07B:
    c.ebp = Pop(c);  // 002ED07B pop ebp
    c.esi = Pop(c);  // 002ED07C pop esi
loc_002ED07D:
    c.edi = Pop(c);  // 002ED07D pop edi
    c.esp = c.esp + 0x8u;  // 002ED07E add esp, 0x08
    return Ret(c);  // 002ED081 ret
}

// PM_AirMove (002ED650)
// the move in the air (Q3 PM_AirMove): friction, the flattened and normalized forward and right of pml (0x0095ff80,
// 0x0095ff8c), the wish direction from the command's moves, its speed by PM_CmdScale (0x002b62f0); accelerated
// toward it (rate at least 0x0083eb90, at most what is missing, on the ground divided by ps +0x478); clipped to the
// ground plane (overbounce 0x0083f1bc) when there is one; then PM_StepSlideMove with gravity, PM_SetMovementDir and
// 0x002e6260
void PM_AirMove(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x58u;  // 002ED650 sub esp, 0x58
    Push(c, c.ebx);  // 002ED653 push ebx
    Push(c, c.esi);  // 002ED654 push esi
    Push(c, c.edi);  // 002ED655 push edi
    CallAt(c, 0x002C2F60, 0x002ED65B);  // 002ED656 call 0x002C2F60
    c.ebx = R32(0x92EFF4u);  // 002ED65B mov ebx, [0x0092EFF4]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebx + 0x18u)))));  // 002ED661 movsx eax, byte ptr [ebx+0x18]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebx + 0x19u)))));  // 002ED665 movsx ecx, byte ptr [ebx+0x19]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002ED669 cvtsi2ss xmm0, eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002ED66D movss [esp+0x18], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002ED673 cvtsi2ss xmm0, ecx
    c.esi = c.ebx + 0x4u;  // 002ED677 lea esi, [ebx+0x04]
    c.ecx = 0xBu;  // 002ED67A mov ecx, 0x0B
    c.edi = c.esp + 0x38u;  // 002ED67F lea edi, [esp+0x38]
    c.eax = c.esp + 0x38u;  // 002ED683 lea eax, [esp+0x38]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002ED687 movss [esp+0x14], xmm0
    x86_rep_movs(c, kernel::g_base, 4);  // 002ED68D rep movsd
    CallAt(c, 0x002B62F0, 0x002ED694);  // 002ED68F call 0x002B62F0
    LoadSS(c, 1, R32(0x95FF84u));  // 002ED694 movss xmm1, dword ptr [0x0095FF84]
    c.xmm[2] = c.xmm[1];  // 002ED69C movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002ED69F mulss xmm2, xmm1
    LoadSS(c, 1, R32(0x95FF80u));  // 002ED6A3 movss xmm1, dword ptr [0x0095FF80]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002ED6AB movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 002ED6B1 xorps xmm0, xmm0
    c.xmm[3] = c.xmm[1];  // 002ED6B4 movaps xmm3, xmm1
    W32(0x95FF88u, c.xmm[0].u[0]);  // 002ED6B7 movss [0x0095FF88], xmm0
    W32(0x95FF94u, c.xmm[0].u[0]);  // 002ED6BF movss [0x0095FF94], xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 002ED6C7 mulss xmm0, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002ED6CB mulss xmm3, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002ED6CF addss xmm2, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002ED6D3 addss xmm2, xmm0
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 002ED6D7 movss [esp+0x0C], xmm2
    x87_push(c, double(F(c.esp + 0xCu)));  // 002ED6DD fld [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002ED6E1 movss [esp+0x10], xmm0
    CallAt(c, 0x0033ACF4, 0x002ED6EC);  // 002ED6E7 call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 002ED6EC fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002ED6F0 fld [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 002ED6F4 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 002ED6F8 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002ED6FE fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002ED702 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002ED704 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002ED706 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002ED70A jnp 0x002ED752
        LoadSS(c, 0, R32(0x83EB20u));  // 002ED70C movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xCu);  // 002ED714 divss xmm0, [esp+0x0C]
        LoadSS(c, 1, R32(0x95FF80u));  // 002ED71A movss xmm1, dword ptr [0x0095FF80]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ED722 mulss xmm1, xmm0
        W32(0x95FF80u, c.xmm[1].u[0]);  // 002ED726 movss [0x0095FF80], xmm1
        LoadSS(c, 1, R32(0x95FF84u));  // 002ED72E movss xmm1, dword ptr [0x0095FF84]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ED736 mulss xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EAFCu));  // 002ED73A mulss xmm0, [0x0083EAFC]
        W32(0x95FF84u, c.xmm[1].u[0]);  // 002ED742 movss [0x0095FF84], xmm1
        W32(0x95FF88u, c.xmm[0].u[0]);  // 002ED74A movss [0x0095FF88], xmm0
    }
    x87_push(c, double(F(0x95FF90u)));  // 002ED752 fld [0x0095FF90]
    { uint32_t ea = (uint32_t)(0x95FF90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002ED758 fmul [0x0095FF90]
    x87_push(c, double(F(0x95FF8Cu)));  // 002ED75E fld [0x0095FF8C]
    { uint32_t ea = (uint32_t)(0x95FF8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002ED764 fmul [0x0095FF8C]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002ED76A faddp st1, st0
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002ED76C fadd [esp+0x10]
    FstpF(c, c.esp + 0xCu);  // 002ED770 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002ED774 fld [esp+0x0C]
    CallAt(c, 0x0033ACF4, 0x002ED77D);  // 002ED778 call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 002ED77D fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002ED781 fld [esp+0x0C]
    LoadSS(c, 0, R32(0x95FF90u));  // 002ED785 movss xmm0, dword ptr [0x0095FF90]
    LoadSS(c, 1, R32(0x95FF8Cu));  // 002ED78D movss xmm1, dword ptr [0x0095FF8C]
    FstpF(c, c.esp + 0xCu);  // 002ED795 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 002ED799 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002ED79F fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002ED7A3 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002ED7A5 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002ED7A7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002ED7AB jnp 0x002ED7E3
        LoadSS(c, 2, R32(0x83EB20u));  // 002ED7AD movss xmm2, dword ptr [0x0083EB20]
        c.xmm[2].f[0] = c.xmm[2].f[0] / F(c.esp + 0xCu);  // 002ED7B5 divss xmm2, [esp+0x0C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002ED7BB mulss xmm1, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002ED7BF mulss xmm0, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EAFCu));  // 002ED7C3 mulss xmm2, [0x0083EAFC]
        W32(0x95FF8Cu, c.xmm[1].u[0]);  // 002ED7CB movss [0x0095FF8C], xmm1
        W32(0x95FF90u, c.xmm[0].u[0]);  // 002ED7D3 movss [0x0095FF90], xmm0
        W32(0x95FF94u, c.xmm[2].u[0]);  // 002ED7DB movss [0x0095FF94], xmm2
    }
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 002ED7E3 movss xmm4, dword ptr [esp+0x14]
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 002ED7E9 movss xmm3, dword ptr [esp+0x18]
    LoadSS(c, 2, R32(0x95FF80u));  // 002ED7EF movss xmm2, dword ptr [0x0095FF80]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002ED7F7 mulss xmm2, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002ED7FB mulss xmm1, xmm4
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002ED7FF addss xmm1, xmm2
    LoadSS(c, 2, R32(0x95FF84u));  // 002ED803 movss xmm2, dword ptr [0x0095FF84]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002ED80B mulss xmm2, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002ED80F mulss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002ED813 addss xmm0, xmm2
    c.xmm[2] = X86Xmm{};  // 002ED817 xorps xmm2, xmm2
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 002ED81A movss [esp+0x28], xmm2
    c.xmm[2] = c.xmm[0];  // 002ED820 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002ED823 mulss xmm2, xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002ED827 movss [esp+0x30], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002ED82D movss [esp+0x24], xmm0
    c.xmm[0] = c.xmm[1];  // 002ED833 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002ED836 mulss xmm0, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002ED83A addss xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x10u));  // 002ED83E addss xmm2, [esp+0x10]
    W32(c.esp + 0xCu, c.xmm[2].u[0]);  // 002ED844 movss [esp+0x0C], xmm2
    x87_push(c, double(F(c.esp + 0xCu)));  // 002ED84A fld [esp+0x0C]
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002ED84E movss [esp+0x2C], xmm1
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002ED854 movss [esp+0x20], xmm1
    CallAt(c, 0x0033ACF4, 0x002ED85F);  // 002ED85A call 0x0033ACF4
    FstpF(c, c.esp + 0x18u);  // 002ED85F fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002ED863 fld [esp+0x18]
    c.xmm[6] = X86Xmm{};  // 002ED867 xorps xmm6, xmm6
    LoadSS(c, 7, R32(0x83EB20u));  // 002ED86A movss xmm7, dword ptr [0x0083EB20]
    FstpF(c, c.esp + 0xCu);  // 002ED872 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 002ED876 fld [0x0083EAFC]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002ED87C movss xmm1, dword ptr [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002ED882 fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002ED886 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002ED888 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002ED88A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002ED88E jnp 0x002ED8AF
        c.xmm[0] = c.xmm[7];  // 002ED890 movaps xmm0, xmm7
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002ED893 divss xmm0, xmm1
        c.xmm[3] = c.xmm[0];  // 002ED897 movaps xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x2Cu));  // 002ED89A mulss xmm3, [esp+0x2C]
        c.xmm[4] = c.xmm[0];  // 002ED8A0 movaps xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x30u));  // 002ED8A3 mulss xmm4, [esp+0x30]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002ED8A9 mulss xmm0, xmm6
        goto loc_002ED8C1;  // 002ED8AD jmp 0x002ED8C1
    }
    LoadSS(c, 3, R32(c.esp + 0x20u));  // 002ED8AF movss xmm3, dword ptr [esp+0x20]
    LoadSS(c, 4, R32(c.esp + 0x24u));  // 002ED8B5 movss xmm4, dword ptr [esp+0x24]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002ED8BB movss xmm0, dword ptr [esp+0x28]
loc_002ED8C1:
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x1Cu));  // 002ED8C1 mulss xmm1, [esp+0x1C]
    c.eax = R32(c.ebx);  // 002ED8C7 mov eax, [ebx]
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 002ED8C9 movss xmm2, dword ptr [eax+0x14]
    c.xmm[5] = c.xmm[1];  // 002ED8CE movaps xmm5, xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002ED8D1 movss xmm1, dword ptr [eax+0x18]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002ED8D6 mulss xmm2, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ED8DA mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002ED8DE addss xmm1, xmm2
    LoadSS(c, 2, R32(c.eax + 0x10u));  // 002ED8E2 movss xmm2, dword ptr [eax+0x10]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002ED8E7 mulss xmm2, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002ED8EB addss xmm1, xmm2
    c.xmm[2] = c.xmm[5];  // 002ED8EF movaps xmm2, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002ED8F2 subss xmm2, xmm1
    if (!(c.xmm[6].f[0] >= c.xmm[2].f[0])) {  // 002ED8F9 jnb 0x002ED971
        LoadSS(c, 1, R32(0x83EB90u));  // 002ED8FB movss xmm1, dword ptr [0x0083EB90]
        if (c.xmm[1].f[0] > c.xmm[5].f[0]) {  // 002ED906 jbe 0x002ED90B
            c.xmm[5] = c.xmm[1];  // 002ED908 movaps xmm5, xmm1
        }
        LoadSS(c, 1, R32(0x95FFA4u));  // 002ED90B movss xmm1, dword ptr [0x0095FFA4]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002ED913 mulss xmm1, xmm5
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002ED91A jbe 0x002ED91F
            c.xmm[1] = c.xmm[2];  // 002ED91C movaps xmm1, xmm2
        }
        c.ecx = R32(c.eax + 0x60u);  // 002ED91F mov ecx, [eax+0x60]
        if (c.ecx != 0) {  // 002ED924 jz 0x002ED935
            c.xmm[7].f[0] = c.xmm[7].f[0] / F(c.eax + 0x478u);  // 002ED926 divss xmm7, [eax+0x478]
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 002ED92E mulss xmm7, xmm1
            c.xmm[1] = c.xmm[7];  // 002ED932 movaps xmm1, xmm7
        }
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002ED938 jbe 0x002ED93D
            c.xmm[1] = c.xmm[2];  // 002ED93A movaps xmm1, xmm2
        }
        c.xmm[2] = c.xmm[1];  // 002ED93D movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002ED940 mulss xmm2, xmm3
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x10u));  // 002ED944 addss xmm2, [eax+0x10]
        W32(c.eax + 0x10u, c.xmm[2].u[0]);  // 002ED949 movss [eax+0x10], xmm2
        c.eax = R32(c.ebx);  // 002ED94E mov eax, [ebx]
        c.xmm[2] = c.xmm[1];  // 002ED950 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002ED953 mulss xmm2, xmm4
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x14u));  // 002ED957 addss xmm2, [eax+0x14]
        W32(c.eax + 0x14u, c.xmm[2].u[0]);  // 002ED95C movss [eax+0x14], xmm2
        c.eax = R32(c.ebx);  // 002ED961 mov eax, [ebx]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ED963 mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002ED967 addss xmm1, [eax+0x18]
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002ED96C movss [eax+0x18], xmm1
    }
    c.eax = R32(0x95FFB0u);  // 002ED971 mov eax, [0x0095FFB0]
    if (c.eax == 0) goto loc_002EDA0F;  // 002ED978 jz 0x002EDA0F
    c.ebx = R32(c.ebx);  // 002ED97E mov ebx, [ebx]
    LoadSS(c, 1, R32(0x95FFD0u));  // 002ED980 movss xmm1, dword ptr [0x0095FFD0]
    LoadSS(c, 2, R32(0x95FFD4u));  // 002ED988 movss xmm2, dword ptr [0x0095FFD4]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ebx + 0x14u));  // 002ED990 mulss xmm2, [ebx+0x14]
    c.xmm[0] = c.xmm[1];  // 002ED995 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx + 0x10u));  // 002ED998 mulss xmm0, [ebx+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002ED99D addss xmm0, xmm2
    LoadSS(c, 2, R32(0x95FFD8u));  // 002ED9A1 movss xmm2, dword ptr [0x0095FFD8]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ebx + 0x18u));  // 002ED9A9 mulss xmm2, [ebx+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002ED9AE addss xmm0, xmm2
    if (c.xmm[6].f[0] > c.xmm[0].f[0]) {  // 002ED9B5 jbe 0x002ED9C1
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1BCu));  // 002ED9B7 mulss xmm0, [0x0083F1BC]
        goto loc_002ED9C9;  // 002ED9BF jmp 0x002ED9C9
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83F1BCu);  // 002ED9C1 divss xmm0, [0x0083F1BC]
loc_002ED9C9:
    LoadSS(c, 2, R32(c.ebx + 0x10u));  // 002ED9C9 movss xmm2, dword ptr [ebx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ED9CE mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002ED9D2 subss xmm2, xmm1
    W32(c.ebx + 0x10u, c.xmm[2].u[0]);  // 002ED9D6 movss [ebx+0x10], xmm2
    LoadSS(c, 1, R32(0x95FFD4u));  // 002ED9DB movss xmm1, dword ptr [0x0095FFD4]
    LoadSS(c, 2, R32(c.ebx + 0x14u));  // 002ED9E3 movss xmm2, dword ptr [ebx+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ED9E8 mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002ED9EC subss xmm2, xmm1
    W32(c.ebx + 0x14u, c.xmm[2].u[0]);  // 002ED9F0 movss [ebx+0x14], xmm2
    LoadSS(c, 1, R32(0x95FFD8u));  // 002ED9F5 movss xmm1, dword ptr [0x0095FFD8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002ED9FD mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.ebx + 0x18u));  // 002EDA01 movss xmm0, dword ptr [ebx+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002EDA06 subss xmm0, xmm1
    W32(c.ebx + 0x18u, c.xmm[0].u[0]);  // 002EDA0A movss [ebx+0x18], xmm0
loc_002EDA0F:
    Push(c, 0x1u);  // 002EDA0F push 0x01
    CallAt(c, 0x002EC330, 0x002EDA16);  // 002EDA11 call 0x002EC330
    c.esp = c.esp + 0x4u;  // 002EDA16 add esp, 0x04
    CallAt(c, 0x002CE160, 0x002EDA1E);  // 002EDA19 call 0x002CE160
    CallAt(c, 0x002E6260, 0x002EDA23);  // 002EDA1E call 0x002E6260
    c.edi = Pop(c);  // 002EDA23 pop edi
    c.esi = Pop(c);  // 002EDA24 pop esi
    c.ebx = Pop(c);  // 002EDA25 pop ebx
    c.esp = c.esp + 0x58u;  // 002EDA26 add esp, 0x58
    return Ret(c);  // 002EDA29 ret
}

// PM_UpdateWeaponReload (002EE6A0)
// the reload's end, for states 7 and 8 (a reload's end) and 0xe, 5 and 6 (reloading): ammo due now added with
// refill (PM_ReloadAmmoAtTime), and with time left (ps +0x34) busy (1, or 0 for a reload without refill); else the
// weapon's reload bit (ps +0x400) cleared, a reload begun again when more is due (0x002bbdc0, PM_StartReload), a
// rechamber (state 9, legs 0xe, event 0x9c, def +0x604 long) for a def with one, else ready (state 0, legs 0);
// state 9 goes back to ready (0)
void PM_UpdateWeaponReload(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002EE6A0 push ebx
    Push(c, c.esi);  // 002EE6A1 push esi
    c.esi = R32(0x92EFF4u);  // 002EE6A2 mov esi, [0x0092EFF4]
    c.eax = R32(c.esi);  // 002EE6A8 mov eax, [esi]
    c.ecx = R32(c.eax + 0x84u);  // 002EE6AA mov ecx, [eax+0x84]
    ua = c.ecx; ub = 0x7u;
    Push(c, c.edi);  // 002EE6B3 push edi
    if (ua == ub) goto loc_002EE808;  // 002EE6B4 jz 0x002EE808
    if (c.ecx == 0x8u) goto loc_002EE808;  // 002EE6BD jz 0x002EE808
    ua = c.ecx; ub = 0x9u;
    Push(c, c.ebp);  // 002EE6C6 push ebp
    if (ua == ub) {  // 002EE6C7 jnz 0x002EE6E1
        c.ecx = 0u;  // 002EE6C9 xor ecx, ecx
        W32(c.eax + 0x84u, 0x0u);  // 002EE6CB mov dword ptr [eax+0x84], 0x00
        CallAt(c, 0x002AC7E0, 0x002EE6DA);  // 002EE6D5 call 0x002AC7E0
        c.ebp = Pop(c);  // 002EE6DA pop ebp
        c.edi = Pop(c);  // 002EE6DB pop edi
        c.esi = Pop(c);  // 002EE6DC pop esi
        c.eax = 0u;  // 002EE6DD xor eax, eax
        c.ebx = Pop(c);  // 002EE6DF pop ebx
        return Ret(c);  // 002EE6E0 ret
    }
    if (c.ecx == 0xEu) goto loc_002EE6F4;  // 002EE6E4 jz 0x002EE6F4
    if (c.ecx == 0x5u) goto loc_002EE6F4;  // 002EE6E9 jz 0x002EE6F4
    if (c.ecx != 0x6u) goto loc_002EE801;  // 002EE6EE jnz 0x002EE801
loc_002EE6F4:
    c.ecx = R32(c.esp + 0x14u);  // 002EE6F4 mov ecx, [esp+0x14]
    c.ebx = 0u;  // 002EE6F8 xor ebx, ebx
    if (c.ecx == c.ebx) goto loc_002EE714;  // 002EE6FC jz 0x002EE714
    CallAt(c, 0x002C2690, 0x002EE703);  // 002EE6FE call 0x002C2690
    c.eax = R32(c.esi);  // 002EE703 mov eax, [esi]
    if (R32(c.eax + 0x34u) == c.ebx) goto loc_002EE71D;  // 002EE708 jz 0x002EE71D
loc_002EE70A:
    c.ebp = Pop(c);  // 002EE70A pop ebp
    c.edi = Pop(c);  // 002EE70B pop edi
    c.esi = Pop(c);  // 002EE70C pop esi
    c.eax = 0x1u;  // 002EE70D mov eax, 0x01
    c.ebx = Pop(c);  // 002EE712 pop ebx
    return Ret(c);  // 002EE713 ret
loc_002EE714:
    if (R32(c.eax + 0x34u) != c.ebx) goto loc_002EE7F7;  // 002EE717 jnz 0x002EE7F7
loc_002EE71D:
    c.ecx = R32(c.eax + 0x80u);  // 002EE71D mov ecx, [eax+0x80]
    c.edx = c.ecx;  // 002EE723 mov edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 002EE725 sar edx, 0x05
    c.eax = c.eax + c.edx * 4 + 0x400u;  // 002EE728 lea eax, [eax+edx*4+0x400]
    c.ecx = c.ecx & 0x1Fu;  // 002EE72F and ecx, 0x1F
    c.edx = 0x1u;  // 002EE732 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002EE737 shl edx, cl
    c.ecx = R32(c.eax);  // 002EE739 mov ecx, [eax]
    c.edx = ~c.edx;  // 002EE73B not edx
    c.ecx = c.ecx & c.edx;  // 002EE73D and ecx, edx
    W32(c.eax, c.ecx);  // 002EE73F mov [eax], ecx
    c.ebp = R32(0x960020u);  // 002EE741 mov ebp, [0x00960020]
    if (R32(c.ebp + 0x708u) == c.ebx) goto loc_002EE7E8;  // 002EE74D jz 0x002EE7E8
    c.edi = R32(c.esi);  // 002EE753 mov edi, [esi]
    if (R32(c.edi + 0x84u) == 0x6u) goto loc_002EE776;  // 002EE75C jz 0x002EE776
    CallAt(c, 0x002BBDC0, 0x002EE763);  // 002EE75E call 0x002BBDC0
    if (c.eax == 0) goto loc_002EE776;  // 002EE765 jz 0x002EE776
    CallAt(c, 0x002EC2E0, 0x002EE76C);  // 002EE767 call 0x002EC2E0
    c.ebp = Pop(c);  // 002EE76C pop ebp
    c.edi = Pop(c);  // 002EE76D pop edi
    c.esi = Pop(c);  // 002EE76E pop esi
    c.eax = 0x1u;  // 002EE76F mov eax, 0x01
    c.ebx = Pop(c);  // 002EE774 pop ebx
    return Ret(c);  // 002EE775 ret
loc_002EE776:
    if (R32(c.ebp + 0x604u) != c.ebx) {  // 002EE77C jz 0x002EE7E0
        c.ecx = 0xEu;  // 002EE77E mov ecx, 0x0E
        W32(c.edi + 0x84u, 0x9u);  // 002EE783 mov dword ptr [edi+0x84], 0x09
        CallAt(c, 0x002AC7E0, 0x002EE792);  // 002EE78D call 0x002AC7E0
        c.ecx = R32(0x960020u);  // 002EE792 mov ecx, [0x00960020]
        c.edx = R32(c.ecx + 0x604u);  // 002EE798 mov edx, [ecx+0x604]
        c.eax = R32(c.esi);  // 002EE79E mov eax, [esi]
        W32(c.eax + 0x34u, c.edx);  // 002EE7A0 mov [eax+0x34], edx
        c.eax = R32(c.esi);  // 002EE7A3 mov eax, [esi]
        c.ecx = R32(c.eax + 0xC4u);  // 002EE7A5 mov ecx, [eax+0xC4]
        c.ecx = c.ecx & 0x3u;  // 002EE7AB and ecx, 0x03
        W32(c.eax + c.ecx * 4 + 0xC8u, 0x9Cu);  // 002EE7AE mov dword ptr [eax+ecx*4+0xC8], 0x9C
        c.edx = R32(c.eax + 0xC4u);  // 002EE7B9 mov edx, [eax+0xC4]
        c.edx = c.edx & 0x3u;  // 002EE7BF and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xD8u, c.ebx);  // 002EE7C2 mov [eax+edx*4+0xD8], ebx
        c.ecx = R32(c.eax + 0xC4u);  // 002EE7C9 mov ecx, [eax+0xC4]
        c.ebp = Pop(c);  // 002EE7CF pop ebp
        c.edi = Pop(c);  // 002EE7D0 pop edi
        c.ecx = c.ecx + 1u;  // 002EE7D1 inc ecx
        c.esi = Pop(c);  // 002EE7D2 pop esi
        W32(c.eax + 0xC4u, c.ecx);  // 002EE7D3 mov [eax+0xC4], ecx
        c.eax = 0x1u;  // 002EE7D9 mov eax, 0x01
        c.ebx = Pop(c);  // 002EE7DE pop ebx
        return Ret(c);  // 002EE7DF ret
    }
    W32(c.edi + 0x84u, c.ebx);  // 002EE7E0 mov [edi+0x84], ebx
    goto loc_002EE7F0;  // 002EE7E6 jmp 0x002EE7F0
loc_002EE7E8:
    c.eax = R32(c.esi);  // 002EE7E8 mov eax, [esi]
    W32(c.eax + 0x84u, c.ebx);  // 002EE7EA mov [eax+0x84], ebx
loc_002EE7F0:
    c.ecx = 0u;  // 002EE7F0 xor ecx, ecx
    CallAt(c, 0x002AC7E0, 0x002EE7F7);  // 002EE7F2 call 0x002AC7E0
loc_002EE7F7:
    if (R32(c.esp + 0x14u) != c.ebx) goto loc_002EE70A;  // 002EE7FB jnz 0x002EE70A
loc_002EE801:
    c.ebp = Pop(c);  // 002EE801 pop ebp
    c.edi = Pop(c);  // 002EE802 pop edi
    c.esi = Pop(c);  // 002EE803 pop esi
    c.eax = 0u;  // 002EE804 xor eax, eax
    c.ebx = Pop(c);  // 002EE806 pop ebx
    return Ret(c);  // 002EE807 ret
loc_002EE808:
    c.eax = R32(c.esp + 0x10u);  // 002EE808 mov eax, [esp+0x10]
    c.ebx = 0u;  // 002EE80C xor ebx, ebx
    if (c.eax != c.ebx) {  // 002EE810 jz 0x002EE817
        CallAt(c, 0x002C2690, 0x002EE817);  // 002EE812 call 0x002C2690
    }
    c.edi = R32(c.esi);  // 002EE817 mov edi, [esi]
    if (R32(c.edi + 0x34u) == c.ebx) {  // 002EE81C jnz 0x002EE853
        if (R32(c.edi + 0x84u) == 0x8u) {  // 002EE825 jnz 0x002EE845
            c.ecx = R32(c.edi + 0x80u);  // 002EE827 mov ecx, [edi+0x80]
            c.edx = R32(0x95F4D8u);  // 002EE82D mov edx, [0x0095F4D8]
            c.eax = R32(c.edx + c.ecx * 4);  // 002EE833 mov eax, [edx+ecx*4]
            c.ecx = R32(c.eax + 0x5A0u);  // 002EE836 mov ecx, [eax+0x5A0]
            if (R32(c.edi + c.ecx * 4 + 0x280u) != c.ebx) goto loc_002EE85C;  // 002EE843 jnz 0x002EE85C
        }
        CallAt(c, 0x002BBDC0, 0x002EE84A);  // 002EE845 call 0x002BBDC0
        if (c.eax == 0) goto loc_002EE85C;  // 002EE84C jz 0x002EE85C
        CallAt(c, 0x002EC2E0, 0x002EE853);  // 002EE84E call 0x002EC2E0
    }
    c.edi = Pop(c);  // 002EE853 pop edi
    c.esi = Pop(c);  // 002EE854 pop esi
    c.eax = 0x1u;  // 002EE855 mov eax, 0x01
    c.ebx = Pop(c);  // 002EE85A pop ebx
    return Ret(c);  // 002EE85B ret
loc_002EE85C:
    c.ecx = R32(c.edi + 0x80u);  // 002EE85C mov ecx, [edi+0x80]
    c.edx = c.ecx;  // 002EE862 mov edx, ecx
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 002EE864 sar edx, 0x05
    c.eax = c.edi + c.edx * 4 + 0x400u;  // 002EE867 lea eax, [edi+edx*4+0x400]
    c.edi = R32(c.eax);  // 002EE86E mov edi, [eax]
    c.ecx = c.ecx & 0x1Fu;  // 002EE870 and ecx, 0x1F
    c.edx = 0x1u;  // 002EE873 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002EE878 shl edx, cl
    c.edx = ~c.edx;  // 002EE87A not edx
    c.edi = c.edi & c.edx;  // 002EE87C and edi, edx
    W32(c.eax, c.edi);  // 002EE87E mov [eax], edi
    c.eax = R32(0x960020u);  // 002EE880 mov eax, [0x00960020]
    ua = R32(c.eax + 0x604u); ub = c.ebx;
    c.ecx = R32(c.esi);  // 002EE88B mov ecx, [esi]
    if (ua == ub) goto loc_002EE928;  // 002EE88D jz 0x002EE928
    W32(c.ecx + 0x84u, 0x9u);  // 002EE893 mov dword ptr [ecx+0x84], 0x09
    c.eax = R32(c.esi);  // 002EE89D mov eax, [esi]
    if (int32_t(R32(c.eax + 0x24u)) >= int32_t(0x4u)) goto loc_002EE8DC;  // 002EE8A3 jnl 0x002EE8DC
    if (uint32_t(R8(c.esi + 0xAu)) == (c.ebx & 0xFF)) goto loc_002EE8DC;  // 002EE8A8 jz 0x002EE8DC
    c.edx = R32(0x960020u);  // 002EE8AA mov edx, [0x00960020]
    if (R32(c.edx + 0x94u) == 0x5u) {  // 002EE8B7 jnz 0x002EE8C5
        W32(c.eax + 0x4ECu, 0xEu);  // 002EE8B9 mov dword ptr [eax+0x4EC], 0x0E
        goto loc_002EE8DC;  // 002EE8C3 jmp 0x002EE8DC
    }
    c.ecx = R32(c.eax + 0x4ECu);  // 002EE8C5 mov ecx, [eax+0x4EC]
    c.ecx = ~c.ecx;  // 002EE8CB not ecx
    c.ecx = c.ecx & 0x200u;  // 002EE8CD and ecx, 0x200
    c.ecx = c.ecx | 0xEu;  // 002EE8D3 or ecx, 0x0E
    W32(c.eax + 0x4ECu, c.ecx);  // 002EE8D6 mov [eax+0x4EC], ecx
loc_002EE8DC:
    c.eax = R32(0x960020u);  // 002EE8DC mov eax, [0x00960020]
    c.ecx = R32(c.eax + 0x604u);  // 002EE8E1 mov ecx, [eax+0x604]
    c.edx = R32(c.esi);  // 002EE8E7 mov edx, [esi]
    W32(c.edx + 0x34u, c.ecx);  // 002EE8E9 mov [edx+0x34], ecx
    c.esi = R32(c.esi);  // 002EE8EC mov esi, [esi]
    c.edx = R32(c.esi + 0xC4u);  // 002EE8EE mov edx, [esi+0xC4]
    c.edx = c.edx & 0x3u;  // 002EE8F4 and edx, 0x03
    W32(c.esi + c.edx * 4 + 0xC8u, 0x9Cu);  // 002EE8F7 mov dword ptr [esi+edx*4+0xC8], 0x9C
    c.eax = R32(c.esi + 0xC4u);  // 002EE902 mov eax, [esi+0xC4]
    c.eax = c.eax & 0x3u;  // 002EE908 and eax, 0x03
    W32(c.esi + c.eax * 4 + 0xD8u, c.ebx);  // 002EE90B mov [esi+eax*4+0xD8], ebx
    c.eax = R32(c.esi + 0xC4u);  // 002EE912 mov eax, [esi+0xC4]
    c.eax = c.eax + 1u;  // 002EE918 inc eax
    c.edi = Pop(c);  // 002EE919 pop edi
    W32(c.esi + 0xC4u, c.eax);  // 002EE91A mov [esi+0xC4], eax
    c.esi = Pop(c);  // 002EE920 pop esi
    c.eax = 0x1u;  // 002EE921 mov eax, 0x01
    c.ebx = Pop(c);  // 002EE926 pop ebx
    return Ret(c);  // 002EE927 ret
loc_002EE928:
    W32(c.ecx + 0x84u, c.ebx);  // 002EE928 mov [ecx+0x84], ebx
    c.ecx = 0u;  // 002EE92E xor ecx, ecx
    CallAt(c, 0x002AC7E0, 0x002EE935);  // 002EE930 call 0x002AC7E0
    c.edi = Pop(c);  // 002EE935 pop edi
    c.esi = Pop(c);  // 002EE936 pop esi
    c.eax = 0u;  // 002EE937 xor eax, eax
    c.ebx = Pop(c);  // 002EE939 pop ebx
    return Ret(c);  // 002EE93A ret
}

// PM_CheckWeaponReload (002F0530)
// the reload button and automatic reloads: with a start animation (def +0x708), the attack button (pm +0x8 1, not
// with pm +0x34 1) in states 7 and 5 asks to stop (8 and 6); none for a bipod weapon (type 3) while 0x0095f4dc is set
// unless set up and aimed (ps +0x2c 0x20, ps +0x88 at least 0x0083ed08), nor with ps +0x2c 0x10000; then by the state
// (the jump tables 0x002f0698 and 0x002f068c): nothing, the start animation's end (PM_ReloadStartDone), or a reload
// begun (PM_BeginWeaponReload) for the reload button (pm +0x9 8) when one is due (0x002bbdc0), or an empty clip with
// ammo left, not firing (state 3), not on a ladder with a move
void PM_CheckWeaponReload(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_002F0530;
loc_002BC490:
    c.eax = R32(0x92EFF4u);  // 002BC490 mov eax, [0x0092EFF4]
    Push(c, c.esi);  // 002BC495 push esi
    Push(c, c.edi);  // 002BC496 push edi
    c.edi = R32(c.eax);  // 002BC497 mov edi, [eax]
    c.eax = R32(c.edi + 0x84u);  // 002BC499 mov eax, [edi+0x84]
    if (c.eax == 0x7u) goto loc_002BC4F9;  // 002BC4A2 jz 0x002BC4F9
    if (c.eax == 0x8u) goto loc_002BC4F9;  // 002BC4A7 jz 0x002BC4F9
    c.ecx = R32(c.edi + 0x80u);  // 002BC4A9 mov ecx, [edi+0x80]
    c.edx = R32(0x95F4D8u);  // 002BC4AF mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.ecx * 4);  // 002BC4B5 mov eax, [edx+ecx*4]
    c.ecx = R32(c.eax + 0x5A0u);  // 002BC4B8 mov ecx, [eax+0x5A0]
    c.eax = R32(c.edi + c.ecx * 4 + 0x280u);  // 002BC4BE mov eax, [edi+ecx*4+0x280]
    ua = c.eax;
    c.esi = R32(0x960020u);  // 002BC4C7 mov esi, [0x00960020]
    if (ua != 0) goto loc_002BC4E1;  // 002BC4CD jnz 0x002BC4E1
    c.eax = R32(c.esi + 0x94u);  // 002BC4CF mov eax, [esi+0x94]
    if (c.eax != 0) goto loc_002BC4E1;  // 002BC4D7 jnz 0x002BC4E1
    c.eax = R32(c.esi + 0x5F4u);  // 002BC4D9 mov eax, [esi+0x5F4]
    goto loc_002BC4E7;  // 002BC4DF jmp 0x002BC4E7
loc_002BC4E1:
    c.eax = R32(c.esi + 0x5F0u);  // 002BC4E1 mov eax, [esi+0x5F0]
loc_002BC4E7:
    c.ecx = R32(c.esi + 0x5F8u);  // 002BC4E7 mov ecx, [esi+0x5F8]
    if (c.ecx == 0) goto loc_002BC519;  // 002BC4EF jz 0x002BC519
    if (int32_t(c.ecx) >= int32_t(c.eax)) goto loc_002BC519;  // 002BC4F3 jnl 0x002BC519
    c.eax = c.ecx;  // 002BC4F5 mov eax, ecx
    goto loc_002BC519;  // 002BC4F7 jmp 0x002BC519
loc_002BC4F9:
    c.esi = R32(0x960020u);  // 002BC4F9 mov esi, [0x00960020]
    c.eax = R32(c.esi + 0x600u);  // 002BC4FF mov eax, [esi+0x600]
    if (c.eax != 0) {  // 002BC507 jz 0x002BC517
        c.ecx = R32(c.esi + 0x5FCu);  // 002BC509 mov ecx, [esi+0x5FC]
        if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002BC519;  // 002BC511 jl 0x002BC519
        c.eax = c.ecx;  // 002BC513 mov eax, ecx
        goto loc_002BC519;  // 002BC515 jmp 0x002BC519
    }
    c.eax = 0u;  // 002BC517 xor eax, eax
loc_002BC519:
    c.ecx = R32(c.esi + 0x6D8u);  // 002BC519 mov ecx, [esi+0x6D8]
    if (c.ecx == 0) goto loc_002BC564;  // 002BC521 jz 0x002BC564
    c.edx = R32(c.edi + 0x80u);  // 002BC523 mov edx, [edi+0x80]
    Push(c, c.ebx);  // 002BC529 push ebx
    c.ecx = c.edx;  // 002BC52A mov ecx, edx
    c.ecx = c.ecx & 0x1Fu;  // 002BC52C and ecx, 0x1F
    c.ebx = 0x1u;  // 002BC52F mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 002BC534 shl ebx, cl
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 002BC536 sar edx, 0x05
    ua = R32(c.edi + c.edx * 4 + 0x400u); ub = c.ebx;
    c.ebx = Pop(c);  // 002BC540 pop ebx
    if ((ua & ub) == 0) goto loc_002BC564;  // 002BC541 jz 0x002BC564
    if (c.eax == 0) {  // 002BC545 jnz 0x002BC54A
        c.eax = R32(c.edi + 0x34u);  // 002BC547 mov eax, [edi+0x34]
    }
    c.esi = R32(c.esi + 0x5E4u);  // 002BC54A mov esi, [esi+0x5E4]
    if (int32_t(c.esi) < int32_t(c.eax)) c.eax = c.esi;  // 002BC552 cmovl eax, esi
    if (c.eax != 0) goto loc_002BC568;  // 002BC557 jnz 0x002BC568
    c.eax = 0x1u;  // 002BC559 mov eax, 0x01
    W32(c.edi + 0x38u, c.eax);  // 002BC55E mov [edi+0x38], eax
    c.edi = Pop(c);  // 002BC561 pop edi
    c.esi = Pop(c);  // 002BC562 pop esi
    return Ret(c);  // 002BC563 ret
loc_002BC564:
    if (c.eax == 0) goto loc_002BC56B;  // 002BC566 jz 0x002BC56B
loc_002BC568:
    W32(c.edi + 0x38u, c.eax);  // 002BC568 mov [edi+0x38], eax
loc_002BC56B:
    c.edi = Pop(c);  // 002BC56B pop edi
    c.esi = Pop(c);  // 002BC56C pop esi
    return Ret(c);  // 002BC56D ret
loc_002C27E0:
    Push(c, c.ebx);  // 002C27E0 push ebx
    Push(c, c.esi);  // 002C27E1 push esi
    c.esi = R32(0x95F5B4u);  // 002C27E2 mov esi, [0x0095F5B4]
    c.edx = R32(c.esi);  // 002C27E8 mov edx, [esi]
    c.eax = 0u;  // 002C27EA xor eax, eax
    ua = c.edx;
    Push(c, c.edi);  // 002C27EE push edi
    if (int32_t(ua) == 0) goto loc_002C2811;  // 002C27EF jbe 0x002C2811
    c.ecx = R32(0x92EFF4u);  // 002C27F1 mov ecx, [0x0092EFF4]
    c.ecx = R32(c.ecx);  // 002C27F7 mov ecx, [ecx]
    c.edi = R32(c.ecx + 0x90u);  // 002C27F9 mov edi, [ecx+0x90]
    c.ecx = c.esi + 0x4u;  // 002C27FF lea ecx, [esi+0x04]
loc_002C2802:
    c.ebx = R32(c.ecx);  // 002C2802 mov ebx, [ecx]
    if (R32(c.ebx + 0x4Cu) == c.edi) goto loc_002C286B;  // 002C2807 jz 0x002C286B
    c.eax = c.eax + 1u;  // 002C2809 inc eax
    c.ecx = c.ecx + 0x4u;  // 002C280A add ecx, 0x04
    if (c.eax < c.edx) goto loc_002C2802;  // 002C280F jb 0x002C2802
loc_002C2811:
    c.eax = R32(0x92EFF4u);  // 002C2811 mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002C2816 mov ecx, [eax]
    c.eax = R32(c.ecx + 0x90u);  // 002C2818 mov eax, [ecx+0x90]
    c.ecx = c.esi;  // 002C281E mov ecx, esi
    CallAt(c, 0x00296AB0, 0x002C2825);  // 002C2820 call 0x00296AB0
    c.edx = R32(0x960020u);  // 002C2825 mov edx, [0x00960020]
    c.eax = R32(c.edx + 0x708u);  // 002C282B mov eax, [edx+0x708]
    ua = c.eax;
    c.esi = R32(0x92EFF4u);  // 002C2833 mov esi, [0x0092EFF4]
    if (ua != 0) {  // 002C2839 jz 0x002C284D
        c.edx = R32(c.esi);  // 002C283B mov edx, [esi]
        W32(c.edx + 0x90u, 0x0u);  // 002C283D mov dword ptr [edx+0x90], 0x00
        c.edx = R32(0x960020u);  // 002C2847 mov edx, [0x00960020]
    }
    c.eax = R32(c.esi);  // 002C284D mov eax, [esi]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x8Cu)));  // 002C284F mov al, byte ptr [eax+0x8C]
    c.ecx = 0u;  // 002C2855 xor ecx, ecx
    SetLow8(c.ecx, ((c.eax & 0xFF) != 0) ? 1u : 0u);  // 002C2859 setnz cl
    c.ecx = c.ecx + 0xBu;  // 002C285C add ecx, 0x0B
    if ((c.eax & 0xFF) == 0) goto loc_002C28B6;  // 002C2861 jz 0x002C28B6
    c.edi = R32(c.edx + 0x5F4u);  // 002C2863 mov edi, [edx+0x5F4]
    goto loc_002C28BC;  // 002C2869 jmp 0x002C28BC
loc_002C286B:
    c.eax = R32(c.esi + c.eax * 4 + 0x4u);  // 002C286B mov eax, [esi+eax*4+0x04]
    if (c.eax == 0) goto loc_002C2811;  // 002C2871 jz 0x002C2811
    c.ebx = c.eax;  // 002C2873 mov ebx, eax
    CallAt(c, 0x00293410, 0x002C287A);  // 002C2875 call 0x00293410
    if ((c.eax & 0xFF) != 0) goto loc_002C2811;  // 002C287C jnz 0x002C2811
    c.edx = R32(0x92EFF4u);  // 002C287E mov edx, [0x0092EFF4]
    c.eax = R32(c.edx);  // 002C2884 mov eax, [edx]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8Cu)));  // 002C2886 mov cl, byte ptr [eax+0x8C]
    if ((c.ecx & 0xFF) != 0) {  // 002C288E jz 0x002C28A3
        c.ecx = R32(0x960020u);  // 002C2890 mov ecx, [0x00960020]
        c.ecx = R32(c.ecx + 0x5F4u);  // 002C2896 mov ecx, [ecx+0x5F4]
        c.edi = Pop(c);  // 002C289C pop edi
        c.esi = Pop(c);  // 002C289D pop esi
        W32(c.eax + 0x34u, c.ecx);  // 002C289E mov [eax+0x34], ecx
        c.ebx = Pop(c);  // 002C28A1 pop ebx
        return Ret(c);  // 002C28A2 ret
    }
    c.edx = R32(0x960020u);  // 002C28A3 mov edx, [0x00960020]
    c.ecx = R32(c.edx + 0x5F0u);  // 002C28A9 mov ecx, [edx+0x5F0]
    c.edi = Pop(c);  // 002C28AF pop edi
    c.esi = Pop(c);  // 002C28B0 pop esi
    W32(c.eax + 0x34u, c.ecx);  // 002C28B1 mov [eax+0x34], ecx
    c.ebx = Pop(c);  // 002C28B4 pop ebx
    return Ret(c);  // 002C28B5 ret
loc_002C28B6:
    c.edi = R32(c.edx + 0x5F0u);  // 002C28B6 mov edi, [edx+0x5F0]
loc_002C28BC:
    CallAt(c, 0x002AC7E0, 0x002C28C1);  // 002C28BC call 0x002AC7E0
    c.ecx = R32(c.esi);  // 002C28C1 mov ecx, [esi]
    W32(c.ecx + 0x34u, c.edi);  // 002C28C3 mov [ecx+0x34], edi
    c.esi = R32(c.esi);  // 002C28C6 mov esi, [esi]
    c.ecx = R32(c.esi + 0x84u);  // 002C28C8 mov ecx, [esi+0x84]
    c.edx = 0u;  // 002C28CE xor edx, edx
    SetLow8(c.edx, (c.ecx == 0x8u) ? 1u : 0u);  // 002C28D3 setz dl
    c.edi = Pop(c);  // 002C28D6 pop edi
    c.edx = c.edx + 0x5u;  // 002C28D7 add edx, 0x05
    W32(c.esi + 0x84u, c.edx);  // 002C28DA mov [esi+0x84], edx
    c.esi = Pop(c);  // 002C28E0 pop esi
    c.ebx = Pop(c);  // 002C28E1 pop ebx
    goto loc_002BC490;  // 002C28E2 jmp 0x002BC490
loc_002F0530:
    c.esp = c.esp - 0xCu;  // 002F0530 sub esp, 0x0C
    c.eax = R32(0x960020u);  // 002F0533 mov eax, [0x00960020]
    c.ecx = R32(c.eax + 0x708u);  // 002F0538 mov ecx, [eax+0x708]
    Push(c, c.ebx);  // 002F053E push ebx
    c.ebx = R32(0x92EFF4u);  // 002F053F mov ebx, [0x0092EFF4]
    c.edx = 0u;  // 002F0545 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ebx + 0x9u)));  // 002F0547 mov dl, byte ptr [ebx+0x09]
    W32(c.esp + 0x4u, 0x0u);  // 002F054A mov dword ptr [esp+0x04], 0x00
    c.edx = c.edx & 0x8u;  // 002F0552 and edx, 0x08
    if (c.ecx == 0) goto loc_002F0597;  // 002F0557 jz 0x002F0597
    c.ecx = R32(c.ebx);  // 002F0559 mov ecx, [ebx]
    c.eax = R32(c.ecx + 0x84u);  // 002F055B mov eax, [ecx+0x84]
    if (c.eax != 0x7u) {  // 002F0564 jz 0x002F056B
        if (c.eax != 0x5u) goto loc_002F0597;  // 002F0569 jnz 0x002F0597
    }
    if ((uint32_t(R8(c.ebx + 0x8u)) & 0x1u) == 0) goto loc_002F0597;  // 002F056F jz 0x002F0597
    if ((uint32_t(R8(c.ebx + 0x34u)) & 0x1u) != 0) goto loc_002F0597;  // 002F0575 jnz 0x002F0597
    if (c.eax == 0x7u) {  // 002F057A jnz 0x002F0588
        W32(c.ecx + 0x84u, 0x8u);  // 002F057C mov dword ptr [ecx+0x84], 0x08
        goto loc_002F0597;  // 002F0586 jmp 0x002F0597
    }
    if (c.eax != 0x5u) goto loc_002F0597;  // 002F058B jnz 0x002F0597
    W32(c.ecx + 0x84u, 0x6u);  // 002F058D mov dword ptr [ecx+0x84], 0x06
loc_002F0597:
    SetLow8(c.eax, uint32_t(R8(0x95F4DCu)));  // 002F0597 mov al, byte ptr [0x0095F4DC]
    if ((c.eax & 0xFF) == 0) goto loc_002F05D0;  // 002F059E jz 0x002F05D0
    c.ecx = R32(0x960020u);  // 002F05A0 mov ecx, [0x00960020]
    if (R32(c.ecx + 0x98u) != 0x3u) goto loc_002F05D0;  // 002F05AD jnz 0x002F05D0
    c.eax = R32(c.ebx);  // 002F05AF mov eax, [ebx]
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x20u) == 0) goto loc_002F0687;  // 002F05B5 jz 0x002F0687
    LoadSS(c, 0, R32(0x83ED08u));  // 002F05BB movss xmm0, dword ptr [0x0083ED08]
    if (c.xmm[0].f[0] > F(c.eax + 0x88u)) goto loc_002F0687;  // 002F05CA jnbe 0x002F0687
loc_002F05D0:
    Push(c, c.esi);  // 002F05D0 push esi
    c.esi = R32(c.ebx);  // 002F05D1 mov esi, [ebx]
    c.eax = R32(c.esi + 0x2Cu);  // 002F05D3 mov eax, [esi+0x2C]
    ua = c.eax; ub = 0x10000u;
    W32(c.esp + 0x10u, c.eax);  // 002F05DB mov [esp+0x10], eax
    if ((ua & ub) != 0) goto loc_002F0686;  // 002F05DF jnz 0x002F0686
    c.eax = R32(c.esi + 0x84u);  // 002F05E5 mov eax, [esi+0x84]
    W32(c.esp + 0xCu, c.eax);  // 002F05EB mov [esp+0x0C], eax
    c.eax = c.eax - 1u;  // 002F05EF dec eax
    if (c.eax > 0xDu) goto loc_002F060D;  // 002F05F3 jnbe 0x002F060D
    c.eax = uint32_t(R8(c.eax + 0x2F0698u));  // 002F05F5 movzx eax, byte ptr [eax+0x2F0698]
    switch (R32(c.eax * 4 + 0x2F068Cu)) {  // 002F05FC jmp [eax*4+0x2F068C]
    case 0x2F0686u: goto loc_002F0686;
    case 0x2F0603u: goto loc_002F0603;
    case 0x2F060Du: goto loc_002F060D;
    default: return Jump(c, R32(c.eax * 4 + 0x2F068Cu));
    }
loc_002F0603:
    c.esi = Pop(c);  // 002F0603 pop esi
    c.ebx = Pop(c);  // 002F0604 pop ebx
    c.esp = c.esp + 0xCu;  // 002F0605 add esp, 0x0C
    goto loc_002C27E0;  // 002F0608 jmp 0x002C27E0
loc_002F060D:
    ua = c.edx;
    c.ecx = R32(c.esi + 0x80u);  // 002F060F mov ecx, [esi+0x80]
    c.eax = R32(0x95F4D8u);  // 002F0615 mov eax, [0x0095F4D8]
    c.eax = R32(c.eax + c.ecx * 4);  // 002F061A mov eax, [eax+ecx*4]
    Push(c, c.ebp);  // 002F061D push ebp
    c.ebp = R32(c.eax + 0x598u);  // 002F061E mov ebp, [eax+0x598]
    Push(c, c.edi);  // 002F0624 push edi
    c.edi = R32(c.eax + 0x5A0u);  // 002F0625 mov edi, [eax+0x5A0]
    if (ua == 0) goto loc_002F063E;  // 002F062B jz 0x002F063E
    CallAt(c, 0x002BBDC0, 0x002F0632);  // 002F062D call 0x002BBDC0
    if (c.eax == 0) goto loc_002F063E;  // 002F0634 jz 0x002F063E
    W32(c.esp + 0x10u, 0x1u);  // 002F0636 mov dword ptr [esp+0x10], 0x01
loc_002F063E:
    c.eax = R32(c.esi + c.edi * 4 + 0x280u);  // 002F063E mov eax, [esi+edi*4+0x280]
    if (c.eax != 0) goto loc_002F0670;  // 002F0647 jnz 0x002F0670
    c.eax = R32(c.esi + c.ebp * 4 + 0x110u);  // 002F0649 mov eax, [esi+ebp*4+0x110]
    if (c.eax == 0) goto loc_002F0670;  // 002F0652 jz 0x002F0670
    if (R32(c.esp + 0x14u) == 0x3u) goto loc_002F0670;  // 002F0659 jz 0x002F0670
    if ((uint32_t(R8(c.esp + 0x18u)) & 0x1u) == 0) goto loc_002F0678;  // 002F0660 jz 0x002F0678
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x18u)));  // 002F0662 mov al, byte ptr [ebx+0x18]
    if ((c.eax & 0xFF) != 0) goto loc_002F0670;  // 002F0667 jnz 0x002F0670
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x19u)));  // 002F0669 mov al, byte ptr [ebx+0x19]
    if ((c.eax & 0xFF) == 0) goto loc_002F0678;  // 002F066E jz 0x002F0678
loc_002F0670:
    c.eax = R32(c.esp + 0x10u);  // 002F0670 mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_002F0684;  // 002F0676 jz 0x002F0684
loc_002F0678:
    c.edi = Pop(c);  // 002F0678 pop edi
    c.ebp = Pop(c);  // 002F0679 pop ebp
    c.esi = Pop(c);  // 002F067A pop esi
    c.ebx = Pop(c);  // 002F067B pop ebx
    c.esp = c.esp + 0xCu;  // 002F067C add esp, 0x0C
    return Jump(c, 0x002EE940);  // 002F067F jmp 0x002EE940
loc_002F0684:
    c.edi = Pop(c);  // 002F0684 pop edi
    c.ebp = Pop(c);  // 002F0685 pop ebp
loc_002F0686:
    c.esi = Pop(c);  // 002F0686 pop esi
loc_002F0687:
    c.ebx = Pop(c);  // 002F0687 pop ebx
    c.esp = c.esp + 0xCu;  // 002F0688 add esp, 0x0C
    return Ret(c);  // 002F068B ret
}

// PM_UpdateGrenadeThrow (002F0AE0)
// a grenade (def +0x9c 4) thrown: 1 while the def holds the throw; the attack button (pm +0x8 2) held for a def not
// cooked (+0x94 1) waits; from the raise (state 1) a release starts the wind-up (state 3, def +0x5d4 and +0x5dc),
// holding a cookable one with ammo lights it (ps +0x3c def +0x618, event 0xa2, state 0xf with +0x5e8); a cooked one
// (0xf) winds up on release; at the end of the wind-up (3, ps +0x38 run out) one used (event 0xa3, spread, state
// 0xb); at the end of the throw (0xb) the slot emptied when out of ammo, the last weapon selected, ready; else 0
void PM_UpdateGrenadeThrow(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x960020u);  // 002F0AE0 mov ecx, [0x00960020]
    if (R32(c.ecx + 0x9Cu) != 0x4u) {  // 002F0AED jz 0x002F0AF2
        c.eax = 0u;  // 002F0AEF xor eax, eax
        return Ret(c);  // 002F0AF1 ret
    }
    Push(c, c.ebp);  // 002F0AF2 push ebp
    Push(c, c.esi);  // 002F0AF3 push esi
    c.esi = R32(0x92EFF4u);  // 002F0AF4 mov esi, [0x0092EFF4]
    SetLow8(c.edx, uint32_t(R8(c.esi + 0x8u)));  // 002F0AFA mov dl, byte ptr [esi+0x08]
    SetLow8(c.edx, (c.edx & 0xFF) & 0x2u);  // 002F0AFD and dl, 0x02
    ua = (c.edx & 0xFF);
    c.ebp = 0x1u;  // 002F0B00 mov ebp, 0x01
    if (ua == 0) goto loc_002F0B14;  // 002F0B05 jz 0x002F0B14
    if (R32(c.ecx + 0x94u) == c.ebp) goto loc_002F0B14;  // 002F0B0D jz 0x002F0B14
    c.esi = Pop(c);  // 002F0B0F pop esi
    c.eax = c.ebp;  // 002F0B10 mov eax, ebp
    c.ebp = Pop(c);  // 002F0B12 pop ebp
    return Ret(c);  // 002F0B13 ret
loc_002F0B14:
    c.eax = R32(c.esi);  // 002F0B14 mov eax, [esi]
    Push(c, c.ebx);  // 002F0B16 push ebx
    Push(c, c.edi);  // 002F0B17 push edi
    c.edi = R32(c.eax + 0x84u);  // 002F0B18 mov edi, [eax+0x84]
    if (c.edi != c.ebp) goto loc_002F0BE9;  // 002F0B20 jnz 0x002F0BE9
    c.ebx = 0u;  // 002F0B26 xor ebx, ebx
    if ((c.edx & 0xFF) == (c.ebx & 0xFF)) {  // 002F0B2A jnz 0x002F0B69
        W32(c.eax + 0x3Cu, c.ebx);  // 002F0B2C mov [eax+0x3C], ebx
        c.ecx = R32(0x960020u);  // 002F0B2F mov ecx, [0x00960020]
        c.edx = R32(c.ecx + 0x5D4u);  // 002F0B35 mov edx, [ecx+0x5D4]
        c.eax = R32(c.esi);  // 002F0B3B mov eax, [esi]
        W32(c.eax + 0x38u, c.edx);  // 002F0B3D mov [eax+0x38], edx
        c.ecx = R32(0x960020u);  // 002F0B40 mov ecx, [0x00960020]
        c.eax = R32(c.esi);  // 002F0B46 mov eax, [esi]
        c.edx = R32(c.ecx + 0x5DCu);  // 002F0B48 mov edx, [ecx+0x5DC]
        W32(c.eax + 0x34u, c.edx);  // 002F0B4E mov [eax+0x34], edx
        c.eax = R32(c.esi);  // 002F0B51 mov eax, [esi]
        W32(c.eax + 0x84u, 0x3u);  // 002F0B53 mov dword ptr [eax+0x84], 0x03
        CallAt(c, 0x002C2170, 0x002F0B62);  // 002F0B5D call 0x002C2170
        c.edi = Pop(c);  // 002F0B62 pop edi
        c.ebx = Pop(c);  // 002F0B63 pop ebx
        c.esi = Pop(c);  // 002F0B64 pop esi
        c.eax = c.ebp;  // 002F0B65 mov eax, ebp
        c.ebp = Pop(c);  // 002F0B67 pop ebp
        return Ret(c);  // 002F0B68 ret
    }
    c.edi = R32(0x95F4D8u);  // 002F0B69 mov edi, [0x0095F4D8]
    c.edx = R32(c.eax + 0x80u);  // 002F0B6F mov edx, [eax+0x80]
    c.edx = R32(c.edi + c.edx * 4);  // 002F0B75 mov edx, [edi+edx*4]
    c.edx = R32(c.edx + 0x5A0u);  // 002F0B78 mov edx, [edx+0x5A0]
    if (R32(c.eax + c.edx * 4 + 0x280u) == c.ebx) goto loc_002F0BE2;  // 002F0B85 jz 0x002F0BE2
    if (R32(c.eax + 0x3Cu) != c.ebx) goto loc_002F0BE2;  // 002F0B8A jnz 0x002F0BE2
    c.ecx = R32(c.ecx + 0x618u);  // 002F0B8C mov ecx, [ecx+0x618]
    W32(c.eax + 0x3Cu, c.ecx);  // 002F0B92 mov [eax+0x3C], ecx
    c.eax = R32(c.esi);  // 002F0B95 mov eax, [esi]
    c.edx = R32(c.eax + 0xC4u);  // 002F0B97 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002F0B9D and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xC8u, 0xA2u);  // 002F0BA0 mov dword ptr [eax+edx*4+0xC8], 0xA2
    c.ecx = R32(c.eax + 0xC4u);  // 002F0BAB mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002F0BB1 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xD8u, c.ebx);  // 002F0BB4 mov [eax+ecx*4+0xD8], ebx
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002F0BBB inc [eax+0xC4]
    c.eax = R32(0x960020u);  // 002F0BC1 mov eax, [0x00960020]
    c.edx = R32(c.esi);  // 002F0BC6 mov edx, [esi]
    c.ecx = R32(c.eax + 0x5E8u);  // 002F0BC8 mov ecx, [eax+0x5E8]
    W32(c.edx + 0x38u, c.ecx);  // 002F0BCE mov [edx+0x38], ecx
    c.edx = R32(c.esi);  // 002F0BD1 mov edx, [esi]
    W32(c.edx + 0x34u, c.ebx);  // 002F0BD3 mov [edx+0x34], ebx
    c.eax = R32(c.esi);  // 002F0BD6 mov eax, [esi]
    W32(c.eax + 0x84u, 0xFu);  // 002F0BD8 mov dword ptr [eax+0x84], 0x0F
loc_002F0BE2:
    c.edi = Pop(c);  // 002F0BE2 pop edi
    c.ebx = Pop(c);  // 002F0BE3 pop ebx
    c.esi = Pop(c);  // 002F0BE4 pop esi
    c.eax = c.ebp;  // 002F0BE5 mov eax, ebp
    c.ebp = Pop(c);  // 002F0BE7 pop ebp
    return Ret(c);  // 002F0BE8 ret
loc_002F0BE9:
    if (c.edi != 0xFu) goto loc_002F0C2B;  // 002F0BEC jnz 0x002F0C2B
    if (R32(c.ecx + 0x94u) != c.ebp) goto loc_002F0C2B;  // 002F0BF4 jnz 0x002F0C2B
    if ((c.edx & 0xFF) == 0) {  // 002F0BF8 jnz 0x002F0C24
        c.ecx = R32(c.ecx + 0x5D4u);  // 002F0BFA mov ecx, [ecx+0x5D4]
        W32(c.eax + 0x38u, c.ecx);  // 002F0C00 mov [eax+0x38], ecx
        c.eax = R32(0x960020u);  // 002F0C03 mov eax, [0x00960020]
        c.edx = R32(c.esi);  // 002F0C08 mov edx, [esi]
        c.ecx = R32(c.eax + 0x5DCu);  // 002F0C0A mov ecx, [eax+0x5DC]
        W32(c.edx + 0x34u, c.ecx);  // 002F0C10 mov [edx+0x34], ecx
        c.edx = R32(c.esi);  // 002F0C13 mov edx, [esi]
        W32(c.edx + 0x84u, 0x3u);  // 002F0C15 mov dword ptr [edx+0x84], 0x03
        CallAt(c, 0x002C2170, 0x002F0C24);  // 002F0C1F call 0x002C2170
    }
    c.edi = Pop(c);  // 002F0C24 pop edi
    c.ebx = Pop(c);  // 002F0C25 pop ebx
    c.esi = Pop(c);  // 002F0C26 pop esi
    c.eax = c.ebp;  // 002F0C27 mov eax, ebp
    c.ebp = Pop(c);  // 002F0C29 pop ebp
    return Ret(c);  // 002F0C2A ret
loc_002F0C2B:
    if (c.edi != 0x3u) goto loc_002F0C99;  // 002F0C2E jnz 0x002F0C99
    if (R32(c.ecx + 0x94u) != c.ebp) goto loc_002F0C99;  // 002F0C36 jnz 0x002F0C99
    c.ecx = R32(c.eax + 0x38u);  // 002F0C38 mov ecx, [eax+0x38]
    c.ebx = 0u;  // 002F0C3B xor ebx, ebx
    if (int32_t(c.ecx) <= int32_t(c.ebx)) {  // 002F0C3F jnle 0x002F0C92
        c.ecx = R32(c.eax + 0x80u);  // 002F0C41 mov ecx, [eax+0x80]
        Push(c, c.ebp);  // 002F0C47 push ebp
        CallAt(c, 0x002BC630, 0x002F0C4D);  // 002F0C48 call 0x002BC630
        c.eax = R32(c.esi);  // 002F0C4D mov eax, [esi]
        c.ecx = R32(c.eax + 0xC4u);  // 002F0C4F mov ecx, [eax+0xC4]
        c.ecx = c.ecx & c.edi;  // 002F0C55 and ecx, edi
        W32(c.eax + c.ecx * 4 + 0xC8u, 0xA3u);  // 002F0C57 mov dword ptr [eax+ecx*4+0xC8], 0xA3
        c.edx = R32(c.eax + 0xC4u);  // 002F0C62 mov edx, [eax+0xC4]
        c.edx = c.edx & c.edi;  // 002F0C68 and edx, edi
        W32(c.eax + c.edx * 4 + 0xD8u, c.ebx);  // 002F0C6A mov [eax+edx*4+0xD8], ebx
        c.ecx = R32(c.eax + 0xC4u);  // 002F0C71 mov ecx, [eax+0xC4]
        c.esp = c.esp + 0x4u;  // 002F0C77 add esp, 0x04
        c.ecx = c.ecx + 1u;  // 002F0C7A inc ecx
        W32(c.eax + 0xC4u, c.ecx);  // 002F0C7B mov [eax+0xC4], ecx
        CallAt(c, 0x002AC770, 0x002F0C86);  // 002F0C81 call 0x002AC770
        c.eax = R32(c.esi);  // 002F0C86 mov eax, [esi]
        W32(c.eax + 0x84u, 0xBu);  // 002F0C88 mov dword ptr [eax+0x84], 0x0B
    }
    c.edi = Pop(c);  // 002F0C92 pop edi
    c.ebx = Pop(c);  // 002F0C93 pop ebx
    c.esi = Pop(c);  // 002F0C94 pop esi
    c.eax = c.ebp;  // 002F0C95 mov eax, ebp
    c.ebp = Pop(c);  // 002F0C97 pop ebp
    return Ret(c);  // 002F0C98 ret
loc_002F0C99:
    if (c.edi != 0xBu) goto loc_002F0D16;  // 002F0C9C jnz 0x002F0D16
    c.edx = R32(c.eax + 0x34u);  // 002F0C9E mov edx, [eax+0x34]
    c.ebx = 0u;  // 002F0CA1 xor ebx, ebx
    if (int32_t(c.edx) > int32_t(c.ebx)) goto loc_002F0D16;  // 002F0CA5 jnle 0x002F0D16
    c.ecx = R32(c.ecx + 0x5DCu);  // 002F0CA7 mov ecx, [ecx+0x5DC]
    W32(c.eax + 0x38u, c.ecx);  // 002F0CAD mov [eax+0x38], ecx
    c.edx = R32(c.esi);  // 002F0CB0 mov edx, [esi]
    W32(c.edx + 0x34u, c.ebx);  // 002F0CB2 mov [edx+0x34], ebx
    CallAt(c, 0x002F0450, 0x002F0CBA);  // 002F0CB5 call 0x002F0450
    ua = c.eax;
    c.esi = R32(0x92EFF4u);  // 002F0CBC mov esi, [0x0092EFF4]
    if (ua == 0) {  // 002F0CC2 jnz 0x002F0CD1
        c.ecx = R32(c.esi);  // 002F0CC4 mov ecx, [esi]
        c.eax = R32(c.ecx + 0x80u);  // 002F0CC6 mov eax, [ecx+0x80]
        CallAt(c, 0x002B5530, 0x002F0CD1);  // 002F0CCC call 0x002B5530
    }
    c.eax = R32(c.esi);  // 002F0CD1 mov eax, [esi]
    c.esi = R32(c.eax + 0x94u);  // 002F0CD3 mov esi, [eax+0x94]
    CallAt(c, 0x002CDE20, 0x002F0CDE);  // 002F0CD9 call 0x002CDE20
    c.ecx = R32(0x92EFF4u);  // 002F0CDE mov ecx, [0x0092EFF4]
    c.edx = R32(c.ecx);  // 002F0CE4 mov edx, [ecx]
    W32(c.edx + 0x84u, c.ebx);  // 002F0CE6 mov [edx+0x84], ebx
    c.eax = R32(0x95F8F0u);  // 002F0CEC mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x34u);  // 002F0CF1 mov eax, [eax+0x34]
    if (c.eax != c.ebx) {  // 002F0CF6 jz 0x002F0D0A
        LoadSS(c, 0, R32(0x83EB34u));  // 002F0CF8 movss xmm0, dword ptr [0x0083EB34]
        W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 002F0D00 movss [eax+0x24], xmm0
        W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 002F0D05 movss [eax+0x28], xmm0
    }
    c.ecx = R32(c.ecx);  // 002F0D0A mov ecx, [ecx]
    W32(c.ecx + 0x3Cu, c.ebx);  // 002F0D0C mov [ecx+0x3C], ebx
loc_002F0D0F:
    c.edi = Pop(c);  // 002F0D0F pop edi
    c.ebx = Pop(c);  // 002F0D10 pop ebx
    c.esi = Pop(c);  // 002F0D11 pop esi
    c.eax = c.ebp;  // 002F0D12 mov eax, ebp
    c.ebp = Pop(c);  // 002F0D14 pop ebp
    return Ret(c);  // 002F0D15 ret
loc_002F0D16:
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + 0x3FCu)))));  // 002F0D16 movsx edx, byte ptr [eax+0x3FC]
    if (c.edx != R32(c.ecx)) goto loc_002F0D2E;  // 002F0D1F jnz 0x002F0D2E
    if (R32(c.ecx + 0x94u) != c.ebp) goto loc_002F0D2E;  // 002F0D27 jnz 0x002F0D2E
    if (c.edi == 0x3u) goto loc_002F0D0F;  // 002F0D2C jz 0x002F0D0F
loc_002F0D2E:
    c.edi = Pop(c);  // 002F0D2E pop edi
    c.ebx = Pop(c);  // 002F0D2F pop ebx
    c.esi = Pop(c);  // 002F0D30 pop esi
    c.eax = 0u;  // 002F0D31 xor eax, eax
    c.ebp = Pop(c);  // 002F0D33 pop ebp
    return Ret(c);  // 002F0D34 ret
}

// PM_WeaponFire (002F0D40)
// a shot: not while aiming in (flag 0x10000), nor for a rechambering weapon part way aimed (between 0x0083eb94 and
// 0x0083ed08), nor a class 8 weapon unless aimed (flag 0x20) with def +0x6f4, nor (with 0x0095f4dc) a class 3 one
// not fully aimed; the fire timers, the ammo check, and with no delay left: a round used (unless the clip is
// endless, -1, or eFlags 0x106000), the weapon time for types 1 and 5, the reload legs, the fire event (0xa6 for
// the last round, else 0xa3), the fire spread and the emptied weapon check
void PM_WeaponFire(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_002F0D40;
loc_002BBD30:
    c.edx = R32(0x95F4D8u);  // 002BBD30 mov edx, [0x0095F4D8]
    Push(c, c.esi);  // 002BBD36 push esi
    c.esi = R32(0x92EFF4u);  // 002BBD37 mov esi, [0x0092EFF4]
    c.ecx = R32(c.esi);  // 002BBD3D mov ecx, [esi]
    c.eax = R32(c.ecx + 0x80u);  // 002BBD3F mov eax, [ecx+0x80]
    c.edx = R32(c.edx + c.eax * 4);  // 002BBD45 mov edx, [edx+eax*4]
    Push(c, c.edi);  // 002BBD48 push edi
    c.edi = R32(c.edx + 0x6ECu);  // 002BBD49 mov edi, [edx+0x6EC]
    if (c.edi == 0) goto loc_002BBDBB;  // 002BBD51 jz 0x002BBDBB
    c.edi = R32(0x960020u);  // 002BBD53 mov edi, [0x00960020]
    Push(c, c.ebx);  // 002BBD59 push ebx
    if (R32(c.edi + 0x98u) == 0x8u) goto loc_002BBDBA;  // 002BBD61 jz 0x002BBDBA
    c.edi = R32(c.edx + 0x5A0u);  // 002BBD63 mov edi, [edx+0x5A0]
    c.ebx = R32(c.ecx + c.edi * 4 + 0x280u);  // 002BBD69 mov ebx, [ecx+edi*4+0x280]
    if (c.ebx != 0) goto loc_002BBDBA;  // 002BBD72 jnz 0x002BBDBA
    c.edx = R32(c.edx + 0x598u);  // 002BBD74 mov edx, [edx+0x598]
    c.edi = R32(c.ecx + c.edx * 4 + 0x110u);  // 002BBD7A mov edi, [ecx+edx*4+0x110]
    if (c.edi != 0) goto loc_002BBDBA;  // 002BBD83 jnz 0x002BBDBA
    CallAt(c, 0x002B5530, 0x002BBD8A);  // 002BBD85 call 0x002B5530
    c.eax = R32(c.esi);  // 002BBD8A mov eax, [esi]
    c.ecx = R32(c.eax + 0xC4u);  // 002BBD8C mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002BBD92 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, 0x97u);  // 002BBD95 mov dword ptr [eax+ecx*4+0xC8], 0x97
    c.edx = R32(c.eax + 0xC4u);  // 002BBDA0 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002BBDA6 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002BBDA9 mov dword ptr [eax+edx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002BBDB4 inc [eax+0xC4]
loc_002BBDBA:
    c.ebx = Pop(c);  // 002BBDBA pop ebx
loc_002BBDBB:
    c.edi = Pop(c);  // 002BBDBB pop edi
    c.esi = Pop(c);  // 002BBDBC pop esi
    return Ret(c);  // 002BBDBD ret
loc_002F0D40:
    c.eax = R32(0x92EFF4u);  // 002F0D40 mov eax, [0x0092EFF4]
    Push(c, c.esi);  // 002F0D45 push esi
    c.esi = R32(c.eax);  // 002F0D46 mov esi, [eax]
    c.edx = R32(c.esi + 0x2Cu);  // 002F0D48 mov edx, [esi+0x2C]
    if ((c.edx & 0x10000u) != 0) goto loc_002F0EE0;  // 002F0D51 jnz 0x002F0EE0
    c.ecx = R32(0x960020u);  // 002F0D57 mov ecx, [0x00960020]
    c.eax = R32(c.ecx + 0x6D8u);  // 002F0D5D mov eax, [ecx+0x6D8]
    ua = c.eax;
    LoadSS(c, 0, R32(0x83ED08u));  // 002F0D65 movss xmm0, dword ptr [0x0083ED08]
    if (ua == 0) goto loc_002F0D8D;  // 002F0D6D jz 0x002F0D8D
    if (!(c.xmm[0].f[0] > F(c.esi + 0x88u))) goto loc_002F0D8D;  // 002F0D76 jbe 0x002F0D8D
    LoadSS(c, 1, R32(c.esi + 0x88u));  // 002F0D78 movss xmm1, dword ptr [esi+0x88]
    if (c.xmm[1].f[0] > F(0x83EB94u)) goto loc_002F0EE0;  // 002F0D87 jnbe 0x002F0EE0
loc_002F0D8D:
    c.eax = R32(c.ecx + 0x98u);  // 002F0D8D mov eax, [ecx+0x98]
    ua = c.eax; ub = 0x8u;
    Push(c, c.edi);  // 002F0D96 push edi
    if (ua == ub) {  // 002F0D97 jnz 0x002F0DB0
        if (((c.edx & 0xFF) & 0x20u) == 0) goto loc_002F0EDF;  // 002F0D9C jz 0x002F0EDF
        c.edi = R32(c.ecx + 0x6F4u);  // 002F0DA2 mov edi, [ecx+0x6F4]
        if (c.edi == 0) goto loc_002F0EDF;  // 002F0DAA jz 0x002F0EDF
    }
    SetLow8(c.ecx, uint32_t(R8(0x95F4DCu)));  // 002F0DB0 mov cl, byte ptr [0x0095F4DC]
    if ((c.ecx & 0xFF) == 0) goto loc_002F0DD5;  // 002F0DB8 jz 0x002F0DD5
    if (c.eax != 0x3u) goto loc_002F0DD5;  // 002F0DBD jnz 0x002F0DD5
    if (((c.edx & 0xFF) & 0x20u) == 0) goto loc_002F0EDF;  // 002F0DC2 jz 0x002F0EDF
    if (c.xmm[0].f[0] > F(c.esi + 0x88u)) goto loc_002F0EDF;  // 002F0DCF jnbe 0x002F0EDF
loc_002F0DD5:
    c.eax = R32(c.esp + 0xCu);  // 002F0DD5 mov eax, [esp+0x0C]
    CallAt(c, 0x002C21F0, 0x002F0DDE);  // 002F0DD9 call 0x002C21F0
    CallAt(c, 0x002F0450, 0x002F0DE3);  // 002F0DDE call 0x002F0450
    if (c.eax == 0) goto loc_002F0EDF;  // 002F0DE5 jz 0x002F0EDF
    c.esi = R32(0x92EFF4u);  // 002F0DEB mov esi, [0x0092EFF4]
    c.eax = R32(c.esi);  // 002F0DF1 mov eax, [esi]
    c.ecx = R32(c.eax + 0x38u);  // 002F0DF3 mov ecx, [eax+0x38]
    if (c.ecx != 0) goto loc_002F0EDF;  // 002F0DF8 jnz 0x002F0EDF
    c.ecx = R32(c.eax + 0x80u);  // 002F0DFE mov ecx, [eax+0x80]
    c.edx = R32(0x95F4D8u);  // 002F0E04 mov edx, [0x0095F4D8]
    c.edx = R32(c.edx + c.ecx * 4);  // 002F0E0A mov edx, [edx+ecx*4]
    c.edx = R32(c.edx + 0x5A0u);  // 002F0E0D mov edx, [edx+0x5A0]
    if (R32(c.eax + c.edx * 4 + 0x280u) == 0xFFFFFFFFu) goto loc_002F0E33;  // 002F0E1B jz 0x002F0E33
    if ((R32(c.eax + 0xC0u) & 0x106000u) != 0) goto loc_002F0E33;  // 002F0E27 jnz 0x002F0E33
    Push(c, 0x1u);  // 002F0E29 push 0x01
    CallAt(c, 0x002BC630, 0x002F0E30);  // 002F0E2B call 0x002BC630
    c.esp = c.esp + 0x4u;  // 002F0E30 add esp, 0x04
loc_002F0E33:
    c.eax = R32(0x960020u);  // 002F0E33 mov eax, [0x00960020]
    if (R32(c.eax + 0x94u) == 0x1u) {  // 002F0E3F jnz 0x002F0E51
        c.edx = R32(c.eax + 0x5DCu);  // 002F0E41 mov edx, [eax+0x5DC]
        c.ecx = R32(c.esi);  // 002F0E47 mov ecx, [esi]
        W32(c.ecx + 0x34u, c.edx);  // 002F0E49 mov [ecx+0x34], edx
        c.eax = R32(0x960020u);  // 002F0E4C mov eax, [0x00960020]
    }
    if (R32(c.eax + 0x94u) == 0x5u) {  // 002F0E58 jnz 0x002F0E65
        c.ecx = R32(c.esi);  // 002F0E5A mov ecx, [esi]
        c.edx = R32(c.eax + 0x5DCu);  // 002F0E5C mov edx, [eax+0x5DC]
        W32(c.ecx + 0x34u, c.edx);  // 002F0E62 mov [ecx+0x34], edx
    }
    CallAt(c, 0x002C2170, 0x002F0E6A);  // 002F0E65 call 0x002C2170
    c.esi = R32(c.esi);  // 002F0E6A mov esi, [esi]
    c.ecx = R32(c.esi + 0x80u);  // 002F0E6C mov ecx, [esi+0x80]
    CallAt(c, 0x002BC5E0, 0x002F0E77);  // 002F0E72 call 0x002BC5E0
    if (c.eax != 0) {  // 002F0E79 jz 0x002F0EA5
        c.eax = R32(c.esi + 0xC4u);  // 002F0E7B mov eax, [esi+0xC4]
        c.eax = c.eax & 0x3u;  // 002F0E81 and eax, 0x03
        W32(c.esi + c.eax * 4 + 0xC8u, 0xA6u);  // 002F0E84 mov dword ptr [esi+eax*4+0xC8], 0xA6
        c.ecx = R32(c.esi + 0xC4u);  // 002F0E8F mov ecx, [esi+0xC4]
        c.ecx = c.ecx & 0x3u;  // 002F0E95 and ecx, 0x03
        W32(c.esi + c.ecx * 4 + 0xD8u, 0x0u);  // 002F0E98 mov dword ptr [esi+ecx*4+0xD8], 0x00
        goto loc_002F0ECD;  // 002F0EA3 jmp 0x002F0ECD
    }
    c.edx = R32(c.esi + 0xC4u);  // 002F0EA5 mov edx, [esi+0xC4]
    c.edx = c.edx & 0x3u;  // 002F0EAB and edx, 0x03
    W32(c.esi + c.edx * 4 + 0xC8u, 0xA3u);  // 002F0EAE mov dword ptr [esi+edx*4+0xC8], 0xA3
    c.eax = R32(c.esi + 0xC4u);  // 002F0EB9 mov eax, [esi+0xC4]
    c.eax = c.eax & 0x3u;  // 002F0EBF and eax, 0x03
    W32(c.esi + c.eax * 4 + 0xD8u, 0x0u);  // 002F0EC2 mov dword ptr [esi+eax*4+0xD8], 0x00
loc_002F0ECD:
    W32(c.esi + 0xC4u, R32(c.esi + 0xC4u) + 1u);  // 002F0ECD inc [esi+0xC4]
    CallAt(c, 0x002AC770, 0x002F0ED8);  // 002F0ED3 call 0x002AC770
    c.edi = Pop(c);  // 002F0ED8 pop edi
    c.esi = Pop(c);  // 002F0ED9 pop esi
    goto loc_002BBD30;  // 002F0EDA jmp 0x002BBD30
loc_002F0EDF:
    c.edi = Pop(c);  // 002F0EDF pop edi
loc_002F0EE0:
    c.esi = Pop(c);  // 002F0EE0 pop esi
    return Ret(c);  // 002F0EE1 ret
}

// PM_CheckFireButtonRelease (002F0EF0)
// the fire button let go (unless held back by the argument), not while cooking: a weapon fired with button 1 (slot
// type not 4) back to ready (legs to idle when it was firing); an offhand (slot type 4) thrown with button 2:
// delay +0x5dc, the ammo check (out of it the weapon leaves its slot), CG_SelectWeapon (0x002cde20) of ps +0x94,
// ready, and for a def of type 1 the HUD's cook bar (0x0095f8f0 +0x34) reset to 0x0083eb34; 1 when handled
void PM_CheckFireButtonRelease(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x960020u);  // 002F0EF0 mov eax, [0x00960020]
    Push(c, c.ebx);  // 002F0EF5 push ebx
    Push(c, c.ebp);  // 002F0EF6 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002F0EF7 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002F0EFB push esi
    c.esi = R32(0x92EFF4u);  // 002F0EFC mov esi, [0x0092EFF4]
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x8u)));  // 002F0F02 mov cl, byte ptr [esi+0x08]
    SetLow8(c.ebx, (c.ecx & 0xFF));  // 002F0F05 mov bl, cl
    SetLow8(c.ebx, (c.ebx & 0xFF) & 0x1u);  // 002F0F07 and bl, 0x01
    ua = (c.ebx & 0xFF);
    Push(c, c.edi);  // 002F0F0A push edi
    c.edi = 0x4u;  // 002F0F0B mov edi, 0x04
    if (ua != 0) goto loc_002F0F42;  // 002F0F10 jnz 0x002F0F42
    if (R32(c.eax + 0x9Cu) == c.edi) goto loc_002F0F42;  // 002F0F18 jz 0x002F0F42
    if (R32(c.eax + 0x94u) != 0x1u) goto loc_002F0F42;  // 002F0F21 jnz 0x002F0F42
    c.edx = R32(c.eax + 0x6E4u);  // 002F0F23 mov edx, [eax+0x6E4]
    if (c.edx == 0) goto loc_002F0F42;  // 002F0F2B jz 0x002F0F42
    c.edx = R32(c.esi);  // 002F0F2D mov edx, [esi]
    c.edx = R32(c.edx + 0x3Cu);  // 002F0F2F mov edx, [edx+0x3C]
    if (int32_t(c.edx) >= int32_t(R32(c.eax + 0x618u))) goto loc_002F0F42;  // 002F0F38 jnl 0x002F0F42
    if (c.edx != 0) goto loc_002F10BC;  // 002F0F3C jnz 0x002F10BC
loc_002F0F42:
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x2u);  // 002F0F42 and cl, 0x02
    if ((c.ecx & 0xFF) != 0) goto loc_002F0F77;  // 002F0F45 jnz 0x002F0F77
    if (R32(c.eax + 0x9Cu) != c.edi) goto loc_002F0F77;  // 002F0F4D jnz 0x002F0F77
    if (R32(c.eax + 0x94u) != 0x1u) goto loc_002F0F77;  // 002F0F56 jnz 0x002F0F77
    c.edx = R32(c.eax + 0x6E4u);  // 002F0F58 mov edx, [eax+0x6E4]
    if (c.edx == 0) goto loc_002F0F77;  // 002F0F60 jz 0x002F0F77
    c.edx = R32(c.esi);  // 002F0F62 mov edx, [esi]
    c.edx = R32(c.edx + 0x3Cu);  // 002F0F64 mov edx, [edx+0x3C]
    if (int32_t(c.edx) >= int32_t(R32(c.eax + 0x618u))) goto loc_002F0F77;  // 002F0F6D jnl 0x002F0F77
    if (c.edx != 0) goto loc_002F10BC;  // 002F0F71 jnz 0x002F10BC
loc_002F0F77:
    if ((c.ebx & 0xFF) != 0) goto loc_002F0FDB;  // 002F0F79 jnz 0x002F0FDB
    if (R32(c.eax + 0x9Cu) == c.edi) goto loc_002F0FDB;  // 002F0F81 jz 0x002F0FDB
    if (c.ebp != 0) goto loc_002F0FDB;  // 002F0F85 jnz 0x002F0FDB
    c.eax = R32(c.esi);  // 002F0F87 mov eax, [esi]
    if (R32(c.eax + 0x84u) != 0x3u) goto loc_002F0FC5;  // 002F0F90 jnz 0x002F0FC5
    SetLow8(c.edx, uint32_t(R8(c.esi + 0xAu)));  // 002F0F92 mov dl, byte ptr [esi+0x0A]
    c.ecx = 0u;  // 002F0F95 xor ecx, ecx
    if ((c.edx & 0xFF) == 0) goto loc_002F0FC5;  // 002F0F99 jz 0x002F0FC5
    LoadSS(c, 0, R32(c.eax + 0x88u));  // 002F0F9B movss xmm0, dword ptr [eax+0x88]
    if (c.xmm[0].f[0] > F(0x83EC18u)) {  // 002F0FAA jbe 0x002F0FB1
        c.ecx = 0x17u;  // 002F0FAC mov ecx, 0x17
    }
    c.eax = R32(c.eax + 0x4ECu);  // 002F0FB1 mov eax, [eax+0x4EC]
    c.eax = c.eax & 0xFFFFFDFFu;  // 002F0FB7 and eax, 0xFFFFFDFF
    if (c.eax == c.ecx) goto loc_002F0FC5;  // 002F0FBE jz 0x002F0FC5
    CallAt(c, 0x002AC7E0, 0x002F0FC5);  // 002F0FC0 call 0x002AC7E0
loc_002F0FC5:
    c.ecx = R32(c.esi);  // 002F0FC5 mov ecx, [esi]
    c.edi = Pop(c);  // 002F0FC7 pop edi
    c.esi = Pop(c);  // 002F0FC8 pop esi
    c.ebp = Pop(c);  // 002F0FC9 pop ebp
    W32(c.ecx + 0x84u, 0x0u);  // 002F0FCA mov dword ptr [ecx+0x84], 0x00
    c.eax = 0x1u;  // 002F0FD4 mov eax, 0x01
    c.ebx = Pop(c);  // 002F0FD9 pop ebx
    return Ret(c);  // 002F0FDA ret
loc_002F0FDB:
    if ((c.ecx & 0xFF) != 0) goto loc_002F10BC;  // 002F0FDD jnz 0x002F10BC
    if (R32(c.eax + 0x9Cu) != c.edi) goto loc_002F10BC;  // 002F0FE9 jnz 0x002F10BC
    if (c.ebp != 0) goto loc_002F10BC;  // 002F0FF1 jnz 0x002F10BC
    c.edx = R32(c.esi);  // 002F0FF7 mov edx, [esi]
    if (R32(c.edx + 0x84u) != 0x3u) goto loc_002F103B;  // 002F1000 jnz 0x002F103B
    SetLow8(c.ebx, uint32_t(R8(c.esi + 0xAu)));  // 002F1002 mov bl, byte ptr [esi+0x0A]
    c.ecx = 0u;  // 002F1005 xor ecx, ecx
    if ((c.ebx & 0xFF) == 0) goto loc_002F103B;  // 002F1009 jz 0x002F103B
    LoadSS(c, 0, R32(c.edx + 0x88u));  // 002F100B movss xmm0, dword ptr [edx+0x88]
    if (c.xmm[0].f[0] > F(0x83EC18u)) {  // 002F101A jbe 0x002F1021
        c.ecx = 0x17u;  // 002F101C mov ecx, 0x17
    }
    c.edx = R32(c.edx + 0x4ECu);  // 002F1021 mov edx, [edx+0x4EC]
    c.edx = c.edx & 0xFFFFFDFFu;  // 002F1027 and edx, 0xFFFFFDFF
    if (c.edx == c.ecx) goto loc_002F103B;  // 002F102F jz 0x002F103B
    CallAt(c, 0x002AC7E0, 0x002F1036);  // 002F1031 call 0x002AC7E0
    c.eax = R32(0x960020u);  // 002F1036 mov eax, [0x00960020]
loc_002F103B:
    c.edx = R32(c.eax + 0x5DCu);  // 002F103B mov edx, [eax+0x5DC]
    c.ecx = R32(c.esi);  // 002F1041 mov ecx, [esi]
    W32(c.ecx + 0x38u, c.edx);  // 002F1043 mov [ecx+0x38], edx
    c.eax = R32(c.esi);  // 002F1046 mov eax, [esi]
    c.edi = 0u;  // 002F1048 xor edi, edi
    W32(c.eax + 0x34u, c.edi);  // 002F104A mov [eax+0x34], edi
    CallAt(c, 0x002F0450, 0x002F1052);  // 002F104D call 0x002F0450
    ua = c.eax;
    c.esi = R32(0x92EFF4u);  // 002F1054 mov esi, [0x0092EFF4]
    if (ua == 0) {  // 002F105A jnz 0x002F1069
        c.ecx = R32(c.esi);  // 002F105C mov ecx, [esi]
        c.eax = R32(c.ecx + 0x80u);  // 002F105E mov eax, [ecx+0x80]
        CallAt(c, 0x002B5530, 0x002F1069);  // 002F1064 call 0x002B5530
    }
    c.ecx = R32(c.esi);  // 002F1069 mov ecx, [esi]
    c.esi = R32(c.ecx + 0x94u);  // 002F106B mov esi, [ecx+0x94]
    CallAt(c, 0x002CDE20, 0x002F1076);  // 002F1071 call 0x002CDE20
    c.edx = R32(0x92EFF4u);  // 002F1076 mov edx, [0x0092EFF4]
    c.eax = R32(c.edx);  // 002F107C mov eax, [edx]
    W32(c.eax + 0x84u, c.edi);  // 002F107E mov [eax+0x84], edi
    c.ecx = R32(0x960020u);  // 002F1084 mov ecx, [0x00960020]
    if (R32(c.ecx + 0x94u) != 0x1u) goto loc_002F10B2;  // 002F1091 jnz 0x002F10B2
    c.edx = R32(0x95F8F0u);  // 002F1093 mov edx, [0x0095F8F0]
    c.eax = R32(c.edx + 0x34u);  // 002F1099 mov eax, [edx+0x34]
    if (c.eax == c.edi) goto loc_002F10B2;  // 002F109E jz 0x002F10B2
    LoadSS(c, 0, R32(0x83EB34u));  // 002F10A0 movss xmm0, dword ptr [0x0083EB34]
    W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 002F10A8 movss [eax+0x24], xmm0
    W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 002F10AD movss [eax+0x28], xmm0
loc_002F10B2:
    c.edi = Pop(c);  // 002F10B2 pop edi
    c.esi = Pop(c);  // 002F10B3 pop esi
    c.ebp = Pop(c);  // 002F10B4 pop ebp
    c.eax = 0x1u;  // 002F10B5 mov eax, 0x01
    c.ebx = Pop(c);  // 002F10BA pop ebx
    return Ret(c);  // 002F10BB ret
loc_002F10BC:
    c.edi = Pop(c);  // 002F10BC pop edi
    c.esi = Pop(c);  // 002F10BD pop esi
    c.ebp = Pop(c);  // 002F10BE pop ebp
    c.eax = 0u;  // 002F10BF xor eax, eax
    c.ebx = Pop(c);  // 002F10C1 pop ebx
    return Ret(c);  // 002F10C2 ret
}

// PM_Weapon (002F1220)
// the weapon for a command (Q3 PM_Weapon), not while ps +0x2c 0x800: none for a dead player; nothing while ps +0xc0
// 0x6000; in a scripted view (0x100000) the ADS fraction and back to ready, the torso to idle; else the ADS fraction,
// the bar's full mark, a cooked grenade's fuse (def +0x94 1 with +0x6e4: event 0xb7 when lit, counting down by msec
// to the throw (ammo used, event 0xc6, PM_CheckWeaponEmptied), the fire time kept with the button held); then the
// state machine: button flag, ADS transition, weapon change, reload, melee, rechamber, full spread while moving on a
// ladder or prone or in states 0xa and 0xb, and the first of reload end, weapon timers, change end, grenade throw,
// three state pieces (0x002b4b30, 0x002b4ab0, 0x002b4a30), fire release, the check 0x002d5ba0 (not with
// 0x0095bf9c) and the fire itself
void PM_Weapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    goto loc_002F1220;
loc_002BBD30:
    c.edx = R32(0x95F4D8u);  // 002BBD30 mov edx, [0x0095F4D8]
    Push(c, c.esi);  // 002BBD36 push esi
    c.esi = R32(0x92EFF4u);  // 002BBD37 mov esi, [0x0092EFF4]
    c.ecx = R32(c.esi);  // 002BBD3D mov ecx, [esi]
    c.eax = R32(c.ecx + 0x80u);  // 002BBD3F mov eax, [ecx+0x80]
    c.edx = R32(c.edx + c.eax * 4);  // 002BBD45 mov edx, [edx+eax*4]
    Push(c, c.edi);  // 002BBD48 push edi
    c.edi = R32(c.edx + 0x6ECu);  // 002BBD49 mov edi, [edx+0x6EC]
    if (c.edi == 0) goto loc_002BBDBB;  // 002BBD51 jz 0x002BBDBB
    c.edi = R32(0x960020u);  // 002BBD53 mov edi, [0x00960020]
    Push(c, c.ebx);  // 002BBD59 push ebx
    if (R32(c.edi + 0x98u) == 0x8u) goto loc_002BBDBA;  // 002BBD61 jz 0x002BBDBA
    c.edi = R32(c.edx + 0x5A0u);  // 002BBD63 mov edi, [edx+0x5A0]
    c.ebx = R32(c.ecx + c.edi * 4 + 0x280u);  // 002BBD69 mov ebx, [ecx+edi*4+0x280]
    if (c.ebx != 0) goto loc_002BBDBA;  // 002BBD72 jnz 0x002BBDBA
    c.edx = R32(c.edx + 0x598u);  // 002BBD74 mov edx, [edx+0x598]
    c.edi = R32(c.ecx + c.edx * 4 + 0x110u);  // 002BBD7A mov edi, [ecx+edx*4+0x110]
    if (c.edi != 0) goto loc_002BBDBA;  // 002BBD83 jnz 0x002BBDBA
    CallAt(c, 0x002B5530, 0x002BBD8A);  // 002BBD85 call 0x002B5530
    c.eax = R32(c.esi);  // 002BBD8A mov eax, [esi]
    c.ecx = R32(c.eax + 0xC4u);  // 002BBD8C mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002BBD92 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, 0x97u);  // 002BBD95 mov dword ptr [eax+ecx*4+0xC8], 0x97
    c.edx = R32(c.eax + 0xC4u);  // 002BBDA0 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002BBDA6 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, 0x0u);  // 002BBDA9 mov dword ptr [eax+edx*4+0xD8], 0x00
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002BBDB4 inc [eax+0xC4]
loc_002BBDBA:
    c.ebx = Pop(c);  // 002BBDBA pop ebx
loc_002BBDBB:
    c.edi = Pop(c);  // 002BBDBB pop edi
    c.esi = Pop(c);  // 002BBDBC pop esi
    return Ret(c);  // 002BBDBD ret
loc_002F1220:
    Push(c, c.ecx);  // 002F1220 push ecx
    Push(c, c.ebx);  // 002F1221 push ebx
    Push(c, c.esi);  // 002F1222 push esi
    c.esi = R32(0x92EFF4u);  // 002F1223 mov esi, [0x0092EFF4]
    c.eax = R32(c.esi);  // 002F1229 mov eax, [esi]
    c.ecx = R32(c.eax + 0x2Cu);  // 002F122B mov ecx, [eax+0x2C]
    c.ebx = 0u;  // 002F122E xor ebx, ebx
    ua = ((c.ecx >> 8) & 0xFF); ub = 0x8u;
    W32(c.esp + 0x8u, c.ebx);  // 002F1233 mov [esp+0x08], ebx
    if ((ua & ub) != 0) goto loc_002F1583;  // 002F1237 jnz 0x002F1583
    if (R32(0x95BF9Cu) != c.ebx) {  // 002F1243 jz 0x002F124D
        W32(c.esp + 0x8u, 0x1u);  // 002F1245 mov dword ptr [esp+0x08], 0x01
    }
    if (int32_t(R32(c.eax + 0x24u)) >= int32_t(0x4u)) {  // 002F1251 jl 0x002F125D
        c.esi = Pop(c);  // 002F1253 pop esi
        W32(c.eax + 0x80u, c.ebx);  // 002F1254 mov [eax+0x80], ebx
        c.ebx = Pop(c);  // 002F125A pop ebx
        c.ecx = Pop(c);  // 002F125B pop ecx
        return Ret(c);  // 002F125C ret
    }
    c.eax = R32(c.eax + 0xC0u);  // 002F125D mov eax, [eax+0xC0]
    if ((((c.eax >> 8) & 0xFF) & 0x60u) != 0) goto loc_002F1583;  // 002F1266 jnz 0x002F1583
    if ((c.eax & 0x106000u) != 0) {  // 002F1271 jz 0x002F12DE
        CallAt(c, 0x002AC840, 0x002F1278);  // 002F1273 call 0x002AC840
        c.eax = R32(c.esi);  // 002F1278 mov eax, [esi]
        if (R32(c.eax + 0x84u) != c.ebx) {  // 002F1280 jz 0x002F1289
            c.ecx = 0u;  // 002F1282 xor ecx, ecx
            CallAt(c, 0x002AC7E0, 0x002F1289);  // 002F1284 call 0x002AC7E0
        }
        c.ecx = R32(c.esi);  // 002F1289 mov ecx, [esi]
        W32(c.ecx + 0x34u, c.ebx);  // 002F128B mov [ecx+0x34], ebx
        c.edx = R32(c.esi);  // 002F128E mov edx, [esi]
        W32(c.edx + 0x38u, c.ebx);  // 002F1290 mov [edx+0x38], ebx
        c.eax = R32(c.esi);  // 002F1293 mov eax, [esi]
        W32(c.eax + 0x84u, c.ebx);  // 002F1295 mov [eax+0x84], ebx
        SetLow8(c.eax, uint32_t(R8(c.esi + 0xAu)));  // 002F129B mov al, byte ptr [esi+0x0A]
        c.ecx = 0u;  // 002F129E xor ecx, ecx
        if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_002F1583;  // 002F12A2 jz 0x002F1583
        c.esi = R32(c.esi);  // 002F12A8 mov esi, [esi]
        LoadSS(c, 0, R32(c.esi + 0x88u));  // 002F12AA movss xmm0, dword ptr [esi+0x88]
        if (c.xmm[0].f[0] > F(0x83EC18u)) {  // 002F12B9 jbe 0x002F12C0
            c.ecx = 0x17u;  // 002F12BB mov ecx, 0x17
        }
        c.edx = R32(c.esi + 0x4ECu);  // 002F12C0 mov edx, [esi+0x4EC]
        c.edx = c.edx & 0xFFFFFDFFu;  // 002F12C6 and edx, 0xFFFFFDFF
        if (c.edx == c.ecx) goto loc_002F1583;  // 002F12CE jz 0x002F1583
        c.esi = Pop(c);  // 002F12D4 pop esi
        c.ebx = Pop(c);  // 002F12D5 pop ebx
        c.esp = c.esp + 0x4u;  // 002F12D6 add esp, 0x04
        return Jump(c, 0x002AC7E0);  // 002F12D9 jmp 0x002AC7E0
    }
    CallAt(c, 0x002AC840, 0x002F12E3);  // 002F12DE call 0x002AC840
    c.eax = R32(0x95F8F0u);  // 002F12E3 mov eax, [0x0095F8F0]
    c.eax = R32(c.eax + 0x34u);  // 002F12E8 mov eax, [eax+0x34]
    if (c.eax != c.ebx) {  // 002F12ED jz 0x002F1301
        LoadSS(c, 0, R32(0x83EB34u));  // 002F12EF movss xmm0, dword ptr [0x0083EB34]
        W32(c.eax + 0x24u, c.xmm[0].u[0]);  // 002F12F7 movss [eax+0x24], xmm0
        W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 002F12FC movss [eax+0x28], xmm0
    }
    c.ecx = R32(0x960020u);  // 002F1301 mov ecx, [0x00960020]
    ua = R32(c.ecx + 0x94u); ub = 0x1u;
    Push(c, c.edi);  // 002F130E push edi
    if (ua != ub) goto loc_002F1483;  // 002F130F jnz 0x002F1483
    ua = R32(c.ecx + 0x6E4u); ub = c.ebx;
    c.edi = R32(0x8FEF44u);  // 002F131B mov edi, [0x008FEF44]
    if (ua == ub) goto loc_002F139D;  // 002F1321 jz 0x002F139D
    c.eax = R32(c.esi);  // 002F1323 mov eax, [esi]
    c.edx = R32(c.eax + 0x3Cu);  // 002F1325 mov edx, [eax+0x3C]
    if (int32_t(c.edx) < int32_t(R32(c.ecx + 0x618u))) goto loc_002F139D;  // 002F132E jl 0x002F139D
    c.ecx = c.edx;  // 002F1330 mov ecx, edx
    c.ecx = c.ecx + 0xFFFFFFF6u;  // 002F1332 add ecx, 0xFFFFFFF6
    W32(c.eax + 0x3Cu, c.ecx);  // 002F1335 mov [eax+0x3C], ecx
    c.eax = R32(0x960020u);  // 002F1338 mov eax, [0x00960020]
    c.ecx = R32(c.eax + 0x618u);  // 002F133D mov ecx, [eax+0x618]
    c.edx = R32(0x95F8F0u);  // 002F1343 mov edx, [0x0095F8F0]
    c.eax = R32(c.edx + 0x34u);  // 002F1349 mov eax, [edx+0x34]
    c.ecx = c.ecx - c.edi;  // 002F134C sub ecx, edi
    ua = c.eax; ub = c.ebx;
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002F1350 cvtsi2ss xmm0, ecx
    if (ua != ub) {  // 002F1354 jz 0x002F136B
        c.ecx = R32(c.esi);  // 002F1356 mov ecx, [esi]
        c.edx = R32(c.ecx + 0x3Cu);  // 002F1358 mov edx, [ecx+0x3C]
        c.edx = c.edx - c.edi;  // 002F135B sub edx, edi
        c.xmm[1].f[0] = float(int32_t(c.edx));  // 002F135D cvtsi2ss xmm1, edx
        W32(c.eax + 0x24u, c.xmm[1].u[0]);  // 002F1361 movss [eax+0x24], xmm1
        W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 002F1366 movss [eax+0x28], xmm0
    }
    c.eax = R32(c.esi);  // 002F136B mov eax, [esi]
    c.ecx = R32(c.eax + 0xC4u);  // 002F136D mov ecx, [eax+0xC4]
    c.ecx = c.ecx & 0x3u;  // 002F1373 and ecx, 0x03
    W32(c.eax + c.ecx * 4 + 0xC8u, 0xB7u);  // 002F1376 mov dword ptr [eax+ecx*4+0xC8], 0xB7
    c.edx = R32(c.eax + 0xC4u);  // 002F1381 mov edx, [eax+0xC4]
    c.edx = c.edx & 0x3u;  // 002F1387 and edx, 0x03
    W32(c.eax + c.edx * 4 + 0xD8u, c.ebx);  // 002F138A mov [eax+edx*4+0xD8], ebx
    W32(c.eax + 0xC4u, R32(c.eax + 0xC4u) + 1u);  // 002F1391 inc [eax+0xC4]
    c.ecx = R32(0x960020u);  // 002F1397 mov ecx, [0x00960020]
loc_002F139D:
    c.eax = R32(c.esi);  // 002F139D mov eax, [esi]
    c.edx = R32(c.eax + 0x3Cu);  // 002F139F mov edx, [eax+0x3C]
    if (int32_t(c.edx) <= int32_t(c.ebx)) goto loc_002F1483;  // 002F13A4 jle 0x002F1483
    if (R32(c.ecx + 0x6E4u) == c.ebx) goto loc_002F13FE;  // 002F13B0 jz 0x002F13FE
    if (int32_t(c.edx) >= int32_t(R32(c.ecx + 0x618u))) goto loc_002F13FE;  // 002F13B8 jnl 0x002F13FE
    c.ecx = R32(0x95FFA8u);  // 002F13BA mov ecx, [0x0095FFA8]
    c.edx = c.edx - c.ecx;  // 002F13C0 sub edx, ecx
    W32(c.eax + 0x3Cu, c.edx);  // 002F13C2 mov [eax+0x3C], edx
    c.ecx = R32(0x960020u);  // 002F13C5 mov ecx, [0x00960020]
    c.eax = R32(0x95F8F0u);  // 002F13CB mov eax, [0x0095F8F0]
    c.edx = R32(c.ecx + 0x618u);  // 002F13D0 mov edx, [ecx+0x618]
    c.eax = R32(c.eax + 0x34u);  // 002F13D6 mov eax, [eax+0x34]
    c.edx = c.edx - c.edi;  // 002F13D9 sub edx, edi
    ua = c.eax; ub = c.ebx;
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002F13DD cvtsi2ss xmm0, edx
    if (ua == ub) goto loc_002F13FE;  // 002F13E1 jz 0x002F13FE
    c.ecx = R32(c.esi);  // 002F13E3 mov ecx, [esi]
    c.edx = R32(c.ecx + 0x3Cu);  // 002F13E5 mov edx, [ecx+0x3C]
    c.edx = c.edx - c.edi;  // 002F13E8 sub edx, edi
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 002F13EA cvtsi2ss xmm1, edx
    W32(c.eax + 0x24u, c.xmm[1].u[0]);  // 002F13EE movss [eax+0x24], xmm1
    W32(c.eax + 0x28u, c.xmm[0].u[0]);  // 002F13F3 movss [eax+0x28], xmm0
    c.ecx = R32(0x960020u);  // 002F13F8 mov ecx, [0x00960020]
loc_002F13FE:
    c.eax = R32(c.esi);  // 002F13FE mov eax, [esi]
    if (int32_t(R32(c.eax + 0x3Cu)) <= int32_t(c.ebx)) {  // 002F1403 jnle 0x002F1461
        c.ecx = R32(c.eax + 0x80u);  // 002F1405 mov ecx, [eax+0x80]
        Push(c, 0x1u);  // 002F140B push 0x01
        CallAt(c, 0x002BC630, 0x002F1412);  // 002F140D call 0x002BC630
        c.eax = R32(c.esi);  // 002F1412 mov eax, [esi]
        c.ecx = R32(c.eax + 0xC4u);  // 002F1414 mov ecx, [eax+0xC4]
        c.ecx = c.ecx & 0x3u;  // 002F141A and ecx, 0x03
        W32(c.eax + c.ecx * 4 + 0xC8u, 0xC6u);  // 002F141D mov dword ptr [eax+ecx*4+0xC8], 0xC6
        c.edx = R32(c.eax + 0xC4u);  // 002F1428 mov edx, [eax+0xC4]
        c.edx = c.edx & 0x3u;  // 002F142E and edx, 0x03
        W32(c.eax + c.edx * 4 + 0xD8u, c.ebx);  // 002F1431 mov [eax+edx*4+0xD8], ebx
        c.ecx = R32(c.eax + 0xC4u);  // 002F1438 mov ecx, [eax+0xC4]
        c.esp = c.esp + 0x4u;  // 002F143E add esp, 0x04
        c.ecx = c.ecx + 1u;  // 002F1441 inc ecx
        W32(c.eax + 0xC4u, c.ecx);  // 002F1442 mov [eax+0xC4], ecx
        c.eax = R32(c.esi);  // 002F1448 mov eax, [esi]
        W32(c.eax + 0x38u, c.ebx);  // 002F144A mov [eax+0x38], ebx
        c.ecx = R32(c.esi);  // 002F144D mov ecx, [esi]
        c.edi = Pop(c);  // 002F144F pop edi
        c.esi = Pop(c);  // 002F1450 pop esi
        W32(c.ecx + 0x34u, 0x640u);  // 002F1451 mov dword ptr [ecx+0x34], 0x640
        c.ebx = Pop(c);  // 002F1458 pop ebx
        c.esp = c.esp + 0x4u;  // 002F1459 add esp, 0x04
        goto loc_002BBD30;  // 002F145C jmp 0x002BBD30
    }
    if ((uint32_t(R8(c.esi + 0x8u)) & 0x1u) == 0) goto loc_002F1483;  // 002F1465 jz 0x002F1483
    if (R32(c.ecx + 0x9Cu) == 0x4u) goto loc_002F1483;  // 002F146E jz 0x002F1483
    c.edx = R32(c.eax + 0x38u);  // 002F1470 mov edx, [eax+0x38]
    c.ecx = R32(0x95FFA8u);  // 002F1473 mov ecx, [0x0095FFA8]
    c.edx = c.edx - c.ecx;  // 002F1479 sub edx, ecx
    if (int32_t(c.edx) > 0) goto loc_002F1483;  // 002F147D jnle 0x002F1483
    c.ecx = c.ecx + 1u;  // 002F147F inc ecx
    W32(c.eax + 0x38u, c.ecx);  // 002F1480 mov [eax+0x38], ecx
loc_002F1483:
    CallAt(c, 0x002C24D0, 0x002F1488);  // 002F1483 call 0x002C24D0
    c.esi = c.eax;  // 002F1488 mov esi, eax
    CallAt(c, 0x002C25E0, 0x002F148F);  // 002F148A call 0x002C25E0
    CallAt(c, 0x002C2380, 0x002F1494);  // 002F148F call 0x002C2380
    CallAt(c, 0x002F0530, 0x002F1499);  // 002F1494 call 0x002F0530
    Push(c, c.esi);  // 002F1499 push esi
    CallAt(c, 0x002DB680, 0x002F149F);  // 002F149A call 0x002DB680
    Push(c, c.esi);  // 002F149F push esi
    CallAt(c, 0x002C28F0, 0x002F14A5);  // 002F14A0 call 0x002C28F0
    c.esp = c.esp + 0x8u;  // 002F14A5 add esp, 0x08
    if (c.eax != 0) goto loc_002F1582;  // 002F14AA jnz 0x002F1582
    c.eax = R32(0x92EFF4u);  // 002F14B0 mov eax, [0x0092EFF4]
    c.edx = R32(c.eax);  // 002F14B5 mov edx, [eax]
    c.ecx = R32(c.edx + 0x2Cu);  // 002F14B7 mov ecx, [edx+0x2C]
    if (((c.ecx & 0xFF) & 0x1u) != 0) {  // 002F14BD jz 0x002F14C9
        if (uint32_t(R8(c.eax + 0x18u)) != (c.ebx & 0xFF)) goto loc_002F14EB;  // 002F14C2 jnz 0x002F14EB
        if (uint32_t(R8(c.eax + 0x19u)) != (c.ebx & 0xFF)) goto loc_002F14EB;  // 002F14C7 jnz 0x002F14EB
    }
    if ((c.ecx & 0x10000u) != 0) {  // 002F14CF jz 0x002F14DB
        if (uint32_t(R8(c.eax + 0x18u)) != (c.ebx & 0xFF)) goto loc_002F14EB;  // 002F14D4 jnz 0x002F14EB
        if (uint32_t(R8(c.eax + 0x19u)) != (c.ebx & 0xFF)) goto loc_002F14EB;  // 002F14D9 jnz 0x002F14EB
    }
    c.ecx = R32(c.edx + 0x84u);  // 002F14DB mov ecx, [edx+0x84]
    if (c.ecx == 0xAu) goto loc_002F14EB;  // 002F14E4 jz 0x002F14EB
    if (c.ecx != 0xBu) goto loc_002F14FB;  // 002F14E9 jnz 0x002F14FB
loc_002F14EB:
    LoadSS(c, 0, R32(0x83EB8Cu));  // 002F14EB movss xmm0, dword ptr [0x0083EB8C]
    W32(c.edx + 0x4F0u, c.xmm[0].u[0]);  // 002F14F3 movss [edx+0x4F0], xmm0
loc_002F14FB:
    if (c.esi == c.ebx) {  // 002F14FD jnz 0x002F150B
        c.eax = R32(c.eax);  // 002F14FF mov eax, [eax]
        if (R32(c.eax + 0x34u) != c.ebx) goto loc_002F1582;  // 002F1504 jnz 0x002F1582
        if (R32(c.eax + 0x38u) != c.ebx) goto loc_002F1582;  // 002F1509 jnz 0x002F1582
    }
    Push(c, c.esi);  // 002F150B push esi
    CallAt(c, 0x002EE6A0, 0x002F1511);  // 002F150C call 0x002EE6A0
    c.esp = c.esp + 0x4u;  // 002F1511 add esp, 0x04
    if (c.eax != 0) goto loc_002F1582;  // 002F1516 jnz 0x002F1582
    CallAt(c, 0x002C20E0, 0x002F151D);  // 002F1518 call 0x002C20E0
    if (c.eax != 0) goto loc_002F1582;  // 002F151F jnz 0x002F1582
    CallAt(c, 0x002BBE40, 0x002F1526);  // 002F1521 call 0x002BBE40
    if (c.eax != 0) goto loc_002F1582;  // 002F1528 jnz 0x002F1582
    CallAt(c, 0x002F0AE0, 0x002F152F);  // 002F152A call 0x002F0AE0
    if (c.eax != 0) goto loc_002F1582;  // 002F1531 jnz 0x002F1582
    CallAt(c, 0x002B4B30, 0x002F1538);  // 002F1533 call 0x002B4B30
    if (c.eax != 0) goto loc_002F1582;  // 002F153A jnz 0x002F1582
    CallAt(c, 0x002B4AB0, 0x002F1541);  // 002F153C call 0x002B4AB0
    if (c.eax != 0) goto loc_002F1582;  // 002F1543 jnz 0x002F1582
    CallAt(c, 0x002B4A30, 0x002F154A);  // 002F1545 call 0x002B4A30
    if (c.eax != 0) goto loc_002F1582;  // 002F154C jnz 0x002F1582
    c.eax = R32(0x92EFF4u);  // 002F154E mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002F1553 mov ecx, [eax]
    if (R32(c.ecx + 0x80u) == c.ebx) goto loc_002F1582;  // 002F155B jz 0x002F1582
    Push(c, c.esi);  // 002F155D push esi
    CallAt(c, 0x002F0EF0, 0x002F1563);  // 002F155E call 0x002F0EF0
    c.esp = c.esp + 0x4u;  // 002F1563 add esp, 0x04
    if (c.eax != 0) goto loc_002F1582;  // 002F1568 jnz 0x002F1582
    if (R32(c.esp + 0xCu) != c.ebx) goto loc_002F1582;  // 002F156E jnz 0x002F1582
    CallAt(c, 0x002D5BA0, 0x002F1575);  // 002F1570 call 0x002D5BA0
    if (c.eax != 0) goto loc_002F1582;  // 002F1577 jnz 0x002F1582
    Push(c, c.esi);  // 002F1579 push esi
    CallAt(c, 0x002F0D40, 0x002F157F);  // 002F157A call 0x002F0D40
    c.esp = c.esp + 0x4u;  // 002F157F add esp, 0x04
loc_002F1582:
    c.edi = Pop(c);  // 002F1582 pop edi
loc_002F1583:
    c.esi = Pop(c);  // 002F1583 pop esi
    c.ebx = Pop(c);  // 002F1584 pop ebx
    c.ecx = Pop(c);  // 002F1585 pop ecx
    return Ret(c);  // 002F1586 ret
}

// Pmove (002F1C80)
// a player's move for one command: with move flag 0x4000 the command's buttons (but the top two of the second byte)
// and moves cleared; commandTime (ps +0x20) brought within a second of the command's time (50 ms with flag 0x40000),
// then PmoveSingle in steps of at most 666 ms (pm +0x12c with pm +0x128) until it is reached, pm +0x1a set to 0x14
// after a step that ends in flag 8; then Player_RecordEyeHistory; pm (0x0092eff4) set for the while
void Pmove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi);  // 002F1C80 mov eax, [esi]
    c.ecx = R32(c.eax + 0x2Cu);  // 002F1C82 mov ecx, [eax+0x2C]
    if ((((c.ecx >> 8) & 0xFF) & 0x40u) != 0) {  // 002F1C88 jz 0x002F1CA3
        SetLow8(c.ecx, uint32_t(R8(c.esi + 0x9u)));  // 002F1C8A mov cl, byte ptr [esi+0x09]
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0xC0u);  // 002F1C8D and cl, 0xC0
        W8(c.esi + 0x18u, uint8_t(0x0u));  // 002F1C90 mov byte ptr [esi+0x18], 0x00
        W8(c.esi + 0x19u, uint8_t(0x0u));  // 002F1C94 mov byte ptr [esi+0x19], 0x00
        W8(c.esi + 0x1Au, uint8_t(0x0u));  // 002F1C98 mov byte ptr [esi+0x1A], 0x00
        W8(c.esi + 0x8u, uint8_t(0x0u));  // 002F1C9C mov byte ptr [esi+0x08], 0x00
        W8(c.esi + 0x9u, uint8_t((c.ecx & 0xFF)));  // 002F1CA0 mov byte ptr [esi+0x09], cl
    }
    c.ecx = R32(c.eax + 0x20u);  // 002F1CA3 mov ecx, [eax+0x20]
    Push(c, c.edi);  // 002F1CA6 push edi
    c.edi = R32(c.esi + 0x4u);  // 002F1CA7 mov edi, [esi+0x04]
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_002F1D68;  // 002F1CAC jl 0x002F1D68
    c.ecx = c.ecx + 0x3E8u;  // 002F1CB2 add ecx, 0x3E8
    if (int32_t(c.edi) > int32_t(c.ecx)) {  // 002F1CBA jle 0x002F1CC5
        c.ecx = c.edi - 0x3E8u;  // 002F1CBC lea ecx, [edi-0x3E8]
        W32(c.eax + 0x20u, c.ecx);  // 002F1CC2 mov [eax+0x20], ecx
    }
    c.eax = R32(c.esi);  // 002F1CC5 mov eax, [esi]
    if ((R32(c.eax + 0x2Cu) & 0x40000u) == 0) goto loc_002F1CE2;  // 002F1CCE jz 0x002F1CE2
    c.ecx = R32(c.eax + 0x20u);  // 002F1CD0 mov ecx, [eax+0x20]
    c.edx = c.edi;  // 002F1CD3 mov edx, edi
    c.edx = c.edx - c.ecx;  // 002F1CD5 sub edx, ecx
    if (int32_t(c.edx) <= int32_t(0x32u)) goto loc_002F1CE2;  // 002F1CDA jle 0x002F1CE2
    c.ecx = c.edi - 0x32u;  // 002F1CDC lea ecx, [edi-0x32]
    W32(c.eax + 0x20u, c.ecx);  // 002F1CDF mov [eax+0x20], ecx
loc_002F1CE2:
    c.eax = R32(c.esi);  // 002F1CE2 mov eax, [esi]
    W32(c.esi + 0x7Cu, 0x0u);  // 002F1CE4 mov dword ptr [esi+0x7C], 0x00
    ua = R32(c.eax + 0x20u); ub = c.edi;
    W32(0x92EFF4u, c.esi);  // 002F1CEE mov [0x0092EFF4], esi
    if (ua == ub) goto loc_002F1D53;  // 002F1CF4 jz 0x002F1D53
    goto loc_002F1D00;  // 002F1CF6 jmp 0x002F1D00
loc_002F1D00:
    c.ecx = R32(c.eax + 0x20u);  // 002F1D00 mov ecx, [eax+0x20]
    c.edx = R32(c.esi + 0x128u);  // 002F1D03 mov edx, [esi+0x128]
    c.eax = c.edi;  // 002F1D09 mov eax, edi
    c.eax = c.eax - c.ecx;  // 002F1D0B sub eax, ecx
    if (c.edx != 0) {  // 002F1D0F jz 0x002F1D1F
        c.edx = R32(c.esi + 0x12Cu);  // 002F1D11 mov edx, [esi+0x12C]
        if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_002F1D2B;  // 002F1D19 jle 0x002F1D2B
        c.eax = c.edx;  // 002F1D1B mov eax, edx
        goto loc_002F1D2B;  // 002F1D1D jmp 0x002F1D2B
    }
    if (int32_t(c.eax) <= int32_t(0x29Au)) goto loc_002F1D2B;  // 002F1D24 jle 0x002F1D2B
    c.eax = 0x29Au;  // 002F1D26 mov eax, 0x29A
loc_002F1D2B:
    c.edx = R32(c.esp + 0x8u);  // 002F1D2B mov edx, [esp+0x08]
    Push(c, c.edx);  // 002F1D2F push edx
    c.ecx = c.ecx + c.eax;  // 002F1D30 add ecx, eax
    Push(c, c.esi);  // 002F1D32 push esi
    W32(c.esi + 0x4u, c.ecx);  // 002F1D33 mov [esi+0x04], ecx
    CallAt(c, 0x002F1590, 0x002F1D3B);  // 002F1D36 call 0x002F1590
    c.eax = R32(c.esi);  // 002F1D3B mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x2Cu)));  // 002F1D3D mov cl, byte ptr [eax+0x2C]
    c.esp = c.esp + 0x8u;  // 002F1D40 add esp, 0x08
    if (((c.ecx & 0xFF) & 0x8u) != 0) {  // 002F1D46 jz 0x002F1D4C
        W8(c.esi + 0x1Au, uint8_t(0x14u));  // 002F1D48 mov byte ptr [esi+0x1A], 0x14
    }
    c.ecx = R32(c.esi);  // 002F1D4C mov ecx, [esi]
    if (R32(c.ecx + 0x20u) != c.edi) goto loc_002F1D00;  // 002F1D51 jnz 0x002F1D00
loc_002F1D53:
    c.edx = R32(c.esi);  // 002F1D53 mov edx, [esi]
    Push(c, c.edx);  // 002F1D55 push edx
    CallAt(c, 0x00207C60, 0x002F1D5B);  // 002F1D56 call 0x00207C60
    c.esp = c.esp + 0x4u;  // 002F1D5B add esp, 0x04
    W32(0x92EFF4u, 0x0u);  // 002F1D5E mov dword ptr [0x0092EFF4], 0x00
loc_002F1D68:
    c.edi = Pop(c);  // 002F1D68 pop edi
    return Ret(c);  // 002F1D69 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002ACB90) { decomp::exact::BG_GetSharedAmmoCap(ctx); }
DECOMP_FUNC(002ACBC0) { decomp::exact::BG_GetMaxAmmo(ctx); }
DECOMP_FUNC(002ACDB0) { decomp::exact::BG_SetupWeaponItems(ctx); }
DECOMP_FUNC(002ACF50) { decomp::exact::BG_SetupWeaponTransitionRates(ctx); }
DECOMP_FUNC(002AD430) { decomp::exact::PM_UpdateAimDownSightFlag(ctx); }
DECOMP_FUNC(002AD520) { decomp::exact::PM_UpdateButtonFlag(ctx); }
DECOMP_FUNC(002AD5E0) { decomp::exact::PM_EvalLerpCurve(ctx); }
DECOMP_FUNC(002AD680) { decomp::exact::PM_ViewHeightLerpTime(ctx); }
DECOMP_FUNC(002EBAF0) { decomp::exact::PM_FoliageSounds(ctx); }
DECOMP_FUNC(002EBC80) { decomp::exact::PM_FootstepEvent(ctx); }
DECOMP_FUNC(002EBEF0) { decomp::exact::PM_GroundTrace(ctx); }
DECOMP_FUNC(002EC330) { decomp::exact::PM_StepSlideMove(ctx); }
DECOMP_FUNC(002ECC80) { decomp::exact::PM_Footsteps(ctx); }
DECOMP_FUNC(002ED650) { decomp::exact::PM_AirMove(ctx); }
DECOMP_FUNC(002EE6A0) { decomp::exact::PM_UpdateWeaponReload(ctx); }
DECOMP_FUNC(002F0530) { decomp::exact::PM_CheckWeaponReload(ctx); }
DECOMP_FUNC(002F0AE0) { decomp::exact::PM_UpdateGrenadeThrow(ctx); }
DECOMP_FUNC(002F0D40) { decomp::exact::PM_WeaponFire(ctx); }
DECOMP_FUNC(002F0EF0) { decomp::exact::PM_CheckFireButtonRelease(ctx); }
DECOMP_FUNC(002F1220) { decomp::exact::PM_Weapon(ctx); }
DECOMP_FUNC(002F1C80) { decomp::exact::Pmove(ctx); }
