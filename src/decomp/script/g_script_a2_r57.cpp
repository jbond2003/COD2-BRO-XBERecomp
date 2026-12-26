// script / g_script, agent 2 round 57: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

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

// BroScr_SetupSpawnedAi (001E0C90): (a spawned soldier) script function: his spawner's key fields put on him: idle pose and tank squish threads, auto and MG42 targets, grenades, accuracy by g_gameskill for the axis, sight range, starting and drop health, favourite enemy, script_battle, turret and balcony node
void BroScr_SetupSpawnedAi(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001E0C90 push 0xFFFFFFFF
    Push(c, 0x371FEDu);  // 001E0C92 push 0x371FED
    c.eax = R32(c.fs_base);  // 001E0C97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E0C9D push eax
    W32(c.fs_base, c.esp);  // 001E0C9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 001E0CA5 sub esp, 0x24
    Push(c, c.ebx);  // 001E0CA8 push ebx
    Push(c, c.ebp);  // 001E0CA9 push ebp
    Push(c, c.esi);  // 001E0CAA push esi
    c.ebx = 0u;  // 001E0CAB xor ebx, ebx
    Push(c, c.edi);  // 001E0CAD push edi
    W32(c.esp + 0x14u, c.ebx);  // 001E0CAE mov [esp+0x14], ebx
    c.esi = R32(c.esp + 0x48u);  // 001E0CB2 mov esi, [esp+0x48]
    Push(c, c.ecx);  // 001E0CB6 push ecx
    c.eax = c.esp;  // 001E0CB7 mov eax, esp
    W32(c.eax, c.esi);  // 001E0CB9 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001E0CBB lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E0CBF mov [esp+0x28], esp
    Push(c, c.eax);  // 001E0CC3 push eax
    W32(c.esp + 0x44u, c.ebx);  // 001E0CC4 mov [esp+0x44], ebx
    CallAt(c, 0x0018ED50, 0x001E0CCD);  // 001E0CC8 call 0x0018ED50
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001E0CCD mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E0CCF add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001E0D08;  // 001E0CD4 jz 0x001E0D08
    Push(c, 0xCu);  // 001E0CD6 push 0x0C
    CallAt(c, R32(0x922928u), 0x001E0CDE);  // 001E0CD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E0CDE add esp, 0x04
    if (c.eax != c.ebx) {  // 001E0CE3 jz 0x001E0CF7
        W32(c.eax, 0x7F5BA0u);  // 001E0CE5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x19A200u);  // 001E0CEB mov dword ptr [eax+0x04], 0x19A200
        W32(c.eax + 0x8u, c.esi);  // 001E0CF2 mov [eax+0x08], esi
        goto loc_001E0CF9;  // 001E0CF5 jmp 0x001E0CF9
    }
    c.eax = 0u;  // 001E0CF7 xor eax, eax
loc_001E0CF9:
    Push(c, c.ebx);  // 001E0CF9 push ebx
    Push(c, c.eax);  // 001E0CFA push eax
    Push(c, c.esi);  // 001E0CFB push esi
    Push(c, c.ebx);  // 001E0CFC push ebx
    Push(c, c.ebx);  // 001E0CFD push ebx
    Push(c, c.ebx);  // 001E0CFE push ebx
    CallAt(c, R32(0x92216Cu), 0x001E0D05);  // 001E0CFF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001E0D05 add esp, 0x18
loc_001E0D08:
    Push(c, c.ecx);  // 001E0D08 push ecx
    c.eax = c.esp;  // 001E0D09 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001E0D0B lea ecx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E0D0F mov [esp+0x28], esp
    Push(c, c.ecx);  // 001E0D13 push ecx
    W32(c.eax, c.esi);  // 001E0D14 mov [eax], esi
    CallAt(c, 0x00194C50, 0x001E0D1B);  // 001E0D16 call 0x00194C50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E0D1B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E0D1D add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001E0D56;  // 001E0D22 jz 0x001E0D56
    Push(c, 0xCu);  // 001E0D24 push 0x0C
    CallAt(c, R32(0x922928u), 0x001E0D2C);  // 001E0D26 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E0D2C add esp, 0x04
    if (c.eax != c.ebx) {  // 001E0D31 jz 0x001E0D45
        W32(c.eax, 0x7F5BA0u);  // 001E0D33 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1816C0u);  // 001E0D39 mov dword ptr [eax+0x04], 0x1816C0
        W32(c.eax + 0x8u, c.esi);  // 001E0D40 mov [eax+0x08], esi
        goto loc_001E0D47;  // 001E0D43 jmp 0x001E0D47
    }
    c.eax = 0u;  // 001E0D45 xor eax, eax
loc_001E0D47:
    Push(c, c.ebx);  // 001E0D47 push ebx
    Push(c, c.eax);  // 001E0D48 push eax
    Push(c, c.esi);  // 001E0D49 push esi
    Push(c, c.ebx);  // 001E0D4A push ebx
    Push(c, c.ebx);  // 001E0D4B push ebx
    Push(c, c.ebx);  // 001E0D4C push ebx
    CallAt(c, R32(0x92216Cu), 0x001E0D53);  // 001E0D4D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001E0D53 add esp, 0x18
loc_001E0D56:
    c.edx = c.esp + 0x24u;  // 001E0D56 lea edx, [esp+0x24]
    Push(c, 0x7FF4E0u);  // 001E0D5A push 0x7FF4E0
    Push(c, c.edx);  // 001E0D5F push edx
    CallAt(c, 0x0011D890, 0x001E0D65);  // 001E0D60 call 0x0011D890
    c.eax = R32(c.eax);  // 001E0D65 mov eax, [eax]
    Push(c, c.eax);  // 001E0D67 push eax
    c.eax = R32(c.esp + 0x50u);  // 001E0D68 mov eax, [esp+0x50]
    Push(c, 0xCE270885u);  // 001E0D6C push 0xCE270885
    Push(c, c.eax);  // 001E0D71 push eax
    CallAt(c, R32(0x9221BCu), 0x001E0D78);  // 001E0D72 call [0x009221BC]
    Push(c, 0x3D4CCCCDu);  // 001E0D78 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x001E0D82);  // 001E0D7D call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 001E0D82 add esp, 0x14
    c.eax = c.esp;  // 001E0D85 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001E0D87 lea ecx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E0D8B mov [esp+0x28], esp
    Push(c, c.ecx);  // 001E0D8F push ecx
    W32(c.eax, c.esi);  // 001E0D90 mov [eax], esi
    CallAt(c, 0x00193E70, 0x001E0D97);  // 001E0D92 call 0x00193E70
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001E0D97 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E0D99 add esp, 0x08
    ua = (c.eax & 0xFF);
    c.ebp = 0x1u;  // 001E0D9E mov ebp, 0x01
    if (ua != 0) {  // 001E0DA3 jz 0x001E0DE3
        Push(c, c.esi);  // 001E0DA5 push esi
        CallAt(c, 0x0011DB20, 0x001E0DAB);  // 001E0DA6 call 0x0011DB20
        c.edi = c.eax;  // 001E0DAB mov edi, eax
        c.esp = c.esp + 0x4u;  // 001E0DAD add esp, 0x04
        if (c.edi == c.ebx) {  // 001E0DB2 jnz 0x001E0DB9
            c.edi = 0x922E94u;  // 001E0DB4 mov edi, 0x922E94
        }
        Push(c, 0x4A3B5A6Cu);  // 001E0DB9 push 0x4A3B5A6C
        c.ecx = c.edi;  // 001E0DBE mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001E0DC5);  // 001E0DC0 call 0x0011DB70
        if (c.eax == c.ebx) {  // 001E0DC7 jnz 0x001E0DDB
            c.eax = R32(0x922EC0u);  // 001E0DC9 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001E0DCE push eax
            Push(c, 0x4A3B5A6Cu);  // 001E0DCF push 0x4A3B5A6C
            c.ecx = c.edi;  // 001E0DD4 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001E0DDB);  // 001E0DD6 call 0x0011EA10
        }
        ua = R32(c.eax); ub = c.ebp;
        W32(c.esp + 0x18u, c.ebp);  // 001E0DDD mov [esp+0x18], ebp
        if (ua == ub) goto loc_001E0DE7;  // 001E0DE1 jz 0x001E0DE7
    }
    W32(c.esp + 0x18u, c.ebx);  // 001E0DE3 mov [esp+0x18], ebx
loc_001E0DE7:
    c.edx = c.esp + 0x1Cu;  // 001E0DE7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001E0DEB push edx
    c.ecx = c.esp + 0x4Cu;  // 001E0DEC lea ecx, [esp+0x4C]
    CallAt(c, 0x0011B2D0, 0x001E0DF5);  // 001E0DF0 call 0x0011B2D0
    Push(c, 0x832084u);  // 001E0DF5 push 0x832084
    Push(c, c.eax);  // 001E0DFA push eax
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 001E0DFB mov byte ptr [esp+0x44], 0x01
    W32(c.esp + 0x1Cu, c.ebp);  // 001E0E00 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D7C0, 0x001E0E09);  // 001E0E04 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E0E09 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001E0E0E jz 0x001E0E26
        Push(c, c.ecx);  // 001E0E10 push ecx
        c.eax = c.esp;  // 001E0E11 mov eax, esp
        W32(c.eax, c.esi);  // 001E0E13 mov [eax], esi
        c.eax = c.esp + 0x17u;  // 001E0E15 lea eax, [esp+0x17]
        W32(c.esp + 0x28u, c.esp);  // 001E0E19 mov [esp+0x28], esp
        Push(c, c.eax);  // 001E0E1D push eax
        CallAt(c, 0x00197EF0, 0x001E0E23);  // 001E0E1E call 0x00197EF0
        c.esp = c.esp + 0x8u;  // 001E0E23 add esp, 0x08
    }
    c.ecx = c.esp + 0x1Cu;  // 001E0E26 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.ebx);  // 001E0E2A mov [esp+0x3C], ebx
    W32(c.esp + 0x14u, c.ebx);  // 001E0E2E mov [esp+0x14], ebx
    CallAt(c, 0x0011D640, 0x001E0E37);  // 001E0E32 call 0x0011D640
    W32(c.esp + 0x28u, c.ebx);  // 001E0E37 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 001E0E3B mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 001E0E3F mov [esp+0x30], ebx
    c.eax = R32(c.esp + 0x4Cu);  // 001E0E43 mov eax, [esp+0x4C]
    ua = c.eax; ub = c.ebx;
    c.ebp = 0x2u;  // 001E0E49 mov ebp, 0x02
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 001E0E4E mov byte ptr [esp+0x3C], 0x02
    if (ua == ub) goto loc_001E100B;  // 001E0E53 jz 0x001E100B
    c.ecx = uint32_t(R16(c.eax + 0x2u));  // 001E0E59 movzx ecx, word ptr [eax+0x02]
    if (c.ecx <= 0x4u) goto loc_001E0F48;  // 001E0E60 jbe 0x001E0F48
    if (c.ecx <= c.ebx) goto loc_001E0F48;  // 001E0E68 jbe 0x001E0F48
    if (uint32_t(R8(c.eax + 0x6u)) != 0x61u) goto loc_001E0F48;  // 001E0E72 jnz 0x001E0F48
    if (c.ecx <= 0x1u) goto loc_001E0F48;  // 001E0E7B jbe 0x001E0F48
    if (uint32_t(R8(c.eax + 0x7u)) != 0x75u) goto loc_001E0F48;  // 001E0E85 jnz 0x001E0F48
    if (c.ecx <= c.ebp) goto loc_001E0F48;  // 001E0E8D jbe 0x001E0F48
    if (uint32_t(R8(c.eax + 0x8u)) != 0x74u) goto loc_001E0F48;  // 001E0E97 jnz 0x001E0F48
    Push(c, 0x3u);  // 001E0E9D push 0x03
    c.ecx = c.esp + 0x50u;  // 001E0E9F lea ecx, [esp+0x50]
    CallAt(c, 0x0011C0C0, 0x001E0EA8);  // 001E0EA3 call 0x0011C0C0
    if ((c.eax & 0xFF) != 0x6Fu) goto loc_001E0F48;  // 001E0EAA jnz 0x001E0F48
    Push(c, c.ebx);  // 001E0EB0 push ebx
    c.ecx = c.esp + 0x2Cu;  // 001E0EB1 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001E0EB5 push ecx
    c.eax = 0xEE2890D4u;  // 001E0EB6 mov eax, 0xEE2890D4
    Push(c, c.eax);  // 001E0EBB push eax
    c.edx = c.esp + 0x58u;  // 001E0EBC lea edx, [esp+0x58]
    Push(c, c.edx);  // 001E0EC0 push edx
    CallAt(c, 0x0011F5D0, 0x001E0EC6);  // 001E0EC1 call 0x0011F5D0
    c.eax = R32(c.esp + 0x40u);  // 001E0EC6 mov eax, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 001E0ECA add esp, 0x10
    if (c.eax == c.ebx) goto loc_001E0EF3;  // 001E0ECF jz 0x001E0EF3
    c.eax = c.esp + 0x1Cu;  // 001E0ED1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001E0ED5 push eax
    Push(c, c.ebx);  // 001E0ED6 push ebx
    c.ecx = c.esp + 0x30u;  // 001E0ED7 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CB70, 0x001E0EE0);  // 001E0EDB call 0x0045CB70
    c.ecx = c.eax;  // 001E0EE0 mov ecx, eax
    CallAt(c, 0x00119EF0, 0x001E0EE7);  // 001E0EE2 call 0x00119EF0
    ua = R32(c.eax); ub = c.ebx;
    W32(c.esp + 0x14u, c.ebp);  // 001E0EE9 mov [esp+0x14], ebp
    if (ua == ub) goto loc_001E0EF3;  // 001E0EED jz 0x001E0EF3
    SetLow8(c.ebx, 0x1u);  // 001E0EEF mov bl, 0x01
    goto loc_001E0EF5;  // 001E0EF1 jmp 0x001E0EF5
loc_001E0EF3:
    SetLow8(c.ebx, 0u);  // 001E0EF3 xor bl, bl
