// game / g_main, agent 1 round 94: the script strings and the game's frame
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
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

// GScr_LoadConsts (002557C0): () the script strings the game code uses made once ([0x98AD59]): each text (active, activate, angle deltas and on) hashed, entered in the name map and kept in its global
void GScr_LoadConsts(X86Context& c) {
    Push(c, c.ecx);  // 002557C0 push ecx
    SetLow8(c.eax, uint32_t(R8(0x98AD59u)));  // 002557C1 mov al, byte ptr [0x0098AD59]
    if ((c.eax & 0xFF) == 0) {  // 002557C8 jnz 0x00257DDD
        Push(c, c.esi);  // 002557CE push esi
        c.edx = 0x83AECCu;  // 002557CF mov edx, 0x83AECC
        W8(0x98AD59u, uint8_t(0x1u));  // 002557D4 mov byte ptr [0x0098AD59], 0x01
        CallAt(c, 0x00292FE0, 0x002557E0);  // 002557DB call 0x00292FE0
        Push(c, 0x83AECCu);  // 002557E0 push 0x83AECC
        c.esi = c.eax;  // 002557E5 mov esi, eax
        CallAt(c, 0x002F5470, 0x002557EC);  // 002557E7 call 0x002F5470
        Push(c, 0x83AECCu);  // 002557EC push 0x83AECC
        Push(c, c.eax);  // 002557F1 push eax
        CallAt(c, 0x00300B30, 0x002557F7);  // 002557F2 call 0x00300B30
        c.edx = 0x83AEC0u;  // 002557F7 mov edx, 0x83AEC0
        W32(0x97A654u, c.esi);  // 002557FC mov [0x0097A654], esi
        CallAt(c, 0x00292FE0, 0x00255807);  // 00255802 call 0x00292FE0
        Push(c, 0x83AEC0u);  // 00255807 push 0x83AEC0
        c.esi = c.eax;  // 0025580C mov esi, eax
        CallAt(c, 0x002F5470, 0x00255813);  // 0025580E call 0x002F5470
        Push(c, 0x83AEC0u);  // 00255813 push 0x83AEC0
        Push(c, c.eax);  // 00255818 push eax
        CallAt(c, 0x00300B30, 0x0025581E);  // 00255819 call 0x00300B30
        c.edx = 0x83AEB0u;  // 0025581E mov edx, 0x83AEB0
        W32(0x97A650u, c.esi);  // 00255823 mov [0x0097A650], esi
        CallAt(c, 0x00292FE0, 0x0025582E);  // 00255829 call 0x00292FE0
        Push(c, 0x83AEB0u);  // 0025582E push 0x83AEB0
        c.esi = c.eax;  // 00255833 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025583A);  // 00255835 call 0x002F5470
        Push(c, 0x83AEB0u);  // 0025583A push 0x83AEB0
        Push(c, c.eax);  // 0025583F push eax
        CallAt(c, 0x00300B30, 0x00255845);  // 00255840 call 0x00300B30
        c.edx = 0x83AEA4u;  // 00255845 mov edx, 0x83AEA4
        W32(0x97A658u, c.esi);  // 0025584A mov [0x0097A658], esi
        CallAt(c, 0x00292FE0, 0x00255855);  // 00255850 call 0x00292FE0
        Push(c, 0x83AEA4u);  // 00255855 push 0x83AEA4
        c.esi = c.eax;  // 0025585A mov esi, eax
        CallAt(c, 0x002F5470, 0x00255861);  // 0025585C call 0x002F5470
        Push(c, 0x83AEA4u);  // 00255861 push 0x83AEA4
        Push(c, c.eax);  // 00255866 push eax
        CallAt(c, 0x00300B30, 0x0025586C);  // 00255867 call 0x00300B30
        c.edx = 0x83AE9Cu;  // 0025586C mov edx, 0x83AE9C
        W32(0x97A65Cu, c.esi);  // 00255871 mov [0x0097A65C], esi
        CallAt(c, 0x00292FE0, 0x0025587C);  // 00255877 call 0x00292FE0
        Push(c, 0x83AE9Cu);  // 0025587C push 0x83AE9C
        c.esi = c.eax;  // 00255881 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255888);  // 00255883 call 0x002F5470
        Push(c, 0x83AE9Cu);  // 00255888 push 0x83AE9C
        Push(c, c.eax);  // 0025588D push eax
        CallAt(c, 0x00300B30, 0x00255893);  // 0025588E call 0x00300B30
        c.edx = 0x83AE94u;  // 00255893 mov edx, 0x83AE94
        W32(0x97A660u, c.esi);  // 00255898 mov [0x0097A660], esi
        CallAt(c, 0x00292FE0, 0x002558A3);  // 0025589E call 0x00292FE0
        Push(c, 0x83AE94u);  // 002558A3 push 0x83AE94
        c.esi = c.eax;  // 002558A8 mov esi, eax
        CallAt(c, 0x002F5470, 0x002558AF);  // 002558AA call 0x002F5470
        c.esp = c.esp + 0x40u;  // 002558AF add esp, 0x40
        Push(c, 0x83AE94u);  // 002558B2 push 0x83AE94
        Push(c, c.eax);  // 002558B7 push eax
        CallAt(c, 0x00300B30, 0x002558BD);  // 002558B8 call 0x00300B30
        c.edx = 0x83AE8Cu;  // 002558BD mov edx, 0x83AE8C
        W32(0x97A664u, c.esi);  // 002558C2 mov [0x0097A664], esi
        CallAt(c, 0x00292FE0, 0x002558CD);  // 002558C8 call 0x00292FE0
        Push(c, 0x83AE8Cu);  // 002558CD push 0x83AE8C
        c.esi = c.eax;  // 002558D2 mov esi, eax
        CallAt(c, 0x002F5470, 0x002558D9);  // 002558D4 call 0x002F5470
        Push(c, 0x83AE8Cu);  // 002558D9 push 0x83AE8C
        Push(c, c.eax);  // 002558DE push eax
        CallAt(c, 0x00300B30, 0x002558E4);  // 002558DF call 0x00300B30
        c.edx = 0x83AE84u;  // 002558E4 mov edx, 0x83AE84
        W32(0x97A668u, c.esi);  // 002558E9 mov [0x0097A668], esi
        CallAt(c, 0x00292FE0, 0x002558F4);  // 002558EF call 0x00292FE0
        Push(c, 0x83AE84u);  // 002558F4 push 0x83AE84
        c.esi = c.eax;  // 002558F9 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255900);  // 002558FB call 0x002F5470
        Push(c, 0x83AE84u);  // 00255900 push 0x83AE84
        Push(c, c.eax);  // 00255905 push eax
        CallAt(c, 0x00300B30, 0x0025590B);  // 00255906 call 0x00300B30
        c.edx = 0x83AE7Cu;  // 0025590B mov edx, 0x83AE7C
        W32(0x97A66Cu, c.esi);  // 00255910 mov [0x0097A66C], esi
        CallAt(c, 0x00292FE0, 0x0025591B);  // 00255916 call 0x00292FE0
        Push(c, 0x83AE7Cu);  // 0025591B push 0x83AE7C
        c.esi = c.eax;  // 00255920 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255927);  // 00255922 call 0x002F5470
        Push(c, 0x83AE7Cu);  // 00255927 push 0x83AE7C
        Push(c, c.eax);  // 0025592C push eax
        CallAt(c, 0x00300B30, 0x00255932);  // 0025592D call 0x00300B30
        c.edx = 0x83AE74u;  // 00255932 mov edx, 0x83AE74
        W32(0x97A674u, c.esi);  // 00255937 mov [0x0097A674], esi
        CallAt(c, 0x00292FE0, 0x00255942);  // 0025593D call 0x00292FE0
        Push(c, 0x83AE74u);  // 00255942 push 0x83AE74
        c.esi = c.eax;  // 00255947 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025594E);  // 00255949 call 0x002F5470
        Push(c, 0x83AE74u);  // 0025594E push 0x83AE74
        Push(c, c.eax);  // 00255953 push eax
        CallAt(c, 0x00300B30, 0x00255959);  // 00255954 call 0x00300B30
        c.edx = 0x83AE6Cu;  // 00255959 mov edx, 0x83AE6C
        W32(0x97A678u, c.esi);  // 0025595E mov [0x0097A678], esi
        CallAt(c, 0x00292FE0, 0x00255969);  // 00255964 call 0x00292FE0
        Push(c, 0x83AE6Cu);  // 00255969 push 0x83AE6C
        c.esi = c.eax;  // 0025596E mov esi, eax
        CallAt(c, 0x002F5470, 0x00255975);  // 00255970 call 0x002F5470
        Push(c, 0x83AE6Cu);  // 00255975 push 0x83AE6C
        Push(c, c.eax);  // 0025597A push eax
        CallAt(c, 0x00300B30, 0x00255980);  // 0025597B call 0x00300B30
        c.esp = c.esp + 0x44u;  // 00255980 add esp, 0x44
        c.edx = 0x836254u;  // 00255983 mov edx, 0x836254
        W32(0x97A670u, c.esi);  // 00255988 mov [0x0097A670], esi
        CallAt(c, 0x00292FE0, 0x00255993);  // 0025598E call 0x00292FE0
        Push(c, 0x836254u);  // 00255993 push 0x836254
        c.esi = c.eax;  // 00255998 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025599F);  // 0025599A call 0x002F5470
        Push(c, 0x836254u);  // 0025599F push 0x836254
        Push(c, c.eax);  // 002559A4 push eax
        CallAt(c, 0x00300B30, 0x002559AA);  // 002559A5 call 0x00300B30
        c.edx = 0x83AE60u;  // 002559AA mov edx, 0x83AE60
        W32(0x97A67Cu, c.esi);  // 002559AF mov [0x0097A67C], esi
        CallAt(c, 0x00292FE0, 0x002559BA);  // 002559B5 call 0x00292FE0
        Push(c, 0x83AE60u);  // 002559BA push 0x83AE60
        c.esi = c.eax;  // 002559BF mov esi, eax
        CallAt(c, 0x002F5470, 0x002559C6);  // 002559C1 call 0x002F5470
        Push(c, 0x83AE60u);  // 002559C6 push 0x83AE60
        Push(c, c.eax);  // 002559CB push eax
        CallAt(c, 0x00300B30, 0x002559D1);  // 002559CC call 0x00300B30
        c.edx = 0x831F60u;  // 002559D1 mov edx, 0x831F60
        W32(0x97A680u, c.esi);  // 002559D6 mov [0x0097A680], esi
        CallAt(c, 0x00292FE0, 0x002559E1);  // 002559DC call 0x00292FE0
        Push(c, 0x831F60u);  // 002559E1 push 0x831F60
        c.esi = c.eax;  // 002559E6 mov esi, eax
        CallAt(c, 0x002F5470, 0x002559ED);  // 002559E8 call 0x002F5470
        Push(c, 0x831F60u);  // 002559ED push 0x831F60
        Push(c, c.eax);  // 002559F2 push eax
        CallAt(c, 0x00300B30, 0x002559F8);  // 002559F3 call 0x00300B30
        c.edx = 0x83AE54u;  // 002559F8 mov edx, 0x83AE54
        W32(0x97A684u, c.esi);  // 002559FD mov [0x0097A684], esi
        CallAt(c, 0x00292FE0, 0x00255A08);  // 00255A03 call 0x00292FE0
        Push(c, 0x83AE54u);  // 00255A08 push 0x83AE54
        c.esi = c.eax;  // 00255A0D mov esi, eax
        CallAt(c, 0x002F5470, 0x00255A14);  // 00255A0F call 0x002F5470
        Push(c, 0x83AE54u);  // 00255A14 push 0x83AE54
        Push(c, c.eax);  // 00255A19 push eax
        CallAt(c, 0x00300B30, 0x00255A1F);  // 00255A1A call 0x00300B30
        c.edx = 0x83AE44u;  // 00255A1F mov edx, 0x83AE44
        W32(0x97A688u, c.esi);  // 00255A24 mov [0x0097A688], esi
        CallAt(c, 0x00292FE0, 0x00255A2F);  // 00255A2A call 0x00292FE0
        Push(c, 0x83AE44u);  // 00255A2F push 0x83AE44
        c.esi = c.eax;  // 00255A34 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255A3B);  // 00255A36 call 0x002F5470
        Push(c, 0x83AE44u);  // 00255A3B push 0x83AE44
        Push(c, c.eax);  // 00255A40 push eax
        CallAt(c, 0x00300B30, 0x00255A46);  // 00255A41 call 0x00300B30
        c.edx = 0x83AE3Cu;  // 00255A46 mov edx, 0x83AE3C
        W32(0x97A68Cu, c.esi);  // 00255A4B mov [0x0097A68C], esi
        CallAt(c, 0x00292FE0, 0x00255A56);  // 00255A51 call 0x00292FE0
        Push(c, 0x83AE3Cu);  // 00255A56 push 0x83AE3C
        c.esi = c.eax;  // 00255A5B mov esi, eax
        CallAt(c, 0x002F5470, 0x00255A62);  // 00255A5D call 0x002F5470
        c.esp = c.esp + 0x40u;  // 00255A62 add esp, 0x40
        Push(c, 0x83AE3Cu);  // 00255A65 push 0x83AE3C
        Push(c, c.eax);  // 00255A6A push eax
        CallAt(c, 0x00300B30, 0x00255A70);  // 00255A6B call 0x00300B30
        c.edx = 0x83AE34u;  // 00255A70 mov edx, 0x83AE34
        W32(0x97A690u, c.esi);  // 00255A75 mov [0x0097A690], esi
        CallAt(c, 0x00292FE0, 0x00255A80);  // 00255A7B call 0x00292FE0
        c.esi = c.eax;  // 00255A80 mov esi, eax
        Push(c, 0x83AE34u);  // 00255A82 push 0x83AE34
        CallAt(c, 0x002F5470, 0x00255A8C);  // 00255A87 call 0x002F5470
        Push(c, 0x83AE34u);  // 00255A8C push 0x83AE34
        Push(c, c.eax);  // 00255A91 push eax
        CallAt(c, 0x00300B30, 0x00255A97);  // 00255A92 call 0x00300B30
        c.edx = 0x83AE2Cu;  // 00255A97 mov edx, 0x83AE2C
        W32(0x97A694u, c.esi);  // 00255A9C mov [0x0097A694], esi
        CallAt(c, 0x00292FE0, 0x00255AA7);  // 00255AA2 call 0x00292FE0
        Push(c, 0x83AE2Cu);  // 00255AA7 push 0x83AE2C
        c.esi = c.eax;  // 00255AAC mov esi, eax
        CallAt(c, 0x002F5470, 0x00255AB3);  // 00255AAE call 0x002F5470
        Push(c, 0x83AE2Cu);  // 00255AB3 push 0x83AE2C
        Push(c, c.eax);  // 00255AB8 push eax
        CallAt(c, 0x00300B30, 0x00255ABE);  // 00255AB9 call 0x00300B30
        c.edx = 0x82DCBCu;  // 00255ABE mov edx, 0x82DCBC
        W32(0x97A698u, c.esi);  // 00255AC3 mov [0x0097A698], esi
        CallAt(c, 0x00292FE0, 0x00255ACE);  // 00255AC9 call 0x00292FE0
        Push(c, 0x82DCBCu);  // 00255ACE push 0x82DCBC
        c.esi = c.eax;  // 00255AD3 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255ADA);  // 00255AD5 call 0x002F5470
        Push(c, 0x82DCBCu);  // 00255ADA push 0x82DCBC
        Push(c, c.eax);  // 00255ADF push eax
        CallAt(c, 0x00300B30, 0x00255AE5);  // 00255AE0 call 0x00300B30
        c.edx = 0x83AE20u;  // 00255AE5 mov edx, 0x83AE20
        W32(0x97A69Cu, c.esi);  // 00255AEA mov [0x0097A69C], esi
        CallAt(c, 0x00292FE0, 0x00255AF5);  // 00255AF0 call 0x00292FE0
        Push(c, 0x83AE20u);  // 00255AF5 push 0x83AE20
        c.esi = c.eax;  // 00255AFA mov esi, eax
        CallAt(c, 0x002F5470, 0x00255B01);  // 00255AFC call 0x002F5470
        Push(c, 0x83AE20u);  // 00255B01 push 0x83AE20
        Push(c, c.eax);  // 00255B06 push eax
        CallAt(c, 0x00300B30, 0x00255B0C);  // 00255B07 call 0x00300B30
        c.edx = 0x83AE10u;  // 00255B0C mov edx, 0x83AE10
        W32(0x97A6A0u, c.esi);  // 00255B11 mov [0x0097A6A0], esi
        CallAt(c, 0x00292FE0, 0x00255B1C);  // 00255B17 call 0x00292FE0
        Push(c, 0x83AE10u);  // 00255B1C push 0x83AE10
        c.esi = c.eax;  // 00255B21 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255B28);  // 00255B23 call 0x002F5470
        Push(c, 0x83AE10u);  // 00255B28 push 0x83AE10
        Push(c, c.eax);  // 00255B2D push eax
        CallAt(c, 0x00300B30, 0x00255B33);  // 00255B2E call 0x00300B30
        c.esp = c.esp + 0x44u;  // 00255B33 add esp, 0x44
        c.edx = 0x83AEECu;  // 00255B36 mov edx, 0x83AEEC
        W32(0x97A6A4u, c.esi);  // 00255B3B mov [0x0097A6A4], esi
        CallAt(c, 0x00292FE0, 0x00255B46);  // 00255B41 call 0x00292FE0
        Push(c, 0x83AEECu);  // 00255B46 push 0x83AEEC
        c.esi = c.eax;  // 00255B4B mov esi, eax
        CallAt(c, 0x002F5470, 0x00255B52);  // 00255B4D call 0x002F5470
        Push(c, 0x83AEECu);  // 00255B52 push 0x83AEEC
        Push(c, c.eax);  // 00255B57 push eax
        CallAt(c, 0x00300B30, 0x00255B5D);  // 00255B58 call 0x00300B30
        c.edx = 0x83AE08u;  // 00255B5D mov edx, 0x83AE08
        W32(0x97A6A8u, c.esi);  // 00255B62 mov [0x0097A6A8], esi
        CallAt(c, 0x00292FE0, 0x00255B6D);  // 00255B68 call 0x00292FE0
        Push(c, 0x83AE08u);  // 00255B6D push 0x83AE08
        c.esi = c.eax;  // 00255B72 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255B79);  // 00255B74 call 0x002F5470
        Push(c, 0x83AE08u);  // 00255B79 push 0x83AE08
        Push(c, c.eax);  // 00255B7E push eax
        CallAt(c, 0x00300B30, 0x00255B84);  // 00255B7F call 0x00300B30
        c.edx = 0x83ADFCu;  // 00255B84 mov edx, 0x83ADFC
        W32(0x97A6D8u, c.esi);  // 00255B89 mov [0x0097A6D8], esi
        CallAt(c, 0x00292FE0, 0x00255B94);  // 00255B8F call 0x00292FE0
        Push(c, 0x83ADFCu);  // 00255B94 push 0x83ADFC
        c.esi = c.eax;  // 00255B99 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255BA0);  // 00255B9B call 0x002F5470
        Push(c, 0x83ADFCu);  // 00255BA0 push 0x83ADFC
        Push(c, c.eax);  // 00255BA5 push eax
        CallAt(c, 0x00300B30, 0x00255BAB);  // 00255BA6 call 0x00300B30
        c.edx = 0x83ADECu;  // 00255BAB mov edx, 0x83ADEC
        W32(0x97A6ACu, c.esi);  // 00255BB0 mov [0x0097A6AC], esi
        CallAt(c, 0x00292FE0, 0x00255BBB);  // 00255BB6 call 0x00292FE0
        Push(c, 0x83ADECu);  // 00255BBB push 0x83ADEC
        c.esi = c.eax;  // 00255BC0 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255BC7);  // 00255BC2 call 0x002F5470
        Push(c, 0x83ADECu);  // 00255BC7 push 0x83ADEC
        Push(c, c.eax);  // 00255BCC push eax
        CallAt(c, 0x00300B30, 0x00255BD2);  // 00255BCD call 0x00300B30
        c.edx = 0x83ADDCu;  // 00255BD2 mov edx, 0x83ADDC
        W32(0x97A6B0u, c.esi);  // 00255BD7 mov [0x0097A6B0], esi
        CallAt(c, 0x00292FE0, 0x00255BE2);  // 00255BDD call 0x00292FE0
        c.esi = c.eax;  // 00255BE2 mov esi, eax
        Push(c, 0x83ADDCu);  // 00255BE4 push 0x83ADDC
        CallAt(c, 0x002F5470, 0x00255BEE);  // 00255BE9 call 0x002F5470
        Push(c, 0x83ADDCu);  // 00255BEE push 0x83ADDC
        Push(c, c.eax);  // 00255BF3 push eax
        CallAt(c, 0x00300B30, 0x00255BF9);  // 00255BF4 call 0x00300B30
        c.edx = 0x83ADCCu;  // 00255BF9 mov edx, 0x83ADCC
        W32(0x97A6B4u, c.esi);  // 00255BFE mov [0x0097A6B4], esi
        CallAt(c, 0x00292FE0, 0x00255C09);  // 00255C04 call 0x00292FE0
        Push(c, 0x83ADCCu);  // 00255C09 push 0x83ADCC
        c.esi = c.eax;  // 00255C0E mov esi, eax
        CallAt(c, 0x002F5470, 0x00255C15);  // 00255C10 call 0x002F5470
        c.esp = c.esp + 0x40u;  // 00255C15 add esp, 0x40
        Push(c, 0x83ADCCu);  // 00255C18 push 0x83ADCC
        Push(c, c.eax);  // 00255C1D push eax
        CallAt(c, 0x00300B30, 0x00255C23);  // 00255C1E call 0x00300B30
        c.edx = 0x83ADC0u;  // 00255C23 mov edx, 0x83ADC0
        W32(0x97A6B8u, c.esi);  // 00255C28 mov [0x0097A6B8], esi
        CallAt(c, 0x00292FE0, 0x00255C33);  // 00255C2E call 0x00292FE0
        Push(c, 0x83ADC0u);  // 00255C33 push 0x83ADC0
        c.esi = c.eax;  // 00255C38 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255C3F);  // 00255C3A call 0x002F5470
        Push(c, 0x83ADC0u);  // 00255C3F push 0x83ADC0
        Push(c, c.eax);  // 00255C44 push eax
        CallAt(c, 0x00300B30, 0x00255C4A);  // 00255C45 call 0x00300B30
        c.edx = 0x83ADA8u;  // 00255C4A mov edx, 0x83ADA8
        W32(0x97A6BCu, c.esi);  // 00255C4F mov [0x0097A6BC], esi
        CallAt(c, 0x00292FE0, 0x00255C5A);  // 00255C55 call 0x00292FE0
        Push(c, 0x83ADA8u);  // 00255C5A push 0x83ADA8
        c.esi = c.eax;  // 00255C5F mov esi, eax
        CallAt(c, 0x002F5470, 0x00255C66);  // 00255C61 call 0x002F5470
        Push(c, 0x83ADA8u);  // 00255C66 push 0x83ADA8
        Push(c, c.eax);  // 00255C6B push eax
        CallAt(c, 0x00300B30, 0x00255C71);  // 00255C6C call 0x00300B30
        c.edx = 0x83AD90u;  // 00255C71 mov edx, 0x83AD90
        W32(0x97A6C0u, c.esi);  // 00255C76 mov [0x0097A6C0], esi
        CallAt(c, 0x00292FE0, 0x00255C81);  // 00255C7C call 0x00292FE0
        Push(c, 0x83AD90u);  // 00255C81 push 0x83AD90
        c.esi = c.eax;  // 00255C86 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255C8D);  // 00255C88 call 0x002F5470
        Push(c, 0x83AD90u);  // 00255C8D push 0x83AD90
        Push(c, c.eax);  // 00255C92 push eax
        CallAt(c, 0x00300B30, 0x00255C98);  // 00255C93 call 0x00300B30
        c.edx = 0x83AD84u;  // 00255C98 mov edx, 0x83AD84
        W32(0x97A6C4u, c.esi);  // 00255C9D mov [0x0097A6C4], esi
        CallAt(c, 0x00292FE0, 0x00255CA8);  // 00255CA3 call 0x00292FE0
        Push(c, 0x83AD84u);  // 00255CA8 push 0x83AD84
        c.esi = c.eax;  // 00255CAD mov esi, eax
        CallAt(c, 0x002F5470, 0x00255CB4);  // 00255CAF call 0x002F5470
        Push(c, 0x83AD84u);  // 00255CB4 push 0x83AD84
        Push(c, c.eax);  // 00255CB9 push eax
        CallAt(c, 0x00300B30, 0x00255CBF);  // 00255CBA call 0x00300B30
        c.edx = 0x83AD78u;  // 00255CBF mov edx, 0x83AD78
        W32(0x97A6C8u, c.esi);  // 00255CC4 mov [0x0097A6C8], esi
        CallAt(c, 0x00292FE0, 0x00255CCF);  // 00255CCA call 0x00292FE0
        Push(c, 0x83AD78u);  // 00255CCF push 0x83AD78
        c.esi = c.eax;  // 00255CD4 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255CDB);  // 00255CD6 call 0x002F5470
        Push(c, 0x83AD78u);  // 00255CDB push 0x83AD78
        Push(c, c.eax);  // 00255CE0 push eax
        CallAt(c, 0x00300B30, 0x00255CE6);  // 00255CE1 call 0x00300B30
        c.esp = c.esp + 0x44u;  // 00255CE6 add esp, 0x44
        c.edx = 0x83AD6Cu;  // 00255CE9 mov edx, 0x83AD6C
        W32(0x97A6CCu, c.esi);  // 00255CEE mov [0x0097A6CC], esi
        CallAt(c, 0x00292FE0, 0x00255CF9);  // 00255CF4 call 0x00292FE0
        Push(c, 0x83AD6Cu);  // 00255CF9 push 0x83AD6C
        c.esi = c.eax;  // 00255CFE mov esi, eax
        CallAt(c, 0x002F5470, 0x00255D05);  // 00255D00 call 0x002F5470
        Push(c, 0x83AD6Cu);  // 00255D05 push 0x83AD6C
        Push(c, c.eax);  // 00255D0A push eax
        CallAt(c, 0x00300B30, 0x00255D10);  // 00255D0B call 0x00300B30
        c.edx = 0x83AD60u;  // 00255D10 mov edx, 0x83AD60
        W32(0x97A6D0u, c.esi);  // 00255D15 mov [0x0097A6D0], esi
        CallAt(c, 0x00292FE0, 0x00255D20);  // 00255D1B call 0x00292FE0
        Push(c, 0x83AD60u);  // 00255D20 push 0x83AD60
        c.esi = c.eax;  // 00255D25 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255D2C);  // 00255D27 call 0x002F5470
        Push(c, 0x83AD60u);  // 00255D2C push 0x83AD60
        Push(c, c.eax);  // 00255D31 push eax
        CallAt(c, 0x00300B30, 0x00255D37);  // 00255D32 call 0x00300B30
        W32(0x97A6D4u, c.esi);  // 00255D37 mov [0x0097A6D4], esi
        c.edx = 0x83AD54u;  // 00255D3D mov edx, 0x83AD54
        CallAt(c, 0x00292FE0, 0x00255D47);  // 00255D42 call 0x00292FE0
        Push(c, 0x83AD54u);  // 00255D47 push 0x83AD54
        c.esi = c.eax;  // 00255D4C mov esi, eax
        CallAt(c, 0x002F5470, 0x00255D53);  // 00255D4E call 0x002F5470
        Push(c, 0x83AD54u);  // 00255D53 push 0x83AD54
        Push(c, c.eax);  // 00255D58 push eax
        CallAt(c, 0x00300B30, 0x00255D5E);  // 00255D59 call 0x00300B30
        c.edx = 0x83AD40u;  // 00255D5E mov edx, 0x83AD40
        W32(0x97A6DCu, c.esi);  // 00255D63 mov [0x0097A6DC], esi
        CallAt(c, 0x00292FE0, 0x00255D6E);  // 00255D69 call 0x00292FE0
        Push(c, 0x83AD40u);  // 00255D6E push 0x83AD40
        c.esi = c.eax;  // 00255D73 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255D7A);  // 00255D75 call 0x002F5470
        Push(c, 0x83AD40u);  // 00255D7A push 0x83AD40
        Push(c, c.eax);  // 00255D7F push eax
        CallAt(c, 0x00300B30, 0x00255D85);  // 00255D80 call 0x00300B30
        c.edx = 0x83AD30u;  // 00255D85 mov edx, 0x83AD30
        W32(0x97A6E0u, c.esi);  // 00255D8A mov [0x0097A6E0], esi
        CallAt(c, 0x00292FE0, 0x00255D95);  // 00255D90 call 0x00292FE0
        Push(c, 0x83AD30u);  // 00255D95 push 0x83AD30
        c.esi = c.eax;  // 00255D9A mov esi, eax
        CallAt(c, 0x002F5470, 0x00255DA1);  // 00255D9C call 0x002F5470
        Push(c, 0x83AD30u);  // 00255DA1 push 0x83AD30
        Push(c, c.eax);  // 00255DA6 push eax
        CallAt(c, 0x00300B30, 0x00255DAC);  // 00255DA7 call 0x00300B30
        c.edx = 0x83AD20u;  // 00255DAC mov edx, 0x83AD20
        W32(0x97A6E4u, c.esi);  // 00255DB1 mov [0x0097A6E4], esi
        CallAt(c, 0x00292FE0, 0x00255DBC);  // 00255DB7 call 0x00292FE0
        Push(c, 0x83AD20u);  // 00255DBC push 0x83AD20
        c.esi = c.eax;  // 00255DC1 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255DC8);  // 00255DC3 call 0x002F5470
        c.esp = c.esp + 0x40u;  // 00255DC8 add esp, 0x40
        Push(c, 0x83AD20u);  // 00255DCB push 0x83AD20
        Push(c, c.eax);  // 00255DD0 push eax
        CallAt(c, 0x00300B30, 0x00255DD6);  // 00255DD1 call 0x00300B30
        c.edx = 0x83AD18u;  // 00255DD6 mov edx, 0x83AD18
        W32(0x97A6E8u, c.esi);  // 00255DDB mov [0x0097A6E8], esi
        CallAt(c, 0x00292FE0, 0x00255DE6);  // 00255DE1 call 0x00292FE0
        Push(c, 0x83AD18u);  // 00255DE6 push 0x83AD18
        c.esi = c.eax;  // 00255DEB mov esi, eax
        CallAt(c, 0x002F5470, 0x00255DF2);  // 00255DED call 0x002F5470
        Push(c, 0x83AD18u);  // 00255DF2 push 0x83AD18
        Push(c, c.eax);  // 00255DF7 push eax
        CallAt(c, 0x00300B30, 0x00255DFD);  // 00255DF8 call 0x00300B30
        c.edx = 0x83AD10u;  // 00255DFD mov edx, 0x83AD10
        W32(0x97A6ECu, c.esi);  // 00255E02 mov [0x0097A6EC], esi
        CallAt(c, 0x00292FE0, 0x00255E0D);  // 00255E08 call 0x00292FE0
        Push(c, 0x83AD10u);  // 00255E0D push 0x83AD10
        c.esi = c.eax;  // 00255E12 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255E19);  // 00255E14 call 0x002F5470
        Push(c, 0x83AD10u);  // 00255E19 push 0x83AD10
        Push(c, c.eax);  // 00255E1E push eax
        CallAt(c, 0x00300B30, 0x00255E24);  // 00255E1F call 0x00300B30
        c.edx = 0x82B690u;  // 00255E24 mov edx, 0x82B690
        W32(0x97A6F0u, c.esi);  // 00255E29 mov [0x0097A6F0], esi
        CallAt(c, 0x00292FE0, 0x00255E34);  // 00255E2F call 0x00292FE0
        Push(c, 0x82B690u);  // 00255E34 push 0x82B690
        c.esi = c.eax;  // 00255E39 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255E40);  // 00255E3B call 0x002F5470
        Push(c, 0x82B690u);  // 00255E40 push 0x82B690
        Push(c, c.eax);  // 00255E45 push eax
        CallAt(c, 0x00300B30, 0x00255E4B);  // 00255E46 call 0x00300B30
        c.edx = 0x83AD00u;  // 00255E4B mov edx, 0x83AD00
        W32(0x97A6F4u, c.esi);  // 00255E50 mov [0x0097A6F4], esi
        CallAt(c, 0x00292FE0, 0x00255E5B);  // 00255E56 call 0x00292FE0
        Push(c, 0x83AD00u);  // 00255E5B push 0x83AD00
        c.esi = c.eax;  // 00255E60 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255E67);  // 00255E62 call 0x002F5470
        Push(c, 0x83AD00u);  // 00255E67 push 0x83AD00
        Push(c, c.eax);  // 00255E6C push eax
        CallAt(c, 0x00300B30, 0x00255E72);  // 00255E6D call 0x00300B30
        c.edx = 0x83ACF0u;  // 00255E72 mov edx, 0x83ACF0
        W32(0x97A6F8u, c.esi);  // 00255E77 mov [0x0097A6F8], esi
        CallAt(c, 0x00292FE0, 0x00255E82);  // 00255E7D call 0x00292FE0
        Push(c, 0x83ACF0u);  // 00255E82 push 0x83ACF0
        c.esi = c.eax;  // 00255E87 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255E8E);  // 00255E89 call 0x002F5470
        Push(c, 0x83ACF0u);  // 00255E8E push 0x83ACF0
        Push(c, c.eax);  // 00255E93 push eax
        CallAt(c, 0x00300B30, 0x00255E99);  // 00255E94 call 0x00300B30
        c.esp = c.esp + 0x44u;  // 00255E99 add esp, 0x44
        c.edx = 0x83ACD8u;  // 00255E9C mov edx, 0x83ACD8
        W32(0x97A6FCu, c.esi);  // 00255EA1 mov [0x0097A6FC], esi
        CallAt(c, 0x00292FE0, 0x00255EAC);  // 00255EA7 call 0x00292FE0
        Push(c, 0x83ACD8u);  // 00255EAC push 0x83ACD8
        c.esi = c.eax;  // 00255EB1 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255EB8);  // 00255EB3 call 0x002F5470
        Push(c, 0x83ACD8u);  // 00255EB8 push 0x83ACD8
        Push(c, c.eax);  // 00255EBD push eax
        CallAt(c, 0x00300B30, 0x00255EC3);  // 00255EBE call 0x00300B30
        c.edx = 0x83ACCCu;  // 00255EC3 mov edx, 0x83ACCC
        W32(0x97A700u, c.esi);  // 00255EC8 mov [0x0097A700], esi
        CallAt(c, 0x00292FE0, 0x00255ED3);  // 00255ECE call 0x00292FE0
        Push(c, 0x83ACCCu);  // 00255ED3 push 0x83ACCC
        c.esi = c.eax;  // 00255ED8 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255EDF);  // 00255EDA call 0x002F5470
        Push(c, 0x83ACCCu);  // 00255EDF push 0x83ACCC
        Push(c, c.eax);  // 00255EE4 push eax
        CallAt(c, 0x00300B30, 0x00255EEA);  // 00255EE5 call 0x00300B30
        c.edx = 0x83ACC4u;  // 00255EEA mov edx, 0x83ACC4
        W32(0x97A704u, c.esi);  // 00255EEF mov [0x0097A704], esi
        CallAt(c, 0x00292FE0, 0x00255EFA);  // 00255EF5 call 0x00292FE0
        Push(c, 0x83ACC4u);  // 00255EFA push 0x83ACC4
        c.esi = c.eax;  // 00255EFF mov esi, eax
        CallAt(c, 0x002F5470, 0x00255F06);  // 00255F01 call 0x002F5470
        Push(c, 0x83ACC4u);  // 00255F06 push 0x83ACC4
        Push(c, c.eax);  // 00255F0B push eax
        CallAt(c, 0x00300B30, 0x00255F11);  // 00255F0C call 0x00300B30
        c.edx = 0x83ACBCu;  // 00255F11 mov edx, 0x83ACBC
        W32(0x97A708u, c.esi);  // 00255F16 mov [0x0097A708], esi
        CallAt(c, 0x00292FE0, 0x00255F21);  // 00255F1C call 0x00292FE0
        Push(c, 0x83ACBCu);  // 00255F21 push 0x83ACBC
        c.esi = c.eax;  // 00255F26 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255F2D);  // 00255F28 call 0x002F5470
        Push(c, 0x83ACBCu);  // 00255F2D push 0x83ACBC
        Push(c, c.eax);  // 00255F32 push eax
        CallAt(c, 0x00300B30, 0x00255F38);  // 00255F33 call 0x00300B30
        c.edx = 0x8325DCu;  // 00255F38 mov edx, 0x8325DC
        W32(0x97A70Cu, c.esi);  // 00255F3D mov [0x0097A70C], esi
        CallAt(c, 0x00292FE0, 0x00255F48);  // 00255F43 call 0x00292FE0
        Push(c, 0x8325DCu);  // 00255F48 push 0x8325DC
        c.esi = c.eax;  // 00255F4D mov esi, eax
        CallAt(c, 0x002F5470, 0x00255F54);  // 00255F4F call 0x002F5470
        Push(c, 0x8325DCu);  // 00255F54 push 0x8325DC
        Push(c, c.eax);  // 00255F59 push eax
        CallAt(c, 0x00300B30, 0x00255F5F);  // 00255F5A call 0x00300B30
        c.edx = 0x83B7C4u;  // 00255F5F mov edx, 0x83B7C4
        W32(0x97A710u, c.esi);  // 00255F64 mov [0x0097A710], esi
        CallAt(c, 0x00292FE0, 0x00255F6F);  // 00255F6A call 0x00292FE0
        Push(c, 0x83B7C4u);  // 00255F6F push 0x83B7C4
        c.esi = c.eax;  // 00255F74 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255F7B);  // 00255F76 call 0x002F5470
        c.esp = c.esp + 0x40u;  // 00255F7B add esp, 0x40
        Push(c, 0x83B7C4u);  // 00255F7E push 0x83B7C4
        Push(c, c.eax);  // 00255F83 push eax
        CallAt(c, 0x00300B30, 0x00255F89);  // 00255F84 call 0x00300B30
        c.edx = 0x83ACB0u;  // 00255F89 mov edx, 0x83ACB0
        W32(0x97A714u, c.esi);  // 00255F8E mov [0x0097A714], esi
        CallAt(c, 0x00292FE0, 0x00255F99);  // 00255F94 call 0x00292FE0
        Push(c, 0x83ACB0u);  // 00255F99 push 0x83ACB0
        c.esi = c.eax;  // 00255F9E mov esi, eax
        CallAt(c, 0x002F5470, 0x00255FA5);  // 00255FA0 call 0x002F5470
        Push(c, 0x83ACB0u);  // 00255FA5 push 0x83ACB0
        Push(c, c.eax);  // 00255FAA push eax
        CallAt(c, 0x00300B30, 0x00255FB0);  // 00255FAB call 0x00300B30
        c.edx = 0x83ACA0u;  // 00255FB0 mov edx, 0x83ACA0
        W32(0x97A718u, c.esi);  // 00255FB5 mov [0x0097A718], esi
        CallAt(c, 0x00292FE0, 0x00255FC0);  // 00255FBB call 0x00292FE0
        Push(c, 0x83ACA0u);  // 00255FC0 push 0x83ACA0
        c.esi = c.eax;  // 00255FC5 mov esi, eax
        CallAt(c, 0x002F5470, 0x00255FCC);  // 00255FC7 call 0x002F5470
        Push(c, 0x83ACA0u);  // 00255FCC push 0x83ACA0
        Push(c, c.eax);  // 00255FD1 push eax
        CallAt(c, 0x00300B30, 0x00255FD7);  // 00255FD2 call 0x00300B30
        c.edx = 0x83AC94u;  // 00255FD7 mov edx, 0x83AC94
        W32(0x97A71Cu, c.esi);  // 00255FDC mov [0x0097A71C], esi
        CallAt(c, 0x00292FE0, 0x00255FE7);  // 00255FE2 call 0x00292FE0
        Push(c, 0x83AC94u);  // 00255FE7 push 0x83AC94
        c.esi = c.eax;  // 00255FEC mov esi, eax
        CallAt(c, 0x002F5470, 0x00255FF3);  // 00255FEE call 0x002F5470
        Push(c, 0x83AC94u);  // 00255FF3 push 0x83AC94
        Push(c, c.eax);  // 00255FF8 push eax
        CallAt(c, 0x00300B30, 0x00255FFE);  // 00255FF9 call 0x00300B30
        c.edx = 0x83AC88u;  // 00255FFE mov edx, 0x83AC88
        W32(0x97A720u, c.esi);  // 00256003 mov [0x0097A720], esi
        CallAt(c, 0x00292FE0, 0x0025600E);  // 00256009 call 0x00292FE0
        Push(c, 0x83AC88u);  // 0025600E push 0x83AC88
        c.esi = c.eax;  // 00256013 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025601A);  // 00256015 call 0x002F5470
        Push(c, 0x83AC88u);  // 0025601A push 0x83AC88
        Push(c, c.eax);  // 0025601F push eax
        CallAt(c, 0x00300B30, 0x00256025);  // 00256020 call 0x00300B30
        c.edx = 0x8367A4u;  // 00256025 mov edx, 0x8367A4
        W32(0x97A724u, c.esi);  // 0025602A mov [0x0097A724], esi
        CallAt(c, 0x00292FE0, 0x00256035);  // 00256030 call 0x00292FE0
        Push(c, 0x8367A4u);  // 00256035 push 0x8367A4
        c.esi = c.eax;  // 0025603A mov esi, eax
        CallAt(c, 0x002F5470, 0x00256041);  // 0025603C call 0x002F5470
        Push(c, 0x8367A4u);  // 00256041 push 0x8367A4
        Push(c, c.eax);  // 00256046 push eax
        CallAt(c, 0x00300B30, 0x0025604C);  // 00256047 call 0x00300B30
        c.esp = c.esp + 0x44u;  // 0025604C add esp, 0x44
        c.edx = 0x83AC7Cu;  // 0025604F mov edx, 0x83AC7C
        W32(0x97A728u, c.esi);  // 00256054 mov [0x0097A728], esi
        CallAt(c, 0x00292FE0, 0x0025605F);  // 0025605A call 0x00292FE0
        Push(c, 0x83AC7Cu);  // 0025605F push 0x83AC7C
        c.esi = c.eax;  // 00256064 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025606B);  // 00256066 call 0x002F5470
        Push(c, 0x83AC7Cu);  // 0025606B push 0x83AC7C
        Push(c, c.eax);  // 00256070 push eax
        CallAt(c, 0x00300B30, 0x00256076);  // 00256071 call 0x00300B30
        c.edx = 0x83AC6Cu;  // 00256076 mov edx, 0x83AC6C
        W32(0x97A72Cu, c.esi);  // 0025607B mov [0x0097A72C], esi
        CallAt(c, 0x00292FE0, 0x00256086);  // 00256081 call 0x00292FE0
        Push(c, 0x83AC6Cu);  // 00256086 push 0x83AC6C
        c.esi = c.eax;  // 0025608B mov esi, eax
        CallAt(c, 0x002F5470, 0x00256092);  // 0025608D call 0x002F5470
        Push(c, 0x83AC6Cu);  // 00256092 push 0x83AC6C
        Push(c, c.eax);  // 00256097 push eax
        CallAt(c, 0x00300B30, 0x0025609D);  // 00256098 call 0x00300B30
        c.edx = 0x83AC64u;  // 0025609D mov edx, 0x83AC64
        W32(0x97A730u, c.esi);  // 002560A2 mov [0x0097A730], esi
        CallAt(c, 0x00292FE0, 0x002560AD);  // 002560A8 call 0x00292FE0
        Push(c, 0x83AC64u);  // 002560AD push 0x83AC64
        c.esi = c.eax;  // 002560B2 mov esi, eax
        CallAt(c, 0x002F5470, 0x002560B9);  // 002560B4 call 0x002F5470
        Push(c, 0x83AC64u);  // 002560B9 push 0x83AC64
        Push(c, c.eax);  // 002560BE push eax
        CallAt(c, 0x00300B30, 0x002560C4);  // 002560BF call 0x00300B30
        c.edx = 0x83BB08u;  // 002560C4 mov edx, 0x83BB08
        W32(0x97A734u, c.esi);  // 002560C9 mov [0x0097A734], esi
        CallAt(c, 0x00292FE0, 0x002560D4);  // 002560CF call 0x00292FE0
        Push(c, 0x83BB08u);  // 002560D4 push 0x83BB08
        c.esi = c.eax;  // 002560D9 mov esi, eax
        CallAt(c, 0x002F5470, 0x002560E0);  // 002560DB call 0x002F5470
        Push(c, 0x83BB08u);  // 002560E0 push 0x83BB08
        Push(c, c.eax);  // 002560E5 push eax
        CallAt(c, 0x00300B30, 0x002560EB);  // 002560E6 call 0x00300B30
        c.edx = 0x83AC5Cu;  // 002560EB mov edx, 0x83AC5C
        W32(0x97A738u, c.esi);  // 002560F0 mov [0x0097A738], esi
        CallAt(c, 0x00292FE0, 0x002560FB);  // 002560F6 call 0x00292FE0
        Push(c, 0x83AC5Cu);  // 002560FB push 0x83AC5C
        c.esi = c.eax;  // 00256100 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256107);  // 00256102 call 0x002F5470
        Push(c, 0x83AC5Cu);  // 00256107 push 0x83AC5C
        Push(c, c.eax);  // 0025610C push eax
        CallAt(c, 0x00300B30, 0x00256112);  // 0025610D call 0x00300B30
        c.edx = 0x83AC50u;  // 00256112 mov edx, 0x83AC50
        W32(0x97A73Cu, c.esi);  // 00256117 mov [0x0097A73C], esi
        CallAt(c, 0x00292FE0, 0x00256122);  // 0025611D call 0x00292FE0
        Push(c, 0x83AC50u);  // 00256122 push 0x83AC50
        c.esi = c.eax;  // 00256127 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025612E);  // 00256129 call 0x002F5470
        c.esp = c.esp + 0x40u;  // 0025612E add esp, 0x40
        Push(c, 0x83AC50u);  // 00256131 push 0x83AC50
        Push(c, c.eax);  // 00256136 push eax
        CallAt(c, 0x00300B30, 0x0025613C);  // 00256137 call 0x00300B30
        c.edx = 0x83AC44u;  // 0025613C mov edx, 0x83AC44
        W32(0x97A740u, c.esi);  // 00256141 mov [0x0097A740], esi
        CallAt(c, 0x00292FE0, 0x0025614C);  // 00256147 call 0x00292FE0
        Push(c, 0x83AC44u);  // 0025614C push 0x83AC44
        c.esi = c.eax;  // 00256151 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256158);  // 00256153 call 0x002F5470
        Push(c, 0x83AC44u);  // 00256158 push 0x83AC44
        Push(c, c.eax);  // 0025615D push eax
        CallAt(c, 0x00300B30, 0x00256163);  // 0025615E call 0x00300B30
        c.edx = 0x82D25Cu;  // 00256163 mov edx, 0x82D25C
        W32(0x97A744u, c.esi);  // 00256168 mov [0x0097A744], esi
        CallAt(c, 0x00292FE0, 0x00256173);  // 0025616E call 0x00292FE0
        Push(c, 0x82D25Cu);  // 00256173 push 0x82D25C
        c.esi = c.eax;  // 00256178 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025617F);  // 0025617A call 0x002F5470
        Push(c, 0x82D25Cu);  // 0025617F push 0x82D25C
        Push(c, c.eax);  // 00256184 push eax
        CallAt(c, 0x00300B30, 0x0025618A);  // 00256185 call 0x00300B30
        c.edx = 0x83AC38u;  // 0025618A mov edx, 0x83AC38
        W32(0x97A748u, c.esi);  // 0025618F mov [0x0097A748], esi
        CallAt(c, 0x00292FE0, 0x0025619A);  // 00256195 call 0x00292FE0
        Push(c, 0x83AC38u);  // 0025619A push 0x83AC38
        c.esi = c.eax;  // 0025619F mov esi, eax
        CallAt(c, 0x002F5470, 0x002561A6);  // 002561A1 call 0x002F5470
        Push(c, 0x83AC38u);  // 002561A6 push 0x83AC38
        Push(c, c.eax);  // 002561AB push eax
        CallAt(c, 0x00300B30, 0x002561B1);  // 002561AC call 0x00300B30
        c.edx = 0x831F68u;  // 002561B1 mov edx, 0x831F68
        W32(0x97A74Cu, c.esi);  // 002561B6 mov [0x0097A74C], esi
        CallAt(c, 0x00292FE0, 0x002561C1);  // 002561BC call 0x00292FE0
        Push(c, 0x831F68u);  // 002561C1 push 0x831F68
        c.esi = c.eax;  // 002561C6 mov esi, eax
        CallAt(c, 0x002F5470, 0x002561CD);  // 002561C8 call 0x002F5470
        Push(c, 0x831F68u);  // 002561CD push 0x831F68
        Push(c, c.eax);  // 002561D2 push eax
        CallAt(c, 0x00300B30, 0x002561D8);  // 002561D3 call 0x00300B30
        c.edx = 0x83AC2Cu;  // 002561D8 mov edx, 0x83AC2C
        W32(0x97A750u, c.esi);  // 002561DD mov [0x0097A750], esi
        CallAt(c, 0x00292FE0, 0x002561E8);  // 002561E3 call 0x00292FE0
        Push(c, 0x83AC2Cu);  // 002561E8 push 0x83AC2C
        c.esi = c.eax;  // 002561ED mov esi, eax
        CallAt(c, 0x002F5470, 0x002561F4);  // 002561EF call 0x002F5470
        Push(c, 0x83AC2Cu);  // 002561F4 push 0x83AC2C
        Push(c, c.eax);  // 002561F9 push eax
        CallAt(c, 0x00300B30, 0x002561FF);  // 002561FA call 0x00300B30
        c.esp = c.esp + 0x44u;  // 002561FF add esp, 0x44
        c.edx = 0x83AC24u;  // 00256202 mov edx, 0x83AC24
        W32(0x97A754u, c.esi);  // 00256207 mov [0x0097A754], esi
        CallAt(c, 0x00292FE0, 0x00256212);  // 0025620D call 0x00292FE0
        Push(c, 0x83AC24u);  // 00256212 push 0x83AC24
        c.esi = c.eax;  // 00256217 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025621E);  // 00256219 call 0x002F5470
        Push(c, 0x83AC24u);  // 0025621E push 0x83AC24
        Push(c, c.eax);  // 00256223 push eax
        CallAt(c, 0x00300B30, 0x00256229);  // 00256224 call 0x00300B30
        c.edx = 0x83AC1Cu;  // 00256229 mov edx, 0x83AC1C
        W32(0x97A758u, c.esi);  // 0025622E mov [0x0097A758], esi
        CallAt(c, 0x00292FE0, 0x00256239);  // 00256234 call 0x00292FE0
        Push(c, 0x83AC1Cu);  // 00256239 push 0x83AC1C
        c.esi = c.eax;  // 0025623E mov esi, eax
        CallAt(c, 0x002F5470, 0x00256245);  // 00256240 call 0x002F5470
        Push(c, 0x83AC1Cu);  // 00256245 push 0x83AC1C
        Push(c, c.eax);  // 0025624A push eax
        CallAt(c, 0x00300B30, 0x00256250);  // 0025624B call 0x00300B30
        c.edx = 0x83AC10u;  // 00256250 mov edx, 0x83AC10
        W32(0x97A75Cu, c.esi);  // 00256255 mov [0x0097A75C], esi
        CallAt(c, 0x00292FE0, 0x00256260);  // 0025625B call 0x00292FE0
        Push(c, 0x83AC10u);  // 00256260 push 0x83AC10
        c.esi = c.eax;  // 00256265 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025626C);  // 00256267 call 0x002F5470
        Push(c, 0x83AC10u);  // 0025626C push 0x83AC10
        Push(c, c.eax);  // 00256271 push eax
        CallAt(c, 0x00300B30, 0x00256277);  // 00256272 call 0x00300B30
        c.edx = 0x8367FCu;  // 00256277 mov edx, 0x8367FC
        W32(0x97A760u, c.esi);  // 0025627C mov [0x0097A760], esi
        CallAt(c, 0x00292FE0, 0x00256287);  // 00256282 call 0x00292FE0
        Push(c, 0x8367FCu);  // 00256287 push 0x8367FC
        c.esi = c.eax;  // 0025628C mov esi, eax
        CallAt(c, 0x002F5470, 0x00256293);  // 0025628E call 0x002F5470
        Push(c, 0x8367FCu);  // 00256293 push 0x8367FC
        Push(c, c.eax);  // 00256298 push eax
        CallAt(c, 0x00300B30, 0x0025629E);  // 00256299 call 0x00300B30
        c.edx = 0x83ABFCu;  // 0025629E mov edx, 0x83ABFC
        W32(0x97A764u, c.esi);  // 002562A3 mov [0x0097A764], esi
        CallAt(c, 0x00292FE0, 0x002562AE);  // 002562A9 call 0x00292FE0
        c.esi = c.eax;  // 002562AE mov esi, eax
        Push(c, 0x83ABFCu);  // 002562B0 push 0x83ABFC
        CallAt(c, 0x002F5470, 0x002562BA);  // 002562B5 call 0x002F5470
        Push(c, 0x83ABFCu);  // 002562BA push 0x83ABFC
        Push(c, c.eax);  // 002562BF push eax
        CallAt(c, 0x00300B30, 0x002562C5);  // 002562C0 call 0x00300B30
        c.edx = 0x83ABE8u;  // 002562C5 mov edx, 0x83ABE8
        W32(0x97A768u, c.esi);  // 002562CA mov [0x0097A768], esi
        CallAt(c, 0x00292FE0, 0x002562D5);  // 002562D0 call 0x00292FE0
        Push(c, 0x83ABE8u);  // 002562D5 push 0x83ABE8
        c.esi = c.eax;  // 002562DA mov esi, eax
        CallAt(c, 0x002F5470, 0x002562E1);  // 002562DC call 0x002F5470
        c.esp = c.esp + 0x40u;  // 002562E1 add esp, 0x40
        Push(c, 0x83ABE8u);  // 002562E4 push 0x83ABE8
        Push(c, c.eax);  // 002562E9 push eax
        CallAt(c, 0x00300B30, 0x002562EF);  // 002562EA call 0x00300B30
        c.edx = 0x83ABD4u;  // 002562EF mov edx, 0x83ABD4
        W32(0x97A76Cu, c.esi);  // 002562F4 mov [0x0097A76C], esi
        CallAt(c, 0x00292FE0, 0x002562FF);  // 002562FA call 0x00292FE0
        Push(c, 0x83ABD4u);  // 002562FF push 0x83ABD4
        c.esi = c.eax;  // 00256304 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025630B);  // 00256306 call 0x002F5470
        Push(c, 0x83ABD4u);  // 0025630B push 0x83ABD4
        Push(c, c.eax);  // 00256310 push eax
        CallAt(c, 0x00300B30, 0x00256316);  // 00256311 call 0x00300B30
        c.edx = 0x83B7B4u;  // 00256316 mov edx, 0x83B7B4
        W32(0x97A770u, c.esi);  // 0025631B mov [0x0097A770], esi
        CallAt(c, 0x00292FE0, 0x00256326);  // 00256321 call 0x00292FE0
        Push(c, 0x83B7B4u);  // 00256326 push 0x83B7B4
        c.esi = c.eax;  // 0025632B mov esi, eax
        CallAt(c, 0x002F5470, 0x00256332);  // 0025632D call 0x002F5470
        Push(c, 0x83B7B4u);  // 00256332 push 0x83B7B4
        Push(c, c.eax);  // 00256337 push eax
        CallAt(c, 0x00300B30, 0x0025633D);  // 00256338 call 0x00300B30
        c.edx = 0x82B498u;  // 0025633D mov edx, 0x82B498
        W32(0x97A774u, c.esi);  // 00256342 mov [0x0097A774], esi
        CallAt(c, 0x00292FE0, 0x0025634D);  // 00256348 call 0x00292FE0
        Push(c, 0x82B498u);  // 0025634D push 0x82B498
        c.esi = c.eax;  // 00256352 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256359);  // 00256354 call 0x002F5470
        Push(c, 0x82B498u);  // 00256359 push 0x82B498
        Push(c, c.eax);  // 0025635E push eax
        CallAt(c, 0x00300B30, 0x00256364);  // 0025635F call 0x00300B30
        c.edx = 0x83ABC8u;  // 00256364 mov edx, 0x83ABC8
        W32(0x97A778u, c.esi);  // 00256369 mov [0x0097A778], esi
        CallAt(c, 0x00292FE0, 0x00256374);  // 0025636F call 0x00292FE0
        Push(c, 0x83ABC8u);  // 00256374 push 0x83ABC8
        c.esi = c.eax;  // 00256379 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256380);  // 0025637B call 0x002F5470
        Push(c, 0x83ABC8u);  // 00256380 push 0x83ABC8
        Push(c, c.eax);  // 00256385 push eax
        CallAt(c, 0x00300B30, 0x0025638B);  // 00256386 call 0x00300B30
        c.edx = 0x83ABBCu;  // 0025638B mov edx, 0x83ABBC
        W32(0x97A77Cu, c.esi);  // 00256390 mov [0x0097A77C], esi
        CallAt(c, 0x00292FE0, 0x0025639B);  // 00256396 call 0x00292FE0
        Push(c, 0x83ABBCu);  // 0025639B push 0x83ABBC
        c.esi = c.eax;  // 002563A0 mov esi, eax
        CallAt(c, 0x002F5470, 0x002563A7);  // 002563A2 call 0x002F5470
        Push(c, 0x83ABBCu);  // 002563A7 push 0x83ABBC
        Push(c, c.eax);  // 002563AC push eax
        CallAt(c, 0x00300B30, 0x002563B2);  // 002563AD call 0x00300B30
        c.esp = c.esp + 0x44u;  // 002563B2 add esp, 0x44
        c.edx = 0x83ABA8u;  // 002563B5 mov edx, 0x83ABA8
        W32(0x97A780u, c.esi);  // 002563BA mov [0x0097A780], esi
        CallAt(c, 0x00292FE0, 0x002563C5);  // 002563C0 call 0x00292FE0
        Push(c, 0x83ABA8u);  // 002563C5 push 0x83ABA8
        c.esi = c.eax;  // 002563CA mov esi, eax
        CallAt(c, 0x002F5470, 0x002563D1);  // 002563CC call 0x002F5470
        Push(c, 0x83ABA8u);  // 002563D1 push 0x83ABA8
        Push(c, c.eax);  // 002563D6 push eax
        CallAt(c, 0x00300B30, 0x002563DC);  // 002563D7 call 0x00300B30
        c.edx = 0x83AB98u;  // 002563DC mov edx, 0x83AB98
        W32(0x97A784u, c.esi);  // 002563E1 mov [0x0097A784], esi
        CallAt(c, 0x00292FE0, 0x002563EC);  // 002563E7 call 0x00292FE0
        Push(c, 0x83AB98u);  // 002563EC push 0x83AB98
        c.esi = c.eax;  // 002563F1 mov esi, eax
        CallAt(c, 0x002F5470, 0x002563F8);  // 002563F3 call 0x002F5470
        Push(c, 0x83AB98u);  // 002563F8 push 0x83AB98
        Push(c, c.eax);  // 002563FD push eax
        CallAt(c, 0x00300B30, 0x00256403);  // 002563FE call 0x00300B30
        c.edx = 0x83AB88u;  // 00256403 mov edx, 0x83AB88
        W32(0x97A788u, c.esi);  // 00256408 mov [0x0097A788], esi
        CallAt(c, 0x00292FE0, 0x00256413);  // 0025640E call 0x00292FE0
        Push(c, 0x83AB88u);  // 00256413 push 0x83AB88
        c.esi = c.eax;  // 00256418 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025641F);  // 0025641A call 0x002F5470
        Push(c, 0x83AB88u);  // 0025641F push 0x83AB88
        Push(c, c.eax);  // 00256424 push eax
        CallAt(c, 0x00300B30, 0x0025642A);  // 00256425 call 0x00300B30
        c.edx = 0x83AB78u;  // 0025642A mov edx, 0x83AB78
        W32(0x97A78Cu, c.esi);  // 0025642F mov [0x0097A78C], esi
        CallAt(c, 0x00292FE0, 0x0025643A);  // 00256435 call 0x00292FE0
        Push(c, 0x83AB78u);  // 0025643A push 0x83AB78
        c.esi = c.eax;  // 0025643F mov esi, eax
        CallAt(c, 0x002F5470, 0x00256446);  // 00256441 call 0x002F5470
        Push(c, 0x83AB78u);  // 00256446 push 0x83AB78
        Push(c, c.eax);  // 0025644B push eax
        CallAt(c, 0x00300B30, 0x00256451);  // 0025644C call 0x00300B30
        c.edx = 0x83AB60u;  // 00256451 mov edx, 0x83AB60
        W32(0x97A790u, c.esi);  // 00256456 mov [0x0097A790], esi
        CallAt(c, 0x00292FE0, 0x00256461);  // 0025645C call 0x00292FE0
        Push(c, 0x83AB60u);  // 00256461 push 0x83AB60
        c.esi = c.eax;  // 00256466 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025646D);  // 00256468 call 0x002F5470
        Push(c, 0x83AB60u);  // 0025646D push 0x83AB60
        Push(c, c.eax);  // 00256472 push eax
        CallAt(c, 0x00300B30, 0x00256478);  // 00256473 call 0x00300B30
        c.edx = 0x83AB48u;  // 00256478 mov edx, 0x83AB48
        W32(0x97A794u, c.esi);  // 0025647D mov [0x0097A794], esi
        CallAt(c, 0x00292FE0, 0x00256488);  // 00256483 call 0x00292FE0
        Push(c, 0x83AB48u);  // 00256488 push 0x83AB48
        c.esi = c.eax;  // 0025648D mov esi, eax
        CallAt(c, 0x002F5470, 0x00256494);  // 0025648F call 0x002F5470
        c.esp = c.esp + 0x40u;  // 00256494 add esp, 0x40
        Push(c, 0x83AB48u);  // 00256497 push 0x83AB48
        Push(c, c.eax);  // 0025649C push eax
        CallAt(c, 0x00300B30, 0x002564A2);  // 0025649D call 0x00300B30
        c.edx = 0x83AB3Cu;  // 002564A2 mov edx, 0x83AB3C
        W32(0x97A798u, c.esi);  // 002564A7 mov [0x0097A798], esi
        CallAt(c, 0x00292FE0, 0x002564B2);  // 002564AD call 0x00292FE0
        Push(c, 0x83AB3Cu);  // 002564B2 push 0x83AB3C
        c.esi = c.eax;  // 002564B7 mov esi, eax
        CallAt(c, 0x002F5470, 0x002564BE);  // 002564B9 call 0x002F5470
        Push(c, 0x83AB3Cu);  // 002564BE push 0x83AB3C
        Push(c, c.eax);  // 002564C3 push eax
        CallAt(c, 0x00300B30, 0x002564C9);  // 002564C4 call 0x00300B30
        c.edx = 0x83AB30u;  // 002564C9 mov edx, 0x83AB30
        W32(0x97A7C8u, c.esi);  // 002564CE mov [0x0097A7C8], esi
        CallAt(c, 0x00292FE0, 0x002564D9);  // 002564D4 call 0x00292FE0
        Push(c, 0x83AB30u);  // 002564D9 push 0x83AB30
        c.esi = c.eax;  // 002564DE mov esi, eax
        CallAt(c, 0x002F5470, 0x002564E5);  // 002564E0 call 0x002F5470
        Push(c, 0x83AB30u);  // 002564E5 push 0x83AB30
        Push(c, c.eax);  // 002564EA push eax
        CallAt(c, 0x00300B30, 0x002564F0);  // 002564EB call 0x00300B30
        c.edx = 0x83AB24u;  // 002564F0 mov edx, 0x83AB24
        W32(0x97A7CCu, c.esi);  // 002564F5 mov [0x0097A7CC], esi
        CallAt(c, 0x00292FE0, 0x00256500);  // 002564FB call 0x00292FE0
        Push(c, 0x83AB24u);  // 00256500 push 0x83AB24
        c.esi = c.eax;  // 00256505 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025650C);  // 00256507 call 0x002F5470
        Push(c, 0x83AB24u);  // 0025650C push 0x83AB24
        Push(c, c.eax);  // 00256511 push eax
        CallAt(c, 0x00300B30, 0x00256517);  // 00256512 call 0x00300B30
        c.edx = 0x83AB18u;  // 00256517 mov edx, 0x83AB18
        W32(0x97A7D0u, c.esi);  // 0025651C mov [0x0097A7D0], esi
        CallAt(c, 0x00292FE0, 0x00256527);  // 00256522 call 0x00292FE0
        Push(c, 0x83AB18u);  // 00256527 push 0x83AB18
        c.esi = c.eax;  // 0025652C mov esi, eax
        CallAt(c, 0x002F5470, 0x00256533);  // 0025652E call 0x002F5470
        Push(c, 0x83AB18u);  // 00256533 push 0x83AB18
        Push(c, c.eax);  // 00256538 push eax
        CallAt(c, 0x00300B30, 0x0025653E);  // 00256539 call 0x00300B30
        c.edx = 0x83AB0Cu;  // 0025653E mov edx, 0x83AB0C
        W32(0x97A7D4u, c.esi);  // 00256543 mov [0x0097A7D4], esi
        CallAt(c, 0x00292FE0, 0x0025654E);  // 00256549 call 0x00292FE0
        Push(c, 0x83AB0Cu);  // 0025654E push 0x83AB0C
        c.esi = c.eax;  // 00256553 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025655A);  // 00256555 call 0x002F5470
        Push(c, 0x83AB0Cu);  // 0025655A push 0x83AB0C
        Push(c, c.eax);  // 0025655F push eax
        CallAt(c, 0x00300B30, 0x00256565);  // 00256560 call 0x00300B30
        c.esp = c.esp + 0x44u;  // 00256565 add esp, 0x44
        W32(0x97A7D8u, c.esi);  // 00256568 mov [0x0097A7D8], esi
        c.edx = 0x83AAFCu;  // 0025656E mov edx, 0x83AAFC
        CallAt(c, 0x00292FE0, 0x00256578);  // 00256573 call 0x00292FE0
        Push(c, 0x83AAFCu);  // 00256578 push 0x83AAFC
        c.esi = c.eax;  // 0025657D mov esi, eax
        CallAt(c, 0x002F5470, 0x00256584);  // 0025657F call 0x002F5470
        Push(c, 0x83AAFCu);  // 00256584 push 0x83AAFC
        Push(c, c.eax);  // 00256589 push eax
        CallAt(c, 0x00300B30, 0x0025658F);  // 0025658A call 0x00300B30
        c.edx = 0x83AAECu;  // 0025658F mov edx, 0x83AAEC
        W32(0x97A7DCu, c.esi);  // 00256594 mov [0x0097A7DC], esi
        CallAt(c, 0x00292FE0, 0x0025659F);  // 0025659A call 0x00292FE0
        Push(c, 0x83AAECu);  // 0025659F push 0x83AAEC
        c.esi = c.eax;  // 002565A4 mov esi, eax
        CallAt(c, 0x002F5470, 0x002565AB);  // 002565A6 call 0x002F5470
        Push(c, 0x83AAECu);  // 002565AB push 0x83AAEC
        Push(c, c.eax);  // 002565B0 push eax
        CallAt(c, 0x00300B30, 0x002565B6);  // 002565B1 call 0x00300B30
        c.edx = 0x83AAE4u;  // 002565B6 mov edx, 0x83AAE4
        W32(0x97A7E0u, c.esi);  // 002565BB mov [0x0097A7E0], esi
        CallAt(c, 0x00292FE0, 0x002565C6);  // 002565C1 call 0x00292FE0
        Push(c, 0x83AAE4u);  // 002565C6 push 0x83AAE4
        c.esi = c.eax;  // 002565CB mov esi, eax
        CallAt(c, 0x002F5470, 0x002565D2);  // 002565CD call 0x002F5470
        Push(c, 0x83AAE4u);  // 002565D2 push 0x83AAE4
        Push(c, c.eax);  // 002565D7 push eax
        CallAt(c, 0x00300B30, 0x002565DD);  // 002565D8 call 0x00300B30
        c.edx = 0x83680Cu;  // 002565DD mov edx, 0x83680C
        W32(0x97A7E4u, c.esi);  // 002565E2 mov [0x0097A7E4], esi
        CallAt(c, 0x00292FE0, 0x002565ED);  // 002565E8 call 0x00292FE0
        Push(c, 0x83680Cu);  // 002565ED push 0x83680C
        c.esi = c.eax;  // 002565F2 mov esi, eax
        CallAt(c, 0x002F5470, 0x002565F9);  // 002565F4 call 0x002F5470
        Push(c, 0x83680Cu);  // 002565F9 push 0x83680C
        Push(c, c.eax);  // 002565FE push eax
        CallAt(c, 0x00300B30, 0x00256604);  // 002565FF call 0x00300B30
        c.edx = 0x82C0D8u;  // 00256604 mov edx, 0x82C0D8
        W32(0x97A7E8u, c.esi);  // 00256609 mov [0x0097A7E8], esi
        CallAt(c, 0x00292FE0, 0x00256614);  // 0025660F call 0x00292FE0
        Push(c, 0x82C0D8u);  // 00256614 push 0x82C0D8
        c.esi = c.eax;  // 00256619 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256620);  // 0025661B call 0x002F5470
        Push(c, 0x82C0D8u);  // 00256620 push 0x82C0D8
        Push(c, c.eax);  // 00256625 push eax
        CallAt(c, 0x00300B30, 0x0025662B);  // 00256626 call 0x00300B30
        c.edx = 0x83AADCu;  // 0025662B mov edx, 0x83AADC
        W32(0x97A7ECu, c.esi);  // 00256630 mov [0x0097A7EC], esi
        CallAt(c, 0x00292FE0, 0x0025663B);  // 00256636 call 0x00292FE0
        Push(c, 0x83AADCu);  // 0025663B push 0x83AADC
        c.esi = c.eax;  // 00256640 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256647);  // 00256642 call 0x002F5470
        c.esp = c.esp + 0x40u;  // 00256647 add esp, 0x40
        Push(c, 0x83AADCu);  // 0025664A push 0x83AADC
        Push(c, c.eax);  // 0025664F push eax
        CallAt(c, 0x00300B30, 0x00256655);  // 00256650 call 0x00300B30
        c.edx = 0x83AAD0u;  // 00256655 mov edx, 0x83AAD0
        W32(0x97A7F0u, c.esi);  // 0025665A mov [0x0097A7F0], esi
        CallAt(c, 0x00292FE0, 0x00256665);  // 00256660 call 0x00292FE0
        Push(c, 0x83AAD0u);  // 00256665 push 0x83AAD0
        c.esi = c.eax;  // 0025666A mov esi, eax
        CallAt(c, 0x002F5470, 0x00256671);  // 0025666C call 0x002F5470
        Push(c, 0x83AAD0u);  // 00256671 push 0x83AAD0
        Push(c, c.eax);  // 00256676 push eax
        CallAt(c, 0x00300B30, 0x0025667C);  // 00256677 call 0x00300B30
        c.edx = 0x83AAC4u;  // 0025667C mov edx, 0x83AAC4
        W32(0x97A7F4u, c.esi);  // 00256681 mov [0x0097A7F4], esi
        CallAt(c, 0x00292FE0, 0x0025668C);  // 00256687 call 0x00292FE0
        Push(c, 0x83AAC4u);  // 0025668C push 0x83AAC4
        c.esi = c.eax;  // 00256691 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256698);  // 00256693 call 0x002F5470
        Push(c, 0x83AAC4u);  // 00256698 push 0x83AAC4
        Push(c, c.eax);  // 0025669D push eax
        CallAt(c, 0x00300B30, 0x002566A3);  // 0025669E call 0x00300B30
        c.edx = 0x83AAB8u;  // 002566A3 mov edx, 0x83AAB8
        W32(0x97A7F8u, c.esi);  // 002566A8 mov [0x0097A7F8], esi
        CallAt(c, 0x00292FE0, 0x002566B3);  // 002566AE call 0x00292FE0
        Push(c, 0x83AAB8u);  // 002566B3 push 0x83AAB8
        c.esi = c.eax;  // 002566B8 mov esi, eax
        CallAt(c, 0x002F5470, 0x002566BF);  // 002566BA call 0x002F5470
        Push(c, 0x83AAB8u);  // 002566BF push 0x83AAB8
        Push(c, c.eax);  // 002566C4 push eax
        CallAt(c, 0x00300B30, 0x002566CA);  // 002566C5 call 0x00300B30
        c.edx = 0x83AAACu;  // 002566CA mov edx, 0x83AAAC
        W32(0x97A7FCu, c.esi);  // 002566CF mov [0x0097A7FC], esi
        CallAt(c, 0x00292FE0, 0x002566DA);  // 002566D5 call 0x00292FE0
        Push(c, 0x83AAACu);  // 002566DA push 0x83AAAC
        c.esi = c.eax;  // 002566DF mov esi, eax
        CallAt(c, 0x002F5470, 0x002566E6);  // 002566E1 call 0x002F5470
        Push(c, 0x83AAACu);  // 002566E6 push 0x83AAAC
        Push(c, c.eax);  // 002566EB push eax
        CallAt(c, 0x00300B30, 0x002566F1);  // 002566EC call 0x00300B30
        c.edx = 0x83AA9Cu;  // 002566F1 mov edx, 0x83AA9C
        W32(0x97A800u, c.esi);  // 002566F6 mov [0x0097A800], esi
        CallAt(c, 0x00292FE0, 0x00256701);  // 002566FC call 0x00292FE0
        Push(c, 0x83AA9Cu);  // 00256701 push 0x83AA9C
        c.esi = c.eax;  // 00256706 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025670D);  // 00256708 call 0x002F5470
        Push(c, 0x83AA9Cu);  // 0025670D push 0x83AA9C
        Push(c, c.eax);  // 00256712 push eax
        CallAt(c, 0x00300B30, 0x00256718);  // 00256713 call 0x00300B30
        c.esp = c.esp + 0x44u;  // 00256718 add esp, 0x44
        c.edx = 0x83AA84u;  // 0025671B mov edx, 0x83AA84
        W32(0x97A804u, c.esi);  // 00256720 mov [0x0097A804], esi
        CallAt(c, 0x00292FE0, 0x0025672B);  // 00256726 call 0x00292FE0
        Push(c, 0x83AA84u);  // 0025672B push 0x83AA84
        c.esi = c.eax;  // 00256730 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256737);  // 00256732 call 0x002F5470
        Push(c, 0x83AA84u);  // 00256737 push 0x83AA84
        Push(c, c.eax);  // 0025673C push eax
        CallAt(c, 0x00300B30, 0x00256742);  // 0025673D call 0x00300B30
        c.edx = 0x83AA78u;  // 00256742 mov edx, 0x83AA78
        W32(0x97A808u, c.esi);  // 00256747 mov [0x0097A808], esi
        CallAt(c, 0x00292FE0, 0x00256752);  // 0025674D call 0x00292FE0
        Push(c, 0x83AA78u);  // 00256752 push 0x83AA78
        c.esi = c.eax;  // 00256757 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025675E);  // 00256759 call 0x002F5470
        Push(c, 0x83AA78u);  // 0025675E push 0x83AA78
        Push(c, c.eax);  // 00256763 push eax
        CallAt(c, 0x00300B30, 0x00256769);  // 00256764 call 0x00300B30
        c.edx = 0x83AA68u;  // 00256769 mov edx, 0x83AA68
        W32(0x97A80Cu, c.esi);  // 0025676E mov [0x0097A80C], esi
        CallAt(c, 0x00292FE0, 0x00256779);  // 00256774 call 0x00292FE0
        Push(c, 0x83AA68u);  // 00256779 push 0x83AA68
        c.esi = c.eax;  // 0025677E mov esi, eax
        CallAt(c, 0x002F5470, 0x00256785);  // 00256780 call 0x002F5470
        Push(c, 0x83AA68u);  // 00256785 push 0x83AA68
        Push(c, c.eax);  // 0025678A push eax
        CallAt(c, 0x00300B30, 0x00256790);  // 0025678B call 0x00300B30
        c.edx = 0x83AA60u;  // 00256790 mov edx, 0x83AA60
        W32(0x97A810u, c.esi);  // 00256795 mov [0x0097A810], esi
        CallAt(c, 0x00292FE0, 0x002567A0);  // 0025679B call 0x00292FE0
        Push(c, 0x83AA60u);  // 002567A0 push 0x83AA60
        c.esi = c.eax;  // 002567A5 mov esi, eax
        CallAt(c, 0x002F5470, 0x002567AC);  // 002567A7 call 0x002F5470
        Push(c, 0x83AA60u);  // 002567AC push 0x83AA60
        Push(c, c.eax);  // 002567B1 push eax
        CallAt(c, 0x00300B30, 0x002567B7);  // 002567B2 call 0x00300B30
        c.edx = 0x83AA58u;  // 002567B7 mov edx, 0x83AA58
        W32(0x97A814u, c.esi);  // 002567BC mov [0x0097A814], esi
        CallAt(c, 0x00292FE0, 0x002567C7);  // 002567C2 call 0x00292FE0
        Push(c, 0x83AA58u);  // 002567C7 push 0x83AA58
        c.esi = c.eax;  // 002567CC mov esi, eax
        CallAt(c, 0x002F5470, 0x002567D3);  // 002567CE call 0x002F5470
        Push(c, 0x83AA58u);  // 002567D3 push 0x83AA58
        Push(c, c.eax);  // 002567D8 push eax
        CallAt(c, 0x00300B30, 0x002567DE);  // 002567D9 call 0x00300B30
        c.edx = 0x83AA4Cu;  // 002567DE mov edx, 0x83AA4C
        W32(0x97A818u, c.esi);  // 002567E3 mov [0x0097A818], esi
        CallAt(c, 0x00292FE0, 0x002567EE);  // 002567E9 call 0x00292FE0
        Push(c, 0x83AA4Cu);  // 002567EE push 0x83AA4C
        c.esi = c.eax;  // 002567F3 mov esi, eax
        CallAt(c, 0x002F5470, 0x002567FA);  // 002567F5 call 0x002F5470
        c.esp = c.esp + 0x40u;  // 002567FA add esp, 0x40
        Push(c, 0x83AA4Cu);  // 002567FD push 0x83AA4C
        Push(c, c.eax);  // 00256802 push eax
        CallAt(c, 0x00300B30, 0x00256808);  // 00256803 call 0x00300B30
        c.edx = 0x83AA3Cu;  // 00256808 mov edx, 0x83AA3C
        W32(0x97A81Cu, c.esi);  // 0025680D mov [0x0097A81C], esi
        CallAt(c, 0x00292FE0, 0x00256818);  // 00256813 call 0x00292FE0
        Push(c, 0x83AA3Cu);  // 00256818 push 0x83AA3C
        c.esi = c.eax;  // 0025681D mov esi, eax
        CallAt(c, 0x002F5470, 0x00256824);  // 0025681F call 0x002F5470
        Push(c, 0x83AA3Cu);  // 00256824 push 0x83AA3C
        Push(c, c.eax);  // 00256829 push eax
        CallAt(c, 0x00300B30, 0x0025682F);  // 0025682A call 0x00300B30
        c.edx = 0x83AA2Cu;  // 0025682F mov edx, 0x83AA2C
        W32(0x97A824u, c.esi);  // 00256834 mov [0x0097A824], esi
        CallAt(c, 0x00292FE0, 0x0025683F);  // 0025683A call 0x00292FE0
        Push(c, 0x83AA2Cu);  // 0025683F push 0x83AA2C
        c.esi = c.eax;  // 00256844 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025684B);  // 00256846 call 0x002F5470
        Push(c, 0x83AA2Cu);  // 0025684B push 0x83AA2C
        Push(c, c.eax);  // 00256850 push eax
        CallAt(c, 0x00300B30, 0x00256856);  // 00256851 call 0x00300B30
        c.edx = 0x83AA1Cu;  // 00256856 mov edx, 0x83AA1C
        W32(0x97A828u, c.esi);  // 0025685B mov [0x0097A828], esi
        CallAt(c, 0x00292FE0, 0x00256866);  // 00256861 call 0x00292FE0
        Push(c, 0x83AA1Cu);  // 00256866 push 0x83AA1C
        c.esi = c.eax;  // 0025686B mov esi, eax
        CallAt(c, 0x002F5470, 0x00256872);  // 0025686D call 0x002F5470
        Push(c, 0x83AA1Cu);  // 00256872 push 0x83AA1C
        Push(c, c.eax);  // 00256877 push eax
        CallAt(c, 0x00300B30, 0x0025687D);  // 00256878 call 0x00300B30
        c.edx = 0x83AA10u;  // 0025687D mov edx, 0x83AA10
        W32(0x97A820u, c.esi);  // 00256882 mov [0x0097A820], esi
        CallAt(c, 0x00292FE0, 0x0025688D);  // 00256888 call 0x00292FE0
        Push(c, 0x83AA10u);  // 0025688D push 0x83AA10
        c.esi = c.eax;  // 00256892 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256899);  // 00256894 call 0x002F5470
        Push(c, 0x83AA10u);  // 00256899 push 0x83AA10
        Push(c, c.eax);  // 0025689E push eax
        CallAt(c, 0x00300B30, 0x002568A4);  // 0025689F call 0x00300B30
        c.edx = 0x83AA04u;  // 002568A4 mov edx, 0x83AA04
        W32(0x97A82Cu, c.esi);  // 002568A9 mov [0x0097A82C], esi
        CallAt(c, 0x00292FE0, 0x002568B4);  // 002568AF call 0x00292FE0
        Push(c, 0x83AA04u);  // 002568B4 push 0x83AA04
        c.esi = c.eax;  // 002568B9 mov esi, eax
        CallAt(c, 0x002F5470, 0x002568C0);  // 002568BB call 0x002F5470
        Push(c, 0x83AA04u);  // 002568C0 push 0x83AA04
        Push(c, c.eax);  // 002568C5 push eax
        CallAt(c, 0x00300B30, 0x002568CB);  // 002568C6 call 0x00300B30
        c.esp = c.esp + 0x44u;  // 002568CB add esp, 0x44
        c.edx = 0x83A9F0u;  // 002568CE mov edx, 0x83A9F0
        W32(0x97A830u, c.esi);  // 002568D3 mov [0x0097A830], esi
        CallAt(c, 0x00292FE0, 0x002568DE);  // 002568D9 call 0x00292FE0
        Push(c, 0x83A9F0u);  // 002568DE push 0x83A9F0
        c.esi = c.eax;  // 002568E3 mov esi, eax
        CallAt(c, 0x002F5470, 0x002568EA);  // 002568E5 call 0x002F5470
        Push(c, 0x83A9F0u);  // 002568EA push 0x83A9F0
        Push(c, c.eax);  // 002568EF push eax
        CallAt(c, 0x00300B30, 0x002568F5);  // 002568F0 call 0x00300B30
        c.edx = 0x83A9DCu;  // 002568F5 mov edx, 0x83A9DC
        W32(0x97A834u, c.esi);  // 002568FA mov [0x0097A834], esi
        CallAt(c, 0x00292FE0, 0x00256905);  // 00256900 call 0x00292FE0
        Push(c, 0x83A9DCu);  // 00256905 push 0x83A9DC
        c.esi = c.eax;  // 0025690A mov esi, eax
        CallAt(c, 0x002F5470, 0x00256911);  // 0025690C call 0x002F5470
        Push(c, 0x83A9DCu);  // 00256911 push 0x83A9DC
        Push(c, c.eax);  // 00256916 push eax
        CallAt(c, 0x00300B30, 0x0025691C);  // 00256917 call 0x00300B30
        c.edx = 0x83A9C8u;  // 0025691C mov edx, 0x83A9C8
        W32(0x97A83Cu, c.esi);  // 00256921 mov [0x0097A83C], esi
        CallAt(c, 0x00292FE0, 0x0025692C);  // 00256927 call 0x00292FE0
        Push(c, 0x83A9C8u);  // 0025692C push 0x83A9C8
        c.esi = c.eax;  // 00256931 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256938);  // 00256933 call 0x002F5470
        Push(c, 0x83A9C8u);  // 00256938 push 0x83A9C8
        Push(c, c.eax);  // 0025693D push eax
        CallAt(c, 0x00300B30, 0x00256943);  // 0025693E call 0x00300B30
        c.edx = 0x83A9B4u;  // 00256943 mov edx, 0x83A9B4
        W32(0x97A840u, c.esi);  // 00256948 mov [0x0097A840], esi
        CallAt(c, 0x00292FE0, 0x00256953);  // 0025694E call 0x00292FE0
        Push(c, 0x83A9B4u);  // 00256953 push 0x83A9B4
        c.esi = c.eax;  // 00256958 mov esi, eax
        CallAt(c, 0x002F5470, 0x0025695F);  // 0025695A call 0x002F5470
        Push(c, 0x83A9B4u);  // 0025695F push 0x83A9B4
        Push(c, c.eax);  // 00256964 push eax
        CallAt(c, 0x00300B30, 0x0025696A);  // 00256965 call 0x00300B30
        c.edx = 0x83A9A4u;  // 0025696A mov edx, 0x83A9A4
        W32(0x97A838u, c.esi);  // 0025696F mov [0x0097A838], esi
        CallAt(c, 0x00292FE0, 0x0025697A);  // 00256975 call 0x00292FE0
        Push(c, 0x83A9A4u);  // 0025697A push 0x83A9A4
        c.esi = c.eax;  // 0025697F mov esi, eax
        CallAt(c, 0x002F5470, 0x00256986);  // 00256981 call 0x002F5470
        Push(c, 0x83A9A4u);  // 00256986 push 0x83A9A4
        Push(c, c.eax);  // 0025698B push eax
        CallAt(c, 0x00300B30, 0x00256991);  // 0025698C call 0x00300B30
        c.edx = 0x83A990u;  // 00256991 mov edx, 0x83A990
        W32(0x97A848u, c.esi);  // 00256996 mov [0x0097A848], esi
        CallAt(c, 0x00292FE0, 0x002569A1);  // 0025699C call 0x00292FE0
        Push(c, 0x83A990u);  // 002569A1 push 0x83A990
        c.esi = c.eax;  // 002569A6 mov esi, eax
        CallAt(c, 0x002F5470, 0x002569AD);  // 002569A8 call 0x002F5470
        c.esp = c.esp + 0x40u;  // 002569AD add esp, 0x40
        Push(c, 0x83A990u);  // 002569B0 push 0x83A990
        Push(c, c.eax);  // 002569B5 push eax
        CallAt(c, 0x00300B30, 0x002569BB);  // 002569B6 call 0x00300B30
        c.edx = 0x83A984u;  // 002569BB mov edx, 0x83A984
        W32(0x97A84Cu, c.esi);  // 002569C0 mov [0x0097A84C], esi
        CallAt(c, 0x00292FE0, 0x002569CB);  // 002569C6 call 0x00292FE0
        Push(c, 0x83A984u);  // 002569CB push 0x83A984
        c.esi = c.eax;  // 002569D0 mov esi, eax
        CallAt(c, 0x002F5470, 0x002569D7);  // 002569D2 call 0x002F5470
        Push(c, 0x83A984u);  // 002569D7 push 0x83A984
        Push(c, c.eax);  // 002569DC push eax
        CallAt(c, 0x00300B30, 0x002569E2);  // 002569DD call 0x00300B30
        c.edx = 0x83A97Cu;  // 002569E2 mov edx, 0x83A97C
        W32(0x97A844u, c.esi);  // 002569E7 mov [0x0097A844], esi
        CallAt(c, 0x00292FE0, 0x002569F2);  // 002569ED call 0x00292FE0
        Push(c, 0x83A97Cu);  // 002569F2 push 0x83A97C
        c.esi = c.eax;  // 002569F7 mov esi, eax
        CallAt(c, 0x002F5470, 0x002569FE);  // 002569F9 call 0x002F5470
        Push(c, 0x83A97Cu);  // 002569FE push 0x83A97C
        Push(c, c.eax);  // 00256A03 push eax
        CallAt(c, 0x00300B30, 0x00256A09);  // 00256A04 call 0x00300B30
        c.edx = 0x83A970u;  // 00256A09 mov edx, 0x83A970
        W32(0x97A850u, c.esi);  // 00256A0E mov [0x0097A850], esi
        CallAt(c, 0x00292FE0, 0x00256A19);  // 00256A14 call 0x00292FE0
        Push(c, 0x83A970u);  // 00256A19 push 0x83A970
        c.esi = c.eax;  // 00256A1E mov esi, eax
        CallAt(c, 0x002F5470, 0x00256A25);  // 00256A20 call 0x002F5470
        Push(c, 0x83A970u);  // 00256A25 push 0x83A970
        Push(c, c.eax);  // 00256A2A push eax
        CallAt(c, 0x00300B30, 0x00256A30);  // 00256A2B call 0x00300B30
        c.edx = 0x83A968u;  // 00256A30 mov edx, 0x83A968
        W32(0x97A854u, c.esi);  // 00256A35 mov [0x0097A854], esi
        CallAt(c, 0x00292FE0, 0x00256A40);  // 00256A3B call 0x00292FE0
        Push(c, 0x83A968u);  // 00256A40 push 0x83A968
        c.esi = c.eax;  // 00256A45 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256A4C);  // 00256A47 call 0x002F5470
        Push(c, 0x83A968u);  // 00256A4C push 0x83A968
        Push(c, c.eax);  // 00256A51 push eax
        CallAt(c, 0x00300B30, 0x00256A57);  // 00256A52 call 0x00300B30
        c.edx = 0x83A95Cu;  // 00256A57 mov edx, 0x83A95C
        W32(0x97A858u, c.esi);  // 00256A5C mov [0x0097A858], esi
        CallAt(c, 0x00292FE0, 0x00256A67);  // 00256A62 call 0x00292FE0
        Push(c, 0x83A95Cu);  // 00256A67 push 0x83A95C
        c.esi = c.eax;  // 00256A6C mov esi, eax
        CallAt(c, 0x002F5470, 0x00256A73);  // 00256A6E call 0x002F5470
        Push(c, 0x83A95Cu);  // 00256A73 push 0x83A95C
        Push(c, c.eax);  // 00256A78 push eax
        CallAt(c, 0x00300B30, 0x00256A7E);  // 00256A79 call 0x00300B30
        c.esp = c.esp + 0x44u;  // 00256A7E add esp, 0x44
        c.edx = 0x83A948u;  // 00256A81 mov edx, 0x83A948
        W32(0x97A85Cu, c.esi);  // 00256A86 mov [0x0097A85C], esi
        CallAt(c, 0x00292FE0, 0x00256A91);  // 00256A8C call 0x00292FE0
        Push(c, 0x83A948u);  // 00256A91 push 0x83A948
        c.esi = c.eax;  // 00256A96 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256A9D);  // 00256A98 call 0x002F5470
        Push(c, 0x83A948u);  // 00256A9D push 0x83A948
        Push(c, c.eax);  // 00256AA2 push eax
        CallAt(c, 0x00300B30, 0x00256AA8);  // 00256AA3 call 0x00300B30
        c.edx = 0x83A934u;  // 00256AA8 mov edx, 0x83A934
        W32(0x97A860u, c.esi);  // 00256AAD mov [0x0097A860], esi
        CallAt(c, 0x00292FE0, 0x00256AB8);  // 00256AB3 call 0x00292FE0
        Push(c, 0x83A934u);  // 00256AB8 push 0x83A934
        c.esi = c.eax;  // 00256ABD mov esi, eax
        CallAt(c, 0x002F5470, 0x00256AC4);  // 00256ABF call 0x002F5470
        Push(c, 0x83A934u);  // 00256AC4 push 0x83A934
        Push(c, c.eax);  // 00256AC9 push eax
        CallAt(c, 0x00300B30, 0x00256ACF);  // 00256ACA call 0x00300B30
        c.edx = 0x83A928u;  // 00256ACF mov edx, 0x83A928
        W32(0x97A864u, c.esi);  // 00256AD4 mov [0x0097A864], esi
        CallAt(c, 0x00292FE0, 0x00256ADF);  // 00256ADA call 0x00292FE0
        c.esi = c.eax;  // 00256ADF mov esi, eax
        Push(c, 0x83A928u);  // 00256AE1 push 0x83A928
        CallAt(c, 0x002F5470, 0x00256AEB);  // 00256AE6 call 0x002F5470
        Push(c, 0x83A928u);  // 00256AEB push 0x83A928
        Push(c, c.eax);  // 00256AF0 push eax
        CallAt(c, 0x00300B30, 0x00256AF6);  // 00256AF1 call 0x00300B30
        c.edx = 0x832430u;  // 00256AF6 mov edx, 0x832430
        W32(0x97A868u, c.esi);  // 00256AFB mov [0x0097A868], esi
        CallAt(c, 0x00292FE0, 0x00256B06);  // 00256B01 call 0x00292FE0
        Push(c, 0x832430u);  // 00256B06 push 0x832430
        c.esi = c.eax;  // 00256B0B mov esi, eax
        CallAt(c, 0x002F5470, 0x00256B12);  // 00256B0D call 0x002F5470
        Push(c, 0x832430u);  // 00256B12 push 0x832430
        Push(c, c.eax);  // 00256B17 push eax
        CallAt(c, 0x00300B30, 0x00256B1D);  // 00256B18 call 0x00300B30
        c.edx = 0x83A91Cu;  // 00256B1D mov edx, 0x83A91C
        W32(0x97A86Cu, c.esi);  // 00256B22 mov [0x0097A86C], esi
        CallAt(c, 0x00292FE0, 0x00256B2D);  // 00256B28 call 0x00292FE0
        Push(c, 0x83A91Cu);  // 00256B2D push 0x83A91C
        c.esi = c.eax;  // 00256B32 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256B39);  // 00256B34 call 0x002F5470
        Push(c, 0x83A91Cu);  // 00256B39 push 0x83A91C
        Push(c, c.eax);  // 00256B3E push eax
        CallAt(c, 0x00300B30, 0x00256B44);  // 00256B3F call 0x00300B30
        c.edx = 0x83A914u;  // 00256B44 mov edx, 0x83A914
        W32(0x97A870u, c.esi);  // 00256B49 mov [0x0097A870], esi
        CallAt(c, 0x00292FE0, 0x00256B54);  // 00256B4F call 0x00292FE0
        Push(c, 0x83A914u);  // 00256B54 push 0x83A914
        c.esi = c.eax;  // 00256B59 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256B60);  // 00256B5B call 0x002F5470
        c.esp = c.esp + 0x40u;  // 00256B60 add esp, 0x40
        Push(c, 0x83A914u);  // 00256B63 push 0x83A914
        Push(c, c.eax);  // 00256B68 push eax
        CallAt(c, 0x00300B30, 0x00256B6E);  // 00256B69 call 0x00300B30
        c.edx = 0x83A908u;  // 00256B6E mov edx, 0x83A908
        W32(0x97A874u, c.esi);  // 00256B73 mov [0x0097A874], esi
        CallAt(c, 0x00292FE0, 0x00256B7E);  // 00256B79 call 0x00292FE0
        Push(c, 0x83A908u);  // 00256B7E push 0x83A908
        c.esi = c.eax;  // 00256B83 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256B8A);  // 00256B85 call 0x002F5470
        Push(c, 0x83A908u);  // 00256B8A push 0x83A908
        Push(c, c.eax);  // 00256B8F push eax
        CallAt(c, 0x00300B30, 0x00256B95);  // 00256B90 call 0x00300B30
        c.edx = 0x83A8F4u;  // 00256B95 mov edx, 0x83A8F4
        W32(0x97A878u, c.esi);  // 00256B9A mov [0x0097A878], esi
        CallAt(c, 0x00292FE0, 0x00256BA5);  // 00256BA0 call 0x00292FE0
        Push(c, 0x83A8F4u);  // 00256BA5 push 0x83A8F4
        c.esi = c.eax;  // 00256BAA mov esi, eax
        CallAt(c, 0x002F5470, 0x00256BB1);  // 00256BAC call 0x002F5470
        Push(c, 0x83A8F4u);  // 00256BB1 push 0x83A8F4
        Push(c, c.eax);  // 00256BB6 push eax
        CallAt(c, 0x00300B30, 0x00256BBC);  // 00256BB7 call 0x00300B30
        c.edx = 0x83A8E8u;  // 00256BBC mov edx, 0x83A8E8
        W32(0x97A87Cu, c.esi);  // 00256BC1 mov [0x0097A87C], esi
        CallAt(c, 0x00292FE0, 0x00256BCC);  // 00256BC7 call 0x00292FE0
        Push(c, 0x83A8E8u);  // 00256BCC push 0x83A8E8
        c.esi = c.eax;  // 00256BD1 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256BD8);  // 00256BD3 call 0x002F5470
        Push(c, 0x83A8E8u);  // 00256BD8 push 0x83A8E8
        Push(c, c.eax);  // 00256BDD push eax
        CallAt(c, 0x00300B30, 0x00256BE3);  // 00256BDE call 0x00300B30
        c.edx = 0x83A8DCu;  // 00256BE3 mov edx, 0x83A8DC
        W32(0x97A880u, c.esi);  // 00256BE8 mov [0x0097A880], esi
        CallAt(c, 0x00292FE0, 0x00256BF3);  // 00256BEE call 0x00292FE0
        Push(c, 0x83A8DCu);  // 00256BF3 push 0x83A8DC
        c.esi = c.eax;  // 00256BF8 mov esi, eax
        CallAt(c, 0x002F5470, 0x00256BFF);  // 00256BFA call 0x002F5470
        Push(c, 0x83A8DCu);  // 00256BFF push 0x83A8DC
        Push(c, c.eax);  // 00256C04 push eax
        CallAt(c, 0x00300B30, 0x00256C0A);  // 00256C05 call 0x00300B30
        c.edx = 0x83A8D0u;  // 00256C0A mov edx, 0x83A8D0
        W32(0x97A884u, c.esi);  // 00256C0F mov [0x0097A884], esi
        CallAt(c, 0x00292FE0, 0x00256C1A);  // 00256C15 call 0x00292FE0
        Push(c, 0x83A8D0u);  // 00256C1A push 0x83A8D0
        c.esi = c.eax;  // 00256C1F mov esi, eax
        CallAt(c, 0x002F5470, 0x00256C26);  // 00256C21 call 0x002F5470
        Push(c, 0x83A8D0u);  // 00256C26 push 0x83A8D0
        Push(c, c.eax);  // 00256C2B push eax
        CallAt(c, 0x00300B30, 0x00256C31);  // 00256C2C call 0x00300B30
        c.esp = c.esp + 0x44u;  // 00256C31 add esp, 0x44
        W32(0x97A888u, c.esi);  // 00256C34 mov [0x0097A888], esi
        Push(c, 0x83AEC0u);  // 00256C3A push 0x83AEC0
        c.ecx = c.esp + 0x8u;  // 00256C3F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256C48);  // 00256C43 call 0x0011EB50
        Push(c, c.eax);  // 00256C48 push eax
        c.ecx = 0x984AC0u;  // 00256C49 mov ecx, 0x984AC0
        CallAt(c, 0x0011D600, 0x00256C53);  // 00256C4E call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256C53 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256C5C);  // 00256C57 call 0x0011D640
        Push(c, 0x83AECCu);  // 00256C5C push 0x83AECC
        c.ecx = c.esp + 0x8u;  // 00256C61 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256C6A);  // 00256C65 call 0x0011EB50
        Push(c, c.eax);  // 00256C6A push eax
        c.ecx = 0x984AC4u;  // 00256C6B mov ecx, 0x984AC4
        CallAt(c, 0x0011D600, 0x00256C75);  // 00256C70 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256C75 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256C7E);  // 00256C79 call 0x0011D640
        Push(c, 0x83AEB0u);  // 00256C7E push 0x83AEB0
        c.ecx = c.esp + 0x8u;  // 00256C83 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256C8C);  // 00256C87 call 0x0011EB50
        Push(c, c.eax);  // 00256C8C push eax
        c.ecx = 0x984AC8u;  // 00256C8D mov ecx, 0x984AC8
        CallAt(c, 0x0011D600, 0x00256C97);  // 00256C92 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256C97 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256CA0);  // 00256C9B call 0x0011D640
        Push(c, 0x83AEA4u);  // 00256CA0 push 0x83AEA4
        c.ecx = c.esp + 0x8u;  // 00256CA5 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256CAE);  // 00256CA9 call 0x0011EB50
        Push(c, c.eax);  // 00256CAE push eax
        c.ecx = 0x984ACCu;  // 00256CAF mov ecx, 0x984ACC
        CallAt(c, 0x0011D600, 0x00256CB9);  // 00256CB4 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256CB9 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256CC2);  // 00256CBD call 0x0011D640
        Push(c, 0x83AE9Cu);  // 00256CC2 push 0x83AE9C
        c.ecx = c.esp + 0x8u;  // 00256CC7 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256CD0);  // 00256CCB call 0x0011EB50
        Push(c, c.eax);  // 00256CD0 push eax
        c.ecx = 0x984AD0u;  // 00256CD1 mov ecx, 0x984AD0
        CallAt(c, 0x0011D600, 0x00256CDB);  // 00256CD6 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256CDB lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256CE4);  // 00256CDF call 0x0011D640
        Push(c, 0x83AE94u);  // 00256CE4 push 0x83AE94
        c.ecx = c.esp + 0x8u;  // 00256CE9 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256CF2);  // 00256CED call 0x0011EB50
        Push(c, c.eax);  // 00256CF2 push eax
        c.ecx = 0x984AD4u;  // 00256CF3 mov ecx, 0x984AD4
        CallAt(c, 0x0011D600, 0x00256CFD);  // 00256CF8 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256CFD lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256D06);  // 00256D01 call 0x0011D640
        Push(c, 0x83AE8Cu);  // 00256D06 push 0x83AE8C
        c.ecx = c.esp + 0x8u;  // 00256D0B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256D14);  // 00256D0F call 0x0011EB50
        Push(c, c.eax);  // 00256D14 push eax
        c.ecx = 0x984AD8u;  // 00256D15 mov ecx, 0x984AD8
        CallAt(c, 0x0011D600, 0x00256D1F);  // 00256D1A call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256D1F lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256D28);  // 00256D23 call 0x0011D640
        Push(c, 0x83AE84u);  // 00256D28 push 0x83AE84
        c.ecx = c.esp + 0x8u;  // 00256D2D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256D36);  // 00256D31 call 0x0011EB50
        Push(c, c.eax);  // 00256D36 push eax
        c.ecx = 0x984ADCu;  // 00256D37 mov ecx, 0x984ADC
        CallAt(c, 0x0011D600, 0x00256D41);  // 00256D3C call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256D41 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256D4A);  // 00256D45 call 0x0011D640
        Push(c, 0x83AE7Cu);  // 00256D4A push 0x83AE7C
        c.ecx = c.esp + 0x8u;  // 00256D4F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256D58);  // 00256D53 call 0x0011EB50
        Push(c, c.eax);  // 00256D58 push eax
        c.ecx = 0x984AE4u;  // 00256D59 mov ecx, 0x984AE4
        CallAt(c, 0x0011D600, 0x00256D63);  // 00256D5E call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256D63 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256D6C);  // 00256D67 call 0x0011D640
        Push(c, 0x83AE74u);  // 00256D6C push 0x83AE74
        c.ecx = c.esp + 0x8u;  // 00256D71 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256D7A);  // 00256D75 call 0x0011EB50
        Push(c, c.eax);  // 00256D7A push eax
        c.ecx = 0x984AE8u;  // 00256D7B mov ecx, 0x984AE8
        CallAt(c, 0x0011D600, 0x00256D85);  // 00256D80 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256D85 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256D8E);  // 00256D89 call 0x0011D640
        Push(c, 0x83AE6Cu);  // 00256D8E push 0x83AE6C
        c.ecx = c.esp + 0x8u;  // 00256D93 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256D9C);  // 00256D97 call 0x0011EB50
        Push(c, c.eax);  // 00256D9C push eax
        c.ecx = 0x984AE0u;  // 00256D9D mov ecx, 0x984AE0
        CallAt(c, 0x0011D600, 0x00256DA7);  // 00256DA2 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256DA7 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256DB0);  // 00256DAB call 0x0011D640
        Push(c, 0x836254u);  // 00256DB0 push 0x836254
        c.ecx = c.esp + 0x8u;  // 00256DB5 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256DBE);  // 00256DB9 call 0x0011EB50
        Push(c, c.eax);  // 00256DBE push eax
        c.ecx = 0x984AECu;  // 00256DBF mov ecx, 0x984AEC
        CallAt(c, 0x0011D600, 0x00256DC9);  // 00256DC4 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256DC9 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256DD2);  // 00256DCD call 0x0011D640
        Push(c, 0x83AE60u);  // 00256DD2 push 0x83AE60
        c.ecx = c.esp + 0x8u;  // 00256DD7 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256DE0);  // 00256DDB call 0x0011EB50
        Push(c, c.eax);  // 00256DE0 push eax
        c.ecx = 0x984AF0u;  // 00256DE1 mov ecx, 0x984AF0
        CallAt(c, 0x0011D600, 0x00256DEB);  // 00256DE6 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256DEB lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256DF4);  // 00256DEF call 0x0011D640
        Push(c, 0x831F60u);  // 00256DF4 push 0x831F60
        c.ecx = c.esp + 0x8u;  // 00256DF9 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256E02);  // 00256DFD call 0x0011EB50
        Push(c, c.eax);  // 00256E02 push eax
        c.ecx = 0x984AF4u;  // 00256E03 mov ecx, 0x984AF4
        CallAt(c, 0x0011D600, 0x00256E0D);  // 00256E08 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256E0D lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256E16);  // 00256E11 call 0x0011D640
        Push(c, 0x83AE54u);  // 00256E16 push 0x83AE54
        c.ecx = c.esp + 0x8u;  // 00256E1B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256E24);  // 00256E1F call 0x0011EB50
        Push(c, c.eax);  // 00256E24 push eax
        c.ecx = 0x984AF8u;  // 00256E25 mov ecx, 0x984AF8
        CallAt(c, 0x0011D600, 0x00256E2F);  // 00256E2A call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256E2F lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256E38);  // 00256E33 call 0x0011D640
        Push(c, 0x83AE44u);  // 00256E38 push 0x83AE44
        c.ecx = c.esp + 0x8u;  // 00256E3D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256E46);  // 00256E41 call 0x0011EB50
        Push(c, c.eax);  // 00256E46 push eax
        c.ecx = 0x984AFCu;  // 00256E47 mov ecx, 0x984AFC
        CallAt(c, 0x0011D600, 0x00256E51);  // 00256E4C call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256E51 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256E5A);  // 00256E55 call 0x0011D640
        Push(c, 0x83AE3Cu);  // 00256E5A push 0x83AE3C
        c.ecx = c.esp + 0x8u;  // 00256E5F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256E68);  // 00256E63 call 0x0011EB50
        Push(c, c.eax);  // 00256E68 push eax
        c.ecx = 0x984B00u;  // 00256E69 mov ecx, 0x984B00
        CallAt(c, 0x0011D600, 0x00256E73);  // 00256E6E call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256E73 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256E7C);  // 00256E77 call 0x0011D640
        Push(c, 0x83AE34u);  // 00256E7C push 0x83AE34
        c.ecx = c.esp + 0x8u;  // 00256E81 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256E8A);  // 00256E85 call 0x0011EB50
        Push(c, c.eax);  // 00256E8A push eax
        c.ecx = 0x984B04u;  // 00256E8B mov ecx, 0x984B04
        CallAt(c, 0x0011D600, 0x00256E95);  // 00256E90 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256E95 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256E9E);  // 00256E99 call 0x0011D640
        Push(c, 0x83AE2Cu);  // 00256E9E push 0x83AE2C
        c.ecx = c.esp + 0x8u;  // 00256EA3 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256EAC);  // 00256EA7 call 0x0011EB50
        Push(c, c.eax);  // 00256EAC push eax
        c.ecx = 0x984B08u;  // 00256EAD mov ecx, 0x984B08
        CallAt(c, 0x0011D600, 0x00256EB7);  // 00256EB2 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256EB7 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256EC0);  // 00256EBB call 0x0011D640
        Push(c, 0x82DCBCu);  // 00256EC0 push 0x82DCBC
        c.ecx = c.esp + 0x8u;  // 00256EC5 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256ECE);  // 00256EC9 call 0x0011EB50
        Push(c, c.eax);  // 00256ECE push eax
        c.ecx = 0x984B0Cu;  // 00256ECF mov ecx, 0x984B0C
        CallAt(c, 0x0011D600, 0x00256ED9);  // 00256ED4 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256ED9 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256EE2);  // 00256EDD call 0x0011D640
        Push(c, 0x83AE20u);  // 00256EE2 push 0x83AE20
        c.ecx = c.esp + 0x8u;  // 00256EE7 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256EF0);  // 00256EEB call 0x0011EB50
        Push(c, c.eax);  // 00256EF0 push eax
        c.ecx = 0x984B10u;  // 00256EF1 mov ecx, 0x984B10
        CallAt(c, 0x0011D600, 0x00256EFB);  // 00256EF6 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256EFB lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256F04);  // 00256EFF call 0x0011D640
        Push(c, 0x83AE10u);  // 00256F04 push 0x83AE10
        c.ecx = c.esp + 0x8u;  // 00256F09 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256F12);  // 00256F0D call 0x0011EB50
        Push(c, c.eax);  // 00256F12 push eax
        c.ecx = 0x984B14u;  // 00256F13 mov ecx, 0x984B14
        CallAt(c, 0x0011D600, 0x00256F1D);  // 00256F18 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256F1D lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256F26);  // 00256F21 call 0x0011D640
        Push(c, 0x83AEECu);  // 00256F26 push 0x83AEEC
        c.ecx = c.esp + 0x8u;  // 00256F2B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256F34);  // 00256F2F call 0x0011EB50
        Push(c, c.eax);  // 00256F34 push eax
        c.ecx = 0x984B18u;  // 00256F35 mov ecx, 0x984B18
        CallAt(c, 0x0011D600, 0x00256F3F);  // 00256F3A call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256F3F lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256F48);  // 00256F43 call 0x0011D640
        Push(c, 0x83AE08u);  // 00256F48 push 0x83AE08
        c.ecx = c.esp + 0x8u;  // 00256F4D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256F56);  // 00256F51 call 0x0011EB50
        Push(c, c.eax);  // 00256F56 push eax
        c.ecx = 0x984B48u;  // 00256F57 mov ecx, 0x984B48
        CallAt(c, 0x0011D600, 0x00256F61);  // 00256F5C call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256F61 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256F6A);  // 00256F65 call 0x0011D640
        Push(c, 0x83ADFCu);  // 00256F6A push 0x83ADFC
        c.ecx = c.esp + 0x8u;  // 00256F6F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256F78);  // 00256F73 call 0x0011EB50
        Push(c, c.eax);  // 00256F78 push eax
        c.ecx = 0x984B1Cu;  // 00256F79 mov ecx, 0x984B1C
        CallAt(c, 0x0011D600, 0x00256F83);  // 00256F7E call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256F83 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256F8C);  // 00256F87 call 0x0011D640
        Push(c, 0x83ADECu);  // 00256F8C push 0x83ADEC
        c.ecx = c.esp + 0x8u;  // 00256F91 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256F9A);  // 00256F95 call 0x0011EB50
        Push(c, c.eax);  // 00256F9A push eax
        c.ecx = 0x984B20u;  // 00256F9B mov ecx, 0x984B20
        CallAt(c, 0x0011D600, 0x00256FA5);  // 00256FA0 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256FA5 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256FAE);  // 00256FA9 call 0x0011D640
        Push(c, 0x83ADDCu);  // 00256FAE push 0x83ADDC
        c.ecx = c.esp + 0x8u;  // 00256FB3 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256FBC);  // 00256FB7 call 0x0011EB50
        Push(c, c.eax);  // 00256FBC push eax
        c.ecx = 0x984B24u;  // 00256FBD mov ecx, 0x984B24
        CallAt(c, 0x0011D600, 0x00256FC7);  // 00256FC2 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256FC7 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256FD0);  // 00256FCB call 0x0011D640
        Push(c, 0x83ADCCu);  // 00256FD0 push 0x83ADCC
        c.ecx = c.esp + 0x8u;  // 00256FD5 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00256FDE);  // 00256FD9 call 0x0011EB50
        Push(c, c.eax);  // 00256FDE push eax
        c.ecx = 0x984B28u;  // 00256FDF mov ecx, 0x984B28
        CallAt(c, 0x0011D600, 0x00256FE9);  // 00256FE4 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00256FE9 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00256FF2);  // 00256FED call 0x0011D640
        Push(c, 0x83ADC0u);  // 00256FF2 push 0x83ADC0
        c.ecx = c.esp + 0x8u;  // 00256FF7 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257000);  // 00256FFB call 0x0011EB50
        Push(c, c.eax);  // 00257000 push eax
        c.ecx = 0x984B2Cu;  // 00257001 mov ecx, 0x984B2C
        CallAt(c, 0x0011D600, 0x0025700B);  // 00257006 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025700B lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257014);  // 0025700F call 0x0011D640
        Push(c, 0x83ADA8u);  // 00257014 push 0x83ADA8
        c.ecx = c.esp + 0x8u;  // 00257019 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257022);  // 0025701D call 0x0011EB50
        Push(c, c.eax);  // 00257022 push eax
        c.ecx = 0x984B30u;  // 00257023 mov ecx, 0x984B30
        CallAt(c, 0x0011D600, 0x0025702D);  // 00257028 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025702D lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257036);  // 00257031 call 0x0011D640
        Push(c, 0x83AD90u);  // 00257036 push 0x83AD90
        c.ecx = c.esp + 0x8u;  // 0025703B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257044);  // 0025703F call 0x0011EB50
        Push(c, c.eax);  // 00257044 push eax
        c.ecx = 0x984B34u;  // 00257045 mov ecx, 0x984B34
        CallAt(c, 0x0011D600, 0x0025704F);  // 0025704A call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025704F lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257058);  // 00257053 call 0x0011D640
        Push(c, 0x83AD84u);  // 00257058 push 0x83AD84
        c.ecx = c.esp + 0x8u;  // 0025705D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257066);  // 00257061 call 0x0011EB50
        Push(c, c.eax);  // 00257066 push eax
        c.ecx = 0x984B38u;  // 00257067 mov ecx, 0x984B38
        CallAt(c, 0x0011D600, 0x00257071);  // 0025706C call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257071 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x0025707A);  // 00257075 call 0x0011D640
        Push(c, 0x83AD78u);  // 0025707A push 0x83AD78
        c.ecx = c.esp + 0x8u;  // 0025707F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257088);  // 00257083 call 0x0011EB50
        Push(c, c.eax);  // 00257088 push eax
        c.ecx = 0x984B3Cu;  // 00257089 mov ecx, 0x984B3C
        CallAt(c, 0x0011D600, 0x00257093);  // 0025708E call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257093 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x0025709C);  // 00257097 call 0x0011D640
        Push(c, 0x83AD6Cu);  // 0025709C push 0x83AD6C
        c.ecx = c.esp + 0x8u;  // 002570A1 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002570AA);  // 002570A5 call 0x0011EB50
        Push(c, c.eax);  // 002570AA push eax
        c.ecx = 0x984B40u;  // 002570AB mov ecx, 0x984B40
        CallAt(c, 0x0011D600, 0x002570B5);  // 002570B0 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002570B5 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002570BE);  // 002570B9 call 0x0011D640
        Push(c, 0x83AD60u);  // 002570BE push 0x83AD60
        c.ecx = c.esp + 0x8u;  // 002570C3 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002570CC);  // 002570C7 call 0x0011EB50
        Push(c, c.eax);  // 002570CC push eax
        c.ecx = 0x984B44u;  // 002570CD mov ecx, 0x984B44
        CallAt(c, 0x0011D600, 0x002570D7);  // 002570D2 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002570D7 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002570E0);  // 002570DB call 0x0011D640
        Push(c, 0x83AD54u);  // 002570E0 push 0x83AD54
        c.ecx = c.esp + 0x8u;  // 002570E5 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002570EE);  // 002570E9 call 0x0011EB50
        Push(c, c.eax);  // 002570EE push eax
        c.ecx = 0x984B4Cu;  // 002570EF mov ecx, 0x984B4C
        CallAt(c, 0x0011D600, 0x002570F9);  // 002570F4 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002570F9 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257102);  // 002570FD call 0x0011D640
        Push(c, 0x83AD40u);  // 00257102 push 0x83AD40
        c.ecx = c.esp + 0x8u;  // 00257107 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257110);  // 0025710B call 0x0011EB50
        Push(c, c.eax);  // 00257110 push eax
        c.ecx = 0x984B50u;  // 00257111 mov ecx, 0x984B50
        CallAt(c, 0x0011D600, 0x0025711B);  // 00257116 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025711B lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257124);  // 0025711F call 0x0011D640
        Push(c, 0x83AD30u);  // 00257124 push 0x83AD30
        c.ecx = c.esp + 0x8u;  // 00257129 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257132);  // 0025712D call 0x0011EB50
        Push(c, c.eax);  // 00257132 push eax
        c.ecx = 0x984B54u;  // 00257133 mov ecx, 0x984B54
        CallAt(c, 0x0011D600, 0x0025713D);  // 00257138 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025713D lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257146);  // 00257141 call 0x0011D640
        Push(c, 0x83AD20u);  // 00257146 push 0x83AD20
        c.ecx = c.esp + 0x8u;  // 0025714B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257154);  // 0025714F call 0x0011EB50
        Push(c, c.eax);  // 00257154 push eax
        c.ecx = 0x984B58u;  // 00257155 mov ecx, 0x984B58
        CallAt(c, 0x0011D600, 0x0025715F);  // 0025715A call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025715F lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257168);  // 00257163 call 0x0011D640
        Push(c, 0x83AD18u);  // 00257168 push 0x83AD18
        c.ecx = c.esp + 0x8u;  // 0025716D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257176);  // 00257171 call 0x0011EB50
        Push(c, c.eax);  // 00257176 push eax
        c.ecx = 0x984B5Cu;  // 00257177 mov ecx, 0x984B5C
        CallAt(c, 0x0011D600, 0x00257181);  // 0025717C call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257181 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x0025718A);  // 00257185 call 0x0011D640
        Push(c, 0x83AD10u);  // 0025718A push 0x83AD10
        c.ecx = c.esp + 0x8u;  // 0025718F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257198);  // 00257193 call 0x0011EB50
        Push(c, c.eax);  // 00257198 push eax
        c.ecx = 0x984B60u;  // 00257199 mov ecx, 0x984B60
        CallAt(c, 0x0011D600, 0x002571A3);  // 0025719E call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002571A3 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002571AC);  // 002571A7 call 0x0011D640
        Push(c, 0x82B690u);  // 002571AC push 0x82B690
        c.ecx = c.esp + 0x8u;  // 002571B1 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002571BA);  // 002571B5 call 0x0011EB50
        Push(c, c.eax);  // 002571BA push eax
        c.ecx = 0x984B64u;  // 002571BB mov ecx, 0x984B64
        CallAt(c, 0x0011D600, 0x002571C5);  // 002571C0 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002571C5 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002571CE);  // 002571C9 call 0x0011D640
        Push(c, 0x83AD00u);  // 002571CE push 0x83AD00
        c.ecx = c.esp + 0x8u;  // 002571D3 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002571DC);  // 002571D7 call 0x0011EB50
        Push(c, c.eax);  // 002571DC push eax
        c.ecx = 0x984B68u;  // 002571DD mov ecx, 0x984B68
        CallAt(c, 0x0011D600, 0x002571E7);  // 002571E2 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002571E7 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002571F0);  // 002571EB call 0x0011D640
        Push(c, 0x83ACF0u);  // 002571F0 push 0x83ACF0
        c.ecx = c.esp + 0x8u;  // 002571F5 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002571FE);  // 002571F9 call 0x0011EB50
        Push(c, c.eax);  // 002571FE push eax
        c.ecx = 0x984B6Cu;  // 002571FF mov ecx, 0x984B6C
        CallAt(c, 0x0011D600, 0x00257209);  // 00257204 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257209 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257212);  // 0025720D call 0x0011D640
        Push(c, 0x83ACD8u);  // 00257212 push 0x83ACD8
        c.ecx = c.esp + 0x8u;  // 00257217 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257220);  // 0025721B call 0x0011EB50
        Push(c, c.eax);  // 00257220 push eax
        c.ecx = 0x984B70u;  // 00257221 mov ecx, 0x984B70
        CallAt(c, 0x0011D600, 0x0025722B);  // 00257226 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025722B lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257234);  // 0025722F call 0x0011D640
        Push(c, 0x83ACCCu);  // 00257234 push 0x83ACCC
        c.ecx = c.esp + 0x8u;  // 00257239 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257242);  // 0025723D call 0x0011EB50
        Push(c, c.eax);  // 00257242 push eax
        c.ecx = 0x984B74u;  // 00257243 mov ecx, 0x984B74
        CallAt(c, 0x0011D600, 0x0025724D);  // 00257248 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025724D lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257256);  // 00257251 call 0x0011D640
        Push(c, 0x83ACC4u);  // 00257256 push 0x83ACC4
        c.ecx = c.esp + 0x8u;  // 0025725B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257264);  // 0025725F call 0x0011EB50
        Push(c, c.eax);  // 00257264 push eax
        c.ecx = 0x984B78u;  // 00257265 mov ecx, 0x984B78
        CallAt(c, 0x0011D600, 0x0025726F);  // 0025726A call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025726F lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257278);  // 00257273 call 0x0011D640
        Push(c, 0x83ACBCu);  // 00257278 push 0x83ACBC
        c.ecx = c.esp + 0x8u;  // 0025727D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257286);  // 00257281 call 0x0011EB50
        Push(c, c.eax);  // 00257286 push eax
        c.ecx = 0x984B7Cu;  // 00257287 mov ecx, 0x984B7C
        CallAt(c, 0x0011D600, 0x00257291);  // 0025728C call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257291 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x0025729A);  // 00257295 call 0x0011D640
        Push(c, 0x8325DCu);  // 0025729A push 0x8325DC
        c.ecx = c.esp + 0x8u;  // 0025729F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002572A8);  // 002572A3 call 0x0011EB50
        Push(c, c.eax);  // 002572A8 push eax
        c.ecx = 0x984B80u;  // 002572A9 mov ecx, 0x984B80
        CallAt(c, 0x0011D600, 0x002572B3);  // 002572AE call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002572B3 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002572BC);  // 002572B7 call 0x0011D640
        Push(c, 0x83B7C4u);  // 002572BC push 0x83B7C4
        c.ecx = c.esp + 0x8u;  // 002572C1 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002572CA);  // 002572C5 call 0x0011EB50
        Push(c, c.eax);  // 002572CA push eax
        c.ecx = 0x984B84u;  // 002572CB mov ecx, 0x984B84
        CallAt(c, 0x0011D600, 0x002572D5);  // 002572D0 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002572D5 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002572DE);  // 002572D9 call 0x0011D640
        Push(c, 0x83ACB0u);  // 002572DE push 0x83ACB0
        c.ecx = c.esp + 0x8u;  // 002572E3 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002572EC);  // 002572E7 call 0x0011EB50
        Push(c, c.eax);  // 002572EC push eax
        c.ecx = 0x984B88u;  // 002572ED mov ecx, 0x984B88
        CallAt(c, 0x0011D600, 0x002572F7);  // 002572F2 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002572F7 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257300);  // 002572FB call 0x0011D640
        Push(c, 0x83ACA0u);  // 00257300 push 0x83ACA0
        c.ecx = c.esp + 0x8u;  // 00257305 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025730E);  // 00257309 call 0x0011EB50
        Push(c, c.eax);  // 0025730E push eax
        c.ecx = 0x984B8Cu;  // 0025730F mov ecx, 0x984B8C
        CallAt(c, 0x0011D600, 0x00257319);  // 00257314 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257319 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257322);  // 0025731D call 0x0011D640
        Push(c, 0x83AC94u);  // 00257322 push 0x83AC94
        c.ecx = c.esp + 0x8u;  // 00257327 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257330);  // 0025732B call 0x0011EB50
        Push(c, c.eax);  // 00257330 push eax
        c.ecx = 0x984B90u;  // 00257331 mov ecx, 0x984B90
        CallAt(c, 0x0011D600, 0x0025733B);  // 00257336 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025733B lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257344);  // 0025733F call 0x0011D640
        Push(c, 0x83AC88u);  // 00257344 push 0x83AC88
        c.ecx = c.esp + 0x8u;  // 00257349 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257352);  // 0025734D call 0x0011EB50
        Push(c, c.eax);  // 00257352 push eax
        c.ecx = 0x984B94u;  // 00257353 mov ecx, 0x984B94
        CallAt(c, 0x0011D600, 0x0025735D);  // 00257358 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025735D lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257366);  // 00257361 call 0x0011D640
        Push(c, 0x8367A4u);  // 00257366 push 0x8367A4
        c.ecx = c.esp + 0x8u;  // 0025736B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257374);  // 0025736F call 0x0011EB50
        Push(c, c.eax);  // 00257374 push eax
        c.ecx = 0x984B98u;  // 00257375 mov ecx, 0x984B98
        CallAt(c, 0x0011D600, 0x0025737F);  // 0025737A call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025737F lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257388);  // 00257383 call 0x0011D640
        Push(c, 0x83AC7Cu);  // 00257388 push 0x83AC7C
        c.ecx = c.esp + 0x8u;  // 0025738D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257396);  // 00257391 call 0x0011EB50
        Push(c, c.eax);  // 00257396 push eax
        c.ecx = 0x984B9Cu;  // 00257397 mov ecx, 0x984B9C
        CallAt(c, 0x0011D600, 0x002573A1);  // 0025739C call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002573A1 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002573AA);  // 002573A5 call 0x0011D640
        Push(c, 0x83AC6Cu);  // 002573AA push 0x83AC6C
        c.ecx = c.esp + 0x8u;  // 002573AF lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002573B8);  // 002573B3 call 0x0011EB50
        Push(c, c.eax);  // 002573B8 push eax
        c.ecx = 0x984BA0u;  // 002573B9 mov ecx, 0x984BA0
        CallAt(c, 0x0011D600, 0x002573C3);  // 002573BE call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002573C3 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002573CC);  // 002573C7 call 0x0011D640
        Push(c, 0x83AC64u);  // 002573CC push 0x83AC64
        c.ecx = c.esp + 0x8u;  // 002573D1 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002573DA);  // 002573D5 call 0x0011EB50
        Push(c, c.eax);  // 002573DA push eax
        c.ecx = 0x984BA4u;  // 002573DB mov ecx, 0x984BA4
        CallAt(c, 0x0011D600, 0x002573E5);  // 002573E0 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002573E5 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002573EE);  // 002573E9 call 0x0011D640
        Push(c, 0x83BB08u);  // 002573EE push 0x83BB08
        c.ecx = c.esp + 0x8u;  // 002573F3 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002573FC);  // 002573F7 call 0x0011EB50
        Push(c, c.eax);  // 002573FC push eax
        c.ecx = 0x984BA8u;  // 002573FD mov ecx, 0x984BA8
        CallAt(c, 0x0011D600, 0x00257407);  // 00257402 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257407 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257410);  // 0025740B call 0x0011D640
        Push(c, 0x83AC5Cu);  // 00257410 push 0x83AC5C
        c.ecx = c.esp + 0x8u;  // 00257415 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025741E);  // 00257419 call 0x0011EB50
        Push(c, c.eax);  // 0025741E push eax
        c.ecx = 0x984BACu;  // 0025741F mov ecx, 0x984BAC
        CallAt(c, 0x0011D600, 0x00257429);  // 00257424 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257429 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257432);  // 0025742D call 0x0011D640
        Push(c, 0x83AC50u);  // 00257432 push 0x83AC50
        c.ecx = c.esp + 0x8u;  // 00257437 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257440);  // 0025743B call 0x0011EB50
        Push(c, c.eax);  // 00257440 push eax
        c.ecx = 0x984BB0u;  // 00257441 mov ecx, 0x984BB0
        CallAt(c, 0x0011D600, 0x0025744B);  // 00257446 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025744B lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257454);  // 0025744F call 0x0011D640
        Push(c, 0x83AC44u);  // 00257454 push 0x83AC44
        c.ecx = c.esp + 0x8u;  // 00257459 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257462);  // 0025745D call 0x0011EB50
        Push(c, c.eax);  // 00257462 push eax
        c.ecx = 0x984BB4u;  // 00257463 mov ecx, 0x984BB4
        CallAt(c, 0x0011D600, 0x0025746D);  // 00257468 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025746D lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257476);  // 00257471 call 0x0011D640
        Push(c, 0x82D25Cu);  // 00257476 push 0x82D25C
        c.ecx = c.esp + 0x8u;  // 0025747B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257484);  // 0025747F call 0x0011EB50
        Push(c, c.eax);  // 00257484 push eax
        c.ecx = 0x984BB8u;  // 00257485 mov ecx, 0x984BB8
        CallAt(c, 0x0011D600, 0x0025748F);  // 0025748A call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025748F lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257498);  // 00257493 call 0x0011D640
        Push(c, 0x83AC38u);  // 00257498 push 0x83AC38
        c.ecx = c.esp + 0x8u;  // 0025749D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002574A6);  // 002574A1 call 0x0011EB50
        Push(c, c.eax);  // 002574A6 push eax
        c.ecx = 0x984BBCu;  // 002574A7 mov ecx, 0x984BBC
        CallAt(c, 0x0011D600, 0x002574B1);  // 002574AC call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002574B1 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002574BA);  // 002574B5 call 0x0011D640
        Push(c, 0x831F68u);  // 002574BA push 0x831F68
        c.ecx = c.esp + 0x8u;  // 002574BF lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002574C8);  // 002574C3 call 0x0011EB50
        Push(c, c.eax);  // 002574C8 push eax
        c.ecx = 0x984BC0u;  // 002574C9 mov ecx, 0x984BC0
        CallAt(c, 0x0011D600, 0x002574D3);  // 002574CE call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002574D3 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002574DC);  // 002574D7 call 0x0011D640
        Push(c, 0x83AC24u);  // 002574DC push 0x83AC24
        c.ecx = c.esp + 0x8u;  // 002574E1 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002574EA);  // 002574E5 call 0x0011EB50
        Push(c, c.eax);  // 002574EA push eax
        c.ecx = 0x984BC8u;  // 002574EB mov ecx, 0x984BC8
        CallAt(c, 0x0011D600, 0x002574F5);  // 002574F0 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002574F5 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002574FE);  // 002574F9 call 0x0011D640
        Push(c, 0x83AC1Cu);  // 002574FE push 0x83AC1C
        c.ecx = c.esp + 0x8u;  // 00257503 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025750C);  // 00257507 call 0x0011EB50
        Push(c, c.eax);  // 0025750C push eax
        c.ecx = 0x984BCCu;  // 0025750D mov ecx, 0x984BCC
        CallAt(c, 0x0011D600, 0x00257517);  // 00257512 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257517 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257520);  // 0025751B call 0x0011D640
        Push(c, 0x83AC10u);  // 00257520 push 0x83AC10
        c.ecx = c.esp + 0x8u;  // 00257525 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025752E);  // 00257529 call 0x0011EB50
        Push(c, c.eax);  // 0025752E push eax
        c.ecx = 0x984BD0u;  // 0025752F mov ecx, 0x984BD0
        CallAt(c, 0x0011D600, 0x00257539);  // 00257534 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257539 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257542);  // 0025753D call 0x0011D640
        Push(c, 0x8367FCu);  // 00257542 push 0x8367FC
        c.ecx = c.esp + 0x8u;  // 00257547 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257550);  // 0025754B call 0x0011EB50
        Push(c, c.eax);  // 00257550 push eax
        c.ecx = 0x984BD4u;  // 00257551 mov ecx, 0x984BD4
        CallAt(c, 0x0011D600, 0x0025755B);  // 00257556 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025755B lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257564);  // 0025755F call 0x0011D640
        Push(c, 0x83ABFCu);  // 00257564 push 0x83ABFC
        c.ecx = c.esp + 0x8u;  // 00257569 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257572);  // 0025756D call 0x0011EB50
        Push(c, c.eax);  // 00257572 push eax
        c.ecx = 0x984BD8u;  // 00257573 mov ecx, 0x984BD8
        CallAt(c, 0x0011D600, 0x0025757D);  // 00257578 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025757D lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257586);  // 00257581 call 0x0011D640
        Push(c, 0x83ABE8u);  // 00257586 push 0x83ABE8
        c.ecx = c.esp + 0x8u;  // 0025758B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257594);  // 0025758F call 0x0011EB50
        Push(c, c.eax);  // 00257594 push eax
        c.ecx = 0x984BDCu;  // 00257595 mov ecx, 0x984BDC
        CallAt(c, 0x0011D600, 0x0025759F);  // 0025759A call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025759F lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002575A8);  // 002575A3 call 0x0011D640
        Push(c, 0x83ABD4u);  // 002575A8 push 0x83ABD4
        c.ecx = c.esp + 0x8u;  // 002575AD lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002575B6);  // 002575B1 call 0x0011EB50
        Push(c, c.eax);  // 002575B6 push eax
        c.ecx = 0x984BE0u;  // 002575B7 mov ecx, 0x984BE0
        CallAt(c, 0x0011D600, 0x002575C1);  // 002575BC call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002575C1 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002575CA);  // 002575C5 call 0x0011D640
        Push(c, 0x83B7B4u);  // 002575CA push 0x83B7B4
        c.ecx = c.esp + 0x8u;  // 002575CF lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002575D8);  // 002575D3 call 0x0011EB50
        Push(c, c.eax);  // 002575D8 push eax
        c.ecx = 0x984BE4u;  // 002575D9 mov ecx, 0x984BE4
        CallAt(c, 0x0011D600, 0x002575E3);  // 002575DE call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002575E3 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002575EC);  // 002575E7 call 0x0011D640
        Push(c, 0x82B498u);  // 002575EC push 0x82B498
        c.ecx = c.esp + 0x8u;  // 002575F1 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002575FA);  // 002575F5 call 0x0011EB50
        Push(c, c.eax);  // 002575FA push eax
        c.ecx = 0x984BE8u;  // 002575FB mov ecx, 0x984BE8
        CallAt(c, 0x0011D600, 0x00257605);  // 00257600 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257605 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x0025760E);  // 00257609 call 0x0011D640
        Push(c, 0x83ABC8u);  // 0025760E push 0x83ABC8
        c.ecx = c.esp + 0x8u;  // 00257613 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025761C);  // 00257617 call 0x0011EB50
        Push(c, c.eax);  // 0025761C push eax
        c.ecx = 0x984BECu;  // 0025761D mov ecx, 0x984BEC
        CallAt(c, 0x0011D600, 0x00257627);  // 00257622 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257627 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257630);  // 0025762B call 0x0011D640
        Push(c, 0x83ABBCu);  // 00257630 push 0x83ABBC
        c.ecx = c.esp + 0x8u;  // 00257635 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025763E);  // 00257639 call 0x0011EB50
        Push(c, c.eax);  // 0025763E push eax
        c.ecx = 0x984BF0u;  // 0025763F mov ecx, 0x984BF0
        CallAt(c, 0x0011D600, 0x00257649);  // 00257644 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257649 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257652);  // 0025764D call 0x0011D640
        Push(c, 0x83ABA8u);  // 00257652 push 0x83ABA8
        c.ecx = c.esp + 0x8u;  // 00257657 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257660);  // 0025765B call 0x0011EB50
        Push(c, c.eax);  // 00257660 push eax
        c.ecx = 0x984BF4u;  // 00257661 mov ecx, 0x984BF4
        CallAt(c, 0x0011D600, 0x0025766B);  // 00257666 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025766B lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257674);  // 0025766F call 0x0011D640
        Push(c, 0x83AB98u);  // 00257674 push 0x83AB98
        c.ecx = c.esp + 0x8u;  // 00257679 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257682);  // 0025767D call 0x0011EB50
        Push(c, c.eax);  // 00257682 push eax
        c.ecx = 0x984BF8u;  // 00257683 mov ecx, 0x984BF8
        CallAt(c, 0x0011D600, 0x0025768D);  // 00257688 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025768D lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257696);  // 00257691 call 0x0011D640
        Push(c, 0x83AB88u);  // 00257696 push 0x83AB88
        c.ecx = c.esp + 0x8u;  // 0025769B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002576A4);  // 0025769F call 0x0011EB50
        Push(c, c.eax);  // 002576A4 push eax
        c.ecx = 0x984BFCu;  // 002576A5 mov ecx, 0x984BFC
        CallAt(c, 0x0011D600, 0x002576AF);  // 002576AA call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002576AF lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002576B8);  // 002576B3 call 0x0011D640
        Push(c, 0x83AB78u);  // 002576B8 push 0x83AB78
        c.ecx = c.esp + 0x8u;  // 002576BD lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002576C6);  // 002576C1 call 0x0011EB50
        Push(c, c.eax);  // 002576C6 push eax
        c.ecx = 0x984C00u;  // 002576C7 mov ecx, 0x984C00
        CallAt(c, 0x0011D600, 0x002576D1);  // 002576CC call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002576D1 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002576DA);  // 002576D5 call 0x0011D640
        Push(c, 0x83AB60u);  // 002576DA push 0x83AB60
        c.ecx = c.esp + 0x8u;  // 002576DF lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002576E8);  // 002576E3 call 0x0011EB50
        Push(c, c.eax);  // 002576E8 push eax
        c.ecx = 0x984C04u;  // 002576E9 mov ecx, 0x984C04
        CallAt(c, 0x0011D600, 0x002576F3);  // 002576EE call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002576F3 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002576FC);  // 002576F7 call 0x0011D640
        Push(c, 0x83AB48u);  // 002576FC push 0x83AB48
        c.ecx = c.esp + 0x8u;  // 00257701 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025770A);  // 00257705 call 0x0011EB50
        Push(c, c.eax);  // 0025770A push eax
        c.ecx = 0x984C08u;  // 0025770B mov ecx, 0x984C08
        CallAt(c, 0x0011D600, 0x00257715);  // 00257710 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257715 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x0025771E);  // 00257719 call 0x0011D640
        Push(c, 0x83AB3Cu);  // 0025771E push 0x83AB3C
        c.ecx = c.esp + 0x8u;  // 00257723 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025772C);  // 00257727 call 0x0011EB50
        Push(c, c.eax);  // 0025772C push eax
        c.ecx = 0x984C0Cu;  // 0025772D mov ecx, 0x984C0C
        CallAt(c, 0x0011D600, 0x00257737);  // 00257732 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257737 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257740);  // 0025773B call 0x0011D640
        Push(c, 0x83AB30u);  // 00257740 push 0x83AB30
        c.ecx = c.esp + 0x8u;  // 00257745 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025774E);  // 00257749 call 0x0011EB50
        Push(c, c.eax);  // 0025774E push eax
        c.ecx = 0x984C10u;  // 0025774F mov ecx, 0x984C10
        CallAt(c, 0x0011D600, 0x00257759);  // 00257754 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257759 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257762);  // 0025775D call 0x0011D640
        Push(c, 0x83AB24u);  // 00257762 push 0x83AB24
        c.ecx = c.esp + 0x8u;  // 00257767 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257770);  // 0025776B call 0x0011EB50
        Push(c, c.eax);  // 00257770 push eax
        c.ecx = 0x984C14u;  // 00257771 mov ecx, 0x984C14
        CallAt(c, 0x0011D600, 0x0025777B);  // 00257776 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025777B lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257784);  // 0025777F call 0x0011D640
        Push(c, 0x83AB18u);  // 00257784 push 0x83AB18
        c.ecx = c.esp + 0x8u;  // 00257789 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257792);  // 0025778D call 0x0011EB50
        Push(c, c.eax);  // 00257792 push eax
        c.ecx = 0x984C18u;  // 00257793 mov ecx, 0x984C18
        CallAt(c, 0x0011D600, 0x0025779D);  // 00257798 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025779D lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002577A6);  // 002577A1 call 0x0011D640
        Push(c, 0x83AB0Cu);  // 002577A6 push 0x83AB0C
        c.ecx = c.esp + 0x8u;  // 002577AB lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002577B4);  // 002577AF call 0x0011EB50
        Push(c, c.eax);  // 002577B4 push eax
        c.ecx = 0x984C1Cu;  // 002577B5 mov ecx, 0x984C1C
        CallAt(c, 0x0011D600, 0x002577BF);  // 002577BA call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002577BF lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002577C8);  // 002577C3 call 0x0011D640
        Push(c, 0x83AAFCu);  // 002577C8 push 0x83AAFC
        c.ecx = c.esp + 0x8u;  // 002577CD lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002577D6);  // 002577D1 call 0x0011EB50
        Push(c, c.eax);  // 002577D6 push eax
        c.ecx = 0x984C20u;  // 002577D7 mov ecx, 0x984C20
        CallAt(c, 0x0011D600, 0x002577E1);  // 002577DC call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002577E1 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002577EA);  // 002577E5 call 0x0011D640
        Push(c, 0x83AAECu);  // 002577EA push 0x83AAEC
        c.ecx = c.esp + 0x8u;  // 002577EF lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002577F8);  // 002577F3 call 0x0011EB50
        Push(c, c.eax);  // 002577F8 push eax
        c.ecx = 0x984C24u;  // 002577F9 mov ecx, 0x984C24
        CallAt(c, 0x0011D600, 0x00257803);  // 002577FE call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257803 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x0025780C);  // 00257807 call 0x0011D640
        Push(c, 0x83AAE4u);  // 0025780C push 0x83AAE4
        c.ecx = c.esp + 0x8u;  // 00257811 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025781A);  // 00257815 call 0x0011EB50
        Push(c, c.eax);  // 0025781A push eax
        c.ecx = 0x984C28u;  // 0025781B mov ecx, 0x984C28
        CallAt(c, 0x0011D600, 0x00257825);  // 00257820 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257825 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x0025782E);  // 00257829 call 0x0011D640
        Push(c, 0x83680Cu);  // 0025782E push 0x83680C
        c.ecx = c.esp + 0x8u;  // 00257833 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025783C);  // 00257837 call 0x0011EB50
        Push(c, c.eax);  // 0025783C push eax
        c.ecx = 0x984C2Cu;  // 0025783D mov ecx, 0x984C2C
        CallAt(c, 0x0011D600, 0x00257847);  // 00257842 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257847 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257850);  // 0025784B call 0x0011D640
        Push(c, 0x82C0D8u);  // 00257850 push 0x82C0D8
        c.ecx = c.esp + 0x8u;  // 00257855 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025785E);  // 00257859 call 0x0011EB50
        Push(c, c.eax);  // 0025785E push eax
        c.ecx = 0x984C30u;  // 0025785F mov ecx, 0x984C30
        CallAt(c, 0x0011D600, 0x00257869);  // 00257864 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257869 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257872);  // 0025786D call 0x0011D640
        Push(c, 0x83AADCu);  // 00257872 push 0x83AADC
        c.ecx = c.esp + 0x8u;  // 00257877 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257880);  // 0025787B call 0x0011EB50
        Push(c, c.eax);  // 00257880 push eax
        c.ecx = 0x984C34u;  // 00257881 mov ecx, 0x984C34
        CallAt(c, 0x0011D600, 0x0025788B);  // 00257886 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025788B lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257894);  // 0025788F call 0x0011D640
        Push(c, 0x83AAD0u);  // 00257894 push 0x83AAD0
        c.ecx = c.esp + 0x8u;  // 00257899 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002578A2);  // 0025789D call 0x0011EB50
        Push(c, c.eax);  // 002578A2 push eax
        c.ecx = 0x984C38u;  // 002578A3 mov ecx, 0x984C38
        CallAt(c, 0x0011D600, 0x002578AD);  // 002578A8 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002578AD lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002578B6);  // 002578B1 call 0x0011D640
        Push(c, 0x83AAC4u);  // 002578B6 push 0x83AAC4
        c.ecx = c.esp + 0x8u;  // 002578BB lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002578C4);  // 002578BF call 0x0011EB50
        Push(c, c.eax);  // 002578C4 push eax
        c.ecx = 0x984C3Cu;  // 002578C5 mov ecx, 0x984C3C
        CallAt(c, 0x0011D600, 0x002578CF);  // 002578CA call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002578CF lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002578D8);  // 002578D3 call 0x0011D640
        Push(c, 0x83AAB8u);  // 002578D8 push 0x83AAB8
        c.ecx = c.esp + 0x8u;  // 002578DD lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002578E6);  // 002578E1 call 0x0011EB50
        Push(c, c.eax);  // 002578E6 push eax
        c.ecx = 0x984C40u;  // 002578E7 mov ecx, 0x984C40
        CallAt(c, 0x0011D600, 0x002578F1);  // 002578EC call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002578F1 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002578FA);  // 002578F5 call 0x0011D640
        Push(c, 0x83AAACu);  // 002578FA push 0x83AAAC
        c.ecx = c.esp + 0x8u;  // 002578FF lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257908);  // 00257903 call 0x0011EB50
        Push(c, c.eax);  // 00257908 push eax
        c.ecx = 0x984C44u;  // 00257909 mov ecx, 0x984C44
        CallAt(c, 0x0011D600, 0x00257913);  // 0025790E call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257913 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x0025791C);  // 00257917 call 0x0011D640
        Push(c, 0x83AA9Cu);  // 0025791C push 0x83AA9C
        c.ecx = c.esp + 0x8u;  // 00257921 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025792A);  // 00257925 call 0x0011EB50
        Push(c, c.eax);  // 0025792A push eax
        c.ecx = 0x984C48u;  // 0025792B mov ecx, 0x984C48
        CallAt(c, 0x0011D600, 0x00257935);  // 00257930 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257935 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x0025793E);  // 00257939 call 0x0011D640
        Push(c, 0x83AA84u);  // 0025793E push 0x83AA84
        c.ecx = c.esp + 0x8u;  // 00257943 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025794C);  // 00257947 call 0x0011EB50
        Push(c, c.eax);  // 0025794C push eax
        c.ecx = 0x984C4Cu;  // 0025794D mov ecx, 0x984C4C
        CallAt(c, 0x0011D600, 0x00257957);  // 00257952 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257957 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257960);  // 0025795B call 0x0011D640
        Push(c, 0x83AA78u);  // 00257960 push 0x83AA78
        c.ecx = c.esp + 0x8u;  // 00257965 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0025796E);  // 00257969 call 0x0011EB50
        Push(c, c.eax);  // 0025796E push eax
        c.ecx = 0x984C50u;  // 0025796F mov ecx, 0x984C50
        CallAt(c, 0x0011D600, 0x00257979);  // 00257974 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257979 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257982);  // 0025797D call 0x0011D640
        Push(c, 0x83AA68u);  // 00257982 push 0x83AA68
        c.ecx = c.esp + 0x8u;  // 00257987 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257990);  // 0025798B call 0x0011EB50
        Push(c, c.eax);  // 00257990 push eax
        c.ecx = 0x984C54u;  // 00257991 mov ecx, 0x984C54
        CallAt(c, 0x0011D600, 0x0025799B);  // 00257996 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 0025799B lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002579A4);  // 0025799F call 0x0011D640
        Push(c, 0x83AA60u);  // 002579A4 push 0x83AA60
        c.ecx = c.esp + 0x8u;  // 002579A9 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002579B2);  // 002579AD call 0x0011EB50
        Push(c, c.eax);  // 002579B2 push eax
        c.ecx = 0x984C58u;  // 002579B3 mov ecx, 0x984C58
        CallAt(c, 0x0011D600, 0x002579BD);  // 002579B8 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002579BD lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002579C6);  // 002579C1 call 0x0011D640
        Push(c, 0x83AA58u);  // 002579C6 push 0x83AA58
        c.ecx = c.esp + 0x8u;  // 002579CB lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002579D4);  // 002579CF call 0x0011EB50
        Push(c, c.eax);  // 002579D4 push eax
        c.ecx = 0x984C5Cu;  // 002579D5 mov ecx, 0x984C5C
        CallAt(c, 0x0011D600, 0x002579DF);  // 002579DA call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 002579DF lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x002579E8);  // 002579E3 call 0x0011D640
        Push(c, 0x83AA4Cu);  // 002579E8 push 0x83AA4C
        c.ecx = c.esp + 0x8u;  // 002579ED lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x002579F6);  // 002579F1 call 0x0011EB50
        Push(c, c.eax);  // 002579F6 push eax
        c.ecx = 0x984C60u;  // 002579F7 mov ecx, 0x984C60
        CallAt(c, 0x0011D600, 0x00257A01);  // 002579FC call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257A01 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257A0A);  // 00257A05 call 0x0011D640
        Push(c, 0x83AA3Cu);  // 00257A0A push 0x83AA3C
        c.ecx = c.esp + 0x8u;  // 00257A0F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257A18);  // 00257A13 call 0x0011EB50
        Push(c, c.eax);  // 00257A18 push eax
        c.ecx = 0x984C68u;  // 00257A19 mov ecx, 0x984C68
        CallAt(c, 0x0011D600, 0x00257A23);  // 00257A1E call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257A23 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257A2C);  // 00257A27 call 0x0011D640
        Push(c, 0x83AA2Cu);  // 00257A2C push 0x83AA2C
        c.ecx = c.esp + 0x8u;  // 00257A31 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257A3A);  // 00257A35 call 0x0011EB50
        Push(c, c.eax);  // 00257A3A push eax
        c.ecx = 0x984C6Cu;  // 00257A3B mov ecx, 0x984C6C
        CallAt(c, 0x0011D600, 0x00257A45);  // 00257A40 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257A45 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257A4E);  // 00257A49 call 0x0011D640
        Push(c, 0x83AA1Cu);  // 00257A4E push 0x83AA1C
        c.ecx = c.esp + 0x8u;  // 00257A53 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257A5C);  // 00257A57 call 0x0011EB50
        Push(c, c.eax);  // 00257A5C push eax
        c.ecx = 0x984C64u;  // 00257A5D mov ecx, 0x984C64
        CallAt(c, 0x0011D600, 0x00257A67);  // 00257A62 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257A67 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257A70);  // 00257A6B call 0x0011D640
        Push(c, 0x83AA10u);  // 00257A70 push 0x83AA10
        c.ecx = c.esp + 0x8u;  // 00257A75 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257A7E);  // 00257A79 call 0x0011EB50
        Push(c, c.eax);  // 00257A7E push eax
        c.ecx = 0x984C70u;  // 00257A7F mov ecx, 0x984C70
        CallAt(c, 0x0011D600, 0x00257A89);  // 00257A84 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257A89 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257A92);  // 00257A8D call 0x0011D640
        Push(c, 0x83AA04u);  // 00257A92 push 0x83AA04
        c.ecx = c.esp + 0x8u;  // 00257A97 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257AA0);  // 00257A9B call 0x0011EB50
        Push(c, c.eax);  // 00257AA0 push eax
        c.ecx = 0x984C74u;  // 00257AA1 mov ecx, 0x984C74
        CallAt(c, 0x0011D600, 0x00257AAB);  // 00257AA6 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257AAB lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257AB4);  // 00257AAF call 0x0011D640
        Push(c, 0x83A9F0u);  // 00257AB4 push 0x83A9F0
        c.ecx = c.esp + 0x8u;  // 00257AB9 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257AC2);  // 00257ABD call 0x0011EB50
        Push(c, c.eax);  // 00257AC2 push eax
        c.ecx = 0x984C78u;  // 00257AC3 mov ecx, 0x984C78
        CallAt(c, 0x0011D600, 0x00257ACD);  // 00257AC8 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257ACD lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257AD6);  // 00257AD1 call 0x0011D640
        Push(c, 0x83A9DCu);  // 00257AD6 push 0x83A9DC
        c.ecx = c.esp + 0x8u;  // 00257ADB lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257AE4);  // 00257ADF call 0x0011EB50
        Push(c, c.eax);  // 00257AE4 push eax
        c.ecx = 0x984C80u;  // 00257AE5 mov ecx, 0x984C80
        CallAt(c, 0x0011D600, 0x00257AEF);  // 00257AEA call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257AEF lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257AF8);  // 00257AF3 call 0x0011D640
        Push(c, 0x83A9C8u);  // 00257AF8 push 0x83A9C8
        c.ecx = c.esp + 0x8u;  // 00257AFD lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257B06);  // 00257B01 call 0x0011EB50
        Push(c, c.eax);  // 00257B06 push eax
        c.ecx = 0x984C84u;  // 00257B07 mov ecx, 0x984C84
        CallAt(c, 0x0011D600, 0x00257B11);  // 00257B0C call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257B11 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257B1A);  // 00257B15 call 0x0011D640
        Push(c, 0x83A9B4u);  // 00257B1A push 0x83A9B4
        c.ecx = c.esp + 0x8u;  // 00257B1F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257B28);  // 00257B23 call 0x0011EB50
        Push(c, c.eax);  // 00257B28 push eax
        c.ecx = 0x984C7Cu;  // 00257B29 mov ecx, 0x984C7C
        CallAt(c, 0x0011D600, 0x00257B33);  // 00257B2E call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257B33 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257B3C);  // 00257B37 call 0x0011D640
        Push(c, 0x83A9A4u);  // 00257B3C push 0x83A9A4
        c.ecx = c.esp + 0x8u;  // 00257B41 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257B4A);  // 00257B45 call 0x0011EB50
        Push(c, c.eax);  // 00257B4A push eax
        c.ecx = 0x984C8Cu;  // 00257B4B mov ecx, 0x984C8C
        CallAt(c, 0x0011D600, 0x00257B55);  // 00257B50 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257B55 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257B5E);  // 00257B59 call 0x0011D640
        Push(c, 0x83A990u);  // 00257B5E push 0x83A990
        c.ecx = c.esp + 0x8u;  // 00257B63 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257B6C);  // 00257B67 call 0x0011EB50
        Push(c, c.eax);  // 00257B6C push eax
        c.ecx = 0x984C90u;  // 00257B6D mov ecx, 0x984C90
        CallAt(c, 0x0011D600, 0x00257B77);  // 00257B72 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257B77 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257B80);  // 00257B7B call 0x0011D640
        Push(c, 0x83A984u);  // 00257B80 push 0x83A984
        c.ecx = c.esp + 0x8u;  // 00257B85 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257B8E);  // 00257B89 call 0x0011EB50
        Push(c, c.eax);  // 00257B8E push eax
        c.ecx = 0x984C88u;  // 00257B8F mov ecx, 0x984C88
        CallAt(c, 0x0011D600, 0x00257B99);  // 00257B94 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257B99 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257BA2);  // 00257B9D call 0x0011D640
        Push(c, 0x83A97Cu);  // 00257BA2 push 0x83A97C
        c.ecx = c.esp + 0x8u;  // 00257BA7 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257BB0);  // 00257BAB call 0x0011EB50
        Push(c, c.eax);  // 00257BB0 push eax
        c.ecx = 0x984C94u;  // 00257BB1 mov ecx, 0x984C94
        CallAt(c, 0x0011D600, 0x00257BBB);  // 00257BB6 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257BBB lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257BC4);  // 00257BBF call 0x0011D640
        Push(c, 0x83A970u);  // 00257BC4 push 0x83A970
        c.ecx = c.esp + 0x8u;  // 00257BC9 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257BD2);  // 00257BCD call 0x0011EB50
        Push(c, c.eax);  // 00257BD2 push eax
        c.ecx = 0x984C98u;  // 00257BD3 mov ecx, 0x984C98
        CallAt(c, 0x0011D600, 0x00257BDD);  // 00257BD8 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257BDD lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257BE6);  // 00257BE1 call 0x0011D640
        Push(c, 0x83A968u);  // 00257BE6 push 0x83A968
        c.ecx = c.esp + 0x8u;  // 00257BEB lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257BF4);  // 00257BEF call 0x0011EB50
        Push(c, c.eax);  // 00257BF4 push eax
        c.ecx = 0x984C9Cu;  // 00257BF5 mov ecx, 0x984C9C
        CallAt(c, 0x0011D600, 0x00257BFF);  // 00257BFA call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257BFF lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257C08);  // 00257C03 call 0x0011D640
        Push(c, 0x83A95Cu);  // 00257C08 push 0x83A95C
        c.ecx = c.esp + 0x8u;  // 00257C0D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257C16);  // 00257C11 call 0x0011EB50
        Push(c, c.eax);  // 00257C16 push eax
        c.ecx = 0x984CA0u;  // 00257C17 mov ecx, 0x984CA0
        CallAt(c, 0x0011D600, 0x00257C21);  // 00257C1C call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257C21 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257C2A);  // 00257C25 call 0x0011D640
        Push(c, 0x83A948u);  // 00257C2A push 0x83A948
        c.ecx = c.esp + 0x8u;  // 00257C2F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257C38);  // 00257C33 call 0x0011EB50
        Push(c, c.eax);  // 00257C38 push eax
        c.ecx = 0x984CA4u;  // 00257C39 mov ecx, 0x984CA4
        CallAt(c, 0x0011D600, 0x00257C43);  // 00257C3E call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257C43 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257C4C);  // 00257C47 call 0x0011D640
        Push(c, 0x83A934u);  // 00257C4C push 0x83A934
        c.ecx = c.esp + 0x8u;  // 00257C51 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257C5A);  // 00257C55 call 0x0011EB50
        Push(c, c.eax);  // 00257C5A push eax
        c.ecx = 0x984CA8u;  // 00257C5B mov ecx, 0x984CA8
        CallAt(c, 0x0011D600, 0x00257C65);  // 00257C60 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257C65 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257C6E);  // 00257C69 call 0x0011D640
        Push(c, 0x83A928u);  // 00257C6E push 0x83A928
        c.ecx = c.esp + 0x8u;  // 00257C73 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257C7C);  // 00257C77 call 0x0011EB50
        Push(c, c.eax);  // 00257C7C push eax
        c.ecx = 0x984CACu;  // 00257C7D mov ecx, 0x984CAC
        CallAt(c, 0x0011D600, 0x00257C87);  // 00257C82 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257C87 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257C90);  // 00257C8B call 0x0011D640
        Push(c, 0x832430u);  // 00257C90 push 0x832430
        c.ecx = c.esp + 0x8u;  // 00257C95 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257C9E);  // 00257C99 call 0x0011EB50
        Push(c, c.eax);  // 00257C9E push eax
        c.ecx = 0x984CB0u;  // 00257C9F mov ecx, 0x984CB0
        CallAt(c, 0x0011D600, 0x00257CA9);  // 00257CA4 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257CA9 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257CB2);  // 00257CAD call 0x0011D640
        Push(c, 0x83A91Cu);  // 00257CB2 push 0x83A91C
        c.ecx = c.esp + 0x8u;  // 00257CB7 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257CC0);  // 00257CBB call 0x0011EB50
        Push(c, c.eax);  // 00257CC0 push eax
        c.ecx = 0x984CB4u;  // 00257CC1 mov ecx, 0x984CB4
        CallAt(c, 0x0011D600, 0x00257CCB);  // 00257CC6 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257CCB lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257CD4);  // 00257CCF call 0x0011D640
        Push(c, 0x83A914u);  // 00257CD4 push 0x83A914
        c.ecx = c.esp + 0x8u;  // 00257CD9 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257CE2);  // 00257CDD call 0x0011EB50
        Push(c, c.eax);  // 00257CE2 push eax
        c.ecx = 0x984CB8u;  // 00257CE3 mov ecx, 0x984CB8
        CallAt(c, 0x0011D600, 0x00257CED);  // 00257CE8 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257CED lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257CF6);  // 00257CF1 call 0x0011D640
        Push(c, 0x83A908u);  // 00257CF6 push 0x83A908
        c.ecx = c.esp + 0x8u;  // 00257CFB lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257D04);  // 00257CFF call 0x0011EB50
        Push(c, c.eax);  // 00257D04 push eax
        c.ecx = 0x984CBCu;  // 00257D05 mov ecx, 0x984CBC
        CallAt(c, 0x0011D600, 0x00257D0F);  // 00257D0A call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257D0F lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257D18);  // 00257D13 call 0x0011D640
        Push(c, 0x83A8F4u);  // 00257D18 push 0x83A8F4
        c.ecx = c.esp + 0x8u;  // 00257D1D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257D26);  // 00257D21 call 0x0011EB50
        Push(c, c.eax);  // 00257D26 push eax
        c.ecx = 0x984CC0u;  // 00257D27 mov ecx, 0x984CC0
        CallAt(c, 0x0011D600, 0x00257D31);  // 00257D2C call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257D31 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257D3A);  // 00257D35 call 0x0011D640
        Push(c, 0x83A8E8u);  // 00257D3A push 0x83A8E8
        c.ecx = c.esp + 0x8u;  // 00257D3F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257D48);  // 00257D43 call 0x0011EB50
        Push(c, c.eax);  // 00257D48 push eax
        c.ecx = 0x984CC4u;  // 00257D49 mov ecx, 0x984CC4
        CallAt(c, 0x0011D600, 0x00257D53);  // 00257D4E call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257D53 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257D5C);  // 00257D57 call 0x0011D640
        Push(c, 0x83A8DCu);  // 00257D5C push 0x83A8DC
        c.ecx = c.esp + 0x8u;  // 00257D61 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257D6A);  // 00257D65 call 0x0011EB50
        Push(c, c.eax);  // 00257D6A push eax
        c.ecx = 0x984CC8u;  // 00257D6B mov ecx, 0x984CC8
        CallAt(c, 0x0011D600, 0x00257D75);  // 00257D70 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257D75 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257D7E);  // 00257D79 call 0x0011D640
        Push(c, 0x83A8D0u);  // 00257D7E push 0x83A8D0
        c.ecx = c.esp + 0x8u;  // 00257D83 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00257D8C);  // 00257D87 call 0x0011EB50
        Push(c, c.eax);  // 00257D8C push eax
        c.ecx = 0x984CCCu;  // 00257D8D mov ecx, 0x984CCC
        CallAt(c, 0x0011D600, 0x00257D97);  // 00257D92 call 0x0011D600
        c.ecx = c.esp + 0x4u;  // 00257D97 lea ecx, [esp+0x04]
        CallAt(c, 0x0011D640, 0x00257DA0);  // 00257D9B call 0x0011D640
        Push(c, 0x83208Cu);  // 00257DA0 push 0x83208C
        c.ecx = 0x984CD0u;  // 00257DA5 mov ecx, 0x984CD0
        CallAt(c, 0x0011DD20, 0x00257DAF);  // 00257DAA call 0x0011DD20
        Push(c, 0x832084u);  // 00257DAF push 0x832084
        c.ecx = 0x984CD4u;  // 00257DB4 mov ecx, 0x984CD4
        CallAt(c, 0x0011DD20, 0x00257DBE);  // 00257DB9 call 0x0011DD20
        Push(c, 0x831F14u);  // 00257DBE push 0x831F14
        c.ecx = 0x984CD8u;  // 00257DC3 mov ecx, 0x984CD8
        CallAt(c, 0x0011DD20, 0x00257DCD);  // 00257DC8 call 0x0011DD20
        Push(c, 0x83A8C8u);  // 00257DCD push 0x83A8C8
        c.ecx = 0x984CDCu;  // 00257DD2 mov ecx, 0x984CDC
        CallAt(c, 0x0011DD20, 0x00257DDC);  // 00257DD7 call 0x0011DD20
        c.esi = Pop(c);  // 00257DDC pop esi
    }
    c.ecx = Pop(c);  // 00257DDD pop ecx
    return Ret(c);  // 00257DDE ret
}

