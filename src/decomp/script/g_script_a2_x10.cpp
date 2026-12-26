// script/g_script: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// BroScr_FlagWhilePlayerLooksAway (00120030): (self): every frame sets the entity flag 0x400 while the player looks away from it and clears it while he looks at it
void BroScr_FlagWhilePlayerLooksAway(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x74u;  // 00120030 sub esp, 0x74
    Push(c, c.ebx);  // 00120033 push ebx
    Push(c, c.esi);  // 00120034 push esi
    c.esi = R32(c.esp + 0x80u);  // 00120035 mov esi, [esp+0x80]
    SetLow8(c.ebx, 0x1u);  // 0012003C mov bl, 0x01
    // 0012003E mov edi, edi (filler)
loc_00120040:
    c.eax = R32(0x922EECu);  // 00120040 mov eax, [0x00922EEC]
    Push(c, c.eax);  // 00120045 push eax
    c.ecx = c.esp + 0x5Cu;  // 00120046 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0012004A push ecx
    CallAt(c, R32(0x922B20u), 0x00120051);  // 0012004B call [0x00922B20]
    c.edx = R32(c.eax);  // 00120051 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00120053 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 00120056 mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x8u);  // 0012005A mov edx, [eax+0x08]
    c.eax = c.esp + 0x6Cu;  // 0012005D lea eax, [esp+0x6C]
    Push(c, c.esi);  // 00120061 push esi
    Push(c, c.eax);  // 00120062 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 00120063 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 00120067 mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x00120071);  // 0012006B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00120071 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00120073 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00120076 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 00120079 mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0012007D movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 00120083 subss xmm0, [esp+0x38]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00120089 movss [esp+0x44], xmm0
    W32(c.esp + 0x30u, c.edx);  // 0012008F mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00120093 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x3Cu);  // 00120099 subss xmm0, [esp+0x3C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0012009F movss [esp+0x48], xmm0
    W32(c.esp + 0x34u, c.eax);  // 001200A5 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 001200A9 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 001200AF subss xmm0, [esp+0x40]
    c.ecx = c.esp + 0x44u;  // 001200B5 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 001200B9 push ecx
    c.edx = c.esp + 0x24u;  // 001200BA lea edx, [esp+0x24]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001200BE movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 001200C4 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 001200CC push edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001200CD movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001200D3 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001200D9 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922284u), 0x001200E5);  // 001200DF call [0x00922284]
    c.eax = R32(c.esp + 0x28u);  // 001200E5 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 001200E9 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 001200ED mov edx, [esp+0x30]
    W32(c.esp + 0x64u, c.eax);  // 001200F1 mov [esp+0x64], eax
    c.eax = R32(0x922EECu);  // 001200F5 mov eax, [0x00922EEC]
    W32(c.esp + 0x68u, c.ecx);  // 001200FA mov [esp+0x68], ecx
    Push(c, c.eax);  // 001200FE push eax
    c.ecx = c.esp + 0x8Cu;  // 001200FF lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 00120106 push ecx
    W32(c.esp + 0x74u, c.edx);  // 00120107 mov [esp+0x74], edx
    CallAt(c, R32(0x922BA0u), 0x00120111);  // 0012010B call [0x00922BA0]
    c.edx = R32(c.eax);  // 00120111 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00120113 mov ecx, [eax+0x04]
    c.xmm[1] = X86Xmm{};  // 00120116 xorps xmm1, xmm1
    W32(c.esp + 0x64u, c.ecx);  // 00120119 mov [esp+0x64], ecx
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 0012011D movss xmm0, dword ptr [esp+0x64]
    W32(c.esp + 0x60u, c.edx);  // 00120123 mov [esp+0x60], edx
    c.edx = R32(c.eax + 0x8u);  // 00120127 mov edx, [eax+0x08]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0012012A movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00120130 mov eax, [esp+0x28]
    c.esp = c.esp + 0x20u;  // 00120134 add esp, 0x20
    W32(c.esp + 0xCu, c.eax);  // 00120137 mov [esp+0x0C], eax
    fa = c.xmm[1].f[0]; fb = F(c.esp + 0xCu);
    W32(c.esp + 0x48u, c.edx);  // 00120140 mov [esp+0x48], edx
    if (fa > fb) {  // 00120144 jbe 0x0012014D
        c.eax = 0x1u;  // 00120146 mov eax, 0x01
        goto loc_0012014F;  // 0012014B jmp 0x0012014F
    }
    c.eax = 0u;  // 0012014D xor eax, eax
loc_0012014F:
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0012014F cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 00120156 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012015A jnp 0x00120164
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 0012015C addss xmm0, [0x0083EBCC]
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x50u);  // 00120164 subss xmm0, [esp+0x50]
    if (c.xmm[0].f[0] > F(0x83EF1Cu)) goto loc_0012019F;  // 00120171 jnbe 0x0012019F
    LoadSS(c, 1, R32(0x83EF18u));  // 00120173 movss xmm1, dword ptr [0x0083EF18]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) goto loc_0012019F;  // 0012017E jnbe 0x0012019F
    if ((c.ebx & 0xFF) != 0) goto loc_001201AF;  // 00120182 jnz 0x001201AF
    Push(c, c.esi);  // 00120184 push esi
    SetLow8(c.ebx, 0x1u);  // 00120185 mov bl, 0x01
    CallAt(c, R32(0x922564u), 0x0012018D);  // 00120187 call [0x00922564]
    c.esp = c.esp + 0x4u;  // 0012018D add esp, 0x04
    Push(c, 0x0u);  // 00120190 push 0x00
    CallAt(c, 0x0011E540, 0x00120197);  // 00120192 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00120197 add esp, 0x04
    goto loc_00120040;  // 0012019A jmp 0x00120040
loc_0012019F:
    if ((c.ebx & 0xFF) == 0) goto loc_001201AF;  // 001201A1 jz 0x001201AF
    Push(c, c.esi);  // 001201A3 push esi
    SetLow8(c.ebx, 0u);  // 001201A4 xor bl, bl
    CallAt(c, R32(0x922568u), 0x001201AC);  // 001201A6 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 001201AC add esp, 0x04
loc_001201AF:
    Push(c, 0x0u);  // 001201AF push 0x00
    CallAt(c, 0x0011E540, 0x001201B6);  // 001201B1 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 001201B6 add esp, 0x04
    goto loc_00120040;  // 001201B9 jmp 0x00120040
}

// BroScr_FlakvierlingThink (00148760): (the flakvierling, its model) the thread of a Flakvierling gun: its animations by its model (v_flakvierling, flakvierling_base), its crew's threads, and for each notify the shot (the view shaken, the damage and the fire thread) or its two animations played in turn
void BroScr_FlakvierlingThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00148760 push 0xFFFFFFFF
    Push(c, 0x36CA84u);  // 00148762 push 0x36CA84
    c.eax = R32(c.fs_base);  // 00148767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014876D push eax
    W32(c.fs_base, c.esp);  // 0014876E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00148775 sub esp, 0x58
    Push(c, c.ebx);  // 00148778 push ebx
    Push(c, c.ebp);  // 00148779 push ebp
    Push(c, c.esi);  // 0014877A push esi
    c.esi = R32(c.esp + 0x74u);  // 0014877B mov esi, [esp+0x74]
    Push(c, c.edi);  // 0014877F push edi
    Push(c, 0x6730AE8u);  // 00148780 push 0x6730AE8
    Push(c, c.esi);  // 00148785 push esi
    CallAt(c, R32(0x922188u), 0x0014878C);  // 00148786 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0014878C add esp, 0x08
    c.eax = c.esp + 0x18u;  // 0014878F lea eax, [esp+0x18]
    c.ebp = 0u;  // 00148793 xor ebp, ebp
    Push(c, c.eax);  // 00148795 push eax
    c.ecx = c.esp + 0x7Cu;  // 00148796 lea ecx, [esp+0x7C]
    W32(c.esp + 0x18u, c.ebp);  // 0014879A mov [esp+0x18], ebp
    W32(c.esp + 0x14u, c.ebp);  // 0014879E mov [esp+0x14], ebp
    CallAt(c, 0x00119DE0, 0x001487A7);  // 001487A2 call 0x00119DE0
    Push(c, 0x824C44u);  // 001487A7 push 0x824C44
    Push(c, c.eax);  // 001487AC push eax
    W32(c.esp + 0x78u, c.ebp);  // 001487AD mov [esp+0x78], ebp
    CallAt(c, 0x0011D7C0, 0x001487B6);  // 001487B1 call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 001487B6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 001487B9 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 001487BC lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001487C0 mov bl, al
    W32(c.esp + 0x70u, c.edi);  // 001487C2 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x001487CB);  // 001487C6 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0x78u;  // 001487CD lea ecx, [esp+0x78]
    if (ua != 0) {  // 001487D1 jz 0x001487EC
        Push(c, 0x7F49C4u);  // 001487D3 push 0x7F49C4
        CallAt(c, 0x0011EB50, 0x001487DD);  // 001487D8 call 0x0011EB50
        c.ecx = c.esp + 0x78u;  // 001487DD lea ecx, [esp+0x78]
        W32(c.esp + 0x70u, 0x1u);  // 001487E1 mov dword ptr [esp+0x70], 0x01
        Push(c, c.ecx);  // 001487E9 push ecx
        goto loc_00148803;  // 001487EA jmp 0x00148803
    }
    Push(c, 0x7F49B0u);  // 001487EC push 0x7F49B0
    CallAt(c, 0x0011EB50, 0x001487F6);  // 001487F1 call 0x0011EB50
    c.edx = c.esp + 0x78u;  // 001487F6 lea edx, [esp+0x78]
    W32(c.esp + 0x70u, 0x2u);  // 001487FA mov dword ptr [esp+0x70], 0x02
    Push(c, c.edx);  // 00148802 push edx
loc_00148803:
    Push(c, c.esi);  // 00148803 push esi
    CallAt(c, R32(0x9225F0u), 0x0014880A);  // 00148804 call [0x009225F0]
    c.ecx = c.esp + 0x80u;  // 0014880A lea ecx, [esp+0x80]
    c.esp = c.esp + 0x8u;  // 00148811 add esp, 0x08
    W32(c.esp + 0x70u, c.edi);  // 00148814 mov [esp+0x70], edi
    CallAt(c, 0x0011D640, 0x0014881D);  // 00148818 call 0x0011D640
    // 0014881D lea ecx, [ecx] (filler)