loc_001E0EF5:
    if ((uint32_t(R8(c.esp + 0x14u)) & 0x2u) != 0) {  // 001E0EFA jz 0x001E0F10
        c.eax = R32(c.esp + 0x14u);  // 001E0EFC mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFDu;  // 001E0F00 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x1Cu;  // 001E0F03 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.eax);  // 001E0F07 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x001E0F10);  // 001E0F0B call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_001E0F48;  // 001E0F12 jz 0x001E0F48
    c.ecx = c.esp + 0x1Cu;  // 001E0F14 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001E0F18 push ecx
    Push(c, 0x0u);  // 001E0F19 push 0x00
    c.ecx = c.esp + 0x30u;  // 001E0F1B lea ecx, [esp+0x30]
    CallAt(c, 0x0045CB70, 0x001E0F24);  // 001E0F1F call 0x0045CB70
    c.ecx = c.eax;  // 001E0F24 mov ecx, eax
    CallAt(c, 0x00119EF0, 0x001E0F2B);  // 001E0F26 call 0x00119EF0
    Push(c, c.eax);  // 001E0F2B push eax
    c.ecx = c.esp + 0x50u;  // 001E0F2C lea ecx, [esp+0x50]
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 001E0F30 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D600, 0x001E0F3A);  // 001E0F35 call 0x0011D600
    c.ecx = c.esp + 0x1Cu;  // 001E0F3A lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 001E0F3E mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x001E0F48);  // 001E0F43 call 0x0011D640
loc_001E0F48:
    c.edx = c.esp + 0x4Cu;  // 001E0F48 lea edx, [esp+0x4C]
    Push(c, 0x7F49A8u);  // 001E0F4C push 0x7F49A8
    Push(c, c.edx);  // 001E0F51 push edx
    CallAt(c, 0x0011D7C0, 0x001E0F57);  // 001E0F52 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E0F57 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001E0FA0;  // 001E0F5C jnz 0x001E0FA0
    c.eax = c.esp + 0x4Cu;  // 001E0F5E lea eax, [esp+0x4C]
    Push(c, 0x824E44u);  // 001E0F62 push 0x824E44
    Push(c, c.eax);  // 001E0F67 push eax
    CallAt(c, 0x0011D7C0, 0x001E0F6D);  // 001E0F68 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E0F6D add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001E0FA0;  // 001E0F72 jnz 0x001E0FA0
    c.ecx = c.esp + 0x4Cu;  // 001E0F74 lea ecx, [esp+0x4C]
    Push(c, 0x81351Cu);  // 001E0F78 push 0x81351C
    Push(c, c.ecx);  // 001E0F7D push ecx
    CallAt(c, 0x0011D7C0, 0x001E0F83);  // 001E0F7E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E0F83 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001E0FA0;  // 001E0F88 jnz 0x001E0FA0
    c.edx = c.esp + 0x4Cu;  // 001E0F8A lea edx, [esp+0x4C]
    Push(c, 0x826EACu);  // 001E0F8E push 0x826EAC
    Push(c, c.edx);  // 001E0F93 push edx
    CallAt(c, 0x0011D7C0, 0x001E0F99);  // 001E0F94 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E0F99 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001E0FA8;  // 001E0F9E jz 0x001E0FA8
loc_001E0FA0:
    W32(c.esp + 0x18u, 0x1u);  // 001E0FA0 mov dword ptr [esp+0x18], 0x01
loc_001E0FA8:
    c.eax = c.esp + 0x4Cu;  // 001E0FA8 lea eax, [esp+0x4C]
    Push(c, 0x826E94u);  // 001E0FAC push 0x826E94
    Push(c, c.eax);  // 001E0FB1 push eax
    CallAt(c, 0x0011D7C0, 0x001E0FB7);  // 001E0FB2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E0FB7 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001E0FBC jz 0x001E1009
        Push(c, 0x826E94u);  // 001E0FBE push 0x826E94
        c.ecx = c.esp + 0x20u;  // 001E0FC3 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x001E0FCC);  // 001E0FC7 call 0x0011EB50
        Push(c, c.ecx);  // 001E0FCC push ecx
        c.edx = c.esp + 0x20u;  // 001E0FCD lea edx, [esp+0x20]
        c.ecx = c.esp;  // 001E0FD1 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 001E0FD3 mov [esp+0x28], esp
        Push(c, c.edx);  // 001E0FD7 push edx
        W8(c.esp + 0x44u, uint8_t(0x4u));  // 001E0FD8 mov byte ptr [esp+0x44], 0x04
        CallAt(c, 0x0011D5E0, 0x001E0FE2);  // 001E0FDD call 0x0011D5E0
        Push(c, c.esi);  // 001E0FE2 push esi
        CallAt(c, R32(0x922B54u), 0x001E0FE9);  // 001E0FE3 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 001E0FE9 add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 001E0FEC lea ecx, [esp+0x1C]
        W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 001E0FF0 mov byte ptr [esp+0x3C], 0x02
        CallAt(c, 0x0011D640, 0x001E0FFA);  // 001E0FF5 call 0x0011D640
        Push(c, 0x47AFC800u);  // 001E0FFA push 0x47AFC800
        Push(c, c.esi);  // 001E0FFF push esi
        CallAt(c, R32(0x922C8Cu), 0x001E1006);  // 001E1000 call [0x00922C8C]
        c.esp = c.esp + 0x8u;  // 001E1006 add esp, 0x08
    }
    c.ebx = 0u;  // 001E1009 xor ebx, ebx
