// script / ORAN mission section, agent 1 round 84: oran level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_oran_zones_zone_override_Wait_46EE10 (0046EE10): the texts oran_zones::zone_override, oran_zone04, oran_zone03, oran_zone06b, oran_zone06a, oran_zone06c, oran_zone06d, oran_zone07, oran_zone20a, oran_zone08b, oran_zone08c, oran_zone08d, oran_zone08a, oran_zone09; calls ScrHandle_GetString2B50, Scr_HashScriptString, ScriptString_Release, Scr_Wait, Scr_HashName, ScriptString_FromText, Scr_WaitOnObjectNoFlag; the script interface's 0x9221C0, 0x922494, 0x9224A4, 0x9224A8, 0x9221BC; an SEH frame
void BroLvl_oran_zones_zone_override_Wait_46EE10(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0046EE10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0046EE16 push 0xFFFFFFFF
    Push(c, 0x33FBC7u);  // 0046EE18 push 0x33FBC7
    Push(c, c.eax);  // 0046EE1D push eax
    c.eax = R32(0x921D04u);  // 0046EE1E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 0046EE23 mov fs:[0x00000000], esp
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x9D1u)));  // 0046EE2A mov al, byte ptr [eax+0x9D1]
    c.esp = c.esp - 0xCu;  // 0046EE30 sub esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_0046FF49;  // 0046EE35 jnz 0x0046FF49
    Push(c, c.esi);  // 0046EE3B push esi
    c.ecx = c.esp + 0x8u;  // 0046EE3C lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0046EE40 push ecx
    c.ecx = c.esp + 0x24u;  // 0046EE41 lea ecx, [esp+0x24]
    CallAt(c, 0x00119EF0, 0x0046EE4A);  // 0046EE45 call 0x00119EF0
    Push(c, c.eax);  // 0046EE4A push eax
    c.edx = c.esp + 0x8u;  // 0046EE4B lea edx, [esp+0x08]
    Push(c, c.edx);  // 0046EE4F push edx
    W32(c.esp + 0x20u, 0x0u);  // 0046EE50 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D8B0, 0x0046EE5D);  // 0046EE58 call 0x0011D8B0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0046EE5D or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0046EE60 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0046EE63 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 0046EE67 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0046EE70);  // 0046EE6B call 0x0011D640
    c.eax = R32(0x921D04u);  // 0046EE70 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8B4u);  // 0046EE75 mov ecx, [eax+0x8B4]
    if (c.ecx == R32(c.esp + 0x4u)) {  // 0046EE7F jnz 0x0046EE9E
        Push(c, 0x3DCCCCCDu);  // 0046EE81 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x0046EE8B);  // 0046EE86 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0046EE8B add esp, 0x04
        c.esi = Pop(c);  // 0046EE8E pop esi
        c.ecx = R32(c.esp + 0xCu);  // 0046EE8F mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 0046EE93 mov fs:[0x00000000], ecx
        c.esp = c.esp + 0x18u;  // 0046EE9A add esp, 0x18
        return Ret(c);  // 0046EE9D ret
    }
    Push(c, c.edi);  // 0046EE9E push edi
    c.edx = c.esp + 0xCu;  // 0046EE9F lea edx, [esp+0x0C]
    Push(c, 0x7F961Cu);  // 0046EEA3 push 0x7F961C
    Push(c, c.edx);  // 0046EEA8 push edx
    W8(c.eax + 0x9D1u, uint8_t(0x1u));  // 0046EEA9 mov byte ptr [eax+0x9D1], 0x01
    CallAt(c, 0x0011D890, 0x0046EEB5);  // 0046EEB0 call 0x0011D890
    c.eax = R32(c.eax);  // 0046EEB5 mov eax, [eax]
    c.edi = R32(c.esp + 0x2Cu);  // 0046EEB7 mov edi, [esp+0x2C]
    Push(c, c.eax);  // 0046EEBB push eax
    Push(c, 0xE2A210CFu);  // 0046EEBC push 0xE2A210CF
    Push(c, c.edi);  // 0046EEC1 push edi
    CallAt(c, R32(0x9221C0u), 0x0046EEC8);  // 0046EEC2 call [0x009221C0]
    c.eax = R32(c.esp + 0x1Cu);  // 0046EEC8 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x14u;  // 0046EECC add esp, 0x14
    if (c.eax == 0xD4C87C44u) goto loc_0046FDA3;  // 0046EED4 jz 0x0046FDA3
    if (c.eax == 0xD4C87C47u) goto loc_0046FDA3;  // 0046EEDF jz 0x0046FDA3
    if (c.eax == 0x2EA643E2u) {  // 0046EEEA jnz 0x0046F0BA
        Push(c, 0x7F9610u);  // 0046EEF0 push 0x7F9610
        c.ecx = c.esp + 0x10u;  // 0046EEF5 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046EEFE);  // 0046EEF9 call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046EEFE lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046EF02 push eax
        W32(c.esp + 0x20u, 0x7u);  // 0046EF03 mov dword ptr [esp+0x20], 0x07
        CallAt(c, R32(0x922494u), 0x0046EF11);  // 0046EF0B call [0x00922494]
        Push(c, 0xBF800000u);  // 0046EF11 push 0xBF800000
        Push(c, c.eax);  // 0046EF16 push eax
        CallAt(c, R32(0x9224A4u), 0x0046EF1D);  // 0046EF17 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046EF1D add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046EF20 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046EF24 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046EF2D);  // 0046EF28 call 0x0011D640
        Push(c, 0x7F9604u);  // 0046EF2D push 0x7F9604
        c.ecx = c.esp + 0x10u;  // 0046EF32 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046EF3B);  // 0046EF36 call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0046EF3B lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046EF3F push ecx
        W32(c.esp + 0x20u, 0x8u);  // 0046EF40 mov dword ptr [esp+0x20], 0x08
        CallAt(c, R32(0x922494u), 0x0046EF4E);  // 0046EF48 call [0x00922494]
        Push(c, 0xBF800000u);  // 0046EF4E push 0xBF800000
        Push(c, c.eax);  // 0046EF53 push eax
        CallAt(c, R32(0x9224A4u), 0x0046EF5A);  // 0046EF54 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046EF5A add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046EF5D lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046EF61 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046EF6A);  // 0046EF65 call 0x0011D640
        Push(c, 0x7F95F4u);  // 0046EF6A push 0x7F95F4
        c.ecx = c.esp + 0x10u;  // 0046EF6F lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046EF78);  // 0046EF73 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0046EF78 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046EF7C push edx
        W32(c.esp + 0x20u, 0x9u);  // 0046EF7D mov dword ptr [esp+0x20], 0x09
        CallAt(c, R32(0x922494u), 0x0046EF8B);  // 0046EF85 call [0x00922494]
        Push(c, 0x0u);  // 0046EF8B push 0x00
        Push(c, c.eax);  // 0046EF8D push eax
        CallAt(c, R32(0x9224A4u), 0x0046EF94);  // 0046EF8E call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046EF94 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046EF97 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046EF9B mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046EFA4);  // 0046EF9F call 0x0011D640
        Push(c, 0x7F95E4u);  // 0046EFA4 push 0x7F95E4
        c.ecx = c.esp + 0x10u;  // 0046EFA9 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046EFB2);  // 0046EFAD call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046EFB2 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046EFB6 push eax
        W32(c.esp + 0x20u, 0xAu);  // 0046EFB7 mov dword ptr [esp+0x20], 0x0A
        CallAt(c, R32(0x922494u), 0x0046EFC5);  // 0046EFBF call [0x00922494]
        Push(c, 0x0u);  // 0046EFC5 push 0x00
        Push(c, c.eax);  // 0046EFC7 push eax
        CallAt(c, R32(0x9224A4u), 0x0046EFCE);  // 0046EFC8 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046EFCE add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046EFD1 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046EFD5 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046EFDE);  // 0046EFD9 call 0x0011D640
        Push(c, 0x7F95D4u);  // 0046EFDE push 0x7F95D4
        c.ecx = c.esp + 0x10u;  // 0046EFE3 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046EFEC);  // 0046EFE7 call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0046EFEC lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046EFF0 push ecx
        W32(c.esp + 0x20u, 0xBu);  // 0046EFF1 mov dword ptr [esp+0x20], 0x0B
        CallAt(c, R32(0x922494u), 0x0046EFFF);  // 0046EFF9 call [0x00922494]
        Push(c, 0x0u);  // 0046EFFF push 0x00
        Push(c, c.eax);  // 0046F001 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F008);  // 0046F002 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F008 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F00B lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F00F mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F018);  // 0046F013 call 0x0011D640
        Push(c, 0x7F95C4u);  // 0046F018 push 0x7F95C4
        c.ecx = c.esp + 0x10u;  // 0046F01D lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F026);  // 0046F021 call 0x0011EB50
        W32(c.esp + 0x1Cu, 0xCu);  // 0046F026 mov dword ptr [esp+0x1C], 0x0C
        c.edx = c.esp + 0xCu;  // 0046F02E lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046F032 push edx
        CallAt(c, R32(0x922494u), 0x0046F039);  // 0046F033 call [0x00922494]
        Push(c, 0x0u);  // 0046F039 push 0x00
        Push(c, c.eax);  // 0046F03B push eax
        CallAt(c, R32(0x9224A4u), 0x0046F042);  // 0046F03C call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F042 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F045 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F049 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F052);  // 0046F04D call 0x0011D640
        Push(c, 0x7F95B8u);  // 0046F052 push 0x7F95B8
        c.ecx = c.esp + 0x10u;  // 0046F057 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F060);  // 0046F05B call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046F060 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046F064 push eax
        W32(c.esp + 0x20u, 0xDu);  // 0046F065 mov dword ptr [esp+0x20], 0x0D
        CallAt(c, R32(0x922494u), 0x0046F073);  // 0046F06D call [0x00922494]
        Push(c, 0x3F800000u);  // 0046F073 push 0x3F800000
        Push(c, c.eax);  // 0046F078 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F07F);  // 0046F079 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F07F add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F082 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F086 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F08F);  // 0046F08A call 0x0011D640
        Push(c, 0x7F95A8u);  // 0046F08F push 0x7F95A8
        c.ecx = c.esp + 0x10u;  // 0046F094 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F09D);  // 0046F098 call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0046F09D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046F0A1 push ecx
        W32(c.esp + 0x20u, 0xEu);  // 0046F0A2 mov dword ptr [esp+0x20], 0x0E
        CallAt(c, R32(0x922494u), 0x0046F0B0);  // 0046F0AA call [0x00922494]
        Push(c, 0x3F800000u);  // 0046F0B0 push 0x3F800000
        goto loc_0046FEE8;  // 0046F0B5 jmp 0x0046FEE8
    }
    if (c.eax == 0xD4C87C04u) goto loc_0046FC1B;  // 0046F0BF jz 0x0046FC1B
    if (c.eax == 0xD4C87C07u) goto loc_0046FC1B;  // 0046F0CA jz 0x0046FC1B
    if (c.eax == 0x2EA643E4u) {  // 0046F0D5 jnz 0x0046F317
        Push(c, 0x7F95E4u);  // 0046F0DB push 0x7F95E4
        c.ecx = c.esp + 0x10u;  // 0046F0E0 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F0E9);  // 0046F0E4 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0046F0E9 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046F0ED push edx
        W32(c.esp + 0x20u, 0x16u);  // 0046F0EE mov dword ptr [esp+0x20], 0x16
        CallAt(c, R32(0x922494u), 0x0046F0FC);  // 0046F0F6 call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F0FC push 0xBF800000
        Push(c, c.eax);  // 0046F101 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F108);  // 0046F102 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F108 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F10B lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F10F mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F118);  // 0046F113 call 0x0011D640
        Push(c, 0x7F95F4u);  // 0046F118 push 0x7F95F4
        c.ecx = c.esp + 0x10u;  // 0046F11D lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F126);  // 0046F121 call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046F126 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046F12A push eax
        W32(c.esp + 0x20u, 0x17u);  // 0046F12B mov dword ptr [esp+0x20], 0x17
        CallAt(c, R32(0x922494u), 0x0046F139);  // 0046F133 call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F139 push 0xBF800000
        Push(c, c.eax);  // 0046F13E push eax
        CallAt(c, R32(0x9224A4u), 0x0046F145);  // 0046F13F call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F145 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F148 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F14C mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F155);  // 0046F150 call 0x0011D640
        Push(c, 0x7F9598u);  // 0046F155 push 0x7F9598
        c.ecx = c.esp + 0x10u;  // 0046F15A lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F163);  // 0046F15E call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0046F163 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046F167 push ecx
        W32(c.esp + 0x20u, 0x18u);  // 0046F168 mov dword ptr [esp+0x20], 0x18
        CallAt(c, R32(0x922494u), 0x0046F176);  // 0046F170 call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F176 push 0xBF800000
        Push(c, c.eax);  // 0046F17B push eax
        CallAt(c, R32(0x9224A4u), 0x0046F182);  // 0046F17C call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F182 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F185 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F189 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F192);  // 0046F18D call 0x0011D640
        Push(c, 0x7F9588u);  // 0046F192 push 0x7F9588
        c.ecx = c.esp + 0x10u;  // 0046F197 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F1A0);  // 0046F19B call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0046F1A0 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046F1A4 push edx
        W32(c.esp + 0x20u, 0x19u);  // 0046F1A5 mov dword ptr [esp+0x20], 0x19
        CallAt(c, R32(0x922494u), 0x0046F1B3);  // 0046F1AD call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F1B3 push 0xBF800000
        Push(c, c.eax);  // 0046F1B8 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F1BF);  // 0046F1B9 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F1BF add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F1C2 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F1C6 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F1CF);  // 0046F1CA call 0x0011D640
        Push(c, 0x7F9520u);  // 0046F1CF push 0x7F9520
        c.ecx = c.esp + 0x10u;  // 0046F1D4 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F1DD);  // 0046F1D8 call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046F1DD lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046F1E1 push eax
        W32(c.esp + 0x20u, 0x1Au);  // 0046F1E2 mov dword ptr [esp+0x20], 0x1A
        CallAt(c, R32(0x922494u), 0x0046F1F0);  // 0046F1EA call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F1F0 push 0xBF800000
        Push(c, c.eax);  // 0046F1F5 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F1FC);  // 0046F1F6 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F1FC add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F1FF lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F203 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F20C);  // 0046F207 call 0x0011D640
        Push(c, 0x7F95D4u);  // 0046F20C push 0x7F95D4
        c.ecx = c.esp + 0x10u;  // 0046F211 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F21A);  // 0046F215 call 0x0011EB50
        W32(c.esp + 0x1Cu, 0x1Bu);  // 0046F21A mov dword ptr [esp+0x1C], 0x1B
        c.ecx = c.esp + 0xCu;  // 0046F222 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046F226 push ecx
        CallAt(c, R32(0x922494u), 0x0046F22D);  // 0046F227 call [0x00922494]
        Push(c, 0x3F800000u);  // 0046F22D push 0x3F800000
        Push(c, c.eax);  // 0046F232 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F239);  // 0046F233 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F239 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F23C lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F240 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F249);  // 0046F244 call 0x0011D640
        Push(c, 0x7F95C4u);  // 0046F249 push 0x7F95C4
        c.ecx = c.esp + 0x10u;  // 0046F24E lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F257);  // 0046F252 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0046F257 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046F25B push edx
        W32(c.esp + 0x20u, 0x1Cu);  // 0046F25C mov dword ptr [esp+0x20], 0x1C
        CallAt(c, R32(0x922494u), 0x0046F26A);  // 0046F264 call [0x00922494]
        Push(c, 0x0u);  // 0046F26A push 0x00
        Push(c, c.eax);  // 0046F26C push eax
        CallAt(c, R32(0x9224A4u), 0x0046F273);  // 0046F26D call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F273 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F276 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F27A mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F283);  // 0046F27E call 0x0011D640
        Push(c, 0x7F95B8u);  // 0046F283 push 0x7F95B8
        c.ecx = c.esp + 0x10u;  // 0046F288 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F291);  // 0046F28C call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046F291 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046F295 push eax
        W32(c.esp + 0x20u, 0x1Du);  // 0046F296 mov dword ptr [esp+0x20], 0x1D
        CallAt(c, R32(0x922494u), 0x0046F2A4);  // 0046F29E call [0x00922494]
        Push(c, 0x0u);  // 0046F2A4 push 0x00
        Push(c, c.eax);  // 0046F2A6 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F2AD);  // 0046F2A7 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F2AD add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F2B0 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F2B4 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F2BD);  // 0046F2B8 call 0x0011D640
        Push(c, 0x7F95A8u);  // 0046F2BD push 0x7F95A8
        c.ecx = c.esp + 0x10u;  // 0046F2C2 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F2CB);  // 0046F2C6 call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0046F2CB lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046F2CF push ecx
        W32(c.esp + 0x20u, 0x1Eu);  // 0046F2D0 mov dword ptr [esp+0x20], 0x1E
        CallAt(c, R32(0x922494u), 0x0046F2DE);  // 0046F2D8 call [0x00922494]
        Push(c, 0x0u);  // 0046F2DE push 0x00
        Push(c, c.eax);  // 0046F2E0 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F2E7);  // 0046F2E1 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F2E7 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F2EA lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F2EE mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F2F7);  // 0046F2F2 call 0x0011D640
        Push(c, 0x7F9578u);  // 0046F2F7 push 0x7F9578
        c.ecx = c.esp + 0x10u;  // 0046F2FC lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F305);  // 0046F300 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0046F305 lea edx, [esp+0x0C]
        W32(c.esp + 0x1Cu, 0x1Fu);  // 0046F309 mov dword ptr [esp+0x1C], 0x1F
        Push(c, c.edx);  // 0046F311 push edx
        goto loc_0046FEE0;  // 0046F312 jmp 0x0046FEE0
    }
    if (c.eax == 0x2EA643E5u) {  // 0046F31C jnz 0x0046F55B
        Push(c, 0x7F95E4u);  // 0046F322 push 0x7F95E4
        c.ecx = c.esp + 0x10u;  // 0046F327 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F330);  // 0046F32B call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046F330 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046F334 push eax
        W32(c.esp + 0x20u, 0x20u);  // 0046F335 mov dword ptr [esp+0x20], 0x20
        CallAt(c, R32(0x922494u), 0x0046F343);  // 0046F33D call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F343 push 0xBF800000
        Push(c, c.eax);  // 0046F348 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F34F);  // 0046F349 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F34F add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F352 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F356 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F35F);  // 0046F35A call 0x0011D640
        Push(c, 0x7F95F4u);  // 0046F35F push 0x7F95F4
        c.ecx = c.esp + 0x10u;  // 0046F364 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F36D);  // 0046F368 call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0046F36D lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046F371 push ecx
        W32(c.esp + 0x20u, 0x21u);  // 0046F372 mov dword ptr [esp+0x20], 0x21
        CallAt(c, R32(0x922494u), 0x0046F380);  // 0046F37A call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F380 push 0xBF800000
        Push(c, c.eax);  // 0046F385 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F38C);  // 0046F386 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F38C add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F38F lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F393 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F39C);  // 0046F397 call 0x0011D640
        Push(c, 0x7F95D4u);  // 0046F39C push 0x7F95D4
        c.ecx = c.esp + 0x10u;  // 0046F3A1 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F3AA);  // 0046F3A5 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0046F3AA lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046F3AE push edx
        W32(c.esp + 0x20u, 0x22u);  // 0046F3AF mov dword ptr [esp+0x20], 0x22
        CallAt(c, R32(0x922494u), 0x0046F3BD);  // 0046F3B7 call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F3BD push 0xBF800000
        Push(c, c.eax);  // 0046F3C2 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F3C9);  // 0046F3C3 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F3C9 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F3CC lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F3D0 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F3D9);  // 0046F3D4 call 0x0011D640
        Push(c, 0x7F95C4u);  // 0046F3D9 push 0x7F95C4
        c.ecx = c.esp + 0x10u;  // 0046F3DE lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F3E7);  // 0046F3E2 call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046F3E7 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046F3EB push eax
        W32(c.esp + 0x20u, 0x23u);  // 0046F3EC mov dword ptr [esp+0x20], 0x23
        CallAt(c, R32(0x922494u), 0x0046F3FA);  // 0046F3F4 call [0x00922494]
        Push(c, 0x0u);  // 0046F3FA push 0x00
        Push(c, c.eax);  // 0046F3FC push eax
        CallAt(c, R32(0x9224A4u), 0x0046F403);  // 0046F3FD call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F403 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F406 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F40A mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F413);  // 0046F40E call 0x0011D640
        Push(c, 0x7F9588u);  // 0046F413 push 0x7F9588
        c.ecx = c.esp + 0x10u;  // 0046F418 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F421);  // 0046F41C call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0046F421 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046F425 push ecx
        W32(c.esp + 0x20u, 0x24u);  // 0046F426 mov dword ptr [esp+0x20], 0x24
        CallAt(c, R32(0x922494u), 0x0046F434);  // 0046F42E call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F434 push 0xBF800000
        Push(c, c.eax);  // 0046F439 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F440);  // 0046F43A call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F440 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F443 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F447 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F450);  // 0046F44B call 0x0011D640
        Push(c, 0x7F9520u);  // 0046F450 push 0x7F9520
        c.ecx = c.esp + 0x10u;  // 0046F455 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F45E);  // 0046F459 call 0x0011EB50
        W32(c.esp + 0x1Cu, 0x25u);  // 0046F45E mov dword ptr [esp+0x1C], 0x25
        c.edx = c.esp + 0xCu;  // 0046F466 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046F46A push edx
        CallAt(c, R32(0x922494u), 0x0046F471);  // 0046F46B call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F471 push 0xBF800000
        Push(c, c.eax);  // 0046F476 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F47D);  // 0046F477 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F47D add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F480 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F484 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F48D);  // 0046F488 call 0x0011D640
        Push(c, 0x7F95B8u);  // 0046F48D push 0x7F95B8
        c.ecx = c.esp + 0x10u;  // 0046F492 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F49B);  // 0046F496 call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046F49B lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046F49F push eax
        W32(c.esp + 0x20u, 0x26u);  // 0046F4A0 mov dword ptr [esp+0x20], 0x26
        CallAt(c, R32(0x922494u), 0x0046F4AE);  // 0046F4A8 call [0x00922494]
        Push(c, 0x0u);  // 0046F4AE push 0x00
        Push(c, c.eax);  // 0046F4B0 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F4B7);  // 0046F4B1 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F4B7 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F4BA lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F4BE mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F4C7);  // 0046F4C2 call 0x0011D640
        Push(c, 0x7F95A8u);  // 0046F4C7 push 0x7F95A8
        c.ecx = c.esp + 0x10u;  // 0046F4CC lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F4D5);  // 0046F4D0 call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0046F4D5 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046F4D9 push ecx
        W32(c.esp + 0x20u, 0x27u);  // 0046F4DA mov dword ptr [esp+0x20], 0x27
        CallAt(c, R32(0x922494u), 0x0046F4E8);  // 0046F4E2 call [0x00922494]
        Push(c, 0x0u);  // 0046F4E8 push 0x00
        Push(c, c.eax);  // 0046F4EA push eax
        CallAt(c, R32(0x9224A4u), 0x0046F4F1);  // 0046F4EB call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F4F1 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F4F4 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F4F8 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F501);  // 0046F4FC call 0x0011D640
        Push(c, 0x7F9578u);  // 0046F501 push 0x7F9578
        c.ecx = c.esp + 0x10u;  // 0046F506 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F50F);  // 0046F50A call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0046F50F lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046F513 push edx
        W32(c.esp + 0x20u, 0x28u);  // 0046F514 mov dword ptr [esp+0x20], 0x28
        CallAt(c, R32(0x922494u), 0x0046F522);  // 0046F51C call [0x00922494]
        Push(c, 0x0u);  // 0046F522 push 0x00
        Push(c, c.eax);  // 0046F524 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F52B);  // 0046F525 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F52B add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F52E lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F532 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F53B);  // 0046F536 call 0x0011D640
        Push(c, 0x7F9598u);  // 0046F53B push 0x7F9598
        c.ecx = c.esp + 0x10u;  // 0046F540 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F549);  // 0046F544 call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046F549 lea eax, [esp+0x0C]
        W32(c.esp + 0x1Cu, 0x29u);  // 0046F54D mov dword ptr [esp+0x1C], 0x29
        Push(c, c.eax);  // 0046F555 push eax
        goto loc_0046FEE0;  // 0046F556 jmp 0x0046FEE0
    }
    if (c.eax == 0x2EA643E6u) {  // 0046F560 jnz 0x0046F79D
        Push(c, 0x7F95E4u);  // 0046F566 push 0x7F95E4
        c.ecx = c.esp + 0x10u;  // 0046F56B lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F574);  // 0046F56F call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0046F574 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046F578 push ecx
        W32(c.esp + 0x20u, 0x2Au);  // 0046F579 mov dword ptr [esp+0x20], 0x2A
        CallAt(c, R32(0x922494u), 0x0046F587);  // 0046F581 call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F587 push 0xBF800000
        Push(c, c.eax);  // 0046F58C push eax
        CallAt(c, R32(0x9224A4u), 0x0046F593);  // 0046F58D call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F593 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F596 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F59A mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F5A3);  // 0046F59E call 0x0011D640
        Push(c, 0x7F95F4u);  // 0046F5A3 push 0x7F95F4
        c.ecx = c.esp + 0x10u;  // 0046F5A8 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F5B1);  // 0046F5AC call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0046F5B1 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046F5B5 push edx
        W32(c.esp + 0x20u, 0x2Bu);  // 0046F5B6 mov dword ptr [esp+0x20], 0x2B
        CallAt(c, R32(0x922494u), 0x0046F5C4);  // 0046F5BE call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F5C4 push 0xBF800000
        Push(c, c.eax);  // 0046F5C9 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F5D0);  // 0046F5CA call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F5D0 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F5D3 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F5D7 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F5E0);  // 0046F5DB call 0x0011D640
        Push(c, 0x7F95D4u);  // 0046F5E0 push 0x7F95D4
        c.ecx = c.esp + 0x10u;  // 0046F5E5 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F5EE);  // 0046F5E9 call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046F5EE lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046F5F2 push eax
        W32(c.esp + 0x20u, 0x2Cu);  // 0046F5F3 mov dword ptr [esp+0x20], 0x2C
        CallAt(c, R32(0x922494u), 0x0046F601);  // 0046F5FB call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F601 push 0xBF800000
        Push(c, c.eax);  // 0046F606 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F60D);  // 0046F607 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F60D add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F610 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F614 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F61D);  // 0046F618 call 0x0011D640
        Push(c, 0x7F95C4u);  // 0046F61D push 0x7F95C4
        c.ecx = c.esp + 0x10u;  // 0046F622 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F62B);  // 0046F626 call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0046F62B lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046F62F push ecx
        W32(c.esp + 0x20u, 0x2Du);  // 0046F630 mov dword ptr [esp+0x20], 0x2D
        CallAt(c, R32(0x922494u), 0x0046F63E);  // 0046F638 call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F63E push 0xBF800000
        Push(c, c.eax);  // 0046F643 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F64A);  // 0046F644 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F64A add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F64D lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F651 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F65A);  // 0046F655 call 0x0011D640
        Push(c, 0x7F95A8u);  // 0046F65A push 0x7F95A8
        c.ecx = c.esp + 0x10u;  // 0046F65F lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F668);  // 0046F663 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0046F668 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046F66C push edx
        W32(c.esp + 0x20u, 0x2Eu);  // 0046F66D mov dword ptr [esp+0x20], 0x2E
        CallAt(c, R32(0x922494u), 0x0046F67B);  // 0046F675 call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F67B push 0xBF800000
        Push(c, c.eax);  // 0046F680 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F687);  // 0046F681 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F687 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F68A lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F68E mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F697);  // 0046F692 call 0x0011D640
        Push(c, 0x7F95B8u);  // 0046F697 push 0x7F95B8
        c.ecx = c.esp + 0x10u;  // 0046F69C lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F6A5);  // 0046F6A0 call 0x0011EB50
        W32(c.esp + 0x1Cu, 0x2Fu);  // 0046F6A5 mov dword ptr [esp+0x1C], 0x2F
        c.eax = c.esp + 0xCu;  // 0046F6AD lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046F6B1 push eax
        CallAt(c, R32(0x922494u), 0x0046F6B8);  // 0046F6B2 call [0x00922494]
        Push(c, 0x3F800000u);  // 0046F6B8 push 0x3F800000
        Push(c, c.eax);  // 0046F6BD push eax
        CallAt(c, R32(0x9224A4u), 0x0046F6C4);  // 0046F6BE call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F6C4 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F6C7 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F6CB mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F6D4);  // 0046F6CF call 0x0011D640
        Push(c, 0x7F9578u);  // 0046F6D4 push 0x7F9578
        c.ecx = c.esp + 0x10u;  // 0046F6D9 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F6E2);  // 0046F6DD call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0046F6E2 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046F6E6 push ecx
        W32(c.esp + 0x20u, 0x30u);  // 0046F6E7 mov dword ptr [esp+0x20], 0x30
        CallAt(c, R32(0x922494u), 0x0046F6F5);  // 0046F6EF call [0x00922494]
        Push(c, 0x0u);  // 0046F6F5 push 0x00
        Push(c, c.eax);  // 0046F6F7 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F6FE);  // 0046F6F8 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F6FE add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F701 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F705 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F70E);  // 0046F709 call 0x0011D640
        Push(c, 0x7F9598u);  // 0046F70E push 0x7F9598
        c.ecx = c.esp + 0x10u;  // 0046F713 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F71C);  // 0046F717 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0046F71C lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046F720 push edx
        W32(c.esp + 0x20u, 0x31u);  // 0046F721 mov dword ptr [esp+0x20], 0x31
        CallAt(c, R32(0x922494u), 0x0046F72F);  // 0046F729 call [0x00922494]
        Push(c, 0x0u);  // 0046F72F push 0x00
        Push(c, c.eax);  // 0046F731 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F738);  // 0046F732 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F738 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F73B lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F73F mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F748);  // 0046F743 call 0x0011D640
        Push(c, 0x7F9588u);  // 0046F748 push 0x7F9588
        c.ecx = c.esp + 0x10u;  // 0046F74D lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F756);  // 0046F751 call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046F756 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046F75A push eax
        W32(c.esp + 0x20u, 0x32u);  // 0046F75B mov dword ptr [esp+0x20], 0x32
        CallAt(c, R32(0x922494u), 0x0046F769);  // 0046F763 call [0x00922494]
        Push(c, 0x0u);  // 0046F769 push 0x00
        Push(c, c.eax);  // 0046F76B push eax
        CallAt(c, R32(0x9224A4u), 0x0046F772);  // 0046F76C call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F772 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F775 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F779 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F782);  // 0046F77D call 0x0011D640
        Push(c, 0x7F9520u);  // 0046F782 push 0x7F9520
        c.ecx = c.esp + 0x10u;  // 0046F787 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F790);  // 0046F78B call 0x0011EB50
        W32(c.esp + 0x1Cu, 0x33u);  // 0046F790 mov dword ptr [esp+0x1C], 0x33
        goto loc_0046FEDB;  // 0046F798 jmp 0x0046FEDB
    }
    if (c.eax == 0x2EA643E7u) {  // 0046F7A2 jnz 0x0046F8EB
        Push(c, 0x7F9578u);  // 0046F7A8 push 0x7F9578
        c.ecx = c.esp + 0x10u;  // 0046F7AD lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F7B6);  // 0046F7B1 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0046F7B6 lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046F7BA push edx
        W32(c.esp + 0x20u, 0x34u);  // 0046F7BB mov dword ptr [esp+0x20], 0x34
        CallAt(c, R32(0x922494u), 0x0046F7C9);  // 0046F7C3 call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F7C9 push 0xBF800000
        Push(c, c.eax);  // 0046F7CE push eax
        CallAt(c, R32(0x9224A4u), 0x0046F7D5);  // 0046F7CF call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F7D5 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F7D8 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F7DC mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F7E5);  // 0046F7E0 call 0x0011D640
        Push(c, 0x7F9598u);  // 0046F7E5 push 0x7F9598
        c.ecx = c.esp + 0x10u;  // 0046F7EA lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F7F3);  // 0046F7EE call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046F7F3 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046F7F7 push eax
        W32(c.esp + 0x20u, 0x35u);  // 0046F7F8 mov dword ptr [esp+0x20], 0x35
        CallAt(c, R32(0x922494u), 0x0046F806);  // 0046F800 call [0x00922494]
        Push(c, 0xBF800000u);  // 0046F806 push 0xBF800000
        Push(c, c.eax);  // 0046F80B push eax
        CallAt(c, R32(0x9224A4u), 0x0046F812);  // 0046F80C call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F812 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F815 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F819 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F822);  // 0046F81D call 0x0011D640
        Push(c, 0x7F95A8u);  // 0046F822 push 0x7F95A8
        c.ecx = c.esp + 0x10u;  // 0046F827 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F830);  // 0046F82B call 0x0011EB50
        c.ecx = c.esp + 0xCu;  // 0046F830 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0046F834 push ecx
        W32(c.esp + 0x20u, 0x36u);  // 0046F835 mov dword ptr [esp+0x20], 0x36
        CallAt(c, R32(0x922494u), 0x0046F843);  // 0046F83D call [0x00922494]
        Push(c, 0x0u);  // 0046F843 push 0x00
        Push(c, c.eax);  // 0046F845 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F84C);  // 0046F846 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F84C add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F84F lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F853 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F85C);  // 0046F857 call 0x0011D640
        Push(c, 0x7F95B8u);  // 0046F85C push 0x7F95B8
        c.ecx = c.esp + 0x10u;  // 0046F861 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F86A);  // 0046F865 call 0x0011EB50
        c.edx = c.esp + 0xCu;  // 0046F86A lea edx, [esp+0x0C]
        Push(c, c.edx);  // 0046F86E push edx
        W32(c.esp + 0x20u, 0x37u);  // 0046F86F mov dword ptr [esp+0x20], 0x37
        CallAt(c, R32(0x922494u), 0x0046F87D);  // 0046F877 call [0x00922494]
        Push(c, 0x0u);  // 0046F87D push 0x00
        Push(c, c.eax);  // 0046F87F push eax
        CallAt(c, R32(0x9224A4u), 0x0046F886);  // 0046F880 call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F886 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F889 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F88D mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F896);  // 0046F891 call 0x0011D640
        Push(c, 0x7F9588u);  // 0046F896 push 0x7F9588
        c.ecx = c.esp + 0x10u;  // 0046F89B lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F8A4);  // 0046F89F call 0x0011EB50
        c.eax = c.esp + 0xCu;  // 0046F8A4 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 0046F8A8 push eax
        W32(c.esp + 0x20u, 0x38u);  // 0046F8A9 mov dword ptr [esp+0x20], 0x38
        CallAt(c, R32(0x922494u), 0x0046F8B7);  // 0046F8B1 call [0x00922494]
        Push(c, 0x0u);  // 0046F8B7 push 0x00
        Push(c, c.eax);  // 0046F8B9 push eax
        CallAt(c, R32(0x9224A4u), 0x0046F8C0);  // 0046F8BA call [0x009224A4]
        c.esp = c.esp + 0xCu;  // 0046F8C0 add esp, 0x0C
        c.ecx = c.esp + 0xCu;  // 0046F8C3 lea ecx, [esp+0x0C]
        W32(c.esp + 0x1Cu, c.esi);  // 0046F8C7 mov [esp+0x1C], esi
        CallAt(c, 0x0011D640, 0x0046F8D0);  // 0046F8CB call 0x0011D640
        Push(c, 0x7F9520u);  // 0046F8D0 push 0x7F9520
        c.ecx = c.esp + 0x10u;  // 0046F8D5 lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x0046F8DE);  // 0046F8D9 call 0x0011EB50
        W32(c.esp + 0x1Cu, 0x39u);  // 0046F8DE mov dword ptr [esp+0x1C], 0x39
        goto loc_0046FEDB;  // 0046F8E6 jmp 0x0046FEDB
    }
    if (c.eax != 0x9E3CEFC3u) {  // 0046F8F0 jz 0x0046F8FD
        if (c.eax != 0x9E3CEFC0u) goto loc_0046FF03;  // 0046F8F7 jnz 0x0046FF03
    }
    Push(c, 0x7F95F4u);  // 0046F8FD push 0x7F95F4
    c.ecx = c.esp + 0x10u;  // 0046F902 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046F90B);  // 0046F906 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0046F90B lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046F90F push edx
    W32(c.esp + 0x20u, 0x3Au);  // 0046F910 mov dword ptr [esp+0x20], 0x3A
    CallAt(c, R32(0x922494u), 0x0046F91E);  // 0046F918 call [0x00922494]
    Push(c, 0xBF800000u);  // 0046F91E push 0xBF800000
    Push(c, c.eax);  // 0046F923 push eax
    CallAt(c, R32(0x9224A4u), 0x0046F92A);  // 0046F924 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046F92A add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046F92D lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046F931 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046F93A);  // 0046F935 call 0x0011D640
    Push(c, 0x7F95F4u);  // 0046F93A push 0x7F95F4
    c.ecx = c.esp + 0x10u;  // 0046F93F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046F948);  // 0046F943 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0046F948 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046F94C push eax
    W32(c.esp + 0x20u, 0x3Bu);  // 0046F94D mov dword ptr [esp+0x20], 0x3B
    CallAt(c, R32(0x922494u), 0x0046F95B);  // 0046F955 call [0x00922494]
    Push(c, c.eax);  // 0046F95B push eax
    CallAt(c, 0x0011E7C0, 0x0046F961);  // 0046F95C call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 0046F961 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046F964 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046F968 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046F971);  // 0046F96C call 0x0011D640
    Push(c, 0x7F95D4u);  // 0046F971 push 0x7F95D4
    c.ecx = c.esp + 0x10u;  // 0046F976 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046F97F);  // 0046F97A call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0046F97F lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046F983 push ecx
    W32(c.esp + 0x20u, 0x3Cu);  // 0046F984 mov dword ptr [esp+0x20], 0x3C
    CallAt(c, R32(0x922494u), 0x0046F992);  // 0046F98C call [0x00922494]
    Push(c, 0xBF800000u);  // 0046F992 push 0xBF800000
    Push(c, c.eax);  // 0046F997 push eax
    CallAt(c, R32(0x9224A4u), 0x0046F99E);  // 0046F998 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046F99E add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046F9A1 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046F9A5 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046F9AE);  // 0046F9A9 call 0x0011D640
    Push(c, 0x7F95C4u);  // 0046F9AE push 0x7F95C4
    c.ecx = c.esp + 0x10u;  // 0046F9B3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046F9BC);  // 0046F9B7 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0046F9BC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046F9C0 push edx
    W32(c.esp + 0x20u, 0x3Du);  // 0046F9C1 mov dword ptr [esp+0x20], 0x3D
    CallAt(c, R32(0x922494u), 0x0046F9CF);  // 0046F9C9 call [0x00922494]
    Push(c, 0xBF800000u);  // 0046F9CF push 0xBF800000
    Push(c, c.eax);  // 0046F9D4 push eax
    CallAt(c, R32(0x9224A4u), 0x0046F9DB);  // 0046F9D5 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046F9DB add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046F9DE lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046F9E2 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046F9EB);  // 0046F9E6 call 0x0011D640
    Push(c, 0x7F95E4u);  // 0046F9EB push 0x7F95E4
    c.ecx = c.esp + 0x10u;  // 0046F9F0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046F9F9);  // 0046F9F4 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0046F9F9 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046F9FD push eax
    W32(c.esp + 0x20u, 0x3Eu);  // 0046F9FE mov dword ptr [esp+0x20], 0x3E
    CallAt(c, R32(0x922494u), 0x0046FA0C);  // 0046FA06 call [0x00922494]
    Push(c, 0x0u);  // 0046FA0C push 0x00
    Push(c, c.eax);  // 0046FA0E push eax
    CallAt(c, R32(0x9224A4u), 0x0046FA15);  // 0046FA0F call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FA15 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FA18 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FA1C mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FA25);  // 0046FA20 call 0x0011D640
    Push(c, 0x7F9604u);  // 0046FA25 push 0x7F9604
    c.ecx = c.esp + 0x10u;  // 0046FA2A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FA33);  // 0046FA2E call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0046FA33 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x3Fu);  // 0046FA37 mov dword ptr [esp+0x1C], 0x3F
    Push(c, c.ecx);  // 0046FA3F push ecx
    CallAt(c, R32(0x922494u), 0x0046FA46);  // 0046FA40 call [0x00922494]
    Push(c, 0x0u);  // 0046FA46 push 0x00
    Push(c, c.eax);  // 0046FA48 push eax
    CallAt(c, R32(0x9224A4u), 0x0046FA4F);  // 0046FA49 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FA4F add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FA52 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FA56 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FA5F);  // 0046FA5A call 0x0011D640
    Push(c, 0x7F9610u);  // 0046FA5F push 0x7F9610
    c.ecx = c.esp + 0x10u;  // 0046FA64 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FA6D);  // 0046FA68 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0046FA6D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046FA71 push edx
    W32(c.esp + 0x20u, 0x40u);  // 0046FA72 mov dword ptr [esp+0x20], 0x40
    CallAt(c, R32(0x922494u), 0x0046FA80);  // 0046FA7A call [0x00922494]
    Push(c, 0x0u);  // 0046FA80 push 0x00
    Push(c, c.eax);  // 0046FA82 push eax
    CallAt(c, R32(0x9224A4u), 0x0046FA89);  // 0046FA83 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FA89 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FA8C lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FA90 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FA99);  // 0046FA94 call 0x0011D640
    Push(c, 0x7F95A8u);  // 0046FA99 push 0x7F95A8
    c.ecx = c.esp + 0x10u;  // 0046FA9E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FAA7);  // 0046FAA2 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0046FAA7 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046FAAB push eax
    W32(c.esp + 0x20u, 0x41u);  // 0046FAAC mov dword ptr [esp+0x20], 0x41
    CallAt(c, R32(0x922494u), 0x0046FABA);  // 0046FAB4 call [0x00922494]
    Push(c, 0x0u);  // 0046FABA push 0x00
    Push(c, c.eax);  // 0046FABC push eax
    CallAt(c, R32(0x9224A4u), 0x0046FAC3);  // 0046FABD call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FAC3 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FAC6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FACA mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FAD3);  // 0046FACE call 0x0011D640
    Push(c, 0x7F95B8u);  // 0046FAD3 push 0x7F95B8
    c.ecx = c.esp + 0x10u;  // 0046FAD8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FAE1);  // 0046FADC call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0046FAE1 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046FAE5 push ecx
    W32(c.esp + 0x20u, 0x42u);  // 0046FAE6 mov dword ptr [esp+0x20], 0x42
    CallAt(c, R32(0x922494u), 0x0046FAF4);  // 0046FAEE call [0x00922494]
    Push(c, c.eax);  // 0046FAF4 push eax
    CallAt(c, R32(0x9224A8u), 0x0046FAFB);  // 0046FAF5 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0046FAFB add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046FAFE lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FB02 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FB0B);  // 0046FB06 call 0x0011D640
    Push(c, 0x7F9578u);  // 0046FB0B push 0x7F9578
    c.ecx = c.esp + 0x10u;  // 0046FB10 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FB19);  // 0046FB14 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0046FB19 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046FB1D push edx
    W32(c.esp + 0x20u, 0x43u);  // 0046FB1E mov dword ptr [esp+0x20], 0x43
    CallAt(c, R32(0x922494u), 0x0046FB2C);  // 0046FB26 call [0x00922494]
    Push(c, c.eax);  // 0046FB2C push eax
    CallAt(c, R32(0x9224A8u), 0x0046FB33);  // 0046FB2D call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0046FB33 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046FB36 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FB3A mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FB43);  // 0046FB3E call 0x0011D640
    Push(c, 0x7F9598u);  // 0046FB43 push 0x7F9598
    c.ecx = c.esp + 0x10u;  // 0046FB48 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FB51);  // 0046FB4C call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0046FB51 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046FB55 push eax
    W32(c.esp + 0x20u, 0x44u);  // 0046FB56 mov dword ptr [esp+0x20], 0x44
    CallAt(c, R32(0x922494u), 0x0046FB64);  // 0046FB5E call [0x00922494]
    Push(c, c.eax);  // 0046FB64 push eax
    CallAt(c, R32(0x9224A8u), 0x0046FB6B);  // 0046FB65 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0046FB6B add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046FB6E lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FB72 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FB7B);  // 0046FB76 call 0x0011D640
    Push(c, 0x7F9588u);  // 0046FB7B push 0x7F9588
    c.ecx = c.esp + 0x10u;  // 0046FB80 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FB89);  // 0046FB84 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0046FB89 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046FB8D push ecx
    W32(c.esp + 0x20u, 0x45u);  // 0046FB8E mov dword ptr [esp+0x20], 0x45
    CallAt(c, R32(0x922494u), 0x0046FB9C);  // 0046FB96 call [0x00922494]
    Push(c, c.eax);  // 0046FB9C push eax
    CallAt(c, R32(0x9224A8u), 0x0046FBA3);  // 0046FB9D call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0046FBA3 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046FBA6 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FBAA mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FBB3);  // 0046FBAE call 0x0011D640
    Push(c, 0x7F9520u);  // 0046FBB3 push 0x7F9520
    c.ecx = c.esp + 0x10u;  // 0046FBB8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FBC1);  // 0046FBBC call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0046FBC1 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046FBC5 push edx
    W32(c.esp + 0x20u, 0x46u);  // 0046FBC6 mov dword ptr [esp+0x20], 0x46
    CallAt(c, R32(0x922494u), 0x0046FBD4);  // 0046FBCE call [0x00922494]
    Push(c, c.eax);  // 0046FBD4 push eax
    CallAt(c, R32(0x9224A8u), 0x0046FBDB);  // 0046FBD5 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0046FBDB add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046FBDE lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FBE2 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FBEB);  // 0046FBE6 call 0x0011D640
    Push(c, 0x7F956Cu);  // 0046FBEB push 0x7F956C
    c.ecx = c.esp + 0x10u;  // 0046FBF0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FBF9);  // 0046FBF4 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0046FBF9 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046FBFD push eax
    W32(c.esp + 0x20u, 0x47u);  // 0046FBFE mov dword ptr [esp+0x20], 0x47
    CallAt(c, R32(0x922494u), 0x0046FC0C);  // 0046FC06 call [0x00922494]
    Push(c, c.eax);  // 0046FC0C push eax
    CallAt(c, R32(0x9224A8u), 0x0046FC13);  // 0046FC0D call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0046FC13 add esp, 0x08
    goto loc_0046FEF2;  // 0046FC16 jmp 0x0046FEF2
loc_0046FC1B:
    Push(c, 0x7F95E4u);  // 0046FC1B push 0x7F95E4
    c.ecx = c.esp + 0x10u;  // 0046FC20 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FC29);  // 0046FC24 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0046FC29 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046FC2D push ecx
    W32(c.esp + 0x20u, 0xFu);  // 0046FC2E mov dword ptr [esp+0x20], 0x0F
    CallAt(c, R32(0x922494u), 0x0046FC3C);  // 0046FC36 call [0x00922494]
    Push(c, 0xBF800000u);  // 0046FC3C push 0xBF800000
    Push(c, c.eax);  // 0046FC41 push eax
    CallAt(c, R32(0x9224A4u), 0x0046FC48);  // 0046FC42 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FC48 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FC4B lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FC4F mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FC58);  // 0046FC53 call 0x0011D640
    Push(c, 0x7F95F4u);  // 0046FC58 push 0x7F95F4
    c.ecx = c.esp + 0x10u;  // 0046FC5D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FC66);  // 0046FC61 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0046FC66 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046FC6A push edx
    W32(c.esp + 0x20u, 0x10u);  // 0046FC6B mov dword ptr [esp+0x20], 0x10
    CallAt(c, R32(0x922494u), 0x0046FC79);  // 0046FC73 call [0x00922494]
    Push(c, c.eax);  // 0046FC79 push eax
    CallAt(c, R32(0x9224A8u), 0x0046FC80);  // 0046FC7A call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0046FC80 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046FC83 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FC87 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FC90);  // 0046FC8B call 0x0011D640
    Push(c, 0x7F95D4u);  // 0046FC90 push 0x7F95D4
    c.ecx = c.esp + 0x10u;  // 0046FC95 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FC9E);  // 0046FC99 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0046FC9E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046FCA2 push eax
    W32(c.esp + 0x20u, 0x11u);  // 0046FCA3 mov dword ptr [esp+0x20], 0x11
    CallAt(c, R32(0x922494u), 0x0046FCB1);  // 0046FCAB call [0x00922494]
    Push(c, 0x0u);  // 0046FCB1 push 0x00
    Push(c, c.eax);  // 0046FCB3 push eax
    CallAt(c, R32(0x9224A4u), 0x0046FCBA);  // 0046FCB4 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FCBA add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FCBD lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FCC1 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FCCA);  // 0046FCC5 call 0x0011D640
    Push(c, 0x7F95C4u);  // 0046FCCA push 0x7F95C4
    c.ecx = c.esp + 0x10u;  // 0046FCCF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FCD8);  // 0046FCD3 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0046FCD8 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046FCDC push ecx
    W32(c.esp + 0x20u, 0x12u);  // 0046FCDD mov dword ptr [esp+0x20], 0x12
    CallAt(c, R32(0x922494u), 0x0046FCEB);  // 0046FCE5 call [0x00922494]
    Push(c, 0x0u);  // 0046FCEB push 0x00
    Push(c, c.eax);  // 0046FCED push eax
    CallAt(c, R32(0x9224A4u), 0x0046FCF4);  // 0046FCEE call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FCF4 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FCF7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FCFB mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FD04);  // 0046FCFF call 0x0011D640
    Push(c, 0x7F95B8u);  // 0046FD04 push 0x7F95B8
    c.ecx = c.esp + 0x10u;  // 0046FD09 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FD12);  // 0046FD0D call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0046FD12 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046FD16 push edx
    W32(c.esp + 0x20u, 0x13u);  // 0046FD17 mov dword ptr [esp+0x20], 0x13
    CallAt(c, R32(0x922494u), 0x0046FD25);  // 0046FD1F call [0x00922494]
    Push(c, 0x0u);  // 0046FD25 push 0x00
    Push(c, c.eax);  // 0046FD27 push eax
    CallAt(c, R32(0x9224A4u), 0x0046FD2E);  // 0046FD28 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FD2E add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FD31 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FD35 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FD3E);  // 0046FD39 call 0x0011D640
    Push(c, 0x7F95A8u);  // 0046FD3E push 0x7F95A8
    c.ecx = c.esp + 0x10u;  // 0046FD43 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FD4C);  // 0046FD47 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0046FD4C lea eax, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x14u);  // 0046FD50 mov dword ptr [esp+0x1C], 0x14
    Push(c, c.eax);  // 0046FD58 push eax
    CallAt(c, R32(0x922494u), 0x0046FD5F);  // 0046FD59 call [0x00922494]
    Push(c, 0x0u);  // 0046FD5F push 0x00
    Push(c, c.eax);  // 0046FD61 push eax
    CallAt(c, R32(0x9224A4u), 0x0046FD68);  // 0046FD62 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FD68 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FD6B lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FD6F mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FD78);  // 0046FD73 call 0x0011D640
    Push(c, 0x7F9578u);  // 0046FD78 push 0x7F9578
    c.ecx = c.esp + 0x10u;  // 0046FD7D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FD86);  // 0046FD81 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0046FD86 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046FD8A push ecx
    W32(c.esp + 0x20u, 0x15u);  // 0046FD8B mov dword ptr [esp+0x20], 0x15
    CallAt(c, R32(0x922494u), 0x0046FD99);  // 0046FD93 call [0x00922494]
    Push(c, 0x3F800000u);  // 0046FD99 push 0x3F800000
    goto loc_0046FEE8;  // 0046FD9E jmp 0x0046FEE8
loc_0046FDA3:
    Push(c, 0x7F95A8u);  // 0046FDA3 push 0x7F95A8
    c.ecx = c.esp + 0x10u;  // 0046FDA8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FDB1);  // 0046FDAC call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0046FDB1 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046FDB5 push edx
    W32(c.esp + 0x20u, 0x1u);  // 0046FDB6 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x922494u), 0x0046FDC4);  // 0046FDBE call [0x00922494]
    Push(c, 0xBF800000u);  // 0046FDC4 push 0xBF800000
    Push(c, c.eax);  // 0046FDC9 push eax
    CallAt(c, R32(0x9224A4u), 0x0046FDD0);  // 0046FDCA call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FDD0 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FDD3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FDD7 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FDE0);  // 0046FDDB call 0x0011D640
    Push(c, 0x7F95A8u);  // 0046FDE0 push 0x7F95A8
    c.ecx = c.esp + 0x10u;  // 0046FDE5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FDEE);  // 0046FDE9 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0046FDEE lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046FDF2 push eax
    W32(c.esp + 0x20u, 0x2u);  // 0046FDF3 mov dword ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922494u), 0x0046FE01);  // 0046FDFB call [0x00922494]
    Push(c, c.eax);  // 0046FE01 push eax
    CallAt(c, 0x0011E7C0, 0x0046FE07);  // 0046FE02 call 0x0011E7C0
    c.esp = c.esp + 0x8u;  // 0046FE07 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0046FE0A lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FE0E mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FE17);  // 0046FE12 call 0x0011D640
    Push(c, 0x7F9610u);  // 0046FE17 push 0x7F9610
    c.ecx = c.esp + 0x10u;  // 0046FE1C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FE25);  // 0046FE20 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 0046FE25 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046FE29 push ecx
    W32(c.esp + 0x20u, 0x3u);  // 0046FE2A mov dword ptr [esp+0x20], 0x03
    CallAt(c, R32(0x922494u), 0x0046FE38);  // 0046FE32 call [0x00922494]
    Push(c, 0x0u);  // 0046FE38 push 0x00
    Push(c, c.eax);  // 0046FE3A push eax
    CallAt(c, R32(0x9224A4u), 0x0046FE41);  // 0046FE3B call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FE41 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FE44 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FE48 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FE51);  // 0046FE4C call 0x0011D640
    Push(c, 0x7F9604u);  // 0046FE51 push 0x7F9604
    c.ecx = c.esp + 0x10u;  // 0046FE56 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FE5F);  // 0046FE5A call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 0046FE5F lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046FE63 push edx
    W32(c.esp + 0x20u, 0x4u);  // 0046FE64 mov dword ptr [esp+0x20], 0x04
    CallAt(c, R32(0x922494u), 0x0046FE72);  // 0046FE6C call [0x00922494]
    Push(c, 0x0u);  // 0046FE72 push 0x00
    Push(c, c.eax);  // 0046FE74 push eax
    CallAt(c, R32(0x9224A4u), 0x0046FE7B);  // 0046FE75 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FE7B add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FE7E lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FE82 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FE8B);  // 0046FE86 call 0x0011D640
    Push(c, 0x7F95E4u);  // 0046FE8B push 0x7F95E4
    c.ecx = c.esp + 0x10u;  // 0046FE90 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FE99);  // 0046FE94 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0046FE99 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046FE9D push eax
    W32(c.esp + 0x20u, 0x5u);  // 0046FE9E mov dword ptr [esp+0x20], 0x05
    CallAt(c, R32(0x922494u), 0x0046FEAC);  // 0046FEA6 call [0x00922494]
    Push(c, 0x0u);  // 0046FEAC push 0x00
    Push(c, c.eax);  // 0046FEAE push eax
    CallAt(c, R32(0x9224A4u), 0x0046FEB5);  // 0046FEAF call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FEB5 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046FEB8 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FEBC mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FEC5);  // 0046FEC0 call 0x0011D640
    Push(c, 0x7F95F4u);  // 0046FEC5 push 0x7F95F4
    c.ecx = c.esp + 0x10u;  // 0046FECA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046FED3);  // 0046FECE call 0x0011EB50
    W32(c.esp + 0x1Cu, 0x6u);  // 0046FED3 mov dword ptr [esp+0x1C], 0x06
loc_0046FEDB:
    c.ecx = c.esp + 0xCu;  // 0046FEDB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046FEDF push ecx
loc_0046FEE0:
    CallAt(c, R32(0x922494u), 0x0046FEE6);  // 0046FEE0 call [0x00922494]
    Push(c, 0x0u);  // 0046FEE6 push 0x00
loc_0046FEE8:
    Push(c, c.eax);  // 0046FEE8 push eax
    CallAt(c, R32(0x9224A4u), 0x0046FEEF);  // 0046FEE9 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0046FEEF add esp, 0x0C
loc_0046FEF2:
    c.ecx = c.esp + 0xCu;  // 0046FEF2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 0046FEF6 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0046FEFF);  // 0046FEFA call 0x0011D640
    c.eax = R32(c.esp + 0x8u);  // 0046FEFF mov eax, [esp+0x08]
loc_0046FF03:
    c.edx = R32(0x921D04u);  // 0046FF03 mov edx, [0x00921D04]
    Push(c, 0x3DCCCCCDu);  // 0046FF09 push 0x3DCCCCCD
    W32(c.edx + 0x8B4u, c.eax);  // 0046FF0E mov [edx+0x8B4], eax
    CallAt(c, 0x0011E4F0, 0x0046FF19);  // 0046FF14 call 0x0011E4F0
    c.eax = c.esp + 0x14u;  // 0046FF19 lea eax, [esp+0x14]
    Push(c, 0x7F961Cu);  // 0046FF1D push 0x7F961C
    Push(c, c.eax);  // 0046FF22 push eax
    CallAt(c, 0x0011D890, 0x0046FF28);  // 0046FF23 call 0x0011D890
    c.eax = R32(c.eax);  // 0046FF28 mov eax, [eax]
    Push(c, c.eax);  // 0046FF2A push eax
    Push(c, 0xE2A210CFu);  // 0046FF2B push 0xE2A210CF
    Push(c, c.edi);  // 0046FF30 push edi
    CallAt(c, R32(0x9221BCu), 0x0046FF37);  // 0046FF31 call [0x009221BC]
    c.ecx = R32(0x921D04u);  // 0046FF37 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 0046FF3D add esp, 0x18
    c.edi = Pop(c);  // 0046FF40 pop edi
    W8(c.ecx + 0x9D1u, uint8_t(0x0u));  // 0046FF41 mov byte ptr [ecx+0x9D1], 0x00
    c.esi = Pop(c);  // 0046FF48 pop esi
loc_0046FF49:
    c.ecx = R32(c.esp + 0xCu);  // 0046FF49 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0046FF4D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0046FF54 add esp, 0x18
    return Ret(c);  // 0046FF57 ret
}

// BroLvl_oran_ConvoyPlayerRide_WaitLoop_47E1B0 (0047E1B0): the texts convoy1, tag_passenger2, tag_flash, tag_passenger5, tag_player, tag_gunner, script_origin; calls ScriptString_FromText, BroLvl_oran_FindVehicleByTargetname, Scr_Wait, ScriptString_Release, DynArray_Reserve12_PROLOGUE, Scr_WaitTill, Scr_WaitFrames, Mission_Call141890, Scr_Free; the script interface's 0x922B38, 0x92255C, 0x92261C, 0x922620, 0x922290, 0x922BA0, 0x922B20, 0x9222F0, 0x92250C, 0x9224FC, 0x922268, 0x922284, 0x922928, 0x92216C, 0x922794, 0x92252C, 0x9221A4, 0x922824, 0x922828, 0x922844; a loop; an SEH frame
void BroLvl_oran_ConvoyPlayerRide_WaitLoop_47E1B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0047E1B0 push 0xFFFFFFFF
    Push(c, 0x340A60u);  // 0047E1B2 push 0x340A60
    c.eax = R32(c.fs_base);  // 0047E1B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047E1BD push eax
    W32(c.fs_base, c.esp);  // 0047E1BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xACu;  // 0047E1C5 sub esp, 0xAC
    Push(c, c.ebx);  // 0047E1CB push ebx
    Push(c, c.ebp);  // 0047E1CC push ebp
    Push(c, c.esi);  // 0047E1CD push esi
    Push(c, c.edi);  // 0047E1CE push edi
    Push(c, c.ecx);  // 0047E1CF push ecx
    c.ecx = c.esp;  // 0047E1D0 mov ecx, esp
    W32(c.esp + 0x68u, c.esp);  // 0047E1D2 mov [esp+0x68], esp
    Push(c, 0x7FA470u);  // 0047E1D6 push 0x7FA470
    CallAt(c, 0x0011EB50, 0x0047E1E0);  // 0047E1DB call 0x0011EB50
    c.eax = c.esp + 0x8Cu;  // 0047E1E0 lea eax, [esp+0x8C]
    Push(c, c.eax);  // 0047E1E7 push eax
    CallAt(c, 0x0047CCC0, 0x0047E1ED);  // 0047E1E8 call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 0047E1ED add esp, 0x08
loc_0047E1F0:
    c.edi = R32(c.esp + 0x88u);  // 0047E1F0 mov edi, [esp+0x88]
    Push(c, c.edi);  // 0047E1F7 push edi
    CallAt(c, R32(0x922B38u), 0x0047E1FE);  // 0047E1F8 call [0x00922B38]
    x87_push(c, double(F(0x83EAFCu)));  // 0047E1FE fld [0x0083EAFC]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0047E204 fxch st1
    c.esp = c.esp + 0x4u;  // 0047E206 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0047E209 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0047E20B fstp st0
    if (da > db) {  // 0047E20D jbe 0x0047E218
        c.eax = 0x1u;  // 0047E20F mov eax, 0x01
        c.esi = 0u;  // 0047E214 xor esi, esi
        goto loc_0047E21C;  // 0047E216 jmp 0x0047E21C
    }
    c.esi = 0u;  // 0047E218 xor esi, esi
    c.eax = 0u;  // 0047E21A xor eax, eax
loc_0047E21C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0047E21C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0047E227 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0047E22B jnp 0x0047E23C
        Push(c, 0x3F000000u);  // 0047E22D push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x0047E237);  // 0047E232 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0047E237 add esp, 0x04
        goto loc_0047E1F0;  // 0047E23A jmp 0x0047E1F0
    }
    c.ecx = R32(0x921D1Cu);  // 0047E23C mov ecx, [0x00921D1C]
    Push(c, c.esi);  // 0047E242 push esi
    Push(c, c.ecx);  // 0047E243 push ecx
    CallAt(c, R32(0x92255Cu), 0x0047E24A);  // 0047E244 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 0047E24A add esp, 0x08
    W32(c.esp + 0x30u, c.esi);  // 0047E24D mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.esi);  // 0047E251 mov [esp+0x34], esi
    W32(c.esp + 0x38u, c.esi);  // 0047E255 mov [esp+0x38], esi
    W32(c.esp + 0xC4u, c.esi);  // 0047E259 mov [esp+0xC4], esi
    W32(c.esp + 0x4Cu, c.esi);  // 0047E260 mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 0047E264 mov [esp+0x50], esi
    W32(c.esp + 0x54u, c.esi);  // 0047E268 mov [esp+0x54], esi
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E26C movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x7F5C08u);  // 0047E274 push 0x7F5C08
    c.ecx = c.esp + 0x14u;  // 0047E279 lea ecx, [esp+0x14]
    W8(c.esp + 0xC8u, uint8_t(0x1u));  // 0047E27D mov byte ptr [esp+0xC8], 0x01
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0047E285 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0047E28E movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0047E297 movss [esp+0x88], xmm0
    CallAt(c, 0x0011EB50, 0x0047E2A5);  // 0047E2A0 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E2A5 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 0047E2AD lea edx, [esp+0x10]
    Push(c, c.edx);  // 0047E2B1 push edx
    c.eax = c.esp + 0x40u;  // 0047E2B2 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0047E2B6 push eax
    Push(c, c.edi);  // 0047E2B7 push edi
    W8(c.esp + 0xD0u, uint8_t(0x2u));  // 0047E2B8 mov byte ptr [esp+0xD0], 0x02
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0047E2C0 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0047E2C6 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0047E2CC movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047E2D8);  // 0047E2D2 call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 0047E2D8 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 0047E2DC mov edx, [esp+0x4C]
    c.eax = R32(c.esp + 0x50u);  // 0047E2E0 mov eax, [esp+0x50]
    W32(c.esp + 0x64u, c.ecx);  // 0047E2E4 mov [esp+0x64], ecx
    c.esp = c.esp + 0xCu;  // 0047E2E8 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0047E2EB lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.edx);  // 0047E2EF mov [esp+0x5C], edx
    W32(c.esp + 0x60u, c.eax);  // 0047E2F3 mov [esp+0x60], eax
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047E2F7 mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011D640, 0x0047E304);  // 0047E2FF call 0x0011D640
    Push(c, 0x7F5C08u);  // 0047E304 push 0x7F5C08
    c.ecx = c.esp + 0x14u;  // 0047E309 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047E312);  // 0047E30D call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E312 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x10u;  // 0047E31A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0047E31E push ecx
    c.edx = c.esp + 0x40u;  // 0047E31F lea edx, [esp+0x40]
    Push(c, c.edx);  // 0047E323 push edx
    Push(c, c.edi);  // 0047E324 push edi
    W8(c.esp + 0xD0u, uint8_t(0x3u));  // 0047E325 mov byte ptr [esp+0xD0], 0x03
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0047E32D movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0047E333 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0047E339 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x0047E345);  // 0047E33F call [0x00922620]
    c.ecx = R32(c.esp + 0x4Cu);  // 0047E345 mov ecx, [esp+0x4C]
    c.eax = R32(c.esp + 0x48u);  // 0047E349 mov eax, [esp+0x48]
    c.edx = R32(c.esp + 0x50u);  // 0047E34D mov edx, [esp+0x50]
    W32(c.esp + 0x8Cu, c.ecx);  // 0047E351 mov [esp+0x8C], ecx
    c.esp = c.esp + 0xCu;  // 0047E358 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0047E35B lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.eax);  // 0047E35F mov [esp+0x7C], eax
    W32(c.esp + 0x84u, c.edx);  // 0047E363 mov [esp+0x84], edx
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047E36A mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011D640, 0x0047E377);  // 0047E372 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E377 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x7Cu;  // 0047E37F lea eax, [esp+0x7C]
    Push(c, c.eax);  // 0047E383 push eax
    c.ecx = c.esp + 0x40u;  // 0047E384 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0047E388 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0047E389 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0047E38F movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0047E395 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922290u), 0x0047E3A1);  // 0047E39B call [0x00922290]
    c.edx = R32(c.esp + 0x44u);  // 0047E3A1 mov edx, [esp+0x44]
    c.esp = c.esp + 0x8u;  // 0047E3A5 add esp, 0x08
    W32(c.esp + 0x14u, c.edx);  // 0047E3A8 mov [esp+0x14], edx
    c.ecx = R32(c.esp + 0x44u);  // 0047E3AC mov ecx, [esp+0x44]
    c.eax = R32(c.esp + 0x40u);  // 0047E3B0 mov eax, [esp+0x40]
    LoadSS(c, 1, R32(0x7FA488u));  // 0047E3B4 movss xmm1, dword ptr [0x007FA488]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0047E3BC movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x1Cu, c.ecx);  // 0047E3C2 mov [esp+0x1C], ecx
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0047E3C6 movss xmm2, dword ptr [esp+0x1C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0047E3CC mulss xmm2, xmm1
    W32(c.esp + 0x18u, c.eax);  // 0047E3D0 mov [esp+0x18], eax
    LoadSS(c, 3, R32(c.esp + 0x18u));  // 0047E3D4 movss xmm3, dword ptr [esp+0x18]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0047E3DA mulss xmm3, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0047E3DE mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 0047E3E2 movss xmm1, dword ptr [esp+0x60]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x58u));  // 0047E3E8 addss xmm0, [esp+0x58]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0047E3EE addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x5Cu));  // 0047E3F2 movss xmm2, dword ptr [esp+0x5C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7BD0C8u);  // 0047E3F8 subss xmm1, [0x007BD0C8]
    Push(c, 0x4u);  // 0047E400 push 0x04
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0047E402 addss xmm2, xmm3
    Push(c, 0x1u);  // 0047E406 push 0x01
    c.ecx = c.esp + 0x38u;  // 0047E408 lea ecx, [esp+0x38]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0047E40C movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0047E412 movss [esp+0x20], xmm2
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0047E418 movss [esp+0x24], xmm1
    CallAt(c, 0x0045CDE0, 0x0047E423);  // 0047E41E call 0x0045CDE0
    c.ebx = R32(c.esp + 0x30u);  // 0047E423 mov ebx, [esp+0x30]
    c.eax = R32(c.esp + 0x14u);  // 0047E427 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 0047E42B mov ecx, [esp+0x18]
    c.edx = c.ebx;  // 0047E42F mov edx, ebx
    W32(c.edx, c.eax);  // 0047E431 mov [edx], eax
    c.eax = R32(c.esp + 0x1Cu);  // 0047E433 mov eax, [esp+0x1C]
    W32(c.edx + 0x4u, c.ecx);  // 0047E437 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x98u;  // 0047E43A lea ecx, [esp+0x98]
    Push(c, c.edi);  // 0047E441 push edi
    Push(c, c.ecx);  // 0047E442 push ecx
    W32(c.edx + 0x8u, c.eax);  // 0047E443 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA0u), 0x0047E44C);  // 0047E446 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0047E44C mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E44E movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x28u, c.edx);  // 0047E456 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0047E45A mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0047E45D mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047E461 mov edx, [eax+0x08]
    c.eax = c.esp + 0x28u;  // 0047E464 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0047E468 push eax
    c.ecx = c.esp + 0x20u;  // 0047E469 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0047E46D push ecx
    W32(c.esp + 0x38u, c.edx);  // 0047E46E mov [esp+0x38], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047E472 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047E478 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0047E47E movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922290u), 0x0047E48A);  // 0047E484 call [0x00922290]
    c.ecx = R32(c.esp + 0x2Cu);  // 0047E48A mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x24u);  // 0047E48E mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 0047E492 mov eax, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 0047E496 add esp, 0x10
    W32(c.esp + 0x44u, c.ecx);  // 0047E499 mov [esp+0x44], ecx
    Push(c, 0x8389C0u);  // 0047E49D push 0x8389C0
    c.ecx = c.esp + 0x14u;  // 0047E4A2 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.edx);  // 0047E4A6 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 0047E4AA mov [esp+0x44], eax
    CallAt(c, 0x0011EB50, 0x0047E4B3);  // 0047E4AE call 0x0011EB50
    LoadSS(c, 0, R32(0x83EEACu));  // 0047E4B3 movss xmm0, dword ptr [0x0083EEAC]
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 0047E4BB movss xmm1, dword ptr [esp+0x44]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0047E4C1 mulss xmm1, xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0047E4C5 movss [esp+0x2C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0047E4CB movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0047E4D1 mulss xmm1, xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0047E4D5 movss [esp+0x48], xmm1
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 0047E4DB movss xmm1, dword ptr [esp+0x3C]
    c.edx = c.esp + 0x10u;  // 0047E4E1 lea edx, [esp+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0047E4E5 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E4E9 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 0047E4F1 push edx
    c.eax = c.esp + 0x18u;  // 0047E4F2 lea eax, [esp+0x18]
    W8(c.esp + 0xC8u, uint8_t(0x4u));  // 0047E4F6 mov byte ptr [esp+0xC8], 0x04
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0047E4FE movss [esp+0x74], xmm1
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0047E504 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0047E50A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047E510 movss [esp+0x20], xmm0
    Push(c, c.eax);  // 0047E516 push eax
    Push(c, c.edi);  // 0047E517 push edi
    CallAt(c, R32(0x92261Cu), 0x0047E51E);  // 0047E518 call [0x0092261C]
    c.ecx = R32(c.esp + 0x20u);  // 0047E51E mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0047E522 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 0047E526 mov eax, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 0047E52A add esp, 0x0C
    W32(c.esp + 0x20u, c.ecx);  // 0047E52D mov [esp+0x20], ecx
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 0047E531 movss xmm2, dword ptr [esp+0x20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x70u));  // 0047E537 addss xmm2, [esp+0x70]
    W32(c.esp + 0x24u, c.edx);  // 0047E53D mov [esp+0x24], edx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0047E541 movss xmm1, dword ptr [esp+0x24]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x48u));  // 0047E547 addss xmm1, [esp+0x48]
    W32(c.esp + 0x28u, c.eax);  // 0047E54D mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0047E551 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0047E557 addss xmm0, [esp+0x2C]
    Push(c, 0x4u);  // 0047E55D push 0x04
    Push(c, 0x1u);  // 0047E55F push 0x01
    c.ecx = c.esp + 0x54u;  // 0047E561 lea ecx, [esp+0x54]
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0047E565 movss [esp+0x28], xmm2
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0047E56B movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0047E571 movss [esp+0x30], xmm0
    CallAt(c, 0x0045CDE0, 0x0047E57C);  // 0047E577 call 0x0045CDE0
    c.edx = R32(c.esp + 0x20u);  // 0047E57C mov edx, [esp+0x20]
    c.ecx = R32(c.esp + 0x4Cu);  // 0047E580 mov ecx, [esp+0x4C]
    c.eax = R32(c.esp + 0x24u);  // 0047E584 mov eax, [esp+0x24]
    W32(c.ecx, c.edx);  // 0047E588 mov [ecx], edx
    c.edx = R32(c.esp + 0x28u);  // 0047E58A mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 0047E58E mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 0047E591 mov [ecx+0x08], edx
    c.ecx = c.esp + 0x10u;  // 0047E594 lea ecx, [esp+0x10]
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047E598 mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011D640, 0x0047E5A5);  // 0047E5A0 call 0x0011D640
    Push(c, 0x7F5BE8u);  // 0047E5A5 push 0x7F5BE8
    c.ecx = c.esp + 0x14u;  // 0047E5AA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047E5B3);  // 0047E5AE call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E5B3 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 0047E5BB lea eax, [esp+0x10]
    Push(c, c.eax);  // 0047E5BF push eax
    c.ecx = c.esp + 0x18u;  // 0047E5C0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0047E5C4 push ecx
    Push(c, c.edi);  // 0047E5C5 push edi
    W8(c.esp + 0xD0u, uint8_t(0x5u));  // 0047E5C6 mov byte ptr [esp+0xD0], 0x05
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047E5CE movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047E5D4 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047E5DA movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047E5E6);  // 0047E5E0 call [0x0092261C]
    c.ecx = R32(c.esp + 0x28u);  // 0047E5E6 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x20u);  // 0047E5EA mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 0047E5EE mov eax, [esp+0x24]
    W32(c.esp + 0x6Cu, c.ecx);  // 0047E5F2 mov [esp+0x6C], ecx
    c.esp = c.esp + 0xCu;  // 0047E5F6 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0047E5F9 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.edx);  // 0047E5FD mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 0047E601 mov [esp+0x5C], eax
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047E605 mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011D640, 0x0047E612);  // 0047E60D call 0x0011D640
    Push(c, 0x7F5BE8u);  // 0047E612 push 0x7F5BE8
    c.ecx = c.esp + 0x14u;  // 0047E617 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047E620);  // 0047E61B call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E620 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 0047E628 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0047E62C push edx
    c.eax = c.esp + 0x18u;  // 0047E62D lea eax, [esp+0x18]
    Push(c, c.eax);  // 0047E631 push eax
    Push(c, c.edi);  // 0047E632 push edi
    W8(c.esp + 0xD0u, uint8_t(0x6u));  // 0047E633 mov byte ptr [esp+0xD0], 0x06
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047E63B movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047E641 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047E647 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922620u), 0x0047E653);  // 0047E64D call [0x00922620]
    c.ecx = R32(c.esp + 0x20u);  // 0047E653 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0047E657 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 0047E65B mov eax, [esp+0x28]
    W32(c.esp + 0x88u, c.ecx);  // 0047E65F mov [esp+0x88], ecx
    c.esp = c.esp + 0xCu;  // 0047E666 add esp, 0x0C
    W32(c.esp + 0x80u, c.edx);  // 0047E669 mov [esp+0x80], edx
    W32(c.esp + 0x84u, c.eax);  // 0047E670 mov [esp+0x84], eax
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047E677 mov byte ptr [esp+0xC4], 0x01
    c.ecx = c.esp + 0x10u;  // 0047E67F lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0047E688);  // 0047E683 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E688 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x7Cu;  // 0047E690 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0047E694 push ecx
    c.edx = c.esp + 0x18u;  // 0047E695 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0047E699 push edx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0047E69A movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047E6A0 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047E6A6 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922290u), 0x0047E6B2);  // 0047E6AC call [0x00922290]
    c.eax = R32(c.esp + 0x1Cu);  // 0047E6B2 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 0047E6B6 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0047E6BA mov edx, [esp+0x24]
    LoadSS(c, 1, R32(0x7FA488u));  // 0047E6BE movss xmm1, dword ptr [0x007FA488]
    W32(c.esp + 0x28u, c.eax);  // 0047E6C6 mov [esp+0x28], eax
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0047E6CA movss xmm0, dword ptr [esp+0x28]
    c.eax = R32(c.esp + 0x40u);  // 0047E6D0 mov eax, [esp+0x40]
    W32(c.esp + 0x2Cu, c.ecx);  // 0047E6D4 mov [esp+0x2C], ecx
    LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 0047E6D8 movss xmm3, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 0047E6DE mov [esp+0x30], edx
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 0047E6E2 movss xmm2, dword ptr [esp+0x30]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0047E6E8 mulss xmm2, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0047E6EC mulss xmm3, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0047E6F0 mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 0047E6F4 movss xmm1, dword ptr [esp+0x68]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 0047E6FA addss xmm0, [esp+0x60]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0047E700 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 0047E704 movss xmm2, dword ptr [esp+0x64]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7BD0C8u);  // 0047E70A subss xmm1, [0x007BD0C8]
    c.esp = c.esp + 0x8u;  // 0047E712 add esp, 0x08
    ua = c.eax; ub = 0x1u;
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0047E718 addss xmm2, xmm3
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047E71C movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0047E722 movss [esp+0x24], xmm2
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0047E728 movss [esp+0x28], xmm1
    if (ua <= ub) {  // 0047E72E jnbe 0x0047E741
        Push(c, 0x5u);  // 0047E730 push 0x05
        Push(c, 0x2u);  // 0047E732 push 0x02
        c.ecx = c.esp + 0x38u;  // 0047E734 lea ecx, [esp+0x38]
        CallAt(c, 0x0045CDE0, 0x0047E73D);  // 0047E738 call 0x0045CDE0
        c.ebx = R32(c.esp + 0x30u);  // 0047E73D mov ebx, [esp+0x30]
    }
    c.ecx = R32(c.esp + 0x20u);  // 0047E741 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0047E745 mov edx, [esp+0x24]
    c.ebx = c.ebx + 0xCu;  // 0047E749 add ebx, 0x0C
    c.eax = c.ebx;  // 0047E74C mov eax, ebx
    W32(c.eax, c.ecx);  // 0047E74E mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0047E750 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0047E754 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0047E757 mov [eax+0x08], ecx
    Push(c, 0x838A54u);  // 0047E75A push 0x838A54
    c.ecx = c.esp + 0x14u;  // 0047E75F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047E768);  // 0047E763 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E768 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 0047E770 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0047E774 push edx
    c.eax = c.esp + 0x18u;  // 0047E775 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0047E779 push eax
    Push(c, c.edi);  // 0047E77A push edi
    W8(c.esp + 0xD0u, uint8_t(0x7u));  // 0047E77B mov byte ptr [esp+0xD0], 0x07
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047E783 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047E789 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047E78F movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047E79B);  // 0047E795 call [0x0092261C]
    c.eax = R32(c.esp + 0x60u);  // 0047E79B mov eax, [esp+0x60]
    c.ecx = R32(c.esp + 0x28u);  // 0047E79F mov ecx, [esp+0x28]
    c.esi = R32(c.esp + 0x20u);  // 0047E7A3 mov esi, [esp+0x20]
    c.ebp = R32(c.esp + 0x24u);  // 0047E7A7 mov ebp, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 0047E7AB add esp, 0x0C
    ua = c.eax; ub = 0x1u;
    W32(c.esp + 0x78u, c.ecx);  // 0047E7B1 mov [esp+0x78], ecx
    if (ua <= ub) {  // 0047E7B5 jnbe 0x0047E7C4
        Push(c, 0x5u);  // 0047E7B7 push 0x05
        Push(c, 0x2u);  // 0047E7B9 push 0x02
        c.ecx = c.esp + 0x54u;  // 0047E7BB lea ecx, [esp+0x54]
        CallAt(c, 0x0045CDE0, 0x0047E7C4);  // 0047E7BF call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x4Cu);  // 0047E7C4 mov eax, [esp+0x4C]
    c.edx = R32(c.esp + 0x78u);  // 0047E7C8 mov edx, [esp+0x78]
    c.eax = c.eax + 0xCu;  // 0047E7CC add eax, 0x0C
    W32(c.eax, c.esi);  // 0047E7CF mov [eax], esi
    W32(c.eax + 0x4u, c.ebp);  // 0047E7D1 mov [eax+0x04], ebp
    c.ecx = c.esp + 0x10u;  // 0047E7D4 lea ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.edx);  // 0047E7D8 mov [eax+0x08], edx
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047E7DB mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011D640, 0x0047E7E8);  // 0047E7E3 call 0x0011D640
    Push(c, 0x7FA47Cu);  // 0047E7E8 push 0x7FA47C
    c.ecx = c.esp + 0x14u;  // 0047E7ED lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047E7F6);  // 0047E7F1 call 0x0011EB50
    c.eax = R32(c.esp + 0x38u);  // 0047E7F6 mov eax, [esp+0x38]
    c.esi = 0x1u;  // 0047E7FA mov esi, 0x01
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0xC4u, uint8_t(0x8u));  // 0047E801 mov byte ptr [esp+0xC4], 0x08
    if (ua <= ub) {  // 0047E809 jnbe 0x0047E81F
        Push(c, 0x5u);  // 0047E80B push 0x05
        Push(c, 0x2u);  // 0047E80D push 0x02
        c.ecx = c.esp + 0x38u;  // 0047E80F lea ecx, [esp+0x38]
        CallAt(c, 0x0045CDE0, 0x0047E818);  // 0047E813 call 0x0045CDE0
        c.ebx = R32(c.esp + 0x30u);  // 0047E818 mov ebx, [esp+0x30]
        c.ebx = c.ebx + 0xCu;  // 0047E81C add ebx, 0x0C
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E81F movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 0047E827 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0047E82B push eax
    c.ecx = c.esp + 0x18u;  // 0047E82C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0047E830 push ecx
    Push(c, c.edi);  // 0047E831 push edi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047E832 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047E838 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047E83E movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047E84A);  // 0047E844 call [0x0092261C]
    c.eax = R32(c.esp + 0x24u);  // 0047E84A mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x20u);  // 0047E84E mov edx, [esp+0x20]
    c.ecx = R32(c.esp + 0x28u);  // 0047E852 mov ecx, [esp+0x28]
    LoadSS(c, 3, R32(0x83EB24u));  // 0047E856 movss xmm3, dword ptr [0x0083EB24]
    W32(c.esp + 0x30u, c.eax);  // 0047E85E mov [esp+0x30], eax
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0047E862 movss xmm1, dword ptr [esp+0x30]
    c.eax = R32(c.esp + 0x44u);  // 0047E868 mov eax, [esp+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ebx + 0x4u);  // 0047E86C subss xmm1, [ebx+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0047E871 mov [esp+0x2C], edx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0047E875 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.ebx);  // 0047E87B subss xmm2, [ebx]
    W32(c.esp + 0x34u, c.ecx);  // 0047E87F mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0047E883 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebx + 0x8u);  // 0047E889 subss xmm0, [ebx+0x08]
    c.esp = c.esp + 0xCu;  // 0047E88E add esp, 0x0C
    ua = c.eax; ub = c.esi;
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0047E893 mulss xmm0, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0047E897 mulss xmm1, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0047E89B mulss xmm2, xmm3
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0047E89F movss [esp+0x2C], xmm0
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0047E8A5 movss [esp+0x48], xmm1
    W32(c.esp + 0x70u, c.xmm[2].u[0]);  // 0047E8AB movss [esp+0x70], xmm2
    if (ua <= ub) {  // 0047E8B1 jnbe 0x0047E8CD
        Push(c, 0x5u);  // 0047E8B3 push 0x05
        Push(c, 0x2u);  // 0047E8B5 push 0x02
        c.ecx = c.esp + 0x38u;  // 0047E8B7 lea ecx, [esp+0x38]
        CallAt(c, 0x0045CDE0, 0x0047E8C0);  // 0047E8BB call 0x0045CDE0
        c.ebx = R32(c.esp + 0x30u);  // 0047E8C0 mov ebx, [esp+0x30]
        LoadSS(c, 2, R32(c.esp + 0x70u));  // 0047E8C4 movss xmm2, dword ptr [esp+0x70]
        c.ebx = c.ebx + 0xCu;  // 0047E8CA add ebx, 0x0C
    }
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 0047E8CD movss xmm0, dword ptr [ebx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 0047E8D2 addss xmm0, [esp+0x2C]
    LoadSS(c, 1, R32(c.ebx + 0x4u));  // 0047E8D8 movss xmm1, dword ptr [ebx+0x04]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x48u));  // 0047E8DD addss xmm1, [esp+0x48]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.ebx));  // 0047E8E3 addss xmm2, [ebx]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047E8E7 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0047E8ED mov ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0047E8F1 movss [esp+0x20], xmm2
    c.edx = R32(c.esp + 0x20u);  // 0047E8F7 mov edx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0047E8FB movss [esp+0x24], xmm1
    c.eax = R32(c.esp + 0x24u);  // 0047E901 mov eax, [esp+0x24]
    W32(c.esp + 0x60u, c.ecx);  // 0047E905 mov [esp+0x60], ecx
    c.ecx = c.esp + 0x10u;  // 0047E909 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.edx);  // 0047E90D mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 0047E911 mov [esp+0x5C], eax
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047E915 mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011D640, 0x0047E922);  // 0047E91D call 0x0011D640
    ua = R32(c.esp + 0x38u); ub = 0x2u;
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0047E927 movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EEACu);  // 0047E92D subss xmm0, [0x0083EEAC]
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 0047E935 movss xmm1, dword ptr [esp+0x5C]
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 0047E93B movss xmm2, dword ptr [esp+0x58]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0047E941 movss [esp+0x20], xmm2
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0047E947 movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047E94D movss [esp+0x28], xmm0
    if (ua <= ub) {  // 0047E953 jnbe 0x0047E962
        Push(c, 0x6u);  // 0047E955 push 0x06
        Push(c, 0x3u);  // 0047E957 push 0x03
        c.ecx = c.esp + 0x38u;  // 0047E959 lea ecx, [esp+0x38]
        CallAt(c, 0x0045CDE0, 0x0047E962);  // 0047E95D call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x30u);  // 0047E962 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x20u);  // 0047E966 mov edx, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 0047E96A mov ecx, [esp+0x24]
    c.eax = c.eax + 0x18u;  // 0047E96E add eax, 0x18
    W32(c.eax, c.edx);  // 0047E971 mov [eax], edx
    c.edx = R32(c.esp + 0x28u);  // 0047E973 mov edx, [esp+0x28]
    W32(c.eax + 0x4u, c.ecx);  // 0047E977 mov [eax+0x04], ecx
    Push(c, 0x838A54u);  // 0047E97A push 0x838A54
    c.ecx = c.esp + 0x14u;  // 0047E97F lea ecx, [esp+0x14]
    W32(c.eax + 0x8u, c.edx);  // 0047E983 mov [eax+0x08], edx
    CallAt(c, 0x0011EB50, 0x0047E98B);  // 0047E986 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047E98B movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 0047E993 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0047E997 push eax
    c.ecx = c.esp + 0x18u;  // 0047E998 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0047E99C push ecx
    Push(c, c.edi);  // 0047E99D push edi
    W8(c.esp + 0xD0u, uint8_t(0x9u));  // 0047E99E mov byte ptr [esp+0xD0], 0x09
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047E9A6 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047E9AC movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047E9B2 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047E9BE);  // 0047E9B8 call [0x0092261C]
    c.eax = R32(c.esp + 0x60u);  // 0047E9BE mov eax, [esp+0x60]
    c.esi = R32(c.esp + 0x20u);  // 0047E9C2 mov esi, [esp+0x20]
    c.ebx = R32(c.esp + 0x24u);  // 0047E9C6 mov ebx, [esp+0x24]
    c.ebp = R32(c.esp + 0x28u);  // 0047E9CA mov ebp, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 0047E9CE add esp, 0x0C
    if (c.eax <= 0x2u) {  // 0047E9D4 jnbe 0x0047E9E3
        Push(c, 0x6u);  // 0047E9D6 push 0x06
        Push(c, 0x3u);  // 0047E9D8 push 0x03
        c.ecx = c.esp + 0x54u;  // 0047E9DA lea ecx, [esp+0x54]
        CallAt(c, 0x0045CDE0, 0x0047E9E3);  // 0047E9DE call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x4Cu);  // 0047E9E3 mov eax, [esp+0x4C]
    c.eax = c.eax + 0x18u;  // 0047E9E7 add eax, 0x18
    W32(c.eax, c.esi);  // 0047E9EA mov [eax], esi
    W32(c.eax + 0x4u, c.ebx);  // 0047E9EC mov [eax+0x04], ebx
    c.ecx = c.esp + 0x10u;  // 0047E9EF lea ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.ebp);  // 0047E9F3 mov [eax+0x08], ebp
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047E9F6 mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011D640, 0x0047EA03);  // 0047E9FE call 0x0011D640
    Push(c, 0x7FA47Cu);  // 0047EA03 push 0x7FA47C
    c.ecx = c.esp + 0x14u;  // 0047EA08 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047EA11);  // 0047EA0C call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047EA11 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 0047EA19 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0047EA1D push edx
    c.eax = c.esp + 0x18u;  // 0047EA1E lea eax, [esp+0x18]
    Push(c, c.eax);  // 0047EA22 push eax
    Push(c, c.edi);  // 0047EA23 push edi
    W8(c.esp + 0xD0u, uint8_t(0xAu));  // 0047EA24 mov byte ptr [esp+0xD0], 0x0A
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047EA2C movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047EA32 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047EA38 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047EA44);  // 0047EA3E call [0x0092261C]
    c.eax = R32(c.esp + 0x28u);  // 0047EA44 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x20u);  // 0047EA48 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0047EA4C mov edx, [esp+0x24]
    W32(c.esp + 0x34u, c.eax);  // 0047EA50 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0047EA54 movss xmm0, dword ptr [esp+0x34]
    c.eax = R32(c.esp + 0x44u);  // 0047EA5A mov eax, [esp+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EEACu);  // 0047EA5E subss xmm0, [0x0083EEAC]
    W32(c.esp + 0x2Cu, c.ecx);  // 0047EA66 mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0047EA6A movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 0047EA70 mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0047EA74 movss xmm1, dword ptr [esp+0x30]
    c.esp = c.esp + 0xCu;  // 0047EA7A add esp, 0x0C
    ua = c.eax; ub = 0x3u;
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0047EA80 movss [esp+0x20], xmm2
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0047EA86 movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047EA8C movss [esp+0x28], xmm0
    if (ua <= ub) {  // 0047EA92 jnbe 0x0047EAA1
        Push(c, 0x7u);  // 0047EA94 push 0x07
        Push(c, 0x4u);  // 0047EA96 push 0x04
        c.ecx = c.esp + 0x38u;  // 0047EA98 lea ecx, [esp+0x38]
        CallAt(c, 0x0045CDE0, 0x0047EAA1);  // 0047EA9C call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x30u);  // 0047EAA1 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x20u);  // 0047EAA5 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0047EAA9 mov edx, [esp+0x24]
    c.eax = c.eax + 0x24u;  // 0047EAAD add eax, 0x24
    W32(c.eax, c.ecx);  // 0047EAB0 mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0047EAB2 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0047EAB6 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0047EAB9 mov [eax+0x08], ecx
    c.ecx = c.esp + 0x10u;  // 0047EABC lea ecx, [esp+0x10]
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047EAC0 mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011D640, 0x0047EACD);  // 0047EAC8 call 0x0011D640
    Push(c, 0x8389C0u);  // 0047EACD push 0x8389C0
    c.ecx = c.esp + 0x14u;  // 0047EAD2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047EADB);  // 0047EAD6 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047EADB movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 0047EAE3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0047EAE7 push edx
    c.eax = c.esp + 0x18u;  // 0047EAE8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0047EAEC push eax
    Push(c, c.edi);  // 0047EAED push edi
    W8(c.esp + 0xD0u, uint8_t(0xBu));  // 0047EAEE mov byte ptr [esp+0xD0], 0x0B
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047EAF6 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047EAFC movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047EB02 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047EB0E);  // 0047EB08 call [0x0092261C]
    c.eax = R32(c.esp + 0x60u);  // 0047EB0E mov eax, [esp+0x60]
    c.ebx = R32(c.esp + 0x20u);  // 0047EB12 mov ebx, [esp+0x20]
    c.esi = R32(c.esp + 0x24u);  // 0047EB16 mov esi, [esp+0x24]
    c.ebp = R32(c.esp + 0x28u);  // 0047EB1A mov ebp, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 0047EB1E add esp, 0x0C
    if (c.eax <= 0x3u) {  // 0047EB24 jnbe 0x0047EB33
        Push(c, 0x7u);  // 0047EB26 push 0x07
        Push(c, 0x4u);  // 0047EB28 push 0x04
        c.ecx = c.esp + 0x54u;  // 0047EB2A lea ecx, [esp+0x54]
        CallAt(c, 0x0045CDE0, 0x0047EB33);  // 0047EB2E call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x4Cu);  // 0047EB33 mov eax, [esp+0x4C]
    c.eax = c.eax + 0x24u;  // 0047EB37 add eax, 0x24
    W32(c.eax, c.ebx);  // 0047EB3A mov [eax], ebx
    W32(c.eax + 0x4u, c.esi);  // 0047EB3C mov [eax+0x04], esi
    c.ecx = c.esp + 0x10u;  // 0047EB3F lea ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.ebp);  // 0047EB43 mov [eax+0x08], ebp
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047EB46 mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011D640, 0x0047EB53);  // 0047EB4E call 0x0011D640
    Push(c, 0x7FA47Cu);  // 0047EB53 push 0x7FA47C
    c.ecx = c.esp + 0x14u;  // 0047EB58 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047EB61);  // 0047EB5C call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0047EB61 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x10u;  // 0047EB69 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0047EB6D push ecx
    c.edx = c.esp + 0x18u;  // 0047EB6E lea edx, [esp+0x18]
    Push(c, c.edx);  // 0047EB72 push edx
    Push(c, c.edi);  // 0047EB73 push edi
    W8(c.esp + 0xD0u, uint8_t(0xCu));  // 0047EB74 mov byte ptr [esp+0xD0], 0x0C
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047EB7C movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047EB82 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047EB88 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047EB94);  // 0047EB8E call [0x0092261C]
    c.eax = R32(c.esp + 0x20u);  // 0047EB94 mov eax, [esp+0x20]
    c.edx = R32(c.esp + 0x28u);  // 0047EB98 mov edx, [esp+0x28]
    c.ecx = R32(c.esp + 0x24u);  // 0047EB9C mov ecx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.eax);  // 0047EBA0 mov [esp+0x2C], eax
    c.eax = R32(c.esp + 0x44u);  // 0047EBA4 mov eax, [esp+0x44]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0047EBA8 movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x34u, c.edx);  // 0047EBAE mov [esp+0x34], edx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0047EBB2 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ECCCu));  // 0047EBB8 addss xmm0, [0x0083ECCC]
    W32(c.esp + 0x30u, c.ecx);  // 0047EBC0 mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0047EBC4 movss xmm1, dword ptr [esp+0x30]
    c.esi = 0x4u;  // 0047EBCA mov esi, 0x04
    c.esp = c.esp + 0xCu;  // 0047EBCF add esp, 0x0C
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0047EBD4 movss [esp+0x20], xmm2
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0047EBDA movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047EBE0 movss [esp+0x28], xmm0
    if (ua <= ub) {  // 0047EBE6 jnbe 0x0047EBF5
        Push(c, 0x8u);  // 0047EBE8 push 0x08
        Push(c, 0x5u);  // 0047EBEA push 0x05
        c.ecx = c.esp + 0x38u;  // 0047EBEC lea ecx, [esp+0x38]
        CallAt(c, 0x0045CDE0, 0x0047EBF5);  // 0047EBF0 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x30u);  // 0047EBF5 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x20u);  // 0047EBF9 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0047EBFD mov edx, [esp+0x24]
    c.eax = c.eax + 0x30u;  // 0047EC01 add eax, 0x30
    W32(c.eax, c.ecx);  // 0047EC04 mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 0047EC06 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 0047EC0A mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0047EC0D mov [eax+0x08], ecx
    c.ecx = c.esp + 0x10u;  // 0047EC10 lea ecx, [esp+0x10]
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047EC14 mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011D640, 0x0047EC21);  // 0047EC1C call 0x0011D640
    c.edx = c.esp + 0x98u;  // 0047EC21 lea edx, [esp+0x98]
    Push(c, c.edi);  // 0047EC28 push edi
    Push(c, c.edx);  // 0047EC29 push edx
    CallAt(c, R32(0x922BA0u), 0x0047EC30);  // 0047EC2A call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0047EC30 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0047EC32 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x28u, c.ecx);  // 0047EC3A mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0047EC3E mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0047EC41 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0047EC45 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 0047EC48 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0047EC4C push ecx
    c.edx = c.esp + 0x20u;  // 0047EC4D lea edx, [esp+0x20]
    Push(c, c.edx);  // 0047EC51 push edx
    W32(c.esp + 0x38u, c.eax);  // 0047EC52 mov [esp+0x38], eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047EC56 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047EC5C movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0047EC62 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922290u), 0x0047EC6E);  // 0047EC68 call [0x00922290]
    c.ecx = R32(c.esp + 0x28u);  // 0047EC6E mov ecx, [esp+0x28]
    c.eax = R32(c.esp + 0x24u);  // 0047EC72 mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x2Cu);  // 0047EC76 mov edx, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 0047EC7A add esp, 0x10
    W32(c.esp + 0x40u, c.ecx);  // 0047EC7D mov [esp+0x40], ecx
    Push(c, 0x8389C0u);  // 0047EC81 push 0x8389C0
    c.ecx = c.esp + 0x14u;  // 0047EC86 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.eax);  // 0047EC8A mov [esp+0x40], eax
    W32(c.esp + 0x48u, c.edx);  // 0047EC8E mov [esp+0x48], edx
    CallAt(c, 0x0011EB50, 0x0047EC97);  // 0047EC92 call 0x0011EB50
    LoadSS(c, 1, R32(0x83EEACu));  // 0047EC97 movss xmm1, dword ptr [0x0083EEAC]
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0047EC9F movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0047ECA5 mulss xmm0, xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0047ECA9 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0047ECAF movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0047ECB5 mulss xmm0, xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0047ECB9 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0047ECBF movss xmm0, dword ptr [esp+0x3C]
    c.eax = c.esp + 0x10u;  // 0047ECC5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0047ECC9 push eax
    c.ecx = c.esp + 0x18u;  // 0047ECCA lea ecx, [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0047ECCE mulss xmm0, xmm1
    Push(c, c.ecx);  // 0047ECD2 push ecx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0047ECD3 movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0047ECD9 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edi);  // 0047ECE1 push edi
    W8(c.esp + 0xD0u, uint8_t(0xDu));  // 0047ECE2 mov byte ptr [esp+0xD0], 0x0D
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047ECEA movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047ECF0 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047ECF6 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x0047ED02);  // 0047ECFC call [0x0092261C]
    c.eax = R32(c.esp + 0x24u);  // 0047ED02 mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x20u);  // 0047ED06 mov edx, [esp+0x20]
    c.ecx = R32(c.esp + 0x28u);  // 0047ED0A mov ecx, [esp+0x28]
    W32(c.esp + 0x30u, c.eax);  // 0047ED0E mov [esp+0x30], eax
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0047ED12 movss xmm1, dword ptr [esp+0x30]
    c.eax = R32(c.esp + 0x60u);  // 0047ED18 mov eax, [esp+0x60]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x54u));  // 0047ED1C addss xmm1, [esp+0x54]
    W32(c.esp + 0x2Cu, c.edx);  // 0047ED22 mov [esp+0x2C], edx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0047ED26 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x7Cu));  // 0047ED2C addss xmm2, [esp+0x7C]
    W32(c.esp + 0x34u, c.ecx);  // 0047ED32 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0047ED36 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 0047ED3C addss xmm0, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 0047ED42 add esp, 0x0C
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0047ED47 movss [esp+0x20], xmm2
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0047ED4D movss [esp+0x24], xmm1
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047ED53 movss [esp+0x28], xmm0
    if (ua <= ub) {  // 0047ED59 jnbe 0x0047ED68
        Push(c, 0x8u);  // 0047ED5B push 0x08
        Push(c, 0x5u);  // 0047ED5D push 0x05
        c.ecx = c.esp + 0x54u;  // 0047ED5F lea ecx, [esp+0x54]
        CallAt(c, 0x0045CDE0, 0x0047ED68);  // 0047ED63 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x4Cu);  // 0047ED68 mov eax, [esp+0x4C]
    c.edx = R32(c.esp + 0x20u);  // 0047ED6C mov edx, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 0047ED70 mov ecx, [esp+0x24]
    c.eax = c.eax + 0x30u;  // 0047ED74 add eax, 0x30
    W32(c.eax, c.edx);  // 0047ED77 mov [eax], edx
    c.edx = R32(c.esp + 0x28u);  // 0047ED79 mov edx, [esp+0x28]
    W32(c.eax + 0x4u, c.ecx);  // 0047ED7D mov [eax+0x04], ecx
    c.ecx = c.esp + 0x10u;  // 0047ED80 lea ecx, [esp+0x10]
    W32(c.eax + 0x8u, c.edx);  // 0047ED84 mov [eax+0x08], edx
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047ED87 mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011D640, 0x0047ED94);  // 0047ED8F call 0x0011D640
    Push(c, 0x83AB88u);  // 0047ED94 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0047ED99 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0047EDA2);  // 0047ED9D call 0x0011EB50
    c.eax = R32(0x921D1Cu);  // 0047EDA2 mov eax, [0x00921D1C]
    Push(c, c.eax);  // 0047EDA7 push eax
    c.ecx = c.esp + 0x9Cu;  // 0047EDA8 lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0047EDAF push ecx
    W8(c.esp + 0xCCu, uint8_t(0xEu));  // 0047EDB0 mov byte ptr [esp+0xCC], 0x0E
    CallAt(c, R32(0x922B20u), 0x0047EDBE);  // 0047EDB8 call [0x00922B20]
    c.edx = R32(c.eax);  // 0047EDBE mov edx, [eax]
    W32(c.esp + 0x28u, c.edx);  // 0047EDC0 mov [esp+0x28], edx
    c.ecx = R32(c.eax + 0x4u);  // 0047EDC4 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.ecx);  // 0047EDC7 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047EDCB mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0047EDCE push 0x00
    c.eax = c.esp + 0x2Cu;  // 0047EDD0 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0047EDD4 push eax
    c.ecx = c.esp + 0x20u;  // 0047EDD5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0047EDD9 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0047EDDA mov [esp+0x3C], edx
    CallAt(c, R32(0x9222F0u), 0x0047EDE4);  // 0047EDDE call [0x009222F0]
    c.esi = c.eax;  // 0047EDE4 mov esi, eax
    c.esp = c.esp + 0x14u;  // 0047EDE6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0047EDE9 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0047EDED mov [esp+0x48], esi
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0047EDF1 mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011D640, 0x0047EDFE);  // 0047EDF9 call 0x0011D640
    c.edx = R32(0x921D1Cu);  // 0047EDFE mov edx, [0x00921D1C]
    Push(c, c.edx);  // 0047EE04 push edx
    CallAt(c, R32(0x92250Cu), 0x0047EE0B);  // 0047EE05 call [0x0092250C]
    c.eax = R32(0x921D1Cu);  // 0047EE0B mov eax, [0x00921D1C]
    Push(c, c.esi);  // 0047EE10 push esi
    Push(c, c.eax);  // 0047EE11 push eax
    CallAt(c, R32(0x9224FCu), 0x0047EE18);  // 0047EE12 call [0x009224FC]
    c.edx = R32(c.esp + 0x44u);  // 0047EE18 mov edx, [esp+0x44]
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0047EE1C mov cl, byte ptr [0x00922ED0]
    c.eax = 0u;  // 0047EE22 xor eax, eax
    c.esp = c.esp + 0xCu;  // 0047EE24 add esp, 0x0C
    c.esi = 0u;  // 0047EE27 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0047EE2B setnle al
    W8(c.esp + 0x10u, uint8_t((c.ecx & 0xFF)));  // 0047EE2E mov byte ptr [esp+0x10], cl
    if (c.eax == 0) goto loc_0047F1FA;  // 0047EE34 jz 0x0047F1FA
    c.ebx = c.ebx;  // 0047EE3A lea ebx, [ebx]
loc_0047EE40:
    if (c.esi < R32(c.esp + 0x38u)) {  // 0047EE44 jnb 0x0047EE5B
        c.edx = R32(c.esp + 0x30u);  // 0047EE46 mov edx, [esp+0x30]
        c.edi = c.esi + c.esi * 2;  // 0047EE4A lea edi, [esi+esi*2]
        c.edi = c.edi << 2u;  // 0047EE4D shl edi, 0x02
        c.ebp = c.edi + c.edx * 1;  // 0047EE50 lea ebp, [edi+edx*1]
        W32(c.esp + 0x68u, c.ebp);  // 0047EE53 mov [esp+0x68], ebp
        c.ebx = c.ebp;  // 0047EE57 mov ebx, ebp
        goto loc_0047EE7F;  // 0047EE59 jmp 0x0047EE7F
    }
    c.eax = c.esi + 0x4u;  // 0047EE5B lea eax, [esi+0x04]
    Push(c, c.eax);  // 0047EE5E push eax
    c.ecx = c.esi + 0x1u;  // 0047EE5F lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 0047EE62 push ecx
    c.ecx = c.esp + 0x38u;  // 0047EE63 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CDE0, 0x0047EE6C);  // 0047EE67 call 0x0045CDE0
    c.edx = R32(c.esp + 0x30u);  // 0047EE6C mov edx, [esp+0x30]
    c.edi = c.esi + c.esi * 2;  // 0047EE70 lea edi, [esi+esi*2]
    c.edi = c.edi << 2u;  // 0047EE73 shl edi, 0x02
    c.ebx = c.edi + c.edx * 1;  // 0047EE76 lea ebx, [edi+edx*1]
    W32(c.esp + 0x68u, c.ebx);  // 0047EE79 mov [esp+0x68], ebx
    c.ebp = c.ebx;  // 0047EE7D mov ebp, ebx
loc_0047EE7F:
    c.eax = R32(0x921D1Cu);  // 0047EE7F mov eax, [0x00921D1C]
    Push(c, c.eax);  // 0047EE84 push eax
    c.ecx = c.esp + 0xB4u;  // 0047EE85 lea ecx, [esp+0xB4]
    Push(c, c.ecx);  // 0047EE8C push ecx
    CallAt(c, R32(0x922B20u), 0x0047EE93);  // 0047EE8D call [0x00922B20]
    c.edx = R32(c.eax);  // 0047EE93 mov edx, [eax]
    W32(c.esp + 0xACu, c.edx);  // 0047EE95 mov [esp+0xAC], edx
    c.ecx = R32(c.eax + 0x4u);  // 0047EE9C mov ecx, [eax+0x04]
    W32(c.esp + 0xB0u, c.ecx);  // 0047EE9F mov [esp+0xB0], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047EEA6 mov edx, [eax+0x08]
    c.eax = c.esp + 0xACu;  // 0047EEA9 lea eax, [esp+0xAC]
    Push(c, c.ebx);  // 0047EEB0 push ebx
    Push(c, c.eax);  // 0047EEB1 push eax
    W32(c.esp + 0xBCu, c.edx);  // 0047EEB2 mov [esp+0xBC], edx
    CallAt(c, R32(0x922268u), 0x0047EEBF);  // 0047EEB9 call [0x00922268]
    { uint32_t ea = (uint32_t)(0x7FA478u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0047EEBF fmul [0x007FA478]
    c.eax = R32(c.esp + 0x48u);  // 0047EEC5 mov eax, [esp+0x48]
    c.esp = c.esp + 0x10u;  // 0047EEC9 add esp, 0x10
    ua = c.esi; ub = c.eax;
    FstpF(c, c.esp + 0x6Cu);  // 0047EECE fstp [esp+0x6C]
    if (ua < ub) {  // 0047EED2 jnb 0x0047EED8
        c.eax = c.ebp;  // 0047EED4 mov eax, ebp
        goto loc_0047EEF3;  // 0047EED6 jmp 0x0047EEF3
    }
    c.ecx = c.esi + 0x4u;  // 0047EED8 lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 0047EEDB push ecx
    c.edx = c.esi + 0x1u;  // 0047EEDC lea edx, [esi+0x01]
    Push(c, c.edx);  // 0047EEDF push edx
    c.ecx = c.esp + 0x38u;  // 0047EEE0 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CDE0, 0x0047EEE9);  // 0047EEE4 call 0x0045CDE0
    c.eax = R32(c.esp + 0x30u);  // 0047EEE9 mov eax, [esp+0x30]
    c.eax = c.eax + c.edi;  // 0047EEED add eax, edi
    W32(c.esp + 0x68u, c.eax);  // 0047EEEF mov [esp+0x68], eax
loc_0047EEF3:
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0047EEF3 movss xmm0, dword ptr [eax+0x04]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0047EEF8 movss xmm1, dword ptr [eax+0x08]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EB3Cu));  // 0047EEFD addss xmm1, [0x0083EB3C]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0047EF05 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(c.eax));  // 0047EF0E movss xmm0, dword ptr [eax]
    ua = c.esi; ub = R32(c.esp + 0x54u);
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 0047EF16 movss [esp+0x90], xmm1
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0047EF1F movss [esp+0x98], xmm0
    if (ua >= ub) {  // 0047EF28 jb 0x0047EF44
        c.edx = c.esi + 0x4u;  // 0047EF2A lea edx, [esi+0x04]
        Push(c, c.edx);  // 0047EF2D push edx
        c.eax = c.esi + 0x1u;  // 0047EF2E lea eax, [esi+0x01]
        Push(c, c.eax);  // 0047EF31 push eax
        c.ecx = c.esp + 0x54u;  // 0047EF32 lea ecx, [esp+0x54]
        CallAt(c, 0x0045CDE0, 0x0047EF3B);  // 0047EF36 call 0x0045CDE0
        LoadSS(c, 1, R32(c.esp + 0x90u));  // 0047EF3B movss xmm1, dword ptr [esp+0x90]
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 0047EF44 mov ecx, [esp+0x4C]
    LoadSS(c, 0, R32(c.edi + c.ecx * 1 + 0x8u));  // 0047EF48 movss xmm0, dword ptr [edi+ecx*1+0x08]
    LoadSS(c, 2, R32(c.edi + c.ecx * 1));  // 0047EF4E movss xmm2, dword ptr [edi+ecx*1]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x98u);  // 0047EF53 subss xmm2, [esp+0x98]
    c.eax = c.edi + c.ecx * 1;  // 0047EF5C lea eax, [edi+ecx*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0047EF5F subss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0047EF63 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x94u);  // 0047EF68 subss xmm1, [esp+0x94]
    c.edx = c.esp + 0x70u;  // 0047EF71 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0047EF75 push edx
    c.eax = c.esp + 0x18u;  // 0047EF76 lea eax, [esp+0x18]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0047EF7A movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0047EF80 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 0047EF88 push eax
    W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 0047EF89 movss [esp+0x78], xmm2
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 0047EF8F movss [esp+0x7C], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0047EF95 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0047EF9B movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0047EFA1 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922284u), 0x0047EFAD);  // 0047EFA7 call [0x00922284]
    c.eax = R32(c.esp + 0x40u);  // 0047EFAD mov eax, [esp+0x40]
    c.ebp = R32(c.esp + 0x1Cu);  // 0047EFB1 mov ebp, [esp+0x1C]
    c.ebx = R32(c.esp + 0x20u);  // 0047EFB5 mov ebx, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 0047EFB9 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0047EFBD add esp, 0x08
    c.eax = c.eax - 1u;  // 0047EFC0 dec eax
    c.edx = 0u;  // 0047EFC1 xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0047EFC5 setl dl
    W32(c.esp + 0x3Cu, c.ebp);  // 0047EFC8 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebx);  // 0047EFCC mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ecx);  // 0047EFD0 mov [esp+0x44], ecx
    c.eax = c.edx;  // 0047EFD4 mov eax, edx
    if (c.eax == 0) goto loc_0047F060;  // 0047EFD8 jz 0x0047F060
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 0047EFDE mov al, byte ptr [esp+0x10]
    ua = (c.eax & 0xFF);
    LoadSS(c, 3, R32(c.esp + 0x3Cu));  // 0047EFE4 movss xmm3, dword ptr [esp+0x3C]
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0047EFEA movss xmm1, dword ptr [esp+0x40]
    LoadSS(c, 2, R32(0x83EBA8u));  // 0047EFF0 movss xmm2, dword ptr [0x0083EBA8]
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0047EFF8 movss xmm0, dword ptr [esp+0x44]
    if (ua != 0) {  // 0047EFFE jz 0x0047F031
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 0047F000 subss xmm0, xmm2
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0047F004 movss [esp+0x28], xmm0
        c.eax = R32(c.esp + 0x28u);  // 0047F00A mov eax, [esp+0x28]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 0047F00E subss xmm3, xmm2
        W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 0047F012 movss [esp+0x20], xmm3
        c.ebp = R32(c.esp + 0x20u);  // 0047F018 mov ebp, [esp+0x20]
        W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0047F01C movss [esp+0x24], xmm1
        c.ebx = R32(c.esp + 0x24u);  // 0047F022 mov ebx, [esp+0x24]
        W8(c.esp + 0x10u, uint8_t(0x0u));  // 0047F026 mov byte ptr [esp+0x10], 0x00
        W32(c.esp + 0x44u, c.eax);  // 0047F02B mov [esp+0x44], eax
        goto loc_0047F060;  // 0047F02F jmp 0x0047F060
    }
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0047F031 addss xmm0, xmm2
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0047F035 movss [esp+0x60], xmm0
    c.ecx = R32(c.esp + 0x60u);  // 0047F03B mov ecx, [esp+0x60]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0047F03F addss xmm3, xmm2
    W32(c.esp + 0x58u, c.xmm[3].u[0]);  // 0047F043 movss [esp+0x58], xmm3
    c.ebp = R32(c.esp + 0x58u);  // 0047F049 mov ebp, [esp+0x58]
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0047F04D movss [esp+0x5C], xmm1
    c.ebx = R32(c.esp + 0x5Cu);  // 0047F053 mov ebx, [esp+0x5C]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0047F057 mov byte ptr [esp+0x10], 0x01
    W32(c.esp + 0x44u, c.ecx);  // 0047F05C mov [esp+0x44], ecx
loc_0047F060:
    c.edx = R32(0x921D1Cu);  // 0047F060 mov edx, [0x00921D1C]
    Push(c, 0x20u);  // 0047F066 push 0x20
    W32(c.esp + 0x30u, c.edx);  // 0047F068 mov [esp+0x30], edx
    CallAt(c, R32(0x922928u), 0x0047F072);  // 0047F06C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0047F072 add esp, 0x04
    if (c.eax != 0) {  // 0047F077 jz 0x0047F0A9
        c.ecx = R32(c.esp + 0x2Cu);  // 0047F079 mov ecx, [esp+0x2C]
        c.edx = c.eax + 0xCu;  // 0047F07D lea edx, [eax+0x0C]
        W32(c.eax, 0x7F4C08u);  // 0047F080 mov dword ptr [eax], 0x7F4C08
        W32(c.eax + 0x4u, 0x123900u);  // 0047F086 mov dword ptr [eax+0x04], 0x123900
        W32(c.eax + 0x8u, c.ecx);  // 0047F08D mov [eax+0x08], ecx
        c.ecx = R32(c.esp + 0x44u);  // 0047F090 mov ecx, [esp+0x44]
        W32(c.edx, c.ebp);  // 0047F094 mov [edx], ebp
        W32(c.edx + 0x4u, c.ebx);  // 0047F096 mov [edx+0x04], ebx
        c.ebx = R32(c.esp + 0x6Cu);  // 0047F099 mov ebx, [esp+0x6C]
        W32(c.edx + 0x8u, c.ecx);  // 0047F09D mov [edx+0x08], ecx
        W32(c.eax + 0x18u, c.ebx);  // 0047F0A0 mov [eax+0x18], ebx
        W8(c.eax + 0x1Cu, uint8_t(0x0u));  // 0047F0A3 mov byte ptr [eax+0x1C], 0x00
        goto loc_0047F0AF;  // 0047F0A7 jmp 0x0047F0AF
    }
    c.ebx = R32(c.esp + 0x6Cu);  // 0047F0A9 mov ebx, [esp+0x6C]
    c.eax = 0u;  // 0047F0AD xor eax, eax
loc_0047F0AF:
    c.edx = R32(c.esp + 0x2Cu);  // 0047F0AF mov edx, [esp+0x2C]
    Push(c, 0x0u);  // 0047F0B3 push 0x00
    Push(c, c.eax);  // 0047F0B5 push eax
    Push(c, c.edx);  // 0047F0B6 push edx
    Push(c, 0x0u);  // 0047F0B7 push 0x00
    Push(c, 0x0u);  // 0047F0B9 push 0x00
    Push(c, 0x0u);  // 0047F0BB push 0x00
    CallAt(c, R32(0x92216Cu), 0x0047F0C3);  // 0047F0BD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0047F0C3 add esp, 0x18
    if (c.esi == 0) {  // 0047F0C8 jnz 0x0047F10F
        c.eax = R32(c.esp + 0x38u);  // 0047F0CA mov eax, [esp+0x38]
        ua = c.eax;
        W32(c.esp + 0x2Cu, c.ebx);  // 0047F0D0 mov [esp+0x2C], ebx
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0047F0D4 movss xmm0, dword ptr [esp+0x2C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 0047F0DA mulss xmm0, [0x0083EB24]
        W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0047F0E2 movss [esp+0x8C], xmm0
        if (int32_t(ua) == 0) {  // 0047F0EB jnbe 0x0047F0FA
            Push(c, 0x4u);  // 0047F0ED push 0x04
            Push(c, 0x1u);  // 0047F0EF push 0x01
            c.ecx = c.esp + 0x38u;  // 0047F0F1 lea ecx, [esp+0x38]
            CallAt(c, 0x0045CDE0, 0x0047F0FA);  // 0047F0F5 call 0x0045CDE0
        }
        c.eax = R32(c.esp + 0x8Cu);  // 0047F0FA mov eax, [esp+0x8C]
        c.ecx = R32(c.esp + 0x30u);  // 0047F101 mov ecx, [esp+0x30]
        Push(c, 0x0u);  // 0047F105 push 0x00
        Push(c, c.eax);  // 0047F107 push eax
        Push(c, c.ebx);  // 0047F108 push ebx
        Push(c, c.ecx);  // 0047F109 push ecx
        goto loc_0047F1B6;  // 0047F10A jmp 0x0047F1B6
    }
    c.eax = R32(c.esp + 0x38u);  // 0047F10F mov eax, [esp+0x38]
    c.eax = c.eax - 1u;  // 0047F113 dec eax
    ua = c.esi; ub = c.eax;
    c.eax = R32(c.esp + 0x38u);  // 0047F116 mov eax, [esp+0x38]
    if (ua == ub) {  // 0047F11A jnz 0x0047F18F
        ua = c.esi; ub = c.eax;
        W32(c.esp + 0x2Cu, c.ebx);  // 0047F11E mov [esp+0x2C], ebx
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0047F122 movss xmm0, dword ptr [esp+0x2C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBA8u));  // 0047F128 mulss xmm0, [0x0083EBA8]
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0047F130 movss [esp+0x6C], xmm0
        c.ebx = R32(c.esp + 0x6Cu);  // 0047F136 mov ebx, [esp+0x6C]
        W32(c.esp + 0x2Cu, c.ebx);  // 0047F13A mov [esp+0x2C], ebx
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0047F13E movss xmm0, dword ptr [esp+0x2C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC18u));  // 0047F144 mulss xmm0, [0x0083EC18]
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0047F14C movss [esp+0x64], xmm0
        if (ua < ub) {  // 0047F152 jnb 0x0047F168
            c.eax = R32(c.esp + 0x64u);  // 0047F154 mov eax, [esp+0x64]
            c.edi = R32(c.esp + 0x68u);  // 0047F158 mov edi, [esp+0x68]
            c.ecx = R32(c.esp + 0x48u);  // 0047F15C mov ecx, [esp+0x48]
            Push(c, c.eax);  // 0047F160 push eax
            Push(c, 0x0u);  // 0047F161 push 0x00
            Push(c, c.ebx);  // 0047F163 push ebx
            Push(c, c.edi);  // 0047F164 push edi
            Push(c, c.ecx);  // 0047F165 push ecx
            goto loc_0047F1BB;  // 0047F166 jmp 0x0047F1BB
        }
        c.eax = c.esi + 0x4u;  // 0047F168 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0047F16B push eax
        c.ecx = c.esi + 0x1u;  // 0047F16C lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0047F16F push ecx
        c.ecx = c.esp + 0x38u;  // 0047F170 lea ecx, [esp+0x38]
        CallAt(c, 0x0045CDE0, 0x0047F179);  // 0047F174 call 0x0045CDE0
        c.eax = R32(c.esp + 0x64u);  // 0047F179 mov eax, [esp+0x64]
        c.edx = R32(c.esp + 0x30u);  // 0047F17D mov edx, [esp+0x30]
        c.ecx = R32(c.esp + 0x48u);  // 0047F181 mov ecx, [esp+0x48]
        Push(c, c.eax);  // 0047F185 push eax
        Push(c, 0x0u);  // 0047F186 push 0x00
        Push(c, c.ebx);  // 0047F188 push ebx
        c.edi = c.edi + c.edx;  // 0047F189 add edi, edx
        Push(c, c.edi);  // 0047F18B push edi
        Push(c, c.ecx);  // 0047F18C push ecx
        goto loc_0047F1BB;  // 0047F18D jmp 0x0047F1BB
    }
    if (c.esi < c.eax) {  // 0047F191 jnb 0x0047F199
        c.edi = R32(c.esp + 0x68u);  // 0047F193 mov edi, [esp+0x68]
        goto loc_0047F1B0;  // 0047F197 jmp 0x0047F1B0
    }
    c.edx = c.esi + 0x4u;  // 0047F199 lea edx, [esi+0x04]
    Push(c, c.edx);  // 0047F19C push edx
    c.eax = c.esi + 0x1u;  // 0047F19D lea eax, [esi+0x01]
    Push(c, c.eax);  // 0047F1A0 push eax
    c.ecx = c.esp + 0x38u;  // 0047F1A1 lea ecx, [esp+0x38]
    CallAt(c, 0x0045CDE0, 0x0047F1AA);  // 0047F1A5 call 0x0045CDE0
    c.ecx = R32(c.esp + 0x30u);  // 0047F1AA mov ecx, [esp+0x30]
    c.edi = c.edi + c.ecx;  // 0047F1AE add edi, ecx
loc_0047F1B0:
    Push(c, 0x0u);  // 0047F1B0 push 0x00
    Push(c, 0x0u);  // 0047F1B2 push 0x00
    Push(c, c.ebx);  // 0047F1B4 push ebx
    Push(c, c.edi);  // 0047F1B5 push edi
loc_0047F1B6:
    c.edx = R32(c.esp + 0x58u);  // 0047F1B6 mov edx, [esp+0x58]
    Push(c, c.edx);  // 0047F1BA push edx
loc_0047F1BB:
    CallAt(c, R32(0x922794u), 0x0047F1C1);  // 0047F1BB call [0x00922794]
    c.esp = c.esp + 0x14u;  // 0047F1C1 add esp, 0x14
    c.eax = 0x2A63B2D6u;  // 0047F1C4 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0047F1C9 push eax
    Push(c, c.ecx);  // 0047F1CA push ecx
    c.ecx = R32(c.esp + 0x50u);  // 0047F1CB mov ecx, [esp+0x50]
    c.eax = c.esp;  // 0047F1CF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0047F1D1 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0047F1D5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0047F1DC);  // 0047F1D7 call 0x0011E570
    c.edx = R32(c.esp + 0x40u);  // 0047F1DC mov edx, [esp+0x40]
    c.esp = c.esp + 0x8u;  // 0047F1E0 add esp, 0x08
    c.esi = c.esi + 1u;  // 0047F1E3 inc esi
    c.eax = 0u;  // 0047F1E4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0047F1E8 setl al
    if (c.eax != 0) goto loc_0047EE40;  // 0047F1ED jnz 0x0047EE40
    c.edi = R32(c.esp + 0x88u);  // 0047F1F3 mov edi, [esp+0x88]
loc_0047F1FA:
    c.edx = R32(0x921D1Cu);  // 0047F1FA mov edx, [0x00921D1C]
    Push(c, c.edx);  // 0047F200 push edx
    Push(c, c.edi);  // 0047F201 push edi
    CallAt(c, R32(0x92252Cu), 0x0047F208);  // 0047F202 call [0x0092252C]
    c.eax = R32(0x921D04u);  // 0047F208 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0047F20D add esp, 0x08
    if (c.eax != 0) {  // 0047F212 jz 0x0047F219
        c.eax = c.eax + 0x4u;  // 0047F214 add eax, 0x04
        goto loc_0047F21B;  // 0047F217 jmp 0x0047F21B
    }
    c.eax = 0u;  // 0047F219 xor eax, eax
loc_0047F21B:
    c.eax = R32(c.eax);  // 0047F21B mov eax, [eax]
    Push(c, 0xF0B4691Au);  // 0047F21D push 0xF0B4691A
    Push(c, c.eax);  // 0047F222 push eax
    CallAt(c, R32(0x9221A4u), 0x0047F229);  // 0047F223 call [0x009221A4]
    Push(c, 0x0u);  // 0047F229 push 0x00
    CallAt(c, 0x0011E540, 0x0047F230);  // 0047F22B call 0x0011E540
    c.eax = R32(0x921D1Cu);  // 0047F230 mov eax, [0x00921D1C]
    Push(c, 0x0u);  // 0047F235 push 0x00
    Push(c, c.eax);  // 0047F237 push eax
    CallAt(c, R32(0x922824u), 0x0047F23E);  // 0047F238 call [0x00922824]
    c.ecx = R32(0x921D1Cu);  // 0047F23E mov ecx, [0x00921D1C]
    Push(c, 0x0u);  // 0047F244 push 0x00
    Push(c, c.ecx);  // 0047F246 push ecx
    CallAt(c, R32(0x922828u), 0x0047F24D);  // 0047F247 call [0x00922828]
    c.eax = R32(0x921D04u);  // 0047F24D mov eax, [0x00921D04]
    c.esp = c.esp + 0x1Cu;  // 0047F252 add esp, 0x1C
    if (c.eax != 0) {  // 0047F257 jz 0x0047F25E
        c.eax = c.eax + 0x4u;  // 0047F259 add eax, 0x04
        goto loc_0047F260;  // 0047F25C jmp 0x0047F260
    }
    c.eax = 0u;  // 0047F25E xor eax, eax
loc_0047F260:
    c.esi = R32(c.eax);  // 0047F260 mov esi, [eax]
    Push(c, 0xCu);  // 0047F262 push 0x0C
    CallAt(c, R32(0x922928u), 0x0047F26A);  // 0047F264 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0047F26A add esp, 0x04
    if (c.eax != 0) {  // 0047F26F jz 0x0047F283
        W32(c.eax, 0x7F5BA0u);  // 0047F271 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46CFE0u);  // 0047F277 mov dword ptr [eax+0x04], 0x46CFE0
        W32(c.eax + 0x8u, c.esi);  // 0047F27E mov [eax+0x08], esi
        goto loc_0047F285;  // 0047F281 jmp 0x0047F285
    }
    c.eax = 0u;  // 0047F283 xor eax, eax
loc_0047F285:
    Push(c, 0x0u);  // 0047F285 push 0x00
    Push(c, c.eax);  // 0047F287 push eax
    Push(c, c.esi);  // 0047F288 push esi
    Push(c, 0x0u);  // 0047F289 push 0x00
    Push(c, 0x0u);  // 0047F28B push 0x00
    Push(c, 0x0u);  // 0047F28D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0047F295);  // 0047F28F call [0x0092216C]
    c.edx = R32(0x921D1Cu);  // 0047F295 mov edx, [0x00921D1C]
    Push(c, 0x0u);  // 0047F29B push 0x00
    Push(c, c.edx);  // 0047F29D push edx
    CallAt(c, R32(0x922844u), 0x0047F2A4);  // 0047F29E call [0x00922844]
    c.eax = R32(0x921D04u);  // 0047F2A4 mov eax, [0x00921D04]
    c.esp = c.esp + 0x20u;  // 0047F2A9 add esp, 0x20
    if (c.eax != 0) {  // 0047F2AE jz 0x0047F2B5
        c.ecx = c.eax + 0x4u;  // 0047F2B0 lea ecx, [eax+0x04]
        goto loc_0047F2B7;  // 0047F2B3 jmp 0x0047F2B7
    }
    c.ecx = 0u;  // 0047F2B5 xor ecx, ecx
loc_0047F2B7:
    LoadSS(c, 0, R32(0x83EB20u));  // 0047F2B7 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 0047F2BF push ecx
    c.eax = c.esp;  // 0047F2C0 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0047F2C2 mov byte ptr [eax], 0x00
    W32(c.esp + 0x68u, c.esp);  // 0047F2C5 mov [esp+0x68], esp
    Push(c, c.ecx);  // 0047F2C9 push ecx
    c.eax = c.esp;  // 0047F2CA mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0047F2CC mov [esp+0x6C], esp
    Push(c, c.ecx);  // 0047F2D0 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0047F2D1 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 0047F2D5 mov ecx, [ecx]
    c.eax = c.esp;  // 0047F2D7 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 0047F2D9 mov [esp+0x70], esp
    W32(c.eax, c.ecx);  // 0047F2DD mov [eax], ecx
    CallAt(c, 0x00148CE0, 0x0047F2E4);  // 0047F2DF call 0x00148CE0
    c.edx = R32(0x921D1Cu);  // 0047F2E4 mov edx, [0x00921D1C]
    Push(c, 0x1u);  // 0047F2EA push 0x01
    Push(c, c.edx);  // 0047F2EC push edx
    CallAt(c, R32(0x92255Cu), 0x0047F2F3);  // 0047F2ED call [0x0092255C]
    LoadSS(c, 0, R32(0x83EC24u));  // 0047F2F3 movss xmm0, dword ptr [0x0083EC24]
    c.esi = R32(0x921D1Cu);  // 0047F2FB mov esi, [0x00921D1C]
    Push(c, 0x10u);  // 0047F301 push 0x10
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0047F303 movss [esp+0x7C], xmm0
    CallAt(c, R32(0x922928u), 0x0047F30F);  // 0047F309 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0047F30F add esp, 0x18
    if (c.eax != 0) {  // 0047F314 jz 0x0047F32F
        c.ecx = R32(c.esp + 0x64u);  // 0047F316 mov ecx, [esp+0x64]
        W32(c.eax, 0x7F4A70u);  // 0047F31A mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x46D160u);  // 0047F320 mov dword ptr [eax+0x04], 0x46D160
        W32(c.eax + 0x8u, c.esi);  // 0047F327 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0047F32A mov [eax+0x0C], ecx
        goto loc_0047F331;  // 0047F32D jmp 0x0047F331
    }
    c.eax = 0u;  // 0047F32F xor eax, eax
loc_0047F331:
    Push(c, 0x0u);  // 0047F331 push 0x00
    Push(c, c.eax);  // 0047F333 push eax
    Push(c, c.esi);  // 0047F334 push esi
    Push(c, 0x0u);  // 0047F335 push 0x00
    Push(c, 0x0u);  // 0047F337 push 0x00
    Push(c, 0x0u);  // 0047F339 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0047F341);  // 0047F33B call [0x0092216C]
    c.eax = R32(c.esp + 0x64u);  // 0047F341 mov eax, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 0047F345 add esp, 0x18
    ua = c.eax;
    W8(c.esp + 0xC4u, uint8_t(0x0u));  // 0047F34A mov byte ptr [esp+0xC4], 0x00
    if (ua != 0) {  // 0047F352 jz 0x0047F35D
        Push(c, c.eax);  // 0047F354 push eax
        CallAt(c, 0x002F5E10, 0x0047F35A);  // 0047F355 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0047F35A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 0047F35D mov eax, [esp+0x30]
    ua = c.eax;
    W32(c.esp + 0xC4u, 0xFFFFFFFFu);  // 0047F363 mov dword ptr [esp+0xC4], 0xFFFFFFFF
    if (ua != 0) {  // 0047F36E jz 0x0047F379
        Push(c, c.eax);  // 0047F370 push eax
        CallAt(c, 0x002F5E10, 0x0047F376);  // 0047F371 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0047F376 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xBCu);  // 0047F379 mov ecx, [esp+0xBC]
    c.edi = Pop(c);  // 0047F380 pop edi
    c.esi = Pop(c);  // 0047F381 pop esi
    c.ebp = Pop(c);  // 0047F382 pop ebp
    W32(c.fs_base, c.ecx);  // 0047F383 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0047F38A pop ebx
    c.esp = c.esp + 0xB8u;  // 0047F38B add esp, 0xB8
    return Ret(c);  // 0047F391 ret
}

// BroLvl_oran_WaitTillLoop_4820E0 (004820E0): a piece of FUN_00482070 (+0x70); the texts active, done, event3_objective_0, event3_objective_1, event3_objective_2, event3_objective_3, event4_objective_0, event4_objective_1, event4_objective_2, event4_objective_3, ENTERED_HANGER_3, event4_objective_4, event4_objective_5, event4_objective_6, trigger_event4_garage_run_1, event5_objective_0, event5_objective_1, event5_objective_2, event5_objective_3, event6_objective_0, event6_objective_1, current, event7_objective_0, ORAN_OBJECTIVE_5_, objective_final; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScrString_AppendInt, Scr_HashScriptString; the script interface's 0x9222B0, 0x9222D0, 0x9222D4, 0x922928, 0x92216C, 0x9222BC, 0x9221C4, 0x922B20, 0x9222B4, 0x9222CC, 0x9222C4, 0x9222AC; a loop; an SEH frame
void BroLvl_oran_WaitTillLoop_4820E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004820E0 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921D04u);  // 004820E6 mov ecx, [0x00921D04]
    Push(c, 0xFFFFFFFFu);  // 004820EC push 0xFFFFFFFF
    Push(c, 0x340E7Cu);  // 004820EE push 0x340E7C
    Push(c, c.eax);  // 004820F3 push eax
    W32(c.fs_base, c.esp);  // 004820F4 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x95Cu);  // 004820FB mov eax, [ecx+0x95C]
    c.esp = c.esp - 0x44u;  // 00482101 sub esp, 0x44
    ua = c.eax;
    Push(c, c.ebx);  // 00482106 push ebx
    Push(c, c.esi);  // 00482107 push esi
    Push(c, c.edi);  // 00482108 push edi
    if (int32_t(ua) > 0) goto loc_0048224E;  // 00482109 jnle 0x0048224E
    c.eax = 0x9A07505Fu;  // 0048210F mov eax, 0x9A07505F
    Push(c, c.eax);  // 00482114 push eax
    Push(c, c.ecx);  // 00482115 push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 00482116 mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 00482119 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048211B mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0048211F mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00482126);  // 00482121 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00482126 add esp, 0x08
    Push(c, 0x83AECCu);  // 00482129 push 0x83AECC
    c.ecx = c.esp + 0x10u;  // 0048212E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00482137);  // 00482132 call 0x0011EB50
    Push(c, 0xE099D2A4u);  // 00482137 push 0xE099D2A4
    c.edx = c.esp + 0x10u;  // 0048213C lea edx, [esp+0x10]
    Push(c, c.edx);  // 00482140 push edx
    Push(c, 0x0u);  // 00482141 push 0x00
    W32(c.esp + 0x64u, 0x0u);  // 00482143 mov dword ptr [esp+0x64], 0x00
    CallAt(c, R32(0x9222B0u), 0x00482151);  // 0048214B call [0x009222B0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00482151 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00482154 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00482157 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, c.esi);  // 0048215B mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482164);  // 0048215F call 0x0011D640
    Push(c, 0x0u);  // 00482164 push 0x00
    CallAt(c, R32(0x9222D0u), 0x0048216C);  // 00482166 call [0x009222D0]
    Push(c, 0x1u);  // 0048216C push 0x01
    CallAt(c, R32(0x9222D4u), 0x00482174);  // 0048216E call [0x009222D4]
    c.eax = R32(0x921D04u);  // 00482174 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00482179 add esp, 0x08
    if (c.eax != 0) {  // 0048217E jz 0x00482185
        c.eax = c.eax + 0x4u;  // 00482180 add eax, 0x04
        goto loc_00482187;  // 00482183 jmp 0x00482187
    }
    c.eax = 0u;  // 00482185 xor eax, eax
loc_00482187:
    c.edi = R32(c.eax);  // 00482187 mov edi, [eax]
    Push(c, 0x10u);  // 00482189 push 0x10
    CallAt(c, R32(0x922928u), 0x00482191);  // 0048218B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00482191 add esp, 0x04
    if (c.eax != 0) {  // 00482196 jz 0x004821B1
        W32(c.eax, 0x7F4A1Cu);  // 00482198 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x47DFC0u);  // 0048219E mov dword ptr [eax+0x04], 0x47DFC0
        W32(c.eax + 0x8u, c.edi);  // 004821A5 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x0u);  // 004821A8 mov dword ptr [eax+0x0C], 0x00
        goto loc_004821B3;  // 004821AF jmp 0x004821B3
    }
    c.eax = 0u;  // 004821B1 xor eax, eax
loc_004821B3:
    Push(c, 0x0u);  // 004821B3 push 0x00
    Push(c, c.eax);  // 004821B5 push eax
    Push(c, c.edi);  // 004821B6 push edi
    Push(c, 0x0u);  // 004821B7 push 0x00
    Push(c, 0x0u);  // 004821B9 push 0x00
    Push(c, 0x0u);  // 004821BB push 0x00
    CallAt(c, R32(0x92216Cu), 0x004821C3);  // 004821BD call [0x0092216C]
    c.ecx = R32(0x921D04u);  // 004821C3 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004821C9 add esp, 0x18
    if (c.ecx != 0) {  // 004821CE jz 0x004821D5
        c.ecx = c.ecx + 0x4u;  // 004821D0 add ecx, 0x04
        goto loc_004821D7;  // 004821D3 jmp 0x004821D7
    }
    c.ecx = 0u;  // 004821D5 xor ecx, ecx
loc_004821D7:
    c.eax = 0x4BEBC305u;  // 004821D7 mov eax, 0x4BEBC305
    Push(c, c.eax);  // 004821DC push eax
    Push(c, c.ecx);  // 004821DD push ecx
    c.ecx = R32(c.ecx);  // 004821DE mov ecx, [ecx]
    c.eax = c.esp;  // 004821E0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004821E2 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004821E6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004821ED);  // 004821E8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004821ED add esp, 0x08
    Push(c, 0x83AE34u);  // 004821F0 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 004821F5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004821FE);  // 004821F9 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 004821FE lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00482202 push edx
    Push(c, 0x0u);  // 00482203 push 0x00
    W32(c.esp + 0x60u, 0x1u);  // 00482205 mov dword ptr [esp+0x60], 0x01
    CallAt(c, R32(0x9222BCu), 0x00482213);  // 0048220D call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00482213 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00482216 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, c.esi);  // 0048221A mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482223);  // 0048221E call 0x0011D640
    c.eax = R32(0x921D04u);  // 00482223 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0048222A jz 0x00482231
        c.eax = c.eax + 0x4u;  // 0048222C add eax, 0x04
        goto loc_00482233;  // 0048222F jmp 0x00482233
    }
    c.eax = 0u;  // 00482231 xor eax, eax
loc_00482233:
    c.eax = R32(c.eax);  // 00482233 mov eax, [eax]
    c.ecx = 0xE0FB87F5u;  // 00482235 mov ecx, 0xE0FB87F5
    Push(c, c.ecx);  // 0048223A push ecx
    Push(c, c.ecx);  // 0048223B push ecx
    c.ecx = c.esp;  // 0048223C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048223E mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 00482242 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x00482249);  // 00482244 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00482249 add esp, 0x08
    goto loc_00482289;  // 0048224C jmp 0x00482289
loc_0048224E:
    Push(c, 0x83AE34u);  // 0048224E push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 00482253 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0048225C);  // 00482257 call 0x0011EB50
    Push(c, 0xE099D2A4u);  // 0048225C push 0xE099D2A4
    c.ecx = c.esp + 0x10u;  // 00482261 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00482265 push ecx
    Push(c, 0x0u);  // 00482266 push 0x00
    W32(c.esp + 0x64u, 0x2u);  // 00482268 mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9222B0u), 0x00482276);  // 00482270 call [0x009222B0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00482276 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00482279 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0048227C lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, c.esi);  // 00482280 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482289);  // 00482284 call 0x0011D640
loc_00482289:
    c.edx = R32(0x921D04u);  // 00482289 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x95Cu);  // 0048228F mov eax, [edx+0x95C]
    ua = c.eax; ub = 0x1u;
    c.ecx = c.esp + 0x10u;  // 00482298 lea ecx, [esp+0x10]
    if (int32_t(ua) > int32_t(ub)) goto loc_0048256D;  // 0048229C jnle 0x0048256D
    Push(c, 0x7FA894u);  // 004822A2 push 0x7FA894
    CallAt(c, 0x0011EB50, 0x004822AC);  // 004822A7 call 0x0011EB50
    Push(c, 0x83AECCu);  // 004822AC push 0x83AECC
    c.ecx = c.esp + 0x10u;  // 004822B1 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, 0x3u);  // 004822B5 mov dword ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011EB50, 0x004822C2);  // 004822BD call 0x0011EB50
    Push(c, 0x0u);  // 004822C2 push 0x00
    Push(c, 0x0u);  // 004822C4 push 0x00
    Push(c, 0x0u);  // 004822C6 push 0x00
    c.eax = c.esp + 0x1Cu;  // 004822C8 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004822CC push 0xD786B4C
    Push(c, c.eax);  // 004822D1 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 004822D2 mov byte ptr [esp+0x6C], 0x04
    CallAt(c, R32(0x9221C4u), 0x004822DD);  // 004822D7 call [0x009221C4]
    Push(c, c.eax);  // 004822DD push eax
    c.ecx = c.esp + 0x50u;  // 004822DE lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 004822E2 push ecx
    CallAt(c, R32(0x922B20u), 0x004822E9);  // 004822E3 call [0x00922B20]
    c.edx = R32(c.eax);  // 004822E9 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 004822EB mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 004822EE mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 004822F2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 004822F5 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004822F9 push eax
    W32(c.esp + 0x44u, c.ecx);  // 004822FA mov [esp+0x44], ecx
    Push(c, 0xE099D2A5u);  // 004822FE push 0xE099D2A5
    c.ecx = c.esp + 0x30u;  // 00482303 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00482307 push ecx
    Push(c, 0x1u);  // 00482308 push 0x01
    W32(c.esp + 0x54u, c.edx);  // 0048230A mov [esp+0x54], edx
    CallAt(c, R32(0x9222B4u), 0x00482314);  // 0048230E call [0x009222B4]
    c.esp = c.esp + 0x2Cu;  // 00482314 add esp, 0x2C
    c.ecx = c.esp + 0xCu;  // 00482317 lea ecx, [esp+0x0C]
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0048231B mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011D640, 0x00482325);  // 00482320 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00482325 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482329 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482332);  // 0048232D call 0x0011D640
    Push(c, 0x1u);  // 00482332 push 0x01
    CallAt(c, R32(0x9222D0u), 0x0048233A);  // 00482334 call [0x009222D0]
    Push(c, 0x1u);  // 0048233A push 0x01
    CallAt(c, R32(0x9222D4u), 0x00482342);  // 0048233C call [0x009222D4]
    c.eax = R32(0x921D04u);  // 00482342 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00482347 add esp, 0x08
    if (c.eax != 0) {  // 0048234C jz 0x00482353
        c.ecx = c.eax + 0x4u;  // 0048234E lea ecx, [eax+0x04]
        goto loc_00482355;  // 00482351 jmp 0x00482355
    }
    c.ecx = 0u;  // 00482353 xor ecx, ecx
loc_00482355:
    c.edx = R32(c.ecx);  // 00482355 mov edx, [ecx]
    c.eax = 0x6941BA56u;  // 00482357 mov eax, 0x6941BA56
    Push(c, c.eax);  // 0048235C push eax
    Push(c, c.ecx);  // 0048235D push ecx
    c.eax = c.esp;  // 0048235E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00482360 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00482364 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0048236B);  // 00482366 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0048236B add esp, 0x08
    Push(c, 0x7FA880u);  // 0048236E push 0x7FA880
    c.ecx = c.esp + 0x14u;  // 00482373 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048237C);  // 00482377 call 0x0011EB50
    Push(c, 0x0u);  // 0048237C push 0x00
    Push(c, 0x0u);  // 0048237E push 0x00
    Push(c, 0x0u);  // 00482380 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00482382 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00482386 push 0xD786B4C
    Push(c, c.eax);  // 0048238B push eax
    W32(c.esp + 0x6Cu, 0x5u);  // 0048238C mov dword ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221C4u), 0x0048239A);  // 00482394 call [0x009221C4]
    Push(c, c.eax);  // 0048239A push eax
    c.ecx = c.esp + 0x50u;  // 0048239B lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0048239F push ecx
    CallAt(c, R32(0x922B20u), 0x004823A6);  // 004823A0 call [0x00922B20]
    c.edx = R32(c.eax);  // 004823A6 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 004823A8 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004823AC mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 004823AF mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 004823B3 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 004823B6 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004823BA push eax
    Push(c, 0x1u);  // 004823BB push 0x01
    W32(c.esp + 0x4Cu, c.edx);  // 004823BD mov [esp+0x4C], edx
    CallAt(c, R32(0x9222CCu), 0x004823C7);  // 004823C1 call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 004823C7 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 004823CA lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 004823CE mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004823D7);  // 004823D2 call 0x0011D640
    Push(c, 0x1u);  // 004823D7 push 0x01
    CallAt(c, R32(0x9222D4u), 0x004823DF);  // 004823D9 call [0x009222D4]
    c.eax = R32(0x921D04u);  // 004823DF mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004823E4 add esp, 0x04
    if (c.eax != 0) {  // 004823E9 jz 0x004823F0
        c.ecx = c.eax + 0x4u;  // 004823EB lea ecx, [eax+0x04]
        goto loc_004823F2;  // 004823EE jmp 0x004823F2
    }
    c.ecx = 0u;  // 004823F0 xor ecx, ecx
loc_004823F2:
    c.eax = 0xF9C21436u;  // 004823F2 mov eax, 0xF9C21436
    Push(c, c.eax);  // 004823F7 push eax
    Push(c, c.ecx);  // 004823F8 push ecx
    c.ecx = R32(c.ecx);  // 004823F9 mov ecx, [ecx]
    c.eax = c.esp;  // 004823FB mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004823FD mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00482401 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00482408);  // 00482403 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00482408 add esp, 0x08
    Push(c, 0x7FA86Cu);  // 0048240B push 0x7FA86C
    c.ecx = c.esp + 0x14u;  // 00482410 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482419);  // 00482414 call 0x0011EB50
    Push(c, 0x0u);  // 00482419 push 0x00
    Push(c, 0x0u);  // 0048241B push 0x00
    Push(c, 0x0u);  // 0048241D push 0x00
    c.edx = c.esp + 0x1Cu;  // 0048241F lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00482423 push 0xD786B4C
    Push(c, c.edx);  // 00482428 push edx
    W32(c.esp + 0x6Cu, 0x6u);  // 00482429 mov dword ptr [esp+0x6C], 0x06
    CallAt(c, R32(0x9221C4u), 0x00482437);  // 00482431 call [0x009221C4]
    Push(c, c.eax);  // 00482437 push eax
    c.eax = c.esp + 0x50u;  // 00482438 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0048243C push eax
    CallAt(c, R32(0x922B20u), 0x00482443);  // 0048243D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00482443 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00482445 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00482449 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x3Cu;  // 0048244C lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.edx);  // 00482450 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00482454 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00482457 push ecx
    Push(c, 0x1u);  // 00482458 push 0x01
    W32(c.esp + 0x4Cu, c.eax);  // 0048245A mov [esp+0x4C], eax
    CallAt(c, R32(0x9222CCu), 0x00482464);  // 0048245E call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 00482464 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00482467 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 0048246B mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482474);  // 0048246F call 0x0011D640
    Push(c, 0x1u);  // 00482474 push 0x01
    CallAt(c, R32(0x9222D4u), 0x0048247C);  // 00482476 call [0x009222D4]
    c.eax = R32(0x921D04u);  // 0048247C mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00482481 add esp, 0x04
    if (c.eax != 0) {  // 00482486 jz 0x0048248D
        c.ecx = c.eax + 0x4u;  // 00482488 lea ecx, [eax+0x04]
        goto loc_0048248F;  // 0048248B jmp 0x0048248F
    }
    c.ecx = 0u;  // 0048248D xor ecx, ecx
loc_0048248F:
    c.edx = R32(c.ecx);  // 0048248F mov edx, [ecx]
    c.eax = 0x39C21436u;  // 00482491 mov eax, 0x39C21436
    Push(c, c.eax);  // 00482496 push eax
    Push(c, c.ecx);  // 00482497 push ecx
    c.eax = c.esp;  // 00482498 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048249A mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0048249E mov [eax], edx
    CallAt(c, 0x0011E570, 0x004824A5);  // 004824A0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004824A5 add esp, 0x08
    Push(c, 0x7FA858u);  // 004824A8 push 0x7FA858
    c.ecx = c.esp + 0x14u;  // 004824AD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004824B6);  // 004824B1 call 0x0011EB50
    Push(c, 0x0u);  // 004824B6 push 0x00
    Push(c, 0x0u);  // 004824B8 push 0x00
    Push(c, 0x0u);  // 004824BA push 0x00
    c.eax = c.esp + 0x1Cu;  // 004824BC lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004824C0 push 0xD786B4C
    Push(c, c.eax);  // 004824C5 push eax
    W32(c.esp + 0x6Cu, 0x7u);  // 004824C6 mov dword ptr [esp+0x6C], 0x07
    CallAt(c, R32(0x9221C4u), 0x004824D4);  // 004824CE call [0x009221C4]
    Push(c, c.eax);  // 004824D4 push eax
    c.ecx = c.esp + 0x50u;  // 004824D5 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 004824D9 push ecx
    CallAt(c, R32(0x922B20u), 0x004824E0);  // 004824DA call [0x00922B20]
    c.edx = R32(c.eax);  // 004824E0 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 004824E2 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004824E6 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 004824E9 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 004824ED mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 004824F0 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004824F4 push eax
    Push(c, 0x1u);  // 004824F5 push 0x01
    W32(c.esp + 0x4Cu, c.edx);  // 004824F7 mov [esp+0x4C], edx
    CallAt(c, R32(0x9222CCu), 0x00482501);  // 004824FB call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 00482501 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00482504 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482508 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482511);  // 0048250C call 0x0011D640
    Push(c, 0x1u);  // 00482511 push 0x01
    CallAt(c, R32(0x9222D4u), 0x00482519);  // 00482513 call [0x009222D4]
    c.eax = R32(0x921D04u);  // 00482519 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 0048251E add esp, 0x04
    if (c.eax != 0) {  // 00482523 jz 0x0048252A
        c.ecx = c.eax + 0x4u;  // 00482525 lea ecx, [eax+0x04]
        goto loc_0048252C;  // 00482528 jmp 0x0048252C
    }
    c.ecx = 0u;  // 0048252A xor ecx, ecx
loc_0048252C:
    c.eax = 0xD32323Du;  // 0048252C mov eax, 0xD32323D
    Push(c, c.eax);  // 00482531 push eax
    Push(c, c.ecx);  // 00482532 push ecx
    c.ecx = R32(c.ecx);  // 00482533 mov ecx, [ecx]
    c.eax = c.esp;  // 00482535 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00482537 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0048253B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00482542);  // 0048253D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00482542 add esp, 0x08
    Push(c, 0x83AE34u);  // 00482545 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 0048254A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482553);  // 0048254E call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00482553 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00482557 push edx
    Push(c, 0x1u);  // 00482558 push 0x01
    W32(c.esp + 0x60u, 0x8u);  // 0048255A mov dword ptr [esp+0x60], 0x08
    CallAt(c, R32(0x9222BCu), 0x00482568);  // 00482562 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00482568 add esp, 0x08
    goto loc_00482594;  // 0048256B jmp 0x00482594
loc_0048256D:
    Push(c, 0x83AE34u);  // 0048256D push 0x83AE34
    CallAt(c, 0x0011EB50, 0x00482577);  // 00482572 call 0x0011EB50
    Push(c, 0xE099D2A5u);  // 00482577 push 0xE099D2A5
    c.eax = c.esp + 0x14u;  // 0048257C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00482580 push eax
    Push(c, 0x1u);  // 00482581 push 0x01
    W32(c.esp + 0x64u, 0x9u);  // 00482583 mov dword ptr [esp+0x64], 0x09
    CallAt(c, R32(0x9222B0u), 0x00482591);  // 0048258B call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00482591 add esp, 0x0C
loc_00482594:
    c.ecx = c.esp + 0x10u;  // 00482594 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482598 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004825A1);  // 0048259C call 0x0011D640
    c.ecx = R32(0x921D04u);  // 004825A1 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x95Cu);  // 004825A7 mov eax, [ecx+0x95C]
    if (int32_t(c.eax) > int32_t(0x3u)) goto loc_00482A46;  // 004825B0 jnle 0x00482A46
    if (int32_t(c.eax) > int32_t(0x2u)) goto loc_0048285A;  // 004825B9 jnle 0x0048285A
    Push(c, 0x7FA844u);  // 004825BF push 0x7FA844
    c.ecx = c.esp + 0x10u;  // 004825C4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004825CD);  // 004825C8 call 0x0011EB50
    c.ebx = 0xAu;  // 004825CD mov ebx, 0x0A
    Push(c, 0x83AECCu);  // 004825D2 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 004825D7 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebx);  // 004825DB mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x004825E4);  // 004825DF call 0x0011EB50
    Push(c, 0x0u);  // 004825E4 push 0x00
    Push(c, 0x0u);  // 004825E6 push 0x00
    Push(c, 0x0u);  // 004825E8 push 0x00
    c.edx = c.esp + 0x18u;  // 004825EA lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004825EE push 0xD786B4C
    Push(c, c.edx);  // 004825F3 push edx
    W8(c.esp + 0x6Cu, uint8_t(0xBu));  // 004825F4 mov byte ptr [esp+0x6C], 0x0B
    CallAt(c, R32(0x9221C4u), 0x004825FF);  // 004825F9 call [0x009221C4]
    Push(c, c.eax);  // 004825FF push eax
    c.eax = c.esp + 0x50u;  // 00482600 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00482604 push eax
    CallAt(c, R32(0x922B20u), 0x0048260B);  // 00482605 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0048260B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0048260D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00482610 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 00482613 mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x3Cu;  // 00482617 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0048261B push ecx
    W32(c.esp + 0x44u, c.edx);  // 0048261C mov [esp+0x44], edx
    Push(c, 0x674A9052u);  // 00482620 push 0x674A9052
    c.edx = c.esp + 0x34u;  // 00482625 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00482629 push edx
    Push(c, 0x2u);  // 0048262A push 0x02
    W32(c.esp + 0x54u, c.eax);  // 0048262C mov [esp+0x54], eax
    CallAt(c, R32(0x9222B4u), 0x00482636);  // 00482630 call [0x009222B4]
    c.esp = c.esp + 0x2Cu;  // 00482636 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 00482639 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 0048263D mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00482646);  // 00482641 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00482646 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, c.esi);  // 0048264A mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482653);  // 0048264E call 0x0011D640
    Push(c, 0x2u);  // 00482653 push 0x02
    CallAt(c, R32(0x9222D0u), 0x0048265B);  // 00482655 call [0x009222D0]
    Push(c, 0x1u);  // 0048265B push 0x01
    CallAt(c, R32(0x9222D4u), 0x00482663);  // 0048265D call [0x009222D4]
    c.eax = R32(0x921D04u);  // 00482663 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00482668 add esp, 0x08
    if (c.eax != 0) {  // 0048266D jz 0x00482674
        c.ecx = c.eax + 0x4u;  // 0048266F lea ecx, [eax+0x04]
        goto loc_00482676;  // 00482672 jmp 0x00482676
    }
    c.ecx = 0u;  // 00482674 xor ecx, ecx
loc_00482676:
    c.eax = 0xF2D8ACE7u;  // 00482676 mov eax, 0xF2D8ACE7
    Push(c, c.eax);  // 0048267B push eax
    Push(c, c.ecx);  // 0048267C push ecx
    c.ecx = R32(c.ecx);  // 0048267D mov ecx, [ecx]
    c.eax = c.esp;  // 0048267F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00482681 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00482685 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0048268C);  // 00482687 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0048268C add esp, 0x08
    Push(c, 0x7FA830u);  // 0048268F push 0x7FA830
    c.ecx = c.esp + 0x14u;  // 00482694 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048269D);  // 00482698 call 0x0011EB50
    Push(c, 0x0u);  // 0048269D push 0x00
    Push(c, 0x0u);  // 0048269F push 0x00
    Push(c, 0x0u);  // 004826A1 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004826A3 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004826A7 push 0xD786B4C
    Push(c, c.edx);  // 004826AC push edx
    W32(c.esp + 0x6Cu, 0xCu);  // 004826AD mov dword ptr [esp+0x6C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x004826BB);  // 004826B5 call [0x009221C4]
    Push(c, c.eax);  // 004826BB push eax
    c.eax = c.esp + 0x50u;  // 004826BC lea eax, [esp+0x50]
    Push(c, c.eax);  // 004826C0 push eax
    CallAt(c, R32(0x922B20u), 0x004826C7);  // 004826C1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004826C7 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 004826C9 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004826CD mov edx, [eax+0x04]
    c.ecx = c.esp + 0x3Cu;  // 004826D0 lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.edx);  // 004826D4 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 004826D8 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004826DB push ecx
    Push(c, 0x2u);  // 004826DC push 0x02
    W32(c.esp + 0x4Cu, c.eax);  // 004826DE mov [esp+0x4C], eax
    CallAt(c, R32(0x9222CCu), 0x004826E8);  // 004826E2 call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 004826E8 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 004826EB lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 004826EF mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004826F8);  // 004826F3 call 0x0011D640
    Push(c, 0x1u);  // 004826F8 push 0x01
    CallAt(c, R32(0x9222D4u), 0x00482700);  // 004826FA call [0x009222D4]
    c.eax = R32(0x921D04u);  // 00482700 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00482705 add esp, 0x04
    if (c.eax != 0) {  // 0048270A jz 0x00482711
        c.ecx = c.eax + 0x4u;  // 0048270C lea ecx, [eax+0x04]
        goto loc_00482713;  // 0048270F jmp 0x00482713
    }
    c.ecx = 0u;  // 00482711 xor ecx, ecx
loc_00482713:
    c.edx = R32(c.ecx);  // 00482713 mov edx, [ecx]
    c.eax = 0xDE974870u;  // 00482715 mov eax, 0xDE974870
    Push(c, c.eax);  // 0048271A push eax
    Push(c, c.ecx);  // 0048271B push ecx
    c.eax = c.esp;  // 0048271C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048271E mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00482722 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00482729);  // 00482724 call 0x0011E570
    Push(c, 0x0u);  // 00482729 push 0x00
    Push(c, 0x674A9053u);  // 0048272B push 0x674A9053
    Push(c, 0x2u);  // 00482730 push 0x02
    CallAt(c, R32(0x9222C4u), 0x00482738);  // 00482732 call [0x009222C4]
    c.esp = c.esp + 0x14u;  // 00482738 add esp, 0x14
    Push(c, 0x7FA81Cu);  // 0048273B push 0x7FA81C
    c.ecx = c.esp + 0x14u;  // 00482740 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482749);  // 00482744 call 0x0011EB50
    Push(c, 0x0u);  // 00482749 push 0x00
    Push(c, 0x0u);  // 0048274B push 0x00
    Push(c, 0x0u);  // 0048274D push 0x00
    c.eax = c.esp + 0x1Cu;  // 0048274F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00482753 push 0xD786B4C
    Push(c, c.eax);  // 00482758 push eax
    W32(c.esp + 0x6Cu, 0xDu);  // 00482759 mov dword ptr [esp+0x6C], 0x0D
    CallAt(c, R32(0x9221C4u), 0x00482767);  // 00482761 call [0x009221C4]
    Push(c, c.eax);  // 00482767 push eax
    c.ecx = c.esp + 0x50u;  // 00482768 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0048276C push ecx
    CallAt(c, R32(0x922B20u), 0x00482773);  // 0048276D call [0x00922B20]
    c.edx = R32(c.eax);  // 00482773 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 00482775 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00482779 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0048277C mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00482780 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 00482783 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00482787 push eax
    Push(c, 0x2u);  // 00482788 push 0x02
    W32(c.esp + 0x4Cu, c.edx);  // 0048278A mov [esp+0x4C], edx
    CallAt(c, R32(0x9222CCu), 0x00482794);  // 0048278E call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 00482794 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00482797 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 0048279B mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004827A4);  // 0048279F call 0x0011D640
    Push(c, 0x1u);  // 004827A4 push 0x01
    CallAt(c, R32(0x9222D4u), 0x004827AC);  // 004827A6 call [0x009222D4]
    c.eax = R32(0x921D04u);  // 004827AC mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004827B1 add esp, 0x04
    if (c.eax != 0) {  // 004827B6 jz 0x004827BD
        c.ecx = c.eax + 0x4u;  // 004827B8 lea ecx, [eax+0x04]
        goto loc_004827BF;  // 004827BB jmp 0x004827BF
    }
    c.ecx = 0u;  // 004827BD xor ecx, ecx
loc_004827BF:
    c.eax = 0x1E974870u;  // 004827BF mov eax, 0x1E974870
    Push(c, c.eax);  // 004827C4 push eax
    Push(c, c.ecx);  // 004827C5 push ecx
    c.ecx = R32(c.ecx);  // 004827C6 mov ecx, [ecx]
    c.eax = c.esp;  // 004827C8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004827CA mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004827CE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004827D5);  // 004827D0 call 0x0011E570
    Push(c, 0x0u);  // 004827D5 push 0x00
    Push(c, 0x674A9050u);  // 004827D7 push 0x674A9050
    Push(c, 0x2u);  // 004827DC push 0x02
    CallAt(c, R32(0x9222C4u), 0x004827E4);  // 004827DE call [0x009222C4]
    c.esp = c.esp + 0x14u;  // 004827E4 add esp, 0x14
    Push(c, 0x7FA808u);  // 004827E7 push 0x7FA808
    c.ecx = c.esp + 0x14u;  // 004827EC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004827F5);  // 004827F0 call 0x0011EB50
    Push(c, 0x0u);  // 004827F5 push 0x00
    Push(c, 0x0u);  // 004827F7 push 0x00
    Push(c, 0x0u);  // 004827F9 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004827FB lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004827FF push 0xD786B4C
    Push(c, c.edx);  // 00482804 push edx
    W32(c.esp + 0x6Cu, 0xEu);  // 00482805 mov dword ptr [esp+0x6C], 0x0E
    CallAt(c, R32(0x9221C4u), 0x00482813);  // 0048280D call [0x009221C4]
    Push(c, c.eax);  // 00482813 push eax
    c.eax = c.esp + 0x50u;  // 00482814 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00482818 push eax
    CallAt(c, R32(0x922B20u), 0x0048281F);  // 00482819 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0048281F mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00482821 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00482825 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x3Cu;  // 00482828 lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.edx);  // 0048282C mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00482830 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00482833 push ecx
    Push(c, 0x2u);  // 00482834 push 0x02
    W32(c.esp + 0x4Cu, c.eax);  // 00482836 mov [esp+0x4C], eax
    CallAt(c, R32(0x9222CCu), 0x00482840);  // 0048283A call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 00482840 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00482843 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482847 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482850);  // 0048284B call 0x0011D640
    Push(c, 0x1u);  // 00482850 push 0x01
    CallAt(c, R32(0x9222D4u), 0x00482858);  // 00482852 call [0x009222D4]
    goto loc_0048289A;  // 00482858 jmp 0x0048289A
loc_0048285A:
    Push(c, 0x83AECCu);  // 0048285A push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 0048285F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482868);  // 00482863 call 0x0011EB50
    Push(c, 0x674A9050u);  // 00482868 push 0x674A9050
    c.edx = c.esp + 0x14u;  // 0048286D lea edx, [esp+0x14]
    Push(c, c.edx);  // 00482871 push edx
    Push(c, 0x2u);  // 00482872 push 0x02
    W32(c.esp + 0x64u, 0xFu);  // 00482874 mov dword ptr [esp+0x64], 0x0F
    CallAt(c, R32(0x9222B0u), 0x00482882);  // 0048287C call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00482882 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00482885 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482889 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482892);  // 0048288D call 0x0011D640
    Push(c, 0x2u);  // 00482892 push 0x02
    CallAt(c, R32(0x9222D0u), 0x0048289A);  // 00482894 call [0x009222D0]
loc_0048289A:
    c.ecx = R32(0x921D04u);  // 0048289A mov ecx, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004828A0 add esp, 0x04
    if (c.ecx != 0) {  // 004828A5 jz 0x004828AC
        c.ecx = c.ecx + 0x4u;  // 004828A7 add ecx, 0x04
        goto loc_004828AE;  // 004828AA jmp 0x004828AE
    }
    c.ecx = 0u;  // 004828AC xor ecx, ecx
loc_004828AE:
    Push(c, 0x7FA7F4u);  // 004828AE push 0x7FA7F4
    Push(c, c.ecx);  // 004828B3 push ecx
    c.ecx = R32(c.ecx);  // 004828B4 mov ecx, [ecx]
    c.eax = c.esp;  // 004828B6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004828B8 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004828BC mov [eax], ecx
    CallAt(c, 0x0011E750, 0x004828C3);  // 004828BE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004828C3 add esp, 0x08
    Push(c, 0x7FA7E0u);  // 004828C6 push 0x7FA7E0
    c.ecx = c.esp + 0x14u;  // 004828CB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004828D4);  // 004828CF call 0x0011EB50
    Push(c, 0x0u);  // 004828D4 push 0x00
    Push(c, 0x0u);  // 004828D6 push 0x00
    Push(c, 0x0u);  // 004828D8 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004828DA lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004828DE push 0xD786B4C
    Push(c, c.edx);  // 004828E3 push edx
    W32(c.esp + 0x6Cu, 0x10u);  // 004828E4 mov dword ptr [esp+0x6C], 0x10
    CallAt(c, R32(0x9221C4u), 0x004828F2);  // 004828EC call [0x009221C4]
    Push(c, c.eax);  // 004828F2 push eax
    c.eax = c.esp + 0x50u;  // 004828F3 lea eax, [esp+0x50]
    Push(c, c.eax);  // 004828F7 push eax
    CallAt(c, R32(0x922B20u), 0x004828FE);  // 004828F8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004828FE mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00482900 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00482904 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x3Cu;  // 00482907 lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.edx);  // 0048290B mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0048290F mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00482912 push ecx
    Push(c, 0x2u);  // 00482913 push 0x02
    W32(c.esp + 0x4Cu, c.eax);  // 00482915 mov [esp+0x4C], eax
    CallAt(c, R32(0x9222CCu), 0x0048291F);  // 00482919 call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 0048291F add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00482922 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482926 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0048292F);  // 0048292A call 0x0011D640
    Push(c, 0x1u);  // 0048292F push 0x01
    CallAt(c, R32(0x9222D4u), 0x00482937);  // 00482931 call [0x009222D4]
    c.eax = R32(0x921D04u);  // 00482937 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 0048293C add esp, 0x04
    if (c.eax != 0) {  // 00482941 jz 0x00482948
        c.ecx = c.eax + 0x4u;  // 00482943 lea ecx, [eax+0x04]
        goto loc_0048294A;  // 00482946 jmp 0x0048294A
    }
    c.ecx = 0u;  // 00482948 xor ecx, ecx
loc_0048294A:
    c.edx = R32(c.ecx);  // 0048294A mov edx, [ecx]
    c.eax = 0x5E974870u;  // 0048294C mov eax, 0x5E974870
    Push(c, c.eax);  // 00482951 push eax
    Push(c, c.ecx);  // 00482952 push ecx
    c.eax = c.esp;  // 00482953 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00482955 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00482959 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00482960);  // 0048295B call 0x0011E570
    Push(c, 0x0u);  // 00482960 push 0x00
    Push(c, 0x674A9051u);  // 00482962 push 0x674A9051
    Push(c, 0x2u);  // 00482967 push 0x02
    CallAt(c, R32(0x9222C4u), 0x0048296F);  // 00482969 call [0x009222C4]
    c.esp = c.esp + 0x14u;  // 0048296F add esp, 0x14
    Push(c, 0x7FA7CCu);  // 00482972 push 0x7FA7CC
    c.ecx = c.esp + 0x14u;  // 00482977 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482980);  // 0048297B call 0x0011EB50
    Push(c, 0x0u);  // 00482980 push 0x00
    Push(c, 0x0u);  // 00482982 push 0x00
    Push(c, 0x0u);  // 00482984 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00482986 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0048298A push 0xD786B4C
    Push(c, c.eax);  // 0048298F push eax
    W32(c.esp + 0x6Cu, 0x11u);  // 00482990 mov dword ptr [esp+0x6C], 0x11
    CallAt(c, R32(0x9221C4u), 0x0048299E);  // 00482998 call [0x009221C4]
    Push(c, c.eax);  // 0048299E push eax
    c.ecx = c.esp + 0x50u;  // 0048299F lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 004829A3 push ecx
    CallAt(c, R32(0x922B20u), 0x004829AA);  // 004829A4 call [0x00922B20]
    c.edx = R32(c.eax);  // 004829AA mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 004829AC mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 004829B0 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 004829B3 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 004829B7 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 004829BA lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004829BE push eax
    Push(c, 0x2u);  // 004829BF push 0x02
    W32(c.esp + 0x4Cu, c.edx);  // 004829C1 mov [esp+0x4C], edx
    CallAt(c, R32(0x9222CCu), 0x004829CB);  // 004829C5 call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 004829CB add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 004829CE lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 004829D2 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004829DB);  // 004829D6 call 0x0011D640
    Push(c, 0x1u);  // 004829DB push 0x01
    CallAt(c, R32(0x9222D4u), 0x004829E3);  // 004829DD call [0x009222D4]
    c.eax = R32(0x921D04u);  // 004829E3 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004829E8 add esp, 0x04
    if (c.eax != 0) {  // 004829ED jz 0x004829F4
        c.ecx = c.eax + 0x4u;  // 004829EF lea ecx, [eax+0x04]
        goto loc_004829F6;  // 004829F2 jmp 0x004829F6
    }
    c.ecx = 0u;  // 004829F4 xor ecx, ecx
loc_004829F6:
    c.eax = 0xCE5FCFEFu;  // 004829F6 mov eax, 0xCE5FCFEF
    Push(c, c.eax);  // 004829FB push eax
    Push(c, c.ecx);  // 004829FC push ecx
    c.ecx = R32(c.ecx);  // 004829FD mov ecx, [ecx]
    c.eax = c.esp;  // 004829FF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00482A01 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00482A05 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00482A0C);  // 00482A07 call 0x0011E570
    Push(c, 0x0u);  // 00482A0C push 0x00
    Push(c, 0x674A9056u);  // 00482A0E push 0x674A9056
    Push(c, 0x2u);  // 00482A13 push 0x02
    CallAt(c, R32(0x9222C4u), 0x00482A1B);  // 00482A15 call [0x009222C4]
    c.esp = c.esp + 0x14u;  // 00482A1B add esp, 0x14
    Push(c, 0x83AE34u);  // 00482A1E push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00482A23 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482A2C);  // 00482A27 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00482A2C lea edx, [esp+0x10]
    Push(c, c.edx);  // 00482A30 push edx
    Push(c, 0x2u);  // 00482A31 push 0x02
    W32(c.esp + 0x60u, 0x12u);  // 00482A33 mov dword ptr [esp+0x60], 0x12
    CallAt(c, R32(0x9222BCu), 0x00482A41);  // 00482A3B call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00482A41 add esp, 0x08
    goto loc_00482A71;  // 00482A44 jmp 0x00482A71
loc_00482A46:
    Push(c, 0x83AE34u);  // 00482A46 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00482A4B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482A54);  // 00482A4F call 0x0011EB50
    Push(c, 0x674A9056u);  // 00482A54 push 0x674A9056
    c.eax = c.esp + 0x14u;  // 00482A59 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00482A5D push eax
    Push(c, 0x2u);  // 00482A5E push 0x02
    W32(c.esp + 0x64u, 0x13u);  // 00482A60 mov dword ptr [esp+0x64], 0x13
    CallAt(c, R32(0x9222B0u), 0x00482A6E);  // 00482A68 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00482A6E add esp, 0x0C
loc_00482A71:
    c.ecx = c.esp + 0x10u;  // 00482A71 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482A75 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482A7E);  // 00482A79 call 0x0011D640
    c.ecx = R32(0x921D04u);  // 00482A7E mov ecx, [0x00921D04]
    if (int32_t(R32(c.ecx + 0x95Cu)) > int32_t(0x4u)) goto loc_00482E3C;  // 00482A8B jnle 0x00482E3C
    Push(c, 0x7FA7B8u);  // 00482A91 push 0x7FA7B8
    c.ecx = c.esp + 0x10u;  // 00482A96 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00482A9F);  // 00482A9A call 0x0011EB50
    c.ebx = 0x14u;  // 00482A9F mov ebx, 0x14
    Push(c, 0x83AECCu);  // 00482AA4 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00482AA9 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebx);  // 00482AAD mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x00482AB6);  // 00482AB1 call 0x0011EB50
    Push(c, 0x0u);  // 00482AB6 push 0x00
    Push(c, 0x0u);  // 00482AB8 push 0x00
    Push(c, 0x0u);  // 00482ABA push 0x00
    c.edx = c.esp + 0x18u;  // 00482ABC lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00482AC0 push 0xD786B4C
    Push(c, c.edx);  // 00482AC5 push edx
    W8(c.esp + 0x6Cu, uint8_t(0x15u));  // 00482AC6 mov byte ptr [esp+0x6C], 0x15
    CallAt(c, R32(0x9221C4u), 0x00482AD1);  // 00482ACB call [0x009221C4]
    Push(c, c.eax);  // 00482AD1 push eax
    c.eax = c.esp + 0x50u;  // 00482AD2 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00482AD6 push eax
    CallAt(c, R32(0x922B20u), 0x00482ADD);  // 00482AD7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00482ADD mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00482ADF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00482AE2 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 00482AE5 mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x3Cu;  // 00482AE9 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00482AED push ecx
    W32(c.esp + 0x44u, c.edx);  // 00482AEE mov [esp+0x44], edx
    Push(c, 0xE099D2A7u);  // 00482AF2 push 0xE099D2A7
    c.edx = c.esp + 0x34u;  // 00482AF7 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00482AFB push edx
    Push(c, 0x3u);  // 00482AFC push 0x03
    W32(c.esp + 0x54u, c.eax);  // 00482AFE mov [esp+0x54], eax
    CallAt(c, R32(0x9222B4u), 0x00482B08);  // 00482B02 call [0x009222B4]
    c.esp = c.esp + 0x2Cu;  // 00482B08 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 00482B0B lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00482B0F mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00482B18);  // 00482B13 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00482B18 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, c.esi);  // 00482B1C mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482B25);  // 00482B20 call 0x0011D640
    Push(c, 0x3u);  // 00482B25 push 0x03
    CallAt(c, R32(0x9222D0u), 0x00482B2D);  // 00482B27 call [0x009222D0]
    Push(c, 0x1u);  // 00482B2D push 0x01
    CallAt(c, R32(0x9222D4u), 0x00482B35);  // 00482B2F call [0x009222D4]
    c.eax = R32(0x921D04u);  // 00482B35 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x95Cu);  // 00482B3A mov ecx, [eax+0x95C]
    c.esp = c.esp + 0x8u;  // 00482B40 add esp, 0x08
    if (int32_t(c.ecx) > int32_t(0x3u)) goto loc_00482C3C;  // 00482B46 jnle 0x00482C3C
    Push(c, 0x7FA79Cu);  // 00482B4C push 0x7FA79C
    c.ecx = c.esp + 0x14u;  // 00482B51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482B5A);  // 00482B55 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 00482B5A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00482B5F push eax
    Push(c, c.ecx);  // 00482B60 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00482B61 mov [esp+0x1C], esp
    c.edi = c.esp;  // 00482B65 mov edi, esp
    Push(c, 0x0u);  // 00482B67 push 0x00
    Push(c, 0x0u);  // 00482B69 push 0x00
    Push(c, 0x0u);  // 00482B6B push 0x00
    c.ecx = c.esp + 0x24u;  // 00482B6D lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00482B71 push 0xD786B4C
    Push(c, c.ecx);  // 00482B76 push ecx
    W32(c.esp + 0x74u, 0x16u);  // 00482B77 mov dword ptr [esp+0x74], 0x16
    CallAt(c, R32(0x9221C4u), 0x00482B85);  // 00482B7F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00482B85 add esp, 0x14
    W32(c.edi, c.eax);  // 00482B88 mov [edi], eax
    CallAt(c, 0x0011E570, 0x00482B8F);  // 00482B8A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00482B8F add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00482B92 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482B96 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482B9F);  // 00482B9A call 0x0011D640
    Push(c, 0x7FA788u);  // 00482B9F push 0x7FA788
    c.ecx = c.esp + 0x14u;  // 00482BA4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482BAD);  // 00482BA8 call 0x0011EB50
    Push(c, 0x0u);  // 00482BAD push 0x00
    Push(c, 0x0u);  // 00482BAF push 0x00
    Push(c, 0x0u);  // 00482BB1 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00482BB3 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00482BB7 push 0xD786B4C
    Push(c, c.edx);  // 00482BBC push edx
    W32(c.esp + 0x6Cu, 0x17u);  // 00482BBD mov dword ptr [esp+0x6C], 0x17
    CallAt(c, R32(0x9221C4u), 0x00482BCB);  // 00482BC5 call [0x009221C4]
    Push(c, c.eax);  // 00482BCB push eax
    c.eax = c.esp + 0x50u;  // 00482BCC lea eax, [esp+0x50]
    Push(c, c.eax);  // 00482BD0 push eax
    CallAt(c, R32(0x922B20u), 0x00482BD7);  // 00482BD1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00482BD7 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00482BD9 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00482BDD mov edx, [eax+0x04]
    c.ecx = c.esp + 0x3Cu;  // 00482BE0 lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.edx);  // 00482BE4 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00482BE8 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00482BEB push ecx
    Push(c, 0x3u);  // 00482BEC push 0x03
    W32(c.esp + 0x4Cu, c.eax);  // 00482BEE mov [esp+0x4C], eax
    CallAt(c, R32(0x9222CCu), 0x00482BF8);  // 00482BF2 call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 00482BF8 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00482BFB lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482BFF mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482C08);  // 00482C03 call 0x0011D640
    Push(c, 0x1u);  // 00482C08 push 0x01
    CallAt(c, R32(0x9222D4u), 0x00482C10);  // 00482C0A call [0x009222D4]
    c.eax = R32(0x921D04u);  // 00482C10 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00482C15 add esp, 0x04
    if (c.eax != 0) {  // 00482C1A jz 0x00482C21
        c.eax = c.eax + 0x4u;  // 00482C1C add eax, 0x04
        goto loc_00482C23;  // 00482C1F jmp 0x00482C23
    }
    c.eax = 0u;  // 00482C21 xor eax, eax
loc_00482C23:
    c.edx = R32(c.eax);  // 00482C23 mov edx, [eax]
    c.ecx = 0x80DD7E8u;  // 00482C25 mov ecx, 0x80DD7E8
    Push(c, c.ecx);  // 00482C2A push ecx
    Push(c, c.ecx);  // 00482C2B push ecx
    c.ecx = c.esp;  // 00482C2C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00482C2E mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 00482C32 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00482C39);  // 00482C34 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00482C39 add esp, 0x08
loc_00482C3C:
    Push(c, 0x7FA774u);  // 00482C3C push 0x7FA774
    c.ecx = c.esp + 0x14u;  // 00482C41 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482C4A);  // 00482C45 call 0x0011EB50
    Push(c, 0x0u);  // 00482C4A push 0x00
    Push(c, 0x0u);  // 00482C4C push 0x00
    Push(c, 0x0u);  // 00482C4E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00482C50 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00482C54 push 0xD786B4C
    Push(c, c.eax);  // 00482C59 push eax
    W32(c.esp + 0x6Cu, 0x18u);  // 00482C5A mov dword ptr [esp+0x6C], 0x18
    CallAt(c, R32(0x9221C4u), 0x00482C68);  // 00482C62 call [0x009221C4]
    Push(c, c.eax);  // 00482C68 push eax
    c.ecx = c.esp + 0x50u;  // 00482C69 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00482C6D push ecx
    CallAt(c, R32(0x922B20u), 0x00482C74);  // 00482C6E call [0x00922B20]
    c.edx = R32(c.eax);  // 00482C74 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 00482C76 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00482C7A mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00482C7D mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00482C81 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 00482C84 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00482C88 push eax
    Push(c, 0x3u);  // 00482C89 push 0x03
    W32(c.esp + 0x4Cu, c.edx);  // 00482C8B mov [esp+0x4C], edx
    CallAt(c, R32(0x9222CCu), 0x00482C95);  // 00482C8F call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 00482C95 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00482C98 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482C9C mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482CA5);  // 00482CA0 call 0x0011D640
    Push(c, 0x1u);  // 00482CA5 push 0x01
    CallAt(c, R32(0x9222D4u), 0x00482CAD);  // 00482CA7 call [0x009222D4]
    c.ecx = R32(0x921D04u);  // 00482CAD mov ecx, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00482CB3 add esp, 0x04
    if (c.ecx != 0) {  // 00482CB8 jz 0x00482CBF
        c.ecx = c.ecx + 0x4u;  // 00482CBA add ecx, 0x04
        goto loc_00482CC1;  // 00482CBD jmp 0x00482CC1
    }
    c.ecx = 0u;  // 00482CBF xor ecx, ecx
loc_00482CC1:
    c.eax = 0xCE41EFA8u;  // 00482CC1 mov eax, 0xCE41EFA8
    Push(c, c.eax);  // 00482CC6 push eax
    Push(c, c.ecx);  // 00482CC7 push ecx
    c.ecx = R32(c.ecx);  // 00482CC8 mov ecx, [ecx]
    c.eax = c.esp;  // 00482CCA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00482CCC mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00482CD0 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00482CD7);  // 00482CD2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00482CD7 add esp, 0x08
    Push(c, 0x7FA760u);  // 00482CDA push 0x7FA760
    c.ecx = c.esp + 0x14u;  // 00482CDF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482CE8);  // 00482CE3 call 0x0011EB50
    Push(c, 0x0u);  // 00482CE8 push 0x00
    Push(c, 0x0u);  // 00482CEA push 0x00
    Push(c, 0x0u);  // 00482CEC push 0x00
    c.edx = c.esp + 0x1Cu;  // 00482CEE lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00482CF2 push 0xD786B4C
    Push(c, c.edx);  // 00482CF7 push edx
    W32(c.esp + 0x6Cu, 0x19u);  // 00482CF8 mov dword ptr [esp+0x6C], 0x19
    CallAt(c, R32(0x9221C4u), 0x00482D06);  // 00482D00 call [0x009221C4]
    Push(c, c.eax);  // 00482D06 push eax
    c.eax = c.esp + 0x50u;  // 00482D07 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00482D0B push eax
    CallAt(c, R32(0x922B20u), 0x00482D12);  // 00482D0C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00482D12 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00482D14 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00482D18 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x3Cu;  // 00482D1B lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.edx);  // 00482D1F mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00482D23 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00482D26 push ecx
    Push(c, 0x3u);  // 00482D27 push 0x03
    W32(c.esp + 0x4Cu, c.eax);  // 00482D29 mov [esp+0x4C], eax
    CallAt(c, R32(0x9222CCu), 0x00482D33);  // 00482D2D call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 00482D33 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00482D36 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482D3A mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482D43);  // 00482D3E call 0x0011D640
    Push(c, 0x1u);  // 00482D43 push 0x01
    CallAt(c, R32(0x9222D4u), 0x00482D4B);  // 00482D45 call [0x009222D4]
    c.eax = R32(0x921D04u);  // 00482D4B mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00482D50 add esp, 0x04
    if (c.eax != 0) {  // 00482D55 jz 0x00482D5C
        c.ecx = c.eax + 0x4u;  // 00482D57 lea ecx, [eax+0x04]
        goto loc_00482D5E;  // 00482D5A jmp 0x00482D5E
    }
    c.ecx = 0u;  // 00482D5C xor ecx, ecx
loc_00482D5E:
    c.edx = R32(c.ecx);  // 00482D5E mov edx, [ecx]
    c.eax = 0x57B7B03Fu;  // 00482D60 mov eax, 0x57B7B03F
    Push(c, c.eax);  // 00482D65 push eax
    Push(c, c.ecx);  // 00482D66 push ecx
    c.eax = c.esp;  // 00482D67 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00482D69 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00482D6D mov [eax], edx
    CallAt(c, 0x0011E570, 0x00482D74);  // 00482D6F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00482D74 add esp, 0x08
    Push(c, 0x7FA74Cu);  // 00482D77 push 0x7FA74C
    c.ecx = c.esp + 0x14u;  // 00482D7C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482D85);  // 00482D80 call 0x0011EB50
    Push(c, 0x0u);  // 00482D85 push 0x00
    Push(c, 0x0u);  // 00482D87 push 0x00
    Push(c, 0x0u);  // 00482D89 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00482D8B lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00482D8F push 0xD786B4C
    Push(c, c.eax);  // 00482D94 push eax
    W32(c.esp + 0x6Cu, 0x1Au);  // 00482D95 mov dword ptr [esp+0x6C], 0x1A
    CallAt(c, R32(0x9221C4u), 0x00482DA3);  // 00482D9D call [0x009221C4]
    Push(c, c.eax);  // 00482DA3 push eax
    c.ecx = c.esp + 0x50u;  // 00482DA4 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00482DA8 push ecx
    CallAt(c, R32(0x922B20u), 0x00482DAF);  // 00482DA9 call [0x00922B20]
    c.edx = R32(c.eax);  // 00482DAF mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 00482DB1 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00482DB5 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00482DB8 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00482DBC mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 00482DBF lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00482DC3 push eax
    Push(c, 0x3u);  // 00482DC4 push 0x03
    W32(c.esp + 0x4Cu, c.edx);  // 00482DC6 mov [esp+0x4C], edx
    CallAt(c, R32(0x9222CCu), 0x00482DD0);  // 00482DCA call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 00482DD0 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 00482DD3 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482DD7 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482DE0);  // 00482DDB call 0x0011D640
    Push(c, 0x1u);  // 00482DE0 push 0x01
    CallAt(c, R32(0x9222D4u), 0x00482DE8);  // 00482DE2 call [0x009222D4]
    c.eax = R32(0x921D04u);  // 00482DE8 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00482DED add esp, 0x04
    if (c.eax != 0) {  // 00482DF2 jz 0x00482DF9
        c.ecx = c.eax + 0x4u;  // 00482DF4 lea ecx, [eax+0x04]
        goto loc_00482DFB;  // 00482DF7 jmp 0x00482DFB
    }
    c.ecx = 0u;  // 00482DF9 xor ecx, ecx
loc_00482DFB:
    c.eax = 0x57D0573Fu;  // 00482DFB mov eax, 0x57D0573F
    Push(c, c.eax);  // 00482E00 push eax
    Push(c, c.ecx);  // 00482E01 push ecx
    c.ecx = R32(c.ecx);  // 00482E02 mov ecx, [ecx]
    c.eax = c.esp;  // 00482E04 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00482E06 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00482E0A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00482E11);  // 00482E0C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00482E11 add esp, 0x08
    Push(c, 0x83AE34u);  // 00482E14 push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00482E19 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482E22);  // 00482E1D call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 00482E22 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00482E26 push edx
    Push(c, 0x3u);  // 00482E27 push 0x03
    W32(c.esp + 0x60u, 0x1Bu);  // 00482E29 mov dword ptr [esp+0x60], 0x1B
    CallAt(c, R32(0x9222BCu), 0x00482E37);  // 00482E31 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00482E37 add esp, 0x08
    goto loc_00482E67;  // 00482E3A jmp 0x00482E67
loc_00482E3C:
    Push(c, 0x83AE34u);  // 00482E3C push 0x83AE34
    c.ecx = c.esp + 0x14u;  // 00482E41 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00482E4A);  // 00482E45 call 0x0011EB50
    Push(c, 0xE099D2A7u);  // 00482E4A push 0xE099D2A7
    c.eax = c.esp + 0x14u;  // 00482E4F lea eax, [esp+0x14]
    Push(c, c.eax);  // 00482E53 push eax
    Push(c, 0x3u);  // 00482E54 push 0x03
    W32(c.esp + 0x64u, 0x1Cu);  // 00482E56 mov dword ptr [esp+0x64], 0x1C
    CallAt(c, R32(0x9222B0u), 0x00482E64);  // 00482E5E call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00482E64 add esp, 0x0C
loc_00482E67:
    c.ecx = c.esp + 0x10u;  // 00482E67 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 00482E6B mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482E74);  // 00482E6F call 0x0011D640
    c.ecx = R32(0x921D04u);  // 00482E74 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x95Cu);  // 00482E7A mov eax, [ecx+0x95C]
    if (int32_t(c.eax) > int32_t(0x4u)) goto loc_004830D6;  // 00482E83 jnle 0x004830D6
    Push(c, 0x7FA738u);  // 00482E89 push 0x7FA738
    c.ecx = c.esp + 0x10u;  // 00482E8E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00482E97);  // 00482E92 call 0x0011EB50
    c.ebx = 0x1Du;  // 00482E97 mov ebx, 0x1D
    Push(c, 0x83AECCu);  // 00482E9C push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00482EA1 lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, c.ebx);  // 00482EA5 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x00482EAE);  // 00482EA9 call 0x0011EB50
    Push(c, 0x0u);  // 00482EAE push 0x00
    Push(c, 0x0u);  // 00482EB0 push 0x00
    Push(c, 0x0u);  // 00482EB2 push 0x00
    c.edx = c.esp + 0x18u;  // 00482EB4 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00482EB8 push 0xD786B4C
    Push(c, c.edx);  // 00482EBD push edx
    W8(c.esp + 0x6Cu, uint8_t(0x1Eu));  // 00482EBE mov byte ptr [esp+0x6C], 0x1E
    CallAt(c, R32(0x9221C4u), 0x00482EC9);  // 00482EC3 call [0x009221C4]
    Push(c, c.eax);  // 00482EC9 push eax
    c.eax = c.esp + 0x50u;  // 00482ECA lea eax, [esp+0x50]
    Push(c, c.eax);  // 00482ECE push eax
    CallAt(c, R32(0x922B20u), 0x00482ED5);  // 00482ECF call [0x00922B20]
    c.ecx = R32(c.eax);  // 00482ED5 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00482ED7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00482EDA mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 00482EDD mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x3Cu;  // 00482EE1 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00482EE5 push ecx
    W32(c.esp + 0x44u, c.edx);  // 00482EE6 mov [esp+0x44], edx
    Push(c, 0x17B537DEu);  // 00482EEA push 0x17B537DE
    c.edx = c.esp + 0x34u;  // 00482EEF lea edx, [esp+0x34]
    Push(c, c.edx);  // 00482EF3 push edx
    Push(c, 0x4u);  // 00482EF4 push 0x04
    W32(c.esp + 0x54u, c.eax);  // 00482EF6 mov [esp+0x54], eax
    CallAt(c, R32(0x9222B4u), 0x00482F00);  // 00482EFA call [0x009222B4]
    c.esp = c.esp + 0x2Cu;  // 00482F00 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 00482F03 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00482F07 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00482F10);  // 00482F0B call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00482F10 lea ecx, [esp+0x0C]
    W32(c.esp + 0x58u, c.esi);  // 00482F14 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482F1D);  // 00482F18 call 0x0011D640
    Push(c, 0x7FA724u);  // 00482F1D push 0x7FA724
    c.ecx = c.esp + 0x18u;  // 00482F22 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00482F2B);  // 00482F26 call 0x0011EB50
    Push(c, 0x82DFEBu);  // 00482F2B push 0x82DFEB
    c.ecx = c.esp + 0x10u;  // 00482F30 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, 0x1Fu);  // 00482F34 mov dword ptr [esp+0x5C], 0x1F
    CallAt(c, 0x0011EB50, 0x00482F41);  // 00482F3C call 0x0011EB50
    SetLow8(c.ebx, 0x20u);  // 00482F41 mov bl, 0x20
    Push(c, 0x83AECCu);  // 00482F43 push 0x83AECC
    c.ecx = c.esp + 0x14u;  // 00482F48 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00482F4C mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011EB50, 0x00482F55);  // 00482F50 call 0x0011EB50
    Push(c, 0x0u);  // 00482F55 push 0x00
    Push(c, 0x0u);  // 00482F57 push 0x00
    Push(c, 0x0u);  // 00482F59 push 0x00
    c.eax = c.esp + 0x20u;  // 00482F5B lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00482F5F push 0xD786B4C
    Push(c, c.eax);  // 00482F64 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x21u));  // 00482F65 mov byte ptr [esp+0x6C], 0x21
    CallAt(c, R32(0x9221C4u), 0x00482F70);  // 00482F6A call [0x009221C4]
    Push(c, c.eax);  // 00482F70 push eax
    c.ecx = c.esp + 0x50u;  // 00482F71 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00482F75 push ecx
    CallAt(c, R32(0x922B20u), 0x00482F7C);  // 00482F76 call [0x00922B20]
    c.edx = R32(c.eax);  // 00482F7C mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00482F7E mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00482F81 mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 00482F85 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 00482F88 lea eax, [esp+0x3C]
    W32(c.esp + 0x40u, c.ecx);  // 00482F8C mov [esp+0x40], ecx
    Push(c, c.eax);  // 00482F90 push eax
    c.ecx = c.esp + 0x2Cu;  // 00482F91 lea ecx, [esp+0x2C]
    W32(c.esp + 0x48u, c.edx);  // 00482F95 mov [esp+0x48], edx
    Push(c, c.ecx);  // 00482F99 push ecx
    c.edx = c.esp + 0x34u;  // 00482F9A lea edx, [esp+0x34]
    Push(c, c.edx);  // 00482F9E push edx
    Push(c, 0x5u);  // 00482F9F push 0x05
    CallAt(c, R32(0x9222ACu), 0x00482FA7);  // 00482FA1 call [0x009222AC]
    c.esp = c.esp + 0x2Cu;  // 00482FA7 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 00482FAA lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 00482FAE mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x00482FB7);  // 00482FB2 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00482FB7 lea ecx, [esp+0x0C]
    W8(c.esp + 0x58u, uint8_t(0x1Fu));  // 00482FBB mov byte ptr [esp+0x58], 0x1F
    CallAt(c, 0x0011D640, 0x00482FC5);  // 00482FC0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00482FC5 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 00482FC9 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00482FD2);  // 00482FCD call 0x0011D640
    Push(c, 0x83AE6Cu);  // 00482FD2 push 0x83AE6C
    c.ecx = c.esp + 0x18u;  // 00482FD7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00482FE0);  // 00482FDB call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00482FE0 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00482FE4 push eax
    Push(c, 0x4u);  // 00482FE5 push 0x04
    W32(c.esp + 0x60u, 0x22u);  // 00482FE7 mov dword ptr [esp+0x60], 0x22
    CallAt(c, R32(0x9222BCu), 0x00482FF5);  // 00482FEF call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00482FF5 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00482FF8 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 00482FFC mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00483005);  // 00483000 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 00483005 push 0x83AE6C
    c.ecx = c.esp + 0x18u;  // 0048300A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00483013);  // 0048300E call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00483013 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00483017 push ecx
    Push(c, 0x5u);  // 00483018 push 0x05
    W32(c.esp + 0x60u, 0x23u);  // 0048301A mov dword ptr [esp+0x60], 0x23
    CallAt(c, R32(0x9222BCu), 0x00483028);  // 00483022 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00483028 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0048302B lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 0048302F mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00483038);  // 00483033 call 0x0011D640
    Push(c, 0x1u);  // 00483038 push 0x01
    CallAt(c, R32(0x9222D4u), 0x00483040);  // 0048303A call [0x009222D4]
    c.eax = R32(0x921D04u);  // 00483040 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00483045 add esp, 0x04
    if (c.eax != 0) {  // 0048304A jz 0x00483051
        c.eax = c.eax + 0x4u;  // 0048304C add eax, 0x04
        goto loc_00483053;  // 0048304F jmp 0x00483053
    }
    c.eax = 0u;  // 00483051 xor eax, eax
loc_00483053:
    c.edx = R32(c.eax);  // 00483053 mov edx, [eax]
    c.ecx = 0xB5355FFu;  // 00483055 mov ecx, 0xB5355FF
    Push(c, c.ecx);  // 0048305A push ecx
    Push(c, c.ecx);  // 0048305B push ecx
    c.ecx = c.esp;  // 0048305C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048305E mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 00483062 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00483069);  // 00483064 call 0x0011E570
    Push(c, 0x0u);  // 00483069 push 0x00
    Push(c, 0x9B9C2F68u);  // 0048306B push 0x9B9C2F68
    Push(c, 0x4u);  // 00483070 push 0x04
    CallAt(c, R32(0x9222C4u), 0x00483078);  // 00483072 call [0x009222C4]
    c.esp = c.esp + 0x14u;  // 00483078 add esp, 0x14
    Push(c, 0x83AE34u);  // 0048307B push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 00483080 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00483089);  // 00483084 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00483089 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0048308D push eax
    Push(c, 0x4u);  // 0048308E push 0x04
    W32(c.esp + 0x60u, 0x24u);  // 00483090 mov dword ptr [esp+0x60], 0x24
    CallAt(c, R32(0x9222BCu), 0x0048309E);  // 00483098 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0048309E add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004830A1 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004830A5 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004830AE);  // 004830A9 call 0x0011D640
    Push(c, 0x83AE34u);  // 004830AE push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004830B3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004830BC);  // 004830B7 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 004830BC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004830C0 push ecx
    Push(c, 0x5u);  // 004830C1 push 0x05
    W32(c.esp + 0x60u, 0x25u);  // 004830C3 mov dword ptr [esp+0x60], 0x25
    CallAt(c, R32(0x9222BCu), 0x004830D1);  // 004830CB call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004830D1 add esp, 0x08
    goto loc_00483101;  // 004830D4 jmp 0x00483101
loc_004830D6:
    Push(c, 0x83AE34u);  // 004830D6 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 004830DB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004830E4);  // 004830DF call 0x0011EB50
    Push(c, 0x9B9C2F68u);  // 004830E4 push 0x9B9C2F68
    c.edx = c.esp + 0x18u;  // 004830E9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004830ED push edx
    Push(c, 0x4u);  // 004830EE push 0x04
    W32(c.esp + 0x64u, 0x26u);  // 004830F0 mov dword ptr [esp+0x64], 0x26
    CallAt(c, R32(0x9222B0u), 0x004830FE);  // 004830F8 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 004830FE add esp, 0x0C
loc_00483101:
    c.ecx = c.esp + 0x14u;  // 00483101 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 00483105 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0048310E);  // 00483109 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0048310E mov eax, [0x00921D04]
    if (int32_t(R32(c.eax + 0x95Cu)) > int32_t(0x5u)) goto loc_00483340;  // 0048311A jnle 0x00483340
    Push(c, 0x7FA710u);  // 00483120 push 0x7FA710
    c.ecx = c.esp + 0x14u;  // 00483125 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048312E);  // 00483129 call 0x0011EB50
    c.ebx = 0x27u;  // 0048312E mov ebx, 0x27
    Push(c, 0x83AECCu);  // 00483133 push 0x83AECC
    c.ecx = c.esp + 0x18u;  // 00483138 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.ebx);  // 0048313C mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x00483145);  // 00483140 call 0x0011EB50
    Push(c, 0x0u);  // 00483145 push 0x00
    Push(c, 0x0u);  // 00483147 push 0x00
    Push(c, 0x0u);  // 00483149 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0048314B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0048314F push 0xD786B4C
    Push(c, c.ecx);  // 00483154 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x28u));  // 00483155 mov byte ptr [esp+0x6C], 0x28
    CallAt(c, R32(0x9221C4u), 0x00483160);  // 0048315A call [0x009221C4]
    Push(c, c.eax);  // 00483160 push eax
    c.edx = c.esp + 0x50u;  // 00483161 lea edx, [esp+0x50]
    Push(c, c.edx);  // 00483165 push edx
    CallAt(c, R32(0x922B20u), 0x0048316C);  // 00483166 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0048316C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0048316E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00483171 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 00483174 mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x3Cu;  // 00483178 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0048317C push ecx
    W32(c.esp + 0x44u, c.edx);  // 0048317D mov [esp+0x44], edx
    Push(c, 0x674A8C57u);  // 00483181 push 0x674A8C57
    c.edx = c.esp + 0x38u;  // 00483186 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0048318A push edx
    Push(c, 0x5u);  // 0048318B push 0x05
    W32(c.esp + 0x54u, c.eax);  // 0048318D mov [esp+0x54], eax
    CallAt(c, R32(0x9222B4u), 0x00483197);  // 00483191 call [0x009222B4]
    c.esp = c.esp + 0x2Cu;  // 00483197 add esp, 0x2C
    c.ecx = c.esp + 0x14u;  // 0048319A lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 0048319E mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x004831A7);  // 004831A2 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004831A7 lea ecx, [esp+0x10]
    W32(c.esp + 0x58u, c.esi);  // 004831AB mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004831B4);  // 004831AF call 0x0011D640
    Push(c, 0x5u);  // 004831B4 push 0x05
    CallAt(c, R32(0x9222D0u), 0x004831BC);  // 004831B6 call [0x009222D0]
    Push(c, 0x1u);  // 004831BC push 0x01
    CallAt(c, R32(0x9222D4u), 0x004831C4);  // 004831BE call [0x009222D4]
    c.eax = R32(0x921D04u);  // 004831C4 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004831C9 add esp, 0x08
    if (c.eax != 0) {  // 004831CE jz 0x004831D5
        c.ecx = c.eax + 0x4u;  // 004831D0 lea ecx, [eax+0x04]
        goto loc_004831D7;  // 004831D3 jmp 0x004831D7
    }
    c.ecx = 0u;  // 004831D5 xor ecx, ecx
loc_004831D7:
    c.eax = 0x7E4E9DCBu;  // 004831D7 mov eax, 0x7E4E9DCB
    Push(c, c.eax);  // 004831DC push eax
    Push(c, c.ecx);  // 004831DD push ecx
    c.ecx = R32(c.ecx);  // 004831DE mov ecx, [ecx]
    c.eax = c.esp;  // 004831E0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004831E2 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004831E6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004831ED);  // 004831E8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004831ED add esp, 0x08
    Push(c, 0x7FA724u);  // 004831F0 push 0x7FA724
    c.ecx = c.esp + 0x18u;  // 004831F5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004831FE);  // 004831F9 call 0x0011EB50
    Push(c, 0x0u);  // 004831FE push 0x00
    Push(c, 0x0u);  // 00483200 push 0x00
    Push(c, 0x0u);  // 00483202 push 0x00
    c.edx = c.esp + 0x20u;  // 00483204 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00483208 push 0xD786B4C
    Push(c, c.edx);  // 0048320D push edx
    W32(c.esp + 0x6Cu, 0x29u);  // 0048320E mov dword ptr [esp+0x6C], 0x29
    CallAt(c, R32(0x9221C4u), 0x0048321C);  // 00483216 call [0x009221C4]
    Push(c, c.eax);  // 0048321C push eax
    c.eax = c.esp + 0x50u;  // 0048321D lea eax, [esp+0x50]
    Push(c, c.eax);  // 00483221 push eax
    CallAt(c, R32(0x922B20u), 0x00483228);  // 00483222 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00483228 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0048322A mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0048322E mov edx, [eax+0x04]
    c.ecx = c.esp + 0x3Cu;  // 00483231 lea ecx, [esp+0x3C]
    W32(c.esp + 0x40u, c.edx);  // 00483235 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00483239 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0048323C push ecx
    Push(c, 0x5u);  // 0048323D push 0x05
    W32(c.esp + 0x4Cu, c.eax);  // 0048323F mov [esp+0x4C], eax
    CallAt(c, R32(0x9222CCu), 0x00483249);  // 00483243 call [0x009222CC]
    c.esp = c.esp + 0x24u;  // 00483249 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 0048324C lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 00483250 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00483259);  // 00483254 call 0x0011D640
    Push(c, 0x5u);  // 00483259 push 0x05
    CallAt(c, R32(0x9222D0u), 0x00483261);  // 0048325B call [0x009222D0]
    Push(c, 0x1u);  // 00483261 push 0x01
    CallAt(c, R32(0x9222D4u), 0x00483269);  // 00483263 call [0x009222D4]
    c.esp = c.esp + 0x8u;  // 00483269 add esp, 0x08
    c.edi = 0x6u;  // 0048326C mov edi, 0x06
    c.ebx = 0x2393721Bu;  // 00483271 mov ebx, 0x2393721B
loc_00483276:
    c.eax = R32(0x921D04u);  // 00483276 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0048327D jz 0x00483284
        c.ecx = c.eax + 0x4u;  // 0048327F lea ecx, [eax+0x04]
        goto loc_00483286;  // 00483282 jmp 0x00483286
    }
    c.ecx = 0u;  // 00483284 xor ecx, ecx
loc_00483286:
    c.edx = R32(c.ecx);  // 00483286 mov edx, [ecx]
    Push(c, c.ebx);  // 00483288 push ebx
    Push(c, c.ecx);  // 00483289 push ecx
    c.eax = c.esp;  // 0048328A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0048328C mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00483290 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00483297);  // 00483292 call 0x0011E570
    Push(c, c.edi);  // 00483297 push edi
    c.eax = c.esp + 0x20u;  // 00483298 lea eax, [esp+0x20]
    Push(c, 0x7FA6FCu);  // 0048329C push 0x7FA6FC
    Push(c, c.eax);  // 004832A1 push eax
    CallAt(c, 0x0011A7D0, 0x004832A7);  // 004832A2 call 0x0011A7D0
    Push(c, c.eax);  // 004832A7 push eax
    c.ecx = c.esp + 0x24u;  // 004832A8 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004832AC push ecx
    W32(c.esp + 0x74u, 0x2Au);  // 004832AD mov dword ptr [esp+0x74], 0x2A
    CallAt(c, 0x0011D8B0, 0x004832BA);  // 004832B5 call 0x0011D8B0
    c.eax = R32(c.eax);  // 004832BA mov eax, [eax]
    Push(c, 0x0u);  // 004832BC push 0x00
    Push(c, c.eax);  // 004832BE push eax
    Push(c, 0x5u);  // 004832BF push 0x05
    CallAt(c, R32(0x9222C4u), 0x004832C7);  // 004832C1 call [0x009222C4]
    c.esp = c.esp + 0x28u;  // 004832C7 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 004832CA lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 004832CE mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x004832D7);  // 004832D2 call 0x0011D640
    Push(c, 0x1u);  // 004832D7 push 0x01
    CallAt(c, R32(0x9222D4u), 0x004832DF);  // 004832D9 call [0x009222D4]
    c.esp = c.esp + 0x4u;  // 004832DF add esp, 0x04
    c.edi = c.edi + 1u;  // 004832E2 inc edi
    c.eax = 0u;  // 004832E3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(0xBu)) ? 1u : 0u);  // 004832E8 setl al
    if (c.eax != 0) goto loc_00483276;  // 004832ED jnz 0x00483276
    c.eax = R32(0x921D04u);  // 004832EF mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004832F6 jz 0x004832FD
        c.ecx = c.eax + 0x4u;  // 004832F8 lea ecx, [eax+0x04]
        goto loc_004832FF;  // 004832FB jmp 0x004832FF
    }
    c.ecx = 0u;  // 004832FD xor ecx, ecx
loc_004832FF:
    c.edx = R32(c.ecx);  // 004832FF mov edx, [ecx]
    c.eax = 0x4B5355FFu;  // 00483301 mov eax, 0x4B5355FF
    Push(c, c.eax);  // 00483306 push eax
    Push(c, c.ecx);  // 00483307 push ecx
    c.eax = c.esp;  // 00483308 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0048330A mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0048330E mov [eax], edx
    CallAt(c, 0x0011E570, 0x00483315);  // 00483310 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00483315 add esp, 0x08
    Push(c, 0x83AE34u);  // 00483318 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 0048331D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00483326);  // 00483321 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00483326 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0048332A push eax
    Push(c, 0x5u);  // 0048332B push 0x05
    W32(c.esp + 0x60u, 0x2Bu);  // 0048332D mov dword ptr [esp+0x60], 0x2B
    CallAt(c, R32(0x9222BCu), 0x0048333B);  // 00483335 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0048333B add esp, 0x08
    goto loc_0048336B;  // 0048333E jmp 0x0048336B
loc_00483340:
    Push(c, 0x83AE34u);  // 00483340 push 0x83AE34
    c.ecx = c.esp + 0x18u;  // 00483345 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0048334E);  // 00483349 call 0x0011EB50
    Push(c, 0xE9518A5Cu);  // 0048334E push 0xE9518A5C
    c.ecx = c.esp + 0x18u;  // 00483353 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00483357 push ecx
    Push(c, 0x5u);  // 00483358 push 0x05
    W32(c.esp + 0x64u, 0x2Cu);  // 0048335A mov dword ptr [esp+0x64], 0x2C
    CallAt(c, R32(0x9222B0u), 0x00483368);  // 00483362 call [0x009222B0]
    c.esp = c.esp + 0xCu;  // 00483368 add esp, 0x0C
loc_0048336B:
    c.ecx = c.esp + 0x14u;  // 0048336B lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, c.esi);  // 0048336F mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x00483378);  // 00483373 call 0x0011D640
    Push(c, 0x7FA6ECu);  // 00483378 push 0x7FA6EC
    c.ecx = c.esp + 0x20u;  // 0048337D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00483386);  // 00483381 call 0x0011EB50
    c.ebx = 0x2Du;  // 00483386 mov ebx, 0x2D
    Push(c, 0x83AECCu);  // 0048338B push 0x83AECC
    c.ecx = c.esp + 0x1Cu;  // 00483390 lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.ebx);  // 00483394 mov [esp+0x5C], ebx
    CallAt(c, 0x0011EB50, 0x0048339D);  // 00483398 call 0x0011EB50
    Push(c, 0x0u);  // 0048339D push 0x00
    Push(c, 0x0u);  // 0048339F push 0x00
    Push(c, 0x0u);  // 004833A1 push 0x00
    c.edx = c.esp + 0x28u;  // 004833A3 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004833A7 push 0xD786B4C
    Push(c, c.edx);  // 004833AC push edx
    W8(c.esp + 0x6Cu, uint8_t(0x2Eu));  // 004833AD mov byte ptr [esp+0x6C], 0x2E
    CallAt(c, R32(0x9221C4u), 0x004833B8);  // 004833B2 call [0x009221C4]
    Push(c, c.eax);  // 004833B8 push eax
    c.eax = c.esp + 0x5Cu;  // 004833B9 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 004833BD push eax
    CallAt(c, R32(0x922B20u), 0x004833C4);  // 004833BE call [0x00922B20]
    c.ecx = R32(c.eax);  // 004833C4 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004833C6 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004833C9 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 004833CC mov [esp+0x48], ecx
    c.ecx = c.esp + 0x48u;  // 004833D0 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004833D4 push ecx
    W32(c.esp + 0x50u, c.edx);  // 004833D5 mov [esp+0x50], edx
    Push(c, 0x2F1B3DD1u);  // 004833D9 push 0x2F1B3DD1
    c.edx = c.esp + 0x3Cu;  // 004833DE lea edx, [esp+0x3C]
    Push(c, c.edx);  // 004833E2 push edx
    Push(c, 0x6u);  // 004833E3 push 0x06
    W32(c.esp + 0x60u, c.eax);  // 004833E5 mov [esp+0x60], eax
    CallAt(c, R32(0x9222B4u), 0x004833EF);  // 004833E9 call [0x009222B4]
    c.esp = c.esp + 0x2Cu;  // 004833EF add esp, 0x2C
    c.ecx = c.esp + 0x18u;  // 004833F2 lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 004833F6 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x004833FF);  // 004833FA call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004833FF lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.esi);  // 00483403 mov [esp+0x58], esi
    CallAt(c, 0x0011D640, 0x0048340C);  // 00483407 call 0x0011D640
    Push(c, 0x6u);  // 0048340C push 0x06
    CallAt(c, R32(0x9222D0u), 0x00483414);  // 0048340E call [0x009222D0]
    Push(c, 0x1u);  // 00483414 push 0x01
    CallAt(c, R32(0x9222D4u), 0x0048341C);  // 00483416 call [0x009222D4]
    c.ecx = R32(c.esp + 0x58u);  // 0048341C mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 00483420 add esp, 0x08
    c.edi = Pop(c);  // 00483423 pop edi
    c.esi = Pop(c);  // 00483424 pop esi
    W32(c.fs_base, c.ecx);  // 00483425 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048342C pop ebx
    c.esp = c.esp + 0x50u;  // 0048342D add esp, 0x50
    return Ret(c);  // 00483430 ret
}

// BroLvl_oran_NewtonSniperShot_WaitTill_4837C0 (004837C0): the texts sound_newton_shot, Oran_Sniper_shot, Oran_Sniper_hit, newton_hit, convoy0, convoy1, convoy2, convoy3, event1_axis_group1, convoy4, event1_panzerchreck1, target_mg_1, dkramer_18, smk_mist_plume_md_black_f25, fireatvecs_target, event1_panzerchreck1_ai, event1_axis_group1_ai; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_WaitFrames, BroLvl_oran_FindVehicleByTargetname, BroLvl_oran_SetFieldB8826C68ByKind, Scr_StartThread_ent_str_PROLOGUE, DynArray_Reserve12_PROLOGUE, Scr_StartThread_ent_vec_f_str_ORAN, BroLvl_oran_ConvoyPlayerRide, BroLvl_oran_SetCharacterModels, Scr_Wait, Scr_StartThread_ent_str_f_ORAN_4B0950, BroScr_Exploder, FUN_0046c3f0, BroLvl_oran_RunOn_47DAC0, Mission_Call13BE00_Level, ScriptString_FromRep, BroLvl_oran_StartDelayedThreads, BroLvl_oran_ReadArgs8F4, Scr_Free; the script interface's 0x9221C4, 0x9221E4, 0x9221EC, 0x922B20, 0x922280, 0x9221E0, 0x922928, 0x92216C, 0x9221A4, 0x9221DC; an SEH frame
void BroLvl_oran_NewtonSniperShot_WaitTill_4837C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004837C0 push 0xFFFFFFFF
    Push(c, 0x340F12u);  // 004837C2 push 0x340F12
    c.eax = R32(c.fs_base);  // 004837C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004837CD push eax
    W32(c.fs_base, c.esp);  // 004837CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 004837D5 sub esp, 0x50
    Push(c, c.ebx);  // 004837D8 push ebx
    Push(c, c.ebp);  // 004837D9 push ebp
    Push(c, c.esi);  // 004837DA push esi
    Push(c, c.edi);  // 004837DB push edi
    Push(c, 0x7FA9B0u);  // 004837DC push 0x7FA9B0
    c.ecx = c.esp + 0x14u;  // 004837E1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004837EA);  // 004837E5 call 0x0011EB50
    c.ebp = 0u;  // 004837EA xor ebp, ebp
    Push(c, c.ebp);  // 004837EC push ebp
    Push(c, c.ebp);  // 004837ED push ebp
    Push(c, c.ebp);  // 004837EE push ebp
    c.eax = c.esp + 0x1Cu;  // 004837EF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004837F3 push 0xD786B4C
    Push(c, c.eax);  // 004837F8 push eax
    W32(c.esp + 0x7Cu, c.ebp);  // 004837F9 mov [esp+0x7C], ebp
    CallAt(c, R32(0x9221C4u), 0x00483803);  // 004837FD call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00483803 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00483806 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00483809 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0048380D mov esi, eax
    W32(c.esp + 0x68u, c.ebx);  // 0048380F mov [esp+0x68], ebx
    CallAt(c, 0x0011D640, 0x00483818);  // 00483813 call 0x0011D640
    Push(c, 0x7FA99Cu);  // 00483818 push 0x7FA99C
    c.ecx = c.esp + 0x14u;  // 0048381D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00483826);  // 00483821 call 0x0011EB50
    Push(c, c.ebp);  // 00483826 push ebp
    Push(c, c.ebp);  // 00483827 push ebp
    Push(c, 0xAC6B7235u);  // 00483828 push 0xAC6B7235
    c.ecx = c.esp + 0x1Cu;  // 0048382D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00483831 push ecx
    Push(c, c.esi);  // 00483832 push esi
    W32(c.esp + 0x7Cu, 0x1u);  // 00483833 mov dword ptr [esp+0x7C], 0x01
    CallAt(c, R32(0x9221E4u), 0x00483841);  // 0048383B call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00483841 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00483844 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00483848 mov edi, eax
    W32(c.esp + 0x68u, c.ebx);  // 0048384A mov [esp+0x68], ebx
    CallAt(c, 0x0011D640, 0x00483853);  // 0048384E call 0x0011D640
    c.eax = 0xAC6B7235u;  // 00483853 mov eax, 0xAC6B7235
    Push(c, c.eax);  // 00483858 push eax
    Push(c, c.ecx);  // 00483859 push ecx
    c.eax = c.esp;  // 0048385A mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0048385C mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00483860 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00483867);  // 00483862 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00483867 add esp, 0x08
    Push(c, 0x7FA98Cu);  // 0048386A push 0x7FA98C
    c.ecx = c.esp + 0x14u;  // 0048386F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00483878);  // 00483873 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 00483878 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x9BCu);  // 0048387E mov eax, [edx+0x9BC]
    Push(c, c.ebp);  // 00483884 push ebp
    Push(c, c.ebp);  // 00483885 push ebp
    Push(c, 0xAC6B7236u);  // 00483886 push 0xAC6B7236
    c.ecx = c.esp + 0x1Cu;  // 0048388B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0048388F push ecx
    Push(c, c.eax);  // 00483890 push eax
    W32(c.esp + 0x7Cu, 0x2u);  // 00483891 mov dword ptr [esp+0x7C], 0x02
    CallAt(c, R32(0x9221E4u), 0x0048389F);  // 00483899 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0048389F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004838A2 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004838A6 mov esi, eax
    W32(c.esp + 0x68u, c.ebx);  // 004838A8 mov [esp+0x68], ebx
    CallAt(c, 0x0011D640, 0x004838B1);  // 004838AC call 0x0011D640
    c.edx = R32(0x921D04u);  // 004838B1 mov edx, [0x00921D04]
    c.eax = 0xAC6B7236u;  // 004838B7 mov eax, 0xAC6B7236
    Push(c, c.eax);  // 004838BC push eax
    Push(c, c.ecx);  // 004838BD push ecx
    c.ecx = R32(c.edx + 0x9BCu);  // 004838BE mov ecx, [edx+0x9BC]
    c.eax = c.esp;  // 004838C4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004838C6 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004838CA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004838D1);  // 004838CC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004838D1 add esp, 0x08
    c.eax = 0x32AA25u;  // 004838D4 mov eax, 0x32AA25
    Push(c, c.eax);  // 004838D9 push eax
    Push(c, c.ecx);  // 004838DA push ecx
    W32(c.esp + 0x24u, c.esp);  // 004838DB mov [esp+0x24], esp
    c.edx = R32(0x921D04u);  // 004838DF mov edx, [0x00921D04]
    c.ecx = R32(c.edx + 0x9BCu);  // 004838E5 mov ecx, [edx+0x9BC]
    c.eax = c.esp;  // 004838EB mov eax, esp
    W32(c.eax, c.ecx);  // 004838ED mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004838F4);  // 004838EF call 0x0011E570
    Push(c, c.edi);  // 004838F4 push edi
    CallAt(c, R32(0x9221ECu), 0x004838FB);  // 004838F5 call [0x009221EC]
    Push(c, c.esi);  // 004838FB push esi
    CallAt(c, R32(0x9221ECu), 0x00483902);  // 004838FC call [0x009221EC]
    Push(c, c.ebp);  // 00483902 push ebp
    CallAt(c, 0x0011E540, 0x00483908);  // 00483903 call 0x0011E540
    c.edx = R32(0x921D04u);  // 00483908 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x9BCu);  // 0048390E mov eax, [edx+0x9BC]
    Push(c, c.eax);  // 00483914 push eax
    c.ecx = c.esp + 0x60u;  // 00483915 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00483919 push ecx
    CallAt(c, R32(0x922B20u), 0x00483920);  // 0048391A call [0x00922B20]
    c.edx = R32(c.eax);  // 00483920 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00483922 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 00483925 mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x8u);  // 00483929 mov edx, [eax+0x08]
    c.eax = R32(0x921D04u);  // 0048392C mov eax, [0x00921D04]
    W32(c.esp + 0x50u, c.ecx);  // 00483931 mov [esp+0x50], ecx
    c.ecx = R32(c.eax + 0x85Cu);  // 00483935 mov ecx, [eax+0x85C]
    W32(c.esp + 0x54u, c.edx);  // 0048393B mov [esp+0x54], edx
    Push(c, c.ecx);  // 0048393F push ecx
    c.edx = c.esp + 0x74u;  // 00483940 lea edx, [esp+0x74]
    Push(c, c.edx);  // 00483944 push edx
    CallAt(c, R32(0x922B20u), 0x0048394B);  // 00483945 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0048394B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0048394D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00483950 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.ecx);  // 00483953 mov [esp+0x48], ecx
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 00483957 movss xmm2, dword ptr [esp+0x48]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x54u);  // 0048395D subss xmm2, [esp+0x54]
    W32(c.esp + 0x4Cu, c.edx);  // 00483963 mov [esp+0x4C], edx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00483967 movss xmm1, dword ptr [esp+0x4C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x58u);  // 0048396D subss xmm1, [esp+0x58]
    W32(c.esp + 0x50u, c.eax);  // 00483973 mov [esp+0x50], eax
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00483977 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x5Cu);  // 0048397D subss xmm0, [esp+0x5C]
    c.ecx = c.esp + 0x60u;  // 00483983 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00483987 push ecx
    c.edx = c.esp + 0x4Cu;  // 00483988 lea edx, [esp+0x4C]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0048398C movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00483992 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 0048399A push edx
    W32(c.esp + 0x68u, c.xmm[2].u[0]);  // 0048399B movss [esp+0x68], xmm2
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 004839A1 movss [esp+0x6C], xmm1
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004839A7 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004839AD movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004839B3 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922280u), 0x004839BF);  // 004839B9 call [0x00922280]
    c.eax = R32(c.esp + 0x58u);  // 004839BF mov eax, [esp+0x58]
    c.xmm[0] = X86Xmm{};  // 004839C3 xorps xmm0, xmm0
    c.esi = R32(c.esp + 0x50u);  // 004839C6 mov esi, [esp+0x50]
    c.edi = R32(c.esp + 0x54u);  // 004839CA mov edi, [esp+0x54]
    c.esp = c.esp + 0x2Cu;  // 004839CE add esp, 0x2C
    W32(c.esp + 0x38u, c.eax);  // 004839D1 mov [esp+0x38], eax
    Push(c, 0x7FA980u);  // 004839D5 push 0x7FA980
    c.ecx = c.esp + 0x14u;  // 004839DA lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004839DE movss [esp+0x3C], xmm0
    CallAt(c, 0x0011EB50, 0x004839E9);  // 004839E4 call 0x0011EB50
    c.ecx = R32(c.esp + 0x38u);  // 004839E9 mov ecx, [esp+0x38]
    c.edx = R32(0x921D04u);  // 004839ED mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x9BCu);  // 004839F3 mov eax, [edx+0x9BC]
    Push(c, c.ebp);  // 004839F9 push ebp
    W32(c.esp + 0x48u, c.ecx);  // 004839FA mov [esp+0x48], ecx
    Push(c, c.ebp);  // 004839FE push ebp
    c.ecx = c.esp + 0x44u;  // 004839FF lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00483A03 push ecx
    c.edx = c.esp + 0x1Cu;  // 00483A04 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00483A08 push edx
    Push(c, c.eax);  // 00483A09 push eax
    W32(c.esp + 0x7Cu, 0x3u);  // 00483A0A mov dword ptr [esp+0x7C], 0x03
    W32(c.esp + 0x50u, c.esi);  // 00483A12 mov [esp+0x50], esi
    W32(c.esp + 0x54u, c.edi);  // 00483A16 mov [esp+0x54], edi
    CallAt(c, R32(0x9221E0u), 0x00483A20);  // 00483A1A call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 00483A20 add esp, 0x14
    W32(c.esp + 0x68u, c.ebx);  // 00483A23 mov [esp+0x68], ebx
    c.ecx = c.esp + 0x10u;  // 00483A27 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00483A30);  // 00483A2B call 0x0011D640
    c.eax = 0x6279A34u;  // 00483A30 mov eax, 0x6279A34
    Push(c, c.eax);  // 00483A35 push eax
    Push(c, c.ecx);  // 00483A36 push ecx
    W32(c.esp + 0x24u, c.esp);  // 00483A37 mov [esp+0x24], esp
    c.esi = c.esp;  // 00483A3B mov esi, esp
    Push(c, c.ecx);  // 00483A3D push ecx
    c.ecx = c.esp;  // 00483A3E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00483A40 mov [esp+0x28], esp
    Push(c, 0x7FA4C4u);  // 00483A44 push 0x7FA4C4
    CallAt(c, 0x0011EB50, 0x00483A4E);  // 00483A49 call 0x0011EB50
    Push(c, c.esi);  // 00483A4E push esi
    CallAt(c, 0x0047CCC0, 0x00483A54);  // 00483A4F call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 00483A54 add esp, 0x08
    CallAt(c, 0x0046EAB0, 0x00483A5C);  // 00483A57 call 0x0046EAB0
    c.esp = c.esp + 0x8u;  // 00483A5C add esp, 0x08
    c.eax = 0x6279A34u;  // 00483A5F mov eax, 0x6279A34
    Push(c, c.eax);  // 00483A64 push eax
    Push(c, c.ecx);  // 00483A65 push ecx
    W32(c.esp + 0x24u, c.esp);  // 00483A66 mov [esp+0x24], esp
    c.esi = c.esp;  // 00483A6A mov esi, esp
    Push(c, c.ecx);  // 00483A6C push ecx
    c.ecx = c.esp;  // 00483A6D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00483A6F mov [esp+0x28], esp
    Push(c, 0x7FA470u);  // 00483A73 push 0x7FA470
    CallAt(c, 0x0011EB50, 0x00483A7D);  // 00483A78 call 0x0011EB50
    Push(c, c.esi);  // 00483A7D push esi
    CallAt(c, 0x0047CCC0, 0x00483A83);  // 00483A7E call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 00483A83 add esp, 0x08
    CallAt(c, 0x0046EAB0, 0x00483A8B);  // 00483A86 call 0x0046EAB0
    c.esp = c.esp + 0x8u;  // 00483A8B add esp, 0x08
    c.eax = 0x6279A34u;  // 00483A8E mov eax, 0x6279A34
    Push(c, c.eax);  // 00483A93 push eax
    Push(c, c.ecx);  // 00483A94 push ecx
    W32(c.esp + 0x24u, c.esp);  // 00483A95 mov [esp+0x24], esp
    c.esi = c.esp;  // 00483A99 mov esi, esp
    Push(c, c.ecx);  // 00483A9B push ecx
    c.ecx = c.esp;  // 00483A9C mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00483A9E mov [esp+0x28], esp
    Push(c, 0x7FA264u);  // 00483AA2 push 0x7FA264
    CallAt(c, 0x0011EB50, 0x00483AAC);  // 00483AA7 call 0x0011EB50
    Push(c, c.esi);  // 00483AAC push esi
    CallAt(c, 0x0047CCC0, 0x00483AB2);  // 00483AAD call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 00483AB2 add esp, 0x08
    CallAt(c, 0x0046EAB0, 0x00483ABA);  // 00483AB5 call 0x0046EAB0
    c.esp = c.esp + 0x8u;  // 00483ABA add esp, 0x08
    c.eax = 0x6279A34u;  // 00483ABD mov eax, 0x6279A34
    Push(c, c.eax);  // 00483AC2 push eax
    Push(c, c.ecx);  // 00483AC3 push ecx
    W32(c.esp + 0x24u, c.esp);  // 00483AC4 mov [esp+0x24], esp
    c.esi = c.esp;  // 00483AC8 mov esi, esp
    Push(c, c.ecx);  // 00483ACA push ecx
    c.ecx = c.esp;  // 00483ACB mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00483ACD mov [esp+0x28], esp
    Push(c, 0x7FA63Cu);  // 00483AD1 push 0x7FA63C
    CallAt(c, 0x0011EB50, 0x00483ADB);  // 00483AD6 call 0x0011EB50
    Push(c, c.esi);  // 00483ADB push esi
    CallAt(c, 0x0047CCC0, 0x00483AE1);  // 00483ADC call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 00483AE1 add esp, 0x08
    CallAt(c, 0x0046EAB0, 0x00483AE9);  // 00483AE4 call 0x0046EAB0
    c.eax = R32(0x921D04u);  // 00483AE9 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00483AEE add esp, 0x08
    if (c.eax != c.ebp) {  // 00483AF3 jz 0x00483AFA
        c.ecx = c.eax + 0x4u;  // 00483AF5 lea ecx, [eax+0x04]
        goto loc_00483AFC;  // 00483AF8 jmp 0x00483AFC
    }
    c.ecx = 0u;  // 00483AFA xor ecx, ecx
loc_00483AFC:
    c.eax = 0x5932E2F9u;  // 00483AFC mov eax, 0x5932E2F9
    Push(c, c.eax);  // 00483B01 push eax
    Push(c, c.ecx);  // 00483B02 push ecx
    c.ecx = R32(c.ecx);  // 00483B03 mov ecx, [ecx]
    c.eax = c.esp;  // 00483B05 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00483B07 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00483B0B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00483B12);  // 00483B0D call 0x0011E570
    c.eax = R32(0x921D04u);  // 00483B12 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00483B17 add esp, 0x08
    if (c.eax != c.ebp) {  // 00483B1C jz 0x00483B23
        c.esi = c.eax + 0x4u;  // 00483B1E lea esi, [eax+0x04]
        goto loc_00483B25;  // 00483B21 jmp 0x00483B25
    }
    c.esi = 0u;  // 00483B23 xor esi, esi
loc_00483B25:
    Push(c, 0x7FA45Cu);  // 00483B25 push 0x7FA45C
    c.ecx = c.esp + 0x14u;  // 00483B2A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00483B33);  // 00483B2E call 0x0011EB50
    c.edx = R32(c.esi);  // 00483B33 mov edx, [esi]
    Push(c, c.eax);  // 00483B35 push eax
    Push(c, c.ecx);  // 00483B36 push ecx
    c.eax = c.esp;  // 00483B37 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00483B39 mov [esp+0x24], esp
    Push(c, 0x1592D0u);  // 00483B3D push 0x1592D0
    Push(c, c.ebp);  // 00483B42 push ebp
    Push(c, c.ebp);  // 00483B43 push ebp
    Push(c, c.ebp);  // 00483B44 push ebp
    c.edi = 0x4u;  // 00483B45 mov edi, 0x04
    Push(c, c.ebp);  // 00483B4A push ebp
    W32(c.esp + 0x84u, c.edi);  // 00483B4B mov [esp+0x84], edi
    W32(c.eax, c.edx);  // 00483B52 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x00483B59);  // 00483B54 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00483B59 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 00483B5C lea ecx, [esp+0x10]
    W32(c.esp + 0x68u, c.ebx);  // 00483B60 mov [esp+0x68], ebx
    CallAt(c, 0x0011D640, 0x00483B69);  // 00483B64 call 0x0011D640
    W32(c.esp + 0x24u, c.ebp);  // 00483B69 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00483B6D mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00483B71 mov [esp+0x2C], ebp
    LoadSS(c, 0, R32(0x7FA97Cu));  // 00483B75 movss xmm0, dword ptr [0x007FA97C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00483B7D movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7FA978u));  // 00483B83 movss xmm0, dword ptr [0x007FA978]
    Push(c, 0x8u);  // 00483B8B push 0x08
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00483B8D movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FA974u));  // 00483B93 movss xmm0, dword ptr [0x007FA974]
    Push(c, 0x5u);  // 00483B9B push 0x05
    c.ecx = c.esp + 0x2Cu;  // 00483B9D lea ecx, [esp+0x2C]
    W32(c.esp + 0x70u, 0x5u);  // 00483BA1 mov dword ptr [esp+0x70], 0x05
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00483BA9 movss [esp+0x40], xmm0
    CallAt(c, 0x0045CDE0, 0x00483BB4);  // 00483BAF call 0x0045CDE0
    c.eax = R32(c.esp + 0x24u);  // 00483BB4 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x30u);  // 00483BB8 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00483BBC mov edx, [esp+0x34]
    LoadSS(c, 0, R32(0x7FA970u));  // 00483BC0 movss xmm0, dword ptr [0x007FA970]
    W32(c.eax + 0x30u, c.ecx);  // 00483BC8 mov [eax+0x30], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00483BCB mov ecx, [esp+0x38]
    W32(c.eax + 0x34u, c.edx);  // 00483BCF mov [eax+0x34], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00483BD2 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7FA96Cu));  // 00483BD8 movss xmm0, dword ptr [0x007FA96C]
    W32(c.eax + 0x38u, c.ecx);  // 00483BE0 mov [eax+0x38], ecx
    ua = R32(c.esp + 0x2Cu); ub = 0x3u;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00483BE8 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7D1534u));  // 00483BEE movss xmm0, dword ptr [0x007D1534]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00483BF6 movss [esp+0x38], xmm0
    if (ua <= ub) {  // 00483BFC jnbe 0x00483C0E
        Push(c, 0x7u);  // 00483BFE push 0x07
        Push(c, c.edi);  // 00483C00 push edi
        c.ecx = c.esp + 0x2Cu;  // 00483C01 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CDE0, 0x00483C0A);  // 00483C05 call 0x0045CDE0
        c.eax = R32(c.esp + 0x24u);  // 00483C0A mov eax, [esp+0x24]
    }
    c.edx = R32(c.esp + 0x30u);  // 00483C0E mov edx, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00483C12 mov ecx, [esp+0x34]
    LoadSS(c, 0, R32(0x7FA968u));  // 00483C16 movss xmm0, dword ptr [0x007FA968]
    c.eax = c.eax + 0x24u;  // 00483C1E add eax, 0x24
    W32(c.eax, c.edx);  // 00483C21 mov [eax], edx
    c.edx = R32(c.esp + 0x38u);  // 00483C23 mov edx, [esp+0x38]
    W32(c.eax + 0x4u, c.ecx);  // 00483C27 mov [eax+0x04], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00483C2A movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7FA964u));  // 00483C30 movss xmm0, dword ptr [0x007FA964]
    W32(c.eax + 0x8u, c.edx);  // 00483C38 mov [eax+0x08], edx
    ua = R32(c.esp + 0x2Cu); ub = 0x2u;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00483C40 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7FA960u));  // 00483C46 movss xmm0, dword ptr [0x007FA960]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00483C4E movss [esp+0x38], xmm0
    if (ua <= ub) {  // 00483C54 jnbe 0x00483C63
        Push(c, 0x6u);  // 00483C56 push 0x06
        Push(c, 0x3u);  // 00483C58 push 0x03
        c.ecx = c.esp + 0x2Cu;  // 00483C5A lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CDE0, 0x00483C63);  // 00483C5E call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x24u);  // 00483C63 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x30u);  // 00483C67 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00483C6B mov edx, [esp+0x34]
    LoadSS(c, 0, R32(0x7FA95Cu));  // 00483C6F movss xmm0, dword ptr [0x007FA95C]
    c.eax = c.eax + 0x18u;  // 00483C77 add eax, 0x18
    W32(c.eax, c.ecx);  // 00483C7A mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00483C7C mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 00483C80 mov [eax+0x04], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00483C83 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7FA958u));  // 00483C89 movss xmm0, dword ptr [0x007FA958]
    W32(c.eax + 0x8u, c.ecx);  // 00483C91 mov [eax+0x08], ecx
    ua = R32(c.esp + 0x2Cu); ub = 0x1u;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00483C99 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7FA954u));  // 00483C9F movss xmm0, dword ptr [0x007FA954]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00483CA7 movss [esp+0x38], xmm0
    if (ua <= ub) {  // 00483CAD jnbe 0x00483CBC
        Push(c, 0x5u);  // 00483CAF push 0x05
        Push(c, 0x2u);  // 00483CB1 push 0x02
        c.ecx = c.esp + 0x2Cu;  // 00483CB3 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CDE0, 0x00483CBC);  // 00483CB7 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x24u);  // 00483CBC mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 00483CC0 mov edx, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00483CC4 mov ecx, [esp+0x34]
    LoadSS(c, 0, R32(0x7F8970u));  // 00483CC8 movss xmm0, dword ptr [0x007F8970]
    c.eax = c.eax + 0xCu;  // 00483CD0 add eax, 0x0C
    W32(c.eax, c.edx);  // 00483CD3 mov [eax], edx
    c.edx = R32(c.esp + 0x38u);  // 00483CD5 mov edx, [esp+0x38]
    W32(c.eax + 0x4u, c.ecx);  // 00483CD9 mov [eax+0x04], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00483CDC movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7FA950u));  // 00483CE2 movss xmm0, dword ptr [0x007FA950]
    W32(c.eax + 0x8u, c.edx);  // 00483CEA mov [eax+0x08], edx
    ua = R32(c.esp + 0x2Cu); ub = c.ebp;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00483CF1 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7FA94Cu));  // 00483CF7 movss xmm0, dword ptr [0x007FA94C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00483CFF movss [esp+0x38], xmm0
    if (ua <= ub) {  // 00483D05 jnbe 0x00483D13
        Push(c, c.edi);  // 00483D07 push edi
        Push(c, 0x1u);  // 00483D08 push 0x01
        c.ecx = c.esp + 0x2Cu;  // 00483D0A lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CDE0, 0x00483D13);  // 00483D0E call 0x0045CDE0
    }
    c.ebx = R32(c.esp + 0x24u);  // 00483D13 mov ebx, [esp+0x24]
    c.ecx = R32(c.esp + 0x30u);  // 00483D17 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00483D1B mov edx, [esp+0x34]
    c.eax = c.ebx;  // 00483D1F mov eax, ebx
    W32(c.eax, c.ecx);  // 00483D21 mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00483D23 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 00483D27 push ecx
    W32(c.eax + 0x4u, c.edx);  // 00483D28 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00483D2B mov [eax+0x08], ecx
    c.ecx = c.esp;  // 00483D2E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00483D30 mov [esp+0x20], esp
    Push(c, 0x7FA4C4u);  // 00483D34 push 0x7FA4C4
    CallAt(c, 0x0011EB50, 0x00483D3E);  // 00483D39 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 00483D3E lea edx, [esp+0x20]
    Push(c, c.edx);  // 00483D42 push edx
    CallAt(c, 0x0047CCC0, 0x00483D48);  // 00483D43 call 0x0047CCC0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00483D48 movss xmm0, dword ptr [0x0083ECE8]
    c.esp = c.esp + 0x8u;  // 00483D50 add esp, 0x08
    c.eax = c.esp + 0x10u;  // 00483D53 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00483D57 push eax
    c.ecx = c.esp + 0x18u;  // 00483D58 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00483D5C push ecx
    c.edx = c.esp + 0x2Cu;  // 00483D5D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00483D61 push edx
    Push(c, c.ecx);  // 00483D62 push ecx
    W32(c.esp + 0x28u, c.esp);  // 00483D63 mov [esp+0x28], esp
    c.esi = c.esp;  // 00483D67 mov esi, esp
    Push(c, c.ecx);  // 00483D69 push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00483D6A movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00483D70 movss xmm0, dword ptr [0x0083EC9C]
    c.ecx = c.esp;  // 00483D78 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00483D7A mov [esp+0x2C], esp
    Push(c, 0x7FA4C4u);  // 00483D7E push 0x7FA4C4
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00483D83 movss [esp+0x2C], xmm0
    CallAt(c, 0x0011EB50, 0x00483D8E);  // 00483D89 call 0x0011EB50
    Push(c, c.esi);  // 00483D8E push esi
    CallAt(c, 0x0047CCC0, 0x00483D94);  // 00483D8F call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 00483D94 add esp, 0x08
    Push(c, 0x476890u);  // 00483D97 push 0x476890
    Push(c, c.ebp);  // 00483D9C push ebp
    Push(c, c.ebp);  // 00483D9D push ebp
    Push(c, c.ebp);  // 00483D9E push ebp
    Push(c, c.ebp);  // 00483D9F push ebp
    CallAt(c, 0x004B18E0, 0x00483DA5);  // 00483DA0 call 0x004B18E0
    c.eax = R32(0x921D04u);  // 00483DA5 mov eax, [0x00921D04]
    c.esp = c.esp + 0x24u;  // 00483DAA add esp, 0x24
    if (c.eax != c.ebp) {  // 00483DAF jz 0x00483DB6
        c.eax = c.eax + 0x4u;  // 00483DB1 add eax, 0x04
        goto loc_00483DB8;  // 00483DB4 jmp 0x00483DB8
    }
    c.eax = 0u;  // 00483DB6 xor eax, eax
loc_00483DB8:
    c.esi = R32(c.eax);  // 00483DB8 mov esi, [eax]
    Push(c, 0xCu);  // 00483DBA push 0x0C
    CallAt(c, R32(0x922928u), 0x00483DC2);  // 00483DBC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00483DC2 add esp, 0x04
    if (c.eax != c.ebp) {  // 00483DC7 jz 0x00483DDB
        W32(c.eax, 0x7F5BA0u);  // 00483DC9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x471ED0u);  // 00483DCF mov dword ptr [eax+0x04], 0x471ED0
        W32(c.eax + 0x8u, c.esi);  // 00483DD6 mov [eax+0x08], esi
        goto loc_00483DDD;  // 00483DD9 jmp 0x00483DDD
    }
    c.eax = 0u;  // 00483DDB xor eax, eax
loc_00483DDD:
    Push(c, c.ebp);  // 00483DDD push ebp
    Push(c, c.eax);  // 00483DDE push eax
    Push(c, c.esi);  // 00483DDF push esi
    Push(c, c.ebp);  // 00483DE0 push ebp
    Push(c, c.ebp);  // 00483DE1 push ebp
    Push(c, c.ebp);  // 00483DE2 push ebp
    CallAt(c, R32(0x92216Cu), 0x00483DE9);  // 00483DE3 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 00483DE9 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 00483DEE add esp, 0x18
    if (c.eax != c.ebp) {  // 00483DF3 jz 0x00483DFA
        c.ecx = c.eax + 0x4u;  // 00483DF5 lea ecx, [eax+0x04]
        goto loc_00483DFC;  // 00483DF8 jmp 0x00483DFC
    }
    c.ecx = 0u;  // 00483DFA xor ecx, ecx
loc_00483DFC:
    Push(c, c.ecx);  // 00483DFC push ecx
    c.ecx = R32(c.ecx);  // 00483DFD mov ecx, [ecx]
    c.eax = c.esp;  // 00483DFF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00483E01 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00483E05 mov [eax], ecx
    CallAt(c, 0x0047E1B0, 0x00483E0C);  // 00483E07 call 0x0047E1B0
    c.ecx = c.esp;  // 00483E0C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00483E0E mov [esp+0x1C], esp
    Push(c, 0x7FA470u);  // 00483E12 push 0x7FA470
    CallAt(c, 0x0011EB50, 0x00483E1C);  // 00483E17 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 00483E1C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00483E20 push edx
    CallAt(c, 0x0047CCC0, 0x00483E26);  // 00483E21 call 0x0047CCC0
    c.eax = R32(0x921D04u);  // 00483E26 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00483E2B add esp, 0x08
    if (c.eax != c.ebp) {  // 00483E30 jz 0x00483E37
        c.eax = c.eax + 0x4u;  // 00483E32 add eax, 0x04
        goto loc_00483E39;  // 00483E35 jmp 0x00483E39
    }
    c.eax = 0u;  // 00483E37 xor eax, eax
loc_00483E39:
    c.esi = R32(c.eax);  // 00483E39 mov esi, [eax]
    Push(c, 0x10u);  // 00483E3B push 0x10
    CallAt(c, R32(0x922928u), 0x00483E43);  // 00483E3D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00483E43 add esp, 0x04
    if (c.eax != c.ebp) {  // 00483E48 jz 0x00483E63
        c.ecx = R32(c.esp + 0x14u);  // 00483E4A mov ecx, [esp+0x14]
        W32(c.eax, 0x7F4A28u);  // 00483E4E mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x46CF90u);  // 00483E54 mov dword ptr [eax+0x04], 0x46CF90
        W32(c.eax + 0x8u, c.esi);  // 00483E5B mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00483E5E mov [eax+0x0C], ecx
        goto loc_00483E65;  // 00483E61 jmp 0x00483E65
    }
    c.eax = 0u;  // 00483E63 xor eax, eax
loc_00483E65:
    Push(c, c.ebp);  // 00483E65 push ebp
    Push(c, c.eax);  // 00483E66 push eax
    Push(c, c.esi);  // 00483E67 push esi
    Push(c, c.ebp);  // 00483E68 push ebp
    Push(c, c.ebp);  // 00483E69 push ebp
    Push(c, c.ebp);  // 00483E6A push ebp
    CallAt(c, R32(0x92216Cu), 0x00483E71);  // 00483E6B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00483E71 add esp, 0x18
    CallAt(c, 0x00476620, 0x00483E79);  // 00483E74 call 0x00476620
    LoadSS(c, 0, R32(0x7FA948u));  // 00483E79 movss xmm0, dword ptr [0x007FA948]
    ua = R32(c.esp + 0x2Cu); ub = c.edi;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00483E85 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7FA944u));  // 00483E8B movss xmm0, dword ptr [0x007FA944]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00483E93 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7FA940u));  // 00483E99 movss xmm0, dword ptr [0x007FA940]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00483EA1 movss [esp+0x38], xmm0
    if (ua > ub) {  // 00483EA7 jbe 0x00483EAE
        c.eax = c.ebx + 0x30u;  // 00483EA9 lea eax, [ebx+0x30]
        goto loc_00483EC2;  // 00483EAC jmp 0x00483EC2
    }
    Push(c, 0x8u);  // 00483EAE push 0x08
    Push(c, 0x5u);  // 00483EB0 push 0x05
    c.ecx = c.esp + 0x2Cu;  // 00483EB2 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CDE0, 0x00483EBB);  // 00483EB6 call 0x0045CDE0
    c.eax = R32(c.esp + 0x24u);  // 00483EBB mov eax, [esp+0x24]
    c.eax = c.eax + 0x30u;  // 00483EBF add eax, 0x30
loc_00483EC2:
    c.edx = R32(c.esp + 0x30u);  // 00483EC2 mov edx, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00483EC6 mov ecx, [esp+0x34]
    LoadSS(c, 0, R32(0x7FA93Cu));  // 00483ECA movss xmm0, dword ptr [0x007FA93C]
    W32(c.eax, c.edx);  // 00483ED2 mov [eax], edx
    c.edx = R32(c.esp + 0x38u);  // 00483ED4 mov edx, [esp+0x38]
    W32(c.eax + 0x4u, c.ecx);  // 00483ED8 mov [eax+0x04], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00483EDB movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7FA938u));  // 00483EE1 movss xmm0, dword ptr [0x007FA938]
    W32(c.eax + 0x8u, c.edx);  // 00483EE9 mov [eax+0x08], edx
    ua = R32(c.esp + 0x2Cu); ub = 0x3u;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00483EF1 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7FA934u));  // 00483EF7 movss xmm0, dword ptr [0x007FA934]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00483EFF movss [esp+0x38], xmm0
    if (ua <= ub) {  // 00483F05 jnbe 0x00483F13
        Push(c, 0x7u);  // 00483F07 push 0x07
        Push(c, c.edi);  // 00483F09 push edi
        c.ecx = c.esp + 0x2Cu;  // 00483F0A lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CDE0, 0x00483F13);  // 00483F0E call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x24u);  // 00483F13 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x30u);  // 00483F17 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00483F1B mov edx, [esp+0x34]
    LoadSS(c, 0, R32(0x7FA930u));  // 00483F1F movss xmm0, dword ptr [0x007FA930]
    c.eax = c.eax + 0x24u;  // 00483F27 add eax, 0x24
    W32(c.eax, c.ecx);  // 00483F2A mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00483F2C mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 00483F30 mov [eax+0x04], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00483F33 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7FA92Cu));  // 00483F39 movss xmm0, dword ptr [0x007FA92C]
    W32(c.eax + 0x8u, c.ecx);  // 00483F41 mov [eax+0x08], ecx
    ua = R32(c.esp + 0x2Cu); ub = 0x2u;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00483F49 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7FA928u));  // 00483F4F movss xmm0, dword ptr [0x007FA928]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00483F57 movss [esp+0x38], xmm0
    if (ua <= ub) {  // 00483F5D jnbe 0x00483F6C
        Push(c, 0x6u);  // 00483F5F push 0x06
        Push(c, 0x3u);  // 00483F61 push 0x03
        c.ecx = c.esp + 0x2Cu;  // 00483F63 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CDE0, 0x00483F6C);  // 00483F67 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x24u);  // 00483F6C mov eax, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 00483F70 mov edx, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00483F74 mov ecx, [esp+0x34]
    LoadSS(c, 0, R32(0x7FA97Cu));  // 00483F78 movss xmm0, dword ptr [0x007FA97C]
    c.eax = c.eax + 0x18u;  // 00483F80 add eax, 0x18
    W32(c.eax, c.edx);  // 00483F83 mov [eax], edx
    c.edx = R32(c.esp + 0x38u);  // 00483F85 mov edx, [esp+0x38]
    W32(c.eax + 0x4u, c.ecx);  // 00483F89 mov [eax+0x04], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00483F8C movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7FA924u));  // 00483F92 movss xmm0, dword ptr [0x007FA924]
    W32(c.eax + 0x8u, c.edx);  // 00483F9A mov [eax+0x08], edx
    ua = R32(c.esp + 0x2Cu); ub = 0x1u;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00483FA2 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7FA920u));  // 00483FA8 movss xmm0, dword ptr [0x007FA920]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00483FB0 movss [esp+0x38], xmm0
    if (ua <= ub) {  // 00483FB6 jnbe 0x00483FC5
        Push(c, 0x5u);  // 00483FB8 push 0x05
        Push(c, 0x2u);  // 00483FBA push 0x02
        c.ecx = c.esp + 0x2Cu;  // 00483FBC lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CDE0, 0x00483FC5);  // 00483FC0 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x24u);  // 00483FC5 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x30u);  // 00483FC9 mov ecx, [esp+0x30]
    c.edx = R32(c.esp + 0x34u);  // 00483FCD mov edx, [esp+0x34]
    LoadSS(c, 0, R32(0x7FA91Cu));  // 00483FD1 movss xmm0, dword ptr [0x007FA91C]
    c.eax = c.eax + 0xCu;  // 00483FD9 add eax, 0x0C
    W32(c.eax, c.ecx);  // 00483FDC mov [eax], ecx
    c.ecx = R32(c.esp + 0x38u);  // 00483FDE mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 00483FE2 mov [eax+0x04], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00483FE5 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7FA918u));  // 00483FEB movss xmm0, dword ptr [0x007FA918]
    W32(c.eax + 0x8u, c.ecx);  // 00483FF3 mov [eax+0x08], ecx
    ua = R32(c.esp + 0x2Cu); ub = c.ebp;
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00483FFA movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7F6158u));  // 00484000 movss xmm0, dword ptr [0x007F6158]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00484008 movss [esp+0x38], xmm0
    if (ua <= ub) {  // 0048400E jnbe 0x0048401C
        Push(c, c.edi);  // 00484010 push edi
        Push(c, 0x1u);  // 00484011 push 0x01
        c.ecx = c.esp + 0x2Cu;  // 00484013 lea ecx, [esp+0x2C]
        CallAt(c, 0x0045CDE0, 0x0048401C);  // 00484017 call 0x0045CDE0
    }
    c.eax = R32(c.esp + 0x30u);  // 0048401C mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00484020 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x24u);  // 00484024 mov edx, [esp+0x24]
    W32(c.edx, c.eax);  // 00484028 mov [edx], eax
    c.eax = R32(c.esp + 0x38u);  // 0048402A mov eax, [esp+0x38]
    Push(c, c.ecx);  // 0048402E push ecx
    W32(c.edx + 0x4u, c.ecx);  // 0048402F mov [edx+0x04], ecx
    c.ecx = c.esp;  // 00484032 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00484034 mov [esp+0x1C], esp
    Push(c, 0x7F91ACu);  // 00484038 push 0x7F91AC
    W32(c.edx + 0x8u, c.eax);  // 0048403D mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x00484045);  // 00484040 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 00484045 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00484049 push ecx
    CallAt(c, 0x0047CCC0, 0x0048404F);  // 0048404A call 0x0047CCC0
    LoadSS(c, 0, R32(0x83ECE8u));  // 0048404F movss xmm0, dword ptr [0x0083ECE8]
    c.ebx = R32(c.esp + 0x20u);  // 00484057 mov ebx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0048405B add esp, 0x08
    c.edx = c.esp + 0x14u;  // 0048405E lea edx, [esp+0x14]
    Push(c, c.edx);  // 00484062 push edx
    c.eax = c.esp + 0x14u;  // 00484063 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00484067 push eax
    c.ecx = c.esp + 0x2Cu;  // 00484068 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0048406C push ecx
    Push(c, c.ecx);  // 0048406D push ecx
    c.eax = c.esp;  // 0048406E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00484070 mov [esp+0x30], esp
    Push(c, 0x476890u);  // 00484074 push 0x476890
    Push(c, c.ebp);  // 00484079 push ebp
    Push(c, c.ebp);  // 0048407A push ebp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0048407B movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00484081 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebp);  // 00484089 push ebp
    Push(c, c.ebp);  // 0048408A push ebp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0048408B movss [esp+0x34], xmm0
    W32(c.eax, c.ebx);  // 00484091 mov [eax], ebx
    CallAt(c, 0x004B18E0, 0x00484098);  // 00484093 call 0x004B18E0
    Push(c, 0x41200000u);  // 00484098 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x004840A2);  // 0048409D call 0x0011E4F0
    c.eax = R32(0x921D04u);  // 004840A2 mov eax, [0x00921D04]
    c.esp = c.esp + 0x28u;  // 004840A7 add esp, 0x28
    if (c.eax != c.ebp) {  // 004840AC jz 0x004840B3
        c.esi = c.eax + 0x4u;  // 004840AE lea esi, [eax+0x04]
        goto loc_004840B5;  // 004840B1 jmp 0x004840B5
    }
    c.esi = 0u;  // 004840B3 xor esi, esi
loc_004840B5:
    Push(c, 0x7FA900u);  // 004840B5 push 0x7FA900
    c.ecx = c.esp + 0x18u;  // 004840BA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004840C3);  // 004840BE call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 004840C3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004840C7 push edx
    Push(c, c.eax);  // 004840C8 push eax
    Push(c, c.ecx);  // 004840C9 push ecx
    c.ecx = R32(c.esi);  // 004840CA mov ecx, [esi]
    c.eax = c.esp;  // 004840CC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004840CE mov [esp+0x2C], esp
    Push(c, 0x159400u);  // 004840D2 push 0x159400
    Push(c, c.ebp);  // 004840D7 push ebp
    Push(c, c.ebp);  // 004840D8 push ebp
    Push(c, c.ebp);  // 004840D9 push ebp
    Push(c, c.ebp);  // 004840DA push ebp
    W8(c.esp + 0x88u, uint8_t(0x6u));  // 004840DB mov byte ptr [esp+0x88], 0x06
    W32(c.esp + 0x38u, 0x1u);  // 004840E3 mov dword ptr [esp+0x38], 0x01
    W32(c.eax, c.ecx);  // 004840EB mov [eax], ecx
    CallAt(c, 0x004B0950, 0x004840F2);  // 004840ED call 0x004B0950
    c.esp = c.esp + 0x20u;  // 004840F2 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 004840F5 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 004840F9 mov byte ptr [esp+0x68], 0x05
    CallAt(c, 0x0011D640, 0x00484103);  // 004840FE call 0x0011D640
    Push(c, 0x40A00000u);  // 00484103 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0048410D);  // 00484108 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0048410D add esp, 0x04
    Push(c, 0x7FA8F4u);  // 00484110 push 0x7FA8F4
    c.ecx = c.esp + 0x14u;  // 00484115 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048411E);  // 00484119 call 0x0011EB50
    Push(c, c.ebp);  // 0048411E push ebp
    Push(c, c.ebp);  // 0048411F push ebp
    Push(c, c.ebp);  // 00484120 push ebp
    c.edx = c.esp + 0x1Cu;  // 00484121 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00484125 push 0xD786B4C
    Push(c, c.edx);  // 0048412A push edx
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 0048412B mov byte ptr [esp+0x7C], 0x07
    CallAt(c, R32(0x9221C4u), 0x00484136);  // 00484130 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00484136 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00484139 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0048413D mov edi, eax
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 0048413F mov byte ptr [esp+0x68], 0x05
    CallAt(c, 0x0011D640, 0x00484149);  // 00484144 call 0x0011D640
    c.esi = R32(c.esp + 0x1Cu);  // 00484149 mov esi, [esp+0x1C]
    Push(c, 0x4C0A2EB4u);  // 0048414D push 0x4C0A2EB4
    Push(c, c.esi);  // 00484152 push esi
    CallAt(c, R32(0x9221A4u), 0x00484159);  // 00484153 call [0x009221A4]
    Push(c, 0x2u);  // 00484159 push 0x02
    CallAt(c, 0x0011E540, 0x00484160);  // 0048415B call 0x0011E540
    LoadSS(c, 0, R32(0x83ECE8u));  // 00484160 movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00484168 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0048416E movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x18u);  // 00484176 push 0x18
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00484178 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922928u), 0x00484184);  // 0048417E call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00484184 add esp, 0x10
    if (c.eax != c.ebp) {  // 00484189 jz 0x004841AE
        c.ecx = R32(c.esp + 0x1Cu);  // 0048418B mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x18u);  // 0048418F mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A4Cu);  // 00484193 mov dword ptr [eax], 0x7F4A4C
        W32(c.eax + 0x4u, 0x46C200u);  // 00484199 mov dword ptr [eax+0x04], 0x46C200
        W32(c.eax + 0x8u, c.esi);  // 004841A0 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004841A3 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ecx);  // 004841A6 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 004841A9 mov [eax+0x14], edx
        goto loc_004841B0;  // 004841AC jmp 0x004841B0
    }
    c.eax = 0u;  // 004841AE xor eax, eax
loc_004841B0:
    Push(c, c.ebp);  // 004841B0 push ebp
    Push(c, c.eax);  // 004841B1 push eax
    Push(c, c.esi);  // 004841B2 push esi
    Push(c, c.ebp);  // 004841B3 push ebp
    Push(c, c.ebp);  // 004841B4 push ebp
    Push(c, c.ebp);  // 004841B5 push ebp
    CallAt(c, R32(0x92216Cu), 0x004841BC);  // 004841B6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004841BC add esp, 0x18
    c.eax = 0xAB7804BAu;  // 004841BF mov eax, 0xAB7804BA
    Push(c, c.eax);  // 004841C4 push eax
    Push(c, c.ecx);  // 004841C5 push ecx
    c.eax = c.esp;  // 004841C6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004841C8 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004841CC mov [eax], esi
    CallAt(c, 0x0011E570, 0x004841D3);  // 004841CE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004841D3 add esp, 0x08
    Push(c, 0x7FA8E8u);  // 004841D6 push 0x7FA8E8
    c.ecx = c.esp + 0x14u;  // 004841DB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004841E4);  // 004841DF call 0x0011EB50
    Push(c, c.ebp);  // 004841E4 push ebp
    Push(c, c.ebp);  // 004841E5 push ebp
    Push(c, c.ebp);  // 004841E6 push ebp
    c.eax = c.esp + 0x1Cu;  // 004841E7 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004841EB push 0xD786B4C
    Push(c, c.eax);  // 004841F0 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x8u));  // 004841F1 mov byte ptr [esp+0x7C], 0x08
    CallAt(c, R32(0x9221C4u), 0x004841FC);  // 004841F6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004841FC add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004841FF lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00484203 mov edi, eax
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 00484205 mov byte ptr [esp+0x68], 0x05
    CallAt(c, 0x0011D640, 0x0048420F);  // 0048420A call 0x0011D640
    Push(c, 0x7F97F4u);  // 0048420F push 0x7F97F4
    c.ecx = c.esp + 0x14u;  // 00484214 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048421D);  // 00484218 call 0x0011EB50
    Push(c, c.ebp);  // 0048421D push ebp
    Push(c, c.ebp);  // 0048421E push ebp
    Push(c, c.ebp);  // 0048421F push ebp
    c.ecx = c.esp + 0x1Cu;  // 00484220 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00484224 push ecx
    Push(c, c.edi);  // 00484225 push edi
    W8(c.esp + 0x7Cu, uint8_t(0x9u));  // 00484226 mov byte ptr [esp+0x7C], 0x09
    CallAt(c, R32(0x9221DCu), 0x00484231);  // 0048422B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00484231 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00484234 lea ecx, [esp+0x10]
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 00484238 mov byte ptr [esp+0x68], 0x05
    CallAt(c, 0x0011D640, 0x00484242);  // 0048423D call 0x0011D640
    c.eax = R32(0x921D04u);  // 00484242 mov eax, [0x00921D04]
    if (c.eax != c.ebp) {  // 00484249 jz 0x00484250
        c.ecx = c.eax + 0x4u;  // 0048424B lea ecx, [eax+0x04]
        goto loc_00484252;  // 0048424E jmp 0x00484252
    }
    c.ecx = 0u;  // 00484250 xor ecx, ecx
loc_00484252:
    Push(c, c.ecx);  // 00484252 push ecx
    c.eax = c.esp;  // 00484253 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00484255 mov [esp+0x24], esp
    W32(c.eax, 0x78u);  // 00484259 mov dword ptr [eax], 0x78
    c.edx = R32(c.ecx);  // 0048425F mov edx, [ecx]
    Push(c, c.ecx);  // 00484261 push ecx
    c.eax = c.esp;  // 00484262 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00484264 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00484268 mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x0048426F);  // 0048426A call 0x001A9BF0
    c.eax = R32(0x921D04u);  // 0048426F mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00484274 add esp, 0x08
    if (c.eax != c.ebp) {  // 00484279 jz 0x00484280
        c.eax = c.eax + 0x4u;  // 0048427B add eax, 0x04
        goto loc_00484282;  // 0048427E jmp 0x00484282
    }
    c.eax = 0u;  // 00484280 xor eax, eax
loc_00484282:
    c.edi = R32(c.eax);  // 00484282 mov edi, [eax]
    Push(c, 0xCu);  // 00484284 push 0x0C
    CallAt(c, R32(0x922928u), 0x0048428C);  // 00484286 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0048428C add esp, 0x04
    if (c.eax != c.ebp) {  // 00484291 jz 0x004842A5
        W32(c.eax, 0x7F5BA0u);  // 00484293 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x476A50u);  // 00484299 mov dword ptr [eax+0x04], 0x476A50
        W32(c.eax + 0x8u, c.edi);  // 004842A0 mov [eax+0x08], edi
        goto loc_004842A7;  // 004842A3 jmp 0x004842A7
    }
    c.eax = 0u;  // 004842A5 xor eax, eax
loc_004842A7:
    Push(c, c.ebp);  // 004842A7 push ebp
    Push(c, c.eax);  // 004842A8 push eax
    Push(c, c.edi);  // 004842A9 push edi
    Push(c, c.ebp);  // 004842AA push ebp
    Push(c, c.ebp);  // 004842AB push ebp
    Push(c, c.ebp);  // 004842AC push ebp
    CallAt(c, R32(0x92216Cu), 0x004842B3);  // 004842AD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004842B3 add esp, 0x18
    c.eax = 0x6CA860CFu;  // 004842B6 mov eax, 0x6CA860CF
    Push(c, c.eax);  // 004842BB push eax
    Push(c, c.ecx);  // 004842BC push ecx
    c.eax = c.esp;  // 004842BD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004842BF mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004842C3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004842CA);  // 004842C5 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004842CA add esp, 0x04
    c.eax = c.esp;  // 004842CD mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004842CF mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004842D3 mov [eax], esi
    CallAt(c, 0x0046C3F0, 0x004842DA);  // 004842D5 call 0x0046C3F0
    Push(c, 0xCu);  // 004842DA push 0x0C
    CallAt(c, R32(0x922928u), 0x004842E2);  // 004842DC call [0x00922928]
    c.esp = c.esp + 0x8u;  // 004842E2 add esp, 0x08
    if (c.eax != c.ebp) {  // 004842E7 jz 0x004842FB
        W32(c.eax, 0x7F5BA0u);  // 004842E9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46C3F0u);  // 004842EF mov dword ptr [eax+0x04], 0x46C3F0
        W32(c.eax + 0x8u, c.ebx);  // 004842F6 mov [eax+0x08], ebx
        goto loc_004842FD;  // 004842F9 jmp 0x004842FD
    }
    c.eax = 0u;  // 004842FB xor eax, eax
loc_004842FD:
    Push(c, c.ebp);  // 004842FD push ebp
    Push(c, c.eax);  // 004842FE push eax
    Push(c, c.ebx);  // 004842FF push ebx
    Push(c, c.ebp);  // 00484300 push ebp
    Push(c, c.ebp);  // 00484301 push ebp
    Push(c, c.ebp);  // 00484302 push ebp
    CallAt(c, R32(0x92216Cu), 0x00484309);  // 00484303 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 00484309 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 0048430E add esp, 0x18
    if (c.eax != c.ebp) {  // 00484313 jz 0x0048431A
        c.eax = c.eax + 0x4u;  // 00484315 add eax, 0x04
        goto loc_0048431C;  // 00484318 jmp 0x0048431C
    }
    c.eax = 0u;  // 0048431A xor eax, eax
loc_0048431C:
    c.eax = R32(c.eax);  // 0048431C mov eax, [eax]
    Push(c, 0x80FD56D5u);  // 0048431E push 0x80FD56D5
    Push(c, c.eax);  // 00484323 push eax
    CallAt(c, R32(0x9221A4u), 0x0048432A);  // 00484324 call [0x009221A4]
    Push(c, 0x40A00000u);  // 0048432A push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00484334);  // 0048432F call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00484334 add esp, 0x0C
    c.eax = 0xC0C70454u;  // 00484337 mov eax, 0xC0C70454
    Push(c, c.eax);  // 0048433C push eax
    Push(c, c.ecx);  // 0048433D push ecx
    W32(c.esp + 0x28u, c.esp);  // 0048433E mov [esp+0x28], esp
    c.esi = c.esp;  // 00484342 mov esi, esp
    Push(c, c.ecx);  // 00484344 push ecx
    c.ecx = c.esp;  // 00484345 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00484347 mov [esp+0x2C], esp
    Push(c, 0x7FA4C4u);  // 0048434B push 0x7FA4C4
    CallAt(c, 0x0011EB50, 0x00484355);  // 00484350 call 0x0011EB50
    Push(c, c.esi);  // 00484355 push esi
    CallAt(c, 0x0047CCC0, 0x0048435B);  // 00484356 call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 0048435B add esp, 0x08
    CallAt(c, 0x0046EAB0, 0x00484363);  // 0048435E call 0x0046EAB0
    c.esp = c.esp + 0x8u;  // 00484363 add esp, 0x08
    c.eax = 0xC0C70454u;  // 00484366 mov eax, 0xC0C70454
    Push(c, c.eax);  // 0048436B push eax
    Push(c, c.ecx);  // 0048436C push ecx
    W32(c.esp + 0x28u, c.esp);  // 0048436D mov [esp+0x28], esp
    c.esi = c.esp;  // 00484371 mov esi, esp
    Push(c, c.ecx);  // 00484373 push ecx
    c.ecx = c.esp;  // 00484374 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00484376 mov [esp+0x2C], esp
    Push(c, 0x7FA470u);  // 0048437A push 0x7FA470
    CallAt(c, 0x0011EB50, 0x00484384);  // 0048437F call 0x0011EB50
    Push(c, c.esi);  // 00484384 push esi
    CallAt(c, 0x0047CCC0, 0x0048438A);  // 00484385 call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 0048438A add esp, 0x08
    CallAt(c, 0x0046EAB0, 0x00484392);  // 0048438D call 0x0046EAB0
    c.esp = c.esp + 0x8u;  // 00484392 add esp, 0x08
    c.eax = 0xC0C70454u;  // 00484395 mov eax, 0xC0C70454
    Push(c, c.eax);  // 0048439A push eax
    Push(c, c.ecx);  // 0048439B push ecx
    W32(c.esp + 0x28u, c.esp);  // 0048439C mov [esp+0x28], esp
    c.esi = c.esp;  // 004843A0 mov esi, esp
    Push(c, c.ecx);  // 004843A2 push ecx
    c.ecx = c.esp;  // 004843A3 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004843A5 mov [esp+0x2C], esp
    Push(c, 0x7FA264u);  // 004843A9 push 0x7FA264
    CallAt(c, 0x0011EB50, 0x004843B3);  // 004843AE call 0x0011EB50
    Push(c, c.esi);  // 004843B3 push esi
    CallAt(c, 0x0047CCC0, 0x004843B9);  // 004843B4 call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 004843B9 add esp, 0x08
    CallAt(c, 0x0046EAB0, 0x004843C1);  // 004843BC call 0x0046EAB0
    c.esp = c.esp + 0x8u;  // 004843C1 add esp, 0x08
    c.eax = 0xC0C70454u;  // 004843C4 mov eax, 0xC0C70454
    Push(c, c.eax);  // 004843C9 push eax
    Push(c, c.ecx);  // 004843CA push ecx
    W32(c.esp + 0x28u, c.esp);  // 004843CB mov [esp+0x28], esp
    c.esi = c.esp;  // 004843CF mov esi, esp
    Push(c, c.ecx);  // 004843D1 push ecx
    c.ecx = c.esp;  // 004843D2 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004843D4 mov [esp+0x2C], esp
    Push(c, 0x7FA63Cu);  // 004843D8 push 0x7FA63C
    CallAt(c, 0x0011EB50, 0x004843E2);  // 004843DD call 0x0011EB50
    Push(c, c.esi);  // 004843E2 push esi
    CallAt(c, 0x0047CCC0, 0x004843E8);  // 004843E3 call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 004843E8 add esp, 0x08
    CallAt(c, 0x0046EAB0, 0x004843F0);  // 004843EB call 0x0046EAB0
    c.eax = R32(0x921D04u);  // 004843F0 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004843F5 add esp, 0x08
    if (c.eax != c.ebp) {  // 004843FA jz 0x00484401
        c.esi = c.eax + 0x4u;  // 004843FC lea esi, [eax+0x04]
        goto loc_00484403;  // 004843FF jmp 0x00484403
    }
    c.esi = 0u;  // 00484401 xor esi, esi
loc_00484403:
    Push(c, c.ecx);  // 00484403 push ecx
    c.ecx = c.esp;  // 00484404 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00484406 mov [esp+0x24], esp
    Push(c, 0x7F9C2Cu);  // 0048440A push 0x7F9C2C
    CallAt(c, 0x0011EB50, 0x00484414);  // 0048440F call 0x0011EB50
    Push(c, c.ecx);  // 00484414 push ecx
    c.ecx = R32(c.esi);  // 00484415 mov ecx, [esi]
    c.eax = c.esp;  // 00484417 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00484419 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0048441D mov [eax], ecx
    CallAt(c, 0x0047DAC0, 0x00484424);  // 0048441F call 0x0047DAC0
    c.esp = c.esp + 0x4u;  // 00484424 add esp, 0x04
    c.ecx = c.esp;  // 00484427 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00484429 mov [esp+0x24], esp
    Push(c, 0x7FA45Cu);  // 0048442D push 0x7FA45C
    CallAt(c, 0x0011EB50, 0x00484437);  // 00484432 call 0x0011EB50
    CallAt(c, 0x0013BFC0, 0x0048443C);  // 00484437 call 0x0013BFC0
    c.eax = R32(0x921D04u);  // 0048443C mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 00484441 add esp, 0x04
    if (c.eax != c.ebp) {  // 00484446 jz 0x0048444D
        c.esi = c.eax + 0x4u;  // 00484448 lea esi, [eax+0x04]
        goto loc_0048444F;  // 0048444B jmp 0x0048444F
    }
    c.esi = 0u;  // 0048444D xor esi, esi
loc_0048444F:
    LoadSS(c, 0, R32(0x83EB98u));  // 0048444F movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ecx);  // 00484457 push ecx
    c.eax = c.esp;  // 00484458 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0048445A mov [esp+0x24], esp
    Push(c, c.ecx);  // 0048445E push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0048445F movss [eax], xmm0
    LoadSS(c, 0, R32(0x83F1F8u));  // 00484463 movss xmm0, dword ptr [0x0083F1F8]
    W32(c.esp + 0x28u, c.esp);  // 0048446B mov [esp+0x28], esp
    c.eax = c.esp;  // 0048446F mov eax, esp
    Push(c, c.ecx);  // 00484471 push ecx
    c.ecx = c.esp;  // 00484472 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00484474 mov [esp+0x2C], esp
    Push(c, c.ebp);  // 00484478 push ebp
    W32(c.eax, c.xmm[0].u[0]);  // 00484479 movss [eax], xmm0
    CallAt(c, 0x0011D5D0, 0x00484482);  // 0048447D call 0x0011D5D0
    Push(c, c.ecx);  // 00484482 push ecx
    c.ecx = c.esp;  // 00484483 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00484485 mov [esp+0x2C], esp
    Push(c, 0x7FA8D0u);  // 00484489 push 0x7FA8D0
    W8(c.esp + 0x7Cu, uint8_t(0xAu));  // 0048448E mov byte ptr [esp+0x7C], 0x0A
    CallAt(c, 0x0011EB50, 0x00484498);  // 00484493 call 0x0011EB50
    c.edx = R32(c.esi);  // 00484498 mov edx, [esi]
    Push(c, c.ecx);  // 0048449A push ecx
    c.eax = c.esp;  // 0048449B mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048449D mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 004844A1 mov [eax], edx
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 004844A3 mov byte ptr [esp+0x7C], 0x05
    CallAt(c, 0x004806C0, 0x004844AD);  // 004844A8 call 0x004806C0
    c.eax = R32(0x921D04u);  // 004844AD mov eax, [0x00921D04]
    c.esp = c.esp + 0x14u;  // 004844B2 add esp, 0x14
    if (c.eax != c.ebp) {  // 004844B7 jz 0x004844BE
        c.esi = c.eax + 0x4u;  // 004844B9 lea esi, [eax+0x04]
        goto loc_004844C0;  // 004844BC jmp 0x004844C0
    }
    c.esi = 0u;  // 004844BE xor esi, esi
loc_004844C0:
    LoadSS(c, 0, R32(0x83EB98u));  // 004844C0 movss xmm0, dword ptr [0x0083EB98]
    Push(c, c.ecx);  // 004844C8 push ecx
    c.eax = c.esp;  // 004844C9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004844CB mov [esp+0x24], esp
    Push(c, c.ecx);  // 004844CF push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 004844D0 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83F1F8u));  // 004844D4 movss xmm0, dword ptr [0x0083F1F8]
    W32(c.esp + 0x28u, c.esp);  // 004844DC mov [esp+0x28], esp
    c.eax = c.esp;  // 004844E0 mov eax, esp
    Push(c, c.ecx);  // 004844E2 push ecx
    c.ecx = c.esp;  // 004844E3 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004844E5 mov [esp+0x2C], esp
    Push(c, c.ebp);  // 004844E9 push ebp
    W32(c.eax, c.xmm[0].u[0]);  // 004844EA movss [eax], xmm0
    CallAt(c, 0x0011D5D0, 0x004844F3);  // 004844EE call 0x0011D5D0
    Push(c, c.ecx);  // 004844F3 push ecx
    c.ecx = c.esp;  // 004844F4 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004844F6 mov [esp+0x2C], esp
    Push(c, 0x7FA8B8u);  // 004844FA push 0x7FA8B8
    W8(c.esp + 0x7Cu, uint8_t(0xBu));  // 004844FF mov byte ptr [esp+0x7C], 0x0B
    CallAt(c, 0x0011EB50, 0x00484509);  // 00484504 call 0x0011EB50
    Push(c, c.ecx);  // 00484509 push ecx
    c.ecx = R32(c.esi);  // 0048450A mov ecx, [esi]
    c.eax = c.esp;  // 0048450C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0048450E mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 00484512 mov [eax], ecx
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 00484514 mov byte ptr [esp+0x7C], 0x05
    CallAt(c, 0x004806C0, 0x0048451E);  // 00484519 call 0x004806C0
    c.eax = R32(0x921D04u);  // 0048451E mov eax, [0x00921D04]
    c.esp = c.esp + 0x14u;  // 00484523 add esp, 0x14
    if (c.eax != c.ebp) {  // 00484528 jz 0x0048452F
        c.ecx = c.eax + 0x4u;  // 0048452A lea ecx, [eax+0x04]
        goto loc_00484531;  // 0048452D jmp 0x00484531
    }
    c.ecx = 0u;  // 0048452F xor ecx, ecx
loc_00484531:
    c.edx = R32(c.ecx);  // 00484531 mov edx, [ecx]
    Push(c, c.ecx);  // 00484533 push ecx
    c.eax = c.esp;  // 00484534 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00484536 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 0048453A mov [eax], edx
    CallAt(c, 0x00466420, 0x00484541);  // 0048453C call 0x00466420
    c.eax = R32(c.esp + 0x28u);  // 00484541 mov eax, [esp+0x28]
    Push(c, c.eax);  // 00484545 push eax
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 00484546 mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x002F5E10, 0x00484553);  // 0048454E call 0x002F5E10
    c.ecx = R32(c.esp + 0x68u);  // 00484553 mov ecx, [esp+0x68]
    c.esp = c.esp + 0x8u;  // 00484557 add esp, 0x08
    c.edi = Pop(c);  // 0048455A pop edi
    c.esi = Pop(c);  // 0048455B pop esi
    c.ebp = Pop(c);  // 0048455C pop ebp
    W32(c.fs_base, c.ecx);  // 0048455D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00484564 pop ebx
    c.esp = c.esp + 0x5Cu;  // 00484565 add esp, 0x5C
    return Ret(c);  // 00484568 ret
}

// BroLvl_oran_Event4Hangar2_WaitFramesLoop_4A1450 (004A1450): the texts trigger_event4_hanger2_moveup_0, oran_zone06c, oran_zone06d, spawner_hanger2, hanger2_retreat, hanger2_attack, trigger_event4_hanger2_start_chains, hanger2_spawners_always, hanger2_spawners_0, hanger2_spawners_2, trigger_event4_hanger2_moveup_1, targetname, node_event4_hanger2_moveup_1_0, ORA_E04L05_BLO_WereTooLat, trigger_event4_hanger2_moveup_2, door_hanger1_upper, door_hanger1_lower, oran_zone06a, oran_zone06b, section_3a, section_3b, node_event4_hanger2_moveup_2_0, trigger_event4_hanger2_moveup_3_lower, trigger_event4_hanger2_moveup_3_upper, hanger2_upper_spawner_0, node_event4_hanger2_moveup_3_0, hanger2_battle_guy, trigger_event4_hanger2_player_ready_to_leave, node_event4_hanger2_moveup_4_, trigger_hanger2_plane_buzz; calls BroLvl_oran_Event4StukaTaxiCrash, Scr_WaitFrames, ScriptString_FromText, Scr_WaitTill, ScriptString_Release, Scr_WaitOnObject, DynArray_Resize, BroLvl_oran_SetupEvent4Chains, Scr_CallThread_ent_hash_ORAN_4B0BD0, ScrThread_StartFunctor168, BroLvl_oran_ApplyField02D62A20Args, BroLvl_oran_Call474B30, BroLvl_oran_StartThread487D90, BroLvl_oran_Call_474FA0, FUN_004910b0, BroLvl_oran_GetEntArray_ScrIface_Alloc, Scr_Wait, BroLvl_oran_GetEntArray_DynArray_Resize, BroScr_DeleteLevelEntArrays, BroLvl_oran_SpawnFourField602384D4, ScrString_AppendInt, BroLvl_oran_DeleteHangarEntities; the script interface's 0x9221C4, 0x922494, 0x922928, 0x92216C, 0x922214, 0x922210, 0x922B90, 0x922558, 0x922168, 0x92218C, 0x9221CC, 0x922688, 0x9224A4, 0x922540, 0x9221A4; a loop; an SEH frame
void BroLvl_oran_Event4Hangar2_WaitFramesLoop_4A1450(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004A1450 push 0xFFFFFFFF
    Push(c, 0x34236Bu);  // 004A1452 push 0x34236B
    c.eax = R32(c.fs_base);  // 004A1457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A145D push eax
    W32(c.fs_base, c.esp);  // 004A145E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 004A1465 sub esp, 0x24
    Push(c, c.ebx);  // 004A1468 push ebx
    Push(c, c.ebp);  // 004A1469 push ebp
    Push(c, c.esi);  // 004A146A push esi
    Push(c, c.edi);  // 004A146B push edi
    CallAt(c, 0x004809A0, 0x004A1471);  // 004A146C call 0x004809A0
    c.ebx = 0u;  // 004A1471 xor ebx, ebx
    W32(c.esp + 0x28u, c.ebx);  // 004A1473 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 004A1477 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 004A147B mov [esp+0x30], ebx
    c.eax = R32(0x921D04u);  // 004A147F mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8B8u);  // 004A1484 mov ecx, [eax+0x8B8]
    c.ebp = 0x2u;  // 004A148A mov ebp, 0x02
    ua = c.ecx; ub = c.ebp;
    W32(c.esp + 0x3Cu, c.ebx);  // 004A1491 mov [esp+0x3C], ebx
    if (ua == ub) goto loc_004A14B0;  // 004A1495 jz 0x004A14B0
loc_004A1497:
    Push(c, c.ebx);  // 004A1497 push ebx
    CallAt(c, 0x0011E540, 0x004A149D);  // 004A1498 call 0x0011E540
    c.ecx = R32(0x921D04u);  // 004A149D mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x8B8u);  // 004A14A3 mov eax, [ecx+0x8B8]
    c.esp = c.esp + 0x4u;  // 004A14A9 add esp, 0x04
    if (c.eax != c.ebp) goto loc_004A1497;  // 004A14AE jnz 0x004A1497
loc_004A14B0:
    Push(c, 0x7FC008u);  // 004A14B0 push 0x7FC008
    c.ecx = c.esp + 0x14u;  // 004A14B5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A14BE);  // 004A14B9 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A14BE mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A14C3 push eax
    Push(c, c.ecx);  // 004A14C4 push ecx
    W32(c.esp + 0x20u, c.esp);  // 004A14C5 mov [esp+0x20], esp
    c.esi = c.esp;  // 004A14C9 mov esi, esp
    Push(c, c.ebx);  // 004A14CB push ebx
    Push(c, c.ebx);  // 004A14CC push ebx
    Push(c, c.ebx);  // 004A14CD push ebx
    c.edx = c.esp + 0x24u;  // 004A14CE lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A14D2 push 0xD786B4C
    Push(c, c.edx);  // 004A14D7 push edx
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 004A14D8 mov byte ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221C4u), 0x004A14E3);  // 004A14DD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A14E3 add esp, 0x14
    W32(c.esi, c.eax);  // 004A14E6 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A14ED);  // 004A14E8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A14ED add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A14F0 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A14F4 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A14FD);  // 004A14F8 call 0x0011D640
    Push(c, 0x7F95D4u);  // 004A14FD push 0x7F95D4
    c.ecx = c.esp + 0x14u;  // 004A1502 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A150B);  // 004A1506 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004A150B lea eax, [esp+0x10]
    Push(c, c.eax);  // 004A150F push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 004A1510 mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x922494u), 0x004A151B);  // 004A1515 call [0x00922494]
    Push(c, c.eax);  // 004A151B push eax
    CallAt(c, 0x0011E780, 0x004A1521);  // 004A151C call 0x0011E780
    c.esp = c.esp + 0x8u;  // 004A1521 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A1524 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1528 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1531);  // 004A152C call 0x0011D640
    Push(c, 0x7F95C4u);  // 004A1531 push 0x7F95C4
    c.ecx = c.esp + 0x14u;  // 004A1536 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A153F);  // 004A153A call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004A153F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A1543 push ecx
    c.edi = 0x3u;  // 004A1544 mov edi, 0x03
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 004A1549 mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x922494u), 0x004A1554);  // 004A154E call [0x00922494]
    Push(c, c.eax);  // 004A1554 push eax
    CallAt(c, 0x0011E780, 0x004A155A);  // 004A1555 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 004A155A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A155D lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1561 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A156A);  // 004A1565 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A156A mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004A1571 jz 0x004A1578
        c.eax = c.eax + 0x4u;  // 004A1573 add eax, 0x04
        goto loc_004A157A;  // 004A1576 jmp 0x004A157A
    }
    c.eax = 0u;  // 004A1578 xor eax, eax
loc_004A157A:
    c.esi = R32(c.eax);  // 004A157A mov esi, [eax]
    Push(c, 0xCu);  // 004A157C push 0x0C
    CallAt(c, R32(0x922928u), 0x004A1584);  // 004A157E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A1584 add esp, 0x04
    if (c.eax != c.ebx) {  // 004A1589 jz 0x004A159D
        W32(c.eax, 0x7F5BA0u);  // 004A158B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x492B80u);  // 004A1591 mov dword ptr [eax+0x04], 0x492B80
        W32(c.eax + 0x8u, c.esi);  // 004A1598 mov [eax+0x08], esi
        goto loc_004A159F;  // 004A159B jmp 0x004A159F
    }
    c.eax = 0u;  // 004A159D xor eax, eax
loc_004A159F:
    Push(c, c.ebx);  // 004A159F push ebx
    Push(c, c.eax);  // 004A15A0 push eax
    Push(c, c.esi);  // 004A15A1 push esi
    Push(c, c.ebx);  // 004A15A2 push ebx
    Push(c, c.ebx);  // 004A15A3 push ebx
    Push(c, c.ebx);  // 004A15A4 push ebx
    CallAt(c, R32(0x92216Cu), 0x004A15AB);  // 004A15A5 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004A15AB mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004A15B0 add esp, 0x18
    if (c.eax != c.ebx) {  // 004A15B5 jz 0x004A15BC
        c.eax = c.eax + 0x4u;  // 004A15B7 add eax, 0x04
        goto loc_004A15BE;  // 004A15BA jmp 0x004A15BE
    }
    c.eax = 0u;  // 004A15BC xor eax, eax
loc_004A15BE:
    c.esi = R32(c.eax);  // 004A15BE mov esi, [eax]
    Push(c, 0xCu);  // 004A15C0 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A15C8);  // 004A15C2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A15C8 add esp, 0x04
    if (c.eax != c.ebx) {  // 004A15CD jz 0x004A15E1
        W32(c.eax, 0x7F5BA0u);  // 004A15CF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x492EB0u);  // 004A15D5 mov dword ptr [eax+0x04], 0x492EB0
        W32(c.eax + 0x8u, c.esi);  // 004A15DC mov [eax+0x08], esi
        goto loc_004A15E3;  // 004A15DF jmp 0x004A15E3
    }
    c.eax = 0u;  // 004A15E1 xor eax, eax
loc_004A15E3:
    Push(c, c.ebx);  // 004A15E3 push ebx
    Push(c, c.eax);  // 004A15E4 push eax
    Push(c, c.esi);  // 004A15E5 push esi
    Push(c, c.ebx);  // 004A15E6 push ebx
    Push(c, c.ebx);  // 004A15E7 push ebx
    Push(c, c.ebx);  // 004A15E8 push ebx
    CallAt(c, R32(0x92216Cu), 0x004A15EF);  // 004A15E9 call [0x0092216C]
    c.esi = R32(0x921D04u);  // 004A15EF mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A15F5 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A15FB add esi, 0x8C8
    c.esp = c.esp + 0x18u;  // 004A1601 add esp, 0x18
    if (c.eax <= 0x4u) {  // 004A1607 jnbe 0x004A1614
        Push(c, 0x8u);  // 004A1609 push 0x08
        Push(c, 0x5u);  // 004A160B push 0x05
        c.ecx = c.esi;  // 004A160D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A1614);  // 004A160F call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A1614 mov esi, [esi]
    c.edx = R32(c.esi + 0x10u);  // 004A1616 mov edx, [esi+0x10]
    c.esi = c.esi + 0x10u;  // 004A1619 add esi, 0x10
    Push(c, c.edx);  // 004A161C push edx
    CallAt(c, R32(0x922214u), 0x004A1623);  // 004A161D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004A1623 add esp, 0x04
    if (c.eax == 0) goto loc_004A16F5;  // 004A1628 jz 0x004A16F5
    c.esi = R32(0x921D04u);  // 004A162E mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A1634 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A163A add esi, 0x8C8
    if (c.eax <= 0x4u) {  // 004A1643 jnbe 0x004A1650
        Push(c, 0x8u);  // 004A1645 push 0x08
        Push(c, 0x5u);  // 004A1647 push 0x05
        c.ecx = c.esi;  // 004A1649 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A1650);  // 004A164B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A1650 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 004A1652 add eax, 0x10
    c.eax = R32(c.eax);  // 004A1655 mov eax, [eax]
    Push(c, c.eax);  // 004A1657 push eax
    CallAt(c, R32(0x922210u), 0x004A165E);  // 004A1658 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004A165E add esp, 0x04
    if (c.eax == 0) goto loc_004A16F5;  // 004A1663 jz 0x004A16F5
    c.xmm[0] = X86Xmm{};  // 004A1669 xorps xmm0, xmm0
    c.esi = R32(0x921D04u);  // 004A166C mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004A1672 add esi, 0x8C8
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004A1678 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004A167E movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004A1684 movss [esp+0x24], xmm0
    if (R32(c.esi + 0x8u) <= 0x4u) {  // 004A168E jnbe 0x004A169B
        Push(c, 0x8u);  // 004A1690 push 0x08
        Push(c, 0x5u);  // 004A1692 push 0x05
        c.ecx = c.esi;  // 004A1694 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A169B);  // 004A1696 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A169B mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 004A169D add eax, 0x10
    c.eax = R32(c.eax);  // 004A16A0 mov eax, [eax]
    Push(c, c.eax);  // 004A16A2 push eax
    CallAt(c, R32(0x922B90u), 0x004A16A9);  // 004A16A3 call [0x00922B90]
    c.esi = R32(0x921D04u);  // 004A16A9 mov esi, [0x00921D04]
    c.eax = c.eax + 0x64u;  // 004A16AF add eax, 0x64
    c.esi = c.esi + 0x8C8u;  // 004A16B2 add esi, 0x8C8
    W32(c.esp + 0x1Cu, c.eax);  // 004A16B8 mov [esp+0x1C], eax
    c.eax = R32(c.esi + 0x8u);  // 004A16BC mov eax, [esi+0x08]
    c.esp = c.esp + 0x4u;  // 004A16BF add esp, 0x04
    if (c.eax <= 0x4u) {  // 004A16C5 jnbe 0x004A16D2
        Push(c, 0x8u);  // 004A16C7 push 0x08
        Push(c, 0x5u);  // 004A16C9 push 0x05
        c.ecx = c.esi;  // 004A16CB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A16D2);  // 004A16CD call 0x00015A90
    }
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004A16D2 fild [esp+0x18]
    c.eax = R32(c.esi);  // 004A16D6 mov eax, [esi]
    c.ecx = c.esp + 0x1Cu;  // 004A16D8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004A16DC push ecx
    FstpF(c, c.esp + 0x1Cu);  // 004A16DD fstp [esp+0x1C]
    c.edx = R32(c.esp + 0x1Cu);  // 004A16E1 mov edx, [esp+0x1C]
    c.eax = c.eax + 0x10u;  // 004A16E5 add eax, 0x10
    c.eax = R32(c.eax);  // 004A16E8 mov eax, [eax]
    Push(c, c.edx);  // 004A16EA push edx
    Push(c, c.eax);  // 004A16EB push eax
    CallAt(c, R32(0x922558u), 0x004A16F2);  // 004A16EC call [0x00922558]
    c.esp = c.esp + 0xCu;  // 004A16F2 add esp, 0x0C
loc_004A16F5:
    Push(c, 0x7FBFF8u);  // 004A16F5 push 0x7FBFF8
    c.ecx = c.esp + 0x14u;  // 004A16FA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A1703);  // 004A16FE call 0x0011EB50
    Push(c, c.ebx);  // 004A1703 push ebx
    Push(c, c.ebx);  // 004A1704 push ebx
    Push(c, c.ebx);  // 004A1705 push ebx
    c.eax = c.esp + 0x1Cu;  // 004A1706 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004A170A push 0xD786B4C
    Push(c, c.eax);  // 004A170F push eax
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 004A1710 mov byte ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221C4u), 0x004A171B);  // 004A1715 call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 004A171B mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 004A1721 mov [ecx+0x94C], eax
    c.esp = c.esp + 0x14u;  // 004A1727 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004A172A lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A172E mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1737);  // 004A1732 call 0x0011D640
    Push(c, c.ecx);  // 004A1737 push ecx
    c.ecx = c.esp;  // 004A1738 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A173A mov [esp+0x1C], esp
    Push(c, 0x7FBFE8u);  // 004A173E push 0x7FBFE8
    CallAt(c, 0x0011EB50, 0x004A1748);  // 004A1743 call 0x0011EB50
    Push(c, c.ecx);  // 004A1748 push ecx
    c.ecx = c.esp;  // 004A1749 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A174B mov [esp+0x1C], esp
    Push(c, 0x7FBFD8u);  // 004A174F push 0x7FBFD8
    W8(c.esp + 0x48u, uint8_t(0x5u));  // 004A1754 mov byte ptr [esp+0x48], 0x05
    CallAt(c, 0x0011EB50, 0x004A175E);  // 004A1759 call 0x0011EB50
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 004A175E mov byte ptr [esp+0x44], bl
    CallAt(c, 0x001C4A80, 0x004A1767);  // 004A1762 call 0x001C4A80
    c.esp = c.esp + 0x8u;  // 004A1767 add esp, 0x08
    Push(c, 0x7FBFB4u);  // 004A176A push 0x7FBFB4
    c.ecx = c.esp + 0x14u;  // 004A176F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A1778);  // 004A1773 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A1778 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A177D push eax
    Push(c, c.ecx);  // 004A177E push ecx
    W32(c.esp + 0x20u, c.esp);  // 004A177F mov [esp+0x20], esp
    c.esi = c.esp;  // 004A1783 mov esi, esp
    Push(c, c.ebx);  // 004A1785 push ebx
    Push(c, c.ebx);  // 004A1786 push ebx
    Push(c, c.ebx);  // 004A1787 push ebx
    c.edx = c.esp + 0x24u;  // 004A1788 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A178C push 0xD786B4C
    Push(c, c.edx);  // 004A1791 push edx
    W8(c.esp + 0x58u, uint8_t(0x6u));  // 004A1792 mov byte ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221C4u), 0x004A179D);  // 004A1797 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A179D add esp, 0x14
    W32(c.esi, c.eax);  // 004A17A0 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A17A7);  // 004A17A2 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A17A7 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A17AA lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A17AE mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A17B7);  // 004A17B2 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A17B7 mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004A17BE jz 0x004A17C5
        c.ecx = c.eax + 0x4u;  // 004A17C0 lea ecx, [eax+0x04]
        goto loc_004A17C7;  // 004A17C3 jmp 0x004A17C7
    }
    c.ecx = 0u;  // 004A17C5 xor ecx, ecx
loc_004A17C7:
    c.eax = c.esp + 0x18u;  // 004A17C7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004A17CB push eax
    Push(c, c.ecx);  // 004A17CC push ecx
    c.ecx = R32(c.ecx);  // 004A17CD mov ecx, [ecx]
    c.eax = c.esp;  // 004A17CF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A17D1 mov [esp+0x1C], esp
    Push(c, 0x48D870u);  // 004A17D5 push 0x48D870
    Push(c, c.ebx);  // 004A17DA push ebx
    Push(c, c.ebx);  // 004A17DB push ebx
    Push(c, c.ebx);  // 004A17DC push ebx
    Push(c, c.ebx);  // 004A17DD push ebx
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 004A17DE mov dword ptr [esp+0x34], 0xFFFFFFFF
    W32(c.eax, c.ecx);  // 004A17E6 mov [eax], ecx
    CallAt(c, 0x004B0BD0, 0x004A17ED);  // 004A17E8 call 0x004B0BD0
    c.esi = R32(0x921D04u);  // 004A17ED mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A17F3 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A17F9 add esi, 0x8C8
    c.esp = c.esp + 0x1Cu;  // 004A17FF add esp, 0x1C
    if (c.eax <= 0x1u) {  // 004A1805 jnbe 0x004A1811
        Push(c, 0x5u);  // 004A1807 push 0x05
        Push(c, c.ebp);  // 004A1809 push ebp
        c.ecx = c.esi;  // 004A180A mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A1811);  // 004A180C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A1811 mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004A1813 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004A1816 add eax, 0x04
    Push(c, 0xCu);  // 004A1819 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A1821);  // 004A181B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A1821 add esp, 0x04
    if (c.eax != c.ebx) {  // 004A1826 jz 0x004A183A
        W32(c.eax, 0x7F5BA0u);  // 004A1828 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1BC150u);  // 004A182E mov dword ptr [eax+0x04], 0x1BC150
        W32(c.eax + 0x8u, c.esi);  // 004A1835 mov [eax+0x08], esi
        goto loc_004A183C;  // 004A1838 jmp 0x004A183C
    }
    c.eax = 0u;  // 004A183A xor eax, eax
loc_004A183C:
    Push(c, c.ebx);  // 004A183C push ebx
    Push(c, c.eax);  // 004A183D push eax
    Push(c, c.esi);  // 004A183E push esi
    Push(c, c.ebx);  // 004A183F push ebx
    Push(c, c.ebx);  // 004A1840 push ebx
    Push(c, c.ebx);  // 004A1841 push ebx
    CallAt(c, R32(0x922168u), 0x004A1848);  // 004A1842 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 004A1848 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x004A1851);  // 004A184B call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 004A1853 jz 0x004A185E
        Push(c, c.ebx);  // 004A1855 push ebx
        CallAt(c, 0x0011E540, 0x004A185B);  // 004A1856 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 004A185B add esp, 0x04
    }
    c.esi = R32(0x921D04u);  // 004A185E mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A1864 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A186A add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004A1872 jnbe 0x004A187E
        Push(c, 0x6u);  // 004A1874 push 0x06
        Push(c, c.edi);  // 004A1876 push edi
        c.ecx = c.esi;  // 004A1877 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A187E);  // 004A1879 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A187E mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 004A1880 mov edx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004A1883 add eax, 0x08
    Push(c, c.edx);  // 004A1886 push edx
    CallAt(c, R32(0x922214u), 0x004A188D);  // 004A1887 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004A188D add esp, 0x04
    if (c.eax == 0) goto loc_004A190A;  // 004A1892 jz 0x004A190A
    c.esi = R32(0x921D04u);  // 004A1894 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A189A mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A18A0 add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004A18A8 jnbe 0x004A18B4
        Push(c, 0x6u);  // 004A18AA push 0x06
        Push(c, c.edi);  // 004A18AC push edi
        c.ecx = c.esi;  // 004A18AD mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A18B4);  // 004A18AF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A18B4 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004A18B6 add eax, 0x08
    c.eax = R32(c.eax);  // 004A18B9 mov eax, [eax]
    Push(c, c.eax);  // 004A18BB push eax
    CallAt(c, R32(0x922210u), 0x004A18C2);  // 004A18BC call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004A18C2 add esp, 0x04
    if (c.eax == 0) goto loc_004A190A;  // 004A18C7 jz 0x004A190A
    c.esi = R32(0x921D04u);  // 004A18C9 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A18CF mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A18D5 add esi, 0x8C8
    if (c.eax <= c.ebp) {  // 004A18DD jnbe 0x004A18E9
        Push(c, 0x6u);  // 004A18DF push 0x06
        Push(c, c.edi);  // 004A18E1 push edi
        c.ecx = c.esi;  // 004A18E2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A18E9);  // 004A18E4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A18E9 mov eax, [esi]
    Push(c, c.ecx);  // 004A18EB push ecx
    c.ecx = c.esp;  // 004A18EC mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A18EE mov [esp+0x1C], esp
    Push(c, 0x1BC150u);  // 004A18F2 push 0x1BC150
    Push(c, c.ebx);  // 004A18F7 push ebx
    Push(c, c.ebx);  // 004A18F8 push ebx
    c.eax = c.eax + 0x8u;  // 004A18F9 add eax, 0x08
    c.eax = R32(c.eax);  // 004A18FC mov eax, [eax]
    Push(c, c.ebx);  // 004A18FE push ebx
    Push(c, c.ebx);  // 004A18FF push ebx
    W32(c.ecx, c.eax);  // 004A1900 mov [ecx], eax
    CallAt(c, 0x0011B4D0, 0x004A1907);  // 004A1902 call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 004A1907 add esp, 0x18
loc_004A190A:
    c.esi = R32(0x921D04u);  // 004A190A mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A1910 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A1916 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004A191E jnbe 0x004A192B
        Push(c, 0x7u);  // 004A1920 push 0x07
        Push(c, 0x4u);  // 004A1922 push 0x04
        c.ecx = c.esi;  // 004A1924 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A192B);  // 004A1926 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A192B mov eax, [esi]
    c.ecx = R32(c.eax + 0xCu);  // 004A192D mov ecx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 004A1930 add eax, 0x0C
    Push(c, c.ecx);  // 004A1933 push ecx
    CallAt(c, R32(0x922214u), 0x004A193A);  // 004A1934 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004A193A add esp, 0x04
    if (c.eax == 0) goto loc_004A19BA;  // 004A193F jz 0x004A19BA
    c.esi = R32(0x921D04u);  // 004A1941 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A1947 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A194D add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004A1955 jnbe 0x004A1962
        Push(c, 0x7u);  // 004A1957 push 0x07
        Push(c, 0x4u);  // 004A1959 push 0x04
        c.ecx = c.esi;  // 004A195B mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A1962);  // 004A195D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A1962 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004A1964 add eax, 0x0C
    c.eax = R32(c.eax);  // 004A1967 mov eax, [eax]
    Push(c, c.eax);  // 004A1969 push eax
    CallAt(c, R32(0x922210u), 0x004A1970);  // 004A196A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004A1970 add esp, 0x04
    if (c.eax == 0) goto loc_004A19BA;  // 004A1975 jz 0x004A19BA
    c.esi = R32(0x921D04u);  // 004A1977 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A197D mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A1983 add esi, 0x8C8
    if (c.eax <= c.edi) {  // 004A198B jnbe 0x004A1998
        Push(c, 0x7u);  // 004A198D push 0x07
        Push(c, 0x4u);  // 004A198F push 0x04
        c.ecx = c.esi;  // 004A1991 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A1998);  // 004A1993 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A1998 mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 004A199A mov edx, [eax+0x0C]
    Push(c, c.ecx);  // 004A199D push ecx
    c.ecx = c.esp;  // 004A199E mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A19A0 mov [esp+0x1C], esp
    Push(c, 0x1BC150u);  // 004A19A4 push 0x1BC150
    Push(c, c.ebx);  // 004A19A9 push ebx
    Push(c, c.ebx);  // 004A19AA push ebx
    c.eax = c.eax + 0xCu;  // 004A19AB add eax, 0x0C
    Push(c, c.ebx);  // 004A19AE push ebx
    Push(c, c.ebx);  // 004A19AF push ebx
    W32(c.ecx, c.edx);  // 004A19B0 mov [ecx], edx
    CallAt(c, 0x0011B4D0, 0x004A19B7);  // 004A19B2 call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 004A19B7 add esp, 0x18
loc_004A19BA:
    c.eax = 0xD786B4Cu;  // 004A19BA mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A19BF push eax
    Push(c, c.ecx);  // 004A19C0 push ecx
    c.ecx = c.esp;  // 004A19C1 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A19C3 mov [esp+0x20], esp
    Push(c, 0x7FBF9Cu);  // 004A19C7 push 0x7FBF9C
    CallAt(c, 0x0011EB50, 0x004A19D1);  // 004A19CC call 0x0011EB50
    CallAt(c, 0x00474980, 0x004A19D6);  // 004A19D1 call 0x00474980
    c.esp = c.esp + 0x4u;  // 004A19D6 add esp, 0x04
    c.eax = c.esp;  // 004A19D9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A19DB mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004A19DF push ecx
    W32(c.eax, c.edi);  // 004A19E0 mov [eax], edi
    c.eax = c.esp;  // 004A19E2 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A19E4 mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 004A19E8 mov [eax], ebp
    c.eax = 0xD786B4Cu;  // 004A19EA mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A19EF push eax
    Push(c, c.ecx);  // 004A19F0 push ecx
    c.ecx = c.esp;  // 004A19F1 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004A19F3 mov [esp+0x28], esp
    Push(c, 0x7FBF88u);  // 004A19F7 push 0x7FBF88
    CallAt(c, 0x0011EB50, 0x004A1A01);  // 004A19FC call 0x0011EB50
    CallAt(c, 0x0047DC10, 0x004A1A06);  // 004A1A01 call 0x0047DC10
    c.eax = R32(0x921D04u);  // 004A1A06 mov eax, [0x00921D04]
    W32(c.eax + 0x858u, c.ebp);  // 004A1A0B mov [eax+0x858], ebp
    c.ecx = R32(0x921D04u);  // 004A1A11 mov ecx, [0x00921D04]
    W32(c.ecx + 0x890u, c.edi);  // 004A1A17 mov [ecx+0x890], edi
    c.edx = R32(0x921D04u);  // 004A1A1D mov edx, [0x00921D04]
    W32(c.edx + 0x8B0u, 0x5u);  // 004A1A23 mov dword ptr [edx+0x8B0], 0x05
    c.eax = R32(0x921D04u);  // 004A1A2D mov eax, [0x00921D04]
    W32(c.eax + 0x900u, 0x8u);  // 004A1A32 mov dword ptr [eax+0x900], 0x08
    c.ecx = R32(0x921D04u);  // 004A1A3C mov ecx, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 004A1A42 add esp, 0x10
    c.eax = 0xD786B4Cu;  // 004A1A45 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A1A4A push eax
    Push(c, c.ecx);  // 004A1A4B push ecx
    W32(c.ecx + 0x950u, 0x7u);  // 004A1A4C mov dword ptr [ecx+0x950], 0x07
    c.ecx = c.esp;  // 004A1A56 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A1A58 mov [esp+0x20], esp
    Push(c, 0x7FBF74u);  // 004A1A5C push 0x7FBF74
    CallAt(c, 0x0011EB50, 0x004A1A66);  // 004A1A61 call 0x0011EB50
    CallAt(c, 0x00489EC0, 0x004A1A6B);  // 004A1A66 call 0x00489EC0
    c.esp = c.esp + 0x8u;  // 004A1A6B add esp, 0x08
    Push(c, 0x7FBF54u);  // 004A1A6E push 0x7FBF54
    c.ecx = c.esp + 0x14u;  // 004A1A73 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A1A7C);  // 004A1A77 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A1A7C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A1A81 push eax
    Push(c, c.ecx);  // 004A1A82 push ecx
    W32(c.esp + 0x20u, c.esp);  // 004A1A83 mov [esp+0x20], esp
    c.esi = c.esp;  // 004A1A87 mov esi, esp
    Push(c, c.ebx);  // 004A1A89 push ebx
    Push(c, c.ebx);  // 004A1A8A push ebx
    Push(c, c.ebx);  // 004A1A8B push ebx
    c.edx = c.esp + 0x24u;  // 004A1A8C lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A1A90 push 0xD786B4C
    Push(c, c.edx);  // 004A1A95 push edx
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 004A1A96 mov byte ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9221C4u), 0x004A1AA1);  // 004A1A9B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A1AA1 add esp, 0x14
    W32(c.esi, c.eax);  // 004A1AA4 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A1AAB);  // 004A1AA6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A1AAB add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A1AAE lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1AB2 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1ABB);  // 004A1AB6 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004A1ABB push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A1AC0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A1AC9);  // 004A1AC4 call 0x0011EB50
    Push(c, 0x7FBF34u);  // 004A1AC9 push 0x7FBF34
    c.ecx = c.esp + 0x18u;  // 004A1ACE lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 004A1AD2 mov byte ptr [esp+0x40], 0x08
    CallAt(c, 0x0011EB50, 0x004A1ADC);  // 004A1AD7 call 0x0011EB50
    Push(c, c.ebx);  // 004A1ADC push ebx
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 004A1ADD mov byte ptr [esp+0x40], 0x09
    Push(c, c.ebx);  // 004A1AE2 push ebx
    c.eax = c.esp + 0x20u;  // 004A1AE3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A1AE7 push eax
    c.ecx = c.esp + 0x20u;  // 004A1AE8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A1AEC push ecx
    CallAt(c, R32(0x9221CCu), 0x004A1AF3);  // 004A1AED call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A1AF3 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 004A1AF9 mov [esp+0x10], eax
    if (ua == ub) {  // 004A1AFD jnz 0x004A1B03
        W32(c.esp + 0x10u, c.ebx);  // 004A1AFF mov [esp+0x10], ebx
    }
    c.esi = R32(0x921D04u);  // 004A1B03 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A1B09 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A1B0F add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 004A1B17 jnbe 0x004A1B24
        Push(c, 0x4u);  // 004A1B19 push 0x04
        Push(c, 0x1u);  // 004A1B1B push 0x01
        c.ecx = c.esi;  // 004A1B1D mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A1B24);  // 004A1B1F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A1B24 mov eax, [esi]
    c.eax = R32(c.eax);  // 004A1B26 mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 004A1B28 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A1B2C push edx
    Push(c, c.eax);  // 004A1B2D push eax
    CallAt(c, R32(0x922688u), 0x004A1B34);  // 004A1B2E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A1B34 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004A1B37 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x8u));  // 004A1B3B mov byte ptr [esp+0x3C], 0x08
    CallAt(c, 0x0011D640, 0x004A1B45);  // 004A1B40 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A1B45 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1B49 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1B52);  // 004A1B4D call 0x0011D640
    Push(c, c.ecx);  // 004A1B52 push ecx
    c.ecx = c.esp;  // 004A1B53 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A1B55 mov [esp+0x1C], esp
    Push(c, 0x7FBF18u);  // 004A1B59 push 0x7FBF18
    CallAt(c, 0x0011EB50, 0x004A1B63);  // 004A1B5E call 0x0011EB50
    Push(c, c.ecx);  // 004A1B63 push ecx
    c.ecx = R32(0x921D04u);  // 004A1B64 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 004A1B6A mov edx, [ecx+0x850]
    c.eax = c.esp;  // 004A1B70 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A1B72 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 004A1B76 mov [eax], edx
    CallAt(c, 0x00474FA0, 0x004A1B7D);  // 004A1B78 call 0x00474FA0
    c.esp = c.esp + 0x8u;  // 004A1B7D add esp, 0x08
    Push(c, 0x7FBEF8u);  // 004A1B80 push 0x7FBEF8
    c.ecx = c.esp + 0x1Cu;  // 004A1B85 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A1B8E);  // 004A1B89 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A1B8E mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A1B93 push eax
    Push(c, c.ecx);  // 004A1B94 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004A1B95 mov [esp+0x1C], esp
    c.esi = c.esp;  // 004A1B99 mov esi, esp
    Push(c, c.ebx);  // 004A1B9B push ebx
    Push(c, c.ebx);  // 004A1B9C push ebx
    Push(c, c.ebx);  // 004A1B9D push ebx
    c.eax = c.esp + 0x2Cu;  // 004A1B9E lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A1BA2 push 0xD786B4C
    Push(c, c.eax);  // 004A1BA7 push eax
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 004A1BA8 mov byte ptr [esp+0x58], 0x0A
    CallAt(c, R32(0x9221C4u), 0x004A1BB3);  // 004A1BAD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A1BB3 add esp, 0x14
    W32(c.esi, c.eax);  // 004A1BB6 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A1BBD);  // 004A1BB8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A1BBD add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A1BC0 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1BC4 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1BCD);  // 004A1BC8 call 0x0011D640
    Push(c, 0x7FB174u);  // 004A1BCD push 0x7FB174
    c.ecx = c.esp + 0x1Cu;  // 004A1BD2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A1BDB);  // 004A1BD6 call 0x0011EB50
    Push(c, c.ecx);  // 004A1BDB push ecx
    W32(c.esp + 0x18u, c.esp);  // 004A1BDC mov [esp+0x18], esp
    c.esi = c.esp;  // 004A1BE0 mov esi, esp
    Push(c, c.ebx);  // 004A1BE2 push ebx
    Push(c, c.ebx);  // 004A1BE3 push ebx
    Push(c, c.ebx);  // 004A1BE4 push ebx
    c.ecx = c.esp + 0x28u;  // 004A1BE5 lea ecx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004A1BE9 push 0xD786B4C
    Push(c, c.ecx);  // 004A1BEE push ecx
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 004A1BEF mov byte ptr [esp+0x54], 0x0B
    CallAt(c, R32(0x9221C4u), 0x004A1BFA);  // 004A1BF4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A1BFA add esp, 0x14
    W32(c.esi, c.eax);  // 004A1BFD mov [esi], eax
    CallAt(c, 0x004910B0, 0x004A1C04);  // 004A1BFF call 0x004910B0
    c.esp = c.esp + 0x4u;  // 004A1C04 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004A1C07 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1C0B mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1C14);  // 004A1C0F call 0x0011D640
    Push(c, 0x7FB128u);  // 004A1C14 push 0x7FB128
    c.ecx = c.esp + 0x1Cu;  // 004A1C19 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A1C22);  // 004A1C1D call 0x0011EB50
    Push(c, c.ecx);  // 004A1C22 push ecx
    W32(c.esp + 0x18u, c.esp);  // 004A1C23 mov [esp+0x18], esp
    c.esi = c.esp;  // 004A1C27 mov esi, esp
    W8(c.esp + 0x40u, uint8_t(0xCu));  // 004A1C29 mov byte ptr [esp+0x40], 0x0C
    Push(c, c.ebx);  // 004A1C2E push ebx
    Push(c, c.ebx);  // 004A1C2F push ebx
    Push(c, c.ebx);  // 004A1C30 push ebx
    c.edx = c.esp + 0x28u;  // 004A1C31 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004A1C35 push 0xD786B4C
    Push(c, c.edx);  // 004A1C3A push edx
    CallAt(c, R32(0x9221C4u), 0x004A1C41);  // 004A1C3B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A1C41 add esp, 0x14
    W32(c.esi, c.eax);  // 004A1C44 mov [esi], eax
    CallAt(c, 0x004910B0, 0x004A1C4B);  // 004A1C46 call 0x004910B0
    c.esp = c.esp + 0x4u;  // 004A1C4B add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004A1C4E lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1C52 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1C5B);  // 004A1C56 call 0x0011D640
    Push(c, 0x7F95E4u);  // 004A1C5B push 0x7F95E4
    c.ecx = c.esp + 0x1Cu;  // 004A1C60 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A1C69);  // 004A1C64 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 004A1C69 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004A1C6D push eax
    W8(c.esp + 0x40u, uint8_t(0xDu));  // 004A1C6E mov byte ptr [esp+0x40], 0x0D
    CallAt(c, R32(0x922494u), 0x004A1C79);  // 004A1C73 call [0x00922494]
    Push(c, 0xBF800000u);  // 004A1C79 push 0xBF800000
    Push(c, c.eax);  // 004A1C7E push eax
    CallAt(c, R32(0x9224A4u), 0x004A1C85);  // 004A1C7F call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A1C85 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004A1C88 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1C8C mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1C95);  // 004A1C90 call 0x0011D640
    Push(c, 0x7F95F4u);  // 004A1C95 push 0x7F95F4
    c.ecx = c.esp + 0x1Cu;  // 004A1C9A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A1CA3);  // 004A1C9E call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 004A1CA3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A1CA7 push ecx
    W8(c.esp + 0x40u, uint8_t(0xEu));  // 004A1CA8 mov byte ptr [esp+0x40], 0x0E
    CallAt(c, R32(0x922494u), 0x004A1CB3);  // 004A1CAD call [0x00922494]
    Push(c, 0xBF800000u);  // 004A1CB3 push 0xBF800000
    Push(c, c.eax);  // 004A1CB8 push eax
    CallAt(c, R32(0x9224A4u), 0x004A1CBF);  // 004A1CB9 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A1CBF add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 004A1CC2 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1CC6 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1CCF);  // 004A1CCA call 0x0011D640
    Push(c, 0x7FBEECu);  // 004A1CCF push 0x7FBEEC
    c.ecx = c.esp + 0x1Cu;  // 004A1CD4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A1CDD);  // 004A1CD8 call 0x0011EB50
    Push(c, c.ebx);  // 004A1CDD push ebx
    Push(c, c.ebx);  // 004A1CDE push ebx
    Push(c, c.ebx);  // 004A1CDF push ebx
    c.edx = c.esp + 0x24u;  // 004A1CE0 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A1CE4 push 0xD786B4C
    Push(c, c.edx);  // 004A1CE9 push edx
    W8(c.esp + 0x50u, uint8_t(0xFu));  // 004A1CEA mov byte ptr [esp+0x50], 0x0F
    CallAt(c, R32(0x9221C4u), 0x004A1CF5);  // 004A1CEF call [0x009221C4]
    Push(c, c.eax);  // 004A1CF5 push eax
    CallAt(c, R32(0x922540u), 0x004A1CFC);  // 004A1CF6 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 004A1CFC add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 004A1CFF lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1D03 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1D0C);  // 004A1D07 call 0x0011D640
    Push(c, 0x7FBEE0u);  // 004A1D0C push 0x7FBEE0
    c.ecx = c.esp + 0x1Cu;  // 004A1D11 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A1D1A);  // 004A1D15 call 0x0011EB50
    Push(c, c.ebx);  // 004A1D1A push ebx
    Push(c, c.ebx);  // 004A1D1B push ebx
    Push(c, c.ebx);  // 004A1D1C push ebx
    c.eax = c.esp + 0x24u;  // 004A1D1D lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A1D21 push 0xD786B4C
    Push(c, c.eax);  // 004A1D26 push eax
    W8(c.esp + 0x50u, uint8_t(0x10u));  // 004A1D27 mov byte ptr [esp+0x50], 0x10
    CallAt(c, R32(0x9221C4u), 0x004A1D32);  // 004A1D2C call [0x009221C4]
    Push(c, c.eax);  // 004A1D32 push eax
    CallAt(c, R32(0x922540u), 0x004A1D39);  // 004A1D33 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 004A1D39 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 004A1D3C lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1D40 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1D49);  // 004A1D44 call 0x0011D640
    c.ecx = R32(0x921D04u);  // 004A1D49 mov ecx, [0x00921D04]
    W32(c.ecx + 0x950u, c.edi);  // 004A1D4F mov [ecx+0x950], edi
    Push(c, 0x82DDA8u);  // 004A1D55 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A1D5A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A1D63);  // 004A1D5E call 0x0011EB50
    Push(c, 0x7FBEC0u);  // 004A1D63 push 0x7FBEC0
    c.ecx = c.esp + 0x18u;  // 004A1D68 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x11u));  // 004A1D6C mov byte ptr [esp+0x40], 0x11
    CallAt(c, 0x0011EB50, 0x004A1D76);  // 004A1D71 call 0x0011EB50
    Push(c, c.ebx);  // 004A1D76 push ebx
    Push(c, c.ebx);  // 004A1D77 push ebx
    c.edx = c.esp + 0x18u;  // 004A1D78 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A1D7C push edx
    c.eax = c.esp + 0x20u;  // 004A1D7D lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A1D81 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x12u));  // 004A1D82 mov byte ptr [esp+0x4C], 0x12
    CallAt(c, R32(0x9221CCu), 0x004A1D8D);  // 004A1D87 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A1D8D add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 004A1D93 mov [esp+0x18], eax
    if (ua == ub) {  // 004A1D97 jnz 0x004A1D9D
        W32(c.esp + 0x18u, c.ebx);  // 004A1D99 mov [esp+0x18], ebx
    }
    c.esi = R32(0x921D04u);  // 004A1D9D mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A1DA3 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A1DA9 add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 004A1DB1 jnbe 0x004A1DBE
        Push(c, 0x4u);  // 004A1DB3 push 0x04
        Push(c, 0x1u);  // 004A1DB5 push 0x01
        c.ecx = c.esi;  // 004A1DB7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A1DBE);  // 004A1DB9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A1DBE mov esi, [esi]
    c.eax = R32(c.esi);  // 004A1DC0 mov eax, [esi]
    c.ecx = c.esp + 0x18u;  // 004A1DC2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A1DC6 push ecx
    Push(c, c.eax);  // 004A1DC7 push eax
    CallAt(c, R32(0x922688u), 0x004A1DCE);  // 004A1DC8 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A1DCE add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004A1DD1 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x11u));  // 004A1DD5 mov byte ptr [esp+0x3C], 0x11
    CallAt(c, 0x0011D640, 0x004A1DDF);  // 004A1DDA call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A1DDF lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1DE3 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1DEC);  // 004A1DE7 call 0x0011D640
    Push(c, c.ecx);  // 004A1DEC push ecx
    c.ecx = c.esp;  // 004A1DED mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A1DEF mov [esp+0x1C], esp
    Push(c, 0x7FBE98u);  // 004A1DF3 push 0x7FBE98
    CallAt(c, 0x0011EB50, 0x004A1DFD);  // 004A1DF8 call 0x0011EB50
    Push(c, c.ecx);  // 004A1DFD push ecx
    c.ecx = c.esp;  // 004A1DFE mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A1E00 mov [esp+0x1C], esp
    Push(c, 0x7FBE70u);  // 004A1E04 push 0x7FBE70
    W8(c.esp + 0x48u, uint8_t(0x13u));  // 004A1E09 mov byte ptr [esp+0x48], 0x13
    CallAt(c, 0x0011EB50, 0x004A1E13);  // 004A1E0E call 0x0011EB50
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 004A1E13 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x00470E20, 0x004A1E1C);  // 004A1E17 call 0x00470E20
    c.esp = c.esp + 0x8u;  // 004A1E1C add esp, 0x08
    Push(c, 0x7FBE58u);  // 004A1E1F push 0x7FBE58
    c.ecx = c.esp + 0x1Cu;  // 004A1E24 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A1E2D);  // 004A1E28 call 0x0011EB50
    Push(c, c.ebx);  // 004A1E2D push ebx
    Push(c, c.ebx);  // 004A1E2E push ebx
    Push(c, c.ebx);  // 004A1E2F push ebx
    c.edx = c.esp + 0x24u;  // 004A1E30 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A1E34 push 0xD786B4C
    Push(c, c.edx);  // 004A1E39 push edx
    W8(c.esp + 0x50u, uint8_t(0x14u));  // 004A1E3A mov byte ptr [esp+0x50], 0x14
    CallAt(c, R32(0x9221C4u), 0x004A1E45);  // 004A1E3F call [0x009221C4]
    Push(c, c.eax);  // 004A1E45 push eax
    CallAt(c, R32(0x922540u), 0x004A1E4C);  // 004A1E46 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 004A1E4C add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 004A1E4F lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1E53 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1E5C);  // 004A1E57 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A1E5C mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004A1E63 jz 0x004A1E6A
        c.eax = c.eax + 0x4u;  // 004A1E65 add eax, 0x04
        goto loc_004A1E6C;  // 004A1E68 jmp 0x004A1E6C
    }
    c.eax = 0u;  // 004A1E6A xor eax, eax
loc_004A1E6C:
    c.esi = R32(c.eax);  // 004A1E6C mov esi, [eax]
    Push(c, 0xCu);  // 004A1E6E push 0x0C
    CallAt(c, R32(0x922928u), 0x004A1E76);  // 004A1E70 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A1E76 add esp, 0x04
    if (c.eax != c.ebx) {  // 004A1E7B jz 0x004A1E8F
        W32(c.eax, 0x7F5BA0u);  // 004A1E7D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x46B110u);  // 004A1E83 mov dword ptr [eax+0x04], 0x46B110
        W32(c.eax + 0x8u, c.esi);  // 004A1E8A mov [eax+0x08], esi
        goto loc_004A1E91;  // 004A1E8D jmp 0x004A1E91
    }
    c.eax = 0u;  // 004A1E8F xor eax, eax
loc_004A1E91:
    Push(c, c.ebx);  // 004A1E91 push ebx
    Push(c, c.eax);  // 004A1E92 push eax
    Push(c, c.esi);  // 004A1E93 push esi
    Push(c, c.ebx);  // 004A1E94 push ebx
    Push(c, c.ebx);  // 004A1E95 push ebx
    Push(c, c.ebx);  // 004A1E96 push ebx
    CallAt(c, R32(0x92216Cu), 0x004A1E9D);  // 004A1E97 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004A1E9D mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004A1EA2 add esp, 0x18
    if (c.eax != c.ebx) {  // 004A1EA7 jz 0x004A1EAE
        c.ecx = c.eax + 0x4u;  // 004A1EA9 lea ecx, [eax+0x04]
        goto loc_004A1EB0;  // 004A1EAC jmp 0x004A1EB0
    }
    c.ecx = 0u;  // 004A1EAE xor ecx, ecx
loc_004A1EB0:
    c.eax = 0x65F03996u;  // 004A1EB0 mov eax, 0x65F03996
    Push(c, c.eax);  // 004A1EB5 push eax
    Push(c, c.ecx);  // 004A1EB6 push ecx
    c.ecx = R32(c.ecx);  // 004A1EB7 mov ecx, [ecx]
    c.eax = c.esp;  // 004A1EB9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A1EBB mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004A1EBF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004A1EC6);  // 004A1EC1 call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 004A1EC6 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004A1ED0);  // 004A1ECB call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 004A1ED0 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 004A1ED3 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A1ED8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A1EE1);  // 004A1EDC call 0x0011EB50
    Push(c, 0x7FBE38u);  // 004A1EE1 push 0x7FBE38
    c.ecx = c.esp + 0x18u;  // 004A1EE6 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x15u));  // 004A1EEA mov byte ptr [esp+0x40], 0x15
    CallAt(c, 0x0011EB50, 0x004A1EF4);  // 004A1EEF call 0x0011EB50
    Push(c, c.ebx);  // 004A1EF4 push ebx
    Push(c, c.ebx);  // 004A1EF5 push ebx
    c.edx = c.esp + 0x18u;  // 004A1EF6 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A1EFA push edx
    c.eax = c.esp + 0x20u;  // 004A1EFB lea eax, [esp+0x20]
    Push(c, c.eax);  // 004A1EFF push eax
    W8(c.esp + 0x4Cu, uint8_t(0x16u));  // 004A1F00 mov byte ptr [esp+0x4C], 0x16
    CallAt(c, R32(0x9221CCu), 0x004A1F0B);  // 004A1F05 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A1F0B add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 004A1F11 mov [esp+0x18], eax
    if (ua == ub) {  // 004A1F15 jnz 0x004A1F1B
        W32(c.esp + 0x18u, c.ebx);  // 004A1F17 mov [esp+0x18], ebx
    }
    c.esi = R32(0x921D04u);  // 004A1F1B mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A1F21 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A1F27 add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 004A1F2F jnbe 0x004A1F3C
        Push(c, 0x4u);  // 004A1F31 push 0x04
        Push(c, 0x1u);  // 004A1F33 push 0x01
        c.ecx = c.esi;  // 004A1F35 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A1F3C);  // 004A1F37 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A1F3C mov eax, [esi]
    c.eax = R32(c.eax);  // 004A1F3E mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 004A1F40 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A1F44 push ecx
    Push(c, c.eax);  // 004A1F45 push eax
    CallAt(c, R32(0x922688u), 0x004A1F4C);  // 004A1F46 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A1F4C add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004A1F4F lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x15u));  // 004A1F53 mov byte ptr [esp+0x3C], 0x15
    CallAt(c, 0x0011D640, 0x004A1F5D);  // 004A1F58 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A1F5D lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1F61 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1F6A);  // 004A1F65 call 0x0011D640
    c.eax = 0xD786B4Cu;  // 004A1F6A mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A1F6F push eax
    Push(c, c.ecx);  // 004A1F70 push ecx
    c.ecx = c.esp;  // 004A1F71 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A1F73 mov [esp+0x20], esp
    Push(c, 0x7FBE24u);  // 004A1F77 push 0x7FBE24
    CallAt(c, 0x0011EB50, 0x004A1F81);  // 004A1F7C call 0x0011EB50
    CallAt(c, 0x00474830, 0x004A1F86);  // 004A1F81 call 0x00474830
    c.esp = c.esp + 0x8u;  // 004A1F86 add esp, 0x08
    Push(c, 0x7FBDF4u);  // 004A1F89 push 0x7FBDF4
    c.ecx = c.esp + 0x1Cu;  // 004A1F8E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A1F97);  // 004A1F92 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A1F97 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A1F9C push eax
    Push(c, c.ecx);  // 004A1F9D push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004A1F9E mov [esp+0x1C], esp
    c.esi = c.esp;  // 004A1FA2 mov esi, esp
    Push(c, c.ebx);  // 004A1FA4 push ebx
    Push(c, c.ebx);  // 004A1FA5 push ebx
    Push(c, c.ebx);  // 004A1FA6 push ebx
    c.edx = c.esp + 0x2Cu;  // 004A1FA7 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A1FAB push 0xD786B4C
    Push(c, c.edx);  // 004A1FB0 push edx
    W8(c.esp + 0x58u, uint8_t(0x17u));  // 004A1FB1 mov byte ptr [esp+0x58], 0x17
    CallAt(c, R32(0x9221C4u), 0x004A1FBC);  // 004A1FB6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A1FBC add esp, 0x14
    W32(c.esi, c.eax);  // 004A1FBF mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A1FC6);  // 004A1FC1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A1FC6 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A1FC9 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A1FCD mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A1FD6);  // 004A1FD1 call 0x0011D640
    CallAt(c, 0x001A4540, 0x004A1FDB);  // 004A1FD6 call 0x001A4540
    c.eax = R32(0x921D04u);  // 004A1FDB mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004A1FE2 jz 0x004A1FE9
        c.eax = c.eax + 0x4u;  // 004A1FE4 add eax, 0x04
        goto loc_004A1FEB;  // 004A1FE7 jmp 0x004A1FEB
    }
    c.eax = 0u;  // 004A1FE9 xor eax, eax
loc_004A1FEB:
    c.eax = R32(c.eax);  // 004A1FEB mov eax, [eax]
    Push(c, 0x1E974870u);  // 004A1FED push 0x1E974870
    Push(c, c.eax);  // 004A1FF2 push eax
    CallAt(c, R32(0x9221A4u), 0x004A1FF9);  // 004A1FF3 call [0x009221A4]
    Push(c, c.ebx);  // 004A1FF9 push ebx
    CallAt(c, 0x0011E540, 0x004A1FFF);  // 004A1FFA call 0x0011E540
    c.eax = R32(0x921D04u);  // 004A1FFF mov eax, [0x00921D04]
    c.ecx = R32(0x922E84u);  // 004A2004 mov ecx, [0x00922E84]
    c.esp = c.esp + 0x8u;  // 004A200A add esp, 0x08
    W32(c.eax + 0x94Cu, c.ecx);  // 004A200D mov [eax+0x94C], ecx
    c.eax = c.esp;  // 004A2013 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A2015 mov [esp+0x1C], esp
    W8(c.eax, uint8_t(0x1u));  // 004A2019 mov byte ptr [eax], 0x01
    CallAt(c, 0x004753A0, 0x004A2021);  // 004A201C call 0x004753A0
    c.edx = R32(0x921D04u);  // 004A2021 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x8D0u);  // 004A2027 mov eax, [edx+0x8D0]
    c.ecx = 0u;  // 004A202D xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004A202F add esp, 0x04
    c.esi = 0u;  // 004A2032 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004A2036 setnle cl
    c.eax = c.ecx;  // 004A2039 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004A216E;  // 004A203D jz 0x004A216E
    goto loc_004A2050;  // 004A2043 jmp 0x004A2050
loc_004A2050:
    Push(c, 0x82DDA8u);  // 004A2050 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A2055 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A205E);  // 004A2059 call 0x0011EB50
    Push(c, c.esi);  // 004A205E push esi
    c.edx = c.esp + 0x14u;  // 004A205F lea edx, [esp+0x14]
    Push(c, 0x7FACE0u);  // 004A2063 push 0x7FACE0
    Push(c, c.edx);  // 004A2068 push edx
    W8(c.esp + 0x48u, uint8_t(0x18u));  // 004A2069 mov byte ptr [esp+0x48], 0x18
    CallAt(c, 0x0011A7D0, 0x004A2073);  // 004A206E call 0x0011A7D0
    Push(c, c.ebx);  // 004A2073 push ebx
    Push(c, c.ebx);  // 004A2074 push ebx
    c.ecx = c.esp + 0x28u;  // 004A2075 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A2079 push ecx
    Push(c, c.eax);  // 004A207A push eax
    W8(c.esp + 0x58u, uint8_t(0x19u));  // 004A207B mov byte ptr [esp+0x58], 0x19
    CallAt(c, R32(0x9221CCu), 0x004A2086);  // 004A2080 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 004A2086 add esp, 0x1C
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x18u, c.eax);  // 004A208C mov [esp+0x18], eax
    if (ua == ub) {  // 004A2090 jnz 0x004A2096
        W32(c.esp + 0x18u, c.ebx);  // 004A2092 mov [esp+0x18], ebx
    }
    c.edi = R32(0x921D04u);  // 004A2096 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 004A209C mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004A20A2 add edi, 0x8C8
    if (c.esi >= c.eax) {  // 004A20AA jb 0x004A20BB
        c.edx = c.esi + 0x4u;  // 004A20AC lea edx, [esi+0x04]
        Push(c, c.edx);  // 004A20AF push edx
        c.eax = c.esi + 0x1u;  // 004A20B0 lea eax, [esi+0x01]
        Push(c, c.eax);  // 004A20B3 push eax
        c.ecx = c.edi;  // 004A20B4 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004A20BB);  // 004A20B6 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004A20BB mov eax, [edi]
    c.ebp = c.esi * 4;  // 004A20BD lea ebp, [esi*4]
    c.eax = c.eax + c.ebp;  // 004A20C4 add eax, ebp
    c.eax = R32(c.eax);  // 004A20C6 mov eax, [eax]
    c.ecx = c.esp + 0x18u;  // 004A20C8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A20CC push ecx
    Push(c, c.eax);  // 004A20CD push eax
    CallAt(c, R32(0x922688u), 0x004A20D4);  // 004A20CE call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A20D4 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A20D7 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x18u));  // 004A20DB mov byte ptr [esp+0x3C], 0x18
    CallAt(c, 0x0011D640, 0x004A20E5);  // 004A20E0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A20E5 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A20E9 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A20F2);  // 004A20ED call 0x0011D640
    c.edi = R32(0x921D04u);  // 004A20F2 mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 004A20F8 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004A20FE add edi, 0x8C8
    if (c.esi >= c.eax) {  // 004A2106 jb 0x004A2117
        c.edx = c.esi + 0x4u;  // 004A2108 lea edx, [esi+0x04]
        Push(c, c.edx);  // 004A210B push edx
        c.eax = c.esi + 0x1u;  // 004A210C lea eax, [esi+0x01]
        Push(c, c.eax);  // 004A210F push eax
        c.ecx = c.edi;  // 004A2110 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004A2117);  // 004A2112 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004A2117 mov eax, [edi]
    c.edi = R32(c.eax + c.ebp * 1);  // 004A2119 mov edi, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 004A211C add eax, ebp
    Push(c, 0xCu);  // 004A211E push 0x0C
    CallAt(c, R32(0x922928u), 0x004A2126);  // 004A2120 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A2126 add esp, 0x04
    if (c.eax != c.ebx) {  // 004A212B jz 0x004A213F
        W32(c.eax, 0x7F5BA0u);  // 004A212D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x49C690u);  // 004A2133 mov dword ptr [eax+0x04], 0x49C690
        W32(c.eax + 0x8u, c.edi);  // 004A213A mov [eax+0x08], edi
        goto loc_004A2141;  // 004A213D jmp 0x004A2141
    }
    c.eax = 0u;  // 004A213F xor eax, eax
loc_004A2141:
    Push(c, c.ebx);  // 004A2141 push ebx
    Push(c, c.eax);  // 004A2142 push eax
    Push(c, c.edi);  // 004A2143 push edi
    Push(c, c.ebx);  // 004A2144 push ebx
    Push(c, c.ebx);  // 004A2145 push ebx
    Push(c, c.ebx);  // 004A2146 push ebx
    CallAt(c, R32(0x92216Cu), 0x004A214D);  // 004A2147 call [0x0092216C]
    c.ecx = R32(0x921D04u);  // 004A214D mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x8D0u);  // 004A2153 mov eax, [ecx+0x8D0]
    c.esp = c.esp + 0x18u;  // 004A2159 add esp, 0x18
    c.edx = 0u;  // 004A215C xor edx, edx
    c.esi = c.esi + 1u;  // 004A215E inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004A2161 setl dl
    c.eax = c.edx;  // 004A2164 mov eax, edx
    if (c.eax != c.ebx) goto loc_004A2050;  // 004A2168 jnz 0x004A2050
loc_004A216E:
    Push(c, 0x7FBDD8u);  // 004A216E push 0x7FBDD8
    c.ecx = c.esp + 0x1Cu;  // 004A2173 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A217C);  // 004A2177 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A217C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A2181 push eax
    Push(c, c.ecx);  // 004A2182 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004A2183 mov [esp+0x1C], esp
    c.esi = c.esp;  // 004A2187 mov esi, esp
    Push(c, c.ebx);  // 004A2189 push ebx
    Push(c, c.ebx);  // 004A218A push ebx
    Push(c, c.ebx);  // 004A218B push ebx
    c.eax = c.esp + 0x2Cu;  // 004A218C lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A2190 push 0xD786B4C
    Push(c, c.eax);  // 004A2195 push eax
    W8(c.esp + 0x58u, uint8_t(0x1Au));  // 004A2196 mov byte ptr [esp+0x58], 0x1A
    CallAt(c, R32(0x9221C4u), 0x004A21A1);  // 004A219B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A21A1 add esp, 0x14
    W32(c.esi, c.eax);  // 004A21A4 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A21AB);  // 004A21A6 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A21AB add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A21AE lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 004A21B2 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x004A21BB);  // 004A21B6 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A21BB mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004A21C2 jz 0x004A21C9
        c.eax = c.eax + 0x4u;  // 004A21C4 add eax, 0x04
        goto loc_004A21CB;  // 004A21C7 jmp 0x004A21CB
    }
    c.eax = 0u;  // 004A21C9 xor eax, eax
loc_004A21CB:
    c.esi = R32(c.eax);  // 004A21CB mov esi, [eax]
    Push(c, 0xCu);  // 004A21CD push 0x0C
    CallAt(c, R32(0x922928u), 0x004A21D5);  // 004A21CF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A21D5 add esp, 0x04
    if (c.eax != c.ebx) {  // 004A21DA jz 0x004A21EE
        W32(c.eax, 0x7F5BA0u);  // 004A21DC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x490000u);  // 004A21E2 mov dword ptr [eax+0x04], 0x490000
        W32(c.eax + 0x8u, c.esi);  // 004A21E9 mov [eax+0x08], esi
        goto loc_004A21F0;  // 004A21EC jmp 0x004A21F0
    }
    c.eax = 0u;  // 004A21EE xor eax, eax
loc_004A21F0:
    Push(c, c.ebx);  // 004A21F0 push ebx
    Push(c, c.eax);  // 004A21F1 push eax
    Push(c, c.esi);  // 004A21F2 push esi
    Push(c, c.ebx);  // 004A21F3 push ebx
    Push(c, c.ebx);  // 004A21F4 push ebx
    Push(c, c.ebx);  // 004A21F5 push ebx
    CallAt(c, R32(0x92216Cu), 0x004A21FC);  // 004A21F6 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 004A21FC add esp, 0x14
    c.eax = c.esp;  // 004A21FF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A2201 mov [esp+0x1C], esp
    W32(c.eax, 0x1u);  // 004A2205 mov dword ptr [eax], 0x01
    CallAt(c, 0x00479410, 0x004A2210);  // 004A220B call 0x00479410
    c.ecx = R32(c.esp + 0x38u);  // 004A2210 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 004A2214 add esp, 0x04
    c.edi = Pop(c);  // 004A2217 pop edi
    c.esi = Pop(c);  // 004A2218 pop esi
    c.ebp = Pop(c);  // 004A2219 pop ebp
    W32(c.fs_base, c.ecx);  // 004A221A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A2221 pop ebx
    c.esp = c.esp + 0x30u;  // 004A2222 add esp, 0x30
    return Ret(c);  // 004A2225 ret
}

// BroLvl_oran_CheckpointEvent5_WaitOnObjectLoop_4A7B90 (004A7B90): the texts spawner_event5, hawkins, denley, bloomfield, kelly, red_shirt, oran_zone03, oran_zone04, oran_zone07, oran_zone08a, oran_zone08b, oran_zone08c, oran_zone08d, oran_zone06a, oran_zone06b, oran_zone06c, oran_zone06d, oran_zone11, oran_zone09, oran_zone20a, targetname, node_event5_supply_moveup_2_, node_event4_garage_run_2_4, node_event4_garage_run_2_5, event4_convoy_leave_hanger_2_end, convoy2, v_m3a1_halftrack_troop_desert_indoor, tag_passenger2, tag_passenger3, event4_convoy_leave_hanger_3_1_end, door_event7_bunker; calls ScriptString_FromText, ScriptString_Release, BroLvl_oran_MovePlayerViaScriptOrigin, BroLvl_oran_SpawnSquadMember, DynArray_Resize, ScrField_h6067ece3, Scr_WaitOnObject, ScrString_AppendInt, BroLvl_oran_SpawnConvoyVehicle, BroLvl_oran_AttachHalftrackCrew, FUN_0047b180, BroLvl_oran_GetFlakGuns, BroLvl_oran_RotateDoorOpen_WaitTill_490FE0, BroLvl_oran_Event6PlaneCrash, BroLvl_oran_ResetState; the script interface's 0x9221C4, 0x9227FC, 0x922494, 0x9224A4, 0x9224A8, 0x9221CC, 0x922688, 0x922928, 0x92216C, 0x9221D0, 0x922AF8, 0x922AF0, 0x922B90, 0x922558, 0x922A14, 0x922A18, 0x922A1C, 0x922A20; a loop; an SEH frame
void BroLvl_oran_CheckpointEvent5_WaitOnObjectLoop_4A7B90(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004A7B90 push 0xFFFFFFFF
    Push(c, 0x3429F3u);  // 004A7B92 push 0x3429F3
    c.eax = R32(c.fs_base);  // 004A7B97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A7B9D push eax
    W32(c.fs_base, c.esp);  // 004A7B9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004A7BA5 sub esp, 0x18
    Push(c, c.ebx);  // 004A7BA8 push ebx
    Push(c, c.ebp);  // 004A7BA9 push ebp
    Push(c, c.esi);  // 004A7BAA push esi
    Push(c, c.edi);  // 004A7BAB push edi
    Push(c, 0x7F8CA8u);  // 004A7BAC push 0x7F8CA8
    c.ecx = c.esp + 0x14u;  // 004A7BB1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A7BBA);  // 004A7BB5 call 0x0011EB50
    Push(c, 0x0u);  // 004A7BBA push 0x00
    Push(c, 0x0u);  // 004A7BBC push 0x00
    Push(c, 0x0u);  // 004A7BBE push 0x00
    c.eax = c.esp + 0x1Cu;  // 004A7BC0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004A7BC4 push 0xD786B4C
    Push(c, c.eax);  // 004A7BC9 push eax
    W32(c.esp + 0x44u, 0x0u);  // 004A7BCA mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x004A7BD8);  // 004A7BD2 call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 004A7BD8 mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 004A7BDE mov [ecx+0x94C], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 004A7BE4 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004A7BE7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004A7BEA lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A7BEE mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A7BF7);  // 004A7BF2 call 0x0011D640
    LoadSS(c, 0, R32(0x7FC790u));  // 004A7BF7 movss xmm0, dword ptr [0x007FC790]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004A7BFF movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x7FB8A8u));  // 004A7C05 movss xmm0, dword ptr [0x007FB8A8]
    c.eax = R32(c.esp + 0x1Cu);  // 004A7C0D mov eax, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 004A7C11 sub esp, 0x0C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004A7C14 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7FC78Cu));  // 004A7C1A movss xmm0, dword ptr [0x007FC78C]
    c.ecx = R32(c.esp + 0x2Cu);  // 004A7C22 mov ecx, [esp+0x2C]
    c.edx = c.esp;  // 004A7C26 mov edx, esp
    W32(c.edx, c.eax);  // 004A7C28 mov [edx], eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A7C2A movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 004A7C30 mov eax, [esp+0x30]
    W32(c.edx + 0x4u, c.ecx);  // 004A7C34 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 004A7C37 mov [edx+0x08], eax
    CallAt(c, 0x0046A810, 0x004A7C3F);  // 004A7C3A call 0x0046A810
    c.xmm[0] = X86Xmm{};  // 004A7C3F xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7FAD10u));  // 004A7C42 movss xmm1, dword ptr [0x007FAD10]
    c.ecx = R32(0x921D04u);  // 004A7C4A mov ecx, [0x00921D04]
    c.edx = c.esp + 0x28u;  // 004A7C50 lea edx, [esp+0x28]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004A7C54 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 004A7C5A movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A7C60 movss [esp+0x30], xmm0
    c.eax = R32(c.ecx + 0x7F8u);  // 004A7C66 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 004A7C6C push edx
    Push(c, c.eax);  // 004A7C6D push eax
    CallAt(c, R32(0x9227FCu), 0x004A7C74);  // 004A7C6E call [0x009227FC]
    LoadSS(c, 0, R32(0x7FC788u));  // 004A7C74 movss xmm0, dword ptr [0x007FC788]
    c.esp = c.esp + 0x8u;  // 004A7C7C add esp, 0x08
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004A7C7F movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7FC784u));  // 004A7C85 movss xmm0, dword ptr [0x007FC784]
    c.ecx = R32(c.esp + 0x28u);  // 004A7C8D mov ecx, [esp+0x28]
    c.eax = c.esp;  // 004A7C91 mov eax, esp
    W32(c.eax, c.ecx);  // 004A7C93 mov [eax], ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004A7C95 movss [esp+0x2C], xmm0
    c.xmm[0] = X86Xmm{};  // 004A7C9B xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 004A7C9E mov edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A7CA2 movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 004A7CA8 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 004A7CAC push ecx
    W32(c.eax + 0x4u, c.edx);  // 004A7CAD mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004A7CB0 mov [eax+0x08], ecx
    W32(c.esp + 0x28u, c.esp);  // 004A7CB3 mov [esp+0x28], esp
    c.eax = c.esp;  // 004A7CB7 mov eax, esp
    Push(c, c.ecx);  // 004A7CB9 push ecx
    c.ecx = c.esp;  // 004A7CBA mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A7CBC mov [esp+0x2C], esp
    Push(c, 0x7F96D8u);  // 004A7CC0 push 0x7F96D8
    W8(c.eax, uint8_t(0x0u));  // 004A7CC5 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004A7CCD);  // 004A7CC8 call 0x0011EB50
    c.edx = c.esp + 0x2Cu;  // 004A7CCD lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004A7CD1 push edx
    CallAt(c, 0x004706B0, 0x004A7CD7);  // 004A7CD2 call 0x004706B0
    LoadSS(c, 0, R32(0x7FC788u));  // 004A7CD7 movss xmm0, dword ptr [0x007FC788]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004A7CDF movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x7FC780u));  // 004A7CE5 movss xmm0, dword ptr [0x007FC780]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004A7CED movss [esp+0x38], xmm0
    c.xmm[0] = X86Xmm{};  // 004A7CF3 xorps xmm0, xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004A7CF6 movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 004A7CFC mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 004A7D00 mov edx, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 004A7D04 add esp, 0x0C
    c.eax = c.esp;  // 004A7D07 mov eax, esp
    W32(c.eax, c.ecx);  // 004A7D09 mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 004A7D0B mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 004A7D0F push ecx
    W32(c.eax + 0x4u, c.edx);  // 004A7D10 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004A7D13 mov [eax+0x08], ecx
    W32(c.esp + 0x28u, c.esp);  // 004A7D16 mov [esp+0x28], esp
    c.eax = c.esp;  // 004A7D1A mov eax, esp
    Push(c, c.ecx);  // 004A7D1C push ecx
    c.ecx = c.esp;  // 004A7D1D mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A7D1F mov [esp+0x2C], esp
    Push(c, 0x7F96C0u);  // 004A7D23 push 0x7F96C0
    W8(c.eax, uint8_t(0x0u));  // 004A7D28 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004A7D30);  // 004A7D2B call 0x0011EB50
    c.edx = c.esp + 0x2Cu;  // 004A7D30 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004A7D34 push edx
    CallAt(c, 0x004706B0, 0x004A7D3A);  // 004A7D35 call 0x004706B0
    LoadSS(c, 0, R32(0x7FC77Cu));  // 004A7D3A movss xmm0, dword ptr [0x007FC77C]
    c.esp = c.esp + 0xCu;  // 004A7D42 add esp, 0x0C
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004A7D45 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7FC778u));  // 004A7D4B movss xmm0, dword ptr [0x007FC778]
    c.ecx = R32(c.esp + 0x28u);  // 004A7D53 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 004A7D57 mov eax, esp
    W32(c.eax, c.ecx);  // 004A7D59 mov [eax], ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004A7D5B movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7FC78Cu));  // 004A7D61 movss xmm0, dword ptr [0x007FC78C]
    c.edx = R32(c.esp + 0x2Cu);  // 004A7D69 mov edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A7D6D movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 004A7D73 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 004A7D77 push ecx
    W32(c.eax + 0x4u, c.edx);  // 004A7D78 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004A7D7B mov [eax+0x08], ecx
    W32(c.esp + 0x28u, c.esp);  // 004A7D7E mov [esp+0x28], esp
    c.eax = c.esp;  // 004A7D82 mov eax, esp
    Push(c, c.ecx);  // 004A7D84 push ecx
    c.ecx = c.esp;  // 004A7D85 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A7D87 mov [esp+0x2C], esp
    Push(c, 0x7F602Cu);  // 004A7D8B push 0x7F602C
    W8(c.eax, uint8_t(0x0u));  // 004A7D90 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004A7D98);  // 004A7D93 call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 004A7D98 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004A7D9C push edx
    CallAt(c, 0x004706B0, 0x004A7DA2);  // 004A7D9D call 0x004706B0
    c.edi = R32(0x921D04u);  // 004A7DA2 mov edi, [0x00921D04]
    c.edi = c.edi + 0x8C8u;  // 004A7DA8 add edi, 0x8C8
    c.ebp = c.eax;  // 004A7DAE mov ebp, eax
    c.eax = R32(c.edi + 0x8u);  // 004A7DB0 mov eax, [edi+0x08]
    c.esp = c.esp + 0x18u;  // 004A7DB3 add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 004A7DB8 jnbe 0x004A7DC5
        Push(c, 0x4u);  // 004A7DBA push 0x04
        Push(c, 0x1u);  // 004A7DBC push 0x01
        c.ecx = c.edi;  // 004A7DBE mov ecx, edi
        CallAt(c, 0x00015A90, 0x004A7DC5);  // 004A7DC0 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004A7DC5 mov eax, [ebp]
    LoadSS(c, 0, R32(0x7FC77Cu));  // 004A7DC8 movss xmm0, dword ptr [0x007FC77C]
    c.edi = R32(c.edi);  // 004A7DD0 mov edi, [edi]
    c.esp = c.esp - 0xCu;  // 004A7DD2 sub esp, 0x0C
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004A7DD5 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7FC774u));  // 004A7DDB movss xmm0, dword ptr [0x007FC774]
    c.edx = R32(c.esp + 0x28u);  // 004A7DE3 mov edx, [esp+0x28]
    c.ecx = c.esp;  // 004A7DE7 mov ecx, esp
    W32(c.edi, c.eax);  // 004A7DE9 mov [edi], eax
    W32(c.ecx, c.edx);  // 004A7DEB mov [ecx], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004A7DED movss [esp+0x2C], xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 004A7DF3 mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x7FC78Cu));  // 004A7DF7 movss xmm0, dword ptr [0x007FC78C]
    W32(c.ecx + 0x4u, c.eax);  // 004A7DFF mov [ecx+0x04], eax
    Push(c, c.ecx);  // 004A7E02 push ecx
    W32(c.esp + 0x28u, c.esp);  // 004A7E03 mov [esp+0x28], esp
    c.eax = c.esp;  // 004A7E07 mov eax, esp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004A7E09 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 004A7E0F mov edx, [esp+0x34]
    Push(c, c.ecx);  // 004A7E13 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 004A7E14 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 004A7E17 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A7E19 mov [esp+0x2C], esp
    Push(c, 0x7F6024u);  // 004A7E1D push 0x7F6024
    W8(c.eax, uint8_t(0x0u));  // 004A7E22 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004A7E2A);  // 004A7E25 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 004A7E2A lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A7E2E push eax
    CallAt(c, 0x004706B0, 0x004A7E34);  // 004A7E2F call 0x004706B0
    c.edi = R32(0x921D04u);  // 004A7E34 mov edi, [0x00921D04]
    c.edi = c.edi + 0x8C8u;  // 004A7E3A add edi, 0x8C8
    c.ebp = c.eax;  // 004A7E40 mov ebp, eax
    c.eax = R32(c.edi + 0x8u);  // 004A7E42 mov eax, [edi+0x08]
    c.esp = c.esp + 0x18u;  // 004A7E45 add esp, 0x18
    if (c.eax <= 0x1u) {  // 004A7E4B jnbe 0x004A7E58
        Push(c, 0x5u);  // 004A7E4D push 0x05
        Push(c, 0x2u);  // 004A7E4F push 0x02
        c.ecx = c.edi;  // 004A7E51 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004A7E58);  // 004A7E53 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004A7E58 mov eax, [edi]
    c.ecx = R32(c.ebp);  // 004A7E5A mov ecx, [ebp]
    LoadSS(c, 0, R32(0x7FC77Cu));  // 004A7E5D movss xmm0, dword ptr [0x007FC77C]
    c.eax = c.eax + 0x4u;  // 004A7E65 add eax, 0x04
    W32(c.eax, c.ecx);  // 004A7E68 mov [eax], ecx
    c.esp = c.esp - 0xCu;  // 004A7E6A sub esp, 0x0C
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004A7E6D movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7FC770u));  // 004A7E73 movss xmm0, dword ptr [0x007FC770]
    c.eax = R32(c.esp + 0x28u);  // 004A7E7B mov eax, [esp+0x28]
    c.edx = c.esp;  // 004A7E7F mov edx, esp
    W32(c.edx, c.eax);  // 004A7E81 mov [edx], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004A7E83 movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 004A7E89 mov ecx, [esp+0x2C]
    LoadSS(c, 0, R32(0x7FC78Cu));  // 004A7E8D movss xmm0, dword ptr [0x007FC78C]
    Push(c, c.ecx);  // 004A7E95 push ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004A7E96 movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 004A7E9C mov eax, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 004A7EA0 mov [edx+0x04], ecx
    W32(c.esp + 0x28u, c.esp);  // 004A7EA3 mov [esp+0x28], esp
    W32(c.edx + 0x8u, c.eax);  // 004A7EA7 mov [edx+0x08], eax
    c.eax = c.esp;  // 004A7EAA mov eax, esp
    Push(c, c.ecx);  // 004A7EAC push ecx
    c.ecx = c.esp;  // 004A7EAD mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A7EAF mov [esp+0x2C], esp
    Push(c, 0x7F9690u);  // 004A7EB3 push 0x7F9690
    W8(c.eax, uint8_t(0x0u));  // 004A7EB8 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004A7EC0);  // 004A7EBB call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 004A7EC0 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A7EC4 push ecx
    CallAt(c, 0x004706B0, 0x004A7ECA);  // 004A7EC5 call 0x004706B0
    c.edi = R32(0x921D04u);  // 004A7ECA mov edi, [0x00921D04]
    c.edi = c.edi + 0x8C8u;  // 004A7ED0 add edi, 0x8C8
    c.ebp = c.eax;  // 004A7ED6 mov ebp, eax
    c.eax = R32(c.edi + 0x8u);  // 004A7ED8 mov eax, [edi+0x08]
    c.esp = c.esp + 0x18u;  // 004A7EDB add esp, 0x18
    ua = c.eax; ub = 0x2u;
    c.ebx = 0x3u;  // 004A7EE1 mov ebx, 0x03
    if (ua <= ub) {  // 004A7EE6 jnbe 0x004A7EF2
        Push(c, 0x6u);  // 004A7EE8 push 0x06
        Push(c, c.ebx);  // 004A7EEA push ebx
        c.ecx = c.edi;  // 004A7EEB mov ecx, edi
        CallAt(c, 0x00015A90, 0x004A7EF2);  // 004A7EED call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004A7EF2 mov edi, [edi]
    LoadSS(c, 0, R32(0x7FC77Cu));  // 004A7EF4 movss xmm0, dword ptr [0x007FC77C]
    c.edx = R32(c.ebp);  // 004A7EFC mov edx, [ebp]
    c.esp = c.esp - 0xCu;  // 004A7EFF sub esp, 0x0C
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004A7F02 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x7FC76Cu));  // 004A7F08 movss xmm0, dword ptr [0x007FC76C]
    c.ecx = R32(c.esp + 0x28u);  // 004A7F10 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 004A7F14 mov eax, esp
    W32(c.eax, c.ecx);  // 004A7F16 mov [eax], ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004A7F18 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7FC78Cu));  // 004A7F1E movss xmm0, dword ptr [0x007FC78C]
    c.edi = c.edi + 0x8u;  // 004A7F26 add edi, 0x08
    W32(c.edi, c.edx);  // 004A7F29 mov [edi], edx
    c.edx = R32(c.esp + 0x2Cu);  // 004A7F2B mov edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A7F2F movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 004A7F35 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 004A7F39 push ecx
    W32(c.eax + 0x4u, c.edx);  // 004A7F3A mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004A7F3D mov [eax+0x08], ecx
    W32(c.esp + 0x28u, c.esp);  // 004A7F40 mov [esp+0x28], esp
    c.eax = c.esp;  // 004A7F44 mov eax, esp
    Push(c, c.ecx);  // 004A7F46 push ecx
    c.ecx = c.esp;  // 004A7F47 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A7F49 mov [esp+0x2C], esp
    Push(c, 0x7F9690u);  // 004A7F4D push 0x7F9690
    W8(c.eax, uint8_t(0x0u));  // 004A7F52 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004A7F5A);  // 004A7F55 call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 004A7F5A lea edx, [esp+0x28]
    Push(c, c.edx);  // 004A7F5E push edx
    CallAt(c, 0x004706B0, 0x004A7F64);  // 004A7F5F call 0x004706B0
    c.edi = R32(0x921D04u);  // 004A7F64 mov edi, [0x00921D04]
    c.edi = c.edi + 0x8C8u;  // 004A7F6A add edi, 0x8C8
    c.ebp = c.eax;  // 004A7F70 mov ebp, eax
    c.eax = R32(c.edi + 0x8u);  // 004A7F72 mov eax, [edi+0x08]
    c.esp = c.esp + 0x18u;  // 004A7F75 add esp, 0x18
    if (c.eax <= c.ebx) {  // 004A7F7A jnbe 0x004A7F87
        Push(c, 0x7u);  // 004A7F7C push 0x07
        Push(c, 0x4u);  // 004A7F7E push 0x04
        c.ecx = c.edi;  // 004A7F80 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004A7F87);  // 004A7F82 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 004A7F87 mov edi, [edi]
    c.eax = R32(c.ebp);  // 004A7F89 mov eax, [ebp]
    c.edi = c.edi + 0xCu;  // 004A7F8C add edi, 0x0C
    W32(c.edi, c.eax);  // 004A7F8F mov [edi], eax
    c.ecx = R32(0x921D04u);  // 004A7F91 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x8D0u);  // 004A7F97 mov eax, [ecx+0x8D0]
    c.edx = 0u;  // 004A7F9D xor edx, edx
    c.edi = 0u;  // 004A7F9F xor edi, edi
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004A7FA3 setnle dl
    c.eax = c.edx;  // 004A7FA6 mov eax, edx
    if (c.eax == 0) goto loc_004A8010;  // 004A7FAA jz 0x004A8010
    c.esp = c.esp;  // 004A7FAC lea esp, [esp]
loc_004A7FB0:
    c.eax = R32(c.ecx + 0x8D0u);  // 004A7FB0 mov eax, [ecx+0x8D0]
    ua = c.edi; ub = c.eax;
    c.ebp = c.ecx + 0x8C8u;  // 004A7FB8 lea ebp, [ecx+0x8C8]
    if (ua < ub) {  // 004A7FBE jnb 0x004A7FC8
        c.eax = R32(c.ebp);  // 004A7FC0 mov eax, [ebp]
        c.ecx = c.eax + c.edi * 4;  // 004A7FC3 lea ecx, [eax+edi*4]
        goto loc_004A7FDD;  // 004A7FC6 jmp 0x004A7FDD
    }
    c.eax = c.edi + 0x1u;  // 004A7FC8 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 004A7FCB lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004A7FCE push ecx
    Push(c, c.eax);  // 004A7FCF push eax
    c.ecx = c.ebp;  // 004A7FD0 mov ecx, ebp
    CallAt(c, 0x00015A90, 0x004A7FD7);  // 004A7FD2 call 0x00015A90
    c.edx = R32(c.ebp);  // 004A7FD7 mov edx, [ebp]
    c.ecx = c.edx + c.edi * 4;  // 004A7FDA lea ecx, [edx+edi*4]
loc_004A7FDD:
    Push(c, c.ecx);  // 004A7FDD push ecx
    c.ecx = R32(c.ecx);  // 004A7FDE mov ecx, [ecx]
    c.eax = c.esp;  // 004A7FE0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A7FE2 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004A7FE6 mov [eax], ecx
    CallAt(c, 0x00191150, 0x004A7FED);  // 004A7FE8 call 0x00191150
    W32(c.eax, 0x7u);  // 004A7FED mov dword ptr [eax], 0x07
    c.ecx = R32(0x921D04u);  // 004A7FF3 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x8D0u);  // 004A7FF9 mov eax, [ecx+0x8D0]
    c.esp = c.esp + 0x4u;  // 004A7FFF add esp, 0x04
    c.edx = 0u;  // 004A8002 xor edx, edx
    c.edi = c.edi + 1u;  // 004A8004 inc edi
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 004A8007 setl dl
    c.eax = c.edx;  // 004A800A mov eax, edx
    if (c.eax != 0) goto loc_004A7FB0;  // 004A800E jnz 0x004A7FB0
loc_004A8010:
    Push(c, 0x7F9604u);  // 004A8010 push 0x7F9604
    c.ecx = c.esp + 0x14u;  // 004A8015 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A801E);  // 004A8019 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004A801E lea eax, [esp+0x10]
    Push(c, c.eax);  // 004A8022 push eax
    W32(c.esp + 0x34u, 0x1u);  // 004A8023 mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x922494u), 0x004A8031);  // 004A802B call [0x00922494]
    Push(c, 0xBF800000u);  // 004A8031 push 0xBF800000
    Push(c, c.eax);  // 004A8036 push eax
    CallAt(c, R32(0x9224A4u), 0x004A803D);  // 004A8037 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A803D add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A8040 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A8044 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A804D);  // 004A8048 call 0x0011D640
    Push(c, 0x7F9610u);  // 004A804D push 0x7F9610
    c.ecx = c.esp + 0x14u;  // 004A8052 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A805B);  // 004A8056 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004A805B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A805F push ecx
    W32(c.esp + 0x34u, 0x2u);  // 004A8060 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x922494u), 0x004A806E);  // 004A8068 call [0x00922494]
    Push(c, 0xBF800000u);  // 004A806E push 0xBF800000
    Push(c, c.eax);  // 004A8073 push eax
    CallAt(c, R32(0x9224A4u), 0x004A807A);  // 004A8074 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A807A add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A807D lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A8081 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A808A);  // 004A8085 call 0x0011D640
    Push(c, 0x7F95B8u);  // 004A808A push 0x7F95B8
    c.ecx = c.esp + 0x14u;  // 004A808F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A8098);  // 004A8093 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 004A8098 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A809C push edx
    W32(c.esp + 0x34u, c.ebx);  // 004A809D mov [esp+0x34], ebx
    CallAt(c, R32(0x922494u), 0x004A80A7);  // 004A80A1 call [0x00922494]
    Push(c, 0xBF800000u);  // 004A80A7 push 0xBF800000
    Push(c, c.eax);  // 004A80AC push eax
    CallAt(c, R32(0x9224A4u), 0x004A80B3);  // 004A80AD call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A80B3 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A80B6 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A80BA mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A80C3);  // 004A80BE call 0x0011D640
    Push(c, 0x7F9578u);  // 004A80C3 push 0x7F9578
    c.ecx = c.esp + 0x14u;  // 004A80C8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A80D1);  // 004A80CC call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004A80D1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004A80D5 push eax
    W32(c.esp + 0x34u, 0x4u);  // 004A80D6 mov dword ptr [esp+0x34], 0x04
    CallAt(c, R32(0x922494u), 0x004A80E4);  // 004A80DE call [0x00922494]
    Push(c, 0xBF800000u);  // 004A80E4 push 0xBF800000
    Push(c, c.eax);  // 004A80E9 push eax
    CallAt(c, R32(0x9224A4u), 0x004A80F0);  // 004A80EA call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A80F0 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A80F3 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A80F7 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A8100);  // 004A80FB call 0x0011D640
    Push(c, 0x7F9598u);  // 004A8100 push 0x7F9598
    c.ecx = c.esp + 0x14u;  // 004A8105 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A810E);  // 004A8109 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004A810E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A8112 push ecx
    W32(c.esp + 0x34u, 0x5u);  // 004A8113 mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x922494u), 0x004A8121);  // 004A811B call [0x00922494]
    Push(c, 0xBF800000u);  // 004A8121 push 0xBF800000
    Push(c, c.eax);  // 004A8126 push eax
    CallAt(c, R32(0x9224A4u), 0x004A812D);  // 004A8127 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A812D add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A8130 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A8134 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A813D);  // 004A8138 call 0x0011D640
    Push(c, 0x7F9588u);  // 004A813D push 0x7F9588
    c.ecx = c.esp + 0x14u;  // 004A8142 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A814B);  // 004A8146 call 0x0011EB50
    W32(c.esp + 0x30u, 0x6u);  // 004A814B mov dword ptr [esp+0x30], 0x06
    c.edx = c.esp + 0x10u;  // 004A8153 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A8157 push edx
    CallAt(c, R32(0x922494u), 0x004A815E);  // 004A8158 call [0x00922494]
    Push(c, 0xBF800000u);  // 004A815E push 0xBF800000
    Push(c, c.eax);  // 004A8163 push eax
    CallAt(c, R32(0x9224A4u), 0x004A816A);  // 004A8164 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A816A add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A816D lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A8171 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A817A);  // 004A8175 call 0x0011D640
    Push(c, 0x7F9520u);  // 004A817A push 0x7F9520
    c.ecx = c.esp + 0x14u;  // 004A817F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A8188);  // 004A8183 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004A8188 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004A818C push eax
    W32(c.esp + 0x34u, 0x7u);  // 004A818D mov dword ptr [esp+0x34], 0x07
    CallAt(c, R32(0x922494u), 0x004A819B);  // 004A8195 call [0x00922494]
    Push(c, 0xBF800000u);  // 004A819B push 0xBF800000
    Push(c, c.eax);  // 004A81A0 push eax
    CallAt(c, R32(0x9224A4u), 0x004A81A7);  // 004A81A1 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A81A7 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A81AA lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A81AE mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A81B7);  // 004A81B2 call 0x0011D640
    Push(c, 0x7F95E4u);  // 004A81B7 push 0x7F95E4
    c.ecx = c.esp + 0x14u;  // 004A81BC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A81C5);  // 004A81C0 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004A81C5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A81C9 push ecx
    W32(c.esp + 0x34u, 0x8u);  // 004A81CA mov dword ptr [esp+0x34], 0x08
    CallAt(c, R32(0x922494u), 0x004A81D8);  // 004A81D2 call [0x00922494]
    Push(c, 0xBF800000u);  // 004A81D8 push 0xBF800000
    Push(c, c.eax);  // 004A81DD push eax
    CallAt(c, R32(0x9224A4u), 0x004A81E4);  // 004A81DE call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A81E4 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A81E7 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A81EB mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A81F4);  // 004A81EF call 0x0011D640
    Push(c, 0x7F95F4u);  // 004A81F4 push 0x7F95F4
    c.ecx = c.esp + 0x14u;  // 004A81F9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A8202);  // 004A81FD call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 004A8202 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A8206 push edx
    W32(c.esp + 0x34u, 0x9u);  // 004A8207 mov dword ptr [esp+0x34], 0x09
    CallAt(c, R32(0x922494u), 0x004A8215);  // 004A820F call [0x00922494]
    Push(c, 0xBF800000u);  // 004A8215 push 0xBF800000
    Push(c, c.eax);  // 004A821A push eax
    CallAt(c, R32(0x9224A4u), 0x004A8221);  // 004A821B call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A8221 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A8224 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A8228 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A8231);  // 004A822C call 0x0011D640
    Push(c, 0x7F95D4u);  // 004A8231 push 0x7F95D4
    c.ecx = c.esp + 0x14u;  // 004A8236 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A823F);  // 004A823A call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004A823F lea eax, [esp+0x10]
    Push(c, c.eax);  // 004A8243 push eax
    W32(c.esp + 0x34u, 0xAu);  // 004A8244 mov dword ptr [esp+0x34], 0x0A
    CallAt(c, R32(0x922494u), 0x004A8252);  // 004A824C call [0x00922494]
    Push(c, 0xBF800000u);  // 004A8252 push 0xBF800000
    Push(c, c.eax);  // 004A8257 push eax
    CallAt(c, R32(0x9224A4u), 0x004A825E);  // 004A8258 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A825E add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A8261 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A8265 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A826E);  // 004A8269 call 0x0011D640
    Push(c, 0x7F95C4u);  // 004A826E push 0x7F95C4
    c.ecx = c.esp + 0x14u;  // 004A8273 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A827C);  // 004A8277 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004A827C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A8280 push ecx
    W32(c.esp + 0x34u, 0xBu);  // 004A8281 mov dword ptr [esp+0x34], 0x0B
    CallAt(c, R32(0x922494u), 0x004A828F);  // 004A8289 call [0x00922494]
    Push(c, 0xBF800000u);  // 004A828F push 0xBF800000
    Push(c, c.eax);  // 004A8294 push eax
    CallAt(c, R32(0x9224A4u), 0x004A829B);  // 004A8295 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A829B add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A829E lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A82A2 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A82AB);  // 004A82A6 call 0x0011D640
    c.edx = R32(0x921D04u);  // 004A82AB mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x988u);  // 004A82B1 mov eax, [edx+0x988]
    Push(c, c.eax);  // 004A82B7 push eax
    CallAt(c, R32(0x9224A8u), 0x004A82BE);  // 004A82B8 call [0x009224A8]
    c.eax = R32(0x921D04u);  // 004A82BE mov eax, [0x00921D04]
    c.edi = R32(c.eax + 0x954u);  // 004A82C3 mov edi, [eax+0x954]
    Push(c, 0x0u);  // 004A82C9 push 0x00
    Push(c, c.edi);  // 004A82CB push edi
    CallAt(c, R32(0x9224A4u), 0x004A82D2);  // 004A82CC call [0x009224A4]
    Push(c, c.edi);  // 004A82D2 push edi
    CallAt(c, 0x0011E780, 0x004A82D8);  // 004A82D3 call 0x0011E780
    c.esp = c.esp + 0x10u;  // 004A82D8 add esp, 0x10
    Push(c, 0x7F94F8u);  // 004A82DB push 0x7F94F8
    c.ecx = c.esp + 0x14u;  // 004A82E0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A82E9);  // 004A82E4 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004A82E9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A82ED push ecx
    W32(c.esp + 0x34u, 0xCu);  // 004A82EE mov dword ptr [esp+0x34], 0x0C
    CallAt(c, R32(0x922494u), 0x004A82FC);  // 004A82F6 call [0x00922494]
    Push(c, 0x0u);  // 004A82FC push 0x00
    Push(c, c.eax);  // 004A82FE push eax
    CallAt(c, R32(0x9224A4u), 0x004A8305);  // 004A82FF call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A8305 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A8308 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A830C mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A8315);  // 004A8310 call 0x0011D640
    Push(c, 0x7F956Cu);  // 004A8315 push 0x7F956C
    c.ecx = c.esp + 0x14u;  // 004A831A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A8323);  // 004A831E call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 004A8323 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004A8327 push edx
    W32(c.esp + 0x34u, 0xDu);  // 004A8328 mov dword ptr [esp+0x34], 0x0D
    CallAt(c, R32(0x922494u), 0x004A8336);  // 004A8330 call [0x00922494]
    Push(c, 0x0u);  // 004A8336 push 0x00
    Push(c, c.eax);  // 004A8338 push eax
    CallAt(c, R32(0x9224A4u), 0x004A833F);  // 004A8339 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A833F add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A8342 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A8346 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A834F);  // 004A834A call 0x0011D640
    Push(c, 0x7F95A8u);  // 004A834F push 0x7F95A8
    c.ecx = c.esp + 0x14u;  // 004A8354 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A835D);  // 004A8358 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004A835D lea eax, [esp+0x10]
    Push(c, c.eax);  // 004A8361 push eax
    W32(c.esp + 0x34u, 0xEu);  // 004A8362 mov dword ptr [esp+0x34], 0x0E
    CallAt(c, R32(0x922494u), 0x004A8370);  // 004A836A call [0x00922494]
    Push(c, 0x0u);  // 004A8370 push 0x00
    Push(c, c.eax);  // 004A8372 push eax
    CallAt(c, R32(0x9224A4u), 0x004A8379);  // 004A8373 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004A8379 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004A837C lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A8380 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A8389);  // 004A8384 call 0x0011D640
    Push(c, 0x7F94F8u);  // 004A8389 push 0x7F94F8
    c.ecx = c.esp + 0x14u;  // 004A838E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A8397);  // 004A8392 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004A8397 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A839B push ecx
    W32(c.esp + 0x34u, 0xFu);  // 004A839C mov dword ptr [esp+0x34], 0x0F
    CallAt(c, R32(0x922494u), 0x004A83AA);  // 004A83A4 call [0x00922494]
    Push(c, c.eax);  // 004A83AA push eax
    CallAt(c, 0x0011E780, 0x004A83B0);  // 004A83AB call 0x0011E780
    c.esp = c.esp + 0x8u;  // 004A83B0 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A83B3 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A83B7 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A83C0);  // 004A83BB call 0x0011D640
    c.edx = R32(0x921D04u);  // 004A83C0 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x8D0u);  // 004A83C6 mov eax, [edx+0x8D0]
    c.ecx = 0u;  // 004A83CC xor ecx, ecx
    c.edi = 0u;  // 004A83CE xor edi, edi
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 004A83D2 setnle cl
    c.eax = c.ecx;  // 004A83D5 mov eax, ecx
    if (c.eax == 0) goto loc_004A84A3;  // 004A83D9 jz 0x004A84A3
    SetLow8(c.ebx, 0x11u);  // 004A83DF mov bl, 0x11
loc_004A83E1:
    Push(c, 0x82DDA8u);  // 004A83E1 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A83E6 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A83EF);  // 004A83EA call 0x0011EB50
    Push(c, c.edi);  // 004A83EF push edi
    c.edx = c.esp + 0x1Cu;  // 004A83F0 lea edx, [esp+0x1C]
    Push(c, 0x7FC74Cu);  // 004A83F4 push 0x7FC74C
    Push(c, c.edx);  // 004A83F9 push edx
    W32(c.esp + 0x3Cu, 0x10u);  // 004A83FA mov dword ptr [esp+0x3C], 0x10
    CallAt(c, 0x0011A7D0, 0x004A8407);  // 004A8402 call 0x0011A7D0
    Push(c, 0x0u);  // 004A8407 push 0x00
    Push(c, 0x0u);  // 004A8409 push 0x00
    c.ecx = c.esp + 0x28u;  // 004A840B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A840F push ecx
    Push(c, c.eax);  // 004A8410 push eax
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 004A8411 mov byte ptr [esp+0x4C], bl
    CallAt(c, R32(0x9221CCu), 0x004A841B);  // 004A8415 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 004A841B add esp, 0x1C
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.eax);  // 004A8420 mov [esp+0x10], eax
    if (ua == ub) {  // 004A8424 jnz 0x004A842E
        W32(c.esp + 0x10u, 0x0u);  // 004A8426 mov dword ptr [esp+0x10], 0x00
    }
    c.ebp = R32(0x921D04u);  // 004A842E mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x8D0u);  // 004A8434 mov eax, [ebp+0x8D0]
    c.ebp = c.ebp + 0x8C8u;  // 004A843A add ebp, 0x8C8
    if (c.edi >= c.eax) {  // 004A8442 jb 0x004A8453
        c.eax = c.edi + 0x4u;  // 004A8444 lea eax, [edi+0x04]
        Push(c, c.eax);  // 004A8447 push eax
        c.ecx = c.edi + 0x1u;  // 004A8448 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 004A844B push ecx
        c.ecx = c.ebp;  // 004A844C mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004A8453);  // 004A844E call 0x00015A90
    }
    c.edx = R32(c.ebp);  // 004A8453 mov edx, [ebp]
    c.eax = c.edx + c.edi * 4;  // 004A8456 lea eax, [edx+edi*4]
    c.eax = R32(c.eax);  // 004A8459 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 004A845B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A845F push ecx
    Push(c, c.eax);  // 004A8460 push eax
    CallAt(c, R32(0x922688u), 0x004A8467);  // 004A8461 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A8467 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A846A lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t(0x10u));  // 004A846E mov byte ptr [esp+0x30], 0x10
    CallAt(c, 0x0011D640, 0x004A8478);  // 004A8473 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A8478 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 004A847C mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A8485);  // 004A8480 call 0x0011D640
    c.edx = R32(0x921D04u);  // 004A8485 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x8D0u);  // 004A848B mov eax, [edx+0x8D0]
    c.ecx = 0u;  // 004A8491 xor ecx, ecx
    c.edi = c.edi + 1u;  // 004A8493 inc edi
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 004A8496 setl cl
    c.eax = c.ecx;  // 004A8499 mov eax, ecx
    if (c.eax != 0) goto loc_004A83E1;  // 004A849D jnz 0x004A83E1
loc_004A84A3:
    Push(c, 0x82DDA8u);  // 004A84A3 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A84A8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A84B1);  // 004A84AC call 0x0011EB50
    c.ebx = 0x12u;  // 004A84B1 mov ebx, 0x12
    Push(c, 0x7FA12Cu);  // 004A84B6 push 0x7FA12C
    c.ecx = c.esp + 0x14u;  // 004A84BB lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebx);  // 004A84BF mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004A84C8);  // 004A84C3 call 0x0011EB50
    Push(c, 0x0u);  // 004A84C8 push 0x00
    Push(c, 0x0u);  // 004A84CA push 0x00
    c.edx = c.esp + 0x20u;  // 004A84CC lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A84D0 push edx
    c.eax = c.esp + 0x1Cu;  // 004A84D1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004A84D5 push eax
    W8(c.esp + 0x40u, uint8_t(0x13u));  // 004A84D6 mov byte ptr [esp+0x40], 0x13
    CallAt(c, R32(0x9221CCu), 0x004A84E1);  // 004A84DB call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A84E1 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 004A84E6 mov [esp+0x14], eax
    if (ua == ub) {  // 004A84EA jnz 0x004A84F4
        W32(c.esp + 0x14u, 0x0u);  // 004A84EC mov dword ptr [esp+0x14], 0x00
    }
    c.ecx = R32(0x921D04u);  // 004A84F4 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x85Cu);  // 004A84FA mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x14u;  // 004A8500 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004A8504 push edx
    Push(c, c.eax);  // 004A8505 push eax
    CallAt(c, R32(0x922688u), 0x004A850C);  // 004A8506 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A850C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A850F lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004A8513 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004A851C);  // 004A8517 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A851C lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.esi);  // 004A8520 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A8529);  // 004A8524 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004A8529 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004A852E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A8537);  // 004A8532 call 0x0011EB50
    c.ebx = 0x14u;  // 004A8537 mov ebx, 0x14
    Push(c, 0x7FA0BCu);  // 004A853C push 0x7FA0BC
    c.ecx = c.esp + 0x18u;  // 004A8541 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 004A8545 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004A854E);  // 004A8549 call 0x0011EB50
    Push(c, 0x0u);  // 004A854E push 0x00
    Push(c, 0x0u);  // 004A8550 push 0x00
    c.eax = c.esp + 0x18u;  // 004A8552 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004A8556 push eax
    c.ecx = c.esp + 0x20u;  // 004A8557 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004A855B push ecx
    W8(c.esp + 0x40u, uint8_t(0x15u));  // 004A855C mov byte ptr [esp+0x40], 0x15
    CallAt(c, R32(0x9221CCu), 0x004A8567);  // 004A8561 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A8567 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x18u, c.eax);  // 004A856C mov [esp+0x18], eax
    if (ua == ub) {  // 004A8570 jnz 0x004A857A
        W32(c.esp + 0x18u, 0x0u);  // 004A8572 mov dword ptr [esp+0x18], 0x00
    }
    c.edx = R32(0x921D04u);  // 004A857A mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x948u);  // 004A8580 mov eax, [edx+0x948]
    c.ecx = c.esp + 0x18u;  // 004A8586 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A858A push ecx
    Push(c, c.eax);  // 004A858B push eax
    CallAt(c, R32(0x922688u), 0x004A8592);  // 004A858C call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A8592 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004A8595 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004A8599 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004A85A2);  // 004A859D call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004A85A2 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 004A85A6 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A85AF);  // 004A85AA call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A85AF mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004A85B6 jz 0x004A85BD
        c.eax = c.eax + 0x4u;  // 004A85B8 add eax, 0x04
        goto loc_004A85BF;  // 004A85BB jmp 0x004A85BF
    }
    c.eax = 0u;  // 004A85BD xor eax, eax
loc_004A85BF:
    c.edi = R32(c.eax);  // 004A85BF mov edi, [eax]
    Push(c, 0xCu);  // 004A85C1 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A85C9);  // 004A85C3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A85C9 add esp, 0x04
    if (c.eax != 0) {  // 004A85CE jz 0x004A85E2
        W32(c.eax, 0x7F5BA0u);  // 004A85D0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x473AB0u);  // 004A85D6 mov dword ptr [eax+0x04], 0x473AB0
        W32(c.eax + 0x8u, c.edi);  // 004A85DD mov [eax+0x08], edi
        goto loc_004A85E4;  // 004A85E0 jmp 0x004A85E4
    }
    c.eax = 0u;  // 004A85E2 xor eax, eax
loc_004A85E4:
    Push(c, 0x0u);  // 004A85E4 push 0x00
    Push(c, c.eax);  // 004A85E6 push eax
    Push(c, c.edi);  // 004A85E7 push edi
    Push(c, 0x0u);  // 004A85E8 push 0x00
    Push(c, 0x0u);  // 004A85EA push 0x00
    Push(c, 0x0u);  // 004A85EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A85F4);  // 004A85EE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A85F4 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004A85F7 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A85FC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A8605);  // 004A8600 call 0x0011EB50
    c.ebx = 0x16u;  // 004A8605 mov ebx, 0x16
    Push(c, 0x7FC728u);  // 004A860A push 0x7FC728
    c.ecx = c.esp + 0x1Cu;  // 004A860F lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.ebx);  // 004A8613 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004A861C);  // 004A8617 call 0x0011EB50
    Push(c, 0x0u);  // 004A861C push 0x00
    Push(c, 0x0u);  // 004A861E push 0x00
    c.edx = c.esp + 0x1Cu;  // 004A8620 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004A8624 push edx
    c.eax = c.esp + 0x24u;  // 004A8625 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004A8629 push eax
    W8(c.esp + 0x40u, uint8_t(0x17u));  // 004A862A mov byte ptr [esp+0x40], 0x17
    CallAt(c, R32(0x9221D0u), 0x004A8635);  // 004A862F call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004A8635 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004A8638 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 004A863C mov edi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004A863E mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004A8647);  // 004A8642 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A8647 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 004A864B mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A8654);  // 004A864F call 0x0011D640
    Push(c, c.ecx);  // 004A8654 push ecx
    c.eax = c.esp;  // 004A8655 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A8657 mov [esp+0x1C], esp
    c.ecx = c.esp + 0x20u;  // 004A865B lea ecx, [esp+0x20]
    Push(c, c.edi);  // 004A865F push edi
    Push(c, c.ecx);  // 004A8660 push ecx
    W8(c.eax, uint8_t(0x0u));  // 004A8661 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922AF8u), 0x004A866A);  // 004A8664 call [0x00922AF8]
    Push(c, c.ecx);  // 004A866A push ecx
    c.ecx = R32(c.eax);  // 004A866B mov ecx, [eax]
    c.edx = c.esp;  // 004A866D mov edx, esp
    W32(c.edx, c.ecx);  // 004A866F mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A8671 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A8674 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 004A8677 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x2Cu;  // 004A867A lea ecx, [esp+0x2C]
    Push(c, c.edi);  // 004A867E push edi
    Push(c, c.ecx);  // 004A867F push ecx
    W32(c.edx + 0x8u, c.eax);  // 004A8680 mov [edx+0x08], eax
    CallAt(c, R32(0x922AF0u), 0x004A8689);  // 004A8683 call [0x00922AF0]
    Push(c, c.ecx);  // 004A8689 push ecx
    c.ecx = R32(c.eax);  // 004A868A mov ecx, [eax]
    c.edx = c.esp;  // 004A868C mov edx, esp
    W32(c.edx, c.ecx);  // 004A868E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A8690 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A8693 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004A8696 push ecx
    W32(c.edx + 0x4u, c.ecx);  // 004A8697 mov [edx+0x04], ecx
    c.ecx = c.esp;  // 004A869A mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A869C mov [esp+0x38], esp
    Push(c, 0x7FA264u);  // 004A86A0 push 0x7FA264
    W32(c.edx + 0x8u, c.eax);  // 004A86A5 mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x004A86AD);  // 004A86A8 call 0x0011EB50
    Push(c, c.ecx);  // 004A86AD push ecx
    c.ecx = c.esp;  // 004A86AE mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A86B0 mov [esp+0x38], esp
    Push(c, 0x7FC700u);  // 004A86B4 push 0x7FC700
    W32(c.esp + 0x58u, 0x18u);  // 004A86B9 mov dword ptr [esp+0x58], 0x18
    CallAt(c, 0x0011EB50, 0x004A86C6);  // 004A86C1 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 004A86C6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A86CA push ecx
    W32(c.esp + 0x58u, c.esi);  // 004A86CB mov [esp+0x58], esi
    CallAt(c, 0x00489910, 0x004A86D4);  // 004A86CF call 0x00489910
    c.edi = R32(c.eax);  // 004A86D4 mov edi, [eax]
    c.esp = c.esp + 0x24u;  // 004A86D6 add esp, 0x24
    W32(c.esp + 0x1Cu, c.esp);  // 004A86D9 mov [esp+0x1C], esp
    c.eax = c.esp;  // 004A86DD mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004A86DF mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 004A86E2 push ecx
    c.eax = c.esp;  // 004A86E3 mov eax, esp
    W32(c.eax, 0x5u);  // 004A86E5 mov dword ptr [eax], 0x05
    W32(c.esp + 0x20u, c.esp);  // 004A86EB mov [esp+0x20], esp
    Push(c, c.ecx);  // 004A86EF push ecx
    c.eax = c.esp;  // 004A86F0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A86F2 mov [esp+0x24], esp
    W8(c.eax, uint8_t(0x1u));  // 004A86F6 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 004A86F9 push ecx
    c.eax = c.esp;  // 004A86FA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A86FC mov [esp+0x28], esp
    Push(c, c.ecx);  // 004A8700 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004A8701 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004A8704 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A8706 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 004A870A mov [eax], edi
    CallAt(c, 0x004A6060, 0x004A8711);  // 004A870C call 0x004A6060
    c.esp = c.esp + 0x10u;  // 004A8711 add esp, 0x10
    c.ecx = c.esp;  // 004A8714 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A8716 mov [esp+0x1C], esp
    Push(c, 0x7F5C08u);  // 004A871A push 0x7F5C08
    CallAt(c, 0x0011EB50, 0x004A8724);  // 004A871F call 0x0011EB50
    Push(c, c.ecx);  // 004A8724 push ecx
    c.eax = c.esp;  // 004A8725 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A8727 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 004A872B mov [eax], edi
    CallAt(c, 0x0047B180, 0x004A8732);  // 004A872D call 0x0047B180
    c.esp = c.esp + 0x4u;  // 004A8732 add esp, 0x04
    c.ecx = c.esp;  // 004A8735 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A8737 mov [esp+0x1C], esp
    Push(c, 0x7FC094u);  // 004A873B push 0x7FC094
    CallAt(c, 0x0011EB50, 0x004A8745);  // 004A8740 call 0x0011EB50
    Push(c, c.ecx);  // 004A8745 push ecx
    c.eax = c.esp;  // 004A8746 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A8748 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 004A874C mov [eax], edi
    CallAt(c, 0x0047B180, 0x004A8753);  // 004A874E call 0x0047B180
    Push(c, 0xCu);  // 004A8753 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A875B);  // 004A8755 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 004A875B add esp, 0x0C
    if (c.eax != 0) {  // 004A8760 jz 0x004A8774
        W32(c.eax, 0x7F5BA0u);  // 004A8762 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4A3050u);  // 004A8768 mov dword ptr [eax+0x04], 0x4A3050
        W32(c.eax + 0x8u, c.edi);  // 004A876F mov [eax+0x08], edi
        goto loc_004A8776;  // 004A8772 jmp 0x004A8776
    }
    c.eax = 0u;  // 004A8774 xor eax, eax
loc_004A8776:
    Push(c, 0x0u);  // 004A8776 push 0x00
    Push(c, c.eax);  // 004A8778 push eax
    Push(c, c.edi);  // 004A8779 push edi
    Push(c, 0x0u);  // 004A877A push 0x00
    Push(c, 0x0u);  // 004A877C push 0x00
    Push(c, 0x0u);  // 004A877E push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A8786);  // 004A8780 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A8786 add esp, 0x18
    Push(c, 0x82DDA8u);  // 004A8789 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A878E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A8797);  // 004A8792 call 0x0011EB50
    c.ebx = 0x19u;  // 004A8797 mov ebx, 0x19
    Push(c, 0x7FC6DCu);  // 004A879C push 0x7FC6DC
    c.ecx = c.esp + 0x1Cu;  // 004A87A1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.ebx);  // 004A87A5 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004A87AE);  // 004A87A9 call 0x0011EB50
    Push(c, 0x0u);  // 004A87AE push 0x00
    Push(c, 0x0u);  // 004A87B0 push 0x00
    c.edx = c.esp + 0x1Cu;  // 004A87B2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004A87B6 push edx
    c.eax = c.esp + 0x24u;  // 004A87B7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004A87BB push eax
    W8(c.esp + 0x40u, uint8_t(0x1Au));  // 004A87BC mov byte ptr [esp+0x40], 0x1A
    CallAt(c, R32(0x9221D0u), 0x004A87C7);  // 004A87C1 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004A87C7 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004A87CA lea ecx, [esp+0x18]
    c.edi = c.eax;  // 004A87CE mov edi, eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004A87D0 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004A87D9);  // 004A87D4 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A87D9 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.esi);  // 004A87DD mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A87E6);  // 004A87E1 call 0x0011D640
    Push(c, c.ecx);  // 004A87E6 push ecx
    c.eax = c.esp;  // 004A87E7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A87E9 mov [esp+0x1C], esp
    c.ecx = c.esp + 0x20u;  // 004A87ED lea ecx, [esp+0x20]
    Push(c, c.edi);  // 004A87F1 push edi
    Push(c, c.ecx);  // 004A87F2 push ecx
    W8(c.eax, uint8_t(0x0u));  // 004A87F3 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922AF8u), 0x004A87FC);  // 004A87F6 call [0x00922AF8]
    Push(c, c.ecx);  // 004A87FC push ecx
    c.ecx = R32(c.eax);  // 004A87FD mov ecx, [eax]
    c.edx = c.esp;  // 004A87FF mov edx, esp
    W32(c.edx, c.ecx);  // 004A8801 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A8803 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A8806 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 004A8809 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x2Cu;  // 004A880C lea ecx, [esp+0x2C]
    Push(c, c.edi);  // 004A8810 push edi
    Push(c, c.ecx);  // 004A8811 push ecx
    W32(c.edx + 0x8u, c.eax);  // 004A8812 mov [edx+0x08], eax
    CallAt(c, R32(0x922AF0u), 0x004A881B);  // 004A8815 call [0x00922AF0]
    Push(c, c.ecx);  // 004A881B push ecx
    c.ecx = R32(c.eax);  // 004A881C mov ecx, [eax]
    c.edx = c.esp;  // 004A881E mov edx, esp
    W32(c.edx, c.ecx);  // 004A8820 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A8822 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A8825 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004A8828 push ecx
    W32(c.edx + 0x4u, c.ecx);  // 004A8829 mov [edx+0x04], ecx
    c.ecx = c.esp;  // 004A882C mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A882E mov [esp+0x38], esp
    Push(c, 0x7FA264u);  // 004A8832 push 0x7FA264
    W32(c.edx + 0x8u, c.eax);  // 004A8837 mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x004A883F);  // 004A883A call 0x0011EB50
    Push(c, c.ecx);  // 004A883F push ecx
    c.ecx = c.esp;  // 004A8840 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A8842 mov [esp+0x38], esp
    Push(c, 0x7FC700u);  // 004A8846 push 0x7FC700
    W32(c.esp + 0x58u, 0x1Bu);  // 004A884B mov dword ptr [esp+0x58], 0x1B
    CallAt(c, 0x0011EB50, 0x004A8858);  // 004A8853 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 004A8858 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A885C push ecx
    W32(c.esp + 0x58u, c.esi);  // 004A885D mov [esp+0x58], esi
    CallAt(c, 0x00489910, 0x004A8866);  // 004A8861 call 0x00489910
    c.xmm[0] = X86Xmm{};  // 004A8866 xorps xmm0, xmm0
    c.edi = R32(c.eax);  // 004A8869 mov edi, [eax]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004A886B movss [esp+0x44], xmm0
    Push(c, c.edi);  // 004A8871 push edi
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004A8872 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004A8878 movss [esp+0x50], xmm0
    CallAt(c, R32(0x922B90u), 0x004A8884);  // 004A887E call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 004A8884 add eax, 0x64
    W32(c.esp + 0x44u, c.eax);  // 004A8887 mov [esp+0x44], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x44u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004A888B fild [esp+0x44]
    c.edx = c.esp + 0x48u;  // 004A888F lea edx, [esp+0x48]
    Push(c, c.edx);  // 004A8893 push edx
    FstpF(c, c.esp + 0x48u);  // 004A8894 fstp [esp+0x48]
    c.eax = R32(c.esp + 0x48u);  // 004A8898 mov eax, [esp+0x48]
    Push(c, c.eax);  // 004A889C push eax
    Push(c, c.edi);  // 004A889D push edi
    CallAt(c, R32(0x922558u), 0x004A88A4);  // 004A889E call [0x00922558]
    c.esp = c.esp + 0x38u;  // 004A88A4 add esp, 0x38
    CallAt(c, 0x0046AD40, 0x004A88AC);  // 004A88A7 call 0x0046AD40
    Push(c, 0x7FB220u);  // 004A88AC push 0x7FB220
    c.ecx = c.esp + 0x1Cu;  // 004A88B1 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A88BA);  // 004A88B5 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB64u));  // 004A88BA movss xmm0, dword ptr [0x0083EB64]
    Push(c, c.ecx);  // 004A88C2 push ecx
    c.eax = c.esp;  // 004A88C3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004A88C5 mov [esp+0x18], esp
    Push(c, c.ecx);  // 004A88C9 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004A88CA mov [esp+0x1C], esp
    c.edi = c.esp;  // 004A88CE mov edi, esp
    Push(c, 0x0u);  // 004A88D0 push 0x00
    Push(c, 0x0u);  // 004A88D2 push 0x00
    Push(c, 0x0u);  // 004A88D4 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 004A88D6 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A88DA push 0xD786B4C
    Push(c, c.ecx);  // 004A88DF push ecx
    W32(c.esp + 0x4Cu, 0x1Cu);  // 004A88E0 mov dword ptr [esp+0x4C], 0x1C
    W32(c.eax, c.xmm[0].u[0]);  // 004A88E8 movss [eax], xmm0
    CallAt(c, R32(0x9221C4u), 0x004A88F2);  // 004A88EC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A88F2 add esp, 0x14
    W32(c.edi, c.eax);  // 004A88F5 mov [edi], eax
    CallAt(c, 0x00490FE0, 0x004A88FC);  // 004A88F7 call 0x00490FE0
    c.esp = c.esp + 0x8u;  // 004A88FC add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A88FF lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.esi);  // 004A8903 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x004A890C);  // 004A8907 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A890C mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004A8913 jz 0x004A891A
        c.eax = c.eax + 0x4u;  // 004A8915 add eax, 0x04
        goto loc_004A891C;  // 004A8918 jmp 0x004A891C
    }
    c.eax = 0u;  // 004A891A xor eax, eax
loc_004A891C:
    c.esi = R32(c.eax);  // 004A891C mov esi, [eax]
    Push(c, 0x10u);  // 004A891E push 0x10
    CallAt(c, R32(0x922928u), 0x004A8926);  // 004A8920 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A8926 add esp, 0x04
    ua = c.eax;
    c.edi = 0x470BE0u;  // 004A892B mov edi, 0x470BE0
    if (ua != 0) {  // 004A8930 jz 0x004A8947
        W32(c.eax, 0x7F4A1Cu);  // 004A8932 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 004A8938 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004A893B mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1u);  // 004A893E mov dword ptr [eax+0x0C], 0x01
        goto loc_004A8949;  // 004A8945 jmp 0x004A8949
    }
    c.eax = 0u;  // 004A8947 xor eax, eax
loc_004A8949:
    Push(c, 0x0u);  // 004A8949 push 0x00
    Push(c, c.eax);  // 004A894B push eax
    Push(c, c.esi);  // 004A894C push esi
    Push(c, 0x0u);  // 004A894D push 0x00
    Push(c, 0x0u);  // 004A894F push 0x00
    Push(c, 0x0u);  // 004A8951 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A8959);  // 004A8953 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004A8959 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004A895E add esp, 0x18
    if (c.eax != 0) {  // 004A8963 jz 0x004A896A
        c.eax = c.eax + 0x4u;  // 004A8965 add eax, 0x04
        goto loc_004A896C;  // 004A8968 jmp 0x004A896C
    }
    c.eax = 0u;  // 004A896A xor eax, eax
loc_004A896C:
    c.esi = R32(c.eax);  // 004A896C mov esi, [eax]
    Push(c, 0x10u);  // 004A896E push 0x10
    CallAt(c, R32(0x922928u), 0x004A8976);  // 004A8970 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A8976 add esp, 0x04
    if (c.eax != 0) {  // 004A897B jz 0x004A8992
        W32(c.eax, 0x7F4A1Cu);  // 004A897D mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 004A8983 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004A8986 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x0u);  // 004A8989 mov dword ptr [eax+0x0C], 0x00
        goto loc_004A8994;  // 004A8990 jmp 0x004A8994
    }
    c.eax = 0u;  // 004A8992 xor eax, eax
loc_004A8994:
    Push(c, 0x0u);  // 004A8994 push 0x00
    Push(c, c.eax);  // 004A8996 push eax
    Push(c, c.esi);  // 004A8997 push esi
    Push(c, 0x0u);  // 004A8998 push 0x00
    Push(c, 0x0u);  // 004A899A push 0x00
    Push(c, 0x0u);  // 004A899C push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A89A4);  // 004A899E call [0x0092216C]
    CallAt(c, 0x004882C0, 0x004A89A9);  // 004A89A4 call 0x004882C0
    CallAt(c, 0x00492490, 0x004A89AE);  // 004A89A9 call 0x00492490
    Push(c, 0x3F4CCCCDu);  // 004A89AE push 0x3F4CCCCD
    CallAt(c, R32(0x922A14u), 0x004A89B9);  // 004A89B3 call [0x00922A14]
    Push(c, 0x3F19999Au);  // 004A89B9 push 0x3F19999A
    CallAt(c, R32(0x922A18u), 0x004A89C4);  // 004A89BE call [0x00922A18]
    Push(c, 0x3F800000u);  // 004A89C4 push 0x3F800000
    CallAt(c, R32(0x922A1Cu), 0x004A89CF);  // 004A89C9 call [0x00922A1C]
    Push(c, 0x6u);  // 004A89CF push 0x06
    CallAt(c, R32(0x922A20u), 0x004A89D7);  // 004A89D1 call [0x00922A20]
    c.ecx = R32(c.esp + 0x50u);  // 004A89D7 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x28u;  // 004A89DB add esp, 0x28
    c.edi = Pop(c);  // 004A89DE pop edi
    c.esi = Pop(c);  // 004A89DF pop esi
    c.ebp = Pop(c);  // 004A89E0 pop ebp
    W32(c.fs_base, c.ecx);  // 004A89E1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A89E8 pop ebx
    c.esp = c.esp + 0x24u;  // 004A89E9 add esp, 0x24
    return Ret(c);  // 004A89EC ret
}

// BroLvl_oran_CheckpointBarracks_WaitOnObjectLoop_4AB870 (004AB870): the texts hawkins, denley, bloomfield, kelly, red_shirt, targetname, event3_hawkins_brief_0, node_event3_outside_1, node_event3_outside_2, node_event3_outside_3, node_event3_outside_red_0, node_event3_outside_red_1, convoy2, convoy3, convoy0, v_m3a1_halftrack_75mm, event2_convoy0_start, event2_gate_left, event2_gate_right, event2_gate_guys, guard_tower_good, guard_tower_destroyed, part_3, part_4, part_5, part_6, part_7, part_8, ladder, base, event1_axis_group1, event1_axis_group2, event1_panzers; calls BroLvl_oran_MovePlayerViaScriptOrigin, ScriptString_FromText, BroLvl_oran_SpawnSquadMember, DynArray_Resize, ScriptString_Release, Scr_WaitOnObject, BroLvl_oran_ConvoyToAirfield, BroLvl_oran_FindVehicleByTargetname, BroLvl_oran_SetFieldB8826C68ByKind, BroLvl_oran_SpawnConvoyVehicleCopyA, Scr_GetArgStrings, ScrHandle_GetString2C40, ScriptString_Equals, BroLvl_prologue_DynArray_At_Resize, BroLvl_oran_RunOn_47DAC0, ScriptString_FromRep, FUN_004745d0, BroLvl_oran_StartOnce48DFD0, Scr_Free; the script interface's 0x9227FC, 0x9221CC, 0x922688, 0x9224A4, 0x922B90, 0x922558, 0x9221D0, 0x92287C, 0x9221C4, 0x9227B0, 0x922540, 0x922794, 0x9227A8; a loop; an SEH frame
void BroLvl_oran_CheckpointBarracks_WaitOnObjectLoop_4AB870(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004AB870 push 0xFFFFFFFF
    Push(c, 0x342E0Au);  // 004AB872 push 0x342E0A
    c.eax = R32(c.fs_base);  // 004AB877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004AB87D push eax
    W32(c.fs_base, c.esp);  // 004AB87E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xE0u;  // 004AB885 sub esp, 0xE0
    LoadSS(c, 0, R32(0x7FCB98u));  // 004AB88B movss xmm0, dword ptr [0x007FCB98]
    Push(c, c.ebx);  // 004AB893 push ebx
    Push(c, c.ebp);  // 004AB894 push ebp
    Push(c, c.esi);  // 004AB895 push esi
    Push(c, c.edi);  // 004AB896 push edi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004AB897 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x7CE6B8u));  // 004AB89D movss xmm0, dword ptr [0x007CE6B8]
    c.ecx = R32(c.esp + 0x3Cu);  // 004AB8A5 mov ecx, [esp+0x3C]
    c.esp = c.esp - 0xCu;  // 004AB8A9 sub esp, 0x0C
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004AB8AC movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83F094u));  // 004AB8B2 movss xmm0, dword ptr [0x0083F094]
    c.edx = R32(c.esp + 0x4Cu);  // 004AB8BA mov edx, [esp+0x4C]
    c.eax = c.esp;  // 004AB8BE mov eax, esp
    W32(c.eax, c.ecx);  // 004AB8C0 mov [eax], ecx
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004AB8C2 movss [esp+0x50], xmm0
    c.ecx = R32(c.esp + 0x50u);  // 004AB8C8 mov ecx, [esp+0x50]
    W32(c.eax + 0x4u, c.edx);  // 004AB8CC mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004AB8CF mov [eax+0x08], ecx
    CallAt(c, 0x0046A810, 0x004AB8D7);  // 004AB8D2 call 0x0046A810
    c.xmm[0] = X86Xmm{};  // 004AB8D7 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFCCu));  // 004AB8DA movss xmm1, dword ptr [0x0083EFCC]
    c.edx = R32(0x921D04u);  // 004AB8E2 mov edx, [0x00921D04]
    c.ecx = c.esp + 0x38u;  // 004AB8E8 lea ecx, [esp+0x38]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004AB8EC movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 004AB8F2 movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004AB8F8 movss [esp+0x40], xmm0
    c.eax = R32(c.edx + 0x7F8u);  // 004AB8FE mov eax, [edx+0x7F8]
    Push(c, c.ecx);  // 004AB904 push ecx
    Push(c, c.eax);  // 004AB905 push eax
    CallAt(c, R32(0x9227FCu), 0x004AB90C);  // 004AB906 call [0x009227FC]
    LoadSS(c, 0, R32(0x7FCB94u));  // 004AB90C movss xmm0, dword ptr [0x007FCB94]
    c.esp = c.esp + 0x8u;  // 004AB914 add esp, 0x08
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004AB917 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FCB90u));  // 004AB91D movss xmm0, dword ptr [0x007FCB90]
    c.eax = R32(c.esp + 0x38u);  // 004AB925 mov eax, [esp+0x38]
    c.edx = c.esp;  // 004AB929 mov edx, esp
    W32(c.edx, c.eax);  // 004AB92B mov [edx], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004AB92D movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 004AB933 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x83ECCCu));  // 004AB937 movss xmm0, dword ptr [0x0083ECCC]
    Push(c, c.ecx);  // 004AB93F push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004AB940 movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 004AB946 mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 004AB94A mov [edx+0x04], ecx
    W32(c.esp + 0x24u, c.esp);  // 004AB94D mov [esp+0x24], esp
    W32(c.edx + 0x8u, c.eax);  // 004AB951 mov [edx+0x08], eax
    c.eax = c.esp;  // 004AB954 mov eax, esp
    Push(c, c.ecx);  // 004AB956 push ecx
    c.ecx = c.esp;  // 004AB957 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004AB959 mov [esp+0x28], esp
    Push(c, 0x7F96D8u);  // 004AB95D push 0x7F96D8
    c.ebp = 0u;  // 004AB962 xor ebp, ebp
    W8(c.eax, uint8_t(0x0u));  // 004AB964 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004AB96C);  // 004AB967 call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 004AB96C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004AB970 push ecx
    CallAt(c, 0x004706B0, 0x004AB976);  // 004AB971 call 0x004706B0
    LoadSS(c, 0, R32(0x7FCB94u));  // 004AB976 movss xmm0, dword ptr [0x007FCB94]
    c.esp = c.esp + 0xCu;  // 004AB97E add esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004AB981 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FCB8Cu));  // 004AB987 movss xmm0, dword ptr [0x007FCB8C]
    c.eax = R32(c.esp + 0x38u);  // 004AB98F mov eax, [esp+0x38]
    c.edx = c.esp;  // 004AB993 mov edx, esp
    W32(c.edx, c.eax);  // 004AB995 mov [edx], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004AB997 movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 004AB99D mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x83ECCCu));  // 004AB9A1 movss xmm0, dword ptr [0x0083ECCC]
    Push(c, c.ecx);  // 004AB9A9 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004AB9AA movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 004AB9B0 mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 004AB9B4 mov [edx+0x04], ecx
    W32(c.esp + 0x24u, c.esp);  // 004AB9B7 mov [esp+0x24], esp
    W32(c.edx + 0x8u, c.eax);  // 004AB9BB mov [edx+0x08], eax
    c.eax = c.esp;  // 004AB9BE mov eax, esp
    Push(c, c.ecx);  // 004AB9C0 push ecx
    c.ecx = c.esp;  // 004AB9C1 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004AB9C3 mov [esp+0x28], esp
    Push(c, 0x7F96C0u);  // 004AB9C7 push 0x7F96C0
    W8(c.eax, uint8_t(0x0u));  // 004AB9CC mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004AB9D4);  // 004AB9CF call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 004AB9D4 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004AB9D8 push ecx
    CallAt(c, 0x004706B0, 0x004AB9DE);  // 004AB9D9 call 0x004706B0
    LoadSS(c, 0, R32(0x7FCB94u));  // 004AB9DE movss xmm0, dword ptr [0x007FCB94]
    c.esp = c.esp + 0xCu;  // 004AB9E6 add esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004AB9E9 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FCB8Cu));  // 004AB9EF movss xmm0, dword ptr [0x007FCB8C]
    c.eax = R32(c.esp + 0x38u);  // 004AB9F7 mov eax, [esp+0x38]
    c.edx = c.esp;  // 004AB9FB mov edx, esp
    W32(c.edx, c.eax);  // 004AB9FD mov [edx], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004AB9FF movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 004ABA05 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x83ECCCu));  // 004ABA09 movss xmm0, dword ptr [0x0083ECCC]
    Push(c, c.ecx);  // 004ABA11 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004ABA12 movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 004ABA18 mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 004ABA1C mov [edx+0x04], ecx
    W32(c.esp + 0x24u, c.esp);  // 004ABA1F mov [esp+0x24], esp
    W32(c.edx + 0x8u, c.eax);  // 004ABA23 mov [edx+0x08], eax
    c.eax = c.esp;  // 004ABA26 mov eax, esp
    Push(c, c.ecx);  // 004ABA28 push ecx
    c.ecx = c.esp;  // 004ABA29 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004ABA2B mov [esp+0x28], esp
    Push(c, 0x7F96C0u);  // 004ABA2F push 0x7F96C0
    W8(c.eax, uint8_t(0x0u));  // 004ABA34 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004ABA3C);  // 004ABA37 call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 004ABA3C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004ABA40 push ecx
    CallAt(c, 0x004706B0, 0x004ABA46);  // 004ABA41 call 0x004706B0
    LoadSS(c, 0, R32(0x7FCB94u));  // 004ABA46 movss xmm0, dword ptr [0x007FCB94]
    c.esp = c.esp + 0xCu;  // 004ABA4E add esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004ABA51 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FCB8Cu));  // 004ABA57 movss xmm0, dword ptr [0x007FCB8C]
    c.eax = R32(c.esp + 0x38u);  // 004ABA5F mov eax, [esp+0x38]
    c.edx = c.esp;  // 004ABA63 mov edx, esp
    W32(c.edx, c.eax);  // 004ABA65 mov [edx], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004ABA67 movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 004ABA6D mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x83ECCCu));  // 004ABA71 movss xmm0, dword ptr [0x0083ECCC]
    Push(c, c.ecx);  // 004ABA79 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004ABA7A movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 004ABA80 mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 004ABA84 mov [edx+0x04], ecx
    W32(c.esp + 0x24u, c.esp);  // 004ABA87 mov [esp+0x24], esp
    W32(c.edx + 0x8u, c.eax);  // 004ABA8B mov [edx+0x08], eax
    c.eax = c.esp;  // 004ABA8E mov eax, esp
    Push(c, c.ecx);  // 004ABA90 push ecx
    c.ecx = c.esp;  // 004ABA91 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004ABA93 mov [esp+0x28], esp
    Push(c, 0x7F96C0u);  // 004ABA97 push 0x7F96C0
    W8(c.eax, uint8_t(0x0u));  // 004ABA9C mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004ABAA4);  // 004ABA9F call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 004ABAA4 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004ABAA8 push ecx
    CallAt(c, 0x004706B0, 0x004ABAAE);  // 004ABAA9 call 0x004706B0
    LoadSS(c, 0, R32(0x7FCB94u));  // 004ABAAE movss xmm0, dword ptr [0x007FCB94]
    c.esp = c.esp + 0xCu;  // 004ABAB6 add esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004ABAB9 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FCB88u));  // 004ABABF movss xmm0, dword ptr [0x007FCB88]
    c.eax = R32(c.esp + 0x38u);  // 004ABAC7 mov eax, [esp+0x38]
    c.edx = c.esp;  // 004ABACB mov edx, esp
    W32(c.edx, c.eax);  // 004ABACD mov [edx], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004ABACF movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 004ABAD5 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x83ECCCu));  // 004ABAD9 movss xmm0, dword ptr [0x0083ECCC]
    Push(c, c.ecx);  // 004ABAE1 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004ABAE2 movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 004ABAE8 mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 004ABAEC mov [edx+0x04], ecx
    W32(c.esp + 0x24u, c.esp);  // 004ABAEF mov [esp+0x24], esp
    W32(c.edx + 0x8u, c.eax);  // 004ABAF3 mov [edx+0x08], eax
    c.eax = c.esp;  // 004ABAF6 mov eax, esp
    Push(c, c.ecx);  // 004ABAF8 push ecx
    c.ecx = c.esp;  // 004ABAF9 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004ABAFB mov [esp+0x28], esp
    Push(c, 0x7F602Cu);  // 004ABAFF push 0x7F602C
    W8(c.eax, uint8_t(0x0u));  // 004ABB04 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004ABB0C);  // 004ABB07 call 0x0011EB50
    c.ecx = c.esp + 0x4Cu;  // 004ABB0C lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 004ABB10 push ecx
    CallAt(c, 0x004706B0, 0x004ABB16);  // 004ABB11 call 0x004706B0
    c.esp = c.esp + 0x18u;  // 004ABB16 add esp, 0x18
    c.esi = R32(0x921D04u);  // 004ABB19 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004ABB1F add esi, 0x8C8
    c.edi = c.eax;  // 004ABB25 mov edi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 004ABB2A jnbe 0x004ABB37
        Push(c, 0x4u);  // 004ABB2C push 0x04
        Push(c, 0x1u);  // 004ABB2E push 0x01
        c.ecx = c.esi;  // 004ABB30 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ABB37);  // 004ABB32 call 0x00015A90
    }
    LoadSS(c, 0, R32(0x7FCB94u));  // 004ABB37 movss xmm0, dword ptr [0x007FCB94]
    c.edx = R32(c.edi);  // 004ABB3F mov edx, [edi]
    c.esi = R32(c.esi);  // 004ABB41 mov esi, [esi]
    c.esp = c.esp - 0xCu;  // 004ABB43 sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004ABB46 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FCB84u));  // 004ABB4C movss xmm0, dword ptr [0x007FCB84]
    c.ecx = R32(c.esp + 0x38u);  // 004ABB54 mov ecx, [esp+0x38]
    c.eax = c.esp;  // 004ABB58 mov eax, esp
    W32(c.eax, c.ecx);  // 004ABB5A mov [eax], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004ABB5C movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83ECCCu));  // 004ABB62 movss xmm0, dword ptr [0x0083ECCC]
    W32(c.esi, c.edx);  // 004ABB6A mov [esi], edx
    c.edx = R32(c.esp + 0x3Cu);  // 004ABB6C mov edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004ABB70 movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 004ABB76 mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 004ABB7A push ecx
    W32(c.eax + 0x4u, c.edx);  // 004ABB7B mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004ABB7E mov [eax+0x08], ecx
    W32(c.esp + 0x24u, c.esp);  // 004ABB81 mov [esp+0x24], esp
    c.eax = c.esp;  // 004ABB85 mov eax, esp
    Push(c, c.ecx);  // 004ABB87 push ecx
    c.ecx = c.esp;  // 004ABB88 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004ABB8A mov [esp+0x28], esp
    Push(c, 0x7F6024u);  // 004ABB8E push 0x7F6024
    W8(c.eax, uint8_t(0x0u));  // 004ABB93 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004ABB9B);  // 004ABB96 call 0x0011EB50
    c.edx = c.esp + 0x4Cu;  // 004ABB9B lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004ABB9F push edx
    CallAt(c, 0x004706B0, 0x004ABBA5);  // 004ABBA0 call 0x004706B0
    c.esi = R32(0x921D04u);  // 004ABBA5 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004ABBAB add esi, 0x8C8
    c.edi = c.eax;  // 004ABBB1 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004ABBB3 mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 004ABBB6 add esp, 0x18
    ua = c.eax; ub = 0x1u;
    c.ebx = 0x2u;  // 004ABBBC mov ebx, 0x02
    if (ua <= ub) {  // 004ABBC1 jnbe 0x004ABBCD
        Push(c, 0x5u);  // 004ABBC3 push 0x05
        Push(c, c.ebx);  // 004ABBC5 push ebx
        c.ecx = c.esi;  // 004ABBC6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ABBCD);  // 004ABBC8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004ABBCD mov eax, [esi]
    c.ecx = R32(c.edi);  // 004ABBCF mov ecx, [edi]
    LoadSS(c, 0, R32(0x7FCB80u));  // 004ABBD1 movss xmm0, dword ptr [0x007FCB80]
    c.eax = c.eax + 0x4u;  // 004ABBD9 add eax, 0x04
    W32(c.eax, c.ecx);  // 004ABBDC mov [eax], ecx
    c.esp = c.esp - 0xCu;  // 004ABBDE sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004ABBE1 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FCB88u));  // 004ABBE7 movss xmm0, dword ptr [0x007FCB88]
    c.eax = R32(c.esp + 0x38u);  // 004ABBEF mov eax, [esp+0x38]
    c.edx = c.esp;  // 004ABBF3 mov edx, esp
    W32(c.edx, c.eax);  // 004ABBF5 mov [edx], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004ABBF7 movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 004ABBFD mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x83ECCCu));  // 004ABC01 movss xmm0, dword ptr [0x0083ECCC]
    Push(c, c.ecx);  // 004ABC09 push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004ABC0A movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 004ABC10 mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 004ABC14 mov [edx+0x04], ecx
    W32(c.esp + 0x24u, c.esp);  // 004ABC17 mov [esp+0x24], esp
    W32(c.edx + 0x8u, c.eax);  // 004ABC1B mov [edx+0x08], eax
    c.eax = c.esp;  // 004ABC1E mov eax, esp
    Push(c, c.ecx);  // 004ABC20 push ecx
    c.ecx = c.esp;  // 004ABC21 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004ABC23 mov [esp+0x28], esp
    Push(c, 0x7F9690u);  // 004ABC27 push 0x7F9690
    W8(c.eax, uint8_t(0x0u));  // 004ABC2C mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004ABC34);  // 004ABC2F call 0x0011EB50
    c.ecx = c.esp + 0x4Cu;  // 004ABC34 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 004ABC38 push ecx
    CallAt(c, 0x004706B0, 0x004ABC3E);  // 004ABC39 call 0x004706B0
    c.esi = R32(0x921D04u);  // 004ABC3E mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004ABC44 add esi, 0x8C8
    c.edi = c.eax;  // 004ABC4A mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004ABC4C mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 004ABC4F add esp, 0x18
    if (c.eax <= c.ebx) {  // 004ABC54 jnbe 0x004ABC61
        Push(c, 0x6u);  // 004ABC56 push 0x06
        Push(c, 0x3u);  // 004ABC58 push 0x03
        c.ecx = c.esi;  // 004ABC5A mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ABC61);  // 004ABC5C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004ABC61 mov esi, [esi]
    LoadSS(c, 0, R32(0x7FCB80u));  // 004ABC63 movss xmm0, dword ptr [0x007FCB80]
    c.edx = R32(c.edi);  // 004ABC6B mov edx, [edi]
    c.esp = c.esp - 0xCu;  // 004ABC6D sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004ABC70 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FCB84u));  // 004ABC76 movss xmm0, dword ptr [0x007FCB84]
    c.ecx = R32(c.esp + 0x38u);  // 004ABC7E mov ecx, [esp+0x38]
    c.eax = c.esp;  // 004ABC82 mov eax, esp
    W32(c.eax, c.ecx);  // 004ABC84 mov [eax], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004ABC86 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83ECCCu));  // 004ABC8C movss xmm0, dword ptr [0x0083ECCC]
    c.esi = c.esi + 0x8u;  // 004ABC94 add esi, 0x08
    W32(c.esi, c.edx);  // 004ABC97 mov [esi], edx
    c.edx = R32(c.esp + 0x3Cu);  // 004ABC99 mov edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004ABC9D movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 004ABCA3 mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 004ABCA7 push ecx
    W32(c.eax + 0x4u, c.edx);  // 004ABCA8 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004ABCAB mov [eax+0x08], ecx
    W32(c.esp + 0x24u, c.esp);  // 004ABCAE mov [esp+0x24], esp
    c.eax = c.esp;  // 004ABCB2 mov eax, esp
    Push(c, c.ecx);  // 004ABCB4 push ecx
    c.ecx = c.esp;  // 004ABCB5 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004ABCB7 mov [esp+0x28], esp
    Push(c, 0x7F9690u);  // 004ABCBB push 0x7F9690
    W8(c.eax, uint8_t(0x0u));  // 004ABCC0 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004ABCC8);  // 004ABCC3 call 0x0011EB50
    c.edx = c.esp + 0x4Cu;  // 004ABCC8 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 004ABCCC push edx
    CallAt(c, 0x004706B0, 0x004ABCD2);  // 004ABCCD call 0x004706B0
    c.esi = R32(0x921D04u);  // 004ABCD2 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004ABCD8 add esi, 0x8C8
    c.edi = c.eax;  // 004ABCDE mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 004ABCE0 mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 004ABCE3 add esp, 0x18
    if (c.eax <= 0x3u) {  // 004ABCE9 jnbe 0x004ABCF6
        Push(c, 0x7u);  // 004ABCEB push 0x07
        Push(c, 0x4u);  // 004ABCED push 0x04
        c.ecx = c.esi;  // 004ABCEF mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ABCF6);  // 004ABCF1 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004ABCF6 mov esi, [esi]
    c.eax = R32(c.edi);  // 004ABCF8 mov eax, [edi]
    c.esi = c.esi + 0xCu;  // 004ABCFA add esi, 0x0C
    Push(c, 0x82DDA8u);  // 004ABCFD push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004ABD02 lea ecx, [esp+0x14]
    W32(c.esi, c.eax);  // 004ABD06 mov [esi], eax
    CallAt(c, 0x0011EB50, 0x004ABD0D);  // 004ABD08 call 0x0011EB50
    Push(c, 0x7FB608u);  // 004ABD0D push 0x7FB608
    c.ecx = c.esp + 0x28u;  // 004ABD12 lea ecx, [esp+0x28]
    W32(c.esp + 0xFCu, c.ebp);  // 004ABD16 mov [esp+0xFC], ebp
    CallAt(c, 0x0011EB50, 0x004ABD22);  // 004ABD1D call 0x0011EB50
    Push(c, c.ebp);  // 004ABD22 push ebp
    Push(c, c.ebp);  // 004ABD23 push ebp
    c.ecx = c.esp + 0x18u;  // 004ABD24 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004ABD28 push ecx
    c.edx = c.esp + 0x30u;  // 004ABD29 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004ABD2D push edx
    W8(c.esp + 0x108u, uint8_t(0x1u));  // 004ABD2E mov byte ptr [esp+0x108], 0x01
    CallAt(c, R32(0x9221CCu), 0x004ABD3C);  // 004ABD36 call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 004ABD3C or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 004ABD3F add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x28u, c.eax);  // 004ABD44 mov [esp+0x28], eax
    if (ua == ub) {  // 004ABD48 jnz 0x004ABD4E
        W32(c.esp + 0x28u, c.ebp);  // 004ABD4A mov [esp+0x28], ebp
    }
    c.eax = R32(0x921D04u);  // 004ABD4E mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x85Cu);  // 004ABD53 mov eax, [eax+0x85C]
    c.ecx = c.esp + 0x28u;  // 004ABD59 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004ABD5D push ecx
    Push(c, c.eax);  // 004ABD5E push eax
    CallAt(c, R32(0x922688u), 0x004ABD65);  // 004ABD5F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004ABD65 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004ABD68 lea ecx, [esp+0x24]
    W8(c.esp + 0xF8u, uint8_t(0x0u));  // 004ABD6C mov byte ptr [esp+0xF8], 0x00
    CallAt(c, 0x0011D640, 0x004ABD79);  // 004ABD74 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004ABD79 lea ecx, [esp+0x10]
    W32(c.esp + 0xF8u, c.edi);  // 004ABD7D mov [esp+0xF8], edi
    CallAt(c, 0x0011D640, 0x004ABD89);  // 004ABD84 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004ABD89 push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 004ABD8E lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x004ABD97);  // 004ABD92 call 0x0011EB50
    Push(c, 0x7FB330u);  // 004ABD97 push 0x7FB330
    c.ecx = c.esp + 0x28u;  // 004ABD9C lea ecx, [esp+0x28]
    W32(c.esp + 0xFCu, c.ebx);  // 004ABDA0 mov [esp+0xFC], ebx
    CallAt(c, 0x0011EB50, 0x004ABDAC);  // 004ABDA7 call 0x0011EB50
    Push(c, c.ebp);  // 004ABDAC push ebp
    Push(c, c.ebp);  // 004ABDAD push ebp
    c.edx = c.esp + 0x30u;  // 004ABDAE lea edx, [esp+0x30]
    Push(c, c.edx);  // 004ABDB2 push edx
    c.eax = c.esp + 0x30u;  // 004ABDB3 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004ABDB7 push eax
    W8(c.esp + 0x108u, uint8_t(0x3u));  // 004ABDB8 mov byte ptr [esp+0x108], 0x03
    CallAt(c, R32(0x9221CCu), 0x004ABDC6);  // 004ABDC0 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004ABDC6 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 004ABDCB mov [esp+0x10], eax
    if (ua == ub) {  // 004ABDCF jnz 0x004ABDD5
        W32(c.esp + 0x10u, c.ebp);  // 004ABDD1 mov [esp+0x10], ebp
    }
    c.ecx = R32(0x921D04u);  // 004ABDD5 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x850u);  // 004ABDDB mov eax, [ecx+0x850]
    c.edx = c.esp + 0x10u;  // 004ABDE1 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004ABDE5 push edx
    Push(c, c.eax);  // 004ABDE6 push eax
    CallAt(c, R32(0x922688u), 0x004ABDED);  // 004ABDE7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004ABDED add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004ABDF0 lea ecx, [esp+0x24]
    W8(c.esp + 0xF8u, uint8_t((c.ebx & 0xFF)));  // 004ABDF4 mov byte ptr [esp+0xF8], bl
    CallAt(c, 0x0011D640, 0x004ABE00);  // 004ABDFB call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 004ABE00 lea ecx, [esp+0x28]
    W32(c.esp + 0xF8u, c.edi);  // 004ABE04 mov [esp+0xF8], edi
    CallAt(c, 0x0011D640, 0x004ABE10);  // 004ABE0B call 0x0011D640
    Push(c, 0x82DDA8u);  // 004ABE10 push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 004ABE15 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x004ABE1E);  // 004ABE19 call 0x0011EB50
    Push(c, 0x7FC82Cu);  // 004ABE1E push 0x7FC82C
    c.ecx = c.esp + 0x28u;  // 004ABE23 lea ecx, [esp+0x28]
    W32(c.esp + 0xFCu, 0x4u);  // 004ABE27 mov dword ptr [esp+0xFC], 0x04
    CallAt(c, 0x0011EB50, 0x004ABE37);  // 004ABE32 call 0x0011EB50
    Push(c, c.ebp);  // 004ABE37 push ebp
    Push(c, c.ebp);  // 004ABE38 push ebp
    c.eax = c.esp + 0x30u;  // 004ABE39 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004ABE3D push eax
    c.ecx = c.esp + 0x30u;  // 004ABE3E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004ABE42 push ecx
    W8(c.esp + 0x108u, uint8_t(0x5u));  // 004ABE43 mov byte ptr [esp+0x108], 0x05
    CallAt(c, R32(0x9221CCu), 0x004ABE51);  // 004ABE4B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004ABE51 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 004ABE56 mov [esp+0x10], eax
    if (ua == ub) {  // 004ABE5A jnz 0x004ABE60
        W32(c.esp + 0x10u, c.ebp);  // 004ABE5C mov [esp+0x10], ebp
    }
    c.edx = R32(0x921D04u);  // 004ABE60 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x84Cu);  // 004ABE66 mov eax, [edx+0x84C]
    c.ecx = c.esp + 0x10u;  // 004ABE6C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004ABE70 push ecx
    Push(c, c.eax);  // 004ABE71 push eax
    CallAt(c, R32(0x922688u), 0x004ABE78);  // 004ABE72 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004ABE78 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004ABE7B lea ecx, [esp+0x24]
    W8(c.esp + 0xF8u, uint8_t(0x4u));  // 004ABE7F mov byte ptr [esp+0xF8], 0x04
    CallAt(c, 0x0011D640, 0x004ABE8C);  // 004ABE87 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 004ABE8C lea ecx, [esp+0x28]
    W32(c.esp + 0xF8u, c.edi);  // 004ABE90 mov [esp+0xF8], edi
    CallAt(c, 0x0011D640, 0x004ABE9C);  // 004ABE97 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004ABE9C push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 004ABEA1 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x004ABEAA);  // 004ABEA5 call 0x0011EB50
    Push(c, 0x7FC814u);  // 004ABEAA push 0x7FC814
    c.ecx = c.esp + 0x28u;  // 004ABEAF lea ecx, [esp+0x28]
    W32(c.esp + 0xFCu, 0x6u);  // 004ABEB3 mov dword ptr [esp+0xFC], 0x06
    CallAt(c, 0x0011EB50, 0x004ABEC3);  // 004ABEBE call 0x0011EB50
    Push(c, c.ebp);  // 004ABEC3 push ebp
    Push(c, c.ebp);  // 004ABEC4 push ebp
    c.edx = c.esp + 0x30u;  // 004ABEC5 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004ABEC9 push edx
    c.eax = c.esp + 0x30u;  // 004ABECA lea eax, [esp+0x30]
    Push(c, c.eax);  // 004ABECE push eax
    W8(c.esp + 0x108u, uint8_t(0x7u));  // 004ABECF mov byte ptr [esp+0x108], 0x07
    CallAt(c, R32(0x9221CCu), 0x004ABEDD);  // 004ABED7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004ABEDD add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 004ABEE2 mov [esp+0x10], eax
    if (ua == ub) {  // 004ABEE6 jnz 0x004ABEEC
        W32(c.esp + 0x10u, c.ebp);  // 004ABEE8 mov [esp+0x10], ebp
    }
    c.ecx = R32(0x921D04u);  // 004ABEEC mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x948u);  // 004ABEF2 mov eax, [ecx+0x948]
    c.edx = c.esp + 0x10u;  // 004ABEF8 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004ABEFC push edx
    Push(c, c.eax);  // 004ABEFD push eax
    CallAt(c, R32(0x922688u), 0x004ABF04);  // 004ABEFE call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004ABF04 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004ABF07 lea ecx, [esp+0x24]
    W8(c.esp + 0xF8u, uint8_t(0x6u));  // 004ABF0B mov byte ptr [esp+0xF8], 0x06
    CallAt(c, 0x0011D640, 0x004ABF18);  // 004ABF13 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 004ABF18 lea ecx, [esp+0x28]
    W32(c.esp + 0xF8u, c.edi);  // 004ABF1C mov [esp+0xF8], edi
    CallAt(c, 0x0011D640, 0x004ABF28);  // 004ABF23 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004ABF28 push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 004ABF2D lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x004ABF36);  // 004ABF31 call 0x0011EB50
    Push(c, 0x7FCB64u);  // 004ABF36 push 0x7FCB64
    c.ecx = c.esp + 0x28u;  // 004ABF3B lea ecx, [esp+0x28]
    W32(c.esp + 0xFCu, 0x8u);  // 004ABF3F mov dword ptr [esp+0xFC], 0x08
    CallAt(c, 0x0011EB50, 0x004ABF4F);  // 004ABF4A call 0x0011EB50
    Push(c, c.ebp);  // 004ABF4F push ebp
    Push(c, c.ebp);  // 004ABF50 push ebp
    c.eax = c.esp + 0x30u;  // 004ABF51 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004ABF55 push eax
    c.ecx = c.esp + 0x30u;  // 004ABF56 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004ABF5A push ecx
    W8(c.esp + 0x108u, uint8_t(0x9u));  // 004ABF5B mov byte ptr [esp+0x108], 0x09
    CallAt(c, R32(0x9221CCu), 0x004ABF69);  // 004ABF63 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004ABF69 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 004ABF6E mov [esp+0x10], eax
    if (ua == ub) {  // 004ABF72 jnz 0x004ABF78
        W32(c.esp + 0x10u, c.ebp);  // 004ABF74 mov [esp+0x10], ebp
    }
    c.esi = R32(0x921D04u);  // 004ABF78 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004ABF7E mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004ABF84 add esi, 0x8C8
    if (c.eax <= c.ebx) {  // 004ABF8C jnbe 0x004ABF99
        Push(c, 0x6u);  // 004ABF8E push 0x06
        Push(c, 0x3u);  // 004ABF90 push 0x03
        c.ecx = c.esi;  // 004ABF92 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004ABF99);  // 004ABF94 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004ABF99 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004ABF9B add eax, 0x08
    c.eax = R32(c.eax);  // 004ABF9E mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 004ABFA0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004ABFA4 push edx
    Push(c, c.eax);  // 004ABFA5 push eax
    CallAt(c, R32(0x922688u), 0x004ABFAC);  // 004ABFA6 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004ABFAC add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004ABFAF lea ecx, [esp+0x24]
    W8(c.esp + 0xF8u, uint8_t(0x8u));  // 004ABFB3 mov byte ptr [esp+0xF8], 0x08
    CallAt(c, 0x0011D640, 0x004ABFC0);  // 004ABFBB call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 004ABFC0 lea ecx, [esp+0x28]
    W32(c.esp + 0xF8u, c.edi);  // 004ABFC4 mov [esp+0xF8], edi
    CallAt(c, 0x0011D640, 0x004ABFD0);  // 004ABFCB call 0x0011D640
    Push(c, 0x82DDA8u);  // 004ABFD0 push 0x82DDA8
    c.ecx = c.esp + 0x2Cu;  // 004ABFD5 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x004ABFDE);  // 004ABFD9 call 0x0011EB50
    c.ebx = 0xAu;  // 004ABFDE mov ebx, 0x0A
    Push(c, 0x7FCB48u);  // 004ABFE3 push 0x7FCB48
    c.ecx = c.esp + 0x28u;  // 004ABFE8 lea ecx, [esp+0x28]
    W32(c.esp + 0xFCu, c.ebx);  // 004ABFEC mov [esp+0xFC], ebx
    CallAt(c, 0x0011EB50, 0x004ABFF8);  // 004ABFF3 call 0x0011EB50
    Push(c, c.ebp);  // 004ABFF8 push ebp
    Push(c, c.ebp);  // 004ABFF9 push ebp
    c.eax = c.esp + 0x30u;  // 004ABFFA lea eax, [esp+0x30]
    Push(c, c.eax);  // 004ABFFE push eax
    c.ecx = c.esp + 0x30u;  // 004ABFFF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004AC003 push ecx
    W8(c.esp + 0x108u, uint8_t(0xBu));  // 004AC004 mov byte ptr [esp+0x108], 0x0B
    CallAt(c, R32(0x9221CCu), 0x004AC012);  // 004AC00C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004AC012 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 004AC017 mov [esp+0x10], eax
    if (ua == ub) {  // 004AC01B jnz 0x004AC021
        W32(c.esp + 0x10u, c.ebp);  // 004AC01D mov [esp+0x10], ebp
    }
    c.esi = R32(0x921D04u);  // 004AC021 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AC027 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AC02D add esi, 0x8C8
    if (c.eax <= 0x3u) {  // 004AC036 jnbe 0x004AC043
        Push(c, 0x7u);  // 004AC038 push 0x07
        Push(c, 0x4u);  // 004AC03A push 0x04
        c.ecx = c.esi;  // 004AC03C mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AC043);  // 004AC03E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004AC043 mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 004AC045 add eax, 0x0C
    c.eax = R32(c.eax);  // 004AC048 mov eax, [eax]
    c.edx = c.esp + 0x10u;  // 004AC04A lea edx, [esp+0x10]
    Push(c, c.edx);  // 004AC04E push edx
    Push(c, c.eax);  // 004AC04F push eax
    CallAt(c, R32(0x922688u), 0x004AC056);  // 004AC050 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004AC056 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004AC059 lea ecx, [esp+0x24]
    W8(c.esp + 0xF8u, uint8_t((c.ebx & 0xFF)));  // 004AC05D mov byte ptr [esp+0xF8], bl
    CallAt(c, 0x0011D640, 0x004AC069);  // 004AC064 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 004AC069 lea ecx, [esp+0x28]
    W32(c.esp + 0xF8u, c.edi);  // 004AC06D mov [esp+0xF8], edi
    CallAt(c, 0x0011D640, 0x004AC079);  // 004AC074 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004AC079 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x988u);  // 004AC07E mov eax, [eax+0x988]
    Push(c, c.ebp);  // 004AC084 push ebp
    Push(c, c.eax);  // 004AC085 push eax
    CallAt(c, R32(0x9224A4u), 0x004AC08C);  // 004AC086 call [0x009224A4]
    c.ecx = R32(0x921D04u);  // 004AC08C mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x988u);  // 004AC092 mov edx, [ecx+0x988]
    Push(c, c.edx);  // 004AC098 push edx
    CallAt(c, 0x0011E780, 0x004AC09E);  // 004AC099 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 004AC09E add esp, 0x0C
    CallAt(c, 0x004A6EC0, 0x004AC0A6);  // 004AC0A1 call 0x004A6EC0
    c.eax = 0x6279A34u;  // 004AC0A6 mov eax, 0x6279A34
    Push(c, c.eax);  // 004AC0AB push eax
    Push(c, c.ecx);  // 004AC0AC push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004AC0AD mov [esp+0x1C], esp
    c.esi = c.esp;  // 004AC0B1 mov esi, esp
    Push(c, c.ecx);  // 004AC0B3 push ecx
    c.ecx = c.esp;  // 004AC0B4 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004AC0B6 mov [esp+0x20], esp
    Push(c, 0x7FA264u);  // 004AC0BA push 0x7FA264
    CallAt(c, 0x0011EB50, 0x004AC0C4);  // 004AC0BF call 0x0011EB50
    Push(c, c.esi);  // 004AC0C4 push esi
    CallAt(c, 0x0047CCC0, 0x004AC0CA);  // 004AC0C5 call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 004AC0CA add esp, 0x08
    CallAt(c, 0x0046EAB0, 0x004AC0D2);  // 004AC0CD call 0x0046EAB0
    c.esp = c.esp + 0x8u;  // 004AC0D2 add esp, 0x08
    c.eax = 0x6279A34u;  // 004AC0D5 mov eax, 0x6279A34
    Push(c, c.eax);  // 004AC0DA push eax
    Push(c, c.ecx);  // 004AC0DB push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004AC0DC mov [esp+0x1C], esp
    c.esi = c.esp;  // 004AC0E0 mov esi, esp
    Push(c, c.ecx);  // 004AC0E2 push ecx
    c.ecx = c.esp;  // 004AC0E3 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004AC0E5 mov [esp+0x20], esp
    Push(c, 0x7FA63Cu);  // 004AC0E9 push 0x7FA63C
    CallAt(c, 0x0011EB50, 0x004AC0F3);  // 004AC0EE call 0x0011EB50
    Push(c, c.esi);  // 004AC0F3 push esi
    CallAt(c, 0x0047CCC0, 0x004AC0F9);  // 004AC0F4 call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 004AC0F9 add esp, 0x08
    CallAt(c, 0x0046EAB0, 0x004AC101);  // 004AC0FC call 0x0046EAB0
    c.esp = c.esp + 0x4u;  // 004AC101 add esp, 0x04
    c.ecx = c.esp;  // 004AC104 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004AC106 mov [esp+0x18], esp
    Push(c, 0x7FA4C4u);  // 004AC10A push 0x7FA4C4
    CallAt(c, 0x0011EB50, 0x004AC114);  // 004AC10F call 0x0011EB50
    Push(c, c.ecx);  // 004AC114 push ecx
    c.ecx = c.esp;  // 004AC115 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 004AC117 mov [esp+0x40], esp
    Push(c, 0x7FA288u);  // 004AC11B push 0x7FA288
    W32(c.esp + 0x104u, 0xCu);  // 004AC120 mov dword ptr [esp+0x104], 0x0C
    CallAt(c, 0x0011EB50, 0x004AC130);  // 004AC12B call 0x0011EB50
    c.eax = c.esp + 0x50u;  // 004AC130 lea eax, [esp+0x50]
    Push(c, c.eax);  // 004AC134 push eax
    W32(c.esp + 0x104u, c.edi);  // 004AC135 mov [esp+0x104], edi
    CallAt(c, 0x0048AB10, 0x004AC141);  // 004AC13C call 0x0048AB10
    c.esi = R32(c.eax);  // 004AC141 mov esi, [eax]
    c.xmm[0] = X86Xmm{};  // 004AC143 xorps xmm0, xmm0
    Push(c, c.esi);  // 004AC146 push esi
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004AC147 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004AC14D movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004AC153 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922B90u), 0x004AC15F);  // 004AC159 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 004AC15F add eax, 0x64
    W32(c.esp + 0x20u, c.eax);  // 004AC162 mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004AC166 fild [esp+0x20]
    FstpF(c, c.esp + 0x20u);  // 004AC16A fstp [esp+0x20]
    c.edx = R32(c.esp + 0x20u);  // 004AC16E mov edx, [esp+0x20]
    c.ecx = c.esp + 0x3Cu;  // 004AC172 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 004AC176 push ecx
    Push(c, c.edx);  // 004AC177 push edx
    Push(c, c.esi);  // 004AC178 push esi
    CallAt(c, R32(0x922558u), 0x004AC17F);  // 004AC179 call [0x00922558]
    c.esp = c.esp + 0x1Cu;  // 004AC17F add esp, 0x1C
    Push(c, 0x82DDA8u);  // 004AC182 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 004AC187 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004AC190);  // 004AC18B call 0x0011EB50
    c.ebx = 0xDu;  // 004AC190 mov ebx, 0x0D
    Push(c, 0x7FCB30u);  // 004AC195 push 0x7FCB30
    c.ecx = c.esp + 0x14u;  // 004AC19A lea ecx, [esp+0x14]
    W32(c.esp + 0xFCu, c.ebx);  // 004AC19E mov [esp+0xFC], ebx
    CallAt(c, 0x0011EB50, 0x004AC1AA);  // 004AC1A5 call 0x0011EB50
    Push(c, c.ebp);  // 004AC1AA push ebp
    Push(c, c.ebp);  // 004AC1AB push ebp
    c.eax = c.esp + 0x2Cu;  // 004AC1AC lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004AC1B0 push eax
    c.ecx = c.esp + 0x1Cu;  // 004AC1B1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004AC1B5 push ecx
    W8(c.esp + 0x108u, uint8_t(0xEu));  // 004AC1B6 mov byte ptr [esp+0x108], 0x0E
    CallAt(c, R32(0x9221D0u), 0x004AC1C4);  // 004AC1BE call [0x009221D0]
    c.edx = c.esp + 0x38u;  // 004AC1C4 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004AC1C8 push edx
    Push(c, c.esi);  // 004AC1C9 push esi
    W32(c.esp + 0x40u, c.eax);  // 004AC1CA mov [esp+0x40], eax
    CallAt(c, R32(0x92287Cu), 0x004AC1D4);  // 004AC1CE call [0x0092287C]
    c.esp = c.esp + 0x18u;  // 004AC1D4 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 004AC1D7 lea ecx, [esp+0x10]
    W8(c.esp + 0xF8u, uint8_t((c.ebx & 0xFF)));  // 004AC1DB mov byte ptr [esp+0xF8], bl
    CallAt(c, 0x0011D640, 0x004AC1E7);  // 004AC1E2 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004AC1E7 lea ecx, [esp+0x24]
    W32(c.esp + 0xF8u, c.edi);  // 004AC1EB mov [esp+0xF8], edi
    CallAt(c, 0x0011D640, 0x004AC1F7);  // 004AC1F2 call 0x0011D640
    Push(c, 0x7F98ACu);  // 004AC1F7 push 0x7F98AC
    c.ecx = c.esp + 0x14u;  // 004AC1FC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AC205);  // 004AC200 call 0x0011EB50
    Push(c, c.ebp);  // 004AC205 push ebp
    Push(c, c.ebp);  // 004AC206 push ebp
    Push(c, c.ebp);  // 004AC207 push ebp
    c.eax = c.esp + 0x1Cu;  // 004AC208 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004AC20C push 0xD786B4C
    Push(c, c.eax);  // 004AC211 push eax
    W32(c.esp + 0x10Cu, 0xFu);  // 004AC212 mov dword ptr [esp+0x10C], 0x0F
    CallAt(c, R32(0x9221C4u), 0x004AC223);  // 004AC21D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AC223 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004AC226 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004AC22A mov esi, eax
    W32(c.esp + 0xF8u, c.edi);  // 004AC22C mov [esp+0xF8], edi
    CallAt(c, 0x0011D640, 0x004AC238);  // 004AC233 call 0x0011D640
    Push(c, c.ebp);  // 004AC238 push ebp
    Push(c, 0x3DCCCCCDu);  // 004AC239 push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 004AC23E push 0x3DCCCCCD
    Push(c, 0x42F00000u);  // 004AC243 push 0x42F00000
    Push(c, c.esi);  // 004AC248 push esi
    CallAt(c, R32(0x9227B0u), 0x004AC24F);  // 004AC249 call [0x009227B0]
    c.esp = c.esp + 0x14u;  // 004AC24F add esp, 0x14
    Push(c, 0x7F9208u);  // 004AC252 push 0x7F9208
    c.ecx = c.esp + 0x14u;  // 004AC257 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AC260);  // 004AC25B call 0x0011EB50
    Push(c, c.ebp);  // 004AC260 push ebp
    Push(c, c.ebp);  // 004AC261 push ebp
    Push(c, c.ebp);  // 004AC262 push ebp
    c.ecx = c.esp + 0x1Cu;  // 004AC263 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004AC267 push 0xD786B4C
    Push(c, c.ecx);  // 004AC26C push ecx
    W32(c.esp + 0x10Cu, 0x10u);  // 004AC26D mov dword ptr [esp+0x10C], 0x10
    CallAt(c, R32(0x9221C4u), 0x004AC27E);  // 004AC278 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AC27E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004AC281 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004AC285 mov esi, eax
    W32(c.esp + 0xF8u, c.edi);  // 004AC287 mov [esp+0xF8], edi
    CallAt(c, 0x0011D640, 0x004AC293);  // 004AC28E call 0x0011D640
    Push(c, c.ebp);  // 004AC293 push ebp
    Push(c, 0x3DCCCCCDu);  // 004AC294 push 0x3DCCCCCD
    Push(c, 0x3DCCCCCDu);  // 004AC299 push 0x3DCCCCCD
    Push(c, 0xC2B80000u);  // 004AC29E push 0xC2B80000
    Push(c, c.esi);  // 004AC2A3 push esi
    CallAt(c, R32(0x9227B0u), 0x004AC2AA);  // 004AC2A4 call [0x009227B0]
    c.esp = c.esp + 0x14u;  // 004AC2AA add esp, 0x14
    W32(c.esp + 0x3Cu, c.ebp);  // 004AC2AD mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 004AC2B1 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 004AC2B5 mov [esp+0x44], ebp
    Push(c, 0x7FC640u);  // 004AC2B9 push 0x7FC640
    c.ecx = c.esp + 0x14u;  // 004AC2BE lea ecx, [esp+0x14]
    W32(c.esp + 0xFCu, 0x11u);  // 004AC2C2 mov dword ptr [esp+0xFC], 0x11
    CallAt(c, 0x0011EB50, 0x004AC2D2);  // 004AC2CD call 0x0011EB50
    Push(c, c.ebp);  // 004AC2D2 push ebp
    c.edx = c.esp + 0x40u;  // 004AC2D3 lea edx, [esp+0x40]
    Push(c, c.edx);  // 004AC2D7 push edx
    c.eax = 0x2D36ED4Eu;  // 004AC2D8 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004AC2DD push eax
    c.eax = c.esp + 0x1Cu;  // 004AC2DE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004AC2E2 push eax
    W8(c.esp + 0x108u, uint8_t(0x12u));  // 004AC2E3 mov byte ptr [esp+0x108], 0x12
    CallAt(c, 0x0011F5D0, 0x004AC2F0);  // 004AC2EB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004AC2F0 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004AC2F3 lea ecx, [esp+0x10]
    W8(c.esp + 0xF8u, uint8_t(0x11u));  // 004AC2F7 mov byte ptr [esp+0xF8], 0x11
    CallAt(c, 0x0011D640, 0x004AC304);  // 004AC2FF call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 004AC304 mov ecx, [esp+0x44]
    c.eax = 0u;  // 004AC308 xor eax, eax
    c.esi = 0u;  // 004AC30A xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 004AC30E setnle al
    if (c.eax == c.ebp) goto loc_004AC356;  // 004AC313 jz 0x004AC356
loc_004AC315:
    if (c.esi < c.ecx) {  // 004AC317 jnb 0x004AC322
        c.ecx = R32(c.esp + 0x3Cu);  // 004AC319 mov ecx, [esp+0x3C]
        c.eax = c.ecx + c.esi * 4;  // 004AC31D lea eax, [ecx+esi*4]
        goto loc_004AC33A;  // 004AC320 jmp 0x004AC33A
    }
    c.eax = c.esi + 0x1u;  // 004AC322 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 004AC325 lea edx, [eax+0x03]
    Push(c, c.edx);  // 004AC328 push edx
    Push(c, c.eax);  // 004AC329 push eax
    c.ecx = c.esp + 0x44u;  // 004AC32A lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x004AC333);  // 004AC32E call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 004AC333 mov eax, [esp+0x3C]
    c.eax = c.eax + c.esi * 4;  // 004AC337 lea eax, [eax+esi*4]
loc_004AC33A:
    c.eax = R32(c.eax);  // 004AC33A mov eax, [eax]
    Push(c, c.eax);  // 004AC33C push eax
    CallAt(c, R32(0x922540u), 0x004AC343);  // 004AC33D call [0x00922540]
    c.ecx = R32(c.esp + 0x48u);  // 004AC343 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x4u;  // 004AC347 add esp, 0x04
    c.esi = c.esi + 1u;  // 004AC34A inc esi
    c.eax = 0u;  // 004AC34B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004AC34F setl al
    if (c.eax != c.ebp) goto loc_004AC315;  // 004AC354 jnz 0x004AC315
loc_004AC356:
    Push(c, 0x7FA9F0u);  // 004AC356 push 0x7FA9F0
    c.ecx = c.esp + 0x14u;  // 004AC35B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AC364);  // 004AC35F call 0x0011EB50
    Push(c, c.ebp);  // 004AC364 push ebp
    Push(c, c.ebp);  // 004AC365 push ebp
    Push(c, c.ebp);  // 004AC366 push ebp
    c.ecx = c.esp + 0x1Cu;  // 004AC367 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004AC36B push 0xD786B4C
    Push(c, c.ecx);  // 004AC370 push ecx
    W8(c.esp + 0x10Cu, uint8_t(0x13u));  // 004AC371 mov byte ptr [esp+0x10C], 0x13
    CallAt(c, R32(0x9221C4u), 0x004AC37F);  // 004AC379 call [0x009221C4]
    Push(c, c.eax);  // 004AC37F push eax
    CallAt(c, R32(0x922540u), 0x004AC386);  // 004AC380 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 004AC386 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 004AC389 lea ecx, [esp+0x10]
    W8(c.esp + 0xF8u, uint8_t(0x11u));  // 004AC38D mov byte ptr [esp+0xF8], 0x11
    CallAt(c, 0x0011D640, 0x004AC39A);  // 004AC395 call 0x0011D640
    W32(c.esp + 0x18u, c.ebp);  // 004AC39A mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 004AC39E mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 004AC3A2 mov [esp+0x20], ebp
    Push(c, 0x7FAA04u);  // 004AC3A6 push 0x7FAA04
    c.ecx = c.esp + 0x14u;  // 004AC3AB lea ecx, [esp+0x14]
    W8(c.esp + 0xFCu, uint8_t(0x14u));  // 004AC3AF mov byte ptr [esp+0xFC], 0x14
    CallAt(c, 0x0011EB50, 0x004AC3BC);  // 004AC3B7 call 0x0011EB50
    Push(c, c.ebp);  // 004AC3BC push ebp
    c.edx = c.esp + 0x1Cu;  // 004AC3BD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004AC3C1 push edx
    c.eax = 0xD786B4Cu;  // 004AC3C2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004AC3C7 push eax
    c.eax = c.esp + 0x1Cu;  // 004AC3C8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004AC3CC push eax
    W8(c.esp + 0x108u, uint8_t(0x15u));  // 004AC3CD mov byte ptr [esp+0x108], 0x15
    CallAt(c, 0x0011F5D0, 0x004AC3DA);  // 004AC3D5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004AC3DA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004AC3DD lea ecx, [esp+0x10]
    W8(c.esp + 0xF8u, uint8_t(0x14u));  // 004AC3E1 mov byte ptr [esp+0xF8], 0x14
    CallAt(c, 0x0011D640, 0x004AC3EE);  // 004AC3E9 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 004AC3EE mov ecx, [esp+0x20]
    c.eax = 0u;  // 004AC3F2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 004AC3F6 setnle al
    if (c.eax == c.ebp) goto loc_004ACD2D;  // 004AC3FB jz 0x004ACD2D
    c.edi = 0u;  // 004AC401 xor edi, edi
    c.esi = 0x1u;  // 004AC403 mov esi, 0x01
loc_004AC408:
    c.ebp = c.esi - 0x1u;  // 004AC408 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 004AC40D jnb 0x004AC417
        c.ecx = R32(c.esp + 0x18u);  // 004AC40F mov ecx, [esp+0x18]
        c.ecx = c.ecx + c.edi;  // 004AC413 add ecx, edi
        goto loc_004AC42C;  // 004AC415 jmp 0x004AC42C
    }
    c.edx = c.esi + 0x3u;  // 004AC417 lea edx, [esi+0x03]
    Push(c, c.edx);  // 004AC41A push edx
    Push(c, c.esi);  // 004AC41B push esi
    c.ecx = c.esp + 0x20u;  // 004AC41C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC425);  // 004AC420 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 004AC425 mov eax, [esp+0x18]
    c.ecx = c.eax + c.edi * 1;  // 004AC429 lea ecx, [eax+edi*1]
loc_004AC42C:
    c.edx = c.esp + 0x10u;  // 004AC42C lea edx, [esp+0x10]
    Push(c, c.edx);  // 004AC430 push edx
    CallAt(c, 0x0011A170, 0x004AC436);  // 004AC431 call 0x0011A170
    Push(c, 0x7FCB28u);  // 004AC436 push 0x7FCB28
    Push(c, c.eax);  // 004AC43B push eax
    W8(c.esp + 0x100u, uint8_t(0x16u));  // 004AC43C mov byte ptr [esp+0x100], 0x16
    CallAt(c, 0x0011D7C0, 0x004AC449);  // 004AC444 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004AC449 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004AC44C lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AC450 mov bl, al
    W8(c.esp + 0xF8u, uint8_t(0x14u));  // 004AC452 mov byte ptr [esp+0xF8], 0x14
    CallAt(c, 0x0011D640, 0x004AC45F);  // 004AC45A call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x20u);  // 004AC461 mov eax, [esp+0x20]
    if (ua == 0) goto loc_004AC53F;  // 004AC465 jz 0x004AC53F
    ua = c.ebp; ub = c.eax;
    LoadSS(c, 0, R32(0x7FCB24u));  // 004AC46D movss xmm0, dword ptr [0x007FCB24]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004AC475 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7FCB20u));  // 004AC47B movss xmm0, dword ptr [0x007FCB20]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004AC483 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x7FCB1Cu));  // 004AC489 movss xmm0, dword ptr [0x007FCB1C]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004AC491 movss [esp+0x34], xmm0
    if (ua < ub) {  // 004AC497 jnb 0x004AC4A1
        c.eax = R32(c.esp + 0x18u);  // 004AC499 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 004AC49D add eax, edi
        goto loc_004AC4B6;  // 004AC49F jmp 0x004AC4B6
    }
    c.ecx = c.esi + 0x3u;  // 004AC4A1 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004AC4A4 push ecx
    Push(c, c.esi);  // 004AC4A5 push esi
    c.ecx = c.esp + 0x20u;  // 004AC4A6 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC4AF);  // 004AC4AA call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004AC4AF mov edx, [esp+0x18]
    c.eax = c.edx + c.edi * 1;  // 004AC4B3 lea eax, [edx+edi*1]
loc_004AC4B6:
    c.eax = R32(c.eax);  // 004AC4B6 mov eax, [eax]
    Push(c, 0x0u);  // 004AC4B8 push 0x00
    Push(c, 0x0u);  // 004AC4BA push 0x00
    Push(c, 0x3DCCCCCDu);  // 004AC4BC push 0x3DCCCCCD
    c.ecx = c.esp + 0x38u;  // 004AC4C1 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004AC4C5 push ecx
    Push(c, c.eax);  // 004AC4C6 push eax
    CallAt(c, R32(0x922794u), 0x004AC4CD);  // 004AC4C7 call [0x00922794]
    LoadSS(c, 0, R32(0x7FCB18u));  // 004AC4CD movss xmm0, dword ptr [0x007FCB18]
    c.eax = R32(c.esp + 0x34u);  // 004AC4D5 mov eax, [esp+0x34]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004AC4D9 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x7FCB14u));  // 004AC4DF movss xmm0, dword ptr [0x007FCB14]
    c.esp = c.esp + 0x14u;  // 004AC4E7 add esp, 0x14
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004AC4EC movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x7FCB10u));  // 004AC4F2 movss xmm0, dword ptr [0x007FCB10]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004AC4FA movss [esp+0x5C], xmm0
    if (ua < ub) {  // 004AC500 jnb 0x004AC50B
        c.edx = R32(c.esp + 0x18u);  // 004AC502 mov edx, [esp+0x18]
        c.eax = c.edx + c.edi * 1;  // 004AC506 lea eax, [edx+edi*1]
        goto loc_004AC520;  // 004AC509 jmp 0x004AC520
    }
    c.eax = c.esi + 0x3u;  // 004AC50B lea eax, [esi+0x03]
    Push(c, c.eax);  // 004AC50E push eax
    Push(c, c.esi);  // 004AC50F push esi
    c.ecx = c.esp + 0x20u;  // 004AC510 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC519);  // 004AC514 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 004AC519 mov ecx, [esp+0x18]
    c.eax = c.ecx + c.edi * 1;  // 004AC51D lea eax, [ecx+edi*1]
loc_004AC520:
    c.eax = R32(c.eax);  // 004AC520 mov eax, [eax]
    Push(c, 0x0u);  // 004AC522 push 0x00
    Push(c, 0x0u);  // 004AC524 push 0x00
    Push(c, 0x3DCCCCCDu);  // 004AC526 push 0x3DCCCCCD
    c.edx = c.esp + 0x60u;  // 004AC52B lea edx, [esp+0x60]
    Push(c, c.edx);  // 004AC52F push edx
    Push(c, c.eax);  // 004AC530 push eax
    CallAt(c, R32(0x9227A8u), 0x004AC537);  // 004AC531 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 004AC537 add esp, 0x14
    goto loc_004ACD13;  // 004AC53A jmp 0x004ACD13
loc_004AC53F:
    if (c.ebp < c.eax) {  // 004AC541 jnb 0x004AC54C
        c.eax = R32(c.esp + 0x18u);  // 004AC543 mov eax, [esp+0x18]
        c.ecx = c.eax + c.edi * 1;  // 004AC547 lea ecx, [eax+edi*1]
        goto loc_004AC561;  // 004AC54A jmp 0x004AC561
    }
    c.ecx = c.esi + 0x3u;  // 004AC54C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004AC54F push ecx
    Push(c, c.esi);  // 004AC550 push esi
    c.ecx = c.esp + 0x20u;  // 004AC551 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC55A);  // 004AC555 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004AC55A mov edx, [esp+0x18]
    c.ecx = c.edx + c.edi * 1;  // 004AC55E lea ecx, [edx+edi*1]
loc_004AC561:
    c.eax = c.esp + 0x24u;  // 004AC561 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004AC565 push eax
    CallAt(c, 0x0011A170, 0x004AC56B);  // 004AC566 call 0x0011A170
    Push(c, 0x7FCB08u);  // 004AC56B push 0x7FCB08
    Push(c, c.eax);  // 004AC570 push eax
    W8(c.esp + 0x100u, uint8_t(0x17u));  // 004AC571 mov byte ptr [esp+0x100], 0x17
    CallAt(c, 0x0011D7C0, 0x004AC57E);  // 004AC579 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004AC57E add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 004AC581 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AC585 mov bl, al
    W8(c.esp + 0xF8u, uint8_t(0x14u));  // 004AC587 mov byte ptr [esp+0xF8], 0x14
    CallAt(c, 0x0011D640, 0x004AC594);  // 004AC58F call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x20u);  // 004AC596 mov eax, [esp+0x20]
    if (ua == 0) goto loc_004AC689;  // 004AC59A jz 0x004AC689
    ua = c.ebp; ub = c.eax;
    LoadSS(c, 0, R32(0x7FCB04u));  // 004AC5A2 movss xmm0, dword ptr [0x007FCB04]
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 004AC5AA movss [esp+0xA8], xmm0
    LoadSS(c, 0, R32(0x7FCB00u));  // 004AC5B3 movss xmm0, dword ptr [0x007FCB00]
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 004AC5BB movss [esp+0xAC], xmm0
    LoadSS(c, 0, R32(0x7FCAFCu));  // 004AC5C4 movss xmm0, dword ptr [0x007FCAFC]
    W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004AC5CC movss [esp+0xB0], xmm0
    if (ua < ub) {  // 004AC5D5 jnb 0x004AC5E0
        c.ecx = R32(c.esp + 0x18u);  // 004AC5D7 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.edi * 1;  // 004AC5DB lea eax, [ecx+edi*1]
        goto loc_004AC5F4;  // 004AC5DE jmp 0x004AC5F4
    }
    c.edx = c.esi + 0x3u;  // 004AC5E0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 004AC5E3 push edx
    Push(c, c.esi);  // 004AC5E4 push esi
    c.ecx = c.esp + 0x20u;  // 004AC5E5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC5EE);  // 004AC5E9 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 004AC5EE mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 004AC5F2 add eax, edi
loc_004AC5F4:
    c.eax = R32(c.eax);  // 004AC5F4 mov eax, [eax]
    Push(c, 0x0u);  // 004AC5F6 push 0x00
    Push(c, 0x0u);  // 004AC5F8 push 0x00
    Push(c, 0x3DCCCCCDu);  // 004AC5FA push 0x3DCCCCCD
    c.ecx = c.esp + 0xB4u;  // 004AC5FF lea ecx, [esp+0xB4]
    Push(c, c.ecx);  // 004AC606 push ecx
    Push(c, c.eax);  // 004AC607 push eax
    CallAt(c, R32(0x922794u), 0x004AC60E);  // 004AC608 call [0x00922794]
    LoadSS(c, 0, R32(0x7FCAF8u));  // 004AC60E movss xmm0, dword ptr [0x007FCAF8]
    c.eax = R32(c.esp + 0x34u);  // 004AC616 mov eax, [esp+0x34]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004AC61A movss [esp+0x8C], xmm0
    LoadSS(c, 0, R32(0x7FCAF4u));  // 004AC623 movss xmm0, dword ptr [0x007FCAF4]
    c.esp = c.esp + 0x14u;  // 004AC62B add esp, 0x14
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 004AC630 movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(0x7FCAF0u));  // 004AC636 movss xmm0, dword ptr [0x007FCAF0]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 004AC63E movss [esp+0x80], xmm0
    if (ua < ub) {  // 004AC647 jnb 0x004AC652
        c.edx = R32(c.esp + 0x18u);  // 004AC649 mov edx, [esp+0x18]
        c.eax = c.edx + c.edi * 1;  // 004AC64D lea eax, [edx+edi*1]
        goto loc_004AC667;  // 004AC650 jmp 0x004AC667
    }
    c.eax = c.esi + 0x3u;  // 004AC652 lea eax, [esi+0x03]
    Push(c, c.eax);  // 004AC655 push eax
    Push(c, c.esi);  // 004AC656 push esi
    c.ecx = c.esp + 0x20u;  // 004AC657 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC660);  // 004AC65B call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 004AC660 mov ecx, [esp+0x18]
    c.eax = c.ecx + c.edi * 1;  // 004AC664 lea eax, [ecx+edi*1]
loc_004AC667:
    c.eax = R32(c.eax);  // 004AC667 mov eax, [eax]
    Push(c, 0x0u);  // 004AC669 push 0x00
    Push(c, 0x0u);  // 004AC66B push 0x00
    Push(c, 0x3DCCCCCDu);  // 004AC66D push 0x3DCCCCCD
    c.edx = c.esp + 0x84u;  // 004AC672 lea edx, [esp+0x84]
    Push(c, c.edx);  // 004AC679 push edx
    Push(c, c.eax);  // 004AC67A push eax
    CallAt(c, R32(0x9227A8u), 0x004AC681);  // 004AC67B call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 004AC681 add esp, 0x14
    goto loc_004ACD13;  // 004AC684 jmp 0x004ACD13
loc_004AC689:
    if (c.ebp < c.eax) {  // 004AC68B jnb 0x004AC696
        c.eax = R32(c.esp + 0x18u);  // 004AC68D mov eax, [esp+0x18]
        c.ecx = c.eax + c.edi * 1;  // 004AC691 lea ecx, [eax+edi*1]
        goto loc_004AC6AB;  // 004AC694 jmp 0x004AC6AB
    }
    c.ecx = c.esi + 0x3u;  // 004AC696 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004AC699 push ecx
    Push(c, c.esi);  // 004AC69A push esi
    c.ecx = c.esp + 0x20u;  // 004AC69B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC6A4);  // 004AC69F call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004AC6A4 mov edx, [esp+0x18]
    c.ecx = c.edx + c.edi * 1;  // 004AC6A8 lea ecx, [edx+edi*1]
loc_004AC6AB:
    c.eax = c.esp + 0x28u;  // 004AC6AB lea eax, [esp+0x28]
    Push(c, c.eax);  // 004AC6AF push eax
    CallAt(c, 0x0011A170, 0x004AC6B5);  // 004AC6B0 call 0x0011A170
    Push(c, 0x7FCAE8u);  // 004AC6B5 push 0x7FCAE8
    Push(c, c.eax);  // 004AC6BA push eax
    W8(c.esp + 0x100u, uint8_t(0x18u));  // 004AC6BB mov byte ptr [esp+0x100], 0x18
    CallAt(c, 0x0011D7C0, 0x004AC6C8);  // 004AC6C3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004AC6C8 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 004AC6CB lea ecx, [esp+0x28]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AC6CF mov bl, al
    W8(c.esp + 0xF8u, uint8_t(0x14u));  // 004AC6D1 mov byte ptr [esp+0xF8], 0x14
    CallAt(c, 0x0011D640, 0x004AC6DE);  // 004AC6D9 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x20u);  // 004AC6E0 mov eax, [esp+0x20]
    if (ua == 0) goto loc_004AC7D6;  // 004AC6E4 jz 0x004AC7D6
    ua = c.ebp; ub = c.eax;
    LoadSS(c, 0, R32(0x7FCAE4u));  // 004AC6EC movss xmm0, dword ptr [0x007FCAE4]
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004AC6F4 movss [esp+0xD8], xmm0
    LoadSS(c, 0, R32(0x7FCAE0u));  // 004AC6FD movss xmm0, dword ptr [0x007FCAE0]
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 004AC705 movss [esp+0xDC], xmm0
    LoadSS(c, 0, R32(0x7FCADCu));  // 004AC70E movss xmm0, dword ptr [0x007FCADC]
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 004AC716 movss [esp+0xE0], xmm0
    if (ua < ub) {  // 004AC71F jnb 0x004AC72A
        c.ecx = R32(c.esp + 0x18u);  // 004AC721 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.edi * 1;  // 004AC725 lea eax, [ecx+edi*1]
        goto loc_004AC73E;  // 004AC728 jmp 0x004AC73E
    }
    c.edx = c.esi + 0x3u;  // 004AC72A lea edx, [esi+0x03]
    Push(c, c.edx);  // 004AC72D push edx
    Push(c, c.esi);  // 004AC72E push esi
    c.ecx = c.esp + 0x20u;  // 004AC72F lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC738);  // 004AC733 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 004AC738 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 004AC73C add eax, edi
loc_004AC73E:
    c.eax = R32(c.eax);  // 004AC73E mov eax, [eax]
    Push(c, 0x0u);  // 004AC740 push 0x00
    Push(c, 0x0u);  // 004AC742 push 0x00
    Push(c, 0x3DCCCCCDu);  // 004AC744 push 0x3DCCCCCD
    c.ecx = c.esp + 0xE4u;  // 004AC749 lea ecx, [esp+0xE4]
    Push(c, c.ecx);  // 004AC750 push ecx
    Push(c, c.eax);  // 004AC751 push eax
    CallAt(c, R32(0x922794u), 0x004AC758);  // 004AC752 call [0x00922794]
    LoadSS(c, 0, R32(0x7FCAD8u));  // 004AC758 movss xmm0, dword ptr [0x007FCAD8]
    c.eax = R32(c.esp + 0x34u);  // 004AC760 mov eax, [esp+0x34]
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 004AC764 movss [esp+0xA4], xmm0
    LoadSS(c, 0, R32(0x7FCAD4u));  // 004AC76D movss xmm0, dword ptr [0x007FCAD4]
    c.esp = c.esp + 0x14u;  // 004AC775 add esp, 0x14
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 004AC77A movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(0x7FCAD0u));  // 004AC783 movss xmm0, dword ptr [0x007FCAD0]
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 004AC78B movss [esp+0x98], xmm0
    if (ua < ub) {  // 004AC794 jnb 0x004AC79F
        c.edx = R32(c.esp + 0x18u);  // 004AC796 mov edx, [esp+0x18]
        c.eax = c.edx + c.edi * 1;  // 004AC79A lea eax, [edx+edi*1]
        goto loc_004AC7B4;  // 004AC79D jmp 0x004AC7B4
    }
    c.eax = c.esi + 0x3u;  // 004AC79F lea eax, [esi+0x03]
    Push(c, c.eax);  // 004AC7A2 push eax
    Push(c, c.esi);  // 004AC7A3 push esi
    c.ecx = c.esp + 0x20u;  // 004AC7A4 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC7AD);  // 004AC7A8 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 004AC7AD mov ecx, [esp+0x18]
    c.eax = c.ecx + c.edi * 1;  // 004AC7B1 lea eax, [ecx+edi*1]
loc_004AC7B4:
    c.eax = R32(c.eax);  // 004AC7B4 mov eax, [eax]
    Push(c, 0x0u);  // 004AC7B6 push 0x00
    Push(c, 0x0u);  // 004AC7B8 push 0x00
    Push(c, 0x3DCCCCCDu);  // 004AC7BA push 0x3DCCCCCD
    c.edx = c.esp + 0x9Cu;  // 004AC7BF lea edx, [esp+0x9C]
    Push(c, c.edx);  // 004AC7C6 push edx
    Push(c, c.eax);  // 004AC7C7 push eax
    CallAt(c, R32(0x9227A8u), 0x004AC7CE);  // 004AC7C8 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 004AC7CE add esp, 0x14
    goto loc_004ACD13;  // 004AC7D1 jmp 0x004ACD13
loc_004AC7D6:
    if (c.ebp < c.eax) {  // 004AC7D8 jnb 0x004AC7E3
        c.eax = R32(c.esp + 0x18u);  // 004AC7DA mov eax, [esp+0x18]
        c.ecx = c.eax + c.edi * 1;  // 004AC7DE lea ecx, [eax+edi*1]
        goto loc_004AC7F8;  // 004AC7E1 jmp 0x004AC7F8
    }
    c.ecx = c.esi + 0x3u;  // 004AC7E3 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004AC7E6 push ecx
    Push(c, c.esi);  // 004AC7E7 push esi
    c.ecx = c.esp + 0x20u;  // 004AC7E8 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC7F1);  // 004AC7EC call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004AC7F1 mov edx, [esp+0x18]
    c.ecx = c.edx + c.edi * 1;  // 004AC7F5 lea ecx, [edx+edi*1]
loc_004AC7F8:
    c.eax = c.esp + 0x4Cu;  // 004AC7F8 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004AC7FC push eax
    CallAt(c, 0x0011A170, 0x004AC802);  // 004AC7FD call 0x0011A170
    Push(c, 0x7FCAC8u);  // 004AC802 push 0x7FCAC8
    Push(c, c.eax);  // 004AC807 push eax
    W8(c.esp + 0x100u, uint8_t(0x19u));  // 004AC808 mov byte ptr [esp+0x100], 0x19
    CallAt(c, 0x0011D7C0, 0x004AC815);  // 004AC810 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004AC815 add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 004AC818 lea ecx, [esp+0x4C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AC81C mov bl, al
    W8(c.esp + 0xF8u, uint8_t(0x14u));  // 004AC81E mov byte ptr [esp+0xF8], 0x14
    CallAt(c, 0x0011D640, 0x004AC82B);  // 004AC826 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x20u);  // 004AC82D mov eax, [esp+0x20]
    if (ua == 0) goto loc_004AC917;  // 004AC831 jz 0x004AC917
    ua = c.ebp; ub = c.eax;
    LoadSS(c, 0, R32(0x7FCAC4u));  // 004AC839 movss xmm0, dword ptr [0x007FCAC4]
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 004AC841 movss [esp+0xC0], xmm0
    LoadSS(c, 0, R32(0x7FCAC0u));  // 004AC84A movss xmm0, dword ptr [0x007FCAC0]
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 004AC852 movss [esp+0xC4], xmm0
    LoadSS(c, 0, R32(0x7FCABCu));  // 004AC85B movss xmm0, dword ptr [0x007FCABC]
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 004AC863 movss [esp+0xC8], xmm0
    if (ua < ub) {  // 004AC86C jnb 0x004AC877
        c.ecx = R32(c.esp + 0x18u);  // 004AC86E mov ecx, [esp+0x18]
        c.eax = c.ecx + c.edi * 1;  // 004AC872 lea eax, [ecx+edi*1]
        goto loc_004AC88B;  // 004AC875 jmp 0x004AC88B
    }
    c.edx = c.esi + 0x3u;  // 004AC877 lea edx, [esi+0x03]
    Push(c, c.edx);  // 004AC87A push edx
    Push(c, c.esi);  // 004AC87B push esi
    c.ecx = c.esp + 0x20u;  // 004AC87C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC885);  // 004AC880 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 004AC885 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 004AC889 add eax, edi
loc_004AC88B:
    c.eax = R32(c.eax);  // 004AC88B mov eax, [eax]
    Push(c, 0x0u);  // 004AC88D push 0x00
    Push(c, 0x0u);  // 004AC88F push 0x00
    Push(c, 0x3DCCCCCDu);  // 004AC891 push 0x3DCCCCCD
    c.ecx = c.esp + 0xCCu;  // 004AC896 lea ecx, [esp+0xCC]
    Push(c, c.ecx);  // 004AC89D push ecx
    Push(c, c.eax);  // 004AC89E push eax
    CallAt(c, R32(0x922794u), 0x004AC8A5);  // 004AC89F call [0x00922794]
    LoadSS(c, 0, R32(0x7FCAB8u));  // 004AC8A5 movss xmm0, dword ptr [0x007FCAB8]
    c.eax = R32(c.esp + 0x34u);  // 004AC8AD mov eax, [esp+0x34]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004AC8B1 movss [esp+0x74], xmm0
    LoadSS(c, 0, R32(0x7FCAB4u));  // 004AC8B7 movss xmm0, dword ptr [0x007FCAB4]
    c.esp = c.esp + 0x14u;  // 004AC8BF add esp, 0x14
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004AC8C4 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x7FCAB0u));  // 004AC8CA movss xmm0, dword ptr [0x007FCAB0]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004AC8D2 movss [esp+0x68], xmm0
    if (ua < ub) {  // 004AC8D8 jnb 0x004AC8E3
        c.edx = R32(c.esp + 0x18u);  // 004AC8DA mov edx, [esp+0x18]
        c.eax = c.edx + c.edi * 1;  // 004AC8DE lea eax, [edx+edi*1]
        goto loc_004AC8F8;  // 004AC8E1 jmp 0x004AC8F8
    }
    c.eax = c.esi + 0x3u;  // 004AC8E3 lea eax, [esi+0x03]
    Push(c, c.eax);  // 004AC8E6 push eax
    Push(c, c.esi);  // 004AC8E7 push esi
    c.ecx = c.esp + 0x20u;  // 004AC8E8 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC8F1);  // 004AC8EC call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 004AC8F1 mov ecx, [esp+0x18]
    c.eax = c.ecx + c.edi * 1;  // 004AC8F5 lea eax, [ecx+edi*1]
loc_004AC8F8:
    c.eax = R32(c.eax);  // 004AC8F8 mov eax, [eax]
    Push(c, 0x0u);  // 004AC8FA push 0x00
    Push(c, 0x0u);  // 004AC8FC push 0x00
    Push(c, 0x3DCCCCCDu);  // 004AC8FE push 0x3DCCCCCD
    c.edx = c.esp + 0x6Cu;  // 004AC903 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 004AC907 push edx
    Push(c, c.eax);  // 004AC908 push eax
    CallAt(c, R32(0x9227A8u), 0x004AC90F);  // 004AC909 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 004AC90F add esp, 0x14
    goto loc_004ACD13;  // 004AC912 jmp 0x004ACD13
loc_004AC917:
    if (c.ebp < c.eax) {  // 004AC919 jnb 0x004AC924
        c.eax = R32(c.esp + 0x18u);  // 004AC91B mov eax, [esp+0x18]
        c.ecx = c.eax + c.edi * 1;  // 004AC91F lea ecx, [eax+edi*1]
        goto loc_004AC939;  // 004AC922 jmp 0x004AC939
    }
    c.ecx = c.esi + 0x3u;  // 004AC924 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004AC927 push ecx
    Push(c, c.esi);  // 004AC928 push esi
    c.ecx = c.esp + 0x20u;  // 004AC929 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC932);  // 004AC92D call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004AC932 mov edx, [esp+0x18]
    c.ecx = c.edx + c.edi * 1;  // 004AC936 lea ecx, [edx+edi*1]
loc_004AC939:
    c.eax = c.esp + 0x48u;  // 004AC939 lea eax, [esp+0x48]
    Push(c, c.eax);  // 004AC93D push eax
    CallAt(c, 0x0011A170, 0x004AC943);  // 004AC93E call 0x0011A170
    Push(c, 0x7FCAA8u);  // 004AC943 push 0x7FCAA8
    Push(c, c.eax);  // 004AC948 push eax
    W8(c.esp + 0x100u, uint8_t(0x1Au));  // 004AC949 mov byte ptr [esp+0x100], 0x1A
    CallAt(c, 0x0011D7C0, 0x004AC956);  // 004AC951 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004AC956 add esp, 0x08
    c.ecx = c.esp + 0x48u;  // 004AC959 lea ecx, [esp+0x48]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AC95D mov bl, al
    W8(c.esp + 0xF8u, uint8_t(0x14u));  // 004AC95F mov byte ptr [esp+0xF8], 0x14
    CallAt(c, 0x0011D640, 0x004AC96C);  // 004AC967 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x20u);  // 004AC96E mov eax, [esp+0x20]
    if (ua == 0) goto loc_004ACA58;  // 004AC972 jz 0x004ACA58
    ua = c.ebp; ub = c.eax;
    LoadSS(c, 0, R32(0x7FCAA4u));  // 004AC97A movss xmm0, dword ptr [0x007FCAA4]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004AC982 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(0x7FCAA0u));  // 004AC988 movss xmm0, dword ptr [0x007FCAA0]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004AC990 movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(0x7FCA9Cu));  // 004AC996 movss xmm0, dword ptr [0x007FCA9C]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004AC99E movss [esp+0x74], xmm0
    if (ua < ub) {  // 004AC9A4 jnb 0x004AC9AF
        c.ecx = R32(c.esp + 0x18u);  // 004AC9A6 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.edi * 1;  // 004AC9AA lea eax, [ecx+edi*1]
        goto loc_004AC9C3;  // 004AC9AD jmp 0x004AC9C3
    }
    c.edx = c.esi + 0x3u;  // 004AC9AF lea edx, [esi+0x03]
    Push(c, c.edx);  // 004AC9B2 push edx
    Push(c, c.esi);  // 004AC9B3 push esi
    c.ecx = c.esp + 0x20u;  // 004AC9B4 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004AC9BD);  // 004AC9B8 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 004AC9BD mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 004AC9C1 add eax, edi
loc_004AC9C3:
    c.eax = R32(c.eax);  // 004AC9C3 mov eax, [eax]
    Push(c, 0x0u);  // 004AC9C5 push 0x00
    Push(c, 0x0u);  // 004AC9C7 push 0x00
    Push(c, 0x3DCCCCCDu);  // 004AC9C9 push 0x3DCCCCCD
    c.ecx = c.esp + 0x78u;  // 004AC9CE lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 004AC9D2 push ecx
    Push(c, c.eax);  // 004AC9D3 push eax
    CallAt(c, R32(0x922794u), 0x004AC9DA);  // 004AC9D4 call [0x00922794]
    LoadSS(c, 0, R32(0x7FCA98u));  // 004AC9DA movss xmm0, dword ptr [0x007FCA98]
    c.eax = R32(c.esp + 0x34u);  // 004AC9E2 mov eax, [esp+0x34]
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 004AC9E6 movss [esp+0x98], xmm0
    LoadSS(c, 0, R32(0x7FCA94u));  // 004AC9EF movss xmm0, dword ptr [0x007FCA94]
    c.esp = c.esp + 0x14u;  // 004AC9F7 add esp, 0x14
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 004AC9FC movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(0x7FCA90u));  // 004ACA05 movss xmm0, dword ptr [0x007FCA90]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 004ACA0D movss [esp+0x8C], xmm0
    if (ua < ub) {  // 004ACA16 jnb 0x004ACA21
        c.edx = R32(c.esp + 0x18u);  // 004ACA18 mov edx, [esp+0x18]
        c.eax = c.edx + c.edi * 1;  // 004ACA1C lea eax, [edx+edi*1]
        goto loc_004ACA36;  // 004ACA1F jmp 0x004ACA36
    }
    c.eax = c.esi + 0x3u;  // 004ACA21 lea eax, [esi+0x03]
    Push(c, c.eax);  // 004ACA24 push eax
    Push(c, c.esi);  // 004ACA25 push esi
    c.ecx = c.esp + 0x20u;  // 004ACA26 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004ACA2F);  // 004ACA2A call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 004ACA2F mov ecx, [esp+0x18]
    c.eax = c.ecx + c.edi * 1;  // 004ACA33 lea eax, [ecx+edi*1]
loc_004ACA36:
    c.eax = R32(c.eax);  // 004ACA36 mov eax, [eax]
    Push(c, 0x0u);  // 004ACA38 push 0x00
    Push(c, 0x0u);  // 004ACA3A push 0x00
    Push(c, 0x3DCCCCCDu);  // 004ACA3C push 0x3DCCCCCD
    c.edx = c.esp + 0x90u;  // 004ACA41 lea edx, [esp+0x90]
    Push(c, c.edx);  // 004ACA48 push edx
    Push(c, c.eax);  // 004ACA49 push eax
    CallAt(c, R32(0x9227A8u), 0x004ACA50);  // 004ACA4A call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 004ACA50 add esp, 0x14
    goto loc_004ACD13;  // 004ACA53 jmp 0x004ACD13
loc_004ACA58:
    if (c.ebp < c.eax) {  // 004ACA5A jnb 0x004ACA65
        c.eax = R32(c.esp + 0x18u);  // 004ACA5C mov eax, [esp+0x18]
        c.ecx = c.eax + c.edi * 1;  // 004ACA60 lea ecx, [eax+edi*1]
        goto loc_004ACA7A;  // 004ACA63 jmp 0x004ACA7A
    }
    c.ecx = c.esi + 0x3u;  // 004ACA65 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004ACA68 push ecx
    Push(c, c.esi);  // 004ACA69 push esi
    c.ecx = c.esp + 0x20u;  // 004ACA6A lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004ACA73);  // 004ACA6E call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004ACA73 mov edx, [esp+0x18]
    c.ecx = c.edx + c.edi * 1;  // 004ACA77 lea ecx, [edx+edi*1]
loc_004ACA7A:
    c.eax = c.esp + 0x38u;  // 004ACA7A lea eax, [esp+0x38]
    Push(c, c.eax);  // 004ACA7E push eax
    CallAt(c, 0x0011A170, 0x004ACA84);  // 004ACA7F call 0x0011A170
    Push(c, 0x7FCA88u);  // 004ACA84 push 0x7FCA88
    Push(c, c.eax);  // 004ACA89 push eax
    W8(c.esp + 0x100u, uint8_t(0x1Bu));  // 004ACA8A mov byte ptr [esp+0x100], 0x1B
    CallAt(c, 0x0011D7C0, 0x004ACA97);  // 004ACA92 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004ACA97 add esp, 0x08
    c.ecx = c.esp + 0x38u;  // 004ACA9A lea ecx, [esp+0x38]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004ACA9E mov bl, al
    W8(c.esp + 0xF8u, uint8_t(0x14u));  // 004ACAA0 mov byte ptr [esp+0xF8], 0x14
    CallAt(c, 0x0011D640, 0x004ACAAD);  // 004ACAA8 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x20u);  // 004ACAAF mov eax, [esp+0x20]
    if (ua == 0) goto loc_004ACBA5;  // 004ACAB3 jz 0x004ACBA5
    ua = c.ebp; ub = c.eax;
    LoadSS(c, 0, R32(0x7FCA84u));  // 004ACABB movss xmm0, dword ptr [0x007FCA84]
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 004ACAC3 movss [esp+0x9C], xmm0
    LoadSS(c, 0, R32(0x7FCA80u));  // 004ACACC movss xmm0, dword ptr [0x007FCA80]
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 004ACAD4 movss [esp+0xA0], xmm0
    LoadSS(c, 0, R32(0x7FCA7Cu));  // 004ACADD movss xmm0, dword ptr [0x007FCA7C]
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 004ACAE5 movss [esp+0xA4], xmm0
    if (ua < ub) {  // 004ACAEE jnb 0x004ACAF9
        c.ecx = R32(c.esp + 0x18u);  // 004ACAF0 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.edi * 1;  // 004ACAF4 lea eax, [ecx+edi*1]
        goto loc_004ACB0D;  // 004ACAF7 jmp 0x004ACB0D
    }
    c.edx = c.esi + 0x3u;  // 004ACAF9 lea edx, [esi+0x03]
    Push(c, c.edx);  // 004ACAFC push edx
    Push(c, c.esi);  // 004ACAFD push esi
    c.ecx = c.esp + 0x20u;  // 004ACAFE lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004ACB07);  // 004ACB02 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 004ACB07 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 004ACB0B add eax, edi
loc_004ACB0D:
    c.eax = R32(c.eax);  // 004ACB0D mov eax, [eax]
    Push(c, 0x0u);  // 004ACB0F push 0x00
    Push(c, 0x0u);  // 004ACB11 push 0x00
    Push(c, 0x3DCCCCCDu);  // 004ACB13 push 0x3DCCCCCD
    c.ecx = c.esp + 0xA8u;  // 004ACB18 lea ecx, [esp+0xA8]
    Push(c, c.ecx);  // 004ACB1F push ecx
    Push(c, c.eax);  // 004ACB20 push eax
    CallAt(c, R32(0x922794u), 0x004ACB27);  // 004ACB21 call [0x00922794]
    LoadSS(c, 0, R32(0x7FCA78u));  // 004ACB27 movss xmm0, dword ptr [0x007FCA78]
    c.eax = R32(c.esp + 0x34u);  // 004ACB2F mov eax, [esp+0x34]
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 004ACB33 movss [esp+0xC8], xmm0
    LoadSS(c, 0, R32(0x7FCA74u));  // 004ACB3C movss xmm0, dword ptr [0x007FCA74]
    c.esp = c.esp + 0x14u;  // 004ACB44 add esp, 0x14
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 004ACB49 movss [esp+0xB8], xmm0
    LoadSS(c, 0, R32(0x7FCA70u));  // 004ACB52 movss xmm0, dword ptr [0x007FCA70]
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 004ACB5A movss [esp+0xBC], xmm0
    if (ua < ub) {  // 004ACB63 jnb 0x004ACB6E
        c.edx = R32(c.esp + 0x18u);  // 004ACB65 mov edx, [esp+0x18]
        c.eax = c.edx + c.edi * 1;  // 004ACB69 lea eax, [edx+edi*1]
        goto loc_004ACB83;  // 004ACB6C jmp 0x004ACB83
    }
    c.eax = c.esi + 0x3u;  // 004ACB6E lea eax, [esi+0x03]
    Push(c, c.eax);  // 004ACB71 push eax
    Push(c, c.esi);  // 004ACB72 push esi
    c.ecx = c.esp + 0x20u;  // 004ACB73 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004ACB7C);  // 004ACB77 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 004ACB7C mov ecx, [esp+0x18]
    c.eax = c.ecx + c.edi * 1;  // 004ACB80 lea eax, [ecx+edi*1]
loc_004ACB83:
    c.eax = R32(c.eax);  // 004ACB83 mov eax, [eax]
    Push(c, 0x0u);  // 004ACB85 push 0x00
    Push(c, 0x0u);  // 004ACB87 push 0x00
    Push(c, 0x3DCCCCCDu);  // 004ACB89 push 0x3DCCCCCD
    c.edx = c.esp + 0xC0u;  // 004ACB8E lea edx, [esp+0xC0]
    Push(c, c.edx);  // 004ACB95 push edx
    Push(c, c.eax);  // 004ACB96 push eax
    CallAt(c, R32(0x9227A8u), 0x004ACB9D);  // 004ACB97 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 004ACB9D add esp, 0x14
    goto loc_004ACD13;  // 004ACBA0 jmp 0x004ACD13
loc_004ACBA5:
    if (c.ebp < c.eax) {  // 004ACBA7 jnb 0x004ACBB2
        c.eax = R32(c.esp + 0x18u);  // 004ACBA9 mov eax, [esp+0x18]
        c.ecx = c.eax + c.edi * 1;  // 004ACBAD lea ecx, [eax+edi*1]
        goto loc_004ACBC7;  // 004ACBB0 jmp 0x004ACBC7
    }
    c.ecx = c.esi + 0x3u;  // 004ACBB2 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004ACBB5 push ecx
    Push(c, c.esi);  // 004ACBB6 push esi
    c.ecx = c.esp + 0x20u;  // 004ACBB7 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x004ACBC0);  // 004ACBBB call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 004ACBC0 mov edx, [esp+0x18]
    c.ecx = c.edx + c.edi * 1;  // 004ACBC4 lea ecx, [edx+edi*1]
loc_004ACBC7:
    c.eax = c.esp + 0x14u;  // 004ACBC7 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004ACBCB push eax
    CallAt(c, 0x0011A170, 0x004ACBD1);  // 004ACBCC call 0x0011A170
    Push(c, 0x833070u);  // 004ACBD1 push 0x833070
    Push(c, c.eax);  // 004ACBD6 push eax
    W8(c.esp + 0x100u, uint8_t(0x1Cu));  // 004ACBD7 mov byte ptr [esp+0x100], 0x1C
    CallAt(c, 0x0011D7C0, 0x004ACBE4);  // 004ACBDF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004ACBE4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004ACBE7 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004ACBEB mov bl, al
    W8(c.esp + 0xF8u, uint8_t(0x14u));  // 004ACBED mov byte ptr [esp+0xF8], 0x14
    CallAt(c, 0x0011D640, 0x004ACBFA);  // 004ACBF5 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = c.esp + 0x18u;  // 004ACBFC lea ecx, [esp+0x18]
    if (ua != 0) {  // 004ACC00 jz 0x004ACCB8
        LoadSS(c, 0, R32(0x7FCA6Cu));  // 004ACC06 movss xmm0, dword ptr [0x007FCA6C]
        W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 004ACC0E movss [esp+0xCC], xmm0
        LoadSS(c, 0, R32(0x7FCA68u));  // 004ACC17 movss xmm0, dword ptr [0x007FCA68]
        W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 004ACC1F movss [esp+0xD0], xmm0
        LoadSS(c, 0, R32(0x7FCA64u));  // 004ACC28 movss xmm0, dword ptr [0x007FCA64]
        Push(c, c.ebp);  // 004ACC30 push ebp
        W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 004ACC31 movss [esp+0xD8], xmm0
        CallAt(c, 0x0045CB70, 0x004ACC3F);  // 004ACC3A call 0x0045CB70
        c.eax = R32(c.eax);  // 004ACC3F mov eax, [eax]
        Push(c, 0x0u);  // 004ACC41 push 0x00
        Push(c, 0x0u);  // 004ACC43 push 0x00
        Push(c, 0x3DCCCCCDu);  // 004ACC45 push 0x3DCCCCCD
        c.ecx = c.esp + 0xD8u;  // 004ACC4A lea ecx, [esp+0xD8]
        Push(c, c.ecx);  // 004ACC51 push ecx
        Push(c, c.eax);  // 004ACC52 push eax
        CallAt(c, R32(0x922794u), 0x004ACC59);  // 004ACC53 call [0x00922794]
        LoadSS(c, 0, R32(0x7FCA60u));  // 004ACC59 movss xmm0, dword ptr [0x007FCA60]
        W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 004ACC61 movss [esp+0xF8], xmm0
        LoadSS(c, 0, R32(0x7FCA5Cu));  // 004ACC6A movss xmm0, dword ptr [0x007FCA5C]
        c.esp = c.esp + 0x14u;  // 004ACC72 add esp, 0x14
        W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 004ACC75 movss [esp+0xE8], xmm0
        LoadSS(c, 0, R32(0x7FCA58u));  // 004ACC7E movss xmm0, dword ptr [0x007FCA58]
        Push(c, c.ebp);  // 004ACC86 push ebp
        c.ecx = c.esp + 0x1Cu;  // 004ACC87 lea ecx, [esp+0x1C]
        W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 004ACC8B movss [esp+0xF0], xmm0
        CallAt(c, 0x0045CB70, 0x004ACC99);  // 004ACC94 call 0x0045CB70
        c.eax = R32(c.eax);  // 004ACC99 mov eax, [eax]
        Push(c, 0x0u);  // 004ACC9B push 0x00
        Push(c, 0x0u);  // 004ACC9D push 0x00
        Push(c, 0x3DCCCCCDu);  // 004ACC9F push 0x3DCCCCCD
        c.edx = c.esp + 0xF0u;  // 004ACCA4 lea edx, [esp+0xF0]
        Push(c, c.edx);  // 004ACCAB push edx
        Push(c, c.eax);  // 004ACCAC push eax
        CallAt(c, R32(0x9227A8u), 0x004ACCB3);  // 004ACCAD call [0x009227A8]
        c.esp = c.esp + 0x14u;  // 004ACCB3 add esp, 0x14
        goto loc_004ACD13;  // 004ACCB6 jmp 0x004ACD13
    }
    c.eax = c.esp + 0x50u;  // 004ACCB8 lea eax, [esp+0x50]
    Push(c, c.eax);  // 004ACCBC push eax
    Push(c, c.ebp);  // 004ACCBD push ebp
    CallAt(c, 0x0045CB70, 0x004ACCC3);  // 004ACCBE call 0x0045CB70
    c.ecx = c.eax;  // 004ACCC3 mov ecx, eax
    CallAt(c, 0x0011A170, 0x004ACCCA);  // 004ACCC5 call 0x0011A170
    Push(c, 0x7FCA50u);  // 004ACCCA push 0x7FCA50
    Push(c, c.eax);  // 004ACCCF push eax
    W8(c.esp + 0x100u, uint8_t(0x1Du));  // 004ACCD0 mov byte ptr [esp+0x100], 0x1D
    CallAt(c, 0x0011D7C0, 0x004ACCDD);  // 004ACCD8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 004ACCDD add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004ACCE0 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 004ACCE2 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFFu) != 0 ? 0xFFu : 0u);  // 004ACCE4 sbb bl, bl (the carry of the neg: the value was not 0)
    c.ecx = c.esp + 0x50u;  // 004ACCE6 lea ecx, [esp+0x50]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 004ACCEA inc bl
    W8(c.esp + 0xF8u, uint8_t(0x14u));  // 004ACCEC mov byte ptr [esp+0xF8], 0x14
    CallAt(c, 0x0011D640, 0x004ACCF9);  // 004ACCF4 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004ACD13;  // 004ACCFB jz 0x004ACD13
    Push(c, c.ebp);  // 004ACCFD push ebp
    c.ecx = c.esp + 0x1Cu;  // 004ACCFE lea ecx, [esp+0x1C]
    CallAt(c, 0x0045CB70, 0x004ACD07);  // 004ACD02 call 0x0045CB70
    c.eax = R32(c.eax);  // 004ACD07 mov eax, [eax]
    Push(c, c.eax);  // 004ACD09 push eax
    CallAt(c, R32(0x922540u), 0x004ACD10);  // 004ACD0A call [0x00922540]
    c.esp = c.esp + 0x4u;  // 004ACD10 add esp, 0x04
loc_004ACD13:
    c.ecx = R32(c.esp + 0x20u);  // 004ACD13 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 004ACD17 inc esi
    c.eax = 0u;  // 004ACD18 xor eax, eax
    c.edi = c.edi + 0x4u;  // 004ACD1A add edi, 0x04
    c.edx = c.esi - 0x1u;  // 004ACD1D lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 004ACD22 setl al
    if (c.eax != 0) goto loc_004AC408;  // 004ACD27 jnz 0x004AC408
loc_004ACD2D:
    c.eax = R32(0x921D04u);  // 004ACD2D mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004ACD34 jz 0x004ACD3B
        c.esi = c.eax + 0x4u;  // 004ACD36 lea esi, [eax+0x04]
        goto loc_004ACD3D;  // 004ACD39 jmp 0x004ACD3D
    }
    c.esi = 0u;  // 004ACD3B xor esi, esi
loc_004ACD3D:
    Push(c, c.ecx);  // 004ACD3D push ecx
    c.ecx = c.esp;  // 004ACD3E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004ACD40 mov [esp+0x18], esp
    Push(c, 0x7FA45Cu);  // 004ACD44 push 0x7FA45C
    CallAt(c, 0x0011EB50, 0x004ACD4E);  // 004ACD49 call 0x0011EB50
    Push(c, c.ecx);  // 004ACD4E push ecx
    c.ecx = R32(c.esi);  // 004ACD4F mov ecx, [esi]
    c.eax = c.esp;  // 004ACD51 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004ACD53 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004ACD57 mov [eax], ecx
    CallAt(c, 0x0047DAC0, 0x004ACD5E);  // 004ACD59 call 0x0047DAC0
    c.eax = R32(0x921D04u);  // 004ACD5E mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004ACD63 add esp, 0x08
    if (c.eax != 0) {  // 004ACD68 jz 0x004ACD6F
        c.esi = c.eax + 0x4u;  // 004ACD6A lea esi, [eax+0x04]
        goto loc_004ACD71;  // 004ACD6D jmp 0x004ACD71
    }
    c.esi = 0u;  // 004ACD6F xor esi, esi
loc_004ACD71:
    Push(c, c.ecx);  // 004ACD71 push ecx
    W32(c.esp + 0x18u, c.esp);  // 004ACD72 mov [esp+0x18], esp
    c.eax = c.esp;  // 004ACD76 mov eax, esp
    Push(c, c.ecx);  // 004ACD78 push ecx
    c.ecx = c.esp;  // 004ACD79 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004ACD7B mov [esp+0x1C], esp
    Push(c, 0x7F8C94u);  // 004ACD7F push 0x7F8C94
    W8(c.eax, uint8_t(0x0u));  // 004ACD84 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004ACD8C);  // 004ACD87 call 0x0011EB50
    Push(c, c.ecx);  // 004ACD8C push ecx
    c.ecx = c.esp;  // 004ACD8D mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 004ACD8F mov [esp+0x44], esp
    Push(c, 0x0u);  // 004ACD93 push 0x00
    W8(c.esp + 0x108u, uint8_t(0x1Eu));  // 004ACD95 mov byte ptr [esp+0x108], 0x1E
    CallAt(c, 0x0011D5D0, 0x004ACDA2);  // 004ACD9D call 0x0011D5D0
    c.edx = R32(c.esi);  // 004ACDA2 mov edx, [esi]
    Push(c, c.ecx);  // 004ACDA4 push ecx
    c.eax = c.esp;  // 004ACDA5 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004ACDA7 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 004ACDAB mov [eax], edx
    W8(c.esp + 0x108u, uint8_t(0x14u));  // 004ACDAD mov byte ptr [esp+0x108], 0x14
    CallAt(c, 0x004745D0, 0x004ACDBA);  // 004ACDB5 call 0x004745D0
    c.eax = R32(0x921D04u);  // 004ACDBA mov eax, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 004ACDBF add esp, 0x10
    if (c.eax != 0) {  // 004ACDC4 jz 0x004ACDCB
        c.esi = c.eax + 0x4u;  // 004ACDC6 lea esi, [eax+0x04]
        goto loc_004ACDCD;  // 004ACDC9 jmp 0x004ACDCD
    }
    c.esi = 0u;  // 004ACDCB xor esi, esi
loc_004ACDCD:
    Push(c, c.ecx);  // 004ACDCD push ecx
    c.ecx = c.esp;  // 004ACDCE mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 004ACDD0 mov [esp+0x18], esp
    Push(c, 0x7FA44Cu);  // 004ACDD4 push 0x7FA44C
    CallAt(c, 0x0011EB50, 0x004ACDDE);  // 004ACDD9 call 0x0011EB50
    Push(c, c.ecx);  // 004ACDDE push ecx
    c.ecx = R32(c.esi);  // 004ACDDF mov ecx, [esi]
    c.eax = c.esp;  // 004ACDE1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004ACDE3 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004ACDE7 mov [eax], ecx
    CallAt(c, 0x0047DAC0, 0x004ACDEE);  // 004ACDE9 call 0x0047DAC0
    c.esp = c.esp + 0x8u;  // 004ACDEE add esp, 0x08
    CallAt(c, 0x0048E590, 0x004ACDF6);  // 004ACDF1 call 0x0048E590
    c.eax = R32(c.esp + 0x18u);  // 004ACDF6 mov eax, [esp+0x18]
    ua = c.eax;
    W8(c.esp + 0xF8u, uint8_t(0x11u));  // 004ACDFC mov byte ptr [esp+0xF8], 0x11
    if (ua != 0) {  // 004ACE04 jz 0x004ACE0F
        Push(c, c.eax);  // 004ACE06 push eax
        CallAt(c, 0x002F5E10, 0x004ACE0C);  // 004ACE07 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004ACE0C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 004ACE0F mov eax, [esp+0x3C]
    ua = c.eax;
    W32(c.esp + 0xF8u, 0xFFFFFFFFu);  // 004ACE15 mov dword ptr [esp+0xF8], 0xFFFFFFFF
    if (ua != 0) {  // 004ACE20 jz 0x004ACE2B
        Push(c, c.eax);  // 004ACE22 push eax
        CallAt(c, 0x002F5E10, 0x004ACE28);  // 004ACE23 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004ACE28 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xF0u);  // 004ACE2B mov ecx, [esp+0xF0]
    c.edi = Pop(c);  // 004ACE32 pop edi
    c.esi = Pop(c);  // 004ACE33 pop esi
    c.ebp = Pop(c);  // 004ACE34 pop ebp
    W32(c.fs_base, c.ecx);  // 004ACE35 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004ACE3C pop ebx
    c.esp = c.esp + 0xECu;  // 004ACE3D add esp, 0xEC
    return Ret(c);  // 004ACE43 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0046EE10) { decomp::BroLvl_oran_zones_zone_override_Wait_46EE10(ctx); }
DECOMP_FUNC(0047E1B0) { decomp::BroLvl_oran_ConvoyPlayerRide_WaitLoop_47E1B0(ctx); }
DECOMP_FUNC(004820E0) { decomp::BroLvl_oran_WaitTillLoop_4820E0(ctx); }
DECOMP_FUNC(004837C0) { decomp::BroLvl_oran_NewtonSniperShot_WaitTill_4837C0(ctx); }
DECOMP_FUNC(004A1450) { decomp::BroLvl_oran_Event4Hangar2_WaitFramesLoop_4A1450(ctx); }
DECOMP_FUNC(004A7B90) { decomp::BroLvl_oran_CheckpointEvent5_WaitOnObjectLoop_4A7B90(ctx); }
DECOMP_FUNC(004AB870) { decomp::BroLvl_oran_CheckpointBarracks_WaitOnObjectLoop_4AB870(ctx); }