loc_00148820:
    c.eax = 0xAC1C7BACu;  // 00148820 mov eax, 0xAC1C7BAC
    Push(c, c.eax);  // 00148825 push eax
    Push(c, c.ecx);  // 00148826 push ecx
    c.eax = c.esp;  // 00148827 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00148829 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0014882D mov [eax], esi
    CallAt(c, 0x0011E570, 0x00148834);  // 0014882F call 0x0011E570
    Push(c, c.esi);  // 00148834 push esi
    CallAt(c, 0x0011DB20, 0x0014883A);  // 00148835 call 0x0011DB20
    c.edi = c.eax;  // 0014883A mov edi, eax
    c.esp = c.esp + 0xCu;  // 0014883C add esp, 0x0C
    if (c.edi == c.ebp) {  // 00148841 jnz 0x00148848
        c.edi = 0x922E94u;  // 00148843 mov edi, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00148848 push 0x2CD69A2A
    c.ecx = c.edi;  // 0014884D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00148854);  // 0014884F call 0x0011DB70
    if (c.eax == c.ebp) {  // 00148856 jnz 0x00148885
        W32(c.esp + 0x20u, c.ebp);  // 00148858 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 0014885C mov [esp+0x24], ebp
        W32(c.esp + 0x28u, c.ebp);  // 00148860 mov [esp+0x28], ebp
        c.eax = c.esp + 0x20u;  // 00148864 lea eax, [esp+0x20]
        Push(c, c.eax);  // 00148868 push eax
        Push(c, 0x2CD69A2Au);  // 00148869 push 0x2CD69A2A
        c.ecx = c.edi;  // 0014886E mov ecx, edi
        W32(c.esp + 0x78u, 0x3u);  // 00148870 mov dword ptr [esp+0x78], 0x03
        CallAt(c, 0x0017C590, 0x0014887D);  // 00148878 call 0x0017C590
        W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 0014887D mov dword ptr [esp+0x70], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 00148885 mov edi, [eax]
    if (R32(c.edi + 0x8u) <= c.ebp) {  // 0014888A jnbe 0x00148897
        Push(c, 0x4u);  // 0014888C push 0x04
        Push(c, 0x1u);  // 0014888E push 0x01
        c.ecx = c.edi;  // 00148890 mov ecx, edi
        CallAt(c, 0x0017BFB0, 0x00148897);  // 00148892 call 0x0017BFB0
    }
    c.edi = R32(c.edi);  // 00148897 mov edi, [edi]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x4u)));  // 00148899 mov al, byte ptr [edi+0x04]
    if ((c.eax & 0xFF) != 0) goto loc_00148976;  // 0014889E jnz 0x00148976
    Push(c, c.esi);  // 001488A4 push esi
    CallAt(c, 0x0011DB20, 0x001488AA);  // 001488A5 call 0x0011DB20
    c.edi = c.eax;  // 001488AA mov edi, eax
    c.esp = c.esp + 0x4u;  // 001488AC add esp, 0x04
    if (c.edi == c.ebp) {  // 001488B1 jnz 0x001488B8
        c.edi = 0x922E94u;  // 001488B3 mov edi, 0x922E94
    }
    Push(c, 0xD8E13E71u);  // 001488B8 push 0xD8E13E71
    c.ecx = c.edi;  // 001488BD mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001488C4);  // 001488BF call 0x0011DB70
    if (c.eax == c.ebp) {  // 001488C6 jnz 0x001488E3
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001488C8 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x78u, uint8_t((c.ecx & 0xFF)));  // 001488CE mov byte ptr [esp+0x78], cl
        c.edx = R32(c.esp + 0x78u);  // 001488D2 mov edx, [esp+0x78]
        Push(c, c.edx);  // 001488D6 push edx
        Push(c, 0xD8E13E71u);  // 001488D7 push 0xD8E13E71
        c.ecx = c.edi;  // 001488DC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001488E3);  // 001488DE call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00148976;  // 001488E6 jnz 0x00148976
    Push(c, c.esi);  // 001488EC push esi
    CallAt(c, R32(0x9228D4u), 0x001488F3);  // 001488ED call [0x009228D4]
    c.eax = c.esp + 0x54u;  // 001488F3 lea eax, [esp+0x54]
    Push(c, c.esi);  // 001488F7 push esi
    Push(c, c.eax);  // 001488F8 push eax
    CallAt(c, R32(0x922B20u), 0x001488FF);  // 001488F9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001488FF mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00148901 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00148905 mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 00148908 push 0x450CA000
    c.ecx = c.esp + 0x3Cu;  // 0014890D lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00148911 push ecx
    W32(c.esp + 0x44u, c.edx);  // 00148912 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00148916 mov eax, [eax+0x08]
    Push(c, 0x3DCCCCCDu);  // 00148919 push 0x3DCCCCCD
    Push(c, 0x3E4CCCCDu);  // 0014891E push 0x3E4CCCCD
    W32(c.esp + 0x50u, c.eax);  // 00148923 mov [esp+0x50], eax
    CallAt(c, R32(0x922444u), 0x0014892D);  // 00148927 call [0x00922444]
    Push(c, 0xCu);  // 0014892D push 0x0C
    CallAt(c, R32(0x922928u), 0x00148935);  // 0014892F call [0x00922928]
    c.esp = c.esp + 0x20u;  // 00148935 add esp, 0x20
    if (c.eax != c.ebp) {  // 0014893A jz 0x00148960
        Push(c, c.ebp);  // 0014893C push ebp
        Push(c, c.eax);  // 0014893D push eax
        Push(c, c.esi);  // 0014893E push esi
        Push(c, c.ebp);  // 0014893F push ebp
        Push(c, c.ebp);  // 00148940 push ebp
        W32(c.eax, 0x7F5BA0u);  // 00148941 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1301D0u);  // 00148947 mov dword ptr [eax+0x04], 0x1301D0
        Push(c, c.ebp);  // 0014894E push ebp
        W32(c.eax + 0x8u, c.esi);  // 0014894F mov [eax+0x08], esi
        CallAt(c, R32(0x92216Cu), 0x00148958);  // 00148952 call [0x0092216C]
        c.esp = c.esp + 0x18u;  // 00148958 add esp, 0x18
        goto loc_00148B26;  // 0014895B jmp 0x00148B26
    }
    Push(c, c.ebp);  // 00148960 push ebp
    c.eax = 0u;  // 00148961 xor eax, eax
    Push(c, c.eax);  // 00148963 push eax
    Push(c, c.esi);  // 00148964 push esi
    Push(c, c.ebp);  // 00148965 push ebp
    Push(c, c.ebp);  // 00148966 push ebp
    Push(c, c.ebp);  // 00148967 push ebp
    CallAt(c, R32(0x92216Cu), 0x0014896E);  // 00148968 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0014896E add esp, 0x18
    goto loc_00148B26;  // 00148971 jmp 0x00148B26
loc_00148976:
    Push(c, c.esi);  // 00148976 push esi
    CallAt(c, R32(0x9228D4u), 0x0014897D);  // 00148977 call [0x009228D4]
    c.edx = c.esp + 0x60u;  // 0014897D lea edx, [esp+0x60]
    Push(c, c.esi);  // 00148981 push esi
    Push(c, c.edx);  // 00148982 push edx
    CallAt(c, R32(0x922B20u), 0x00148989);  // 00148983 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00148989 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0014898B mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0014898F mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 00148992 push 0x450CA000
    c.ecx = c.esp + 0x48u;  // 00148997 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0014899B push ecx
    W32(c.esp + 0x50u, c.edx);  // 0014899C mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 001489A0 mov eax, [eax+0x08]
    Push(c, 0x3DCCCCCDu);  // 001489A3 push 0x3DCCCCCD
    Push(c, 0x3E4CCCCDu);  // 001489A8 push 0x3E4CCCCD
    W32(c.esp + 0x5Cu, c.eax);  // 001489AD mov [esp+0x5C], eax
    CallAt(c, R32(0x922444u), 0x001489B7);  // 001489B1 call [0x00922444]
    c.edx = R32(c.esp + 0x2Cu);  // 001489B7 mov edx, [esp+0x2C]
    c.edi = R32(0x8CD168u);  // 001489BB mov edi, [0x008CD168]
    c.eax = 0u;  // 001489C1 xor eax, eax
    c.esp = c.esp + 0x1Cu;  // 001489C3 add esp, 0x1C
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.edi)) ? 1u : 0u);  // 001489C8 setnle al
    if (c.eax == c.ebp) goto loc_00148AB3;  // 001489CD jz 0x00148AB3
    Push(c, c.esi);  // 001489D3 push esi
    CallAt(c, 0x0011DB20, 0x001489D9);  // 001489D4 call 0x0011DB20
    c.edi = c.eax;  // 001489D9 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001489DB add esp, 0x04
    if (c.edi == c.ebp) {  // 001489E0 jnz 0x001489E7
        c.edi = 0x922E94u;  // 001489E2 mov edi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 001489E7 push 0xD60FB3D
    c.ecx = c.edi;  // 001489EC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001489F3);  // 001489EE call 0x0011DB70
    if (c.eax == c.ebp) {  // 001489F5 jnz 0x00148A04
        Push(c, c.ebp);  // 001489F7 push ebp
        Push(c, 0xD60FB3Du);  // 001489F8 push 0xD60FB3D
        c.ecx = c.edi;  // 001489FD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00148A04);  // 001489FF call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00148A04 mov eax, [eax]
    Push(c, c.eax);  // 00148A06 push eax
    CallAt(c, 0x0011DB20, 0x00148A0C);  // 00148A07 call 0x0011DB20
    c.edi = c.eax;  // 00148A0C mov edi, eax
    c.esp = c.esp + 0x4u;  // 00148A0E add esp, 0x04
    if (c.edi == c.ebp) {  // 00148A13 jnz 0x00148A1A
        c.edi = 0x922E94u;  // 00148A15 mov edi, 0x922E94
    }
    Push(c, 0xE29137E5u);  // 00148A1A push 0xE29137E5
    c.ecx = c.edi;  // 00148A1F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00148A26);  // 00148A21 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00148A28 jnz 0x00148A44
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00148A2A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 00148A2F mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 00148A33 mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 00148A37 push ecx
        Push(c, 0xE29137E5u);  // 00148A38 push 0xE29137E5
        c.ecx = c.edi;  // 00148A3D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00148A44);  // 00148A3F call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00148AB3;  // 00148A47 jz 0x00148AB3
    c.xmm[0] = X86Xmm{};  // 00148A49 xorps xmm0, xmm0
    Push(c, c.esi);  // 00148A4C push esi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00148A4D movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00148A53 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00148A59 movss [esp+0x50], xmm0
    CallAt(c, 0x0011DB20, 0x00148A64);  // 00148A5F call 0x0011DB20
    c.edi = c.eax;  // 00148A64 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00148A66 add esp, 0x04
    if (c.edi == c.ebp) {  // 00148A6B jnz 0x00148A72
        c.edi = 0x922E94u;  // 00148A6D mov edi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 00148A72 push 0xD60FB3D
    c.ecx = c.edi;  // 00148A77 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00148A7E);  // 00148A79 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00148A80 jnz 0x00148A8F
        Push(c, c.ebp);  // 00148A82 push ebp
        Push(c, 0xD60FB3Du);  // 00148A83 push 0xD60FB3D
        c.ecx = c.edi;  // 00148A88 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00148A8F);  // 00148A8A call 0x0011EA10
    }
    { uint32_t ea = (uint32_t)(0x8CD16Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00148A8F fild [0x008CD16C]
    c.eax = R32(c.eax);  // 00148A95 mov eax, [eax]
    c.edx = c.esp + 0x44u;  // 00148A97 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00148A9B push edx
    FstpF(c, c.esp + 0x14u);  // 00148A9C fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 00148AA0 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 00148AA4 push ecx
    Push(c, c.eax);  // 00148AA5 push eax
    CallAt(c, R32(0x922558u), 0x00148AAC);  // 00148AA6 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 00148AAC add esp, 0x0C
    W32(c.esp + 0x10u, c.ebp);  // 00148AAF mov [esp+0x10], ebp
loc_00148AB3:
    Push(c, 0xCu);  // 00148AB3 push 0x0C
    CallAt(c, R32(0x922928u), 0x00148ABB);  // 00148AB5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00148ABB add esp, 0x04
    if (c.eax != c.ebp) {  // 00148AC0 jz 0x00148AD4
        W32(c.eax, 0x7F5BA0u);  // 00148AC2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1301D0u);  // 00148AC8 mov dword ptr [eax+0x04], 0x1301D0
        W32(c.eax + 0x8u, c.esi);  // 00148ACF mov [eax+0x08], esi
        goto loc_00148AD6;  // 00148AD2 jmp 0x00148AD6
    }
    c.eax = 0u;  // 00148AD4 xor eax, eax
loc_00148AD6:
    Push(c, c.ebp);  // 00148AD6 push ebp
    Push(c, c.eax);  // 00148AD7 push eax
    Push(c, c.esi);  // 00148AD8 push esi
    Push(c, c.ebp);  // 00148AD9 push ebp
    Push(c, c.ebp);  // 00148ADA push ebp
    Push(c, c.ebp);  // 00148ADB push ebp
    CallAt(c, R32(0x92216Cu), 0x00148AE2);  // 00148ADC call [0x0092216C]
    W32(c.esp + 0x28u, R32(c.esp + 0x28u) + 1u);  // 00148AE2 inc [esp+0x28]
    CallAt(c, R32(0x9223C4u), 0x00148AEC);  // 00148AE6 call [0x009223C4]
    Push(c, c.esi);  // 00148AEC push esi
    c.ebx = c.eax;  // 00148AED mov ebx, eax
    CallAt(c, 0x0011DB20, 0x00148AF4);  // 00148AEF call 0x0011DB20
    c.edi = c.eax;  // 00148AF4 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 00148AF6 add esp, 0x1C
    if (c.edi == c.ebp) {  // 00148AFB jnz 0x00148B02
        c.edi = 0x922E94u;  // 00148AFD mov edi, 0x922E94
    }
    Push(c, 0x5903940u);  // 00148B02 push 0x5903940
    c.ecx = c.edi;  // 00148B07 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00148B0E);  // 00148B09 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00148B10 jnz 0x00148B24
        c.eax = R32(0x922EC0u);  // 00148B12 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00148B17 push eax
        Push(c, 0x5903940u);  // 00148B18 push 0x5903940
        c.ecx = c.edi;  // 00148B1D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00148B24);  // 00148B1F call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 00148B24 mov [eax], ebx
loc_00148B26:
    ua = R32(c.esp + 0x14u); ub = 0x1u;
    Push(c, c.esi);  // 00148B2B push esi
    if (ua == ub) {  // 00148B2C jnz 0x00148BDF
        CallAt(c, 0x0011DB20, 0x00148B37);  // 00148B32 call 0x0011DB20
        c.edi = c.eax;  // 00148B37 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00148B39 add esp, 0x04
        if (c.edi == c.ebp) {  // 00148B3E jnz 0x00148B45
            c.edi = 0x922E94u;  // 00148B40 mov edi, 0x922E94
        }
        Push(c, 0x38B194u);  // 00148B45 push 0x38B194
        c.ecx = c.edi;  // 00148B4A mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00148B51);  // 00148B4C call 0x0011DB70
        if (c.eax == c.ebp) {  // 00148B53 jnz 0x00148B62
            Push(c, c.ebp);  // 00148B55 push ebp
            Push(c, 0x38B194u);  // 00148B56 push 0x38B194
            c.ecx = c.edi;  // 00148B5B mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00148B62);  // 00148B5D call 0x0011EA10
        }
        c.ebp = R32(c.eax);  // 00148B62 mov ebp, [eax]
        Push(c, c.esi);  // 00148B64 push esi
        CallAt(c, 0x0011DB20, 0x00148B6A);  // 00148B65 call 0x0011DB20
        c.edi = c.eax;  // 00148B6A mov edi, eax
        c.esp = c.esp + 0x4u;  // 00148B6C add esp, 0x04
        if (c.edi == 0) {  // 00148B71 jnz 0x00148B78
            c.edi = 0x922E94u;  // 00148B73 mov edi, 0x922E94
        }
        Push(c, 0xE0B632E1u);  // 00148B78 push 0xE0B632E1
        c.ecx = c.edi;  // 00148B7D mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00148B84);  // 00148B7F call 0x0011DB70
        if (c.eax == 0) {  // 00148B86 jnz 0x00148B95
            Push(c, c.eax);  // 00148B88 push eax
            Push(c, 0xE0B632E1u);  // 00148B89 push 0xE0B632E1
            c.ecx = c.edi;  // 00148B8E mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00148B95);  // 00148B90 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00148B95 mov eax, [eax]
        Push(c, 0x1u);  // 00148B97 push 0x01
        Push(c, 0x3F800000u);  // 00148B99 push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 00148B9E push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 00148BA3 push 0x3F800000
        Push(c, c.ebp);  // 00148BA8 push ebp
        Push(c, c.eax);  // 00148BA9 push eax
        Push(c, 0x54E3B2B6u);  // 00148BAA push 0x54E3B2B6
        Push(c, c.esi);  // 00148BAF push esi
        CallAt(c, R32(0x9225E4u), 0x00148BB6);  // 00148BB0 call [0x009225E4]
        c.esp = c.esp + 0x20u;  // 00148BB6 add esp, 0x20
        c.eax = 0x54E3B2B6u;  // 00148BB9 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 00148BBE push eax
        Push(c, c.ecx);  // 00148BBF push ecx
        c.eax = c.esp;  // 00148BC0 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00148BC2 mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 00148BC6 mov [eax], esi
        CallAt(c, 0x0011E570, 0x00148BCD);  // 00148BC8 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00148BCD add esp, 0x08
        W32(c.esp + 0x14u, 0x0u);  // 00148BD0 mov dword ptr [esp+0x14], 0x00
        c.ebp = 0u;  // 00148BD8 xor ebp, ebp
        goto loc_00148820;  // 00148BDA jmp 0x00148820
    }
    CallAt(c, 0x0011DB20, 0x00148BE4);  // 00148BDF call 0x0011DB20
    c.edi = c.eax;  // 00148BE4 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00148BE6 add esp, 0x04
    if (c.edi == c.ebp) {  // 00148BEB jnz 0x00148BF2
        c.edi = 0x922E94u;  // 00148BED mov edi, 0x922E94
    }
    Push(c, 0x38B194u);  // 00148BF2 push 0x38B194
    c.ecx = c.edi;  // 00148BF7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00148BFE);  // 00148BF9 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00148C00 jnz 0x00148C0F
        Push(c, c.ebp);  // 00148C02 push ebp
        Push(c, 0x38B194u);  // 00148C03 push 0x38B194
        c.ecx = c.edi;  // 00148C08 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00148C0F);  // 00148C0A call 0x0011EA10
    }
    c.ebp = R32(c.eax);  // 00148C0F mov ebp, [eax]
    Push(c, c.esi);  // 00148C11 push esi
    CallAt(c, 0x0011DB20, 0x00148C17);  // 00148C12 call 0x0011DB20
    c.edi = c.eax;  // 00148C17 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00148C19 add esp, 0x04
    if (c.edi == 0) {  // 00148C1E jnz 0x00148C25
        c.edi = 0x922E94u;  // 00148C20 mov edi, 0x922E94
    }
    Push(c, 0xE0B632E2u);  // 00148C25 push 0xE0B632E2
    c.ecx = c.edi;  // 00148C2A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00148C31);  // 00148C2C call 0x0011DB70
    if (c.eax == 0) {  // 00148C33 jnz 0x00148C42
        Push(c, c.eax);  // 00148C35 push eax
        Push(c, 0xE0B632E2u);  // 00148C36 push 0xE0B632E2
        c.ecx = c.edi;  // 00148C3B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00148C42);  // 00148C3D call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00148C42 mov eax, [eax]
    Push(c, 0x1u);  // 00148C44 push 0x01
    Push(c, 0x3F800000u);  // 00148C46 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 00148C4B push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 00148C50 push 0x3F800000
    Push(c, c.ebp);  // 00148C55 push ebp
    Push(c, c.eax);  // 00148C56 push eax
    Push(c, 0x54E3B2B6u);  // 00148C57 push 0x54E3B2B6
    Push(c, c.esi);  // 00148C5C push esi
    CallAt(c, R32(0x9225E4u), 0x00148C63);  // 00148C5D call [0x009225E4]
    c.esp = c.esp + 0x20u;  // 00148C63 add esp, 0x20
    c.eax = 0x54E3B2B6u;  // 00148C66 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00148C6B push eax
    Push(c, c.ecx);  // 00148C6C push ecx
    c.eax = c.esp;  // 00148C6D mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00148C6F mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00148C73 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00148C7A);  // 00148C75 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00148C7A add esp, 0x08
    W32(c.esp + 0x14u, 0x1u);  // 00148C7D mov dword ptr [esp+0x14], 0x01
    c.ebp = 0u;  // 00148C85 xor ebp, ebp
    goto loc_00148820;  // 00148C87 jmp 0x00148820
}

// BroScr_PathPosDebugStub (0014A910): (self): a debug loop over the path positions with its drawing stripped
void BroScr_PathPosDebugStub(X86Context& c) {
    Push(c, c.esi);  // 0014A910 push esi
    c.esi = R32(c.esp + 0x8u);  // 0014A911 mov esi, [esp+0x08]
    Push(c, c.edi);  // 0014A915 push edi
    Push(c, 0x71017853u);  // 0014A916 push 0x71017853
    Push(c, c.esi);  // 0014A91B push esi
    CallAt(c, R32(0x922188u), 0x0014A922);  // 0014A91C call [0x00922188]
    c.eax = R32(0x922EE0u);  // 0014A922 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0014A927 add esp, 0x08
    if (c.eax != 0) {  // 0014A92C jz 0x0014A933
        c.eax = c.eax + 0x4u;  // 0014A92E add eax, 0x04
        goto loc_0014A935;  // 0014A931 jmp 0x0014A935
    }
    c.eax = 0u;  // 0014A933 xor eax, eax
loc_0014A935:
    c.eax = R32(c.eax);  // 0014A935 mov eax, [eax]
    Push(c, 0x71017853u);  // 0014A937 push 0x71017853
    Push(c, c.eax);  // 0014A93C push eax
    CallAt(c, R32(0x922188u), 0x0014A943);  // 0014A93D call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0014A943 add esp, 0x08
loc_0014A946:
    c.edi = 0u;  // 0014A946 xor edi, edi
loc_0014A948:
    Push(c, c.esi);  // 0014A948 push esi
    CallAt(c, 0x0011DB20, 0x0014A94E);  // 0014A949 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014A94E add esp, 0x04
    if (c.eax == 0) {  // 0014A953 jnz 0x0014A95A
        c.eax = 0x922E94u;  // 0014A955 mov eax, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 0014A95A push 0xAEAE4E0B
    c.ecx = c.eax;  // 0014A95F mov ecx, eax
    CallAt(c, 0x0017C400, 0x0014A966);  // 0014A961 call 0x0017C400
    if (int32_t(c.edi) < int32_t(R32(c.eax + 0x8u))) {  // 0014A969 jnl 0x0014A9AA
        Push(c, c.esi);  // 0014A96B push esi
        CallAt(c, 0x0011DB20, 0x0014A971);  // 0014A96C call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0014A971 add esp, 0x04
        if (c.eax == 0) {  // 0014A976 jnz 0x0014A97D
            c.eax = 0x922E94u;  // 0014A978 mov eax, 0x922E94
        }
        Push(c, 0xAEAE4E0Bu);  // 0014A97D push 0xAEAE4E0B
        c.ecx = c.eax;  // 0014A982 mov ecx, eax
        CallAt(c, 0x0017C400, 0x0014A989);  // 0014A984 call 0x0017C400
        Push(c, c.esi);  // 0014A989 push esi
        CallAt(c, 0x0011DB20, 0x0014A98F);  // 0014A98A call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0014A98F add esp, 0x04
        if (c.eax == 0) {  // 0014A994 jnz 0x0014A99B
            c.eax = 0x922E94u;  // 0014A996 mov eax, 0x922E94
        }
        Push(c, 0xAEAE4E0Bu);  // 0014A99B push 0xAEAE4E0B
        c.ecx = c.eax;  // 0014A9A0 mov ecx, eax
        CallAt(c, 0x0017C400, 0x0014A9A7);  // 0014A9A2 call 0x0017C400
        c.edi = c.edi + 1u;  // 0014A9A7 inc edi
        goto loc_0014A948;  // 0014A9A8 jmp 0x0014A948
    }
    Push(c, 0x3D4CCCCDu);  // 0014A9AA push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0014A9B4);  // 0014A9AF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0014A9B4 add esp, 0x04
    goto loc_0014A946;  // 0014A9B7 jmp 0x0014A946
}

// BroScr_CurrentPathPosDebugStub (0014A9C0): (self): a debug loop over the current path position with its drawing stripped
void BroScr_CurrentPathPosDebugStub(X86Context& c) {
    Push(c, c.esi);  // 0014A9C0 push esi
    Push(c, c.edi);  // 0014A9C1 push edi
    c.edi = R32(c.esp + 0xCu);  // 0014A9C2 mov edi, [esp+0x0C]
    Push(c, 0x71017853u);  // 0014A9C6 push 0x71017853
    Push(c, c.edi);  // 0014A9CB push edi
    CallAt(c, R32(0x922188u), 0x0014A9D2);  // 0014A9CC call [0x00922188]
    c.eax = R32(0x922EE0u);  // 0014A9D2 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0014A9D7 add esp, 0x08
    if (c.eax != 0) {  // 0014A9DC jz 0x0014A9E3
        c.eax = c.eax + 0x4u;  // 0014A9DE add eax, 0x04
        goto loc_0014A9E5;  // 0014A9E1 jmp 0x0014A9E5
    }
    c.eax = 0u;  // 0014A9E3 xor eax, eax
loc_0014A9E5:
    c.eax = R32(c.eax);  // 0014A9E5 mov eax, [eax]
    Push(c, 0x71017853u);  // 0014A9E7 push 0x71017853
    Push(c, c.eax);  // 0014A9EC push eax
    CallAt(c, R32(0x922188u), 0x0014A9F3);  // 0014A9ED call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0014A9F3 add esp, 0x08
loc_0014A9F6:
    Push(c, c.edi);  // 0014A9F6 push edi
    CallAt(c, 0x0011DB20, 0x0014A9FC);  // 0014A9F7 call 0x0011DB20
    c.esi = c.eax;  // 0014A9FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0014A9FE add esp, 0x04
    if (c.esi == 0) {  // 0014AA03 jnz 0x0014AA0A
        c.esi = 0x922E94u;  // 0014AA05 mov esi, 0x922E94
    }
    Push(c, 0x9AEC9C1Au);  // 0014AA0A push 0x9AEC9C1A
    c.ecx = c.esi;  // 0014AA0F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0014AA16);  // 0014AA11 call 0x0011DB70
    if (c.eax == 0) {  // 0014AA18 jnz 0x0014AA2C
        c.eax = R32(0x922EC0u);  // 0014AA1A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0014AA1F push eax
        Push(c, 0x9AEC9C1Au);  // 0014AA20 push 0x9AEC9C1A
        c.ecx = c.esi;  // 0014AA25 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0014AA2C);  // 0014AA27 call 0x0011EA10
    }
    if (int32_t(R32(c.eax)) < int32_t(0x0u)) goto loc_0014AA85;  // 0014AA2F jl 0x0014AA85
    Push(c, c.edi);  // 0014AA31 push edi
    CallAt(c, 0x0011DB20, 0x0014AA37);  // 0014AA32 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014AA37 add esp, 0x04
    if (c.eax == 0) {  // 0014AA3C jnz 0x0014AA43
        c.eax = 0x922E94u;  // 0014AA3E mov eax, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 0014AA43 push 0xAEAE4E0B
    c.ecx = c.eax;  // 0014AA48 mov ecx, eax
    CallAt(c, 0x0017C400, 0x0014AA4F);  // 0014AA4A call 0x0017C400
    Push(c, c.edi);  // 0014AA4F push edi
    CallAt(c, 0x0011DB20, 0x0014AA55);  // 0014AA50 call 0x0011DB20
    c.esi = c.eax;  // 0014AA55 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0014AA57 add esp, 0x04
    if (c.esi == 0) {  // 0014AA5C jnz 0x0014AA63
        c.esi = 0x922E94u;  // 0014AA5E mov esi, 0x922E94
    }
    Push(c, 0x9AEC9C1Au);  // 0014AA63 push 0x9AEC9C1A
    c.ecx = c.esi;  // 0014AA68 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0014AA6F);  // 0014AA6A call 0x0011DB70
    if (c.eax != 0) goto loc_0014AA85;  // 0014AA71 jnz 0x0014AA85
    c.eax = R32(0x922EC0u);  // 0014AA73 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 0014AA78 push eax
    Push(c, 0x9AEC9C1Au);  // 0014AA79 push 0x9AEC9C1A
    c.ecx = c.esi;  // 0014AA7E mov ecx, esi
    CallAt(c, 0x0011EA10, 0x0014AA85);  // 0014AA80 call 0x0011EA10
loc_0014AA85:
    Push(c, 0x3D4CCCCDu);  // 0014AA85 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0014AA8F);  // 0014AA8A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0014AA8F add esp, 0x04
    goto loc_0014A9F6;  // 0014AA92 jmp 0x0014A9F6
}

// BroScr_MortarLoopNearPlayer (00170FB0): (a mortar, the notify that ends it, the settings) one mortar that goes off over and over: a random wait, then, when the player is neither too near nor too far, its shell started (BroScr_PlayShellIncoming), and a longer random wait after it
void BroScr_MortarLoopNearPlayer(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00170FB0 push ebp
    c.ebp = c.esp;  // 00170FB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00170FB3 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0xB4u;  // 00170FB6 sub esp, 0xB4
    LoadSS(c, 0, R32(0x922EACu));  // 00170FBC movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.ebp + 0x14u);  // 00170FC4 mov ecx, [ebp+0x14]
    ua = c.ecx; ub = R32(0x922EB4u);
    Push(c, c.ebx);  // 00170FCD push ebx
    Push(c, c.esi);  // 00170FCE push esi
    Push(c, c.edi);  // 00170FCF push edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00170FD0 movss [esp+0x44], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00170FD6 movss [esp+0x2C], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00170FDC movss [esp+0x34], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00170FE2 movss [esp+0x30], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00170FE8 movss [esp+0x40], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00170FEE movss [esp+0x48], xmm0
    if (ua == ub) goto loc_0017101B;  // 00170FF4 jz 0x0017101B
    c.eax = R32(0x922EE0u);  // 00170FF6 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 00170FFD jz 0x00171004
        c.eax = c.eax + 0x4u;  // 00170FFF add eax, 0x04
        goto loc_00171006;  // 00171002 jmp 0x00171006
    }
    c.eax = 0u;  // 00171004 xor eax, eax
loc_00171006:
    c.eax = R32(c.eax);  // 00171006 mov eax, [eax]
    Push(c, c.ecx);  // 00171008 push ecx
    Push(c, c.eax);  // 00171009 push eax
    CallAt(c, R32(0x922188u), 0x00171010);  // 0017100A call [0x00922188]
    LoadSS(c, 0, R32(0x922EACu));  // 00171010 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x8u;  // 00171018 add esp, 0x08
loc_0017101B:
    c.eax = R32(c.ebp + 0xCu);  // 0017101B mov eax, [ebp+0x0C]
    W32(c.esp + 0x10u, c.eax);  // 0017101E mov [esp+0x10], eax
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00171022 movss xmm1, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0017102B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0017102F jp 0x0017103E
        LoadSS(c, 1, R32(0x83F11Cu));  // 00171031 movss xmm1, dword ptr [0x0083F11C]
        W32(c.ebp + 0xCu, c.xmm[1].u[0]);  // 00171039 movss [ebp+0x0C], xmm1
    }
    c.ecx = R32(c.ebp + 0x10u);  // 0017103E mov ecx, [ebp+0x10]
    W32(c.esp + 0x10u, c.ecx);  // 00171041 mov [esp+0x10], ecx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00171045 movss xmm1, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0017104E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00171052 jp 0x00171061
        LoadSS(c, 0, R32(0x7F7BF8u));  // 00171054 movss xmm0, dword ptr [0x007F7BF8]
        W32(c.ebp + 0x10u, c.xmm[0].u[0]);  // 0017105C movss [ebp+0x10], xmm0
    }
    c.esi = R32(0x922EE0u);  // 00171061 mov esi, [0x00922EE0]
    c.edx = c.ebp + 0x18u;  // 00171067 lea edx, [ebp+0x18]
    Push(c, c.edx);  // 0017106A push edx
    c.eax = c.esp + 0x14u;  // 0017106B lea eax, [esp+0x14]
    c.esi = c.esi + 0x208u;  // 0017106F add esi, 0x208
    Push(c, c.eax);  // 00171075 push eax
    c.ecx = c.esi;  // 00171076 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0017107D);  // 00171078 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0017107D mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00171080 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ecx;
    c.edi = R32(c.ebp + 0x18u);  // 00171086 mov edi, [ebp+0x18]
    if (ua == ub) {  // 00171089 jnz 0x001710AC
        c.ecx = R32(0x922EC0u);  // 0017108B mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x20u;  // 00171091 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00171095 push edx
        c.eax = c.esp + 0x54u;  // 00171096 lea eax, [esp+0x54]
        W32(c.esp + 0x28u, c.ecx);  // 0017109A mov [esp+0x28], ecx
        Push(c, c.eax);  // 0017109E push eax
        c.ecx = c.esi;  // 0017109F mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 001710A1 mov [esp+0x28], edi
        CallAt(c, 0x004608A0, 0x001710AA);  // 001710A5 call 0x004608A0
        c.eax = R32(c.eax);  // 001710AA mov eax, [eax]
    }
    c.esi = R32(0x922EE0u);  // 001710AC mov esi, [0x00922EE0]
    c.ebx = R32(c.eax + 0xCu);  // 001710B2 mov ebx, [eax+0x0C]
    c.ecx = c.ebp + 0x18u;  // 001710B5 lea ecx, [ebp+0x18]
    Push(c, c.ecx);  // 001710B8 push ecx
    c.edx = c.esp + 0x14u;  // 001710B9 lea edx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 001710BD add esi, 0x2E8
    Push(c, c.edx);  // 001710C3 push edx
    c.ecx = c.esi;  // 001710C4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x001710CB);  // 001710C6 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 001710CB mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 001710CE mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 001710D4 jnz 0x001710F6
        c.eax = R32(0x922EC0u);  // 001710D6 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x20u;  // 001710DB lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 001710DF push ecx
        c.edx = c.esp + 0x5Cu;  // 001710E0 lea edx, [esp+0x5C]
        Push(c, c.edx);  // 001710E4 push edx
        c.ecx = c.esi;  // 001710E5 mov ecx, esi
        W32(c.esp + 0x28u, c.edi);  // 001710E7 mov [esp+0x28], edi
        W32(c.esp + 0x2Cu, c.eax);  // 001710EB mov [esp+0x2C], eax
        CallAt(c, 0x004608A0, 0x001710F4);  // 001710EF call 0x004608A0
        c.eax = R32(c.eax);  // 001710F4 mov eax, [eax]
    }
    c.eax = R32(c.eax + 0xCu);  // 001710F6 mov eax, [eax+0x0C]
    c.esp = c.esp - 0x8u;  // 001710F9 sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 001710FC cvtsi2ss xmm0, ebx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00171100 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00171106 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0017110A movss [esp], xmm0
    CallAt(c, R32(0x922238u), 0x00171115);  // 0017110F call [0x00922238]
    CallAt(c, 0x001F0BF4, 0x0017111A);  // 00171115 call 0x001F0BF4
    c.esp = c.esp + 0x4u;  // 0017111A add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0017111D cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00171121 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0017112B);  // 00171126 call 0x0011E4F0
    c.eax = R32(c.ebp + 0xCu);  // 0017112B mov eax, [ebp+0x0C]
    W32(c.esp + 0x14u, c.eax);  // 0017112E mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00171132 movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 00171138 mov [esp+0x18], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 0017113C mulss xmm0, [esp+0x18]
    c.eax = R32(c.ebp + 0x10u);  // 00171142 mov eax, [ebp+0x10]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00171145 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.eax);  // 0017114B mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0017114F movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 00171155 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00171159 mov eax, [esp+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 0017115D mulss xmm0, [esp+0x18]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00171163 movss [esp+0x50], xmm0
    W32(c.esp + 0x40u, c.eax);  // 00171169 mov [esp+0x40], eax
loc_0017116D:
    c.esi = R32(c.ebp + 0x8u);  // 0017116D mov esi, [ebp+0x08]
    c.esp = c.esp + 0x4u;  // 00171170 add esp, 0x04
    c.ecx = c.esp + 0xA8u;  // 00171173 lea ecx, [esp+0xA8]
    Push(c, c.esi);  // 0017117A push esi
    Push(c, c.ecx);  // 0017117B push ecx
    CallAt(c, R32(0x922B20u), 0x00171182);  // 0017117C call [0x00922B20]
    c.edx = R32(c.eax);  // 00171182 mov edx, [eax]
    W32(c.esp + 0x84u, c.edx);  // 00171184 mov [esp+0x84], edx
    c.ecx = R32(c.eax + 0x4u);  // 0017118B mov ecx, [eax+0x04]
    W32(c.esp + 0x88u, c.ecx);  // 0017118E mov [esp+0x88], ecx
    c.edx = R32(c.eax + 0x8u);  // 00171195 mov edx, [eax+0x08]
    c.eax = R32(0x922EE0u);  // 00171198 mov eax, [0x00922EE0]
    W32(c.esp + 0x8Cu, c.edx);  // 0017119D mov [esp+0x8C], edx
    c.ecx = R32(c.eax + 0x7F8u);  // 001711A4 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 001711AA push ecx
    c.edx = c.esp + 0xC0u;  // 001711AB lea edx, [esp+0xC0]
    Push(c, c.edx);  // 001711B2 push edx
    CallAt(c, R32(0x922B20u), 0x001711B9);  // 001711B3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001711B9 mov ecx, [eax]
    W32(c.esp + 0x80u, c.ecx);  // 001711BB mov [esp+0x80], ecx
    c.edx = R32(c.eax + 0x4u);  // 001711C2 mov edx, [eax+0x04]
    W32(c.esp + 0x84u, c.edx);  // 001711C5 mov [esp+0x84], edx
    c.eax = R32(c.eax + 0x8u);  // 001711CC mov eax, [eax+0x08]
    c.ecx = c.esp + 0x8Cu;  // 001711CF lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 001711D6 push ecx
    c.edx = c.esp + 0x84u;  // 001711D7 lea edx, [esp+0x84]
    Push(c, c.edx);  // 001711DE push edx
    W32(c.esp + 0x90u, c.eax);  // 001711DF mov [esp+0x90], eax
    CallAt(c, R32(0x92226Cu), 0x001711EC);  // 001711E6 call [0x0092226C]
    FstpF(c, c.esp + 0x50u);  // 001711EC fstp [esp+0x50]
    c.ecx = R32(c.esp + 0x50u);  // 001711F0 mov ecx, [esp+0x50]
    W32(c.esp + 0x34u, c.ecx);  // 001711F4 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 001711F8 movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x18u;  // 001711FE add esp, 0x18
    if (c.xmm[0].f[0] > F(c.esp + 0x3Cu)) {  // 00171206 jbe 0x0017120F
        c.eax = 0x1u;  // 00171208 mov eax, 0x01
        goto loc_00171211;  // 0017120D jmp 0x00171211
    }
    c.eax = 0u;  // 0017120F xor eax, eax
loc_00171211:
    c.xmm[1] = X86Xmm{};  // 00171211 xorps xmm1, xmm1
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00171214 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0017121B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00171373;  // 0017121F jnp 0x00171373
    c.eax = R32(c.esp + 0x4Cu);  // 00171225 mov eax, [esp+0x4C]
    W32(c.esp + 0x1Cu, c.eax);  // 00171229 mov [esp+0x1C], eax
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0017122D movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp + 0x20u, c.ecx);  // 00171233 mov [esp+0x20], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 0017123C jbe 0x00171245
        c.eax = 0x1u;  // 0017123E mov eax, 0x01
        goto loc_00171247;  // 00171243 jmp 0x00171247
    }
    c.eax = 0u;  // 00171245 xor eax, eax
loc_00171247:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00171247 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0017124E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00171373;  // 00171252 jnp 0x00171373
    Push(c, c.edi);  // 00171258 push edi
    Push(c, c.ecx);  // 00171259 push ecx
    c.eax = c.esp;  // 0017125A mov eax, esp
    W32(c.eax, c.esi);  // 0017125C mov [eax], esi
    CallAt(c, 0x0015C390, 0x00171263);  // 0017125E call 0x0015C390
    Push(c, c.esi);  // 00171263 push esi
    CallAt(c, R32(0x922214u), 0x0017126A);  // 00171264 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0017126A add esp, 0x0C
    if (c.eax != 0) {  // 0017126F jz 0x0017129D
        c.ecx = R32(c.esp + 0x48u);  // 00171271 mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0x40u);  // 00171275 mov edx, [esp+0x40]
        c.eax = R32(c.esp + 0x30u);  // 00171279 mov eax, [esp+0x30]
        Push(c, c.edi);  // 0017127D push edi
        Push(c, c.ecx);  // 0017127E push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0017127F mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 00171283 push edx
        c.edx = R32(c.esp + 0x38u);  // 00171284 mov edx, [esp+0x38]
        Push(c, c.eax);  // 00171288 push eax
        c.eax = R32(c.esp + 0x54u);  // 00171289 mov eax, [esp+0x54]
        Push(c, c.ecx);  // 0017128D push ecx
        Push(c, c.edx);  // 0017128E push edx
        Push(c, c.eax);  // 0017128F push eax
        Push(c, c.ecx);  // 00171290 push ecx
        c.eax = c.esp;  // 00171291 mov eax, esp
        W32(c.eax, c.esi);  // 00171293 mov [eax], esi
        CallAt(c, 0x0016FA40, 0x0017129A);  // 00171295 call 0x0016FA40
        c.esp = c.esp + 0x20u;  // 0017129A add esp, 0x20
    }
    c.esi = R32(0x922EE0u);  // 0017129D mov esi, [0x00922EE0]
    c.ecx = c.ebp + 0x18u;  // 001712A3 lea ecx, [ebp+0x18]
    Push(c, c.ecx);  // 001712A6 push ecx
    c.edx = c.esp + 0x2Cu;  // 001712A7 lea edx, [esp+0x2C]
    c.esi = c.esi + 0x208u;  // 001712AB add esi, 0x208
    Push(c, c.edx);  // 001712B1 push edx
    c.ecx = c.esi;  // 001712B2 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x001712B9);  // 001712B4 call 0x0045E6D0
    c.eax = R32(c.esp + 0x28u);  // 001712B9 mov eax, [esp+0x28]
    if (c.eax == R32(c.esi + 0x8u)) {  // 001712C0 jnz 0x001712E9
        c.eax = R32(0x922EC0u);  // 001712C2 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x68u;  // 001712C7 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 001712CB push ecx
        c.edx = c.esp + 0x9Cu;  // 001712CC lea edx, [esp+0x9C]
        Push(c, c.edx);  // 001712D3 push edx
        c.ecx = c.esi;  // 001712D4 mov ecx, esi
        W32(c.esp + 0x70u, c.edi);  // 001712D6 mov [esp+0x70], edi
        W32(c.esp + 0x74u, c.eax);  // 001712DA mov [esp+0x74], eax
        CallAt(c, 0x004608A0, 0x001712E3);  // 001712DE call 0x004608A0
        c.eax = R32(c.eax);  // 001712E3 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 001712E5 mov [esp+0x28], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 001712E9 mov ebx, [eax+0x0C]
    c.esi = R32(0x922EE0u);  // 001712EC mov esi, [0x00922EE0]
    c.eax = c.ebp + 0x18u;  // 001712F2 lea eax, [ebp+0x18]
    Push(c, c.eax);  // 001712F5 push eax
    c.ecx = c.esp + 0x1Cu;  // 001712F6 lea ecx, [esp+0x1C]
    c.esi = c.esi + 0x2E8u;  // 001712FA add esi, 0x2E8
    Push(c, c.ecx);  // 00171300 push ecx
    c.ecx = c.esi;  // 00171301 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00171308);  // 00171303 call 0x0045E6D0
    c.eax = R32(c.esp + 0x18u);  // 00171308 mov eax, [esp+0x18]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0017130F jnz 0x00171339
        c.edx = R32(0x922EC0u);  // 00171311 mov edx, [0x00922EC0]
        c.eax = c.esp + 0x60u;  // 00171317 lea eax, [esp+0x60]
        Push(c, c.eax);  // 0017131B push eax
        c.ecx = c.esp + 0xA4u;  // 0017131C lea ecx, [esp+0xA4]
        Push(c, c.ecx);  // 00171323 push ecx
        c.ecx = c.esi;  // 00171324 mov ecx, esi
        W32(c.esp + 0x68u, c.edi);  // 00171326 mov [esp+0x68], edi
        W32(c.esp + 0x6Cu, c.edx);  // 0017132A mov [esp+0x6C], edx
        CallAt(c, 0x004608A0, 0x00171333);  // 0017132E call 0x004608A0
        c.eax = R32(c.eax);  // 00171333 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 00171335 mov [esp+0x18], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 00171339 mov eax, [eax+0x0C]
    c.esp = c.esp - 0x8u;  // 0017133C sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 0017133F cvtsi2ss xmm0, ebx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00171343 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00171349 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0017134D movss [esp], xmm0
    CallAt(c, R32(0x922238u), 0x00171358);  // 00171352 call [0x00922238]
    CallAt(c, 0x001F0BF4, 0x0017135D);  // 00171358 call 0x001F0BF4
    c.esp = c.esp + 0x4u;  // 0017135D add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00171360 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00171364 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0017136E);  // 00171369 call 0x0011E4F0
    goto loc_0017116D;  // 0017136E jmp 0x0017116D
loc_00171373:
    c.esi = R32(0x922EE0u);  // 00171373 mov esi, [0x00922EE0]
    c.edx = c.ebp + 0x18u;  // 00171379 lea edx, [ebp+0x18]
    Push(c, c.edx);  // 0017137C push edx
    c.eax = c.esp + 0x18u;  // 0017137D lea eax, [esp+0x18]
    c.esi = c.esi + 0x208u;  // 00171381 add esi, 0x208
    Push(c, c.eax);  // 00171387 push eax
    c.ecx = c.esi;  // 00171388 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0017138F);  // 0017138A call 0x0045E6D0
    c.eax = R32(c.esp + 0x14u);  // 0017138F mov eax, [esp+0x14]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00171396 jnz 0x001713C0
        c.ecx = R32(0x922EC0u);  // 00171398 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x58u;  // 0017139E lea edx, [esp+0x58]
        Push(c, c.edx);  // 001713A2 push edx
        c.eax = c.esp + 0x94u;  // 001713A3 lea eax, [esp+0x94]
        W32(c.esp + 0x60u, c.ecx);  // 001713AA mov [esp+0x60], ecx
        Push(c, c.eax);  // 001713AE push eax
        c.ecx = c.esi;  // 001713AF mov ecx, esi
        W32(c.esp + 0x60u, c.edi);  // 001713B1 mov [esp+0x60], edi
        CallAt(c, 0x004608A0, 0x001713BA);  // 001713B5 call 0x004608A0
        c.eax = R32(c.eax);  // 001713BA mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 001713BC mov [esp+0x14], eax
    }
    c.esi = R32(0x922EE0u);  // 001713C0 mov esi, [0x00922EE0]
    c.ebx = R32(c.eax + 0xCu);  // 001713C6 mov ebx, [eax+0x0C]
    c.ecx = c.ebp + 0x18u;  // 001713C9 lea ecx, [ebp+0x18]
    Push(c, c.ecx);  // 001713CC push ecx
    c.edx = c.esp + 0x14u;  // 001713CD lea edx, [esp+0x14]
    c.esi = c.esi + 0x2E8u;  // 001713D1 add esi, 0x2E8
    Push(c, c.edx);  // 001713D7 push edx
    c.ecx = c.esi;  // 001713D8 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x001713DF);  // 001713DA call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 001713DF mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 001713E6 jnz 0x0017140F
        c.eax = R32(0x922EC0u);  // 001713E8 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x50u;  // 001713ED lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 001713F1 push ecx
        c.edx = c.esp + 0x8Cu;  // 001713F2 lea edx, [esp+0x8C]
        Push(c, c.edx);  // 001713F9 push edx
        c.ecx = c.esi;  // 001713FA mov ecx, esi
        W32(c.esp + 0x58u, c.edi);  // 001713FC mov [esp+0x58], edi
        W32(c.esp + 0x5Cu, c.eax);  // 00171400 mov [esp+0x5C], eax
        CallAt(c, 0x004608A0, 0x00171409);  // 00171404 call 0x004608A0
        c.eax = R32(c.eax);  // 00171409 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0017140B mov [esp+0x10], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 0017140F mov eax, [eax+0x0C]
    c.esp = c.esp - 0x8u;  // 00171412 sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 00171415 cvtsi2ss xmm0, ebx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00171419 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0017141F cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00171423 movss [esp], xmm0
    CallAt(c, R32(0x922238u), 0x0017142E);  // 00171428 call [0x00922238]
    CallAt(c, 0x001F0BF4, 0x00171433);  // 0017142E call 0x001F0BF4
    c.esp = c.esp + 0x4u;  // 00171433 add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00171436 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0017143A movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00171444);  // 0017143F call 0x0011E4F0
    goto loc_0017116D;  // 00171444 jmp 0x0017116D
}