loc_001E100B:
    Push(c, c.ecx);  // 001E100B push ecx
    c.eax = c.esp;  // 001E100C mov eax, esp
    W32(c.eax, c.esi);  // 001E100E mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001E1010 lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E1014 mov [esp+0x28], esp
    Push(c, c.eax);  // 001E1018 push eax
    CallAt(c, 0x00190AD0, 0x001E101E);  // 001E1019 call 0x00190AD0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E101E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E1020 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E1025 jz 0x001E105C
        Push(c, c.esi);  // 001E1027 push esi
        CallAt(c, 0x0011DB20, 0x001E102D);  // 001E1028 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001E102D add esp, 0x04
        if (c.eax == c.ebx) {  // 001E1032 jnz 0x001E1039
            c.eax = 0x922E94u;  // 001E1034 mov eax, 0x922E94
        }
        Push(c, 0xC4D3FA0u);  // 001E1039 push 0xC4D3FA0
        c.ecx = c.eax;  // 001E103E mov ecx, eax
        CallAt(c, 0x00458DA0, 0x001E1045);  // 001E1040 call 0x00458DA0
        Push(c, c.ecx);  // 001E1045 push ecx
        c.ecx = c.esp;  // 001E1046 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 001E1048 mov [esp+0x28], esp
        Push(c, c.eax);  // 001E104C push eax
        CallAt(c, 0x0011D5E0, 0x001E1052);  // 001E104D call 0x0011D5E0
        Push(c, c.esi);  // 001E1052 push esi
        CallAt(c, R32(0x922B54u), 0x001E1059);  // 001E1053 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 001E1059 add esp, 0x08
    }
    Push(c, c.ecx);  // 001E105C push ecx
    c.eax = c.esp;  // 001E105D mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001E105F lea ecx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E1063 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001E1067 push ecx
    W32(c.eax, c.esi);  // 001E1068 mov [eax], esi
    CallAt(c, 0x00191C10, 0x001E106F);  // 001E106A call 0x00191C10
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E106F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E1071 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E1076 jz 0x001E108C
        Push(c, c.ecx);  // 001E1078 push ecx
        c.eax = c.esp;  // 001E1079 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001E107B mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001E107F mov [eax], esi
        CallAt(c, 0x001929D0, 0x001E1086);  // 001E1081 call 0x001929D0
        c.esp = c.esp + 0x4u;  // 001E1086 add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 001E1089 mov byte ptr [eax], 0x01
    }
    Push(c, c.esi);  // 001E108C push esi
    CallAt(c, 0x0011DB20, 0x001E1092);  // 001E108D call 0x0011DB20
    c.edi = c.eax;  // 001E1092 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001E1094 add esp, 0x04
    if (c.edi == c.ebx) {  // 001E1099 jnz 0x001E10A0
        c.edi = 0x922E94u;  // 001E109B mov edi, 0x922E94
    }
    Push(c, 0xA287DC52u);  // 001E10A0 push 0xA287DC52
    c.ecx = c.edi;  // 001E10A5 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E10AC);  // 001E10A7 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001E10AE jnz 0x001E10CB
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001E10B0 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.edx & 0xFF)));  // 001E10B6 mov byte ptr [esp+0x1C], dl
        c.eax = R32(c.esp + 0x1Cu);  // 001E10BA mov eax, [esp+0x1C]
        Push(c, c.eax);  // 001E10BE push eax
        Push(c, 0xA287DC52u);  // 001E10BF push 0xA287DC52
        c.ecx = c.edi;  // 001E10C4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E10CB);  // 001E10C6 call 0x0011EA10
    }
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 001E10CB mov al, byte ptr [eax]
    if ((c.eax & 0xFF) != 0) {  // 001E10CF jz 0x001E10DE
        W32(c.esp + 0x18u, 0x1u);  // 001E10D1 mov dword ptr [esp+0x18], 0x01
        goto loc_001E124E;  // 001E10D9 jmp 0x001E124E
    }
    if (R32(c.esp + 0x18u) != c.ebx) goto loc_001E124E;  // 001E10E2 jnz 0x001E124E
    c.ecx = c.esp + 0x1Cu;  // 001E10E8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001E10EC push ecx
    c.ecx = c.esp + 0x4Cu;  // 001E10ED lea ecx, [esp+0x4C]
    CallAt(c, 0x0011B2D0, 0x001E10F6);  // 001E10F1 call 0x0011B2D0
    Push(c, 0x832084u);  // 001E10F6 push 0x832084
    Push(c, c.eax);  // 001E10FB push eax
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 001E10FC mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011D7C0, 0x001E1106);  // 001E1101 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E1106 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 001E1109 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001E110D mov bl, al
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 001E110F mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x001E1119);  // 001E1114 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001E111B jz 0x001E112C
        Push(c, 0x3F666666u);  // 001E111D push 0x3F666666
        Push(c, c.esi);  // 001E1122 push esi
        CallAt(c, R32(0x922D54u), 0x001E1129);  // 001E1123 call [0x00922D54]
        c.esp = c.esp + 0x8u;  // 001E1129 add esp, 0x08
    }
    c.edx = c.esp + 0x1Cu;  // 001E112C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001E1130 push edx
    c.ecx = c.esp + 0x4Cu;  // 001E1131 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011B2D0, 0x001E113A);  // 001E1135 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001E113A push 0x83208C
    Push(c, c.eax);  // 001E113F push eax
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 001E1140 mov byte ptr [esp+0x44], 0x06
    CallAt(c, 0x0011D7C0, 0x001E114A);  // 001E1145 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E114A add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 001E114D lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001E1151 mov bl, al
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 001E1153 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x001E115D);  // 001E1158 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001E1243;  // 001E115F jz 0x001E1243
    c.eax = c.esp + 0x20u;  // 001E1165 lea eax, [esp+0x20]
    Push(c, 0x832FECu);  // 001E1169 push 0x832FEC
    Push(c, c.eax);  // 001E116E push eax
    CallAt(c, 0x0011A6B0, 0x001E1174);  // 001E116F call 0x0011A6B0
    c.ebx = R32(c.esp + 0x1Cu);  // 001E1174 mov ebx, [esp+0x1C]
    Push(c, 0x8351BCu);  // 001E1178 push 0x8351BC
    c.ebx = c.ebx | 0x4u;  // 001E117D or ebx, 0x04
    Push(c, c.eax);  // 001E1180 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 001E1181 mov byte ptr [esp+0x4C], 0x07
    W32(c.esp + 0x24u, c.ebx);  // 001E1186 mov [esp+0x24], ebx
    CallAt(c, 0x0011D7C0, 0x001E118F);  // 001E118A call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 001E118F add esp, 0x10
    if ((c.eax & 0xFF) == 0) {  // 001E1194 jnz 0x001E11CB
        c.ecx = c.esp + 0x1Cu;  // 001E1196 lea ecx, [esp+0x1C]
        Push(c, 0x832FECu);  // 001E119A push 0x832FEC
        Push(c, c.ecx);  // 001E119F push ecx
        CallAt(c, 0x0011A6B0, 0x001E11A5);  // 001E11A0 call 0x0011A6B0
        Push(c, 0x8398E0u);  // 001E11A5 push 0x8398E0
        c.ebx = c.ebx | 0x8u;  // 001E11AA or ebx, 0x08
        Push(c, c.eax);  // 001E11AD push eax
        W32(c.esp + 0x4Cu, 0x8u);  // 001E11AE mov dword ptr [esp+0x4C], 0x08
        W32(c.esp + 0x24u, c.ebx);  // 001E11B6 mov [esp+0x24], ebx
        CallAt(c, 0x0011D7C0, 0x001E11BF);  // 001E11BA call 0x0011D7C0
        c.esp = c.esp + 0x10u;  // 001E11BF add esp, 0x10
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x0u));  // 001E11C4 mov byte ptr [esp+0x13], 0x00
        if (ua == 0) goto loc_001E11D0;  // 001E11C9 jz 0x001E11D0
    }
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 001E11CB mov byte ptr [esp+0x13], 0x01
loc_001E11D0:
    ua = (c.ebx & 0xFF); ub = 0x8u;
    W32(c.esp + 0x3Cu, 0x7u);  // 001E11D3 mov dword ptr [esp+0x3C], 0x07
    if ((ua & ub) != 0) {  // 001E11DB jz 0x001E11ED
        c.ebx = c.ebx & 0xFFFFFFF7u;  // 001E11DD and ebx, 0xFFFFFFF7
        c.ecx = c.esp + 0x1Cu;  // 001E11E0 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.ebx);  // 001E11E4 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x001E11ED);  // 001E11E8 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x3Cu, c.ebp);  // 001E11F0 mov [esp+0x3C], ebp
    if ((ua & ub) != 0) {  // 001E11F4 jz 0x001E1206
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 001E11F6 and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x20u;  // 001E11F9 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.ebx);  // 001E11FD mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x001E1206);  // 001E1201 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 001E1206 mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    Push(c, 0x3u);  // 001E120C push 0x03
    if (ua != 0) {  // 001E120E jz 0x001E1224
        CallAt(c, R32(0x92222Cu), 0x001E1216);  // 001E1210 call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 001E1216 add esp, 0x04
        if (c.eax == 0) goto loc_001E1234;  // 001E121B jz 0x001E1234
        Push(c, 0x3F000000u);  // 001E121D push 0x3F000000
        goto loc_001E1239;  // 001E1222 jmp 0x001E1239
    }
    CallAt(c, R32(0x92222Cu), 0x001E122A);  // 001E1224 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001E122A add esp, 0x04
    if (c.eax != 0) goto loc_001E1234;  // 001E122F jnz 0x001E1234
    Push(c, c.eax);  // 001E1231 push eax
    goto loc_001E1239;  // 001E1232 jmp 0x001E1239
loc_001E1234:
    Push(c, 0x3E4CCCCDu);  // 001E1234 push 0x3E4CCCCD
loc_001E1239:
    Push(c, c.esi);  // 001E1239 push esi
    CallAt(c, R32(0x922D54u), 0x001E1240);  // 001E123A call [0x00922D54]
    c.esp = c.esp + 0x8u;  // 001E1240 add esp, 0x08
loc_001E1243:
    Push(c, c.ebp);  // 001E1243 push ebp
    Push(c, c.esi);  // 001E1244 push esi
    CallAt(c, R32(0x922D24u), 0x001E124B);  // 001E1245 call [0x00922D24]
    c.esp = c.esp + 0x8u;  // 001E124B add esp, 0x08
loc_001E124E:
    Push(c, c.ecx);  // 001E124E push ecx
    c.eax = c.esp;  // 001E124F mov eax, esp
    c.edx = c.esp + 0x17u;  // 001E1251 lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E1255 mov [esp+0x28], esp
    Push(c, c.edx);  // 001E1259 push edx
    W32(c.eax, c.esi);  // 001E125A mov [eax], esi
    CallAt(c, 0x00197D00, 0x001E1261);  // 001E125C call 0x00197D00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E1261 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E1263 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E1268 jz 0x001E128B
        Push(c, c.ecx);  // 001E126A push ecx
        c.eax = c.esp;  // 001E126B mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001E126D mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001E1271 mov [eax], esi
        CallAt(c, 0x00197CB0, 0x001E1278);  // 001E1273 call 0x00197CB0
        c.eax = R32(c.eax);  // 001E1278 mov eax, [eax]
        c.ecx = c.eax;  // 001E127A mov ecx, eax
        Push(c, c.ecx);  // 001E127C push ecx
        Push(c, c.esi);  // 001E127D push esi
        W32(c.esp + 0x2Cu, c.eax);  // 001E127E mov [esp+0x2C], eax
        CallAt(c, R32(0x922D54u), 0x001E1288);  // 001E1282 call [0x00922D54]
        c.esp = c.esp + 0xCu;  // 001E1288 add esp, 0x0C
    }
    Push(c, c.ecx);  // 001E128B push ecx
    c.eax = c.esp;  // 001E128C mov eax, esp
    c.edx = c.esp + 0x17u;  // 001E128E lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E1292 mov [esp+0x28], esp
    Push(c, c.edx);  // 001E1296 push edx
    W32(c.eax, c.esi);  // 001E1297 mov [eax], esi
    CallAt(c, 0x001930F0, 0x001E129E);  // 001E1299 call 0x001930F0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E129E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E12A0 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E12A5 jz 0x001E12C8
        Push(c, c.ecx);  // 001E12A7 push ecx
        c.eax = c.esp;  // 001E12A8 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001E12AA mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001E12AE mov [eax], esi
        CallAt(c, 0x001930A0, 0x001E12B5);  // 001E12B0 call 0x001930A0
        LoadSS(c, 0, R32(c.eax));  // 001E12B5 movss xmm0, dword ptr [eax]
        c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001E12B9 cvttss2si eax, xmm0
        Push(c, c.eax);  // 001E12BD push eax
        Push(c, c.esi);  // 001E12BE push esi
        CallAt(c, R32(0x922D24u), 0x001E12C5);  // 001E12BF call [0x00922D24]
        c.esp = c.esp + 0xCu;  // 001E12C5 add esp, 0x0C
    }
    Push(c, c.ecx);  // 001E12C8 push ecx
    c.eax = c.esp;  // 001E12C9 mov eax, esp
    W32(c.eax, c.esi);  // 001E12CB mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001E12CD lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E12D1 mov [esp+0x28], esp
    Push(c, c.eax);  // 001E12D5 push eax
    CallAt(c, 0x00194ED0, 0x001E12DB);  // 001E12D6 call 0x00194ED0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E12DB mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E12DD add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E12E2 jz 0x001E1305
        Push(c, c.ecx);  // 001E12E4 push ecx
        c.eax = c.esp;  // 001E12E5 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001E12E7 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001E12EB mov [eax], esi
        CallAt(c, 0x00194E80, 0x001E12F2);  // 001E12ED call 0x00194E80
        c.ecx = R32(c.eax);  // 001E12F2 mov ecx, [eax]
        c.edx = c.ecx;  // 001E12F4 mov edx, ecx
        Push(c, c.edx);  // 001E12F6 push edx
        Push(c, c.esi);  // 001E12F7 push esi
        W32(c.esp + 0x2Cu, c.ecx);  // 001E12F8 mov [esp+0x2C], ecx
        CallAt(c, R32(0x922D0Cu), 0x001E1302);  // 001E12FC call [0x00922D0C]
        c.esp = c.esp + 0xCu;  // 001E1302 add esp, 0x0C
    }
    Push(c, c.ecx);  // 001E1305 push ecx
    c.eax = c.esp;  // 001E1306 mov eax, esp
    W32(c.eax, c.esi);  // 001E1308 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001E130A lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E130E mov [esp+0x28], esp
    Push(c, c.eax);  // 001E1312 push eax
    CallAt(c, 0x001927C0, 0x001E1318);  // 001E1313 call 0x001927C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E1318 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E131A add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E131F jz 0x001E1342
        Push(c, c.ecx);  // 001E1321 push ecx
        c.eax = c.esp;  // 001E1322 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001E1324 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001E1328 mov [eax], esi
        CallAt(c, 0x00192770, 0x001E132F);  // 001E132A call 0x00192770
        c.ecx = R32(c.eax);  // 001E132F mov ecx, [eax]
        c.edx = c.ecx;  // 001E1331 mov edx, ecx
        Push(c, c.edx);  // 001E1333 push edx
        Push(c, c.esi);  // 001E1334 push esi
        W32(c.esp + 0x2Cu, c.ecx);  // 001E1335 mov [esp+0x2C], ecx
        CallAt(c, R32(0x922C5Cu), 0x001E133F);  // 001E1339 call [0x00922C5C]
        c.esp = c.esp + 0xCu;  // 001E133F add esp, 0x0C
    }
    Push(c, c.ecx);  // 001E1342 push ecx
    c.eax = c.esp;  // 001E1343 mov eax, esp
    W32(c.eax, c.esi);  // 001E1345 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001E1347 lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E134B mov [esp+0x28], esp
    Push(c, c.eax);  // 001E134F push eax
    CallAt(c, 0x00196830, 0x001E1355);  // 001E1350 call 0x00196830
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E1355 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E1357 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E135C jz 0x001E137F
        Push(c, c.ecx);  // 001E135E push ecx
        c.eax = c.esp;  // 001E135F mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001E1361 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001E1365 mov [eax], esi
        CallAt(c, 0x001967E0, 0x001E136C);  // 001E1367 call 0x001967E0
        c.ecx = R32(c.eax);  // 001E136C mov ecx, [eax]
        c.edx = c.ecx;  // 001E136E mov edx, ecx
        Push(c, c.edx);  // 001E1370 push edx
        Push(c, c.esi);  // 001E1371 push esi
        W32(c.esp + 0x2Cu, c.ecx);  // 001E1372 mov [esp+0x2C], ecx
        CallAt(c, R32(0x922C64u), 0x001E137C);  // 001E1376 call [0x00922C64]
        c.esp = c.esp + 0xCu;  // 001E137C add esp, 0x0C
    }
    c.eax = c.esp + 0x20u;  // 001E137F lea eax, [esp+0x20]
    Push(c, c.eax);  // 001E1383 push eax
    c.ecx = c.esp + 0x4Cu;  // 001E1384 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011B2D0, 0x001E138D);  // 001E1388 call 0x0011B2D0
    Push(c, 0x832084u);  // 001E138D push 0x832084
    Push(c, c.eax);  // 001E1392 push eax
    W8(c.esp + 0x44u, uint8_t(0x9u));  // 001E1393 mov byte ptr [esp+0x44], 0x09
    CallAt(c, 0x0011D7C0, 0x001E139D);  // 001E1398 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E139D add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001E13A0 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001E13A4 mov bl, al
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 001E13A6 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x001E13B0);  // 001E13AB call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001E13B2 jz 0x001E13C3
        Push(c, 0x41800000u);  // 001E13B4 push 0x41800000
        Push(c, c.esi);  // 001E13B9 push esi
        CallAt(c, R32(0x922CFCu), 0x001E13C0);  // 001E13BA call [0x00922CFC]
        c.esp = c.esp + 0x8u;  // 001E13C0 add esp, 0x08
    }
    Push(c, c.ecx);  // 001E13C3 push ecx
    c.eax = c.esp;  // 001E13C4 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001E13C6 lea ecx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E13CA mov [esp+0x28], esp
    Push(c, c.ecx);  // 001E13CE push ecx
    W32(c.eax, c.esi);  // 001E13CF mov [eax], esi
    CallAt(c, 0x00195A80, 0x001E13D6);  // 001E13D1 call 0x00195A80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E13D6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E13D8 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E13DD jz 0x001E13EB
        Push(c, 0x1u);  // 001E13DF push 0x01
        Push(c, c.esi);  // 001E13E1 push esi
        CallAt(c, R32(0x922E0Cu), 0x001E13E8);  // 001E13E2 call [0x00922E0C]
        c.esp = c.esp + 0x8u;  // 001E13E8 add esp, 0x08
    }
    Push(c, c.ecx);  // 001E13EB push ecx
    c.eax = c.esp;  // 001E13EC mov eax, esp
    c.edx = c.esp + 0x17u;  // 001E13EE lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E13F2 mov [esp+0x28], esp
    Push(c, c.edx);  // 001E13F6 push edx
    W32(c.eax, c.esi);  // 001E13F7 mov [eax], esi
    CallAt(c, 0x0018F970, 0x001E13FE);  // 001E13F9 call 0x0018F970
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E13FE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E1400 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001E147C;  // 001E1405 jz 0x001E147C
    Push(c, c.esi);  // 001E1407 push esi
    CallAt(c, 0x0011DB20, 0x001E140D);  // 001E1408 call 0x0011DB20
    c.edi = c.eax;  // 001E140D mov edi, eax
    c.esp = c.esp + 0x4u;  // 001E140F add esp, 0x04
    if (c.edi == 0) {  // 001E1414 jnz 0x001E141B
        c.edi = 0x922E94u;  // 001E1416 mov edi, 0x922E94
    }
    Push(c, 0xD66DCF8Cu);  // 001E141B push 0xD66DCF8C
    c.ecx = c.edi;  // 001E1420 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E1427);  // 001E1422 call 0x0011DB70
    if (c.eax == 0) {  // 001E1429 jnz 0x001E143D
        c.eax = R32(0x922EC0u);  // 001E142B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E1430 push eax
        Push(c, 0xD66DCF8Cu);  // 001E1431 push 0xD66DCF8C
        c.ecx = c.edi;  // 001E1436 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E143D);  // 001E1438 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001E147C;  // 001E1440 jz 0x001E147C
    Push(c, 0xCu);  // 001E1442 push 0x0C
    CallAt(c, R32(0x922928u), 0x001E144A);  // 001E1444 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E144A add esp, 0x04
    if (c.eax != 0) {  // 001E144F jz 0x001E1463
        W32(c.eax, 0x7F5BA0u);  // 001E1451 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1E09E0u);  // 001E1457 mov dword ptr [eax+0x04], 0x1E09E0
        W32(c.eax + 0x8u, c.esi);  // 001E145E mov [eax+0x08], esi
        goto loc_001E1465;  // 001E1461 jmp 0x001E1465
    }
    c.eax = 0u;  // 001E1463 xor eax, eax
loc_001E1465:
    Push(c, c.eax);  // 001E1465 push eax
    Push(c, 0x6730AE8u);  // 001E1466 push 0x6730AE8
    Push(c, c.esi);  // 001E146B push esi
    Push(c, c.esi);  // 001E146C push esi
    Push(c, 0x0u);  // 001E146D push 0x00
    Push(c, 0x0u);  // 001E146F push 0x00
    Push(c, 0x0u);  // 001E1471 push 0x00
    CallAt(c, R32(0x922170u), 0x001E1479);  // 001E1473 call [0x00922170]
    c.esp = c.esp + 0x1Cu;  // 001E1479 add esp, 0x1C
loc_001E147C:
    Push(c, c.ecx);  // 001E147C push ecx
    c.eax = c.esp;  // 001E147D mov eax, esp
    W32(c.eax, c.esi);  // 001E147F mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001E1481 lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E1485 mov [esp+0x28], esp
    Push(c, c.eax);  // 001E1489 push eax
    CallAt(c, 0x00195040, 0x001E148F);  // 001E148A call 0x00195040
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E148F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E1491 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E1496 jz 0x001E14EB
        Push(c, c.esi);  // 001E1498 push esi
        CallAt(c, 0x0011DB20, 0x001E149E);  // 001E1499 call 0x0011DB20
        c.edi = c.eax;  // 001E149E mov edi, eax
        c.esp = c.esp + 0x4u;  // 001E14A0 add esp, 0x04
        if (c.edi == 0) {  // 001E14A5 jnz 0x001E14AC
            c.edi = 0x922E94u;  // 001E14A7 mov edi, 0x922E94
        }
        Push(c, 0xD4133AF2u);  // 001E14AC push 0xD4133AF2
        c.ecx = c.edi;  // 001E14B1 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001E14B8);  // 001E14B3 call 0x0011DB70
        if (c.eax == 0) {  // 001E14BA jnz 0x001E14CE
            c.eax = R32(0x922EC0u);  // 001E14BC mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001E14C1 push eax
            Push(c, 0xD4133AF2u);  // 001E14C2 push 0xD4133AF2
            c.ecx = c.edi;  // 001E14C7 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001E14CE);  // 001E14C9 call 0x0011EA10
        }
        c.ecx = R32(c.eax);  // 001E14CE mov ecx, [eax]
        W32(c.esp + 0x20u, c.ecx);  // 001E14D0 mov [esp+0x20], ecx
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 001E14D4 fild [esp+0x20]
        FstpF(c, c.esp + 0x20u);  // 001E14D8 fstp [esp+0x20]
        c.edx = R32(c.esp + 0x20u);  // 001E14DC mov edx, [esp+0x20]
        Push(c, c.edx);  // 001E14E0 push edx
        Push(c, c.esi);  // 001E14E1 push esi
        CallAt(c, R32(0x922C8Cu), 0x001E14E8);  // 001E14E2 call [0x00922C8C]
        c.esp = c.esp + 0x8u;  // 001E14E8 add esp, 0x08
    }
    c.eax = R32(c.esp + 0x18u);  // 001E14EB mov eax, [esp+0x18]
    if (c.eax != 0) goto loc_001E154B;  // 001E14F1 jnz 0x001E154B
    Push(c, c.ecx);  // 001E14F3 push ecx
    c.eax = c.esp;  // 001E14F4 mov eax, esp
    W32(c.eax, c.esi);  // 001E14F6 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001E14F8 lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E14FC mov [esp+0x28], esp
    Push(c, c.eax);  // 001E1500 push eax
    CallAt(c, 0x00190490, 0x001E1506);  // 001E1501 call 0x00190490
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E1506 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E1508 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E150D jz 0x001E153C
        Push(c, c.ecx);  // 001E150F push ecx
        c.eax = c.esp;  // 001E1510 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001E1512 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001E1516 mov [eax], esi
        CallAt(c, 0x00190450, 0x001E151D);  // 001E1518 call 0x00190450
        c.ecx = R32(c.eax);  // 001E151D mov ecx, [eax]
        W32(c.esp + 0x24u, c.ecx);  // 001E151F mov [esp+0x24], ecx
        { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 001E1523 fild [esp+0x24]
        FstpF(c, c.esp + 0x24u);  // 001E1527 fstp [esp+0x24]
        c.edx = R32(c.esp + 0x24u);  // 001E152B mov edx, [esp+0x24]
        Push(c, c.edx);  // 001E152F push edx
        Push(c, c.esi);  // 001E1530 push esi
        CallAt(c, R32(0x922DF4u), 0x001E1537);  // 001E1531 call [0x00922DF4]
        c.esp = c.esp + 0xCu;  // 001E1537 add esp, 0x0C
        goto loc_001E154B;  // 001E153A jmp 0x001E154B
    }
    Push(c, 0x44000000u);  // 001E153C push 0x44000000
    Push(c, c.esi);  // 001E1541 push esi
    CallAt(c, R32(0x922DF4u), 0x001E1548);  // 001E1542 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 001E1548 add esp, 0x08