// G_RunFrame (00274660): (the time) the game's frame: the cvars, the vehicles before the physics, every entity's animation, skeleton and run (G_RunEntity), the vehicles' physics, the clients' ends of frame, the corpses and the notes sent to the scripts
void G_RunFrame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 00274660 push ecx
    Push(c, c.ebx);  // 00274661 push ebx
    Push(c, c.esi);  // 00274662 push esi
    Push(c, c.edi);  // 00274663 push edi
    CallAt(c, 0x002314C0, 0x00274669);  // 00274664 call 0x002314C0
    c.eax = R32(0x8DAE40u);  // 00274669 mov eax, [0x008DAE40]
    c.edi = 0u;  // 0027466E xor edi, edi
    ua = c.eax;
    c.esi = 0x8DA8E8u;  // 00274672 mov esi, 0x8DA8E8
    if (int32_t(ua) <= 0) goto loc_002746A5;  // 00274677 jle 0x002746A5
    // 00274679 lea esp, [esp] (filler)
loc_00274680:
    c.ebx = R32(c.esi);  // 00274680 mov ebx, [esi]
    if (c.ebx == 0) goto loc_00274698;  // 00274684 jz 0x00274698
    CallAt(c, 0x00296EC0, 0x0027468B);  // 00274686 call 0x00296EC0
    c.eax = R32(c.esi);  // 0027468B mov eax, [esi]
    c.eax = R32(c.eax + 0x4u);  // 0027468D mov eax, [eax+0x04]
    if (R32(c.esi + 0x10u) == c.eax) goto loc_00274698;  // 00274693 jz 0x00274698
    W32(c.esi + 0x10u, c.eax);  // 00274695 mov [esi+0x10], eax