// BroScr_RandomMortarsAroundEnt (00172A10): (an entity, the settings) mortars falling at random places round an entity: a script_origin, and in a loop a random place at its side or in front of it, traced down to the ground (Scr_TraceDown), taken only when it is inside its box (ScrNative_BoxTest_131180), the shell started there (BroScr_PlayShellIncoming), and a random wait
void BroScr_RandomMortarsAroundEnt(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00172A10 push 0xFFFFFFFF
    Push(c, 0x36EC3Eu);  // 00172A12 push 0x36EC3E
    c.eax = R32(c.fs_base);  // 00172A17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00172A1D push eax
    W32(c.fs_base, c.esp);  // 00172A1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x134u;  // 00172A25 sub esp, 0x134
    Push(c, c.ebx);  // 00172A2B push ebx
    Push(c, c.ebp);  // 00172A2C push ebp
    Push(c, c.esi);  // 00172A2D push esi
    Push(c, c.edi);  // 00172A2E push edi
    c.edi = R32(c.esp + 0x154u);  // 00172A2F mov edi, [esp+0x154]
    Push(c, 0x8FF01D8Du);  // 00172A36 push 0x8FF01D8D
    Push(c, c.edi);  // 00172A3B push edi
    CallAt(c, R32(0x922188u), 0x00172A42);  // 00172A3C call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00172A42 add esp, 0x08
    Push(c, 0x83AB88u);  // 00172A45 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00172A4A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00172A53);  // 00172A4E call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00172A53 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00172A56 push 0x00
    c.eax = c.esp + 0x2Cu;  // 00172A58 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00172A5C push eax
    c.ecx = c.esp + 0x1Cu;  // 00172A5D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00172A61 push ecx
    W32(c.esp + 0x158u, 0x0u);  // 00172A62 mov dword ptr [esp+0x158], 0x00
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00172A6D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00172A73 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00172A79 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9222F0u), 0x00172A85);  // 00172A7F call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00172A85 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00172A88 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00172A8C mov esi, eax
    W32(c.esp + 0x14Cu, 0xFFFFFFFFu);  // 00172A8E mov dword ptr [esp+0x14C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00172A9E);  // 00172A99 call 0x0011D640
    c.edx = R32(c.esp + 0x15Cu);  // 00172A9E mov edx, [esp+0x15C]
    c.ebx = R32(c.esp + 0x158u);  // 00172AA5 mov ebx, [esp+0x158]
    W32(c.esp + 0x14u, c.edx);  // 00172AAC mov [esp+0x14], edx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00172AB0 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB34u));  // 00172AB6 mulss xmm0, [0x0083EB34]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00172ABE movss [esp+0x14], xmm0