loc_001E154B:
    c.eax = c.esp + 0x20u;  // 001E154B lea eax, [esp+0x20]
    Push(c, c.eax);  // 001E154F push eax
    c.ecx = c.esp + 0x4Cu;  // 001E1550 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011B2D0, 0x001E1559);  // 001E1554 call 0x0011B2D0
    Push(c, 0x83208Cu);  // 001E1559 push 0x83208C
    Push(c, c.eax);  // 001E155E push eax
    W8(c.esp + 0x44u, uint8_t(0xAu));  // 001E155F mov byte ptr [esp+0x44], 0x0A
    CallAt(c, 0x0011D7C0, 0x001E1569);  // 001E1564 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E1569 add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001E156C mov bl, al
    ua = 0u; ub = (c.ebx & 0xFF);
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 001E156E neg bl
    SetLow8(c.ebx, (ua < ub) ? 0xFFFFFFFFu : 0u);  // 001E1570 sbb bl, bl
    c.ecx = c.esp + 0x20u;  // 001E1572 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 001E1576 inc bl
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 001E1578 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x001E1582);  // 001E157D call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001E1782;  // 001E1584 jz 0x001E1782
    Push(c, c.ecx);  // 001E158A push ecx
    c.eax = c.esp;  // 001E158B mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001E158D lea ecx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E1591 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001E1595 push ecx
    W32(c.eax, c.esi);  // 001E1596 mov [eax], esi
    CallAt(c, 0x00194E20, 0x001E159D);  // 001E1598 call 0x00194E20
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E159D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E159F add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E15A4 jz 0x001E15C1
        Push(c, c.ecx);  // 001E15A6 push ecx
        c.eax = c.esp;  // 001E15A7 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001E15A9 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001E15AD mov [eax], esi
        CallAt(c, 0x00194DE0, 0x001E15B4);  // 001E15AF call 0x00194DE0
        c.eax = R32(c.eax);  // 001E15B4 mov eax, [eax]
        Push(c, c.eax);  // 001E15B6 push eax
        Push(c, c.esi);  // 001E15B7 push esi
        CallAt(c, R32(0x922CA4u), 0x001E15BE);  // 001E15B8 call [0x00922CA4]
        c.esp = c.esp + 0xCu;  // 001E15BE add esp, 0x0C
    }
    Push(c, c.ecx);  // 001E15C1 push ecx
    c.eax = c.esp;  // 001E15C2 mov eax, esp
    c.edx = c.esp + 0x17u;  // 001E15C4 lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E15C8 mov [esp+0x28], esp
    Push(c, c.edx);  // 001E15CC push edx
    W32(c.eax, c.esi);  // 001E15CD mov [eax], esi
    CallAt(c, 0x001920E0, 0x001E15D4);  // 001E15CF call 0x001920E0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E15D4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E15D6 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E15DB jz 0x001E15F8
        Push(c, c.ecx);  // 001E15DD push ecx
        c.eax = c.esp;  // 001E15DE mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 001E15E0 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 001E15E4 mov [eax], esi
        CallAt(c, 0x001920A0, 0x001E15EB);  // 001E15E6 call 0x001920A0
        c.eax = R32(c.eax);  // 001E15EB mov eax, [eax]
        Push(c, c.eax);  // 001E15ED push eax
        Push(c, c.esi);  // 001E15EE push esi
        CallAt(c, R32(0x922CACu), 0x001E15F5);  // 001E15EF call [0x00922CAC]
        c.esp = c.esp + 0xCu;  // 001E15F5 add esp, 0x0C
    }
    c.eax = R32(0x922EC0u);  // 001E15F8 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 001E15FD push eax
    Push(c, c.ecx);  // 001E15FE push ecx
    c.eax = c.esp;  // 001E15FF mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001E1601 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001E1605 mov [eax], esi
    CallAt(c, 0x00199A20, 0x001E160C);  // 001E1607 call 0x00199A20
    c.esp = c.esp + 0x8u;  // 001E160C add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 001E160F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001E1613 push ecx
    c.ecx = c.esp + 0x4Cu;  // 001E1614 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011CAE0, 0x001E161D);  // 001E1618 call 0x0011CAE0
    c.ebx = R32(c.esp + 0x14u);  // 001E161D mov ebx, [esp+0x14]
    Push(c, 0x826E88u);  // 001E1621 push 0x826E88
    c.ebx = c.ebx | 0x10u;  // 001E1626 or ebx, 0x10
    Push(c, c.eax);  // 001E1629 push eax
    W8(c.esp + 0x44u, uint8_t(0xBu));  // 001E162A mov byte ptr [esp+0x44], 0x0B
    W32(c.esp + 0x1Cu, c.ebx);  // 001E162F mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x001E1638);  // 001E1633 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E1638 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001E16A2;  // 001E163D jnz 0x001E16A2
    c.edx = c.esp + 0x1Cu;  // 001E163F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001E1643 push edx
    c.ecx = c.esp + 0x4Cu;  // 001E1644 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011CAE0, 0x001E164D);  // 001E1648 call 0x0011CAE0
    Push(c, 0x826E7Cu);  // 001E164D push 0x826E7C
    c.ebx = c.ebx | 0x20u;  // 001E1652 or ebx, 0x20
    Push(c, c.eax);  // 001E1655 push eax
    W32(c.esp + 0x44u, 0xCu);  // 001E1656 mov dword ptr [esp+0x44], 0x0C
    W32(c.esp + 0x1Cu, c.ebx);  // 001E165E mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x001E1667);  // 001E1662 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E1667 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001E16A2;  // 001E166C jnz 0x001E16A2
    c.eax = c.esp + 0x20u;  // 001E166E lea eax, [esp+0x20]
    Push(c, c.eax);  // 001E1672 push eax
    c.ecx = c.esp + 0x4Cu;  // 001E1673 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011CAE0, 0x001E167C);  // 001E1677 call 0x0011CAE0
    Push(c, 0x826E70u);  // 001E167C push 0x826E70
    c.ebx = c.ebx | 0x40u;  // 001E1681 or ebx, 0x40
    Push(c, c.eax);  // 001E1684 push eax
    W32(c.esp + 0x44u, 0xDu);  // 001E1685 mov dword ptr [esp+0x44], 0x0D
    W32(c.esp + 0x1Cu, c.ebx);  // 001E168D mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x001E1696);  // 001E1691 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E1696 add esp, 0x08
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 001E169B mov byte ptr [esp+0x13], 0x00
    if (ua == 0) goto loc_001E16A7;  // 001E16A0 jz 0x001E16A7