loc_00274698:
    c.eax = R32(0x8DAE40u);  // 00274698 mov eax, [0x008DAE40]
    c.edi = c.edi + 1u;  // 0027469D inc edi
    c.esi = c.esi + 0x18u;  // 0027469E add esi, 0x18
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00274680;  // 002746A3 jl 0x00274680
loc_002746A5:
    Push(c, c.ebp);  // 002746A5 push ebp
    CallAt(c, 0x00252C10, 0x002746AB);  // 002746A6 call 0x00252C10
    CallAt(c, 0x0024C9F0, 0x002746B0);  // 002746AB call 0x0024C9F0
    c.eax = R32(0x984CF4u);  // 002746B0 mov eax, [0x00984CF4]
    c.esi = R32(c.esp + 0x18u);  // 002746B5 mov esi, [esp+0x18]
    c.ebp = 0u;  // 002746B9 xor ebp, ebp
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 002746BD mov [esp+0x10], eax
    c.edi = 0x1u;  // 002746C1 mov edi, 0x01
    if (int32_t(ua) <= 0) goto loc_002747B0;  // 002746C6 jle 0x002747B0
    // 002746CC lea esp, [esp] (filler)
loc_002746D0:
    c.ecx = R32(0x984CECu);  // 002746D0 mov ecx, [0x00984CEC]
    c.ecx = R32(c.ecx + c.ebp * 4);  // 002746D6 mov ecx, [ecx+ebp*4]
    c.eax = c.ecx;  // 002746D9 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002746DB and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0027479E;  // 002746E5 jnl 0x0027479E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002746EB mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002746F2 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0027479E;  // 002746F7 jnz 0x0027479E
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002746FD mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_0027479E;  // 00274706 jz 0x0027479E
    c.ecx = c.ebx;  // 0027470C mov ecx, ebx
    CallAt(c, 0x002B8450, 0x00274713);  // 0027470E call 0x002B8450
    c.eax = R32(c.ebx + 0x23Cu);  // 00274713 mov eax, [ebx+0x23C]
    if (c.eax != 0) goto loc_0027479E;  // 0027471B jnz 0x0027479E
    if ((R32(c.ebx + 0x2A4u) & 0x10000u) != 0) goto loc_0027479E;  // 0027472B jnz 0x0027479E
    c.edi = R32(c.ebx + 0x22Cu);  // 0027472D mov edi, [ebx+0x22C]
    if (c.edi != 0) {  // 00274735 jz 0x00274748
        c.xmm[0].f[0] = float(int32_t(c.esi));  // 00274737 cvtsi2ss xmm0, esi
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 0027473B mulss xmm0, [0x0083EB4C]
        CallAt(c, 0x002CF530, 0x00274748);  // 00274743 call 0x002CF530
    }
    c.eax = R32(c.ebx + 0x22Cu);  // 00274748 mov eax, [ebx+0x22C]
    if (c.eax != 0) {  // 00274750 jz 0x00274777
        c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x18u)));  // 00274752 cvtsi2ss xmm0, [esp+0x18]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 00274758 mulss xmm0, [0x0083EB4C]
        Push(c, 0x1u);  // 00274760 push 0x01
        Push(c, c.ecx);  // 00274762 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00274763 movss [esp], xmm0
        Push(c, c.eax);  // 00274768 push eax
        c.esi = 0u;  // 00274769 xor esi, esi
        CallAt(c, 0x002D7F20, 0x00274770);  // 0027476B call 0x002D7F20
        c.esi = R32(c.esp + 0x24u);  // 00274770 mov esi, [esp+0x24]
        c.esp = c.esp + 0xCu;  // 00274774 add esp, 0x0C
    }
    c.eax = R32(c.ebx + 0x22Cu);  // 00274777 mov eax, [ebx+0x22C]
    if (c.eax != 0) {  // 0027477F jz 0x0027478A
        Push(c, c.eax);  // 00274781 push eax
        CallAt(c, 0x002DF880, 0x00274787);  // 00274782 call 0x002DF880
        c.esp = c.esp + 0x4u;  // 00274787 add esp, 0x04
    }
    c.eax = uint32_t(R8(c.ebx));  // 0027478A movzx eax, byte ptr [ebx]
    ua = c.eax; ub = 0xAu;
    c.eax = c.eax - 0xAu;  // 0027478D sub eax, 0x0A
    if (ua != ub) {  // 00274790 jz 0x00274795
        c.eax = c.eax - 1u;  // 00274792 dec eax
        goto loc_0027479E;  // 00274793 jmp 0x0027479E
    }
    SetLow8(c.edx, 0u);  // 00274795 xor dl, dl
    c.edi = c.ebx;  // 00274797 mov edi, ebx
    CallAt(c, 0x00288DF0, 0x0027479E);  // 00274799 call 0x00288DF0