loc_00172AC4:
    c.ebp = R32(c.esp + 0x14u);  // 00172AC4 mov ebp, [esp+0x14]
    c.eax = R32(c.esp + 0x15Cu);  // 00172AC8 mov eax, [esp+0x15C]
    Push(c, c.ebp);  // 00172ACF push ebp
    Push(c, c.eax);  // 00172AD0 push eax
    Push(c, c.ecx);  // 00172AD1 push ecx
    c.eax = c.esp;  // 00172AD2 mov eax, esp
    c.ecx = c.esp + 0x33u;  // 00172AD4 lea ecx, [esp+0x33]
    W32(c.esp + 0x1Cu, c.esp);  // 00172AD8 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00172ADC push ecx
    W32(c.eax, c.edi);  // 00172ADD mov [eax], edi
    CallAt(c, 0x00131180, 0x00172AE4);  // 00172ADF call 0x00131180
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00172AE4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x10u;  // 00172AE6 add esp, 0x10
    if ((c.ecx & 0xFF) != 0) goto loc_00172E43;  // 00172AEB jnz 0x00172E43
    c.edx = c.esp + 0xFCu;  // 00172AF1 lea edx, [esp+0xFC]
    Push(c, c.edi);  // 00172AF8 push edi
    Push(c, c.edx);  // 00172AF9 push edx
    CallAt(c, R32(0x922BA0u), 0x00172B00);  // 00172AFA call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00172B00 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00172B02 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0xC8u, c.ecx);  // 00172B0A mov [esp+0xC8], ecx
    c.edx = R32(c.eax + 0x4u);  // 00172B11 mov edx, [eax+0x04]
    W32(c.esp + 0xCCu, c.edx);  // 00172B14 mov [esp+0xCC], edx
    c.eax = R32(c.eax + 0x8u);  // 00172B1B mov eax, [eax+0x08]
    c.ecx = c.esp + 0xC8u;  // 00172B1E lea ecx, [esp+0xC8]
    Push(c, c.ecx);  // 00172B25 push ecx
    c.edx = c.esp + 0x58u;  // 00172B26 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00172B2A push edx
    W32(c.esp + 0xD8u, c.eax);  // 00172B2B mov [esp+0xD8], eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00172B32 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00172B38 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00172B3E movss [esp+0x64], xmm0
    CallAt(c, R32(0x92228Cu), 0x00172B4A);  // 00172B44 call [0x0092228C]
    c.eax = R32(c.esp + 0x5Cu);  // 00172B4A mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 00172B4E mov ecx, [esp+0x60]
    c.edx = R32(c.esp + 0x64u);  // 00172B52 mov edx, [esp+0x64]
    Push(c, 0x64u);  // 00172B56 push 0x64
    W32(c.esp + 0x2Cu, c.eax);  // 00172B58 mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 00172B5C mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 00172B60 mov [esp+0x34], edx
    CallAt(c, R32(0x92222Cu), 0x00172B6A);  // 00172B64 call [0x0092222C]
    c.esp = c.esp + 0x14u;  // 00172B6A add esp, 0x14
    if (int32_t(c.eax) < int32_t(0x32u)) {  // 00172B70 jnl 0x00172C66
        c.eax = R32(c.esp + 0x15Cu);  // 00172B76 mov eax, [esp+0x15C]
        Push(c, c.eax);  // 00172B7D push eax
        CallAt(c, R32(0x922230u), 0x00172B84);  // 00172B7E call [0x00922230]
        LoadSS(c, 1, R32(c.esp + 0x24u));  // 00172B84 movss xmm1, dword ptr [esp+0x24]
        FstpF(c, c.esp + 0x14u);  // 00172B8A fstp [esp+0x14]
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 00172B8E movss xmm0, dword ptr [esp+0x14]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00172B94 mulss xmm1, xmm0
        W32(c.esp + 0xBCu, c.xmm[1].u[0]);  // 00172B98 movss [esp+0xBC], xmm1
        LoadSS(c, 1, R32(c.esp + 0x20u));  // 00172BA1 movss xmm1, dword ptr [esp+0x20]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00172BA7 mulss xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 00172BAB mulss xmm0, [esp+0x1C]
        c.ecx = c.esp + 0x118u;  // 00172BB1 lea ecx, [esp+0x118]
        Push(c, c.edi);  // 00172BB8 push edi
        Push(c, c.ecx);  // 00172BB9 push ecx
        W32(c.esp + 0xACu, c.xmm[1].u[0]);  // 00172BBA movss [esp+0xAC], xmm1
        W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 00172BC3 movss [esp+0xF0], xmm0
        CallAt(c, R32(0x922B20u), 0x00172BD2);  // 00172BCC call [0x00922B20]
        c.edx = R32(c.eax);  // 00172BD2 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 00172BD4 mov ecx, [eax+0x04]
        W32(c.esp + 0x94u, c.edx);  // 00172BD7 mov [esp+0x94], edx
        c.edx = R32(c.eax + 0x8u);  // 00172BDE mov edx, [eax+0x08]
        LoadSS(c, 2, R32(c.esp + 0x94u));  // 00172BE1 movss xmm2, dword ptr [esp+0x94]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0xF0u));  // 00172BEA addss xmm2, [esp+0xF0]
        W32(c.esp + 0x98u, c.ecx);  // 00172BF3 mov [esp+0x98], ecx
        LoadSS(c, 1, R32(c.esp + 0x98u));  // 00172BFA movss xmm1, dword ptr [esp+0x98]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0xACu));  // 00172C03 addss xmm1, [esp+0xAC]
        W32(c.esp + 0x9Cu, c.edx);  // 00172C0C mov [esp+0x9C], edx
        LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 00172C13 movss xmm0, dword ptr [esp+0x9C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xC4u));  // 00172C1C addss xmm0, [esp+0xC4]
        W32(c.esp + 0xA0u, c.xmm[2].u[0]);  // 00172C25 movss [esp+0xA0], xmm2
        c.eax = R32(c.esp + 0xA0u);  // 00172C2E mov eax, [esp+0xA0]
        W32(c.esp + 0xA4u, c.xmm[1].u[0]);  // 00172C35 movss [esp+0xA4], xmm1
        c.ecx = R32(c.esp + 0xA4u);  // 00172C3E mov ecx, [esp+0xA4]
        W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 00172C45 movss [esp+0xA8], xmm0
        c.edx = R32(c.esp + 0xA8u);  // 00172C4E mov edx, [esp+0xA8]
        W32(c.esp + 0x40u, c.eax);  // 00172C55 mov [esp+0x40], eax
        W32(c.esp + 0x44u, c.ecx);  // 00172C59 mov [esp+0x44], ecx
        W32(c.esp + 0x48u, c.edx);  // 00172C5D mov [esp+0x48], edx
        goto loc_00172D26;  // 00172C61 jmp 0x00172D26
    }
    Push(c, c.ebp);  // 00172C66 push ebp
    CallAt(c, R32(0x922230u), 0x00172C6D);  // 00172C67 call [0x00922230]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 00172C6D movss xmm1, dword ptr [esp+0x24]
    FstpF(c, c.esp + 0x14u);  // 00172C73 fstp [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00172C77 movss xmm0, dword ptr [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00172C7D mulss xmm1, xmm0
    W32(c.esp + 0xACu, c.xmm[1].u[0]);  // 00172C81 movss [esp+0xAC], xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00172C8A movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00172C90 mulss xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 00172C94 mulss xmm0, [esp+0x1C]
    c.eax = c.esp + 0x130u;  // 00172C9A lea eax, [esp+0x130]
    Push(c, c.edi);  // 00172CA1 push edi
    Push(c, c.eax);  // 00172CA2 push eax
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 00172CA3 movss [esp+0x8C], xmm1
    W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 00172CAC movss [esp+0xFC], xmm0
    CallAt(c, R32(0x922B20u), 0x00172CBB);  // 00172CB5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00172CBB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00172CBD mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00172CC0 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 00172CC3 mov [esp+0x64], ecx
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 00172CC7 movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0xFCu));  // 00172CCD addss xmm2, [esp+0xFC]
    W32(c.esp + 0x68u, c.edx);  // 00172CD6 mov [esp+0x68], edx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 00172CDA movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x8Cu));  // 00172CE0 addss xmm1, [esp+0x8C]
    W32(c.esp + 0x6Cu, c.eax);  // 00172CE9 mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 00172CED movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xB4u));  // 00172CF3 addss xmm0, [esp+0xB4]
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 00172CFC movss [esp+0x70], xmm2
    c.ecx = R32(c.esp + 0x70u);  // 00172D02 mov ecx, [esp+0x70]
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 00172D06 movss [esp+0x74], xmm1
    c.edx = R32(c.esp + 0x74u);  // 00172D0C mov edx, [esp+0x74]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00172D10 movss [esp+0x78], xmm0
    c.eax = R32(c.esp + 0x78u);  // 00172D16 mov eax, [esp+0x78]
    W32(c.esp + 0x40u, c.ecx);  // 00172D1A mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 00172D1E mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 00172D22 mov [esp+0x48], eax
loc_00172D26:
    c.esp = c.esp + 0xCu;  // 00172D26 add esp, 0x0C
    c.ecx = c.esp + 0x108u;  // 00172D29 lea ecx, [esp+0x108]
    Push(c, c.edi);  // 00172D30 push edi
    Push(c, c.ecx);  // 00172D31 push ecx
    CallAt(c, R32(0x922BA0u), 0x00172D38);  // 00172D32 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00172D38 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00172D3A mov ecx, [eax+0x04]
    W32(c.esp + 0x78u, c.edx);  // 00172D3D mov [esp+0x78], edx
    c.edx = R32(c.eax + 0x8u);  // 00172D41 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x78u));  // 00172D44 movss xmm2, dword ptr [esp+0x78]
    W32(c.esp + 0x7Cu, c.ecx);  // 00172D4A mov [esp+0x7C], ecx
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 00172D4E movss xmm0, dword ptr [esp+0x7C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB60u));  // 00172D54 addss xmm0, [0x0083EB60]
    c.eax = c.esp + 0xE0u;  // 00172D5C lea eax, [esp+0xE0]
    Push(c, c.eax);  // 00172D63 push eax
    c.ecx = c.esp + 0x4Cu;  // 00172D64 lea ecx, [esp+0x4C]
    W32(c.esp + 0x84u, c.edx);  // 00172D68 mov [esp+0x84], edx
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 00172D6F movss xmm1, dword ptr [esp+0x84]
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 00172D78 movss [esp+0xE8], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00172D81 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 00172D89 push ecx
    W32(c.esp + 0xE8u, c.xmm[2].u[0]);  // 00172D8A movss [esp+0xE8], xmm2
    W32(c.esp + 0xF0u, c.xmm[1].u[0]);  // 00172D93 movss [esp+0xF0], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00172D9C movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00172DA2 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00172DA8 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922290u), 0x00172DB4);  // 00172DAE call [0x00922290]
    { uint32_t ea = (uint32_t)(c.esp + 0x170u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00172DB4 fild [esp+0x170]
    c.edx = R32(c.esp + 0x50u);  // 00172DBB mov edx, [esp+0x50]
    c.eax = R32(c.esp + 0x54u);  // 00172DBF mov eax, [esp+0x54]
    c.ecx = R32(c.esp + 0x58u);  // 00172DC3 mov ecx, [esp+0x58]
    FstpF(c, c.esp + 0x20u);  // 00172DC7 fstp [esp+0x20]
    W32(c.esp + 0x28u, c.edx);  // 00172DCB mov [esp+0x28], edx
    c.edx = R32(c.esp + 0x20u);  // 00172DCF mov edx, [esp+0x20]
    Push(c, c.edx);  // 00172DD3 push edx
    W32(c.esp + 0x30u, c.eax);  // 00172DD4 mov [esp+0x30], eax
    W32(c.esp + 0x34u, c.ecx);  // 00172DD8 mov [esp+0x34], ecx
    CallAt(c, R32(0x922230u), 0x00172DE2);  // 00172DDC call [0x00922230]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 00172DE2 movss xmm1, dword ptr [esp+0x34]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 00172DE8 movss xmm2, dword ptr [esp+0x30]
    LoadSS(c, 3, R32(c.esp + 0x50u));  // 00172DEE movss xmm3, dword ptr [esp+0x50]
    FstpF(c, c.esp + 0x24u);  // 00172DF4 fstp [esp+0x24]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00172DF8 movss xmm0, dword ptr [esp+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00172DFE mulss xmm1, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00172E02 mulss xmm2, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 00172E06 mulss xmm0, [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 00172E0C addss xmm0, [esp+0x48]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 00172E12 addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00172E16 movss xmm1, dword ptr [esp+0x4C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00172E1C addss xmm1, xmm2
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00172E20 movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 00172E26 mov ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 00172E2A movss [esp+0x40], xmm1
    c.edx = R32(c.esp + 0x40u);  // 00172E30 mov edx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[3].u[0]);  // 00172E34 movss [esp+0x44], xmm3
    c.eax = R32(c.esp + 0x44u);  // 00172E3A mov eax, [esp+0x44]
    c.esp = c.esp + 0x14u;  // 00172E3E add esp, 0x14
    goto loc_00172E86;  // 00172E41 jmp 0x00172E86
loc_00172E43:
    c.eax = R32(0x922EE0u);  // 00172E43 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 00172E4A jz 0x00172E51
        c.eax = c.eax + 0x4u;  // 00172E4C add eax, 0x04
        goto loc_00172E53;  // 00172E4F jmp 0x00172E53
    }
    c.eax = 0u;  // 00172E51 xor eax, eax
loc_00172E53:
    c.eax = R32(c.eax);  // 00172E53 mov eax, [eax]
    Push(c, 0x42D71E20u);  // 00172E55 push 0x42D71E20
    Push(c, c.eax);  // 00172E5A push eax
    CallAt(c, R32(0x9221A4u), 0x00172E61);  // 00172E5B call [0x009221A4]
    c.eax = R32(0x922EE0u);  // 00172E61 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x7F8u);  // 00172E66 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 00172E6C push ecx
    c.edx = c.esp + 0x12Cu;  // 00172E6D lea edx, [esp+0x12C]
    Push(c, c.edx);  // 00172E74 push edx
    CallAt(c, R32(0x922B20u), 0x00172E7B);  // 00172E75 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00172E7B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00172E7D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00172E80 mov eax, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 00172E83 add esp, 0x10
loc_00172E86:
    c.esp = c.esp - 0xCu;  // 00172E86 sub esp, 0x0C
    c.ebp = c.esp;  // 00172E89 mov ebp, esp
    W32(c.ebp, c.ecx);  // 00172E8B mov [ebp], ecx
    W32(c.ebp + 0x4u, c.edx);  // 00172E8E mov [ebp+0x04], edx
    Push(c, c.esi);  // 00172E91 push esi
    W32(c.ebp + 0x8u, c.eax);  // 00172E92 mov [ebp+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00172E9B);  // 00172E95 call [0x00922B24]
    Push(c, 0x6730AE8u);  // 00172E9B push 0x6730AE8
    Push(c, c.esi);  // 00172EA0 push esi
    CallAt(c, R32(0x922188u), 0x00172EA7);  // 00172EA1 call [0x00922188]
    c.eax = c.esp + 0x150u;  // 00172EA7 lea eax, [esp+0x150]
    Push(c, c.esi);  // 00172EAE push esi
    Push(c, c.eax);  // 00172EAF push eax
    CallAt(c, R32(0x922B20u), 0x00172EB6);  // 00172EB0 call [0x00922B20]
    c.edx = R32(c.eax);  // 00172EB6 mov edx, [eax]
    c.esp = c.esp + 0x14u;  // 00172EB8 add esp, 0x14
    c.ecx = c.esp;  // 00172EBB mov ecx, esp
    W32(c.ecx, c.edx);  // 00172EBD mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00172EBF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00172EC2 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00172EC5 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00172EC8 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00172EC9 mov [ecx+0x08], eax
    c.eax = c.esp;  // 00172ECC mov eax, esp
    c.ecx = c.esp + 0xDCu;  // 00172ECE lea ecx, [esp+0xDC]
    Push(c, c.ecx);  // 00172ED5 push ecx
    W32(c.eax, c.esi);  // 00172ED6 mov [eax], esi
    CallAt(c, 0x00121420, 0x00172EDD);  // 00172ED8 call 0x00121420
    c.eax = R32(c.esp + 0xE0u);  // 00172EDD mov eax, [esp+0xE0]
    c.ecx = R32(c.esp + 0xE4u);  // 00172EE4 mov ecx, [esp+0xE4]
    c.esp = c.esp + 0x8u;  // 00172EEB add esp, 0x08
    c.edx = c.esp;  // 00172EEE mov edx, esp
    W32(c.edx, c.eax);  // 00172EF0 mov [edx], eax
    c.eax = R32(c.esp + 0xE0u);  // 00172EF2 mov eax, [esp+0xE0]
    W32(c.edx + 0x4u, c.ecx);  // 00172EF9 mov [edx+0x04], ecx
    Push(c, c.esi);  // 00172EFC push esi
    W32(c.edx + 0x8u, c.eax);  // 00172EFD mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00172F06);  // 00172F00 call [0x00922B24]
    LoadSS(c, 0, R32(0x922EACu));  // 00172F06 movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x10u;  // 00172F0E add esp, 0x10
    Push(c, c.ebx);  // 00172F11 push ebx
    Push(c, c.ecx);  // 00172F12 push ecx
    c.eax = c.esp;  // 00172F13 mov eax, esp
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 00172F15 movss [esp+0xAC], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 00172F1E movss [esp+0xB8], xmm0
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 00172F27 movss [esp+0xB4], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00172F30 movss [esp+0x84], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 00172F39 movss [esp+0xBC], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 00172F42 movss [esp+0x8C], xmm0
    W32(c.eax, c.esi);  // 00172F4B mov [eax], esi
    CallAt(c, 0x0015C390, 0x00172F52);  // 00172F4D call 0x0015C390
    Push(c, c.esi);  // 00172F52 push esi
    CallAt(c, R32(0x922214u), 0x00172F59);  // 00172F53 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00172F59 add esp, 0x0C
    if (c.eax != 0) {  // 00172F5E jz 0x00172F9E
        c.ecx = R32(c.esp + 0xA4u);  // 00172F60 mov ecx, [esp+0xA4]
        c.edx = R32(c.esp + 0xB0u);  // 00172F67 mov edx, [esp+0xB0]
        c.eax = R32(c.esp + 0xACu);  // 00172F6E mov eax, [esp+0xAC]
        Push(c, c.ebx);  // 00172F75 push ebx
        Push(c, c.ecx);  // 00172F76 push ecx
        c.ecx = R32(c.esp + 0x84u);  // 00172F77 mov ecx, [esp+0x84]
        Push(c, c.edx);  // 00172F7E push edx
        c.edx = R32(c.esp + 0xC0u);  // 00172F7F mov edx, [esp+0xC0]
        Push(c, c.eax);  // 00172F86 push eax
        c.eax = R32(c.esp + 0x94u);  // 00172F87 mov eax, [esp+0x94]
        Push(c, c.ecx);  // 00172F8E push ecx
        Push(c, c.edx);  // 00172F8F push edx
        Push(c, c.eax);  // 00172F90 push eax
        Push(c, c.ecx);  // 00172F91 push ecx
        c.eax = c.esp;  // 00172F92 mov eax, esp
        W32(c.eax, c.esi);  // 00172F94 mov [eax], esi
        CallAt(c, 0x0016FA40, 0x00172F9B);  // 00172F96 call 0x0016FA40
        c.esp = c.esp + 0x20u;  // 00172F9B add esp, 0x20
    }
    c.ecx = R32(0x922EE0u);  // 00172F9E mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x808u);  // 00172FA4 mov edx, [ecx+0x808]
    LoadSS(c, 0, R32(0x922EACu));  // 00172FAA movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x10u, c.edx);  // 00172FB2 mov [esp+0x10], edx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00172FB6 movss xmm1, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00172FBF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0017301B;  // 00172FC3 jnp 0x0017301B
    c.eax = R32(c.ecx + 0x780u);  // 00172FC5 mov eax, [ecx+0x780]
    W32(c.esp + 0x10u, c.eax);  // 00172FCB mov [esp+0x10], eax
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00172FCF movss xmm1, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00172FD8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0017301B;  // 00172FDC jnp 0x0017301B
    c.ecx = R32(c.ecx + 0x780u);  // 00172FDE mov ecx, [ecx+0x780]
    c.edx = c.ecx;  // 00172FE4 mov edx, ecx
    Push(c, c.edx);  // 00172FE6 push edx
    W32(c.esp + 0xC0u, c.ecx);  // 00172FE7 mov [esp+0xC0], ecx
    CallAt(c, R32(0x922230u), 0x00172FF4);  // 00172FEE call [0x00922230]
    c.eax = R32(0x922EE0u);  // 00172FF4 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x808u);  // 00172FF9 mov ecx, [eax+0x808]
    W32(c.esp + 0x14u, c.ecx);  // 00172FFF mov [esp+0x14], ecx
loc_00173003:
    x87_push(c, double(F(c.esp + 0x14u)));  // 00173003 fld [esp+0x14]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00173007 fadd st0, st1
    FstpF(c, c.esp);  // 00173009 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0017300C fstp st0
    CallAt(c, 0x0011E4F0, 0x00173013);  // 0017300E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00173013 add esp, 0x04
    goto loc_00172AC4;  // 00173016 jmp 0x00172AC4
loc_0017301B:
    c.edx = R32(c.esp + 0x168u);  // 0017301B mov edx, [esp+0x168]
    Push(c, c.edx);  // 00173022 push edx
    CallAt(c, R32(0x922230u), 0x00173029);  // 00173023 call [0x00922230]
    c.eax = R32(c.esp + 0x168u);  // 00173029 mov eax, [esp+0x168]
    W32(c.esp + 0x14u, c.eax);  // 00173030 mov [esp+0x14], eax
    goto loc_00173003;  // 00173034 jmp 0x00173003
}