loc_001E16A2:
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 001E16A2 mov byte ptr [esp+0x13], 0x01
loc_001E16A7:
    ua = (c.ebx & 0xFF); ub = 0x40u;
    W32(c.esp + 0x3Cu, 0xCu);  // 001E16AA mov dword ptr [esp+0x3C], 0x0C
    if ((ua & ub) != 0) {  // 001E16B2 jz 0x001E16C4
        c.ebx = c.ebx & 0xFFFFFFBFu;  // 001E16B4 and ebx, 0xFFFFFFBF
        c.ecx = c.esp + 0x20u;  // 001E16B7 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.ebx);  // 001E16BB mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x001E16C4);  // 001E16BF call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x20u;
    W32(c.esp + 0x3Cu, 0xBu);  // 001E16C7 mov dword ptr [esp+0x3C], 0x0B
    if ((ua & ub) != 0) {  // 001E16CF jz 0x001E16E1
        c.ebx = c.ebx & 0xFFFFFFDFu;  // 001E16D1 and ebx, 0xFFFFFFDF
        c.ecx = c.esp + 0x1Cu;  // 001E16D4 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.ebx);  // 001E16D8 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x001E16E1);  // 001E16DC call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x10u;
    W32(c.esp + 0x3Cu, c.ebp);  // 001E16E4 mov [esp+0x3C], ebp
    if ((ua & ub) != 0) {  // 001E16E8 jz 0x001E16F3
        c.ecx = c.esp + 0x24u;  // 001E16EA lea ecx, [esp+0x24]
        CallAt(c, 0x0011D640, 0x001E16F3);  // 001E16EE call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 001E16F3 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 001E16F9 jz 0x001E1737
        Push(c, 0x826E64u);  // 001E16FB push 0x826E64
        c.ecx = c.esp + 0x20u;  // 001E1700 lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x001E1709);  // 001E1704 call 0x0011EB50
        Push(c, c.ecx);  // 001E1709 push ecx
        c.edx = c.esp + 0x20u;  // 001E170A lea edx, [esp+0x20]
        c.ecx = c.esp;  // 001E170E mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 001E1710 mov [esp+0x28], esp
        Push(c, c.edx);  // 001E1714 push edx
        W8(c.esp + 0x44u, uint8_t(0xEu));  // 001E1715 mov byte ptr [esp+0x44], 0x0E
        CallAt(c, 0x0011D5E0, 0x001E171F);  // 001E171A call 0x0011D5E0
        Push(c, c.esi);  // 001E171F push esi
        CallAt(c, R32(0x922D2Cu), 0x001E1726);  // 001E1720 call [0x00922D2C]
        c.esp = c.esp + 0x8u;  // 001E1726 add esp, 0x08
        c.ecx = c.esp + 0x1Cu;  // 001E1729 lea ecx, [esp+0x1C]
        W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 001E172D mov byte ptr [esp+0x3C], 0x02
        CallAt(c, 0x0011D640, 0x001E1737);  // 001E1732 call 0x0011D640
    }
    c.eax = R32(0x922EF8u);  // 001E1737 mov eax, [0x00922EF8]
    if (c.eax != 0) {  // 001E173E jz 0x001E1745
        c.eax = c.eax + 0x4u;  // 001E1740 add eax, 0x04
        goto loc_001E1747;  // 001E1743 jmp 0x001E1747
    }
    c.eax = 0u;  // 001E1745 xor eax, eax
loc_001E1747:
    c.edi = R32(c.eax);  // 001E1747 mov edi, [eax]
    Push(c, 0x10u);  // 001E1749 push 0x10
    CallAt(c, R32(0x922928u), 0x001E1751);  // 001E174B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001E1751 add esp, 0x04
    if (c.eax != 0) {  // 001E1756 jz 0x001E176D
        W32(c.eax, 0x7F4A28u);  // 001E1758 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x181C80u);  // 001E175E mov dword ptr [eax+0x04], 0x181C80
        W32(c.eax + 0x8u, c.edi);  // 001E1765 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 001E1768 mov [eax+0x0C], esi
        goto loc_001E176F;  // 001E176B jmp 0x001E176F
    }
    c.eax = 0u;  // 001E176D xor eax, eax
loc_001E176F:
    Push(c, 0x0u);  // 001E176F push 0x00
    Push(c, c.eax);  // 001E1771 push eax
    Push(c, c.edi);  // 001E1772 push edi
    Push(c, 0x0u);  // 001E1773 push 0x00
    Push(c, 0x0u);  // 001E1775 push 0x00
    Push(c, 0x0u);  // 001E1777 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001E177F);  // 001E1779 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001E177F add esp, 0x18
loc_001E1782:
    Push(c, c.ecx);  // 001E1782 push ecx
    c.eax = c.esp;  // 001E1783 mov eax, esp
    W32(c.eax, c.esi);  // 001E1785 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001E1787 lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E178B mov [esp+0x28], esp
    Push(c, c.eax);  // 001E178F push eax
    CallAt(c, 0x00195780, 0x001E1795);  // 001E1790 call 0x00195780
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E1795 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E1797 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001E1828;  // 001E179C jz 0x001E1828
    Push(c, 0x83AC1Cu);  // 001E17A2 push 0x83AC1C
    Push(c, c.esi);  // 001E17A7 push esi
    CallAt(c, 0x0011DB20, 0x001E17AD);  // 001E17A8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001E17AD add esp, 0x04
    if (c.eax == 0) {  // 001E17B2 jnz 0x001E17B9
        c.eax = 0x922E94u;  // 001E17B4 mov eax, 0x922E94
    }
    Push(c, 0x9F19950Cu);  // 001E17B9 push 0x9F19950C
    c.ecx = c.eax;  // 001E17BE mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001E17C5);  // 001E17C0 call 0x00458DA0
    Push(c, c.eax);  // 001E17C5 push eax
    CallAt(c, 0x0011D7C0, 0x001E17CB);  // 001E17C6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E17CB add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001E1828;  // 001E17D0 jz 0x001E1828
    Push(c, c.ecx);  // 001E17D2 push ecx
    c.ecx = R32(0x9236DCu);  // 001E17D3 mov ecx, [0x009236DC]
    c.eax = c.esp;  // 001E17D9 mov eax, esp
    Push(c, c.esi);  // 001E17DB push esi
    W32(c.eax, c.ecx);  // 001E17DC mov [eax], ecx
    CallAt(c, R32(0x922D74u), 0x001E17E4);  // 001E17DE call [0x00922D74]
    c.esp = c.esp + 0x8u;  // 001E17E4 add esp, 0x08
    Push(c, 0x83AC1Cu);  // 001E17E7 push 0x83AC1C
    c.ecx = c.esp + 0x20u;  // 001E17EC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x001E17F5);  // 001E17F0 call 0x0011EB50
    Push(c, c.ecx);  // 001E17F5 push ecx
    c.edx = c.esp + 0x20u;  // 001E17F6 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 001E17FA mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001E17FC mov [esp+0x28], esp
    Push(c, c.edx);  // 001E1800 push edx
    W8(c.esp + 0x44u, uint8_t(0xFu));  // 001E1801 mov byte ptr [esp+0x44], 0x0F
    CallAt(c, 0x0011D5E0, 0x001E180B);  // 001E1806 call 0x0011D5E0
    c.eax = R32(0x9236DCu);  // 001E180B mov eax, [0x009236DC]
    Push(c, c.eax);  // 001E1810 push eax
    CallAt(c, R32(0x922B54u), 0x001E1817);  // 001E1811 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 001E1817 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 001E181A lea ecx, [esp+0x1C]
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 001E181E mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x001E1828);  // 001E1823 call 0x0011D640
loc_001E1828:
    Push(c, c.ecx);  // 001E1828 push ecx
    c.eax = c.esp;  // 001E1829 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001E182B lea ecx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E182F mov [esp+0x28], esp
    Push(c, c.ecx);  // 001E1833 push ecx
    W32(c.eax, c.esi);  // 001E1834 mov [eax], esi
    CallAt(c, 0x00196E70, 0x001E183B);  // 001E1836 call 0x00196E70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E183B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E183D add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E1842 jz 0x001E1887
        Push(c, c.esi);  // 001E1844 push esi
        CallAt(c, 0x0011DB20, 0x001E184A);  // 001E1845 call 0x0011DB20
        c.edi = c.eax;  // 001E184A mov edi, eax
        c.esp = c.esp + 0x4u;  // 001E184C add esp, 0x04
        if (c.edi == 0) {  // 001E1851 jnz 0x001E1858
            c.edi = 0x922E94u;  // 001E1853 mov edi, 0x922E94
        }
        Push(c, 0x599FDCF6u);  // 001E1858 push 0x599FDCF6
        c.ecx = c.edi;  // 001E185D mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001E1864);  // 001E185F call 0x0011DB70
        if (c.eax == 0) {  // 001E1866 jnz 0x001E187A
            c.eax = R32(0x922EC0u);  // 001E1868 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001E186D push eax
            Push(c, 0x599FDCF6u);  // 001E186E push 0x599FDCF6
            c.ecx = c.edi;  // 001E1873 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001E187A);  // 001E1875 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 001E187A mov eax, [eax]
        Push(c, c.eax);  // 001E187C push eax
        Push(c, c.esi);  // 001E187D push esi
        CallAt(c, R32(0x922D6Cu), 0x001E1884);  // 001E187E call [0x00922D6C]
        c.esp = c.esp + 0x8u;  // 001E1884 add esp, 0x08
    }
    Push(c, c.ecx);  // 001E1887 push ecx
    c.eax = c.esp;  // 001E1888 mov eax, esp
    c.edx = c.esp + 0x17u;  // 001E188A lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E188E mov [esp+0x28], esp
    Push(c, c.edx);  // 001E1892 push edx
    W32(c.eax, c.esi);  // 001E1893 mov [eax], esi
    CallAt(c, 0x0018EDF0, 0x001E189A);  // 001E1895 call 0x0018EDF0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E189A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E189C add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E18A1 jz 0x001E18AF
        Push(c, 0x1u);  // 001E18A3 push 0x01
        Push(c, c.esi);  // 001E18A5 push esi
        CallAt(c, R32(0x922D14u), 0x001E18AC);  // 001E18A6 call [0x00922D14]
        c.esp = c.esp + 0x8u;  // 001E18AC add esp, 0x08
    }
    Push(c, c.ecx);  // 001E18AF push ecx
    c.eax = c.esp;  // 001E18B0 mov eax, esp
    W32(c.eax, c.esi);  // 001E18B2 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001E18B4 lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E18B8 mov [esp+0x28], esp
    Push(c, c.eax);  // 001E18BC push eax
    CallAt(c, 0x0018E400, 0x001E18C2);  // 001E18BD call 0x0018E400
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E18C2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E18C4 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E18C9 jz 0x001E18D7
        Push(c, 0x0u);  // 001E18CB push 0x00
        Push(c, c.esi);  // 001E18CD push esi
        CallAt(c, R32(0x922D94u), 0x001E18D4);  // 001E18CE call [0x00922D94]
        c.esp = c.esp + 0x8u;  // 001E18D4 add esp, 0x08
    }
    Push(c, c.ecx);  // 001E18D7 push ecx
    c.eax = c.esp;  // 001E18D8 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001E18DA lea ecx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E18DE mov [esp+0x28], esp
    Push(c, c.ecx);  // 001E18E2 push ecx
    W32(c.eax, c.esi);  // 001E18E3 mov [eax], esi
    CallAt(c, 0x00194750, 0x001E18EA);  // 001E18E5 call 0x00194750
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E18EA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E18EC add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E18F1 jz 0x001E1936
        Push(c, c.esi);  // 001E18F3 push esi
        CallAt(c, 0x0011DB20, 0x001E18F9);  // 001E18F4 call 0x0011DB20
        c.edi = c.eax;  // 001E18F9 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001E18FB add esp, 0x04
        if (c.edi == 0) {  // 001E1900 jnz 0x001E1907
            c.edi = 0x922E94u;  // 001E1902 mov edi, 0x922E94
        }
        Push(c, 0x227464A0u);  // 001E1907 push 0x227464A0
        c.ecx = c.edi;  // 001E190C mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001E1913);  // 001E190E call 0x0011DB70
        if (c.eax == 0) {  // 001E1915 jnz 0x001E1929
            c.eax = R32(0x922EC0u);  // 001E1917 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001E191C push eax
            Push(c, 0x227464A0u);  // 001E191D push 0x227464A0
            c.ecx = c.edi;  // 001E1922 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001E1929);  // 001E1924 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 001E1929 mov eax, [eax]
        Push(c, c.eax);  // 001E192B push eax
        Push(c, c.esi);  // 001E192C push esi
        CallAt(c, R32(0x922B94u), 0x001E1933);  // 001E192D call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 001E1933 add esp, 0x08
    }
    Push(c, c.ecx);  // 001E1936 push ecx
    c.eax = c.esp;  // 001E1937 mov eax, esp
    c.edx = c.esp + 0x17u;  // 001E1939 lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E193D mov [esp+0x28], esp
    Push(c, c.edx);  // 001E1941 push edx
    W32(c.eax, c.esi);  // 001E1942 mov [eax], esi
    CallAt(c, 0x0018FCD0, 0x001E1949);  // 001E1944 call 0x0018FCD0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E1949 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E194B add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001E19AB;  // 001E1950 jz 0x001E19AB
    Push(c, c.esi);  // 001E1952 push esi
    CallAt(c, 0x0011DB20, 0x001E1958);  // 001E1953 call 0x0011DB20
    c.edi = c.eax;  // 001E1958 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001E195A add esp, 0x04
    if (c.edi == 0) {  // 001E195F jnz 0x001E1966
        c.edi = 0x922E94u;  // 001E1961 mov edi, 0x922E94
    }
    Push(c, 0x26E8E55u);  // 001E1966 push 0x26E8E55
    c.ecx = c.edi;  // 001E196B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E1972);  // 001E196D call 0x0011DB70
    if (c.eax == 0) {  // 001E1974 jnz 0x001E1988
        c.eax = R32(0x922EC0u);  // 001E1976 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E197B push eax
        Push(c, 0x26E8E55u);  // 001E197C push 0x26E8E55
        c.ecx = c.edi;  // 001E1981 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E1988);  // 001E1983 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001E19AB;  // 001E198B jz 0x001E19AB
    Push(c, c.ecx);  // 001E198D push ecx
    c.eax = c.esp;  // 001E198E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001E1990 mov [esp+0x28], esp
    Push(c, 0x1BC150u);  // 001E1994 push 0x1BC150
    Push(c, 0x0u);  // 001E1999 push 0x00
    Push(c, 0x0u);  // 001E199B push 0x00
    Push(c, 0x0u);  // 001E199D push 0x00
    Push(c, 0x0u);  // 001E199F push 0x00
    W32(c.eax, c.esi);  // 001E19A1 mov [eax], esi
    CallAt(c, 0x0011B4D0, 0x001E19A8);  // 001E19A3 call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 001E19A8 add esp, 0x18
loc_001E19AB:
    Push(c, c.ecx);  // 001E19AB push ecx
    c.eax = c.esp;  // 001E19AC mov eax, esp
    W32(c.eax, c.esi);  // 001E19AE mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001E19B0 lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E19B4 mov [esp+0x28], esp
    Push(c, c.eax);  // 001E19B8 push eax
    CallAt(c, 0x00193B70, 0x001E19BE);  // 001E19B9 call 0x00193B70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E19BE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E19C0 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001E19C5 jz 0x001E19DD
        c.ecx = R32(0x9236DCu);  // 001E19C7 mov ecx, [0x009236DC]
        Push(c, c.ecx);  // 001E19CD push ecx
        Push(c, c.esi);  // 001E19CE push esi
        CallAt(c, R32(0x92268Cu), 0x001E19D5);  // 001E19CF call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 001E19D5 add esp, 0x08
        goto loc_001E1B37;  // 001E19D8 jmp 0x001E1B37
    }
    Push(c, c.ecx);  // 001E19DD push ecx
    c.eax = c.esp;  // 001E19DE mov eax, esp
    c.edx = c.esp + 0x17u;  // 001E19E0 lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E19E4 mov [esp+0x28], esp
    Push(c, c.edx);  // 001E19E8 push edx
    W32(c.eax, c.esi);  // 001E19E9 mov [eax], esi
    CallAt(c, 0x00192BF0, 0x001E19F0);  // 001E19EB call 0x00192BF0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E19F0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E19F2 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_001E1B37;  // 001E19F7 jnz 0x001E1B37
    Push(c, c.ecx);  // 001E19FD push ecx
    c.eax = c.esp;  // 001E19FE mov eax, esp
    W32(c.eax, c.esi);  // 001E1A00 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 001E1A02 lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001E1A06 mov [esp+0x28], esp
    Push(c, c.eax);  // 001E1A0A push eax
    CallAt(c, 0x001955D0, 0x001E1A10);  // 001E1A0B call 0x001955D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E1A10 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E1A12 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001E1AD4;  // 001E1A17 jz 0x001E1AD4
    Push(c, c.ecx);  // 001E1A1D push ecx
    W32(c.esp + 0x4Cu, c.esp);  // 001E1A1E mov [esp+0x4C], esp
    c.eax = c.esp;  // 001E1A22 mov eax, esp
    c.ecx = c.esp + 0x4Cu;  // 001E1A24 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 001E1A28 push ecx
    W32(c.eax, c.esi);  // 001E1A29 mov [eax], esi
    CallAt(c, 0x00190490, 0x001E1A30);  // 001E1A2B call 0x00190490
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E1A30 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001E1A32 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 001E1A37 jnz 0x001E1A48
        Push(c, 0x44480000u);  // 001E1A39 push 0x44480000
        Push(c, c.esi);  // 001E1A3E push esi
        CallAt(c, R32(0x922DF4u), 0x001E1A45);  // 001E1A3F call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 001E1A45 add esp, 0x08
    }
    c.edx = R32(0x9236DCu);  // 001E1A48 mov edx, [0x009236DC]
    Push(c, c.edx);  // 001E1A4E push edx
    Push(c, c.esi);  // 001E1A4F push esi
    CallAt(c, R32(0x92268Cu), 0x001E1A56);  // 001E1A50 call [0x0092268C]
    Push(c, c.esi);  // 001E1A56 push esi
    CallAt(c, R32(0x922210u), 0x001E1A5D);  // 001E1A57 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 001E1A5D add esp, 0x0C
    if (c.eax == 0) goto loc_001E1B37;  // 001E1A62 jz 0x001E1B37