loc_0027479E:
    c.eax = R32(c.esp + 0x10u);  // 0027479E mov eax, [esp+0x10]
    c.ebp = c.ebp + 1u;  // 002747A2 inc ebp
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002746D0;  // 002747A5 jl 0x002746D0
    c.edi = 0x1u;  // 002747AB mov edi, 0x01
loc_002747B0:
    LoadSS(c, 1, R32(0x985FE8u));  // 002747B0 movss xmm1, dword ptr [0x00985FE8]
    LoadSS(c, 0, R32(0x950638u));  // 002747B8 movss xmm0, dword ptr [0x00950638]
    LoadSS(c, 2, R32(0x950880u));  // 002747C0 movss xmm2, dword ptr [0x00950880]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002747CB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002747CF jp 0x002747E6
        LoadSS(c, 1, R32(0x985FECu));  // 002747D1 movss xmm1, dword ptr [0x00985FEC]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 002747DC lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00274908;  // 002747E0 jnp 0x00274908
    }
    c.edx = R32(0x95F534u);  // 002747E6 mov edx, [0x0095F534]
    W32(0x985FE8u, c.xmm[0].u[0]);  // 002747EC movss [0x00985FE8], xmm0
    W32(0x984D08u, c.xmm[2].u[0]);  // 002747F4 movss [0x00984D08], xmm2
    W32(0x985FECu, c.xmm[2].u[0]);  // 002747FC movss [0x00985FEC], xmm2
    c.xmm[1] = c.xmm[0];  // 00274804 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 00274807 mulss xmm0, [0x0083EB24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB28u));  // 0027480F mulss xmm1, [0x0083EB28]
    W32(0x984D04u, c.xmm[0].u[0]);  // 00274817 movss [0x00984D04], xmm0
    W32(0x984D00u, c.xmm[0].u[0]);  // 0027481F movss [0x00984D00], xmm0
    W32(0x97A8A4u, c.xmm[1].u[0]);  // 00274827 movss [0x0097A8A4], xmm1
    W32(0x97A8A0u, c.xmm[1].u[0]);  // 0027482F movss [0x0097A8A0], xmm1
    c.edi = R32(c.edx + 0x4u);  // 00274837 mov edi, [edx+0x04]
    W32(c.edi + 0xE0u, c.xmm[1].u[0]);  // 0027483A movss [edi+0xE0], xmm1
    LoadSS(c, 0, R32(0x97A8A4u));  // 00274842 movss xmm0, dword ptr [0x0097A8A4]
    W32(c.edi + 0xE4u, c.xmm[0].u[0]);  // 0027484A movss [edi+0xE4], xmm0
    LoadSS(c, 0, R32(0x97A8A8u));  // 00274852 movss xmm0, dword ptr [0x0097A8A8]
    W32(c.edi + 0xE8u, c.xmm[0].u[0]);  // 0027485A movss [edi+0xE8], xmm0
    LoadSS(c, 0, R32(0x984D00u));  // 00274862 movss xmm0, dword ptr [0x00984D00]
    W32(c.edi + 0xF0u, c.xmm[0].u[0]);  // 0027486A movss [edi+0xF0], xmm0
    LoadSS(c, 0, R32(0x984D04u));  // 00274872 movss xmm0, dword ptr [0x00984D04]
    W32(c.edi + 0xF4u, c.xmm[0].u[0]);  // 0027487A movss [edi+0xF4], xmm0
    LoadSS(c, 0, R32(0x984D08u));  // 00274882 movss xmm0, dword ptr [0x00984D08]
    W32(c.edi + 0xF8u, c.xmm[0].u[0]);  // 0027488A movss [edi+0xF8], xmm0
    c.eax = R32(c.edi + 0x23Cu);  // 00274892 mov eax, [edi+0x23C]
    c.ecx = R32(c.edi + 0xE0u);  // 00274898 mov ecx, [edi+0xE0]
    W32(c.eax + 0x408u, c.ecx);  // 0027489E mov [eax+0x408], ecx
    c.edx = R32(c.edi + 0x23Cu);  // 002748A4 mov edx, [edi+0x23C]
    c.eax = R32(c.edi + 0xE4u);  // 002748AA mov eax, [edi+0xE4]
    W32(c.edx + 0x40Cu, c.eax);  // 002748B0 mov [edx+0x40C], eax
    c.ecx = R32(c.edi + 0x23Cu);  // 002748B6 mov ecx, [edi+0x23C]
    c.edx = R32(c.edi + 0xE8u);  // 002748BC mov edx, [edi+0xE8]
    W32(c.ecx + 0x410u, c.edx);  // 002748C2 mov [ecx+0x410], edx
    c.eax = R32(c.edi + 0x23Cu);  // 002748C8 mov eax, [edi+0x23C]
    c.ecx = R32(c.edi + 0xF0u);  // 002748CE mov ecx, [edi+0xF0]
    W32(c.eax + 0x414u, c.ecx);  // 002748D4 mov [eax+0x414], ecx
    c.edx = R32(c.edi + 0x23Cu);  // 002748DA mov edx, [edi+0x23C]
    c.eax = R32(c.edi + 0xF4u);  // 002748E0 mov eax, [edi+0xF4]
    W32(c.edx + 0x418u, c.eax);  // 002748E6 mov [edx+0x418], eax
    c.ecx = R32(c.edi + 0x23Cu);  // 002748EC mov ecx, [edi+0x23C]
    c.edx = R32(c.edi + 0xF8u);  // 002748F2 mov edx, [edi+0xF8]
    W32(c.ecx + 0x41Cu, c.edx);  // 002748F8 mov [ecx+0x41C], edx
    CallAt(c, 0x002D7FE0, 0x00274903);  // 002748FE call 0x002D7FE0
    c.edi = 0x1u;  // 00274903 mov edi, 0x01
