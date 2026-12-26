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

// Scr_GetEntObjectOrEmpty (0011C170)
// the entity's script object (0x0011db20 of its first word), or the empty key table 0x00922e94 when it has none
void Scr_GetEntObjectOrEmpty(X86Context& c) {
    c.eax = R32(c.ecx);  // 0011C170 mov eax, [ecx]
    Push(c, c.eax);  // 0011C172 push eax
    CallAt(c, 0x0011DB20, 0x0011C178);  // 0011C173 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0011C178 add esp, 0x04
    if (c.eax == 0) {  // 0011C17D jnz 0x0011C184
        c.eax = 0x922E94u;  // 0011C17F mov eax, 0x922E94
    }
    return Ret(c);  // 0011C184 ret
}

// BroScr_BipodGunner (001E2E10): (an actor, a node, a turret kind) script thread: at the goal the gunner's three anims put in its table, the bipod gun put down and made a turret of the right model, taken away when its owner changes, and the actor set to use it
void BroScr_BipodGunner(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001E2E10 push 0xFFFFFFFF
    Push(c, 0x372128u);  // 001E2E12 push 0x372128
    c.eax = R32(c.fs_base);  // 001E2E17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E2E1D push eax
    W32(c.fs_base, c.esp);  // 001E2E1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 001E2E25 sub esp, 0x4C
    Push(c, c.ebx);  // 001E2E28 push ebx
    Push(c, c.ebp);  // 001E2E29 push ebp
    Push(c, c.esi);  // 001E2E2A push esi
    c.esi = R32(c.esp + 0x68u);  // 001E2E2B mov esi, [esp+0x68]
    Push(c, c.edi);  // 001E2E2F push edi
    Push(c, 0x7B4E7F7u);  // 001E2E30 push 0x7B4E7F7
    Push(c, c.esi);  // 001E2E35 push esi
    CallAt(c, R32(0x922188u), 0x001E2E3C);  // 001E2E36 call [0x00922188]
    Push(c, 0x6730AE8u);  // 001E2E3C push 0x6730AE8
    Push(c, c.esi);  // 001E2E41 push esi
    CallAt(c, R32(0x922188u), 0x001E2E48);  // 001E2E42 call [0x00922188]
    c.eax = R32(c.esp + 0x80u);  // 001E2E48 mov eax, [esp+0x80]
    Push(c, c.eax);  // 001E2E4F push eax
    Push(c, c.esi);  // 001E2E50 push esi
    CallAt(c, R32(0x922188u), 0x001E2E57);  // 001E2E51 call [0x00922188]
    c.esp = c.esp + 0x14u;  // 001E2E57 add esp, 0x14
    W32(c.esp + 0x74u, c.esp);  // 001E2E5A mov [esp+0x74], esp
    c.eax = c.esp;  // 001E2E5E mov eax, esp
    c.ecx = c.esp + 0x74u;  // 001E2E60 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 001E2E64 push ecx
    W32(c.eax, c.esi);  // 001E2E65 mov [eax], esi
    CallAt(c, 0x00191CB0, 0x001E2E6C);  // 001E2E67 call 0x00191CB0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001E2E6C mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E2E6E add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001E2EBF;  // 001E2E73 jz 0x001E2EBF
loc_001E2E75:
    Push(c, c.esi);  // 001E2E75 push esi
    CallAt(c, 0x0011DB20, 0x001E2E7B);  // 001E2E76 call 0x0011DB20
    c.edi = c.eax;  // 001E2E7B mov edi, eax
    c.esp = c.esp + 0x4u;  // 001E2E7D add esp, 0x04
    if (c.edi == 0) {  // 001E2E82 jnz 0x001E2E89
        c.edi = 0x922E94u;  // 001E2E84 mov edi, 0x922E94
    }
    Push(c, 0xF56955A1u);  // 001E2E89 push 0xF56955A1
    c.ecx = c.edi;  // 001E2E8E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E2E95);  // 001E2E90 call 0x0011DB70
    if (c.eax == 0) {  // 001E2E97 jnz 0x001E2EAB
        c.eax = R32(0x922EC0u);  // 001E2E99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E2E9E push eax
        Push(c, 0xF56955A1u);  // 001E2E9F push 0xF56955A1
        c.ecx = c.edi;  // 001E2EA4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E2EAB);  // 001E2EA6 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001E2EBF;  // 001E2EAE jz 0x001E2EBF
    Push(c, 0x3DCCCCCDu);  // 001E2EB0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x001E2EBA);  // 001E2EB5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001E2EBA add esp, 0x04
    goto loc_001E2E75;  // 001E2EBD jmp 0x001E2E75
loc_001E2EBF:
    c.eax = 0x32304Cu;  // 001E2EBF mov eax, 0x32304C
    Push(c, c.eax);  // 001E2EC4 push eax
    Push(c, c.ecx);  // 001E2EC5 push ecx
    c.eax = c.esp;  // 001E2EC6 mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 001E2EC8 mov [esp+0x78], esp
    W32(c.eax, c.esi);  // 001E2ECC mov [eax], esi
    CallAt(c, 0x0011E570, 0x001E2ED3);  // 001E2ECE call 0x0011E570
    Push(c, c.esi);  // 001E2ED3 push esi
    CallAt(c, 0x0011DB20, 0x001E2ED9);  // 001E2ED4 call 0x0011DB20
    c.edi = c.eax;  // 001E2ED9 mov edi, eax
    c.esp = c.esp + 0xCu;  // 001E2EDB add esp, 0x0C
    if (c.edi == 0) {  // 001E2EE0 jnz 0x001E2EE7
        c.edi = 0x922E94u;  // 001E2EE2 mov edi, 0x922E94
    }
    Push(c, 0x2AFA5406u);  // 001E2EE7 push 0x2AFA5406
    c.ecx = c.edi;  // 001E2EEC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E2EF3);  // 001E2EEE call 0x0011DB70
    if (c.eax == 0) {  // 001E2EF5 jnz 0x001E2F09
        c.eax = R32(0x922EB4u);  // 001E2EF7 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001E2EFC push eax
        Push(c, 0x2AFA5406u);  // 001E2EFD push 0x2AFA5406
        c.ecx = c.edi;  // 001E2F02 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E2F09);  // 001E2F04 call 0x0011EA10
    }
    W32(c.eax, 0x1894Du);  // 001E2F09 mov dword ptr [eax], 0x1894D
    c.ecx = R32(0x922EF8u);  // 001E2F0F mov ecx, [0x00922EF8]
    c.edx = c.esp + 0x70u;  // 001E2F15 lea edx, [esp+0x70]
    c.ebx = 0x351DE5u;  // 001E2F19 mov ebx, 0x351DE5
    c.ebp = 0xC966B4D2u;  // 001E2F1E mov ebp, 0xC966B4D2
    Push(c, c.edx);  // 001E2F23 push edx
    c.ecx = c.ecx + 0x19Cu;  // 001E2F24 add ecx, 0x19C
    W32(c.esp + 0x24u, c.ebx);  // 001E2F2A mov [esp+0x24], ebx
    W32(c.esp + 0x74u, c.ebp);  // 001E2F2E mov [esp+0x74], ebp
    CallAt(c, 0x004641E0, 0x001E2F37);  // 001E2F32 call 0x004641E0
    c.edi = c.eax;  // 001E2F37 mov edi, eax
    c.eax = c.esp + 0x20u;  // 001E2F39 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001E2F3D push eax
    c.ecx = c.esp + 0x74u;  // 001E2F3E lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 001E2F42 push ecx
    c.ecx = c.edi;  // 001E2F43 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x001E2F4A);  // 001E2F45 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 001E2F4A mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x70u);  // 001E2F4D mov eax, [esp+0x70]
    if (c.eax == c.ecx) {  // 001E2F53 jnz 0x001E2F74
        c.edx = c.esp + 0x20u;  // 001E2F55 lea edx, [esp+0x20]
        Push(c, c.edx);  // 001E2F59 push edx
        c.eax = c.esp + 0x30u;  // 001E2F5A lea eax, [esp+0x30]
        Push(c, c.eax);  // 001E2F5E push eax
        c.ecx = c.edi;  // 001E2F5F mov ecx, edi
        W32(c.esp + 0x28u, c.ebx);  // 001E2F61 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, 0x0u);  // 001E2F65 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x001E2F72);  // 001E2F6D call 0x004608A0
        c.eax = R32(c.eax);  // 001E2F72 mov eax, [eax]
    }
    c.ecx = R32(0x8CD80Cu);  // 001E2F74 mov ecx, [0x008CD80C]
    W32(c.eax + 0xCu, c.ecx);  // 001E2F7A mov [eax+0x0C], ecx
    c.ecx = R32(0x922EF8u);  // 001E2F7D mov ecx, [0x00922EF8]
    c.edx = c.esp + 0x70u;  // 001E2F83 lea edx, [esp+0x70]
    c.ebx = 0xCE69BD99u;  // 001E2F87 mov ebx, 0xCE69BD99
    Push(c, c.edx);  // 001E2F8C push edx
    c.ecx = c.ecx + 0x19Cu;  // 001E2F8D add ecx, 0x19C
    W32(c.esp + 0x24u, c.ebx);  // 001E2F93 mov [esp+0x24], ebx
    W32(c.esp + 0x74u, c.ebp);  // 001E2F97 mov [esp+0x74], ebp
    CallAt(c, 0x004641E0, 0x001E2FA0);  // 001E2F9B call 0x004641E0
    c.edi = c.eax;  // 001E2FA0 mov edi, eax
    c.eax = c.esp + 0x20u;  // 001E2FA2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001E2FA6 push eax
    c.ecx = c.esp + 0x74u;  // 001E2FA7 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 001E2FAB push ecx
    c.ecx = c.edi;  // 001E2FAC mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x001E2FB3);  // 001E2FAE call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 001E2FB3 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x70u);  // 001E2FB6 mov eax, [esp+0x70]
    if (c.eax == c.ecx) {  // 001E2FBC jnz 0x001E2FDD
        c.edx = c.esp + 0x20u;  // 001E2FBE lea edx, [esp+0x20]
        Push(c, c.edx);  // 001E2FC2 push edx
        c.eax = c.esp + 0x30u;  // 001E2FC3 lea eax, [esp+0x30]
        Push(c, c.eax);  // 001E2FC7 push eax
        c.ecx = c.edi;  // 001E2FC8 mov ecx, edi
        W32(c.esp + 0x28u, c.ebx);  // 001E2FCA mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, 0x0u);  // 001E2FCE mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x001E2FDB);  // 001E2FD6 call 0x004608A0
        c.eax = R32(c.eax);  // 001E2FDB mov eax, [eax]
    }
    c.ecx = R32(0x8CD7F4u);  // 001E2FDD mov ecx, [0x008CD7F4]
    W32(c.eax + 0xCu, c.ecx);  // 001E2FE3 mov [eax+0x0C], ecx
    c.ecx = R32(0x922EF8u);  // 001E2FE6 mov ecx, [0x00922EF8]
    c.edx = c.esp + 0x70u;  // 001E2FEC lea edx, [esp+0x70]
    c.ebx = 0x7938B286u;  // 001E2FF0 mov ebx, 0x7938B286
    Push(c, c.edx);  // 001E2FF5 push edx
    c.ecx = c.ecx + 0x19Cu;  // 001E2FF6 add ecx, 0x19C
    W32(c.esp + 0x24u, c.ebx);  // 001E2FFC mov [esp+0x24], ebx
    W32(c.esp + 0x74u, c.ebp);  // 001E3000 mov [esp+0x74], ebp
    CallAt(c, 0x004641E0, 0x001E3009);  // 001E3004 call 0x004641E0
    c.edi = c.eax;  // 001E3009 mov edi, eax
    c.eax = c.esp + 0x20u;  // 001E300B lea eax, [esp+0x20]
    Push(c, c.eax);  // 001E300F push eax
    c.ecx = c.esp + 0x74u;  // 001E3010 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 001E3014 push ecx
    c.ecx = c.edi;  // 001E3015 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x001E301C);  // 001E3017 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 001E301C mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x70u);  // 001E301F mov eax, [esp+0x70]
    if (c.eax == c.ecx) {  // 001E3025 jnz 0x001E3046
        c.edx = c.esp + 0x20u;  // 001E3027 lea edx, [esp+0x20]
        Push(c, c.edx);  // 001E302B push edx
        c.eax = c.esp + 0x30u;  // 001E302C lea eax, [esp+0x30]
        Push(c, c.eax);  // 001E3030 push eax
        c.ecx = c.edi;  // 001E3031 mov ecx, edi
        W32(c.esp + 0x28u, c.ebx);  // 001E3033 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, 0x0u);  // 001E3037 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x001E3044);  // 001E303F call 0x004608A0
        c.eax = R32(c.eax);  // 001E3044 mov eax, [eax]
    }
    c.ecx = R32(0x8CD800u);  // 001E3046 mov ecx, [0x008CD800]
    W32(c.eax + 0xCu, c.ecx);  // 001E304C mov [eax+0x0C], ecx
    Push(c, 0x7FC050u);  // 001E304F push 0x7FC050
    c.ecx = c.esp + 0x74u;  // 001E3054 lea ecx, [esp+0x74]
    CallAt(c, 0x0011EB50, 0x001E305D);  // 001E3058 call 0x0011EB50
    Push(c, c.ecx);  // 001E305D push ecx
    c.edx = c.esp + 0x74u;  // 001E305E lea edx, [esp+0x74]
    c.ecx = c.esp;  // 001E3062 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001E3064 mov [esp+0x24], esp
    Push(c, c.edx);  // 001E3068 push edx
    W32(c.esp + 0x6Cu, 0x0u);  // 001E3069 mov dword ptr [esp+0x6C], 0x00
    CallAt(c, 0x0011D5E0, 0x001E3076);  // 001E3071 call 0x0011D5E0
    Push(c, c.esi);  // 001E3076 push esi
    CallAt(c, R32(0x922C44u), 0x001E307D);  // 001E3077 call [0x00922C44]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 001E307D or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 001E3080 add esp, 0x08
    c.ecx = c.esp + 0x70u;  // 001E3083 lea ecx, [esp+0x70]
    W32(c.esp + 0x64u, c.ebp);  // 001E3087 mov [esp+0x64], ebp
    CallAt(c, 0x0011D640, 0x001E3090);  // 001E308B call 0x0011D640
    c.eax = R32(0x8CD7DCu);  // 001E3090 mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CD7F4u);  // 001E3095 mov ecx, [0x008CD7F4]
    Push(c, 0x1u);  // 001E309B push 0x01
    Push(c, 0x3F800000u);  // 001E309D push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001E30A2 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001E30A7 push 0x3F800000
    Push(c, c.eax);  // 001E30AC push eax
    Push(c, c.ecx);  // 001E30AD push ecx
    Push(c, 0x365DE636u);  // 001E30AE push 0x365DE636
    Push(c, c.esi);  // 001E30B3 push esi
    CallAt(c, R32(0x9225E4u), 0x001E30BA);  // 001E30B4 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001E30BA add esp, 0x1C
    c.ecx = c.esp;  // 001E30BD mov ecx, esp
    W32(c.esp + 0x74u, c.esp);  // 001E30BF mov [esp+0x74], esp
    Push(c, 0x922E90u);  // 001E30C3 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001E30CD);  // 001E30C8 call 0x0011D5E0
    Push(c, 0x0u);  // 001E30CD push 0x00
    c.eax = 0x365DE636u;  // 001E30CF mov eax, 0x365DE636
    Push(c, c.eax);  // 001E30D4 push eax
    Push(c, c.ecx);  // 001E30D5 push ecx
    c.eax = c.esp;  // 001E30D6 mov eax, esp
    c.edx = c.esp + 0x80u;  // 001E30D8 lea edx, [esp+0x80]
    W32(c.esp + 0x30u, c.esp);  // 001E30DF mov [esp+0x30], esp
    Push(c, c.edx);  // 001E30E3 push edx
    W32(c.eax, c.esi);  // 001E30E4 mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001E30EB);  // 001E30E6 call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001E30EB add esp, 0x14
    c.ecx = c.esp + 0x70u;  // 001E30EE lea ecx, [esp+0x70]
    CallAt(c, 0x0011D640, 0x001E30F7);  // 001E30F2 call 0x0011D640
    c.eax = R32(0x8CD7DCu);  // 001E30F7 mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CD800u);  // 001E30FC mov ecx, [0x008CD800]
    Push(c, 0x1u);  // 001E3102 push 0x01
    Push(c, 0x3F800000u);  // 001E3104 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 001E3109 push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 001E310E push 0x3F800000
    Push(c, c.eax);  // 001E3113 push eax
    Push(c, c.ecx);  // 001E3114 push ecx
    Push(c, 0x9334428u);  // 001E3115 push 0x9334428
    Push(c, c.esi);  // 001E311A push esi
    CallAt(c, R32(0x9225E4u), 0x001E3121);  // 001E311B call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 001E3121 add esp, 0x1C
    c.ecx = c.esp;  // 001E3124 mov ecx, esp
    W32(c.esp + 0x74u, c.esp);  // 001E3126 mov [esp+0x74], esp
    Push(c, 0x922E90u);  // 001E312A push 0x922E90
    CallAt(c, 0x0011D5E0, 0x001E3134);  // 001E312F call 0x0011D5E0
    Push(c, 0x0u);  // 001E3134 push 0x00
    c.eax = 0x9334428u;  // 001E3136 mov eax, 0x9334428
    Push(c, c.eax);  // 001E313B push eax
    Push(c, c.ecx);  // 001E313C push ecx
    c.eax = c.esp;  // 001E313D mov eax, esp
    c.edx = c.esp + 0x80u;  // 001E313F lea edx, [esp+0x80]
    W32(c.esp + 0x30u, c.esp);  // 001E3146 mov [esp+0x30], esp
    Push(c, c.edx);  // 001E314A push edx
    W32(c.eax, c.esi);  // 001E314B mov [eax], esi
    CallAt(c, 0x001ADA20, 0x001E3152);  // 001E314D call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 001E3152 add esp, 0x14
    c.ecx = c.esp + 0x70u;  // 001E3155 lea ecx, [esp+0x70]
    CallAt(c, 0x0011D640, 0x001E315E);  // 001E3159 call 0x0011D640
    Push(c, c.esi);  // 001E315E push esi
    c.eax = c.esp + 0x30u;  // 001E315F lea eax, [esp+0x30]
    Push(c, c.eax);  // 001E3163 push eax
    CallAt(c, R32(0x922BA0u), 0x001E316A);  // 001E3164 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 001E316A mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 001E316C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x40u, c.ecx);  // 001E3174 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 001E3178 mov edx, [eax+0x04]
    W32(c.esp + 0x44u, c.edx);  // 001E317B mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 001E317F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 001E3182 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001E3186 push ecx
    c.edx = c.esp + 0x2Cu;  // 001E3187 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001E318B push edx
    W32(c.esp + 0x50u, c.eax);  // 001E318C mov [esp+0x50], eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001E3190 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001E3196 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001E319C movss [esp+0x38], xmm0
    CallAt(c, R32(0x922290u), 0x001E31A8);  // 001E31A2 call [0x00922290]
    c.eax = R32(c.esp + 0x30u);  // 001E31A8 mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x7FA488u));  // 001E31AC movss xmm0, dword ptr [0x007FA488]
    c.ecx = R32(c.esp + 0x34u);  // 001E31B4 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 001E31B8 mov edx, [esp+0x38]
    W32(c.esp + 0x3Cu, c.eax);  // 001E31BC mov [esp+0x3C], eax
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 001E31C0 movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001E31C6 mulss xmm1, xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 001E31CA movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.ecx);  // 001E31D0 mov [esp+0x40], ecx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 001E31D4 movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001E31DA mulss xmm1, xmm0
    W32(c.esp + 0x44u, c.edx);  // 001E31DE mov [esp+0x44], edx
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 001E31E2 movss [esp+0x40], xmm1
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 001E31E8 movss xmm1, dword ptr [esp+0x44]
    c.esp = c.esp + 0x10u;  // 001E31EE add esp, 0x10
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001E31F1 mulss xmm1, xmm0
    Push(c, 0x0u);  // 001E31F5 push 0x00
    c.ecx = c.esp + 0x18u;  // 001E31F7 lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 001E31FB movss [esp+0x38], xmm1
    CallAt(c, 0x0011D5D0, 0x001E3206);  // 001E3201 call 0x0011D5D0
    Push(c, 0x0u);  // 001E3206 push 0x00
    c.ecx = c.esp + 0x14u;  // 001E3208 lea ecx, [esp+0x14]
    W32(c.esp + 0x68u, 0x1u);  // 001E320C mov dword ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D5D0, 0x001E3219);  // 001E3214 call 0x0011D5D0
    Push(c, c.esi);  // 001E3219 push esi
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 001E321A mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x922D30u), 0x001E3225);  // 001E321F call [0x00922D30]
    c.esp = c.esp + 0x4u;  // 001E3225 add esp, 0x04
    if (c.eax == 0x33C678u) goto loc_001E3244;  // 001E322D jz 0x001E3244
    if (c.eax == 0x371A54u) goto loc_001E3244;  // 001E3234 jz 0x001E3244
    if (c.eax != 0x8D298057u) goto loc_001E3260;  // 001E323B jnz 0x001E3260
    Push(c, 0x826F20u);  // 001E323D push 0x826F20
    goto loc_001E3249;  // 001E3242 jmp 0x001E3249