loc_001E1A68:
    Push(c, c.esi);  // 001E1A68 push esi
    CallAt(c, R32(0x922DF0u), 0x001E1A6F);  // 001E1A69 call [0x00922DF0]
    x87_push(c, double(F(0x83EF08u)));  // 001E1A6F fld [0x0083EF08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001E1A75 fxch st1
    c.esp = c.esp + 0x4u;  // 001E1A77 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001E1A7A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001E1A7C fstp st0
    if (da > db) {  // 001E1A7E jbe 0x001E1A87
        c.eax = 0x1u;  // 001E1A80 mov eax, 0x01
        goto loc_001E1A89;  // 001E1A85 jmp 0x001E1A89
    }
    c.eax = 0u;  // 001E1A87 xor eax, eax
loc_001E1A89:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001E1A89 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001E1A94 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001E1A98 jnp 0x001E1ABA
        Push(c, c.esi);  // 001E1A9A push esi
        CallAt(c, R32(0x922DF0u), 0x001E1AA1);  // 001E1A9B call [0x00922DF0]
        { uint32_t ea = (uint32_t)(0x83EF08u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001E1AA1 fsub [0x0083EF08]
        FstpF(c, c.esp + 0x4Cu);  // 001E1AA7 fstp [esp+0x4C]
        c.eax = R32(c.esp + 0x4Cu);  // 001E1AAB mov eax, [esp+0x4C]
        Push(c, c.eax);  // 001E1AAF push eax
        Push(c, c.esi);  // 001E1AB0 push esi
        CallAt(c, R32(0x922DF4u), 0x001E1AB7);  // 001E1AB1 call [0x00922DF4]
        c.esp = c.esp + 0xCu;  // 001E1AB7 add esp, 0x0C
    }
    Push(c, 0x40C00000u);  // 001E1ABA push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x001E1AC4);  // 001E1ABF call 0x0011E4F0
    Push(c, c.esi);  // 001E1AC4 push esi
    CallAt(c, R32(0x922210u), 0x001E1ACB);  // 001E1AC5 call [0x00922210]
    c.esp = c.esp + 0x8u;  // 001E1ACB add esp, 0x08
    if (c.eax != 0) goto loc_001E1A68;  // 001E1AD0 jnz 0x001E1A68
    goto loc_001E1B37;  // 001E1AD2 jmp 0x001E1B37
loc_001E1AD4:
    c.eax = R32(c.esp + 0x18u);  // 001E1AD4 mov eax, [esp+0x18]
    if (c.eax != 0) goto loc_001E1B37;  // 001E1ADA jnz 0x001E1B37
    Push(c, c.ecx);  // 001E1ADC push ecx
    c.eax = c.esp;  // 001E1ADD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001E1ADF mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 001E1AE3 mov [eax], esi
    CallAt(c, 0x00197470, 0x001E1AEA);  // 001E1AE5 call 0x00197470
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E1AEA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 001E1AEC add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_001E1B37;  // 001E1AF1 jnz 0x001E1B37
    c.ecx = c.esp + 0x24u;  // 001E1AF3 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001E1AF7 push ecx
    c.ecx = c.esp + 0x4Cu;  // 001E1AF8 lea ecx, [esp+0x4C]
    CallAt(c, 0x00119E50, 0x001E1B01);  // 001E1AFC call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x24u;  // 001E1B04 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 001E1B08 setnz bl
    CallAt(c, 0x0011D640, 0x001E1B10);  // 001E1B0B call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001E1B37;  // 001E1B12 jz 0x001E1B37
    Push(c, 0x922EA0u);  // 001E1B14 push 0x922EA0
    Push(c, c.ecx);  // 001E1B19 push ecx
    c.eax = c.esp;  // 001E1B1A mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 001E1B1C mov [esp+0x50], esp
    Push(c, 0x1B5280u);  // 001E1B20 push 0x1B5280
    Push(c, 0x0u);  // 001E1B25 push 0x00
    Push(c, 0x0u);  // 001E1B27 push 0x00
    Push(c, 0x0u);  // 001E1B29 push 0x00
    Push(c, 0x0u);  // 001E1B2B push 0x00
    W32(c.eax, c.esi);  // 001E1B2D mov [eax], esi
    CallAt(c, 0x0045AAD0, 0x001E1B34);  // 001E1B2F call 0x0045AAD0
    c.esp = c.esp + 0x1Cu;  // 001E1B34 add esp, 0x1C
loc_001E1B37:
    c.eax = R32(c.esp + 0x28u);  // 001E1B37 mov eax, [esp+0x28]
    ua = c.eax;
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 001E1B3D mov byte ptr [esp+0x3C], 0x00
    if (ua != 0) {  // 001E1B42 jz 0x001E1B4D
        Push(c, c.eax);  // 001E1B44 push eax
        CallAt(c, 0x002F5E10, 0x001E1B4A);  // 001E1B45 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001E1B4A add esp, 0x04
    }
    c.ecx = c.esp + 0x4Cu;  // 001E1B4D lea ecx, [esp+0x4C]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 001E1B51 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001E1B5E);  // 001E1B59 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 001E1B5E mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 001E1B62 pop edi
    c.esi = Pop(c);  // 001E1B63 pop esi
    c.ebp = Pop(c);  // 001E1B64 pop ebp
    W32(c.fs_base, c.ecx);  // 001E1B65 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E1B6C pop ebx
    c.esp = c.esp + 0x30u;  // 001E1B6D add esp, 0x30
    return Ret(c);  // 001E1B70 ret
}

// BroScr_AnimScript_Stop (001E3520): the stop animscript (stop::main) of a soldier standing at a node: by the node's kind (cover left, right, crouch, stand, prone, conceal) and his stance the matching idle, again and again; with an LMG the bipod gunner thread first
void BroScr_AnimScript_Stop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001E3520 push 0xFFFFFFFF
    Push(c, 0x372164u);  // 001E3522 push 0x372164
    c.eax = R32(c.fs_base);  // 001E3527 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E352D push eax
    W32(c.fs_base, c.esp);  // 001E352E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 001E3535 sub esp, 0x40
    Push(c, c.ebx);  // 001E3538 push ebx
    Push(c, c.ebp);  // 001E3539 push ebp
    Push(c, c.esi);  // 001E353A push esi
    Push(c, c.edi);  // 001E353B push edi
    Push(c, 0x826F7Cu);  // 001E353C push 0x826F7C
    c.ecx = c.esp + 0x20u;  // 001E3541 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x001E354A);  // 001E3545 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 001E354A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x001E3553);  // 001E354E call 0x0011D640
    c.esi = R32(c.esp + 0x60u);  // 001E3553 mov esi, [esp+0x60]
    Push(c, 0x7B4E7F7u);  // 001E3557 push 0x7B4E7F7
    Push(c, c.esi);  // 001E355C push esi
    CallAt(c, R32(0x922188u), 0x001E3563);  // 001E355D call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001E3563 add esp, 0x08
    c.eax = 0x385D90u;  // 001E3566 mov eax, 0x385D90
    Push(c, c.eax);  // 001E356B push eax
    Push(c, c.ecx);  // 001E356C push ecx
    c.eax = c.esp;  // 001E356D mov eax, esp
    W32(c.eax, c.esi);  // 001E356F mov [eax], esi
    CallAt(c, 0x001A1F50, 0x001E3576);  // 001E3571 call 0x001A1F50
    c.esp = c.esp + 0x4u;  // 001E3576 add esp, 0x04
    c.eax = c.esp;  // 001E3579 mov eax, esp
    W32(c.eax, c.esi);  // 001E357B mov [eax], esi
    CallAt(c, 0x001A2260, 0x001E3582);  // 001E357D call 0x001A2260
    c.esp = c.esp + 0x4u;  // 001E3582 add esp, 0x04
    Push(c, 0x0u);  // 001E3585 push 0x00
    c.ecx = c.esp + 0x14u;  // 001E3587 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x001E3590);  // 001E358B call 0x0011D5D0
    Push(c, c.esi);  // 001E3590 push esi
    W32(c.esp + 0x5Cu, 0x0u);  // 001E3591 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x922DC0u), 0x001E359F);  // 001E3599 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001E359F add esp, 0x04
    if (c.eax != 0x19669CD9u) goto loc_001E35D0;  // 001E35A7 jnz 0x001E35D0
    Push(c, c.ecx);  // 001E35A9 push ecx
    c.ecx = c.esp;  // 001E35AA mov ecx, esp
    W32(c.esp + 0x64u, c.esp);  // 001E35AC mov [esp+0x64], esp
    Push(c, 0x826F70u);  // 001E35B0 push 0x826F70
    CallAt(c, 0x0011EB50, 0x001E35BA);  // 001E35B5 call 0x0011EB50
    Push(c, c.ecx);  // 001E35BA push ecx
    c.eax = c.esp;  // 001E35BB mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 001E35BD mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 001E35C1 mov [eax], esi
    CallAt(c, 0x001BB230, 0x001E35C8);  // 001E35C3 call 0x001BB230
    c.esp = c.esp + 0x8u;  // 001E35C8 add esp, 0x08
    goto loc_001E35D0;  // 001E35CB jmp 0x001E35D0
loc_001E35D0:
    Push(c, c.ecx);  // 001E35D0 push ecx
    c.eax = c.esp;  // 001E35D1 mov eax, esp
    W32(c.eax, c.esi);  // 001E35D3 mov [eax], esi
    c.eax = c.esp + 0x1Cu;  // 001E35D5 lea eax, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.esp);  // 001E35D9 mov [esp+0x2C], esp
    Push(c, c.eax);  // 001E35DD push eax
    CallAt(c, 0x00184230, 0x001E35E3);  // 001E35DE call 0x00184230
    c.eax = R32(c.esp + 0x20u);  // 001E35E3 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 001E35E7 add esp, 0x08
    if (c.eax == 0) goto loc_001E3653;  // 001E35EC jz 0x001E3653
    if (c.eax == 0xFFFFFFFFu) goto loc_001E3653;  // 001E35F1 jz 0x001E3653
    Push(c, c.eax);  // 001E35F3 push eax
    c.ecx = c.esp + 0x48u;  // 001E35F4 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 001E35F8 push ecx
    CallAt(c, R32(0x922AC0u), 0x001E35FF);  // 001E35F9 call [0x00922AC0]
    c.edx = R32(c.eax);  // 001E35FF mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001E3601 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 001E3604 mov [esp+0x40], edx
    c.edx = R32(c.eax + 0x8u);  // 001E3608 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 001E360B add esp, 0x08
    W32(c.esp + 0x3Cu, c.ecx);  // 001E360E mov [esp+0x3C], ecx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 001E3612 movss xmm0, dword ptr [esp+0x3C]
    c.eax = c.esp + 0x1Cu;  // 001E3618 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001E361C push eax
    c.ecx = c.esp + 0x1Cu;  // 001E361D lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.edx);  // 001E3621 mov [esp+0x44], edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001E3625 movss [esp+0x18], xmm0
    CallAt(c, 0x001E45F0, 0x001E3630);  // 001E362B call 0x001E45F0
    c.ecx = c.esp + 0x1Cu;  // 001E3630 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001E3634 push ecx
    c.ecx = c.esp + 0x14u;  // 001E3635 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 001E3639 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011D600, 0x001E3643);  // 001E363E call 0x0011D600
    c.ecx = c.esp + 0x1Cu;  // 001E3643 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 001E3647 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x001E3651);  // 001E364C call 0x0011D640
    goto loc_001E366F;  // 001E3651 jmp 0x001E366F
loc_001E3653:
    Push(c, c.esi);  // 001E3653 push esi
    CallAt(c, R32(0x922D00u), 0x001E365A);  // 001E3654 call [0x00922D00]
    FstpF(c, c.esp + 0x18u);  // 001E365A fstp [esp+0x18]
    c.esp = c.esp + 0x4u;  // 001E365E add esp, 0x04
    Push(c, 0x826F5Cu);  // 001E3661 push 0x826F5C
    c.ecx = c.esp + 0x14u;  // 001E3666 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x001E366F);  // 001E366A call 0x0011DD20