loc_00274908:
    LoadSS(c, 1, R32(0x985FF0u));  // 00274908 movss xmm1, dword ptr [0x00985FF0]
    LoadSS(c, 0, R32(0x9341C0u));  // 00274910 movss xmm0, dword ptr [0x009341C0]
    LoadSS(c, 2, R32(0x929B68u));  // 00274918 movss xmm2, dword ptr [0x00929B68]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 1, R32(0x9354B0u));  // 00274923 movss xmm1, dword ptr [0x009354B0]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0027492B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00274953;  // 0027492F jp 0x00274953
    LoadSS(c, 3, R32(0x985FF4u));  // 00274931 movss xmm3, dword ptr [0x00985FF4]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[1].f[0]));  // 0027493C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00274953;  // 00274940 jp 0x00274953
    LoadSS(c, 3, R32(0x985FF8u));  // 00274942 movss xmm3, dword ptr [0x00985FF8]
    SetHigh8(c.eax, LahfOf(c.xmm[3].f[0], c.xmm[2].f[0]));  // 0027494D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002749A9;  // 00274951 jnp 0x002749A9
loc_00274953:
    c.eax = R32(0x95F534u);  // 00274953 mov eax, [0x0095F534]
    c.edx = R32(0x929B6Cu);  // 00274958 mov edx, [0x00929B6C]
    W32(0x985FF0u, c.xmm[0].u[0]);  // 0027495E movss [0x00985FF0], xmm0
    W32(0x985FF4u, c.xmm[1].u[0]);  // 00274966 movss [0x00985FF4], xmm1
    W32(0x985FF8u, c.xmm[2].u[0]);  // 0027496E movss [0x00985FF8], xmm2
    c.eax = R32(c.eax + 0x4u);  // 00274976 mov eax, [eax+0x04]
    c.ecx = R32(c.eax + 0x23Cu);  // 00274979 mov ecx, [eax+0x23C]
    W32(c.ecx + 0x420u, c.edx);  // 0027497F mov [ecx+0x420], edx
    c.ecx = R32(c.eax + 0x23Cu);  // 00274985 mov ecx, [eax+0x23C]
    c.edx = R32(0x9354B4u);  // 0027498B mov edx, [0x009354B4]
    W32(c.ecx + 0x424u, c.edx);  // 00274991 mov [ecx+0x424], edx
    c.eax = R32(c.eax + 0x23Cu);  // 00274997 mov eax, [eax+0x23C]
    c.ecx = R32(0x9341C4u);  // 0027499D mov ecx, [0x009341C4]
    W32(c.eax + 0x428u, c.ecx);  // 002749A3 mov [eax+0x428], ecx