loc_001E3244:
    Push(c, 0x826F0Cu);  // 001E3244 push 0x826F0C
loc_001E3249:
    c.ecx = c.esp + 0x18u;  // 001E3249 lea ecx, [esp+0x18]
    CallAt(c, 0x0011DD20, 0x001E3252);  // 001E324D call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 001E3252 lea ecx, [esp+0x10]
    Push(c, 0x826F00u);  // 001E3256 push 0x826F00
    CallAt(c, 0x0011DD20, 0x001E3260);  // 001E325B call 0x0011DD20
loc_001E3260:
    Push(c, c.esi);  // 001E3260 push esi
    CallAt(c, 0x0011DB20, 0x001E3266);  // 001E3261 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001E3266 add esp, 0x04
    if (c.eax == 0) {  // 001E326B jnz 0x001E3272
        c.eax = 0x922E94u;  // 001E326D mov eax, 0x922E94
    }
    Push(c, 0x142A3D9Eu);  // 001E3272 push 0x142A3D9E
    c.ecx = c.eax;  // 001E3277 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001E327E);  // 001E3279 call 0x00458DA0
    Push(c, c.eax);  // 001E327E push eax
    CallAt(c, R32(0x922494u), 0x001E3285);  // 001E327F call [0x00922494]
    c.edi = c.eax;  // 001E3285 mov edi, eax
    c.eax = c.esp + 0x54u;  // 001E3287 lea eax, [esp+0x54]
    Push(c, c.esi);  // 001E328B push esi
    Push(c, c.eax);  // 001E328C push eax
    CallAt(c, R32(0x922B20u), 0x001E3293);  // 001E328D call [0x00922B20]
    c.ecx = R32(c.eax);  // 001E3293 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001E3295 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001E3298 mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 001E329B mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 001E329F movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x38u));  // 001E32A5 addss xmm2, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 001E32AB add esp, 0x0C
    W32(c.esp + 0x24u, c.edx);  // 001E32AE mov [esp+0x24], edx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 001E32B2 movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x30u));  // 001E32B8 addss xmm1, [esp+0x30]
    W32(c.esp + 0x28u, c.eax);  // 001E32BE mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001E32C2 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 001E32C8 addss xmm0, [esp+0x34]
    Push(c, 0x839E8Cu);  // 001E32CE push 0x839E8C
    c.ecx = c.esp + 0x20u;  // 001E32D3 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 001E32D7 movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 001E32DD movss [esp+0x4C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001E32E3 movss [esp+0x50], xmm0
    CallAt(c, 0x0011EB50, 0x001E32EE);  // 001E32E9 call 0x0011EB50
    Push(c, c.edi);  // 001E32EE push edi
    c.ecx = c.esp + 0x3Cu;  // 001E32EF lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001E32F3 push ecx
    c.edx = c.esp + 0x1Cu;  // 001E32F4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001E32F8 push edx
    c.eax = c.esp + 0x50u;  // 001E32F9 lea eax, [esp+0x50]
    Push(c, c.eax);  // 001E32FD push eax
    c.ecx = c.esp + 0x2Cu;  // 001E32FE lea ecx, [esp+0x2C]
    SetLow8(c.ebx, 0x3u);  // 001E3302 mov bl, 0x03
    Push(c, c.ecx);  // 001E3304 push ecx
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 001E3305 mov byte ptr [esp+0x78], bl
    CallAt(c, R32(0x922304u), 0x001E330F);  // 001E3309 call [0x00922304]
    c.edx = c.esp + 0x64u;  // 001E330F lea edx, [esp+0x64]
    Push(c, c.esi);  // 001E3313 push esi
    Push(c, c.edx);  // 001E3314 push edx
    c.edi = c.eax;  // 001E3315 mov edi, eax
    CallAt(c, R32(0x922BA0u), 0x001E331D);  // 001E3317 call [0x00922BA0]
    c.edx = R32(c.eax);  // 001E331D mov edx, [eax]
    c.esp = c.esp + 0x10u;  // 001E331F add esp, 0x10
    c.ecx = c.esp;  // 001E3322 mov ecx, esp
    W32(c.ecx, c.edx);  // 001E3324 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 001E3326 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001E3329 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 001E332C mov [ecx+0x04], edx
    Push(c, c.edi);  // 001E332F push edi
    W32(c.ecx + 0x8u, c.eax);  // 001E3330 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x001E3339);  // 001E3333 call [0x00922BA4]
    Push(c, 0xAD76F051u);  // 001E3339 push 0xAD76F051
    Push(c, c.edi);  // 001E333E push edi
    CallAt(c, R32(0x922584u), 0x001E3345);  // 001E333F call [0x00922584]
    Push(c, 0x0u);  // 001E3345 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 001E3347 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001E334B push ecx
    Push(c, c.edi);  // 001E334C push edi
    CallAt(c, R32(0x922548u), 0x001E3353);  // 001E334D call [0x00922548]
    Push(c, c.esi);  // 001E3353 push esi
    CallAt(c, R32(0x922C58u), 0x001E335A);  // 001E3354 call [0x00922C58]
    x87_push(c, double(F(0x922EACu)));  // 001E335A fld [0x00922EAC]
    c.esp = c.esp + 0x28u;  // 001E3360 add esp, 0x28
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001E3363 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001E3365 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001E3367 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 001E3369 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001E336D jnp 0x001E3389
        Push(c, c.esi);  // 001E336F push esi
        CallAt(c, R32(0x922C58u), 0x001E3376);  // 001E3370 call [0x00922C58]
        FstpF(c, c.esp + 0x74u);  // 001E3376 fstp [esp+0x74]
        c.edx = R32(c.esp + 0x74u);  // 001E337A mov edx, [esp+0x74]
        Push(c, c.edx);  // 001E337E push edx
        Push(c, c.edi);  // 001E337F push edi
        CallAt(c, R32(0x9225A4u), 0x001E3386);  // 001E3380 call [0x009225A4]
        c.esp = c.esp + 0xCu;  // 001E3386 add esp, 0x0C
    }
    Push(c, c.esi);  // 001E3389 push esi
    CallAt(c, R32(0x922D30u), 0x001E3390);  // 001E338A call [0x00922D30]
    Push(c, c.eax);  // 001E3390 push eax
    c.eax = c.esp + 0x20u;  // 001E3391 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001E3395 push eax
    CallAt(c, 0x0011F960, 0x001E339B);  // 001E3396 call 0x0011F960
    c.esp = c.esp + 0xCu;  // 001E339B add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 001E339E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001E33A2 push ecx
    c.edx = c.esp + 0x70u;  // 001E33A3 lea edx, [esp+0x70]
    Push(c, c.edx);  // 001E33A7 push edx
    Push(c, c.ecx);  // 001E33A8 push ecx
    c.eax = c.esp;  // 001E33A9 mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 001E33AB mov [esp+0x7C], esp
    Push(c, 0x1B8B50u);  // 001E33AF push 0x1B8B50
    Push(c, 0x0u);  // 001E33B4 push 0x00
    Push(c, 0x0u);  // 001E33B6 push 0x00
    Push(c, 0x0u);  // 001E33B8 push 0x00
    Push(c, 0x0u);  // 001E33BA push 0x00
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 001E33BC mov byte ptr [esp+0x84], 0x04
    W32(c.eax, c.edi);  // 001E33C4 mov [eax], edi
    CallAt(c, 0x0017AFA0, 0x001E33CB);  // 001E33C6 call 0x0017AFA0
    Push(c, c.esi);  // 001E33CB push esi
    CallAt(c, R32(0x922D38u), 0x001E33D2);  // 001E33CC call [0x00922D38]
    Push(c, c.eax);  // 001E33D2 push eax
    Push(c, c.esi);  // 001E33D3 push esi
    CallAt(c, R32(0x922D34u), 0x001E33DA);  // 001E33D4 call [0x00922D34]
    Push(c, c.edi);  // 001E33DA push edi
    Push(c, c.esi);  // 001E33DB push esi
    CallAt(c, R32(0x92272Cu), 0x001E33E2);  // 001E33DC call [0x0092272C]
    c.esp = c.esp + 0x34u;  // 001E33E2 add esp, 0x34
    c.ecx = c.esp + 0x18u;  // 001E33E5 lea ecx, [esp+0x18]
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 001E33E9 mov byte ptr [esp+0x64], bl
    CallAt(c, 0x0011D640, 0x001E33F2);  // 001E33ED call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 001E33F2 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 001E33F6 mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011D640, 0x001E3400);  // 001E33FB call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 001E3400 lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 001E3404 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x001E340E);  // 001E3409 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 001E340E lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, c.ebp);  // 001E3412 mov [esp+0x64], ebp
    CallAt(c, 0x0011D640, 0x001E341B);  // 001E3416 call 0x0011D640
    c.ecx = R32(c.esp + 0x5Cu);  // 001E341B mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 001E341F pop edi
    c.esi = Pop(c);  // 001E3420 pop esi
    c.ebp = Pop(c);  // 001E3421 pop ebp
    W32(c.fs_base, c.ecx);  // 001E3422 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E3429 pop ebx
    c.esp = c.esp + 0x58u;  // 001E342A add esp, 0x58
    return Ret(c);  // 001E342D ret
}