loc_001E366F:
    c.edx = R32(0x922EFCu);  // 001E366F mov edx, [0x00922EFC]
    c.edx = c.edx + 0x98u;  // 001E3675 add edx, 0x98
    Push(c, c.edx);  // 001E367B push edx
    c.ecx = c.esp + 0x24u;  // 001E367C lea ecx, [esp+0x24]
    CallAt(c, 0x0011D5E0, 0x001E3685);  // 001E3680 call 0x0011D5E0
    c.ecx = c.esp + 0x20u;  // 001E3685 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x001E368E);  // 001E3689 call 0x0011D640
    Push(c, c.ecx);  // 001E368E push ecx
    c.eax = c.esp;  // 001E368F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001E3691 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 001E3695 push ecx
    W32(c.eax, 0x0u);  // 001E3696 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 001E369C mov eax, esp
    W32(c.eax, c.esi);  // 001E369E mov [eax], esi
    c.eax = c.esp + 0x68u;  // 001E36A0 lea eax, [esp+0x68]
    W32(c.esp + 0x30u, c.esp);  // 001E36A4 mov [esp+0x30], esp
    Push(c, c.eax);  // 001E36A8 push eax
    CallAt(c, 0x001A1DD0, 0x001E36AE);  // 001E36A9 call 0x001A1DD0
    Push(c, c.esi);  // 001E36AE push esi
    SetLow8(c.ebx, 0u);  // 001E36AF xor bl, bl
    CallAt(c, 0x0011DB20, 0x001E36B6);  // 001E36B1 call 0x0011DB20
    c.edi = c.eax;  // 001E36B6 mov edi, eax
    c.esp = c.esp + 0x10u;  // 001E36B8 add esp, 0x10
    if (c.edi == 0) {  // 001E36BD jnz 0x001E36C4
        c.edi = 0x922E94u;  // 001E36BF mov edi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 001E36C4 push 0x175567A8
    c.ecx = c.edi;  // 001E36C9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E36D0);  // 001E36CB call 0x0011DB70
    if (c.eax == 0) {  // 001E36D2 jnz 0x001E36E6
        c.eax = R32(0x922EB4u);  // 001E36D4 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001E36D9 push eax
        Push(c, 0x175567A8u);  // 001E36DA push 0x175567A8
        c.ecx = c.edi;  // 001E36DF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E36E6);  // 001E36E1 call 0x0011EA10
    }
    if (R32(c.eax) != 0xA1CB941Du) {  // 001E36EC jz 0x001E372C
        Push(c, c.esi);  // 001E36EE push esi
        CallAt(c, 0x0011DB20, 0x001E36F4);  // 001E36EF call 0x0011DB20
        c.edi = c.eax;  // 001E36F4 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001E36F6 add esp, 0x04
        if (c.edi == 0) {  // 001E36FB jnz 0x001E3702
            c.edi = 0x922E94u;  // 001E36FD mov edi, 0x922E94
        }
        Push(c, 0x175567A8u);  // 001E3702 push 0x175567A8
        c.ecx = c.edi;  // 001E3707 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001E370E);  // 001E3709 call 0x0011DB70
        if (c.eax == 0) {  // 001E3710 jnz 0x001E3724
            c.eax = R32(0x922EB4u);  // 001E3712 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001E3717 push eax
            Push(c, 0x175567A8u);  // 001E3718 push 0x175567A8
            c.ecx = c.edi;  // 001E371D mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001E3724);  // 001E371F call 0x0011EA10
        }
        if (R32(c.eax) != 0x38948440u) goto loc_001E372E;  // 001E372A jnz 0x001E372E
    }
    SetLow8(c.ebx, 0x1u);  // 001E372C mov bl, 0x01
loc_001E372E:
    Push(c, c.esi);  // 001E372E push esi
    CallAt(c, R32(0x922D30u), 0x001E3735);  // 001E372F call [0x00922D30]
    c.ecx = R32(0x922EB4u);  // 001E3735 mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x4u;  // 001E373B add esp, 0x04
    if (c.eax != c.ecx) {  // 001E3740 jz 0x001E376C
        Push(c, c.ecx);  // 001E3742 push ecx
        c.eax = c.esp;  // 001E3743 mov eax, esp
        c.ecx = c.esp + 0x28u;  // 001E3745 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 001E3749 push ecx
        W32(c.eax, c.esi);  // 001E374A mov [eax], esi
        CallAt(c, 0x001A1040, 0x001E3751);  // 001E374C call 0x001A1040
        c.edx = R32(c.esp + 0x2Cu);  // 001E3751 mov edx, [esp+0x2C]
        c.esp = c.esp + 0x8u;  // 001E3755 add esp, 0x08
        SetLow8(c.eax, (c.edx == 0x1BDC7u) ? 1u : 0u);  // 001E375E setz al
        c.eax = (c.eax & 0xFF);  // 001E3761 movzx eax, al
        if (c.eax != 0) goto loc_001E3B76;  // 001E3766 jnz 0x001E3B76
    }
    c.edx = c.esp + 0x10u;  // 001E376C lea edx, [esp+0x10]
    Push(c, 0x833B6Cu);  // 001E3770 push 0x833B6C
    Push(c, c.edx);  // 001E3775 push edx
    CallAt(c, 0x0011D7C0, 0x001E377B);  // 001E3776 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E377B add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001E38DA;  // 001E3780 jz 0x001E38DA
    if ((c.ebx & 0xFF) != 0) goto loc_001E384A;  // 001E3788 jnz 0x001E384A
    CallAt(c, R32(0x9223C4u), 0x001E3794);  // 001E378E call [0x009223C4]
    Push(c, c.esi);  // 001E3794 push esi
    c.ebp = c.eax;  // 001E3795 mov ebp, eax
    CallAt(c, 0x0011DB20, 0x001E379C);  // 001E3797 call 0x0011DB20
    c.edi = c.eax;  // 001E379C mov edi, eax
    c.esp = c.esp + 0x4u;  // 001E379E add esp, 0x04
    if (c.edi == 0) {  // 001E37A3 jnz 0x001E37AA
        c.edi = 0x922E94u;  // 001E37A5 mov edi, 0x922E94
    }
    Push(c, 0x77749BE9u);  // 001E37AA push 0x77749BE9
    c.ecx = c.edi;  // 001E37AF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E37B6);  // 001E37B1 call 0x0011DB70
    if (c.eax == 0) {  // 001E37B8 jnz 0x001E37CC
        c.eax = R32(0x922EC0u);  // 001E37BA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E37BF push eax
        Push(c, 0x77749BE9u);  // 001E37C0 push 0x77749BE9
        c.ecx = c.edi;  // 001E37C5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E37CC);  // 001E37C7 call 0x0011EA10
    }
    c.ebp = c.ebp - R32(c.eax);  // 001E37CC sub ebp, [eax]
    if (int32_t(c.ebp) <= int32_t(0x2710u)) goto loc_001E384A;  // 001E37D4 jle 0x001E384A
    Push(c, 0x64u);  // 001E37D6 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001E37DE);  // 001E37D8 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001E37DE add esp, 0x04
    Push(c, c.ecx);  // 001E37E1 push ecx
    ua = c.eax; ub = 0x32u;
    c.eax = c.esp;  // 001E37E5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001E37E7 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001E37EB mov [eax], esi
    if (int32_t(ua) < int32_t(ub)) {  // 001E37ED jnl 0x001E37FC
        CallAt(c, 0x00191D10, 0x001E37F4);  // 001E37EF call 0x00191D10
        W32(c.eax, 0x61u);  // 001E37F4 mov dword ptr [eax], 0x61
        goto loc_001E3807;  // 001E37FA jmp 0x001E3807
    }
    CallAt(c, 0x00191D10, 0x001E3801);  // 001E37FC call 0x00191D10
    W32(c.eax, 0x62u);  // 001E3801 mov dword ptr [eax], 0x62
loc_001E3807:
    c.esp = c.esp + 0x4u;  // 001E3807 add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x001E3810);  // 001E380A call [0x009223C4]
    Push(c, c.esi);  // 001E3810 push esi
    c.ebp = c.eax;  // 001E3811 mov ebp, eax
    CallAt(c, 0x0011DB20, 0x001E3818);  // 001E3813 call 0x0011DB20
    c.edi = c.eax;  // 001E3818 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001E381A add esp, 0x04
    if (c.edi == 0) {  // 001E381F jnz 0x001E3826
        c.edi = 0x922E94u;  // 001E3821 mov edi, 0x922E94
    }
    Push(c, 0x77749BE9u);  // 001E3826 push 0x77749BE9
    c.ecx = c.edi;  // 001E382B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E3832);  // 001E382D call 0x0011DB70
    if (c.eax == 0) {  // 001E3834 jnz 0x001E3848
        c.eax = R32(0x922EC0u);  // 001E3836 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E383B push eax
        Push(c, 0x77749BE9u);  // 001E383C push 0x77749BE9
        c.ecx = c.edi;  // 001E3841 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E3848);  // 001E3843 call 0x0011EA10
    }
    W32(c.eax, c.ebp);  // 001E3848 mov [eax], ebp
loc_001E384A:
    Push(c, 0xC1165808u);  // 001E384A push 0xC1165808
    Push(c, c.esi);  // 001E384F push esi
    CallAt(c, R32(0x922714u), 0x001E3856);  // 001E3850 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001E3856 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001E38A4;  // 001E385B jnz 0x001E38A4
    Push(c, 0x70B89A4u);  // 001E385D push 0x70B89A4
    Push(c, c.esi);  // 001E3862 push esi
    CallAt(c, R32(0x922714u), 0x001E3869);  // 001E3863 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001E3869 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001E38A4;  // 001E386E jnz 0x001E38A4
    W32(c.esp + 0x60u, 0xC1165808u);  // 001E3870 mov dword ptr [esp+0x60], 0xC1165808
loc_001E3878:
    Push(c, c.ecx);  // 001E3878 push ecx
    c.ecx = c.esp;  // 001E3879 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001E387B mov [esp+0x2C], esp
    Push(c, 0x826F48u);  // 001E387F push 0x826F48
    CallAt(c, 0x0011EB50, 0x001E3889);  // 001E3884 call 0x0011EB50
    c.ecx = R32(c.esp + 0x18u);  // 001E3889 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 001E388D push ecx
    Push(c, c.ecx);  // 001E388E push ecx
    c.eax = c.esp;  // 001E388F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001E3891 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001E3895 mov [eax], esi
    CallAt(c, 0x001DB4A0, 0x001E389C);  // 001E3897 call 0x001DB4A0
    c.esp = c.esp + 0xCu;  // 001E389C add esp, 0x0C
    goto loc_001E35D0;  // 001E389F jmp 0x001E35D0
loc_001E38A4:
    if (R32(c.esp + 0x60u) != 0x70B89A4u) goto loc_001E3878;  // 001E38AC jnz 0x001E3878
    Push(c, c.ecx);  // 001E38AE push ecx
    c.ecx = c.esp;  // 001E38AF mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001E38B1 mov [esp+0x2C], esp
    Push(c, 0x826F48u);  // 001E38B5 push 0x826F48
    CallAt(c, 0x0011EB50, 0x001E38BF);  // 001E38BA call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 001E38BF mov eax, [esp+0x18]
    Push(c, c.eax);  // 001E38C3 push eax
    Push(c, c.ecx);  // 001E38C4 push ecx
    c.eax = c.esp;  // 001E38C5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001E38C7 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001E38CB mov [eax], esi
    CallAt(c, 0x001DB300, 0x001E38D2);  // 001E38CD call 0x001DB300
    c.esp = c.esp + 0xCu;  // 001E38D2 add esp, 0x0C
    goto loc_001E35D0;  // 001E38D5 jmp 0x001E35D0
loc_001E38DA:
    c.edx = c.esp + 0x10u;  // 001E38DA lea edx, [esp+0x10]
    Push(c, 0x833B78u);  // 001E38DE push 0x833B78
    Push(c, c.edx);  // 001E38E3 push edx
    CallAt(c, 0x0011D7C0, 0x001E38E9);  // 001E38E4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E38E9 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001E3A23;  // 001E38EE jz 0x001E3A23
    if ((c.ebx & 0xFF) != 0) goto loc_001E3993;  // 001E38F6 jnz 0x001E3993
    CallAt(c, R32(0x9223C4u), 0x001E3902);  // 001E38FC call [0x009223C4]
    Push(c, c.esi);  // 001E3902 push esi
    c.ebp = c.eax;  // 001E3903 mov ebp, eax
    CallAt(c, 0x0011DB20, 0x001E390A);  // 001E3905 call 0x0011DB20
    c.edi = c.eax;  // 001E390A mov edi, eax
    c.esp = c.esp + 0x4u;  // 001E390C add esp, 0x04
    if (c.edi == 0) {  // 001E3911 jnz 0x001E3918
        c.edi = 0x922E94u;  // 001E3913 mov edi, 0x922E94
    }
    Push(c, 0x77749BE9u);  // 001E3918 push 0x77749BE9
    c.ecx = c.edi;  // 001E391D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001E3924);  // 001E391F call 0x0011DB70
    if (c.eax == 0) {  // 001E3926 jnz 0x001E393A
        c.eax = R32(0x922EC0u);  // 001E3928 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001E392D push eax
        Push(c, 0x77749BE9u);  // 001E392E push 0x77749BE9
        c.ecx = c.edi;  // 001E3933 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001E393A);  // 001E3935 call 0x0011EA10
    }
    c.ebp = c.ebp - R32(c.eax);  // 001E393A sub ebp, [eax]
    if (int32_t(c.ebp) <= int32_t(0x2710u)) goto loc_001E3993;  // 001E3942 jle 0x001E3993
    Push(c, 0x64u);  // 001E3944 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001E394C);  // 001E3946 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001E394C add esp, 0x04
    Push(c, c.ecx);  // 001E394F push ecx
    ua = c.eax; ub = 0x32u;
    c.eax = c.esp;  // 001E3953 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001E3955 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001E3959 mov [eax], esi
    if (int32_t(ua) < int32_t(ub)) {  // 001E395B jnl 0x001E396A
        CallAt(c, 0x00191D10, 0x001E3962);  // 001E395D call 0x00191D10
        W32(c.eax, 0x61u);  // 001E3962 mov dword ptr [eax], 0x61
        goto loc_001E3975;  // 001E3968 jmp 0x001E3975
    }
    CallAt(c, 0x00191D10, 0x001E396F);  // 001E396A call 0x00191D10
    W32(c.eax, 0x62u);  // 001E396F mov dword ptr [eax], 0x62
loc_001E3975:
    c.esp = c.esp + 0x4u;  // 001E3975 add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x001E397E);  // 001E3978 call [0x009223C4]
    Push(c, c.ecx);  // 001E397E push ecx
    c.edi = c.eax;  // 001E397F mov edi, eax
    c.eax = c.esp;  // 001E3981 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001E3983 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 001E3987 mov [eax], esi
    CallAt(c, 0x00197C10, 0x001E398E);  // 001E3989 call 0x00197C10
    c.esp = c.esp + 0x4u;  // 001E398E add esp, 0x04
    W32(c.eax, c.edi);  // 001E3991 mov [eax], edi
loc_001E3993:
    Push(c, 0xC1165808u);  // 001E3993 push 0xC1165808
    Push(c, c.esi);  // 001E3998 push esi
    CallAt(c, R32(0x922714u), 0x001E399F);  // 001E3999 call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001E399F add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001E39ED;  // 001E39A4 jnz 0x001E39ED
    Push(c, 0x70B89A4u);  // 001E39A6 push 0x70B89A4
    Push(c, c.esi);  // 001E39AB push esi
    CallAt(c, R32(0x922714u), 0x001E39B2);  // 001E39AC call [0x00922714]
    c.esp = c.esp + 0x8u;  // 001E39B2 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001E39ED;  // 001E39B7 jnz 0x001E39ED
    W32(c.esp + 0x60u, 0xC1165808u);  // 001E39B9 mov dword ptr [esp+0x60], 0xC1165808
loc_001E39C1:
    Push(c, c.ecx);  // 001E39C1 push ecx
    c.ecx = c.esp;  // 001E39C2 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001E39C4 mov [esp+0x2C], esp
    Push(c, 0x826F34u);  // 001E39C8 push 0x826F34
    CallAt(c, 0x0011EB50, 0x001E39D2);  // 001E39CD call 0x0011EB50
    c.ecx = R32(c.esp + 0x18u);  // 001E39D2 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 001E39D6 push ecx
    Push(c, c.ecx);  // 001E39D7 push ecx
    c.eax = c.esp;  // 001E39D8 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001E39DA mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001E39DE mov [eax], esi
    CallAt(c, 0x001DB860, 0x001E39E5);  // 001E39E0 call 0x001DB860
    c.esp = c.esp + 0xCu;  // 001E39E5 add esp, 0x0C
    goto loc_001E35D0;  // 001E39E8 jmp 0x001E35D0
loc_001E39ED:
    if (R32(c.esp + 0x60u) != 0x70B89A4u) goto loc_001E39C1;  // 001E39F5 jnz 0x001E39C1
    Push(c, c.ecx);  // 001E39F7 push ecx
    c.ecx = c.esp;  // 001E39F8 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001E39FA mov [esp+0x2C], esp
    Push(c, 0x826F34u);  // 001E39FE push 0x826F34
    CallAt(c, 0x0011EB50, 0x001E3A08);  // 001E3A03 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 001E3A08 mov eax, [esp+0x18]
    Push(c, c.eax);  // 001E3A0C push eax
    Push(c, c.ecx);  // 001E3A0D push ecx
    c.eax = c.esp;  // 001E3A0E mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001E3A10 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001E3A14 mov [eax], esi
    CallAt(c, 0x001DB6C0, 0x001E3A1B);  // 001E3A16 call 0x001DB6C0
    c.esp = c.esp + 0xCu;  // 001E3A1B add esp, 0x0C
    goto loc_001E35D0;  // 001E3A1E jmp 0x001E35D0
loc_001E3A23:
    c.edx = c.esp + 0x10u;  // 001E3A23 lea edx, [esp+0x10]
    Push(c, 0x833B90u);  // 001E3A27 push 0x833B90
    Push(c, c.edx);  // 001E3A2C push edx
    CallAt(c, 0x0011D7C0, 0x001E3A32);  // 001E3A2D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E3A32 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001E3C3F;  // 001E3A37 jnz 0x001E3C3F
    c.eax = c.esp + 0x10u;  // 001E3A3D lea eax, [esp+0x10]
    Push(c, 0x833BA0u);  // 001E3A41 push 0x833BA0
    Push(c, c.eax);  // 001E3A46 push eax
    CallAt(c, 0x0011D7C0, 0x001E3A4C);  // 001E3A47 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E3A4C add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001E3AFB;  // 001E3A51 jnz 0x001E3AFB
    c.ecx = c.esp + 0x10u;  // 001E3A57 lea ecx, [esp+0x10]
    Push(c, 0x833B38u);  // 001E3A5B push 0x833B38
    Push(c, c.ecx);  // 001E3A60 push ecx
    CallAt(c, 0x0011D7C0, 0x001E3A66);  // 001E3A61 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E3A66 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_001E3AFB;  // 001E3A6B jnz 0x001E3AFB
    c.edx = c.esp + 0x10u;  // 001E3A71 lea edx, [esp+0x10]
    Push(c, 0x833B28u);  // 001E3A75 push 0x833B28
    Push(c, c.edx);  // 001E3A7A push edx
    CallAt(c, 0x0011D7C0, 0x001E3A80);  // 001E3A7B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E3A80 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001E3A85 jz 0x001E3AAB
        c.eax = 0xC1165808u;  // 001E3A87 mov eax, 0xC1165808
        Push(c, c.eax);  // 001E3A8C push eax
        Push(c, c.ecx);  // 001E3A8D push ecx
        c.eax = c.esp;  // 001E3A8E mov eax, esp
        W32(c.eax, c.esi);  // 001E3A90 mov [eax], esi
        c.eax = c.esp + 0x34u;  // 001E3A92 lea eax, [esp+0x34]
        W32(c.esp + 0x68u, c.esp);  // 001E3A96 mov [esp+0x68], esp
        Push(c, c.eax);  // 001E3A9A push eax
        CallAt(c, 0x001A1DD0, 0x001E3AA0);  // 001E3A9B call 0x001A1DD0
        c.eax = R32(c.eax);  // 001E3AA0 mov eax, [eax]
        c.esp = c.esp + 0xCu;  // 001E3AA2 add esp, 0x0C
        W32(c.esp + 0x60u, c.eax);  // 001E3AA5 mov [esp+0x60], eax
        goto loc_001E3B23;  // 001E3AA9 jmp 0x001E3B23
    }
    c.ecx = c.esp + 0x10u;  // 001E3AAB lea ecx, [esp+0x10]
    Push(c, 0x833B84u);  // 001E3AAF push 0x833B84
    Push(c, c.ecx);  // 001E3AB4 push ecx
    CallAt(c, 0x0011D7C0, 0x001E3ABA);  // 001E3AB5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001E3ABA add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 001E3ABF jnz 0x001E3AD7
        c.edx = c.esp + 0x10u;  // 001E3AC1 lea edx, [esp+0x10]
        Push(c, 0x833B18u);  // 001E3AC5 push 0x833B18
        Push(c, c.edx);  // 001E3ACA push edx
        CallAt(c, 0x0011D7C0, 0x001E3AD0);  // 001E3ACB call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001E3AD0 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_001E3B1F;  // 001E3AD5 jz 0x001E3B1F
    }
    c.eax = 0x738B1A5u;  // 001E3AD7 mov eax, 0x738B1A5
    Push(c, c.eax);  // 001E3ADC push eax
    Push(c, c.ecx);  // 001E3ADD push ecx
    c.eax = c.esp;  // 001E3ADE mov eax, esp
    W32(c.eax, c.esi);  // 001E3AE0 mov [eax], esi
    c.eax = c.esp + 0x38u;  // 001E3AE2 lea eax, [esp+0x38]
    W32(c.esp + 0x68u, c.esp);  // 001E3AE6 mov [esp+0x68], esp
    Push(c, c.eax);  // 001E3AEA push eax
    CallAt(c, 0x001A1DD0, 0x001E3AF0);  // 001E3AEB call 0x001A1DD0
    c.eax = R32(c.eax);  // 001E3AF0 mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 001E3AF2 add esp, 0x0C
    W32(c.esp + 0x60u, c.eax);  // 001E3AF5 mov [esp+0x60], eax
    goto loc_001E3B23;  // 001E3AF9 jmp 0x001E3B23