loc_002749A9:
    CallAt(c, 0x00205A70, 0x002749AE);  // 002749A9 call 0x00205A70
    c.ecx = 0x985388u;  // 002749AE mov ecx, 0x985388
loc_002749B3:
    c.eax = R32(c.ecx - 0x4u);  // 002749B3 mov eax, [ecx-0x04]
    if (c.eax == 0) goto loc_00274A07;  // 002749B8 jz 0x00274A07
    c.edx = R32(c.eax + 0x1360u);  // 002749BA mov edx, [eax+0x1360]
    if (int32_t(c.edx) < 0) goto loc_00274A07;  // 002749C2 jl 0x00274A07
    W32(c.eax + 0x2E0u, c.esi);  // 002749C4 mov [eax+0x2E0], esi
    c.eax = R32(c.eax);  // 002749CA mov eax, [eax]
    c.edx = R32(c.eax + 0x140u);  // 002749CC mov edx, [eax+0x140]
    W32(c.eax + 0x20u, c.edx);  // 002749D2 mov [eax+0x20], edx
    c.edx = R32(c.eax + 0x144u);  // 002749D5 mov edx, [eax+0x144]
    W32(c.eax + 0x24u, c.edx);  // 002749DB mov [eax+0x24], edx
    c.edx = R32(c.eax + 0x148u);  // 002749DE mov edx, [eax+0x148]
    W32(c.eax + 0x28u, c.edx);  // 002749E4 mov [eax+0x28], edx
    if (R32(c.eax + 0x38u) != c.edi) goto loc_00274A07;  // 002749EA jnz 0x00274A07
    c.edx = R32(c.eax + 0x150u);  // 002749EC mov edx, [eax+0x150]
    W32(c.eax + 0x44u, c.edx);  // 002749F2 mov [eax+0x44], edx
    c.edx = R32(c.eax + 0x154u);  // 002749F5 mov edx, [eax+0x154]
    W32(c.eax + 0x48u, c.edx);  // 002749FB mov [eax+0x48], edx
    c.edx = R32(c.eax + 0x158u);  // 002749FE mov edx, [eax+0x158]
    W32(c.eax + 0x4Cu, c.edx);  // 00274A04 mov [eax+0x4C], edx