// Bro_cover_crouch__cover_crouch (001D6A10): the crouch cover script: waits for a shot at the enemy, aims and shoots over the cover, or stays down, reloads, throws a grenade and shifts when suppressed
void Bro_cover_crouch__cover_crouch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001D6A10 push 0xFFFFFFFF
    Push(c, 0x371A43u);  // 001D6A12 push 0x371A43
    c.eax = R32(c.fs_base);  // 001D6A17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D6A1D push eax
    W32(c.fs_base, c.esp);  // 001D6A1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 001D6A25 sub esp, 0x50
    Push(c, c.ebx);  // 001D6A28 push ebx
    Push(c, c.ebp);  // 001D6A29 push ebp
    Push(c, c.esi);  // 001D6A2A push esi
    c.eax = 0u;  // 001D6A2B xor eax, eax
    Push(c, c.edi);  // 001D6A2D push edi
    W32(c.esp + 0x18u, c.eax);  // 001D6A2E mov [esp+0x18], eax
    c.esi = R32(c.esp + 0x70u);  // 001D6A32 mov esi, [esp+0x70]
    Push(c, 0x7B4E7F7u);  // 001D6A36 push 0x7B4E7F7
    Push(c, c.esi);  // 001D6A3B push esi
    W32(c.esp + 0x70u, c.eax);  // 001D6A3C mov [esp+0x70], eax
    CallAt(c, R32(0x922188u), 0x001D6A46);  // 001D6A40 call [0x00922188]
    c.xmm[0] = X86Xmm{};  // 001D6A46 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 001D6A49 add esp, 0x04
    c.eax = c.esp;  // 001D6A4C mov eax, esp
    W32(c.eax, c.esi);  // 001D6A4E mov [eax], esi
    c.eax = c.esp + 0x58u;  // 001D6A50 lea eax, [esp+0x58]
    W32(c.esp + 0x44u, c.esp);  // 001D6A54 mov [esp+0x44], esp
    Push(c, c.eax);  // 001D6A58 push eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001D6A59 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 001D6A5F movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 001D6A65 movss [esp+0x58], xmm0
    CallAt(c, 0x0018E1B0, 0x001D6A70);  // 001D6A6B call 0x0018E1B0
    c.esp = c.esp + 0x8u;  // 001D6A70 add esp, 0x08
loc_001D6A73:
    Push(c, c.esi);  // 001D6A73 push esi
    CallAt(c, R32(0x92271Cu), 0x001D6A7A);  // 001D6A74 call [0x0092271C]
    c.esp = c.esp + 0x4u;  // 001D6A7A add esp, 0x04
    if (c.eax != 0) goto loc_001D6E88;  // 001D6A7F jnz 0x001D6E88