loc_001E3AFB:
    c.eax = 0x70B89A4u;  // 001E3AFB mov eax, 0x70B89A4
    Push(c, c.eax);  // 001E3B00 push eax
    Push(c, c.ecx);  // 001E3B01 push ecx
    c.eax = c.esp;  // 001E3B02 mov eax, esp
    c.ecx = c.esp + 0x3Cu;  // 001E3B04 lea ecx, [esp+0x3C]
    W32(c.esp + 0x68u, c.esp);  // 001E3B08 mov [esp+0x68], esp
    Push(c, c.ecx);  // 001E3B0C push ecx
    W32(c.eax, c.esi);  // 001E3B0D mov [eax], esi
    CallAt(c, 0x001A1DD0, 0x001E3B14);  // 001E3B0F call 0x001A1DD0
    c.eax = R32(c.eax);  // 001E3B14 mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 001E3B16 add esp, 0x0C
    W32(c.esp + 0x60u, c.eax);  // 001E3B19 mov [esp+0x60], eax
    goto loc_001E3B23;  // 001E3B1D jmp 0x001E3B23
loc_001E3B1F:
    c.eax = R32(c.esp + 0x60u);  // 001E3B1F mov eax, [esp+0x60]
loc_001E3B23:
    if (c.eax == 0x70B89A4u) {  // 001E3B28 jnz 0x001E3B40
        Push(c, c.ecx);  // 001E3B2A push ecx
        c.eax = c.esp;  // 001E3B2B mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001E3B2D mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001E3B31 mov [eax], esi
        CallAt(c, 0x001DABF0, 0x001E3B38);  // 001E3B33 call 0x001DABF0
        c.esp = c.esp + 0x4u;  // 001E3B38 add esp, 0x04
        goto loc_001E35D0;  // 001E3B3B jmp 0x001E35D0
    }
    if (c.eax == 0xC1165808u) {  // 001E3B45 jnz 0x001E3B5D
        Push(c, c.ecx);  // 001E3B47 push ecx
        c.eax = c.esp;  // 001E3B48 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001E3B4A mov [esp+0x2C], esp
        W32(c.eax, c.esi);  // 001E3B4E mov [eax], esi
        CallAt(c, 0x001DB090, 0x001E3B55);  // 001E3B50 call 0x001DB090
        c.esp = c.esp + 0x4u;  // 001E3B55 add esp, 0x04
        goto loc_001E35D0;  // 001E3B58 jmp 0x001E35D0
    }
    if (c.eax != 0x738B1A5u) goto loc_001E35D0;  // 001E3B62 jnz 0x001E35D0
    Push(c, c.ecx);  // 001E3B68 push ecx
    c.eax = c.esp;  // 001E3B69 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 001E3B6B mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 001E3B6F mov [eax], esi
    CallAt(c, 0x001CF570, 0x001E3B76);  // 001E3B71 call 0x001CF570
loc_001E3B76:
    c.eax = 0x385D90u;  // 001E3B76 mov eax, 0x385D90
    Push(c, c.eax);  // 001E3B7B push eax
    c.ecx = 0x70B89A4u;  // 001E3B7C mov ecx, 0x70B89A4
    Push(c, c.ecx);  // 001E3B81 push ecx
    Push(c, c.ecx);  // 001E3B82 push ecx
    c.eax = c.esp;  // 001E3B83 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001E3B85 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 001E3B89 mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001E3B90);  // 001E3B8B call 0x001A00C0
    c.esp = c.esp + 0xCu;  // 001E3B90 add esp, 0x0C
    Push(c, 0x826CD8u);  // 001E3B93 push 0x826CD8
    c.ecx = c.esp + 0x28u;  // 001E3B98 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001E3BA1);  // 001E3B9C call 0x0011EB50
    Push(c, c.eax);  // 001E3BA1 push eax
    Push(c, c.ecx);  // 001E3BA2 push ecx
    c.eax = c.esp;  // 001E3BA3 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 001E3BA5 mov [esp+0x3C], esp
    Push(c, 0x1E3430u);  // 001E3BA9 push 0x1E3430
    Push(c, 0x0u);  // 001E3BAE push 0x00
    Push(c, 0x0u);  // 001E3BB0 push 0x00
    Push(c, 0x0u);  // 001E3BB2 push 0x00
    Push(c, 0x0u);  // 001E3BB4 push 0x00
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 001E3BB6 mov byte ptr [esp+0x74], 0x02
    W32(c.eax, c.esi);  // 001E3BBB mov [eax], esi
    CallAt(c, 0x0045B2B0, 0x001E3BC2);  // 001E3BBD call 0x0045B2B0
    c.esp = c.esp + 0x1Cu;  // 001E3BC2 add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 001E3BC5 lea ecx, [esp+0x24]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 001E3BC9 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x001E3BD3);  // 001E3BCE call 0x0011D640
    c.eax = R32(c.esp + 0x60u);  // 001E3BD3 mov eax, [esp+0x60]
    if (c.eax != 0x70B89A4u) goto loc_001E3C13;  // 001E3BDC jnz 0x001E3C13
    Push(c, c.ecx);  // 001E3BDE push ecx
    c.eax = c.esp;  // 001E3BDF mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 001E3BE1 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 001E3BE5 mov [eax], esi
    CallAt(c, 0x001DABF0, 0x001E3BEC);  // 001E3BE7 call 0x001DABF0
loc_001E3BEC:
    c.esp = c.esp + 0x4u;  // 001E3BEC add esp, 0x04
loc_001E3BEF:
    c.ecx = c.esp + 0x10u;  // 001E3BEF lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 001E3BF3 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001E3C00);  // 001E3BFB call 0x0011D640
    c.ecx = R32(c.esp + 0x50u);  // 001E3C00 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 001E3C04 pop edi
    c.esi = Pop(c);  // 001E3C05 pop esi
    c.ebp = Pop(c);  // 001E3C06 pop ebp
    W32(c.fs_base, c.ecx);  // 001E3C07 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001E3C0E pop ebx
    c.esp = c.esp + 0x4Cu;  // 001E3C0F add esp, 0x4C
    return Ret(c);  // 001E3C12 ret
loc_001E3C13:
    if (c.eax == 0xC1165808u) {  // 001E3C18 jnz 0x001E3C2A
        Push(c, c.ecx);  // 001E3C1A push ecx
        c.eax = c.esp;  // 001E3C1B mov eax, esp
        W32(c.esp + 0x64u, c.esp);  // 001E3C1D mov [esp+0x64], esp
        W32(c.eax, c.esi);  // 001E3C21 mov [eax], esi
        CallAt(c, 0x001DB090, 0x001E3C28);  // 001E3C23 call 0x001DB090
        goto loc_001E3BEC;  // 001E3C28 jmp 0x001E3BEC
    }
    if (c.eax != 0x8367FCu) goto loc_001E3BEF;  // 001E3C2F jnz 0x001E3BEF
    Push(c, c.ecx);  // 001E3C31 push ecx
    c.eax = c.esp;  // 001E3C32 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 001E3C34 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 001E3C38 mov [eax], esi
    CallAt(c, 0x001CF570, 0x001E3C3F);  // 001E3C3A call 0x001CF570
loc_001E3C3F:
    Push(c, c.ecx);  // 001E3C3F push ecx
    c.eax = c.esp;  // 001E3C40 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 001E3C42 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 001E3C46 mov [eax], esi
    CallAt(c, 0x001C0460, 0x001E3C4D);  // 001E3C48 call 0x001C0460
loc_001E3C4D:
    c.esp = c.esp + 0x4u;  // 001E3C4D add esp, 0x04
    Push(c, c.ecx);  // 001E3C50 push ecx
    c.eax = c.esp;  // 001E3C51 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 001E3C53 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 001E3C57 mov [eax], esi
    CallAt(c, 0x001C0C10, 0x001E3C5E);  // 001E3C59 call 0x001C0C10
    goto loc_001E3C4D;  // 001E3C5E jmp 0x001E3C4D
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(001E0C90) { decomp::BroScr_SetupSpawnedAi(ctx); }
DECOMP_FUNC(001E3520) { decomp::BroScr_AnimScript_Stop(ctx); }