loc_00274A07:
    c.eax = R32(c.ecx);  // 00274A07 mov eax, [ecx]
    if (c.eax == 0) goto loc_00274A5A;  // 00274A0B jz 0x00274A5A
    c.edx = R32(c.eax + 0x1360u);  // 00274A0D mov edx, [eax+0x1360]
    if (int32_t(c.edx) < 0) goto loc_00274A5A;  // 00274A15 jl 0x00274A5A
    W32(c.eax + 0x2E0u, c.esi);  // 00274A17 mov [eax+0x2E0], esi
    c.eax = R32(c.eax);  // 00274A1D mov eax, [eax]
    c.edx = R32(c.eax + 0x140u);  // 00274A1F mov edx, [eax+0x140]
    W32(c.eax + 0x20u, c.edx);  // 00274A25 mov [eax+0x20], edx
    c.edx = R32(c.eax + 0x144u);  // 00274A28 mov edx, [eax+0x144]
    W32(c.eax + 0x24u, c.edx);  // 00274A2E mov [eax+0x24], edx
    c.edx = R32(c.eax + 0x148u);  // 00274A31 mov edx, [eax+0x148]
    W32(c.eax + 0x28u, c.edx);  // 00274A37 mov [eax+0x28], edx
    if (R32(c.eax + 0x38u) != c.edi) goto loc_00274A5A;  // 00274A3D jnz 0x00274A5A
    c.edx = R32(c.eax + 0x150u);  // 00274A3F mov edx, [eax+0x150]
    W32(c.eax + 0x44u, c.edx);  // 00274A45 mov [eax+0x44], edx
    c.edx = R32(c.eax + 0x154u);  // 00274A48 mov edx, [eax+0x154]
    W32(c.eax + 0x48u, c.edx);  // 00274A4E mov [eax+0x48], edx
    c.edx = R32(c.eax + 0x158u);  // 00274A51 mov edx, [eax+0x158]
    W32(c.eax + 0x4Cu, c.edx);  // 00274A57 mov [eax+0x4C], edx
loc_00274A5A:
    c.eax = R32(c.ecx + 0x4u);  // 00274A5A mov eax, [ecx+0x04]
    if (c.eax == 0) goto loc_00274AAE;  // 00274A5F jz 0x00274AAE
    c.edx = R32(c.eax + 0x1360u);  // 00274A61 mov edx, [eax+0x1360]
    if (int32_t(c.edx) < 0) goto loc_00274AAE;  // 00274A69 jl 0x00274AAE
    W32(c.eax + 0x2E0u, c.esi);  // 00274A6B mov [eax+0x2E0], esi
    c.eax = R32(c.eax);  // 00274A71 mov eax, [eax]
    c.edx = R32(c.eax + 0x140u);  // 00274A73 mov edx, [eax+0x140]
    W32(c.eax + 0x20u, c.edx);  // 00274A79 mov [eax+0x20], edx
    c.edx = R32(c.eax + 0x144u);  // 00274A7C mov edx, [eax+0x144]
    W32(c.eax + 0x24u, c.edx);  // 00274A82 mov [eax+0x24], edx
    c.edx = R32(c.eax + 0x148u);  // 00274A85 mov edx, [eax+0x148]
    W32(c.eax + 0x28u, c.edx);  // 00274A8B mov [eax+0x28], edx
    if (R32(c.eax + 0x38u) != c.edi) goto loc_00274AAE;  // 00274A91 jnz 0x00274AAE
    c.edx = R32(c.eax + 0x150u);  // 00274A93 mov edx, [eax+0x150]
    W32(c.eax + 0x44u, c.edx);  // 00274A99 mov [eax+0x44], edx
    c.edx = R32(c.eax + 0x154u);  // 00274A9C mov edx, [eax+0x154]
    W32(c.eax + 0x48u, c.edx);  // 00274AA2 mov [eax+0x48], edx
    c.edx = R32(c.eax + 0x158u);  // 00274AA5 mov edx, [eax+0x158]
    W32(c.eax + 0x4Cu, c.edx);  // 00274AAB mov [eax+0x4C], edx
loc_00274AAE:
    c.eax = R32(c.ecx + 0x8u);  // 00274AAE mov eax, [ecx+0x08]
    if (c.eax == 0) goto loc_00274B02;  // 00274AB3 jz 0x00274B02
    c.edx = R32(c.eax + 0x1360u);  // 00274AB5 mov edx, [eax+0x1360]
    if (int32_t(c.edx) < 0) goto loc_00274B02;  // 00274ABD jl 0x00274B02
    W32(c.eax + 0x2E0u, c.esi);  // 00274ABF mov [eax+0x2E0], esi
    c.eax = R32(c.eax);  // 00274AC5 mov eax, [eax]
    c.edx = R32(c.eax + 0x140u);  // 00274AC7 mov edx, [eax+0x140]
    W32(c.eax + 0x20u, c.edx);  // 00274ACD mov [eax+0x20], edx
    c.edx = R32(c.eax + 0x144u);  // 00274AD0 mov edx, [eax+0x144]
    W32(c.eax + 0x24u, c.edx);  // 00274AD6 mov [eax+0x24], edx
    c.edx = R32(c.eax + 0x148u);  // 00274AD9 mov edx, [eax+0x148]
    W32(c.eax + 0x28u, c.edx);  // 00274ADF mov [eax+0x28], edx
    if (R32(c.eax + 0x38u) != c.edi) goto loc_00274B02;  // 00274AE5 jnz 0x00274B02
    c.edx = R32(c.eax + 0x150u);  // 00274AE7 mov edx, [eax+0x150]
    W32(c.eax + 0x44u, c.edx);  // 00274AED mov [eax+0x44], edx
    c.edx = R32(c.eax + 0x154u);  // 00274AF0 mov edx, [eax+0x154]
    W32(c.eax + 0x48u, c.edx);  // 00274AF6 mov [eax+0x48], edx
    c.edx = R32(c.eax + 0x158u);  // 00274AF9 mov edx, [eax+0x158]
    W32(c.eax + 0x4Cu, c.edx);  // 00274AFF mov [eax+0x4C], edx
loc_00274B02:
    c.eax = R32(c.ecx + 0xCu);  // 00274B02 mov eax, [ecx+0x0C]
    if (c.eax == 0) goto loc_00274B56;  // 00274B07 jz 0x00274B56
    c.edx = R32(c.eax + 0x1360u);  // 00274B09 mov edx, [eax+0x1360]
    if (int32_t(c.edx) < 0) goto loc_00274B56;  // 00274B11 jl 0x00274B56
    W32(c.eax + 0x2E0u, c.esi);  // 00274B13 mov [eax+0x2E0], esi
    c.eax = R32(c.eax);  // 00274B19 mov eax, [eax]
    c.edx = R32(c.eax + 0x140u);  // 00274B1B mov edx, [eax+0x140]
    W32(c.eax + 0x20u, c.edx);  // 00274B21 mov [eax+0x20], edx
    c.edx = R32(c.eax + 0x144u);  // 00274B24 mov edx, [eax+0x144]
    W32(c.eax + 0x24u, c.edx);  // 00274B2A mov [eax+0x24], edx
    c.edx = R32(c.eax + 0x148u);  // 00274B2D mov edx, [eax+0x148]
    W32(c.eax + 0x28u, c.edx);  // 00274B33 mov [eax+0x28], edx
    if (R32(c.eax + 0x38u) != c.edi) goto loc_00274B56;  // 00274B39 jnz 0x00274B56
    c.edx = R32(c.eax + 0x150u);  // 00274B3B mov edx, [eax+0x150]
    W32(c.eax + 0x44u, c.edx);  // 00274B41 mov [eax+0x44], edx
    c.edx = R32(c.eax + 0x154u);  // 00274B44 mov edx, [eax+0x154]
    W32(c.eax + 0x48u, c.edx);  // 00274B4A mov [eax+0x48], edx
    c.edx = R32(c.eax + 0x158u);  // 00274B4D mov edx, [eax+0x158]
    W32(c.eax + 0x4Cu, c.edx);  // 00274B53 mov [eax+0x4C], edx
loc_00274B56:
    c.eax = R32(c.ecx + 0x10u);  // 00274B56 mov eax, [ecx+0x10]
    if (c.eax == 0) goto loc_00274BAA;  // 00274B5B jz 0x00274BAA
    c.edx = R32(c.eax + 0x1360u);  // 00274B5D mov edx, [eax+0x1360]
    if (int32_t(c.edx) < 0) goto loc_00274BAA;  // 00274B65 jl 0x00274BAA
    W32(c.eax + 0x2E0u, c.esi);  // 00274B67 mov [eax+0x2E0], esi
    c.eax = R32(c.eax);  // 00274B6D mov eax, [eax]
    c.edx = R32(c.eax + 0x140u);  // 00274B6F mov edx, [eax+0x140]
    W32(c.eax + 0x20u, c.edx);  // 00274B75 mov [eax+0x20], edx
    c.edx = R32(c.eax + 0x144u);  // 00274B78 mov edx, [eax+0x144]
    W32(c.eax + 0x24u, c.edx);  // 00274B7E mov [eax+0x24], edx
    c.edx = R32(c.eax + 0x148u);  // 00274B81 mov edx, [eax+0x148]
    W32(c.eax + 0x28u, c.edx);  // 00274B87 mov [eax+0x28], edx
    if (R32(c.eax + 0x38u) != c.edi) goto loc_00274BAA;  // 00274B8D jnz 0x00274BAA
    c.edx = R32(c.eax + 0x150u);  // 00274B8F mov edx, [eax+0x150]
    W32(c.eax + 0x44u, c.edx);  // 00274B95 mov [eax+0x44], edx
    c.edx = R32(c.eax + 0x154u);  // 00274B98 mov edx, [eax+0x154]
    W32(c.eax + 0x48u, c.edx);  // 00274B9E mov [eax+0x48], edx
    c.edx = R32(c.eax + 0x158u);  // 00274BA1 mov edx, [eax+0x158]
    W32(c.eax + 0x4Cu, c.edx);  // 00274BA7 mov [eax+0x4C], edx