// G_KillEntityOutright (00225B30)
// kills the entity through its die callback (+0x344, table 0x008da88c): health + 1 damage from the world entity, at
// its origin (+0x140), direction {0, 0, 1}, its health then -1; the direction in the game's frame
void G_KillEntityOutright(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00225B30 sub esp, 0x0C
    Push(c, c.esi);  // 00225B33 push esi
    c.esi = R32(c.ecx + 0x344u);  // 00225B34 mov esi, [ecx+0x344]
    if (c.esi != 0) {  // 00225B3C jz 0x00225B96
        c.eax = R32(c.ecx + 0x350u);  // 00225B3E mov eax, [ecx+0x350]
        c.xmm[0] = X86Xmm{};  // 00225B44 xorps xmm0, xmm0
        Push(c, c.edi);  // 00225B47 push edi
        Push(c, 0x0u);  // 00225B48 push 0x00
        c.edi = c.esp + 0xCu;  // 00225B4A lea edi, [esp+0x0C]
        Push(c, c.edi);  // 00225B4E push edi
        c.edx = c.eax + 0x1u;  // 00225B4F lea edx, [eax+0x01]
        c.edi = c.ecx + 0x140u;  // 00225B52 lea edi, [ecx+0x140]
        Push(c, c.edi);  // 00225B58 push edi
        c.eax = c.eax - c.edx;  // 00225B59 sub eax, edx
        Push(c, 0x0u);  // 00225B5B push 0x00
        W32(c.ecx + 0x350u, c.eax);  // 00225B5D mov [ecx+0x350], eax
        c.eax = R32(0x95F534u);  // 00225B63 mov eax, [0x0095F534]
        c.eax = R32(c.eax + 0x4u);  // 00225B68 mov eax, [eax+0x04]
        Push(c, 0x0u);  // 00225B6B push 0x00
        Push(c, c.edx);  // 00225B6D push edx
        Push(c, c.eax);  // 00225B6E push eax
        Push(c, c.eax);  // 00225B6F push eax
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00225B70 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00225B76 movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 00225B7C movss xmm0, dword ptr [0x0083EB20]
        Push(c, c.ecx);  // 00225B84 push ecx
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00225B85 movss [esp+0x34], xmm0
        CallAt(c, R32(c.esi * 4 + 0x8DA88Cu), 0x00225B92);  // 00225B8B call [esi*4+0x8DA88C]
        c.esp = c.esp + 0x24u;  // 00225B92 add esp, 0x24
        c.edi = Pop(c);  // 00225B95 pop edi
    }
    c.esi = Pop(c);  // 00225B96 pop esi
    c.esp = c.esp + 0xCu;  // 00225B97 add esp, 0x0C
    return Ret(c);  // 00225B9A ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0011C170) { decomp::exact::Scr_GetEntObjectOrEmpty(ctx); }
DECOMP_FUNC(001E2E10) { decomp::exact::BroScr_BipodGunner(ctx); }
DECOMP_FUNC(00225B30) { decomp::exact::G_KillEntityOutright(ctx); }