loc_001D6A85:
    Push(c, c.esi);  // 001D6A85 push esi
    CallAt(c, 0x0011DB20, 0x001D6A8B);  // 001D6A86 call 0x0011DB20
    c.edi = c.eax;  // 001D6A8B mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D6A8D add esp, 0x04
    if (c.edi == 0) {  // 001D6A92 jnz 0x001D6A99
        c.edi = 0x922E94u;  // 001D6A94 mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001D6A99 push 0xFEDDBEA
    c.ecx = c.edi;  // 001D6A9E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D6AA5);  // 001D6AA0 call 0x0011DB70
    if (c.eax == 0) {  // 001D6AA7 jnz 0x001D6ABB
        c.eax = R32(0x922EC0u);  // 001D6AA9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D6AAE push eax
        Push(c, 0xFEDDBEAu);  // 001D6AAF push 0xFEDDBEA
        c.ecx = c.edi;  // 001D6AB4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D6ABB);  // 001D6AB6 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001D6ABB mov eax, [eax]
    c.ecx = 0u;  // 001D6ABD xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001D6AC1 setnle cl
    c.eax = c.ecx;  // 001D6AC4 mov eax, ecx
    if (c.eax == 0) goto loc_001D6E88;  // 001D6AC8 jz 0x001D6E88
    Push(c, c.esi);  // 001D6ACE push esi
    CallAt(c, 0x0011DB20, 0x001D6AD4);  // 001D6ACF call 0x0011DB20
    c.edi = c.eax;  // 001D6AD4 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D6AD6 add esp, 0x04
    if (c.edi == 0) {  // 001D6ADB jnz 0x001D6AE2
        c.edi = 0x922E94u;  // 001D6ADD mov edi, 0x922E94
    }
    Push(c, 0xC786FA48u);  // 001D6AE2 push 0xC786FA48
    c.ecx = c.edi;  // 001D6AE7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D6AEE);  // 001D6AE9 call 0x0011DB70
    if (c.eax == 0) {  // 001D6AF0 jnz 0x001D6B04
        c.eax = R32(0x922EC0u);  // 001D6AF2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001D6AF7 push eax
        Push(c, 0xC786FA48u);  // 001D6AF8 push 0xC786FA48
        c.ecx = c.edi;  // 001D6AFD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D6B04);  // 001D6AFF call 0x0011EA10
    }
    if (R32(c.eax) != 0x0u) goto loc_001D6E88;  // 001D6B07 jnz 0x001D6E88
    Push(c, 0x83ADC0u);  // 001D6B0D push 0x83ADC0
    c.ecx = c.esp + 0x20u;  // 001D6B12 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x001D6B1B);  // 001D6B16 call 0x0011EB50
    Push(c, 0x0u);  // 001D6B1B push 0x00
    Push(c, 0x0u);  // 001D6B1D push 0x00
    c.edx = c.esp + 0x24u;  // 001D6B1F lea edx, [esp+0x24]
    Push(c, c.edx);  // 001D6B23 push edx
    Push(c, c.esi);  // 001D6B24 push esi
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 001D6B25 mov byte ptr [esp+0x78], 0x01
    CallAt(c, R32(0x922740u), 0x001D6B30);  // 001D6B2A call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D6B30 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 001D6B33 lea ecx, [esp+0x1C]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 001D6B37 mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x001D6B41);  // 001D6B3C call 0x0011D640
    Push(c, 0x826A5Cu);  // 001D6B41 push 0x826A5C
    c.ecx = c.esp + 0x28u;  // 001D6B46 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001D6B4F);  // 001D6B4A call 0x0011EB50
    Push(c, c.esi);  // 001D6B4F push esi
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 001D6B50 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011DB20, 0x001D6B5A);  // 001D6B55 call 0x0011DB20
    c.edi = c.eax;  // 001D6B5A mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D6B5C add esp, 0x04
    if (c.edi == 0) {  // 001D6B61 jnz 0x001D6B68
        c.edi = 0x922E94u;  // 001D6B63 mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D6B68 push 0xCCEE5C1
    c.ecx = c.edi;  // 001D6B6D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D6B74);  // 001D6B6F call 0x0011DB70
    if (c.eax == 0) {  // 001D6B76 jnz 0x001D6B8A
        c.eax = R32(0x922EB4u);  // 001D6B78 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D6B7D push eax
        Push(c, 0xCCEE5C1u);  // 001D6B7E push 0xCCEE5C1
        c.ecx = c.edi;  // 001D6B83 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D6B8A);  // 001D6B85 call 0x0011EA10
    }
    c.ecx = c.esp + 0x24u;  // 001D6B8A lea ecx, [esp+0x24]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 001D6B8E mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x001D6B98);  // 001D6B93 call 0x0011D640
    c.eax = c.esp + 0x28u;  // 001D6B98 lea eax, [esp+0x28]
    Push(c, c.eax);  // 001D6B9C push eax
    c.ecx = c.esp + 0x74u;  // 001D6B9D lea ecx, [esp+0x74]
    CallAt(c, 0x0011B2D0, 0x001D6BA6);  // 001D6BA1 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001D6BA6 push 0x83208C
    Push(c, c.eax);  // 001D6BAB push eax
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 001D6BAC mov byte ptr [esp+0x70], 0x03
    CallAt(c, 0x0011D7C0, 0x001D6BB6);  // 001D6BB1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001D6BB6 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 001D6BB9 lea ecx, [esp+0x28]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001D6BBD mov bl, al
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 001D6BBF mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x001D6BC9);  // 001D6BC4 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = R32(0x922EA4u);  // 001D6BCB mov ecx, [0x00922EA4]
    W32(0x92379Cu, c.ecx);  // 001D6BD1 mov [0x0092379C], ecx
    if (ua != 0) {  // 001D6BD7 jz 0x001D6C78
        LoadSS(c, 0, R32(0x83EB24u));  // 001D6BDD movss xmm0, dword ptr [0x0083EB24]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001D6BE5 movss [esp+0x2C], xmm0
        c.eax = R32(c.esp + 0x2Cu);  // 001D6BEB mov eax, [esp+0x2C]
        LoadSS(c, 0, R32(0x922EACu));  // 001D6BEF movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x30u, c.eax);  // 001D6BF7 mov [esp+0x30], eax
        LoadSS(c, 1, R32(c.esp + 0x30u));  // 001D6BFB movss xmm1, dword ptr [esp+0x30]
        c.edx = c.eax;  // 001D6C01 mov edx, eax
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001D6C06 lahf
        ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
        W32(0x9230ECu, c.edx);  // 001D6C0A mov [0x009230EC], edx
        if (!EvenParity(ua & ub)) {  // 001D6C10 jp 0x001D6C28
            LoadSS(c, 1, R32(0x83EBF8u));  // 001D6C12 movss xmm1, dword ptr [0x0083EBF8]
            W32(0x9230ECu, c.xmm[1].u[0]);  // 001D6C1A movss [0x009230EC], xmm1
            c.edx = R32(0x9230ECu);  // 001D6C22 mov edx, [0x009230EC]
        }
        W32(c.esp + 0x30u, c.ecx);  // 001D6C28 mov [esp+0x30], ecx
        LoadSS(c, 1, R32(c.esp + 0x30u));  // 001D6C2C movss xmm1, dword ptr [esp+0x30]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001D6C35 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D6D19;  // 001D6C39 jp 0x001D6D19
        LoadSS(c, 0, R32(0x83EBA8u));  // 001D6C3F movss xmm0, dword ptr [0x0083EBA8]
        W32(0x92379Cu, c.xmm[0].u[0]);  // 001D6C47 movss [0x0092379C], xmm0
        c.ecx = R32(0x92379Cu);  // 001D6C4F mov ecx, [0x0092379C]
        W32(c.esp + 0x30u, c.edx);  // 001D6C55 mov [esp+0x30], edx
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 001D6C59 movss xmm0, dword ptr [esp+0x30]
        W32(c.esp + 0x34u, c.ecx);  // 001D6C5F mov [esp+0x34], ecx
        if (!(c.xmm[0].f[0] > F(c.esp + 0x34u))) goto loc_001D6D00;  // 001D6C68 jbe 0x001D6D00
        c.eax = 0x1u;  // 001D6C6E mov eax, 0x01
        goto loc_001D6D02;  // 001D6C73 jmp 0x001D6D02
    }
    LoadSS(c, 0, R32(0x83EBF8u));  // 001D6C78 movss xmm0, dword ptr [0x0083EBF8]
    LoadSS(c, 1, R32(0x922EACu));  // 001D6C80 movss xmm1, dword ptr [0x00922EAC]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001D6C88 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 001D6C8E mov eax, [esp+0x38]
    W32(c.esp + 0x34u, c.eax);  // 001D6C92 mov [esp+0x34], eax
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 001D6C96 movss xmm2, dword ptr [esp+0x34]
    c.edx = c.eax;  // 001D6C9C mov edx, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 001D6CA1 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(0x9230ECu, c.edx);  // 001D6CA5 mov [0x009230EC], edx
    if (!EvenParity(ua & ub)) {  // 001D6CAB jp 0x001D6CBB
        W32(0x9230ECu, c.xmm[0].u[0]);  // 001D6CAD movss [0x009230EC], xmm0
        c.edx = R32(0x9230ECu);  // 001D6CB5 mov edx, [0x009230EC]
    }
    W32(c.esp + 0x34u, c.ecx);  // 001D6CBB mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 001D6CBF movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001D6CC8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D6D19;  // 001D6CCC jp 0x001D6D19
    LoadSS(c, 0, R32(0x83EBA8u));  // 001D6CCE movss xmm0, dword ptr [0x0083EBA8]
    W32(0x92379Cu, c.xmm[0].u[0]);  // 001D6CD6 movss [0x0092379C], xmm0
    c.ecx = R32(0x92379Cu);  // 001D6CDE mov ecx, [0x0092379C]
    W32(c.esp + 0x34u, c.edx);  // 001D6CE4 mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 001D6CE8 movss xmm0, dword ptr [esp+0x34]
    W32(c.esp + 0x30u, c.ecx);  // 001D6CEE mov [esp+0x30], ecx
    if (!(c.xmm[0].f[0] > F(c.esp + 0x30u))) goto loc_001D6D00;  // 001D6CF7 jbe 0x001D6D00
    c.eax = 0x1u;  // 001D6CF9 mov eax, 0x01
    goto loc_001D6D02;  // 001D6CFE jmp 0x001D6D02
loc_001D6D00:
    c.eax = 0u;  // 001D6D00 xor eax, eax
loc_001D6D02:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001D6D02 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001D6D0D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D6D19;  // 001D6D11 jnp 0x001D6D19
    W32(0x92379Cu, c.edx);  // 001D6D13 mov [0x0092379C], edx
loc_001D6D19:
    Push(c, c.ecx);  // 001D6D19 push ecx
    c.eax = c.esp;  // 001D6D1A mov eax, esp
    W32(c.eax, c.esi);  // 001D6D1C mov [eax], esi
    CallAt(c, 0x001C5C60, 0x001D6D23);  // 001D6D1E call 0x001C5C60
    c.edx = R32(0x92379Cu);  // 001D6D23 mov edx, [0x0092379C]
    c.eax = R32(0x9230ECu);  // 001D6D29 mov eax, [0x009230EC]
    c.esp = c.esp + 0x4u;  // 001D6D2E add esp, 0x04
    Push(c, c.edx);  // 001D6D31 push edx
    Push(c, c.eax);  // 001D6D32 push eax
    Push(c, c.ecx);  // 001D6D33 push ecx
    c.eax = c.esp;  // 001D6D34 mov eax, esp
    W32(c.eax, c.esi);  // 001D6D36 mov [eax], esi
    CallAt(c, 0x001C5F20, 0x001D6D3D);  // 001D6D38 call 0x001C5F20
    c.ecx = R32(0x8CD7DCu);  // 001D6D3D mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CE4D8u);  // 001D6D43 mov edx, [0x008CE4D8]
    c.esp = c.esp + 0xCu;  // 001D6D49 add esp, 0x0C
    Push(c, 0x0u);  // 001D6D4C push 0x00
    Push(c, 0x3F800000u);  // 001D6D4E push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 001D6D53 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001D6D58 push 0x3F800000
    Push(c, c.ecx);  // 001D6D5D push ecx
    Push(c, c.edx);  // 001D6D5E push edx
    Push(c, c.esi);  // 001D6D5F push esi
    CallAt(c, R32(0x9225C8u), 0x001D6D66);  // 001D6D60 call [0x009225C8]
    c.eax = R32(0x8CE4D8u);  // 001D6D66 mov eax, [0x008CE4D8]
    c.esp = c.esp + 0x18u;  // 001D6D6B add esp, 0x18
    c.ecx = c.esp;  // 001D6D6E mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 001D6D70 mov [esp+0x38], esp
    Push(c, 0x826A38u);  // 001D6D74 push 0x826A38
    c.edi = c.eax;  // 001D6D79 mov edi, eax
    c.ebp = c.eax;  // 001D6D7B mov ebp, eax
    c.ebx = c.eax;  // 001D6D7D mov ebx, eax
    CallAt(c, 0x0011EB50, 0x001D6D84);  // 001D6D7F call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 001D6D84 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ecx);  // 001D6D8C push ecx
    c.eax = c.esp;  // 001D6D8D mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001D6D8F movss [eax], xmm0
    W32(c.esp + 0x3Cu, c.esp);  // 001D6D93 mov [esp+0x3C], esp
    c.esp = c.esp - 0xCu;  // 001D6D97 sub esp, 0x0C
    c.eax = c.esp;  // 001D6D9A mov eax, esp
    W32(c.eax, c.edi);  // 001D6D9C mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 001D6D9E mov [eax+0x04], ebp
    Push(c, c.ecx);  // 001D6DA1 push ecx
    W32(c.eax + 0x8u, c.ebx);  // 001D6DA2 mov [eax+0x08], ebx
    c.eax = c.esp;  // 001D6DA5 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 001D6DA7 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 001D6DAB mov [eax], esi
    CallAt(c, 0x001C6EA0, 0x001D6DB2);  // 001D6DAD call 0x001C6EA0
    c.ecx = R32(0x922EBCu);  // 001D6DB2 mov ecx, [0x00922EBC]
    c.esp = c.esp + 0x18u;  // 001D6DB8 add esp, 0x18
    Push(c, c.ecx);  // 001D6DBB push ecx
    Push(c, c.ecx);  // 001D6DBC push ecx
    c.eax = c.esp;  // 001D6DBD mov eax, esp
    c.edx = c.esp + 0x4Cu;  // 001D6DBF lea edx, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.esp);  // 001D6DC3 mov [esp+0x3C], esp
    Push(c, c.edx);  // 001D6DC7 push edx
    W32(c.eax, c.esi);  // 001D6DC8 mov [eax], esi
    CallAt(c, 0x001C4360, 0x001D6DCF);  // 001D6DCA call 0x001C4360
    c.ecx = R32(c.eax);  // 001D6DCF mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 001D6DD1 add esp, 0x0C
    if (c.ecx != 0) {  // 001D6DD6 jz 0x001D6E76
        Push(c, 0x8269F0u);  // 001D6DDC push 0x8269F0
        c.ecx = c.esp + 0x40u;  // 001D6DE1 lea ecx, [esp+0x40]
        CallAt(c, 0x0011EB50, 0x001D6DEA);  // 001D6DE5 call 0x0011EB50
        Push(c, c.esi);  // 001D6DEA push esi
        W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 001D6DEB mov byte ptr [esp+0x6C], 0x04
        CallAt(c, 0x0011DB20, 0x001D6DF5);  // 001D6DF0 call 0x0011DB20
        c.edi = c.eax;  // 001D6DF5 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001D6DF7 add esp, 0x04
        if (c.edi == 0) {  // 001D6DFC jnz 0x001D6E03
            c.edi = 0x922E94u;  // 001D6DFE mov edi, 0x922E94
        }
        Push(c, 0x764918AEu);  // 001D6E03 push 0x764918AE
        c.ecx = c.edi;  // 001D6E08 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001D6E0F);  // 001D6E0A call 0x0011DB70
        if (c.eax == 0) {  // 001D6E11 jnz 0x001D6E25
            c.eax = R32(0x922EB4u);  // 001D6E13 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001D6E18 push eax
            Push(c, 0x764918AEu);  // 001D6E19 push 0x764918AE
            c.ecx = c.edi;  // 001D6E1E mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001D6E25);  // 001D6E20 call 0x0011EA10
        }
        c.ecx = c.esp + 0x3Cu;  // 001D6E25 lea ecx, [esp+0x3C]
        W8(c.esp + 0x68u, uint8_t(0x0u));  // 001D6E29 mov byte ptr [esp+0x68], 0x00
        CallAt(c, 0x0011D640, 0x001D6E33);  // 001D6E2E call 0x0011D640
        Push(c, c.ecx);  // 001D6E33 push ecx
        c.ecx = R32(0x922E84u);  // 001D6E34 mov ecx, [0x00922E84]
        W32(c.esp + 0x38u, c.esp);  // 001D6E3A mov [esp+0x38], esp
        c.eax = c.esp;  // 001D6E3E mov eax, esp
        Push(c, c.ecx);  // 001D6E40 push ecx
        W32(c.eax, c.ecx);  // 001D6E41 mov [eax], ecx
        c.ecx = c.esp;  // 001D6E43 mov ecx, esp
        W32(c.esp + 0x3Cu, c.esp);  // 001D6E45 mov [esp+0x3C], esp
        Push(c, 0x922E90u);  // 001D6E49 push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001D6E53);  // 001D6E4E call 0x0011D5E0
        Push(c, c.ecx);  // 001D6E53 push ecx
        c.eax = c.esp;  // 001D6E54 mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 001D6E56 mov [esp+0x40], esp
        Push(c, c.ecx);  // 001D6E5A push ecx
        W32(c.eax, 0x0u);  // 001D6E5B mov dword ptr [eax], 0x00
        c.eax = c.esp;  // 001D6E61 mov eax, esp
        c.edx = c.esp + 0x40u;  // 001D6E63 lea edx, [esp+0x40]
        W32(c.esp + 0x44u, c.esp);  // 001D6E67 mov [esp+0x44], esp
        Push(c, c.edx);  // 001D6E6B push edx
        W32(c.eax, c.esi);  // 001D6E6C mov [eax], esi
        CallAt(c, 0x001D4A40, 0x001D6E73);  // 001D6E6E call 0x001D4A40
        c.esp = c.esp + 0x14u;  // 001D6E73 add esp, 0x14
    }
    Push(c, c.esi);  // 001D6E76 push esi
    CallAt(c, R32(0x92271Cu), 0x001D6E7D);  // 001D6E77 call [0x0092271C]
    c.esp = c.esp + 0x4u;  // 001D6E7D add esp, 0x04
    if (c.eax == 0) goto loc_001D6A85;  // 001D6E82 jz 0x001D6A85
loc_001D6E88:
    c.eax = c.esp + 0x40u;  // 001D6E88 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001D6E8C push eax
    c.ecx = c.esp + 0x74u;  // 001D6E8D lea ecx, [esp+0x74]
    CallAt(c, 0x0011B2D0, 0x001D6E96);  // 001D6E91 call 0x0011B2D0
    c.ebp = R32(c.esp + 0x18u);  // 001D6E96 mov ebp, [esp+0x18]
    Push(c, 0x832084u);  // 001D6E9A push 0x832084
    c.ebp = c.ebp | 0x1u;  // 001D6E9F or ebp, 0x01
    Push(c, c.eax);  // 001D6EA2 push eax
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 001D6EA3 mov byte ptr [esp+0x70], 0x05
    W32(c.esp + 0x20u, c.ebp);  // 001D6EA8 mov [esp+0x20], ebp
    CallAt(c, 0x0011D7C0, 0x001D6EB1);  // 001D6EAC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001D6EB1 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001D6EE4;  // 001D6EB6 jnz 0x001D6EE4
    Push(c, c.esi);  // 001D6EB8 push esi
    CallAt(c, R32(0x92271Cu), 0x001D6EBF);  // 001D6EB9 call [0x0092271C]
    c.esp = c.esp + 0x4u;  // 001D6EBF add esp, 0x04
    if (c.eax != 0) goto loc_001D6EE4;  // 001D6EC4 jnz 0x001D6EE4
    Push(c, 0x3F800000u);  // 001D6EC6 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001D6ED1);  // 001D6ECB call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 001D6ED1 fld [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 001D6ED7 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001D6EDA fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001D6EDC fstp st0
    if (da > db) goto loc_001D6EE4;  // 001D6EDE jnbe 0x001D6EE4
    SetLow8(c.ebx, 0u);  // 001D6EE0 xor bl, bl
    goto loc_001D6EE6;  // 001D6EE2 jmp 0x001D6EE6
loc_001D6EE4:
    SetLow8(c.ebx, 0x1u);  // 001D6EE4 mov bl, 0x01
loc_001D6EE6:
    ua = uint32_t(R8(c.esp + 0x18u)); ub = 0x1u;
    W32(c.esp + 0x68u, 0x0u);  // 001D6EEB mov dword ptr [esp+0x68], 0x00
    if ((ua & ub) != 0) {  // 001D6EF3 jz 0x001D6F09
        c.eax = R32(c.esp + 0x18u);  // 001D6EF5 mov eax, [esp+0x18]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001D6EF9 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x40u;  // 001D6EFC lea ecx, [esp+0x40]
        W32(c.esp + 0x18u, c.eax);  // 001D6F00 mov [esp+0x18], eax
        CallAt(c, 0x0011D640, 0x001D6F09);  // 001D6F04 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_001D706E;  // 001D6F0B jz 0x001D706E
    Push(c, c.ecx);  // 001D6F11 push ecx
    c.ecx = c.esp;  // 001D6F12 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 001D6F14 mov [esp+0x38], esp
    Push(c, 0x8269D4u);  // 001D6F18 push 0x8269D4
    CallAt(c, 0x0011EB50, 0x001D6F22);  // 001D6F1D call 0x0011EB50
    Push(c, c.ecx);  // 001D6F22 push ecx
    c.eax = c.esp;  // 001D6F23 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001D6F25 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001D6F29 mov [eax], esi
    CallAt(c, 0x001C0F30, 0x001D6F30);  // 001D6F2B call 0x001C0F30
    Push(c, 0x0u);  // 001D6F30 push 0x00
    Push(c, 0x0u);  // 001D6F32 push 0x00
    c.ecx = c.esp + 0x64u;  // 001D6F34 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 001D6F38 push ecx
    Push(c, c.esi);  // 001D6F39 push esi
    CallAt(c, R32(0x9226F8u), 0x001D6F40);  // 001D6F3A call [0x009226F8]
    c.eax = R32(0x922EA8u);  // 001D6F40 mov eax, [0x00922EA8]
    c.ebp = R32(c.esp + 0x60u);  // 001D6F45 mov ebp, [esp+0x60]
    c.edi = R32(c.esp + 0x64u);  // 001D6F49 mov edi, [esp+0x64]
    c.ebx = R32(c.esp + 0x68u);  // 001D6F4D mov ebx, [esp+0x68]
    c.esp = c.esp + 0xCu;  // 001D6F51 add esp, 0x0C
    c.edx = c.esp;  // 001D6F54 mov edx, esp
    Push(c, c.eax);  // 001D6F56 push eax
    Push(c, c.ecx);  // 001D6F57 push ecx
    W32(c.edx, c.ebp);  // 001D6F58 mov [edx], ebp
    c.eax = c.esp;  // 001D6F5A mov eax, esp
    c.ecx = c.esp + 0x44u;  // 001D6F5C lea ecx, [esp+0x44]
    W32(c.edx + 0x4u, c.edi);  // 001D6F60 mov [edx+0x04], edi
    W32(c.esp + 0x48u, c.esp);  // 001D6F63 mov [esp+0x48], esp
    Push(c, c.ecx);  // 001D6F67 push ecx
    W32(c.edx + 0x8u, c.ebx);  // 001D6F68 mov [edx+0x08], ebx
    W32(c.eax, c.esi);  // 001D6F6B mov [eax], esi
    CallAt(c, 0x001C9FC0, 0x001D6F72);  // 001D6F6D call 0x001C9FC0
    c.edx = R32(0x922EA8u);  // 001D6F72 mov edx, [0x00922EA8]
    LoadSS(c, 0, R32(0x83ECA0u));  // 001D6F78 movss xmm0, dword ptr [0x0083ECA0]
    c.esp = c.esp + 0x18u;  // 001D6F80 add esp, 0x18
    Push(c, c.edx);  // 001D6F83 push edx
    Push(c, c.ecx);  // 001D6F84 push ecx
    c.eax = c.esp;  // 001D6F85 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001D6F87 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001D6F8B push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D6F8C movss [eax], xmm0
    c.eax = c.esp;  // 001D6F90 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001D6F92 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001D6F96 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001D6F9D);  // 001D6F98 call 0x001C99F0
    c.esp = c.esp + 0x8u;  // 001D6F9D add esp, 0x08
    c.eax = c.esp;  // 001D6FA0 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001D6FA2 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001D6FA6 mov [eax], esi
    CallAt(c, 0x001C98D0, 0x001D6FAD);  // 001D6FA8 call 0x001C98D0
    Push(c, c.esi);  // 001D6FAD push esi
    CallAt(c, R32(0x92271Cu), 0x001D6FB4);  // 001D6FAE call [0x0092271C]
    c.esp = c.esp + 0x8u;  // 001D6FB4 add esp, 0x08
    if (c.eax == 0) goto loc_001D7024;  // 001D6FB9 jz 0x001D7024
    goto loc_001D6FC0;  // 001D6FBB jmp 0x001D6FC0
loc_001D6FC0:
    Push(c, c.ecx);  // 001D6FC0 push ecx
    c.ecx = c.esp;  // 001D6FC1 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 001D6FC3 mov [esp+0x38], esp
    Push(c, 0x8269A8u);  // 001D6FC7 push 0x8269A8
    CallAt(c, 0x0011EB50, 0x001D6FD1);  // 001D6FCC call 0x0011EB50
    Push(c, c.ecx);  // 001D6FD1 push ecx
    c.eax = c.esp;  // 001D6FD2 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001D6FD4 mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 001D6FD8 mov [eax], esi
    CallAt(c, 0x001D5F70, 0x001D6FDF);  // 001D6FDA call 0x001D5F70
    c.esp = c.esp + 0x4u;  // 001D6FDF add esp, 0x04
    c.eax = c.esp;  // 001D6FE2 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001D6FE4 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001D6FE8 mov [eax], esi
    CallAt(c, 0x001C0C10, 0x001D6FEF);  // 001D6FEA call 0x001C0C10
    c.ecx = R32(0x922EA8u);  // 001D6FEF mov ecx, [0x00922EA8]
    c.esp = c.esp - 0x8u;  // 001D6FF5 sub esp, 0x08
    c.eax = c.esp;  // 001D6FF8 mov eax, esp
    W32(c.eax, c.ebp);  // 001D6FFA mov [eax], ebp
    Push(c, c.ecx);  // 001D6FFC push ecx
    W32(c.eax + 0x4u, c.edi);  // 001D6FFD mov [eax+0x04], edi
    Push(c, c.ecx);  // 001D7000 push ecx
    W32(c.eax + 0x8u, c.ebx);  // 001D7001 mov [eax+0x08], ebx
    c.eax = c.esp;  // 001D7004 mov eax, esp
    c.edx = c.esp + 0x44u;  // 001D7006 lea edx, [esp+0x44]
    W32(c.esp + 0x48u, c.esp);  // 001D700A mov [esp+0x48], esp
    Push(c, c.edx);  // 001D700E push edx
    W32(c.eax, c.esi);  // 001D700F mov [eax], esi
    CallAt(c, 0x001C9FC0, 0x001D7016);  // 001D7011 call 0x001C9FC0
    Push(c, c.esi);  // 001D7016 push esi
    CallAt(c, R32(0x92271Cu), 0x001D701D);  // 001D7017 call [0x0092271C]
    c.esp = c.esp + 0x1Cu;  // 001D701D add esp, 0x1C
    if (c.eax != 0) goto loc_001D6FC0;  // 001D7022 jnz 0x001D6FC0
loc_001D7024:
    Push(c, 0x83ADC0u);  // 001D7024 push 0x83ADC0
    c.ecx = c.esp + 0x24u;  // 001D7029 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x001D7032);  // 001D702D call 0x0011EB50
    Push(c, 0x0u);  // 001D7032 push 0x00
    Push(c, 0x0u);  // 001D7034 push 0x00
    c.eax = c.esp + 0x28u;  // 001D7036 lea eax, [esp+0x28]
    Push(c, c.eax);  // 001D703A push eax
    Push(c, c.esi);  // 001D703B push esi
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 001D703C mov byte ptr [esp+0x78], 0x06
    CallAt(c, R32(0x922740u), 0x001D7047);  // 001D7041 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001D7047 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 001D704A lea ecx, [esp+0x20]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 001D704E mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x001D7058);  // 001D7053 call 0x0011D640
    Push(c, c.ecx);  // 001D7058 push ecx
    c.eax = c.esp;  // 001D7059 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001D705B mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001D705F mov [eax], esi
    CallAt(c, 0x001C1230, 0x001D7066);  // 001D7061 call 0x001C1230
    c.esp = c.esp + 0x4u;  // 001D7066 add esp, 0x04
    goto loc_001D6A73;  // 001D7069 jmp 0x001D6A73
loc_001D706E:
    c.edx = R32(c.esp + 0x48u);  // 001D706E mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 001D7072 mov eax, [esp+0x4C]
    c.esp = c.esp - 0xCu;  // 001D7076 sub esp, 0x0C
    c.ecx = c.esp;  // 001D7079 mov ecx, esp
    W32(c.ecx, c.edx);  // 001D707B mov [ecx], edx
    c.edx = R32(c.esp + 0x5Cu);  // 001D707D mov edx, [esp+0x5C]
    W32(c.ecx + 0x4u, c.eax);  // 001D7081 mov [ecx+0x04], eax
    c.eax = R32(0x922EA8u);  // 001D7084 mov eax, [0x00922EA8]
    Push(c, c.eax);  // 001D7089 push eax
    Push(c, c.ecx);  // 001D708A push ecx
    W32(c.ecx + 0x8u, c.edx);  // 001D708B mov [ecx+0x08], edx
    c.eax = c.esp;  // 001D708E mov eax, esp
    c.ecx = c.esp + 0x44u;  // 001D7090 lea ecx, [esp+0x44]
    W32(c.esp + 0x48u, c.esp);  // 001D7094 mov [esp+0x48], esp
    Push(c, c.ecx);  // 001D7098 push ecx
    W32(c.eax, c.esi);  // 001D7099 mov [eax], esi
    CallAt(c, 0x001C9FC0, 0x001D70A0);  // 001D709B call 0x001C9FC0
    c.edx = R32(0x922EA8u);  // 001D70A0 mov edx, [0x00922EA8]
    LoadSS(c, 0, R32(0x83ECA0u));  // 001D70A6 movss xmm0, dword ptr [0x0083ECA0]
    c.esp = c.esp + 0x18u;  // 001D70AE add esp, 0x18
    Push(c, c.edx);  // 001D70B1 push edx
    Push(c, c.ecx);  // 001D70B2 push ecx
    c.eax = c.esp;  // 001D70B3 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001D70B5 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 001D70B9 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001D70BA movss [eax], xmm0
    c.eax = c.esp;  // 001D70BE mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001D70C0 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001D70C4 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x001D70CB);  // 001D70C6 call 0x001C99F0
    c.esp = c.esp + 0x8u;  // 001D70CB add esp, 0x08
    c.eax = c.esp;  // 001D70CE mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001D70D0 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001D70D4 mov [eax], esi
    CallAt(c, 0x001C98D0, 0x001D70DB);  // 001D70D6 call 0x001C98D0
    c.esp = c.esp + 0x4u;  // 001D70DB add esp, 0x04
    goto loc_001D6A73;  // 001D70DE jmp 0x001D6A73
}

// Bro_cover_stand__cover_stand (001DC0C0): the standing cover script: aims and waits for a shot at the enemy, shoots volleys (or at the enemy's node with an automatic), and when suppressed or empty throws a grenade, reloads or idles
void Bro_cover_stand__cover_stand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001DC0C0 push 0xFFFFFFFF
    Push(c, 0x371CE1u);  // 001DC0C2 push 0x371CE1
    c.eax = R32(c.fs_base);  // 001DC0C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001DC0CD push eax
    W32(c.fs_base, c.esp);  // 001DC0CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 001DC0D5 sub esp, 0x68
    Push(c, c.ebx);  // 001DC0D8 push ebx
    Push(c, c.ebp);  // 001DC0D9 push ebp
    Push(c, c.esi);  // 001DC0DA push esi
    c.eax = 0u;  // 001DC0DB xor eax, eax
    Push(c, c.edi);  // 001DC0DD push edi
    W32(c.esp + 0x14u, c.eax);  // 001DC0DE mov [esp+0x14], eax
    c.esi = R32(c.esp + 0x88u);  // 001DC0E2 mov esi, [esp+0x88]
    Push(c, 0x7B4E7F7u);  // 001DC0E9 push 0x7B4E7F7
    Push(c, c.esi);  // 001DC0EE push esi
    W32(c.esp + 0x88u, c.eax);  // 001DC0EF mov [esp+0x88], eax
    CallAt(c, R32(0x922188u), 0x001DC0FC);  // 001DC0F6 call [0x00922188]
    c.xmm[0] = X86Xmm{};  // 001DC0FC xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 001DC0FF add esp, 0x04
    c.eax = c.esp;  // 001DC102 mov eax, esp
    W32(c.eax, c.esi);  // 001DC104 mov [eax], esi
    c.eax = c.esp + 0x70u;  // 001DC106 lea eax, [esp+0x70]
    W32(c.esp + 0x4Cu, c.esp);  // 001DC10A mov [esp+0x4C], esp
    Push(c, c.eax);  // 001DC10E push eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 001DC10F movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 001DC115 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 001DC11B movss [esp+0x64], xmm0
    CallAt(c, 0x0018E1B0, 0x001DC126);  // 001DC121 call 0x0018E1B0
    c.esp = c.esp + 0x4u;  // 001DC126 add esp, 0x04
    c.eax = c.esp;  // 001DC129 mov eax, esp
    c.ecx = c.esp + 0x64u;  // 001DC12B lea ecx, [esp+0x64]
    W32(c.esp + 0x4Cu, c.esp);  // 001DC12F mov [esp+0x4C], esp
    Push(c, c.ecx);  // 001DC133 push ecx
    W32(c.eax, c.esi);  // 001DC134 mov [eax], esi
    CallAt(c, 0x00184390, 0x001DC13B);  // 001DC136 call 0x00184390
    LoadSS(c, 0, R32(0x83EBA8u));  // 001DC13B movss xmm0, dword ptr [0x0083EBA8]
    c.esp = c.esp + 0x8u;  // 001DC143 add esp, 0x08
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001DC146 movss [esp+0x1C], xmm0
    // 001DC14C lea esp, [esp] (filler)
loc_001DC150:
    c.edx = R32(0x922EA4u);  // 001DC150 mov edx, [0x00922EA4]
    c.eax = R32(c.esp + 0x1Cu);  // 001DC156 mov eax, [esp+0x1C]
    Push(c, c.edx);  // 001DC15A push edx
    Push(c, c.eax);  // 001DC15B push eax
    CallAt(c, 0x0018C430, 0x001DC161);  // 001DC15C call 0x0018C430
    c.esp = c.esp + 0x4u;  // 001DC161 add esp, 0x04
    c.eax = c.esp;  // 001DC164 mov eax, esp
    W32(c.eax, c.esi);  // 001DC166 mov [eax], esi
    CallAt(c, 0x001C5C60, 0x001DC16D);  // 001DC168 call 0x001C5C60
    c.ecx = R32(0x92379Cu);  // 001DC16D mov ecx, [0x0092379C]
    c.edx = R32(0x9230ECu);  // 001DC173 mov edx, [0x009230EC]
    c.esp = c.esp + 0x4u;  // 001DC179 add esp, 0x04
    Push(c, c.ecx);  // 001DC17C push ecx
    Push(c, c.edx);  // 001DC17D push edx
    Push(c, c.ecx);  // 001DC17E push ecx
    c.eax = c.esp;  // 001DC17F mov eax, esp
    W32(c.eax, c.esi);  // 001DC181 mov [eax], esi
    CallAt(c, 0x001C5F20, 0x001DC188);  // 001DC183 call 0x001C5F20
    Push(c, c.esi);  // 001DC188 push esi
    CallAt(c, R32(0x92271Cu), 0x001DC18F);  // 001DC189 call [0x0092271C]
    c.esp = c.esp + 0x10u;  // 001DC18F add esp, 0x10
    if (c.eax != 0) goto loc_001DC601;  // 001DC194 jnz 0x001DC601
    // 001DC19A lea ebx, [ebx] (filler)
loc_001DC1A0:
    Push(c, c.esi);  // 001DC1A0 push esi
    CallAt(c, 0x0011DB20, 0x001DC1A6);  // 001DC1A1 call 0x0011DB20
    c.edi = c.eax;  // 001DC1A6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DC1A8 add esp, 0x04
    if (c.edi == 0) {  // 001DC1AD jnz 0x001DC1B4
        c.edi = 0x922E94u;  // 001DC1AF mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001DC1B4 push 0xFEDDBEA
    c.ecx = c.edi;  // 001DC1B9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DC1C0);  // 001DC1BB call 0x0011DB70
    if (c.eax == 0) {  // 001DC1C2 jnz 0x001DC1D6
        c.eax = R32(0x922EC0u);  // 001DC1C4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001DC1C9 push eax
        Push(c, 0xFEDDBEAu);  // 001DC1CA push 0xFEDDBEA
        c.ecx = c.edi;  // 001DC1CF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DC1D6);  // 001DC1D1 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001DC1D6 mov eax, [eax]
    c.ecx = 0u;  // 001DC1D8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001DC1DC setnle cl
    c.eax = c.ecx;  // 001DC1DF mov eax, ecx
    if (c.eax == 0) goto loc_001DC601;  // 001DC1E3 jz 0x001DC601
    Push(c, c.esi);  // 001DC1E9 push esi
    CallAt(c, 0x0011DB20, 0x001DC1EF);  // 001DC1EA call 0x0011DB20
    c.edi = c.eax;  // 001DC1EF mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DC1F1 add esp, 0x04
    if (c.edi == 0) {  // 001DC1F6 jnz 0x001DC1FD
        c.edi = 0x922E94u;  // 001DC1F8 mov edi, 0x922E94
    }
    Push(c, 0xC786FA48u);  // 001DC1FD push 0xC786FA48
    c.ecx = c.edi;  // 001DC202 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DC209);  // 001DC204 call 0x0011DB70
    if (c.eax == 0) {  // 001DC20B jnz 0x001DC21F
        c.eax = R32(0x922EC0u);  // 001DC20D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001DC212 push eax
        Push(c, 0xC786FA48u);  // 001DC213 push 0xC786FA48
        c.ecx = c.edi;  // 001DC218 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DC21F);  // 001DC21A call 0x0011EA10
    }
    if (R32(c.eax) != 0x0u) goto loc_001DC601;  // 001DC222 jnz 0x001DC601
    Push(c, 0x83ADC0u);  // 001DC228 push 0x83ADC0
    c.ecx = c.esp + 0x1Cu;  // 001DC22D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x001DC236);  // 001DC231 call 0x0011EB50
    Push(c, 0x0u);  // 001DC236 push 0x00
    Push(c, 0x0u);  // 001DC238 push 0x00
    c.edx = c.esp + 0x20u;  // 001DC23A lea edx, [esp+0x20]
    Push(c, c.edx);  // 001DC23E push edx
    Push(c, c.esi);  // 001DC23F push esi
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 001DC240 mov byte ptr [esp+0x90], 0x01
    CallAt(c, R32(0x922740u), 0x001DC24E);  // 001DC248 call [0x00922740]
    c.esp = c.esp + 0x10u;  // 001DC24E add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 001DC251 lea ecx, [esp+0x18]
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 001DC255 mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x001DC262);  // 001DC25D call 0x0011D640
    c.eax = c.esp + 0x20u;  // 001DC262 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001DC266 push eax
    c.ecx = c.esp + 0x8Cu;  // 001DC267 lea ecx, [esp+0x8C]
    CallAt(c, 0x0011B2D0, 0x001DC273);  // 001DC26E call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001DC273 push 0x83208C
    Push(c, c.eax);  // 001DC278 push eax
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 001DC279 mov byte ptr [esp+0x88], 0x02
    CallAt(c, 0x0011D7C0, 0x001DC286);  // 001DC281 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001DC286 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001DC289 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001DC28D mov bl, al
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 001DC28F mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x001DC29C);  // 001DC297 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = R32(0x922EA4u);  // 001DC29E mov ecx, [0x00922EA4]
    W32(0x92379Cu, c.ecx);  // 001DC2A4 mov [0x0092379C], ecx
    if (ua != 0) {  // 001DC2AA jz 0x001DC34B
        LoadSS(c, 0, R32(0x83EB24u));  // 001DC2B0 movss xmm0, dword ptr [0x0083EB24]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001DC2B8 movss [esp+0x24], xmm0
        c.eax = R32(c.esp + 0x24u);  // 001DC2BE mov eax, [esp+0x24]
        LoadSS(c, 0, R32(0x922EACu));  // 001DC2C2 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x28u, c.eax);  // 001DC2CA mov [esp+0x28], eax
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 001DC2CE movss xmm1, dword ptr [esp+0x28]
        c.edx = c.eax;  // 001DC2D4 mov edx, eax
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001DC2D9 lahf
        ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
        W32(0x9230ECu, c.edx);  // 001DC2DD mov [0x009230EC], edx
        if (!EvenParity(ua & ub)) {  // 001DC2E3 jp 0x001DC2FB
            LoadSS(c, 1, R32(0x83EBF8u));  // 001DC2E5 movss xmm1, dword ptr [0x0083EBF8]
            W32(0x9230ECu, c.xmm[1].u[0]);  // 001DC2ED movss [0x009230EC], xmm1
            c.edx = R32(0x9230ECu);  // 001DC2F5 mov edx, [0x009230EC]
        }
        W32(c.esp + 0x28u, c.ecx);  // 001DC2FB mov [esp+0x28], ecx
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 001DC2FF movss xmm1, dword ptr [esp+0x28]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001DC308 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DC3EC;  // 001DC30C jp 0x001DC3EC
        LoadSS(c, 0, R32(0x83EBA8u));  // 001DC312 movss xmm0, dword ptr [0x0083EBA8]
        W32(0x92379Cu, c.xmm[0].u[0]);  // 001DC31A movss [0x0092379C], xmm0
        c.ecx = R32(0x92379Cu);  // 001DC322 mov ecx, [0x0092379C]
        W32(c.esp + 0x28u, c.edx);  // 001DC328 mov [esp+0x28], edx
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 001DC32C movss xmm0, dword ptr [esp+0x28]
        W32(c.esp + 0x2Cu, c.ecx);  // 001DC332 mov [esp+0x2C], ecx
        if (!(c.xmm[0].f[0] > F(c.esp + 0x2Cu))) goto loc_001DC3D3;  // 001DC33B jbe 0x001DC3D3
        c.eax = 0x1u;  // 001DC341 mov eax, 0x01
        goto loc_001DC3D5;  // 001DC346 jmp 0x001DC3D5
    }
    LoadSS(c, 0, R32(0x83EBF8u));  // 001DC34B movss xmm0, dword ptr [0x0083EBF8]
    LoadSS(c, 1, R32(0x922EACu));  // 001DC353 movss xmm1, dword ptr [0x00922EAC]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001DC35B movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 001DC361 mov eax, [esp+0x30]
    W32(c.esp + 0x2Cu, c.eax);  // 001DC365 mov [esp+0x2C], eax
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 001DC369 movss xmm2, dword ptr [esp+0x2C]
    c.edx = c.eax;  // 001DC36F mov edx, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 001DC374 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(0x9230ECu, c.edx);  // 001DC378 mov [0x009230EC], edx
    if (!EvenParity(ua & ub)) {  // 001DC37E jp 0x001DC38E
        W32(0x9230ECu, c.xmm[0].u[0]);  // 001DC380 movss [0x009230EC], xmm0
        c.edx = R32(0x9230ECu);  // 001DC388 mov edx, [0x009230EC]
    }
    W32(c.esp + 0x2Cu, c.ecx);  // 001DC38E mov [esp+0x2C], ecx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001DC392 movss xmm0, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 001DC39B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DC3EC;  // 001DC39F jp 0x001DC3EC
    LoadSS(c, 0, R32(0x83EBA8u));  // 001DC3A1 movss xmm0, dword ptr [0x0083EBA8]
    W32(0x92379Cu, c.xmm[0].u[0]);  // 001DC3A9 movss [0x0092379C], xmm0
    c.ecx = R32(0x92379Cu);  // 001DC3B1 mov ecx, [0x0092379C]
    W32(c.esp + 0x2Cu, c.edx);  // 001DC3B7 mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001DC3BB movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x28u, c.ecx);  // 001DC3C1 mov [esp+0x28], ecx
    if (!(c.xmm[0].f[0] > F(c.esp + 0x28u))) goto loc_001DC3D3;  // 001DC3CA jbe 0x001DC3D3
    c.eax = 0x1u;  // 001DC3CC mov eax, 0x01
    goto loc_001DC3D5;  // 001DC3D1 jmp 0x001DC3D5
loc_001DC3D3:
    c.eax = 0u;  // 001DC3D3 xor eax, eax
loc_001DC3D5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DC3D5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DC3E0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DC3EC;  // 001DC3E4 jnp 0x001DC3EC
    W32(0x92379Cu, c.edx);  // 001DC3E6 mov [0x0092379C], edx
loc_001DC3EC:
    Push(c, c.ecx);  // 001DC3EC push ecx
    c.eax = c.esp;  // 001DC3ED mov eax, esp
    W32(c.eax, c.esi);  // 001DC3EF mov [eax], esi
    CallAt(c, 0x001C5C60, 0x001DC3F6);  // 001DC3F1 call 0x001C5C60
    c.edx = R32(0x92379Cu);  // 001DC3F6 mov edx, [0x0092379C]
    c.eax = R32(0x9230ECu);  // 001DC3FC mov eax, [0x009230EC]
    c.esp = c.esp + 0x4u;  // 001DC401 add esp, 0x04
    Push(c, c.edx);  // 001DC404 push edx
    Push(c, c.eax);  // 001DC405 push eax
    Push(c, c.ecx);  // 001DC406 push ecx
    c.eax = c.esp;  // 001DC407 mov eax, esp
    W32(c.eax, c.esi);  // 001DC409 mov [eax], esi
    CallAt(c, 0x001C5F20, 0x001DC410);  // 001DC40B call 0x001C5F20
    c.ecx = R32(0x8CD7DCu);  // 001DC410 mov ecx, [0x008CD7DC]
    c.edx = R32(0x8CF354u);  // 001DC416 mov edx, [0x008CF354]
    c.esp = c.esp + 0xCu;  // 001DC41C add esp, 0x0C
    Push(c, 0x0u);  // 001DC41F push 0x00
    Push(c, 0x3F800000u);  // 001DC421 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 001DC426 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001DC42B push 0x3F800000
    Push(c, c.ecx);  // 001DC430 push ecx
    Push(c, c.edx);  // 001DC431 push edx
    Push(c, c.esi);  // 001DC432 push esi
    CallAt(c, R32(0x9225C8u), 0x001DC439);  // 001DC433 call [0x009225C8]
    c.eax = R32(0x8CF354u);  // 001DC439 mov eax, [0x008CF354]
    c.esp = c.esp + 0x18u;  // 001DC43E add esp, 0x18
    c.ecx = c.esp;  // 001DC441 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001DC443 mov [esp+0x30], esp
    Push(c, 0x826A38u);  // 001DC447 push 0x826A38
    c.edi = c.eax;  // 001DC44C mov edi, eax
    c.ebp = c.eax;  // 001DC44E mov ebp, eax
    c.ebx = c.eax;  // 001DC450 mov ebx, eax
    CallAt(c, 0x0011EB50, 0x001DC457);  // 001DC452 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 001DC457 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ecx);  // 001DC45F push ecx
    c.eax = c.esp;  // 001DC460 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DC462 movss [eax], xmm0
    W32(c.esp + 0x34u, c.esp);  // 001DC466 mov [esp+0x34], esp
    c.esp = c.esp - 0xCu;  // 001DC46A sub esp, 0x0C
    c.eax = c.esp;  // 001DC46D mov eax, esp
    W32(c.eax, c.edi);  // 001DC46F mov [eax], edi
    W32(c.eax + 0x4u, c.ebp);  // 001DC471 mov [eax+0x04], ebp
    Push(c, c.ecx);  // 001DC474 push ecx
    W32(c.eax + 0x8u, c.ebx);  // 001DC475 mov [eax+0x08], ebx
    c.eax = c.esp;  // 001DC478 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001DC47A mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001DC47E mov [eax], esi
    CallAt(c, 0x001C6EA0, 0x001DC485);  // 001DC480 call 0x001C6EA0
    c.ecx = R32(0x922EBCu);  // 001DC485 mov ecx, [0x00922EBC]
    c.esp = c.esp + 0x18u;  // 001DC48B add esp, 0x18
    Push(c, c.ecx);  // 001DC48E push ecx
    Push(c, c.ecx);  // 001DC48F push ecx
    c.eax = c.esp;  // 001DC490 mov eax, esp
    c.edx = c.esp + 0x54u;  // 001DC492 lea edx, [esp+0x54]
    W32(c.esp + 0x34u, c.esp);  // 001DC496 mov [esp+0x34], esp
    Push(c, c.edx);  // 001DC49A push edx
    W32(c.eax, c.esi);  // 001DC49B mov [eax], esi
    CallAt(c, 0x001C4360, 0x001DC4A2);  // 001DC49D call 0x001C4360
    c.ecx = R32(c.eax);  // 001DC4A2 mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 001DC4A4 add esp, 0x0C
    ua = c.ecx;
    Push(c, c.ecx);  // 001DC4A9 push ecx
    c.eax = c.esp;  // 001DC4AA mov eax, esp
    if (ua == 0) goto loc_001DC674;  // 001DC4AC jz 0x001DC674
    c.ecx = R32(0x922E84u);  // 001DC4B2 mov ecx, [0x00922E84]
    W32(c.esp + 0x30u, c.esp);  // 001DC4B8 mov [esp+0x30], esp
    Push(c, c.ecx);  // 001DC4BC push ecx
    W32(c.eax, c.ecx);  // 001DC4BD mov [eax], ecx
    c.ecx = c.esp;  // 001DC4BF mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001DC4C1 mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 001DC4C5 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001DC4CF);  // 001DC4CA call 0x0011D5E0
    Push(c, c.ecx);  // 001DC4CF push ecx
    c.eax = c.esp;  // 001DC4D0 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001DC4D2 mov [esp+0x38], esp
    Push(c, c.ecx);  // 001DC4D6 push ecx
    W32(c.eax, 0x0u);  // 001DC4D7 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001DC4DD mov eax, esp
    c.edx = c.esp + 0x44u;  // 001DC4DF lea edx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.esp);  // 001DC4E3 mov [esp+0x3C], esp
    Push(c, c.edx);  // 001DC4E7 push edx
    W32(c.eax, c.esi);  // 001DC4E8 mov [eax], esi
    CallAt(c, 0x001D4A40, 0x001DC4EF);  // 001DC4EA call 0x001D4A40
    c.eax = R32(0x922EFCu);  // 001DC4EF mov eax, [0x00922EFC]
    c.ecx = R32(c.eax + 0x190u);  // 001DC4F4 mov ecx, [eax+0x190]
    c.esp = c.esp + 0x14u;  // 001DC4FA add esp, 0x14
    c.ecx = c.ecx + 1u;  // 001DC4FD inc ecx
    W32(c.eax + 0x190u, c.ecx);  // 001DC4FE mov [eax+0x190], ecx
    c.eax = R32(c.esp + 0x34u);  // 001DC504 mov eax, [esp+0x34]
    if (c.eax == 0) {  // 001DC50A jnz 0x001DC553
        LoadSS(c, 0, R32(0x83EBF8u));  // 001DC50C movss xmm0, dword ptr [0x0083EBF8]
        c.eax = R32(0x922EA4u);  // 001DC514 mov eax, [0x00922EA4]
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001DC519 movss [esp+0x38], xmm0
        c.ecx = R32(c.esp + 0x38u);  // 001DC51F mov ecx, [esp+0x38]
        Push(c, c.eax);  // 001DC523 push eax
        Push(c, c.ecx);  // 001DC524 push ecx
        CallAt(c, 0x0018C430, 0x001DC52A);  // 001DC525 call 0x0018C430
        c.esp = c.esp + 0x4u;  // 001DC52A add esp, 0x04
        c.eax = c.esp;  // 001DC52D mov eax, esp
        W32(c.eax, c.esi);  // 001DC52F mov [eax], esi
        CallAt(c, 0x001C5C60, 0x001DC536);  // 001DC531 call 0x001C5C60
        c.edx = R32(0x92379Cu);  // 001DC536 mov edx, [0x0092379C]
        c.eax = R32(0x9230ECu);  // 001DC53C mov eax, [0x009230EC]
        c.esp = c.esp + 0x4u;  // 001DC541 add esp, 0x04
        Push(c, c.edx);  // 001DC544 push edx
        Push(c, c.eax);  // 001DC545 push eax
        Push(c, c.ecx);  // 001DC546 push ecx
        c.eax = c.esp;  // 001DC547 mov eax, esp
        W32(c.eax, c.esi);  // 001DC549 mov [eax], esi
        CallAt(c, 0x001C5F20, 0x001DC550);  // 001DC54B call 0x001C5F20
        c.esp = c.esp + 0xCu;  // 001DC550 add esp, 0x0C
    }
    c.eax = R32(0x922EFCu);  // 001DC553 mov eax, [0x00922EFC]
    c.ecx = R32(c.eax + 0x190u);  // 001DC558 mov ecx, [eax+0x190]
    c.edx = 0u;  // 001DC55E xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(0xAu)) ? 1u : 0u);  // 001DC563 setnle dl
    c.ecx = c.edx;  // 001DC566 mov ecx, edx
    if (c.ecx != 0) {  // 001DC56A jz 0x001DC5B9
        Push(c, c.ecx);  // 001DC56C push ecx
        W32(c.eax + 0x190u, 0x0u);  // 001DC56D mov dword ptr [eax+0x190], 0x00
        c.ecx = R32(0x922E84u);  // 001DC577 mov ecx, [0x00922E84]
        W32(c.esp + 0x30u, c.esp);  // 001DC57D mov [esp+0x30], esp
        c.eax = c.esp;  // 001DC581 mov eax, esp
        Push(c, c.ecx);  // 001DC583 push ecx
        W32(c.eax, c.ecx);  // 001DC584 mov [eax], ecx
        c.ecx = c.esp;  // 001DC586 mov ecx, esp
        W32(c.esp + 0x34u, c.esp);  // 001DC588 mov [esp+0x34], esp
        Push(c, 0x922E90u);  // 001DC58C push 0x922E90
        CallAt(c, 0x0011D5E0, 0x001DC596);  // 001DC591 call 0x0011D5E0
        Push(c, c.ecx);  // 001DC596 push ecx
        c.eax = c.esp;  // 001DC597 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 001DC599 mov [esp+0x38], esp
        Push(c, c.ecx);  // 001DC59D push ecx
        W32(c.eax, 0x0u);  // 001DC59E mov dword ptr [eax], 0x00
        c.eax = c.esp;  // 001DC5A4 mov eax, esp
        c.edx = c.esp + 0x38u;  // 001DC5A6 lea edx, [esp+0x38]
        W32(c.esp + 0x3Cu, c.esp);  // 001DC5AA mov [esp+0x3C], esp
        Push(c, c.edx);  // 001DC5AE push edx
        W32(c.eax, c.esi);  // 001DC5AF mov [eax], esi
        CallAt(c, 0x001D4A40, 0x001DC5B6);  // 001DC5B1 call 0x001D4A40
        c.esp = c.esp + 0x14u;  // 001DC5B6 add esp, 0x14
    }
    c.ecx = R32(c.esp + 0x54u);  // 001DC5B9 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 001DC5BD mov edx, [esp+0x58]
    c.esp = c.esp - 0xCu;  // 001DC5C1 sub esp, 0x0C
    c.eax = c.esp;  // 001DC5C4 mov eax, esp
    W32(c.eax, c.ecx);  // 001DC5C6 mov [eax], ecx
    c.ecx = R32(c.esp + 0x68u);  // 001DC5C8 mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.edx);  // 001DC5CC mov [eax+0x04], edx
    c.edx = R32(0x922EA8u);  // 001DC5CF mov edx, [0x00922EA8]
    Push(c, c.edx);  // 001DC5D5 push edx
    Push(c, c.ecx);  // 001DC5D6 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 001DC5D7 mov [eax+0x08], ecx
    c.eax = c.esp;  // 001DC5DA mov eax, esp
    W32(c.eax, c.esi);  // 001DC5DC mov [eax], esi
    c.eax = c.esp + 0x3Cu;  // 001DC5DE lea eax, [esp+0x3C]
    W32(c.esp + 0x40u, c.esp);  // 001DC5E2 mov [esp+0x40], esp
    Push(c, c.eax);  // 001DC5E6 push eax
    CallAt(c, 0x001C9FC0, 0x001DC5EC);  // 001DC5E7 call 0x001C9FC0
    c.esp = c.esp + 0x18u;  // 001DC5EC add esp, 0x18
loc_001DC5EF:
    Push(c, c.esi);  // 001DC5EF push esi
    CallAt(c, R32(0x92271Cu), 0x001DC5F6);  // 001DC5F0 call [0x0092271C]
    c.esp = c.esp + 0x4u;  // 001DC5F6 add esp, 0x04
    if (c.eax == 0) goto loc_001DC1A0;  // 001DC5FB jz 0x001DC1A0
loc_001DC601:
    c.ecx = c.esp + 0x48u;  // 001DC601 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 001DC605 push ecx
    c.ecx = c.esp + 0x8Cu;  // 001DC606 lea ecx, [esp+0x8C]
    CallAt(c, 0x0011B2D0, 0x001DC612);  // 001DC60D call 0x0011B2D0
    c.ebp = R32(c.esp + 0x14u);  // 001DC612 mov ebp, [esp+0x14]
    Push(c, 0x83208Cu);  // 001DC616 push 0x83208C
    c.ebp = c.ebp | 0x1u;  // 001DC61B or ebp, 0x01
    Push(c, c.eax);  // 001DC61E push eax
    W8(c.esp + 0x88u, uint8_t(0x4u));  // 001DC61F mov byte ptr [esp+0x88], 0x04
    W32(c.esp + 0x1Cu, c.ebp);  // 001DC627 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D7C0, 0x001DC630);  // 001DC62B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001DC630 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001DC8E8;  // 001DC635 jz 0x001DC8E8
    Push(c, c.esi);  // 001DC63B push esi
    CallAt(c, R32(0x92271Cu), 0x001DC642);  // 001DC63C call [0x0092271C]
    c.esp = c.esp + 0x4u;  // 001DC642 add esp, 0x04
    if (c.eax != 0) goto loc_001DC8E8;  // 001DC647 jnz 0x001DC8E8
    Push(c, 0x3F800000u);  // 001DC64D push 0x3F800000
    CallAt(c, R32(0x922230u), 0x001DC658);  // 001DC652 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 001DC658 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001DC65E fxch st1
    c.esp = c.esp + 0x4u;  // 001DC660 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001DC663 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001DC665 fstp st0
    if (!(da > db)) goto loc_001DC8E8;  // 001DC667 jbe 0x001DC8E8
    SetLow8(c.ebx, 0x1u);  // 001DC66D mov bl, 0x01
    goto loc_001DC8EA;  // 001DC66F jmp 0x001DC8EA
loc_001DC674:
    c.ecx = c.esp + 0x40u;  // 001DC674 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001DC678 push ecx
    W32(c.eax, c.esi);  // 001DC679 mov [eax], esi
    CallAt(c, 0x001A1040, 0x001DC680);  // 001DC67B call 0x001A1040
    c.edx = R32(c.esp + 0x44u);  // 001DC680 mov edx, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 001DC684 add esp, 0x08
    SetLow8(c.eax, (c.edx == 0x315AEFu) ? 1u : 0u);  // 001DC68D setz al
    if ((c.eax & 0xFF) == 0) goto loc_001DC5EF;  // 001DC692 jz 0x001DC5EF
    Push(c, 0x64u);  // 001DC698 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001DC6A0);  // 001DC69A call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001DC6A0 add esp, 0x04
    if (int32_t(c.eax) >= int32_t(0x46u)) goto loc_001DC5EF;  // 001DC6A6 jnl 0x001DC5EF
    Push(c, c.esi);  // 001DC6AC push esi
    CallAt(c, R32(0x922780u), 0x001DC6B3);  // 001DC6AD call [0x00922780]
    c.esp = c.esp + 0x4u;  // 001DC6B3 add esp, 0x04
    if (c.eax == 0) goto loc_001DC5EF;  // 001DC6B8 jz 0x001DC5EF
    Push(c, 0x826C00u);  // 001DC6BE push 0x826C00
    c.ecx = c.esp + 0x44u;  // 001DC6C3 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x001DC6CC);  // 001DC6C7 call 0x0011EB50
    Push(c, c.esi);  // 001DC6CC push esi
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 001DC6CD mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011DB20, 0x001DC6DA);  // 001DC6D5 call 0x0011DB20
    c.edi = c.eax;  // 001DC6DA mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DC6DC add esp, 0x04
    if (c.edi == 0) {  // 001DC6E1 jnz 0x001DC6E8
        c.edi = 0x922E94u;  // 001DC6E3 mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001DC6E8 push 0x764918AE
    c.ecx = c.edi;  // 001DC6ED mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DC6F4);  // 001DC6EF call 0x0011DB70
    if (c.eax == 0) {  // 001DC6F6 jnz 0x001DC70A
        c.eax = R32(0x922EB4u);  // 001DC6F8 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001DC6FD push eax
        Push(c, 0x764918AEu);  // 001DC6FE push 0x764918AE
        c.ecx = c.edi;  // 001DC703 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DC70A);  // 001DC705 call 0x0011EA10
    }
    c.ecx = c.esp + 0x40u;  // 001DC70A lea ecx, [esp+0x40]
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 001DC70E mov byte ptr [esp+0x80], 0x00
    CallAt(c, 0x0011D640, 0x001DC71B);  // 001DC716 call 0x0011D640
    goto loc_001DC720;  // 001DC71B jmp 0x001DC720
loc_001DC720:
    Push(c, c.esi);  // 001DC720 push esi
    CallAt(c, 0x0011DB20, 0x001DC726);  // 001DC721 call 0x0011DB20
    c.edi = c.eax;  // 001DC726 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001DC728 add esp, 0x04
    if (c.edi == 0) {  // 001DC72D jnz 0x001DC734
        c.edi = 0x922E94u;  // 001DC72F mov edi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001DC734 push 0xFEDDBEA
    c.ecx = c.edi;  // 001DC739 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001DC740);  // 001DC73B call 0x0011DB70
    if (c.eax == 0) {  // 001DC742 jnz 0x001DC756
        c.eax = R32(0x922EC0u);  // 001DC744 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001DC749 push eax
        Push(c, 0xFEDDBEAu);  // 001DC74A push 0xFEDDBEA
        c.ecx = c.edi;  // 001DC74F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001DC756);  // 001DC751 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001DC756 mov eax, [eax]
    c.edx = 0u;  // 001DC758 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001DC75C setnle dl
    c.eax = c.edx;  // 001DC75F mov eax, edx
    if (c.eax == 0) goto loc_001DC5EF;  // 001DC763 jz 0x001DC5EF
    Push(c, c.ecx);  // 001DC769 push ecx
    c.ecx = c.esp;  // 001DC76A mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001DC76C mov [esp+0x30], esp
    Push(c, 0x826BECu);  // 001DC770 push 0x826BEC
    CallAt(c, 0x0011EB50, 0x001DC77A);  // 001DC775 call 0x0011EB50
    Push(c, c.ecx);  // 001DC77A push ecx
    c.eax = c.esp;  // 001DC77B mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001DC77D mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001DC781 mov [eax], esi
    CallAt(c, 0x001D5F70, 0x001DC788);  // 001DC783 call 0x001D5F70
    Push(c, 0x3F333333u);  // 001DC788 push 0x3F333333
    CallAt(c, R32(0x922230u), 0x001DC793);  // 001DC78D call [0x00922230]
    LoadSS(c, 0, R32(0x922EACu));  // 001DC793 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(0x922EA4u);  // 001DC79B mov ecx, [0x00922EA4]
    { uint32_t ea = (uint32_t)(0x83ECA0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001DC7A1 fadd [0x0083ECA0]
    c.esp = c.esp + 0xCu;  // 001DC7A7 add esp, 0x0C
    W32(0x92379Cu, c.ecx);  // 001DC7AA mov [0x0092379C], ecx
    FstpF(c, c.esp + 0x44u);  // 001DC7B0 fstp [esp+0x44]
    c.eax = R32(c.esp + 0x44u);  // 001DC7B4 mov eax, [esp+0x44]
    W32(c.esp + 0x2Cu, c.eax);  // 001DC7B8 mov [esp+0x2C], eax
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 001DC7BC movss xmm1, dword ptr [esp+0x2C]
    c.edx = c.eax;  // 001DC7C2 mov edx, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001DC7C7 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(0x9230ECu, c.edx);  // 001DC7CB mov [0x009230EC], edx
    if (!EvenParity(ua & ub)) {  // 001DC7D1 jp 0x001DC7E9
        LoadSS(c, 1, R32(0x83EBF8u));  // 001DC7D3 movss xmm1, dword ptr [0x0083EBF8]
        W32(0x9230ECu, c.xmm[1].u[0]);  // 001DC7DB movss [0x009230EC], xmm1
        c.edx = R32(0x9230ECu);  // 001DC7E3 mov edx, [0x009230EC]
    }
    W32(c.esp + 0x2Cu, c.ecx);  // 001DC7E9 mov [esp+0x2C], ecx
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 001DC7ED movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001DC7F6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DC846;  // 001DC7FA jp 0x001DC846
    LoadSS(c, 0, R32(0x83EBA8u));  // 001DC7FC movss xmm0, dword ptr [0x0083EBA8]
    W32(0x92379Cu, c.xmm[0].u[0]);  // 001DC804 movss [0x0092379C], xmm0
    c.eax = R32(0x92379Cu);  // 001DC80C mov eax, [0x0092379C]
    W32(c.esp + 0x2Cu, c.edx);  // 001DC811 mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 001DC815 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x28u, c.eax);  // 001DC81B mov [esp+0x28], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 001DC824 jbe 0x001DC82D
        c.eax = 0x1u;  // 001DC826 mov eax, 0x01
        goto loc_001DC82F;  // 001DC82B jmp 0x001DC82F
    }
    c.eax = 0u;  // 001DC82D xor eax, eax
loc_001DC82F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DC82F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DC83A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DC846;  // 001DC83E jnp 0x001DC846
    W32(0x92379Cu, c.edx);  // 001DC840 mov [0x0092379C], edx
loc_001DC846:
    Push(c, c.ecx);  // 001DC846 push ecx
    c.eax = c.esp;  // 001DC847 mov eax, esp
    W32(c.eax, c.esi);  // 001DC849 mov [eax], esi
    CallAt(c, 0x001C5C60, 0x001DC850);  // 001DC84B call 0x001C5C60
    c.ecx = R32(0x92379Cu);  // 001DC850 mov ecx, [0x0092379C]
    c.edx = R32(0x9230ECu);  // 001DC856 mov edx, [0x009230EC]
    c.esp = c.esp + 0x4u;  // 001DC85C add esp, 0x04
    Push(c, c.ecx);  // 001DC85F push ecx
    Push(c, c.edx);  // 001DC860 push edx
    Push(c, c.ecx);  // 001DC861 push ecx
    c.eax = c.esp;  // 001DC862 mov eax, esp
    W32(c.eax, c.esi);  // 001DC864 mov [eax], esi
    CallAt(c, 0x001C5F20, 0x001DC86B);  // 001DC866 call 0x001C5F20
    c.ecx = R32(0x922E84u);  // 001DC86B mov ecx, [0x00922E84]
    c.esp = c.esp + 0x8u;  // 001DC871 add esp, 0x08
    W32(c.esp + 0x30u, c.esp);  // 001DC874 mov [esp+0x30], esp
    c.eax = c.esp;  // 001DC878 mov eax, esp
    Push(c, c.ecx);  // 001DC87A push ecx
    W32(c.eax, c.ecx);  // 001DC87B mov [eax], ecx
    c.ecx = c.esp;  // 001DC87D mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001DC87F mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 001DC883 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001DC88D);  // 001DC888 call 0x0011D5E0
    Push(c, c.ecx);  // 001DC88D push ecx
    c.eax = c.esp;  // 001DC88E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001DC890 mov [esp+0x38], esp
    Push(c, c.ecx);  // 001DC894 push ecx
    W32(c.eax, 0x0u);  // 001DC895 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001DC89B mov eax, esp
    c.edx = c.esp + 0x38u;  // 001DC89D lea edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.esp);  // 001DC8A1 mov [esp+0x3C], esp
    Push(c, c.edx);  // 001DC8A5 push edx
    W32(c.eax, c.esi);  // 001DC8A6 mov [eax], esi
    CallAt(c, 0x001D4A40, 0x001DC8AD);  // 001DC8A8 call 0x001D4A40
    c.ecx = R32(c.esp + 0x68u);  // 001DC8AD mov ecx, [esp+0x68]
    c.edx = R32(c.esp + 0x6Cu);  // 001DC8B1 mov edx, [esp+0x6C]
    c.esp = c.esp + 0x8u;  // 001DC8B5 add esp, 0x08
    c.eax = c.esp;  // 001DC8B8 mov eax, esp
    W32(c.eax, c.ecx);  // 001DC8BA mov [eax], ecx
    c.ecx = R32(c.esp + 0x68u);  // 001DC8BC mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.edx);  // 001DC8C0 mov [eax+0x04], edx
    c.edx = R32(0x922EA8u);  // 001DC8C3 mov edx, [0x00922EA8]
    Push(c, c.edx);  // 001DC8C9 push edx
    Push(c, c.ecx);  // 001DC8CA push ecx
    W32(c.eax + 0x8u, c.ecx);  // 001DC8CB mov [eax+0x08], ecx
    c.eax = c.esp;  // 001DC8CE mov eax, esp
    W32(c.eax, c.esi);  // 001DC8D0 mov [eax], esi
    c.eax = c.esp + 0x64u;  // 001DC8D2 lea eax, [esp+0x64]
    W32(c.esp + 0x40u, c.esp);  // 001DC8D6 mov [esp+0x40], esp
    Push(c, c.eax);  // 001DC8DA push eax
    CallAt(c, 0x001C9FC0, 0x001DC8E0);  // 001DC8DB call 0x001C9FC0
    c.esp = c.esp + 0x18u;  // 001DC8E0 add esp, 0x18
    goto loc_001DC720;  // 001DC8E3 jmp 0x001DC720
loc_001DC8E8:
    SetLow8(c.ebx, 0u);  // 001DC8E8 xor bl, bl
loc_001DC8EA:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x1u;
    W32(c.esp + 0x80u, 0x0u);  // 001DC8EF mov dword ptr [esp+0x80], 0x00
    if ((ua & ub) != 0) {  // 001DC8FA jz 0x001DC910
        c.eax = R32(c.esp + 0x14u);  // 001DC8FC mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001DC900 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x48u;  // 001DC903 lea ecx, [esp+0x48]
        W32(c.esp + 0x14u, c.eax);  // 001DC907 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x001DC910);  // 001DC90B call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 001DC912 jz 0x001DC99C
        c.eax = R32(c.esp + 0x54u);  // 001DC918 mov eax, [esp+0x54]
        c.ecx = R32(c.esp + 0x58u);  // 001DC91C mov ecx, [esp+0x58]
        c.esp = c.esp - 0xCu;  // 001DC920 sub esp, 0x0C
        c.edx = c.esp;  // 001DC923 mov edx, esp
        W32(c.edx, c.eax);  // 001DC925 mov [edx], eax
        c.eax = R32(c.esp + 0x68u);  // 001DC927 mov eax, [esp+0x68]
        W32(c.edx + 0x4u, c.ecx);  // 001DC92B mov [edx+0x04], ecx
        c.ecx = R32(0x922EA8u);  // 001DC92E mov ecx, [0x00922EA8]
        Push(c, c.ecx);  // 001DC934 push ecx
        Push(c, c.ecx);  // 001DC935 push ecx
        W32(c.edx + 0x8u, c.eax);  // 001DC936 mov [edx+0x08], eax
        c.eax = c.esp;  // 001DC939 mov eax, esp
        c.edx = c.esp + 0x40u;  // 001DC93B lea edx, [esp+0x40]
        W32(c.esp + 0x64u, c.esp);  // 001DC93F mov [esp+0x64], esp
        Push(c, c.edx);  // 001DC943 push edx
        W32(c.eax, c.esi);  // 001DC944 mov [eax], esi
        CallAt(c, 0x001C9FC0, 0x001DC94B);  // 001DC946 call 0x001C9FC0
        Push(c, c.esi);  // 001DC94B push esi
        CallAt(c, R32(0x92271Cu), 0x001DC952);  // 001DC94C call [0x0092271C]
        c.esp = c.esp + 0x1Cu;  // 001DC952 add esp, 0x1C
        if (c.eax != 0) goto loc_001DC150;  // 001DC957 jnz 0x001DC150
        c.eax = R32(0x922EA8u);  // 001DC95D mov eax, [0x00922EA8]
        LoadSS(c, 0, R32(0x83ECA0u));  // 001DC962 movss xmm0, dword ptr [0x0083ECA0]
        Push(c, c.eax);  // 001DC96A push eax
        Push(c, c.ecx);  // 001DC96B push ecx
        c.eax = c.esp;  // 001DC96C mov eax, esp
        W32(c.esp + 0x58u, c.esp);  // 001DC96E mov [esp+0x58], esp
        Push(c, c.ecx);  // 001DC972 push ecx
        W32(c.eax, c.xmm[0].u[0]);  // 001DC973 movss [eax], xmm0
        c.eax = c.esp;  // 001DC977 mov eax, esp
        W32(c.esp + 0x5Cu, c.esp);  // 001DC979 mov [esp+0x5C], esp
        W32(c.eax, c.esi);  // 001DC97D mov [eax], esi
        CallAt(c, 0x001C99F0, 0x001DC984);  // 001DC97F call 0x001C99F0
        c.esp = c.esp + 0x8u;  // 001DC984 add esp, 0x08
        c.eax = c.esp;  // 001DC987 mov eax, esp
        W32(c.esp + 0x54u, c.esp);  // 001DC989 mov [esp+0x54], esp
        W32(c.eax, c.esi);  // 001DC98D mov [eax], esi
        CallAt(c, 0x001C98D0, 0x001DC994);  // 001DC98F call 0x001C98D0
        c.esp = c.esp + 0x4u;  // 001DC994 add esp, 0x04
        goto loc_001DC150;  // 001DC997 jmp 0x001DC150
    }
    Push(c, c.ecx);  // 001DC99C push ecx
    c.ecx = c.esp;  // 001DC99D mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 001DC99F mov [esp+0x54], esp
    Push(c, 0x826BD4u);  // 001DC9A3 push 0x826BD4
    CallAt(c, 0x0011EB50, 0x001DC9AD);  // 001DC9A8 call 0x0011EB50
    c.edx = R32(c.esp + 0x64u);  // 001DC9AD mov edx, [esp+0x64]
    c.eax = R32(c.esp + 0x68u);  // 001DC9B1 mov eax, [esp+0x68]
    c.esp = c.esp - 0xCu;  // 001DC9B5 sub esp, 0x0C
    c.ecx = c.esp;  // 001DC9B8 mov ecx, esp
    W32(c.ecx, c.edx);  // 001DC9BA mov [ecx], edx
    c.edx = R32(c.esp + 0x78u);  // 001DC9BC mov edx, [esp+0x78]
    W32(c.ecx + 0x4u, c.eax);  // 001DC9C0 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 001DC9C3 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x7Cu);  // 001DC9C6 mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x80u);  // 001DC9CA mov edx, [esp+0x80]
    c.esp = c.esp - 0xCu;  // 001DC9D1 sub esp, 0x0C
    c.eax = c.esp;  // 001DC9D4 mov eax, esp
    W32(c.eax, c.ecx);  // 001DC9D6 mov [eax], ecx
    c.ecx = R32(c.esp + 0x90u);  // 001DC9D8 mov ecx, [esp+0x90]
    W32(c.eax + 0x4u, c.edx);  // 001DC9DF mov [eax+0x04], edx
    Push(c, c.ecx);  // 001DC9E2 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 001DC9E3 mov [eax+0x08], ecx
    c.eax = c.esp;  // 001DC9E6 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 001DC9E8 mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 001DC9EC mov [eax], esi
    CallAt(c, 0x001D78A0, 0x001DC9F3);  // 001DC9EE call 0x001D78A0
    c.esp = c.esp + 0x20u;  // 001DC9F3 add esp, 0x20
    goto loc_001DC150;  // 001DC9F6 jmp 0x001DC150
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00120030) { decomp::exact::BroScr_FlagWhilePlayerLooksAway(ctx); }
DECOMP_FUNC(00148760) { decomp::exact::BroScr_FlakvierlingThink(ctx); }
DECOMP_FUNC(0014A910) { decomp::exact::BroScr_PathPosDebugStub(ctx); }
DECOMP_FUNC(0014A9C0) { decomp::exact::BroScr_CurrentPathPosDebugStub(ctx); }
DECOMP_FUNC(00170FB0) { decomp::exact::BroScr_MortarLoopNearPlayer(ctx); }
DECOMP_FUNC(00172A10) { decomp::exact::BroScr_RandomMortarsAroundEnt(ctx); }
DECOMP_FUNC(001D6A10) { decomp::exact::Bro_cover_crouch__cover_crouch(ctx); }
DECOMP_FUNC(001DC0C0) { decomp::exact::Bro_cover_stand__cover_stand(ctx); }