loc_00274BAA:
    c.eax = R32(c.ecx + 0x14u);  // 00274BAA mov eax, [ecx+0x14]
    if (c.eax == 0) goto loc_00274BFE;  // 00274BAF jz 0x00274BFE
    c.edx = R32(c.eax + 0x1360u);  // 00274BB1 mov edx, [eax+0x1360]
    if (int32_t(c.edx) < 0) goto loc_00274BFE;  // 00274BB9 jl 0x00274BFE
    W32(c.eax + 0x2E0u, c.esi);  // 00274BBB mov [eax+0x2E0], esi
    c.eax = R32(c.eax);  // 00274BC1 mov eax, [eax]
    c.edx = R32(c.eax + 0x140u);  // 00274BC3 mov edx, [eax+0x140]
    W32(c.eax + 0x20u, c.edx);  // 00274BC9 mov [eax+0x20], edx
    c.edx = R32(c.eax + 0x144u);  // 00274BCC mov edx, [eax+0x144]
    W32(c.eax + 0x24u, c.edx);  // 00274BD2 mov [eax+0x24], edx
    c.edx = R32(c.eax + 0x148u);  // 00274BD5 mov edx, [eax+0x148]
    W32(c.eax + 0x28u, c.edx);  // 00274BDB mov [eax+0x28], edx
    if (R32(c.eax + 0x38u) != c.edi) goto loc_00274BFE;  // 00274BE1 jnz 0x00274BFE
    c.edx = R32(c.eax + 0x150u);  // 00274BE3 mov edx, [eax+0x150]
    W32(c.eax + 0x44u, c.edx);  // 00274BE9 mov [eax+0x44], edx
    c.edx = R32(c.eax + 0x154u);  // 00274BEC mov edx, [eax+0x154]
    W32(c.eax + 0x48u, c.edx);  // 00274BF2 mov [eax+0x48], edx
    c.edx = R32(c.eax + 0x158u);  // 00274BF5 mov edx, [eax+0x158]
    W32(c.eax + 0x4Cu, c.edx);  // 00274BFB mov [eax+0x4C], edx
loc_00274BFE:
    c.eax = R32(c.ecx + 0x18u);  // 00274BFE mov eax, [ecx+0x18]
    if (c.eax == 0) goto loc_00274C52;  // 00274C03 jz 0x00274C52
    c.edx = R32(c.eax + 0x1360u);  // 00274C05 mov edx, [eax+0x1360]
    if (int32_t(c.edx) < 0) goto loc_00274C52;  // 00274C0D jl 0x00274C52
    W32(c.eax + 0x2E0u, c.esi);  // 00274C0F mov [eax+0x2E0], esi
    c.eax = R32(c.eax);  // 00274C15 mov eax, [eax]
    c.edx = R32(c.eax + 0x140u);  // 00274C17 mov edx, [eax+0x140]
    W32(c.eax + 0x20u, c.edx);  // 00274C1D mov [eax+0x20], edx
    c.edx = R32(c.eax + 0x144u);  // 00274C20 mov edx, [eax+0x144]
    W32(c.eax + 0x24u, c.edx);  // 00274C26 mov [eax+0x24], edx
    c.edx = R32(c.eax + 0x148u);  // 00274C29 mov edx, [eax+0x148]
    W32(c.eax + 0x28u, c.edx);  // 00274C2F mov [eax+0x28], edx
    if (R32(c.eax + 0x38u) != c.edi) goto loc_00274C52;  // 00274C35 jnz 0x00274C52
    c.edx = R32(c.eax + 0x150u);  // 00274C37 mov edx, [eax+0x150]
    W32(c.eax + 0x44u, c.edx);  // 00274C3D mov [eax+0x44], edx
    c.edx = R32(c.eax + 0x154u);  // 00274C40 mov edx, [eax+0x154]
    W32(c.eax + 0x48u, c.edx);  // 00274C46 mov [eax+0x48], edx
    c.edx = R32(c.eax + 0x158u);  // 00274C49 mov edx, [eax+0x158]
    W32(c.eax + 0x4Cu, c.edx);  // 00274C4F mov [eax+0x4C], edx
loc_00274C52:
    c.ecx = c.ecx + 0x20u;  // 00274C52 add ecx, 0x20
    if (int32_t(c.ecx) < int32_t(0x985408u)) goto loc_002749B3;  // 00274C5B jl 0x002749B3
    c.ebp = R32(0x97D36Cu);  // 00274C61 mov ebp, [0x0097D36C]
    c.ebx = 0x97D370u;  // 00274C67 mov ebx, 0x97D370
    c.ebp = c.ebp * 4 + 0x97D370u;  // 00274C6C lea ebp, [ebp*4+0x97D370]
    if (c.ebp == c.ebx) goto loc_00274CF8;  // 00274C75 jz 0x00274CF8
    goto loc_00274C80;  // 00274C7B jmp 0x00274C80
loc_00274C80:
    c.esi = R32(c.ebx);  // 00274C80 mov esi, [ebx]
    if (c.esi == 0) goto loc_00274CF1;  // 00274C84 jz 0x00274CF1
    c.eax = R32(c.esi + 0x224u);  // 00274C86 mov eax, [esi+0x224]
    if (c.eax == 0) goto loc_00274CF1;  // 00274C8E jz 0x00274CF1
    c.eax = R32(c.esi + 0x3CCu);  // 00274C90 mov eax, [esi+0x3CC]
    ua = c.eax;
    W32(0x95F52Cu, c.esi);  // 00274C98 mov [0x0095F52C], esi
    if (ua != 0) {  // 00274C9E jz 0x00274CD2
        c.eax = R32(c.eax);  // 00274CA0 mov eax, [eax]
        c.eax = R32(c.eax + 0x3CCu);  // 00274CA2 mov eax, [eax+0x3CC]
        if (c.eax != 0) {  // 00274CAA jz 0x00274CB7
            c.edi = R32(c.esp + 0x18u);  // 00274CAC mov edi, [esp+0x18]
            c.eax = R32(c.eax);  // 00274CB0 mov eax, [eax]
            CallAt(c, 0x002744E0, 0x00274CB7);  // 00274CB2 call 0x002744E0
        }
        c.eax = R32(c.esi + 0x224u);  // 00274CB7 mov eax, [esi+0x224]
        if (c.eax == 0) goto loc_00274CF1;  // 00274CBF jz 0x00274CF1
        c.ecx = R32(c.esi + 0x3CCu);  // 00274CC1 mov ecx, [esi+0x3CC]
        c.edi = R32(c.esp + 0x18u);  // 00274CC7 mov edi, [esp+0x18]
        c.eax = R32(c.ecx);  // 00274CCB mov eax, [ecx]
        CallAt(c, 0x002744E0, 0x00274CD2);  // 00274CCD call 0x002744E0
    }
    c.eax = R32(c.esi + 0x224u);  // 00274CD2 mov eax, [esi+0x224]
    ua = c.eax;
    W32(0x95F52Cu, 0x0u);  // 00274CDA mov dword ptr [0x0095F52C], 0x00
    if (ua == 0) goto loc_00274CF1;  // 00274CE4 jz 0x00274CF1
    c.edi = R32(c.esp + 0x18u);  // 00274CE6 mov edi, [esp+0x18]
    c.eax = c.esi;  // 00274CEA mov eax, esi
    CallAt(c, 0x002744E0, 0x00274CF1);  // 00274CEC call 0x002744E0
loc_00274CF1:
    c.ebx = c.ebx + 0x4u;  // 00274CF1 add ebx, 0x04
    if (c.ebx != c.ebp) goto loc_00274C80;  // 00274CF6 jnz 0x00274C80
loc_00274CF8:
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00274CF8 fild [esp+0x18]
    { uint32_t ea = (uint32_t)(0x83EB4Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00274CFC fmul [0x0083EB4C]
    FstpF(c, c.esp + 0x10u);  // 00274D02 fstp [esp+0x10]
    c.edx = R32(c.esp + 0x10u);  // 00274D06 mov edx, [esp+0x10]
    Push(c, c.edx);  // 00274D0A push edx
    CallAt(c, 0x00233BD0, 0x00274D10);  // 00274D0B call 0x00233BD0
    c.eax = R32(0x985FE4u);  // 00274D10 mov eax, [0x00985FE4]
    c.esp = c.esp + 0x4u;  // 00274D15 add esp, 0x04
    ua = c.eax;
    c.ebx = 0x1u;  // 00274D1A mov ebx, 0x01
    if (ua != 0) {  // 00274D1F jz 0x00274D2F
        Push(c, 0x83B2A0u);  // 00274D21 push 0x83B2A0
        Push(c, c.ebx);  // 00274D26 push ebx
        CallAt(c, 0x002938F0, 0x00274D2C);  // 00274D27 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 00274D2C add esp, 0x08
    }
    c.eax = R32(0x985404u);  // 00274D2F mov eax, [0x00985404]
    c.esi = 0u;  // 00274D34 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_00274D66;  // 00274D38 jle 0x00274D66
    c.edi = R32(c.esp + 0x18u);  // 00274D3A mov edi, [esp+0x18]
    // 00274D3E mov edi, edi (filler)
loc_00274D40:
    c.eax = R32(0x95F534u);  // 00274D40 mov eax, [0x0095F534]
    c.eax = R32(c.eax + c.esi * 4 + 0x4u);  // 00274D45 mov eax, [eax+esi*4+0x04]
    c.ecx = R32(c.eax + 0x244u);  // 00274D49 mov ecx, [eax+0x244]
    if (c.ecx != 0) {  // 00274D51 jz 0x00274D5C
        Push(c, c.edi);  // 00274D53 push edi
        CallAt(c, 0x002723C0, 0x00274D59);  // 00274D54 call 0x002723C0
        c.esp = c.esp + 0x4u;  // 00274D59 add esp, 0x04
    }
    c.eax = R32(0x985404u);  // 00274D5C mov eax, [0x00985404]
    c.esi = c.esi + 1u;  // 00274D61 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00274D40;  // 00274D64 jl 0x00274D40
loc_00274D66:
    CallAt(c, 0x0024FE60, 0x00274D6B);  // 00274D66 call 0x0024FE60
    c.ecx = 0x985388u;  // 00274D6B mov ecx, 0x985388
    c.edx = 0x3E8u;  // 00274D70 mov edx, 0x3E8
    c.edi = 0xFFFEFFFFu;  // 00274D75 mov edi, 0xFFFEFFFF
    c.esi = 0x10000u;  // 00274D7A mov esi, 0x10000
loc_00274D80:
    c.eax = R32(c.ecx - 0x4u);  // 00274D80 mov eax, [ecx-0x04]
    if (c.eax == 0) goto loc_00274DC5;  // 00274D85 jz 0x00274DC5
    c.ebp = R32(c.eax + 0x1360u);  // 00274D87 mov ebp, [eax+0x1360]
    if (int32_t(c.ebp) < 0) goto loc_00274DC5;  // 00274D8F jl 0x00274DC5
    c.eax = R32(c.eax);  // 00274D91 mov eax, [eax]
    ua = R32(c.eax + 0x350u); ub = c.edx;
    c.ebp = R32(c.eax + 0x10u);  // 00274D99 mov ebp, [eax+0x10]
    W32(c.eax + 0x14u, c.ebx);  // 00274D9C mov [eax+0x14], ebx
    if (int32_t(ua) > int32_t(ub)) {  // 00274D9F jle 0x00274DA5
        c.ebp = c.ebp | c.esi;  // 00274DA1 or ebp, esi
        goto loc_00274DA7;  // 00274DA3 jmp 0x00274DA7
    }
    c.ebp = c.ebp & c.edi;  // 00274DA5 and ebp, edi
loc_00274DA7:
    W32(c.eax + 0x10u, c.ebp);  // 00274DA7 mov [eax+0x10], ebp
    c.ebp = R32(c.eax + 0x140u);  // 00274DAA mov ebp, [eax+0x140]
    W32(c.eax + 0x2Cu, c.ebp);  // 00274DB0 mov [eax+0x2C], ebp
    c.ebp = R32(c.eax + 0x144u);  // 00274DB3 mov ebp, [eax+0x144]
    W32(c.eax + 0x30u, c.ebp);  // 00274DB9 mov [eax+0x30], ebp
    c.ebp = R32(c.eax + 0x148u);  // 00274DBC mov ebp, [eax+0x148]
    W32(c.eax + 0x34u, c.ebp);  // 00274DC2 mov [eax+0x34], ebp
loc_00274DC5:
    c.eax = R32(c.ecx);  // 00274DC5 mov eax, [ecx]
    if (c.eax == 0) goto loc_00274E09;  // 00274DC9 jz 0x00274E09
    c.ebp = R32(c.eax + 0x1360u);  // 00274DCB mov ebp, [eax+0x1360]
    if (int32_t(c.ebp) < 0) goto loc_00274E09;  // 00274DD3 jl 0x00274E09
    c.eax = R32(c.eax);  // 00274DD5 mov eax, [eax]
    ua = R32(c.eax + 0x350u); ub = c.edx;
    c.ebp = R32(c.eax + 0x10u);  // 00274DDD mov ebp, [eax+0x10]
    W32(c.eax + 0x14u, c.ebx);  // 00274DE0 mov [eax+0x14], ebx
    if (int32_t(ua) > int32_t(ub)) {  // 00274DE3 jle 0x00274DE9
        c.ebp = c.ebp | c.esi;  // 00274DE5 or ebp, esi
        goto loc_00274DEB;  // 00274DE7 jmp 0x00274DEB
    }
    c.ebp = c.ebp & c.edi;  // 00274DE9 and ebp, edi
loc_00274DEB:
    W32(c.eax + 0x10u, c.ebp);  // 00274DEB mov [eax+0x10], ebp
    c.ebp = R32(c.eax + 0x140u);  // 00274DEE mov ebp, [eax+0x140]
    W32(c.eax + 0x2Cu, c.ebp);  // 00274DF4 mov [eax+0x2C], ebp
    c.ebp = R32(c.eax + 0x144u);  // 00274DF7 mov ebp, [eax+0x144]
    W32(c.eax + 0x30u, c.ebp);  // 00274DFD mov [eax+0x30], ebp
    c.ebp = R32(c.eax + 0x148u);  // 00274E00 mov ebp, [eax+0x148]
    W32(c.eax + 0x34u, c.ebp);  // 00274E06 mov [eax+0x34], ebp
loc_00274E09:
    c.eax = R32(c.ecx + 0x4u);  // 00274E09 mov eax, [ecx+0x04]
    if (c.eax == 0) goto loc_00274E4E;  // 00274E0E jz 0x00274E4E
    c.ebp = R32(c.eax + 0x1360u);  // 00274E10 mov ebp, [eax+0x1360]
    if (int32_t(c.ebp) < 0) goto loc_00274E4E;  // 00274E18 jl 0x00274E4E
    c.eax = R32(c.eax);  // 00274E1A mov eax, [eax]
    ua = R32(c.eax + 0x350u); ub = c.edx;
    c.ebp = R32(c.eax + 0x10u);  // 00274E22 mov ebp, [eax+0x10]
    W32(c.eax + 0x14u, c.ebx);  // 00274E25 mov [eax+0x14], ebx
    if (int32_t(ua) > int32_t(ub)) {  // 00274E28 jle 0x00274E2E
        c.ebp = c.ebp | c.esi;  // 00274E2A or ebp, esi
        goto loc_00274E30;  // 00274E2C jmp 0x00274E30
    }
    c.ebp = c.ebp & c.edi;  // 00274E2E and ebp, edi
loc_00274E30:
    W32(c.eax + 0x10u, c.ebp);  // 00274E30 mov [eax+0x10], ebp
    c.ebp = R32(c.eax + 0x140u);  // 00274E33 mov ebp, [eax+0x140]
    W32(c.eax + 0x2Cu, c.ebp);  // 00274E39 mov [eax+0x2C], ebp
    c.ebp = R32(c.eax + 0x144u);  // 00274E3C mov ebp, [eax+0x144]
    W32(c.eax + 0x30u, c.ebp);  // 00274E42 mov [eax+0x30], ebp
    c.ebp = R32(c.eax + 0x148u);  // 00274E45 mov ebp, [eax+0x148]
    W32(c.eax + 0x34u, c.ebp);  // 00274E4B mov [eax+0x34], ebp
loc_00274E4E:
    c.eax = R32(c.ecx + 0x8u);  // 00274E4E mov eax, [ecx+0x08]
    if (c.eax == 0) goto loc_00274E93;  // 00274E53 jz 0x00274E93
    c.ebp = R32(c.eax + 0x1360u);  // 00274E55 mov ebp, [eax+0x1360]
    if (int32_t(c.ebp) < 0) goto loc_00274E93;  // 00274E5D jl 0x00274E93
    c.eax = R32(c.eax);  // 00274E5F mov eax, [eax]
    ua = R32(c.eax + 0x350u); ub = c.edx;
    c.ebp = R32(c.eax + 0x10u);  // 00274E67 mov ebp, [eax+0x10]
    W32(c.eax + 0x14u, c.ebx);  // 00274E6A mov [eax+0x14], ebx
    if (int32_t(ua) > int32_t(ub)) {  // 00274E6D jle 0x00274E73
        c.ebp = c.ebp | c.esi;  // 00274E6F or ebp, esi
        goto loc_00274E75;  // 00274E71 jmp 0x00274E75
    }
    c.ebp = c.ebp & c.edi;  // 00274E73 and ebp, edi
loc_00274E75:
    W32(c.eax + 0x10u, c.ebp);  // 00274E75 mov [eax+0x10], ebp
    c.ebp = R32(c.eax + 0x140u);  // 00274E78 mov ebp, [eax+0x140]
    W32(c.eax + 0x2Cu, c.ebp);  // 00274E7E mov [eax+0x2C], ebp
    c.ebp = R32(c.eax + 0x144u);  // 00274E81 mov ebp, [eax+0x144]
    W32(c.eax + 0x30u, c.ebp);  // 00274E87 mov [eax+0x30], ebp
    c.ebp = R32(c.eax + 0x148u);  // 00274E8A mov ebp, [eax+0x148]
    W32(c.eax + 0x34u, c.ebp);  // 00274E90 mov [eax+0x34], ebp
loc_00274E93:
    c.eax = R32(c.ecx + 0xCu);  // 00274E93 mov eax, [ecx+0x0C]
    if (c.eax == 0) goto loc_00274ED8;  // 00274E98 jz 0x00274ED8
    c.ebp = R32(c.eax + 0x1360u);  // 00274E9A mov ebp, [eax+0x1360]
    if (int32_t(c.ebp) < 0) goto loc_00274ED8;  // 00274EA2 jl 0x00274ED8
    c.eax = R32(c.eax);  // 00274EA4 mov eax, [eax]
    ua = R32(c.eax + 0x350u); ub = c.edx;
    c.ebp = R32(c.eax + 0x10u);  // 00274EAC mov ebp, [eax+0x10]
    W32(c.eax + 0x14u, c.ebx);  // 00274EAF mov [eax+0x14], ebx
    if (int32_t(ua) > int32_t(ub)) {  // 00274EB2 jle 0x00274EB8
        c.ebp = c.ebp | c.esi;  // 00274EB4 or ebp, esi
        goto loc_00274EBA;  // 00274EB6 jmp 0x00274EBA
    }
    c.ebp = c.ebp & c.edi;  // 00274EB8 and ebp, edi
loc_00274EBA:
    W32(c.eax + 0x10u, c.ebp);  // 00274EBA mov [eax+0x10], ebp
    c.ebp = R32(c.eax + 0x140u);  // 00274EBD mov ebp, [eax+0x140]
    W32(c.eax + 0x2Cu, c.ebp);  // 00274EC3 mov [eax+0x2C], ebp
    c.ebp = R32(c.eax + 0x144u);  // 00274EC6 mov ebp, [eax+0x144]
    W32(c.eax + 0x30u, c.ebp);  // 00274ECC mov [eax+0x30], ebp
    c.ebp = R32(c.eax + 0x148u);  // 00274ECF mov ebp, [eax+0x148]
    W32(c.eax + 0x34u, c.ebp);  // 00274ED5 mov [eax+0x34], ebp
loc_00274ED8:
    c.eax = R32(c.ecx + 0x10u);  // 00274ED8 mov eax, [ecx+0x10]
    if (c.eax == 0) goto loc_00274F1D;  // 00274EDD jz 0x00274F1D
    c.ebp = R32(c.eax + 0x1360u);  // 00274EDF mov ebp, [eax+0x1360]
    if (int32_t(c.ebp) < 0) goto loc_00274F1D;  // 00274EE7 jl 0x00274F1D
    c.eax = R32(c.eax);  // 00274EE9 mov eax, [eax]
    ua = R32(c.eax + 0x350u); ub = c.edx;
    c.ebp = R32(c.eax + 0x10u);  // 00274EF1 mov ebp, [eax+0x10]
    W32(c.eax + 0x14u, c.ebx);  // 00274EF4 mov [eax+0x14], ebx
    if (int32_t(ua) > int32_t(ub)) {  // 00274EF7 jle 0x00274EFD
        c.ebp = c.ebp | c.esi;  // 00274EF9 or ebp, esi
        goto loc_00274EFF;  // 00274EFB jmp 0x00274EFF
    }
    c.ebp = c.ebp & c.edi;  // 00274EFD and ebp, edi
loc_00274EFF:
    W32(c.eax + 0x10u, c.ebp);  // 00274EFF mov [eax+0x10], ebp
    c.ebp = R32(c.eax + 0x140u);  // 00274F02 mov ebp, [eax+0x140]
    W32(c.eax + 0x2Cu, c.ebp);  // 00274F08 mov [eax+0x2C], ebp
    c.ebp = R32(c.eax + 0x144u);  // 00274F0B mov ebp, [eax+0x144]
    W32(c.eax + 0x30u, c.ebp);  // 00274F11 mov [eax+0x30], ebp
    c.ebp = R32(c.eax + 0x148u);  // 00274F14 mov ebp, [eax+0x148]
    W32(c.eax + 0x34u, c.ebp);  // 00274F1A mov [eax+0x34], ebp
loc_00274F1D:
    c.eax = R32(c.ecx + 0x14u);  // 00274F1D mov eax, [ecx+0x14]
    if (c.eax == 0) goto loc_00274F62;  // 00274F22 jz 0x00274F62
    c.ebp = R32(c.eax + 0x1360u);  // 00274F24 mov ebp, [eax+0x1360]
    if (int32_t(c.ebp) < 0) goto loc_00274F62;  // 00274F2C jl 0x00274F62
    c.eax = R32(c.eax);  // 00274F2E mov eax, [eax]
    ua = R32(c.eax + 0x350u); ub = c.edx;
    c.ebp = R32(c.eax + 0x10u);  // 00274F36 mov ebp, [eax+0x10]
    W32(c.eax + 0x14u, c.ebx);  // 00274F39 mov [eax+0x14], ebx
    if (int32_t(ua) > int32_t(ub)) {  // 00274F3C jle 0x00274F42
        c.ebp = c.ebp | c.esi;  // 00274F3E or ebp, esi
        goto loc_00274F44;  // 00274F40 jmp 0x00274F44
    }
    c.ebp = c.ebp & c.edi;  // 00274F42 and ebp, edi
loc_00274F44:
    W32(c.eax + 0x10u, c.ebp);  // 00274F44 mov [eax+0x10], ebp
    c.ebp = R32(c.eax + 0x140u);  // 00274F47 mov ebp, [eax+0x140]
    W32(c.eax + 0x2Cu, c.ebp);  // 00274F4D mov [eax+0x2C], ebp
    c.ebp = R32(c.eax + 0x144u);  // 00274F50 mov ebp, [eax+0x144]
    W32(c.eax + 0x30u, c.ebp);  // 00274F56 mov [eax+0x30], ebp
    c.ebp = R32(c.eax + 0x148u);  // 00274F59 mov ebp, [eax+0x148]
    W32(c.eax + 0x34u, c.ebp);  // 00274F5F mov [eax+0x34], ebp
loc_00274F62:
    c.eax = R32(c.ecx + 0x18u);  // 00274F62 mov eax, [ecx+0x18]
    if (c.eax == 0) goto loc_00274FA7;  // 00274F67 jz 0x00274FA7
    c.ebp = R32(c.eax + 0x1360u);  // 00274F69 mov ebp, [eax+0x1360]
    if (int32_t(c.ebp) < 0) goto loc_00274FA7;  // 00274F71 jl 0x00274FA7
    c.eax = R32(c.eax);  // 00274F73 mov eax, [eax]
    ua = R32(c.eax + 0x350u); ub = c.edx;
    c.ebp = R32(c.eax + 0x10u);  // 00274F7B mov ebp, [eax+0x10]
    W32(c.eax + 0x14u, c.ebx);  // 00274F7E mov [eax+0x14], ebx
    if (int32_t(ua) > int32_t(ub)) {  // 00274F81 jle 0x00274F87
        c.ebp = c.ebp | c.esi;  // 00274F83 or ebp, esi
        goto loc_00274F89;  // 00274F85 jmp 0x00274F89
    }
    c.ebp = c.ebp & c.edi;  // 00274F87 and ebp, edi
loc_00274F89:
    W32(c.eax + 0x10u, c.ebp);  // 00274F89 mov [eax+0x10], ebp
    c.ebp = R32(c.eax + 0x140u);  // 00274F8C mov ebp, [eax+0x140]
    W32(c.eax + 0x2Cu, c.ebp);  // 00274F92 mov [eax+0x2C], ebp
    c.ebp = R32(c.eax + 0x144u);  // 00274F95 mov ebp, [eax+0x144]
    W32(c.eax + 0x30u, c.ebp);  // 00274F9B mov [eax+0x30], ebp
    c.ebp = R32(c.eax + 0x148u);  // 00274F9E mov ebp, [eax+0x148]
    W32(c.eax + 0x34u, c.ebp);  // 00274FA4 mov [eax+0x34], ebp
loc_00274FA7:
    c.ecx = c.ecx + 0x20u;  // 00274FA7 add ecx, 0x20
    if (int32_t(c.ecx) < int32_t(0x985408u)) goto loc_00274D80;  // 00274FB0 jl 0x00274D80
    c.ecx = R32(c.esp + 0x10u);  // 00274FB6 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 00274FBA push ecx
    W8(0x935538u, uint8_t(0x0u));  // 00274FBB mov byte ptr [0x00935538], 0x00
    CallAt(c, 0x002BE8F0, 0x00274FC7);  // 00274FC2 call 0x002BE8F0
    c.eax = R32(0x984CF4u);  // 00274FC7 mov eax, [0x00984CF4]
    c.esp = c.esp + 0x4u;  // 00274FCC add esp, 0x04
    c.edx = 0u;  // 00274FCF xor edx, edx
    ua = c.eax;
    c.ebp = Pop(c);  // 00274FD3 pop ebp
    if (int32_t(ua) <= 0) goto loc_0027501F;  // 00274FD4 jle 0x0027501F
loc_00274FD6:
    c.eax = R32(0x984CECu);  // 00274FD6 mov eax, [0x00984CEC]
    c.ecx = R32(c.eax + c.edx * 4);  // 00274FDB mov ecx, [eax+edx*4]
    c.eax = c.ecx;  // 00274FDE mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00274FE0 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00275015;  // 00274FEA jnl 0x00275015
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00274FEC mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00274FF3 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_00275015;  // 00274FF8 jnz 0x00275015
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00274FFA mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00275015;  // 00275003 jz 0x00275015
    c.eax = R32(c.eax + 0x22Cu);  // 00275005 mov eax, [eax+0x22C]
    if (c.eax == 0) goto loc_00275015;  // 0027500D jz 0x00275015
    W32(c.eax + 0x9Cu, R32(c.eax + 0x9Cu) | c.ebx);  // 0027500F or [eax+0x9C], ebx
loc_00275015:
    c.eax = R32(0x984CF4u);  // 00275015 mov eax, [0x00984CF4]
    c.edx = c.edx + 1u;  // 0027501A inc edx
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_00274FD6;  // 0027501D jl 0x00274FD6
loc_0027501F:
    c.edi = Pop(c);  // 0027501F pop edi
    c.esi = Pop(c);  // 00275020 pop esi
    c.ebx = Pop(c);  // 00275021 pop ebx
    c.ecx = Pop(c);  // 00275022 pop ecx
    return Ret(c);  // 00275023 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002557C0) { decomp::GScr_LoadConsts(ctx); }
DECOMP_FUNC(00274660) { decomp::G_RunFrame(ctx); }
